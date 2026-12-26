#include <FAT/sdiapi.h>
#include <revolution/IPC.h>
#include <revolution/OS.h>
#include <string.h>

// sdiapi.c (the object name in the linker map): the SD card interface over the IOS driver /dev/sdio.

extern void* iosAlloc(s32 heap, u32 size);

#define ISD_ERR_INVALID (-4)
#define ISD_ERR_NO_MEMORY (-22)
#define ISD_ERR_FAILED 0xC1000000
#define ISD_ERR_TIMEOUT 0xC1000003
#define ISD_ERR_UNSUPPORTED 0xC1000020
#define ISD_INTR_UNREGISTERED 0xC2100000 // HYPOTHESIS: the result an interrupt request ends with when it is withdrawn

#define SD_BLOCK_SIZE 0x200
#define SDIO_HEAP_SIZE 0x800

// Requests of the IOS driver
#define SDIO_IOCTL_WRITE_HC_REG 1
#define SDIO_IOCTL_READ_HC_REG 2
#define SDIO_IOCTL_RESET 4
#define SDIO_IOCTL_SET_CLOCK 6
#define SDIO_IOCTL_COMMAND 7
#define SDIO_IOCTL_GET_STATUS 0xB
#define SDIO_IOCTL_GET_OCR 0xC

// SD commands, by their numbers in the specification; 0x40 and 0x41 belong to the driver
#define SD_CMD_SEND_RCA 3
#define SD_CMD_SET_BUS_WIDTH 6 // application command
#define SD_CMD_SELECT 7
#define SD_CMD_SEND_CSD 9
#define SD_CMD_SEND_CID 10
#define SD_CMD_SET_BLOCKLEN 0x10
#define SD_CMD_READ_MULTIPLE 0x12
#define SD_CMD_WRITE_MULTIPLE 0x19
#define SD_CMD_ERASE_START 0x20
#define SD_CMD_ERASE_END 0x21
#define SD_CMD_ERASE 0x26
#define SD_CMD_SEND_OCR 0x29 // application command
#define SD_CMD_SEND_SCR 0x33 // application command
#define SD_CMD_APP 0x37
#define SDIO_CMD_REGISTER_INTR 0x40
#define SDIO_CMD_UNREGISTER_INTR 0x41

#define SD_CMD_TYPE_AC 3
#define SD_RESPONSE_R1 1
#define SD_RESPONSE_R1B 2
#define SD_RESPONSE_R2 3

// Standard host controller register: host control 1
#define HC_REG_HOST_CONTROL 0x28
#define HC_HOST_CONTROL_4BIT 2

typedef struct SdResponse {
    u32 word[4];
} SdResponse;

// What the driver reads for SDIO_IOCTL_COMMAND
typedef struct SdRequest {
    u32 command;
    u32 type;
    u32 response_type;
    u32 arg;
    u32 num_block;
    u32 block_size;
    void* buf;
    u32 is_dma;
    u32 unk20;
} SdRequest;

// What the driver reads for the host controller register requests
typedef struct SdHcRequest {
    u32 reg;
    u32 unk4;
    u32 unk8;
    u32 size;
    u32 value;
    u32 unk14;
} SdHcRequest;

// The context of an asynchronous request
typedef struct SdAsyncContext {
    ISDCallback callback;
    void* p_arg;
    ISDCard* p_card; // 0x8 only for a reset
    u32 command;     // 0xC
    u32 unk10;
    SdResponse* p_response;
    SdRequest* p_request;
} SdAsyncContext;

s32 sduCommand(s32 fd, u32 command, u32 type, u32 response_type, u32 arg, void* buf, u32 num_block, u32 block_size, u32 is_dma, SdResponse* p_response, ISDCallback callback, void* p_arg);
s32 sduDatabuswidth(ISDCard* p_card, u32 width);
s32 sduGetSCR(ISDCard* p_card, u32* p_scr);

s32 lbl_8059FE98 = -1; // the IPC heap; negative until ISD_InitCard

OSMutex lbl_80563940 __attribute__((aligned(8))) = { 0 }; // guards the busy flag
char lbl_80563960[3][0x20] __attribute__((aligned(32))) = { 0 };                       // device paths, one for each slot

s32 lbl_805A1230 = 0;               // HYPOTHESIS: device status after a reset (0x10000: memory card)
s32 lbl_805A1234 = 0;               // a request is running
u32* lbl_805A1238 = NULL;           // result buffer of simple requests
SdResponse* lbl_805A123C = NULL;    // response buffer of commands
SdResponse* lbl_805A1240 = NULL;    // response buffer of interrupt and transfer requests
SdHcRequest* lbl_805A1244 = NULL;   // host controller request
IPCIOVector* lbl_805A1248 = NULL;   // vectors of a command with data
u8* lbl_805A124C = NULL;            // the heap's memory

// Completes the asynchronous requests (IOS callback).
s32 fn_803CB004(s32 result, void* p_arg) {
    SdAsyncContext* p_context = p_arg;

    switch (p_context->command) {
    case SDIO_IOCTL_RESET:
        if (result != 0) {
            if (result == ISD_ERR_UNSUPPORTED) {
                OSReport("   +++ SDHC Card inserted; card is not supported (rc=%X)+++\n", result);
            } else {
                OSReport("   +++ SD RESET Failed: %d +++\n", result);
            }
            p_context->p_card->rca = 0;
        } else if (p_context->p_card != NULL) {
            p_context->p_card->rca = p_context->p_response->word[0];
            lbl_805A1230 = 0x10000;
            p_context->p_card->state = ISD_CARD_STANDBY;
        }
        lbl_805A1234 = 0;
        break;
    case SD_CMD_READ_MULTIPLE:
    case SD_CMD_WRITE_MULTIPLE:
    case SD_CMD_ERASE:
        lbl_805A1234 = 0;
        break;
    }
    if (p_context->callback != NULL && result != ISD_INTR_UNREGISTERED) {
        p_context->callback(result, p_context->p_arg);
    }
    if (p_context->p_request != NULL) {
        iosFree(lbl_8059FE98, p_context->p_request);
    }
    iosFree(lbl_8059FE98, p_context);
    return result;
}

s32 ISD_GetHCRegister(ISDCard* p_card, u32 reg, u32* p_value, u32 size) {
    s32 rc;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
    } else {
        lbl_805A1244->reg = reg;
        lbl_805A1244->size = size;
        lbl_805A1244->value = 0;
        if (p_value != NULL) {
            rc = IOS_Ioctl(p_card->fd, SDIO_IOCTL_READ_HC_REG, lbl_805A1244, sizeof(*lbl_805A1244), lbl_805A1238, 4);
            if (rc != 0) {
                OSReport("Read HC Register Failed\n");
                rc = ISD_ERR_FAILED;
            } else {
                *p_value = *lbl_805A1238;
            }
        } else {
            OSReport("Read HC Register NULL ptr\n");
            rc = ISD_ERR_FAILED;
        }
    }
    if (rc != 0) {
        OSReport("%s: exit rc is 0x%X\n", __FUNCTION__, rc);
    }
    return rc;
}

s32 ISD_SetHCRegister(ISDCard* p_card, u32 reg, u32* p_value, u32 size) {
    s32 rc;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
    } else {
        lbl_805A1244->reg = reg;
        lbl_805A1244->size = size;
        if (p_value != NULL) {
            lbl_805A1244->value = *p_value;
            rc = IOS_Ioctl(p_card->fd, SDIO_IOCTL_WRITE_HC_REG, lbl_805A1244, sizeof(*lbl_805A1244), NULL, 0);
            if (rc != 0) {
                OSReport("Write HC Register Failed\n");
                rc = ISD_ERR_FAILED;
            }
        } else {
            OSReport("Write HC Register NULL ptr\n");
            rc = ISD_ERR_FAILED;
        }
    }
    if (rc != 0) {
        OSReport("%s: exit rc is 0x%X\n", __FUNCTION__, rc);
    }
    return rc;
}

s32 ISD_GetDeviceStatus(ISDCard* p_card, u32* p_status) {
    s32 rc = ISD_ERR_FAILED;

    if (lbl_8059FE98 >= 0) {
        if (p_status != NULL) {
            OSLockMutex(&lbl_80563940);
            if (lbl_805A1234 != 0) {
                OSUnlockMutex(&lbl_80563940);
            } else {
                lbl_805A1234 = 1;
                OSUnlockMutex(&lbl_80563940);
                rc = IOS_Ioctl(p_card->fd, SDIO_IOCTL_GET_STATUS, NULL, 0, lbl_805A1238, 4);
                if (rc != 0) {
                    OSReport("Could not retrieve device status!\n");
                    lbl_805A1234 = 0;
                } else {
                    *p_status = *lbl_805A1238;
                    lbl_805A1234 = 0;
                }
            }
        }
    }
    if (rc != 0) {
        OSReport("%s: exit rc is 0x%X\n", __FUNCTION__, rc);
    }
    return rc;
}

// Not in the linked image: every caller inlines it. HYPOTHESIS: the name.
s32 sduSetClock(s32 fd, u32 divisor) {
    s32 rc;

    *lbl_805A1238 = divisor;
    rc = IOS_Ioctl(fd, SDIO_IOCTL_SET_CLOCK, lbl_805A1238, 4, NULL, 0);
    if (rc != 0) {
        OSReport("Set Clock Failed\n");
        rc = ISD_ERR_FAILED;
    }
    return rc;
}

// A command with data. is_read selects which vectors the driver fills in.
s32 sduCommandv(s32 fd, u32 command, u32 type, u32 response_type, u32 arg, void* buf, u32 num_block, u32 block_size, s32 is_read, SdResponse* p_response, ISDCallback callback, void* p_arg) {
    s32 num_in;
    s32 num_out;
    SdRequest* p_request;
    SdAsyncContext* p_context;

    if (is_read != 0) {
        num_in = 2;
        num_out = 1;
    } else {
        num_in = 1;
        num_out = 2;
    }
    p_request = iosAlloc(lbl_8059FE98, 0x40);
    if (p_request == NULL) {
        OSReport("Not enough IPC heap for sdCmd (%d bytes)\n", 0x40);
        fd = ISD_ERR_NO_MEMORY;
    } else {
        p_request->command = command;
        p_request->type = type;
        p_request->response_type = response_type;
        p_request->arg = arg;
        p_request->buf = buf;
        p_request->num_block = num_block;
        p_request->block_size = block_size;
        p_request->is_dma = 1;
        lbl_805A1248[0].base = p_request;
        lbl_805A1248[0].length = sizeof(*p_request);
        lbl_805A1248[1].base = buf;
        lbl_805A1248[1].length = num_block * block_size;
        lbl_805A1248[2].base = lbl_805A123C;
        lbl_805A1248[2].length = sizeof(*lbl_805A123C);
        if (callback != NULL) {
            p_context = iosAlloc(lbl_8059FE98, sizeof(*p_context));
            if (p_context == NULL) {
                OSReport("Req: Alloc failed\n");
                fd = ISD_ERR_NO_MEMORY;
            } else {
                p_context->callback = callback;
                p_context->p_arg = p_arg;
                p_context->p_response = p_response;
                p_context->command = command;
                p_context->p_request = p_request;
                fd = IOS_IoctlvAsync(fd, SDIO_IOCTL_COMMAND, num_in, num_out, lbl_805A1248, fn_803CB004, p_context);
                if (fd != 0) {
                    OSReport("IOS_IoctlvAsync returned error:(%x)\n", fd);
                }
            }
        } else {
            fd = IOS_Ioctlv(fd, SDIO_IOCTL_COMMAND, num_in, num_out, lbl_805A1248);
            if (fd != 0) {
                OSReport("IOS_IoctlvAsync returned error:(%x)\n", fd);
            } else if (p_response != NULL) {
                p_response->word[0] = lbl_805A123C->word[0];
            }
        }
    }
    if ((callback == NULL || fd != 0) && p_request != NULL) {
        iosFree(lbl_8059FE98, p_request);
    }
    return fd;
}

s32 sduCommand(s32 fd, u32 command, u32 type, u32 response_type, u32 arg, void* buf, u32 num_block, u32 block_size, u32 is_dma, SdResponse* p_response, ISDCallback callback, void* p_arg) {
    s32 rc;
    SdRequest* p_request;
    SdAsyncContext* p_context;

    p_request = iosAlloc(lbl_8059FE98, 0x40);
    if (p_request == NULL) {
        OSReport("Not enough IPC heap for sdCmd (%d bytes)\n", 0x40);
        rc = ISD_ERR_NO_MEMORY;
    } else {
        p_request->command = command;
        p_request->type = type;
        p_request->response_type = response_type;
        p_request->arg = arg;
        p_request->buf = buf;
        p_request->num_block = num_block;
        p_request->block_size = block_size;
        p_request->is_dma = is_dma;
        if (p_response != NULL) {
            if (callback != NULL) {
                p_context = iosAlloc(lbl_8059FE98, sizeof(*p_context));
                if (p_context == NULL) {
                    OSReport("Req: Alloc failed\n");
                    rc = ISD_ERR_NO_MEMORY;
                } else {
                    p_context->callback = callback;
                    p_context->p_arg = p_arg;
                    p_context->p_response = p_response;
                    p_context->command = command;
                    p_context->unk10 = 1;
                    p_context->p_request = p_request;
                    rc = IOS_IoctlAsync(fd, SDIO_IOCTL_COMMAND, p_request, sizeof(*p_request), lbl_805A123C, sizeof(*lbl_805A123C), fn_803CB004, p_context);
                    if (rc != 0) {
                        OSReport("IOS_IoctlAsync returned error:(%x)\n", rc);
                        rc = ISD_ERR_FAILED;
                    }
                }
            } else {
                rc = IOS_Ioctl(fd, SDIO_IOCTL_COMMAND, p_request, sizeof(*p_request), lbl_805A123C, sizeof(*lbl_805A123C));
                if (rc != 0) {
                    if (command == SD_CMD_SELECT) {
                        rc = 0;
                    } else {
                        OSReport("Ioctl returned error: %d(0x%X)  sdCmd == 0x%X\n", rc, rc, p_request);
                    }
                } else {
                    p_response->word[0] = lbl_805A123C->word[0];
                    p_response->word[1] = lbl_805A123C->word[1];
                    p_response->word[2] = lbl_805A123C->word[2];
                    p_response->word[3] = lbl_805A123C->word[3];
                }
            }
        } else {
            OSReport("Command NULL response ptr\n");
            rc = ISD_ERR_FAILED;
        }
    }
    if ((p_response == NULL || callback == NULL || rc != 0) && p_request != NULL) {
        iosFree(lbl_8059FE98, p_request);
    }
    return rc;
}

// Prepares a selected card for transfers: block length, bus width and clock.
static inline s32 sduOptimise(ISDCard* p_card) {
    SdResponse response;
    s32 rc;

    p_card->state = ISD_CARD_TRANSFER;
    rc = sduCommand(p_card->fd, SD_CMD_SET_BLOCKLEN, SD_CMD_TYPE_AC, SD_RESPONSE_R1, SD_BLOCK_SIZE, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("     %s ERROR: %d\n", __FUNCTION__, rc);
        return rc;
    }
    rc = sduDatabuswidth(p_card, 4);
    if (rc != 0) {
        OSReport("     %s ERROR: %d\n", __FUNCTION__, rc);
        return rc;
    }
    rc = sduSetClock(p_card->fd, 1);
    if (rc != 0) {
        OSReport("     %s ERROR: %d\n", __FUNCTION__, rc);
    }
    return rc;
}

static inline s32 sduPrepare(ISDCard* p_card) {
    SdResponse response;
    s32 rc;

    rc = sduCommand(p_card->fd, SD_CMD_SELECT, SD_CMD_TYPE_AC, SD_RESPONSE_R1B, p_card->rca, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("Command returned status: %d\n", rc);
    } else {
        rc = sduOptimise(p_card);
    }
    return rc;
}

s32 ISD_ResetDevice(ISDCard* p_card) {
    s32 rc;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
    } else {
        OSLockMutex(&lbl_80563940);
        if (lbl_805A1234 != 0) {
            OSUnlockMutex(&lbl_80563940);
            rc = ISD_ERR_FAILED;
        } else {
            lbl_805A1234 = 1;
            OSUnlockMutex(&lbl_80563940);
            rc = IOS_Ioctl(p_card->fd, SDIO_IOCTL_RESET, NULL, 0, lbl_805A1238, 4);
            if (rc != 0) {
                if (rc == ISD_ERR_UNSUPPORTED) {
                    OSReport("  SDHC card inserted; format not supported\n");
                } else {
                    OSReport("   +++ SD RESET Failed:  %d +++\n", rc);
                }
                p_card->rca = 0;
                lbl_805A1234 = 0;
            } else {
                p_card->rca = *lbl_805A1238;
                lbl_805A1230 = 0x10000;
                p_card->state = ISD_CARD_STANDBY;
                lbl_805A1234 = 0;
            }
        }
    }
    if (rc != 0) {
        OSReport("ISD_ResetDevice exiting w/ error 0x%X\n", rc);
    }
    return rc;
}

// Not in the linked image; its messages are in the string pool and fn_803CB004 completes it.
// HYPOTHESIS: ISD_ResetDevice without waiting.
s32 ISD_ResetDeviceAsync(ISDCard* p_card, ISDCallback callback, void* p_arg) {
    s32 rc;
    SdAsyncContext* p_context;

    if (lbl_8059FE98 < 0) {
        return ISD_ERR_FAILED;
    }
    OSLockMutex(&lbl_80563940);
    if (lbl_805A1234 != 0) {
        OSUnlockMutex(&lbl_80563940);
        return ISD_ERR_FAILED;
    }
    lbl_805A1234 = 1;
    OSUnlockMutex(&lbl_80563940);
    p_context = iosAlloc(lbl_8059FE98, sizeof(*p_context));
    if (p_context == NULL) {
        OSReport("Req: Alloc failed\n");
        lbl_805A1234 = 0;
        return ISD_ERR_NO_MEMORY;
    }
    p_context->callback = callback;
    p_context->p_arg = p_arg;
    p_context->p_card = p_card;
    p_context->command = SDIO_IOCTL_RESET;
    p_context->p_response = (SdResponse*)lbl_805A1238;
    p_context->p_request = NULL;
    rc = IOS_IoctlAsync(p_card->fd, SDIO_IOCTL_RESET, NULL, 0, lbl_805A1238, 4, fn_803CB004, p_context);
    if (rc != 0) {
        OSReport("IOS_IoctlAsync Reset Error:(%x)\n", rc);
        lbl_805A1234 = 0;
    }
    return rc;
}

// Not in the linked image: ISD_MountCard inlines it. HYPOTHESIS: the name.
s32 sduOpenSlot(u32 slot) {
    // BYTES: the signed index; the original computes this path apart from the ones in the messages.
    s32 fd = IOS_Open(lbl_80563960[(s32)slot], IPC_OPEN_NONE);
    if (fd < 0) {
        if (fd == IPC_RESULT_EXISTS_INTERNAL) {
            OSReport("Already open %s\n", lbl_80563960[slot]);
        } else if (fd == IPC_RESULT_NOEXISTS_INTERNAL) {
            OSReport("Does not exist %s\n", lbl_80563960[slot]);
        } else {
            OSReport("Could not open %s Err:%x\n", lbl_80563960[slot], fd);
        }
    }
    return fd;
}

// Not in the linked image; only its name and its messages are in the string pool.
// HYPOTHESIS: the body, from the transfer functions below and the erase commands of the specification.
s32 ISD_EraseBlocksAsync(ISDCard* p_card, u32 first_address, u32 last_address, ISDCallback callback, void* p_arg) {
    s32 rc;
    SdResponse response;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    OSLockMutex(&lbl_80563940);
    if (lbl_805A1234 != 0) {
        OSUnlockMutex(&lbl_80563940);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    lbl_805A1234 = 1;
    OSUnlockMutex(&lbl_80563940);
    if (p_card->state == ISD_CARD_STANDBY) {
        rc = sduPrepare(p_card);
        if (rc != 0) {
            lbl_805A1234 = 0;
            goto done;
        }
    }
    rc = sduCommand(p_card->fd, SD_CMD_ERASE_START, SD_CMD_TYPE_AC, SD_RESPONSE_R1, first_address, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc == 0) {
        rc = sduCommand(p_card->fd, SD_CMD_ERASE_END, SD_CMD_TYPE_AC, SD_RESPONSE_R1, last_address, NULL, 0, 0, 0, &response, NULL, NULL);
    }
    if (rc == 0) {
        rc = sduCommand(p_card->fd, SD_CMD_ERASE, SD_CMD_TYPE_AC, SD_RESPONSE_R1B, 0, NULL, 0, 0, 0, lbl_805A1240, callback, p_arg);
    }
    if (callback == NULL || rc != 0) {
        lbl_805A1234 = 0;
    }
done:
    if (rc != 0) {
        OSReport("%s Error: Command returned status: %d\n", __FUNCTION__, rc);
    }
    return rc;
}

s32 ISD_ReadBlock(ISDCard* p_card, u32 address, void* buf, u32 size) {
    return ISD_ReadMultiBlockAsync(p_card, address, buf, size, NULL, NULL);
}

s32 ISD_WriteBlock(ISDCard* p_card, u32 address, const void* buf, u32 size) {
    return ISD_WriteMultiBlockAsync(p_card, address, buf, size, NULL, NULL);
}

s32 ISD_ReadMultiBlock(ISDCard* p_card, u32 address, void* buf, u32 size) {
    return ISD_ReadMultiBlockAsync(p_card, address, buf, size, NULL, NULL);
}

s32 ISD_WriteMultiBlock(ISDCard* p_card, u32 address, const void* buf, u32 size) {
    return ISD_WriteMultiBlockAsync(p_card, address, buf, size, NULL, NULL);
}

s32 ISD_ReadMultiBlockAsync(ISDCard* p_card, u32 address, void* buf, u32 size, ISDCallback callback, void* p_arg) {
    s32 rc;
    u32 block_size = SD_BLOCK_SIZE;
    u32 num_block;
    SdResponse response;

    if (size <= SD_BLOCK_SIZE) {
        block_size = size;
    }
    num_block = size / SD_BLOCK_SIZE;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (size != block_size * num_block) {
        OSReport("Error Length:%s(0x%X)\n", __FUNCTION__, size);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (address != address / SD_BLOCK_SIZE * SD_BLOCK_SIZE) {
        OSReport("Error Offset:%s(0x%X)\n", __FUNCTION__, address);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (p_card->max_address != 0 && address > p_card->max_address) {
        OSReport("Error Offset Size:%s(0x%X)\n", __FUNCTION__, address);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (p_card->state == ISD_CARD_NONE) {
        OSReport("Error Uninitialised:\n", __FUNCTION__);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    OSLockMutex(&lbl_80563940);
    if (lbl_805A1234 != 0) {
        OSUnlockMutex(&lbl_80563940);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    lbl_805A1234 = 1;
    OSUnlockMutex(&lbl_80563940);
    if (p_card->state == ISD_CARD_STANDBY) {
        rc = sduPrepare(p_card);
        if (rc != 0) {
            lbl_805A1234 = 0;
            goto done;
        }
    }
    DCInvalidateRange(buf, size);
    rc = sduCommandv(p_card->fd, SD_CMD_READ_MULTIPLE, SD_CMD_TYPE_AC, SD_RESPONSE_R1, address, buf, num_block, block_size, 1, lbl_805A1240, callback, p_arg);
    if (rc != 0) {
        OSReport("%s Error Block Read status: %d\n", __FUNCTION__, rc);
        lbl_805A1234 = 0;
    }
    if (callback == NULL) {
        lbl_805A1234 = 0;
    }
done:
    return rc;
}

s32 ISD_WriteMultiBlockAsync(ISDCard* p_card, u32 address, const void* buf, u32 size, ISDCallback callback, void* p_arg) {
    s32 rc;
    u32 block_size = SD_BLOCK_SIZE;
    u32 num_block;
    SdResponse response;

    if (size <= SD_BLOCK_SIZE) {
        block_size = size;
    }
    num_block = size / SD_BLOCK_SIZE;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (size != block_size * num_block) {
        OSReport("Error Length:%s(0x%X)\n", __FUNCTION__, size);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (address != address / SD_BLOCK_SIZE * SD_BLOCK_SIZE) {
        OSReport("Error Offset Align:%s(0x%X)\n", __FUNCTION__, address);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (p_card->max_address != 0 && address > p_card->max_address) {
        OSReport("Error Offset Size:%s(0x%X)\n", __FUNCTION__, address);
        rc = ISD_ERR_INVALID;
        goto done;
    }
    if (p_card->state == ISD_CARD_NONE) {
        OSReport("Error Uninitialised:\n", __FUNCTION__);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    OSLockMutex(&lbl_80563940);
    if (lbl_805A1234 != 0) {
        OSUnlockMutex(&lbl_80563940);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    lbl_805A1234 = 1;
    OSUnlockMutex(&lbl_80563940);
    if (p_card->state == ISD_CARD_STANDBY) {
        rc = sduPrepare(p_card);
        if (rc != 0) {
            lbl_805A1234 = 0;
            goto done;
        }
    }
    DCFlushRange(buf, size);
    rc = sduCommand(p_card->fd, SD_CMD_WRITE_MULTIPLE, SD_CMD_TYPE_AC, SD_RESPONSE_R1, address, (void*)buf, num_block, block_size, 1, lbl_805A1240, callback, p_arg);
    if (rc != 0) {
        OSReport("%s Error Block Write status: %d\n", __FUNCTION__, rc);
        lbl_805A1234 = 0;
    }
    if (callback == NULL) {
        lbl_805A1234 = 0;
    }
done:
    return rc;
}

s32 ISD_MountCard(u32 slot, ISDCard** pp_card) {
    s32 fd;
    s32 rc = 0;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (slot >= 4) {
        OSReport("   +++ Open Invalid Slot Number\n");
        return ISD_ERR_INVALID;
    }
    {
        ISDCard* p_card = *pp_card;
        ISDCard* none[1] = { NULL }; // MATCH-ONLY: the original compares the handle with a register that holds 0

        if (p_card == none[0]) {
            OSReport("   +++ Open Null Handle Pointer\n");
            return ISD_ERR_INVALID;
        }
    }
    fd = sduOpenSlot(slot);
    (*pp_card)->fd = fd;
    if ((*pp_card)->fd < 0) {
        rc = -1;
        OSReport("   +++ Open Fail +++\n");
    }
    (*pp_card)->state = ISD_CARD_NONE;
    (*pp_card)->unk18 = 0x4000;
    (*pp_card)->max_address = 0;
done:
    return rc;
}

s32 ISD_UnmountCard(ISDCard* p_card) {
    s32 rc;

    p_card->state = ISD_CARD_NONE;
    rc = IOS_Close(p_card->fd);
    p_card->fd = -1;
    return rc;
}

s32 ISD_InitCard(void) {
    s32 rc = 0;
    BOOL enabled = OSDisableInterrupts();

    if (lbl_8059FE98 >= 0) {
        OSRestoreInterrupts(enabled);
        goto done;
    }
    OSRestoreInterrupts(enabled);
    lbl_805A1234 = 0;
    OSInitMutex(&lbl_80563940);
    lbl_805A124C = IPCGetBufferLo();
    IPCGetBufferHi();
    lbl_8059FE98 = iosCreateHeap(lbl_805A124C, SDIO_HEAP_SIZE);
    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    lbl_805A1238 = iosAlloc(lbl_8059FE98, 0x20);
    if (lbl_805A1238 == NULL) {
        OSReport("Not enough IPC heap1\n");
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    lbl_805A123C = iosAlloc(lbl_8059FE98, 0x20);
    if (lbl_805A123C == NULL) {
        OSReport("Not enough IPC heap2\n");
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    lbl_805A1240 = iosAlloc(lbl_8059FE98, 0x20);
    if (lbl_805A1240 == NULL) {
        OSReport("Not enough IPC heap3\n");
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    lbl_805A1244 = iosAlloc(lbl_8059FE98, 0x20);
    if (lbl_805A1244 == NULL) {
        OSReport("Not enough IPC heap4\n");
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    lbl_805A1248 = iosAlloc(lbl_8059FE98, 0x60);
    if (lbl_805A1248 == NULL) {
        OSReport("Not enough IPC heap6\n");
        rc = ISD_ERR_NO_MEMORY;
        goto done;
    }
    IPCSetBufferLo(lbl_805A124C + SDIO_HEAP_SIZE);
    strcpy(lbl_80563960[0], "/dev/sdio/slot0");
    strcpy(lbl_80563960[1], "/dev/sdio/slot1");
    strcpy(lbl_80563960[2], "/dev/sdio/slotw");
done:
    return rc;
}

static inline s32 sduDeSelect(ISDCard* p_card) {
    SdResponse response;
    s32 rc;

    rc = sduCommand(p_card->fd, SD_CMD_SELECT, SD_CMD_TYPE_AC, SD_RESPONSE_R1B, 0, NULL, 0, 0, 0, &response, NULL, NULL);
    p_card->state = ISD_CARD_STANDBY;
    if (rc == ISD_ERR_TIMEOUT) {
        rc = 0;
    } else if (rc != 0) {
        OSReport("   sduDeSelect:  got %X, expected timeout (%X)\n", rc, ISD_ERR_TIMEOUT);
    }
    return rc;
}

s32 ISD_ReadCardRegister(ISDCard* p_card, s32 reg, void* buf, u32 size) {
    s32 rc;
    u32 response_type = SD_RESPONSE_R2;
    u32 rca = p_card->rca;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (p_card->state == ISD_CARD_NONE) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    OSLockMutex(&lbl_80563940);
    if (lbl_805A1234 != 0) {
        OSUnlockMutex(&lbl_80563940);
        rc = ISD_ERR_FAILED;
        goto done;
    }
    lbl_805A1234 = 1;
    OSUnlockMutex(&lbl_80563940);
    // The registers can only be read from a card that is not selected.
    if (p_card->state == ISD_CARD_TRANSFER) {
        rc = sduDeSelect(p_card);
        lbl_805A1234 = 0;
        if (rc != 0) {
            goto done;
        }
    }
    if (buf == NULL || size == 0) {
        lbl_805A1234 = 0;
        rc = ISD_ERR_FAILED;
        goto done;
    }
    switch (reg) {
    case SD_CMD_SEND_CSD:
    case SD_CMD_SEND_CID:
        response_type = SD_RESPONSE_R2;
        break;
    case SD_CMD_SEND_SCR:
        rc = sduGetSCR(p_card, buf);
        lbl_805A1234 = 0;
        goto done;
    case SD_CMD_SEND_OCR:
        rc = 0;
        if (buf != NULL) {
            rc = IOS_Ioctl(p_card->fd, SDIO_IOCTL_GET_OCR, NULL, 0, lbl_805A1238, 4);
            if (rc != 0) {
                OSReport("Get OCR Failed, rc = %d\n", rc);
            } else {
                *(u32*)buf = *lbl_805A1238;
            }
        }
        lbl_805A1234 = 0;
        goto done;
    case SD_CMD_SEND_RCA:
        *(u32*)buf = p_card->rca;
        rc = 0;
        lbl_805A1234 = 0;
        goto done;
    }
    rc = sduCommand(p_card->fd, reg, SD_CMD_TYPE_AC, response_type, rca, NULL, 0, 0, 0, buf, NULL, NULL);
    lbl_805A1234 = 0;
done:
    if (rc != 0) {
        OSReport("%s Error: Command returned status: %d\n", __FUNCTION__, rc);
    }
    return rc;
}

// Switches the card and the host controller to a 1 or 4 bit bus.
s32 sduDatabuswidth(ISDCard* p_card, u32 width) {
    SdResponse response;
    u32 host_control;
    s32 rc;
    u32 bus_width = width == 4 ? 2 : 0;

    rc = sduCommand(p_card->fd, SD_CMD_APP, SD_CMD_TYPE_AC, SD_RESPONSE_R1, p_card->rca, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("SD_REG_ACMD");
        OSReport("%s: Bad ioctl 0x%x\n", __FUNCTION__, rc);
        return rc;
    }
    rc = sduCommand(p_card->fd, SD_CMD_SET_BUS_WIDTH, SD_CMD_TYPE_AC, SD_RESPONSE_R1, bus_width, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("SET_BUS_WIDTH");
        OSReport("%s: Bad ioctl 0x%x\n", __FUNCTION__, rc);
        return rc;
    }
    rc = ISD_GetHCRegister(p_card, HC_REG_HOST_CONTROL, &host_control, 1);
    if (rc != 0) {
        OSReport("%s: Error ISD_GetHCRegister %d\n", __FUNCTION__, HC_REG_HOST_CONTROL);
        return rc;
    }
    if (bus_width != 0) {
        host_control |= HC_HOST_CONTROL_4BIT;
    } else {
        host_control &= ~HC_HOST_CONTROL_4BIT;
    }
    rc = ISD_SetHCRegister(p_card, HC_REG_HOST_CONTROL, &host_control, 1);
    if (rc != 0) {
        OSReport("%s: Error ISD_SetHCRegister %d\n", __FUNCTION__, HC_REG_HOST_CONTROL);
        return rc;
    }
    return rc;
}

// Reads the SD configuration register, two words.
s32 sduGetSCR(ISDCard* p_card, u32* p_scr) {
    SdResponse response;
    s32 rc = ISD_ERR_FAILED;

    if (p_scr == NULL) {
        goto done;
    }
    OSReport("   *** Get SCR ***\n");
    sduCommand(p_card->fd, SD_CMD_SET_BLOCKLEN, SD_CMD_TYPE_AC, SD_RESPONSE_R1, 4, NULL, 0, 0, 0, &response, NULL, NULL);
    rc = sduCommand(p_card->fd, SD_CMD_APP, SD_CMD_TYPE_AC, SD_RESPONSE_R1, p_card->rca, NULL, 0, 0, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("SD_REG_ACMD Error, status = %d\n", rc);
        return rc;
    }
    rc = sduCommand(p_card->fd, SD_CMD_SEND_SCR, SD_CMD_TYPE_AC, SD_RESPONSE_R1, 0, p_scr, 1, 4, 0, &response, NULL, NULL);
    if (rc != 0) {
        OSReport("Get SCR Failed, status = %d\n", rc);
    } else {
        OSReport("   *** SCR = %08X %08X ***\n", p_scr[0], p_scr[1]);
    }
    rc = sduCommand(p_card->fd, SD_CMD_SET_BLOCKLEN, SD_CMD_TYPE_AC, SD_RESPONSE_R1, SD_BLOCK_SIZE, NULL, 0, 0, 0, &response, NULL, NULL);
done:
    return rc;
}

// Not in the linked image; only its message is in the string pool. HYPOTHESIS: the body.
s32 ISD_GetCardSize(ISDCard* p_card, u32* p_csd) {
    s32 rc = ISD_ReadCardRegister(p_card, SD_CMD_SEND_CSD, p_csd, sizeof(SdResponse));

    if (rc != 0) {
        OSReport("GetCardSize error status: %d\n", rc);
    }
    return rc;
}

s32 ISD_RegisterDeviceIntrHandler(ISDCard* p_card, ISDCallback handler, u32* p_intr) {
    s32 rc;
    u32 intr;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (handler == NULL) {
        rc = ISD_ERR_FAILED;
        goto done;
    }
    if (p_intr != NULL) {
        intr = *p_intr;
    } else {
        rc = ISD_ERR_INVALID;
        goto done;
    }
    rc = sduCommand(p_card->fd, SDIO_CMD_REGISTER_INTR, 0, 0, intr, NULL, 0, 0, 0, lbl_805A1240, handler, p_intr);
done:
    if (rc != 0) {
        OSReport("%s Error: %d\n", __FUNCTION__, rc);
    }
    return rc;
}

s32 ISD_UnregisterDeviceIntrHandler(ISDCard* p_card) {
    SdResponse response[2] __attribute__((aligned(32)));
    s32 rc;

    if (lbl_8059FE98 < 0) {
        rc = ISD_ERR_FAILED;
    } else {
        rc = sduCommand(p_card->fd, SDIO_CMD_UNREGISTER_INTR, 0, 0, 0, NULL, 0, 0, 0, response, NULL, NULL);
    }
    if (rc != 0) {
        OSReport("%s Error: %d\n", __FUNCTION__, rc);
    }
    return rc;
}

int RFLGetWorkSize(int is_deluxe) {
    if (is_deluxe != 0) {
        return 0x65F20;
    }
    return 0x4CF20;
}

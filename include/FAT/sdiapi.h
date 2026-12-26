#ifndef FAT_SDIAPI_H
#define FAT_SDIAPI_H

// The SD card interface under PrFile2: requests to the IOS driver /dev/sdio.
// Function names from the linker map (object sdiapi) and from the messages; field and constant names are
// HYPOTHESIS, from the SD specification where the numbers agree.
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// ISDCard::state
#define ISD_CARD_NONE 0
#define ISD_CARD_TRANSFER 1 // selected, bus width and clock set
#define ISD_CARD_STANDBY 2  // reset, not selected

typedef struct ISDCard {
    s32 fd;
    u8 unk4[0xC];
    u32 rca;         // 0x10 relative card address (upper half)
    u8 unk14[4];
    u32 unk18;       // set to 0x4000 when mounted
    u8 unk1C[4];
    u32 max_address; // 0x20 HYPOTHESIS: 0 when unknown; no transfer may start above it
    u32 state;       // 0x24
} ISDCard;

// Runs when an asynchronous request completes.
typedef s32 (*ISDCallback)(s32 result, void* p_arg);

s32 ISD_InitCard(void);
s32 ISD_MountCard(u32 slot, ISDCard** pp_card);
s32 ISD_UnmountCard(ISDCard* p_card);
s32 ISD_ResetDevice(ISDCard* p_card);
s32 ISD_GetDeviceStatus(ISDCard* p_card, u32* p_status);
s32 ISD_ReadCardRegister(ISDCard* p_card, s32 reg, void* buf, u32 size);
s32 ISD_GetHCRegister(ISDCard* p_card, u32 reg, u32* p_value, u32 size);
s32 ISD_SetHCRegister(ISDCard* p_card, u32 reg, u32* p_value, u32 size);
s32 ISD_RegisterDeviceIntrHandler(ISDCard* p_card, ISDCallback handler, u32* p_intr);
s32 ISD_UnregisterDeviceIntrHandler(ISDCard* p_card);
s32 ISD_ReadBlock(ISDCard* p_card, u32 address, void* buf, u32 size);
s32 ISD_ReadMultiBlock(ISDCard* p_card, u32 address, void* buf, u32 size);
s32 ISD_WriteBlock(ISDCard* p_card, u32 address, const void* buf, u32 size);
s32 ISD_WriteMultiBlock(ISDCard* p_card, u32 address, const void* buf, u32 size);
// Synchronous without a callback
s32 ISD_ReadMultiBlockAsync(ISDCard* p_card, u32 address, void* buf, u32 size, ISDCallback callback, void* p_arg);
s32 ISD_WriteMultiBlockAsync(ISDCard* p_card, u32 address, const void* buf, u32 size, ISDCallback callback, void* p_arg);

#ifdef __cplusplus
}
#endif

#endif

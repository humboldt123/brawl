#include <types.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSSemaphore.h>
#include <FAT/pf2.h>

// pfk diagnostics

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own.

// TODO: clean up, give variables real names
int fn_803EC27C(u32* context) {
    OSThread* thread;

    if (context == NULL) {
        OSReport("prfile2:ERR pfk_get_task_id() invalid param\n");
        return -2;
    }
    thread = OSGetCurrentThread();
    if (thread == NULL) {
        OSReport("INFO failed to OSGetCurrentThread\n");
        *context = 0;
        return -3;
    }
    *context = (u32)thread;
    return 0;
}

// TODO: clean up, give variables real names
s32 pfk_create_semaphore(PFK_SEMAPHORE_INFO* info) {
    s32 count;
    OSSemaphore* sem;

    if (info == NULL || (sem = info->sem) == NULL || info->initial > info->max) {
        OSReport("prfile2:ERR pfk_create_semaphore() Invalid Param\n");
        return 0;
    }
    OSInitSemaphore(sem, info->max);
    count = info->max - info->initial;
    while (count != 0) {
        OSWaitSemaphore(info->sem);
        count--;
    }
    return (s32)info->sem;
}

// TODO: clean up, give variables real names
int fn_803EC394(s32 resource) {
    if (resource == 0) {
        OSReport("prfile2:ERR pfk_delete_semaphore() Invalid Param\n");
        return -2;
    }
    return 0;
}

// TODO: clean up, give variables real names
int fn_803EC3D4(s32 resource) {
    if (resource == 0) {
        OSReport("prfile2:ERR pfk_get_semaphore() Invalid Param\n");
        return -2;
    }
    OSWaitSemaphore((OSSemaphore*)resource);
    return 0;
}

// TODO: clean up, give variables real names
int fn_803EC418(s32 resource) {
    if (resource == 0) {
        OSReport("prfile2:ERR pfk_release_semaphore() Invalid Param\n");
        return -2;
    }
    OSSignalSemaphore((OSSemaphore*)resource);
    return 0;
}

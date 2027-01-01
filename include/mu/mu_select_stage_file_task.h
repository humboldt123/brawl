#pragma once

#include <gf/gf_collection_io.h>
#include <gf/gf_task.h>
#include <types.h>

// The task of the stage selection that lists and loads the custom stage files (module sora_menu_sel_stage). The class is
// only described by the members the decompiled functions touch.
/// Function names come from the sora_menu_sel_stage map.

// HYPOTHESIS: one listed file (the name, then flags).
struct muSelectStageFileInfo {
    char m_name[0x17];
    u8 m_delivery : 1; // 0x17
    u8 m_flags : 7;
};

// HYPOTHESIS: the list of the files of one device.
struct muSelectStageFileList {
    int m_revision;                  // 0x00
    int m_numFile;                   // 0x04
    muSelectStageFileInfo* m_files;  // 0x08
};

// HYPOTHESIS: the data of one stage file that is loaded.
struct muSelectStageFileData {
    int m_state;  // 0x00
    int m_device; // 0x04 the device of the file (0: the NAND, 1: the SD card)
    int m_index;  // 0x08 the index of the file in the list of the device
    u8 m_unkC;    // 0x0C HYPOTHESIS: copied from the summary (non-zero or zero)
    void* m_image;              // 0x10 HYPOTHESIS: the decoded image of the file
    wchar_t m_name[6];          // 0x14
    wchar_t m_comment[0x14];    // 0x20
    u64 m_time;                 // 0x48 the time of the file (the original task is 0x3A0 bytes, so 8-aligned)
    int m_type;                 // 0x50 the type byte of the summary
    u8 m_unk54[0x58 - 0x54];
};

// HYPOTHESIS: the list of the files of one device and whether it can be used.
struct muSelectStageFileListHead {
    u8 m_isUsed : 1;   // 0x00 the device can be used
    u8 m_isListed : 1; //      the files of the device are listed
    u8 m_flags : 6;
    muSelectStageFileList m_list;    // 0x04
};

// HYPOTHESIS: the request to load the data of a stage for the game.
struct muSelectStageEditRequest {
    // HYPOTHESIS: the names of the states.
    enum State {
        State_None = 0,
        State_Requested = 1,
        State_Loading = 2,
    };

    int m_device;
    int m_index;
    State m_state;  // 0x8
    int m_error;    // 0xC 0 loaded, 1 the file could not be read, 2 its data is broken
};

class muSelectStageFileTask : public gfTask {
public:
    enum State {
        State_DevNotReady = 0,
        State_NANDListing = 1,
        State_SDListing = 2,
        State_Loading = 3,
        State_EditDataLoading = 4,
        State_Idle = 5,
    };

    enum Device {
        Device_NAND = 0,
        Device_SD = 1,
        Device_Num = 2,
    };

    enum {
        FileMax = 1000,
        Data_Num = 9,
        ImageSize = 0x12C00,
    };

    int m_state;                     // 0x40
    int m_curData;                   // 0x44
    muSelectStageFileListHead m_lists[Device_Num]; // 0x48 (the listed files of the NAND, then of the SD card)
    gfCollectionIO* m_io;            // 0x68
    u8 m_unk6C[0x70 - 0x6C];
    muSelectStageFileData m_data[Data_Num]; // 0x70
    muSelectStageEditRequest m_edit; // 0x388
    u8 m_devNotReady;                // 0x398 HYPOTHESIS
    u32 m_deviceMask;                // 0x39C the devices whose files are listed (a bit each)

    muSelectStageFileTask();
    virtual void processDefault();
    virtual ~muSelectStageFileTask();
    void exit();
    void cancelAllLoadFileData();
    int makeFileList(int device, u32 count, const char* names);
    int getFileListRevesion(int device);
    int getNumFile(int device);
    int loadFileData(int device, int index); // returns the slot of the data (-1: none is free)
    int isDeliveryData(int device, int index);
    const char* getFileName(int device, int index);
    void deleteAllFileData();
    void deleteFileData(int index);
    void copyFileData(gfCollSummaryStageEdit* summary, int device, int index, muSelectStageFileData* data);
    muSelectStageFileData* getFileData(int index);
    int isDropReady();

    // What the task does in each state: the start of the state, and every frame (returns the next state).
    static int mainStepDevNotReady(muSelectStageFileTask* task);
    static void initStepNANDListing(muSelectStageFileTask* task);
    static int mainStepNANDListing(muSelectStageFileTask* task);
    static void initStepSDListing(muSelectStageFileTask* task);
    static int mainStepSDListing(muSelectStageFileTask* task);
    static void initStepLoading(muSelectStageFileTask* task);
    static int mainStepLoading(muSelectStageFileTask* task);
    static void initStepEditDataLoading(muSelectStageFileTask* task);
    static int mainStepEditDataLoading(muSelectStageFileTask* task);

    gfCollectionIO* getIO() { return m_io; }

    void changeState(int state);

    // HYPOTHESIS: an inline helper (no symbol): starts to load the data of a stage for the game when no load is running.
    void requestEdit(int device, int index) {
        if (m_edit.m_state == muSelectStageEditRequest::State_None) {
            m_edit.m_state = muSelectStageEditRequest::State_Requested;
            m_edit.m_device = device;
            m_edit.m_index = index;
        }
    }

    muSelectStageFileList* getList(int device) {
        return &m_lists[device].m_list;
    }
};

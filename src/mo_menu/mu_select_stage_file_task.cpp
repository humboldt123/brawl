#include <gf/gf_collection_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_stage_edit_data.h>
#include <mu/mu_select_stage_file_task.h>
#include <mu/mu_stage_table.h>
#include <nt/nt_etc_file.h>
#include <revolution/OS.h>
#include <string.h>
#include <types.h>

// The task of the stage selection that lists and loads the custom stage files (module sora_menu_sel_stage), and the
// table of the stages on the pages of the stage selection.

// HYPOTHESIS: the state of the SD card drive that gfCollectionIO keeps (main module).
struct gfDriveState {
    u8 m_isReady;
    int m_status;   // 0x4
    int m_unk8;
    int m_unkC;
};
extern "C" gfDriveState lbl_80423690;

// gfCollectionIO::isDropReady()
extern "C" int fn_800390C8(gfCollectionIO* io);

// A section of a saved file; the functions are in the main module (constructor, setSection, destructor).
class nteSection {
public:
    void* m_data;
    int m_unk4;

    void* extractData(Heaps::HeapType heap);
};
extern "C" nteSection* fn_80153488(nteSection* section);
extern "C" int fn_80153504(nteSection* section, void* data);
extern "C" void fn_80153498(nteSection* section, int flags);

muSelectStageFileTask::muSelectStageFileTask()
    : gfTask("muSelectStageFileTask", gfTask::Category_Menu, 15, 8, true),
      m_state(State_DevNotReady),
      m_curData(0),
      m_io(NULL),
      m_devNotReady(0) {
    int maxFiles[Device_Num] = {FileMax, FileMax};
    unk2C_b1 = false;
    memset(m_lists, 0, sizeof(m_lists));
    for (int i = 0; i < Device_Num; i++) {
        m_lists[i].m_list.m_files = static_cast<muSelectStageFileInfo*>(
            gfHeapManager::alloc(Heaps::MenuInstance, maxFiles[i] * sizeof(muSelectStageFileInfo)));
    }
    memset(m_data, 0, sizeof(m_data));
    for (int i = 0; i < Data_Num; i++) {
        m_data[i].m_image = gfHeapManager::alloc(Heaps::MenuInstance, ImageSize, 32);
    }
    memset(&m_edit, 0, sizeof(m_edit));
    m_io = new (Heaps::MenuInstance) gfCollectionIO(Heaps::MenuInstance);
}

muSelectStageFileTask::~muSelectStageFileTask() {
    for (int i = 0; i < Data_Num; i++) {
        if (m_data[i].m_image != NULL) {
            gfHeapManager::free(m_data[i].m_image);
        }
    }
    for (int i = 0; i < Device_Num; i++) {
        if (m_lists[i].m_list.m_files != NULL) {
            gfHeapManager::free(m_lists[i].m_list.m_files);
        }
    }
}

void muSelectStageFileTask::exit() {
    if (m_io != NULL) {
        m_io->exit();
        m_io = NULL;
    }
    gfTask::exit();
}

// BYTES: processDefault calls the function in the original.
extern "C" gfDriveState* fn_11_7870() __attribute__((never_inline));
extern "C" gfDriveState* fn_11_7870() {
    return &lbl_80423690;
}

// What a state does when it starts, and in every frame (it returns the next state).
struct muSelectStageFileTaskStep {
    void (*m_init)(muSelectStageFileTask* task);
    int (*m_main)(muSelectStageFileTask* task);
};

static const muSelectStageFileTaskStep s_steps[] = {
    {NULL, muSelectStageFileTask::mainStepDevNotReady},
    {muSelectStageFileTask::initStepNANDListing, muSelectStageFileTask::mainStepNANDListing},
    {muSelectStageFileTask::initStepSDListing, muSelectStageFileTask::mainStepSDListing},
    {muSelectStageFileTask::initStepLoading, muSelectStageFileTask::mainStepLoading},
    {muSelectStageFileTask::initStepEditDataLoading, muSelectStageFileTask::mainStepEditDataLoading},
    {NULL, NULL},
};

inline void muSelectStageFileTask::changeState(int state) {
    m_state = state;
    if (s_steps[state].m_init != NULL) {
        s_steps[state].m_init(this);
    }
}

void muSelectStageFileTask::processDefault() {
    // HYPOTHESIS: the card can be used while it is in the slot and no request runs on it.
    int isReady = 0;
    gfDriveState* drive = fn_11_7870();
    if (drive->m_isReady != 0 && (drive->m_status == 0 || drive->m_status == 2)) {
        isReady = 1;
    }
    m_lists[Device_SD].m_isUsed = isReady;
    int state = m_state;
    const muSelectStageFileTaskStep* step = &s_steps[state];
    if (step->m_main != NULL) {
        int next = step->m_main(this);
        if (next != state) {
            changeState(next);
        }
    }
    if (m_state != State_Idle) {
        return;
    }
    if (m_edit.m_state == 1) {
        if (m_edit.m_index < 0 || m_edit.m_index >= m_lists[m_edit.m_device].m_list.m_numFile) {
            m_edit.m_state = 0;
            m_edit.m_error = 1;
        } else {
            changeState(State_EditDataLoading);
            return;
        }
    }
    if (!m_devNotReady) {
        if (!m_lists[Device_SD].m_isUsed && m_lists[Device_SD].m_isListed == 1) {
            muSelectStageFileListHead* list = &m_lists[Device_SD];
            list->m_list.m_numFile = 0;
            list->m_isListed = 0;
            muSelectStageFileData* data = m_data;
            for (int i = 0; i < Data_Num; i++, data++) {
                if (data->m_device == Device_SD && data->m_state != 0) {
                    data->m_state = 0;
                }
            }
            list->m_isListed = 0;
            list->m_list.m_revision++;
        }
        for (int i = 0; i < Device_Num; i++) {
            if ((m_deviceMask & (1 << i)) && m_lists[i].m_isUsed == 1 && !m_lists[i].m_isListed) {
                int next = i == Device_NAND ? State_NANDListing : State_SDListing;
                changeState(next);
                return;
            }
        }
    }
    for (int i = 0; i < Data_Num; i++) {
        if (m_data[i].m_state == 1) {
            m_curData = i;
            changeState(State_Loading);
            return;
        }
    }
}

void muSelectStageFileTask::cancelAllLoadFileData() {
    muSelectStageFileData* data = &m_data[1];
    for (int i = 1; i < 9; i++, data++) {
        if (data->m_state == 1) {
            data->m_state = 0;
        }
    }
}

// Fills the list of a device with the names that follow each other in `names`; returns the number of files.
int muSelectStageFileTask::makeFileList(int device, u32 count, const char* names) {
    muSelectStageFileListHead* list = &m_lists[device];
    muSelectStageFileInfo* file;
    int num = 0;
    u32 i;
    int isDeliveryFound = 0;
    for (i = 0; i < count && num < FileMax; i++) {
        int length = strlen(names);
        if (length <= 22) {
            file = &list->m_list.m_files[num];
            strcpy(file->m_name, names);
            file->m_delivery = 0;
            if (device == Device_NAND && !isDeliveryFound &&
                strcmp(names, gfCollectionIO::getDeliveryFileName(3)) == 0) {
                isDeliveryFound = 1;
                file->m_delivery = 1;
            }
            num++;
        }
        names += length + 1;
    }
    return num;
}

int muSelectStageFileTask::getFileListRevesion(int device) {
    return getList(device)->m_revision;
}

int muSelectStageFileTask::getNumFile(int device) {
    return getList(device)->m_numFile;
}

// Slot 0 is not given out here.
int muSelectStageFileTask::loadFileData(int device, int index) {
    int slot;
    muSelectStageFileData* data = &m_data[1];
    for (slot = 1; slot < Data_Num; slot++, data++) {
        if (data->m_state == 0) {
            break;
        }
    }
    if (slot >= Data_Num) {
        return -1;
    }
    data->m_state = 1;
    data->m_device = device;
    data->m_index = index;
    return slot;
}

int muSelectStageFileTask::isDeliveryData(int device, int index) {
    return getList(device)->m_files[index].m_delivery == 1;
}

const char* muSelectStageFileTask::getFileName(int device, int index) {
    return getList(device)->m_files[index].m_name;
}

void muSelectStageFileTask::deleteAllFileData() {
    for (int i = 0; i < 9; i++) {
        deleteFileData(i);
    }
}

void muSelectStageFileTask::deleteFileData(int index) {
    if (m_data[index].m_state == 2) {
        m_data[index].m_state = 5;
    } else {
        m_data[index].m_state = 0;
    }
}

// The JPEG decoder of TMCC (tmcc_jpeg_api.c).
extern "C" int fn_802608BC(void* work, void* data, u32 size, void* out, u32 outSize, u8 type, u8 depth, u32 mode);

void muSelectStageFileTask::copyFileData(gfCollSummaryStageEdit* summary, int device, int index,
                                         muSelectStageFileData* data) {
    u8 work[0x1C00];
    OSCalendarTime time;
    const char* name = m_lists[device].m_list.m_files[index].m_name;
    int type = summary->m_type;
    int kind;
    if (type == 3) {
        kind = 2;
    } else if (name[5] == '0' && name[6] == '0') {
        kind = 1;
    } else {
        kind = 0;
    }
    switch (kind) {
    case 2:
        memset(&time, 0, sizeof(time));
        g_GameGlobal->getLanguage();
        time.year = 2008;
        time.month = 0;
        time.mday = 1;
        time.hour = 0;
        time.min = 0;
        data->m_time = OSCalendarTimeToTicks(&time);
        break;
    case 1:
        data->m_time = summary->m_time;
        break;
    case 0:
    default:
        memset(&time, 0, sizeof(time));
        time.year = (name[3] - '0') * 10 + (name[4] - '0') + 2000;
        time.month = (name[5] - '0') * 10 + (name[6] - '0') - 1;
        time.mday = (name[7] - '0') * 10 + (name[8] - '0');
        time.hour = (name[10] - '0') * 10 + (name[11] - '0');
        time.min = (name[12] - '0') * 10 + (name[13] - '0');
        data->m_time = OSCalendarTimeToTicks(&time);
        break;
    }
    if (type == 1) {
        wchar_t* dst;
        const wchar_t* src = summary->m_name;
        dst = data->m_name;
        wchar_t c;
        for (int i = 0; (c = *src) != 0 && i < 5; i++) {
            *dst = c;
            src++;
            dst++;
        }
        *dst = 0;
    } else {
        data->m_name[0] = 0;
    }
    wchar_t* dst;
    const wchar_t* src = summary->m_comment;
    dst = data->m_comment;
    wchar_t c;
    for (int i = 0; (c = *src) != 0 && i < 0x10; i++) {
        *dst = c;
        src++;
        dst++;
    }
    *dst = 0;
    fn_802608BC(work, summary->unk80, summary->m_dataSize, data->m_image, 0x12C00, 6, 1, 0);
    DCFlushRange(data->m_image, 0x12C00);
    data->m_unkC = summary->m_unk78 != 0;
    data->m_type = type;
}

muSelectStageFileData* muSelectStageFileTask::getFileData(int index) {
    return &m_data[index];
}

int muSelectStageFileTask::isDropReady() {
    if (m_state != State_Idle) {
        return 0;
    }
    return fn_800390C8(m_io);
}

int muSelectStageFileTask::mainStepDevNotReady(muSelectStageFileTask* task) {
    if (lbl_80423690.m_isReady != 0) {
        return State_Idle;
    }
    return task->m_state;
}

void muSelectStageFileTask::initStepNANDListing(muSelectStageFileTask* task) {
    task->m_io->requestListVF(3);
}

int muSelectStageFileTask::mainStepNANDListing(muSelectStageFileTask* task) {
    gfCollectionIO* io = task->m_io;
    if (!io->m_isReady) {
        return task->m_state;
    }
    if (io->m_result == 0 && !task->m_devNotReady) {
        // MATCH-ONLY: volatile keeps the loads of the list behind the stores.
        volatile muSelectStageFileListHead* list = &task->m_lists[Device_NAND];
        list->m_list.m_numFile = task->makeFileList(Device_NAND, io->m_listCount, io->m_listData);
        list->m_isListed = 1;
        list->m_list.m_revision++;
    }
    if (io->m_listData != NULL) {
        gfHeapManager::free(io->m_listData);
    }
    return State_Idle;
}

void muSelectStageFileTask::initStepSDListing(muSelectStageFileTask* task) {
    task->m_io->requestListSD(3);
}

int muSelectStageFileTask::mainStepSDListing(muSelectStageFileTask* task) {
    // MATCH-ONLY: as in mainStepNANDListing.
    volatile muSelectStageFileListHead* list = &task->m_lists[Device_SD];
    gfCollectionIO* io = task->m_io;
    if (!io->m_isReady) {
        return task->m_state;
    }
    if (io->m_result == 0) {
        if (!task->m_devNotReady) {
            list->m_list.m_numFile = task->makeFileList(Device_SD, io->m_listCount, io->m_listData);
            list->m_isListed = 1;
            list->m_list.m_revision++;
        }
        if (io->m_listData != NULL) {
            gfHeapManager::free(io->m_listData);
        }
    }
    return State_Idle;
}

void muSelectStageFileTask::initStepLoading(muSelectStageFileTask* task) {
    muSelectStageFileData* data = &task->m_data[task->m_curData];
    data->m_state = 2;
    int device = data->m_device;
    const char* name = task->getFileName(device, data->m_index);
    if (device == Device_SD) {
        task->m_io->requestSummarySD(3, name);
    } else {
        task->m_io->requestSummaryVF(3, name);
    }
}

int muSelectStageFileTask::mainStepLoading(muSelectStageFileTask* task) {
    gfCollectionIO* io = task->m_io;
    int cur = task->m_curData;
    if (!io->m_isReady) {
        return task->m_state;
    }
    muSelectStageFileData* data = &task->m_data[cur];
    int failed = 1;
    if (io->m_result == 0) {
        if (io->unkEC == 6) {
            gfCollSummaryCommon* summary = io->m_summary;
            task->copyFileData(static_cast<gfCollSummaryStageEdit*>(summary), data->m_device, data->m_index, data);
            delete summary;
            failed = 0;
        }
    }
    if (data->m_state == 5) {
        data->m_state = 0;
    } else {
        int state = 3;
        if (failed) {
            state = 4;
        }
        data->m_state = state;
    }
    return State_Idle;
}

void muSelectStageFileTask::initStepEditDataLoading(muSelectStageFileTask* task) {
    int device = task->m_edit.m_device;
    const char* name = task->getFileName(device, task->m_edit.m_index);
    if (device == Device_SD) {
        task->m_io->requestLoadSD(3, name);
    } else {
        task->m_io->requestLoadVF(3, name);
    }
    task->m_edit.m_state = 2;
}

int muSelectStageFileTask::mainStepEditDataLoading(muSelectStageFileTask* task) {
    gfCollectionIO* io = task->m_io;
    if (!io->m_isReady) {
        return task->m_state;
    }
    nteSection* section;
    int error;
    switch (io->m_result) {
    case 0: {
        section = static_cast<nteSection*>(operator new(sizeof(nteSection), Heaps::MenuInstance));
        if (section != NULL) {
            section = fn_80153488(section);
        }
        fn_80153504(section, io->m_listData);
        error = 2;
        nteFileDataStage* stage = static_cast<nteFileDataStage*>(section->extractData(Heaps::MenuResource));
        if (stage != NULL) {
            // The payload follows the header of the data block.
            const u8* data = stage->unkC + 0x34;
            if (*reinterpret_cast<const u32*>(data) == *reinterpret_cast<const u32*>("ED01")) {
                memcpy(g_GameGlobal->m_stageEditData, data, offsetof(gmStageEditData, m_unk2470));
                error = 0;
            }
            delete stage;
        }
        fn_80153498(section, 1);
        gfHeapManager::free(io->m_listData);
        break;
    }
    case 6:
        error = 2;
        break;
    case 4:
    default:
        error = 1;
        break;
    }
    task->m_edit.m_error = error;
    task->m_edit.m_state = 0;
    return State_Idle;
}

// The stages on the pages of the stage selection, in the order of the icons.
static MuStageTblEntry s_brawlStages[] = {
    {0x00, 0x8000}, {0x01, 0x8000}, {0x02, 0x8000}, {0x03, 0x8000}, {0x04, 0x8000}, {0x05, 0x8000},
    {0x07, 0x8000}, {0x09, 0x8000}, {0x08, 0x8000}, {0x0A, 0x8000}, {0x0B, 0x8000}, {0x0C, 0x8000},
    {0x0D, 0x8000}, {0x0E, 0x8000}, {0x0F, 0x8000}, {0x10, 0x8000}, {0x11, 0x8000}, {0x14, 0x8000},
    {0x15, 0x8000}, {0x16, 0x8000}, {0x1A, 0x8000}, {0x19, 0x8000}, {0x12, 0x8000}, {0x17, 0x8000},
    {0x06, 0x8000}, {0x18, 0x8000}, {0x13, 0x8000}, {0x1D, 0x8000}, {0x1E, 0x8000}, {0x1B, 0x8000},
    {0x1C, 0x8000},
};

static MuStageTblEntry s_meleeStages[] = {
    {0x1F, 0x8000}, {0x20, 0x8000}, {0x21, 0x8000}, {0x22, 0x8000}, {0x25, 0x8000}, {0x24, 0x8000},
    {0x23, 0x8000}, {0x26, 0x8000}, {0x27, 0x8000}, {0x28, 0x8000},
};

static MuStageTblEntry s_customStages[] = {
    {0x01, 0x8000},
};

static const MuStageTblPage s_stagePages[] = {
    {s_brawlStages, ARRAY_SIZE(s_brawlStages)},
    {s_meleeStages, ARRAY_SIZE(s_meleeStages)},
    {s_customStages, ARRAY_SIZE(s_customStages)},
};

int MuStageTblPage::MuStageTblAcces_GetNumStageInPage(int page) {
    return s_stagePages[page].m_num;
}

int MuStageTblPage::MuStageTblAcces_GetStageKind(int page, int index) {
    return s_stagePages[page].m_stages[index].m_stageKind;
}

int MuStageTblPage::MuStageTblAcces_GetForceExistFlag(int page, int index) {
    return 0;
}

#define MU_NOTICE_WND_SELECTED_BOOL // m_selected is a bool
#include <types.h>

#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_shutdown_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <memory.h>
#include <nw4r/g3d/g3d_anmtexpat.h>
#include <nw4r/g3d/g3d_anmvis.h>
#include <revolution/NAND/NANDCheck.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>

#include <mu/mu_vc_trial.h>
#include <st/st_decentralization_nand_loader.h>

// muMenuController::getPadStatus(merge...): the pad status of the pads of the controller, merged (main.dol, no name).
extern "C" gfPadStatus fn_800B9F90(muMenuController* controller, int unk);


// A name that is put together from a text and numbers; each step works on a copy.
// HYPOTHESIS: the sizes (17, 33 and 65 letters with the end) follow from how the compiler copies the names around.
template <int N>
struct muVCTrialName {
    char m_str[N];

    // MATCH-ONLY: reference parameters here and in operator+ keep the native load order.
    muVCTrialName(const char* const& str) {
        m_str[0] = '\0';
        strcat(m_str, str);
    }
    // The name with the separator before the number of an animation.
    muVCTrialName separated() const {
        muVCTrialName name = *this;
        strcat(name.m_str, "__");
        return name;
    }
    // The name with a number appended.
    friend muVCTrialName operator+(muVCTrialName name, const int& no) {
        char* end = name.m_str + strlen(name.m_str);
        sprintf(end, "%d", no);
        return name;
    }
};

// A text of the message file: where it is and how long it is.
struct muVCTrialMsgText {
    const char* m_text;
    int m_size;

    muVCTrialMsgText(MuMsg* msg, u32 index) { m_text = msg->getMsgData(index, &m_size); }
};

// A text that is put together from several texts of the message file.
template <int N>
struct muVCTrialText {
    char m_data[N];
    int m_size;

    muVCTrialText() : m_size(0) { }
    void append(const char* text, u32 size) {
        char* dst = m_data + m_size;
        int used = m_size;
        memcpy(dst, text, size);
        m_size = used + size;
    }
    void append(const muVCTrialMsgText& text) { append(text.m_text, text.m_size); }
    // Appends a text, a string and another text.
    void append(const muVCTrialMsgText& before, const char* str, const muVCTrialMsgText& after) {
        append(before);
        muVCTrialName<65> name(str);
        append(name.m_str, strlen(name.m_str));
        append(after);
    }
    // Appends three texts.
    void append(const muVCTrialMsgText& first, const muVCTrialMsgText& second, const muVCTrialMsgText& third) {
        append(first);
        append(second);
        append(third);
    }
};

// The name of the model of an object (from the resource of the model), which the names of its animations start with.
static inline const char* getMdlName(MuObject* object) {
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    return data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
}

// HYPOTHESIS: an object of sora_scene's loader is reset from it (nothing writes it).
// BYTES: the words are in .data (in front of the titles), as an explicitly initialized object is with this pragma.
#pragma explicit_zero_data on
static u32 sNullWork[2] = { 0, 0 };
#pragma explicit_zero_data reset

// The titles of the vault (the flags are set from the save data when the menu is made).
static muVCTrialTask::Title sTitles[muVCTrialTask::NumTitles] = {
    { 0x0D, 0, 40, 2.0f },
    { 0x0E, 0, 60, 3.0f },
    { 0x0F, 0, 30, 1.0f },
    { 0x10, 2, 180, 5.0f },
    { 0x11, 1, 120, 4.0f },
    { 0x12, 1, 90, 6.0f },
    { 0x13, 0, 90, 10.0f },
    { 0x14, 2, 40, 8.0f },
    { 0x15, 2, 120, 9.0f },
    { 0x16, 0, 120, 11.0f },
    { 0x17, 0, 120, 11.0f },
    { 0x18, 2, 300, 12.0f },
    { 0x19, 2, 0, 0.0f },
    { 0x1A, 3, 180, 13.0f },
    { 0x1B, 3, 300, 14.0f },
    { 0x1C, 2, 180, 7.0f },
};


inline const muVCTrialTask::Title& muVCTrialTask::getCurTitle() const {
    return sTitles[m_titles[m_page * NumPanels + m_cursor]];
}

muVCTrialTask* muVCTrialTask::create(const Param* param) {
    return new (Heaps::MenuInstance) muVCTrialTask(param);
}

int muVCTrialTask::getPlaySec(int title) {
    return sTitles[title].m_playSec;
}

// MATCH-ONLY: Keep the title flag copy in two iterations of eight entries.
#pragma push
#pragma opt_unroll_loops off
muVCTrialTask::muVCTrialTask(const Param* param)
    : StandardMenu("VCTrial", 0xF0, Heaps::MenuResource), m_isEnd(0), m_cursor(0), m_wait(0), m_state(State_Start),
      m_page(0), m_numTitles(0), m_selected(-1), m_initTitle(param->m_title), m_pageAnim(1), m_isNandFull(false),
      m_nandWait(0), m_unk22C(0), m_unk230(0) {
    m_unk42_5 = true;
    m_notices[0] = -1;
    for (int i = 0; i < NumTitles; i++) {
        sTitles[i].m_flags = param->m_titleFlags[i];
    }
}
#pragma pop

muVCTrialTask::~muVCTrialTask() {
    m_msg->detachMuObject(m_info.get());
}

void muVCTrialTask::initTitles() {
    const int order[NumShownTitles] = { 2, 0, 1, 4, 5, 7, 8, 6, 9, 3, 13, 14 };
    m_numTitles = 0;
    for (int i = 0; i < NumShownTitles; i++) {
        int title = order[i];
        if (sTitles[title].m_flags.m_isAvailable) {
            m_titles[m_numTitles++] = title;
        }
    }
    int pos = 0;
    if (m_initTitle != -1) {
        for (int i = 0; m_initTitle != order[i]; i++) {
            if (sTitles[order[i]].m_flags.m_isAvailable) {
                pos++;
            }
        }
    }
    m_cursor = -1;
    m_page = -1;
    setPage(pos % NumPanels, pos / NumPanels);
}

void muVCTrialTask::loadResource() {
    m_wndRes.request("/menu/cmnwindow/wifi_notice_wnd.brres", Heaps::MenuResource, 0);
    m_resFile.request("/menu/collection/trial.brres", Heaps::MenuResource, 0);
    m_msgFile.request("/menu/msg/vc_trial.msbin", Heaps::MenuResource, 0);
}

// Changes an animation of an object to the one that is named after its model, the separator and the number.
static inline void changeNode(MuObject* const& object, int no) {
    object->changeNodeAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

static inline void changeVis(MuObject* const& object, int no) {
    object->changeVisAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

static inline void changeTexPat(MuObject* const& object, int no) {
    object->changeTexPatAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

static inline void changeClr(MuObject* const& object, int no) {
    object->changeClrAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

#pragma push
#pragma opt_dead_assignments off
void muVCTrialTask::createModel() {
    muVCTrialName<17> pos("pos0");
    gfSceneRoot* root = g_gfSceneRoot;

    m_bg.reset(MuObject::create(&m_resFile, "MenTrial0000_TopN", 0x10, NULL, Heaps::MenuInstance));
    root->add(gfSceneRoot::Layer_Info, m_bg->m_sceneModel);

    m_info.reset(MuObject::create(&m_resFile, "MenTrial0001_TopN", 0x11, NULL, Heaps::MenuInstance));
    changeNode(m_info.get(), 0);
    changeVis(m_info.get(), 0);
    m_info->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);

    nw4r::g3d::ScnMdl* infoMdl = m_info->m_sceneModel;
    nw4r::g3d::ScnMdlExpand* expand = nw4r::g3d::ScnMdlExpand::Construct(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 0x10, infoMdl);
    m_expand.reset(expand);
    // BYTES: gfSceneRoot::add takes a ScnMdl (the symbol says so); the original passes the expanded group to it.
    root->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(expand));

    for (u32 i = 0; i < NumPanels; i++) {
        muAutoPtr<MuObject>& slot = m_panels[i];
        slot.reset(MuObject::create(&m_resFile, "MenTrial0002_TopN", 0x12, NULL, Heaps::MenuInstance));
        changeTexPat(slot.get(), 0);
        slot->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        changeVis(slot.get(), 0);
        slot->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    }

    int iconFrames[NumIcons] = { 1, 2, 3 };
    for (u32 i = 0; i < NumIcons; i++) {
        muAutoPtr<MuObject>& slot = m_icons[i];
        slot.reset(MuObject::create(&m_resFile, "MenTrial0003_TopN", 0x12, NULL, Heaps::MenuInstance));
        muVCTrialName<17> node = pos + (int)(i + NumPanels);
        m_expand->PushBack(slot->m_sceneModel, node.m_str);
        changeTexPat(slot.get(), 0);
        slot->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        slot->setFrameTex(iconFrames[i]);
    }

    m_cursorObj.reset(MuObject::create(&m_resFile, "MenTrial0004_TopN", 0x11, NULL, Heaps::MenuInstance));
    MuObject* cursor = m_cursorObj.get();
    changeClr(cursor, 0);

    m_loading.reset(MuObject::create(&m_resFile, "MenTrialLoading_TopN", 0x1C, NULL, Heaps::MenuInstance));
    MuObject* loading = m_loading.get();
    changeNode(loading, 0);
    loading = m_loading.get();
    changeVis(loading, 0);

    m_wait = m_info->getNodeAnimLength();

    m_msg.reset(MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource));
    m_msg->allocMsgBuf(0x100, 3);
    void* buffer = m_msgFile.m_handle.getBuffer();
    m_msg->setMsgData(buffer);
    for (int i = 0; i < 3; i++) {
        m_msg->attachScnMdlSimple(i, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_info->m_sceneModel), i, 0.0625f);
        m_msg->setAlignMode(i, MuMsg::Align_Left);
        m_msg->setFontColor(i, 0, 0, 0, 0xFF);
        m_msg->setEdgeEnable(i, false);
        m_msg->setEdge(i, 0, 0, 0, 2.0f);
    }
    initTitles();
}
#pragma pop

void muVCTrialTask::dispInfo() {
    const Title& title = sTitles[getCurTitleNo()];
    int console = 0;
    switch (title.m_console) {
    case Console_NES:
        console = 0;
        break;
    case Console_SNES:
        console = 1;
        break;
    case Console_N64:
        console = 2;
        break;
    case Console_Unk3:
        console = 3;
        break;
    }
    m_msg->printIndex(0, console, NULL);
    m_msg->printIndex(1, title.m_nameMsg, NULL);

    char time[0x20];
    sprintf(time, "%d:%02d", title.m_playSec / 60, title.m_playSec % 60);
    muVCTrialText<0x40> text;
    text.append(muVCTrialMsgText(m_msg.get(), 4), time, muVCTrialMsgText(m_msg.get(), 5));
    m_msg->printData(2, text.m_data, text.m_size);
}

// The titles of the first two consoles are played on a Wii Remote.
static inline int usesWiiRemote(int console) {
    return console == muVCTrialTask::Console_NES || console == muVCTrialTask::Console_SNES;
}

// MATCH-ONLY: the model pointer goes through a named local.
static inline nw4r::g3d::ScnMdl* getSceneModelOf(MuObject* obj) {
    nw4r::g3d::ScnMdl* mdl = obj->m_sceneModel;
    return mdl;
}
void muVCTrialTask::setPage(int cursor, int page) {
    muVCTrialName<33> pos("pos0");
    if (page != m_page) {
        if (m_page >= 0) {
            if (page < m_page) {
                // MATCH-ONLY: the reference bindings of info here and below, and of the name and number above, keep the native load order.
                MuObject* const& info = m_info.get();
                changeClr(info, 1);
                m_pageAnim = 1;
            } else if (page > m_page) {
                MuObject* const& info = m_info.get();
                changeClr(info, 2);
                m_pageAnim = 2;
            }
            int count = m_numTitles - page * NumPanels;
            if (cursor >= count) {
                if (cursor / NumColumns > 0) {
                    cursor -= NumColumns;
                }
                if (cursor >= count) {
                    cursor = count - 1;
                }
            }
        }
        m_page = page;
        muAutoPtr<MuObject>* panel = m_panels;
        for (u32 i = 0; i < NumPanels; i++, panel++) {
            nw4r::g3d::ScnMdl* mdl = getSceneModelOf(panel->get());
            int index = m_page * NumPanels + i;
            if (index < m_numTitles) {
                const Title& title = sTitles[m_titles[index]];
                if (m_expand.get() != mdl->m_parent) {
                    muVCTrialName<33> node = pos + (int)i;
                    m_expand->PushBack(mdl, node.m_str);
                }
                (*panel)->setFrameVisible(static_cast<int>(title.m_flags.m_isNew));
                (*panel)->setFrameTex(title.m_texFrame);
            } else {
                m_expand->Remove(mdl);
            }
        }
    }

    u32 arrows = 0;
    if (m_page > 0) {
        arrows |= 1;
    }
    if (m_page < (m_numTitles + NumPanels - 1) / NumPanels - 1) {
        arrows |= 2;
    }
    if (!m_info->isClrAnimFinished()) {
        int arrow = 2;
        if (m_pageAnim == 1) {
            arrow = 1;
        }
        arrows |= arrow;
    }
    m_info->setFrameVisible(arrows);

    int count = m_numTitles - m_page * NumPanels;
    if (cursor >= count) {
        int row = cursor / NumColumns;
        if (row == m_cursor / NumColumns) {
            if (row > 0) {
                cursor -= NumColumns;
            } else {
                cursor = m_cursor;
            }
        } else {
            cursor -= NumColumns;
            if (row == (count - 1) / NumColumns) {
                cursor = count - 1;
            }
        }
    }

    if (m_cursor != cursor) {
        m_cursor = cursor;
        nw4r::g3d::ScnMdl* mdl = m_cursorObj->m_sceneModel;
        m_expand->Remove(mdl);
        muVCTrialName<33> node = pos + m_cursor;
        m_expand->PushBack(mdl, node.m_str);
        bool usesRemote = usesWiiRemote(sTitles[getCurTitleNo()].m_console);
        m_icons[0]->setFrameTex(static_cast<int>(usesRemote));
    }
    dispInfo();
}

void muVCTrialTask::update() {
    main();
}

// The "played" flags of the titles, as numbers of the entries behind GameGlobal::getHideEtcAppFlag (two bits each).
// HYPOTHESIS: the original names are not known; EtcAppFlag_Num also stands for "no flag".
enum EtcAppFlag {
    EtcAppFlag_PlayedTitle8 = 12,
    EtcAppFlag_PlayedTitle14 = 13,
    EtcAppFlag_PlayedTitle2 = 14,
    EtcAppFlag_PlayedTitle6 = 15,
    EtcAppFlag_PlayedTitle7 = 16,
    EtcAppFlag_Num = 17
};

// HYPOTHESIS: inline helpers for a bit set that is kept in words.
static inline bool isBitOn(u32* words, const int& bit) {
    return (words[bit / 32] & (1 << (bit % 32))) != 0;
}

static inline void setBitOn(u32* words, const int& bit) {
    words[bit / 32] |= 1 << (bit % 32);
}

// Sets the "played" flag of a title in the save data (the flags have two bits for each entry); false if it was set.
// HYPOTHESIS: an inline helper of GameGlobal.
static inline bool setPlayedFlag(const int& no, EtcAppFlag noFlag) {
    if (no == noFlag) {
        return false;
    }
    u32* flags = reinterpret_cast<u32*>(g_GameGlobal->getHideEtcAppFlag());
    if (isBitOn(flags, no * 2)) {
        return false;
    }
    setBitOn(flags, no * 2);
    return true;
}

// Checks that the save data of the trial fits on the Wii system memory; false while the check is busy.
static inline bool checkNand(bool* isFull) {
    u32 answer;
    s32 result = NANDCheck(1, 4, &answer);
    if (result == NAND_RESULT_BUSY) {
        return false;
    }
    *isFull = result != NAND_RESULT_OK || (answer & (NAND_CHECK_TOO_MANY_USER_BLOCKS | NAND_CHECK_TOO_MANY_USER_FILES)) != 0;
    return true;
}

// The notice that asks if the title is to be started: the name of the title stands in the text.
static inline muNoticeWndTask* createTitleNotice(muVCTrialTask* task, bool isQuestion, int nameMsg, nw4r::g3d::ScnGroup* group) {
    muVCTrialText<0x200> text;
    text.append(muVCTrialMsgText(task->m_msg.get(), 11), muVCTrialMsgText(task->m_msg.get(), nameMsg),
                muVCTrialMsgText(task->m_msg.get(), 12));
    return fn_800BF048(isQuestion, text.m_data, text.m_size, &task->m_wndRes, group, 0x14, 0, Heaps::MenuInstance,
                      Heaps::MenuResource, 0, 0, 0xF0);
}

// Makes the window for a text of the message file (text 11 is the question).
static inline muNoticeWndTask* createNotice(muVCTrialTask* task, int msg) {
    bool isQuestion = msg == 11;
    nw4r::g3d::ScnGroup* group = g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4;
    muNoticeWndTask* wnd;
    if (msg == 11) {
        wnd = createTitleNotice(task, isQuestion, task->getCurTitle().m_nameMsg, group);
    } else {
        wnd = fn_800BEEB8(isQuestion, task->m_msg->getBinary(), msg, &task->m_wndRes, group, 0x14, 0, Heaps::MenuInstance,
                          Heaps::MenuResource, 0, 0, 0xF0);
    }
    return wnd;
}

inline void muVCTrialTask::openNotice(int msg) {
    m_notice.reset(createNotice(this, msg));
}

// HYPOTHESIS: the original is a coroutine whose states are source lines; it jumps to the line that waits for the next
// frame, so the code below jumps to the label in front of each state instead of setting the state again.
void muVCTrialTask::main() {
    switch (m_state) {
    case State_Start:
        m_state = State_Appear;
    case State_Appear:
        if (--m_wait <= 0) {
            m_nandWait = 0;
            m_state = State_CheckNand;
        }
        break;
    case State_CheckNand:
        if (--m_nandWait > 0) {
            break;
        }
        m_nandWait = 30;
        if (!checkNand(&m_isNandFull)) {
            break;
        }
        if (!m_isNandFull) {
            goto select;
        }
        m_notices[0] = 6;
        m_notices[1] = -1;
        openNotice(m_notices[0]);
        goto noticeOpen;
    select:
        m_state = State_Select;
        break;
    case State_Select:
        if (m_input & 2) {
            decide();
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        } else if (m_input & 4) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            goto leave;
        } else {
            int prev = getCurTitleNo();
            moveCursor();
            if (prev != getCurTitleNo()) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            break;
        }
    noticeOpen:
        m_state = State_NoticeOpen;
        break;
    case State_NoticeOpen:
        m_state = State_Notice;
        break;
    case State_Notice: {
        if (m_notice.get() != NULL) {
            if (m_notice->m_step != 3) {
                break;
            }
            const u8 selected = m_notice->m_selected;
            m_notice.reset(NULL);
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            int i = 0;
            int num = NumNotices - 1;
            while (num-- > 0) {
                m_notices[i] = m_notices[i + 1];
                i++;
            }
            if (m_notices[0] >= 0) {
                openNotice(m_notices[0]);
                goto noticeOpen;
            }
            if (selected == 0) {
                if (!m_isNandFull) {
                    goto select;
                }
                goto leave;
            }
        }
        m_selected = getCurTitleNo();
        m_fade.reset(utility::FadeOutTask::create(Heaps::MenuInstance));
        // The flag in the save data that tells that a title was played.
        // HYPOTHESIS: the "no flag" value is a plain local in the original (the table in .data has 0 in its entries and
        // the code stores it after copying the table).
        EtcAppFlag noFlag = EtcAppFlag_Num;
        EtcAppFlag playedFlags[NumTitles] = {
            noFlag, noFlag, EtcAppFlag_PlayedTitle2, noFlag,
            noFlag, noFlag, EtcAppFlag_PlayedTitle6, EtcAppFlag_PlayedTitle7,
            EtcAppFlag_PlayedTitle8, noFlag, noFlag, noFlag,
            noFlag, noFlag, EtcAppFlag_PlayedTitle14, noFlag
        };
        if (!setPlayedFlag(playedFlags[getCurTitleNo()], noFlag)) {
            goto fadeOut;
        }
        g_gfShutdownManager.unkD = false;
        gmSysSave::create(Heaps::MenuInstance);
        m_state = State_Save;
        break;
    }
    case State_Save:
        if (gmSysSave::s_instance->returnStatus()) {
            gmSysSave::s_instance->destroy();
            g_gfShutdownManager.unkD = true;
            m_state = State_SaveDone;
        }
        break;
    case State_SaveDone:
        m_state = State_SaveDone2;
        break;
    case State_SaveDone2:
    fadeOut:
        m_state = State_FadeOut;
        break;
    case State_FadeOut:
        if (m_fade.get() == NULL) {
            goto end;
        }
        if (m_fade->isFinish()) {
            goto end;
        }
        return;
    leave:
        m_state = State_Leave;
        break;
    case State_Leave: {
        stDecentralizationNandLoader* loader = lbl_1_bss_20;
        loader->m_unk30 = 0;
        loader->m_handle0.m_id = sNullWork[0];
        loader->m_handle0.m_val = 0;
        loader->m_handle1.m_id = sNullWork[0];
        loader->m_handle1.m_val = 0;
        if (!lbl_1_bss_20->m_isLoaded[2]) {
            nw4r::g3d::ScnGroup* group = g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4;
            group->Insert(group->Size(), m_loading->m_sceneModel);
        }
        m_state = State_Loading;
        break;
    }
    case State_Loading:
        lbl_1_bss_20->loadFiles(3, Heaps::InfoExtraResource, Heaps::MenuResource);
        if (!lbl_1_bss_20->m_isLoaded[2]) {
            break;
        }
    end:
        m_state = State_End;
        break;
    case State_End:
        m_isEnd = 1;
        break;
    }
}

void muVCTrialTask::moveCursor() {
    // HYPOTHESIS: the merged pad status is not used.
    gfPadStatus pad = fn_800B9F90(&m_controller, 0);
    u32 trigger;
    int cursor = m_cursor;
    int row = cursor / NumColumns;
    int column = cursor % NumColumns;
    int numPages = (m_numTitles + NumPanels - 1) / NumPanels;
    trigger = m_controller.m_trigger;
    u32 input = m_input;
    int page = m_page;
    if (input & 8) {
        page = page - 1 > 0 ? page - 1 : 0;
    } else if (input & 0x10) {
        page = page + 1 < numPages - 1 ? page + 1 : numPages - 1;
    } else if (trigger & 1) {
        if (column > 0) {
            column--;
        } else if (page > 0) {
            column = NumColumns - 1;
            page--;
        }
    } else if (trigger & 2) {
        if (column < NumColumns - 1) {
            column++;
        } else if (page < numPages - 1) {
            column = 0;
            page++;
        }
    } else if (trigger & 8) {
        row = row - 1 > 0 ? row - 1 : 0;
    } else if (trigger & 4) {
        row = row + 1 < 1 ? row + 1 : 1;
    }
    setPage(column + row * NumColumns, page);
}

void muVCTrialTask::decide() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0, &pad);
    bool hasPad = pad.m_error == 0;
    m_notices[0] = 9;
    m_notices[1] = 10;
    m_notices[2] = 11;
    m_notices[3] = -1;
    if (!hasPad) {
        gfPadStatus remote;
        g_gfPadSystem->getSysPadStatus(4, &remote);
        switch (sTitles[getCurTitleNo()].m_console) {
        case Console_NES:
        case Console_SNES:
            if (remote.m_error != 0) {
                m_notices[1] = -1;
                m_notices[0] = 7;
            }
            break;
        case Console_N64:
        case Console_Unk3:
            if (remote.m_error != 0 || remote.m_controllerType != 1) {
                m_notices[0] = 8;
                m_notices[1] = -1;
            }
            break;
        }
    }
    openNotice(m_notices[0]);
}

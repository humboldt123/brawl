// BYTES: the selected button of a notice is tested as a bool.
#define MU_NOTICE_WND_SELECTED_BOOL
#define MU_SELCHAR_UNIT_DECLS

#include <mu/mu_select_stage_task.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <math.h>
#include <ms/ms_message.h>
#include <mt/mt_prng.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/mu_scn_mdl_expand.h>
#include <mu/mu_select_stage_file_task.h>
#include <mu/mu_stage_table.h>
#include <mu/mu_wifi_cnt_wnd.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <revolution/GX.h>
#include <revolution/OS.h>
#include <snd/snd_system.h>
#include <nw4r/math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The stage selection screen (module sora_menu_sel_stage).

// muMenu and the stage table (mu_select_stage_file_task.cpp): the names of the map have the wrong parameters.
extern "C" int exchangeMuStageKindToGmHideStageKind__6muMenuFiii(int stage);
extern "C" int exchangeMuStageKindToSrStageKind__6muMenuFiii(int stage);
extern "C" float getStageFrameNo__6muMenuFiii(int stage);
extern "C" int getCharColorNo__6muMenuFii(int selchkind, int fileNo);

// nw4r::g3d::ScnGroup::Construct
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);
// muWifiCntWndTask::create
extern "C" muWifiCntWndTask* fn_800DA15C(int kind, nw4r::g3d::ResFile* resFile, nw4r::g3d::ScnMdlExpand* expand,
                                         const char* node, int drawPriority, int heap, int heap2);
// Functions of the Wi-Fi interface without names: the stage that was chosen, the error that happened (0: none) with its
// code, the state of the entry of others (0..7), the request of a player to join, the number of players that wait.
extern "C" void fn_800CA73C(muWifiInterfaceTask* wifi, int stage);
extern "C" int fn_800CBCB0(muWifiInterfaceTask* wifi, int* errorCode);
extern "C" int fn_800CCA9C(muWifiInterfaceTask* wifi, int* errorIndex, int* errorCode);
extern "C" int fn_800D4EF0(muWifiInterfaceTask* wifi, wchar_t* name, u8* aid, int* player);
extern "C" int fn_800CA18C(muWifiInterfaceTask* wifi);

extern u8 lbl_8059E742; // the console number of this machine in the online game (0xFF: none)
extern mtRand lbl_805A0420;

// BYTES: the original calls both out of line.
extern "C" u8 getMyAID__7NetworkFv() __attribute__((never_inline));
extern "C" muSelectStageFileTask* fn_11_7590(int arg) __attribute__((never_inline));
extern "C" void qsort(void* base, size_t num, size_t size, int (*compare)(const void*, const void*));
extern "C" int editListCompare__17muSelectStageTaskFv(const void* a, const void* b);

// The task that lists and loads the custom stage files (it is created by the screen).
static muSelectStageFileTask* s_fileTask;

// One kind of object of the screen: the name of the model and the range of m_objs it fills.
struct muSelectStageObjInfo {
    const char* m_name;
    u8 m_begin;
    u8 m_end;
    u8 m_priority;                  // the draw priority behind the one of the screen
    u8 m_useTexResFile : 1;
    u8 m_incPriority : 1;
    u8 m_unused : 6;
};

static inline void setThumbAnim(muSelectStageTask* task, int index, int pose);
static inline void setPreviewAnim(muSelectStageTask* task, int pose);
static inline void setBackAnim(muSelectStageTask* task, int pose);

inline void playSE(int id) {
    g_sndSystem->playSE(static_cast<SndID>(id), -1, 0, 0, -1);
}

// HYPOTHESIS: the objects are read through a getter.
static inline MuObject* getObj(const muSelectStageTask* task, int index) {
    return task->m_objs[index];
}

inline u32 muSelectStageTask::getThumbNum(int page) const {
    if (page == 0 || page == 1) {
        return m_thumbs[page].m_count;
    }
    return 0;
}

// The number of the custom stages in the stage table.
enum { Stage_Custom = 0x29 };

inline u8 muSelectStageTask::getThumb(int page, int index) const {
    if (index < 0 || (u32)index >= getThumbNum(page)) {
        return 0xFF;
    }
    return m_thumbs[page].m_entries[index];
}

// The frame of the texture animation with the picture of the stage.
inline float muSelectStageTask::getThumbFrame(int page, int index) const {
    float frame;
    u8 thumb = getThumb(page, index);
    if (thumb != 0xFF) {
        frame = getStageFrameNo__6muMenuFiii(MuStageTblPage::MuStageTblAcces_GetStageKind(page, thumb));
    } else {
        frame = 100.0f;
    }
    return frame;
}

inline int muSelectStageTask::getThumbStage(int page, int index) const {
    u8 thumb = getThumb(page, index);
    if (thumb == 0xFF) {
        return Stage_Custom;
    }
    return MuStageTblPage::MuStageTblAcces_GetStageKind(page, thumb);
}

// The page after `page` that is not empty.
inline int muSelectStageTask::getNextPage(int page) const {
    for (;;) {
        page++;
        if (page >= Page_Num) {
            page = 0;
        }
        if ((u32)page <= 1) {
            if (getThumbNum(page) != 0) {
                break;
            }
        } else if (m_mode == Mode_Normal && m_editNum > 0) {
            break;
        }
    }
    return page;
}

// 0: a stage that can be shown, 1: not loaded, 2: broken.
inline int muSelectStageTask::getEditFileKind(const EditEntry* entry) const {
    if (entry->m_file >= 0) {
        switch (s_fileTask->getFileData(entry->m_file)->m_state) {
        case 3:
            return 0;
        case 4:
            return 2;
        default:
            return 1;
        }
    }
    return 1;
}

// The line of the custom stage with that number in the list of the NAND.
inline int muSelectStageTask::findEditEntry(int index) {
    int num = m_editNum;
    const EditEntry* entry = m_editList;
    for (int i = 0; i < num; i++, entry++) {
        if (entry->m_device == 0 && entry->m_index == index) {
            return i;
        }
    }
    return -1;
}

inline void muSelectStageTask::deleteEditFiles(int begin, int end) {
    EditEntry* entry = m_editList + begin;
    for (; begin < end; begin++) {
        if (entry->m_file != -1) {
            s_fileTask->deleteFileData(entry->m_file);
            entry->m_file = -1;
        }
        entry++;
    }
}

inline void muSelectStageTask::scrollLineUp() {
    int target = m_editScrollTarget - 1;
    if (target < 0) {
        target = m_editNum - EditLine_Visible;
    }
    m_editScrollTarget = target;
}

inline void muSelectStageTask::scrollLineDown() {
    int target = m_editScrollTarget + 1;
    if (target > m_editNum - EditLine_Visible) {
        target = 0;
    }
    m_editScrollTarget = target;
}

inline void muSelectStageTask::scrollPageUp() {
    int target = m_editScrollTarget - EditLine_Visible;
    if (target < 0) {
        target = 0;
    }
    m_editScrollTarget = target;
}

inline void muSelectStageTask::scrollPageDown() {
    int target;
    int last;
    last = m_editNum - EditLine_Visible;
    target = m_editScrollTarget + EditLine_Visible;
    if (target > last) {
        target = last;
    }
    m_editScrollTarget = target;
}

inline void muSelectStageTask::setAllThumbAnim(int pose) {
    for (int i = 0; (u32)i < getThumbNum(m_page); i++) {
        setThumbAnim(this, i, pose);
    }
    setThumbAnim(this, -1, pose);
}

// Puts an object on the node of a panel.
static inline void pushPagePos(muSelectStageTask* task, MuObject* obj, int index) {
    char node[8];
    nw4r::g3d::ScnMdl* model = obj->m_sceneModel;
    sprintf(node, "pos%02d", index + 1);
    task->m_expands[0]->PushBack(model, node);
}

// Takes the cursor off the panels and the lines.
inline void muSelectStageTask::clearCursor() {
    m_expands[0]->Remove(m_objs[Obj_Cursor]->m_sceneModel);
    for (int i = 0; i < EditLine_Num; i++) {
        int priority;
        MuObject* obj = getObj(this, Obj_EditLine + i);
        if (obj != NULL) {
            obj->setFrameVisible(0.0f);
            priority = i + m_drawPriority + 12;
            obj->m_scnMdl->SetPriorityDrawOpa(priority);
            obj->m_scnMdl->SetPriorityDrawXlu(priority);
        }
    }
}

inline void muSelectStageTask::setThumbCursor(int index) {
    clearCursor();
    pushPagePos(this, m_objs[Obj_Cursor], index);
}

// Puts the line of the custom stage in front of the others.
inline void muSelectStageTask::setEditCursor(int index) {
    clearCursor();
    int line = index - (int)m_editScroll;
    if (line >= 0 && line < EditLine_Num) {
        MuObject* obj = getObj(this, Obj_EditLine + line);
        obj->setFrameVisible(1.0f);
        obj->m_scnMdl->SetPriorityDrawOpa(19);
        obj->m_scnMdl->SetPriorityDrawXlu(19);
    }
}

inline void muSelectStageTask::showPointer() {
    m_group->Insert(m_group->Size(), m_objs[Obj_Pointer]->m_sceneModel);
}

inline void muSelectStageTask::hidePointer() {
    m_group->Remove(m_objs[Obj_Pointer]->m_sceneModel);
}

inline Vec2f muSelectStageTask::getPointerPos() const {
    Vec3f trans;
    trans = m_objs[Obj_Pointer]->m_trans;
    return Vec2f(trans.m_x, trans.m_y);
}

inline int muSelectStageTask::isPointed(MuObject* obj) {
    Vec2f pos;
    pos = getPointerPos();
    return isObjPointed(&pos, obj, -1);
}

inline void muSelectStageTask::setPointerPos(const Vec2f& pos) {
    MuObject* obj = m_objs[Obj_Pointer];
    Vec3f trans;
    trans = obj->m_trans;
    trans.m_x = pos.m_x;
    trans.m_y = pos.m_y;
    obj->setTrans(&trans);
}

inline void stopMatColAnim(MuObject* obj) {
    obj->setFrameMatCol(0.0f);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
}

// The pointer is on nothing any more.
inline void muSelectStageTask::resetButtons() {
    m_pointed = Article_None;
    stopMatColAnim(getObj(this, Obj_Back));
    stopMatColAnim(getObj(this, Obj_Wait));
}

inline void muSelectStageTask::openNotice(int kind, int msgId, void* msgData) {
    resetButtons();
    hidePointer();
    m_notice = fn_800BEEB8(kind, msgData != NULL ? msgData : m_noticeMsgData, msgId, m_noticeResFile, m_group, 0x17, 0,
                           Heaps::MenuInstance, Heaps::MenuInstance, 0, 0, 0xF0);
}

inline void muSelectStageTask::closeNotice() {
    if (m_notice != NULL) {
        m_notice->exit();
        m_notice = NULL;
    }
    playSE(6);
    showPointer();
}

// Takes a stage at random. A custom stage is loaded first (m_randomStep).
inline void muSelectStageTask::decideRandom(int useCustom) {
    StageRef ref;
    ref = selectRandom(useCustom);
    if (ref.m_page != Page_Custom) {
        m_selKind = Sel_Stage;
        m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.m_stage);
    } else {
        m_selKind = Sel_CustomStage;
        m_selStage = ref.m_index;
    }
    if (ref.m_page == Page_Custom) {
        s_fileTask->m_devNotReady = 1;
        s_fileTask->requestEdit(0, ref.m_index);
        m_randomStep = 1;
    }
    m_random = ref;
}

inline void muSelectStageTask::startDecide() {
    m_step = Step_Decided;
    MuObject* obj = getObj(this, Obj_Decide);
    if (m_mode != Mode_MyMusic) {
        m_group->Insert(m_group->Size(), obj->m_sceneModel);
        obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        if (m_isPlayDecideSe) {
            g_sndSystem->stopBGM(0);
            playSE(0x16);
        }
    }
}

// Rumbles the controller of the player that has the pad, unless the name of the player turned it off.
inline void muSelectStageTask::startRumble(int pad) {
    int i;
    gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
    for (i = 0; i < 4; i++, player++) {
        if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == pad) {
            break;
        }
    }
    if (i < 4) {
        int name = player->m_nameIndex;
        if (name == 0x78) {
            name = -1;
        }
        muMenu::startRumbleController(pad, 10, name);
    }
}

// The screens where another player can join.
inline bool muSelectStageTask::isJoinStep() const {
    if (!isOnline()) {
        return false;
    }
    switch (m_step) {
    case Step_Selecting:
    case Step_ConfirmLeave:
    case Step_ConfirmJoin:
        return true;
    }
    return false;
}

muSelectStageTask* muSelectStageTask::create(const Param* param) {
    muSelectStageTask* task = new (Heaps::MenuInstance) muSelectStageTask;
    int mode = param->m_mode;
    task->m_mode = mode;
    task->m_playedStages = static_cast<s64*>(param->m_playedStages);
    task->m_playedCustom = static_cast<u32*>(param->m_playedCustom);
    task->m_sequentialStages = static_cast<s64*>(param->m_sequentialStages);
    task->m_sequentialStarted = static_cast<u8*>(param->m_sequentialStarted);
    if ((u32)mode <= Mode_MyMusic) {
        task->initProcWithScreen(param);
    } else {
        if (mode == 3) {
            s_fileTask = fn_11_7590(1);
        }
        task->makeStageThumbTbl();
        task->m_randomStep = 0;
    }
    return task;
}

muSelectStageTask::muSelectStageTask()
    : gfTask("muSelectStageTask", gfTask::Category_Menu, 15, 8, true),
      m_mode(Mode_Normal),
      m_isPointerUnplaced(1),
      m_objTask(NULL),
      m_parentGroup(NULL),
      m_group(NULL),
      m_step(Step_Selecting),
      m_page(0),
      m_pointed(Article_None),
      m_pointedThumb(-1),
      m_pointedEdit(-1),
      m_frame(0),
      m_padNo(0),
      m_playedStages(NULL),
      m_playedCustom(NULL),
      m_decision(0),
      m_editMsgData(NULL),
      m_editNum(0),
      m_editPosY(0.0f),
      m_dispEditNum(0),
      m_canScrollUp(0),
      m_canScrollDown(0),
      m_revisionNand(-1),
      m_revisionSd(-1),
      m_msg(NULL),
      m_noticeResFile(NULL),
      m_notice(NULL),
      m_noticeMsgData(NULL),
      m_countWnd(NULL),
      m_timeLimit(0),
      m_unk6080(0),
      m_joinAid(0),
      m_joinPlayer(0),
      m_editScroll(0.0f),
      m_editScrollTarget(0),
      m_dispEditScroll(0.0f),
      m_isDragScrollBar(0),
      m_loadWait(0),
      m_isJoinAllowed(0),
      m_joinState(0),
      m_drawPriority(1),
      m_canBack(1),
      m_randomStep(0),
      m_randomLine(0),
      m_unk6168(0),
      m_isPlayDecideSe(1) {
    unk2C_b1 = false;
    s_fileTask = NULL;
    m_thumbs[0].m_entries = NULL;
    m_thumbs[0].m_count = 0;
    m_thumbs[1].m_entries = NULL;
    m_thumbs[1].m_count = 0;
    m_thumbs[2].m_entries = NULL;
    m_thumbs[2].m_count = 0;
    for (int i = 0; i < Obj_Num; i++) {
        m_objs[i] = NULL;
    }
    m_expands[0] = NULL;
    m_expands[1] = NULL;
    m_expands[2] = NULL;
    m_expands[3] = NULL;
    memset(m_editList, 0, sizeof(m_editList));
    memset(&m_selKind, 0, 12); // m_selKind, m_selStage and m_altButton
    memset(&m_pointerJump, 0, sizeof(m_pointerJump));
    memset(&m_random, 0, sizeof(m_random));
}

muSelectStageTask::~muSelectStageTask() {
    int i;
    if (m_countWnd != NULL) {
        m_countWnd->exit();
        m_countWnd = NULL;
    }
    if (m_notice != NULL) {
        m_notice->exit();
        m_notice = NULL;
    }
    if (m_objTask != NULL) {
        m_objTask->exit();
        m_objTask = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (m_expands[i] != NULL) {
            m_expands[i]->Destroy();
        }
    }
    for (i = 0; i < Obj_Num; i++) {
        if (m_objs[i] != NULL) {
            delete m_objs[i];
        }
    }
    if (m_group != NULL) {
        m_group->Destroy();
    }
    if (m_msg != NULL) {
        delete m_msg;
    }
    for (i = 0; i < Page_Num; i++) {
        if (m_thumbs[i].m_entries != NULL) {
            gfHeapManager::free(m_thumbs[i].m_entries);
            m_thumbs[i].m_entries = NULL;
        }
        m_thumbs[i].m_count = 0;
    }
}

void muSelectStageTask::exit() {
    if (s_fileTask != NULL) {
        s_fileTask->exit();
        s_fileTask = NULL;
    }
    gfTask::exit();
}

inline void muSelectStageTask::stopThumbAnims() {
    for (int i = 0; i < Obj_IconShadow - Obj_Icon; i++) {
        m_objs[Obj_Icon + i]->m_modelAnim->setUpdateRate(0.0f);
        m_objs[Obj_IconShadow + i]->m_modelAnim->setUpdateRate(0.0f);
    }
}

void muSelectStageTask::initProcWithScreen(const Param* param) {
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    m_parentGroup = param->m_group;
    m_pointerPad = param->m_padNo;
    m_editMsgData = reinterpret_cast<void*>(param->m_editMsgData);
    m_drawPriority = param->m_drawPriority;
    if (selChar->m_selCharType == 3) {
        m_canBack = param->m_canBack;
    }
    if (selChar->m_selCharType == 3 && param->m_canBack != 0) {
        m_isPlayDecideSe = 0;
    }
    fn_800B96E8(&m_controller, m_pointerPad >= 0 ? static_cast<u8>(m_pointerPad) : GF_PAD_SYSTEM_GET_ALL_PADS);
    m_noticeResFile = static_cast<nw4r::g3d::ResFile*>(param->m_noticeResFile);
    if (param->m_mode == Mode_Online) {
        m_noticeMsgData = reinterpret_cast<void*>(param->m_noticeMsgData);
        m_countResFile = static_cast<nw4r::g3d::ResFile*>(param->m_countResFile);
        if (param->m_timeLimit > 0) {
            m_timeLimit = param->m_timeLimit;
        } else {
            m_timeLimit = -1;
        }
    }
    if (param->m_mode == Mode_Normal) {
        s_fileTask = fn_11_7590(0xFF);
    }
    m_objTask = muObjProcessTask::create(Heaps::MenuInstance);
    createObj(static_cast<nw4r::g3d::ResFile*>(param->m_resFile), static_cast<nw4r::g3d::ResFile*>(param->m_editResFile),
              static_cast<nw4r::g3d::ResFile*>(param->m_thumbResFile), static_cast<nw4r::g3d::ResFile*>(param->m_loadingResFile),
              param->m_drawPriority);
    m_group = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, Obj_Num);
    m_parentGroup->Insert(m_parentGroup->Size(), m_group);
    if (param->m_mode != Mode_MyMusic) {
        initMsg();
    }
    m_page = 0;
    makeStageThumbTbl();
    m_objs[Obj_PageChange]->m_modelAnim->setUpdateRate(0.0f);
    m_objs[Obj_Preview]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    stopThumbAnims();
    m_group->Insert(m_group->Size(), m_expands[0]);
    if (!isMyMusic()) {
        dispSelStageBackGround();
    }
    dispPage(m_page);
    setAllThumbAnim(Pose_Appear);
    setPreviewAnim(this, Pose_Focus);
    if (!isMyMusic()) {
        setBackAnim(this, Pose_Focus);
    }
    MuObject* pointer = m_objs[Obj_Pointer];
    pointer->setFrameTex(param->m_pointerPlayer + 1);
    pointer->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    pointer->setFrameVisible(0.0f);
    pointer->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    m_pointed = Article_None;
    m_pointedThumb = -1;
    if (isOnline()) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 aid = getMyAID__7NetworkFv();
        if (aid == 0xFF) {
            aid = 4;
        }
        wifi->m_aidInfos[aid].unk55 = 2;
        wifi->sendAIDInfo(false, 0xFE);
        m_isJoinAllowed = param->m_isJoinAllowed;
        m_joinState = 0;
    }
    setPointerPos(Vec2f(3.5f, -17.5f));
    if (m_pointerPad >= 0) {
        startRumble(m_pointerPad);
    }
}

extern "C" u8 getMyAID__7NetworkFv() {
    return lbl_8059E742;
}

// The texts of one line of the list of the custom stages.
static inline void initLineMsg(MuMsg* msg, int i, MuObject* obj) {
    int line;
    line = i + 1;
    msg->attachScnMdlSimple(line, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(line, 0x71, 0x6B, 0x6C, 0xFF);
    msg->setAlignMode(line, MuMsg::Align_Left);
    msg->setHScale(line, 0.5f);
    msg->getHScale(line, 0.5f);
    line = i + 1 + muSelectStageTask::EditLine_Num;
    msg->attachScnMdlSimple(line, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(line, 0x71, 0x6B, 0x6C, 0xFF);
    msg->setAlignMode(line, MuMsg::Align_Left);
    msg->setHScale(line, 0.5f);
    msg->getHScale(line, 0.5f);
    line = i + 1 + muSelectStageTask::EditLine_Num * 2;
    msg->attachScnMdlSimple(line, obj->m_sceneModel, 2, 0.0625f);
    msg->setFontColor(line, 0x71, 0x6B, 0x6C, 0xFF);
    msg->setAlignMode(line, MuMsg::Align_Left);
    msg->setHScale(line, 0.5f);
    msg->getHScale(line, 0.5f);
    line = i + 1 + muSelectStageTask::EditLine_Num * 3;
    msg->attachScnMdlSimple(line, obj->m_sceneModel, 3, 0.0625f);
    msg->setFontColor(line, 0x0A, 0x06, 0x07, 0xFF);
    msg->setAlignMode(line, MuMsg::Align_Left);
}

// The lines of the message object: 0 the name in the preview, then 7 of each: the dates, the times, the names and the
// comments of the custom stages.
void muSelectStageTask::initMsg() {
    MuMsg* msg = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 1 + EditLine_Num * 4);
    msg->attachScnMdlSimple(0, m_objs[Obj_Preview]->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0, MuMsg::Align_Center);
    for (int i = 0; i < EditLine_Num; i++) {
        initLineMsg(msg, i, m_objs[Obj_EditLine + i]);
    }
}

// The kinds of the select screen for a contest (4..11) have no rule to show.
inline bool isContest(int selCharType) {
    if (selCharType >= 4 && selCharType < 12) {
        return true;
    }
    return false;
}

void muSelectStageTask::dispMelee() {
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    gmSetRule* rule = g_GameGlobal->m_setRule;
    int frame = getRuleDispKind();
    if (frame != 0) {
        MuObject* obj = m_objs[Obj_Rule1];
        m_group->Remove(obj->m_sceneModel);
        obj->m_modelAnim->setUpdateRate(0.0f);
        obj->setFrameTex((float)frame);
        m_group->Insert(m_group->Size(), obj->m_sceneModel);
        int type = selChar->m_selCharType;
        bool contest = isContest(type);
        if (!contest && ((u8)type != 3 || !m_canBack)) {
            MuObject* ruleObj = m_objs[Obj_Rule2];
            int kind = rule->m_ruleByte;
            m_group->Remove(ruleObj->m_sceneModel);
            ruleObj->m_modelAnim->setUpdateRate(0.0f);
            ruleObj->setFrameTex(s_ruleFrames[kind]);
            m_group->Insert(m_group->Size(), ruleObj->m_sceneModel);
            int num;
            if (rule->m_ruleByte != 1) {
                num = rule->m_timeMinutes;
                if (num <= 0) {
                    num = -1;
                }
            } else {
                num = rule->m_stockCount;
            }
            dispMeleeRuleNum(num);
            // BYTES: the loop walks with one pointer for each of the two lists, both from the start of the data.
            const u8* players = reinterpret_cast<const u8*>(selChar);
            const u8* areas = reinterpret_cast<const u8*>(selChar);
            for (int i = 0; i < 4; i++, players += sizeof(gmPlayerInitData), areas += sizeof(selChar->m_areas[0])) {
                const gmPlayerInitData* player = reinterpret_cast<const gmSelCharData*>(players)->m_playersInitData;
                dispPlayerFace(i, player->m_state, reinterpret_cast<const gmSelCharData*>(areas)->m_areas[0].m_charKind,
                               static_cast<u8>(player->m_colorFileNo), selChar->unk33,
                               static_cast<u8>(player->m_teamNo));
            }
        }
    }
}

// The objects of the list of the custom stages and of the rules.
static const muSelectStageObjInfo s_editObjInfos[] = {
    {"MenSelmapBg", muSelectStageTask::Obj_Bg, muSelectStageTask::Obj_Bg, 0},
    {"MenSelmapPanel", 1, 1, 6},
    {"MenSelmapBack", muSelectStageTask::Obj_Back, muSelectStageTask::Obj_Back, 4},
    {"MenSelmapRule1_TopN", muSelectStageTask::Obj_Rule1, muSelectStageTask::Obj_Rule1, 8},
    {"MenSelmapRule2_TopN", muSelectStageTask::Obj_Rule2, muSelectStageTask::Obj_Rule2, 8},
    {"MenSelmapNum1_TopN", 5, 5, 9},
    {"MenSelmapNum2_TopN", 6, 6, 9},
    {"MenSelmapPlayer1_TopN", 7, 7, 9, 1},
    {"MenSelmapPlayer2_TopN", 8, 8, 9, 1},
    {"MenSelmapPlayer3_TopN", 9, 9, 9, 1},
    {"MenSelmapPlayer4_TopN", 10, 10, 9, 1},
    {"MenSelmapRandom", muSelectStageTask::Obj_Wait, muSelectStageTask::Obj_Wait, 5},
    {"MenSelmapEdit0000_TopN", muSelectStageTask::Obj_EditPos, muSelectStageTask::Obj_EditPos, 2},
    {"MenSelmapEdit0001_TopN", muSelectStageTask::Obj_ScrollUp, muSelectStageTask::Obj_ScrollUp, 20},
    {"MenSelmapEdit0001_TopN", muSelectStageTask::Obj_ScrollDown, muSelectStageTask::Obj_ScrollDown, 20},
    {"MenSelmapEdit0002_TopN", muSelectStageTask::Obj_EditLine, muSelectStageTask::Obj_EditLine + muSelectStageTask::EditLine_Num, 12, 0, 1},
    {"MenSelmapEdit0003_TopN", muSelectStageTask::Obj_EditBase, muSelectStageTask::Obj_EditBase, 11},
    {"MenSelmapEdit0004_TopN", muSelectStageTask::Obj_ScrollBase, muSelectStageTask::Obj_ScrollBase, 21},
    {"MenSelmapEdit0005_TopN", muSelectStageTask::Obj_ScrollBar, muSelectStageTask::Obj_ScrollBar, 22},
    {"MenSelmapPlyenter_TopN", muSelectStageTask::Obj_PlayerEnter, muSelectStageTask::Obj_PlayerEnter, 8},
    {"MenSelmapLoading_TopN", muSelectStageTask::Obj_Decide, muSelectStageTask::Obj_Decide, 45},
};

// The objects that every use of the screen has.
static const muSelectStageObjInfo s_objInfos[] = {
    {"MenSelmapChange", muSelectStageTask::Obj_PageChange, muSelectStageTask::Obj_PageChange, 6},
    {"MenSelmapPreview", muSelectStageTask::Obj_Preview, muSelectStageTask::Obj_Preview, 2},
    {"MenSelmapPos", muSelectStageTask::Obj_IconPos, muSelectStageTask::Obj_IconPos, 2},
    {"MenSelmapIcon", muSelectStageTask::Obj_Icon, muSelectStageTask::Obj_IconShadow, 3},
    {"MenSelmapShadow", muSelectStageTask::Obj_IconShadow, muSelectStageTask::Obj_EditBase, 1},
    {"MenSelmapShadow", 105, 105, 1},
    {"MenSelmapCursorA", muSelectStageTask::Obj_Pointer, muSelectStageTask::Obj_Pointer, 44},
    {"MenSelMapCursorB", muSelectStageTask::Obj_Cursor, muSelectStageTask::Obj_Cursor, 10},
};

static const muSelectStageObjInfo s_loadingObjInfos[] = {
    {"InfCmnWait_TopN", muSelectStageTask::Obj_Loading, muSelectStageTask::Obj_Loading, 24},
};

void muSelectStageTask::createObj(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* editResFile,
                                  nw4r::g3d::ResFile* thumbResFile, nw4r::g3d::ResFile* loadingResFile,
                                  int drawPriority) {
    // HYPOTHESIS: the names of the constants of this file that stay at the end of .rodata (0x204-0x244).
    const int editObjInfoCount = 21;
    const int objInfoCount = 8;
    const int loadingObjInfoCount = 1;
    createObjResFile(s_objInfos, objInfoCount, resFile, NULL, drawPriority);
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    m_expands[0] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 0x51, m_objs[Obj_IconPos]->m_sceneModel);
    const char* anim = "MenSelmapPos_TopN__0";
    if (m_mode == Mode_MyMusic) {
        anim = "MenSelmapPos_TopN__1";
    }
    m_objs[Obj_IconPos]->changeNodeAnimN(anim);
    if (editResFile != NULL) {
        createObjResFile(s_editObjInfos, editObjInfoCount, editResFile, thumbResFile, drawPriority);
        createObjResFile(s_loadingObjInfos, loadingObjInfoCount, loadingResFile, NULL, drawPriority);
        m_expands[3] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, m_objs[1]->m_sceneModel);
        m_expands[1] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 10, m_objs[Obj_EditPos]->m_sceneModel);
        m_expands[2] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, m_objs[Obj_ScrollBase]->m_sceneModel);
        m_expands[2]->PushBack(m_objs[Obj_ScrollBar]->m_sceneModel, "pos00");
        Vec3f pos;
        m_objs[Obj_EditPos]->getPos(&pos, "pos00");
        m_editPosY = pos.m_y;
    }
    muObjProcessTask* objTask = m_objTask;
    objTask->m_objs = m_objs;
    objTask->m_count = Obj_Num;
}

void muSelectStageTask::createObjResFile(const muSelectStageObjInfo* infos, int count, nw4r::g3d::ResFile* resFile,
                                         nw4r::g3d::ResFile* texResFile, int drawPriority) {
    char anim[0x48];
    int num;
    int i;
    int j;
    const muSelectStageObjInfo* info = infos;
    MuObject* obj;
    for (i = 0; i < count; i++, info++) {
        num = 1;
        if (info->m_begin < info->m_end) {
            num = info->m_end - info->m_begin;
        }
        for (j = 0; j < num; j++) {
            nw4r::g3d::ResFile* texture = info->m_useTexResFile ? texResFile : NULL;
            int priority = info->m_priority + drawPriority;
            if (info->m_incPriority) {
                priority += j;
            }
            obj = MuObject::create(resFile, info->m_name, priority, texture, Heaps::MenuInstance);
            const char* name = info->m_name;
            m_objs[info->m_begin + j] = obj;
            strcpy(anim, name);
            strcat(anim, "__0");
            obj->changeAnimN(anim);
        }
    }
}

void muSelectStageTask::dispSelStageBackGround() {
    static const u8 s_objIndices[] = {Obj_Bg, Obj_Back, Obj_Wait};
    const int objNum = 3;
    MuObject* obj;
    for (int i = 0; i < objNum; i++) {
        m_group->Insert(m_group->Size(), m_objs[s_objIndices[i]]->m_sceneModel);
    }
    m_group->Insert(m_group->Size(), m_expands[3]);
    obj = m_objs[Obj_Back];
    obj->m_modelAnim->setUpdateRate(0.0f);
    float frame;
    if (m_canBack) {
        if (isOnline()) {
            frame = 1.0f;
        } else {
            frame = 0.0f;
        }
    } else {
        frame = 2.0f;
    }
    obj->setFrameVisible(frame);
    if (isOnline()) {
        obj = m_objs[Obj_PlayerEnter];
        obj->setFrameVisible(0.0f);
        obj->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        m_group->Insert(m_group->Size(), obj->m_sceneModel);
        m_countWnd = fn_800DA15C(2, m_countResFile, m_expands[3], "pos00", 0x22, Heaps::MenuInstance, Heaps::MenuInstance);
        if (m_timeLimit >= 0) {
            m_countWnd->setCounter(m_timeLimit, 0);
        }
    }
    m_objs[Obj_Wait]->m_modelAnim->setUpdateRate(0.0f);
}

// Lists the stages of each page that were unlocked. The My Music option has no page of custom stages: a panel for them is
// at the end of the second page.
void muSelectStageTask::makeStageThumbTbl() {
    u32* appFlag = g_GameGlobal->getStageAppFlag();
    for (int page = 0; page < Page_Num; page++) {
        if (m_mode != Mode_MyMusic || page != Page_Custom) {
            m_thumbs[page].m_entries = static_cast<u8*>(gfHeapManager::alloc(Heaps::MenuInstance, 0x27));
            m_thumbs[page].m_count = 0;
            int num = MuStageTblPage::MuStageTblAcces_GetNumStageInPage(page);
            for (int i = 0; i < num; i++) {
                if (m_mode == Mode_MyMusic && MuStageTblPage::MuStageTblAcces_GetStageKind(page, i) == 0x1E) {
                    continue;
                }
                if (MuStageTblPage::MuStageTblAcces_GetForceExistFlag(page, i) == 0) {
                    int hide = exchangeMuStageKindToGmHideStageKind__6muMenuFiii(
                        MuStageTblPage::MuStageTblAcces_GetStageKind(page, i));
                    if (hide != 12 && !(appFlag[hide / 32] & (1 << (hide % 32)))) {
                        continue;
                    }
                }
                m_thumbs[page].m_entries[m_thumbs[page].m_count] = i;
                m_thumbs[page].m_count++;
            }
            if (m_mode == Mode_MyMusic && page == 1) {
                m_thumbs[page].m_entries[m_thumbs[page].m_count] = 0xFF;
                m_thumbs[page].m_count++;
            }
        }
    }
}

template <class T> static inline T* idn_(T* p) { return p; }

// Puts the picture of a stage and its shadow on the node of a panel.
static inline void pushThumbPos(muSelectStageTask* task, MuObject* icon, int index) {
    pushPagePos(task, icon, index);
    pushPagePos(task, task->m_objs[muSelectStageTask::Obj_IconShadow + index], index);
}

// Shows the picture of one stage of the page.
static inline void setupThumb(muSelectStageTask* task, int page, int index) {
    MuObject* icon = task->m_objs[muSelectStageTask::Obj_Icon + index];
    pushThumbPos(task, icon, index);
    icon->setFrameTex(task->getThumbFrame(page, index));
    icon->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
}

void muSelectStageTask::dispPage(int page) {
    m_expands[0]->Clear();
    if (m_mode != Mode_MyMusic) {
        m_group->Remove(m_expands[1]);
        m_group->Remove(m_objs[Obj_EditBase]->m_sceneModel);
    }
    int i;
    if ((u32)page <= 1) {
        for (i = 0; (u32)i < getThumbNum(page); i++) {
            setupThumb(this, page, i);
            setThumbAnim(this, i, Pose_Idle);
        }
    } else {
        dispEditPage(m_editScrollTarget);
        m_group->Insert(m_group->Size(), m_expands[1]);
        i = 0;
    }
    if (page != getNextPage(page)) {
        pushPagePos(this, m_objs[Obj_PageChange], i);
        MuObject* change = m_objs[Obj_PageChange];
        change->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        change->setFrameTex(s_pageFrames[getNextPage(page)]);
    }
    MuObject* pos = m_objs[Obj_IconPos];
    pos->m_modelAnim->setUpdateRate(0.0f);
    pos->setFrame(1.0f + i);
}

const u8 muSelectStageTask::s_pageFrames[4] = {3, 1, 2, 0};

inline void stopVisibleAnim(MuObject* obj) {
    obj->setFrameVisible(0.0f);
    obj->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
}

void muSelectStageTask::dispEditPage(float scroll) {
    nw4r::g3d::ScnMdlExpand* list = m_expands[1];
    list->Clear();
    dispEditList(scroll);
    m_group->Insert(m_group->Size(), m_objs[Obj_EditBase]->m_sceneModel);
    for (int i = 0; i < EditLine_Num; i++) {
        stopVisibleAnim(m_objs[Obj_EditLine + i]);
    }
    stopMatColAnim(m_objs[Obj_ScrollUp]);
    stopMatColAnim(m_objs[Obj_ScrollDown]);
    stopVisibleAnim(m_objs[Obj_ScrollBar]);
}

// The number of lines that can be seen: one more while the list is between two lines.
inline int getEditLineNum(float scroll, float* fraction) {
    double whole;
    int num = muSelectStageTask::EditLine_Visible;
    *fraction = modf(scroll, &whole);
    if (*fraction != 0.0f) {
        num = muSelectStageTask::EditLine_Num;
    }
    return num;
}

void muSelectStageTask::dispEditList(float scroll) {
    const float lineHeight = 4.9f;
    const float barBottom = -26.0f;
    const float barTop = -2.0f;
    char name[8];
    nw4r::g3d::ScnMdlExpand* expand = m_expands[1];
    int i;
    for (i = 0; i < EditLine_Num; i++) {
        expand->Remove(m_objs[Obj_EditLine + i]->m_sceneModel);
    }
    expand->Remove(m_objs[Obj_ScrollUp]->m_sceneModel);
    expand->Remove(m_objs[Obj_ScrollDown]->m_sceneModel);
    expand->Remove(m_expands[2]);
    double integral;
    int num = 6;
    float fraction = modf(scroll, &integral);
    if (0.0f != fraction) {
        num = 7;
    }
    int top = (int)scroll;
    double lastIntegral;
    int lastNum = 6;
    float lastFraction = modf(m_dispEditScroll, &lastIntegral);
    if (0.0f != lastFraction) {
        lastNum = 7;
    }
    int lastTop = (int)m_dispEditScroll;
    for (i = lastTop; i < top; i++) {
        EditEntry* entry = &m_editList[i];
        if (entry->m_file != -1) {
            s_fileTask->deleteFileData(entry->m_file);
            entry->m_file = -1;
        }
    }
    for (i = top + num; i < lastTop + lastNum; i++) {
        EditEntry* entry = &m_editList[i];
        if (entry->m_file != -1) {
            s_fileTask->deleteFileData(entry->m_file);
            entry->m_file = -1;
        }
    }
    m_dispEditScroll = scroll;
    m_dispEditNum = 0;
    for (i = 0; i < num && top < m_editNum; i++, top++) {
        EditEntry* entry = &m_editList[top];
        if (entry->m_file == -1) {
            entry->m_file = s_fileTask->loadFileData(entry->m_device == 1, entry->m_index);
        }
        dispEditLineData(i, top);
        sprintf(name, "pos%02d", i + 1);
        expand->PushBack(m_objs[Obj_EditLine + i]->m_sceneModel, name);
        m_dispEditNum++;
    }
    float offset = 0.0f;
    if (fraction > 0.0f) {
        offset = lineHeight * fraction;
    }
    MuObject* const& object = static_cast<MuObject*>(m_objs[Obj_EditPos]);
    Vec3f pos;
    object->getPos(&pos, "pos00");
    pos.m_y = m_editPosY + offset;
    object->setPos(&pos, "pos00");
    if (m_editNum > 6) {
        expand->PushBack(m_expands[2], "pos08");
        expand->PushBack(m_objs[Obj_ScrollUp]->m_sceneModel, "pos09");
        expand->PushBack(m_objs[Obj_ScrollDown]->m_sceneModel, "pos10");
        m_canScrollUp = 1;
        m_canScrollDown = 1;
    } else {
        m_canScrollUp = 0;
        m_canScrollDown = 0;
    }
    int const& count = static_cast<int>(m_editNum);
    if (count > 6) {
        MuObject* const& bar = static_cast<MuObject*>(m_objs[Obj_ScrollBar]);
        Vec3f barPos;
        bar->getPos(&barPos, "downN");
        float ratio = 6.0f / (float)count;
        barPos.m_y = barTop + (barBottom - barTop) * ratio;
        bar->setPos(&barPos, "downN");
        bar->getPos(&barPos, "upN");
        float length = __fabsf(barBottom - barTop);
        float barLength = length * ratio;
        barPos.m_y = scroll / (float)(count - 6) * -(length - barLength);
        bar->setPos(&barPos, "upN");
    }
}

// The name of the material with the picture of a custom stage.
static const char* s_thumbMaterial = "thumbnailMat";

inline void changeThumbTex(MuObject* obj, const char* texture) {
    obj->changeMaterialTex(obj->m_resMdl.GetResMat(s_thumbMaterial)->m_id, texture, NULL);
}

void muSelectStageTask::dispEditLineData(int line, int index) {
    static const float s_typeFrames[] = {0.0f, 1.0f, 2.0f, 0.0f};
    float frame = 0.0f;
    EditEntry* const& entry = static_cast<EditEntry*>(&m_editList[index]);
    int kind = getEditFileKind(idn_(&m_editList[index]));
    MuObject* obj = idn_(m_objs[Obj_EditLine + line]);
    if (kind == 0) {
        OSCalendarTime time;
        OSTicksToCalendarTime(s_fileTask->getFileData(entry->m_file)->m_time, &time);
        if (g_GameGlobal->getLanguage() == 0) {
            m_msg->printf(line + 1, "%4d.%02d.%02d", time.year, time.month + 1, time.mday);
        } else {
            m_msg->printf(line + 1, "%2d.%02d.%4d", time.month + 1, time.mday, time.year);
        }
        m_msg->printf(line + 1 + EditLine_Num, "%2d:%02d", time.hour, time.min);
        char name[0x18];
        Message::utf16to8(name, s_fileTask->getFileData(entry->m_file)->m_name);
        m_msg->printf(line + 1 + EditLine_Num * 2, name);
        char comment[0x48];
        Message::utf16to8(comment, s_fileTask->getFileData(entry->m_file)->m_comment);
        m_msg->printf(line + 1 + EditLine_Num * 3, comment);
        obj->setFrameTex(s_typeFrames[s_fileTask->getFileData(entry->m_file)->m_type]);
        obj->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    } else {
        m_msg->printf(line + 1, "");
        m_msg->printf(line + 1 + EditLine_Num, "");
        m_msg->printf(line + 1 + EditLine_Num * 2, "");
        m_msg->printf(line + 1 + EditLine_Num * 3, "");
        obj->setFrameTex(0.0f);
        obj->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    }
    switch (kind) {
    case 0: {
        GXTexObj texture;
        GXInitTexObj(&texture, s_fileTask->getFileData(entry->m_file)->m_image, 160, 120, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                     false);
        obj->changeMaterialTex(s_thumbMaterial, &texture);
        if (s_fileTask->getFileData(entry->m_file)->m_unkC) {
            frame = 1.0f;
        }
        break;
    }
    case 1:
        changeThumbTex(obj, "MenSelmapEditThumbnail");
        break;
    case 2:
        changeThumbTex(obj, "MenSelmapEditThumbnail2");
        frame = 0.0f;
        break;
    }
    obj->setFrameNode(frame);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
}

int muSelectStageTask::getRuleDispKind() {
    // HYPOTHESIS: the kind of the select screen, the frame of the rule icon and whether teams have their own.
    struct RuleRow {
        u8 m_selCharType;
        u8 m_kind;
        u8 m_hasTeamKind : 1;
        u8 m_unused : 7;
    };
    static const RuleRow s_rules[] = {{0, 1, 1}, {2, 3, 1}, {10, 6, 0}, {16, 7, 0}, {17, 8, 0}, {3, 9, 0}};
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    int kind = 0;
    if (selChar->m_selCharType == 1) {
        if (selChar->m_queueMeleeDropRule == 0) {
            kind = 5;
            goto done;
        }
        kind = 4;
        goto done;
    }
    {
        const int ruleNum = 6;
        const RuleRow* row = s_rules;
        int i;
        for (i = 0; i < ruleNum; i++, row++) {
            if (row->m_selCharType == selChar->m_selCharType) {
                break;
            }
        }
        if (i < ruleNum) {
            kind = row->m_kind;
            if (row->m_hasTeamKind == 1 && selChar->unk33 == 1) {
                kind = 2;
            }
        }
    }
done:
    return kind;
}

const float muSelectStageTask::s_ruleFrames[3] = {1.0f, 2.0f, 1.0f};

// Shows the minutes or the stocks of the rule (num < 0: the sign for no limit).
void muSelectStageTask::dispMeleeRuleNum(int num) {
    // HYPOTHESIS: the names. An enum keeps the loaded value in its own register, as the target does.
    enum DigitObj { DigitObj_Tens = 5, DigitObj_Ones = 6 };
    static const DigitObj s_digitObjs[] = {DigitObj_Ones, DigitObj_Tens};
    const float noLimitFrame = 10.0f;
    const int digitNum = 2;
    int i;
    for (i = 0; i < digitNum; i++) {
        DigitObj objNo = s_digitObjs[i];
        m_group->Remove(m_objs[objNo]->m_sceneModel);
    }
    float digits[digitNum];
    digits[1] = digits[0] = -1.0f;
    if (num < 0) {
        digits[0] = digits[1] = noLimitFrame;
    } else {
        for (i = 0; i < digitNum && (num > 0 || i == 0); i++) {
            digits[i] = num % 10;
            num /= 10;
        }
    }
    for (i = 0; i < digitNum; i++) {
        if (!(digits[i] < 0.0f)) {
            MuObject* const& obj = static_cast<MuObject*>(m_objs[s_digitObjs[i]]);
            obj->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
            obj->setFrameTex(digits[i]);
            m_group->Insert(m_group->Size(), obj->m_sceneModel);
        }
    }
}

// Shows the face of a player next to the rule (state: 0 a person, 1 a computer player, 3 nobody).
void muSelectStageTask::dispPlayerFace(int slot, int state, int selchkind, u32 colorNo, int isTeam, int teamNo) {
    static const int s_faceObjs[] = {7, 8, 9, 10};
    // HYPOTHESIS: the pictures have the colours of the teams in another order.
    static const u8 s_teamRandomFrames[] = {0, 1, 3};
    static const u8 s_teamColors[] = {0, 1, 3};
    MuObject* face = m_objs[s_faceObjs[slot]];
    float frame;
    m_group->Remove(face->m_sceneModel);
    if (state != 3) {
        if (selchkind == Selch_Random) {
            if (state != 1) {
                int color = slot;
                if (isTeam == 1) {
                    color = s_teamRandomFrames[teamNo];
                }
                frame = 501.0f + color;
            } else {
                frame = 505.0f;
            }
        } else {
            frame = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(selchkind)) * 10 + 1;
            if (isTeam == 0) {
                frame += colorNo;
            } else {
                frame += getCharColorNo__6muMenuFii(selchkind, s_teamColors[teamNo]);
            }
        }
    } else {
        frame = 0.0f;
    }
    face->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    face->setFrameTex(frame);
    m_group->Insert(m_group->Size(), face->m_sceneModel);
}

void muSelectStageTask::processDefault() {
    if ((u32)m_mode <= Mode_MyMusic) {
        processDefaultWithScreen();
    } else {
        processDefaultWithoutScreen();
    }
}

inline float approachScroll(int target, const float& scroll) {
    float step = (target - scroll) / 10.0f;
    if (nw4r::math::FAbs(step) > 0.001f) {
        return scroll + step;
    }
    return target;
}

void muSelectStageTask::processDefaultWithScreen() {
    fn_800B9984(&m_controller);
    if (m_pointerJump.m_isRequested) {
        Vec3f pos;
        if (m_pointerJump.m_isEditLine == 0) {
            pos = m_objs[Obj_Icon + m_pointerJump.m_index]->getGlobalPosition();
        } else {
            pos = m_objs[Obj_EditLine + m_pointerJump.m_index]->getGlobalPosition();
        }
        {
            const Vec2f& cursorPos = Vec2f(pos.m_x, pos.m_y);
            MuObject* cursor = m_objs[Obj_Pointer];
            // MATCH-ONLY: a temporary, so that it lies below the pairs.
            Vec3f* trans = &Vec3f();
            *trans = cursor->m_trans;
            trans->m_x = cursorPos.m_x;
            trans->m_y = cursorPos.m_y;
            cursor->setTrans(trans);
        }
        m_pointerJump.m_isRequested = 0;
    }
    if (isOnline()) {
        onlineProc();
    }
    if (m_mode == Mode_Normal && m_step != Step_WaitFiles) {
        updateEditList();
    }
    if (m_page == Page_Custom && m_step == Step_Selecting) {
        float speed = ((float)m_editScrollTarget - m_editScroll) / 10.0f;
        m_editScroll = __fabsf(speed) > 0.001f ? m_editScroll + speed : m_editScrollTarget;
        dispEditList(m_editScroll);
    }
    switch (m_step) {
    case Step_Selecting:
        selectingProc();
        break;
    case Step_Leave: {
        if (0.0f == m_objs[Obj_Icon]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            m_step = Step_WaitFiles;
        }
        MuObject* object = m_objs[Obj_Back];
        if (object != NULL) {
            object->setFrameMatCol(15.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
        break;
    }
    case Step_Decided:
        if (m_mode == Mode_MyMusic) {
            if (0.0f != m_objs[Obj_Icon]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                return;
            }
        } else if (!m_objs[Obj_Decide]->isClrAnimFinished()) {
            break;
        }
        if (isOnline()) {
            fn_800CA73C(g_muWifiInterfaceTask, m_selStage);
        }
        m_step = Step_WaitFiles;
        m_decision = 1;
        break;
    case Step_DecidedMyMusic:
        break;
    case Step_Random:
        randomProc();
        break;
    case Step_EditLoading:
        editLoadingProc();
        break;
    case Step_EditError:
        if (m_notice->m_step == 3) {
            if (m_notice != NULL) {
                m_notice->exit();
                m_notice = NULL;
            }
            playSE(6);
            showPointer();
            m_step = Step_Selecting;
        }
        break;
    case Step_ConfirmLeave:
        if (m_notice->m_step == 3) {
            if (m_notice->m_selected) {
                playSE(2);
                m_step = Step_Leave;
                m_decision = 2;
            } else {
                m_step = Step_Selecting;
            }
            if (m_notice != NULL) {
                m_notice->exit();
                m_notice = NULL;
            }
            playSE(6);
            showPointer();
        }
        break;
    case Step_ConfirmJoin: {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 aid;
        int player;
        if (wifi->isCancelApprovalCalled(&aid, &player) && aid == m_joinAid && player == m_joinPlayer) {
            m_step = Step_Selecting;
            if (m_notice != NULL) {
                m_notice->exit();
                m_notice = NULL;
            }
            playSE(6);
            showPointer();
        } else if (m_notice->m_step == 3) {
            wifi->answerRequestedEntry(m_notice->m_selected, m_joinAid, m_joinPlayer);
            m_step = Step_Selecting;
            if (m_notice != NULL) {
                m_notice->exit();
                m_notice = NULL;
            }
            playSE(6);
            showPointer();
        }
        break;
    }
    case Step_Notice:
        if (m_notice != NULL && m_notice->m_step == 3) {
            if (m_joinState == 3) {
                m_decision = 2;
            } else {
                m_decision = 3;
            }
            m_step = Step_Leave;
        }
        break;
    case Step_WaitFiles:
        if (s_fileTask == NULL) {
            m_step = Step_End;
        } else {
            s_fileTask->m_devNotReady = 1;
            s_fileTask->cancelAllLoadFileData();
            if (s_fileTask->isDropReady()) {
                m_step = Step_End;
            }
        }
        break;
    }
}

void muSelectStageTask::updateEditList() {
    int page;
    MuObject* change;
    int revisionSd = s_fileTask->getFileListRevesion(1);
    int revisionNand = s_fileTask->getFileListRevesion(0);
    if (revisionSd != m_revisionSd || revisionNand != m_revisionNand) {
        makeEditList();
        m_editScrollTarget = 0;
        m_editScroll = 0.0f;
        dispEditList(0.0f);
        EditEntry* entry = m_editList;
        for (int i = 0; i < EditLine_Visible; i++, entry++) {
            if (entry->m_file == -1) {
                entry->m_file = s_fileTask->loadFileData(entry->m_device == 1, entry->m_index);
            }
        }
        m_revisionSd = revisionSd;
        m_revisionNand = revisionNand;
        change = m_objs[Obj_PageChange];
        page = m_page;
        change->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        change->setFrameTex(s_pageFrames[getNextPage(page)]);
        m_pointedEdit = -1;
        if (m_page == Page_Custom) {
            m_pointed = 1;
        }
    }
}

void muSelectStageTask::makeEditList() {
    int i;
    int num = 0;
    s_fileTask->deleteAllFileData();
    EditEntry* entry = m_editList;
    for (i = 0; i < s_fileTask->getNumFile(0) && num < 2000; i++) {
        entry->m_device = 0;
        num++;
        entry->m_index = i;
        entry->m_file = -1;
        entry++;
    }
    entry = &m_editList[num];
    for (i = 0; i < s_fileTask->getNumFile(1) && num < 2000; i++) {
        entry->m_device = 1;
        num++;
        entry->m_index = i;
        entry->m_file = -1;
        entry++;
    }
    m_editNum = num;
    qsort(m_editList, num, sizeof(EditEntry), editListCompare__17muSelectStageTaskFv);
}

// The delivered stage is first, then the newest files (their names are dates).
extern "C" int editListCompare__17muSelectStageTaskFv(const void* a, const void* b) {
    const muSelectStageTask::EditEntry* entryA = static_cast<const muSelectStageTask::EditEntry*>(a);
    const muSelectStageTask::EditEntry* entryB = static_cast<const muSelectStageTask::EditEntry*>(b);
    bool deviceA = entryA->m_device;
    bool deviceB = entryB->m_device;
    int indexA = entryA->m_index;
    int indexB = entryB->m_index;
    if (s_fileTask->isDeliveryData(deviceA, indexA)) {
        return -1;
    }
    return strcmp(s_fileTask->getFileName(deviceB, indexB), s_fileTask->getFileName(deviceA, indexA));
}

void muSelectStageTask::onlineProc() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (m_decision != 0) {
        return;
    }
    int msgId;
    int error;
    int errorCode;
    if (m_step != Step_Notice) {
        error = fn_800CBCB0(wifi, &errorCode);
        if (error != 0) {
            if (m_notice != NULL) {
                closeNotice();
            }
            msgId = muWifiInterfaceTask::getErrorMsgID(error);
            openNotice(0, msgId, NULL);
            if (muWifiInterfaceTask::haveErrorCode(error)) {
                const int bufferSize = 0x80;
                char buffer[bufferSize];
                u32 size;
                char* text;
                Message::getPrintIndexData(m_noticeMsgData, 0x13, &text, &size);
                memcpy(buffer, text, size);
                size += sprintf(buffer + size, "%05d", errorCode);
                m_notice->dispSubMsg(buffer);
            }
            m_step = Step_Notice;
        }
    }
    if (m_step == Step_Notice) {
        return;
    }
    if (m_isJoinAllowed && m_joinState != 2) {
        msgId = -1;
        if (m_joinState == 0) {
            switch (fn_800CCA9C(wifi, &error, &errorCode)) {
            // MATCH-ONLY: the empty case gives the original's compare tree.
            case 1:
                break;
            case 2:
                m_joinState = 1;
                break;
            case 6:
                msgId = 0x1B;
                break;
            case 7:
                msgId = 0x1C;
                break;
            }
        } else {
            switch (wifi->isPermittedEntry(0)) {
            case 0:
                break;
            case 1:
                m_joinState = 2;
                break;
            case 2:
                msgId = 0x1B;
                break;
            }
        }
        if (msgId >= 0) {
            if (m_notice != NULL) {
                closeNotice();
            }
            openNotice(0, msgId, NULL);
            m_step = Step_Notice;
            m_joinState = 3;
            return;
        }
    }
    if (m_step == Step_Selecting || m_step == Step_ConfirmLeave) {
        wchar_t name[6];
        int player;
        if (fn_800D4EF0(wifi, name, &m_joinAid, &player)) {
            m_joinPlayer = player;
            if (m_notice != NULL) {
                closeNotice();
            }
            openJoinConfirmDlg(name);
            m_step = Step_ConfirmJoin;
        }
    }
    int playerNum = fn_800CA18C(g_muWifiInterfaceTask);
    m_objs[Obj_PlayerEnter]->setFrameVisible(playerNum);
    if (isJoinStep()) {
        if (m_timeLimit > 0) {
            m_timeLimit--;
            if (m_timeLimit <= 300 && m_timeLimit % 60 == 0) {
                playSE(10);
            }
            m_countWnd->setCounter((m_timeLimit + 59) / 60, 0);
            if (m_timeLimit == 0) {
                if (m_notice != NULL) {
                    closeNotice();
                }
                resetButtons();
                decideRandom(false);
                m_step = Step_Random;
                m_objs[Obj_Pointer]->setFrameVisible(1.0f);
            }
        }
    }
}

void muSelectStageTask::selectingProc() {
    Vec3f pos;
    m_frame++;
    if (m_frame <= 9) {
        if (m_frame == 9) {
            if (m_mode == Mode_Normal) {
                dispMelee();
            }
            if (m_isPointerUnplaced) {
                if (isMyMusic()) {
                    Vec3f global = m_objs[Obj_IconPos]->getGlobalPosition("pos01");
                    pos = global;
                    setPointerPos(Vec2f(pos.m_x, pos.m_y));
                }
                m_isPointerUnplaced = 0;
            }
            hidePointer();
            showPointer();
        }
        return;
    }
    if (!m_isDragScrollBar) {
        movePointer();
        pointPointer();
    }
    switch (buttonProc()) {
    case 1:
        if (m_mode == Mode_MyMusic) {
            setAllThumbAnim(Pose_Leave);
            hidePointer();
            m_expands[0]->Remove(m_objs[Obj_Cursor]->m_sceneModel);
            m_step = Step_DecidedMyMusic;
            m_decision = 1;
        } else if (m_selKind == Sel_CustomStage) {
            openNotice(3, 0, m_editMsgData);
            EditEntry* entry = &m_editList[m_selStage];
            s_fileTask->requestEdit(entry->m_device == 1, entry->m_index);
            m_loadWait = 120;
            MuObject* loading = m_objs[Obj_Loading];
            Vec3f trans(0.0f, 5.0f, 0.0f);
            loading->setTrans(&trans);
            loading->setFrame(0.0f);
            loading->m_modelAnim->setUpdateRate(1.0f);
            m_group->Insert(m_group->Size(), loading->m_sceneModel);
            m_step = Step_EditLoading;
        } else {
            startDecide();
            if (isOnline()) {
                m_objs[Obj_Pointer]->setFrameVisible(1.0f);
            }
        }
        break;
    case 2:
        if (m_mode == Mode_MyMusic) {
            setAllThumbAnim(Pose_Leave);
            hidePointer();
            m_expands[0]->Remove(m_objs[Obj_Cursor]->m_sceneModel);
            setPreviewAnim(this, Pose_Appear);
            if (!isMyMusic()) {
                setBackAnim(this, Pose_Appear);
            }
        }
        if (m_mode == Mode_Online) {
            openNotice(1, 0x1A, NULL);
            m_step = Step_ConfirmLeave;
        } else {
            m_step = Step_Leave;
            m_decision = 2;
        }
        break;
    case 3:
        resetButtons();
        decideRandom(true);
        m_step = Step_Random;
        break;
    }
}

// Asks whether the player with that name may join.
void muSelectStageTask::openJoinConfirmDlg(const wchar_t* name) {
    const int maxLength = 0xFF;
    const int maxNameLength = 0x14;
    char buffer[maxLength + 1];
    char nameText[maxNameLength + 1];
    char* text;
    u32 size;
    u32 pos = Message::writeTagClear(buffer);
    Message::getPrintIndexData(m_noticeMsgData, 0x1F, &text, &size);
    memcpy(buffer + pos, text, size);
    pos += size;
    Message::utf16to8(nameText, name);
    u32 length = strlen(nameText);
    memcpy(buffer + pos, nameText, length);
    pos += length;
    Message::getPrintIndexData(m_noticeMsgData, 0x20, &text, &size);
    memcpy(buffer + pos, text, size);
    pos += size;
    buffer[pos] = 0;
    hidePointer();
    m_notice = fn_800BF048(1, buffer, pos + 1, m_noticeResFile, m_group, 0x17, 60, Heaps::MenuInstance,
                           Heaps::MenuInstance, 0, 0, 0xF0);
    m_notice->m_unk120 = 1;
    m_notice->unk128 = 0x2055;
    m_notice->setYesButtonLabel(m_noticeMsgData, 0x21);
    m_notice->setNoButtonLabel(m_noticeMsgData, 0x22);
}

void muSelectStageTask::randomProc() {
    if (m_selKind == Sel_CustomStage) {
        switch (m_randomStep) {
        case 1: {
            if (s_fileTask->m_edit.m_state != 0) {
                return;
            }
            m_playedCustom[m_selStage / 32] |= 1 << (m_selStage % 32);
            if (s_fileTask->m_edit.m_error != 0) {
                // "The data of the edit stage is broken, so a normal stage is chosen instead."
                OSReport("エディットステージデータが異常なので、通常ステージから再選択します。\n");
                resetButtons();
                decideRandom(false);
                return;
            }
            int index = findEditEntry(m_random.m_index);
            int target;
            if (m_editNum <= EditLine_Visible) {
                target = 0;
            } else {
                target = index - 2;
                if (target < 0) {
                    target = 0;
                } else if (target > m_editNum - EditLine_Visible) {
                    target = m_editNum - EditLine_Visible;
                }
            }
            m_editScrollTarget = target;
            m_editScroll = target;
            dispEditList(m_editScroll);
            m_randomLine = index - target;
            m_randomStep = 2;
            break;
        }
        case 2:
            if (getEditFileKind(&m_editList[findEditEntry(m_random.m_index)]) != 1) {
                m_randomStep = 3;
            }
            break;
        }
        if (m_randomStep != 3) {
            return;
        }
    }
    if (m_random.m_page != m_page) {
        m_page = m_random.m_page;
        dispPage(m_page);
    }
    if (m_selKind == Sel_Stage) {
        m_pointerJump.m_isRequested = 1;
        m_pointerJump.m_isEditLine = 0;
        m_pointerJump.m_index = m_random.m_index;
        setThumbCursor(m_random.m_index);
        dispPreview(m_random.m_index + Article_Icon);
        *m_playedStages |= (s64)1 << m_random.m_stage;
    } else {
        dispEditList(m_editScrollTarget);
        m_pointerJump.m_isRequested = 1;
        m_pointerJump.m_isEditLine = 1;
        m_pointerJump.m_index = m_randomLine;
        int index = findEditEntry(m_random.m_index);
        setEditCursor(index);
        dispEditPreview(index);
    }
    startDecide();
}

void muSelectStageTask::editLoadingProc() {
    m_loadWait--;
    muSelectStageEditRequest::State state = s_fileTask->m_edit.m_state;
    if (state != muSelectStageEditRequest::State_None) {
        return;
    }
    if (m_loadWait > 0) {
        return;
    }
    closeNotice();
    m_group->Remove(m_objs[Obj_Loading]->m_sceneModel);
    if (s_fileTask->m_edit.m_error == 0) {
        startDecide();
    } else {
        // HYPOTHESIS: the message as a local.
        int msgId;
        if (s_fileTask->m_edit.m_error == 1) {
            msgId = 1;
        } else {
            msgId = 2;
        }
        openNotice(0, msgId, m_editMsgData);
        m_step = Step_EditError;
    }
}

// The buttons that can be held for the choice, for each kind of controller: X or Y, and L or R.
// Returns 1 or 2 for the pair that is held, 0 for none.
inline int getAltButton(const gfPadStatus* pad) {
    static const u32 s_altButtons[4][2] = {
        {GF_PAD_BUTTON_BIT_X | GF_PAD_BUTTON_BIT_Y, GF_PAD_BUTTON_BIT_L | GF_PAD_BUTTON_BIT_R},
        {GF_PAD_BUTTON_BIT_X | GF_PAD_BUTTON_BIT_Y, GF_PAD_BUTTON_BIT_L | GF_PAD_BUTTON_BIT_R},
        {0x200000, 0x400000},
        {0x40000, GF_PAD_BUTTON_BIT_Z},
    };
    if (pad->m_buttonsCurrentFrame2.bits & s_altButtons[pad->m_controllerType][0]) {
        return 1;
    }
    return (pad->m_buttonsCurrentFrame2.bits & s_altButtons[pad->m_controllerType][1]) ? 2 : 0;
}

// The pad that pressed A or Start in this frame.
inline int findDecidePad() {
    for (int i = 0; i < 8; i++) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(i, &pad);
        if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) ||
            (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
            return i;
        }
    }
    return -1;
}

inline void muSelectStageTask::setDecisionPad(int padNo) {
    if (m_mode != Mode_MyMusic) {
        startRumble(padNo);
    }
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(padNo, &pad);
    m_altButton = getAltButton(&pad);
    m_padNo = padNo;
}

// Returns 1 when a stage was chosen, 2 to go back, 3 for a random stage.
// clearCursor with another order of the locals. BYTES: buttonProc needs this one.
static inline void clearCursorPage(muSelectStageTask* task) {
    task->m_expands[0]->Remove(task->m_objs[muSelectStageTask::Obj_Cursor]->m_sceneModel);
    MuObject* obj;
    int priority;
    int i;
    for (i = 0; i < muSelectStageTask::EditLine_Num; i++) {
        obj = task->m_objs[muSelectStageTask::Obj_EditLine + i];
        if (obj != NULL) {
            obj->setFrameVisible(0.0f);
            priority = i + task->m_drawPriority + 12;
            obj->m_scnMdl->SetPriorityDrawOpa(priority);
            obj->m_scnMdl->SetPriorityDrawXlu(priority);
        }
    }
}

int muSelectStageTask::buttonProc() {
    int result = 0;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(m_pointerPad, &status);
    if (m_canBack && (status.m_buttonsPressedThisFrame.bits & 0x200)) {
        playSE(2);
        return 2;
    }
    if (m_isDragScrollBar) {
        bool wrapped = false;
        u32 trigger;
        int line = m_editScrollTarget;
        u32 pressed = m_controller.m_pressed;
        if (line >= m_editNum - 6 && (pressed & 4)) {
            m_editScrollTarget = 0;
            wrapped = true;
        }
        if (m_editScrollTarget <= 0 && (pressed & 8)) {
            m_editScrollTarget = m_editNum - 6;
            wrapped = true;
        }
        if (!wrapped) {
            trigger = m_controller.m_trigger;
            if (trigger & 4) {
                int last;
                int line;
                last = m_editNum - 6;
                line = m_editScrollTarget + 6;
                if (line > last) {
                    line = last;
                }
                m_editScrollTarget = line;
            }
            if (trigger & 8) {
                int line = m_editScrollTarget - 6;
                if (line < 0) {
                    line = 0;
                }
                m_editScrollTarget = line;
            }
        }
        if (line != m_editScrollTarget) {
            playSE(7);
        }
        if (!(status.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) && !(status.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_START)) {
            m_isDragScrollBar = 0;
            showPointer();
            Vec3f top;
            Vec3f bottom;
            top = m_objs[Obj_ScrollBar]->getGlobalPosition("upN");
            bottom = m_objs[Obj_ScrollBar]->getGlobalPosition("downN");
            top.m_y = (top.m_y + bottom.m_y) / 2.0f;
            {
                // MATCH-ONLY: temporaries, so that they lie below the other vectors.
                Vec3f* trans = &Vec3f();
                Vec2f* pos = &Vec2f();
                pos->m_x = top.m_x;
                pos->m_y = top.m_y;
                MuObject* cursor = m_objs[Obj_Pointer];
                *trans = cursor->m_trans;
                trans->m_x = pos->m_x;
                trans->m_y = pos->m_y;
                cursor->setTrans(trans);
            }
        }
    }
    if ((status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        int padNo = m_pointerPad;
        if (padNo == 0xF0) {
            int i;
            for (i = 0; i < 8; i++) {
                gfPadStatus status;
                g_gfPadSystem->getSysPadStatus(i, &status);
                if ((status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
                    padNo = i;
                    goto found;
                }
            }
            padNo = -1;
            found:;
        }
        switch (m_pointed) {
        case Article_PageChange: {
            int nextPage = m_page;
            for (;;) {
                nextPage++;
                if (nextPage >= Page_Num) {
                    nextPage = 0;
                }
                if ((u32)nextPage <= 1) {
                    if (getThumbNum(nextPage) != 0) {
                        break;
                    }
                } else if (m_mode == Mode_Normal && m_editNum > 0) {
                    break;
                }
            }
            m_page = nextPage;
            dispPage(m_page);
            clearCursorPage(this);
            m_group->Remove(m_objs[Obj_Preview]->m_sceneModel);
            m_pointedThumb = -1;
            m_pointedEdit = -1;
            stopMatColAnim(m_objs[Obj_PageChange]);
            result = 0;
            playSE(0x23);
            break;
        }
        case Article_Random:
            result = 3;
            playSE(0x13);
            break;
        case Article_Back:
            playSE(2);
            result = 2;
            break;
        case Article_ScrollUp: {
            int line = m_editScrollTarget - 1;
            if (line < 0) {
                line = m_editNum - 6;
            }
            m_editScrollTarget = line;
            playSE(0);
            break;
        }
        case Article_ScrollDown: {
            int line = m_editScrollTarget + 1;
            if (line > m_editNum - 6) {
                line = 0;
            }
            m_editScrollTarget = line;
            playSE(0);
            break;
        }
        case Article_ScrollBar:
            m_isDragScrollBar = 1;
            hidePointer();
            playSE(0);
            break;
        case Article_ScrollPageUp: {
            int line = m_editScrollTarget - 6;
            if (line < 0) {
                line = 0;
            }
            m_editScrollTarget = line;
            playSE(0);
            break;
        }
        case Article_ScrollPageDown: {
            int last;
            int line;
            last = m_editNum - 6;
            line = m_editScrollTarget + 6;
            if (line > last) {
                line = last;
            }
            m_editScrollTarget = line;
            playSE(0);
            break;
        }
        default:
            if (m_page != Page_Custom) {
                int index = m_pointedThumb;
                if (index >= 0) {
                    int page = m_page;
                    u8 thumb = getThumb(page, index);
                    int stage;
                    if (thumb == 0xFF) {
                        stage = Stage_Custom;
                    } else {
                        stage = MuStageTblPage::MuStageTblAcces_GetStageKind(page, thumb);
                    }
                    if (stage == Stage_Custom) {
                        m_selKind = Sel_CustomStages;
                    } else {
                        m_selKind = Sel_Stage;
                        m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(stage);
                    }
                    // MATCH-ONLY: temporaries, as above.
                    Vec3f* trans = &Vec3f();
                    *trans = m_objs[Obj_Pointer]->m_trans;
                    Vec2f* temp = &Vec2f(trans->m_x, trans->m_y);
                    Vec2f* cursor = &Vec2f(*temp);
                    Vec2f* pos = &Vec2f();
                    *pos = *cursor;
                    if (!isObjPointed(pos, m_objs[Obj_Icon + index], -1)) {
                        m_pointerJump.m_isRequested = 1;
                        m_pointerJump.m_isEditLine = 0;
                        m_pointerJump.m_index = m_pointedThumb;
                    }
                    playSE(0x13);
                    if (m_mode != Mode_MyMusic) {
                        // MATCH-ONLY: startRumble written out; expanded from the helper, the player and the index swap registers.
                        int i;
                        gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
                        for (i = 0; i < 4; i++, player++) {
                            if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == padNo) {
                                break;
                            }
                        }
                        if (i < 4) {
                            int name = player->m_nameIndex;
                            if (name == 0x78) {
                                name = -1;
                            }
                            muMenu::startRumbleController(padNo, 10, name);
                        }
                    }
                    {
                        gfPadStatus status;
                        g_gfPadSystem->getSysPadStatus(padNo, &status);
                        m_altButton = getAltButton(&status);
                    }
                    m_padNo = padNo;
                    result = 1;
                }
            } else if (m_pointedEdit >= 0) {
                m_selStage = m_pointedEdit;
                m_selKind = Sel_CustomStage;
                playSE(0x13);
                if (m_mode != Mode_MyMusic) {
                    // MATCH-ONLY: as above.
                    int i;
                    gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
                    for (i = 0; i < 4; i++, player++) {
                        if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == padNo) {
                            break;
                        }
                    }
                    if (i < 4) {
                        int name = player->m_nameIndex;
                        if (name == 0x78) {
                            name = -1;
                        }
                        muMenu::startRumbleController(padNo, 10, name);
                    }
                }
                {
                    gfPadStatus status;
                    g_gfPadSystem->getSysPadStatus(padNo, &status);
                    m_altButton = getAltButton(&status);
                }
                m_padNo = padNo;
                result = 1;
            }
            if (result != 1) {
                if ((status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) && m_mode != Mode_MyMusic) {
                    result = 3;
                    playSE(0x13);
                } else {
                    result = 0;
                }
            }
            break;
        }
    }
    return result;
}

// The speed of the pointer for a stick value: nothing for less than 30, then up to 1.
inline float getStickSpeed(const s8& value) {
    int size = static_cast<s8>(value < 0 ? -value : value);
    if (size > 127) {
        size = 127;
    }
    float speed;
    if (size >= 30) {
        speed = (size - 30) / 97.0f;
        if (value < 0) {
            speed = -speed;
        }
    } else {
        speed = 0.0f;
    }
    return speed;
}

void muSelectStageTask::movePointer() {
    const int deadZone = 30;
    const float buttonSpeed = 0.6f;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(m_pointerPad, &status);
    float x;
    float y;
    if ((status.m_buttonsCurrentFrame2.bits & 2) || (status.m_buttonsCurrentFrame2.bits & 1) || (status.m_buttonsCurrentFrame2.bits & 8) || (status.m_buttonsCurrentFrame2.bits & 4)) {
        x = 0.0f;
        y = 0.0f;
        if (status.m_buttonsCurrentFrame2.bits & 2) {
            x = buttonSpeed;
        }
        if (status.m_buttonsCurrentFrame2.bits & 1) {
            x = -buttonSpeed;
        }
        if (status.m_buttonsCurrentFrame2.bits & 8) {
            y = buttonSpeed;
        }
        if (status.m_buttonsCurrentFrame2.bits & 4) {
            y = -buttonSpeed;
        }
    } else {
        {
            char value = status.m_stickX;
            char size = value < 0 ? -value : value;
            int amount = size;
            if (amount > 0x7F) {
                amount = 0x7F;
            }
            if (amount >= deadZone) {
                float result = (float)(amount - deadZone) / 97.0f;
                if (value < 0) {
                    result = -result;
                }
                x = result;
            } else {
                x = 0.0f;
            }
        }
        {
            char value = status.m_stickY;
            char size = value < 0 ? -value : value;
            int amount = size;
            if (amount > 0x7F) {
                amount = 0x7F;
            }
            if (amount >= deadZone) {
                float result = (float)(amount - deadZone) / 97.0f;
                if (value < 0) {
                    result = -result;
                }
                y = result;
            } else {
                y = 0.0f;
            }
        }
    }
    Vec2f pos;
    {
        Vec3f trans;
        trans = m_objs[Obj_Pointer]->m_trans;
        const Vec2f& cursor = Vec2f(static_cast<const Vec2f&>(Vec2f(trans.m_x, trans.m_y)));
        pos = cursor;
    }
    float speedX = 1.6f;
    pos.m_x += x * speedX;
    if (pos.m_x > 30.0f) {
        pos.m_x = 30.0f;
    } else if (pos.m_x < -30.0f) {
        pos.m_x = -30.0f;
    }
    float speedY = 1.6f;
    pos.m_y += y * speedY;
    if (pos.m_y > 19.5f) {
        pos.m_y = 19.5f;
    } else if (pos.m_y < -19.5f) {
        pos.m_y = -19.5f;
    }
    {
        Vec3f trans;
        MuObject* cursor = m_objs[Obj_Pointer];
        trans = cursor->m_trans;
        trans.m_x = pos.m_x;
        trans.m_y = pos.m_y;
        cursor->setTrans(&trans);
    }
}

inline void setMatColAnim(MuObject* obj, float rate) {
    obj->setFrameMatCol(0.0f);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(rate);
}

inline void setAnimAll(MuObject* obj, float rate) {
    obj->setFrame(0.0f);
    obj->m_modelAnim->setUpdateRate(rate);
}

inline void setVisibleFrame(MuObject* obj, float frame) {
    obj->setFrameVisible(frame);
    obj->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
}

// Finds what the pointer is on, and lights it up.
void muSelectStageTask::pointPointer() {
    Vec2f pos;
    pos = getPointerPos();
    int article = getPointedArticle(&pos);
    if ((u32)m_page <= 1) {
        pointPointerThumb(article);
    } else {
        pointPointerEditList(article);
    }
    if (article != m_pointed) {
        switch (m_pointed) {
        case Article_Back:
            setMatColAnim(m_objs[Obj_Back], 0.0f);
            break;
        case Article_PageChange:
            setMatColAnim(m_objs[Obj_PageChange], 0.0f);
            break;
        case Article_Random:
            setAnimAll(m_objs[Obj_Wait], 0.0f);
            break;
        case Article_ScrollUp:
            setAnimAll(m_objs[Obj_ScrollUp], 0.0f);
            break;
        case Article_ScrollDown:
            setAnimAll(m_objs[Obj_ScrollDown], 0.0f);
            break;
        case Article_ScrollBar:
            setVisibleFrame(m_objs[Obj_ScrollBar], 0.0f);
            break;
        }
        switch (article) {
        case Article_Back:
            setMatColAnim(m_objs[Obj_Back], 1.0f);
            break;
        case Article_PageChange:
            setMatColAnim(m_objs[Obj_PageChange], 1.0f);
            break;
        case Article_Random:
            setAnimAll(m_objs[Obj_Wait], 1.0f);
            break;
        case Article_ScrollUp:
            setAnimAll(m_objs[Obj_ScrollUp], 1.0f);
            break;
        case Article_ScrollDown:
            setAnimAll(m_objs[Obj_ScrollDown], 1.0f);
            break;
        case Article_ScrollBar:
            setVisibleFrame(m_objs[Obj_ScrollBar], 2.0f);
            break;
        }
        if (article != Article_None) {
            playSE(0);
        }
        m_pointed = article;
    }
}

void muSelectStageTask::pointPointerThumb(int article) {
    int isChanged = 0;
    int index;
    if (article == m_pointed) {
        return;
    }
    if (article >= Article_Icon && article < Article_EditLine) {
        index = article - Article_Icon;
        if (m_pointed == Article_None && index == m_pointedThumb) {
            isChanged = 0;
        } else {
            isChanged = 1;
        }
    } else if (article != Article_None) {
        index = -1;
    } else {
        index = m_pointedThumb;
        if (index >= 0) {
            if (m_pointed < Article_Icon || m_pointed >= Article_EditLine) {
                isChanged = 1;
            } else {
                isChanged = 0;
            }
        }
    }
    if (index >= 0) {
        setThumbCursor(index);
        if (isChanged) {
            setThumbAnim(this, index, Pose_Focus);
        }
    } else {
        clearCursor();
    }
    if (index >= 0) {
        m_pointedThumb = index;
    }
    // The preview keeps the last panel while the pointer is on nothing.
    int shown;
    if (article != Article_None) {
        shown = article;
    } else {
        shown = Article_None;
        if (m_pointedThumb >= 0) {
            shown = m_pointedThumb + Article_Icon;
        }
    }
    if (shown != Article_None) {
        dispPreview(shown);
    } else {
        m_group->Remove(m_objs[Obj_Preview]->m_sceneModel);
    }
}

void muSelectStageTask::pointPointerEditList(int article) {
    if (article == m_pointed) {
        return;
    }
    int index;
    if (article >= Article_EditLine && article < Article_ScrollUp) {
        index = article + (int)m_editScroll - Article_EditLine;
    } else {
        index = -1;
    }
    if (index >= 0) {
        setEditCursor(index);
    } else {
        clearCursor();
    }
    if (index >= 0) {
        dispEditPreview(index);
    } else if (article != Article_None) {
        dispPreview(article);
    } else {
        m_group->Remove(m_objs[Obj_Preview]->m_sceneModel);
    }
    m_pointedEdit = index;
}

void muSelectStageTask::dispPreview(int article) {
    float frame = -1.0f;
    m_group->Remove(m_objs[Obj_Preview]->m_sceneModel);
    MuObject* object = m_objs[Obj_Preview];
    m_group->Insert(m_group->Size(), object->m_sceneModel);
    if (article >= 2 && article < 0x29) {
        int index = article - 2;
        u8 thumb = getThumb(m_page, index);
        if (thumb != 0xFF) {
            frame = getStageFrameNo__6muMenuFiii(MuStageTblPage::MuStageTblAcces_GetStageKind(m_page, thumb));
        } else {
            frame = 100.0f;
        }
    } else {
        switch (article) {
        case Article_PageChange: {
            static const u8 sFrames[3] = {0x54, 0x52, 0x53};
            int nextPage = m_page;
            for (;;) {
                nextPage++;
                if (nextPage >= Page_Num) {
                    nextPage = 0;
                }
                if ((u32)nextPage <= 1) {
                    if (getThumbNum(nextPage) != 0) {
                        break;
                    }
                } else if (m_mode == Mode_Normal && m_editNum > 0) {
                    break;
                }
            }
            frame = sFrames[nextPage];
            break;
        }
        case Article_Random:
            frame = 80.0f;
            break;
        case Article_Back:
            frame = m_mode == Mode_Online ? 85.0f : 81.0f;
            break;
        }
    }
    if (frame >= 0.0f) {
        object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        object->setFrameTex(frame);
    }
    stopVisibleAnim(object);
    if (m_mode == Mode_Normal) {
        m_msg->printf(0, "");
    }
}

static const char* s_previewMaterial = "thumbnailMat";

inline void setPreviewVisible(MuObject* obj, const muSelectStageFileData* data) {
    obj->setFrameVisible(data->m_unkC ? 2.0f : 1.0f);
}

void muSelectStageTask::dispEditPreview(int index) {
    char name[0x50];
    m_group->Remove(m_objs[Obj_Preview]->m_sceneModel);
    EditEntry* entry = &m_editList[index];
    if (getEditFileKind(entry) == 0) {
        Message::utf16to8(name, s_fileTask->getFileData(entry->m_file)->m_comment);
        m_msg->printf(0, name);
        MuObject* preview = m_objs[Obj_Preview];
        GXTexObj texture;
        GXInitTexObj(&texture, s_fileTask->getFileData(entry->m_file)->m_image, 160, 120, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                     false);
        preview->changeMaterialTex(s_previewMaterial, &texture);
        setPreviewVisible(preview, s_fileTask->getFileData(entry->m_file));
        preview->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        m_group->Insert(m_group->Size(), preview->m_sceneModel);
    }
}

// Returns what is at the position (see Article).

int muSelectStageTask::getPointedArticle(const Vec2f* pos) {
    static const u8 s_buttons[2][2] = {{Obj_PageChange, Article_PageChange}, {Obj_Wait, Article_Random}};
    const int buttonNum = 2;
    const u8* button = s_buttons[0];
    for (int i = 0; i < buttonNum; i++, button += 2) {
        MuObject* obj = m_objs[button[0]];
        if (obj != NULL && isObjPointed(pos, obj, -1)) {
            return button[1];
        }
    }
    if (m_canBack && m_objs[Obj_Back] != NULL && isObjPointed(pos, m_objs[Obj_Back], -1)) {
        return Article_Back;
    }
    int i;
    if (m_page != Page_Custom) {
        for (i = 0; (u32)i < getThumbNum(m_page); i++) {
            if (isObjPointed(pos, m_objs[Obj_Icon + i], -1)) {
                return i + Article_Icon;
            }
        }
    } else {
        if (m_canScrollUp && isObjPointed(pos, m_objs[Obj_EditPos], -1)) {
            return Article_ScrollUp;
        }
        if (m_canScrollDown && isObjPointed(pos, m_objs[Obj_EditPos], 2)) {
            return Article_ScrollDown;
        }
        if ((m_canScrollUp || m_canScrollDown) && isObjPointed(pos, m_objs[Obj_ScrollBar], -1)) {
            return Article_ScrollBar;
        }
        if ((m_canScrollUp || m_canScrollDown) && isObjPointed(pos, m_objs[Obj_ScrollBase], -1)) {
            MuObject* bar = idn_(m_objs[Obj_ScrollBar]);
            Vec3f end;
            end = bar->getGlobalPosition("upN");
            if (end.m_y < pos->m_y) {
                return Article_ScrollPageUp;
            }
            end = bar->getGlobalPosition("downN");
            if (end.m_y > pos->m_y) {
                return Article_ScrollPageDown;
            }
        }
        MenuRoot* root = dynamic_cast<MenuRoot*>(gfTaskScheduler::getInstance()->getTask("SelectStageTask"));
        root->scene->CalcWorld();
        int index = (int)m_editScroll;
        for (i = 0; i < m_dispEditNum; i++, index++) {
            EditEntry* const& entry = static_cast<EditEntry*>(&m_editList[index]);
            if (getEditFileKind(entry) == 0 && isObjPointed(pos, m_objs[Obj_EditLine + i], -1)) {
                return i + Article_EditLine;
            }
        }
    }
    return Article_None;
}

// The area of an object is between its nodes colL and colR (with the number behind the names, if there is one).
int muSelectStageTask::isObjPointed(const Vec2f* pos, MuObject* obj, int number) {
    char left[8];
    char right[8];
    char suffix[8];
    strcpy(left, "colL");
    strcpy(right, "colR");
    if (number >= 0) {
        sprintf(suffix, "%d", number);
        strcat(left, suffix);
        strcat(right, suffix);
    }
    Vec3f leftPos;
    leftPos = obj->getGlobalPosition(left);
    Vec3f rightPos;
    rightPos = obj->getGlobalPosition(right);
    if (pos->m_x >= leftPos.m_x && pos->m_x <= rightPos.m_x && pos->m_y >= leftPos.m_y && pos->m_y <= rightPos.m_y) {
        return 1;
    }
    return 0;
}

// Plays an animation of a panel with its shadow (index < 0: the panel that changes the page).
static inline void setThumbAnim(muSelectStageTask* task, int index, int pose) {
    static const char* s_iconName = "MenSelmapIcon";
    static MuAnimNameData s_iconAnims[] = {
        {10.0f, 10.0f, 0, s_iconName, 1},
        {0.0f, 10.0f, 0, s_iconName, 1},
        {11.0f, 20.0f, 0, s_iconName, 1},
        {21.0f, 30.0f, 0, s_iconName, 1},
    };
    static const char* s_changeName = "MenSelmapChange";
    static MuAnimNameData s_changeAnims[] = {
        {10.0f, 10.0f, 0, s_changeName, 1},
        {0.0f, 10.0f, 0, s_changeName, 1},
        {11.0f, 20.0f, 0, s_changeName, 1},
        {21.0f, 30.0f, 0, s_changeName, 1},
    };
    if (index >= 0) {
        task->m_objs[muSelectStageTask::Obj_Icon + index]->setAnimName(&s_iconAnims[pose], true);
    } else {
        task->m_objs[muSelectStageTask::Obj_PageChange]->setAnimName(&s_changeAnims[pose], true);
    }
    if (index >= 0) {
        task->m_objs[muSelectStageTask::Obj_IconShadow + index]->setAnimName(&s_iconAnims[pose], true);
    }
}

static inline void setPreviewAnim(muSelectStageTask* task, int pose) {
    static const char* s_previewName = "MenSelmapPreview";
    static MuAnimNameData s_previewAnims[] = {
        {9.0f, 9.0f, 0, s_previewName, 1},
        {0.0f, 9.0f, 0, s_previewName, 1},
        {10.0f, 19.0f, 0, s_previewName, 1},
    };
    static MuAnimNameData s_myMusicAnims[] = {
        {29.0f, 29.0f, 0, s_previewName, 1},
        {20.0f, 29.0f, 0, s_previewName, 1},
        {30.0f, 39.0f, 0, s_previewName, 1},
    };
    if (!task->isMyMusic()) {
        task->m_objs[muSelectStageTask::Obj_Preview]->setAnimName(&s_previewAnims[pose], true);
    } else {
        task->m_objs[muSelectStageTask::Obj_Preview]->setAnimName(&s_myMusicAnims[pose], true);
    }
}

static inline void setBackAnim(muSelectStageTask* task, int pose) {
    static const char* s_backName = "MenSelmapBack";
    static MuAnimNameData s_backAnims[] = {
        {9.0f, 9.0f, 0, s_backName, 1},
        {0.0f, 9.0f, 0, s_backName, 1},
        {10.0f, 19.0f, 0, s_backName, 1},
    };
    task->m_objs[muSelectStageTask::Obj_Back]->setAnimName(&s_backAnims[pose], true);
}

void muSelectStageTask::resumeSelect() {
    setAllThumbAnim(Pose_Appear);
    m_frame = 0;
    m_pointed = Article_None;
    m_step = Step_Selecting;
    m_decision = 0;
}

// Takes one of the stages that were not played yet (all of them again when there is none left).
muSelectStageTask::StageRef muSelectStageTask::selectRandom(int useCustom) {
    StageRef list[1117];
    s64* played = m_playedStages;
    int num = makeRandomStageListBody(list, *played, 1, useCustom);
    if (num <= 0) {
        *played = 0;
        memset(m_playedCustom, 0, 0x80);
        num = makeRandomStageListBody(list, *played, 1, useCustom);
        if (num <= 0) {
            num = makeRandomStageListBody(list, *played, 0, useCustom);
        }
    }
    return list[(int)(num * lbl_805A0420.randf())];
}

// Takes the next stage in the order of the list. The first one is random.
muSelectStageTask::StageRef muSelectStageTask::selectSequential() {
    StageRef list[1117];
    s64* played = m_sequentialStages;
    int num = makeRandomStageListBody(list, *played, 1, 0);
    if (num <= 0) {
        *played = 0;
        memset(m_playedCustom, 0, 0x80);
        num = makeRandomStageListBody(list, *played, 1, 0);
        if (num <= 0) {
            num = makeRandomStageListBody(list, *played, 0, 0);
        }
    }
    int index;
    if (*m_sequentialStarted == 0) {
        index = num * lbl_805A0420.randf();
        for (int i = 0; i < index; i++) {
            *m_sequentialStages |= (s64)1 << list[i].m_stage;
        }
        *m_sequentialStarted = true;
    } else {
        index = 0;
    }
    return list[index];
}

// The bit of the stage in the stage switch of the save data (see muProcStageSwitch).
inline s64 getStageSwitchBit(int stage) {
    if (stage >= 31) {
        return (s64)1 << (stage + 9);
    }
    return (s64)1 << stage;
}

inline int isStageSwitchOn(int stage) {
    gmGlobalRecord::MenuData* record = g_GameGlobal->getGlobalRecordMenuDatap();
    if (record->m_stageSwitch.m_mask & getStageSwitchBit(stage)) {
        return true;
    }
    return false;
}

// Lists the stages that are not in `played` (and that the stage switch allows).
int muSelectStageTask::makeRandomStageListBody(StageRef* list, s64 played, int checkSwitch, int useCustom) {
    long page;
    int num = 0;
    for (page = 0; page < Page_Num; page++) {
        if (page != Page_Custom) {
            for (int i = 0; (u32)i < getThumbNum(page); i++) {
                int stage;
                u8 thumb = getThumb(page, i);
                if (thumb == 0xFF) {
                    stage = Stage_Custom;
                } else {
                    stage = MuStageTblPage::MuStageTblAcces_GetStageKind(page, thumb);
                }
                if (checkSwitch && !isStageSwitchOn(stage)) {
                    continue;
                }
                if ((played & ((s64)1 << stage)) == 0) {
                    list->m_page = page;
                    num++;
                    list->m_index = i;
                    list->m_stage = stage;
                    list++;
                }
            }
        } else if (s_fileTask != NULL && useCustom) {
            if (checkSwitch && !isStageSwitchOn(Stage_Custom)) {
                continue;
            }
            int fileNum = s_fileTask->getNumFile(0);
            if (fileNum > 1000) {
                fileNum = 1000;
            }
            for (int i = 0; i < fileNum; i++) {
                if (!(m_playedCustom[i / 32] & (1 << (i % 32)))) {
                    list->m_page = page;
                    num++;
                    list->m_index = i;
                    list->m_stage = Stage_Custom;
                    list++;
                }
            }
        }
    }
    return num;
}

// The random (or sequential) choice for the modes that do not show the screen.
void muSelectStageTask::processDefaultWithoutScreen() {
    StageRef ref;
    switch (m_randomStep) {
    case 0: {
        bool hasCustom = false;
        if (s_fileTask != NULL && s_fileTask->m_lists[0].m_isUsed == 1) {
            hasCustom = true;
            if (s_fileTask->getFileListRevesion(0) <= 0) {
                return;
            }
        }
        if ((u32)(m_mode - 3) <= 1) {
            int useCustom;
            if (m_unk6168 || isOnlineMode(m_mode) || !hasCustom) {
                useCustom = false;
            } else {
                useCustom = true;
            }
            ref = selectRandom(useCustom);
        } else {
            ref = selectSequential();
        }
        if (ref.m_page != Page_Custom) {
            m_selKind = Sel_Stage;
            m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.m_stage);
        } else {
            m_selKind = Sel_CustomStage;
            m_selStage = ref.m_index;
        }
        if (ref.m_page == Page_Custom) {
            s_fileTask->m_devNotReady = 1;
            s_fileTask->requestEdit(0, ref.m_index);
            m_randomStep = 1;
            m_playedCustom[m_selStage / 32] |= 1 << (m_selStage % 32);
        } else {
            m_randomStep = 3;
            if ((u32)(m_mode - 3) <= 1) {
                *m_playedStages |= (s64)1 << ref.m_stage;
            } else {
                *m_sequentialStages |= (s64)1 << ref.m_stage;
            }
        }
        m_random = ref;
        break;
    }
    case 1:
        if (s_fileTask->m_edit.m_state != 0) {
            return;
        }
        m_playedCustom[m_selStage / 32] |= 1 << (m_selStage % 32);
        if (s_fileTask->m_edit.m_error != 0) {
            OSReport("エディットステージデータが異常なので、通常ステージから再選択します。\n");
            m_unk6168 = true;
            m_randomStep = 0;
            return;
        }
        m_randomStep = 3;
        break;
    }
    if (m_randomStep == 3 && m_decision != 1) {
        if (isOnline()) {
            fn_800CA73C(g_muWifiInterfaceTask, m_selStage);
        }
        m_decision = 1;
        m_step = Step_End;
    }
}

extern "C" muSelectStageFileTask* fn_11_7590(int arg) {
    muSelectStageFileTask* task = new (Heaps::MenuInstance) muSelectStageFileTask;
    if (static_cast<u8>(g_GameGlobal->m_appData->_0x0[0x10]) != 0) {
        task->m_lists[0].m_isUsed = 1;
    }
    task->m_deviceMask = arg;
    task->m_state = 0;
    return task;
}

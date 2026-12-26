// MATCH-ONLY: the stage browser calls muMenuController::setAButtonPushedControllerData without an object.
#define MU_MENU_CONTROLLER_STATIC_A_BUTTON
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <ms/ms_message.h>
#include <mt/mt_prng.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_stage_edit_ui.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <sc/sc_edit_select.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>

// Functions of the other modules that have no declaration yet, by the names that the other menus use.
// muCollection::isDropReady
extern "C" int fn_800C39D8(void* collection);
// HYPOTHESIS: muCollectionViewer::initMsg(flags)
extern "C" void fn_6_1ECC(muCollectionViewer* viewer, u32 flags);
// muCollectionViewer::createNoticeWindow(text, size), named by the map without its parameters.
extern "C" void createNoticeWindow__18muCollectionViewerFv(void* self, void* buf, int len);

sndBgmTitleData* muStageEditSelectTask::NewData::getBgmData() const {
    return lbl_805A01D8->getSeriesTitleData(unk8, unkC);
}

static inline muStageEditSelectTask::Work* createWork() {
    return new (Heaps::MenuInstance) muStageEditSelectTask::Work("snap_PhotoMat");
}

muStageEditSelectTask* muStageEditSelectTask::create(scEditSelect* scene) {
    muStageEditSelectTask* task = new (Heaps::MenuInstance) muStageEditSelectTask("StageEdit");
    task->m_work = createWork();
    task->getWork()->m_scene = scene;
    lbl_805A01D8->setupBGMList();
    return task;
}

muStageEditSelectTask::~muStageEditSelectTask() { }

muStageEditSelectTask::Work::~Work() { }

void muStageEditSelectTask::playBGM() {
    if ((u32)g_sndSystem->getBGMId() != 0x270F) {
        g_sndSystem->playBGM(0x270F, 0, true);
    }
}

// Asks for the files of the browser: the models, the wait window and the texts.
void muStageEditSelectTask::loadResource() {
    muCollectionViewer::initProc();
    // HYPOTHESIS: Work's words at 0x00 and 0x9C start a utility::AutoResFile each; Work does not declare them as such yet,
    // because their constructors and destructors would then be part of Work's.
    reinterpret_cast<utility::AutoResFile*>(&m_work->m_unk000)->request("/menu/collection/StgeditSel.brres", Heaps::MenuResource, 0);
    reinterpret_cast<utility::AutoResFile*>(&m_work->m_unk09C)->request("/menu/common/Wait.brres", Heaps::MenuResource, 0);
    reinterpret_cast<utility::AutoFile*>(&getWork()->m_msgFile[0])->request("/menu/msg/st_edit_sel.msbin", Heaps::MenuResource, 0);
    reinterpret_cast<utility::AutoFile*>(&getWork()->m_msgFile[1])->request("/menu/msg/save_load.msbin", Heaps::MenuResource, 0);
    getWork()->m_soundMsg.request("/menu/msg/sound.msbin", Heaps::MenuResource, 0);
    getWork()->m_titleMsg.request("/menu/msg/snd_title.msbin", Heaps::MenuResource, 0);
    muMenu::loadMenuSound();
}

// HYPOTHESIS: the name of an animation of a picture; like muCollectionName, but made from a reference to the text.
struct Unk125FCName {
    char m_str[0x41];

    Unk125FCName(const char* const& str) {
        m_str[0] = 0;
        strcat(m_str, str);
    }
};
// HYPOTHESIS: an animation of a picture: its name and the numbers of the two models and of the group (changePicAnim).
struct Unk125FC {
    Unk125FCName m_name;
    u8 m_object;
    u8 m_object2;
    u8 m_group;
};
static_assert(sizeof(Unk125FC) == 0x44, "Class is wrong size!");

void muStageEditSelectTask::createModel() {
    muCollectionViewer::createObjResFile("StgeditSel");
    static Unk125FC anims[6] = {
        { "MenStgeditSelPreview1_TopN", 0x19, 0x19, 0x13 },
        { "MenStgeditSelPhoto2_TopN", 0x1E, 0x1E, 0x16 },
        { "MenStgeditSelNew0_TopN", 0x1A, 0x1A, 0x16 },
        { "MenStgeditSelNew1_TopN", 0x1D, 0x1D, 0x17 },
        { "MenStgeditSelNew2_TopN", 0x1B, 0x1B, 0x17 },
        { "MenStgeditSelNew3_TopN", 0x1C, 0x1C, 0x17 },
    };
    changePicAnim(anims[0].m_name.m_str, 6, m_work);
    static const u8 panelMotion[] = { 4, 0x19, 4, 5, 0x1A, 3 };
    muCollectionViewer::getNumPanel(panelMotion, 2);
    Work* work = getWork();
    work->m_scene->setMotionObj(&work->m_objs[0], 0x1F);
    nw4r::g3d::ScnMdlExpand* group = m_work->m_unk184[5];
    group->PushBack(m_work->m_objs[29]->m_sceneModel, "pos00");
    group->PushBack(m_work->m_objs[27]->m_sceneModel, "pos00");
    group->PushBack(m_work->m_objs[28]->m_sceneModel, "pos00");
    {
        MuObject* object = m_work->m_objs[29];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(1);
        muCollectionName nameD = nameC;
        object->changeClrAnimNIf(nameD.m_str);
    }
    {
        MuObject* object = m_work->m_objs[29];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(0);
        muCollectionName nameD = nameC;
        object->changeNodeAnimNIf(nameD.m_str);
    }
    m_work->m_objs[29]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    {
        MuObject* object = m_work->m_objs[27];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(0);
        muCollectionName nameD = nameC;
        object->changeNodeAnimNIf(nameD.m_str);
    }
    m_work->m_objs[27]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    {
        MuObject* object = m_work->m_objs[27];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(0);
        muCollectionName nameD = nameC;
        object->changeClrAnimNIf(nameD.m_str);
    }
    m_work->m_objs[27]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    {
        MuObject* object = m_work->m_objs[28];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(0);
        muCollectionName nameD = nameC;
        object->changeNodeAnimNIf(nameD.m_str);
    }
    m_work->m_objs[28]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    {
        MuObject* object = m_work->m_objs[28];
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(0);
        muCollectionName nameD = nameC;
        object->changeClrAnimNIf(nameD.m_str);
    }
    m_work->m_objs[28]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    expandPic(3);
}

void muStageEditSelectTask::onPreCheckFinished() {
    // HYPOTHESIS: the stage-edit record keeps the collection cursor at 0x24A0.
    gmStageEditData* data = g_GameGlobal->m_stageEditData;
    // HYPOTHESIS: the name of the file follows the cursor (m_name), as in muCollection::FileKey.
    int count = getFileIndex((const muCollection::FileKey&)data->m_cursor);
    if (count >= 0) {
        m_work->m_curMedia = data->m_cursor;
        m_work->m_numFiles = m_work->m_extraPanel + count;
    }
    if ((u32)g_sndSystem->getBGMId() != 0x270F) {
        g_sndSystem->playBGM(0x270F, 0, true);
    }
}

// The texts of the pop-up menu and of the settings of a new stage.
void muStageEditSelectTask::initMsg(u32 flags) {
    fn_6_1ECC(this, flags | 4);
    m_work->m_msg->attachScnMdlSimple(0x11, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[25]->m_sceneModel), 0, 0.0625f);
    m_work->m_msg->setFontColor(0x11, 0xFF, 0xFF, 0xFF, 0xFF);
    m_work->m_msg->attachScnMdlSimple(0x12, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[25]->m_sceneModel), 1, 0.0625f);
    m_work->m_msg->setFontColor(0x12, 0x45, 0x46, 0x5E, 0xFF);
    m_work->m_msg->attachScnMdlSimple(0x13, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[25]->m_sceneModel), 2, 0.0625f);
    m_work->m_msg->setFontColor(0x13, 0x45, 0x46, 0x5E, 0xFF);
    u32 indices[2] = { 0x14, 0x15 };
    for (u32 i = 0; i < 2; i++) {
        m_work->m_msg->attachScnMdlSimple(indices[i], reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[26]->m_sceneModel), i, 0.0625f);
        m_work->m_msg->setFontColor(indices[i], 0, 0, 0, 0xFF);
    }
}

void muStageEditSelectTask::getMineLabel(muCollectionMsgBuf* buf) {
    void* data = m_work->m_msgFile[0].m_handle.getBuffer();
    u32 size;
    char* text;
    Message::getPrintIndexData(data, 6, &text, &size);
    u32 length = size;
    int used = buf->m_size;
    memcpy(buf->m_data + used, text, length);
    buf->m_size = used + length;
}

void muStageEditSelectTask::getNewLabel(muCollectionMsgBuf* buf) {
    void* data = m_work->m_msgFile[0].m_handle.getBuffer();
    u32 size;
    char* text;
    Message::getPrintIndexData(data, 7, &text, &size);
    u32 length = size;
    int used = buf->m_size;
    memcpy(buf->m_data + used, text, length);
    buf->m_size = used + length;
}

void muStageEditSelectTask::addObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Insert(root->sceneItemsCount, static_cast<nw4r::g3d::ScnObj*>(obj));
}

void muStageEditSelectTask::removeObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Remove(static_cast<nw4r::g3d::ScnObj*>(obj));
}

void* muStageEditSelectTask::getScnRoot() {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    if (menuRoot->m_isLoaded) {
        return menuRoot->scene;
    }
    return NULL;
}

void muStageEditSelectTask::setPanelStateCore(int state, int unk) {
    // HYPOTHESIS: the table takes the names of the two panels, 11 animations each, and tells for each state which one to play.
    static const char* sPanelName = "MenStgeditSelPanel_TopN__0";
    static const char* sCursorName = "MenStgeditSelCursor_TopN__0";
    static muCollectionViewer::PanelMotionTable sTable(sPanelName, sCursorName);
    m_work->m_objs[1]->setAnimName(&sTable.m_anim[0][sTable.m_index[state]], false);
    if (unk != 0) {
        m_work->m_objs[23]->setAnimName(&sTable.m_anim[1][sTable.m_index[state]], false);
    }
    m_work->m_panelState = state;
}

void muStageEditSelectTask::onDecided(int pad) {
    if (m_work->m_numFiles > 0) {
        getWork()->m_unk1D4C = 0;
        m_work->m_state = 0x17;
    } else {
        getWork()->m_pad = pad;
        getWork()->m_exitMode = -1;
        getWork()->m_unk1D44 = 0x1B;
        getWork()->m_unk1D48 = 0;
        m_work->m_state = 0x19;
    }
    g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
}

void muStageEditSelectTask::controlExit() {
    if (fn_800C39D8(m_work->m_collection)) {
        int exitMode = getWork()->m_exitMode;
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = exitMode;
        manager->processStep = 2;
    }
}

void muStageEditSelectTask::controlLoadFinish() {
    m_work->m_exitRequest = 1;
}

void muStageEditSelectTask::onLoadFailed() {
    removeObjCore(m_work->m_objs[30]->m_sceneModel);
}

// A file was picked: a stage opens the pop-up menu, and a file that cannot be used shows a notice.
void muStageEditSelectTask::controlPopUpStart() {
    struct {
        char m_data[0x200];
        int m_size;

        void append(const char* text, const u32 size) {
            int used = m_size;
            memcpy(m_data + used, text, size);
            m_size = used + size;
        }
    } notice;
    int id = getCurFileID();
    if (id < 0) {
        m_work->m_state = 0;
        return;
    }
    const muCollectionFileName& fileName = getFileHandle(id);
    Summary* summary = &m_work->m_summaries[fileName];
    if (!summary->m_isLoaded) return;
    notice.m_size = 0;
    if (summary->m_info == NULL) {
        u32 size;
        char* text;
        Message::getPrintIndexData(m_work->m_msgFile[2].m_handle.getBuffer(), 0x3A, &text, &size);
        notice.append(text, size);
        createNoticeWindow__18muCollectionViewerFv(this, notice.m_data, notice.m_size);
        return;
    }
    int kind = static_cast<u8*>(summary->m_info)[8];
    switch (kind) {
    case 0: {
        MuObject* object = m_work->m_objs[30];
        addObjCore(object->m_sceneModel);
        {
            nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
            muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
            muCollectionName nameB = nameA;
            nameB.addSeparator();
            muCollectionName nameC = nameB;
            nameC.addNumber(0);
            muCollectionName nameD = nameC;
            object->changeClrAnimNIf(nameD.m_str);
        }
        {
            nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
            muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
            muCollectionName nameB = nameA;
            nameB.addSeparator();
            muCollectionName nameC = nameB;
            nameC.addNumber(0);
            muCollectionName nameD = nameC;
            object->changeNodeAnimNIf(nameD.m_str);
        }
        object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        object->setFrameNode(0.0f);
        m_work->m_state = 0x18;
        break;
    }
    case 1:
    case 2: {
        u32 size;
        char* text;
        Message::getPrintIndexData(m_work->m_msgFile[0].m_handle.getBuffer(), 5, &text, &size);
        notice.append(text, size);
        createNoticeWindow__18muCollectionViewerFv(this, notice.m_data, notice.m_size);
        break;
    }
    case 3:
        getWork()->m_exitMode = 1;
        getWork()->m_unk1D44 = 4;
        getWork()->m_unk1D48 = 0;
        m_work->m_state = 0x19;
        break;
    }
}

u32 muStageEditSelectTask::getCurFileID() const {
    Work* work = getWork();
    u32 count = work->m_extraPanel != 0 ? work->m_numFiles - 1 : work->m_numFiles;
    return count < getNumPic(work->m_curMedia) ? count : 0x80000000;
}

int muStageEditSelectTask::getNumPic(int media) const {
    return m_work->m_media[media].m_numPic;
}

muCollectionFileName muStageEditSelectTask::getFileHandle(int index) {
    return muCollectionFileName(m_work->m_media[m_work->m_curMedia].m_names, index);
}

// HYPOTHESIS: a view of the browser work words that the pop-up menu reads.
struct muStageEditBrowserWork {
    u8 unk0000[0x1B54];
    u32 m_repeat;       // 0x1B54 HYPOTHESIS: the direction buttons of this frame (1 up, 2 down)
    u8 unk1B58[0x1CED - 0x1B58];
    u8 m_popUpCancel;   // 0x1CED
};

void muStageEditSelectTask::controlPopUp() {
    if ((m_input & 4) || reinterpret_cast<muStageEditBrowserWork*>(m_work)->m_popUpCancel) {
        removeObjCore(m_work->m_objs[30]->m_sceneModel);
        m_work->m_state = 0;
    } else if (m_input & 2) {
        reinterpret_cast<muMenuController*>(this)->setAButtonPushedControllerData();
        switch (getWork()->m_unk1D4C) {
        case 0:
            if (showNoFreeBlock() != 0) return;
            getWork()->m_exitMode = 0;
            m_work->m_state = 4;
            break;
        case 1:
            getWork()->m_exitMode = 1;
            getWork()->m_unk1D44 = 4;
            getWork()->m_unk1D48 = 0x18;
            m_work->m_state = 0x19;
            break;
        }
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
    } else {
        u32 repeat = reinterpret_cast<muStageEditBrowserWork*>(m_work)->m_repeat;
        int cursor = getWork()->m_unk1D4C;
        int next = cursor;
        if (repeat & 1) {
            next = (cursor - 1 > 0) ? cursor - 1 : 0;
        } else if (repeat & 2) {
            next = (cursor + 1 < 1) ? cursor + 1 : 1;
        }
        if (next != cursor) {
            getWork()->m_unk1D4C = next;
            m_work->m_objs[30]->setFrameNode((float)next);
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
    }
}

void muStageEditSelectTask::controlPopUpCheckStart() {
    muStageEditCollection* collection = static_cast<muStageEditCollection*>(m_work->m_collection);
    if (collection->unk350 == 0) {
        reinterpret_cast<muCollection*>(collection)->checkLimit(getWork()->m_curMedia);
        m_work->m_state = 0x1A;
    }
}

void muStageEditSelectTask::controlPopUpChecking() {
    muStageEditCollection* collection = static_cast<muStageEditCollection*>(m_work->m_collection);
    if (collection->unk350 == 0) {
        if (collection->unk354 != 0) {
            getWork()->m_exitMode = -1;
            m_work->m_state = getWork()->m_unk1D48;
        } else if (showNoFreeBlock() == 0) {
            m_work->m_state = getWork()->m_unk1D44;
        }
    }
}

// The settings of a new stage start with a music that is picked at random.
void muStageEditSelectTask::controlNewDataStart() {
    Work* work = getWork();
    work->m_newDataSel = 0;
    work->m_newData.unk0 = 0;
    work->m_newData.unk4 = 0;
    work->m_newData.unk8 = 0;
    work->m_newData.unkC = 0;
    sndBgmRateSystem* bgmSystem = lbl_805A01D8;
    int count = 0;
    for (u32 i = 0; i < 21; i++) {
        if (bgmSystem->getSeriesTitleCount(i) != 0) count++;
    }
    work->m_newData.unk8 = randi(count);
    work->m_newData.unkC = randi(bgmSystem->getSeriesTitleCount(work->m_newData.unk8));
    setPadIcon();
    setNewDataCursor(0, 0);
    MuObject* object = m_work->m_objs[26];
    nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
    muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
    muCollectionName nameB = nameA;
    nameB.addSeparator();
    muCollectionName nameC = nameB;
    nameC.addNumber(0);
    muCollectionName nameD = nameC;
    object->changeNodeAnimNIf(nameD.m_str);
    addObjCore(m_work->m_objs[37]);
    m_work->m_state = 0x1C;
}

// Shows the button of the controller that tries the music out.
void muStageEditSelectTask::setPadIcon() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(getWork()->m_pad, &status);
    MuObject* object = m_work->m_objs[29];
    float frame;
    if (status.m_error != 0) {
        frame = -1.0f;
    } else {
        switch (status.m_controllerType) {
        case 0: frame = 0.0f; break;
        case 1: frame = 2.0f; break;
        case 2: frame = 3.0f; break;
        case 3: frame = 1.0f; break;
        default: frame = 4.0f; break;
        }
    }
    if (frame >= 0.0f) {
        object->setFrameFlg(frame, 4);
    }
}

// The settings of a new stage: the cursor moves between the rows, B leaves, A on the last row decides and A on the
// music row tries the music out.
void muStageEditSelectTask::controlNewData() {
    setPadIcon();
    MuObject* object = m_work->m_objs[26];
    if (!object->isNodeAnimFinished()) return;
    if (m_input & 4) {
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(1);
        muCollectionName nameD = nameC;
        object->changeNodeAnimNIf(nameD.m_str);
        m_work->m_state = 0x1D;
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        return;
    }
    u32 trigger = m_work->m_trigger;
    Work* const work = getWork();
    int dx = 0;
    int dy = 0;
    int decided = 0;
    if (m_input & 1) {
        if (work->m_newDataSel < 4) dy = 4;
        else decided = 1;
    } else if (m_input & 2) {
        switch (work->m_newDataSel) {
        case 4:
            decided = 1;
            break;
        case 3: {
            sndBgmTitleData* bgm = work->m_newData.getBgmData();
            if (bgm != NULL) {
                int id = -1;
                if (work->m_newDataBgm != bgm->m_playId) id = bgm->m_playId;
                work->m_newDataBgm = id;
                m_work->m_objs[29]->setFrameVisible(id >= 0);
                g_sndSystem->stopBGM(0);
                g_sndSystem->playBGM(work->m_newDataBgm < 0 ? 0x270F : work->m_newDataBgm, 0, true);
            }
            break;
        }
        default:
            dy = 1;
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            break;
        }
    } else if (trigger & 8) {
        dy = -1;
    } else if (trigger & 4) {
        dy = 1;
    } else if (trigger & 1) {
        dx = -1;
    } else if (trigger & 2) {
        dx = 1;
    }
    if (decided) {
        muMenuController::setAButtonPushedControllerData();
        work->m_exitMode = 2;
        nw4r::g3d::ResMdlData* mdl = object->m_resMdl.ptr();
        muCollectionName nameA(mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
        muCollectionName nameB = nameA;
        nameB.addSeparator();
        muCollectionName nameC = nameB;
        nameC.addNumber(1);
        muCollectionName nameD = nameC;
        object->changeNodeAnimNIf(nameD.m_str);
        m_work->m_state = 0x1D;
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
    } else if (dx != 0 || dy != 0) {
        NewData prev = work->m_newData;
        int prevSel = work->m_newDataSel;
        setNewDataCursor(dx, dy);
        if (prev.unk0 != work->m_newData.unk0 || prev.unk4 != work->m_newData.unk4 ||
            prev.unk8 != work->m_newData.unk8 || prev.unkC != work->m_newData.unkC ||
            prevSel != work->m_newDataSel) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
    }
}

// Moves the cursor of the settings of a new stage by dy rows, and changes the setting of that row by dx.
void muStageEditSelectTask::setNewDataCursor(int dx, int dy) {
    MuObject* cursor;
    Work* const work = getWork();
    sndBgmRateSystem* bgmSystem = lbl_805A01D8;
    cursor = m_work->m_objs[29];
    int row = work->m_newDataSel + dy;
    row = row > 0 ? row : 0;
    work->m_newDataSel = row < 4 ? row : 4;
    switch (work->m_newDataSel) {
    case 0: {
        int value = work->m_newData.unk0 + dx;
        value = value > 0 ? value : 0;
        work->m_newData.unk0 = value < 2 ? value : 2;
        cursor->setFrameNode(work->m_newData.unk0);
        break;
    }
    case 1: {
        int value = work->m_newData.unk4 + dx;
        value = value > 0 ? value : 0;
        work->m_newData.unk4 = value < 2 ? value : 2;
        cursor->setFrameNode(work->m_newData.unk4 + 3);
        break;
    }
    case 2:
        cursor->setFrameNode(6.0f);
        do {
            work->m_newData.unk8 = (dx + work->m_newData.unk8 + 21) % 21;
            if (dx != 0) work->m_newData.unkC = 0;
        } while (bgmSystem->getSeriesTitleCount(work->m_newData.unk8) == 0);
        break;
    case 3:
        cursor->setFrameNode(7.0f);
        if (dx != 0) {
            work->m_newData.unkC += dx;
            do {
                if ((int)work->m_newData.unkC < 0) {
                    work->m_newData.unk8 = (work->m_newData.unk8 + 20) % 21;
                    work->m_newData.unkC += bgmSystem->getSeriesTitleCount(work->m_newData.unk8);
                } else {
                    int count = bgmSystem->getSeriesTitleCount(work->m_newData.unk8);
                    if ((int)work->m_newData.unkC >= count) {
                        work->m_newData.unkC -= count;
                        work->m_newData.unk8 = (work->m_newData.unk8 + 22) % 21;
                    }
                }
            } while (bgmSystem->getSeriesTitleCount(work->m_newData.unk8) == 0);
        }
        break;
    case 4:
        cursor->setFrameNode(8.0f);
        break;
    }
    m_work->m_objs[27]->setFrameNode(work->m_newData.unk0);
    m_work->m_objs[27]->setFrameMatCol(work->m_newData.unk0);
    m_work->m_objs[28]->setFrameNode(work->m_newData.unk4);
    m_work->m_objs[28]->setFrameMatCol(work->m_newData.unk4);
    sndBgmTitleData* bgm = lbl_805A01D8->getSeriesTitleData(work->m_newData.unk8, work->m_newData.unkC);
    if (bgm != NULL) {
        m_work->m_msg->printIndex(0x14, bgm->m_series, work->m_soundMsg.m_handle.getBuffer());
        m_work->m_msg->printIndex(0x15, bgm->m_msgIndex, work->m_titleMsg.m_handle.getBuffer());
        cursor->setFrameVisible(work->m_newDataBgm == bgm->m_playId);
    }
}

void muStageEditSelectTask::controlNewDataExit() {
    if (m_work->m_objs[26]->isNodeAnimFinished()) {
        removeObjCore(m_work->m_objs[37]);
        if (getWork()->m_exitMode < 0) {
            m_work->m_state = 0;
        } else {
            m_work->m_exitRequest = 1;
        }
    }
}

// When the chosen medium has no room for a new stage, a notice tells how many blocks are needed.
int muStageEditSelectTask::showNoFreeBlock() {
    static int sNumBlocks = 1; // HYPOTHESIS: the blocks that a stage takes
    removeObjCore(m_work->m_objs[30]->m_sceneModel);
    bool full = unk_2FA0() == 0;
    if (m_work->m_curMedia == 1 && !gfFileIO::checkSDInserted()) full = false;
    if (!full) return 0;
    struct {
        char m_data[0x200];
        int m_size;

        void append(const char* text, u32 size) {
            int used = m_size;
            memcpy(m_data + used, text, size);
            m_size = used + size;
        }
        void addNumber(int number) { sprintf(m_data + strlen(m_data), "%d", number); }
    } notice, number;
    notice.m_size = 0;
    if (getWork()->m_curMedia == 0) {
        struct {
            char* m_text;
            u32 m_size;
        } head, tail;
        Message::getPrintIndexData(m_work->m_msgFile[0].m_handle.getBuffer(), 4, &tail.m_text, &tail.m_size);
        Message::getPrintIndexData(m_work->m_msgFile[0].m_handle.getBuffer(), 3, &head.m_text, &head.m_size);
        notice.append(head.m_text, head.m_size);
        number.m_data[0] = 0;
        number.addNumber(sNumBlocks);
        u32 size = strlen(number.m_data);
        notice.append(number.m_data, size);
        notice.append(tail.m_text, tail.m_size);
    } else {
        u32 size;
        char* text;
        Message::getPrintIndexData(m_work->m_msgFile[2].m_handle.getBuffer(), 0x50, &text, &size);
        notice.append(text, size);
    }
    g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
    createNoticeWindow__18muCollectionViewerFv(this, notice.m_data, notice.m_size);
    return 1;
}

void muStageEditSelectTask::cancelAndExit() {
    getWork()->m_exitMode = 3;
    m_work->m_exitRequest = 1;
}

// The name and the comment of the stage, and the title of its music.
void muStageEditSelectTask::dispPreviewCore(void* info) {
    removeObjCore(m_work->m_objs[36]);
    addObjCore(m_work->m_objs[36]);
    char name[0x4C];
    char comment[0x54];
    char converted1[0x44];
    char converted2[0x54];
    wchar_t text1[17];
    wchar_t text2[21];
    u8* p = static_cast<u8*>(info) + 0x54;
    memcpy(text1, p, 0x20);
    text1[16] = 0;
    name[0] = 0;
    Message::utf16to8(converted1, text1);
    strcat(name, converted1);
    m_work->m_msg->printf(0x11, name);
    memcpy(text2, static_cast<u8*>(info) + 0x28, 0x28);
    text2[20] = 0;
    comment[0] = 0;
    Message::utf16to8(converted2, text2);
    strcat(comment, converted2);
    m_work->m_msg->printf(0x12, comment);
    sndBgmTitleData* bgm = lbl_805A01D8->getBgmTitleDataPlayId(*reinterpret_cast<u16*>(p + 0x20));
    m_work->m_msg->printIndex(0x13, bgm->m_msgIndex, getWork()->m_titleMsg.m_handle.getBuffer());
}

void muStageEditSelectTask::erasePreviewCore() {
    removeObjCore(m_work->m_objs[36]);
}

bool muStageEditSelectTask::preLoad() {
    return true;
}

void muStageEditSelectTask::controlNewDataChecking() { }

void muStageEditSelectTask::controlBrowsingLoading() { }

void muStageEditSelectTask::controlBrowsing() { }

int muStageEditSelectTask::dispThumbnail(MuObject* object, void* summary) {
    return 0;
}

int muStageEditSelectTask::getNumPanel(int media) const {
    Work* work = getWork();
    u8 extra = work->m_extraPanel;
    return extra + getNumPic(media);
}

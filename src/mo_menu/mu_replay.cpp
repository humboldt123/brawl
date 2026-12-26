#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <gf/gf_scene.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gm/gm_global.h>
#include <if/if_snap_save.h>
#include <ip/ip_switch.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

#include <mu/mu_replay.h>
#include <sc/sc_memory_change.h>

// main.dol functions with names that the shared headers do not declare.
// muCollection::isDropReady
extern "C" int fn_800C39D8(void* collection);
// the section of the save data that holds a replay: constructor, setSection(section), destructor
extern "C" void fn_80153488(nteSection* section);
extern "C" void fn_80153504(nteSection* section, void* data);
extern "C" void fn_80153498(nteSection* section, int flags);
// muMenu::exchange... functions (the arguments after the first one are not set by the caller)
extern "C" int exchangeSrStageKindToMuStageKind__6muMenuFiii(int stageKind);
extern "C" float getStageFrameNo__6muMenuFiii(int stageKind);
extern "C" int exchangeMuStageKindToMsgID__6muMenuFiii(int stageKind);
// gfSceneManager of the match: the character that is preloaded for a player, and if it is done
extern "C" int fn_1_385C(int player);
inline muRecorder::Data::~Data() { reset(0); }

// The text of a notice: the data and how much of it is used.
struct muReplayNotice {
    char m_data[0x200];
    int m_size;

    void append(const char* text, u32 size) {
        int used = m_size;
        memcpy(m_data + used, text, size);
        m_size = used + size;
    }
};

// A text of the message file: where it is and how long it is.
struct muReplayLabel {
    char* m_text;
    u32 m_size;
};

// A text that is put together from several lines of the message file.
struct muReplayBuf {
    char m_data[0x100];
    int m_size;

    void append(const muReplayLabel& label) {
        u32 size = label.m_size;
        int used = m_size;
        memcpy(m_data + used, label.m_text, size);
        m_size = used + size;
    }
};

// The record of the game that the replay starts: it is copied from the replay into the global data.
// MATCH-ONLY: the split into a header, a body and a tail follows from how the compiler copies the structure.
struct muReplayRecordBlock {
    u64 m_data[0x12];
};
struct muReplayRecordBody {
    u32 m_data[0xA1];
};
struct muReplayRecord {
    u8 m_a;
    u8 m_b;
    u8 m_c;
    muReplayRecordBlock m_block;
    muReplayRecordBody m_body;
};

static inline const char* getResMdlName(MuObject* object) {
    const u8* resData = *reinterpret_cast<u8* const*>(&object->m_resMdl);
    int nameOffset = *reinterpret_cast<const int*>(resData + 0x3C);
    return nameOffset != 0 ? reinterpret_cast<const char*>(resData + nameOffset) : NULL;
}

inline muReplayTask::Work::Work(const char* name) : muCollectionViewer::Work(0x1E, 5, name), m_scene(NULL), m_exitMode(-1), m_exitWait(-1) {
    m_unk1CF8 = 0x32;
}

muReplayTask* muReplayTask::create(scReplay* scene) {
    muReplayTask* task = new (Heaps::MenuInstance) muReplayTask("Replay");
    Work* work = new (Heaps::MenuInstance) Work("snap_PhotoMat");
    task->m_work = work;
    work->m_scene = scene;
    return task;
}

muReplayTask::~muReplayTask() { }

void muReplayTask::loadResource() {
    muCollectionViewer::loadResource();
    m_work->m_brres.request("/menu/collection/Replay.brres", Heaps::MenuResource, 0);
    m_work->m_waitRes.request("/menu/common/Wait.brres", Heaps::MenuResource, 0);
    getWork()->m_msgFile0.request("/menu/msg/replay.msbin", Heaps::MenuResource, 0);
    getWork()->m_msgFile1.request("/menu/msg/save_load.msbin", Heaps::MenuResource, 0);
    getWork()->m_stageNames.request("/menu/msg/stage_name.msbin", Heaps::MenuResource, 0);
}

void muReplayTask::createModel() {
    muCollectionViewer::createModelCore("Replay");
    static Unk1BCC sModels[3] = {
        {"MenReplayLoading_TopN", 0x18, 0x18, 0x19},
        {"MenReplayPreview1_TopN", 0x19, 0x19, 0x13},
        {"MenReplayPreview2_TopN", 0x1A, 0x1E, 0x13},
    };
    static const int sNumModels = 3;
    createObjResFile(sModels, sNumModels, &m_work->m_brres);
    static const u8 sPanelMotion[4] = {4, 0x19, 4, 0};
    static const int sNumPanelMotion = 1;
    createExpMdl(sPanelMotion, sNumPanelMotion);
    Work* work = getWork();
    work->m_scene->setMotionObj(&work->m_objs[0], 0x1E);
    initProc(2);
}

void muReplayTask::onPreCheckFinished() {
    // HYPOTHESIS: the name of the file follows the cursor (m_name), as in muCollection::FileKey.
    int count = getFileIndex((const muCollection::FileKey&)getWork()->m_scene->m_cursor);
    if (count >= 0) {
        Work* work = getWork();
        work->m_curMedia = work->m_scene->m_cursor;
        m_work->m_numFiles = m_work->m_extraPanel + count;
    }
    g_sndSystem->playBGM(0x270C, 0, true);
    lbl_805A01D8->m_category = 45;
}

void muReplayTask::initMsg(u32 num) {
    muCollectionViewer::initMsg(num);
    m_work->m_msg->attachScnMdlSimple(0x11, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[25]->m_sceneModel), 0, 0.0625f);
    m_work->m_msg->setFontColor(0x11, 0, 0, 0, 0xFF);
    for (int i = 0; i < 4; i++) {
        u32 msgIndex = i + 0x12;
        m_work->m_msg->attachScnMdlSimple(msgIndex, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_work->m_objs[i + 26]->m_sceneModel), 0, 0.0625f);
        m_work->m_msg->setFontColor(msgIndex, 0, 0, 0, 0xFF);
        m_work->m_msg->setAlignMode(msgIndex, MuMsg::Align_Center);
    }
}

void muReplayTask::getMineLabel(muCollectionMsgBuf* buf) {
    void* data = m_work->m_msgFile0.m_handle.getBuffer();
    muReplayLabel label;
    Message::getPrintIndexData(data, 0xB, &label.m_text, &label.m_size);
    buf->append(label.m_text, label.m_size);
}

void muReplayTask::addObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Insert(root->sceneItemsCount, static_cast<nw4r::g3d::ScnObj*>(obj));
}

void muReplayTask::removeObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Remove(static_cast<nw4r::g3d::ScnObj*>(obj));
}

void* muReplayTask::getScnRoot() const {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    if (menuRoot->m_isLoaded) {
        return menuRoot->scene;
    }
    return NULL;
}

void muReplayTask::setPanelStateCore(int state, int unk) {
    // HYPOTHESIS: the table takes the names of the two panels, 11 animations each, and tells for each state which one to play.
    static const char* sPanelName = "MenReplayPanel_TopN__0";
    static const char* sCursorName = "MenReplayCursor_TopN__0";
    static muCollectionViewer::PanelMotionTable sTable(sPanelName, sCursorName);
    m_work->m_objs[1]->setAnimName(&sTable.m_anim[0][sTable.m_index[state]], false);
    if (unk != 0) {
        m_work->m_objs[23]->setAnimName(&sTable.m_anim[1][sTable.m_index[state]], false);
    }
    m_work->m_panelState = state;
}

void muReplayTask::onDecided(int pad) {
    const muCollectionFileName& fileName = getFileHandle(getCurFileID());
    muReplayNotice notice;
    muReplayLabel label;
    Summary* summary = &m_work->m_summaries[fileName];
    if (!summary->m_isLoaded) {
        g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
    } else {
        if (summary->m_info.get() == NULL) {
            notice.m_size = 0;
            void* data = m_work->m_msgFile2.m_handle.getBuffer();
            Message::getPrintIndexData(data, 0x3A, &label.m_text, &label.m_size);
            notice.append(label.m_text, label.m_size);
            createNoticeWindow(notice.m_data, notice.m_size);
        } else {
            m_work->m_state = 4;
            MuObject* object = m_work->m_objs[24];
            addObjCore(object->m_sceneModel);
            muCollectionName nameA(getResMdlName(object));
            muCollectionName nameB = nameA;
            nameB.addSeparator();
            muCollectionName nameC = nameB;
            nameC.addNumber(0);
            muCollectionName nameD = nameC;
            object->changeNodeAnimNIf(nameD.m_str);
        }
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
    }
}

void muReplayTask::controlLoadStart() {
    muCollectionViewer::controlLoadStart();
}

void muReplayTask::controlLoading() {
    muCollectionViewer::controlLoading();
}

void muReplayTask::controlLoadFinish() {
    static const int sFadeFrame = 0x1E;
    m_work->m_exitRequest = 1;
    getWork()->m_exitWait = 0x20;
    g_sndSystem->stopBGM(sFadeFrame);
    g_sndSystem->resumeClear();
    g_sndSystem->playSE(static_cast<SndID>(0x16), -1, 0, 0, -1);
    getWork()->m_preloaded = false;
    setMelee();
}

void muReplayTask::onLoadFailed() {
    removeObjCore(m_work->m_objs[24]->m_sceneModel);
}

void muReplayTask::setMelee() {
    nteSection section;
    void* saved = m_work->m_unk1CF0.unk0;
    fn_80153488(&section);
    fn_80153504(&section, saved);
    muReplayData* data = static_cast<muReplayData*>(section.extractData(Heaps::MenuResource));
    if (data != NULL) {
        void* buffer = static_cast<u8*>(data->m_data) + 0x34;
        int size = data->m_size;
        ipSwitch* ipsw = ipSwitch::getInstance();
        ipKeyRecorder* recorder = ipsw->m_keyRecorder;
        recorder->setBufferData(buffer, size);
        muReplayRecord* dest = *reinterpret_cast<muReplayRecord**>(reinterpret_cast<u8*>(g_GameGlobal) + 8);
        muReplayRecord* src = reinterpret_cast<muReplayRecord*>(recorder->getBaseInfo());
        dest->m_a = src->m_a;
        dest->m_b = src->m_b;
        dest->m_c = src->m_c;
        dest->m_block = src->m_block;
        dest->m_body = src->m_body;
        if (recorder->getStageData() != NULL) {
            void* stageDest = *reinterpret_cast<void**>(reinterpret_cast<u8*>(g_GameGlobal) + 0x40);
            memcpy(stageDest, recorder->getStageData(), 0x470);
        }
        *(reinterpret_cast<u8*>(ipsw) + 0x24) |= 0x80;
        getWork()->m_exitMode = 0;
    } else {
        getWork()->m_exitMode = 1;
    }
    delete data;
    fn_80153498(&section, -1);
}

void muReplayTask::controlExit() {
    Work* work = getWork();
    if (work->m_exitMode == 0 && !work->m_preloaded) {
        work->m_preloaded = true;
        u8* player = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(g_GameGlobal) + 8);
        for (int i = 0; i < 4; i++) {
            int slot = player[0x99];
            if (!slot || slot == 1) {
                int kind = player[0x98];
                if (kind >= 0 || kind < 0x3E) {
                    scMemoryChange::requestPreloadCharacter(i, kind, player[0x9D]);
                }
            }
            player += 0x5C;
        }
    }
    if (getWork()->m_exitWait > 0) {
        getWork()->m_exitWait--;
    } else if (fn_1_385C(0) && fn_800C39D8(m_work->m_collection)) {
        // MATCH-ONLY: a zero accumulator keeps the exit mode in the original saved register.
        int mode = 0;
        mode = mode + getWork()->m_exitMode;
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = mode;
        manager->processStep = 2;
    }
}

void muReplayTask::cancelAndExit() {
    getWork()->m_exitMode = 1;
    m_work->m_exitRequest = 1;
}

int muReplayTask::dispThumbnail(MuObject* object, void* summary) {
    const muReplayInfo* info = static_cast<const muReplayInfo*>(static_cast<Summary*>(summary)->m_info.get());
    float frame = 0.0f;
    int mode = getGameMode(info);
    switch (mode) {
    case 0: {
        int stage = exchangeSrStageKindToMuStageKind__6muMenuFiii(info->m_stageKind);
        if (stage < 0x29) {
            frame = getStageFrameNo__6muMenuFiii(stage);
        }
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        frame = mode + 0x3B;
        break;
    case 1:
        frame = 60.0f;
        break;
    case 7:
        frame = 67.0f;
        break;
    case 8:
        frame = 66.0f;
        break;
    }
    object->setFrameVisible(1.0f);
    muCollectionName name0(getResMdlName(object));
    muCollectionName name1 = name0;
    name1.addSeparator();
    muCollectionName name2 = name1;
    name2.addNumber(0);
    muCollectionName name3 = name2;
    object->changeTexPatAnimNIf(name3.m_str);
    object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    object->setFrameTex(frame);
    return 1;
}

void muReplayTask::dispPreviewCore(void* infoPtr) {
    const muReplayInfo* info = static_cast<muReplayInfo*>(infoPtr);
    dispPreviewStage(static_cast<muReplayInfo*>(infoPtr));
    int count = 0;
    int offset = 0;
    for (u32 i = 0; i < 4; i++) {
        int slot = info->m_slotKind[i];
        if (!slot || slot == 1) {
            int kind = info->m_charKind[i];
            if (kind >= 0 || kind < 0x3E) {
                nw4r::g3d::ScnMdlExpand* expand = m_work->m_unk184[4];
                MuObject* object = m_work->m_objs[26 + offset / 4];
                int index = count;
                count++;
                offset += 4;
                expand->Remove(object->m_sceneModel);
                char name[8];
                sprintf(name, "pos%02d", index);
                m_work->m_unk184[4]->PushBack(object->m_sceneModel, name);
                if (kind >= 0 && kind < 0x3E) {
                    int stock = muMenu::exchangeGmCharacterKind2MuStockchkind(kind);
                    int something = muMenu::exchangeGmCharacterKind2Something(stock);
                    object->setFrameTex(something * 10 + 1);
                    m_work->m_msg->printf(index + 0x12, muMenu::exchangeMuStockchkind2MuCharName(stock));
                }
            }
        }
    }
}

void muReplayTask::erasePreviewCore() {
    removeObjCore(m_work->m_unk184[4]);
    for (int i = 0; i < 4; i++) {
        m_work->m_unk184[4]->Remove(m_work->m_objs[26 + i]->m_sceneModel);
    }
}

void muReplayTask::dispPreviewStage(muReplayInfo* info) {
    removeObjCore(m_work->m_unk184[4]);
    addObjCore(m_work->m_unk184[4]);
    int mode = getGameMode(info);
    switch (mode) {
    case 0: {
        int stage = exchangeSrStageKindToMuStageKind__6muMenuFiii(info->m_stageKind);
        if (stage < 0x29) {
            int msgId = exchangeMuStageKindToMsgID__6muMenuFiii(stage);
            m_work->m_msg->printIndex(0x11, msgId, getWork()->m_stageNames.m_handle.getBuffer());
        }
        break;
    }
    case 1: {
        char text[0x44];
        char name8[0x44];
        u16 name16[17];
        memcpy(name16, info->m_name, 0x20);
        name16[16] = 0;
        text[0] = 0;
        Message::utf16to8(name8, reinterpret_cast<const wchar_t*>(name16));
        strcat(text, name8);
        m_work->m_msg->printf(0x11, text);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6: {
        muReplayBuf buf;
        muReplayLabel label2;
        muReplayLabel label1;
        void* data = m_work->m_msgFile0.m_handle.getBuffer();
        buf.m_size = 0;
        Message::getPrintIndexData(data, mode + 4, &label1.m_text, &label1.m_size);
        Message::getPrintIndexData(data, 5, &label2.m_text, &label2.m_size);
        buf.append(label2);
        buf.append(label1);
        m_work->m_msg->printData(0x11, buf.m_data, buf.m_size);
        break;
    }
    case 7:
        m_work->m_msg->printIndex(0x11, 3, m_work->m_msgFile0.m_handle.getBuffer());
        break;
    case 8:
        m_work->m_msg->printIndex(0x11, 4, m_work->m_msgFile0.m_handle.getBuffer());
        break;
    }
}

int muReplayTask::getGameMode(const muReplayInfo* info) {
    int mode = 0;
    switch (info->m_gameMode) {
    case 8:
        mode = info->m_ruleKind + 2;
        break;
    case 9:
    case 0x12:
        mode = 7;
        break;
    case 10:
    case 0x10:
        mode = 8;
        break;
    default:
        if (info->m_stageKind == 0x35) {
            mode = 1;
        }
    }
    return mode;
}


muReplayTask::Work::~Work() { }

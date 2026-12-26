#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <gf/gf_scene.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

#include <mu/mu_snap_shot.h>

// main.dol functions with names that the shared headers do not declare.
// the pictures of the collection: the name of the file, the decoded picture and the check that the collection is ready
extern "C" muCollection::Summary::Decoded fn_800C7324(muCollectionViewer::Summary* summary, Heaps::HeapType heap, int unk);
extern "C" int fn_800C39D8(void* collection);

inline muRecorder::Data::~Data() { reset(0); }

// The text of a notice: the data and how much of it is used.
struct muSnapShotNotice {
    char m_data[0x200];
    int m_size;

    void append(const char* text, u32 size) {
        int used = m_size;
        memcpy(m_data + used, text, size);
        m_size = used + size;
    }
};

// A text of the message file: where it is and how long it is.
// MATCH-ONLY: the two words are one structure so that the stack layout of the function that uses it is the same.
struct muSnapShotLabel {
    char* m_text;
    u32 m_size;
};

// The byte of the menu data that holds the flags of the screen. HYPOTHESIS: the high bit says that the screen is wide.
struct muSnapShotMenuBits {
    u8 m_unk00[0x28];
    u8 m_flags;
};

inline muSnapShotTask::Work::Work(const char* name) : muCollectionViewer::Work(0x19, 4, name), m_scene(NULL), m_slideResult(0) {
    m_unk1CF8 = 0xF;
}

muSnapShotTask* muSnapShotTask::create(scSnapShot* scene) {
    muSnapShotTask* task = new (Heaps::MenuInstance) muSnapShotTask("SnapShot");
    Work* work = new (Heaps::MenuInstance) Work("PhotoMat");
    task->m_work = work;
    work->m_scene = scene;
    return task;
}

muSnapShotTask::~muSnapShotTask() { }

void muSnapShotTask::loadResource() {
    muCollectionViewer::loadResource();
    m_work->m_brres.request("/menu/collection/Snap.brres", Heaps::MenuResource, 0);
    m_work->m_waitRes.request("/menu/common/Wait.brres", Heaps::MenuResource, 0);
    getWork()->m_msgFile0.request("/menu/msg/snap_shot.msbin", Heaps::MenuResource, 0);
    getWork()->m_msgFile1.request("/menu/msg/save_load.msbin", Heaps::MenuResource, 0);
}

void muSnapShotTask::createModel() {
    muCollectionViewer::createModelCore("Snap");
    static Unk1BCC sModel = {"MenSnapPhoto2_TopN", 0x18, 0x18, 0x16};
    createObjResFile(&sModel, 1, &m_work->m_brres);
    Work* work = getWork();
    work->m_scene->setMotionObj(&work->m_objs[0], 0x19);
    MuObject* object = m_work->m_objs[24];
    const u8* resData = *reinterpret_cast<u8* const*>(&object->m_resMdl);
    int nameOffset = *reinterpret_cast<const int*>(resData + 0x3C);
    const char* resName = nameOffset != 0 ? reinterpret_cast<const char*>(resData + nameOffset) : NULL;
    muCollectionName name0(resName);
    muCollectionName name1 = name0;
    name1.addSeparator();
    muCollectionName name2 = name1;
    name2.addNumber(0);
    muCollectionName name3 = name2;
    object->changeVisAnimNIf(name3.m_str);
    object->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    initProc(1);
}

void muSnapShotTask::onPreCheckFinished() { }

void muSnapShotTask::getMineLabel(muCollectionMsgBuf* buf) {
    void* data = m_work->m_msgFile0.m_handle.getBuffer();
    muSnapShotLabel label;
    Message::getPrintIndexData(data, 3, &label.m_text, &label.m_size);
    buf->append(label.m_text, label.m_size);
}

void muSnapShotTask::addObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Insert(root->sceneItemsCount, static_cast<nw4r::g3d::ScnObj*>(obj));
}

void muSnapShotTask::removeObjCore(void* obj) {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    nw4r::g3d::ScnGroup* root = menuRoot->m_isLoaded ? menuRoot->scene : NULL;
    root->Remove(static_cast<nw4r::g3d::ScnObj*>(obj));
}

void* muSnapShotTask::getScnRoot() const {
    MenuRoot* menuRoot = getWork()->m_scene->m_work->m_root;
    if (menuRoot->m_isLoaded) {
        return menuRoot->scene;
    }
    return NULL;
}

void muSnapShotTask::setPanelStateCore(int state, int unk) {
    // HYPOTHESIS: the table takes the names of the two panels, 11 animations each, and tells for each state which one to play.
    static const char* sPanelNameA = "MenSnap_TopN__0";
    static const char* sPanelNameB = "MenSnap_TopN__0";
    static muCollectionViewer::PanelMotionTable sTable(sPanelNameA, sPanelNameB);
    m_work->m_objs[1]->setAnimName(&sTable.m_anim[0][sTable.m_index[state]], false);
    if (unk != 0) {
        m_work->m_objs[23]->setAnimName(&sTable.m_anim[1][sTable.m_index[state]], false);
    }
    m_work->m_panelState = state;
}

void muSnapShotTask::onDecided(int pad) {
    getWork()->m_slideResult = 0;
    m_work->m_state = 0x16;
    g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
}

void muSnapShotTask::controlBrowsing() {
    if (m_work->m_drives[getWork()->m_curMedia].m_numPic == 0 || (m_input & 6) != 0) {
        removeObjCore(m_work->m_objs[24]->m_sceneModel);
        m_work->m_state = 0;
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
    } else {
        int result = slidePic(1, 1);
        getWork()->m_slideResult = result;
        if (result != 0) {
            m_work->m_state = 0x16;
        }
    }
}

void muSnapShotTask::controlBrowsingLoading() {
    muSnapShotLabel label;
    Summary* summary[2];      // MATCH-ONLY: the second word is not used, it gives the frame the same size as the original
    if (!getCurSummary(summary)) {
        removeObjCore(m_work->m_objs[24]->m_sceneModel);
        m_work->m_state = 0;
    } else if (summary[0] != NULL) {
        if (summary[0]->m_info.get() != NULL && summary[0]->m_jpegInfo != NULL) {
            MuObject* object = m_work->m_objs[24];
            float frames[4] = {0.0f, 1.0f, 0.0f, 2.0f};
            u8 bits = reinterpret_cast<muSnapShotMenuBits*>(g_GameGlobal->getGlobalRecordMenuDatap())->m_flags;
            object->setFrameVisible(reinterpret_cast<float*>(reinterpret_cast<u8*>(frames) + ((bits >> 4) & 8))[*static_cast<const u8*>(summary[0]->m_jpegInfo)]);
            muCollection::Summary::Decoded* jpeg = &getWork()->m_jpeg;
            jpeg->m_pixels.reset(NULL);
            *jpeg = fn_800C7324(summary[0], Heaps::MenuResource, 1);
            object->changeMaterialTex("photoMat", jpeg->m_pixels.unk0, jpeg->m_width, jpeg->m_height);
            removeObjCore(object->m_sceneModel);
            addObjCore(object->m_sceneModel);
            m_work->m_state = 0x15;
        } else if (getWork()->m_slideResult == 0) {
            removeObjCore(m_work->m_objs[24]->m_sceneModel);
            muSnapShotNotice notice;
            notice.m_size = 0;
            void* data = m_work->m_msgFile2.m_handle.getBuffer();
            Message::getPrintIndexData(data, 0x3A, &label.m_text, &label.m_size);
            notice.append(label.m_text, label.m_size);
            createNoticeWindow(notice.m_data, notice.m_size);
        } else {
            slidePicCore(1, getWork()->m_slideResult);
        }
    }
}

void muSnapShotTask::cancelAndExit() {
    m_work->m_exitRequest = 1;
}

void muSnapShotTask::controlExit() {
    if (fn_800C39D8(m_work->m_collection)) {
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 0;
        manager->processStep = 2;
    }
}

void muSnapShotTask::controlLoadFinish() { }

muSnapShotTask::Work::~Work() { }


#include <cm/cm_camera_controller.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mv/mv_movie_player.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <revolution/MTX/mtx.h>
#include <string.h>
#include <types.h>
#include <ut/ut_relocate.h>

#include <mu/mu_adv_staffroll.h>

// main.dol functions with names that the shared headers do not declare.
// nw4r::g3d::ScnMdl: set the matrix of a node, and the matrix of a node of a ScnObj
extern "C" void ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(void* scnMdl, u32 node, const Mtx mtx);
extern "C" void GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(void* scnObj, int type, Mtx mtx);
// the channel of a material of a model, and its color
extern "C" u32 GetResMatChanEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(nw4r::g3d::ScnMdl::CopiedMatAccess* access);
struct muAdvStaffColor {
    u8 m_r;
    u8 m_g;
    u8 m_b;
    u8 m_a;
};
extern "C" nw4r::g3d::ResMat GetResMat__Q34nw4r3g3d6ResMdlCFi(const nw4r::g3d::ResMdl* mdl, int index);
extern "C" void GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(u32* chan, int id, muAdvStaffColor* color);
extern "C" void GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(u32* chan, int id, muAdvStaffColor color);


muAdvStaffrollTask* muAdvStaffrollTask::create() {
    muAdvStaffrollTask* task = new (Heaps::MenuInstance) muAdvStaffrollTask();
    return task;
}

muAdvStaffrollTask::muAdvStaffrollTask() : gfTask("AdvStaffroll", Category_Menu, 0xF, 8, true) {
    m_objectRoot = NULL;
    m_movieRoot = NULL;
    m_textRoot = NULL;
    m_movie = NULL;
    memset(m_logos, 0, sizeof(m_logos));
    m_allRights = NULL;
    m_theEnd = NULL;
    m_texts = NULL;
    m_msg = NULL;
    m_player = NULL;
    m_init = NULL;
    m_end = NULL;
    m_rootVisible = NULL;
    m_rootMove = NULL;
    m_modelParam = NULL;
    m_scaleParam = NULL;
    m_colorParam = NULL;
    m_textParam = NULL;
    m_textY = NULL;
    m_state = 0;
    m_stateFrame = 0;
}

muAdvStaffrollTask::~muAdvStaffrollTask() { }

// Sets the alpha of the color of every material of the model.
static void setModelAlpha(MuObject* object, float fade) {
    nw4r::g3d::ResMdl& mdl = object->m_resMdl;
    u32 count = mdl.GetResMatNumEntries();
    for (u32 i = 0; i < count; i++) {
        nw4r::g3d::ScnMdl* scnMdl = (0, object->m_scnMdl); // MATCH-ONLY: the comma decides the register.
        nw4r::g3d::ResMat mat = GetResMat__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, mat.ptr()->m_id);
        u32 chan = GetResMatChanEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
        muAdvStaffColor color;
        GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(&chan, 2, &color);
        color.m_a = static_cast<u8>(fade * 255.0f);
        GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(&chan, 2, color);
    }
}

// HYPOTHESIS: initCamera and updateCamera are functions of their own in the original (its constants stand in their
// order); every call is inlined and the linker dropped them.
void initCamera(muAdvStaffCamera* camera) {
    camera->m_cur = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    camera->m_active = false;
    camera->m_from = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    camera->m_to = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    camera->m_total = 0;
    camera->m_count = 0;
}

// Moves the camera one frame along its path.
void updateCamera(muAdvStaffCamera* camera) {
    if (camera->m_active) {
        int count = ++camera->m_count;
        float t = static_cast<float>(count) / static_cast<float>(camera->m_total);
        nw4r::math::VEC3 delta = camera->m_to - camera->m_from;
        camera->m_cur = camera->m_from + delta * t;
        if (camera->m_total <= count) {
            camera->m_active = false;
        }
    }
}

void muAdvStaffrollTask::processDefault() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    switch (m_state) {
    case 1:
        m_movieDraw = true;
        m_state = 2;
        break;
    case 3: {
        CameraController::getInstance()->changeInput(CameraController::MenuPad);
        m_frame = 0;
        m_state = 4;
        break;
    }
    case 4: {
        muAdvStaffCamera* camera0 = &m_cameras[0];
        muAdvStaffCamera* camera1 = &m_cameras[1];
        muAdvStaffCamera* cameras[2] = {camera0, camera1};
        // MATCH-ONLY: the loop with one pass makes the compiler load all constants of this state at its start. The one-element
        // arrays below give the counters their registers before the offsets that belong to them.
        for (int pass = 0; pass < 1; pass++) {
            if (m_init->m_length <= m_scrollY) {
                m_state = 5;
            }
            float y = m_scrollY + m_scrollSpeed;
            m_frame++;
            m_scrollY = y;
            if (1550.0f <= y) {
                m_scrollSpeed = m_init->m_length / static_cast<float>(m_init->m_frameNum);
                m_scrollSpeed *= 1.14f;
            }
            updateCamera(camera0);
            updateCamera(camera1);
            {
                int i[1];
                for (i[0] = 0; i[0] < m_rootVisibleNum; i[0]++) {
                    muAdvStaffRootVisible* entry = &m_rootVisible[i[0]];
                    if (entry->m_frame <= static_cast<float>(m_frame) && entry->m_pending == 1) {
                        entry->m_pending = 0;
                        if (m_rootVisible[i[0]].m_show == 1) {
                            m_movieRoot->scene->Insert(m_movieRoot->scene->Size(), m_movie->m_sceneModel);
                            m_movieShown = true;
                        } else {
                            m_movieRoot->scene->Remove(m_movie->m_sceneModel);
                            m_movieShown = false;
                        }
                    }
                }
            }
            {
                int i[1];
                for (i[0] = 0; i[0] < m_rootMoveNum; i[0]++) {
                    muAdvStaffRootMove* entry = &m_rootMove[i[0]];
                    if (entry->m_frame <= static_cast<float>(m_frame) && entry->m_pending == 1) {
                        entry->m_pending = 0;
                        float toY[1]; // MATCH-ONLY: like the counters above.
                        float toX = m_rootMove[i[0]].m_toX;
                        toY[0] = m_rootMove[i[0]].m_toY;
                        muAdvStaffCamera* camera = (0, cameras[m_rootMove[i[0]].m_target]);
                        int frames = m_rootMove[i[0]].m_frameNum;
                        camera->m_active = true;
                        camera->m_from = camera->m_cur;
                        camera->m_to = nw4r::math::VEC3(toX, toY[0], 0.0f);
                        camera->m_total = frames;
                        camera->m_count = 0;
                    }
                }
            }
            {
                int i[1];
                for (i[0] = 0; i[0] < m_textNum; i[0]++) {
                    float y0 = m_textY[i[0]];
                    float from = y0 - 30.0f;
                    float to = 30.0f + y0;
                    if (from <= m_scrollY && m_scrollY <= to) {
                        m_textRoot->scene->Insert(m_textRoot->scene->Size(), m_texts[i[0]]->m_sceneModel);
                    } else {
                        m_textRoot->scene->Remove(m_texts[i[0]]->m_sceneModel);
                    }
                }
            }
            {
                int i[1];
                for (i[0] = 0; i[0] < 2; i[0]++) {
                    float y0 = m_modelParam[i[0]];
                    float from = y0 - 30.0f;
                    float to = 30.0f + y0;
                    if (from <= m_scrollY && m_scrollY <= to) {
                        m_textRoot->scene->Insert(m_textRoot->scene->Size(), m_logos[i[0]]->m_sceneModel);
                    } else {
                        m_textRoot->scene->Remove(m_logos[i[0]]->m_sceneModel);
                    }
                }
            }
            MenuRoot* root0 = m_textRoot;
            Vec3f tmp0(0.0f, 0.0f, 0.0f);
            Vec3f pos0 = tmp0;
            Mtx mtx0;
            PSMTXIdentity(mtx0);
            PSMTXTransApply(mtx0, mtx0, pos0.m_x, pos0.m_y, pos0.m_z);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(root0->scene, 0, mtx0);
            MenuRoot* root1 = m_textRoot;
            Vec3f tmp1(0.0f, m_scrollY, 0.0f);
            Vec3f pos1 = tmp1;
            Mtx mtx1;
            GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(root1->scene, 0, mtx1);
            PSMTXTransApply(mtx1, mtx1, pos1.m_x, pos1.m_y, pos1.m_z);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(root1->scene, 0, mtx1);
            MenuRoot* root2 = m_textRoot;
            nw4r::math::VEC3 pos2 = m_cameras[0].m_cur;
            Mtx mtx2;
            GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(root2->scene, 0, mtx2);
            PSMTXTransApply(mtx2, mtx2, pos2.x, pos2.y, pos2.z);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(root2->scene, 0, mtx2);
            MenuRoot* root3 = m_movieRoot;
            nw4r::math::VEC3 pos3 = m_cameras[1].m_cur;
            Mtx mtx3;
            PSMTXIdentity(mtx3);
            PSMTXTransApply(mtx3, mtx3, pos3.x, pos3.y, pos3.z);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(root3->scene, 0, mtx3);
        }
        break;
    }
    case 5:
        CameraController::getInstance()->changeInput(CameraController::MenuFixed);
        m_scrollSpeed = 0.0f;
        if (m_done == true) {
            m_state = 0xF;
        } else {
            m_state = 6;
        }
        break;
    case 6:
        m_objectRoot->scene->Insert(m_objectRoot->scene->Size(), m_allRights->m_sceneModel);
        m_state = 7;
        m_fade = 0.0f;
        m_stateFrame = 0;
        break;
    case 7:
        m_fade += 0.033333335f;
        if (m_stateFrame >= 0x1E) {
            m_state = 8;
        }
        break;
    case 8:
        m_state = 9;
        break;
    case 9:
        m_state = 10;
        m_fade = 1.0f;
        m_stateFrame = 0;
        break;
    case 10:
        if (m_stateFrame >= 300) {
            m_state = 0xB;
        }
        break;
    case 0xB:
        m_state = 0xC;
        break;
    case 0xC:
        m_state = 0xD;
        m_fade = 1.0f;
        m_stateFrame = 0;
        break;
    case 0xD:
        m_fade -= 0.033333335f;
        if (m_stateFrame >= 0x1E) {
            m_state = 0xE;
        }
        break;
    case 0xE:
        m_objectRoot->scene->Remove(m_allRights->m_sceneModel);
        m_state = 0xF;
        break;
    case 0xF:
        m_objectRoot->scene->Insert(m_objectRoot->scene->Size(), m_theEnd->m_sceneModel);
        m_state = 0x10;
        m_fade = 0.0f;
        m_stateFrame = 0;
        break;
    case 0x10:
        m_fade += 0.008333334f;
        if (m_stateFrame >= 0x78) {
            m_state = 0x11;
        }
        break;
    case 0x11:
        m_state = 0x12;
        break;
    case 0x12:
        m_state = 0x13;
        m_fade = 1.0f;
        break;
    case 0x13: {
        u32 bits = pad.m_buttonsPressedThisFrame.bits;
        bool pressed;
        if ((bits & 0x100) != 0) {
            pressed = true;
        } else {
            pressed = (bits >> 12) & 1;
        }
        if (pressed == true) {
            m_state = 0x14;
        }
        break;
    }
    case 0x14:
        m_state = 0x15;
        break;
    case 0x15:
        m_state = 0x16;
        m_fade = 1.0f;
        m_stateFrame = 0;
        break;
    case 0x16:
        m_fade -= 0.008333334f;
        if (m_stateFrame >= 0x78) {
            m_state = 0x17;
        }
        break;
    case 0x17:
        m_movieDraw = false;
        m_objectRoot->scene->Remove(m_theEnd->m_sceneModel);
        m_state = 0x18;
        break;
    case 0x18:
    case 0x19:
        break;
    }
    switch (m_state) {
    case 7:
    case 10:
    case 0xD:
        setModelAlpha(m_allRights, m_fade);
        break;
    }
    switch (m_state) {
    case 0x10:
    case 0x13:
    case 0x16:
        setModelAlpha(m_theEnd, m_fade);
        break;
    }
    m_stateFrame++;
}

void muAdvStaffrollTask::renderOpa() {
    if (m_movieDraw == true) {
        m_unk84 = m_player->drawFrame(0, 0, -1, -1);
    }
}

void muAdvStaffrollTask::initialize() {
    unk2C_b1 = false;
    m_player = new (Heaps::MenuInstance) mvMoviePlayer;
    m_movieShown = false;
    m_movieDraw = false;
    m_movieFrames = 0;
    m_unk84 = 0;
    m_textNum = 0;
    m_rootVisibleNum = 0;
    m_rootMoveNum = 0;
    m_scrollY = 0.0f;
    m_scrollSpeed = 1.0f;
    m_frame = 0;
    m_fade = 0.0f;
    m_done = false;
    initCamera(&m_cameras[0]);
    initCamera(&m_cameras[1]);
}

void muAdvStaffrollTask::release() {
    m_objectRoot->exit();
    m_objectRoot = NULL;
    m_movieRoot->exit();
    m_movieRoot = NULL;
    m_textRoot->exit();
    m_textRoot = NULL;
    delete m_movie;
    m_movie = NULL;
    for (int i = 0; i < 2; i++) {
        delete m_logos[i];
        m_logos[i] = NULL;
    }
    delete m_allRights;
    m_allRights = NULL;
    delete m_theEnd;
    m_theEnd = NULL;
    for (int i = 0; i < m_textNum; i++) {
        m_msg->detachMuObject(m_texts[i]);
        delete m_texts[i];
        m_texts[i] = NULL;
    }
    delete[] m_texts;
    delete m_msg;
    m_msg = NULL;
    delete m_player;
    m_player = NULL;
    delete[] m_textY;
    m_textY = NULL;
    gfHeapManager::free(m_handleModels.getBuffer());
    m_handleModels.release();
    gfHeapManager::free(m_handleTexts.getBuffer());
    m_handleTexts.release();
    gfHeapManager::free(m_handleExcel.getBuffer());
    m_handleExcel.release();
    m_resFile.Release();
}

void muAdvStaffrollTask::requestFiles() {
    m_handleModels.readRequest("/menu/adventure/staffroll.brres", Heaps::MenuResource, 0, 0);
    m_handleTexts.readRequest("/menu/msg/adv_staffroll.msbin", Heaps::MenuResource, 0, 0);
    m_handleExcel.readRequest("/menu/adventure/mu_staffroll.dat", Heaps::MenuResource, 0, 0);
}

void muAdvStaffrollTask::openMovie() {
    m_player->openMovie("/movie/ADV_ending.thp", 0, 0, 0);
}

int muAdvStaffrollTask::isLoadingFiles() {
    int loading;
    if (!m_handleModels.isReady()) {
        loading = true;
    } else if (!m_handleTexts.isReady()) {
        loading = true;
    } else if (!m_handleExcel.isReady()) {
        loading = true;
    } else {
        loading = false;
    }
    return loading;
}

bool muAdvStaffrollTask::isLoadingMovie() {
    if (m_player->getVideoState() != 1) {
        return true;
    }
    m_movieFrames = m_player->getTotalFrame();
    return false;
}

void muAdvStaffrollTask::createData() {
    createExcelData();
    m_texts = new (Heaps::MenuInstance) MuObject*[m_textNum];
    m_textY = new (Heaps::MenuInstance) float[m_textNum];
    m_resFile = nw4r::g3d::ResFile(m_handleModels.getBuffer());
    nw4r::g3d::ResFile::Init(&m_resFile);
    m_objectRoot = MenuRoot::create("ObjectRoot", 5, NULL);
    m_movieRoot = MenuRoot::create("MovieRoot", 1, NULL);
    m_textRoot = MenuRoot::create("TextRoot", 0x100, "/menu/defaultcamera/CharacterSelect.brres");
    m_movie = MuObject::create(&m_resFile, "MovieTopN", 1, NULL, Heaps::MenuInstance);
    m_logos[0] = MuObject::create(&m_resFile, "Logo_sora", 1, NULL, Heaps::MenuInstance);
    Vec3f rot0(10.0f, 10.0f, 1.0f);
    m_logos[0]->setRotate(&rot0);
    m_logos[1] = MuObject::create(&m_resFile, "Logo_havok", 1, NULL, Heaps::MenuInstance);
    Vec3f rot1(10.0f, 10.0f, 1.0f);
    m_logos[1]->setRotate(&rot1);
    m_allRights = MuObject::create(&m_resFile, "All_rights", 1, NULL, Heaps::MenuInstance);
    m_theEnd = MuObject::create(&m_resFile, "the_end", 1, NULL, Heaps::MenuInstance);
    for (int i = 0; i < m_textNum; i++) {
        m_texts[i] = MuObject::create(&m_resFile, "TextTopN", 1, NULL, Heaps::MenuInstance);
    }
    m_msg = MuMsg::create(1, Heaps::MenuInstance, 0x2B);
    m_msg->allocMsgBuf(0x400, m_textNum);
    m_msg->setMsgData(m_handleTexts.getBuffer());
    // MATCH-ONLY: the one-element array gives the counter its register before the offsets.
    u32 i[1];
    for (i[0] = 0; static_cast<int>(i[0]) < m_textNum; i[0]++) {
        m_msg->attachScnMdlSimple(i[0], reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_texts[i[0]]->m_sceneModel), 0, 0.0625f);
        m_msg->setFontWidthModeProportional(i[0]);
    }
    m_player->setScnMdl(m_movie->m_sceneModel, 0);
    m_player->play();
    m_player->drawFrame(0, 0, -1, -1);
    setupExcelParam();
}

bool muAdvStaffrollTask::isEnableSkip() {
    u32 flags = *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(reinterpret_cast<u8*>(g_GameGlobal) + 0x24) + 0x804);
    if ((flags >> 31) == 0) {
        return false;
    }
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 4:
        return true;
    }
    return false;
}

void muAdvStaffrollTask::skip() {
    CameraController::getInstance()->changeInput(CameraController::MenuFixed);
    m_scrollY = m_init->m_length;
    m_frame = m_init->m_frameNum;
    m_scrollSpeed = 0.0f;
    m_movieDraw = false;
    m_done = true;
}

void muAdvStaffrollTask::createExcelData() {
    u8* buffer = static_cast<u8*>(m_handleExcel.getBuffer());
    u32 size = m_handleExcel.getSize();
    utRelocate relocate(buffer, size);
    m_init = static_cast<muAdvStaffInit*>(relocate.getPublicAddress("muAdvStaffInit"));
    m_end = static_cast<muAdvStaffInit*>(relocate.getPublicAddress("muAdvStaffEnd"));
    m_rootVisible = static_cast<muAdvStaffRootVisible*>(relocate.getPublicAddress("muAdvStaffRootVisible"));
    m_rootMove = static_cast<muAdvStaffRootMove*>(relocate.getPublicAddress("muAdvStaffRootMove"));
    m_modelParam = static_cast<float*>(relocate.getPublicAddress("muAdvStaffModelParam"));
    m_scaleParam = static_cast<float*>(relocate.getPublicAddress("muAdvStaffScaleParam"));
    m_colorParam = static_cast<u8*>(relocate.getPublicAddress("muAdvStaffColorParam"));
    m_textParam = static_cast<muAdvStaffText*>(relocate.getPublicAddress("muAdvStaffTextParam"));
    m_textNum = m_init->m_textNum;
    m_rootVisibleNum = m_init->m_rootVisibleNum;
    m_rootMoveNum = m_init->m_rootMoveNum;
}

void muAdvStaffrollTask::setupExcelParam() {
    m_scrollSpeed = m_init->m_length / static_cast<float>(m_init->m_frameNum);
    int lineY = 0;
    for (int i = 0; i < m_textNum; i++) {
        lineY += m_textParam[i].m_lineAdd;
        float x = m_textParam[i].m_x;
        float y = m_textParam[i].m_y - lineY;
        Vec3f pos(x, y, 0.0f);
        m_texts[i]->setTrans(&pos);
        m_textY[i] = -1.0f * y;
        float* scale = &m_scaleParam[m_textParam[i].m_scaleIndex * 2];
        float scaleY = scale[1];
        m_msg->setHScale(i, scale[0]);
        m_msg->getHScale(i, scaleY);
        u8* color = &m_colorParam[m_textParam[i].m_colorIndex * 4];
        m_msg->setFontColor(i, color[0], color[1], color[2], color[3]);
        switch (m_textParam[i].m_align) {
        case 0:
            m_msg->setAlignMode(i, MuMsg::Align_Center);
            break;
        case 1:
            m_msg->setAlignMode(i, MuMsg::Align_Left);
            break;
        case 2:
            m_msg->setAlignMode(i, MuMsg::Align_Right);
            break;
        }
        u32 msgIndex = m_textParam[i].m_msgIndex;
        char buffer[0x100];
        memset(buffer, 0, 0x100);
        int length;
        const char* data = m_msg->getMsgData(msgIndex, &length);
        memcpy(buffer, data, length);
        m_msg->printData(i, buffer, strlen(buffer));
    }
    for (int i = 0; i < 2; i++) {
        Vec3f pos(0.0f, -1.0f * m_modelParam[i], 0.0f);
        m_logos[i]->setTrans(&pos);
    }
}

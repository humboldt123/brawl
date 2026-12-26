// MATCH-ONLY: the register order of Vec3fSub and Vec3fAdd that this unit has.
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST

#include <types.h>

// HYPOTHESIS: a pair that the figure menus keep two of in every unit (an id that is 0xFF while it is not used, and a
// state); the pairs are made when the unit starts.
struct muFigPair {
    int m_id;
    int m_state;

    muFigPair(int id, int state) : m_id(id), m_state(state) { }
};

static muFigPair s_pair0(0xFF, 0);
static muFigPair s_pair1(0xFF, 1);

#include <cm/cm_camera_controller.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_camera.h>
#include <gf/gf_camera_controller.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector.h>
#include <mu/menu.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_anmchr.h>
#include <nw4r/g3d/g3d_calcworld.h>
#include <nw4r/g3d/g3d_camera.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <ty/ty_fig_listmng.h>
#include <ty/ty_fig_table.h>

// MATCH-ONLY: the product of two vectors component by component, as in it_kinetic_energy.cpp and so_kinetic_energy_3f.cpp, with
// the register order of MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST.
static inline void Vec3fMul(register Vec3f* pOut, register const Vec3f* lhs, register const Vec3f* rhs) {
    register f32 frZ, frXY, frRhsZ, frLhsZ, frRhsXY, frLhsXY;

    // clang-format off
    asm {
        psq_l  frLhsXY, Vec3f.m_x(lhs), 0, 0
        psq_l  frRhsXY, Vec3f.m_x(rhs), 0, 0
        psq_l  frLhsZ, Vec3f.m_z(lhs), 1, 0
        psq_l  frRhsZ, Vec3f.m_z(rhs), 1, 0
        ps_mul frXY, frLhsXY, frRhsXY
        ps_mul frZ, frLhsZ, frRhsZ
        psq_st frXY, Vec3f.m_x(pOut), 0, 0
        psq_st frZ, Vec3f.m_z(pOut), 1, 0
    }
    // clang-format on
}

// The controller of the fixed menu camera (cm_controller_menu_fixed.cpp).
class cmMenuFixedController : public gfCameraController {
    bool unk8 : 1;
    float unkC;
    Vec3f unk10;
    float unk1C;
public:
    cmMenuFixedController();
    void storeDefault();
    void init();
    virtual void update(float);
};
static_assert(sizeof(cmMenuFixedController) == 0x20, "Class is wrong size!");

// Function names come from the sora_menu_main map.
// Turns the trophy: the callback of the node "rotN" of the model of the trophy.
class tyFigRotCallback : public nw4r::g3d::ICalcWorldCallback {
public:
    MuObject* m_object;                     // 0x04
    Vec3f m_rot;                            // 0x08 in degrees

    virtual void ExecCallbackA(nw4r::g3d::ChrAnmResult* result, nw4r::g3d::ResMdl mdl, nw4r::g3d::FuncObjCalcWorld* funcObj);
};

// The trophy that is shown with its stand.
class tyFigListFigure {
public:
    u32 unk0;                               // 0x00 HYPOTHESIS: the frames in the state
    int unk4;                               // 0x04 HYPOTHESIS: the state of the turn
    nw4r::g3d::ScnMdlExpand* unk8;
    nw4r::g3d::ScnMdlExpand* unkC;
    MuObject* unk10;                        // HYPOTHESIS: the stand
    MuObject* unk14;                        // HYPOTHESIS: the trophy
    Vec3f unk18;                            // HYPOTHESIS: the turn in degrees
    Vec3f unk24;                            // HYPOTHESIS: the step of the turn back
    tyFigListData* unk30;
    int unk34;                              // HYPOTHESIS: the state of the load
    gfFileIOHandle unk38;
    nw4r::g3d::ResFile unk3C;
    tyFigRotCallback unk40;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    int unk60;
    int unk64;

    bool updateText(s8 x, s8 y, bool reset);
    void updateCamera(Vec3f* move, Vec3f* stick, bool reset, bool isScaled);
    void setModel();
    tyFigListFigure(MuObject* stand);
    ~tyFigListFigure();
};
static_assert(sizeof(tyFigListFigure) == 0x68, "Class is wrong size!");

class tyFigListTask : public gfTask {
public:
    int m_step;                             // 0x40 8: the list is left
    int unk44;
    tyFigListDataManager* unk48;
    tyFigListFigure* unk4C;
    tyFigListData* unk50;
    muMenuController unk54[8];
    tyFigTableTask* unk594;
    int unk598;                             // HYPOTHESIS: 0: the trophies are in the order of the series, else of the kind
    int unk59C;
    int unk5A0;                             // HYPOTHESIS: the type of the pad that was used last
    int unk5A4;                             // HYPOTHESIS: the number of the pad that was used last
    int unk5A8;
    u8 unk5AC;
    u8 unk5AD;
    u32 unk5B0;                             // HYPOTHESIS: the number of the background
    MuObject* unk5B4[12];
    nw4r::g3d::ScnMdlExpand* unk5E4[2];
    muObjProcessTask* unk5EC;
    MuMsg* unk5F0;
    MuMsg* unk5F4;
    MuMsg* unk5F8;
    nw4r::g3d::ResFile unk5FC;
    nw4r::g3d::ResFile unk600;
    nw4r::g3d::ResFile unk604[5];
    u8 unk618[10];
    gfFileIOHandle unk624[10];
    u32 unk64C;                             // HYPOTHESIS: the number of the trophy (9999: none)

    tyFigListTask();
    virtual void processAnim();
    virtual ~tyFigListTask();

    void calcFigure();
    int calcTextPad(s8* x, s8* y, bool* reset);
    void calcCamera();
    void initMdlData();
};
static_assert(sizeof(tyFigListTask) == 0x650, "Class is wrong size!");

extern "C" void fn_2_3C8(tyFigListTask* task);
extern "C" void fn_2_308C(tyFigListFigure* figure, tyFigListData* data, nw4r::g3d::ScnMdlExpand* parent);
extern "C" bool fn_2_3EC8(tyFigListFigure* figure);

// HYPOTHESIS: the animations of the models of the screen.
static MuAnimNameData lbl_2_data_18[6] = {
    { 0.0f, 9.0f, 0, "MenFigureBg_TopN__0", 0x11 },
    { 10.0f, 19.0f, 0, "MenFigureBg_TopN__0", 0x11 },
    { 20.0f, 29.0f, 0, "MenFigureBg_TopN__0", 0x11 },
    { 40.0f, 49.0f, 0, "MenFigureBg_TopN__0", 0x11 },
    { 30.0f, 39.0f, 0, "MenFigureBg_TopN__0", 0x11 },
    { 0.0f, 0.0f, 0, "MenFigureBg_TopN__0", 0x11 },
};
static MuAnimNameData lbl_2_data_A8[6] = {
    { 0.0f, 9.0f, 0, "MenFigureBg2_TopN__0", 1 },
    { 10.0f, 19.0f, 0, "MenFigureBg2_TopN__0", 1 },
    { 20.0f, 29.0f, 0, "MenFigureBg2_TopN__0", 1 },
    { 40.0f, 49.0f, 0, "MenFigureBg2_TopN__0", 1 },
    { 30.0f, 39.0f, 0, "MenFigureBg2_TopN__0", 1 },
    { 0.0f, 0.0f, 0, "MenFigureBg2_TopN__0", 1 },
};
static MuAnimNameData lbl_2_data_130[2] = {
    { 0.0f, 19.0f, 0, "DolStand", 0x12 },
    { 20.0f, 39.0f, 0, "DolStand", 0x12 },
};
static MuAnimNameData lbl_2_data_170[2] = {
    { 0.0f, 9.0f, 0, "MenFigureText_TopN__0", 1 },
    { 10.0f, 19.0f, 0, "MenFigureText_TopN__0", 1 },
};
static MuAnimNameData lbl_2_data_1B0 = { 0.0f, 20.0f, 0, "MenFigureArrow2_TopN__0", 0x11 };
static MuAnimNameData lbl_2_data_1DC = { 0.0f, 0.0f, 0, "MenFigureMark_TopN__0", 4 };
static MuAnimNameData lbl_2_data_260[4][2] = {
    { { 0.0f, 9.0f, 0, "MenFigureCinfo00_TopN__0", 0x11 }, { 10.0f, 19.0f, 0, "MenFigureCinfo00_TopN__0", 0x11 } },
    { { 0.0f, 9.0f, 0, "MenFigureCinfo01_TopN__0", 0x11 }, { 10.0f, 19.0f, 0, "MenFigureCinfo01_TopN__0", 0x11 } },
    { { 0.0f, 9.0f, 0, "MenFigureCinfo02_TopN__0", 0x11 }, { 10.0f, 19.0f, 0, "MenFigureCinfo02_TopN__0", 0x11 } },
    { { 0.0f, 9.0f, 0, "MenFigureCinfo03_TopN__0", 0x11 }, { 10.0f, 19.0f, 0, "MenFigureCinfo03_TopN__0", 0x11 } },
};

tyFigListTask::tyFigListTask() : gfTask("tyFigListTask", (gfTask::Category)0x12, 14, 6, true), m_step(0), unk44(0), unk5A4(0), unk5A8(0), unk5B0(0) {
    unk64C = 9999;
    unk2C_b1 = false;
    muObjProcessTask* task = muObjProcessTask::create(Heaps::MenuInstance);
    unk5EC = task;
    task->m_objs = unk5B4;
    task->m_count = 12;
    unk5B4[0] = NULL;
    unk5B4[1] = NULL;
    unk5B4[2] = NULL;
    unk5B4[3] = NULL;
    unk5B4[4] = NULL;
    unk5B4[5] = NULL;
    unk5B4[6] = NULL;
    unk5B4[7] = NULL;
    unk5B4[8] = NULL;
    unk5B4[9] = NULL;
    unk5B4[10] = NULL;
    unk5B4[11] = NULL;
    unk5E4[0] = NULL;
    unk5E4[1] = NULL;
    unk5FC = nw4r::g3d::ResFile((void*)NULL);
    unk600 = nw4r::g3d::ResFile((void*)NULL);
    for (u32 i = 0; i < 5; i++) {
        unk604[i] = nw4r::g3d::ResFile((void*)NULL);
    }
    for (u32 i = 0; i < 10; i++) {
        unk618[i] = 0;
    }
    itFigureManager* figureManager = *(itFigureManager**)((char*)itManager::getInstance() + 0x14B8);
    if (figureManager != NULL) {
        unk48 = figureManager->m_figList;
    } else {
        unk48 = new (Heaps::MenuInstance) tyFigListDataManager(true);
    }
    fn_2_3C8(this);
    unk5F0 = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk5F0->allocMsgBuf(0x100, 3);
    unk5F4 = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk5F4->allocMsgBuf(0x800, 1);
    unk5F8 = MuMsg::create(2, Heaps::MenuInstance, Heaps::MenuResource);
    unk5F8->allocMsgBuf(0x80, 1);
    for (u32 i = 0; i < 8; i++) {
        fn_800B96E8(&unk54[(u8)i], (u8)i);
    }
}

extern "C" void fn_2_3C8(tyFigListTask* task) {
    const char* files[5] = {
        "/menu/collection/Figure.brres", "/toy/fig/Stand.brres", "/toy/fig/ty_fig_name_list.msbin",
        "/toy/fig/ty_fig_ext_list.msbin", "/toy/fig/ty_fig_category.msbin",
    };
    for (u32 i = 0; i < 5; i++) {
        task->unk624[i].readRequest(files[i], Heaps::MenuResource, 0, 0);
    }
    const char* cameras[5] = {
        "/menu/defaultcamera/FigureList.brres", "/menu/defaultcamera/FigureList1.brres", "/menu/defaultcamera/FigureList2.brres",
        "/menu/defaultcamera/FigureList3.brres", "/menu/defaultcamera/FigureList4.brres",
    };
    const char* wideCameras[5] = {
        "/menu/defaultcamera/FigureListWide.brres", "/menu/defaultcamera/FigureList1Wide.brres", "/menu/defaultcamera/FigureList2Wide.brres",
        "/menu/defaultcamera/FigureList3Wide.brres", "/menu/defaultcamera/FigureList4Wide.brres",
    };
    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        for (u32 i = 0; i < 5; i++) {
            task->unk624[i + 5].readRequest(wideCameras[i], Heaps::MenuResource, 0, 0);
        }
    } else {
        for (u32 i = 0; i < 5; i++) {
            task->unk624[i + 5].readRequest(cameras[i], Heaps::MenuResource, 0, 0);
        }
    }
    muMenu::loadMenuSound();
}

void tyFigListTask::processAnim() {
    switch (m_step) {
    case 0: {
        u32 i;
        for (i = 0; i < 10; i++) {
            if (unk618[i] == 0 && unk624[i].m_request != NULL) {
                if (!unk624[i].isReady()) {
                    return;
                }
                unk618[i] = 1;
            }
        }
        if (!unk48->isLoadFinish()) {
            return;
        }
        if (!muMenu::isLoadFinishMenuSound()) {
            return;
        }
        unk5FC = nw4r::g3d::ResFile(unk624[0].getBuffer());
        nw4r::g3d::ResFile::Init(&unk5FC);
        unk600 = nw4r::g3d::ResFile(unk624[1].getBuffer());
        nw4r::g3d::ResFile::Init(&unk600);
        for (i = 0; i < 5; i++) {
            unk604[i] = nw4r::g3d::ResFile(unk624[i + 5].getBuffer());
            nw4r::g3d::ResFile::Init(&unk604[i]);
        }
        initMdlData();
        m_step = 1;
        g_gfApplication->unkD0.endKeepScreen();
        g_sndSystem->playBGM(0x270B, 0, true);
        lbl_805A01D8->m_category = 0x2D;
        break;
    }
    case 1:
        if (unk594->unk44 == 1) {
            m_step = 2;
            unk64C = unk594->unk50[unk594->unk140];
            unk50 = &unk48->m_data[unk64C];
            gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
            unk598 = unk594->unk12C;
            unk5B4[3]->setAnimName(&lbl_2_data_170[0], false);
            unk5B4[0]->setFrameFlg(0.0f, 0x11);
            unk5B4[1]->setFrameFlg(0.0f, 1);
            unk59C = 1;
            fn_2_308C(unk4C, unk50, unk5E4[0]);
            unk4C->unk4 = 0;
            unk5F0->printIndex(0, unk50->unk14, NULL);
            unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
            unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
            unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
            unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
            char text[0x20];
            const int& count = gmGetKindCountFigureExist();
            sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
            unk5F0->printf(2, text);
        } else if (unk594->unk44 == 2) {
            m_step = 8;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    case 2:
    case 7:
        if (unk5B4[3]->m_modelAnim->getFrame() == 9.0f) {
            m_step = 3;
            if (unk594 != NULL) {
                unk594->exit();
                unk594 = NULL;
            }
        }
        break;
    case 3:
        calcFigure();
        break;
    case 4:
        if (unk5B4[unk5A0 + 8]->m_modelAnim->getFrame() == 9.0f) {
            m_step = 5;
        }
        break;
    case 5:
        calcCamera();
        break;
    case 6:
        break;
    }
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    sceneRoot->layerUpdateFrame(0);
    sceneRoot->layerUpdateFrame(2);
    sceneRoot->layerUpdateFrame(8);
}

void tyFigListTask::calcFigure() {
    s8 x;
    s8 y;
    bool reset;
    int buttons = calcTextPad(&x, &y, &reset);
    bool isBack = unk4C->updateText(x, y, reset);
    float frame = unk5B4[0]->m_modelAnim->getFrame();
    if (buttons & 2) {
        if (unk598 == 0) {
            unk64C = unk48->nextIdSeries(unk64C);
        } else {
            unk64C = unk48->nextIdKind(unk64C);
        }
        unk50 = &unk48->m_data[unk64C];
        fn_2_308C(unk4C, unk50, unk5E4[0]);
        gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
        unk5B4[7]->setAnimName(&lbl_2_data_1B0, false);
        unk5B4[0]->setUpdateRateFlg(0.0f, 0x11);
        unk5B4[0]->setFrameFlg(0.0f, 0x11);
        unk5F0->printIndex(0, unk50->unk14, NULL);
        unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
        unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
        unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
        unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
        char text[0x20];
        // MATCH-ONLY: the comma expression picks the register of the count.
        int count = (0, gmGetKindCountFigureExist());
        sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
        unk5F0->printf(2, text);
        g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
    } else if (buttons & 1) {
        if (unk598 == 0) {
            unk64C = unk48->prevIdSeries(unk64C);
        } else {
            unk64C = unk48->prevIdKind(unk64C);
        }
        unk50 = &unk48->m_data[unk64C];
        fn_2_308C(unk4C, unk50, unk5E4[0]);
        gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
        unk5B4[6]->setAnimName(&lbl_2_data_1B0, false);
        unk5B4[0]->setUpdateRateFlg(0.0f, 0x11);
        unk5B4[0]->setFrameFlg(0.0f, 0x11);
        unk5F0->printIndex(0, unk50->unk14, NULL);
        unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
        unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
        unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
        unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
        char text[0x20];
        // MATCH-ONLY: the comma expression picks the register of the count.
        int count = (0, gmGetKindCountFigureExist());
        sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
        unk5F0->printf(2, text);
        g_sndSystem->playSE(snd_se_system_cursor, -1, 0, 0, -1);
    } else if (buttons & 0x100) {
        m_step = 4;
        unk5B4[3]->setAnimName(&lbl_2_data_170[1], false);
        if (unk59C == 0) {
            unk5B4[0]->setAnimName(&lbl_2_data_18[3], false);
            unk5B4[1]->setAnimName(&lbl_2_data_A8[3], false);
        } else {
            unk5B4[0]->setAnimName(&lbl_2_data_18[2], false);
            unk5B4[1]->setAnimName(&lbl_2_data_A8[3], false);
        }
        unk5A8 = 0;
        unk5B4[unk5A0 + 8]->setAnimName(&lbl_2_data_260[unk5A0][unk5A8], false);
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk5B4[unk5A0 + 8]->m_scnMdl);
        unk5AC = 1;
        if (unk4C->unk4 == 0 || unk4C->unk4 == 3) {
            unk5AD = 1;
        } else {
            unk5AD = 0;
        }
        g_sndSystem->playSE(snd_se_system_fixed, -1, 0, 0, -1);
    } else if (buttons & 0x200) {
        unk5B4[3]->setAnimName(&lbl_2_data_170[1], false);
        unk5E4[0]->Clear();
        tyFigTableTask* task = tyFigTableTask::create(&unk5FC, unk5F0->getBinary(), unk624[4].getBuffer(), unk48);
        unk594 = task;
        task->setFigureData(unk64C, unk598);
        m_step = 1;
        float current = unk5B4[0]->m_modelAnim->getFrame();
        if (current == 0.0f || current == 19.0f || current == 39.0f) {
            unk5B4[0]->setAnimName(&lbl_2_data_18[0], false);
            unk5B4[1]->setAnimName(&lbl_2_data_A8[0], false);
            unk59C = 0;
        }
        g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
    }
    if (unk4C->unk4 != 0 && y != 0 && (frame == 0.0f || frame == 19.0f || frame == 39.0f)) {
        unk5B4[0]->setAnimName(&lbl_2_data_18[0], false);
        unk59C = 0;
    } else if (reset) {
        unk5B4[0]->setUpdateRateFlg(0.0f, 0x11);
        unk5B4[0]->setFrameFlg(0.0f, 0x11);
    } else if (isBack && frame == 9.0f) {
        unk5B4[0]->setAnimName(&lbl_2_data_18[1], false);
        unk59C = 1;
    }
}

int tyFigListTask::calcTextPad(s8* x, s8* y, bool* reset) {
    int buttons = 0;
    s8 stickX = 0;
    s8 stickY = 0;
    bool isReset = false;
    for (int i = 0; i < 8; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        status.clamp();
        if (status.m_subStickX > 70) {
            status.m_subStickX = 70;
        }
        if (status.m_subStickX < -70) {
            status.m_subStickX = -70;
        }
        if (status.m_subStickY > 70) {
            status.m_subStickY = 70;
        }
        if (status.m_subStickY < -70) {
            status.m_subStickY = -70;
        }
        if (status.m_error >= 0) {
            switch (status.m_controllerType) {
            case gfPadType::GCC:
            case gfPadType::WII_CLASSIC: {
                fn_800B9984(&unk54[i]);
                s8 subX = 0;
                s8 subY = 0;
                status.m_buttonsPressedThisFrame2.bits |= unk54[i].m_trigger;
                if (status.m_buttonsPressedThisFrame.bits & 0x100) {
                    unk5A0 = status.m_controllerType;
                    buttons |= 0x100;
                    unk5A4 = i;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x40) {
                    buttons |= 0x41;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x20) {
                    buttons |= 0x22;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x400) {
                    buttons |= 0x402;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x800) {
                    buttons |= 0x801;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                    buttons |= 0x1000;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x200) {
                    buttons |= 0x200;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x10) {
                    buttons |= 0x10;
                    isReset = true;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x8) {
                    buttons |= 0x8;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x4) {
                    buttons |= 0x4;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x1) {
                    buttons |= 0x1;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x2) {
                    buttons |= 0x2;
                }
                if (status.m_subStickX < -30) {
                    subX = status.m_subStickX + 30;
                } else if (status.m_subStickX > 30) {
                    subX = status.m_subStickX - 30;
                }
                if (status.m_subStickY < -30) {
                    subY = status.m_subStickY + 30;
                } else if (status.m_subStickY > 30) {
                    subY = status.m_subStickY - 30;
                }
                subX /= 2.0f;
                stickX += subX;
                subY /= 2.0f;
                stickY += subY;
                break;
            }
            case gfPadType::WIIMOTE:
                if (status.m_buttonsPressedThisFrame.bits & 0x100) {
                    unk5A0 = status.m_controllerType;
                    buttons |= 0x100;
                    unk5A4 = i;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                    buttons |= 0x1000;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x200) {
                    buttons |= 0x200;
                }
                if (status.m_buttonsCurrentFrame2.bits & 0x40) {
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        stickY = (s8)(stickY + 22);
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        stickY = (s8)(stickY - 22);
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                        stickX = (s8)(stickX - 22);
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                        stickX = (s8)(stickX + 22);
                    }
                } else {
                    if (status.m_buttonsPressedThisFrame2.bits & 0x8) {
                        buttons |= 0x8;
                    }
                    if (status.m_buttonsPressedThisFrame2.bits & 0x4) {
                        buttons |= 0x4;
                    }
                    if (status.m_buttonsPressedThisFrame2.bits & 0x1) {
                        buttons |= 0x1;
                    }
                    if (status.m_buttonsPressedThisFrame2.bits & 0x2) {
                        buttons |= 0x2;
                    }
                }
                break;
            case gfPadType::NUNCHUK:
                fn_800B9984(&unk54[i]);
                if (status.m_buttonsPressedThisFrame.bits & 0x100) {
                    buttons |= 0x100;
                    unk5A0 = status.m_controllerType;
                    unk5A4 = i;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                    buttons |= 0x1000;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x200) {
                    buttons |= 0x200;
                }
                if (status.m_buttonsPressedThisFrame.bits & 0x10) {
                    buttons |= 0x10;
                    isReset = true;
                }
                if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                    stickY = (s8)(stickY + 22);
                }
                if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                    stickY = (s8)(stickY - 22);
                }
                if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                    stickX = (s8)(stickX - 22);
                }
                if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                    stickX = (s8)(stickX + 22);
                }
                status.m_buttonsPressedThisFrame2.bits = unk54[i].m_stickRepeat;
                if (status.m_buttonsPressedThisFrame2.bits & 0x8) {
                    buttons |= 0x8;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x4) {
                    buttons |= 0x4;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x1) {
                    buttons |= 0x1;
                }
                if (status.m_buttonsPressedThisFrame2.bits & 0x2) {
                    buttons |= 0x2;
                }
                break;
            }
        }
    }
    stickY *= -1.0f;
    *x = stickX;
    *y = stickY;
    *reset = isReset;
    return buttons;
}

void tyFigListTask::calcCamera() {
    // MATCH-ONLY: declared at the top, so that its stack slot lies above the texts.
    const char* models[5];
    Vec3f move;
    move.m_x = move.m_y = move.m_z = 0.0f;
    Vec3f stick;
    stick.m_x = stick.m_y = stick.m_z = 0.0f;
    bool isReset = false;
    bool isStart = false;
    bool isScaled = false;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(unk5A4, &status);
    if (status.m_error == 0 && unk5A0 != status.m_controllerType) {
        MuObject* last = unk5B4[unk5A0 + 8];
        MuObject* info = unk5B4[status.m_controllerType + 8];
        last->m_scnMdl->DetachFromParent();
        info->m_scnMdl->DetachFromParent();
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, info->m_scnMdl);
        unk5B4[status.m_controllerType + 8]->setAnimName(&lbl_2_data_260[status.m_controllerType][unk5A8], false);
        info->setFrameFlg(last->m_modelAnim->getFrame(), 0x11);
        info->setUpdateRateFlg(last->m_modelAnim->getUpdateRate(), 0x11);
        unk5A0 = status.m_controllerType;
    }
    for (int i = 0; i < 8; i++) {
        g_gfPadSystem->getSysPadStatus(i, &status);
        status.clamp();
        if (status.m_subStickX > 70) {
            status.m_subStickX = 70;
        }
        if (status.m_subStickX < -70) {
            status.m_subStickX = -70;
        }
        if (status.m_subStickY > 70) {
            status.m_subStickY = 70;
        }
        if (status.m_subStickY < -70) {
            status.m_subStickY = -70;
        }
        if (status.m_error >= 0) {
            switch (status.m_controllerType) {
            case gfPadType::GCC:
            case gfPadType::WII_CLASSIC:
                if (status.m_buttonsPressedThisFrame.bits & 0x40) {
                    if (unk598 == 0) {
                        unk64C = unk48->prevIdSeries(unk64C);
                    } else {
                        unk64C = unk48->prevIdKind(unk64C);
                    }
                    unk50 = &unk48->m_data[unk64C];
                    fn_2_308C(unk4C, unk50, unk5E4[0]);
                    gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                    unk5AD = 1;
                } else if (status.m_buttonsPressedThisFrame.bits & 0x20) {
                    if (unk598 == 0) {
                        unk64C = unk48->nextIdSeries(unk64C);
                    } else {
                        unk64C = unk48->nextIdKind(unk64C);
                    }
                    unk50 = &unk48->m_data[unk64C];
                    fn_2_308C(unk4C, unk50, unk5E4[0]);
                    gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                    unk5AD = 1;
                } else if (status.m_buttonsPressedThisFrame.bits & 0x200) {
                    if (unk5AD) {
                        m_step = 7;
                        unk5B4[3]->setAnimName(&lbl_2_data_170[0], false);
                        unk4C->unk4 = 0;
                        unk5B4[0]->setAnimName(&lbl_2_data_18[4], false);
                        unk5B4[1]->setAnimName(&lbl_2_data_A8[4], false);
                        unk5A8 = 1;
                        unk5B4[unk5A0 + 8]->setAnimName(&lbl_2_data_260[unk5A0][unk5A8], false);
                        unk5F0->printIndex(0, unk50->unk14, NULL);
                        unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
                        unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
                        unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
                        unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
                        char text[0x20];
                        const int& count = gmGetKindCountFigureExist();
                        sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
                        unk5F0->printf(2, text);
                        g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    } else {
                        isReset = true;
                        unk5AD = isReset;
                    }
                } else {
                    if (status.m_buttonsCurrentFrame2.bits & 0x400) {
                        move.m_z = 8.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x800) {
                        move.m_z = -8.0f;
                    }
                    if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                        isStart = true;
                    }
                    if (status.m_buttonsPressedThisFrame.bits & 0x10) {
                        if (unk5AC) {
                            unk5B4[unk5A0 + 8]->setFrameFlg(0.0f, 0x11);
                            unk5AC = 0;
                        } else {
                            unk5B4[unk5A0 + 8]->setFrameFlg(10.0f, 0x11);
                            unk5AC = 1;
                        }
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        move.m_y = 34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        move.m_y = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                        move.m_x = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                        move.m_x = 34.0f;
                    }
                }
                if (status.m_stickX < -30) {
                    stick.m_y = (status.m_stickX + 30) / 3.0f;
                } else if (status.m_stickX > 30) {
                    stick.m_y = (status.m_stickX - 30) / 3.0f;
                }
                if (status.m_stickY < -30) {
                    stick.m_x = (status.m_stickY + 30) / 3.0f;
                } else if (status.m_stickY > 30) {
                    stick.m_x = (status.m_stickY - 30) / 3.0f;
                }
                if (status.m_subStickX < -30) {
                    isScaled = true;
                    move.m_x += status.m_subStickX + 30;
                } else if (status.m_subStickX > 30) {
                    isScaled = true;
                    move.m_x += status.m_subStickX - 30;
                }
                if (status.m_subStickY < -30) {
                    isScaled = true;
                    move.m_y += status.m_subStickY + 30;
                } else if (status.m_subStickY > 30) {
                    isScaled = true;
                    move.m_y += status.m_subStickY - 30;
                }
                break;
            case gfPadType::WIIMOTE:
                if (status.m_buttonsCurrentFrame2.bits & 0x400000) {
                    if (status.m_buttonsPressedThisFrame2.bits & 0x200) {
                        if (unk598 == 0) {
                            unk64C = unk48->prevIdSeries(unk64C);
                        } else {
                            unk64C = unk48->prevIdKind(unk64C);
                        }
                        unk50 = &unk48->m_data[unk64C];
                        fn_2_308C(unk4C, unk50, unk5E4[0]);
                        gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                        unk5AD = 1;
                    } else if (status.m_buttonsPressedThisFrame2.bits & 0x100) {
                        if (unk598 == 0) {
                            unk64C = unk48->nextIdSeries(unk64C);
                        } else {
                            unk64C = unk48->nextIdKind(unk64C);
                        }
                        unk50 = &unk48->m_data[unk64C];
                        fn_2_308C(unk4C, unk50, unk5E4[0]);
                        gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                        unk5AD = 1;
                    }
                } else if (status.m_buttonsCurrentFrame2.bits & 0x100) {
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        move.m_y = 34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        move.m_y = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                        move.m_x = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                        move.m_x = 34.0f;
                    }
                } else if (status.m_buttonsCurrentFrame2.bits & 0x200) {
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        move.m_z = 8.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        move.m_z = -8.0f;
                    }
                } else {
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        stick.m_x = 22.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        stick.m_x = -22.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                        stick.m_y = -22.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                        stick.m_y = 22.0f;
                    }
                    if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                        isStart = true;
                    } else if (status.m_buttonsPressedThisFrame.bits & 0x80000) {
                        if (unk5AD) {
                            m_step = 7;
                            unk5B4[3]->setAnimName(&lbl_2_data_170[0], false);
                            unk4C->unk4 = 0;
                            unk5B4[0]->setAnimName(&lbl_2_data_18[4], false);
                            unk5B4[1]->setAnimName(&lbl_2_data_A8[4], false);
                            unk5A8 = 1;
                            unk5B4[unk5A0 + 8]->setAnimName(&lbl_2_data_260[unk5A0][unk5A8], false);
                            unk5F0->printIndex(0, unk50->unk14, NULL);
                            unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
                            unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
                            unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
                            unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
                            char text[0x20];
                            const int& count = gmGetKindCountFigureExist();
                            sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
                            unk5F0->printf(2, text);
                            g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                        } else {
                            isReset = true;
                            unk5AD = isReset;
                        }
                    } else if (status.m_buttonsPressedThisFrame.bits & 0x200000) {
                        if (unk5AC) {
                            unk5B4[unk5A0 + 8]->setFrameFlg(0.0f, 0x11);
                            unk5AC = 0;
                        } else {
                            unk5B4[unk5A0 + 8]->setFrameFlg(10.0f, 0x11);
                            unk5AC = 1;
                        }
                    }
                }
                break;
            case gfPadType::NUNCHUK:
                if (status.m_buttonsPressedThisFrame.bits & 0x100) {
                    if (unk5AC) {
                        unk5B4[unk5A0 + 8]->setFrameFlg(0.0f, 0x11);
                        unk5AC = 0;
                    } else {
                        unk5B4[unk5A0 + 8]->setFrameFlg(10.0f, 0x11);
                        unk5AC = 1;
                    }
                } else if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
                    isStart = true;
                } else if (status.m_buttonsPressedThisFrame.bits & 0x80000) {
                    if (unk5AD) {
                        m_step = 7;
                        unk5B4[3]->setAnimName(&lbl_2_data_170[0], false);
                        unk4C->unk4 = 0;
                        unk5B4[0]->setAnimName(&lbl_2_data_18[4], false);
                        unk5B4[1]->setAnimName(&lbl_2_data_A8[4], false);
                        unk5A8 = 1;
                        unk5B4[unk5A0 + 8]->setAnimName(&lbl_2_data_260[unk5A0][unk5A8], false);
                        unk5F0->printIndex(0, unk50->unk14, NULL);
                        unk5F4->printIndex(0, *(u32*)&unk50->unk18[4], NULL);
                        unk5B4[4]->setFrameFlg((int)unk50->unkC, 4);
                        unk5B4[5]->setFrameFlg(*(int*)unk50->unk10, 4);
                        unk5F0->printIndex(1, *(u32*)&unk50->unk18[0], NULL);
                        char text[0x20];
                        const int& count = gmGetKindCountFigureExist();
                        sprintf(text, "(%d/%d)", unk48->getTotalId(unk64C, unk598 == 0), count);
                        unk5F0->printf(2, text);
                        g_sndSystem->playSE(snd_se_system_cancel, -1, 0, 0, -1);
                    } else {
                        isReset = true;
                        unk5AD = isReset;
                    }
                } else if (status.m_buttonsPressedThisFrame.bits & 0x10000) {
                    if (unk598 == 0) {
                        unk64C = unk48->prevIdSeries(unk64C);
                    } else {
                        unk64C = unk48->prevIdKind(unk64C);
                    }
                    unk50 = &unk48->m_data[unk64C];
                    fn_2_308C(unk4C, unk50, unk5E4[0]);
                    gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                    unk5AD = 1;
                } else if (status.m_buttonsPressedThisFrame.bits & 0x20000) {
                    if (unk598 == 0) {
                        unk64C = unk48->nextIdSeries(unk64C);
                    } else {
                        unk64C = unk48->nextIdKind(unk64C);
                    }
                    unk50 = &unk48->m_data[unk64C];
                    fn_2_308C(unk4C, unk50, unk5E4[0]);
                    gmSetFlagReferFigure((u16)unk48->m_data[unk64C].id, 1);
                    unk5AD = 1;
                } else {
                    if (status.m_buttonsCurrentFrame2.bits & 0x8) {
                        move.m_y = 34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x4) {
                        move.m_y = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x1) {
                        move.m_x = -34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x2) {
                        move.m_x = 34.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x200) {
                        move.m_z = 8.0f;
                    }
                    if (status.m_buttonsCurrentFrame2.bits & 0x10) {
                        move.m_z = -8.0f;
                    }
                }
                if (status.m_stickX < -30) {
                    stick.m_y = (status.m_stickX + 30) / 3.0f;
                } else if (status.m_stickX > 30) {
                    stick.m_y = (status.m_stickX - 30) / 3.0f;
                }
                if (status.m_stickY < -30) {
                    stick.m_x = (status.m_subStickY + 30) / 3.0f;
                } else if (status.m_stickY > 30) {
                    stick.m_x = (status.m_subStickY - 30) / 3.0f;
                }
                break;
            }
        }
    }
    if (move.m_x != 0.0f || move.m_y != 0.0f || move.m_z != 0.0f || stick.m_x != 0.0f || stick.m_y != 0.0f) {
        unk5AD = 0;
    }
    *(nw4r::math::VEC3*)&move /= 60.0f;
    stick.m_x *= -1.0f;
    unk4C->updateCamera(&move, &stick, isReset, isScaled);
    if (isStart) {
        unk5B0 = (unk5B0 + 1) % 5;
        gfSceneRoot* sceneRoot = g_gfSceneRoot;
        sceneRoot->remove(gfSceneRoot::Layer_Chara, unk5B4[0]->m_scnMdl);
        delete unk5B4[0];
        static const char* const modelNames[5] = {
            "MenFigureBg_TopN", "MenFigureBgLight1_TopN", "MenFigureBgLight2_TopN", "MenFigureBgLight3_TopN", "MenFigureBgLight4_TopN",
        };
        for (int i = 0; i < 5; i++) {
            models[i] = modelNames[i];
        }
        unk5B4[0] = MuObject::create(&unk5FC, models[unk5B0], 0x10, NULL, Heaps::MenuInstance);
        sceneRoot->add(gfSceneRoot::Layer_Chara, unk5B4[0]->m_scnMdl);
        if (unk5B0 == 0) {
            unk5B4[0]->changeAnimN(0, 0x11, false, false);
            unk5B4[0]->setFrameFlg(29.0f, 0x11);
        }
        nw4r::g3d::ResAnmScn anmScn;
        anmScn = unk604[unk5B0].GetResAnmScn(0);
        anmScn.Bind(anmScn);
        g_gfSceneRoot->setResAnmScn(&anmScn, Heaps::MenuInstance);
        g_gfSceneRoot->setInfoCamResAnm(&anmScn);
    }
}

tyFigListTask::~tyFigListTask() {
    g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4->Clear();
    g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Chara].unk4->Clear();
    g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Ground].unk4->Clear();
    g_gfSceneRoot->setUseCameraAnim(false);
    g_gfSceneRoot->removeResAnmScn();
    g_gfSceneRoot->removeInfoCamResAnm();
    for (u32 i = 0; i < 2; i++) {
        if (unk5E4[i] != NULL) {
            unk5E4[i]->Destroy();
            unk5E4[i] = NULL;
        }
    }
    for (u32 i = 0; i < 12; i++) {
        if (unk5B4[i] != NULL) {
            delete unk5B4[i];
            unk5B4[i] = NULL;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        gfHeapManager::free(unk624[i].getBuffer());
        unk624[i].release();
    }
    delete unk4C;
    if (*(itFigureManager**)((char*)itManager::getInstance() + 0x14B8) == NULL) {
        delete unk48;
    }
    delete unk5F0;
    delete unk5F4;
    delete unk5F8;
    unk5EC->exit();
    unk5EC = NULL;
    if (unk594 != NULL) {
        unk594->exit();
        unk594 = NULL;
    }
}

void tyFigListTask::initMdlData() {
    u32 i;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    unk5B4[0] = MuObject::create(&unk5FC, "MenFigureBg_TopN", 0x10, NULL, Heaps::MenuInstance);
    unk5B4[1] = MuObject::create(&unk5FC, "MenFigureBg2_TopN", 0x10, NULL, Heaps::MenuInstance);
    unk5B4[2] = MuObject::create(&unk600, "DolStand", 0x11, NULL, Heaps::MenuInstance);
    unk5B4[3] = MuObject::create(&unk5FC, "MenFigureText_TopN", 0x13, NULL, Heaps::MenuInstance);
    for (i = 0; i < 2; i++) {
        unk5B4[i + 4] = MuObject::create(&unk5FC, "MenFigureMark_TopN", 0x14, NULL, Heaps::MenuInstance);
        unk5B4[i + 6] = MuObject::create(&unk5FC, "MenFigureArrow2_TopN", 0x14, NULL, Heaps::MenuInstance);
    }
    for (i = 0; i < 4; i++) {
        char name[0x40];
        sprintf(name, "MenFigureCinfo%02d_TopN", i);
        unk5B4[i + 8] = MuObject::create(&unk5FC, name, 0x13, NULL, Heaps::MenuInstance);
    }
    u32 size;
    nw4r::g3d::ResAnmScn anmScn;
    anmScn = unk604[unk5B0].GetResAnmScn(0);
    anmScn.Bind(anmScn);
    g_gfSceneRoot->setUseCameraAnim(true);
    g_gfSceneRoot->setResAnmScn(&anmScn, Heaps::MenuInstance);
    g_gfSceneRoot->setInfoCamResAnm(&anmScn);
    nw4r::g3d::ScnRoot* const& scnRoot = (nw4r::g3d::ScnRoot*)g_gfSceneRoot->unk40;
    gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
    nw4r::g3d::Camera nwCamera = scnRoot->GetCamera(0);
    camera->setFromNwCameraAllParam(&nwCamera);
    nw4r::g3d::Camera nwCamera2 = scnRoot->GetCamera(0);
    camera->setNwCamera(&nwCamera2);
    nw4r::math::VEC3 pos;
    nw4r::g3d::Camera nwCamera3 = scnRoot->GetCamera(0);
    nwCamera3.GetPosition(&pos);
    camera->unkCC = pos.z;
    camera->unkFA.m_mask |= 0x80;
    camera->m_transformFlag.m_mask = 0xE1;
    camera->calc();
    dynamic_cast<cmMenuFixedController*>(CameraController::getInstance()->getCameraController((CameraController::Kind)9))->storeDefault();
    CameraController::getInstance()->changeInput((CameraController::Kind)9);
    int counts[2] = { 1, 4 };
    int objects[2] = { 1, 3 };
    for (i = 0; i < 2; i++) {
        unk5E4[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, counts[i], unk5B4[objects[i]]->m_scnMdl);
    }
    for (i = 0; i < 4; i++) {
        char name[0x20];
        sprintf(name, "pos%02d", i);
        unk5E4[1]->PushBack(unk5B4[i + 4]->m_scnMdl, name);
    }
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    sceneRoot->add(gfSceneRoot::Layer_Chara, unk5B4[0]->m_scnMdl);
    sceneRoot->add(gfSceneRoot::Layer_Chara, (nw4r::g3d::ScnMdl*)unk5E4[0]);
    sceneRoot->add(gfSceneRoot::Layer_Info, (nw4r::g3d::ScnMdl*)unk5E4[1]);
    for (i = 0; i < 4; i++) {
        sceneRoot->add(gfSceneRoot::Layer_Info, unk5B4[i + 8]->m_scnMdl);
    }
    unk5B4[0]->setAnimName(&lbl_2_data_18[5], false);
    unk5B4[0]->setUpdateRateFlg(0.0f, 0x11);
    unk5B4[0]->setFrameFlg(9.0f, 0x11);
    unk5B4[1]->setAnimName(&lbl_2_data_A8[5], false);
    unk5B4[1]->setUpdateRateFlg(0.0f, 1);
    unk5B4[2]->setUpdateRateFlg(0.0f, 0x10);
    for (i = 0; i < 4; i++) {
        unk5B4[i + 4]->setAnimName(&lbl_2_data_1DC, false);
        unk5B4[i + 4]->setUpdateRateFlg(0.0f, 4);
    }
    unk5F0->setMsgData(unk624[2].getBuffer());
    unk5F0->attachScnMdlSimple(0, unk5B4[3]->m_sceneModel, 0, 1.0f / 12.0f);
    unk5F0->setAlignMode(0, MuMsg::Align_Center);
    unk5F0->setFontColor(0, 0xF1, 0xE9, 0xFF, 0xFF);
    unk5F0->setFontWidthModeAuto(0);
    unk5F0->setEdgeEnable(0, true);
    unk5F0->setEdge(0, 0x24, 0x24, 0x24, 2.0f);
    unk5F0->setFontWidthModeAuto(0);
    unk5F0->attachScnMdlSimple(1, unk5B4[3]->m_sceneModel, 3, 1.0f / 18.0f);
    unk5F0->setAlignMode(1, MuMsg::Align_Left);
    unk5F0->setVerticalMode(1, true);
    unk5F0->setFontColor(1, 0xCB, 0xCB, 0xCB, 0xFF);
    unk5F0->setFontWidthModeAuto(1);
    unk5F0->attachScnMdlSimple(2, unk5B4[3]->m_sceneModel, 4, 0.0625f);
    unk5F0->setAlignMode(2, MuMsg::Align_Center);
    unk5F0->setFontColor(2, 0x89, 0xA3, 0x92, 0xFF);
    unk5F0->setFontWidthModeAuto(2);
    unk5F4->setMsgData(unk624[3].getBuffer());
    unk5F4->attachScnMdlSimple(0, unk5B4[3]->m_sceneModel, 2, 1.0f / 18.0f);
    unk5F4->setAlignMode(0, MuMsg::Align_Left);
    unk5F4->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    unk5F4->setFontWidthModeAuto(0);
    unk5F4->getWScale(0, 48.0f);
    unk5F8->setMsgData(unk624[2].getBuffer());
    unk5F8->attachScnMdlSimple(0, unk5B4[3]->m_sceneModel, 1, 0.0625f);
    unk5F8->setAlignMode(0, MuMsg::Align_Right);
    unk5F8->setFontColor(0, 0x89, 0xA3, 0x92, 0xFF);
    unk5F8->setFontType(0, 1);
    unk5F8->setFontWidthModeAuto(0);
    unk594 = tyFigTableTask::create(&unk5FC, unk5F0->getBinary(), unk624[4].getBuffer(), unk48);
    unk4C = new (Heaps::MenuInstance) tyFigListFigure(unk5B4[2]);
}

// TODO: clean up, give variables real names
namespace jj_2FA0 {
typedef unsigned int u32;

extern "C" {
extern char* g_GameGlobal;
extern char lbl_2_data_7A8[];
extern const float lbl_2_rodata_98;

u32* fn_2_2FA0(u32* self, u32 arg) {
    u32 z = 0;
    self[0] = z;
    self[2] = z;
    self[4] = arg;
    self[5] = z;
    self[13] = z;
    self[14] = z;
    self[16] = (u32)lbl_2_data_7A8;
    self[21] = 0x270f;
    self[22] = 0x270f;
    self[23] = 0x270f;
    self[24] = z;
    self[25] = z;
    self[15] = z;
    float f = lbl_2_rodata_98;
    *(float*)(*(char**)(g_GameGlobal + 0x44) + 0x4) = f;
    *(float*)(*(char**)(g_GameGlobal + 0x44) + 0x8) = f;
    return self;
}
}
}

// TODO: clean up, give variables real names
namespace jj_300C {
extern "C" void __dl__FPv(void*);

extern "C" void* fn_2_300C(void* ptr, int flag)
{
    if ((int)ptr != 0) {
        if (flag > 0) {
            __dl__FPv(ptr);
        }
    }
    return ptr;
}
}

// TODO: clean up, give variables real names
namespace jj_304C {
extern "C" void* fn_2_304C(void* p, s32 size) {
    if (p != nullptr && size > 0) {
        operator delete(p);
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_308C {
extern "C" {
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(void* self, const char* name, int heap, int a, int b);
void release__14gfFileIOHandleFv(void*);
int sprintf(char*, const char*, ...);
}

struct Mgr {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void rel(void*);
};
struct Info { int a; int b; int name; };

struct Obj {
    int f0, f4;
    void* f8;
    Mgr* fC;
    int f10, f14;
    float f18, f1C, f20;
    int pad[3];
    Info* f30;
    int f34;
    char h38[0x1c];
    int f54, f58;
    int f5c, f60, f64;
};

extern "C" void fn_2_308C(Obj* self, int* arg1, Mgr* arg2) {
    void* o = self->f8;
    self->f4 = 0;
    self->f0 = 0;
    self->f20 = 0.0f;
    self->f1C = 0.0f;
    self->f18 = 0.0f;
    self->fC = arg2;
    self->f30 = (Info*)arg1;
    if (o) {
        arg2->rel(o);
        Destroy__Q34nw4r3g3d6G3dObjFv(self->f8);
        self->f8 = 0;
        self->f34 = 1;
        self->f60 = 0;
        self->f64 = 0;
    }
    self->f54 = *arg1;
    switch (self->f34) {
    case 0: {
        char buf[0x40];
        release__14gfFileIOHandleFv(self->h38);
        int v = self->f54;
        sprintf(buf, "/toy/fig/%s.brres", self->f30->name);
        self->f58 = v;
        readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self->h38, buf, 0x2b, 0, 0);
        self->f34 = 4;
        break;
    }
    case 5: {
        char buf2[0x40];
        release__14gfFileIOHandleFv(self->h38);
        int v = self->f54;
        sprintf(buf2, "/toy/fig/%s.brres", self->f30->name);
        self->f58 = v;
        readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self->h38, buf2, 0x2b, 0, 0);
        self->f34 = 4;
        break;
    }
    }
}
}

bool tyFigListFigure::updateText(s8 x, s8 y, bool reset) {
    switch (unk34) {
    case 3:
        return 0;
    case 1:
    case 2:
    case 4:
        if (fn_2_3EC8(this) != true) {
            return false;
        }
        break;
    case 0:
        break;
    }
    if (unk14 == NULL) {
        return 0;
    }
    if (reset) {
        unk4 = 3;
        unk0 = 0;
        unk18.m_z = 0.0f;
        unk18.m_y = 0.0f;
        unk18.m_x = 0.0f;
        unk14->setScale("rotN", &unk18);
        unk10->setAnimName(&lbl_2_data_130[0], false);
        unk10->setUpdateRateFlg(0.0f, 0x12);
    } else if (x != 0 || y != 0) {
        unk4 = 2;
        unk0 = 0;
    } else {
        unk0++;
    }
    Vec3f rot;
    switch (unk4) {
    case 0:
        if (unk0 > 300) {
            unk0 = 0;
            unk4 = 1;
        }
        break;
    case 1:
        unk18.m_y += 1.0f;
        if (unk18.m_y > 360.0f) {
            unk18.m_y -= 360.0f;
        } else if (unk18.m_y < 0.0f) {
            unk18.m_y += 360.0f;
        }
        unk40.m_rot = Vec3f(unk18);
        break;
    case 2: {
        rot.m_x = unk18.m_x;
        rot.m_y = unk18.m_y;
        rot.m_z = unk18.m_z;
        rot.m_y += x / 6.5f;
        if (rot.m_y > 360.0f) {
            rot.m_y -= 360.0f;
        } else if (rot.m_y < 0.0f) {
            rot.m_y += 360.0f;
        }
        rot.m_x += y / 16.0f;
        if (rot.m_x > 0.0f && rot.m_x > 84.0f) {
            rot.m_x = 84.0f;
        } else if (rot.m_x < 0.0f && rot.m_x < -84.0f) {
            rot.m_x = -84.0f;
        }
        if (!reset) {
            if (rot.m_x < -30.0f) {
                if (!(unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() <= 19.0f && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() > 0.0f)) {
                    unk10->setAnimName(&lbl_2_data_130[0], false);
                }
            } else if (!(unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() <= 39.0f && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() > 20.0f) && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() != 0.0f) {
                unk10->setAnimName(&lbl_2_data_130[1], false);
            }
        }
        unk18.m_x = rot.m_x;
        unk18.m_y = rot.m_y;
        unk18.m_z = rot.m_z;
        unk40.m_rot = Vec3f(unk18);
        if (unk0 >= 120) {
            rot.m_x = unk18.m_x;
            rot.m_y = unk18.m_y;
            rot.m_z = unk18.m_z;
            if (rot.m_x > 180.0f) {
                unk24.m_x = (rot.m_x - 360.0f) / 9.0f;
            } else {
                unk24.m_x = rot.m_x / 9.0f;
            }
            unk24.m_z = rot.m_z / 9.0f;
            if (rot.m_y > 180.0f) {
                unk24.m_y = (rot.m_y - 360.0f) / 9.0f;
            } else {
                unk24.m_y = rot.m_y / 9.0f;
            }
            unk0 = 0;
            unk4 = 4;
            if (unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() <= 19.0f && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() > 0.0f) {
                unk10->setAnimName(&lbl_2_data_130[1], false);
            }
            return 1;
        }
        break;
    }
    case 4: {
        rot.m_x = unk18.m_x;
        rot.m_y = unk18.m_y;
        rot.m_z = unk18.m_z;
        Vec3fSub(&rot, &rot, &unk24);
        if (unk0 == 9) {
            unk4 = 0;
            rot.m_z = 0.0f;
            rot.m_y = 0.0f;
            rot.m_x = 0.0f;
            unk18.m_z = 0.0f;
            unk18.m_y = 0.0f;
            unk18.m_x = 0.0f;
        }
        unk18.m_x = rot.m_x;
        unk18.m_y = rot.m_y;
        unk18.m_z = rot.m_z;
        unk40.m_rot = Vec3f(unk18);
        break;
    }
    }
    return 0;
}

void tyFigListFigure::updateCamera(Vec3f* move, Vec3f* stick, bool reset, bool isScaled) {
    switch (unk34) {
    case 3:
        return;
    case 1:
    case 2:
    case 4:
        if (fn_2_3EC8(this) != true) {
            return;
        }
        break;
    case 0:
        break;
    }
    if (unk14 != NULL) {
        Vec3f pos;
        Vec3f rot;
        if (reset) {
            pos.m_z = 0.0f;
            pos.m_y = 0.0f;
            pos.m_x = 0.0f;
            rot.m_z = 0.0f;
            rot.m_y = 0.0f;
            rot.m_x = 0.0f;
            unk18.m_z = 0.0f;
            unk18.m_y = 0.0f;
            unk18.m_x = 0.0f;
            unk10->setAnimName(&lbl_2_data_130[0], false);
            unk10->setUpdateRateFlg(0.0f, 0x12);
        } else {
            rot.m_x = unk18.m_x;
            rot.m_y = unk18.m_y;
            rot.m_z = unk18.m_z;
            rot.m_y += stick->m_y / 6.5f;
            if (rot.m_y > 360.0f) {
                rot.m_y -= 360.0f;
            } else if (rot.m_y < 0.0f) {
                rot.m_y += 360.0f;
            }
            rot.m_x += stick->m_x / 16.0f;
            if (rot.m_x > 0.0f && rot.m_x > 84.0f) {
                rot.m_x = 84.0f;
            } else if (rot.m_x < 0.0f && rot.m_x < -84.0f) {
                rot.m_x = -84.0f;
            }
            if (!reset) {
                if (rot.m_x < -30.0f) {
                    if (!(unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() <= 19.0f && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() > 0.0f)) {
                        unk10->setAnimName(&lbl_2_data_130[0], false);
                    }
                } else if (!(unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() <= 39.0f && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() > 20.0f) && unk10->m_modelAnim->m_anmObjMatClrRes->GetFrame() != 0.0f) {
                    unk10->setAnimName(&lbl_2_data_130[1], false);
                }
            }
            unk18.m_x = rot.m_x;
            unk18.m_y = rot.m_y;
            unk18.m_z = rot.m_z;
            unk40.m_rot = Vec3f(unk18);
            unk14->getPos(&pos, "TopN");
            float distance = 140.0f - (pos.m_z + move->m_z);
            if (isScaled) {
                float ratio = distance / 800.0f / 1.2f;
                move->m_x *= ratio;
                move->m_y *= ratio;
            } else {
                float ratio = distance / 800.0f;
                move->m_x *= ratio;
                move->m_y *= ratio;
            }
            move->m_z *= distance / 20.0f;
            Vec3fAdd(&pos, &pos, move);
        }
        unk14->setScale("rotN", &rot);
        if (pos.m_z < 47.18f && pos.m_z > -233.33f) {
            unk14->setPos(&pos, "TopN");
        }
    }
}

tyFigListFigure::~tyFigListFigure() {
    if (unk8 != NULL) {
        unk8->Destroy();
        unk8 = NULL;
    }
    if (unk14 != NULL) {
        delete unk14;
        unk14 = NULL;
    }
    unk38.cancelRequest();
    if (unk3C.ptr() != NULL) {
        gfHeapManager::free(unk3C.ptr());
        unk3C = nw4r::g3d::ResFile((void*)NULL);
    }
}

void tyFigListFigure::setModel() {
    MuObject* object;
    nw4r::g3d::ScnMdlSimple* sceneModel;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    unk3C = nw4r::g3d::ResFile(unk38.getBuffer());
    nw4r::g3d::ResFile::Init(&unk3C);
    unk38.release();
    unk14 = MuObject::create(&unk3C, 0x12, NULL, 0, Heaps::MenuInstance);
    nw4r::g3d::ScnMdl* mdl = unk14->m_scnMdl;
    mdl->m_calcWorldCallBack = (nw4r::g3d::ICalcWorldCallBack*)&unk40;
    object = unk14;
    unk40.m_rot.m_z = 0.0f;
    unk40.m_object = object;
    unk40.m_rot.m_y = 0.0f;
    unk40.m_rot.m_x = 0.0f;
    sceneModel = object->m_sceneModel;
    sceneModel->EnableScnMdlCallbackTiming(1);
    sceneModel->m_nodeIndex = object->getNodeID("rotN");
    u32 size;
    unk8 = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 1, mdl);
    unk8->PushBack(unk10->m_scnMdl, "pos00");
    unkC->PushBack(unk8, "pos00");
    Vec3f offset;
    Vec3f turn;
    Vec3f size2;
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    unk14->getPos(&pos, "transN");
    unk14->getRotate(&rot, "transN");
    unk14->getAnimScale(&scale, "transN");
    offset.set(unk30->unk28.m_x, unk30->unk28.m_y, unk30->unk28.m_z);
    Vec3fAdd(&pos, &pos, &offset);
    unk14->setPos(&pos, "transN");
    turn.set(0.0f, unk30->unk3C, 0.0f);
    Vec3fAdd(&rot, &rot, &turn);
    unk14->setScale("transN", &rot);
    size2.set(unk30->unk34, unk30->unk34, unk30->unk34);
    Vec3fMul(&scale, &scale, &size2);
    unk14->setObjScale(&scale);
    scale.m_z = scale.m_y = scale.m_x = unk30->unk38;
    unk10->setRotate("TopN", &scale);
    unk10->setAnimName(&lbl_2_data_130[0], false);
    unk10->setUpdateRateFlg(0.0f, 0x12);
}

extern "C" void fn_8003EA9C(Matrix* mtx, float angle);
extern "C" void fn_8003EBF4(Matrix* mtx, float angle);

// TODO: clean up, give variables real names
namespace jj_3EC8 {

class CallbackView : public gmPlayerInitData {
public:
    virtual void callback(int) = 0;
};

extern "C" void fn_2_308C(void*, void*, void*);

extern "C" int fn_2_3EC8(void* self) {
    char* p = (char*)self;
    int state = *(int*)(p + 0x34);

    if ((unsigned)(state - 4) <= 1u) {
        if (*(int*)(p + 0x38) == 0)
            return 0;
        if (!((gfFileIOHandle*)(p + 0x38))->isReady())
            return 0;
        if (((gfFileIOHandle*)(p + 0x38))->getBuffer() == 0) {
            ((gfFileIOHandle*)(p + 0x38))->readRequest(
                "/toy/fig/Doseisan.brres", (HeapType)0x2b, 0, 0);
            return 0;
        }

        unsigned val58 = *(unsigned*)(p + 0x58);
        if (*(unsigned*)(p + 0x54) == val58) {
            *(int*)(p + 0x5c) = val58;
            *(int*)(p + 0x34) = 0;
            ((tyFigListFigure*)self)->setModel();
            return 0;
        }

        gfHeapManager::free(
            ((gfFileIOHandle*)(p + 0x38))->getBuffer());
        ((gfFileIOHandle*)(p + 0x38))->release();
        *(int*)(p + 0x34) = 5;
        fn_2_308C(self, *(void**)(p + 0x30), *(void**)(p + 0x0c));
    }

    state = *(int*)(p + 0x34);
    if (state == 1) {
        int val = *(int*)(p + 0x60) + 1;
        *(int*)(p + 0x60) = val;
        if (val >= 4) {
            void* obj = *(void**)(p + 0x14);
            if (obj)
                ((CallbackView*)obj)->callback(1);

            *(void**)(p + 0x14) = 0;
            void* obj3c = *(void**)(p + 0x3c);
            if (obj3c) {
                gfHeapManager::free(obj3c);
                *(void**)(p + 0x3c) = 0;
            }
            *(int*)(p + 0x34) = 2;
            *(int*)(p + 0x64) = 0;
        }
        return 1;
    }

    if (state == 2) {
        int val = *(int*)(p + 0x64) + 1;
        *(int*)(p + 0x64) = val;
        if (val >= 4) {
            ((gfFileIOHandle*)(p + 0x38))->release();
            int saved = *(int*)(p + 0x54);
            char buf[0x40];
            char* ptr30 = *(char**)(p + 0x30);
            sprintf(buf, "/toy/fig/%s.brres", *(int*)(ptr30 + 8));
            *(int*)(p + 0x58) = saved;
            ((gfFileIOHandle*)(p + 0x38))->readRequest(
                buf, (HeapType)0x2b, 0, 0);
            *(int*)(p + 0x34) = 4;
        }
        return 1;
    }

    return state == 0;
}
}

void tyFigRotCallback::ExecCallbackA(nw4r::g3d::ChrAnmResult* result, nw4r::g3d::ResMdl mdl, nw4r::g3d::FuncObjCalcWorld* funcObj) {
    Matrix mtx;
    fn_8003EA9C(&mtx, 0.017453292f * m_rot.m_x);
    mtx.rotY(0.017453292f * m_rot.m_y);
    fn_8003EBF4(&mtx, 0.017453292f * m_rot.m_z);
    nw4r::math::MTX34 rotTrans;
    result->GetRotTrans(&rotTrans);
    nw4r::math::MTX34* out = &mtx;
    out->m[0][3] = rotTrans.m[0][3];
    out->m[1][3] = rotTrans.m[1][3];
    out->m[2][3] = rotTrans.m[2][3];
    result->SetRotTrans(out);
}

// TODO: clean up, give variables real names
namespace jj_4160 {
extern "C" void fn_2_4160(void) {}
}

// TODO: clean up, give variables real names
namespace jj_4164 {
extern "C" void fn_2_4164(void) {}
}

// TODO: clean up, give variables real names
namespace jj_4168 {
extern "C" void fn_2_4168(void) {}
}


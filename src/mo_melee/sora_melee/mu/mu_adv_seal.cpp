#define MT_VEC2F_IMPLICIT_ASSIGN
#define MU_ADV_SEAL_IMPL
#define MU_MENU_CONTROLLER_TRIVIAL_DTOR // the original has no copy of the destructor in this unit
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_ADD_FRESH_REGS 3 // The direct vector adds of muAdvSealWinMount::change_cur.
#define NW4R_G3D_RES_COMMON_NO_INIT // muAdvSealWinMount::change_cur declares its ResMdl objects before their first use.
#define SQ_ADVENTURE_IMPL // the save data with its sticker lists and bit sets
#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_set_rule.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <if/if_snap_save.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <mu/adv/mu_adv_seal_win_notice.h>
#include <mu/adv/mu_seal_figure_status.h>
#include <mu/menu.h>
#include <mu/mu_msg.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <mu/adv/mu_adv_seal.h>
#include <mu/adv/mu_adv_seal_tex_mgr.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/ut/ut_algorithm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <types.h>

// ecMgr::getMdl / getMdlAnim (main, unnamed): the scene model and the animation of an effect model
extern "C" nw4r::g3d::ScnMdlSimple* fn_800607C8(ecMgr* mgr, u32 handle);
extern "C" gfModelAnimation* fn_80060858(ecMgr* mgr, u32 handle);
// ecMgr (main, unnamed): replace a material texture of an effect model with a loaded one / one read from an archive
extern "C" void fn_80060A18(ecMgr* mgr, u32 handle, const char* matName, int unk, void** tex, int unk2);
extern "C" void fn_8006097C(ecMgr* mgr, u32 handle, const char* matName, const char* texName, nw4r::g3d::ResFile* arc, int unk);
// main, unnamed: the world matrix of a node of a model
extern "C" void fn_800613B8(Matrix* out, nw4r::g3d::ScnMdlSimple* mdl, u16 node, const Vec3f* scale, const Vec3f* rot, const Vec3f* pos);
// tySealListDataManager (main, unnamed): sort, narrow, store the counts, the destructor
extern "C" void fn_800ADD1C(tySealListDataManager* mgr, int kind, int skip);
extern "C" int fn_800AE200(tySealListDataManager* mgr, int kind, int unk);
extern "C" void fn_800AEC70(tySealListDataManager* mgr);
extern "C" void fn_800AD87C(tySealListDataManager* mgr, int flag);
// main, unnamed: makes a scene group / reads a resource file of an archive / GameGlobal: stores adventure save data
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int maxChildren);
extern "C" void* fn_800B03F0(gfArchive* arc, int index);
extern "C" void fn_8004EFA8(GameGlobal* game, void* data);
// ecMgr (main, unnamed): frees the effect resource of a group
extern "C" void fn_8005EB68(ecMgr* mgr, int resourceId);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* mdl, u32 node, const Matrix* mtx);
// The callback that moves the frame colour model with the fighter picture.
extern "C" void fn_27_2D56B4(nw4r::g3d::ScnMdl* mdl, void* work);

namespace {

inline void setScnObjHidden(nw4r::g3d::ScnMdlSimple* obj, u32 hidden) {
    obj->SetScnObjOption(1, hidden);
    obj->SetScnObjOption(6, hidden);
    obj->SetScnObjOption(7, hidden);
}

inline void setMuObjHidden(MuObject* muObj, u32 hidden) {
    nw4r::g3d::ScnMdlSimple* obj = muObj->m_scnMdl;
    if (obj != NULL) {
        setScnObjHidden(obj, hidden);
    }
}

// The buttons of the menu actions for the current controller (written by set_pad_type).
u32 s_buttonX = 0x400;
u32 s_buttonZ = 0x10;
u32 s_buttonL = 0x40;
u32 s_buttonR = 0x20;

MuAnimNameData s_lineAnim = { 0.0f, 30.0f, true, "MenSealLine_TopN__0", 0x10 };
MuAnimNameData s_cursorAnim = { 0.0f, 0.0f, false, "MenSealCursor_TopN__0", 1 };
MuAnimNameData s_charaAnim = { 0.0f, 0.0f, false, "MenAdvChrCd0001_TopN__0", 1 };

// The slot of each fighter in the save data.
const u8 s_charaToSave[] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0D,
    0x0E, 0x0E, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x19, 0x19,
    0x19, 0x19, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,
};
// The fighter of each slot of the save data.
const u8 s_saveToChara[] = {
    0x00, 0x01, 0x02, 0x03, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x10, 0x13,
    0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2A, 0x2B,
};
// The effects of the menu, for the normal menu and for the one of the sideways Wii Remote.
const int s_effects[2][29] = {
    {
        0x1340001, 0x1340002, 0x1340003, 0x1340004, 0x1340005, 0x1340006, 0x1340007, 0x1340008,
        0x1340009, 0x0, 0x134000A, 0x134000B, 0x134000C, 0x134000D, 0x134000E, 0x134000F,
        0x1340010, 0x1340011, 0x1340012, 0x1340013, 0x1340014, 0x1340015, 0x1340016, 0x1340017,
        0x0, 0x0, 0x1340018, 0x1340019, 0x134001A,
    },
    {
        0x1350001, 0x1350002, 0x1350003, 0x1350004, 0x0, 0x1350005, 0x1350006, 0x1350007,
        0x1350008, 0x1350009, 0x135000A, 0x135000B, 0x135000C, 0x135000D, 0x135000E, 0x135000F,
        0x1350010, 0x1350011, 0x1350012, 0x0, 0x0, 0x0, 0x0, 0x1350013,
        0x1350014, 0x1350015, 0x1350016, 0x1350017, 0x1350018,
    },
};

// "x", the arrows and the brackets (UTF-8)
const char s_textTimes[] = "\xC3\x97";
const char s_textUp[] = "\xE2\x86\x91";
const char s_textDown[] = "\xE2\x86\x93";
const char s_textOpen[] = "\xEF\xBC\x88";
const char s_textClose[] = "\xEF\xBC\x89";

muAdvSealTask* s_sealTask;
u8 s_isEnd;
u8 s_isPadSideways;

} // namespace

u32 s_unk8[3]; // HYPOTHESIS: no known function uses it, a stripped one probably did

namespace {

u32 s_sysPad; // HYPOTHESIS: the pressed buttons that were remapped and must be cleared

} // namespace

muAdvSealTask* muAdvSealTask::create(const muAdvSealTaskParam* param, gfArchive* arc) {
    muAdvSealTask* task = new (Heaps::MenuInstance) muAdvSealTask(arc);
    s_sealTask = task;
    task->m_padKind = param->m_padKind;
    if (param->m_padKind == 1) {
        fn_800B96E8(&task->m_controller, 0xF0);
    } else {
        fn_800B96E8(&task->m_controller, static_cast<u8>(g_GameGlobal->m_setRule->m_ctrlNamePlayerNo));
    }
    switch (task->m_padKind) {
    case 1:
        task->unk54 = 0x135;
        task->unk1AF24 = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 6);
        break;
    default:
        g_sndSystem->setBGMVol(true, 0.7f);
        task->unk54 = 0x134;
        break;
    }
    return task;
}

void muAdvSealTask::getResourcePackData(const char** ppath, u32* psize) {
    *ppath = "/menu2/sc_adv_seal.pac";
    *psize = 0x344000;
}

muAdvSealTask::muAdvSealTask(gfArchive* arc) : gfTask("muAdvSeal", Category_Menu, 0xF, 8, true), unk40(0), unk668(static_cast<void*>(NULL)), unk66C(static_cast<void*>(NULL)),
    unk670(static_cast<void*>(NULL)), unk674(static_cast<void*>(NULL)), unk678(static_cast<void*>(NULL)), unk67C(static_cast<void*>(NULL)) {
    unk1AF1C = static_cast<void*>(NULL);
    m_archive = arc;
    unk1AF18 = NULL;
    unk6A4 = 0;
    s_isEnd = false;
    unk6A5 = 0;
    m_resultState = 0;
    m_resultTimer = 0;
    unk45 = 1;
    unk140 = CameraController::getInstance();
    unk668 = static_cast<void*>(NULL);
    unk1AEDC = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 0x100);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::ScnObj*>(unk1AEDC)));
    muObjProcessTask* objTask = muObjProcessTask::create(Heaps::MenuInstance);
    unk680 = objTask;
    objTask->m_objs = m_models;
    objTask->m_count = 11;
    // BYTES: counted down; a plain loop up to 11 is unrolled.
    int num = 11;
    for (int i = 0; num-- != 0; i++) {
        m_models[i] = NULL;
    }
    m_modelPtr0 = &m_models[0];
    m_modelPtr1 = &m_models[8];
    m_modelPtr2 = &m_models[9];
    m_sealList = new (Heaps::MenuInstance) tySealListDataManager(true);
    unk50 = NULL;
    unk4C = NULL;
    unk1AF1C = static_cast<void*>(NULL);
    unk1AF20 = NULL;
    unk1AF24 = NULL;
    unk684 = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk684->allocMsgBuf(0x100, 1);
    unk688 = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk688->allocMsgBuf(0x100, 13);
    unk68C = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk68C->allocMsgBuf(0x100, 1);
    unk690 = MuMsg::create(3, Heaps::MenuInstance, Heaps::MenuResource);
    unk690->allocMsgBuf(0x100, 0x30);
    unk69C = NULL;
    unk698 = NULL;
    unk694 = NULL;
}

muAdvSealTask::~muAdvSealTask() {
    if (m_padKind != 1) {
        g_sndSystem->setBGMVol(true, 1.0f);
    }
    g_ecMgr->killEffectGroup(0x4000000, 0xFF000000, true, true, 0);
    fn_8005EB68(g_ecMgr, unk54);
    fn_8005EB68(g_ecMgr, 0x136);
    if (unk66C.IsValid()) {
        unk66C = static_cast<void*>(NULL);
    }
    if (unk670.IsValid()) {
        unk670 = static_cast<void*>(NULL);
    }
    if (unk674.IsValid()) {
        unk674 = static_cast<void*>(NULL);
    }
    if (unk678.IsValid()) {
        unk678 = static_cast<void*>(NULL);
    }
    if (unk67C.IsValid()) {
        unk67C = static_cast<void*>(NULL);
    }
    u32 i;
    gfSceneRoot* root = g_gfSceneRoot;
    for (i = 0; i < 11; i++) {
        if (m_models[i] != NULL) {
            root->remove(m_models[i]->m_scnMdl);
            if (m_models[i] != NULL) {
                delete m_models[i];
                m_models[i] = NULL;
            }
        }
    }
    unk680->exit();
    unk680 = NULL;
    unk1AEDC->Destroy();
    unk1AEDC = NULL;
    if (unk668.IsValid()) {
        g_gfSceneRoot->removeInfoCamResAnm();
    }
    if (unk684 != NULL) {
        delete unk684;
        unk684 = NULL;
    }
    if (unk688 != NULL) {
        delete unk688;
        unk688 = NULL;
    }
    if (unk68C != NULL) {
        delete unk68C;
        unk68C = NULL;
    }
    if (unk690 != NULL) {
        delete unk690;
        unk690 = NULL;
    }
    if (unk1AF18 != NULL) {
        unk1AF18->exit();
    }
    if (unk1AF24 != NULL) {
        unk1AF24->Destroy();
    }
    if (m_sealList != NULL) {
        fn_800AD87C(m_sealList, 1);
        m_sealList = NULL;
    }
}

bool muAdvSealTask::load_process() {
    int size;
    while (unk45 != 0) {
        switch (unk45) {
        case 1:
            if (m_sealList->isLoadFinish()) {
                if (m_padKind == 1) {
                    muMenu::loadMenuSound();
                    unk45++;
                } else {
                    unk45 += 2;
                }
            } else {
                return false;
            }
            break;
        case 2:
            if (muMenu::isLoadFinishMenuSound()) {
                unk45++;
            } else {
                return false;
            }
            break;
        case 3: {
            char* name;
            int index;
            unk50 = m_archive->getData(0, Data_Type_Misc, 0x28, &size, 0xFFFE);
            g_ecMgr->registResource("mu_notice", unk50, size, Heaps::MenuResource);
            if (unk54 == 0x134) {
                name = "mu_seal";
                index = 0x14;
            } else {
                index = 0x46;
                name = "mu_sldisplay";
            }
            unk4C = m_archive->getData(0, Data_Type_Misc, index, &size, 0xFFFE);
            g_ecMgr->registResource(name, unk4C, size, Heaps::MenuResource);
            unk668 = fn_800B03F0(m_archive, g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen == 0 ? 10 : 11);
            unk66C = fn_800B03F0(m_archive, 0x3C);
            unk670 = fn_800B03F0(m_archive, 0x1E);
            unk674 = fn_800B03F0(m_archive, 0x32);
            unk678 = fn_800B03F0(m_archive, 0x64);
            unk67C = fn_800B03F0(m_archive, 0x8C);
            unk1AF1C = fn_800B03F0(m_archive, 0x82);
            unk1AF20 = m_archive->getData(0, Data_Type_Misc, 0x5A, 0xFFFE);
            unk694 = m_archive->getData(0, Data_Type_Misc, 0x78, 0xFFFE);
            unk684->setMsgData(unk694);
            unk698 = m_archive->getData(0, Data_Type_Misc, 0x6E, 0xFFFE);
            unk688->setMsgData(unk698);
            unk69C = m_archive->getData(0, Data_Type_Misc, 0x50, 0xFFFE);
            unk690->setMsgData(unk69C);
            unk45++;
        }
        default:
            unk45 = 0;
            return true;
        }
        return false;
    }
    return true;
}

void muAdvSealTask::init_process() {
    // MATCH-ONLY: the comma expressions `(0, x)` and the locals declared up here only fix the register and stack order
    nw4r::g3d::ScnMdlSimple* obj;
    MuObject** objs;
    ecMgr* ec = g_ecMgr;
    nw4r::g3d::ResAnmScn anmScn(NULL);
    anmScn = unk668.GetResAnmScn(0);
    anmScn.Bind(anmScn);
    g_gfSceneRoot->setInfoCamResAnm(&anmScn);
    ec->pushsetCurrentGroup(0x4000000);
    ec->unk54 = unk1AEDC != NULL ? unk1AEDC : ec->unk4C;
    ec->setHeapInstance(Heaps::MenuInstance);

    m_effect1AF90 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][0]));
    ec->setMdlPriority(m_effect1AF90, 0x10);
    m_effect1AF94 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][1]));
    ec->setMdlPriority(m_effect1AF94, 0x11);
    ec->setMdlTexpat(m_effect1AF94, 0);
    unk684->attachScnMdlSimple(0, fn_800607C8(ec, m_effect1AF94), 0, 0.0625f);
    unk684->setAlignMode(0, MuMsg::Align_Left);
    unk684->setFontColor(0, 0x54, 0x74, 0x47, 0xFF);
    unk688->attachScnMdlSimple(0, fn_800607C8(ec, m_effect1AF94), 1, 0.046875f);
    unk688->setAlignMode(0, MuMsg::Align_Left);
    unk688->setFontColor(0, 0x5A, 0x5A, 0x5A, 0xFF);
    unk68C->attachScnMdlSimple(0, fn_800607C8(ec, m_effect1AF94), 2, 0.0625f);
    unk68C->setAlignMode(0, MuMsg::Align_Right);
    unk68C->setFontColor(0, 0x5A, 0x5A, 0x5A, 0xFF);
    unk690->attachScnMdlSimple(0x2F, fn_800607C8(ec, m_effect1AF94), 0, 0.0625f);
    unk690->setAlignMode(0x2F, MuMsg::Align_Left);
    unk690->setFontColor(0x2F, 0x54, 0x74, 0x47, 0xFF);
    m_infoAnmState = 0;

    m_effect1AF98 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][5]));
    ec->setMdlPriority(m_effect1AF98, 0x11);
    ec->setParent(m_effect1AF98, m_effect1AF94, "pos03", false);
    {
        obj = (0, fn_800607C8(ec, m_effect1AF98));
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
    }

    {
        const char* names[5] = { "pos10", "pos11", "pos12", "pos13", "pos14" };
        for (int i = 0; i < 5; i++) {
            m_effect1AFEC[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][28]));
            ec->setMdlPriority(m_effect1AFEC[i], 0x16 - i);
            ec->setParent(m_effect1AFEC[i], m_effect1AF94, names[i], false);
            {
                obj = (0, fn_800607C8(ec, m_effect1AFEC[i]));
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
        }
    }

    const char* nodeName = (0, "MenSealLine_TopN");
    for (int i = 0; i < 8; i++) {
        nw4r::g3d::ScnGroup* group = unk1AEDC;
        MuObject** objs = m_modelPtr0;
        objs[i] = MuObject::create(&unk66C, nodeName, 0x61, NULL, Heaps::MenuInstance);
        objs[i]->setAnimName(&s_lineAnim, false);
        group->Insert(group->sceneItemsCount, objs[i]->m_scnMdl);
        setMuObjHidden(objs[i], 1);
    }
    {
        const char* name = "MenSealCursor_TopN";
        nw4r::g3d::ScnGroup* group = unk1AEDC;
        objs = m_modelPtr1;
        objs[0] = MuObject::create(&unk66C, name, 0x78, NULL, Heaps::MenuInstance);
        objs[0]->setAnimName(&s_cursorAnim, false);
        group->Insert(group->sceneItemsCount, objs[0]->m_scnMdl);
        obj = (0, objs[0]->m_scnMdl);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
    }
    unk6A6 = false;

    if (m_padKind == 0) {
        {
            const char* name = "MenAdvChrCd0001_TopN";
        nw4r::g3d::ScnGroup* group = unk1AEDC;
            objs = m_modelPtr2;
            objs[0] = MuObject::create(&unk670, name, 0x74, NULL, Heaps::MenuInstance);
            objs[0]->setAnimName(&s_charaAnim, false);
            group->Insert(group->sceneItemsCount, objs[0]->m_scnMdl);
            obj = (0, objs[0]->m_scnMdl);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        obj = (0, m_modelPtr2[0]->m_scnMdl);
        if (obj != NULL) {
            setScnObjHidden(obj, 0);
        }
        {
            const char* name = "MenAdvChrCd0001_TopN";
        nw4r::g3d::ScnGroup* group = unk1AEDC;
            MuObject*& chara = m_modelPtr2[1];
            chara = MuObject::create(&unk670, name, 0x7A, NULL, Heaps::MenuInstance);
            chara->setAnimName(&s_charaAnim, false);
            group->Insert(group->sceneItemsCount, chara->m_scnMdl);
            obj = (0, chara->m_scnMdl);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFDC = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][23]));
        ec->setMdlPriority(m_effect1AFDC, 0x79);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFDC));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFA4 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][20]));
        ec->setMdlPriority(m_effect1AFA4, 0x79);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFA4));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        for (u32 i = 0; i < 12; i++) {
            m_effect1AFA8[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][21]));
            ec->setMdlPriority(m_effect1AFA8[i], 0x7B);
            nw4r::g3d::ScnMdlSimple* line = fn_800607C8(ec, m_effect1AFA8[i]);
            if (line != NULL) {
                setScnObjHidden(line, 1);
            }
            unk688->attachScnMdlSimple(i + 1, line, 0, 0.046875f);
            unk688->setAlignMode(i + 1, MuMsg::Align_Left);
            unk688->setFontColor(i + 1, 0, 0, 0, 0xFF);
            unk690->attachScnMdlSimple(i + 0x13, line, 1, 0.0625f);
            unk690->setAlignMode(i + 0x13, MuMsg::Align_Right);
            unk690->attachScnMdlSimple(i + 0x1F, line, 2, 0.0625f);
            unk690->setAlignMode(i + 0x1F, MuMsg::Align_Left);
        }
        m_effect1AFD8 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][22]));
        ec->setMdlPriority(m_effect1AFD8, 0x7A);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFD8));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFE8 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][4]));
        ec->setMdlPriority(m_effect1AFE8, 0x7B);
        ec->setParent(m_effect1AFE8, m_effect1AFDC, "pos02", false);
        ec->setMdlTexpat(m_effect1AFE8, 0);
        ec->setMdlCalcMtx(m_effect1AFE8, fn_27_2D56B4, m_modelPtr2[1]->m_scnMdl);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFE8));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFE0 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][26]));
        ec->setMdlPriority(m_effect1AFE0, 0x79);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFE0));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFE4 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][27]));
        ec->setMdlPriority(m_effect1AFE4, 0x79);
        ec->setParent(m_effect1AFE4, m_effect1AFE0, "pos00", false);
        ec->setMdlEnableUpdate(m_effect1AFE4, false, 2);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFE4));
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_effect1AFA0 = 0;
    } else {
        m_effect1AFDC = 0;
        m_effect1AFA4 = 0;
        for (u32 i = 0; i < 12; i++) {
            // MATCH-ONLY: a one-pass loop; it gives the original's unrolling
            for (int j = 0; j < 1; j++) {
                m_effect1AFA8[i] = 0;
            }
        }
        m_effect1AFD8 = 0;
        m_effect1AFE8 = 0;
        m_effect1AFE0 = 0;
        m_effect1AFE4 = 0;
        m_effect1AFA0 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][9]));
        ec->setMdlPriority(m_effect1AFA0, 0x12);
        ec->setParent(m_effect1AFA0, m_effect1AF94, "pos06", false);
        ec->setMdlTexpat(m_effect1AFA0, 0);
        ec->setMdlEnableUpdate(m_effect1AFA0, false, 1);
        {
            obj = (0, fn_800607C8(ec, m_effect1AFA0));
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
        }
    }
    m_effect1AF9C = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][6]));
    ec->setMdlPriority(m_effect1AF9C, 0x62);
    ec->setParent(m_effect1AF9C, m_effect1AF94, "pos05", false);
    ec->setMdlEnableUpdate(m_effect1AF9C, false, 0x12);
    ec->setMdlFrame(m_effect1AF9C, 0.0f, 2);
    ec->setMdlFrame(m_effect1AF9C, 0.0f, 0x10);
    ec->setMdlTexpat(m_effect1AF9C, 0);
    {
        obj = (0, fn_800607C8(ec, m_effect1AF9C));
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
    }

    m_notice.init(0x79, unk690, 0x2B);
    m_winList.init(unk690);
    m_winMount.init();
    ec->unk54 = ec->unk4C;
    ec->setHeapInstance(Heaps::HeapType(0xFF));
    ec->popCurrentGroup();
    unk6D4 = 0;
    g_gfApplication->unkD0.endKeepScreen();
}

void muAdvSealTask::processDefault() {
    // MATCH-ONLY: declared up here for the register order
    u32 valueMsg;
    u32 diffMsg;
    int row;
    int num;
    u16 padMask;
    gfPadStatus* curPad;
    ecMgr* ec;
    u32 repeat = 0;
    u32 trigger = 0;
    u32 held = 0;
    if (unk45 != 0) {
        if (!load_process()) {
            return;
        }
        if (m_padKind == 1) {
            g_sndSystem->playBGM(0x270C, 0, true);
            lbl_805A01D8->m_category = 45;
        }
        init_process();
        g_gfApplication->unkD0.endKeepScreen();
    }
    if (s_isEnd != 0) {
        if (static_cast<int>(unk40) != 1 && m_texMgr.update(true)) {
            unk40 = 1;
            g_gfApplication->unkD0.startKeepScreen();
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        }
        return;
    }
    fn_800B9984(&m_controller);
    if (m_winMount.m_isFinish) {
        m_pad.init();
    } else {
        repeat = m_controller.m_trigger;
        trigger = m_controller.m_pressed;
        held = m_controller.m_held;
        if (m_padKind == 1) {
            gfPadStatus pads[8];
            curPad = pads;
            int num = 0;
            padMask = g_gfPadSystem->m_gamePadMask;
            u8 bit = 1;
            for (int i = 0; i < 8; i++) {
                if (padMask & bit) {
                    g_gfPadSystem->getSysPadStatus(i, curPad);
                    set_pad_type(curPad);
                    // MATCH-ONLY: the references and the comma expressions `(0, x)` in this function fix the register order
                    u32 const& z = static_cast<u32>(s_buttonZ);
                    u32 const& x = static_cast<u32>(s_buttonX);
                    u32 mask = (s_buttonR | z) | (s_buttonL | x);
                    u32 repeatOn = curPad->m_buttonsPressedThisFrame2.bits & mask;
                    u32 triggerOn = curPad->m_buttonsPressedThisFrame.bits & mask;
                    u32 heldOn = curPad->m_buttonsCurrentFrame2.bits & mask;
                    if (x != 0x400) {
                        s_sysPad |= 0x400;
                    }
                    if (z != 0x10) {
                        s_sysPad |= 0x10;
                    }
                    if (s_buttonL != 0x40) {
                        s_sysPad |= 0x40;
                    }
                    if (s_buttonR != 0x20) {
                        s_sysPad |= 0x20;
                    }
                    u32 keep = ~s_sysPad;
                    curPad->m_buttonsPressedThisFrame2.bits &= keep;
                    curPad->m_buttonsPressedThisFrame.bits &= keep;
                    curPad->m_buttonsCurrentFrame2.bits &= keep;
                    if (repeatOn & s_buttonX) {
                        curPad->m_buttonsPressedThisFrame2.bits |= 0x400;
                    }
                    if (repeatOn & s_buttonZ) {
                        curPad->m_buttonsPressedThisFrame2.bits |= 0x10;
                    }
                    if (repeatOn & s_buttonL) {
                        curPad->m_buttonsPressedThisFrame2.bits |= 0x40;
                    }
                    if (repeatOn & s_buttonR) {
                        curPad->m_buttonsPressedThisFrame2.bits |= 0x20;
                    }
                    if (triggerOn & s_buttonX) {
                        curPad->m_buttonsPressedThisFrame.bits |= 0x400;
                    }
                    if (triggerOn & s_buttonZ) {
                        curPad->m_buttonsPressedThisFrame.bits |= 0x10;
                    }
                    if (triggerOn & s_buttonL) {
                        curPad->m_buttonsPressedThisFrame.bits |= 0x40;
                    }
                    if (triggerOn & s_buttonR) {
                        curPad->m_buttonsPressedThisFrame.bits |= 0x20;
                    }
                    if (heldOn & s_buttonX) {
                        curPad->m_buttonsCurrentFrame2.bits |= 0x400;
                    }
                    if (heldOn & s_buttonZ) {
                        curPad->m_buttonsCurrentFrame2.bits |= 0x10;
                    }
                    if (heldOn & s_buttonL) {
                        curPad->m_buttonsCurrentFrame2.bits |= 0x40;
                    }
                    if (heldOn & s_buttonR) {
                        curPad->m_buttonsCurrentFrame2.bits |= 0x20;
                    }
                    curPad++;
                    num++;
                }
                bit <<= 1;
            }
            gfPadSystem::merge(pads, num, &m_pad);
            repeat &= ~0x470;
            repeat |= m_pad.m_buttonsPressedThisFrame2.bits & 0x470;
            trigger &= ~0x470;
            trigger |= m_pad.m_buttonsPressedThisFrame.bits & 0x470;
            held &= ~0x470;
            held |= m_pad.m_buttonsCurrentFrame2.bits & 0x470;
            s_isPadSideways = false;
            s_buttonX = 0x400;
            s_buttonZ = 0x10;
            s_buttonL = 0x40;
            s_buttonR = 0x20;
        } else {
            if (g_GameGlobal->m_setRule->m_ctrlNamePlayerNo >= 0) {
                g_gfPadSystem->getSysPadStatus(g_GameGlobal->m_setRule->m_ctrlNamePlayerNo, &m_pad);
            } else {
                m_pad.init();
            }
            set_pad_type(&m_pad);
            if (s_isPadSideways) {
                u32 mask = ~(m_pad.m_buttonsCurrentFrame2.bits & 0xF);
                repeat &= mask;
                trigger &= mask;
                held &= mask;
                if (m_pad.m_buttonsPressedThisFrame2.bits & 1) {
                    m_pad.m_buttonsPressedThisFrame2.bits |= s_buttonL;
                    repeat |= s_buttonL;
                }
                if (m_pad.m_buttonsCurrentFrame2.bits & 1) {
                    m_pad.m_buttonsCurrentFrame2.bits |= s_buttonL;
                    held |= s_buttonL;
                }
                if (m_pad.m_buttonsPressedThisFrame.bits & 1) {
                    m_pad.m_buttonsPressedThisFrame.bits |= s_buttonL;
                    trigger |= s_buttonL;
                }
                if (m_pad.m_buttonsPressedThisFrame2.bits & 2) {
                    m_pad.m_buttonsPressedThisFrame2.bits |= s_buttonR;
                    repeat |= s_buttonR;
                }
                if (m_pad.m_buttonsCurrentFrame2.bits & 2) {
                    m_pad.m_buttonsCurrentFrame2.bits |= s_buttonR;
                    held |= s_buttonR;
                }
                if (m_pad.m_buttonsPressedThisFrame.bits & 2) {
                    m_pad.m_buttonsPressedThisFrame.bits |= s_buttonR;
                    trigger |= s_buttonR;
                }
            }
        }
        if (m_winMount.m_peelCount > 0) {
            u32 mask = ~((s_buttonL | 0x300) | (s_buttonR | 0x1000));
            m_pad.m_buttonsCurrentFrame2.bits &= mask;
            repeat &= mask;
            trigger &= mask;
            held &= mask;
            m_pad.m_buttonsPressedThisFrame.bits &= ~((s_buttonL | 0x300) | (s_buttonR | 0x1000));
        }
    }
    g_gfSceneRoot->unk44->UpdateFrame();
    if (m_winMount.m_peelCount > 0) {
        m_winMount.peel_update();
    }
    if (m_winMount.m_isFinish == true && m_winMount.m_peelCount == 0) {
        bool isEnd = true;
        if (static_cast<s8>(m_resultTimer) > 0) {
            gfModelAnimation* anim = fn_80060858(g_ecMgr, m_effect1AFDC);
            if (anim != NULL) {
                nw4r::g3d::AnmObjChrRes* chr = anim->m_anmObjChrRes;
                u16 length = (0, chr->m_anmChrFile.ptr()->m_animLength); // MATCH-ONLY: read before the GetFrame call
                if (chr->GetFrame() < length) {
                    isEnd = false;
                    m_resultTimer--;
                }
            }
        }
        if (isEnd) {
            s_isEnd = true;
        }
    }
    if (m_resultState > 0) {
        ec = g_ecMgr;
        switch (m_resultState) {
        case 3: {
            bool isDone;
            IfSnapSaveTask* saveTask = unk1AF18;
            if (saveTask->getState() != 0) {
                saveTask->exit();
                unk1AF18 = NULL;
                g_gfSceneRoot->remove(static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::ScnObj*>(unk1AF24)));
                isDone = true;
            } else {
                g_gfSceneRoot->layerUpdateFrame(gfSceneRoot::Layer_Info);
                isDone = false;
            }
            if (isDone) {
                end_result();
            }
            break;
        }
        default:
            if (unk1AF2A < 0x10) {
                switch (unk1AF2A) {
                case 0: {
                    m_winMount.m_figures[50] = m_winMount.m_figures[m_winMount.m_curFigure];
                    int count = 0;
                    for (int i = 0; i < 96; i++) {
                        const muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                        bool isShown;
                        if (static_cast<int>(figure->m_eff[i]) != 0 || static_cast<int>(figure->m_savedEff[i]) != 0) {
                            if (figure->m_eff[i] == 0.0f) {
                                bool isOther;
                                switch (i) {
                                case 0x25: case 0x26: case 0x27:
                                case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                                case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                                case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                                case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                    isOther = false;
                                    break;
                                default:
                                    isOther = true;
                                    break;
                                }
                                if (!isOther) {
                                    goto hidden0;
                                }
                            }
                            isShown = true;
                        } else {
                        hidden0:
                            isShown = false;
                        }
                        if (isShown) {
                            count++;
                        }
                    }
                    unk1AF3C.init(count, 8, 1, false);
                    unk1AF3C.setBarMode(true, true);
                    if (m_winList.m_numOrder <= 0) {
                        unk1AF30 = 0;
                        unk1AF38 = 0;
                        unk1AF2A = 0x10;
                        return;
                    }
                    unk1AF30 = 0x50;
                    unk1AF38 = m_winList.m_numOrder * randf() * randf();
                    unk1AF2D = 0;
                    unk1AF2C = 0;
                    unk1AF2A++;
                }
                case 1:
                    while (true) {
                        while (unk1AF38 < m_winList.m_numOrder) {
                            unk1AF30--;
                            if (unk1AF30 <= 0) {
                                unk1AF2A = 0x10;
                                return;
                            }
                            muAdvSealWinList::Item* item = m_winList.m_order[unk1AF38];
                            if (item->m_count > 0) {
                                const muAdvSealRecord* rec = item->m_data;
                                if (m_winMount.m_figures[m_winMount.m_curFigure].m_eff[rec->m_effKind] <= 0.0f) {
                                    if (m_winMount.paste_start(rec->m_id, true)) {
                                        m_winMount.enter();
                                        break;
                                    }
                                } else if (unk1AF2D == 0) {
                                    unk1AF30++;
                                }
                            }
                            float step = randf();
                            step = 5.0f * (step * step);
                            if (step < 1.0f) {
                                step = 1.0f;
                            }
                            unk1AF38 += static_cast<int>(step);
                            unk1AF38++;
                        }
                        if (unk1AF38 < m_winList.m_numOrder) {
                            break;
                        }
                        unk1AF38 = 0;
                        unk1AF2D = 1;
                    }
                    unk1AF34 = m_winMount.m_figures[m_winMount.m_curFigure].m_num;
                    unk1AF2A++;
                case 2: {
                    if (trigger & 0x300) {
                        unk1AF2C = 1;
                    }
                    int count = 0x20;
                    u32 window = 1;
                    do {
                        m_winMount.update(repeat, trigger, &m_pad, 1, &window);
                        if (window != 1) {
                            break;
                        }
                        count--;
                    } while (count >= 0);
                    if (count >= 0) {
                        if (unk1AF2C != 0) {
                            unk1AF2A = 3;
                        } else {
                            unk1AF2A = 1;
                            unk1AF38++;
                        }
                    }
                    break;
                }
                case 3:
                    unk1AF2A = 0x10;
                    break;
                }
            }
            if (unk1AF2A <= 0x10) {
                int count = 0;
                for (int i = 0; i < 96; i++) {
                    const muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                    bool isShown;
                    if (static_cast<int>(figure->m_eff[i]) != 0 || static_cast<int>(figure->m_savedEff[i]) != 0) {
                        if (figure->m_eff[i] == 0.0f) {
                            bool isOther;
                            switch (i) {
                            case 0x25: case 0x26: case 0x27:
                            case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                            case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                            case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                            case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                isOther = false;
                                break;
                            default:
                                isOther = true;
                                break;
                            }
                            if (!isOther) {
                                goto hidden1;
                            }
                        }
                        isShown = true;
                    } else {
                    hidden1:
                        isShown = false;
                    }
                    if (isShown) {
                        count++;
                    }
                }
                unk1AF3C.setMax(count);
                unk1AF3C.setBarMode(true, true);
                if (unk1AF3C.m_max > unk1AF3C.m_dispRows) {
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE0);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 0);
                        }
                    }
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE4);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 0);
                        }
                    }
                } else {
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE0);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 1);
                        }
                    }
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE4);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 1);
                        }
                    }
                }
                if (unk1AF2A == 0x10) {
                    if (m_resultState == 2) {
                        ec->setMdlFrame(m_effect1AFA4, unk1AF29, 0x10);
                    }
                    unk1AF2A++;
                }
            }
            unk1AF3C.input(repeat, trigger, m_pad.m_subStickY);
            if (unk1AF2A > 0x10) {
                s8 select = unk1AF29;
                if (m_resultState == 2) {
                    u32 window = 0;
                    m_winMount.update(repeat, trigger, &m_pad, 0, &window);
                }
                if (trigger & 1) {
                    select = 0;
                } else if (trigger & 2) {
                    select = 1;
                } else if ((trigger & (s_buttonL | s_buttonR)) && m_resultState == 1) {
                    if (unk6A6 != 0) {
                        m_winMount.m_curIdx = m_winMount.change_player_no((trigger & s_buttonL) ? -1 : 1);
                    } else {
                        m_winMount.change_player_no((trigger & s_buttonL) ? -1 : 1);
                        g_sndSystem->playSE(static_cast<SndID>(0x204D), -1, 0, 0, -1);
                    }
                    int count = 0;
                    for (int i = 0; i < 96; i++) {
                        const muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                        bool isShown;
                        if (static_cast<int>(figure->m_eff[i]) != 0 || static_cast<int>(figure->m_savedEff[i]) != 0) {
                            if (figure->m_eff[i] == 0.0f) {
                                bool isOther;
                                switch (i) {
                                case 0x25: case 0x26: case 0x27:
                                case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                                case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                                case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                                case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                    isOther = false;
                                    break;
                                default:
                                    isOther = true;
                                    break;
                                }
                                if (!isOther) {
                                    goto hidden2;
                                }
                            }
                            isShown = true;
                        } else {
                        hidden2:
                            isShown = false;
                        }
                        if (isShown) {
                            count++;
                        }
                    }
                    unk1AF3C.init(count, 8, 1, false);
                    unk1AF3C.setBarMode(true, true);
                    if (unk1AF3C.m_max > unk1AF3C.m_dispRows) {
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE0);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 0);
                            }
                        }
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE4);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 0);
                            }
                        }
                    } else {
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE0);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 1);
                            }
                        }
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE4);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 1);
                            }
                        }
                    }
                }
                if (unk1AF29 != select) {
                    g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                    unk1AF29 = select;
                    if (m_resultState == 1) {
                        ec->setMdlFrame(m_effect1AFDC, select, 0x10);
                    } else {
                        ec->setMdlFrame(m_effect1AFA4, select, 0x10);
                    }
                }
                if (m_resultState == 1) {
                    if (trigger & 0x100) {
                        if (unk1AF29 == 0) {
                            write_savedata();
                            m_winMount.finish_start();
                            end_result();
                            g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
                        } else {
                            end_result();
                            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                        }
                    } else if (trigger & 0x200) {
                        end_result();
                        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                    }
                } else if (trigger & 0x100) {
                    if (unk1AF29 == 0) {
                        end_result();
                        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                    } else {
                        if (m_winMount.m_figures[50].m_num != m_winMount.m_figures[m_winMount.m_curFigure].m_num) {
                            int i[1]; // MATCH-ONLY: a one-element array gives the counter the original's register
                            for (i[0] = 0; i[0] < 64; i[0]++) {
                                muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                                muSealFigureStatus::Entry* entry = i[0] < 0 ? NULL : &figure->m_entries[i[0]];
                                const muAdvSealRecord* rec = entry->m_seal;
                                if (rec != NULL) {
                                    muSealFigureStatus::Entry* saved = i[0] < 0 ? NULL : &m_winMount.m_figures[50].m_entries[i[0]];
                                    if (saved->m_seal == NULL) {
                                        s_sealTask->m_winList.add_seal_num(rec->m_id, 1);
                                    }
                                }
                            }
                            m_winMount.m_figures[m_winMount.m_curFigure] = m_winMount.m_figures[50];
                            m_winMount.redraw_seal();
                        }
                        ec->setMdlFrame(m_effect1AFA4, 2.0f, 0x10);
                        for (u32 i = 0; i < 12; i++) {
                            {
                                nw4r::g3d::ScnMdlSimple* obj = (0, fn_800607C8(ec, m_effect1AFA8[i])); // MATCH-ONLY: comma expression, register order
                                if (obj != NULL) {
                                    setScnObjHidden(obj, 1);
                                }
                            }
                        }
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE0);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 1);
                            }
                        }
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect1AFE4);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 1);
                            }
                        }
                        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                        unk1AF2A = 0;
                    }
                } else if (trigger & 0x200) {
                    if (m_winMount.m_figures[50].m_num != m_winMount.m_figures[m_winMount.m_curFigure].m_num) {
                        int i[1]; // MATCH-ONLY: a one-element array gives the counter the original's register
                        for (i[0] = 0; i[0] < 64; i[0]++) {
                            muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                            muSealFigureStatus::Entry* entry = i[0] < 0 ? NULL : &figure->m_entries[i[0]];
                            const muAdvSealRecord* rec = entry->m_seal;
                            if (rec != NULL) {
                                muSealFigureStatus::Entry* saved = i[0] < 0 ? NULL : &m_winMount.m_figures[50].m_entries[i[0]];
                                if (saved->m_seal == NULL) {
                                    s_sealTask->m_winList.add_seal_num(rec->m_id, 1);
                                }
                            }
                        }
                        m_winMount.m_figures[m_winMount.m_curFigure] = m_winMount.m_figures[50];
                        m_winMount.redraw_seal();
                    }
                    end_result();
                    g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                }
            }
            if (m_resultState > 0) {
                unk1AF3C.update();
                if (unk1AF3C.m_flags & 0xC) {
                    float scroll = unk1AF3C.m_scrollPos.y;
                    int first = static_cast<int>(static_cast<float>(floor(scroll))) - 1;
                    int odd = first & 1;
                    num = unk1AF3C.m_max;
                    float offset = first - scroll;
                    int idx = 0;
                    muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                    for (u32 i = 0; i < 12; i++) {
                        {
                            nw4r::g3d::ScnMdlSimple* obj = (0, fn_800607C8(ec, m_effect1AFA8[i])); // MATCH-ONLY: comma expression, register order
                            if (obj != NULL) {
                                setScnObjHidden(obj, 1);
                            }
                        }
                    }
                    for (int i = 0; i < first; i++) {
                        for (; idx < 95; idx++) {
                            bool isShown;
                            if (static_cast<int>(figure->m_eff[idx]) != 0 || static_cast<int>(figure->m_savedEff[idx]) != 0) {
                                if (figure->m_eff[idx] == 0.0f) {
                                    bool isOther;
                                    switch (idx) {
                                    case 0x25: case 0x26: case 0x27:
                                    case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                                    case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                                    case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                                    case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                        isOther = false;
                                        break;
                                    default:
                                        isOther = true;
                                        break;
                                    }
                                    if (!isOther) {
                                        goto hidden3;
                                    }
                                }
                                isShown = true;
                            } else {
                            hidden3:
                                isShown = false;
                            }
                            if (isShown) {
                                break;
                            }
                        }
                        if (idx < 95) {
                            idx++;
                        }
                    }
                    for (row = 0; row < 11; row++) {
                        if (row + first >= 0) {
                            if (row + first >= num) {
                                break;
                            }
                            for (; idx < 95; idx++) {
                                bool isShown;
                                if (static_cast<int>(figure->m_eff[idx]) != 0 || static_cast<int>(figure->m_savedEff[idx]) != 0) {
                                    if (figure->m_eff[idx] == 0.0f) {
                                        bool isOther;
                                        switch (idx) {
                                        case 0x25: case 0x26: case 0x27:
                                        case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                                        case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                                        case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                                        case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                            isOther = false;
                                            break;
                                        default:
                                            isOther = true;
                                            break;
                                        }
                                        if (!isOther) {
                                            goto hidden4;
                                        }
                                    }
                                    isShown = true;
                                } else {
                                hidden4:
                                    isShown = false;
                                }
                                if (isShown) {
                                    break;
                                }
                            }
                            Vec3f pos(0.0f, -2.9f * (row + offset), 0.0f);
                            ec->setPos(m_effect1AFA8[row + odd], &pos);
                            int line = row + odd;
                            unk688->printIndex(line + 1, idx);
                            bool isOther;
                            switch (idx) {
                            case 0x25: case 0x26: case 0x27:
                            case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                            case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                            case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                            case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                                isOther = false;
                                break;
                            default:
                                isOther = true;
                                break;
                            }
                            if (isOther) {
                                float eff = figure->m_eff[idx];
                                float savedEff = figure->m_savedEff[idx];
                                int value = static_cast<int>(eff);
                                int saved = static_cast<int>(savedEff);
                                if (value > saved) {
                                    valueMsg = line + 0x13;
                                    unk690->setFontColor(valueMsg, 0, 0x6A, 0xB4, 0xFF);
                                    diffMsg = line + 0x1F;
                                    unk690->setFontColor(diffMsg, 0, 0x6A, 0xB4, 0xFF);
                                } else {
                                    valueMsg = line + 0x13;
                                    unk690->setFontColor(valueMsg, 0xC6, 0, 0, 0xFF);
                                    diffMsg = line + 0x1F;
                                    unk690->setFontColor(diffMsg, 0xC6, 0, 0, 0xFF);
                                }
                                unk690->printf(valueMsg, "%d", value);
                                if (value == saved) {
                                    unk690->printf(diffMsg, "%s%d%s", s_textOpen, 0, s_textClose);
                                } else {
                                    unk690->printf(diffMsg, "%s%d%s%s", s_textOpen, (value - saved < 0 ? -(value - saved) : value - saved), value > saved ? s_textUp : s_textDown, s_textClose);
                                }
                            } else {
                                unk690->printf(line + 0x13, "");
                                unk690->printf(line + 0x1F, "");
                            }
                            {
                                nw4r::g3d::ScnMdlSimple* obj = (0, fn_800607C8(ec, m_effect1AFA8[row + odd])); // MATCH-ONLY: comma expression, register order
                                if (obj != NULL) {
                                    setScnObjHidden(obj, 0);
                                }
                            }
                            if (idx < 95) {
                                idx++;
                            }
                        }
                    }
                    int rows = (0, unk1AF3C.m_dispRows); // MATCH-ONLY: comma expression, register order
                    if (num > rows) {
                        nw4r::g3d::ResMdl mdl(fn_800607C8(ec, m_effect1AFE4)->m_resMdl);
                        nw4r::g3d::ResNode node(NULL);
                        float size = 26.0f * rows / num;
                        if (size < 2.0f) {
                            size = 2.0f;
                        }
                        node = mdl.GetResNode("upN");
                        Vec3f up(0.0f, (size - 26.0f) * scroll / (num - rows), 0.0f);
                        node.SetTranslate(up.m_x, up.m_y, up.m_z);
                        node = mdl.GetResNode("downN");
                        Vec3f down(0.0f, -size, 0.0f);
                        node.SetTranslate(down.m_x, down.m_y, down.m_z);
                    }
                    unk1AF3C.m_flags &= ~0xC;
                }
            }
            break;
        }
    } else if (unk6A5 != 0) {
        switch (m_notice.input(repeat, trigger)) {
        case 1:
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            s_isEnd = true;
            break;
        case 0:
            break;
        default:
            unk6A5 = 0;
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            break;
        }
    } else {
        u32 window = unk6D4;
        m_winList.update(repeat, trigger, held, &m_pad, unk6D4 == 0, &window, unk690);
        m_winMount.update(repeat, trigger, &m_pad, unk6D4 == 1, &window);
        if (unk6D4 != window) {
            if (unk6D4 == 1 && window == 0) {
                if (trigger & s_buttonZ) {
                    g_sndSystem->playSE(static_cast<SndID>(0x23), -1, 0, 0, -1);
                }
            } else {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            switch (static_cast<int>(unk6D4)) {
            case 0:
                m_winList.leave();
                break;
            case 1:
                m_winMount.m_curIdx = -1;
                break;
            }
            switch (static_cast<int>(window)) {
            case 0:
                m_winList.change_tag(m_winList.unk3CCC);
                break;
            case 1:
                m_winMount.enter();
                break;
            }
            unk6D4 = window;
        }
    }
    m_notice.update();
    m_texMgr.update(false);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(g_GameGlobal->m_setRule->m_ctrlNamePlayerNo, &pad);
    fn_27_2CAAA4(&pad);
}

void muAdvSealTask::write_savedata() {
    void* buffer = gfHeapManager::calloc(static_cast<Heaps::HeapType>(0xC), GameGlobal::getAdventureSaveDataSize());
    if (buffer != NULL) {
        g_GameGlobal->getAdventureSaveData(buffer);
        gmAdvData* data = static_cast<gmAdvData*>(static_cast<void*>(static_cast<u8*>(buffer) + static_cast<u32*>(buffer)[1]));
        muSealFigureWork* figure = m_winMount.m_figures;
        for (int i = 0; i < m_winMount.m_numFigures; i++, figure++) {
            int chara = figure->m_chara - 1;
            int no;
            if (chara < 0 || chara > 0x2B) {
                no = 0x23;
            } else {
                no = s_charaToSave[chara];
            }
            __typeof__(data->unk6F8[0][0])* out = data->unk6F8[no];
            int j;
            for (j = 0; j < 40; j++, out++) {
                muSealFigureStatus::Entry* entry = figure->enumSeal(j);
                if (entry == NULL) {
                    break;
                }
                out->unk0 = entry->m_seal->m_id;
                out->m_x = entry->m_pos.m_x;
                out->m_y = entry->m_pos.m_y;
            }
            for (; j < 40; j++, out++) {
                out->unk0 = 0;
                out->m_x = out->m_y = 0.0f;
            }
        }
        fn_8004EFA8(g_GameGlobal, buffer);
        if (buffer != NULL) {
            gfHeapManager::free(buffer);
        }
    }
    fn_800ADD1C(m_sealList, 0, 1);
    muAdvSealWinList::Item* item = m_winList.m_items;
    for (int i = 0; i < m_winList.m_numItems; i++, item++) {
        int count = item->m_count;
        int saved = item->m_savedCount;
        if (count != saved) {
            if (count > saved) {
                for (int j = count - saved; j > 0; j--) {
                    m_sealList->unk14[m_sealList->unk7E4[i]]++;
                }
            } else {
                for (int j = saved - count; j > 0; j--) {
                    if (m_sealList->unk14[m_sealList->unk7E4[i]] != 0) {
                        m_sealList->unk14[m_sealList->unk7E4[i]]--;
                    }
                }
            }
        }
    }
    fn_800AEC70(m_sealList);
}

void muAdvSealTask::set_info(const muAdvSealRecord* rec, int num) {
    // MATCH-ONLY: the comma expressions `(0, x)` and the locals declared up here only fix the register and stack order
    ecMgr* ec = g_ecMgr;
    int i;
    if (rec != NULL) {
        if (s_sealTask->m_winMount.unk16780 >= 0) {
            num++;
        }
        s_sealTask->unk684->printIndex(0, rec->m_nameLine, NULL);
        if (rec->m_effMin < 0.5f) {
            s_sealTask->unk688->printIndex(0, rec->m_effKind, NULL);
        } else {
            char text[0x400];
            char value[0x20];
            int length;
            const char* const msg = s_sealTask->unk688->getMsgData(rec->m_effKind, &length);
            if (static_cast<u32>(length) > 0x3FF) {
                length = 0x3FF;
            }
            memcpy(text, msg, length);
            int pos = (0, length);
            sprintf(value, "%d", static_cast<int>(rec->m_effValue));
            length = strlen(value);
            if (static_cast<u32>(pos + length) > 0x3FF) {
                length = 0x3FF - pos;
            }
            memcpy(text + pos, value, length);
            s_sealTask->unk688->printData(0, text, pos + length);
        }
        if (rec->m_isReusable == 0) {
            s_sealTask->unk68C->printf(0, "%d", num);
        } else {
            s_sealTask->unk68C->printf(0, "");
        }
        ec->setMdlTexpat(s_sealTask->m_effect1AF94, 0);
        s_sealTask->unk690->printf(0x2F, "");
        int count = s_sealTask->m_sealList->getPutCharaNum(rec->m_key.m_id);
        int shown = 0;
        if (count > 5) {
            count = 0;
        }
        for (i = 0; i < count; i++) {
            int chara = s_sealTask->m_sealList->getPutCharaNo(rec->m_key.m_id, i);
            if (muMenu::isCharUsable(muMenu::exchangeGmCharacterKindToMuCharKind(chara))) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AFEC[shown]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 0);
                    }
                }
                {
                    char name[0x40];
                    u32 effect = (0, s_sealTask->m_effect1AFEC[shown]);
                    nw4r::g3d::ResFile* arc = &s_sealTask->unk67C;
                    u32 no;
                    if (chara == 0x1D) {
                        no = 0x10F;
                    } else {
                        no = static_cast<u32>(static_cast<float>(muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(chara)) * 10 + 1));
                    }
                    sprintf(name, "InfStc.%03d", no);
                    fn_8006097C(g_ecMgr, effect, "face_mat", name, arc, 0);
                }
                shown++;
            }
        }
        for (; shown < 5; shown++) {
     nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AFEC[shown]);
     if (obj != NULL) {
         setScnObjHidden(obj, 1);
     }
 }
    } else {
        s_sealTask->unk684->printf(0, "");
        s_sealTask->unk688->printf(0, "");
        s_sealTask->unk68C->printf(0, "");
        ec->setMdlTexpat(s_sealTask->m_effect1AF94, 1);
        if (num < 0) {
            s_sealTask->unk690->printf(0x2F, "");
        } else {
            s_sealTask->unk690->printIndex(0x2F, num, NULL);
        }
        for (i = 0; i < 5; i++) {
     nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AFEC[i]);
     if (obj != NULL) {
         setScnObjHidden(obj, 1);
     }
 }
    }
    bool isNoChara = rec != NULL && rec->m_isReusable != 0;
    {
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AF98);
        if (obj != NULL) {
            setScnObjHidden(obj, !isNoChara);
        }
    }
}

void muAdvSealTask::set_info_anm(int idx) {
    ecMgr* ec = g_ecMgr;
    int state;
    if (idx >= 0) {
        ec->setMdlFrame(s_sealTask->m_effect1AF9C, static_cast<float>(idx), 2);
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AF9C);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
        }
        state = (idx <= 2) ? 1 : 2;
    } else {
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AF9C);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        state = 2;
    }
    switch (state) {
    case 1:
    case 3:
        if (s_sealTask->m_infoAnmState != state) {
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, state, 1);
        }
        break;
    default:
        if (s_sealTask->m_infoAnmState == 1 || s_sealTask->m_infoAnmState == 3) {
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, state, 1);
        }
        break;
    }
    s_sealTask->m_infoAnmState = state;
    4.0f; // MATCH-ONLY: makes no code. The original has this constant before the ones of the next functions.
}

void muAdvSealTask::start_result(int state) {
    nw4r::g3d::ScnMdlSimple* obj;
    ecMgr* ec = g_ecMgr;
    m_resultState = static_cast<u8>(state);
    switch (m_resultState) {
    case 3: {
        unk1AF2A = 0;
        unk1AF29 = 0;
        obj = fn_800607C8(ec, m_winMount.m_effect16940);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        unk1AF18 = IfSnapSaveTask::create(&unk1AF1C, &unk674, unk1AF20, unk1AF24, 0x7C, Heaps::MenuInstance, Heaps::MenuResource, static_cast<Heaps::HeapType>(0xFF));
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::ScnObj*>(unk1AF24)));
        break;
    }
    default: {
        u32 effect;
        switch (state) {
        case 2:
            m_infoAnmState = 3;
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, 3, 1);
            obj = fn_800607C8(ec, m_effect1AFA4);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
            m_resultState = 2;
            effect = m_effect1AFA4;
            m_savedSortKind = s_sealTask->m_winList.m_sortKind;
            m_savedSortOrder = s_sealTask->m_winList.m_sortOrder;
            unk1AF2A = 0;
            break;
        case 1: {
            obj = fn_800607C8(ec, m_effect1AFDC);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
            if (m_padKind == 0) {
                obj = fn_800607C8(ec, m_effect1AFE8);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
                setMuObjHidden(m_modelPtr2[1], 0);
            }
            m_resultState = 1;
            effect = m_effect1AFDC;
            unk1AF2A = 0x10;
            int count = 0;
            for (int i = 0; i < 96; i++) {
                bool isShown;
                const muSealFigureWork* figure = &m_winMount.m_figures[m_winMount.m_curFigure];
                if (static_cast<int>(figure->m_eff[i]) != 0 || static_cast<int>(figure->m_savedEff[i]) != 0) {
                    if (figure->m_eff[i] == 0.0f) {
                        bool isOther;
                        switch (i) {
                        case 0x25: case 0x26: case 0x27:
                        case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
                        case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
                        case 0x50: case 0x51: case 0x52: case 0x53: case 0x54:
                        case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                            isOther = false;
                            break;
                        default:
                            isOther = true;
                            break;
                        }
                        if (!isOther) {
                            goto hidden;
                        }
                    }
                    isShown = true;
                } else {
                hidden:
                    isShown = false;
                }
                if (isShown) {
                    count++;
                }
            }
            unk1AF3C.init(count, 8, 1, false);
            unk1AF3C.setBarMode(true, true);
            break;
        }
        }
        unk1AF29 = 1;
        ec->setMdlAnmIdx(effect, 0, 1);
        ec->setMdlAnmIdx(effect, 0, 0x10);
        ec->setMdlEnableUpdate(effect, false, 0x10);
        ec->setMdlFrame(effect, state == 2 ? 2.0f : static_cast<float>(unk1AF29), 0x10);
        for (u32 i = 0; i < 12; i++) {
            ec->setParent(m_effect1AFA8[i], effect, "pos00", false);
            obj = fn_800607C8(ec, m_effect1AFA8[i]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        obj = fn_800607C8(ec, m_effect1AFE0);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        obj = fn_800607C8(ec, m_effect1AFE4);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        ec->setParent(m_effect1AFD8, effect, "pos00", false);
        obj = fn_800607C8(ec, m_effect1AFD8);
        if (obj != NULL) {
            setScnObjHidden(obj, 0);
        }
        ec->setParent(m_effect1AFE0, effect, "pos01", false);
        obj = fn_800607C8(ec, m_winList.m_effect3D9C);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        obj = fn_800607C8(ec, m_winList.m_effect3DA0);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        if (unk6A6 != 0) {
            setMuObjHidden(m_modelPtr1[0], 1);
            for (int i = 0; i < 8; i++) {
                setMuObjHidden(m_modelPtr0[i], 1);
            }
        }
        break;
    }
    }
}

void muAdvSealTask::end_result() {
    ecMgr* ec = g_ecMgr;
    switch (m_resultState) {
    case 3: {
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_winMount.m_effect16940);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
        }
        break;
    }
    default:
        switch (m_resultState) {
        case 2:
            m_infoAnmState = 4;
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, 4, 1);
            ec->setMdlAnmIdx(m_effect1AFA4, 1, 1);
            m_winList.list_sort_kind(m_savedSortKind, m_savedSortOrder);
            break;
        case 1:
            ec->setMdlAnmIdx(m_effect1AFDC, 1, 1);
            break;
        }
        m_winList.unk3CC4 = 0;
        m_winList.m_list.m_flags |= 0xC;
        if (unk6A6 != 0 && !m_winMount.m_isFinish) {
            m_winMount.change_cur(m_winMount.m_curIdx, 0, true);
        }
        break;
    }
    m_resultState = 0;
    m_resultTimer = 20;
}

namespace {

// The places of the eight models that make the outline of a sticker.
// HYPOTHESIS: a structure, because the users copy it to the stack as a whole.
const struct {
    float m_pos[8][2];
} s_outline = {
    { { 0.0f, 0.4f }, { 0.4f, 0.4f }, { 0.4f, 0.0f }, { 0.4f, -0.4f }, { 0.0f, -0.4f }, { -0.4f, -0.4f }, { -0.4f, 0.0f }, { -0.4f, 0.4f } },
};

} // namespace

void muAdvSealTask::get_cur_base(float* x, float* y, int idx) {
    switch (idx) {
    case 1:
        if (m_padKind == 0) {
            *x = -24.0f;
            *y = 15.0f;
        } else {
            *x = -20.0f;
            *y = 15.0f;
        }
        break;
    case 0:
        *x = -23.0f;
        *y = -9.0f;
        break;
    default:
        *x = 10.0f;
        *y = 12.0f;
        if (m_winList.unk3CCC == 0) {
            float cur = m_winList.m_list.m_dispCurPos.y;
            *y = 12.0f - 3.0f * cur;
        }
        break;
    }
}

void muAdvSealTask::set_pad_type(const gfPadStatus* pad) {
    if (pad->m_error != 0) {
        return;
    }
    s_isPadSideways = false;
    s_buttonX = 0x400;
    s_buttonZ = 0x10;
    s_buttonL = 0x40;
    s_buttonR = 0x20;
    switch (pad->m_controllerType) {
    case 2:
        s_buttonX = 0x200000;
        s_buttonZ = 0x40;
        s_buttonL = 0x200000;
        s_buttonR = 0x80000;
        break;
    case 3:
        s_buttonX = 0x80000;
        s_buttonL = 0x10000;
        s_buttonR = 0x20000;
        if (m_padKind != 1) {
            s_isPadSideways = true;
        }
        break;
    }
}

void muAdvSealTask::fn_27_2CAAA4(const gfPadStatus* pad) {
    if (pad->m_error != 0) {
        return;
    }
    ecMgr* ec = g_ecMgr;
    u32 frame = 4;
    switch (pad->m_controllerType) {
    case 0:
        frame = 0;
        break;
    case 3:
        frame = 1;
        break;
    case 2:
        frame = 2;
        break;
    case 1:
        frame = 3;
        break;
    }
    ec->setMdlFrame(m_winList.m_effect3CD4, frame, 2);
    ec->setMdlTexpat(m_winMount.m_effect16940, frame);
    ec->setMdlTexpat(m_winMount.m_effect16944, frame);
    ec->setMdlTexpat(m_effect1AFE8, frame);
    ec->setMdlTexpat(m_winMount.m_effect16948, frame);
    ec->setMdlTexpat(m_effect1AF9C, frame);
}

void muAdvSealWinList::init(MuMsg* msg) {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    {
        Item* item = m_items;
        for (int i = 0; i < 0x500;) {
            item->m_data = NULL;
            item->m_count = item->m_savedCount = i++;
            m_order[i - 1] = item++;
        }
    }
    unk3CD0 = 0;
    {
        Item* item = m_items;
        muAdvSealTask* task = s_sealTask;
        fn_800ADD1C(task->m_sealList, 0, 1);
        m_numItems = task->m_sealList->unk2EF4;
        if (m_numItems > 0x500) {
            m_numItems = 0x500;
        }
        int i;
        for (i = 0; i < m_numItems; i++, item++) {
            item->m_data = &task->m_sealList->unk0[task->m_sealList->unk7E4[i]];
            item->m_count = item->m_savedCount = task->m_sealList->unk14[task->m_sealList->unk7E4[i]];
            m_order[i] = item;
        }
        m_numOrder = m_numItems;
    }
    m_list.init(m_numOrder, 9, 1, true);
    {
        int idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y;
        if (idx < s_sealTask->m_winList.m_numOrder) {
            Item* item = s_sealTask->m_winList.m_order[idx];
            muAdvSealTask::set_info(item->m_data, item->m_count);
        } else {
            muAdvSealTask::set_info(NULL, -1);
        }
    }
    m_menuList.init(3, 3, 1, true);
    m_isNarrowOk[0] = true;
    m_isNarrowOk[1] = fn_800AE200(task->m_sealList, 0, 0) != 0;
    m_isNarrowOk[2] = fn_800AE200(task->m_sealList, 1, 0) != 0;
    m_isNarrowOk[3] = fn_800AE200(task->m_sealList, 2, 0) != 0;
    m_isNarrowOk[4] = fn_800AE200(task->m_sealList, 3, 0) != 0;
    change_tag(0);

    m_effect3CD4 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][10]));
    ec->setMdlPriority(m_effect3CD4, 0x20);
    ec->setParent(m_effect3CD4, task->m_effect1AF94, "pos04", false);
    ec->setMdlEnableUpdate(m_effect3CD4, false, 0xFF);
    ec->setMdlFrame(m_effect3CD4, 0.0f, 0xFF);
    m_effect3CD8 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][11]));
    ec->setMdlPriority(m_effect3CD8, 0x20);
    ec->setParent(m_effect3CD8, task->m_effect1AF94, "pos04", false);
    fn_800607C8(ec, m_effect3CD8);
    for (u32 i = 0; i < 13; i++) {
        Vec3f pos(0.0f, -3.0f * static_cast<int>(i), 0.0f);
        Vec3f* posPtr = &pos;
        int effect;
        if (i & 1) {
            effect = s_effects[s_sealTask->m_padKind][12];
        } else {
            effect = s_effects[s_sealTask->m_padKind][13];
        }
        m_effect3CDC[i] = ec->setEffect(static_cast<EfID>(effect), posPtr);
        ec->setMdlPriority(m_effect3CDC[i], 0x64);
        ec->setParent(m_effect3CDC[i], m_effect3CD8, "pos00", false);
        m_effect3D10[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][7]));
        ec->setMdlPriority(m_effect3D10[i], i + 0x65);
        ec->setParent(m_effect3D10[i], m_effect3CDC[i], "pos00", false);
        Vec3f scale(4.0f, 4.0f, 4.0f);
        ec->setScl(m_effect3D10[i], &scale);
    }
    m_effect3D44 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][14]));
    ec->setMdlPriority(m_effect3D44, 0x63);
    ec->setParent(m_effect3D44, task->m_effect1AF94, "pos04", false);
    m_effect3D48 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][15]));
    ec->setMdlPriority(m_effect3D48, 0x73);
    ec->setParent(m_effect3D48, m_effect3CD8, "pos00", false);
    m_effect3D9C = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][26]));
    ec->setMdlPriority(m_effect3D9C, 0x20);
    ec->setParent(m_effect3D9C, m_effect3CD8, "pos01", false);
    fn_800607C8(ec, m_effect3D9C);
    m_effect3DA0 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][27]));
    ec->setMdlPriority(m_effect3DA0, 0x20);
    ec->setParent(m_effect3DA0, m_effect3D9C, "pos00", false);
    ec->setMdlEnableUpdate(m_effect3DA0, false, 2);
    m_effect3D4C = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][16]));
    ec->setMdlPriority(m_effect3D4C, 0x20);
    ec->setParent(m_effect3D4C, task->m_effect1AF94, "pos04", false);
    fn_800607C8(ec, m_effect3D4C);
    for (u32 i = 0; i < 5; i++) {
        char node[] = "pos00";
        Vec3f pos(0.0f, 0.0f, 0.0f);
        m_effect3D50[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][17]), &pos);
        ec->setMdlPriority(m_effect3D50[i], 0x20);
        node[4] = i + '0';
        ec->setParent(m_effect3D50[i], m_effect3D4C, node, false);
        ec->setMdlEnableUpdate(m_effect3D50[i], false, 0xFF);
    }
    for (u32 i = 0; i < 5; i++) {
        msg->attachScnMdlSimple(i + 13, fn_800607C8(ec, m_effect3D50[i]), 0, 0.0625f);
    }
    m_effect3D64 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][18]));
    ec->setMdlPriority(m_effect3D64, 0x73);
    ec->setParent(m_effect3D64, m_effect3D4C, "pos00", false);
    if (task->m_padKind == 0) {
        m_effect3D68 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][19]));
        ec->setMdlPriority(m_effect3D68, 0x73);
        ec->setParent(m_effect3D68, task->m_effect1AF94, "pos04", false);
        msg->attachScnMdlSimple(18, fn_800607C8(ec, m_effect3D68), 0, 0.0625f);
        msg->setAlignMode(18, MuMsg::Align_Center);
        msg->setFontColor(18, 0, 0, 0, 0xFF);
        msg->printIndex(18, 10, NULL);
        m_effect3D98 = 0;
        m_effect3D6C = 0;
        for (u32 i = 0; i < 10; i++) {
            m_effect3D70[i] = 0;
        }
    } else {
        m_effect3D68 = 0;
        m_effect3D6C = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][23]));
        ec->setMdlPriority(m_effect3D6C, 0x64);
        ec->setParent(m_effect3D6C, task->m_effect1AF94, "pos04", false);
        for (u32 i = 0; i < 10; i++) {
            char node[] = "pos00";
            m_effect3D70[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][24]));
            ec->setMdlPriority(m_effect3D70[i], 0x65);
            node[4] = i + '0';
            ec->setParent(m_effect3D70[i], m_effect3D6C, node, false);
            ec->setMdlTexpat(m_effect3D70[i], i);
        }
        m_effect3D98 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][25]));
        ec->setMdlPriority(m_effect3D98, 0x73);
        ec->setParent(m_effect3D98, m_effect3D6C, "pos00", false);
    }
    for (u32 i = 0; i < 13; i++) {
        msg->attachScnMdlSimple(i, fn_800607C8(ec, m_effect3CDC[i]), 0, 0.0625f);
        msg->setFontType(i, 1);
        msg->setAlignMode(i, MuMsg::Align_Center);
        msg->setFontColor(i, 0, 0, 0, 0xFF);
    }
}

void muAdvSealWinList::leave() {
    muAdvSealTask* task = s_sealTask;
    muAdvSealWinMount* mount;
    Vec3f from;
    switch (unk3CCC) {
    case 0:
        {
            nw4r::g3d::ScnMdlSimple* mdl;
            const Vec3f* pPos;
            const char* name;
            const Vec3f* pRot;
            const Vec3f* pScale;
            Matrix mtx(true);
            name = "pos00";
            mdl = fn_800607C8(g_ecMgr, m_effect3CD8);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            pPos = &pos;
            pRot = &rot;
            pScale = &scale;
            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
            fn_800613B8(&mtx, mdl, node.GetID(), pScale, pRot, pPos);
            from.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
            from.m_x -= 10.0f;
            float y = m_list.m_dispCurPos.y;
            from.m_y -= 3.0f * y;
        }
        break;
    case 3:
        {
            const Vec3f* pPos;
            const Vec3f* pRot;
            nw4r::g3d::ScnMdlSimple* mdl;
            const char* name;
            const Vec3f* pScale;
            Matrix mtx(true);
            name = "pos00";
            mdl = fn_800607C8(g_ecMgr, m_effect3CD8);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            pPos = &pos;
            pRot = &rot;
            pScale = &scale;
            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
            fn_800613B8(&mtx, mdl, node.GetID(), pScale, pRot, pPos);
            from.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
            from.m_x -= 10.0f;
            from.m_y -= 10.5f;
        }
        break;
    default:
        {
            const Vec3f* pPos;
            const Vec3f* pRot;
            nw4r::g3d::ScnMdlSimple* mdl;
            const char* name;
            const Vec3f* pScale;
            Matrix mtx(true);
            name = "pos00";
            mdl = fn_800607C8(g_ecMgr, m_effect3D4C);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            pPos = &pos;
            pRot = &rot;
            pScale = &scale;
            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
            fn_800613B8(&mtx, mdl, node.GetID(), pScale, pRot, pPos);
            from.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
            from.m_x -= 10.0f;
            float y = m_menuList.m_dispCurPos.y;
            from.m_y -= 5.6f * y;
        }
        break;
    }
    mount = &s_sealTask->m_winMount;
    Vec3f pos0;
    Vec3f rot0;
    Vec3f scale0;
    Vec3f pos1;
    Vec3f rot1;
    Vec3f scale1;
    Vec3f to;
    if (s_sealTask->m_padKind == 0) {
        const Vec3f* pPos;
        const Vec3f* pRot;
        nw4r::g3d::ScnMdlSimple* mdl;
        const char* name;
        const Vec3f* pScale;
        Matrix mtx(true);
        name = "standN";
        mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
        pos0.set(0.0f, 0.0f, 0.0f);
        rot0.set(0.0f, 0.0f, 0.0f);
        scale0.set(1.0f, 1.0f, 1.0f);
        pPos = &pos0;
        pRot = &rot0;
        pScale = &scale0;
        nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
        fn_800613B8(&mtx, mdl, node.GetID(), pScale, pRot, pPos);
        to.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
    } else {
        const Vec3f* pPos;
        const Vec3f* pRot;
        nw4r::g3d::ScnMdlSimple* mdl;
        const char* name;
        const Vec3f* pScale;
        Matrix mtx(true);
        name = "bgseat";
        mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
        pos1.set(0.0f, 0.0f, 0.0f);
        rot1.set(0.0f, 0.0f, 0.0f);
        scale1.set(1.0f, 1.0f, 1.0f);
        pPos = &pos1;
        pRot = &rot1;
        pScale = &scale1;
        nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
        fn_800613B8(&mtx, mdl, node.GetID(), pScale, pRot, pPos);
        to.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
    }
    to.m_z += 4.0f;
    Vec3fSub(&to, &to, &from);
    mount->unk16790.m_x = -to.m_x;
    mount->unk16790.m_y = -to.m_y;
    if (unk3CCC != 0 || unk3CC0 == 0) {
        change_tag(0);
    }
    task->m_winMount.set_preview(NULL);
}

void muAdvSealWinList::change_tag(int window) {
    unk3CCC = window;
    unk3CC4 = 0;
    unk3CC0 = 0;
    m_list.flush();
    m_list.setBarMode(false, false);
    switch (window) {
    case 0: {
        int idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y;
        if (idx < s_sealTask->m_winList.m_numOrder) {
            Item* item = s_sealTask->m_winList.m_order[idx];
            muAdvSealTask::set_info(item->m_data, item->m_count);
        } else {
            muAdvSealTask::set_info(NULL, -1);
        }
        break;
    }
    case 1: {
        m_menuList.init(3, 3, 1, true);
        switch (m_sortKind) {
        case 1:
            m_menuList.setCurIdx(1);
            break;
        case 0:
            m_menuList.setCurIdx(2);
            break;
        case 5:
            m_menuList.setCurIdx(3);
            break;
        default:
            m_menuList.setCurIdx(0);
            break;
        }
        m_menuList.flush();
        int idx = m_menuList.m_cur.y + m_menuList.m_cur.x * m_menuList.m_rows;
        if (idx == 3) {
            muAdvSealTask::set_info(NULL, 0x21);
        } else {
            muAdvSealTask::set_info(NULL, idx + 0x18);
        }
        break;
    }
    case 2:
        if (s_sealTask->m_padKind == 0) {
            m_menuList.init(4, 4, 1, true);
            switch (m_sortOrder) {
            case 0:
                m_menuList.setCurIdx(1);
                break;
            case 1:
                m_menuList.setCurIdx(2);
                break;
            case 2:
                m_menuList.setCurIdx(3);
                break;
            case 3:
                m_menuList.setCurIdx(4);
                break;
            default:
                m_menuList.setCurIdx(0);
                break;
            }
            m_menuList.flush();
            muAdvSealTask::set_info(NULL, m_menuList.m_cur.y + m_menuList.m_cur.x * m_menuList.m_rows + 0x1D);
        } else {
            m_menuList.init(10, 10, 2, true);
            m_menuList.setCurIdx(unk3CD0);
            m_menuList.flush();
            muAdvSealTask::set_info(NULL, 0x23);
        }
        break;
    case 3:
        muAdvSealTask::set_info(NULL, 0x22);
        break;
    }
}

void muAdvSealWinList::list_sort(int kind, int order) {
    switch (kind) {
    case 0:
        m_sortKind = 6;
        break;
    case 1:
        m_sortKind = 1;
        break;
    case 2:
        m_sortKind = 0;
        break;
    case 3:
        m_sortKind = 5;
        break;
    }
    switch (order) {
    case 0:
        m_sortOrder = 4;
        break;
    case 1:
        m_sortOrder = 0;
        break;
    case 2:
        m_sortOrder = 1;
        break;
    case 3:
        m_sortOrder = 2;
        break;
    case 4:
        m_sortOrder = 3;
        break;
    }
    list_sort_kind(m_sortKind, m_sortOrder);
}

void muAdvSealWinList::list_sort_kind(int kind, int order) {
    muAdvSealTask* task = s_sealTask;
    int num;
    int i;
    int count;
    int chara;
    Item* item;
    m_sortOrder = order;
    m_sortKind = kind;
    fn_800ADD1C(task->m_sealList, kind, 0);
    if (m_sortOrder == 4) {
        task->m_sealList->clearNarrow();
    } else {
        fn_800AE200(task->m_sealList, m_sortOrder, 0);
    }
    count = 0;
    chara = -1;
    if (task->m_padKind == 0 && task->m_winMount.m_curFigure >= 0) {
        chara = task->m_winMount.m_figures[task->m_winMount.m_curFigure].m_chara - 1;
    }
    if (m_sortOrder == 4) {
        num = task->m_sealList->unk2EF8;
    } else {
        num = task->m_sealList->unkC;
    }
    for (i = 0; i < num; i++) {
        item = m_items;
        int idx;
        if (m_sortOrder == 4) {
            idx = i;
        } else {
            idx = task->m_sealList->unk1784[static_cast<u32>(i)];
        }
        muAdvSealRecord* rec = &task->m_sealList->unk0[task->m_sealList->unk7E4[idx]];
        if (chara < 0 || task->m_sealList->isPutChara(chara, rec->m_id)) {
            int j;
            for (j = 0; j < m_numItems; j++, item++) {
                if (item->m_data == rec) {
                    break;
                }
            }
            if (j < m_numItems) {
                m_order[count] = item;
                count++;
            }
        }
    }
    m_numOrder = count;
    m_list.init(count, 9, 1, true);
    if (unk3CCC == 0) {
        int idx = m_list.m_cur.y + m_list.m_cur.x * m_list.m_rows;
        if (idx < s_sealTask->m_winList.m_numOrder) {
            Item* item = s_sealTask->m_winList.m_order[idx];
            muAdvSealTask::set_info(item->m_data, item->m_count);
        } else {
            muAdvSealTask::set_info(NULL, -1);
        }
    }
    if (unk3CCC == 0) {
        change_tag(0);
    }
}

bool muAdvSealWinList::add_seal_num(u32 id, int num) {
    if (num != 0) {
        int i;
        for (i = 0; i < m_numItems; i++) {
            if (id == m_items[i].m_data->m_key.m_id) {
                break;
            }
        }
        if (i < m_numItems) {
            int count = num + m_items[i].m_count;
            if (count >= 0) {
                m_items[i].m_count = count;
                m_list.m_flags |= 0xC;
                return true;
            }
        }
    }
    return false;
}

// Shows the texture of the archive that is named like the texture file (without its extension) on the preview.
inline void muAdvSealWinMount::set_preview(u32 effect, const muAdvSealRecord* rec, nw4r::g3d::ResFile* arc) {
    char name[0x80];
    strcpy(name, rec->m_key.m_name);
    name[strlen(name) - 6] = '\0';
    fn_8006097C(g_ecMgr, effect, "tmp_lambert86", name, arc, 1);
    fn_8006097C(g_ecMgr, effect, "tmp_lambert87", name, arc, 1);
}

void muAdvSealWinList::update(u32 held, u32 trigger, u32 stick, const gfPadStatus* pad, int isActive, u32* isLeave, MuMsg* msg) {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    if (isActive != 0 && unk3CC4 != 0 && task->m_notice.input(held, trigger) == -3) {
        do {
            if ((unk3CCC == 0 || unk3CCC == 3) && m_list.m_max <= 0) {
                *isLeave = 1;
            } else if (trigger & s_buttonZ) {
                if (unk3CC0 == 0) {
                    unk3CCC++;
                    if (unk3CCC >= (task->m_padKind == 0) + 3) {
                        unk3CCC = 0;
                    }
                    g_sndSystem->playSE(static_cast<SndID>(0x23), -1, 0, 0, -1);
                    change_tag(unk3CCC);
                }
            } else if ((trigger & (s_buttonL | s_buttonR)) && task->m_padKind == 0) {
                if (unk3CC0 == 0) {
                    task->m_winMount.change_player_no((trigger & s_buttonL) ? -1 : 1);
                    g_sndSystem->playSE(static_cast<SndID>(0x204D), -1, 0, 0, -1);
                }
            } else {
                switch (unk3CCC) {
                case 0:
                    if (unk3CC0 != 1) {
                        if (!(stick & 0xC)) {
                            if (m_list.m_flags & 0x10) {
                                if (trigger & 0x301) {
                                    m_list.setBarMode(false, false);
                                    {
                                        int idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y;
                                        if (idx < s_sealTask->m_winList.m_numOrder) {
                                            Item* item = s_sealTask->m_winList.m_order[idx];
                                            muAdvSealTask::set_info(item->m_data, item->m_count);
                                        } else {
                                            muAdvSealTask::set_info(NULL, -1);
                                        }
                                    }
                                    if (trigger & 0x200) {
                                        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                                    } else {
                                        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                                    }
                                    unk3CC4 = 0;
                                }
                            } else if (trigger & 1) {
                                *isLeave = 1;
                            } else if (trigger & 2) {
                                if (m_list.setBarMode(true, false) != 0) {
                                    g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                                    muAdvSealTask::set_info(NULL, -1);
                                    unk3CC4 = 0;
                                }
                            } else if (trigger & 0x100) {
                                int idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y;
                                if (idx < task->m_winList.m_numOrder) {
                                    if (task->m_winMount.m_figures[task->m_winMount.m_curFigure].m_num >= (task->m_padKind == 0 ? 0x28 : 0x40)) {
                                        task->m_notice.start(0x27, -1, -1, -1, 0);
                                    } else if (task->m_winMount.paste_start(m_order[idx]->m_data->m_id, false)) {
                                        *isLeave = 1;
                                        muAdvSealTask::set_info_anm(0);
                                        unk3CC0 = 1;
                                        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
                                    }
                                }
                            } else if (trigger & 0x1000) {
                                *isLeave = 1;
                                task->m_winMount.m_curIdx = 0;
                                break;
                            } else if (trigger & 0x200) {
                                *isLeave = 1;
                                task->m_winMount.m_curIdx = 1;
                                break;
                            }
                        }
                        if (unk3CC0 == 0 && *isLeave == 0) {
                            if (m_list.input(held, trigger, pad->m_subStickY) && !(m_list.m_flags & 0x10)) {
                                {
                                    int idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y;
                                    if (idx < s_sealTask->m_winList.m_numOrder) {
                                        Item* item = s_sealTask->m_winList.m_order[idx];
                                        muAdvSealTask::set_info(item->m_data, item->m_count);
                                    } else {
                                        muAdvSealTask::set_info(NULL, -1);
                                    }
                                }
                            }
                        }
                    }
                    break;
                default:
                    if (unk3CC0 == 0 && !(stick & 0xC)) {
                        if (trigger & 1) {
                            if (unk3CCC != 2 || task->m_padKind == 0) {
                                *isLeave = 1;
                            } else if (!m_menuList.m_dispCurPos.x) {
                                *isLeave = 1;
                            }
                        } else if (trigger & 0x200) {
                            change_tag(0);
                        } else if (trigger & 0x1000) {
                            *isLeave = 1;
                            task->m_winMount.m_curIdx = 0;
                            break;
                        }
                    }
                    if (*isLeave == 0) {
                        switch (unk3CCC) {
                        case 1:
                            if (trigger & 0x100) {
                                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                                list_sort(m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y, -1);
                                change_tag(0);
                            } else {
                                int old = m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y;
                                m_menuList.input(held, trigger, 0);
                                int idx = m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y;
                                if (old != idx) {
                                    if (idx == 3) {
                                        muAdvSealTask::set_info(NULL, 0x21);
                                    } else {
                                        muAdvSealTask::set_info(NULL, idx + 0x18);
                                    }
                                }
                            }
                            break;
                        case 2:
                            if (trigger & 0x100) {
                                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                                if (task->m_padKind == 0) {
                                    int idx = m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y;
                                    if (m_isNarrowOk[idx]) {
                                        list_sort(-1, idx);
                                        change_tag(0);
                                    }
                                } else {
                                    ec->setMdlTexpat(task->m_effect1AFA0, m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y);
                                    unk3CD0 = m_menuList.m_cur.y * m_menuList.m_cols + m_menuList.m_cur.x;
                                }
                            } else {
                                int old = m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y;
                                m_menuList.input(held, trigger, 0);
                                if (task->m_padKind == 0) {
                                    int idx = m_menuList.m_cur.x * m_menuList.m_rows + m_menuList.m_cur.y;
                                    if (old != idx) {
                                        muAdvSealTask::set_info(NULL, idx + 0x1D);
                                    }
                                }
                            }
                            break;
                        case 3:
                            if (trigger & 0x100) {
                                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                                task->start_result(2);
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        } while (false);
        int idx;
        if (unk3CCC == 0 && !(m_list.m_flags & 0x10) && (idx = m_list.m_cur.x * m_list.m_rows + m_list.m_cur.y) < task->m_winList.m_numOrder && m_order[idx]->m_count > 0) {
            task->m_winMount.set_preview(m_order[idx]->m_data);
        } else {
            task->m_winMount.set_preview(NULL);
        }
    }
    switch (unk3CC4) {
    case 0:
        ec->setMdlFrame(m_effect3CD4, unk3CCC, 0xFF);
        if (unk3CCC == 0) {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3CD8);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D44);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            bool isCursor = false;
            bool isAny = false;
            if (isActive != 0 && m_list.m_max > 0) {
                isAny = true;
            }
            if (isAny && !(m_list.m_flags & 0x10)) {
                isCursor = true;
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D48);
                if (obj != NULL) {
                    setScnObjHidden(obj, !isCursor);
                }
            }
            bool isScroll = m_list.m_max > m_list.m_dispRows;
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D9C);
                if (obj != NULL) {
                    setScnObjHidden(obj, !isScroll);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3DA0);
                if (obj != NULL) {
                    setScnObjHidden(obj, !isScroll);
                }
            }
            ec->setMdlFrame(m_effect3DA0, (m_list.m_flags & 0x10) ? 1.0f : 0.0f, 2);
        } else {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3CD8);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            for (u32 i = 0; i < 13; i++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3CDC[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D10[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D44);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D48);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D9C);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3DA0);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
        }
        if (unk3CCC == 1 || (unk3CCC == 2 && task->m_padKind == 0)) {
            int i;
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D4C);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            if (unk3CCC == 1) {
                for (i = 0; i < 3; i++) {
                    msg->setAlignMode(i + 13, MuMsg::Align_Center);
                    msg->setFontColor(i + 13, 0, 0, 0, 0xFF);
                    if (i == 3) {
                        msg->printIndex(i + 13, 9, NULL);
                    } else {
                        msg->printIndex(i + 13, i, NULL);
                    }
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D50[i]);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 0);
                        }
                    }
                    ec->setMdlFrame(m_effect3D50[i], 1.0f, 0xFF);
                }
            } else if (task->m_padKind == 0) {
                for (i = 0; i < 4; i++) {
                    msg->setAlignMode(i + 13, MuMsg::Align_Center);
                    msg->setFontColor(i + 13, 0, 0, 0, 0xFF);
                    msg->printIndex(i + 13, i + 5, NULL);
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D50[i]);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 0);
                        }
                    }
                    ec->setMdlFrame(m_effect3D50[i], m_isNarrowOk[i] ? 2.0f : 0.0f, 0xFF);
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D64);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            for (u32 j = i; j < 5; j++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D50[j]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
            }
        } else {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D4C);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            for (u32 i = 0; i < 5; i++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D50[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D64);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
        }
        if (unk3CCC == 2 && task->m_padKind == 1) {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D6C);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            for (u32 i = 0; i < 10; i++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D70[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 0);
                    }
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D98);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
        } else {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D6C);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            for (u32 i = 0; i < 10; i++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D70[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D98);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
        }
        if (unk3CCC == 3) {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D68);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
        } else {
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D68);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
        }
        unk3CC4++;
        break;
    case 1:
        break;
    }
    switch (unk3CCC) {
    case 0:
        m_list.update();
        if (m_list.m_flags & 0xC) {
            float scroll = m_list.m_scrollPos.y;
            int top = static_cast<int>(static_cast<float>(floor(scroll))) - 1;
            int line = top & 1;
            float offset = top - scroll;
            int num = m_list.m_max;
            for (u32 i = 0; i < 13; i++) {
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3CDC[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D10[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 1);
                    }
                }
            }
            Item** order = &m_order[top];
            for (int i = 0; i < 12; i++) {
                int idx = i + top;
                if (idx >= 0 && idx < num) {
                    Vec3f pos(0.0f, -3.0f * (i + offset), 0.0f);
                    ec->setPos(m_effect3CDC[i + line], &pos);
                    if (order[i]->m_count == order[i]->m_savedCount) {
                        msg->setFontColor(i + line, 0, 0, 0, 0xFF);
                    } else {
                        msg->setFontColor(i + line, 0x40, 0x50, 0x80, 0xFF);
                    }
                    msg->printf(i + line, "%s%d", s_textTimes, order[i]->m_count);
                    {
                        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3CDC[i + line]);
                        if (obj != NULL) {
                            setScnObjHidden(obj, 0);
                        }
                    }
                    const muAdvSealRecord* rec = m_order[i + top]->m_data;
                    if (rec != NULL) {
                        {
                            char name[0x80];
                            u32 effect = m_effect3D10[i + line];
                            strcpy(name, rec->m_key.m_name);
                            name[strlen(name) - 6] = '\0';
                            fn_8006097C(g_ecMgr, effect, "tmp_lambert86", name, &task->unk678, 0);
                            fn_8006097C(g_ecMgr, effect, "tmp_lambert87", name, &task->unk678, 0);
                        }
                        {
                            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect3D10[i + line]);
                            if (obj != NULL) {
                                setScnObjHidden(obj, 0);
                            }
                        }
                        ec->setMdlAnmIdx(m_effect3D10[i + line], 0, 1);
                        float ratio = static_cast<float>(rec->m_width) / static_cast<float>(rec->m_height);
                        if (ratio <= 1.0f) {
                            Vec3f scale(4.0f * ratio, 4.0f, 1.0f);
                            ec->setScl(m_effect3D10[i + line], &scale);
                        } else {
                            Vec3f scale(4.0f, 4.0f / ratio, 1.0f);
                            ec->setScl(m_effect3D10[i + line], &scale);
                        }
                    }
                }
            }
            int rows = m_list.m_dispRows;
            if (num > rows) {
                nw4r::g3d::ResMdl mdl(fn_800607C8(ec, m_effect3DA0)->m_resMdl);
                nw4r::g3d::ResNode node(NULL);
                float size = 26.0f * rows / num;
                if (size < 2.0f) {
                    size = 2.0f;
                }
                node = mdl.GetResNode("upN");
                Vec3f up(0.0f, (size - 26.0f) * scroll / (num - rows), 0.0f);
                node.SetTranslate(up.m_x, up.m_y, up.m_z);
                node = mdl.GetResNode("downN");
                Vec3f down(0.0f, -size, 0.0f);
                node.SetTranslate(down.m_x, down.m_y, down.m_z);
            }
            m_list.m_flags &= ~0xC;
        }
        {
            float y = m_list.m_dispCurPos.y;
            y = -3.0f * y;
            Vec3f pos(0.0f, y, 0.0f);
            ec->setPos(m_effect3D48, &pos);
        }
        break;
    case 1:
    case 2:
        m_menuList.update();
        if (unk3CCC != 2 || task->m_padKind == 0) {
            float y = m_menuList.m_dispCurPos.y;
            y = -5.6f * y;
            Vec3f pos(0.0f, y, 0.0f);
            ec->setPos(m_effect3D64, &pos);
        } else {
            float y = m_menuList.m_dispCurPos.y;
            float x = m_menuList.m_dispCurPos.x;
            y = -5.6f * y;
            x = 7.5f * x;
            Vec3f pos(x, y, 0.0f);
            ec->setPos(m_effect3D98, &pos);
        }
        break;
    }
    unk3CC8++;
}

namespace {

// The middles of the sides of a sticker, in tenths of its size (the corner models).
struct {
    float m_pos[4][2];
} s_corners = { { { 0.0f, 0.05f }, { -0.05f, 0.0f }, { 0.0f, -0.05f }, { 0.05f, 0.0f } } };

} // namespace

void muAdvSealWinMount::init() {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    for (u32 i = 0; i < 51; i++) {
        m_figures[i].init();
        for (int j = 0; j < 64;) {
            m_figures[i].m_drawOrder[j++] = -1;
        }
        for (int j = 0; j < 96; j++) {
            m_figures[i].m_savedEff[j] = m_figures[i].m_eff[j];
        }
    }
    for (int i = 0; i < 65;) {
        int& handle = m_texHandle[i++];
        handle = -1;
    }
    m_curFigure = 0;
    m_numFigures = 0;
    if (task->m_padKind == 0) {
        void* buffer = gfHeapManager::calloc(static_cast<Heaps::HeapType>(0xC), GameGlobal::getAdventureSaveDataSize());
        if (buffer != NULL) {
            g_GameGlobal->getAdventureSaveData(buffer);
            gmAdvData* data = static_cast<gmAdvData*>(static_cast<void*>(static_cast<u8*>(buffer) + static_cast<u32*>(buffer)[1]));
            if (!data->unk48A0.any()) {
                data->unk48A0.set(0);
                for (int i = 1; i < 33; i++) {
                    data->unk48A0.set(i);
                }
            }
            for (int i = 0; i < 35; i++) {
                if (data->unk48A0[i]) {
                    __typeof__(data->unk6F8[0][0])* saved = data->unk6F8[i];
                    for (int j = 0; j < 40; j++, saved++) {
                        if (saved->unk0 > 0) {
                            Vec2f pos(saved->m_x, saved->m_y);
                            muSealFigureWork* figure = &m_figures[m_numFigures];
                            muAdvSealRecord* rec;
                            int id = saved->unk0;
                            for (u32 k = 0; k < s_sealTask->m_winList.m_numItems; k++) {
                                muAdvSealRecord* item = s_sealTask->m_winList.m_items[k].m_data;
                                if (item->m_id == id) {
                                    rec = item;
                                    goto found;
                                }
                            }
                            rec = NULL;
                        found:
                            int slot = figure->muSealFigureStatus::add(rec, pos);
                            if (slot >= 0) {
                                figure->m_slotFlags[slot] = rec->m_isReusable == 0;
                                figure->make_order();
                                figure->m_drawOrder[figure->m_num - 1] = slot;
                                figure->muSealFigureWork::calcEff();
                            }
                        }
                    }
                    muSealFigureWork* figure = &m_figures[m_numFigures];
                    for (int j = 0; j < 96; j++) {
                        figure->m_savedEff[j] = figure->m_eff[j];
                    }
                    int chara = s_saveToChara[i];
                    if (chara == 3) {
                        if (!g_GameGlobal->m_advData->unk4898[chara]) {
                            chara = 4;
                        }
                    }
                    m_figures[m_numFigures].m_chara = chara + 1;
                    m_numFigures++;
                }
            }
            if (buffer != NULL) {
                gfHeapManager::free(buffer);
            }
        }
    }
    m_effect16940 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][2]));
    ec->setMdlPriority(m_effect16940, 0x77);
    ec->setParent(m_effect16940, task->m_effect1AF94, "pos00", false);
    ec->setMdlAnmIdx(m_effect16940, 1, 4);
    ec->setMdlTexpat(m_effect16940, 0);
    m_effect16944 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][3]));
    ec->setMdlPriority(m_effect16944, 0x11);
    ec->setParent(m_effect16944, task->m_effect1AF94, "pos01", false);
    ec->setMdlAnmIdx(m_effect16944, 1, 4);
    ec->setMdlTexpat(m_effect16944, 0);
    ec->setMdlAnmIdx(m_effect16944, 0, 0x11);
    if (task->m_padKind == 0) {
        m_effect16948 = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][4]));
        ec->setMdlPriority(m_effect16948, 0x77);
        ec->setParent(m_effect16948, task->m_effect1AF94, "pos02", false);
        ec->setMdlTexpat(m_effect16948, 0);
        ec->setMdlCalcMtx(m_effect16948, fn_27_2D56B4, task->m_modelPtr2[0]->m_scnMdl);
    } else {
        m_effect16948 = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        m_effect16A50[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][8]));
        ec->setMdlPriority(m_effect16A50[i], 0x78);
        if (task->m_padKind == 0) {
            ec->setParent(m_effect16A50[i], task->m_effect1AF94, "standN", false);
        } else {
            ec->setParent(m_effect16A50[i], task->m_effect1AFA0, "bgseat", false);
        }
        Vec3f rot(0.0f, 0.0f, 1.5707964f * static_cast<int>(i));
        ec->setRot(m_effect16A50[i], &rot);
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect16A50[i]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
    }
    for (u32 i = 0; i < 65; i++) {
        m_sealEffect[i] = ec->setEffect(static_cast<EfID>(s_effects[s_sealTask->m_padKind][7]));
        ec->setMdlPriority(m_sealEffect[i], i + 0x21);
        if (task->m_padKind == 0) {
            ec->setParent(m_sealEffect[i], task->m_effect1AF94, "standN", false);
        } else {
            ec->setParent(m_sealEffect[i], task->m_effect1AFA0, "bgseat", false);
        }
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[i]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
    }
    ec->setMdlPriority(m_sealEffect[64], 0x76);
    Vec3f pos(0.0f, 0.0f, 4.0f);
    ec->setPos(m_sealEffect[64], &pos);
    ec->setMdlAnmIdx(m_sealEffect[64], 5, 0x10);
    unk0 = unk4 = 0;
    unk8 = 0;
    m_curIdx = -1;
    unk16780 = -1;
    unk16784 = 0;
    m_previewKey = NULL;
    unk168F1 = 0;
    unk16790 = Vec2f(0.0f, 0.0f);
    unk16798 = Vec2f(0.0f, 0.0f);
    unk16788 = 0;
    unk1678C = 0.0f;
    unk167A0 = Vec2f(0.0f, 0.0f);
    task->m_winList.list_sort(task->m_padKind == 0 ? 2 : 0, 0);
    change_player_no(0);
    m_peelCount = 0;
    m_isFinish = false;
    for (int i = 0; i < 64;) {
        m_peelTimer[i++] = 0;
    }
}

void muAdvSealWinMount::enter() {
    if (unk16780 < 0) {
        int cur = m_curIdx;
        unk16788 = 0;
        unk1678C = 0.0f;
        unk167A0 = Vec2f(0.0f, 0.0f);
        m_curIdx = -1;
        if (cur == 0) {
            change_cur(0, 0, false);
        } else if (cur == 1) {
            change_cur(1, 0, false);
        } else {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            if (figure->m_num == 0) {
                change_cur(1, 0, false);
            } else {
                int row;
                for (int i = 0; i < 64; i++) {
                    if (figure->m_orderY[i] == figure->m_orderX[figure->m_num - 1]) {
                        row = i;
                        goto found;
                    }
                }
                row = 0;
            found:
                change_cur(row + 2, 0, false);
            }
        }
    } else {
        unk16788 = 2;
        unk1678C = 1.0f;
        muSealFigureWork* figure = &m_figures[m_curFigure];
        int slot = unk16780;
        int idx;
        for (int i = 0; i < figure->m_num; i++) {
            if (slot == figure->m_orderY[i]) {
                idx = i;
                goto foundSlot;
            }
        }
        idx = -1;
    foundSlot:
        change_cur(idx + 2, 0, true);
        int cur = m_curIdx;
        muAdvSealTask* task = s_sealTask;
        if (unk16780 < 0) {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            muAdvSealTask::set_info_anm((figure->m_slotFlags[figure->m_orderY[cur - 2]] & 0xF) == 0 ? 1 : 2);
        }
        {
            ecMgr* ec = g_ecMgr;
            s8 slot = m_figures[m_curFigure].m_orderY[cur - 2];
            unk168F2 = -1;
            ec->setMdlAnmIdx(m_sealEffect[slot], 0, 1);
        }
        {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            s8 slot = figure->m_orderY[cur - 2];
            figure->m_slotFlags[slot] |= 0x80;
            s_sealTask->unk1B004 = figure->m_entries[slot].m_pos;
            figure->calcEff();
        }
        unk0 = 1;
        unk1677C = 0x28;
        unk16788 = 0;
        task->unk6A6 = 0;
        {
            nw4r::g3d::ScnMdlSimple* obj = task->m_modelPtr1[0]->m_scnMdl;
            u32 isShown = task->unk6A6;
            if (obj != NULL) {
                u32 hidden = isShown == 0;
                setScnObjHidden(obj, hidden);
            }
        }
        if (m_curIdx >= 2) {
            ecMgr* ec = g_ecMgr;
            muSealFigureWork* figure = &m_figures[m_curFigure];
            s8 slot = figure->m_orderY[m_curIdx - 2];
            muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
            const muAdvSealRecord* rec = entry->m_seal;
            __typeof__(s_corners) corners = s_corners;
            for (u32 i = 0; i < 4; i++) {
                Vec3f pos(entry->m_pos.m_x + rec->m_width * corners.m_pos[i][0], entry->m_pos.m_y + rec->m_height * corners.m_pos[i][1], 4.0f);
                ec->setPos(m_effect16A50[i], &pos);
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect16A50[i]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 0);
                    }
                }
            }
        }
    }
}

void muAdvSealWinMount::change_cur(int cur, int dir, bool isNow) {
    // MATCH-ONLY: the comma expressions `(0, x)` and the locals declared up here only fix the register and stack order
    nw4r::g3d::ResMdl resMdl1;
    nw4r::g3d::ResMdl resMdl0;
    nw4r::g3d::ResMdl resMdl3;
    nw4r::g3d::ResMdl resMdl2;
    Matrix mtx1(true);
    Matrix mtx0(true);
    Vec3f base;
    Vec3f from;
    Vec3f to;
    Vec3f center;
    Vec3f entryPos;
    Vec3f scale;
    Vec3f cursorPos;
    Vec3f cursor;
    Vec3f scale1;
    Vec3f rot1;
    Vec3f pos1;
    Vec3f scale0;
    Vec3f rot0;
    Vec3f pos0;
    Vec3f offset;
    Vec3f trans;
    Vec3f scale3;
    Vec3f rot3;
    Vec3f pos3;
    Vec3f scale2;
    Vec3f rot2;
    Vec3f pos2;
    unk4 = 0;
    unk8 = 0;
    unk168F1 = 0;
    int i;
    muAdvSealTask* task;
    ecMgr* ec;
    task = (0, s_sealTask);
    ec = (0, g_ecMgr);
    for (int i = 0; i < m_figures[m_curFigure].m_num; i++) {
        ec->setMdlPriority(m_sealEffect[m_figures[m_curFigure].m_drawOrder[i]], i + 0x21);
    }
    if (cur >= 2) {
        const muSealFigureWork* figure = &m_figures[m_curFigure];
        int slot = (0, static_cast<int>(*(figure->m_orderY + cur - 2)));
        const muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
        muAdvSealRecord* rec = entry->m_seal;
        ec->setMdlPriority(m_sealEffect[slot], 0x75);
        if (s_sealTask->m_padKind == 0) {
            const char* name;
            nw4r::g3d::ScnMdlSimple* mdl;
            const Vec3f* pPos;
            const Vec3f* pRot;
            const Vec3f* pScale;
            name = "standN";
            mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
            pos0.set(0.0f, 0.0f, 0.0f);
            rot0.set(0.0f, 0.0f, 0.0f);
            scale0.set(1.0f, 1.0f, 1.0f);
            pPos = &pos0;
            pRot = &rot0;
            pScale = &scale0;
            resMdl0 = nw4r::g3d::ResMdl(mdl->m_resMdl);
            nw4r::g3d::ResNode node = resMdl0.GetResNode(name);
            fn_800613B8(&mtx0, mdl, node.GetID(), pScale, pRot, pPos);
            float z = mtx0.m[2][3];
            float y = mtx0.m[1][3];
            float x = mtx0.m[0][3];
            base.set(x, y, z);
        } else {
            const char* name;
            nw4r::g3d::ScnMdlSimple* mdl;
            const Vec3f* pPos;
            const Vec3f* pRot;
            const Vec3f* pScale;
            name = "bgseat";
            mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
            pos1.set(0.0f, 0.0f, 0.0f);
            rot1.set(0.0f, 0.0f, 0.0f);
            scale1.set(1.0f, 1.0f, 1.0f);
            pPos = &pos1;
            pRot = &rot1;
            pScale = &scale1;
            resMdl1 = nw4r::g3d::ResMdl(mdl->m_resMdl);
            nw4r::g3d::ResNode node = resMdl1.GetResNode(name);
            fn_800613B8(&mtx1, mdl, node.GetID(), pScale, pRot, pPos);
            float z = mtx1.m[2][3];
            float y = mtx1.m[1][3];
            float x = mtx1.m[0][3];
            base.set(x, y, z);
        }
        base.m_z += 4.0f;
        if (task->m_texMgr.isLoaded(m_texHandle[slot])) {
            for (int i = 0; i < 8; i++) {
                task->m_modelPtr0[i]->changeMaterialTex("lambert164", 0, static_cast<nw4r::g3d::ResFile*>(static_cast<void*>(task->m_texMgr.getTex(m_texHandle[slot]))));
            }
        } else {
            char name[0x80];
            strcpy(name, rec->m_key.m_name);
            name[strlen(name) - 6] = '\0';
            for (int i = 0; i < 8; i++) {
                MuObject* obj = (0, task->m_modelPtr0[i]);
                obj->changeMaterialTex(obj->m_resMdl.GetResMat((0, "lambert164")).ptr()->m_id, name, &task->unk678);
            }
            unk168F1 = 2;
        }
        if (task->m_padKind == 1 && m_curIdx == 0) {
            unk1678C = -0.5f;
            unk167A8 = 2;
        } else {
            for (int i = 0; i < 8; i++) {
                setMuObjHidden(task->m_modelPtr0[i], 0);
            }
            entryPos.set(entry->m_pos.m_x, entry->m_pos.m_y, 0.0f);
            Vec3fAdd(&center, &entryPos, &base);
            __typeof__(s_outline) offsets = s_outline;
            int n[1]; // MATCH-ONLY: a one-element array gives the counter a saved register
            for (n[0] = 0; n[0] < 8; n[0]++) {
                float y = offsets.m_pos[n[0]][1];
                float x = offsets.m_pos[n[0]][0];
                offset.set(x, y, 0.0f);
                Vec3fAdd(&trans, &offset, &center);
                s_sealTask->m_modelPtr0[n[0]]->setTrans(&trans);
            }
            unk167A8 = 0;
        }
        for (int i = 0; i < 8; i++) {
            scale.set(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
            task->m_modelPtr0[i]->setObjScale(&scale);
        }
        if (unk16784 == 0) {
            task->unk6A6 = 1;
            {
                nw4r::g3d::ScnMdlSimple* obj = task->m_modelPtr1[0]->m_scnMdl;
                u32 isShown = task->unk6A6;
                if (obj != NULL) {
                    u32 hidden = isShown == 0;
                    setScnObjHidden(obj, hidden);
                }
            }
            cursor.set(unk16790.m_x, unk16790.m_y, 0.0f);
            Vec3fAdd(&cursorPos, &cursor, &base);
            task->m_modelPtr1[0]->setTrans(&cursorPos);
            unk16798 = Vec2f(entry->m_pos.m_x, entry->m_pos.m_y + rec->m_centerY / 10.0f);
            if (unk16788 != 2) {
                unk167A0 = unk16798 - unk16790;
                if (unk167A0.m_x * unk167A0.m_x + unk167A0.m_y * unk167A0.m_y > 0.1f) {
                    unk167A0.normalize();
                } else if (dir != 0) {
                    unk167A0.m_x = unk167A0.m_y = 0.0f;
                    if (dir & 1) {
                        unk167A0.m_x = -1.0f;
                    } else if (dir & 2) {
                        unk167A0.m_x = 1.0f;
                    }
                    if (dir & 8) {
                        unk167A0.m_y = 1.0f;
                    } else if (dir & 4) {
                        unk167A0.m_y = -1.0f;
                    }
                    unk167A0.normalize();
                }
                unk167A0 *= 2.0f;
            } else {
                if (unk167A0.m_x * unk167A0.m_x + unk167A0.m_y * unk167A0.m_y < 0.25f) {
                    Vec2f diff = unk16798 - unk16790;
                    if (diff.m_x * diff.m_x + diff.m_y * diff.m_y > 0.1f) {
                        diff.normalize();
                    }
                    unk167A0 *= 0.5f;
                    unk167A0 += diff * 2.0f * 0.5f;
                }
            }
            unk16788 = 2;
            if (unk16780 < 0) {
                muSealFigureWork* figure = &m_figures[m_curFigure];
                muAdvSealTask::set_info_anm((figure->m_slotFlags[*(figure->m_orderY + cur - 2)] & 0xF) == 0 ? 3 : 4);
            }
            int i;
            for (i = 0; i < task->m_winList.m_numItems; i++) {
                if (task->m_winList.m_items[i].m_data == rec) {
                    break;
                }
            }
            if (i < task->m_winList.m_numItems) {
                muAdvSealTask::set_info(rec, task->m_winList.m_items[i].m_count);
            } else {
                muAdvSealTask::set_info(NULL, -1);
            }
        } else {
            unk16788 = 0;
        }
    } else {
        for (int i = 0; i < 8; i++) {
            setMuObjHidden(task->m_modelPtr0[i], 1);
        }
        if (unk16784 == 0) {
            Matrix mtx3(true);
            Matrix mtx2(true);
            unk16788 = 3;
            task->get_cur_base(&from.m_x, &from.m_y, cur);
            from.m_z = 0.0f;
            if (s_sealTask->m_padKind == 0) {
                const char* name;
                nw4r::g3d::ScnMdlSimple* mdl;
                const Vec3f* pPos;
                const Vec3f* pRot;
                const Vec3f* pScale;
                name = "standN";
                mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
                pos2.set(0.0f, 0.0f, 0.0f);
                rot2.set(0.0f, 0.0f, 0.0f);
                scale2.set(1.0f, 1.0f, 1.0f);
                pPos = &pos2;
                pRot = &rot2;
                pScale = &scale2;
                resMdl2 = nw4r::g3d::ResMdl(mdl->m_resMdl);
                nw4r::g3d::ResNode node = resMdl2.GetResNode(name);
                fn_800613B8(&mtx2, mdl, node.GetID(), pScale, pRot, pPos);
                float z = mtx2.m[2][3];
                float y = mtx2.m[1][3];
                float x = mtx2.m[0][3];
                to.set(x, y, z);
            } else {
                const char* name;
                nw4r::g3d::ScnMdlSimple* mdl;
                const Vec3f* pPos;
                const Vec3f* pRot;
                const Vec3f* pScale;
                name = "bgseat";
                mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
                pos3.set(0.0f, 0.0f, 0.0f);
                rot3.set(0.0f, 0.0f, 0.0f);
                scale3.set(1.0f, 1.0f, 1.0f);
                pPos = &pos3;
                pRot = &rot3;
                pScale = &scale3;
                resMdl3 = nw4r::g3d::ResMdl(mdl->m_resMdl);
                nw4r::g3d::ResNode node = resMdl3.GetResNode(name);
                fn_800613B8(&mtx3, mdl, node.GetID(), pScale, pRot, pPos);
                float z = mtx3.m[2][3];
                float y = mtx3.m[1][3];
                float x = mtx3.m[0][3];
                to.set(x, y, z);
            }
            to.m_z += 4.0f;
            Vec3fSub(&to, &to, &from);
            unk16798.m_x = -to.m_x;
            unk16798.m_y = -to.m_y;
            unk167A0 = unk16798 - unk16790;
            if (unk167A0.m_x * unk167A0.m_x + unk167A0.m_y * unk167A0.m_y > 0.1f) {
                unk167A0.normalize();
            }
            unk167A0 *= 2.0f;
            muAdvSealTask::set_info_anm(-1);
            if (cur == 1) {
                enum { Info_Pad0 = 0x25, Info_Pad1 = 0x26 }; // HYPOTHESIS: names and enum; MATCH-ONLY: keeps the branches
                muAdvSealTask::set_info(NULL, task->m_padKind == 0 ? Info_Pad0 : Info_Pad1);
                if (task->m_padKind == 1 && m_curIdx == 0) {
                    unk16798.m_x = -10.0f;
                    unk16798.m_y = 13.7f;
                }
            } else if (task->m_padKind == 0) {
                muAdvSealTask::set_info(NULL, 0x17);
            } else {
                muAdvSealTask::set_info(NULL, 0x24);
                if (cur == 0) {
                    unk1678C = 0.0f;
                }
            }
        }
    }
    if (task->m_padKind == 1 && cur != m_curIdx) {
        if (cur == 0) {
            s_sealTask->m_infoAnmState = 3;
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, s_sealTask->m_infoAnmState, 1);
            ec->setMdlEnableUpdate(task->m_effect1AFA0, true, 1);
            ec->setMdlFrame(task->m_effect1AFA0, 0.0f, 1);
        } else if (m_curIdx == 0) {
            s_sealTask->m_infoAnmState = 2;
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, s_sealTask->m_infoAnmState, 1);
            ec->setMdlEnableUpdate(task->m_effect1AFA0, false, 1);
            ec->setMdlFrame(task->m_effect1AFA0, 0.0f, 1);
        }
    }
    m_curIdx = cur;
    if (isNow) {
        unk16790 = unk16798;
        unk167A0 = Vec2f(0.0f, 0.0f);
    }
}

bool muAdvSealWinMount::paste_start(u32 id, bool isRandom) {
    Vec2f pos;
    if (isRandom) {
        int num = m_figures[m_curFigure].m_num;
        if (num <= 0) {
            float angle = 6.2831855f * randf();
            pos.m_x = sin(angle);
            pos.m_y = cos(angle);
            pos *= 16.2f;
        } else {
            int n = num * randf();
            muSealFigureWork* figure = &m_figures[m_curFigure];
            if (n >= figure->m_num) {
                n = 0;
            }
            s8 slot = figure->m_orderY[n];
            muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
            pos = entry->m_pos;
        }
    } else {
        pos = Vec2f(0.0f, 0.0f);
    }
    int slot;
    {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        muAdvSealRecord* rec;
        for (u32 i = 0; i < s_sealTask->m_winList.m_numItems; i++) {
            muAdvSealRecord* data = s_sealTask->m_winList.m_items[i].m_data;
            if (data->m_id == id) {
                rec = data;
                goto found;
            }
        }
        rec = NULL;
    found:
        slot = figure->add(rec, pos);
        if (slot >= 0) {
            figure->m_slotFlags[slot] = 0;
            figure->make_order();
            figure->m_drawOrder[figure->m_num - 1] = slot;
            figure->muSealFigureWork::calcEff();
        }
    }
    if (slot >= 0) {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
        const muAdvSealRecord* rec = entry->m_seal;
        muAdvSealTask* task = s_sealTask;
        if (rec != NULL) {
            if (task->m_winList.add_seal_num(id, -1)) {
                ecMgr* ec = g_ecMgr;
                task->m_texMgr.un_regist(&m_texHandle[slot]);
                m_texHandle[slot] = task->m_texMgr.regist(&rec->m_key);
                m_texState[slot] = 1;
                {
                    ecMgr* ec = g_ecMgr;
                    muAdvSealTask* task = s_sealTask;
                    if (task->m_texMgr.isLoaded(m_texHandle[slot])) {
                        fn_80060A18(ec, m_sealEffect[slot], "tmp_lambert86", 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
                        fn_80060A18(ec, m_sealEffect[slot], "tmp_lambert87", 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
                        m_texState[slot] = 0;
                    } else if (rec != NULL) {
                        u32 effect = m_sealEffect[slot];
                        char name[0x80];
                        strcpy(name, rec->m_key.m_name);
                        name[strlen(name) - 6] = '\0';
                        fn_8006097C(g_ecMgr, effect, "tmp_lambert86", name, &task->unk678, 1);
                        fn_8006097C(g_ecMgr, effect, "tmp_lambert87", name, &task->unk678, 1);
                        m_texState[slot] = 2;
                    }
                }
                Vec3f trans(entry->m_pos.m_x, entry->m_pos.m_y, 4.0f);
                ec->setPos(m_sealEffect[slot], &trans);
                Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
                ec->setScl(m_sealEffect[slot], &scale);
                unk168F2 = 3;
                ec->setMdlAnmIdx(m_sealEffect[slot], unk168F2, 0x10);
                ec->setMdlAnmIdx(m_sealEffect[slot], 0, 1);
                {
                    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[slot]);
                    if (obj != NULL) {
                        setScnObjHidden(obj, 0);
                    }
                }
                unk16780 = slot;
                unk16784 = isRandom ? 0x78 : 0;
                return true;
            }
            if (!isRandom) {
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            }
        }
        {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            if (slot >= 0) {
                int num = figure->m_num;
                int i;
                for (i = 0; i < num; i++) {
                    if (slot == figure->m_drawOrder[i]) {
                        break;
                    }
                }
                if (i < num) {
                    int last = num - 1;
                    for (; i < last; i++) {
                        figure->m_drawOrder[i] = figure->m_drawOrder[i + 1];
                    }
                    figure->m_drawOrder[i] = slot;
                }
                figure->m_drawOrder[figure->m_num] = -1;
                figure->del(slot);
                figure->make_order();
            }
        }
    }
    return false;
}

int muAdvSealWinMount::delete_seal(int slot, int isPeel, int se) {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    {
        int idx = m_curIdx - 2;
        muSealFigureWork* figure = &m_figures[m_curFigure];
        if ((figure->m_slotFlags[figure->m_orderY[idx]] & 0xF) == 0) {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            s8 cur = figure->m_orderY[idx];
            muSealFigureStatus::Entry* entry = cur < 0 ? NULL : &figure->m_entries[cur];
            task->m_winList.add_seal_num(entry->m_seal->m_id, 1);
            isPeel = 0;
        }
    }
    {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        if (slot >= 0) {
            int num = figure->m_num;
            int i;
            for (i = 0; i < num; i++) {
                if (slot == figure->m_drawOrder[i]) {
                    break;
                }
            }
            if (i < num) {
                int last = num - 1;
                for (; i < last; i++) {
                    figure->m_drawOrder[i] = figure->m_drawOrder[i + 1];
                }
                figure->m_drawOrder[i] = slot;
            }
            figure->m_drawOrder[figure->m_num] = -1;
            figure->del(slot);
            figure->make_order();
        }
    }
    m_figures[m_curFigure].make_order();
    do {
        if (isPeel != 0) {
            bool isPeeling;
            if (slot < 0 || static_cast<u32>(slot) >= 64 || m_peelTimer[slot] != 0) {
                isPeeling = false;
            } else {
                g_ecMgr->setMdlAnmIdx(m_sealEffect[slot], 6, 0x11);
                m_peelTimer[slot] = 1;
                m_peelCount++;
                isPeeling = true;
            }
            if (isPeeling) {
                break;
            }
        }
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[slot]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        task->m_texMgr.un_regist(&m_texHandle[slot]);
        m_texState[slot] = 0;
    } while (0);
    switch (se) {
    case 0:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        break;
    case 1:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
        break;
    case 2:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        break;
    }
    int near = -1;
    float nearDist = 99999.9f * 99999.9f;
    for (int i = m_figures[m_curFigure].m_num - 1; i >= 0; i--) {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        s8 cur = figure->m_orderY[i];
        muSealFigureStatus::Entry* entry = cur < 0 ? NULL : &figure->m_entries[cur];
        Vec2f diff;
        unk16790.sub(&(entry->m_pos + Vec2f(0.0f, entry->m_seal->m_centerY / 10.0f)), &diff);
        float dist = diff.lengthSq();
        if (nearDist > dist) {
            nearDist = dist;
            near = i;
        }
    }
    return near + 2;
}

void muAdvSealWinMount::peel_update() {
    // MATCH-ONLY: the comma expressions `(0, x)` and the locals declared up here only fix the register and stack order
    u32 i;
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    if (!m_isFinish) {
        int priority = 0x60;
        for (i = 0; i < 64; i++) {
            if (m_peelTimer[i] == 0) {
                continue;
            }
            m_peelTimer[i]++;
            ec->setMdlPriority(m_sealEffect[i], priority);
            priority--;
            if (m_peelTimer[i] < 0x78) {
                gfModelAnimation* anim = fn_80060858(ec, m_sealEffect[i]);
                if (anim != NULL) {
                    u16 animLength = (0, anim->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength);
                    if (anim->m_anmObjChrRes->GetFrame() < animLength) {
                        continue;
                    }
                }
            }
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[i]);
                if (obj != NULL) {
                    setScnObjHidden(obj, 1);
                }
            }
            task->m_texMgr.un_regist(&m_texHandle[i]);
            m_texState[i] = 0;
            m_peelTimer[i] = 0;
            m_peelCount--;
        }
    } else {
        for (i = 0; i < 64; i++) {
            if (m_peelTimer[i] == 0) {
                continue;
            }
            m_peelTimer[i]++;
            if (m_peelTimer[i] <= 0xB4) {
                if (m_peelTimer[i] == 0xB4) {
                    ec->setMdlAnmIdx(m_sealEffect[i], 4, 1);
                }
            } else {
                if (m_peelTimer[i] < 0xF0) {
                    gfModelAnimation* anim = fn_80060858(ec, m_sealEffect[i]);
                    if (anim != NULL) {
                        u16 animLength = (0, anim->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength);
                        if (anim->m_anmObjChrRes->GetFrame() < animLength) {
                            continue;
                        }
                    }
                }
                m_peelTimer[i] = 0;
                m_peelCount--;
            }
        }
    }
}

void muAdvSealWinMount::finish_start() {
    m_peelCount = 0;
    for (int i = 0; i < 64;) {
        m_peelTimer[i++] = 0;
    }
    for (int i = 0; i < m_figures[m_curFigure].m_num; i++) {
        if (m_figures[m_curFigure].m_drawOrder[i] >= 0) {
            m_peelTimer[m_figures[m_curFigure].m_drawOrder[i]] = static_cast<s8>(179.0f - (static_cast<float>(i) + 8.0f * randf()));
            m_peelCount++;
        }
    }
    m_isFinish = true;
}

int muAdvSealWinMount::change_player_no(int move) {
    muAdvSealTask* task = s_sealTask;
    ecMgr* ec = g_ecMgr;
    if (task->m_padKind == 0) {
        char face[0x80];
        char name[0x80];
        m_curFigure += move;
        if (m_curFigure < 0) {
            m_curFigure = m_numFigures - 1;
        } else if (m_curFigure >= m_numFigures) {
            m_curFigure = 0;
        }
        int chara = m_figures[m_curFigure].m_chara - 1;
        switch (chara) {
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
            sprintf(face, "MenSelchrChrFace.028");
            sprintf(name, "MenSelchrChrNmS.028");
            break;
        default:
            sprintf(face, "MenSelchrChrFace.%03d", muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(chara)) + 1);
            sprintf(name, "MenSelchrChrNmS.%03d", muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(m_figures[m_curFigure].m_chara - 1)) + 1);
            break;
        }
        if (task->unk670.GetResTex(face).IsValid()) {
            MuObject* obj = task->m_modelPtr2[0];
            obj->changeMaterialTex(obj->m_resMdl.GetResMat("Face02").ptr()->m_id, face, &task->unk670);
            obj = task->m_modelPtr2[1];
            obj->changeMaterialTex(obj->m_resMdl.GetResMat("Face02").ptr()->m_id, face, &task->unk670);
        }
        if (task->unk670.GetResTex(name).IsValid()) {
            MuObject* obj = task->m_modelPtr2[0];
            obj->changeMaterialTex(obj->m_resMdl.GetResMat("Face03").ptr()->m_id, name, &task->unk670);
            obj = task->m_modelPtr2[1];
            obj->changeMaterialTex(obj->m_resMdl.GetResMat("Face03").ptr()->m_id, name, &task->unk670);
        }
        ec->setMdlFrame(m_effect16948, 0.0f, 0x11);
        ec->setMdlFrame(task->m_effect1AFE8, 0.0f, 0x11);
    }
    task->m_winList.list_sort(-1, -1);
    for (int i = 0; i < 64; i++) {
        task->m_texMgr.un_regist(&m_texHandle[i]);
    }
    for (int i = 0; i < 64; i++) {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        const muAdvSealRecord* rec = (i < 0 ? NULL : &figure->m_entries[i])->m_seal;
        bool isFound;
        if (rec != NULL) {
            u32 j;
            muAdvSealTexMgr::Entry* tex = task->m_texMgr.m_entries;
            for (j = 0; j < 65; j++, tex++) {
                if (tex->m_key != NULL && tex->m_key->m_id == rec->m_key.m_id) {
                    break;
                }
            }
            if (j < 65) {
                isFound = true;
                goto checked;
            }
        }
        isFound = false;
    checked:
        if (isFound) {
            m_texHandle[i] = task->m_texMgr.regist(&(i < 0 ? NULL : &figure->m_entries[i])->m_seal->m_key);
            m_texState[i] = 1;
        } else {
            m_texState[i] = 0;
        }
    }
    for (int i = 0; i < 64; i++) {
        if (m_texState[i] == 0) {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            const muAdvSealRecord* rec = (i < 0 ? NULL : &figure->m_entries[i])->m_seal;
            if (rec != NULL) {
                m_texHandle[i] = task->m_texMgr.regist(&rec->m_key);
                m_texState[i] = 1;
            }
        }
    }
    redraw_seal();
    int cur = m_curIdx;
    if (cur >= 2) {
        int near = -1;
        float nearDist = 99999.9f * 99999.9f;
        {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            int i = figure->m_num - 1;
            if (i >= 0) {
                for (; i >= 0; i--) {
                    s8 slot = figure->m_orderY[i];
                    muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
                    Vec2f diff;
                    unk16790.sub(&(entry->m_pos + Vec2f(0.0f, entry->m_seal->m_centerY / 10.0f)), &diff);
                    float dist = diff.lengthSq();
                    if (nearDist > dist) {
                        nearDist = dist;
                        near = i;
                    }
                }
            }
        }
        cur = near + 2;
    }
    return cur;
}

bool muAdvSealWinMount::cur_mv(int* cur, u32 buttons) {
    muAdvSealTask* task = s_sealTask;
    int i;
    int near = -1;
    float nearDist = 99999.9f * 99999.9f;
    Vec2f from;
    if (*cur >= 2) {
        muSealFigureWork* figure = &m_figures[m_curFigure];
        s8 slot = figure->m_orderY[*cur - 2];
        muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
        from = entry->m_pos + Vec2f(0.0f, entry->m_seal->m_centerY / 10.0f);
    } else {
        if ((buttons & 1) || (*cur == 0 && (buttons & 4)) || (*cur == 1 && (buttons & 8))) {
            return *cur != -1;
        }
        if (buttons & 2) {
            if (*cur == 0 && task->m_padKind == 1) {
                return *cur != -1;
            }
            if (m_figures[m_curFigure].m_num == 0) {
                *cur = -1;
                return false;
            }
        }
        task->get_cur_base(&from.m_x, &from.m_y, *cur);
    }
    for (i = m_figures[m_curFigure].m_num + 1; i >= 0; i--) {
        if (i == *cur) {
            continue;
        }
        if (i < 2 && near >= 2 && *cur < 2) {
            continue;
        }
        Vec2f to;
        if (static_cast<u32>(i) <= 1) {
            task->get_cur_base(&to.m_x, &to.m_y, i);
        } else if (i >= 2) {
            muSealFigureWork* figure = &m_figures[m_curFigure];
            s8 slot = figure->m_orderY[i - 2];
            muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
            to = entry->m_pos + Vec2f(0.0f, entry->m_seal->m_centerY / 10.0f);
        } else {
            continue;
        }
        to.m_x = to.m_x - from.m_x;
        to.m_y = to.m_y - from.m_y;
        if (buttons & 0xC) {
            if (*cur >= 2 && fabs(to.m_x) > fabs(to.m_y)) {
                continue;
            }
            if ((buttons & 4) && to.m_y > 0.0f) {
                continue;
            }
            if ((buttons & 8) && to.m_y < 0.0f) {
                continue;
            }
        }
        if (buttons & 3) {
            if (*cur >= 2 && nw4r::math::FAbs(to.m_x) < nw4r::math::FAbs(to.m_y)) {
                continue;
            }
            if ((buttons & 1) && to.m_x > 0.0f) {
                continue;
            }
            if ((buttons & 2) && to.m_x < 0.0f) {
                continue;
            }
        }
        float dist = to.m_x * to.m_x + to.m_y * to.m_y;
        if (dist <= 0.01f) {
            if (((near == -1 || i > near) && i < *cur && ((buttons & 1) || (buttons & 8)))
                || ((near == -1 || i < near) && i > *cur && ((buttons & 2) || (buttons & 4)))) {
                nearDist = dist;
                near = i;
            }
        } else if (nw4r::math::FAbs(nearDist - dist) < 0.01f) {
            if (((near == -1 || i > near) && ((buttons & 1) || (buttons & 8)))
                || ((near == -1 || i < near) && ((buttons & 2) || (buttons & 4)))) {
                nearDist = dist;
                near = i;
            }
        } else if (nearDist > dist) {
            nearDist = dist;
            near = i;
        }
    }
    if (near == -1) {
        if (buttons & 2) {
            *cur = -1;
        } else if (*cur >= 2) {
            if (buttons & 4) {
                *cur = 0;
            } else if (buttons & 8) {
                *cur = 1;
            } else if (buttons & 1) {
                enum { CUR_A, CUR_B }; // HYPOTHESIS: names. MATCH-ONLY: plain 0 and 1 are compiled without the branches.
                *cur = from.m_y >= 0.0f ? CUR_A : CUR_B;
            }
        }
    } else {
        *cur = near;
    }
    return *cur != -1;
}

void muAdvSealWinMount::redraw_seal() {
    // MATCH-ONLY: the comma expressions `(0, x)` and the locals declared up here only fix the register and stack order
    int i;
    ecMgr* ec;
    const muAdvSealRecord* rec;
    ec = g_ecMgr;
    for (int i = 0; i < 64; i++) {
        nw4r::g3d::ScnMdlSimple* mdl = (0, fn_800607C8(ec, m_sealEffect[i]));
        if (mdl != NULL) {
            setScnObjHidden(mdl, 1);
        }
    }
    for (i = 0; i < m_figures[m_curFigure].m_num; i++) {
        muSealFigureWork* work = &m_figures[m_curFigure];
        int slot = (0, static_cast<int>(m_figures[m_curFigure].m_orderY[i]));
        muSealFigureStatus::Entry* entry = (0, slot < 0 ? NULL : &work->m_entries[slot]);
        rec = entry->m_seal;
        if (rec != NULL) {
            {
                ecMgr* ec2 = (0, g_ecMgr);
                muAdvSealTask* task = (0, s_sealTask);
                if (m_texState[slot] != 0) {
                    if (task->m_texMgr.isLoaded(m_texHandle[slot])) {
                        fn_80060A18(ec2, m_sealEffect[slot], "tmp_lambert86", 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
                        fn_80060A18(ec2, m_sealEffect[slot], "tmp_lambert87", 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
                        m_texState[slot] = 0;
                    } else if (m_texState[slot] != 2 && rec != NULL) {
                        u32 effect = m_sealEffect[slot];
                        char name[0x80];
                        strcpy(name, rec->m_key.m_name);
                        name[strlen(name) - 6] = '\0';
                        fn_8006097C(g_ecMgr, effect, "tmp_lambert86", name, &task->unk678, 1);
                        fn_8006097C(g_ecMgr, effect, "tmp_lambert87", name, &task->unk678, 1);
                        m_texState[slot] = 2;
                    }
                }
            }
            Vec3f pos(entry->m_pos.m_x, entry->m_pos.m_y, 4.0f);
            ec->setPos(m_sealEffect[slot], &pos);
            Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
            ec->setScl(m_sealEffect[slot], &scale);
            muSealFigureWork* figure = &m_figures[m_curFigure];
            ec->setMdlAnmIdx(m_sealEffect[slot], (figure->m_slotFlags[figure->m_orderY[i]] & 0xF) == 0 ? 0 : 2, 0x10);
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[slot]);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
            ec->setMdlAnmIdx(m_sealEffect[slot], 0, 1);
        } else {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[slot]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
    }
}

void muAdvSealWinMount::set_preview(const muAdvSealRecord* rec) {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    if (rec != NULL) {
        if (m_previewKey != rec) {
            m_previewKey = rec;
            task->m_texMgr.un_regist(&m_texHandle[64]);
            m_texHandle[64] = task->m_texMgr.regist(&rec->m_key);
            m_texState[64] = 1;
            // MATCH-ONLY: the original gets the manager and the task again here
            {
                ecMgr* texEc = g_ecMgr;
                muAdvSealTask* texTask = s_sealTask;
                if (texTask->m_texMgr.isLoaded(m_texHandle[64])) {
                    fn_80060A18(texEc, m_sealEffect[64], "tmp_lambert86", 0, texTask->m_texMgr.getTex(m_texHandle[64]), 0);
                    fn_80060A18(texEc, m_sealEffect[64], "tmp_lambert87", 0, texTask->m_texMgr.getTex(m_texHandle[64]), 0);
                    m_texState[64] = 0;
                } else if (rec != NULL) {
                    set_preview(m_sealEffect[64], rec, &texTask->unk678);
                    m_texState[64] = 2;
                }
            }
            Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
            ec->setScl(m_sealEffect[64], &scale);
            {
                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[64]);
                if (obj != NULL) {
                    setScnObjHidden(obj, 0);
                }
            }
            ec->setMdlAnmIdx(m_sealEffect[64], 0, 1);
        }
    } else {
        task->m_texMgr.un_regist(&m_texHandle[64]);
        m_texState[64] = 0;
        {
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[64]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
        }
        m_previewKey = NULL;
    }
}

void muAdvSealWinMount::update(u32 held, u32 trigger, const gfPadStatus* pad, int isActive, u32* isLeave) {
    muAdvSealTask* task = s_sealTask;
    ecMgr* ec = g_ecMgr;
    bool isPicked = false;
    if (isActive != 0 && unk4 != 0) {
        int state;
        if (unk16784 > 0) {
            state = -3;
        } else {
            state = task->m_notice.input(held, trigger);
        }
        if (state != 0) {
            switch (unk0) {
            case 1:
                if (m_curIdx != 0) {
                    muSealFigureWork* figure = &m_figures[m_curFigure];
                    int slot = figure->m_orderY[m_curIdx - 2];
                    muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
                    u32 isOver = 0;
                    int result = 0;
                    if (state == -3) {
                        if (unk16784 == 0) {
                            u32 buttons = pad->m_buttonsCurrentFrame2.bits;
                            Vec2f move(0.0f, 0.0f);
                            if (buttons & 1) {
                                move.m_x -= 0.5f;
                            } else if (buttons & 2) {
                                move.m_x += 0.5f;
                            }
                            if (buttons & 4) {
                                move.m_y -= 0.5f;
                            } else if (buttons & 8) {
                                move.m_y += 0.5f;
                            }
                            {
                                s8 stick = pad->m_stickX;
                                s8 length = stick;
                                if (length < 0) {
                                    length = -length;
                                }
                                if (length > 0x20) {
                                    if (static_cast<float>(stick) > 0.0f) {
                                        move.m_x += (1.0f / 48.0f) * (stick - 0x20);
                                    } else {
                                        move.m_x += (1.0f / 48.0f) * (stick + 0x20);
                                    }
                                }
                            }
                            {
                                s8 stick = pad->m_stickY;
                                s8 length = stick;
                                if (length < 0) {
                                    length = -length;
                                }
                                if (length > 0x20) {
                                    if (static_cast<float>(stick) > 0.0f) {
                                        move.m_y += (1.0f / 48.0f) * (stick - 0x20);
                                    } else {
                                        move.m_y += (1.0f / 48.0f) * (stick + 0x20);
                                    }
                                }
                            }
                            entry->m_pos += move;
                            if (move.m_x * move.m_x + move.m_y * move.m_y > 0.0f) {
                                unk1677C = 0x28;
                            } else if (unk1677C > -0x3C) {
                                unk1677C--;
                            }
                        } else {
                            unk1677C = 0;
                        }
                        if (task->m_padKind == 0) {
                            const muAdvSealRecord* rec = entry->m_seal;
                            int count = 0x100;
                            int i;
                            do {
                                const Vec2f* points = rec->m_points;
                                for (i = 0; i < rec->m_numPoints; i++, points++) {
                                    Vec2f point;
                                    point = *points;
                                    Vec2f pos = point + entry->m_pos;
                                    if (pos.m_x * pos.m_x + pos.m_y * pos.m_y > 16.2f * 16.2f) {
                                        pos.normalize();
                                        pos *= 16.075f;
                                        Vec2f diff;
                                        diff = *points;
                                        entry->m_pos = pos - diff;
                                        break;
                                    }
                                }
                                count--;
                            } while (count > 0 && i < rec->m_numPoints);
                        } else {
                            const muAdvSealRecord* rec = entry->m_seal;
                            if (entry->m_pos.m_x + (rec->m_width - rec->m_centerX) / 10.0f > 17.9f) {
                                entry->m_pos.m_x = 17.9f - (rec->m_width - rec->m_centerX) / 10.0f;
                            } else if (entry->m_pos.m_x - rec->m_centerX / 10.0f < -17.9f) {
                                entry->m_pos.m_x = -17.9f + rec->m_centerX / 10.0f;
                            }
                            if (entry->m_pos.m_y + (rec->m_height - rec->m_centerY) / 10.0f > 13.6f) {
                                entry->m_pos.m_y = 13.6f - (rec->m_height - rec->m_centerY) / 10.0f;
                            } else if (entry->m_pos.m_y - rec->m_centerY / 10.0f < -13.6f) {
                                entry->m_pos.m_y = -13.6f + rec->m_centerY / 10.0f;
                            }
                        }
                        if (task->m_padKind == 0 && m_figures[m_curFigure].m_num > 1) {
                            u8 isHit[64];
                            const muAdvSealRecord* rec = entry->m_seal;
                            Vec2f* points = static_cast<Vec2f*>(gfHeapManager::calloc(static_cast<Heaps::HeapType>(0xC), rec->m_numPoints * sizeof(Vec2f)));
                            int num = m_figures[m_curFigure].m_num;
                            for (int i = 0; i < num; i++) {
                                isHit[i] = false;
                            }
                            if (points != NULL) {
                                const Vec2f* in = rec->m_points;
                                Vec2f* out = points;
                                for (int i = 0; i < rec->m_numPoints; i++, in++, out++) {
                                    out->m_x = in->m_x + entry->m_pos.m_x;
                                    out->m_y = in->m_y + entry->m_pos.m_y;
                                }
                                float range[4];
                                range[0] = entry->m_pos.m_x + (rec->m_width - rec->m_centerX) / 10.0f;
                                range[2] = entry->m_pos.m_x - rec->m_centerX / 10.0f;
                                range[1] = entry->m_pos.m_y + (rec->m_height - rec->m_centerY) / 10.0f;
                                range[3] = entry->m_pos.m_y - rec->m_centerY / 10.0f;
                                for (int i = 0; i < m_figures[m_curFigure].m_num; i++) {
                                    s8 otherSlot = m_figures[m_curFigure].m_orderY[i];
                                    if (otherSlot != slot) {
                                        muSealFigureStatus::Entry* other = otherSlot < 0 ? NULL : &m_figures[m_curFigure].m_entries[otherSlot];
                                        const muAdvSealRecord* otherRec = other->m_seal;
                                        if ((entry->m_pos - other->m_pos).lengthSq() <= 0.1f) {
                                            isHit[i] = true;
                                        } else if (!(range[0] < other->m_pos.m_x - otherRec->m_centerX / 10.0f)
                                            && !(range[2] > other->m_pos.m_x + (otherRec->m_width - otherRec->m_centerX) / 10.0f)
                                            && !(range[1] < other->m_pos.m_y - otherRec->m_centerY / 10.0f)
                                            && !(range[3] > other->m_pos.m_y + (otherRec->m_height - otherRec->m_centerY) / 10.0f)) {
                                            Vec2f* otherPoints = static_cast<Vec2f*>(gfHeapManager::calloc(static_cast<Heaps::HeapType>(0xC), otherRec->m_numPoints * sizeof(Vec2f)));
                                            if (otherPoints != NULL) {
                                                const Vec2f* in = otherRec->m_points;
                                                Vec2f* out = otherPoints;
                                                for (int j = 0; j < otherRec->m_numPoints; j++, in++, out++) {
                                                    out->m_x = in->m_x + other->m_pos.m_x;
                                                    out->m_y = in->m_y + other->m_pos.m_y;
                                                }
                                                isHit[i] = isPuttingOn(points, rec->m_numPoints, otherPoints, otherRec->m_numPoints, true);
                                                if (otherPoints != NULL) {
                                                    gfHeapManager::free(otherPoints);
                                                }
                                            }
                                        }
                                    }
                                }
                                if (points != NULL) {
                                    gfHeapManager::free(points);
                                }
                            }
                            for (int i = 0; i < m_figures[m_curFigure].m_num; i++) {
                                if (isHit[i]) {
                                    if (unk1677C <= 0) {
                                        s8 otherSlot = m_figures[m_curFigure].m_orderY[i];
                                        muSealFigureStatus::Entry* other = otherSlot < 0 ? NULL : &m_figures[m_curFigure].m_entries[otherSlot];
                                        Vec2f diff = entry->m_pos - other->m_pos;
                                        if (diff.m_x * diff.m_x + diff.m_y * diff.m_y > 0.0f) {
                                            diff.normalize();
                                        } else {
                                            float angle = 2.0f * (3.1415927f * randf());
                                            diff.m_x = sin(angle);
                                            diff.m_y = cos(angle);
                                        }
                                        entry->m_pos += diff * 0.75f;
                                    }
                                    isOver = 1;
                                }
                            }
                            if (isOver == 1) {
                                if (unk1677C <= -0x3C) {
                                    Vec2f diff = task->unk1B004 - entry->m_pos;
                                    if (diff.m_x * diff.m_x + diff.m_y * diff.m_y > 0.0f) {
                                        diff.normalize();
                                    }
                                    entry->m_pos += diff * 0.75f * 1.25f;
                                }
                                if (unk168F2 != 1) {
                                    unk168F2 = 1;
                                    ec->setMdlAnmIdx(m_sealEffect[slot], 1, 0x10);
                                    ec->setMdlFrame(task->m_effect1AF9C, 1.0f, 0x10);
                                }
                            } else {
                                if (unk168F2 != 3) {
                                    unk168F2 = 3;
                                    ec->setMdlAnmIdx(m_sealEffect[slot], 3, 0x10);
                                    ec->setMdlFrame(task->m_effect1AF9C, 0.0f, 0x10);
                                }
                                if (unk1677C < 0) {
                                    unk1677C = 0;
                                }
                            }
                        } else {
                            if (unk168F2 != 3) {
                                unk168F2 = 3;
                                ec->setMdlAnmIdx(m_sealEffect[slot], 3, 0x10);
                                ec->setMdlFrame(task->m_effect1AF9C, 0.0f, 0x10);
                            }
                        }
                    }
                    if (unk16784 == 0) {
                        if (state == 1) {
                            result = 3;
                            {
                                muSealFigureWork* figure = &m_figures[m_curFigure];
                                s8 slot = figure->m_orderY[m_curIdx - 2];
                                figure->m_slotFlags[slot] &= 0x7F;
                                figure->m_entries[slot].m_pos = s_sealTask->unk1B004;
                                figure->calcEff();
                            }
                            muAdvSealTask::set_info_anm(3);
                        } else if (state == -3) {
                            if (trigger & 0x100) {
                                if (isOver == 1) {
                                    g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                                } else {
                                    result = 1;
                                    {
                                        muSealFigureWork* figure = &m_figures[m_curFigure];
                                        s8 slot = figure->m_orderY[m_curIdx - 2];
                                        figure->m_slotFlags[slot] &= 0x7F;
                                        int num = figure->m_num;
                                        int i;
                                        for (i = 0; i < num; i++) {
                                            if (slot == figure->m_drawOrder[i]) {
                                                break;
                                            }
                                        }
                                        if (i < num) {
                                            int last = num - 1;
                                            for (; i < last; i++) {
                                                figure->m_drawOrder[i] = figure->m_drawOrder[i + 1];
                                            }
                                            figure->m_drawOrder[i] = slot;
                                        }
                                        figure->calcEff();
                                    }
                                    {
                                        muSealFigureWork* figure = &m_figures[m_curFigure];
                                        muAdvSealTask::set_info_anm((figure->m_slotFlags[figure->m_orderY[m_curIdx - 2]] & 0xF) == 0 ? 3 : 4);
                                    }
                                }
                            } else if (trigger & 0x200) {
                                result = 2;
                                {
                                    muSealFigureWork* figure = &m_figures[m_curFigure];
                                    s8 slot = figure->m_orderY[m_curIdx - 2];
                                    figure->m_slotFlags[slot] &= 0x7F;
                                    figure->m_entries[slot].m_pos = s_sealTask->unk1B004;
                                    figure->calcEff();
                                }
                                {
                                    muSealFigureWork* figure = &m_figures[m_curFigure];
                                    muAdvSealTask::set_info_anm((figure->m_slotFlags[figure->m_orderY[m_curIdx - 2]] & 0xF) == 0 ? 3 : 4);
                                }
                                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                            } else if ((trigger & s_buttonX) && unk16780 < 0) {
                                muSealFigureWork* figure = &m_figures[m_curFigure];
                                int idx = m_curIdx - 2;
                                s8 slot = figure->m_orderY[idx];
                                if ((figure->m_slotFlags[slot] & 0xF) == 0) {
                                    result = 3;
                                    figure->m_slotFlags[slot] &= 0x7F;
                                    figure->m_entries[slot].m_pos = s_sealTask->unk1B004;
                                    figure->calcEff();
                                    muAdvSealTask::set_info_anm(3);
                                } else {
                                    task->m_notice.start(0x11, 0x12, 0x13, 1, s_buttonX);
                                }
                            }
                        }
                    } else if (isOver == 0) {
                        result = 1;
                        {
                            muSealFigureWork* figure = &m_figures[m_curFigure];
                            s8 slot = figure->m_orderY[m_curIdx - 2];
                            figure->m_slotFlags[slot] &= 0x7F;
                            int num = figure->m_num;
                            int i;
                            for (i = 0; i < num; i++) {
                                if (slot == figure->m_drawOrder[i]) {
                                    break;
                                }
                            }
                            if (i < num) {
                                int last = num - 1;
                                for (; i < last; i++) {
                                    figure->m_drawOrder[i] = figure->m_drawOrder[i + 1];
                                }
                                figure->m_drawOrder[i] = slot;
                            }
                            figure->calcEff();
                        }
                    } else if (unk16784 == 1) {
                        result = 2;
                        {
                            muSealFigureWork* figure = &m_figures[m_curFigure];
                            s8 slot = figure->m_orderY[m_curIdx - 2];
                            figure->m_slotFlags[slot] &= 0x7F;
                            figure->m_entries[slot].m_pos = s_sealTask->unk1B004;
                            figure->calcEff();
                        }
                    } else {
                        unk16784--;
                    }
                    {
                        Vec3f pos(entry->m_pos.m_x, entry->m_pos.m_y, 4.0f);
                        ec->setPos(m_sealEffect[slot], &pos);
                    }
                    {
                        Vec3f base;
                        if (s_sealTask->m_padKind == 0) {
                            Matrix mtx(true);
                            const char* name = "standN";
                            nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
                            Vec3f pos(0.0f, 0.0f, 0.0f);
                            Vec3f rot(0.0f, 0.0f, 0.0f);
                            Vec3f scale(1.0f, 1.0f, 1.0f);
                            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
                            fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
                            base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
                        } else {
                            Matrix mtx(true);
                            const char* name = "bgseat";
                            nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
                            Vec3f pos(0.0f, 0.0f, 0.0f);
                            Vec3f rot(0.0f, 0.0f, 0.0f);
                            Vec3f scale(1.0f, 1.0f, 1.0f);
                            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
                            fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
                            base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
                        }
                        base.m_z += 4.0f;
                        Vec3f center = Vec3f(entry->m_pos.m_x, entry->m_pos.m_y, 0.0f) + base;
                        __typeof__(s_outline) offsets = s_outline;
                        for (int i = 0; i < 8; i++) {
                            Vec3f pos = Vec3f(offsets.m_pos[i][0], offsets.m_pos[i][1], 0.0f) + center;
                            s_sealTask->m_modelPtr0[i]->setTrans(&pos);
                        }
                    }
                    if (m_curIdx >= 2) {
                        ecMgr* ec = g_ecMgr;
                        muSealFigureWork* figure = &m_figures[m_curFigure];
                        s8 slot = figure->m_orderY[m_curIdx - 2];
                        muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
                        const muAdvSealRecord* rec = entry->m_seal;
                        __typeof__(s_corners) corners = s_corners;
                        for (u32 i = 0; i < 4; i++) {
                            Vec3f pos(entry->m_pos.m_x + rec->m_width * corners.m_pos[i][0], entry->m_pos.m_y + rec->m_height * corners.m_pos[i][1], 4.0f);
                            ec->setPos(m_effect16A50[i], &pos);
                            {
                                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect16A50[i]);
                                if (obj != NULL) {
                                    setScnObjHidden(obj, 0);
                                }
                            }
                        }
                    }
                    if (result > 0) {
                        for (u32 i = 0; i < 4; i++) {
                            {
                                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect16A50[i]);
                                if (obj != NULL) {
                                    setScnObjHidden(obj, 1);
                                }
                            }
                        }
                        {
                            muSealFigureWork* figure = &m_figures[m_curFigure];
                            ec->setMdlAnmIdx(m_sealEffect[slot], (figure->m_slotFlags[figure->m_orderY[m_curIdx - 2]] & 0xF) == 0 ? 0 : 2, 0x10);
                        }
                        unk0 = 0;
                        if (result == 1 || result == 3) {
                            task->unk6A4 = 1;
                        }
                        if ((unk16780 >= 0 && result == 2) || result == 3) {
                            int next = delete_seal(slot, result == 3, 2);
                            if (unk16780 < 0) {
                                change_cur(next, 0, true);
                            }
                        } else {
                            m_figures[m_curFigure].make_order();
                            int idx;
                            {
                                muSealFigureWork* figure = &m_figures[m_curFigure];
                                for (int i = 0; i < figure->m_num; i++) {
                                    if (slot == figure->m_orderY[i]) {
                                        idx = i;
                                        goto found;
                                    }
                                }
                                idx = -1;
                            }
                        found:
                            change_cur(idx + 2, 0, true);
                            {
                                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[slot]);
                                if (obj != NULL) {
                                    setScnObjHidden(obj, 0);
                                }
                            }
                            ec->setMdlAnmIdx(m_sealEffect[slot], 4, 1);
                            if (result == 2) {
                                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                            } else {
                                g_sndSystem->playSE(static_cast<SndID>(0x1EE9), -1, 0, 0, -1);
                            }
                        }
                        ec->setMdlFrame(task->m_effect1AF9C, 0.0f, 0x10);
                        if (unk16780 >= 0) {
                            *isLeave = 0;
                            change_cur(-1, 0, false);
                            unk16780 = -1;
                            unk16784 = 0;
                        }
                    }
                }
                break;
            default:
                if (state == 1) {
                    int next = delete_seal(m_figures[m_curFigure].m_orderY[m_curIdx - 2], 1, 1);
                    task->unk6A4 = 1;
                    change_cur(next, 0, false);
                } else if (state == -3) {
                    int cur = m_curIdx;
                    if (held & 4) {
                        if (!cur_mv(&cur, 4)) {
                            *isLeave = 0;
                        }
                    } else if (held & 8) {
                        if (!cur_mv(&cur, 8)) {
                            *isLeave = 0;
                        }
                    } else if (held & 1) {
                        if (!cur_mv(&cur, 1)) {
                            *isLeave = 0;
                        }
                    } else if (held & 2) {
                        if (!cur_mv(&cur, 2)) {
                            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                            *isLeave = 0;
                        }
                    } else if (trigger & s_buttonZ) {
                        *isLeave = 0;
                        task->m_winList.unk3CCC = 1;
                        cur = -1;
                    } else if ((trigger & (s_buttonL | s_buttonR)) && task->m_padKind == 0) {
                        cur = change_player_no((trigger & s_buttonL) ? -1 : 1);
                        if (m_curIdx >= 2) {
                            m_curIdx = cur - 1;
                        }
                        g_sndSystem->playSE(static_cast<SndID>(0x204D), -1, 0, 0, -1);
                    } else if (trigger & 0x1000) {
                        if (cur != 0) {
                            cur = 0;
                        } else if (task->m_padKind == 0) {
                            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                            task->start_result(1);
                        } else {
                            g_sndSystem->playSE(static_cast<SndID>(4), -1, 0, 0, -1);
                            task->start_result(3);
                        }
                    } else if (trigger & 0x200) {
                        if (cur != 1) {
                            cur = 1;
                        } else {
                            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                            if (task->unk6A4 == 0 || task->m_padKind == 1) {
                                s_isEnd = true;
                            } else {
                                task->m_notice.start(0x14, 0x15, 0x16, -1, 0);
                                g_ecMgr->setMdlAnmIdx(task->m_winMount.m_effect16944, 1, 0x11);
                                task->unk6A5 = 1;
                            }
                        }
                    } else {
                        switch (cur) {
                        case 1:
                            if (trigger & 0x100) {
                                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                                if (task->unk6A4 == 0 || task->m_padKind == 1) {
                                    s_isEnd = true;
                                } else {
                                    task->m_notice.start(0x14, 0x15, 0x16, -1, 0);
                                    g_ecMgr->setMdlAnmIdx(task->m_winMount.m_effect16944, 1, 0x11);
                                    task->unk6A5 = 1;
                                }
                            }
                            break;
                        case 0:
                            if (trigger & 0x100) {
                                if (task->m_padKind == 0) {
                                    g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                                    task->start_result(1);
                                } else {
                                    g_sndSystem->playSE(static_cast<SndID>(4), -1, 0, 0, -1);
                                    task->start_result(3);
                                }
                            }
                            break;
                        default:
                            if (trigger & 0x100) {
                                g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
                                {
                                    muAdvSealTask* task = s_sealTask;
                                    if (unk16780 < 0) {
                                        {
                                            muSealFigureWork* figure = &m_figures[m_curFigure];
                                            muAdvSealTask::set_info_anm((figure->m_slotFlags[figure->m_orderY[cur - 2]] & 0xF) == 0 ? 1 : 2);
                                        }
                                    }
                                    {
                                        ecMgr* ec = g_ecMgr;
                                        s8 slot = m_figures[m_curFigure].m_orderY[cur - 2];
                                        unk168F2 = -1;
                                        ec->setMdlAnmIdx(m_sealEffect[slot], 0, 1);
                                    }
                                    {
                                        muSealFigureWork* figure = &m_figures[m_curFigure];
                                        s8 slot = figure->m_orderY[cur - 2];
                                        figure->m_slotFlags[slot] |= 0x80;
                                        s_sealTask->unk1B004 = figure->m_entries[slot].m_pos;
                                        figure->calcEff();
                                    }
                                    unk0 = 1;
                                    unk1677C = 0x28;
                                    unk16788 = 0;
                                    task->unk6A6 = 0;
                                    {
                                        nw4r::g3d::ScnMdlSimple* obj = task->m_modelPtr1[0]->m_scnMdl;
                                        u32 isShown = task->unk6A6;
                                        if (obj != NULL) {
                                            u32 hidden = isShown == 0;
                                            setScnObjHidden(obj, hidden);
                                        }
                                    }
                                    if (m_curIdx >= 2) {
                                        ecMgr* ec = g_ecMgr;
                                        muSealFigureWork* figure = &m_figures[m_curFigure];
                                        s8 slot = figure->m_orderY[m_curIdx - 2];
                                        muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
                                        const muAdvSealRecord* rec = entry->m_seal;
                                        __typeof__(s_corners) corners = s_corners;
                                        for (u32 i = 0; i < 4; i++) {
                                            Vec3f pos(entry->m_pos.m_x + rec->m_width * corners.m_pos[i][0], entry->m_pos.m_y + rec->m_height * corners.m_pos[i][1], 4.0f);
                                            ec->setPos(m_effect16A50[i], &pos);
                                            {
                                                nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect16A50[i]);
                                                if (obj != NULL) {
                                                    setScnObjHidden(obj, 0);
                                                }
                                            }
                                        }
                                    }
                                }
                                isPicked = true;
                            } else if (trigger & s_buttonX) {
                                muSealFigureWork* figure = &m_figures[m_curFigure];
                                if ((figure->m_slotFlags[figure->m_orderY[m_curIdx - 2]] & 0xF) == 0) {
                                    task->unk6A4 = 1;
                                    cur = delete_seal(m_figures[m_curFigure].m_orderY[cur - 2], 1, 0);
                                    m_curIdx = cur - 1;
                                } else {
                                    task->m_notice.start(0x11, 0x12, 0x13, 1, s_buttonX);
                                }
                            }
                            break;
                        }
                    }
                    if (m_curIdx != cur) {
                        if (*isLeave != 0 && !isPicked) {
                            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                        }
                        change_cur(cur, trigger, false);
                    }
                }
                break;
            }
        }
        if (m_curIdx >= 2) {
            if (unk167A8 > 0) {
                unk167A8--;
            } else {
                muSealFigureWork* figure = &m_figures[m_curFigure];
                s8 slot = figure->m_orderY[m_curIdx - 2];
                muSealFigureStatus::Entry* entry = slot < 0 ? NULL : &figure->m_entries[slot];
                {
                    Vec3f base;
                    if (s_sealTask->m_padKind == 0) {
                        Matrix mtx(true);
                        const char* name = "standN";
                        nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
                        Vec3f pos(0.0f, 0.0f, 0.0f);
                        Vec3f rot(0.0f, 0.0f, 0.0f);
                        Vec3f scale(1.0f, 1.0f, 1.0f);
                        nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
                        fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
                        base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
                    } else {
                        Matrix mtx(true);
                        const char* name = "bgseat";
                        nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
                        Vec3f pos(0.0f, 0.0f, 0.0f);
                        Vec3f rot(0.0f, 0.0f, 0.0f);
                        Vec3f scale(1.0f, 1.0f, 1.0f);
                        nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
                        fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
                        base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
                    }
                    base.m_z += 4.0f;
                    Vec3f center = Vec3f(entry->m_pos.m_x, entry->m_pos.m_y, 0.0f) + base;
                    __typeof__(s_outline) offsets = s_outline;
                    for (int i = 0; i < 8; i++) {
                        Vec3f pos = Vec3f(offsets.m_pos[i][0], offsets.m_pos[i][1], 0.0f) + center;
                        s_sealTask->m_modelPtr0[i]->setTrans(&pos);
                    }
                }
                for (int i = 0; i < 8; i++) {
                    setMuObjHidden(task->m_modelPtr0[i], 0);
                }
            }
        }
    }
    switch (unk4) {
    case 0:
        if (m_curIdx == 0) {
            ec->setMdlAnmIdx(m_effect16940, 1, 0x11);
        } else {
            ec->setMdlAnmIdx(m_effect16940, 0, 0x11);
        }
        if (m_curIdx == 1) {
            ec->setMdlAnmIdx(m_effect16944, 1, 0x11);
        } else {
            ec->setMdlAnmIdx(m_effect16944, 0, 0x11);
        }
        unk4++;
        break;
    case 1:
        break;
    }
    if (unk16788 != 0) {
        if (unk16788 != 3) {
            unk1678C += 0.25f;
            if (unk1678C > 1.0f) {
                unk1678C = 1.0f;
            }
        } else {
            unk1678C -= 1.0f / 6.0f;
            if (unk1678C < 0.0f) {
                unk1678C = 0.0f;
                task->unk6A6 = 0;
                {
                    nw4r::g3d::ScnMdlSimple* obj = task->m_modelPtr1[0]->m_scnMdl;
                    u32 isShown = task->unk6A6;
                    if (obj != NULL) {
                        u32 hidden = isShown == 0;
                        setScnObjHidden(obj, hidden);
                    }
                }
                unk16788 = 0;
                unk16790 = unk16798;
            }
        }
        {
            float size = unk1678C;
            if (size < 0.0f) {
                size = 0.0f;
            } else if (size > 1.0f) {
                size = 1.0f;
            }
            Vec3f scale(size, size, size);
            task->m_modelPtr1[0]->setObjScale(&scale);
        }
        if (unk16788 == 2 || unk16788 == 3) {
            Vec2f diff = unk16798 - unk16790;
            float speed = diff.length() * 0.25f;
            if (speed < 0.25f) {
                speed = 0.25f;
            } else if (speed > 4.0f) {
                speed = 4.0f;
            }
            if (diff.m_x * diff.m_x + diff.m_y * diff.m_y > 0.1f) {
                diff.normalize();
            }
            diff *= speed;
            unk167A0 *= 0.75f;
            unk167A0 += diff * 1.0f * 0.25f;
            unk16790 += unk167A0;
            diff = unk16798 - unk16790;
            if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < 1.0f) {
                unk16790 = unk16798;
                unk167A0 = Vec2f(0.0f, 0.0f);
                if (unk16788 == 2) {
                    unk16788 = 1;
                } else {
                    unk16788 = 0;
                    task->unk6A6 = 0;
                    {
                        nw4r::g3d::ScnMdlSimple* obj = task->m_modelPtr1[0]->m_scnMdl;
                        u32 isShown = task->unk6A6;
                        if (obj != NULL) {
                            u32 hidden = isShown == 0;
                            setScnObjHidden(obj, hidden);
                        }
                    }
                }
            }
        }
        Vec3f base;
        if (s_sealTask->m_padKind == 0) {
            Matrix mtx(true);
            const char* name = "standN";
            nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AF94);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
            fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
            base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        } else {
            Matrix mtx(true);
            const char* name = "bgseat";
            nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, s_sealTask->m_effect1AFA0);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            nw4r::g3d::ResNode node = nw4r::g3d::ResMdl(mdl->m_resMdl).GetResNode(name);
            fn_800613B8(&mtx, mdl, node.GetID(), &scale, &rot, &pos);
            base.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        }
        base.m_z += 4.0f;
        Vec3f pos = Vec3f(unk16790.m_x, unk16790.m_y, 0.0f) + base;
        task->m_modelPtr1[0]->setTrans(&pos);
    }
    for (u32 i = 0; i < 65; i++) {
        if (m_texState[i] != 0) {
            ecMgr* ec = g_ecMgr;
            muAdvSealTask* task = s_sealTask;
            if (m_texState[i] != 0 && task->m_texMgr.isLoaded(m_texHandle[i])) {
                fn_80060A18(ec, m_sealEffect[i], "tmp_lambert86", 0, task->m_texMgr.getTex(m_texHandle[i]), 0);
                fn_80060A18(ec, m_sealEffect[i], "tmp_lambert87", 0, task->m_texMgr.getTex(m_texHandle[i]), 0);
                m_texState[i] = 0;
            }
        }
    }
    if (unk168F1 != 0) {
        s8 slot = m_figures[m_curFigure].m_orderY[m_curIdx - 2];
        if (slot >= 0 && task->m_texMgr.isLoaded(m_texHandle[slot])) {
            for (int i = 0; i < 8; i++) {
                task->m_modelPtr0[i]->changeMaterialTex("lambert164", 0, static_cast<nw4r::g3d::ResFile*>(static_cast<void*>(task->m_texMgr.getTex(m_texHandle[slot]))));
            }
            unk168F1 = 0;
        }
    }
    unk8++;
}

void muSealFigureWork::make_order() {
    int j;
    int pos;
    int pos2;
    int i;
    Entry* e = m_entries;
    int count = 0;
    for (i = 0; i < 64; i++, e++) {
        if (e->m_seal != NULL) {
            pos = 0;
            Vec2f coords;
            coords = e->m_pos;
            coords.m_y += static_cast<float>(e->m_seal->m_centerY) / 10.0f;

            while (pos < count) {
                Vec2f prev = m_entries[m_orderX[pos]].m_pos;
                prev.m_y += static_cast<float>(m_entries[m_orderX[pos]].m_seal->m_centerY) / 10.0f;
                if (nw4r::ut::Abs(coords.m_x - prev.m_x) < 0.0625f) {
                    if (coords.m_y > prev.m_y) {
                        break;
                    }
                } else if (coords.m_x < prev.m_x) {
                    break;
                }
                pos++;
            }
            for (j = count; j > pos; j--) {
                m_orderX[j] = m_orderX[j - 1];
            }
            m_orderX[pos] = i;

            pos2 = 0;
            while (pos2 < count) {
                Vec2f prev = m_entries[m_orderY[pos2]].m_pos;
                prev.m_y += static_cast<float>(m_entries[m_orderY[pos2]].m_seal->m_centerY) / 10.0f;
                if (nw4r::ut::Abs(coords.m_y - prev.m_y) < 0.0625f) {
                    if (coords.m_x < prev.m_x) {
                        break;
                    }
                } else if (coords.m_y > prev.m_y) {
                    break;
                }
                pos2++;
            }
            for (j = count; j > pos2; j--) {
                m_orderY[j] = m_orderY[j - 1];
            }
            count++;
            m_orderY[pos2] = i;
        }
    }
}

void muSealFigureWork::calcEff() {
    clearEff();
    Entry* entry = m_entries;
    for (int i = 0; i < 64; i++, entry++) {
        if (!(m_slotFlags[i] & 0x80) && entry->m_seal != NULL) {
            applyEff(entry->m_seal);
        }
    }
}

extern "C" void fn_27_2D56B4(nw4r::g3d::ScnMdl* mdl, void* work) {
    Matrix mtx(true);
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    u16 index = 0;
    nw4r::g3d::ResMdl resMdl = mdl->m_resMdl;
    nw4r::g3d::ResNode node = resMdl.GetResNode("pos00");
    if (node.IsValid()) {
        index = node.GetID();
    }
    pos.set(0.0f, 0.0f, 0.0f);
    rot.set(0.0f, 0.0f, 0.0f);
    scale.set(1.0f, 1.0f, 1.0f);
    fn_800613B8(&mtx, mdl, index, &scale, &rot, &pos);
    ScnMdl_SetNodeMtx(static_cast<nw4r::g3d::ScnMdl*>(work), 0, &mtx);
}

void muAdvSealWinNotice::init(int priority, MuMsg* msg, u32 msgBase) {
    ecMgr* const ec = g_ecMgr;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    m_effect = ec->setEffect(static_cast<EfID>(0x1360001), &pos);
    ec->setMdlPriority(m_effect, priority);
    ec->setMdlEnableUpdate(m_effect, false, 0x12);
    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect);
    if (obj != NULL) {
        setScnObjHidden(obj, 1);
    }
    m_msg = msg;
    m_msgBase = msgBase;
    obj = fn_800607C8(ec, m_effect);
    m_msg->attachScnMdlSimple(m_msgBase, obj, 1, 0.0625f);
    m_msg->attachScnMdlSimple(m_msgBase + 1, obj, 2, 0.0625f);
    m_msg->attachScnMdlSimple(m_msgBase + 2, obj, 3, 0.0625f);
    m_msg->setAlignMode(m_msgBase, static_cast<MuMsg::AlignMode>(0));
    m_msg->setAlignMode(m_msgBase + 1, static_cast<MuMsg::AlignMode>(0));
    m_msg->setAlignMode(m_msgBase + 2, static_cast<MuMsg::AlignMode>(0));
    m_msg->attachScnMdlSimple(m_msgBase + 3, obj, 0, 0.0625f);
    m_msg->setAlignMode(m_msgBase + 3, static_cast<MuMsg::AlignMode>(0));
    m_state = 0;
    m_select = 0;
    m_timer = 0;
    m_cancelMask = 0x100;
}

void muAdvSealWinNoticeSeal::start(int line0, int line1, int line2, int select, u32 cancelMask) {
    muAdvSealWinNotice::start(line0, line1, line2, select, cancelMask);
    muAdvSealTask* task = s_sealTask;
    if (task->unk6A6 != 0) {
        setMuObjHidden(*task->m_modelPtr1, 1);
        for (int i = 0; i < 8; i++) {
            setMuObjHidden(task->m_modelPtr0[i], 1);
        }
    }
}

void muAdvSealWinNotice::start(int line0, int line1, int line2, int select, u32 cancelMask) {
    ecMgr* ec = g_ecMgr;
    {
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect);
        if (obj != NULL) {
            setScnObjHidden(obj, 0);
        }
    }
    ec->setMdlFrame(m_effect, line1 >= 0 ? 1.0f : 0.0f, 2);
    ec->setMdlFrame(m_effect, select == 1 ? 0.0f : 1.0f, 0x10);
    ec->setMdlAnmIdx(m_effect, 0, 1);
    m_lines[0] = line0;
    m_lines[1] = line1;
    m_lines[2] = line2;
    if (line1 >= 0) {
        m_msg->setFontColor(m_msgBase, 0, 0, 0, 0xFF);
        m_msg->printIndex(m_msgBase, m_lines[0], NULL);
        m_msg->printf(m_msgBase + 3, "");
    } else {
        m_msg->setFontColor(m_msgBase + 3, 0, 0, 0, 0xFF);
        m_msg->printIndex(m_msgBase + 3, m_lines[0], NULL);
        m_msg->printf(m_msgBase, "");
    }
    for (int i = 1; i < 3; i++) {
        m_msg->setFontColor(m_msgBase + i, 0, 0, 0, 0xFF);
        if (m_lines[i] < 0) {
            m_msg->printf(m_msgBase + i, "");
        } else {
            m_msg->printIndex(m_msgBase + i, m_lines[i], NULL);
        }
    }
    m_state = 1;
    m_select = select;
    m_timer = 0;
    m_cancelMask = cancelMask | 0x100;
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

void muAdvSealWinNoticeSeal::end() {
    muAdvSealWinNotice::end();
    muAdvSealTask* task = s_sealTask;
    if (task->unk6A6 != 0 && task->m_winMount.m_curIdx >= 2) {
        setMuObjHidden(*task->m_modelPtr1, 0);
        for (int i = 0; i < 8; i++) {
            setMuObjHidden(task->m_modelPtr0[i], 0);
        }
    }
}

void muAdvSealWinNotice::end() {
    g_ecMgr->setMdlAnmIdx(m_effect, 1, 1);
    m_state = 2;
    m_timer = 0;
}

void muAdvSealWinNotice::update() {
    ecMgr* ec = g_ecMgr;
    nw4r::g3d::ScnMdlSimple* obj;
    switch (m_state) {
    case 1:
        if (m_lines[1] >= 0) {
            int first;
            int second;
            if (m_select == 1) {
                first = 1;
                second = 2;
            } else {
                first = 2;
                second = 1;
            }
            m_msg->printIndex(first + m_msgBase, m_lines[first], NULL);
            m_msg->printIndex(second + m_msgBase, m_lines[second], NULL);
        }
        m_timer++;
        break;
    case 2:
        if (++m_timer < 60) {
            gfModelAnimation* anim = fn_80060858(ec, m_effect);
            if (anim != NULL) {
                float frame = anim->getFrame();
                if (anim->getFrame() < frame) {
                    break;
                }
            }
        }
        obj = fn_800607C8(ec, m_effect);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        m_state = 0;
        g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
        break;
    }
}

int muAdvSealWinNotice::input(u32 held, u32 trigger) {
    ecMgr* ec = g_ecMgr;
    if (m_state != 1) {
        return -3;
    }
    if (trigger & m_cancelMask) {
        end();
        if (m_lines[1] >= 0) {
            return m_select;
        }
        return -2;
    }
    if (trigger & 0x200) {
        end();
        return -2;
    }
    if (m_lines[1] >= 0) {
        if (trigger & 1) {
            if (m_select != 1) {
                m_select = 1;
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            ec->setMdlFrame(m_effect, 0.0f, 0x10);
        } else if (trigger & 2) {
            if (m_select != -1) {
                m_select = -1;
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            ec->setMdlFrame(m_effect, 1.0f, 0x10);
        }
    }
    return 0;
}

muAdvSealTexMgr::muAdvSealTexMgr() {
    for (int i = 0; i < 65; i++) {
        Entry* e = m_entries;
        e += i;
        m_entries[i].m_index = i;
        m_entries[i].m_refCount = 0;
        m_entries[i].m_key = NULL;
        m_entries[i].m_prev = e - 1;
        m_entries[i].m_next = e + 1;
        m_entries[i].m_tex = NULL;
    }
    m_entries[0].m_prev = NULL;
    m_entries[64].m_next = NULL;
    m_head = &m_entries[0];
    m_tail = &m_entries[64];
    m_loading = NULL;
}

bool muAdvSealTexMgr::update(bool cancel) {
    if (!cancel && m_fileHandle.m_request == NULL && m_loading == NULL) {
        int i = 0;
        Entry* entry = m_entries;
        for (; i < 65; i++, entry++) {
            if (entry->m_key != NULL && entry->m_refCount != 0 && entry->m_tex == NULL) {
                m_loading = entry;
                break;
            }
        }
        if (m_loading == NULL) {
            entry = m_entries;
            for (int i = 0; i < 65; i++, entry++) {
                if (entry->m_key != NULL && entry->m_tex == NULL) {
                    m_loading = entry;
                    break;
                }
            }
        }
        if (m_loading != NULL) {
            char path[0x80];
            sprintf(path, "/toy/seal/%s", m_loading->m_key->m_name);
            m_fileHandle.readRequest(path, static_cast<Heaps::HeapType>(0x2B), 0, 0);
        }
    }
    if (m_fileHandle.m_request != NULL) {
        if (m_fileHandle.isReady()) {
            if (m_loading == NULL || cancel) {
                gfHeapManager::free(m_fileHandle.getBuffer());
            } else {
                m_loading->m_tex = m_fileHandle.getBuffer();
                nw4r::g3d::ResFile::Init(reinterpret_cast<nw4r::g3d::ResFile*>(&m_loading->m_tex));
                m_loading = NULL;
            }
            m_fileHandle.release();
        } else {
            return false;
        }
    }
    return true;
}

int muAdvSealTexMgr::regist(const Key* key) {
    if (key != NULL) {
        u32 i;
        Entry* entry = m_entries;
        for (i = 0; i < 65; i++, entry++) {
            if (entry->m_key != NULL && entry->m_key->m_id == key->m_id) {
                break;
            }
        }
        if (i < 65) {
            if (entry->m_refCount == 0) {
                if (entry->m_prev == NULL) {
                    m_head = entry->m_next;
                } else {
                    entry->m_prev->m_next = entry->m_next;
                }
                if (entry->m_next == NULL) {
                    m_tail = entry->m_prev;
                } else {
                    entry->m_next->m_prev = entry->m_prev;
                }
            }
            entry->m_refCount++;
            return i;
        }
        Entry* free = m_head;
        if (free != NULL) {
            m_head = free->m_next;
            if (m_head == NULL) {
                m_tail = NULL;
            } else {
                m_head->m_prev = NULL;
            }
            if (m_loading != NULL && m_loading == free) {
                m_loading = NULL;
            }
            if (free->m_tex != NULL) {
                gfHeapManager::free(free->m_tex);
                free->m_tex = NULL;
            }
            free->m_refCount = 1;
            free->m_key = key;
            return free->m_index;
        }
    }
    return -1;
}

void muAdvSealTexMgr::un_regist(int* handle) {
    if (*handle < 0) {
        return;
    }
    Entry* entry = &m_entries[*handle];
    if (entry->m_refCount == 0) {
        for (Entry* e = m_head; e != NULL; e = e->m_next) { }
    }
    entry->m_refCount--;
    if (entry->m_refCount == 0) {
        if (m_head == NULL) {
            m_tail = entry;
            m_head = entry;
            entry->m_next = NULL;
            entry->m_prev = NULL;
        } else {
            m_tail->m_next = entry;
            entry->m_prev = m_tail;
            entry->m_next = NULL;
            m_tail = entry;
        }
        if (m_loading != NULL && m_loading == entry) {
            m_loading = NULL;
        }
    }
    *handle = -1;
}


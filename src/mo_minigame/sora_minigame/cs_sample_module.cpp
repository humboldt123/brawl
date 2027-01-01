#define CS_FIGURE_RESMDL_GETRESMAT_INT
#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#include <types.h>
#include <sr/sr_common.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_slow_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_model.h>
#include <cm/cm_camera_controller.h>
#include <gm/gm_global.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <if/if_figure_loader.h>
#include <if/if_minigame_coin_shooter.h>
#include <snd/snd_system.h>
#include <havok/hkArray.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkGroupFilter.h>
#include <havok/hkConvexShape.h>
#include <havok/hkRigidBody.h>
#include <havok/hkRigidBodyCinfo.h>
#include <havok/hkString.h>
#include <mt/mt_matrix.h>
#include <ph/ph_actor.h>
#include <ph/ph_world.h>
#include <ph/ph_container.h>

extern "C" void fn_802CB484(hkCollisionDispatcher*);
extern "C" void fn_8009DEE8();
extern IfCoinShooter* lbl_805A0310;

class csElementInterface {
public:
    virtual ~csElementInterface() { }
};

class csElement : public csElementInterface {
public:
    u8 m_isActive; // 0x04

    csElement();
    csElement(int group);
    virtual ~csElement();
    virtual void beginOperation() = 0;
    virtual void afterOperation() = 0;
    virtual void debugDraw() = 0;
};

class csArticle;

class csWorld : public csElement, public phWorld {
public:
    void addArticle(csArticle* article);
    void createPhysicsWorld(const hkWorldCinfo& cinfo);
};

struct hkContactPointAddedEvent;
struct hkContactPointConfirmedEvent;
struct hkContactPointRemovedEvent;
struct hkContactProcessEvent;

class hkCollisionListener {
public:
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& event) = 0;
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event) = 0;
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event) = 0;
    virtual void contactProcessCallback(hkContactProcessEvent& event) = 0;
    virtual ~hkCollisionListener() { }
};

class hkEntityListener {
public:
    virtual ~hkEntityListener() { }
    virtual void entityAddedCallback(hkEntity* entity);
    virtual void entityRemovedCallback(hkEntity* entity);
    virtual void entityShapeSetCallback(hkEntity* entity);
    virtual void entityDeletedCallback(hkEntity* entity);
};

class phCollisionEvent : public hkCollisionListener, public hkEntityListener {
public:
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& event);
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event);
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event);
    virtual void contactProcessCallback(hkContactProcessEvent& event);
    virtual ~phCollisionEvent() { }
};

class csArticle : public csElement, public phActor, public phCollisionEvent {
public:
    u8 m_unk20; // 0x20

    csArticle();
    virtual ~csArticle();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw();
    virtual void applyDestroy();
};

class csCoin : public csArticle {
public:
    nw4r::g3d::ScnMdl* m_scnMdl;
    hkRigidBody* m_rigidBody;
    u8 m_unk2C[0x10];
    u8 m_unk3C;
    u8 m_unk3D;
    u8 m_unk3E[2];

    csCoin();
};

class csFigure : public csArticle {
public:
    hkRigidBody* m_rigidBody;
    u8 m_unk28[0x20];
    int m_state;
    u8 m_unk4C[0x1C];
    u32 m_index;
    u32 m_unk6C;

    csFigure();
};

class csEnemy : public csArticle {
public:
    hkRigidBody* m_rigidBody;
    u8 m_unk28[0x28];
    int m_kind;
    u8 m_unk54[0x38];

    csEnemy();
    void makeNewEnemy();
    void setEnemyModel();
};

class csMissile : public csArticle {
public:
    hkRigidBody* m_rigidBody;
    nw4r::g3d::ScnMdl* m_scnMdl;
    gfModelAnimation* m_animation;
    u8 m_unk30[0x48];

    csMissile();
    void makeNewMissile();
};

class csMotionPath : public csArticle {
public:
    u8 m_unk24[0x54];

    csMotionPath();
    void loadPathData(nw4r::g3d::ResFileData* data, int index);
    void createAttachMotionPath(nw4r::g3d::ResFileData* data);
};

static_assert(sizeof(csCoin) == 0x40, "csCoin layout");
static_assert(sizeof(csFigure) == 0x70, "csFigure layout");
static_assert(sizeof(csEnemy) == 0x8C, "csEnemy layout");
static_assert(sizeof(csMissile) == 0x78, "csMissile layout");
static_assert(sizeof(csMotionPath) == 0x78, "csMotionPath layout");

struct csParamData {
    u32 m_unk00[4];
    u32 m_coinParamOffset;
};

class csModule;

class csCoinshooter {
public:
    u8 m_unk00[0x40];
    u8 m_unk40; // 0x40
    u8 m_unk41; // 0x41
    u8 m_unk42; // 0x42
    u8 m_unk43[2];
    u8 m_unk45; // 0x45
    u8 m_unk46; // 0x46
    u8 m_unk47[0x54 - 0x47];
    s32 m_unk54; // 0x54
    u8 m_unk58[4];
    u8 m_unk5C; // 0x5C HYPOTHESIS: gmSetRule::unk20 is copied here
    s32 m_padNo; // 0x60
    s32 m_unk64; // 0x64
    s32 m_coinCount; // 0x68
    s32 m_unk6C; // 0x6C
    s32 m_unk70; // 0x70
    s32 m_unk74; // 0x74
    s32 m_unk78; // 0x78
    s32 m_unk7C; // 0x7C
    float m_unk80; // 0x80
    float m_unk84; // 0x84
    float m_unk88; // 0x88
    s32 m_unk8C; // 0x8C
    s32 m_unk90; // 0x90
    s32 m_unk94; // 0x94
    s32 m_unk98; // 0x98
    s32 m_unk9C; // 0x9C
    s32 m_unkA0; // 0xA0
    s32 m_unkA4; // 0xA4
    u8 m_unkA8[0xBC - 0xA8];
    s32 m_unkBC; // 0xBC
    s32 m_unkC0; // 0xC0
    float m_unkC4; // 0xC4
    float m_unkC8; // 0xC8
    s32 m_unkCC; // 0xCC
    s32 m_unkD0; // 0xD0
    s32 m_unkD4; // 0xD4
    s32 m_unkD8; // 0xD8
    s32 m_unkDC; // 0xDC
    s32 m_unkE0; // 0xE0
    s32 m_unkE4; // 0xE4
    s32 m_unkE8; // 0xE8
    s32 m_unkEC; // 0xEC
    s32 m_unkF0; // 0xF0
    s32 m_unkF4; // 0xF4
    s32 m_unkF8; // 0xF8
    s32 m_unkFC; // 0xFC
    float m_unk100; // 0x100
    float m_unk104; // 0x104
    u8 m_unk108; // 0x108
    u8 m_unk109; // 0x109
    u8 m_unk10A; // 0x10A
    u8 m_unk10B; // 0x10B
    u8 m_unk10C; // 0x10C
    u8 m_unk10D; // 0x10D
    u8 m_unk10E; // 0x10E
    u8 m_unk10F; // 0x10F
    u8 m_unk110; // 0x110
    u8 m_unk111; // 0x111
    u8 m_unk112[2];
    s32 m_unk114; // 0x114
    s32 m_unk118; // 0x118
    s32 m_unk11C; // 0x11C
    s32 m_unk120; // 0x120
    s32 m_unk124; // 0x124
    s32 m_unk128; // 0x128
    u8 m_unk12C; // 0x12C
    u8 m_unk12D; // 0x12D
    u8 m_unk12E; // 0x12E
    u8 m_unk12F; // 0x12F
    u8 m_unk130; // 0x130
    u8 m_unk131; // 0x131
    u8 m_unk132; // 0x132
    u8 m_unk133; // 0x133
    u8 m_unk134; // 0x134
    u8 m_unk135; // 0x135
    u8 m_unk136; // 0x136
    u8 m_unk137; // 0x137
    u8 m_unk138; // 0x138
    u8 m_unk139; // 0x139
    u8 m_unk13A; // 0x13A
    u8 m_unk13B; // 0x13B
    s32 m_unk13C; // 0x13C
    s32 m_unk140; // 0x140
    s32 m_unk144; // 0x144
    s32 m_unk148; // 0x148
    s32 m_unk14C; // 0x14C
    s32 m_unk150; // 0x150
    s32 m_unk154; // 0x154
    s32 m_unk158; // 0x158
    s32 m_unk15C; // 0x15C
    s32 m_unk160; // 0x160
    s32 m_unk164; // 0x164
    s32 m_unk168; // 0x168
    s32 m_unk16C; // 0x16C
    s32 m_unk170; // 0x170
    s32 m_unk174; // 0x174
    s32 m_unk178; // 0x178
    u8 m_unk17C; // 0x17C
    u8 m_unk17D; // 0x17D
    u8 m_unk17E; // 0x17E
    u8 m_unk17F; // 0x17F
    u8 m_unk180; // 0x180
    u8 m_unk181; // 0x181
    u8 m_unk182; // 0x182
    u8 m_unk183; // 0x183
    u8 m_unk184[8];
    u8 m_unk18C; // 0x18C
    u8 m_unk18D; // 0x18D
    u8 m_unk18E; // 0x18E
    u8 m_unk18F;
    CameraController* m_cameraController; // 0x190
    void* m_quake; // 0x194
    nw4r::g3d::ResMdl m_coinResMdl;
    nw4r::g3d::ResMdl m_missileResMdl;
    hkGroupFilter m_groupFilter; // 0x1A0
    float m_unk23C;
    u32 m_unk240;
    csMotionPath* m_paths[5][7]; // 0x244
    csMotionPath* m_path2D0;     // 0x2D0
    u8 m_unk2D4[8];
    hkRigidBody* m_bodies[4];
    nw4r::g3d::ScnMdl* m_bgMdl; // 0x2EC
    nw4r::g3d::ResNode m_cannon;
    nw4r::g3d::ResNode m_nodes[4];
    csParamData* m_paramData;
    s32 m_sndGroup; // 0x308
    u32 m_unk30C;
    gfArchive* m_archive; // 0x310
    void* m_stagePhysics; // 0x314
    nw4r::g3d::ResFileData* m_pathData;
    nw4r::g3d::ResFile m_resFile31C; // 0x31C
    nw4r::g3d::ResFileData* m_files[5];
    nw4r::g3d::ResFile m_resFile334; // 0x334
    void* m_coinPhysics;
    u8 m_unk33C[3];
    u8 m_unk33F[0x35B - 0x33F];
    u8 m_maxFigures;
    u8 m_numFigures;
    u8 m_unk35D[0x370 - 0x35D];
    u8 m_missileCount;
    u8 m_unk371[0x37C - 0x371];
    s32 m_unk37C; // 0x37C
    u8 m_unk380[0x390 - 0x380];
    float m_unk390; // 0x390
    float m_unk394; // 0x394
    float m_unk398; // 0x398
    nw4r::g3d::ResMdl m_enemyResMdl[5];
    nw4r::g3d::ScnMdl* m_enemyMdls[5][6];
    u8 m_unk428[0x20];
    gfModelAnimation* m_enemyAnims[5][6];
    csModule* m_module;
    hkArray<csCoin*> m_coins;
    hkArray<csFigure*> m_figures;
    hkArray<csEnemy*> m_enemies;
    hkArray<csMissile*> m_missiles;
    hkArray<csArticle*> m_destroyList; // 0x4F4

    // HYPOTHESIS: an inline in the original (as in coinshooter.cpp).
    void entryDestroyList(csArticle* article) {
        m_destroyList.pushBack(article);
    }
    // HYPOTHESIS: accessor; the copy below reaches the array through it.
    hkArray<csFigure*>& getFigures() { return m_figures; }
    void setEnemy1stParam(csEnemy* enemy);
    void setMissile1stParam(csMissile* missile);
    void removeCoinAll();
    void removeFigureAll();
    void removeEnemyAll();
    void removeMissileAll();
};

static_assert(offsetof(csCoinshooter, m_missiles) == 0x4E8, "csCoinshooter layout");
extern csCoinshooter* lbl_20_bss_8;

struct csElementEntry {
    csElement* m_element;
    int m_group;
};

class csModuleInterface {
public:
    virtual ~csModuleInterface() { }
};

class csModule : public csModuleInterface {
public:
    hkArray<csElementEntry> m_elements; // 0x04
    csWorld* m_world;                   // 0x10

    csModule();
    virtual ~csModule();
    virtual void initLoadParam();
    virtual void removeWork();
};

struct csCoinParam {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    s32 m_0C;
    float m_10;
    s32 m_14;
    float m_18;
    float m_1C;
    s32 m_20;
    s32 m_24;
    s32 m_28;
    s32 m_2C;
    s32 m_30;
    s32 m_34;
    s32 m_38;
    s32 m_3C;
    s32 m_40;
    float m_44;
    float m_48;
    s32 m_4C;
    s32 m_50;
    s32 m_54;
    s32 m_58;
    s32 m_5C;
    s32 m_60;
    s32 m_64;
    s32 m_68;
    s32 m_6C;
    s32 m_70;
    s32 m_74;
    s32 m_78;
    s32 m_7C;
    s32 m_80;
    s32 m_84;
    s32 m_88;
    float m_8C;
    float m_90;
    s32 m_94;
    s32 m_98;
    s32 m_9C;
    s32 m_A0;
    s32 m_A4;
    s32 m_A8;
    s32 m_AC;
    s32 m_B0;
    s32 m_B4;
    s32 m_B8;
    s32 m_BC;
    s32 m_C0;
    s32 m_C4;
    s32 m_C8;
    s32 m_CC;
    s32 m_D0;
    s32 m_D4;
    s32 m_D8;
    s32 m_DC;
    s32 m_E0;
    s32 m_E4;
    s32 m_E8;
    s32 m_EC;
    s32 m_F0;
    s32 m_F4;
    s32 m_F8;
    s32 m_FC;
    s32 m_100;
    s32 m_104;
    s32 m_108;
    s32 m_10C;
    s32 m_110;
    s32 m_114;
    s32 m_118;
    s32 m_11C;
    s32 m_120;
    s32 m_124;
    s32 m_128;
    s32 m_12C;
    s32 m_130;
    s32 m_134;
    s32 m_138;
    s32 m_13C;
    s32 m_140;
    s32 m_144;
    s32 m_148;
    s32 m_14C;
    s32 m_150;
    s32 m_154;
    s32 m_158;
    s32 m_15C;
    s32 m_160;
    s32 m_164;
    s32 m_168;
    s32 m_16C;
    s32 m_170;
    float m_174;
    float m_178;
    float m_17C;
};

class csSampleModule : public csModule {
public:
    csCoinshooter* m_shooter;     // 0x14
    hkPhysicsSystem* m_physSys18; // 0x18
    hkPhysicsSystem* m_physSys1C; // 0x1C
    phContainer* m_container20;   // 0x20
    phContainer* m_container24;   // 0x24

    csSampleModule();
    virtual ~csSampleModule();
    virtual void initLoadParam();
    virtual void removeWork();
    void setCoinParam(csCoinParam* param);
};

// BYTES: the constructor below never runs a destructor on its world info, so the original one is inline and empty
// (hkWorldCinfo.h declares it out of line for ph_world.cpp, which holds the copy of the main module).
inline hkWorldCinfo::~hkWorldCinfo() { }

// Sets up the camera, the pad and the physics world of the game and starts to load its files.
csSampleModule::csSampleModule() {
    m_shooter = lbl_20_bss_8;
    gfSlowManager::reset();
    gfSlowManager::requestSlow(1);
    m_shooter->m_cameraController = CameraController::create();
    m_shooter->m_cameraController->changeInput(CameraController::Default);
    gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    camera->m_transformFlag.m_mask = 0xE1;
    camera->unkD0 = 0.87266463f;
    Vec3f target(0.0f, 0.0f, -70.0f);
    camera->m_targetPos = target;
    camera->unkFA.m_mask |= 2;
    camera->unkCC = 233.0f;
    camera->unkFA.m_mask |= 0x80;
    Vec2f rotate(-0.925f, 0.0f);
    camera->m_rot.m_x = rotate.m_x;
    camera->m_rot.m_y = rotate.m_y;
    camera->m_roll = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->calc();
    csCoinshooter* shooter = m_shooter;
    CameraController* controller = shooter->m_cameraController;
    shooter->m_quake = controller->m_quake;
    gmSetRule* rule = g_GameGlobal->m_setRule;
    u8 ruleUnk20 = rule->unk20;
    m_shooter->m_unk5C = ruleUnk20;
    int padNo = rule->m_ctrlNamePlayerNo;
    m_shooter->m_padNo = padNo;
    hkWorldCinfo cinfo;
    cinfo.setupSolverInfo(hkWorldCinfo::SOLVER_TYPE_4ITERS_MEDIUM);
    cinfo.m_enableDeactivation = false;
    cinfo.m_gravity = hkVector4(0.0f, -98.0f, 0.0f, 0.0f);
    cinfo.setBroadPhaseWorldSize(2000.0f);
    cinfo.m_broadPhaseBorderBehaviour = hkWorldCinfo::BROADPHASE_BORDER_DO_NOTHING;
    // HYPOTHESIS: an hkSimdReal local. BYTES: a value of that type turns copy propagation off in the function (see
    // hkVector4.h), so the locals above stay in registers of their own; with an hkReal the registers differ (95.505%).
    hkSimdReal tolerance = 1.0f;
    cinfo.m_collisionTolerance = tolerance;
    m_world->createPhysicsWorld(cinfo);
    fn_802CB484(m_world->m_hkWorld->m_collisionDispatcher);
    hkGroupFilter* filter = &m_shooter->m_groupFilter;
    filter->enableCollisionsUsingBitfield(0xFE, 0xFE);
    filter->enableCollisionsUsingBitfield(1, -1);
    filter->enableCollisionsUsingBitfield(-1, 1);
    filter->disableCollisionsBetween(5, 5);
    filter->disableCollisionsBetween(5, 1);
    filter->disableCollisionsBetween(7, 7);
    m_shooter->m_groupFilter.disableCollisionsBetween(1, 2);
    IfFigureLoader::create(static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager)->m_figList, 4);
    IfCoinShooter::create();
    lbl_805A0310->setCoinCount(m_shooter->m_coinCount, false);
    m_shooter->m_unk45 = 0;
    m_shooter->m_sndGroup = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0x71), 0x1B, false);
    m_shooter->m_unk46 = 0;
    m_shooter->m_archive = new (Heaps::MenuResource) gfArchive();
    m_shooter->m_archive->readFileRequest("/minigame/coinshooter/cs_pack.pac", Heaps::MenuInstance, 0, false, (Heaps::HeapType)0xFF);
    m_shooter->m_unk40 = 0;
    m_shooter->m_unk42 = 0;
}

struct phShape {
    hkRigidBody* m_body;
};

struct phCapsuleParam {
    int m_motionType;
    hkReal m_position[3];
    hkSimdReal m_mass;
    hkReal m_friction;
    hkReal m_linearDamping;
    hkReal m_angularDamping;
};

extern "C" u32 fn_80099B74(phActor*, const hkReal*, const hkReal*, const hkReal*, const phCapsuleParam*);
extern "C" void fn_802EFD3C(hkWorld*, hkCollisionFilter*, hkBool, int, int);
extern "C" void fn_8003F074(Matrix*, float, float, float);
extern "C" void SetRotate__Q34nw4r3g3d7ResNodeFfff(nw4r::g3d::ResNode*, float, float, float);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl*, u32, const Matrix*);
extern int lbl_20_data_438[5];
extern int lbl_20_data_44C[5];

static inline csFigure* addFigure(csCoinshooter* shooter) {
    if (shooter->m_figures.getSize() < 3) {
        csFigure* figure = new (Heaps::MenuInstance) csFigure();
        shooter->m_figures.pushBack(figure);
        int index = shooter->m_figures.getSize() - 1;
        figure->m_index = index;
        figure->m_state = 0;
        return shooter->m_figures[index];
    }
    return NULL;
}

// HYPOTHESIS: inline; the position is a temporary bound to a reference.
static inline void setCapsulePosition(phCapsuleParam& param, const Vec3f& position) {
    param.m_position[0] = position.m_x;
    param.m_position[1] = position.m_y;
    param.m_position[2] = position.m_z;
}

// HYPOTHESIS: two inline levels (parameters, then the shape); the rotation is passed by value and not read.
static inline void initCapsuleParam(phCapsuleParam& param, Vec3f rotation) {
    param.m_motionType = 6;
    param.m_mass = 1.0f;
    param.m_friction = 1.0f;
    param.m_linearDamping = 4.0f;
    param.m_angularDamping = 1.0f;
}

static inline void createCapsule(phActor& article, float x, float y, float z, const float& radius) {
    phCapsuleParam param;
    initCapsuleParam(param, Vec3f(0.0f, 0.0f, 0.0f));
    setCapsulePosition(param, Vec3f(x, y, z));
    fn_80099B74(&article, &Vec3f(0.0f, 0.0f, 0.0f).m_x, &Vec3f(0.0f, 10.0f, 0.0f).m_x, &radius, &param);
}

template <class Article>
static inline void addCapsule(csSampleModule* module, Article& article, float x, float y, float z, const float& radius, const int& shapeIndex) {
    createCapsule(article, x, y, z, radius);
    module->m_world->addArticle(&article);
    hkRigidBody* body = article.m_entries[shapeIndex].m_shape->m_body;
    body->m_collidable.m_broadPhaseHandle.m_objectQualityType = hkRigidBodyCinfo::QUALITY_KEYFRAMED;
    article.m_rigidBody = body;
    body->setRestitution(0.0f);
    article.m_rigidBody->getCollidableRw()->setCollisionFilterInfo(2);
}

static inline gfModelAnimation* newEnemyAnimation(const nw4r::g3d::ResFile& file) {
    // HYPOTHESIS: the resource-only constructor is inline, as in ecEffectWork.
    gfModelAnimation* anim = (gfModelAnimation*)operator new(sizeof(gfModelAnimation), Heaps::MenuInstance);
    if (anim) {
        anim->m_resFile = file;
        anim->_spacer[0] = 1;
        anim->m_anmObjVisRes = NULL;
        anim->m_anmObjChrRes = NULL;
        anim->m_anmObjTexPatRes = NULL;
        anim->m_anmObjTexSrtRes = NULL;
        anim->m_anmObjMatClrRes = NULL;
        anim->m_anmObjShpRes = NULL;
    }
    return anim;
}

// HYPOTHESIS: one setter per animation kind, each taking the resource by value (compare loadTexSrtRes in gr_gimmick.cpp).
static inline void setChr(gfModelAnimation* anim, nw4r::g3d::ResAnmChr resource, nw4r::g3d::ResMdl mdl, Heaps::HeapType heap) {
    using namespace nw4r::g3d;
    int size;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
    if (resource.IsValid()) {
        AnmObjChrRes* obj = AnmObjChrRes::Construct(allocator, &size, resource, mdl, false);
        if (obj) {
            obj->Bind(mdl);
            if (anim->m_anmObjChrRes) {
                anim->m_anmObjChrRes->Destroy();
            }
            anim->m_anmObjChrRes = obj;
        }
    }
}

static inline void bindChr(gfModelAnimation* anim, nw4r::g3d::ResMdl mdl) {
    if (anim->m_resFile.GetResAnmChrNumEntries() != 0) {
        nw4r::g3d::ResAnmChr resource = anim->m_resFile.GetResAnmChr((u32)0);
        setChr(anim, resource, mdl, Heaps::MenuInstance);
    }
}

static inline void setVis(gfModelAnimation* anim, nw4r::g3d::ResAnmVis resource, nw4r::g3d::ResMdl mdl, Heaps::HeapType heap) {
    using namespace nw4r::g3d;
    int size;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
    if (resource.IsValid()) {
        AnmObjVisRes* obj = AnmObjVisRes::Construct(allocator, &size, resource, mdl);
        if (obj) {
            obj->Bind(mdl);
            if (anim->m_anmObjVisRes) {
                anim->m_anmObjVisRes->Destroy();
            }
            anim->m_anmObjVisRes = obj;
        }
    }
}

static inline void bindVis(gfModelAnimation* anim, nw4r::g3d::ResMdl mdl) {
    if (anim->m_resFile.GetResAnmVisNumEntries() != 0) {
        nw4r::g3d::ResAnmVis resource = anim->m_resFile.GetResAnmVis((u32)0);
        setVis(anim, resource, mdl, Heaps::MenuInstance);
    }
}

static inline void setTexSrt(gfModelAnimation* anim, nw4r::g3d::ResAnmTexSrt resource, nw4r::g3d::ResMdl mdl, Heaps::HeapType heap) {
    using namespace nw4r::g3d;
    int size;
    if (resource.IsValid()) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
        AnmObjTexSrtRes* obj = AnmObjTexSrtRes::Construct(allocator, &size, resource, mdl, false);
        if (obj) {
            obj->Bind(mdl);
            if (anim->m_anmObjTexSrtRes) {
                anim->m_anmObjTexSrtRes->Destroy();
            }
            anim->m_anmObjTexSrtRes = obj;
        }
    }
}

// MATCH-ONLY: the animation goes through an array of one that is walked with a pointer, which keeps its place in the frame.
static inline void bindTexSrt(gfModelAnimation* anim, nw4r::g3d::ResMdl mdl) {
    nw4r::g3d::ResAnmTexSrt resources[1];
    nw4r::g3d::ResAnmTexSrt* resource = resources;
    if (anim->m_resFile.GetResAnmTexSrtNumEntries() != 0) {
        for (u32 i = 0; i < sizeof(resources) / sizeof(resources[0]); i++, resource++) {
            *resource = anim->m_resFile.GetResAnmTexSrt(i);
            setTexSrt(anim, *resource, mdl, Heaps::MenuInstance);
        }
    }
}

// HYPOTHESIS: reports whether the node was found; the caller ignores the result, but the test is still in the code.
static inline bool setCannon(csSampleModule* module, nw4r::g3d::ResNode node) {
    module->m_shooter->m_cannon = node;
    if (!module->m_shooter->m_cannon.IsValid()) {
        return false;
    }
    return true;
}

// HYPOTHESIS: inline; fills the missile pool behind the first entry.
static inline void addMissiles(csSampleModule* module) {
    csCoinshooter* shooter;
    for (int i = 0; i < module->m_shooter->m_missileCount - 1; i++) {
        shooter = module->m_shooter;
        if (shooter->m_missiles.getSize() < 20) {
            csMissile* next = new (Heaps::MenuInstance) csMissile();
            next->makeNewMissile();
            shooter->m_missiles.pushBack(next);
        }
    }
}

static inline void setClr(gfModelAnimation* anim, nw4r::g3d::ResAnmClr resource, nw4r::g3d::ResMdl mdl, Heaps::HeapType heap) {
    using namespace nw4r::g3d;
    int size;
    if (resource.IsValid()) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
        AnmObjMatClrRes* obj = AnmObjMatClrRes::Construct(allocator, &size, resource, mdl, false);
        if (obj) {
            obj->Bind(mdl);
            if (anim->m_anmObjMatClrRes) {
                anim->m_anmObjMatClrRes->Destroy();
            }
            anim->m_anmObjMatClrRes = obj;
        }
    }
}

static inline void bindClr(gfModelAnimation* anim, nw4r::g3d::ResMdl mdl) {
    if (anim->m_resFile.GetResAnmClrNumEntries() != 0) {
        nw4r::g3d::ResAnmClr resource = anim->m_resFile.GetResAnmClr((u32)0);
        setClr(anim, resource, mdl, Heaps::MenuInstance);
    }
}

void csSampleModule::initLoadParam() {
    using namespace nw4r::g3d;
    m_shooter = lbl_20_bss_8;
    m_container20 = NULL;
    m_container24 = NULL;
    m_shooter->m_paramData = (csParamData*)m_shooter->m_archive->getData(Data_Type_Misc, 0, 0xFFFE);
    csParamData* params = m_shooter->m_paramData;
    setCoinParam((csCoinParam*)((u8*)params + params->m_coinParamOffset));

    // The four holes move during play. Keep their collision bodies alongside the model nodes.
    m_shooter->m_stagePhysics = m_shooter->m_archive->getData(Data_Type_Misc, 1, 0xFFFE);
    m_container20 = new (Heaps::MenuInstance) phContainer();
    m_container20->applyData(m_shooter->m_stagePhysics);
    m_physSys18 = static_cast<hkPhysicsSystem**>(m_container20->m_arrayA.m_data)[0];
    for (int i = 0; i < m_container20->m_arrayB.m_size; i++) {
        hkRigidBody* body = static_cast<hkRigidBody**>(m_container20->m_arrayB.m_data)[i];
        hkRigidBodyCinfo info;
        body->getCinfo(info);
        const char* name = body->m_name;
        if (!hkString::strCmp(name, "ragdoll_Hole01")) {
            m_shooter->m_bodies[0] = body;
        } else if (!hkString::strCmp(name, "ragdoll_Hole02")) {
            m_shooter->m_bodies[1] = body;
        } else if (!hkString::strCmp(name, "ragdoll_Hole03")) {
            m_shooter->m_bodies[2] = body;
        } else if (!hkString::strCmp(name, "ragdoll_Hole04")) {
            m_shooter->m_bodies[3] = body;
        } else if (!hkString::strCmp(name, "ragdoll_wallF")) {
            body->getCollidableRw()->setCollisionFilterInfo(2);
            body->setRestitution(0.0f);
        } else if (!hkString::strCmp(name, "ragdoll_wallA") || !hkString::strCmp(name, "ragdoll_wallB") ||
                   !hkString::strCmp(name, "ragdoll_wallC") || !hkString::strCmp(name, "ragdoll_wallD") ||
                   !hkString::strCmp(name, "ragdoll_wallE")) {
            body->setRestitution(0.2f);
        } else {
            body->m_material.m_restitution = 0.0f;
        }
        // BYTES: the original reads the position and first vertex even though neither result is used.
        hkVector4 position = body->getMotion()->m_motionState.m_transform.m_translation;
        hkVector4 vertex;
        info.m_shape->getType();
        static_cast<hkConvexShape*>(info.m_shape)->getFirstVertex(vertex);
    }
    m_world->m_hkWorld->addPhysicsSystem(m_physSys18);

    csCoin* coin;
    csCoinshooter* shooter = m_shooter;
    if (shooter->m_coins.getSize() < 20) {
        coin = new (Heaps::MenuInstance) csCoin();
        coin->m_scnMdl = NULL;
        shooter->m_coins.pushBack(coin);
        coin = shooter->m_coins[shooter->m_coins.getSize() - 1];
    } else {
        coin = NULL;
    }
    m_shooter->m_resFile31C = ResFile((ResFileData*)m_shooter->m_archive->getData(Data_Type_Misc, 2, 0xFFFE));
    ResFile::Init(&m_shooter->m_resFile31C);
    m_shooter->m_resFile31C.Bind();
    {
        gfSceneRoot* root = g_gfSceneRoot;
        ResMdl mdl = m_shooter->m_resFile31C.GetResMdl(1);
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        u32 size;
        m_shooter->m_bgMdl = ScnMdl::Construct(allocator, &size, mdl, 0, 1, ScnMdl::NewScnMdl);
        ResMat mat = mdl.GetResMat(1);
        mat.Bind(m_shooter->m_resFile31C);
        if (m_shooter->m_resFile31C.HasResAnmScn()) {
            ResAnmScn scn = m_shooter->m_resFile31C.GetResAnmScn(0);
            scn.Bind();
            root->setResAnmScn(&scn, Heaps::MenuInstance);
        }
        Matrix mtx(true);
        mtx.setIdentity();
        Vec3f vec(0.0f, 0.0f, 0.0f);
        fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
        vec.set(0.0f, 0.0f, 0.0f);
        mtx.rot(&vec);
        ScnMdl_SetNodeMtx(m_shooter->m_bgMdl, 0, &mtx);
        root->add(gfSceneRoot::Layer_Ground, m_shooter->m_bgMdl);
        setCannon(this, mdl.GetResNode("Shooter"));
        SetRotate__Q34nw4r3g3d7ResNodeFfff(&m_shooter->m_cannon, 0.0f, 0.0f, 0.0f);
        int i;
        char* holeName = "Hole01";
        for (i = 0; i < 4; i++) {
            holeName[5] = '1' + i;
            m_shooter->m_nodes[i] = mdl.GetResNode(holeName);
        }
        m_shooter->m_coinResMdl = m_shooter->m_resFile31C.GetResMdl(0);
        coin->m_scnMdl = ScnMdl::Construct(allocator, &size, m_shooter->m_coinResMdl, 0, 1, ScnMdl::NewScnMdl);
        mat = m_shooter->m_coinResMdl.GetResMat(0);
        mat.Bind(m_shooter->m_resFile31C);
        root->add(gfSceneRoot::Layer_Ground, coin->m_scnMdl);
    }

    // The shape indices are stored as zeros in .data, between the radii.
#pragma explicit_zero_data on
    static float enemyRadius = 10.0f;
    static int enemyShape = 0;
    static float figureRadius = 8.7f;
    static int figureShape = 0;
    static float missileRadius = 12.0f;
    static int missileShape = 0;
#pragma explicit_zero_data reset
    // Seed the three article pools. Later entries clone the first body's physics.
    csMissile* missile;
    csEnemy* enemy;
    shooter = m_shooter;
    if (shooter->m_enemies.getSize() < 6) {
        enemy = new (Heaps::MenuInstance) csEnemy();
        shooter->m_enemies.pushBack(enemy);
        enemy = shooter->m_enemies[shooter->m_enemies.getSize() - 1];
    } else {
        enemy = NULL;
    }
    addCapsule(this, *enemy, 90.0f, -100.0f, -130.0f, enemyRadius, enemyShape);
    enemy->m_kind = 4;
    m_shooter->setEnemy1stParam(enemy);

    csFigure* figure = addFigure(m_shooter);
    addCapsule(this, *figure, 90.0f, 5.0f, -170.0f, figureRadius, figureShape);
    m_shooter->m_maxFigures = 3;
    m_shooter->m_numFigures = 1;
    m_shooter->m_unk33C[0] = 0;
    for (int i = 1; i < m_shooter->m_maxFigures; i++) {
        csFigure* next = addFigure(m_shooter);
        m_shooter->m_unk33C[i] = 0;
        hkArray<csFigure*> figures;
        figures = m_shooter->getFigures();
        next->m_rigidBody = figures[0]->m_rigidBody->clone();
        figures[0]->m_rigidBody->m_world->addEntity(next->m_rigidBody, 1);
    }
    shooter = m_shooter;
    if (shooter->m_missiles.getSize() < 20) {
        missile = new (Heaps::MenuInstance) csMissile();
        shooter->m_missiles.pushBack(missile);
        missile = shooter->m_missiles[shooter->m_missiles.getSize() - 1];
    } else {
        missile = NULL;
    }
    addCapsule(this, *missile, 20.0f, -100.0f, -190.0f, missileRadius, missileShape);
    m_shooter->setMissile1stParam(missile);

    for (int i = 0; i < 5; i++) {
        m_shooter->m_files[i] = (ResFileData*)m_shooter->m_archive->getData(Data_Type_Misc, i + 3, 0xFFFE);
        ResFile file(m_shooter->m_files[i]);
        ResFile::Init(&file);
        file.Bind();
        m_shooter->m_enemyResMdl[i] = file.GetResMdl(0);
        ResMat mat = m_shooter->m_enemyResMdl[i].GetResMat(0);
        mat.Bind(file);
        for (int j = 0; j < lbl_20_data_438[i]; j++) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
            u32 size;
            m_shooter->m_enemyMdls[i][j] = ScnMdl::Construct(allocator, &size, m_shooter->m_enemyResMdl[i],
                                                            0x34C, 1, ScnMdl::NewScnMdl);
            m_shooter->m_enemyAnims[i][j] = newEnemyAnimation(file);
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmChrNumEntries() != 0 ? 1 : 0) {
                bindChr(m_shooter->m_enemyAnims[i][j], file.GetResMdl(0));
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmVisNumEntries() != 0 ? 1 : 0) {
                bindVis(m_shooter->m_enemyAnims[i][j], file.GetResMdl(0));
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmTexSrtNumEntries() != 0 ? 1 : 0) {
                bindTexSrt(m_shooter->m_enemyAnims[i][j], file.GetResMdl(0));
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmClrNumEntries() != 0 ? 1 : 0) {
                bindClr(m_shooter->m_enemyAnims[i][j], file.GetResMdl(0));
            }
            m_shooter->m_enemyAnims[i][j]->_spacer[0] = 0;
            gfModelAnimation::bind(m_shooter->m_enemyMdls[i][j], m_shooter->m_enemyAnims[i][j]);
            m_shooter->m_enemyAnims[i][j]->setFrame(0.0f);
            m_shooter->m_enemyAnims[i][j]->setUpdateRate(1.0f);
        }
    }

    m_shooter->m_resFile334 = ResFile((ResFileData*)m_shooter->m_archive->getData(Data_Type_Misc, 8, 0xFFFE));
    ResFile::Init(&m_shooter->m_resFile334);
    m_shooter->m_resFile334.Bind();
    {
        gfSceneRoot* root = g_gfSceneRoot;
        m_shooter->m_missileResMdl = m_shooter->m_resFile334.GetResMdl(0);
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        u32 size;
        missile->m_scnMdl = ScnMdl::Construct(allocator, &size, m_shooter->m_missileResMdl, 0, 1, ScnMdl::NewScnMdl);
        ResMat mat = m_shooter->m_missileResMdl.GetResMat(0);
        mat.Bind(m_shooter->m_resFile334);
        missile->m_animation = new (Heaps::MenuInstance) gfModelAnimation(
            &ResFile(m_shooter->m_resFile334), &ResMdl(m_shooter->m_missileResMdl), true, (u32)0, Heaps::MenuInstance);
        missile->m_animation->_spacer[0] = 0;
        gfModelAnimation::bind(missile->m_scnMdl, missile->m_animation);
        missile->m_animation->setFrame(0.0f);
        missile->m_animation->setUpdateRate(1.0f);
        Matrix mtx(true);
        mtx.setIdentity();
        Vec3f vec(0.0f, -100.0f, 0.0f);
        fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
        vec.set(0.0f, 0.0f, 0.0f);
        mtx.rot(&vec);
        ScnMdl_SetNodeMtx(missile->m_scnMdl, 0, &mtx);
        root->add(gfSceneRoot::Layer_Ground, missile->m_scnMdl);
    }
    addMissiles(this);

    m_shooter->m_coinPhysics = m_shooter->m_archive->getData(Data_Type_Misc, 9, 0xFFFE);
    m_container24 = new (Heaps::MenuInstance) phContainer();
    m_container24->applyData(m_shooter->m_coinPhysics);
    phContainer* container = m_container24;
    hkPhysicsSystem** systems = static_cast<hkPhysicsSystem**>(container->m_arrayA.m_data);
    m_physSys1C = systems[0];
    hkRigidBody** bodies = static_cast<hkRigidBody**>(container->m_arrayB.m_data);
    coin->m_rigidBody = bodies[0];
    hkRigidBodyCinfo info;
    coin->m_rigidBody->getCinfo(info);
    hkVector4 position;
    position.set(0.0f, 4.2f, 100.0f, 0.0f);
    coin->m_rigidBody->setPosition(position);
    info.m_shape->getType();
    coin->m_rigidBody->setMass(0.4f);
    coin->m_rigidBody->setFriction(0.02f);
    coin->m_rigidBody->setLinearDamping(0.001f);
    coin->m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
    coin->m_rigidBody->getMotion()->m_motionState.m_maxLinearVelocity = 10000.0f;
    hkVector4 velocity;
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    coin->m_rigidBody->setLinearVelocity(velocity);
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    coin->m_rigidBody->setAngularVelocity(velocity);
    m_world->m_hkWorld->addPhysicsSystem(m_physSys1C);
    coin->m_rigidBody->setRestitution(0.4f);
    coin->m_rigidBody->getCollidableRw()->setCollisionFilterInfo(1);
    m_shooter->m_groupFilter.disableCollisionsBetween(1, 2);
    fn_802EFD3C(coin->m_rigidBody->m_world, &m_shooter->m_groupFilter, true, 0, 1);
    coin->m_unk3C = 0;
    coin->m_unk3D = 0;

    m_shooter->m_pathData = (ResFileData*)m_shooter->m_archive->getData(Data_Type_Misc, 10, 0xFFFE);
    m_shooter->m_path2D0 = new (Heaps::MenuInstance) csMotionPath();
    m_shooter->m_path2D0->loadPathData(m_shooter->m_pathData, 0);
    m_shooter->m_path2D0->createAttachMotionPath(m_shooter->m_pathData);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < lbl_20_data_44C[i]; j++) {
            m_shooter->m_paths[i][j] = new (Heaps::MenuInstance) csMotionPath();
            if (i == 1 && j >= 2) {
                m_shooter->m_paths[i][j]->loadPathData(m_shooter->m_files[i], j + 11);
            } else {
                m_shooter->m_paths[i][j]->loadPathData(m_shooter->m_files[i], j + 1);
            }
            m_shooter->m_paths[i][j]->createAttachMotionPath(m_shooter->m_files[i]);
        }
    }
    m_shooter->m_unk23C = 0.0f;
    enemy->setEnemyModel();
    int count = lbl_20_data_438[enemy->m_kind];
    for (int i = 1; i < count; i++) {
        shooter = m_shooter;
        if (shooter->m_enemies.getSize() < 6) {
            csEnemy* next = new (Heaps::MenuInstance) csEnemy();
            next->makeNewEnemy();
            shooter->m_enemies.pushBack(next);
        }
    }
    m_shooter->m_unk41 = 1;
}

void csSampleModule::setCoinParam(csCoinParam* param) {
    m_shooter->m_unk6C = param->m_00;
    m_shooter->m_unk70 = param->m_04;
    m_shooter->m_unk74 = param->m_08;
    m_shooter->m_unk78 = param->m_0C;
    m_shooter->m_unk80 = param->m_10;
    m_shooter->m_unk54 = param->m_14;
    m_shooter->m_unk84 = param->m_18;
    m_shooter->m_unk88 = param->m_1C;
    m_shooter->m_unk8C = param->m_20;
    m_shooter->m_unk90 = param->m_24;
    m_shooter->m_unk94 = param->m_28;
    m_shooter->m_unk98 = param->m_2C;
    m_shooter->m_unk9C = param->m_30;
    m_shooter->m_unkA0 = param->m_34;
    m_shooter->m_unkA4 = param->m_38;
    m_shooter->m_unkBC = param->m_3C;
    m_shooter->m_unkC0 = param->m_40;
    m_shooter->m_unkC4 = param->m_44;
    m_shooter->m_unkC8 = param->m_48;
    m_shooter->m_unkCC = param->m_4C;
    m_shooter->m_unkD0 = param->m_50;
    m_shooter->m_unk18C = param->m_54;
    m_shooter->m_unk18D = param->m_58;
    m_shooter->m_unk18E = param->m_5C;
    m_shooter->m_unkD4 = param->m_60;
    m_shooter->m_unkD8 = param->m_64;
    m_shooter->m_unkDC = param->m_68;
    m_shooter->m_unkE0 = param->m_6C;
    m_shooter->m_unkE4 = param->m_70;
    m_shooter->m_unkE8 = param->m_74;
    m_shooter->m_unkEC = param->m_78;
    m_shooter->m_unkF0 = param->m_7C;
    m_shooter->m_unkF4 = param->m_80;
    m_shooter->m_unkF8 = param->m_84;
    m_shooter->m_unkFC = param->m_88;
    m_shooter->m_unk100 = param->m_8C;
    m_shooter->m_unk104 = param->m_90;
    m_shooter->m_unk108 = param->m_94;
    m_shooter->m_unk109 = param->m_98;
    m_shooter->m_unk10A = param->m_9C;
    m_shooter->m_unk10B = param->m_A0;
    m_shooter->m_unk10C = param->m_A4;
    m_shooter->m_unk10D = param->m_A8;
    m_shooter->m_unk10E = param->m_AC;
    m_shooter->m_unk10F = param->m_B0;
    m_shooter->m_unk110 = param->m_B4;
    m_shooter->m_unk111 = param->m_B8;
    m_shooter->m_unk114 = param->m_BC;
    m_shooter->m_unk118 = param->m_C0;
    m_shooter->m_unk11C = param->m_C4;
    m_shooter->m_unk120 = param->m_C8;
    m_shooter->m_unk128 = param->m_CC;
    m_shooter->m_unk12C = param->m_D0;
    m_shooter->m_unk12D = param->m_D4;
    m_shooter->m_unk12E = param->m_D8;
    m_shooter->m_unk12F = param->m_DC;
    m_shooter->m_unk130 = param->m_E0;
    m_shooter->m_unk131 = param->m_E4;
    m_shooter->m_unk132 = param->m_E8;
    m_shooter->m_unk133 = param->m_EC;
    m_shooter->m_unk134 = param->m_F0;
    m_shooter->m_unk135 = param->m_F4;
    m_shooter->m_unk136 = param->m_F8;
    m_shooter->m_unk137 = param->m_FC;
    m_shooter->m_unk138 = param->m_100;
    m_shooter->m_unk139 = param->m_104;
    m_shooter->m_unk13A = param->m_108;
    m_shooter->m_unk13B = param->m_10C;
    m_shooter->m_unk13C = param->m_110;
    m_shooter->m_unk140 = param->m_114;
    m_shooter->m_unk144 = param->m_118;
    m_shooter->m_unk148 = param->m_11C;
    m_shooter->m_unk14C = param->m_120;
    m_shooter->m_unk150 = param->m_124;
    m_shooter->m_unk154 = param->m_128;
    m_shooter->m_unk158 = param->m_12C;
    m_shooter->m_unk15C = param->m_130;
    m_shooter->m_unk160 = param->m_134;
    m_shooter->m_unk164 = param->m_138;
    m_shooter->m_unk168 = param->m_13C;
    m_shooter->m_unk16C = param->m_140;
    m_shooter->m_unk170 = param->m_144;
    m_shooter->m_unk174 = param->m_148;
    m_shooter->m_unk178 = param->m_14C;
    m_shooter->m_unk17C = param->m_150;
    m_shooter->m_unk17D = param->m_154;
    m_shooter->m_unk17E = param->m_158;
    m_shooter->m_unk17F = param->m_15C;
    m_shooter->m_unk180 = param->m_160;
    m_shooter->m_unk181 = param->m_164;
    m_shooter->m_unk182 = param->m_168;
    m_shooter->m_unk183 = param->m_16C;
    m_shooter->m_unk37C = param->m_170;
    m_shooter->m_unk390 = param->m_174;
    m_shooter->m_unk394 = param->m_178;
    m_shooter->m_unk398 = param->m_17C;
}

csSampleModule::~csSampleModule() {
}

// HYPOTHESIS: an inline in the original (the registers of removeWork show the inline boundary).
static inline void removeSceneAnim(nw4r::g3d::ScnMdl* model) {
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    gfModelAnimation::unbind(model);
    sceneRoot->removeResAnmScn();
}

// Hands everything that the game made to the list of things to destroy and frees the resources.
void csSampleModule::removeWork() {
    g_sndSystem->freeGroup(m_shooter->m_sndGroup, 0);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 7; j++) {
            if (m_shooter->m_paths[i][j] != NULL) {
                m_shooter->m_paths[i][j]->m_unk20 = 1;
                m_shooter->entryDestroyList(m_shooter->m_paths[i][j]);
            }
        }
    }
    m_shooter->m_path2D0->m_unk20 = 1;
    m_shooter->entryDestroyList(m_shooter->m_path2D0);
    if (m_physSys1C != NULL) {
        m_world->m_hkWorld->removePhysicsSystem(m_physSys1C);
    }
    if (m_physSys18 != NULL) {
        m_world->m_hkWorld->removePhysicsSystem(m_physSys18);
    }
    if (m_container24 != NULL) {
        m_container24->relAll();
        delete m_container24;
    }
    if (m_container20 != NULL) {
        m_container20->relAll();
        delete m_container20;
    }
    if (m_shooter->m_bgMdl != NULL) {
        removeSceneAnim(m_shooter->m_bgMdl);
        m_shooter->m_bgMdl->Destroy();
    }
    if (m_shooter != NULL) {
        m_shooter->removeCoinAll();
        m_shooter->removeFigureAll();
        m_shooter->removeEnemyAll();
        m_shooter->removeMissileAll();
    }
    delete m_shooter->m_archive;
    m_shooter->m_resFile334.Release();
    m_shooter->m_resFile31C.Release();
    fn_8009DEE8();
    g_gfPadSystem->stopMotor(m_shooter->m_padNo);
}

// Two objects that are built when the module is loaded and that nothing uses. HYPOTHESIS: the type and the meaning of
// the values are unknown; they are the same two pairs as in mu_adv_result and sc_clear_getter.
struct csUnusedPair {
    int m_a;
    int m_b;
    csUnusedPair(int a, int b) : m_a(a), m_b(b) { }
};
static csUnusedPair s_unused0(0xFF, 0);
static csUnusedPair s_unused1(0xFF, 1);

#define CS_FIGURE_RESMDL_GETRESMAT_INT
#define EF_SCREEN_REQUEST_FLASH_BY_VALUE
#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#define HK_VECTOR4_XYZ_CTOR
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define MT_VEC3F_SUB_FRESH_REGS
#define SORA_MINIGAME_HK_RIGID_BODY_VIRTUAL_CLONE
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <havok/hkArray.h>
#include <havok/hkConvexShape.h>
#include <havok/hkRigidBody.h>
#include <havok/hkWorld.h>
#include <if/if_figure_loader.h>
#include <if/if_minigame_coin_shooter.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_triangular.h>
#include <ph/ph_actor.h>
#include <snd/snd_system.h>
#include <types.h>

extern "C" void fn_8003F074(Matrix* mtx, float x, float y, float z);
extern "C" nw4r::g3d::ScnMdl* fn_801B0A28(u8*, MEMAllocator*, nw4r::g3d::ResMdl, nw4r::math::MTX34*, u32*, nw4r::math::MTX34*,
                                         nw4r::math::MTX33*, nw4r::math::MTX34*, int, int,
                                         nw4r::g3d::DrawResMdlReplacement*, u32*, int);
extern "C" void fn_80052704(u16 id, int num);
extern "C" u32 fn_8005F7FC(ecMgr* mgr, EfID effectId, u32 resourceId, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
// The world of the game (cs_world.cpp).
class csWorld {
public:
    static int getEnemyKillCount();
};
u32 gmLotFigureForCoinshooter();
extern IfCoinShooter* lbl_805A0310;
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* scnMdl, u32 node, const Matrix* mtx);

struct csPhysicsWorldInner {
    u8 m_unk0[0xC];
    hkWorld* m_world; // 0x0C
};

struct csPhysicsWorld {
    u8 m_unk0[0x10];
    csPhysicsWorldInner* m_inner; // 0x10
};

class csElement;

namespace utility {
template <class T>
class SafePtr {
public:
    T* m_ptr;

    ~SafePtr();
};

template <class T>
SafePtr<T>::~SafePtr() {
    if (m_ptr != NULL) {
        m_ptr->destroy();
    }
    m_ptr = NULL;
}
}

class csFigure;
class csEnemy;
class csMissile;
class csCoin;
class csMotionPath;

struct csCoinshooterView {
    u8 m_unk0[0x42];
    u8 m_unk42;                                  // 0x42
    u8 m_unk43;                                  // 0x43
    u8 m_unk44;                                  // 0x44
    u8 m_unk45;                                  // 0x45
    u8 m_unk46;                                  // 0x46
    u8 m_unk47[0x60 - 0x47];
    s32 m_unk60;                                 // 0x60
    u8 m_unk64;                                  // 0x64
    u8 m_unk65[0x68 - 0x65];
    s32 m_unk68;                                 // 0x68
    u8 m_unk6C[0xBC - 0x6C];
    s32 m_unkBC;                                 // 0xBC
    s32 m_unkC0;                                 // 0xC0
    float m_unkC4;                               // 0xC4
    float m_unkC8;                               // 0xC8
    s32 m_unkCC;                                 // 0xCC
    s32 m_unkD0;                                 // 0xD0
    s32 m_unkD4;                                 // 0xD4
    s32 m_unkD8;                                 // 0xD8
    s32 m_unkDC;                                 // 0xDC
    s32 m_unkE0;                                 // 0xE0
    s32 m_unkE4;                                 // 0xE4
    s32 m_unkE8;                                 // 0xE8
    u32 m_unkEC;                                 // 0xEC
    u8 m_unkF0[0xF8 - 0xF0];
    s32 m_unkF8;                                 // 0xF8
    s32 m_unkFC;                                 // 0xFC
    float m_unk100;                              // 0x100
    float m_unk104;                              // 0x104
    u8 m_unk108;                                 // 0x108
    u8 m_unk109[0x10F - 0x109];
    u8 m_unk10F;                                 // 0x10F
    u8 m_unk110;                                 // 0x110
    u8 m_unk111;                                 // 0x111
    s32 m_unk114;                                // 0x114
    s32 m_unk118;                                // 0x118
    u32 m_unk11C;                                // 0x11C
    u32 m_unk120;                                // 0x120
    u32 m_unk124;                                // 0x124
    u32 m_unk128;                                // 0x128
    u8 m_unk12C[0x134 - 0x12C];
    u8 m_unk134;                                 // 0x134
    u8 m_unk135;                                 // 0x135
    u8 m_unk136;                                 // 0x136
    u8 m_unk137;                                 // 0x137
    u8 m_unk138[0x188 - 0x138];
    float m_unk188;                              // 0x188
    u8 m_unk18C[0x19C - 0x18C];
    nw4r::g3d::ResMdl m_unk19C;                  // 0x19C
    u8 m_unk1A0[0x244 - 0x1A0];
    csMotionPath* m_paths[5][7];                 // 0x244
    csMotionPath* m_path2D0;                     // 0x2D0
    u8 m_unk2D4;                                 // 0x2D4
    u8 m_unk2D5[0x334 - 0x2D5];
    nw4r::g3d::ResFile m_unk334;                 // 0x334
    u32 m_unk338;                                // 0x338
    u8 m_unk33C[3];                              // 0x33C
    u32 m_unk340[3];                             // 0x340
    IfFigureLoader::EntryRef m_figEntries[3];    // 0x34C
    u8 m_unk358[3];                              // 0x358
    u8 m_unk35B;                                 // 0x35B
    u8 m_unk35C;                                 // 0x35C
    u8 m_unk35D[0x364 - 0x35D];
    Vec3f m_unk364;                              // 0x364
    u8 m_unk370;                                 // 0x370
    u8 m_unk371;                                 // 0x371
    IfCoinShooterLabel m_unk374;                 // 0x374
    u32 m_unk378;                                // 0x378
    u32 m_unk37C;                                // 0x37C
    u32 m_unk380;                                // 0x380
    s32 m_unk384;                                // 0x384
    u8 m_unk388[0x3B0 - 0x388];
    nw4r::g3d::ScnMdl* m_enemyModels[6][6];      // 0x3B0 (size 0x90 -> 0x440)
    u8 m_unk440[0x448 - 0x440];
    gfModelAnimation* m_enemyAnims[5][6];        // 0x448 (size 0x78 -> 0x4C0)
    csPhysicsWorld* m_physicsWorld;              // 0x4C0
    hkArray<csCoin*> m_coins;                    // 0x4C4
    hkArray<csFigure*> m_figures;                // 0x4D0
    hkArray<csEnemy*> m_enemies;                 // 0x4DC
    hkArray<csMissile*> m_missiles;              // 0x4E8
};

extern csCoinshooterView* lbl_20_bss_8;
extern float lbl_20_data_460[5][7][6];

class csElement {
public:
    csElement();
    csElement(int group);
    virtual ~csElement();
    virtual void beginOperation() = 0;
    virtual void afterOperation() = 0;
    virtual void debugDraw() = 0;

    u8 m_isActive; // 0x04 (the vtable pointer comes first because the virtuals are declared before the member)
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
    nw4r::g3d::ScnMdl* m_scnMdl; // 0x24
    hkRigidBody* m_rigidBody;    // 0x28
    float m_unk2C;               // 0x2C
    float m_unk30;               // 0x30
    u32 m_unk34;                 // 0x34
    s32 m_unk38;                 // 0x38
    u8 m_unk3C;                  // 0x3C
    u8 m_unk3D;                  // 0x3D
};

class csMotionPath : public csArticle {
public:
    u8 m_state;      // 0x21
    float m_frame;   // 0x24
    int m_nodeIndex; // 0x28

    virtual void update(float deltaFrame);
    virtual void processAnim();
    virtual int getModelCount();
    virtual void startMove();
    void setFrame(float frame);
    void getTRS(Vec3f* pos, Vec3f* rotation, float* scale);
};

class csPathArticle {
public:
    static void checkBonusFire(const Vec3f* pos, bool hit);
};

class csFigure : public csArticle {
public:
    hkRigidBody* m_rigidBody;         // 0x24
    nw4r::g3d::ScnMdl* m_unk28;       // 0x28
    nw4r::g3d::ScnMdl* m_unk2C;       // 0x2C
    nw4r::g3d::ScnMdlExpand* m_unk30; // 0x30
    Vec3f m_pos;                      // 0x34
    u8 m_unk40[0x44 - 0x40];
    s32 m_unk44;                      // 0x44
    s32 m_unk48;                      // 0x48
    u32 m_unk4C;                      // 0x4C
    float m_unk50;                    // 0x50
    s32 m_unk54;                      // 0x54
    s32 m_unk58;                      // 0x58
    s32 m_unk5C;                      // 0x5C
    float m_unk60;                    // 0x60
    u8 m_unk64;                       // 0x64
    u32 m_unk68;                      // 0x68
    u32 m_unk6C;                      // 0x6C

    csFigure();
    virtual ~csFigure();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw() { }
    virtual void applyDestroy();
    void setFigureModel();
    void setNewFigure();
};

class csEnemy : public csArticle {
public:
    hkRigidBody* m_rigidBody;        // 0x24
    nw4r::g3d::G3dObj* m_unk28;      // 0x28
    nw4r::g3d::ScnMdl* m_unk2C;      // 0x2C
    gfModelAnimation* m_unk30;       // 0x30
    Vec3f m_pos;                     // 0x34
    s32 m_unk40;                     // 0x40
    s32 m_state;                     // 0x44
    float m_unk48;                   // 0x48
    s32 m_unk4C;                     // 0x4C
    s32 m_unk50;                     // 0x50
    s32 m_unk54;                     // 0x54
    s32 m_unk58;                     // 0x58
    float m_unk5C;                   // 0x5C
    float m_unk60;                   // 0x60
    s32 m_unk64;                     // 0x64
    float m_unk68;                   // 0x68
    float m_unk6C;                   // 0x6C
    u32 m_unk70;                     // 0x70
    Vec3f m_unk74;                   // 0x74
    Vec3f m_unk80;                   // 0x80

    csEnemy();
    virtual ~csEnemy();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw() { }
    virtual void applyDestroy();
    void setEnemyModel();
    void makeNewEnemy();
    void hitCoinCheck();
};

class csMissile : public csArticle {
public:
    hkRigidBody* m_rigidBody;        // 0x24
    nw4r::g3d::ScnMdl* m_unk28;      // 0x28
    gfModelAnimation* m_unk2C;       // 0x2C
    Vec3f m_pos;                     // 0x30
    float m_unk3C;                   // 0x3C
    Vec3f m_unk40;                   // 0x40
    Vec3f m_unk4C;                   // 0x4C
    s32 m_unk58;                     // 0x58
    s32 m_unk5C;                     // 0x5C
    s32 m_unk60;                     // 0x60
    s32 m_unk64;                     // 0x64
    s32 m_unk68;                     // 0x68
    u32 m_unk6C;                     // 0x6C
    u32 m_unk70;                     // 0x70
    IfCoinShooterLabel m_label;      // 0x74

    csMissile();
    virtual ~csMissile();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw() { }
    virtual void applyDestroy();
    void setMissileFirstPosition(int index);
    void makeNewMissile();
};

inline float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

csFigure::csFigure() : m_rigidBody(NULL), m_unk28(NULL), m_unk2C(NULL), m_unk30(NULL), m_unk44(2), m_unk6C(0) { }

csFigure::~csFigure() { }

csEnemy::csEnemy() : m_rigidBody(NULL), m_unk28(NULL), m_unk2C(NULL), m_unk40(3), m_unk70(0) { }

csEnemy::~csEnemy() { }

csMissile::csMissile() : m_rigidBody(NULL), m_unk28(NULL), m_unk58(3), m_unk70(0) { }

csMissile::~csMissile() { }

void csFigure::beginOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    int pad;
    csCoinshooterView* view = lbl_20_bss_8;
    if (view->m_unk43 != 0 || view->m_unk42 == 0) {
        return;
    }
    if (view->m_unk33C[m_unk68] == 0) {
        setNewFigure();
    }
    int coinSize = view->m_coins.getSize();
    int coinNum = coinSize;
    hkArray<csCoin*> coins;
    coins = view->m_coins;
    Vec3f effectRot(0.0f, 0.0f, 0.0f);
    Vec3f effectScale(1.0f, 1.0f, 1.0f);
    switch (m_unk48) {
        case 3:
            break;
        case 0:
            if (m_unk4C == 0) {
                if (m_unk68 >= view->m_unk35C) {
                    break;
                }
                m_unk48 = 1;
                if (view->m_unk46 != 0) {
                    g_sndSystem->playSE((SndID)0x1ECE, -1, 0, 0, -1);
                }
                if (m_unk5C == 1) {
                    m_pos.set(90.0f, 5.0f, -170.0f);
                }
            } else {
                m_unk4C--;
            }
            if (m_unk30 != NULL) {
                Matrix mtx(true);
                mtx.setIdentity();
                Vec3f vec(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                vec.set(1.3f, 1.3f, 1.3f);
                mtx.scale(&vec, &mtx);
                ScnMdl_SetNodeMtx(static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::G3dObj*>(m_unk30)), 0, &mtx);
            }
            break;
        case 1:
            if (view->m_unk371 == 0) {
                csCoinshooterView* shooter = lbl_20_bss_8;
                bool isLoaded;
                do {
                    if (shooter->m_unk45 == 0) {
                        isLoaded = false;
                        break;
                    }
                    if (shooter->m_unk358[m_unk68] == 0 || m_unk28 == NULL || m_unk30 == NULL || m_unk2C == NULL) {
                        if (!shooter->m_figEntries[m_unk68].m_entry->isReady()) {
                            isLoaded = false;
                            break;
                        }
                        shooter->m_unk358[m_unk68] = 1;
                        setFigureModel();
                    }
                    isLoaded = true;
                } while (false);
                if (isLoaded) {
                    switch (m_unk5C) {
                        case 1:
                            if (m_pos.m_x < -89.67f) {
                                setNewFigure();
                            } else {
                                m_pos.m_x -= 0.33f;
                                Matrix mtx(true);
                                mtx.setIdentity();
                                Vec3f vec(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                                vec.set(1.3f, 1.3f, 1.3f);
                                mtx.scale(&vec, &mtx);
                                ScnMdl_SetNodeMtx(static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::G3dObj*>(m_unk30)), 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                m_rigidBody->setPosition(position);
                            }
                            break;
                        case 2:
                            if (view->m_path2D0 != NULL) {
                                if (view->m_path2D0->m_state != 0 && m_unk60 <= 300.0f) {
                                    view->m_path2D0->setFrame(m_unk60);
                                    view->m_path2D0->m_nodeIndex = m_unk58;
                                    view->m_path2D0->processAnim();
                                    Vec3f pathPos;
                                    Vec3f pathRot;
                                    float pathScale;
                                    view->m_path2D0->getTRS(&pathPos, &pathRot, &pathScale);
                                    pathPos.m_y += 5.0f;
                                    m_pos.m_x = pathPos.m_x;
                                    m_pos.m_y = pathPos.m_y;
                                    m_pos.m_z = pathPos.m_z;
                                    Matrix mtx(true);
                                    mtx.setIdentity();
                                    Vec3f vec;
                                    if (m_unk60 < 10.0f || 290.0f <= m_unk60) {
                                        if (static_cast<u32>(m_unk60) % 2 < 1) {
                                            vec.set(90.0f, -100.0f, 170.0f);
                                        } else {
                                            vec.set(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                        }
                                        if (g_ecMgr->isExistEffect(m_unk6C)) {
                                            g_ecMgr->endEffect(m_unk6C);
                                        }
                                        m_unk6C = 0;
                                    } else if (m_unk44 <= view->m_unkEC) {
                                        if (g_ecMgr->isExistEffect(m_unk6C)) {
                                            g_ecMgr->setPos(m_unk6C, &m_pos);
                                        } else {
                                            m_unk6C = fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_gekitui_yotyou, 0x131, &m_pos, &effectRot, &effectScale);
                                        }
                                        vec.set(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                    } else {
                                        vec.set(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                    }
                                    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                                    vec.set(1.3f, 1.3f, 1.3f);
                                    mtx.scale(&vec, &mtx);
                                    ScnMdl_SetNodeMtx(static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::G3dObj*>(m_unk30)), 0, &mtx);
                                    mtx.setIdentity();
                                    vec.set(0.0f, 2.0f, 0.0f);
                                    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                                    ScnMdl_SetNodeMtx(m_unk28, 0, &mtx);
                                    mtx.setIdentity();
                                    vec.set(0.0f, -2.0f, 0.0f);
                                    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                                    ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                                    m_rigidBody->setPosition(position);
                                    m_unk60 += 1.0f;
                                } else {
                                    if (g_ecMgr->isExistEffect(m_unk6C)) {
                                        g_ecMgr->endEffect(m_unk6C);
                                    }
                                    m_unk6C = 0;
                                    m_unk48 = 3;
                                }
                            }
                            break;
                    }
                    if (m_unk48 == 1) {
                        int hitNum = 0;
                        for (int i = 0; i < coinNum; i++) {
                            if (coins[i]->m_unk3D == 4) {
                                hkVector4 coinCenter = coins[i]->m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
                                Vec3f coinPos(coinCenter.x, coinCenter.y, coinCenter.z);
                                Vec3f diff = coinPos - m_pos;
                                hkRigidBodyCinfo info;
                                m_rigidBody->getCinfo(info);
                                const hkConvexShape* shape = static_cast<hkConvexShape*>(info.m_shape);
                                float radius = shape->m_radius;
                                float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                                float magnitude = __fabs(lengthSquared);
                                float distance;
                                if (magnitude <= 1.17549435e-38f) {
                                    distance = 0.0f;
                                } else {
                                    distance = lengthSquared * rsqrtf(lengthSquared);
                                }
                                if (distance < 6.0f + radius) {
                                    hitNum++;
                                    coins[i]->m_unk3D = 5;
                                    coins[i]->m_unk34 = 0;
                                }
                            }
                        }
                        if (hitNum != 0) {
                            m_unk44 -= hitNum;
                            if (view->m_unk46 != 0) {
                                g_sndSystem->playSE((SndID)0x1EB9, -1, 0, 0, -1);
                            }
                            if (m_unk44 <= 0) {
                                Vec3f quakeOffset(0.0f, 0.0f, 0.0f);
                                cmReqQuake(cmQuake::Amplitude_S, &quakeOffset);
                                GXColor color = { 0xFF, 0xFF, 0xFF, 0x06 };
                                g_efScreen->requestFlash(60.0f, 8, 0x80, 1, color);
                                pad = view->m_unk60;
                                if (g_GameGlobal->getRumbleSetting(pad)) {
                                    g_gfPadSystem->startMotor(pad, 5);
                                }
                                fn_80052704(view->m_unk340[m_unk68], 1);
                                IfCoinShooterLabel label;
                                if (m_unk64 != 0) {
                                    if (view->m_unk46 != 0) {
                                        g_sndSystem->playSE((SndID)0x1EBE, -1, 0, 0, -1);
                                    }
                                    label.create(IfCoinShooterLabel::Type_1, 0, 0);
                                    label.setPos(&m_pos);
                                    fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_get_nai, 0x131, &m_pos, &effectRot, &effectScale);
                                } else {
                                    if (view->m_unk46 != 0) {
                                        g_sndSystem->playSE((SndID)0x1EBF, -1, 0, 0, -1);
                                    }
                                    label.create(IfCoinShooterLabel::Type_0, 0, 0);
                                    label.setPos(&m_pos);
                                    fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_get_aru, 0x131, &m_pos, &effectRot, &effectScale);
                                }
                                if (g_ecMgr->isExistEffect(m_unk6C)) {
                                    g_ecMgr->endEffect(m_unk6C);
                                }
                                m_unk6C = 0;
                                m_unk48 = 2;
                                m_unk4C = 20;
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (m_unk4C != 0) {
                m_unk4C--;
                m_pos.m_y += static_cast<float>(20 - m_unk4C);
                Matrix mtx(true);
                mtx.setIdentity();
                ScnMdl_SetNodeMtx(static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::G3dObj*>(m_unk30)), 0, &mtx);
                Vec3f vec(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                vec.set(0.0f, 0.3926991f * static_cast<float>(20 - m_unk4C), 0.0f);
                mtx.rot(&vec);
                vec.set(1.3f, 1.3f, 1.3f);
                mtx.scale(&vec, &mtx);
                ScnMdl_SetNodeMtx(m_unk28, 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                m_rigidBody->setPosition(position);
            } else {
                if (view->m_unk46 != 0) {
                    g_sndSystem->playSE((SndID)0x1EC9, -1, 0, 0, -1);
                }
                lbl_805A0310->showFigure(&view->m_figEntries[m_unk68]);
                m_unk48 = 3;
            }
            break;
    }
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}

void csFigure::afterOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}

void csPathArticle::checkBonusFire(const Vec3f* pos, bool hit) {
    csCoinshooterView* view = lbl_20_bss_8;
    if (hit) {
        if (view->m_unk46 != 0) {
            g_sndSystem->playSE((SndID)0x1EC7, -1, 0, 0, -1);
        }
        IfCoinShooterLabel label;
        label.create(IfCoinShooterLabel::Type_3, 0, 0);
        label.setPos(pos);
    }
    if (view->m_unk124 >= view->m_unk120) {
        view->m_unk384 = view->m_unk46 != 0 ? g_sndSystem->playSE((SndID)0x1EC5, -1, 0, 0, -1) : 0;
        view->m_unk64 = 1;
        view->m_unk378 = view->m_unk37C;
        view->m_unk374.create(IfCoinShooterLabel::Type_6, 0, 0);
        view->m_unk124 -= view->m_unk120;
    }
    lbl_805A0310->m_bonusTarget = view->m_unk124;
}


void csFigure::setFigureModel() {
    nw4r::g3d::ResFile resFile = lbl_20_bss_8->m_figEntries[m_unk68].m_entry->m_resFile;
    nw4r::g3d::ResFile::Init(&resFile);
    resFile.Bind();
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    nw4r::g3d::ResMdl resMdl = resFile.GetResMdl(0);
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    u32 size;
    m_unk28 = nw4r::g3d::ScnMdl::Construct(allocator, &size, resMdl, 0, 1, fn_801B0A28);
    nw4r::g3d::ResMat resMat = resMdl.GetResMat(0);
    resMat.Bind(resFile);
    if (m_unk2C == NULL) {
        resFile = lbl_805A0310->m_standRes;
        nw4r::g3d::ResFile::Init(&resFile);
        resFile.Bind();
        resMdl = resFile.GetResMdl(0);
        u32 standSize;
        m_unk2C = nw4r::g3d::ScnMdl::Construct(allocator, &standSize, resMdl, 0, 1, fn_801B0A28);
        resMat = resMdl.GetResMat(0);
        resMat.Bind(resFile);
    }
    m_unk30 = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, m_unk28);
    m_unk30->PushBack(m_unk2C, "pos00");
    sceneRoot->add(gfSceneRoot::Layer_Ground, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_unk30));
}

void csFigure::setNewFigure() {
    IfFigureLoader::Entry* entry;
    csCoinshooterView* view = lbl_20_bss_8;
    hkArray<csFigure*> figures;
    figures = view->m_figures;
    if (m_unk68 != 0 && view->m_unk33C[0] == 0) {
        figures[0]->setNewFigure();
    }
    m_pos.set(90.0f, -100.0f, 170.0f);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
    m_rigidBody->setPosition(position);
    if (view->m_unk35C == 1) {
        m_unk64 = 0;
        u32 figIds[20];
        bool isNew[20];
        int newNum = 0;
        for (int i = 0; i < 20; i++) {
            u16 figId = gmLotFigureForCoinshooter();
            bool notOwned = !gmCheckExistFigure(figId);
            if (notOwned) {
                figIds[19 - newNum] = figId;
                isNew[19 - newNum] = notOwned;
                newNum++;
            } else {
                figIds[i - newNum] = figId;
                isNew[i - newNum] = notOwned;
            }
        }
        float rate = 100.0f * randf();
        int index;
        if (0.0f == view->m_unk188) {
            index = 20.0f * rate / 100.0f;
        } else if (rate < view->m_unk188) {
            if (newNum != 0) {
                index = 19.0f - newNum * rate / view->m_unk188;
                if (index < 0 || index >= 20) {
                    index = 0;
                }
            } else {
                index = randi(20);
            }
        } else {
            index = randi(20);
        }
        view->m_unk340[m_unk68] = figIds[index];
        m_unk64 = isNew[index];
        {
            IfFigureLoader::EntryRef ref = IfFigureLoader::getInstance()->readRequest(view->m_unk340[m_unk68]);
            IfFigureLoader::EntryRef& dest = view->m_figEntries[m_unk68];
            entry = ref.m_entry;
            ref.m_entry = NULL;
            if (dest.m_entry != NULL) {
                dest.m_entry->destroy();
            }
            dest.m_entry = entry;
        }
        view->m_unk358[m_unk68] = 0;
        u16 rarity = gmCheckFigureRarity(static_cast<u16>(view->m_unk340[m_unk68]));
        if (rarity == 0) {
            m_unk44 = view->m_unkE8;
        } else if (rarity == 1) {
            m_unk44 = view->m_unkE4;
        } else if (rarity == 2) {
            m_unk44 = view->m_unkE0;
        } else if (rarity == 3) {
            m_unk44 = view->m_unkDC;
        } else if (rarity == 4) {
            m_unk44 = view->m_unkD8;
        } else if (rarity == 5) {
            m_unk44 = view->m_unkD4;
        } else {
            m_unk44 = 2;
        }
    }
    if (randi(2) == 0) {
        if (randi(2) == 0) {
            m_unk44++;
        } else {
            m_unk44--;
        }
    }
    if (m_unk44 < 2) {
        m_unk44 = 2;
    } else if (m_unk44 > 4) {
        m_unk44 = 4;
    }
    m_unk48 = 0;
    m_unk5C = 2;
    m_unk60 = 0.0f;
    if (m_unk68 == 0) {
        m_unk58 = randi(15);
        if (view->m_unk2D4 == 0) {
            view->m_unk2D4 = 1;
        } else {
            view->m_path2D0->startMove();
        }
        if (view->m_unk35C == 1) {
            m_unk4C = view->m_unkBC + randi(view->m_unkC0 - view->m_unkBC);
        } else {
            m_unk4C = 1;
        }
        float range = view->m_unkC4 - view->m_unkC8;
        m_unk50 = view->m_unkC8 + range * randf();
        m_unk54 = view->m_unkCC + randi(view->m_unkD0 - view->m_unkCC);
    } else {
        m_unk58 = figures[0]->m_unk58;
        m_unk54 = figures[0]->m_unk54;
        m_unk4C = m_unk54 * m_unk68 + figures[0]->m_unk4C;
        m_unk50 = figures[0]->m_unk50;
    }
    view->m_unk33C[m_unk68] = 1;
}

// The only copy of this destructor in the module; the constructor of csCoinshooter refers to it.
template class utility::SafePtr<IfFigureLoader::Entry>;

void csFigure::applyDestroy() {
    if (m_unk2C != NULL) {
        m_unk2C->Destroy();
        m_unk2C = NULL;
    }
    if (m_unk30 != NULL) {
        m_unk30->Destroy();
        m_unk30 = NULL;
    }
    if (m_unk28 != NULL) {
        m_unk28->Destroy();
        m_unk28 = NULL;
    }
}

void csEnemy::beginOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    csCoinshooterView* view = lbl_20_bss_8;
    if (view->m_unk43 != 0 || view->m_unk42 == 0) {
        return;
    }
    switch (m_state) {
        case 0:
            m_unk70 = 0;
            if (m_unk48 <= 0.0f) {
                m_state = 1;
                m_unk48 = lbl_20_data_460[m_unk50][m_unk54][m_unk58];
            } else {
                m_unk48 -= 1.0f;
            }
            break;
        case 1:
            if (m_unk48 <= 0.0f) {
                m_state = 2;
            } else {
                m_unk48 -= 1.0f;
                if (m_unk4C == 2) {
                    m_unk5C += 1.0f;
                }
            }
            break;
        case 2:
            if (m_unk50 == 4) {
                m_unk30->setUpdateRate(m_unk60);
            } else {
                m_unk30->setUpdateRate(1.0f);
            }
            switch (m_unk4C) {
                case 1: {
                    if (m_pos.m_x < -89.5f) {
                        m_pos.m_x = 90.0f;
                    } else {
                        m_pos.m_x -= 0.5f;
                    }
                    Matrix mtx(true);
                    mtx.setIdentity();
                    Vec3f vec(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
                    ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                    m_rigidBody->setPosition(position);
                    break;
                }
                case 2: {
                    csMotionPath* path = view->m_paths[m_unk50][m_unk54];
                    if (path != NULL) {
                        if ((m_unk50 == 0 && m_unk5C - lbl_20_data_460[m_unk50][m_unk54][m_unk58] >= 240.0f)
                            || (m_unk50 == 1 && m_unk5C - lbl_20_data_460[m_unk50][m_unk54][m_unk58] >= 245.0f)
                            || (m_unk50 == 2 && m_unk5C - lbl_20_data_460[m_unk50][m_unk54][m_unk58] >= 230.0f)
                            || (m_unk50 == 3 && m_unk5C - lbl_20_data_460[m_unk50][m_unk54][m_unk58] >= 460.0f)
                            || (m_unk50 == 4 && m_unk5C - lbl_20_data_460[m_unk50][m_unk54][m_unk58] >= 540.0f)) {
                            m_pos.set(90.0f, -100.0f, -130.0f);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                            m_rigidBody->setPosition(position);
                            m_state = 4;
                        } else if (path->m_state != 0) {
                            path->setFrame(m_unk5C);
                            if (m_unk50 == 1 && m_unk54 >= 2) {
                                switch (m_unk58) {
                                    case 0:
                                    case 1:
                                        path->m_nodeIndex = m_unk58 + 1;
                                        break;
                                    case 2:
                                    case 3:
                                        path->m_nodeIndex = m_unk58 + 2;
                                        break;
                                    case 4:
                                    case 5:
                                        path->m_nodeIndex = m_unk58 + 3;
                                        break;
                                }
                            } else {
                                path->m_nodeIndex = m_unk58;
                            }
                            path->processAnim();
                            Vec3f pathPos;
                            Vec3f pathRot;
                            float pathScale;
                            path->getTRS(&pathPos, &pathRot, &pathScale);
                            if (m_unk50 == 2 && m_unk54 >= 3) {
                                pathPos.m_x += m_unk68;
                                pathPos.m_y += m_unk6C;
                            }
                            m_pos.m_x = pathPos.m_x;
                            m_pos.m_y = pathPos.m_y;
                            m_pos.m_z = pathPos.m_z;
                            Matrix mtx(true);
                            mtx.setIdentity();
                            fn_8003F074(&mtx, m_pos.m_x, m_pos.m_y, m_pos.m_z);
                            Vec3f vec(pathRot.m_x, pathRot.m_y, pathRot.m_z);
                            vec.set(0.017453292f * vec.m_x, 0.017453292f * vec.m_y, 0.017453292f * vec.m_z);
                            mtx.rot(&vec);
                            vec.set(pathScale, pathScale, pathScale);
                            mtx.scale(&vec, &mtx);
                            ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                            m_rigidBody->setPosition(position);
                            if (m_unk50 == 4) {
                                m_unk5C += m_unk60;
                            } else {
                                m_unk5C += 1.0f;
                            }
                        } else {
                            m_pos.set(90.0f, -100.0f, -130.0f);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                            m_rigidBody->setPosition(position);
                            m_state = 4;
                        }
                    }
                    break;
                }
            }
            m_unk2C->UpdateFrame();
            hitCoinCheck();
            break;
        case 3: {
            if (g_ecMgr->isExistEffect(m_unk70)) {
                Vec3fAdd(&m_unk74, &m_unk74, &m_unk80);
                g_ecMgr->setPos(m_unk70, &m_unk74);
            }
            Matrix mtx(true);
            mtx.setIdentity();
            fn_8003F074(&mtx, m_pos.m_x, m_pos.m_y, m_pos.m_z);
            ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
            m_unk30->setFrame(0.0f);
            m_unk30->setUpdateRate(0.0f);
            m_unk2C->UpdateFrame();
            break;
        }
        case 4: {
            Matrix mtx(true);
            mtx.setIdentity();
            fn_8003F074(&mtx, m_pos.m_x, m_pos.m_y, m_pos.m_z);
            ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
            m_unk30->setFrame(0.0f);
            m_unk30->setUpdateRate(0.0f);
            m_unk2C->UpdateFrame();
            break;
        }
    }
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}

void csEnemy::afterOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}


void csEnemy::setEnemyModel() {
    csCoinshooterView* view = lbl_20_bss_8;
    m_unk2C = view->m_enemyModels[m_unk50][m_unk58];
    m_unk30 = view->m_enemyAnims[m_unk50][m_unk58];
    m_unk30->setFrame(0.0f);
    m_unk30->setUpdateRate(1.0f);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, m_unk2C);
    Matrix mtx(true);
    mtx.setIdentity();
    fn_8003F074(&mtx, m_pos.m_x, m_pos.m_y, m_pos.m_z);
    ScnMdl_SetNodeMtx(m_unk2C, 0, &mtx);
    m_unk2C->UpdateFrame();
}

void csEnemy::makeNewEnemy() {
    csCoinshooterView* view = lbl_20_bss_8;
    int index = view->m_enemies.getSize();
    hkArray<csEnemy*> enemies;
    enemies = view->m_enemies;
    m_rigidBody = enemies[0]->m_rigidBody->clone();
    enemies[0]->m_rigidBody->m_world->addEntity(m_rigidBody, 1);
    hkRigidBody* rigidBody = m_rigidBody;
    rigidBody->addCollisionListener(static_cast<hkCollisionListener*>(&static_cast<phCollisionEvent&>(*this)));
    phCollisionEvent* event = &static_cast<phCollisionEvent&>(*this);
    rigidBody->addEntityListener(event);
    m_unk4C = enemies[0]->m_unk4C;
    m_unk50 = enemies[0]->m_unk50;
    m_unk54 = enemies[0]->m_unk54;
    m_unk60 = enemies[0]->m_unk60;
    m_unk68 = enemies[0]->m_unk68;
    m_unk6C = enemies[0]->m_unk6C;
    m_unk58 = index;
    m_unk5C = 0.0f;
    m_unk40 = enemies[0]->m_unk40;
    m_pos.set(90.0f, -100.0f, -130.0f);
    m_state = 0;
    m_unk48 = enemies[0]->m_unk48;
    setEnemyModel();
}

void csEnemy::hitCoinCheck() {
    csCoinshooterView* view = lbl_20_bss_8;
    int coinSize = view->m_coins.getSize();
    int coinNum = coinSize;
    hkArray<csCoin*> coins;
    coins = view->m_coins;
    int hitNum = 0;
    for (int i = 0; i < coinNum; i++) {
        if (coins[i]->m_unk3D == 4) {
            hkVector4 coinCenter = coins[i]->m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
            Vec3f coinPos(coinCenter.x, coinCenter.y, coinCenter.z);
            Vec3f diff = coinPos - m_pos;
            hkRigidBodyCinfo info;
            m_rigidBody->getCinfo(info);
            const hkConvexShape* shape = static_cast<hkConvexShape*>(info.m_shape);
            float radius = shape->m_radius;
            float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            float magnitude = __fabs(lengthSquared);
            float distance;
            if (magnitude <= 1.17549435e-38f) {
                distance = 0.0f;
            } else {
                distance = lengthSquared * rsqrtf(lengthSquared);
            }
            if (distance < 8.0f + radius) {
                if (m_unk50 != 4) {
                    m_unk80 = m_pos - coinPos;
                    m_unk80.normalize();
                    Vec3fScale(&m_unk80, &m_unk80, 0.625f);
                    coins[i]->m_unk3D = 5;
                } else {
                    coins[i]->m_unk3D = 6;
                }
                hitNum++;
                coins[i]->m_unk34 = 0;
            }
        }
    }
    Vec3f effectRot(0.0f, 0.0f, 0.0f);
    Vec3f effectScale(1.0f, 1.0f, 1.0f);
    if (hitNum != 0) {
        if (m_unk50 != 4) {
            m_unk40 -= hitNum;
            if (m_unk40 <= 0) {
                s32 seHandle = view->m_unk46 != 0 ? g_sndSystem->playSE((SndID)0x1EC0, -1, 0, 0, -1) : 0;
                switch (csWorld::getEnemyKillCount()) { // the pitch goes up a major scale
                    case 0:
                        g_sndSystem->setPitch(seHandle, 0.66741991f);
                        break;
                    case 1:
                        g_sndSystem->setPitch(seHandle, 0.74915355f);
                        break;
                    case 2:
                        g_sndSystem->setPitch(seHandle, 0.84089643f);
                        break;
                    case 3:
                        g_sndSystem->setPitch(seHandle, 0.8908987f);
                        break;
                    case 4:
                        g_sndSystem->setPitch(seHandle, 1.0f);
                        break;
                    case 5:
                        g_sndSystem->setPitch(seHandle, 1.122462f);
                        break;
                    case 6:
                        g_sndSystem->setPitch(seHandle, 1.2599211f);
                        break;
                    case 7:
                    default:
                        g_sndSystem->setPitch(seHandle, 1.4142135f);
                        break;
                }
                m_unk70 = fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_zako_bakuhatu, 0x131, &m_pos, &effectRot, &effectScale);
                m_unk74 = m_pos;
                view->m_unk364 = m_pos;
                switch (m_unk50) {
                    case 0:
                        view->m_unk124 += view->m_unk135;
                        break;
                    case 1:
                        view->m_unk124 += view->m_unk134;
                        break;
                    case 2:
                        view->m_unk124 += view->m_unk136;
                        break;
                    case 3:
                        view->m_unk124 += view->m_unk137;
                        break;
                }
                csPathArticle::checkBonusFire(&Vec3f(m_pos), false);
                m_pos.set(90.0f, -100.0f, -130.0f);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
                m_rigidBody->setPosition(position);
                m_state = 3;
            } else {
                s32 seHandle;
                if (view->m_unk46 != 0) {
                    seHandle = g_sndSystem->playSE((SndID)0x1EB8, -1, 0, 0, -1);
                } else {
                    seHandle = 0;
                }
            }
        } else {
            if (view->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1EC1, -1, 0, 0, -1);
            }
            fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_muteki, 0x131, &m_pos, &effectRot, &effectScale);
        }
    }
}

void csEnemy::applyDestroy() {
    if (m_unk28 != NULL) {
        m_unk28->Destroy();
        m_unk28 = NULL;
    }
}

void csMissile::beginOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    int pad;
    csCoinshooterView* view = lbl_20_bss_8;
    if (view->m_unk43 != 0 || view->m_unk42 == 0) {
        return;
    }
    int coinSize = view->m_coins.getSize();
    int coinNum = coinSize;
    hkArray<csCoin*> coins;
    coins = view->m_coins;
    Vec3f move;
    move = m_unk4C - m_unk40;
    Vec3f rest;
    Vec3f effectRot(0.0f, 0.0f, 0.0f);
    Vec3f effectScale(1.0f, 1.0f, 1.0f);
    if (m_unk5C != 0) {
        rest = m_unk4C - m_pos;
        move.normalize();
        Vec3fScale(&move, &move, m_unk3C);
    }
    switch (m_unk5C) {
        case 0:
            if (m_unk60 == 0) {
                if (m_unk68 == 0) {
                    if (view->m_unk46 != 0) {
                        g_sndSystem->playSE((SndID)0x1EC2, -1, 0, 0, -1);
                    }
                    GXColor color = { 0x80, 0x00, 0x00, 0x30 };
                    g_efScreen->requestFlash(90.0f, 8, 0x80, 3, color);
                }
                m_unk5C = 1;
                m_pos = m_unk40;
                m_label.create(IfCoinShooterLabel::Type_2, 0, 0);
                Vec3f offset;
                offset = move;
                offset.normalize();
                Vec3fScale(&offset, &offset, 10.0f);
                m_unk70 = fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_missile_kemuri, 0x131, &(m_pos - offset), &effectRot, &effectScale);
            } else {
                m_unk60--;
            }
            break;
        case 1: {
            float moveLength = move.length();
            if (rest.length() <= moveLength) {
                if (view->m_unk46 != 0) {
                    g_sndSystem->playSE((SndID)0x1EC4, -1, 0, 0, -1);
                }
                m_pos = m_unk4C;
                int coinLoss = view->m_unk68 * view->m_unk111 / 100;
                if (coinLoss > view->m_unk114) {
                    coinLoss = view->m_unk114;
                }
                if (coinLoss < view->m_unk118) {
                    coinLoss = view->m_unk118;
                    if (static_cast<u32>(view->m_unk68) < static_cast<u32>(coinLoss)) {
                        coinLoss = view->m_unk68;
                    }
                }
                view->m_unk68 -= coinLoss;
                if (coinLoss != 0) {
                    lbl_805A0310->setCoinCount(-coinLoss, true);
                }
                if (view->m_unk124 > view->m_unk11C) {
                    view->m_unk124 -= view->m_unk11C;
                } else {
                    view->m_unk124 = 0;
                }
                lbl_805A0310->m_bonusTarget = view->m_unk124;
                if (g_ecMgr->isExistEffect(m_unk70)) {
                    g_ecMgr->endEffect(m_unk70);
                    m_unk70 = 0;
                }
                fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_missile_bakuhatu, 0x131, &m_pos, &effectRot, &effectScale);
                Vec3f quakeOffset(0.0f, 0.0f, 0.0f);
                cmReqQuake(cmQuake::Amplitude_XL, &quakeOffset);
                GXColor color = { 0xFF, 0x40, 0x00, 0x60 };
                g_efScreen->requestFlash(30.0f, 8, 0x80, 4, color);
                pad = view->m_unk60;
                if (g_GameGlobal->getRumbleSetting(pad)) {
                    g_gfPadSystem->startMotor(pad, 10);
                }
                m_unk5C = 2;
            } else {
                Vec3fAdd(&m_pos, &m_pos, &move);
                int hitNum = 0;
                for (int i = 0; i < coinNum; i++) {
                    if (coins[i]->m_unk3D == 4) {
                        hkVector4 coinCenter = coins[i]->m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
                        Vec3f coinPos(coinCenter.x, coinCenter.y, coinCenter.z);
                        Vec3f diff = coinPos - m_pos;
                        hkRigidBodyCinfo info;
                        m_rigidBody->getCinfo(info);
                        const hkConvexShape* shape = static_cast<hkConvexShape*>(info.m_shape);
                        float radius = shape->m_radius;
                        float lengthSquared = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                        float magnitude = __fabs(lengthSquared);
                        float distance;
                        if (magnitude <= 1.17549435e-38f) {
                            distance = 0.0f;
                        } else {
                            distance = lengthSquared * rsqrtf(lengthSquared);
                        }
                        if (distance < 6.0f + radius) {
                            hitNum++;
                            coins[i]->m_unk3D = 5;
                            coins[i]->m_unk34 = 0;
                        }
                    }
                }
                if (hitNum != 0) {
                    if (view->m_unk370 >= 4) {
                        m_unk58 = 0;
                    } else {
                        m_unk58 -= hitNum;
                    }
                    if (m_unk58 <= 0) {
                        if (view->m_unk46 != 0) {
                            g_sndSystem->playSE((SndID)0x1EC3, -1, 0, 0, -1);
                        }
                        Vec3f quakeOffset(0.0f, 0.0f, 0.0f);
                        cmReqQuake(cmQuake::Amplitude_S, &quakeOffset);
                        pad = view->m_unk60;
                        if (g_GameGlobal->getRumbleSetting(pad)) {
                            g_gfPadSystem->startMotor(pad, 5);
                        }
                        view->m_unk124 += view->m_unk128;
                        csPathArticle::checkBonusFire(&Vec3f(m_pos), true);
                        if (g_ecMgr->isExistEffect(m_unk70)) {
                            g_ecMgr->endEffect(m_unk70);
                        }
                        fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_missile_bakuhatu, 0x131, &m_pos, &effectRot, &effectScale);
                        m_pos.set(0.0f, 0.0f, 100.0f);
                        m_unk5C = 3;
                    } else if (view->m_unk46 != 0) {
                        g_sndSystem->playSE((SndID)0x1EB8, -1, 0, 0, -1);
                    }
                }
            }
            if (m_unk5C == 1) {
                Vec3f offset;
                offset = move;
                offset.normalize();
                Vec3fScale(&offset, &offset, 10.0f);
                if (g_ecMgr->isExistEffect(m_unk70)) {
                    g_ecMgr->setPos(m_unk70, &(m_pos - offset));
                }
            }
            break;
        }
        case 2:
            m_pos.set(0.0f, 0.0f, 100.0f);
            m_unk5C = 3;
            m_unk60 = randi(240) + 120;
            break;
        case 3:
            if (g_ecMgr->isExistEffect(m_unk70)) {
                g_ecMgr->endEffect(m_unk70);
            }
            break;
    }
    Matrix mtx(true);
    mtx.setIdentity();
    Vec3f vec(m_pos.m_x, m_pos.m_y, m_pos.m_z);
    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
    vec.set(0.0f, nw4r::math::Atan2Rad(move.m_x, move.m_z), 0.0f);
    mtx.rot(&vec);
    ScnMdl_SetNodeMtx(m_unk28, 0, &mtx);
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
    m_rigidBody->setPosition(position);
    if (m_unk5C == 1) {
        m_label.setPos(&m_pos);
    }
    m_unk28->UpdateFrame();
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}

void csMissile::afterOperation() {
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->lock();
    lbl_20_bss_8->m_physicsWorld->m_inner->m_world->unlock();
}

void csMissile::setMissileFirstPosition(int index) {
    double speedAbs;
    float speedRange;
    csCoinshooterView* view = lbl_20_bss_8;
    hkArray<csMissile*> missiles;
    missiles = view->m_missiles;
    Vec3f pos;
    pos.m_y = 0.0f;
    float range;
    if (view->m_unk370 >= 4) {
        switch (index % 3) {
            case 1:
                range = 85.0f * randf();
                break;
            case 0:
                range = 85.0f + 170.0f * randf();
                break;
            case 2:
                range = 255.0f + 85.0f * randf();
                break;
        }
    } else {
        range = 340.0f * randf();
    }
    if (range < 85.0f) {
        pos.m_x = -85.0f;
        pos.m_z = -215.0f + range;
    } else if (range < 255.0f) {
        range -= 85.0f;
        pos.m_z = -215.0f;
        pos.m_x = range - 85.0f;
    } else {
        range -= 255.0f;
        pos.m_x = 85.0f;
        pos.m_z = -215.0f + range;
    }
    m_unk40.set(pos.m_x, pos.m_y, pos.m_z);
    float width = 60.0f * randf();
    pos.m_x = width - 30.0f;
    pos.m_z = 0.0f;
    m_unk4C.set(pos.m_x, pos.m_y, pos.m_z);
    pos = m_unk4C - m_unk40;
    speedAbs = fabs(view->m_unk104 - view->m_unk100);
    speedRange = speedAbs;
    float speed = speedRange * randf();
    double minSpeed = view->m_unk100 < view->m_unk104 ? view->m_unk100 : view->m_unk104;
    m_unk3C = static_cast<float>(minSpeed) + speed;
    m_pos.m_x = m_unk40.m_x;
    m_pos.m_y = m_unk40.m_y;
    m_pos.m_z = m_unk40.m_z;
    m_pos.m_y = -100.0f;
    hkVector4 position(m_pos.m_x, m_pos.m_y, m_pos.m_z);
    m_rigidBody->setPosition(position);
    m_unk5C = 0;
    m_unk68 = index;
    if (index == 0) {
        m_unk60 = view->m_unkF8 + randi(view->m_unkFC - view->m_unkF8);
        m_unk58 = view->m_unk108;
        m_unk64 = 0;
    } else {
        m_unk60 = missiles[0]->m_unk60;
        m_unk58 = missiles[0]->m_unk58;
        if (view->m_unk370 >= 4) {
            m_unk64 = static_cast<u8>(view->m_unk10F + randi(view->m_unk110 - view->m_unk10F));
            m_unk60 += m_unk64;
        } else {
            m_unk64 = 0;
        }
    }
}

void csMissile::makeNewMissile() {
    hkRigidBody* rigidBody;
    csCoinshooterView* view = lbl_20_bss_8;
    u32 index = view->m_missiles.getSize();
    hkArray<csMissile*> missiles;
    missiles = view->m_missiles;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    u32 size;
    m_unk28 = nw4r::g3d::ScnMdl::Construct(allocator, &size, view->m_unk19C, 0, 1, fn_801B0A28);
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    nw4r::g3d::ResFile resFile = view->m_unk334;
    m_unk2C = new (Heaps::MenuInstance) gfModelAnimation(&nw4r::g3d::ResFile(resFile), &nw4r::g3d::ResMdl(view->m_unk19C), true, static_cast<u32>(0), Heaps::MenuInstance);
    m_unk2C->_spacer[0] = 0;
    gfModelAnimation::bind(m_unk28, m_unk2C);
    m_unk2C->setFrame(0.0f);
    m_unk2C->setUpdateRate(1.0f);
    Matrix mtx(true);
    mtx.setIdentity();
    Vec3f vec(0.0f, -100.0f, 0.0f);
    fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
    vec.set(0.0f, 0.0f, 0.0f);
    mtx.rot(&vec);
    ScnMdl_SetNodeMtx(m_unk28, 0, &mtx);
    sceneRoot->add(gfSceneRoot::Layer_Ground, m_unk28);
    m_rigidBody = missiles[0]->m_rigidBody->clone();
    missiles[0]->m_rigidBody->m_world->addEntity(m_rigidBody, 1);
    rigidBody = m_rigidBody;
    rigidBody->addCollisionListener(static_cast<hkCollisionListener*>(&static_cast<phCollisionEvent&>(*this)));
    phCollisionEvent* event = &static_cast<phCollisionEvent&>(*this);
    rigidBody->addEntityListener(event);
    setMissileFirstPosition(index);
}

void csMissile::applyDestroy() {
    if (m_unk28 != NULL) {
        m_unk28->Destroy();
        m_unk28 = NULL;
    }
}

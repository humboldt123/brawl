// BYTES: both functions of this unit that read three or more constants address each one by itself.
#pragma pool_data off
#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#define HK_VECTOR4_XYZ_CTOR
// MATCH-ONLY: operand forms of the inlined vector functions in this unit.
#define HK_VECTOR4_PLAIN_OPERANDS
#define HK_QUATERNION_AXIS_ANGLE_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#include <types.h>
#include <math.h>
#include <ec/ec_mgr.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <havok/hkWorld.h>
#include <havok/hkEntity.h>
#include <havok/hkRigidBody.h>
#include <havok/hkGroupFilter.h>
#include <havok/hkMatrix4.h>
#include <havok/hkRotation.h>
#include <havok/hkTransform.h>
#include <mt/mt_matrix.h>
#include <mt/mt_trig.h>
#include <mt/mt_vector.h>
#include <nw4r/math/math_triangular.h>
#include <ph/ph_world.h>
#include <ph/ph_actor.h>
#include <snd/snd_system.h>

extern "C" nw4r::g3d::ScnMdl* fn_801B0A28(u8*, MEMAllocator*, nw4r::g3d::ResMdl, nw4r::math::MTX34*, u32*, nw4r::math::MTX34*,
                                         nw4r::math::MTX33*, nw4r::math::MTX34*, int, int,
                                         nw4r::g3d::DrawResMdlReplacement*, u32*, int);
// The setter of the world's collision filter (as declared in ph_Interface.cpp).
extern "C" void fn_802EFD3C(hkWorld* world, hkCollisionFilter* filter, hkBool runUpdate, int updateMode, int collectionMode);

extern "C" u32 fn_8005F7FC(ecMgr* mgr, EfID effectId, u32 resourceId, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* scnMdl, u32 node, const Matrix* mtx);

// MATCH-ONLY: the same body as in cs_figure.cpp, inlined here.
inline float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// The posture as a 3x4 matrix, from copies of its columns (as in ph_capsule_shape.cpp).
static inline void phToMtx34(nw4r::math::MTX34* out, const hkMatrix4& in) {
    hkVector4 c0;
    c0 = in.m_col0;
    hkVector4 c1;
    c1 = in.m_col1;
    hkVector4 c2;
    c2 = in.m_col2;
    hkVector4 c3;
    c3 = in.m_col3;
    out->_00 = c0.x;
    out->_01 = c1.x;
    out->_02 = c2.x;
    out->_03 = c3.x;
    out->_10 = c0.y;
    out->_11 = c1.y;
    out->_12 = c2.y;
    out->_13 = c3.y;
    out->_20 = c0.z;
    out->_21 = c1.z;
    out->_22 = c2.z;
    out->_23 = c3.z;
}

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

class csWorld : public csElement, public phWorld {
};

class csModule {
public:
    u8 m_unk00[0x10];
    csWorld* m_world; // 0x10
};

class csCoin;

class csCoinshooter {
public:
    u8 m_unk00[0x42];
    u8 m_unk42;                     // 0x42
    u8 m_unk43;                     // 0x43
    u8 m_unk44[2];
    u8 m_isSoundReady;              // 0x46 the sound group is loaded
    u8 m_unk47[0x58 - 0x47];
    float m_unk58;                  // 0x58 HYPOTHESIS: the power of the shot
    u8 m_unk5C;                     // 0x5C HYPOTHESIS: no rumble
    s32 m_padNo;                    // 0x60
    u8 m_unk64;                     // 0x64
    u32 m_coinCount;                // 0x68
    s32 m_unk6C;                    // 0x6C
    s32 m_unk70;                    // 0x70
    s32 m_unk74;                    // 0x74
    s32 m_unk78;                    // 0x78
    u8 m_unk7C;                     // 0x7C
    u8 m_unk80[0x88 - 0x80];
    float m_unk88;                  // 0x88
    u8 m_unk8C[0x198 - 0x8C];
    nw4r::g3d::ResMdl m_coinResMdl; // 0x198
    u32 m_unk19C;                   // 0x19C
    hkGroupFilter m_groupFilter;    // 0x1A0
    u8 m_unk23C[0x38C - 0x23C];
    float m_unk38C;                 // 0x38C HYPOTHESIS: the angle of the cannon in degrees
    float m_unk390;                 // 0x390
    float m_unk394;                 // 0x394
    float m_unk398;                 // 0x398
    u8 m_unk39C[0x4C0 - 0x39C];
    csModule* m_module;             // 0x4C0
    hkArray<csCoin*> m_coins;       // 0x4C4
};

extern csCoinshooter* lbl_20_bss_8;
extern u8 lbl_20_data_9A;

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
    u8 m_unk3E;                  // 0x3E
    u8 m_unk3F;                  // 0x3F

    csCoin();
    virtual ~csCoin();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void applyDestroy();
    void makeNewCoin();
    inline void addListeners(hkRigidBody* rigidBody);
};

csCoin::csCoin() {
    m_scnMdl = NULL;
    m_rigidBody = NULL;
    m_unk2C = 0.4f;
    m_unk30 = 0.04f;
    m_unk38 = 30;
    m_unk3E = 0;
    m_unk3F = 0;
}

csCoin::~csCoin() {
}

void csCoin::beginOperation() {
    lbl_20_bss_8->m_module->m_world->m_hkWorld->lock();
    csCoinshooter* shooter = lbl_20_bss_8;
    if (shooter->m_unk43 != 0 || shooter->m_unk42 == 0) {
        return;
    }
    // MATCH-ONLY: declared here for the registers of cases 1, 4 and 6.
    hkReal inverse;
    float distance;
    Vec3f effectRot(0.0f, 0.0f, 0.0f);
    Vec3f effectScale(1.0f, 1.0f, 1.0f);
    float angle = 0.017453292f * shooter->m_unk38C;
    switch (m_unk3D) {
        case 0:
            if (m_unk3C != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1EB5, -1, 0, 0, -1);
                }
                if (shooter->m_unk5C == 0) {
                    // MATCH-ONLY: the converted copy bound to a reference.
                    const int& padNo = static_cast<int>(shooter->m_padNo);
                    if (g_GameGlobal->getRumbleSetting(padNo)) {
                        g_gfPadSystem->startMotor(padNo, 4);
                    }
                }
                m_rigidBody->setMass(0.01f);
                m_rigidBody->m_material.m_friction = 0.001f;
                m_rigidBody->m_material.m_restitution = 0.001f;
                m_unk34 = 0;
                m_unk3D = 1;
            }
            break;
        case 1:
            if (++m_unk34 == 4) {
                if (shooter->m_unk5C == 0) {
                    g_gfPadSystem->stopMotorH(shooter->m_padNo);
                }
            } else if (m_unk34 > 5) {
                m_unk3D = 2;
                m_unk34 = 0;
                if (shooter->m_unk64 != 0) {
                    m_unk38 = shooter->m_unk70;
                } else {
                    m_unk38 = shooter->m_unk6C;
                }
                if (lbl_20_data_9A != 0) {
                    m_unk38 = 0;
                    if (shooter->m_unk64 != 0) {
                        shooter->m_unk7C = shooter->m_unk78;
                    } else {
                        shooter->m_unk7C = shooter->m_unk74;
                    }
                }
            } else {
                hkVector4 start;
                start.x = 5.826f;
                start.y = 4.2f + 1.6f * (5 - m_unk34);
                start.z = -0.696f - 0.8f * (5 - m_unk34);
                Vec3f startPos(start.x, start.y, start.z);
                Vec3f center(0.0f, 4.2f, 0.0f);
                Vec3f offset(startPos.m_x, 0.0f, startPos.m_z);
                float lengthSquared = offset.m_z * offset.m_z + (offset.m_x * offset.m_x + offset.m_y * offset.m_y);
                double absolute = __fabs(lengthSquared);
                float magnitude = absolute;
                if (magnitude <= 1.17549435e-38f) {
                    distance = 0.0f;
                } else {
                    distance = lengthSquared * rsqrtf(lengthSquared);
                }
                float direction = nw4r::math::Atan2Rad(offset.m_x, offset.m_z) - angle;
                hkVector4 position(distance * mtSinf(direction), start.y, -distance * mtCosf(direction), 1.0f);
                hkQuaternion rotation(hkVector4(0.0f, 1.0f, 0.0f), angle);
                hkRotation matrix;
                matrix.set(rotation);
                hkTransform transform;
                transform.m_rotation = matrix;
                transform.m_translation = position;
                m_rigidBody->setTransform(transform);
            }
            break;
        case 2:
            if (++m_unk34 >= m_unk38) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1EB7, -1, 0, 0, -1);
                }
                m_unk3D = 3;
                m_unk34 = 0;
            } else {
                hkVector4 start;
                start.x = 5.826f;
                start.y = 4.2f;
                start.z = -0.696f;
                Vec3f startPos(start.x, start.y, start.z);
                Vec3f center(0.0f, 4.2f, 0.0f);
                float distance = (startPos - center).length();
                float direction = nw4r::math::Atan2Rad(startPos.m_x, startPos.m_z) - angle;
                hkVector4 position(distance * mtSinf(direction), start.y, -distance * mtCosf(direction), 1.0f);
                hkQuaternion rotation(hkVector4(0.0f, 1.0f, 0.0f), angle);
                hkRotation matrix;
                matrix.set(rotation);
                hkTransform transform;
                transform.m_rotation = matrix;
                transform.m_translation = position;
                m_rigidBody->setTransform(transform);
            }
            break;
        case 3:
            if (m_unk34 == 0) {
                hkVector4 position(0.0f, 4.2f, 0.0f);
                m_rigidBody->setPosition(position);
                hkVector4 velocity;
                velocity.set(80.0f * mtSinf(-angle), 0.0f, -80.0f * mtCosf(-angle), 1.0f);
                velocity.x = velocity.x * shooter->m_unk58;
                velocity.y = 0.0f;
                velocity.z = velocity.z * shooter->m_unk58;
                m_rigidBody->setLinearVelocity(velocity);
                velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                m_rigidBody->setAngularVelocity(velocity);
                m_unk34++;
            } else {
                m_unk34++;
                hkVector4 current = m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
                float height = 4.01f; // MATCH-ONLY: a named constant stays in one register
                Vec3f currentPos(current.x, height, current.z);
                Vec3f center(0.0f, height, 0.0f);
                float distance = (currentPos - center).length();
                hkVector4 position(distance * mtSinf(-angle), height, -distance * mtCosf(-angle), 1.0f);
                if (distance >= 27.0f) {
                    hkVector4 direction = position;
                    direction.y = 0.0f;
                    direction.normalize3();
                    hkVector4 linearVelocity = m_rigidBody->getMotion()->m_linearVelocity;
                    direction.mul4(linearVelocity.length3());
                    m_rigidBody->setLinearVelocity(direction);
                    // MATCH-ONLY: the comma operators below fix the order of two loads.
                    m_rigidBody->getMotion()->m_motionState.m_linearDamping = (0, shooter->m_unk88);
                    hkVector4 angularVelocity = m_rigidBody->getMotion()->m_angularVelocity;
                    float spinX;
                    if (shooter->m_unk58 < 2.7f) {
                        spinX = -35.7f - 0.5f * (shooter->m_unk58 - 2.5f) / 0.2f;
                    } else if (shooter->m_unk58 < 2.85f) {
                        spinX = -36.2f - -0.1f * (shooter->m_unk58 - 2.7f) / 0.15f;
                    } else if (shooter->m_unk58 < 3.0f) {
                        spinX = -36.1f - 0.1f * (shooter->m_unk58 - 2.85f) / 0.15f;
                    } else if (shooter->m_unk58 < 5.0f) {
                        spinX = -36.2f - 1.6f * (shooter->m_unk58 - 3.0f) / 2.0f;
                    } else if (shooter->m_unk58 < 5.4f) {
                        spinX = -36.2f - (shooter->m_unk58 - 5.0f) / 0.4f;
                    } else if (shooter->m_unk58 < 5.5f) {
                        spinX = -36.2f - 0.6f * (shooter->m_unk58 - 5.4f) / 0.1f;
                    } else if (shooter->m_unk58 < 5.6f) {
                        spinX = -37.6f;
                    } else if (shooter->m_unk58 < 5.75f) {
                        spinX = -37.6f + 0.2f * (shooter->m_unk58 - 5.6f) / 0.15f;
                    } else if (shooter->m_unk58 < 5.9f) {
                        spinX = -37.8f - 0.7f * (shooter->m_unk58 - 5.75f) / 0.15f;
                    } else if (shooter->m_unk58 < 6.0f) {
                        spinX = -38.5f - -1.3f * (shooter->m_unk58 - 5.9f) / 0.1f;
                    } else if (shooter->m_unk58 < 6.04f) {
                        spinX = -37.2f - 0.8f * (shooter->m_unk58 - 6.0f) / 0.04f;
                    } else if (shooter->m_unk58 < 6.1f) {
                        spinX = -38.0f;
                    } else if (shooter->m_unk58 < 6.14f) {
                        spinX = -38.0f - 0.6f * (shooter->m_unk58 - 6.1f) / 0.04f;
                    } else if (shooter->m_unk58 < 6.2f) {
                        spinX = -38.6f - -0.6f * (shooter->m_unk58 - 6.14f) / 0.06f;
                    } else if (shooter->m_unk58 < 6.22f) {
                        spinX = -38.0f - 0.6f * (shooter->m_unk58 - 6.2f) / 0.02f;
                    } else if (shooter->m_unk58 < 6.3f) {
                        spinX = -38.6f - -0.6f * (shooter->m_unk58 - 6.22f) / 0.08f;
                    } else if (shooter->m_unk58 < 6.5f) {
                        spinX = -38.0f;
                    } else if (shooter->m_unk58 < 6.66f) {
                        spinX = -38.0f - -1.6f * (shooter->m_unk58 - 6.5f) / 0.16f;
                    } else if (shooter->m_unk58 < 6.77f) {
                        spinX = -36.4f - (shooter->m_unk58 - 6.66f) / 0.11f;
                    } else if (shooter->m_unk58 < 6.8f) {
                        spinX = -37.4f - -1.0f * (shooter->m_unk58 - 6.77f) / 0.03f;
                    } else if (shooter->m_unk58 < 6.84f) {
                        spinX = -36.4f;
                    } else if (shooter->m_unk58 < 6.87f) {
                        spinX = -36.2f - 1.6f * (shooter->m_unk58 - 6.84f) / 0.14f;
                    } else if (shooter->m_unk58 < 6.9f) {
                        spinX = -36.2f;
                    } else if (shooter->m_unk58 < 7.0f) {
                        spinX = -37.8f;
                    } else if (shooter->m_unk58 < 7.5f) {
                        spinX = -38.0f;
                    } else if (shooter->m_unk58 < 7.8f) {
                        spinX = -38.0f - -0.6f * (shooter->m_unk58 - 7.5f) / 0.3f;
                    } else if (shooter->m_unk58 < 9.0f) {
                        if (shooter->m_unk58 < 7.95f || 8.04f <= shooter->m_unk58) {
                            spinX = -42.2f;
                        } else if (shooter->m_unk58 < 8.0f) {
                            spinX = -38.9f - 1.5f * (shooter->m_unk58 - 7.95f) / 0.05f;
                        } else if (shooter->m_unk58 < 8.01f) {
                            spinX = -40.4f - 0.3f * (shooter->m_unk58 - 8.0f) / 0.01f;
                        } else if (shooter->m_unk58 < 8.02f) {
                            spinX = -40.7f - 0.9f * (shooter->m_unk58 - 8.01f) / 0.01f;
                        } else {
                            spinX = -41.6f;
                        }
                    } else {
                        spinX = -42.2f;
                    }
                    float spinZ = 30.0f * mtSinf(angle);
                    float phase = 3.1415927f * (shooter->m_unk58 - 5.615f) / 0.715f;
                    spinZ += 5.24f * mtSinf(phase);
                    m_rigidBody->setAngularVelocity(hkVector4(spinX, 0.0f, spinZ, 1.0f));
                    hkQuaternion rotation(hkVector4(0.0f, 1.0f, 0.0f), angle);
                    hkRotation matrix;
                    matrix.set(rotation);
                    hkTransform transform;
                    transform.m_rotation = matrix;
                    transform.m_translation = position;
                    m_rigidBody->setTransform(transform);
                    (0, m_rigidBody)->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 2;
                    fn_802EFD3C(m_rigidBody->m_world, &shooter->m_groupFilter, true, 0, 1);
                    m_rigidBody->setMass(shooter->m_unk394);
                    m_rigidBody->m_material.m_friction = shooter->m_unk398;
                    m_rigidBody->m_material.m_restitution = 0.4f;
                    if (shooter->m_isSoundReady != 0) {
                        g_sndSystem->playSE((SndID)0x1ECF, -1, 0, 0, -1);
                    }
                    m_unk34 = 0;
                    m_unk3F = 0;
                    m_unk3D = 4;
                } else {
                    hkQuaternion rotation(hkVector4(0.0f, 1.0f, 0.0f), angle);
                    hkRotation matrix;
                    matrix.set(rotation);
                    hkTransform transform;
                    transform.m_rotation = matrix;
                    transform.m_translation = position;
                    m_rigidBody->setTransform(transform);
                    hkVector4 direction;
                    hkVector4 linearVelocity = m_rigidBody->getMotion()->m_linearVelocity;
                    hkVector4 angularVelocity = m_rigidBody->getMotion()->m_angularVelocity;
                    direction = position;
                    direction.y = 0.0f;
                    float lengthSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
                    float inverseLength;
                    // MATCH-ONLY: the comma operator keeps the order of the operands.
                    if (lengthSquared != (0, 0.0f)) {
                        inverseLength = hkVector4_sqrtInverse(lengthSquared);
                    } else {
                        inverseLength = 0.0f;
                    }
                    direction.mul4(inverseLength);
                    direction.w = 1.0f;
                    linearVelocity = m_rigidBody->getMotion()->m_linearVelocity;
                    direction.mul4(linearVelocity.length3());
                    m_rigidBody->setLinearVelocity(direction);
                    m_rigidBody->setAngularVelocity(hkVector4(0.0f, 0.0f, 0.0f, 1.0f));
                }
            }
            break;
        case 4:
        case 6: {
            hkVector4 linearVelocity = m_rigidBody->getMotion()->m_linearVelocity;
            hkVector4 angularVelocity = m_rigidBody->getMotion()->m_angularVelocity;
            hkVector4 rotation = m_rigidBody->getMotion()->m_motionState.m_sweptTransform.m_rotation1.m_vec;
            hkReal lengthSquared = rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w;
            inverse = 0.0f;
            if (lengthSquared != inverse) {
                inverse = hkVector4_sqrtInverse(lengthSquared);
            }
            rotation.mul4(inverse);
            hkVector4 position = m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
            Vec3f effectPos(position.x, position.y, position.z);
            float speed = linearVelocity.length3();
            float spin = angularVelocity.length3();
            if (position.y < -2.0f && m_unk3E == 0) {
                m_unk3E = 1;
                s32 seHandle;
                if (shooter->m_isSoundReady != 0) {
                    seHandle = g_sndSystem->playSE((SndID)0x1ECD, -1, 0, 0, -1);
                } else {
                    seHandle = 0;
                }
            } else if (position.y < -50.0f) {
                {
                    csCoinshooter* game = lbl_20_bss_8;
                    hkVector4 position(0.0f, 4.2f, 100.0f);
                    hkVector4 velocity;
                    m_rigidBody->setPosition(position);
                    m_rigidBody->getMotion()->m_motionState.m_linearDamping = 0.001f;
                    m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setLinearVelocity(velocity);
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setAngularVelocity(velocity);
                    m_rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 1;
                    game->m_groupFilter.disableCollisionsBetween(1, 2);
                    fn_802EFD3C(m_rigidBody->m_world, &game->m_groupFilter, true, 0, 1);
                    m_unk3C = 0;
                    m_unk3E = 0;
                    m_unk3F = 0;
                    m_unk3D = 0;
                }
                break;
            } else if (speed < 4.0f) {
                fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_coin_erase, 0x131, &effectPos, &effectRot, &effectScale);
                {
                    csCoinshooter* game = lbl_20_bss_8;
                    hkVector4 position(0.0f, 4.2f, 100.0f);
                    hkVector4 velocity;
                    m_rigidBody->setPosition(position);
                    m_rigidBody->getMotion()->m_motionState.m_linearDamping = 0.001f;
                    m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setLinearVelocity(velocity);
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setAngularVelocity(velocity);
                    m_rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 1;
                    game->m_groupFilter.disableCollisionsBetween(1, 2);
                    fn_802EFD3C(m_rigidBody->m_world, &game->m_groupFilter, true, 0, 1);
                    m_unk3C = 0;
                    m_unk3E = 0;
                    m_unk3F = 0;
                    m_unk3D = 0;
                }
                break;
            } else if ((float)__fabs(rotation.x) >= 0.62831855f) {
                // MATCH-ONLY: here and below the comma operator loads the body before the constant.
                (0, m_rigidBody)->m_material.m_friction = 1.8f;
            }
            if ((float)__fabs(rotation.z) >= 0.62831855f) {
                (0, m_rigidBody)->m_material.m_friction = 1.8f;
                hkVector4 torque(rotation.z, 0.0f, 0.0f);
            }
            if (m_unk3F == 0 && (position.x < -96.0f || 96.0f < position.x || position.z < -223.0f || -4.0f < position.z)) {
                m_unk3F = 1;
                s32 seHandle;
                if (shooter->m_isSoundReady != 0) {
                    seHandle = g_sndSystem->playSE((SndID)0x1EBB, -1, 0, 0, -1);
                } else {
                    seHandle = 0;
                }
            } else if (m_unk3F != 0 && position.x > -93.0f && 93.0f > position.x && position.z > -217.0f && -7.0f > position.z) {
                m_unk3F = 0;
            }
            break;
        }
        case 5:
            if (m_unk34 == 0) {
                hkVector4 position = m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
                Vec3f effectPos(position.x, position.y, position.z);
                fn_8005F7FC(g_ecMgr, ef_ptc_coinshoote_coin_hit, 0x131, &effectPos, &effectRot, &effectScale);
            }
            if (++m_unk34 >= 5) {
                hkVector4 position = m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
                Vec3f effectPos(position.x, position.y, position.z);
                fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_coin_erase, 0x131, &effectPos, &effectRot, &effectScale);
                {
                    csCoinshooter* game = lbl_20_bss_8;
                    hkVector4 position(0.0f, 4.2f, 100.0f);
                    hkVector4 velocity;
                    m_rigidBody->setPosition(position);
                    m_rigidBody->getMotion()->m_motionState.m_linearDamping = 0.001f;
                    m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setLinearVelocity(velocity);
                    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
                    m_rigidBody->setAngularVelocity(velocity);
                    m_rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 1;
                    game->m_groupFilter.disableCollisionsBetween(1, 2);
                    fn_802EFD3C(m_rigidBody->m_world, &game->m_groupFilter, true, 0, 1);
                    m_unk3C = 0;
                    m_unk3E = 0;
                    m_unk3F = 0;
                    m_unk3D = 0;
                }
            }
            break;
    }
    hkVector4 translation = m_rigidBody->getMotion()->m_motionState.m_transform.m_translation;
    hkQuaternion rotation = m_rigidBody->getMotion()->m_motionState.m_sweptTransform.m_rotation1;
    Matrix nodeMtx(true);
    hkTransform transform;
    transform.m_translation = translation;
    transform.m_rotation.set(rotation);
    hkMatrix4 matrix;
    matrix.set(transform);
    Matrix mtx(true);
    phToMtx34(&mtx, matrix);
    mtx.copy(&nodeMtx);
    ScnMdl_SetNodeMtx(m_scnMdl, 0, &nodeMtx);
    lbl_20_bss_8->m_module->m_world->m_hkWorld->unlock();
}

void csCoin::afterOperation() {
    lbl_20_bss_8->m_module->m_world->m_hkWorld->lock();
    lbl_20_bss_8->m_module->m_world->m_hkWorld->unlock();
}

inline void csCoin::addListeners(hkRigidBody* rigidBody) {
    rigidBody->addCollisionListener(static_cast<hkCollisionListener*>(&static_cast<phCollisionEvent&>(*this)));
    phCollisionEvent* event = &static_cast<phCollisionEvent&>(*this);
    rigidBody->addEntityListener(event);
}

// Makes the model and a copy of the first coin's body, and puts the coin above the field.
void csCoin::makeNewCoin() {
    hkArray<csCoin*> coins;
    csCoinshooter* shooter = lbl_20_bss_8;
    coins = shooter->m_coins;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    u32 size;
    m_scnMdl = nw4r::g3d::ScnMdl::Construct(allocator, &size, shooter->m_coinResMdl, 0, 1, fn_801B0A28);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, m_scnMdl);
    m_rigidBody = coins[0]->m_rigidBody->clone();
    coins[0]->m_rigidBody->m_world->addEntity(m_rigidBody, 1);
    addListeners(m_rigidBody);
    csCoinshooter* game = lbl_20_bss_8;
    hkVector4 velocity;
    hkSimdReal x = 0.0f; // MATCH-ONLY: an aligned local keeps the copy of the array above from being unrolled another way
    hkVector4 position(x, 4.2f, 100.0f);
    m_rigidBody->setPosition(position);
    m_rigidBody->getMotion()->m_motionState.m_linearDamping = 0.001f;
    m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    m_rigidBody->setLinearVelocity(velocity);
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    m_rigidBody->setAngularVelocity(velocity);
    m_rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 1;
    game->m_groupFilter.disableCollisionsBetween(1, 2);
    fn_802EFD3C(m_rigidBody->m_world, &game->m_groupFilter, true, 0, 1);
    m_unk3C = 0;
    m_unk3E = 0;
    m_unk3F = 0;
    m_unk3D = 0;
}

void csCoin::applyDestroy() {
    m_scnMdl->Destroy();
}

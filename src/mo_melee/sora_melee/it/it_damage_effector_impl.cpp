// BYTES: soNullable derives from soNullableInterface here; the static constructor of the instance then allocates its
// registers as the original does (as in yk_damage_effector_impl.cpp).
#define SO_NULLABLE_INTERFACE_BASE
#include <wn/wn_damage_effector_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <it/item.h>
#include <so/so_module_hyp.h>
#include <types.h>

// HYPOTHESIS: map name soDamageEffectorImpl::reqCommonEffectParam (static); it stays unnamed in sora_melee.
extern "C" void fn_27_60CDC(float power, float reaction, float lr, float param0, float param1, float param2, float param3, float param4,
                            soModuleAccesser* moduleAccesser, soCollisionAttackData* attackData, soCollisionLog* collisionLog);

// The damage effector shared by the items (declared here: include/wn/wn_damage_effector_impl.h has the base class).
class itDamageEffectorImpl : public soDamageEffectorImpl {
public:
    virtual ~itDamageEffectorImpl();
    virtual void reqShake(soModuleAccesser* moduleAccesser, int situation, Vec2f* normal, soCollisionAttackData* attackData, int hitStopFrame);
    virtual void reqCommonEffect(float power, float reaction, float lr, soModuleAccesser* moduleAccesser, soCollisionAttackData* attackData, soCollisionLog* collisionLog);
    virtual void reqUniqEffect(soModuleAccesser* moduleAccesser, int level, soCollisionAttackData* attackData);
    // HYPOTHESIS: the module map names this slot reqEffectScreen.
    virtual void reqDamageEffectParam(float damageAdd, float reaction, soModuleAccesser* moduleAccesser, soCollisionAttackData* attackData);
    virtual void reqQuake(float frameReaction, soModuleAccesser* moduleAccesser, int level);
    virtual void reqStop();
};

static inline BaseItem& getItem(soModuleAccesser* moduleAccesser) {
    return dynamic_cast<BaseItem&>(moduleAccesser->getStageObject());
}

// HYPOTHESIS: only the item kinds 0x31 and 0x4F (read at +0x8C0 of the item) show the common damage effect, with unit
// parameters.
void itDamageEffectorImpl::reqCommonEffect(float power, float reaction, float lr, soModuleAccesser* moduleAccesser, soCollisionAttackData* attackData, soCollisionLog* collisionLog) {
    int kind = getItem(moduleAccesser).m_kind;
    if (kind == 0x31 || kind == 0x4F) {
        fn_27_60CDC(power, reaction, lr, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, moduleAccesser, attackData, collisionLog);
    }
}

// The same two items also restart animation command group 4 with a damage effect script: burning and electric (or
// paralyzing) hits have their own scripts per level.
void itDamageEffectorImpl::reqUniqEffect(soModuleAccesser* moduleAccesser, int level, soCollisionAttackData* attackData) {
    int kind = getItem(moduleAccesser).m_kind;
    if (kind == 0x31 || kind == 0x4F) {
        switch (attackData->m_attribute) {
            case soCollisionAttackData::Attribute_Fire:
                moduleAccesser->getAnimCmdModule().resetInterpreter2(1.0f, 4, moduleAccesser, level + 8);
                break;
            case soCollisionAttackData::Attribute_Electric:
            case soCollisionAttackData::Attribute_Paralyze:
                moduleAccesser->getAnimCmdModule().resetInterpreter2(1.0f, 4, moduleAccesser, level + 12);
                break;
            default:
                moduleAccesser->getAnimCmdModule().resetInterpreter2(1.0f, 4, moduleAccesser, 7);
                break;
        }
    }
}

// A strong hit in the air (level 3) shakes the camera by the reaction.
void itDamageEffectorImpl::reqQuake(float frameReaction, soModuleAccesser* moduleAccesser, int level) {
    if (level == 3 && moduleAccesser->getSituationModule().getKind() == 2) {
        soCameraModule::QuakeKind kind;
        if (frameReaction >= soValueAccesser::getConstantFloat(moduleAccesser, 0x7F4, 0)) {
            kind = soCameraModule::Quake_XL;
        } else {
            kind = (soCameraModule::QuakeKind)(frameReaction >= soValueAccesser::getConstantFloat(moduleAccesser, 0x7F3, 0));
        }
        moduleAccesser->getCameraModule().reqQuake(kind, moduleAccesser);
    }
}

void itDamageEffectorImpl::reqShake(soModuleAccesser* moduleAccesser, int situation, Vec2f* normal, soCollisionAttackData* attackData, int hitStopFrame) {
    // HYPOTHESIS: items that use shake shake on the ground, with a fixed frame count unless the attack is a paralyze one.
    if (dynamic_cast<BaseItem&>(moduleAccesser->getStageObject()).isUseShake()) {
        int kind = situation == 0;
        if (kind != -1) {
            int frame;
            if (attackData->m_attribute == soCollisionAttackData::Attribute_Paralyze) {
                frame = hitStopFrame;
            } else {
                frame = soValueAccesser::getConstantFloat(moduleAccesser, 0x7E6, 0) + hitStopFrame * soValueAccesser::getConstantFloat(moduleAccesser, 0x7E5, 0);
            }
            getShakeModule(moduleAccesser).req(kind, frame, situation == 0, normal);
        }
    }
}

void itDamageEffectorImpl::reqStop() { }

void itDamageEffectorImpl::reqDamageEffectParam(float damageAdd, float reaction, soModuleAccesser* moduleAccesser, soCollisionAttackData* attackData) { }

itDamageEffectorImpl::~itDamageEffectorImpl() { }

// HYPOTHESIS: the effector every item shares (getInstance returns it); unnamed in symbols.txt.
itDamageEffectorImpl g_itDamageEffectorImpl;

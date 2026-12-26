#pragma once

// soDamageEffectorNull: the damage effector of stage objects that show no damage reaction (weapons). Every request is
// ignored; the virtuals are inline (weak copies where the vtable is needed).

#include <so/damage/so_damage_effector_impl.h>

class soDamageEffectorNull : public soDamageEffector {
public:
// SO_DAMAGE_EFFECTOR_NULL_IMPLICIT_DTOR (opt-in): no destructor of its own; the implicit one is emitted after
// soDamageEffector's, the native order of the weak copies in the article units that own them.
#ifndef SO_DAMAGE_EFFECTOR_NULL_IMPLICIT_DTOR
    virtual ~soDamageEffectorNull() { }
#endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqShake(soModuleAccesser*, int, Vec2f*, soCollisionAttackData*, int);
    #else
    virtual void reqShake(soModuleAccesser*, int, Vec2f*, soCollisionAttackData*, int) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqCommonEffect(float, float, float, soModuleAccesser*, soCollisionAttackData*, soCollisionLog*);
    #else
    virtual void reqCommonEffect(float, float, float, soModuleAccesser*, soCollisionAttackData*, soCollisionLog*) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqUniqEffect(soModuleAccesser*, int, soCollisionAttackData*);
    #else
    virtual void reqUniqEffect(soModuleAccesser*, int, soCollisionAttackData*) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqInvincibleEffect(soModuleAccesser*, const soCollisionLog*);
    #else
    virtual void reqInvincibleEffect(soModuleAccesser*, const soCollisionLog*) { }
    #endif
    // HYPOTHESIS: the module maps name this slot reqEffectScreen (all implementations).
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqDamageEffectParam(float, float, soModuleAccesser*, soCollisionAttackData*);
    #else
    virtual void reqDamageEffectParam(float, float, soModuleAccesser*, soCollisionAttackData*) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqDamageGroundBeatDownEffect(soModuleAccesser*, Vec2f*);
    #else
    virtual void reqDamageGroundBeatDownEffect(soModuleAccesser*, Vec2f*) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqQuake(float, soModuleAccesser*, int);
    #else
    virtual void reqQuake(float, soModuleAccesser*, int) { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqStop();
    #else
    virtual void reqStop() { }
    #endif
    #ifdef WN_NULL_DAMAGE_OUT_OF_LINE
    virtual void reqTipEffect(soModuleAccesser*, const soCollisionLog*);
    #else
    virtual void reqTipEffect(soModuleAccesser*, const soCollisionLog*) { }
    #endif
};

// Opt-in (WN_DAMAGE_EFFECTOR_NULL_EXTERN): the shared instance (a sora_melee object) that some article
// builders pass to their damage module. Other units instantiate the generic holder and emit their own copy.
#ifdef WN_DAMAGE_EFFECTOR_NULL_EXTERN
class wnDamageEffectorImpl;
extern wnDamageEffectorImpl g_wnDamageEffectorImpl; // the weapon effector (wn/wn_damage_effector_impl.h), not a null one
template <typename T> class soSingletonHolder;
template <> class soSingletonHolder<soDamageEffectorNull> {
public:
    static soDamageEffectorNull* getInstance() { return reinterpret_cast<soDamageEffectorNull*>(&g_wnDamageEffectorImpl); }
};
#endif

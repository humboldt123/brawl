#pragma once

// Classes that only exist in sora_melee as far as the fighter RELs are concerned.
// The REL code only needs their size, a constructor call and (for members) the destructor
// call, so these are "opaque": the real layout is unknown/irrelevant. Names come from the
// RTTI / vtables found in sora_melee. Replace an opaque class by a real one in the
// BrawlHeaders-style headers once it is understood (keep size and ctor/dtor signatures).

#include <types.h>

struct clTarget;
class soKineticModuleGenericImpl;
class soModuleAccesser;
class soEventObserverRegistrationDesc;

// ---- opaque array elements -------------------------------------------------
#define FT_OPAQUE_STRUCT(Name, Size)                                                           \
    struct Name {                                                                              \
        u8 m_opaque[Size];                                                                     \
    }

FT_OPAQUE_STRUCT(soPartialAnim, 0x48);
#ifdef SO_OTHER_ANIM_CTOR
class soOtherAnim {
    u8 m_opaque[0x28];
public:
    soOtherAnim();
    virtual ~soOtherAnim();
};
static_assert(sizeof(soOtherAnim) == 0x2C, "soOtherAnim");
#else
FT_OPAQUE_STRUCT(soOtherAnim, 0x2C);
#endif
#ifdef FT_POKETRAINER_MOTION
// The trainer's motion builder constructs and destroys the element.
struct soTransitionTermPack {
    u32 m_opaque[5];
    soTransitionTermPack();
    ~soTransitionTermPack();
};
#else
FT_OPAQUE_STRUCT(soTransitionTermPack, 0x14);
#endif
FT_OPAQUE_STRUCT(soMotionAnimObjCacheUnitChrRes, 0x8);


#ifdef SO_SHAKE_TERM_CTOR
class soShakeTerm {
    u8 m_opaque[0x18];
public:
    soShakeTerm();
    virtual ~soShakeTerm();
};
static_assert(sizeof(soShakeTerm) == 0x1C, "soShakeTerm");
#else
FT_OPAQUE_STRUCT(soShakeTerm, 0x1C);
#endif
#ifndef SO_CONTROLLER_CLATTER_DEFINED
#define SO_CONTROLLER_CLATTER_DEFINED
FT_OPAQUE_STRUCT(soControllerClatter, 0x14);
#endif
#ifdef SO_EFFECT_CONTINUAL_CTOR
class soEffectContinual {
    u8 m_opaque[0x28];
public:
    soEffectContinual();
    virtual ~soEffectContinual();
};
static_assert(sizeof(soEffectContinual) == 0x2C, "soEffectContinual");
#elif defined(WN_MARIO_FIREBALL_UNIT)
struct soEffectContinual {
    u32 m_opaque[0x2C / 4];
    soEffectContinual();
    ~soEffectContinual();
};
#else
FT_OPAQUE_STRUCT(soEffectContinual, 0x2C);
#endif
// BYTES: the simple effect builder needs aligned, nontrivial timed-effect array elements.
#ifdef SO_EFFECT_TIME_CTOR
class soEffectTime {
    u32 m_opaque[3];
public:
    soEffectTime();
    ~soEffectTime();
};
static_assert(sizeof(soEffectTime) == 0xC, "Class is wrong size!");
#else
FT_OPAQUE_STRUCT(soEffectTime, 0xC);
#endif
FT_OPAQUE_STRUCT(soPhysicsIKHandle, 0x38);

// ---- opaque element / helper classes with constructors in sora_melee -------
#include <so/collision/so_collision.h>

class soCollisionShieldPart {
    u8 m_opaque[0x60];
public:
    soCollisionShieldPart(soCollision::Category category, int kind);
    ~soCollisionShieldPart();
};

class soCollisionSearchPart {
    u32 m_opaque[0x60 / 4]; // word-aligned (the part arrays start on a word boundary)
public:
    soCollisionSearchPart();
    soCollisionSearchPart(soCollision::Category category);
    ~soCollisionSearchPart();
};

class soCollisionCatchPart {
    u8 m_opaque[0x5C];
public:
    soCollisionCatchPart(soCollision::Category category);
    ~soCollisionCatchPart();
};

// ---- opaque polymorphic modules (class lives in sora_melee) -------------------
#define FT_DOL_POLY_BEGIN(Name, Size) \
    class Name {                      \
        u8 m_opaque[(Size) - 4];      \
    public:                           \
        virtual ~Name()
#define FT_DOL_POLY_END }

template <typename T>
struct soMotionAnimObjCacheUnit {
    T* m_animObj;
    s32 m_kind : 16;
    s32 m_size : 16;
#ifdef FT_POKETRAINER_MOTION
    soMotionAnimObjCacheUnit() : m_animObj(0) {
        m_kind = -1;
        m_size = -1;
    }
#endif
};
static_assert(sizeof(soMotionAnimObjCacheUnit<void*>) == 8, "Class is wrong size!");

class soModuleAccesser;
class soEventObserverRegistrationDesc;
#include <so/so_array.h>
#include <so/damage/so_damage.h>
#include <so/controller/so_controller_impl.h>
#include <ef/ef_screen_handle.h>
#include <so/link/so_link_connection_server.h>

FT_DOL_POLY_BEGIN(soCatchModuleImpl, 0x64);
    soCatchModuleImpl(soModuleAccesser* acc, int n);
FT_DOL_POLY_END;

FT_DOL_POLY_BEGIN(soCaptureModuleImpl, 0x34);
    soCaptureModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;

FT_DOL_POLY_BEGIN(ftStopModuleImpl, 0x24);
    ftStopModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;

// so/turn/so_turn_module_impl.h has the full class (the enemy turn unit includes it first).
#ifndef SO_TURN_MODULE_IMPL_DEFINED
FT_DOL_POLY_BEGIN(soTurnModuleImpl, 0x38);
    soTurnModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;
#endif

FT_DOL_POLY_BEGIN(soShakeModuleImpl, 0x1C);
    soShakeModuleImpl(soModuleAccesser* acc, soArray<soShakeTerm>* terms, void* shakeData);
FT_DOL_POLY_END;

#ifndef IT_ITEM_OBSERVER_CTORS // it_item.cpp uses the full class: so/damage/so_damage_module_actor.h
FT_DOL_POLY_BEGIN(soDamageModuleActor, 0x104);
    soDamageModuleActor(soModuleAccesser* acc, soArray<soDamage>* damages, void* null1, void* null2, soEventObserverRegistrationDesc* regDesc);
FT_DOL_POLY_END;
#endif

#ifdef IT_ITEM_OBSERVER_CTORS // with the slots up to clearAll, as in so_collision_catch_module_impl.h
class soCollisionCatchModuleImpl {
public:
    soCollisionCatchModuleImpl(soModuleAccesser* acc, int taskId, u8 category, soArray<soCollisionCatchPart>* parts, soEventObserverRegistrationDesc* regDesc, bool n1, bool n2);
    virtual ~soCollisionCatchModuleImpl();
    virtual void activate(float posX, float scale, float lr, int taskId, bool isCheck);
    virtual void deactivate();
    virtual void begin();
    virtual void clearAll();

private:
    u8 m_opaque[0xE0];
};
#else
FT_DOL_POLY_BEGIN(soCollisionCatchModuleImpl, 0xE4);
    soCollisionCatchModuleImpl(soModuleAccesser* acc, int taskId, u8 category, soArray<soCollisionCatchPart>* parts, soEventObserverRegistrationDesc* regDesc, bool n1, bool n2);
FT_DOL_POLY_END;
#endif

FT_DOL_POLY_BEGIN(ftControllerModuleImpl, 0x16C);
    ftControllerModuleImpl(soModuleAccesser* acc, s16 unitId, soArray<soControllerImpl>* controllers, soArray<soControllerClatter>* clatters);
FT_DOL_POLY_END;

#ifndef SO_PHYSICS_MODULE_IMPL_DEFINED
FT_DOL_POLY_BEGIN(soPhysicsModuleImpl, 0x48);
    soPhysicsModuleImpl(soModuleAccesser* acc, void* ikData, soArray<soPhysicsIKHandle>* handles, int n);
FT_DOL_POLY_END;
#endif

FT_DOL_POLY_BEGIN(soCollisionShieldEventPresenterShield, 0x10);
    soCollisionShieldEventPresenterShield(soModuleAccesser* acc);
FT_DOL_POLY_END;

FT_DOL_POLY_BEGIN(soCollisionShieldEventPresenterReflector, 0x10);
    soCollisionShieldEventPresenterReflector(soModuleAccesser* acc);
FT_DOL_POLY_END;

FT_DOL_POLY_BEGIN(soCollisionShieldEventPresenterAbsorber, 0x10);
    soCollisionShieldEventPresenterAbsorber(soModuleAccesser* acc);
FT_DOL_POLY_END;

// ---- modules of the misc builders (ft_builder_misc.h) ------------------------------------------
FT_DOL_POLY_BEGIN(ftComboModuleImpl, 0x30);
    ftComboModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;

// The verified jostle interface is shared with kinetic energy.
#include <so/jostle/so_jostle_module.h>
class soJostleModuleImpl : public soJostleModule {
    u8 m_opaque[0x4C - sizeof(soJostleModule)];
public:
    soJostleModuleImpl(soModuleAccesser* acc, int a, int b, void* jostleData);
    virtual ~soJostleModuleImpl();
};
static_assert(sizeof(soJostleModuleImpl) == 0x4C, "Class is wrong size!");

#ifndef FT_ABNORMAL_MODULE_IMPL_FULL // the full class: ft/ft_abnormal_module_impl.h
FT_DOL_POLY_BEGIN(ftAbnormalModuleImpl, 0x68);
    ftAbnormalModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;
#endif

FT_DOL_POLY_BEGIN(ftGlowModuleImpl, 0x180);
    ftGlowModuleImpl(soModuleAccesser* acc);
FT_DOL_POLY_END;

// ---- team / area modules ----------------------------------------------------------------------------------
#include <ft/ft_team.h>

// Derives from the real interface so the module accessers can take it as a soTeamModule* (the layout stays opaque).
#include <so/team/so_team_module.h>
class soTeamModuleImpl : public soTeamModule {
    u8 m_opaque[0x44 - sizeof(soTeamModule)];
public:
    soTeamModuleImpl(soTeam* a, soTeam* b, soTeam* c, soModuleAccesser* acc, void* nullTeam);
    virtual ~soTeamModuleImpl();
    virtual soTeam* getTeam();
    virtual void setTeam(s32 team, bool notify);
    virtual soTeam* getHitTeam();
    virtual soTeam* getIndirectTeam();
    virtual void setHitTeam(s32 team);
    virtual void setTeamOwnerId(s32 taskId);
    virtual s32 getTeamOwnerId();
    virtual void set2nd(s32);
    virtual void setHit2nd(s32);
    virtual void activate();
    virtual void deactivate();
    virtual void reset();
    virtual void setEnableOwnerEvent(bool);
};

#include <ft/ft_area_module_impl.h>

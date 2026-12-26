#pragma once

// A stage gimmick's hit object with both a hit module and a damage module (the "Normal" Yakumono): fighters hit it and
// it reports the damage to the gimmick (grYakumono::onDamage). Its attack module is the shared null module.

#include <ip/input.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <yk/yk_no_hit_normal.h>
#include <yk/yakumono.h>

// sora_melee's null module singletons (names unknown).
extern u8 g_soCollisionAttackModuleNull[];
extern u8 g_ykDamageEffectorImpl[];

// The null damage transactor (so/damage/so_damage_transactor_null.h) answers "no reaction".

// sora_melee's damage module of the gimmicks (HYPOTHESIS: layout and parameters; the constructor and the destructor are
// sora_melee's own functions).
class ykDamageModuleImpl {
    char _4[0xA8];

public:
    ykDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damages, void* unk, soDamageTransactor* transactor,
                       soEventObserverRegistrationDesc* registrationDesc);
    virtual ~ykDamageModuleImpl();
};
static_assert(sizeof(ykDamageModuleImpl) == 0xAC, "Class is wrong size!");

// The attack part of the build config is the null one: the Yakumono gets the shared null attack module.
struct soCollisionAttackModuleBuildConfigNull {
    int m_unused;
};

template <class TAttackConfig, class THitConfig>
class ykNormal;

// The damage half of the gimmick: one damage record per hit part and the damage module that uses them.
#ifdef YK_DAMAGE_ARRAY_TOP_LEVEL
// BYTES: the damage array as a template of its own (opt-in). A unit that forward-declares it before its first include
// puts it last in MWCC's pending-template sweep, so its constructor (and the damage records' constructor and destructor)
// come out after the other array instances' members, as in the stage RELs.
template <u32 N>
struct ykDamageArray {
    soArrayVector<soDamage, N> m_vector;
    ykDamageArray(s32 a, s32 b);
};
template <u32 N>
ykDamageArray<N>::ykDamageArray(s32 a, s32 b) : m_vector(a, b) { }
#endif

template <u32 N>
class ykDamageModuleBuilder {
#ifdef YK_DAMAGE_ARRAY_TOP_LEVEL
    typedef ykDamageArray<N> DamageArray;
#else
    // MATCH-ONLY: the extra level makes the inlined destructor test the array's address once more, as the original does
    struct DamageArray {
        soArrayVector<soDamage, N> m_vector;
#ifdef YK_DAMAGE_ARRAY_CTOR_OUT_OF_CLASS
        // BYTES: defined below the class (opt-in): the damage array is constructed with the pending template functions.
        DamageArray(s32 a, s32 b);
#else
        DamageArray(s32 a, s32 b) : m_vector(a, b) { }
#endif
    };
#endif
    DamageArray m_damageArray;
    ykDamageModuleImpl m_damageModule;

public:
    ykDamageModuleBuilder(soModuleAccesser* moduleAccesser, void* unk, soEventObserverRegistrationDesc* registrationDesc)
        : m_damageArray(N, 0),
#ifdef YK_DAMAGE_NULL_TRANSACTOR_SHARED
          // BYTES: the original REL has one null transactor for every array size (opt-in, for units with more than one damage slot).
          m_damageModule(moduleAccesser, &m_damageArray.m_vector, unk, ykDamageModuleBuilder<1>::getNullTransactor(), registrationDesc) { }
#else
          m_damageModule(moduleAccesser, &m_damageArray.m_vector, unk, getNullTransactor(), registrationDesc) { }
#endif
    ykDamageModuleImpl* getModule() { return &m_damageModule; }

#ifndef YK_DAMAGE_NULL_TRANSACTOR_SHARED
private:
#endif
    static soDamageTransactor* getNullTransactor() {
        static soDamageTransactorNull sNull;
        return &sNull;
    }
};

#ifdef YK_DAMAGE_ARRAY_CTOR_OUT_OF_CLASS
template <u32 N>
ykDamageModuleBuilder<N>::DamageArray::DamageArray(s32 a, s32 b) : m_vector(a, b) { }
#endif

template <soCollision::Category Cat, u32 P, u32 G, class M, u32 Mask, bool b1>
class ykNormal<soCollisionAttackModuleBuildConfigNull, soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> > : public Yakumono {
    typedef soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> HitConfig;

    soCollisionAttackModuleBuildConfigNull m_attackConfig;
    HitConfig m_hitConfig; // the part arrays followed by the hit module (the module is a private member of the config)
    ykDamageModuleBuilder<G> m_damageBuilder;

    // MATCH-ONLY: the hit module sits after the three arrays of the build config
    M* hitModule() {
        return reinterpret_cast<M*>(reinterpret_cast<u8*>(&m_hitConfig) + sizeof(soArrayVector<soCollisionHitPart, P>) +
                                    sizeof(soArrayVector<soCollisionGroup, G>) + sizeof(soArrayVector<soCollisionHitGroup, G>));
    }

public:
#ifdef YK_NORMAL_CTOR_OUT_OF_CLASS
    // BYTES: defined below the class (opt-in): the constructor is generated with the pending template functions,
    // so its callees are emitted after the unit's own functions, as in the REL that first owns them.
    ykNormal(ykInitInfo* info);
#else
    ykNormal(ykInitInfo* info)
        : Yakumono(info, "ykNormal", (soCollisionAttackModule*)g_soCollisionAttackModuleNull, hitModule(), m_damageBuilder.getModule(),
                   g_soAreaModuleNull, g_soSoundModuleNull),
          m_hitConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                      ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }
#endif
    virtual ~ykNormal() { }
};

#ifdef YK_NORMAL_CTOR_OUT_OF_CLASS
template <soCollision::Category Cat, u32 P, u32 G, class M, u32 Mask, bool b1>
ykNormal<soCollisionAttackModuleBuildConfigNull, soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> >::ykNormal(
    ykInitInfo* info)
    : Yakumono(info, "ykNormal", (soCollisionAttackModule*)g_soCollisionAttackModuleNull, hitModule(), m_damageBuilder.getModule(),
               g_soAreaModuleNull, g_soSoundModuleNull),
      m_hitConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                  ykGetObserverRegistrationDesc()),
      m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()) {
    postInitialize();
    activate(info->m_pos, -1.0f, 0.0f);
}
#endif

// The same with an attack module of its own (the Yakumono both hits and is hit).
template <class TAttackConfig, soCollision::Category Cat, u32 P, u32 G, class M, u32 Mask, bool b1>
class ykNormal<TAttackConfig, soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> > : public Yakumono {
    typedef soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> HitConfig;

    TAttackConfig m_attackConfig;
    HitConfig m_hitConfig;
    ykDamageModuleBuilder<G> m_damageBuilder;

    // MATCH-ONLY: the hit module sits after the three arrays of the build config
    M* hitModule() {
        return reinterpret_cast<M*>(reinterpret_cast<u8*>(&m_hitConfig) + sizeof(soArrayVector<soCollisionHitPart, P>) +
                                    sizeof(soArrayVector<soCollisionGroup, G>) + sizeof(soArrayVector<soCollisionHitGroup, G>));
    }

public:
    ykNormal(ykInitInfo* info)
        : Yakumono(info, "ykNormal", &m_attackConfig.m_attackModule, hitModule(), m_damageBuilder.getModule(),
                   g_soAreaModuleNull, g_soSoundModuleNull),
          m_attackConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                      ykGetObserverRegistrationDesc()),
          m_hitConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                      ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }
    virtual ~ykNormal() { }
};

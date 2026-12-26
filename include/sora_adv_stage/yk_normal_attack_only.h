#pragma once

#include <yk/yk_normal.h>

// HYPOTHESIS: the hit object of the attacking grounds has an attack module and a damage module but no hit module; the
// original names it ykNormal (RSBE01.lst: ykNormal<soCollisionAttackModuleBuildConfig<...>, soCollisionHitModuleBuildConfigNull>).
// Same definition as the one gr_adventure_move_attack_ground.cpp keeps locally.
struct soCollisionHitModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.

#ifdef YK_DAMAGE_NULL_TRANSACTOR_SHARED
// BYTES: HYPOTHESIS name; the original REL has one null transactor, shared with the damage builders of the other hit objects.
// Its getter is reached from ordinary code before the null damage array's: the destructor nodes of the two statics are in that order.
inline soDamageTransactor* ykGetNullTransactor() { return ykDamageModuleBuilder<1>::getNullTransactor(); }
#endif

template <class TAttackConfig>
class ykNormal<TAttackConfig, soCollisionHitModuleBuildConfigNull> : public Yakumono {
    struct DamageBuilder {
        u32 unk0; // HYPOTHESIS: unused word before the damage module
        ykDamageModuleImpl m_damageModule;

        DamageBuilder(soModuleAccesser* moduleAccesser, void* unk, soEventObserverRegistrationDesc* registrationDesc)
#ifdef YK_DAMAGE_NULL_TRANSACTOR_SHARED
            : m_damageModule(moduleAccesser, getNullDamages(), unk, ykGetNullTransactor(), registrationDesc) { }
#else
            : m_damageModule(moduleAccesser, getNullDamages(), unk, getNullTransactor(), registrationDesc) { }
#endif

        static soArrayNull<soDamage>* getNullDamages() {
            static soArrayNull<soDamage> sNull;
            return &sNull;
        }
#ifndef YK_DAMAGE_NULL_TRANSACTOR_SHARED
        static soDamageTransactor* getNullTransactor() {
            static soDamageTransactorNull sNull;
            return &sNull;
        }
#endif
    };

    TAttackConfig m_attackConfig;
    u32 unk51C; // HYPOTHESIS: unused word before the damage builder
    DamageBuilder m_damageBuilder;

public:
    ykNormal(ykInitInfo* info)
        : Yakumono(info, "ykNormal", &m_attackConfig.m_attackModule, g_soCollisionHitModuleNull, &m_damageBuilder.m_damageModule,
                   g_soAreaModuleNull, g_soSoundModuleNull),
          m_attackConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                         ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }
    virtual ~ykNormal() { }
};

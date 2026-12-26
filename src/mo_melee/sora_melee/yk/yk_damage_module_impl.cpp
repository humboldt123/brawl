#define SO_DAMAGE_MODULE_PRIVATE_NULL_BASE
#include <so/damage/so_damage_module_impl.h>
#include <so/so_module_accesser.h>
#include <types.h>
#include <yk/yakumono.h>

// HYPOTHESIS: the gimmick's damage module is the shared one with the effector slot passed in as an untyped pointer; this unit
// declares its own view of the class (yk/yk_normal.h keeps it opaque for the gimmicks that embed it).
class ykDamageModuleImpl : public soDamageModuleImpl {
public:
    ykDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damages, void* unk, soDamageTransactor* transactor,
                       soEventObserverRegistrationDesc* registrationDesc);
    virtual ~ykDamageModuleImpl();
    virtual bool onDamage(u32 damageIndex);
};

ykDamageModuleImpl::ykDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damages, void* unk,
                                       soDamageTransactor* transactor, soEventObserverRegistrationDesc* registrationDesc)
    : soDamageModuleImpl(moduleAccesser, damages, static_cast<soDamageEffector*>(unk), transactor, registrationDesc) { }

ykDamageModuleImpl::~ykDamageModuleImpl() { }

// Hands a hit that carries damage or knockback on to the gimmick itself.
bool ykDamageModuleImpl::onDamage(u32 damageIndex) {
    soDamage& total = m_damageArray->at(damageIndex);
    if (total.m_reaction > 0.0f || total.m_powerMax > 0.0f) {
        Yakumono& yakumono = dynamic_cast<Yakumono&>(m_moduleAccesser->getStageObject());
        yakumono.onDamage(damageIndex, &m_damageArray->at(damageIndex), &m_attackerInfo);
        return true;
    }
    return false;
}

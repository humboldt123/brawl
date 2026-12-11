#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_WEAPON_BUILDER
#define WN_DAMAGE_EFFECTOR_NULL_EXTERN
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_UPDATE_HELPER // the mediator updates its energies through soKineticUpdateEnergyHelper
#include <wn/wn_module_accesser_builder.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <mt/mt_prng.h>
#include <so/damage/so_damage_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>
#include <wn/dedede/wn_dedede_follower.h>
#include <wn/dedede/wn_dedede_follower_damage_transactor.h>
#include <wn/dedede/wn_dedede_follower_kinetic_transactor.h>
#include <wn/dedede/wn_dedede_follower_status_uniq_process.h>
#include <so/so_slow.h>
#include <wn/wn_activate_desc.h>

// The energies of the follower's kinetic mediator (the list of the Diddy Kong barrel).
typedef soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> > wnDededeFollowerEnergy0Info;
typedef soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<1, 1> > wnDededeFollowerEnergy1Info;
typedef soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<2, 2> > wnDededeFollowerEnergy2Info;
typedef soInstancePoolInfo<soKineticEnergyGroundMovement, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<3, 8> > wnDededeFollowerEnergy3Info;
typedef soInstancePoolInfo<soKineticEnergyWindNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<4, 4> > wnDededeFollowerEnergy4Info;

typedef soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeList<wnDededeFollowerEnergy3Info, soTypeList<wnDededeFollowerEnergy4Info, soTypeListNullType> > > > > wnDededeFollowerKineticEnergyTypeList;
typedef soKineticTransactorInfo<wnDededeFollowerKineticTransactor, wnKineticTransactor, wnDededeFollowerKineticTransactor, soKineticTransactHelper> wnDededeFollowerKineticTransactorInfo;
// MATCH-ONLY: instantiated ahead of the pool destructors so that the pools' clearSpeed calls stay inline in it.
template void soKineticMediatorImpl<wnDededeFollowerKineticEnergyTypeList, wnDededeFollowerKineticTransactorInfo>::changeKinetic(int, soModuleAccesser*);

// The energy pools, innermost first; their destructors call each other out of line.
#pragma dont_inline on
template class soKineticEnergyHolder<soKineticEnergyNormal, soTypeListNullType, soKineticEnergyInitInfo<0, 1> >;
template class soInstancePoolSub<wnDededeFollowerEnergy0Info, soTypeListNullType>;
template class soInstancePool<wnDededeFollowerEnergy0Info, soInstancePoolRoot, soTypeListNullType, 0>;
template class soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeListNullType>, soInstancePool, soInstancePoolRoot>;
template class soKineticEnergyHolder<wnKineticEnergyGravity, soTypeListNullType, soKineticEnergyInitInfo<1, 1> >;
template class soInstancePoolSub<wnDededeFollowerEnergy1Info, soTypeListNullType>;
template class soInstancePool<wnDededeFollowerEnergy1Info, soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeListNullType>, soInstancePool, soInstancePoolRoot>, soTypeListNullType, 1>;
template class soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeListNullType> >, soInstancePool, soInstancePoolRoot>;
template class soKineticEnergyHolder<soKineticEnergyNormal, soTypeListNullType, soKineticEnergyInitInfo<2, 2> >;
template class soInstancePoolSub<wnDededeFollowerEnergy2Info, soTypeListNullType>;
template class soInstancePool<wnDededeFollowerEnergy2Info, soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeListNullType> >, soInstancePool, soInstancePoolRoot>, soTypeListNullType, 2>;
template class soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeListNullType> > >, soInstancePool, soInstancePoolRoot>;
template class soKineticEnergyHolder<soKineticEnergyGroundMovement, soTypeListNullType, soKineticEnergyInitInfo<3, 8> >;
template class soInstancePoolSub<wnDededeFollowerEnergy3Info, soTypeListNullType>;
template class soInstancePool<wnDededeFollowerEnergy3Info, soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeListNullType> > >, soInstancePool, soInstancePoolRoot>, soTypeListNullType, 3>;
template class soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeList<wnDededeFollowerEnergy3Info, soTypeListNullType> > > >, soInstancePool, soInstancePoolRoot>;
template class soKineticEnergyHolder<soKineticEnergyWindNormal, soTypeListNullType, soKineticEnergyInitInfo<4, 4> >;
template class soInstancePoolSub<wnDededeFollowerEnergy4Info, soTypeListNullType>;
template class soInstancePool<wnDededeFollowerEnergy4Info, soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeList<wnDededeFollowerEnergy3Info, soTypeListNullType> > > >, soInstancePool, soInstancePoolRoot>, soTypeListNullType, 4>;
template class soLineInvertHierarchy<soTypeList<wnDededeFollowerEnergy0Info, soTypeList<wnDededeFollowerEnergy1Info, soTypeList<wnDededeFollowerEnergy2Info, soTypeList<wnDededeFollowerEnergy3Info, soTypeList<wnDededeFollowerEnergy4Info, soTypeListNullType> > > > >, soInstancePool, soInstancePoolRoot>;
#pragma dont_inline off



wnDededeFollowerStatusUniqProcess g_wnDededeFollowerStatusUniqProcess;

wnDededeFollowerStatusUniqProcess* wnDededeFollowerStatusUniqProcess::getInstance() { return &g_wnDededeFollowerStatusUniqProcess; }

void wnDededeFollowerStatusUniqProcess::initStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0: {
        moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
        int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
        setChangeStatusCount(moduleAccesser, count);
        break;
    }
    case 1:
        moduleAccesser->getPostureModule().reverseLr();
        break;
    case 6:
        moduleAccesser->getWorkManageModule().offFlag(0x22000003);
        break;
    case 11:
    case 14:
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000009);
    case 17:
        moduleAccesser->getWorkManageModule().offFlag(0x2200000E);
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFA6, 0), 0x21000009);
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFA7, 0), 0x2100000A);
        break;
    case 7:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
            float add = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
            moduleAccesser->getWorkManageModule().addFloat(add, 0x21000004);
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000004) >= params->getParamFloat(moduleAccesser, 0xFAB, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
        }
        break;
    }
}

void wnDededeFollowerStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return;
    }
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 5: {
        if (moduleAccesser->getWorkManageModule().getInt(0x20000000) >= moduleAccesser->getWorkManageModule().getInt(0x20000001)) {
            changeStatus(moduleAccesser);
        }
        moduleAccesser->getWorkManageModule().addInt(1, 0x20000000);
        break;
    }
    case 17:
        if (moduleAccesser->getWorkManageModule().isFlag(0x2200000E)) {
            if (moduleAccesser->getWorkManageModule().getInt(0x20000009) < params->getParamInt(moduleAccesser, 0x5DC3, 0)) {
                moduleAccesser->getWorkManageModule().subInt(1, 0x2000000A);
                if (moduleAccesser->getWorkManageModule().getInt(0x2000000A) <= 0) {
                    float value = params->getParamFloat(moduleAccesser, 0xFA4, 0) +
                                  params->getParamFloat(moduleAccesser, 0xFA5, 0) * moduleAccesser->getWorkManageModule().getInt(0x20000009);
                    moduleAccesser->getWorkManageModule().setFloat(value, 0x21000008);
                    moduleAccesser->getWorkManageModule().onFlag(0x2200000D);
                    moduleAccesser->getWorkManageModule().addInt(1, 0x20000009);
                    moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DC4, 0), 0x2000000A);
                }
            }
        }
        break;
    case 7:
        if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) > 0.0f) {
            moduleAccesser->getWorkManageModule().subFloat(1.0f, 0x21000001);
        }
        break;
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x10000004) > 0) {
        moduleAccesser->getWorkManageModule().subInt(1, 0x10000004);
        if (moduleAccesser->getWorkManageModule().getInt(0x10000004) == 0) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
    }
}

void wnDededeFollowerStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcess::execFixPos(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 5:
        if (moduleAccesser->getGroundModule().isTouch(grCollStatus::TouchMask(6), 0)) {
            moduleAccesser->getStatusModule().changeStatusRequest(6, moduleAccesser);
            moduleAccesser->getWorkManageModule().addInt(1, 0x20000002);
        }
        break;
    case 7:
        if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) <= 0.0f) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x10, moduleAccesser);
        }
        break;
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcess::exitStatus(soModuleAccesser* moduleAccesser, int) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 6:
            soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
            if (moduleAccesser->getWorkManageModule().getInt(0x20000002) >= params->getParamInt(moduleAccesser, 0x5DCA, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
            break;
        }
    }
}

void wnDededeFollowerStatusUniqProcess::changeStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 0) {
        changeStatusWaddledee(moduleAccesser);
    } else if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 1) {
        changeStatusWaddledoo(moduleAccesser);
    }
}

void wnDededeFollowerStatusUniqProcess::changeStatusWaddledee(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    int rate1 = params->getParamInt(moduleAccesser, 0x5DCB, 0);
    int rate2 = params->getParamInt(moduleAccesser, 0x5DC0, 0);
    int rate3 = params->getParamInt(moduleAccesser, 0x5DC1, 0);
    int rate4 = params->getParamInt(moduleAccesser, 0x5DCC, 0);
    int rate5 = params->getParamInt(moduleAccesser, 0x5DC2, 0);
    int value = randi(rate1 + rate2 + rate3 + rate4 + rate5);
    int status;
    if (value < rate1) {
        status = 1;
    } else if (value < rate1 + rate2) {
        status = 2;
    } else if (value < rate1 + rate2 + rate3) {
        status = 3;
    } else if (value < rate1 + rate2 + rate3 + rate4) {
        status = 4;
    } else {
        status = 5;
    }
    moduleAccesser->getWorkManageModule().setInt(status, 0x20000003);
    int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
    setChangeStatusCount(moduleAccesser, count);
}

void wnDededeFollowerStatusUniqProcess::changeStatusWaddledoo(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    int rate1 = params->getParamInt(moduleAccesser, 0x5DCB, 0);
    int rate4 = params->getParamInt(moduleAccesser, 0x5DCC, 0);
    int rate6 = params->getParamInt(moduleAccesser, 0x5DC5, 0);
    int value = randi(rate1 + rate4 + rate6);
    int status;
    if (value < rate1) {
        status = 1;
    } else if (value < rate1 + rate4) {
        status = 4;
    } else {
        status = 6;
    }
    moduleAccesser->getWorkManageModule().setInt(status, 0x20000003);
    int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
    setChangeStatusCount(moduleAccesser, count);
}

void wnDededeFollowerStatusUniqProcess::setChangeStatusCount(soModuleAccesser* moduleAccesser, int count) {
    moduleAccesser->getWorkManageModule().setInt(count, 0x20000001);
    moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
}

wnDededeFollowerStatusUniqProcessFinal g_wnDededeFollowerStatusUniqProcessFinal;

wnDededeFollowerStatusUniqProcessFinal* wnDededeFollowerStatusUniqProcessFinal::getInstance() { return &g_wnDededeFollowerStatusUniqProcessFinal; }

void wnDededeFollowerStatusUniqProcessFinal::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        updateJumpCheckCount(moduleAccesser);
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x12:
        case 0x13:
        case 0x16:
            checkJump(moduleAccesser);
            break;
        case 0x17:
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) > 0.0f) {
                moduleAccesser->getWorkManageModule().subFloat(1.0f, 0x21000001);
            }
            break;
        }
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x10000004) > 0) {
        moduleAccesser->getWorkManageModule().subInt(1, 0x10000004);
        if (moduleAccesser->getWorkManageModule().getInt(0x10000004) == 0) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
    }
}

void wnDededeFollowerStatusUniqProcessFinal::execStop(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcessFinal::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (moduleAccesser->getStatusModule().getStatusKind() != 0x14) {
        moduleAccesser->getWorkManageModule().offFlag(0x22000007);
    }
    if (moduleAccesser->getStatusModule().getStatusKind() != 0x16) {
        moduleAccesser->getWorkManageModule().offFlag(0x22000008);
    }
    moduleAccesser->getWorkManageModule().offFlag(0x22000009);
    if (nextStatus != 0x15) {
        moduleAccesser->getWorkManageModule().offFlag(0x2200000B);
    }
}

void wnDededeFollowerStatusUniqProcessFinal::updateJumpCheckCount(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    moduleAccesser->getWorkManageModule().subInt(1, 0x20000005);
    if (moduleAccesser->getWorkManageModule().getInt(0x20000005) <= 0) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000006);
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DCD, 0), 0x20000005);
        if (moduleAccesser->getWorkManageModule().getInt(0x20000003) == 4) {
            moduleAccesser->getWorkManageModule().setInt(0, 0x20000003);
        }
    }
}

void wnDededeFollowerStatusUniqProcessFinal::checkJump(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000006)) {
        float chance = params->getParamFloat(moduleAccesser, 0xFB9, 0);
        if (randf() < chance) {
            moduleAccesser->getWorkManageModule().setInt(4, 0x20000003);
        }
        moduleAccesser->getWorkManageModule().offFlag(0x22000006);
    }
}

int wnDededeFollowerDamageTransactorImpl::getDamageValueParam(soModuleAccesser*) {
    return (int)lbl_117_data_C488;
}

bool wnDededeFollowerDamageTransactorImpl::onDamageChangeStatusRequest(int, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) {
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_speed.m_x, 0x21000002);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_speed.m_y, 0x21000003);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_damageAdd, 0x21000000);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_frame, 0x21000001);
    if (damageLog->m_unk26) {
        return moduleAccesser->getStatusModule().changeStatusRequest(8, moduleAccesser);
    }
    if (damageLog->m_damageAdd > 0.0f) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            return moduleAccesser->getStatusModule().changeStatusRequest(0x17, moduleAccesser);
        }
        return moduleAccesser->getStatusModule().changeStatusRequest(7, moduleAccesser);
    }
    return false;
}

int wnDededeFollowerDamageTransactorImpl::getDamageStatusKind(soModuleAccesser* moduleAccesser) {
    return soDamageValueAccesser::getConstantDamageStatusKind(moduleAccesser, moduleAccesser->getStatusModule().getStatusKind());
}

bool wnDededeFollowerDamageTransactorImpl::isUseTurnDamage(soModuleAccesser*) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isUseTurn(soModuleAccesser*) { return true; }

bool wnDededeFollowerDamageTransactorImpl::isApplyTurnDamage(soModuleAccesser*) { return true; }

int wnDededeFollowerDamageTransactorImpl::getDamageHeight(soModuleAccesser*, u8) { return 0; }

float wnDededeFollowerDamageTransactorImpl::getHitStopMul(soModuleAccesser*) { return 1.0f; }

bool wnDededeFollowerDamageTransactorImpl::isSlip(soModuleAccesser*, float) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isSleepStatus(soModuleAccesser*) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isParalyzeDamage(soModuleAccesser*) { return false; }

void wnDededeFollowerDamageTransactorImpl::addSleepTime(soModuleAccesser*, soDamage*, soDamageLog*) { }

void wnDededeFollowerDamageTransactorImpl::onFlowerDamage(soModuleAccesser*, soDamage*) { }

void wnDededeFollowerDamageTransactorImpl::onParalyzeDamage(soModuleAccesser*, soDamage*, soDamageLog*) { }

void wnDededeFollowerDamageTransactorImpl::setFlagDownDamage3(soModuleAccesser*, bool) { }

bool wnDededeFollowerDamageTransactorImpl::isCheckGroundDamage(soModuleAccesser*) { return false; }

void wnDededeFollowerDamageTransactorImpl::onLeaveDamageStop(soModuleAccesser*) { }

void wnDededeFollowerDamageTransactorImpl::onGroundDamageAfter(soModuleAccesser*) { }

bool wnDededeFollowerDamageTransactorImpl::onCompositionDamageSpeed(soModuleAccesser*, soDamage*, Vec2f*, int) { return false; }

wnDededeFollowerDamageTransactorImpl g_wnDededeFollowerDamageTransactorImpl;

void wnDededeFollower::processUpdate() {
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000001);
    Weapon::processUpdate();
}

void wnDededeFollower::toShoot(Vec3f* pos, float lr, float unk1, float unk2, bool unk3) {
    m_moduleAccesser->getPostureModule().init(pos, lr);
    m_moduleAccesser->getLinkModule().removeModelConstraint(true);
    Weapon::unlinkOwner(3);
    m_moduleAccesser->getWorkManageModule().setFloat(unk2, 0x21000005);
    m_moduleAccesser->getWorkManageModule().setFloat(unk1, 0x21000006);
    if (unk3) {
        m_moduleAccesser->getStatusModule().changeStatusForce(0x10, m_moduleAccesser);
    } else {
        m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
    }
    m_moduleAccesser->getAreaModule().setWhole(true);
}

void wnDededeFollower::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    updateAttackInfoStatus();
}

bool wnDededeFollower::isPickup() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return false;
    }
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
        return false;
    }
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
        return false;
    }
    return true;
}

bool wnDededeFollower::isFinal() {
    return m_moduleAccesser->getWorkManageModule().isFlag(0x22000005);
}

void wnDededeFollower::updateAttackInfoStatus() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 1:
        updateLogAttackInfo();
    }
}

bool wnDededeFollower::isCanInhaled() const {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 8:
    case 9:
        return false;
    }
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
        return false;
    }
    return Weapon::isCanInhaled();
}

bool wnDededeFollower::isCanEat() {
    if (m_moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return false;
    }
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
    case 9:
    case 0x17:
    case 0x18:
    case 0x19:
        return false;
    }
    return !isInhaled();
}

void wnDededeFollower::processHit() {
    Weapon::processHit();
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == true &&
        moduleAccesser->getStatusModule().getStatusKind() != 0 &&
        moduleAccesser->getStatusModule().getStatusKind() != 1 &&
        moduleAccesser->getStatusModule().getStatusKind() != 8 &&
        moduleAccesser->getStatusModule().getStatusKind() != 9 &&
        moduleAccesser->getStatusModule().getStatusKind() != 0x18 &&
        moduleAccesser->getStatusModule().getStatusKind() != 0x19 &&
        moduleAccesser->getSituationModule().getKind() != 3 &&
        moduleAccesser->getAreaModule().getEnviromentElementChecker()->isWater() == true &&
        m_moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x19, moduleAccesser);
        } else {
            moduleAccesser->getStatusModule().changeStatusRequest(9, moduleAccesser);
        }
    }
}

bool wnDededeFollower::isPossibleDeadChange() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
    case 1:
    case 7:
    case 8:
    case 9:
        return false;
    }
    return !isInhaled();
}

void wnDededeFollower::toDead() {
    m_moduleAccesser->getStatusModule().changeStatusForce(8, m_moduleAccesser);
}

void wnDededeFollower::had(int ownerTaskId, int nodeId, int teamNo) {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (moduleAccesser->getLinkModule().link(3, ownerTaskId)) {
        // HYPOTHESIS: the second word of the article data block is the model node of the constraint.
        m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, ((const int*)Weapon::m_data)[1], nodeId, 3, true);
        moduleAccesser->getWorkManageModule().setInt(ownerTaskId, 0x20000007);
        m_moduleAccesser->getTeamModule().setTeam(teamNo, true);
        m_moduleAccesser->getTeamModule().setHitTeam(-1);
        m_moduleAccesser->getTeamModule().setTeamOwnerId(ownerTaskId);
        moduleAccesser->getStatusModule().changeStatusForce(1, moduleAccesser);
    }
}

void wnDededeFollower::onDeactivate() { }

bool wnDededeFollower::notifyEventCollisionAttackCheck(u32 flags) {
    bool result = false;
    bool checkHitStop = true;
    if (m_moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        if (flags & 2) {
            deactivate(false);
            result = true;
        } else if (flags & 1) {
            result = false;
        } else if (flags & 0x10) {
            result = false;
        } else if (flags & 4) {
            if (unkA4Bit7 == 1) {
                result = hop();
                checkHitStop = false;
            } else {
                deactivate(false);
                result = true;
            }
        } else if (flags & 8) {
            if (m_moduleAccesser->getReflectModule().isReflect() == true) {
                m_moduleAccesser->getPostureModule().reverseLr();
                m_moduleAccesser->getPostureModule().updateRotYLr();
                int team = m_moduleAccesser->getReflectModule().getTeam();
                m_moduleAccesser->getTeamModule().setTeam(team, true);
                m_moduleAccesser->getTeamModule().setHitTeam(team);
                m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                result = reflect();
                checkHitStop = false;
            }
        }
    } else {
        result = false;
    }

    if (checkHitStop) {
        if (m_moduleAccesser->getWorkManageModule().getFloat(0x11000001) > 0.0f) {
            float hitStop = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
            setHitStop(hitStop, 0, 1.0f);
        }
    }
    return result;
}

void wnDededeFollower::notifyEventCollisionHit(float power, soCollisionAttackData* attackData, u32 index, int unk, soModuleAccesser* moduleAccesser, soCollisionLog* log) {
    Weapon::notifyEventCollisionHit(power, attackData, index, unk, moduleAccesser, log);
}

// HYPOTHESIS: the link events of the Dedede fighter carry two floats after the event kind.
struct wnDededeFollowerLinkArgs {
    int m_eventKind;
    bool unk4;
    float m_value8;
    float m_valueC;
};

// The fighter's animation commands set the follower's flags with the events 0x838, 0x839 and 0x83C, and throw it with 0x83A and 0x83B.
void wnDededeFollower::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x838:
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    case 0x839:
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    case 0x83C:
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
        break;
    case 0x83A:
        if (moduleAccesser->getStatusModule().getStatusKind() == 1) {
            Vec3f pos = m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(3, ((const int*)Weapon::m_data)[2], true);
            pos.m_z = m_moduleAccesser->getGroundModule().getZ();
            float lr = m_moduleAccesser->getLinkModule().getParentLr(3);
            m_moduleAccesser->getPostureModule().init(&pos, lr);
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
            m_moduleAccesser->getWorkManageModule().setFloat(((wnDededeFollowerLinkArgs*)eventInfo)->m_valueC, 0x21000005);
            m_moduleAccesser->getWorkManageModule().setFloat(((wnDededeFollowerLinkArgs*)eventInfo)->m_value8, 0x21000006);
            Weapon::unlinkOwner(3);
            m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
        }
        break;
    case 0x83B:
        if (moduleAccesser->getStatusModule().getStatusKind() == 1) {
            Vec3f pos = m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(3, ((const int*)Weapon::m_data)[2], true);
            pos.m_z = m_moduleAccesser->getGroundModule().getZ();
            float lr = m_moduleAccesser->getLinkModule().getParentLr(3);
            m_moduleAccesser->getPostureModule().init(&pos, lr);
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
            Weapon::unlinkOwner(3);
            m_moduleAccesser->getStatusModule().changeStatusForce(0x10, m_moduleAccesser);
        }
        break;
    }
    Weapon::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void wnDededeFollowerStatusUniqProcessFinal::initStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x13:
        moduleAccesser->getPostureModule().reverseLr();
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFB8, 0), 0x21000007);
        break;
    case 0x14:
        moduleAccesser->getWorkManageModule().offFlag(0x22000003);
        break;
    case 0x15:
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DCD, 0), 0x20000005);
        break;
    case 0x16: {
        float chance = params->getParamFloat(moduleAccesser, 0xFBA, 0);
        if (randf() < chance) {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            if (pos.m_x * moduleAccesser->getPostureModule().getLr() > 0.0f) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000008);
            }
        }
        break;
    }
    case 0x17:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
            float damage = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
            moduleAccesser->getWorkManageModule().addFloat(damage, 0x21000004);
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000004) >= params->getParamFloat(moduleAccesser, 0xFAB, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
        }
        break;
    }
}

inline wnWeaponBuilder<wnDededeFollowerModuleAccesserBuildConfig>::wnWeaponBuilder(
    const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd) :
    Weapon(name, bd.m_kind, bd.m_data, articleId, &info, m_modules.getModuleAccesser(), true), m_modules(this, bd) {
    Weapon::initialize();
}

template <>
soArrayFixedNull<const acAnimCmdConv*>* soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance() {
    return (soArrayFixedNull<const acAnimCmdConv*>*)g_soAnimCmdAddrArrayNull;
}

// HYPOTHESIS: slot 0x44 of the animation command module registers the address pack list of a group.
typedef void (*wnDededeFollowerSetPackFn)(soAnimCmdModule*, int, soAnimCmdAddressPackArraySeparate*);
static inline void wnDededeFollowerSetPack(soAnimCmdModule* module, int group, soAnimCmdAddressPackArraySeparate* pack) {
    ((wnDededeFollowerSetPackFn)(*(void***)module)[0x44 / 4])(module, group, pack);
}

wnDededeFollower::wnDededeFollower(s32 articleId, const wnArticleBuildInfo& info, const wnDededeFollowerData* data) :
    wnWeaponBuilder<wnDededeFollowerModuleAccesserBuildConfig>(
        "DededeFollower", articleId, info,
        wnModuleAccesserBuildData(0x33, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_data(data), m_common(data->m_common), m_param(data->m_param), m_paramAccesser(data->m_param, data->m_common),
    m_animCmdTable0(), m_animCmdPack0(&m_animCmdTable0, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdTable1(), m_animCmdPack1(&m_animCmdTable1, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()),
    m_animCmdTable2(), m_animCmdPack2(&m_animCmdTable2, (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance(), (soArrayFixed<const acAnimCmdConv*>*)soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::getInstance()) {
    soStatusUniqProcess* uniqProcs[26];
    for (int i = 0; i < 18; i++) uniqProcs[i] = wnDededeFollowerStatusUniqProcess::getInstance();
    for (int i = 18; i < 26; i++) uniqProcs[i] = wnDededeFollowerStatusUniqProcessFinal::getInstance();
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 26);
    m_moduleAccesser->getCollisionHitModule().add((soSet<soCollisionHitData>*)&data->m_hitDataStorage, 0);
    wnDededeFollowerSetPack(&m_moduleAccesser->getAnimCmdModule(), 1, &m_animCmdPack0);
    wnDededeFollowerSetPack(&m_moduleAccesser->getAnimCmdModule(), 2, &m_animCmdPack1);
    wnDededeFollowerSetPack(&m_moduleAccesser->getAnimCmdModule(), 3, &m_animCmdPack2);
    Weapon::deactivate(false);
}

#include <so/so_array.h>
#include <so/so_enable.h>
// TODO: clean up, give variables real names
namespace jj_1CD04 {
extern "C" u32 fn_117_1CD04(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x4);
}
}

// TODO: clean up, give variables real names
namespace jj_1CD24 {
extern "C" void* getStatusModule__16soModuleAccesserCFv(void* self) {
    unsigned char* p = (unsigned char*)self;
    unsigned char* q = *(unsigned char**)(p + 0xd8);
    return *(void**)(q + 0x70);
}
}

// TODO: clean up, give variables real names
namespace jj_1CD30 {
extern "C" u32 getModuleAccesser__11StageObjectCFv(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x60);
}
}

// TODO: clean up, give variables real names
namespace jj_1CD38 {
struct Inner {
    unsigned char pad[0x20];
    void* field20;
};

struct Outer {
    unsigned char pad[0xd8];
    Inner* fieldD8;
};

extern "C" void* getCollisionHitModule__16soModuleAccesserCFv(Outer* self) {
    return self->fieldD8->field20;
}
}

// TODO: clean up, give variables real names
namespace jj_1CD44 {
extern "C" void* fn_117_1CD44(void* self) {
    return *(void**)((char*)*(void**)((char*)self + 0xd8) + 0x6c);
}
}

// TODO: clean up, give variables real names
namespace jj_2053C {
struct Vec2 {
    float x;
    float y;
};

extern "C" Vec2 __ml__FRC5Vec2ff(const Vec2* value, float scale) {
    Vec2 result;
    result.x = value->x * scale;
    result.y = value->y * scale;
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_20568 {

namespace {
struct DededeDamageReceiver {
    unsigned char prefix[0x60];
    soModuleAccesser* accesser;
};
}

extern "C" void notifyEventCollisionAttack__6WeaponFfPC14soCollisionLogP16soModuleAccesser(void*, float, int, int);

extern "C" void notifyEventCollisionAttack__17wnSonicSuperSonicFfPC14soCollisionLogP16soModuleAccesser(DededeDamageReceiver* receiver, float damage,
                              int kind, int flags) {
    if (receiver->accesser->getWorkManageModule().getFloat(0x11000001) < damage) {
        receiver->accesser->getWorkManageModule().setFloat(damage, 0x11000001);
    }
    notifyEventCollisionAttack__6WeaponFfPC14soCollisionLogP16soModuleAccesser(receiver, damage, kind, flags);
}
}

// TODO: clean up, give variables real names
namespace jj_21A40 {

namespace {
// Shared prefix of the dynamic traversal's concrete elements.
class DededeDynamicTraversalElement {
public:
    virtual void reserved08();
    virtual void update(void* argument);
    unsigned char reserved;
    soEnable enabled;
    bool suspended;

    void updateIfActive(void* argument) {
        if (enabled.isEnable() == true && suspended == false) {
            update(argument);
        }
    }
};

inline void visitElement(DededeDynamicTraversalElement* element, void* argument) {
    if (element->enabled.isEnable() == true && element->suspended == false) {
        element->updateIfActive(argument);
    }
}
}

extern "C" void fn_117_21A40(void*, soArrayFixed<DededeDynamicTraversalElement**>* elements,
                              void* argument) {
    for (int i = 0; i < elements->size(); ++i) {
        DededeDynamicTraversalElement* element = *elements->at(i);
        if (!element->enabled.isEnable() || element->suspended == true) {
            continue;
        }
        visitElement(element, argument);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_21B14 {
extern "C" void fn_117_15724(void*, void*, void*);

extern "C" void fn_117_21B14(void* a, void* b, void* c) {
    fn_117_15724(b, static_cast<char*>(a) + 4, c);
}
}

// TODO: clean up, give variables real names
namespace jj_22014 {
extern "C" void fn_117_20080(void*);

extern "C" void fn_117_22014(void* self) {
    fn_117_20080(reinterpret_cast<u8*>(self) - 0x48);
}
}

// TODO: clean up, give variables real names
namespace jj_2201C {
extern "C" void fn_117_2201C(void* self, soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    reinterpret_cast<wnDededeFollower*>(reinterpret_cast<u8*>(self) - 0x54)->wnDededeFollower::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}
}

// TODO: clean up, give variables real names
namespace jj_2202C {
extern "C" void fn_117_20610(void*);

extern "C" void fn_117_2202C(void* self) {
    fn_117_20610(reinterpret_cast<u8*>(self) - 0x70);
}
}

// TODO: clean up, give variables real names
namespace jj_22034 {
extern "C" void notifyEventCollisionAttack__17wnSonicSuperSonicFfPC14soCollisionLogP16soModuleAccesser(void*);

extern "C" void fn_117_22034(void* self) {
    notifyEventCollisionAttack__17wnSonicSuperSonicFfPC14soCollisionLogP16soModuleAccesser(reinterpret_cast<u8*>(self) - 0x70);
}
}

// TODO: clean up, give variables real names
namespace jj_23DC8 {
extern "C" s32 fn_117_23DC8(void) {
    return 0x0;
}
}

void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_2114C {
extern "C" void* __dt__15soKineticEnergyFv(void*, short);

extern "C" void* fn_117_2114C(void* object, short deleting) {
    if (object != 0) {
        __dt__15soKineticEnergyFv(object, static_cast<short>(0));
        if (deleting > 0) {
            operator delete(object);
        }
    }
    return object;
}
}


#include <wn/dedede/wn_dedede_waddledoo_beam.h>

// The Waddle Doo's beam starts at model node 1 moved by the work offsets, in the facing of the owner.
bool wnDededeFollower::activeArticle(wnDededeWaddledooBeam* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = acc->getWorkManageModule().getFloat(0x2100000A);
    offset.m_z = acc->getWorkManageModule().getFloat(0x21000009);
    pos = acc->getModelModule().getNodeGlobalPosition(1, &offset, false, false);
    float angle = acc->getWorkManageModule().getFloat(0x21000008);
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getAnmResId(), acc->getTeamModule().getTeam()->getNo(), &pos, lr, angle);
    return false;
}

// HYPOTHESIS: the kind selects the variation (parameter entry, command tables); the final follower starts at the position.
void wnDededeFollower::activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, int kind, bool isFinal) {
    int type;
    if (kind == 0) {
        type = 1;
    } else {
        type = kind == 1 ? 2 : 3;
    }
    m_moduleAccesser->getWorkManageModule().getParamAccesser();
    int life;
    if (isFinal) {
        life = m_common[kind].unk68;
    } else {
        life = m_common[kind].unk8;
    }
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, type, type, 0, 0, *pos, lr, team, life, 2, 0x80, 0, 0, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = !isFinal;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.unk44 = 0x50;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setInt(kind, 0x20000004);
    m_moduleAccesser->getWorkManageModule().setInt(kind, 0x10000005);
    wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*m_moduleAccesser->getKineticModule().getEnergy(1));
    gravity.m_speedY = 0.0f;
    gravity.m_gravity = -m_common[kind].unk38;
    gravity.m_speedLimit = -m_common[kind].unk3C;
    m_animCmdTable0 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[0][kind], 0x1c);
    m_animCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[1][kind], 0x1c);
    m_animCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->m_animCmdTables[2][kind], 0x1c);
    m_moduleAccesser->getDamageModule().addDamage(m_common[kind].unk4, 0);
    m_moduleAccesser->getDamageModule().setDamageLock(true);
    if (isFinal) {
        m_moduleAccesser->getPostureModule().init(pos, lr);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000005);
        m_moduleAccesser->getStatusModule().changeStatusForce(0x15, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().onFlag(0x2200000B);
        m_moduleAccesser->getWorkManageModule().setInt(m_common[kind].unk64, 0x20000006);
    } else {
        m_moduleAccesser->getTeamModule().setHitTeam(-1);
        m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().setInt(m_common[kind].unk18, 0x20000006);
        m_moduleAccesser->getAreaModule().setWhole(false);
    }
}

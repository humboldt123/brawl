// BYTES: this copy of the ft_diddy status unit is built like the fighter RELs (-O2,s) and unscheduled.
#pragma optimization_level 2
#pragma optimize_for_size on
#pragma scheduling off
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define MT_VEC3F_CTOR_NOINLINE
#include <ft/ft_kinetic_energy.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>
#include <ft/fighter.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <it/item.h>
#include <math.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

// HYPOTHESIS: the two unused file-local item sheets the original constructs before the status process.
static itGenSheetKind g_unkItemSheet0(Stages::srStageKind(0xff), 0);
static itGenSheetKind g_unkItemSheet1(Stages::srStageKind(0xff), 1);

// HYPOTHESIS: ABS<float> (the ft_diddy copy of this unit has that map name); its weak copy here keeps the stand-in name.
extern "C" float fn_27_364D34(float value);

class ftDiddyStatusUniqProcessSpecialPopGun : public soStatusUniqProcess {
public:
    virtual ~ftDiddyStatusUniqProcessSpecialPopGun() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

void ftDiddyStatusUniqProcessSpecialPopGun::initStatus(soModuleAccesser* moduleAccesser) {
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(
        0, moduleAccesser->getStatusModule().getStatusKind(), moduleAccesser, true);
    switch (status) {
    case 0x117:
        moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
        break;
    case 0x118: {
        soWorkManageModule& work = moduleAccesser->getWorkManageModule();
        float speed = work.getFloat(0x21000004) * moduleAccesser->getConstantFloatKirby(0xfa4);
        speed *= -moduleAccesser->getPostureModule().getLr();
        ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*moduleAccesser->getKineticModule().getEnergy(3));
        if (moduleAccesser->getSituationModule().getKind() == Situation_Ground) {
            stop.resetEnergy(0, Vec2f(speed, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        } else {
            stop.resetEnergy(6, Vec2f(speed, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        }
        stop.enable();
        break;
    }
    }
}

void ftDiddyStatusUniqProcessSpecialPopGun::execStatus(soModuleAccesser* moduleAccesser) {
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(
        0, moduleAccesser->getStatusModule().getStatusKind(), moduleAccesser, true);
    switch (status) {
    case 0x117:
        moduleAccesser->getWorkManageModule().addFloat(1.0f, 0x21000004);
        break;
    case 0x119:
        moduleAccesser->getWorkManageModule().addFloat(1.0f, 0x21000005);
        break;
    }
}

void ftDiddyStatusUniqProcessSpecialPopGun::execFixPos(soModuleAccesser* moduleAccesser) {
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(
        0, moduleAccesser->getStatusModule().getStatusKind(), moduleAccesser, true);
    switch (status) {
    case 0x118:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000012);
            float range = fn_27_364D34(moduleAccesser->getConstantFloatKirby(0xfa0) - moduleAccesser->getConstantFloatKirby(0xfa1));
            float angle = range * (moduleAccesser->getWorkManageModule().getFloat(0x21000004) / 60.0f);
            angle = moduleAccesser->getConstantFloatKirby(0xfa0) - angle;
            if (angle < 0.0f) {
                angle = 0.0f;
            }
            float speed;
            if (moduleAccesser->getWorkManageModule().isFlag(0x22000011)) {
                range = fn_27_364D34(moduleAccesser->getConstantFloatKirby(0xfa5) - moduleAccesser->getConstantFloatKirby(0xfa3));
                speed = moduleAccesser->getConstantFloatKirby(0xfa3) +
                    range * (moduleAccesser->getWorkManageModule().getFloat(0x21000005) / 100.0f);
                angle = moduleAccesser->getConstantFloatKirby(0xfa1);
            } else {
                range = fn_27_364D34(moduleAccesser->getConstantFloatKirby(0xfa3) - moduleAccesser->getConstantFloatKirby(0xfa2));
                speed = moduleAccesser->getConstantFloatKirby(0xfa2) +
                    range * (moduleAccesser->getWorkManageModule().getFloat(0x21000004) / 60.0f);
            }
            angle = 0.017453292f * angle;
            float lr = moduleAccesser->getPostureModule().getLr();
            soGroundModule& groundModule = moduleAccesser->getGroundModule();
            float sine = sinf(angle);
            float cosine = cosf(angle);
            Vec3f velocity(lr * (speed * cosine), speed * sine, groundModule.getZ());
            Vec3f pos;
            Vec3f offset;
            offset.m_x = 0.0f;
            offset.m_y = moduleAccesser->getConstantFloatKirby(0xfa8);
            offset.m_z = moduleAccesser->getConstantFloatKirby(0xfa7);
            int nodeId = moduleAccesser->getModelModule().getNodeId("LHaveN");
            pos = moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, &offset, false, false);
            soGroundModule& ground = moduleAccesser->getGroundModule();
            Vec3f safePos(moduleAccesser->getGroundModule().getCenterPos(0).m_x, ground.getCenterPos(0).m_y, ground.getZ());
            dynamic_cast<Fighter&>(moduleAccesser->getStageObject());
            int taskId = moduleAccesser->getStageObject().m_taskId;
            BaseItem* item = itManager::getInstance()->createBaseItem(&safePos, &pos, lr, itKind(0x54), 0, taskId, taskId, NULL, 0, 0xffff, 0, 0xffff, 0x14);
            if (item != NULL) {
                item->setOwnerScale(moduleAccesser->getPostureModule().getScale());
                item->throwAttack(lr, &velocity, 1.0f);
            }
        }
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_364D34 {
extern "C" float fn_27_364D34(float x)
{
    return __fabsf(x);
}
}

void ftDiddyStatusUniqProcessSpecialPopGun::execStop(soModuleAccesser* moduleAccesser) {}
void ftDiddyStatusUniqProcessSpecialPopGun::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(
        0, nextStatus, moduleAccesser, true);
    switch (status) {
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x11A:
        return;
    default:
        break;
    }
    if (moduleAccesser->getStageObject().soGetSubKind() == 5) {
        moduleAccesser->getGenerateArticleManageModule().removeExist(0xD, 0);
    } else {
        moduleAccesser->getGenerateArticleManageModule().removeExist(0, 0);
    }
}

ftDiddyStatusUniqProcessSpecialPopGun g_ftDiddyStatusUniqProcessSpecialPopGun;

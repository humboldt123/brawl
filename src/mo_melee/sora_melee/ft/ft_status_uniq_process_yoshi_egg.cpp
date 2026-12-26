// Yoshi Egg status movement, clatter countdown, and collision handling.
#define SO_CONTROLLER_CLATTER_S8 // opt-in: startClatter takes its second count as s8 (-1 passed as is)
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_owner.h>
#include <ft/fighter.h>
#include <ft/ft_status_uniq_process_yoshi_egg.h>
#include <gf/gf_task.h>
#include <so/capture/so_capture_module.h>
#include <mt/mt_prng.h>
#include <so/collision/so_collision_log.h>
#include <so/motion/so_motion_change_param.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/stageobject.h>
#include <types.h>

ftStatusUniqProcessYoshiEgg g_ftStatusUniqProcessYoshiEgg;

namespace {
enum {
    WorkFloat04 = 0x21000004,
    WorkFloat05 = 0x21000005,
    WorkFloat06 = 0x21000006,
    WorkFloat07 = 0x21000007,
    WorkFloat08 = 0x21000008,
    WorkFlag10 = 0x22000010,
};

}

void ftStatusUniqProcessYoshiEgg::initStatus(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soKineticModule& kinetic = moduleAccesser->getKineticModule();
    soMotionModule& motion = moduleAccesser->getMotionModule();
    Vec2f speed;
    speed.m_x = soValueAccesser::getConstantFloat(moduleAccesser, 0xD65, 0) * posture.getLr();
    speed.m_y = soValueAccesser::getConstantFloat(moduleAccesser, 0xD66, 0);
    kinetic.changeKinetic(0, moduleAccesser);
    ftKineticEnergyController& controller =
        dynamic_cast<ftKineticEnergyController&>(*kinetic.getEnergy(2));
    ftKineticEnergyGravity& gravity =
        dynamic_cast<ftKineticEnergyGravity&>(*kinetic.getEnergy(1));

    float percent = 1.0f - soValueAccesser::getConstantFloat(moduleAccesser, 0xD72, 0);
    float damage = moduleAccesser->getDamageModule().getDamage(0);
    if (damage > 100.0f) {
        damage = 100.0f;
    }
    percent *= 0.01f * damage;
    const float accelMul = (1.0f - percent) * soValueAccesser::getConstantFloat(moduleAccesser, 0xBD3, 0);
    controller.m_speed = Vec2f(speed.m_x, 0.0f);
    controller.m_accelMul = accelMul;
    const float speedY = speed.m_y;
    gravity.m_speedY = speedY;
    moduleAccesser->getWorkManageModule().setFloat(accelMul, WorkFloat04);

    const float clatterTime = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6A, 0);
    const float clatterRate = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6B, 0);
    const float clatterBlend = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6C, 0);
    Fighter& fighter = dynamic_cast<Fighter&>(moduleAccesser->getStageObject());
    const float clatter = clatterTime * fighter.getOwner()->getYoshiEggTimeMul();
    moduleAccesser->getControllerModule().startClatter(clatter, clatterRate, clatterBlend, 0, -1, 0, false);

    posture.setLr(moduleAccesser->getLinkModule().getParentLr(0));
    posture.updateRotYLr();
    work.setFloat(soValueAccesser::getConstantFloat(moduleAccesser, 0xD69, 0), WorkFloat06);
    const float scale = posture.getScale();
    work.setFloat(scale, WorkFloat07);
    const float shrink = soValueAccesser::getConstantFloat(moduleAccesser, 0xD68, 0);
    posture.setScale((1.0f - shrink) * scale);
    moduleAccesser->getStageObject().updateNodeSRT();

    const float sizeMul = 1.0f / soValueAccesser::getConstantFloat(moduleAccesser, 0xC18, 0);
    soCollisionHitData hitData;
    hitData.m_startOffsetPos.m_x = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC19, 0);
    hitData.m_startOffsetPos.m_y = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1A, 0);
    hitData.m_startOffsetPos.m_z = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1B, 0);
    hitData.m_endOffsetPos.m_x = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1C, 0);
    hitData.m_endOffsetPos.m_y = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1D, 0);
    hitData.m_endOffsetPos.m_z = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1E, 0);
    hitData.m_size = sizeMul * soValueAccesser::getConstantFloat(moduleAccesser, 0xC1F, 0);
    hitData.m_nodeIndex = moduleAccesser->getModelModule().getCorrectNodeId(0x130);
    hitData.m_part = 0;
    hitData.m_height = soCollisionHitData::Height_Low;
    hitData.m_0x1c_3 = 0;
    hitData.m_shapeType = 1;
    moduleAccesser->getCollisionHitModule().set(0, &hitData, 0);
    moduleAccesser->getCollisionHitModule().setStatusAll(3, 0);
    moduleAccesser->getCollisionHitModule().setStatus(0, 0, 0);
    moduleAccesser->getVisibilityModule().setWhole(0);

    soMotionChangeParam motionParam;
    motionParam.m_kind = 0x1B9;
    motionParam.m_frame = 0.0f;
    motionParam.m_rate = 1.0f;
    motionParam._12 = 0;
    motionParam._13 = 0;
    motionParam._14 = 0;
    motionParam._15 = 0;
    motion.changeMotionRequest(&motionParam);
    static_cast<soCaptureModule*>(moduleAccesser->m_enumerationStart->m_captureModule)->unk54(0);
    static_cast<soCaptureModule*>(moduleAccesser->m_enumerationStart->m_captureModule)->captureCut(false, false);
}

void ftStatusUniqProcessYoshiEgg::execStatus(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    soMotionModule& motion = moduleAccesser->getMotionModule();
    const float damageMul = soValueAccesser::getConstantFloat(moduleAccesser, 0xD67, 0);
    moduleAccesser->getDamageModule().setDamageMul(damageMul);
    const float threshold = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6C, 0);
    const float now = moduleAccesser->getControllerModule().getClatterTime(0);
    bool shaken = false;
    if (work.getFloat(WorkFloat08) - now > threshold) {
        shaken = true;
    }
    work.setFloat(now, WorkFloat08);

    if (now <= 0.0f) {
        moduleAccesser->getStatusModule().changeStatusRequest(0xE, moduleAccesser);
        return;
    }

    float launch = work.getFloat(WorkFloat05);
    if (launch > 0.0f) {
        launch -= 1.0f;
        if (launch <= 0.0f && !shaken) {
            motion.setRate(1.0f);
            launch = 0.0f;
        }
    }
    if (launch <= 0.0f && shaken) {
        motion.setRate(soValueAccesser::getConstantFloat(moduleAccesser, 0xD6E, 0));
        launch = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6D, 0);
    }
    work.setFloat(launch, WorkFloat05);
}

void ftStatusUniqProcessYoshiEgg::execFixPosCounter(soModuleAccesser* moduleAccesser) {
    soSituationModule& situation = moduleAccesser->getSituationModule();
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soKineticModule& kinetic = moduleAccesser->getKineticModule();

    if (situation.isSituationChanged()) {
        if (situation.getKind() == Situation_Ground) {
            ground.setCorrect(soGroundShapeImpl::Correct_Ground, 0);
            kinetic.changeKinetic(6, moduleAccesser);
        } else {
            ground.setCorrect(soGroundShapeImpl::Correct_Air, 0);
            kinetic.changeKinetic(0, moduleAccesser);
            float accelMul = work.getFloat(WorkFloat04);
            dynamic_cast<ftKineticEnergyController&>(*kinetic.getEnergy(2)).m_accelMul = accelMul;
        }
    }

    if (work.isFlag(WorkFlag10)) {
        return;
    }
    const float remaining = work.getFloat(WorkFloat06);
    if (remaining <= 0.0f) {
        work.onFlag(WorkFlag10);
        return;
    }

    const float next = remaining - 1.0f;
    const float start = soValueAccesser::getConstantFloat(moduleAccesser, 0xD69, 0);
    const float end = soValueAccesser::getConstantFloat(moduleAccesser, 0xD68, 0);
    float phase = (start - next) / start;
    phase *= end;
    const float base = work.getFloat(WorkFloat07);
    float scale = (1.0f - end) + phase;
    scale *= base * soValueAccesser::getConstantFloat(moduleAccesser, 0xC18, 0);
    posture.setScale(scale);
    work.setFloat(next, WorkFloat06);
}

void ftStatusUniqProcessYoshiEgg::exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind) {
    if (nextStatusKind == 0xE) {
        soKineticModule& kinetic = moduleAccesser->getKineticModule();
        ftKineticEnergyController& controller =
            dynamic_cast<ftKineticEnergyController&>(*kinetic.getEnergy(2));
        ftKineticEnergyGravity& gravity =
            dynamic_cast<ftKineticEnergyGravity&>(*kinetic.getEnergy(1));
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        Vec2f speed;
        speed.m_x = soValueAccesser::getConstantFloat(moduleAccesser, 0xD6F, 0);
        speed.m_y = soValueAccesser::getConstantFloat(moduleAccesser, 0xD70, 0);
        controller.m_speed = Vec2f(speed.m_x, 0.0f);
        const float speedY = speed.m_y;
        gravity.m_speedY = speedY;
        gravity.enable();
        const int xluFrame = soValueAccesser::getConstantInt(moduleAccesser, 0x5A53, 0);
        moduleAccesser->getCollisionHitModule().setXluFrameGlobal(xluFrame, 0);
    }

    const float scale = moduleAccesser->getWorkManageModule().getFloat(WorkFloat07);
    moduleAccesser->getPostureModule().setScale(scale);
    soCollisionHitModule& hit = moduleAccesser->getCollisionHitModule();
    hit.set(static_cast<soSet<soCollisionHitData>*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA803, 0)), 0);
    moduleAccesser->getVisibilityModule().setWhole(1);
    soLinkEventArgs unlink(0x20);
    moduleAccesser->getLinkModule().sendEventNodes(-1, unlink, 0);

    if (nextStatusKind == 0xEF) {
        int motionKind;
        switch (randi(5)) {
        case 1:
            motionKind = 0xA5;
            break;
        case 2:
            motionKind = 0xA6;
            break;
        case 3:
            motionKind = 0xA7;
            break;
        case 4:
            motionKind = 0xA8;
            break;
        default:
            motionKind = 0xA4;
            break;
        }
        soMotionChangeParam motionParam;
        motionParam.m_kind = motionKind;
        motionParam.m_frame = 0.0f;
        motionParam.m_rate = 1.0f;
        motionParam._12 = 0;
        motionParam._13 = 0;
        motionParam._14 = 0;
        motionParam._15 = 0;
        moduleAccesser->getMotionModule().changeMotionRequest(&motionParam);
    }
}

bool ftStatusUniqProcessYoshiEgg::checkDamage(soModuleAccesser* moduleAccesser, void* __restrict param) {
    u8* bytes = (u8*)param;
    const u32 taskId = *(u32*)(bytes + 0x1C);
    if (taskId != 0xffffffff && bytes[0x32] == 10) {
        gfTask* task = gfTask::getTask(taskId);
        if (task != 0) {
            // Native r7=1: reference cast, with no post-cast null check.
            StageObject& object = dynamic_cast<StageObject&>(*task);
            if (object.soGetSubKind() == 9 &&
                soExternalValueAccesser::getStatusKind(&object) == 0x116) {
                return false;
            }
        }
    }
    const float multiplier = soValueAccesser::getConstantFloat(moduleAccesser, 0xD71, 0);
    const float input = *(float*)(bytes + 4);
    soControllerModule& controller = moduleAccesser->getControllerModule();
    controller.addClatterTime(-(input * multiplier), 0);
    return true;
}
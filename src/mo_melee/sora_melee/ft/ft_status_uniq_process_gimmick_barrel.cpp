#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define SO_COLLISION_ATTACK_DATA_PLAIN_BITFIELDS // BYTES: the attack data copy moves the bitfield words one by one
#include <ft/ft_status_uniq_process_gimmick.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <types.h>
#include <so/so_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <ft/ft_kinetic_energy_gravity.h>
#include <so/area/so_area_module_impl.h>
#include <so/collision/so_collision_attack_data.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/motion/so_motion_change_param.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/model/so_model_module_simple.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/situation/so_situation_module_impl.h>

// HYPOTHESIS: value written to work 0x1000000E when the barrel shoots the fighter (meaning unknown).
extern const int g_barrelShootWorkValue = 8;

void ftStatusUniqProcessGimmickBarrel::initStatus(soModuleAccesser* moduleAccesser) {
    ftStatusUniqProcessGimmick::initStatus(moduleAccesser);
    unk14 = -1;
    switch (moduleAccesser->getWorkManageModule().getInt(0x10000017)) {
    case 0x1F:
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
        break;
    case 0x20:
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        moduleAccesser->getWorkManageModule().offFlag(0x22000010);
        break;
    case 0x21:
        moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
        break;
    case 0x22:
        moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
        moduleAccesser->getWorkManageModule().offFlag(0x22000010);
        break;
    }
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    soGimmickBarrelEventArgs_In args(pos);
    presentEvent(&args, moduleAccesser);
    moduleAccesser->getWorkManageModule().setInt(args.m_breakHitstopFrame, 0x20000002);
    pos.set(args.m_pos.m_x, args.m_pos.m_y, pos.m_z);
    moduleAccesser->getPostureModule().setPos(&pos);
    moduleAccesser->getWorkManageModule().onFlag(0x1200003C);
    float value = soValueAccesser::getConstantFloat(moduleAccesser, 0xD2D, 0);
    moduleAccesser->getWorkManageModule().setFloat(value, 0x11000012);
}

void ftStatusUniqProcessGimmickBarrel::execStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getWorkManageModule().getInt(0x20000000)) {
    case 0: {
        int trigger = moduleAccesser->getControllerModule().getTrigger();
        if ((trigger & soController::getButtonMask(soController::Pad_Button_Attack)) ||
            (trigger & soController::getButtonMask(soController::Pad_Button_Special))) {
            moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
            soGimmickBarrelEventArgs_ShootTrigger args(Vec3f(0.0f, 0.0f, 0.0f));
            presentEvent(&args, moduleAccesser);
        }
        break;
    }
    case 1:
        break;
    case 2: {
        soKineticEnergyNormal& energy = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(3));
        float magnitude = energy.getSpeed().length();
        if (unk14 != -1 && magnitude < soValueAccesser::getConstantFloat(moduleAccesser, 0xCD1, 0)) {
            moduleAccesser->getEffectModule().removeContinual(unk14);
            unk14 = -1;
        }
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000010) &&
            magnitude < moduleAccesser->getWorkManageModule().getFloat(0x21000004)) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x49, moduleAccesser);
        }
        moduleAccesser->getWorkManageModule().offFlag(0x1200003C);
        break;
    }
    }
}

void ftStatusUniqProcessGimmickBarrel::execStop(soModuleAccesser* moduleAccesser) {
    moduleAccesser->getWorkManageModule().getInt(0x20000000);
}

void ftStatusUniqProcessGimmickBarrel::execFixPos(soModuleAccesser* moduleAccesser) {
    bool breakA;
    bool breakB;
    bool breakC;
    bool breakD;
    moduleAccesser->getGroundModule().getAttackPointBreak(&breakA, &breakB, &breakC, &breakD, 0);
    if (breakA == true || breakB == true || breakC == true || breakD == true) {
        int hitStopFrame = moduleAccesser->getWorkManageModule().getInt(0x20000002);
        moduleAccesser->getStopModule().setHitStopFrame(hitStopFrame, 0);
    }
}

void ftStatusUniqProcessGimmickBarrel::exitStatus(soModuleAccesser* moduleAccesser, int next) {
    ftStatusUniqProcessGimmick::exitStatus(moduleAccesser, next);
    moduleAccesser->getVisibilityModule().setWhole(true);
}

inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool unk12, bool unk13, bool unk14, bool unk15) {
    m_kind = kind;
    m_frame = frame;
    m_rate = rate;
    _12 = unk12;
    _13 = unk13;
    _14 = unk14;
    _15 = unk15;
}

// The barrel cannon's events: the fighter goes in, is shot with a speed or along a path, and leaves when it breaks.
void ftStatusUniqProcessGimmickBarrel::notifyEvent(soGimmickEventArgs* eventInfo, soModuleAccesser* moduleAccesser) {
    int kind = eventInfo->m_kind;
    // HYPOTHESIS: each gimmick owns a range of event kinds between two unnamed bounds.
    if (kind <= 0x1 || kind >= 0xA) {
        ftStatusUniqProcessGimmick::notifyEvent(eventInfo, moduleAccesser);
    } else {
        soGimmickBarrelEventArgs* args = static_cast<soGimmickBarrelEventArgs*>(eventInfo);
        moduleAccesser->getWorkManageModule().getInt(0x20000000);
        switch (kind) {
        case Gimmick::Barrel_Event_Shoot: {
            moduleAccesser->getMotionModule().changeMotion(&soMotionChangeParam(0x17D, 0.0f, 1.0f, 0, 0, false, 0));
            moduleAccesser->getWorkManageModule().setInt(2, 0x20000000);
            moduleAccesser->getWorkManageModule().setInt(g_barrelShootWorkValue, 0x1000000E);
            moduleAccesser->getVisibilityModule().setWhole(true);
            Vec2f shootPos(args->m_pos.m_x, args->m_pos.m_y);
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            int nodeId = moduleAccesser->getModelModule().getCorrectNodeId(0x12E);
            Vec3f offset = moduleAccesser->getMotionModule().getNodeTranslate(nodeId, true);
            pos.m_x = shootPos.m_x - offset.m_x;
            pos.m_y = shootPos.m_y - offset.m_y;
            moduleAccesser->getPostureModule().setPos(&pos);
            moduleAccesser->getWorkManageModule().setFloat(offset.m_x, 0x21000005);
            moduleAccesser->getWorkManageModule().setFloat(offset.m_y, 0x21000006);
            moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(2), false);
            moduleAccesser->getGroundModule().setShapeSafePos(&shootPos, 0);
            moduleAccesser->getGroundModule().setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
            moduleAccesser->getAreaModule().setWhole(true);
            if (args->m_attackData) {
                soCollisionAttackData attackData = *args->m_attackData;
                attackData.m_nodeIndex = soValueAccesser::getConstantInt(moduleAccesser, 0x59E5, 0);
                attackData.m_size = soValueAccesser::getConstantFloat(moduleAccesser, 0xC23, 0);
                attackData.m_offsetPos.m_x = soValueAccesser::getConstantFloat(moduleAccesser, 0xC20, 0);
                attackData.m_offsetPos.m_y = soValueAccesser::getConstantFloat(moduleAccesser, 0xC21, 0);
                attackData.m_offsetPos.m_z = soValueAccesser::getConstantFloat(moduleAccesser, 0xC22, 0);
                attackData.m_targetCategory = static_cast<soCollision::CategoryMask>(0x2F7);
                moduleAccesser->getCollisionAttackModule().set(0, 0, &attackData);
            }
            break;
        }
        case Gimmick::Barrel_Event_Set_Speed: {
            moduleAccesser->getWorkManageModule().setFloat(args->m_shootFallSpeed, 0x21000004);
            soKineticEnergyNormal& energy = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(3));
            Vec2f speed;
            Vec2f(args->m_shootSpeed, 0.0f).rot(0.017453292f * args->m_rot, &speed);
            energy.resetEnergy(9, speed, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
            energy.m_brake = Vec2f(args->m_shootTimerSpeed, 0.0f);
            energy.enable();
            ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
            gravity.resetEnergy(0, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
            // HYPOTHESIS: the field named m_shootAngleOffset holds the gravity of the flight.
            gravity.m_gravity = -args->m_shootAngleOffset;
            gravity.enable();
            if (unk14 == -1 && args->m_shootSpeed >= soValueAccesser::getConstantFloat(moduleAccesser, 0xCD1, 0)) {
                soEffectModule& effect = moduleAccesser->getEffectModule();
                float interval = soValueAccesser::getConstantFloat(moduleAccesser, 0xCD2, 0);
                unk14 = effect.reqContinual(static_cast<EfID>(0xC), interval,
                    soValueAccesser::getConstantInt(moduleAccesser, 0x59E0, 0), true, -1);
            }
            moduleAccesser->getGroundModule().setAttackPoint(true, true, true, true, true, 0);
            break;
        }
        case Gimmick::Barrel_Event_Set_Path: {
            Vec2f offset(moduleAccesser->getWorkManageModule().getFloat(0x21000005),
                moduleAccesser->getWorkManageModule().getFloat(0x21000006));
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            pos.m_x += offset.m_x;
            pos.m_y += offset.m_y;
            Vec2f speed(args->m_pos.m_x - pos.m_x, args->m_pos.m_y - pos.m_y);
            float magnitude = speed.length();
            soKineticEnergyNormal& energy = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(3));
            energy.resetEnergy(9, speed, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
            energy.m_brake = Vec2f(0.0f, 0.0f);
            energy.enable();
            if (unk14 == -1 && magnitude >= soValueAccesser::getConstantFloat(moduleAccesser, 0xCD1, 0)) {
                soEffectModule& effect = moduleAccesser->getEffectModule();
                float interval = soValueAccesser::getConstantFloat(moduleAccesser, 0xCD2, 0);
                unk14 = effect.reqContinual(static_cast<EfID>(0xC), interval,
                    soValueAccesser::getConstantInt(moduleAccesser, 0x59E0, 0), true, -1);
            }
            moduleAccesser->getGroundModule().setAttackPoint(true, true, true, true, true, 0);
            break;
        }
        case Gimmick::Barrel_Event_End_Path:
            moduleAccesser->getStatusModule().changeStatusRequest(0x49, moduleAccesser);
            break;
        case Gimmick::Barrel_Event_Pos: {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            pos.m_x = args->m_pos.m_x;
            pos.m_y = args->m_pos.m_y;
            moduleAccesser->getPostureModule().setPos(&pos);
            break;
        }
        case Gimmick::Barrel_Event_Break:
            moduleAccesser->getStatusModule().changeStatusRequest(0x49, moduleAccesser);
            break;
        }
    }
}

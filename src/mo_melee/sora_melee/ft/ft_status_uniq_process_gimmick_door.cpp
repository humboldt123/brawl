#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the glide step's in-place add keeps fresh sum registers (mt_vector.h)
#include <ft/ft_status_uniq_process_gimmick.h>
#include <so/so_module_accesser.h>
#include <types.h>

inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }

// BYTES: the original unit's constants start with these five floats, which no function of the unit reads (the split's
// label lbl_27_rodata_22B8; the game's name is unknown).
// HYPOTHESIS: they are the door walk's tuning values (z step, turn rate, 1.0, 0.15, glide rate) left in the pool.
// MATCH-ONLY: extern only so the compiler keeps the unreferenced table (a static one is dropped).
extern const float lbl_27_rodata_22B8[5] = {0.4f, 0.47f, 1.0f, 0.15f, 0.05f};

void ftStatusUniqProcessGimmickDoor::initStatus(soModuleAccesser* moduleAccesser) {
    ftStatusUniqProcessGimmick::initStatus(moduleAccesser);
    soGimmickDoorEventArgs_In eventInfo;
    presentEvent(&eventInfo, moduleAccesser);
    moduleAccesser->getWorkManageModule().setFloat(eventInfo.m_pos.m_x, 0x21000004);
    moduleAccesser->getWorkManageModule().setFloat(eventInfo.m_pos.m_y, 0x21000005);
    if (eventInfo.m_noInto == true) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
    }
    switch (moduleAccesser->getWorkManageModule().getInt(0x10000017)) {
    case 0x28:
    case 0x2A: {
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        float distance = eventInfo.m_pos.m_x - pos.m_x;
        int motionKind;
        int kineticType;
        if ((float)__fabs(distance) < 1.0f) {
            kineticType = 0x32;
            if (!moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
                motionKind = 0xB;
                moduleAccesser->getWorkManageModule().setInt(2, 0x20000000);
            } else {
                motionKind = 0;
                moduleAccesser->getWorkManageModule().setInt(3, 0x20000000);
            }
        } else if (distance * moduleAccesser->getPostureModule().getLr() < 0.0f) {
            motionKind = 0x11;
            kineticType = 0x32;
            moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        } else {
            motionKind = 0xB;
            kineticType = 0xE;
            moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
        }
        if (motionKind != moduleAccesser->getMotionModule().getKind()) {
            soMotionChangeParam motion;
            motion.m_kind = motionKind;
            motion.m_frame = 0.0f;
            motion.m_rate = 1.0f;
            motion._12 = 0;
            motion._13 = 0;
            motion._14 = 0;
            motion._15 = 0;
            moduleAccesser->getMotionModule().changeMotionRequest(&motion);
        }
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground_Cliff_Stop, 0);
        moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
        moduleAccesser->getKineticModule().changeKinetic(kineticType, moduleAccesser);
        break;
    }
    case 0x29: {
        soMotionChangeParam motion;
        motion.m_kind = 0x38;
        motion.m_frame = 0.0f;
        motion.m_rate = 1.0f;
        motion._12 = 0;
        motion._13 = 0;
        motion._14 = 0;
        motion._15 = 0;
        moduleAccesser->getMotionModule().changeMotionRequest(&motion);
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        moduleAccesser->getKineticModule().changeKinetic(0x32, moduleAccesser);
        break;
    }
    }
}

// The door gimmick: a fighter entering walks to the door, turns to face away, enters, and steps out the other side
// (0x28/0x2A); a fighter popped out of the door in the air (0x29) glides to the door position.
void ftStatusUniqProcessGimmickDoor::execStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getWorkManageModule().getInt(0x10000017)) {
    case 0x28:
    case 0x2A: {
        switch (moduleAccesser->getWorkManageModule().getInt(0x20000000)) {
        case 0: {
            if (moduleAccesser->getMotionModule().isEnd() == true) {
                moduleAccesser->getPostureModule().reverseLr();
                moduleAccesser->getPostureModule().updateRotYLr();
                moduleAccesser->getWorkManageModule().setInt(1, 0x20000000);
                moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(0xB, 0.0f, 1.0f, 0, 0, 0, 0));
                moduleAccesser->getKineticModule().changeKinetic(0xE, moduleAccesser);
            }
            break;
        }
        case 1: {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            float distance = moduleAccesser->getWorkManageModule().getFloat(0x21000004) - pos.m_x;
            if (distance * moduleAccesser->getPostureModule().getLr() < 0.0f) {
                moduleAccesser->getKineticModule().changeKinetic(0x32, moduleAccesser);
                if (!moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
                    moduleAccesser->getWorkManageModule().setInt(2, 0x20000000);
                } else {
                    moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(0, 0.0f, 1.0f, 0, 0, 0, 0));
                    moduleAccesser->getWorkManageModule().setInt(3, 0x20000000);
                }
            }
            break;
        }
        case 2: {
            float yaw;
            if (moduleAccesser->getPostureModule().getLr() < 0.0f) {
                yaw = -90.0f;
            } else {
                yaw = 90.0f;
            }
            Vec3f rot = moduleAccesser->getPostureModule().getRot(0);
            float diff = yaw - rot.m_y;
            rot.m_y = rot.m_y + 0.47f * diff;
            moduleAccesser->getPostureModule().setRot(&rot, 0);
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            pos.m_z = pos.m_z - 0.4f;
            moduleAccesser->getPostureModule().setPos(&pos);
            break;
        }
        case 3: {
            soMotionModule& motion = moduleAccesser->getMotionModule();
            float endFrame = motion.getEndFrame();
            if (motion.getFrame() >= endFrame) {
                moduleAccesser->getMotionModule().setFrame(0.0f);
            }
            break;
        }
        }
        break;
    }
    case 0x29: {
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        float dy = moduleAccesser->getWorkManageModule().getFloat(0x21000005) - pos.m_y;
        Vec2f diff(moduleAccesser->getWorkManageModule().getFloat(0x21000004) - pos.m_x, dy);
        Vec3fAdd(&pos, &pos, &Vec3f(diff * 0.05f, 0.0f));
        pos.m_z = pos.m_z - 0.4f;
        moduleAccesser->getPostureModule().setPos(&pos);
        break;
    }
    }
}

void ftStatusUniqProcessGimmickDoor::notifyEvent(soGimmickEventArgs* eventInfo, soModuleAccesser* moduleAccesser) {
    // HYPOTHESIS: each gimmick owns a range of event kinds between two unnamed bounds.
    if (eventInfo->m_kind > 0x10 && eventInfo->m_kind < 0x12) {
    } else {
        ftStatusUniqProcessGimmick::notifyEvent(eventInfo, moduleAccesser);
    }
}

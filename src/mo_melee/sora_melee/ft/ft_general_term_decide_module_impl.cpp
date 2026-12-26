#define SO_GENERAL_TERM_DECIDE_MODULE_INLINE_DTOR
#define SO_GENERAL_TERM_GET_ARG
#include <ft/fighter.h>
#include <ft/ft_general_term_decide_module_impl.h>
#include <ft/ft_info.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <internal/math_double.h>
#include <it/it_archive.h>
#include <so/controller/so_controller_impl.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/item/so_item_info.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/transition/so_transition_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <st/stage.h>
#include <types.h>

#define ARG_NUM() (term->m_animCmdTable.size() - 1)
#define BUTTON(button) soController::getButtonMask(soController::button)

extern ftInfo g_ftInfo;

static const s32 CmdArgType_Bool = 3;

// HYPOTHESIS: an inline float overload of fabs (as in MSL's <cmath>): the stick magnitude is rounded to a float and is
// computed before the value it is compared with.
static inline double fabsDouble(double x) {
    return fabs(x);
}
static inline float fabsFloat(float x) {
    return fabsDouble(x);
}

bool ftGeneralTermDisideModuleImpl::checkEstablishSub(int termId, soGeneralTerm* term,
                                                      soModuleAccesser* moduleAccesser, u32* returnWord,
                                                      soGeneralTermCache* cache) {
    static const u32 termReturnWords[22] = { 1, 1, 1 };
    // BUG: the range test compares the raw term id with both ends (10000 and the 22 entries), so it never passes and
    // the controller words of the table are never reported here.
    if (termId > 9999 && termId < 22) {
        *returnWord |= termReturnWords[termId];
    }
    switch (termId) {
    case 10019:
        if (moduleAccesser->getStopModule().isDamage() == true ||
            moduleAccesser->getWorkManageModule().getInt(0x20000002) > 0) {
            return true;
        }
        return false;
    case 10021:
        if (!(moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_CStick)) &&
            (moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Flick_Jump))) {
            return true;
        }
        return false;
    case 10013:
        if (ARG_NUM() < 2) {
            return false;
        }
        *returnWord |= 1;
        if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Smash)) {
            if (moduleAccesser->getControllerModule().getStickY() <
                    soValueAccesser::getValueFloat(moduleAccesser, 0xc56, 0) &&
                moduleAccesser->getControllerModule().getStickY() >
                    soValueAccesser::getValueFloat(moduleAccesser, 0xc58, 0)) {
                return true;
            }
        } else if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Attack)) {
            acCmdArg stickArgCopy = term->getArg(0);
            acCmdArg* stickArg = &stickArgCopy;
            u32 stickIndex = stickArg->getValueIndexData();
            if (fabsFloat(moduleAccesser->getControllerModule().getStickX()) >= soValueAccesser::getValueFloat(moduleAccesser, stickIndex, 0)) {
                acCmdArg flickArgCopy = term->getArg(1);
                acCmdArg* flickArg = &flickArgCopy;
                u32 flickIndex = flickArg->getValueIndexData();
                if (moduleAccesser->getControllerModule().getFlickX() <
                    soValueAccesser::getValueFloat(moduleAccesser, flickIndex, 0)) {
                    return true;
                }
            }
        }
        return false;
    case 10014:
        if (ARG_NUM() < 2) {
            return false;
        }
        *returnWord |= 1;
        if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Smash)) {
            return true;
        }
        if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Attack)) {
            acCmdArg stickArgCopy = term->getArg(0);
            acCmdArg* stickArg = &stickArgCopy;
            u32 stickIndex = stickArg->getValueIndexData();
            if (fabsFloat(moduleAccesser->getControllerModule().getStickY()) >= soValueAccesser::getValueFloat(moduleAccesser, stickIndex, 0)) {
                acCmdArg flickArgCopy = term->getArg(1);
                acCmdArg* flickArg = &flickArgCopy;
                u32 flickIndex = flickArg->getValueIndexData();
                if (moduleAccesser->getControllerModule().getFlickY() <
                    soValueAccesser::getValueFloat(moduleAccesser, flickIndex, 0)) {
                    return true;
                }
            }
        }
        return false;
    case 10015:
        if (ARG_NUM() < 2) {
            return false;
        }
        *returnWord |= 1;
        if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Smash)) {
            return true;
        }
        if (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Attack)) {
            acCmdArg stickArgCopy = term->getArg(0);
            acCmdArg* stickArg = &stickArgCopy;
            u32 stickIndex = stickArg->getValueIndexData();
            if (fabsFloat(moduleAccesser->getControllerModule().getStickY()) <= soValueAccesser::getValueFloat(moduleAccesser, stickIndex, 0)) {
                acCmdArg flickArgCopy = term->getArg(1);
                acCmdArg* flickArg = &flickArgCopy;
                u32 flickIndex = flickArg->getValueIndexData();
                if (moduleAccesser->getControllerModule().getFlickY() <
                    soValueAccesser::getValueFloat(moduleAccesser, flickIndex, 0)) {
                    return true;
                }
            }
        }
        return false;
    case 10016:
        return (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Attack)) ||
               (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Smash));
    case 10017:
        return (moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Attack)) ||
               (moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Smash));
    case 10000:
        // HYPOTHESIS: constant 5 of the fighter info is the jump input kind (2: held button, 3: pressed button).
        switch (g_ftInfo.getConstInt(moduleAccesser->m_stageObject->soGetSubKind(), 5)) {
        case 2:
            if (moduleAccesser->getWorkManageModule().getInt(0x10000001) >= 2 &&
                ((moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Jump)) ||
                 (moduleAccesser->getControllerModule().getStickY() >=
                      soValueAccesser::getConstantFloat(moduleAccesser, 0xc42, 0) &&
                  (moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Flick_Jump)) &&
                  !(moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_CStick))))) {
                int status = moduleAccesser->getStatusModule().getStatusKind();
                if ((status != 0xd && status != 0xb0) ||
                    moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
                    return !(moduleAccesser->getStatusModule().getPrevStatusKind(0) == 0x6d &&
                             moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y >
                                 0.0f);
                }
            }
            break;
        case 3:
            if (moduleAccesser->getWorkManageModule().getInt(0x10000001) >= 2 &&
                ((moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Jump)) ||
                 (moduleAccesser->getControllerModule().getStickY() >=
                      soValueAccesser::getConstantFloat(moduleAccesser, 0xc42, 0) &&
                  (moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_Flick_Jump)) &&
                  !(moduleAccesser->getControllerModule().getButton() & BUTTON(Pad_Button_CStick))))) {
                int status = moduleAccesser->getStatusModule().getStatusKind();
                if ((status != 0xd && status != 0xb0) ||
                    moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
                    return !(moduleAccesser->getStatusModule().getPrevStatusKind(0) == 0x6d &&
                             moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y >
                                 0.0f);
                }
            }
            break;
        }
        return false;
    case 10001: {
        float wallLr = 0.0f;
        float origin = 0.0f; // HYPOTHESIS: the speed is measured from a zero origin
        if (moduleAccesser->getGroundModule().isTouch(2, 0)) {
            if (!moduleAccesser->getGroundModule().isAttachable(2, 0)) {
                return false;
            }
            wallLr = 1.0f;
        } else if (moduleAccesser->getGroundModule().isTouch(4, 0)) {
            if (!moduleAccesser->getGroundModule().isAttachable(4, 0)) {
                return false;
            }
            wallLr = -1.0f;
        }
        if (wallLr != 0.0f && !(wallLr == moduleAccesser->getWorkManageModule().getFloat(0x11000002) &&
                                moduleAccesser->getWorkManageModule().getInt(0x10000004) > 0)) {
            float minSpeed = soValueAccesser::getConstantFloat(moduleAccesser, 0xc0d, 0);
            if (fabsFloat(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(-1)).m_x -
                          origin) >= minSpeed) {
                if ((wallLr == 1.0f &&
                     (moduleAccesser->getControllerModule().getStickX() >=
                          soValueAccesser::getConstantFloat(moduleAccesser, 0xc97, 0) ||
                      (moduleAccesser->getControllerModule().getFlickX() <
                           soValueAccesser::getConstantInt(moduleAccesser, 0x5a1e, 0) &&
                       moduleAccesser->getControllerModule().getFlickXDir() == 1))) ||
                    (wallLr == -1.0f &&
                     (moduleAccesser->getControllerModule().getStickX() <=
                          -soValueAccesser::getConstantFloat(moduleAccesser, 0xc97, 0) ||
                      (moduleAccesser->getControllerModule().getFlickX() <
                           soValueAccesser::getConstantInt(moduleAccesser, 0x5a1e, 0) &&
                       moduleAccesser->getControllerModule().getFlickXDir() == -1))) ||
                    (moduleAccesser->getControllerModule().getStickY() >=
                         soValueAccesser::getConstantFloat(moduleAccesser, 0xc42, 0) &&
                     moduleAccesser->getControllerModule().getFlickY() <
                         soValueAccesser::getConstantInt(moduleAccesser, 0x59fb, 0)) ||
                    (moduleAccesser->getControllerModule().getTrigger() & BUTTON(Pad_Button_Jump))) {
                    return true;
                }
            }
        }
        return false;
    }
    case 10002: {
        float wallLr = 0.0f;
        if (moduleAccesser->getGroundModule().isTouch(2, 0)) {
            if (!moduleAccesser->getGroundModule().isAttachable(2, 0)) {
                return false;
            }
            wallLr = 1.0f;
        } else if (moduleAccesser->getGroundModule().isTouch(4, 0)) {
            if (!moduleAccesser->getGroundModule().isAttachable(4, 0)) {
                return false;
            }
            wallLr = -1.0f;
        }
        if (wallLr != 0.0f && moduleAccesser->getWorkManageModule().getInt(0x1000000b) <= 0) {
            if ((wallLr == 1.0f && moduleAccesser->getControllerModule().getStickX() <=
                                       -soValueAccesser::getConstantFloat(moduleAccesser, 0xc97, 0)) ||
                (wallLr == -1.0f && moduleAccesser->getControllerModule().getStickX() >=
                                        soValueAccesser::getConstantFloat(moduleAccesser, 0xc97, 0))) {
                Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
                if (speed.m_y > 0.0f) {
                    return false;
                }
                Vec2f normal;
                if (wallLr == 1.0f) {
                    normal = moduleAccesser->getGroundModule().getTouchNormal(2, 0);
                } else {
                    normal = moduleAccesser->getGroundModule().getTouchNormal(4, 0);
                }
                float angle = 90.0f + 57.29578f * (-wallLr * atan2f(normal.m_x, normal.m_y));
                if (angle < soValueAccesser::getConstantFloat(moduleAccesser, 0xc9c, 0) &&
                    angle > soValueAccesser::getConstantFloat(moduleAccesser, 0xc9d, 0)) {
                    return true;
                }
            }
        }
        return false;
    }
    case 10003: {
        int flag = 0;
        if (ARG_NUM() > 0) {
            if (term->getArg(0).getArgType() != CmdArgType_Bool) {
                return false;
            }
            flag = term->getArg(0).getBoolData();
        }
        return ftUtil::checkTread(moduleAccesser, flag);
    }
    case 10004: {
        if (ARG_NUM() < 1) {
            return false;
        }
        acCmdArg kindArgCopy = term->getArg(0);
        acCmdArg* kindArg = &kindArgCopy;
        return ftUtil::isSlip(0.0f, moduleAccesser, kindArg->getIntData());
    }
    case 10005:
        return ftUtil::isBodyUp(moduleAccesser);
    case 10006: {
        soKineticEnergy* energy = moduleAccesser->getKineticModule().getEnergy(2);
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000002) == true) {
            return false;
        }
        if (!energy->isEnable() || energy->isSuspend() == true) {
            return false;
        }
        bool flicked = false;
        bool result = false;
        if (moduleAccesser->getControllerModule().getStickY() <=
                soValueAccesser::getConstantFloat(moduleAccesser, 0xc5f, 0) &&
            moduleAccesser->getControllerModule().getFlickY() <
                soValueAccesser::getConstantInt(moduleAccesser, 0x59ff, 0)) {
            flicked = true;
        }
        if (flicked) {
            if (moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y < 0.0f) {
                result = true;
            }
        }
        return result;
    }
    case 10007:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x12000008) ||
            moduleAccesser->getWorkManageModule().isFlag(0x12000007) == true ||
            moduleAccesser->getWorkManageModule().getInt(0x10000031) != 0) {
            return false;
        }
        return g_ftManager->isReadyFinalResource(moduleAccesser->getWorkManageModule().getInt(0x10000000)) != 0;
    case 10008:
        return ftUtil::isHammerMotion(moduleAccesser, moduleAccesser->getMotionModule().getKind());
    case 10009:
        // HYPOTHESIS: the pickable item traits that block the term (quick, equip and food items).
        if (moduleAccesser->getItemManageModule().getPickableItemTrait().m_mask & 0x2060) {
            return true;
        }
        if (moduleAccesser->getItemManageModule().getPickableItemKind() == 0x45) {
            return true;
        }
        return !moduleAccesser->getItemManageModule().isHaveItem(0);
    case 10010:
        if (moduleAccesser->getGroundModule().isStCliff(0)) {
            float cliffLr = moduleAccesser->getGroundModule().getCliffDir(0);
            Vec3f cliffPos = moduleAccesser->getGroundModule().getCliffPos(0);
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            int side = cliffPos.m_x - pos.m_x < 0.0f ? -1 : 1;
            if (cliffLr != side && cliffPos.m_y < pos.m_y) {
                return false;
            }
            return true;
        }
        return false;
    case 10011: {
        int stageKind = g_Stage->m_stageKind;
        switch (moduleAccesser->m_stageObject->soGetSubKind()) {
        case 6:
        case 0x13:
            return stageKind == 0x30 || stageKind == 0x13;
        case 0x2c:
            return stageKind == 0x13;
        case 0x2e:
            return stageKind == 0x22;
        }
        return false;
    }
    case 10012:
        if (!g_ftManager->unk6f_40 && g_Stage->isStartAppearTimming() == true &&
            !g_ftManager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->isOperationCpu()) {
            return true;
        }
        return false;
    case 10018:
        if (moduleAccesser->getItemManageModule().isHaveItem(0) == true) {
            soItemInfo info;
            moduleAccesser->getItemManageModule().getHaveItemInfo(&info, 0);
            // HYPOTHESIS: a shooting item (trait 0x2) that is not swung (trait 0x4).
            if ((info.m_trait.m_mask & 0x2) && !(info.m_trait.m_mask & 0x4)) {
                if ((fabsFloat(moduleAccesser->getControllerModule().getStickX()) <
                         soValueAccesser::getConstantFloat(moduleAccesser, 0xc5c, 0) &&
                     fabsFloat(moduleAccesser->getControllerModule().getStickY()) <
                         soValueAccesser::getConstantFloat(moduleAccesser, 0xc5d, 0)) ||
                    (moduleAccesser->getControllerModule().isStickSide() == true &&
                     moduleAccesser->getControllerModule().getStickX() * moduleAccesser->getPostureModule().getLr() >=
                         0.0f)) {
                    return true;
                }
            }
        }
        return false;
    case 10020: {
        if (ARG_NUM() < 1) {
            return false;
        }
        int kind = term->getArg(0).getIntData();
        ftManager* manager = g_ftManager;
        return manager->isExistLoseFighterResult(moduleAccesser->getWorkManageModule().getInt(0x10000000), kind);
    }
    }
    return soGeneralTermDisideModuleImpl::checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
}

ftGeneralTermDisideModuleImpl::~ftGeneralTermDisideModuleImpl() { }

ftGeneralTermDisideModuleImpl g_ftGeneralTermDecideModuleImpl;

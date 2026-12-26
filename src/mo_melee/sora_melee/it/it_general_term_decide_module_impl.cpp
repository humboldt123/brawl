#define SO_GENERAL_TERM_DECIDE_MODULE_INLINE_DTOR
#define SO_GENERAL_TERM_GET_ARG
#define IT_KINETIC_MODULE_IMPL_FULL
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#include <ft/fighter.h>
#include <ft/ft_external_value_accesser.h>
#include <ft/ft_manager.h>
#include <gm/gm_common.h>
#include <it/it_general_term_decide_module_impl.h>
#include <it/item.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/ground/so_ground_util.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/transition/so_transition_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <st/stage.h>
#include <types.h>

#define ARG_NUM() (term->m_animCmdTable.size() - 1)

// HYPOTHESIS: the unit's one shared instance (the general term decide module the item builders hand out).
static itGeneralTermDisideModuleImpl s_itGeneralTermDecideModuleImpl;

itGeneralTermDisideModuleImpl* itGeneralTermDisideModuleImpl::getInstance() {
    return &s_itGeneralTermDecideModuleImpl;
}

itGeneralTermDisideModuleImpl::~itGeneralTermDisideModuleImpl() { }

bool itGeneralTermDisideModuleImpl::checkEstablishSub(int termId, soGeneralTerm* term,
                                                      soModuleAccesser* moduleAccesser, u32* returnWord,
                                                      soGeneralTermCache* cache) {
    if (termId <= 9999) {
        return soGeneralTermDisideModuleImpl::checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
    }
    switch (termId) {
    case 10000:
        // HYPOTHESIS: an unfinished term; it reads its argument and never holds.
        if (ARG_NUM() > 0) {
            term->getArg(0);
        }
        return false;
    case 10001: {
        soGroundModule* ground = &moduleAccesser->getGroundModule();
        return ground->isTouch(ARG_NUM() <= 0 ? 0xff : term->getArg(0).getIntData(), 0);
    }
    case 10002: {
        itKineticModuleImpl* kinetic = dynamic_cast<itKineticModuleImpl*>(&moduleAccesser->getKineticModule());
        Vec2f limit(0.0f, 0.0f);
        if (ARG_NUM() > 0) {
            limit.m_x = term->getArg(0).getFloatData();
        }
        Vec2f speed = kinetic->m_aiMoveEnergy.getSpeed();
        return speed.m_x < limit.m_x;
    }
    case 10003: {
        int chance = term->getArg(0).getIntData();
        return randi(100) <= chance;
    }
    case 10004: {
        soWorkManageModule* work = &moduleAccesser->getWorkManageModule();
        int dirX = term->getArg(0).getIntData();
        int dirY = term->getArg(1).getIntData();
        bool useLr = ARG_NUM() > 2 ? term->getArg(2).getBoolData() : false;
        Vec2f pos(moduleAccesser->getPostureModule().getPos().m_x, moduleAccesser->getPostureModule().getPos().m_y);
        // HYPOTHESIS: the target position the item AI stores in its work floats.
        Vec2f target(0.0f, 0.0f);
        target.m_x = work->getFloat(0x11000007);
        target.m_y = work->getFloat(0x11000008);
        if (useLr && dirX != 0) {
            dirX *= (int)moduleAccesser->getPostureModule().getLr();
        }
        // HYPOTHESIS: the vertical margins of the target test.
        float upMargin = 30.0f;
        float downMargin = 15.0f;
        return (dirX == 0 || (dirX > 0 && target.m_x >= pos.m_x) || (dirX < 0 && target.m_x < pos.m_x)) &&
            (dirY == 0 || (dirY > 0 && target.m_y >= pos.m_y + upMargin) || (dirY < 0 && target.m_y < pos.m_y - downMargin));
    }
    case 10005:
    case 10012: {
        Vec3f offset(0.0f, 0.0f, 0.0f);
        offset.m_x = term->getArg(0).getFloatData();
        if (ARG_NUM() > 1) {
            offset.m_y = term->getArg(1).getFloatData();
        }
        bool useLr = ARG_NUM() > 2 ? term->getArg(2).getBoolData() : true;
        soPostureModule* posture = &moduleAccesser->getPostureModule();
        soGroundModule* ground = &moduleAccesser->getGroundModule();
        if (useLr) {
            offset.m_x *= posture->getLr();
        }
        Vec3f pos = posture->getPos();
        pos += offset;
        pos.m_y += 10.0f;
        float distance = 200.0f;
        if (ARG_NUM() > 3) {
            distance = term->getArg(3).getFloatData();
        }
        bool isOk = true;
        if (termId == 10005 && ground->isTouch(8, 0)) {
            u8 lr;
            if (offset.m_x < 0.0f) {
                lr = 1;
            } else if (offset.m_x > 0.0f) {
                lr = 0;
            } else {
                if (posture->getLr() < 0.0f) {
                    lr = 1;
                } else {
                    lr = 0;
                }
            }
            isOk = ground->isCliffOverPos(reinterpret_cast<Vec2f*>(&pos), lr, 0);
        }
        bool isGround = isOk && ground->getDistanceFromUnderGrCol(distance, &pos, 1) >= 0.0f;
        return isGround || !isOk;
    }
    case 10009: {
        bool isOk = true;
        soGroundModule* ground = &moduleAccesser->getGroundModule();
        soPostureModule* posture = &moduleAccesser->getPostureModule();
        if (ground->isTouch(8, 0)) {
            isOk = ground->isCliffOver(static_cast<u8>(posture->getLr() < 0.0f ? 1 : 0), 0);
        }
        return isOk;
    }
    case 10006: {
        Vec2f rangeMin(term->getArg(0).getFloatData(), term->getArg(1).getFloatData());
        Vec2f rangeMax(term->getArg(2).getFloatData(), term->getArg(3).getFloatData());
        bool useLr = ARG_NUM() > 4 ? term->getArg(4).getBoolData() : true;
        soPostureModule* posture = &moduleAccesser->getPostureModule();
        soWorkManageModule* work = &moduleAccesser->getWorkManageModule();
        Vec2f pos(posture->getPos().m_x, posture->getPos().m_y);
        Vec2f target(work->getFloat(0x11000007), work->getFloat(0x11000008));
        pos = target - pos;
        if (useLr) {
            pos.m_x *= posture->getLr();
        }
        return pos.m_x >= rangeMin.m_x && pos.m_x <= rangeMax.m_x && pos.m_y >= rangeMin.m_y &&
               pos.m_y <= rangeMax.m_y;
    }
    case 10007: {
        int kind = term->getArg(0).getIntData();
        StageObject* fighters[9];
        int num = dynamic_cast<BaseItem&>(*moduleAccesser->m_stageObject).enumFighter(fighters, 0);
        for (int i = 0; i < num; i++) {
            if (fighters[i] && kind == static_cast<Fighter*>(fighters[i])->getFtKind()) {
                return true;
            }
        }
        return false;
    }
    case 10008: {
        Vec2f rangeMin(term->getArg(0).getFloatData(), term->getArg(1).getFloatData());
        Vec2f rangeMax(term->getArg(2).getFloatData(), term->getArg(3).getFloatData());
        bool useLr = ARG_NUM() > 4 ? term->getArg(4).getBoolData() : true;
        soPostureModule* posture = &moduleAccesser->getPostureModule();
        Vec2f pos(posture->getPos().m_x, posture->getPos().m_y);
        StageObject* fighters[9];
        int num = dynamic_cast<BaseItem&>(*moduleAccesser->m_stageObject).enumFighter(fighters, 1);
        for (int i = 0; i < num; i++) {
            Vec3f hipPos = ftExternalValueAccesser::getHipPos(static_cast<Fighter*>(fighters[i]));
            Vec3f diff(pos - Vec2f(hipPos.m_x, hipPos.m_y), 0.0f);
            if (useLr) {
                diff.m_x *= posture->getLr();
            }
            if (diff.m_x >= rangeMin.m_x && diff.m_x <= rangeMax.m_x && diff.m_y >= rangeMin.m_y &&
                diff.m_y <= rangeMax.m_y) {
                return true;
            }
        }
        return false;
    }
    case 10010: {
        bool countNone = false;
        if (ARG_NUM() > 0) {
            countNone = term->getArg(0).getBoolData();
        }
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        int result = soGroundUtil::checkDeadArea(&pos, 0.0f, 0.0f);
        if (!countNone && result == soGroundUtil::Dead_Area_Check_Result_Outside_Up) {
            result = soGroundUtil::Dead_Area_Check_Result_None;
        }
        return result != soGroundUtil::Dead_Area_Check_Result_None;
    }
    case 10011: {
        if (moduleAccesser->getSituationModule().getKind() != 0) {
            return false;
        }
        if (moduleAccesser->getStatusModule().getStatusKind() != 5) {
            return true;
        }
        int count = moduleAccesser->getWorkManageModule().getInt(0x1000001c);
        if (count < 0 || count >= 4) {
            return true;
        }
        return false;
    }
    case 10013:
        return !gmCheckRisetsan();
    case 10014:
        if (g_Stage && g_Stage->isBamperVector()) {
            return true;
        }
        return false;
    case 10015: {
        soLinkModule* link = &moduleAccesser->getLinkModule();
        if (link->isLink(3) && !link->getParentTotalHitStatus(3)) {
            return true;
        }
        return false;
    }
    case 10016:
        return g_ftManager->isProcessTechnique();
    }
    return false;
}

// TODO: clean up - MATCH-ONLY (compiler workaround): MWCC hits an internal compiler error (CTemplateTools.c:256) on the
// explicit builder instantiations of ft_builder_noinline.h depending on how many preprocessor names the unit has seen
// (adding or removing an unused #ifdef name flips it). This unused name keeps the unit compiling; change it if the ICE returns.
#ifdef FT_POKETRAINER_ICE_DODGE_0
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X0
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X1
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X2
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_HX0
#endif
#define FT_FIGHTER_ANIMCMD_LONG
#define FT_POKETRAINER_DISGUISE_PUSH_RANGE
#define FT_POKETRAINER_ARTICLE_POOLS
#define FT_ANIMCMD_ARRAY_NULL_INLINE_CTOR
#define WN_WEAPON_ANIMCMD_LONG
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define SO_EVENT_PRESENTER_STORE_NULL_LIST
#define FT_PRESENTER_RELOAD_MANAGE_ID
#define FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
#define FT_NULL_TAIL_MODULES
#define FT_SOUND_GENERATOR_DTOR_INLINE
#define FT_GIMMICK_POOL_INLINE_DTOR
#define FT_VIRTUAL_NODE_POOL_INLINE_DTOR
#define FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#define FT_TEAM_INLINE_DTOR
#define FT_MODULE_BUILDER
#define FT_POKETRAINER_NULL_SHAKE
#define FT_POKETRAINER_AREA_CONFIG
#define FT_POKETRAINER_MOTION
#define FT_POKETRAINER_HIT_CATEGORY
#define FT_POKETRAINER_ARRAY_NULL_INLINE
#define FT_POKETRAINER_MOTION_DTOR
#define FT_POKETRAINER_ATTACK_SEVEN
#define SO_OTHER_ANIM_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_DTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_WEAPON_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_EXTEND_PARAM_EX_SETUP_OUT_OF_LINE
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define FT_EXTEND_PARAM_EX_DTOR_OUT_OF_LINE
#define MT_VEC3F_SUB_FRESH_REGS
#include <mt/mt_vector.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_event_unit_instance.h>
#include <ft/poke/ft_poke_trainer.h>
#pragma force_active on
#pragma force_active off
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>
#include <so/motion/so_motion_change_param.h>
#include <mt/mt_prng.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_external_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <ai/ai_mgr.h>
#include <types.h>
#include <so/templates/so_array_value_wnPokeTrainerMBall_BallInfo.h>
#define FT_NOINLINE_SKIP_SHARED_DEFS
#define FT_BC ftPokeTrainerBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <cm/cm_camera_controller.h>
#include <nw4r/math/math_arithmetic.h>
#include <ai/ai_cl_block.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_line.h>
#include <gr/collision/gr_collision_test_types.h>
#include <so/ground/so_ground_util.h>
#include <so/so_module_accesser.h>
#include <types.h>

// ftPokeTrainerWanderingModule (sora_melee 0x387594..0x389D54): the Pokemon Trainer walking beside the stage.

// TODO: clean up - MATCH-ONLY: placeholder labels (no map names) for four named constants at the start of the unit's
// literal pool. No function refers to them by address.
extern const float lbl_27_rodata_7C78 = 200.0f;
extern const int lbl_27_rodata_7C7C = 180;
extern const float lbl_27_rodata_7C80 = 10.0f;
extern const float lbl_27_rodata_7C84 = 500.0f;

ftPokeTrainerWanderingModule::ftPokeTrainerWanderingModule(u8 slot) :
    m_state(0), m_slot(slot), m_posIndex(0), m_flags(0), m_block(NULL), m_targetBlock(NULL) {
    m_visitedPoints.clear();
    m_candidatePoints.clear();
}

// Chooses the state (1: on the stage's trainer line, 2: adventure stages, beside the partner) and places the trainer.
void ftPokeTrainerWanderingModule::start(ftPokeTrainer* trainer, const Vec3f* pos, const Vec3f* targetPos, soModuleAccesser* acc) {
    m_flags = 0;
    m_state = 0;
    m_posIndex = 0;
    if (g_Stage == NULL) {
        return;
    }
    if (g_Stage->isAdventureStage() == true) {
        Vec3f startPos(*pos);
        Vec3f target(*targetPos);
        m_state = 2;
        m_flags |= 1;
        float z = g_Stage->getPokeTrainerPositionZ();
        acc->getGroundModule().setZ(z);
        if (z >= 1000.0f) {
            acc->getGroundModule().setTargetLineCategory(grCollisionLine::CATEGORY_MASK_NONE, 0);
            acc->getSituationModule().setKind(Situation_Outfield, false);
            return;
        }
        s32 count = searchRebirthPointCandiate(&m_candidatePoints, &Vec2f(pos->m_x, pos->m_y), &Vec2f(0.0f, 0.0f), &Vec2f(0.0f, 0.0f), -1.0f);
        m_visitedPoints.clear();
        if (count > 0) {
            m_visitedPoints.unshift(m_candidatePoints.at(0));
            Vec2f point;
            Stage* stage = g_Stage;
            stage->getPokeTrainerPointData(&point, m_candidatePoints.at(0));
            startPos.m_x = point.m_x;
            startPos.m_y = point.m_y;
        }
        acc->getGroundModule().setTargetLineCategory(grCollisionLine::CATEGORY_MASK_POKETRAINER, 0);
        float unkFA4 = soValueAccesser::getConstantFloat(acc, 0xfa4, 0);
        acc->getWorkManageModule().setFloat(unkFA4, 0x11000020);
        acc->getPostureModule().initPos(&startPos);
        if (gfTaskScheduler::getInstance()->getProcessType() <= gfTask::Process_Begin) {
            acc->getModelModule().begin(true);
        }
        Vec3f groundPos(startPos);
        groundPos.m_y += 1.0f;
        acc->getGroundModule().relocate(groundPos.xy(), 0);
        groundPos.m_y -= 500.0f;
        acc->getPostureModule().setPos(&groundPos);
        acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        acc->getGroundModule().update(1);
        acc->getGroundModule().setTestCollStopStatus(true, 0);
        acc->getGroundModule().test(0);
        Vec3f correctPos = acc->getGroundModule().getCorrectPos(0);
        acc->getPostureModule().setPos(&correctPos);
        if (acc->getGroundModule().isTouch(8, 0) == true) {
            acc->getSituationModule().setKind(Situation_Ground, false);
        } else {
            acc->getSituationModule().setKind(Situation_Air, false);
        }
        Vec3f newPos = acc->getPostureModule().getPos();
        newPos.m_z = z;
        acc->getPostureModule().setPos(&newPos);
        Vec3f hitPos;
        Vec3f hitNormal;
        if (soGroundUtil::rayCheck(acc, &target, &Vec3f(0.0f, -1000.0f, 0.0f), &hitPos, &hitNormal, true) == true) {
            target = hitPos;
        }
        acc->getWorkManageModule().setFloat(target.m_x, 0x11000013);
        acc->getWorkManageModule().setFloat(target.m_y, 0x11000014);
    } else {
        srStageKind stageKind = g_Stage->m_stageKind;
        switch (stageKind) {
        case 4:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
        case 19:
        case 20:
        case 23:
        case 25:
        case 29:
        case 30:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 43:
        case 44:
        case 46:
        case 51:
        case 53:
            acc->getGroundModule().setTargetLineCategory(grCollisionLine::CATEGORY_MASK_POKETRAINER, 0);
            break;
        case 3:
        case 14:
        case 22:
        case 47:
        case 48:
        case 49:
        case 50:
            acc->getGroundModule().setTargetLineCategory(grCollisionLine::CATEGORY_MASK_NONE, 0);
            break;
        default:
            acc->getGroundModule().setTargetLineCategory(grCollisionLine::CATEGORY_MASK_DEFAULT, 0);
            break;
        }
        if (gfTaskScheduler::getInstance()->getProcessType() <= gfTask::Process_Begin) {
            acc->getModelModule().begin(true);
        }
        if (acc->getGroundModule().attachGround(0) == true) {
            acc->getSituationModule().setKind(Situation_Ground, false);
        } else {
            acc->getSituationModule().setKind(Situation_Air, false);
        }
        acc->getWorkManageModule().setFloat(targetPos->m_x, 0x11000013);
        acc->getWorkManageModule().setFloat(targetPos->m_y, 0x11000014);
        float unkFA4 = soValueAccesser::getConstantFloat(acc, 0xfa4, 0);
        acc->getWorkManageModule().setFloat(unkFA4, 0x11000020);
        acc->getWorkManageModule().onFlag(0x12000042);
        u8 count = g_Stage->getPokeTrainerPosCount();
        if (count != 0) {
            m_state = 1;
            Vec3f curPos = acc->getPostureModule().getPos();
            for (u8 i = 0; i < count; i++) {
                Vec3f left;
                Vec3f right;
                g_Stage->getPokeTrainerPos(&left, &right, i);
                if (left.m_x <= curPos.m_x && curPos.m_x <= right.m_x) {
                    m_posIndex = i;
                    break;
                }
            }
            acc->getGroundModule().setZ(curPos.m_z);
            switch (stageKind) {
            case 5:
            case 8:
                m_flags |= 6;
                break;
            case 3:
            case 14:
            case 22:
            case 47:
            case 48:
            case 49:
            case 50:
                m_flags |= 0xe;
                acc->getJostleModule().setByte4A(true);
                break;
            case 9:
            case 23:
            case 53:
                m_flags |= 0x10;
                break;
            }
        }
    }
}

// Puts the trainer on its stage position again: the stage's trainer line, split in fifths by the slot.
void ftPokeTrainerWanderingModule::replace(u8 index, ftPokeTrainer* trainer, soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    if (g_Stage->m_stageKind == Stages::Emblem) {
        ftManager* manager = g_ftManager;
        m_posIndex = index + manager->getPlayerNo(acc->getWorkManageModule().getInt(0x10000000)) / 2;
    } else {
        m_posIndex = index;
    }
    Vec3f left;
    Vec3f right;
    g_Stage->getPokeTrainerPos(&left, &right, m_posIndex);
    pos.m_x = left.m_x + ((m_slot + 1) / 5.0f) * (right.m_x - left.m_x);
    pos.m_y = left.m_y;
    pos.m_z = left.m_z;
    acc->getPostureModule().initPos(&pos);
    acc->getGroundModule().setZ(pos.m_z);
    if (acc->getGroundModule().attachGround(0) == true) {
        acc->getSituationModule().setKind(Situation_Ground, false);
    } else {
        acc->getSituationModule().setKind(Situation_Air, false);
    }
}

static inline float clampAngle(float value, float min, float max) {
    float result = nw4r::math::FSelect(value - min, value, min);
    return nw4r::math::FSelect(result - max, max, result);
}

// Stores where the partner is: its position, direction, and the offset, distance and angles from the trainer.
void ftPokeTrainerWanderingModule::setupTargetInfo(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc) {
    if (soExternalValueAccesser::getSituationKind(partner) != Situation_Outfield) {
        Vec3f pos = acc->getPostureModule().getPos();
        Vec3f target = soExternalValueAccesser::getPos(partner);
        float lr = soExternalValueAccesser::getLr(partner);
        Vec3f diff = target - pos;
        float angle = 57.29578f * (float)atan2(diff.m_x, diff.m_z);
        acc->getWorkManageModule().setFloat(angle, 0x11000016);
        float dz = diff.m_z;
        angle = 57.29578f * (float)atan2(diff.m_y, dz);
        acc->getWorkManageModule().setFloat(angle, 0x11000017);
        acc->getWorkManageModule().setFloat(lr, 0x11000015);
        acc->getWorkManageModule().setFloat(target.m_x, 0x11000013);
        acc->getWorkManageModule().setFloat(target.m_y, 0x11000014);
        acc->getWorkManageModule().setFloat(diff.m_x, 0x1100001b);
        acc->getWorkManageModule().setFloat(diff.m_y, 0x1100001c);
        float lengthSq = diff.m_x * diff.m_x + diff.m_y * diff.m_y + diff.m_z * diff.m_z;
        float length;
        if ((float)__fabs(lengthSq) <= 1.17549435e-38f) {
            length = 0.0f;
        } else {
            length = lengthSq * rsqrtf(lengthSq);
        }
        acc->getWorkManageModule().setFloat(length, 0x1100001a);
    }
}

// Stores where the trainer stands between the two ends (rate), the nearer side and the distance to it.
void ftPokeTrainerWanderingModule::setupGroundDivision(soModuleAccesser* acc, float left, float right, float margin) {
    if (left != right) {
        Vec3f pos = acc->getPostureModule().getPos();
        if ((float)__fabs(right - left) <= 2.0f * margin) {
            acc->getWorkManageModule().setFloat(0.0f, 0x1100001d);
            acc->getWorkManageModule().setFloat(1.0f, 0x1100001f);
            acc->getWorkManageModule().setFloat(0.0f, 0x1100001e);
            acc->getWorkManageModule().onFlag(0x12000041);
        } else {
            float start = left + margin;
            float end = right - margin;
            float rate = 0.5f;
            float width = end - start;
            if (0.0f != width) {
                rate = (pos.m_x - start) / width;
            }
            rate = clampAngle(rate, 0.0f, 1.0f);
            acc->getWorkManageModule().setFloat(rate, 0x1100001d);
            if (rate < 0.5f) {
                acc->getWorkManageModule().setFloat(-1.0f, 0x1100001f);
            } else {
                acc->getWorkManageModule().setFloat(1.0f, 0x1100001f);
            }
            float distance;
            if (rate < 0.5f) {
                distance = pos.m_x - start;
            } else {
                distance = end - pos.m_x;
            }
            acc->getWorkManageModule().setFloat(clampAngle(distance, 0.0f, distance), 0x1100001e);
            acc->getWorkManageModule().setFlag((m_flags & 0x10) != 0, 0x12000041);
        }
    }
}

// Over the joint lines of the
// AI block (left from the start line, then right), the nearest floor ends left and right of the position. The module
// itself is not read.
void ftPokeTrainerWanderingModule::checkLineLR(AiClBlock* block, Vec3f* pos, Vec2f* left, Vec2f* right) {
    for (tag_AiClJointList* list = block->m_joint; list != NULL; list = list->m_next) {
        if (list->m_collision.isValid()) {
            grCollision* coll = list->m_collision.getCollision();
            grCollisionLine* line = list->m_line;
            bool isRight = false;
            while (line != NULL) {
                if (line->m_isUnder == true && !line->m_isTargetOther) {
                    grCollSegmentEx seg;
                    coll->getSegment(&seg, line, 0);
                    if (seg.m_segment.m_p1Pos.m_x <= pos->m_x) {
                        if (left->m_x < seg.m_segment.m_p1Pos.m_x) {
                            left->m_x = seg.m_segment.m_p1Pos.m_x;
                        }
                    } else if (seg.m_segment.m_p0Pos.m_x >= pos->m_x) {
                        if (right->m_x > seg.m_segment.m_p0Pos.m_x) {
                            right->m_x = seg.m_segment.m_p0Pos.m_x;
                        }
                    }
                }
                grCollisionLine* next;
                if (!isRight) {
                    if (line == list->m_leftLine) {
                        if (list->m_line == list->m_rightLine) {
                            next = NULL;
                        } else {
                            next = coll->getRightLine(list->m_line);
                            isRight = true;
                        }
                    } else {
                        next = coll->getLeftLine(line);
                    }
                } else if (line == list->m_rightLine) {
                    next = NULL;
                } else {
                    next = coll->getRightLine(line);
                }
                line = next;
            }
        }
    }
}

// Adventure stages: finds the floor blocks under the trainer and the partner and the points the trainer can warp to.
void ftPokeTrainerWanderingModule::setupLocationAdventure(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc) {
    acc->getWorkManageModule().offFlag(0x12000040);
    if (acc->getWorkManageModule().isFlag(0x1200003e) == true) {
        setupTargetInfo(trainer, partner, acc);
    }
    if (aiMgr::getEnable()) {
        Vec3f pos = acc->getPostureModule().getPos();
        m_candidatePoints.clear();
        if (g_aiMgr->get_under_floor(&pos, &m_block, NULL, -1, -9999.9f, 0.0f, 0.0f) == true) {
            Vec2f left(m_block->m_edgeL);
            Vec2f right(m_block->m_edgeR);
            checkLineLR(m_block, &pos, &left, &right);
            setupGroundDivision(acc, left.m_x, right.m_x, 10.0f);
        }
        Vec3f target(acc->getWorkManageModule().getFloat(0x11000013), acc->getWorkManageModule().getFloat(0x11000014), 0.0f);
        if (g_aiMgr->get_under_floor(&target, &m_targetBlock, NULL, -1, -9999.9f, 0.0f, 0.0f) == true) {
            if (m_block != NULL && m_targetBlock != NULL) {
                u32 key[2];
                tag_AiClJointList* joint = m_block->m_joint;
                if (joint == NULL) {
                    key[0] = 0;
                    key[1] = 0;
                } else {
                    key[1] = m_block->m_unk48;
                    key[0] = joint->m_id;
                }
                if (m_targetBlock->chk_key(key) == true) {
                    acc->getWorkManageModule().onFlag(0x12000040);
                }
            }
            searchRebirthPointCandiate(&m_candidatePoints, &Vec2f(target.m_x, target.m_y), &m_targetBlock->m_min,
                                       &m_targetBlock->m_max, 500.0f);
        }
    }
}

void ftPokeTrainerWanderingModule::setDirectionTarget(soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    float targetX = acc->getWorkManageModule().getFloat(0x11000013);
    float targetY = acc->getWorkManageModule().getFloat(0x11000014);
    float dy = targetY - pos.m_y;
    float dx = targetX - pos.m_x;
    float angle = 57.29578f * (float)atan2(dx, dy);
    float limit = soValueAccesser::getConstantFloat(acc, 0xfa3, 0);
    float clamped = clampAngle(angle, -limit, limit);
    acc->getWorkManageModule().setFloat(clamped, 0x11000018);
    acc->getStageObject().updateNodeSRT();
}

Vec3f ftPokeTrainerWanderingModule::getTargetUpperPos(soModuleAccesser* acc) {
    Vec3f pos;
    pos.m_x = acc->getWorkManageModule().getFloat(0x11000013);
    pos.m_y = CameraController::getInstance()->m_stageCameraBounds.m_up;
    if (acc->getWorkManageModule().isFlag(0x1200003f) == true) {
        pos.m_z = 0.0f;
    } else {
        pos.m_z = acc->getPostureModule().getPos().m_z;
    }
    return pos;
}

// Collects the stage's trainer points outside the box and within the radius (-1: any distance), nearest first.
s32 ftPokeTrainerWanderingModule::searchRebirthPointCandiate(soArray<s32>* candidates, Vec2f* pos, Vec2f* min, Vec2f* max, float radius) {
    struct {
        s32 index;
        float distanceSq;
    } points[64];
    s32 count = 0;
    s32 num = g_Stage->getPokeTrainerPointNum();
    for (s32 i = 0; i < num; i++) {
        Vec2f pointPos;
        g_Stage->getPokeTrainerPointData(&pointPos, i);
        if (min->m_x < pointPos.m_x && min->m_y < pointPos.m_y && max->m_x > pointPos.m_x && max->m_y > pointPos.m_y) {
            continue;
        }
        float dy, dx;
        dx = pointPos.m_x - pos->m_x;
        dy = pointPos.m_y - pos->m_y;
        float distanceSq = Vec2f(dx, dy).lengthSq();
        float radiusSq; // MATCH-ONLY: the named square, set in the condition, fixes the two float registers
        if (-1.0f == radius || distanceSq < (radiusSq = radius * radius)) {
            points[count].index = i;
            points[count].distanceSq = distanceSq;
            count++;
        }
    }
    for (s32 i = 0; i < count - 1; i++) {
        for (s32 j = i; j < count; j++) {
            if (points[i].distanceSq > points[j].distanceSq) {
                __typeof__(points[0]) point = points[j];
                points[j].index = points[i].index;
                points[j].distanceSq = points[i].distanceSq;
                points[i].index = point.index;
                points[i].distanceSq = point.distanceSq;
            }
        }
    }
    candidates->clear();
    for (s32 i = 0; i < count; i++) {
        candidates->push(points[i].index);
        if (candidates->isFull() == true) {
            break;
        }
    }
    return candidates->size();
}

// Counts the frames the trainer spends in a dead area (state 1) or off camera (state 2); with flag bit 0 set, a trainer
// that keeps out of the area it may leave falls out of the stage.
void ftPokeTrainerWanderingModule::preprocessFixPosition(ftPokeTrainer* trainer, soModuleAccesser* acc) {
    switch (m_state) {
    case 1: {
        Vec3f pos = acc->getPostureModule().getPos();
        soGroundUtil::DeadAreaCheckResult area = soGroundUtil::checkDeadArea(&pos, 0.0f, 0.0f);
        s32 count = acc->getWorkManageModule().getInt(0x10000044);
        if (area != soGroundUtil::Dead_Area_Check_Result_None) {
            acc->getWorkManageModule().setInt(count + 1, 0x10000044);
        } else {
            acc->getWorkManageModule().setInt(0, 0x10000044);
        }
        if (m_flags & 1) {
            if (acc->getSituationModule().getKind() != Situation_Outfield && area != soGroundUtil::Dead_Area_Check_Result_None) {
                bool fall = true;
                if ((m_flags & 2) && (area == soGroundUtil::Dead_Area_Check_Result_Outside_Left ||
                                      area == soGroundUtil::Dead_Area_Check_Result_Outside_Right)) {
                    fall = false;
                }
                if ((m_flags & 4) && (area == soGroundUtil::Dead_Area_Check_Result_Outside_Up ||
                                      area == soGroundUtil::Dead_Area_Check_Result_Outside_Down)) {
                    fall = false;
                }
                if (fall == true && count > acc->getWorkManageModule().getInt(0x10000044)) {
                    acc->getSituationModule().setKind(Situation_Outfield, false);
                    acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
                }
            }
        }
        break;
    }
    case 2: {
        s32 count = acc->getWorkManageModule().getInt(0x10000044);
        if (!acc->getCameraModule().isClipIn(false)) {
            acc->getWorkManageModule().setInt(count + 1, 0x10000044);
        } else {
            acc->getWorkManageModule().setInt(0, 0x10000044);
        }
        break;
    }
    }
}

// Adventure stages: warps the trainer to the nearest unused point ahead that is just off camera. True when it warped.
bool ftPokeTrainerWanderingModule::checkWarpAdv(ftPokeTrainer* trainer, soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    Vec3f target(acc->getWorkManageModule().getFloat(0x11000013), acc->getWorkManageModule().getFloat(0x11000014), 0.0f);
    float lr = acc->getWorkManageModule().getFloat(0x11000015);
    float unusedDistance = 3.4028235e+38f; // MATCH-ONLY: nobody reads it, but the original's literal pool has the value here
    Vec2f point;
    for (s32 i = m_visitedPoints.size() - 1; i > 0; i--) {
        Stage* const& stage = static_cast<Stage*>(g_Stage);
        stage->getPokeTrainerPointData(&point, m_visitedPoints.at(i));
        Vec2f diff;
        point.sub(&Vec2f(target), &diff);
        if (diff.lengthSq() > 250000.0f) {
            m_visitedPoints.erase(i);
        }
    }
    s32 num = m_candidatePoints.size();
    for (s32 i = 0; i < num; i++) {
        bool usable = true;
        s32 numVisited = m_visitedPoints.size();
        for (s32 j = 0; j < numVisited; j++) {
            if (m_visitedPoints.at(j) == m_candidatePoints.at(i)) {
                usable = false;
                break;
            }
        }
        if (usable == true) {
            Stage* const& stage = static_cast<Stage*>(g_Stage);
            stage->getPokeTrainerPointData(&point, m_candidatePoints.at(i));
            Vec3f pointPos(point, 0.0f);
            if (lr * (point.m_x - target.m_x) < 0.0f) {
                usable = false;
            } else {
                AiClBlock* goal;
                if (g_aiMgr->get_under_floor(&pointPos, &goal, NULL, -1, -9999.9f, 0.0f, 0.0f) == true) {
                    AiClBlock* block = m_targetBlock;
                    s32 numBlocks = 0;
                    float distance = 0.0f;
                    float x = target.m_x;
                    do {
                        AiClBlock* next = g_aiMgr->get_via_blk(block, (int)goal, x, NULL, 0, 0, 50.0f, 150.0f, 0.25f);
                        if (next == NULL || next == block) {
                            break;
                        }
                        Vec2f center = (block->m_min + block->m_max) * 0.5f;
                        Vec2f nextCenter = (next->m_min + next->m_max) * 0.5f;
                        Vec2f diff = nextCenter - center;
                        distance += diff.length();
                        numBlocks++;
                        x = nextCenter.m_x;
                        block = next;
                    } while (numBlocks < 3);
                    if (numBlocks == 3 || distance > 300.0f) {
                        usable = false;
                    }
                }
            }
        }
        if (usable == true && !trainer->isExistAdvFollowEffect()) {
            gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
            gfCamera::ClipSphere sphere;
            sphere.center.set(point.m_x, point.m_y, pos.m_z);
            sphere.radius = 40.0f;
            if (!camera->isClipIn(&sphere)) {
                sphere.radius = 80.0f;
                if (camera->isClipIn(&sphere) == true) {
                    Vec3f warpPos(point.m_x, point.m_y, pos.m_z);
                    Vec3f groundPos(warpPos);
                    groundPos.m_y += 1.0f;
                    acc->getGroundModule().relocate(groundPos.xy(), 0);
                    groundPos.m_y -= 500.0f;
                    acc->getPostureModule().setPos(&groundPos);
                    acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
                    acc->getGroundModule().update(1);
                    acc->getGroundModule().setTestCollStopStatus(true, 0);
                    acc->getGroundModule().test(0);
                    Vec3f correctPos = acc->getGroundModule().getCorrectPos(0);
                    acc->getPostureModule().setPos(&correctPos);
                    if (acc->getGroundModule().isTouch(8, 0) == true) {
                        acc->getSituationModule().setKind(Situation_Ground, false);
                        acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground_Cliff_Stop, 0);
                        switch (acc->getStatusModule().getStatusKind()) {
                        case 0x117:
                        case 0x123:
                        case 0x124:
                            break;
                        default: {
                            acc->getWorkManageModule().setInt(120, 0x10000045);
                            acc->getStatusModule().changeStatusRequest(0x119, acc);
                            acc->getVisibilityModule().setWhole(false);
                            trainer->reqAdvFollowEffect(Vec3f(pos.m_x, pos.m_y, 0.0f).xy());
                            break;
                        }
                        }
                        if (m_visitedPoints.isFull() == true) {
                            m_visitedPoints.pop();
                        }
                        m_visitedPoints.unshift(m_candidatePoints.at(i));
                        return true;
                    }
                    acc->getSituationModule().setKind(Situation_Air, false);
                    acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
                    acc->getStatusModule().changeStatusRequest(0x11b, acc);
                }
            }
        }
    }
    return false;
}

// HYPOTHESIS: an inline of the original (its two positions take the last stack slots, after the caller's own locals):
// the walking range is the stage's trainer line at the position index.
static inline void setStageRange(ftPokeTrainerWanderingModule* module, soModuleAccesser* acc) {
    Vec3f left;
    Vec3f right;
    g_Stage->getPokeTrainerPos(&left, &right, module->m_posIndex);
    module->setupGroundDivision(acc, left.m_x, right.m_x, 0.0f);
}

// The trainer's walk for the frame: state 1 keeps it on its stage position (or on the line of positions, or above the
// stage when it fell out), state 2 follows the partner and falls back to the stage after 120 frames in a dead area.
void ftPokeTrainerWanderingModule::processFixPosition(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc) {
    switch (m_state) {
    case 1:
        acc->getWorkManageModule().onFlag(0x12000040);
        if (acc->getWorkManageModule().isFlag(0x1200003e) == true) {
            setupTargetInfo(trainer, partner, acc);
        }
        if (g_Stage != NULL) {
            setStageRange(this, acc);
        }
        if (m_flags & 8) {
            Vec3f pos;
            g_Stage->getPokeTrainerPos(&pos, &pos, m_slot);
            acc->getPostureModule().setPos(&pos);
            Vec3f target(acc->getWorkManageModule().getFloat(0x11000013), acc->getWorkManageModule().getFloat(0x11000014), 0.0f);
            float dz = __fabs(target.m_z - pos.m_z);
            if (dz < 200.0f) {
                float dy = __fabs(target.m_y - pos.m_y);
                if (dy < 200.0f) {
                    acc->getWorkManageModule().offFlag(0x1200003f);
                    break;
                }
            }
            // The original reads the flag here and drops the result.
            acc->getWorkManageModule().isFlag(0x1200003f);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else if (acc->getSituationModule().getKind() == Situation_Outfield) {
            Vec3f upper = getTargetUpperPos(acc);
            acc->getPostureModule().setPos(&upper);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else {
            acc->getWorkManageModule().offFlag(0x1200003f);
        }
        break;
    case 2:
        setupLocationAdventure(trainer, partner, acc);
        if (acc->getSituationModule().getKind() == Situation_Outfield) {
            Vec3f upper = getTargetUpperPos(acc);
            acc->getPostureModule().setPos(&upper);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else {
            if (acc->getWorkManageModule().getInt(0x10000044) > 120) {
                if (!acc->getWorkManageModule().isFlag(0x12000040)) {
                    checkWarpAdv(trainer, acc);
                }
            }
            acc->getWorkManageModule().offFlag(0x1200003f);
        }
        break;
    }
}

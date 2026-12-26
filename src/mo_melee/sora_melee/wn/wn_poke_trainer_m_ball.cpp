#define SO_EVENT_UNIT_NULL_OUTLINE_DTOR
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS // BYTES: updateNodeSRT's ball and particle offsets take four fresh registers
#define WN_POKE_TRAINER_M_BALL_UNIT // gates the Mario fireball size checks in wn/mario/wn_mario_fireball.h
#define FT_POKETRAINER_MOTION_DTOR // the Poke Ball keeps its own out-of-line motion builder teardown (wn_module_accesser_builder.h)
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // BYTES: the interpreters' presenters keep the looked-up list in a local, as in the Mario fireball
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: _calcOrbit subtracts through direct calls with the results declared first
#define MT_VEC3F_MUL_INLINE // BYTES: the rebirth curve expands operator*
#define MT_VEC3F_SCALE_FRESH_REGS 2 // BYTES: _calcOrbit's direct scales allocate the products before the loads
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS // BYTES: operator* in updateRebirth keeps the plain fresh-register order
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the sums of both curves take fresh registers
#define MT_VEC3F_ADD_CONST // _calcOrbit adds to a const start point
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)

#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/poke/wn_poke_trainer_m_ball.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <memory.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <mt/mt_prng.h>
#include <mt/mt_spline.h>
#include <mt/mt_trig.h>
#include <math.h>
#include <ft/poke/ft_poke_trainer_pos_event.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnPokeTrainerMBall::wnPokeTrainerMBall(s32 articleId, const wnArticleBuildInfo& info, const wnPokeTrainerMBallData* data) :
    wnWeaponBuilder<wnPokeTrainerMBallModuleAccesserBuildConfig>(
        "PokeTrainerMBall", articleId, info,
        wnModuleAccesserBuildData(16, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, (s32)data->m_extra, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

inline wnPokeTrainerMBallParamAccesser::~wnPokeTrainerMBallParamAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeTrainerMBallModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnPokeTrainerMBall::shoot(Vec3f pos, Vec3f startPos, Vec3f secondPos, Vec3f secondStartPos, bool isSecond, bool unk6, float scale) {
    soModuleAccesser* acc = m_moduleAccesser;
    int state = acc->getWorkManageModule().getInt(0x10000005);
    int status;
    if (state == 0) {
        status = 1;
    } else if (state == 1) {
        status = 3;
    } else if (state == 2) {
        status = 4;
    } else if (state == 3) {
        status = 7;
    }
    BallInfo info;
    info.unk0 = startPos;
    info.unk18 = startPos;
    info.unkc = pos;
    info.unk24.m_x = 0.0f;
    info.unk24.m_y = 0.0f;
    info.unk24.m_z = 0.0f;
    info.unk30 = 0xC;
    info.unk34 = 0xA;
    info.unk38 = 0.0f;
    m_ballInfos.push(info);
    if (isSecond == true) {
        info.unk0 = secondStartPos;
        info.unk18 = secondStartPos;
        info.unkc = secondPos;
        info.unk24.m_x = 0.0f;
        info.unk24.m_y = 0.0f;
        info.unk24.m_z = 0.0f;
        info.unk30 = 5;
        info.unk34 = 3;
        info.unk38 = 0.0f;
        m_ballInfos.push(info);
        acc->getVisibilityModule().setStatusDefault(0, 1, true);
    } else {
        acc->getVisibilityModule().setStatusDefault(0, 0, true);
        acc->getCameraModule().setWhole(true);
    }
    acc->getWorkManageModule().setFlag(unk6, 0x12000003);
    if (state == 2) {
        Vec3f start(pos.m_x, 100.0f + pos.m_y, 0.0f);
        acc->getPostureModule().initPos(&start);
        int effectHandle = acc->getEffectModule().req(static_cast<EfID>(0x62), &start, &Vec3f(0.0f, 0.0f, 0.0f), scale, 0x20, -1);
        acc->getWorkManageModule().setInt(effectHandle, 0x10000009);
        acc->getSituationModule().setKind(static_cast<SituationKind>(5), false);
        acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
        acc->getWorkManageModule().onFlag(0x12000005);
    } else if (acc->getSituationModule().getKind() != Situation_Ground) {
        acc->getPostureModule().initPos(&pos);
        if (acc->getGroundModule().attachGround(0) == true) {
            acc->getSituationModule().setKind(Situation_Ground, false);
            acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground_Cliff_Stop, 0);
        } else {
            acc->getSituationModule().setKind(Situation_Air, false);
            acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        }
    }
    acc->getStatusModule().changeStatusForce(status, acc);
    updateInfo();
    updateInfoFixPosition();
    updateNodeSRT();
    acc->getWorkManageModule().incInt(0x10000006);
}

void wnPokeTrainerMBall::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                 soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// The position at `t` on a curve from start to end that rises by `height`.
Vec3f _calcOrbit(float height, const Vec3f* start, const Vec3f* end, float offsetX, float rate1, float rate2, float t) {
    // MATCH-ONLY: the two inner points are start + (end - start) * rate; written with the vector primitives because operator-
    // does not take a const left operand, and with one declaration in this order for the stack slots.
    Vec3f pos, step1, diff1, step2, diff2;
    Vec3f points[4] = {
        *start,
        *start + (Vec3fSub(&diff1, end, start), Vec3fScale(&step1, &diff1, rate1), step1),
        *start + (Vec3fSub(&diff2, end, start), Vec3fScale(&step2, &diff2, rate2), step2),
        *end,
    };
    if (end->m_y < start->m_y) {
        points[1].m_y = start->m_y + 0.25f * height;
        points[2].m_y = end->m_y + 0.25f * ((start->m_y + height) - end->m_y);
    } else {
        points[1].m_y = start->m_y + 0.5f * height;
        points[2].m_y = end->m_y + 0.5f * ((start->m_y + height) - end->m_y);
    }
    points[1].m_x = start->m_x + offsetX;
    points[2].m_x = end->m_x + offsetX;
    mtBezierCurve(t, points, &pos);
    Vec3f result = pos; // MATCH-ONLY: a second copy, the original does not build the curve point in the return slot
    return result;
}

void wnPokeTrainerMBall::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    Weapon::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true && acc->getStopModule().isStop() == 0) {
        updateInfo();
    }
}

void wnPokeTrainerMBall::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == true && acc->getStopModule().isStop() == 0) {
        if (acc->getWorkManageModule().getInt(0x10000005) == 2) {
            updateRebirth();
        }
        updateInfoFixPosition();
    }
    Weapon::processFixPosition();
}

void wnPokeTrainerMBall::activate(int founderTaskId, int linkTaskId, u32 resourceId, int state, bool unk5, Vec3f* __restrict pos) { // MATCH-ONLY: __restrict
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *pos, 1.0f, -1, 0, 2, 0x80, 0, 0, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    desc.unk44 = 0x40;
    Weapon::activate(&desc);
    soModuleAccesser* acc = m_moduleAccesser;
    if (state != 2) {
        if (acc->getGroundModule().attachGround(0) == true) {
            acc->getSituationModule().setKind(Situation_Ground, false);
            acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground_Cliff_Stop, 0);
        } else {
            acc->getSituationModule().setKind(Situation_Air, false);
            acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        }
    }
    acc->getWorkManageModule().setInt(state, 0x10000005);
    acc->getStatusModule().changeStatusForce(0, acc);
    acc->getWorkManageModule().setFlag(unk5, 0x12000003);
    m_ballInfos.clear();
    m_particleInfos.clear();
    acc->getWorkManageModule().onFlag(0x12000000);
    if (static_cast<u32>(linkTaskId) != 0xFFFFFFFF && acc->getLinkModule().link(5, linkTaskId) == true) {
        u8 playerNo;
        u8 pri;
        u8 advPri;
        acc->getLinkModule().getLinkParentCameraInfo(5, &playerNo, &pri, &advPri);
        acc->getLinkModule().unlink(5);
        acc->getCameraModule().setPri(pri, -1);
        acc->getCameraModule().setAdvPri(advPri, -1);
        acc->getCameraModule().setPlayerNo(playerNo, 0);
    }
    acc->getCameraModule().setWhole(false);
    updateNodeSRT();
}

void wnPokeTrainerMBall::onDeactivate() {
    soModuleAccesser* acc = m_moduleAccesser;
    int effectHandle = acc->getWorkManageModule().getInt(0x10000009);
    if (effectHandle != 0) {
        acc->getEffectModule().remove(effectHandle);
        acc->getWorkManageModule().setInt(0, 0x10000009);
    }
}

// MATCH-ONLY: `(0, m_ballInfos.at(i))` in this function and the next two delays the element's address like an accessor would.
void wnPokeTrainerMBall::updateRebirth() {
    soModuleAccesser* acc = m_moduleAccesser;
    Vec3f pos = acc->getPostureModule().getPos();
    if (m_ballInfos.size() > 0) {
        int frame = acc->getWorkManageModule().getInt(0x10000008) + 1;
        if (frame > 60) {
            frame = 60;
        }
        acc->getWorkManageModule().setInt(frame, 0x10000008);
        Vec3f end((0, m_ballInfos.at(0)).unkc.m_x, (0, m_ballInfos.at(0)).unkc.m_y, 0.0f);
        Vec3f points[4] = { pos, pos + (end - pos) * 0.68f, pos + (end - pos) * 0.95f, end };
        mtBezierCurve((float)frame / 60.0f, points, &pos);
    } else {
        ftPokeTrainerPosEvent event(0x459, Vec3f(0.0f, 0.0f, 0.0f));
        acc->getLinkModule().sendEventParents(3, event);
        if (event._0x4 == true) {
            pos = event.m_pos;
        }
    }
    acc->getPostureModule().setPos(&pos);
    int effectHandle = acc->getWorkManageModule().getInt(0x10000009);
    if (effectHandle != 0) {
        acc->getEffectModule().setPos(effectHandle, &pos);
    }
}

void wnPokeTrainerMBall::updateInfo() {
    soModuleAccesser* acc = m_moduleAccesser;
    for (int i = m_ballInfos.size() - 1; i >= 0; i--) {
        (0, m_ballInfos.at(i)).unk24.m_x += soValueAccesser::getConstantFloat(acc, 0xFA2, 0);
        (0, m_ballInfos.at(i)).unk24.m_y += soValueAccesser::getConstantFloat(acc, 0xFA3, 0);
        (0, m_ballInfos.at(i)).unk24.m_z += soValueAccesser::getConstantFloat(acc, 0xFA4, 0);
        int frame = acc->getWorkManageModule().getInt(0x10000006);
        int length = acc->getWorkManageModule().getInt(0x10000007);
        if (frame < length) {
            float rate = (float)frame / (float)length;
            float result = soValueAccesser::getConstantFloat(acc, 0xFA5, 0);
            if (rate < result) {
                result = 0.5f * sinf(mtConvDegToRad(180.0f * rate));
            } else {
                float end = soValueAccesser::getConstantFloat(acc, 0xFA6, 0);
                if (rate < end) {
                    float a = 0.5f * sinf(mtConvDegToRad(180.0f * result));
                    float b = 1.0f + 0.5f * sinf(mtConvDegToRad(270.0f + 180.0f * (end - 0.5f)));
                    result = a + (b - a) * ((rate - result) / (end - result));
                } else {
                    result = 1.0f + 0.5f * sinf(mtConvDegToRad(270.0f + 180.0f * (rate - 0.5f)));
                }
            }
            (0, m_ballInfos.at(i)).unk38 = result;
        } else {
            m_ballInfos.erase(i);
            acc->getEffectModule().killKind(0x1D0005, true, true);
        }
    }
    for (int i = m_particleInfos.size() - 1; i >= 0; i--) {
        int frame = (0, m_particleInfos.at(i)).unk28;
        int length = soValueAccesser::getConstantInt(acc, 0x5DC6, 0);
        if (frame + 1 < length) {
            (0, m_particleInfos.at(i)).unk28 = frame + 1;
            (0, m_particleInfos.at(i)).unk3c = (float)(frame + 1) / (float)length;
        } else {
            acc->getEffectModule().remove((0, m_particleInfos.at(i)).unk30);
            m_particleInfos.erase(i);
            if (m_particleInfos.size() == 0) {
                acc->getWorkManageModule().offFlag(0x12000004);
            }
        }
    }
}

void wnPokeTrainerMBall::updateInfoFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    for (int i = 0; i < m_ballInfos.size(); i++) {
        Vec3f pos = acc->getPostureModule().getPos();
        (0, m_ballInfos.at(i)).unk18 = _calcOrbit(soValueAccesser::getConstantFloat(acc, 0xFA1, 0), &(0, m_ballInfos.at(i)).unk0, &pos, 0.0f, 0.33f,
                                             0.66f, (0, m_ballInfos.at(i)).unk38);
    }
    for (int i = 0; i < m_particleInfos.size(); i++) {
        ftPokeTrainerPosEvent event((0, m_particleInfos.at(i)).unk34, Vec3f(0.0f, 0.0f, 0.0f));
        acc->getLinkModule().sendEventParents(3, event);
        (0, m_particleInfos.at(i)).unkc = _calcOrbit(soValueAccesser::getConstantFloat(acc, 0xFA8, 0), &(0, m_particleInfos.at(i)).unk0, &event.m_pos,
                                                (0, m_particleInfos.at(i)).unk24, 0.2f, 0.8f, (0, m_particleInfos.at(i)).unk3c);
        (0, m_particleInfos.at(i)).unk18.m_x = -(57.29578f * atan2f((0, m_particleInfos.at(i)).unkc.m_y - (0, m_particleInfos.at(i)).unkc.m_y,
                                                                 (0, m_particleInfos.at(i)).unkc.m_z - (0, m_particleInfos.at(i)).unkc.m_z));
        (0, m_particleInfos.at(i)).unk18.m_z = -(57.29578f * atan2f((0, m_particleInfos.at(i)).unkc.m_x - (0, m_particleInfos.at(i)).unkc.m_x,
                                                                 (0, m_particleInfos.at(i)).unkc.m_y - (0, m_particleInfos.at(i)).unkc.m_y));
    }
}

void wnPokeTrainerMBall::updateNodeSRT() {
    soModuleAccesser* acc = m_moduleAccesser;
    Vec3f pos = acc->getPostureModule().getPos();
    Vec3f rot = acc->getPostureModule().getRot(0);
    float scale = acc->getPostureModule().getScale();
    Vec3f scaleVec(scale, scale, scale);
    acc->getModelModule().setNodeSRT(0, &scaleVec, &rot, &pos);
    float ballScale = soValueAccesser::getConstantFloat(acc, 0xFA0, 0);
    Vec3f ballScaleVec(ballScale, ballScale, ballScale);
    acc->getModelModule().setNodeScale(0xE, &ballScaleVec);
    acc->getModelModule().setNodeScale(0x10, &ballScaleVec);
    Vec3f lrRot(0.0f, acc->getPostureModule().getRotYLr(), 0.0f);
    acc->getModelModule().setNodeRotate(0xA, &lrRot);
    for (int i = 0; i < m_ballInfos.size(); i++) {
        Vec3f translate = m_ballInfos.at(i).unk18 - pos;
        u32 translateNode = m_ballInfos.at(i).unk34;
        acc->getModelModule().setNodeTranslate(translateNode, &translate);
        BallInfo& rotateInfo = m_ballInfos.at(i);
        u32 rotateNode = m_ballInfos.at(i).unk30;
        acc->getModelModule().setNodeRotate(rotateNode, &rotateInfo.unk24);
    }
    for (int i = 0; i < m_particleInfos.size(); i++) {
        Vec3f translate = m_particleInfos.at(i).unkc - pos;
        u32 translateNode = m_particleInfos.at(i).unk38;
        acc->getModelModule().setNodeTranslate(translateNode, &translate);
        ParticleInfo& rotateInfo = m_particleInfos.at(i);
        u32 rotateNode = m_particleInfos.at(i).unk38;
        acc->getModelModule().setNodeRotate(rotateNode, &rotateInfo.unk18);
    }
}

void wnPokeTrainerMBall::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    if (unk4 == 3) {
        switch (eventInfo->m_eventKind) {
        case 0x838:
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
            return;
        case 0x839: {
            ftPokeTrainerPosEvent* posEvent = static_cast<ftPokeTrainerPosEvent*>(eventInfo);
            // HYPOTHESIS: the names; the events that ask the trainer for the position of the first or the second Pokemon.
            enum LinkEventKind { LinkEvent_First = 0x456, LinkEvent_Second = 0x457 }; // MATCH-ONLY: an enum keeps the branch
            ParticleInfo info;
            info.unk28 = 0;
            info.unk0 = posEvent->m_pos;
            info.unkc = posEvent->m_pos;
            info.unk18.m_x = 0.0f;
            info.unk18.m_y = 0.0f;
            info.unk18.m_z = 0.0f;
            info.unk24 = (randf() - 0.5f) * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA7, 0);
            info.unk38 = (m_particleInfos.size() == 0) + 1;
            info.unk30 = m_moduleAccesser->getEffectModule().reqFollow(static_cast<EfID>(0x1D0006), info.unk38, &Vec3f(0.0f, 0.0f, 0.0f),
                                                                       &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, false, 0x20, 0, -1);
            info.unk2c = m_particleInfos.size() == 0;
            info.unk34 = m_particleInfos.size() == 0 ? LinkEvent_Second : LinkEvent_First;
            info.unk3c = 0.0f;
            m_particleInfos.push(info);
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000004);
            return;
        }
        case 0x83A:
            m_moduleAccesser->getWorkManageModule().offFlag(0x12000005);
            return;
        }
    }
    Weapon::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

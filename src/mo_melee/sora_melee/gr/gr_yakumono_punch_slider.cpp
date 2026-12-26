// BYTES: the opt-in declarations this unit needs: setAttackSize takes the attack index and the size; the path mode, the model
// index and the trigger flags are plain bytes; the ykData and ykDataGroup members are cleared inline; soDamage has a destructor.
#define GR_YAKUMONO_UNIT
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8
#define ST_TRIGGER_DATA_BYTE_VIEW
#define YK_STAGE_INLINE
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define SO_DAMAGE_USER_DTOR
#include <gr/gr_yakumono_punch_slider.h>
#include <memory.h>
#include <snd/snd_system.h>
#include <st/st_trigger.h>
#include <types.h>
#include <yk/yk_normal.h>

grYakumonoPunchSlider::grYakumonoPunchSlider(const char* taskName) : grYakumono(taskName) {
    m_sliderMotionPath = NULL;
    m_280 = 0;
    m_sliderData = NULL;
    m_unk180 = -1;
    m_unk184 = -1;
    m_unk168 = Vec3f(0.0f, 0.0f, 0.0f);
    m_unk174 = Vec3f(0.1f, 0.1f, 0.1f);
    m_transparencySettings = 0x14;
}

grYakumonoPunchSlider::~grYakumonoPunchSlider() { }

void grYakumonoPunchSlider::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    updateMove(deltaFrame);
    switch (m_280) {
    case 0:
        enableHit(0, 0);
        m_280 = 1;
        break;
    case 2:
        if (m_sliderMotionPath->isMoveEnd() == true) {
            m_280 = 3;
            if (m_unk180 >= 0) {
                g_sndSystem->stopSE(static_cast<s32>(m_unk180), 0);
                m_unk180 = -1;
            }
            if (m_sliderData->m_sliderPathData.m_pathMode != grGimmickMotionPathData::Path_Loop) {
                g_sndSystem->playSE(static_cast<SndID>(0x226B), -1, 0, 0, -1);
            }
        } else {
            float scale = 0.3f + m_sliderMotionPath->m_frameSpeed / 5.0f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            m_unk168.m_z += 10.0f;
            m_unk174 = Vec3f(scale, scale, scale);
            setAttackSize(0, m_sliderData->m_attackData.m_size * scale);
        }
        break;
    case 3:
        if (m_unk174.m_x > 0.2f) {
            m_unk168.m_z += 10.0f;
            m_unk174.m_x -= 0.05f;
            if (m_unk174.m_x < 0.5f) {
                m_unk174.m_x = 0.1f;
                m_yakumono->clearAttack(0);
                setMaterialAlpha("PunGrow", 0);
                grYakumono::setTeamYakumono(0x10, -1);
            }
            m_unk174.m_z = m_unk174.m_x;
            m_unk174.m_y = m_unk174.m_x;
        } else if (m_sliderMotionPath->isReturnEnd() == true) {
            m_280 = 0;
            m_sliderData->m_triggerData.m_flags &= ~1;
            g_stTriggerMng->setTriggerFlag(&m_sliderData->m_triggerData);
            if (m_unk184 >= 0) {
                g_sndSystem->stopSE(static_cast<s32>(m_unk184), 0);
                m_unk184 = -1;
            }
        }
        if ((int)m_sliderMotionPath->m_state == 3 && m_unk184 == -1) {
            m_unk184 = g_sndSystem->playSE(static_cast<SndID>(0x226C), -1, 0, 0, -1);
        }
        break;
    }
    if ((int)m_calcWorldCallBack.m_numNodeCallbackData >= 2) {
        m_calcWorldCallBack.m_nodeCallbackDatas[m_292].m_rot = m_unk168;
        m_calcWorldCallBack.m_nodeCallbackDatas[m_292].m_scale = m_unk174;
    }
    grGimmick::updateCallback(0);
}

void grYakumonoPunchSlider::updateMove(float deltaFrame) {
    Vec3f pos;
    pos = m_sliderMotionPath->getPos();
    Vec3f rot;
    rot = m_sliderMotionPath->getRot();
    setPos(&pos);
    setRot(&rot);
}

void grYakumonoPunchSlider::createMotionPath() {
    m_sliderMotionPath = grGimmickMotionPath::create(m_sliderData->m_sliderPathData.m_mdlIndex, "path_locator", "grGimmickMotionPath");
    m_sliderMotionPath->setGimmickData(&m_sliderData->m_sliderPathData);
    gfTask* child = m_sliderMotionPath;
    child->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = child;
    } else {
        gfTask* task = m_attachedTask;
        while (task->m_nextTask != NULL) {
            task = task->m_nextTask;
        }
        task->m_nextTask = child;
    }
}

void grYakumonoPunchSlider::startup(gfArchive* archive, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(archive, 0x108, layerType);
    m_sliderData = static_cast<grGimmickPunchSliderData*>(m_gimmickData);
    m_ballNodeIndex = static_cast<u16>(Ground::getNodeIndex(0, m_sliderData->m_ballNodeName));
    m_polyGlowNodeIndex = getNodeIndex(0, "PolyGlowBlue");
    setCulcCallback(archive);
    createMotionPath();
    m_sliderMotionPath->unk168 = m_sliderData->m_152;
    m_sliderMotionPath->unk16C = m_sliderData->m_156;
    m_sliderMotionPath->unk170 = m_sliderData->m_160;
    m_sliderMotionPath->m_endThreshold = m_sliderData->m_164;
    m_sliderMotionPath->startup(archive, 0, gfSceneRoot::Layer_Ground);

    m_hitData.m_startOffsetPos.m_x = m_sliderData->m_hitData.m_startOffsetPos.m_x;
    m_hitData.m_startOffsetPos.m_y = m_sliderData->m_hitData.m_startOffsetPos.m_y;
    m_hitData.m_startOffsetPos.m_z = m_sliderData->m_hitData.m_startOffsetPos.m_z;
    m_hitData.m_endOffsetPos.m_x = m_sliderData->m_hitData.m_endOffsetPos.m_x;
    m_hitData.m_endOffsetPos.m_y = m_sliderData->m_hitData.m_endOffsetPos.m_y;
    m_hitData.m_endOffsetPos.m_z = m_sliderData->m_hitData.m_endOffsetPos.m_z;
    m_hitData.m_size = m_sliderData->m_hitData.m_size;
    m_hitData.m_nodeIndex = m_ballNodeIndex;
    m_hitData.m_part = 0;
    m_hitData.m_height = soCollisionHitData::Height_Low;
    m_hitData.m_0x1c_3 = 0;
    m_hitData.m_shapeType = static_cast<s8>(m_sliderData->m_hitData.m_nodeIndex) != 0;
    m_hitDataSet.m_elements = &m_hitData;
    m_hitDataSet.m_size = 1;
    m_ykDataGroup.m_hitDataSimpleSet = NULL;
    m_ykDataGroup.m_hitDataSet = &m_hitDataSet;
    m_ykDataGroup.m_hitGroupIndex = 0;
    m_ykData.m_dataGroupNum = 1;
    m_ykData.m_dataGroups = &m_ykDataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = &m_ykData;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    setMaterialAlpha("PunGrow", 0);
}

void grYakumonoPunchSlider::setCulcCallback(gfArchive* archive) {
    m_292 = 1;
    if (m_polyGlowNodeIndex != 0) {
        makeCalcuCallback(2, Heaps::StageInstance);
        m_calcWorldCallBack.m_nodeCallbackDatas[m_292].m_nodeIndex = m_polyGlowNodeIndex;
        m_calcWorldCallBack.m_nodeCallbackDatas[m_292].m_flags = 6;
    } else {
        makeCalcuCallback(1, Heaps::StageInstance);
    }
    setCalcuCallbackRoot(3);
}

void grYakumonoPunchSlider::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (grYakumono::isEnableAttackPersonAttacked((u32)damage, (u32)attackerInfo, (u32)&m_sliderData->m_hitData)) {
        float power = damage->m_damageAdd;
        m_yakumono->getDamage();
        grYakumono::setTeamYakumono(damage->m_collisionLog.m_teamNo, -1);
        grYakumono::setTeamYakumonoOwnerId(attackerInfo->m_indirectTaskId);
        if (m_280 == 1) {
            if (power < 5.0f) {
                power = 5.0f;
            }
            m_sliderData->m_triggerData.m_flags |= 1;
            g_stTriggerMng->setTriggerFlag(&m_sliderData->m_triggerData);
            m_unk180 = g_sndSystem->playSE(static_cast<SndID>(0x226A), -1, 0, 0, -1);
            m_sliderMotionPath->startMove();
            m_sliderMotionPath->setFrameUpdate(0.5f * (m_sliderData->m_sliderPathData.m_motionRatio * power));
            u32 nodeIndex = m_polyGlowNodeIndex;
            AttackDetails details;
            details.m_targetCategory = 0x3FF;
            details.m_unk1 = 0;
            details.m_lrCheck = soCollisionAttackData::Lr_Check_Pos;
            details.m_hitStopFrame = 1.0f;
            details.m_targetSituationODD = true;
            grYakumono::setAttackGimmick(0, 0, nodeIndex, &m_sliderData->m_attackData, &details);
            setMaterialAlpha("PunGrow", 0xFF);
            disableHit(0, 0);
            m_280 = 2;
        }
    }
}

void grYakumonoPunchSlider::onInflict(const soCollisionLog* collisionLog, u32 unk2, float power) {
    switch (m_280) {
    case 2:
    case 3:
        float frame = m_sliderMotionPath->m_frameSpeed;
        m_sliderMotionPath->setFrameUpdate(m_sliderData->m_148 * frame);
        g_sndSystem->playSE(static_cast<SndID>(0x2269), -1, 0, 0, -1);
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_269ADC {
extern "C" {
void* __dt__18ykDamageModuleImplFv(void*, int);
void __dt__8soDamageFv(void*, int);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dt__24soCollisionHitModuleImplFv(void*, short);
void __dt__19soCollisionHitGroupFv(void*, int);
void __dt__16soCollisionGroupFv(void*, int);
void __dt__18soCollisionHitPartFv(void*, int);
void __dt__27soCollisionAttackModuleImplFv(void*, short);
void __dt__21soCollisionAttackPartFv(void*, int);
void __dt__8YakumonoFv(void*, int);
void __dl__FPv(void*);
}

extern "C" void* fn_27_269ADC(char* self, int flag) {
    if (self) {
        if (self + 0x6C0) {
            __dt__18ykDamageModuleImplFv(self + 0x76C, -1);
            if (self + 0x6C0 && self + 0x6C0) {
                __destroy_arr(self + 0x6CC, __dt__8soDamageFv, 0xA0, 1);
            }
        }
        if (self + 0x51C) {
            __dt__24soCollisionHitModuleImplFv(self + 0x658, -1);
            if (self + 0x614) {
                __destroy_arr(self + 0x620, __dt__19soCollisionHitGroupFv, 0x38, 1);
            }
            if (self + 0x590) {
                __destroy_arr(self + 0x59C, __dt__16soCollisionGroupFv, 0x78, 1);
            }
            if (self + 0x51C) {
                __destroy_arr(self + 0x528, __dt__18soCollisionHitPartFv, 0x68, 1);
            }
        }
        if (self + 0x358) {
            __dt__27soCollisionAttackModuleImplFv(self + 0x47C, -1);
            if (self + 0x3F4) {
                __destroy_arr(self + 0x400, __dt__16soCollisionGroupFv, 0x78, 1);
            }
            if (self + 0x358) {
                __destroy_arr(self + 0x364, __dt__21soCollisionAttackPartFv, 0x90, 1);
            }
        }
        __dt__8YakumonoFv(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_269C38 {
extern "C" void fn_27_269ADC(void*);

extern "C" void fn_27_269C38(void* self) {
    fn_27_269ADC(static_cast<u8*>(self) - 0x40);
}
}


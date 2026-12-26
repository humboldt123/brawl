#define YK_DATA_INLINE_CTOR // the ykAreaData constructor is inline in this REL
#define ST_STAGE_OUT_EFFECT_INIT_FLAG // the callers pass a flag (see stage.h)
#include <gf/gf_task.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adv.h>
#include <ef/ef_screen.h>
#include <st/st_area_manager.h>
#include <st/st_trigger.h>
#include <st/stage.h>
#include <snd/snd_system.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_door.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

// The height a door in the air (variant 1) adds to the entry position.
static float sEntryHeight = 6.5f;
// HYPOTHESIS: the index of the first effect production, as in grAdventureMotionGround.
static u32 sEffectProductionIndex = 4;

grAdventureDoor* grAdventureDoor::create(s16 mdlIndex, u32 jumpData, const char* taskName) {
    grAdventureDoor* door = new (Heaps::StageInstance) grAdventureDoor(taskName);
    door->setJumpData(jumpData);
    if (door != NULL) {
        door->setMdlIndex(mdlIndex);
    }
    return door;
}

void grAdventureDoor::setJumpData(u32 jumpData) {
    unk164Data = jumpData;
}

grAdventureDoor::grAdventureDoor(const char* taskName)
    : grYakumono(taskName), unk150State(0), unk154(0.0f), unk158(0.0f), unk15C(50.0f), m_data(NULL), unk164Data(0),
      m_areaKind(Gimmick::Area_Door) { }

grAdventureDoor::~grAdventureDoor() { }

void grAdventureDoor::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickDoorData*>(m_gimmickData);
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    if (m_data->m_variant == 1) {
        m_areaKind = Gimmick::Area_Door_Air;
    }
    if (m_data->m_variant == 2) {
        m_areaKind = Gimmick::Area_Door_Auto;
    }
    if (m_data->m_variant == 3) {
        m_areaKind = Gimmick::Area_Block;
    }
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(7);
    if (m_data->m_variant != 3) {
        m_calcWorldCallBack.m_nodeCallbackDatas->m_scale = Vec3f(1.1f, 1.1f, 1.0f);
    }
    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = gfArea::Stage_Group_Gimmick_Normal;
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 0;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos.m_x = m_data->m_areaOffset.m_x;
    m_areaData.m_offsetPos.m_y = m_data->m_areaOffset.m_y;
    m_areaData.m_range.m_x = m_data->m_areaRange.m_x;
    m_areaData.m_range.m_y = m_data->m_areaRange.m_y;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, false);
    grGimmickMotionPathInfo motionPathInfo = { data, &m_data->m_motionPathData, false, true, NULL, NULL, NULL, NULL, NULL, NULL };
    createAttachMotionPath(&motionPathInfo, &m_data->m_motionTrigger, "path_locator");
    g_stTriggerMng->createTrigger(m_areaKind, -1)->setObserveYakumono(m_yakumono);
    Vec3f pos(m_data->m_pos.m_x, m_data->m_pos.m_y, 0.0f);
    setPos(&pos);
    pos = Vec3f(0.0f, 0.0f, 0.0f);
    setRot(&pos);
    SimpleEffectData effect;
    createSimpleEffectData(&effect, 0x103001D, "effect_locator");
    createEffectVisibleProductionForExcel(&effect, &sEffectProductionIndex, m_visibleProductions);
    createIsValidTrigger(&m_data->m_validTrigger);
    if (m_data->m_doorType == 5) {
        createEffectWork(1);
        setBlockEffect(this, 0, 0x103000C);
        unk15C = 100.0f;
    }
}

void grAdventureDoor::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
        if (m_data->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
}

void grAdventureDoor::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    switch (unk150State) {
    case 0:
        unk154 = 0.0f;
        break;
    case 1:
        if (unk154 > unk15C) {
            unk150State = 2;
        }
        if (m_data->m_doorType != 5) {
            cmAdventureController* camera = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
            if (camera != NULL && camera->unk9 == 0) {
                float distance;
                camera->unkE8 = Vec2f(0.0f, 0.0f);
                distance = camera->unkDC;
                camera->unkDC = distance - 1.0f;
            }
        }
        unk154 += deltaFrame;
        break;
    case 2:
        lbl_40_bss_15C->requestStepJump(unk164Data);
        disableArea();
        unk150State = 0;
        break;
    }
    grGimmick::updateCallback(0);
}

void grAdventureDoor::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    int eventKind = eventInfo->m_kind;
    if (getPlayerNumber(taskId) == 0) {
        if (m_data->m_variant == 3) {
            if (eventKind == Gimmick::Event_Boot) {
                lbl_40_bss_15C->requestStepJump(unk164Data);
            }
        } else {
            // BYTES: the original tests the open ends of a one-event range before the switch on that event.
            if (eventKind <= 16 || eventKind >= 18) {
                return;
            }
            switch (eventKind) {
            case Gimmick::Door_Event_In: {
                soGimmickDoorEventArgs* args = static_cast<soGimmickDoorEventArgs*>(eventInfo);
                Vec3f pos = getPos();
                args->m_pos.m_x = pos.m_x;
                args->m_pos.m_y = pos.m_y;
                args->m_pos.m_z = pos.m_z;
                if (m_data->m_doorType == 5) {
                    args->m_noInto = true;
                } else {
                    args->m_noInto = false;
                }
                if (m_data->m_variant == 1) {
                    args->m_pos.m_y += sEntryHeight;
                }
                if (m_gimmickMotionPath != NULL) {
                    m_gimmickMotionPath->setFrameUpdate(0.0f);
                }
                openTheDoor();
                lbl_40_bss_15C->notifyEntryDoor();
                stAreaManager::getInstance()->eraseAll();
                g_stTriggerMng->createTrigger(Gimmick::Area_Door, &m_data->m_openTrigger);
                g_stTriggerMng->setTriggerFlag(&m_data->m_openTrigger);
                m_motionRatio = 1.0f;
                if (m_data->m_doorType != 1 && m_data->m_doorType != 7) {
                    float frames = unk15C;
                    u32 black = 0x000000FF;
                    g_efScreen->requestFill(frames, 7, 0, reinterpret_cast<GXColor*>(&black));
                } else {
                    float frames = unk15C;
                    u32 white = 0xFFFFFFFF;
                    g_efScreen->requestFill(frames, 7, 0, reinterpret_cast<GXColor*>(&white));
                }
                if (g_Stage != NULL) {
                    g_Stage->setStageOutEffectInit(1);
                }
                unk150State = 1;
                break;
            }
            }
        }
    }
}

void grAdventureDoor::openTheDoor() {
    u32 hasAnimation = m_modelAnims[0]->m_resFile.GetResAnmChrNumEntries() != 0;
    if (hasAnimation == 1) {
        grGimmick::changeNodeAnim(0, 0);
    }
    if (m_data->unk37 != 0) {
        EachDoorTypeEffect();
    }
}

void grAdventureDoor::EachDoorTypeEffect() {
    if (m_data->unk37 != 0) {
        if (m_data->m_openSeId > 0) {
            g_sndSystem->playSE(static_cast<SndID>(m_data->m_openSeId), -1, 0, 0, -1);
        } else {
            switch (m_data->m_doorType) {
            case 0:
                g_sndSystem->playSE(static_cast<SndID>(0x2262), -1, 0, 0, -1);
                break;
            case 1:
                g_sndSystem->playSE(static_cast<SndID>(0x2289), -1, 0, 0, -1);
                break;
            case 2:
                g_sndSystem->playSE(static_cast<SndID>(0x228A), -1, 0, 0, -1);
                break;
            case 3:
                g_sndSystem->playSE(static_cast<SndID>(0x228B), -1, 0, 0, -1);
                break;
            case 4:
                g_sndSystem->playSE(static_cast<SndID>(0x228C), -1, 0, 0, -1);
                break;
            }
        }
    }
    switch (m_data->m_doorType) {
    case 5:
        startGimmickEffect(0);
        break;
    }
}

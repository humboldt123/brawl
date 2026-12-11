#define ST_STAGE_OUT_EFFECT_INIT_FLAG // the callers pass a flag (see stage.h)
#include <ef/ef_screen.h>
#include <st/st_area_manager.h>
#include <st/st_trigger.h>
#include <st/stage.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adv.h>
#include <snd/snd_system.h>
#include <sora_adv_stage/gr_adventure_door.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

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
        if (m_data->unk44 != 5) {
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

// TODO(match): drafted from the assembly, 139 of 144 instructions; the original has a range test (kind > 16, kind < 18) in
// front of the compare with 17 that a plain switch does not emit, and loads unk15C (the fill frame count) before the fill
// colour is set up. The behaviour follows the original: a door entered by a fighter (event 17) reports its position, raises
// the open-door request, resets the area manager, creates the door trigger and fades the screen.
void grAdventureDoor::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    int eventKind = eventInfo->m_kind;
    if (getPlayerNumber(taskId) == 0) {
        if (m_data->m_variant == 3) {
            if (eventKind == Gimmick::Event_Boot) {
                lbl_40_bss_15C->requestStepJump(unk164Data);
            }
        } else {
            switch (eventKind) {
            case Gimmick::Door_Event_In: {
                soGimmickDoorEventArgs* args = static_cast<soGimmickDoorEventArgs*>(eventInfo);
                Vec3f pos = getPos();
                args->m_pos.m_x = pos.m_x;
                args->m_pos.m_y = pos.m_y;
                args->m_pos.m_z = pos.m_z;
                if (m_data->unk44 == 5) {
                    args->m_noInto = true;
                } else {
                    args->m_noInto = false;
                }
                if (m_data->m_variant == 1) {
                    static float sEntryHeight = 6.5f;
                    args->m_pos.m_y += sEntryHeight;
                }
                if (m_gimmickMotionPath != NULL) {
                    m_gimmickMotionPath->setFrameUpdate(0.0f);
                }
                openTheDoor();
                lbl_40_bss_15C->notifyEntryDoor();
                stAreaManager::getInstance()->eraseAll();
                g_stTriggerMng->createTrigger(Gimmick::Area_Door, reinterpret_cast<stTriggerData*>(&m_data->unk38[8]));
                g_stTriggerMng->setTriggerFlag(reinterpret_cast<stTriggerData*>(&m_data->unk38[8]));
                m_motionRatio = 1.0f;
                if (m_data->unk44 != 1 && m_data->unk44 != 7) {
                    u32 black = 0xFF;
                    g_efScreen->requestFill(unk15C, 7, 0, reinterpret_cast<GXColor*>(&black));
                } else {
                    u32 white = 0xFFFFFFFF;
                    g_efScreen->requestFill(unk15C, 7, 0, reinterpret_cast<GXColor*>(&white));
                }
                if (g_Stage != NULL) {
                    g_Stage->setStageOutEffectInit(1);
                }
                unk150State = 1;
                break;
            }
            default:
                break;
            }
        }
    }
}

grAdventureDoor::grAdventureDoor(const char* taskName) : grYakumono(taskName) {
    unk150State = 0;
    unk154 = 0.0f;
    unk158 = 0.0f;
    unk15C = 50.0f;
    m_data = NULL;
    unk164Data = 0;
    unk168 = 40;
    unk194 = 0;
    unk198 = 0;
}

grAdventureDoor* grAdventureDoor::create(s16 mdlIndex, u32 jumpData, const char* taskName) {
    grAdventureDoor* door = new (Heaps::StageInstance) grAdventureDoor(taskName);
    door->setJumpData(jumpData);
    if (door != NULL) {
        door->setMdlIndex(mdlIndex);
    }
    return door;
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
        if (m_data->unk48 > 0) {
            g_sndSystem->playSE(static_cast<SndID>(m_data->unk48), -1, 0, 0, -1);
        } else {
            switch (m_data->unk44) {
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
    switch (m_data->unk44) {
    case 5:
        startGimmickEffect(0);
        break;
    }
}

grAdventureDoor::~grAdventureDoor() { }

void grAdventureDoor::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
        if (m_data->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
}

// TODO: clean up, give variables real names
namespace jj_24D80 {
extern "C" void setJumpData__15grAdventureDoorFUl(void* self, u32 value) {
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x164) = value;
}
}


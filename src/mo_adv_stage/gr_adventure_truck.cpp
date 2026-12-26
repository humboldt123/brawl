#define GR_ADVENTURE_TRUCK_IMPL
#define YK_DATA_INLINE_CTOR
#include <ft/ft_manager.h>
#include <gr/gr_gimmick_motion_path.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_truck.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

grAdventureTruck* grAdventureTruck::create(s16 mdlIndex, const char* taskName) {
    grAdventureTruck* ground = new (Heaps::StageInstance) grAdventureTruck(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureTruck::~grAdventureTruck() { }

// BYTES: the "effect_locator" node name. The original's inline set-up helper keeps it in a weak @STRING group that the
// linker shares between the stage units (this one reads the copy that sits in gr_adventure_block_mng's .data); naming
// the shared string here gives the same relocation without a second copy in this unit.
extern "C" const char lbl_40_data_4BF0[];

// The sound and effect slot set-ups that the melee gimmicks share (an id of 0 or less leaves the slot unused).
static inline void setSoundEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data,
                                      Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (data->m_id > 0) {
        gimmick->m_soundEffects[index].m_id = data->m_id;
        gimmick->m_soundEffects[index].m_repeatFrame = data->m_repeatFrame;
        gimmick->m_soundEffects[index].m_nodeIndex = (u32)data->m_nodeIndex;
        gimmick->m_soundEffects[index].m_endFrame = data->m_endFrame;
        gimmick->m_soundEffects[index].m_generatorIndex = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

static inline void setEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data,
                                      Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, lbl_40_data_4BF0);
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

static inline void setDefaultSoundEffect(grGimmick* gimmick, u32 index, int soundId, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    gimmick->m_soundEffects[index].m_id = soundId;
    gimmick->m_soundEffects[index].m_repeatFrame = 0;
    gimmick->m_soundEffects[index].m_nodeIndex = 0;
    gimmick->m_soundEffects[index].m_endFrame = 0;
    gimmick->m_soundEffects[index].m_offsetPos = offset;
}

void grAdventureTruck::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickTruckData*>(m_gimmickData);
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(2, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    unk160 = Vec3f(-120.0f, 0.0f, 0.0f);
    u32 nodeIndex = 0;
    if (getNodeIndex(&nodeIndex, 0, "FutaR")) {
        m_calcWorldCallBack.m_nodeCallbackDatas[1].m_nodeIndex = nodeIndex;
    }
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_flags = 2;
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_rot = unk160;

    grGimmickMotionPathInfo motionPathInfo = { NULL, NULL, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = data;
    motionPathInfo.m_motionPathData = &m_data->m_motionPathData;
    createAttachMotionPath(&motionPathInfo, NULL, "path_locator");
    m_gimmickMotionPath->clearFrame();

    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = gfArea::Stage_Group_Gimmick_Normal;
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 0;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos = m_data->m_areaOffset;
    m_areaData.m_range = m_data->m_areaRange;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, true);
    stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_Truck, -1);
    trigger->setObserveYakumono(m_yakumono);
    g_gfSceneRoot->remove(m_sceneModels[1]);
    createIsValidTrigger(&m_data->m_validTrigger);
    startupSoundEffect();
    createEffectWork(6);
    setEffectInfo(this, 0, &m_data->m_effects[0]);
    setEffectInfo(this, 1, &m_data->m_effects[1]);
    setEffectInfo(this, 2, &m_data->m_effects[2]);
    setEffectInfo(this, 3, &m_data->m_effects[3]);
    setEffectInfo(this, 4, &m_data->m_effects[4], Vec2f(5.0f, 5.0f), 1.0f);
    setEffectInfo(this, 5, &m_data->m_crashEffect);
    m_pathRot = m_gimmickMotionPath->getRot();
    m_pathPos = m_gimmickMotionPath->getPos();
}

void grAdventureTruck::startupSoundEffect() {
    createSoundWork(11, 1);
    setDefaultSoundEffect(this, 0, snd_se_ADVstage_common_TOROKKO_CLOSE);
    grAdventureMotionGroundSEData sound;
    memset(&sound, 0, sizeof(sound));
    for (u32 i = 0; i < 4; i++) {
        if (m_data->m_effects[i].m_id > 0) {
            sound.m_repeatFrame = m_data->m_effects[i].m_repeatFrame;
            sound.m_endFrame = m_data->m_effects[i].m_endFrame;
            if (i >= 1) {
                sound.m_id = snd_se_ADVstage_common_TOROKKO_JUMP;
                sound.m_endFrame = 0;
                setSoundEffectInfo(this, i + 4, &sound);
                sound.m_repeatFrame += 30;
                sound.m_endFrame = m_data->m_effects[i].m_endFrame - 30;
            }
            sound.m_id = snd_se_ADVstage_common_TOROKKO_MOVE;
            setSoundEffectInfo(this, i + 1, &sound);
        }
    }
    setDefaultSoundEffect(this, 9, snd_se_ADVstage_common_TOROKKO_FIRE);
    if (m_data->m_crashEffect.m_id > 0) {
        setDefaultSoundEffect(this, 8, snd_se_ADVstage_common_TOROKKO_CRASH);
    }
    setSoundEffectInfo(this, 10, &m_data->m_sound);
}

void grAdventureTruck::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
        if (m_data->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
}

void grAdventureTruck::setVisibilityByClipping(u32 visible) {
    if (m_resFile.ptr()) {
        Ground::setVisibilityByClipping(visible, unk154);
        m_isVisibleByClipping = visible;
    }
}

void grAdventureTruck::setVisibilityAttachedEffect(u32 visible) {
    if (visible == 1) {
        addSceneRoot(m_sceneModels[unk154], 0);
    } else {
        g_gfSceneRoot->remove(m_sceneModels[unk154]);
    }
    setVisibility(visible);
}

void grAdventureTruck::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (unk170) {
        unk160.m_x -= 20.0f;
    } else {
        unk160.m_x += 20.0f;
    }
    if (unk160.m_x < -120.0f) {
        if (unk1C0) {
            startGimmickSE(0);
            unk170 = 0;
        }
        unk160.m_x = -120.0f;
    }
    if (unk160.m_x > 0.0f) {
        unk160.m_x = 0.0f;
    }
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_rot = unk160;
    if (unk158 == 3) {
        disableAttack(0);
        unk154 = 1;
        g_gfSceneRoot->remove(m_sceneModels[0]);
        m_calcWorldCallBack.m_nodeCallbackDatas[1].m_flags = 0;
        g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, m_sceneModels[1]);
        startGimmickSE(8);
        startGimmickEffect(5);
        unk158 = 4;
    }
    grGimmick::updateCallback(unk154);
}

void grAdventureTruck::startTruck() {
    m_gimmickMotionPath->startMove();
    changeNodeAnim(0, 0);
    m_modelAnims[0]->setUpdateRate(m_data->m_motionPathData.m_motionRatio);
    Fighter* fighter = g_ftManager->getFighter(g_ftManager->getEntryId(0), -1);
    if (fighter != NULL) {
        int team = soExternalValueAccesser::getTeamNo(fighter);
        u32 owner = soExternalValueAccesser::getTeamOwnerId(fighter);
        grYakumono::setTeamYakumono(team, owner);
    }
    u32 nodeIndex = 0;
    getNodeIndex(&nodeIndex, 0, "FrontPosition");
    grYakumono::setAttackGimmick(0, 0, nodeIndex, &m_data->unk1EC, NULL);
    startGimmickSE(1);
    startGimmickSE(2);
    startGimmickSE(3);
    startGimmickSE(4);
    startGimmickSE(5);
    startGimmickSE(6);
    startGimmickSE(7);
    startGimmickSE(10);
    startGimmickEffect(0);
    startGimmickEffect(1);
    startGimmickEffect(2);
    startGimmickEffect(3);
    startGimmickEffect(4);
    g_stTriggerMng->setTriggerFlag(&m_data->unk270);
}

inline soGimmickTruckEventArgs_Pos::soGimmickTruckEventArgs_Pos(grGimmick* truck)
    : soGimmickTruckEventArgs(Gimmick::Truck_Event_Pos, 0, Vec3f(0, 0, 0)) {
    m_pos = truck->getPos();
    m_pos.m_y += 4.0f;
}

void grAdventureTruck::processFixPosition() {
    float deltaFrame = g_stGameFrame.m_frameDelta;
    switch (unk158) {
    case 1: {
        soGimmickTruckEventArgs_Pos event(this);
        m_yakumono->presentEventGimmick(&event, -1);
        if (unk15C > 30.0f) {
            startTruck();
            unk158 = 2;
            unk15C = 0.0f;
            soGimmickTruckEventArgs_StartRun start;
            m_yakumono->presentEventGimmick(&start, -1);
            stTriggerMng* triggerMng = g_stTriggerMng;
            triggerMng->changeGimmickKindfromAreaID(m_yakumono->getAreaID(0), Gimmick::Area_Truck_Running);
        }
        break;
    }
    case 2: {
        soGimmickTruckEventArgs_Pos event(this);
        m_yakumono->presentEventGimmick(&event, -1);
        m_pathPos = m_gimmickMotionPath->getPos();
        if (m_gimmickMotionPath->isMoveEnd()) {
            soGimmickTruckEventArgs_Crash crash;
            m_yakumono->presentEventGimmick(&crash, -1);
            m_gimmickMotionPath->setFrameUpdate(0.0f);
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);

            // BYTES: the adventure record is 0x5C bytes. The crash copies its 23 words,
            // then replaces the offset with a word-wise copy of the zero vector.
            struct AttackData {
                u32 words[23];
            };
            union {
                AttackData params;
                grGimmick::AttackData data;

                void operator=(const AttackData& source) {
                    params = source;
                    union {
                        Vec3f pos;
                        u32 values[3];
                    } offset;
                    offset.pos.m_x = 0.0f;
                    offset.pos.m_y = 0.0f;
                    offset.pos.m_z = 0.0f;
                    params.words[1] = offset.values[0];
                    params.words[2] = offset.values[1];
                    params.words[3] = offset.values[2];
                }
            } attack;
            // Damage 1.0, radius 15.0, angle 90. Keep the packed flags in their original words.
            static AttackData defaultAttack = {
                { 0x3F800000, 0, 0, 0, 0x41700000, 90, 20, 0, 100, 0, 0, 0x101, 100,
                  0, 0, 0, 0, 0, 0, 0x01000000, 0, 0, 0 }
            };
            attack = defaultAttack;
            grYakumono::setTeamYakumono(0x10, -1);
            grYakumono::setAttackGimmick(0, 0, 0, &attack.data, NULL);
            stopGimmickSE(1);
            stopGimmickSE(2);
            stopGimmickSE(3);
            stopGimmickSE(4);
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
            unk158 = 3;
        }
        break;
    }
    case 4:
        break;
    }
    unk15C += deltaFrame;
}

void grAdventureTruck::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    s8 player = getPlayerNumber(taskId);
    if (kind == Gimmick::Event_Exit) {
        if (player == 0) {
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
        }
        return;
    }
    if (kind <= 0x1B || kind >= 0x22) {
        return;
    }
    switch (kind) {
        case Gimmick::Truck_Event_In:
            if (unk158 == 0) {
                Vec3f pos = getPos();
                unk170 = 0;
                unk158 = 1;
                unk15C = 0.0f;
                if (player == 0) {
                    lbl_40_bss_15C->setFighterPos(1, &pos);
                }
                startGimmickSE(0);
                lbl_40_bss_15C->setCameraAdvCameraOffset(&m_data->unk274);
                static_cast<soGimmickTruckEventArgs*>(eventInfo)->m_pos = pos;
            }
            unk1C0++;
            break;
        case Gimmick::Truck_Event_Ride:
            break;
        case Gimmick::Truck_Event_Exit:
            lbl_40_bss_15C->stopCameraAdvCameraOffset();
            unk170 = 1;
            unk1C0--;
            break;
    }
}

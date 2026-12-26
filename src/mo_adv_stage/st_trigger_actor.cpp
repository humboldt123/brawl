#define ST_ADVENTURE2_IMPL
#define ST_TRIGGER_CB_OWN_WORD
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <ft/ft_manager.h>
#include <ad/ad_keep_manager.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <ef/ef_screen_handle.h>
#include <em/em_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_camera.h>
#include <gf/gf_scene.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gm/gm_global_record.h>
#include <gr/gr_gimmick_motion_path.h>
#include <if/if_adv_gauge.h>
#include <if/if_adv_mngr.h>
#include <if/if_player.h>
#include <it/it_manager.h>
#include <it/item.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <sc/sc_melee.h>
#include <snd/snd_system.h>
#include <so/so_array.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/gr_adventure_move4_ground.h>
#include <sora_adv_stage/gr_adventure_notify_gimmick_trigger_status.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure_info_mediation.h>
#include <sora_adv_stage/st_trigger_actor.h>
#include <sr/sr_common.h>
#include <st/operator/st_operator_fighter_rebirth.h>
#include <st/st_scn_obj_call_back.h>
#include <st/st_trigger.h>
#include <st/stage.h>
#include <string.h>
#include <types.h>

static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);

// BYTES: the id tables follow the two sheet kinds in .bss and in __sinit.
#include <sora_adv_stage/gr_adventure_gimmick_id.h>

extern emManager* g_emManager;
// HYPOTHESIS: the stage instance of the adventure mode (an unnamed .bss word of the module).
extern stAdventure2* lbl_40_bss_15C;
// HYPOTHESIS: the frames the step jump of the last stage has waited for the fighter to come back.
extern int lbl_40_bss_400;
// stTrigger member in sora_melee whose name is not known: it makes the trigger observe the given trigger.
extern "C" void fn_27_234660(stTrigger* trigger, stTrigger* target);
extern "C" cmQuake* fn_8009D2DC();

// HYPOTHESIS: a character kind to slot table (44 kinds; 0x23 for kinds outside it), the same as st_adventure2.cpp's.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

void stActTriggerStepJump::userProc() {
    unk14 = 1;
    unk18 = 0.0f;
}

void stActTriggerStepJump::updateBegin() {
    if (unk14 == 0) {
        return;
    }
    if (g_GameGlobal->m_advData->unk605 == 3) {
        return;
    }
    switch (unk14) {
    case 1:
        if (unk18 >= unk10->m_delay) {
            if (g_GameGlobal->m_advData->m_itemGenKind == 0x8010500) {
                scMelee* melee = dynamic_cast<scMelee*>(gfSceneManager::getInstance()->searchScene("scMelee"));
                if (static_cast<stOperatorFighterRebirth*>(melee->m_operatorFighterRebirths[0])->m_state) {
                    lbl_40_bss_400++;
                    if (lbl_40_bss_400 > 600) {
                        lbl_40_bss_400 = 0;
                    } else {
                        return;
                    }
                } else {
                    lbl_40_bss_400 = 0;
                }
            } else {
                lbl_40_bss_400 = 0;
            }
            if (g_GameGlobal->m_advData->m_flags.m_unk0 == 1) {
                g_ftManager->setFighterOperationStatusAll(0);
                unk1C = 30.0f;
                g_sndSystem->playSE(static_cast<SndID>(0x21), 0x10000, 0, 0, -1);
            } else {
                unk1C = 60.0f;
            }
            float frame = unk1C;
            GXColor color = { 0, 0, 0, 0xFF };
            g_efScreen->requestFill(frame, 7, 0, &color);
            unk14 = 2;
            unk18 = 0.0f;
            if (stAdventureInfoMediation::getInstance() != NULL) {
                stAdventureInfoMediation::getInstance()->notifyStepJump();
            }
            if (g_Stage != NULL) {
                g_Stage->setStageOutEffectInit(1);
            }
        }
        break;
    case 2:
        if (unk18 >= unk1C) {
            unkC->requestStepJump(unk10->m_jumpData);
            unk14 = 3;
            unk18 = 0.0f;
            if (g_GameGlobal->m_advData->m_flags.m_unk0 == 1) {
                gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0), false);
                gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(10), false);
                gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(12), false);
            }
        }
        break;
    }
    float frame = unk18;
    float delta = g_stGameFrame.m_frameDelta;
    unk18 = frame + delta;
}

stActTriggerScrollLockOn::stActTriggerScrollLockOn(stAdventure2* stage, grGimmickLockZone* data, bool isCameraLock) :
    stActTriggerKind(0x15), m_stage(stage), m_data(data), m_isLocked(0), m_isCameraLock(isCameraLock), m_unlockTrigger(NULL) {
    u8 kind = data->m_unlockKind;
    if (kind == 0) {
        m_unlockTrigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x15), -1);
    } else if (kind == 1) {
        m_unlockTrigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x15), -1);
    } else {
        m_unlockTrigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x15), &data->m_unlockTrigger);
    }
    m_unlockCB = new (Heaps::StageInstance) stActTriggerScrollLockOff(m_stage, m_data);
    m_unlockTrigger->setValidEdgeCallback(m_unlockCB);
}

void stActTriggerScrollLockOn::userProc() {
    m_isLocked = 1;
    if (g_emManager != NULL) {
        emManager::getInstance()->removeEnemyAll();
    }
    if (!m_isCameraLock) {
        m_stage->changeCamearaMeleeMode(m_data->m_cameraIndex);
    } else {
        m_stage->changeAdvCamearaMeleeMode(m_data->m_cameraIndex);
    }
    m_stage->helperStarWarp(false);
    if (m_data->m_resetParamPattern) {
        g_ftManager->setParamPattern(0);
    }
    stTrigger* trigger = g_stTriggerMng->getAdvTriggerFromID(&m_data->m_observeTrigger);
    if (trigger != NULL) {
        trigger->setObserveFlag(true);
    }
    g_stTriggerMng->eraseActTrigger(this);
    if (m_data->m_unlockKind == 0) {
        m_unlockTrigger->setFrameTrigger(m_data->m_unlockFrame);
    } else if (m_data->m_unlockKind == 1) {
        fn_27_234660(m_unlockTrigger, trigger);
    }
    if (m_data->m_playSE) {
        g_sndSystem->playSE(static_cast<SndID>(0x227B), -1, 0, 0, -1);
    }
    m_unlockCB->m_state = 0;
    m_stage->notifyScrollLockStart();
}

stActTriggerScrollLockOff::stActTriggerScrollLockOff(stAdventure2* stage, grGimmickLockZone* data) :
    stActTriggerKind(0x15), m_stage(stage), m_data(data), m_frame(0.0f), m_state(11), m_step(0), m_isStarted(0),
    m_isEnd(0), m_fillHandle(-1) {
    GXColor color0 = { 0xFF, 0xFF, 0xFF, 0x50 };
    m_colors[0] = color0;
    GXColor color1 = { 0x5A, 0x0A, 0x50, 0xA0 };
    m_colors[1] = color1;
    GXColor color2 = { 0xA0, 0x8C, 0x46, 0x28 };
    m_colors[2] = color2;
    GXColor color3 = { 0xFF, 0xFF, 0xFF, 0x1E };
    m_colors[3] = color3;
    GXColor color4 = { 0xFF, 0xFF, 0xFF, 0x78 };
    m_colors[4] = color4;
    m_frames[0] = 8.0f;
    m_frames[1] = 20.0f;
    m_frames[2] = 120.0f;
    m_frames[3] = 10.0f;
    m_frames[4] = 8.0f;
    // HYPOTHESIS: an area that the original stores and never reads.
    Rect2D range;
    range.m_left = -20.0f;
    range.m_right = 20.0f;
    range.m_up = 0.0f;
    range.m_down = -20.0f;
}

stActTriggerScrollLockOff::~stActTriggerScrollLockOff() { }

void stActTriggerScrollLockOff::userProc() {
    if (m_data->m_playSE) {
        g_sndSystem->playSE(static_cast<SndID>(0x227C), -1, 0, 0, -1);
        m_state = 3;
        m_step = 3;
        m_frame = 0.0f;
        m_isStarted = 0;
    } else {
        m_state = 9;
    }
    m_isEnd = 1;
    lbl_40_bss_15C->unResistCameraSubjectOnPositionCenter();
}

// The fill handle is passed to efScreen as a one-byte aggregate (a pointer to a copy).
struct stActTriggerFillHandle {
    s8 value;
};
extern "C" void requestFill__8efScreenF14efScreenHandlefP8_GXColor(efScreen*, stActTriggerFillHandle, GXColor*, float);
extern "C" void cancelFill__8efScreenFP14efScreenHandlef(efScreen*, stActTriggerFillHandle, float);

void stActTriggerScrollLockOff::updateEnd() {
    if (m_data->m_playSE) {
        switch (m_state) {
        case 0:
            if (!m_isStarted && !m_stage->m_unk1B8) {
                u8 step = m_step;
                float frames = m_frames[step];
                GXColor color = m_colors[step];
                m_fillHandle = static_cast<u32>(g_efScreen->requestFill(frames, 7, 0, &color)) >> 24;
                m_isStarted = 1;
            }
            if (m_frame > 10.0f) {
                m_step++;
                m_state++;
                m_frame = 0.0f;
                m_isStarted = 0;
            }
            break;

        case 1:
        case 8:
            if (!m_isStarted && !m_stage->m_unk1B8) {
                if (m_fillScreenHandle.isValid()) {
                    u8 step = m_step;
                    float frames = m_frames[step];
                    stActTriggerFillHandle handle = { m_fillHandle };
                    GXColor color = m_colors[step];
                    requestFill__8efScreenF14efScreenHandlefP8_GXColor(g_efScreen, handle, &color, frames);
                } else {
                    u8 step = m_step;
                    float frames = m_frames[step];
                    GXColor color = m_colors[step];
                    m_fillHandle = static_cast<u32>(g_efScreen->requestFill(frames, 7, 0, &color)) >> 24;
                }
                m_isStarted = 1;
            }
            if (m_frame > m_frames[m_step]) {
                m_step++;
                m_state++;
                m_frame = 0.0f;
                m_isStarted = 0;
            }
            break;

        case 2:
            if (!m_isStarted && !m_stage->m_unk1B8) {
                u8 step = m_step;
                float frames = m_frames[step];
                stActTriggerFillHandle handle = { m_fillHandle };
                GXColor color = m_colors[step];
                requestFill__8efScreenF14efScreenHandlefP8_GXColor(g_efScreen, handle, &color, frames);
                m_isStarted = 1;
            }
            break;

        case 4:
        case 6:
            if (!m_isStarted && !m_stage->m_unk1B8) {
                if (m_fillScreenHandle.isValid()) {
                    stActTriggerFillHandle handle = { m_fillHandle };
                    cancelFill__8efScreenFP14efScreenHandlef(g_efScreen, handle, 1.0f);
                    m_fillHandle = -1;
                }
                m_isStarted = 1;
            }
            if (m_frame > m_frames[m_step]) {
                u8 state = m_state + 1;
                m_isStarted = 0;
                m_state = state;
                m_frame = 0.0f;
            }
            break;

        case 3:
        case 5:
            if (!m_isStarted && !m_stage->m_unk1B8) {
                if (m_fillScreenHandle.isValid()) {
                    stActTriggerFillHandle handle = { m_fillHandle };
                    GXColor color = m_colors[m_step];
                    requestFill__8efScreenF14efScreenHandlefP8_GXColor(g_efScreen, handle, &color, 1.0f);
                } else {
                    GXColor color = m_colors[m_step];
                    m_fillHandle = static_cast<u32>(g_efScreen->requestFill(1.0f, 7, 0, &color)) >> 24;
                }
                m_isStarted = 1;
            }
            if (m_frame > m_frames[m_step]) {
                u8 state = m_state + 1;
                m_isStarted = 0;
                m_state = state;
                m_frame = 0.0f;
            }
            break;

        case 7: {
            u8 step = m_step + 1;
            m_state++;
            m_step = step;
            m_frame = 0.0f;
            m_isStarted = 0;
            break;
        }

        case 9: {
            if (!m_stage->m_unk1B8) {
                stActTriggerFillHandle handle = { m_fillHandle };
                cancelFill__8efScreenFP14efScreenHandlef(g_efScreen, handle, 60.0f);
                m_fillHandle = -1;
            }
            u8 state = m_state + 1;
            m_isStarted = 0;
            m_state = state;
            m_frame = 0.0f;
            break;
        }
        }
    }

    if (m_isEnd) {
        m_stage->changeCamearaAdventureMode();
        g_ftManager->setParamPattern(1);
        stTrigger* trigger = g_stTriggerMng->getAdvTriggerFromID(&m_data->m_endTrigger);
        if (trigger != NULL) {
            trigger->setObserveFlag(true);
        }
        m_stage->notifyScrollLockEnd();
        m_isEnd = 0;
    }

    float frame = m_frame;
    float delta = g_stGameFrame.m_frameDelta;
    m_frame = frame + delta;
}

void stActTriggerForceScrollOn::userProc() {
    if (m_stage->m_unk52C == 2) {
        return;
    }
    if (m_state != 0) {
        return;
    }
    m_state = 1;
    m_frame = 0.0f;
}

void stActTriggerForceScrollOn::updateBegin() {
    Vec3f pos;
    if (m_state == 1) {
        float delta = g_stGameFrame.m_frameDelta;
        m_frame += delta;
        if (m_frame > m_data->m_delay) {
            m_state = 2;
            m_stage->changeCameraForceTargetMode(false);
            m_path->startMove();
            if (m_rebirthPath) {
                m_rebirthPath->startMove();
                pos = m_rebirthPath->getPos();
                m_stage->setRebirthPosForForceScroll(&pos);
            }
        }
    }
    if (m_state == 2) {
        pos = m_path->getPos();
        m_stage->setCameraAdvCameraTarget(&pos);
        if (m_rebirthPath) {
            pos = m_rebirthPath->getPos();
            m_stage->setRebirthPosForForceScroll(&pos);
        }
        if (m_path->isMoveEnd()) {
            m_state = 3;
        }
    }
}

void stActTriggerForceScrollOn::updateEnd() {
    if (m_state != 3) {
        return;
    }
    g_stTriggerMng->setTriggerFlag(&m_data->m_endTrigger);
    m_stage->changeCamearaAdventureMode();
    g_stTriggerMng->eraseActTrigger(this);
    m_state = 4;
}

void stActTriggerCameraDemo::userProc() {
    if (m_stage->m_unk52C == 2) {
        return;
    }
    if (m_state != 0) {
        return;
    }
    m_state = 1;
    m_frame = 0.0f;
}

void stActTriggerCameraDemo::updateBegin() {
    if (m_state == 1) {
        float delta = g_stGameFrame.m_frameDelta;
        float frame = m_frame + delta;
        m_state = 2;
        m_frame = frame;
        CameraController::getInstance()->changeInput(CameraController::Adventure);
        m_stage->changeCameraForceTargetMode(true);
        m_cameraPath->startMove();
        m_targetPath->startMove();
    }
    if (m_state == 2) {
        Vec3f target;
        Vec3f pos;
        pos = m_cameraPath->getPos();
        target = m_targetPath->getPos();
        m_stage->setDemoCameraParam(&pos, &target);
        if (m_targetPath->isMoveEnd() || m_cameraPath->isMoveEnd()) {
            m_state = 3;
        }
        g_Stage->unkE9 = false;
        g_ftManager->unk6c_80 = false;
    }
}

void stActTriggerCameraDemo::updateEnd() {
    if (m_state != 3) {
        return;
    }
    g_stTriggerMng->setTriggerFlag(&m_data->m_endTrigger);
    m_stage->changeCamearaMeleeMode(0xFF);
    g_stTriggerMng->eraseActTrigger(this);
    g_Stage->unkE9 = true;
    g_Stage->unk19E = true;
    g_ftManager->setFighterOperationStatusAll(1);
    g_ftManager->unk6c_80 = true;
}

void stActTriggerMotionPathMove4Start::userProc() {
    unkC->changePath(unk10);
}

void stActTriggerMotionPathMove4Stop::userProc() {
    unkC->stopPath(unk10);
}

stActTriggerCreateItem::stActTriggerCreateItem(grGimmickItem* data) :
    stActTriggerKind(0x3C), m_state(0), m_data(data), m_isRepeat(data->m_isRepeat != 0) {
    g_stTriggerMng->addItemCreatePointerList((stTriggerItemCreator*)this);
}

void stActTriggerCreateItem::userProc() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_getTrigger, false) == true) {
        m_state = 3;
    } else if (m_state == 0) {
        m_state = 1;
    }
}

void stActTriggerCreateItem::updateBegin() {
    bool isExist = false;
    if (m_state == 1 || m_state == 2) {
        u32 num = itManager::getInstance()->m_itemArrayList.size();
        for (int i = 0; i < num; i++) {
            BaseItem* item = itManager::getInstance()->getSafeItemFromIndex(i);
            if (item != NULL) {
                if (static_cast<u32>(m_data->m_genId) == item->m_genId) {
                    isExist = true;
                    break;
                }
            }
        }
    }
    if (m_state == 1 && isExist == false) {
        Vec3f pos(m_data->m_x, m_data->m_y, 0.0f);
        lbl_40_bss_15C->createItem(static_cast<itGenId>(m_data->m_genId), &pos);
        if (m_isRepeat == 0) {
            m_state = 2;
        } else {
            m_state = 0;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_F8E0 {
extern "C" {
extern void* g_stTriggerMng;
void setTriggerFlag__12stTriggerMngFP13stTriggerData(void*, void*);
}

extern "C" int fn_40_F8E0(char* self, unsigned int id, unsigned char* out) {
    char* p = *(char**)(self + 0x10);
    if (id == *(unsigned int*)(p + 0x8)) {
        setTriggerFlag__12stTriggerMngFP13stTriggerData(g_stTriggerMng, p + 0xc);
        char* q = *(char**)(self + 0x10);
        *(unsigned short*)out = *(unsigned short*)(q + 0xc);
        out[2] = q[0xe];
        out[3] = q[0xf];
        return 1;
    }
    return 0;
}
}

stActTriggerCreateFixedItem::stActTriggerCreateFixedItem(itGenSheetKind sheetKind, grGimmickFixedItem* data) :
    stActTriggerKind(60), m_data(data), m_sheetKind(sheetKind) { }

void stActTriggerCreateFixedItem::userProc() {
    soArrayVector<BaseItem*, 10> items;
    itManager::getInstance()->lotCreateItem(&items, m_sheetKind, m_data->m_genId, &m_data->m_pos, -1, -1, (itKind)-1);
    for (int i = 0; i < items.size(); i++) {
        items.at(i)->action(1, 1.0f);
        items.at(i)->warp(&m_data->m_pos);
        items.at(i)->setRenderPriority(m_data->m_renderPriority);
    }
}

// HYPOTHESIS: the member names; the offsets come from the constructor and the callbacks.
class stActTriggerChangeScene : public stTriggerCB {
public:
    nw4r::g3d::ResAnmScn m_anmScn;     // 0xC
    grGimmickChangeSceneData* m_data;  // 0x10
    stAmbLightParamSet* m_ambLights;   // 0x14
    stDifLightParamSet* m_difLights;   // 0x18
    stSpecLightParamSet* m_specLights; // 0x1C
    stFogParamSet* m_fogs;             // 0x20
    bool m_isValidEdge;                // 0x24
    float m_frame;                     // 0x28
    bool m_isStarted;                  // 0x2C
    stScnObjCallBack m_callBack;       // 0x30

    stActTriggerChangeScene(void* sceneData, grGimmickChangeSceneData* data, bool isValidEdge);
    virtual ~stActTriggerChangeScene();
    virtual void userProc();
    virtual void updateEnd();
};
static_assert(sizeof(stActTriggerChangeScene) == 0x54, "Class is wrong size!");

stActTriggerChangeScene::stActTriggerChangeScene(void* sceneData, grGimmickChangeSceneData* data, bool isValidEdge) :
    m_data(data), m_frame(0.0f), m_isStarted(false) {
    nw4r::g3d::ResFile file(sceneData);
    file.GetResAnmScnNumEntries();
    if (file.IsValid() && file.HasResAnmScn()) {
        m_anmScn = file.GetResAnmScn(0);
        m_anmScn.Bind();
    }
    m_callBack.initialize(&m_anmScn);
    m_ambLights = new (Heaps::StageInstance) stAmbLightParamSet[m_callBack.m_ambLightNum];
    m_difLights = new (Heaps::StageInstance) stDifLightParamSet[m_callBack.m_difLightNum];
    m_specLights = new (Heaps::StageInstance) stSpecLightParamSet[m_callBack.m_specLightNum];
    m_fogs = new (Heaps::StageInstance) stFogParamSet[m_callBack.m_fogNum];
    g_gfSceneRoot->unk40->SetScnObjCallback(NULL);
    m_isValidEdge = isValidEdge;
}

stDifLightParamSet::stDifLightParamSet() { }

stSpecLightParamSet::stSpecLightParamSet() { }

stActTriggerChangeScene::~stActTriggerChangeScene() {
    if (m_ambLights != NULL) {
        delete[] m_ambLights;
        m_ambLights = NULL;
    }
    if (m_difLights != NULL) {
        delete[] m_difLights;
        m_difLights = NULL;
    }
    if (m_specLights != NULL) {
        delete[] m_specLights;
        m_specLights = NULL;
    }
    if (m_fogs != NULL) {
        delete[] m_fogs;
        m_fogs = NULL;
    }
    g_gfSceneRoot->unk40->SetScnObjCallback(NULL);
}

void stActTriggerChangeScene::userProc() {
    if (!m_isStarted) {
        m_frame = 0.0f;
        memset(m_ambLights, 0, m_callBack.m_ambLightNum * sizeof(stAmbLightParamSet));
        memset(m_difLights, 0, m_callBack.m_difLightNum * sizeof(stDifLightParamSet));
        memset(m_specLights, 0, m_callBack.m_specLightNum * sizeof(stSpecLightParamSet));
        memset(m_fogs, 0, m_callBack.m_fogNum * sizeof(stFogParamSet));
        for (u32 i = 0; i < m_callBack.m_fogNum; ++i) {
            if (i < m_anmScn.GetResAnmFogNumEntries()) {
                GXFogType type;
                float startZ, endZ, nearZ, farZ;
                GXColor color;
                nw4r::g3d::ResAnmFog anmFog(NULL);
                anmFog = m_anmScn.GetResAnmFog(i);
                nw4r::g3d::FogAnmResult result;
                result.rgba = 0xFFFFFFFF;
                anmFog.GetAnmResult(&result, 0.0f);
                int id = anmFog.ref().refNumber;
                m_fogs[i].m_fogIndex = id;
                nw4r::g3d::Fog fog = g_gfSceneRoot->unk40->GetFog(id);
                fog.GetFog(&type, &startZ, &endZ, &nearZ, &farZ, &color);
                m_callBack.m_fogs[i].m_fogIndex = id;
                m_callBack.setFogType(i, result.type);
                m_callBack.setFogStartEnd(i, startZ, endZ);
                stFogColor fogColor = { (float)(int)color.r, (float)(int)color.g, (float)(int)color.b, (float)(int)color.a };
                m_callBack.setFogColor(i, &fogColor);
                m_fogs[i].m_type = result.type;
                m_fogs[i].m_start = (result.startz - startZ) / m_data->m_frame;
                m_fogs[i].m_end = (result.endz - endZ) / m_data->m_frame;
                m_fogs[i].m_color.m_r = (float)(result.color.r - color.r) / m_data->m_frame;
                m_fogs[i].m_color.m_g = (float)(result.color.g - color.g) / m_data->m_frame;
                m_fogs[i].m_color.m_b = (float)(result.color.b - color.b) / m_data->m_frame;
                m_fogs[i].m_color.m_a = (float)(result.color.a - color.a) / m_data->m_frame;
            }
        }
        nw4r::g3d::ScnRoot* scnRoot = g_gfSceneRoot->unk40;
        scnRoot->SetScnObjCallback(&m_callBack);
        m_callBack.SetCallBackCondition(scnRoot);
        if (m_isValidEdge == true) {
            g_sndSystem->playSE(m_data->m_onSE, -1, 0, 0, -1);
        } else {
            g_sndSystem->playSE(m_data->m_offSE, -1, 0, 0, -1);
        }
        m_isStarted = true;
    }
}

void stActTriggerChangeScene::updateEnd() {
    if (m_isStarted == true) {
        m_callBack.addFog(m_fogs);
        float frame = m_frame;
        float delta = g_stGameFrame.m_frameDelta;
        m_frame = frame + delta;
        if (m_frame >= m_data->m_frame) {
            m_isStarted = false;
        }
    }
}

void stActTriggerQuake::userProc() {
    switch (unkC->m_kind) {
    case 0:
        fn_8009D2DC()->reqQuake(cmQuake::Amplitude_S, &unkC->m_offset);
        break;
    case 1:
        fn_8009D2DC()->reqQuake(cmQuake::Amplitude_L, &unkC->m_offset);
        break;
    case 2:
        fn_8009D2DC()->reqQuake(cmQuake::Amplitude_XL, &unkC->m_offset);
        break;
    }
    g_sndSystem->playSE(unkC->m_sndId, 0, 0, 0, -1);
}

void stActTriggerEffect::userProc() {
    unk10 = true;
    unk14 = 0.0f;
}

void stActTriggerEffect::updateEnd() {
    if (unk10 != true) {
        return;
    }
    if (unk14 >= unkC->m_delay) {
        switch (unkC->m_kind) {
        case 0:
            g_ecMgr->preSet2dScene(true);
            unk18 = g_ecMgr->setEffect(unkC->m_effectId);
            g_ecMgr->preSet2dScene(false);
            unk10 = false;
            break;
        case 1: {
            Vec3f rot = unkC->m_rot * 3.1415927f / 180.0f;
            unk18 = g_ecMgr->setEffect(unkC->m_effectId, &unkC->m_pos, &rot);
            unk10 = false;
            break;
        }
        case 2: {
            gfCamera::ClipSphere sphere;
            float x, y, z;
            z = unkC->m_pos.m_z;
            y = unkC->m_pos.m_y;
            x = unkC->m_pos.m_x;
            sphere.center.m_x = x;
            sphere.center.m_y = y;
            sphere.center.m_z = z;
            sphere.radius = 20.0f;
            if (!CameraController::getInstance()->getCameraInternal()->isClipIn(&sphere)) {
                if (unk18 != 0) {
                    g_ecMgr->endEffect(unk18);
                    unk18 = 0;
                }
            } else if (unk18 == 0) {
                Vec3f rot = unkC->m_rot * 3.1415927f / 180.0f;
                unk18 = g_ecMgr->setEffect(unkC->m_effectId, &unkC->m_pos, &rot);
            }
            break;
        }
        }
    }
    float frame = unk14;
    float delta = g_stGameFrame.m_frameDelta;
    unk14 = frame + delta;
}

static inline int getCharKindSlot(int kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

// HYPOTHESIS: inline helpers of the fighter list and the stock list (the original repeats their bodies).
static inline u8 getNextCharKind() {
    gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
    list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
    if (g_GameGlobal->m_advData->unk606_7) {
        const int& none = 0x23;
        if (none == getCharKindSlot(list->m_kinds[static_cast<const u8&>(list->m_index)])) {
            u8 next = list->m_index + 1;
            list->m_index = next >= list->m_num ? 0 : next;
        }
    }
    return list->m_kinds[list->m_index++];
}

static inline bool popStock() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (static_cast<s8>(adv->unk5FA) > 0) {
        for (int i = 0; i < static_cast<s8>(adv->unk5FA) - 1; i++) {
            adv->m_slots[i].m_id = adv->m_slots[i + 1].m_id;
            adv->m_slots[i].m_value = adv->m_slots[i + 1].m_value;
        }
        int last = static_cast<s8>(adv->unk5FA) - 1;
        adv->m_slots[last].m_id = -1;
        adv->m_slots[last].m_value = 0xFF;
        adv->unk5FA--;
        return true;
    }
    return false;
}

static inline void pushStock(int id, u8 value) {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (static_cast<s8>(adv->unk5FA) < 98) {
        adv->m_slots[static_cast<s8>(adv->unk5FA)].m_id = id;
        adv->m_slots[static_cast<s8>(adv->unk5FA)].m_value = value;
        adv->unk5FA++;
    }
}

static inline void requestPressStart(IfAdvMngr* mngr) {
    mngr->unk48_40 = true;
    if (mngr->m_gauge != NULL) {
        if (mngr->unk48_40 == true) {
            mngr->m_gauge->addPressStart(IfPlayer::getPlayerLocator());
        } else {
            mngr->m_gauge->removePressStart(IfPlayer::getPlayerLocator());
        }
    }
}

void stActTriggerStockReset::userProc() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    u8 zombieNum = 0;
    for (int i = 0; i < static_cast<s8>(adv->unk5FA); i++) {
        if (adv->m_slots[i].m_id == 1) {
            zombieNum++;
        }
    }
    u8 num = adv->_5FB - 1;
    if (adv->unk606_7) {
        num--;
    }
    while (popStock()) {
    }
    if (g_IfAdvMngr != NULL) {
        while (g_IfAdvMngr->removeStock(0, 0) != 0x3E) {
        }
    }
    u8 index = adv->m_charList.m_index;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    for (u8 i = 0; i < num; i++) {
        int kind = getNextCharKind();
        if (kind == melee->m_playersInitData[0].m_characterKind) {
            kind = getNextCharKind();
        }
        if (adv->unk606_7 && kind == melee->m_playersInitData[1].m_characterKind) {
            kind = getNextCharKind();
        }
        pushStock(0, kind);
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStock(kind, true);
            if (!adv->unk606_7) {
                requestPressStart(g_IfAdvMngr);
            }
        }
    }
    adv->m_charList.m_index = index;
    for (u8 i = 0; i < zombieNum; i++) {
        pushStock(1, 0xFF);
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStockSmb();
        }
        if (!adv->unk606_7) {
            requestPressStart(g_IfAdvMngr);
        }
    }
    for (int i = 0; i < 2; i++) {
        if (adKeepManager::getInstance()->isNanaDeadFlag(i)) {
            int entryId = g_ftManager->getEntryId(i);
            if (entryId != -1) {
                Fighter* fighter = g_ftManager->getFighter(entryId, -1);
                if (fighter != NULL) {
                    Vec3f pos = soExternalValueAccesser::getPos(fighter);
                    g_ftManager->startSubFighter(entryId, 3.0f, &pos);
                    adKeepManager::getInstance()->setNanaDeadFlag(i, false);
                }
            }
        }
    }
}

stActTriggerGimmickStatus::stActTriggerGimmickStatus(grAdventureNotifyGimmickTriggerStatus* owner, int index, bool isValid, int flag) :
    unkC(1), m_index(index), m_isValid(isValid), m_flag(flag), m_owner(owner) { }

// BYTES: the zero status words lie in .data next to the others, not in .bss.
#pragma push
#pragma explicit_zero_data on
void stActTriggerGimmickStatus::userProc() {
    static int offStatus = 0;
    static int onStatus = 1;
    static int validStatus = 1;
    static int invalidStatus = 0;
    if (unkC) {
        if (m_index == 1) {
            if (m_isValid) {
                m_owner->setGimmickStatus(&offStatus);
                m_owner->notifyEventOnTrigger(m_flag);
            } else {
                m_owner->setGimmickStatus(&onStatus);
                m_owner->notifyEventOffTrigger(m_flag);
            }
        } else if (m_index == 0) {
            if (m_isValid) {
                m_owner->setGimmickStatus(&validStatus);
                m_owner->notifyEventOffTrigger(m_flag);
            } else {
                m_owner->setGimmickStatus(&invalidStatus);
                m_owner->notifyEventOnTrigger(m_flag);
            }
        }
    }
}
#pragma pop

stActTriggerStockReset::~stActTriggerStockReset() { }

stActTriggerEffect::~stActTriggerEffect() { }

stActTriggerQuake::~stActTriggerQuake() { }

stActTriggerCreateFixedItem::~stActTriggerCreateFixedItem() { }

stActTriggerCreateItem::~stActTriggerCreateItem() { }

stActTriggerMotionPathMove4Stop::~stActTriggerMotionPathMove4Stop() { }

stActTriggerMotionPathMove4Start::~stActTriggerMotionPathMove4Start() { }

stActTriggerCameraDemo::~stActTriggerCameraDemo() { }

stActTriggerForceScrollOn::~stActTriggerForceScrollOn() { }

stActTriggerScrollLockOn::~stActTriggerScrollLockOn() { }

stActTriggerStepJump::~stActTriggerStepJump() { }

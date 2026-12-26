#define ST_ADVENTURE2_IMPL // Stage::helperStarWarp takes the force flag
// The ykAreaData members are cleared inline by the constructor (as in gr_gimmick_area_common.cpp).
#define YK_DATA_INLINE_CTOR
#include <types.h>
#include <gr/gr_gimmick_catapult.h>
#include <gr/gr_gimmick_motion_path.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <sora_adv_stage/st_adventure2.h>
#include <gr/gr_adventure_motion_ground.h>
#include <st/st_trigger.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h> // the unit's static initializer builds the two id tables

extern stAdventure2* lbl_40_bss_15C;

extern "C" const char lbl_27_data_56D70[]; // "effect_locator" (gr_adventure_motion_ground's string)

// gfTask::addChild, inline in this unit (as in gr_adventure_ringlift.cpp).
static inline void catapultAddChild(gfTask* parent, gfTask* child) {
    child->m_connectedTask = parent;
    if (parent->m_attachedTask == NULL) {
        parent->m_attachedTask = child;
        return;
    }
    gfTask* task = parent->m_attachedTask;
    while (task->m_nextTask != NULL) {
        task = task->m_nextTask;
    }
    task->m_nextTask = child;
}

// HYPOTHESIS: the record's 16 bytes at 0x40 (_64) are the move effect of the motion path, laid out as the motion
// grounds' effect records (id, repeat frame, node, end frame).
static inline grAdventureMotionGroundSEData* catapultMoveEffect(grGimmickCatapultData* data) {
    return reinterpret_cast<grAdventureMotionGroundSEData*>(data->_64);
}

// A sound of the gimmick with no repeat, node or end frame.
static inline void catapultSetSoundEffect(grGimmick* gimmick, u32 index, int id, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    gimmick->m_soundEffects[index].m_id = id;
    gimmick->m_soundEffects[index].m_repeatFrame = 0;
    gimmick->m_soundEffects[index].m_nodeIndex = 0;
    gimmick->m_soundEffects[index].m_endFrame = 0;
    gimmick->m_soundEffects[index].m_offsetPos = offset;
}

// The motion grounds' effect record copy (gr_adventure_motion_ground.cpp's setEffectInfo).
static inline void catapultSetEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, lbl_27_data_56D70);
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

grGimmickCatapult* grGimmickCatapult::create(short mdlIndex, const char* taskName) {
    grGimmickCatapult* ground = new (Heaps::StageInstance) grGimmickCatapult(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grGimmickCatapult::~grGimmickCatapult() {
}

void grGimmickCatapult::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_state != 0) {
        Vec3f pos;
        Vec3f rot;
        pos = m_motionPath->getPos();
        rot = m_motionPath->getRot();
        setPos(&pos);
        setRot(&rot);
    }
    m_frameCount += deltaFrame;
    grGimmick::updateCallback(0U);
}

void grGimmickCatapult::processFixPosition() {
    switch (m_state) {
    case 1:
        m_state = 2;
        m_frameCount = 0.0f;
        presentFighterPosEvent();
        startGimmickSE(0);
        break;
    case 2:
        if (m_frameCount >= m_catapultData->m_startMoveFrame) {
            m_motionPath->startMove();
            m_state = 3;
            startGimmickSE(1);
        }
        presentFighterPosEvent();
        break;
    case 3:
        if (m_motionPath->isMoveEnd()) {
            m_state = 4;
            soGimmickCatapultEventArgs_Shoot args;
            args.m_launchSpeed = m_catapultData->m_motionPathData.m_motionRatio;
            args.m_vector = m_catapultData->m_vector;
            m_yakumono->presentEventGimmick(&args, -1);
            disableArea();
            m_motionPath->stopStartSE();
            stopGimmickSE(1);
        } else {
            presentFighterPosEvent();
        }
        break;
    case 4:
        m_state = 5;
        m_360 = -1;
        m_364 = -1;
        startGimmickSE(3);
        break;
    case 5:
        if (m_motionPath->m_state == 0) {
            m_state = 0;
            enableArea();
        }
        break;
    }
}

// The catapult carries its fighters along a motion path; its area catches them and a trigger observes it.
void grGimmickCatapult::startup(gfArchive* archive, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(archive, unk1, layerType);
    m_catapultData = static_cast<grGimmickCatapultData*>(getGimmickData());
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    // BYTES: the model index is read as unsigned (lbz straight into the argument); the header declares the field char.
    m_motionPath = grGimmickMotionPath::create(reinterpret_cast<u8&>(m_catapultData->m_motionPathData.m_mdlIndex), "path_locator", "grGimmickMotionPath");
    m_motionPath->setGimmickData(m_catapultData);
    catapultAddChild(this, m_motionPath);
    m_motionPath->startup(archive, 0, static_cast<gfSceneRoot::LayerType>(0));
    m_motionPath->unk16C = m_catapultData->m_52;
    m_motionPath->unk170 = m_catapultData->m_56;
    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = static_cast<gfArea::Group>(0x15);
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 0;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos.m_x = m_catapultData->m_areaData.m_offsetPos.m_x;
    m_areaData.m_offsetPos.m_y = m_catapultData->m_areaData.m_offsetPos.m_y;
    m_areaData.m_range.m_x = m_catapultData->m_areaData.m_range.m_x;
    m_areaData.m_range.m_y = m_catapultData->m_areaData.m_range.m_y;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, false);
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x24), -1);
    trigger->setObserveYakumono(m_yakumono);
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    Vec3f pos;
    Vec3f rot;
    pos = m_motionPath->getPos();
    setPos(&pos);
    rot = m_motionPath->getRot();
    setRot(&rot);
    // m_352 holds the node indices of the two fighter positions (presentFighterPosEvent reads them).
    reinterpret_cast<u32*>(m_352)[0] = getNodeIndex(0, "FighterPos_01");
    reinterpret_cast<u32*>(m_352)[1] = getNodeIndex(0, "FighterPos_02");
    createSoundWork(4, 1);
    // HYPOTHESIS: 0 the start, 1 the move, 3 the return sound (startGimmickSE(1) / (3) in processFixPosition).
    catapultSetSoundEffect(this, 0, 0x225F);
    catapultSetSoundEffect(this, 1, 0x2260);
    catapultSetSoundEffect(this, 3, 0x2261);
    grAdventureMotionGroundSEData* moveEffect = catapultMoveEffect(m_catapultData);
    if (moveEffect->m_id > 0) {
        m_motionPath->createMotionPathEffectWork();
        catapultSetEffectInfo(m_motionPath, 3, catapultMoveEffect(m_catapultData));
    }
}

void grGimmickCatapult::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    int sendID = eventInfo->m_sendID;
    if (kind == Gimmick::Event_Exit) {
        for (int i = 0; i < 2; i++) {
            if (sendID == (&m_360)[i]) {
                (&m_360)[i] = -1;
            }
        }
        return;
    }
    if (kind <= 0xB || kind >= 0xF) {
        return;
    }
    switch (kind) {
    case Gimmick::Catapult_Event_On: {
        if (m_state == 0) {
            m_state = 1;
        }
        int index;
        for (index = 0; index < 2; index++) {
            if ((&m_360)[index] == -1) {
                break;
            }
        }
        (&m_360)[index] = sendID;
        if (g_Stage->isAdventureStage()) {
            if (lbl_40_bss_15C != NULL && !m_catapultData->m_useNoHelperWarp && getPlayerNumber(taskId) == 0) {
                lbl_40_bss_15C->helperStarWarp(true);
            }
        }
        break;
    }
    }
}

struct grGimmickCatapultPosArgs : soGimmickCatapultEventArgs {
    inline grGimmickCatapultPosArgs() : soGimmickCatapultEventArgs(Gimmick::Catapult_Event_Pos, 0) { }
};

// The positions of the fighters on the catapult follow their nodes.
void grGimmickCatapult::presentFighterPosEvent() {
    grGimmickCatapultPosArgs args;
    nw4r::math::MTX34 mtxStorage; // MATCH-ONLY: Matrix's own constructor would run (and be called) here
    for (int i = 0; i < 2; i++) {
        if ((&m_360)[i] != -1) {
            getNodeMatrix(static_cast<Matrix*>(&mtxStorage), 0, (&m_360)[i - 2]);
            Vec3f nodePos = static_cast<Matrix*>(&mtxStorage)->getTranslation();
            args.m_pos.m_x = nodePos.m_x;
            args.m_pos.m_y = nodePos.m_y;
            if (m_catapultData->m_isFaceLeft == 0) {
                args.m_lr = 1.0f;
            }
            if (m_catapultData->m_isFaceLeft == 1) {
                args.m_lr = -1.0f;
            }
            m_yakumono->presentEventGimmick(&args, (&m_360)[i]);
        }
    }
}

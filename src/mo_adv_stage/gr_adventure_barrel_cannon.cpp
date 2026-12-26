#define NW4R_G3D_RESFILE_GETRESANMCHR_INT // the cannon calls the int-indexed GetResAnmChr
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // the model index of a path record is read as an unsigned byte
#define YK_DATA_INLINE_CTOR // the ykAreaData constructor is inline in this REL
#include <gf/gf_model.h>
#include <gr/gr_gimmick_motion_path.h>
#include <math.h>
#include <sora_adv_stage/gr_adventure_barrel_cannon.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

grAdventureBarrelCannon* grAdventureBarrelCannon::create(s16 mdlIndex, u8 kind, const char* taskName) {
    grAdventureBarrelCannon* ground = new (Heaps::StageInstance) grAdventureBarrelCannon(taskName);
    ground->setMdlIndex(mdlIndex);
    ground->m_kind = kind;
    return ground;
}

grAdventureBarrelCannon::grAdventureBarrelCannon(const char* taskName)
    : grYakumono(taskName), m_shootMotionPath(NULL), m_shootNodeIndex(0), m_isRotating(0), m_isMainFighterIn(0),
      m_isAreaDisabled(0), m_areaTimer(0.0f), m_animState(2), m_animFrame(0.0f), m_inFrameNum(60), m_shootFrameNum(60) {
    for (int i = 0; i < 4; i++) {
        m_riders[i].m_isActive = 0;
        m_riders[i].m_state = 0;
        m_riders[i].m_sendID = -1;
        m_riders[i].m_frame = 0.0f;
    }
}

grAdventureBarrelCannon::~grAdventureBarrelCannon() { }

void grAdventureBarrelCannon::createMotionPath() {
    if (m_kind == Kind_Shoot || m_kind == Kind_AutoShoot) {
        return;
    }
    m_shootMotionPath = grGimmickMotionPath::create(m_pathParam->m_shootPathData.m_mdlIndex, "path_locator", "grGimmickMotionPath");
    m_shootMotionPath->setGimmickData(&m_pathParam->m_shootPathData);
    grGimmickMotionPath* path = m_shootMotionPath;
    path->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = path;
    } else {
        gfTask* last = m_attachedTask;
        while (last->m_nextTask != NULL) {
            last = last->m_nextTask;
        }
        last->m_nextTask = path;
    }
}

// HYPOTHESIS: the start index into the visible-production array for the effect productions.
static u32 sEffectProductionIndex = 4;

void grAdventureBarrelCannon::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grAdventureBarrelCannonData*>(getGimmickData());
    m_rotSpeed = m_data->m_rotSpeeds[advGetDifficultyLevel()];
    m_isRotating = m_data->m_isAlwaysRotating;
    if (m_kind == Kind_Shoot) {
        m_shootParam = static_cast<grAdventureBarrelCannonShootParam*>(getGimmickData());
        if (m_data->m_isAutoShoot) {
            m_kind = Kind_AutoShoot;
        }
    }
    if (m_kind == Kind_Path) {
        m_pathParam = static_cast<grAdventureBarrelCannonPathParam*>(getGimmickData());
        if (m_data->m_isAutoShoot) {
            m_kind = Kind_AutoPath;
        }
        createMotionPath();
        m_shootMotionPath->startup(data, 0, gfSceneRoot::Layer_Ground);
    }
    m_data->m_breakHitstopFrame = 8;
    m_data->m_motionPathData.m_motionRatio = m_data->m_motionRatios[advGetDifficultyLevel()];
    grGimmickMotionPathInfo motionPathInfo = { data, &m_data->m_motionPathData, false, true, NULL, NULL, NULL, NULL, NULL, NULL };
    createAttachMotionPath(&motionPathInfo, &m_data->m_motionTrigger, "path_locator");
    if (m_resFile.GetResAnmChr(0).ptr() != NULL) {
        m_inFrameNum = m_resFile.GetResAnmChr(0).ptr()->m_animLength;
    }
    if (m_resFile.GetResAnmChr(1).ptr() != NULL) {
        m_shootFrameNum = m_resFile.GetResAnmChr(1).ptr()->m_animLength;
    }
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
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
    stTrigger* trigger;
    switch (m_kind) {
    case Kind_Shoot:
        trigger = g_stTriggerMng->createTrigger(Gimmick::Area_Barrel_Natural, -1);
        break;
    case Kind_Path:
        trigger = g_stTriggerMng->createTrigger(Gimmick::Area_Barrel_Path, -1);
        break;
    case Kind_AutoShoot:
        trigger = g_stTriggerMng->createTrigger(Gimmick::Area_Barrel_Natural_Auto, -1);
        break;
    case Kind_AutoPath:
        trigger = g_stTriggerMng->createTrigger(Gimmick::Area_Barrel_Path_Auto, -1);
        break;
    }
    trigger->setObserveYakumono(m_yakumono);
    createEffectWork(1);
    SimpleEffectData effect;
    createSimpleEffectData(&effect, 0x1030001, "FighterPos");
    setEffectInfo(this, 0, reinterpret_cast<grAdventureMotionGroundSEData*>(&effect));
    createSoundWork(2, 1);
    setBlockSoundEffect(this, 0, 0x225D);
    setBlockSoundEffect(this, 1, 0x225E);
    createSimpleEffectData(&effect, 0x1030006, "effect_locator");
    createEffectVisibleProductionForExcel(&effect, &sEffectProductionIndex, m_visibleProductions);
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    Vec3f pos(m_data->m_pos.m_x, m_data->m_pos.m_y, 0.0f);
    setPos(&pos);
    pos = Vec3f(0.0f, 0.0f, m_data->m_startRot);
    setRot(&pos);
    createIsValidTrigger(&m_data->m_isValidTrigger);
    m_rotMargin = (float)fabs(m_rotSpeed / 2.0f);
    if (m_rotMargin < 0.01f) {
        m_rotMargin = 0.01f;
    }
}

void grAdventureBarrelCannon::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&m_data->m_isValidTrigger, true)) {
        if (m_data->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    } else {
        if (!m_data->m_isValidTrigger.m_isValid) {
            setValid(0);
        }
    }
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_motionTrigger, false) == true) {
        m_gimmickMotionPath->setFrame(m_gimmickMotionPath->m_frameCount);
        m_gimmickMotionPath->setFrameModelAnim();
    }
}

void grAdventureBarrelCannon::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    switch ((s8)m_animState) { // BYTES: the switch sign-extends the byte (extsb), the member itself is read unsigned
    case 0:
        m_modelAnims[0]->m_anmObjChrRes->SetFrame(m_animFrame);
        m_animFrame += deltaFrame;
        if (m_animFrame >= m_inFrameNum) {
            m_animState = 2;
            m_animFrame = 0.0f;
        }
        break;
    case 1:
        m_modelAnims[0]->m_anmObjChrRes->SetFrame(m_animFrame);
        m_animFrame += deltaFrame;
        if (m_animFrame >= m_shootFrameNum) {
            m_animState = 2;
            m_animFrame = 0.0f;
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        }
        break;
    case 2:
        break;
    }
    updateMove(deltaFrame);
    if (m_isAreaDisabled) {
        m_areaTimer -= deltaFrame;
        if (m_areaTimer <= 0.0f) {
            enableArea();
            m_isAreaDisabled = 0;
            m_areaTimer = 0.0f;
        }
    }
    grGimmick::updateCallback(0);
}

void grAdventureBarrelCannon::updateMove(float deltaFrame) {
    if (m_isRotating) {
        Vec3f rot;
        rot = getRot();
        rot.m_z += m_rotSpeed;
        setRot(&rot);
        if (m_data->m_isFullTurn == 0) {
            if ((float)fabs(rot.m_z - m_data->m_endRot) < m_rotMargin ||
                (float)fabs(rot.m_z - m_data->m_startRot) < m_rotMargin) {
                m_rotSpeed = -m_rotSpeed;
            }
        }
        if (rot.m_z > 360.0f) {
            rot.m_z -= 360.0f;
            setRot(&rot);
        }
        if (rot.m_z < 0.0f) {
            rot.m_z += 360.0f;
            setRot(&rot);
        }
    }
}

// HYPOTHESIS: the names of the present*Event steps other than presentShootEvent (which is in the map).
// Keeps the fighter in the middle of the cannon.
inline void grAdventureBarrelCannon::presentPosEvent(int riderIndex) {
    soGimmickBarrelEventArgs_Pos args(Vec3f(0.0f, 0.0f, 0.0f));
    Vec3f pos;
    pos = getPos();
    args.m_pos = pos;
    m_yakumono->presentEventGimmick(&args, m_riders[riderIndex].m_sendID);
}

inline void grAdventureBarrelCannon::presentSetSpeedEvent(int riderIndex) {
    soGimmickBarrelEventArgs_SetSpeed args;
    args.m_shootSpeed = m_shootParam->m_shootSpeed;
    args.m_shootTimerSpeed = m_shootParam->m_shootTimerSpeed;
    args.m_rot = getRot().m_z;
    args.m_shootAngleOffset = m_shootParam->m_shootAngleOffset;
    args.m_shootFallSpeed = m_shootParam->m_shootFallSpeed;
    m_yakumono->presentEventGimmick(&args, m_riders[riderIndex].m_sendID);
}

// Moves the fighter along the motion path, or lets it go at the end of the path.
inline void grAdventureBarrelCannon::presentPathEvent(int riderIndex) {
    if (m_riders[riderIndex].m_frame >= m_shootMotionPath->m_frameCount) {
        soGimmickBarrelEventArgs_EndPath args(Vec3f(0.0f, 0.0f, 0.0f));
        m_yakumono->presentEventGimmick(&args, m_riders[riderIndex].m_sendID);
        m_riders[riderIndex].m_isActive = 0;
    } else {
        soGimmickBarrelEventArgs_SetPath args(Vec3f(0.0f, 0.0f, 0.0f));
        m_shootMotionPath->setFrame(m_riders[riderIndex].m_frame);
        m_shootMotionPath->setFrameModelAnim();
        Vec3f pos;
        pos = m_shootMotionPath->getPos();
        args.m_pos = pos;
        m_yakumono->presentEventGimmick(&args, m_riders[riderIndex].m_sendID);
    }
    m_riders[riderIndex].m_frame += m_pathParam->m_shootPathData.m_motionRatio;
}

void grAdventureBarrelCannon::processFixPosition() {
    float deltaFrame = g_stGameFrame.m_frameDelta;
    for (int i = 0; i < 4; i++) {
        if (m_riders[i].m_isActive) {
            switch (m_riders[i].m_state) {
            case 0:
                break;
            case 1:
                if (static_cast<int>(m_animState) == 2) { // BYTES: signed compare (cmpwi); the plain u8 gives cmplwi
                    m_riders[i].m_state = 2;
                }
                break;
            case 2:
                if ((float)fabs(getRot().m_z - m_data->m_autoShootRot) < m_rotMargin &&
                    (m_kind == Kind_AutoShoot || m_kind == Kind_AutoPath)) {
                    m_riders[i].m_state = 3;
                    if (static_cast<int>(m_animState) == 2) { // BYTES: signed compare, as above
                        grGimmick::changeNodeAnim(1, 0);
                        m_animState = 1;
                    }
                }
                if (m_isMainFighterIn) {
                    // BYTES: the original reads the vertical offset first.
                    float offsetY = m_data->m_cameraOffset.m_y;
                    float offsetX = m_data->m_cameraOffset.m_x;
                    Vec2f offset(offsetX, offsetY);
                    lbl_40_bss_15C->setCameraAdvCameraOffset(&offset);
                }
                presentPosEvent(i);
                break;
            case 3:
                if (m_riders[i].m_frame > m_data->m_shootWaitFrame) {
                    presentShootEvent(i);
                    if (m_isMainFighterIn) {
                        m_isMainFighterIn = 0;
                        lbl_40_bss_15C->stopCameraAdvCameraOffset();
                    }
                    if (m_kind == Kind_Shoot || m_kind == Kind_AutoShoot) {
                        presentSetSpeedEvent(i);
                        m_riders[i].m_isActive = 0;
                    } else {
                        m_riders[i].m_state = 4;
                        m_riders[i].m_frame = 0.0f;
                        presentPathEvent(i);
                    }
                    m_isRotating = m_data->m_isAlwaysRotating;
                    startGimmickEffect(0);
                    startGimmickSE(1);
                } else {
                    m_riders[i].m_frame += deltaFrame;
                }
                break;
            case 4:
                presentPathEvent(i);
                break;
            }
        }
    }
}

void grAdventureBarrelCannon::eraseSendID(int sendID, int player) {
    for (int i = 0; i < 4; i++) {
        if (sendID == m_riders[i].m_sendID) {
            m_riders[i].m_isActive = 0;
        }
    }
    if (m_isMainFighterIn) {
        lbl_40_bss_15C->stopCameraAdvCameraOffset();
        m_isMainFighterIn = 0;
    }
    int active = 0;
    for (int i = 0; i < 4; i++) {
        if (m_riders[i].m_isActive == 1) {
            active = 1;
        }
    }
    if (!active) {
        if (m_modelAnims[0]->m_anmObjChrRes) {
            m_animState = 2;
            m_animFrame = 0.0f;
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        }
    }
}

void grAdventureBarrelCannon::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    int kind = eventInfo->m_kind;
    int sendID = eventInfo->m_sendID;
    s8 player = getPlayerNumber(taskId);
    if (!isSubFighter(taskId) && player == 0) {
        m_isMainFighterIn = 1;
    }
    if (kind == 0x33) {
        eraseSendID(sendID, player);
        return;
    }
    if (kind <= 1 || kind >= 10) {
        return;
    }
    switch (kind) {
    case Gimmick::Barrel_Event_In: {
        Vec3f pos = getPos();
        m_isRotating = 1;
        int i;
        for (i = 0; i < 4; i++) {
            if (!m_riders[i].m_isActive) {
                break;
            }
        }
        m_riders[i].m_isActive = 1;
        m_riders[i].m_state = 1;
        m_riders[i].m_sendID = sendID;
        m_riders[i].m_frame = 0.0f;
        m_riders[i].m_player = player;
        if (m_isMainFighterIn) {
            lbl_40_bss_15C->setFighterPos(1, &pos);
            g_stTriggerMng->setTriggerFlag(&m_data->m_inTrigger);
        }
        if (i == 1 && m_riders[0].m_state != 4) {
            m_riders[1].m_state = m_riders[0].m_state;
            m_riders[1].m_frame = m_riders[0].m_state;
        }
        if (static_cast<int>(m_animState) == 2) { // BYTES: signed compare, as in processFixPosition
            grGimmick::changeNodeAnim(0, 0);
            m_animState = 0;
        }
        startGimmickSE(0);
        static_cast<soGimmickBarrelEventArgs*>(eventInfo)->m_breakHitstopFrame = m_data->m_breakHitstopFrame;
        static_cast<soGimmickBarrelEventArgs*>(eventInfo)->m_pos = pos;
        break;
    }
    case Gimmick::Barrel_Event_Shoot_Trigger:
        m_isRotating = m_data->m_isAlwaysRotating;
        for (int i = 0; i < 4; i++) {
            if (m_riders[i].m_isActive && m_riders[i].m_state != 4) {
                m_riders[i].m_state = 3;
            }
        }
        grGimmick::changeNodeAnim(1, 0);
        m_animState = 1;
        break;
    }
}

// The shot hits what is in front of the cannon; the area stays off for 30 frames so that the fighter does not get in again.
void grAdventureBarrelCannon::presentShootEvent(int riderIndex) {
    soGimmickBarrelEventArgs_Shoot args;
    Vec3f pos;
    getNodePosition(&pos, 0, m_shootNodeIndex);
    args.m_pos = pos;
    args.m_rot = getRot().m_z;
    soCollisionAttackData attackData;
    setSoCollisionAttackData(&attackData, &m_data->m_attackData, NULL);
    attackData.m_noHitStop = true;
    attackData.m_targetSituation = static_cast<soCollision::SituationMask>(attackData.m_targetSituation | soCollision::SITUATION_MASK_ODD);
    args.m_attackData = &attackData;
    m_yakumono->presentEventGimmick(&args, m_riders[riderIndex].m_sendID);
    m_isAreaDisabled = 1;
    m_areaTimer = 30.0f;
    disableArea();
}

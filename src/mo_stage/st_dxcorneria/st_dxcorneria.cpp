#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_SCALE_XY_IN_PLACE
// The set-off kind of the Great Fox shots is written as two separate bits.
#define SO_COLLISION_ATTACK_DATA_SETOFF_BITS
#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_archive.h>
#include <gf/gf_model.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <gr/gr_madein.h>
#include <if/if_smash_appear.h>
#include <memory.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <snd/snd_3d_generator.h>
#include <snd/snd_id.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <st/st_positions.h>
#include <st/st_utility.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

#include <st_dxcorneria/st_dxcorneria.h>

// Unnamed helpers the stage calls directly (see st_newpork.cpp for the grMadein ones).
// Matrix helpers of sora/mt (see mt_matrix.cpp).
extern "C" void fn_8003E5B4(Matrix* mtx);
extern "C" void fn_8003EBF4(Matrix* mtx, float angle);
extern "C" void fn_8003F074(Matrix* mtx, float x, float y, float z);

stClassInfoImpl<Stages::DxCorneria, stDxCorneria> stDxCorneria::bss_loc_14;

// The tag the coroutine of the falling Great Fox starts with; the original keeps it in the data section.
#pragma explicit_zero_data on
static int sNoTag = 0;
#pragma explicit_zero_data reset

// The values the stage is tuned with.
static stDxCorneriaParam sParam = {
    30.0f,  180.0f, 0.002f, 0.1f, 20.0f,  20.0f,   1200.0f, 1200.0f, 180.0f, 0.5f,   160.0f, 160.0f,
    8,      12,     100.0f, 600.0f, 600.0f, 960.0f, 1800.0f, 0.15f,   {4, 2, 1, 1, 1, 1}, 120.0f,
    0.2f,   0.5f,   16,     8,      8,      4,      0,       2.0f,
};

// MATCH-ONLY: keeps the stage name an ordinary object of the data section although the constructor is inlined.
static char sStageName[] = "stDxCorneria";

// The coroutine markers of the falling Great Fox (see NEWPORK_SAVE in st_newpork.cpp).
// MATCH-ONLY: volatile keeps the order of the stores: the fall's height, the marker, the line.
#define CORNERIA_SAVE(seq, lineNumber)          \
    do {                                        \
        static volatile int sTag = 1;           \
        volatile stDxCorneriaSeq& save = (seq); \
        save.m_tag = sTag;                      \
        save.m_line = (lineNumber);             \
    } while (0)

// The power of a shot of the Great Fox: the big one (charged) and the small one.
static const int sShotPower[2] = {30, 5};

static Vec3f sBeamAPos(-44.0f, 0.0f, 0.0f);
static Vec3f sBeamGPos(-104.0f, 0.0f, 0.0f);
static Vec3f sCanonPos(16.0f, 0.0f, 0.0f);
static Vec3f sCanonPosSpare;
static snd3DGenerator sBeamSound;

// Which of the three stretches the terrain's animation (and so the stage) is in, `offset` frames ahead.
static inline int terrainPhase(grDxCorneria* terrain, int offset) {
    if (terrain != NULL) {
        gfModelAnimation* anim = terrain->m_modelAnims[0];
        if (anim != NULL) {
            int frame = (int)anim->getFrame() + offset;
            if (frame >= 450 && frame < 1450) {
                return 0;
            }
            if (frame >= 1450 && frame < 2450) {
                return 2;
            }
        }
    }
    return 1;
}

// A random number scaled to the given range (kept as a multiplication by the compiler even for 1.0).
static inline float corneriaRand(float range) {
    return range * randf();
}

// HYPOTHESIS: inline fsel based min / max helpers (the same pattern the glide statuses use).
static inline float corneriaMin(float value, float hi) {
    return nw4r::math::FSelect(value - hi, hi, value);
}
static inline float corneriaMax(float value, float lo) {
    return nw4r::math::FSelect(value - lo, value, lo);
}

// The constructor is inlined into create() (and into the class info's create()).
inline stDxCorneria::stDxCorneria() : stMelee(sStageName, Stages::DxCorneria), m_seq(sNoTag) {
    m_appearTask = NULL;
    m_appearing = 0;
    m_appearKind = 0;
}

stDxCorneria* stDxCorneria::create() {
    return new (Heaps::StageInstance) stDxCorneria;
}

stDxCorneria::~stDxCorneria() {
    releaseArchive();
    if (m_appearTask != NULL) {
        m_appearTask->exit();
    }
}

bool stDxCorneria::loading() {
    return true;
}

#define CORNERIA_GROUND(index) static_cast<grMadein*>(getGround(index))

// Creates a ground the stage keeps a pointer to: it is registered, started up with the stage's data and set up.
#define CORNERIA_SETUP(ground)                                                \
    addGround(ground);                                                        \
    (ground)->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);              \
    (ground)->setStageData(param)

void stDxCorneria::createObj() {
    CameraController* camera = CameraController::getInstance();
    reinterpret_cast<u8*>(camera)[0x44] |= 0x2;
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(camera) + 0x190) = 1.308997f;
    testStageParamInit(m_fileData, 10);
    testStageDataInit(m_fileData, 0x14, 0x8C);
    stDxCorneriaParam* param = &sParam;
    m_param = param;

    m_terrain = grDxCorneria::create(0, "", "grDxCorneriaTerrain");
    if (m_terrain != NULL) {
        CORNERIA_SETUP(m_terrain);
        m_terrain->initializeEntity();
        m_terrain->startEntityAutoLoop();
        m_waterHighNode = m_terrain->getNodeIndex(0, "WaterHightN");
    }

    m_greatFox = grDxCorneria::create(1, "", "grDxCorneriaGreatFox");
    if (m_greatFox != NULL) {
        CORNERIA_SETUP(m_greatFox);
        m_greatFox->initializeEntity();
        m_greatFox->startEntityAutoLoop();
        m_greatFox->switchToMatrix();
        m_greatFox->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.setIdentity();
        createCollision(m_fileData, 2, m_greatFox);
        m_gunNormalNode = m_greatFox->getNodeIndex(0, "GunNormalN");
        m_gunCrashNode = m_greatFox->getNodeIndex(0, "GunCrashN");
        m_chargeNode[0] = m_greatFox->getNodeIndex(0, "JyudenLN");
        m_chargeNode[1] = m_greatFox->getNodeIndex(0, "JyudenRN");
        m_splashANode[2] = m_greatFox->getNodeIndex(0, "ShibukiA0N");
        m_splashANode[1] = m_greatFox->getNodeIndex(0, "ShibukiA1N");
        m_splashANode[0] = m_greatFox->getNodeIndex(0, "ShibukiA2N");
        m_splashBNode[1] = m_greatFox->getNodeIndex(0, "ShibukiB0N");
        m_splashBNode[0] = m_greatFox->getNodeIndex(0, "ShibukiB1N");
        m_nullNode = m_greatFox->getNodeIndex(0, "null255");
        m_greatFox->setNodeVisibility(true, 0, m_gunNormalNode, false, false);
        m_greatFox->setNodeCollision(true, 0, (u16)m_gunNormalNode, false);
        m_greatFox->setNodeVisibility(false, 0, m_gunCrashNode, false, false);

        m_greatFoxHit = grDxCorneria::create(9, "", "grDxCorneriaGreatFoxHit");
        if (m_greatFoxHit != NULL) {
            CORNERIA_SETUP(m_greatFoxHit);
            Vec3f hitStart(6.0f, 0.0f, 0.0f);
            Vec3f hitEnd(10.0f, 0.0f, 0.0f);
            m_greatFoxHit->setHitPoint(7.0f, &hitStart, &hitEnd, true, 0);
            m_greatFoxHit->initializeEntity();
            m_greatFoxHit->startEntity();
        }

        m_greatFoxAttack = grDxCorneria::create(9, "", "grDxCorneriaGreatFoxHit");
        if (m_greatFoxAttack != NULL) {
            CORNERIA_SETUP(m_greatFoxAttack);
            setGFoxCanonAttack(m_greatFoxAttack);
            m_greatFoxAttack->initializeEntity();
        }
    }

    m_arwing = grDxCorneria::create(3, "", "grDxCorneriaArwing");
    if (m_arwing != NULL) {
        CORNERIA_SETUP(m_arwing);
        m_arwing->initializeEntity();
        m_arwing->setEnableCollisionStatus(false);
        m_arwing->switchToMatrix();
        createCollision(m_fileData, 3, m_arwing);
        m_arwingBeamNode[0] = m_arwing->getNodeIndex(0, "BeamL");
        m_arwingBeamNode[1] = m_arwing->getNodeIndex(0, "BeamR");
    }

    m_wolfen = grDxCorneria::create(4, "", "grDxCorneriaWolfen");
    if (m_wolfen != NULL) {
        CORNERIA_SETUP(m_wolfen);
        m_wolfen->initializeEntity();
        m_wolfen->setEnableCollisionStatus(false);
        m_wolfen->switchToMatrix();
        createCollision(m_fileData, 4, m_wolfen);
        m_wolfenBeamNode[1] = m_wolfenBeamNode[0] = m_wolfen->getNodeIndex(0, "WolfenBeamN");
    }

    m_arwingMotionA = grDxCorneria::create(5, "", "grDxCorneriaArwingMotionA");
    if (m_arwingMotionA != NULL) {
        CORNERIA_SETUP(m_arwingMotionA);
        m_arwingMotionA->initializeEntity();
        m_arwingMoveNode[0] = m_arwingMotionA->getNodeIndex(0, "ArwingMoveAN");
    }

    m_arwingMotionB = grDxCorneria::create(6, "", "grDxCorneriaArwingMotionB");
    if (m_arwingMotionB != NULL) {
        CORNERIA_SETUP(m_arwingMotionB);
        m_arwingMotionB->initializeEntity();
        m_arwingMoveNode[1] = m_arwingMotionB->getNodeIndex(0, "ArwingMoveBN");
    }

    // The beams of the Arwings: a mesh and a hit box each, parked far away until they are used.
    m_beamACount = 8;
    for (int i = 0; i < m_beamACount; i++) {
        grDxCorneria* mesh = grDxCorneria::create(7, "", "grDxCorneriaBeamA");
        if (mesh != NULL) {
            CORNERIA_SETUP(mesh);
            mesh->initializeEntity();
            if (i == 0) {
                m_beamAFrontNode = mesh->getNodeIndex(0, "BeamFrontAN");
                m_beamARearNode = mesh->getNodeIndex(0, "BeamRearAN");
            }
            grDxCorneriaBeam* hit = grDxCorneriaBeam::create(9, "", "grDxCorneriaBeamAAttack");
            if (hit != NULL) {
                CORNERIA_SETUP(hit);
                setBeamAAttack(hit);
                hit->initializeEntity();
            }
            m_beamA[i].m_ground = mesh;
            m_beamA[i].m_hit = hit;
            if (mesh != NULL) {
                Vec3f hitPos;
                Vec3f groundPos;
                grNodeCallbackData* data;
                mesh->endEntity();
                m_beamA[i].m_ground->setVisibility(0);
                m_beamA[i].m_ground->setEnableCollisionStatus(false);
                m_beamA[i].m_ground->switchToMatrix();
                m_beamA[i].m_ground->m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix.setIdentity();
                groundPos.set(-1000.0f, 0.0f, 0.0f);
                data = m_beamA[i].m_ground->m_calcWorldCallBack.m_nodeCallbackDatas;
                data->m_matrix.m[0][3] = groundPos.m_x;
                data->m_matrix.m[1][3] = groundPos.m_y;
                data->m_matrix.m[2][3] = groundPos.m_z;
                m_beamA[i].m_hit->endEntity();
                m_beamA[i].m_hit->switchToMatrix();
                m_beamA[i].m_hit->m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix.setIdentity();
                hitPos.set(-1000.0f, 0.0f, 0.0f);
                data = m_beamA[i].m_hit->m_calcWorldCallBack.m_nodeCallbackDatas;
                data->m_matrix.m[0][3] = hitPos.m_x;
                data->m_matrix.m[1][3] = hitPos.m_y;
                data->m_matrix.m[2][3] = hitPos.m_z;
            }
            m_beamA[i].m_state = 0;
        }
    }

    // The shots of the Great Fox.
    int shots = param->m_cannonShotsMin > param->m_cannonShotsMax ? param->m_cannonShotsMin : param->m_cannonShotsMax;
    m_beamGCount = shots < 0x20 ? shots : 0x20;
    for (int i = 0; i < m_beamGCount; i++) {
        grDxCorneria* mesh = grDxCorneria::create(8, "", "grDxCorneriaBeamG");
        if (mesh != NULL) {
            CORNERIA_SETUP(mesh);
            mesh->initializeEntity();
            if (i == 0) {
                m_beamGFrontNode = mesh->getNodeIndex(0, "BeamFrontGN");
                m_beamGRearNode = mesh->getNodeIndex(0, "BeamRearGN");
            }
            grDxCorneriaBeam* hit = grDxCorneriaBeam::create(9, "", "grDxCorneriaBeamAAttack");
            if (hit != NULL) {
                CORNERIA_SETUP(hit);
                setBeamGAttack(hit);
                hit->initializeEntity();
            }
            m_beamG[i].m_ground = mesh;
            m_beamG[i].m_hit = hit;
            if (mesh != NULL) {
                Vec3f hitPos;
                Vec3f groundPos;
                grNodeCallbackData* data;
                mesh->endEntity();
                m_beamG[i].m_ground->setVisibility(0);
                m_beamG[i].m_ground->setEnableCollisionStatus(false);
                m_beamG[i].m_ground->switchToMatrix();
                m_beamG[i].m_ground->m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix.setIdentity();
                groundPos.set(-1000.0f, 0.0f, 0.0f);
                data = m_beamG[i].m_ground->m_calcWorldCallBack.m_nodeCallbackDatas;
                data->m_matrix.m[0][3] = groundPos.m_x;
                data->m_matrix.m[1][3] = groundPos.m_y;
                data->m_matrix.m[2][3] = groundPos.m_z;
                m_beamG[i].m_hit->endEntity();
                m_beamG[i].m_hit->switchToMatrix();
                m_beamG[i].m_hit->m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix.setIdentity();
                hitPos.set(-1000.0f, 0.0f, 0.0f);
                data = m_beamG[i].m_hit->m_calcWorldCallBack.m_nodeCallbackDatas;
                data->m_matrix.m[0][3] = hitPos.m_x;
                data->m_matrix.m[1][3] = hitPos.m_y;
                data->m_matrix.m[2][3] = hitPos.m_z;
            }
            m_beamG[i].m_state = 0;
        }
    }

    // The base the Pokemon Trainer stands on only exists when the stage is the active one.
    if (isPokemonTrainer()) {
        m_trainerBase = grDxCorneria::create(0xA, "", "grDxCorneriaTPBase");
        if (m_trainerBase != NULL) {
            CORNERIA_SETUP(m_trainerBase);
            m_trainerBase->initializeEntity();
            m_trainerBase->startEntityAutoLoop();
            m_trainerBase->switchToMatrix();
            m_trainerBase->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.setIdentity();
            m_trainerNode[0] = m_trainerBase->getNodeIndex(0, "PokemonTrainer1N");
            m_trainerNode[1] = m_trainerBase->getNodeIndex(0, "PokemonTrainer2N");
            m_trainerNode[2] = m_trainerBase->getNodeIndex(0, "PokemonTrainer3N");
            m_trainerNode[3] = m_trainerBase->getNodeIndex(0, "PokemonTrainer4N");
        }
    } else {
        m_trainerBase = NULL;
    }

    initCameraParam();
    void* posData = m_fileData->getData(Data_Type_Model, 100, 0xFFFE);
    if (posData) {
        nw4r::g3d::ResFile posFile(posData);
        createStagePositions(&posFile);
    } else {
        createStagePositions();
    }
    createWind2ndOnly();
    registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 0);

    m_cannonHp = m_param->m_cannonHp;
    m_greatFox->setNodeVisibility(true, 0, m_gunNormalNode, false, false);
    m_greatFox->setNodeCollision(true, 0, (u16)m_gunNormalNode, false);
    m_greatFox->setNodeVisibility(false, 0, m_gunCrashNode, false, false);
    m_cannonState = 0;
    m_cannonSide = 0;
    m_cannonTimer = m_param->m_cannonWaitMin +
        (m_param->m_cannonWaitMax - m_param->m_cannonWaitMin) * (corneriaRand(1.0f));
    m_arwingIsWolfen = 0;
    m_arwingActive = NULL;
    m_arwingTimer = m_param->m_arwingFirstMin +
        (m_param->m_arwingFirstMax - m_param->m_arwingFirstMin) * (corneriaRand(1.0f));
    m_splashAActive = false;
    m_arwingRoll = 0.0f;
    m_splashBActive = false;
    m_splashAEffect = 0;
    m_splashBEffect = 0;
    m_seq.m_tag = sNoTag;
    m_seq.m_line = 0;
    m_fallTime = 0.0f;
    m_fallSpeed = 0.0f;
    m_fallHeight = 0.0f;
    m_swayTimer = 0.0f;
    m_swayAccelX = 0.0f;
    m_swayAccelY = 0.0f;
    m_swaySpeedX = 0.0f;
    m_swaySpeedY = 0.0f;
    m_swayX = 0.0f;
    m_swayY = 0.0f;
    m_soundBaseHandle = 0;
    m_baseTimer = 0.0f;
    m_baseAccelX = 0.0f;
    m_baseAccelY = 0.0f;
    m_baseSpeedX = 0.0f;
    m_baseSpeedY = 0.0f;
    m_baseX = 0.0f;
    m_baseY = 50.0f;
    m_startCounter = 0;
    initPosPokeTrainer(4, 1);
    loadStageAttrParam(m_fileData, 30);
    m_appearTask = IfDxFoxSmashAppearTask::create(m_fileData);
}

void stDxCorneria::update(float deltaFrame) {
    GFoxUpdate(deltaFrame);
    PTBaseUpdate(deltaFrame);
    GFoxFallUpdate(deltaFrame);
    // MATCH-ONLY: the zero is a local so that 0.0f - m_swayX is not folded into a negate.
    float zero = 0.0f;
    Vec3f pos(zero, -250.0f, zero);
    pos.m_y = -250.0f - m_fallHeight;
    pos.m_y = pos.m_y - m_swayY;
    pos.m_x = zero - m_swayX;
    m_terrain->setPos(&pos);
    if (m_startCounter > 10) {
        GFoxCanonUpdate(deltaFrame);
        ArwingAttackUpdate(deltaFrame);
        int i;
        // MATCH-ONLY: one scope per loop keeps the beam pointer and the counter in the original registers.
        {
            stDxCorneriaBeam* beam = m_beamA;
            for (i = 0; i < m_beamACount; i++) {
                beam->update(deltaFrame, m_arwingActive);
                beam++;
            }
        }
        {
            stDxCorneriaBeam* beam = m_beamG;
            for (i = 0; i < m_beamGCount; i++) {
                beam->update(deltaFrame, m_greatFox);
                beam++;
            }
        }
        WaterSplashUpdate();
    } else {
        m_startCounter++;
    }
}

// Fills the first free slot of a beam list.
static inline void startBeam(u32 node, int power, Vec3f* target, bool fromArwing, bool reflectable,
                             stDxCorneriaBeam* slots, int count) {
    for (int i = 0; i < count; i++, slots++) {
        const stDxCorneriaBeam* view = slots;
        if (view->m_state == 0) {
            stDxCorneriaBeam* slot = slots;
            if (slot->m_state == 0) {
                slot->m_state = 1;
                slot->m_node = node;
                slot->m_power = power;
                if (target != NULL) {
                    slot->m_target = *target;
                    slot->m_aimed = true;
                } else {
                    slot->m_aimed = false;
                }
                slot->m_fromArwing = fromArwing;
                slot->m_reflectable = reflectable;
                slot->m_homing = true;
            }
            break;
        }
    }
}

// The cannon of the Great Fox: it waits, charges at both sides, fires a series of shots and starts over; once its
// armor was shot to pieces it blows up.
void stDxCorneria::GFoxCanonUpdate(float deltaFrame) {
    Matrix nodeMtx(true);
    m_greatFox->getNodeMatrix(&nodeMtx, 0, m_chargeNode[0]);
    Vec3f cannonPos = nodeMtx.getTranslation();
    if (m_cannonState < 5) {
        Vec3f hitPos = cannonPos;
        hitPos.m_z = 0.0f;
        hitPos.m_y += 4.0f;
        m_greatFoxHit->setPos(&hitPos);
        m_greatFoxAttack->setPos(&hitPos);
        if (m_cannonState == 0) {
            if (m_greatFoxHit->isHit()) {
                u8* hitInfo = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(m_greatFoxHit) + 0x160);
                float damage = *reinterpret_cast<float*>(hitInfo + 0x28);
                m_cannonHp -= damage;
                // MATCH-ONLY: the hit flag is cleared with a byte access like the original.
                reinterpret_cast<u8*>(m_greatFoxHit)[0x16C] &= ~0x10;
                if (m_cannonHp <= 0.0f) {
                    m_cannonState = 5;
                }
            }
        }
    }
    m_soundCannon.setPos(&cannonPos);
    m_cannonTimer -= deltaFrame;
    switch (m_cannonState) {
        case 0:
            if (m_cannonTimer <= 0.0f) {
                int side = 1;
                m_cannonState = 1;
                if (corneriaRand(1.0f) <= m_param->m_cannonSideChance) {
                    side = 0;
                }
                m_cannonSide = side;
                if (side == 0) {
                    m_cannonTimer = m_param->m_cannonTimeA;
                    m_cannonSpeed = 80.0f;
                    m_cannonShots = 1;
                    m_soundCannon.playSE(snd_se_stage_Corneria_gfox_tame_s, -1, 0, -1);
                } else {
                    m_cannonTimer = m_param->m_cannonTimeB;
                    m_cannonSpeed = 10.0f;
                    int range = m_param->m_cannonShotsMax - m_param->m_cannonShotsMin;
                    int extra = randi(range + 1);
                    if ((u32)extra >= (u32)range) {
                        extra = range;
                    }
                    m_cannonShots = m_param->m_cannonShotsMin + extra;
                    m_soundCannon.playSE(snd_se_stage_Corneria_gfox_tame_l, -1, 0, -1);
                }
                u32 effect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_syukou);
                g_ecMgr->setParent(effect, m_greatFox->m_sceneModels[0], (u16)m_chargeNode[0], false);
                m_chargeEffect[0] = effect;
                effect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_syukou);
                g_ecMgr->setParent(effect, m_greatFox->m_sceneModels[0], (u16)m_chargeNode[1], false);
                m_chargeEffect[1] = effect;
                m_greatFoxAttack->startEntity();
            }
            break;
        case 1:
            if (m_cannonTimer <= 0.0f) {
                m_cannonState = 2;
                m_cannonTimer = m_param->m_cannonChargeTime;
                m_greatFoxAttack->endEntity();
                g_ecMgr->endEffect(m_chargeEffect[0]);
                g_ecMgr->endEffect(m_chargeEffect[1]);
            }
            break;
        case 2: {
            if (m_cannonTimer <= 0.0f) {
                m_cannonState = 3;
            }
            Vec3f rectA;
            Vec3f rectB;
            rectA.m_x = cannonPos.m_x;
            rectA.m_y = cannonPos.m_y;
            rectA.m_z = cannonPos.m_z;
            Vec3fAdd(&rectA, &rectA, &Vec3f(1.0f, -3.0f, 0.0f));
            rectB.m_x = cannonPos.m_x;
            rectB.m_y = cannonPos.m_y;
            rectB.m_z = cannonPos.m_z;
            Vec3fAdd(&rectB, &rectB, &Vec3f(-200.0f, 10.0f, 0.0f));
            rectB.m_z *= -1.0f;
            if (checkRectInAnyPlayer(&rectA, &rectB)) {
                m_cannonState = 3;
            }
            break;
        }
        case 3: {
            m_cannonShots--;
            int shooter = m_cannonShots & 1;
            startBeam(m_chargeNode[shooter], sShotPower[m_cannonSide], NULL, true, true, m_beamG, m_beamGCount);
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_hassya);
            g_ecMgr->setParent(effect, m_greatFox->m_sceneModels[0], (u16)m_chargeNode[shooter], false);
            m_soundCannon.playSE(static_cast<SndID>(m_cannonSide == 0 ? 0x1dc0 : 0x1dc1), -1, 0, -1);
            if (m_cannonShots > 0) {
                m_cannonState = 4;
                m_cannonTimer = 8.0f;
            } else {
                m_cannonState = 0;
                m_cannonSide = 0;
                m_cannonTimer = m_param->m_cannonWaitMin +
                    (m_param->m_cannonWaitMax - m_param->m_cannonWaitMin) * (corneriaRand(1.0f));
            }
            break;
        }
        case 4:
            if (m_cannonTimer <= 0.0f) {
                m_cannonState = 3;
            }
            break;
        case 5: {
            m_greatFox->setNodeVisibility(false, 0, m_gunNormalNode, false, false);
            m_greatFox->setNodeCollision(false, 0, (u16)m_gunNormalNode, false);
            m_greatFox->setNodeVisibility(true, 0, m_gunCrashNode, false, false);
            m_greatFoxHit->endEntity();
            m_cannonState = 6;
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_bakuhatu);
            g_ecMgr->setParent(effect, m_greatFox->m_sceneModels[0], (u16)m_chargeNode[0], false);
            effect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_bakuhatu);
            g_ecMgr->setParent(effect, m_greatFox->m_sceneModels[0], (u16)m_chargeNode[1], false);
            m_soundCannon.playSE((SndID)0x51, -1, 0, -1);
            break;
        }
        case 6:
            break;
    }
}

// Picks which flyer comes next (an Arwing or, once in a while, a Wolfen), which flight it takes and starts it.
void stDxCorneria::ArwingAttackStart() {
    // The number of motions of the Arwing (0) and of the Wolfen (1).
    static int sMotionCount[2] = {11, 4};
    m_arwingIsWolfen = !(corneriaRand(1.0f) > m_param->m_wolfenChance);
    m_arwingActive = m_arwingIsWolfen == 0 ? m_arwing : m_wolfen;
    int phase = terrainPhase(m_terrain, 300);
    if (phase == 1) {
        m_arwingKind = 0;
    } else {
        m_arwingKind = !(corneriaRand(1.0f) > 0.29411766f);
    }
    int count = sMotionCount[m_arwingKind];
    int motion = randi(count + 1);
    if ((u32)motion >= (u32)count) {
        motion = count;
    }
    m_arwingMotion = motion;
    m_arwingMotionGround = (&m_arwingMotionA)[m_arwingKind];
    m_arwingMotionNode = m_arwingMoveNode[m_arwingKind];
    m_arwingMotionGround->setMotion((u8)motion);
    m_arwingMotionGround->startEntity();
    m_arwingTimer = (float)m_param->m_arwingFlightTime;
    m_arwingRoll = 0.0f;
    m_soundArwingA = 0;
    m_soundArwingB = 0;
    m_arwingRollTimer = 2.0f;
}

// The flight of the flyer: follows the motion's node, plays its sounds, rolls and shoots.
void stDxCorneria::ArwingAttackUpdate(float deltaFrame) {
    m_arwingTimer -= deltaFrame;
    if (m_arwingTimer <= 0.0f && m_arwingActive == NULL) {
        ArwingAttackStart();
    }
    if (m_arwingActive != NULL && m_arwingMotionGround != NULL) {
        if (m_arwingMotionGround->isEndEntity()) {
            m_arwingMotionGround->endEntity();
            m_arwingMotionGround = NULL;
            m_arwingActive->endEntity();
            m_arwingActive = NULL;
            m_arwingTimer = m_param->m_arwingWaitMin +
                (m_param->m_arwingWaitMax - m_param->m_arwingWaitMin) * (corneriaRand(1.0f));
        } else {
            Matrix nodeMtx(true);
            m_arwingMotionGround->getNodeMatrix(&nodeMtx, 0, m_arwingMotionNode);
            Vec3f soundPos = nodeMtx.getTranslation();
            soundPos.m_y += 10.0f;
            nodeMtx.m[1][3] = soundPos.m_y;
            nodeMtx.m[2][3] = soundPos.m_z;
            m_soundArwing.setPos(&soundPos);
            if (m_soundArwingA == 0) {
                m_soundArwingA =
                    m_soundArwing.playSE(static_cast<SndID>(m_arwingKind == 0 ? 0x1dbb : 0x1dbc), -1, 0, -1);
            }
            if (m_soundArwingB == 0) {
                gfModelAnimation* anim = m_arwingMotionGround->m_modelAnims[0];
                if (anim != NULL) {
                    float last = (float)anim->getFrameCount();
                    if (120.0f + anim->getFrame() >= last) {
                        m_soundArwingB = m_soundArwing.playSE(snd_se_stage_Corneria_arwinbye, -1, 0, -1);
                    }
                }
            }
            if (!m_arwingActive->m_isVisible) {
                if (m_arwingRollTimer <= 0.0f) {
                    m_arwingActive->startEntityAutoLoop();
                } else {
                    m_arwingRollTimer -= deltaFrame;
                }
            }
            if (m_arwingRoll != 0.0f) {
                if (m_arwingRoll < 0.0f) {
                    m_arwingRoll = corneriaMin(0.0f, m_arwingRoll + 0.31415927f * deltaFrame);
                } else {
                    m_arwingRoll = corneriaMax(0.0f, m_arwingRoll - 0.31415927f * deltaFrame);
                }
                Matrix rotation(true);
                rotation.setIdentity();
                rotation.setRotateX(m_arwingRoll);
                nodeMtx.mul(&rotation, &nodeMtx);
                m_arwingTimer = (float)m_param->m_arwingFlightTime;
                m_arwingActive->setEnableCollisionStatus(false);
            } else {
                m_arwingActive->setEnableCollisionStatus(m_arwingKind == 0);
            }
            m_arwingActive->setMatrix(&nodeMtx, false);
            if (m_arwingRoll == 0.0f && m_arwingTimer <= 0.0f) {
                m_arwingTimer = (float)m_param->m_arwingFlightTime;
                int shots = m_param->m_arwingShotChance - 1;
                int pick = randi(shots + 1);
                if ((u32)pick >= (u32)shots) {
                    pick = shots;
                }
                if ((u32)pick == 1) {
                    bool fired = false;
                    Vec3f target;
                    Vec3f* targetPtr = NULL;
                    if (m_arwingKind == 1) {
                        if (GetArwingTarget(&target)) {
                            targetPtr = &target;
                            m_soundArwing.playSE(snd_se_stage_Corneria_arwin_shot_swish, -1, 0, -1);
                            fired = true;
                        }
                    } else {
                        m_soundArwing.playSE(snd_se_stage_Corneria_arwin_shot, -1, 0, -1);
                        fired = true;
                    }
                    if (fired) {
                        if (m_arwingIsWolfen == 0) {
                            startBeam(m_arwingBeamNode[0], 6, targetPtr, m_arwingKind == 0, true, m_beamA, m_beamACount);
                            startBeam(m_arwingBeamNode[1], 6, targetPtr, m_arwingKind == 0, m_arwingKind == 1, m_beamA,
                                      m_beamACount);
                        } else {
                            startBeam(m_wolfenBeamNode[0], 6, targetPtr, m_arwingKind == 0, true, m_beamA, m_beamACount);
                        }
                    }
                } else if (m_arwingKind == 0) {
                    int roll = randi(0x10);
                    if ((u32)roll >= 0xF) {
                        roll = 0xF;
                    }
                    if ((u32)roll == 1) {
                        int direction = randi(8);
                        if ((u32)direction >= 7) {
                            direction = 7;
                        }
                        m_arwingRoll = (direction & 1) ? -6.2831855f : 6.2831855f;
                    }
                }
            }
        }
    }
}

// Looks for a fighter the Wolfen can aim at: it has to be in front of it and close enough.
bool stDxCorneria::GetArwingTarget(Vec3f* target) {
    Matrix mtx = m_arwingActive->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
    Vec3f origin(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
    fn_8003E5B4(&mtx);
    Vec3f local;
    mtx.mulVec(&Vec3f(-1.0f, 0.0f, 0.0f), &local);
    bool found = false;
    float bestDot = 0.99f;
    for (u32 i = 0; i < 4; i++) {
        Vec3f playerPos;
        if (getPlayerPosition(i, &playerPos)) {
            playerPos.m_y += 10.0f;
            Vec3f offset;
            offset = playerPos - origin;
            float distanceSq = offset.m_x * offset.m_x + offset.m_y * offset.m_y + offset.m_z * offset.m_z;
            if (10000.0f < distanceSq) {
                offset.normalize();
                float dot = local.m_x * offset.m_x + local.m_y * offset.m_y + local.m_z * offset.m_z;
                if (bestDot <= dot) {
                    bestDot = dot;
                    found = true;
                    Vec3fScale(&offset, &offset, 1000.0f);
                    *target = playerPos + offset;
                }
            }
        }
    }
    return found;
}

// The splashes at both sides of the Great Fox: an effect appears where the line between two nodes crosses the water.
void stDxCorneria::WaterSplashUpdate() {
    Matrix mtx(true);
    m_terrain->getNodeMatrix(&mtx, 0, m_waterHighNode);
    Vec3f water = mtx.getTranslation();
    Vec3f pointsA[3];
    Vec3f pointsB[2];
    for (int i = 0; i < 3; i++) {
        Matrix mtx(true);
        m_greatFox->getNodeMatrix(&mtx, 0, m_splashANode[i]);
        pointsA[i].m_x = mtx.m[0][3];
        pointsA[i].m_y = mtx.m[1][3];
        pointsA[i].m_z = mtx.m[2][3];
    }
    for (int i = 0; i < 2; i++) {
        Matrix mtx(true);
        m_greatFox->getNodeMatrix(&mtx, 0, m_splashBNode[i]);
        float z = mtx.m[2][3];
        float y = mtx.m[1][3];
        float x = mtx.m[0][3];
        pointsB[i].set(x, y, z);
    }

    Vec3f splashA;
    Vec3f splashB;
    bool inWaterA;
    bool inWaterB;
    {
        Vec3f level = water;
        Vec3f* points = pointsA;
        if (points[0].m_y < level.m_y) {
            inWaterA = true;
            splashA = points[0];
        } else {
            for (int i = 0; i < 2; i++) {
                if (points[i + 1].m_y < level.m_y) {
                    inWaterA = true;
                    float t = (level.m_y - points[i].m_y) / (points[i + 1].m_y - points[i].m_y);
                    splashA = points[i + 1] - points[i];
                    Vec3fScale(&splashA, &splashA, t);
                    Vec3fAdd(&splashA, &splashA, &points[i]);
                    goto foundA;
                }
            }
            inWaterA = false;
        }
    }
foundA:
    if (m_splashAActive) {
        if (!inWaterA) {
            g_ecMgr->endEffect(m_splashAEffect);
            m_splashAEffect = 0;
        } else {
            g_ecMgr->setPos(m_splashAEffect, &splashA);
        }
    } else if (inWaterA == true) {
        m_splashAEffect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_shibuki);
        g_ecMgr->setPos(m_splashAEffect, &splashA);
    }
    m_splashAActive = inWaterA;

    {
        Vec3f level = water;
        Vec3f* points = pointsB;
        if (points[0].m_y < level.m_y) {
            inWaterB = true;
            splashB = points[0];
        } else {
            for (int i = 0; i < 1; i++) {
                if (points[i + 1].m_y < level.m_y) {
                    inWaterB = true;
                    float t = (level.m_y - points[i].m_y) / (points[i + 1].m_y - points[i].m_y);
                    splashB = points[i + 1] - points[i];
                    Vec3fScale(&splashB, &splashB, t);
                    Vec3fAdd(&splashB, &splashB, &points[i]);
                    goto foundB;
                }
            }
            inWaterB = false;
        }
    }
foundB:
    if (m_splashBActive) {
        if (!inWaterB) {
            g_ecMgr->endEffect(m_splashBEffect);
            m_splashBEffect = 0;
            if (m_soundSplashHandle >= 0) {
                m_soundSplash.stopSE(m_soundSplashHandle, 20);
            }
            m_soundSplashHandle = -1;
        } else {
            g_ecMgr->setPos(m_splashBEffect, &splashB);
            m_soundSplash.setPos(&splashB);
        }
    } else if (inWaterB == true) {
        m_splashBEffect = g_ecMgr->setEffect(ef_ptc_stg_dx_corneria_shibuki);
        g_ecMgr->setPos(m_splashBEffect, &splashB);
        m_soundSplash.setPos(&splashB);
        m_soundSplashHandle = m_soundSplash.playSE(snd_se_stage_Corneria_hikouon2, -1, 0, -1);
    }
    m_splashBActive = inWaterB;
}

// One slot of the beams: starts the beam at its node, lets it fly along its direction and ends it.
void stDxCorneriaBeam::update(float deltaFrame, grMadein* source) {
    switch (m_state) {
        case 0:
            break;
        case 1:
            m_ground->startEntity();
            m_ground->setVisibility(1);
            m_hit->resetBeam();
            m_ground->setMotion(0);
            {
                gfModelAnimation* anim = m_ground->m_modelAnims[0];
                if (anim != NULL) {
                    anim->setFrame(0.0f);
                    anim->setLoop(false);
                }
            }
            m_state = 2;
            // FALL-THROUGH
        case 2:
            if (!m_ground->isEndEntity()) {
                if (source != NULL) {
                    Matrix mtx(true);
                    source->getNodeMatrix(&mtx, 0, m_node);
                    m_ground->setMatrix(&mtx, false);
                    if (m_fromArwing) {
                        mtx.m[2][3] = 0.0f;
                    }
                    if (m_hit->isEndEntity()) {
                        int power = m_power;
                        m_hit->getOverwriteAttackData()->m_power = power;
                        m_hit->startEntity();
                    }
                    m_hit->setMatrix(&mtx, false);
                }
                break;
            }
            m_state = 3;
            m_timer = 0.0f;
            goto fly;
        case 4: {
        fly:
            m_timer += deltaFrame;
            if (m_homing) {
                Vec3f pos = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.getTranslation();
                if (-20.0f <= pos.m_z && pos.m_z <= 20.0f) {
                    Matrix inverse = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                    fn_8003E5B4(&inverse);
                    Vec3f direction;
                    inverse.mulVec(&sBeamAPos, &direction);
                    Vec3f hitPos;
                    Vec3f hitNormal;
                    if (stRayCheck(&pos, &direction, &hitPos, &hitNormal, false, NULL, false, 1)) {
                        u32 effect = g_ecMgr->setEffect((EfID)0x18);
                        g_ecMgr->setPos(effect, &hitPos);
                        m_timer = 10000.0f;
                        sBeamSound.setPos(&hitPos);
                        sBeamSound.playSE((SndID)0x50, -1, 0, -1);
                    }
                }
            }
            if (m_timer <= 300.0f && m_hit->m_hit) {
                // MATCH-ONLY: the address of a temporary puts the vector where the original stack frame has it.
                const Vec3f* move = &Vec3f(m_hit->m_angle, 0.0f, 0.0f);
                fn_8003F074(&m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix,
                            move->m_x, move->m_y, move->m_z);
                Vec3f effectPos = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.getTranslation();
                effectPos.m_z = 0.0f;
                u32 effect = g_ecMgr->setEffect((EfID)0x18);
                g_ecMgr->setPos(effect, &effectPos);
                m_timer = 10000.0f;
                sBeamSound.setPos(&effectPos);
                sBeamSound.playSE((SndID)0x50, -1, 0, -1);
            }
            if (300.0f < m_timer) {
                m_ground->endEntity();
                m_ground->setVisibility(0);
                m_state = 0;
                const Vec3f* parkedA = &Vec3f(-1000.0f, 0.0f, 0.0f);
                Matrix& groundMtx = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                groundMtx.m[0][3] = parkedA->m_x;
                groundMtx.m[1][3] = parkedA->m_y;
                groundMtx.m[2][3] = parkedA->m_z;
                m_hit->endEntity();
                const Vec3f* parkedB = &Vec3f(-1000.0f, 0.0f, 0.0f);
                Matrix& hitMtx = m_hit->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                hitMtx.m[0][3] = parkedB->m_x;
                hitMtx.m[1][3] = parkedB->m_y;
                hitMtx.m[2][3] = parkedB->m_z;
                break;
            }
            if (m_fromArwing) {
                if (m_hit->m_reflected) {
                    m_hit->m_reflected = false;
                    const Vec3f* move = &Vec3f(m_hit->m_angle, 0.0f, 0.0f);
                    fn_8003F074(&m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix,
                                move->m_x, move->m_y, move->m_z);
                    fn_8003EBF4(&m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix, 3.1415927f);
                    m_timer = 0.0f;
                } else {
                    const Vec3f* move = &Vec3f(-6.0f, 0.0f, 0.0f);
                    fn_8003F074(&m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix,
                                move->m_x, move->m_y, move->m_z);
                }
                Vec3f pos = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.getTranslation();
                pos.m_z = 0.0f;
                Matrix& hitMtx = m_hit->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                hitMtx.m[0][3] = pos.m_x;
                hitMtx.m[1][3] = pos.m_y;
                hitMtx.m[2][3] = pos.m_z;
            } else {
                if (m_state == 3) {
                    if (m_aimed) {
                        Vec3f pos = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.getTranslation();
                        m_direction = m_target - pos;
                        float distanceSq = m_direction.m_x * m_direction.m_x + m_direction.m_y * m_direction.m_y
                                           + m_direction.m_z * m_direction.m_z;
                        if (1.0f < distanceSq) {
                            m_direction.normalize();
                            Vec3fScale(&m_direction, &m_direction, 6.0f);
                        } else {
                            Matrix inverse = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                            fn_8003E5B4(&inverse);
                            inverse.mulVec(&Vec3f(-6.0f, 0.0f, 0.0f), &m_direction);
                        }
                    } else {
                        Matrix inverse = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                        fn_8003E5B4(&inverse);
                        inverse.mulVec(&Vec3f(-6.0f, 0.0f, 0.0f), &m_direction);
                    }
                }
                Vec3f pos = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix.getTranslation();
                Vec3f step;
                step.m_x = m_direction.m_x;
                step.m_y = m_direction.m_y;
                step.m_z = m_direction.m_z;
                float scale = m_hit->m_scale;
                Vec3fScale(&step, &step, deltaFrame);
                step.m_x *= scale;
                Vec3fAdd(&pos, &pos, &step);
                Matrix& groundMtx = m_ground->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                groundMtx.m[0][3] = pos.m_x;
                groundMtx.m[1][3] = pos.m_y;
                groundMtx.m[2][3] = pos.m_z;
                Matrix& hitMtx = m_hit->m_calcWorldCallBack.m_nodeCallbackDatas[0].m_matrix;
                hitMtx.m[0][3] = pos.m_x;
                hitMtx.m[1][3] = pos.m_y;
                hitMtx.m[2][3] = pos.m_z;
            }
            m_state = 4;
            break;
        }
    }
}

// True if a fighter stands inside the box spanned by the two corners.
bool stDxCorneria::checkRectInAnyPlayer(Vec3f* a, Vec3f* b) {
    Vec3f high(corneriaMax(a->m_x, b->m_x), corneriaMax(a->m_y, b->m_y), corneriaMax(a->m_z, b->m_z));
    Vec3f low(corneriaMin(a->m_x, b->m_x), corneriaMin(a->m_y, b->m_y), corneriaMin(a->m_z, b->m_z));
    for (u32 i = 0; i < 4; i++) {
        Vec3f playerPos;
        if (getPlayerPosition(i, &playerPos)) {
            if (low.m_x <= playerPos.m_x && playerPos.m_x <= high.m_x && low.m_y <= playerPos.m_y &&
                playerPos.m_y <= high.m_y && low.m_z <= playerPos.m_z && playerPos.m_z <= high.m_z) {
                return true;
            }
        }
    }
    return false;
}

// The Great Fox dives into the water and comes back up: a coroutine like the planks of New Pork City.
void stDxCorneria::GFoxFallUpdate(float deltaFrame) {
    volatile float& height = m_fallHeight; // MATCH-ONLY: see CORNERIA_SAVE
    switch (m_seq.m_line) {
        case 0:
            CORNERIA_SAVE(m_seq, 0x742);
            // FALL-THROUGH
        case 0x742:
            while (true) {
                while (terrainPhase(m_terrain, 0) != 1) {
                    CORNERIA_SAVE(m_seq, 0x74D);
                    return;
        case 0x74D:;
                }
                while (terrainPhase(m_terrain, 0) != 0) {
                    CORNERIA_SAVE(m_seq, 0x753);
                    return;
        case 0x753:;
                }
                while (terrainPhase(m_terrain, 200) != 2) {
                    CORNERIA_SAVE(m_seq, 0x759);
                    return;
        case 0x759:;
                }
                if (randi(3) != 0) {
                    OSReport("GFox Fall Skip...\n");
                    continue;
                }
                m_fallTime = 0.0f;
                m_fallSpeed = 0.0f;
                while (m_fallTime < 900.0f) {
                    m_fallTime = m_fallTime + deltaFrame;
                    float t = m_fallSpeed / 0.005f;
                    float brake = m_fallSpeed * t + (-0.0025f * t) * t;
                    if (m_fallHeight - -230.0f > brake) {
                        m_fallSpeed = corneriaMin(m_fallSpeed + 0.005f * deltaFrame, 3.0f);
                    } else {
                        m_fallSpeed = corneriaMax(m_fallSpeed - 0.005f * deltaFrame, 0.005f);
                    }
                    height = corneriaMax(m_fallHeight - m_fallSpeed * deltaFrame, -230.0f);
                    CORNERIA_SAVE(m_seq, 0x782);
                    return;
        case 0x782:;
                }
                while (0.0f > m_fallHeight) {
                    float t = m_fallSpeed / 0.005f;
                    float brake = m_fallSpeed * t + (-0.0025f * t) * t;
                    if (-m_fallHeight > brake) {
                        m_fallSpeed = corneriaMin(m_fallSpeed + 0.005f * deltaFrame, 3.0f);
                    } else {
                        m_fallSpeed = corneriaMax(m_fallSpeed - 0.005f * deltaFrame, 0.005f);
                    }
                    height = corneriaMin(m_fallHeight + m_fallSpeed * deltaFrame, 0.0f);
                    CORNERIA_SAVE(m_seq, 0x79A);
                    return;
        case 0x79A:;
                }
            }
    }
}

// The Great Fox sways: a random acceleration pushes it around inside a box.
void stDxCorneria::GFoxUpdate(float deltaFrame) {
    if (m_swayTimer <= 0.0f) {
        float range = m_param->m_swayWaitMax - m_param->m_swayWaitMin;
        m_swayTimer = m_param->m_swayWaitMin + range * randf();
        m_swayAccelX = m_param->m_swayAccel * (1.0f - 2.0f * randf());
        m_swayAccelY = m_param->m_swayAccel * (1.0f - 2.0f * randf());
    }
    m_swayTimer -= deltaFrame;
    m_swaySpeedX += m_swayAccelX * deltaFrame;
    m_swaySpeedX = corneriaMax(-m_param->m_swaySpeedLimit, corneriaMin(m_param->m_swaySpeedLimit, m_swaySpeedX));
    m_swaySpeedY += m_swayAccelY * deltaFrame;
    m_swaySpeedY = corneriaMax(-m_param->m_swaySpeedLimit, corneriaMin(m_param->m_swaySpeedLimit, m_swaySpeedY));
    m_swayX += m_swaySpeedX * deltaFrame;
    m_swayY += m_swaySpeedY * deltaFrame;
    if (m_swayX > m_param->m_swayLimitX) {
        m_swayAccelX = -m_param->m_swayAccel;
    } else if (m_swayX < -m_param->m_swayLimitX) {
        m_swayAccelX = m_param->m_swayAccel;
    }
    if (m_swayY > m_param->m_swayLimitY) {
        m_swayAccelY = -m_param->m_swayAccel;
    } else if (m_swayY < -m_param->m_swayLimitY) {
        m_swayAccelY = m_param->m_swayAccel;
    }
    Matrix mtx(true);
    m_greatFox->getNodeMatrix(&mtx, 0, m_nullNode);
    Vec3f pos = mtx.getTranslation();
    m_soundBase.setPos(&pos);
    if (m_soundBaseHandle == 0) {
        m_soundBaseHandle = m_soundBase.playSE(snd_se_stage_Corneria_hikouon, -1, 0, -1);
    }
}

// HYPOTHESIS: the tuning of the sway of the Pokemon Trainer's base: shortest / longest wait, acceleration, speed limit
// and the area it stays in (without an Arwing over it and with one).
static float sBaseWaitMin = 30.0f;
static float sBaseWaitMax = 180.0f;
static float sBaseAccel = 0.005f;
static float sBaseSpeedLimit = 0.4f;
static float sBaseMinX[2] = {-100.0f, -100.0f};
static float sBaseMinY[2] = {20.0f, -10.0f};
static float sBaseMaxX[2] = {100.0f, 100.0f};
static float sBaseMaxY[2] = {70.0f, 20.0f};

// The base of the Pokemon Trainer sways the same way; the trainer positions follow its nodes.
void stDxCorneria::PTBaseUpdate(float deltaFrame) {
    if (m_baseTimer <= 0.0f) {
        float range = sBaseWaitMax - sBaseWaitMin;
        m_baseTimer = sBaseWaitMin + range * randf();
        m_baseAccelX = sBaseAccel * (1.0f - 2.0f * randf());
        m_baseAccelY = sBaseAccel * (1.0f - 2.0f * randf());
    }
    m_baseTimer -= deltaFrame;
    m_baseSpeedX += m_baseAccelX * deltaFrame;
    m_baseSpeedX = corneriaMax(-sBaseSpeedLimit, corneriaMin(sBaseSpeedLimit, m_baseSpeedX));
    m_baseSpeedY += m_baseAccelY * deltaFrame;
    m_baseSpeedY = corneriaMax(-sBaseSpeedLimit, corneriaMin(sBaseSpeedLimit, m_baseSpeedY));
    m_baseX += m_baseSpeedX * deltaFrame;
    m_baseY += m_baseSpeedY * deltaFrame;
    int mode = 0;
    int kind = m_arwingKind;
    if (kind != 0 && kind == 1) {
        mode = 1;
    }
    if (m_baseX > sBaseMaxX[mode]) {
        m_baseAccelX = -sBaseAccel;
    } else if (m_baseX < sBaseMinX[mode]) {
        m_baseAccelX = sBaseAccel;
    }
    if (m_baseY > sBaseMaxY[mode]) {
        m_baseAccelY = -sBaseAccel;
    } else if (m_baseY < sBaseMinY[mode]) {
        m_baseAccelY = sBaseAccel;
    }
    if (m_trainerBase != NULL) {
        grNodeCallbackData* data = m_trainerBase->m_calcWorldCallBack.m_nodeCallbackDatas;
        Vec3f pos(m_baseX, m_baseY, -150.0f);
        data->m_matrix.m[0][3] = pos.m_x;
        data->m_matrix.m[1][3] = pos.m_y;
        data->m_matrix.m[2][3] = pos.m_z;
        for (int i = 0; i < 4; i++) {
            Matrix mtx(true);
            m_trainerBase->getNodeMatrix(&mtx, 0, m_trainerNode[i]);
            float z = mtx.m[2][3];
            float y = mtx.m[1][3];
            float x = mtx.m[0][3];
            m_pokeTrainerPos[i].set(x, y, z);
        }
    }
}

// The hit box of an Arwing's beam.
void stDxCorneria::setBeamAAttack(grDxCorneriaBeam* beam) {
    beam->setAttack(0.5f, &sBeamAPos);
    beam->m_angle = sBeamAPos.m_x;
    soCollisionAttackData* attack = beam->getOverwriteAttackData();
    attack->m_nodeIndex = 0;
    attack->m_power = 6;
    attack->m_vector = 10;
    attack->m_reactionEffect = 25;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 10;
    attack->m_size = 0.5f;
    attack->m_offsetPos.m_x = sBeamAPos.m_x;
    attack->m_offsetPos.m_y = sBeamAPos.m_y;
    attack->m_offsetPos.m_z = sBeamAPos.m_z;
    attack->m_attribute = 0;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_soundLevel = 0;
    attack->m_soundAttribute = 1;
    attack->m_noScale = 0;
    attack->m_isDirect = 0;
    attack->m_targetLr = 0;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = 1;
    attack->m_isReflectable = 1;
    attack->m_isAbsorbable = 1;
    attack->m_serialHitFrame = 16;
    attack->m_isInvalidInvincible = 0;
    attack->m_isInvalidXlu = 0;
    attack->m_lrCheck = 0;
    attack->m_isCatch = 0;
    attack->m_noTeam = 0;
    attack->m_noHitStop = 1;
    attack->m_noEffect = 0;
    attack->m_noTransaction = 0;
    attack->m_shapeType = soCollision::Shape_Capsule;
    beam->setAttackPreset(grMadein::Attack_Overwrite);
}

// The hit box of a shot of the Great Fox.
void stDxCorneria::setBeamGAttack(grDxCorneriaBeam* beam) {
    beam->setAttack(2.0f, &sBeamGPos);
    beam->m_angle = 1.5f * sBeamGPos.m_x;
    beam->m_reflectable = false;
    soCollisionAttackData* attack = beam->getOverwriteAttackData();
    attack->m_nodeIndex = 0;
    attack->m_power = 30;
    attack->m_vector = 10;
    attack->m_reactionEffect = 80;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 70;
    attack->m_size = 2.0f;
    attack->m_offsetPos.m_x = sBeamGPos.m_x;
    attack->m_offsetPos.m_y = sBeamGPos.m_y;
    attack->m_offsetPos.m_z = sBeamGPos.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Electric;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_setOffOn = 1;
    attack->m_setOffThru = 0;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_Large;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Fire;
    attack->m_noScale = 0;
    attack->m_isDirect = 0;
    attack->m_targetLr = 0;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = 1;
    attack->m_isReflectable = 1;
    attack->m_isAbsorbable = 1;
    attack->m_serialHitFrame = 16;
    attack->m_isInvalidInvincible = 0;
    attack->m_isInvalidXlu = 0;
    attack->m_lrCheck = 0;
    attack->m_isCatch = 0;
    attack->m_noTeam = 0;
    attack->m_noHitStop = 1;
    attack->m_noEffect = 0;
    attack->m_noTransaction = 0;
    attack->m_shapeType = soCollision::Shape_Capsule;
    beam->setAttackPreset(grMadein::Attack_Overwrite);
}

// The hit box of the Great Fox's cannon.
void stDxCorneria::setGFoxCanonAttack(grDxCorneria* ground) {
    ground->setAttack(4.0f, &sCanonPos);
    soCollisionAttackData* attack = ground->getOverwriteAttackData();
    attack->m_nodeIndex = 0;
    attack->m_power = 30;
    attack->m_vector = 10;
    attack->m_reactionEffect = 80;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 70;
    attack->m_size = 4.0f;
    attack->m_offsetPos.m_x = sCanonPos.m_x;
    attack->m_offsetPos.m_y = sCanonPos.m_y;
    attack->m_offsetPos.m_z = sCanonPos.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Electric;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_Large;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Fire;
    attack->m_noScale = 0;
    attack->m_isDirect = 0;
    attack->m_targetLr = 0;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = 1;
    attack->m_isReflectable = 0;
    attack->m_isAbsorbable = 0;
    attack->m_serialHitFrame = 16;
    attack->m_isInvalidInvincible = 0;
    attack->m_isInvalidXlu = 0;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
    attack->m_isCatch = 0;
    attack->m_noTeam = 0;
    attack->m_noHitStop = 1;
    attack->m_noEffect = 0;
    attack->m_noTransaction = 0;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->setAttackPreset(grMadein::Attack_Overwrite);
}

void stDxCorneria::setAppearKind(u8 kind) {
    m_appearKind = kind;
}

bool stDxCorneria::startAppear() {
    int index = randi(5);
    if ((u32)index >= 4) {
        index = 4;
    }
    int base = m_appearKind * 5;
    int arg = base + index;
    IfSmashAppearTask* task = m_appearTask;
    if (task != NULL) {
        task->start(arg);
    }
    m_appearing = 1;
    return true;
}

void stDxCorneria::endAppear() {
    if (isAppear()) {
        if (m_appearTask != NULL) {
            m_appearTask->stop(0);
        }
    }
}

bool stDxCorneria::isStartAppearTimming() {
    return m_appearing != 1;
}

bool stDxCorneria::isAppear() {
    return m_appearTask->isPlaying();
}

void stDxCorneria::forceStopAppear() {
    if (m_appearTask != NULL) {
        m_appearTask->stop(1);
    }
}

IfSmashAppearTask* stDxCorneria::getAppearTask() {
    return m_appearTask;
}

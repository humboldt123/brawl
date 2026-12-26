#define ST_ADVENTURE2_IMPL
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
// BYTES: entryGimmick reads the keep kind of the sound trigger records with a plain byte load (lbz), as st_trigger.o does.
#define ST_TRIGGER_DATA_BYTE_VIEW
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // the model index of a path record is read as an unsigned byte

#include <OS/OSError.h>
#include <ad/ad_keep_manager.h>
#include <ai/ai_mgr.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adventure.h>
#include <cm/cm_controller_ai.h>
#include <ec/ec_mgr.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ef/ef_screen.h>
#include <gf/gf_area_manager.h>
#include <st/st_shadow.h>
#include <em/em_manager.h>
#include <em/em_weapon_manager.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gm/gm_global_record.h>
#include <gr/collision/gr_collision_manager.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_adventure_motion_ground.h>
#include <gr/gr_adventure_final.h>
#include <gr/gr_gimmick_adv_spring.h>
#include <gr/gr_gimmick_catapult.h>
#include <gr/gr_gimmick_ladder.h>
#include <gr/gr_hit_circle_observer.h>
#include <gr/ground.h>
#include <if/if_adv_mngr.h>
#include <if/if_mngr.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <memory.h>
#include <mu/menu.h>
#include <gm/gm_common.h>
#include <ad/ad_static_data.h>
#include <OS/OSTime.h>
#include <string.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_resnode.h>
#include <snd/snd_system.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/gr_adventure_attack_switch.h>
#include <sora_adv_stage/gr_adventure_attack_switch_once.h>
#include <sora_adv_stage/gr_adventure_background.h>
#include <sora_adv_stage/gr_adventure_barrel_cannon.h>
#include <sora_adv_stage/gr_adventure_block_mng.h>
#include <sora_adv_stage/gr_adventure_block_sympathetic_manager.h>
#include <sora_adv_stage/gr_adventure_motion_punch_slider.h>
#include <sora_adv_stage/gr_adventure_move_circle_attack_ground.h>
#include <sora_adv_stage/gr_adventure_punch_slider.h>
#include <sora_adv_stage/gr_adventure_truck.h>
#include <sora_adv_stage/gr_adventure_break_floor.h>
#include <sora_adv_stage/gr_adventure_elasticity.h>
#include <sora_adv_stage/gr_adventure_elevator.h>
#include <sora_adv_stage/gr_adventure_enemy_creator.h>
#include <sora_adv_stage/gr_adventure_fallingrock.h>
#include <sora_adv_stage/gr_adventure_firepillar.h>
#include <sora_adv_stage/gr_adventure_mine_manager.h>
#include <sora_adv_stage/gr_adventure_motion_attack_ground.h>
#include <sora_adv_stage/gr_adventure_move_attack_trigger_once.h>
#include <sora_adv_stage/gr_adventure_motion_ground_attach.h>
#include <sora_adv_stage/gr_adventure_move4_ground.h>
#include <sora_adv_stage/gr_adventure_move_ground.h>
#include <sora_adv_stage/gr_adventure_ringlift.h>
#include <sora_adv_stage/gr_adventure_shutter.h>
#include <sora_adv_stage/gr_adventure_static.h>
#include <sora_adv_stage/gr_adventure_tikuwa.h>
#include <sora_adv_stage/gr_adventure_rebirth_pos.h>
#include <sora_adv_stage/gr_adventure_savepoint.h>
#include <sora_adv_stage/gr_adventure_warpzone.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <sora_adv_stage/st_adventure2_gimmick_data.h>
#include <sora_adv_stage/st_trigger_actor.h>
#include <sora_adv_stage/st_adventure_info_emcorps.h>
#include <sora_adv_stage/st_adventure_info_mediation.h>
#include <sora_adv_stage/st_adventure_menu_savepoint.h>
#include <st/st_enemy_id_manager.h>
#include <st/st_positions.h>
#include <st/st_trigger.h>
#include <st/st_trigger_actor_common.h>
#include <st/st_utility.h>
#include <types.h>

// MATCH-ONLY: the original emits the ground names before the fighter and game-mode reports.
// Keep the strings in one place so template instantiation order does not move those reports.
static char s_stageName[] = "stAdventure2";
static char s_loadDefaultScene[] = "load default scene\n";
static char s_grAdventureMainBgName[] = "grAdventureMainBg";
// MATCH-ONLY: initializeAdventure uses these two names for the position grounds.
#pragma force_active on
char g_stAdventure2FighterPosName[] = "grAdventureFighterPos";
char g_stAdventure2RebirthPosName[] = "grAdventureRebirthPos";
#pragma force_active reset
static char s_soundTriggerMagic[] = "GSND";
static char s_soundAreaTriggerMagic[] = "GASD";
static char s_grAdventurePunchSliderName[] = "grAdventurePunchSlider";
static char s_grAdventureBarrelCannonName[] = "grAdventureBarrelCannon";
static char s_grAdventureSwitchName[] = "grAdventureSwitch";
static char s_grAdventureDoorName[] = "grAdventureDoor";
static char s_grAdventureDoorBombFactoryName[] = "grAdventureDoorBombFactory";
static char s_grAdventureDoorThreePinName[] = "grAdventureDoorThreePin";
static char s_grAdventureDoorBossName[] = "grAdventureDoorBoss";
static char s_grAdventureWarpZoneName[] = "grAdventureWarpZone";
static char s_grAdventureBlockPosName[] = "grAdventureBlockPos";
static char s_grAdventureBlockSympatheticManagerName[] = "grAdventureBlockSympatheticManager";
static char s_grAdventureMoveGroundName[] = "grAdventureMoveGround";
static char s_grAdventureMove4GroundName[] = "grAdventureMove4Ground";
static char s_grAdventureShutterName[] = "grAdventureShutter";
static char s_grAdventureMotionGroundName[] = "grAdventureMotionGround";
static char s_grAdventureMotionGroundAttachName[] = "grAdventureMotionGroundAttach";
static char s_grAdventureMoveAttackGroundName[] = "grAdventureMoveAttackGround";
static char s_grAdventureMoveCircleAttackGroundName[] = "grAdventureMoveCircleAttackGround";
static char s_grAdventureMotionAttackGroundName[] = "grAdventureMotionAttackGround";
static char s_grAdventureBreakFloorName[] = "grAdventureBreakFloor";
static char s_vectorLengthError[] = "vector length error";
static char s_pathLocator[] = "path_locator";
static char s_grGimmickForceScrollName[] = "grGimmickForceScroll";
static char s_grGimmickForceScrollRibirthPosName[] = "grGimmickForceScrollRibirthPos";
static char s_grGimmickCameraDemoPathName[] = "grGimmickCameraDemoPath";
static char s_grGimmickAdvSpringName[] = "grGimmickAdvSpring";
static char s_grAdventureStaticModelName[] = "grAdventureStaticModel";
static char s_grAdventureFallingRockName[] = "grAdventureFallingRock";
static char s_grAdventureFirePillarName[] = "grAdventureFirePillar";
static char s_grAdventureMineManagerName[] = "grAdventureMineManager";
static char s_grAdventureMoveAttackTriggerOnceName[] = "grAdventureMoveAttackTriggerOnce";
static char s_grAdventureAttackSwitchOnceName[] = "grAdventureAttackSwitchOnce";
static char s_grAdventureRingLiftName[] = "grAdventureRingLift";
static char s_grAdventureElevatorName[] = "grAdventureElevator";
static char s_grAdventureEnemyCreatorName[] = "grAdventureEnemyCreator";
static char s_grAdventureElasticityName[] = "grAdventureElasticity";
static char s_grAdventureTikuwaName[] = "grAdventureTikuwa";
static char s_grAdventureKingStatueName[] = "grAdventureKingStatue";
static char s_grAdventureSavePointName[] = "grAdventureSavePoint";
static char s_grAdventureNewItemBoxName[] = "grAdventureNewItemBox";
#pragma explicit_zero_data on
static char s_emptyNodeName[] = ""; // BYTES: the original has the empty name in .data with the other names
#pragma explicit_zero_data reset
static char s_grAdventureFinalName[] = "grAdventureFinal";

#define MSL_VECTOR_LENGTH_ERROR_TEXT s_vectorLengthError
#include <sora_adv_stage/msl_vector.h>

// Forward declaration matching src/mo_adv_stage/st_adv_versus_item_drop.cpp
class stAdventureVersusItemDrop : public gfTask {
public:
    stPositions* m_positions;   // 0x40
    itGenSheetKind m_sheetKind; // 0x44
    u8 m_isActive;              // 0x4C
    u8 m_isReady;               // 0x4D
    u8 m_isStarted;             // 0x4E
    u32 m_minInterval;          // 0x50
    u32 m_maxInterval;          // 0x54
    u32 m_interval;             // 0x58
    u32 m_frame;                // 0x5C
    u32 m_waitFrame;            // 0x60

    stAdventureVersusItemDrop(const itGenSheetKind& sheetKind) :
        gfTask("stAdventureVersusItemDrop", static_cast<gfTask::Category>(0x21), 1, 13, true),
        m_positions(NULL), m_sheetKind(sheetKind), m_isActive(false), m_isReady(false), m_isStarted(false),
        m_minInterval(0), m_maxInterval(0), m_interval(0), m_frame(0), m_waitFrame(0) { }
    virtual void processUpdate();
    virtual ~stAdventureVersusItemDrop();
    void reset();
    void ready(stPositions* positions, u32 minInterval, u32 maxInterval);
    void start();
    void end();
    bool isReady();
    bool isStarted();
};

static_assert(sizeof(stAdventureVersusItemDrop) == 0x64, "Class is wrong size!");

// HYPOTHESIS: a fighter of the versus stages, one record of the enemy creator container (magic "GFG1"). The members are
// named after the gmPlayerInitData members findFighterFromGimmickData copies them to.
struct grAdventureFighterData {
    u8 m_characterKind;      // 0x00
    s8 m_stockCount;         // 0x01
    u8 m_colorNo;            // 0x02
    u8 m_0x3;                // 0x03
    u8 m_0x4;                // 0x04
    bool m_isEnemy;          // 0x05: 0 puts the fighter in team 1 and gives it a trigger
    bool m_0x6;              // 0x06
    bool m_isMetal;          // 0x07
    bool m_0x8;              // 0x08
    bool m_isSpycloak;       // 0x09
    bool m_isSlowFall;       // 0x0A HYPOTHESIS: lowers the gravity
    bool m_isNoVoice;        // 0x0B
    bool m_0xC;              // 0x0C
    bool m_0xD;              // 0x0D
    bool m_0xE;              // 0x0E
    bool m_0xF;              // 0x0F
    bool m_isStamina;        // 0x10
    bool m_0x11;             // 0x11
    u8 m_cpuType;            // 0x12
    u8 m_cpuRank;            // 0x13
    u8 m_playerNo;           // 0x14
    u8 m_modelKind;          // 0x15: 1 and 2 force the two special color files
    u8 _16[2];
    u16 m_startDamage;       // 0x18
    u16 m_hitPointMax;       // 0x1A
    u16 m_handicap;          // 0x1C
    u8 _1E[2];
    u16 m_glowAttack;        // 0x20
    u16 m_glowDefense;       // 0x22
    float m_attackReactionMul;  // 0x24
    float m_damageReactionMul;  // 0x28
    float m_scale;           // 0x2C
    u8 _30[0x20];
    stTriggerData m_trigger; // 0x50
};
static_assert(sizeof(grAdventureFighterData) == 0x54, "Class is wrong size!");

// The three flag bytes gmPlayerInitData keeps at 0x1B. HYPOTHESIS: a view that names the bits gm_global_mode_melee.h leaves
// unnamed (that header is in an open pull request; the bits should become members there).
struct gmPlayerInitFlags {
    bool m_0x1B_7 : 1;
    bool m_0x1B_6 : 1;
    bool m_0x1B_5 : 1;
    bool m_isMetal : 1;
    bool m_0x1B_3 : 1;
    bool m_isSpycloak : 1;
    bool m_isSlowFall : 1; // HYPOTHESIS: findFighterFromGimmickData halves the gravity with it
    bool m_0x1B_0 : 1;
    bool m_isStamina : 1; // 0x1C
    bool m_0x1C_6 : 1;
    bool m_0x1C_5 : 1;
    bool m_isRebirthXlu : 1;
    bool : 4;
    bool m_0x1D_7 : 1; // 0x1D
    bool m_0x1D_6 : 1;
    bool m_0x1D_5 : 1;
    bool m_0x1D_4 : 1;
    bool m_0x1D_3 : 1;
    bool : 3;
};
static_assert(sizeof(gmPlayerInitFlags) == 3, "Class is wrong size!");

// BYTES: the valid flag of a new trigger record is one byte store; stTriggerData declares it as bitfields.
struct stTriggerBytes {
    u16 m_triggerId;
    u8 m_isValid;
    u8 m_keepKind;
};

// HYPOTHESIS: what stTrigger::setPluralTrigger reads: the trigger it turns valid, then up to five triggers to wait for.
struct stPluralTriggerParam {
    stTriggerData m_trigger;
    stTriggerBytes m_conditions[5];
    u8 m_18;
    u8 m_19;
    u8 _1A[2];
};
static_assert(sizeof(stPluralTriggerParam) == 0x1C, "Class is wrong size!");

// HYPOTHESIS: cmAdventureController::setBlownCorrectDamage and setRateOfFlyTimeToDamage (map names), still extern "C"
// stand-ins in main.dol.
extern "C" void fn_800A59D0(cmAdventureController* controller, const float* damage);
extern "C" void fn_800A59DC(cmAdventureController* controller, const float* rate);
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind); // BYTES: the callers give one of the three integers

extern stAdventure2* lbl_40_bss_15C;
extern u32 lbl_40_bss_148;
extern int g_ftItemEnabled;
extern emManager* g_emManager;
extern emWeaponManager* g_emWeaponManager;

// The four letters of a container magic as the number the file has.
static inline u32 toMagic(const char* text) { return *reinterpret_cast<const u32*>(text); }

static u32 s_gimmickMagics[75] = {
    toMagic("GMWA"), toMagic("GMWO"), toMagic("GET1"), toMagic("GET2"),
    toMagic("GFRT"), toMagic("GFT2"), toMagic("GITR"), toMagic("GTRR"),
    toMagic("GEPT"), toMagic("GEG1"), toMagic("GFG1"), toMagic("GFSR"),
    toMagic("GCAM"), toMagic("GITM"), toMagic("GRIM"), toMagic("GFIM"),
    toMagic("GNDV"), toMagic("GQUK"), toMagic("GEFF"), toMagic("GSTG"),
    toMagic("GMOV"), toMagic("GMV4"), toMagic("GSHT"), toMagic("GMOT"),
    toMagic("GMOA"), toMagic("GMVA"), toMagic("GMCA"), toMagic("GMEA"),
    toMagic("GMTA"), toMagic("GBRF"), toMagic("GFRK"), toMagic("GFPR"),
    toMagic("GMAO"), toMagic("GMRL"), toMagic("GELA"), toMagic("GTIK"),
    toMagic("GBC2"), toMagic("GBC1"), toMagic("GSPR"), toMagic("GCAT"),
    toMagic("GLAD"), toMagic("GTRC"), toMagic("GWND"), toMagic("GWD2"),
    toMagic("GBLT"), toMagic("GWAT"), toMagic("GHPE"), toMagic("GELE"),
    toMagic("GMSJ"), toMagic("GDOR"), toMagic("GDBF"), toMagic("GDTP"),
    toMagic("GDBS"), toMagic("GWAP"), toMagic("GSAV"), toMagic("GLOK"),
    toMagic("GLK2"), toMagic("GBLK"), toMagic("GSBK"), toMagic("GMIN"),
    toMagic("GENC"), toMagic("GDMD"), toMagic("GBKI"), toMagic("GIBS"),
    toMagic("GIB2"), toMagic("GMPS"), toMagic("GPS2"), toMagic("GSCN"),
    toMagic("GCMP"), toMagic("GKNG"), toMagic("GFIN"), toMagic("EPBM"),
    toMagic("EPSP"), toMagic("BLOC"), toMagic("ADSJ"),
};

// The collision manager instance (set by grCollisionManager's constructor).
extern grCollisionManager* lbl_805A0360;

void srReportLessRelease(const char* format, ...) {
}

// HYPOTHESIS: cmAdventureController::setCameraDegXAngle (map name), still an unnamed extern "C" stand-in in main.dol
// that takes the angle by pointer.
extern "C" void fn_800A5990(cmAdventureController* controller, float* zoom);

// HYPOTHESIS: an inline helper shared by appearanceFighterLocal and changeCamearaAdventureMode: the adventure camera
// parameters of the stage go to the adventure camera controller.
static inline void applyAdvCameraParam(stAdventure2* stage) {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL && stage->m_targetWeightData != NULL) {
        ctrl->setTargetWeightTable(stage->m_targetWeightData->m_weights);
    }
    if (ctrl != NULL && stage->m_advStageParam != NULL) {
        ctrl->_DC = stage->m_advStageParam->m_advCameraDC;
        fn_800A5990(ctrl, &stage->m_advStageParam->m_advCameraZoom);
        Vec2f rangeX(stage->m_advStageParam->m_advCameraRect.m_left, stage->m_advStageParam->m_advCameraRect.m_right);
        Vec2f rangeY(stage->m_advStageParam->m_advCameraRect.m_up, stage->m_advStageParam->m_advCameraRect.m_down);
        ctrl->_E8 = rangeX.m_x;
        ctrl->_EC = rangeX.m_y;
        ctrl->_F0 = rangeY.m_x;
        ctrl->_F4 = rangeY.m_y;
    }
}

static inline u8 GmGetAdventureGameLevel() {
    int level = g_GameGlobal->m_advData->m_difficultyLevel - g_GameGlobal->m_advData->unk4916;
    if (level < g_GameGlobal->m_advData->m_difficultyLevel - 5) {
        level = g_GameGlobal->m_advData->m_difficultyLevel - 5;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    return level;
}

template <class T, void (stAdventure2::*Fn)(T&)>
class stActTriggerCreteGimmick : public stTriggerCB, public stActTriggerFrameCBZero {
public:
    T m_data;

    stActTriggerCreteGimmick(const T& data) : m_data(data) { }
    virtual ~stActTriggerCreteGimmick() { }
    virtual void userProc() {
        if (lbl_40_bss_15C != NULL) {
            (lbl_40_bss_15C->*Fn)(m_data);
        }
    }
};

// HYPOTHESIS: a character kind to slot table (44 kinds; 0x23 for kinds outside it). The values group the
// transforming fighters (Zelda/Sheik, Samus/Zero Suit Samus, the Pokemon Trainer's Pokemon) under one slot.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

stClassInfoImpl<Stages::Adventure, stAdventure2> stAdventure2::bss_loc_14;

// HYPOTHESIS: an inline setup of the enemy weapon pool (the original inlines it into startLoadLocalData).
static inline void setupWeaponPool(emWeaponManager* manager, u32 count) {
    manager->clean();
    manager->m_freeList.resetTailFirst();
    manager->m_activeList.resetTailFirst();
    manager->m_numStageObjects = count;
    manager->m_stageObjects = new (Heaps::WeaponInstance) wnemSimple[manager->m_numStageObjects];
    for (u32 i = 0; i < manager->m_numStageObjects; i++) {
        manager->m_freeList.addTail(&manager->m_stageObjects[i]);
    }
}

static inline bool loadLocalEnemyData(stAdventure2* self) {
    if (g_emManager == NULL) {
        return true;
    }
    if (!self->m_flag550_3) {
        void* data = self->m_fileData->getData(Data_Type_Misc, 7, 0xFFFE);
        if (data != NULL) {
            self->m_enemyCreatorContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        }
        stDataMultiContainer* container = self->m_enemyCreatorContainer;
        if (container != NULL) {
            if (container->isMultiContainer()) {
                u32 magic = s_gimmickMagics[9];
                u16 enemyKind;
                u32 i;
                u32 nodeIdx = 0;
                stDataContainer* sub;
                while ((sub = container->searchContainer(magic, nodeIdx++)) != NULL) {
                    for (i = 0; i < sub->getDataNum(); i++) {
                        struct EnemyCreatorEntry {
                            u8 _0[0x1C];
                            u16 m_enemyKind;
                        };
                        EnemyCreatorEntry* entry = ((EnemyCreatorEntry*)(sub->getData(i)));
                        enemyKind = entry->m_enemyKind;
                        gfArchive* param;
                        gfArchive* brres;
                        gfArchive* enmCommon;
                        gfArchive* primFace;
                        self->getEnemyPac(&brres, &param, &enmCommon, &primFace, static_cast<EnemyKind>(enemyKind));
                        emManager::getInstance()->preloadArchive(param, brres, enmCommon, primFace, static_cast<EnemyKind>(enemyKind), true);
                        if (static_cast<int>(entry->m_enemyKind) == 4) {
                            self->m_preloadItemFlag0 = 1;
                        }
                        if (static_cast<int>(entry->m_enemyKind) == 0x19) {
                            self->m_preloadItemFlag1 = 1;
                        }
                    }
                }
            }
            delete self->m_enemyCreatorContainer;
            self->m_enemyCreatorContainer = NULL;
        }
        self->m_flag550_3 = true;
    }
    return emManager::getInstance()->isCompArchiveAll();
}

// HYPOTHESIS: inline interface helpers, each checks the manager again (the original repeats the null tests).
static inline void ifAdvRemoveAllStock() {
    if (g_IfAdvMngr != NULL) {
        while (g_IfAdvMngr->removeStock(0, 0) != 0x3E) {
        }
    }
}

static inline void ifAdvAddStock(u8 value) {
    if (g_IfAdvMngr != NULL) {
        g_IfAdvMngr->addStock(value, true);
    }
}

static inline void ifAdvAddStockSmb() {
    if (g_IfAdvMngr != NULL) {
        g_IfAdvMngr->addStockSmb();
    }
}

// HYPOTHESIS: one record of the adventure jump table (applyAdventureJumpTable), 0x2C bytes.
struct stAdventureJumpData {
    u32 m_jumpId;                  // 0x0
    u8 m_kind;                     // 0x4: 2 ends the adventure part
    u8 _5[3];
    u32 m_stepId;                  // 0x8
    char m_startPosNodeName[0x20]; // 0xC
};

// HYPOTHESIS: the state of a requested step change (0: save the Nana flags, 1: put the triggers to sleep, 2: jump).
extern u8 lbl_40_bss_16C;

static inline bool findJumpData(stAdventure2* stage, u32 jumpId, stAdventureJumpData*& jump) {
    if (stage->m_jumpTable == NULL) {
        return false;
    }
    for (u32 i = 0; i < stage->m_jumpTableCount; i++) {
        stAdventureJumpData* entry = &static_cast<stAdventureJumpData*>(stage->m_jumpTable)[i];
        if (entry->m_jumpId == jumpId) {
            jump = entry;
            return true;
        }
    }
    return false;
}

static inline bool isSpecialRestartMode() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (adv != NULL) {
        if (!(adv->m_mode != 1 && adv->m_mode != 2 && adv->m_mode != 3)) {
            return true;
        }
    }
    return false;
}

// HYPOTHESIS: CameraController::setPausedParam (copies the pause camera block).
extern "C" void fn_8009D158(CameraController* controller, cmStageParamPaused* param);

// HYPOTHESIS: cmAdventureController::warpTarget(pos, useOffset, lr): sets every target to pos (offset by lr).
extern "C" void fn_800A58C0(cmAdventureController* controller, Vec2f* pos, int useOffset, float lr);
// HYPOTHESIS: Stage's reader of the 32-float camera record (also used by Stage::initCameraParam).

static inline int getCharKindSlot(s8 kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

static inline bool isCommonEnemyPac(EnemyKind enemyKind) {
    if (enemyKind == 0x17 || enemyKind == 0x1C || (enemyKind >= 0x1F && enemyKind <= 0x23)) {
        return true;
    }
    return false;
}

// HYPOTHESIS: IfPlayer::setHeadCursorMode (map name), an unnamed extern "C" stand-in in main.dol.
extern "C" void fn_800E5174(IfPlayer* player, int mode);

// HYPOTHESIS: a four-character resource id read from a string literal (the literal stays in .data).
static inline u32 resMagic(const char* name) { return *((const u32*)(name)); }

// HYPOTHESIS: an unnamed Stage member in sora_melee stage.o that applies the adventure stage parameters.

// HYPOTHESIS: unnamed function: adKeepManager's item record.
struct stAdventure2KeepItemEntry {
    int m_kind;
    int m_variation;
    u8 m_count;
    bool m_keep;
};
extern "C" void fn_8015A434(void* keepManager, stAdventure2KeepItemEntry* entry);

// HYPOTHESIS: stTriggerMng keeps a table of observers at 0x4C with its count at 0x50; getEntryEnemyCountForEmGen
// returns how many enemies observer [index] pops at the given level.
struct stTriggerMngObserverView {
    u8 _0[0x4C];
    void** m_observers;
    u32 m_observerNum;
};

stAdventure2* stAdventure2::create() {
    return new (Heaps::StageInstance) stAdventure2();
}

stAdventure2::stAdventure2() :
    stCommonGimmick(s_stageName, Stages::Adventure),
    m_cameraPath(NULL),
    m_unk1B8(false),
    m_advStageParamContainer(NULL),
    m_advStageParam(NULL),
    m_targetWeightContainer(NULL),
    m_targetWeightData(NULL),
    m_bgmContainer(NULL),
    m_bgmTable(NULL),
    m_destroyBossParamContainer(NULL),
    m_destroyBossParams(NULL),
    m_versusDropItemContainer(NULL),
    m_versusDropItems(NULL),
    m_versusDropItemCount(0),
    m_enmCommonArchive(NULL),
    m_primFaceArchive(NULL),
    m_jumpTable(NULL),
    m_jumpTableCount(0),
    m_stepId(0),
    m_unk52C(0),
    m_flag550_0(true),
    m_flag550_1(false),
    m_flag550_2(false),
    m_flag550_3(false),
    m_flag550_4(false),
    m_flag550_6(false),
    m_flag550_7(false),
    m_isPlayerCameraSet(false),
    m_backGroundParams(NULL),
    m_enemyCreatorContainer(NULL),
    m_sndGroupId(-1),
    m_rebirthPos(0.0f, 0.0f, 0.0f),
    m_unk56C(0.0f, 0.0f, 0.0f),
    m_rebirthPosGimmick(NULL),
    m_area(NULL),
    m_pokeTrainerPointNum(0),
    m_pokeTrainerPointData(NULL),
    m_itemGenSheetKind(Stages::Adventure, 0),
    m_unk590(2),
    m_savepointMenu(NULL),
    m_cameraSubject(0, 1) {
    lbl_40_bss_15C = this;
    lbl_8059FF90->createWorld(8096.0f, 1024.0f);
    m_advData = g_GameGlobal->m_advData;
    m_stepId = m_advData->m_itemGenKind;
    m_itemGenSheetKind = itGenSheetKind(Stages::Adventure, m_stepId);
    m_fighterDeadEffectSizeRate = 0.8f;
    m_enemyDeadEffectSizeRate = 0.6f;
    memset(m_startPosNodeName, 0, sizeof(m_startPosNodeName));
    memset(&m_preloadItemFlags, 0, sizeof(m_preloadItemFlags));
    for (int i = 0; i < 13; i++) {
        m_itemPacArchives[i] = NULL;
    }
    for (int i = 0; i < 25; i++) {
        m_figureArchives[i] = NULL;
    }
    for (int i = 0; i < 162; i++) {
        m_enemyArchives[i] = NULL;
    }
    g_stTriggerMng->createActTriggerPointerList();
    stShadow* shadow = stShadow::create(0x10, 0x20);
    m_shadow = shadow;
    shadow->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = shadow;
    } else {
        gfTask* last = m_attachedTask;
        while (last->m_nextTask != NULL) {
            last = last->m_nextTask;
        }
        last->m_nextTask = shadow;
    }
    m_shadow->unk43_0 = 1;
    adKeepManager::getInstance()->useStepInTiming();
    g_efScreen->reset();
    m_cameraSubject.unRegist();
    if (m_stepId == 0x5B010100) {
        itManager* manager = itManager::getInstance();
        manager->m_unk1008 = 0;
    }
}

// HYPOTHESIS: inlines of the adventure data; the names follow adAutoSave::init, which has the same code.
static inline void resetPlayTime() {
    gmAdvData* playData = g_GameGlobal->m_advData;
    playData->m_playStamp = OSGetTime();
    gmAdvData* totalData = g_GameGlobal->m_advData;
    totalData->m_totalStamp = OSGetTime();
}

static inline void updatePlayTime() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (!advData->m_flags.m_unk1 && !advData->m_flags.m_unk0) {
        s64 playTicks = advData->m_playTicks;
        s64 totalTicks = advData->m_totalTicks;
        s64 playElapsed;
        s64 totalElapsed;
        s64 now = OSGetTime();
        playElapsed = now - g_GameGlobal->m_advData->m_playStamp;
        totalElapsed = now - g_GameGlobal->m_advData->m_totalStamp;
        playElapsed -= playElapsed % (OS_TIME_SPEED / 60);
        totalElapsed -= totalElapsed % (OS_TIME_SPEED / 60);
        if (!g_GameGlobal->m_advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        if (playTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            playTicks = OS_SEC_TO_TICKS((s64)3599999);
        }
        if (totalTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            totalTicks = OS_SEC_TO_TICKS((s64)3599999);
        }
        g_GameGlobal->m_advData->m_playTicks = playTicks;
        g_GameGlobal->m_advData->m_totalTicks = totalTicks;
        g_GameGlobal->m_advData->m_playFrames += playElapsed / (OS_TIME_SPEED / 60);
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        resetPlayTime();
    }
}

// The color file of a costume of a fighter.
static inline int getColorFileNo(int characterKind, int colorNo) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(characterKind);
    if (selchKind == 0x28) {
        return 0;
    }
    return muMenu::getFighterColorFileNo(selchKind, colorNo);
}

static inline void setAdventureCameraPath(CameraController* camera, grFixedPathCollection* path) {
    static_cast<cmAdventureController*>(camera->m_adventureController)->unkA0 =
        reinterpret_cast<cmAdventurePolygonCollection*>(path);
}

static inline void setControllerParam(cmAdventureController* controller, u16 param14, u16 param12) {
    controller->_14 = param14;
    controller->_12 = param12;
}

// BYTES: the report string is weak data, so it belongs to an inline function.
inline void removeAllEnemyId() {
    g_stEnemyIdManager->removeAll();
    srReportLessRelease("stEnemyIdManager::removeAll()\n");
}

// Counts the total time a last time.
static inline void stopTotalTime() {
    if (g_GameGlobal->m_advData->m_flags.m_unk3) {
        updatePlayTime();
        g_GameGlobal->m_advData->m_flags.m_unk3 = 0;
    }
}

// The figures of the stage are archives in the stage archive (misc 1000 to 1024).
static inline void createFigureArchives(stAdventure2* stage) {
    for (int i = 0; i <= 24; i++) {
        int size;
        void* data = stage->m_fileData->getData(Data_Type_Misc, i + 1000, &size, 0xFFFE);
        if (data != NULL) {
            gfArchive* archive = new (Heaps::StageInstance) gfArchive;
            archive->setFileImage(data, size, static_cast<HeapType>(0x11));
            stage->m_figureArchives[i] = archive;
        }
    }
}

// The trigger number 1000 is no trigger.
static inline void initTriggerData(stTriggerBytes* trigger) {
    trigger->m_triggerId = 1000;
    trigger->m_isValid = false;
    trigger->m_keepKind = stTriggerData::Keep_None;
}

// Marks a step as cleared for the map.
static inline void setStepClear(stAdventure2* stage, u32 stepId) {
    int index = adventureStaticData::getStepIndex(stepId);
    if (index >= 0) {
        stage->m_advData->m_stepClearBits[static_cast<u32>(index) / 8] |= 1 << (static_cast<u32>(index) % 8);
    }
}

static inline bool searchStepFlagEntry(adKeepStepFlag* stepFlag, s32 kind, u32 index, adKeepStepFlagEntry*& entry) {
    for (u32 i = 0; i < stepFlag->m_entryNum; i++) {
        if (kind == stepFlag->m_entries[i].m_kind && index == stepFlag->m_entries[i].m_index) {
            entry = &stepFlag->m_entries[i];
            return true;
        }
    }
    return false;
}

static inline bool getStepFlagValue(adKeepStepFlag* stepFlag, adKeepStepFlagEntry* info) {
    adKeepStepFlagEntry* entry;
    if (searchStepFlagEntry(stepFlag, info->m_kind, info->m_index, entry)) {
        info->m_value = entry->m_value;
        return true;
    }
    return false;
}

// Keeps the state of an object of the step: replaces its record or adds one while there is room.
static inline void setStepFlagValue(adKeepStepFlag* stepFlag, adKeepStepFlagEntry* info) {
    if (info->m_kind != 0) {
        adKeepStepFlagEntry* entry = NULL;
        if (searchStepFlagEntry(stepFlag, info->m_kind, info->m_index, entry)) {
            *entry = *info;
        } else if (stepFlag->m_entryNum < 0x10) {
            stepFlag->m_entries[stepFlag->m_entryNum] = *info;
            stepFlag->m_entryNum++;
        }
    }
}

// Keeps the state of all grounds of the step.
static inline void keepGroundState(stAdventure2* stage) {
    u32 num = stage->getGroundNum();
    adKeepStepFlag* stepFlag = adKeepManager::getInstance()->getStepFlag(stage->m_stepId);
    for (u32 i = 0; i < num; i++) {
        adKeepStepFlagEntry info;
        memset(&info, 0, sizeof(info));
        // BYTES: Ground::getInitializeInfo takes an int (getInitializeInfo__6GroundFi); the record is passed by address.
        stage->getGround(i)->getInitializeInfo(((int)(&info)));
        info.m_index = i;
        setStepFlagValue(stepFlag, &info);
    }
}

bool stAdventure2::loading() {
    return true;
}

void stAdventure2::startLoadLocalData() {
    u8 mode = m_advData->m_mode;
    if (mode != 3 && mode != 4) {
        if (g_emManager == NULL) {
            emManager::create(30, 20, (m_advData->unk618 + 19) % 20);
        }
        if (g_stEnemyIdManager == NULL) {
            stEnemyIdManager::create();
        }
        if (g_emWeaponManager == NULL) {
            emWeaponManager::create();
            // MATCH-ONLY: the comma expression only fixes the register of the pool's manager.
            setupWeaponPool((0, emWeaponManager::getInstance()), 30);
            emWeaponManager* manager = emWeaponManager::getInstance();
            manager->m_isEmpty = false;
        }
        static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager)->preloadFigureTex(-15, true);
        m_flag550_4 = true;
    }
}

bool stAdventure2::isLoadLocalData() {
    switch (GmGetAdventureGameLevel()) {
    case 0:
    case 1:
    case 2:
        itManager::getInstance()->setItemGenLevel(static_cast<itGenParam::Level>(0));
        break;
    case 3:
    case 4:
    case 5:
        itManager::getInstance()->setItemGenLevel(static_cast<itGenParam::Level>(1));
        break;
    case 6:
    case 7:
    case 8:
        itManager::getInstance()->setItemGenLevel(static_cast<itGenParam::Level>(2));
        break;
    case 9:
    case 10:
    case 11:
        itManager::getInstance()->setItemGenLevel(static_cast<itGenParam::Level>(3));
        break;
    case 12:
    case 13:
    case 14:
        itManager::getInstance()->setItemGenLevel(static_cast<itGenParam::Level>(4));
        break;
    }
    bool ret = true;
    if (m_advData->m_mode != 3 && m_advData->m_mode != 4) {
        ret = loadLocalEnemyData(this);
        if (ret) {
            if (m_preloadItemFlag0 == 1) {
                if (!itManager::getInstance()->isCompItemKindArchive(static_cast<itKind>(0x50), 0, true)) {
                    itManager::getInstance()->preloadItemKindArchive(static_cast<itKind>(0x50), 0, static_cast<itArchive::Type>(0), true);
                }
                m_preloadItemFlag0 = 0;
            }
            if (m_preloadItemFlag1 == 1) {
                if (!itManager::getInstance()->isCompItemKindArchive(static_cast<itKind>(0x52), 0, true)) {
                    itManager::getInstance()->preloadItemKindArchive(static_cast<itKind>(0x52), 0, static_cast<itArchive::Type>(0), true);
                }
                if (!itManager::getInstance()->isCompItemKindArchive(static_cast<itKind>(0x51), 0, true)) {
                    itManager::getInstance()->preloadItemKindArchive(static_cast<itKind>(0x51), 0, static_cast<itArchive::Type>(0), true);
                }
                m_preloadItemFlag1 = 0;
            }
            ret = itManager::getInstance()->isCompItemKindArchivePreloadAll();
        }
    }
    return ret;
}

int stAdventure2::entryLocalData() {
    entryGimmick();
    resetCameraTarget();
    createRebirthPosSetArea();
    if (g_IfAdvMngr != NULL) {
        ifAdvRemoveAllStock();
        const u8 slotCount = m_advData->unk5FA;
        for (u8 i = 0; i < slotCount; i++) {
            gmAdvData::Slot& slot = m_advData->m_slots[i];
            if (slot.m_id == 0) {
                ifAdvAddStock(slot.m_value);
            } else {
                ifAdvAddStockSmb();
            }
        }
    }
    return 1;
}

void stAdventure2::removeLocalData() {
    if (g_ftItemEnabled != 0) {
        itManager::getInstance()->removeItemAll();
    }
    if (m_advData->m_mode != 3 && m_advData->m_mode != 4) {
        if (g_emManager != NULL) {
            emManager::getInstance()->removeEnemyAll();
        }
        if (g_stEnemyIdManager != NULL) {
            removeAllEnemyId();
        }
        emWeaponManager* mgr = emWeaponManager::getInstance();
        mgr->reset();
        mgr->m_isEmpty = true;
    }
}

void stAdventure2::appearanceFighterLocal() {
    Vec3f pos(0.0f, 50.0f, 200.0f);
    Vec3f target(0.0f, 30.0f, 0.0f);
    gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
    camera->m_transformFlag.m_mask = 0x43;
    camera->m_centerPos = pos;
    camera->m_targetPos = target;
    camera->unkFA.m_mask |= 0x2; // BYTES: the flag (m_flag1) is set through the whole halfword (lhz/ori/sth)
    camera->unkD0 = 0.5235988f;
    camera->calc();
    resetCameraTarget();
    applyAdvCameraParam(this);
}

void stAdventure2::createObj() {
    initializeAdventure();
    initCameraParam();
    stAdventure2TargetWeightData* weightData = m_targetWeightData;
    cmAdventureController* controller =
        static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
    if (weightData != NULL && controller != NULL) {
        fn_800A59D0(controller, &weightData->m_blownCorrectDamage);
        controller->_108 = weightData->m_24;
        controller->_10C = weightData->m_28;
        fn_800A59DC(controller, &weightData->m_rateOfFlyTimeToDamage);
        setControllerParam(controller, weightData->m_2C, weightData->m_2E);
    }
    initStagePositionData();
    if (!registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 0)) {
        OSReport(s_loadDefaultScene);
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_commonFileData->getData(Data_Type_Scene, 0, 0xFFFE)), 0);
    }
    loadStageAttrParam(m_commonFileData, 0);
    u8 attackRate;
    if (m_advStageParam != NULL) {
        attackRate = m_advStageParam->m_attackRate[GmGetAdventureGameLevel()];
    } else {
        attackRate = 1;
    }
    loadStageAttackData(m_fileData, 5, attackRate);

    // The two halves of a split step are cleared together.
    setStepClear(this, m_stepId);
    if (m_stepId == 0x10000100) {
        setStepClear(this, 0x10000200);
    } else if (m_stepId == 0x10000200) {
        setStepClear(this, 0x10000100);
    } else if (m_stepId == 0x10010100) {
        setStepClear(this, 0x10010200);
    } else if (m_stepId == 0x10010200) {
        setStepClear(this, 0x10010100);
    } else if (m_stepId == 0x08010302) {
        setStepClear(this, 0x08010301);
    } else if (m_stepId == 0x08010402) {
        setStepClear(this, 0x08010401);
    }

    if (g_stTriggerMng != NULL) {
        stTriggerBytes trigger;
        initTriggerData(&trigger);
        g_stTriggerMng->createTrigger(Gimmick::Area_None, reinterpret_cast<stTriggerData*>(&trigger));
        g_stTriggerMng->setTriggerFlag(reinterpret_cast<stTriggerData*>(&trigger));
    }

    if (m_advData->m_mode == 3) {
        void* data = m_fileData->getData(Data_Type_Misc, 7, 0xFFFE);
        if (data != NULL) {
            m_enemyCreatorContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        }
        stDataMultiContainer* container = m_enemyCreatorContainer;
        if (container != NULL) {
            if (container->isMultiContainer()) {
                u32 magic = s_gimmickMagics[10];
                u32 nodeIdx = 0;
                stDataContainer* sub;
                while ((sub = container->searchContainer(magic, nodeIdx++)) != NULL) {
                    for (u32 i = 0; i < sub->getDataNum(); i++) {
                        findFighterFromGimmickData((grAdventureFighterData*)(sub->getData(i)), i);
                    }
                }
            }
            delete m_enemyCreatorContainer;
            m_enemyCreatorContainer = NULL;
        }
    }

    void* shadowTexture = m_commonFileData->getData(Data_Type_Tex, 0, 0xFFFE);
    if (shadowTexture != NULL) {
        registShadowTexture(shadowTexture, 0);
    }
    g_gfSceneRoot->m_shadowEnabled = true;
    stAdventureInfoMediation::create();

    stVersusDropItemParamCommon dropItem = getVersusDropItemParamCommon();
    if (m_versusItemDrop != NULL && dropItem.unk1 != 1) {
        m_versusItemDrop->reset();
        m_versusItemDrop->ready(m_stagePositions, dropItem.unk2, dropItem.unk4);
        gmAdvData* adv = m_advData;
        if ((adv != NULL && adv->m_mode == 1) || (adv != NULL && adv->m_mode == 2) || (adv != NULL && adv->m_mode == 3)) {
            m_versusItemDrop->start();
        }
    }
    // MATCH-ONLY: the original stores these two camera bounds in dead temporaries when m_mode is 1 (not reconstructed);
    // the literals keep the constant pool in order.
    (void)-20.0f;
    (void)20.0f;
}

stAdventure2::~stAdventure2() {
    lbl_40_bss_15C = NULL;
    if (m_advData->unk605 != 3) {
        g_stTriggerMng->saveKeepTriggerFlag(true);
        keepGroundState(this);
    } else {
        g_stTriggerMng->saveKeepTriggerFlag(false);
    }
    clearHeap(false);
    releaseArchive();
    releaseArchiveCommon();
    m_cameraPath = NULL;
    adKeepManager::getInstance()->useStepOutTiming();
    lbl_805A0360->m_flags.m_useClipRange = false;
    g_efScreen->reset();
    updatePlayTime();
    stopTotalTime();
}


void stAdventure2::clearHeap(bool keepManagers) {
    if (m_backGroundParams != NULL) {
        delete m_backGroundParams;
        m_backGroundParams = NULL;
    }
    if (m_advStageParamContainer != NULL) {
        delete m_advStageParamContainer;
        m_advStageParamContainer = NULL;
    }
    if (m_targetWeightContainer != NULL) {
        delete m_targetWeightContainer;
        m_targetWeightContainer = NULL;
        m_targetWeightData = NULL;
    }
    if (m_bgmContainer != NULL) {
        delete m_bgmContainer;
        m_bgmContainer = NULL;
        m_bgmTable = NULL;
    }
    if (m_destroyBossParamContainer != NULL) {
        delete m_destroyBossParamContainer;
        m_destroyBossParamContainer = NULL;
        m_destroyBossParams = NULL;
    }
    if (m_versusDropItemContainer != NULL) {
        delete m_versusDropItemContainer;
        delete m_versusDropItems;
        m_versusDropItemContainer = NULL;
        m_versusDropItems = NULL;
    }
    m_pokeTrainerPointNum = 0;
    if (m_pokeTrainerPointData != NULL) {
        delete[] m_pokeTrainerPointData;
        m_pokeTrainerPointData = NULL;
    }
    cmAdventureController* advController = static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
    advController->unkA0 = NULL;
    if (m_area != NULL) {
        delete m_area;
        m_area = NULL;
    }
    m_triggerMng->crearTrigger();
    itManager::getInstance()->removeItemAllTempArchive();
    if (!keepManagers) {
        if (m_flag550_4) {
            static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager)->unloadFigureTex(-0xF, true);
            if (g_stEnemyIdManager != NULL) {
                stEnemyIdManager::remove();
            }
            if (g_emWeaponManager != NULL) {
                emWeaponManager* const& weaponManager = emWeaponManager::getInstance();
                weaponManager->reset();
                weaponManager->m_isEmpty = true;
                emWeaponManager::remove();
            }
            if (g_emManager != NULL) {
                emManager::getInstance()->removeEnemyAll();
                emManager::getInstance()->removeArchiveAll();
                emManager::remove();
            }
        }
        if (g_ftItemEnabled != 0) {
            itManager::getInstance()->finish();
        }
    }
    if (m_sndGroupId != -1) {
        g_sndSystem->freeGroup(m_sndGroupId, 0x18);
        m_sndGroupId = -1;
    }
    if (lbl_27_bss_6148 != NULL) {
        grHitCircleObserver::remove();
    }
    stAdventureInfoMediation::remove();
    if (m_versusItemDrop != NULL) {
        m_versusItemDrop->end();
        m_versusItemDrop->exit();
        m_versusItemDrop = NULL;
    }
    for (u32 i = 0; i < 13; i++) {
        if (m_itemPacArchives[i] != NULL) {
            delete m_itemPacArchives[i];
            m_itemPacArchives[i] = NULL;
        }
    }
    for (u32 i = 0; i < 25; i++) {
        if (m_figureArchives[i] != NULL) {
            delete m_figureArchives[i];
            m_figureArchives[i] = NULL;
        }
    }
    for (u32 i = 0; i < 162; i++) {
        if (m_enemyArchives[i] != NULL) {
            delete m_enemyArchives[i];
            m_enemyArchives[i] = NULL;
        }
    }
    if (m_enmCommonArchive != NULL) {
        delete m_enmCommonArchive;
        m_enmCommonArchive = NULL;
    }
    if (m_primFaceArchive != NULL) {
        delete m_primFaceArchive;
        m_primFaceArchive = NULL;
    }
    m_rebirthPosGimmick = NULL;
}

void stAdventure2::changeStep() {
    gmAdvData* adv = m_advData;
    if (adv->m_saveRequest == 1) {
        switch (lbl_40_bss_16C) {
            case 0:
                lbl_40_bss_16C = 1;
                for (int playerNo = 0; playerNo < 2; playerNo++) {
                    bool isNanaDead = false;
                    int entryId = g_ftManager->getEntryId(playerNo);
                    if (entryId != -1 && g_ftManager->getFighterGmKind(entryId) == 0x10 &&
                        g_ftManager->getSubFighter(entryId) != NULL && g_ftManager->isSubFighterDead(entryId)) {
                        isNanaDead = true;
                    }
                    adKeepManager::getInstance()->setNanaDeadFlag(playerNo, isNanaDead);
                }
            case 1:
                m_triggerMng->setAllAreaSleep(true);
                m_triggerMng->m_isActive = false;
                lbl_40_bss_16C = 2;
                break;
            case 2: {
                adv->m_saveRequest = 2;
                lbl_40_bss_16C = 0;
                stAdventureJumpData* jump = NULL;
                if (findJumpData(this, m_advData->unk628, jump)) {
                    if (jump->m_kind == 2) {
                        m_advData->m_saveRequest = 8;
                        m_advData->unk62C = 0;
                        memset(m_advData->m_nextStartPosNodeName, 0, sizeof(m_advData->m_nextStartPosNodeName));
                        m_advData->unk605 = 1;
                    } else {
                        m_advData->unk62C = jump->m_stepId;
                        memset(m_advData->m_nextStartPosNodeName, 0, sizeof(m_advData->m_nextStartPosNodeName));
                        strncpy(m_advData->m_nextStartPosNodeName, jump->m_startPosNodeName, 0x1F);
                        bool isSameBgm = false;
                        if (getBgmID(m_advData->unk62C) == getNowStepBgmID()) {
                            isSameBgm = true;
                        }
                        m_flag550_6 = isSameBgm;
                        adKeepManager::getInstance()->setGlobalFlag(0x3EA, true);
                    }
                }
                break;
            }
        }
    }
}

void stAdventure2::requestStepJump(u32 jumpData) {
    m_advData->unk628 = jumpData;
    m_advData->m_saveRequest = 1;
}

void stAdventure2::processAnim() {
    Stage::processAnim();
    if (m_stagePositions != NULL) {
        Rect2D range;
        m_stagePositions->getCollisionRange(&range);
        lbl_805A0360->m_clipRange = range;
    }
    if (!m_isPlayerCameraSet) {
        Vec3f pos;
        if (getFighterPos(0, &pos)) {
            switch (g_GameGlobal->m_advData->m_mode) {
                case 0:
                case 4:
                    break;
                case 1:
                case 2:
                case 3:
                    CameraController::getInstance()->changeInput(CameraController::Kind(2));
                    gfCameraManager::getManager()->getCamera(0)->m_far = 1000000.0f;
                    break;
            }
            m_isPlayerCameraSet = true;
        }
    }
}

void stAdventure2::processFixCamera() {
    if (m_stagePositions != NULL && m_flag550_0) {
        Vec3f pos;
        pos = gfCameraManager::getManager()->getCamera(0)->m_targetPos;
        m_stagePositions->m_centerPos = pos;
    }
    Stage::processFixCamera();
}

void stAdventure2::processEnd() {
    Stage::processEnd();
    changeStep();
    // MATCH-ONLY: preserve the literals from initializeAdventure and findFighterFromGimmickData.
    (void)-10.0f;
    (void)0.5f;
}


void stAdventure2::initializeAdventure() {
    Vec3f target;
    Vec3f pos;
    Vec2f rot;
    pos.m_x = 0.0f;
    pos.m_y = 50.0f;
    pos.m_z = 200.0f;
    target.m_x = 0.0f;
    target.m_y = 30.0f;
    target.m_z = 0.0f;
    rot.m_x = -10.0f;
    rot.m_y = 0.0f;
    gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
    camera->m_transformFlag.m_mask = 0x43;
    camera->m_centerPos = pos;
    camera->m_targetPos = target;
    camera->unkFA.m_mask |= 0x2; // BYTES: the flag (m_flag1) is set through the whole halfword (lhz/ori/sth)
    camera->m_rot.m_x = rot.m_x;
    camera->m_rot.m_y = rot.m_y;
    camera->unkD0 = 0.5235988f;
    camera->calc();

    gfArchive* common = m_commonFileData;
    void* data = common->getData(Data_Type_Misc, 1, 0xFFFE);
    if (m_targetWeightContainer == NULL) {
        m_targetWeightContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        m_targetWeightData = (stAdventure2TargetWeightData*)(m_targetWeightContainer->getData(0));
        int size;
        data = common->getData(Data_Type_Misc, 3, &size, 0xFFFE);
        applyAdventureJumpTable(data, size);
        strncpy(m_startPosNodeName, m_advData->m_nextStartPosNodeName, 0x1F);
    }
    data = m_commonFileData->getData(Data_Type_Misc, 4, 0xFFFE);
    if (m_bgmContainer == NULL) {
        m_bgmContainer = new (Heaps::StageInstance) stDataSimpleContainer(static_cast<stDataContainerData*>(data));
        m_bgmTable = (stAdventure2BgmEntry*)(m_bgmContainer->getData(0));
        m_bgmCount = m_bgmContainer->getDataNum();
    }
    data = m_commonFileData->getData(Data_Type_Misc, 5, 0xFFFE);
    if (m_destroyBossParamContainer == NULL) {
        m_destroyBossParamContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        m_destroyBossParams = m_destroyBossParamContainer->getData(0);
        m_destroyBossParamCount = m_destroyBossParamContainer->getDataNum();
    }
    initAdventureDropItemParameterCommon(m_commonFileData);
    initAdventureStageParam(m_fileData);
    data = m_fileData->getData(Data_Type_Misc, 9, 0xFFFE);
    if (data != NULL) {
        // HYPOTHESIS: a 0x14-byte header, then five rows of four floats.
        struct BackGroundParams {
            float m_values[20];
        };
        struct BackGroundFile {
            u8 m_header[0x14];
            BackGroundParams m_params;
        };
        BackGroundParams* params = new (Heaps::StageInstance) BackGroundParams;
        m_backGroundParams = reinterpret_cast<float*>(params);
        if (params != NULL) {
            memcpy(params, &static_cast<BackGroundFile*>(data)->m_params, sizeof(BackGroundParams));
        }
    }
    createFigureArchives(this);
    initForGameMode();
    addGround(grAdventure2::create(0, s_grAdventureMainBgName));
    if (m_fileData->getData(Data_Type_Model, 9, 0xFFFE) != NULL) {
        addGround(grAdventureFighterPos::create(9, g_stAdventure2FighterPosName));
    }
    if (m_fileData->getData(Data_Type_Model, 2, 0xFFFE) != NULL) {
        m_rebirthPosGimmick = grAdventureRebirthPos::create(2, g_stAdventure2RebirthPosName);
        addGround(m_rebirthPosGimmick);
    }
    for (u32 i = 0, num = getGroundNum(); i != num; i++) {
        Ground* ground = getGround(i);
        if (ground != NULL) {
            ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        }
    }
    for (u32 i = 0; i < getGround(0)->getModelCount(); i++) {
        getGround(0)->m_sceneModels[i]->SetPriorityDrawXlu(0x10);
    }
    if (m_rebirthPosGimmick != NULL) {
        m_rebirthPosGimmick->setRebirthPosData();
    }
    grCollData* collData = new (Heaps::StageInstance) grCollData;
    if (collData != NULL) {
        testCollDataInit(m_fileData, collData, 2);
        setCollision(grCollision::create(this, collData, NULL, 1));
        delete collData;
    }
    m_cameraPath = NULL;
    grFixedPathCollection* path = static_cast<grFixedPathCollection*>(m_fileData->getData(Data_Type_Misc, 4, 0xFFFE));
    if (path != NULL) {
        path->relocation();
        m_cameraPath = path;
        CameraController* cameraController = CameraController::getInstance();
        setAdventureCameraPath(cameraController, m_cameraPath);
    }
    unkAC = true;
    lbl_27_bss_6148 = new (Heaps::StageInstance) grHitCircleObserver;
    m_versusItemDrop = new (Heaps::StageInstance) stAdventureVersusItemDrop(m_itemGenSheetKind);
    if (m_advData->m_mode == 0) {
        g_ftManager->m_noDeadUp = true;
    } else {
        g_ftManager->m_noDeadUp = false;
    }
    getGround(0)->setVisibility(0);
    Ground* mainGround = getGround(0);
    mainGround->m_isPauseAnim = 1;
    updatePlayTime();
    gmAdvData* playData = g_GameGlobal->m_advData;
    playData->m_playStamp = OSGetTime();
    if (m_advData->unk606_7) {
        gmAdvData* totalData = g_GameGlobal->m_advData;
        if (!totalData->m_flags.m_unk3) {
            totalData->m_totalStamp = OSGetTime();
            g_GameGlobal->m_advData->m_flags.m_unk3 = 1;
        }
    }
}

template <class T, void (*Fn)(stAdventure2*, T*)>
void stAdventure2::createGimmickFunc(u32 resId, stDataMultiContainer* container) {
    stDataContainer* sub;
    u32 nodeIdx = 0;
    while ((sub = container->searchContainer(resId, nodeIdx++)) != NULL) {
        for (u32 i = 0; i < sub->getDataNum(); i++) {
            T* data = ((T*)(sub->getData(i)));
            (*Fn)(this, data);
        }
    }
}

inline void createGimmickChangeCameraPath(stAdventure2* stage, grAdventureChangeCameraPathData* data) {
    if (data->m_triggerId == 0) {
        stage->changeGimmickCameraPath(*data);
    } else {
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, ((stTriggerData*)(&data->m_triggerId)));
        trigger->setValidEdgeCallback(
            new (Heaps::StageInstance) stActTriggerCreteGimmick<grAdventureChangeCameraPathData, &stAdventure2::changeGimmickCameraPath>(*data));
    }
}

inline void createGimmickLadder(stAdventure2* stage, grGimmickAdventureLadderData* data) {
    data->m_motionPathData.m_motionRatio = data->m_difficultyRatios[GmGetAdventureGameLevel()];
    stage->stCommonGimmick::createGimmickLadder(data, stage->m_fileData);
}

inline void createGimmickCameraScroll(stAdventure2* stage, grGimmickCameraScroll* data) {
    stage->createGimmickCameraScroll(data);
}

inline void createGimmickTruckReactor(stAdventure2* stage, grAdventureTruckReactorData* data) {
    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(6), &data->m_triggerData)->setTruckAreaTrigger(data);
}

inline void createGimmickItemReactor(stAdventure2* stage, grAdventureItemReactorData* data) {
    if (adKeepManager::getInstance()->getKeepFlag(data->m_trigger.m_triggerId, data->m_trigger.m_keepKind) != 1) {
        stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(6), &data->m_trigger);
        data->m_group = static_cast<gfArea::Group>(0x19);
        data->m_checkTargetGroup = 0x20000;
        trigger->setKeyAreaTrigger(data, Vec2f(data->m_pos.m_x, data->m_pos.m_y));
    }
}

inline void createGimmickFrameTrigger2(stAdventure2* stage, grGimmickFrameTriggerData2* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, ((stTriggerData*)(&data->unk4)));
    trigger->setValidCallback(new (Heaps::StageInstance) stActTriggerFrameCB(data));
}

inline void createGimmickCatapult(stAdventure2* stage, grGimmickCatapultData* data) {
    stage->stCommonGimmick::createGimmickCatapult(data, stage->m_fileData);
}

inline void createGimmickEffect(stAdventure2* stage, grGimmickEffectData* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x1A), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerEffect(data));
}

inline void createGimmickQuake(stAdventure2* stage, grGimmickQuakeData* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x19), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerQuake(data));
}

inline void createGimmickStepJump(stAdventure2* stage, grAdventureSimpleStepJump* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x18), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerStepJump(stage, data));
}

// HYPOTHESIS: trigger callbacks whose constructors are out of line in st_trigger_actor.cpp; the members are what those
// constructors store, the sizes are what the creators allocate.
class stActTriggerChangeScene : public stTriggerCB, public stActTriggerFrameCBZero {
public:
    u8 unkC[0x48];

    stActTriggerChangeScene(void* sceneData, grGimmickChangeSceneData* data, bool isValidEdge);
    virtual ~stActTriggerChangeScene();
    virtual void userProc();
};

inline void createGimmickDefaultCameraAreaTrigger(stAdventure2* stage, grDefaultTrigger* data) {
    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(7), &data->m_trigger)->setCameraTrigger(data);
}

inline void createGimmickDefaultAreaTrigger(stAdventure2* stage, grDefaultTrigger* data) {
    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(5), &data->m_trigger)->setAreaTrigger(data);
}

inline void createGimmickCreateFixedItem(stAdventure2* stage, grGimmickFixedItem* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerCreateFixedItem(stage->m_itemGenSheetKind, data));
}

inline void createGimmickCreateItem(stAdventure2* stage, grGimmickItem* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_trigger);
    g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_getTrigger);
    trigger->setValidCallback(new (Heaps::StageInstance) stActTriggerCreateItem(data));
}

inline void createGimmickChangeScene(stAdventure2* stage, grGimmickChangeSceneData* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x17), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerChangeScene(
        stage->m_fileData->getData(Data_Type_Scene, data->m_onAnmIndex, 0xFFFE), data, true));
    trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerChangeScene(
        stage->m_fileData->getData(Data_Type_Scene, data->m_offAnmIndex, 0xFFFE), data, false));
}

inline void createGimmickSecondaryWind(stAdventure2* stage, grGimmickWindData2nd* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0xD), -1);
    if (trigger != NULL) {
        data->m_pos = Vec3f(0.0f, 0.0f, 0.0f);
        data->m_areaData.m_offsetPos.m_x = 0.0f;
        data->m_areaData.m_offsetPos.m_y = 0.0f;
        data->m_areaData.m_range.m_x = 9192.0f;
        data->m_areaData.m_range.m_y = 9192.0f;
        trigger->setWindTrigger(data);
    }
}

inline void createGimmickCameraDemo(stAdventure2* stage, grGimmickCameraDemo* data) {
    grGimmickMotionPath* posPath;
    grGimmickMotionPath* targetPath;
    stTrigger* trigger;
    trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0xA), &data->m_trigger);
    posPath = grGimmickMotionPath::create(static_cast<u8>(data->m_cameraPath.m_mdlIndex), s_pathLocator, s_grGimmickCameraDemoPathName);
    targetPath = grGimmickMotionPath::create(static_cast<u8>(data->m_targetPath.m_mdlIndex), s_pathLocator, s_grGimmickCameraDemoPathName);
    stage->addGround(posPath);
    stage->addGround(targetPath);
    g_ftManager->setFighterOperationStatusAll(0);
    posPath->setGimmickData(&data->m_cameraPath);
    targetPath->setGimmickData(&data->m_targetPath);
    posPath->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    targetPath->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    trigger->setValidCallback(new (Heaps::StageInstance) stActTriggerCameraDemo(stage, posPath, targetPath, data));
}

inline void createGimmickCameraLock(stAdventure2* stage, grGimmickLockZone* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x15), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerScrollLockOn(stage, data, true));
}

inline void createGimmickScrollLock(stAdventure2* stage, grGimmickLockZone* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x15), &data->m_trigger);
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerScrollLockOn(stage, data, false));
}

inline void createGimmickPluralTrigger(stAdventure2* stage, grAdventurePluralTriggerData* data) {
    g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_trigger)->setPluralTrigger(data);
}

inline void createGimmickTikuwa(stAdventure2* stage, grAdventureTikuwaGroundData* data) {
    grAdventureTikuwa* ground = grAdventureTikuwa::create(data->m_mdlIndex, s_grAdventureTikuwaName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickElasticity(stAdventure2* stage, grAdventureElasticityGroundData* data) {
    grAdventureElasticity* ground = grAdventureElasticity::create(data->m_mdlIndex, s_grAdventureElasticityName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickElevator(stAdventure2* stage, grAdventureElevatorData* data) {
    grAdventureElevator* ground = grAdventureElevator::create(data->m_mdlIndex, s_grAdventureElevatorName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickRingLift(stAdventure2* stage, grAdventureRingLiftData* data) {
    grAdventureRingLift* ground = grAdventureRingLift::create(data->m_mdlIndex, s_grAdventureRingLiftName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickStaticModel(stAdventure2* stage, grAdventureStaticModelData* data) {
    grAdventureStaticModel* ground = grAdventureStaticModel::create(data->m_modelDataIndex, s_grAdventureStaticModelName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collisionDataIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickSpring(stAdventure2* stage, grGimmickSpringData* data) {
    grGimmickAdvSpring* ground = grGimmickAdvSpring::create(data->m_mdlIndex, s_grGimmickAdvSpringName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickBreakFloor(stAdventure2* stage, grGimmickBreakFloorData* data) {
    grAdventureBreakFloor* ground = grAdventureBreakFloor::create(data->m_mdlIndex, s_grAdventureBreakFloorName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickMotionGroundAttach(stAdventure2* stage, grGimmickMotionGroundAttachData* data) {
    grAdventureMotionGroundAttach* ground = grAdventureMotionGroundAttach::create(data->m_motionGroundData.m_mdlIndex, s_grAdventureMotionGroundAttachName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_motionGroundData.m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickMotionGround(stAdventure2* stage, grGimmickMotionGroundData* data) {
    grAdventureMotionGround* ground = grAdventureMotionGround::create(data->m_mdlIndex, s_grAdventureMotionGroundName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickShutter(stAdventure2* stage, grGimmickShutterData* data) {
    grAdventureShutter* ground = grAdventureShutter::create(data->m_mdlIndex, s_grAdventureShutterName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickMove4Ground(stAdventure2* stage, grGimmickMove4GroundData* data) {
    grAdventureMove4Ground* ground = grAdventureMove4Ground::create(data->m_mdlIndex, s_grAdventureMove4GroundName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickMoveGround(stAdventure2* stage, grGimmickMoveGroundData* data) {
    grAdventureMoveGround* ground = grAdventureMoveGround::create(data->m_mdlIndex, s_grAdventureMoveGroundName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickKingStatue(stAdventure2* stage, grGimmickKingStatueData* data) {
    grAdventurKingStatue* ground = grAdventurKingStatue::create(data->m_mdlIndex, s_grAdventureKingStatueName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickMoveAttackTriggerOnce(stAdventure2* stage, grGimmickMoveAttackTriggerOnceData* data) {
    grAdventureMoveAttackTriggerOnce* ground = grAdventureMoveAttackTriggerOnce::create(data->m_mdlIndex, s_grAdventureMoveAttackTriggerOnceName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickMine(stAdventure2* stage, grGimmickMineData* data) {
    grAdventureMineManager* ground = grAdventureMineManager::create(data->m_mdlIndex, s_grAdventureMineManagerName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    ground->setGimmickData(data);
    stage->addGround(ground);
    ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
}

inline void createGimmickFirePillar(stAdventure2* stage, grGimmickFirePillarData* data) {
    grAdventureFirePillar* ground = grAdventureFirePillar::create(data->m_motionGroundData.m_mdlIndex, s_grAdventureFirePillarName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickFallingRock(stAdventure2* stage, grGimmickFallingRockData* data) {
    grAdventureFallingRock* ground = grAdventureFallingRock::create(data->m_mdlIndex, s_grAdventureFallingRockName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickMotionAttackGround(stAdventure2* stage, grGimmickMotionAttackGroundData* data) {
    grAdventureMotionAttackGround* ground = grAdventureMotionAttackGround::create(data->m_motionGroundData.m_mdlIndex, s_grAdventureMotionAttackGroundName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickMoveEffectAttackGround(stAdventure2* stage, grGimmickMoveEffectAttackGroundData* data) {
    grAdventureMoveAttackGround* ground = grAdventureMoveAttackGround::create(data->m_mdlIndex, s_grAdventureMoveAttackGroundName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setEffect(data->m_effectId);
    }
}

inline void createGimmickMoveAttackGround(stAdventure2* stage, grGimmickMoveAttackGroundData* data) {
    grAdventureMoveAttackGround* ground = grAdventureMoveAttackGround::create(data->m_mdlIndex, s_grAdventureMoveAttackGroundName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_attackData.m_power = data->m_attackData.m_damage * param->m_gimmickDamageScale[GmGetAdventureGameLevel()];
    } else {
        data->m_attackData.m_power = data->m_attackData.m_damage;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickDoorBoss(stAdventure2* stage, grAdventureDoorBossData* data) {
    grAdventureDoorBoss* ground = grAdventureDoorBoss::create(data->m_mdlIndex, data->m_jumpData, s_grAdventureDoorBossName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickDoorThreePin(stAdventure2* stage, grAdventureDoorThreePinData* data) {
    grAdventureDoorThreePin* ground = grAdventureDoorThreePin::create(data->m_mdlIndex, data->m_jumpData, s_grAdventureDoorThreePinName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickDoorBombFactory(stAdventure2* stage, grAdventureDoorBombFactoryData* data) {
    grAdventureDoorBombFactory* ground = grAdventureDoorBombFactory::create(data->m_mdlIndex, data->m_jumpData, s_grAdventureDoorBombFactoryName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickDoor(stAdventure2* stage, grGimmickDoorData* data) {
    grAdventureDoor* ground = grAdventureDoor::create(data->m_mdlIndex, data->m_jumpData, s_grAdventureDoorName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickBarrelCannnonNatural(stAdventure2* stage, grGimmickBarrelCannnonStaticData* data) {
    grAdventureBarrelCannon* ground = grAdventureBarrelCannon::create(data->m_mdlIndex, 0, s_grAdventureBarrelCannonName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickBarrelCannnonPath(stAdventure2* stage, grGimmickBarrelCannnonPathData* data) {
    grAdventureBarrelCannon* ground = grAdventureBarrelCannon::create(data->m_mdlIndex, 1, s_grAdventureBarrelCannonName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickMotionPunchSlider(stAdventure2* stage, grGimmickPunchSliderData* data) {
    grAdventureMotionPunchSlider* ground = grAdventureMotionPunchSlider::create(data->m_mdlIndex, s_grAdventurePunchSliderName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickPunchSlider(stAdventure2* stage, grGimmickPunchSliderData* data) {
    grAdventurePunchSlider* ground = grAdventurePunchSlider::create(data->m_mdlIndex, s_grAdventurePunchSliderName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickTruck(stAdventure2* stage, grGimmickTruckData* data) {
    grAdventureTruck* ground = grAdventureTruck::create(data->m_mdlIndex, s_grAdventureMoveGroundName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickMoveCircleAttackGround(stAdventure2* stage, grGimmickMoveCircleAttackGroundData* data) {
    grAdventureMoveCircleAttackGround* ground = grAdventureMoveCircleAttackGround::create(data->m_mdlIndex, s_grAdventureMoveCircleAttackGroundName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickBlockSympathetics(stAdventure2* stage, grGimmickSympatheticsBlockData* data) {
    grAdventureBlockSympatheticManager* ground = grAdventureBlockSympatheticManager::create(data->m_mdlIndex, s_grAdventureBlockSympatheticManagerName);
    ground->setGimmickData(data);
    stage->addGround(ground);
    ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
}

inline void createGimmickBlock(stAdventure2* stage, grGimmickBrokenBlockData* data) {
    grAdventureBlockMng* ground = grAdventureBlockMng::create(data->m_mdlIndex, 0, s_grAdventureBlockPosName);
    ground->setGimmickData(data);
    stage->addGround(ground);
    ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
}

inline void createGimmickHitPointEffectArea(stAdventure2* stage, grGimmickHitPointEffectData* data) {
    stage->stCommonGimmick::createGimmickHitPointEffectArea(data, NULL);
}

inline void createGimmickWaterArea(stAdventure2* stage, grGimmickWaterData* data) {
    stage->stCommonGimmick::createGimmickWaterArea(data, NULL);
}

inline void createGimmickBeltConveyor(stAdventure2* stage, grGimmickBeltConveyorData* data) {
    stage->createGimmickBeltConveyor2(data, NULL);
}

inline void createGimmickWind(stAdventure2* stage, grGimmickAdventureWindData* data) {
    data->m_speed = data->m_difficultySpeeds[GmGetAdventureGameLevel()];
    stage->createGimmickWind2(data, NULL);
}

inline void createGimmickFrameTrigger(stAdventure2* stage, grGimmickFrameTriggerData* data) {
    stage->stCommonGimmick::createGimmickFrameTrigger(data, stage->m_fileData);
}

inline void createGimmickEnemyCreator(stAdventure2* stage, grAdventureEnemyCreatorData* data) {
    grAdventureEnemyCreator* ground = grAdventureEnemyCreator::create(data->m_mdlIndex, s_grAdventureEnemyCreatorName);
    stAdventure2StageParam* param = stage->m_advStageParam;
    if (param != NULL) {
        data->m_hp = data->m_baseHp * param->m_enemyCreatorScale[GmGetAdventureGameLevel()];
    } else {
        data->m_hp = data->m_baseHp;
    }
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickFinal(stAdventure2* stage, grGimmickFinalData* data) {
    grAdventureFinal* ground = grAdventureFinal::create(data->m_mdlIndex, s_emptyNodeName, s_grAdventureFinalName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickNewItemBox(stAdventure2* stage, grGimmickNewItemBlockData* data) {
    if (adKeepManager::getInstance()->getKeepFlag(data->m_trigger.m_triggerId, data->m_trigger.m_keepKind) != 1) {
        grAdventureNewItemBox* ground = grAdventureNewItemBox::create(data->m_mdlIndex, s_grAdventureNewItemBoxName);
        g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_trigger);
        if (ground != NULL) {
            stage->addGround(ground);
            ground->setGimmickData(data);
            ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
            u32 collIndex = data->m_collIndex;
            if (collIndex != 0xFF) {
                grCollData* collData = new (Heaps::StageInstance) grCollData;
                if (collData != NULL) {
                    stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                    stage->setCollision(grCollision::create(stage, collData, ground, 1));
                }
                delete collData;
            }
        }
    }
}

inline void createGimmickAttackSwitchOnce(stAdventure2* stage, grGimmickAttackSwitchData* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(2), &data->m_trigger);
    grAdventureAttackSwitchOnce* ground = grAdventureAttackSwitchOnce::create(data->m_mdlIndex, trigger->getIsValidPtr(), s_grAdventureAttackSwitchOnceName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickAttackSwitch(stAdventure2* stage, grGimmickAttackSwitchData* data) {
    stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(2), &data->m_trigger);
    grAdventureAttackSwitch* ground = grAdventureAttackSwitch::create(data->m_mdlIndex, trigger->getIsValidPtr(), s_grAdventureSwitchName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
        u32 collIndex = data->m_collIndex;
        if (collIndex != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            if (collData != NULL) {
                stage->testCollDataInit(stage->m_fileData, collData, collIndex);
                stage->setCollision(grCollision::create(stage, collData, ground, 1));
            }
            delete collData;
        }
    }
}

inline void createGimmickWarpZone(stAdventure2* stage, grGimmickWarpData* data) {
    grAdventureWarpZone* ground = grAdventureWarpZone::create(data->m_mdlIndex, s_grAdventureWarpZoneName);
    Vec3f warpDest(0.0f, 0.0f, 0.0f);
    ground->setWarpAttrData(&warpDest, 7, true);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

inline void createGimmickSavePoint(stAdventure2* stage, grAdventureSavePointData* data) {
    if (stage->m_savepointMenu == NULL) {
        stAdventureMenuSavepoint* menu = stAdventureMenuSavepoint::create();
        stage->m_savepointMenu = menu;
        menu->m_connectedTask = stage;
        if (stage->m_attachedTask == NULL) {
            stage->m_attachedTask = menu;
        } else {
            gfTask* last = stage->m_attachedTask;
            while (last->m_nextTask != NULL) {
                last = last->m_nextTask;
            }
            last->m_nextTask = menu;
        }
    }
    grAdventureSavePoint* ground = grAdventureSavePoint::create(data->m_modelDataIndex, s_grAdventureSavePointName);
    if (ground != NULL) {
        stage->addGround(ground);
        ground->setGimmickData(data);
        ground->startup(stage->m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
}

// Explicit instantiations for createGimmickFunc
template void stAdventure2::createGimmickFunc<grAdventureChangeCameraPathData
, &::createGimmickChangeCameraPath>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickAdventureLadderData, &::createGimmickLadder>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickCameraScroll, &::createGimmickCameraScroll>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureTruckReactorData, &createGimmickTruckReactor>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureItemReactorData, &createGimmickItemReactor>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFrameTriggerData2, &createGimmickFrameTrigger2>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickCatapultData, &::createGimmickCatapult>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickQuakeData, &createGimmickQuake>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureSimpleStepJump, &createGimmickStepJump>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickEffectData, &createGimmickEffect>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureTikuwaGroundData, &createGimmickTikuwa>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureElasticityGroundData, &createGimmickElasticity>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureElevatorData, &createGimmickElevator>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureRingLiftData, &createGimmickRingLift>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureStaticModelData, &createGimmickStaticModel>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickSpringData, &createGimmickSpring>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickBreakFloorData, &createGimmickBreakFloor>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMotionGroundAttachData, &createGimmickMotionGroundAttach>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMotionGroundData, &createGimmickMotionGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickShutterData, &createGimmickShutter>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMove4GroundData, &createGimmickMove4Ground>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMoveGroundData, &createGimmickMoveGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickKingStatueData, &createGimmickKingStatue>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMoveAttackTriggerOnceData, &createGimmickMoveAttackTriggerOnce>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMineData, &createGimmickMine>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFirePillarData, &createGimmickFirePillar>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFallingRockData, &createGimmickFallingRock>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMotionAttackGroundData, &createGimmickMotionAttackGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMoveEffectAttackGroundData, &createGimmickMoveEffectAttackGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMoveAttackGroundData, &createGimmickMoveAttackGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureDoorBossData, &createGimmickDoorBoss>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureDoorThreePinData, &createGimmickDoorThreePin>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureDoorBombFactoryData, &createGimmickDoorBombFactory>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickDoorData, &createGimmickDoor>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickBarrelCannnonStaticData, &createGimmickBarrelCannnonNatural>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickBarrelCannnonPathData, &createGimmickBarrelCannnonPath>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickPunchSliderData, &createGimmickMotionPunchSlider>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickPunchSliderData, &createGimmickPunchSlider>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickTruckData, &createGimmickTruck>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickMoveCircleAttackGroundData, &createGimmickMoveCircleAttackGround>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickSympatheticsBlockData, &createGimmickBlockSympathetics>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickBrokenBlockData, &createGimmickBlock>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickHitPointEffectData, &::createGimmickHitPointEffectArea>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickWaterData, &::createGimmickWaterArea>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickBeltConveyorData, &createGimmickBeltConveyor>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickAdventureWindData, &createGimmickWind>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFrameTriggerData, &::createGimmickFrameTrigger>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureEnemyCreatorData, &createGimmickEnemyCreator>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFinalData, &createGimmickFinal>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickNewItemBlockData, &createGimmickNewItemBox>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickAttackSwitchData, &createGimmickAttackSwitchOnce>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickAttackSwitchData, &createGimmickAttackSwitch>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickWarpData, &createGimmickWarpZone>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventureSavePointData, &createGimmickSavePoint>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grDefaultTrigger, &createGimmickDefaultCameraAreaTrigger>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grDefaultTrigger, &createGimmickDefaultAreaTrigger>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickFixedItem, &createGimmickCreateFixedItem>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickItem, &createGimmickCreateItem>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickChangeSceneData, &createGimmickChangeScene>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickWindData2nd, &createGimmickSecondaryWind>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickCameraDemo, &createGimmickCameraDemo>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickLockZone, &createGimmickCameraLock>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grGimmickLockZone, &createGimmickScrollLock>(u32, stDataMultiContainer*);
template void stAdventure2::createGimmickFunc<grAdventurePluralTriggerData, &createGimmickPluralTrigger>(u32, stDataMultiContainer*);

void stAdventure2::entryGimmick() {
    getGround(0)->setVisibility(1);
    getGround(0)->m_isPauseAnim = false;
    stDataMultiContainer* gimmickContainer = NULL;
    stDataMultiContainer* triggerContainer = NULL;
    stDataMultiContainer* soundContainer = NULL;
    stDataContainerData* gimmickData = static_cast<stDataContainerData*>(m_fileData->getData(Data_Type_Misc, 5, 0xFFFE));
    stDataContainerData* triggerData = static_cast<stDataContainerData*>(m_fileData->getData(Data_Type_Misc, 7, 0xFFFE));
    stDataContainerData* soundData = static_cast<stDataContainerData*>(m_fileData->getData(Data_Type_Misc, 8, 0xFFFE));
    if (gimmickData != NULL) {
        gimmickContainer = stDataMultiContainer::create(gimmickData, Heaps::StageInstance);
    }
    if (triggerData != NULL) {
        triggerContainer = stDataMultiContainer::create(triggerData, Heaps::StageInstance);
    }
    if (soundData != NULL) {
        soundContainer = stDataMultiContainer::create(soundData, Heaps::StageInstance);
    }
    if (gimmickContainer != NULL) {
        setGimmick(gimmickContainer);
    } else {
        createPokeTrainerRebirthList(NULL);
    }

    if (triggerContainer != NULL) {
        triggerContainer->getVersion();
        m_enemyCreatorContainer = triggerContainer;
        if (triggerContainer->isMultiContainer()) {
            stDataContainer* sub;
            u32 nodeIdx = 0;
            u32 resId = s_gimmickMagics[2];
            while ((sub = triggerContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                for (u32 i = 0; i < sub->getDataNum(); i++) {
                    grDefaultTrigger* data = ((grDefaultTrigger*)(sub->getData(i)));
                    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(5), &data->m_trigger)->setAreaTrigger(data);
                }
            }
            nodeIdx = 0;
            resId = s_gimmickMagics[3];
            while ((sub = triggerContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                for (u32 i = 0; i < sub->getDataNum(); i++) {
                    grDefaultTrigger* data = ((grDefaultTrigger*)(sub->getData(i)));
                    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(7), &data->m_trigger)->setCameraTrigger(data);
                }
            }
            if (m_advData->m_mode != 3 && m_advData->m_mode != 4) {
                nodeIdx = 0;
                resId = s_gimmickMagics[9];
                while ((sub = triggerContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                    for (u32 i = 0; i < sub->getDataNum(); i++) {
                        stActTriggerEnemyPopData* data = ((stActTriggerEnemyPopData*)(sub->getData(i)));
                        stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(9), &data->m_trigger);
                        stDataContainerData* params[2] = {NULL, NULL};
                        if (m_enemyCreatorContainer != NULL) {
                            if (data->m_bossParamIndex != 0xFFFF) {
                                params[0] = m_enemyCreatorContainer->getContainerData(s_gimmickMagics[71], data->m_bossParamIndex, 0);
                            }
                            if (data->m_spawnParamIndex != 0xFFFF) {
                                params[1] = m_enemyCreatorContainer->getContainerData(s_gimmickMagics[72], data->m_spawnParamIndex, 0);
                            }
                        }
                        stActTriggerEnemyPop* callback = new (Heaps::StageInstance) stActTriggerEnemyPop(data, trigger, m_fileData, params);
                        if (!data->m_isEdge) {
                            trigger->setValidCallback(callback);
                        } else {
                            trigger->setValidEdgeCallback(callback);
                        }
                    }
                }
            }
        }
        m_enemyCreatorContainer = NULL;
    }

    if (soundContainer != NULL) {
        soundContainer->getVersion();
        if (soundContainer->isMultiContainer()) {
            stDataContainer* sub;
            u32 nodeIdx = 0;
            u32 resId = *(const u32*)s_soundTriggerMagic;
            while ((sub = soundContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                for (u32 i = 0; i < sub->getDataNum(); i++) {
                    stTriggerSoundData* data = ((stTriggerSoundData*)(sub->getData(i)));
                    if (adKeepManager::getInstance()->getKeepFlag(data->m_trigger.m_triggerId, data->m_trigger.m_keepKind) != 1) {
                        stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0xB), &data->m_trigger);
                        // BYTES: the constructor's second parameter is an int (__ct__17stActTriggerSoundFP18stTriggerSoundDatai)
                        // and receives the trigger.
                        trigger->setValidCallback(new (Heaps::StageInstance) stActTriggerSound(data, ((int)(trigger))));
                    }
                }
            }
            nodeIdx = 0;
            resId = *(const u32*)s_soundAreaTriggerMagic;
            while ((sub = soundContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                for (u32 i = 0; i < sub->getDataNum(); i++) {
                    stTriggerSoundAreaData* data = ((stTriggerSoundAreaData*)(sub->getData(i)));
                    if (adKeepManager::getInstance()->getKeepFlag(data->m_trigger.m_triggerId, data->m_trigger.m_keepKind) != 1) {
                        stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0xB), &data->m_trigger);
                        trigger->setValidCallback(new (Heaps::StageInstance) stActTriggerAreaSound(data));
                    }
                }
            }
        }
    }

    u32 groundNum = getGroundNum();
    for (u32 i = 0; i != groundNum; i++) {
        Ground* ground = getGround(i);
        if (ground != NULL) {
            ground->setEnableCollisionStatus(true);
            for (u32 j = 0; j < ground->getModelCount(); j++) {
                ground->m_sceneModels[j]->G3dProc(1, 0, 0);
            }
        }
    }
    processMapCorrection();

    if (gimmickContainer != NULL) {
        gimmickContainer->getVersion();
        if (gimmickContainer->isMultiContainer()) {
            stDataContainer* sub;
            u32 nodeIdx = 0;
            u32 resId = s_gimmickMagics[16];
            while ((sub = gimmickContainer->searchContainer(resId, nodeIdx++)) != NULL) {
                for (u32 i = 0; i < sub->getDataNum(); i++) {
                    createGimmickNodeVisibility(((grGimmickNodeVisibilityData*)(sub->getData(i))));
                }
            }
        }
    }

    g_stTriggerMng->setKeepTriggerFlag();
    u32 num = getGroundNum();
    adKeepStepFlag* stepFlag = adKeepManager::getInstance()->getStepFlag(m_stepId);
    for (u32 i = 0; i < num; i++) {
        getGround(i)->setInitializeFlag();
        adKeepStepFlagEntry info;
        memset(&info, 0, sizeof(info));
        info.m_index = i;
        info.m_kind = 0x30;
        if (getStepFlagValue(stepFlag, &info) == true) {
            // BYTES: Ground::setInitializeInfo takes an int (setInitializeInfo__6GroundFi); the record is passed by address.
            getGround(i)->setInitializeInfo(((int)(&info)));
        }
    }

    if (gimmickContainer != NULL) {
        delete gimmickContainer;
    }
    if (triggerContainer != NULL) {
        delete triggerContainer;
    }
    if (soundContainer != NULL) {
        delete soundContainer;
    }
}

// Sets up a fighter of a versus stage from its record. Fifteen records in a row belong to one fighter, one per
// difficulty level: the first one sets everything, the one of the current level the strength.
int stAdventure2::findFighterFromGimmickData(grAdventureFighterData* data, u32 index) {
    gmGlobalModeMelee* melee;
    bool isFirst = false;
    bool isLevel = false;
    u32 const& levelIndex = static_cast<u32>(index % 15);
    if (levelIndex == 0) {
        isFirst = true;
    }
    if (levelIndex == GmGetAdventureGameLevel()) {
        isLevel = true;
    }
    melee = g_GameGlobal->m_modeMelee;
    gmPlayerInitData* player = &melee->m_playersInitData[data->m_playerNo];
    if (isFirst) {
        gmInitPlayerDataDefault(player, data->m_playerNo);
        player->m_characterKind = data->m_characterKind;
        player->m_state = 1;
        player->m_startPointIdx = data->m_playerNo;
        player->m_stockCount = data->m_stockCount;
        int colorFileNo = getColorFileNo(player->m_characterKind, data->m_colorNo);
        player->m_colorFileNo = colorFileNo;
        player->m_colorNo = colorFileNo;
        player->m_0x9 = data->m_0x3;
        player->m_0xA = data->m_0x4;
        gmPlayerInitFlags* flags = reinterpret_cast<gmPlayerInitFlags*>(&player->m_isNoVoice + 1);
        flags->m_0x1B_5 = data->m_0x6;
        flags->m_isMetal = data->m_isMetal;
        flags->m_0x1B_3 = false;
        flags->m_isSpycloak = data->m_isSpycloak;
        flags->m_isSlowFall = data->m_isSlowFall;
        if (flags->m_isSlowFall) {
            player->m_gravity = 0.5f;
        }
        flags->m_0x1B_0 = data->m_isNoVoice;
        player->m_isNoVoice = data->m_isNoVoice ? 1 : 0;
        flags->m_isStamina = data->m_isStamina;
        flags->m_0x1C_6 = data->m_0x11;
        flags->m_0x1C_5 = false;
        flags->m_0x1D_7 = data->m_0xD;
        flags->m_0x1D_6 = true;
        flags->m_0x1D_5 = data->m_0xF;
        flags->m_isRebirthXlu = false;
        player->m_playerId = data->m_playerNo;
        if (data->m_modelKind == 1) {
            flags->m_0x1D_4 = true;
            flags->m_0x1B_3 = true;
        }
        if (data->m_modelKind == 2) {
            flags->m_0x1D_3 = true;
        }
        player->m_startDamage = data->m_startDamage;
        player->m_hitPointMax = data->m_hitPointMax;
        player->m_handicap = data->m_handicap;
        player->m_scale = data->m_scale;
        if (!data->m_isEnemy) {
            player->m_teamNo = 1;
        } else {
            player->m_teamNo = 0;
        }
        switch (data->m_playerNo) {
            case 2: {
                m_advData->unk607_20 = 0;
                if (m_advData->m_charList._2[data->m_playerNo - 1] > 0) {
                    player->m_characterKind = m_advData->m_charList._2[data->m_playerNo - 1];
                }
                break;
            }
            case 3: {
                m_advData->unk607_10 = 0;
                if (m_advData->m_charList._2[data->m_playerNo - 1] > 0) {
                    player->m_characterKind = m_advData->m_charList._2[data->m_playerNo - 1];
                }
                break;
            }
        }
        // The same fighter as a player of the match gets another color.
        if (data->m_modelKind == 0) {
            if (melee->m_playersInitData[0].m_state != 3 &&
                melee->m_playersInitData[0].m_characterKind == player->m_characterKind) {
                player->m_colorFileNo = getColorFileNo(player->m_characterKind, 2);
                player->m_colorNo = 2;
            }
            if (melee->m_playersInitData[1].m_state != 3 &&
                melee->m_playersInitData[1].m_characterKind == player->m_characterKind) {
                player->m_colorFileNo = getColorFileNo(player->m_characterKind, 2);
                player->m_colorNo = 2;
            }
            if (data->m_playerNo == 3 && melee->m_playersInitData[2].m_state != 3 &&
                melee->m_playersInitData[2].m_characterKind == player->m_characterKind) {
                player->m_colorFileNo = getColorFileNo(player->m_characterKind, 3);
                player->m_colorNo = 3;
            }
        }
        s8 colorNo = m_advData->_4922[data->m_playerNo - 2];
        if (colorNo > 0) {
            player->m_colorFileNo = getColorFileNo(player->m_characterKind, colorNo);
            player->m_colorNo = m_advData->_4922[data->m_playerNo - 2];
        }
        if (!data->m_isEnemy) {
            stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &data->m_trigger);
            stPluralTriggerParam param;
            memset(&param, 0, sizeof(param));
            param.m_trigger = data->m_trigger;
            initTriggerData(&param.m_conditions[0]);
            param.m_18 = 0;
            param.m_19 = 0;
            trigger->setPluralTrigger(reinterpret_cast<grAdventurePluralTriggerData*>(&param));
        }
        m_unk590++;
    }
    if (isFirst || isLevel) {
        player->m_cpuType = data->m_cpuType;
        player->m_cpuRank = data->m_cpuRank;
        player->m_glowAttack = data->m_glowAttack;
        player->m_glowDefense = data->m_glowDefense;
        player->m_attackReactionMul = data->m_attackReactionMul;
        player->m_damageReactionMul = data->m_damageReactionMul;
    }
    return 0;
}

void stAdventure2::setGimmick(stDataMultiContainer* container) {
    container->getVersion();
    if (container->isMultiContainer()) {
        createGimmickFunc<grDefaultTrigger, &::createGimmickDefaultAreaTrigger>(s_gimmickMagics[2], container);
        createGimmickFunc<grGimmickPunchSliderData, &::createGimmickPunchSlider>(s_gimmickMagics[65], container);
        createGimmickFunc<grGimmickPunchSliderData, &::createGimmickMotionPunchSlider>(s_gimmickMagics[66], container);
        createGimmickFunc<grGimmickBarrelCannnonPathData, &::createGimmickBarrelCannnonPath>(s_gimmickMagics[37], container);
        createGimmickFunc<grGimmickBarrelCannnonStaticData, &::createGimmickBarrelCannnonNatural>(s_gimmickMagics[36], container);
        createGimmickFunc<grGimmickCatapultData, &::createGimmickCatapult>(s_gimmickMagics[39], container);
        createGimmickFunc<grAdventureSimpleStepJump, &::createGimmickStepJump>(s_gimmickMagics[48], container);
        createGimmickFunc<grGimmickDoorData, &::createGimmickDoor>(s_gimmickMagics[49], container);
        createGimmickFunc<grAdventureDoorBombFactoryData, &::createGimmickDoorBombFactory>(s_gimmickMagics[50], container);
        createGimmickFunc<grAdventureDoorThreePinData, &::createGimmickDoorThreePin>(s_gimmickMagics[51], container);
        createGimmickFunc<grAdventureDoorBossData, &::createGimmickDoorBoss>(s_gimmickMagics[52], container);
        createGimmickFunc<grGimmickWarpData, &::createGimmickWarpZone>(s_gimmickMagics[53], container);
        createGimmickFunc<grDefaultTrigger, &::createGimmickDefaultCameraAreaTrigger>(s_gimmickMagics[3], container);
        createGimmickFunc<grGimmickFrameTriggerData, &::createGimmickFrameTrigger>(s_gimmickMagics[4], container);
        createGimmickFunc<grGimmickFrameTriggerData2, &::createGimmickFrameTrigger2>(s_gimmickMagics[5], container);
        createGimmickFunc<grAdventureItemReactorData, &::createGimmickItemReactor>(s_gimmickMagics[6], container);
        createGimmickFunc<grAdventureTruckReactorData, &::createGimmickTruckReactor>(s_gimmickMagics[7], container);
        createGimmickFunc<grAdventurePluralTriggerData, &::createGimmickPluralTrigger>(s_gimmickMagics[8], container);
        createGimmickFunc<grGimmickCameraScroll, &::createGimmickCameraScroll>(s_gimmickMagics[11], container);
        createGimmickFunc<grGimmickLockZone, &::createGimmickScrollLock>(s_gimmickMagics[55], container);
        createGimmickFunc<grGimmickLockZone, &::createGimmickCameraLock>(s_gimmickMagics[56], container);
        createGimmickFunc<grGimmickCameraDemo, &::createGimmickCameraDemo>(s_gimmickMagics[12], container);
        createGimmickFunc<grGimmickAdventureLadderData, &::createGimmickLadder>(s_gimmickMagics[40], container);
        createGimmickFunc<grGimmickMoveAttackGroundData, &::createGimmickMoveAttackGround>(s_gimmickMagics[25], container);
        createGimmickFunc<grGimmickMoveCircleAttackGroundData, &::createGimmickMoveCircleAttackGround>(s_gimmickMagics[26], container);
        createGimmickFunc<grGimmickMoveEffectAttackGroundData, &::createGimmickMoveEffectAttackGround>(s_gimmickMagics[27], container);
        createGimmickFunc<grGimmickMotionAttackGroundData, &::createGimmickMotionAttackGround>(s_gimmickMagics[28], container);
        createGimmickFunc<grGimmickTruckData, &::createGimmickTruck>(s_gimmickMagics[41], container);
        createGimmickFunc<grGimmickAdventureWindData, &::createGimmickWind>(s_gimmickMagics[42], container);
        createGimmickFunc<grGimmickWindData2nd, &::createGimmickSecondaryWind>(s_gimmickMagics[43], container);
        createGimmickFunc<grGimmickBeltConveyorData, &::createGimmickBeltConveyor>(s_gimmickMagics[44], container);
        createGimmickFunc<grGimmickWaterData, &::createGimmickWaterArea>(s_gimmickMagics[45], container);
        createGimmickFunc<grGimmickHitPointEffectData, &::createGimmickHitPointEffectArea>(s_gimmickMagics[46], container);
        createGimmickFunc<grGimmickAttackSwitchData, &::createGimmickAttackSwitch>(s_gimmickMagics[0], container);
        createGimmickFunc<grGimmickBrokenBlockData, &::createGimmickBlock>(s_gimmickMagics[57], container);
        createGimmickFunc<grGimmickSympatheticsBlockData, &::createGimmickBlockSympathetics>(s_gimmickMagics[58], container);
        createGimmickFunc<grGimmickMoveGroundData, &::createGimmickMoveGround>(s_gimmickMagics[20], container);
        createGimmickFunc<grGimmickMove4GroundData, &::createGimmickMove4Ground>(s_gimmickMagics[21], container);
        createGimmickFunc<grGimmickShutterData, &::createGimmickShutter>(s_gimmickMagics[22], container);
        createGimmickFunc<grGimmickMotionGroundData, &::createGimmickMotionGround>(s_gimmickMagics[23], container);
        createGimmickFunc<grGimmickMotionGroundAttachData, &::createGimmickMotionGroundAttach>(s_gimmickMagics[24], container);
        createGimmickFunc<grGimmickBreakFloorData, &::createGimmickBreakFloor>(s_gimmickMagics[29], container);
        createGimmickFunc<grGimmickSpringData, &::createGimmickSpring>(s_gimmickMagics[38], container);
        createGimmickFunc<grAdventureStaticModelData, &::createGimmickStaticModel>(s_gimmickMagics[19], container);
        createGimmickFunc<grGimmickChangeSceneData, &::createGimmickChangeScene>(s_gimmickMagics[67], container);
        createGimmickFunc<grGimmickFallingRockData, &::createGimmickFallingRock>(s_gimmickMagics[30], container);
        createGimmickFunc<grGimmickFirePillarData, &::createGimmickFirePillar>(s_gimmickMagics[31], container);
        createGimmickFunc<grGimmickMineData, &::createGimmickMine>(s_gimmickMagics[59], container);
        createGimmickFunc<grGimmickMoveAttackTriggerOnceData, &::createGimmickMoveAttackTriggerOnce>(s_gimmickMagics[32], container);
        createGimmickFunc<grGimmickAttackSwitchData, &::createGimmickAttackSwitchOnce>(s_gimmickMagics[1], container);
        createGimmickFunc<grAdventureRingLiftData, &::createGimmickRingLift>(s_gimmickMagics[33], container);
        createGimmickFunc<grAdventureElevatorData, &::createGimmickElevator>(s_gimmickMagics[47], container);
        createGimmickFunc<grAdventureElasticityGroundData, &::createGimmickElasticity>(s_gimmickMagics[34], container);
        createGimmickFunc<grAdventureTikuwaGroundData, &::createGimmickTikuwa>(s_gimmickMagics[35], container);
        createGimmickFunc<grGimmickKingStatueData, &::createGimmickKingStatue>(s_gimmickMagics[69], container);
        createGimmickFunc<grAdventureChangeCameraPathData, &::createGimmickChangeCameraPath>(s_gimmickMagics[68], container);
        createGimmickFunc<grAdventureSavePointData, &::createGimmickSavePoint>(s_gimmickMagics[54], container);
        createGimmickFunc<grGimmickNewItemBlockData, &::createGimmickNewItemBox>(s_gimmickMagics[64], container);
        createGimmickFunc<grGimmickQuakeData, &::createGimmickQuake>(s_gimmickMagics[17], container);
        createGimmickFunc<grGimmickEffectData, &::createGimmickEffect>(s_gimmickMagics[18], container);
        createGimmickFunc<grGimmickFinalData, &::createGimmickFinal>(s_gimmickMagics[70], container);
        createPokeTrainerRebirthList(container);
        createGimmickFunc<grGimmickItem, &::createGimmickCreateItem>(s_gimmickMagics[13], container);
        createGimmickFunc<grGimmickFixedItem, &::createGimmickCreateFixedItem>(s_gimmickMagics[15], container);
        createGimmickFunc<grAdventureEnemyCreatorData, &::createGimmickEnemyCreator>(s_gimmickMagics[60], container);
    }
}

// MATCH-ONLY: the original calls every accessor and constructor here out of line.
#pragma push
#pragma dont_inline on
void stAdventure2::createPokeTrainerRebirthList(stDataMultiContainer* container) {
    std::vector<Vec2f> points;
    Vec3f pos;
    Vec3f dir;
    Vec3f hitPos;
    Vec3f hitNormal;
    dir.set(0.0f, -1000.0f, 0.0f);
    u32 nodeIdx = 0;
    getFighterStartPos(&pos, 0);
    for (u32 i = 0; i < getCollisionNum(); i++) {
        if (stRayCheck(&pos, &dir, &hitPos, &hitNormal, false, getCollision(i), false, 4) == true) {
            points.push_back(Vec2f(hitPos.m_x, hitPos.m_y));
            break;
        }
    }
    if (m_advData->m_mode == 3) {
        u8 kind = GameGlobal::getInstance()->getGlobalVsMeleeCondition()->m_playersInitData[2].m_characterKind;
        if (kind >= 0x1D && kind <= 0x22) {
            getFighterStartPos(&pos, 2);
            for (u32 i = 0; i < getCollisionNum(); i++) {
                if (stRayCheck(&pos, &dir, &hitPos, &hitNormal, false, getCollision(i), false, 4) == true) {
                    points.push_back(Vec2f(hitPos.m_x, hitPos.m_y));
                    break;
                }
            }
        }
    }
    if (container != NULL) {
        stDataContainer* sub;
        while ((sub = container->searchContainer(s_gimmickMagics[55], nodeIdx++)) != NULL) {
            for (u32 i = 0; i < sub->getDataNum(); i++) {
                grGimmickLockZone* zone = ((grGimmickLockZone*)(sub->getData(i)));
                getScrollLockPoketrainerPos(&pos, zone->m_cameraIndex);
                for (u32 j = 0; j < getCollisionNum(); j++) {
                    if (stRayCheck(&pos, &dir, &hitPos, &hitNormal, false, getCollision(j), false, 4) == true) {
                        points.push_back(Vec2f(hitPos.m_x, hitPos.m_y));
                        break;
                    }
                }
            }
        }
    }
    if (m_rebirthPosGimmick != NULL) {
        for (u32 i = 0; i < m_rebirthPosGimmick->getRebirthPointNum(); i++) {
            pos = Vec3f(m_rebirthPosGimmick->getRebirthPos(i)->m_pos, 0.0f);
            for (u32 j = 0; j < getCollisionNum(); j++) {
                if (stRayCheck(&pos, &dir, &hitPos, &hitNormal, false, getCollision(j), false, 4) == true) {
                    points.push_back(Vec2f(hitPos.m_x, hitPos.m_y));
                    break;
                }
            }
        }
    }
    m_pokeTrainerPointNum = points.size();
    m_pokeTrainerPointData = new (Heaps::StageInstance) Vec2f[m_pokeTrainerPointNum];
    for (u8 i = 0; i < m_pokeTrainerPointNum; i++) {
        points[i].m_y += 10.0f;
        m_pokeTrainerPointData[i] = points[i];
    }
}
#pragma pop

void stAdventure2::getScrollLockPoketrainerPos(Vec3f* outPos, int index) {
    nw4r::g3d::ResFile resFile(m_fileData->getData(Data_Type_Model, index, 0xFFFE));
    nw4r::g3d::ResMdl resMdl = resFile.GetResMdl(0);
    nw4r::g3d::ResNode resNode = resMdl.GetResNode(1);
    Vec3f* trans = &resNode.ptr()->m_translation;
    outPos->m_x = trans->m_x;
    outPos->m_y = trans->m_y;
    outPos->m_z = trans->m_z;
}

grGimmickMotionPath* stAdventure2::createGimmickCameraScroll(grGimmickCameraScroll* data) {
    grGimmickMotionPath* scrollPath;
    grGimmickMotionPath* rebirthPosPath = NULL;
    stTrigger* trigger;
    bool hasRebirthPosPath = false;
    trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0xA), &data->m_trigger);
    scrollPath = grGimmickMotionPath::create(static_cast<u8>(data->m_motionPathData.m_mdlIndex), s_pathLocator, s_grGimmickForceScrollName);
    addGround(scrollPath);
    if (static_cast<u8>(data->m_motionPathData.m_7) != 0) {
        hasRebirthPosPath = true;
    }
    if (hasRebirthPosPath) {
        rebirthPosPath = grGimmickMotionPath::create(static_cast<u8>(data->m_motionPathData.m_7), s_pathLocator, s_grGimmickForceScrollRibirthPosName);
        addGround(rebirthPosPath);
    }
    data->m_motionPathData.m_motionRatio = data->m_difficultyRatios[GmGetAdventureGameLevel()];
    scrollPath->setGimmickData(data);
    scrollPath->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    if (hasRebirthPosPath) {
        rebirthPosPath->setGimmickData(data);
        rebirthPosPath->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    }
    trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerForceScrollOn(this, scrollPath, rebirthPosPath, data));
    return scrollPath;
}

Ground* stAdventure2::createGimmickNodeVisibility(grGimmickNodeVisibilityData* data) {
    u16 triggerId = data->m_triggerId;
    if (triggerId == 0 || adKeepManager::getInstance()->getKeepFlag(triggerId, data->m_keepKindByte) == 1) {
        Vec3f pos;
        setGimmickNodeVisibility(*data, &pos);
    } else {
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, ((stTriggerData*)(&data->m_triggerId)));
        trigger->setValidEdgeCallback(
            new (Heaps::StageInstance) stActTriggerCreteGimmick<grGimmickNodeVisibilityData, &stAdventure2::setGimmickNodeVisibilityEffect>(*data));
        u8 prevVis = data->m_isVisible;
        if (prevVis != 0) {
            data->m_isVisible = 0;
        } else {
            data->m_isVisible = 1;
        }
        trigger->setUnValidEdgeCallback(
            new (Heaps::StageInstance) stActTriggerCreteGimmick<grGimmickNodeVisibilityData, &stAdventure2::setGimmickNodeVisibilityEffect>(*data));
        data->m_isVisible = prevVis;
    }
    return NULL;
}

void stAdventure2::setGimmickNodeVisibilityEffect(grGimmickNodeVisibilityData& data) {
    Vec3f pos;
    if (setGimmickNodeVisibility(data, &pos)) {
        g_sndSystem->playSE(data.m_sndId, -1, 0, 0, -1);
        g_ecMgr->setEffect(data.m_efId, &pos);
    }
}

bool stAdventure2::setGimmickNodeVisibility(grGimmickNodeVisibilityData& data, Vec3f* outPos) {
    u32 groundNum = getGroundNum();
    for (u32 i = 0; i < groundNum; i++) {
        Ground* ground = getGround(i);
        if (data.m_mdlIndex == ground->getMdlIndex()) {
            for (u32 modelIndex = 0; modelIndex < ground->getModelCount(); modelIndex++) {
                ground->setNodeVisibility(data.m_isVisible != 0, static_cast<u16>(modelIndex), data.m_nodeName, true, false);
                ground->setNodeCollision(data.m_isVisible != 0, static_cast<u16>(modelIndex), data.m_nodeName, true);
                ground->getNodePosition(outPos, modelIndex, data.m_nodeName);
            }
        }
    }
    return true;
}

void stAdventure2::changeGimmickCameraPath(grAdventureChangeCameraPathData& data) {
    u8 pathIndex = data.m_pathIndex;
    m_cameraPath = NULL;
    grFixedPathCollection* path =
        static_cast<grFixedPathCollection*>(m_fileData->getData(Data_Type_Misc, pathIndex, 0xFFFE));
    if (path != NULL) {
        path->relocation();
        m_cameraPath = path;
        CameraController* cc = CameraController::getInstance();
        static_cast<cmAdventureController*>(cc->m_adventureController)->unkA0 =
            ((cmAdventurePolygonCollection*)(m_cameraPath));
    }
}

void stAdventure2::createRebirthPosSetArea() {
    if (m_rebirthPosGimmick != NULL) {
        u16 num = m_rebirthPosGimmick->getRebirthPointNum();
        for (u32 i = 0; i < num; i++) {
            grAdventureRebirthPosData* data = m_rebirthPosGimmick->getRebirthPos(i);
            stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(5), -1);
            Vec2f min;
            Vec2f max;
            if (data->m_bottomRight[0] < data->m_topLeft[0]) {
                min.m_x = data->m_bottomRight[0];
                max.m_x = data->m_topLeft[0];
            } else {
                min.m_x = data->m_topLeft[0];
                max.m_x = data->m_bottomRight[0];
            }
            if (data->m_bottomRight[1] < data->m_topLeft[1]) {
                min.m_y = data->m_bottomRight[1];
                max.m_y = data->m_topLeft[1];
            } else {
                min.m_y = data->m_topLeft[1];
                max.m_y = data->m_bottomRight[1];
            }
            trigger->setSquareTrigger(min, max, false);
            // HYPOTHESIS: grAdventureRebirthPosData and grAdvRebirthPosData name the same 0x18-byte record.
            trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerCreteGimmick<const grAdvRebirthPosData, &stAdventure2::setRebirthPos>(
                *((grAdvRebirthPosData*)(data))));
        }
    }
}

void srReportLessDebugOpt(const char* format, ...);

void stAdventure2::setRebirthPos(const grAdvRebirthPosData& data) {
    m_rebirthPos.m_x = data.m_pos[0];
    m_rebirthPos.m_y = data.m_pos[1];
    m_rebirthPos.m_z = 0.0f;
    // HYPOTHESIS: the int 1 is a report level; the two floats stay in f1/f2 (cr1eq set).
    srReportLessDebugOpt("stAdventure2::setRebirthPos(%4.2f, %4.2f)\n", 1, m_rebirthPos.m_x, m_rebirthPos.m_y);
}

void srReportLessDebugOpt(const char* format, ...) {
}

void stAdventure2::setRebirthPosForForceScroll(Vec3f* pos) {
    Vec3f dir(0.0f, -50.0f, 0.0f);
    Vec3f hitPos;
    Vec3f normal;
    if (stRayCheck(pos, &dir, &hitPos, &normal, true, NULL, false, 1)) {
        m_unk56C = hitPos;
    } else {
        float x = pos->m_x;
        m_unk56C.set(x, pos->m_y, 0.0f);
    }
}

int stAdventure2::getPokeTrainerPointNum() {
    return m_pokeTrainerPointNum;
}

void stAdventure2::getPokeTrainerPointData(Vec2f* pos, int index) {
    *pos = m_pokeTrainerPointData[index];
}

float stAdventure2::getPokeTrainerPositionZ() {
    if (m_advStageParam != NULL) {
        return m_advStageParam->m_pokeTrainerPosZ;
    }
    return 20.0f;
}

void stAdventure2::changeCamearaMeleeMode(u32 index) {
    if (index != 0xFF) {
        void* data = m_fileData->getData(Data_Type_Model, index, 0xFFFE);
        if (data != NULL) {
            nw4r::g3d::ResFile resFile(data);
            m_stagePositions->loadPositionData(&resFile);
        }
    }
    m_stagePositions->unk61 = false;
    m_flag550_0 = false;
    m_unk52C = 1;
    updateStagePositions();
    if (CameraController::getInstance() != NULL) {
        CameraController::getInstance()->changeInput(CameraController::Kind(2));
        gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
        camera->m_far = 1000000.0f;
        cmAIController* ctrl = dynamic_cast<cmAIController*>(CameraController::getInstance()->m_currentController);
        ctrl->updateCameraPosTarget();
        ctrl->unk94_01 = false;
        g_ftManager->m_noDeadUp = false;
    }
}

void stAdventure2::changeAdvCamearaMeleeMode(u32 index) {
    void* data = m_fileData->getData(Data_Type_Model, index, 0xFFFE);
    if (data != NULL) {
        nw4r::g3d::ResFile resFile(data);
        m_stagePositions->loadPositionData(&resFile);
    }
    m_stagePositions->unk61 = false;
    m_unk52C = 1;
    m_flag550_0 = false;
    updateStagePositions();
    if (CameraController::getInstance() != NULL) {
        cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
        if (ctrl != NULL) {
            ctrl->unk9_mode = 2;
            ctrl->unk144 = 1;
            ctrl->initialize();
        }
        ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
        if (ctrl != NULL && m_advStageParam != NULL) {
            ctrl->_DC = m_advStageParam->m_meleeCameraDC;
            fn_800A5990(ctrl, &m_advStageParam->m_meleeCameraZoom);
        }
        g_ftManager->m_noDeadUp = false;
    }
}

void stAdventure2::changeCamearaAdventureMode() {
    m_stagePositions->initAdv(m_flag550_1);
    m_flag550_0 = true;
    m_unk52C = 0;
    updateStagePositions();
    CameraController::getInstance()->changeInput(CameraController::Kind(3));
    if (CameraController::getInstance() != NULL) {
        cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
        ctrl->unk9_mode = 0;
        ctrl->unk144 = 1;
        ctrl->initialize();
        ctrl->resetTarget();
        Vec3f target;
        target = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
        m_stagePositions->m_centerPos = target;
        applyAdvCameraParam(this);
        g_ftManager->m_noDeadUp = true;
    }
}

void stAdventure2::changeCameraForceTargetMode(bool unk) {
    m_unk52C = 2;
    updateStagePositions();
    if (CameraController::getInstance() != NULL) {
        cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
        if (ctrl != NULL) {
            if (unk) {
                ctrl->unk9_mode = 3;
                ctrl->unk144 = 1;
                ctrl->initialize();
            } else {
                ctrl->unk9_mode = 1;
                ctrl->unk144 = 1;
                ctrl->initialize();
            }
            ctrl->resetTarget();
        }
    }
}

void stAdventure2::setCameraAdvCameraTarget(Vec3f* pos) {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        ctrl->_38 = *pos;
    }
}

void stAdventure2::setDemoCameraParam(Vec3f* pos, Vec3f* target) {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        ctrl->_138 = *pos;
        ctrl->_38 = *target;
    }
}

void stAdventure2::setCameraAdvCameraOffset(Vec2f* offset) {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        ctrl->_F8 = offset->m_x;
        ctrl->_FC = offset->m_y;
        ctrl->unk8_mode = 2;
    }
}

void stAdventure2::stopCameraAdvCameraOffset() {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        ctrl->unk8_mode = 0;
    }
}

void stAdventure2::setFighterPos(int player, Vec3f* pos) {
    int entryId = g_ftManager->getEntryId(player);
    if (entryId != -1) {
        if (g_ftManager->isFighterEnableWarp(entryId)) {
            if (g_ftManager->getFighterOperationStatus(entryId) != 0) {
                g_ftManager->setWarpFighter(entryId, pos, 1.0f, 0);
            }
        }
    }
}

void stAdventure2::setFighterWarp(const char* nodeName, bool isSecondWarped) {
    strncpy(m_startPosNodeName, nodeName, 0x1F);
    for (int i = 0; i < 4; i++) {
        setFighterStartDamage(i);
    }
    Vec3f pos(0.0f, 0.0f, 0.0f);
    int entryId = g_ftManager->getEntryId(0);
    if (entryId != -1) {
        getFighterStartPos(&pos, 0);
        g_ftManager->startFighter(entryId, &pos, 1.0f);
        m_rebirthPos.m_x = pos.m_x;
        m_rebirthPos.m_y = pos.m_y;
        m_rebirthPos.m_z = pos.m_z;
    }
    if (isSecondWarped) {
        Vec3f secondPos(0.0f, 0.0f, 0.0f);
        int secondEntryId = g_ftManager->getEntryId(1);
        if (secondEntryId != -1) {
            getFighterStartPos(&secondPos, 1);
            g_ftManager->startFighter(secondEntryId, &secondPos, 1.0f);
        }
    }
    cmAdventureController* ctrl;
    for (u32 i = 0, groundNum = getGroundNum(); i != groundNum; i++) {
        grAdventureMoveGround* ground = dynamic_cast<grAdventureMoveGround*>(getGround(i));
        if (ground != NULL) {
            ground->setAttachPathdataFrame(0.0f);
        }
    }
    ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        Vec3f startPos;
        getFighterStartPos(&startPos, 0);
        Vec2f cameraPos;
        cameraPos.m_x = startPos.m_x;
        cameraPos.m_y = startPos.m_y;
        fn_800A58C0(ctrl, &cameraPos, 0, 0.0f);
        if (m_advData->m_mode == 0 || m_advData->m_mode == 4) {
            m_rebirthPos.m_x = startPos.m_x;
            m_rebirthPos.m_y = startPos.m_y;
            m_rebirthPos.m_z = startPos.m_z;
        }
    }
    g_efScreen->reset();
}

bool stAdventure2::helperStarWarp(bool force) {
    bool isOutOfView = true;
    int entryId = g_ftManager->getEntryId(1);
    bool isWarped = false;
    for (int playerNo = 0; playerNo < 4; playerNo++) {
        int playerEntryId = g_ftManager->getEntryId(playerNo);
        if (playerEntryId != -1) {
            ftOwner* owner = g_ftManager->getOwner(playerEntryId);
            owner->setStartDamage(owner->getDamage());
        }
    }
    if (entryId != -1 && g_ftManager->isFighterEnableWarp(entryId)) {
        if (g_ftManager->getFighterOperationStatus(entryId) == 0) {
            isWarped = true;
        } else {
            if (!force) {
                Vec3f pos;
                if (getFighterPos(1, &pos)) {
                    gfCamera::ClipSphere sphere;
                    sphere.center.set(pos.m_x, pos.m_y, pos.m_z);
                    sphere.radius = 0.0f;
                    if (gfCameraManager::getManager()->m_cameras[0].isClipIn(&sphere)) {
                        isOutOfView = false;
                    }
                }
            }
            if (isOutOfView) {
                if (g_ftManager->isSubFighterDead(entryId)) {
                    g_ftManager->getOwner(entryId)->setSubFighterStartStandby(true);
                }
                g_ftManager->standbyFighterAdvFollow(entryId);
                // TODO(wave10): the original passes 3 to startFighter's bool parameter.
                g_ftManager->startFighter(entryId, true);
                isWarped = true;
            }
        }
    }
    return isWarped;
}

void stAdventure2::setFighterStartDamage(int player) {
    int entryId = g_ftManager->getEntryId(player);
    if (entryId != -1) {
        ftOwner* owner = g_ftManager->getOwner(entryId);
        owner->setStartDamage(owner->getDamage());
    }
}

void stAdventure2::resetCameraTarget() {
    gfCameraController* controller = CameraController::getInstance()->m_currentController;
    Vec3f target = m_rebirthPos;
    // MATCH-ONLY: the original also copies the initial target into a 2D vector.
    Vec2f pos(target);
    switch (CameraController::getInstance()->m_currentControllerKind) {
        case 3:
        case 4: {
            cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(controller);
            target = ctrl->getTargetInsteadFighterPosition();
            ctrl->_DC = m_advStageParam != NULL ? m_advStageParam->m_advCameraDC : 200.0f;
            break;
        }
    }
    if (m_stagePositions != NULL) {
        u8 mode = m_advData->m_mode;
        if (mode == 0 || mode == 4) {
            m_stagePositions->m_centerPos = target;
            m_stagePositions->unk62 = m_flag550_1;
        }
    }
}

void stAdventure2::setCameraCompulsorilyModed(Vec2f* pos) {
    cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
    if (ctrl != NULL) {
        fn_800A58C0(ctrl, pos, 0, 0.0f);
    }
}

bool stAdventure2::getFighterPos(int playerNo, Vec3f* outPos) {
    int entryId = g_ftManager->getEntryId(playerNo);
    if (entryId == -1) {
        return false;
    }
    Fighter* ft = g_ftManager->getFighter(entryId, -1);
    if (ft == NULL) {
        return false;
    }
    if (!g_ftManager->isFighterActivate(entryId, -1)) {
        return false;
    }
    if (!g_ftManager->isFighterPositionAccessable(entryId, -1)) {
        return false;
    }
    *outPos = soExternalValueAccesser::getPos(ft);
    return true;
}

void stAdventure2::getFighterStartPos(Vec3f* startPos, int fighterIndex) {
    Stage::getFighterStartPos(startPos, fighterIndex);
    grAdventureFighterPos* fighterPos = dynamic_cast<grAdventureFighterPos*>(getGround(1));
    if (fighterPos != NULL) {
        if (!fighterPos->getLocaterNodePosition(startPos, m_startPosNodeName)) {
            return;
        }
    }
}

void stAdventure2::getFighterReStartPos(Vec3f* pos, int index) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    if (!isSpecialRestartMode()) {
        switch (m_unk52C) {
        case 0:
            if (!m_flag550_2 && index == 0) {
                *pos = m_rebirthPos;
            } else {
                if (!getFighterPos(0, pos)) {
                    *pos = m_rebirthPos;
                }
            }
            break;
        case 1:
            Stage::getFighterReStartPos(pos, index);
            break;
        case 2:
            *pos = m_unk56C;
            break;
        }
    } else {
        Stage::getFighterReStartPos(pos, index);
    }
}

void stAdventure2::createItem(itGenId genId, Vec3f* pos) {
    itManager::getInstance()->lotCreateItem(m_itemGenSheetKind, genId, pos, -1, -1, static_cast<itKind>(-1));
}

void stAdventure2::notifyEnemyEventOnHit(int createId, u32 taskId, u32 damage, gfTask::Category category) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->notifyDamage(createId, damage);
    stAdventureInfoEmZako* zako = stAdventureInfoMediation::getInstance()->getEmZako();
    if (zako->isZako(createId)) {
        StageObject* obj = dynamic_cast<StageObject*>(gfTaskScheduler::getInstance()->getTaskById(category, taskId));
        if (obj != NULL) {
            if (category == gfTask::Category_Fighter) {
                Fighter* ft = dynamic_cast<Fighter*>(obj);
                if (ft != NULL) {
                    int playerNo = g_ftManager->getPlayerNo(ft->m_entryId);
                    if (playerNo != -1) {
                        zako->init(createId, playerNo);
                        zako->unk58 = true;
                    } else {
                        zako->unk58 = false;
                    }
                }
            } else if (category == gfTask::Category_Item || category == gfTask::Category_Weapon) {
                int entryId = g_ftManager->getEntryIdFromTaskId(soExternalValueAccesser::getTeamOwnerId(obj), NULL);
                int playerNo = g_ftManager->getPlayerNo(entryId);
                if (playerNo != -1) {
                    zako->init(createId, playerNo);
                    zako->unk58 = true;
                } else {
                    zako->unk58 = false;
                }
            } else {
                soDamageAttackerInfo info;
                soExternalValueAccesser::getAttackerInfo(obj, &info);
                if (info.m_indirectSoKind == StageObject_Fighter) {
                    Fighter* ft = dynamic_cast<Fighter*>(
                        gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Fighter, info.m_indirectTaskId));
                    if (ft != NULL) {
                        int playerNo = g_ftManager->getPlayerNo(ft->m_entryId);
                        if (playerNo != -1) {
                            zako->init(createId, playerNo);
                            zako->unk58 = true;
                        } else {
                            zako->unk58 = false;
                        }
                    }
                } else {
                    int entryId = g_ftManager->getEntryIdFromTaskId(soExternalValueAccesser::getTeamOwnerId(obj), NULL);
                    if (entryId != -1) {
                        zako->init(createId, g_ftManager->getPlayerNo(entryId));
                        zako->unk58 = true;
                    } else {
                        zako->unk58 = false;
                    }
                }
            }
        } else {
            zako->unk58 = false;
        }
    }
}

void stAdventure2::notifyEnemyEventCreateForLeftWnBossPackn(u32 createId) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->setBossPacknWnLeft(createId);
}

void stAdventure2::notifyEnemyEventCreateForRightWnBossPackn(u32 createId) {
    stAdventureInfoMediation::getInstance()->getEmBoss()->setBossPacknWnRight(createId);
}

int stAdventure2::getAttackFighterNo(u32 taskId) {
    gfTask* task = gfTaskScheduler::getInstance()->getTask(taskId);
    for (u32 count = 0; count < 5; count++) {
        if (task == NULL) {
            srReportLessRelease("getAttackFighterNo : Not exist task. nTaskID='%d'\n", taskId);
            return -1;
        }
        switch (task->m_taskCategory) {
            case gfTask::Category_Fighter: {
                int playerNo = g_ftManager->getPlayerNo(dynamic_cast<Fighter*>(task)->m_entryId);
                srReportLessRelease("getAttackFighterNo : Attacker is Fighter. No = '%d'\n", playerNo);
                return playerNo;
            }
            case gfTask::Category_Enemy:
                srReportLessRelease("getAttackFighterNo : Attacker is Enemy. nTaskID='%d'\n", taskId);
                return -1;
            case gfTask::Category_Ground:
                srReportLessRelease("getAttackFighterNo : Attacker is Yakumono. nTaskID='%d'\n", taskId);
                return -1;
            case gfTask::Category_Weapon:
                srReportLessRelease("getAttackFighterNo : Attacker is Weapon. nTaskID='%d'\n", taskId);
                return -1;
            case gfTask::Category_Item:
                srReportLessRelease("getAttackFighterNo : Attacker is Item. nTaskID='%d'\n", taskId);
                return -1;
        }
    }
    srReportLessRelease("getAttackFighterNo : Loop count is over. nTaskID='%d', count = %d\n", taskId, 5);
    return -1;
}

void stAdventure2::notifyEntryDoor() {
    setStageOutEffectInit(1);
    u32 groundNum = getGroundNum();
    for (u32 i = 0; i < groundNum; i++) {
        getGround(i)->setMotionRatio(0.0f);
    }
    if (stAdventureInfoMediation::getInstance() != NULL) {
        stAdventureInfoMediation::getInstance()->notifyStepJump();
    }
    m_unk1B8 = true;
}

void stAdventure2::initAdventureStageParam(gfArchive* archive) {
    void* data = archive->getData(Data_Type_Misc, 10, 0xFFFE);
    if (data != NULL) {
        if (m_advStageParamContainer != NULL) {
            return;
        }
        m_advStageParamContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        if (m_advStageParamContainer->m_filedata->m_MAGIC == resMagic("ADPM")) {
            m_advStageParam = ((stAdventure2StageParam*)(m_advStageParamContainer->getData(0)));
        }
    }
    if (m_advData->m_flags.m_unk0 == 0 && m_advData->m_flags.m_unk1 == 0) {
        m_advData->unk61C = 0;
        if (m_advStageParam != NULL && m_advData != NULL) {
            m_advData->unk61C = m_advStageParam->m_timeLimitSeconds * 60;
        }
    }
    initSoundParameters();
    setSoundParameters(m_advStageParam);
}

void stAdventure2::initForGameMode() {
    gmGlobalModeMelee* modeMelee = g_GameGlobal->m_modeMelee;
    switch (m_advData->m_mode) {
        case 0:
            srReportLessRelease("Set game mode Nomal.\n");
            g_ftManager->setParamPattern(1);
            g_ftManager->unk6f_80 = true;
            g_ftManager->setPokemonStaminaSystem(false);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                modeMelee->m_playersInitData[i].m_visibilityScale = 1.2f;
                // HYPOTHESIS: two step ids that keep the normal scale.
                if (m_stepId == 0x5B010100 || m_stepId == 0x63000400) {
                    modeMelee->m_playersInitData[i].m_visibilityScale = 1.0f;
                }
            }
            break;
        case 1:
            srReportLessRelease("Set game mode VS Zako.\n");
            g_ftManager->setParamPattern(0);
            g_ftManager->unk6f_80 = true;
            g_ftManager->setPokemonStaminaSystem(false);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                modeMelee->m_playersInitData[i].m_visibilityScale = 1.2f;
            }
            break;
        case 2:
            srReportLessRelease("Set game mode VS Boss.\n");
            g_ftManager->setParamPattern(0);
            g_ftManager->setPokemonStaminaSystem(false);
            aiMgr::setAdventureMd(0);
            if (m_stepId == 0x5A000100 || m_stepId == 0x5A010100 || m_stepId == 0x5A020100) {
                g_ftManager->unk6f_80 = false;
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    modeMelee->m_playersInitData[i].m_visibilityScale = 1.0f;
                }
            } else {
                g_ftManager->unk6f_80 = true;
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    modeMelee->m_playersInitData[i].m_visibilityScale = 1.2f;
                }
            }
            break;
        case 3:
            srReportLessRelease("Set game mode VS Fighter.\n");
            m_advData->unk607_20 = true;
            m_advData->unk607_10 = true;
            g_ftManager->setParamPattern(0);
            g_ftManager->unk6f_80 = false;
            g_ftManager->setPokemonStaminaSystem(true);
            aiMgr::setAdventureMd(0);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                modeMelee->m_playersInitData[i].m_visibilityScale = 1.0f;
            }
            break;
        case 4:
            srReportLessRelease("Set game mode Save Point.\n");
            for (int i = 0; i < MAX_PLAYERS; i++) {
                modeMelee->m_playersInitData[i].m_visibilityScale = 1.2f;
            }
            break;
    }
}

void stAdventure2::initStagePositionData() {
    int index;
    if (m_advData->m_mode == 0 || m_advData->m_mode == 4) {
        index = 1;
    } else {
        index = 100;
    }
    void* data = m_fileData->getData(Data_Type_Model, index, 0xFFFE);
    if (data != NULL) {
        nw4r::g3d::ResFile resFile(data);
        createStagePositions(&resFile);
    } else {
        createStagePositions();
    }
    lbl_805A0360->m_flags.m_useClipRange = false;
    switch (m_advData->m_mode) {
        case 0:
        case 4:
            m_stagePositions->initAdv(true);
            m_stagePositions->m_centerPos = m_rebirthPos;
            lbl_805A0360->m_flags.m_useClipRange = true;
            break;
        case 1:
        case 2:
        case 3:
            m_flag550_0 = false;
            break;
    }
    updateStagePositions();
}

void stAdventure2::initCameraParam() {
    cmAIController* aiController = dynamic_cast<cmAIController*>(CameraController::getInstance()->m_currentController);
    cmAdventureController* advController =
        static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
    advController->unk9_mode = 0;
    advController->unk144 = true;
    advController->initialize();
    advController->_1C = 0.0f;
    float param[32];
    testStageInfoInit(param);
    CameraParam* cameraParam = new (Heaps::StageInstance) CameraParam;
    cameraParam->setParam(param);
    unk7C = true;
    m_cameraParam2 = cameraParam;
    m_cameraParam1 = cameraParam;
    setPauseCameraParam();
    if (m_advStageParam == NULL) {
        srReportLessRelease("#### Not found Adventure stage parameters.\n");
    } else {
        m_cameraParam1->m_verticalRotationFactor = m_advStageParam->m_verticalRotationFactor;
        m_cameraParam1->m_horizontalRotationFactor = m_advStageParam->m_horizontalRotationFactor;
        m_cameraParam1->m_minZ = m_advStageParam->m_minZ;
        m_cameraParam1->m_maxZ = m_advStageParam->m_maxZ;
        m_cameraParam1->m_48 = 0.017453292f * m_advStageParam->m_cameraAngle48;
        m_cameraParam1->m_fighterBubbleBufferMultiplier = 0.017453292f * m_advStageParam->m_cameraAngle2C;
    }
    switch (m_advData->m_mode) {
        case 0:
        case 4:
            applyAdvCameraParam(this);
            break;
        case 2:
            if (aiController != NULL) {
                aiController->unk94_40 = true;
            }
            break;
        case 1:
        case 3:
            if (aiController != NULL) {
                aiController->unk94_40 = false;
            }
            break;
    }
    if (advController->unk9_mode == 0 && CameraController::getInstance()->m_currentControllerKind == CameraController::Adventure) {
        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
        cmAdventureController* ctrl = dynamic_cast<cmAdventureController*>(CameraController::getInstance()->m_currentController);
        if (ctrl != NULL) {
            Vec3f startPos;
            getFighterStartPos(&startPos, 0);
            if (m_advData->m_mode == 0) {
                Vec2f pos(startPos.m_x, startPos.m_y);
                // HYPOTHESIS: the first player's m_0x9 is its signed start facing.
                fn_800A58C0(ctrl, &pos, 1, static_cast<s8>(melee->m_playersInitData[0].m_0x9));
            } else {
                Vec2f pos(startPos.m_x, startPos.m_y);
                fn_800A58C0(ctrl, &pos, 0, 0.0f);
            }
            if (m_advData->m_mode == 0 || m_advData->m_mode == 4) {
                m_rebirthPos.m_x = startPos.m_x;
                m_rebirthPos.m_y = startPos.m_y;
                m_rebirthPos.m_z = startPos.m_z;
            }
        }
    }
}

void stAdventure2::unResistCameraSubjectOnPositionCenter() {
    m_cameraSubject.unRegist();
}

Rect2D* stAdventure2::getAIRange() {
    static Rect2D s_aiRange;
    s_aiRange = m_deadRange;
    float h = s_aiRange.m_up - s_aiRange.m_down;
    s_aiRange.m_up += h;
    s_aiRange.m_down -= h;
    return &s_aiRange;
}

float stAdventure2::getFighterDeadEffectSizeRate() {
    if (!isCameraLocked()) {
        Vec3f target;
        target = gfCameraManager::getManager()->getCamera(0)->m_targetPos;
        return (CameraController::getInstance()->unk15C - target.m_x) / 200.0f;
    }
    return m_fighterDeadEffectSizeRate;
}

float stAdventure2::getEnemyDeadEffectSizeRate() {
    if (!isCameraLocked()) {
        Vec3f target;
        target = gfCameraManager::getManager()->getCamera(0)->m_targetPos;
        return (CameraController::getInstance()->unk15C - target.m_x) / 250.0f;
    }
    return m_enemyDeadEffectSizeRate;
}

bool stAdventure2::isCameraLocked() {
    if (CameraController::getInstance() == NULL) {
        return false;
    }
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::Adventure ||
        CameraController::getInstance()->m_currentControllerKind == CameraController::AdventureFree ||
        CameraController::getInstance()->m_currentControllerKind == CameraController::FighterTarget) {
        return false;
    }
    return true;
}

bool stAdventure2::isBossBattleMode() {
    return g_GameGlobal->m_advData->m_flags.m_unk0 != 0;
}

bool stAdventure2::isSimpleBossBattleMode() {
    return g_GameGlobal->m_advData->m_flags.m_unk1 != 0;
}

void stAdventure2::setPauseCameraParam() {
    if (m_advStageParam == NULL) {
        return;
    }
    gfCamera* camera = gfCameraManager::getManager()->m_cameras;
    Vec3f center;
    center = camera->m_targetPos;
    cmStageParamPaused param;
    param.m_angle = m_advStageParam->m_pausedAngle;
    param.m_zoomIn = m_advStageParam->m_pausedZoomIn;
    param.m_zoomDefault = m_advStageParam->m_pausedZoomDefault;
    param.m_zoomOUt = m_advStageParam->m_pausedZoomOut;
    param.m_centerPos = center;
    if (isBossBattleMode() || isSimpleBossBattleMode()) {
        param.m_rotYMin = m_advStageParam->m_pausedRotYMin;
        param.m_rotYMax = m_advStageParam->m_pausedRotYMax;
        param.m_rotXMin = m_advStageParam->m_pausedRotXMin;
        param.m_rotXMax = m_advStageParam->m_pausedRotXMax;
        param.m_offsetRange.m_0 = -70.0f;
        param.m_offsetRange.m_4 = 70.0f;
        param.m_offsetRange.m_8 = 30.0f;
        param.m_offsetRange.m_12 = 0.0f;
        param.m_60[0] = m_advStageParam->m_paused60[0];
        param.m_60[1] = m_advStageParam->m_paused60[1];
        param.m_60[2] = m_advStageParam->m_paused60[2];
        param.m_60[3] = m_advStageParam->m_paused60[3];
    } else {
        param.m_rotYMin = 0.0f;
        param.m_rotYMax = 0.0f;
        param.m_rotXMin = 0.0f;
        param.m_rotXMax = 0.0f;
        param.m_offsetRange.m_0 = -m_advStageParam->m_pausedRotXMax;
        param.m_offsetRange.m_4 = m_advStageParam->m_pausedRotXMin;
        param.m_offsetRange.m_8 = m_advStageParam->m_pausedRotYMin;
        param.m_offsetRange.m_12 = -m_advStageParam->m_pausedRotYMax;
        param.m_60[0] = m_advStageParam->m_paused60[0];
        param.m_60[1] = m_advStageParam->m_paused60[1];
        param.m_60[2] = m_advStageParam->m_paused60[2];
        param.m_60[3] = m_advStageParam->m_paused60[3];
    }
    if (CameraController::getInstance() != NULL) {
        fn_8009D158(CameraController::getInstance(), &param);
    }
    applyAdvCameraParam(this);
}

void stAdventure2::initAdventureDropItemParameterCommon(gfArchive* archive) {
    void* data = archive->getData(Data_Type_Misc, 6, 0xFFFE);
    if (data != NULL && m_versusDropItemContainer == NULL) {
        m_versusDropItemContainer = stDataMultiContainer::create(static_cast<stDataContainerData*>(data), Heaps::StageInstance);
        for (u32 i = 0; i < m_versusDropItemContainer->getDataNum(); i++) {
            stVersusDropItemParamCommon* param = ((stVersusDropItemParamCommon*)(m_versusDropItemContainer->getData(i)));
            if (param->unk0 != 0 && param->unk0 <= 0x1F && param->unk2 != 0 && param->unk4 != 0) {
                m_versusDropItemCount++;
            }
        }
        m_versusDropItems = new (Heaps::StageInstance) stVersusDropItemParamCommon*[m_versusDropItemCount];
        for (u32 i = 0, count = 0; i < m_versusDropItemContainer->getDataNum(); i++) {
            stVersusDropItemParamCommon* param = ((stVersusDropItemParamCommon*)(m_versusDropItemContainer->getData(i)));
            if (param->unk0 != 0 && param->unk0 <= 0x1F && param->unk2 != 0 && param->unk4 != 0) {
                m_versusDropItems[count++] = param;
            }
        }
    }
}

void stAdventure2::applyAdventureJumpTable(void* data, int size) {
    gfArchive* archive = new (Heaps::StageInstance) gfArchive();
    archive->setFileImage(data, size, Heaps::StageResource);
    m_jumpTable = NULL;
    m_jumpTableCount = 0;
    u32* table = static_cast<u32*>(archive->getData(Data_Type_Misc, static_cast<u32>(m_advData->m_itemGenKind) >> 24, 0xFFFE));
    if (table != NULL && table[0] == lbl_40_bss_148) {
        u32 offset = table[4];
        u32 count = table[1];
        m_jumpTable = ((u8*)(table)) + offset;
        m_jumpTableCount = count;
    }
    if (archive != NULL) {
        delete archive;
    }
}

int stAdventure2::getNowStepBgmID() {
    return getBgmID(m_advData->m_itemGenKind);
}

int stAdventure2::getBgmID(u32 step) {
    if (m_bgmTable != NULL) {
        for (u32 i = 0; i < m_bgmCount; i++) {
            if (step == m_bgmTable[i].m_stepId) {
                return m_bgmTable[i].m_bgmId;
            }
        }
    }
    return -1;
}

float stAdventure2::getBgmVolume() {
    if (m_bgmTable != NULL) {
        for (u32 i = 0; i < m_bgmCount; i++) {
            if (static_cast<u32>(m_advData->m_itemGenKind) == m_bgmTable[i].m_stepId) {
                return 0.01f * m_bgmTable[i].m_volume;
            }
        }
    }
    return 1.0f;
}

float stAdventure2::getBgmPlayOffsetFrame() {
    if (m_bgmTable != NULL) {
        for (u32 i = 0; i < m_bgmCount; i++) {
            if (static_cast<u32>(m_advData->m_itemGenKind) == m_bgmTable[i].m_stepId) {
                return m_bgmTable[i].m_playOffsetFrame;
            }
        }
    }
    return 0.0f;
}

bool stAdventure2::isNextStepBgmEqualNowStepBgmFromFlag() {
    return m_flag550_6;
}

stDestroyBossParamCommon stAdventure2::getDestroyBossParamCommon(u32 index) {
    stDestroyBossParamCommon defaultParam(60, 60, 5.0f, 180, 240, 120);
    stDestroyBossParamCommon* param = ((stDestroyBossParamCommon*)(m_destroyBossParamContainer->getData(index)));
    return param != NULL ? *param : defaultParam;
}

stVersusDropItemParamCommon stAdventure2::getVersusDropItemParamCommon() {
    stVersusDropItemParamCommon defaultParam;
    if (m_versusDropItems == NULL) {
        return defaultParam;
    }
    if (m_advStageParam == NULL) {
        return defaultParam;
    }
    u8 group = m_advStageParam->m_versusDropItemGroup[GmGetAdventureGameLevel()];
    for (u32 i = 0; i < m_versusDropItemCount; i++) {
        if (group == m_versusDropItems[i]->unk0) {
            stVersusDropItemParamCommon param;
            param = *m_versusDropItems[i];
            // HYPOTHESIS: unk1 marks the default parameters (the constructor sets it), so a found record clears it.
            param.unk1 = 0;
            return param;
        }
    }
    return defaultParam;
}

void stAdventure2::notifyTimmingGameStart() {
    stAdventureInfoEmCorps* corps = stAdventureInfoMediation::getInstance()->getEmCorps();
    corps->init();
    u32 observerNum = ((stTriggerMngObserverView*)(m_triggerMng))->m_observerNum;
    u32 popCount = 0;
    for (u32 i = 0; i < observerNum; i++) {
        popCount += m_triggerMng->getEntryEnemyCountForEmGen(i, GmGetAdventureGameLevel());
    }
    if (m_advData != NULL && m_advData->m_mode == 1) {
        corps->setEmPopCount(static_cast<u8>(popCount));
    }
    if (static_cast<u8>(popCount) == 0 && m_advData != NULL) {
        if (m_advData->m_mode != 1 && m_advData->m_mode != 2 && m_advData->m_mode != 3) {
            g_ftManager->unk6c_80 = false;
        }
    }
}

void stAdventure2::stAdventureEventGetItem(int entryId, itKind kind, int itVariation, int genParamId, int instanceId) {
    // HYPOTHESIS: the trigger record is filled in by the grounds; only its keep kind byte is read here.
    struct {
        u16 m_triggerId;
        u8 m_flags;
        u8 m_keepKind;
    } triggerData;
    triggerData.m_keepKind = stTriggerData::Keep_None;
    u32 groundNum = getGroundNum();
    for (u32 i = 0; i < groundNum; i++) {
        getGround(i)->adventureEventGetItem(genParamId, ((stTriggerData*)(&triggerData)));
    }
    g_stTriggerMng->advEventGetItem(genParamId, &triggerData);
    if (kind == 0x17 || kind == 0x33 || kind == 0xB || kind == 0x46) {
        stAdventure2KeepItemEntry entry;
        entry.m_kind = kind;
        entry.m_variation = itVariation;
        if (triggerData.m_keepKind == stTriggerData::Keep_Global || kind == 0xB) {
            entry.m_keep = true;
        } else {
            entry.m_keep = false;
        }
        fn_8015A434(adKeepManager::getInstance(), &entry);
    }
}

void stAdventure2::notifyScrollLockStart() {
    if (m_versusItemDrop != NULL && m_versusItemDrop->isReady()) {
        m_versusItemDrop->start();
    }
}

void stAdventure2::notifyScrollLockEnd() {
    if (m_versusItemDrop != NULL && m_versusItemDrop->isStarted()) {
        m_versusItemDrop->end();
    }
}

void stAdventure2::updateStagePositions() {
    Stage::updateStagePositions();
    switch (m_unk52C) {
    case 0:
    case 1:
        break;
    case 2:
        Stage::getFighterReStartPos(&m_unk56C, 0);
        break;
    }
}

void stAdventure2::getItemPac(gfArchive** brres, gfArchive** param, itKind itemID, int variantID) {
    *brres = NULL;
    *param = NULL;
    struct ItemPacTable {
        int resId;
        int itemKind;
    };
    ItemPacTable brresTable[6] = {
        { 11, 80 },
        { 12, 71 },
        { 13, 81 },
        { 13, 82 },
        { 14, 72 },
        { 15, 73 },
    };
    ItemPacTable paramTable[7] = {
        { 16, 80 },
        { 17, 71 },
        { 18, 81 },
        { 19, 82 },
        { 20, 72 },
        { 21, 73 },
        { 22, 70 },
    };
    int brresResId = -1;
    for (int i = 0; i < 6; i++) {
        if (itemID == brresTable[i].itemKind) {
            brresResId = brresTable[i].resId;
            break;
        }
    }
    if (brresResId == -1 && itemID != 70) {
        OSReport("\x8c\x9f\x8d\xf5\x91\xce\x8f\xdb\x83\x41\x83\x43\x83\x65\x83\x80\x8e\xed\x95\xca = [%d] \n", itemID);
    }
    int paramResId = -1;
    for (int i = 0; i < 7; i++) {
        if (itemID == paramTable[i].itemKind) {
            paramResId = paramTable[i].resId;
            break;
        }
    }
    if (paramResId == -1) {
        OSReport("\x8c\x9f\x8d\xf5\x91\xce\x8f\xdb\x83\x41\x83\x43\x83\x65\x83\x80\x8e\xed\x95\xca = [%d] \n", itemID);
    }
    gfArchive* brresArc;
    if (itemID == 70) {
        brresArc = m_figureArchives[variantID];
    } else {
        if (m_itemPacArchives[brresResId - 11] != NULL) {
            brresArc = m_itemPacArchives[brresResId - 11];
        } else {
            int size;
            void* data = m_commonFileData->getData(Data_Type_Misc, brresResId, &size, 0xFFFE);
            brresArc = new (Heaps::StageInstance) gfArchive();
            brresArc->setFileImage(data, size, Heaps::StageResource);
            m_itemPacArchives[brresResId - 11] = brresArc;
        }
    }
    gfArchive* paramArc;
    if (m_itemPacArchives[paramResId - 11] != NULL) {
        paramArc = m_itemPacArchives[paramResId - 11];
    } else {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, paramResId, &size, 0xFFFE);
        paramArc = new (Heaps::StageInstance) gfArchive();
        paramArc->setFileImage(data, size, Heaps::StageResource);
        m_itemPacArchives[paramResId - 11] = paramArc;
    }
    *brres = brresArc;
    *param = paramArc;
}

void stAdventure2::getItemPacEnemyFigure(gfArchive** archive) {
    if (m_itemPacArchives[12] == NULL) {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, 23, &size, 0xFFFE);
        *archive = new (Heaps::StageInstance) gfArchive();
        (*archive)->setFileImage(data, size, Heaps::StageResource);
        m_itemPacArchives[12] = *archive;
    } else {
        *archive = m_itemPacArchives[12];
    }
}

void stAdventure2::getItemGenPac(gfArchive** archive) {
    *archive = &m_itemSheetArchive;
}

void stAdventure2::getEnemyPac(gfArchive** brres, gfArchive** param, gfArchive** enmCommon, gfArchive** primFaceBrres, EnemyKind enemyKind) {
    *brres = NULL;
    *param = NULL;
    *enmCommon = NULL;
    *primFaceBrres = NULL;
    int baseIdx = enemyKind * 2;
    int brresIdx = baseIdx + 1;
    gfArchive* brresArc = m_enemyArchives[brresIdx];
    if (brresArc == NULL) {
        int size;
        void* data;
        if (isCommonEnemyPac(enemyKind)) {
            data = m_commonFileData->getData(Data_Type_Misc, brresIdx, &size, 0xFFFE);
        } else {
            data = m_secondaryFileData->getData(Data_Type_Misc, brresIdx, &size, 0xFFFE);
        }
        brresArc = new (Heaps::StageInstance) gfArchive();
        brresArc->setFileImage(data, size, Heaps::StageResource);
        m_enemyArchives[brresIdx] = brresArc;
    }
    gfArchive* paramArc = m_enemyArchives[baseIdx];
    if (paramArc == NULL) {
        int size;
        void* data;
        if (isCommonEnemyPac(enemyKind)) {
            data = m_commonFileData->getData(Data_Type_Misc, baseIdx, &size, 0xFFFE);
        } else {
            data = m_secondaryFileData->getData(Data_Type_Misc, baseIdx, &size, 0xFFFE);
        }
        paramArc = new (Heaps::StageInstance) gfArchive();
        paramArc->setFileImage(data, size, Heaps::StageResource);
        m_enemyArchives[baseIdx] = paramArc;
    }
    if (m_enmCommonArchive == NULL) {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, 300, &size, 0xFFFE);
        m_enmCommonArchive = new (Heaps::StageInstance) gfArchive();
        m_enmCommonArchive->setFileImage(data, size, Heaps::StageResource);
    }
    *enmCommon = m_enmCommonArchive;
    if (isCommonEnemyPac(enemyKind)) {
        int faceId = (m_advData->unk618 + 19) % 20 + 200;
        if (m_primFaceArchive == NULL) {
            int size;
            void* data = m_commonFileData->getData(Data_Type_Misc, faceId, &size, 0xFFFE);
            m_primFaceArchive = new (Heaps::StageInstance) gfArchive();
            m_primFaceArchive->setFileImage(data, size, Heaps::StageResource);
        }
        *primFaceBrres = m_primFaceArchive;
    }
    *brres = brresArc;
    *param = paramArc;
}

void stAdventure2::getAdvRadarData(gfArchive** out1, gfArchive** out2) {
    *out1 = NULL;
    *out2 = NULL;
    int size1;
    *out1 = static_cast<gfArchive*>(m_commonFileData->getData(Data_Type_Misc, 7, &size1, 0xFFFE));
    int size2;
    *out2 = static_cast<gfArchive*>(m_commonFileData->getData(Data_Type_Model, 0, &size2, 0xFFFE));
}

void stAdventure2::setStageOutEffectInit(int flag) {
    g_GameGlobal->m_advData->m_flags.m_unk5 = 1;
    if (static_cast<u32>(flag) == 1) {
        g_ftManager->m_isHomerun = true;
    }
    g_ftManager->unk6c_80 = false;
    if (g_IfAdvMngr != NULL) {
        for (int i = 0; i < 4; i++) {
            if (g_IfAdvMngr->m_players[i] != NULL) {
                fn_800E5174(g_IfAdvMngr->m_players[i], 0);
            }
        }
    }
    if (g_IfMngr != NULL) {
        for (int i = 0; i < 4; i++) {
            if (g_IfMngr->m_ifPlayers[i] != NULL) {
                fn_800E5174(g_IfMngr->m_ifPlayers[g_IfMngr->unk68[i]], 0);
            }
        }
    }
    Stage::setStageOutEffectInit(1);
}

void stAdventure2::setStageInEffectInit() {
    g_GameGlobal->m_advData->m_flags.m_unk5 = 0;
    g_ftManager->m_isHomerun = false;
    g_ftManager->unk6c_80 = true;
    Stage::setStageInEffectInit();
}

bool stAdventure2::initializeFighterAttackRatio(int playerNo, float ratio) {
    gmGlobalModeMelee* melee = g_GameGlobal->getGlobalVsMeleeCondition();
    int entryId = g_ftManager->getEntryId(playerNo);
    bool ret = false;
    if (g_ftManager->isValidEntryId(entryId) == true) {
        gmPlayerInitData* player = &melee->m_playersInitData[playerNo];
        ftOwner* owner = g_ftManager->getOwner(entryId);
        if (0.0f != player->m_attackRatio) {
            owner->getAttackRatio(player->m_attackRatio * ratio);
        } else {
            owner->getAttackRatio(ratio);
        }
        ret = true;
    }
    return ret;
}

void stAdventure2::startFighterEvent() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (m_advData->unk606_7) {
        return;
    }
    if (!(melee->m_playersInitData[1].m_state == 3 || melee->m_playersInitData[1].m_state == 0)) {
        return;
    }
    if (!isBossBattleMode() && !isSimpleBossBattleMode()) {
        GameGlobal* global = g_GameGlobal;
        gmAdvData* adv = global->m_advData;
        gmAdvData::CharList list = adv->m_charList;
        list.m_index = list.m_index >= list.m_num ? 0 : list.m_index;
        if (adv->unk606_7) {
            if (getCharKindSlot(list.m_kinds[list.m_index]) == 0x23) {
                u8 next = list.m_index + 1;
                list.m_index = next >= list.m_num ? 0 : next;
            }
        }
        u8 kind = list.m_kinds[list.m_index++];
        gmPlayerInitData& player = global->m_modeMelee->m_playersInitData[1];
        if (player.m_characterKind != kind || player.m_state != 0) {
            player.m_characterKind = kind;
            player.m_state = 0;
        }
    }
}

void stAdventure2::renderOpa() {
    gfTask::renderOpa();
}

bool stAdventure2::isBamperVector() {
    return true;
}

bool stAdventure2::isAdventureStage() {
    return true;
}

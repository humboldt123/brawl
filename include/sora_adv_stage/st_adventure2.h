#pragma once

// Minimal view of the Subspace Emissary stage class (sora_adv_stage's stAdventure2). Only what the gimmick units need;
// the full class is not reconstructed yet. HYPOTHESIS: the member names.

#ifdef ST_ADVENTURE2_IMPL

#include <StaticAssert.h>
#include <cm/cm_subject.h>
#include <gm/gm_global_record.h>
#include <gr/gr_path.h>
#include <it/it_gen_archive.h>
#include <st/st_class_info.h>
#include <st/st_common_gimmick.h>
#include <st/st_data_container.h>
#include <types.h>

class grAdventureRebirthPos;
class grGimmickMotionPath;
class stAdventureVersusItemDrop;
class gfAreaRectangle;
class stAdventureMenuSavepoint;
struct grAdventureChangeCameraPathData;
struct grGimmickAdventureLadderData;
struct grGimmickCameraScroll;
struct grAdventureTruckReactorData;
struct grAdventureItemReactorData;
struct grGimmickFrameTriggerData2;
struct grGimmickCatapultData;
struct grGimmickEffectData;
struct grGimmickQuakeData;
struct grAdventureSimpleStepJump;
struct stVersusDropItemParamCommon;
struct grAdventureFighterData;

// HYPOTHESIS: BGM table entry read by getBgmID / getBgmVolume / getBgmPlayOffsetFrame.
struct stAdventure2BgmEntry {
    u32 m_stepId;
    int m_bgmId;
    u32 m_volume;
    float m_playOffsetFrame;
};
static_assert(sizeof(stAdventure2BgmEntry) == 0x10, "Class is wrong size!");

// HYPOTHESIS: parameter block at stAdventure2 + 0x1C0.
struct stAdventure2TargetWeightData {
    u8 _0[0x8];
    float m_weights[6];                // 0x8
    float m_blownCorrectDamage;        // 0x20 cmAdventureController::setBlownCorrectDamage
    float m_24;                        // 0x24
    u8 m_28;                           // 0x28
    u8 _29[3];
    u16 m_2C;                          // 0x2C
    u16 m_2E;                          // 0x2E
    float m_rateOfFlyTimeToDamage;     // 0x30 cmAdventureController::setRateOfFlyTimeToDamage
};

struct stAdventure2StageParam {
    // HYPOTHESIS: camera parameters read by changeCamearaAdventureMode (0x4-0x18) and changeAdvCamearaMeleeMode
    // (0x1C-0x20); copied into cmAdventureController::_DC, its zoom (fn_800A5990) and _E8-_F4.
    u8 _0[0x4];
    float m_advCameraDC;         // 0x4
    float m_advCameraZoom;       // 0x8
    Rect2D m_advCameraRect;      // 0xC
    float m_meleeCameraDC;       // 0x1C
    float m_meleeCameraZoom;     // 0x20
    u8 _24[0x10];
    // HYPOTHESIS: the pause camera (setPauseCameraParam): angle and zooms, the rotation limits and the last block.
    float m_pausedAngle;         // 0x34
    float m_pausedZoomIn;        // 0x38
    float m_pausedZoomDefault;   // 0x3C
    float m_pausedZoomOut;       // 0x40
    float m_pausedRotYMin;       // 0x44
    float m_pausedRotYMax;       // 0x48
    float m_pausedRotXMin;       // 0x4C
    float m_pausedRotXMax;       // 0x50
    float m_paused60[4];         // 0x54: copied to cmStageParamPaused::_60
    // HYPOTHESIS: the stage camera (initCameraParam); the two angles are in degrees.
    float m_cameraAngle48;       // 0x64: becomes cmStageParam::m_48
    float m_verticalRotationFactor;   // 0x68
    float m_horizontalRotationFactor; // 0x6C
    float m_cameraAngle2C;       // 0x70: becomes cmStageParam::m_fighterBubbleBufferMultiplier
    float m_minZ;                // 0x74
    float m_maxZ;                // 0x78
    float m_pokeTrainerPosZ;       // 0x7C
    u8 m_gimmickDamageScale[15];   // 0x80
    u8 m_attackRate[15];           // 0x8F per difficulty level, handed to loadStageAttackData
    u8 m_enemyCreatorScale[15];    // 0x9E
    u8 _AD[0x33];
    u8 m_versusDropItemGroup[15];  // 0xE0
    u8 _EF[1];
    u32 m_timeLimitSeconds;        // 0xF0 HYPOTHESIS: seconds, scaled by 60 into gmAdvData::unk61C
};

// HYPOTHESIS: gimmick data records passed to stActTriggerCreteGimmick callbacks.
struct grAdvRebirthPosData {
    float m_pos[2];
    float m_topLeft[2];
    float m_bottomRight[2];
};
static_assert(sizeof(grAdvRebirthPosData) == 0x18, "Class is wrong size!");

struct grAdventureChangeCameraPathData {
    u8 m_pathIndex;
    u8 _1[3];
    // BYTES: kept as plain fields: an stTriggerData member changes the record's implicit copy in
    // createGimmickChangeCameraPath (2-byte aligned lhz/sth copy in the original).
    u16 m_triggerId; // 0x4
    u8 m_triggerFlag;
    u8 m_triggerKeep;
};
static_assert(sizeof(grAdventureChangeCameraPathData) == 8, "Class is wrong size!");

struct grGimmickNodeVisibilityData {
    u8 m_mdlIndex;      // 0x0
    u8 m_isVisible;     // 0x1
    u8 _2[2];
    char m_nodeName[0x20]; // 0x4
    SndID m_sndId;      // 0x24
    EfID m_efId;        // 0x28
    // BYTES: kept as plain fields: an stTriggerData member makes the record's implicit copy (stActTriggerCreteGimmick)
    // member-wise instead of the original's word copy.
    u16 m_triggerId;    // 0x2C
    u8 m_triggerFlag;   // 0x2E
    u8 m_keepKindByte;  // 0x2F
};
static_assert(sizeof(grGimmickNodeVisibilityData) == 0x30, "Class is wrong size!");

class stAdventure2 : public stCommonGimmick {
public:
    grFixedPathCollection* m_cameraPath;     // 0x1B4
    bool m_unk1B8;                           // 0x1B8
    u8 _1B9[3];
    stDataMultiContainer* m_advStageParamContainer; // 0x1BC
    stAdventure2StageParam* m_advStageParam; // 0x1C0
    stDataMultiContainer* m_targetWeightContainer; // 0x1C4 HYPOTHESIS: holds m_targetWeightData (clearHeap frees both together)
    // HYPOTHESIS: a record whose float table at +8 goes to cmAdventureController::setTargetWeightTable.
    stAdventure2TargetWeightData* m_targetWeightData; // 0x1C8
    stDataContainer* m_bgmContainer;         // 0x1CC an stDataSimpleContainer; HYPOTHESIS: holds m_bgmTable (clearHeap frees both together)
    stAdventure2BgmEntry* m_bgmTable;        // 0x1D0
    u32 m_bgmCount;                          // 0x1D4
    stDataContainer* m_destroyBossParamContainer; // 0x1D8
    void* m_destroyBossParams;               // 0x1DC HYPOTHESIS: cleared with m_destroyBossParamContainer
    u32 m_destroyBossParamCount;             // 0x1E0
    stDataMultiContainer* m_versusDropItemContainer; // 0x1E4
    stVersusDropItemParamCommon** m_versusDropItems; // 0x1E8
    u32 m_versusDropItemCount;               // 0x1EC
    // Indexed by resource id - 11; clearHeap frees all 13. Index 12 is the enemy figure pack (getItemPacEnemyFigure).
    gfArchive* m_itemPacArchives[13];        // 0x1F0
    gfArchive* m_figureArchives[25];         // 0x224
    gfArchive* m_enemyArchives[162];         // 0x288
    gfArchive* m_enmCommonArchive;           // 0x510
    gfArchive* m_primFaceArchive;            // 0x514
    stAdventureVersusItemDrop* m_versusItemDrop; // 0x518
    void* m_jumpTable;                       // 0x51C
    u32 m_jumpTableCount;                    // 0x520
    gmAdvData* m_advData;                    // 0x524
    u32 m_stepId;                            // 0x528
    s32 m_unk52C;                            // 0x52C
    char m_startPosNodeName[0x20];           // 0x530
    // 0x550
    bool m_flag550_0 : 1;
    bool m_flag550_1 : 1;
    bool m_flag550_2 : 1;
    bool m_flag550_3 : 1;
    bool m_flag550_4 : 1;
    bool m_flag550_5 : 1;
    bool m_flag550_6 : 1;
    bool m_flag550_7 : 1;
    bool m_isPlayerCameraSet;                // 0x551 HYPOTHESIS: set by processAnim once player 0's fighter is placed
    u8 _552[2];
    // 0x554, five rows of four floats indexed by background layer: x scale, y scale, x/y/z offset
    const float* m_backGroundParams;         // 0x554
    stDataMultiContainer* m_enemyCreatorContainer; // 0x558
    int m_sndGroupId;                        // 0x55C HYPOTHESIS: a sound group freed by clearHeap (-1: none)
    Vec3f m_rebirthPos;                      // 0x560
    Vec3f m_unk56C;                          // 0x56C
    grAdventureRebirthPos* m_rebirthPosGimmick; // 0x578
    // HYPOTHESIS: a gfArea subclass without its own destructor (clearHeap runs ~gfArea, then operator delete); the
    // rectangle is a guess.
    gfAreaRectangle* m_area;                 // 0x57C
    int m_pokeTrainerPointNum;               // 0x580
    Vec2f* m_pokeTrainerPointData;           // 0x584
    itGenSheetKind m_itemGenSheetKind;       // 0x588
    u8 m_unk590;                             // 0x590 HYPOTHESIS: set to 2 by the constructor
    u8 _591[0x3];
    union {
        u32 m_preloadItemFlags;              // 0x594
        struct {
            u32 m_preloadItemFlag0 : 1;
            u32 m_preloadItemFlag1 : 1;
            u32 m_preloadItemFlagRest : 30;
        };
    };
    stAdventureMenuSavepoint* m_savepointMenu; // 0x598 HYPOTHESIS: created by the first save point gimmick
    u8 _59C[0xC];
    cmSubject m_cameraSubject;               // 0x5A8
    u8 _padEnd[0x630 - 0x5A8 - sizeof(cmSubject)];

    static stAdventure2* create();
    stAdventure2();
    virtual bool loading();
    virtual ~stAdventure2();

    virtual void processAnim();
    virtual void processFixCamera();
    virtual void processEnd();
    virtual void renderOpa();

    virtual void createObj();
    virtual int getPokeTrainerPointNum();
    virtual void getPokeTrainerPointData(Vec2f* pos, int index);
    virtual float getPokeTrainerPositionZ();
    virtual bool isAdventureStage();
    virtual void getItemPac(gfArchive** brres, gfArchive** param, itKind itemID, int variantID);
    virtual void getItemGenPac(gfArchive** archive);
    virtual void getItemPacEnemyFigure(gfArchive** archive);
    virtual void getEnemyPac(gfArchive** brres, gfArchive** param, gfArchive** enmCommon, gfArchive** primFaceBrres, EnemyKind enemyKind);
    virtual void getAdvRadarData(gfArchive** out1, gfArchive** out2);
    virtual void updateStagePositions();
    virtual Rect2D* getAIRange();
    virtual void initCameraParam();
    virtual void startLoadLocalData();
    virtual bool isLoadLocalData();
    virtual int entryLocalData();
    virtual void removeLocalData();
    virtual void appearanceFighterLocal();
    virtual void getFighterStartPos(Vec3f* startPos, int fighterIndex);
    virtual void getFighterReStartPos(Vec3f* startPos, int fighterIndex);
    virtual float getFighterDeadEffectSizeRate();
    virtual float getEnemyDeadEffectSizeRate();
    virtual int getBgmID(u32 step);
    virtual int getNowStepBgmID();
    virtual float getBgmVolume();
    virtual float getBgmPlayOffsetFrame();
    virtual bool isNextStepBgmEqualNowStepBgmFromFlag();
    virtual void notifyTimmingGameStart();
    virtual bool isCameraLocked();
    virtual bool isBossBattleMode();
    virtual bool isSimpleBossBattleMode();
    virtual bool isBamperVector();
    virtual stDestroyBossParamCommon getDestroyBossParamCommon(u32);
    virtual void stAdventureEventGetItem(int entryId, itKind kind, int itVariation, int genParamId, int instanceId);
    virtual void setStageOutEffectInit(int flag);
    virtual void setStageInEffectInit();
    virtual bool helperStarWarp(bool force = false);
    virtual bool initializeFighterAttackRatio(int playerNo, float ratio);
    virtual void startFighterEvent();
    virtual stVersusDropItemParamCommon getVersusDropItemParamCommon();

    void changeStep();
    void initAdventureStageParam(gfArchive* archive);
    void requestStepJump(u32 jumpData);
    void createPokeTrainerRebirthList(stDataMultiContainer* container);
    void getScrollLockPoketrainerPos(Vec3f* outPos, int index);
    Ground* createGimmickNodeVisibility(grGimmickNodeVisibilityData* data);
    void setGimmickNodeVisibilityEffect(grGimmickNodeVisibilityData& data);
    bool setGimmickNodeVisibility(grGimmickNodeVisibilityData& data, Vec3f* outPos) __attribute__((never_inline));
    void changeGimmickCameraPath(grAdventureChangeCameraPathData& data);
    void setRebirthPos(const grAdvRebirthPosData& data);
    void createRebirthPosSetArea();
    void setRebirthPosForForceScroll(Vec3f* pos);
    void changeCamearaMeleeMode(u32 index);
    void changeAdvCamearaMeleeMode(u32 index);
    void changeCamearaAdventureMode();
    // MATCH-ONLY: the game calls this out of line from entryLocalData and appearanceFighterLocal; the draft would be
    // auto-inlined there.
    void resetCameraTarget() __attribute__((never_inline));
    void changeCameraForceTargetMode(bool unk);
    void setCameraAdvCameraTarget(Vec3f* pos);
    void setDemoCameraParam(Vec3f* pos, Vec3f* target);
    void setCameraAdvCameraOffset(Vec2f* offset);
    void stopCameraAdvCameraOffset();
    void setFighterPos(int player, Vec3f* pos);
    void setFighterStartDamage(int player);
    bool getFighterPos(int playerNo, Vec3f* outPos);
    void createItem(itGenId genId, Vec3f* pos);
    void notifyEnemyEventOnHit(int createId, u32 taskId, u32 damage, gfTask::Category category);
    void notifyEnemyEventCreateForLeftWnBossPackn(u32 createId);
    void notifyEnemyEventCreateForRightWnBossPackn(u32 createId);
    int getAttackFighterNo(u32 taskId);
    void notifyEntryDoor();
    void initForGameMode();
    void initializeAdventure();
    int findFighterFromGimmickData(grAdventureFighterData* data, u32 index);
    void initStagePositionData();
    void entryGimmick();
    void setPauseCameraParam();
    // HYPOTHESIS: the position type (it is handed to cmAdventureController's target warp).
    void setCameraCompulsorilyModed(Vec2f* pos);
    // HYPOTHESIS: parameter types from the warp zone caller (destination node name, second player warped too).
    void setFighterWarp(const char* nodeName, bool isSecondWarped);
    // HYPOTHESIS: the flag keeps the enemy, item and figure managers (they are torn down when it is false).
    void clearHeap(bool keepManagers);
    void setGimmick(stDataMultiContainer* container);
    void initAdventureDropItemParameterCommon(gfArchive* archive);
    // MATCH-ONLY: initializeAdventure calls it out of line; our copy would be auto-inlined there.
    void applyAdventureJumpTable(void* data, int size) __attribute__((never_inline));
    void unResistCameraSubjectOnPositionCenter();
    void notifyScrollLockStart();
    void notifyScrollLockEnd();

    grGimmickMotionPath* createGimmickCameraScroll(grGimmickCameraScroll* data);

    template <class T, void (*Fn)(stAdventure2*, T*)>
    void createGimmickFunc(u32 resId, stDataMultiContainer* container);

    static stClassInfoImpl<Stages::Adventure, stAdventure2> bss_loc_14;
};
static_assert(sizeof(stAdventure2) == 0x630, "Class is wrong size!");

ST_CLASS_INFO

#else

#include <it/it_gen_archive.h>
#include <st/stage.h>
#include <types.h>

class stAdventure2 : public Stage {
    u8 m_unreconstructed[0x554 - sizeof(Stage)];

public:
    // HYPOTHESIS: the request carries an unsigned jump-table key.
    void requestStepJump(u32 jumpData);
    void notifyEntryDoor();
    bool getFighterPos(int playerNo, Vec3f* outPos);
    // 0x554, five rows of four floats indexed by background layer: x scale, y scale, x/y/z offset
    // (grAdventureBackGround::setBackGround).
    const float* m_backGroundParams;

    void stopCameraAdvCameraOffset();
    void setFighterPos(int player, Vec3f* pos);
    void setFighterStartDamage(int player);
    // HYPOTHESIS: the camera offset argument contains two floats.
    void setCameraAdvCameraOffset(Vec2f* offset);
    void notifyEnemyEventOnHit(int createId, u32 taskId, u32 damage, gfTask::Category category);
    void notifyEnemyEventCreateForLeftWnBossPackn(u32 createId);
    void notifyEnemyEventCreateForRightWnBossPackn(u32 createId);
    void changeCameraForceTargetMode(bool unk);
    void setCameraAdvCameraTarget(Vec3f* pos);
    void setDemoCameraParam(Vec3f* pos, Vec3f* target);
    void createItem(itGenId genId, Vec3f* pos);
    void setFighterWarp(const char* nodeName, bool isSecondWarped);
};

#endif

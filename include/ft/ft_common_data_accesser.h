// Local BrawlHeaders shadow: expose the Final Smash resource identifier and extend parameters.
#pragma once

#include <StaticAssert.h>
#include <ft/ft_entry.h>
#include <it/it_create.h>
#include <so/so_common_data_accesser.h>
#include <types.h>

// HYPOTHESIS: per-fighter item preload table at ftData + 0x60
struct ftDataItemList {
    itKind* m_items;
    int m_count;
};

// One (action id, command list) pair; the table ends at the first negative id (see soAnimCmdControlUnitBuilderDisguise::setupDisguiseList).
struct soAnimCmdDisguiseList {
    s32 actionId;
    void* commandList;
};

struct ftData {
    ftMotionData* motionData;
    ftVisibilityData* visibilityData;
    struct ftParam* params[2]; // the attributes, one block per parameter variation
    struct ftParamEtc* paramEtc;
    ftStatusData* statusData;
    void* uniqStatusData; // 0x18: character-specific soStatusData table, UniqueStatusCount entries
#ifdef FT_FIGHTER_FIELDS
    u8 unk1C[4]; // HYPOTHESIS: possibly the unknown-7 table pointer (0x1C in the moveset header order)
    soSet<void*>* unk20; // HYPOTHESIS: anim-cmd tables that Fighter::postInitialize runs once
#else
    u8 unk1C[8]; // HYPOTHESIS: possibly the unknown-7 table and the action interrupt table pointers (0x1C/0x20 in the moveset header order)
#endif
    void* uniqActionEntryScripts; // 0x24: per-status entry anim-cmd table that follows the common one
    void* uniqActionExitScripts; // 0x28: per-status exit anim-cmd table that follows the common one
    ftPreCheckAnimCmdData* preCheckAnimCmdData;
    void* subactionMainScripts;  // 0x30: anim-cmd threads 1 and 5 (see ftFighterBuildData::getAnimCmdData)
    void* subactionGfxScripts;   // 0x34: threads 2 and 6
    void* subactionSfxScripts;   // 0x38: threads 3 and 7
    void* subactionOtherScripts; // 0x3C: threads 4 and 8
#ifdef FT_FIGHTER_FIELDS
    void* unk40; // HYPOTHESIS: virtual node data (passed to soModelModule::initVirtualNode)
    void* unk44; // HYPOTHESIS: virtual node data of the hit collisions
    void* unk48; // HYPOTHESIS: model extra data passed to soModelModule::constructInstance
    struct {
        int itemHoldNodeSets[4]; // HYPOTHESIS: node sets indexed by item hold kind, used by Fighter::attachItemHoldAnim.
        int unk10; // HYPOTHESIS: number of partial cancel nodes
        int* unk14; // HYPOTHESIS: partial cancel nodes (Fighter::postInitialize)
    }* unk4C;
#else
    u8 unk40[0x10]; // HYPOTHESIS: possibly two bone-float tables and two bone-reference tables (0x40..0x4C in the moveset header order)
#endif
    soAnimCmdDisguiseList* entryActionOverrides; // 0x50: per-action replacement entry scripts
    soAnimCmdDisguiseList* exitActionOverrides;  // 0x54: per-action replacement exit scripts
    union {
        u8 unk58[0x24]; // HYPOTHESIS: possibly unknown-22, bone floats 3, unknown-24, static articles, entry article, two unknowns and two flag words (0x58..0x78 in the moveset header order)
        struct {
            u8 unk58_pad[0x8];
            ftDataItemList* unk60; // HYPOTHESIS: fighter item preload list
#ifdef FT_KIRBY_ARTICLE_POOLS
            struct wnSimpleData** unk64;
            struct wnSimpleData* unk68; // HYPOTHESIS: entrance article data.
#endif
        };
#ifdef FT_FIGHTER_FIELDS
        struct {
            // HYPOTHESIS: transition terms that Fighter::postInitialize clears, and the anim-cmd table it runs after that.
            struct {
                int* unk0;
                int unk4;
                void* unk8;
            }* unk58_ft;
            void* unk5C; // HYPOTHESIS: virtual node data of the third set (optional)
            u8 unk60_ft[0xC];
            void* unk6C; // HYPOTHESIS: physics module setup data
            void* unk70; // HYPOTHESIS: physics module setup data
            u32 unk74;   // HYPOTHESIS: model constructInstance flags
            int unk78;   // HYPOTHESIS: shared anim object kind
        };
#endif
    };
    void* extendParam[6]; // HYPOTHESIS: as many as the fighter has (Kirby reads up to number 61)
#ifdef FT_DATA_SIMPLE_ARTICLE_DATA
    u8 unk94[0x34];
    // HYPOTHESIS: the fighter's simple-article data (ftSnake::activeArticle12 passes it to the copy-ability process).
    const struct wnSimpleData* simpleArticleData; // 0xC8
#endif
#ifdef FT_DATA_PARTNER_DATA
    u8 unk94[0x10];
    // HYPOTHESIS: the Ice Climbers' second fighter (Nana) data: its sound id block (a soSoundModule::SoundIdData) and its jostle data.
    u8 partnerSoundIdData[0x1C]; // 0xA4
    void* partnerJostleData; // 0xC0
#endif
#ifdef FT_KIRBY_ARTICLE_POOLS
    u8 unk94_kirby[0xB8]; // 0x94..0x14C
    // HYPOTHESIS: copy-kind integer parameter table read by Kirby's simple article 10 activator.
    const s32* unk14C;
#endif
};


// The fighter attribute block (an array of 4-byte entries, 0x2E4 bytes in the moveset file). modelScale lines up with the
// attribute list's size entry, and 0x1FC..0x208 are the camera extents read by ftManager::getCameraRange.
struct ftParam {
    u8 unk0[0x60]; // HYPOTHESIS: possibly the walk, dash, run, jump, air-drift and gravity attributes plus weight at 0xB0
    s32 unk60; // HYPOTHESIS: number of jumps (aiStat::update subtracts the jumps used)
    u8 unk64[0x4C];
    float weight; // 0xB0: Fighter::notifyEventLink scales the speed of a throw motion by it
    float modelScale;
    u8 unkB8[0xEC]; // HYPOTHESIS: possibly shield size at 0xC4, edge jump speed at 0xF8/0xFC, item throw strength at 0x118, landing lag at 0x13C..0x150, wall jump speed at 0x164/0x168
    float unk1A4; // read by the Kirby and Dedede star missile activators (star scale)
    s32 unk1A8;
    u8 unk1AC[0x88];
    s32 noDiscretionFinalCount; // returned by ftExternalValueAccesser::getNoDiscretionFinalCount
    u8 unk238[0x60];
    float slopeAngleLimit;
    u8 unk29C[0x48]; // tail of the 0x2E4-byte fighter attribute block (the star missile activators copy it whole)
};

// HYPOTHESIS: per-fighter extra parameters; unk3C points at floats used by the squat walk (status 0x13 / 0x14 speed limits).
struct ftParamEtc {
    u8 unk00[0x3C];
    float* unk3C;
    u8 unk40[0x8];
    // The hit target table of the fighter (ftExternalValueAccesser::getHitTarget reads it).
    struct HitTargets {
        int* m_data;
        int m_count;
    }* m_hitTargets; // 0x48
};

struct ftKindData {
    ftData* data;
    ftParam** params;
    ftParamEtc* ParamEtc;
};

struct ftCancelData;

struct ftDataCommon {
    soCommonParam* soCommonParams[2];
    ftCommonParam* ftCommonParams[2];
    void* commonActionEntryScripts;
    void* commonActionExitScripts;
    void* flashOverlayScripts;
    ftShakeData* shakeData;
    u8 unk20[0x8];
    ftJostleData* jostleData;
    ftCancelData* cancelData; // read by ftCancelModuleImpl
    // HYPOTHESIS: size-customize scaling exponents read by ftUtil::getReactionMul for param customizes 0 and 1.
    float* sizeCustomizeScale[2];
    union {
        u8 unk38[0x10];
        struct {
            float* rabbitCapScale; // HYPOTHESIS: per-attribute multipliers of the rabbit cap customize
            float* metalScale; // HYPOTHESIS: per-attribute multipliers of the metal customize
            u8 unk40[4];
            // 0x44: read by ftLogPatternModule: entry 0 is the bonus of a fresh attack, entry i + 1 the penalty of queue slot i.
            float* patternMuls;
        };
    };
#ifdef FT_FIGHTER_FIELDS
    const GXColor* subColors; // HYPOTHESIS: indexed by ftOwner::getFighterSubColor
#else
    GXColor subColors;
#endif
    ftEffectCommonData* effectCommonData;
    ftEffectScreenData* effectScreenData;
    ftIkData* ikData;
#ifdef FT_FIGHTER_FIELDS
    // HYPOTHESIS: throw-item effect entry and table read by Fighter::notifyThrowItem.
    struct ThrowEffectEntry {
        EfID ef1;
        float yRot;
        EfID ef2;
    };
    struct ThrowEffectTable {
        ThrowEffectEntry* entries;
        s32 count;
    };
    ThrowEffectTable* throwEffectTable;
#endif
};
#ifndef FT_FIGHTER_FIELDS
static_assert(sizeof(ftDataCommon) == 0x58, "Class is wrong size!");
#endif

struct ftCommonData {
    ftDataCommon* dataCommon;
    ftCommonParam** commonParams;
    ftCommonParamFloat commonFloatParams[2];
    ftCommonParamInt commonIntParams[2];
    ftCommonParamIndefinite commonIndefiniteParams[2];

    void setup();
};

struct wnSimpleData;
struct wnGameWatchNormalWeaponData;
struct wnDummyFighterData;
struct wnKirbyPikminData;
struct wnMarioPumpWaterData;
struct wnPokeFushigisouSeedData;
struct wnPokeZenigameWaterData;
struct ftLucarioAuraBallParam;
struct wnLinkBowData;
struct wnLinkBowArrowData;
struct wnToonLinkBowData;
struct wnToonLinkBoomerangData;
struct wnToonLinkHookShotData;
struct wnToonLinkBowArrowData;
struct wnYoshiTamagoData;
struct wnSheikNeedleData;
struct wnFoxLandMasterShellData;
struct wnSnakeMineData;
struct wnSnakeTrenchMortarData;
struct wnSnakeRpg7Data;
struct wnSnakeCypherData;
struct wnSnakeC4Data;
struct wnSnakeC4SwitchData;
struct wnSnakeNikitaData;
struct wnSnakeLadderData;
struct wnSnakeRgb6Data;
struct wnSnakeRgb6SightData;
struct wnSnakeRgb6ClipData;
struct wnSnakeRgb6BulletData;
struct wnPikachuCloudData;
struct wnPikachuVortexData;
struct wnPokeLizardonRockData;
struct wnPokeLizardonRockStoneData;
struct wnZeldaDeinData;
struct wnZeldaDeinSData;
struct wnZeldaLightingBowData;
struct wnZeldaLightingBowArrowData;
struct wnFoxIllusionData;
struct wnFalcoIllusionData;
struct wnWolfIllusionData;
struct wnDededeStarData;
struct wnDededeJethammerData;
struct wnDededeWaddledooBeamData;
struct wnDededeFollowerData;
struct wnDiddyBarrelData;
struct wnDiddyPeanutsData;
struct wnDiddyExplosionData;
struct wnIkeSwordData;
struct wnPikminPikminData;
struct wnPikminDolfinData;
struct wnPikminChainData;
struct wnSZerosuitParalyzerData;
struct wnSZerosuitWhipData;
struct wnSZerosuitArmorData;
struct wnSamusBombData;
struct wnSamusMissileData;
struct wnSamusSuperMissileData;
struct wnSamusLaserData;
struct wnSamusLaser2Data;
struct wnSamusGunData;
struct wnLucarioQigongData;
struct wnLucarioAuraBallData;
struct wnDonkeyBarrelCongaData;
struct wnDonkeySoundEffectData;
struct wnGameWatchRescueData;
struct wnGameWatchParachuteData;
struct wnGameWatchPanelData;
struct wnGameWatchOilData;
struct wnGameWatchOctopusData;
struct wnCaptainBlueFalconData;
struct wnGanonBeastData;
struct wnKoopaBreathData;
struct wnCaptainFinalBgData;

// HYPOTHESIS: leading flag word of a common fighter status's data (the bit with mask 0x8 marks statuses that cannot be trodden on).
struct ftStatusFlagData {
#ifdef FT_FIGHTER_FIELDS
    u32 unk0_0 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus initializes attacker clearFrame when set
    u32 unk0_1 : 2; // HYPOTHESIS: Fighter::isTreadPassive rejects status when == 2
    u32 : 1;
    u32 unk0_4 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus passes !unk0_4 to setCheckCatch
    u32 unk0_5 : 1; // HYPOTHESIS: in these statuses Fighter::processUpdate sets the ground passable-check from the stick
    u32 : 20;
    u32 unk0_26 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus resets physics when clear
    u32 : 1;
    u32 noTread : 1;
    u32 unk0_29 : 1; // HYPOTHESIS: Fighter::dropItemCheck never drops the held item in these statuses
    u32 unk0_30 : 1; // HYPOTHESIS: Fighter::isEnableWarp rejects status when set
    u32 : 1;
    u32 unk4_0 : 1; // HYPOTHESIS: Fighter::isHeartSwapEnableCondition rejects status when set
    u32 unk4_1 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sets work flag 0x12000032
    u32 unk4_2 : 1; // HYPOTHESIS: Fighter::setSuperStar rejects status when set
    u32 unk4_3 : 1; // HYPOTHESIS: ftAreaGimmickTermSpring::isTerm never ends the spring in these statuses
    u32 : 1;
    u32 unk4_5 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sets work flag 0x12000031
    u32 unk4_6 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sets work flag 0x12000030
    u32 unk4_7 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus applies stick-LR posture update
    u32 unk4_8 : 1; // HYPOTHESIS: in these statuses Fighter::processUpdate skips the shield regeneration
    u32 : 1;
    u32 unk4_10 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus skips cursor/nameCursor update when set
    u32 unk4_11 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus passes to soSlopeModule::setTopAngleUnlimit
    u32 unk4_12 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus skips camera reset when set
    u32 unk4_13 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sets nameCursor/flag 0x1200001c
    u32 unk4_14 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus passes !unk4_14 to setConsiderGroundFriction
    u32 unk4_15 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sets work flag 0x12000007
    u32 unk4_16 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus controls setTransMoveSpeedNoScale
    u32 unk4_17 : 1; // HYPOTHESIS: Fighter::notifyEventChangeStatus sends link event 0x454 when set
    u32 unk4_18 : 1; // HYPOTHESIS: in these statuses Fighter::checkTransitionStatus consults the stop module
    u32 : 13;
    bool isUnk0_4() const { return unk0_4; }
    bool isUnk4_13() const { return unk4_13; }
    bool isUnk4_14() const { return unk4_14; }
#else
    u32 : 4;
    u32 unk0_4 : 1; // HYPOTHESIS: the fighter cannot be caught in these statuses (ftExternalValueAccesser::isCanCapture)
    u32 unk0_5 : 1; // HYPOTHESIS: in these statuses Fighter::processUpdate sets the ground cloud-through from the stick
    u32 : 22;
    u32 noTread : 1;
    u32 : 3;
    u32 : 3;
    u32 unk4_3 : 1; // HYPOTHESIS: ftAreaGimmickTermSpring::isTerm never ends the spring in these statuses
    u32 : 4;
    u32 unk4_8 : 1; // HYPOTHESIS: in these statuses Fighter::processUpdate skips the shield regeneration
    u32 : 9;
    u32 unk4_18 : 1; // HYPOTHESIS: in these statuses Fighter::checkTransitionStatus consults the stop module
    u32 : 13;
#endif
};

class ftCommonDataAccesser {
public:
    const wnDummyFighterData* getDummyFighterData() const;
    const ftLucarioAuraBallParam* getLucarioAuraBallParam(int kind) const;
    float* getLinkBowParam(int kind) const;
    float* getToonLinkBowParam(int kind) const;
    // HYPOTHESIS: the getWeaponData overload family specializes on the article data type.
    template <class Data> const Data* getWeaponData(int kind, bool* resourceGroup) const;
    // HYPOTHESIS: parameter types of the methods below follow the register use and callers (the module map has none).
    static void setupCommon(ftDataCommon* dataCommon);
    static void setupDat(ftKind kind, const ftData* data);
    static bool isValidDat(ftKind kind);
    static void reset(ftKind kind);
    static void reset();
    ~ftCommonDataAccesser();
    ftParam* getParam(ftKind kind, int variation) const;
    float getParamCommonFloat(u32 variation, u32 id) const;
    s32 getParamCommonInt(u32 variation, u32 id) const;
    s32* getParamCommonIndefinite(u32 variation, u32 id) const;
    u32 getResId(ftKind kind) const;
    u32 getMotionResId(int slotNo, ftKind kind) const;
    u32 getModelResId(int slotNo, ftKind kind, u8 colorNo) const;
    u32 getEtcResId(int slotNo, ftKind kind) const;
    u32 getMotionEtcResId(int slotNo, ftKind kind) const;
    u32 getEntryResId(ftKind kind, u8 colorNo) const;
    u32 getResultResId(ftKind kind, u8 colorNo) const;
    u32 getKirbyResId(int slotNo, ftKind kind, int copyKind) const;
    void* getKirbyBinData(ftKind kind) const;
    void* getKirbyStoneData() const;
    void* getPikachuThunderData() const;
    void* getPokeLizardonBreathParam(ftKind kind) const;
    void* getSZerosuitArmorData() const;
    void* getKoopaBreathParam(ftKind kind) const;
    void* getGKoopaBreathParam(ftKind kind) const;
    void* getGanonBeastData() const;
    const ftStatusFlagData* getFtStatusData(ftKind kind, int status) const;
    wnSimpleData* getSimpleData(ftKind kind, bool* resourceGroup) const;
    u32 getFinalResId(ftKind kind) const;
    ftData* getData(ftKind kind) const;
    ftParam* getParam(ftKind kind) const;
    ftParamEtc* getParamEtc(ftKind kind) const;
    ftParam* getParamCommon() const;
    // The special move parameter groups of Samus (module map names); the kind is the one of the asking fighter.
    void* getParamSamusChargeShot(ftKind kind) const;
    void* getParamSamusSpecialLw(ftKind kind) const;
    void* getParamSamusSpecialS(ftKind kind) const;
    void* getParamSamusFinal(ftKind kind) const;
    // HYPOTHESIS: const qualification; native pointer ABI and getter identity are verified.
    const wnGameWatchNormalWeaponData* getGameWatchNormalWeaponData() const;
    // The static data block of a weapon article: indexed by the weapon number (123, 124, ... in the module maps).
    void* getWeaponData0(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData1(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData2(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData3(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData4(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData5(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData7(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData8(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData9(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData11(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData14(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData15(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData18(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData24(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData30(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData31(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData32(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData38(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData40(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData42(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData43(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData48(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData49(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData51(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData53(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData54(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData56(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData57(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData66(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData68(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData73(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData75(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData76(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData77(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData82(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData86(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData87(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData88(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData89(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData90(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData91(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas PK Flash
    void* getWeaponData92(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas PK Fire
    void* getWeaponData93(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas PK Thunder
    void* getWeaponData94(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas PK Thunder bolt
    void* getWeaponData95(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas PK Starstorm
    void* getWeaponData96(ftKind kind, bool* resourceGroup) const;  // HYPOTHESIS: Lucas Rope Snake
    void* getWeaponData97(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData98(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData99(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData100(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData101(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData102(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData103(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData104(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData105(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData106(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData107(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData108(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData109(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData116(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData117(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData118(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData121(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness PK Flash
    void* getWeaponData122(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness PK Fire
    void* getWeaponData123(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness PK Thunder
    void* getWeaponData124(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness PK Thunder bolt
    void* getWeaponData125(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness PK Starstorm
    void* getWeaponData126(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness Yo-Yo
    void* getWeaponData127(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Ness Yo-Yo head
    void* getWeaponData128(ftKind kind, bool* resourceGroup) const; // Meta Knight Mantle
    void* getWeaponData129(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Sonic spring (gimmick jump)
    void* getWeaponData130(ftKind kind, bool* resourceGroup) const; // HYPOTHESIS: Super Sonic
    void* getWeaponData132(ftKind kind, bool* resourceGroup) const;
    void* getWeaponData135(ftKind kind, bool* resourceGroup) const;
};

template <>
const wnDummyFighterData* ftCommonDataAccesser::getWeaponData<wnDummyFighterData>(int kind, bool* resourceGroup) const;
template <>
const wnKirbyPikminData* ftCommonDataAccesser::getWeaponData<wnKirbyPikminData>(int kind, bool* resourceGroup) const;
template <>
const wnMarioPumpWaterData* ftCommonDataAccesser::getWeaponData<wnMarioPumpWaterData>(int kind, bool* resourceGroup) const;
template <>
const wnPokeFushigisouSeedData* ftCommonDataAccesser::getWeaponData<wnPokeFushigisouSeedData>(int kind, bool* resourceGroup) const;
template <>
const wnPokeZenigameWaterData* ftCommonDataAccesser::getWeaponData<wnPokeZenigameWaterData>(int kind, bool* resourceGroup) const;

template <>
const wnLinkBowData* ftCommonDataAccesser::getWeaponData<wnLinkBowData>(int kind, bool* resourceGroup) const;
template <>
const wnLinkBowArrowData* ftCommonDataAccesser::getWeaponData<wnLinkBowArrowData>(int kind, bool* resourceGroup) const;
template <>
const wnToonLinkBowData* ftCommonDataAccesser::getWeaponData<wnToonLinkBowData>(int kind, bool* resourceGroup) const;
template <>
const wnToonLinkBoomerangData* ftCommonDataAccesser::getWeaponData<wnToonLinkBoomerangData>(int kind, bool* resourceGroup) const;
template <>
const wnToonLinkHookShotData* ftCommonDataAccesser::getWeaponData<wnToonLinkHookShotData>(int kind, bool* resourceGroup) const;
template <>
const wnToonLinkBowArrowData* ftCommonDataAccesser::getWeaponData<wnToonLinkBowArrowData>(int kind, bool* resourceGroup) const;
template <>
const wnYoshiTamagoData* ftCommonDataAccesser::getWeaponData<wnYoshiTamagoData>(int kind, bool* resourceGroup) const;
template <>
const wnSheikNeedleData* ftCommonDataAccesser::getWeaponData<wnSheikNeedleData>(int kind, bool* resourceGroup) const;
template <>
const wnFoxLandMasterShellData* ftCommonDataAccesser::getWeaponData<wnFoxLandMasterShellData>(int kind, bool* resourceGroup) const;

template <>
const wnSnakeMineData* ftCommonDataAccesser::getWeaponData<wnSnakeMineData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeTrenchMortarData* ftCommonDataAccesser::getWeaponData<wnSnakeTrenchMortarData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeRpg7Data* ftCommonDataAccesser::getWeaponData<wnSnakeRpg7Data>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeCypherData* ftCommonDataAccesser::getWeaponData<wnSnakeCypherData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeC4Data* ftCommonDataAccesser::getWeaponData<wnSnakeC4Data>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeC4SwitchData* ftCommonDataAccesser::getWeaponData<wnSnakeC4SwitchData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeNikitaData* ftCommonDataAccesser::getWeaponData<wnSnakeNikitaData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeLadderData* ftCommonDataAccesser::getWeaponData<wnSnakeLadderData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeRgb6Data* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6Data>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeRgb6SightData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6SightData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeRgb6ClipData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6ClipData>(int kind, bool* resourceGroup) const;
template <>
const wnSnakeRgb6BulletData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6BulletData>(int kind, bool* resourceGroup) const;
template <>
const wnPikachuCloudData* ftCommonDataAccesser::getWeaponData<wnPikachuCloudData>(int kind, bool* resourceGroup) const;
template <>
const wnPikachuVortexData* ftCommonDataAccesser::getWeaponData<wnPikachuVortexData>(int kind, bool* resourceGroup) const;
template <>
const wnPokeLizardonRockData* ftCommonDataAccesser::getWeaponData<wnPokeLizardonRockData>(int kind, bool* resourceGroup) const;
template <>
const wnPokeLizardonRockStoneData* ftCommonDataAccesser::getWeaponData<wnPokeLizardonRockStoneData>(int kind, bool* resourceGroup) const;
template <>
const wnZeldaDeinData* ftCommonDataAccesser::getWeaponData<wnZeldaDeinData>(int kind, bool* resourceGroup) const;
template <>
const wnZeldaDeinSData* ftCommonDataAccesser::getWeaponData<wnZeldaDeinSData>(int kind, bool* resourceGroup) const;
template <>
const wnZeldaLightingBowData* ftCommonDataAccesser::getWeaponData<wnZeldaLightingBowData>(int kind, bool* resourceGroup) const;
template <>
const wnZeldaLightingBowArrowData* ftCommonDataAccesser::getWeaponData<wnZeldaLightingBowArrowData>(int kind, bool* resourceGroup) const;
template <>
const wnFoxIllusionData* ftCommonDataAccesser::getWeaponData<wnFoxIllusionData>(int kind, bool* resourceGroup) const;
template <>
const wnFalcoIllusionData* ftCommonDataAccesser::getWeaponData<wnFalcoIllusionData>(int kind, bool* resourceGroup) const;
template <>
const wnWolfIllusionData* ftCommonDataAccesser::getWeaponData<wnWolfIllusionData>(int kind, bool* resourceGroup) const;
template <>
const wnDededeStarData* ftCommonDataAccesser::getWeaponData<wnDededeStarData>(int kind, bool* resourceGroup) const;
template <>
const wnDededeJethammerData* ftCommonDataAccesser::getWeaponData<wnDededeJethammerData>(int kind, bool* resourceGroup) const;
template <>
const wnDededeWaddledooBeamData* ftCommonDataAccesser::getWeaponData<wnDededeWaddledooBeamData>(int kind, bool* resourceGroup) const;
template <>
const wnDededeFollowerData* ftCommonDataAccesser::getWeaponData<wnDededeFollowerData>(int kind, bool* resourceGroup) const;
template <>
const wnDiddyBarrelData* ftCommonDataAccesser::getWeaponData<wnDiddyBarrelData>(int kind, bool* resourceGroup) const;
template <>
const wnDiddyPeanutsData* ftCommonDataAccesser::getWeaponData<wnDiddyPeanutsData>(int kind, bool* resourceGroup) const;
template <>
const wnDiddyExplosionData* ftCommonDataAccesser::getWeaponData<wnDiddyExplosionData>(int kind, bool* resourceGroup) const;
template <>
const wnIkeSwordData* ftCommonDataAccesser::getWeaponData<wnIkeSwordData>(int kind, bool* resourceGroup) const;
template <>
const wnPikminPikminData* ftCommonDataAccesser::getWeaponData<wnPikminPikminData>(int kind, bool* resourceGroup) const;
template <>
const wnPikminDolfinData* ftCommonDataAccesser::getWeaponData<wnPikminDolfinData>(int kind, bool* resourceGroup) const;
template <>
const wnPikminChainData* ftCommonDataAccesser::getWeaponData<wnPikminChainData>(int kind, bool* resourceGroup) const;
template <>
const wnSZerosuitParalyzerData* ftCommonDataAccesser::getWeaponData<wnSZerosuitParalyzerData>(int kind, bool* resourceGroup) const;
template <>
const wnSZerosuitWhipData* ftCommonDataAccesser::getWeaponData<wnSZerosuitWhipData>(int kind, bool* resourceGroup) const;
template <>
const wnSZerosuitArmorData* ftCommonDataAccesser::getWeaponData<wnSZerosuitArmorData>(int kind, bool* resourceGroup) const;
template <>
const wnSamusBombData* ftCommonDataAccesser::getWeaponData<wnSamusBombData>(int kind, bool* resourceGroup) const;
template <>
const wnSamusMissileData* ftCommonDataAccesser::getWeaponData<wnSamusMissileData>(int kind, bool* resourceGroup) const;
template <>
const wnSamusSuperMissileData* ftCommonDataAccesser::getWeaponData<wnSamusSuperMissileData>(int kind, bool* resourceGroup) const;
template <>
const wnSamusLaserData* ftCommonDataAccesser::getWeaponData<wnSamusLaserData>(int kind, bool* resourceGroup) const;
template <>
const wnSamusLaser2Data* ftCommonDataAccesser::getWeaponData<wnSamusLaser2Data>(int kind, bool* resourceGroup) const;
template <>
const wnSamusGunData* ftCommonDataAccesser::getWeaponData<wnSamusGunData>(int kind, bool* resourceGroup) const;
template <>
const wnLucarioQigongData* ftCommonDataAccesser::getWeaponData<wnLucarioQigongData>(int kind, bool* resourceGroup) const;
template <>
const wnLucarioAuraBallData* ftCommonDataAccesser::getWeaponData<wnLucarioAuraBallData>(int kind, bool* resourceGroup) const;
template <>
const wnDonkeyBarrelCongaData* ftCommonDataAccesser::getWeaponData<wnDonkeyBarrelCongaData>(int kind, bool* resourceGroup) const;
template <>
const wnDonkeySoundEffectData* ftCommonDataAccesser::getWeaponData<wnDonkeySoundEffectData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchRescueData* ftCommonDataAccesser::getWeaponData<wnGameWatchRescueData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchParachuteData* ftCommonDataAccesser::getWeaponData<wnGameWatchParachuteData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchPanelData* ftCommonDataAccesser::getWeaponData<wnGameWatchPanelData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchOilData* ftCommonDataAccesser::getWeaponData<wnGameWatchOilData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchOctopusData* ftCommonDataAccesser::getWeaponData<wnGameWatchOctopusData>(int kind, bool* resourceGroup) const;
template <>
const wnGameWatchNormalWeaponData* ftCommonDataAccesser::getWeaponData<wnGameWatchNormalWeaponData>(int kind, bool* resourceGroup) const;
template <>
const wnCaptainBlueFalconData* ftCommonDataAccesser::getWeaponData<wnCaptainBlueFalconData>(int kind, bool* resourceGroup) const;
template <>
const wnGanonBeastData* ftCommonDataAccesser::getWeaponData<wnGanonBeastData>(int kind, bool* resourceGroup) const;
template <>
const wnCaptainFinalBgData* ftCommonDataAccesser::getWeaponData<wnCaptainFinalBgData>(int kind, bool* resourceGroup) const;
template <>
const wnKoopaBreathData* ftCommonDataAccesser::getWeaponData<wnKoopaBreathData>(int kind, bool* resourceGroup) const;

extern ftCommonData g_ftCommonData;
extern ftCommonDataAccesser g_ftCommonDataAccesser;

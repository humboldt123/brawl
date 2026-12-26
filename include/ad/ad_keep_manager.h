#pragma once

#include <StaticAssert.h>
#include <types.h>

class adSealInfoResult;

// HYPOTHESIS: per-step flag record; the step id comes first, the rest is unknown.
// HYPOTHESIS: one saved state record of a step (stAdventure2::entryGimmick): a kind (0x30 for grounds), the
// object index and two words handed to Ground::setInitializeInfo.
struct adKeepStepFlagEntry {
    s32 m_kind;     // 0x0
    u32 m_index;    // 0x4
    u64 m_value;    // 0x8 BYTES: copied as one 64-bit value (low word stored first)
};

struct adKeepStepFlag {
    union {
        struct {
            u32 m_stepId;
            u8 unk4[0x104];
        };
        struct {
            u32 _0;
            u16 m_entryNum;                      // 0x4
            u8 _6[2];
            adKeepStepFlagEntry m_entries[0x10]; // 0x8
        };
    };
};
static_assert(sizeof(adKeepStepFlag) == 0x108, "Class is the wrong size!");

// HYPOTHESIS: rare item record (got and lost lists); fields unknown.
struct adKeepRareItem {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
};
static_assert(sizeof(adKeepRareItem) == 0xC, "Class is the wrong size!");

class adKeepManager {
public:
    u32* m_stageFlags;                 // 0x00
    u32* m_globalFlags;                // 0x04
    adSealInfoResult* m_sealInfoResult; // 0x08
    adKeepStepFlag* m_stepFlags;       // 0x0C
    u32 m_stepFlagNum;                 // 0x10
    adKeepRareItem* m_gotRareItems;    // 0x14
    adKeepRareItem* m_lostRareItems;   // 0x18
    u32 m_gotRareItemNum;              // 0x1C
    u32 m_lostRareItemNum;             // 0x20
    u32 unk24_b31 : 1;                 // 0x24

    adKeepManager();
    static adKeepManager* getInstance();
    ~adKeepManager();
    adKeepStepFlag* getStepFlag(u32 stepId);
    void resetGlobalFlag();
    // HYPOTHESIS: parameter and return types from here on come from register use and callers only.
    void setStageFlag(u32 id, bool on);
    bool getStageFlag(u32 id);
    void setGlobalFlag(u32 id, bool on);
    // HYPOTHESIS: inlined range sync of global flags to gmAdvData.
    void resetGlobalFlag(u32 start, u32 end);
    bool getGlobalFlag(u32 id);
    bool getKeepFlag(u32 id, u32 kind);
    void useInitilizeTiming();
    void createSealInfoResult();
    void releaseSealInfoResult();
    void useStageSelectTiming();
    void useWorldMapTiming();
    void useStepInTiming();
    void useStepOutTiming();
    void useSealInfoPrepareStart();
    void useGameOverInTiming();
    void useGameOverOutTimingContinue();
    void useGameOverOutTiming();
    void useStageClearInTiming();
    void useStageClearOutTiming();
    void useSavePointTiming();
    void useQuitAdventureTiming();
    void useReturnMapTiming();
    void useGameEndingTiming();
    // HYPOTHESIS: the stage-coin flag comes from callers.
    void calculateCoin(bool addStageCoin);
    bool isLoadFinishSeal();
    void getSealInfoFromGameGlobal();
    void getFighterSealInfo(u32 index, u32* num, u32* info);
    u32 getAdGotRareItemNum();
    adKeepRareItem* getAdGotRareItem(u32 index);
    u32 getAdLostRareItemNum();
    adKeepRareItem* getAdLostRareItem(u32 index);
    void setResultOfTotaling(bool addCoin, bool applyItems);
    void setNanaDeadFlag(u32 index, bool dead);
    bool isNanaDeadFlag(u32 index);
    void useBossBattleStart(int index, int flagId);
    void useBossBattleEnd();
    // HYPOTHESIS: the map point index, the start step id and two out counters, from register use in sqAdventure::calculateClearPercent.
    float setMapPointClearPercent(u32 index, s32 stepId, s32* clearNum, s32* totalNum);
};
static_assert(sizeof(adKeepManager) == 0x28, "Class is the wrong size!");

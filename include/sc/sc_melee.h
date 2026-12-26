#pragma once

// Supersedes include/Brawl/Include/sc/sc_melee.h (shadows it via -I include): names the loaders after the stage loader,
// the uploader operator and the stage event work (from the melee scenes of sora_scene). Keep the rest in sync.

#include <StaticAssert.h>
#ifdef SC_MELEE_FULL
#include <ef/ef_screen_handle.h>
#endif
#include <gm/gm_lib.h>
#include <gf/gf_scene.h>
#include <gf/gf_slow_manager.h>
#include <st/operator/st_operator_rule_targetbreak.h>
#include <st/operator/st_operator_rule_melee.h>
#include <st/operator/st_operator_drop_item.h>
#include <st/operator/st_operator_info.h>

#include <types.h>

// HYPOTHESIS: two words of a handle (an id and a value) that the scene keeps three of; only sc_melee.cpp sees the fields.
struct scMeleeHandle {
#ifdef SC_MELEE_FULL
    int m_id;
    int m_val;
    // The id comes by reference: every id that is given as a literal is a data word of the module.
    scMeleeHandle(const int& id = 0, int val = 0) : m_id(id), m_val(val) { }
#else
    u32 m_id;
    int m_val;
#endif
};

#ifdef SC_MELEE_FULL
class mlFtEvent;
class stEventRule;
class stLoader;
class stLoaderInfo;
class stLoaderSandBag;
class stLoaderStage;
class stLoaderStageStarFox;
class stOperatorAppearanceFighter;
class stOperatorAppearanceHelper;
class stOperatorBgm;
class stOperatorController;
class stOperatorDebugFighterReset;
class stOperatorDebugStagePause;
class stOperatorDefeatBoss;
class stOperatorEndProduction;
class stOperatorFighterChange;
class stOperatorFighterRebirth;
class stOperatorNetwork;
class stOperatorReadyGo;
class stOperatorUploader;
#endif
class stLoaderPlayer;

class scMelee : public gfScene {
public:
#ifdef SC_MELEE_FULL
    // The members with their classes; the other scenes see them as plain pointers.
    stLoaderPlayer* m_loaderPlayers[MAX_PLAYERS];
    stLoaderStage* m_loaderStage;
    stLoaderInfo* m_loaderInfo;
    stLoader* m_loaderStageSe;
    stLoader* m_loaderPokemonSe;
    stLoaderStageStarFox* m_loaderStageStarFox;
    stLoaderSandBag* m_loaderSandbag;
    stLoader* m_loaderStageAdvCommon;
    stOperatorBgm* m_operatorBgm;
    stOperatorAppearanceFighter* m_operatorAppearanceFighter;
    stOperatorReadyGo* m_operatorReadyGo;
    stOperatorReadyGo* m_operatorReadyGoSuddenDeath;
    stOperatorDropItemMelee* m_operatorDropItem;
    stOperatorRule* m_operatorRuleGameMode;
    stOperatorRuleMelee* m_operatorRuleMelee;
    void* m_operatorNoContest;
    stOperatorNetwork* m_operatorNetwork;
    stOperatorController* m_operatorController;
    stOperatorInfo* m_operatorInfo;
    stOperatorFighterRebirth* m_operatorFighterRebirths[MAX_PLAYERS];
    stOperatorFighterChange* m_operatorFighterChange;
    stOperatorDefeatBoss* m_operatorDefeatBoss;
    stOperatorEndProduction* m_operatorEndProduction;
    stOperatorAppearanceHelper* m_operatorAppearanceHelper;
    stOperatorUploader* m_operatorUploader;
    void* m_operatorDebugIntrusions[2];
    stOperatorDebugFighterReset* m_operatorDebugFighterReset;
    stOperatorDebugStagePause* m_operatorDebugStagePause;
    stEventRule* m_eventRule;
    mlFtEvent* m_stageEvent;
#else
    stLoaderPlayer* m_loaderPlayers[MAX_PLAYERS];
    void* m_loaderStage;
    void* m_loaderInfo;                 // 0x28 (stLoaderManager::m_loaderInfo)
    void* m_loaderStageSe;              // 0x2C
    void* m_loaderPokemonSe;            // 0x30
    void* m_loaderStageStarFox;         // 0x34 (stLoaderManager::m_loaderStageAlt)
    void* m_loaderSandbag;              // 0x38
    void* m_loaderStageAdvCommon;       // 0x3C
    void* m_operatorBgm;
    void* m_operatorAppearanceFighter;
    void* m_operatorReadyGo;
    void* m_operatorReadyGoSuddenDeath;
    stOperatorDropItemMelee* m_operatorDropItem;
    stOperatorRule* m_operatorRuleGameMode;
    stOperatorRuleMelee* m_operatorRuleMelee;
    void* m_operatorNoContest;
    void* m_operatorNetwork;
    void* m_operatorController;
    stOperatorInfo* m_operatorInfo;
    void* m_operatorFighterRebirths[MAX_PLAYERS];
    void* m_operatorFighterChange;
    void* m_operatorDefeatBoss;
    void* m_operatorEndProduction;
    void* m_operatorAppearanceHelper;
    void* m_operatorUploader;           // 0x98
    void* m_operatorDebugIntrusions[2];
    void* m_operatorDebugFighterReset;
    void* m_operatorDebugStagePause;
    void* m_eventRule;
    // HYPOTHESIS: the stage event work that the melee setups make (sora_melee 0x27CBE0 / 0x27F0A8); it gets the rebirth,
    // info and rule operators.
    void* m_stageEvent;                 // 0xB0
#endif
#ifdef SC_MELEE_FULL
    int m_unkB4;
    // Three members, not an array: the constructor sets them one by one.
    scMeleeHandle m_handle0;            // 0xB8: process
    scMeleeHandle m_handle1;            // 0xC0: quitRemove
    scMeleeHandle m_handle2;            // 0xC8: stopGame
    u8 m_unkD0;
#else
    char _180[29];
#endif
    u8 m_unkD1;                         // 0xD1 HYPOTHESIS: cleared by the staff roll scene
    char _210[2];
    int m_endNum;
    // HYPOTHESIS: flags of the scene; scButton tests b6 and b4 in process and its button task clears b5 when it ends.
    bool unkD8_b7 : 1;
    bool unkD8_b6 : 1;
    bool unkD8_b5 : 1;
    bool unkD8_b4 : 1;
    bool unkD8_b3 : 1;
    bool unkD8_b2 : 1;
    bool unkD8_b1 : 1;
    bool unkD8_b0 : 1;
#ifdef SC_MELEE_FULL
    char _d9[3];
    int m_unkDC;
    int m_padFlags;                     // 0xE0
#else
    char _217[11];
#endif
    GameRule m_gameRule;
#ifdef SC_MELEE_FULL
    int m_unkE8;
    efScreenHandle m_screenHandle;      // 0xEC: the fill that covers the start of an online match
    char _ed[3];
    int m_randSeed;                     // 0xF0
    // HYPOTHESIS: counts the frames from the point where the stage is loaded until the controllers start.
    u16 m_unkF4;
    bool m_unkF6;
    u16 m_unkF8;
    // HYPOTHESIS: the slow request the scene made (0xFF when none).
    gfSlowRequestId m_slowId;
    gfSlowRequestId m_speedSlowId;      // 0xFB: the one for a slow match
    u8 m_unkFC;
#else
    char _232[21];
#endif
    // HYPOTHESIS: the name entry whose button settings are used (GameGlobal::getButtonConfig); scButton's constructor
    // clears it and muButtonTask reads it.
    u8 m_buttonConfigNo; // 0xFD
    char _254[2];

    scMelee(const char* name);
    static scMelee* create();
    void clearInstance();
    void startPatch();
    void setupSuddenDeath();
    void stopGameFirst(bool pause);
    void stopGame(bool unk);
    void quitRemove(bool unk);
    void createManagers();
    void setCurrentBootParam(void* param);
    void fixSubcolor();
    void startEvent();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual ~scMelee();
    virtual int getEndNum();
};
static_assert(sizeof(scMelee) == 256, "Class is wrong size!");

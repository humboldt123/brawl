#pragma once

// Supersedes include/lib/BrawlHeaders/Brawl/Include/st/operator/st_operator_rule.h (shadows it via -I include).
// Adds exchangeGmCharacterKind2FigureId (sora_melee 0x24810C), which the BrawlHeaders submodule lacks. Keep in sync.
// Also adds the replay-save helpers and the fighter-kind table lookup of st_operator_rule.o, and defines the
// virtual accessors inline: the original emits them after the out-of-line members in reverse declaration order.

#include <StaticAssert.h>
#include <gm/gm_lib.h>
#include <st/operator/st_operator.h>
#include <types.h>

class stEventRule;
class gmResultInfo;
class stOperatorFighterRebirth;

class stOperatorRule : public stOperator {
public:
    enum DecisionKind {
        Decision_Timeup = 0x0,
        Decision_Gameset = 0x1,
        Decision_Complete = 0x2,
        Decision_Failure = 0x3,
        Decision_Success = 0x4
    };

    // HYPOTHESIS: maps a fighter kind to the id of its figure (trophy); the result is used as the figure item's variation.
    static u32 exchangeGmCharacterKind2FigureId(gmCharacterKind kind);
    // HYPOTHESIS: same table as exchangeGmCharacterKind2FigureId; 0x23 for kinds outside it.
    static u32 exchangeGmCharacterKindToMuCharKind(gmCharacterKind kind);

    bool canSaveReplay();
    void startSaveReplay();
    void checkDispCorps();
    void updateRealtimeHandi(gmResultInfo* result, float deltaFrame);

    void* m_operatorBgm;
    void* m_operatorNetwork;
    void* m_operatorController;
    union {
        char _20[32];
        struct {
            stEventRule* unk54;
#ifdef SC_MELEE_FULL
            stOperatorFighterRebirth* m_operatorFighterRebirths[7]; // 0x58
#else
            char unk58[0x1C];
#endif
        };
    };
    union {
        struct {
            bool m_isGameSet;
            bool unk75;
#ifdef SC_MELEE_FULL
            bool m_unk76; // HYPOTHESIS: set for the sudden death
            char _77[0x3D];
#else
            char _76[0x3E];
#endif
        };
        struct {
            u8 unk74[4];
            u32 unk78;
            int unk7C[4];
            float unk8C[4];
            union {
                char unk9C[0x18];
                struct { float unk9CValues[4]; int unkAC; u32 unkB0; }; // unkAC: HYPOTHESIS: the tag of the sounds it plays
            };
        };
    };
    u32 unkB4;
    u32 unkB8;
    bool unkBC;
#ifdef SC_MELEE_FULL
    // HYPOTHESIS: how the match ended (scMelee::process turns them into its end numbers 2 and 3).
    bool m_unkBD;
    bool m_unkBE;
    char _BF[0xD];
#else
    char _BD[0xF];
#endif

    stOperatorRule();
    virtual void processBegin();
    virtual ~stOperatorRule();
    virtual void setOperatorBgm(void* bgm) { m_operatorBgm = bgm; }
    virtual void setOperatorNetwork(void* network) { m_operatorNetwork = network; }
    virtual void setOperatorController(void* controller) { m_operatorController = controller; }
    virtual bool isGameSet() { return m_isGameSet; }
    virtual bool isEnd();
    virtual void startOperator();
    virtual void calcScore();
    virtual bool isSuddenDeath();
    virtual void adjustResultInfo() { }
    virtual void notifyEventKnockout(u32);
    virtual bool notifyEventDead(int entryId, u32 playerIndex, int);
    virtual void notifyEventStartStage();
    virtual void notifyEventSetupCorps();
    virtual void notifyEventBeat(u32 playerIndex1, u32 playerIndex2);
    virtual void notifyEventYoshiEgg();
    virtual void notifyEventPikminBloom();
    virtual void nortifyNetworkOtherNodeExit();
    virtual void networkWriteRanking() { }
    virtual void setOpAppearanceHelper(void*) { }
};
static_assert(sizeof(stOperatorRule) == 204, "Class is wrong size!");

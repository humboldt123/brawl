#pragma once

// Local BrawlHeaders shadow: adds the constructor and setNormalResultInfo, which the rule subclasses call.

#include <StaticAssert.h>
#include <gm/gm_result_info.h>
#include <st/operator/st_operator_rule.h>
#include <types.h>

class gmGlobalCorps;

class stOperatorRuleMelee : public stOperatorRule {
public:
    gmResultInfo* m_resultInfo;
    union {
        char _144[2];
        struct {
            bool unkD0; // HYPOTHESIS: the match has a time limit (m_remainingFrameTime counts down)
            bool unkD1;
        };
    };
    u8 m_146;
    union {
        char _147[12];
        struct {
            bool unkD3; // HYPOTHESIS: no time limit, the HUD shows the time that passed (m_frameCounter)
            bool unkD4; // set by initCorpsRule
            bool unkD5; // set by startOperator, cleared once the match is decided
            bool unkD6; // HYPOTHESIS: the time, the damage and the stocks go on to the next match of the mode
            bool unkD7;
            bool unkD8;
            bool unkD9;
            bool unkDA;
            bool unkDB; // HYPOTHESIS: the replay is offered for saving after the match
            bool unkDC;
            bool unkDD;
            bool unkDE;
        };
    };
    bool m_isStart;
    u32 m_remainingFrameTime;
    u32 m_framesElapsed;
    u32 m_frameCounter;
    union {
        char _0xAC[0x18];
        struct {
            float unkEC; // the part of a frame that updateFrameCounter carries over
            u32 unkF0;   // HYPOTHESIS: the remaining frames at which the next second is counted down
            float unkF4; // the time step of updateFrameCounter
            DecisionKind unkF8;  // the decision of a match that ran out of time
            int unkFC;           // frames since the match was decided
            DecisionKind unk100; // the decision of a match that was won
        };
    };
    int m_numPlayers;
    u32 m_playersLastDeadSleepFrame[MAX_PLAYERS];
    u32 m_0x124[MAX_PLAYERS];
    int m_0x140[MAX_PLAYERS];
    int m_0x15C[MAX_PLAYERS];
    int m_0x178[MAX_PLAYERS];
    int m_playersRankPoint[MAX_PLAYERS];
    union {
        char _0x1B0[0xA4];
        struct {
            int unk1B0;
            DecisionKind unk1B4; // the decision of a corps match that was won
            char _1B8[0xC];
            int unk1C4;    // HYPOTHESIS: the corps members beaten so far
            int unk1C8;    // HYPOTHESIS: the corps members to beat (0 for no limit)
            char _1CC[0x10];
            gmGlobalCorps* unk1DC;
            char _1E0[0x44];
            bool unk224;   // a network match
            bool unk225;
            bool unk226;
            char _227[1];
            int unk228;    // HYPOTHESIS: the result kind that clears the event
            int unk22C;    // HYPOTHESIS: the kind of the event's score: 1 time, 2 KOs, 3 damage of the CPU players
            int unk230;    // HYPOTHESIS: the score of the event
            bool unk234;   // HYPOTHESIS: the event was cleared
            char _235[0x1F];
        };
    };
    DecisionKind m_decisionKind;
    union {
        char _0x258[4];
        bool unk258; // HYPOTHESIS: a new record in the event
    };

    // HYPOTHESIS: the argument is stored as a byte at 0x224.
    stOperatorRuleMelee(u8);
    void setNormalResultInfo();
    void initCorpsRule(gmGlobalCorps*);
    int getLocalHumanTotalStock();
    int getPlayerStock(int playerNo);
    void getTeamTotalStock(int* numTeams, int* teamStocks, int* teamMembers);
    void getExistTeam(int* numTeams);
    void updateFrameCounter();
    void deletePlayer(u32 mode, u32 keepMask);
    void updateInfo(); // updates the time, KO, coin and stock displays
    void fn_27_24ADF4(); // placeholder name of setNormalResultInfo
    static void margeResultInfo(gmResultInfo* normalInfo, gmResultInfo* suddenDeathInfo);

    virtual void processBegin();
    virtual ~stOperatorRuleMelee();
    virtual bool isEnd();
    virtual void startOperator();
    virtual void calcScore();
    virtual bool isSuddenDeath();
    virtual void adjustResultInfo();
    virtual void notifyEventKnockout(u32);
    virtual bool notifyEventDead(int entryId, u32 playerIndex, int);
    virtual void notifyEventStartStage();
    virtual void notifyEventSetupCorps();
    virtual void notifyEventBeat(u32 playerIndex1, u32 playerIndex2);
    virtual void networkWriteRanking();
    virtual void updateExtraInfo();
    virtual bool checkExtraRule();
    virtual void decisionExtraRule();
    virtual void calcHighScore();
    virtual bool getNextCorpsPutMemberCharaKind(u8*, u8*);
    virtual bool searchCorpsPutMember(u32, int, u32*, u32*, u8*);
    virtual void putCorpsPutMember(void*, u32 characterKind, u32 costumeId, u8, bool);
};
static_assert(sizeof(stOperatorRuleMelee) == 604, "Class is wrong size!");

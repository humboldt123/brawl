#pragma once

// Local BrawlHeaders shadow: adds the constructor.

#include <StaticAssert.h>
#include <st/operator/st_operator_rule_melee.h>
#include <types.h>

class stOperatorRuleTargetBreak : public stOperatorRuleMelee {
public:
    int m_damageBonus;
    int m_timeBonus;
    int m_leftTime;
    u32 m_brokenTargetCount;
    u32 m_level;
    int m_entryNum;      // 0x270: the number of players
    int m_entryPlayers[4]; // 0x274: their player numbers
    // HYPOTHESIS: count incremented by notifyEventDead.
    int unk284;
    bool m_isComplete;
    char _0x289[3];

    stOperatorRuleTargetBreak();
    virtual ~stOperatorRuleTargetBreak();
    virtual void calcScore();
    virtual bool isSuddenDeath();
    virtual bool notifyEventDead(int entryId, u32 playerIndex, int);
    virtual void notifyEventStartStage();
    virtual void updateExtraInfo();
    virtual bool checkExtraRule();
    virtual void decisionExtraRule();
    virtual void calcHighScore();
    void addEntryPlayer(int player); // HYPOTHESIS: an inline of notifyEventStartStage
};
static_assert(sizeof(stOperatorRuleTargetBreak) == 0x28c, "Class is wrong size!");

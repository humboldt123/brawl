#define MU_SELCHAR_UNIT_DECLS // opt-in: the record views of the character select screen (the target smash records)
#include <OS/OSError.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <it/item.h>
#include <mt/mt_prng.h>
#include <st/operator/st_operator_rule_targetbreak.h>
#include <st_tbreak/st_tbreak.h>
#include <types.h>

stOperatorRuleTargetBreak::stOperatorRuleTargetBreak() : stOperatorRuleMelee(0) { }

stOperatorRuleTargetBreak::~stOperatorRuleTargetBreak() { }

// TODO: clean up - placeholder names. stOperatorRuleMelee::notifyEventStartStage and calcScore (sora_melee), gmLotSeal
// (main) and the text "collection[%d] add Kind %d Variation %d\n" that the units of the module share.
extern "C" void fn_27_2498DC(stOperatorRuleMelee* rule);
extern "C" void fn_27_24ADF4(stOperatorRuleMelee* rule);
extern "C" u16 fn_80051844(u8 kind);
extern const char lbl_27_data_4D330[];

inline void stOperatorRuleTargetBreak::addEntryPlayer(int player) {
    if (m_condition->m_playersInitData[player].m_state != 3) {
        m_entryPlayers[m_entryNum] = player;
        m_entryNum++;
    }
}

void stOperatorRuleTargetBreak::notifyEventStartStage() {
    fn_27_2498DC(this);
    m_entryNum = 0;
    m_entryPlayers[0] = 0;
    m_entryPlayers[1] = 0;
    m_entryPlayers[2] = 0;
    m_entryPlayers[3] = 0;
    for (int i = 0; i < 4; i++) {
        addEntryPlayer(i);
    }
    unk284 = 0;
    m_isComplete = false;
    _144[1] = 0;
    if (m_condition->m_meleeInitData.m_gameMode == 8) {
        _147[0] = 1;
    }
}

void stOperatorRuleTargetBreak::updateExtraInfo() {
    if (g_IfMngr) {
        int count = 0;
        if (g_Stage && g_Stage->m_stageKind == Stages::TargetBreak) {
            count = static_cast<stTargetBreak*>(g_Stage)->m_targetsLeft;
        }
        // HYPOTHESIS: dispCorps consumes character kind and costume byte pairs.
        struct {
            int unk0;
            u8 unk4;
        } unk[10];
        for (int i = 0; i < count; i++) {
            unk[i].unk0 = 0x2C;
            unk[i].unk4 = m_level;
        }
        g_IfMngr->dispCorps(unk, count);
    }
}

// The rule ends when every player is out or no target is left.
bool stOperatorRuleTargetBreak::checkExtraRule() {
    if (m_entryNum != 0 && m_entryNum <= unk284) {
        return true;
    }
    if (g_Stage && g_Stage->m_stageKind == Stages::TargetBreak) {
        return m_isComplete = static_cast<stTargetBreak*>(g_Stage)->m_targetsLeft == 0;
    }
    return false;
}

void stOperatorRuleTargetBreak::decisionExtraRule() {
    if (m_isComplete) {
        m_decisionKind = Decision_Complete;
        m_resultInfo->m_decisionKind = gmResultInfo::Decision_Complete;
    } else {
        m_decisionKind = Decision_Failure;
        m_resultInfo->m_decisionKind = gmResultInfo::Decision_Failure;
    }
}

bool stOperatorRuleTargetBreak::isSuddenDeath() {
    return false;
}

bool stOperatorRuleTargetBreak::notifyEventDead(int entryId, u32 playerIndex, int arg) {
    ++unk284;
    stOperatorRuleMelee::notifyEventDead(entryId, playerIndex, arg);
    return false;
}

void stOperatorRuleTargetBreak::calcScore() {
    fn_27_24ADF4(this);
    m_damageBonus = 0;
    m_timeBonus = 0;
    m_leftTime = 0;
    m_brokenTargetCount = 0;
    m_level = 0;
    if (g_Stage && g_Stage->m_stageKind == Stages::TargetBreak) {
        stTargetBreak* stage = static_cast<stTargetBreak*>(g_Stage);
        m_brokenTargetCount = stage->m_hitCount;
        m_level = stage->m_level;
        m_leftTime = m_remainingFrameTime;
        m_damageBonus = stage->m_damageTotal;
        if (m_brokenTargetCount == 10) {
            m_timeBonus = m_leftTime / 60;
        }
    }
    if (m_condition->m_meleeInitData.m_gameMode == 3) {
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        // MATCH-ONLY: walks the rule by words, so that the index of the players gets its register after the result.
        const int* words = reinterpret_cast<const int*>(this);
        for (int i = 0; i < m_entryNum;) {
            int entry = words[offsetof(stOperatorRuleTargetBreak, m_entryPlayers) / 4];
            words++;
            i++;
            gmPlayerResultInfo* player = &result->m_playersResultInfo[m_condition->m_playersInitData[entry].m_playerNo];
            player->m_unk240 = m_timeBonus;
            player->m_unk244 = m_damageBonus;
            player->m_unk248 = m_brokenTargetCount;
            player->m_unk24C = m_leftTime;
        }
    }
}

// Writes an item that the player won down in the collection of the game.
static inline void addCollection(int itemKind, u16 variation) {
    gmStageData::ItemCollection* collection = &g_GameGlobal->m_stageData->m_itemCollection;
    if (collection->m_num < 0x100) {
        collection->m_kinds[collection->m_num] = itemKind;
        collection->m_variations[collection->m_num] = variation;
        OSReport(lbl_27_data_4D330, collection->m_num, itemKind, variation);
        collection->m_num++;
    }
}

// Updates the records of the level and draws the prize of a level that was cleared.
void stOperatorRuleTargetBreak::calcHighScore() {
    if (unk75) {
        if (m_brokenTargetCount == 10 && g_IfMngr) {
            IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
            if (center->m_timeDisp) {
                center->unk178 = 0x78;
            }
        }
        return;
    }
    OSReport("calcScore nStageLevel:%d\n", m_level);
    OSReport("          nBrokenTargetCount:%d\n", m_brokenTargetCount);
    OSReport("          nLeftTime:%d\n", m_leftTime);
    OSReport("          nDamageBonus:%d\n", m_damageBonus);
    OSReport("          nTimeBonus:%d\n", m_timeBonus);
    if (g_Stage && g_Stage->m_stageKind == Stages::TargetBreak) {
        stTargetBreak* stage = static_cast<stTargetBreak*>(g_Stage);
        if (m_entryNum == 1) {
            m_resultInfo->m_winningPlayer = 0;
        } else {
            int hits1 = stage->m_hitsBy[1];
            int hits0 = stage->m_hitsBy[0];
            if (hits0 == hits1) {
                m_resultInfo->m_winningPlayer = randi(2);
            } else {
                m_resultInfo->m_winningPlayer = hits0 < hits1;
            }
        }
    }
    bool isRecord = false;
    bool isPerfect = false;
    if (m_entryNum == 0) {
        OSReport("Player NONE\n");
    } else if (m_entryNum == 1) {
        u32 kind = exchangeGmCharacterKindToMuCharKind(
            static_cast<gmCharacterKind>(m_condition->m_playersInitData[m_entryPlayers[0]].m_characterKind));
        OSReport("index[0]:%d nCharKind %d\n", m_entryPlayers[0], kind);
        gmGlobalRecord::CharaNumData::SelCharView* chara = &g_GameGlobal->getGlobalRecordCharaNumDatap(kind)->m_selCharView;
        gmGlobalRecord::CharaNumData::TargetLevel* target = &chara->unkCC[m_level];
        target->unk0_31 = true;
        isPerfect = m_brokenTargetCount == 10;
        if (isPerfect) {
            u16 level = m_level + 1;
            if (chara->unk9E_13 > level) {
                level = chara->unk9E_13;
            }
            chara->unk9E_13 = level;
            u32 time = m_framesElapsed;
            if (!target->unk0_30) {
                isRecord = true;
                target->unk0_30 = true;
                target->unk0_low = time;
            } else {
                isRecord = target->unk0_low > time;
                if (isRecord) {
                    target->unk0_low = time;
                }
            }
            if (isRecord) {
                OSReport("stOperatorRuleTargetBreak  new record\n");
            }
            OSReport("stOperatorRuleTargetBreak  record  perfect!!! %d\n", time);
        } else {
            if (!target->unk0_30) {
                isRecord = m_brokenTargetCount > target->unk0_low;
                if (isRecord) {
                    target->unk0_low = m_brokenTargetCount;
                }
            }
            if (isRecord) {
                OSReport("stOperatorRuleTargetBreak  new record\n");
            }
            OSReport("stOperatorRuleTargetBreak  record  target count %d\n", m_brokenTargetCount);
        }
    } else {
        gmGlobalRecord::PairRecord* record = &g_GameGlobal->m_record->m_pairRecord;
        gmGlobalRecord::PairRecord::Target* target = &record->targets[m_level];
        isPerfect = m_brokenTargetCount == 10;
        if (isPerfect) {
            u16 level = m_level + 1;
            if (record->unk0_2 > level) {
                level = record->unk0_2;
            }
            record->unk0_2 = level;
            u32 time = m_framesElapsed;
            if (!target->cleared) {
                isRecord = true;
                target->cleared = true;
                target->score = time;
            } else {
                isRecord = target->score > time;
                if (isRecord) {
                    target->score = time;
                }
            }
            if (isRecord) {
                OSReport("stOperatorRuleTargetBreak  new record\n");
            }
            OSReport("stOperatorRuleTargetBreak  record  perfect!!! %d\n", time);
        } else {
            if (!target->cleared) {
                isRecord = m_brokenTargetCount > target->score;
                if (isRecord) {
                    target->score = m_brokenTargetCount;
                }
            }
            if (isRecord) {
                OSReport("stOperatorRuleTargetBreak  new record\n");
            }
            OSReport("stOperatorRuleTargetBreak  record  target count %d\n", m_brokenTargetCount);
        }
        if (isRecord || !target->hasChars) {
            target->chars.char0 = exchangeGmCharacterKindToMuCharKind(
                static_cast<gmCharacterKind>(m_condition->m_playersInitData[m_entryPlayers[0]].m_characterKind));
            target->chars.color0 = m_condition->m_playersInitData[m_entryPlayers[0]].m_colorNo;
            target->chars.char1 = exchangeGmCharacterKindToMuCharKind(
                static_cast<gmCharacterKind>(m_condition->m_playersInitData[m_entryPlayers[1]].m_characterKind));
            target->chars.color1 = m_condition->m_playersInitData[m_entryPlayers[1]].m_colorNo;
        }
        target->hasChars = true;
    }
    if (m_condition->m_meleeInitData.m_gameMode == 8 && isPerfect) {
        if (g_IfMngr) {
            IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
            if (center->m_timeDisp) {
                center->unk178 = 0x78;
            }
        }
        // The coins of the levels.
        const u16 coins[5] = {40, 60, 80, 100, 120};
        if (100.0f * randf() > 5.0f) {
            if (100.0f * randf() > 20.0f) {
                addCollection(0xF, coins[m_level]);
            } else {
                addCollection(0x33, fn_80051844(m_level));
                m_0xDE = true;
            }
        }
        m_0x258 = isRecord;
    }
}

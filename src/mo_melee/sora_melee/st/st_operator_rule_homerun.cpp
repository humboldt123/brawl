#define MU_SELCHAR_UNIT_DECLS // opt-in: the record views of the character select screen (the best distances of the pairs)
#include <cm/cm_controller_ai.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_application.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <mt/mt_prng.h>
#include <snd/snd_system.h>
#include <st/loader/st_loader_sand_bag.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_rule_homerun.h>
#include <st_homerun/st_homerun.h>
#include <types.h>
#include <string.h>

// TODO: clean up - placeholder names. IfCenter::updateTimeFast (map), the wrapper of IfMinigameHomerun::dispHistory (main),
// gmAddSeal (main), and the step of the replay save of stOperatorRule (sora_melee), true when it is done.
extern "C" void fn_800DDCF8(IfCenter* center, s32 time);
extern "C" void fn_800DCDD4(IfMngr* manager, int index, float distance, int player);
extern "C" void fn_80052AC0(int id, int num);
extern "C" bool fn_27_2485A8(stOperatorRule* rule);

// The narration of the last five seconds, by the seconds left minus one.
static SndID sCountDownSe[] = {
    snd_se_narration_one, snd_se_narration_two, snd_se_narration_three, snd_se_narration_four, snd_se_narration_five,
};

stOperatorRuleTimeHomerun::stOperatorRuleTimeHomerun() {
    unkD0 = 0;
    unkD4 = 0;
    unkD8 = 0;
    unkDC = 0;
    memset(unkDE, 0xFFFF, sizeof(unkDE));
    memset(unkEE, 0xFFFF, sizeof(unkEE));
    memset(unkFE, 0xFFFF, sizeof(unkFE));
    memset(unk10E, 0xFFFF, sizeof(unk10E));
    unk120 = 0x12E;
    unk124 = 0;
    unk128 = 0.0f;
}

// HYPOTHESIS: gives the camera back to its controller (startOperator takes it).
static inline void releaseCamera() {
    if (g_cmAIController) {
        g_cmAIController->unk94_10 = 1;
    }
}

stOperatorRuleTimeHomerun::~stOperatorRuleTimeHomerun() {
    releaseCamera();
}

// HYPOTHESIS: the distances are kept in tenths; 9000 of them give the sticker of clear getter 13.
void stOperatorRuleTimeHomerun::processBegin() {
    if (m_isPause == true) {
        return;
    }
    if (m_isExit == true) {
        return;
    }
    gmGlobalModeMelee* melee;
    gmGlobalRecord* record;
    gmResultInfo* result;
    u32 best0, best1;
    stHomerun* stage = static_cast<stHomerun*>(g_Stage);
    unkCC -= 1.0f;
    if (unkCC < 0.0f) {
        unkCC = 0.0f;
    }
    if (stage) {
        stage->setRePlay(unk75);
        if (unkD8 && unkD8->isLoad() == true) {
            stage->setItemSandBag(unkD8->m_item);
        }
    }
    switch (m_state) {
    case 3:
        break;
    case 1:
        if (stage) {
            if (unk124 == true) {
                unk128 += 60.0f / g_gfApplication->m_frameRate;
            }
            stage->setFrameRuleTime(unkCC);
            if (stage->isFly() == true) {
                unkCC = 0.0f;
            }
            if (0.0f == unkCC && !unkDC) {
                unkDC = true;
                unkD0->lockEntity();
                unkD4->lockEntity();
            }
            fn_800DDCF8(static_cast<IfCenter*>(g_IfMngr->m_ifCenter), static_cast<u32>(unkCC));
            if (!unkDC && 0.0f <= unkCC && unk120 > static_cast<u32>(unkCC)) {
                u32 seconds = unk120 / 60;
                if (unk120 > 60) {
                    unk120 -= 60;
                } else {
                    unk120 = 0;
                }
                if (seconds != 0 && seconds < 6) {
                    g_sndSystem->playSE(sCountDownSe[seconds - 1], unkAC, 0, 0, -1);
                }
            }
            if (!m_isGameSet) {
                int event; // the stage ignores the kind of the event
                if (stage->isEventEnd(event, &event, &event) == true) {
                    g_ftManager->gameSet();
                    m_isGameSet = true;
                }
            }
            if (stage->isEnd() == true) {
                if (m_operatorBgm) {
                    static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
                }
                g_ftManager->gameSet();
                m_isGameSet = true;
                m_state = 2;
                g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_Success;
            }
        }
        break;
    case 2: {
        if (!stage) {
            break;
        }
        if (static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state != 0) {
            break;
        }
        melee = g_GameGlobal->m_modeMelee;
        if (!melee) {
            break;
        }
        record = g_GameGlobal->m_record;
        if (!record) {
            break;
        }
        result = g_GameGlobal->m_resultInfo;
        if (!result) {
            break;
        }
        bool isSaveReplay = false;
        result->m_framesElapsed = static_cast<u32>(unk128);
        unk124 = false;
        if (melee->m_meleeInitData.m_isHomerunSingle) {
            if (!unk75) {
                u32 kind = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD0->m_characterKind));
                gmGlobalRecord::CharaNumData* chara = &record->m_charaNumData[kind];
                if (stage->getScoreU32() > chara->m_selCharView.unk10) {
                    chara->m_selCharView.unk10 = stage->getScoreU32();
                }
                if (isClearGetterOpen(13) == true && stage->getScoreU32() >= 9000) {
                    fn_80052AC0(0xB7, 1);
                }
            }
            isSaveReplay = true;
            result->m_winningPlayer = 0;
        } else if (melee->m_meleeInitData.m_isHomerunCombi) {
            if (!unk75) {
                u32 kind0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD0->m_characterKind));
                u32 kind1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD4->m_characterKind));
                u8 gameMode = melee->m_meleeInitData.m_gameMode;
                if (gameMode == 9) {
                    if (stage->getScoreU32() > record->m_pairRecord.scores[2]) {
                        record->m_pairRecord.unk2_15 = true;
                        record->m_pairRecord.scores[2] = stage->getScoreU32();
                        record->m_pairRecord.pairs[2].char0 = kind0;
                        record->m_pairRecord.pairs[2].color0 = m_condition->m_playersInitData[0].m_colorNo;
                        record->m_pairRecord.pairs[2].char1 = kind1;
                        record->m_pairRecord.pairs[2].color1 = m_condition->m_playersInitData[1].m_colorNo;
                    }
                } else if (gameMode == 0x12) {
                    if (stage->getScoreU32() > record->m_onlinePairRecord.scores[1]) {
                        record->m_onlinePairRecord.flags.unk0_6 = true;
                        record->m_onlinePairRecord.scores[1] = stage->getScoreU32();
                        record->m_onlinePairRecord.pairs[1].char0 = kind0;
                        record->m_onlinePairRecord.pairs[1].color0 = m_condition->m_playersInitData[0].m_colorNo;
                        record->m_onlinePairRecord.pairs[1].char1 = kind1;
                        record->m_onlinePairRecord.pairs[1].color1 = m_condition->m_playersInitData[1].m_colorNo;
                    }
                }
                if (isClearGetterOpen(13) == true && stage->getScoreU32() >= 9000) {
                    fn_80052AC0(0xB7, 1);
                }
            }
            // The player whose log has the higher value wins. HYPOTHESIS: the damage given.
            u32 values[2] = {0, 0};
            isSaveReplay = true;
            for (int i = 0; i < 2; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (g_ftManager->isValidEntryId(entryId)) {
                    values[i] = static_cast<u32>(g_ftManager->getOwner(entryId)->getLog().m_logDataAccesser.getFloat(2, 0));
                }
            }
            if (values[0] == values[1]) {
                result->m_winningPlayer = randi(2);
            } else {
                result->m_winningPlayer = values[0] < values[1];
            }
        } else {
            // Two players (or teams) throw in turn, twice each.
            int team = melee->m_meleeInitData.m_homerunTeamA;
            int round = melee->m_meleeInitData.m_homerunTeamB;
            int index;
            switch (team) {
            case 0:
                exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD0->m_characterKind));
                index = round;
                break;
            case 1:
                exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD4->m_characterKind));
                index = round + 2;
                break;
            default:
                return;
            }
            melee->m_meleeInitData.m_homerunScores[index] = stage->getScoreU32();
            if (static_cast<u32>(melee->m_meleeInitData.m_homerunTeamA) == 1 && round == 1) {
                u32* scores = melee->m_meleeInitData.m_homerunScores;
                best0 = scores[1];
                if (scores[0] > best0) {
                    best0 = scores[0];
                }
                best1 = scores[3];
                if (scores[2] > best1) {
                    best1 = scores[2];
                }
                if (!unk75) {
                    if (melee->m_playersInitData[0].m_0x3E_7) {
                        u32 kind = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD0->m_characterKind));
                        if (best0 > record->m_charaNumData[kind].m_selCharView.unk10) {
                            record->m_charaNumData[kind].m_selCharView.unk10 = best0;
                        }
                    }
                    if (melee->m_playersInitData[1].m_0x3E_7) {
                        u32 kind = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD4->m_characterKind));
                        if (best1 > record->m_charaNumData[kind].m_selCharView.unk10) {
                            record->m_charaNumData[kind].m_selCharView.unk10 = best1;
                        }
                    }
                    if (isClearGetterOpen(13) == true && (best0 >= 9000 || best1 >= 9000)) {
                        fn_80052AC0(0xB7, 1);
                    }
                }
                isSaveReplay = true;
                if (best0 == best1) {
                    result->m_winningPlayer = randi(2);
                } else {
                    result->m_winningPlayer = best0 < best1;
                }
            }
        }
        if (unk75 == true) {
            isSaveReplay = false;
        }
        if (isSaveReplay == true && canSaveReplay() == true) {
            unk2C_b1 = false;
            startSaveReplay();
            fn_27_2485A8(this);
            m_state = 4;
        } else {
            m_state = 5;
        }
        break;
    }
    case 4:
        if (fn_27_2485A8(this)) {
            unk2C_b1 = true;
            m_state = 5;
        }
        break;
    case 5:
        break;
    }
}

// Gives the stage and the HUD the best distances so far.
void stOperatorRuleTimeHomerun::startOperator() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmGlobalRecord* record;
    stHomerun* stage;
    if (!melee) {
        return;
    }
    stage = static_cast<stHomerun*>(g_Stage);
    if (!stage) {
        return;
    }
    record = g_GameGlobal->m_record;
    if (!record) {
        return;
    }
    // The best distance of each player, then the better of the two.
    float best[3];
    best[0] = best[1] = best[2] = 0.0f;
    g_cmAIController->unk94_10 = 0;
    stage->setReadyGo(true);
    unk124 = true;
    if (melee->m_meleeInitData.m_isHomerunSingle) {
        u32 kind = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(unkD0->m_characterKind));
        best[0] = static_cast<float>(record->m_charaNumData[kind].m_selCharView.unk10) / 10.0f;
        stage->setScoreBest(0, best[0]);
    } else if (melee->m_meleeInitData.m_isHomerunCombi) {
        u8 gameMode = melee->m_meleeInitData.m_gameMode;
        if (gameMode == 9) {
            best[0] = static_cast<float>(record->m_pairRecord.scores[2]) / 10.0f;
            stage->setScoreBestCombi(best[0]);
        } else if (gameMode == 0x12) {
            best[0] = static_cast<float>(record->m_onlinePairRecord.scores[1]) / 10.0f;
            stage->setScoreBestCombi(best[0]);
        }
    } else {
        u32* scores = melee->m_meleeInitData.m_homerunScores;
        best[0] = scores[0] > scores[1] ? static_cast<float>(scores[0]) / 10.0f : static_cast<float>(scores[1]) / 10.0f;
        if (scores[2] > scores[3]) {
            best[1] = static_cast<float>(scores[2]) / 10.0f;
        } else {
            best[1] = static_cast<float>(scores[3]) / 10.0f;
        }
        if (!melee->m_playersInitData[0].m_0x3E_7) {
            best[0] = -1.0f;
        }
        if (!melee->m_playersInitData[1].m_0x3E_7) {
            best[1] = -1.0f;
        }
        if (best[0] > best[1]) {
            best[2] = best[0];
        } else {
            best[2] = best[1];
        }
        int kind0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(melee->m_playersInitData[0].m_characterKind));
        int kind1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(melee->m_playersInitData[1].m_characterKind));
        if (kind0 != kind1) {
            u32 record0 = record->m_charaNumData[kind0].m_selCharView.unk10;
            if (10.0f * best[0] < static_cast<float>(record0)) {
                best[0] = static_cast<float>(record0) / 10.0f;
            }
            u32 record1 = record->m_charaNumData[kind1].m_selCharView.unk10;
            if (10.0f * best[1] < static_cast<float>(record1)) {
                best[1] = static_cast<float>(record1) / 10.0f;
            }
        } else {
            if (10.0f * best[2] > static_cast<float>(record->m_charaNumData[kind0].m_selCharView.unk10)) {
                best[0] = best[2];
                best[1] = best[2];
            } else {
                best[0] = static_cast<float>(record->m_charaNumData[kind0].m_selCharView.unk10) / 10.0f;
                best[1] = static_cast<float>(record->m_charaNumData[kind1].m_selCharView.unk10) / 10.0f;
            }
        }
        if (!melee->m_playersInitData[0].m_0x3E_7) {
            best[0] = -1.0f;
        }
        if (!melee->m_playersInitData[1].m_0x3E_7) {
            best[1] = -1.0f;
        }
        stage->setScoreBest(0, best[0]);
        stage->setScoreBest(1, best[1]);
        int team = melee->m_meleeInitData.m_homerunTeamA;
        int round = melee->m_meleeInitData.m_homerunTeamB;
        int turn;
        if (team == 0 && round == 0) {
            turn = 0;
        }
        if (team == 1 && round == 0) {
            turn = 1;
        }
        if (team == 0 && round == 1) {
            turn = 2;
        }
        if (team == 1 && round == 1) {
            turn = 3;
        }
        switch (turn) {
        case 0:
            break;
        case 1:
            fn_800DCDD4(g_IfMngr, 0, static_cast<float>(scores[0]) / 10.0f, 0);
            break;
        case 2:
            fn_800DCDD4(g_IfMngr, 0, static_cast<float>(scores[0]) / 10.0f, 0);
            fn_800DCDD4(g_IfMngr, 1, static_cast<float>(scores[2]) / 10.0f, 1);
            break;
        case 3:
            fn_800DCDD4(g_IfMngr, 0, static_cast<float>(scores[0]) / 10.0f, 0);
            fn_800DCDD4(g_IfMngr, 1, static_cast<float>(scores[2]) / 10.0f, 1);
            fn_800DCDD4(g_IfMngr, 2, static_cast<float>(scores[1]) / 10.0f, 0);
            break;
        }
    }
    stOperatorRuleTime::startOperator();
}

bool stOperatorRuleTimeHomerun::isSuddenDeath() {
    return false;
}

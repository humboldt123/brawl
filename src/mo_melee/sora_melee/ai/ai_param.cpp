#include <ai/ai_act.h>
#include <ai/ai_cl_block.h>
#include <ai/ai_ip_buf.h>
#include <ai/ai_mgr.h>
#include <ai/ai_param.h>
#include <ai/ai_stat.h>
#include <mt/mt_prng.h>
#include <nw4r/ut/ut_algorithm.h>

// aiParam: reads the per-character AI tuning (sizes, jump reach, attack flags).

static inline int aiClampRank(int rank) {
    rank = (s8)rank > 0 ? rank : 0;
    int value = 100;
    if ((s8)rank < 100) {
        value = rank;
    }
    return value;
}

static inline float aiRankToRate(u8 rank) {
    float rate = (s8)rank - 20;
    rate *= 0.5f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 30.0f) {
        rate = 30.0f;
    }
    return rate;
}

aiParam::aiParam() {
    m_par = NULL;
    m_atkData = NULL;
    m_rank = aiClampRank(100);
    m_rankRate = aiRankToRate(m_rank);
    m_disableCmds = 0;
}

// Blends the working parameters 0x14-0x7E between the rank 100 and rank 0 sets of m_par by the rank, then applies
// the rank < 40 overrides and the per-stage adjustments. HYPOTHESIS: the meaning of the blended fields.
void aiParam::par_work_update() {
    aiParData* par = m_par;
    const s8& rank = m_rank;
    float r = 0.01f * rank;
    float rl = 1.0f - r;
    m_workF14[0] = par->m_hiF10[0] * r + par->m_loF70[0] * rl;
    m_workF14[1] = par->m_hiF10[1] * r + par->m_loF70[1] * rl;
    m_workF14[5] = par->m_hiF2C[0] * r + par->m_loF8C[0] * rl;
    m_workF14[6] = par->m_hiF2C[1] * r + par->m_loF8C[1] * rl;
    m_workF14[7] = par->m_hiF38 * r + par->m_loF98 * rl;
    m_workF14[8] = par->m_hiF40[0] * r + par->m_loFA0[0] * rl;
    m_workF14[9] = 0.01f * (par->m_hiB6B[3] * r + par->m_loBCB[3] * rl);
    m_workF14[10] = par->m_hiF40[1] * r + par->m_loFA0[1] * rl;
    m_workF14[11] = par->m_hiF40[2] * r + par->m_loFA0[2] * rl;
    m_workH54[0] = par->m_hiH34[0] * r + par->m_loH94[0] * rl;
    m_workH54[1] = par->m_hiH34[1] * r + par->m_loH94[1] * rl;
    m_workB58[0] = par->m_hiB6B[0] * r + par->m_loBCB[0] * rl;
    m_workB58[1] = par->m_hiB6B[1] * r + par->m_loBCB[1] * rl;
    if (rank < 40) {
        m_workB58[2] = par->m_loBCB[2];
        m_workF14[2] = par->m_loF80[0];
        m_workF14[3] = par->m_loFA0[3];
        m_workF14[4] = par->m_loF80[1];
    } else {
        m_workB58[2] = par->m_hiB6B[2];
        m_workF14[2] = par->m_hiF20[0];
        m_workF14[3] = par->m_hiF40[3];
        m_workF14[4] = par->m_hiF20[1];
    }
    switch (g_aiMgr->m_stageKind) {
    case Stages::Jungle:
        if (m_workF14[2] < 70.0f) {
            m_workF14[2] += 10.0f;
        }
        if (m_workF14[3] < 90.0f) {
            m_workF14[3] += 10.0f;
        }
        break;
    case Stages::MarioPast:
        if (m_workF14[4] < 90.0f) {
            m_workF14[4] += 30.0f;
        }
        break;
    }
    par = m_par;
    float inv = 1.0f - r;
    m_workB44[0] = par->m_loB78[0] * inv + par->m_hiB18[0] * r;
    m_workB44[1] = par->m_loB78[1] * inv + par->m_hiB18[1] * r;
    m_workB44[2] = par->m_loB78[2] * inv + par->m_hiB18[2] * r;
    m_workB44[3] = par->m_loB78[3] * inv + par->m_hiB18[3] * r;
    m_reactBase = par->m_loB78[4] * inv + par->m_hiB18[4] * r;
    m_reactRand = par->m_loB78[5] * inv + par->m_hiB18[5] * r;
    m_reactExtra = par->m_loB78[6] * inv + par->m_hiB18[6] * r;
    m_reactExtraRate = par->m_loB78[7] * inv + par->m_hiB18[7] * r;
    m_workB4C[0] = par->m_loB88[0] * inv + par->m_hiB28[0] * r;
    m_workB4C[1] = par->m_loB88[1] * inv + par->m_hiB28[1] * r;
    m_workB4C[2] = par->m_loB88[2] * inv + par->m_hiB28[2] * r;
    m_workB4C[3] = par->m_loB88[3] * inv + par->m_hiB28[3] * r;
    m_workB4C[4] = par->m_loB9C[0] * inv + par->m_hiB3C[0] * r;
    m_workB4C[5] = par->m_loB9C[1] * inv + par->m_hiB3C[1] * r;
    m_workB4C[6] = par->m_loB9C[2] * inv + par->m_hiB3C[2] * r;
    m_workB4C[7] = par->m_loB9C[3] * inv + par->m_hiB3C[3] * r;
    m_targetNearRate = par->m_hiTargetB[0] * r + par->m_loTargetB[0] * rl;
    m_targetDamageRate = par->m_hiTargetB[1] * r + par->m_loTargetB[1] * rl;
    m_targetLowDamageRate = par->m_hiTargetB[2] * r + par->m_loTargetB[2] * rl;
    m_targetStockRate = par->m_hiTargetB[3] * r + par->m_loTargetB[3] * rl;
    m_targetFewStockRate = par->m_hiTargetB[4] * r + par->m_loTargetB[4] * rl;
    m_targetAttackerRate = par->m_hiTargetB[5] * r + par->m_loTargetB[5] * rl;
    m_targetOffstageRate = par->m_hiTargetB[6] * r + par->m_loTargetB[6] * rl;
    m_targetRandomRate = par->m_hiTargetB[7] * r + par->m_loTargetB[7] * rl;
    m_targetFarDist = par->m_hiTargetF[0] * r + par->m_loTargetF[0] * rl;
    m_targetNearDist = par->m_hiTargetF[1] * r + par->m_loTargetF[1] * rl;
    m_targetDamageLo = par->m_hiTargetH[0] * r + par->m_loTargetH[0] * rl;
    m_targetDamageHi = par->m_hiTargetH[1] * r + par->m_loTargetH[1] * rl;
    m_targetLowDamageLo = par->m_hiTargetH[2] * r + par->m_loTargetH[2] * rl;
    m_targetLowDamageHi = par->m_hiTargetH[3] * r + par->m_loTargetH[3] * rl;
    m_targetStockLo = par->m_hiTargetB2[0] * r + par->m_loTargetB2[0] * rl;
    m_targetStockHi = par->m_hiTargetB2[1] * r + par->m_loTargetB2[1] * rl;
    m_targetFewStockLo = par->m_hiTargetB2[2] * r + par->m_loTargetB2[2] * rl;
    m_targetFewStockHi = par->m_hiTargetB2[3] * r + par->m_loTargetB2[3] * rl;
    m_targetHumanRate = par->m_hiTargetB2[4] * r + par->m_loTargetB2[4] * rl;
    m_targetTimeLeadRate = par->m_hiTargetB2[5] * r + par->m_loTargetB2[5] * rl;
    m_targetCoinLeadRate = par->m_hiTargetB2[6] * r + par->m_loTargetB2[6] * rl;
    m_targetTimeLeadLo = par->m_hiTargetB2[7] * r + par->m_loTargetB2[7] * rl;
    m_targetTimeLeadHi = par->m_hiTargetB2[8] * r + par->m_loTargetB2[8] * rl;
    m_targetCoinLeadLo = par->m_hiTargetB2[9] * r + par->m_loTargetB2[9] * rl;
    m_targetCoinLeadHi = par->m_hiTargetB2[10] * r + par->m_loTargetB2[10] * rl;
}

void aiParam::setRank(int rank, u32 force, int update) {
    if ((s8)m_rank != (s8)rank || force == 1) {
        int r = (s8)rank > 0 ? rank : 0;
        m_rank = (s8)r < 100 ? r : 100;
        m_rankRate = aiRankToRate(m_rank);
        if (m_par != NULL && update != 0) {
            par_work_update();
        }
    }
}

// Picks an action: a situation entry of the situation kind is chosen with select_situation; a single action is
// taken with the chance of its rank-weighted ratio, otherwise one of up to 64 actions is drawn by ratio. If none is
// left the next entries are tried; then the action is adjusted for the CPU level, the stage edges and the state.
// HYPOTHESIS: the meaning of the action ids and of the stat flags.
u32 aiParam::select_action(int situation, aiChrIdx* chr, aiChrIdx* target, u16 flags, aiAct* act, int unk) {
    aiStat* stat = aiMgr::get_aiStat(chr);
    if (!aiChrIdx::IsValid(target)) {
        return 0x10;
    }
    int start;
    int end;
    switch (situation) {
    case 0:
        start = m_par->m_situationRange[0][0];
        end = m_par->m_situationRange[0][1];
        break;
    case 2:
        start = m_par->m_situationRange[2][0];
        end = m_par->m_situationRange[2][1];
        break;
    case 1:
        start = m_par->m_situationRange[1][0];
        end = m_par->m_situationRange[1][1];
        break;
    }
    u32 id;
    int sit;
    u8 ratios[64];
    while (true) {
        sit = select_situation(start, end, chr, target);
        u8* entry = (u8*)m_par + m_par->m_situationList[sit];
        if (entry[3] <= 1) {
            u16 actId = *(u16*)(entry + 8);
            switch (actId) {
            case 0x1080:
                if (!(flags & 2)) {
                    actId = 0x2050;
                }
                break;
            }
            s8 rank = m_rank;
            float roll = 100.0f * randf();
            if (((tag_AI_PAR_ACT*)(entry + 4))->getRatio(rank, 0.01f * rank * act->getSelActRatioRate(actId)) >= roll && stat->ai_chk_useless_action(this, target, actId, flags, act) == 0) {
                id = actId;
            } else {
                id = 0;
            }
        } else {
            int count = entry[3];
            int n = count < 64 ? count : 64;
            float total = 0.0f;
            int i;
            for (i = 0; i < n; i++) {
                u16 actId = *(u16*)(entry + 8 + i * 6);
                switch (actId) {
                case 0x1080:
                    if (!(flags & 2)) {
                        actId = 0x2050;
                    }
                    break;
                }
                if (stat->ai_chk_useless_action(this, target, actId, flags, act) != 0) {
                    ratios[i] = 0;
                } else {
                    s8 rank = m_rank;
                    ratios[i] = ((tag_AI_PAR_ACT*)(entry + 4 + i * 6))->getRatio(rank, 0.01f * rank * act->getSelActRatioRate(actId));
                    total += ratios[i];
                }
            }
            total *= randf();
            for (i = 0; i < n - 1; i++) {
                total -= ratios[i];
                if (total <= 0.0f) {
                    break;
                }
            }
            id = *(u16*)(entry + 8 + i * 6);
            switch (id) {
            case 0x1080:
                if (!(flags & 2)) {
                    id = 0x2050;
                }
                break;
            }
        }
        if (id != 0 || sit >= end) {
            break;
        }
        start = sit + 1;
    }
    if (id == 0) {
        id = 0x3010;
    } else if ((id & 0x7FF0) == 0x30 && (!(flags & 1) || m_rank < 25)) {
        id -= 0x10;
    } else if (id == 0x10F0) {
        aiStat* targetStat = aiMgr::get_aiStat(target);
        if (!(targetStat->m_flags & 0x20000) && targetStat->m_situation == 6 && enum_act_list_id(9, 0) != 0) {
            id = 0x1170;
        }
    } else if ((id & 0x7FF0) == 0x70) {
        float dir = id == 0x71 ? stat->m_lr : -stat->m_lr;
        if (dir > 0.0f) {
            if (stat->m_pos.m_x > g_aiMgr->m_areaRight - 40.0f) {
                id = id == 0x71 ? 0x72 : 0x71;
            }
        } else if (stat->m_pos.m_x < 40.0f + g_aiMgr->m_areaLeft) {
            id = id == 0x71 ? 0x72 : 0x71;
        }
    } else if (stat->m_flags & 0x100) {
        if (id == 0x2050) {
            id = 0x1080;
        }
    } else if (id == 0x1080) {
        float rate = act->m_defendAirRate;
        if (rate > 0.0f && randf() < rate) {
            id = 0x2050;
        }
    } else if (id == 0x3010) {
        if (randf() < 0.2f) {
            id = 0x30E0;
        }
    }
    return id;
}

int aiParam::select_situation(int start, int end, aiChrIdx* chr, aiChrIdx* target) {
    int i;
    int skip = 0;
    for (i = start; i < end; i++) {
        u8* entry = (u8*)m_par + m_par->m_situationList[i];
        if (skip > 0) {
            if (entry[2] & 8) {
                skip--;
            }
            if (skip > 0) {
                if (entry[3] == 0) {
                    skip++;
                }
                continue;
            }
        }
        int result;
        u8 flags;
        for (u32 j = 0; j < 2; j++) {
            result = chk_situation(entry[j], chr, target);
            if (j == 0) {
                flags = entry[2];
                if (flags & 1) {
                    result = !result;
                }
            } else {
                flags = entry[2];
                if (flags & 2) {
                    result = !result;
                }
            }
            if (result) {
                if (flags & 4) {
                    break;
                }
            } else if (!(flags & 4)) {
                break;
            }
        }
        if (entry[3] == 0) {
            if (!result) {
                skip = 1;
            }
        } else if (result) {
            break;
        }
    }
    return i;
}

// Binds the parameter block of a character's AI pac. The attack data is only taken when its block starts with the
// "ATKD" tag.
void aiParam::init_par(aiParData* par, int kind, char* atkData) {
    if (kind == -1 || par == NULL) {
        m_par = NULL;
        m_atkData = NULL;
        return;
    }
    m_par = par;
    m_atkData = NULL;
    if (atkData != NULL && atkData[0] == 'A' && atkData[1] == 'T' && atkData[2] == 'K' && atkData[3] == 'D') {
        m_atkData = atkData;
        get_motnum_chr((ftKind)kind);
    }
    par_work_update();
}

bool aiParam::check_revision(char* data) {
    if (data != NULL && data[0] == 'A' && data[1] == 'I' && data[2] == 'P' && data[3] == 'D'
        && *(u32*)(data + 4) == 12) {
        return true;
    }
    return false;
}

float aiParam::get_down_atk_r(aiChrIdx* chr) {
    if (!aiChrIdx::IsPlayer(chr)) {
        return aiMgr::getAiReferPar(0)->m_downAtkRate;
    }
    return aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind)->m_downAtkRate;
}

u8 aiParam::get_down_atk_f(aiChrIdx* chr) {
    if (!aiChrIdx::IsPlayer(chr)) {
        return aiMgr::getAiReferPar(0)->m_downAtkFlag;
    }
    return aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind)->m_downAtkFlag;
}

float aiParam::get_cliff_atk_r(aiChrIdx* chr) {
    if (!aiChrIdx::IsPlayer(chr)) {
        return aiMgr::getAiReferPar(0)->m_cliffAtkRate;
    }
    return aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind)->m_cliffAtkRate;
}

u8 aiParam::get_cliff_atk_f(aiChrIdx* chr) {
    if (!aiChrIdx::IsPlayer(chr)) {
        return aiMgr::getAiReferPar(0)->m_cliffAtkFlag;
    }
    return aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind)->m_cliffAtkFlag;
}

float aiParam::get_width(aiChrIdx* chr) {
    if (aiChrIdx::IsPlayer(chr)) {
        float scale = aiMgr::get_aiStat(chr)->m_scale.m_x;
        aiReferPar* par = aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind);
        return par->m_width * scale;
    }
    float scale = aiMgr::get_aiStat(chr)->m_scale.m_x;
    aiReferPar* par = aiMgr::getAiReferPar(0);
    return par->m_width * scale;
}

float aiParam::get_height(aiChrIdx* chr) {
    if (aiChrIdx::IsPlayer(chr)) {
        float scale = aiMgr::get_aiStat(chr)->m_scale.m_y;
        aiReferPar* par = aiMgr::getAiReferPar(aiMgr::get_aiStat(chr)->m_chrKind);
        return par->m_height * scale;
    }
    float scale = aiMgr::get_aiStat(chr)->m_scale.m_y;
    aiReferPar* par = aiMgr::getAiReferPar(0);
    return par->m_height * scale;
}

// Whether condition `kind` of a situation entry (or of a script's if command) holds for the character and its target.
// HYPOTHESIS: the meaning of the conditions.
int aiParam::chk_situation(u8 kind, aiChrIdx* chr, aiChrIdx* targetIdx) {
    aiStat* stat = aiMgr::get_aiStat(chr);
    int result = 0;
    aiStat* target = aiMgr::get_aiStat(targetIdx);
    Vec3f pos = target->m_pos;
    float range = stat->get_range(0.0f, targetIdx);
    float distance = stat->get_distance(0.0f, targetIdx);
    switch (kind) {
        case 0:
            result = 1;
            break;
        case 1:
            if (target->chk_over_ground() == 0 && target->m_situation != 8) {
                AiClBlock* floor = stat->m_floor;
                if (!(target->m_pos.m_x > 10.0f + floor->m_edgeL.m_x) || !(target->m_pos.m_x < floor->m_edgeR.m_x - 10.0f) ||
                    !(target->m_pos.m_y < floor->m_top - 10.0f)) {
                    result = 1;
                }
            }
            break;
        case 2: {
            float height = pos.m_y - stat->m_pos.m_y;
            if (height > 1.0f) {
                if (height > 30.0f && height < 80.0f) {
                    result = 1;
                } else if (height > 15.0f && (target->m_flags & 1) && target->m_situation == 5) {
                    result = 1;
                } else if (target->m_floor != stat->m_floor) {
                    if (!(target->m_flags & 1)) {
                        result = 1;
                    } else if (g_aiMgr->m_stageKind == Stages::MarioPast && pos.m_y > 90.0f) {
                        result = 1;
                    }
                }
            }
            break;
        }
        case 3:
            if (!(stat->m_flags & 1) && target->m_floor != stat->m_floor && pos.m_y - stat->m_pos.m_y < -5.0f &&
                target->chk_over_ground() != 0 && (g_aiMgr->m_stageKind != Stages::MarioPast || !(stat->m_pos.m_y > 90.0f))) {
                if (pos.m_y - stat->m_pos.m_y < -18.0f) {
                    result = 1;
                } else if (!(target->m_flags & 1)) {
                    float height = m_workF14[3] * (0.2f + 0.8f * stat->m_scale.m_y);
                    float width = m_workF14[4] * (0.2f + 0.8f * stat->m_scale.m_x);
                    if (g_aiMgr->chk_goto_blk(stat->m_floor, target->m_floor, stat->m_pos.m_x, width, height, -1)) {
                        result = 1;
                    }
                }
            }
            break;
        case 4:
            if (range >= m_workF14[0]) {
                result = 1;
            }
            break;
        case 5:
            if (range < m_workF14[0] && range >= m_workF14[1]) {
                result = 1;
            }
            break;
        case 6:
            if (range < m_workF14[1] && range >= 0.0f) {
                result = 1;
            }
            break;
        case 19: {
            float nearRange = m_workF14[1];
            if (range < 0.5f * nearRange && range >= 0.0f) {
                result = 1;
            }
            break;
        }
        case 20: {
            float nearRange = m_workF14[1];
            if (nw4r::ut::Abs(range) < 0.5f * nearRange) {
                result = 1;
            }
            break;
        }
        case 7:
            if (range < 0.0f) {
                result = 1;
            }
            break;
        case 8:
            if (distance >= m_workF14[0]) {
                result = 1;
            }
            break;
        case 23: {
            float nearRange = m_workF14[1];
            if (distance < 0.5f * nearRange) {
                result = 1;
            }
            break;
        }
        case 9:
            if (stat->m_floor == target->m_floor) {
                result = 1;
            }
            break;
        case 10:
            if (target->m_situation == 4 || target->m_situation == 6) {
                result = 1;
            }
            break;
        case 26:
            if (target->m_situation == 5) {
                result = 1;
            }
            break;
        case 27:
            if (target->m_situation == 14) {
                result = 1;
            }
            break;
        case 11:
            if (stat->m_unkA8 > 0 && stat->m_situation != 14) {
                result = 1;
            }
            break;
        case 12:
            if (stat->m_chrKind == 0 && !stat->chk_chr_stat(1, -1) && stat->chk_over_ground() == 0 && stat->m_situation != 14) {
                result = 1;
            }
            break;
        case 13:
            if (stat->m_flags & 4) {
                result = 1;
            }
            break;
        case 14:
            switch (stat->m_chrKind) {
                case 29:
                case 30:
                case 31:
                    if (stat->chk_chr_stat(1, -1)) {
                        result = 1;
                    }
                    break;
            }
            break;
        case 15:
            if (!stat->chk_chr_stat(1, 27)) {
                result = 1;
            }
            break;
        case 16:
            switch (stat->m_chrKind) {
                case 22:
                    if (!stat->chk_chr_stat(1, -1)) {
                        result = 1;
                    }
                    break;
                case 23:
                    if (!stat->chk_chr_stat(1, -1)) {
                        result = 1;
                    }
                    break;
                case 29:
                    if (!stat->chk_chr_stat(2, -1)) {
                        result = 1;
                    }
                    break;
            }
            break;
        case 17:
            if ((stat->m_flags & 1) && stat->m_speed.m_y < 0.0f) {
                result = 1;
            }
            break;
        case 18:
            if (stat->m_flags & 1) {
                result = 1;
            }
            break;
        case 21:
            if (stat->chk_over_ground1(chr) == 0) {
                float floorRange = stat->get_range_floor(stat->m_lr, &stat->m_pos);
                if (floorRange > -35.0f && floorRange < -10.0f) {
                    AiClBlock* floor = stat->m_floor;
                    if (stat->m_pos.m_y > floor->m_box.m_unk4 - 10.0f &&
                        ((stat->m_pos.m_x < floor->m_box.m_unk1 && stat->m_speed.m_x > -0.5f) ||
                         (stat->m_pos.m_x > floor->m_box.m_unk3 && stat->m_speed.m_x < 0.5f))) {
                        result = 1;
                    }
                }
            }
            break;
        case 22:
            if (stat->chk_chr_stat(1, 12)) {
                result = 1;
            }
            break;
        case 24:
            if (chk_situation(18, chr, targetIdx) == 0 && chk_situation(1, chr, targetIdx) == 0 &&
                chk_situation(4, chr, targetIdx) == 0 && chk_situation(2, chr, targetIdx) != 0 &&
                chk_situation(9, chr, targetIdx) != 0) {
                result = 1;
            }
            break;
        case 25:
            if (stat->chk_chr_stat(8, 46)) {
                result = 1;
            }
            break;
        case 28:
            if (g_aiMgr->chkChildOptionMd(chr->m_idx)) {
                result = 1;
            }
            break;
        case 29:
            if (!stat->chk_chr_stat(4, 27)) {
                result = 1;
            }
            break;
    }
    return result;
}

// Whether action `id` makes no sense now (own state, target, the CPU type's flags). act may be NULL.
// HYPOTHESIS: the parameter names and the meaning of the flags and of the action ids.
int aiStat::ai_chk_useless_action(aiParam* param, aiChrIdx* targetIdx, int id, u32 flags, aiAct* act) {
    aiStat* target = aiMgr::get_aiStat(targetIdx);
    if (!(flags & 1)) {
        switch (id & 0x7FF0) {
            case 0x1090:
                return 1;
        }
    }
    if (!(flags & 2)) {
        if (!((u32)id == 0x603B && (m_chrKind == 29 || m_chrKind == 30 || m_chrKind == 31))) {
            if (((u32)id & 0xF000) == 0x1000 || ((u32)id & 0xF000) == 0x6000) {
                return 1;
            }
            switch (id & 0x7FF0) {
                case 0x2020:
                case 0x2030:
                case 0x3030:
                    return 1;
            }
        }
    } else {
        if (!(flags & 4)) {
            switch (id & 0x7FF0) {
                case 0x1070:
                case 0x1080:
                    return 1;
            }
        }
        if (!(flags & 0x10)) {
            switch (id & 0x7FF0) {
                case 0x1050:
                    return 1;
            }
        }
    }
    if (!(flags & 8)) {
        switch (id & 0x7FF0) {
            case 0x1070:
                return 1;
        }
    }
    if (m_unkA8 <= 0) {
        switch (id & 0x7FF0) {
            case 0x50:
            case 0x80:
            case 0x1070:
                return 1;
        }
    }
    if (!(flags & 0x20) || m_unkDC < 20.0f || target->m_situation == 9 || target->m_situation == 4 || target->m_situation == 5) {
        switch (id & 0x7FF0) {
            case 0x3020:
                return 1;
        }
    }
    if (!(flags & 0x200)) {
        switch (id & 0x7FF0) {
            case 0x70:
                return 1;
        }
    }
    if ((m_flags & 0x80) || (m_flags & 0x100)) {
        switch (id) {
            case 0x21:
            case 0x31:
            case 0x55:
            case 0x1040:
            case 0x1050:
            case 0x10D0:
            case 0x3030:
                return 1;
        }
    }
    if (m_flags & 1) {
        switch (id & 0x7FF0) {
            case 0x20:
            case 0x30:
            case 0x40:
            case 0x70:
            case 0x10A0:
            case 0x3010:
            case 0x3020:
            case 0x3030:
            case 0x3040:
            case 0x3050:
                return 1;
        }
    }
    if (chk_over_ground() == 0) {
        switch (id) {
            case 0x10A0:
                return 1;
            case 0x1140:
                if (m_unkA8 < 1) {
                    return 1;
                }
                break;
            case 0x2020: {
                AiClBlock* floor = m_floor;
                if (m_pos.m_x < floor->m_box.m_unk1) {
                    if (m_pos.m_y < 10.0f + floor->m_box.m_unk2) {
                        return 1;
                    }
                } else if (m_pos.m_y < 10.0f + floor->m_box.m_unk4) {
                    return 1;
                }
                break;
            }
        }
    }
    if (target->chk_over_ground() == 0) {
        switch (id) {
            case 0x80:
                return 1;
        }
    }
    if (target->m_status == 0xBE) {
        if (((u32)id & 0xF000) == 0x1000) {
            return 1;
        }
        switch (id & 0x7FF0) {
            case 0x50:
                return 1;
        }
    }
    if (chk_chr_stat(2, 18)) {
        switch (id) {
            case 0x1140:
            case 0x10A0:
                return 1;
        }
    }
    if (!aiChrIdx::IsPlayer(targetIdx)) {
        switch (id) {
            case 0x3080:
            case 0x10F0:
            case 0x1060:
            case 0x30B0:
            case 0x3090:
                return 1;
        }
        if (g_aiMgr->m_stageKind == Stages::WarioWare) {
            switch (id) {
                case 0x3020:
                case 0x1110:
                case 0x10A0:
                case 0x71:
                case 0x72:
                case 0x3010:
                case 0x1160:
                case 0x3050:
                case 0x3040:
                case 0x3030:
                case 0x30A0:
                case 0x3060:
                    return 1;
            }
        }
    }
    switch (id) {
        case 0x22:
        case 0x32: {
            // BYTES: each range is read before the call it is compared with.
            float range = param->m_workF14[1];
            if (!(get_range(0.0f, targetIdx) > range)) {
                range = param->m_workF14[1];
                if (get_range_floor(-get_lr_tgt(targetIdx), &m_pos) < range) {
                    return 1;
                }
            }
            break;
        }
        case 0x21:
        case 0x31: {
            float range = param->m_workF14[0];
            if (get_range_floor(-get_lr_tgt(targetIdx), &m_pos) < range) {
                return 1;
            }
            break;
        }
        case 0x10F0:
            if (!(target->m_flags & 0x20000) && (target->m_situation != 6 || param->enum_act_list_id(9, 0) == 0)) {
                return 1;
            }
            if (act != NULL && ((u32)id == act->m_id || (u32)id == act->m_prevId)) {
                return 1;
            }
            break;
        case 0x3030:
            if (m_flags & 4) {
                return 1;
            }
            break;
        case 0x3060:
            if (m_status == 0x49) {
                return 1;
            }
            break;
    }
    return 0;
}

float aiParam::get_air_high(aiChrIdx* chr) {
    aiStat* stat = aiMgr::get_aiStat(chr);
    float high;
    if (!aiChrIdx::IsPlayer(chr)) {
        high = (stat->m_scale.m_y * 0.8f + 0.2f) * (aiMgr::getAiReferPar(0)->m_airHigh - 3.0f);
    } else {
        high = (stat->m_scale.m_y * 0.8f + 0.2f) * (aiMgr::getAiReferPar(stat->m_chrKind)->m_airHigh - 3.0f);
    }
    return high;
}

float aiParam::get_air_length(aiChrIdx* chr) {
    aiStat* stat = aiMgr::get_aiStat(chr);
    float length;
    if (!aiChrIdx::IsPlayer(chr)) {
        length = (stat->m_scale.m_x * 0.8f + 0.2f) * (aiMgr::getAiReferPar(0)->m_airLength - 3.0f);
    } else {
        length = (stat->m_scale.m_x * 0.8f + 0.2f) * (aiMgr::getAiReferPar(stat->m_chrKind)->m_airLength - 3.0f);
    }
    return length;
}

float aiParam::get_jump_high(aiJumpPar* par, aiStat* stat) {
    return par->m_jumpHigh * (stat->m_scale.m_y * 0.8f + 0.2f);
}

float aiParam::get_jump_high_sp(aiJumpPar* par, aiStat* stat) {
    return par->m_jumpHighSp * (stat->m_scale.m_y * 0.8f + 0.2f);
}

float aiParam::get_jump_length(aiJumpPar* par, aiStat* stat) {
    return par->m_jumpLength * (stat->m_scale.m_x * 0.8f + 0.2f);
}

void aiParam::set_disable_cmd(int cmd) {
    if ((u32)cmd >= 0x16) {
        return;
    }
    m_disableCmds |= 1 << cmd;
}

// HYPOTHESIS: inverse of ai_act_id2cmd, inlined by the callers (cmd 0-12 -> 0x6031.., 13-21 -> 0x6034..).
static inline int ai_cmd2act_id(int cmd) {
    if (cmd >= 0) {
        if (cmd < 13) {
            return cmd + 0x6031;
        }
        if (cmd < 0x16) {
            return cmd + 0x6034;
        }
    }
    return 0;
}

u16 aiParam::get_act_list_id(int list, u8* hold, u8* mode, u8* param, bool unk) {
    if (list >= 0 && (u32)list < NumActLists && m_par->m_actList[list] != 0) {
        tag_AI_PAR_ACT_LIST* act = (tag_AI_PAR_ACT_LIST*)((char*)m_par + m_par->m_actList[list]);
        int num = 0;
        float total = 0.0f;
        float highRate = 0.01f * m_rank;
        float lowRate = 1.0f - highRate;
        // BYTES: each loop is written out twice, with and without the m_disableCmds test (the original has both copies).
        if (m_disableCmds != 0) {
            for (; act->m_cmd != 0; act++) {
                if ((m_disableCmds & (1 << (act->m_cmd - 1))) == 0) {
                    num++;
                    total += act->m_ratioHigh * highRate + act->m_ratioLow * lowRate;
                }
            }
        } else {
            for (; act->m_cmd != 0; act++) {
                num++;
                total += act->m_ratioHigh * highRate + act->m_ratioLow * lowRate;
            }
        }
        if (num > 0) {
            total *= randf();
            act = (tag_AI_PAR_ACT_LIST*)((char*)m_par + m_par->m_actList[list]);
            if (m_disableCmds != 0) {
                for (; act[1].m_cmd != 0; act++) {
                    if ((m_disableCmds & (1 << (act->m_cmd - 1))) == 0) {
                        total -= act->m_ratioHigh * highRate + act->m_ratioLow * lowRate;
                        if (total <= 0.0f) {
                            break;
                        }
                    }
                }
            } else {
                for (; act[1].m_cmd != 0; act++) {
                    total -= act->m_ratioHigh * highRate + act->m_ratioLow * lowRate;
                    if (total <= 0.0f) {
                        break;
                    }
                }
            }
            u8 cmd = act->m_cmd - 1;
            if (cmd < 0x16) {
                if (hold != NULL && mode != NULL) {
                    calc_command_param(hold, mode, param, cmd);
                }
                m_disableCmds = 0;
                return ai_cmd2act_id(cmd);
            }
        }
    }
    m_disableCmds = 0;
    return 0;
}

u16 aiParam::enum_act_list_id(int list, int n) {
    if (list >= 0 && (u32)list < NumActLists && m_par->m_actList[list] != 0) {
        tag_AI_PAR_ACT_LIST* act = (tag_AI_PAR_ACT_LIST*)((char*)m_par + m_par->m_actList[list]);
        float highRate = 0.01f * m_rank;
        float lowRate = 1.0f - highRate;
        for (; act->m_cmd != 0; act++) {
            if ((m_disableCmds & (1 << (act->m_cmd - 1))) == 0
                && (int)(act->m_ratioHigh * highRate + act->m_ratioLow * lowRate) > 0
                && --n < 0) {
                break;
            }
        }
        if (n < 0) {
            u8 cmd = act->m_cmd - 1;
            if (cmd < 0x16) {
                return ai_cmd2act_id(cmd);
            }
        }
    }
    return 0;
}

bool aiParam::chkCmdRevise(int cmd) {
    return m_par->m_reviseCmds & (1 << cmd);
}

bool aiParam::chkCmdFall(int cmd) {
    return m_par->m_fallCmds & (1 << cmd);
}

bool aiParam::chkCmdReflect(int cmd) {
    return m_par->m_reflectCmds & (1 << cmd);
}

void aiParam::calc_command_param(u8* hold, u8* mode, u8* param, int cmd) {
    u32 bit = 1 << cmd;
    if ((m_par->m_holdModeCmds & bit) || (m_par->m_modeCmds & bit)) {
        *mode = 3;
    } else {
        *mode = 0;
    }
    if ((m_par->m_randHoldCmds & bit) || (m_par->m_holdModeCmds & bit)) {
        switch (cmd) {
        case 4:
        case 5:
        case 6:
            if (randf() < 0.9f) {
                *hold = 10.0f * randf();
            } else {
                *hold = 10.0f + 50.0f * randf();
            }
            break;
        default:
            if (randf() < 0.4f) {
                *hold = 20.0f * randf();
            } else {
                *hold = 15.0f + 45.0f * randf();
            }
            break;
        }
        if ((m_par->m_randHoldCmds & bit) && randf() < 0.8f) {
            *mode = 0;
        }
    } else if (m_par->m_modeCmds & bit) {
        *hold = *mode + 7;
    } else {
        *hold = 0;
    }
    if (param != NULL) {
        if (cmd >= 0 && cmd < 22) {
            *param = m_par->m_cmdParam[cmd];
        } else {
            *param = 0;
        }
    }
}

u8 tag_AI_PAR_ACT::getRatio(s8 rank, float adjust) {
    int ratio;
    if (rank >= m_rankHigh) {
        ratio = m_ratioHigh;
    } else if (rank <= m_rankLow) {
        ratio = m_ratioLow;
    } else {
        float t = (float)(rank - m_rankLow) / (float)(m_rankHigh - m_rankLow);
        float rest = 1.0f - t;
        ratio = t * m_ratioHigh + rest * m_ratioLow;
    }
    if (adjust > 0.0001f) {
        if (ratio < 100) {
            ratio += (int)((100 - ratio) * adjust);
        } else {
            ratio += (int)((255 - ratio) * adjust);
        }
    } else if (adjust < -0.0001f) {
        ratio += (int)(ratio * adjust);
    }
    if (ratio < 0) {
        ratio = 0;
    } else if (ratio > 255) {
        ratio = 255;
    }
    return ratio;
}

int ai_act_id2cmd(aiAct::actId id) {
    if (id > 0x6030) {
        if (id < 0x6040) {
            return id - 0x6031;
        }
        int cmd = id - 0x6034;
        if (cmd < 0x16) {
            return cmd;
        }
    }
    return 0;
}

tag_AI_ATK_DATA* tag_AI_ATK_DATA_HED::searchAtkData(int id) {
    for (u32 i = 0; i < m_num; i++) {
        if (id == m_data[i].m_id) {
            return &m_data[i];
        }
    }
    return NULL;
}

int get_motnum_chr(ftKind kind) {
    switch (kind) {
    case Fighter_Mario:
        return 0x1DE;
    case Fighter_DonkeyKong:
        return 0x204;
    case Fighter_Link:
        return 0x1E4;
    case Fighter_Samus:
        return 0x1EC;
    case Fighter_Yoshi:
        return 0x1E8;
    case Fighter_Kirby:
        return 0x31D;
    case Fighter_Fox:
        return 0x1F2;
    case Fighter_Pikachu:
        return 0x1E6;
    case Fighter_Luigi:
        return 0x1E2;
    case Fighter_CaptainFalcon:
        return 0x1EB;
    case Fighter_Ness:
        return 0x1EA;
    case Fighter_Bowser:
        return 0x1E3;
    case Fighter_Peach:
        return 0x1E1;
    case Fighter_Zelda:
        return 0x1E0;
    case Fighter_Sheik:
        return 0x1E6;
    case Fighter_Popo:
    case Fighter_Nana:
        return 0x1F2;
    case Fighter_Marth:
        return 0x1F5;
    case Fighter_MrGameAndWatch:
        return 0x202;
    case Fighter_Falco:
        return 0x1EC;
    case Fighter_Ganondorf:
        return 0x1E8;
    case Fighter_Wario:
        return 0x213;
    case Fighter_MetaKnight:
        return 0x1EC;
    case Fighter_Pit:
        return 0x1F4;
    case Fighter_ZeroSuitSamus:
        return 0x1EB;
    case Fighter_Olimar:
        return 0x1E0;
    case Fighter_Lucas:
        return 0x1EB;
    case Fighter_DiddyKong:
        return 0x1FB;
    case Fighter_Charizard:
        return 0x1DD;
    case Fighter_Squirtle:
        return 0x1E4;
    case Fighter_Ivysaur:
        return 0x1DD;
    case Fighter_KingDedede:
        return 0x217;
    case Fighter_Lucario:
        return 0x1EB;
    case Fighter_Ike:
        return 0x1F4;
    case Fighter_ROB:
        return 0x1E7;
    case Fighter_Jigglypuff:
        return 0x1F5;
    case Fighter_ToonLink:
        return 0x1E4;
    case Fighter_Wolf:
        return 0x1EE;
    case Fighter_Snake:
        return 0x1FE;
    case Fighter_Sonic:
        return 0x1F1;
    case Fighter_GigaBowser:
        return 0x1E4;
    case Fighter_WarioMan:
        return 0x213;
    case Fighter_Alloy_Red:
        return 0x1CF;
    case Fighter_Alloy_Blue:
        return 0x1CF;
    case Fighter_Alloy_Yellow:
        return 0x1CF;
    case Fighter_Alloy_Green:
        return 0x1CF;
    default:
        return -1;
    }
}

// aiIpBuf: a 16-frame history of the stick and buttons a CPU character pressed.

aiIpBuf::aiIpBuf() {
    for (int i = 0; i < 16; i++) {
        m_stick[i] = Vec2f(0.0f, 0.0f);
        m_button[i] = 0;
    }
    m_index = 0;
}

// MATCH-ONLY: __restrict lets the loads move across the stores as in the original (the map name has no const).
void aiIpBuf::update(Vec2f* __restrict stick, u32* __restrict button) {
    m_index++;
    if (m_index >= 16) {
        m_index = 0;
    }
    m_stick[m_index] = *stick;
    m_button[m_index] = *button;
}

void aiIpBuf::getData(int framesBack, Vec2f* stick, u32* button) {
    if (framesBack < 0) {
        framesBack = 0;
    } else if (framesBack >= 16) {
        framesBack = 15;
    }
    framesBack = m_index - framesBack;
    if (framesBack < 0) {
        framesBack += 16;
    }
    if (stick != NULL) {
        *stick = m_stick[framesBack];
    }
    if (button != NULL) {
        *button = m_button[framesBack];
    }
}

Vec2f aiIpBuf::getStick(int framesBack) {
    Vec2f stick;
    getData(framesBack, &stick, NULL);
    return stick;
}

u32 aiIpBuf::getButton(int framesBack) {
    u32 button;
    getData(framesBack, NULL, &button);
    return button;
}

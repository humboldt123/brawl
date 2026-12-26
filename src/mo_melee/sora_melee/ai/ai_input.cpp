// MATCH-ONLY: the paired-single distances keep the inputs and results in separate registers.
#define MT_VEC3F_SUB_FRESH_REGS
#define GM_RESULT_INFO_GAME_RULE_BYTE // MATCH-ONLY: see gm_result_info.h (target_check reads the rule with lbz)
#include <ai/ai_input.h>
#include <ai/ai_act.h>
#include <ai/ai_enemy.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <ft/fighter.h>
#include <so/controller/so_controller_impl.h>
#include <gf/gf_archive.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <nw4r/math/math_arithmetic.h>
#include <st/stage.h>
#include <st_madein/st_madein.h>

aiInput::aiInput(u32 contNo, int unk2C, int player, int ftKind, s8 state, aiInput* parent, Heaps::HeapType heap)
    : IpHuman(contNo) {
    m_unk2C = unk2C;
    m_ftKind = ftKind;
    m_chrIdx.m_idx = player + (parent != NULL) * aiMgr::NumPlayers;
    m_unk43.m_idx = 0;
    m_unk112 = g_aiMgr->m_adventureMd;
    m_cpuType = 0;
    m_unk114 = 1;
    m_unk116 = 0x2FF;
    m_flags = 0x8000;
    m_target.m_idx = m_chrIdx.m_idx;
    m_unk58 = 0;
    m_reactWait = 0;
    m_unk6A = 0;
    m_unk6C = 1;
    m_unk74 = 0;
    m_unk60 = 0;
    m_unk61 = 0;
    m_unk62 = 0;
    m_unk63 = 0;
    m_finalWait = 0;
    m_unk65 = 0;
    m_unk66 = 0;
    m_unk68 = 0;
    m_unk67 = -1;
    m_unk75 = 0;
    m_child = NULL;
    m_unk84 = 0;
    m_unk88 = 0;
    if (parent == NULL) {
        aiMgr* mgr = g_aiMgr;
        s8 current;
        if (player < 0 || (u32)player >= 14) {
            current = -1;
        } else {
            current = mgr->m_chrState[player];
        }
        if (current == -1) {
            current = state;
        }
        mgr->set_ai_player(player, current, this, ftKind);
    } else {
        parent->m_child = this;
        aiSystemPar* systemPar = (aiSystemPar*)aiMgr::getAiSystemPar();
        m_par.setRank((s8)systemPar->m_childRank, 0, 1);
        aiMgr* mgr = g_aiMgr;
        mgr->regist_ai_child(aiChrIdx::GetPlayerNo(&parent->m_chrIdx), this, ftKind);
    }
    m_act = new (heap) aiAct(this, aiMgr::get_aiStat(&m_chrIdx));
    m_act->act_change(0, &aiChrIdx(), 0, 0);
    m_md = m_mdPrev = parent == NULL ? 1 : 0x79;
    m_step = 0;
    m_stepFrame = 0;
    m_unk5C = 0;
    m_unk5E = 0;
    m_unk8A = 0;
    m_unk111 = 0;
    m_pacData = NULL;
    m_unk70 = 0;
    m_unk3E = 0;
    m_unk3F = 0;
    m_stickBiasX = 0.0f;
    m_unk118 = 0.0f;
    m_swingChr.m_idx = -1;
    m_swingState = 0;
    m_unk78 = 0.0f;
    m_unk7C = 0.0f;
    m_unk80 = 0.0f;
    m_unk77 = 0;
    m_unk76 = 0;
}

void aiInput::reset() {
    s8 target[16];
    target[0] = -1;
    change_md(0, target, 0, 0);
    m_md = 0;
    m_target.m_idx = m_chrIdx.m_idx;
    m_unk58 = 0;
    m_reactWait = 0;
    m_unk6A = 0;
    m_unk74 = 0;
    m_unk60 = 0;
    m_unk61 = 0;
    m_unk62 = 0;
    m_unk63 = 0;
    m_finalWait = 0;
    m_unk65 = 0;
    m_unk66 = 0;
    m_unk68 = 0;
    m_unk67 = 0xFF;
    m_unk88 = 0;
    m_swingChr.m_idx = -1;
    m_swingState = 0;
    m_stickBiasX = 0.0f;
    m_unk78 = 0.0f;
    m_unk7C = 0.0f;
    m_unk80 = 0.0f;
    m_unk77 = 0;
    m_unk76 = 0;
}

void aiInput::swingChkReset(int force) {
    if (force == 0 && m_swingState >= 2) {
        return;
    }
    m_swingChr.m_idx = -1;
    m_swingState = 0;
}

void aiInput::swingChkSet(int hit) {
    if (aiChrIdx::GetFighterNo(&m_chrIdx) <= 0) {
        m_swingChr = m_target;
        if (hit != 0 && m_swingState == 0) {
            m_swingState = 1;
        }
    }
}

void aiInput::setEnable(u32 enable) {
    if (enable == 1 && (m_flags & 0x8000) == 0) {
        reset();
    }
    if (enable != 0) {
        m_flags |= 0x8000;
    } else {
        m_flags &= 0x7FFF;
    }
}

void aiInput::changeFtKind(int ftKind) {
    m_ftKind = ftKind;
    m_unk118 = 0.0f;
    reset();
    m_par.init_par(NULL, -1, NULL);
    if ((m_flags & 0x40) != 0) {
        if (m_pacData != NULL) {
            gfHeapManager::free(m_pacData);
            m_pacData = NULL;
        }
        m_flags &= ~0x40;
    }
}

void aiInput::pacRegist(void* data, int size, int owned, int check) {
    if (check != 0) {
        gfArchive archive;
        archive.setFileImage(data, size, Heaps::Tmp);
        aiParam::check_revision(static_cast<char*>(archive.getData(1, Data_Type_Misc, 0, 0xFFFE)));
    }
    m_par.init_par(NULL, -1, NULL);
    if (m_pacData != NULL && (m_flags & 0x40) != 0) {
        if (m_pacData != NULL) {
            gfHeapManager::free(m_pacData);
            m_pacData = NULL;
        }
        m_flags &= ~0x40;
    }
    if (m_ftKind <= -1 || (u32)m_ftKind >= 0x36) {
        return;
    }
    m_pacData = data;
    if (owned != 0) {
        m_flags |= 0x40;
    } else {
        m_flags &= ~0x40;
    }
    if (m_pacData != NULL) {
        gfArchive archive;
        archive.setFileImage(data, size, Heaps::Tmp);
        aiParData* par = static_cast<aiParData*>(archive.getData(1, Data_Type_Misc, 0, 0xFFFE));
        if (par != NULL) {
            char* atkData = static_cast<char*>(archive.getData(3, Data_Type_Misc, 0, 0xFFFE));
            m_par.init_par(par, m_ftKind, atkData);
            m_act->script_reload(archive.getData(2, Data_Type_Misc, 0, 0xFFFE));
        }
    }
}

void aiInput::setCpuType(int cpuType) {
    if (cpuType >= 0 && cpuType < 0x1D) {
        if (m_cpuType != cpuType && m_par.m_par != NULL) {
            reset();
        }
        m_cpuType = cpuType;
    }
    aiSystemPar* systemPar = (aiSystemPar*)aiMgr::getAiSystemPar();
    if (systemPar != NULL) {
        aiCpuTypePar* row;
        if (m_cpuType < 0x19) {
            row = &systemPar->m_cpuType[m_cpuType];
        } else {
            row = &systemPar->m_cpuType[0];
        }
        m_unk116 = row->m_unk0;
        m_unk114 = row->m_unk2;
    }
}

// Set by every change_md call and cleared by update. HYPOTHESIS: "a mode was chosen this frame".
extern u8 lbl_27_bss_5520;

inline float clampValue(float value, float lo, float hi) {
    float t = nw4r::math::FSelect(value - lo, value, lo);
    return nw4r::math::FSelect(t - hi, hi, t);
}

// The CPU's frame. When the AI does not drive the slot (disabled, a human, or no parameters) the human input is used;
// while the floor blocks are not ready the CPU only walks away from the stage's edges. Otherwise: situations that force a
// mode (ledge, ladder, held, swimming ...), the danger at the edges, items to use or to pick up, dodging weapons and
// attacks (m_unk8A = frames until the next look), the reaction after a hit, recovering, the handler of the mode (md_*),
// then corrections of the stick and the buttons, the micro-game rules, and the input of the sub-character (Nana).
// HYPOTHESIS: the meaning of the modes, actions, situations and rates follows the handlers and the fields they use.
void aiInput::update() {
    if (!(m_flags & 0x8000)) {
        if (g_aiMgr->chkIpHumanUpdate(&m_chrIdx) || m_cpuType == 0x19) {
            IpHuman::update();
        }
        return;
    }
    if (!(m_flags & 8) && aiChrIdx::GetFighterNo(&m_chrIdx) > 0) {
        return;
    }
    aiWeaponMgr* weaponMgr;
    u8 level;
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (!aiMgr::isReady()) {
        if (g_aiMgr->chkIpHumanUpdate(&m_chrIdx) || m_cpuType == 0x19 || m_par.m_par == NULL) {
            IpHuman::update();
            return;
        }
        if (!aiMgr::isReadyUpdate()) {
            return;
        }
        Vec2f walk(0.0f, 0.0f);
        if (stat->m_pos.m_x < 50.0f + g_aiMgr->m_areaLeft) {
            walk.m_x = 0.6f;
        } else if (stat->m_pos.m_x > g_aiMgr->m_areaRight - 50.0f) {
            walk.m_x = -0.6f;
        }
        aiInput* child = m_child;
        m_stickMain = Vec2f(walk);
        m_button.m_mask = 0x8000;
        if (child != NULL && !(child->m_flags & 8)) {
            aiStat* childStat = aiMgr::get_aiStat(&child->m_chrIdx);
            aiStat* parent = aiMgr::get_aiStat(&m_chrIdx);
            Vec2f childWalk(0.0f, 0.0f);
            if (childStat->m_pos.m_x < parent->m_pos.m_x - 10.0f) {
                childWalk.m_x = 0.6f;
            } else if (childStat->m_pos.m_x > 10.0f + parent->m_pos.m_x) {
                childWalk.m_x = -0.6f;
            }
            child->m_stickMain = Vec2f(childWalk);
            child->m_button.m_mask = 0x8000;
        }
        return;
    }
    if (!(stat->m_flags & 0x80000000)) {
        return;
    }
    if (g_aiMgr->chkIpHumanUpdate(&m_chrIdx) || m_cpuType == 0x19 || m_par.m_par == NULL) {
        IpHuman::update();
        u32 humanButton = m_button.m_mask & ~0x8000;
        stat->m_ipBuf.update(&Vec2f(m_stickMain), &humanButton);
    } else {
        ipPadButton button(0);
        Vec2f stick(0.0f, 0.0f);
        stMadeinAiData* game = (stMadeinAiData*)aiMgr::getMadeinAiData(false);
        lbl_27_bss_5520 = 0;
        if (m_md != 4 && (stat->m_situation == 4 || stat->m_situation == 6 || stat->m_status == 0xBE)) {
            m_unk62 = 0;
            m_flags |= 1;
            if (m_flags & 1) {
                m_flags &= ~1;
                m_target = m_chrIdx;
                m_unk6A = 0;
            }
            if (m_unk58 < 0) {
                m_unk58 = 0;
            }
            m_reactWait = 0;
            change_md(4, &aiChrIdx(), 0, 0);
        }
        if (m_md != 9 && stat->m_situation == 8) {
            change_md(9, &aiChrIdx(), 0, 0);
        }
        if (m_md != 10) {
            switch (m_cpuType) {
            case 1:
            case 2:
            case 3:
                break;
            default:
                if (stat->m_situation == 9) {
                    if (m_act->m_id == 0x3020) {
                        m_unk78 = 1.5f;
                        m_unk7C -= 0.1f;
                        if (m_unk7C < 0.0f) {
                            m_unk7C = 0.0f;
                        }
                        m_unk80 += 0.6f;
                        if (m_unk80 > 1.5f) {
                            m_unk80 = 1.5f;
                        }
                    }
                    change_md(10, &aiChrIdx(), 0, 0);
                }
                break;
            }
        }
        if (m_md != 14 && stat->m_situation == 15) {
            change_md(14, &aiChrIdx(), 0, 0);
        }
        // BYTES: the character is compared with both 0xB and 0x16 for mode 3, so the exception never applies.
        if (m_act->m_id != 0x1100 && (stat->m_flags & 0x20) &&
            !(m_md == 3 && stat->m_chrKind == 0xB && stat->m_chrKind == 0x16))
        {
            switch (m_md) {
            case 2:
            case 5:
            case 7:
            case 0x15:
            case 0x16:
                change_md(0x66, &aiChrIdx(get_near_target(NULL, 0)), 0x1100, 0);
                break;
            default:
                change_md(0x65, &aiChrIdx(get_near_target(NULL, 0)), 0x1100, 0);
                break;
            }
            m_unk111 = 0;
        }
        if (m_act->m_id != 0x2010 && m_act->m_id != 0x2050 && stat->m_situation == 14) {
            change_md(2, &aiChrIdx(), stat->chk_over_ground() ? 0x2050 : 0x2010, 0);
        }
        if (m_md != 0x11 && stat->m_situation == 10) {
            change_md(0x11, &aiChrIdx(), 0, 0);
        }
        if (m_md != 0x12 && stat->m_situation == 12) {
            change_md(0x12, &aiChrIdx(), 0, 0);
        }
        if (m_md != 0x13 && stat->m_situation == 16) {
            change_md(0x13, &aiChrIdx(), 0, 0);
        }
        if (stat->m_situation == 13 && randf() < 0.1f) {
            button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
        }
        if (m_md != 7 && m_md != 0x16 && m_md != 3 && m_md != 4 && m_md != 9 && m_md != 10 && m_md != 14 && m_md != 0x11 &&
            m_md != 0x12 && m_md != 0x13 && m_md != 0x15 && m_md != 15 && !(stat->m_flags & 0x800))
        {
            if (m_md != 0x10 && (stat->m_flags & 0x1000)) {
                change_md(0x10, &aiChrIdx(), 0, 0);
            } else {
                if (m_unk5E > 0) {
                    m_unk5E--;
                } else {
                    bool check = true;
                    float margin = 30.0f + aiParam::get_width(&m_chrIdx);
                    if (stat->m_scale.m_x > 1.0f) {
                        margin += 5.0f * (stat->m_scale.m_x - 1.0f);
                    }
                    aiStat* finalStat = aiMgr::get_aiStatFinal();
                    if (finalStat != NULL && finalStat->chk_chr_stat(2, 0x19)) {
                        check = false;
                    }
                    if ((check && (stat->m_flags & 0x10000)) || stat->m_pos.m_y < 30.0f + g_aiMgr->m_areaBottom ||
                        stat->m_pos.m_x < margin + g_aiMgr->m_areaLeft || stat->m_pos.m_x > g_aiMgr->m_areaRight - margin)
                    {
                        aiStat* target = aiMgr::get_aiStat(&m_target);
                        float targetMargin = 30.0f + aiParam::get_width(&m_target);
                        if (!((stat->m_pos.m_x < targetMargin + g_aiMgr->m_areaLeft && target->m_pos.m_x < stat->m_pos.m_x) ||
                              (stat->m_pos.m_x > g_aiMgr->m_areaRight - targetMargin && target->m_pos.m_x > stat->m_pos.m_x)))
                        {
                            change_md(7, &aiChrIdx(), 0, 0);
                        }
                    } else {
                        switch (g_aiMgr->m_stageKind) {
                        case 8:
                            if (stat->m_pos.m_y < m_par.m_workF14[5]) {
                                change_md(7, &aiChrIdx(), 0, 0);
                            }
                            break;
                        case 5:
                            if (stat->m_pos.m_x < m_par.m_workF14[6]) {
                                change_md(7, &aiChrIdx(), 0, 0);
                            }
                            break;
                        case 0x1C:
                            if (stat->m_floor->m_flags & 0x1000) {
                                change_md(7, &aiChrIdx(), 0, 0);
                            }
                            break;
                        }
                    }
                    if (m_md == 7) {
                        goto itemsDone;
                    }
                }
                if (m_unk63 > 0) {
                    m_unk63--;
                } else if ((stat->m_flags & 0x40) &&
                           (stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_haveItemKind == 0xD) &&
                           (m_md != 13 || (m_step >= 2 && m_step < 10 && m_stepFrame > 70)))
                {
                    int use = 0;
                    if (stat->m_haveItemKind == 0xD) {
                        use = 0xD;
                    } else {
                        aiStat* target = aiMgr::get_aiStat(&m_target);
                        switch (m_md) {
                        case 1:
                        case 2:
                            switch (stat->m_haveItemKind) {
                            case 4:
                            case 0x1F:
                            case 0x21:
                            case 0x2E:
                            case 0x3A:
                                switch (stat->m_haveItemKind) {
                                case 0x1F: {
                                    s8 rank = m_par.m_rank;
                                    if (randf() < 0.01f * rank) {
                                        use = 0xD;
                                    }
                                    break;
                                }
                                case 4:
                                    if (target->m_unkC4 > 90.0f && randf() < 0.25f) {
                                        use = 0xD;
                                    }
                                    break;
                                case 0x21:
                                    if (target->m_unkC4 > 90.0f && randf() < 0.7f) {
                                        use = 0xD;
                                    }
                                    break;
                                case 0x2E:
                                    if (target->m_unkC4 > 70.0f) {
                                        use = 0xD;
                                        break;
                                    }
                                case 0x3A:
                                    if (stat->m_unk1B4 <= 0) {
                                        use = 0xD;
                                    }
                                    break;
                                }
                                if (use == 0xD) {
                                    Vec2f pos;
                                    if (m_par.m_rank >= 20) {
                                        Vec2f* speed = &(target->m_speed - stat->m_speed);
                                        float frames = 0.375f * (m_par.m_rank - 20);
                                        pos.m_y = speed->m_y * frames + target->m_center.m_y;
                                        pos.m_x = speed->m_x * frames + target->m_center.m_x;
                                    } else {
                                        pos.m_x = target->m_center.m_x;
                                        pos.m_y = target->m_center.m_y;
                                    }
                                    float width = aiParam::get_width(&m_target);
                                    float width2 = aiParam::get_width(&m_chrIdx);
                                    width = width2 + width;
                                    float ahead = stat->m_lr * (pos.m_x - stat->m_center.m_x) - width;
                                    if (!(ahead < 100.0f && ahead > 20.0f &&
                                          __fabsf(stat->m_center.m_y - pos.m_y) < 15.0f * target->m_scale.m_y))
                                    {
                                        use = 0;
                                    }
                                }
                                break;
                            case 0x12:
                            case 0x36:
                                if (stat->get_range(0.0f, &m_target) < 50.0f) {
                                    m_unk63 = 20;
                                    if (randf() < 0.5f) {
                                        change_md(0x66, &m_target, 0x31, 0);
                                    } else {
                                        change_md(0x66, &m_target, stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f ? 0x72 : 0x71, 0);
                                    }
                                    break;
                                }
                            default: {
                                float rate = (stat->m_unk1B0 & 6) == 4 ? 0.05f : 0.7f;
                                if (randf() < rate) {
                                    use = 0xD;
                                }
                                break;
                            }
                            }
                            break;
                        case 6:
                            if ((stat->m_unk1B0 & 1) && stat->m_haveItemKind != 0 && stat->m_haveItemKind != 0x2A) {
                                use = 0xD;
                            }
                            break;
                        }
                    }
                    if (use != 0) {
                        if (stat->m_unk1B0 & 9) {
                            m_unk63 = 60;
                        } else if (stat->m_haveItemKind == 0xD) {
                            m_unk63 = 0;
                        } else {
                            m_unk63 = 4.0f + 30.0f * randf();
                        }
                        change_md(13, &aiChrIdx(), 0, 0);
                    } else {
                        m_unk63 = 100.0f * randf();
                    }
                }
                if (m_unk114 > 0 && !(stat->m_flags & 0x100) && !(stat->m_flags & 0x80)) {
                    switch (stat->m_chrKind) {
                    case 0x32:
                    case 0x33:
                    case 0x34:
                    case 0x35:
                        break;
                    default: {
                        weaponMgr = aiMgr::getWeaponMgr();
                        if (weaponMgr->m_hasPickupItem) {
                            if (m_unk88 > 0) {
                                m_unk88--;
                            } else if (m_md != 12 && m_md != 11 && m_md != 13) {
                                float bestDist = 998001.0f;
                                aiWeapon* found = NULL;
                                s8 priority = m_unk114;
                                weaponMgr->search(&stat->m_pos, 500.0f, 1, -1);
                                if (stat->m_flags & 0x40) {
                                    priority = stat->m_unk1B8 + 1;
                                }
                                while (true) {
                                    aiWeapon* item = weaponMgr->enum_searched();
                                    if (item == NULL) {
                                        break;
                                    }
                                    if (item->m_aiPriority < priority) {
                                        continue;
                                    }
                                    AiClBlock* floor = item->getFloorBlk();
                                    bool skip = false;
                                    if (floor != NULL && floor->chk_danger(stat->m_team)) {
                                        continue;
                                    }
                                    switch (g_aiMgr->m_stageKind) {
                                    case 8:
                                        if (item->m_pos.m_y < m_par.m_workF14[5] - 10.0f) {
                                            skip = true;
                                        }
                                        break;
                                    case 5:
                                        if (item->m_pos.m_x < m_par.m_workF14[6] - 30.0f) {
                                            skip = true;
                                        }
                                        break;
                                    }
                                    if (!skip && m_target.m_idx != m_chrIdx.m_idx &&
                                        (aiMgr::get_aiStat(&m_target)->m_flags & 0x800000) && (item->m_itemTrait & 0xB))
                                    {
                                        skip = true;
                                    }
                                    if (skip) {
                                        continue;
                                    }
                                    Vec2f diff;
                                    diff.m_x = item->m_pos.m_x - stat->m_pos.m_x;
                                    diff.m_y = item->m_pos.m_y - stat->m_pos.m_y;
                                    float distSq = diff.m_x * diff.m_x + diff.m_y * diff.m_y;
                                    if (distSq < bestDist || item->m_aiPriority > priority) {
                                        bestDist = distSq;
                                        priority = item->m_aiPriority;
                                        found = item;
                                    }
                                }
                                m_unk88 = (s8)(5.0f + 12.0f * randf());
                                if (found != NULL) {
                                    u16 id = m_act->m_id;
                                    if (!(id & 0xF000) || id == 0x3010 || id == 0x3050 || id == 0x3080 || id == 0x3090 || id == 0x30E0) {
                                    } else {
                                        s8 foundPriority = found->m_aiPriority;
                                        if (foundPriority <= 4) {
                                            goto itemsDone;
                                        }
                                        s8 rank = m_par.m_rank;
                                        if (!(randf() < 0.25f * (foundPriority - 4) * (0.9f * (0.01f * rank)))) {
                                            goto itemsDone;
                                        }
                                    }
                                    AiClBlock* floor = found->getFloorBlk();
                                    if (floor != NULL) {
                                        if (floor == stat->m_floor) {
                                            float rate = 0.2f + 0.1f * found->m_aiPriority;
                                            if (rate < 1.0f && bestDist < 400.0f) {
                                                rate = 0.7f * (1.0f - rate) + rate;
                                            }
                                            if (randf() < rate) {
                                                change_md(12, &aiChrIdx(), 0, 0);
                                                m_unk84 = found->m_objId;
                                                aiAct* act = m_act;
                                                if (floor->m_joint == NULL) {
                                                    act->m_unk108 = 0;
                                                    act->m_unk10C = 0;
                                                } else {
                                                    act->m_unk10C = floor->m_unk48;
                                                    act->m_unk108 = floor->m_joint->m_id;
                                                }
                                            } else {
                                                m_unk88 = 20.0f + 100.0f * randf();
                                            }
                                        } else if (m_md != 11) {
                                            if (randf() < 0.05f + 0.11875f * found->m_aiPriority) {
                                                change_md(11, &aiChrIdx(), 0, 0);
                                                m_unk84 = found->m_objId;
                                                aiAct* act = m_act;
                                                if (floor->m_joint == NULL) {
                                                    act->m_unk108 = 0;
                                                    act->m_unk10C = 0;
                                                } else {
                                                    act->m_unk10C = floor->m_unk48;
                                                    act->m_unk108 = floor->m_joint->m_id;
                                                }
                                            } else {
                                                m_unk88 = 80.0f + 120.0f * randf();
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (m_unk88 < 30) {
                                m_unk88 = 30;
                            } else if (m_unk88 > 30) {
                                m_unk88--;
                            }
                        }
                        break;
                    }
                    }
                }
            }
        }
    itemsDone:
        if (m_unk8A > 0) {
            m_unk8A--;
        } else if (!(stat->m_flags & 0x100) && !(stat->m_flags & 0x20000) && m_md != 4 && m_md != 9 && m_md != 10 && m_md != 14 &&
                   m_md != 0x10 && m_md != 0x11 && m_md != 0x12 && m_md != 0x13)
        {
            aiChrIdx tgt;
            u16 act = 0;
            int wait = 16;
            if (stat->chk_stat_gr_free() || stat->m_situation == 3) {
                aiWeaponMark* mark = stat->getMarkWeapon();
                if (mark != NULL && m_par.m_rank >= 20 && mark->m_hitFrames >= 0 && mark->m_hitFrames < 60 &&
                    m_act->m_id != 0x3010 && m_act->m_id != 0x30E0 && m_act->m_id != 0x80)
                {
                    float reflectRate;
                    if (mark->m_hitFrames > 24 && (reflectRate = m_act->m_reflectRate, randf() > reflectRate - 0.1f)) {
                        act = 0x80;
                        tgt.m_idx = get_near_target(NULL, 0);
                    } else if (mark->m_hitFrames < 20 || (60 - mark->m_hitFrames) / 64.0f > randf()) {
                        if (g_aiMgr->m_stageKind == 0x1F && (int)(u8)mark->m_weapon->m_type == 2) {
                            if (randf() < 0.5f) {
                                act = 0x3020;
                            } else if (stat->m_situation == 3) {
                                if ((m_unk116 & 2) && __fabsf(mark->m_weapon->m_velocity.m_y) < 0.3f && randf() < 0.6f) {
                                    button.m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                                } else {
                                    act = 0x71;
                                }
                            } else {
                                act = 0x30E0;
                            }
                        } else {
                            s8 rank;
                            if ((m_unk116 & 0x200) && stat->m_situation == 3 && (rank = m_par.m_rank, randf() < 0.01f * rank)) {
                                aiWeapon* weapon = mark->m_weapon;
                                if (weapon->m_velocity.m_z * weapon->m_velocity.m_z +
                                            (weapon->m_velocity.m_x * weapon->m_velocity.m_x +
                                             weapon->m_velocity.m_y * weapon->m_velocity.m_y) <
                                        0.25f &&
                                    randf() < 0.9f)
                                {
                                    if (randf() < 0.5f) {
                                        act = 0x52;
                                    } else {
                                        act = 0x80;
                                    }
                                } else {
                                    if (randf() < 0.7f) {
                                        act = 0x71;
                                    } else {
                                        act = 0x30A0;
                                    }
                                }
                            } else {
                                act = 0x30E0;
                            }
                        }
                        tgt.m_idx = get_near_target(NULL, 0);
                    } else {
                        s8 rank;
                        aiWeapon* weapon = mark->m_weapon;
                        if (weapon->m_velocity.m_z * weapon->m_velocity.m_z +
                                    (weapon->m_velocity.m_x * weapon->m_velocity.m_x +
                                     weapon->m_velocity.m_y * weapon->m_velocity.m_y) <
                                0.25f &&
                            (rank = m_par.m_rank, randf() < 0.01f * rank))
                        {
                            if (randf() < 0.5f) {
                                act = 0x52;
                            } else {
                                act = 0x80;
                            }
                            tgt.m_idx = get_near_target(NULL, 0);
                        } else {
                            m_unk8A = 2;
                        }
                    }
                } else {
                    aiStat* target = aiMgr::get_aiStat(&m_target);
                    if (target->m_unk1BC > 5.0 * (0.01 * (100 - m_par.m_rank)) && target->m_unk1BC < 14 && m_par.m_rank >= 20 &&
                        (m_unk116 & 0x200))
                    {
                        float rankRate = m_par.m_rankRate;
                        if (stat->get_distance(0.6f * rankRate, &m_target) < target->m_unk1C0 &&
                            target->get_range(0.0f, &m_chrIdx) > -10.0f)
                        {
                            float rate = 0.9f + 0.4f * (0.01f * (m_unk78 * m_par.m_rank));
                            rate *= 0.01f * (0.01f * (m_par.m_rank * m_par.m_rank));
                            if (rate > 0.99f) {
                                rate = 0.99f;
                            }
                            if (randf() < rate) {
                                wait = 60;
                                if (target->m_unk1BD - target->m_unk1BC > 14 && m_par.m_rank > 55) {
                                    act = ((target->m_flags & 0x40000) || randf() < 0.75f) ? 0x71 : 0x3020;
                                } else if (target->m_flags & 0x40000) {
                                    act = 0x30B0;
                                } else {
                                    switch (stat->m_chrKind) {
                                    case 0xC:
                                    case 0x11:
                                    case 0x16:
                                    case 0x21:
                                    case 0x22: {
                                        int frames = 10;
                                        switch (stat->m_chrKind) {
                                        case 0x11:
                                            frames = 3;
                                            break;
                                        case 0x16:
                                            frames = 12;
                                            break;
                                        case 0x21:
                                            frames = 5;
                                            break;
                                        }
                                        if ((m_unk116 & 2) && target->m_unk1BC > frames &&
                                            stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f && randf() < 0.8f * rate)
                                        {
                                            switch (stat->m_chrKind) {
                                            case 0xC:
                                                act = 0x6038;
                                                break;
                                            default:
                                                act = 0x603B;
                                                break;
                                            }
                                            break;
                                        }
                                    }
                                    default:
                                        if (target->m_flags & 0x10) {
                                            act = 0x30B0;
                                        } else {
                                            float bias = m_unk80 - m_unk7C;
                                            if (bias > 0.0f) {
                                                rate = 0.35f + 0.6f * bias;
                                                if (rate > 0.95f) {
                                                    rate = 0.95f;
                                                }
                                            } else {
                                                rate = 0.35f + 0.3f * bias;
                                                if (rate < 0.05f) {
                                                    rate = 0.05f;
                                                }
                                            }
                                            rate *= 1.0f - 0.007f * (100 - m_par.m_rank);
                                            if (randf() < rate) {
                                                float r = randf();
                                                if (r < 0.3f) {
                                                    act = 0x30A0;
                                                } else if (r < 0.75f) {
                                                    act = 0x71;
                                                } else {
                                                    act = 0x72;
                                                }
                                            } else {
                                                act = 0x3020;
                                            }
                                        }
                                        break;
                                    }
                                }
                            } else {
                                s8 rank = m_par.m_rank;
                                m_unk8A = 2.0f + 10.0f * (0.01f * (100 - rank)) * randf();
                            }
                        } else {
                            m_unk8A = 6;
                        }
                    } else if (target->m_situation == 3 && m_par.m_rank >= 20) {
                        float rankRate = m_par.m_rankRate;
                        float dist = stat->get_distance(0.3f * rankRate, &m_target);
                        float lr = stat->get_lr_tgt(&m_target);
                        if (dist < 40.0f && lr * target->m_speed.m_x < 0.0f && lr * stat->m_lr > 0.0f) {
                            float rate = 0.4f;
                            rate *= 0.01f * (0.01f * (m_par.m_rank * m_par.m_rank));
                            if (randf() < rate) {
                                float r = randf();
                                if (r < 0.1f) {
                                    act = 0x3020;
                                } else if (r < 0.2f) {
                                    act = 0x56;
                                } else if (r < 0.25f) {
                                    act = 0x80;
                                } else if (r < 0.3f) {
                                    act = 0x6032;
                                } else if (r < 0.32f) {
                                    act = 0x71;
                                } else if (r < 0.35f) {
                                    act = 0x72;
                                } else if (r < 0.7f) {
                                    act = 0x1040;
                                } else {
                                    act = 0x1010;
                                }
                                if (!(m_unk116 & 2) || (target->m_flags & 0x100)) {
                                    switch (act & 0xF000) {
                                    case 0x1000:
                                    case 0x6000:
                                        if (stat->get_range_floor(-stat->m_lr, &stat->m_pos) < 10.0f) {
                                            act = 0x71;
                                        } else {
                                            act = 0x56;
                                        }
                                        break;
                                    }
                                }
                                wait = 30;
                            } else {
                                s8 rank = m_par.m_rank;
                                m_unk8A = 3.0f + 10.0f * (0.01f * (100 - rank)) * randf();
                            }
                        } else {
                            m_unk8A = 2;
                        }
                    } else if (target->m_situation == 0x13) {
                        float dist = stat->get_distance(0.0f, &m_target);
                        float rate = 0.4f;
                        rate *= 0.01f * (0.01f * (m_par.m_rank * m_par.m_rank));
                        if (randf() < 0.2f + rate && m_par.m_rank >= 20) {
                            float r = randf();
                            wait = 30;
                            if (dist < 20.0f) {
                                switch (stat->m_chrKind) {
                                case 0xC:
                                case 0x11:
                                case 0x16:
                                case 0x21:
                                case 0x22:
                                    if ((m_unk116 & 2) && stat->chk_over_ground() && randf() < 0.4f * rate) {
                                        act = 0x1160;
                                        break;
                                    }
                                default:
                                    if (r < 0.1f) {
                                        act = 0x1010;
                                    } else if (r < 0.15f) {
                                        act = 0x1040;
                                    } else if (r < 0.4f) {
                                        act = 0x3020;
                                    } else if (r < 0.5f) {
                                        act = 0x71;
                                    } else if (r < 0.8f) {
                                        act = 0x72;
                                    } else {
                                        act = 0x30B0;
                                    }
                                    break;
                                }
                            } else if (dist < 40.0f) {
                                if (r < 0.5f) {
                                    act = 0x72;
                                } else if (r < 0.55f) {
                                    act = 0x56;
                                } else if (r < 0.95f) {
                                    act = 0x30B0;
                                } else {
                                    act = 0x1040;
                                }
                            } else if (dist < 70.0f) {
                                if (r < 0.3f) {
                                    act = 0x30B0;
                                } else if (r < 0.4f) {
                                    act = 0x80;
                                } else if (r < 0.5f) {
                                    act = 0x56;
                                } else if (r < 0.6f) {
                                    act = 0x72;
                                } else {
                                    m_unk8A = (s8)(2.0f + 6.0f * randf());
                                }
                            } else {
                                m_unk8A = (s8)(4.0f + 4.0f * randf());
                            }
                            if (!(m_unk116 & 2) || (target->m_flags & 0x100)) {
                                switch (act & 0xF000) {
                                case 0x1000:
                                case 0x6000:
                                    if (stat->get_range_floor(-stat->m_lr, &stat->m_pos) < 10.0f) {
                                        act = 0x71;
                                    } else {
                                        act = 0x72;
                                    }
                                    break;
                                }
                            }
                        } else if (m_par.m_rank < 30 && randf() > 0.5f + rate) {
                            if (randf() < 0.9f) {
                                act = 0x24;
                            } else {
                                act = 0x71;
                            }
                            wait = 30;
                        } else {
                            s8 rank = m_par.m_rank;
                            m_unk8A = 1.0f + 8.0f * (0.01f * (100 - rank)) * randf();
                        }
                    }
                }
                if (act == 0 && (m_unk116 & 0x200) && stat->m_situation == 3 && m_par.m_rank >= 20 && m_act->m_id != 0x3010 &&
                    m_act->m_id != 0x30E0 && m_act->m_id != 0x51 && m_act->m_id != 0x52 && randf() < 0.3f)
                {
                    aiWeaponMark* mark = stat->getMarkWeapon();
                    if (mark != NULL && mark->m_hitFrames >= 0 && mark->m_hitFrames < 30) {
                        float r = randf();
                        if (mark->m_hitFrames < 10) {
                            r = 0.0f;
                        }
                        if (r < 0.2f) {
                            act = 0x30E0;
                        } else {
                            if (r < 0.2f + 0.01f * (0.6f * m_par.m_rank)) {
                                act = 0x51;
                            } else {
                                act = 0x52;
                            }
                            wait = 3;
                        }
                        tgt.m_idx = -1;
                    }
                }
            } else if ((m_unk116 & 0x200) && m_par.m_rank >= 20 && stat->chk_stat_air_free() && m_act->m_id != 0x3060) {
                aiWeaponMark* mark = stat->getMarkWeapon();
                if (mark != NULL && stat->chk_transition(0x2000) && mark->m_hitFrames >= 4 && mark->m_hitFrames < 24) {
                    bool dodge = true;
                    switch (m_md) {
                    case 3:
                        if (!stat->chk_over_ground()) {
                            if (stat->get_range_floor(stat->m_lr, &stat->m_pos) > -20.0f) {
                                Vec3f pos = stat->m_pos;
                                float frames = 0.2f * m_par.m_rank;
                                pos.m_x += stat->m_speed.m_x * frames;
                                pos.m_y += stat->m_speed.m_y * frames;
                                pos.m_x += 200.0f * stat->m_accel.m_y * frames;
                                pos.m_y += 200.0f * stat->m_accel.m_y * frames;
                                if (!stat->chk_over_ground(&pos)) {
                                    dodge = false;
                                }
                            } else {
                                dodge = false;
                            }
                        }
                        break;
                    }
                    if (dodge) {
                        act = 0x3060;
                        tgt.m_idx = -1;
                    }
                } else if ((m_act->m_id & 0x7FF0) != 0x6040 && m_act->m_id != 0x30D0) {
                    bool dodge = false;
                    switch (m_md) {
                    case 4:
                        break;
                    case 3:
                        if (stat->chk_over_ground()) {
                            dodge = true;
                        } else if (stat->get_range_floor(stat->m_lr, &stat->m_pos) > -20.0f) {
                            Vec3f pos = stat->m_pos;
                            float frames = 0.2f * m_par.m_rank;
                            pos.m_x += stat->m_speed.m_x * frames;
                            pos.m_y += stat->m_speed.m_y * frames;
                            pos.m_x += 200.0f * stat->m_accel.m_y * frames;
                            pos.m_y += 200.0f * stat->m_accel.m_y * frames;
                            if (stat->chk_over_ground(&pos)) {
                                dodge = true;
                            }
                        }
                        break;
                    case 5:
                        if (stat->m_pos.m_y >= 2.0f + m_act->m_goalPos.m_y) {
                            dodge = true;
                        }
                        break;
                    case 1:
                    case 2:
                        dodge = true;
                        break;
                    }
                    if (dodge) {
                        aiStat* target = aiMgr::get_aiStat(&m_target);
                        if (target->m_situation == 5 || target->m_situation == 4 || target->m_situation == 6 ||
                            target->m_situation == 7 || (target->m_flags & 0x40000000) || target->m_situation == 9 ||
                            (target->m_flags & 0x400000) || target->m_situation == 14)
                        {
                            m_unk8A = 10;
                        } else {
                            level = target->m_unk4;
                            if (level >= 4) {
                                m_unk8A = 10;
                            } else if (level <= 1 && target->m_unk1BC >= 14) {
                                m_unk8A = 4;
                            } else {
                                Vec3f diff;
                                float rankRate = m_par.m_rankRate;
                                stat->get_tgt_vector(0.8f * rankRate, &diff, &m_target);
                                float distSq = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                                float width = aiParam::get_width(&m_target);
                                float range = 25.0f + aiParam::get_width(&m_chrIdx);
                                range += width;
                                float nearDist;
                                if (distSq < range * range) {
                                    float rate;
                                    if (target->m_situation == 0x13) {
                                        rate = 0.95f;
                                    } else {
                                        rate = 0.55f;
                                        switch (level) {
                                        case 2:
                                            rate += 0.35f;
                                            break;
                                        case 3:
                                            rate += 0.25f;
                                            break;
                                        }
                                    }
                                    rate *= 0.01f * (0.01f * (m_par.m_rank * m_par.m_rank));
                                    rate += 0.05f;
                                    if (target->m_situation != 0x13) {
                                        if (stat->m_unkC4 < 96.0f) {
                                            rate *= 0.6f + 0.004166667f * stat->m_unkC4;
                                        }
                                        if (stat->m_speed.m_y >= -0.5f) {
                                            rate *= 0.05f;
                                        }
                                        switch (m_act->m_id) {
                                        case 0x80:
                                            rate *= 0.3f;
                                            break;
                                        }
                                    }
                                    switch (m_act->m_id) {
                                    case 0x2060:
                                        rate *= 0.0f;
                                        break;
                                    }
                                    if (randf() < rate) {
                                        switch (stat->m_chrKind) {
                                        case 0xC:
                                        case 0x11:
                                        case 0x16:
                                        case 0x21:
                                        case 0x22: {
                                            int frames = 10;
                                            switch (stat->m_chrKind) {
                                            case 0x11:
                                                frames = 3;
                                                break;
                                            case 0x16:
                                                frames = 12;
                                                break;
                                            case 0x21:
                                                frames = 5;
                                                break;
                                            }
                                            if ((level == 1 || level == 2) && target->m_unk1BC > frames && (m_unk116 & 2) &&
                                                stat->chk_over_ground() && stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f &&
                                                randf() < 0.5f * rate)
                                            {
                                                switch (stat->m_chrKind) {
                                                case 0xC:
                                                    act = 0x6046;
                                                    break;
                                                default:
                                                    act = 0x6049;
                                                    break;
                                                }
                                                break;
                                            }
                                        }
                                        default:
                                            if (level <= 1 && stat->m_unkA8 > 0 && randf() < 0.6f) {
                                                act = 0x2060;
                                            } else {
                                                s8 rank = m_par.m_rank;
                                                float airRate = 0.01f * ((target->m_situation == 0x13 ? 0.99f : 0.7f) * rank);
                                                if (randf() < airRate) {
                                                    act = 0x30D0;
                                                } else {
                                                    act = 0x3060;
                                                }
                                            }
                                            break;
                                        }
                                    } else {
                                        s8 rank = m_par.m_rank;
                                        m_unk8A = 3.0f + 10.0f * (0.01f * (100 - rank)) * randf();
                                        if (stat->m_speed.m_y > 0.0f) {
                                            m_unk8A += 8;
                                        }
                                    }
                                } else if (stat->m_speed.m_y < 0.0f && m_act->m_id != 0x80 &&
                                           (range = __fabsf(stat->get_range(0.0f, &m_target)), nearDist = m_par.m_workF14[1],
                                            range < 1.3f * nearDist))
                                {
                                    rankRate = m_par.m_rankRate;
                                    stat->get_tgt_vector(0.6f * rankRate, &diff, &m_target);
                                    if (diff.m_y > -50.0f && diff.m_y < -10.0f) {
                                        s8 rank = m_par.m_rank;
                                        if (randf() < 0.04f * (0.01f * rank)) {
                                            act = m_act->get_c_req_id(0x602D, 0, 0, 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (act == 0x3060 && !stat->chk_transition(0x2000)) {
                        act = 0;
                    }
                }
            }
            if (act != 0) {
                Vec3f pos = stat->m_center;
                pos.m_x += 30.0f * stat->m_speed.m_x;
                if (game != NULL) {
                    switch (game->m_game) {
                    case 8:
                        m_unk66 = -1;
                        break;
                    case 3:
                        switch (act) {
                        case 0x71:
                        case 0x72:
                            act = 0x30A0;
                            break;
                        }
                        break;
                    }
                }
                switch (act) {
                case 0x71:
                case 0x72: {
                    float lr;
                    if (act == 0x71) {
                        lr = stat->m_lr;
                    } else {
                        lr = -stat->m_lr;
                    }
                    float margin = 40.0f * stat->m_scale.m_x;
                    if (lr > 0.0f) {
                        if (stat->m_pos.m_x > g_aiMgr->m_areaRight - margin) {
                            u32 side = act;
                            act = 0x71;
                            if (side == 0x71) {
                                act = 0x72;
                            }
                        }
                    } else {
                        if (stat->m_pos.m_x < margin + g_aiMgr->m_areaLeft) {
                            u32 side = act;
                            act = 0x71;
                            if (side == 0x71) {
                                act = 0x72;
                            }
                        }
                    }
                    break;
                }
                }
                if (stat->m_speed.m_y < 0.3f && stat->chk_over_ground(&pos)) {
                    change_md(2, &tgt, act, 0);
                    m_unk8A = wait;
                    m_unk111 = 0;
                } else {
                    m_unk8A = 10;
                }
            }
        }
        if (m_reactWait > 0) {
            if (--m_reactWait == 0) {
                m_unk62 = 0;
                if (m_flags & 1) {
                    m_flags &= ~1;
                    m_target = m_chrIdx;
                    m_unk6A = 0;
                }
                if (m_unk58 < 0) {
                    m_unk58 = 0;
                }
                if (game != NULL) {
                    switch (game->m_game) {
                    case 3:
                        m_unk66 = -1;
                        break;
                    }
                }
            }
            if ((m_unk74 > 12 || (stat->m_flags & 0x400000)) && m_md != 0x15) {
                change_md(0x15, &aiChrIdx(), 0, 0);
            } else if (m_reactWait == 0) {
                if (!stat->chk_over_ground()) {
                    switch (m_md) {
                    case 0x10:
                        change_md(0x10, &aiChrIdx(), 0, 0);
                        break;
                    case 0x12:
                        change_md(0x12, &aiChrIdx(), 0, 0);
                        break;
                    case 0x11:
                    default: {
                        aiStat* target = aiMgr::get_aiStat(&m_target);
                        if (stat->m_status == 0x44 && target->m_haveItemKind == 0x2C && target->m_unk1B4 > 0) {
                            stick.m_y = 1.0f;
                            change_md(1, &aiChrIdx(get_near_target(NULL, 0)), 0x80, 0);
                            m_unk58 = -30;
                        } else {
                            change_md(3, &aiChrIdx(), 0, 0);
                        }
                        break;
                    }
                    }
                } else if (m_md != 0x15) {
                    if ((stat->m_flags & 1) && stat->m_situation == 5) {
                        if (stat->m_status != 0x44) {
                            change_md(1, &aiChrIdx(get_near_target(NULL, 0)), 0x2050, 0);
                        } else {
                            float r = randf();
                            aiStat* target = aiMgr::get_aiStat(&m_target);
                            if (target->m_haveItemKind == 0x2C && target->m_unk1B4 > 0) {
                                r = 0.5f;
                                if (!stat->chk_over_ground()) {
                                    m_unk58 = -30;
                                }
                            }
                            if (r < 0.3f) {
                                if (r < 0.1f) {
                                    stick.m_y = 1.0f;
                                } else if (r < 0.2f) {
                                    stick.m_y = -1.0f;
                                }
                                change_md(1, &aiChrIdx(get_near_target(NULL, 0)), 0x2050, 0);
                            } else if (r < 0.6f) {
                                stick.m_y = 1.0f;
                                change_md(1, &aiChrIdx(get_near_target(NULL, 0)), 0x80, 0);
                            } else if (r < 0.9f) {
                                change_md(0x15, &aiChrIdx(), 0, 0);
                            } else {
                                change_md(1, &aiChrIdx(), 0, 0);
                            }
                        }
                        m_unk111 = 0;
                    } else if (m_md == 1 && stat->chk_stat_air_free() && randf() > 0.5f) {
                        change_md(1, &aiChrIdx(get_near_target(NULL, 0)), 0x1080, 0);
                        m_unk111 = 0;
                    } else {
                        change_md(1, &aiChrIdx(), 0, 0);
                    }
                }
                if (m_unk74 < 12) {
                    m_unk74 = 12;
                }
            }
        }
        if (m_unk74 > 0) {
            if (stat->chk_over_ground()) {
                m_unk74--;
            } else {
                m_unk74 = 0;
            }
        }
        if (m_md != 3 && m_md != 15 && m_md != 10 && m_md != 0x11 && m_md != 9 && m_md != 0x13 && m_md != 0x12 && m_md != 14 &&
            m_md != 0x10)
        {
            if (m_unk58 < 0) {
                aiMgr* mgr;
                if (m_unk58 < -1 || m_md != 6 || (mgr = g_aiMgr, stat->m_pos.m_y < 100.0f + mgr->m_areaBottom) ||
                    !(mgr->chkUnderFloor(aiParam::get_jump_length((aiJumpPar*)&m_par, stat) /
                                                 aiParam::get_jump_high((aiJumpPar*)&m_par, stat),
                                             (Vec2f*)&stat->m_pos)))
                {
                    m_unk58++;
                }
            } else if (!stat->chk_over_ground()) {
                AiClBlock* floor = stat->m_floor;
                float y;
                if (stat->m_pos.m_x < 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x)) {
                    y = floor->m_edgeL.m_y;
                } else {
                    y = floor->m_edgeR.m_y;
                }
                float edgeY = y - 20.0f;
                if (m_unk58 == 0) {
                    int extra = randi(100) < m_par.m_workB44[3] ? m_par.m_workB44[2] : 0;
                    s16 frames = m_par.m_workB44[0] + (extra + randi(m_par.m_workB44[1] + 1));
                    m_unk58 = frames + 1;
                    if (stat->m_speed.m_y > 0.1f) {
                        m_unk58 += 20;
                    }
                }
                if (stat->m_pos.m_y > edgeY && m_act->m_id == 0x1140) {
                    m_unk58 = 30;
                } else if (stat->m_pos.m_y > edgeY && m_act->m_id == 0x10A0) {
                    m_unk58 = 2;
                } else {
                    if (stat->m_pos.m_y < edgeY && m_unk58 > 4) {
                        m_unk58 = 1.0f + 3.0f * randf();
                    }
                    if (--m_unk58 == 0) {
                        if (!(stat->m_flags & 1)) {
                            if (stat->m_speed.m_x * stat->m_lr > 0.1f) {
                                change_md(1, &aiChrIdx(), 0x52, 0);
                            } else {
                                change_md(1, &aiChrIdx(), 0x54, 0);
                            }
                        } else {
                            change_md(3, &aiChrIdx(), 0, 0);
                        }
                    }
                }
            } else {
                m_unk58 = 0;
            }
        }
        if (m_md == 0) {
            change_md(1, &aiChrIdx(), 0, 0);
        }
        switch (m_md) {
        case 3:
            if (!(stat->m_flags & 0x2000000)) {
                if (!(stat->m_flags & 1)) {
                    change_md(1, &aiChrIdx(), 0, 0);
                } else if (g_aiMgr->m_stageKind != 8 && stat->chk_over_ground() &&
                           (__fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x) < 10.0f ||
                            stat->get_range_floor(-stat->m_lr, &stat->m_pos) > 30.0f))
                {
                    target_check();
                    change_md(2, &aiChrIdx(), 0x2050, 0);
                }
            }
            break;
        }
        do {
            if (m_unk116 & 2) {
                if (stat->m_chrKind == 0x2E && snake_c4_check(&stick, &button)) {
                    break;
                }
                final_check(&stick, &button);
            }
            if ((m_unk116 & 0x40) && m_unk65 <= 0 && attention_check(&stick, &button)) {
                break;
            }
            if ((m_unk116 & 0x80) && danger_check(&stick, &button)) {
                break;
            }
            switch (m_md) {
            case 1:
                md_attack(&stick, &button);
                break;
            case 2:
                md_defend(&stick, &button);
                break;
            case 3:
                md_return(&stick, &button);
                break;
            case 4:
                md_down(&stick, &button);
                break;
            case 5:
            case 7:
            case 0x16:
                md_away(&stick, &button);
                break;
            case 6:
            case 11:
                md_chase(&stick, &button);
                break;
            case 8: {
                m_target = m_unk43;
                aiStat* leader = aiMgr::get_aiStat(&m_unk43);
                if (stat->m_floor != leader->m_floor) {
                    md_chase(&stick, &button);
                } else {
                    float dx = leader->m_pos.m_x - stat->m_pos.m_x;
                    float gap = __fabsf(dx) - 15.0f;
                    float way = dx > 0.0f ? 1.0f : -1.0f;
                    if (gap > 50.0f) {
                        stick.m_x = way;
                    } else if (gap > 10.0f) {
                        stick.m_x = 0.8f * way;
                    } else if (gap > 4.0f) {
                        stick.m_x = 0.5f * way;
                    } else {
                        if (leader->m_lr * stat->m_lr > 0.0f) {
                            stick.m_x = -0.6f * leader->m_lr;
                        }
                        change_md(2, &aiChrIdx(), 0, 0);
                    }
                }
                break;
            }
            case 9:
                md_ladder(&stick, &button);
                break;
            case 10:
                md_piyo(&stick, &button);
                break;
            case 12:
                md_drop_get(&stick, &button);
                break;
            case 13:
                md_item_shoot(&stick, &button);
                break;
            case 14:
                md_dragoon(&stick, &button);
                break;
            case 0x10:
                md_hammer(&stick, &button);
                break;
            case 15:
                md_final(&stick, &button);
                break;
            case 0x11:
                md_catch(&stick, &button);
                break;
            case 0x12:
                md_swim(&stick, &button);
                break;
            case 0x13:
                md_glide(&stick, &button);
                break;
            case 0x14:
                md_relax(&stick, &button);
                break;
            case 0x15:
                md_slide(&stick, &button);
                break;
            }
        } while (false);
        m_act->update(&stick, &button);
        if (lbl_27_bss_5520 && (stat->m_flags & 8)) {
            button.m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
        }
        if (!(m_unk116 & 1) || m_par.m_rank < 25 ||
            (stat->m_chrKind == 0x2F && aiMgr::get_aiStat(&m_target)->chk_near_deadarea()))
        {
            if (button.m_mask == 0 && !(stat->m_flags & 1) && __fabsf(stick.m_x) > 0.5f) {
                if (stick.m_x * stat->m_ipBuf.getStick(1).m_x < -0.1f) {
                    m_unk3E = 0;
                }
                stick.m_x = clampValue(stick.m_x, -1.0f, 1.0f);
                if (m_unk3E < 8) {
                    m_unk3E++;
                    float over = __fabsf(stick.m_x) - 0.5f;
                    float slow = 0.5f + over * (0.125f * m_unk3E);
                    if (stick.m_x > 0.0f) {
                        stick.m_x = slow;
                    } else {
                        stick.m_x = -slow;
                    }
                }
            } else {
                m_unk3E = 0;
            }
        }
        if (stat->chk_chr_stat(2, 0x12)) {
            if (m_unk70 <= 0) {
                button.m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                m_unk70 = (104 - m_par.m_rank) * 2;
            } else {
                m_unk70--;
            }
        }
        if (stat->m_situation == 0x11 || stat->chk_chr_stat(1, 0xB) || stat->chk_chr_stat(1, 0x30)) {
            keepOnFloor(&stick, (int*)&button, 50.0f, 15.0f, 3.0f);
        } else if (stat->chk_chr_stat(2, 0x16) && m_par.m_rank > 30) {
            keepOnFloor(&stick, (int*)&button, 40.0f, 10.0f, 0.028571429f * (m_par.m_rank - 30));
        } else if (button.m_mask == 0 && m_md != 0x15 && m_md != 3 && m_md != 14 && m_par.m_rank > 20 &&
                   m_act->m_goalJointId == 0 && (stat->m_flags & 1) && stat->m_situation != 6 && stat->m_situation != 7 &&
                   stat->m_situation != 16 && m_act->m_id != 0x10A0 && m_act->m_id != 0x1140 && m_act->m_id != 0x90 &&
                   stat->m_speed.m_y < 0.4f)
        {
            switch (stat->m_chrKind) {
            case 1:
            case 3:
            case 4:
            case 7:
            case 0x1B:
            case 0x21:
            case 0x2F:
                if (stat->m_flags & 0x800) {
                    break;
                }
            case 2:
            default:
                keepOnFloor(&stick, (int*)&button, 50.0f, 10.0f, 0.0375f * (m_par.m_rank - 20));
                break;
            }
        } else {
            switch (stat->m_chrKind) {
            case 6:
            case 0x13:
            case 0x2C:
                if ((stat->m_flags & 0x800) && stat->chk_over_ground() && m_par.m_rank > 30) {
                    switch (g_aiMgr->m_stageKind) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 9:
                    case 0xC:
                    case 0xD:
                    case 0xE:
                    case 0x13:
                    case 0x14:
                    case 0x15:
                    case 0x16:
                    case 0x17:
                    case 0x19:
                    case 0x1E:
                    case 0x21:
                    case 0x24:
                    case 0x2B:
                    case 0x2E:
                    case 0x32:
                        keepOnFloor(&stick, (int*)&button, 50.0f, 10.0f, 0.015000001f * (m_par.m_rank - 20));
                        break;
                    default: {
                        AiClBlock* floor = aiMgr::get_aiStat(&m_target)->m_floor;
                        Vec2f diff = (floor->m_edgeL + floor->m_edgeR) * 0.5f;
                        diff.m_x -= stat->m_center.m_x;
                        diff.m_y -= stat->m_center.m_y;
                        float nextX;
                        if (stat->m_floor == floor ||
                            (nextX = stat->m_pos.m_x + 40.0f * stat->m_speed.m_x, nextX < 70.0f + g_aiMgr->m_areaLeft) ||
                            nextX > g_aiMgr->m_areaRight - 70.0f || diff.m_x * diff.m_x + diff.m_y * diff.m_y < 2500.0f)
                        {
                            keepOnFloor(&stick, (int*)&button, 60.0f, 50.0f, 0.9f + 0.022f * m_par.m_rank);
                        }
                        break;
                    }
                    }
                } else {
                    m_stickBiasX = 0.0f;
                }
                break;
            default:
                m_stickBiasX = 0.0f;
                break;
            }
        }
        if (m_par.m_rank >= 50 && __fabsf(m_stickBiasX) < 0.1f && m_act->m_id != 0x10A0 && m_act->m_id != 0x1140 &&
            !stat->chk_chr_stat(2, 0x20))
        {
            if (stat->m_unk1B9) {
                if (m_unk3F) {
                    m_unk3F--;
                } else {
                    bool drop = true;
                    switch (m_md) {
                    case 5:
                    case 6:
                    case 7:
                    case 11:
                    case 0x16:
                        if (!stat->m_floor->chk_key(&m_act->m_goalJointId)) {
                            drop = false;
                        }
                        break;
                    case 8: {
                        aiStat* leader = aiMgr::get_aiStat(&m_unk43);
                        if (stat->m_floor != leader->m_floor && !stat->m_floor->chk_key(&m_act->m_goalJointId)) {
                            drop = false;
                        }
                        break;
                    }
                    case 15:
                    case 0x10:
                        drop = false;
                        break;
                    default:
                        if (m_act->m_id == 0x1080 && stat->chk_stat_air_free()) {
                            drop = false;
                        } else {
                            aiStat* target = aiMgr::get_aiStat(&m_target);
                            if (target->m_pos.m_y > stat->m_pos.m_y && target->chk_over_ground() &&
                                stat->get_distance(0.0f, &m_target) < 40.0f)
                            {
                                drop = false;
                            } else if ((stat->m_flags & 1) && !stat->chk_stat_air_free() && randf() < 0.6f) {
                                drop = false;
                            }
                        }
                        break;
                    }
                    if (drop) {
                        switch (stat->m_chrKind) {
                        case 0x2E:
                            if (stat->chk_chr_stat(0x10, -1)) {
                                drop = false;
                            }
                            break;
                        }
                    }
                    if (!drop || randf() < 0.2f) {
                        m_unk3F = 6.0f + 4.0f * randf();
                    } else {
                        if (stat->chk_over_ground()) {
                            bool idle = button.m_mask == 0;
                            if (idle) {
                                idle = __fabsf(stick.m_y) < 0.01f;
                            }
                            if (idle) {
                                idle = __fabsf(stat->m_ipBuf.getStick(0).m_y) < 0.01f;
                            }
                            if (idle) {
                                int rank = m_par.m_rank;
                                if (randf() < 0.01f * (rank - 10)) {
                                    stick.m_y = -1.0f;
                                }
                            }
                        }
                        m_unk3F = 20;
                    }
                }
            } else {
                int base = (100 - m_par.m_rank) / 2;
                if (m_unk3F < base || m_unk3F > base + 8) {
                    m_unk3F = base + 8.0f * randf();
                }
            }
        }
        auto_passfall(&stick, &button);
        switch (stat->m_chrKind) {
        case 0xC:
            if (m_par.m_rank >= 55) {
                if (m_md == 3) {
                    if (stat->chk_chr_stat(1, -1)) {
                        AiClBlock* floor = stat->m_floor;
                        float edgeY;
                        if (stat->m_pos.m_x < floor->m_edgeL.m_x) {
                            edgeY = floor->m_edgeL.m_y;
                        } else {
                            edgeY = floor->m_edgeR.m_y;
                        }
                        float range = stat->get_range_floor(stat->m_lr, &stat->m_pos);
                        if (__fabsf(range) > 40.0f) {
                            button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                        } else if (stat->get_distance(0.0f, &m_target) > 20.0f) {
                            float rate = 0.1f + 0.008f * (stat->m_pos.m_y - (edgeY - 10.0f));
                            if (randf() > rate) {
                                button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                            }
                        } else if (stat->m_pos.m_y > edgeY - 10.0f || range > -5.0f || range < -20.0f) {
                            button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                        }
                    }
                } else if (m_md != 2 && m_par.m_rank >= 70 && m_target.m_idx != m_chrIdx.m_idx &&
                           !(button.m_mask & soController::getButtonMask(soController::Pad_Button_Guard)))
                {
                    aiStat* target = aiMgr::get_aiStat(&m_target);
                    float dy = __fabsf(target->m_center.m_y - (stat->m_center.m_y - 4.0f));
                    if (dy < 2.0f + 0.5f * aiParam::get_height(&m_target)) {
                        u16 id = m_act->m_id;
                        if (stat->chk_chr_stat(1, -1)) {
                            if (id != 0x2050 && (stat->m_unk4 != 3 || stat->get_distance(0.0f, &m_target) > 30.0f)) {
                                button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                            }
                        } else if (stat->chk_stat_air_free() && !stat->chk_chr_stat(2, -1)) {
                            switch (id) {
                            case 0x51:
                            case 0x53:
                            case 0x56:
                            case 0x1080: {
                                float range = stat->get_range(0.0f, &m_target);
                                if (button.m_mask == 0 && __fabsf(range) < 60.0f && randf() < 0.2f) {
                                    stick.m_y = -1.0f;
                                    button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                                    if (id != 0x1080) {
                                        change_md(1, &aiChrIdx(), 0x1080, 0);
                                    }
                                }
                                break;
                            }
                            }
                        }
                    }
                }
            }
            break;
        case 0x20:
            if (stat->chk_chr_stat(4, -1) && m_par.m_rank >= 20 &&
                (!stat->chk_over_ground() || __fabsf(stat->get_range_floor(stat->m_lr, &stat->m_pos)) < 10.0f))
            {
                bool ground = false;
                if (stat->m_speed.m_y > 0.0f) {
                    Vec3f pos = stat->m_pos;
                    pos.m_x += 40.0f * stat->m_speed.m_x;
                    if (stat->chk_over_ground(&pos)) {
                        ground = true;
                    }
                } else if (stat->chk_over_ground()) {
                    ground = true;
                }
                bool idle = !ground;
                if (idle) {
                    idle = button.m_mask == 0;
                }
                if (idle) {
                    idle = __fabsf(stick.m_y) < 0.01f;
                }
                if (idle) {
                    idle = __fabsf(stat->m_ipBuf.getStick(0).m_y) < 0.01f;
                }
                if (idle) {
                    stick.m_y = -1.0f;
                }
            }
            break;
        case 6:
        case 0x13:
        case 0x2C:
            if (m_par.m_rank >= 50 && (stat->chk_chr_stat(1, 6) || stat->chk_chr_stat(1, 0x13) || stat->chk_chr_stat(1, 0x2C))) {
                float range = stat->get_range_floor(stat->m_lr, &stat->m_pos);
                if (stat->chk_over_ground()) {
                    if (range < 80.0f) {
                        float rate = 0.2f + 0.015f * (m_par.m_rank - 50);
                        if (randf() < rate) {
                            button.m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                        }
                    }
                } else if (range > -40.0f) {
                    AiClBlock* floor = stat->m_floor;
                    float dx;
                    if (stat->m_pos.m_x < floor->m_edgeL.m_x) {
                        dx = floor->m_edgeR.m_x - stat->m_pos.m_x;
                    } else {
                        dx = floor->m_edgeL.m_x - stat->m_pos.m_x;
                    }
                    float rate;
                    if (__fabsf(dx) < 80.0f) {
                        rate = 0.2f + 0.015f * (m_par.m_rank - 50);
                    } else {
                        rate = 0.25f;
                    }
                    if (randf() < rate) {
                        button.m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                    }
                }
            }
            break;
        }
        if (button.m_mask == 0 && stat->chk_transition(0x8000) && m_par.m_rank >= 40) {
            bool jump = false;
            if (stat->m_unkA8 == 0) {
                jump = true;
            } else if (m_par.m_rank > 45 && stat->chk_transition(0x20000) && m_act->m_id != 0x10A0 && m_act->m_id != 0x1140 &&
                       !aiMgr::get_aiStat(&m_target)->chk_over_ground())
            {
                Vec2f edge = stat->getNearFloorEdge();
                if (stat->m_pos.m_y > edge.m_y && __fabsf(stat->m_pos.m_x - edge.m_x) < 35.0f) {
                    Vec3f diff;
                    stat->get_tgt_vector(0.0f, &diff, &m_target);
                    float dx = __fabsf(diff.m_x);
                    if (dx < aiParam::get_width(&m_chrIdx) && diff.m_y < -4.0f) {
                        float high = 0.4f * aiParam::get_air_high(&m_chrIdx);
                        if (diff.m_y > -(aiParam::get_height(&m_target) + high)) {
                            s8 rank = m_par.m_rank;
                            if (randf() < 0.0069999998f * (rank - 40)) {
                                jump = true;
                                m_unk76 = 1;
                            }
                        }
                    }
                }
            }
            if (jump) {
                m_unk76--;
                if ((s8)m_unk76 <= 0) {
                    float low = 0.01f * (100 - m_par.m_rank);
                    if (stat->chk_over_ground()) {
                        m_unk76 = 32.0f + 256.0f * low;
                    } else {
                        m_unk76 = 3.0f + 128.0f * low;
                    }
                    button.m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                }
            }
        }
        if (button.m_mask == 0 && stat->m_situation == 14) {
            s8 rank = m_par.m_rank;
            if (randf() < 0.5f * (0.01f * rank)) {
                stick.m_y = 0.7f;
            }
        }
        if (m_swingState != 0) {
            if (m_swingState > 2) {
                m_swingState--;
                if (m_swingState <= 2) {
                    aiStat* target = aiMgr::get_aiStat(&m_target);
                    if (__fabsf(stat->m_pos.m_y - target->m_pos.m_y) < 10.0f) {
                        m_unk118 -= 1.5f * (2.0f + randf());
                        if (m_unk118 < -20.0f) {
                            m_unk118 = 10.0f;
                        }
                    }
                    m_swingChr.m_idx = -1;
                    m_swingState = 0;
                }
            } else if (m_swingState == 2) {
                if (!(button.m_mask & (soController::getButtonMask(soController::Pad_Button_Attack) |
                                       soController::getButtonMask(soController::Pad_Button_Special))))
                {
                    m_swingState = 32;
                }
            } else if (stat->chk_stat_gr_free()) {
                if (button.m_mask & (soController::getButtonMask(soController::Pad_Button_Attack) |
                                     soController::getButtonMask(soController::Pad_Button_Special)))
                {
                    m_swingState = 2;
                }
            }
        }
        if (game != NULL) {
            m_unk67 = game->m_game;
            if (m_unk66 > 0) {
                m_unk66--;
            } else if (m_unk66 == 0) {
                float rate = 0.01f * m_par.m_rank;
                switch (game->m_game) {
                case 5:
                    break;
                case 4:
                    if (!(m_flags & 0x10)) {
                        if (stat->chk_transition(0x20040) && (!(stat->m_flags & 1) || stat->m_speed.m_y < -0.1f)) {
                            u32 mask = soController::getButtonMask(soController::Pad_Button_Jump);
                            u32 last = stat->m_ipBuf.getButton(0);
                            if (!(last & mask)) {
                                if (randf() < 0.8f * rate) {
                                    button.m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
                                } else {
                                    m_unk66 = 2.0f + 6.0f * randf();
                                }
                            }
                        }
                    } else if (game->m_single.m_flag1) {
                        if (randf() < 2.0f * rate) {
                            button.m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
                            m_flags &= ~0x10;
                        }
                    } else if (game->m_single.m_flag0) {
                        if ((!(stat->m_flags & 1) || stat->m_speed.m_y < -0.1f) && randf() < 0.01f * rate) {
                            button.m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
                        }
                    }
                    break;
                case 6:
                case 7:
                    if (m_flags & 0x10) {
                        float frames = 60.0f * randf();
                        m_flags &= ~0x10;
                        m_reactWait = 4.0f + (1.0f - rate) * frames;
                    }
                    break;
                case 8:
                    if (m_unk66 == 0) {
                        button.m_mask = 0;
                        stick.m_x = 0.0f;
                        stick.m_y = 0.0f;
                    }
                    break;
                case 9:
                    if (m_flags & 0x10) {
                        float frames = 40.0f * randf();
                        m_flags &= ~0x10;
                        m_unk66 = (1.0f - rate) * frames;
                    } else if (stat->chk_stat_gr_free()) {
                        float r = randf() * (1.0f - 0.3f * rate);
                        if (r < 0.6f) {
                            stick.m_x = 0.0f;
                            stick.m_y = 0.0f;
                            if (r < 0.2f) {
                                button.m_mask = soController::getButtonMask((soController::PadButton)6);
                            } else if (r < 0.4f) {
                                button.m_mask = soController::getButtonMask((soController::PadButton)7);
                            } else {
                                button.m_mask = soController::getButtonMask((soController::PadButton)8);
                            }
                            m_unk66 = -1;
                        } else {
                            m_unk66 = 4.0f + 28.0f * (1.0f - rate);
                        }
                    }
                    break;
                }
            }
            m_unk68 = 0;
        } else if (g_aiMgr->m_stageKind == Stages::Madein) {
            if (g_Stage != NULL) {
                stMadeinAiData* next = (stMadeinAiData*)g_Stage->getMadeinAiData();
                if (next != NULL && next->m_active) {
                    switch (next->m_game) {
                    case 8:
                        if (m_unk68 > 130 - m_par.m_rank) {
                            button.m_mask = 0;
                            stick.m_x = 0.0f;
                            stick.m_y = 0.0f;
                        }
                        break;
                    }
                    m_unk68++;
                } else {
                    m_unk68 = 0;
                }
            }
            if (m_unk68 == 0 && (int)(u8)m_unk67 == 8) {
                if (m_unk66 <= 0) {
                    s8 rank = m_par.m_rank;
                    m_unk66 = 1.0f + 0.8f * (100 - rank) * (0.3f + 0.7f * randf());
                }
                if (m_unk66 > 0) {
                    m_unk66--;
                    if (m_unk66 == 0) {
                        m_unk67 = -1;
                    } else {
                        button.m_mask = 0;
                        stick.m_x = 0.0f;
                        stick.m_y = 0.0f;
                    }
                }
            } else {
                m_unk66 = 0;
                m_flags |= 0x10;
            }
        }
        switch (g_aiMgr->m_stageKind) {
        case 0x31:
            if (stat->m_unkC0 && (stat->chk_transition(0x40) || stat->m_situation == 0x16)) {
                button.m_mask = 0;
                stick.m_x = 1.0f;
                stick.m_y = 1.0f;
            }
            break;
        }
        if (m_par.m_rank >= 20 && (button.m_mask & soController::getButtonMask(soController::Pad_Button_Guard)) &&
            stat->m_situation == 0x15 && stat->m_unkDC < 8.0f)
        {
            float r = randf();
            if (r < 0.4f) {
                stick.m_x = 1.0f;
            } else {
                bool left = r < 0.8f;
                if (left) {
                    stick.m_x = -1.0f;
                }
                if (!left) {
                    button.m_mask &= ~soController::getButtonMask(soController::Pad_Button_Guard);
                }
            }
            if (m_act->m_id == 0x3020) {
                m_act->act_change(0, &aiChrIdx(), 0, 0);
            }
        }
        if ((stat->m_flags & 0x100000) && button.m_mask == 0 && stick.m_x * stat->m_lr > 0.2f) {
            stick.m_x *= 0.2f;
        }
        if (m_md == 3 && (button.m_mask & (soController::getButtonMask(soController::Pad_Button_Attack) |
                                           soController::getButtonMask(soController::Pad_Button_Special))))
        {
            if (stick.m_x > 0.1f) {
                m_unk60 = 1;
            } else if (stick.m_x < -0.1f) {
                m_unk60 = -1;
            } else {
                m_unk60 = stat->m_lr > 0.0f ? 1 : -1;
            }
            m_unk61 = 6;
        }
        if (m_unk61 > 0) {
            if (m_unk60 > 0) {
                if (stick.m_x < 0.0f) {
                    stick.m_x = 0.0f;
                }
            } else {
                if (stick.m_x > 0.0f) {
                    stick.m_x = 0.0f;
                }
            }
            m_unk61--;
        }
        stick.m_x *= g_ipStickRange;
        stick.m_y *= g_ipStickRange;
        aiNormalizeStick(&stick);
        m_stickMain = Vec2f(stick);
        m_button.m_mask = (button.m_mask | 0x8000) & 0xFFFF;
        stat->m_ipBuf.update(&stick, &button.m_mask);
        if (m_unk6A > 0) {
            m_unk6A--;
        }
        if (m_unk77 != 0) {
            m_unk77--;
        }
        switch (m_act->m_id) {
        case 0x71:
        case 0x72:
        case 0x30A0:
        case 0x30B0:
            m_unk77 = 10;
            break;
        }
        if (stat->m_situation != 5 && stat->m_situation != 9) {
            if (m_unk78 > 0.0f) {
                m_unk78 -= 0.00390625f;
                if (m_unk78 < 0.0f) {
                    m_unk78 = 0.0f;
                }
            }
            if (m_unk7C > 0.0f) {
                m_unk7C -= 0.0009765625f;
                if (m_unk7C < 0.0f) {
                    m_unk7C = 0.0f;
                }
            }
            if (m_unk80 > 0.0f) {
                m_unk80 -= 0.0009765625f;
                if (m_unk80 < 0.0f) {
                    m_unk80 = 0.0f;
                }
            }
        }
        if (m_unk62 != 0) {
            m_unk62--;
        }
        m_stepFrame++;
    }
    if (m_child != NULL) {
        aiInput* child = m_child;
        bool copy = false;
        if (stat->m_situation == 9 && child->m_md <= 0x79) {
            switch (stat->m_status) {
            case 0x56:
            case 0x57:
            case 0x58:
            case 0x59:
            case 0x5A:
            case 0x5C:
            case 0x5D:
                break;
            default:
                copy = true;
                break;
            }
        } else if (stat->m_situation == 15 || (stat->m_flags & 0x8000) || stat->m_situation == 0x11 || stat->m_situation == 0x17) {
            copy = true;
        }
        if (copy) {
            if (!(child->m_flags & 8)) {
                child->m_flags |= 8;
                if (child->m_md >= 0x79) {
                    child->change_md(0, &aiChrIdx(), 0, 0);
                }
            }
        } else if (child->m_flags & 8) {
            child->m_flags &= ~8;
            if (child->m_md < 0x79) {
                child->change_md(0x79, &aiChrIdx(), 0, 0);
            }
        }
        if (!(m_child->m_flags & 8)) {
            u32 delayedButton = 0;
            Vec2f delayedStick(0.0f, 0.0f);
            stat->m_ipBuf.getData(((aiSystemPar*)aiMgr::getAiSystemPar())->m_unk1F, &delayedStick, &delayedButton);
            int flickJump = (m_button.m_mask >> 15) & 1;
            m_child->child_update(delayedStick, delayedButton, &m_chrIdx, flickJump);
        }
    }
}

aiInput::~aiInput() {
    g_aiMgr->removePlayer(&m_chrIdx);
    if ((m_flags & 0x40) != 0) {
        if (m_pacData != NULL) {
            gfHeapManager::free(m_pacData);
            m_pacData = NULL;
        }
        m_flags &= ~0x40;
    }
    if (m_act != NULL) {
        delete m_act;
        m_act = NULL;
    }
}

// The CPU only fills in the input of its own character: the controller getters return the members of IpHuman that the
// AI wrote this frame.
Vec2f aiInput::getStickMain() const {
    return m_stickMain;
}

Vec2f aiInput::getStickSub() const {
    return m_stickSub;
}

ipPadButton aiInput::getButton() const {
    return m_button;
}

ipPadTrigger aiInput::getTrigger() const {
    return m_trigger;
}

s32 aiInput::getContNo() const {
    return m_contNo;
}

// Turns a stick value in pad units into the -1..1 range of IpHuman: scaled by 1 / g_ipStickRange, clamped, and
// snapped to 0 inside the dead zone.
void aiNormalizeStick(Vec2f* stick) {
    // MATCH-ONLY: MWCC pools literals in first-use order. Reserve the original offsets for constants
    // from missing or out-of-order AI routines, including the signed and unsigned conversion biases.
    (void)(50.0f, 0.6f, -0.6f, 10.0f, 1.5f, 0.1f, 30.0f, 1.0f);
    (void)(5.0f, 0.01f, 90.0f, 0.25f, 0.7f, 70.0f, 0.375f, 100.0f);
    (void)(20.0f, 15.0f, 0.5f, 0.05f, 4.0f, 998001.0f, 500.0f, 12.0f);
    (void)(0.9f, 0.2f, 400.0f, 0.11875f, 80.0f, 120.0f, 0.015625f, 0.3f);
    (void)(5.0, 0.01, -10.0f, 0.4f, 0.99f, 0.75f, 0.8f, 0.35f);
    (void)(0.95f, 0.007f, 2.0f, 40.0f, 0.32f, 3.0f, 0.15f, 0.55f);
    (void)(6.0f, 8.0f, -20.0f, 200.0f, 25.0f, 96.0f, 0.004166667f, -0.5f);
    (void)(1.3f, -50.0f, 0.04f, -1.0f, -0.1f, 0.125f, 0.028571429f, 0.0375f);
    (void)(0.015000001f, 2500.0f, 60.0f, 0.022f, 0.008f, -5.0f, 0.015f, -40.0f);
    (void)(35.0f, -4.0f, 0.0069999998f, 32.0f, 256.0f, 128.0f, 28.0f, 0.00390625f);
    (void)(0.0009765625f, 4503601774854144.0, 4503599627370496.0, 7.0f, 1.1754944e-38f, -1e-05f, 0.0625f, 150.0f);
    (void)(0.0078125f, 2.0, 2.5, 1.1f, 1.2f, -9999.9f, 0.083333336f, -0.3f);
    (void)(26.0f, 9999980000.0f, 900.0f, 10000.0f, 1.0, 1.5, 1600.0f, 0.005f);
    (void)(0.02f, 0.0015f, 0.009f, 55.0f, 0.001f, 0.012f, -5000.0f, -2000.0f);
    (void)(0.03125f, 99999.9f, 1000.0f, -80.0f, -90.0f, 0.003f, 0.85f, 0.0022f);
    (void)(0.45f, 0.725f, -1.3f, 0.0095f, 0.0001f, 11.0f, -0.4f, 0.06f);
    (void)(0.11f, 1.8f, -30.0f, -0.7f, 0.47123894f, 1.4137168f, 1.0610329f, 22.0f);
    (void)(-8.0f, 3.1415927f, 0.03f, -6.0f, -0.8f, 58.0f, 2.5f, -180.0f);

    stick->m_x *= 1.0f / g_ipStickRange;
    stick->m_y *= 1.0f / g_ipStickRange;
    if (stick->m_x > 1.0f) {
        stick->m_x = 1.0f;
    } else if (stick->m_x < -1.0f) {
        stick->m_x = -1.0f;
    }
    if (stick->m_y > 1.0f) {
        stick->m_y = 1.0f;
    } else if (stick->m_y < -1.0f) {
        stick->m_y = -1.0f;
    }
    if (float(__fabs(stick->m_x)) <= g_ipStickDeadZone) {
        stick->m_x = 0.0f;
    }
    if (float(__fabs(stick->m_y)) <= g_ipStickDeadZone) {
        stick->m_y = 0.0f;
    }
}

// HYPOTHESIS: set when a CPU changes its mode; its readers are not known yet.
extern u8 lbl_27_bss_5520;



// Changes the mode to md (1 = attack, 2 = defend; both are weighed against each other by the damage, the lead and the
// rank when the caller asks for one of them without an action; 0x65 / 0x66 = exactly attack / defend), then starts the
// action act, if any. HYPOTHESIS: the meaning of the modes, of unk2 (starts the mode over) and of the tests.
void aiInput::change_md(int md, void* target, int act, int unk2) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiChrIdx* chr = static_cast<aiChrIdx*>(target);
    if (aiChrIdx::IsValid(chr) && chr->m_idx != m_chrIdx.m_idx) {
        m_target.m_idx = chr->m_idx;
        m_unk111 = 1;
    } else {
        m_unk111 = 0;
    }
    lbl_27_bss_5520 = 1;
    if (act != 0) {
        switch (md) {
        case 0x65:
            md = 1;
            break;
        case 0x66:
            md = 2;
            break;
        }
    } else {
        switch (md) {
        case 1:
        case 2: {
            if (g_aiMgr->m_ruleTime > 0 && g_aiMgr->m_ruleTime < 1800) {
                m_unk6A = 0;
            }
            if ((stat->m_flags & 1) && m_unk6C == 2 && m_unk6A == 0) {
                s8 rank = m_par.m_rank;
                if (randf() < 0.01f * rank) {
                    m_unk6A = 1;
                }
            }
            if (m_unk6A > 0) {
                md = m_unk6C;
            } else {
                float base = 50.0f;
                float rate = (100.0f - base) / 100.0f;
                float score = randf();
                float rankRate = 0.01f * m_par.m_rank;
                if (g_aiMgr->m_unk37C > 150.0f) {
                    score = score * rate;
                } else {
                    score = 0.9f * (rate * (0.01f * (100.0f + stat->m_unkC4) * score));
                }
                if (m_unk112) {
                    score += 0.2f;
                } else {
                    float bias = 0.0f;
                    if (g_aiMgr->m_unk374 > stat->m_unkD4) {
                        if (g_aiMgr->m_ruleTime > 0 && g_aiMgr->m_ruleTime < 1800) {
                            bias -= 10.0f;
                        } else {
                            bias -= 0.2f * (g_aiMgr->m_unk374 - stat->m_unkD4);
                        }
                    } else if (stat->m_unkD4 > g_aiMgr->m_unk378) {
                        if (g_aiMgr->m_ruleTime > 0 && g_aiMgr->m_ruleTime < 1800) {
                            bias += 1.0f;
                        } else {
                            bias += 0.3f;
                        }
                    }
                    if (g_aiMgr->m_unk37C < 100.0f && stat->m_unkC4 > 80.0f) {
                        bias += 0.0078125f * (stat->m_unkC4 - 80.0f);
                    } else if (stat->m_unkC4 < 80.0f) {
                        bias -= 0.0078125f * (80.0f - stat->m_unkC4);
                    }
                    if (g_aiMgr->m_numTeams == 2) {
                        bias -= 0.3f;
                    }
                    if (m_par.m_rank < 40) {
                        bias -= 0.1f * (40 - m_par.m_rank);
                    }
                    if (bias > 0.5f) {
                        bias = 0.5f;
                    }
                    score += bias * rankRate;
                }
                if (score <= 0.6f) {
                    md = 1;
                } else {
                    md = 2;
                }
            }
            if (md == 2 && m_target.m_idx != m_chrIdx.m_idx) {
                aiStat* other = aiMgr::get_aiStat(&m_target);
                if (other->m_situation == 5 || other->m_situation == 4 || (other->m_flags & 0x40000000) ||
                    other->m_situation == 9 || (other->m_flags & 0x400000) || other->m_situation == 0xE ||
                    other->m_unk4 == 1 || other->m_unk4 == 4) {
                    md = 1;
                }
            }
            break;
        }
        case 0x65:
            md = 1;
            break;
        case 0x66:
            md = 2;
            break;
        }
    }
    if (m_unk112) {
        switch (md) {
        case 1:
        case 2: {
            m_unk43.m_idx = 0;
            aiStat* leader = aiMgr::get_aiStat(&m_unk43);
            Vec3f diff = stat->m_pos - leader->m_pos;
            float distSq = diff.m_x * diff.m_x + diff.m_y * diff.m_y + diff.m_z * diff.m_z;
            float dist;
            if (static_cast<float>(__fabs(distSq)) <= 1.1754944e-38f) {
                dist = 0.0f;
            } else {
                dist = distSq * rsqrtf(distSq);
            }
            if (dist >= m_par.m_workF14[10] ||
                (g_aiMgr->m_enemyMgr->m_count == 0 && (dist >= m_par.m_workF14[11] || stat->m_floor != leader->m_floor))) {
                md = 8;
            } else if (g_aiMgr->m_enemyMgr->m_count == 0) {
                md = 2;
                if (m_unk43.m_idx == m_chrIdx.m_idx) {
                    md = 5;
                }
            }
            break;
        }
        }
    }
    if ((stat->m_flags & 0x80) || (stat->m_flags & 0x100)) {
        switch (md) {
        case 2:
        case 11:
        case 12:
            md = 1;
            break;
        }
    }
    switch (md) {
    case 5:
        if (g_aiMgr->m_stageKind != 0xB && !stat->chkEnableAway(reinterpret_cast<aiJumpPar*>(&m_par))) {
            float choice = randf();
            md = 2;
            if (choice < 0.5f) {
                act = 0x72;
            } else if (choice < 0.9f) {
                act = 0x31;
            } else {
                act = 0x55;
            }
            m_unk65 = 2.0 + 2.5 * randf();
        }
        break;
    case 0x14:
        if (g_aiMgr->m_unk385) {
            md = 0;
            if (g_aiMgr->m_unk386 || randf() < 0.5f) {
                md = 1;
            }
            md = md ? 2 : 5;
        }
        break;
    }
    switch (stat->m_chrKind) {
    case 0x30:
    case 0x31:
        switch (md) {
        case 2:
            md = 1;
            break;
        }
        break;
    }
    switch (md) {
    case 1:
        if (aiMgr::get_aiStat(&m_target)->m_situation == 0xF) {
            md = 2;
        }
        break;
    }
    switch (m_cpuType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 24:
        switch (md) {
        case 1:
        case 6:
        case 11:
        case 12:
        case 13:
        case 20:
            md = 2;
            break;
        }
        break;
    case 5:
        switch (md) {
        case 1:
            if (aiChrIdx::IsValid(&m_target) && m_target.m_idx != m_chrIdx.m_idx) {
                float range = m_par.m_workF14[1];
                if (stat->get_distance(0.0f, &m_target) < 1.1f * range && randf() < 0.3f) {
                    break;
                }
            }
        case 6:
        case 11:
            md = 2;
            break;
        }
        break;
    case 21:
        switch (md) {
        case 1:
        case 6:
            md = 2;
            break;
        }
        break;
    case 8:
    case 13:
        switch (md) {
        case 2:
            md = 1;
            break;
        }
        break;
    case 11:
    case 12:
        switch (md) {
        case 2:
        case 20:
            md = 1;
            break;
        }
        break;
    }
    if (act == 0) {
        switch (md) {
        case 1:
        case 2:
            if (m_unk6A == 0) {
                m_unk6C = md;
                m_unk6A = md == 1 ? m_par.m_workH54[0] : m_par.m_workH54[1];
            }
            break;
        }
    }
    if (m_md != md || unk2 != 0) {
        aiChrIdx none;
        m_act->act_change(0, &none, 0, 0);
    }
    m_mdPrev = m_md;
    m_md = md;
    m_step = 0;
    m_stepFrame = 0;
    m_unk5C = 0;
    m_unk75 = 0;
    m_flags &= ~0xA6;
    swingChkReset(0);
    if (act != 0) {
        m_act->act_change(act, &m_target, 0, 0);
    }
    if (m_unk65 > 0) {
        m_unk65--;
    }
}

// Whether there is a floor below the point (pos.m_x, y). HYPOTHESIS: name.
static inline u32 aiHasFloorUnder(Vec3f* pos, float y) {
    pos->m_y = y;
    pos->m_z = 0.0f;
    return g_aiMgr->get_under_floor(pos, NULL, NULL, -1, -9999.9f, 0.0f, 0.0f);
}

// Keeps the CPU on the floor it stands on: when the x position predicted `frames` ahead leaves the floor (shrunk by
// `margin`, and kept 30 units inside the stage area) and there is no floor under that point, the stick bias
// m_stickBiasX grows by 0.5 per call towards the floor up to `maxBias`; otherwise it decays to 0 by 1/12 per call.
// The bias is then added to the stick.
// HYPOTHESIS: names; `unk` is passed by the callers but not used.
void aiInput::keepOnFloor(Vec2f* stick, int* unk, float frames, float margin, float maxBias) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    Vec3f pos;
    float floorL = stat->m_floor->m_edgeL.m_x;
    float areaLeft = 30.0f + g_aiMgr->m_areaLeft;
    float diffL = floorL - areaLeft;
    float floorR = stat->m_floor->m_edgeR.m_x;
    float areaRight = g_aiMgr->m_areaRight - 30.0f;
    float diffR = floorR - areaRight;
    pos.m_x = stat->m_pos.m_x + stat->m_speed.m_x * frames;
    float left = margin + nw4r::math::FSelect(diffL, floorL, areaLeft);
    float right = nw4r::math::FSelect(diffR, areaRight, floorR) - margin;
    if ((pos.m_x < left || pos.m_x > right) && !aiHasFloorUnder(&pos, stat->m_pos.m_y)) {
            if (pos.m_x < left) {
                m_stickBiasX += 0.5f;
                if (m_stickBiasX > maxBias) {
                    m_stickBiasX = maxBias;
                }
            } else {
                m_stickBiasX -= 0.5f;
                if (m_stickBiasX < -maxBias) {
                    m_stickBiasX = -maxBias;
                }
            }
    } else if (m_stickBiasX > 0.0f) {
        m_stickBiasX -= 0.083333336f;
        if (m_stickBiasX < 0.0f) {
            m_stickBiasX = 0.0f;
        }
    } else if (m_stickBiasX < 0.0f) {
        m_stickBiasX += 0.083333336f;
        if (m_stickBiasX > 0.0f) {
            m_stickBiasX = 0.0f;
        }
    }
    stick->m_x += m_stickBiasX;
}


// The CPU was hit: starts (or shortens) the reaction delay m_reactWait, picked from the rank's reaction parameters
// when frames <= 0. With a damage record it also counts the hit on the character's aiStat and, when the attacker is
// the CPU's target, raises m_unk118 (by 2..3 after its own swing hit something, else by 1..2 while below 10).
// HYPOTHESIS: the meaning of m_unk118, m_unk74/77/78/7C/80 and of the aiStat fields.
void aiInput::damageStart(soDamage* damage, s16 frames, int unk) {
    if (frames <= 0) {
        int extra = randi(100) < m_par.m_reactExtraRate ? m_par.m_reactExtra : 0;
        frames = m_par.m_reactBase + (extra + randi(m_par.m_reactRand + 1));
    }
    if (m_reactWait == 0 || m_reactWait > frames) {
        m_reactWait = frames;
    }
    if (unk) {
        m_flags |= 1;
    }
    if (damage != NULL) {
        aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
        if (m_swingChr.m_idx >= 0) {
            aiStat* target = aiMgr::get_aiStat(&m_target);
            if (!(stat->m_flags & 1) && stat->m_hitCount == 0 && damage->m_collisionLog.m_taskId == target->m_taskId) {
                m_unk118 += 2.0f + randf();
                if (m_unk118 > 20.0f) {
                    m_unk118 = 20.0f;
                }
            }
            m_swingChr.m_idx = -1;
            m_swingState = 0;
        } else {
            aiStat* target = aiMgr::get_aiStat(&m_target);
            if (!(stat->m_flags & 1) && stat->m_hitCount == 0 && damage->m_collisionLog.m_taskId == target->m_taskId &&
                m_unk118 < 10.0f)
            {
                m_unk118 += 1.0f + randf();
            }
        }
        stat->m_hitCount++;
        if (m_unk74 > 0) {
            m_unk74 = 13;
        }
        m_act->addDefendAirRate(0.3f);
        m_unk78 = 1.2f;
        if (m_unk77 != 0) {
            m_unk80 -= 0.1f;
            if (m_unk80 < 0.0f) {
                m_unk80 = 0.0f;
            }
            m_unk7C += 0.6f;
            if (m_unk7C > 1.5f) {
                m_unk7C = 1.5f;
            }
        }
    }
}

// This CPU's attack hit `target`. When it is the character the swing check was armed for, m_unk118 either decays
// towards 0 by 0.7 (more likely at a higher rank) or moves by a random amount (larger at a lower rank) in a random
// direction; the swing check is then reset. Otherwise m_unk118 decays towards 0 by a random 0..0.3.
// HYPOTHESIS: the meaning of m_unk118 and m_unk62.
void aiInput::swingHit(aiChrIdx* target, soDamage* damage) {
    m_unk62 = 50;
    if (m_swingChr.m_idx >= 0) {
        if (target->m_idx == m_swingChr.m_idx) {
            float chance = randf();
            float rank = 0.01f * float(m_par.m_rank);
            if (chance < 0.1f + 0.8f * rank) {
                if (m_unk118 > 0.0f) {
                    m_unk118 -= 0.7f;
                    if (m_unk118 < 0.0f) {
                        m_unk118 = 0.0f;
                    }
                } else {
                    m_unk118 += 0.7f;
                    if (m_unk118 > 0.0f) {
                        m_unk118 = 0.0f;
                    }
                }
            } else {
                float amount = (0.2f + 0.8f * (1.0f - rank)) * (5.0f * (0.5f + 0.5f * randf()));
                if (randf() < 0.5f) {
                    m_unk118 += amount;
                } else {
                    m_unk118 -= amount;
                }
            }
        }
        m_swingChr.m_idx = -1;
        m_swingState = 0;
    } else if (m_unk118 > 0.0f) {
        m_unk118 -= 0.3f * randf();
        if (m_unk118 < 0.0f) {
            m_unk118 = 0.0f;
        }
    } else {
        m_unk118 += 0.3f * randf();
        if (m_unk118 > 0.0f) {
            m_unk118 = 0.0f;
        }
    }
}

// The nearest opponent of this CPU: a fixed target (get_fix_target) wins; otherwise the nearest fighter of another team,
// preferring, for a registered main character, one that no other registered CPU is after; with jumpCheck, only fighters
// whose floor block this CPU can jump to. In Subspace Emissary mode (m_unk112) the nearest enemy is taken when no fighter
// is. Returns its own slot when there is nobody; distance (optional) gets the distance to the target.
// HYPOTHESIS: the meaning of situation 0xF (counted 1000 units further away) and of the aiStat flags is not known.
s8 aiInput::get_near_target(float* distance, int jumpCheck) {
    s8 target = get_fix_target(distance);
    if (target != m_chrIdx.m_idx) {
        return target;
    }
    aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
    int i;
    int best = m_chrIdx.m_idx;
    aiMgr* mgr = g_aiMgr;
    float bestDist = 99999.9f;
    u32 bestFree = 0;
    s8 selfState;
    if (m_chrIdx.m_idx < 0 || (u32)m_chrIdx.m_idx >= aiMgr::NumChrs) {
        selfState = -1;
    } else {
        selfState = mgr->m_chrState[m_chrIdx.m_idx];
    }
    bool selfRegistered = selfState == 1;
    for (i = 0; i < aiMgr::NumPlayers; i++) {
        aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
        u32 free = 1;
        if (i == m_chrIdx.m_idx) {
            continue;
        }
        u32 flags = other->m_flags;
        if ((flags & 0x8000) != 0 && (flags & 0x40000000) == 0) {
            continue;
        }
        if (other->m_unkCC == self->m_unkCC) {
            continue;
        }
        if (selfRegistered) {
            aiMgr* mgr = g_aiMgr;
            s8 state;
            if (i < 0 || (u32)i >= aiMgr::NumChrs) {
                state = -1;
            } else {
                state = mgr->m_chrState[i];
            }
            if (state == 1 && mgr->getAiCpuTarget(i) == m_target.m_idx) {
                if (bestFree == 1) {
                    continue;
                }
                free = 0;
            }
        }
        if (jumpCheck != 0) {
            // HYPOTHESIS: aiParam's working area holds the rank-blended jump parameters at aiJumpPar's offsets.
            float high;
            if (m_flags & 0x20) {
                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, self);
            } else {
                high = aiParam::get_jump_high((aiJumpPar*)&m_par, self);
            }
            aiMgr* mgr = g_aiMgr;
            if (!mgr->chk_goto_blk(self->m_floor, other->m_floor, self->m_pos.m_x,
                                   aiParam::get_jump_length((aiJumpPar*)&m_par, self), high, self->m_team)) {
                continue;
            }
        }
        float dist = self->get_distance(0.0f, &aiChrIdx(i));
        if (other->m_situation == 0xF) {
            dist += 1000.0f;
        }
        if (bestDist > dist || (free != 0 && bestFree == 0)) {
            bestDist = dist;
            best = i;
            bestFree = free;
        }
    }
    if (m_unk112 != 0 && best == m_chrIdx.m_idx) {
        aiEnemy* enemy = g_aiMgr->m_enemyMgr->getEnemyNear(&self->m_pos, &bestDist);
        if (enemy != NULL) {
            best = enemy->m_index + 0xE;
        }
    }
    if (distance != NULL && best != m_chrIdx.m_idx) {
        *distance = bestDist;
    }
    return best;
}

// The character slot that this CPU has to attack no matter what (the four CPU types 0xE..0x11 of the Subspace Emissary
// "follow player N" scripts), or, when the stage is 0x1C, the slot of the enemy nearest to it. Falls back to its own slot.
// HYPOTHESIS: the meaning of the aiStat flags 0x8000 / 0x40000000 and of m_unkCC (probably the team) is not known.
s8 aiInput::get_fix_target(float* distance) {
    u32 cpuType = m_cpuType;
    if (cpuType >= 0xE && cpuType <= 0x11) {
        s8 target = cpuType - 0xE;
        aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
        aiStat* other = aiMgr::get_aiStat(&aiChrIdx(target));
        if (target != m_chrIdx.m_idx) {
            u32 flags = other->m_flags;
            if ((flags & 0x8000) == 0 || (flags & 0x40000000) != 0) {
                if (other->m_unkCC != self->m_unkCC) {
                    if (distance != NULL) {
                        *distance = self->get_distance(0.0f, &aiChrIdx(target));
                    }
                    return target;
                }
            }
        }
    }
    switch (g_aiMgr->m_stageKind) {
    case 0x1C: {
        aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
        aiEnemy* enemy = g_aiMgr->m_enemyMgr->getEnemyNear(&self->m_center, distance);
        if (enemy != NULL) {
            return enemy->m_index + 0xE;
        }
        break;
    }
    }
    return m_chrIdx.m_idx;
}

int aiInput::md_return(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->m_situation == 5 && stat->m_status != Fighter::Status::Damage_Air && m_act->m_id != 0x2050 && (m_unk116 & 2)) {
        if (++m_unk75 > 4) {
            Vec2f edge = stat->getNearFloorEdge();
            if (stat->chk_over_ground() || stat->m_pos.m_y + 10.0f * stat->m_speed.m_y > edge.m_y - 5.0f) {
                m_act->act_change(0x2050, &aiChrIdx(), 0, 0);
            }
            m_unk75 = 0;
        }
    } else {
        m_unk75 = 0;
    }
    if (m_act->m_id == 0) {
        m_act->act_change(m_par.select_action(0, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A), &aiChrIdx(), 0, 0);
        // A new 0x2040 action far from the floor and above the bottom of the area becomes 0x2010.
        if (m_act->m_id == 0x2040 && stat->get_range_floor(stat->m_lr, &stat->m_pos) < -80.0f &&
            stat->m_pos.m_y > 30.0f + g_aiMgr->m_areaBottom) {
            m_act->act_change(0x2010, &aiChrIdx(), 0, 0);
        }
    }
    return 1;
}

// Ladder (situation 8). The goal height depends on the mode the CPU came from: a little higher than the action goal
// after the modes 5-7/0xB/0x16/0x7A, above or below the CPU after mode 2, the target's position otherwise. Step 1 climbs
// towards it (and gives up after a while, at the top, or on aiStat flag 0x4000000), step 2 picks a side (towards the
// target on the same floor block, else towards the goal), steps 3/4 jump off that way; after 8 frames back to mode 1
// (same floor as the target) or mode 6. HYPOTHESIS: the mode and step meanings follow the map name and the values.
int aiInput::md_ladder(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (!aiChrIdx::IsValid(&m_target) || m_target.m_idx == m_chrIdx.m_idx) {
        target_check();
    }
    aiStat* target = aiMgr::get_aiStat(&m_target);
    switch (m_mdPrev) {
    case 5:
    case 6:
    case 7:
    case 0xB:
    case 0x16:
    case 0x7A:
        if (m_step == 0) {
            m_act->m_goalPos.m_y += 22.0f;
        }
        break;
    case 2:
        m_act->m_goalPos.m_x = stat->m_pos.m_x;
        if (stat->m_pos.m_y > target->m_pos.m_y) {
            m_act->m_goalPos.m_y = 30.0f + stat->m_pos.m_y;
        } else {
            m_act->m_goalPos.m_y = stat->m_pos.m_y - 30.0f;
        }
        break;
    default:
        m_act->m_goalPos.m_x = target->m_pos.m_x;
        m_act->m_goalPos.m_y = target->m_pos.m_y;
        break;
    }
    switch (m_step) {
    case 0:
        m_stepFrame = -8.0f * randf();
        m_step++;
    case 1:
        if (stat->m_situation != 8) {
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (stat->m_pos.m_y > m_act->m_goalPos.m_y) {
            stick->m_y = -1.0f;
            if (m_stepFrame > 10) {
                m_step = 2;
                m_stepFrame = 0;
            }
        } else {
            stick->m_y = 1.0f;
            if (15.0f + stat->m_pos.m_y > m_act->m_goalPos.m_y) {
                if (!aiChrIdx::GetFighterNo(&m_chrIdx)) {
                    m_step = 2;
                    m_stepFrame = 0;
                }
            } else if (stat->m_flags & 0x4000000) {
                m_step = 2;
                m_stepFrame = 0;
            } else if (m_stepFrame > 10 && (stat->m_speed.m_y < 0.001f || m_stepFrame > 180)) {
                m_step = 2;
                m_stepFrame = 0;
            }
        }
        if (m_step == 1) {
            break;
        }
    default:
        if (m_step == 2) {
            if (stat->m_floor == target->m_floor) {
                stick->m_x = stat->get_lr_tgt(&m_target);
            } else {
                stick->m_x = stat->m_pos.m_x < m_act->m_goalPos.m_x ? 1.0f : -1.0f;
            }
            if (stick->m_x > 0.0f) {
                m_step = 3;
            } else {
                m_step = 4;
            }
        } else if (m_step == 3) {
            stick->m_x = 1.0f;
        } else {
            stick->m_x = -1.0f;
        }
        button->m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
        if (m_stepFrame > 8) {
            if (stat->m_floor == target->m_floor) {
                change_md(1, &aiChrIdx(), 0, 0);
            } else {
                change_md(6, &aiChrIdx(), 0, 0);
            }
            return 1;
        }
        break;
    }
    return 1;
}

// Dizzy (situation 9): spin the stick; when the dizzy status 0xEC happens over no ground, steer back towards the stage.
// Any other situation goes back to mode 1. HYPOTHESIS: the meaning of situation 9 and status 0xEC follows the map name.
int aiInput::md_piyo(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->m_situation != 9) {
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (m_par.m_rank >= 20) {
        float angle = 0.03125f * (3.1415927f * float(m_stepFrame)) * (1.0f + 0.03f * float(m_par.m_rank));
        stick->m_x = sin(angle);
        stick->m_y = cos(angle);
    }
    if (stat->m_status == Fighter::Status::Yoshi_Egg && !stat->chk_over_ground()) {
        Vec2f goal;
        m_act->get_return_goal(&goal.m_x, &goal.m_y, 0);
        stick->m_x = stat->m_pos.m_x > goal.m_x ? -1.0f : 1.0f;
    }
    return 1;
}

// Grabbing (situations 10/11). Outside a grab, a CPU above rank 50 that holds chr-stat 4 (HYPOTHESIS: an item throw) may
// switch to mode 0x65 at random, otherwise it goes back to mode 1. Chr-stat 2 for kind 0x1B: press attack (or the stick
// up in the air) every other frame after a rank-dependent wait. Chr-stat 1 for kinds 5/0x20: step 0 picks a pummel
// count (step 1: walk the held character towards the far side first, step 2: attack, step 3: down throw), then after
// a rank-dependent wait press attack or the stick down every other frame. Any other grab starts action 0x1120 on
// the nearest target. HYPOTHESIS: all meanings follow the map name and how the values are used.
int aiInput::md_catch(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    s8 rank;
    if (stat->m_situation != 10 && stat->m_situation != 11) {
        if (stat->chk_chr_stat(4, 1) && !(stat->m_flags & 1)) {
            rank = m_par.m_rank;
            if (rank > 50 && randf() < 0.0069999998f * rank) {
                change_md(0x65, &aiChrIdx(), 0x54, 0);
                return 1;
            }
        }
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (stat->chk_chr_stat(2, 0x1B)) {
        if (m_stepFrame >= (80 - m_par.m_rank) / 4 && !(m_stepFrame & 1)) {
            if (stat->chk_over_ground()) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else {
                stick->m_y = 1.0f;
            }
        }
    } else if (stat->chk_chr_stat(1, 5) || stat->chk_chr_stat(1, 0x20)) {
        switch (m_step) {
        case 0:
            if (m_cpuType == 0x1B || stat->m_chrKind == 0x20 || randf() < 0.2f) {
                rank = m_par.m_rank;
                if (randf() < 0.01f * rank) {
                    m_step = 1;
                } else {
                    m_step = 2;
                    break;
                }
            } else {
                m_step = 3;
                break;
            }
        case 1:
            if (!(stat->m_flags & 1) && m_stepFrame < 8) {
                float front = stat->get_range_floor(stat->m_lr, &stat->m_pos);
                if (front > stat->get_range_floor(-stat->m_lr, &stat->m_pos)) {
                    stick->m_x = -0.5f * stat->m_lr;
                    break;
                }
                m_step++;
            } else {
                m_step++;
            }
            break;
        }
        int step = m_step;
        if (step > 1 && m_stepFrame >= (70 - m_par.m_rank) / 2 && !(m_stepFrame & 1)) {
            if (step != 3) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else {
                stick->m_y = -1.0f;
            }
        }
    } else if (m_act->m_id != 0x1120) {
        m_target.m_idx = get_near_target(NULL, 0);
        m_act->act_change(0x1120, &aiChrIdx(), 0, 0);
    }
    return 1;
}

// Swimming (situation 12). Step 0 picks the way out: from the deep water or a dive/rise/drown status head for the return
// goal (step 1), otherwise swim up where the CPU is (step 2). Step 1 steers to the goal and moves on to step 2 once nothing
// is above the head; each step gives up after a while. Leaving the water goes to mode 7 over ground, 3 otherwise.
// HYPOTHESIS: the meaning of aiStat::m_unkC0 == 2 and of the modes 3 and 7.
int aiInput::md_swim(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->m_situation != 12) {
        change_md(stat->chk_over_ground() ? 7 : 3, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (m_step == 0) {
        if (stat->m_unkC0 != 2 && stat->m_status != Fighter::Status::Swim_Dive &&
            stat->m_status != Fighter::Status::Swim_Rise && stat->m_status != Fighter::Status::Swim_Up &&
            stat->m_status != Fighter::Status::Swim_Drown_Out) {
            m_act->m_goalPos.m_x = stat->m_pos.m_x;
            m_stepFrame = 0;
            m_step = 2;
        } else {
            Vec2f goal;
            m_act->get_return_goal(&goal.m_x, &goal.m_y, 0);
            m_act->set_goal_inf(goal.m_x, goal.m_y, stat->m_floor, NULL);
            m_step = 1;
        }
    }
    switch (m_step) {
    case 1:
        stick->m_x = stat->m_pos.m_x > m_act->m_goalPos.m_x ? -1.0f : 1.0f;
        if (stat->m_status != Fighter::Status::Swim_Dive && stat->m_status != Fighter::Status::Swim_Rise &&
            stat->m_status != Fighter::Status::Swim_Up && stat->m_status != Fighter::Status::Swim_Drown_Out) {
            Vec2f pos;
            Vec2f up(stat->m_pos.m_x, 10.0f + stat->m_pos.m_y);
            float x, y;
            y = stat->m_pos.m_y;
            x = stat->m_pos.m_x;
            pos.m_x = x;
            pos.m_y = y;
            if (!g_aiMgr->chk_cl_cross(&pos, &up, 0x1C, NULL, NULL)) {
                m_stepFrame = 0;
                m_step++;
                break;
            }
        }
        if (m_stepFrame >= 50) {
            m_step = 0;
        }
        break;
    case 2: {
        float dx = m_act->m_goalPos.m_x - stat->m_pos.m_x;
        if (dx > 10.0f) {
            stick->m_x = 1.0f;
        } else if (dx < -10.0f) {
            stick->m_x = -1.0f;
        }
        stick->m_y = 1.0f;
        if (m_stepFrame >= 16) {
            m_step = 0;
        }
        break;
    }
    }
    return 1;
}

// Gliding (situation 16). Step 0 starts a random delay (the frame counter goes negative) before the stick may point down.
// Step 1 presses attack at a near enemy in front; over ground the CPU dives down and, near the floor, lands with an
// attack (at random, more often at a higher rank) or gives up gliding; over no ground it steers its height back towards
// the middle of the floor block. HYPOTHESIS: the meaning of the steps follows the map name and how the values are used.
int aiInput::md_glide(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->m_situation != 16) {
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (m_step == 0) {
        m_stepFrame = -60.0f * randf();
        m_step++;
    }
    if (m_step == 1) {
        float dist;
        s8 target = get_near_target(&dist, 0);
        if (target != m_chrIdx.m_idx && dist < 20.0f) {
            if (stat->m_lr * stat->get_lr_tgt(&aiChrIdx(target)) > 0.0f && !stat->m_ipBuf.getButton(0)) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            }
        }
    }
    if (stat->chk_over_ground()) {
        if (m_stepFrame >= 0) {
            stick->m_y = -1.0f;
        }
        if (m_step == 1 && stat->m_pos.m_y + 10.0f * stat->m_speed.m_y < 5.0f + stat->m_floor->m_bottom &&
            !stat->m_ipBuf.getButton(0)) {
            s8 rank = m_par.m_rank;
            if (70.0f * randf() < rank) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else {
                m_step++;
            }
        }
    } else {
        m_stepFrame--;
        AiClBlock* floor = stat->m_floor;
        if (stat->m_lr * (0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) - stat->m_pos.m_x) > 0.0f) {
            if (stat->m_pos.m_y > 10.0f + floor->m_bottom) {
                if (stat->m_speed.m_y > -0.15f) {
                    stick->m_y = -0.4f;
                }
            } else if (stat->m_speed.m_y < 0.1f) {
                stick->m_y = 0.4f;
            }
        } else {
            stick->m_y = 1.0f;
        }
    }
    return 1;
}

// Idle while no opponent is a threat. Any active opponent (not flagged 0x8000, and not in situation 5 unless the CPU's rank is
// 60+ and the opponent's flag 1 is clear), or, above rank 45, a near enemy or an item to pick up, ends the mode; so do the
// Made-in-Wario AI data (mode 0x66) and a dangerous floor (mode 5). Step 0 waits for a free ground state (the Pokemon
// kinds 0x1D-0x1F may press special with the stick down), step 1 taunts at random unless an opponent is on the respawn
// platform, step 2 waits and goes back to mode 1.
// HYPOTHESIS: the meaning of m_flags 4, of aiStat flags 0x8000/1, situation 5 and of the modes 1, 5 and 0x66.
int aiInput::md_relax(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    bool rebirth = false;
    if (!(m_flags & 4)) {
        int i;
        int rank = m_par.m_rank;
        for (i = 0; i < 7; i++) {
            aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
            if (i == m_chrIdx.m_idx || other->m_unkCC == stat->m_unkCC) {
                continue;
            }
            if (other->m_status == Fighter::Status::Rebirth) {
                rebirth = true;
            }
            if (other->m_flags & 0x8000) {
                continue;
            }
            if (other->m_situation == 5 && (rank < 60 || (other->m_flags & 1))) {
                continue;
            }
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (rank > 45 && (g_aiMgr->m_enemyMgr->getEnemyNear(&stat->m_center, NULL) != NULL ||
                          aiMgr::getWeaponMgr()->m_hasPickupItem)) {
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
    }
    if (aiMgr::getMadeinAiData(false)) {
        change_md(0x66, &m_target, 0x90, 0);
        return 1;
    }
    AiClBlock* floor = stat->m_floor;
    int team = stat->m_team;
    bool danger = (floor->m_flags & 0x1000) || floor->chk_fl_danger(team);
    if (danger) {
        change_md(5, &aiChrIdx(), 0, 0);
        return 1;
    }
    switch (m_step) {
    case 0:
        if (stat->chk_stat_gr_free()) {
            switch (stat->m_chrKind) {
            case 0x1D:
            case 0x1E:
            case 0x1F:
                if (stat->chk_chr_stat(1, -1) || randf() < 0.1f) {
                    stick->m_y = -1.0f;
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                }
                break;
            }
            m_stepFrame = -20.0f * randf();
            m_step++;
        }
        break;
    case 1:
        if (m_stepFrame >= 0) {
            if (!rebirth) {
                float r = randf();
                if (r < 0.3f) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Appeal_Hi);
                } else if (r < 0.6f) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Appeal_Lw);
                } else if (r < 0.9f) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Appeal_S);
                }
            }
            m_flags &= ~4;
            m_stepFrame = -180.0f * randf() - 120.0f;
            m_step++;
        }
        break;
    default:
        if (m_stepFrame >= 0) {
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
        break;
    }
    return 1;
}

// Smash DI (HYPOTHESIS: the map's "slide"): while the character is being launched (aiStat flag 0x400000) the stick is held
// against the attacker's direction; m_unk74 (set by damageStart) counts down faster after a single hit and ends the mode.
// Below rank 60 a random away-and-up/down direction is kept for 30 frames; from rank 60 a stronger one is picked and
// decays every frame. HYPOTHESIS: aiAct::m_unk0[0..1] holds the chosen stick between frames.
int aiInput::md_slide(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (!(stat->m_flags & 0x400000)) {
        if (stat->m_hitCount <= 1) {
            m_unk74 -= 2;
        } else {
            m_unk74 -= 1;
        }
        if (m_unk74 <= 0) {
            m_unk74 = 0;
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
    }
    float rate = 0.01f * float(m_par.m_rank);
    if (rate < 0.6f) {
        switch (m_step) {
        case 0:
            if (rate >= 0.4f) {
                m_act->m_unk0[0] = -0.8f * stat->get_lr_tgt(&m_target);
            } else {
                m_act->m_unk0[0] = -0.8f * ((0.2f + rate) * stat->get_lr_tgt(&m_target));
            }
            m_act->m_unk0[1] = (0.4f + rate) * (randf() < 0.3f ? 1.0f : -1.0f);
            m_stepFrame = -30;
            m_step++;
            break;
        default:
            stick->m_x = m_act->m_unk0[0];
            stick->m_y = m_act->m_unk0[1];
            if (m_stepFrame >= 0) {
                m_step = 0;
            }
            break;
        }
    } else {
        switch (m_step) {
        case 0:
            m_act->m_unk0[0] = -0.7f * stat->get_lr_tgt(&m_target);
            m_act->m_unk0[1] = -1.0f + (1.0f - rate);
            if (randf() < 0.3f) {
                m_act->m_unk0[1] *= -1.0f;
            }
            m_stepFrame = -20.0f + 10.0f * rate;
            m_step++;
        }
        stick->m_x = m_act->m_unk0[0];
        stick->m_y = m_act->m_unk0[1];
        m_act->m_unk0[0] *= 0.3f;
        if (__fabsf(m_act->m_unk0[0]) < 0.2f) {
            m_act->m_unk0[0] = 0.0f;
        }
        m_act->m_unk0[1] *= 0.3f;
        if (__fabsf(m_act->m_unk0[1]) < 0.2f) {
            m_act->m_unk0[1] = 0.0f;
        }
        if (m_stepFrame >= 0) {
            m_step = 0;
        }
    }
    return 1;
}

// Defined here, between the aiInput functions of the original unit.
aiWeaponMgr* aiMgr::getWeaponMgr() {
    return g_aiMgr->m_weaponMgr;
}

// Drops through a pass-through floor on purpose: while falling (speed y < -0.3) on a floor with flags, with no button
// held, when both ends of the floor have the same block 5 units below and that block is safe, the CPU may press the
// stick down (stick y = -1) at random (chance 0.015 per rank above 40) in the modes that go to a goal block that is
// this block, or when the target is on (or the target's floor is about level with) the block below; only when the
// predicted path over the next 2 frames crosses a floor line. HYPOTHESIS: names and the meaning of the modes and flags.
void aiInput::auto_passfall(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (m_par.m_rank >= 45 && button->m_mask == 0 && stat->m_unkC0 == 1 && stat->m_floor->m_flags != 0 &&
        stat->m_speed.m_y < -0.3f && (stat->m_flags & 0x80000)) {
        bool danger = false;
        AiClBlock* blockL = NULL;
        AiClBlock* blockR = NULL;
        aiMgr* mgr = g_aiMgr;
        Vec3f posL(stat->m_floor->m_edgeL.m_x, stat->m_floor->m_edgeL.m_y - 5.0f, 0.0f);
        Vec3f posR(stat->m_floor->m_edgeR.m_x, stat->m_floor->m_edgeR.m_y - 5.0f, 0.0f);
        mgr->get_under_floor(&posL, &blockL, NULL, -1, -9999.9f, 0.0f, 0.0f);
        mgr->get_under_floor(&posR, &blockR, NULL, -1, -9999.9f, 0.0f, 0.0f);
        if (blockL != NULL && blockL == blockR) {
        int team = stat->m_team;
        if ((blockL->m_flags & 0x1000) || blockL->chk_fl_danger(team)) {
            danger = true;
        }
        if (!danger) {
        bool pass = false;
        float chance = 0.015f * float(m_par.m_rank - 40);
        switch (m_md) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 11:
        case 22:
        case 122:
            if (blockL->chk_key(&m_act->m_goalJointId)) {
                pass = true;
            }
            break;
        default: {
            aiStat* target = aiMgr::get_aiStat(&m_target);
            if (m_act->m_id == 0x10A0) {
                if (blockL == target->m_floor) {
                    pass = true;
                    break;
                }
                if (!(stat->m_floor->m_flags & 0xC0) && (blockL->m_flags & 0xC0)) {
                    pass = true;
                    break;
                }
            }
            float top = stat->m_floor->m_top;
            if (blockL->m_top > top - 26.0f) {
                if (target->m_floor == stat->m_floor) {
                    chance *= 0.5f;
                    pass = true;
                } else if ((target->m_floor == blockL || target->m_pos.m_y < top - 1.0f) && stat->m_situation != 14) {
                    pass = true;
                }
            } else if (target->m_pos.m_y < top - 1.0f && (stat->m_situation != 14 || target->m_floor != blockL)) {
                pass = true;
            }
            break;
        }
        }
        if (pass && randf() < chance) {
            Vec2f speed = stat->m_speed;
            speed *= 2.0f;
            Vec2f from;
            Vec2f to(stat->m_pos.m_x + speed.m_x, stat->m_pos.m_y + speed.m_y);
            float x, y;
            y = stat->m_pos.m_y;
            x = stat->m_pos.m_x;
            from.m_x = x;
            from.m_y = y;
            if (mgr->chk_cl_cross(&from, &to, 2, NULL, NULL)) {
                stick->m_y = -1.0f;
            }
        }
        }
        }
    }
}

// Picks a character to pay attention to in the idle modes (1, 2, 6, 11, 12) while the CPU can act: the nearest other
// fighter (by centre) that is an enemy flagged 0x100, flagged 0x80, or an enemy in state 1/7; with none, under flag
// 0x200000 (or as CPU type 4, 30% of the time) the nearest target. Within 100 units (30 when another fighter of
// another m_unkCC was seen) and at random by rank it becomes the target: an enemy within 30 units in x is attacked
// (mode 0x65), a fighter in status 0xBE further than 30 units away is approached (mode 0x66), else the CPU waits
// (mode 5) and, as fighter kind 0x2E near a target flagged 0x80, may use its up special (stick up + special) when
// nothing is above it; returns 1 in that case. HYPOTHESIS: names, the meaning of the flags, modes and actions.
int aiInput::attention_check(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if ((stat->m_flags & 0x20000) || (stat->m_flags & 0x100)) {
        return 0;
    }
    switch (m_md) {
    case 1:
    case 2:
    case 6:
    case 11:
    case 12:
        if (stat->chk_stat_gr_free() || stat->chk_stat_air_free()) {
    s8 rank;
    int best = -1;
    bool other = false;
    float bestDist = 9999980000.0f;
    int i;
    for (i = 0; i < aiMgr::NumPlayers; i++) {
        aiStat* chr = aiMgr::get_aiStat(&aiChrIdx(i));
        if (i == m_chrIdx.m_idx) {
            continue;
        }
        if (chr->m_flags & 0x8000) {
            continue;
        }
        if ((chr->m_team != stat->m_team && (chr->m_flags & 0x100)) || (chr->m_flags & 0x80) ||
            (chr->m_team != stat->m_team && chr->chk_chr_stat(1, 7))) {
            Vec3f diff = stat->m_center - chr->m_center;
            float dist = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            if (bestDist > dist) {
                bestDist = dist;
                best = i;
            }
        } else if (chr->m_unkCC != stat->m_unkCC) {
            other = true;
        }
    }
    if (best < 0 && ((stat->m_flags & 0x200000) || (m_cpuType == 4 && randf() < 0.3f))) {
        best = get_near_target(&bestDist, 0);
        bestDist *= bestDist;
        other = m_cpuType == 4;
    }
    if (best >= 0 && bestDist < (other ? 900.0f : 10000.0f)) {
        rank = m_par.m_rank;
        if (randf() <= 0.015f * rank) {
            m_target.m_idx = best;
            aiStat* target = aiMgr::get_aiStat(&m_target);
            if (target->m_team != stat->m_team && target->chk_chr_stat(1, 7)) {
                if (__fabsf(stat->m_center.m_x - target->m_center.m_x) < 30.0f) {
                    if (stat->m_flags & 1) {
                        change_md(0x65, &m_target, stat->m_unkA8 > 0 ? 0x55 : 0x3060, 0);
                    } else {
                        change_md(0x65, &m_target, randf() < 0.7f ? 0x72 : 0x21, 0);
                    }
                    m_unk111 = 0;
                }
            } else if (target->m_status == 0xBE && stat->get_range(0.0f, &m_target) > 30.0f) {
                if (m_md != 2) {
                    change_md(0x66, &m_target, 0x3010, 0);
                }
            } else {
                change_md(5, &aiChrIdx(), 0, 0);
                m_flags |= 2;
                m_unk65 = 1.0 + 1.5 * randf();
                m_unk5C = 70;
                if (stat->m_chrKind == 0x2E && bestDist < 1600.0f) {
                    if (aiMgr::get_aiStat(&aiChrIdx(best))->m_flags & 0x80) {
                        rank = m_par.m_rank;
                        if (randf() <= 0.005f * rank) {
                            Vec2f from;
                            Vec2f to(stat->m_pos.m_x, 100.0f + stat->m_pos.m_y);
                            float x, y;
                            y = stat->m_pos.m_y;
                            x = stat->m_pos.m_x;
                            from.m_x = x;
                            from.m_y = y;
                            if (!g_aiMgr->chk_cl_cross(&from, &to, 0xFF, NULL, NULL)) {
                                stick->m_y = 1.0f;
                                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                                m_unk70 = 5.0f * randf();
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
        }
        break;
    }
    return 0;
}

// Half of a character's width plus height, the reach snake_c4_check adds to the C4's radius. HYPOTHESIS: name.
static inline float aiHalfSize(aiChrIdx* idx) {
    float height = aiParam::get_height(idx);
    float width = aiParam::get_width(idx);
    return 0.5f * (width + height);
}

// Snake's C4 (weapon kind 0x18): in modes 1, 2, 5, 6 and 11, while the CPU can act over ground and its own C4 is
// planted at least 32 units beyond its reach, it detonates the C4 (stick down + special) when an opponent (another
// m_unkCC) comes within 5 units of it, at random by rank, then waits (mode 0) and returns 1. m_unk70 is the delay
// before the next check: 30-60 frames plus up to 50 more at a low rank after a detonation, 10-40 plus the same while
// idle. HYPOTHESIS: names; chk_chr_stat(1, -1) is taken to mean "is Snake"; the meaning of m_unkCC.
int aiInput::snake_c4_check(Vec2f* stick, ipPadButton* button) {
    s8 rank;
    Vec2f diff;
    int i;
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->chk_chr_stat(1, -1)) {
        switch (m_md) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 11:
            if ((stat->chk_stat_gr_free() || stat->chk_stat_air_free()) && stat->chk_over_ground()) {
                aiWeaponMgr* weaponMgr = (g_aiMgr, g_aiMgr->m_weaponMgr); // MATCH-ONLY: the comma keeps a temporary
                if (weaponMgr->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), 0x18) > 0) {
                    aiWeapon* c4 = weaponMgr->enum_searched();
                    float size = aiHalfSize(&m_chrIdx);
                    float range = 32.0f + (c4->m_radius + size);
                    diff.m_x = c4->m_pos.m_x;
                    diff.m_y = c4->m_pos.m_y;
                    diff.m_x -= stat->m_center.m_x;
                    diff.m_y -= stat->m_center.m_y;
                    if (diff.m_x * diff.m_x + diff.m_y * diff.m_y >= range * range) {
                        if (m_unk70 > 0) {
                            m_unk70--;
                            return 0;
                        }
                        for (i = 0; i < aiMgr::NumPlayers; i++) {
                            aiChrIdx idx;
                            idx.m_idx = i;
                            aiStat* chr = aiMgr::get_aiStat(&idx);
                            if (i == m_chrIdx.m_idx || (chr->m_flags & 0x8000) || chr->m_unkCC == stat->m_unkCC) {
                                continue;
                            }
                            float size = aiHalfSize(&idx);
                            float range = 5.0f + (c4->m_radius + size);
                            diff.m_x = c4->m_pos.m_x;
                            diff.m_y = c4->m_pos.m_y;
                            diff.m_x -= chr->m_center.m_x;
                            diff.m_y -= chr->m_center.m_y;
                            if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < range * range) {
                                rank = m_par.m_rank;
                                if (100.0f * randf() <= rank) {
                                    stick->m_y = -1.0f;
                                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                                    rank = m_par.m_rank;
                                    float wait = 30.0f + 30.0f * randf();
                                    float extra = 0.5f * (100 - rank);
                                    m_unk70 = wait + extra;
                                    change_md(0, &aiChrIdx(), 0, 0);
                                    return 1;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
    }
    if (m_unk70 <= 0) {
        rank = m_par.m_rank;
        float wait = 10.0f + 30.0f * randf();
        float extra = 0.5f * (100 - rank);
        m_unk70 = wait + extra;
    }
    return 0;
}

// Danger avoidance, in modes 1, 2, 6, 11, 12, 13 and 20: falling in the air into a danger zone, jump (or, for the
// characters 0x12, 0x2E and 0x2F, special up); while the stage has danger zones and the CPU is in one, pick the nearest
// opponent at random by rank and run away (mode 5), except on the stages 7 and 0x33 where a gimmick close by or coming
// closer makes it start mode 2 with a dodge action; otherwise, when the target (characters 6 and 0x13) is in a
// matching state in front of it at the same height, start mode 1 with action 0x80 or 0x71. Always returns 0.
// HYPOTHESIS: names; the action numbers, the stage kinds and the meaning of m_unk35A/m_unk35C (taken to count the
// danger zones), aiStat::m_unkD4 and aiMgr::m_unk374/m_unk378.
int aiInput::danger_check(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    switch (m_md) {
    case 1:
    case 2:
    case 6:
    case 11:
    case 12:
    case 13:
    case 20:
        if (stat->chk_stat_air_free() && stat->m_speed.m_y < 0.0f &&
            aiMgr::chkDangerZone((Vec2f*)&stat->m_center, stat->m_team, 0x10))
        {
            if (stat->m_unkA8 > 0) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
            } else {
                switch (stat->m_chrKind) {
                case 0x12:
                case 0x2E:
                case 0x2F:
                    stick->m_y = 1.0f;
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                    break;
                }
            }
        }
        bool zones = g_aiMgr->m_unk35A != 0 || g_aiMgr->m_unk35C != 0;
        if (zones && stat->chkDangerZoneAway() && (stat->chk_stat_gr_free() || stat->chk_stat_air_free())) {
            s8 rank = m_par.m_rank;
            if (randf() <= 0.02f * rank) {
                m_target.m_idx = get_near_target(NULL, 0);
                aiStat* target = aiMgr::get_aiStat(&m_target);
                switch (g_aiMgr->m_stageKind) {
                case 7:
                case 0x33: {
                    aiWeaponMgr* weaponMgr = g_aiMgr->m_weaponMgr;
                    if (weaponMgr->search_gimmic(&stat->m_pos, 100.0f) > 0) {
                        aiWeapon* gimmick = weaponMgr->near_searched((Vec2f*)&stat->m_pos);
                        float dx = gimmick->m_pos.m_x - stat->m_pos.m_x;
                        if (__fabsf(dx) < 30.0f || gimmick->m_velocity.m_x * dx < 0.0f) {
                            switch (g_aiMgr->m_stageKind) {
                            case 7: {
                                float r = randf();
                                u16 act = stat->chk_stat_gr_free() ? 0x71 : 0x3060;
                                if (r < 0.5f) {
                                    if (dx * (target->m_pos.m_x - stat->m_pos.m_x) < 0.0f) {
                                        act = 0x52;
                                    }
                                } else if (dx * stat->m_lr > 0.0f) {
                                    act = 0x55;
                                }
                                change_md(2, &m_target, act, 0);
                                return 0;
                            }
                            }
                            u16 act;
                            if (stat->m_unkA8 <= 0) {
                                act = stat->chk_stat_gr_free() ? 0x71 : 0x3060;
                            } else {
                                float r = randf();
                                act = 0x54;
                                if (r < 0.2f) {
                                    act = 0x80;
                                } else if (r < 0.5f) {
                                    if (dx * (target->m_pos.m_x - stat->m_pos.m_x) > 0.0f) {
                                        act = 0x52;
                                    }
                                } else if (r < 0.8f) {
                                    if (dx * stat->m_lr < 0.0f) {
                                        act = 0x55;
                                    }
                                }
                            }
                            change_md(2, &m_target, act, 0);
                            return 0;
                        }
                    }
                    break;
                }
                }
                if (!(stat->m_floor->m_flags & 0x1000) && target->m_floor == stat->m_floor &&
                    (stat->m_unkD4 < g_aiMgr->m_unk374 || stat->m_unkD4 == g_aiMgr->m_unk378))
                {
                    return 0;
                }
                change_md(5, &aiChrIdx(), 0, 0);
                m_flags |= 2;
                m_unk5C = 70;
            }
        } else {
            aiStat* target = aiMgr::get_aiStat(&m_target);
            switch (target->m_chrKind) {
            case 6:
            case 0x13:
                if (target->chk_chr_stat(2, -1) && (stat->chk_stat_gr_free() || stat->m_situation == 3)) {
                    float dy = __fabsf(stat->m_center.m_y - target->m_center.m_y);
                    if (dy < 0.6f * aiParam::get_height(&m_chrIdx)) {
                        float dx = target->m_lr * (stat->m_pos.m_x - target->m_pos.m_x);
                        if (dx > 1.0f && dx < 200.0f) {
                            s8 rank = m_par.m_rank;
                            if (randf() <= 0.0015f * rank) {
                                if (randf() < 0.4f && dx > 25.0f) {
                                    change_md(1, &m_target, 0x80, 0);
                                } else {
                                    change_md(1, &m_target, 0x71, 0);
                                }
                                return 0;
                            }
                        }
                    }
                }
                break;
            }
        }
        break;
    }
    return 0;
}

// Using the Final Smash (mode 0xF) once the CPU holds it (aiStat flags 0x400/0x800): with flag 0x800 at once; else,
// in the modes 1, 2, 5, 6, 11, 12 and 0x16 when no opponent (another m_unkCC) holds flag 0x20000, or in mode 3 for the
// characters listed there, depending on the character: when over the ground, when the target is close, when the
// target (led by its speed at a higher rank) is in front within reach at about the same height, or at once. The
// characters 1, 5 and 8 first walk to the centre block of a small stage (mode 0x16). m_finalWait delays the next
// check. Always returns 0. HYPOTHESIS: names; the meaning of the character groups and of the flags.
int aiInput::final_check(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiStat* target = aiMgr::get_aiStat(&m_target);
    if (stat->m_flags & 0x800) {
        change_md(0xF, &aiChrIdx(), 0, 0);
        m_step = 20;
    } else if (m_finalWait > 0) {
        m_finalWait--;
    } else {
    int checkSelf = 1;
    int checkTarget = 0;
    switch (m_md) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 11:
    case 12:
    case 0x16: {
        int i;
        for (i = 0; i < aiMgr::NumPlayers; i++) {
            aiStat* chr = aiMgr::get_aiStat(&aiChrIdx(i));
            if (i == m_chrIdx.m_idx || chr->m_unkCC == stat->m_unkCC || (chr->m_flags & 0x8000)) {
                continue;
            }
            if (chr->m_flags & 0x20000) {
                break;
            }
        }
        if (i < aiMgr::NumPlayers) {
            return 0;
        }
        switch (stat->m_chrKind) {
        case 0x11:
            checkTarget = 1;
            break;
        }
        break;
    }
    case 3:
        switch (stat->m_chrKind) {
        case 0x04:
        case 0x06:
        case 0x07:
        case 0x13:
        case 0x15:
        case 0x19:
        case 0x1B:
        case 0x21:
        case 0x2C:
        case 0x2E:
        case 0x2F:
            checkSelf = 0;
            break;
        case 0x02:
        case 0x0D:
        case 0x0E:
        case 0x11:
        case 0x16:
        case 0x22:
        case 0x29:
            checkSelf = 0;
            checkTarget = 1;
            break;
        default:
            return 0;
        }
        break;
    default:
        return 0;
    }
    if (stat->m_flags & 0xC00) {
    switch (stat->m_chrKind) {
    case 0x00:
    case 0x03:
        if (stat->chk_stat_gr_free() && m_md != 6 && stat->chk_over_ground()) {
            change_md(0xF, &aiChrIdx(), 0, 0);
            if (m_md == 0xF) {
                m_step = 10;
            }
        }
        break;
    case 0x01:
    case 0x05:
    case 0x08: {
        if (m_par.m_rank > 40 && aiMgr::isSmallMap()) {
            s8 rank = m_par.m_rank;
            if (randf() < 0.009f * rank) {
                AiClBlock* floor = stat->m_floor;
                float dist = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x);
                dist -= stat->m_pos.m_x;
                dist = __fabsf(dist);
                dist -= aiParam::get_width(&m_chrIdx);
                if (g_aiMgr->get_center_block(stat->m_team) != stat->m_floor || dist > 30.0f) {
                    if (m_md != 0x16) {
                        change_md(0x16, &aiChrIdx(), 0, 0);
                    }
                    m_finalWait = 10.0f + 10.0f * randf();
                    break;
                }
            }
        }
        if ((stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_situation == 3) &&
            (!checkSelf || stat->chk_over_ground()) && (!checkTarget || target->chk_over_ground()) && stat->get_distance(0.0f, &m_target) < 30.0f) {
            change_md(0xF, &aiChrIdx(), 0, 0);
        }
        break;
    }
    case 0x02:
    case 0x09:
    case 0x0D:
    case 0x0E:
    case 0x11:
    case 0x14:
    case 0x16:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x22:
    case 0x29:
        if ((stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_situation == 3) &&
            (!checkSelf || stat->chk_over_ground()) && (!checkTarget || target->chk_over_ground())) {
            float lead = 30.0f;
            switch (stat->m_chrKind) {
            case 0x02:
            case 0x22:
            case 0x29:
                lead = 0.0f;
                break;
            case 0x0D:
            case 0x0E:
            case 0x16:
                lead = 8.0f;
                break;
            }
            Vec2f pos;
            if (m_par.m_rank >= 20) {
                float t = lead / 80.0f * (m_par.m_rank - 20);
                float leadX = target->m_speed.m_x * t;
                float leadY = target->m_speed.m_y * t;
                pos.m_x = target->m_center.m_x;
                pos.m_y = target->m_center.m_y;
                pos.m_x = leadX + pos.m_x;
                pos.m_y = leadY + pos.m_y;
            } else {
                pos.m_x = target->m_center.m_x;
                pos.m_y = target->m_center.m_y;
            }
            float targetWidth = aiParam::get_width(&m_target);
            float width = aiParam::get_width(&m_chrIdx);
            float reach = width + targetWidth;
            float dx = stat->m_lr * (pos.m_x - stat->m_center.m_x) - reach;
            float range;
            switch (stat->m_chrKind) {
            case 0x0D:
            case 0x0E:
            case 0x11:
            case 0x14:
                range = 150.0f;
                break;
            default:
                range = 55.0f;
                break;
            }
            if (dx < range && dx > 1.0f && __fabsf(stat->m_center.m_y - pos.m_y) < 0.7f * target->m_unkA4) {
                change_md(0xF, &aiChrIdx(), 0, 0);
            }
        }
        break;
    default:
        if (m_md != 6 && (stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_situation == 3) &&
            (!checkSelf || stat->chk_over_ground()) && (!checkTarget || target->chk_over_ground())) {
            change_md(0xF, &aiChrIdx(), 0, 0);
        }
        break;
    }
    }
    }
    return 0;
}

// The length of a vector from its squared length (0 for a denormal). HYPOTHESIS: the same inline as in ai_stat.cpp.
static inline float aiLengthOf(float lengthSq) {
    float length;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}

// One frame of a sub-character's controller (Nana). It copies the parent's delayed input (stick, button) and corrects it
// to stay beside the parent; when the two are apart, or the character is in a special situation, one of the modes
// 0x7A..0x7F takes over: 0x7A walks to the parent, 0x7B holds a ledge, 0x7C runs an action of its own, 0x7D climbs a
// ladder, 0x7E holds an opponent, 0x7F swims; 0x79 is the plain copy.
// HYPOTHESIS: the meaning of the modes follows the handlers they call and the situations that start them.
void aiInput::child_update(Vec2f stick, u32 button, const aiChrIdx* parentIdx, int flickJump) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiStat* parent = aiMgr::get_aiStat(parentIdx);
    float way; // MATCH-ONLY: one variable for the height test here and the walking direction of mode 0x7A
    float near = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_unk0 * stat->m_scale.m_x;
    float follow = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_followDist * stat->m_scale.m_x;
    float gap = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_unk8 * stat->m_scale.m_x;
    float slack = 1.5f * stat->m_scale.m_x;
    way = 20.0f * stat->m_scale.m_x;
    float slowRange = 50.0f * stat->m_scale.m_x;
    float slowAhead = 10.0f * stat->m_scale.m_x;
    float close = 7.0f * stat->m_scale.m_x;
    float tooClose = 5.0f * stat->m_scale.m_x;
    bool waiting = true;
    bool copied = false;
    if (!(stat->m_flags & 0x80000000)) {
        return;
    }
    Vec3f diff;
    diff = parent->m_pos - stat->m_pos;
    float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
    float sameWay = stat->m_lr * parent->m_lr;
    if (m_md == 0) {
        change_md(0x79, &aiChrIdx(), 0, 0);
    }
    if ((dist <= near && diff.m_y < 0.7f * near) || parent->chk_chr_stat(1, -1)) {
        if (m_md != 0x79) {
            change_md(0x79, &aiChrIdx(), 0, 0);
        }
    } else {
        if (m_md != 0x7B && (stat->m_situation == 4 || stat->m_situation == 6)) {
            change_md(0x7B, &aiChrIdx(), 0, 0);
        }
        if (m_md != 0x7D && stat->m_situation == 8 && m_md != 0x79) {
            change_md(0x7D, &aiChrIdx(), 0, 0);
        }
        if (stat->m_situation == 10 && m_md != 0x7E) {
            change_md(0x7E, &aiChrIdx(), 0, 0);
        }
        if (m_md != 0x7F && stat->m_situation == 12 && m_md != 0x79) {
            change_md(0x7F, &aiChrIdx(), 0, 0);
        }
        switch (m_md) {
        case 0x7B:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            break;
        case 0x7C:
        default:
            if (m_md != 0x7C) {
                if (stat->chk_chr_stat(1, 0x10)) {
                    if (!stat->chk_over_ground()) {
                        change_md(0x7C, &aiChrIdx(), 0, 0);
                    }
                } else if (m_unk58 < 0) {
                    m_unk58++;
                } else if (!stat->chk_over_ground()) {
                    if (m_unk58 == 0) {
                        int extra = randi(100) < m_par.m_workB44[3] ? m_par.m_workB44[2] : 0;
                        s16 frames = m_par.m_workB44[0] + (extra + randi(m_par.m_workB44[1] + 1));
                        m_unk58 = frames + 1;
                    }
                    if (--m_unk58 == 0) {
                        if (dist > 3.0f * follow || (parent->chk_over_ground() && dist > near)) {
                            change_md(0x7C, &aiChrIdx(), 0, 0);
                        }
                    }
                } else {
                    m_unk58 = 0;
                }
            }
            switch (m_md) {
            case 0x7C:
                if (!(stat->m_flags & 1)) {
                    change_md(0x79, &aiChrIdx(), 0, 0);
                }
                break;
            default:
                if (m_md != 0x7A) {
                    int step = 0;
                    if (dist > near) {
                        m_unk70 = 0;
                        step = 8;
                    } else if (stat->m_floor != parent->m_floor) {
                        if (m_unk70 < 0) {
                            m_unk70 = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_unk1E * 2;
                        }
                        if (dist < near) {
                            step = 1;
                        } else {
                            step = 2;
                            if (dist > 0.5f * (near + follow)) {
                                m_unk70 = 0;
                            }
                        }
                    } else if (!(parent->m_flags & 1)) {
                        if (parent->m_lr * parent->get_lr_tgt(&m_chrIdx) > 0.0f) {
                            if (__fabsf(parent->m_ipBuf.getStick(0).m_x) < 0.01f) {
                                step = 2;
                            }
                        }
                    }
                    if (step > 0) {
                        if (m_unk70 > 0) {
                            waiting = false;
                            m_unk70 -= step;
                            if (m_unk70 < 0) {
                                m_unk70 = 0;
                            }
                        } else if (m_unk70 == 0) {
                            change_md(0x7A, &aiChrIdx(), 0, 0);
                        }
                    }
                }
                break;
            }
            break;
        }
        if (waiting && m_unk70 >= 0) {
            m_unk70 = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_unk1E * 2;
        }
    }
    switch (m_md) {
    case 0x7A:
        stick = Vec2f(0.0f, 0.0f);
        button = 0;
        m_target = *parentIdx;
        if (stat->m_floor != parent->m_floor) {
            md_chase(&stick, (ipPadButton*)&button);
            if (m_md < 0x79) {
                change_md(0x79, &aiChrIdx(), 0, 0);
            }
        } else {
            if (stat->m_situation == 0x16) {
                stick.m_y = 1.0f;
            } else if ((parent->m_flags & 1) && parent->m_pos.m_y > stat->m_pos.m_y + way) {
                if (stat->chk_stat_gr_free() || (stat->chk_stat_air_free() && stat->m_speed.m_y < 0.0f)) {
                    if (stat->m_ipBuf.getStick(0).m_y <= 0.1f) {
                        stick.m_y = 1.0f;
                    }
                }
            }
            float dx = parent->m_pos.m_x - gap * parent->m_lr - stat->m_pos.m_x;
            float ahead = parent->m_lr * dx;
            way = dx > 0.0f ? 1.0f : -1.0f;
            if (parent->chk_over_ground() && !(__fabsf(ahead) > slowRange)) {
                if (ahead > slowAhead || ahead < 0.0f) {
                    way *= 0.75f;
                } else {
                    way *= 0.6f;
                }
            }
            if (stick.m_x * way > -1e-05f) {
                stick.m_x = way;
            } else {
                stick.m_x = 0.8f * stick.m_x + 0.2f * way;
            }
            if (__fabsf(ahead) < near) {
                if (ahead >= 0.0f) {
                    change_md(0x79, &aiChrIdx(), 0, 0);
                } else if ((way > 0.0f && (stat->m_flags & 0x10000000)) || (way < 0.0f && (stat->m_flags & 0x8000000))) {
                    change_md(0x79, &aiChrIdx(), 0, 0);
                    m_unk70 = -1;
                }
            }
        }
        stick.m_x *= g_ipStickRange;
        stick.m_y *= g_ipStickRange;
        aiNormalizeStick(&stick);
        break;
    case 0x7B:
        if (stat->m_situation != 4 && stat->m_situation != 6) {
            change_md(0x79, &aiChrIdx(), 0, 0);
        } else {
            bool quick = false;
            if (dist <= follow) {
                if (parent->m_situation == 4 || parent->m_situation == 6) {
                    quick = true;
                } else {
                    switch (parent->m_status) {
                    case 0x51:
                    case 0x52:
                    case 0x53:
                    case 0x76:
                    case 0x77:
                    case 0x78:
                    case 0x79:
                    case 0x7A:
                    case 0x7B:
                    case 0x8E:
                    case 0x8F:
                    case 0x90:
                    case 0x91:
                    case 0xBE:
                        quick = true;
                        break;
                    }
                }
            }
            if (quick) {
                m_step = 100;
            } else if (m_step >= 100) {
                m_step = 0;
                m_stepFrame = 0;
            }
            if (m_step < 100) {
                stick = Vec2f(0.0f, 0.0f);
                button = 0;
                md_down(&stick, (ipPadButton*)&button);
                if (m_md < 0x79) {
                    change_md(0x79, &aiChrIdx(), 0, 0);
                }
                stick.m_x *= g_ipStickRange;
                stick.m_y *= g_ipStickRange;
                aiNormalizeStick(&stick);
            }
        }
        break;
    case 0x7C:
        stick = Vec2f(0.0f, 0.0f);
        button = 0;
        if (m_act->m_id == 0) {
            m_target = *parentIdx;
            m_act->act_change(m_par.select_action(0, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A), &aiChrIdx(), 0, 0);
        }
        m_act->update(&stick, (ipPadButton*)&button);
        stick.m_x *= g_ipStickRange;
        stick.m_y *= g_ipStickRange;
        aiNormalizeStick(&stick);
        break;
    case 0x7D:
        if (parent->m_situation == 8 && dist <= near - 0.5f) {
            change_md(0x79, &aiChrIdx(), 0, 0);
        } else {
            stick = Vec2f(0.0f, 0.0f);
            button = 0;
            m_target = *parentIdx;
            md_ladder(&stick, (ipPadButton*)&button);
            if (m_md < 0x79) {
                change_md(0x79, &aiChrIdx(), 0, 0);
            }
            stick.m_x *= g_ipStickRange;
            stick.m_y *= g_ipStickRange;
            aiNormalizeStick(&stick);
        }
        break;
    case 0x7E:
        if (stat->m_situation != 10) {
            change_md(0x79, &aiChrIdx(), 0, 0);
        } else {
            stick = Vec2f(0.0f, 0.0f);
            button = 0;
            md_catch(&stick, (ipPadButton*)&button);
            if (m_md < 0x79) {
                change_md(0x79, &aiChrIdx(), 0, 0);
            } else {
                m_act->update(&stick, (ipPadButton*)&button);
            }
            stick.m_x *= g_ipStickRange;
            stick.m_y *= g_ipStickRange;
            aiNormalizeStick(&stick);
        }
        break;
    case 0x7F:
        if (dist <= near - 0.5f) {
            change_md(0x79, &aiChrIdx(), 0, 0);
        } else {
            stick = Vec2f(0.0f, 0.0f);
            button = 0;
            m_target = *parentIdx;
            md_swim(&stick, (ipPadButton*)&button);
            if (m_md < 0x79) {
                change_md(0x7C, &aiChrIdx(), 0, 0);
            }
            stick.m_x *= g_ipStickRange;
            stick.m_y *= g_ipStickRange;
            aiNormalizeStick(&stick);
        }
        break;
    default:
        if (m_md != 0x79 && (parent->m_situation == 4 || parent->m_situation == 6)) {
            stick = Vec2f(0.0f, 0.0f);
            button = 0;
        }
        copied = true;
        break;
    }
    if (m_md != 0x79 && button == 0) {
        switch (m_md) {
        case 0x79:
        case 0x7A:
            if (!(stat->m_flags & 1)) {
                if (dist < follow) {
                    switch (parent->m_status) {
                    case 2:
                        break;
                    case 3:
                    case 4:
                    case 5:
                    case 8:
                        switch (stat->m_status) {
                        case 3:
                        case 4:
                        case 5:
                        case 8:
                            stick.m_x = parent->m_ipBuf.getStick(2).m_x;
                            if (__fabsf(diff.m_x) < close) {
                                stick.m_x *= 0.8f;
                            }
                            break;
                        default:
                            if (dist < near && diff.m_x * parent->m_speed.m_x <= gap) {
                                stick.m_x = 0.0f;
                            }
                            break;
                        }
                        break;
                    case 1:
                        switch (stat->m_status) {
                        case 1:
                            if (dist < near && dist > tooClose) {
                                stick.m_x = parent->m_ipBuf.getStick(2).m_x;
                                stick.m_x += 0.3f * parent->m_lr;
                            }
                            break;
                        }
                        break;
                    }
                    if (sameWay > 0.0f) {
                        if (!(parent->m_speed.m_x * parent->m_lr < 0.05f || diff.m_x * parent->m_lr > gap)) {
                            stick.m_x = 0.0f;
                        }
                        switch (parent->m_status) {
                        case 2:
                            break;
                        case 3:
                        case 4:
                            switch (stat->m_status) {
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                                break;
                            default:
                                if (stick.m_x * stat->m_ipBuf.getStick(0).m_x > 0.25f) {
                                    stick.m_x = 0.0f;
                                } else {
                                    bool start = __fabsf(stick.m_x) > 0.01f;
                                    if (start) {
                                        start = __fabsf(stat->m_ipBuf.getStick(0).m_x) < 0.01f;
                                    }
                                    if (start) {
                                        if (stick.m_x > 0.0f) {
                                            stick.m_x = 1.0f;
                                        } else {
                                            stick.m_x = -1.0f;
                                        }
                                    }
                                }
                                break;
                            }
                            break;
                        case 1:
                            if (dist < near) {
                                switch (stat->m_status) {
                                case 3:
                                case 4:
                                    stick.m_x = 0.0f;
                                    break;
                                default:
                                    bool start = __fabsf(stick.m_x) > 0.8f;
                                    if (start) {
                                        start = __fabsf(stat->m_ipBuf.getStick(0).m_x) < 0.7f;
                                    }
                                    if (start) {
                                        stick.m_x = 0.25f * stick.m_x + 0.75f * stat->m_ipBuf.getStick(0).m_x;
                                    }
                                    break;
                                }
                            }
                            break;
                        }
                    }
                } else {
                    switch (stat->m_status) {
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 0x98:
                    case 0x9A:
                        break;
                    default:
                        if (stick.m_x * stat->m_ipBuf.getStick(0).m_x > 0.25f) {
                            stick.m_x = 0.0f;
                        } else {
                            bool start = __fabsf(stick.m_x) > 0.01f;
                            if (start) {
                                start = __fabsf(stat->m_ipBuf.getStick(0).m_x) < 0.01f;
                            }
                            if (start) {
                                if (stick.m_x > 0.0f) {
                                    stick.m_x = 1.0f;
                                } else {
                                    stick.m_x = -1.0f;
                                }
                            }
                        }
                        break;
                    }
                }
            } else {
                if (dist < near) {
                    float over = diff.m_x - parent->m_lr * gap;
                    if (__fabsf(over) > slack) {
                        stick.m_x += 0.0625f * over;
                    }
                }
                if (parent->m_situation == 6) {
                    stick.m_y = 0.0f;
                }
            }
            if (stick.m_x > 1.0f) {
                stick.m_x = 1.0f;
            } else if (stick.m_x < -1.0f) {
                stick.m_x = -1.0f;
            }
            break;
        }
    }
    if (m_md != 0x7A && parent->chk_over_ground() &&
        ((stat->m_flags & 0x20) || (button == 0 && (stat->m_flags & 1) && stat->m_speed.m_y < 0.0f)))
    {
        if (stat->m_flags & 0x20) {
            keepOnFloor(&stick, (int*)&button, 30.0f, 2.0f, 1.5f);
        } else {
            keepOnFloor(&stick, (int*)&button, 20.0f, 1.0f, 0.7f);
        }
        if (stick.m_x > 1.0f) {
            stick.m_x = 1.0f;
        } else if (stick.m_x < -1.0f) {
            stick.m_x = -1.0f;
        }
    } else {
        m_stickBiasX = 0.0f;
    }
    if (m_md != 0x79) {
        auto_passfall(&stick, (ipPadButton*)&button);
    }
    if (m_md != 0x7C) {
        if (stat->chk_chr_stat(1, 0x10) || parent->m_situation == 0xF || parent->m_situation == 0x11) {
            stick.m_x = stick.m_y = 0.0f;
            button = 0;
        } else if (m_md == 0x79) {
            switch (parent->m_status) {
            case 0x9B:
            case 0x9C:
            case 0x9D:
                button &= ~soController::getButtonMask(soController::Pad_Button_Attack);
                break;
            }
        }
    }
    m_stickMain = Vec2f(stick);
    if (copied == true && flickJump == 0) {
        m_button.m_mask = button & 0xFFFF;
    } else {
        m_button.m_mask = (button | 0x8000) & 0xFFFF;
    }
    stat->m_ipBuf.update(&stick, &button);
    if (m_unk6A > 0) {
        m_unk6A--;
    }
    if (m_unk77 != 0) {
        m_unk77--;
    }
    switch (m_act->m_id) {
    case 0x71:
    case 0x72:
    case 0x30A0:
    case 0x30B0:
        m_unk77 = 10;
        break;
    }
    if (stat->m_situation != 5 && stat->m_situation != 9) {
        if (m_unk78 > 0.0f) {
            m_unk78 -= 0.00390625f;
            if (m_unk78 < 0.0f) {
                m_unk78 = 0.0f;
            }
        }
        if (m_unk7C > 0.0f) {
            m_unk7C -= 0.0009765625f;
            if (m_unk7C < 0.0f) {
                m_unk7C = 0.0f;
            }
        }
        if (m_unk80 > 0.0f) {
            m_unk80 -= 0.0009765625f;
            if (m_unk80 < 0.0f) {
                m_unk80 = 0.0f;
            }
        }
    }
    m_stepFrame++;
}

// Changes the mode the CPU is in. Without an action (act) the modes 1 (attack) and 2 (defend) are weighed against each
// other first: a random score, raised by the damage taken and by how the match is going, picks 1 up to 0.6 and 2 above
// (the choice is kept for m_unk6A frames), and a target that cannot fight back is always attacked. Then the enemies of
// the Subspace Emissary mode, the state of the CPU and its type may replace the mode. With an action the modes 0x65 and
// 0x66 stand for 1 and 2. HYPOTHESIS: the meaning of the modes follows the md_* handlers; force restarts the action even
// when the mode stays the same.
void aiInput::change_md(int mode, void* target, u16 act, int force) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    int low;
    int lead;
    aiChrIdx* newTarget = static_cast<aiChrIdx*>(target);
    if (aiChrIdx::IsValid(newTarget) && newTarget->m_idx != m_chrIdx.m_idx) {
        m_target.m_idx = newTarget->m_idx;
        m_unk111 = 1;
    } else {
        m_unk111 = 0;
    }
    lbl_27_bss_5520 = 1;
    if (act != 0) {
        switch (mode) {
        case 0x65:
            mode = 1;
            break;
        case 0x66:
            mode = 2;
            break;
        }
    } else {
        switch (mode) {
        case 1:
        case 2: {
            int ruleTime = g_aiMgr->m_ruleTime;
            if (ruleTime > 0 && ruleTime < 1800) {
                m_unk6A = 0;
            }
            if ((stat->m_flags & 1) && m_unk6C == 2 && m_unk6A == 0) {
                s8 rank = m_par.m_rank;
                if (randf() < 0.01f * rank) {
                    m_unk6A = 1;
                }
            }
            if (m_unk6A > 0) {
                mode = m_unk6C;
            } else {
                float base = 50.0f;
                float full = 100.0f;
                float rate = (full - base) / full;
                float score = randf();
                s8 rank = m_par.m_rank;
                const aiMgr* mgr = g_aiMgr;
                float rankRate = 0.01f * rank;
                if (mgr->m_unk37C > 150.0f) {
                    score = score * rate;
                } else {
                    score = 0.9f * (rate * (0.01f * (100.0f + stat->m_unkC4) * score));
                }
                if (m_unk112 != 0) {
                    score += 0.2f;
                } else {
                    float bias = 0.0f;
                    low = mgr->m_unk374;
                    lead = stat->m_unkD4;
                    if (lead < low) {
                        if (mgr->m_ruleTime > 0 && mgr->m_ruleTime < 1800) {
                            bias -= 10.0f;
                        } else {
                            bias -= 0.2f * (low - lead);
                        }
                    } else if (lead > mgr->m_unk378) {
                        if (mgr->m_ruleTime > 0 && mgr->m_ruleTime < 1800) {
                            bias += 1.0f;
                        } else {
                            bias += 0.3f;
                        }
                    }
                    if (mgr->m_unk37C < 100.0f && stat->m_unkC4 > 80.0f) {
                        bias += 0.0078125f * (stat->m_unkC4 - 80.0f);
                    } else if (stat->m_unkC4 < 80.0f) {
                        bias -= 0.0078125f * (80.0f - stat->m_unkC4);
                    }
                    if (mgr->m_numTeams == 2) {
                        bias -= 0.3f;
                    }
                    if (rank < 40) {
                        bias -= 0.1f * (40 - rank);
                    }
                    if (bias > 0.5f) {
                        bias = 0.5f;
                    }
                    score += bias * rankRate;
                }
                mode = score <= 0.6f ? 1 : 2;
            }
            if (mode == 2 && m_target.m_idx != m_chrIdx.m_idx) {
                aiStat* other = aiMgr::get_aiStat(&m_target);
                if (other->m_situation == 5 || other->m_situation == 4 || (other->m_flags & 0x40000000) || other->m_situation == 9 ||
                    (other->m_flags & 0x400000) || other->m_situation == 0xE || other->m_unk4 == 1 || other->m_unk4 == 4)
                {
                    mode = 1;
                }
            }
            break;
        }
        case 0x65:
            mode = 1;
            break;
        case 0x66:
            mode = 2;
            break;
        }
        if (m_unk112 != 0) {
            switch (mode) {
            case 1:
            case 2: {
                m_unk43.m_idx = 0;
                aiStat* leader = aiMgr::get_aiStat(&m_unk43);
                Vec3f diff = stat->m_pos - leader->m_pos;
                float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
                int enemies;
                float limit = m_par.m_workF14[10];
                if (dist >= limit ||
                    ((enemies = g_aiMgr->m_enemyMgr->m_count) == 0 &&
                     (dist >= (limit = m_par.m_workF14[11]) || stat->m_floor != leader->m_floor)))
                {
                    mode = 8;
                } else if (enemies == 0) {
                    mode = 2;
                    if (m_unk43.m_idx == m_chrIdx.m_idx) {
                        mode = 5;
                    }
                }
                break;
            }
            }
        }
        if ((stat->m_flags & 0x80) || (stat->m_flags & 0x100)) {
            switch (mode) {
            case 2:
            case 0xB:
            case 0xC:
                mode = 1;
                break;
            }
        }
        switch (mode) {
        case 5:
            if (g_aiMgr->m_stageKind != 0xB && !stat->chkEnableAway((aiJumpPar*)&m_par)) {
                float r = randf();
                mode = 2;
                if (r < 0.5f) {
                    act = 0x72;
                } else if (r < 0.9f) {
                    act = 0x31;
                } else {
                    act = 0x55;
                }
                m_unk65 = 2.0 + 2.5 * randf();
            }
            break;
        case 0x14:
            if (g_aiMgr->m_unk385 != 0) {
                mode = (g_aiMgr->m_unk386 != 0 || randf() < 0.5f) ? 2 : 5;
            }
            break;
        }
        switch (stat->m_chrKind) {
        case 0x30:
        case 0x31:
            switch (mode) {
            case 2:
                mode = 1;
                break;
            }
            break;
        }
        switch (mode) {
        case 1:
            if (aiMgr::get_aiStat(&m_target)->m_situation == 0xF) {
                mode = 2;
            }
            break;
        }
        switch (m_cpuType) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 0x18:
            switch (mode) {
            case 1:
            case 6:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0x14:
                mode = 2;
                break;
            }
            break;
        case 5:
            switch (mode) {
            case 1:
                if (aiChrIdx::IsValid(&m_target) && m_target.m_idx != m_chrIdx.m_idx) {
                    float range = m_par.m_workF14[1];
                    if (stat->get_distance(0.0f, &m_target) < 1.1f * range && randf() < 0.3f) {
                        break;
                    }
                }
            case 6:
            case 0xB:
                mode = 2;
                break;
            }
            break;
        case 0x15:
            switch (mode) {
            case 1:
            case 6:
                mode = 2;
                break;
            }
            break;
        case 8:
        case 0xD:
            switch (mode) {
            case 2:
                mode = 1;
                break;
            }
            break;
        case 0xB:
        case 0xC:
            switch (mode) {
            case 2:
            case 0x14:
                mode = 1;
                break;
            }
            break;
        }
    }
    if (act == 0) {
        switch (mode) {
        case 1:
        case 2:
            if (m_unk6A == 0) {
                m_unk6C = mode;
                m_unk6A = mode == 1 ? m_par.m_workH54[0] : m_par.m_workH54[1];
            }
            break;
        }
    }
    if (m_md != mode || force != 0) {
        m_act->act_change(0, &aiChrIdx(), 0, 0);
    }
    m_mdPrev = m_md;
    m_md = mode;
    m_step = 0;
    m_stepFrame = 0;
    m_unk5C = 0;
    m_unk75 = 0;
    m_flags &= ~0xA6;
    swingChkReset(0);
    if (act != 0) {
        m_act->act_change(act, &m_target, 0, 0);
    }
    if (m_unk65 > 0) {
        m_unk65--;
    }
}

// The defending mode. For the CPU types 1, 2, 3 and 0x18 the stick is driven directly: 2 walks back and forth along
// its floor (backing away from the edge or out of status 0x7D), 3 jumps whenever it is on the ground, 0x18 holds the
// stick down. CPU type 0x1C (character 0xD) starts action 0x603B on the ground or 0x6049 in the air. Otherwise a
// partner (m_child set: the slot 7 after this one) that is too far away is followed; then the nearest opponent becomes
// the target (mode 0x14 when there is none) and an action is chosen through aiParam::select_action, with a dodge
// (0x72/0x71) against a target below on another floor and, for some CPU types and characters, a switch to mode 6.
// Returns 1, or 0 after switching to mode 6. HYPOTHESIS: names; the CPU type, action, status and flag meanings.
int aiInput::md_defend(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    switch (stat->m_situation) {
    case 0x0B:
    case 0x18:
        if (!stat->chk_stat_gr_free()) {
            return 1;
        }
        break;
    }
    switch (m_cpuType) {
    case 1:
    case 2:
    case 3:
    case 0x18:
        if (m_act->m_id != 0) {
            m_act->act_change(0, &aiChrIdx(), 0, 0);
        }
        switch (m_cpuType) {
        case 2: {
            u32 edge = stat->m_lr > 0.0f ? 0x80200 : 0x40100;
            if ((edge & stat->m_floor->m_flags) != edge && stat->get_range_floor(stat->m_lr, &stat->m_pos) < 5.0f) {
                stick->m_x = -0.5f * stat->m_lr;
            } else if (stat->m_status == 0x7D) {
                stick->m_x = -0.5f * stat->m_lr;
            } else {
                stick->m_x = 0.5f * stat->m_lr;
            }
            break;
        }
        case 3:
            switch (m_step) {
            case 0:
                if (stat->chk_stat_gr_free()) {
                    m_stepFrame = 0;
                    m_step++;
                }
                break;
            case 1:
                stick->m_y = 1.0f;
                if (m_stepFrame > 20) {
                    m_step = 0;
                }
                break;
            }
            break;
        case 0x18:
            stick->m_y = -1.0f;
            break;
        }
        break;
    case 0x1C:
        if (stat->m_chrKind == 0xD && m_act->m_id == 0) {
            if (stat->chk_stat_gr_free()) {
                m_act->act_change(0x603B, &aiChrIdx(), 0, 0);
                return 1;
            }
            if (stat->chk_stat_air_free()) {
                m_act->act_change(0x6049, &aiChrIdx(), 0, 0);
                return 1;
            }
        }
        // fall through
    default: {
        aiStat* target = aiMgr::get_aiStat(&m_target);
        if (target == NULL || ((target->m_flags & 0x8000) && !(target->m_flags & 0x40000000))) {
            m_unk111 = 0;
            m_act->act_change(0, &aiChrIdx(), 0, 0);
        }
        // BYTES: m_act->m_id is tested twice (the original has two identical beq in a row).
        if (m_child != NULL && m_act->m_id != 0 && m_act->m_id != 0 &&
            m_target.m_idx == (s8)(m_chrIdx.m_idx + 7))
        {
            m_act->act_change(0, &aiChrIdx(), 0, 0);
        }
        if (m_act->m_id == 0) {
            if (m_child != NULL) {
                aiChrIdx partner(m_chrIdx.m_idx + 7);
                aiStat* partnerStat = aiMgr::get_aiStat(&partner);
                if (!(partnerStat->m_flags & 0x8000)) {
                    float follow = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_followDist * stat->m_scale.m_x;
                    Vec3f diff = partnerStat->m_pos - stat->m_pos;
                    float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
                    if (dist > 10.0f + follow && randf() < 0.9f) {
                        m_target = partner;
                        if (partnerStat->m_floor != stat->m_floor) {
                            change_md(6, &aiChrIdx(), 0, 0);
                        } else {
                            m_act->act_change(0x33, &aiChrIdx(), 0, 0);
                        }
                        return 1;
                    }
                }
            }
            m_target.m_idx = get_near_target(NULL, 0);
            if (m_target.m_idx == m_chrIdx.m_idx) {
                change_md(0x14, &aiChrIdx(), 0, 0);
                return 1;
            }
            u16 act = m_par.select_action(2, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A);
            switch (m_cpuType) {
            case 5:
                if (act == 0x3010) {
                    // BYTES: the original loads the chance before calling randf.
                    // MATCH-ONLY: the dead reset gives the chance the original's f31.
                    float chance = 0.0f;
                    chance = m_par.m_workF14[9];
                    if (randf() < chance) {
                        act = 0x3050;
                    }
                }
                break;
            default:
                if (m_unk116 & 2) {
                    target = aiMgr::get_aiStat(&m_target);
                    if (target->m_floor != stat->m_floor && !(stat->m_flags & 1)) {
                        // BYTES: chance declared before range gives the original's f30/f31.
                        float chance;
                        float range = __fabsf(stat->get_range(0.0f, &m_target));
                        switch (m_cpuType) {
                        case 4:
                        case 5:
                            break;
                        default:
                            if (!(target->m_flags & 0x100) && !stat->chk_chr_stat(1, 0x19) &&
                                (range > m_par.m_workF14[0] || __fabsf(target->m_pos.m_y - stat->m_pos.m_y) > 40.0f))
                            {
                                chance = 0.25f;
                                if (g_aiMgr->m_unk386) {
                                    chance = 0.0f;
                                } else {
                                    switch (stat->m_chrKind) {
                                    case 3:
                                    case 0x2E:
                                        chance = 0.03125f;
                                        break;
                                    case 0x19:
                                        if (!(stat->m_flags & 4)) {
                                            chance = 0.0f;
                                        }
                                        break;
                                    }
                                }
                                if (randf() < chance) {
                                    change_md(6, &aiChrIdx(), 0, 0);
                                    return 0;
                                }
                            }
                            break;
                        }
                        if (range < m_par.m_workF14[1] && target->m_pos.m_y < stat->m_pos.m_y - 1.0f) {
                            s8 rank = m_par.m_rank;
                            if (randf() < 0.012f * rank) {
                                float r = randf();
                                if (target->m_unk4 == 2 || target->m_unk4 == 3) {
                                    rank = m_par.m_rank;
                                    if (randf() < 0.01f * rank) {
                                        r *= 0.32f;
                                    }
                                }
                                if (r < 0.2f) {
                                    m_act->act_change(0x72, &aiChrIdx(), 0, 0);
                                    return 1;
                                }
                                if (r < 0.3f) {
                                    m_act->act_change(0x71, &aiChrIdx(), 0, 0);
                                    return 1;
                                }
                            }
                        }
                    }
                }
                break;
            }
            m_act->act_change(act, &aiChrIdx(), 0, 0);
        }
        break;
    }
    }
    return 1;
}

// The attacking mode. Drops a target that is gone (the CPU then picks a new one through target_check, at once or, with
// a chance growing with the rank, later), follows a partner that is too far away like md_defend, starts the 0x1C
// character-0xD actions like md_defend, and switches to mode 0x14 when there is no target (CPU type 8: towards the
// nearest teammate in mode 8 when the 0x100 flag is set). Against a target on another floor it may start action 0x3030
// (far away) or switch to mode 6, or dodge (0x72/0x71) a target below; otherwise an action is chosen through
// aiParam::select_action. Action 0x10A0 against a target on another floor also switches to mode 6. Returns 1, or 0 after
// switching to mode 6 or 8. HYPOTHESIS: names; the CPU type, action, status and flag meanings.
int aiInput::md_attack(Vec2f* stick, ipPadButton* button) {
    bool lostTarget = false;
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    switch (stat->m_situation) {
    case 0x0B:
    case 0x18:
        if (!stat->chk_stat_gr_free()) {
            return 1;
        }
        break;
    }
    if (stat->chk_chr_stat(1, 1)) {
        return 1;
    }
    aiStat* target = aiMgr::get_aiStat(&m_target);
    if ((target == NULL || ((target->m_flags & 0x8000) && !(target->m_flags & 0x40000000))) && m_act->m_id != 0x1100) {
        m_unk111 = 0;
        m_act->act_change(0, &aiChrIdx(), 0, 0);
        m_target = m_chrIdx;
        lostTarget = true;
    }
    // BYTES: m_act->m_id is tested twice as in md_defend.
    if (m_child != NULL && m_act->m_id != 0 && m_act->m_id != 0 && m_target.m_idx == (s8)(m_chrIdx.m_idx + 7)) {
        m_target.m_idx = m_chrIdx.m_idx;
        lostTarget = false;
    }
    if (m_act->m_id == 0 ||
        (m_chrIdx.m_idx == m_target.m_idx && m_act->m_id != 0x90 && (m_act->m_id & 0xF000) != 0x6000))
    {
        if (m_child != NULL) {
            aiChrIdx partner(m_chrIdx.m_idx + 7);
            aiStat* partnerStat = aiMgr::get_aiStat(&partner);
            if (!(partnerStat->m_flags & 0x8000)) {
                float follow = ((aiSystemPar*)aiMgr::getAiSystemPar())->m_followDist * stat->m_scale.m_x;
                Vec3f diff = partnerStat->m_pos - stat->m_pos;
                float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
                if (dist > 10.0f + follow && randf() < 0.9f) {
                    m_target = partner;
                    if (partnerStat->m_floor != stat->m_floor) {
                        change_md(6, &aiChrIdx(), 0, 0);
                    } else {
                        m_act->act_change(0x33, &aiChrIdx(), 0, 0);
                    }
                    return 1;
                }
            }
        }
        if (m_cpuType == 0x1C && stat->m_chrKind == 0xD) {
            if (stat->chk_stat_gr_free()) {
                m_act->act_change(0x603B, &aiChrIdx(), 0, 0);
                return 1;
            }
            if (stat->chk_stat_air_free()) {
                m_act->act_change(0x6049, &aiChrIdx(), 0, 0);
                return 1;
            }
        }
        s8 rank;
        if (!lostTarget || (rank = m_par.m_rank, randf() < 0.015f * rank)) {
            target_check();
            lostTarget = false;
        }
        if (m_chrIdx.m_idx == m_target.m_idx) {
            // BYTES: the CPU type 8 tests here and below are switches (signed cmpwi; an if compares unsigned).
            switch (m_cpuType) {
            case 8:
                break;
            default: {
                change_md(0x14, &aiChrIdx(), 0, 0);
                if (lostTarget && m_md == 0x14) {
                    m_flags |= 4;
                }
                return 1;
            }
            }
        }
        if ((m_unk116 & 0x100) && m_chrIdx.m_idx == m_target.m_idx) {
            switch (m_cpuType) {
            case 8: {
                // BYTES: i declared first gets the original's registers.
                int i;
                float nearest = 9999980000.0f;
                int nearestIdx = -1;
                for (i = 0; i < 7; i++) {
                    aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
                    if (i != m_chrIdx.m_idx && !(other->m_flags & 0x8000) && other->m_unkCC == stat->m_unkCC) {
                        float dist = stat->get_distance(0.0f, &aiChrIdx(i));
                        if (nearest > dist) {
                            nearest = dist;
                            nearestIdx = i;
                        }
                    }
                }
                if (nearestIdx >= 0 && nearest > 20.0f) {
                    m_unk43.m_idx = nearestIdx;
                    change_md(8, &aiChrIdx(), 0, 0);
                    return 0;
                }
                break;
            }
            }
            m_act->act_change(0x3050, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (m_act->m_id != 0x3030) {
            target = aiMgr::get_aiStat(&m_target);
            if (target->m_floor != stat->m_floor) {
                float dist = __fabsf(stat->get_distance(0.0f, &m_target));
                float limit = m_par.m_workF14[1];
                if (dist > limit || (stat->m_flags & 0x80) ||
                    randf() < 0.2f)
                {
                    if (!(stat->m_flags & 4) && !(stat->m_flags & 0x80) &&
                        __fabsf(stat->get_range(0.0f, &m_target)) > (limit = m_par.m_workF14[0]))
                    {
                        float chance;
                        switch (stat->m_chrKind) {
                        case 0:
                            chance = 0.0f;
                            break;
                        case 0x19:
                            chance = 0.1f + 0.9f * m_par.getRankRatio();
                            break;
                        default:
                            chance = 0.8f * m_par.getRankRatio();
                            break;
                        }
                        if (randf() < chance) {
                            m_act->act_change(0x3030, &aiChrIdx(), 0, 0);
                            return 1;
                        }
                    }
                    if (!(target->m_flags & 0x100) && !(target->m_flags & 0x80) && !stat->chk_chr_stat(1, 0x19)) {
                        float chance = 0.9f;
                        if ((stat->m_flags & 0x100) || (stat->m_flags & 0x80)) {
                            chance = 1.1f;
                        } else if (g_aiMgr->m_unk386) {
                            chance = 0.001f;
                        } else {
                            switch (stat->m_chrKind) {
                            case 3:
                            case 0x2E:
                                chance = 0.3f;
                                break;
                            case 0x19:
                                if (!(stat->m_flags & 4)) {
                                    chance = 0.2f;
                                }
                                break;
                            }
                        }
                        if (randf() < chance) {
                            change_md(6, &aiChrIdx(), 0, 0);
                            return 0;
                        }
                    }
                } else if (target->m_pos.m_y < stat->m_pos.m_y - 1.0f) {
                    s8 rank = m_par.m_rank;
                    if (randf() < 0.012f * rank) {
                        float r = randf();
                        if (target->m_unk4 == 2 || target->m_unk4 == 3) {
                            r *= 0.32f;
                        }
                        if (r < 0.2f) {
                            m_act->act_change(0x72, &aiChrIdx(), 0, 0);
                            return 1;
                        }
                        if (r < 0.3f) {
                            m_act->act_change(0x71, &aiChrIdx(), 0, 0);
                            return 1;
                        }
                    }
                }
            }
        }
        m_act->act_change(m_par.select_action(1, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A), &aiChrIdx(), 0, 0);
    }
    if (m_act->m_id == 0x10A0) {
        aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
        if (aiMgr::get_aiStat(&m_target)->m_floor != self->m_floor) {
            change_md(6, &aiChrIdx(), 0, 0);
            return 0;
        }
    }
    return 1;
}

// Where value falls between lo and hi, as a 0..1 ratio (the range counts as at least 1). HYPOTHESIS: an inline helper.
// BYTES: hi comes before lo: the original loads lo first and MWCC evaluates inline arguments right to left.
static inline float aiRangeRatio(float value, float hi, float lo) {
    float range = hi - lo;
    if (range < 1.0f) {
        range = 1.0f;
    }
    float ratio = (value - lo) / range;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    return ratio;
}

// Picks the target (m_target): a fixed target first, the nearest one when the CPU type asks for it (flag 0x100), else
// every other fighter not on the CPU's team gets a score from the aiParam target weights (distance, damage, stocks or
// score lead by rule, the last attacker, offstage, a random part, humans; minus 500 when flag 0x20000 is set or it is
// in situation 0xF, minus 200 on a dangerous floor) and the best one above -2000 wins; with none, the nearest.
// Nothing changes while m_unk111 is set.
void aiInput::target_check() {
    s8 fixed = get_fix_target(NULL);
    if (fixed != m_chrIdx.m_idx) {
        m_target.m_idx = fixed;
        return;
    }
    if (m_unk116 & 0x100) {
        m_target.m_idx = get_near_target(NULL, 0);
        return;
    }
    aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
    if (m_unk111 != 0) {
        return;
    }
    float score[aiMgr::NumPlayers];
    for (int i = 0; i < aiMgr::NumPlayers; i++) {
        aiStat* stat = aiMgr::get_aiStat(&aiChrIdx(i));
        score[i] = -5000.0f;
        if (i == m_chrIdx.m_idx) {
            continue;
        }
        u32 flags = stat->m_flags;
        if ((flags & 0x8000) != 0 && (flags & 0x40000000) == 0) {
            continue;
        }
        if (stat->m_unkCC == self->m_unkCC) {
            continue;
        }
        u8 randomRate = m_par.m_targetRandomRate; // BYTES: loaded before the randf call
        float random = randf();
        score[i] = random * (0.1f + randomRate);
        if (m_par.m_targetHumanRate != 0) {
            aiMgr* mgr = g_aiMgr;
            s8 state;
            if (i < 0 || (u32)i >= aiMgr::NumChrs) {
                state = -1;
            } else {
                state = mgr->m_chrState[i];
            }
            if (state == 0) {
                score[i] += m_par.m_targetHumanRate;
            }
        }
        if (m_par.m_targetNearRate != 0) {
            float nearDist = m_par.m_targetNearDist;
            float farDist = m_par.m_targetFarDist;
            // BYTES: the target's position is copied to a temporary (word copies) before the subtraction.
            Vec3f diff;
            Vec3fSub(&diff, &self->m_pos, &Vec3f(stat->m_pos));
            float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
            float ratio = 1.0f - aiRangeRatio(dist, farDist, nearDist);
            score[i] += ratio * m_par.m_targetNearRate;
        }
        if (m_par.m_targetDamageRate != 0) {
            float ratio = aiRangeRatio(stat->m_unkC4, m_par.m_targetDamageHi, m_par.m_targetDamageLo);
            score[i] += ratio * m_par.m_targetDamageRate;
        }
        if (m_par.m_targetLowDamageRate != 0) {
            float ratio = 1.0f - aiRangeRatio(stat->m_unkC4, m_par.m_targetLowDamageHi, m_par.m_targetLowDamageLo);
            score[i] += ratio * m_par.m_targetLowDamageRate;
        }
        if ((stat->m_flags & 0x20000) || stat->m_situation == 0xF) {
            score[i] -= 500.0f;
        }
        int team = self->m_team;
        bool danger = false;
        if ((stat->m_floor->m_flags & 0x1000) || stat->m_floor->chk_fl_danger(team)) {
            danger = true;
        }
        if (danger) {
            score[i] -= 200.0f;
        }
        switch (g_GameGlobal->m_resultInfo->m_gameRule) {
            case Game_Rule_Time:
                if (m_par.m_targetTimeLeadRate != 0) {
                    float ratio = aiRangeRatio(stat->m_unkD4 - g_aiMgr->m_unk378,
                                               m_par.m_targetTimeLeadHi, m_par.m_targetTimeLeadLo);
                    score[i] += ratio * m_par.m_targetTimeLeadRate;
                }
                break;
            case Game_Rule_Stock:
                if (m_par.m_targetStockRate != 0) {
                    float ratio = aiRangeRatio(stat->m_unkD0, m_par.m_targetStockHi, m_par.m_targetStockLo);
                    score[i] += ratio * m_par.m_targetStockRate;
                }
                if (m_par.m_targetFewStockRate != 0) {
                    float ratio = 1.0f - aiRangeRatio(stat->m_unkD0,
                                                      m_par.m_targetFewStockHi, m_par.m_targetFewStockLo);
                    score[i] += ratio * m_par.m_targetFewStockRate;
                }
                break;
            case Game_Rule_Coin:
                if (m_par.m_targetCoinLeadRate != 0) {
                    float ratio = aiRangeRatio(stat->m_unkD4 - g_aiMgr->m_unk378,
                                               m_par.m_targetCoinLeadHi, m_par.m_targetCoinLeadLo);
                    score[i] += ratio * m_par.m_targetCoinLeadRate;
                }
                break;
        }
        if (self->m_damageTeam == stat->m_unkCC) {
            score[i] += m_par.m_targetAttackerRate;
        }
        if (m_par.m_targetOffstageRate != 0 && !stat->chk_over_ground()) {
            score[i] += m_par.m_targetOffstageRate;
        }
    }
    int best = -1;
    float bestScore = -2000.0f;
    for (int i = 0; i < aiMgr::NumPlayers; i++) {
        if (bestScore < score[i]) {
            bestScore = score[i];
            best = i;
        }
    }
    if (best < 0) {
        m_target.m_idx = get_near_target(NULL, 0);
    } else {
        m_target.m_idx = best;
    }
}

// The Final Smash mode: once the CPU can act (on the ground or in the air) it presses special. Step 10 first turns
// towards the side with more opponents (on a tie, the half of the stage it stands on) and, at rank > 40 with more than
// 20 units of floor behind it, may leave for mode 2 instead; steps 11-12 may jump back first while the target is not
// below it. From step 20 on, while flag 0x800 stays set, it runs action 0x1130 at a fresh target. Without flags 0xC00
// it falls back to mode 1.
// HYPOTHESIS: the meaning of the flags (Final Smash ready / running) and of the steps comes from this function alone.
int aiInput::md_final(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    s8 rank;
    if (!(stat->m_flags & 0xC00)) {
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (m_step < 20 && (stat->m_flags & 0x800)) {
        m_step = 20;
    }
    // BYTES: the steps are tested as three groups (0-9, 10-19, 20 and up), as the original's compare tree shows.
    if (m_step < 10) {
        switch (m_step) {
            case 0:
                if (stat->chk_stat_gr_free() || stat->chk_stat_air_free()) {
                    switch (stat->m_chrKind) {
                        case 0x12:
                            m_unk70 = 0;
                            break;
                    }
                    button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                    m_step = 20;
                    m_stepFrame = 0;
                    return 1;
                }
                break;
        }
    } else if (m_step < 20) {
        switch (m_step) {
            case 10:
                if (!(stat->m_flags & 1)) {
                    int left = 0;
                    int right = 0;
                    for (int i = 0; i < aiMgr::NumPlayers; i++) {
                        aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
                        if (i == m_chrIdx.m_idx || (other->m_flags & 0x8000) || other->m_unkCC == stat->m_unkCC) {
                            continue;
                        }
                        bool isRight = other->m_pos.m_x > stat->m_pos.m_x;
                        if (isRight) {
                            right++;
                        }
                        if (!isRight) {
                            left++;
                        }
                    }
                    float dir;
                    if (right > left) {
                        dir = 1.0f;
                    } else if (right < left) {
                        dir = -1.0f;
                    } else if (stat->m_pos.m_x >= 0.0f) {
                        dir = 1.0f;
                    } else {
                        dir = -1.0f;
                    }
                    if (stat->m_lr * dir > 0.0f) {
                        if (m_par.m_rank > 40 && stat->get_range_floor(-dir, &stat->m_pos) > 20.0f) {
                            // BYTES: the rank is read before the randf call and sign-extended after it.
                            u8 rawRank = m_par.m_rank;
                            if (randf() < 0.009f * (s8)rawRank) {
                                int act = stat->m_lr * dir > 0.0f ? 0x72 : 0x71;
                                change_md(2, &aiChrIdx(), act, 0);
                                m_finalWait = 2.0f + 8.0f * randf();
                                return 1;
                            }
                        }
                        m_stepFrame = 0;
                        m_step++;
                    } else {
                        stick->m_x = 0.6f * dir;
                    }
                } else {
                    change_md(1, &aiChrIdx(), 0, 0);
                    return 1;
                }
                break;
            case 11:
                if (stat->chk_stat_gr_free()) {
                    if (aiMgr::get_aiStat(&m_target)->m_center.m_y >= stat->m_pos.m_y) {
                        rank = m_par.m_rank;
                        if (randf() < 0.008f * rank) {
                            stick->m_x = -stat->m_lr;
                            stick->m_y = 1.0f;
                            m_stepFrame = 0;
                            m_step++;
                            break;
                        }
                    }
                    button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                    m_step = 20;
                    m_stepFrame = 0;
                } else if (m_stepFrame > 30) {
                    change_md(1, &aiChrIdx(), 0, 0);
                    return 1;
                }
                break;
            case 12:
                stick->m_x = -stat->m_lr;
                stick->m_y = 1.0f;
                if (stat->m_flags & 1) {
                    if (stat->m_speed.m_y < 0.0f) {
                        m_step++;
                    }
                } else if (m_stepFrame > 30) {
                    change_md(1, &aiChrIdx(), 0, 0);
                    return 1;
                }
                break;
            case 13:
                button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                m_step = 20;
                m_stepFrame = 0;
                break;
    
        }
    } else {
        if (!(stat->m_flags & 0x800)) {
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (m_act->m_id != 0x1130) {
            target_check();
            m_act->act_change(0x1130, &aiChrIdx(), 0, 0);
        }
    
    }
    return 1;
}

// The Dragoon mode: while the character rides the Dragoon (situation 15) the stick steers the Dragoon's sight towards
// the target's centre, led by its speed (more at a higher rank), or towards (0, 30) while the CPU has no target; the
// sight speeds up by a rank-dependent step and is slowed down near the goal. Attack fires once the sight has been close
// for a few frames (with the sight up) or after a delay (otherwise); step 3 fires again and starts over. A target that is
// gone (flag 0x8000) restarts the mode; leaving the Dragoon goes back to mode 1.
// HYPOTHESIS: chk_chr_stat(4, 0x2E) tests for the Dragoon sight being shown; flag 0x20000 = the target cannot be hit.
int aiInput::md_dragoon(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiStat* target = aiMgr::get_aiStat(&m_target);
    if (stat->m_situation != 15) {
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    switch (m_step) {
        case 0:
            target_check();
            target = aiMgr::get_aiStat(&m_target);
            stat->m_sightSpeed.m_x = randf() - 0.5f;
            stat->m_sightSpeed.m_y = randf() - 0.5f;
            if (stat->chk_chr_stat(4, 0x2E)) {
                m_stepFrame = -50.0f * (1.0f - m_par.m_rank / 100.0f);
                m_step = 2;

                break;
            }
            m_stepFrame = m_par.m_rank / 4 - 155;
            m_step++;

        case 1:
            if (m_stepFrame < 0) {
                break;
            }
            m_step++;
        case 2: {
            float rank = m_par.m_rank / 100.0f;
            float range = 100.0f - 70.0f * rank;
            Vec3f goal;
            // BYTES: one Vec2f holds the target's lead first and the sight-to-goal difference afterwards (the original
            // keeps both in the same stack slot, assigned with the float-wise operator=).
            Vec2f diff;
            goal = target->m_center;
            diff = target->m_speed * (25.0f * (rank - 0.2f));
            goal.m_x += diff.m_x;
            goal.m_y += diff.m_y;
            if (stat->chk_chr_stat(4, 0x2E)) {
                if (target->m_flags & 0x8000) {
                    m_step = 0;
                    break;
                }
                if (m_chrIdx.m_idx == m_target.m_idx) {
                    goal.m_x = 0.0f;
                    goal.m_y = 30.0f;
                    goal.m_z = 0.0f;
                    target_check();
                }
            } else if (m_target.m_idx == m_chrIdx.m_idx || (target->m_flags & 0x8000)) {
                m_step = 0;
                break;
            }
            // BYTES: the original copies the goal float by float into a second Vec3f before taking the difference.
            Vec3f g;
            g = goal;
            diff.m_x = g.m_x - stat->m_sightPos.m_x;
            diff.m_y = g.m_y - stat->m_sightPos.m_y;
            Vec2f accel;
            Vec2f maxSpeed;
            maxSpeed.m_x = maxSpeed.m_y = 0.3f + 0.7f * rank;
            if (nw4r::math::FAbs(diff.m_x) <= range) {
                accel.m_x = (1.0f + 2.0f * rank) / 64.0f;
                maxSpeed.m_x *= 1.0f - (0.2f + 0.8f * rank) * (1.0f - nw4r::math::FAbs(diff.m_x) / range);
            } else {
                m_stepFrame = 0;
                accel.m_x = (1.0f + 4.0f * rank) / 128.0f;
            }
            if (nw4r::math::FAbs(diff.m_y) <= range) {
                accel.m_y = (1.0f + 2.0f * rank) / 64.0f;
                maxSpeed.m_y *= 1.0f - (0.2f + 0.8f * rank) * (1.0f - nw4r::math::FAbs(diff.m_y) / range);
            } else {
                m_stepFrame = 0;
                accel.m_y = (1.0f + 4.0f * rank) / 128.0f;
            }
            if (diff.m_x < 0.0f) {
                stat->m_sightSpeed.m_x -= accel.m_x;
                if (stat->m_sightSpeed.m_x < -maxSpeed.m_x) {
                    stat->m_sightSpeed.m_x = -maxSpeed.m_x;
                }
            } else {
                stat->m_sightSpeed.m_x += accel.m_x;
                if (stat->m_sightSpeed.m_x > maxSpeed.m_x) {
                    stat->m_sightSpeed.m_x = maxSpeed.m_x;
                }
            }
            if (diff.m_y < 0.0f) {
                stat->m_sightSpeed.m_y -= accel.m_y;
                if (stat->m_sightSpeed.m_y < -maxSpeed.m_y) {
                    stat->m_sightSpeed.m_y = -maxSpeed.m_y;
                }
            } else {
                stat->m_sightSpeed.m_y += accel.m_y;
                if (stat->m_sightSpeed.m_y > maxSpeed.m_y) {
                    stat->m_sightSpeed.m_y = maxSpeed.m_y;
                }
            }
            stick->m_x = stat->m_sightSpeed.m_x;
            stick->m_y = stat->m_sightSpeed.m_y;
            if (stat->chk_chr_stat(4, 0x2E)) {
                if (m_stepFrame < 0) {
                    break;
                }
                float near = 50.0f + 100.0f * (1.0f - rank);
                if (diff.m_x * diff.m_x + diff.m_y * diff.m_y > near * near) {
                    m_stepFrame = 0;
                }
                if (m_stepFrame > 1.0f + 8.0f * (1.0f - rank) && m_chrIdx.m_idx != m_target.m_idx && !(target->m_flags & 0x20000)) {
                    m_step++;
                    m_stepFrame = -30.0f * (1.0f - rank);
                }
            } else if (m_stepFrame > 60.0f - 58.0f * rank && !(target->m_flags & 0x20000)) {
                button->m_mask = soController::getButtonMask(soController::Pad_Button_Attack);
            }
            break;
        }
        case 3:
            if (m_stepFrame >= 0) {
                button->m_mask = soController::getButtonMask(soController::Pad_Button_Attack);
                m_step = 0;
            }
            break;
    }
    return 1;
}

// The hammer mode: while the character holds a hammer (flag 0x1000) it walks towards its target's floor and swings.
// With flag 0x2000 (HYPOTHESIS: the hammer head can come off) a rank 40+ CPU in the air or moving fast presses attack and
// guard together at random. Step 0 picks the nearest target and a random delay, step 1 picks the goal floor and the way
// to walk (towards the target on the ground, away from it in the air), steps 2-12 walk there; step 3 and up also hold
// the stick up (jump) for a while. The stick turns back at a floor end; reaching the target's floor height restarts.
// The Golden Hammer (it can fly) gets a wider jump reach and attacks while falling in the air.
// HYPOTHESIS: the meaning of flags 0x100 / 1 follows other modes.
int aiInput::md_hammer(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (!(stat->m_flags & 0x1000)) {
        change_md(1, &aiChrIdx(), 0, 0);
        return 1;
    }
    if (stat->m_flags & 0x2000) {
        float rank = m_par.m_rank;
        if (rank >= 40.0f && !(m_stepFrame & 1)) {
            if (!stat->chk_over_ground() || stat->m_speed.length() > 2.5f) {
                if (randf() < 0.01f * (rank - 35.0f)) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                }
            }
        }
    }
    switch (m_step) {
    case 0:
        m_target.m_idx = get_near_target(NULL, 0);
        m_stepFrame = (int)(-180.0f * randf()) - 60;
        m_step++;
    case 1: {
        aiStat* target = aiMgr::get_aiStat(&m_target);
        AiClBlock* via = target->m_floor;
        if (stat->m_flags & 0x100) {
            m_act->m_lr = target->m_pos.m_x > stat->m_pos.m_x ? 1.0f : -1.0f;
            if (via != stat->m_floor) {
                via = g_aiMgr->get_via_blk2_team(stat->m_floor, (Vec2f*)&stat->m_pos, via, stat->m_team,
                                                 stat->m_haveItemKind == Item_GoldenHammer ? 80.0f : 20.0f, 20.0f, 0.5f);
                if (via == stat->m_floor) {
                    via = target->m_floor;
                } else if (via != target->m_floor) {
                    m_act->m_lr = via->m_lr;
                }
            }
            m_act->set_goal_inf(0.0f, 0.0f, via, target->m_floor);
        } else {
            m_act->m_lr = target->m_pos.m_x > stat->m_pos.m_x ? -1.0f : 1.0f;
            if (via == stat->m_floor) {
                Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
                via = g_aiMgr->get_via_blk_team(stat->m_floor, 0, stat->m_pos.m_x, stat->m_team, &pos, 1, 0,
                                                stat->m_haveItemKind == Item_GoldenHammer ? 80.0f : 20.0f, 20.0f, 0.25f);
                if (via != stat->m_floor) {
                    m_act->m_lr = via->m_lr;
                }
            }
            m_act->set_goal_inf(0.0f, 0.0f, via, NULL);
        }
        m_step++;
    }
    }
    AiClBlock* goal = g_aiMgr->search_blk1(&m_act->m_goalJointId);
    aiStat* target = aiMgr::get_aiStat(&m_target);
    if (goal == NULL) {
        m_step = 0;
        goto end;
    }
    AiClBlock* floor = stat->m_floor;
    float dist = 99999.9f;
    float lr;
    if (target->m_floor == floor) {
        lr = target->m_pos.m_x > stat->m_pos.m_x ? 1.0f : -1.0f;
        dist = lr * (target->m_pos.m_x - stat->m_pos.m_x);
        if (!(stat->m_flags & 0x100)) {
            if (m_par.m_rank < 50) {
                lr = -lr;
            } else {
                lr = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) > stat->m_pos.m_x ? 1.0f : -1.0f;
            }
        }
    } else if (goal != floor || stat->m_unkC0 == 2) {
        lr = m_act->m_lr;
    } else {
        lr = 0.0f;
    }
    if (stat->m_flags & 1) {
        if (stat->m_haveItemKind == Item_GoldenHammer && stat->m_speed.m_y <= 0.0f) {
            if (!stat->chk_over_ground() || goal != stat->m_floor || stat->m_unkC0 == 2) {
                if (!(m_stepFrame & 7)) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                }
            }
        }
    } else {
        float dy = target->m_pos.m_y - stat->m_pos.m_y;
        if (dy > 10.0f && dy < 50.0f && m_step == 2) {
            m_step = 3;
        }
    }
    if (!stat->chk_over_ground()) {
        floor = stat->m_floor;
        lr = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) > stat->m_pos.m_x ? 1.0f : -1.0f;
    } else {
        float range = stat->get_range_floor(lr, &stat->m_pos);
        if (stat->m_flags & 0x100) {
            if (range < 10.0f && target->m_floor == stat->m_floor) {
                floor = stat->m_floor;
                lr = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) > stat->m_pos.m_x ? 1.0f : -1.0f;
            } else if (stat->m_lr * lr > 0.0f) {
                if (dist < 10.0f) {
                    goto step;
                }
                if (range < 10.0f) {
                    if (!g_aiMgr->chk_goto_blk(stat->m_floor, goal, stat->m_pos.m_x,
                                               stat->m_haveItemKind == Item_GoldenHammer ? 80.0f : 20.0f, 20.0f, stat->m_team)) {
                        goto step;
                    }
                    if (!(stat->m_flags & 1) && stat->m_pos.m_y < 10.0f + goal->m_bottom && m_step == 2) {
                        m_step = 3;
                    }
                }
            }
        } else if (range < 10.0f) {
            floor = stat->m_floor;
            lr = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) > stat->m_pos.m_x ? 1.0f : -1.0f;
        }
    }
    stick->m_x = lr;
step:
    if (m_step >= 3) {
        if (m_step > 3) {
            stick->m_y = 1.0f;
        }
        m_step++;
        if (m_step > 12) {
            m_step = 2;
        }
    } else if (!(stat->m_flags & 1) && goal == stat->m_floor && goal != target->m_floor) {
        m_step = 1;
    }
    if (m_stepFrame > 0) {
        m_step = 0;
    }
end:
    return 1;
}

// The chase mode: head for the target's floor block (mode 11: the floor of the item the CPU is after). Step 0 faces
// the target and may (at random) set flag 0x20, the special jump; steps 1-2 pick the next block on the way, run away
// (mode 0x66) from a hazard floor, give up on a target that cannot be reached and hand over to md_chase_sub_init;
// over a danger zone the CPU jumps towards the goal side, and in step 22 far from the goal it may jump (step 3) at
// random. All other steps run md_chase_sub.
// HYPOTHESIS: the names and the meaning of the action numbers, aiParam's 0xEA byte and m_unk84 (the item's id).
int aiInput::md_chase(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    bool danger;
    AiClBlock* goal;
    AiClBlock* via;
    switch (m_step) {
    case 0:
        m_act->m_lr = stat->get_lr_tgt(&m_target);
        if ((m_unk116 & 2) && m_par.m_workB58[2] != 0 && !(stat->m_flags & 1)) {
            float chance = stat->m_chrKind == 0x10 ? 0.9f : 0.3f;
            if (randf() < chance) {
                m_flags |= 0x20;
            }
        }
        m_step++;
    case 1:
    case 2: {
        aiStat* target = aiMgr::get_aiStat(&m_target);
        if (m_md == 11) {
            aiWeapon* weapon = aiMgr::getWeaponMgr()->getWeapon(m_unk84);
            if (weapon == NULL) {
                change_md(2, &aiChrIdx(), 0, 0);
                return 1;
            }
            goal = weapon->getFloorBlk();
            if (goal == NULL) {
                change_md(2, &aiChrIdx(), 0, 0);
                return 1;
            }
        } else {
            goal = target->m_floor;
            if (m_target.m_idx != m_chrIdx.m_idx && stat->m_floor == goal) {
                stick->m_x = 0.7f * stat->get_lr_tgt(&m_target);
                change_md(1, &m_target, 0, 0);
                return 1;
            }
        }
        if (m_cpuType == 12 || (m_cpuType == 7 && m_md == 6)) {
            if (randf() < 0.4f) {
                Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
                float high;
                if (m_flags & 0x20) {
                    high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                } else {
                    high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                }
                aiMgr* mgr = g_aiMgr;
                via = mgr->get_via_blk_team(stat->m_floor, 0, pos.m_x, stat->m_team, &pos, 1, 0,
                                            aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.125f);
            } else {
                change_md(0x66, &m_target, 0x90, 0);
                return 1;
            }
        } else {
            if (goal != NULL) {
                int team = stat->m_team;
                danger = false;
                if ((goal->m_flags & 0x1000) || goal->chk_fl_danger(team)) {
                    danger = true;
                }
                if (danger && stat->m_unkD4 == g_aiMgr->m_unk374 && stat->m_unkD4 > g_aiMgr->m_unk378) {
                    if (stat->m_floor->chk_danger(stat->m_team) && (stat->chk_floor_4000() ||
                                        aiMgr::chkDangerZone((Vec2f*)&stat->m_center, stat->m_team, 2))) {
                            float r = randf();
                            int act;
                            if (r < 0.3f) {
                                act = 0x80;
                            } else if (r < 0.5f) {
                                act = 0x54;
                            } else if (r < 0.7f) {
                                act = 0x52;
                            } else if (r < 0.9f) {
                                act = 0x56;
                            } else {
                                act = 0x72;
                            }
                            change_md(0x66, &m_target, act, 0);
                    } else {
                        change_md(0x66, &m_target, 0x90, 0);
                    }
                    return 1;
                }
            }
            float high;
            if (m_flags & 0x20) {
                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
            } else {
                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
            }
            aiMgr* mgr = g_aiMgr;
            via = mgr->get_via_blk2_team(stat->m_floor, (Vec2f*)&stat->m_pos, goal, stat->m_team,
                                         aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.5f * randf());
        }
        if (via == NULL || stat->m_floor == via) {
            switch (g_aiMgr->m_stageKind) {
            case Stages::ShadowMoses:
                change_md(1, &m_target, 0x1150, 0);
                return 1;
            }
            if (randf() < 0.4f) {
                Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
                float high;
                if (m_flags & 0x20) {
                    high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                } else {
                    high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                }
                aiMgr* mgr = g_aiMgr;
                via = mgr->get_via_blk_team(stat->m_floor, 0, pos.m_x, -1, &pos, 1, 0,
                                            aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.125f);
            }
            if (via == NULL || stat->m_floor == via) {
                s8 near = get_near_target(NULL, 1);
                if (near != m_chrIdx.m_idx && near != m_target.m_idx) {
                    m_target.m_idx = near;
                    m_step = 0;
                    m_stepFrame = -1;
                } else {
                    change_md(2, &m_target, 0x90, 0);
                }
                return 1;
            }
        }
        md_chase_sub_init(via, 0);
        if (m_step == 0) {
            return 1;
        }
        if ((stat->chk_floor_4000() || aiMgr::chkDangerZone((Vec2f*)&stat->m_center, stat->m_team, 2)) &&
            (stat->chk_stat_air_free() || stat->chk_stat_gr_free()) && stat->m_unkA8 > 0 && stat->m_speed.m_y < 0.1f)
        {
            m_step = 4;
            stick->m_x = m_act->m_lr;
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
            break;
        }
        if (m_step == 22 && m_stepFrame >= 0 && !(stat->m_flags & 1) && !(stat->m_flags & 8) && stat->m_situation != 3 &&
            __fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x) > 40.0f)
        {
            s8 rank = m_par.m_rank;
            if (randf() < 0.0095f * rank) {
                m_step = 3;
                break;
            }
        }
    }
    default:
        return md_chase_sub(stick, button);
    }
    return 1;
}

// Sets box from its corners.
static inline void aiSetBox(clAABBox2D* box, const Vec2f& min, const Vec2f& max) {
    box->m_unk1 = min.m_x;
    box->m_unk2 = min.m_y;
    box->m_unk3 = max.m_x;
    box->m_unk4 = max.m_y;
}

// Starts the way to the next floor block: picks the point of the block to head for (m_act's goal), which side to walk
// to and the first step of md_chase_sub (22 = walk, 23 = already in the air, 24 = wait before a wall, 60 = a ladder or
// a ledge, 70 = turn round). HYPOTHESIS: the meaning of the kinds of link (AiClBlock::m_unk3C) and of the steps.
void aiInput::md_chase_sub_init(AiClBlock* via, int unk) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    s8 kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
    switch (kind) {
    case 0xF:
        break;
    case 0x10: {
        float width = 0.5f * (1.1f * aiParam::get_jump_length((aiJumpPar*)&m_par, stat));
        float height;
        if (m_flags & 0x20) {
            height = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
        } else {
            height = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
        }
        height = 0.8f * (0.9f * height);
        clAABBox2D box;
        aiSetBox(&box, Vec2f(via->m_box.m_unk1 - width, via->m_box.m_unk2 - height),
                 Vec2f(via->m_box.m_unk3 + width, via->m_box.m_unk4 + height));
        if (!box.checkInclude(Vec2f(stat->m_pos.m_x, stat->m_pos.m_y))) {
            break;
        }
        via->m_lr = stat->m_speed.m_x > 0.0f ? 1 : -1;
        via->m_unk3C = via->m_lr > 0 ? 0x11 : -0x11;
        via->m_unk38 = stat->m_floor;
        if ((m_unk116 & 2) && m_par.m_workB58[2] != 0) {
            m_flags |= 0x20;
        }
    }
    default:
        if (via->m_unk38 != stat->m_floor) {
            float high;
            if (m_flags & 0x20) {
                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
            } else {
                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
            }
            aiMgr* mgr = (0, g_aiMgr); // MATCH-ONLY: the comma keeps a temporary
            mgr->chk_goto_blk(stat->m_floor, via, stat->m_pos.m_x,
                              aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, stat->m_team);
        }
        break;
    }
    int dir = via->m_unk3C > 0 ? 1 : -1;
    m_act->m_lr = via->m_lr;
    m_act->m_unk0[0] = 0.0f;
    int extra = randi(100) < m_par.m_workB4C[3] ? m_par.m_workB4C[2] : 0;
    s16 frames = m_par.m_workB4C[0] + (extra + randi(m_par.m_workB4C[1] + 1));
    m_unk5C = frames + 12;
    Vec2f goal;
    switch (g_aiMgr->m_stageKind) {
    case 8:
        goal = (via->m_edgeL + via->m_edgeR) * 0.5f;
        if (!g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y),
                                   &Vec2f(stat->m_pos.m_x, m_act->m_goalPos.m_y), 4, NULL, NULL)) {
            m_act->m_lr = goal.m_x >= stat->m_pos.m_x ? 1.0f : -1.0f;
        }
        break;
    default:
        if (via == stat->m_floor) {
            if (m_md == 7) {
                if (stat->m_pos.m_x < 0.5f * (via->m_edgeR.m_x + via->m_edgeL.m_x)) {
                    goal = via->m_edgeR;
                    m_act->m_lr = 1.0f;
                } else {
                    goal = via->m_edgeL;
                    m_act->m_lr = -1.0f;
                }
            } else {
                goal = (via->m_edgeR + via->m_edgeL) * 0.5f;
                m_act->m_lr = goal.m_x >= stat->m_pos.m_x ? 1.0f : -1.0f;
            }
        } else {
            s8 kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
            switch (kind) {
            case 3: {
                AiClBlock* floor = stat->m_floor;
                // The part of the two floors that overlaps. BYTES: this declaration and assignment order gives the registers.
                float floorL;
                float viaL;
                float diffL;
                viaL = via->m_edgeL.m_x;
                floorL = floor->m_edgeL.m_x;
                diffL = floorL - viaL;
                float left = nw4r::math::FSelect(diffL, floorL, viaL);
                float floorR;
                float viaR;
                float diffR;
                viaR = via->m_edgeR.m_x;
                floorR = floor->m_edgeR.m_x;
                diffR = floorR - viaR;
                float right = nw4r::math::FSelect(diffR, viaR, floorR);
                if (dir > 0) {
                    if (left < stat->m_pos.m_x) {
                        left = stat->m_pos.m_x;
                    }
                } else {
                    if (right > stat->m_pos.m_x) {
                        right = stat->m_pos.m_x;
                    }
                }
                goal.m_x = left + (right - left) * randf();
                goal.m_y = via->m_top;
                break;
            }
            case 0xC:
                if (dir > 0) {
                    goal = Vec2f(10.0f + stat->m_floor->m_edgeR.m_x, via->m_top);
                } else {
                    goal = Vec2f(stat->m_floor->m_edgeL.m_x - 10.0f, via->m_top);
                }
                break;
            case 0xF:
            case 0x10: {
                gfArea* ladder = (gfArea*)via->m_unk38;
                float rate = m_act->m_lr > 0.0f ? 0.9f : 0.1f;
                goal.m_x = ladder->m_aabBox.m_unk1 * (1.0f - rate) + ladder->m_aabBox.m_unk3 * rate;
                goal.m_y = ladder->m_aabBox.m_unk4 - 10.0f;
                m_flags |= 0x80;
                break;
            }
            default:
                if (dir > 0) {
                    s8 kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
                    if (kind == 0x11) {
                        m_flags |= 0x80;
                        goal = Vec2f(5.0f + via->m_edgeR.m_x, via->m_edgeR.m_y);
                    } else {
                        goal = Vec2f(via->m_edgeR.m_x - 10.0f, via->m_edgeR.m_y);
                    }
                    kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
                    if (kind == 0xE && goal.m_y < stat->m_floor->m_wallTopL) {
                        goal.m_y = stat->m_floor->m_wallTopL;
                    }
                } else {
                    s8 kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
                    if (kind == 0x11) {
                        m_flags |= 0x80;
                        goal = Vec2f(via->m_edgeL.m_x - 5.0f, via->m_edgeL.m_y);
                    } else {
                        goal = Vec2f(10.0f + via->m_edgeL.m_x, via->m_edgeL.m_y);
                    }
                    kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
                    if (kind == 0xE && goal.m_y < stat->m_floor->m_wallTopR) {
                        goal.m_y = stat->m_floor->m_wallTopR;
                    }
                }
                break;
            }
        }
        if (goal.m_x < 60.0f + g_aiMgr->m_areaLeft) {
            goal.m_x = 60.0f + g_aiMgr->m_areaLeft;
        } else if (goal.m_x > g_aiMgr->m_areaRight - 60.0f) {
            goal.m_x = g_aiMgr->m_areaRight - 60.0f;
        }
        break;
    }
    if (__fabsf(m_act->m_lr) < 0.5f) {
        m_act->m_lr = goal.m_x >= stat->m_pos.m_x ? 1.0f : -1.0f;
    }
    // Aim above the wall at the end of the floor when the goal is past it.
    u32 wall = m_act->m_lr < 1.0f ? 0x100 : 0x200;
    AiClBlock* floor = stat->m_floor;
    u32 flags = floor->m_flags;
    if (!(flags & wall)) {
        if (!(goal.m_y < stat->m_pos.m_y - 1.0f) || !(flags & 0x20020)) {
            if (goal.m_x > floor->m_edgeR.m_x || goal.m_x < floor->m_edgeL.m_x) {
                float top = m_act->m_lr < 0.0f ? floor->m_wallTopL : floor->m_wallTopR;
                if (goal.m_y < top) {
                    goal.m_y = top;
                }
            }
        }
    }
    m_act->set_goal_inf(goal.m_x, goal.m_y, via, (AiClBlock*)unk);
    if (stat->m_flags & 1) {
        s8 kind = via->m_unk3C < 0 ? -via->m_unk3C : via->m_unk3C;
        if (kind == 0x11) {
            m_step = 60;
        } else {
            m_step = 23;
        }
        m_stepFrame = 0;
        return;
    }
    if ((stat->chk_stat_fpass() || stat->chk_stat_ffall()) && stat->m_pos.m_y > m_act->m_goalPos.m_y &&
        stat->m_pos.m_x > m_act->m_goalEdgeL.m_x - 20.0f && stat->m_pos.m_x < 20.0f + m_act->m_goalEdgeR.m_x)
    {
        m_step = 22;
        m_stepFrame = -60;
        return;
    }
    if (g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, 10.0f + stat->m_pos.m_y),
                              &Vec2f(stat->m_pos.m_x + 15.0f * m_act->m_lr, 10.0f + stat->m_pos.m_y), 0x18, NULL, NULL) &&
        randf() < 0.5f)
    {
        m_step = 24;
        m_stepFrame = 13;
        return;
    }
    if (goal.m_y > stat->m_pos.m_y) {
        if (g_aiMgr->m_stageKind != 5 &&
            g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y), &goal, 0x1C, NULL, NULL))
        {
            m_step = 60;
            m_stepFrame = 0;
            return;
        }
        if (stat->get_range_floor(m_act->m_lr, &stat->m_pos) < 5.0f &&
            stat->get_range_floor(-m_act->m_lr, &stat->m_pos) > 15.0f)
        {
            m_step = 70;
            return;
        }
    }
    m_step = 22;
    m_stepFrame = 0;
}

// The walk that md_chase, the moving mode and md_chase_sub_init share, one step at a time: 22/23 walk to the goal point
// and jump, 24 waits before a jump, 60..62 climb, 65 turns at a wall, 70/71 turn round, 3/4 the quick jumps; it leaves
// for another mode when the goal's floor is reached, a target comes near or the way takes too long.
// HYPOTHESIS: the meaning of the steps follows the inputs they give.
int aiInput::md_chase_sub(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if ((stat->m_flags & 8) || stat->chk_chr_stat(0x20, 0x2E)) {
        if (!stat->m_ipBuf.getButton(0)) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
        }
        if (m_stepFrame > 30) {
            change_md(1, &aiChrIdx(), 0, 0);
        }
        return 1;
    }
    if (m_step == 3) {
        if (!stat->chk_stat_gr_free()) {
            if (m_stepFrame > 8) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            return 1;
        }
        m_step = 22;
        m_stepFrame = 0;
    } else if (m_step == 4) {
        if (stat->m_speed.m_y < 0.1f && m_stepFrame < 8) {
            stick->m_x = m_act->m_lr;
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
            return 1;
        }
        m_step = 22;
        m_stepFrame = 0;
    }
    if (stat->m_speed.m_y < 0.0001f && stat->m_unkC0 != 2 && (stat->m_floor->m_flags & 0x10000) &&
        stat->m_pos.m_y < 15.0f + stat->m_floor->m_bottom)
    {
        stick->m_y = 1.0f;
        if (stat->m_unkA8 <= 0 && stat->m_status != 12) {
            switch (stat->m_chrKind) {
            case 0xA:
            case 0x1A:
            case 0x1F:
            case 0x25:
            case 0x32:
            case 0x33:
            case 0x34:
            case 0x35:
                break;
            case 0x18:
                stick->m_y = -1.0f;
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                break;
            default:
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                break;
            }
        }
        aiAct* act = m_act;
        if (act->m_viaJointId != act->m_goalJointId && stat->m_floor->chk_key(&m_act->m_goalJointId)) {
            m_step = 2;
            m_stepFrame = 0;
            return 1;
        }
    }
    if (g_aiMgr->m_stageKind == 5) {
        switch (m_md) {
        case 6:
        case 7:
        case 0xB:
        case 0x16:
        case 0x7A:
            if (stat->m_pos.m_y > 50.0f && stat->m_unkC0 == 0 && (stat->m_floor->m_flags & 0x2000) &&
                stat->m_floor->m_edgeR.m_x - stat->m_floor->m_edgeL.m_x > 11.0f && !(m_stepFrame & 0x3F) && randf() < 0.4f)
            {
                change_md(0x65, &m_target, 0x601A, 0);
                m_unk5E = 20;
                return 1;
            }
            break;
        }
    }
    switch (g_aiMgr->m_stageKind) {
    case 0xB: {
        Stage* stage = g_Stage;
        if ((u8)stage->getZoneState() == 5) {
            Vec3f zone;
            stage->getZonePos(&zone);
            float dx = stat->m_lr * (zone.m_x - stat->m_pos.m_x);
            if (__fabsf(dx) < 30.0f && __fabsf(zone.m_y - stat->m_pos.m_y) < 15.0f && randf() < 0.1f) {
                if (stat->chk_stat_gr_free()) {
                    change_md(1, &m_target, dx > 0.0f ? 0x6031 : 0x6017, 0);
                    return 1;
                }
                if (stat->chk_stat_air_free()) {
                    change_md(1, &m_target, dx > 0.0f ? 0x6021 : 0x6023, 0);
                    return 1;
                }
            }
        }
        break;
    }
    }
    if (m_act->m_goalJointId == 0) {
        m_step = 0;
        m_stepFrame = 0;
        return 1;
    }
    if (stat->chk_over_ground()) {
        if ((m_unk116 & 2) && m_par.m_workB58[0] != 0) {
            s8 near;
            float dist;
            if (stat->m_floor->chk_danger(stat->m_team)) {
                near = m_chrIdx.m_idx;
            } else {
                near = get_near_target(&dist, 0);
            }
            float limit;
            if (near != m_chrIdx.m_idx && (limit = m_par.m_workF14[1], dist < 1.2f * limit)) {
                if (m_unk5C > 0) {
                    m_unk5C = m_unk5C - 1;
                } else {
                    Vec3f diff;
                    float rankRate = m_par.m_rankRate;
                    stat->get_tgt_vector(0.4f * rankRate, &diff, &m_target);
                    limit = m_par.m_workF14[1];
                    if (diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y) < 0.6f * limit) {
                        int extra = randi(100) < m_par.m_workB4C[3] ? m_par.m_workB4C[2] : 0;
                        m_unk5C = m_par.m_workB4C[0] + (extra + randi(m_par.m_workB4C[1] + 1));
                        u8 rate = m_par.m_workB58[near != m_target.m_idx];
                        if (100.0f * randf() <= rate) {
                            float r = randf();
                            u16 act = 0;
                            if (stat->m_flags & 1) {
                                if (stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f) {
                                    act = m_act->get_c_req_id(0x602A, 0, 0, 0);
                                }
                                if (act == 0 || r < 0.4f) {
                                    act = 0x1080;
                                }
                            } else {
                                if (stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f) {
                                    act = m_act->get_c_req_id(0x6018, 0, 0, 0);
                                }
                                if (act == 0 || r < 0.4f) {
                                    act = 0x1010;
                                }
                            }
                            change_md(0x65, &aiChrIdx(near), act, 0);
                            m_unk111 = 0;
                            m_unk5C = m_unk5C + 80;
                            return 1;
                        }
                    }
                }
            } else if (m_unk5C > 20) {
                m_unk5C = m_unk5C - 1;
            } else if (m_unk5C <= 0) {
                int extra = randi(100) < m_par.m_workB4C[3] ? m_par.m_workB4C[2] : 0;
                m_unk5C = m_par.m_workB4C[0] + (extra + randi(m_par.m_workB4C[1] + 1));
            }
        }
        aiStat* target = aiMgr::get_aiStat(&m_target);
        if (target != NULL) {
            if (m_md == 6 || m_md == 0x7A) {
                if (stat->m_floor == target->m_floor && !target->m_floor->chk_key(&m_act->m_goalJointId)) {
                    change_md(0x65, &m_target, 0, 0);
                    return 1;
                }
            } else if (m_md == 5 && m_target.m_idx != m_chrIdx.m_idx &&
                       target->m_floor->chk_key(&m_act->m_goalJointId) == true &&
                       (m_act->m_viaJointId == 0 || m_act->m_viaJointId == m_act->m_goalJointId) &&
                       !stat->m_floor->chk_danger(stat->m_team))
            {
                change_md(0x66, &aiChrIdx(), 0, 0);
                return 1;
            }
        }
    }
    if (m_md == 11) {
        aiWeapon* weapon = aiMgr::getWeaponMgr()->getWeapon(m_unk84);
        AiClBlock* block;
        if (weapon != NULL && (block = weapon->getFloorBlk()) != NULL && block->chk_key((u32*)&m_act->m_unk108)) {
            if (stat->m_floor->chk_key(&m_act->m_goalJointId)) {
                m_unk88 = 0;
            }
        } else {
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
    }
    // Count how long the CPU has been stuck (m_act->m_unk0[0]).
    if (stat->chk_stat_gr_free() ||
        (g_aiMgr->m_stageKind == 5 && stat->chk_stat_air_free() && stat->m_speed.m_y < -0.4f) || stat->m_situation == 3)
    {
        float floorSpeed = stat->m_floor->m_unk10;
        if (__fabsf(floorSpeed) < 0.01f) {
            if (__fabsf(stat->m_speed.m_x) < 0.06f) {
                m_act->m_unk0[0] += 1.0f;
            } else if (m_act->m_unk0[0] > 0.0f) {
                m_act->m_unk0[0] -= 0.1f;
            }
        } else if (__fabsf(stat->m_speed.m_x - floorSpeed) < 0.11f) {
            m_act->m_unk0[0] += 1.8f;
        } else if (m_act->m_unk0[0] > 0.0f) {
            m_act->m_unk0[0] -= 0.1f;
        }
        if (g_aiMgr->m_stageKind == 5) {
            if (m_act->m_unk0[0] > 12.0f) {
                float r = randf();
                if (r < 0.4f) {
                    if (stat->m_lr < 0.0f) {
                        stick->m_x = 1.0f;
                    }
                    button->m_mask = soController::getButtonMask(soController::Pad_Button_Attack);
                    if (stat->m_unkC0 == 0 && (stat->m_floor->m_flags & 0x2000) && randf() < 0.5f) {
                        stick->m_y = -1.0f;
                    }
                    change_md(1, &aiChrIdx(), 0, 0);
                    return 1;
                }
                if (r < 0.8f) {
                    m_act->m_goalPos.m_y = 1.0f + stat->m_pos.m_y;
                    m_step = 23;
                    m_stepFrame = 0;
                }
            } else if (stat->m_flags & 0x10000000) {
                m_act->m_unk0[0] += 1.0f;
            }
        } else if (m_act->m_unk0[0] > 20.0f) {
            float r = randf();
            if (r < 0.4f) {
                stick->m_x = 0.0f;
                change_md(1, &aiChrIdx(), 0, 0);
                return 1;
            }
            if (r < 0.5f) {
                change_md(1, &m_target, 0x52, 0);
                return 1;
            }
        }
    }
    int step = m_step;
    switch (step) {
    case 22:
        if (stat->m_status == 0x65) {
            m_step = 70;
            break;
        }
        if (m_stepFrame < 0) {
            if (stat->chk_stat_gr_free() && m_stepFrame < -4) {
                m_stepFrame = -4;
            }
            if (m_stepFrame >= -4) {
                if (stat->chk_stat_ffall()) {
                    if (m_stepFrame >= -1) {
                        change_md(1, &m_target, 0x3050, 0);
                        return 1;
                    }
                } else {
                    stick->m_y = -1.0f;
                    if (m_stepFrame >= -1) {
                        m_step++;
                    }
                }
            }
            break;
        }
        stick->m_x = m_act->m_lr;
        if ((stat->chk_stat_fpass() || stat->chk_stat_ffall()) && stat->m_pos.m_y > m_act->m_goalPos.m_y &&
            stat->m_pos.m_x > m_act->m_goalEdgeL.m_x - 20.0f && stat->m_pos.m_x < 20.0f + m_act->m_goalEdgeR.m_x)
        {
            m_stepFrame = -60;
            break;
        }
        if (m_act->m_goalPos.m_y >= stat->m_pos.m_y - 1.0f) {
            if (m_act->m_goalPos.m_x < stat->m_floor->m_edgeL.m_x || m_act->m_goalPos.m_x > stat->m_floor->m_edgeR.m_x) {
                if (stat->get_range_floor(m_act->m_lr, &stat->m_pos) < 20.0f) {
                    m_stepFrame = 0;
                    m_step++;
                }
            } else if ((m_act->m_lr > 0.0f && stat->m_pos.m_x - m_act->m_goalPos.m_x > -30.0f) ||
                       (m_act->m_lr < 0.0f && stat->m_pos.m_x - m_act->m_goalPos.m_x < 30.0f))
            {
                m_stepFrame = 0;
                m_step++;
                if (m_md == 0x16) {
                    m_finalWait = 10.0f * randf();
                }
            }
        } else {
            if (m_stepFrame < 900) {
                if ((stat->chk_stat_gr_free() || stat->m_situation == 3) &&
                    stat->get_range_floor(stat->m_lr, &stat->m_pos) < 10.0f && randf() < 0.01f)
                {
                    stick->m_y = 1.0f;
                    m_stepFrame = 900;
                }
            } else if (m_stepFrame < 1000) {
                stick->m_y = 1.0f;
            }
            if (stat->m_flags & 1) {
                if (m_stepFrame < 1000) {
                    if (m_stepFrame >= 900) {
                        m_stepFrame = 1000;
                    } else {
                        m_stepFrame = 1008;
                    }
                } else if (m_stepFrame < 1008) {
                    stick->m_y = 1.0f;
                } else if (m_stepFrame > 1016) {
                    m_stepFrame = 0;
                    m_step++;
                }
            } else if (m_stepFrame >= 1000) {
                m_stepFrame = 0;
            }
        }
        if (stat->m_floor->chk_key(&m_act->m_goalJointId)) {
            float width = 40.0f + aiParam::get_width(&m_chrIdx);
            if (stat->m_scale.m_x > 1.0f) {
                width += 5.0f * (stat->m_scale.m_x - 1.0f);
            }
            if (m_md != 7 ||
                (!(stat->m_flags & 0x10000) && stat->m_pos.m_y > 40.0f + g_aiMgr->m_areaBottom &&
                 stat->m_pos.m_x > width + g_aiMgr->m_areaLeft && stat->m_pos.m_x < g_aiMgr->m_areaRight - width))
            {
                m_stepFrame = 0;
                m_step++;
            }
            if (m_md == 7 && stat->m_pos.m_x * m_act->m_lr > 0.0f &&
                m_act->m_lr * (m_act->m_goalPos.m_x - stat->m_pos.m_x) < 0.0f)
            {
                m_act->m_lr *= -1.0f;
            }
        }
        if (m_stepFrame > 240 && m_stepFrame < 1000) {
            change_md(2, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (!(stat->m_flags & 1)) {
            m_unk58 = -60;
        }
        break;
    case 60:
    case 61:
        if ((stat->m_flags & 1) && !(m_flags & 0x80)) {
            if (m_unk58 < -5) {
                m_unk58 = -5;
            }
            m_stepFrame = 0;
            m_step = 23;
            return 1;
        }
        stick->m_x = m_act->m_lr;
        if (m_step == 61 && m_stepFrame > 10) {
            m_step++;
            m_stepFrame = 0;
        }
        if (m_step <= 61) {
            float range = stat->get_range_floor(m_act->m_lr, &stat->m_pos);
            if (range < 10.0f && !(m_flags & 0x80)) {
                if (stat->m_floor->m_flags & (m_act->m_lr > 0.0f ? 0x200 : 0x100)) {
                    m_step = 65;
                    if (stat->m_status == 4) {
                        stick->m_y = 1.0f;
                        m_stepFrame = 0;
                    } else {
                        stick->m_x = -m_act->m_lr;
                        m_stepFrame = -4;
                    }
                } else if (range < 2.0f) {
                    if (g_aiMgr->m_stageKind == 0x2D && randf() < 0.7f) {
                        change_md(1, &m_target, 0x1150, 0);
                        return 1;
                    }
                    m_stepFrame = 0;
                    m_step = 23;
                }
            } else {
                float high;
                if (m_flags & 0x20) {
                    high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                } else {
                    high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                }
                if ((stat->m_pos.m_y + high - 3.0f >= m_act->m_goalPos.m_y ||
                     stat->m_pos.m_y >= stat->m_floor->m_bottom - 0.1f) &&
                    m_step == 60 &&
                    !g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y),
                                           &Vec2f(stat->m_pos.m_x, m_act->m_goalPos.m_y), 4, NULL, NULL))
                {
                    m_step++;
                    if (m_flags & 0x80) {
                        button->m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
                    }
                    m_stepFrame = 0;
                }
                if ((m_flags & 0x80) && m_stepFrame > 30 && m_act->m_goalPos.m_y > stat->m_pos.m_y + high) {
                    change_md(2, &aiChrIdx(), 0, 0);
                    return 1;
                }
            }
        }
        if (m_stepFrame > 240) {
            change_md(2, &aiChrIdx(), 0, 0);
            return 1;
        }
        break;
    case 62:
        if (stat->chk_stat_gr_free() || ((m_flags & 0x80) && stat->chk_stat_air_free())) {
            m_act->m_lr = stat->m_pos.m_x < m_act->m_goalPos.m_x ? 1.0f : -1.0f;
            stick->m_x = m_act->m_lr;
            m_step = 23;
            m_stepFrame = -20;
            if (m_flags & 0x80) {
                AiClBlock* block = g_aiMgr->search_blk1(&m_act->m_goalJointId);
                if (block != NULL) {
                    if (m_act->m_goalPos.m_x > block->m_edgeR.m_x - 5.0f) {
                        m_act->m_goalPos.m_x = block->m_edgeR.m_x - 5.0f;
                    } else if (m_act->m_goalPos.m_x < 5.0f + block->m_edgeL.m_x) {
                        m_act->m_goalPos.m_x = 5.0f + block->m_edgeL.m_x;
                    }
                }
            }
        }
        break;
    case 65:
        if (m_stepFrame > 0) {
            if (stat->m_speed.m_y >= 0.0f) {
                m_unk58 = -50;
            } else {
                m_unk58 = -5;
            }
            float dist = __fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x);
            if (dist > 0.9f * aiParam::get_jump_length((aiJumpPar*)&m_par, stat)) {
                stick->m_x = m_act->m_lr;
            } else {
                stick->m_x = 0.75f * m_act->m_lr;
            }
            stick->m_y = 1.0f;
            if (m_stepFrame > 20) {
                m_step = 23;
                m_stepFrame = 0;
            }
        } else {
            stick->m_x = -0.3f * m_act->m_lr;
        }
        break;
    case 70:
        if (stat->m_status != 0x65) {
            if (__fabsf(stat->m_floor->m_edgeL.m_x - stat->m_floor->m_edgeR.m_x) < 15.0f || randf() < 0.3f) {
                if (g_aiMgr->m_stageKind == 0x2D && randf() < 0.7f) {
                    change_md(1, &m_target, 0x1150, 0);
                    return 1;
                }
                m_step = 23;
                m_stepFrame = -8;
            } else {
                m_stepFrame = 0;
                m_step++;
            }
        }
        break;
    case 71:
        if (m_stepFrame < 16) {
            stick->m_x = -0.7f * m_act->m_lr;
        } else if (m_stepFrame == 18) {
            stick->m_x = 0.7f * m_act->m_lr;
        } else if (m_stepFrame > 24) {
            m_step = 0;
            m_stepFrame = 0;
        }
        break;
    default:
        if (stat->m_status == 0x65) {
            m_step = 70;
            break;
        }
        switch (g_aiMgr->m_stageKind) {
        case 5:
            if (stat->m_pos.m_x > m_act->m_goalEdgeR.m_x && stat->m_pos.m_y > m_act->m_goalEdgeR.m_y &&
                __fabsf(m_act->m_goalEdgeL.m_x - m_act->m_goalEdgeR.m_x) < 12.0f)
            {
                switch (m_md) {
                case 6:
                    change_md(0x65, &aiChrIdx(), 0, 0);
                    break;
                case 5:
                    change_md(0x66, &aiChrIdx(), 0, 0);
                    break;
                default:
                    m_step = 0;
                    m_stepFrame = 0;
                    break;
                }
                return 1;
            }
            break;
        }
        if (step == 23 || step == 24) {
            float jumpY;
            float dist;
            if (!(stat->m_flags & 1) && (dist = __fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x),
                                         dist > 1.8f * aiParam::get_jump_length((aiJumpPar*)&m_par, stat)))
            {
                jumpY = 1.0f + m_act->m_goalPos.m_y;
            } else {
                jumpY = m_act->m_goalPos.m_y - 0.5f;
            }
            if (stat->m_pos.m_y < jumpY && (stat->m_unkC0 == 2 || !stat->m_floor->chk_key(&m_act->m_goalJointId))) {
                float fall = stat->m_chrKind == 0xC ? 0.1f : 0.0f;
                if (m_step == 23) {
                    if (!(stat->m_flags & 1) ||
                        (stat->m_speed.m_y <= fall &&
                         !g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y),
                                                &Vec2f(stat->m_pos.m_x + 8.0f * stat->m_speed.m_x,
                                                       stat->m_pos.m_y + (stat->m_unkA4 + aiParam::get_air_high(&m_chrIdx))),
                                                4, NULL, NULL)))
                    {
                        stick->m_y = 1.0f;
                        if (m_stepFrame < -4) {
                            m_stepFrame = -4;
                        }
                    }
                }
                if (m_step == 24 && m_stepFrame > 12 && !(stat->m_flags & 1)) {
                    m_step = 23;
                } else if ((stat->m_flags & 1) && stat->m_speed.m_y < fall) {
                    if (stat->m_unkA8 > 0) {
                        m_step = 40;
                    } else if ((m_flags & 0x20) && stat->chk_stat_air_free()) {
                        stick->m_y = 1.0f;
                        button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                    }
                } else if (stat->m_situation == 0x16 && m_par.m_rank >= 60) {
                    aiAct* act = m_act;
                    if (act->m_goalPos.m_y - stat->m_pos.m_y < 0.25f * aiParam::get_jump_high((aiJumpPar*)&m_par, stat)) {
                        float dist = __fabsf(act->m_goalPos.m_x - stat->m_pos.m_x);
                        if (dist < 0.5f * aiParam::get_jump_length((aiJumpPar*)&m_par, stat)) {
                            m_step = 24;
                        }
                    }
                }
            }
        } else {
            m_step++;
            if (m_step > 44) {
                m_step = 23;
            }
        }
        if (stat->m_speed.m_y > 0.0f) {
            int wait = -10;
            if (stat->m_unkA8 > 0) {
                wait = -52;
            }
            if (m_unk58 > wait) {
                m_unk58 = wait;
            }
        } else if (!stat->chk_over_ground()) {
            AiClBlock* block = g_aiMgr->search_blk1(&m_act->m_goalJointId);
            if (block != NULL &&
                (m_act->m_goalPos.m_x < block->m_edgeL.m_x || m_act->m_goalPos.m_x > block->m_edgeR.m_x))
            {
                Vec2f pos;
                if (m_act->m_goalPos.m_x < block->m_edgeL.m_x) {
                    pos = block->m_edgeL;
                    pos.m_x += (block->m_edgeR.m_x - block->m_edgeL.m_x) * (0.1f + 0.4f * randf());
                } else {
                    pos = block->m_edgeR;
                    pos.m_x += (block->m_edgeL.m_x - block->m_edgeR.m_x) * (0.1f + 0.4f * randf());
                }
                if (!g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y), &pos, 0xFF, NULL, block)) {
                    m_act->m_goalPos = pos;
                }
            }
        }
        if (m_stepFrame >= 0) {
            float dist;
            if (!(m_flags & 0x80) &&
                (stat->m_chrKind != 0x10 ||
                 ((u32)stat->chk_over_ground() == 1 && (dist = __fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x),
                                                        dist < 0.9f * aiParam::get_jump_length((aiJumpPar*)&m_par, stat)))) &&
                m_act->m_goalPos.m_y > 1.0f + stat->m_pos.m_y && stat->m_speed.m_y > -0.1f)
            {
                float angle = atan2(m_act->m_goalPos.m_x - stat->m_pos.m_x, m_act->m_goalPos.m_y - stat->m_pos.m_y);
                float size = __fabsf(angle);
                if (!(size < 0.47123894f)) {
                    if (size < 1.4137168f) {
                        float x = 1.0610329f * (size - 0.47123894f);
                        stick->m_x = angle > 0.0f ? x : -x;
                    } else {
                        stick->m_x = angle > 0.0f ? 1.0f : -1.0f;
                    }
                }
            } else {
                float dx = m_act->m_goalPos.m_x - stat->m_pos.m_x;
                if (m_act->m_goalPos.m_y > stat->m_pos.m_y - 1.0f || stat->m_floor->chk_key(&m_act->m_goalJointId)) {
                    dx *= 0.0625f;
                } else {
                    dx += -10.0f * stat->m_speed.m_x;
                    if (dx * m_act->m_lr < 0.0f) {
                        dx *= 0.25f;
                    } else {
                        dx *= 0.0625f;
                    }
                    if (m_act->m_goalPos.m_x > stat->m_pos.m_x) {
                        if (dx < 0.1f) {
                            dx = 0.1f;
                        }
                    } else if (dx > -0.1f) {
                        dx = -0.1f;
                    }
                }
                if (dx > 1.0f) {
                    dx = 1.0f;
                } else if (dx < -1.0f) {
                    dx = -1.0f;
                }
                stick->m_x = dx;
            }
        }
        if (m_stepFrame > 20 || stat->m_floor->chk_key(&m_act->m_goalJointId)) {
            if (!(stat->m_flags & 1)) {
                if (m_md == 6 || m_md == 0x7A) {
                    aiStat* target = aiMgr::get_aiStat(&m_target);
                    if (target != NULL && target->m_floor != stat->m_floor) {
                        float range = __fabsf(stat->get_range(0.0f, &m_target));
                        float limit = m_par.m_workF14[1];
                        if (range > limit || __fabsf(target->m_pos.m_y - stat->m_pos.m_y) > 40.0f) {
                            m_step = 0;
                            m_stepFrame = 0;
                            return 1;
                        }
                    }
                    change_md(0x65, &m_target, 0, 0);
                } else {
                    u32 via = m_act->m_viaJointId;
                    if (via != 0) {
                        bool reached = false;
                        if (m_act->m_goalUnk48 == m_act->m_viaUnk48 && m_act->m_goalJointId == via) {
                            reached = true;
                        }
                        if (!reached && !(m_flags & 2)) {
                            float r = randf();
                            switch (m_cpuType) {
                            case 4:
                            case 5:
                                r *= 4.0f;
                                break;
                            }
                            if (r > 0.25f) {
                                m_step = 2;
                                m_stepFrame = 0;
                                return 1;
                            }
                        }
                    }
                    if (m_md == 5 && !(m_flags & 2)) {
                        change_md(0x66, &aiChrIdx(), 0, 0);
                    } else {
                        change_md(1, &aiChrIdx(), 0, 0);
                    }
                }
                return 1;
            }
            if (stat->m_unkC0 != 2 && stat->m_floor->chk_key(&m_act->m_goalJointId)) {
                if (m_md == 6 || m_md == 0x7A) {
                    aiStat* target = aiMgr::get_aiStat(&m_target);
                    if (target != NULL && target->m_floor == stat->m_floor) {
                        change_md(0x65, &m_target, 0, 0);
                        return 1;
                    }
                } else if (!(m_flags & 2)) {
                    if (m_act->m_viaJointId != 0) {
                        bool reached = false;
                        if (m_act->m_goalUnk48 == m_act->m_viaUnk48 && m_act->m_goalJointId == m_act->m_viaJointId) {
                            reached = true;
                        }
                        if (!reached) {
                            break;
                        }
                    }
                    if (m_md == 5) {
                        change_md(0x66, &aiChrIdx(), 0, 0);
                    } else {
                        change_md(1, &aiChrIdx(), 0, 0);
                    }
                    return 1;
                }
            }
        }
        break;
    }
    if (g_aiMgr->m_stageKind == 5 && stat->m_pos.m_y > 90.0f && stat->m_unkC0 == 0 && (stat->m_floor->m_flags & 0x2000) &&
        stat->m_floor->m_edgeR.m_x - stat->m_floor->m_edgeL.m_x > 50.0f &&
        ((stat->m_pos.m_x < -50.0f && stick->m_x < 0.0f) || (stat->m_pos.m_x > 50.0f && stick->m_x > 0.0f)))
    {
        stick->m_x = 0.0f;
    }
    return 1;
}

// The get-up mode (mode 4, situations 6 and 7): waits a random time (shorter at a higher rank), then picks how to get
// up from the ledge (situation 6) or from the floor: up, attack, jump, roll / guard, drop off or a roll to one side.
// HYPOTHESIS: unnamed in the map; the meaning of the steps follows the inputs they give.
int aiInput::md_down(Vec2f* stick, ipPadButton* button) {
    s8 rank;
    bool drop;
    bool safe;
    bool below;
    bool low;
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiStat* target = aiMgr::get_aiStat(&m_target);
    if (m_step == 0) {
        if (stat->m_situation == 6) {
            rank = m_par.m_rank;
            m_stepFrame = (int)(-90.0f * (0.8f - 0.003f * rank) * (0.1f + 0.9f * randf())) + 20;
        } else {
            rank = m_par.m_rank;
            m_stepFrame = (int)(-90.0f * (0.8f - 0.003f * rank) * (0.2f + 0.8f * randf())) + 15;
        }
        if (m_stepFrame > 0) {
            m_stepFrame = 0;
        }
        m_step++;
    }
    if (m_step == 1) {
        if (stat->m_status == 0x4A || stat->m_status == 0x74) {
            m_stepFrame--;
        }
        if (stat->m_status == 0xBE && m_par.m_rank > 40) {
            int i;
            for (i = 0; i < aiMgr::NumPlayers; i++) {
                aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
                if (i == m_chrIdx.m_idx || other->m_team == stat->m_team || (other->m_flags & 0x8000)) {
                    continue;
                }
                if (((other->m_flags & 0x100) && other->m_status != 0xBE) || (other->m_flags & 0x800)) {
                    break;
                }
            }
            if (i < aiMgr::NumPlayers) {
                m_stepFrame--;
            } else {
                aiWeaponMgr* weaponMgr = (g_aiMgr, g_aiMgr->m_weaponMgr);
                if (weaponMgr->search1(-1, 0x82) > 0) {
                    int team = weaponMgr->enum_searched()->m_team;
                    if (team != stat->m_team) m_stepFrame--;
                }
            }
        }
        if (m_stepFrame >= 0) {
            float r = randf();
            switch (m_cpuType) {
            case 1:
            case 2:
            case 3:
                m_step = 2;
                break;
            default:
                if (stat->m_situation == 6) {
                    m_target.m_idx = get_near_target(NULL, 0);
                    target = aiMgr::get_aiStat(&m_target);
                    if (m_target.m_idx != m_chrIdx.m_idx && target->m_situation == 14) {
                        m_stepFrame = -4;
                        return 1;
                    }
                    Vec2f goal;
                    switch (m_mdPrev) {
                    case 5:
                    case 6:
                    case 7:
                    case 11:
                    case 0x16:
                    case 0x7A:
                        goal = m_act->m_goalPos;
                        break;
                    case 2:
                    case 3:
                    case 0x15:
                        goal = Vec2f(stat->m_pos.m_x, 10.0f + stat->m_pos.m_y);
                        break;
                    case 12: {
                        aiWeapon* weapon = aiMgr::getWeaponMgr()->getWeapon(m_unk84);
                        if (weapon != NULL) {
                            goal.m_x = weapon->m_pos.m_x;
                            goal.m_y = weapon->m_pos.m_y;
                            break;
                        }
                    }
                    default:
                        goal = Vec2f(target->m_pos.m_x, target->m_pos.m_y);
                        break;
                    }
                    drop = false;
                    safe = false;
                    low = false;
                    below = false;
                    if ((m_target.m_idx == m_chrIdx.m_idx || target->chk_over_ground()) && goal.m_y < stat->m_pos.m_y) {
                        below = true;
                    }
                    if (below) {
                        if (goal.m_y < stat->getNearFloorEdge().m_y - 15.0f) {
                            low = true;
                        }
                    }
                    if (low) {
                        bool ok = true;
                        if (m_target.m_idx != m_chrIdx.m_idx && target->m_floor->chk_danger(stat->m_team)) {
                            ok = false;
                        }
                        if (ok) {
                            safe = true;
                        }
                    }
                    if (safe && randf() < 0.9f) {
                        drop = true;
                    }
                    if (drop) {
                        if (m_target.m_idx != m_chrIdx.m_idx) {
                            goal.m_y = target->m_center.m_y;
                        }
                        if (randf() < 0.2f ||
                            !g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, stat->m_pos.m_y - 10.0f), &goal, 0x1C, NULL, NULL) ||
                            !g_aiMgr->chk_cl_cross(&Vec2f(stat->m_pos.m_x, goal.m_y), &goal, 0x1C, NULL, NULL)) {
                            m_step = 6;
                        } else {
                            m_step = 4;
                        }
                    } else if (m_par.m_rank < 35) {
                        if (randf() < 0.02f) {
                            m_step = 6;
                        } else {
                            bool attack = false;
                            if (m_unk116 & 2) {
                                s8 rank = m_par.m_rank;
                                if (randf() < 0.05f + 0.02f * rank) {
                                    attack = true;
                                }
                            }
                            m_step = attack ? 3 : 2;
                        }
                    } else if (m_unk116 & 2) {
                        if (m_target.m_idx != m_chrIdx.m_idx && !target->chk_over_ground() && randf() < 0.85f) {
                            float y = target->m_pos.m_y;
                            float speed = target->m_speed.m_y;
                            if (y < stat->m_pos.m_y && y > stat->m_pos.m_y - (speed > 0.0f ? 35.0f : 15.0f)) {
                                m_step = randf() < 0.8f ? 6 : 4;
                            } else {
                                m_step = 4;
                            }
                        } else {
                            if (stat->m_unkC4 >= 100.0f) {
                                float rate = 0.0022f * m_par.m_rank;
                                r = rate + r * (1.0f - rate);
                            }
                            if (r < 0.1f) {
                                m_step = 2;
                            } else if (r < 0.25f) {
                                m_step = 3;
                            } else if (r < 0.8f) {
                                m_step = 4;
                            } else {
                                m_step = 5;
                            }
                        }
                    } else {
                        if (r < 0.2f) {
                            m_step = 2;
                        } else if (r < 0.7f) {
                            m_step = 4;
                        } else {
                            m_step = 5;
                        }
                    }
                } else {
                    s8 rank = m_par.m_rank;
                    if (rank < 35) {
                        if (r < 0.6f) {
                            m_step = ((m_unk116 & 2) && r < 0.05f + 0.01f * rank) ? 3 : 2;
                        } else if (r < 0.8f) {
                            m_step = 7;
                        } else {
                            m_step = 8;
                        }
                    } else if (m_unk116 & 2) {
                        if (r < 0.4f) {
                            m_step = stat->chkDangerZoneAway() ? 2 : 3;
                        } else if (r < 0.45f) {
                            m_step = 2;
                        } else if (r < 0.725f) {
                            m_step = 7;
                        } else {
                            m_step = 8;
                        }
                    } else {
                        if (r < 0.1f) {
                            m_step = 2;
                        } else if (r < 0.55f) {
                            m_step = 7;
                        } else {
                            m_step = 8;
                        }
                    }
                }
                // Do not roll out of the area.
                if (m_step == 8) {
                    if (stat->m_pos.m_x < 40.0f * stat->m_scale.m_x + g_aiMgr->m_areaLeft) {
                        m_step = 7;
                    }
                } else if (m_step == 7) {
                    if (stat->m_pos.m_x > g_aiMgr->m_areaRight - 40.0f * stat->m_scale.m_x) {
                        m_step = 8;
                    }
                }
                break;
            }
            m_stepFrame = 0;
        }
    }
    if (m_step > 1) {
        switch (m_step) {
        case 2:
            if (m_stepFrame & 1) {
                stick->m_y = 1.0f;
            }
            if (m_stepFrame > 10) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        case 3:
            if (m_stepFrame & 1) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            }
            if (m_stepFrame > 10) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        case 4:
            if (m_stepFrame & 1) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
            }
            if (m_stepFrame > 2) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        case 5:
            if (m_stepFrame & 1) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
            }
            if (m_stepFrame > 10) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        case 6:
            m_unk58 = -12;
            if (m_stepFrame & 1) {
                stick->m_x = -stat->m_lr;
            }
            if (m_stepFrame > 2) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        default:
            if (m_stepFrame & 1) {
                stick->m_x = m_step == 7 ? 1.0f : -1.0f;
            }
            if (m_stepFrame > 10) {
                change_md(1, &aiChrIdx(), 0, 0);
            }
            break;
        }
    }
    return 1;
}

// The moving mode (modes 5, 7 and 0x16): like md_chase, but towards a floor block instead of a target. Step 0 picks a
// side (away from the target in mode 5, else at random) and may set flag 0x20, the special jump; steps 1-2 pick the next
// block on the way: on the stage kinds 8 and 5 the top / right one, in mode 7 the centre one or the target's, in mode
// 0x16 the centre one, and in mode 5 the one furthest from the opponents (kept in aiAct's via key). The rest is shared
// with md_chase. HYPOTHESIS: the meaning of the modes, steps and actions follows md_chase.
int aiInput::md_away(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    s8 rank;
    aiMgr* mgr;
    AiClBlock* goal;
    int i;
    AiClBlock* via;
    switch (m_step) {
    case 0:
        if (m_md == 5) {
            m_act->m_lr = -stat->get_lr_tgt(&m_target);
        } else {
            m_act->m_lr = randf() < 0.5f ? 1.0f : -1.0f;
        }
        if ((m_unk116 & 2) && m_par.m_workB58[2] != 0 && !(stat->m_flags & 1) && randf() < 0.45f) {
            m_flags |= 0x20;
        }
        m_step++;
    case 1:
    case 2: {
        AiClBlock* near = NULL;
        switch (g_aiMgr->m_stageKind) {
        case 8: {
            Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
            goal = g_aiMgr->get_top_block(stat->m_team);
            float high;
            if (m_flags & 0x20) {
                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
            } else {
                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
            }
            mgr = g_aiMgr;
            via = mgr->get_via_blk_team(stat->m_floor, (int)goal, pos.m_x, stat->m_team, &pos, 1, 0,
                                        aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.25f);
            break;
        }
        case 5:
            if (stat->m_pos.m_x < 100.0f) {
                Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
                AiClBlock* goal = g_aiMgr->get_right_block(stat->m_team);
                {
                    float high;
                    if (m_flags & 0x20) {
                        high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                    } else {
                        high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                    }
                    mgr = g_aiMgr;
                    via = mgr->get_via_blk2_team(stat->m_floor, (Vec2f*)&stat->m_pos, goal, stat->m_team,
                                                 aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.5f * randf());
                }
                if (stat->m_floor == via) {
                    float high;
                    if (m_flags & 0x20) {
                        high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                    } else {
                        high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                    }
                    mgr = g_aiMgr;
                    via = mgr->get_via_blk_team(stat->m_floor, (int)goal, pos.m_x, stat->m_team, &pos, 1, 0,
                                                aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.25f);
                }
                break;
            }
        default:
            if (m_md == 7 || m_md == 0x16) {
                Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
                if (m_md == 0x16 || randf() < 0.5f) {
                    goal = g_aiMgr->get_center_block(stat->m_team);
                } else {
                    goal = aiMgr::get_aiStat(&m_target)->m_floor;
                }
                if (stat->m_floor == goal) {
                    via = goal;
                    break;
                }
                {
                    float high;
                    if (m_flags & 0x20) {
                        high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                    } else {
                        high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                    }
                    mgr = g_aiMgr;
                    via = mgr->get_via_blk2_team(stat->m_floor, (Vec2f*)&stat->m_pos, goal, stat->m_team,
                                                 aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.5f * randf());
                }
                if (stat->m_floor == via) {
                    float high;
                    if (m_flags & 0x20) {
                        high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                    } else {
                        high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                    }
                    mgr = g_aiMgr;
                    via = mgr->get_via_blk_team(stat->m_floor, 0, pos.m_x, stat->m_team, &pos, 1, 0,
                                                aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.125f);
                }
            } else {
                Vec2f points[aiMgr::NumPlayers];
                int count = 0;
                for (i = 0; i < aiMgr::NumPlayers; i++) {
                    aiStat* other = aiMgr::get_aiStat(&aiChrIdx(i));
                    if (i == m_chrIdx.m_idx || (other->m_flags & 0x8000) || other->m_unkCC == stat->m_unkCC) {
                        continue;
                    }
                    points[count] = Vec2f(other->m_pos.m_x, other->m_pos.m_y);
                    count++;
                }
                if (count == 0) {
                    points[count] = Vec2f(stat->m_pos.m_x, stat->m_pos.m_y);
                    count++;
                }
                float weight = (-1.3f - 0.7f * randf()) / count;
                if (m_step == 2 && m_act->m_viaJointId != 0) {
                    near = g_aiMgr->search_blk1(&m_act->m_viaJointId);
                    if (near == NULL) {
                        m_act->m_viaJointId = 0;
                        float high;
                        if (m_flags & 0x20) {
                            high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                        } else {
                            high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                        }
                        mgr = g_aiMgr;
                        via = mgr->get_via_blk_team(stat->m_floor, 0, stat->m_pos.m_x, stat->m_team, points, count, (int)&near,
                                                    aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, weight);
                    } else {
                        {
                            float high;
                            if (m_flags & 0x20) {
                                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                            } else {
                                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                            }
                            mgr = g_aiMgr;
                            via = mgr->get_via_blk2_team(stat->m_floor, (Vec2f*)&stat->m_pos, near, stat->m_team,
                                                         aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.5f * randf());
                        }
                        if (stat->m_floor == via) {
                            float high;
                            if (m_flags & 0x20) {
                                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                            } else {
                                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                            }
                            mgr = g_aiMgr;
                            via = mgr->get_via_blk_team(stat->m_floor, 0, stat->m_pos.m_x, stat->m_team, points, count, (int)&near,
                                                        aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, weight);
                        }
                    }
                } else {
                    float high;
                    if (m_flags & 0x20) {
                        high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
                    } else {
                        high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
                    }
                    mgr = g_aiMgr;
                    via = mgr->get_via_blk_team(stat->m_floor, 0, stat->m_pos.m_x, stat->m_team, points, count, (int)&near,
                                                aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, weight);
                }
            }
            break;
        }
        if (via == NULL) {
            Vec2f pos(stat->m_pos.m_x, stat->m_pos.m_y);
            float high;
            if (m_flags & 0x20) {
                high = aiParam::get_jump_high_sp((aiJumpPar*)&m_par, stat);
            } else {
                high = aiParam::get_jump_high((aiJumpPar*)&m_par, stat);
            }
            mgr = g_aiMgr;
            via = mgr->get_via_blk_team(stat->m_floor, 0, pos.m_x, -1, &pos, 1, 0,
                                        aiParam::get_jump_length((aiJumpPar*)&m_par, stat), high, 0.125f);
            if (via == NULL) {
                change_md(0x66, &m_target, 0x90, 0);
                return 1;
            }
        }
        if (stat->m_floor == via) {
            if (m_md == 7 || m_md == 0x16) {
                if (g_aiMgr->m_stageKind == 5 && stat->m_unkC0 == 0 && (stat->m_floor->m_flags & 0x2000) && randf() < 0.4f) {
                    change_md(0x65, &m_target, 0x601A, 0);
                    m_unk5E = 20;
                    return 1;
                }
            } else if (g_aiMgr->m_stageKind != 0xB) {
                change_md(2, &aiChrIdx(), 0, 0);
                m_unk65 = 2.0 + 2.5 * randf();
                return 1;
            }
        }
        md_chase_sub_init(via, (int)near);
        if ((stat->chk_floor_4000() || aiMgr::chkDangerZone((Vec2f*)&stat->m_center, stat->m_team, 2)) &&
            (stat->chk_stat_air_free() || stat->chk_stat_gr_free()) && stat->m_unkA8 > 0 && stat->m_speed.m_y < 0.1f)
        {
            m_step = 4;
            stick->m_x = m_act->m_lr;
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
            break;
        }
        if (m_step == 22 && m_stepFrame >= 0 && !(stat->m_flags & 1) && !(stat->m_flags & 8) && stat->m_situation != 3 &&
            __fabsf(stat->m_pos.m_x - m_act->m_goalPos.m_x) > 40.0f)
        {
            rank = m_par.m_rank;
            if (randf() < 0.0095f * rank) {
                m_step = 3;
                break;
            }
        }
    }
    default:
        return md_chase_sub(stick, button);
    }
    return 1;
}

// Using the held item (mode 0xD). Step 0 checks the target (and leaves for mode 0x14 or 6 when there is none or it is
// too far away on another floor), step 1 turns towards it, the steps 2-3 use the item by its trait bits: throw it, swing
// or fire it in a direction picked from the distance and at random; step 10 drops or throws the item away, step 11
// throws it off a guard, step 12 in the air. HYPOTHESIS: the meaning of the steps, of the trait bits (aiStat::m_unk1B0)
// and of the target's flag 0x800000.
int aiInput::md_item_shoot(Vec2f* stick, ipPadButton* button) {
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    aiStat* target = aiMgr::get_aiStat(&m_target);
    switch (m_step) {
    case 0:
        target_check();
        if (m_chrIdx.m_idx == m_target.m_idx) {
            if (stat->m_unk1B0 & 1) {
                m_step = 10;
                m_stepFrame = 0;
                return 0;
            }
            change_md(0x14, &aiChrIdx(), 0, 0);
            return 1;
        }
        if (stat->m_haveItemKind == Item_CrackerLauncher) {
            float lr = stat->get_lr_tgt(&m_target);
            if (lr * stat->m_lr < 0.0f) {
                m_stepFrame = -16;
            }
        } else if (!(stat->m_unk1B0 & 1) || stat->m_haveItemKind == Item_AssistTrophy || stat->m_haveItemKind == Item_PokeBall) {
            if (m_act->m_id != 0x3030 && target->m_floor != stat->m_floor) {
                float range = __fabsf(stat->get_range(0.0f, &m_target));
                float limit = m_par.m_workF14[0];
                if (range > limit ||
                    __fabsf(target->m_pos.m_y - stat->m_pos.m_y) > 40.0f)
                {
                    change_md(6, &aiChrIdx(), 0, 0);
                    return 0;
                }
            }
        }
        if (!(m_unk116 & 2)) {
            m_step = 10;
            m_stepFrame = 0;
            return 0;
        }
        m_step++;
    case 1:
        if (m_stepFrame >= 0) {
            float lr = stat->get_lr_tgt(&m_target);
            if (lr * stat->m_lr > 0.0f || m_stepFrame > 8) {
                m_step++;
                if (stat->m_haveItemKind == Item_CrackerLauncher && randf() < 0.7f) {
                    m_step++;
                }
                m_stepFrame = 0;
            } else {
                stick->m_x = lr;
            }
        }
        break;
    case 10:
        if (target->m_flags & 0x800000) {
            if (stat->chk_transition(0x40)) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                m_step += 2;
                m_stepFrame = 0;
            } else if (stat->chk_stat_gr_free()) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                m_step++;
                m_stepFrame = 0;
            } else if (stat->m_flags & 1) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                m_step += 2;
                m_stepFrame = 0;
            }
        } else if (stat->chk_stat_gr_free() || stat->chk_stat_air_free()) {
            s8 rank = m_par.m_rank;
            if (randf() < 0.02f * rank) {
                if (target->m_pos.m_y > 20.0f + stat->m_pos.m_y &&
                    __fabsf(target->m_pos.m_x - stat->m_center.m_x) < 20.0f)
                {
                    stick->m_y = 1.0f;
                } else {
                    stick->m_x = stat->get_lr_tgt(&m_target);
                }
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack) |
                                  soController::getButtonMask(soController::Pad_Button_Guard);
                change_md(1, &aiChrIdx(), 0, 0);
                return 1;
            }
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
            m_step++;
            m_stepFrame = 0;
        }
        if (m_stepFrame >= 10) {
            change_md(1, &aiChrIdx(), 0, 0);
        }
        break;
    case 11:
        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
        if (m_stepFrame > 1) {
            float r = randf();
            if (r < 0.5f) {
                stick->m_x = stat->get_lr_tgt(&m_target);
            } else if (r < 0.7f) {
                stick->m_y = 1.0f;
            }
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            change_md(1, &aiChrIdx(), 0, 0);
            return 1;
        }
        break;
    case 12:
        if ((stat->m_flags & 1) && (m_stepFrame & 1)) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
        }
        if (!(stat->m_flags & 1) || m_stepFrame >= 10) {
            change_md(1, &aiChrIdx(), 0, 0);
        }
        break;
    default:
        if (stat->m_haveItemKind == Item_CrackerLauncher) {
            stick->m_y = m_step == 2 ? 1.0f : -1.0f;
        }
        if (m_stepFrame > 2) {
            float r = randf();
            int trait = stat->m_unk1B0;
            if (stat->m_haveItemKind == Item_CrackerLauncher && !stat->chk_over_ground()) {
                trait = 0;
            }
            if (m_stepFrame == 3) {
                if (stat->m_haveItemKind == Item_SuperScope && stat->m_lr * stat->get_lr_tgt(&m_target) > 0.0f) {
                    m_stepFrame += (int)(70.0f * randf());
                } else {
                    m_stepFrame += 70;
                }
            }
            if (stat->m_haveItemKind == Item_SuperScope) {
                float lr = stat->get_lr_tgt(&m_target);
                if (stat->get_range(0.0f, &m_target) < 35.0f && stat->get_range_floor(-lr, &stat->m_pos) > 5.0f) {
                    stick->m_x = -0.8f * lr;
                }
                if ((target->m_flags & 0x800000) && (m_stepFrame & 1) && stat->chk_transition(0x40)) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                    m_step = 10;
                    m_stepFrame = 0;
                    return 1;
                }
            }
            if ((stat->m_unk1B0 & 1) && stat->m_haveItemKind != Item_AssistTrophy && stat->m_haveItemKind != Item_PokeBall) {
                if ((target->m_flags & 0x800000) || stat->get_range(0.0f, &m_target) < 30.0f || r < 0.3f) {
                    stick->m_y = 1.0f;
                } else {
                    stick->m_x = stat->get_lr_tgt(&m_target);
                }
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else if (trait & 8) {
                if (target->m_flags & 0x800000) {
                    stick->m_y = 1.0f;
                } else {
                    switch (stat->m_haveItemKind) {
                    case Item_AssistTrophy:
                    case Item_PokeBall:
                        if (r < 0.25f) {
                            stick->m_x = stat->get_lr_tgt(&m_target);
                        } else if (r < 0.7f) {
                            stick->m_y = -1.0f;
                        } else {
                            stick->m_y = 1.0f;
                        }
                        break;
                    case Item_DekuNut:
                    case Item_SmartBomb:
                        if (stat->get_range(0.0f, &m_target) > 50.0f) {
                            stick->m_x = stat->get_lr_tgt(&m_target);
                        } else {
                            stick->m_y = 1.0f;
                        }
                        break;
                    default:
                        if (stat->get_range(0.0f, &m_target) > 15.0f) {
                            if (r < 0.9f) {
                                stick->m_x = stat->get_lr_tgt(&m_target);
                            } else {
                                stick->m_y = 1.0f;
                            }
                        } else {
                            float dy = target->m_center.m_y - stat->m_center.m_y;
                            if (dy > 5.0f) {
                                stick->m_y = 1.0f;
                            } else if (dy < -5.0f) {
                                stick->m_y = -1.0f;
                            } else {
                                stick->m_x = stat->get_lr_tgt(&m_target);
                            }
                        }
                        break;
                    }
                }
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else if (trait & 2) {
                if (m_stepFrame > 70 && (stat->m_unk1B4 <= 0 || (target->m_flags & 0x800000))) {
                    m_step = 10;
                    m_stepFrame = 0;
                    return 1;
                }
                if (trait & 4) {
                    stick->m_x = stat->get_lr_tgt(&m_target);
                }
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else {
                m_step = 10;
                m_stepFrame = 0;
                return 1;
            }
            if (m_stepFrame > 70) {
                change_md(1, &aiChrIdx(), 0, 0);
                return 1;
            }
        }
        break;
    }
    return 1;
}

// Mode 12: walking or jumping to the item m_unk84 and picking it up; an item with a strong body (0x31, 0x3C ...) is attacked
// first. HYPOTHESIS: the meaning follows the item kinds and the action ids.
int aiInput::md_drop_get(Vec2f* stick, ipPadButton* button) {
    aiWeapon* item;
    aiStat* stat;
    bool restart;
    u16 act;
    int q;
    Vec2f diff;
    Vec3f airVec;
    Vec3f vec;
    float t;
    float ga;

    item = aiMgr::getWeaponMgr()->getWeapon(m_unk84);
    stat = aiMgr::get_aiStat(&m_chrIdx);
    aiMgr::get_aiStat(&m_target);

    if (m_step == 0) {
        m_act->m_unk0[0] = 0.0f;
        m_step = m_step + 1;
    }

    if (m_stepFrame > 0x12C || item == 0 ||
        item->getFloorBlk() != stat->m_floor) {
        change_md(1, &aiChrIdx(), 0, 0);
        if (m_stepFrame > 0x12C) {
            m_unk88 = 0x14;
        }
        return 1;
    }

    if (stat->m_flags & 0x40) {
        change_md(0xD, &aiChrIdx(), 0, 0);
        if (m_md == 0xD) {
            m_step = 0xA;
            m_unk88 = 0;
            return 1;
        }
    }

    diff.m_x = item->m_pos.m_x - stat->m_center.m_x;
    diff.m_y = item->m_pos.m_y - stat->m_center.m_y;
    stick->m_x = 0.125f * diff.m_x;

    if (!(stat->m_flags & 1) && item->m_pos.m_y < stat->m_pos.m_y - 0.01f) {
        t = 0.6f;
        if (nw4r::math::FAbs(stick->m_x) < t) {
            t = (stick->m_x > 0.0f) ? t : -0.6f;
            stick->m_x = t;
        }
    }

    if (m_target.m_idx != m_chrIdx.m_idx) {
        switch (item->getItKind()) {
        case 0x3C:
        case 0xA:
        case 0x43:
            diff.m_x = diff.m_x - (8.0f + item->m_radius) *
                stat->get_lr_tgt(&m_target);
            stick->m_x = 0.125f * diff.m_x;
            if (nw4r::math::FAbs(stick->m_x) < 0.4f) {
                stick->m_x = 0.4f * stat->m_lr;
            }
            break;
        }
    }

    stick->m_x = clampValue(stick->m_x, -1.0f, 1.0f);
    restart = true;
    float turn = stat->m_ipBuf.getStick(0).m_x * stick->m_x;

    if (!(turn < 0.0f) && stat->m_status != 8) {
        restart = false;
    }
    if (restart) {
        m_act->m_unk0[0] = 0.0f;
    }

    m_act->m_unk0[0] += 0.125f;
    if (m_act->m_unk0[0] > 1.0f) {
        m_act->m_unk0[0] = 1.0f;
    }

    if (nw4r::math::FAbs(diff.m_x) < 40.0f) {
        stick->m_x = stick->m_x * m_act->m_unk0[0];
    }

    switch (m_step) {
    case 1:
        if (stat->m_unkA8 > 0) {
            if (!(stat->m_flags & 1) || stat->m_speed.m_y < 0.0f) {
                if (nw4r::math::FAbs(diff.m_x) < 50.0f &&
                    diff.m_y > 10.0f) {
                    stick->m_y = 1.0f;
                    m_step = m_step + 1;
                }
            }
        }
        break;
    default: {
        int n = m_step + 1;
        m_step = n;
        if (n < 9) {
            stick->m_y = 1.0f;
        } else if (n > 0xB) {
            m_step = 1;
        }
        break;
    }
    }

    switch (item->getItKind()) {
    case 0x37:
    case 0x31:
    case 0xA:
    case 0x43:
    case 0x3C: {
        float fb;
        float nrm;

        fb = 0.5f * (aiParam::get_width(&m_chrIdx) +
                      0.5f * aiParam::get_height(&m_chrIdx));
        fb += 0.8f * item->m_radius;
        ga = diff.m_x * diff.m_x + diff.m_y * diff.m_y;
        if ((float)(double)nw4r::math::FAbs(ga) <= 1.1754944e-38f) {
            nrm = 0.0f;
        } else {
            nrm = ga * rsqrtf(ga);
        }

        if (nrm - fb < 10.0f) {
            act = 0;
            if (!(stat->m_flags & 1)) {
                switch (item->getItKind()) {
                case 0x31:
                    if (randf() < 0.3f) {
                        act = m_act->get_c_req_id(0x6015, 0, 0, 0);
                    }
                    break;
                case 0x3C:
                case 0xA:
                case 0x43:
                    if (randf() < 0.3f) {
                        diff.m_x = diff.m_x + 2.0f *
                            stat->get_lr_tgt(&m_target);
                        if (m_par.m_rank < 0x2D) {
                            act = m_act->get_c_req_id(0x6011, 0, 0, 0);
                        } else if (diff.m_x *
                                   stat->get_lr_tgt(&m_target) > 0.0f) {
                            float ua = m_par.m_rankRate;
                            stat->get_tgt_vector(0.5f * ua, &airVec, &m_target);
                            if (airVec.m_y > 20.0f &&
                                nw4r::math::FAbs(airVec.m_x / airVec.m_y) < 0.8f) {
                                act = m_act->get_c_req_id(0x6015, 0, 0, 0);
                            } else {
                                act = m_act->get_c_req_id(0x6014, 0, 0, 0);
                            }
                        }
                    }
                    break;
                default:
                    act = m_act->get_c_req_id(0x6011, 0, 0, 0);
                    switch (act) {
                    case 0x603C:
                    case 0:
                        act = m_act->get_c_req_id(0x6014, 0, 0, 0);
                        if (act == 0) {
                            act = 0x6031;
                        }
                        break;
                    }
                    break;
                }
            } else {
                switch (item->getItKind()) {
                case 0x3C:
                case 0xA:
                case 0x43:
                    diff.m_x = diff.m_x + 2.0f *
                        stat->get_lr_tgt(&m_target);
                    if (diff.m_x * stat->get_lr_tgt(&m_target) > 0.0f) {
                        float ua = m_par.m_rankRate;
                        stat->get_tgt_vector(0.5f * ua, &vec, &m_target);
                        diff.m_x = item->m_pos.m_x - stat->m_center.m_x;
                        diff.m_x = diff.m_x * stat->m_lr;
                        if (diff.m_y > 6.0f) {
                            if (vec.m_y > 20.0f &&
                                nw4r::math::FAbs(vec.m_x / vec.m_y) < 0.8f) {
                                act = 0x6024;
                            }
                        } else if (diff.m_y < -6.0f) {
                            if (vec.m_y < -20.0f &&
                                nw4r::math::FAbs(vec.m_x / vec.m_y) < 0.8f) {
                                act = 0x6025;
                            }
                        } else if (nw4r::math::FAbs(vec.m_y) < 30.0f) {
                            if (diff.m_x > 6.0f) {
                                act = 0x6022;
                            } else if (diff.m_x < -6.0f) {
                                act = 0x6023;
                            }
                        }
                        act = m_act->get_c_req_id(act, 0, 0, 0);
                    }
                    break;
                default: {
                    u16 k;
                    diff.m_x = diff.m_x * stat->m_lr;
                    if (diff.m_y > 6.0f) {
                        k = 0x6024;
                    } else if (diff.m_y < -6.0f) {
                        k = 0x6025;
                    } else if (diff.m_x > 4.0f) {
                        k = 0x6022;
                    } else if (diff.m_x < -5.0f) {
                        k = 0x6023;
                    } else {
                        k = 0x6021;
                    }
                    act = m_act->get_c_req_id(k, 0, 0, 0);
                    if (act == 0) {
                        act = 0x6041;
                    }
                    break;
                }
                }
            }

            if (act != 0) {
                        change_md(0x65, &aiChrIdx(), act, 0);
                m_unk88 = 5;
            }
        }
        break;
    }
    default:
        if (stat->chk_stat_gr_free() != 0 || stat->chk_stat_air_free() != 0) {
            q = item->getItKind();
            if (q == -1) {
                float gn;
                float gb;
                gb = 0.5f * (aiParam::get_width(&m_chrIdx) +
                              0.5f * aiParam::get_height(&m_chrIdx));
                gb += 0.8f * item->m_radius;
                if (!(m_stepFrame & 3)) {
                    ga = diff.m_x * diff.m_x + diff.m_y * diff.m_y;
                    if ((float)(double)nw4r::math::FAbs(ga) <= 1.1754944e-38f) {
                        gn = 0.0f;
                    } else {
                        gn = ga * rsqrtf(ga);
                    }
                    if (gn - gb < 4.0f) {
                        q = 0;
                    }
                }
            } else {
                if (stat->m_unk1A8 != item->getItKind()) {
                    q = -1;
                }
            }

            if (q != -1) {
                button->m_mask = soController::getButtonMask(
                    (soController::PadButton)0);
                m_unk88 = 5;
            }
        }
        break;
    }

    return 1;
}


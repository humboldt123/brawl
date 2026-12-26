// MATCH-ONLY: the paired-single distances keep the inputs and results in separate registers.
#define MT_VEC3F_SUB_FRESH_REGS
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
    s8 target[16];
    target[0] = -1;
    m_act->act_change(0, target, 0, 0);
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
    float areaLeft = 30.0f + g_aiMgr->m_areaLeft;
    float areaRight = g_aiMgr->m_areaRight - 30.0f;
    pos.m_x = stat->m_pos.m_x + stat->m_speed.m_x * frames;
    AiClBlock* floor = stat->m_floor;
    float left = margin + nw4r::math::FSelect(floor->m_edgeL.m_x - areaLeft, floor->m_edgeL.m_x, areaLeft);
    float right = nw4r::math::FSelect(floor->m_edgeR.m_x - areaRight, areaRight, floor->m_edgeR.m_x) - margin;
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
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* other = aiMgr::get_aiStat(&idx);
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
            if (!mgr->chk_goto_blk(self->m_floor, other->m_floor, self->m_team, self->m_pos.m_x,
                                   aiParam::get_jump_length((aiJumpPar*)&m_par, self), high)) {
                continue;
            }
        }
        aiChrIdx distIdx;
        distIdx.m_idx = i;
        float dist = self->get_distance(0.0f, &distIdx);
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
        aiChrIdx targetIdx;
        targetIdx.m_idx = target;
        aiStat* other = aiMgr::get_aiStat(&targetIdx);
        if (target != m_chrIdx.m_idx) {
            u32 flags = other->m_flags;
            if ((flags & 0x8000) == 0 || (flags & 0x40000000) != 0) {
                if (other->m_unkCC != self->m_unkCC) {
                    if (distance != NULL) {
                        aiChrIdx distIdx;
                        distIdx.m_idx = target;
                        *distance = self->get_distance(0.0f, &distIdx);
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
                aiChrIdx none;
                m_act->act_change(0x2050, &none, 0, 0);
            }
            m_unk75 = 0;
        }
    } else {
        m_unk75 = 0;
    }
    if (m_act->m_id == 0) {
        aiChrIdx none;
        m_act->act_change(m_par.select_action(0, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A), &none, 0, 0);
        // A new 0x2040 action far from the floor and above the bottom of the area becomes 0x2010.
        if (m_act->m_id == 0x2040 && stat->get_range_floor(stat->m_lr, &stat->m_pos) < -80.0f &&
            stat->m_pos.m_y > 30.0f + g_aiMgr->m_areaBottom) {
            aiChrIdx none;
            m_act->act_change(0x2010, &none, 0, 0);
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
            aiChrIdx none;
            change_md(1, &none, 0, 0);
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
                aiChrIdx none;
                change_md(1, &none, 0, 0);
            } else {
                aiChrIdx none;
                change_md(6, &none, 0, 0);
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
        aiChrIdx none;
        change_md(1, &none, 0, 0);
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
                aiChrIdx none;
                change_md(0x65, &none, 0x54, 0);
                return 1;
            }
        }
        aiChrIdx none;
        change_md(1, &none, 0, 0);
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
        aiChrIdx none;
        m_act->act_change(0x1120, &none, 0, 0);
    }
    return 1;
}

// Swimming (situation 12). Step 0 picks the way out: from the deep water or a dive/rise/drown status head for the return
// goal (step 1), otherwise swim up where the CPU is (step 2). Step 1 steers to the goal and moves on to step 2 once nothing
// is above the head; each step gives up after a while. Leaving the water goes to mode 7 over ground, 3 otherwise.
// HYPOTHESIS: the meaning of aiStat::m_unkC0 == 2 and of the modes 3 and 7.
int aiInput::md_swim(Vec2f* stick, ipPadButton* button) {
    aiChrIdx* target;
    aiStat* stat = aiMgr::get_aiStat(&m_chrIdx);
    if (stat->m_situation != 12) {
        aiChrIdx none;
        target = &none;
        change_md(stat->chk_over_ground() ? 7 : 3, target, 0, 0);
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
            m_act->set_goal_inf(stat->m_floor, NULL, goal.m_x, goal.m_y);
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
        aiChrIdx none;
        change_md(1, &none, 0, 0);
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
            aiChrIdx targetIdx;
            targetIdx.m_idx = target;
            if (stat->m_lr * stat->get_lr_tgt(&targetIdx) > 0.0f && !stat->m_ipBuf.getButton(0)) {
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
            aiChrIdx idx;
            idx.m_idx = i;
            aiStat* other = aiMgr::get_aiStat(&idx);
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
            aiChrIdx none;
            change_md(1, &none, 0, 0);
            return 1;
        }
        if (rank > 45 && (g_aiMgr->m_enemyMgr->getEnemyNear(&stat->m_center, NULL) != NULL ||
                          aiMgr::getWeaponMgr()->m_hasPickupItem)) {
            aiChrIdx none;
            change_md(1, &none, 0, 0);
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
        aiChrIdx none;
        change_md(5, &none, 0, 0);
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
            aiChrIdx none;
            change_md(1, &none, 0, 0);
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
            aiChrIdx none;
            change_md(1, &none, 0, 0);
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
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* chr = aiMgr::get_aiStat(&idx);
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
                aiChrIdx none;
                none.m_idx = -1;
                change_md(5, &none, 0, 0);
                m_flags |= 2;
                m_unk65 = 1.0 + 1.5 * randf();
                m_unk5C = 70;
                if (stat->m_chrKind == 0x2E && bestDist < 1600.0f) {
                    aiChrIdx idx;
                    idx.m_idx = best;
                    if (aiMgr::get_aiStat(&idx)->m_flags & 0x80) {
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
                aiWeaponMgr* weaponMgr = g_aiMgr->m_weaponMgr;
                if (weaponMgr->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), 0x18) > 0) {
                    aiWeapon* c4 = weaponMgr->enum_searched();
                    float size = aiHalfSize(&m_chrIdx);
                    diff.m_x = c4->m_pos.m_x - stat->m_center.m_x;
                    diff.m_y = c4->m_pos.m_y - stat->m_center.m_y;
                    float range = 32.0f + (c4->m_radius + size);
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
                            diff.m_x = c4->m_pos.m_x - chr->m_center.m_x;
                            diff.m_y = c4->m_pos.m_y - chr->m_center.m_y;
                            float range = 5.0f + (c4->m_radius + size);
                            if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < range * range) {
                                s8 rank = m_par.m_rank;
                                if (100.0f * randf() <= rank) {
                                    stick->m_y = -1.0f;
                                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                                    rank = m_par.m_rank;
                                    m_unk70 = 30.0f + 30.0f * randf() + 0.5f * (100 - rank);
                                    aiChrIdx none;
                                    none.m_idx = -1;
                                    change_md(0, &none, 0, 0);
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
        s8 rank = m_par.m_rank;
        m_unk70 = 10.0f + 30.0f * randf() + 0.5f * (100 - rank);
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
                aiChrIdx none;
                none.m_idx = -1;
                change_md(5, &none, 0, 0);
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
        aiChrIdx none;
        none.m_idx = -1;
        change_md(0xF, &none, 0, 0);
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
            aiChrIdx idx;
            idx.m_idx = i;
            aiStat* chr = aiMgr::get_aiStat(&idx);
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
            aiChrIdx none;
            none.m_idx = -1;
            change_md(0xF, &none, 0, 0);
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
                float dist = __fabsf(0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) - stat->m_pos.m_x);
                dist -= aiParam::get_width(&m_chrIdx);
                if (g_aiMgr->get_center_block(stat->m_team) != stat->m_floor || dist > 30.0f) {
                    if (m_md != 0x16) {
                        aiChrIdx none;
                        none.m_idx = -1;
                        change_md(0x16, &none, 0, 0);
                    }
                    m_finalWait = 10.0f + 10.0f * randf();
                    break;
                }
            }
        }
        if ((stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_situation == 3) &&
            (!checkSelf || stat->chk_over_ground()) && (!checkTarget || target->chk_over_ground()) && stat->get_distance(0.0f, &m_target) < 30.0f) {
            aiChrIdx none;
            none.m_idx = -1;
            change_md(0xF, &none, 0, 0);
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
                pos.m_x = leadX + target->m_center.m_x;
                pos.m_y = leadY + target->m_center.m_y;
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
                aiChrIdx none;
                none.m_idx = -1;
                change_md(0xF, &none, 0, 0);
            }
        }
        break;
    default:
        if (m_md != 6 && (stat->chk_stat_gr_free() || stat->chk_stat_air_free() || stat->m_situation == 3) &&
            (!checkSelf || stat->chk_over_ground()) && (!checkTarget || target->chk_over_ground())) {
            aiChrIdx none;
            none.m_idx = -1;
            change_md(0xF, &none, 0, 0);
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
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(0, &none, 0, 0);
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
                aiChrIdx none;
                none.m_idx = -1;
                m_act->act_change(0x603B, &none, 0, 0);
                return 1;
            }
            if (stat->chk_stat_air_free()) {
                aiChrIdx none;
                none.m_idx = -1;
                m_act->act_change(0x6049, &none, 0, 0);
                return 1;
            }
        }
        // fall through
    default: {
        aiStat* target = aiMgr::get_aiStat(&m_target);
        if (target == NULL || ((target->m_flags & 0x8000) && !(target->m_flags & 0x40000000))) {
            m_unk111 = 0;
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(0, &none, 0, 0);
        }
        // BYTES: m_act->m_id is tested twice (the original has two identical beq in a row).
        if (m_child != NULL && m_act->m_id != 0 && m_act->m_id != 0 &&
            m_target.m_idx == (s8)(m_chrIdx.m_idx + 7))
        {
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(0, &none, 0, 0);
        }
        if (m_act->m_id == 0) {
            if (m_child != NULL) {
                aiChrIdx partner(m_chrIdx.m_idx + 7);
                aiStat* partnerStat = aiMgr::get_aiStat(&partner);
                if (!(partnerStat->m_flags & 0x8000)) {
                    aiSystemPar* systemPar = (aiSystemPar*)aiMgr::getAiSystemPar();
                    Vec3f diff = partnerStat->m_pos - stat->m_pos;
                    float follow = systemPar->m_followDist * stat->m_scale.m_x;
                    float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
                    if (dist > 10.0f + follow && randf() < 0.9f) {
                        m_target = partner;
                        if (partnerStat->m_floor != stat->m_floor) {
                            aiChrIdx none;
                            none.m_idx = -1;
                            change_md(6, &none, 0, 0);
                        } else {
                            aiChrIdx none;
                            none.m_idx = -1;
                            m_act->act_change(0x33, &none, 0, 0);
                        }
                        return 1;
                    }
                }
            }
            m_target.m_idx = get_near_target(NULL, 0);
            if (m_target.m_idx == m_chrIdx.m_idx) {
                aiChrIdx none;
                none.m_idx = -1;
                change_md(0x14, &none, 0, 0);
                return 1;
            }
            u32 act = m_par.select_action(2, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A);
            switch (m_cpuType) {
            case 5:
                if (act == 0x3010) {
                    // BYTES: the original loads the chance before calling randf.
                    float chance = m_par.m_workF14[9];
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
                                    aiChrIdx none;
                                    none.m_idx = -1;
                                    change_md(6, &none, 0, 0);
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
                                    aiChrIdx none;
                                    none.m_idx = -1;
                                    m_act->act_change(0x72, &none, 0, 0);
                                    return 1;
                                }
                                if (r < 0.3f) {
                                    aiChrIdx none;
                                    none.m_idx = -1;
                                    m_act->act_change(0x71, &none, 0, 0);
                                    return 1;
                                }
                            }
                        }
                    }
                }
                break;
            }
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(act, &none, 0, 0);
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
        aiChrIdx none;
        none.m_idx = -1;
        m_act->act_change(0, &none, 0, 0);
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
                aiSystemPar* systemPar = (aiSystemPar*)aiMgr::getAiSystemPar();
                Vec3f diff = partnerStat->m_pos - stat->m_pos;
                float follow = systemPar->m_followDist * stat->m_scale.m_x;
                float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
                if (dist > 10.0f + follow && randf() < 0.9f) {
                    m_target = partner;
                    if (partnerStat->m_floor != stat->m_floor) {
                        aiChrIdx none;
                        none.m_idx = -1;
                        change_md(6, &none, 0, 0);
                    } else {
                        aiChrIdx none;
                        none.m_idx = -1;
                        m_act->act_change(0x33, &none, 0, 0);
                    }
                    return 1;
                }
            }
        }
        if (m_cpuType == 0x1C && stat->m_chrKind == 0xD) {
            if (stat->chk_stat_gr_free()) {
                aiChrIdx none;
                none.m_idx = -1;
                m_act->act_change(0x603B, &none, 0, 0);
                return 1;
            }
            if (stat->chk_stat_air_free()) {
                aiChrIdx none;
                none.m_idx = -1;
                m_act->act_change(0x6049, &none, 0, 0);
                return 1;
            }
        }
        s8 rank = m_par.m_rank;
        if (!lostTarget || randf() < 0.015f * rank) {
            target_check();
            lostTarget = false;
        }
        if (m_chrIdx.m_idx == m_target.m_idx) {
            // BYTES: the CPU type 8 tests here and below are switches (signed cmpwi; an if compares unsigned).
            switch (m_cpuType) {
            case 8:
                break;
            default: {
                aiChrIdx none;
                none.m_idx = -1;
                change_md(0x14, &none, 0, 0);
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
                    aiChrIdx idx;
                    idx.m_idx = i;
                    aiStat* other = aiMgr::get_aiStat(&idx);
                    if (i != m_chrIdx.m_idx && !(other->m_flags & 0x8000) && other->m_unkCC == stat->m_unkCC) {
                        aiChrIdx otherIdx;
                        otherIdx.m_idx = i;
                        float dist = stat->get_distance(0.0f, &otherIdx);
                        if (nearest > dist) {
                            nearest = dist;
                            nearestIdx = i;
                        }
                    }
                }
                if (nearestIdx >= 0 && nearest > 20.0f) {
                    m_unk43.m_idx = nearestIdx;
                    aiChrIdx none;
                    none.m_idx = -1;
                    change_md(8, &none, 0, 0);
                    return 0;
                }
                break;
            }
            }
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(0x3050, &none, 0, 0);
            return 1;
        }
        if (m_act->m_id != 0x3030) {
            target = aiMgr::get_aiStat(&m_target);
            if (target->m_floor != stat->m_floor) {
                if (__fabsf(stat->get_distance(0.0f, &m_target)) > m_par.m_workF14[1] || (stat->m_flags & 0x80) ||
                    randf() < 0.2f)
                {
                    if (!(stat->m_flags & 4) && !(stat->m_flags & 0x80) &&
                        __fabsf(stat->get_range(0.0f, &m_target)) > m_par.m_workF14[0])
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
                            aiChrIdx none;
                            none.m_idx = -1;
                            m_act->act_change(0x3030, &none, 0, 0);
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
                            aiChrIdx none;
                            none.m_idx = -1;
                            change_md(6, &none, 0, 0);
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
                            aiChrIdx none;
                            none.m_idx = -1;
                            m_act->act_change(0x72, &none, 0, 0);
                            return 1;
                        }
                        if (r < 0.3f) {
                            aiChrIdx none;
                            none.m_idx = -1;
                            m_act->act_change(0x71, &none, 0, 0);
                            return 1;
                        }
                    }
                }
            }
        }
        aiChrIdx none;
        none.m_idx = -1;
        m_act->act_change(m_par.select_action(1, &m_chrIdx, &m_target, m_unk116, m_act, m_cpuType == 0x1A), &none, 0, 0);
    }
    if (m_act->m_id == 0x10A0) {
        aiStat* self = aiMgr::get_aiStat(&m_chrIdx);
        if (aiMgr::get_aiStat(&m_target)->m_floor != self->m_floor) {
            aiChrIdx none;
            none.m_idx = -1;
            change_md(6, &none, 0, 0);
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
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* stat = aiMgr::get_aiStat(&idx);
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
            Vec3f diff = self->m_pos - Vec3f(stat->m_pos);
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
        aiChrIdx none;
        none.m_idx = -1;
        change_md(1, &none, 0, 0);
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
                        aiChrIdx idx;
                        idx.m_idx = i;
                        aiStat* other = aiMgr::get_aiStat(&idx);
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
                            rank = m_par.m_rank;
                            if (randf() < 0.009f * rank) {
                                int act = stat->m_lr * dir > 0.0f ? 0x72 : 0x71;
                                aiChrIdx none;
                                none.m_idx = -1;
                                change_md(2, &none, act, 0);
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
                    aiChrIdx none;
                    none.m_idx = -1;
                    change_md(1, &none, 0, 0);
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
                    aiChrIdx none;
                    none.m_idx = -1;
                    change_md(1, &none, 0, 0);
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
                    aiChrIdx none;
                    none.m_idx = -1;
                    change_md(1, &none, 0, 0);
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
            aiChrIdx none;
            none.m_idx = -1;
            change_md(1, &none, 0, 0);
            return 1;
        }
        if (m_act->m_id != 0x1130) {
            target_check();
            aiChrIdx none;
            none.m_idx = -1;
            m_act->act_change(0x1130, &none, 0, 0);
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
        aiChrIdx none;
        none.m_idx = -1;
        change_md(1, &none, 0, 0);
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
            goal.m_z = target->m_center.m_z;
            diff = target->m_speed * (25.0f * (rank - 0.2f));
            goal.m_x = target->m_center.m_x + diff.m_x;
            goal.m_y = target->m_center.m_y + diff.m_y;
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
            Vec3f g(goal.m_x, goal.m_y, goal.m_z);
            diff.m_x = g.m_x - stat->m_sightPos.m_x;
            diff.m_y = g.m_y - stat->m_sightPos.m_y;
            Vec2f accel;
            Vec2f maxSpeed;
            maxSpeed.m_x = maxSpeed.m_y = 0.3f + 0.7f * rank;
            if (__fabsf(diff.m_x) <= range) {
                accel.m_x = (1.0f + 2.0f * rank) / 64.0f;
                maxSpeed.m_x *= 1.0f - (0.2f + 0.8f * rank) * (1.0f - __fabsf(diff.m_x) / range);
            } else {
                m_stepFrame = 0;
                accel.m_x = (1.0f + 4.0f * rank) / 128.0f;
            }
            if (__fabsf(diff.m_y) <= range) {
                accel.m_y = (1.0f + 2.0f * rank) / 64.0f;
                maxSpeed.m_y *= 1.0f - (0.2f + 0.8f * rank) * (1.0f - __fabsf(diff.m_y) / range);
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
        aiChrIdx none;
        change_md(1, &none, 0, 0);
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
            m_act->set_goal_inf(via, target->m_floor, 0.0f, 0.0f);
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
            m_act->set_goal_inf(via, NULL, 0.0f, 0.0f);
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
                    if (!g_aiMgr->chk_goto_blk(stat->m_floor, goal, stat->m_team, stat->m_pos.m_x,
                                               stat->m_haveItemKind == Item_GoldenHammer ? 80.0f : 20.0f, 20.0f)) {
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
                aiChrIdx none;
                change_md(2, &none, 0, 0);
                return 1;
            }
            goal = weapon->getFloorBlk();
            if (goal == NULL) {
                aiChrIdx none;
                change_md(2, &none, 0, 0);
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
                if (goal->chk_danger(stat->m_team) && stat->m_unkD4 == g_aiMgr->m_unk374 && stat->m_unkD4 > g_aiMgr->m_unk378) {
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

// TODO: clean up, give variables real names
namespace jj_2037A4 {

inline float clampValue(float value, float lo, float hi) {
    float t = nw4r::math::FSelect(value - lo, value, lo);
    return nw4r::math::FSelect(t - hi, hi, t);
}

struct AiEnv { char pad[4]; };

struct AiFighterState {
    char pad0[0x50];
    s32 unk50;
    char pad54[0x0C];
    f32 unk60;
    char pad64[0x10];
    f32 unk74;
    f32 unk78;
    char pad7C[0x08];
    f32 unk84;
    char pad88[0x18];
    f32 unkA0;
    char padA4[4];
    s16 unkA8;
    char padAA[0x0A];
    s32 unkB4;
    char padB8[0x04];
    AiEnv* unkBC;
    char padC0[0x24];
    u8 unkE4[4];
    char padE8[0xC0];
    s32 unk1A8;
};

struct AiQueryEntry {
    char pad0[0x28];
    f32 unk28;
    f32 unk2C;
    char pad30[0x20];
    f32 unk50;
};

struct AiInput {
    char pad0[0x42];
    s8 fighterId;
    char pad43[0x01];
    f32* unk44;
    s32 unk48;
    char pad4C[0x04];
    s32 unk50;
    s32 unk54;
    char pad58[0x2C];
    s32 unk84;
    s16 unk88;
    char pad8A[0x0E];
    s8 unk98;
    char pad99[0x07];
    f32 unkA0;
    char padA4[0x6C];
    s8 targetId;
};

union BcRet {
    u64 ll;
    f32 f;
};

union LId {
    s8 v;
    s32 w;
};

extern "C" {
void* getWeaponMgr__5aiMgrFv(void);
AiQueryEntry* getWeapon__11aiWeaponMgrFUl(void*, s32);
AiFighterState* get_aiStat__5aiMgrFPC8aiChrIdx(s8*);
void change_md__7aiInputFiPvii(AiInput*, s32, s8*, u32, s32);
AiEnv* getFloorBlk__8aiWeaponFv(void*);
s32 getItKind__8aiWeaponFv(void*);
f32 get_lr_tgt__6aiStatFP8aiChrIdx(AiFighterState*, s8*);
void get_tgt_vector__6aiStatFfP5Vec3fP8aiChrIdx(AiFighterState*, f32*, s8*, f32);
s32 chk_stat_gr_free__6aiStatFv(AiFighterState*);
s32 chk_stat_air_free__6aiStatFv(AiFighterState*);
u16 get_c_req_id__5aiActFiiii(f32*, u16, u8*, u8*, u8*);
u64 getStick__7aiIpBufFi(void*, s32);
f32 get_height__7aiParamFP8aiChrIdx(s8*);
f32 get_width__7aiParamFP8aiChrIdx(s8*);
f32 rsqrtf__Ff(f32);
}

extern "C" s32 fn_27_2037A4(AiInput* self, f32* stick, u32* buttons) {
    AiQueryEntry* entry;
    AiFighterState* fs;
    s32 flag;
    u16 act;
    s32 q;
    f32 sp20[2];
    f32 sp34[3];
    f32 sp28[3];
    f32 t;
    f32 ga;
    LId sp10;
    LId spC;
    LId sp8;
    BcRet bc;

    entry = getWeapon__11aiWeaponMgrFUl(getWeaponMgr__5aiMgrFv(), self->unk84);
    fs = get_aiStat__5aiMgrFPC8aiChrIdx(&self->fighterId);
    get_aiStat__5aiMgrFPC8aiChrIdx(&self->targetId);

    if (self->unk50 == 0) {
        *self->unk44 = 0.0f;
        self->unk50 = self->unk50 + 1;
    }

    if (self->unk54 > 0x12C || entry == 0 ||
        getFloorBlk__8aiWeaponFv(entry) != fs->unkBC) {
        sp10.v = -1;
        change_md__7aiInputFiPvii(self, 1, &sp10.v, 0, 0);
        if (self->unk54 > 0x12C) {
            self->unk88 = 0x14;
        }
        return 1;
    }

    if (fs->unk50 & 0x40) {
        spC.v = -1;
        change_md__7aiInputFiPvii(self, 0xD, &spC.v, 0, 0);
        if (self->unk48 == 0xD) {
            self->unk50 = 0xA;
            self->unk88 = 0;
            return 1;
        }
    }

    sp20[0] = entry->unk28 - fs->unk74;
    sp20[1] = entry->unk2C - fs->unk78;
    stick[0] = 0.125f * sp20[0];

    if (!(fs->unk50 & 1) && entry->unk2C < fs->unk60 - 0.01f) {
        t = 0.6f;
        if (nw4r::math::FAbs(stick[0]) < t) {
            t = (stick[0] > 0.0f) ? t : -0.6f;
            stick[0] = t;
        }
    }

    if ((s8)self->targetId != (s8)self->fighterId) {
        switch (getItKind__8aiWeaponFv(entry)) {
        case 0x3C:
        case 0xA:
        case 0x43:
            sp20[0] = sp20[0] - (8.0f + entry->unk50) *
                get_lr_tgt__6aiStatFP8aiChrIdx(fs, &self->targetId);
            stick[0] = 0.125f * sp20[0];
            if (nw4r::math::FAbs(stick[0]) < 0.4f) {
                stick[0] = 0.4f * fs->unkA0;
            }
            break;
        }
    }

    stick[0] = clampValue(stick[0], -1.0f, 1.0f);
    flag = 1;
    bc.ll = getStick__7aiIpBufFi(fs->unkE4, 0);

    if (!(stick[0] * bc.f < 0.0f) && fs->unkB4 != 8) {
        flag = 0;
    }
    if (flag != 0) {
        *self->unk44 = 0.0f;
    }

    *self->unk44 += 0.125f;
    if (*self->unk44 > 1.0f) {
        *self->unk44 = 1.0f;
    }

    if (nw4r::math::FAbs(sp20[0]) < 40.0f) {
        stick[0] = stick[0] * *self->unk44;
    }

    switch (self->unk50) {
    case 1:
        if (fs->unkA8 > 0) {
            if (!(fs->unk50 & 1) || fs->unk84 < 0.0f) {
                if (nw4r::math::FAbs(sp20[0]) < 50.0f &&
                    sp20[1] > 10.0f) {
                    stick[1] = 1.0f;
                    self->unk50 = self->unk50 + 1;
                }
            }
        }
        break;
    default: {
        s32 n = self->unk50 + 1;
        self->unk50 = n;
        if (n < 9) {
            stick[1] = 1.0f;
        } else if (n > 0xB) {
            self->unk50 = 1;
        }
        break;
    }
    }

    switch (getItKind__8aiWeaponFv(entry)) {
    case 0x37:
    case 0x31:
    case 0xA:
    case 0x43:
    case 0x3C: {
        f32 fb;
        f32 nrm;

        fb = 0.5f * (get_width__7aiParamFP8aiChrIdx(&self->fighterId) +
                      0.5f * get_height__7aiParamFP8aiChrIdx(&self->fighterId));
        fb += 0.8f * entry->unk50;
        ga = sp20[0] * sp20[0] + sp20[1] * sp20[1];
        if ((f32)(double)nw4r::math::FAbs(ga) <= 1.1754944e-38f) {
            nrm = 0.0f;
        } else {
            nrm = ga * rsqrtf__Ff(ga);
        }

        if (nrm - fb < 10.0f) {
            act = 0;
            if (!(fs->unk50 & 1)) {
                switch (getItKind__8aiWeaponFv(entry)) {
                case 0x31:
                    if (randf() < 0.3f) {
                        act = get_c_req_id__5aiActFiiii(self->unk44, 0x6015, 0, 0, 0);
                    }
                    break;
                case 0x3C:
                case 0xA:
                case 0x43:
                    if (randf() < 0.3f) {
                        sp20[0] = sp20[0] + 2.0f *
                            get_lr_tgt__6aiStatFP8aiChrIdx(fs, &self->targetId);
                        if ((s8)self->unk98 < 0x2D) {
                            act = get_c_req_id__5aiActFiiii(self->unk44, 0x6011, 0, 0, 0);
                        } else if (sp20[0] *
                                   get_lr_tgt__6aiStatFP8aiChrIdx(fs, &self->targetId) > 0.0f) {
                            f32 ua = self->unkA0;
                            get_tgt_vector__6aiStatFfP5Vec3fP8aiChrIdx(fs, sp34, &self->targetId,
                                         0.5f * ua);
                            if (sp34[1] > 20.0f &&
                                nw4r::math::FAbs(sp34[0] / sp34[1]) < 0.8f) {
                                act = get_c_req_id__5aiActFiiii(self->unk44, 0x6015, 0, 0, 0);
                            } else {
                                act = get_c_req_id__5aiActFiiii(self->unk44, 0x6014, 0, 0, 0);
                            }
                        }
                    }
                    break;
                default:
                    act = get_c_req_id__5aiActFiiii(self->unk44, 0x6011, 0, 0, 0);
                    switch (act) {
                    case 0x603C:
                    case 0:
                        act = get_c_req_id__5aiActFiiii(self->unk44, 0x6014, 0, 0, 0);
                        if (act == 0) {
                            act = 0x6031;
                        }
                        break;
                    }
                    break;
                }
            } else {
                switch (getItKind__8aiWeaponFv(entry)) {
                case 0x3C:
                case 0xA:
                case 0x43:
                    sp20[0] = sp20[0] + 2.0f *
                        get_lr_tgt__6aiStatFP8aiChrIdx(fs, &self->targetId);
                    if (sp20[0] * get_lr_tgt__6aiStatFP8aiChrIdx(fs, &self->targetId) > 0.0f) {
                        f32 ua = self->unkA0;
                        get_tgt_vector__6aiStatFfP5Vec3fP8aiChrIdx(fs, sp28, &self->targetId,
                                     0.5f * ua);
                        sp20[0] = entry->unk28 - fs->unk74;
                        sp20[0] = sp20[0] * fs->unkA0;
                        if (sp20[1] > 6.0f) {
                            if (sp28[1] > 20.0f &&
                                nw4r::math::FAbs(sp28[0] / sp28[1]) < 0.8f) {
                                act = 0x6024;
                            }
                        } else if (sp20[1] < -6.0f) {
                            if (sp28[1] < -20.0f &&
                                nw4r::math::FAbs(sp28[0] / sp28[1]) < 0.8f) {
                                act = 0x6025;
                            }
                        } else if (nw4r::math::FAbs(sp28[1]) < 30.0f) {
                            if (sp20[0] > 6.0f) {
                                act = 0x6022;
                            } else if (sp20[0] < -6.0f) {
                                act = 0x6023;
                            }
                        }
                        act = get_c_req_id__5aiActFiiii(self->unk44, act, 0, 0, 0);
                    }
                    break;
                default: {
                    u16 k;
                    sp20[0] = sp20[0] * fs->unkA0;
                    if (sp20[1] > 6.0f) {
                        k = 0x6024;
                    } else if (sp20[1] < -6.0f) {
                        k = 0x6025;
                    } else if (sp20[0] > 4.0f) {
                        k = 0x6022;
                    } else if (sp20[0] < -5.0f) {
                        k = 0x6023;
                    } else {
                        k = 0x6021;
                    }
                    act = get_c_req_id__5aiActFiiii(self->unk44, k, 0, 0, 0);
                    if (act == 0) {
                        act = 0x6041;
                    }
                    break;
                }
                }
            }

            if (act != 0) {
                sp8.v = -1;
                change_md__7aiInputFiPvii(self, 0x65, &sp8.v, act, 0);
                self->unk88 = 5;
            }
        }
        break;
    }
    default:
        if (chk_stat_gr_free__6aiStatFv(fs) != 0 || chk_stat_air_free__6aiStatFv(fs) != 0) {
            q = getItKind__8aiWeaponFv(entry);
            if (q == -1) {
                f32 gn;
                f32 gb;
                gb = 0.5f * (get_width__7aiParamFP8aiChrIdx(&self->fighterId) +
                              0.5f * get_height__7aiParamFP8aiChrIdx(&self->fighterId));
                gb += 0.8f * entry->unk50;
                if (!(self->unk54 & 3)) {
                    ga = sp20[0] * sp20[0] + sp20[1] * sp20[1];
                    if ((f32)(double)nw4r::math::FAbs(ga) <= 1.1754944e-38f) {
                        gn = 0.0f;
                    } else {
                        gn = ga * rsqrtf__Ff(ga);
                    }
                    if (gn - gb < 4.0f) {
                        q = 0;
                    }
                }
            } else {
                if (fs->unk1A8 != getItKind__8aiWeaponFv(entry)) {
                    q = -1;
                }
            }

            if (q != -1) {
                *buttons = soController::getButtonMask(
                    (soController::PadButton)0);
                self->unk88 = 5;
            }
        }
        break;
    }

    return 1;
}
}


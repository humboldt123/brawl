// MATCH-ONLY: the distance test uses the three-register vector subtraction.
#define MT_VEC3F_SUB_COMPACT
#define MT_VEC3F_SUB_COMPACT_ASCENDING
#include <ai/ai_act.h>
#include <ai/ai_cl_block.h>
#include <ai/ai_input.h>
#include <ai/ai_mgr.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <gm/gm_lib.h>
#include <mt/mt_prng.h>
#include <math.h>
#include <so/controller/so_controller_impl.h>
#include <st_madein/st_madein.h>

extern "C" u32 lbl_27_bss_5528[2];
extern "C" u32 lbl_27_bss_5530[2];

extern "C" void fn_27_20C56C() {
    lbl_27_bss_5528[0] = 0xFF;
    lbl_27_bss_5528[1] = 0;
    lbl_27_bss_5530[0] = 0xFF;
    lbl_27_bss_5530[1] = 1;
}

// MATCH-ONLY: the module calls this initializer through the original .ctors entry.
__declspec(section ".ctors") extern void (*const fn_27_20C56C_ctor)() = fn_27_20C56C;

aiAct::aiAct(aiInput* input, aiStat* stat) {
    // BYTES: counted down; a plain loop up to 24 is unrolled in full.
    int num = 24;
    for (int i = 0; num-- != 0; i++) {
        m_unk0[i] = 0.0f;
    }
    for (int i = 0; i < 4; i++) {
        m_unkD4[i] = 0;
    }
    m_input = input;
    m_stat = stat;
    m_id = m_prevId = m_unk7A = m_nextId = 0;
    m_unk80 = 0;
    m_script = m_unk64 = NULL;
    m_unk68 = m_unk6C = NULL;
    m_unk81 = 0;
    m_reflectUse = 0;
    m_unk84 = 0.0f;
    m_unk88 = 0.0f;
    m_unk8C = 0.0f;
    m_unk90 = 0;
    m_unk91 = 0;
    m_unk92 = 0;
    m_unk93 = 0;
    m_unk94 = 0;
    m_unk98 = -1.0f;
    m_reflectDone = 0;
    m_reflectRate = 1.0f;
    m_defendAirRate = 0.0f;
    m_step = 0;
    m_stepFrame = 0;
    m_unkB0 = m_mainFunc = m_subFunc = NULL;
    m_lr = 1.0f;
    m_goalPos = m_goalEdgeL = m_goalEdgeR = Vec2f(0.0f, 0.0f);
    m_goalUnk48 = m_viaUnk48 = m_unk10C = 0;
    m_goalJointId = m_viaJointId = m_unk108 = 0;
    m_unk110 = 0.0f;
}

void aiAct::script_reload(void* script) {
    s8 target[16];
    target[0] = -1;
    act_change(0, target, 0, 0);
    m_script = script;
}

aiAct::~aiAct() { }

void aiAct::set_id(u16 id) {
    if (m_id != 0) {
        m_prevId = m_id;
    }
    m_id = id;
    m_input->swingChkReset(0);
}

void aiAct::set_goal_inf(float x, float y, AiClBlock* goal, AiClBlock* via) {
    m_goalPos.m_x = x;
    m_goalPos.m_y = y;
    if (goal != NULL) {
        m_goalEdgeL = goal->m_edgeL;
        m_goalEdgeR = goal->m_edgeR;
        if (goal->m_joint == NULL) {
            m_goalJointId = 0;
            m_goalUnk48 = 0;
        } else {
            m_goalUnk48 = goal->m_unk48;
            m_goalJointId = goal->m_joint->m_id;
        }
    } else {
        m_goalJointId = 0;
    }
    if (via != NULL) {
        if (via->m_joint == NULL) {
            m_viaJointId = 0;
            m_viaUnk48 = 0;
        } else {
            m_viaUnk48 = via->m_unk48;
            m_viaJointId = via->m_joint->m_id;
        }
    } else {
        m_viaJointId = 0;
    }
}

void aiAct::act_change(int id, void* target, int nextId, int unk2) {
    // MATCH-ONLY: MWCC pools literals in first-use order. Reserve the original offsets for constants
    // from the missing routine before this one, including the conversion bias.
    (void)(0.5f, 1.1754944e-38f, 0.0001f, 0.2f, 0.4f, 0.01f, 4503601774854144.0);
    if (m_id == static_cast<u32>(id)) {
        if (!aiChrIdx::IsValid(static_cast<aiChrIdx*>(target)) || m_input->m_target.m_idx == static_cast<aiChrIdx*>(target)->m_idx) {
            return;
        }
    }
    switch (id) {
    case 0x21:
    case 0x31: {
        float range = m_input->m_par.m_workF14[0];
        aiStat* stat = m_stat;
        if (stat->get_range_floor(-stat->get_lr_tgt(&m_input->m_target), &stat->m_pos) < range) {
            if (m_stat->chkEnableAway(reinterpret_cast<aiJumpPar*>(&m_input->m_par)) == true) {
                aiChrIdx none;
                m_input->change_md(5, &none, 0, 0);
                return;
            }
            if (randf() < 0.7f) {
                id = 0x80;
            } else {
                id = 0x71;
            }
        }
        break;
    }
    case 0x72: {
        float range = m_input->m_par.m_workF14[1];
        if (m_stat->get_range_floor(-m_stat->m_lr, &m_stat->m_pos) < 0.5f * range) {
            range = m_input->m_par.m_workF14[1];
            if (m_stat->get_range(0.0f, &m_input->m_target) < 0.5f * range && randf() < 0.8f) {
                id = 0x71;
            }
        }
        break;
    }
    case 0x2040:
        if (m_input->m_par.enum_act_list_id(0x15, 0) == 0) {
            id = 0x2010;
        }
        break;
    }
    if (static_cast<u16>(id) != 0) {
        id = get_c_req_id(static_cast<u16>(id), reinterpret_cast<int>(&m_unk92), reinterpret_cast<int>(&m_unk93), 0);
        switch (m_stat->m_chrKind) {
        case 0x2E:
            if (m_stat->chk_chr_stat(0x20, -1)) {
                if (randf() < 0.9f) {
                    id = 0x3020;
                } else {
                    id = 0x3010;
                }
            } else if (m_stat->chk_chr_stat(2, -1)) {
                switch (id & 0x7FF0) {
                case 0x70: {
                    aiWeaponMgr* weaponMgr = g_aiMgr->m_weaponMgr;
                    if (weaponMgr->search1(aiChrIdx::GetPlayerNo(&m_input->m_chrIdx), 0x16) > 0) {
                        aiWeapon* weapon = weaponMgr->enum_searched();
                        if (weapon != NULL) {
                            float dist = m_stat->m_lr * (weapon->m_pos.m_x - m_stat->m_pos.m_x);
                            if (static_cast<u16>(id) == 0x71) {
                                if (dist < 40.0f && dist > 20.0f) {
                                    id = 0x72;
                                }
                            } else if (dist > -40.0f && dist < -20.0f) {
                                id = 0x71;
                            }
                        }
                    }
                    break;
                }
                }
            }
            break;
        }
        if (static_cast<u16>(id) == 0) {
            if (m_input->m_unk111) {
                m_input->change_md(m_input->m_md, &m_input->m_target, 0, 0);
            } else {
                aiChrIdx none;
                m_input->change_md(m_input->m_md, &none, 0, 0);
            }
            return;
        }
    }
    set_id(id);
    if (static_cast<u16>(id) != 0 && aiChrIdx::IsValid(static_cast<aiChrIdx*>(target))) {
        m_input->m_target = *static_cast<aiChrIdx*>(target);
    }
    m_nextId = nextId;
    m_unk7A = 0;
    m_unk80 = unk2;
    m_unk64 = NULL;
    m_step = 0;
    m_stepFrame = 0;
    m_goalJointId = 0;
    m_viaJointId = 0;
    m_unk110 = randf();
    m_unk90 = 0;
    m_unk91 = 0;
    m_reflectUse = 0;
    m_unk94 = 180;
    m_unk98 = -1.0f;
    m_unkB0 = m_mainFunc = m_subFunc = NULL;
    if (m_id == 0) {
        return;
    }
    if (m_stat->m_chrKind == 0xE && m_id == 0x6039) {
        m_mainFunc = &aiAct::act_c_g_blow_f_sheik;
        return;
    }
    tag_AI_SCRIPT* script =
        static_cast<tag_AI_SCRIPT_PACK*>(m_script)->get_script(static_cast<tag_AI_SCRIPT_PACK*>(g_aiMgr->m_unk134), m_id);
    if (script != NULL && script->m_numParams <= 24) {
        m_unk64 = script;
        m_unk68 = m_unk6C = reinterpret_cast<char*>(script) + script->m_cmdOffset;
        if (script->m_numParams != 0) {
            gfMemFill(reinterpret_cast<unsigned char*>(m_unk0), 0, script->m_numParams * sizeof(float));
        }
    }
    switch (m_id) {
    case 0x10A0:
        m_subFunc = &aiAct::act_a_meteo_aft;
        break;
    }
    switch (m_stat->m_chrKind) {
    case 0:
    case 2:
    case 7:
    case 0xF:
    case 0x10:
    case 0x29:
        switch (m_id) {
        case 0x2010:
        case 0x2040:
            m_subFunc = &aiAct::act_r_jump_aft_shot;
            break;
        }
        break;
    }
    if (m_unk64 == NULL) {
        switch (m_id & 0x7FF0) {
        case 0x10:
            act_m_wait_init();
            m_mainFunc = &aiAct::act_m_wait;
            break;
        case 0x90:
            m_mainFunc = &aiAct::act_m_stroll;
            break;
        case 0x10F0:
            m_subFunc = &aiAct::act_a_meteo_aft;
            m_mainFunc = &aiAct::act_a_ambush;
            break;
        case 0x1100:
            m_mainFunc = &aiAct::act_a_goro;
            break;
        case 0x1150:
            m_mainFunc = &aiAct::act_a_brk_wall;
            break;
        case 0x3010:
        case 0x3030:
        case 0x3040:
        case 0x3050:
        case 0x3080:
        case 0x30E0:
            act_d_wait_init();
            m_mainFunc = &aiAct::fn_27_220284;
            break;
        case 0x3060:
            m_mainFunc = &aiAct::act_d_air_sway;
            break;
        case 0x2050:
            m_mainFunc = &aiAct::fn_27_2158D4;
            break;
        case 0x2060:
            m_mainFunc = &aiAct::act_r_dfjump;
            break;
        default:
            set_id(0);
            break;
        }
    }
}

// Whether the segment from -> to crosses a collision of the kinds 0x1C. HYPOTHESIS: 0x1C = walls and ceilings.
static inline bool aiChkCrossWall(float x1, float y1, float x2, float y2) {
    Vec2f to(x2, y2);
    Vec2f from(x1, y1);
    return g_aiMgr->chk_cl_cross(&from, &to, 0x1C, NULL, NULL);
}

void aiAct::get_return_goal(float* x, float* y, int unk) {
    // MATCH-ONLY: MWCC pools literals in first-use order. Reserve the original offsets for constants
    // from missing or out-of-order AI routines, including the signed and unsigned conversion biases.
    (void)(0.75f, 8.0f);
    (void)(5.0f, 30.0f, 10.0f, 1.2f, 0.6f, 70.0f, 80.0f, 90.0f);
    (void)(0.02f, 50.0f, 150.0f, 0.005f, 0.1f, 0.006f, 100.0f, 120.0f);
    (void)(15.0f, 24.0f, -0.1f, -24.0f, 60.0f, 110.0f, 0.3f, 0.05f);
    (void)(0.15f, 4503599627370496.0);

    AiClBlock* floor = m_stat->m_floor;
    Vec3f pos = m_stat->m_pos;
    Vec2f edgeL = floor->m_edgeL;
    Vec2f edgeR = floor->m_edgeR;
    if (unk == 0 && !m_stat->chk_over_ground()) {
        float nearX;
        float nearY;
        float lr;
        if (pos.m_x > 0.5f * (edgeL.m_x + edgeR.m_x)) {
            nearX = edgeR.m_x;
            nearY = edgeR.m_y;
            lr = 1.0f;
        } else {
            nearX = edgeL.m_x;
            nearY = edgeL.m_y;
            lr = -1.0f;
        }
        if (pos.m_y < nearY && lr * (pos.m_x - (nearX + 20.0f * lr)) < 0.0f &&
            (pos.m_y < nearY - 20.0f || lr * (pos.m_x - nearX) < 0.0f))
        {
            float distL = __fabsf(pos.m_x - edgeL.m_x);
            float distR = __fabsf(pos.m_x - edgeR.m_x);
            if (distL < distR) {
                *x = edgeL.m_x - 20.0f;
                *y = edgeL.m_y - 1.0f;
            } else {
                *x = 20.0f + edgeR.m_x;
                *y = edgeR.m_y - 1.0f;
            }
            if (__fabsf(edgeL.m_x - edgeR.m_x) <= 50.0f) {
                if (aiChkCrossWall(pos.m_x, pos.m_y, *x, pos.m_y) ||
                    aiChkCrossWall(*x, pos.m_y, *x, *y))
                {
                    float goalX;
                    float goalY;
                    if (distL < distR) {
                        goalX = 10.0f + edgeR.m_x;
                        goalY = edgeR.m_y - 1.0f;
                    } else {
                        goalX = edgeL.m_x - 10.0f;
                        goalY = edgeL.m_y - 1.0f;
                    }
                    if (!aiChkCrossWall(pos.m_x, pos.m_y, goalX, pos.m_y) &&
                        !aiChkCrossWall(goalX, pos.m_y, goalX, goalY))
                    {
                        *x = goalX;
                        *y = goalY;
                    }
                }
            }
            return;
        }
        if ((pos.m_x < edgeL.m_x && pos.m_y < 15.0f + edgeL.m_y) ||
            (pos.m_x > edgeR.m_x && pos.m_y < 15.0f + edgeR.m_y))
        {
            float distL = __fabsf(pos.m_x - edgeL.m_x);
            float distR = __fabsf(pos.m_x - edgeR.m_x);
            if (distL < distR) {
                *x = 1.0f + edgeL.m_x;
                *y = edgeL.m_y;
            } else {
                *x = edgeR.m_x - 1.0f;
                *y = edgeR.m_y;
            }
            return;
        }
    }
    float rate = 0.3f + 0.4f * m_unk110;
    float rest = 1.0f - rate;
    *x = edgeL.m_x * rate + edgeR.m_x * rest;
    *y = edgeL.m_y * rate + edgeR.m_y * rest;
}

void aiAct::get_safe_fall(float* x, float* y) {
    if (m_stat->m_unkC0 == 1 && (m_stat->m_floor->m_flags & 0x10000)) {
        if (m_stat->m_speed.m_x > 0.0f) {
            *x = 30.0f + m_stat->m_floor->m_edgeR.m_x;
            *y = 15.0f + m_stat->m_floor->m_edgeR.m_y;
        } else {
            *x = m_stat->m_floor->m_edgeL.m_x - 30.0f;
            *y = 15.0f + m_stat->m_floor->m_edgeL.m_y;
        }
        return;
    }
    AiClBlock* floor = g_aiMgr->get_safe_floor(m_input, m_stat);
    aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
    float rate = 0.2f + 0.15f * randf();
    if (floor == NULL) {
        floor = m_stat->m_floor;
    }
    float center = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x);
    float targetX = target->m_pos.m_x + 15.0f * target->m_speed.m_x;
    if (targetX > 30.0f + center) {
        *x = -1.0f;
    } else if (targetX < center - 30.0f) {
        *x = 1.0f;
    } else {
        *x = randf() - 0.5f;
    }
    if (*x < 0.0f) {
        *x = floor->m_edgeR.m_x - floor->m_edgeL.m_x;
        *y = floor->m_edgeR.m_y - floor->m_edgeL.m_y;
        *x *= rate;
        *y *= rate;
        *x += floor->m_edgeL.m_x;
        *y += floor->m_edgeL.m_y;
    } else {
        *x = floor->m_edgeL.m_x - floor->m_edgeR.m_x;
        *y = floor->m_edgeL.m_y - floor->m_edgeR.m_y;
        *x *= rate;
        *y *= rate;
        *x += floor->m_edgeR.m_x;
        *y += floor->m_edgeR.m_y;
    }
}

u32 aiAct::chkUseReflector(aiWeapon* weapon) {
    if (m_reflectUse == 0) {
        float rate = m_reflectRate * ((m_stat->m_flags & 1) ? 0.005f : 0.01f);
        switch (m_stat->m_chrKind) {
            case 12: {
                s8 rank = m_input->m_par.m_rank;
                if (randf() < 0.3f * rate * rank) {
                    m_reflectUse |= 0x40;
                }
                break;
            }
            default:
                if ((weapon->m_flags & 0x20) && weapon->m_speed > 0.05f) {
                    s8 rank = m_input->m_par.m_rank;
                    if (randf() < 0.98f * rate * rank) {
                        switch (m_stat->m_chrKind) {
                            case 23:
                                m_reflectUse |= 0x60;
                                break;
                            case 10:
                            case 26:
                                if (m_stat->m_flags & 1) {
                                    break;
                                }
                            case 0:
                            case 6:
                            case 13:
                            case 19:
                            case 44:
                                m_reflectUse |= 0x20;
                                break;
                        }
                    }
                }
                if (weapon->m_flags & 0x40) {
                    s8 rank = m_input->m_par.m_rank;
                    if (randf() < 0.98f * rate * rank) {
                        switch (m_stat->m_chrKind) {
                            case 10:
                            case 26:
                                m_reflectUse |= 0x40;
                                break;
                            case 18:
                                if (!m_stat->chk_chr_stat(1, -1)) {
                                    m_reflectUse |= 0x40;
                                }
                                break;
                        }
                    }
                }
                break;
        }
        if (m_reflectUse == 0) {
            m_reflectDone = 180;
            m_reflectRate *= 0.85f;
        }
        m_reflectUse |= 1;
    }
    return m_reflectUse & 0x60;
}

void aiAct::setReflectDone() {
    m_reflectDone = 180;
    m_reflectRate *= 0.85f;
}

void aiAct::addDefendAirRate(float amount) {
    m_defendAirRate = m_defendAirRate + amount;
}

// Turns off the air attacks of the action list `kind` that would miss: for each one the CPU and the target are moved on
// to the frame at which it hits (sooner for a low rank), and the target has to be in its range then. An id that is the
// list's own attack is left alone. HYPOTHESIS: the attack data's meaning (tag_AI_ATK_DATA) and "air attacks".
extern "C" void fn_27_212C54(aiAct* act, int kind) {
    // MATCH-ONLY: the missing routines precede this one in the original literal pool.
    (void)(-0.9f, -0.95f, 4.0f, 0.0625f);
    (void)(-0.5f, -0.8f, -0.2f, 0.008333334f, 0.008f, -0.4f, -0.3f, -0.7f);
    (void)(1.8f, 1.4f, 0.01, -0.6f, -10.0f, -12.0f, -30.0f, 2.0f);
    (void)(-2.0f, -0.99f, 180.0f, 0.0033333334f, -0.03125f, 1.5f, 35.0f, -0.0625f);
    tag_AI_ATK_DATA_HED* hed = reinterpret_cast<tag_AI_ATK_DATA_HED*>(act->m_input->m_par.m_atkData);
    if (hed == NULL) {
        return;
    }
    switch (kind) {
    case 0x6021:
    case 0x6022:
    case 0x6023:
    case 0x6024:
    case 0x6025:
    case 0x6027:
    case 0x6028:
    case 0x6029:
        break;
    default:
        return;
    }
    int n = 0;
    aiStat* target = aiMgr::get_aiStat(&act->m_input->m_target);
    float width = 2.0f + aiParam::get_width(&act->m_input->m_target);
    float height = 2.0f + 0.5f * aiParam::get_height(&act->m_input->m_target);
    int list = kind - 0x6016;
    for (;; n++) {
        u16 id = act->m_input->m_par.enum_act_list_id(list, n);
        tag_AI_ATK_DATA* data = NULL;
        if (id == 0) {
            return;
        }
        switch (kind) {
        case 0x6021:
            if (id == 0x6041) {
                id = 0;
            }
            break;
        case 0x6022:
            if (id == 0x6042) {
                id = 0;
            }
            break;
        case 0x6023:
            if (id == 0x6043) {
                id = 0;
            }
            break;
        case 0x6024:
            if (id == 0x6044) {
                id = 0;
            }
            break;
        case 0x6025:
            if (id == 0x6045) {
                id = 0;
            }
            break;
        }
        switch (id) {
        case 0x6041:
            data = hed->searchAtkData(0x62);
            break;
        case 0x6042:
            data = hed->searchAtkData(0x63);
            break;
        case 0x6043:
            data = hed->searchAtkData(0x64);
            break;
        case 0x6044:
            data = hed->searchAtkData(0x65);
            break;
        case 0x6045:
            data = hed->searchAtkData(0x66);
            break;
        }
        if (data == NULL) {
            continue;
        }
        float frames = data->m_firstFrame * (0.01f * act->m_input->m_par.m_rank);
        Vec2f min;
        Vec2f max;
        Vec2f self;
        Vec2f other;
        self.m_x = act->m_stat->m_pos.m_x + act->m_stat->m_speed.m_x * frames;
        self.m_y = act->m_stat->m_pos.m_y + act->m_stat->m_speed.m_y * frames;
        other.m_x = target->m_center.m_x + target->m_speed.m_x * frames;
        other.m_y = target->m_center.m_y + target->m_speed.m_y * frames;
        for (int i = 1; i < static_cast<int>(frames); i++) {
            self.m_x += act->m_stat->m_accel.m_x * i;
            self.m_y += act->m_stat->m_accel.m_y * i;
            other.m_x += target->m_accel.m_x * i;
            other.m_y += target->m_accel.m_y * i;
        }
        min.m_x = self.m_x + data->m_nearX * act->m_stat->m_lr;
        max.m_x = self.m_x + data->m_unkC * act->m_stat->m_lr;
        min.m_y = self.m_y + data->m_bottomY;
        max.m_y = self.m_y + data->m_topY;
        if (min.m_x > max.m_x) {
            float x = min.m_x;
            min.m_x = max.m_x;
            max.m_x = x;
        }
        if (min.m_y > max.m_y) {
            float y = min.m_y;
            min.m_y = max.m_y;
            max.m_y = y;
        }
        min.m_x -= width;
        min.m_y -= height;
        max.m_x += width;
        // HYPOTHESIS: a slip of the original: the height goes to the right edge again instead of to the top edge.
        max.m_x += height;
        if (other.m_x < min.m_x || other.m_x > max.m_x || other.m_y < min.m_y || other.m_y > max.m_y) {
            act->m_input->m_par.set_disable_cmd(ai_act_id2cmd(static_cast<aiAct::actId>(id)));
        }
    }
}

tag_AI_SCRIPT* tag_AI_SCRIPT_PACK::get_script(tag_AI_SCRIPT_PACK* common, u32 id) {
    int i;
    tag_AI_SCRIPT* script;
    if ((id & 0xFFFF800F) != 0) {
        for (i = 0; i < 2; i++) {
            tag_AI_SCRIPT_PACK* pack = i == 0 ? this : common;
            if (pack != NULL) {
                for (u32 j = 0; j < pack->m_numScripts; j++) {
                    script = (tag_AI_SCRIPT*)((u8*)pack + pack->m_offsets[j]);
                    if (script != NULL && script->m_id == id) {
                        return script;
                    }
                }
            }
        }
    }
    u32 key = id & 0x7FF0;
    for (i = 0; i < 2; i++) {
        tag_AI_SCRIPT_PACK* pack = i == 0 ? this : common;
        if (pack != NULL) {
            for (u32 j = 0; j < pack->m_numScripts; j++) {
                script = (tag_AI_SCRIPT*)((u8*)pack + pack->m_offsets[j]);
                if (script != NULL && (script->m_id & ~0x8000) == key) {
                    return script;
                }
            }
        }
    }
    return NULL;
}

// Skips to the end of the conditional block that starts at this command: to its else (when this command is not an
// else itself) or to the end of the block, counting the nested blocks on the way.
tag_AI_SCRIPT_CMD* tag_AI_SCRIPT_CMD::if_skip() {
    tag_AI_SCRIPT_CMD* cmd = this;
    u8 first = cmd->m_type;
    u8 type;
    int depth = first == 8;
    u8 prev = 0;
    while (true) {
        type = cmd->m_type;
        if ((type == 6 || type == 7) && prev != 8) {
            depth++;
        }
        if (first != 8 && type == 8 && depth == 1) {
            return cmd;
        }
        if (type == 9 && --depth <= 0) {
            return cmd;
        }
        prev = type;
        cmd = (tag_AI_SCRIPT_CMD*)((u8*)cmd + cmd->m_size);
    }
}

extern "C" int fn_27_21E24C(aiParam* par, u32 kind, aiChrIdx* chr, aiChrIdx* target);

static inline aiChrIdx aiMakeChrIdx(int chr) {
    aiChrIdx idx;
    idx.m_idx = chr;
    return idx;
}

// HYPOTHESIS: an inline of aiMgr; the state of a character slot, -1 = no such slot.
static inline s8 aiGetChrState(const aiMgr* mgr, int chr) {
    if (chr < 0 || static_cast<u32>(chr) >= aiMgr::NumChrs) {
        return -1;
    }
    return mgr->m_chrState[chr];
}

// Whether the condition of a script command holds. The commands of the types 7, 0x17 and 0x19 want the opposite.
// HYPOTHESIS: the meaning of the conditions follows the tests only; the ones below 0x1000 are fn_27_21E24C's.
extern "C" int fn_27_213AB8(aiAct* act, tag_AI_SCRIPT_CMD* cmd) {
    int result = 0;
    if (cmd->m_cond < 0x1000) {
        aiInput* input = act->m_input;
        result = fn_27_21E24C(&input->m_par, static_cast<u8>(cmd->m_cond), &input->m_chrIdx, &input->m_target);
    } else {
        aiStat* target = aiMgr::get_aiStat(&act->m_input->m_target);
        switch (cmd->m_cond) {
        // A character in a range of distances: the target, or any opponent.
        case 0x1000:
        case 0x1001:
        case 0x1010:
        case 0x1016: {
            int chr;
            int last;
            bool isCpu = false;
            switch (static_cast<int>(cmd->m_cond)) {
            case 0x1000:
            case 0x1001:
                chr = last = act->m_input->m_target.m_idx;
                break;
            default:
                chr = 0;
                last = 6;
                isCpu = aiGetChrState(g_aiMgr, act->m_input->m_chrIdx.m_idx) == 1;
                break;
            }
            for (; chr <= last; chr++) {
                aiStat* other = aiMgr::get_aiStat(&aiMakeChrIdx(chr));
                if ((other->m_flags & 0x8000) && !(other->m_flags & 0x40000000)) {
                    continue;
                }
                if (other->m_unkCC == act->m_stat->m_unkCC) {
                    continue;
                }
                if (cmd->m_cond == 0x1016) {
                    if (chr == act->m_input->m_target.m_idx) {
                        continue;
                    }
                    if (other->m_situation == 5 || other->m_situation == 4 || (other->m_flags & 0x40000000) ||
                        other->m_situation == 9 || (other->m_flags & 0x400000) || other->m_situation == 0xE) {
                        continue;
                    }
                }
                if (isCpu && aiGetChrState(g_aiMgr, chr) == 1 &&
                    act->m_input->m_target.m_idx == g_aiMgr->getAiCpuTarget(chr)) {
                    continue;
                }
                float dist;
                if (other->m_speed.m_x * other->m_speed.m_x + other->m_speed.m_y * other->m_speed.m_y > 0.25f) {
                    if (cmd->m_cond == 0x1000) {
                        float frames = 0.3f * act->m_input->m_par.m_rankRate;
                        dist = act->m_stat->get_range(frames, &aiMakeChrIdx(chr));
                    } else {
                        float frames = 0.3f * act->m_input->m_par.m_rankRate;
                        dist = act->m_stat->get_distance(frames, &aiMakeChrIdx(chr));
                    }
                } else {
                    if (cmd->m_cond == 0x1000) {
                        dist = act->m_stat->get_range(0.0f, &aiMakeChrIdx(chr));
                    } else {
                        dist = act->m_stat->get_distance(0.0f, &aiMakeChrIdx(chr));
                    }
                }
                dist = __fabsf(dist);
                if (cmd->m_numArgs >= 3) {
                    if (dist < act->get_script_value(cmd->m_args[1], 0) && dist >= act->get_script_value(cmd->m_args[0], 0)) {
                        result = 1;
                        break;
                    }
                } else {
                    if (dist < act->get_script_value(cmd->m_args[0], 0) && dist >= 0.0f) {
                        result = 1;
                        break;
                    }
                }
            }
            break;
        }
        case 0x1002:
            result = act->m_stepFrame >= static_cast<int>(act->get_script_value(cmd->m_args[0], 0));
            break;
        case 0x1003:
            result = act->m_stat->chk_stat_gr_free();
            break;
        case 0x1012:
            if (act->m_stat->chk_over_ground()) {
                result = act->m_stat->chk_stat_air_free();
            } else {
                result = 0;
                if (act->m_stat->chk_stat_air_free() || act->m_stat->chk_transition(0x400)) {
                    result = 1;
                }
            }
            break;
        case 0x1004:
            result = act->m_stat->m_situation == 3;
            break;
        case 0x1005:
            result = act->m_stat->m_flags & 1;
            break;
        case 0x101B:
            result = target->m_flags & 1;
            break;
        case 0x101C:
            result = target->m_situation == 9;
            break;
        case 0x100D:
            result = !act->m_stat->chk_over_ground();
            break;
        case 0x1014:
            result = (act->m_stat->m_flags & 0x4000) != 0;
            break;
        case 0x1013:
            result = (act->m_stat->m_flags & 0x200) != 0;
            break;
        // On the floor block of the goal.
        case 0x100E:
            if (act->m_stat->m_floor->chk_key(&act->m_goalJointId) == true && act->m_stat->m_unkC0 == 1) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 0x1009: {
            float right = act->get_script_value(cmd->m_args[1], 0);
            result = act->get_script_value(cmd->m_args[0], 0) >= right;
            break;
        }
        case 0x100A: {
            float right = act->get_script_value(cmd->m_args[1], 0);
            result = act->get_script_value(cmd->m_args[0], 0) <= right;
            break;
        }
        case 0x1007: {
            float right = act->get_script_value(cmd->m_args[1], 0);
            result = act->get_script_value(cmd->m_args[0], 0) > right;
            break;
        }
        case 0x1008: {
            float right = act->get_script_value(cmd->m_args[1], 0);
            result = act->get_script_value(cmd->m_args[0], 0) < right;
            break;
        }
        case 0x100B:
            result = act->m_stat->chk_stat_fpass();
            break;
        case 0x100C:
            result = cmd->m_args[0] == act->m_id;
            break;
        case 0x1011:
            result = cmd->m_args[0] == act->m_unk7A;
            break;
        case 0x100F:
            switch (static_cast<int>(cmd->m_args[0])) {
            case 1:
                result = act->m_stat->m_status == 0x1D;
                break;
            case 2:
                result = act->m_stat->m_status == 0x1E;
                break;
            }
            break;
        case 0x1015:
            result = (act->m_input->m_unk116 & 2) != 0;
            break;
        // The state aiStat::m_unk4 of the target. HYPOTHESIS: the switch was meant for the first operand; it tests the
        // condition itself, so that every state but 0 passes.
        case 0x1017: {
            int kind = cmd->m_cond;
            u8 state = target->m_unk4;
            if (cmd->m_numArgs == 0) {
                result = state == 2;
            } else if (kind == 0) {
                result = state == 0;
            } else if (state != 0) {
                switch (kind) {
                case 1:
                    result = state == 2;
                    break;
                case 2:
                    result = state == 3;
                    break;
                case 3:
                    result = state <= 3;
                    break;
                case 4:
                    result = state == 4;
                    break;
                case 5:
                    result = state != 3;
                    break;
                case 6:
                    result = state >= 3;
                    break;
                default:
                    result = 1;
                    break;
                }
            }
            break;
        }
        case 0x101A:
            result = (target->m_flags & 0x40000) != 0;
            break;
        // The near end of the floor block can be left by its edge, and nobody hangs there (situation 6).
        case 0x1018: {
            aiStat* stat = act->m_stat;
            AiClBlock* floor = stat->m_floor;
            float center = 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x);
            u32 side = stat->m_pos.m_x < center ? 0x40 : 0x80;
            result = (floor->m_flags & side) != 0;
            if (result) {
                for (int i = 0; i < 14; i++) {
                    aiStat* other = aiMgr::get_aiStat(&aiMakeChrIdx(i));
                    if (other->m_situation == 6) {
                        if (side & 0x40) {
                            if (other->m_pos.m_x < center) {
                                result = 0;
                                break;
                            }
                        } else {
                            if (other->m_pos.m_x > center) {
                                result = 0;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x1019:
            result = act->m_stat->m_unk4 == 3;
            break;
        case 0x101D:
            result = 1;
            if (aiChrIdx::IsValid(&act->m_input->m_target) &&
                act->m_input->m_chrIdx.m_idx != act->m_input->m_target.m_idx) {
                result = 0;
            }
            break;
        case 0x101E:
            result = cmd->m_args[0] == act->m_stat->m_chrKind;
            break;
        case 0x101F:
            result = cmd->m_args[0] == target->m_chrKind;
            break;
        }
    }
    if (cmd->m_type == 7 || cmd->m_type == 0x17 || cmd->m_type == 0x19) {
        result = !result;
    }
    return result;
}

void aiAct::act_r_dfjump(Vec2f* stick, ipPadButton* button) {
    // MATCH-ONLY: the missing action handlers precede this one in the original literal pool.
    (void)(9999.9f, 0.0095f, 0.35f, 0.38f, 14.0f, 25.0f, -50.0f);
    (void)(-300.0f, -60.0f, 0.21428572f, 0.22857143f, 0.0098f, 0.32f, 0.0066000004f, 16.0f);
    (void)(6.0f, 0.65f, -5.0f, 0.033333335f, 10.889999f, 12.0f, 0.125f, 3.1415927f);
    (void)(-135.0f, 0.33333334f, 0.6666667f, 0.59999996f, 0.56666666f, 0.4333333f);

    if (!(m_stat->m_flags & 1)) {
        set_id(0);
        return;
    }
    if (m_step == 0) {
        if (m_stat->m_unkA8 == 0) {
            m_nextId = 0x2050;
            set_id(0);
            return;
        }
        m_input->m_unk6C = 2;
        m_unk94 = 40;
        m_step++;
    }
    switch (m_step) {
        case 1:
            get_safe_fall(&m_goalPos.m_x, &m_goalPos.m_y);
            m_step++;
            break;
    }
    stick->m_x = 0.0625f * (m_goalPos.m_x - m_stat->m_pos.m_x);
    switch (m_step) {
        case 2:
            if (m_stat->chk_transition(0x20000)) {
                stick->m_y = 1.0f;
                m_stepFrame = 0;
                m_step++;
            }
            break;
        case 3:
            stick->m_y = 1.0f;
            if (m_stepFrame > 4) {
                m_step++;
            }
            break;
        default:
            if (m_stat->m_speed.m_y < 0.0f) {
                m_nextId = 0x2050;
                set_id(0);
            }
            break;
    }
}

// The length of a vector from its squared length (0 for a denormal). HYPOTHESIS: the same inline as in ai_input.cpp.
static inline float aiLengthOf(float lengthSq) {
    float length;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}

void aiAct::act_a_meteo_aft(Vec2f* stick, ipPadButton* button) {
    if (m_id == 0x10A0 && (aiMgr::get_aiStat(&m_input->m_target)->m_situation == 4 ||
                           aiMgr::get_aiStat(&m_input->m_target)->m_situation == 6)) {
        set_id(0);
        return;
    }
    float nearestDist = 9999.9f;
    float epsilon = 1.17549435e-38f;
    int i;
    int nearest;
    for (i = 0; i < 7; i++) {
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* stat = aiMgr::get_aiStat(&idx);
        u32 flags = stat->m_flags;
        if ((flags & 0x8000) || stat->m_situation == 5 || stat->m_situation == 4 || (flags & 0x40000000) ||
            stat->m_situation == 9 || (flags & 0x400000) || stat->m_situation == 14) {
            continue;
        }
        if (stat->m_unkCC == m_stat->m_unkCC) {
            continue;
        }
        Vec3f diff = stat->m_pos - m_stat->m_pos;
        float lengthSq = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
        float dist = (float)fabs(lengthSq) <= epsilon ? 0.0f : lengthSq * rsqrtf(lengthSq);
        if (nearestDist > dist) {
            nearestDist = dist;
            nearest = i;
        }
    }
    if (nearestDist < 30.0f && nearest != m_input->m_target.m_idx) {
        aiChrIdx target;
        target.m_idx = nearest;
        m_input->change_md(1, &target, 0, 1);
        m_input->m_unk111 = 1;
        m_nextId = 1;
    }
}

void aiAct::act_a_brk_wall(Vec2f* stick, ipPadButton* button) {
    switch (m_step) {
        case 0: {
            float lr = m_stat->get_lr_tgt(&m_input->m_target);
            AiClBlock* floor = m_stat->m_floor;
            if (lr > 0.0f) {
                if (!(floor->m_flags & 0x100) && !(floor->m_wallTopL < 1.0f + floor->m_edgeL.m_y) &&
                    ((floor->m_flags & 0x200) || floor->m_wallTopR < 1.0f + floor->m_edgeR.m_y)) {
                    lr = -lr;
                }
            } else {
                if (!(floor->m_flags & 0x200) && !(floor->m_wallTopR < 1.0f + floor->m_edgeR.m_y) &&
                    ((floor->m_flags & 0x100) || floor->m_wallTopL < 1.0f + floor->m_edgeL.m_y)) {
                    lr = -lr;
                }
            }
            m_lr = lr;
            m_unk94 = 120;
            m_step++;
        }
        case 1:
            stick->m_x = m_lr;
            if (m_stat->m_lr * m_lr > 0.0f && m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 5.0f) {
                if (randf() < 0.3f) {
                    m_step++;
                }
            } else if (m_stat->m_status == 0x65) {
                m_step++;
            }
            break;
        default:
            if (m_stat->m_situation == 3) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else if (m_stat->chk_stat_gr_free()) {
                float r = randf();
                if (r < 0.4f) {
                    m_nextId = get_c_req_id(0x6014, 0, 0, 0);
                } else if (r < 0.7f) {
                    m_nextId = get_c_req_id(0x6011, 0, 0, 0);
                } else {
                    m_nextId = get_c_req_id(0x6015, 0, 0, 0);
                }
                switch (m_nextId) {
                    case 0x603C:
                    case 0x603D:
                        m_nextId = 0x6035;
                        break;
                }
            }
            set_id(0);
            break;
    }
}

void aiAct::act_r_jump_aft_shot(Vec2f* stick, ipPadButton* button) {
    if (button->m_mask != 0 || m_input->m_par.m_rank < 55 || !(m_input->m_unk116 & 6) ||
        !m_stat->chk_stat_air_free()) {
        return;
    }
    Vec2f edge = m_stat->getNearFloorEdge();
    switch (m_stat->m_chrKind) {
        case 0:
            if (m_stat->m_pos.m_y > edge.m_y - 10.0f && randf() < 0.015f) {
                stick->m_x = edge.m_x > m_stat->m_pos.m_x ? 1.0f : -1.0f;
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                return;
            }
            break;
    }
    if ((aiMgr::get_aiStat(&m_input->m_target)->m_flags & 0x800000) ||
        m_stat->m_lr * (edge.m_x - m_stat->m_pos.m_x) < 0.0f || m_stat->get_distance(0.0f, &m_input->m_target) < 60.0f) {
        return;
    }
    float height = 60.0f;
    switch (m_stat->m_chrKind) {
        case 0:
            height = 35.0f;
            break;
    }
    float dy;
    if (m_stat->m_pos.m_y < edge.m_y + height ||
        (dy = __fabsf(m_stat->m_pos.m_y - edge.m_y), 0.9f * __fabsf(m_stat->m_pos.m_x - edge.m_x) > dy)) {
        return;
    }
    s8 rank = m_input->m_par.m_rank;
    if (randf() < 0.1f * (0.01f * rank)) {
        switch (m_stat->m_chrKind) {
            case 2:
            case 0x29:
                if (m_stat->chk_chr_stat(1, -1)) {
                    break;
                }
                stick->m_x = m_stat->m_lr;
                stick->m_y = 0.0f;
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                break;
            default:
                stick->m_x = stick->m_y = 0.0f;
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                break;
        }
    }
}

void aiAct::act_c_g_blow_f_sheik(Vec2f* stick, ipPadButton* button) {
    switch (m_step) {
        case 0:
            m_stepFrame = 0;
            m_step++;
        case 1: {
            if (!m_stat->chk_stat_gr_free()) {
                if (m_stepFrame > 10) {
                    set_id(0);
                }
                break;
            }
            stick->m_x = m_stat->get_lr_tgt(&m_input->m_target);
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
            s8 rank = m_input->m_par.m_rank;
            if (rank < 50 && randf() > 0.02f * rank) {
                set_id(0);
                break;
            }
            m_stepFrame = 0;
            m_step++;
            break;
        }
        case 2:
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
            if (m_stepFrame > 24) {
                m_unk94 = 10.0f + 120.0f * randf();
                m_stepFrame = 0;
                if (randf() < 0.5f) {
                    m_step++;
                } else {
                    m_step = 10;
                }
            }
            break;
        default: {
            Vec3f dir;
            if (m_stat->chk_stat_gr_free()) {
                set_id(0);
                break;
            }
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
            switch (m_step) {
                case 3: {
                    // BYTES: the rank rate in a local (the product's operands come out swapped without it).
                    float rate = m_input->m_par.m_rankRate;
                    m_stat->get_tgt_vector(0.5f * rate, &dir, &m_input->m_target);
                    dir.normalize();
                    stick->m_x = dir.m_x;
                    stick->m_y = dir.m_y;
                    if (m_stepFrame > 10) {
                        m_stepFrame = 0;
                        m_step++;
                    }
                    break;
                }
                case 4:
                case 6:
                    stick->m_x = 2.0f * (randf() - 0.5f);
                    stick->m_y = 0.5f + 2.0f * (randf() - 0.5f);
                    if (m_stepFrame > 4) {
                        m_stepFrame = 0;
                        if (m_step == 6) {
                            m_step = 3;
                        } else {
                            m_step++;
                        }
                    }
                    break;
                case 5: {
                    // BYTES: the rank rate in a local (the product's operands come out swapped without it).
                    float rate = m_input->m_par.m_rankRate;
                    m_stat->get_tgt_vector(0.5f * rate, &dir, &m_input->m_target);
                    dir.normalize();
                    stick->m_x = -dir.m_x;
                    stick->m_y = 0.3f - dir.m_y;
                    if (m_stepFrame > 6) {
                        m_stepFrame = 0;
                        m_step++;
                    }
                    break;
                }
                case 10: {
                    // BYTES: s and c declared before angle (declared at their assignments, the angle and the sine
                    // swap f30/f31).
                    float s, c;
                    float angle = 0.125f * (3.1415927f * m_stepFrame);
                    s = sin(angle);
                    stick->m_x = m_stat->m_lr * s + 0.8f * (randf() - 0.5f);
                    c = cos(angle);
                    stick->m_y = (0.4f + c) + 0.8f * (randf() - 0.5f);
                    break;
                }
            }
            break;
        }
    }
}

void aiAct::act_m_stroll(Vec2f* stick, ipPadButton* button) {
    switch (m_step) {
        case 10:
            stick->m_x = m_lr;
            stick->m_y = 1.0f;
            if (m_stat->m_pos.m_x < -135.0f) {
                m_input->m_unk58 = 0;
                set_id(0);
            }
            return;
        case 0: {
            AiClBlock* floor = m_stat->m_floor;
            float width = floor->m_edgeR.m_x - floor->m_edgeL.m_x;
            if (width < 0.1f) {
                width = 100.0f;
            }
            float ratio = (m_stat->m_pos.m_x - floor->m_edgeL.m_x) / width;
            float goal;
            if (ratio < (1.0f / 3.0f)) {
                m_lr = 1.0f;
                goal = 0.4f + 0.5f * randf();
            } else if (ratio > (2.0f / 3.0f)) {
                m_lr = -1.0f;
                goal = 0.59999996f - 0.5f * randf();
            } else {
                m_lr = randf() < 0.5f ? -1.0f : 1.0f;
                if (m_lr > 0.0f) {
                    goal = 0.56666666f + (1.0f / 3.0f) * randf();
                } else {
                    goal = 0.4333333f - (1.0f / 3.0f) * randf();
                }
            }
            m_unk0[0] = goal;
            s8 rank = m_input->m_par.m_rank;
            float r = randf();
            m_unk0[1] = 120.0f * (0.2f + 0.8f * r) * (0.2f + 0.008f * (100 - rank));
            m_unk94 = 120;
            m_step++;
            m_stepFrame = 0;
            break;
        }
    }
    if (m_step == 1) {
        if (m_stepFrame < 8) {
            stick->m_x = m_lr * (0.125f * m_stepFrame);
        } else {
            stick->m_x = m_lr;
        }
        void* data = aiMgr::getMadeinAiData(true);
        stMadeinAiData* madein = static_cast<stMadeinAiData*>(data);
        if (madein != NULL) {
            switch (madein->m_game) {
                case 2:
                    stick->m_x *= 0.7f;
                    break;
                case 3:
                    stick->m_x *= 0.4f;
                    break;
            }
        }
        AiClBlock* floor = m_stat->m_floor;
        m_goalPos.m_x = floor->m_edgeL.m_x + m_unk0[0] * (floor->m_edgeR.m_x - floor->m_edgeL.m_x);
        m_goalPos.m_y = floor->m_edgeL.m_y + m_unk0[0] * (floor->m_edgeR.m_y - floor->m_edgeL.m_y);
        if (m_lr > 0.0f) {
            if (m_stat->m_pos.m_x > m_goalPos.m_x) {
                m_step++;
            }
        } else if (m_stat->m_pos.m_x < m_goalPos.m_x) {
            m_step++;
        }
        if (m_step > 1) {
            m_unk0[1] += m_stepFrame;
        }
    } else if (m_stepFrame > m_unk0[1]) {
        switch (g_aiMgr->m_stageKind) {
            case Stages::Corneria:
                if (m_lr < 0.0f && !(m_stat->m_flags & 1) && m_stat->m_pos.m_y < -5.0f && randf() < 0.9f) {
                    m_step = 10;
                    m_stepFrame = 0;
                    stick->m_y = 1.0f;
                    m_unk94 = 90;
                    m_input->m_unk58 = -90;
                    return;
                }
                break;
        }
        set_id(0);
    }
    if (m_stepFrame > 24 && aiMgr::getMadeinAiData(false) == NULL) {
        float dist;
        m_input->m_target.m_idx = m_input->get_near_target(&dist, 0);
        if (m_input->m_target.m_idx != m_input->m_chrIdx.m_idx) {
            // BYTES: the range is read inside the index check, before the distance is loaded.
            float range = m_input->m_par.m_workF14[1];
            if (dist < range) {
                set_id(0);
            }
        }
    }
}

void aiAct::act_d_air_sway(Vec2f* stick, ipPadButton* button) {
    switch (m_step) {
        case 0:
            m_unk94 = 12;
            if (m_input->m_par.m_rank <= 30) {
                m_step = 2;
            } else {
                m_step = 1;
            }
            m_stepFrame = (m_stat->m_flags & 1) ? 0 : -10;
            break;
        case 1:
        case 2:
            if (m_stepFrame >= 0 && !(m_stat->m_flags & 1)) {
                set_id(0);
                return;
            }
            break;
        case 4:
            stick->m_y = -1.0f;
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
        default:
            if (m_stepFrame >= 0) {
                set_id(0);
            }
            return;
    }
    if (!m_stat->chk_stat_air_free()) {
        return;
    }
    if (m_stat->m_status == 0x49) {
        return;
    }
    aiWeaponMark* mark = m_stat->getMarkWeapon();
    if (mark != NULL) {
        u32 reflect = chkUseReflector(mark->m_weapon);
        Vec3f* velocity = &mark->m_weapon->m_velocity;
        float speed = aiLengthOf(velocity->m_z * velocity->m_z +
                                 (velocity->m_x * velocity->m_x + velocity->m_y * velocity->m_y));
        int frames = (int)speed > 6 ? (int)speed : 6;
        frames = frames < 12 ? frames : 12;
        if (reflect & 0x20) {
            switch (m_stat->m_chrKind) {
                case 0:
                case 23:
                    frames += 2;
                    break;
            }
        }
        if (mark->m_hitFrames < frames) {
            if (reflect & 0x20) {
                m_unk94 = 60;
                setReflectDone();
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                switch (m_stat->m_chrKind) {
                    case 0:
                        stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                        m_step = 3;
                        break;
                    case 13:
                        m_step = 3;
                        break;
                    default:
                        stick->m_y = -1.0f;
                        m_step = 4;
                        m_stepFrame = -30;
                        break;
                }
            } else {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                m_step = 0;
            }
        } else if ((reflect & 0x40) && mark->m_hitFrames > frames + 4) {
            m_unk94 = 60;
            setReflectDone();
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
            switch (m_stat->m_chrKind) {
                case 12:
                    m_step = 3;
                    break;
                case 23:
                    stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                    m_step = 3;
                    break;
                default:
                    stick->m_y = -1.0f;
                    m_step = 4;
                    m_stepFrame = -30;
                    break;
            }
        }
    }
    if (m_step == 1) {
        float dist;
        s8 nearest = m_input->get_near_target(&dist, 0);
        if (nearest != m_input->m_chrIdx.m_idx && dist < 70.0f) {
            s8 rank = m_input->m_par.m_rank;
            if (randf() < 0.0098f * rank) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                m_step = 0;
            } else {
                m_step++;
            }
        }
    }
}

void aiAct::act_a_ambush(Vec2f* stick, ipPadButton* button) {
    aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
    float range = __fabsf(m_stat->get_range(0.0f, &m_input->m_target));
    switch (m_step) {
        case 0:
            switch (target->m_status) {
                case 0x74:
                case 0x75: {
                    m_unk0[0] = aiParam::get_cliff_atk_r(&m_input->m_target);
                    m_unk0[1] = 1.0f;
                    // BYTES: the rank is read before randf.
                    s8 rank = m_input->m_par.m_rank;
                    m_unk0[2] = 4.0f + (0.3f * rank + 10.0f * randf());
                    m_unk94 = 300;
                    if (!(m_input->m_unk116 & 0x220)) {
                        m_unk0[0] += 10.0f * randf();
                        m_unk0[2] += 30.0f + 60.0f * randf();
                        m_unk94 += 120;
                    }
                    break;
                }
                default:
                    m_unk0[0] = aiParam::get_down_atk_r(&m_input->m_target);
                    m_unk0[1] = 0.0f;
                    m_unk0[2] = 30.0f + 180.0f * randf();
                    m_unk94 = 150;
                    if (!(m_input->m_unk116 & 0x220)) {
                        m_unk0[0] += 10.0f * randf();
                    }
                    break;
            }
            if (range > 60.0f && !(m_stat->m_flags & 1) && m_stat->m_situation != 3) {
                // BYTES: the rank is read before randf.
                s8 rank = m_input->m_par.m_rank;
                if (randf() < 0.0095f * rank) {
                    m_step = 0x100;
                    return;
                }
            }
            m_step++;
        case 0x100:
            if (m_step == 0x100) {
                if (!m_stat->chk_stat_gr_free() && m_stepFrame < 8) {
                    return;
                }
                m_step = 1;
                m_stepFrame = 0;
            }
        case 1:
        case 2:
            if (target->m_situation != 4 && target->m_situation != 6) {
                int status = target->m_status;
                if (randf() < 0.2f) {
                    status = 0;
                }
                switch (status) {
                    case 0x53:
                        m_step = 0x10;
                        m_stepFrame = -aiParam::get_down_atk_f(&m_input->m_target);
                        break;
                    case 0x76:
                        m_step = 0x10;
                        m_stepFrame = -aiParam::get_cliff_atk_f(&m_input->m_target);
                        break;
                    default: {
                        float r = randf();
                        if (r < 0.35f) {
                            m_nextId = 0x51;
                        } else if (r < 0.38f) {
                            m_nextId = 0x53;
                        } else if (r < 0.4f) {
                            m_nextId = 0x56;
                        }
                        set_id(0);
                        break;
                    }
                }
                if (m_step == 0x10) {
                    if (range < m_unk0[0] - 5.0f) {
                        m_step = 0x20;
                        m_stepFrame += 4;
                    }
                    m_unk94 = 300;
                }
            } else {
                if (m_step == 1) {
                    float reach;
                    switch (m_stat->m_chrKind) {
                        case 8:
                            reach = 14.0f;
                            break;
                        default:
                            reach = 8.0f;
                            break;
                    }
                    if (range < m_unk0[0] + reach) {
                        if (range < m_unk0[0]) {
                            if (m_stat->chk_stat_gr_free()) {
                                stick->m_x = -1.0f * m_stat->get_lr_tgt(&m_input->m_target);
                                m_step = 3;
                                m_stepFrame = 0;
                            }
                        } else {
                            m_stepFrame = 0;
                            m_step++;
                        }
                    } else {
                        stick->m_x = 0.7f * m_stat->get_lr_tgt(&m_input->m_target);
                    }
                } else {
                    aiStat* stat = m_stat;
                    if (stat->m_lr * stat->get_lr_tgt(&m_input->m_target) < 0.0f) {
                        stick->m_x = -0.5f * stat->m_lr;
                    } else if (!(target->m_flags & 0x20000)) {
                        m_unk0[2] -= 1.0f;
                        if (m_unk0[2] < 0.0f) {
                            if (target->m_situation == 6) {
                                m_nextId = 0x601A;
                            }
                            set_id(0);
                        }
                    }
                }
            }
            break;
        case 3:
            stick->m_x = -1.0f * m_stat->get_lr_tgt(&m_input->m_target);
            if (m_stepFrame > 5 && range > m_unk0[0] - 5.0f) {
                m_step = 2;
            }
            break;
        default:
            if (m_stepFrame <= 0) {
                break;
            }
            if (m_step == 0x20) {
                m_nextId = randf() < 0.5f ? 0x3020 : 0x30A0;
                set_id(0);
            } else {
                m_nextId = 0x1020;
                if (m_stat->m_chrKind == 8 && m_unk0[1] > 0.5f) {
                    float rate = target->m_unkC4 < 100.0f ? 0.9f : 0.3f;
                    if (randf() < rate) {
                        m_nextId = 0x1090;
                    }
                }
                set_id(0);
            }
            break;
    }
}

void aiAct::act_a_goro(Vec2f* stick, ipPadButton* button) {
    if (!(m_stat->m_flags & 0x20)) {
        set_id(0);
        return;
    }
    int kind = m_stat->m_chrKind;
    if (kind == 5) {
        if (m_stat->chk_chr_stat(2, -1)) {
            kind = 0x16;
        } else if (m_stat->chk_chr_stat(4, -1)) {
            kind = 0x25;
        }
    }
    if (m_step == 0) {
        m_unk94 = 0;
        m_unk0[3] = -1.0f;
        if (kind == 0x15 && !m_stat->chk_over_ground()) {
            m_step = 2;
            m_stepFrame = 60;
        } else {
            switch (kind) {
                case 0x16:
                    m_unk0[0] = 25.0f;
                    m_unk0[2] = 1.0f;
                    break;
                default:
                    m_unk0[0] = 15.0f;
                    break;
            }
            s8 rank = m_input->m_par.m_rank;
            if (rank < 50 && rank * randf() < 20.0f) {
                m_unk0[0] = 0.0f;
            }
            m_unk0[1] = 0.0f;
            switch (kind) {
                case 5:
                    m_stepFrame = (int)(-50.0f * randf()) - 10;
                    break;
                default:
                    if (m_input->m_md != 2) {
                        m_stepFrame = (int)(-300.0f * randf()) - 60;
                    } else {
                        m_stepFrame = (int)(-60.0f * randf()) - 30;
                    }
                    break;
            }
            m_step++;
        }
    }
    if (m_step == 1) {
        aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
        if (m_unk0[3] < 0.0f) {
            if (m_stepFrame >= 0 && kind != 5 && m_stat->get_distance(0.0f, &m_input->m_target) < 30.0f) {
                m_unk0[3] = 1.0f;
                m_stepFrame = (int)(-50.0f - 50.0f * randf());
            }
        } else if (m_unk0[3] > 0.0f) {
            if (m_stat->get_distance(0.0f, &m_input->m_target) > 35.0f) {
                m_stepFrame = 0;
            }
        }
        switch (kind) {
            case 1:
            case 8:
            case 0xB:
            case 0x30:
                break;
            default:
                if (!m_stat->chk_over_ground() || (target->m_flags & 0x8000) || m_stat->chk_near_deadarea() ||
                    target->chk_near_deadarea() || m_stepFrame >= 0) {
                    m_step = 2;
                    m_stepFrame = m_input->m_par.m_rank / 2 + 20;
                    if (m_stepFrame > 52) {
                        m_stepFrame = 52;
                    }
                    m_stepFrame += (int)(8.0f * randf());
                    if (!m_stat->chk_over_ground() && kind == 0x15) {
                        if (m_stepFrame < 40) {
                            m_stepFrame = -300;
                        } else {
                            m_stepFrame -= 30;
                        }
                    }
                }
                break;
        }
        Vec2f goal;
        if (m_input->m_md == 2 || m_unk0[3] > 0.0f) {
            get_safe_fall(&goal.m_x, &goal.m_y);
        } else {
            goal = Vec2f(target->m_pos.m_x, target->m_pos.m_y);
        }
        if (m_stat->m_speed.m_x > 0.0f) {
            goal.m_x += 15.0f;
        } else if (m_stat->m_speed.m_x < 0.0f) {
            goal.m_x -= 15.0f;
        }
        if (kind == 0x2F && m_stat->get_range(0.0f, &m_input->m_target) < 5.0f) {
            m_step = 3;
            m_stepFrame = -3;
        } else {
            float lr;
            if (kind == 8 || kind == 0xB) {
                lr = m_stat->m_speed.m_x > 0.0f ? 1.0f : -1.0f;
            } else {
                lr = m_stat->m_lr;
            }
            float dir;
            if (!m_stat->chk_over_ground()) {
                AiClBlock* floor = m_stat->m_floor;
                dir = m_stat->m_pos.m_x < 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x) ? 1.0f : -1.0f;
            } else if (m_stat->get_range_floor(lr, &m_stat->m_pos) < m_unk0[0]) {
                dir = -lr;
            } else {
                dir = m_stat->m_pos.m_x > goal.m_x ? -1.0f : 1.0f;
            }
            if (dir * m_stat->m_lr < 0.0f) {
                if (m_unk0[1] > 0.0f) {
                    m_unk0[1] -= 1.0f;
                    stick->m_x = -dir;
                } else {
                    stick->m_x = dir;
                    if (kind == 0x1E) {
                        m_step = 2;
                        m_stepFrame = 60;
                        goto step;
                    }
                }
            } else {
                m_unk0[1] = (15.0f / 70.0f) * (70 - m_input->m_par.m_rank);
                stick->m_x = dir;
            }
            if (m_input->m_md != 2) {
                switch (kind) {
                    case 0xF:
                    case 0x10:
                    case 0x16:
                        if (__fabsf(m_stat->m_pos.m_x - target->m_pos.m_x) < 10.0f &&
                            m_stat->m_pos.m_y < target->m_center.m_y) {
                            m_unk0[2] -= 1.0f;
                            if (m_unk0[2] <= 0.0f) {
                                button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                                m_unk0[2] = (16.0f / 70.0f) * (70 - m_input->m_par.m_rank);
                                if (m_unk0[2] < 0.0f) {
                                    m_unk0[2] = 0.0f;
                                }
                                m_unk0[2] += 2.0f;
                            }
                        }
                        break;
                }
            }
        }
    }
step:
    switch (m_step) {
        case 2:
            if (m_stepFrame < 60) {
                break;
            }
            switch (kind) {
                case 1:
                case 8:
                case 0xB:
                case 0xF:
                case 0x10:
                case 0x16:
                case 0x30:
                    break;
                default:
                    if (!(m_stepFrame & 1)) {
                        if (kind == 0x2F) {
                            if (m_stat->m_unkA8 > 0 && randf() < 0.3f) {
                                button->m_mask = soController::getButtonMask(soController::Pad_Button_Jump);
                            } else {
                                button->m_mask = soController::getButtonMask(soController::Pad_Button_Guard);
                            }
                        } else if (kind == 0x15) {
                            button->m_mask = soController::getButtonMask(soController::Pad_Button_Attack);
                        } else {
                            button->m_mask = soController::getButtonMask(soController::Pad_Button_Special);
                        }
                    }
                    break;
            }
            if (m_stat->m_chrKind == 0x2F && m_stat->chk_near_deadarea()) {
                stick->m_x = m_stat->m_pos.m_x < 0.0f ? 1.0f : -1.0f;
            } else if (!m_stat->chk_over_ground()) {
                switch (kind) {
                    case 0xF:
                    case 0x10:
                    case 0x16:
                        stick->m_x = m_stat->m_pos.m_x < m_stat->m_floor->m_edgeL.m_x ? 1.0f : -1.0f;
                        break;
                }
            }
            break;
        case 3:
            if (m_stepFrame >= 0 && !(m_stepFrame & 1)) {
                stick->m_y = 1.0f;
            }
            break;
    }
}

// HYPOTHESIS: the loaded script's header: the u32 at 0x8 is the offset, from the script, of its float variables.
struct aiScriptVars {
    u32 unk0;
    u32 unk4;
    u32 m_varsOffset; // 0x8
};

// The value of a script operand. HYPOTHESIS: below 0x1000 it is a variable of this action (m_unk0[id + arg]), 0x1000..
// 0x1FFF are the CPU's state (arg 1 asks for the vertical part of a position or speed, id 0x1004.. only), and 0x2000..
// are the script's own variables.
float aiAct::get_script_value(u16 id, int arg) {
    aiScriptVars* vars = (aiScriptVars*)m_unk64;
    if (id < 0x1000) {
        return m_unk0[id + arg];
    }
    if (id < 0x2000) {
        switch (id) {
        case 0x1009:
            return 0.0f;
        case 0x100A:
            return 1.0f;
        case 0x100E:
            return randf();
        }
        if (arg == 1) {
            switch (id) {
            case 0x1004:
                return m_stat->m_pos.m_y;
            case 0x1005:
                return aiMgr::get_aiStat(&m_input->m_target)->m_pos.m_y;
            case 0x1008:
                return m_stat->m_speed.m_y;
            case 0x1014:
                return m_stat->m_sightPos.m_y;
            case 0x1016:
                return aiMgr::get_aiStat(&m_input->m_target)->m_speed.m_y;
            case 0x1018:
                return m_stat->m_sightSpeed.m_y;
            case 0x101A:
                return m_stat->m_center.m_y;
            case 0x101C:
                return aiMgr::get_aiStat(&m_input->m_target)->m_center.m_y;
            }
        } else {
            aiStat* tgt = aiMgr::get_aiStat(&m_input->m_target);
            switch (id) {
            case 0x1000:
                return m_input->m_par.m_workF14[0];
            case 0x1001:
                return m_input->m_par.m_workF14[1];
            case 0x1002:
                return m_stat->m_lr;
            case 0x1025:
                return tgt->m_lr;
            case 0x1003:
                return m_stat->get_lr_tgt(&m_input->m_target);
            case 0x1004:
                return m_stat->m_pos.m_x;
            case 0x1005:
                return tgt->m_pos.m_x;
            case 0x1027:
                return m_stat->m_unkA4;
            case 0x1028:
                return tgt->m_unkA4;
            case 0x1006:
                {
                    aiStat* self = m_stat;
                    return self->get_range_floor(self->get_lr_tgt(&m_input->m_target), &self->m_pos);
                }
            case 0x1007:
                return (float)m_stepFrame;
            case 0x1008:
                return m_stat->m_speed.m_x;
            case 0x100B:
                return m_stat->m_pos.m_y;
            case 0x100C:
                return tgt->m_pos.m_y;
            case 0x100D:
                return m_stat->m_speed.m_y;
            case 0x100F:
                return (m_stat->m_situation == 0xE) ? 0 : m_stat->m_unkA8;
            case 0x1026:
                return (tgt->m_situation == 0xE) ? 0 : tgt->m_unkA8;
            case 0x1010:
                return m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos);
            case 0x1029:
                return m_stat->get_range_floor(-m_stat->m_lr, &m_stat->m_pos);
            case 0x102E:
                return m_stat->m_floor->m_edgeR.m_x - m_stat->m_floor->m_edgeL.m_x;
            case 0x1011:
                return m_input->m_par.m_rank;
            case 0x1012:
                return m_unk92;
            case 0x1013:
                return m_unk93;
            case 0x1014:
                return m_stat->m_sightPos.m_x;
            case 0x1015:
                return m_stat->m_sightPos.m_y;
            case 0x1016:
                return tgt->m_speed.m_x;
            case 0x1017:
                return tgt->m_speed.m_y;
            case 0x1018:
                return m_stat->m_sightSpeed.m_x;
            case 0x1019:
                return m_stat->m_sightSpeed.m_y;
            case 0x101A:
                return m_stat->m_center.m_x;
            case 0x101B:
                return m_stat->m_center.m_y;
            case 0x101C:
                return tgt->m_center.m_x;
            case 0x101D:
                return tgt->m_center.m_y;
            case 0x101E:
                return m_stat->m_unkC4;
            case 0x101F:
                return tgt->m_unkC4;
            case 0x1020:
                return m_input->m_par.m_rankRate;
            case 0x1021:
                return aiParam::get_jump_high((aiJumpPar*)&m_input->m_par, m_stat);
            case 0x1022:
                return aiParam::get_jump_length((aiJumpPar*)&m_input->m_par, m_stat);
            case 0x1023:
                return aiParam::get_air_high(&m_input->m_chrIdx);
            case 0x1024:
                return aiParam::get_air_length(&m_input->m_chrIdx);
            case 0x102A:
                return g_aiMgr->m_areaBottom;
            case 0x102B:
                return g_aiMgr->m_areaTop;
            case 0x102C:
                return g_aiMgr->m_areaLeft;
            case 0x102D:
                return g_aiMgr->m_areaRight;
            }
        }
    } else {
        return ((float*)((u8*)vars + vars->m_varsOffset))[id - 0x2000];
    }
    return 0.0f;
}

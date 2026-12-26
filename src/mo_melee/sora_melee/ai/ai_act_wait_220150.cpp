// BYTES: the distance test uses the three-register vector subtraction (see Vec3fSub in mt/mt_vector.h).
#define MT_VEC3F_SUB_COMPACT
#define MT_VEC3F_SUB_COMPACT_ASCENDING
#include <ai/ai_act.h>
#include <ai/ai_cl_block.h>
#include <ai/ai_input.h>
#include <ai/ai_mgr.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <nw4r/math/math_arithmetic.h>
#include <so/controller/so_controller_impl.h>
#include <types.h>

void aiAct::act_m_wait_init() {
    randi(100);
    m_unkD4[0] = randi(31) + 10;
}

void aiAct::act_m_wait(Vec2f* stick, ipPadButton* button) {
    if (m_stepFrame >= m_unkD4[0]) {
        set_id(0);
    }
}

void aiAct::act_d_wait_init() {
    int base;
    int range;
    int bonus;
    int prob;
    if (m_id == 0x3030) {
        base = 0x50;
        range = 0xa0;
        bonus = 0;
        prob = 0;
    } else if (m_id == 0x30e0) {
        base = 8;
        range = 0xc;
        bonus = 0;
        prob = 0;
    } else if (m_input->m_md == 1) {
        base = 5;
        range = 0x14;
        bonus = 0;
        prob = 0;
    } else {
        base = 10;
        range = 0x1e;
        bonus = 0;
        prob = 0;
    }
    int extra = randi(100) < prob ? bonus : 0;
    extra += randi(range + 1);
    m_unkD4[0] = base + extra;
    m_unkD4[1] = 0;
}

// The length of a vector from its squared length (0 for a denormal). HYPOTHESIS: the same inline as in ai_act.cpp.
static inline float aiLengthOf(float lengthSq) {
    float length;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}

void aiAct::act_d_wait(Vec2f* stick, ipPadButton* button) {
    int isNear = 0;
    if (m_stat->m_flags & 1) {
        set_id(0);
        return;
    }
    m_input->m_target.m_idx = m_input->get_near_target(NULL, 0);
    switch (m_step) {
        case 0: {
            m_unk0[0] = 0.0f;
            m_unk0[7] = 0.0f;
            m_unk0[1] = 1.0f;
            m_unk0[2] = 0.0f;
            m_unk0[3] = 0.0f;
            if (m_input->m_cpuType == 4 || m_input->m_cpuType == 5) {
                m_unk0[6] = 8.0f * randf();
            } else {
                m_unk0[6] = 5.0f + 30.0f * randf();
            }
            m_unk0[8] = -1.0f;
            int sides = 0;
            if (m_stat->get_range_floor(1.0f, &m_stat->m_pos) >= 20.0f) {
                sides |= 1;
            }
            if (m_stat->get_range_floor(-1.0f, &m_stat->m_pos) >= 20.0f) {
                sides |= 2;
            }
            if (sides != 0) {
                if ((sides & 3) == 3u) {
                    m_unk0[5] = randf() - 0.5f;
                } else {
                    m_unk0[5] = (sides & 1) ? 1.0f : -1.0f;
                }
                m_unk0[4] = 4.0f + 28.0f * randf();
            } else {
                m_unk0[4] = -1.0f;
            }
            m_step++;
            break;
        }
    }
    switch (m_id) {
        case 0x3030:
            if (m_stat->m_flags & 4) {
                m_stepFrame = m_unkD4[0];
            } else if (m_unkD4[1] == 0) {
                if (m_stat->chk_stat_gr_free()) {
                    m_unk0[3] += 1.0f;
                    if (m_unk0[3] > 4.0f) {
                        m_unk0[3] = 0.0f;
                    } else {
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                        switch (m_stat->m_chrKind) {
                            case 0:
                            case 35:
                                stick->m_y = -1.0f;
                                break;
                        }
                    }
                } else {
                    m_unk0[3] = 0.0f;
                }
            }
            break;
        case 0x3040:
            if (!(m_stat->m_floor->m_flags & 0x20)) {
                if (m_stat->chk_stat_gr_free() && (m_stepFrame & 2)) {
                    stick->m_y = -0.7f;
                }
                break;
            }
        case 0x3080:
            if (m_unk0[4] > 0.0f) {
                m_unk0[4] -= 1.0f;
                if (m_unk0[4] <= 6.0f) {
                    stick->m_x = m_unk0[5] > 0.0f ? 1.0f : -1.0f;
                }
            }
            break;
        case 0x30E0:
            stick->m_x = 0.6f * m_stat->m_lr;
            break;
    }
    if (m_unk0[0] < 2.5f && m_input->m_par.m_rank >= 20) {
        aiWeaponMark* mark = m_stat->getMarkWeapon();
        if (mark != NULL && mark->m_hitFrames >= 0) {
            switch (m_id) {
                case 0x3030:
                    if (mark->m_hitFrames < 30) {
                        m_stepFrame = m_unkD4[0] + 100;
                    }
                    break;
                default: {
                    u32 reflect = chkUseReflector(mark->m_weapon);
                    aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
                    switch (target->m_chrKind) {
                        case 10:
                        case 26:
                            if (target->chk_chr_stat(1, -1)) {
                                reflect = 0;
                            }
                            break;
                    }
                    if (m_unk0[1] > 0.0f) {
                        if (mark->m_hitFrames > 12 && mark->m_hitFrames < 24) {
                            if (m_unk0[1] >= 3.5f) {
                                if (m_stat->chk_stat_gr_free()) {
                                    float rate = 0.00125f * m_input->m_par.m_rank;
                                    if (reflect != 0) {
                                        rate *= 0.75f;
                                    }
                                    if (randf() < rate) {
                                        stick->m_x = m_stat->m_lr;
                                        stick->m_y = 1.0f;
                                        // BYTES: read as an unsigned byte here (its own register; the other rank reads share one variable).
                                        u8 rank = m_input->m_par.m_rank;
                                        if (randf() < 0.008f * static_cast<s8>(rank)) {
                                            m_nextId = randf() < 0.4f ? 0x80 : 0x51;
                                        } else {
                                            m_nextId = 0x52;
                                        }
                                        m_input->m_unk8A = 3;
                                        set_id(0);
                                        return;
                                    }
                                }
                                if (m_input->m_par.m_rank >= 35) {
                                    switch (m_stat->m_chrKind) {
                                        case 10:
                                        case 26:
                                            if (m_stat->chk_transition(8) && (m_reflectUse & 0x60) == 0x20) {
                                                int limit = 14;
                                                int hitFrames = mark->m_hitFrames;
                                                if (m_stat->m_chrKind == 10) {
                                                    limit = 20;
                                                }
                                                if (hitFrames >= limit) {
                                                    m_unk0[2] = 2.0f;
                                                    setReflectDone();
                                                    stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                                                    stick->m_y = 0.0f;
                                                    m_unk0[0] = 2.0f;
                                                }
                                                break;
                                            }
                                        default:
                                            if (m_stat->chk_transition(1) && (reflect & 0x40)) {
                                                m_unk0[2] = 1.0f;
                                                setReflectDone();
                                                switch (m_stat->m_chrKind) {
                                                    case 12:
                                                        m_unk0[0] = 20.0f;
                                                        break;
                                                    case 23:
                                                        stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                                                        stick->m_y = 0.0f;
                                                        m_unk0[0] = 20.0f;
                                                        break;
                                                    default:
                                                        stick->m_x = 0.0f;
                                                        stick->m_y = -1.0f;
                                                        m_unk0[0] = 40.0f;
                                                        break;
                                                }
                                            }
                                            break;
                                    }
                                }
                                m_unk0[1] = -1.0f;
                            } else {
                                m_unk0[1] += 1.0f;
                            }
                        } else {
                            m_unk0[1] = 1.0f;
                        }
                    }
                    if (mark->m_hitFrames <= 24) {
                        int extra = 0;
                        int minFrames = 0;
                        isNear = 1;
                        Vec3f* velocity = &mark->m_weapon->m_velocity;
                        float speed = aiLengthOf(velocity->m_z * velocity->m_z +
                                                 (velocity->m_x * velocity->m_x + velocity->m_y * velocity->m_y));
                        int frames = (int)speed > 3 ? (int)speed : 3;
                        frames = frames < 6 ? frames : 6;
                        s8 rank = m_input->m_par.m_rank;
                        if (rank > 20 && randf() < 0.7f * (0.01f * rank)) {
                            frames = 3;
                        } else {
                            rank = m_input->m_par.m_rank;
                            frames += (int)(12.0f * (0.01f * (110 - rank)) * randf());
                        }
                        if (reflect & 0x20) {
                            switch (m_stat->m_chrKind) {
                                case 0:
                                case 23:
                                    extra = 6;
                                    minFrames = 4;
                                    break;
                                case 10:
                                case 26:
                                    reflect = 0;
                                    break;
                            }
                        } else {
                            switch (m_stat->m_chrKind) {
                                case 2:
                                case 41:
                                    extra = 8;
                                    break;
                            }
                        }
                        if (mark->m_hitFrames < frames + extra && m_unk0[0] < 2.5f) {
                            if ((reflect & 0x20) && m_input->m_par.m_rank >= 35 && mark->m_hitFrames > minFrames &&
                                m_stat->chk_transition(8) && m_stat->chk_transition(1)) {
                                setReflectDone();
                                switch (m_stat->m_chrKind) {
                                    case 0:
                                        stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                                        stick->m_y = 0.0f;
                                        m_unk0[0] = 8.0f;
                                        m_unk0[2] = 1.0f;
                                        break;
                                    case 13:
                                        m_unk0[0] = 8.0f;
                                        m_unk0[2] = 1.0f;
                                        break;
                                    case 10:
                                    case 26:
                                        m_unk0[2] = 2.0f;
                                        stick->m_x = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 1.0f : -1.0f;
                                        stick->m_y = 0.0f;
                                        m_unk0[0] = 2.0f;
                                        break;
                                    default:
                                        stick->m_x = 0.0f;
                                        stick->m_y = -1.0f;
                                        m_unk0[0] = 30.0f;
                                        m_unk0[2] = 1.0f;
                                        break;
                                }
                            } else if (!(m_input->m_unk116 & 0x220)) {
                                float r = randf();
                                u16 id = 0x52;
                                if (r < 0.15f) {
                                    id = 0x55;
                                } else if (r < 0.4f && (m_input->m_unk116 & 2)) {
                                    id = 0x1072;
                                }
                                m_input->change_md(1, &aiChrIdx(), id, 0);
                                m_nextId = 1;
                                return;
                            } else if (m_stat->chk_transition(0x30)) {
                                switch (m_stat->m_chrKind) {
                                    case 2:
                                    case 41:
                                        if ((mark->m_weapon->m_flags & 0x10) && m_unk0[8] < 0.0f && mark->m_hitFrames >= 8 &&
                                            mark->m_hitFrames < 16 &&
                                            m_stat->m_lr * (mark->m_weapon->m_pos.m_x - m_stat->m_pos.m_x) > 10.0f &&
                                            m_stat->chk_stat_gr_free()) {
                                            m_unk0[8] = 1.0f;
                                            s8 rank = m_input->m_par.m_rank;
                                            if (randf() < 0.003f * rank) {
                                                float y = mark->m_weapon->m_pos.m_y;
                                                float speedY = mark->m_weapon->m_velocity.m_y;
                                                int n = mark->m_hitFrames - 1;
                                                float height = aiParam::get_height(&m_input->m_chrIdx);
                                                float range = 1.5f * m_stat->m_scale.m_y + 0.8f * mark->m_weapon->m_radius;
                                                for (; n > 0; n--) {
                                                    y += speedY;
                                                    speedY += mark->m_weapon->m_acceleration.m_y;
                                                }
                                                if (y < 0.28f * height + range && y > 0.28f * height - range) {
                                                    m_unk0[2] = 4.0f;
                                                    m_unk0[7] = 0.0f;
                                                    m_unk0[0] = 20.0f;
                                                    break;
                                                }
                                                if (y < 0.58f * height + range && y > 0.58f * height - range) {
                                                    m_unk0[2] = 3.0f;
                                                    m_unk0[7] = 0.0f;
                                                    m_unk0[0] = 20.0f;
                                                    break;
                                                }
                                            }
                                        }
                                    default:
                                        if (mark->m_hitFrames < frames) {
                                            int dir = 0;
                                            switch (mark->m_weapon->getWnKind()) {
                                                case 0x4D:
                                                case 0x66: {
                                                    Vec3f* velocity = &mark->m_weapon->m_velocity;
                                                    float speed = aiLengthOf(velocity->m_z * velocity->m_z +
                                                                             (velocity->m_x * velocity->m_x + velocity->m_y * velocity->m_y));
                                                    float dist;
                                                    if (speed > 0.01f) {
                                                        dist = (mark->m_weapon->m_pos.m_x + 30.0f * mark->m_weapon->m_velocity.m_x) - m_stat->m_pos.m_x;
                                                    } else {
                                                        dist = mark->m_weapon->m_pos.m_x - m_stat->m_pos.m_x;
                                                    }
                                                    if (5.0f + __fabsf(dist) > mark->m_weapon->m_radius || m_stat->m_unkDC < 30.0f) {
                                                        dir = dist < 0.0f ? 2 : 3;
                                                        if (m_stat->get_range_floor(dir == 2 ? 1.0f : -1.0f, &m_stat->m_pos) < 20.0f) {
                                                            dir = 0;
                                                        }
                                                    }
                                                    break;
                                                }
                                                case 0x29:
                                                case 0x2A:
                                                    dir = m_stat->get_lr_tgt(&m_input->m_target) > 0.0f ? 2 : 3;
                                                    break;
                                                default: {
                                                    switch (mark->m_weapon->getItKind()) {
                                                        case 0x8:
                                                        case 0x34:
                                                        case 0x43:
                                                            if (randf() < 0.6f) {
                                                                m_input->change_md(1, &aiChrIdx(), randf() < 0.8f ? 0x52 : 0x80, 0);
                                                                m_nextId = 1;
                                                                return;
                                                            }
                                                            break;
                                                    }
                                                    float r = randf();
                                                    if (mark->m_weapon->m_type == 3) {
                                                        r *= 0.82f;
                                                    }
                                                    Vec3f* velocity = &mark->m_weapon->m_velocity;
                                                    float speed = aiLengthOf(velocity->m_z * velocity->m_z +
                                                                             (velocity->m_x * velocity->m_x + velocity->m_y * velocity->m_y));
                                                    if (speed < 0.1f) {
                                                        if (randf() < 0.15f) {
                                                            m_input->change_md(1, &aiChrIdx(), 0x52, 0);
                                                            m_nextId = 1;
                                                            return;
                                                        }
                                                        r = 0.5f;
                                                    } else if (speed < 1.5f) {
                                                        r *= 0.6f;
                                                        r += 0.4f;
                                                    }
                                                    if (r < 0.4f) {
                                                        dir = 1;
                                                    } else if (r < 0.8f) {
                                                        dir = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 2 : 3;
                                                    }
                                                    break;
                                                }
                                            }
                                            s8 rank = m_input->m_par.m_rank;
                                            if (randf() < 0.008f * (100 - rank)) {
                                                dir = 0;
                                            }
                                            if (g_aiMgr->m_stageKind == 0x1F && mark->m_weapon->m_type == 2) {
                                                if (__fabsf(mark->m_weapon->m_velocity.m_y) < 0.3f) {
                                                    dir = 0;
                                                } else {
                                                    dir = m_stat->m_pos.m_x < mark->m_weapon->m_pos.m_x ? 2 : 3;
                                                }
                                            }
                                            if (dir == 0) {
                                                if (m_stat->m_unkDC < 25.0f || !(mark->m_weapon->m_flags & 0x10) ||
                                                    !m_stat->chk_transition(0x20) || !(m_input->m_unk116 & 0x20)) {
                                                    float r = randf();
                                                    if (r < 0.4f) {
                                                        dir = 1;
                                                    } else if (r < 0.6f) {
                                                        dir = 2;
                                                    } else {
                                                        dir = 3;
                                                    }
                                                    if (m_stat->m_lr < 0.0f) {
                                                        switch (dir) {
                                                            case 2:
                                                                dir = 3;
                                                                break;
                                                            case 3:
                                                                dir = 2;
                                                                break;
                                                        }
                                                    }
                                                }
                                            } else if (!m_stat->chk_transition(0x10)) {
                                                dir = 0;
                                            }
                                            m_unk0[2] = 0.0f;
                                            m_unk0[0] = dir == 0 ? 20.0f : 6.0f;
                                            if (dir == 0 && g_aiMgr->m_stageKind == 0x1F && mark->m_weapon->m_type == 2 &&
                                                m_stat->m_lr * (mark->m_weapon->m_pos.m_x - m_stat->m_pos.m_x) > 0.0f &&
                                                (m_input->m_unk116 & 2) && randf() < 0.4f) {
                                                m_unk0[2] = 2.0f;
                                                m_unk0[0] = 3.0f;
                                            }
                                            switch (dir) {
                                                case 1:
                                                    stick->m_y = -1.0f;
                                                    break;
                                                case 2:
                                                    m_unk0[7] = m_stat->get_range_floor(1.0f, &m_stat->m_pos) > 15.0f ? 1.0f : -1.0f;
                                                    break;
                                                case 3:
                                                    m_unk0[7] = m_stat->get_range_floor(-1.0f, &m_stat->m_pos) > 15.0f ? -1.0f : 1.0f;
                                                    break;
                                            }
                                        }
                                        break;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
    if (m_unk0[0] > 0.5f) {
        if (m_stepFrame > m_unkD4[0] - 5) {
            m_stepFrame = m_unkD4[0] - 5;
        }
        if (m_unk0[2] > 2.5f) {
            aiWeaponMark* mark = m_stat->getMarkWeapon();
            stick->m_x = 0.0f;
            if (mark == NULL || mark->m_hitFrames < 0) {
                m_unk0[0] = 1.0f;
            } else if (m_unk0[2] > 3.5f) {
                stick->m_y = -1.0f;
            }
        } else if (m_unk0[2] > 1.5f) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
        } else if (m_unk0[2] > 0.5f) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
        } else {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
        }
        m_unk0[0]--;
        if (nw4r::math::FAbs(m_unk0[7]) > 0.1f) {
            if (__fabsf(m_stat->m_ipBuf.getStick(0).m_x) > 0.1f) {
                stick->m_x = 0.0f;
            } else {
                stick->m_x = m_unk0[7];
                m_unk0[7] = 0.0f;
            }
        }
        return;
    }
    m_unk0[7] = 0.0f;
    if (m_stepFrame >= m_unkD4[0]) {
        if (m_id == 0x3030) {
            if (!(m_stat->m_flags & 4) && m_stepFrame < m_unkD4[0] + 50) {
                float range = m_input->m_par.m_workF14[1];
                if (m_stat->get_distance(0.0f, &m_input->m_target) > range) {
                    m_stepFrame = m_unkD4[0] - 1;
                    return;
                }
            }
            m_stepFrame = m_unkD4[0] - 1;
            if (!(m_stat->m_ipBuf.getButton(0) & soController::getButtonMask(soController::Pad_Button_Guard))) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
            }
            if (m_stat->m_flags & 8) {
                return;
            }
        }
        set_id(0);
        m_prevId = 0;
        return;
    }
    bool zones = g_aiMgr->m_unk35A != 0 || g_aiMgr->m_unk35C != 0;
    if (!zones || !m_stat->chkDangerZoneAway()) {
        if (m_input->m_cpuType == 21) {
            return;
        }
        aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
        float range;
        if (m_input->m_md == 1) {
            float workRange = m_input->m_par.m_workF14[1];
            range = 0.9f * workRange;
        } else {
            range = m_input->m_par.m_workF14[0];
        }
        Vec3f diff = m_stat->m_pos - target->m_pos;
        if (diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y) > range * range || isNear != 0) {
            bool turn = false;
            float lr = m_stat->get_lr_tgt(&m_input->m_target);
            if (m_stat->m_chrKind == 25 && m_id == 0x3030) {
                if (m_stat->get_range_floor(-m_stat->m_lr, &m_stat->m_pos) < 30.0f &&
                    m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) > 30.0f) {
                    turn = true;
                }
            } else if (lr * m_stat->m_lr < 0.0f) {
                switch (m_id) {
                    case 0x3080:
                    case 0x30E0:
                        break;
                    default:
                        turn = true;
                        break;
                }
            }
            if (m_unkD4[1] >= 4) {
                if (!(button->m_mask & soController::getButtonMask(soController::Pad_Button_Special))) {
                    stick->m_x = lr * (0.25f * (8.0f - m_unkD4[1]));
                }
                m_unkD4[1]++;
                if (m_unkD4[1] >= 8) {
                    m_unkD4[1] = 0;
                }
            } else if (turn) {
                m_unkD4[1]++;
            } else {
                m_unkD4[1] = 0;
            }
            return;
        }
    }
    if (m_unk0[6] > 0.0f) {
        m_unk0[6] -= m_id == 0x3030 ? 5.0f : 1.0f;
    } else if (m_id == 0x3030) {
        if (randf() < 0.2f && !(m_input->m_unk116 & 0x10)) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
            set_id(0);
        } else {
            m_stepFrame = m_unkD4[0];
        }
    } else if ((m_input->m_md != 1 && m_id == 0x3010) || (m_input->m_cpuType == 4 || m_input->m_cpuType == 5)) {
        if (randf() < 0.5f || !m_stat->chkEnableAway((aiJumpPar*)&m_input->m_par)) {
            m_input->change_md(2, &aiChrIdx(), 0x21, 0);
        } else {
            m_input->change_md(5, &aiChrIdx(), 0, 0);
        }
        m_nextId = 1;
    } else {
        set_id(0);
    }
}

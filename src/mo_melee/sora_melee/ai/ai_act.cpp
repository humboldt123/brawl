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
    float* p = m_unk0;
    int n = 24;
    while (n-- > 0) {
        *p++ = 0.0f;
    }
    s16* q = m_unkD4;
    n = 4;
    while (n-- > 0) {
        *q++ = 0;
    }
    m_input = input;
    m_stat = stat;
    m_id = m_prevId = m_unk7A = m_nextId = 0;
    m_unk80 = 0;
    m_unk64 = NULL;
    m_script = NULL;
    m_unk68 = m_unk6C = NULL;
    m_unk81 = 0;
    m_reflectUse = 0;
    m_unk84 = 0.0f;
    m_unk88 = Vec2f(0.0f, 0.0f);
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
    m_unkB0 = m_unkBC = m_unkC8 = NULL;
    m_lr = 1.0f;
    m_goalPos.m_x = m_goalPos.m_y = m_goalEdgeL.m_x = m_goalEdgeL.m_y = m_goalEdgeR.m_x = m_goalEdgeR.m_y = 0.0f;
    m_goalUnk48 = m_viaUnk48 = m_unk10C = 0;
    m_goalJointId = m_viaJointId = m_unk108 = 0;
    m_unk110 = 0.0f;
}

aiAct::~aiAct() { }

void aiAct::script_reload(void* script) {
    act_change(0, &aiChrIdx(), 0, 0);
    m_script = static_cast<tag_AI_SCRIPT_PACK*>(script);
}

void aiAct::update(Vec2f* stick, ipPadButton* button) {
    bool swingWait = false;
    if (m_goalJointId != 0) {
        AiClBlock* goal = g_aiMgr->search_blk1(&m_goalJointId);
        if (goal != NULL) {
            if (goal->m_flags & 0x8000) {
                m_goalPos.m_x += goal->m_unk10;
                m_goalPos.m_y += goal->m_unk14;
                m_goalEdgeL.m_x += goal->m_unk10;
                m_goalEdgeL.m_y += goal->m_unk14;
                m_goalEdgeR.m_x += goal->m_unk10;
                m_goalEdgeR.m_y += goal->m_unk14;
            }
        } else {
            m_goalJointId = 0;
        }
    }
    if (m_reflectDone != 0 && --m_reflectDone == 0) {
        m_reflectRate += 0.5f;
        if (m_reflectRate > 1.0f) {
            m_reflectRate = 1.0f;
        }
    }
    if (!(m_stat->m_flags & 1)) {
        m_defendAirRate = 0.0f;
    }
    if (m_id == 0) {
        return;
    }
    if (m_stat->m_flags & 0x1000000) {
        switch (m_id & 0xF000) {
            case 0:
            case 0x1000:
            case 0x2000:
            case 0x3000:
                return;
        }
    }
    if (m_unk90 != 0) {
        int wait = 0;
        switch (m_unk90) {
            case 1:
                wait = m_stat->m_flags & 1;
                break;
            case 2:
                wait = !m_stat->chk_stat_gr_free();
                break;
        }
        if (wait) {
            if (m_unk91 & 1) {
                stick->m_x = m_stat->get_lr_tgt(&m_input->m_target);
            } else if (m_unk91 & 2) {
                stick->m_x = m_stat->m_pos.m_x > m_goalPos.m_x ? -1.0f : 1.0f;
            }
            goto end;
        }
        m_unk90 = 0;
    }
    if (m_unkB0) {
        (this->*m_unkB0)(stick, button);
    }
    if (m_unk64 != NULL) {
        tag_AI_SCRIPT_CMD* cmd = m_unk68;
        tag_AI_SCRIPT_CMD* ret = NULL;
        while (cmd != NULL) {
            switch (cmd->m_type) {
                case 0:
                    if (m_nextId == 0) {
                        switch (m_id) {
                            case 0x10A0:
                            case 0x1140:
                                m_input->m_unk58 = 0;
                                break;
                        }
                    }
                    set_id(0);
                    ret = NULL;
                case 4:
                    cmd = ret;
                    ret = NULL;
                    break;
                case 0x14:
                    m_unk68 = cmd = m_unk6C;
                    m_stepFrame++;
                    continue;
                case 1:
                    m_unk0[cmd->m_args[0]] = get_script_value(cmd->m_args[1], 0);
                    break;
                case 2:
                    m_unk0[cmd->m_args[0]] = get_script_value(cmd->m_args[1], 0);
                    m_unk0[cmd->m_args[0] + 1] = get_script_value(cmd->m_args[1], 1);
                    break;
                case 3:
                    m_unk68 = m_unk6C = (tag_AI_SCRIPT_CMD*)((u8*)cmd + cmd->m_size);
                    break;
                case 5:
                case 0x1C:
                    if (cmd->m_numArgs == 0) {
                        tag_AI_SCRIPT_CMD* label = cmd;
                        while (true) {
                            if (label->m_type == 3) {
                                break;
                            }
                            label = (tag_AI_SCRIPT_CMD*)((u8*)label + label->m_size);
                        }
                        m_unk68 = m_unk6C = (tag_AI_SCRIPT_CMD*)((u8*)label + label->m_size);
                        m_step++;
                        m_stepFrame = -1;
                    } else {
                        tag_AI_SCRIPT_CMD* label = (tag_AI_SCRIPT_CMD*)((u8*)m_unk64 + m_unk64->m_cmdOffset);
                        int step = -1;
                        while (true) {
                            while (true) {
                                if (label->m_type == 3) {
                                    break;
                                }
                                label = (tag_AI_SCRIPT_CMD*)((u8*)label + label->m_size);
                            }
                            step++;
                            if (label->m_numArgs != 0 && (u32)label->m_args[0] == (u32)cmd->m_args[0]) {
                                break;
                            }
                            label = (tag_AI_SCRIPT_CMD*)((u8*)label + label->m_size);
                        }
                        if (cmd->m_type == 5) {
                            m_step = step;
                            m_stepFrame = -1;
                            m_unk68 = m_unk6C = (tag_AI_SCRIPT_CMD*)((u8*)label + label->m_size);
                        } else {
                            ret = cmd;
                            cmd = label;
                        }
                    }
                    break;
                case 6:
                case 7: {
                    int result = if_chk(cmd);
                    tag_AI_SCRIPT_CMD* next = cmd;
                    while (true) {
                        next = (tag_AI_SCRIPT_CMD*)((u8*)next + next->m_size);
                        if (!(next->m_type == 0x16 || next->m_type == 0x17 || next->m_type == 0x18 || next->m_type == 0x19)) {
                            break;
                        }
                        int chk = if_chk(next);
                        if (next->m_type == 0x16 || next->m_type == 0x17) {
                            result = result || chk;
                        } else {
                            result = result && chk;
                        }
                    }
                    if (result) {
                        cmd = next;
                        continue;
                    }
                    cmd = cmd->if_skip();
                    break;
                }
                case 8:
                    cmd = cmd->if_skip();
                    break;
                case 0xA:
                    stick->m_x += m_stat->m_lr * get_script_value(cmd->m_args[0], 0);
                    if (cmd->m_numArgs >= 2) {
                        stick->m_y += get_script_value(cmd->m_args[1], 0);
                    }
                    break;
                case 0x1F:
                    stick->m_x += get_script_value(cmd->m_args[0], 0);
                    if (cmd->m_numArgs >= 2) {
                        stick->m_y += get_script_value(cmd->m_args[1], 0);
                    }
                    break;
                case 0x32:
                    if (cmd->m_numArgs == 0) {
                        stick->m_x = stick->m_y = 0.0f;
                    } else if (cmd->m_args[0] == 0) {
                        stick->m_x = 0.0f;
                    } else {
                        stick->m_y = 0.0f;
                    }
                    break;
                case 0xB:
                    if (cmd->m_args[0] & 1) {
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
                    }
                    if (cmd->m_args[0] & 2) {
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                    }
                    if (cmd->m_args[0] & 4) {
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                    }
                    if (cmd->m_args[0] & 8) {
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Jump);
                    }
                    break;
                case 0xC:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] += get_script_value(cmd->m_args[i], 0);
                    }
                    break;
                case 0xD:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] -= get_script_value(cmd->m_args[i], 0);
                    }
                    break;
                case 0xE:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] *= get_script_value(cmd->m_args[i], 0);
                    }
                    break;
                case 0xF:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] /= get_script_value(cmd->m_args[i], 0);
                    }
                    break;
                case 0x1E:
                    for (int i = 0; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[i]] = __fabsf(m_unk0[cmd->m_args[i]]);
                    }
                    break;
                case 0x10:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] += get_script_value(cmd->m_args[i], 0);
                        m_unk0[cmd->m_args[0] + 1] += get_script_value(cmd->m_args[i], 1);
                    }
                    break;
                case 0x11:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] -= get_script_value(cmd->m_args[i], 0);
                        m_unk0[cmd->m_args[0] + 1] -= get_script_value(cmd->m_args[i], 1);
                    }
                    break;
                case 0x12:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] *= get_script_value(cmd->m_args[i], 0);
                        m_unk0[cmd->m_args[0] + 1] *= get_script_value(cmd->m_args[i], 1);
                    }
                    break;
                case 0x13:
                    for (int i = 1; i < cmd->m_numArgs; i++) {
                        m_unk0[cmd->m_args[0]] /= get_script_value(cmd->m_args[i], 0);
                        m_unk0[cmd->m_args[0] + 1] /= get_script_value(cmd->m_args[i], 1);
                    }
                    break;
                case 0x15: {
                    float value;
                    if (cmd->m_numArgs < 2) {
                        value = 0.0f;
                    } else {
                        value = get_script_value(cmd->m_args[1], 0);
                    }
                    if (cmd->m_numArgs < 3) {
                        value += randf();
                    } else {
                        value += get_script_value(cmd->m_args[2], 0) * randf();
                    }
                    if (cmd->m_numArgs >= 5) {
                        if (randi(100) < get_script_value(cmd->m_args[4], 0)) {
                            value += get_script_value(cmd->m_args[3], 0);
                        }
                    }
                    m_unk0[cmd->m_args[0]] = value;
                    break;
                }
                case 0x1A:
                    m_stepFrame = get_script_value(cmd->m_args[0], 0);
                    break;
                case 0x1B: {
                    u16 id;
                    if (cmd->m_numArgs >= 1) {
                        id = cmd->m_args[0];
                    } else {
                        id = m_unk7A;
                    }
                    if (m_stat->ai_chk_useless_action(&m_input->m_par, &m_input->m_target, id, m_input->m_unk116, this) == 0) {
                        m_nextId = id;
                    }
                    swingWait = m_input->m_swingChr.m_idx >= 0;
                    set_id(0);
                    ret = NULL;
                    cmd = NULL;
                    break;
                }
                case 0x2A:
                    m_unk7A = get_c_req_id(cmd->m_args[0], NULL, NULL, NULL);
                    break;
                case 0x1D:
                case 0x27:
                case 0x31:
                    if (cmd->m_type == 0x31) {
                        if (m_stat->m_pos.m_x < 0.5f * (m_stat->m_floor->m_edgeL.m_x + m_stat->m_floor->m_edgeR.m_x)) {
                            m_goalPos.m_x = m_stat->m_floor->m_edgeL.m_x;
                            m_goalPos.m_y = m_stat->m_floor->m_edgeL.m_y;
                        } else {
                            m_goalPos.m_x = m_stat->m_floor->m_edgeR.m_x;
                            m_goalPos.m_y = m_stat->m_floor->m_edgeR.m_y;
                        }
                    } else {
                        get_return_goal(&m_goalPos.m_x, &m_goalPos.m_y, cmd->m_type == 0x27);
                    }
                    {
                        AiClBlock* goal = m_stat->m_floor;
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
                        m_viaJointId = 0;
                    }
                    m_unk0[cmd->m_args[0]] = m_goalPos.m_x;
                    m_unk0[cmd->m_args[0] + 1] = m_goalPos.m_y;
                    break;
                case 0x20:
                    if (m_stat->m_flags & 1) {
                        m_unk68 = cmd;
                        cmd = NULL;
                        m_unk90 = 1;
                    }
                    break;
                case 0x21:
                    if (!m_stat->chk_stat_gr_free() && m_stat->m_situation != 3) {
                        m_unk68 = cmd;
                        cmd = NULL;
                        m_unk90 = 2;
                    }
                    break;
                case 0x22:
                    m_unk94 = get_script_value(cmd->m_args[0], 0);
                    break;
                case 0x23:
                    m_unk98 = get_script_value(cmd->m_args[0], 0);
                    break;
                case 0x24:
                case 0x25:
                case 0x26:
                case 0x28:
                case 0x29:
                    switch (cmd->m_type) {
                        case 0x24:
                            m_unk0[cmd->m_args[0]] =
                                aiMgr::get_aiStat(&m_input->m_target)->calcArraiveFrameX(get_script_value(cmd->m_args[1], 0));
                            break;
                        case 0x25:
                            m_unk0[cmd->m_args[0]] =
                                aiMgr::get_aiStat(&m_input->m_target)->calcArraiveFrameY(get_script_value(cmd->m_args[1], 0));
                            break;
                        case 0x27:
                            break;
                        case 0x28:
                            m_unk0[cmd->m_args[0]] =
                                aiMgr::get_aiStat(&m_input->m_target)->calcArraivePosX(get_script_value(cmd->m_args[1], 0));
                            break;
                        case 0x29:
                            m_unk0[cmd->m_args[0]] =
                                aiMgr::get_aiStat(&m_input->m_target)->calcArraivePosY(get_script_value(cmd->m_args[1], 0));
                            break;
                        case 0x26:
                            m_unk0[cmd->m_args[0]] = m_stat->m_unkDC;
                            break;
                    }
                    break;
                case 0x2C: {
                    Vec2f vec;
                    vec.m_x = get_script_value(cmd->m_args[1], 0);
                    vec.m_y = get_script_value(cmd->m_args[2], 0);
                    m_unk0[cmd->m_args[0]] = vec.length();
                    break;
                }
                case 0x2D: {
                    Vec2f a;
                    a.m_x = get_script_value(cmd->m_args[1], 0);
                    a.m_y = get_script_value(cmd->m_args[2], 0);
                    Vec2f b;
                    b.m_x = get_script_value(cmd->m_args[3], 0);
                    b.m_y = get_script_value(cmd->m_args[4], 0);
                    if (a.lengthSq() <= 0.0001f || b.lengthSq() <= 0.0001f) {
                        float dot = 0.0f;
                        m_unk0[cmd->m_args[0]] = dot;
                    } else {
                        a.normalize();
                        b.normalize();
                        m_unk0[cmd->m_args[0]] = a.m_x * b.m_x + a.m_y * b.m_y;
                    }
                    break;
                }
                case 0x2E: {
                    Vec3f vec;
                    float scale = 1.0f;
                    if (cmd->m_numArgs >= 3) {
                        scale = get_script_value(cmd->m_args[2], 0);
                    }
                    m_stat->get_tgt_vector(scale * m_input->m_par.m_rankRate, &vec, &m_input->m_target);
                    m_unk0[cmd->m_args[0]] = vec.m_x;
                    m_unk0[cmd->m_args[1]] = vec.m_y;
                    break;
                }
                case 0x2F: {
                    u8 param;
                    get_c_req_id(m_unk7A, NULL, NULL, &param);
                    m_unk0[cmd->m_args[0]] = (s8)param + get_script_value(cmd->m_args[1], 0);
                    if (m_unk0[cmd->m_args[0]] < 0.2f) {
                        m_unk0[cmd->m_args[0]] = 0.2f;
                    }
                    break;
                }
                case 0x30:
                    m_input->swingChkSet(0);
                    break;
            }
            if (cmd != NULL) {
                cmd = (tag_AI_SCRIPT_CMD*)((u8*)cmd + cmd->m_size);
            }
        }
    } else if (!m_unkBC) {
        set_id(0);
    } else {
        (this->*m_unkBC)(stick, button);
    }
    if (m_unkC8) {
        (this->*m_unkC8)(stick, button);
    }
    m_stepFrame++;
end:
    if (m_unk94 > 0 && --m_unk94 == 0) {
        set_id(0);
    }
    if (m_unk98 >= 0.0f) {
        if (m_stat->m_unkC0 == 2 || m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) <= m_unk98) {
            set_id(0);
        }
    }
    if (m_id == 0) {
        u16 next = m_nextId;
        if (next != 0) {
            if (next != 1) {
                act_change(0, &aiChrIdx(), 0, 0);
                act_change(m_nextId, &aiChrIdx(), 0, 0);
                if (swingWait) {
                    switch (next & 0x7FF0) {
                        case 0x6030:
                        case 0x6040:
                            if (m_input->m_par.chkCmdRevise(ai_act_id2cmd((actId)next))) {
                                m_input->swingChkSet(1);
                            }
                            break;
                    }
                }
            } else {
                m_nextId = 0;
            }
        } else {
            act_change(0, &aiChrIdx(), 0, 0);
            if (m_input->m_unk111) {
                m_input->change_md(m_input->m_md, &m_input->m_target, 0, 0);
            } else {
                m_input->change_md(m_input->m_md, &aiChrIdx(), 0, 0);
            }
        }
    } else if (!(m_stat->m_flags & 1)) {
        float edge;
        if (m_stat->m_lr > 0.0f) {
            edge = m_stat->m_floor->m_edgeR.m_x;
        } else {
            edge = m_stat->m_floor->m_edgeL.m_x;
        }
        float dist = m_stat->m_pos.m_x - edge;
        if (m_stat->m_status == 1 && __fabsf(m_unk88.m_x) > 0.4f && __fabsf(m_unk84 - dist) < 0.01f) {
            m_unk81++;
            if (m_unk81 >= 3) {
                act_change(0x10, &aiChrIdx(), 0, 0);
                m_unkD4[0] = 4;
            }
        } else {
            m_unk81 = 0;
        }
        m_unk88 = *stick;
        m_unk84 = dist;
    }
}

void aiAct::act_change(u16 id, aiChrIdx* target, u16 next, u8 unk) {
    if (m_id == id) {
        if (!aiChrIdx::IsValid(target) || m_input->m_target.m_idx == target->m_idx) {
            return;
        }
    }
    switch (id) {
        case 0x21:
        case 0x31: {
            float range = m_input->m_par.m_workF14[0];
            aiStat* stat = m_stat;
            if (stat->get_range_floor(-stat->get_lr_tgt(&m_input->m_target), &stat->m_pos) < range) {
                if (m_stat->chkEnableAway((aiJumpPar*)&m_input->m_par) == true) {
                    m_input->change_md(5, &aiChrIdx(), 0, 0);
                    return;
                }
                id = randf() < 0.7f ? 0x80 : 0x71;
            }
            break;
        }
        case 0x72: {
            float range = m_input->m_par.m_workF14[1];
            if (m_stat->get_range_floor(-m_stat->m_lr, &m_stat->m_pos) < 0.5f * range) {
                range = m_input->m_par.m_workF14[1];
                if (m_stat->get_range(0.0f, &m_input->m_target) < 0.5f * range) {
                    if (randf() < 0.8f) {
                        id = 0x71;
                    }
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
    if (id != 0) {
        id = get_c_req_id(id, &m_unk92, &m_unk93, NULL);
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
                            aiWeaponMgr* mgr = g_aiMgr->m_weaponMgr;
                            if (mgr->search1(aiChrIdx::GetPlayerNo(&m_input->m_chrIdx), 0x16) > 0) {
                                aiWeapon* weapon = mgr->enum_searched();
                                if (weapon != NULL) {
                                    float dist = m_stat->m_lr * (weapon->m_pos.m_x - m_stat->m_pos.m_x);
                                    if (id == 0x71) {
                                        if (dist < 40.0f && dist > 20.0f) {
                                            id = 0x72;
                                        }
                                    } else {
                                        if (dist > -40.0f && dist < -20.0f) {
                                            id = 0x71;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
                break;
        }
        if (id == 0) {
            if (m_input->m_unk111) {
                m_input->change_md(m_input->m_md, &m_input->m_target, 0, 0);
            } else {
                m_input->change_md(m_input->m_md, &aiChrIdx(), 0, 0);
            }
            return;
        }
    }
    set_id(id);
    if (id != 0 && aiChrIdx::IsValid(target)) {
        m_input->m_target = *target;
    }
    m_nextId = next;
    m_unk7A = 0;
    m_unk80 = unk;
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
    m_unkB0 = m_unkBC = m_unkC8 = NULL;
    if (m_id == 0) {
        return;
    }
    if (m_stat->m_chrKind == 0xE && m_id == 0x6039) {
        m_unkBC = &aiAct::act_c_g_blow_f_sheik;
        return;
    }
    tag_AI_SCRIPT* script = m_script->get_script(static_cast<tag_AI_SCRIPT_PACK*>(g_aiMgr->m_unk134), m_id);
    if (script != NULL && script->m_numVars <= 24) {
        m_unk64 = script;
        m_unk68 = m_unk6C = (tag_AI_SCRIPT_CMD*)((u8*)script + script->m_cmdOffset);
        if (script->m_numVars != 0) {
            gfMemFill(m_unk0, 0, script->m_numVars * sizeof(float));
        }
    }
    switch (m_id) {
        case 0x10A0:
            m_unkC8 = &aiAct::act_a_meteo_aft;
            break;
    }
    switch (m_stat->m_chrKind) {
        case 1:
            break;
        case 0:
        case 2:
        case 7:
        case 0xF:
        case 0x10:
        case 0x29:
            switch (m_id) {
                case 0x2010:
                case 0x2040:
                    m_unkC8 = &aiAct::act_r_jump_aft_shot;
                    break;
            }
            break;
    }
    if (m_unk64 != NULL) {
        return;
    }
    switch (m_id & 0x7FF0) {
        case 0x10:
            act_m_wait_init();
            m_unkBC = &aiAct::act_m_wait;
            break;
        case 0x90:
            m_unkBC = &aiAct::act_m_stroll;
            break;
        case 0x10F0:
            m_unkC8 = &aiAct::act_a_meteo_aft;
            m_unkBC = &aiAct::act_a_ambush;
            break;
        case 0x1100:
            m_unkBC = &aiAct::act_a_goro;
            break;
        case 0x1150:
            m_unkBC = &aiAct::act_a_brk_wall;
            break;
        case 0x3010:
        case 0x3030:
        case 0x3040:
        case 0x3050:
        case 0x3080:
        case 0x30E0:
            act_d_wait_init();
            m_unkBC = &aiAct::act_d_wait;
            break;
        case 0x3060:
            m_unkBC = &aiAct::act_d_air_sway;
            break;
        case 0x2050:
            m_unkBC = &aiAct::act_r_fall;
            break;
        case 0x2060:
            m_unkBC = &aiAct::act_r_dfjump;
            break;
        default:
            set_id(0);
            break;
    }
}

void aiAct::set_id(u16 id) {
    if (m_id != 0) {
        m_prevId = m_id;
    }
    m_id = id;
    m_input->swingChkReset(0);
}

u16 aiAct::get_c_req_id(u16 id, u8* hold, u8* mode, u8* param) {
    int group;
    bool isKind30 = false;
    u8 cmdHold = 0;
    u8 cmdMode = 0;
    s8 cmdParam = 0;
    aiStat* stat;
    s8 rank;
    aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
    if (target->m_chrKind == 0x30) {
        isKind30 = true;
    }
    switch (m_input->m_cpuType) {
        case 0x13:
            m_input->m_par.set_disable_cmd(7);
            m_input->m_par.set_disable_cmd(0x12);
            break;
        case 0x14:
            if (m_stat->m_lr * m_stat->get_lr_tgt(&m_input->m_target) > 0.0f && randf() < 0.75f) {
                switch (id & 0x7FF0) {
                    case 0x6010:
                        id = 0x603B;
                        break;
                    case 0x6020:
                        id = 0x6049;
                        break;
                }
            }
            break;
        case 0x1C:
            switch (m_stat->m_chrKind) {
                case 0xD:
                    if (m_stat->chk_over_ground()) {
                        switch (id & 0x7FF0) {
                            case 0x6010:
                                id = 0x603B;
                                break;
                            case 0x6020:
                                id = 0x6049;
                                break;
                        }
                    }
                    break;
                case 0xE:
                    m_input->m_par.set_disable_cmd(0xA);
                    m_input->m_par.set_disable_cmd(0x15);
                    break;
            }
            break;
    }
    group = id & 0x7FF0;
    switch (group) {
        case 0x6010:
        case 0x6020:
            switch (m_stat->m_chrKind) {
                case 0x0:
                case 0x7:
                case 0xF:
                case 0x10: {
                    float high = (target->m_center.m_y + 8.0f * m_stat->m_speed.m_y) - (m_stat->m_center.m_y + 5.0f * m_stat->m_speed.m_y);
                    if (high > 30.0f + 0.5f * aiParam::get_height(&m_input->m_target)) {
                        switch (group) {
                            case 0x6010:
                                m_input->m_par.set_disable_cmd(7);
                                break;
                            default:
                                m_input->m_par.set_disable_cmd(0x12);
                                break;
                        }
                    }
                    break;
                }
                case 0x3:
                case 0x6:
                case 0x13:
                case 0x21:
                case 0x2C:
                    if (target->chk_over_ground()) {
                        float high = nw4r::math::FAbs((target->m_center.m_y + 8.0f * m_stat->m_speed.m_y) - (m_stat->m_center.m_y + 5.0f * m_stat->m_speed.m_y));
                        if (high > 10.0f + 0.5f * aiParam::get_height(&m_input->m_target)) {
                            if (m_stat->m_chrKind == 0x21) {
                                float range = m_input->m_par.m_workF14[1];
                                if (!(m_stat->get_range(0.0f, &m_input->m_target) > 1.2f * range)) {
                                    break;
                                }
                            }
                            switch (group) {
                                case 0x6010:
                                    m_input->m_par.set_disable_cmd(7);
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(0x12);
                                    break;
                            }
                        }
                    }
                    break;
            }
            break;
    }
    if (m_input->m_par.m_rank > 55 && (target->m_flags & 0x800000)) {
        switch (group) {
            case 0x6010:
            case 0x6020:
                switch (id) {
                    case 0x602B:
                    case 0x602C:
                    case 0x602D:
                        break;
                    default:
                        for (int i = 0; i < 0x16; i++) {
                            if (m_input->m_par.chkCmdReflect(i)) {
                                m_input->m_par.set_disable_cmd(i);
                            }
                        }
                        break;
                }
                break;
        }
    }
    switch (group) {
        case 0x6010:
            if (m_stat->m_haveItemKind != -1) {
                switch (m_stat->m_haveItemKind) {
                    case 0x21:
                        if (g_aiMgr->m_numTeams == 2 && (target->chk_stat_gr_free() || randf() < 0.6f)) {
                            m_input->m_par.set_disable_cmd(4);
                        }
                    case 0x4:
                    case 0x1F:
                    case 0x2E:
                    case 0x3A:
                        switch (id) {
                            case 0x6011:
                            case 0x6012:
                            case 0x6014:
                                if (randf() < 0.8f) {
                                    m_input->m_par.set_disable_cmd(2);
                                    m_input->m_par.set_disable_cmd(3);
                                    m_input->m_par.set_disable_cmd(5);
                                    m_input->m_par.set_disable_cmd(6);
                                    m_input->m_par.set_disable_cmd(7);
                                    m_input->m_par.set_disable_cmd(8);
                                    m_input->m_par.set_disable_cmd(9);
                                    m_input->m_par.set_disable_cmd(0xA);
                                    m_input->m_par.set_disable_cmd(0xB);
                                }
                                break;
                        }
                        break;
                }
            }
            switch (m_stat->m_chrKind) {
                case 0x1:
                    if (id == 0x6014 && m_input->m_target.m_idx != m_input->m_chrIdx.m_idx && target->m_unkC4 > 70.0f) {
                        m_input->m_par.set_disable_cmd(0);
                        m_input->m_par.set_disable_cmd(1);
                        m_input->m_par.set_disable_cmd(2);
                        m_input->m_par.set_disable_cmd(3);
                        m_input->m_par.set_disable_cmd(5);
                        m_input->m_par.set_disable_cmd(6);
                        m_input->m_par.set_disable_cmd(8);
                        m_input->m_par.set_disable_cmd(9);
                        m_input->m_par.set_disable_cmd(0xA);
                        m_input->m_par.set_disable_cmd(0xB);
                        if (m_stat->m_flags & 4) {
                            m_input->m_par.set_disable_cmd(4);
                        } else {
                            m_input->m_par.set_disable_cmd(7);
                        }
                    }
                    if (id == 0x601B && !(m_stat->m_flags & 4)) {
                        m_input->m_par.set_disable_cmd(7);
                    }
                    if (target->chk_over_ground() && target->m_situation == 9) {
                        m_input->m_par.set_disable_cmd(0xA);
                        m_input->m_par.set_disable_cmd(0xB);
                        if (target->m_unkC4 < 80.0f) {
                            m_input->m_par.set_disable_cmd(8);
                        }
                    }
                    break;
                case 0x2:
                case 0x29:
                    if (m_stat->chk_chr_stat(1, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(8);
                    }
                    break;
                case 0x6:
                case 0x13:
                case 0x2C:
                    if (m_stat->chk_over_ground() && (m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 90.0f ||
                        (stat = m_stat, stat->get_range_floor(stat->get_lr_tgt(&m_input->m_target), &stat->m_pos)) < 90.0f)) {
                        rank = m_input->m_par.m_rank;
                        if (0.02f * rank > randf()) {
                            m_input->m_par.set_disable_cmd(8);
                            m_input->m_par.set_disable_cmd(9);
                        }
                    }
                    break;
                case 0xA:
                case 0x1A:
                    if (m_stat->chk_over_ground() && (m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 80.0f ||
                        (stat = m_stat, stat->get_range_floor(stat->get_lr_tgt(&m_input->m_target), &stat->m_pos)) < 80.0f)) {
                        rank = m_input->m_par.m_rank;
                        if (0.02f * rank > randf()) {
                            m_input->m_par.set_disable_cmd(9);
                        }
                    }
                    if (m_input->m_par.m_rank > 50) {
                        switch (target->m_chrKind) {
                            case 0x6:
                            case 0xA:
                            case 0x13:
                            case 0x1A:
                            case 0x2C:
                                m_input->m_par.set_disable_cmd(7);
                                break;
                        }
                    }
                    break;
                case 0xB:
                    if (isKind30) {
                        m_input->m_par.set_disable_cmd(8);
                    }
                    break;
                case 0x12:
                    if (!m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(0xA);
                    }
                    break;
                case 0x7:
                case 0x8:
                case 0x9:
                case 0xC:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x1B:
                case 0x22:
                case 0x2F:
                case 0x31:
                    if (m_stat->chk_over_ground() && (m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 80.0f ||
                        (stat = m_stat, stat->get_range_floor(stat->get_lr_tgt(&m_input->m_target), &stat->m_pos)) < 80.0f)) {
                        rank = m_input->m_par.m_rank;
                        if (0.02f * rank > randf()) {
                            m_input->m_par.set_disable_cmd(8);
                        }
                    }
                    break;
                case 0x18:
                    if (target->m_flags & 0x400000) {
                        m_input->m_par.set_disable_cmd(6);
                        m_input->m_par.set_disable_cmd(7);
                    }
                    break;
                case 0x23:
                    if (!m_stat->chk_chr_stat(1, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(0xA);
                    }
                    break;
                case 0x2E: {
                    if (m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(0xA);
                    }
                    if (m_stat->chk_chr_stat(2, -1)) {
                        m_input->m_par.set_disable_cmd(6);
                    }
                    float rate = m_input->m_par.m_rankRate;
                    float range = m_input->m_par.m_workF14[1];
                    if (m_stat->get_distance(0.5f * rate, &m_input->m_target) < 1.2f * range) {
                        m_input->m_par.set_disable_cmd(4);
                    }
                    break;
                }
                case 0x19:
                    if (m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(4);
                        m_input->m_par.set_disable_cmd(5);
                        m_input->m_par.set_disable_cmd(6);
                        m_input->m_par.set_disable_cmd(8);
                        m_input->m_par.set_disable_cmd(9);
                        m_input->m_par.set_disable_cmd(0xA);
                        m_input->m_par.set_disable_cmd(0xB);
                    } else if (m_stat->m_flags & 4) {
                        m_input->m_par.set_disable_cmd(7);
                    }
                    break;
                case 0x5:
                    switch (id) {
                        case 0x6011:
                            switch (m_stat->m_unkB0) {
                                case -1:
                                case 0x1:
                                case 0x4:
                                case 0x5:
                                case 0x9:
                                case 0xB:
                                case 0xC:
                                case 0xD:
                                case 0x11:
                                case 0x14:
                                case 0x15:
                                case 0x1D:
                                case 0x20:
                                case 0x22:
                                case 0x2C:
                                case 0x31:
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(7);
                                    break;
                            }
                            break;
                        case 0x6012:
                        case 0x6014:
                            switch (m_stat->m_unkB0) {
                                case 0x1:
                                case 0x3:
                                case 0x9:
                                case 0x11:
                                case 0x12:
                                case 0x14:
                                case 0x16:
                                case 0x21:
                                case 0x22:
                                case 0x23:
                                case 0x25:
                                case 0x2C:
                                case 0x2F:
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(7);
                                    break;
                            }
                            break;
                        case 0x6013:
                            switch (m_stat->m_unkB0) {
                                case 0x0:
                                case 0x2:
                                case 0x3:
                                case 0x6:
                                case 0x7:
                                case 0x8:
                                case 0xA:
                                case 0xE:
                                case 0xF:
                                case 0x10:
                                case 0x12:
                                case 0x13:
                                case 0x17:
                                case 0x18:
                                case 0x19:
                                case 0x1A:
                                case 0x1B:
                                case 0x29:
                                case 0x2C:
                                case 0x2E:
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(7);
                                    break;
                            }
                            break;
                    }
                    break;
            }
            if (m_stat->m_flags & 0xC00) {
                m_input->m_par.set_disable_cmd(7);
            }
            if (isKind30 || (m_stat->m_flags & 0x40)) {
                m_input->m_par.set_disable_cmd(0xB);
            }
            switch (m_input->m_cpuType) {
                case 0x12:
                    m_input->m_par.set_disable_cmd(0xA);
                    break;
                case 0x13:
                    break;
                case 0x14:
                    m_input->m_par.set_disable_cmd(7);
                    break;
            }
            switch (m_stat->m_chrKind) {
                case 0x8:
                    switch (id) {
                        case 0x6011:
                        case 0x6018:
                        case 0x6019:
                            if (m_stat->chk_stat_gr_free() && target->m_situation != 0x15) {
                                float rate = m_input->m_par.m_rankRate;
                                if (m_stat->get_distance(0.2f * rate, &m_input->m_target) <= 0.5f) {
                                    if (m_input->m_par.m_rank < 40) {
                                        m_input->m_par.set_disable_cmd(9);
                                    } else if (target->m_unkC4 > 50.0f || randf() < 0.5f) {
                                        m_input->m_par.set_disable_cmd(0);
                                        m_input->m_par.set_disable_cmd(1);
                                        m_input->m_par.set_disable_cmd(2);
                                        m_input->m_par.set_disable_cmd(3);
                                        m_input->m_par.set_disable_cmd(4);
                                        m_input->m_par.set_disable_cmd(5);
                                        m_input->m_par.set_disable_cmd(6);
                                        m_input->m_par.set_disable_cmd(7);
                                        m_input->m_par.set_disable_cmd(8);
                                        m_input->m_par.set_disable_cmd(0xA);
                                        m_input->m_par.set_disable_cmd(0xB);
                                        m_input->m_par.set_disable_cmd(0xD);
                                        m_input->m_par.set_disable_cmd(0xE);
                                        m_input->m_par.set_disable_cmd(0xF);
                                        m_input->m_par.set_disable_cmd(0x10);
                                    }
                                }
                            }
                            break;
                    }
                    break;
                case 0xC:
                    if (m_input->m_par.m_rank < 55) {
                        m_input->m_par.set_disable_cmd(0xD);
                        m_input->m_par.set_disable_cmd(0xE);
                        m_input->m_par.set_disable_cmd(0xF);
                        m_input->m_par.set_disable_cmd(0x10);
                        m_input->m_par.set_disable_cmd(0x11);
                        m_input->m_par.set_disable_cmd(0x12);
                        m_input->m_par.set_disable_cmd(0x13);
                        m_input->m_par.set_disable_cmd(0x14);
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x7:
                    if (m_input->m_par.m_rank > 55) {
                        float goalY;
                        if (nw4r::math::FAbs(m_stat->get_range(m_input->m_par.m_rankRate, &m_input->m_target)) < 20.0f) {
                            goalY = target->m_center.m_y;
                        } else {
                            goalY = m_stat->m_center.m_y;
                        }
                        if (g_aiMgr->chk_cl_cross(&Vec2f(m_stat->m_pos.m_x, 150.0f + m_stat->m_center.m_y), &Vec2f(m_stat->m_pos.m_x, goalY), 0xFF, NULL, NULL)) {
                            m_input->m_par.set_disable_cmd(0xA);
                        }
                    }
                    break;
                case 0x1B:
                    if (m_stat->chk_chr_stat(4, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(0xA);
                    }
                    break;
                case 0x15:
                case 0x31:
                    if (id == 0x6011 && m_stat->chk_chr_stat(2, -1) && randf() < 0.4f) {
                        m_input->m_par.set_disable_cmd(0);
                        m_input->m_par.set_disable_cmd(1);
                        m_input->m_par.set_disable_cmd(2);
                        m_input->m_par.set_disable_cmd(3);
                        m_input->m_par.set_disable_cmd(4);
                        m_input->m_par.set_disable_cmd(5);
                        m_input->m_par.set_disable_cmd(6);
                        m_input->m_par.set_disable_cmd(7);
                        m_input->m_par.set_disable_cmd(8);
                        m_input->m_par.set_disable_cmd(9);
                        m_input->m_par.set_disable_cmd(0xB);
                    }
                    break;
                case 0x2F:
                    if (target->chk_near_deadarea()) {
                        m_input->m_par.set_disable_cmd(8);
                        m_input->m_par.set_disable_cmd(0xA);
                    }
                    break;
            }
            switch (id) {
                case 0x6014:
                case 0x6015:
                    if (target->m_unkC4 > 80.0f && m_input->m_target.m_idx != m_input->m_chrIdx.m_idx) {
                        float rate = 0.005f * (target->m_unkC4 - 50.0f);
                        if (rate > 0.8f) {
                            rate = 0.8f;
                        }
                        if (randf() < rate) {
                            m_input->m_par.set_disable_cmd(0);
                            m_input->m_par.set_disable_cmd(1);
                            m_input->m_par.set_disable_cmd(2);
                            m_input->m_par.set_disable_cmd(3);
                        }
                    }
                    break;
            }
            if (id == 0x6019) {
                if (!(m_input->m_unk116 & 0x20)) {
                    m_input->m_par.set_disable_cmd(0xD);
                }
                if (!(m_input->m_unk116 & 0x200)) {
                    m_input->m_par.set_disable_cmd(0xE);
                    m_input->m_par.set_disable_cmd(0xF);
                }
                float range = m_input->m_par.m_workF14[1];
                if (m_stat->get_range(0.0f, &m_input->m_target) < range) {
                    m_input->m_par.set_disable_cmd(0x10);
                }
                id = m_input->m_par.get_act_list_id(id - 0x6011, &cmdHold, &cmdMode, (u8*)&cmdParam, m_input->m_cpuType == 0x1A);
                if (m_stat->m_chrKind == 0xC) {
                    switch (id) {
                        case 0x6041:
                            if (randf() < 0.1f) {
                                id = 0x3020;
                            }
                            break;
                        case 0x6042:
                            if (randf() < 0.1f) {
                                id = 0x71;
                            }
                            break;
                        case 0x6043:
                            if (randf() < 0.1f) {
                                id = 0x72;
                            }
                            break;
                        case 0x6044:
                            id = 0x51;
                            cmdParam += 0x46;
                            break;
                    }
                } else {
                    switch (id) {
                        case 0x6041:
                            id = 0x3020;
                            break;
                        case 0x6042:
                            id = 0x71;
                            break;
                        case 0x6043:
                            id = 0x72;
                            break;
                        case 0x6044:
                            id = 0x51;
                            cmdParam += 0x46;
                            break;
                    }
                }
            } else if (id == 0x6013) {
                switch (m_stat->m_haveItemKind) {
                    case 0x3A:
                        if (m_stat->m_unk1B4 > 0 && randf() < 0.8f) {
                            id = 0x6035;
                            m_input->m_par.calc_command_param(&cmdHold, &cmdMode, (u8*)&cmdParam, ai_act_id2cmd((actId)id));
                            break;
                        }
                    default:
                        id = m_input->m_par.get_act_list_id(id - 0x6011, &cmdHold, &cmdMode, (u8*)&cmdParam, m_input->m_cpuType == 0x1A);
                        break;
                }
            } else {
                id = m_input->m_par.get_act_list_id(id - 0x6011, &cmdHold, &cmdMode, (u8*)&cmdParam, m_input->m_cpuType == 0x1A);
            }
            if (target->chk_chr_stat(8, 5) && m_input->m_target.m_idx != m_input->m_chrIdx.m_idx) {
                switch (id) {
                    case 0x6031:
                    case 0x6032:
                    case 0x6033:
                    case 0x6034:
                    case 0x6035:
                    case 0x6036:
                    case 0x6037:
                        id = 0x603C;
                        break;
                }
            }
            break;
        case 0x6020:
            if (m_input->m_target.m_idx != m_input->m_chrIdx.m_idx &&
                (!target->chk_over_ground() || (g_aiMgr->m_stageKind == 0x1E && target->m_unkC0 == 1 && (target->m_floor->m_flags & 0x20)))) {
                switch (id) {
                    case 0x6021:
                    case 0x6022:
                    case 0x6023:
                    case 0x6024:
                    case 0x6025:
                        if (m_input->m_par.enum_act_list_id(0x13, 0) != 0) {
                            if (m_stat->m_lr * m_stat->get_lr_tgt(&m_input->m_target) > 0.0f) {
                                float rate = 0.2f + 0.006f * (100.0f - target->m_unkC4);
                                if (rate < 0.2f) {
                                    rate = 0.2f;
                                }
                                rate *= 0.01f;
                                rank = m_input->m_par.m_rank;
                                if (randf() < rate * rank) {
                                    id = 0x6029;
                                }
                            }
                        }
                        break;
                }
            }
            if (id == 0x602B && m_stat->m_chrKind == 0x15) {
                id = 0x6048;
                if (m_stat->chk_chr_stat(1, -1)) {
                    rank = m_input->m_par.m_rank;
                    if (rank + 30.0f * randf() > 50.0f) {
                        id = 0x6047;
                    }
                }
                break;
            }
            switch (m_stat->m_chrKind) {
                case 0x2:
                case 0x29:
                    if (m_stat->chk_chr_stat(1, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(0x13);
                    }
                    break;
                case 0x6:
                case 0x13:
                case 0x2C:
                    if (m_stat->chk_over_ground() && (m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 120.0f ||
                        (stat = m_stat, stat->get_range_floor(stat->get_lr_tgt(&m_input->m_target), &stat->m_pos)) < 120.0f)) {
                        rank = m_input->m_par.m_rank;
                        if (0.02f * rank > randf()) {
                            m_input->m_par.set_disable_cmd(0x13);
                            m_input->m_par.set_disable_cmd(0x14);
                        }
                    }
                    break;
                case 0xB:
                    if (isKind30) {
                        m_input->m_par.set_disable_cmd(0x13);
                    }
                    break;
                case 0x12:
                    if (!m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x7:
                case 0x8:
                case 0x9:
                case 0xC:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x1B:
                case 0x22:
                case 0x2F:
                case 0x31:
                    if (m_stat->chk_over_ground() && (m_stat->get_range_floor(m_stat->m_lr, &m_stat->m_pos) < 80.0f ||
                        (stat = m_stat, stat->get_range_floor(stat->get_lr_tgt(&m_input->m_target), &stat->m_pos)) < 80.0f)) {
                        rank = m_input->m_par.m_rank;
                        if (0.02f * rank > randf()) {
                            m_input->m_par.set_disable_cmd(0x13);
                        }
                    }
                    break;
                case 0x23:
                    if (!m_stat->chk_chr_stat(1, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x2E:
                    if (m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x19:
                    if (m_stat->chk_chr_stat(1, -1)) {
                        m_input->m_par.set_disable_cmd(0xE);
                        m_input->m_par.set_disable_cmd(0xF);
                        m_input->m_par.set_disable_cmd(0x10);
                        m_input->m_par.set_disable_cmd(0x11);
                        m_input->m_par.set_disable_cmd(0x13);
                        m_input->m_par.set_disable_cmd(0x14);
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x5:
                    switch (id) {
                        case 0x6021:
                        case 0x6022:
                            switch (m_stat->m_unkB0) {
                                case -1:
                                case 0x1:
                                case 0x4:
                                case 0x5:
                                case 0x9:
                                case 0xB:
                                case 0xC:
                                case 0xD:
                                case 0x11:
                                case 0x14:
                                case 0x15:
                                case 0x1D:
                                case 0x20:
                                case 0x22:
                                case 0x2C:
                                case 0x31:
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(0x12);
                                    break;
                            }
                            break;
                        case 0x6026:
                            switch (m_stat->m_unkB0) {
                                case 0x0:
                                case 0x2:
                                case 0x3:
                                case 0x6:
                                case 0x7:
                                case 0x8:
                                case 0xA:
                                case 0xE:
                                case 0xF:
                                case 0x10:
                                case 0x12:
                                case 0x13:
                                case 0x17:
                                case 0x18:
                                case 0x19:
                                case 0x1A:
                                case 0x1B:
                                case 0x29:
                                case 0x2C:
                                case 0x2E:
                                    break;
                                default:
                                    m_input->m_par.set_disable_cmd(0x12);
                                    break;
                            }
                            break;
                    }
                    break;
            }
            if (m_stat->m_flags & 0xC00) {
                m_input->m_par.set_disable_cmd(0x12);
            }
            if (target->m_situation == 5 && m_input->m_target.m_idx != m_input->m_chrIdx.m_idx) {
                m_input->m_par.set_disable_cmd(0xB);
            }
            switch (m_input->m_cpuType) {
                case 0x12:
                    m_input->m_par.set_disable_cmd(0x15);
                    break;
                case 0x13:
                    break;
                case 0x14:
                    m_input->m_par.set_disable_cmd(0x12);
                    break;
            }
            switch (m_stat->m_chrKind) {
                case 0x7:
                    if (m_input->m_par.m_rank > 55) {
                        float goalY;
                        if (nw4r::math::FAbs(m_stat->get_range(m_input->m_par.m_rankRate, &m_input->m_target)) < 20.0f) {
                            goalY = target->m_center.m_y;
                        } else {
                            goalY = m_stat->m_center.m_y;
                        }
                        if (g_aiMgr->chk_cl_cross(&Vec2f(m_stat->m_pos.m_x, 150.0f + m_stat->m_center.m_y), &Vec2f(m_stat->m_pos.m_x, goalY), 0xFF, NULL, NULL)) {
                            m_input->m_par.set_disable_cmd(0x15);
                        }
                    }
                    break;
                case 0x1B:
                    if (m_stat->chk_chr_stat(4, -1) && m_input->m_par.m_rank >= 50) {
                        m_input->m_par.set_disable_cmd(0x15);
                    }
                    break;
                case 0x15:
                case 0x31:
                    if (m_stat->chk_chr_stat(2, -1)) {
                        switch (id) {
                            case 0x6021:
                            case 0x6025:
                                if (randf() < 0.4f) {
                                    m_input->m_par.set_disable_cmd(0xD);
                                    m_input->m_par.set_disable_cmd(0xE);
                                    m_input->m_par.set_disable_cmd(0xF);
                                    m_input->m_par.set_disable_cmd(0x10);
                                    m_input->m_par.set_disable_cmd(0x11);
                                    m_input->m_par.set_disable_cmd(0x12);
                                    m_input->m_par.set_disable_cmd(0x13);
                                    m_input->m_par.set_disable_cmd(0x14);
                                }
                                break;
                        }
                    }
                    break;
            }
            switch (id) {
                case 0x602B:
                case 0x602C:
                    break;
                default: {
                    bool fall = false;
                    if (!m_stat->chk_over_ground()) {
                        fall = true;
                    } else {
                        float rangeR = m_stat->get_range_floor(1.0f, &m_stat->m_pos);
                        float rangeL = m_stat->get_range_floor(-1.0f, &m_stat->m_pos);
                        if (m_stat->m_speed.m_x > 0.1f) {
                            if (rangeR < 15.0f + 24.0f * m_stat->m_speed.m_x) {
                                fall = true;
                            }
                        } else if (m_stat->m_speed.m_x < -0.1f) {
                            if (rangeL < 15.0f + -24.0f * m_stat->m_speed.m_x) {
                                fall = true;
                            }
                        } else if (rangeL < 10.0f || rangeR < 10.0f) {
                            fall = true;
                        }
                        if (!fall) {
                            switch (m_stat->m_chrKind) {
                                case 0x9:
                                case 0xE:
                                case 0x14:
                                case 0x18:
                                case 0x2F:
                                    if (rangeL < (m_stat->m_lr < 0.0f ? 30.0f : 10.0f) || rangeR < (m_stat->m_lr > 0.0f ? 30.0f : 10.0f)) {
                                        fall = true;
                                    }
                                    break;
                            }
                        }
                    }
                    if (fall == true) {
                        for (int i = 0xD; i < 0x16; i++) {
                            if (m_input->m_par.chkCmdFall(i)) {
                                m_input->m_par.set_disable_cmd(i);
                            }
                        }
                        if (!m_stat->chk_over_ground() && m_stat->m_unk1B9 != 0) {
                            Vec2f edge = m_stat->getNearFloorEdge();
                            if (m_stat->m_pos.m_y < 10.0f + edge.m_y || m_stat->m_pos.m_y < 60.0f + g_aiMgr->m_areaBottom) {
                                m_input->m_par.set_disable_cmd(0x11);
                            }
                        }
                    }
                    break;
                }
            }
            preChkAirAttackHit(id);
            id = m_input->m_par.get_act_list_id(id - 0x6016, &cmdHold, &cmdMode, (u8*)&cmdParam, m_input->m_cpuType == 0x1A);
            switch (id) {
                case 0x603C:
                    id = 0x3060;
                    break;
            }
            break;
        case 0x6030:
            m_input->m_par.calc_command_param(&cmdHold, &cmdMode, (u8*)&cmdParam, ai_act_id2cmd((actId)id));
            break;
        case 0x6040:
            m_input->m_par.calc_command_param(&cmdHold, &cmdMode, (u8*)&cmdParam, ai_act_id2cmd((actId)id));
            break;
    }
    if (hold != NULL) {
        switch (id) {
            case 0x6035:
            case 0x6036:
            case 0x6037:
                if (m_input->m_target.m_idx != m_input->m_chrIdx.m_idx) {
                    if (target->m_situation == 0x13 || (target->m_flags & 0x10) || (target->m_flags & 0x20)) {
                        cmdHold = 0;
                    } else if (target->chk_stat_gr_free()) {
                        cmdHold = 0.7f * (cmdHold * randf());
                    } else if (target->m_situation == 9) {
                        float damage;
                        switch (m_stat->m_chrKind) {
                            case 0x1:
                            case 0xB:
                            case 0x20:
                            case 0x30:
                                damage = 70.0f;
                                break;
                            default:
                                damage = 110.0f;
                                break;
                        }
                        if (target->m_unkC4 > damage) {
                            cmdHold = 0;
                        } else {
                            cmdHold *= 0.3f + 0.5f * randf();
                        }
                    } else if (target->m_flags & 0x40000000) {
                        cmdHold += 20;
                    }
                }
                break;
            default:
                switch (m_stat->m_chrKind) {
                    case 0xE:
                        switch (id) {
                            case 0x6038:
                                cmdHold += 10.0f + 10.0f * randf();
                                if (!target->chk_over_ground()) {
                                    cmdHold += (int)(30.0f * randf());
                                }
                                break;
                        }
                        break;
                    case 0x25:
                        switch (id) {
                            case 0x6038:
                                cmdHold += 25;
                                if (cmdHold < 32) {
                                    cmdHold = 32;
                                }
                                break;
                        }
                        break;
                    case 0x6:
                    case 0x2C:
                        // BYTES: the original tests the character kind here, not the action id, so this never runs.
                        switch (m_stat->m_chrKind) {
                            case 0x603B:
                            case 0x6049: {
                                rank = m_input->m_par.m_rank;
                                float rate = randf();
                                rate = 0.05f + rate * (0.15f + 0.01f * (100 - rank));
                                cmdHold *= rate;
                                break;
                            }
                        }
                        break;
                }
                break;
        }
        *hold = cmdHold;
    }
    if (mode != NULL) {
        *mode = cmdMode;
    }
    if (param != NULL) {
        int value = cmdParam;
        int itemKind = m_stat->m_haveItemKind;
        switch (itemKind) {
            case 0x4:
                switch (id) {
                    case 0x6031:
                    case 0x6032:
                    case 0x6035:
                        value += 30;
                        break;
                }
                break;
            case 0x1F:
            case 0x21:
                switch (id) {
                    case 0x6031:
                    case 0x6032:
                    case 0x6035:
                        value += 5;
                        break;
                }
                break;
            case 0x2E:
            case 0x3A:
                switch (id) {
                    case 0x6031:
                        value += 3;
                        break;
                    case 0x6032:
                        value += itemKind == 0x3A ? 60 : 20;
                        break;
                    case 0x6035:
                        value += itemKind == 0x3A ? 100 : 20;
                        break;
                }
                break;
        }
        switch (id & 0x7FF0) {
            case 0x6030:
            case 0x6040:
                if (m_input->m_par.chkCmdRevise(ai_act_id2cmd((actId)id))) {
                    value = value + m_input->m_unk118;
                }
                if (value > 100) {
                    value = 100;
                } else if (value < -100) {
                    value = -100;
                }
                break;
        }
        *param = value;
    }
    return id;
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

void aiAct::get_return_goal(float* x, float* y, int unk) {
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
                if (g_aiMgr->chk_cl_cross(&Vec2f(pos.m_x, pos.m_y), &Vec2f(*x, pos.m_y), 0x1C, NULL, NULL) ||
                    g_aiMgr->chk_cl_cross(&Vec2f(*x, pos.m_y), &Vec2f(*x, *y), 0x1C, NULL, NULL))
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
                    if (!g_aiMgr->chk_cl_cross(&Vec2f(pos.m_x, pos.m_y), &Vec2f(goalX, pos.m_y), 0x1C, NULL, NULL) &&
                        !g_aiMgr->chk_cl_cross(&Vec2f(goalX, pos.m_y), &Vec2f(goalX, goalY), 0x1C, NULL, NULL))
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
            float distL = nw4r::math::FAbs(pos.m_x - edgeL.m_x);
            float distR = nw4r::math::FAbs(pos.m_x - edgeR.m_x);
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

float aiAct::getSelActRatioRate(u16 id) {
    float rate = 0.0f;
    int group = id & 0xF000;
    if (group == 0x2000) {
        return rate;
    }
    if (m_input->m_unk112) {
        switch (id) {
            case 0x1010:
                rate += 0.3f;
                break;
            case 0x3020:
                rate += 0.3f;
                break;
            case 0x3010:
                rate += 0.5f;
                break;
            case 0x3080:
                rate += 0.5f;
                break;
            case 0x1020:
                rate += -0.9f;
                break;
            case 0x1030:
                rate += -0.95f;
                break;
            case 0x10A0:
                rate += -1.0f;
                break;
            case 0x3030:
                rate += -1.0f;
                break;
        }
    } else {
        aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
        if (m_input->m_unk118 > 4.0f) {
            float bias = 0.0625f * (m_input->m_unk118 - 4.0f);
            switch (id) {
                case 0x1040:
                    rate += bias;
                    break;
                case 0x1090:
                    rate += 0.2f * bias;
                    break;
                case 0x1020:
                    rate += 0.2f * bias;
                    break;
                case 0x1050:
                    rate += 0.6f * bias;
                    break;
                case 0x51:
                    rate += 0.3f * bias;
                    break;
                case 0x52:
                    rate += 0.1f * bias;
                    break;
                case 0x56:
                    rate += 0.3f * bias;
                    break;
                case 0x71:
                    rate += 0.1f * bias;
                    break;
                case 0x72:
                    rate += 0.3f * bias;
                    break;
                case 0x3020:
                    rate += 0.3f * bias;
                    break;
                case 0x30B0:
                    rate += 0.5f * bias;
                    break;
                case 0x80:
                    rate += 0.1f * bias;
                    break;
                case 0x3010:
                    rate += 0.5f * bias;
                    break;
                case 0x1010:
                    rate += -0.5f * bias;
                    break;
                case 0x1030:
                    rate += -0.8f * bias;
                    break;
            }
        }
        float bias = m_input->m_unk78;
        if (bias > 0.01f) {
            if (bias > 1.0f) {
                bias = 1.0f;
            }
            switch (id) {
                case 0x1040:
                    rate += 1.2f * bias;
                    break;
                case 0x1090:
                    rate += 0.3f * bias;
                    break;
                case 0x56:
                    rate += 0.3f * bias;
                    break;
                case 0x72:
                    rate += 0.3f * bias;
                    break;
                case 0x3010:
                    rate += 0.5f * bias;
                    break;
                case 0x1010:
                    rate += -0.2f * bias;
                    break;
                case 0x1020:
                    rate += -0.2f * bias;
                    break;
                case 0x1030:
                    rate += -0.5f * bias;
                    break;
            }
        }
        if (m_input->m_unk116 & 2) {
            float damage = 0.008333334f * (120.0f - m_stat->m_unkC4);
            if (damage < 0.0f) {
                damage = 0.0f;
            }
            float targetDamage = 0.008f * (target->m_unkC4 - 50.0f);
            if (targetDamage > 0.0f) {
                if (targetDamage > 0.8f) {
                    targetDamage = 0.8f;
                }
                damage += targetDamage;
            }
            if (damage > 1.0f) {
                damage = 1.0f;
            }
            switch (id) {
                case 0x3010:
                    rate += -0.8f * damage;
                    break;
                case 0x10:
                    rate += -0.1f * damage;
                    break;
                case 0x3080:
                    rate += -0.4f * damage;
                    break;
                case 0x3020:
                    rate += -0.2f * damage;
                    break;
                case 0x30A0:
                    rate += -0.1f * damage;
                    break;
                case 0x30B0:
                    rate += -0.2f * damage;
                    break;
                case 0x55:
                    rate += -0.3f * damage;
                    break;
            }
            if (target->m_lr * m_stat->get_lr_tgt(&m_input->m_target) > 0.0f) {
                switch (id) {
                    case 0x3010:
                        rate += -0.9f;
                        break;
                    case 0x30A0:
                        rate += -0.9f;
                        break;
                    case 0x3080:
                        rate += -0.9f;
                        break;
                    case 0x3020:
                        rate += -0.5f;
                        break;
                    case 0x30B0:
                        rate += -0.5f;
                        break;
                    case 0x55:
                        rate += -0.9f;
                        break;
                    case 0x56:
                        rate += -0.1f;
                        break;
                    case 0x80:
                        rate += -0.9f;
                        break;
                    case 0x71:
                        rate += -0.7f;
                        break;
                    case 0x72:
                        rate += -0.9f;
                        break;
                    case 0x10:
                        rate += -0.1f;
                        break;
                }
            }
            switch (id) {
                case 0x10D0: {
                    float rankRate = m_input->m_par.m_rankRate;
                    if (nw4r::math::FAbs(m_stat->get_range(0.3f * rankRate, &m_input->m_target)) > 30.0f) {
                        rate += -1.0f;
                    }
                    break;
                }
            }
            if (target->m_flags & 8) {
                switch (id) {
                    case 0x3010:
                        rate += -0.9f;
                        break;
                    case 0x30A0:
                        rate += -0.9f;
                        break;
                    case 0x3080:
                        rate += -0.9f;
                        break;
                    case 0x3020:
                        rate += -0.3f;
                        break;
                    case 0x30B0:
                        rate += -0.3f;
                        break;
                    case 0x72:
                        rate += -0.5f;
                        break;
                    case 0x10:
                        rate += -0.1f;
                        break;
                    case 0x23:
                        rate += 0.1f;
                        break;
                    case 0x33:
                        rate += 0.1f;
                        break;
                    case 0x1090:
                        rate += 0.3f;
                        break;
                }
            }
            aiInput* input = m_input;
            bool hasTarget = aiChrIdx::IsValid(&input->m_target) && input->m_target.m_idx != input->m_chrIdx.m_idx;
            if (hasTarget) {
                float finish = 0.01f * (target->m_unkC4 - 80.0f);
                if (finish > 0.0f) {
                    if (finish > 1.0f) {
                        finish = 1.0f;
                    }
                    switch (id) {
                        case 0x1020:
                            rate += 1.8f * finish;
                            break;
                        case 0x1030:
                            rate += 1.4f * finish;
                            break;
                    }
                }
            }
            float high = target->m_pos.m_y - m_stat->m_pos.m_y;
            float speed = target->m_speed.m_y - m_stat->m_speed.m_y;
            high += 0.01 * (8.0f * speed * m_input->m_par.m_rank);
            if (high > 15.0f) {
                switch (id) {
                    case 0x1010:
                        rate += -0.8f;
                        break;
                    case 0x1020:
                        rate += -0.8f;
                        break;
                    case 0x1030:
                        rate += -0.6f;
                        break;
                    case 0x1040:
                        rate += -0.8f;
                        break;
                    case 0x30A0:
                    case 0x3020:
                        if (high > 30.0f) {
                            rate += -10.0f;
                        } else {
                            rate += -0.5f;
                        }
                        break;
                }
            } else if (high < -12.0f) {
                switch (id) {
                    case 0x1010:
                        rate += -0.95f;
                        break;
                    case 0x1020:
                        rate += -0.95f;
                        break;
                    case 0x1030:
                        rate += -0.95f;
                        break;
                    case 0x1040:
                        rate += -0.95f;
                        break;
                    case 0x30A0:
                    case 0x3020:
                        if (high < -30.0f) {
                            rate += -10.0f;
                        } else {
                            rate += -0.5f;
                        }
                        break;
                }
            }
            if (target->m_situation == 9 || (target->m_flags & 0x40000000) || (target->m_flags & 0x400000)) {
                if (target->m_unkC4 < 80.0f) {
                    switch (id) {
                        case 0x1010:
                            rate += 0.5f;
                            break;
                        case 0x1020:
                            rate += 0.2f;
                            break;
                        case 0x1030:
                            rate += 0.2f;
                            break;
                    }
                } else if (m_stat->m_chrKind == 1 && (m_stat->m_flags & 4)) {
                    switch (id) {
                        case 0x1020:
                            rate += 2.0f;
                            break;
                        default:
                            rate += -0.5f;
                            break;
                    }
                } else {
                    switch (id) {
                        case 0x1020:
                            rate += 0.8f;
                            break;
                        case 0x1030:
                            rate += 0.8f;
                            break;
                    }
                }
            }
            if (m_stat->m_haveItemKind != -1) {
                switch (m_stat->m_haveItemKind) {
                    case 0x4:
                    case 0x21:
                    case 0x2E:
                        switch (id & 0x7FF0) {
                            case 0x50:
                            case 0x80:
                                rate += -0.9f;
                                break;
                            case 0x1070:
                                rate += -0.4f;
                                break;
                            default:
                                switch (id) {
                                    case 0x72:
                                        rate += 0.3f;
                                        break;
                                    case 0x1090:
                                        rate += 0.4f;
                                        break;
                                    case 0x1020:
                                        rate += 0.5f;
                                        break;
                                    case 0x1030:
                                        rate += -0.8f;
                                        break;
                                    case 0x1040:
                                        rate += 0.2f;
                                        break;
                                }
                                break;
                        }
                        break;
                    case 0x3A:
                        switch (id & 0x7FF0) {
                            case 0x50:
                            case 0x80:
                                rate += -0.9f;
                                break;
                            case 0x1070:
                                rate += -0.4f;
                                break;
                            default:
                                switch (id) {
                                    case 0x31:
                                        rate += 0.3f;
                                        break;
                                    case 0x72:
                                        rate += 0.5f;
                                        break;
                                    case 0x1020:
                                        rate += 0.4f;
                                        break;
                                    case 0x1030:
                                        rate += -0.8f;
                                        break;
                                    case 0x1040:
                                        rate += 0.1f;
                                        break;
                                    case 0x1050:
                                        rate += 0.8f;
                                        break;
                                }
                                break;
                        }
                        break;
                }
            }
            float top = g_aiMgr->m_areaTop - m_stat->m_pos.m_y;
            if (top < 100.0f) {
                float topRate = 0.01f * target->m_unkC4;
                if (topRate > 1.0f) {
                    topRate = 1.0f;
                } else if (topRate < 0.2f) {
                    topRate = 0.2f;
                }
                switch (id) {
                    case 0x1030:
                        rate += topRate * (top < 50.0f ? 1.4f : 0.6f);
                        break;
                }
            }
        }
        if (m_stat->m_flags & 0x80) {
            switch (id) {
                case 0x34:
                    rate += 0.8f;
                    break;
                case 0x33:
                    rate += 0.8f;
                    break;
                case 0x71:
                    rate += 0.6f;
                    break;
                case 0x1090:
                    rate += 0.4f;
                    break;
                case 0x3020:
                case 0x30A0:
                    rate += -0.3f;
                    break;
                case 0x3010:
                case 0x3030:
                case 0x3040:
                case 0x3050:
                case 0x3080:
                case 0x3090:
                case 0x30E0:
                    rate += -0.9f;
                    break;
            }
        }
        if ((m_stat->m_chrKind == 0x2 || m_stat->m_chrKind == 0x29) && m_stat->chk_chr_stat(1, -1)) {
            switch (id) {
                case 0x1020:
                    if (target->m_speed.m_x * m_stat->get_lr_tgt(&m_input->m_target) < -0.5f) {
                        rate += 0.6f;
                    }
                    break;
                case 0x1050: {
                    float range = m_input->m_par.m_workF14[1];
                    if (m_stat->get_range(0.0f, &m_input->m_target) > range) {
                        rate += 0.6f;
                    }
                    break;
                }
            }
        }
        if (m_stat->chk_chr_stat(2, 0x2E)) {
            aiWeaponMgr* weaponMgr = g_aiMgr->m_weaponMgr;
            if (weaponMgr->search1(aiChrIdx::GetPlayerNo(&m_input->m_chrIdx), 0x16) > 0) {
                aiWeapon* weapon = weaponMgr->enum_searched();
                if (weapon != NULL) {
                    Vec2f dist;
                    dist.m_x = weapon->m_pos.m_x;
                    dist.m_y = weapon->m_pos.m_y;
                    float reach = 5.0f + aiParam::get_width(&m_input->m_chrIdx);
                    dist.m_x -= m_stat->m_pos.m_x;
                    dist.m_y -= m_stat->m_pos.m_y;
                    if (dist.lengthSq() < reach * reach) {
                        switch (id) {
                            case 0x10:
                            case 0x53:
                            case 0x54:
                            case 0x1040:
                            case 0x1050:
                            case 0x1073:
                            case 0x1074:
                            case 0x10D0:
                            case 0x3010:
                            case 0x3080:
                            case 0x3090:
                            case 0x30B0:
                                rate += -1.0f;
                                break;
                            case 0x71:
                            case 0x72:
                                rate += 0.2f;
                                break;
                        }
                    }
                    float front = dist.m_x * m_stat->m_lr;
                    if (front < 40.0f && front > 20.0f) {
                        switch (id) {
                            case 0x71:
                                rate += -2.0f;
                                break;
                        }
                    } else if (front > -40.0f && front < -20.0f) {
                        switch (id) {
                            case 0x72:
                                rate += -2.0f;
                                break;
                        }
                    }
                }
            }
        }
        if (target->m_situation == 0xF) {
            if (group == 0x1000) {
                rate += -0.99f;
            } else {
                switch (id) {
                    case 0x72:
                        rate += 0.8f;
                        break;
                    case 0x71:
                        rate += 0.8f;
                        break;
                    case 0x3020:
                        rate += 0.5f;
                        break;
                }
            }
        } else if ((target->m_flags & 0x100) && !(m_stat->m_flags & 0x100)) {
            if (group == 0x1000) {
                rate += -0.4f;
            } else {
                switch (id) {
                    case 0x72:
                        rate += 0.4f;
                        break;
                    case 0x31:
                        rate += 0.2f;
                        break;
                }
            }
        }
        switch (target->m_chrKind) {
            case 0xA:
            case 0x1A:
                if (target->chk_chr_stat(1, -1)) {
                    if (group == 0x1000) {
                        rate = -0.99f;
                    } else {
                        switch (id) {
                            case 0x3010:
                                rate += 0.8f;
                                break;
                            case 0x80:
                                rate += 0.4f;
                                break;
                            case 0x54:
                            case 0x55:
                            case 0x3080:
                            case 0x3090:
                                rate += 0.2f;
                                break;
                            case 0x3030:
                                rate += -0.9f;
                                break;
                            case 0x30A0:
                                rate += -0.7f;
                                break;
                            case 0x3020:
                                rate += -0.7f;
                                break;
                        }
                    }
                }
                break;
            case 0x2F:
                if (target->chk_near_deadarea()) {
                    switch (id) {
                        case 0x1090:
                            rate += -2.0f;
                            break;
                    }
                }
                break;
        }
        float reflect;
        if (target->chk_chr_stat(2, 0x1F) || target->chk_chr_stat(2, 1) || target->chk_chr_stat(0x10, 5)) {
            reflect = 1.0f;
        } else {
            reflect = 1.0f - m_reflectRate;
        }
        if (reflect > 0.0f) {
            switch (id) {
                case 0x80:
                    rate += 0.8f * reflect;
                    break;
                case 0x52:
                    rate += 0.4f * reflect;
                    break;
                case 0x1072:
                    rate += 0.4f * reflect;
                    break;
                case 0x22:
                    rate += 0.2f * reflect;
                    break;
                case 0x1050:
                    rate += 0.2f * reflect;
                    break;
                case 0x1090:
                    rate += -0.9f * reflect;
                    break;
                case 0x1010:
                    rate += -0.9f * reflect;
                    break;
                case 0x1030:
                    rate += -0.9f * reflect;
                    break;
                case 0x10:
                    break;
                default:
                    rate += -0.2f * reflect;
                    break;
            }
        }
        if (m_stat->m_chrKind == 0x19 && !(m_stat->m_flags & 4)) {
            switch (id) {
                case 0x31:
                    rate += 0.1f;
                    break;
                case 0x72:
                    rate += 0.5f;
                    break;
            }
        }
        switch (g_aiMgr->m_stageKind) {
            case 0x1C: {
                stMadeinAiData* data = static_cast<stMadeinAiData*>(static_cast<void*>(aiMgr::getMadeinAiData(false)));
                if (data != NULL) {
                    switch (data->m_game) {
                        case 0:
                            if (data->m_time < 180.0f) {
                                float hurry;
                                if (data->m_time < 60.0f) {
                                    hurry = 0.8f + 0.0033333334f * data->m_time;
                                } else {
                                    hurry = 1.0f;
                                }
                                switch (id & 0x7FF0) {
                                    case 0x3010:
                                        rate += hurry;
                                        break;
                                    case 0x50:
                                        rate += 0.2f * hurry;
                                        break;
                                    case 0x70:
                                        rate += 0.2f * hurry;
                                        break;
                                    case 0x1110:
                                        rate -= 1.0f;
                                        break;
                                    default:
                                        rate += -1.0f * hurry;
                                        break;
                                }
                            }
                            break;
                        case 3:
                            if (m_input->m_unk66 == 0) {
                                switch (id & 0x7FF0) {
                                    case 0x3010:
                                        rate += 1.0f;
                                        break;
                                    default:
                                        rate += -1.0f;
                                        break;
                                }
                            }
                            break;
                        case 4:
                            if (data->m_time < 180.0f) {
                                float hurry;
                                if (data->m_time < 60.0f) {
                                    hurry = 0.8f + 0.0033333334f * data->m_time;
                                } else {
                                    hurry = 1.0f;
                                }
                                switch (id & 0x7FF0) {
                                    case 0x3010:
                                        rate += hurry;
                                        break;
                                    case 0x50:
                                        rate += 0.4f * hurry;
                                        break;
                                    case 0x1110:
                                        rate -= 1.0f;
                                        break;
                                    default:
                                        rate += -0.8f * hurry;
                                        break;
                                }
                            }
                            break;
                    }
                }
                break;
            }
        }
        switch (m_input->m_cpuType) {
            case 0x13:
                switch (id) {
                    case 0x1050:
                        rate += -0.8f;
                        break;
                }
                break;
            case 0x14:
                switch (id) {
                    case 0x1050:
                        rate += 1.0f;
                        break;
                    case 0x22:
                        rate += 1.0f;
                        break;
                    case 0x40:
                        rate += 0.7f;
                        break;
                    case 0x72:
                        rate += 0.3f;
                        break;
                    case 0x3010:
                        rate += -0.9f;
                        break;
                    case 0x3080:
                        rate += -0.9f;
                        break;
                    case 0x10:
                        break;
                    default:
                        rate += -0.5f;
                        break;
                }
                break;
            case 0x16:
                switch (id) {
                    case 0x51:
                        rate += 2.0f;
                        break;
                    case 0x52:
                        rate += 1.2f;
                        break;
                    case 0x53:
                        rate += 0.4f;
                        break;
                    case 0x54:
                        rate += 0.2f;
                        break;
                    case 0x56:
                        rate += 0.4f;
                        break;
                    case 0x22:
                        rate += 0.5f;
                        break;
                    case 0x72:
                        rate += 0.3f;
                        break;
                    case 0x10:
                        break;
                    default:
                        switch (id & 0x7FF0) {
                            case 0x20:
                            case 0x30:
                                rate += -0.9f;
                                break;
                            default:
                                rate += -0.4f;
                                break;
                        }
                        break;
                }
                break;
            case 0x4:
            case 0x5:
                switch (id) {
                    case 0x3010:
                        rate += 0.2f;
                        break;
                    case 0x31:
                        rate += 0.1f;
                        break;
                    case 0x21:
                        rate += 0.1f;
                        break;
                    case 0x72:
                        rate += 0.1f;
                        break;
                    case 0x10A0:
                        rate += -1.0f;
                        break;
                }
                break;
        }
        float dist = m_stat->get_distance(0.0f, &m_input->m_target);
        if (dist > 40.0f) {
            float farRate = -0.03125f * (dist - 40.0f);
            if (farRate < -0.95f) {
                farRate = -0.95f;
            }
            switch (id) {
                case 0x3020:
                case 0x30A0:
                    rate += farRate;
                    break;
            }
        } else if (dist < 10.0f) {
            float nearRate = 0.1f * (10.0f - dist);
            switch (id) {
                case 0x72:
                    rate += 0.05f + 0.3f * nearRate;
                    break;
            }
        }
        switch (target->m_unk4) {
            case 2:
                switch (id) {
                    case 0x3020:
                        rate += (target->m_flags & 0x40000) ? -1.0f : 0.8f;
                        break;
                    case 0x30B0:
                        rate += (target->m_flags & 0x40000) ? 0.6f : 0.0f;
                        break;
                    case 0x30A0:
                        rate += (target->m_flags & 0x40000) ? 0.0f : 0.6f;
                        break;
                    case 0x72:
                        rate += 0.3f;
                        break;
                    case 0x1010:
                        rate += 0.3f;
                        break;
                    case 0x10:
                        break;
                    default:
                        rate += -0.4f;
                        break;
                }
                break;
        }
        if (rate < -0.99f) {
            rate = -0.99f;
        }
        if (m_input->m_unk116 & 2) {
            if (m_input->m_unk62 || (target->m_flags & 0x40000000) || target->m_situation == 5 || target->m_situation == 4 ||
                target->m_situation == 9 || (target->m_flags & 0x400000) || target->m_situation == 6 || target->m_situation == 7 ||
                target->m_situation == 0xE || target->m_unk4 == 1 || target->m_unk4 == 4) {
                if (group == 0x3000) {
                    rate = -0.99f;
                } else {
                    switch (id & 0x7FF0) {
                        case 0x50:
                        case 0x70:
                        case 0x1040:
                            rate = -0.99f;
                            break;
                        case 0x1050: {
                            float range = m_input->m_par.m_workF14[1];
                            if (m_stat->get_range(0.0f, &m_input->m_target) < 0.8f * range) {
                                rate = -0.99f;
                            }
                            break;
                        }
                        default:
                            switch (id) {
                                case 0x21:
                                case 0x22:
                                case 0x31:
                                case 0x32:
                                    rate = -0.99f;
                                    break;
                                case 0x1010:
                                    rate += 0.3f;
                                    break;
                            }
                            break;
                    }
                }
            }
            if (m_stat->m_flags & 0x100) {
                if (group == 0x3000) {
                    rate = -0.99f;
                } else {
                    switch (id & 0x7FF0) {
                        case 0x1040:
                            rate = -0.7f;
                            break;
                        default:
                            switch (id) {
                                case 0x21:
                                case 0x31:
                                    rate = -0.99f;
                                    break;
                            }
                            break;
                    }
                }
            }
        }
        if (m_stat->m_chrKind == 0x19 && m_stat->chk_chr_stat(1, -1)) {
            if (m_stat->m_flags & 0x20000) {
                switch (id) {
                    case 0x3030:
                        rate = 2.0f;
                        break;
                    default:
                        rate = -0.99f;
                        break;
                }
            } else {
                switch (id) {
                    case 0x31:
                        rate = 0.5f;
                        break;
                    case 0x72:
                        rate = 0.6f;
                        break;
                    case 0x3030:
                        rate = 1.5f;
                        break;
                    case 0x10:
                        break;
                    default:
                        rate = -0.95f;
                        break;
                }
            }
        }
        if (g_aiMgr->m_unk386) {
            switch (id & 0x7FF0) {
                case 0x50:
                case 0x80:
                case 0x1070:
                    rate = -1.0f;
                    break;
            }
        }
        if (m_stat->m_unkDC < 35.0f && id == 0x3020) {
            rate = -0.0625f * (35.0f - m_stat->m_unkDC);
        }
        if (target->m_flags & 0x10) {
            switch (id) {
                case 0x3020:
                    rate = -1.0f;
                    break;
            }
        }
        if (m_stat->get_range_floor(-m_stat->m_lr, &m_stat->m_pos) < 20.0f) {
            switch (id) {
                case 0x3080:
                case 0x3090:
                    rate = -1.0f;
                    break;
            }
        }
    }
    if (rate > 2.0f) {
        rate = 2.0f;
    } else if (rate < -1.0f) {
        rate = -1.0f;
    }
    return rate;
}

void aiAct::preChkAirAttackHit(u16 id) {
    tag_AI_ATK_DATA_HED* atkData = (tag_AI_ATK_DATA_HED*)m_input->m_par.m_atkData;
    if (atkData == NULL) {
        return;
    }
    switch (id) {
        case 0x6021:
        case 0x6022:
        case 0x6023:
        case 0x6024:
        case 0x6025:
        case 0x6027:
        case 0x6028:
        case 0x6029:
            break;
        case 0x6026:
        default:
            return;
    }
    int list;
    int i = 0;
    aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
    float width = 2.0f + aiParam::get_width(&m_input->m_target);
    float height = 2.0f + 0.5f * aiParam::get_height(&m_input->m_target);
    list = id - 0x6016;
    while (true) {
        u16 act = m_input->m_par.enum_act_list_id(list, i);
        tag_AI_ATK_DATA* data = NULL;
        if (act == 0) {
            break;
        }
        switch (id) {
            case 0x6021:
                if (act == 0x6041) {
                    act = 0;
                }
                break;
            case 0x6022:
                if (act == 0x6042) {
                    act = 0;
                }
                break;
            case 0x6023:
                if (act == 0x6043) {
                    act = 0;
                }
                break;
            case 0x6024:
                if (act == 0x6044) {
                    act = 0;
                }
                break;
            case 0x6025:
                if (act == 0x6045) {
                    act = 0;
                }
                break;
        }
        switch (act) {
            case 0x6041:
                data = atkData->searchAtkData(0x62);
                break;
            case 0x6042:
                data = atkData->searchAtkData(0x63);
                break;
            case 0x6043:
                data = atkData->searchAtkData(0x64);
                break;
            case 0x6044:
                data = atkData->searchAtkData(0x65);
                break;
            case 0x6045:
                data = atkData->searchAtkData(0x66);
                break;
        }
        if (data != NULL) {
            Vec2f min;
            Vec2f max;
            float frames = data->m_firstFrame;
            frames *= m_input->m_par.getRankRatio();
            Vec2f pos(m_stat->m_pos.m_x, m_stat->m_pos.m_y);
            Vec2f goal(target->m_center.m_x, target->m_center.m_y);
            pos.m_x += m_stat->m_speed.m_x * frames;
            pos.m_y += m_stat->m_speed.m_y * frames;
            goal.m_x += target->m_speed.m_x * frames;
            goal.m_y += target->m_speed.m_y * frames;
            for (int j = 1; j < (int)frames; j++) {
                pos.m_x += m_stat->m_accel.m_x * j;
                pos.m_y += m_stat->m_accel.m_y * j;
                goal.m_x += target->m_accel.m_x * j;
                goal.m_y += target->m_accel.m_y * j;
            }
            min.m_x = pos.m_x + data->m_nearX * m_stat->m_lr;
            max.m_x = pos.m_x + data->m_unkC * m_stat->m_lr;
            min.m_y = pos.m_y + data->m_bottomY;
            max.m_y = pos.m_y + data->m_topY;
            if (min.m_x > max.m_x) {
                float tmp = min.m_x;
                min.m_x = max.m_x;
                max.m_x = tmp;
            }
            if (min.m_y > max.m_y) {
                float tmp = min.m_y;
                min.m_y = max.m_y;
                max.m_y = tmp;
            }
            min.m_x -= width;
            max.m_x += width;
            min.m_y -= height;
            max.m_x += height;
            if (goal.m_x < min.m_x || goal.m_x > max.m_x || goal.m_y < min.m_y || goal.m_y > max.m_y) {
                m_input->m_par.set_disable_cmd(ai_act_id2cmd((actId)act));
            }
        }
        i++;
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

// The value of a script operand. HYPOTHESIS: below 0x1000 it is a variable of this action (m_unk0[id + arg]), 0x1000..
// 0x1FFF are the CPU's state (arg 1 asks for the vertical part of a position or speed, id 0x1004.. only), and 0x2000..
// are the script's own variables.
float aiAct::get_script_value(u32 id, int arg) {
    tag_AI_SCRIPT* vars = m_unk64;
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
        return ((float*)((u8*)vars + vars->m_varsOffset))[(int)id - 0x2000];
    }
    return 0.0f;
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

int aiAct::if_chk(tag_AI_SCRIPT_CMD* cmd) {
    int result = false;
    if (cmd->m_args[0] < 0x1000) {
        result = m_input->m_par.chk_situation(cmd->m_args[0], &m_input->m_chrIdx, &m_input->m_target);
    } else {
        aiStat* target = aiMgr::get_aiStat(&m_input->m_target);
        switch (cmd->m_args[0]) {
            case 0x1000:
            case 0x1001:
            case 0x1010:
            case 0x1016: {
                int i;
                int end;
                bool registered = false;
                switch (cmd->m_args[0]) {
                    case 0x1000:
                    case 0x1001:
                        i = end = m_input->m_target.m_idx;
                        break;
                    default: {
                        i = 0;
                        end = 6;
                        s8 idx = m_input->m_chrIdx.m_idx;
                        aiMgr* mgr = g_aiMgr;
                        s8 state;
                        if (idx < 0 || (u32)idx >= aiMgr::NumChrs) {
                            state = -1;
                        } else {
                            state = mgr->m_chrState[idx];
                        }
                        registered = state == 1;
                        break;
                    }
                }
                for (; i <= end; i++) {
                    aiStat* stat = aiMgr::get_aiStat(&aiChrIdx(i));
                    u32 flags = stat->m_flags;
                    if ((flags & 0x8000) && !(flags & 0x40000000)) {
                        continue;
                    }
                    if (stat->m_unkCC == m_stat->m_unkCC) {
                        continue;
                    }
                    if (cmd->m_args[0] == 0x1016) {
                        if (i == m_input->m_target.m_idx) {
                            continue;
                        }
                        if (stat->m_situation == 5 || stat->m_situation == 4 || (flags & 0x40000000) ||
                            stat->m_situation == 9 || (flags & 0x400000) || stat->m_situation == 14) {
                            continue;
                        }
                    }
                    if (registered) {
                        aiMgr* mgr = g_aiMgr;
                        s8 state;
                        if (i < 0 || (u32)i >= aiMgr::NumChrs) {
                            state = -1;
                        } else {
                            state = mgr->m_chrState[i];
                        }
                        if (state == 1 && m_input->m_target.m_idx == mgr->getAiCpuTarget(i)) {
                            continue;
                        }
                    }
                    float dist;
                    if (stat->m_speed.m_x * stat->m_speed.m_x + stat->m_speed.m_y * stat->m_speed.m_y > 0.25f) {
                        if (cmd->m_args[0] == 0x1000) {
                            float rate = m_input->m_par.m_rankRate;
                            dist = m_stat->get_range(0.3f * rate, &aiChrIdx(i));
                        } else {
                            float rate = m_input->m_par.m_rankRate;
                            dist = m_stat->get_distance(0.3f * rate, &aiChrIdx(i));
                        }
                    } else {
                        if (cmd->m_args[0] == 0x1000) {
                            dist = m_stat->get_range(0.0f, &aiChrIdx(i));
                        } else {
                            dist = m_stat->get_distance(0.0f, &aiChrIdx(i));
                        }
                    }
                    dist = __fabsf(dist);
                    if (cmd->m_numArgs >= 3) {
                        if (dist < get_script_value(cmd->m_args[2], 0) && dist >= get_script_value(cmd->m_args[1], 0)) {
                            result = true;
                            break;
                        }
                    } else if (dist < get_script_value(cmd->m_args[1], 0) && dist >= 0.0f) {
                        result = true;
                        break;
                    }
                }
                break;
            }
            case 0x1002:
                result = m_stepFrame >= (int)get_script_value(cmd->m_args[1], 0);
                break;
            case 0x1003:
                result = m_stat->chk_stat_gr_free();
                break;
            case 0x1012:
                if (m_stat->chk_over_ground()) {
                    result = m_stat->chk_stat_air_free();
                } else {
                    result = m_stat->chk_stat_air_free() || m_stat->chk_transition(0x400);
                }
                break;
            case 0x1004:
                result = m_stat->m_situation == 3;
                break;
            case 0x1005:
                result = m_stat->m_flags & 1;
                break;
            case 0x101B:
                result = target->m_flags & 1;
                break;
            case 0x101C:
                result = target->m_situation == 9;
                break;
            case 0x100D:
                result = !m_stat->chk_over_ground();
                break;
            case 0x1014:
                result = (m_stat->m_flags & 0x4000) != 0;
                break;
            case 0x1013:
                result = (m_stat->m_flags & 0x200) != 0;
                break;
            case 0x100E:
                if (m_stat->m_floor->chk_key(&m_goalJointId) == true && m_stat->m_unkC0 == 1) {
                    result = true;
                } else {
                    result = false;
                }
                break;
            case 0x1009:
                result = get_script_value(cmd->m_args[1], 0) >= get_script_value(cmd->m_args[2], 0);
                break;
            case 0x100A:
                result = get_script_value(cmd->m_args[1], 0) <= get_script_value(cmd->m_args[2], 0);
                break;
            case 0x1007:
                result = get_script_value(cmd->m_args[1], 0) > get_script_value(cmd->m_args[2], 0);
                break;
            case 0x1008:
                result = get_script_value(cmd->m_args[1], 0) < get_script_value(cmd->m_args[2], 0);
                break;
            case 0x100B:
                result = m_stat->chk_stat_fpass();
                break;
            case 0x100C:
                result = cmd->m_args[1] == m_id;
                break;
            case 0x1011:
                result = cmd->m_args[1] == m_unk7A;
                break;
            case 0x100F:
                switch (cmd->m_args[1]) {
                    case 1:
                        result = m_stat->m_status == 0x1D;
                        break;
                    case 2:
                        result = m_stat->m_status == 0x1E;
                        break;
                }
                break;
            case 0x1015:
                result = (m_input->m_unk116 & 2) != 0;
                break;
            case 0x1017: {
                u8 kind = target->m_unk4;
                if (cmd->m_numArgs == 0) {
                    result = kind == 2;
                } else if (cmd->m_args[0] == 0) {
                    result = kind == 0;
                } else if (kind != 0) {
                    switch (cmd->m_args[0]) {
                        case 1:
                            result = kind == 2;
                            break;
                        case 2:
                            result = kind == 3;
                            break;
                        case 3:
                            result = kind <= 3;
                            break;
                        case 4:
                            result = kind == 4;
                            break;
                        case 5:
                            result = kind != 3;
                            break;
                        case 6:
                            result = kind >= 3;
                            break;
                        default:
                            result = true;
                            break;
                    }
                }
                break;
            }
            case 0x101A:
                result = (target->m_flags & 0x40000) != 0;
                break;
            case 0x1018: {
                float center = 0.5f * (m_stat->m_floor->m_edgeL.m_x + m_stat->m_floor->m_edgeR.m_x);
                u32 mask;
                if (m_stat->m_pos.m_x < center) {
                    mask = 0x40;
                } else {
                    mask = 0x80;
                }
                result = (m_stat->m_floor->m_flags & mask) != 0;
                if (result) {
                    for (int i = 0; i < aiMgr::NumChrs; i++) {
                        aiStat* stat = aiMgr::get_aiStat(&aiChrIdx(i));
                        if (stat->m_situation == 6) {
                            if (mask & 0x40) {
                                if (stat->m_pos.m_x < center) {
                                    result = false;
                                    break;
                                }
                            } else if (stat->m_pos.m_x > center) {
                                result = false;
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case 0x1019:
                result = m_stat->m_unk4 == 3;
                break;
            case 0x101D:
                result = true;
                if (aiChrIdx::IsValid(&m_input->m_target) && m_input->m_chrIdx.m_idx != m_input->m_target.m_idx) {
                    result = false;
                }
                break;
            case 0x101E:
                result = cmd->m_args[1] == m_stat->m_chrKind;
                break;
            case 0x101F:
                result = cmd->m_args[1] == target->m_chrKind;
                break;
        }
    }
    if (cmd->m_type == 7 || cmd->m_type == 0x17 || cmd->m_type == 0x19) {
        result = !result;
    }
    return result;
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

void aiAct::act_r_fall(Vec2f* stick, ipPadButton* button) {
    if (!(m_stat->m_flags & 1)) {
        set_id(0);
        return;
    }
    if (m_step == 0) {
        m_input->m_unk6C = 2;
        m_unk94 = 100;
        if (m_input->m_par.m_rank < 40) {
            m_unk0[0] = 100.0f;
        } else {
            m_unk0[0] = -1.0f;
            s8 rank = m_input->m_par.m_rank;
            m_unk0[0] += 0.32f * (100 - rank) * randf();
        }
        m_unk0[1] = -1.0f;
        m_step++;
    }
    if (m_step != 100) {
        if (m_unk0[0] > 0.0f) {
            m_unk0[0] -= 1.0f;
        } else if (m_stat->m_situation == 5) {
            s8 rank = m_input->m_par.m_rank;
            if (randf() < 0.0066000004f * rank) {
                if (m_stat->m_speed.length() > 0.5f) {
                    Vec2f move = m_stat->m_speed;
                    move *= 16.0f;
                    if (g_aiMgr->chk_cl_cross(&Vec2f(m_stat->m_pos.m_x, m_stat->m_pos.m_y),
                                              &Vec2f(m_stat->m_pos.m_x + move.m_x, m_stat->m_pos.m_y + move.m_y), 0xFF,
                                              NULL, NULL)) {
                        m_unk94 = 40;
                        m_step = 100;
                        m_stepFrame = 0;
                    }
                }
            } else {
                m_unk0[0] = 6.0f;
            }
        }
    }
    if (m_step == 100) {
        if (m_stepFrame < 16) {
            Vec2f move = m_stat->m_speed;
            move *= 16.0f - m_stepFrame;
            Vec2f hit;
            if (!g_aiMgr->chk_cl_cross(&Vec2f(m_stat->m_center.m_x, m_stat->m_center.m_y),
                                       &Vec2f(m_stat->m_center.m_x + move.m_x, m_stat->m_center.m_y + move.m_y), 0xFF,
                                       &hit, NULL)) {
                m_stepFrame = 16;
            } else {
                hit.sub(&Vec2f(m_stat->m_center.m_x, m_stat->m_center.m_y), &hit);
                float dist = hit.length();
                dist -= 0.65f * (aiParam::get_width(&m_input->m_chrIdx) + 0.5f * aiParam::get_height(&m_input->m_chrIdx));
                if (dist < m_stat->m_speed.length()) {
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                }
            }
        }
        if (m_stepFrame >= 16) {
            m_unk94 = 20;
            m_unk0[0] = -1.0f;
            m_step = 1;
            m_stepFrame = 0;
        }
    }
    if (m_step == 100) {
        return;
    }
    switch (m_step) {
        case 1:
            get_safe_fall(&m_goalPos.m_x, &m_goalPos.m_y);
            m_stepFrame = -(10.0f + 20.0f * randf());
            m_step++;
            if (m_stat->m_situation == 5) {
                float margin = -5.0f;
                switch (m_stat->m_chrKind) {
                    case 0x22:
                        margin = 10.0f;
                        break;
                }
                Vec2f edge;
                edge = m_stat->getNearFloorEdge();
                if (m_stat->chk_over_ground() || m_stat->m_pos.m_y + 10.0f * m_stat->m_speed.m_y > edge.m_y + margin) {
                    s8 rank = m_input->m_par.m_rank;
                    if (randf() < 0.033333335f * (rank - 40)) {
                        m_unk0[1] = -1.0f;
                        if (m_input->m_unk116 & 2) {
                            switch (m_stat->m_chrKind) {
                                case 0x22:
                                    if (randf() < 0.15f) {
                                        m_unk0[1] = 1.0f;
                                    }
                                    break;
                                default:
                                    if (randf() < 0.6f) {
                                        m_unk0[1] = 1.0f;
                                    }
                                    break;
                            }
                        }
                        m_step = 10;
                        m_stepFrame = 0.5f * (m_input->m_par.m_rank - 100);
                    }
                }
            } else if (!m_stat->chk_over_ground()) {
                set_id(0);
                m_input->change_md(3, &aiChrIdx(), 0, 0);
                m_nextId = 1;
                return;
            }
            break;
    }
    stick->m_x = 0.0625f * (m_goalPos.m_x - m_stat->m_pos.m_x);
    if (m_stat->m_speed.m_y < 0.0f && m_stat->m_pos.m_y < m_goalPos.m_y && m_stat->m_unkC0 == 1 &&
        (m_stat->m_floor->m_flags & 0x10000)) {
        stick->m_y = 1.0f;
        if (m_stat->m_unkA8 <= 0 && m_stat->m_status != 0xC) {
            switch (m_stat->m_chrKind) {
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
    }
    if (m_step == 2) {
        if (m_stepFrame >= 0) {
            m_step = 1;
            if (m_input->m_unk116 & 2) {
                if (m_stat->m_chrKind == 3 && m_stat->chk_over_ground() && m_stat->chk_stat_air_free() && randf() < 0.1f) {
                    stick->m_x = 0.0f;
                    stick->m_y = 0.0f;
                    button->m_mask |= soController::getButtonMask(soController::Pad_Button_Special);
                }
            }
        }
        return;
    }
    if (m_stepFrame >= 0 && !(m_stepFrame & 3)) {
        float range;
        float rate;
        stick->m_x = 0.0f;
        if (m_unk0[1] > 0.5f && m_stat->m_speed.lengthSq() < 10.889999f &&
            (rate = m_input->m_par.m_rankRate, range = m_input->m_par.m_workF14[1],
             m_stat->get_distance(0.3f * rate, &m_input->m_target) < 1.2f * range)) {
            Vec3f dir;
            m_stat->get_tgt_vector(0.0f, &dir, &m_input->m_target);
            if (nw4r::math::FAbs(dir.m_x) > nw4r::math::FAbs(dir.m_y)) {
                if (dir.m_x < -12.0f) {
                    stick->m_x = -1.0f;
                } else if (dir.m_x > 12.0f) {
                    stick->m_x = 1.0f;
                } else if (dir.m_y < -12.0f) {
                    stick->m_y = -1.0f;
                } else if (dir.m_y > 12.0f) {
                    stick->m_y = 1.0f;
                }
            } else {
                if (dir.m_y < -12.0f) {
                    stick->m_y = -1.0f;
                } else if (dir.m_x < -12.0f) {
                    stick->m_x = -1.0f;
                } else if (dir.m_x > 12.0f) {
                    stick->m_x = 1.0f;
                } else if (dir.m_y > 12.0f) {
                    stick->m_y = 1.0f;
                }
            }
            if (stick->m_y > 0.5f) {
                switch (m_stat->m_chrKind) {
                    case 0x12:
                    case 0x1F:
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        break;
                }
            } else if (stick->m_y < -0.5f) {
                switch (m_stat->m_chrKind) {
                    case 0:
                    case 2:
                    case 4:
                    case 5:
                    case 0xB:
                    case 0xE:
                    case 0xF:
                    case 0x10:
                    case 0x12:
                    case 0x18:
                    case 0x29:
                    case 0x2F:
                    case 0x30:
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        break;
                    case 0x1A:
                    case 0x1E:
                    case 0x2E:
                        if (randf() < 0.6f) {
                            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        }
                        break;
                }
            } else if (stick->m_x * m_stat->m_lr > 0.5f) {
                switch (m_stat->m_chrKind) {
                    case 1:
                    case 3:
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        break;
                    case 2:
                        break;
                    case 6:
                    case 0x2E:
                        if (randf() < 0.6f) {
                            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        }
                        break;
                }
            } else if (stick->m_x * m_stat->m_lr < -0.5f) {
                switch (m_stat->m_chrKind) {
                    case 7:
                    case 0xB:
                    case 0x30:
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        break;
                    case 6:
                        if (randf() < 0.6f) {
                            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        }
                        break;
                }
            } else {
                switch (m_stat->m_chrKind) {
                    case 0x23:
                    case 0x2E:
                        button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        break;
                    case 0x22:
                    case 0x2C:
                        if (randf() < 0.6f) {
                            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
                        }
                        break;
                }
            }
            if (!(button->m_mask & soController::getButtonMask(soController::Pad_Button_Guard))) {
                button->m_mask |= soController::getButtonMask(soController::Pad_Button_Attack);
            } else if (m_stat->m_unkC0 == 1 && (m_stat->m_floor->m_flags & 0x10000)) {
                button->m_mask &= ~soController::getButtonMask(soController::Pad_Button_Guard);
            }
        } else if (!(m_stat->m_unkC0 == 1 && (m_stat->m_floor->m_flags & 0x10000))) {
            button->m_mask |= soController::getButtonMask(soController::Pad_Button_Guard);
        }
    }
    if (m_stat->m_situation != 5) {
        m_input->change_md(0x66, &aiChrIdx(), 0, 0);
        m_nextId = 1;
    }
}

void aiAct::act_r_dfjump(Vec2f* stick, ipPadButton* button) {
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
                    m_nextId = get_c_req_id(0x6014, NULL, NULL, NULL);
                } else if (r < 0.7f) {
                    m_nextId = get_c_req_id(0x6011, NULL, NULL, NULL);
                } else {
                    m_nextId = get_c_req_id(0x6015, NULL, NULL, NULL);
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

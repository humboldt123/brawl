#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER
#include <ai/ai_enemy.h>
#include <ai/ai_input.h>
#include <ai/ai_param.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <ft/fighter.h>
#include <math.h>
#include <gf/gf_memory_util.h>
#include <mt/mt_common.h>
#include <ft/ft_manager.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_owner.h>
#include <gr/collision/gr_collision_status.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/collision/so_collision_catch_module_impl.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/model/so_model_module_simple.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/fox/wn_fox_land_master.h>
#include <wn/snake/wn_snake_rgb6_sight.h>

// The line work of one touch side of the object's ground collision (sora_melee 0x14D418, no map name).
extern "C" grCollisionLineWork* fn_27_14D418(StageObject* stageObject, int touchId);

// HYPOTHESIS: the Lucario aura ball charge record of the fighter data, as in wn_lucario_aura_ball.cpp (only the read fields).
struct ftLucarioAuraBallParam {
    s32 m_chargeLevelNum; // +0x0
    u8 unk4[0xC];
    s32 m_chargeLevelFrame; // +0x10
    u8 unk14[0x4];
    float m_scaleRate; // +0x18
    float m_scaleBase; // +0x1C
};

static inline float aiLengthOf(float lengthSq) {
    float length;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}


// The AI's own classification of the common fighter statuses (0 = none), read by status kind into aiStat 0x1BA.
// HYPOTHESIS: the namespace follows the sora_melee map ("aistat__initUniqStatusTable", lower case, apart from aiStat);
// the data names are descriptive and the category values are not named yet.
namespace aistat {

u8 s_uniqStatusTableReady;
u8 s_uniqStatusTable[NumUniqStatus];

} // namespace aistat

// aiStat: the CPU AI's per-character state snapshot and helper queries.

aiStat::aiStat() {
    if (!aistat::s_uniqStatusTableReady) {
        aistat::initUniqStatusTable();
    }
    m_chrIdx.m_idx = -1;
    m_unk1 = 0;
    m_unkB0 = -1;
    m_chrKind = -1;
    m_input = NULL;
    m_flags = 0x8000;
    m_transition = 0;
    m_markChecked = 0;
    m_markWeapon = NULL;
    m_chrStat = 0;
    m_center = Vec3f(0.0f, 0.0f, 0.0f);
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_scale = Vec3f(1.0f, 1.0f, 1.0f);
    m_accel = Vec2f(0.0f, 0.0f);
    m_speed = Vec2f(0.0f, 0.0f);
    m_sightSpeed.m_x = 0.0f;
    m_sightSpeed.m_y = 0.0f;
    m_sightPos.m_x = 0.0f;
    m_sightPos.m_y = 0.0f;
    m_lr = 1.0f;
    m_unkA4 = 0.0f;
    m_unkA8 = 0;
    m_unkB8 = 0;
    m_status = 0;
    m_floor = (AiClBlock*)g_aiMgr->m_work; // HYPOTHESIS: the manager's work area doubles as the "no floor" block
    m_unkC4 = 0.0f;
    m_hitCount = 0;
    m_unkCC = -1;
    m_team = -1;
    m_unkD0 = 0;
    m_damageTeam = 0;
    m_unkDC = 0.0f;
    m_unk4 = 0;
    m_unk1BD = 0;
    m_unk1BC = 0;
}

namespace aistat {

void initUniqStatusTable() {
    gfMemFill(s_uniqStatusTable, 0, NumUniqStatus);
    s_uniqStatusTable[Fighter::Status::Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Squat] = 1;
    s_uniqStatusTable[Fighter::Status::Squat_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Ottoto] = 1;
    s_uniqStatusTable[Fighter::Status::Ottoto_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Landing_Light] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Walk_F] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Walk_B] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Lift_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Lift_Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Hammer_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Hammer_Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Rebirth] = 1;
    s_uniqStatusTable[Fighter::Status::Turn] = 1;
    s_uniqStatusTable[Fighter::Status::Jump] = 2;
    s_uniqStatusTable[Fighter::Status::Jump_Aerial] = 2;
    s_uniqStatusTable[Fighter::Status::Fall] = 2;
    s_uniqStatusTable[Fighter::Status::Fall_Aerial] = 2;
    s_uniqStatusTable[Fighter::Status::Damage_Fall] = 2;
    s_uniqStatusTable[Fighter::Status::Warpstar_Jump] = 2;
    s_uniqStatusTable[Fighter::Status::Fly] = 2;
    s_uniqStatusTable[Fighter::Status::Dash] = 3;
    s_uniqStatusTable[Fighter::Status::Run] = 3;
    s_uniqStatusTable[Fighter::Status::Run_Brake] = 3;
    s_uniqStatusTable[Fighter::Status::Turn_Run] = 3;
    s_uniqStatusTable[Fighter::Status::Turn_Run_Brake] = 3;
    s_uniqStatusTable[Fighter::Status::Down] = 4;
    s_uniqStatusTable[Fighter::Status::Down_Wait] = 4;
    s_uniqStatusTable[Fighter::Status::Slip_Wait] = 4;
    s_uniqStatusTable[Fighter::Status::Damage] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Air] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Roll] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Reflect_Lr] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Reflect_U] = 5;
    s_uniqStatusTable[Fighter::Status::Escape] = 24;
    s_uniqStatusTable[Fighter::Status::Escape_F] = 24;
    s_uniqStatusTable[Fighter::Status::Escape_B] = 24;
    s_uniqStatusTable[Fighter::Status::Cliff_Catch_Move] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Catch] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Wait] = 6;
    s_uniqStatusTable[Fighter::Status::Air_Lasso_Hang] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Attack] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Climb] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Escape] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump1] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump2] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump3] = 7;
    s_uniqStatusTable[Fighter::Status::Ladder_Wait] = 8;
    s_uniqStatusTable[Fighter::Status::FuraFura_Stand] = 9;
    s_uniqStatusTable[Fighter::Status::FuraFura] = 9;
    s_uniqStatusTable[Fighter::Status::Bind] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Fly] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Fall] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Down] = 9;
    s_uniqStatusTable[Fighter::Status::Ice] = 9;
    s_uniqStatusTable[Fighter::Status::Bury] = 9;
    s_uniqStatusTable[Fighter::Status::Bury_Wait] = 9;
    s_uniqStatusTable[Fighter::Status::Clung_Diddy] = 9;
    s_uniqStatusTable[Fighter::Status::Clung_Damage_Diddy] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Drink] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Capture] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Thrown_Star] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Thrown] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Canceled] = 9;
    s_uniqStatusTable[Fighter::Status::Bitten_Wario_Start] = 9;
    s_uniqStatusTable[Fighter::Status::Bitten_Wario] = 9;
    s_uniqStatusTable[Fighter::Status::Yoshi_Egg] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Pulled] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Wait] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Damage] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Jump] = 9;
    s_uniqStatusTable[Fighter::Status::Shouldered_Donkey] = 9;
    s_uniqStatusTable[Fighter::Status::Damage_Song_Start] = 9;
    s_uniqStatusTable[Fighter::Status::Damage_Song] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Pulled_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Wait_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Damage_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Masterhand] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Bucyulus] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Cut_Bucyulus] = 9;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage_Fly] = 23;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage] = 23;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage_Fall] = 23;
    s_uniqStatusTable[Fighter::Status::Link_Final] = 23;
    s_uniqStatusTable[Fighter::Status::Metaknight_Final] = 23;
    s_uniqStatusTable[Fighter::Status::Kirby_Final_Damage_Fly] = 23;
    s_uniqStatusTable[Fighter::Status::Kirby_Final_Damage_Wait] = 23;
    s_uniqStatusTable[Fighter::Status::Capture_Gokulin] = 23;
    s_uniqStatusTable[Fighter::Status::Capture_Taboo] = 23;
    s_uniqStatusTable[Fighter::Status::Koopa_Dived] = 23;
    s_uniqStatusTable[Fighter::Status::Catch_Wait] = 10;
    s_uniqStatusTable[Fighter::Status::Catch_Attack] = 10;
    s_uniqStatusTable[Fighter::Status::Catch_Cut] = 11;
    s_uniqStatusTable[Fighter::Status::Throw] = 11;
    s_uniqStatusTable[Fighter::Status::Swim] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Wait] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_End] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Turn] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Jump] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Drown] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Dive] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Rise] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Up] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Drown_Out] = 12;
    s_uniqStatusTable[Fighter::Status::Attach_Wall] = 13;
    s_uniqStatusTable[Fighter::Status::Attach_Wall_Wait] = 13;
    s_uniqStatusTable[Fighter::Status::Fall_Special] = 14;
    s_uniqStatusTable[Fighter::Status::Dragoon_Ride] = 15;
    s_uniqStatusTable[Fighter::Status::Glide] = 16;
    s_uniqStatusTable[Fighter::Status::Warpstar] = 17;
    s_uniqStatusTable[Fighter::Status::Attack] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_100] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Dash] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_S3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Hi3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Lw3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_S4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Air] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S3] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_Dash] = 18;
    s_uniqStatusTable[Fighter::Status::Catch] = 20;
    s_uniqStatusTable[Fighter::Status::Catch_Dash] = 20;
    s_uniqStatusTable[Fighter::Status::Catch_Turn] = 20;
    s_uniqStatusTable[Fighter::Status::Attack_S4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_S4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Guard_On] = 21;
    s_uniqStatusTable[Fighter::Status::Guard] = 21;
    s_uniqStatusTable[Fighter::Status::Guard_Damage] = 21;
    s_uniqStatusTable[Fighter::Status::Jump_Squat] = 22;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Jump_Squat] = 22;
    s_uniqStatusTable[Fighter::Status::Hammer_Jump_Squat] = 22;
    s_uniqStatusTableReady = 1;
}

} // namespace aistat

// TODO: clean up, give variables real names
namespace jj_207364 {
extern "C" int fn_27_207364(int a, unsigned int b, int c, float f)
{
    if (a == 0x16 && f >= 3.0f) {
        return 1;
    }
    switch (b) {
    case 0:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        }
        break;
    case 1:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
        case 0x130:
        case 0x131:
        case 0x132:
            return 0x12;
        case 0x112:
        case 0x12e:
            return 0x13;
        case 0x117:
        case 0x118:
            return 1;
        case 0x11d:
            return 2;
        case 0x120:
        case 0x121:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
        case 0x127:
        case 0x128:
        case 0x129:
            return 0xa;
        case 0x12a:
        case 0x12b:
        case 0x12c:
        case 0x12d:
            return 0xb;
        }
        break;
    case 2:
        switch (a) {
        case 0x118:
            return 0x12;
        case 0x114:
        case 0x117:
            return 0x13;
        }
        break;
    case 41:
        switch (a) {
        case 0x118:
            return 0x12;
        case 0x114:
        case 0x117:
            return 0x13;
        }
        break;
    case 3:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        break;
    case 4:
        switch (a) {
        case 0x113:
        case 0x115:
        case 0x119:
        case 0x11a:
        case 0x11b:
        case 0x11c:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x14;
        }
        break;
    case 5:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x1ba) {
            return 0x12;
        }
        break;
    case 6:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 19:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x119) {
            return 0x12;
        }
        break;
    case 44:
        switch (a) {
        case 0x112:
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 7:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x113:
        case 0x119:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 8:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
        case 0x117:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 9:
        switch (a) {
        case 0x113:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            if (f < 43.0f) {
                return 0x13;
            }
            return 0x12;
        case 0x114:
        case 0x119:
        case 0x11a:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 20:
        switch (a) {
        case 0x113:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            if (f < 60.0f) {
                return 0x13;
            }
            return 0x12;
        case 0x114:
        case 0x11c:
        case 0x11d:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11f) {
            return 0x12;
        }
        break;
    case 10:
        switch (a) {
        case 0x113:
        case 0x11a:
            return 0x12;
        }
        break;
    case 26:
        switch (a) {
        case 0x113:
        case 0x11a:
            return 0x12;
        }
        break;
    case 11:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
            return 0x14;
        }
        if (a >= 0x11c && a <= 0x121) {
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 48:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
            return 0x14;
        }
        if (a >= 0x11c && a <= 0x121) {
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 12:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x11e:
            switch (c) {
            case 0x62:
            case 0x63:
            case 0x64:
            case 0x65:
            case 0x66:
                return 0x12;
            }
            break;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 13:
        switch (a) {
        case 0x112:
            return 0x12;
        }
        break;
    case 14:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x13;
        }
        if (a >= 0x11a && a <= 0x11d) {
            return 0x12;
        }
        break;
    case 15:
    case 16:
        switch (a) {
        case 0x113:
            return 0x12;
        }
        break;
    case 17:
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x13;
        }
        break;
    case 34:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x113:
        case 0x117:
        case 0x11a:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x120) {
            return 0x12;
        }
        break;
    case 18:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 21:
    case 49:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x12f) {
            return 0x12;
        }
        break;
    case 22:
        switch (a) {
        case 0x112:
        case 0x113:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11e) {
            return 0x12;
        }
        break;
    case 23:
        switch (a) {
        case 0x113:
            return 0x12;
        }
        if (a >= 0x11b && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 24:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x11b:
        case 0x11f:
            return 0x12;
        }
        break;
    case 25:
        switch (a) {
        case 0x114:
            return 0x12;
        }
        break;
    case 27:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x117:
            return 0x13;
        case 0x113:
        case 0x11b:
            return 0x14;
        }
        if (a >= 0x11b && a <= 0x129) {
            return 0x12;
        }
        break;
    case 29:
        switch (a) {
        case 0x114:
            return 0x12;
        }
        break;
    case 30:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return c == 0x1d1 ? 0x12 : 0;
        }
        if (a >= 0x119 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 31:
        switch (a) {
        case 0x112:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 32:
        switch (a) {
        case 0x114:
        case 0x115:
        case 0x137:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x128) {
            return 0x12;
        }
        if (a >= 0x12a && a <= 0x12e) {
            return 0x12;
        }
        break;
    case 33:
        switch (a) {
        case 0x113:
            if (f < 10.0f) {
                return 0x14;
            }
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11a) {
            return 0x12;
        }
        break;
    case 35:
        switch (a) {
        case 0x112:
        case 0x113:
            return 0x12;
        case 0x115:
        case 0x11b:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 37:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11d) {
            return 0x12;
        }
        break;
    case 47:
        switch (a) {
        case 0x112:
        case 0x125:
            return 0x12;
        case 0x113:
        case 0x115:
        case 0x11d:
        case 0x124:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x122) {
            return 0x12;
        }
        break;
    }
    return 0;
}
}

void aiStat::init(int chrIdx, int chrKind, aiInput* input, int unk) {
    gfMemFill(this, 0, sizeof(aiStat));
    if (chrIdx < 0 || chrKind == -1 || input == NULL) {
        m_chrIdx.m_idx = -1;
        m_chrKind = -1;
        m_input = NULL;
    } else {
        m_chrIdx.m_idx = chrIdx;
        m_chrKind = chrKind;
        m_input = input;
    }
    m_unkB0 = -1;
    m_unk1 = unk;
    m_flags = 0x8000;
    m_transition = 0;
    m_damageTeam = -1;
    m_taskId = 0;
    m_enableAway = -1;
    m_unk1B9 = 0;
    m_unk1BB = 0;
    m_hitCount = 0;
    m_markChecked = 0;
    m_markWeapon = NULL;
    m_chrStat = 0;
    m_center = Vec3f(0.0f, 0.0f, 0.0f);
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_scale = Vec3f(1.0f, 1.0f, 1.0f);
    m_accel = Vec2f(0.0f, 0.0f);
    m_speed = Vec2f(0.0f, 0.0f);
    m_sightSpeed.m_x = 0.0f;
    m_sightSpeed.m_y = 0.0f;
    m_sightPos.m_x = 0.0f;
    m_sightPos.m_y = 0.0f;
    m_lr = 1.0f;
    m_unkA4 = 0.0f;
    m_unkA8 = 0;
    m_unkB8 = 0;
    m_status = 0;
    m_floor = (AiClBlock*)g_aiMgr->m_work; // HYPOTHESIS: the manager's work area doubles as the "no floor" block
    m_unkC4 = 0.0f;
    m_unkCC = -1;
    m_team = -1;
    m_unkD0 = 0;
    m_unkD4 = 0;
    m_unkDC = 0.0f;
    m_unk4 = 0;
    m_unk1BD = 0;
    m_unk1BC = 0;
}

void aiStat::change(int chrIdx, int chrKind, aiInput* input, int unk) {
    if (chrIdx < 0 || chrKind == -1 || input == NULL) {
        m_chrIdx.m_idx = -1;
        m_chrKind = -1;
        m_input = NULL;
    } else {
        m_chrIdx.m_idx = chrIdx;
        m_chrKind = chrKind;
        m_input = input;
    }
    m_unk1 = unk;
}

void aiStat::update(int preparing) {
    if (m_flags & 0x40000000) {
        m_flags = 0x40008000;
        switch (m_chrKind) {
        case 0xb:
        case 0x15:
            m_flags |= 0x100;
            break;
        }
        m_status = -1;
        m_unkB8 = -1;
        set_floor_info(NULL);
        return;
    }
    // MATCH-ONLY: the module pointers are declared here, in the order of their registers, and read directly.
    Fighter* fighter = NULL;
    soModuleAccesser* acc;
    soWorkManageModule* work;
    soPostureModule* posture;
    soGroundModule* ground;
    soItemManageModule* item;
    soKineticModule* kinetic;
    aiWeaponMgr* weapons;
    m_flags = 0x8000;
    m_transition = 0;
    m_chrStat = 0;
    m_enableAway = -1;
    if (!aiChrIdx::IsPlayer(&m_chrIdx)) {
        set_floor_info(NULL);
        return;
    }
    ftManager* manager = g_ftManager;
    int entryId = manager->getEntryId(aiChrIdx::GetPlayerNo(&m_chrIdx));
    if (aiChrIdx::GetFighterNo(&m_chrIdx) == 0) {
        if (!manager->isFighterActivate(entryId, -1)) {
            fighter = NULL;
        } else {
            fighter = manager->getFighter(entryId, static_cast<u8>(manager->getCurrentFighterNo(entryId)));
        }
    } else {
        fighter = !manager->isSubFighterActivate(entryId) ? NULL : manager->getSubFighter(entryId);
    }
    if (fighter == NULL) {
        set_floor_info(NULL);
        return;
    }
    acc = soExternalValueAccesser::getModuleAccesser(fighter);
    work = acc->m_enumerationStart->m_workManageModule;
    m_unkB8 = m_status;
    m_status = acc->getStatusModule().getStatusKind();
    if (m_status == -1) {
        set_floor_info(NULL);
        return;
    }
    m_flags = 0x80000004;
    m_unk1BD = 0;
    m_unk1BC = 0;
    m_unk1C0 = 30.0f;
    switch (m_status) {
    case 0xbd:
    case 0x10b:
        m_flags |= 0x8000;
        break;
    }
    soStatusModule& status = acc->getStatusModule();
    if (status.isEnableTransitionTermGroup(1)) {
        m_transition |= 1;
    }
    if (status.isEnableTransitionTermGroup(4)) {
        m_transition |= 8;
    }
    if (status.isEnableTransitionTermGroup(5)) {
        m_transition |= 0x10;
    }
    if (status.isEnableTransitionTermGroup(6)) {
        m_transition |= 0x20;
    }
    if (status.isEnableTransitionTermGroup(7)) {
        m_transition |= 0x40;
    }
    if (status.isEnableTransitionTermGroup(8)) {
        m_transition |= 0x80;
    }
    if (status.isEnableTransitionTermGroup(0xb)) {
        m_transition |= 0x400;
    }
    if (status.isEnableTransitionTermGroup(0xe)) {
        m_transition |= 0x2000;
    }
    if (status.isEnableTransitionTermGroup(0xf)) {
        m_transition |= 0x4000;
    }
    if (status.isEnableTransitionTermGroup(0x10)) {
        m_transition |= 0x8000;
    }
    if (status.isEnableTransitionTermGroup(0x12)) {
        m_transition |= 0x20000;
    }
    u8 situation;
    if (m_status < 0 || static_cast<u32>(m_status) >= aistat::NumUniqStatus) {
        situation = 0;
    } else {
        situation = aistat::s_uniqStatusTable[m_status];
    }
    m_situation = situation;
    soMotionModule& motion = acc->getMotionModule();
    float frame = motion.getFrame();
    int motionKind = motion.getKind();
    if (m_situation == 0) {
        m_situation = jj_207364::fn_27_207364(m_status, m_chrKind, motionKind, frame);
    }
    if (motionKind == 0xa9) {
        m_flags |= 0x1400000;
    }
    switch (m_situation) {
    case 0x14:
        m_flags |= 0x40000;
        m_situation = 0x12;
        break;
    case 0xa:
        if (m_status == 0x39) {
            m_flags |= 0x4000;
        }
        break;
    }
    if (m_situation != 5) {
        m_hitCount = 0;
    }
    m_taskId = fighter->m_taskId;
    posture = acc->m_enumerationStart->m_postureModule;
    ground = acc->m_enumerationStart->m_groundModule;
    if (acc->m_enumerationStart->m_situationModule->getKind() != 5) {
        Vec2f move(m_pos);
        m_pos = posture->getPos();
        move.m_x = m_pos.m_x - move.m_x;
        move.m_y = m_pos.m_y - move.m_y;
        m_accel = move - m_speed;
        m_speed = move;
        soModelModule& model = acc->getModelModule();
        m_center = model.getNodeGlobalPosition(model.getCorrectNodeId(0x12d), false);
    }
    float scale = posture->getScale();
    m_scale.m_z = scale;
    m_scale.m_y = scale;
    m_scale.m_x = scale;
    m_lr = posture->getLr();
    Vec2f up = ground->getUpPos(0);
    Vec2f down = ground->getDownPos(0);
    m_unkA4 = up.m_y - down.m_y;
    if (ground->isTouch(1, 0)) {
        m_flags |= 0x4000000;
    }
    if (ground->isTouch(0x52, 0)) {
        m_flags |= 0x8000000;
    }
    if (ground->isTouch(0xa4, 0)) {
        m_flags |= 0x10000000;
    }
    m_unkC4 = acc->getDamageModule().getDamage(0);
    ftOwner* owner;
    if (aiChrIdx::GetFighterNo(&m_chrIdx) == 0) {
        owner = manager->getOwner(entryId);
    } else {
        owner = manager->getSubOwner(entryId);
    }
    m_team = owner->getTeam();
    m_unkCC = manager->getPointTeam(entryId);
    m_unkD0 = owner->getStockCount();
    m_unkDC = work->getFloat(0x11000003);
    int spent = work->getInt(0x10000001);
    // Nana reads Popo's parameters. BYTES: the original converts the kind in an inlined switch in the argument
    // (beq / b); the conditional gives the same order with one branch less. It is the only difference left here.
    ftKind kind = static_cast<ftKind>(m_chrKind);
    m_unkA8 = g_ftCommonDataAccesser.getParam(kind == Fighter_Nana ? kind = Fighter_Popo : kind)->unk60 - spent;
    if (manager->unk6c_80 && fighter->unk138_loupeDamage) {
        m_flags |= 0x10000;
    }
    item = acc->m_enumerationStart->m_itemManageModule;
    if (manager->m_isStamina) {
        if (work->isFlag(0x12000018)) {
            m_flags |= 0x8000;
        }
    }
    if (g_ftCommonDataAccesser.getFtStatusData(static_cast<ftKind>(m_chrKind), m_status)->unk0_5) {
        m_flags |= 0x80000;
    }
    if (acc->getStopModule().isDamage()) {
        m_flags |= 0x1000000;
    }
    if (work->isFlag(0x1200000e) || work->isFlag(0x1200000a)) {
        m_flags |= 0x100;
    }
    switch (work->getInt(0x10000023)) {
    case 0:
        break;
    case 5:
    case 6:
        m_flags |= 0x200000;
        break;
    }
    if (acc->getCollisionHitModule().getTotalStatus(0)) {
        m_flags |= 0x20000;
    }
    if (m_status == 0xbe && (m_flags & 0x20000)) {
        m_unk1BB = 0x73;
    }
    if (work->isFlag(0x1200000b)) {
        m_flags |= 0x1000;
        if (!work->isFlag(0x1200000c)) {
            m_flags |= 0x100;
        }
        int count = work->getInt(0x1000001c);
        if (count > 0 && count < 6) {
            m_flags |= 0x2000;
        }
    }
    if (work->isFlag(0x12000006) && !work->isFlag(0x12000007)) {
        m_flags |= 0x400;
    }
    if (work->isFlag(0x12000016)) {
        switch (m_chrKind) {
        case 0x16:
            m_chrStat |= 1;
            break;
        case 0x17:
            m_chrStat |= 1;
            break;
        case 0x1d:
            m_chrStat |= 2;
            break;
        }
    }
    switch (m_chrKind) {
    case 0x16:
    case 0x17:
    case 0x1d:
        if (work->isFlag(0x22000014)) {
            m_flags |= 0x100000;
        }
        break;
    }
    m_unk1B4 = 0;
    m_unk1B0 = 0;
    m_haveItemKind = static_cast<itKind>(-1);
    if (item->isHaveItem(0)) {
        m_flags |= 0x40;
        m_haveItemKind = item->getHaveItemKind(0);
        m_unk1B0 = item->getHaveItemTrait(0).m_mask;
        m_unk1B4 = item->getShootItemBullet(0);
        soItemInfo info;
        item->getHaveItemInfo(&info, 0);
        if (info.m_item != NULL) {
            m_unk1B8 = info.m_item->getParam(itValueAccesser::Specialized_Param_Int_AI_Pri);
        } else {
            m_unk1B8 = 1;
        }
    }
    m_unk1A8 = item->getPickableItemKind();
    int attachCount = item->getAttachItemCount();
    for (int i = 0; i < attachCount; i++) {
        soItemInfo info;
        item->getAttachItemInfo(&info, i);
        switch (info.m_item->m_kind) {
        case 1:
            m_flags |= 0x800000;
            break;
        }
    }
    kinetic = acc->m_enumerationStart->m_kineticModule;
    bool isFalling = true;
    if (!kinetic->getEnergy(2)->isEnable() || kinetic->getEnergy(2)->isSuspend() == true) {
        isFalling = false;
    } else if (work->isFlag(0x22000002) == true) {
        isFalling = false;
    } else if (kinetic->getSumSpeed(soKineticEnergy::ATTRIBUTE_MASK_MAIN).m_y >= 0.0f) {
        isFalling = false;
    }
    if (isFalling) {
        if (m_unk1B9 < 0xff) {
            m_unk1B9++;
        }
    } else {
        m_unk1B9 = 0;
    }
    if (m_status == 0x45 && acc->getCollisionAttackModule().isAttack(0, false)) {
        m_flags |= 0x10;
    }
    m_unkD4 = manager->getRankPoint(manager->getEntryId(aiChrIdx::GetPlayerNo(&m_chrIdx)));
    if (g_aiMgr->m_unk374 < m_unkD4) {
        g_aiMgr->m_unk374 = m_unkD4;
    }
    if (g_aiMgr->m_unk378 > m_unkD4) {
        g_aiMgr->m_unk378 = m_unkD4;
    }
    if (static_cast<u32>(preparing) == 1) {
        set_floor_info(NULL);
        return;
    }
    set_floor_info(fighter);

    // The fighters' own states.
    switch (static_cast<u32>(m_chrKind)) {
    case 0: {
        if (work->isFlag(0x1200003d)) {
            m_chrStat |= 1;
        }
        int charge = soValueAccesser::getConstantInt(acc, 0x5dc0, 0);
        if (work->getInt(0x10000040) < charge) {
            m_flags &= ~4;
        }
        switch (m_status) {
        case 0x116:
            break;
        case 0x115:
        case 0x117:
            m_chrStat |= 2;
            m_flags |= 8;
            break;
        }
        break;
    }
    case 1: {
        const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(1))->extendParam[0]);
        if (work->getInt(0x10000040) < param[0]) {
            m_flags &= ~4;
        }
        switch (m_status) {
        case 0x113:
            m_chrStat |= 1;
            break;
        case 0x112:
        case 0x12e:
            m_flags |= 8;
            break;
        case 0x115:
        case 0x131:
            m_chrStat |= 2;
            break;
        case 0x114:
            m_flags |= 0x30;
            break;
        case 0x116:
        case 0x133:
            m_flags |= 0x900;
            break;
        case 0x121:
        case 0x122:
        case 0x126:
        case 0x127:
            m_flags |= 0x4000;
            break;
        }
        if (m_unkB8 == 0x12c) {
            m_chrStat |= 4;
        }
        break;
    }
    case 2:
    case 41: {
        aiWeaponMgr* weapons = aiMgr::getWeaponMgr();
        int weaponKind = m_chrKind == 2 ? 3 : 0x8d;
        if (weapons->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), weaponKind) > 0) {
            m_chrStat |= 1;
        }
        if (m_chrKind == 2) {
            switch (m_status) {
            case 0x11b:
                m_flags |= 0x500;
                m_chrStat |= 2;
                break;
            }
        } else {
            switch (m_status) {
            case 0x11b:
                m_flags |= 0x500;
                m_chrStat |= 2;
                break;
            }
        }
        break;
    }
    case 3: {
        switch (m_status) {
        case 0x118:
            m_flags |= 8;
            break;
        case 0x127:
            m_flags |= 8;
        case 0x128:
        case 0x129:
        case 0x12a:
            m_flags |= 0x900;
            break;
        case 0x114:
            m_flags |= 0x10;
            break;
        }
        const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(3))->extendParam[0]);
        if (work->getInt(0x10000041) < param[0]) {
            m_flags &= ~4;
        }
        break;
    }
    case 4:
        switch (m_status) {
        case 0x113:
        case 0x119:
        case 0x11c:
            m_flags |= 0x10;
        case 0x11b:
            m_flags |= 0x20;
            break;
        case 0x120:
        case 0x121:
        case 0x122:
        case 0x123:
            m_flags |= 0x900;
            break;
        }
        break;
    case 11:
        switch (m_status) {
        case 0x117:
        case 0x118:
            m_flags |= 0x30;
            break;
        case 0x11a:
            m_flags |= 0x10;
            break;
        case 0x11e:
        case 0x11f:
            m_chrStat |= 1;
            break;
        case 0x116:
            m_flags |= 0x100;
            break;
        }
        break;
    case 48:
        m_flags |= 0x100;
        break;
    case 5: {
        switch (m_status) {
        case 0x12c:
            m_flags |= 0x20;
            if (__fabsf(m_speed.m_y) > 0.01f) {
                m_flags |= 0x10;
            }
            m_chrStat |= 8;
            break;
        case 0x114:
        case 0x129:
        case 0x12a:
            m_chrStat |= 0x10;
            break;
        case 0x11b:
        case 0x11c:
        case 0x11d:
        case 0x11e:
        case 0x11f:
        case 0x120:
        case 0x121:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x125:
            m_chrStat |= 1;
            m_flags |= 0x4000;
            m_situation = 0xa;
            break;
        case 0x116:
        case 0x12e:
            m_flags |= 0x400;
            break;
        }
        if (m_flags & 0x400) {
            m_flags |= 0x100;
        }
        // The copied ability.
        m_unkB0 = work->getInt(0x10000048);
        switch (static_cast<u32>(m_unkB0)) {
        case 1: {
            switch (m_status) {
            case 0x112:
            case 0x178:
                m_flags |= 8;
                break;
            }
            const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(1))->extendParam[0]);
            if (work->getInt(0x10000040) < param[0]) {
                m_flags &= ~4;
            }
            break;
        }
        case 3: {
            switch (m_status) {
            case 0x127:
            case 0x1b0:
                m_flags |= 8;
                break;
            }
            const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getParamSamusChargeShot(static_cast<ftKind>(5)));
            if (work->getInt(0x10000041) < param[0]) {
                m_flags &= ~4;
            }
            break;
        }
        case 33: {
            switch (m_status) {
            case 0x112:
            case 0x1ab:
                m_flags |= 8;
                break;
            }
            const ftLucarioAuraBallParam* param = g_ftCommonDataAccesser.getLucarioAuraBallParam(5);
            if (work->getInt(0x10000042) < param->m_chargeLevelNum) {
                m_flags &= ~4;
            }
            break;
        }
        case 22:
            switch (m_status) {
            case 0x137:
                m_flags |= 0x30;
                m_chrStat |= 2;
                break;
            }
            break;
        case 37:
            switch (m_status) {
            case 0x187:
            case 0x188:
                m_flags |= 0x10;
            case 0x189:
                m_flags |= 0x20;
                m_chrStat |= 4;
                break;
            }
            break;
        case 14:
            switch (m_status) {
            case 0x112:
            case 0x16c:
                m_flags |= 8;
                break;
            }
            if (!work->isFlag(0x1200003d)) {
                m_flags &= ~4;
            }
            break;
        case 30: {
            switch (m_status) {
            case 0x112:
            case 0x149:
                m_flags |= 8;
                break;
            }
            int charge = soValueAccesser::getConstantInt(acc, 0x5dc0, 0);
            if (work->getInt(0x10000040) < charge) {
                m_flags &= ~4;
            }
            break;
        }
        }
        break;
    }
    case 6:
    case 19:
    case 44: {
        // HYPOTHESIS: the blaster's aim statuses and the motions of the reflector special of Fox, Falco and Wolf.
        int aimStatus;
        int landMasterStatus;
        int motionFirst;
        int motionLast;
        u32 stat;
        switch (m_chrKind) {
        case 6:
            aimStatus = 0x117;
            landMasterStatus = 0x11e;
            motionFirst = 0x1d5;
            motionLast = 0x1d8;
            stat = 1;
            switch (m_status) {
            case 0x11a:
                m_flags |= 0x800000;
                break;
            case 0x112:
                if (motionKind != 0x1d0) {
                    m_chrStat |= 2;
                }
                break;
            }
            break;
        case 19:
            aimStatus = 0x117;
            landMasterStatus = 0x11b;
            motionFirst = 0x1d5;
            motionLast = 0x1d8;
            stat = 1;
            switch (m_status) {
            case 0x112:
                if (motionKind != 0x1d0) {
                    m_chrStat |= 2;
                }
                break;
            }
            break;
        case 44:
            aimStatus = 0x117;
            landMasterStatus = 0x11e;
            motionFirst = 0x1d1;
            motionLast = 0x1d4;
            stat = 1;
            switch (m_status) {
            case 0x11a:
                m_flags |= 0x800000;
                break;
            }
            break;
        }
        switch (m_status) {
        case 0x113:
            if (motionKind == motionFirst || motionKind == motionLast) {
                if (frame < 1.5f) {
                    m_chrStat |= stat;
                }
            } else {
                m_flags |= 0x10;
            }
            break;
        case 0x114:
            m_flags |= 0x2000000;
            break;
        case 0x115:
            m_flags |= 0x800000;
            break;
        default:
            if (m_status == aimStatus) {
                m_flags |= 0x10;
            } else if (m_status == landMasterStatus) {
                m_flags |= 0x900;
                soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
                if (articles.isExist(3)) {
                    wnFoxLandMaster* landMaster = dynamic_cast<wnFoxLandMaster*>(articles.getArticle(3));
                    if (landMaster != NULL) {
                        m_flags &= ~1;
                        switch (soExternalValueAccesser::getStatusKind(landMaster)) {
                        case 3:
                        case 6:
                            m_flags |= 1;
                            break;
                        }
                    }
                }
            }
            break;
        }
        break;
    }
    case 7:
        switch (m_status) {
        case 0x117:
        case 0x118:
        case 0x11b:
            m_flags |= 0x10;
            break;
        case 0x116:
        case 0x11e:
            m_flags |= 0x910;
            break;
        }
        switch (m_status) {
        case 0x114:
        case 0x117:
        case 0x118:
            m_flags |= 0x2000000;
            break;
        }
        break;
    case 8:
        switch (m_status) {
        case 0x118:
            m_flags |= 0x10;
            break;
        case 0x115:
            m_flags |= 0x30;
            break;
        }
        if (m_flags & 0x400) {
            m_flags |= 0x100;
        }
        break;
    case 9:
        switch (m_status) {
        case 0x114:
            break;
        case 0x113:
        case 0x115:
            m_flags |= 0x10;
            break;
        }
        break;
    case 10:
        switch (m_status) {
        case 0x11c:
            m_flags |= 0x10;
            break;
        }
        break;
    case 12:
        switch (m_status) {
        case 0x113:
        case 0x117:
            m_flags |= 0x10;
            break;
        case 0x11e:
            m_situation = 2;
            m_chrStat |= 1;
            break;
        case 0x116:
            m_flags |= 0x400;
            break;
        }
        if (m_flags & 0x400) {
            m_flags |= 0x100;
        }
        if (work->isFlag(0x1200003e)) {
            m_chrStat |= 2;
        }
        break;
    case 13:
        switch (m_status) {
        case 0x114:
            m_flags |= 0x2000000;
            break;
        }
        break;
    case 14:
        switch (m_status) {
        case 0x112:
        case 0x117:
            m_flags |= 8;
            break;
        case 0x114:
            m_flags |= 0x2000000;
            break;
        }
        if (!work->isFlag(0x1200003d)) {
            m_flags &= ~4;
        }
        break;
    case 15:
        switch (m_status) {
        case 0x113:
            m_flags |= 0x30;
            break;
        case 0x119:
        case 0x11c:
            m_chrStat |= 1;
            break;
        }
        break;
    case 16:
        switch (m_status) {
        case 0x113:
            m_flags |= 0x30;
            break;
        case 0x11b:
            m_chrStat |= 1;
            break;
        }
        break;
    case 17:
        switch (m_status) {
        case 0x11e:
            m_flags |= 0x800;
        case 0x116:
            m_flags |= 0x10;
            break;
        }
        break;
    case 18:
        if (work->getFloat(0x11000013) > 2.5f) {
            m_chrStat |= 1;
        }
        if (acc->getGenerateArticleManageModule().getNum(5) > 0) {
            m_flags = (m_flags & ~0x400) | 0x100;
            m_chrStat |= 2;
            switch (m_status) {
            case 0x11d:
            case 0x11e:
            case 0x125:
            case 0x12c:
                m_situation = 1;
                break;
            }
        }
        break;
    case 20:
        switch (m_status) {
        case 0x114:
            break;
        case 0x113:
        case 0x115:
            m_flags |= 0x10;
            break;
        }
        break;
    case 22:
        switch (m_status) {
        case 0x117:
            m_flags |= 0x30;
            break;
        case 0x113:
        case 0x114:
        case 0x119:
            m_flags |= 0x10;
            break;
        case 0x115:
            m_chrStat |= 2;
            break;
        }
        break;
    case 24:
        switch (m_status) {
        case 0x116:
            m_flags |= 0x400;
            break;
        }
        if (m_flags & 0x400) {
            m_flags |= 0x100;
        }
        break;
    case 25: {
        soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
        int num = articles.getNum(0);
        if (num < articles.getGenerateMaxNum(0)) {
            m_flags &= ~4;
        }
        if (num == 0) {
            m_chrStat |= 1;
        }
        switch (m_status) {
        case 0x116:
        case 0x117:
        case 0x118:
        case 0x119:
            m_flags |= 0x500;
            m_chrStat |= 2;
            break;
        }
        break;
    }
    case 26:
        switch (m_status) {
        case 0x11c:
            m_flags |= 0x10;
            break;
        }
        break;
    case 27: {
        switch (m_status) {
        case 0x11b:
        case 0x11c:
        case 0x124:
        case 0x127:
            m_flags |= 0x10;
            break;
        case 0x114:
        case 0x125:
            m_flags |= 0x2000000;
            break;
        case 0x116:
        case 0x12c:
        case 0x12d:
            m_flags |= 0x910;
            break;
        case 0x11e:
            m_chrStat |= 2;
            m_flags |= 0x4000;
            m_situation = 0xa;
            break;
        }
        if (work->isFlag(0x1200003e) || work->isFlag(0x1200003f)) {
            m_chrStat |= 1;
        }
        int num = itManager::getInstance()->getItemNum(static_cast<itKind>(2), 0, fighter->m_taskId, -1);
        if (num >= soValueAccesser::getConstantInt(acc, 0x5dc2, 0)) {
            m_chrStat |= 4;
        }
        break;
    }
    case 29: {
        float limit = work->getFloat(0x11000014);
        if (work->getFloat(0x11000013) < limit) {
            m_chrStat |= 1;
        }
        break;
    }
    case 30: {
        switch (m_status) {
        case 0x113:
        case 0x119:
        case 0x11b:
        case 0x11c:
            m_flags |= 0x30;
            break;
        case 0x112:
        case 0x117:
            m_flags |= 8;
            break;
        }
        float limit = work->getFloat(0x11000014);
        if (work->getFloat(0x11000013) < limit) {
            m_chrStat |= 1;
        }
        int charge = soValueAccesser::getConstantInt(acc, 0x5dc0, 0);
        if (work->getInt(0x10000040) < charge) {
            m_flags &= ~4;
        }
        break;
    }
    case 31: {
        float limit = work->getFloat(0x11000014);
        if (work->getFloat(0x11000013) < limit) {
            m_chrStat |= 1;
        }
        switch (m_status) {
        case 0x25:
            m_chrStat |= 2;
            break;
        }
        break;
    }
    case 32:
        switch (m_status) {
        case 0x122:
            break;
        case 0x12a:
            m_flags |= 0x10;
            m_chrStat |= 2;
            if (m_speed.m_y < 0.5f) {
                m_chrStat |= 4;
            }
            break;
        case 0x11b:
        case 0x11c:
        case 0x11d:
        case 0x11e:
        case 0x11f:
        case 0x120:
        case 0x121:
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
            m_chrStat |= 1;
            m_flags |= 0x4000;
            m_situation = 0xa;
            break;
        case 0x116:
        case 0x138:
        case 0x139:
            m_flags |= 0x500;
            break;
        }
        break;
    case 33: {
        const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(0x21))->extendParam[0]);
        if (work->getInt(0x10000042) < param[0]) {
            m_flags &= ~4;
        }
        switch (m_status) {
        case 0x112:
        case 0x117:
            m_flags |= 8;
            break;
        case 0x114:
            m_flags |= 0x2000000;
            break;
        case 0x122:
        case 0x123:
            m_flags |= 0x800;
        case 0x121:
            m_flags |= 0x100;
            break;
        }
        break;
    }
    case 34:
        switch (m_status) {
        case 0x113:
        case 0x11b:
            m_flags |= 0x10;
            break;
        }
        break;
    case 35: {
        switch (m_status) {
        case 0x115:
        case 0x11b:
            m_flags |= 8;
            break;
        }
        int num = itManager::getInstance()->getItemNum(static_cast<itKind>(0x57), 0, fighter->m_taskId, -1);
        if (num < soValueAccesser::getConstantInt(acc, 0x5dc7, 0)) {
            m_chrStat |= 1;
        }
        float limit = soValueAccesser::getConstantFloat(acc, 0xfcf, 0);
        if (work->getFloat(0x11000014) < limit) {
            m_flags &= ~4;
        }
        if (work->isFlag(0x12000042)) {
            m_flags = (m_flags & ~0x400) | 0x100;
        }
        break;
    }
    case 21: {
        switch (m_status) {
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
        case 0x127:
        case 0x128:
        case 0x129:
        case 0x12c:
        case 0x12d:
            m_flags |= 0x30;
            break;
        case 0x116:
            m_flags |= 0x100;
            break;
        }
        soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
        int num = articles.getNum(0);
        if (num < articles.getGenerateMaxNum(0)) {
            const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(0x15))->extendParam[1]);
            if (work->getInt(0x10000043) >= param[6]) {
                m_chrStat |= 1;
            }
        }
        if (work->isFlag(0x1200003f)) {
            m_chrStat |= 2;
        }
        break;
    }
    case 49: {
        m_flags |= 0x100;
        switch (m_status) {
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
        case 0x127:
        case 0x128:
        case 0x129:
        case 0x12c:
        case 0x12d:
            m_flags |= 0x30;
            break;
        }
        soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
        int num = articles.getNum(0);
        if (num < articles.getGenerateMaxNum(0)) {
            const s32* param = static_cast<const s32*>(g_ftCommonDataAccesser.getData(static_cast<ftKind>(0x31))->extendParam[1]);
            if (work->getInt(0x10000043) >= param[6]) {
                m_chrStat |= 1;
            }
        }
        if (work->isFlag(0x1200003f)) {
            m_chrStat |= 2;
        }
        break;
    }
    case 37:
        switch (m_status) {
        case 0x119:
        case 0x11a:
            m_flags |= 0x10;
        case 0x11b:
            m_flags |= 0x20;
            break;
        case 0x116:
        case 0x11e:
        case 0x11f:
            m_flags |= 0x100;
            break;
        }
        break;
    case 46: {
        aiWeaponMgr* weapons = g_aiMgr->m_weaponMgr;
        if (weapons->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), 0x18) > 0) {
            m_chrStat |= 1;
        }
        if (weapons->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), 0x16) > 0) {
            m_chrStat |= 2;
        }
        switch (m_status) {
        case 0x131:
            m_chrStat |= 4;
            m_situation = 0xf;
            break;
        case 0x117:
            m_chrStat |= 8;
            break;
        case 0x33:
            if (motionKind == 0x62) {
                m_chrStat |= 0x10;
            }
            break;
        case 0x11f:
            m_chrStat |= 0x20;
            break;
        }
        break;
    }
    case 47:
        switch (m_status) {
        case 0x117:
            m_flags |= 0x10;
            break;
        case 0x11e:
        case 0x122:
            m_flags |= 0x10;
        case 0x120:
            m_flags |= 0x20;
            break;
        case 0x116:
            m_flags |= 0x910;
            break;
        }
        break;
    }

    // The weapons and items around the character.
    weapons = g_aiMgr->m_weaponMgr;
    if (!(m_flags & 0x80)) {
        if (weapons->search1(-1, 0x18) > 0) {
            while (aiWeapon* weapon = weapons->enum_searched()) {
                if (weapon->m_team != m_team && weapon->m_constraintParentId == fighter->m_taskId) {
                    m_flags |= 0x80;
                    break;
                }
            }
        } else if (weapons->search_item(0xc) > 0) {
            while (aiWeapon* weapon = weapons->enum_searched()) {
                if (weapon->m_constraintParentId == fighter->m_taskId) {
                    m_flags |= 0x80;
                    break;
                }
            }
        }
    }
    if (!(m_flags & 0x800000)) {
        if (weapons->search_item(0x82) > 0) {
            while (aiWeapon* weapon = weapons->enum_searched()) {
                Vec3f diff;
                diff = m_center - weapon->m_pos;
                if (diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y) < weapon->m_radius * weapon->m_radius) {
                    m_flags |= 0x800000;
                }
            }
        }
    }
    aiInput* input = m_input;
    int extra;
    if (randi(100) < input->m_par.m_workB4C[7]) {
        extra = input->m_par.m_workB4C[6];
    } else {
        extra = 0;
    }
    s16 markFrames = input->m_par.m_workB4C[4] + (extra + randi(input->m_par.m_workB4C[5] + 1));
    u8 seen[4];
    float range = m_input->m_par.m_workF14[7];
    weapons->mark_wpn_update(m_marks, 4, seen, markFrames, &m_pos, range, m_team);
    m_markChecked = false;
    m_markWeapon = NULL;

    // Where the character (or the thing it steers) is aiming.
    if (chk_chr_stat(4, 0x2e)) {
        soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
        if (articles.isExist(9)) {
            wnSnakeRgb6Sight* sight = dynamic_cast<wnSnakeRgb6Sight*>(articles.getArticle(9));
            if (sight != NULL) {
                m_sightPos.m_x = soExternalValueAccesser::getWorkFloat(sight, 0x11000003);
                m_sightPos.m_y = soExternalValueAccesser::getWorkFloat(sight, 0x11000004);
                m_pos.m_x = m_center.m_x = m_sightPos.m_x;
                m_pos.m_y = m_center.m_y = m_sightPos.m_y;
                m_pos.m_z = m_center.m_z = 0.0f;
                m_flags |= 0x100;
            }
        }
    } else if (m_situation == 0xf) {
        soItemInfo info;
        acc->getItemManageModule().getHaveItemInfo(&info, 1);
        if (info.m_item != NULL) {
            soWorkManageModule& itemWork = soExternalValueAccesser::getModuleAccesser(info.m_item)->getWorkManageModule();
            m_sightPos.m_x = itemWork.getFloat(0x11000007);
            m_sightPos.m_y = itemWork.getFloat(0x11000008);
            m_pos.m_x = m_center.m_x = m_sightPos.m_x;
            m_pos.m_y = m_center.m_y = m_sightPos.m_y;
            m_pos.m_z = m_center.m_z = 0.0f;
            m_flags |= 0x100;
        }
    } else if (m_chrKind == 1 && (m_flags & 0x800)) {
        m_sightPos.m_x = work->getInt(0x10000043);
    } else if (m_chrKind == 0x21 && (m_flags & 0x800)) {
        float degrees = work->getFloat(0x21000004) - 90.0f;
        float angle = 0.017453292f * degrees;
        m_sightPos.m_x = m_lr * (-1.0f * static_cast<float>(cos(angle)));
        m_sightPos.m_y = sin(angle);
    } else {
        int weaponKind = -1;
        switch (m_chrKind) {
        case 7:
            switch (m_status) {
            case 0x115:
            case 0x11d:
                weaponKind = 0xb;
                break;
            case 0x116:
            case 0x11e:
                weaponKind = 0x7f;
                break;
            }
            break;
        case 10:
            switch (m_status) {
            case 0x117:
                weaponKind = 0x66;
                break;
            case 0x11a:
                weaponKind = 0x68;
                break;
            }
            break;
        case 26:
            switch (m_status) {
            case 0x117:
                weaponKind = 0x4d;
                break;
            case 0x11a:
                weaponKind = 0x4f;
                break;
            }
            break;
        case 13:
            if (m_status == 0x117) {
                weaponKind = 0x29;
            }
            break;
        case 23:
            if (m_status == 0x11a) {
                weaponKind = 0x5b;
            }
            break;
        case 46:
            if (m_status == 0x11f) {
                weaponKind = 0x1d;
            }
            break;
        }
        if (weaponKind != -1) {
            if (weapons->search1(aiChrIdx::GetPlayerNo(&m_chrIdx), weaponKind) <= 0) {
                switch (weaponKind) {
                case 0x4f:
                case 0x68:
                    m_unk4 = 4;
                    break;
                }
                weaponKind = -1;
            }
        }
        if (weaponKind != -1) {
            aiWeapon* weapon = weapons->enum_searched();
            switch (weaponKind) {
            case 0xb:
                if (__fabsf(weapon->m_pos.m_x - m_center.m_x) < 10.0f * m_scale.m_x) {
                    m_chrStat |= 1;
                }
                break;
            case 0x4f:
            case 0x68:
                if (!(m_flags & 1)) {
                    Vec2f diff;
                    Vec2f velocity;
                    diff.m_x = m_center.m_x - weapon->m_pos.m_x;
                    diff.m_y = m_center.m_y - weapon->m_pos.m_y;
                    velocity.m_x = weapon->m_velocity.m_x;
                    velocity.m_y = weapon->m_velocity.m_y;
                    float dist = diff.length();
                    if (!(dist > 80.0f * m_scale.m_x) && !(dist <= 0.01f) && !(velocity.length() <= 0.01f)) {
                        diff.normalize();
                        velocity.normalize();
                        if (diff.m_x * velocity.m_x + diff.m_y * velocity.m_y > 0.1f) {
                            m_flags |= 0x100;
                        }
                        m_situation = 0;
                        m_chrStat |= 1;
                    }
                }
                if (!(m_chrStat & 1)) {
                    m_unk4 = 1;
                }
            default:
                m_sightPos.m_x = weapon->m_pos.m_x;
                m_sightPos.m_y = weapon->m_pos.m_y;
                m_sightSpeed.m_x = weapon->m_velocity.m_x;
                m_sightSpeed.m_y = weapon->m_velocity.m_y;
                m_flags |= 0x200;
                break;
            }
        } else {
            m_sightPos = m_sightSpeed = Vec2f(0.0f, 0.0f);
        }
    }
    if (m_unk1BB != 0) {
        m_flags |= 0x100;
        m_unk1BB--;
    }

    // HYPOTHESIS: m_unk4 is the phase of the attack (2 = before the hit, 3 = hitting, 4 = after); m_unk1BC / m_unk1BD are
    // the frames until its first and last hit.
    if (m_situation != 0x12 && m_status != 0x76) {
        m_unk4 = 0;
    } else {
        bool checkHit = true;
        const int& chrKind = m_chrKind; // MATCH-ONLY: the reference makes searchAtkData below load the kind again.
        switch (chrKind) {
        case 10:
            switch (m_status) {
            case 0x11a:
                checkHit = false;
                break;
            }
            break;
        case 26:
            switch (m_status) {
            case 0x11a:
                checkHit = false;
                break;
            }
            break;
        }
        if (checkHit) {
            tag_AI_ATK_DATA* atk = static_cast<tag_AI_ATK_DATA*>(g_aiMgr->searchAtkData(m_chrKind, motionKind));
            switch (m_status) {
            case 0x2c:
            case 0x2f:
            case 0x32:
            case 0xa1:
                if (frame < 8.0f) {
                    m_unk1BC = static_cast<int>(8.0f - frame);
                }
                break;
            }
            if (atk != NULL) {
                float first = atk->m_firstFrame - frame - 1.0f;
                if (first < 0.0f) {
                    first = 0.0f;
                } else if (first > 255.0f) {
                    first = 255.0f;
                }
                m_unk1BC = static_cast<int>(first);
                float last = atk->m_lastFrame - frame - 1.0f;
                if (last < 0.0f) {
                    last = 0.0f;
                } else if (last > 255.0f) {
                    last = 255.0f;
                }
                m_unk1BD = static_cast<int>(last);
                m_unk1C0 = 3.0f + atk->m_unkC;
                if (atk->m_firstFrame > 10 && frame < static_cast<float>(atk->m_firstFrame - 10)) {
                    m_unk4 = 1;
                    checkHit = false;
                }
            }
        }
        if (checkHit) {
            const soModuleEnumeration* modules = acc->m_enumerationStart;
            soCollisionAttackModule& attack = *modules->m_collisionAttackModule;
            soCollisionCatchModule* catchModule = static_cast<soCollisionCatchModule*>(modules->m_collisionCatchModule);
            if (m_unk4 == 3) {
                if (!attack.isAttack(0, false) && !catchModule->isCatch(0)) {
                    m_unk4 = 4;
                }
            } else if (attack.isAttack(0, false) || catchModule->isCatch(0)) {
                m_unk4 = 3;
            } else if (m_unk4 < 2) {
                m_unk4 = 2;
            }
        }
        if (m_unk4 == 2 && m_unk1BC < 1) {
            m_unk1BC = 1;
        }
    }
    if ((m_flags & 0x800) || m_situation == 0xf) {
        if (!g_aiMgr->m_unk385) {
            g_aiMgr->m_unk385 = 1;
        }
    }
}

void aiStat::update_enemy(aiEnemy* enemy, const aiChrIdx* chrIdx) {
    init(-1, -1, NULL, 0);
    m_chrIdx = *chrIdx;
    m_flags = 0x80000004;
    if ((enemy->m_flags & 2) == 0) {
        m_flags |= 1;
    }
    m_status = enemy->m_status;
    m_center.m_x = enemy->m_pos.m_x;
    m_center.m_y = enemy->m_pos.m_y;
    m_center.m_z = enemy->m_pos.m_z;
    m_pos.m_x = m_center.m_x;
    m_pos.m_y = m_center.m_y;
    m_pos.m_z = m_center.m_z;
    m_speed.m_x = enemy->m_move.m_x;
    m_speed.m_y = enemy->m_move.m_y;
    m_lr = enemy->m_lr;
    set_floor_info(0);
}

void aiStat::set_floor_info(StageObject* stageObject) {
    aiMgr* mgr = g_aiMgr;
    float limit;
    switch (mgr->m_stageKind) {
    case 0xd:
    case 0x1e:
        limit = -20.0f;
        break;
    case 8:
        limit = -5.0f;
        break;
    default:
        limit = -9999.9f;
        break;
    }
    m_floor = NULL;
    if (stageObject != NULL) {
        soGroundModule& ground = soExternalValueAccesser::getModuleAccesser(stageObject)->getGroundModule();
        if (ground.isStCliff(0) || ground.isTouch(8, 0)) {
            Vec3f pos(m_pos.m_x, 1.0f + m_pos.m_y, m_pos.m_z);
            if (ground.isStCliff(0)) {
                grCollStatus* collStatus = ground.getCollStatus(0);
                if (collStatus != NULL) {
                    Vec2f cliffPos = collStatus->m_cliffPos;
                    pos = Vec3f(cliffPos.m_x + 3.0f * m_lr, 5.0f + cliffPos.m_y, 0.0f);
                    mgr->get_under_floor(&pos, &m_floor, NULL, -1, -9999.9f, 0.0f, 0.0f);
                }
            } else {
                grCollisionLineWork* lineWork = fn_27_14D418(stageObject, grCollStatus::Touch_Down);
                m_floor = mgr->search_blk(lineWork->m_collision, lineWork->m_collisionJoint, lineWork->m_collisionLine);
            }
            if (m_floor == NULL || !(m_floor->m_flags & 2)) {
                AiClBlock* found = NULL;
                AiClBlock* fallback = NULL;
                mgr->get_under_floor(&pos, &found, &fallback, -1, limit, m_speed.m_x, m_speed.m_y);
                m_floor = fallback;
                m_unkC0 = 2;
            } else {
                m_unkC0 = 0;
            }
            if (m_floor->m_flags & 0x400) {
                AiClBlock* found = NULL;
                if (mgr->get_under_floor(&pos, &found, NULL, -1, limit, m_speed.m_x, m_speed.m_y)) {
                    m_floor = found;
                }
            }
        } else {
            m_flags |= 1;
        }
    }
    if (m_floor == NULL) {
        AiClBlock* found = NULL;
        AiClBlock* fallback = NULL;
        if (!mgr->get_under_floor(&m_pos, &found, &fallback, -1, limit, m_speed.m_x, m_speed.m_y)) {
            m_floor = fallback;
            m_unkC0 = 2;
            m_flags |= 2;
        } else {
            m_floor = found;
            m_unkC0 = 1;
        }
        if (m_floor == NULL) {
            m_floor = (AiClBlock*)g_aiMgr->m_work; // HYPOTHESIS: the manager's work area doubles as the "no floor" block
        }
    }
    if (m_unkC0 != 2 && (m_floor->m_flags & 0x20000) && m_floor->m_unk14 < -0.01f) {
        Vec3f pos = m_pos;
        pos.m_y = m_floor->m_top - 1.0f;
        if (!mgr->get_under_floor(&pos, NULL, NULL, -1, limit, m_speed.m_x, m_speed.m_y)) {
            m_flags |= 2;
        }
    }
}

int aiStat::chk_over_ground() {
    if (!(((m_flags & 1) != 0 || (m_floor->m_flags & 0x20000) != 0) && (u8)(m_situation + 250) > 1)) {
        return 1;
    }
    return ((m_flags >> 1) & 1) ^ 1;
}

int aiStat::chk_over_ground1(aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    if (!((stat->m_flags & 1) != 0 || (stat->m_floor->m_flags & 0x20000) != 0) || (u8)(stat->m_situation + 250) <= 1) {
        return 1;
    }
    return ((stat->m_flags >> 1) & 1) ^ 1;
}

u32 aiStat::chk_over_ground(Vec3f* pos) {
    return g_aiMgr->get_under_floor(pos, NULL, NULL, -1, -9999.9f, 0.0f, 0.0f);
}

bool aiStat::chk_stat_gr_free() {
    if (m_situation == 1) {
        return true;
    }
    return (m_transition & 0x99) == 0x99;
}

bool aiStat::chk_stat_air_free() {
    if (m_situation == 2) {
        return true;
    }
    return (m_transition & 0x6400) == 0x6400;
}

bool aiStat::chk_transition(u32 mask) {
    return (m_transition & mask) != 0;
}

bool aiStat::chk_chr_stat(u32 mask, int chrKind) {
    if (chrKind == -1 || chrKind == m_chrKind) {
        if ((m_chrStat & mask) != 0) {
            return true;
        }
    }
    return false;
}

bool aiStat::chk_near_deadarea() {
    aiMgr* mgr = g_aiMgr;
    float width = aiParam::get_width(&m_chrIdx);
    if (m_pos.m_x - width < 70.0f + mgr->m_areaLeft
        || m_pos.m_x + width > mgr->m_areaRight - 70.0f) {
        return true;
    }
    return false;
}

float aiStat::get_range(float scale, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    float range;
    if (scale <= 0.001f) {
        range = m_lr * (stat->m_pos.m_x - m_pos.m_x);
    } else {
        Vec3f vec;
        get_tgt_vector(scale, &vec, target);
        range = vec.m_x * m_lr;
    }
    if (range >= 0.0f) {
        if (m_input != 0) {
            float targetWidth = aiParam::get_width(target);
            float selfWidth = aiParam::get_width(&m_chrIdx);
            range = range - (selfWidth + targetWidth);
        }
        if (range < 0.0001f) {
            range = 0.0001f;
        }
    } else {
        if (m_input != 0) {
            float targetWidth = aiParam::get_width(target);
            float selfWidth = aiParam::get_width(&m_chrIdx);
            range = range + (selfWidth + targetWidth);
        }
        if (range > -0.0001f) {
            range = -0.0001f;
        }
    }
    return range;
}

float aiStat::get_distance(float scale, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    Vec3f vec;
    if (scale <= 0.001f) {
        vec = stat->m_center - m_center;
    } else {
        get_tgt_vector(scale, &vec, target);
    }
    float dist = aiLengthOf(vec.m_z * vec.m_z + (vec.m_x * vec.m_x + vec.m_y * vec.m_y));
    float targetWidth = aiParam::get_width(target);
    float selfWidth = aiParam::get_width(&m_chrIdx);
    dist = dist - (selfWidth + targetWidth);
    if (dist < 0.0001f) {
        dist = 0.0001f;
    }
    return dist;
}

void aiStat::get_tgt_vector(float scale, Vec3f* out, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    if (m_chrIdx.m_idx == target->m_idx) {
        *out = Vec3f(9999.9f, 0.0f, 0.0f);
    } else {
        float speed;
        Vec3f diff = stat->m_center - m_center;
        Vec2f relSpeed = stat->m_speed - m_speed;
        speed = relSpeed.lengthSq();
        if ((float)fabs(speed) <= 1.17549435e-38f) {
            speed = 0.0f;
        } else {
            speed = speed * rsqrtf(speed);
        }
        if (speed < 0.0001f) {
            *out = diff;
        } else {
            float dist = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            if ((float)fabs(dist) <= 1.17549435e-38f) {
                dist = 0.0f;
            } else {
                dist = dist * rsqrtf(dist);
            }
            float time = dist / speed;
            if (scale > time) {
                scale = scale * 0.1f + time * 0.9f;
            }
            out->m_x = stat->m_center.m_x + scale * (stat->m_speed.m_x - m_speed.m_x);
            out->m_y = stat->m_center.m_y + scale * (stat->m_speed.m_y - m_speed.m_y);
            out->m_z = stat->m_center.m_z;
            Vec3fSub(out, out, &m_center);
        }
    }
}

float aiStat::get_lr_tgt(aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    float dx = (stat->m_pos - m_pos).m_x;
    if (__fabsf(dx) < 0.01f) {
        return m_lr;
    }
    if (dx < 0.0f) {
        return -1.0f;
    }
    return 1.0f;
}

float aiStat::get_range_floor(float scale, Vec3f* pos) {
    AiClBlock* floor = m_floor;
    Vec2f edgeL = floor->m_edgeL;
    Vec2f edgeR = floor->m_edgeR;
    float range;
    float sign = 1.0f;
    if (m_unkC0 == 2) {
        float x = pos->m_x;
        if (x < edgeL.m_x) {
            sign = -1.0f;
            range = __fabsf(x - edgeL.m_x);
        } else if (x > edgeR.m_x) {
            sign = -1.0f;
            range = __fabsf(x - edgeR.m_x);
        } else {
            float toLeft = x - edgeL.m_x;
            float toRight = x - edgeR.m_x;
            toLeft = __fabsf(toLeft);
            toRight = __fabsf(toRight);
            float d;
            if (toLeft < toRight) {
                d = -toLeft * scale;
            } else {
                d = toRight * scale;
            }
            range = __fabsf(d);
        }
    } else {
        float edge;
        if (scale > 0.0f) {
            edge = edgeR.m_x;
        } else {
            edge = edgeL.m_x;
        }
        range = scale * (edge - pos->m_x);
    }
    range -= aiParam::get_width(&m_chrIdx);
    if (range < 0.001f) {
        range = 0.001f;
    }
    return range * sign;
}

Vec2f aiStat::getNearFloorEdge() {
    AiClBlock* floor = m_floor;
    if (m_pos.m_x < 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x)) {
        return floor->m_edgeL;
    }
    return floor->m_edgeR;
}

float aiStat::calcArraiveFrameX(float target) {
    return calc_arraive_f(target - m_pos.m_x, m_speed.m_x, m_accel.m_x);
}

float aiStat::calcArraiveFrameY(float target) {
    return calc_arraive_f(target - m_pos.m_y, m_speed.m_y, m_accel.m_y);
}

// Distance covered after `frame` frames from speed `speed` under constant
// acceleration `accel` (the game's discrete-step form of v*t + a*t^2/2).
static inline float calc_arraive_d(float frame, float speed, float accel) {
    return speed * frame + (0.5f * ((0.5f + frame) * (accel * (0.5f + frame))) - 0.125f * accel);
}

float aiStat::calcArraivePosX(float frame) {
    return m_pos.m_x + calc_arraive_d(frame, m_speed.m_x, m_accel.m_x);
}

float aiStat::calcArraivePosY(float frame) {
    return m_pos.m_y + calc_arraive_d(frame, m_speed.m_y, m_accel.m_y);
}

float calc_arraive_f(float dist, float vel, float acc) {
    if (vel * acc >= 0.0f) {
        if (dist > 0.0f) {
            if (vel <= 0.0f && acc <= 0.0f) {
                return -1.0f;
            }
        } else if (vel >= 0.0f && acc >= 0.0f) {
            return -1.0f;
        }
    }
    float absAcc = __fabsf(acc);
    if (absAcc < 0.001f) {
        float absVel = __fabsf(vel);
        if (absVel < 0.001f) {
            return -1.0f;
        }
        return dist / vel;
    }
    float t = -(vel / acc);
    float r = mtSqrtf(__fabsf((0.125f * acc + (dist - calc_arraive_d(t, vel, acc))) / (0.5f * acc)));
    return (r - 0.5f) + t;
}

aiWeaponMark* aiStat::getMarkWeapon() {
    if (!m_markChecked) {
        int i;
        aiWeaponMark* best;
        int bestFrames;
        float speedSq;
        float radius;
        float height;
        int frames;
        best = NULL;
        bestFrames = 999999;
        height = aiParam::get_height(&m_chrIdx);
        float width = aiParam::get_width(&m_chrIdx);
        radius = 3.0f + 0.5f * (width + height);
        frames = (int)(0.5f * m_input->m_par.m_rank) + 10;
        speedSq = m_speed.m_x * m_speed.m_x + m_speed.m_y * m_speed.m_y;
        for (i = 0; i < 4; i++) {
            if (m_marks[i].m_weapon != NULL && m_marks[i].m_frames <= 0 && m_team != m_marks[i].m_weapon->m_team) {
                Vec3f center = m_center;
                m_marks[i].m_hitFrames = m_marks[i].m_weapon->predict(&center, radius, frames);
                if (m_marks[i].m_hitFrames < 0 && speedSq > 0.09f) {
                    // BYTES: the original copies the sum from a temporary (lwz/stw) before the call.
                    Vec3f ahead = Vec3f(m_center + Vec3f(12.0f * m_speed.m_x, 12.0f * m_speed.m_y, 0.0f));
                    m_marks[i].m_hitFrames = m_marks[i].m_weapon->predict(&ahead, radius, frames);
                    if (m_marks[i].m_hitFrames >= 0) {
                        m_marks[i].m_hitFrames += 6;
                    }
                }
            }
        }
        m_markChecked = true;
        for (int i = 0; i < 4; i++) {
            if (m_marks[i].m_weapon != NULL && m_marks[i].m_frames <= 0 && m_team != m_marks[i].m_weapon->m_team &&
                m_marks[i].m_hitFrames >= 0 && bestFrames > m_marks[i].m_hitFrames)
            {
                bestFrames = m_marks[i].m_hitFrames;
                best = &m_marks[i];
            }
        }
        m_markWeapon = best;
    }
    return m_markWeapon;
}

bool aiStat::chkEnableAway(aiJumpPar* par) {
    if (m_enableAway < 0) {
        aiMgr* mgr = g_aiMgr;
        if (mgr->m_unk358 <= 1) {
            m_enableAway = 0;
        } else {
            Vec2f pos(m_pos.m_x, m_pos.m_y);
            float high = aiParam::get_jump_high(par, this);
            if (m_floor == mgr->get_via_blk_team(m_floor, 0, pos.m_x, m_team, &pos, 1, 0, aiParam::get_jump_length(par, this), high, 0.125f)) {
                m_enableAway = 0;
            } else {
                m_enableAway = 1;
            }
        }
    }
    return m_enableAway > 0;
}

bool aiStat::chkDangerZoneAway() {
    if (m_unkC0 == 0) {
        bool danger = false;
        AiClBlock* floor = m_floor;
        int team = m_team;
        if ((floor->m_flags & 0x1000) != 0 || floor->chk_fl_danger(team)) {
            danger = true;
        }
        if (danger) {
            return true;
        }
    }
    if (chk_stat_gr_free() || chk_stat_air_free()) {
        if (m_floor->chk_fl_danger(m_team) && aiMgr::chkDangerZone((Vec2f*)&m_center, m_team, 0)) {
            return true;
        }
    }
    return false;
}

bool aiStat::chk_stat_fpass() {
    if (m_unkC0 == 0 && (m_floor->m_flags & 0x20) != 0) {
        return true;
    }
    return false;
}

bool aiStat::chk_stat_ffall() {
    if (m_unkC0 == 0 && (m_floor->m_flags & 0x20000) != 0) {
        return true;
    }
    return false;
}

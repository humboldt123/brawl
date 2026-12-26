#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: the register order of the inline vector subtract (see mt_vector.h)
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_application.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_slow_manager.h>
#include <gm/gm_global.h>
#include <if/if_mngr.h>
#include <it/item.h>
#include <it/it_manager.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_sequence.h>
#include <types.h>

// The training-mode info operator (sora_melee 0x2575E4..0x2585D8).
class stOperatorInfoTraining : public stOperatorInfo {
public:
    bool m_isEnableOperation; // 0x11B
    bool m_isStopRequest;     // 0x11C
    bool m_isEnd;             // 0x11D HYPOTHESIS: getEndType answers 3 when set
    int m_menuTrigger;        // 0x120 the pad button and the pad that opened the training menu
    int m_menuPadNo;          // 0x124
    bool m_isMenuOpen;        // 0x128
    int m_quitFrame;          // 0x12C HYPOTHESIS: frames left before the operator ends after "quit"
    int m_itemKind;           // 0x130 the item the training menu asked for, -1 for none
    int m_itemRetryCount;     // 0x134
    s32 m_speed;              // 0x138 the game speed chosen in the training menu
    gfSlowRequestId m_slowId;              // 0x13C the slow request of the two slow speeds, 0xFF for none
    stOperatorSequence m_sequence; // 0x140 the steps of processBegin

    stOperatorInfoTraining();
    virtual void processBegin();
    virtual ~stOperatorInfoTraining();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
};

// TODO: clean up - placeholder names of a stOperatorInfo member and of main functions.
extern "C" {
int fn_80110310(int* trigger, int* padNo);
void fn_27_256838(stOperatorInfo* self);
void fn_800DCDFC(IfMngr* mngr, int trigger, int); // HYPOTHESIS: opens the training menu
void fn_8011058C(gmGlobalModeMelee* melee);
}

float rsqrtf(float);

// The length of a vector with the reciprocal square root, zero for a vector of nothing (as in st_melee.cpp).
static inline float vecLength(const Vec3f& v) {
    float lengthSq = v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
    if (static_cast<float>(__fabs(lengthSq)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSq * rsqrtf(lengthSq);
}

// HYPOTHESIS: the fsel based maximum of the other units' clamp helpers (see gr_collision_body_rhombus.cpp).
static inline float maxFloat(register float a, register float b) {
    register float diff = a - b;
    register float result;
    asm { fsel result, diff, a, b }
    return result;
}

extern "C" void fn_27_258260(stOperatorInfoTraining* self);

// The marker of a coroutine that has not started yet.
#pragma explicit_zero_data on
static u32 sNoTag = 0;
#pragma explicit_zero_data reset

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoTraining::~stOperatorInfoTraining() { }

stOperatorInfoTraining::stOperatorInfoTraining() : stOperatorInfo("stOperatorInfoTraining") {
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_isEnd = false;
    m_isMenuOpen = false;
    m_speed = 1;
    m_slowId.m_id = 0xff;
    m_sequence.m_tag = sNoTag;
    m_sequence.m_line = 0;
}

// The CPU type of each behavior in the menu. HYPOTHESIS: the third behavior hands the player to a human.
static const int sCpuTypes[] = {3, 14, 25, 1, 2, 4};

// The markers of the coroutine of processBegin.
ST_OPERATOR_TAG(0x67);
ST_OPERATOR_TAG(0x9A);
ST_OPERATOR_TAG(0x150);
ST_OPERATOR_TAG(0x151);
ST_OPERATOR_TAG(0x16C);
ST_OPERATOR_TAG(0x16D);
ST_OPERATOR_TAG(0x178);
ST_OPERATOR_TAG(0x17F);
ST_OPERATOR_LAST_TAG(0x188);

// Runs the training menu: opens it with the pause button, creates the items it asks for while it is open, and applies its
// settings (damage, number and behavior of the CPU players, game speed) when it is closed. "Quit" ends the operator's work.
// The function is a coroutine: each resume point is a "case" in the middle of it.
void stOperatorInfoTraining::processBegin() {
    if (!m_isStopRequest && m_isPause == true) {
        return;
    }
    if (!m_isEnableOperation) {
        return;
    }
    switch (m_sequence.m_line) {
    case 0:
        ST_OPERATOR_SAVE(m_sequence, 0x67);
        // FALL-THROUGH
    case 0x67:
        fn_27_256838(this);
        setLocalPlayerPadMask();
        while (true) {
    case 0x178:
            if (m_isStopRequest) {
                goto stop;
            }
            if (m_bb != 0) {
                if (m_isMenuOpen) {
                    if (g_IfMngr->isTrainingQuit()) {
                        g_IfMngr->closeTrainingMenu();
                        break;
                    }
                    m_itemKind = g_IfMngr->getTrainingGenerateItemKind();
                    if (m_itemKind != -1) {
                        int itemNum = itManager::getInstance()->m_itemArrayList.size();
                        if (itemNum - itManager::getInstance()->getItemShotNum() < 8) {
                            m_itemRetryCount = 0;
                            while (true) {
    case 0x9A:
                                int state = itManager::getInstance()->removeRequestTrainingItem(m_itemKind);
                                if (state == 0) {
                                    m_itemRetryCount++;
                                    if (m_itemRetryCount <= 8) {
                                        ST_OPERATOR_SAVE(m_sequence, 0x9A);
                                        return;
                                    }
                                    g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                                    break;
                                } else if (state == 1) {
                                    g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                                    break;
                                } else if (state == 2) {
                                    // Create the item in front of the first player.
                                    int variation;
                                    switch (m_itemKind) {
                                    case 0x3:
                                    case 0x7:
                                    case 0xA:
                                    case 0x40:
                                        variation = 5000;
                                        break;
                                    default:
                                        variation = 0;
                                        break;
                                    }
                                    BaseItem* item = itManager::getInstance()->createItem(static_cast<itKind>(m_itemKind), variation);
                                    if (item != NULL) {
                                        int entryId = g_ftManager->getEntryId(0);
                                        Vec3f cursorPos = g_ftManager->getFighterCursorPos(entryId, -1);
                                        Vec3f pos = g_ftManager->getFighterCenterPos(entryId, -1);
                                        float lr = g_ftManager->getFighterLr(entryId, -1);
                                        Vec3fSub(&cursorPos, &cursorPos, &pos);
                                        pos.m_x += lr * (2.0f * vecLength(cursorPos));
                                        pos.m_y += maxFloat(cursorPos.m_y, 10.0f);
                                        item->warp(&pos);
                                        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                                    } else {
                                        g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                                    }
                                    break;
                                }
                            }
                        } else {
                            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
                        }
                    }
                    int trigger;
                    int padNo;
                    fn_80110310(&trigger, &padNo);
                    if (m_menuTrigger == trigger) {
                        g_IfMngr->closeTrainingMenu();
                        m_11a = true;
                        m_119 = true;
                        m_isMenuOpen = false;
                        // Apply the settings of the menu to the CPU players and the game speed.
                        int damage = g_IfMngr->getTrainingCPDamage();
                        int cpuType = sCpuTypes[g_IfMngr->getTrainingCPAI()];
                        bool isHuman = g_IfMngr->getTrainingCPAI() == 2;
                        int playerNum = g_IfMngr->getTrainingNumCP() + 1;
                        for (int i = 1; i < playerNum; i++) {
                            int entryId = g_ftManager->getEntryId(i);
                            if (entryId != -1) {
                                ftOwner* owner = g_ftManager->getOwner(entryId);
                                owner->setDamage(damage, false);
                                owner->setStartDamage(damage);
                                IfMngr* mngr = g_IfMngr;
                                mngr->m_ifPlayers[mngr->unk68[m_condition->m_playersInitData[i].m_playerId]]->updateDamageHP(damage, 0);
                                g_ftManager->setFighterOperationCpuType(entryId, static_cast<u8>(cpuType));
                                g_ftManager->setFighterOperationType(entryId, isHuman ? 0 : 1);
                            }
                        }
                        for (int i = 1; i < playerNum; i++) {
                            m_condition->m_playersInitData[i].m_state = 1;
                            m_condition->m_playersInitData[i].m_startDamage = damage;
                            m_condition->m_playersInitData[i].m_cpuType = cpuType;
                        }
                        for (int i = playerNum; i < 4; i++) {
                            m_condition->m_playersInitData[i].m_state = 3;
                        }
                        fn_27_258260(this);
                        gfApplication* app;
                        if (m_speed != g_IfMngr->getTrainingSpeed()) {
                            m_speed = g_IfMngr->getTrainingSpeed();
                            if (m_slowId.m_id != 0xff) {
                                const u8& request = m_slowId.m_id;
                                u8 id = request;
                                gfSlowManager::removeRequest(id);
                                m_slowId.m_id = 0xff;
                            }
                            switch (m_speed) {
                            case 0:
                                app = g_gfApplication;
                                app->m_frameRate = 90;
                                app->unkFC = 60;
                                break;
                            case 1:
                                app = g_gfApplication;
                                app->m_frameRate = 60;
                                app->unkFC = 60;
                                break;
                            case 2:
                                app = g_gfApplication;
                                app->m_frameRate = 40;
                                app->unkFC = 60;
                                break;
                            case 3:
                                app = g_gfApplication;
                                app->m_frameRate = 60;
                                app->unkFC = 60;
                                m_slowId = gfSlowManager::requestSlow(2);
                                break;
                            case 4:
                                app = g_gfApplication;
                                app->m_frameRate = 60;
                                app->unkFC = 60;
                                m_slowId = gfSlowManager::requestSlow(4);
                                break;
                            }
                        }
                        unlockPlayer();
                        ST_OPERATOR_SAVE(m_sequence, 0x150);
                        return;
    case 0x150:
                        ST_OPERATOR_SAVE(m_sequence, 0x151);
                        return;
    case 0x151:;
                    } else {
                        m_11a = false;
                        m_119 = true;
                    }
                } else if (fn_80110310(&m_menuTrigger, &m_menuPadNo) != 0 && m_menuPadNo >= 0) {
                    fn_800DCDFC(g_IfMngr, m_menuTrigger, 0);
                    m_11a = false;
                    m_119 = true;
                    m_isMenuOpen = true;
                    lockPlayer();
                    for (int i = 1; i < 4; i++) {
                        int entryId = g_ftManager->getEntryId(i);
                        if (entryId != -1) {
                            g_ftManager->setFighterOperationCpuType(entryId, 1);
                        }
                    }
                    ST_OPERATOR_SAVE(m_sequence, 0x16C);
                    return;
    case 0x16C:
                    ST_OPERATOR_SAVE(m_sequence, 0x16D);
                    return;
    case 0x16D:;
                } else {
                    m_11a = true;
                    m_119 = true;
                    fn_27_258260(this);
                }
            }
            ST_OPERATOR_SAVE(m_sequence, 0x178);
            return;
        }
        m_quitFrame = m_condition->m_meleeInitData.m_0x10;
        while (m_quitFrame > 0) {
            m_quitFrame--;
            ST_OPERATOR_SAVE(m_sequence, 0x17F);
            return;
    case 0x17F:;
        }
        m_isEnd = true;
    stop:
        m_isEnableOperation = false;
        ST_OPERATOR_SAVE(m_sequence, 0x188);
    }
}

// Gives every player a pad of its own: the three pads the first player does not use, a free Wii Remote for a player whose
// pad is not connected, and none for an empty slot.
extern "C" void fn_27_258260(stOperatorInfoTraining* self) {
    // The other three pads for each pad the first player may use.
    static const u8 sOtherPads[4][3] = {{1, 2, 3}, {0, 2, 3}, {0, 1, 3}, {0, 1, 2}};

    int controllerNo = static_cast<u8>(g_GameGlobal->m_modeMelee->m_playersInitData[0].m_controllerNo);
    if (controllerNo == 0) {
        return;
    }
    int row = 3;
    if (controllerNo - 1 <= 3) {
        row = controllerNo - 1;
    }
    bool isChanged = false;
    for (int i = 1; i < 4; i++) {
        gmPlayerInitData* player = &g_GameGlobal->m_modeMelee->m_playersInitData[i];
        if (player->m_state == 3) {
            player->m_controllerNo = 0;
            player->m_padNo = 0;
            continue;
        }
        int pad = sOtherPads[row][i - 1];
        if (static_cast<u8>(player->m_controllerNo) != pad + 1) {
            gfPadStatus status;
            g_gfPadSystem->getSysPadStatus(pad, &status);
            if (status.m_error == 0) {
                isChanged = true;
                player->m_padNo = pad + 1;
                player->m_controllerNo = pad + 1;
                break;
            }
        }
        int current = static_cast<u8>(player->m_controllerNo);
        if (current != 0) {
            gfPadStatus status;
            g_gfPadSystem->getSysPadStatus(current - 1, &status);
            if (status.m_error == 0) {
                continue;
            }
        }
        // The Wii Remotes the players already use.
        int usedRemotes = 0;
        for (int j = 0; j < 4; j++) {
            gmPlayerInitData* other = &g_GameGlobal->m_modeMelee->m_playersInitData[j];
            if (other->m_state != 3) {
                int otherNo = static_cast<u8>(other->m_controllerNo);
                if (otherNo >= 5 && otherNo <= 8) {
                    usedRemotes |= 1 << (otherNo - 5);
                }
            }
        }
        for (int j = 0; j < 4; j++) {
            if ((usedRemotes & (1 << j)) == 0) {
                gfPadStatus status;
                g_gfPadSystem->getSysPadStatus(j + 4, &status);
                if (status.m_error == 0) {
                    isChanged = true;
                    player->m_padNo = j + 5;
                    player->m_controllerNo = j + 5;
                    break;
                }
            }
        }
    }
    if (isChanged) {
        for (int i = 1; i < 4; i++) {
            gmPlayerInitData* player = &g_GameGlobal->m_modeMelee->m_playersInitData[i];
            if (player->m_state == 1) {
                player->m_state = 0;
            }
        }
        fn_8011058C(g_GameGlobal->m_modeMelee);
        for (int i = 1; i < 4; i++) {
            gmPlayerInitData* player = &g_GameGlobal->m_modeMelee->m_playersInitData[i];
            if (player->m_state == 0) {
                player->m_state = 1;
            }
        }
    }
    for (int i = 1; i < 4; i++) {
        int entryId = g_ftManager->getEntryId(i);
        if (entryId != -1) {
            g_ftManager->setContNo(entryId, static_cast<u8>(g_GameGlobal->m_modeMelee->m_playersInitData[i].m_controllerNo) - 1);
        }
    }
}

void stOperatorInfoTraining::startOperator() {
    m_isEnableOperation = true;
    m_sequence.m_tag = sNoTag;
    m_sequence.m_line = 0;
}

bool stOperatorInfoTraining::isEnableOperation() {
    return m_isEnableOperation;
}

u32 stOperatorInfoTraining::getEndType() {
    if (m_isEnd) {
        return 3;
    }
    return 1;
}

u32 stOperatorInfoTraining::getErrorLevel() {
    return 0;
}

void stOperatorInfoTraining::stopOperatorRequest() {
    m_isStopRequest = true;
}

// TODO: clean up - placeholder pair type and names (the same pair of statics as so_sinit_pair_*.cpp); replace them with
// the real static object type and names once the header that declares them is identified.
struct SinitPair {
    s32 m_a;
    s32 m_b;
    SinitPair(s32 a, s32 b) : m_a(a), m_b(b) {}
};

SinitPair lbl_27_bss_59E8(0xFF, 0);
SinitPair lbl_27_bss_59F0(0xFF, 1);

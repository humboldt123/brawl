#include <st/operator/st_operator_info.h>
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <ip/ip_switch.h>
#include <st/operator/st_operator_rule_melee.h>
#include <gf/gf_application.h>
#include <if/if_mngr.h>
#include <nt/nt_offline.h>
#include <revolution/OS.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_sequence.h>
#include <types.h>

// The Wi-Fi melee info operator (sora_melee 0x2585D8..0x258FBC).
class stOperatorInfoWifiMelee : public stOperatorInfo {
public:
    bool m_isEnableOperation; // 0x11B
    bool m_isStopRequest;     // 0x11C
    bool m_isError;           // 0x11D
    bool m_isEnd;             // 0x11E HYPOTHESIS: getEndType answers 3 when set
    u8 m_endType;             // 0x11F
    u32 m_errorLevel;         // 0x120
    bool m_124;               // 0x124
    bool m_125;               // 0x125 HYPOTHESIS: set for the modes where the machine announces it is ready
    bool m_126;               // 0x126 HYPOTHESIS: set when the match has no time limit
    stOperatorSequence m_mainSequence; // 0x128 processBegin's own steps
    stOperatorSequence m_menuSequence; // 0x130 the steps of the interrupt menu, run inside the step of the match

    stOperatorInfoWifiMelee(bool m125);
    virtual void processBegin();
    virtual ~stOperatorInfoWifiMelee();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual bool isError();

    bool checkNetworkError();
};

// The marker of a coroutine that has not started yet.
#pragma explicit_zero_data on
static int sNoTag[2] = {0, 0};
#pragma explicit_zero_data reset

// TODO: clean up - the melee rule operator instance and the Wi-Fi task method at 0x800CCEC4 by placeholder names.
extern "C" {

extern stOperatorRuleMelee* lbl_27_bss_59A8;
void fn_800CCEC4(muWifiInterfaceTask* task, int);
extern u8 lbl_27_bss_59D8; // HYPOTHESIS: set once the players of the match are in
int fn_80110310(int* trigger, int* padNo);
void fn_27_256838(stOperatorInfo* self);
int fn_800CBCB0(muWifiInterfaceTask* task, int* errorCode); // the pending network error and its code
}

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoWifiMelee::~stOperatorInfoWifiMelee() { }

stOperatorInfoWifiMelee::stOperatorInfoWifiMelee(bool m125) : stOperatorInfo("StOperatorInfoWifiMelee") {
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_isError = false;
    m_isEnd = false;
    m_endType = 0;
    m_errorLevel = 0;
    m_124 = false;
    m_125 = m125;
    m_126 = false;
    m_mainSequence.m_tag = sNoTag[0];
    m_mainSequence.m_line = 0;
    m_menuSequence.m_tag = sNoTag[0];
    m_menuSequence.m_line = 0;
    switch (m_condition->m_meleeInitData.m_gameMode) {
    case 14:
        m_126 = m_condition->m_meleeInitData.m_timeLimitFrames == 0;
        m_124 = true;
        break;
    case 16:
    case 18:
        m_126 = true;
        m_124 = true;
        break;
    case 24:
    case 28:
        break;
    }
    unk2C_b1 = false;
}

// The markers of the two coroutines of processBegin.
ST_OPERATOR_TAG(0x6A);
ST_OPERATOR_TAG(0x74);
ST_OPERATOR_TAG(0x91);
ST_OPERATOR_TAG(0xC1);
ST_OPERATOR_TAG(0xC9);
ST_OPERATOR_TAG(0xCD);
ST_OPERATOR_TAG(0xDA);
ST_OPERATOR_TAG(0xF7);
ST_OPERATOR_TAG(0x101);
ST_OPERATOR_TAG(0x128);
ST_OPERATOR_TAG(0x132);
ST_OPERATOR_TAG(0x133);
ST_OPERATOR_TAG(0x13E);
ST_OPERATOR_TAG(0x13F);
ST_OPERATOR_TAG(0x146);
ST_OPERATOR_TAG(0x147);
ST_OPERATOR_LAST_TAG(0x14C);

// Whether the application still holds the frame that was kept for a screen change.
// TODO: clean up - gfKeepFrameBuffer::m_isActive is private in the upstream header and has no getter.
static inline bool isKeepingFrame() {
    struct KeepFrameBits {
        bool m_isActive : 1;
        bool m_needsUpdate : 1;
    };
    return reinterpret_cast<KeepFrameBits*>(&g_gfApplication->unkD0)->m_isActive;
}

// Runs the interrupt menu of a match over the Wi-Fi connection. A choice in it (or a network error, which is shown in a
// dialog first) ends the operator's work. The function is a coroutine: each resume point is a "case" in the middle of it.
void stOperatorInfoWifiMelee::processBegin() {
    if (m_isEnableOperation) {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        IfMngr* mngr = g_IfMngr;
        switch (m_mainSequence.m_line) {
        case 0:
            ST_OPERATOR_SAVE(m_mainSequence, 0x6A);
            // FALL-THROUGH
        case 0x6A:
            fn_27_256838(this);
            setLocalPlayerPadMaskWifi();
            // FALL-THROUGH
        case 0xCD:
            if (lbl_27_bss_59D8 != 0 && checkNetworkError()) {
                goto networkError;
            }
            switch (m_menuSequence.m_line) {
            case 0:
                ST_OPERATOR_SAVE(m_menuSequence, 0x74);
                // FALL-THROUGH
            case 0x74:
            case 0x91:
            case 0xC9:
                if (m_isStopRequest) {
                    goto stop;
                }
                int trigger;
                int padNo;
                if (m_bb != 0 && fn_80110310(&trigger, &padNo) != 0 && (padNo >= 0 || !m_125)) {
                    g_sndSystem->playSE(static_cast<SndID>(0x2054), -1, 0, 0, -1);
                    mngr->startIntrMenu(trigger, m_126);
                    if (m_125) {
                        u8 excludedPlayer = padNo;
                        ipSwitch::getInstance()->m_excludedPlayer = excludedPlayer;
                    }
                } else {
                    ST_OPERATOR_SAVE(m_menuSequence, 0x91);
                    break;
                }
                // FALL-THROUGH
                do {
            case 0xC1:
                    if (m_isStopRequest) {
                        goto stop;
                    }
                    if (m_bb != 0) {
                    switch (mngr->getIntrMenuState()) {
                    case 0:
                        goto menuClosed;
                    case 1:
                        break;
                    case 2:
                        OSReport("NO CONTEST\n");
                        g_sndSystem->playSE(static_cast<SndID>(0x2052), 0x10000, 0, 0, -1);
                        mngr->exitIntrMenu();
                        m_endType = 1;
                        goto noContest;
                    case 3:
                        OSReport("QUIT GROUP\n");
                        g_sndSystem->playSE(static_cast<SndID>(0x2052), 0x10000, 0, 0, -1);
                        mngr->exitIntrMenu();
                        m_isEnd = true;
                        goto stop;
                    default:
                        if (mngr->getIntrMenuState() == 1) {
                            mngr->exitIntrMenu();
                        }
                        goto menuClosed;
                    }
                    } else {
                        if (mngr->getIntrMenuState() == 1) {
                            mngr->exitIntrMenu();
                        }
                        break;
                    }
                    ST_OPERATOR_SAVE(m_menuSequence, 0xC1);
                    goto waitFrame;
                } while (true);
            menuClosed:
                if (m_125) {
                    ipSwitch* input = ipSwitch::getInstance();
                    input->m_excludedPlayer = 0xFF;
                }
                ST_OPERATOR_SAVE(m_menuSequence, 0xC9);
                break;
            }
        waitFrame:
            ST_OPERATOR_SAVE(m_mainSequence, 0xCD);
            break;
        noContest:
            NtShared::ntRequestStop(g_Network.unk34, 2);
            // FALL-THROUGH
        case 0xDA:
            if (m_isStopRequest) {
                goto stop;
            }
            ST_OPERATOR_SAVE(m_mainSequence, 0xDA);
            break;
        networkError:
            NtShared::ntRequestStop(g_Network.unk34, 2);
            m_isError = true;
            while (isKeepingFrame()) {
                if (m_isStopRequest) {
                    goto stop;
                }
                ST_OPERATOR_SAVE(m_mainSequence, 0xF7);
                goto end;
        case 0xF7:;
            }
            g_sndSystem->playSE(static_cast<SndID>(0x22), 0x10000, 0, 0, -1);
            while (!ntFriendInfoSave::isNotSaving()) {
                ST_OPERATOR_SAVE(m_mainSequence, 0x101);
                goto end;
        case 0x101:;
            }
            int errorCode;
            int error;
            error = fn_800CBCB0(task, &errorCode);
            if (mngr->getIntrMenuState() == 1) {
                mngr->exitIntrMenu();
            }
            if (mngr->getDlgState() != 0) {
                mngr->closeDlg();
            }
            mngr->openDlg(0, muWifiInterfaceTask::getErrorMsgID(error), 0);
            if (muWifiInterfaceTask::haveErrorCode(error)) {
                mngr->setDlgDWCErrorCode(errorCode);
            }
            while (mngr->getDlgState() == 1) {
                ST_OPERATOR_SAVE(m_mainSequence, 0x128);
                goto end;
        case 0x128:;
            }
            if (mngr->getDlgState() != 0) {
                mngr->closeDlg();
            }
            ST_OPERATOR_SAVE(m_mainSequence, 0x132);
            break;
        case 0x132:
            ST_OPERATOR_SAVE(m_mainSequence, 0x133);
            break;
        stop:
            if (mngr->getIntrMenuState() == 1) {
                mngr->exitIntrMenu();
                ST_OPERATOR_SAVE(m_mainSequence, 0x13E);
                break;
        case 0x13E:
                ST_OPERATOR_SAVE(m_mainSequence, 0x13F);
                break;
        case 0x13F:;
            }
            if (mngr->getDlgState() != 0) {
                mngr->closeDlg();
                ST_OPERATOR_SAVE(m_mainSequence, 0x146);
                break;
        case 0x146:
                ST_OPERATOR_SAVE(m_mainSequence, 0x147);
                break;
        case 0x147:;
            }
            // FALL-THROUGH
        case 0x133:
            m_isEnableOperation = false;
            ST_OPERATOR_SAVE(m_mainSequence, 0x14C);
            break;
        }
    end:
        if (m_isEnableOperation) {
            m_11a = true;
            m_119 = true;
        }
    }
}

// The end type: on a network error it follows the error level (1: 4, 2: 5, 3: 6; anything else is reported and gives 5).
u32 stOperatorInfoWifiMelee::getEndType() {
    if (m_isError) {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        switch (task->getNetworkErrorLevel()) {
        case 1:
            return 4;
        default:
            OSReport("stOperatorInfoWifiMelee:: unknown error code %d  and return MENU_PREVIOUS\n", task->getNetworkErrorLevel());
        case 2:
            return 5;
        case 3:
            return 6;
        }
    }
    if (m_isEnd) {
        return 3;
    }
    return m_endType;
}

// Tells the other machines this one is ready (AID info state 4) when m_125 is set.
void stOperatorInfoWifiMelee::startOperator() {
    if (m_125) {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        u8 aid = Network::getMyAID();
        if (aid == 0xff) {
            aid = 4;
        }
        task->m_aidInfos[aid].unk55 = 4;
        task->sendAIDInfo(false, 0xfe);
    }
    m_isEnableOperation = true;
}

// The network error check of a running match: an error level from the Wi-Fi task, or (team or free-for-all) fewer than two
// players or teams left, ends the match with error level 2.
bool stOperatorInfoWifiMelee::checkNetworkError() {
    if (m_errorLevel != 0) {
        return true;
    }
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    m_errorLevel = task->getNetworkErrorLevel();
    if (m_errorLevel == 0 && m_isEnableOperation && m_124) {
        bool lost = false;
        int numPlayers = task->unkFD5;
        if (numPlayers <= 1) {
            OSReport("stOperatorInfoWifiMelee::checkNetworkError() nowNumPlayer:%d\n", numPlayers);
            lost = true;
        }
        gmGlobalModeMelee* melee = m_condition;
        // TODO: clean up - the rule operator byte at 0xD5 (_147[2]) is read by hand; name it in st_operator_rule_melee.h.
        if (melee->m_meleeInitData.m_corpsKind == 0 && melee->m_meleeInitData.m_isTeams == true && lbl_27_bss_59A8 != NULL &&
            *reinterpret_cast<u8*>(&lbl_27_bss_59A8->_147[2])) {
            int numTeams;
            lbl_27_bss_59A8->getExistTeam(&numTeams);
            if (numTeams <= 1) {
                OSReport("stOperatorInfoWifiMelee::checkNetworkError() nowNumTeam:%d\n", numTeams);
                lost = true;
            }
        }
        if (lost) {
            fn_800CCEC4(task, 0);
            ipSwitch::getInstance()->setSource(0);
            m_errorLevel = 2;
            task->setAppNetworkError(0xe, 2);
        }
    }
    return m_errorLevel != 0;
}

bool stOperatorInfoWifiMelee::isError() {
    return m_isError;
}

u32 stOperatorInfoWifiMelee::getErrorLevel() {
    return m_errorLevel;
}

bool stOperatorInfoWifiMelee::isEnableOperation() {
    return m_isEnableOperation;
}

void stOperatorInfoWifiMelee::stopOperatorRequest() {
    m_isStopRequest = true;
}

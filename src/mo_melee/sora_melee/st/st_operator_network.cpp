#define MU_WIFI_NETCOND_OUTLINE // the constructor calls NtBase::isNetCondOnline out of line
#include <ip/ip_switch.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <nt/nt_report.h>
#include <revolution/OS/OSError.h>
#include <st/operator/st_operator_network.h>
#include <types.h>
#include <ip/ip_network_producer.h>

extern "C" {
void fn_8013FDD4(NetworkUserData* data);
// HYPOTHESIS: muWifiInterfaceTask::getNetworkError (map name), the error code with its detail.
int fn_800CBCB0(muWifiInterfaceTask* task, int* detail);
// HYPOTHESIS: not a static member in the original: the call below passes the task (mu_wifi_interface.h declares it static).
int testSendAIDInfoDone__19muWifiInterfaceTaskFv(muWifiInterfaceTask* task);
}

inline void netReport(const char* fmt, ...) __attribute__((never_inline));

// The marker of a coroutine that has not started yet.
#pragma explicit_zero_data on
static u32 sNoTag = 0;
#pragma explicit_zero_data reset

// HYPOTHESIS: the operator that receives the network stop and exit callbacks.
static stOperatorNetwork* unk_bss_operator;

void stNetworkOperatorStopCallback(u16 frame, u8 result) {
    if (unk_bss_operator != NULL) {
        unk_bss_operator->stopControllerCompleteCallback(result);
    }
}

void stNetworkOperatorAbortCallback(u8 aid, u16 frame, u8 result) {
    if (unk_bss_operator != NULL) {
        unk_bss_operator->abortControllerCompleteCallback(aid, result);
    }
}

stOperatorNetworkMelee::stOperatorNetworkMelee()
    : stOperatorNetwork("stOperatorNetworkMelee"), unk48(false), m_isOnline(false), unk4A(false), unk4B(false),
      m_isError(false), m_isNoContest(false), m_errorValue(0), unk54(0), unk58(0), unk5C(0), unk60(0), unk64(0), unk68(0) {
    m_sequence.m_tag = sNoTag;
    m_sequence.m_line = 0;
    unk48 = &g_Network != NULL && g_muWifiInterfaceTask != NULL;
    m_isOnline = unk48 && NtBase::isNetCondOnline();
    m_sequence.m_tag = sNoTag;
    m_sequence.m_line = 0;
    unk_bss_operator = NULL;
    unk2C_b1 = false;
}

inline stOperatorNetwork::~stOperatorNetwork() {
}

inline s32 NtBase::isNetCondOnline() {
    return gUnk805a03d8 >= 3 && gUnk805a03d8 <= 6;
}

stOperatorNetworkMelee::~stOperatorNetworkMelee() {
    unk_bss_operator = NULL;
    if (&g_Network != NULL) {
        NtShared::ntSetStopCallback(NULL);
        NtShared::ntSetExitCallback(NULL);
    }
}

inline void NtShared::ntSetStopCallback(ntStopCallback_t cb) {
    NtStopCallback = cb;
}

inline void NtShared::ntSetExitCallback(ntExitCallback_t cb) {
    NtExitCallback = cb;
}

void stOperatorNetworkMelee::processBegin() {
    if (m_isOnline) {
        unk64 = fn_800CBCB0(g_muWifiInterfaceTask, &unk68);
        if (unk64 != 0) {
            unk48 = false;
            m_isOnline = false;
            if (unk64 <= 6) {
                m_errorValue = 2;
                OSReport("stOperatorNetworkMelee::processBegin() ERROR_CODE_FATAL !!!");
            } else {
                m_errorValue = 1;
                OSReport("stOperatorNetworkMelee::processBegin() ERROR_CODE_MATCHING_BROKEN !!!");
            }
            NtShared::ntSetStopCallback(NULL);
            NtShared::ntSetExitCallback(NULL);
        }
    }
}

void stOperatorNetworkMelee::checkNoContest() {
    if (!m_isNoContest && m_isOnline && unk_bss_operator != NULL) {
        m_isNoContest = unk5C == 2;
    }
}

// HYPOTHESIS: an inline member of muWifiInterfaceTask in the original (the counterpart of clearPrepareLoadStage): its string
// comes after the data of the whole unit.
inline void setPrepareLoadStage(muWifiInterfaceTask* task) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    task->m_aidInfos[aid].unk56_b6 = true;
    netReport("ステージ準備完了の通知をしました。\n");
    task->sendAIDInfo(false, 0xFE);
}

void stOperatorNetworkMelee::setPrepareLoadStageComplete() {
    m_sequence.m_tag = sNoTag;
    m_sequence.m_line = 0;
    if (m_isOnline) {
        setPrepareLoadStage(g_muWifiInterfaceTask);
        ipNetworkProducer* producer = ipNetworkProducer::getInstance();
        producer->m_count = 0;
    }
}

inline void netReport(const char* fmt, ...) {
}

ST_OPERATOR_TAG(152);
ST_OPERATOR_TAG(156);
ST_OPERATOR_TAG(161);
ST_OPERATOR_LAST_TAG(166);

// Waits until every console has reported that its stage is loaded and the own report is sent. The function is a coroutine:
// each resume point is a "case" in the middle of it.
bool stOperatorNetworkMelee::isPreparedLoadStageEveryone() {
    if (m_isOnline) {
        switch (m_sequence.m_line) {
        case 0:
            ST_OPERATOR_SAVE(m_sequence, 152);
            // FALL-THROUGH
        case 152:
            while (!g_muWifiInterfaceTask->isPreparedLoadAllStage()) {
                ST_OPERATOR_SAVE(m_sequence, 156);
                goto suspend;
        case 156:;
            }
            while (!testSendAIDInfoDone__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask)) {
                ST_OPERATOR_SAVE(m_sequence, 161);
                goto suspend;
        case 161:;
            }
            fn_8013FDD4(g_Network.unk34);
            ST_OPERATOR_SAVE(m_sequence, 166);
        }
    suspend:
        return m_sequence.m_tag == 2;
    }
    return true;
}

bool stOperatorNetworkMelee::isSync() {
    if (m_isOnline) {
        if (NtBase::isParent()) {
            NtShared::ntStartSync(g_Network.unk34);
            return true;
        }
        bool result = false;
        NetworkUserData* data = g_Network.unk34;
        if (data->unkA8 == 6) {
            if (data->unk1E0 == 0) {
                result = true;
            }
        }
        return result;
    }
    return true;
}

inline bool NtBase::isParent() {
    return lbl_8059E742 == lbl_8059E745 && lbl_8059E742 != 0xFF;
}

void stOperatorNetworkMelee::startController() {
    if (m_isOnline) {
        ipSwitch::getInstance()->setSource(1);
        unk_bss_operator = this;
        NtShared::ntSetStopCallback(stNetworkOperatorStopCallback);
        NtShared::ntSetExitCallback(stNetworkOperatorAbortCallback);
    }
}

void stOperatorNetworkMelee::setNullPadForNetworkOut(bool isNull) {
    ipSwitch::getInstance()->m_boolFlags.nullNetworkOutput = isNull ? true : false;
}

void stOperatorNetworkMelee::stopControllerAsync(int arg) {
    if (m_isOnline) {
        if (unk_bss_operator != NULL) {
            unk54 = arg;
            if (!NtShared::ntRequestStop(g_Network.unk34, arg)) {
                unk5C = arg;
                unk4A = true;
                NtShared::ntSetStopCallback(NULL);
            }
        }
    }
}

bool stOperatorNetworkMelee::isStopControllerComplete() {
    if (m_isOnline) {
        if (unk_bss_operator != NULL) {
            if (!unk4A) {
                return false;
            }
            NtShared::ntSetStopCallback(NULL);
            unk48 = false;
            m_isOnline = false;
        }
    }
    ipSwitch::getInstance()->setSource(0);
    return true;
}

void stOperatorNetworkMelee::abortControllerAsync(int arg) {
    if (m_isOnline) {
        if (unk_bss_operator != NULL) {
            unk58 = arg;
            if (!NtShared::ntRequestExit(g_Network.unk34, arg)) {
                unk58 = arg;
                unk4B = true;
                NtShared::ntSetExitCallback(NULL);
            }
        }
    }
}

bool stOperatorNetworkMelee::isAbortControllerComplete() {
    if (m_isOnline) {
        if (unk_bss_operator != NULL) {
            checkNoContest();
            if (!unk4B && !m_isNoContest) {
                return false;
            }
            NtShared::ntSetExitCallback(NULL);
            unk48 = false;
            m_isOnline = false;
        }
    }
    ipSwitch::getInstance()->setSource(0);
    return true;
}

void stOperatorNetworkMelee::abortControllerCompleteCallback(u8 aid, u8 result) {
    if (m_isOnline && !unk4B && aid == lbl_8059E742) {
        unk60 = result;
        unk4B = true;
    }
}

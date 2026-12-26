#include <gf/gf_sys_recorder2.h>
#include <mu/mu_boot_network.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_xchg.h>
#include <stdio.h>
#include <types.h>

nteBootTask::nteBootTask(Heaps::HeapType heap) : gfTask("nteBootTask", Category_Network, 0xE, 0xD, true) {
    m_heap = heap;
    m_exchange = NULL;
    m_finished = false;
    m_step = 0;
    m_errorState = 0;
    m_countA = 0;
    m_countB = 0;
    m_countC = 0;
    unk2C_b1 = false;
}

nteBootTask::~nteBootTask() {
    if (m_exchange != NULL) {
        delete m_exchange;
        m_exchange = NULL;
    }
}

void nteBootTask::startTask() {
    if (m_exchange == NULL) {
        m_exchange = new (m_heap) nteExchange(m_heap);
        if (m_exchange == NULL) {
            m_finished = true;
        } else {
            m_step = 1;
            m_finished = false;
        }
    }
}

extern "C" int fn_8014F584(nteExchange*, int);

// Runs the check on the network step by step; m_step is 0 before it starts and after it is over.
void nteBootTask::processDefault() {
    switch ((u32)m_step) {
    case 0:
        break;
    case 1:
        m_exchange->_requestJob(4, 0);
        m_step = 2;
        break;
    case 2:
        if (m_exchange->m_jobDone) {
            if (m_exchange->m_result == 0) {
                m_step = 3;
            } else {
                m_step = 0;
                m_finished = true;
            }
        }
        break;
    case 3:
        nteGlobal::setWiiID(m_exchange->getMyWiiID());
        nteGlobal::setEnableNWCMail(m_exchange->check_getStatus(1));
        nteGlobal::setEnableNWCDL(m_exchange->check_getStatus(2));
        m_step = 4;
        break;
    case 4:
        if (gfSysRecorder2::isEnable(3) && nteGlobal::isEnableNWCMail() && fn_8014F584(m_exchange, 0)) {
            m_step = 5;
        } else {
            m_step = 6;
        }
        break;
    case 5:
        if (m_exchange->m_jobDone) {
            switch (m_exchange->m_result) {
            case 0: m_errorState = 0; break;
            case -1: m_errorState = 3; break;
            case -2: m_errorState = 1; break;
            case -3: m_errorState = 2; break;
            }
            if (m_errorState == 1 || m_errorState == 2) {
                m_countA = m_exchange->m_unk80[1];
                m_countB = m_exchange->m_unk80[2];
                m_countC = m_exchange->m_unk80[3];
            }
            m_step = 6;
        }
        break;
    case 6:
        if (nteGlobal::isEnableNWCDL()) {
            if (nteGlobal::isPermitService() == 1) {
                if (m_exchange->dl_isRegisterDLTask()) {
                    m_exchange->dl_registerDLTask();
                } else {
                    nteGlobal::setPermitService(false);
                }
            } else if (m_exchange->dl_isRegisterDLTask()) {
                m_exchange->dl_deleteDLTask();
            }
        } else if (nteGlobal::isPermitService() == 1) {
            nteGlobal::setPermitService(false);
        }
        m_step = 0;
        m_finished = true;
        break;
    }
}

void nteBootTask::notify_Error(int kind, int unk, int code) {
    char message[32];
    message[0] = '\0';
    if (code != 0) {
        sprintf(message, "ErrorCode:%d", code);
    }
}

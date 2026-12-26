#include <gf/gf_crypto_aes.h>
#include <gf/gf_heap_manager.h>
#include <nt/nt_etc_contribution.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_sbs.h>
#include <nt/nt_offline.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSTime.h>
#include <types.h>

// Error code reported when one of the waits times out.
static const s32 ContributionTimeoutError = 10204;

nteContribution::nteContribution(Heaps::HeapType heap) : gfThread(this, 0x10, 0x2000, Heaps::Thread) {
    m_isFinished = false;
    m_state = State_Succeeded;
    m_job = Job_None;
    m_data = NULL;
    m_dataSize = 0;
    m_dwc = new (heap) nteDWC();
    m_dwc->unk60 = this;
    m_dwc->unk64 = this;
    m_sbs = new (heap) nteSBS(0);
    m_sbs->unk50 = this;
    m_sbs->unk4C = this;
    m_heap = heap;
    m_isAborted = false;
    unk370 = 0;
    m_hasStartupError = false;
    m_errorCode = 0;
    m_hasNetError = false;
    m_uploadErrorCode = 0;
    m_hasUploadError = false;
    m_timeoutMs = 0;
}

nteContribution::~nteContribution() {
    if (!m_isFinished) {
        m_isAborted = true;
        OSResumeThread(&m_thread);
    }
    m_dwc->exit();
    m_sbs->exit();
}

void nteContribution::run() {
    m_state = State_Running;
    if (m_isAborted) {
        m_isFinished = true;
        return;
    }

    s64 start = OSGetTime();
    gfCryptoAES crypto;
    if (!crypto.encrypt(m_data, m_dataSize, m_heap)) {
        m_isFinished = true;
        return;
    }
    while (!crypto.m_isDone) {
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }
    if (crypto.m_result != 0) {
        m_isFinished = true;
        return;
    }

    if (m_dwc->startupDWC()) {
        while (!m_dwc->isInitialized()) {
            if (m_isAborted) {
                goto finishDWC;
            }
            if (!isInTime(start)) {
                m_uploadErrorCode = ContributionTimeoutError;
                m_hasUploadError = true;
                goto finishDWC;
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }

        DWCAccUserData* userData = ntFriendInfo::getInstance()->getUserData();
        if (!ntFriendInfo::getInstance()->isValid(userData)) {
            ntFriendInfo::getInstance()->resetData();
            userData = ntFriendInfo::getInstance()->getUserData();
        }
        // BYTES: nteDWC::login takes its pointer arguments as words.
        if (m_dwc->login(reinterpret_cast<s32>(userData), reinterpret_cast<s32>(""),
                         reinterpret_cast<s32>("smashbrosxwii"), reinterpret_cast<s32>("3AxIg4"))) {
            while (!m_dwc->isOnline()) {
                if (m_isAborted) {
                    goto finishDWC;
                }
                if (!isInTime(start)) {
                    m_uploadErrorCode = ContributionTimeoutError;
                    m_hasUploadError = true;
                    goto finishDWC;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }

            if (m_sbs->startupSBS(userData, "smashbrosxwii", "3AxIg4", 44)) {
                while (!m_sbs->_fInitialized) {
                    if (m_isAborted) {
                        goto finishSBS;
                    }
                    if (!isInTime(start)) {
                        m_uploadErrorCode = ContributionTimeoutError;
                        m_hasUploadError = true;
                        goto finishSBS;
                    }
                    OSSleepTicks(OS_MSEC_TO_TICKS(1));
                }

                if (m_sbs->upload(m_job, crypto.m_dst, crypto.m_dstSize)) {
                    while (m_sbs->isBusy()) {
                        if (m_isAborted) {
                            goto finishSBS;
                        }
                        if (!isInTime(start)) {
                            m_uploadErrorCode = ContributionTimeoutError;
                            m_hasUploadError = true;
                            goto finishSBS;
                        }
                        OSSleepTicks(OS_MSEC_TO_TICKS(1));
                    }
                    if (m_sbs->unk58 == 0) {
                        m_state = State_Succeeded;
                        OSCalendarTime date;
                        OSTicksToCalendarTime(nteDWC::getTime(), &date);
                        nteGlobal::setLastContributed(date.year, date.month + 1, date.mday);
                    }
                }

            finishSBS:
                if (m_sbs->isBusy()) {
                    m_sbs->cancel();
                    while (m_sbs->isBusy()) {
                        OSSleepTicks(OS_MSEC_TO_TICKS(1));
                    }
                }
                if (!m_sbs->finishSBS()) {
                    OSReport("Fail finishSBS\n");
                }
                while (m_sbs->isBusy()) {
                    OSSleepTicks(OS_MSEC_TO_TICKS(1));
                }
            }
        }

    finishDWC:
        m_dwc->logout();
        m_dwc->finishDWC();
        while (m_dwc->isInitialized()) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }

    if (m_hasStartupError == true && m_state == State_Running) {
        m_state = State_Error;
    }
    if (m_hasNetError == true && m_state == State_Running) {
        m_state = State_Error;
    }
    if (m_hasUploadError == true && m_state == State_Running) {
        m_state = State_UploadError;
    }
    gfHeapManager::free(crypto.m_dst);
    m_isFinished = true;
}

bool nteContribution::upload(s32 kind, void* data, u32 size) {
    bool terminated = OSIsThreadTerminated(&m_thread) == 1;
    if (terminated) {
        return false;
    }
    if (m_job != Job_None) {
        return false;
    }
    if (!data || !size) {
        return false;
    }
    s32 job = -1;
    if (kind == 0) {
        job = 2;
    } else if (kind == 1) {
        job = 1;
    } else if (kind == 2) {
        job = 3;
    }
    if (job == -1) {
        return false;
    }
    m_job = job;
    m_data = data;
    m_dataSize = size;
    OSResumeThread(&m_thread);
    return true;
}

void nteContribution::showSOError(s32 code) {
    m_errorCode = code;
    m_hasStartupError = true;
    m_isAborted = true;
}

void nteContribution::showError(s32 code, s32 type) {
    m_errorCode = code;
    m_hasNetError = true;
    // HYPOTHESIS: error types 6 and 7 are fatal and stop the upload.
    if (type == 6) {
        m_isAborted = true;
        return;
    }
    if (type == 7) {
        m_isAborted = true;
    }
}

void nteContribution::notifySBSEndProc(s32 notification, s32 result) {
    m_uploadErrorCode = m_sbs->getErrorCode(result);
    if (m_uploadErrorCode) {
        m_hasUploadError = true;
        m_isAborted = true;
    }
}

bool nteContribution::isAbleToContribute() {
    bool valid;
    bool able = false;
    s64 now = nteGlobal::getTime(&valid);
    if (valid) {
        s64 start = nteGlobal::getContribute_Start();
        s64 end = nteGlobal::getContribute_End();
        s64 last = nteGlobal::getLastContributed();
        if (start && end && now >= start && now <= end) {
            if (nteGlobal::isInfinityContribute()) {
                able = true;
            } else {
                OSCalendarTime currentDate;
                OSCalendarTime lastDate;
                OSTicksToCalendarTime(now, &currentDate);
                OSTicksToCalendarTime(last, &lastDate);
                if (currentDate.year != lastDate.year ||
                    currentDate.month != lastDate.month ||
                    currentDate.mday != lastDate.mday) {
                    able = true;
                }
            }
        }
    }
    return able;
}

bool nteContribution::isInfinityContribute() {
    return nteGlobal::isInfinityContribute();
}

#include <gf/gf_collection_io.h>
#include <gf/gf_crypto_aes.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_sys_recorder2.h>
#include <if/if_snap_save.h>
#include <nt/etc/nt_etc_dwc.h>
#include <nt/nt_etc_checkdata.h>
#include <nt/nt_etc_file.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_nwc24.h>
#include <nt/nt_offline.h>
#include <revolution/OS/OSHardware.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <types.h>

bool nteCheckData::s_ignoreLastDownload = false;

nteCheckData::nteCheckData(Heaps::HeapType heap) : gfThread(this, 0xF, 0x2000, Heaps::Thread) {
    m_collectionIO = NULL;
    m_isIdle = true;
    m_isFinished = false;
    m_result = 0;
    m_timeout = 0;
    m_mode = Mode_None;
    m_buffer = NULL;
    m_nd = new (heap) nteND(true);
    m_nd->m_errorListener = this;
    m_heap = heap;
    m_isCancelled = false;
}

nteCheckData::~nteCheckData() {
    if (!isTerminated()) {
        m_isCancelled = true;
        OSResumeThread(&m_thread);
        while (!isTerminated()) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    if (m_nd != NULL) {
        delete m_nd;
        m_nd = NULL;
    }
    if (m_buffer != NULL) {
        gfHeapManager::free(m_buffer);
        m_buffer = NULL;
    }
    if (m_collectionIO != NULL) {
        m_collectionIO->exit();
        m_collectionIO = NULL;
    }
}

#define IS_TIMED_OUT() (!(m_timeout == 0 ? true : OSGetTime() <= start + m_timeout * OS_MSEC_TO_TICKS(1)))

void nteCheckData::run() {
    if (m_isCancelled) {
        return;
    }

    m_result = 1;
    m_isCancelled = false;
    s64 start = OSGetTime();

    if (m_isDelivWanted == true) {
        if (gfSysRecorder2::isEnable(3)) {
            // The delivered files need room: wait until the state of the drive is known.
            gfDriveState* drive = &g_gfCollectionIODriveState;
            if (!drive->m_isReady) {
                m_collectionIO->m_sdChangeCount++;
            }
            while (!drive->m_isReady) {
                if (IS_TIMED_OUT()) {
                    goto finish;
                }
                OSSleepTicks(OS_MSEC_TO_TICKS(1));
            }
            if (drive->m_vfFreeBlocks * 0x20000 < 0x4B000) {
                m_isDelivWanted = false;
            }
        } else {
            m_isDelivWanted = false;
        }
    }

    {
        DWCAccUserData* userData = ntFriendInfo::getInstance()->getUserData();
        if (!ntFriendInfo::getInstance()->isValid(userData)) {
            ntFriendInfo::getInstance()->resetData();
            ntFriendInfo::getInstance()->getUserData();
        }
    }

    if (!m_nd->startupND(static_cast<nteNDListener*>(this), "RSBJ", "LeNKXTpZy9Y48swJ")) {
        goto finish;
    }
    m_isIdle = false;
    while (!m_nd->m_isStarted) {
        if (m_isCancelled) {
            goto finish;
        }
        if (IS_TIMED_OUT()) {
            goto finish;
        }
        OSSleepTicks(OS_MSEC_TO_TICKS(1));
    }

    if (m_isSettingWanted) {
        m_mode = Mode_Setting;
        m_isDownloaded = false;
        if (!m_nd->download(static_cast<nteNDListener*>(this), "setting", "", "")) {
            goto disconnect;
        }
        while (!m_isDownloaded) {
            if (m_isCancelled) {
                goto disconnect;
            }
            if (IS_TIMED_OUT()) {
                goto disconnect;
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }

    nteGlobal::updateButtonCondition();
    if (m_isDelivWanted) {
        m_mode = Mode_Deliv;
        m_isDownloaded = false;
        if (!m_nd->download(static_cast<nteNDListener*>(this), "deliv", "", "")) {
            goto disconnect;
        }
        while (!m_isDownloaded) {
            if (m_isCancelled) {
                goto disconnect;
            }
            if (IS_TIMED_OUT()) {
                goto disconnect;
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }
    m_result = 0;

disconnect:
    if (m_nd->finishND(static_cast<nteNDListener*>(this))) {
        while (m_nd->m_isStarted) {
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        }
    }

finish:
    m_isFinished = true;
    m_isIdle = true;
}

// Starts the download thread; if the last download was today, the thread only finishes at once.
bool nteCheckData::startProc() {
    if (isTerminated()) {
        return false;
    }
    if (m_mode != Mode_None) {
        return false;
    }
    nteGlobal::resetGotDeliveryDataBits();
    s64 serverTime = nteDWC::getTime();
    if (serverTime == 0) {
        return false;
    }
    nteGlobal::setServerTime(serverTime);
    m_isSettingWanted = true;
    m_isDelivWanted = gfSysRecorder2::isEnable(3);
    OSCalendarTime now;
    OSCalendarTime last;
    OSTicksToCalendarTime(nteGlobal::getLastDownload(), &last);
    OSTicksToCalendarTime(nteGlobal::getTime(NULL), &now);
    if (!s_ignoreLastDownload && now.year == last.year && now.month == last.month && now.mday == last.mday) {
        nteGlobal::updateButtonCondition();
        m_isFinished = true;
        m_isIdle = true;
        m_isCancelled = true;
        OSResumeThread(&m_thread);
        return true;
    }
    if (m_collectionIO == NULL) {
        m_collectionIO = new (m_heap) gfCollectionIO(m_heap);
        if (m_collectionIO == NULL) {
            nteGlobal::updateButtonCondition();
            m_isFinished = true;
            m_isIdle = true;
            m_isCancelled = true;
            OSResumeThread(&m_thread);
            return true;
        }
    }
    m_lastDownload = nteGlobal::getLastDownload();
    m_isIdle = false;
    m_mode = Mode_Setting;
    OSResumeThread(&m_thread);
    return true;
}

void nteCheckData::showError(s32 errorCode, s32 errorType) {
    if (errorType == 6) {
        m_isCancelled = true;
    } else if (errorType == 7) {
        m_isCancelled = true;
    }
}

void nteCheckData::notifyDoneNDProc(s32 request, s32 error, u32 size) {
    switch (request) {
    case nteND::Request_Startup:
        if (error != 0) {
            m_isCancelled = true;
        }
        break;
    case nteND::Request_Finish:
        break;
    case nteND::Request_Download:
        if (error == 0) {
            gfCryptoAES crypto;
            crypto.m_freeDst = true;
            if (crypto.decrypt(m_buffer, size, m_heap)) {
                while (!crypto.m_isDone) {
                    OSSleepTicks(OS_MSEC_TO_TICKS(1));
                }
                if (crypto.m_result == 0) {
                    if (m_mode == Mode_Setting) {
                        _reflectSetting(crypto.m_dst, crypto.m_dstSize);
                    } else if (m_mode == Mode_Deliv) {
                        _storeDelivData(crypto.m_dst, crypto.m_dstSize);
                    }
                }
            }
        }
        if (m_buffer) {
            gfHeapManager::free(m_buffer);
            m_buffer = NULL;
        }
        m_isDownloaded = true;
        break;
    }
}

s32 nteCheckData::selectDLFile(nteDLFileEntry* files, s32 count, void** outBuffer, u32* outSize) {
    OSCalendarTime calendar;
    OSTicksToCalendarTime(m_lastDownload, &calendar);
    if (s_ignoreLastDownload) {
        calendar.year = 2000;
        calendar.month = 0;
        calendar.mday = 1;
    }
    s32 today = calendar.year * 10000;
    today += (calendar.month + 1) * 100;
    today += calendar.mday;
    u32 language = nteWiiConnect24::getLangId();
    if (language > 99) {
        language = 0;
    }
    char languageText[8];
    sprintf(languageText, "%02d", language);
    bool permitted = true;
    if (m_mode == Mode_Deliv) {
        if (!nteGlobal::isPermitService()) {
            permitted = false;
        }
    }
    s32 selected = -1;
    if (permitted) {
        for (s32 i = 0; i < count; i++) {
            if (m_mode == Mode_Setting) {
                if (strlen(files[i].name) == 15 && files[i].name[0] == 's' && files[i].name[9] == '_' && files[i].name[10] == '1' &&
                    files[i].name[11] == '.' && files[i].name[12] == 'b' && files[i].name[13] == 'i' && files[i].name[14] == 'n') {
                    char date[9];
                    memcpy(date, files[i].name + 1, 8);
                    date[8] = 0;
                    if (atoi(date) > today) {
                        selected = i;
                        break;
                    }
                }
            } else if (m_mode == Mode_Deliv) {
                if (strlen(files[i].name) == 16 && files[i].name[0] == 'd' && files[i].name[9] == '_' && languageText[0] == files[i].name[10] &&
                    languageText[1] == files[i].name[11] && files[i].name[12] == '.' && files[i].name[13] == 'b' &&
                    files[i].name[14] == 'i' && files[i].name[15] == 'n') {
                    char date[9];
                    memcpy(date, files[i].name + 1, 8);
                    date[8] = 0;
                    if (atoi(date) > today) {
                        selected = i;
                        break;
                    }
                }
            }
        }
    }
    if (selected >= 0) {
        if (m_buffer != NULL) {
            gfHeapManager::free(m_buffer);
            m_buffer = NULL;
        }
        u32 size = files[selected].size;
        m_buffer = gfHeapManager::alloc(m_heap, size, 0x20);
        *outBuffer = m_buffer;
        if (m_buffer != NULL) {
            *outSize = size;
        } else {
            *outSize = 0;
        }
    }
    return selected;
}

// Hands a downloaded setting file to the game.
bool nteCheckData::_reflectSetting(void* data, u32 size) {
    u8 count = nteFile::getSections_Direct(static_cast<u8*>(data));
    if (count != 1) {
        return false;
    }
    nteSection section;
    if (!section.setSection(nteFile::getSectionData_Direct(static_cast<u8*>(data), 0))) {
        return false;
    }
    nteFileDataPhotoBase* fileData = static_cast<nteFileDataPhotoBase*>(section.extractData(m_heap));
    if (fileData == NULL) {
        return false;
    }
    if (fileData->m_type == 0) {
        static_cast<nteFileDataSetting*>(fileData)->setDataToGameGlobal();
        OSCalendarTime now;
        OSTicksToCalendarTime(nteGlobal::getTime(NULL), &now);
        nteGlobal::setTimeStampFileSetting(now.year, now.month + 1, now.mday);
        nteGlobal::setLastDownload(now.year, now.month + 1, now.mday);
    }
    delete fileData;
    return false;
}

// Saves the snapshots, replays and stages of a delivered file; true if at least one was saved.
bool nteCheckData::_storeDelivData(void* data, u32 size) {
    if (m_collectionIO == NULL) {
        return false;
    }
    bool isStored;
    nteSectionData* sectionData;
    u32 sectionSize;
    u8 i;
    int fileType;
    isStored = false;
    u8 count = nteFile::getSections_Direct(static_cast<u8*>(data));
    for (i = 0; i < count; i++) {
        nteSection section;
        if (!section.setSection(nteFile::getSectionData_Direct(static_cast<u8*>(data), i))) {
            continue;
        }
        if (section.getSize() == 0) {
            continue;
        }
        fileType = 0;
        switch (section.getDataType()) {
        case 1:
            fileType = 1;
            break;
        case 2:
            fileType = 2;
            break;
        case 3:
            fileType = 3;
            break;
        }
        if (fileType != 0) {
            sectionSize = section.getSize();
            sectionData = section.getData();
            if (m_collectionIO->requestSaveVF(fileType, gfCollectionIO::getDeliveryFileName(fileType), sectionData,
                                              sectionSize, true)) {
                while (!m_collectionIO->m_isReady) {
                    OSSleepTicks(OS_MSEC_TO_TICKS(1));
                }
                if (m_collectionIO->m_result == 0) {
                    isStored = true;
                }
            }
        }
        if (fileType == 1) {
            nteGlobal::setEnableGotDeliveryData(2);
        }
        if (fileType == 2) {
            nteGlobal::setEnableGotDeliveryData(1);
        }
        if (fileType == 3) {
            nteGlobal::setEnableGotDeliveryData(4);
        }
    }
    if (isStored == true) {
        nteGlobal::setTimeStampFileDeliv(OSGetTime());
        OSCalendarTime now;
        OSTicksToCalendarTime(nteGlobal::getTime(NULL), &now);
        nteGlobal::setLastDownload(now.year, now.month + 1, now.mday);
    }
    return isStored;
}

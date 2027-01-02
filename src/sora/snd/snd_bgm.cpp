#include <gm/gm_common.h>
#include <revolution/OS/OSError.h>
#include <mt/mt_prng.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>
#include <types.h>
#include <ut/ut_relocate.h>
#include <gm/gm_global.h>

sndBgmRateSystem* lbl_805A01D8;

sndBgmRateSystem::sndBgmRateSystem() {
    m_rateCount = 0;
    m_currentRate = NULL;
    m_bgmId = 0;
    unk17C = 0;
    m_frame = 0;
    unk184 = 0;
    unk188 = 0;
    unk18C = false;
    unk190 = 0x26FA;
    m_rateArchive = NULL;
    m_rateArchiveSize = 0;
    m_titleArchive = NULL;
    m_titleArchiveSize = 0;
    for (int i = 0; i < 24; i++) {
        m_seriesCount[i] = 0;
        for (int j = 0; j < 50; j++) {
            m_seriesList[i][j] = 0;
        }
    }
    m_enabledTitleCount = 0;
    m_state = 0;
}

sndBgmRateSystem* sndBgmRateSystem::create() {
    if (lbl_805A01D8 == NULL) {
        lbl_805A01D8 = new (Heaps::Sound) sndBgmRateSystem;
    }
    return lbl_805A01D8;
}

// HYPOTHESIS: the name; sndSystem::update calls it every frame. Waits for both archives, builds the rate and title
// tables once, then counts the frames of the music and starts or replays it at the play timing of the chosen track.
void sndBgmRateSystem::update() {
    switch (m_state) {
    case 0:
        m_state = 1;
        break;
    case 1:
        if (m_rateArchiveSize != 0 && m_titleArchiveSize != 0) {
            m_state = 2;
        }
        break;
    case 2:
        setupBGMRate();
        setupBGMList();
        m_state = 3;
        break;
    case 3:
        m_frame++;
        if (m_currentRate != NULL && m_currentRate->m_playTiming != 0 &&
            m_currentRate->m_playTiming != 0xFFFF && m_currentRate->m_playTiming == m_frame) {
            g_sndSystem->startBGM(m_bgmId, unk17C);
        } else if (unk18C && m_frame == unk17C) {
            unk18C = false;
            g_sndSystem->playBGM(m_bgmId, 0, false);
        }
        break;
    case 4:
        break;
    }
}

void sndBgmRateSystem::setupBGMRate() {
    m_rateData = reinterpret_cast<sndBgmRateData*>(g_GameGlobal->m_record->_358C);  // HYPOTHESIS: the rate table of sndBgmRateSystem
    {
        utRelocate relocate(static_cast<u8*>(m_rateArchive), m_rateArchiveSize);
        sndBgmRateSource* source = static_cast<sndBgmRateSource*>(relocate.getPublicAddress("snd_bgmSysData"));
        u32 count = 0;
        for (; source->m_category != 0xFF; source++, count++) {
            m_rateData[count].m_category = source->m_category;
            m_rateData[count].m_bgmId = source->m_bgmId;
            m_rateData[count].m_rate = source->m_rate;
            m_rateData[count].m_playTiming = source->m_playTiming;
        }
        m_rateData[count].m_category = 0xFF;
    }
    u32 category = m_rateData[0].m_category;
    int index = 0;
    int i;
    for (i = 0; i < 45; i++) {
        m_categoryCount[i] = 0;
        m_categoryStart[i] = 0;
    }
    i = 0;
    for (; m_rateData[i].m_category != 0xFF; i++) {
        if (category != m_rateData[i].m_category) {
            m_categoryStart[index + 1] = i;
            index++;
            category = index;
        }
        m_categoryCount[index]++;
        m_rateCount++;
    }
}

// Only the clear loop's register allocation differs.
static inline void clearList(u32* count, u32 (*list)[50]) {
    for (int i = 0; i < 24; i++) {
        count[i] = 0;
        for (int j = 0; j < 50; j++) {
            list[i][j] = 0;
        }
    }
}
void sndBgmRateSystem::setupBGMList() {
    clearList(m_seriesCount, m_seriesList);
    m_enabledTitleCount = 0;
    utRelocate relocate(static_cast<u8*>(m_titleArchive), m_titleArchiveSize);
    m_titleData = static_cast<sndBgmTitleData*>(relocate.getPublicAddress("sndBgmTitleData"));
    for (m_titleCount = 0; m_titleData[m_titleCount].unk8 != 0xFFFFFFFF; m_titleCount++) {
    }
    for (u32 i = 0; i < m_titleCount; i++) {
        sndBgmTitleData* data = &m_titleData[i];
        switch (data->m_playId) {
            case 0x2709:
            case 0x27B9:
            case 0x27BA:
            case 0x27BB:
            case 0x27BC:
            case 0x27BD:
            case 0x27BE:
                break;
            default:
                if (gmCheckBGMIDUseEnable(data->m_playId)) {
                    m_enabledTitleCount++;
                    u32 series = data->m_series;
                    if (series < 21) {
                        m_seriesList[series][m_seriesCount[series]] = i;
                        m_seriesCount[series]++;
                    }
                }
                break;
        }
    }
}

sndBgmRateSystem::~sndBgmRateSystem() { }

void sndBgmRateSystem::setRate(int category, u32 bgmId, u8 rate) {
    for (u32 i = m_categoryStart[category]; m_rateData[i].m_category == category; i++) {
        if (bgmId == m_rateData[i].m_bgmId) {
            m_rateData[i].m_rate = rate;
            return;
        }
    }
}

u8 sndBgmRateSystem::getRate(int category, u32 bgmId) {
    for (u32 i = m_categoryStart[category]; m_rateData[i].m_category == category; i++) {
        if (bgmId == m_rateData[i].m_bgmId) {
            return m_rateData[i].m_rate;
        }
    }
    return 0;
}

u32 sndBgmRateSystem::getBgmId(int category, int index) {
    return m_rateData[m_categoryStart[category] + index].m_bgmId;
}

// TODO: clean up, give variables real names
namespace jj_80078DAC {

struct Inner {
    char pad[4];
    unsigned short value;
};
struct Obj {
    char pad[0x170];
    Inner* inner;
    char pad174[4];
    int id;
    unsigned int fade;
    int unk180;
    char pad184[0xC];
    int saved;
};
extern "C" int setBgmId__16sndBgmRateSystemFiUli(Obj*, int, int, int);
extern "C" int prepareBGM__9sndSystemFii(sndSystem*, int, int);

extern "C" int playBGM__16sndBgmRateSystemFiUli(Obj* self, int arg1, int arg2, unsigned int arg3) {
    if ((unsigned int)(arg2 + 0x10000) != 0xffff) {
        int result = setBgmId__16sndBgmRateSystemFiUli(self, arg1, arg2, 0);
        if (result == -1) {
            self->id = 0;
            return -1;
        }
        self->id = result;
        if (arg1 == 0x2a) {
            if (arg2 == 0)
                self->id = self->saved;
            else
                self->saved = result;
        }
    }
    if (self->id == 0)
        return -1;
    if (self->inner->value == 0) {
        if (!g_sndSystem->playBGM(self->id, arg3, true))
            return -1;
    } else {
        self->fade = arg3;
        self->unk180 = 0;
        if (!prepareBGM__9sndSystemFii(g_sndSystem, self->id, 1))
            return -1;
    }
    return self->id;
}
}

void sndBgmRateSystem::bgmStateChange(u32 state, int fade) {
    switch (m_bgmId) {
        case 0x2751:
            if (state == 2 || state == 3) {
                g_sndSystem->stopBGM(fade);
                m_bgmId = 0x2756;
                m_frame = 0;
                unk18C = true;
                unk17C = 120;
            }
            break;
        case 0x2756:
            if (state == 0 || state == 1) {
                g_sndSystem->stopBGM(fade);
                m_bgmId = 0x2751;
                m_frame = 0;
                unk18C = true;
                unk17C = 120;
            }
            break;
        case 0x27A1: {
            g_sndSystem->stopBGM(fade);
            int bgmId;
            switch (state) {
                case 0: bgmId = 0x27A9; break;
                case 1: bgmId = 0x27AA; break;
                case 2: bgmId = 0x27AB; break;
                case 3: bgmId = 0x27AC; break;
                case 4: bgmId = 0x27AD; break;
                case 5: bgmId = 0x27AE; break;
                case 6: bgmId = 0x27AF; break;
                case 7: bgmId = 0x27B0; break;
                case 8: bgmId = 0x27B1; break;
                case 9: bgmId = 0x27B2; break;
                default: bgmId = 0x27A1; break;
            }
            m_bgmId = bgmId;
            g_sndSystem->playBGM(bgmId, fade, true);
            break;
        }
        case 0x27A9:
        case 0x27AA:
        case 0x27AB:
        case 0x27AC:
        case 0x27AD:
        case 0x27AE:
        case 0x27AF:
        case 0x27B0:
        case 0x27B1:
        case 0x27B2:
            g_sndSystem->stopBGM(fade);
            if (state == 10) {
                m_bgmId = 0x27A1;
                g_sndSystem->playBGM(0x27A1, fade, true);
            } else {
                int bgmId;
                switch (state) {
                case 0: bgmId = 0x27A9; break;
                case 1: bgmId = 0x27AA; break;
                case 2: bgmId = 0x27AB; break;
                case 3: bgmId = 0x27AC; break;
                case 4: bgmId = 0x27AD; break;
                case 5: bgmId = 0x27AE; break;
                case 6: bgmId = 0x27AF; break;
                case 7: bgmId = 0x27B0; break;
                case 8: bgmId = 0x27B1; break;
                case 9: bgmId = 0x27B2; break;
                    default: bgmId = 0x27A1; break;
                }
                m_bgmId = bgmId;
                g_sndSystem->playBGM(bgmId, fade, true);
            }
            break;
    }
}

// HYPOTHESIS: sndBgmRateSystem::stopBGM; st_madein.cpp still calls it by this address name.
extern "C" void fn_800790FC(sndBgmRateSystem* system, int fade) {
    g_sndSystem->stopBGM(fade);
}

int sndBgmRateSystem::prepareBGM(int category, u32 id, int bgmId) {
    if (id != 0xFFFFFFFF) {
        if (bgmId == 0) {
            int selected = setBgmId(category, id, 0);
            if (selected == -1) {
                return -1;
            }
            m_bgmId = selected;
        } else {
            m_bgmId = bgmId;
            setBgmId(category, id, bgmId);
        }
    } else if (category == 0x16) {
        if (m_bgmId >= 0x27A9 && m_bgmId <= 0x27B2) {
            m_bgmId = 0x27A1;
        }
    }
    if (m_bgmId == 0) {
        return -1;
    }
    if (g_sndSystem->prepareBGM(m_bgmId, 1)) {
        return m_bgmId;
    }
    return -1;
}

bool sndBgmRateSystem::isPreparedBGM() {
    return g_sndSystem->isPreparedBGM(m_bgmId);
}

void sndBgmRateSystem::startBGM(u32 param) {
    unk17C = param;
    m_frame = 0;
    g_sndSystem->startBGM(m_bgmId, param);
}

u16 sndBgmRateSystem::getPlayTiming() {
    return m_currentRate->m_playTiming;
}

sndBgmTitleData* sndBgmRateSystem::getBgmTitleDataPlayId(u32 playId) {
    for (u32 i = 0; i < m_titleCount; i++) {
        sndBgmTitleData* data = &m_titleData[i];
        if (data->m_playId == playId) {
            return data;
        }
    }
    return NULL;
}

int sndBgmRateSystem::setBgmId(int category, u32 id, int bgmId) {
    int total = 0;
    m_category = category;
    unk184 = id;
    if (bgmId == 0) {
        if (category == 0x2C) {
            return 0x26F9;
        }
        for (u32 i = m_categoryStart[category]; m_rateData[i].m_category == category; i++) {
            if (gmCheckBGMIDUseEnable(m_rateData[i].m_bgmId)) {
                total += m_rateData[i].m_rate;
            }
        }
        if (total == 0) {
            bgmId = m_rateData[m_categoryStart[category]].m_bgmId;
            m_currentRate = &m_rateData[m_categoryStart[category]];
        } else {
            int roll = randi(total);
            for (u32 i = m_categoryStart[category]; m_rateData[i].m_category == category; i++) {
                if (gmCheckBGMIDUseEnable(m_rateData[i].m_bgmId)) {
                    if (roll < m_rateData[i].m_rate) {
                        bgmId = m_rateData[i].m_bgmId;
                        m_currentRate = &m_rateData[i];
                        OSReport("PlayID[%5d] Index[%d]\n", bgmId, i);
                        break;
                    }
                    roll -= m_rateData[i].m_rate;
                }
            }
        }
        switch (bgmId) {
            case 0x2751:
                if (id == 2 || id == 3) {
                    bgmId = 0x2756;
                }
                break;
        }
        return bgmId;
    }
    m_currentRate = NULL;
    for (u32 i = m_categoryStart[category]; m_rateData[i].m_category == category; i++) {
        if (bgmId == m_rateData[i].m_bgmId) {
            m_currentRate = &m_rateData[i];
            break;
        }
    }
    return bgmId;
}

bool sndBgmRateSystem::getSeriesAndId(u32 playId, u32* series, u32* index) {
    for (u32 i = 0; i < 24; i++) {
        for (u32 j = 0; j < m_seriesCount[i]; j++) {
            if (playId == m_titleData[m_seriesList[i][j]].m_playId) {
                *series = i;
                *index = j;
                return true;
            }
        }
    }
    return false;
}

u32 sndBgmRateSystem::getSeriesId(u32 key) {
    u32 i;
    for (i = 0; i < 24; i++) {
        if (m_titleData[m_seriesList[i][0]].m_series >= key) {
            break;
        }
    }
    return i;
}

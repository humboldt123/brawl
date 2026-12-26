#include <gf/gf_task.h>
#include <sr/sr_common.h>
#include <st/st_area_manager.h>
#include <st/st_trigger.h>
#include <types.h>

template <class T> bool stAreaManager::search(T* areas, u32 areaId, u32* index) {
    u32 i;
    for (i = 0; i < m_size; i++) {
        if (areas[i].m_areaId != 0 && areaId == areas[i].m_areaId) {
            *index = i;
            return true;
        }
    }
    for (i = 0; i < m_size; i++) {
        if (areas[i].m_areaId == 0) {
            *index = i;
            return false;
        }
    }
    *index = m_size;
    return false;
}

stAreaManager::stAreaManager() : gfTask("stAreaManager", Category_None, 1, 0xD, true) {
    m_windAreas = NULL;
    m_beltAreas = NULL;
    m_waterAreas = NULL;
    m_size = 0;
}

stAreaManager::~stAreaManager() { }

void stAreaManager::initMng(u32 size) {
    if (m_size != 0) {
        m_size = 0;
        if (m_windAreas) {
            delete[] m_windAreas;
        }
        if (m_beltAreas) {
            delete[] m_beltAreas;
        }
        if (m_waterAreas) {
            delete[] m_waterAreas;
        }
        if (m_hitPointEffectAreas) {
            delete[] m_hitPointEffectAreas;
        }
        m_windAreas = nullptr;
        m_beltAreas = nullptr;
        m_waterAreas = nullptr;
        m_hitPointEffectAreas = nullptr;
    }
    m_size = size;
    m_windAreas = new (Heaps::StageInstance) stMovementAreaInfoData[size];
    m_beltAreas = new (Heaps::StageInstance) stMovementAreaInfoData[size];
    m_waterAreas = new (Heaps::StageInstance) stWaterAreaInfoData[size];
    m_hitPointEffectAreas = new (Heaps::StageInstance) stHitPointEffectAreaInfoData[size];
    for (u32 i = 0; i < m_size; i++) {
        m_windAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_beltAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_waterAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_hitPointEffectAreas[i].m_areaId = 0;
    }
}

void stAreaManager::eraseAll() {
    for (u32 i = 0; i < m_size; i++) {
        m_windAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_beltAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_waterAreas[i].m_areaId = 0;
    }
    for (u32 i = 0; i < m_size; i++) {
        m_hitPointEffectAreas[i].m_areaId = 0;
    }
}

void stAreaManager::clearAll() {
    m_size = 0;
    if (m_windAreas) {
        delete[] m_windAreas;
    }
    if (m_beltAreas) {
        delete[] m_beltAreas;
    }
    if (m_waterAreas) {
        delete[] m_waterAreas;
    }
    if (m_hitPointEffectAreas) {
        delete[] m_hitPointEffectAreas;
    }
    m_windAreas = nullptr;
    m_beltAreas = nullptr;
    m_waterAreas = nullptr;
    m_hitPointEffectAreas = nullptr;
}

u32 stAreaManager::setWind(stMovementAreaInfoData* data) {
    u32 index;
    search(m_windAreas, data->m_areaId, &index);
    if (index < m_size) {
        m_windAreas[index] = *data;
    }
    return index;
}

u32 stAreaManager::setBelt(stMovementAreaInfoData* data) {
    u32 index;
    search(m_beltAreas, data->m_areaId, &index);
    if (index < m_size) {
        m_beltAreas[index] = *data;
    }
    return index;
}

u32 stAreaManager::setWater(stWaterAreaInfoData* data) {
    u32 index;
    search(m_waterAreas, data->m_areaId, &index);
    if (index < m_size) {
        m_waterAreas[index] = *data;
    }
    return index;
}

u32 stAreaManager::setHitPointEffect(stHitPointEffectAreaInfoData* data) {
    u32 index;
    search(m_hitPointEffectAreas, data->m_areaId, &index);
    if (index < m_size) {
        m_hitPointEffectAreas[index] = *data;
    }
    return index;
}

void stAreaManager::setWindParam(stMovementAreaInfoData* data, u32 index) {
    if (index < m_size) {
        m_windAreas[index] = *data;
    }
}

void stAreaManager::setBeltParam(stMovementAreaInfoData* data, u32 index) {
    if (index < m_size) {
        m_beltAreas[index] = *data;
    }
}

void stAreaManager::setWaterParam(stWaterAreaInfoData* data, u32 index) {
    if (index < m_size) {
        m_waterAreas[index] = *data;
    }
}

void stAreaManager::erase(u32 areaId) {
    u32 index;
    if (m_size != 0) {
        if (search(m_windAreas, areaId, &index)) {
            m_windAreas[index].m_areaId = 0;
        }
        if (search(m_beltAreas, areaId, &index)) {
            m_beltAreas[index].m_areaId = 0;
        }
        if (search(m_waterAreas, areaId, &index)) {
            m_waterAreas[index].m_areaId = 0;
        }
        if (search(m_hitPointEffectAreas, areaId, &index)) {
            m_hitPointEffectAreas[index].m_areaId = 0;
        }
    }
}

bool stAreaManager::getMovementArea(u32 areaId, stMovementData* data) {
    u32 index;
    if (search(m_windAreas, areaId, &index)) {
        *data = m_windAreas[index].m_data;
        return true;
    }
    if (search(m_beltAreas, areaId, &index)) {
        *data = m_beltAreas[index].m_data;
        return true;
    }
    return false;
}

bool stAreaManager::getWater(u32 areaId, stWaterData* data) {
    u32 index;
    if (search(m_waterAreas, areaId, &index)) {
        *data = m_waterAreas[index].m_data;
        return true;
    }
    return false;
}

bool stAreaManager::getHitPointEffect(u32 areaId, stHitPointEffectData* data) {
    u32 index;
    if (search(m_hitPointEffectAreas, areaId, &index)) {
        *data = m_hitPointEffectAreas[index].m_data;
        return true;
    }
    return false;
}

// TODO: clean up, give variables real names
namespace jj_22B4C8 {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct TriggerParam {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
};

extern "C" void checkGimmickInfofromAreaID__12stTriggerMngFUlP20stTriggerGimmickInfo(void* p, void* q);

extern "C" void fn_27_22B4C8(void* a, void* b, TriggerParam* p) {
    p->unk0 = 0;
    p->unk2 = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unk1 = 0;
    p->unkC = -1;
    p->unk10 = 0;
    if (g_stTriggerMng != 0) {
        checkGimmickInfofromAreaID__12stTriggerMngFUlP20stTriggerGimmickInfo(g_stTriggerMng, b);
    }
}
}

void stAreaManager::setValidTriggerfromAreaID(u32 unused, u32 areaId) {
    if (g_stTriggerMng) {
        g_stTriggerMng->setValidfromAreaID(areaId);
    }
}

// The end of phInterface (ph/ph_Interface.h has these words as unk79).
// HYPOTHESIS: the wind areas that the physics world pushes its bodies with, and their number.
struct phInterfaceWindView {
    u8 unk0[0x7C];
    stMovementAreaInfoData* m_windAreas; // 0x7C
    u32 m_windAreaNum;                   // 0x80

    void setWindAreas(stMovementAreaInfoData* areas, u32 num) {
        m_windAreas = areas;
        m_windAreaNum = num;
    }
};

extern phInterfaceWindView* lbl_8049DEC8;

void stAreaManager::processBegin() {
    if (lbl_8049DEC8 != NULL) {
        lbl_8049DEC8->setWindAreas(m_windAreas, m_size);
    }
}

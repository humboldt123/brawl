#pragma once

// What the sequences of sora_scene that run on the adventure data share: the list of the fighters that take part
// (gmAdvData::m_charList and m_slots) and the controllers.

#include <gm/gm_global.h>
#include <types.h>

// Empties the list.
static inline void sqClearAdvFighters() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    int i;
    advData->m_charList.m_num = 0;
    advData->m_charList.m_index = 0;
    for (i = 0; i < 3; i++) {
        advData->m_charList._2[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        g_GameGlobal->m_advData->_4922[i] = -1;
    }
    for (i = 0; i < 0x27; i++) {
        advData->m_charList.m_kinds[i] = -1;
    }
    g_GameGlobal->m_advData->unk5FA = 0;
    g_GameGlobal->m_advData->_5FB = 0;
    for (i = 0; i < 99; i++) {
        gmAdvData::Slot& slot = g_GameGlobal->m_advData->m_slots[i];
        slot.m_id = -1;
        slot.m_value = 0xFF;
    }
}

// Adds a fighter to the end of the list.
static inline void sqAddAdvFighter(int kind) {
    gmAdvData* advData = g_GameGlobal->m_advData;
    gmAdvData::CharList* list = &advData->m_charList;
    list->m_kinds[list->m_num++] = kind;
    advData->m_slots[(s8)advData->unk5FA].m_id = 0;
    advData->m_slots[(s8)advData->unk5FA].m_value = kind;
    advData->unk5FA++;
    advData->_5FB++;
}

// Gives a player of the adventure its controller (-1: none).
static inline void sqSetAdvPad(int player, int padNo) {
    if (g_GameGlobal->m_advData) {
        g_GameGlobal->m_advData->m_padInfo[player].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[player].m_padNo = padNo;
    }
}

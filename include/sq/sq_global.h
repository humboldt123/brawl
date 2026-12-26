#pragma once

// The blocks of the global data that the sequences read through a getter.
// HYPOTHESIS: inline members of GameGlobal in the original (gm_global.h has the first one as getGlobalVsMeleeCondition for
// st_adventure2). The registers of the callers show an inlined call that takes the global data.

#include <gm/gm_global.h>

static inline gmGlobalModeMelee* sqGetModeMelee(GameGlobal* global) { return global->m_modeMelee; }
static inline gmResultInfo* sqGetResultInfo(GameGlobal* global) { return global->m_resultInfo; }
static inline gmSelCharData* sqGetSelCharData(GameGlobal* global) { return global->m_selCharData; }
static inline gmAdvData* sqGetAdvData(GameGlobal* global) { return global->m_advData; }
static inline gmGlobalCorps* sqGetCorps(GameGlobal* global) { return global->m_corps; }
static inline gmSetRule* sqGetSetRule(GameGlobal* global) { return global->m_setRule; }

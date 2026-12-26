#pragma once

// Inline helpers shared by the Subspace Emissary gimmick units: the set-up of one sound or effect slot from a gimmick
// record (an id of 0 or less leaves the slot unused).
// HYPOTHESIS: the names. The effect helper is not static: its "effect_locator" literal is a weak @STRING group that the
// link resolves to the copy of the first unit (.data 0x4BF0).

#include <gr/gr_adventure_motion_ground.h>
#include <gr/gr_gimmick.h>
#include <mt/mt_vector.h>
#include <types.h>

inline void setSoundEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (data->m_id > 0) {
        gimmick->m_soundEffects[index].m_id = data->m_id;
        gimmick->m_soundEffects[index].m_repeatFrame = data->m_repeatFrame;
        gimmick->m_soundEffects[index].m_nodeIndex = (u32)data->m_nodeIndex;
        gimmick->m_soundEffects[index].m_endFrame = data->m_endFrame;
        gimmick->m_soundEffects[index].m_generatorIndex = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

inline void setEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

// Fills an effect slot from an effect id alone.
inline void setEndEffectInfo(grGimmick* gimmick, u32 index, int id, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (id > 0) {
        gimmick->m_effects[index].m_id = id;
        gimmick->m_effects[index].m_repeatFrame = 0;
        gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        gimmick->m_effects[index].m_endFrame = 0;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

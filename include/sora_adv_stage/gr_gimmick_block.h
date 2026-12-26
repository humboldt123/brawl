#pragma once

#include <StaticAssert.h>
#include <gr/gr_gimmick.h>
#include <types.h>

// HYPOTHESIS: The breakable block of the Subspace stages (sora_adv_stage gr_gimmick_block.o). The block record is not
// described yet.
class grAdventureBlockMng;
class grAdventureMineManager;

class grGimmickBlock : public grGimmick {
    friend class grAdventureBlockMng; // the group creates, places and breaks its blocks
    friend class grAdventureMineManager; // HYPOTHESIS: the mine group numbers its mines through unk14C
protected:
    u8 unk14C;            // 0x14C
    u8 m_isBroken;        // 0x14D, set by breakBlock
    float m_hp;           // 0x150, HYPOTHESIS: the durability that requestBreak lowers
    void* m_blockData;    // 0x154, the gimmick record of the block
    grAdventureBlockMng* m_blockMng; // 0x158, the group that is told about breaks

public:
    grGimmickBlock(const char* taskName);
    virtual ~grGimmickBlock();
    virtual void update(float deltaFrame);
    virtual void receiveCollMsg_Attack(grCollStatus* collStatus, grCollisionJoint* collisionJoint);
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void invalidatedByCameraClipping();
    virtual void dbDispInvalidatedByCameraClippingSphere();
    virtual void requestBreak(float damage);
    virtual void breakBlock();

    static grGimmickBlock* create(s16 mdlIndex, const char* taskName);
};
static_assert(sizeof(grGimmickBlock) == 0x15C, "Class is wrong size!");

// BYTES: HYPOTHESIS names; inline resource accessors of the block (a slot is left unused for an id of 0 or less). They are NOT static: the
// effect one keeps its "effect_locator" literal in a weak @STRING group, which MWCC puts at the very end of the unit's .data
// (a static helper puts the literal in front of the statics). Every unit that inlines them gets its own weak copy;
// the linker keeps the first one, gr_gimmick_block's, at .data 0x6380.
inline void setBlockSoundEffect(grGimmick* gimmick, int index, int soundId, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (soundId > 0) {
        gimmick->m_soundEffects[index].m_id = soundId;
        gimmick->m_soundEffects[index].m_repeatFrame = 0;
        gimmick->m_soundEffects[index].m_nodeIndex = 0;
        gimmick->m_soundEffects[index].m_endFrame = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

// BYTES: the index is unsigned (grAdventureShutter::startup folds the constant part of i + 5 into the slot offset; an int
// index multiplies at run time).
inline void setBlockEffect(grGimmick* gimmick, u32 index, int effectId, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (effectId > 0) {
        gimmick->m_effects[index].m_id = effectId;
        gimmick->m_effects[index].m_repeatFrame = 0;
        gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        gimmick->m_effects[index].m_endFrame = 0;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = 1.0f;
    }
}

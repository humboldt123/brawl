// Local shadow of BrawlHeaders/wn/wn_module_accesser_build_data.h: the complete constructor (sora_melee) and the stored
// values that the article constructors read directly.
#pragma once

#include <StaticAssert.h>
#include <so/so_module_accesser_build_data.h>
#include <types.h>
#include <so/ground/so_ground_module_impl.h>

class wnGroundConditionCheckerImpl : public soGroundConditionChecker {
public:
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser);
};

// The build data of an article: the module accesser builder queries it through the soModuleAccesserBuildData interface
// (sora_melee implements the queries from the article data block).
// HYPOTHESIS: names of the values beyond kind, data, heaps and resource group.
class wnModuleAccesserBuildData : public soModuleAccesserBuildData {
public:
    s32 m_kind;                     // +0x4
    const void* m_data;             // +0x8: the article's static data block
    u8 m_resGroupNo;                // +0xC
    s32 unk10;
    soParamAccesser* m_paramAccesser; // +0x14
    s32 unk18;
    s32 unk1C;
    Heaps::HeapType m_instanceHeap;       // +0x20
    Heaps::HeapType m_nwModelInstanceHeap; // +0x24
    Heaps::HeapType m_nwMotionInstanceHeap; // +0x28
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;

    wnModuleAccesserBuildData(s32 kind, const void* data, Heaps::HeapType instHeap, Heaps::HeapType nwModelInstHeap,
                              Heaps::HeapType nwMotionInstHeap, u8 resGroupNo, s32 unk10, soParamAccesser* paramAccesser,
                              s32 unk18, s32 unk1C, s32 unk2C, s32 unk30, s32 unk34, s32 unk38, s32 unk3C);
#ifdef WN_BUILD_DATA_INLINE_DTOR
    // BYTES: a declared (empty) destructor: its weak copy comes out where the article constructor first destroys the
    // build data temporary; the implicit one is only generated after the constructor's other weak copies.
    virtual ~wnModuleAccesserBuildData() { }
#endif

    virtual u32 getMdlResId() const;
    virtual u32 getAnmResId() const;
    virtual u8 getResGroupNo() const;
#ifdef WN_BUILD_DATA_INLINE_QUERIES
    // BYTES: the unit that owns a build data vtable holds the copies of these queries; every other unit only declares them.
    virtual s32 getTeam() const { return unk10; }
#else
    virtual s32 getTeam() const;
#endif
    virtual soMotionData* getMotionData() const;
    virtual soShakeData* getShakeData() const;
    virtual soVisibilityData* getVisibilityData() const;
    virtual soStatusData* getStatusData() const;
    virtual soGroundConditionChecker* getGroundConditionChecker() const;
    virtual void* getEffectEmitData() const;
    virtual soEffectCommonData* getEffectCommonData() const;
    virtual soParamAccesser* getParamAccesser() const;
#ifdef WN_MARIO_FIREBALL_UNIT
    virtual u8 getAreaCategory() const;
#else
    virtual s32 getAreaCategory() const;
#endif
    virtual void* getCameraRangeSet() const;
    virtual void* getCameraClipSphereSet() const;
#ifdef WN_BUILD_DATA_INLINE_QUERIES
    virtual void* getItemNodeData() const { return NULL; }
    virtual soJostleData* getJostleData() const;
    virtual Heaps::HeapType getInstanceHeap() const { return m_instanceHeap; }
    virtual Heaps::HeapType getNWModelInstanceHeap() const { return m_nwModelInstanceHeap; }
    virtual Heaps::HeapType getNWMotionInstanceHeap() const { return m_nwMotionInstanceHeap; }
#else
    virtual void* getItemNodeData() const;
    virtual soJostleData* getJostleData() const;
    virtual Heaps::HeapType getInstanceHeap() const;
    virtual Heaps::HeapType getNWModelInstanceHeap() const;
    virtual Heaps::HeapType getNWMotionInstanceHeap() const;
#endif
    virtual void* getAnimCmdData(u32 eventThread, s32 p2) const;
};
static_assert(sizeof(wnModuleAccesserBuildData) == 0x40, "Class is wrong size!");

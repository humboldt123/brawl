#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local copy layout used only by abstract array instantiations; SDK unchanged.
// HYPOTHESIS: field grouping follows copies; field meanings remain unknown.
#ifdef FT_INSTANCE_MANAGER_UNIT
#include <ft/ft_entry.h>
#include <so/so_array.h>
#include <sr/sr_common.h>
class Fighter;
struct ftCreate {
    int m_entryId;
    ftKind m_kind;
    HeapType m_instanceHeapType;
    HeapType m_nwModelInstanceHeapType;
    HeapType m_nwMotionInstanceHeapType;
};
#endif

class ftInstanceManager {
public:
class InstanceInfo {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
#ifdef FT_INSTANCE_MANAGER_UNIT
    InstanceInfo() { }
#else
    InstanceInfo(); // sora_melee 0x124DA0: defined empty (the weak group of soArrayVector<InstanceInfo, 16>)
#endif
#ifdef FT_INSTANCE_INFO_DTOR
    ~InstanceInfo() { }
#endif
};
#ifdef FT_INSTANCE_MANAGER_UNIT
    soArrayVector<InstanceInfo, 16> m_instances;
    Fighter* create(const ftCreate* create);
    void remove(Fighter* fighter);
    ~ftInstanceManager();
#endif
};
static_assert(sizeof(ftInstanceManager::InstanceInfo) == 24, "Class is wrong size!");
#ifdef FT_INSTANCE_MANAGER_UNIT
static_assert(sizeof(ftInstanceManager) == 0x18C, "Class is wrong size!");
#endif

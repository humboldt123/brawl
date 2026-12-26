// Local BrawlHeaders shadow: add the resource constructor with IDs.
#pragma once

#include <StaticAssert.h>
#include <so/resource/so_resource_id_accesser.h>
#include <types.h>

class soModuleAccesser;

class itResourceIdAccesserImpl : public soResourceIdAccesserImpl {
    soModuleAccesser* m_moduleAccsr;
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
public: // BaseItem::activate stores the id of the item's archive directly
#endif
    u32 m_archiveId;
public:
    itResourceIdAccesserImpl();
    itResourceIdAccesserImpl(soModuleAccesser* moduleAccesser, u32 modelId, u32 animationId, u32 archiveId);
    virtual ~itResourceIdAccesserImpl() { }
    virtual u32 getArchiveId() const;

    itKind getItKind() const;
};
static_assert(sizeof(itResourceIdAccesserImpl) == 0x20, "Class is the wrong size!");

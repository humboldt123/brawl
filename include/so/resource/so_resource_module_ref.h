#pragma once

#include <so/resource/so_resource_module_impl.h>

class soResourceModuleRef : public soResourceModule {
#ifdef IT_RESOURCE_MODULE_REF_BASE
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    friend class BaseItem; // HYPOTHESIS: BaseItem::isUseOuterRes compares the two modules itself
#endif
protected:
#endif
    soResourceModuleImpl unkC;
    soResourceModule* unk24;
    s32 unk28;

public:
#ifdef IT_RESOURCE_MODULE_REF_BASE
    // BYTES: itResourceModuleImpl's constructor inlines this one (the referenced module starts as the embedded impl).
    soResourceModuleRef(soResourceIdAccesser* accesser, u8 group) : soResourceModule(false), unkC(2, accesser, group), unk24(&unkC), unk28(-1) { }
    virtual nw4r::g3d::ResFile getTexFile(u16 fileIndex, u32 texResId);
    virtual nw4r::g3d::ResFile getMdlFile(u16 fileIndex, u32 mdlResId);
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex, u32 anmResId, u32 p3);
    virtual void* getBinFile(u32 binResId, u16 fileIndex, s32 archiveId);
    virtual void* getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex);
#endif
    virtual soResourceIdAccesser* getResourceIdAccesser();
    virtual u32 getGroupNo(int index);
    virtual void setGroupNo(u8 group, u16 index);
    void setReference(soResourceModule* resource);
    void clearReference();
};

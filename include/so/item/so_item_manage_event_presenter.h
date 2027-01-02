#pragma once
// SHADOW of BrawlHeaders/so/item/so_item_manage_event_presenter.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <types.h>
#include <it/it_archive.h>
#include <so/event/so_event_presenter.h>

class soModuleAccesser;
class BaseItem;

class soItemManageEventObserver : public soEventObserver<soItemManageEventObserver> {
public:
    soItemManageEventObserver(short unitID) : soEventObserver<soItemManageEventObserver>(unitID) {};
#ifdef FT_FIGHTER_FIELDS
    soItemManageEventObserver(short manageId, s8 p2) : soEventObserver<soItemManageEventObserver>(0xc) { initialize(manageId, p2); }
#endif

#ifdef FT_MODULE_BUILDER
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#ifdef SO_ITEM_MANAGE_MODULE_IMPL_CTOR
    // BYTES: the item manage module emits the weak default bodies, each after the function that calls it; they fill the vtable of this class.
    // HYPOTHESIS: the last bool of notifyVisibilityItem is the real type (the module forwards it without narrowing);
    // the observers' overrides still build with the u8 form.
    virtual bool notifyHaveItemPreCheck(BaseItem* item, bool*) { return true; }
    virtual void notifyHaveItem(itParam::SizeKind, BaseItem* item, u32 nodeIndex, u32 index, bool) { }
    virtual void notifyAttachItem(BaseItem* item, u32 nodeIndex, u32 attachNodeIndex, bool, bool) { }
    virtual bool notifyUseItem(BaseItem* item, u32 nodeIndex, bool* isRemoved) { return true; }
    virtual void notifyThrowItem(BaseItem* item, u32 nodeIndex, int*) { }
    virtual void notifyDropItem(BaseItem*) { }
    virtual void notifyShootBulletItem(BaseItem* item) { }
    virtual void notifyEjectItem(BaseItem* item, u32 index, bool) { }
    virtual void notifyEjectAttachItem(BaseItem* item, u32 index, bool) { }
    virtual void notifyVisibilityItem(BaseItem* item, int, bool, bool) { }
#else
    virtual bool notifyHaveItemPreCheck(BaseItem* item, bool*);
    virtual void notifyHaveItem(itParam::SizeKind, BaseItem* item, u32 nodeIndex, u32 index, bool);
    virtual void notifyAttachItem(BaseItem* item, u32 nodeIndex, u32 attachNodeIndex, bool, bool);
    virtual bool notifyUseItem(BaseItem* item, u32 nodeIndex, bool* isRemoved);
    virtual void notifyThrowItem(BaseItem* item, u32 nodeIndex, int*);
    virtual void notifyDropItem(BaseItem*);
    virtual void notifyShootBulletItem(BaseItem* item);
    virtual void notifyEjectItem(BaseItem* item, u32 index, bool);
    virtual void notifyEjectAttachItem(BaseItem* item, u32 index, bool);
    virtual void notifyVisibilityItem(BaseItem* item, int, bool, u8);
#endif
};
static_assert(sizeof(soItemManageEventObserver) == 12, "Class is wrong size!");
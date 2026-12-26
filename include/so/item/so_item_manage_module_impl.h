// SHADOW of BrawlHeaders/so/item/so_item_manage_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call). Built only for fighter RELs.
#pragma once

#include <StaticAssert.h>
#include <so/item/so_item_manage_event_presenter.h>
#include <so/link/so_link_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#ifndef SO_NULL_UNIT // so_null.cpp includes it in its own order
#include <so/item/so_item_pick_transactor_impl.h>
#else
#include <so/item/so_item_info.h>
class soItemSearch;
class soItemPickTransactor;
#endif
#include <so/so_null.h>
#include <so/so_array.h>
#include <types.h>

class soModuleAccesser;
class BaseItem;

struct soItemNodeData {
    struct AttachData {
        itKind m_itKind;
        u32 m_nodeIndex;
        char m_8[0x8];
    };
    static_assert(sizeof(AttachData) == 0x10, "Class is wrong size!");

    u32 m_haveNNodeIndex;
    u32 m_haveNNodeIndex_;
    u32 m_throwNNodeIndex;
    u32 m_numAttachNodes;
    AttachData* m_attachNodesData;
    char _0x14[4];
};
static_assert(sizeof(soItemNodeData) == 0x18, "Class is wrong size!");

class soItemManageModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soItemManageModule(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_ITEM_MANAGE_MODULE_INLINE_DTOR
    // The module implementation's destructor expands the base destructor in place.
    virtual ~soItemManageModule() { }
#else
    virtual ~soItemManageModule();
#endif
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void begin() SO_INTERFACE_PURE;
    virtual void check() SO_INTERFACE_PURE;
    virtual bool haveItem(itKind kind, u32 variation, u32 index, bool) SO_INTERFACE_PURE;
    virtual bool createThrowItem(itKind kind, u32 variation, u32 nodeIndex, float angle, float speed, float power) SO_INTERFACE_PURE;
    virtual bool haveItem(BaseItem* item, u32 index, bool, bool) SO_INTERFACE_PURE;
    virtual bool haveItem(u32 nodeIndex, BaseItem* item, u32 index, bool, bool) SO_INTERFACE_PURE;
    virtual bool useItem(BaseItem* item) SO_INTERFACE_PURE;
    virtual bool attachItem(BaseItem* item, bool) SO_INTERFACE_PURE;
#ifdef SO_ITEM_MANAGE_MODULE_INT_PICKUP
    // BYTES: the unit itself passes the first argument on as a whole word. HYPOTHESIS: this is the real type everywhere.
    virtual bool pickupItem(int, u32, u32, u32 index) SO_INTERFACE_PURE;
#else
    virtual bool pickupItem(u8, u32, u32, u32 index) SO_INTERFACE_PURE;
#endif
    virtual bool isSuccessPickupItem() SO_INTERFACE_PURE;
    virtual bool isHaveItem(u32 index) const SO_INTERFACE_PURE;
    virtual itParam::SizeKind getHaveItemSize(u32 index) const SO_INTERFACE_PURE;
    virtual itKind getHaveItemKind(u32 index) const SO_INTERFACE_PURE;
    virtual itParam::TraitFlag getHaveItemTrait(u32 index) const SO_INTERFACE_PURE;
    virtual itParam::HaveKind getHaveItemHoldKind(u32 index) SO_INTERFACE_PURE;
    virtual int getHaveItemParamInt(u32, u32 index) const SO_INTERFACE_PURE;
    virtual float getHaveItemParamFloat(u32, u32 index) const SO_INTERFACE_PURE;
    virtual void getHaveItemInfo(soItemInfo*, u32 index) const SO_INTERFACE_PURE;
    virtual itParam::SizeKind getPickableItemSize() SO_INTERFACE_PURE;
    virtual itKind getPickableItemKind() SO_INTERFACE_PURE;
    virtual itParam::TraitFlag getPickableItemTrait() SO_INTERFACE_PURE;
    virtual void getPickableItemInfo(soItemInfo*) const SO_INTERFACE_PURE;
    virtual bool removeItem(BaseItem*) SO_INTERFACE_PURE;
    virtual void removeItem(u32 index) SO_INTERFACE_PURE;
    virtual void removeAll() SO_INTERFACE_PURE;
    virtual void throwItem(float angle, float speed, float power, u32 index) SO_INTERFACE_PURE;
    virtual void throwItem(float angle, float speed, float power, Vec3f* offset, u32 index) SO_INTERFACE_PURE;
    virtual void dropItem(float, float, u32 index) SO_INTERFACE_PURE;
    virtual void useItem(u32 index) SO_INTERFACE_PURE;
    virtual void warpItem(Vec3f* pos, u32 index) SO_INTERFACE_PURE;
    virtual void bornItem(u32 index) SO_INTERFACE_PURE;
    virtual void shootItemBullet(u32, float, u32 index) SO_INTERFACE_PURE;
    virtual void shootItemBulletBlanks(u32, u32 index) SO_INTERFACE_PURE;
    virtual u32 getShootItemBullet(u32 index) SO_INTERFACE_PURE;
    virtual void updateHaveItemActionInfo(u32 index) SO_INTERFACE_PURE;
    virtual void setHaveItemScaleAnim(float, u32, u32 index) SO_INTERFACE_PURE;
    virtual void setHaveItemAction(u32, float, u32 index) SO_INTERFACE_PURE;
    virtual void setHaveItemVisibility(bool, int index) SO_INTERFACE_PURE;
    virtual void setHaveItemHoldAnim(bool, u32 index) SO_INTERFACE_PURE;
    virtual void setHaveItemConstraintNode(u32, u32 index) SO_INTERFACE_PURE;
    virtual void resetHaveItemConstraintNode(u32 index) SO_INTERFACE_PURE;
    virtual bool attachItem(itKind, u32 variation, bool) SO_INTERFACE_PURE;
    virtual bool isAttachItem(itKind) SO_INTERFACE_PURE;
    virtual u32 getAttachItemCount() SO_INTERFACE_PURE;
    virtual void getAttachItemInfo(soItemInfo*, u32 index) const SO_INTERFACE_PURE;
    virtual void setAttachItemVisibility(bool, itParam::AttachGroup) SO_INTERFACE_PURE;
    virtual u8 getAttachItemVisibility() SO_INTERFACE_PURE;
    virtual void ejectHaveItem(u32 index, bool, bool) SO_INTERFACE_PURE;
    virtual void ejectAttachItem(u32 index, bool, bool) SO_INTERFACE_PURE;
    virtual void eject(int taskId) SO_INTERFACE_PURE;
    virtual void ejectAttach(itKind, bool, bool) SO_INTERFACE_PURE;
    virtual void dropAttach(itKind, float, float) SO_INTERFACE_PURE;
    virtual void dropAttachGroup(itParam::AttachGroup, float, float) SO_INTERFACE_PURE;
    virtual void scaleAttach(itKind, float) SO_INTERFACE_PURE;
    virtual void scaleItem(BaseItem*, float) SO_INTERFACE_PURE;
    virtual void setHaveItemTeam(int, u32 index) SO_INTERFACE_PURE;
};

class soItemManageModuleImpl : public soItemManageModule, public soLinkEventObserver, public soStatusEventObserver, public soAnimCmdEventObserver, public soEventPresenter<soItemManageEventObserver> {
#if defined(FT_MODULE_BUILDER) || defined(SO_ITEM_MANAGE_MODULE_IMPL_CTOR)
public:
    soItemManageModuleImpl(soModuleAccesser* acc, soArray<soItemInfo>* items, soArray<soItemInfo>* items2, void* itemNodeData, void* null1, void* null2);
private:
#endif
    soArray<soItemInfo>* m_haveItemInfoArray;
    soItemNodeData* m_itemNodeData;
    soArray<soItemInfo>* m_attachItemInfoArray;
    soItemSearch* m_itemSearch;
    soItemPickTransactor* m_itemPickTransactor;
    soItemInfo m_pickableItemInfo;
    bool m_isSuccessPickupItem;
    bool _0x61;
    // BYTES: indexed by the attach group and read as bools, without extension.
    bool _0x62[2];
    u8 m_attachItemVisibility;
    char _0x65[3];
    soModuleAccesser* m_moduleAccesser;

public:
    virtual ~soItemManageModuleImpl();
    virtual void activate();
    virtual void deactivate();
    virtual void begin();
    virtual void check();
    virtual bool haveItem(itKind kind, u32 variation, u32 index, bool);
    virtual bool createThrowItem(itKind kind, u32 variation, u32 nodeIndex, float angle, float speed, float power);
    virtual bool haveItem(BaseItem* item, u32 index, bool, bool);
    virtual bool haveItem(u32 nodeIndex, BaseItem* item, u32 index, bool, bool);
    virtual bool useItem(BaseItem* item);
    virtual bool attachItem(BaseItem* item, bool);
#ifdef SO_ITEM_MANAGE_MODULE_INT_PICKUP
    // BYTES: the unit itself passes the first argument on as a whole word. HYPOTHESIS: this is the real type everywhere.
    virtual bool pickupItem(int, u32, u32, u32 index);
#else
    virtual bool pickupItem(u8, u32, u32, u32 index);
#endif
    virtual bool isSuccessPickupItem();
    virtual bool isHaveItem(u32 index) const;
    virtual itParam::SizeKind getHaveItemSize(u32 index) const;
    virtual itKind getHaveItemKind(u32 index) const;
    virtual itParam::TraitFlag getHaveItemTrait(u32 index) const;
    virtual itParam::HaveKind getHaveItemHoldKind(u32 index);
    virtual int getHaveItemParamInt(u32, u32 index) const;
    virtual float getHaveItemParamFloat(u32, u32 index) const;
    virtual void getHaveItemInfo(soItemInfo*, u32 index) const;
    virtual itParam::SizeKind getPickableItemSize();
    virtual itKind getPickableItemKind();
    virtual itParam::TraitFlag getPickableItemTrait();
    virtual void getPickableItemInfo(soItemInfo*) const;
    virtual bool removeItem(BaseItem*);
    virtual void removeItem(u32 index);
    virtual void removeAll();
    virtual void throwItem(float angle, float speed, float power, u32 index);
    virtual void throwItem(float angle, float speed, float power, Vec3f* offset, u32 index);
    virtual void dropItem(float, float, u32 index);
    virtual void useItem(u32 index);
    virtual void warpItem(Vec3f* pos, u32 index);
    virtual void bornItem(u32 index);
    virtual void shootItemBullet(u32, float, u32 index);
    virtual void shootItemBulletBlanks(u32, u32 index);
    virtual u32 getShootItemBullet(u32 index);
    virtual void updateHaveItemActionInfo(u32 index);
    virtual void setHaveItemScaleAnim(float, u32, u32 index);
    virtual void setHaveItemAction(u32, float, u32 index);
    virtual void setHaveItemVisibility(bool, int index);
    virtual void setHaveItemHoldAnim(bool, u32 index);
    virtual void setHaveItemConstraintNode(u32, u32 index);
    virtual void resetHaveItemConstraintNode(u32 index);
    virtual bool attachItem(itKind, u32 variation, bool);
    virtual bool isAttachItem(itKind);
    virtual u32 getAttachItemCount();
    virtual void getAttachItemInfo(soItemInfo*, u32 index) const;
    virtual void setAttachItemVisibility(bool, itParam::AttachGroup);
    virtual u8 getAttachItemVisibility();
    virtual void ejectHaveItem(u32 index, bool, bool);
    virtual void ejectAttachItem(u32 index, bool, bool);
    virtual void eject(int taskId);
    virtual void ejectAttach(itKind, bool, bool);
    virtual void dropAttach(itKind, float, float);
    virtual void dropAttachGroup(itParam::AttachGroup, float, float);
    virtual void scaleAttach(itKind, float);
    virtual void scaleItem(BaseItem*, float);
    virtual void setHaveItemTeam(int, u32 index);

    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual bool isObserv(char unk1);
    virtual void notifyEventLink(soLinkEventArgs *eventInfo, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
};
static_assert(sizeof(soItemManageModuleImpl) == 0x6c, "Class is wrong size!");


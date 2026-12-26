// SHADOW of BrawlHeaders/so/item/so_item_pick_transactor_impl.h: SO_ITEM_PICK_TRANSACTOR_INLINE_DTORS gives the inline
// destructors of a fighter REL's own pick transactor (the soItemPickTransactor one out of line).
#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <it/it_archive.h>
#include <so/item/so_item_search_impl.h>
#include <types.h>

class soModuleAccesser;

#include <so/item/so_item_info.h>

class soItemPickTransactor : SO_NULL_BASE_ACCESS soNull, public soNullable {
public:
#ifdef SO_NULL_UNIT
    soItemPickTransactor(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_ITEM_PICK_TRANSACTOR_INLINE_DTORS
    virtual ~soItemPickTransactor() __attribute__((never_inline)) { }
#elif defined(SO_ITEM_PICK_TRANSACTOR_IMPL_UNIT)
    // BYTES: soItemPickTransactorImpl's own destructor expands this one in place.
    virtual ~soItemPickTransactor() { }
#else
    virtual ~soItemPickTransactor();
#endif
    virtual bool check(soItemSearch*, soItemInfo*, soModuleAccesser*) SO_INTERFACE_PURE;
#ifdef SO_ITEM_MANAGE_MODULE_INT_PICKUP
    virtual bool pickup(soItemSearch*, soModuleAccesser*, int, itParam::TraitMask, u32, u32 index) SO_INTERFACE_PURE; // see soItemManageModule::pickupItem
#else
    virtual bool pickup(soItemSearch*, soModuleAccesser*, u8, itParam::TraitMask, u32, u32 index) SO_INTERFACE_PURE;
#endif
};
static_assert(sizeof(soItemPickTransactor) == 12, "Class is wrong size!");

class soItemPickTransactorImpl : public soItemPickTransactor {
public:
#ifdef SO_ITEM_PICK_TRANSACTOR_INLINE_DTORS
    virtual ~soItemPickTransactorImpl() { }
#else
    virtual ~soItemPickTransactorImpl();
#endif
    virtual bool check(soItemSearch*, soItemInfo*, soModuleAccesser*);
#ifdef SO_ITEM_MANAGE_MODULE_INT_PICKUP
    virtual bool pickup(soItemSearch*, soModuleAccesser*, int, itParam::TraitMask, u32, u32 index); // see soItemManageModule::pickupItem
#else
    virtual bool pickup(soItemSearch*, soModuleAccesser*, u8, itParam::TraitMask, u32, u32 index);
#endif
};
static_assert(sizeof(soItemPickTransactorImpl) == 12, "Class is wrong size!");
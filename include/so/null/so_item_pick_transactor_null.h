#pragma once

class BaseItem;

#include <so/item/so_item_pick_transactor_impl.h>

inline soItemPickTransactor::~soItemPickTransactor() { }

class soItemPickTransactorNull : public soItemPickTransactor {
public:
    soItemPickTransactorNull() : soItemPickTransactor(true) { }
    virtual ~soItemPickTransactorNull() { }
    virtual bool check(soItemSearch*, soItemInfo*, soModuleAccesser*) { return false; }
    virtual bool pickup(soItemSearch*, soModuleAccesser*, u8, itParam::TraitMask, u32, u32 index) { return false; }
};

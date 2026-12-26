#pragma once

#include <so/item/so_item_search_impl.h>

inline soItemSearch::~soItemSearch() { }

class soItemSearchNull : public soItemSearch {
public:
    soItemSearchNull() : soItemSearch(true) { }
    virtual ~soItemSearchNull() { }
    virtual bool search(int*, u32, soModuleAccesser*) { return false; }
};

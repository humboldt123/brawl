#pragma once

#include <types.h>

class soHeapModule;

// The kind/sub kind pair that identifies an article (the first word of its construction info).
// HYPOTHESIS: source spelling of the construction info.
struct wnArticleKindInfo {
    s32 kind;
    s32 subKind;
};
struct wnArticleBuildInfo {
    const wnArticleKindInfo* kindInfo;
    soHeapModule* heapModule;
#if defined(WN_EM_SIMPLE_UNIT) || defined(WN_FOX_LAND_MASTER_UNIT)
    wnArticleBuildInfo(const wnArticleKindInfo* k, soHeapModule* h) : kindInfo(k), heapModule(h) { }
#endif
    // HYPOTHESIS: the constructors read the heap module through this accessor (its inlined result is reused across the three
    // heap queries of the build data instead of being reloaded).
    soHeapModule* getHeapModule() const { return heapModule; }
};

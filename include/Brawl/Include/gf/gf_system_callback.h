#pragma once

#include <StaticAssert.h>
#include <types.h>

class gfReturnStatusCallback {
public:
    gfReturnStatusCallback* m_next;
#if defined(MU_NAME_CPP) || defined(GM_SYSSAVE_TASK_CPP)
    gfReturnStatusCallback() : m_next(NULL) {}
#endif
#ifdef GF_HOMEMENU_CPP
    // HYPOTHESIS: the map names gfHomeMenu's override without const.
    virtual bool returnStatus() = 0;
#else
    virtual bool returnStatus() const = 0;
#endif
};
static_assert(sizeof(gfReturnStatusCallback) == 0x8, "Class is the wrong size!");

class gfReturnStatusCallbackList {
    gfReturnStatusCallback* m_head;
public:
    gfReturnStatusCallbackList() : m_head(nullptr) { }
    void add(gfReturnStatusCallback* node);
    bool remove(gfReturnStatusCallback* node);
    bool process() const;
};
static_assert(sizeof(gfReturnStatusCallbackList) == 0x4, "Class is the wrong size!");

#pragma once

#include <em/term/em_general_term_decide_module_impl.h>

// The general term decide module shared by every item (getInstance): it decides the item-only terms 10000 - 10016
// and hands the terms below 10000 to soGeneralTermDisideModuleImpl.
class itGeneralTermDisideModuleImpl : public soGeneralTermDisideModuleImpl {
public:
    static itGeneralTermDisideModuleImpl* getInstance();
    virtual ~itGeneralTermDisideModuleImpl();
    virtual bool checkEstablishSub(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser, u32* returnWord,
                                   soGeneralTermCache* cache);
};

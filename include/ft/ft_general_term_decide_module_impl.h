#pragma once

#include <em/term/em_general_term_decide_module_impl.h>

// The general term decide module shared by every fighter (g_ftGeneralTermDecideModuleImpl): it decides the
// fighter-only terms 10000 - 10021 and hands every other term to soGeneralTermDisideModuleImpl.
class ftGeneralTermDisideModuleImpl : public soGeneralTermDisideModuleImpl {
public:
    virtual bool checkEstablishSub(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser, u32* returnWord,
                                   soGeneralTermCache* cache);
    virtual ~ftGeneralTermDisideModuleImpl();
};

extern ftGeneralTermDisideModuleImpl g_ftGeneralTermDecideModuleImpl;

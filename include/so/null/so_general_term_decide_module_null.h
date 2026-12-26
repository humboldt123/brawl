#pragma once

#include <em/term/em_general_term_decide_module_impl.h>

class soGeneralTermDecideModuleNull : public soGeneralTermDecideModule {
public:
    soGeneralTermDecideModuleNull() : soGeneralTermDecideModule(true) { }
    virtual bool checkEstablish(soGeneralTerm* term, soModuleAccesser* moduleAccesser, u32* returnWord, soGeneralTermCache* cache) { return true; }
    virtual ~soGeneralTermDecideModuleNull() { }
};

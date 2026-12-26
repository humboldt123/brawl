#pragma once

#include <st/operator/st_operator.h>

class stOperatorEndProduction : public stOperator {
public:
    u32 unk48;
    u32 unk4C;
    u8 unk50[0x30];
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0;
    bool unkA4;
#ifdef SC_MELEE_FULL
    char _A5[0x1F];
#endif

    stOperatorEndProduction();
    // HYPOTHESIS: name (the melee scene starts the production through it; it calls stOperator::requestStart).
    void startOperator();
    virtual void processBegin();
    virtual ~stOperatorEndProduction();
};

#ifdef SC_MELEE_FULL
// The melee scene allocates 0xC4 bytes for it.
static_assert(sizeof(stOperatorEndProduction) == 0xC4, "Class is wrong size!");
#else
static_assert(sizeof(stOperatorEndProduction) == 0xA8, "Class is wrong size!");
#endif

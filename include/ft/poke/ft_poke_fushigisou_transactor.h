#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnPokeFushigisouSeed;

// Fushigisou's per-fighter helper (the code is in sora_melee; the class name is its RTTI string there, and its vtable and
// RTTI name ftKirbyCopyAbilityProcess as the base).
class ftPokeFushigisouTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftPokeFushigisouTransactor();
    virtual ~ftPokeFushigisouTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // HYPOTHESIS: kind 0 from the fighter, 1 for Kirby's copy.
    bool activeArticle1(wnPokeFushigisouSeed* weapon, soModuleAccesser* acc, bool kind);
};
static_assert(sizeof(ftPokeFushigisouTransactor) == 4, "Transactor singleton layout is wrong!");

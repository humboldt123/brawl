#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnGameWatchSausage;

// Game & Watch's per-fighter helper (the code is in sora_melee): starts the sausage article.
class ftGameWatchTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftGameWatchTransactor();
    virtual ~ftGameWatchTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // HYPOTHESIS: the id is the model resource of the fighter.
    bool activeArticle(wnGameWatchSausage* weapon, soModuleAccesser* acc, u32 mdlResId);
};
static_assert(sizeof(ftGameWatchTransactor) == 4, "Transactor singleton layout is wrong!");

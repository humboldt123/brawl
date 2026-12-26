#pragma once

#include <ft/ft_status_uniq_process_damage.h>

// HYPOTHESIS: class shape from the shared Down_Damage status (kind 0x54) on top of the damage base.
class ftStatusUniqProcessDownDamage : public ftStatusUniqProcessDamage {
public:
    ftStatusUniqProcessDownDamage() { }
    virtual ~ftStatusUniqProcessDownDamage() { }
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
};

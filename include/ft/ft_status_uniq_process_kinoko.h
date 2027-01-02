#pragma once

#include <so/status/so_status_uniq_process.h>

// The mushroom size change status (Super Mushroom and Poison Mushroom). Names from the module map.
class ftStatusUniqProcessKinoko : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessKinoko() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind);

    // Called by Fighter as well, when it restores the scale of a size change.
    static float getFixScale(soModuleAccesser* moduleAccesser, int kind, int stage);
};

extern ftStatusUniqProcessKinoko g_ftStatusUniqProcessKinoko;

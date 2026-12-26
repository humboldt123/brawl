#pragma once

#include <so/status/so_status_uniq_process.h>

// Class shapes from the module map.
class wnFoxLandMasterStatusUniqProcessCommon : public soStatusUniqProcess {
public:
    virtual ~wnFoxLandMasterStatusUniqProcessCommon() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execMapCorrection(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    void controllCaterpillar(soModuleAccesser* moduleAccesser);
    void slideZFromSpeed(soModuleAccesser* moduleAccesser);
    void vibrationYFromSpeed(soModuleAccesser* moduleAccesser);
    void vibrationYByLanding(soModuleAccesser* moduleAccesser);
};

extern wnFoxLandMasterStatusUniqProcessCommon g_wnFoxLandMasterStatusUniqProcessCommon;

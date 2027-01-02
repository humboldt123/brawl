#pragma once

#include <so/status/so_status_uniq_process.h>

struct soLinkEventArgs;
class StageObject;

// The status of the fighters that sit out Captain Falcon's final smash. Names from the module map.
class ftStatusUniqProcessCaptainFinalOther : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessCaptainFinalOther() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
    // Called by Fighter::notifyEventLink for link event 0x450.
    static void linkMessageProcedure(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4);
};

extern ftStatusUniqProcessCaptainFinalOther g_ftStatusUniqProcessCaptainFinalOther;

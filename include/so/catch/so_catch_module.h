#pragma once
#include <so/so_null.h>
#include <types.h>
// Virtual prefix verified against soCatchModuleImpl's constructor-installed
// table at sora_melee data 0x7440. Later slots are not needed here.
class soCatchModule {
public:
    virtual ~soCatchModule();
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void setNodes(int, int, float) SO_INTERFACE_PURE;
    virtual void initInfo() SO_INTERFACE_PURE;
    virtual void setCatch(int taskId) SO_INTERFACE_PURE;
    virtual bool isCatch() SO_INTERFACE_PURE;
    virtual void onCatchFlag() SO_INTERFACE_PURE;
    virtual void offCatchFlag() SO_INTERFACE_PURE;
    // HYPOTHESIS: both zero/one-only control arguments are bool; original spelling unknown.
    virtual void catchCut(bool, bool) SO_INTERFACE_PURE;
#ifdef SO_CATCH_MODULE_CLING_SLOTS
    // Opt-in (default off): the cling slots after catchCut, named from the sora_melee map entries of soCatchModuleImpl's
    // table. clingCut reads its argument (r4) in sora_melee.
    virtual void updatePosCling() SO_INTERFACE_PURE;
    virtual void updateLRCling() SO_INTERFACE_PURE;
    // HYPOTHESIS: the argument is a bool (callers pass 0).
    virtual void clingCut(bool) SO_INTERFACE_PURE;
    virtual bool checkDamage() SO_INTERFACE_PURE;
    virtual void setSendCutEvent(bool sendCutEvent) SO_INTERFACE_PURE;
#ifdef SO_CATCH_CHECK_SLOT
    // Queues the module's catch for soCatchManager; soCatchModuleNull does not declare it.
    virtual bool check() SO_INTERFACE_PURE;
#endif
#endif
};

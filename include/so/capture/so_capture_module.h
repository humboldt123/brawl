#pragma once
#include <so/so_null.h>
#include <types.h>
// The capture module (soModuleAccesser slot captureModule): the slots the Enemy unit calls. Later slots are not needed here.
// HYPOTHESIS: the prefix mirrors soCatchModule (so/catch/so_catch_module.h); the Enemy constructor calls the fourth slot
// with (0, node, 0.0f) right after the catch module's setNodes. The other names come from what the Enemy's capture
// handlers (cutCapture, notifyEventCaptureStatus, notifyEventLink) do with them.
class StageObject;
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
class Vec2f;
#endif

class soCaptureModule {
public:
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    virtual ~soCaptureModule() { }
#else
    virtual ~soCaptureModule();
#endif
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void setNodes(int, int, float) SO_INTERFACE_PURE;
    virtual void initInfo() SO_INTERFACE_PURE;                          // 0x18
    virtual bool isCapture() SO_INTERFACE_PURE;                         // 0x1C
    virtual int getCatchTaskId() SO_INTERFACE_PURE;                     // 0x20
    virtual bool capture(int taskId, int node, bool) SO_INTERFACE_PURE; // 0x24
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    virtual Vec2f getNodeOffset(bool global) SO_INTERFACE_PURE;
#else
    virtual void unk28() SO_INTERFACE_PURE;
#endif
    virtual float getCatchPosY() SO_INTERFACE_PURE;                     // 0x2C
    virtual void captureCut(bool, bool constrained) SO_INTERFACE_PURE;  // 0x30
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    virtual bool checkDamage(int status) SO_INTERFACE_PURE;
    virtual bool checkDamageThrown() SO_INTERFACE_PURE;
    virtual void thrown() SO_INTERFACE_PURE;
    virtual bool isThrown() SO_INTERFACE_PURE;
    virtual void updatePosThrown() SO_INTERFACE_PURE;
    virtual void updateLRThrown() SO_INTERFACE_PURE;
    virtual void thrownCut(bool constrained) SO_INTERFACE_PURE;
#else
    virtual void unk34() SO_INTERFACE_PURE;
    virtual void unk38() SO_INTERFACE_PURE;
    virtual void unk3C() SO_INTERFACE_PURE;                             // link event 0xB (the capture ends)
    virtual bool isThrowCut() SO_INTERFACE_PURE;                        // 0x40
    virtual void unk44() SO_INTERFACE_PURE;
    virtual void cutConstraint() SO_INTERFACE_PURE;                     // 0x48
    virtual void throwCut(bool constrained) SO_INTERFACE_PURE;          // 0x4C
#endif
    // The name is soCaptureModuleNull's (check__19soCaptureModuleNullFv); the parameters are soCaptureModuleImpl's.
    // HYPOTHESIS: the parameter meanings. Asks the capture observers whether the target may capture this object (the
    // reaction flag is set when one accepts); refused while captured, while catching unless catching is ignored, and
    // through ground.
    virtual bool check(StageObject* target, int, int) SO_INTERFACE_PURE;
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    virtual void setSendCutEvent(bool sendCutEvent) SO_INTERFACE_PURE;
#else
    virtual void unk54(int) SO_INTERFACE_PURE;                          // link event 0xA, (0) before the capture is cut
#endif
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    // BYTES: soCaptureModuleImpl's table (sora_melee data 0x7610) holds these right after unk54, before the presenter's
    // table, so the base declares them. Opt-in: soCaptureModuleNull declares other return types.
    virtual void setCatchNode(int node) SO_INTERFACE_PURE;
    virtual void setUpdatePos(bool updatePos) SO_INTERFACE_PURE;
    virtual bool isReaction() SO_INTERFACE_PURE;
    virtual int getMotionOffset() SO_INTERFACE_PURE;
    virtual void setIgnoreCatching(bool ignoreCatching) SO_INTERFACE_PURE;
    virtual bool isIgnoreCatching() SO_INTERFACE_PURE;
#endif
};

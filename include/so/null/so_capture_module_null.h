#pragma once

#include <mt/mt_vector.h>
#include <so/capture/so_capture_module.h>

class soCaptureModuleNull : public soCaptureModule {
public:
    soCaptureModuleNull() { }
    virtual ~soCaptureModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void setNodes(int, int, float) { }
    virtual void initInfo() { }
    virtual bool isCapture() { return false; }
    virtual int getCatchTaskId() { return -1; }
    virtual bool capture(int taskId, int node, bool) { return false; }
    virtual Vec2f getNodeOffset(bool global) { return Vec2f(0.0f, 0.0f); }
    virtual float getCatchPosY() { return 0.0f; }
    virtual void captureCut(bool, bool constrained) { }
    virtual bool checkDamage(int status) { return false; }
    virtual bool checkDamageThrown() { return false; }
    virtual void thrown() { }
    virtual bool isThrown() { return false; }
    virtual void updatePosThrown() { }
    virtual void updateLRThrown() { }
    virtual void thrownCut(bool) { }
    virtual bool check(StageObject* target, int, int) { return false; }
    virtual void setSendCutEvent(bool) { }
    virtual void setCatchNode(int) { }
    virtual void setUpdatePos(bool) { }
    virtual bool isReaction() { return false; }
    virtual int getMotionOffset() { return 0; }
    virtual void setIgnoreCatching(bool) { }
    virtual bool isIgnoreCatching() { return false; }
};

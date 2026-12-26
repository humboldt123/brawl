#pragma once

#include <so/posture/so_posture_module_simple.h>

class soPostureModuleNull : public soPostureModule {
public:
    soPostureModuleNull() : soPostureModule(true) { }
    virtual ~soPostureModuleNull() { }
    virtual void init(Vec3f* pos, float lr) { }
    virtual void initPos(Vec3f* pos) { }
    virtual Vec3f getPos() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setPos(Vec3f* pos) { }
    virtual Vec3f getPrevPos() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual Vec3f getPrevRoughPos() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setPrevRoughPos(Vec3f* roughPos) { }
    virtual float getLr() { return 1.0f; }
    virtual void setLr(float lr) { }
    virtual void reverseLr() { }
    virtual void initRot() { }
    virtual void initRot(u32 index) { }
    virtual Vec3f getRot(u32 index) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setRot(Vec3f* rot, u32 index) { }
    virtual void initRotYLr() { }
    virtual bool isRotYLrDifferentInnerLr() { return false; }
    virtual float getRotYLr() { return 1.0f; }
    virtual void updateRotYLr() { }
    virtual void reverseRotYLr() { }
    virtual float getBaseScale() { return 1.0f; }
    virtual float getScale() { return 1.0f; }
    virtual void setScale(float scale) { }
    virtual void initScale() { }
    virtual float getOwnerScale() { return 1.0f; }
    virtual void setOwnerScale(float ownerScale) { }
    virtual void begin() { }
    virtual void rewind() { }
    virtual void turnBack() { }
    virtual float interpolate(float t) { return t; }
    virtual bool setStickLR(float stickLR) { return false; }
    virtual void setSyncConstraintNode(int) { }
    virtual void fixConstraintNodePosture(int, void*) { }
    virtual void fixRot() { }
};

#pragma once

#include <nw4r/math/math_constant.h>

#include <so/ground/so_ground_tracer_impl.h>

inline soGroundTracer::~soGroundTracer() { }

class soGroundTracerNull : public soGroundTracer {
public:
    soGroundTracerNull() : soGroundTracer(true) { }
    virtual ~soGroundTracerNull() { }
    virtual bool isTraced() { return false; }
    virtual bool canStart(u32, u8, soGroundModule* groundModule, u32 index, float) { return false; }
    virtual bool start(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, u8, float, float, float) { return false; }
    virtual Vec2f getTraceTargetVec(soGroundModule* groundModule, u32 index, float) { return Vec2f(0.0f, 0.0f); }
    virtual Vec2f getTraceTargetPosturePos(soGroundModule* groundModule, u32 index, float) { return Vec2f(0.0f, 0.0f); }
    virtual bool isArrived(soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float) { return false; }
    virtual bool canIntercept(u32, u8, soGroundModule* groundModule, u32 index, float) { return false; }
    virtual bool renew(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float, float) { return false; }
    virtual void end() { }
    virtual void update(bool, soGroundModule* groundModule, u32 index) { }
    virtual Vec2f getGroundMovementSpeed() { return Vec2f(0.0f, 0.0f); }
    virtual float getDistanceFromCurrentLine(soGroundModule* groundModule, u32 index, bool) { return NW4R_MATH_FLT_MAX; }
    virtual Vec2f getVecFromCurrentLine(soGroundModule* groundModule, u32 index) { return Vec2f(0.0f, 0.0f); }
    virtual bool isSameNormalTraceLineCurrentAndNext(soGroundModule* groundModule, u32) { return false; }
    virtual bool isOpenTraceLineCurrentAndNext(soGroundModule* groundModule, u32) { return true; }
    virtual bool isTouchCurrentLine(soGroundModule* groundModule, u32 index) { return false; }
};

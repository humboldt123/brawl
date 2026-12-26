#pragma once

#include <so/camera/so_camera_module_simple.h>

class soCameraModuleNull : public soCameraModule {
public:
    soCameraModuleNull() { }
    virtual ~soCameraModuleNull() { }
    virtual u32 getSubjectsSize() { return 0; }
    virtual void setup() { }
    virtual void setup(soSet<soCameraRange>* cameraRangeSet) { }
    virtual void setTrainingRangeData(soCameraRange*, u32 index) { }
    virtual void setZoomParam(soCameraZoom*, u32 index) { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void resetAll() { }
    virtual void update() { }
    virtual void updateForce(u32 index, Vec3f*, Vec3f*) { }
    virtual void setWhole(bool) { }
    virtual void setEnableCamera(bool, int index) { }
    virtual void setEnableUpdatePos(bool, int index) { }
    virtual void setEnableInterpolatePos(bool, int index) { }
    virtual soCameraRange* getCameraRangeData(u32 index) { return NULL; }
    virtual void resetCameraRange(u32 index) { }
    virtual void addCameraRangeOffset(Vec3f* offset, u32 index) { }
    virtual void addCameraRangeRect(Rect2D* rect, u32 index) { }
    virtual void addCameraRangeZoom(float zoom, u32 index) { }
    virtual void unRegistCamera(u32 index) { }
    virtual void zoomIn(int, u32 index, Vec2f, float) { }
    virtual void zoomOut() { }
    virtual void setQuake(bool) { }
    virtual void reqQuake(QuakeKind, soModuleAccesser*) { }
    virtual void reqQuake(QuakeKind, Vec3f* pos) { }
    virtual void stopQuake(QuakeKind) { }
    virtual soCameraModule::QuakeKind getQuakeKind() { return Quake_None; }
    virtual Vec3f getMainCameraTargetPos() { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setPri(u8 pri, int index) { }
    virtual u8 getPri(u32 index) { return 0; }
    virtual void setAdvPri(u8 pri, int index) { }
    virtual u8 getAdvPri(u32 index) { return 0; }
    virtual void setDemoDistScaleMul(float, u32 index) { }
    virtual bool isClipIn(bool) { return true; }
    virtual bool isClipInAll(bool) { return true; }
    virtual u8 getClipOutStatus(bool) { return 0xff; }
    virtual soCameraClipSphere* getClipSphere(u32 index) { return NULL; }
    virtual bool isLocked() { return true; }
    virtual void setPlayerNo(u8 playerNo, int index) { }
    virtual u8 getPlayerNo(u32 index) { return 0; }
    virtual void setDamage(short damage, u32 index) { }
    virtual void setDamageFly(u32 index) { }
    virtual void exitDamageFly(u32 index) { }
    virtual void setRun(u32 index) { }
    virtual void exitRun(u32 index) { }
    virtual void getSubjectRange(Rect2D* outRange, u32 index) { }
    virtual Vec3f getSubjectPos(u32 index) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual float getSubjectOffsetY(u32 index) const { return 0.0f; }
    virtual soCameraSubject* getSubject(u32 index) { return NULL; }
    virtual void renderDebug() { }
    virtual void getCameraRangeGlobalRect(Rect2D* outRange, u32 index) { }
    virtual void setCameraRangeGlobalRect(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) { }
    virtual void setOffsetGlobalRectCenter(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) { }
};

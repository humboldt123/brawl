#pragma once

// Local BrawlHeaders shadow: add the constructor, the state bits at +0x14 and the inline overrides of
// soCameraModuleSimple (sora_melee so_camera_module_simple.o); addCameraZoom is addCameraRangeZoom in the map.

#include <StaticAssert.h>
#include <types.h>
#include <so/camera/so_camera_subject.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_array.h>

class soModuleAccesser;
class soEventObserverRegistrationDesc;

class soCameraModule {
public:
    enum QuakeKind {
        Quake_None = -1,
        Quake_S = 0,
        Quake_Small = 0,
        Quake_L = 1,
        Quake_Large = 1,
        Quake_XL = 2,
        Quake_More_Large = 2,
        Quake_M = 3,
        Quake_Middle = 3,
        Quake_S_Half = 4,
        Quake_Small_Hf = 4,
    };

    virtual ~soCameraModule() { }
    virtual u32 getSubjectsSize() = 0;
    virtual void setup() = 0;
    virtual void setup(soSet<soCameraRange>* cameraRangeSet) = 0;
    virtual void setTrainingRangeData(soCameraRange*, u32 index) = 0;
    virtual void setZoomParam(soCameraZoom*, u32 index) = 0;
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void resetAll() = 0;
    virtual void update() = 0;
    virtual void updateForce(u32 index, Vec3f*, Vec3f*) = 0;
    virtual void setWhole(bool) = 0;
    virtual void setEnableCamera(bool, int index) = 0;
    virtual void setEnableUpdatePos(bool, int index) = 0;
    virtual void setEnableInterpolatePos(bool, int index) = 0;
    virtual soCameraRange* getCameraRangeData(u32 index) = 0;
    virtual void resetCameraRange(u32 index) = 0;
    virtual void addCameraRangeOffset(Vec3f* offset, u32 index) = 0;
    virtual void addCameraRangeRect(Rect2D* rect, u32 index) = 0;
    virtual void addCameraRangeZoom(float zoom, u32 index) = 0;
    virtual void unRegistCamera(u32 index) = 0;
    virtual void zoomIn(int, u32 index, Vec2f, float) = 0;
    virtual void zoomOut() = 0;
    virtual void renderDebug() = 0;
    virtual void setQuake(bool) = 0;
    virtual void reqQuake(QuakeKind, soModuleAccesser*) = 0;
    virtual void reqQuake(QuakeKind, Vec3f* pos) = 0;
    virtual void stopQuake(QuakeKind) = 0;
    virtual QuakeKind getQuakeKind() = 0;
    virtual Vec3f getMainCameraTargetPos() = 0;
    virtual void setPri(u8 pri, int index) = 0;
    virtual u8 getPri(u32 index) = 0;
    virtual void setAdvPri(u8 pri, int index) = 0;
    virtual u8 getAdvPri(u32 index) = 0;
    virtual void setPlayerNo(u8 playerNo, int index) = 0;
    virtual u8 getPlayerNo(u32 index) = 0;
    virtual void setDemoDistScaleMul(float, u32 index) = 0;
#ifdef FT_FIGHTER_FIELDS
    virtual void setDamage(unsigned short damage, u32 index) = 0;
#else
    virtual void setDamage(short damage, u32 index) = 0;
#endif
    virtual void setDamageFly(u32 index) = 0;
    virtual void exitDamageFly(u32 index) = 0;
    virtual void setRun(u32 index) = 0;
    virtual void exitRun(u32 index) = 0;
    virtual bool isLocked() = 0;
    virtual bool isClipIn(bool) = 0;
    virtual bool isClipInAll(bool) = 0;
#ifdef SO_NULL_UNIT
    virtual u8 getClipOutStatus(bool) = 0;
#else
    virtual s8 getClipOutStatus(bool) = 0;
#endif
    virtual soCameraClipSphere* getClipSphere(u32 index) = 0;
    virtual void getSubjectRange(Rect2D* outRange, u32 index) = 0;
    virtual Vec3f getSubjectPos(u32 index) = 0;
    virtual float getSubjectOffsetY(u32 index) const = 0;
    virtual soCameraSubject* getSubject(u32 index) = 0;
    virtual void getCameraRangeGlobalRect(Rect2D* outRange, u32 index) = 0;
    virtual void setCameraRangeGlobalRect(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) = 0;
    virtual void setOffsetGlobalRectCenter(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) = 0;
};

class soCameraModuleSimple : public soCameraModule, public soAnimCmdEventObserver {
protected:
    soModuleAccesser* m_moduleAccesser;
    // HYPOTHESIS: setWhole stores the top bit, setQuake the third; reqQuake/stopQuake(Quake_M) toggle the second.
    u8 m_isWhole : 1;
    u8 m_isQuakeMiddle : 1;
    u8 m_isQuake : 1;
    u8 unk14_rest : 5;
    char _0x15[3];

public:
    // The array and set arguments are unused here; the soCameraModuleImpl constructor forwards its own.
    soCameraModuleSimple(soModuleAccesser* moduleAccesser, soArray<soCameraSubject>* subjects, soSet<soCameraRange>* rangeSet,
                         soSet<soCameraClipSphere>* clipSet, soEventObserverRegistrationDesc* regDesc);
    virtual ~soCameraModuleSimple();
    virtual void activate();
    virtual void deactivate();
    virtual void update();
    virtual void setWhole(bool);
    virtual void setEnableCamera(bool, int index);
    virtual void reqQuake(QuakeKind, soModuleAccesser*);
    virtual void reqQuake(QuakeKind, Vec3f* pos);
    virtual void stopQuake(QuakeKind);
    virtual QuakeKind getQuakeKind();
    virtual Vec3f getMainCameraTargetPos();

    virtual void setQuake(bool quake) { m_isQuake = quake; }

    virtual u32 getSubjectsSize() { return 0; }
    // The native inline overrides are emitted in the reverse of this order (setup() before setup(cameraRangeSet)).
#ifdef SO_CAMERA_SIMPLE_NATIVE
    virtual void setup() { }
    virtual void setup(soSet<soCameraRange>* cameraRangeSet) { }
#else
    virtual void setup(soSet<soCameraRange>* cameraRangeSet) { }
    virtual void setup() { }
#endif
    virtual void setTrainingRangeData(soCameraRange*, u32 index) { }
    virtual void setZoomParam(soCameraZoom*, u32 index) { }
    virtual void updateForce(u32 index, Vec3f*, Vec3f*) { }
    virtual void setEnableUpdatePos(bool, int index) { }
    virtual void setEnableInterpolatePos(bool, int index) { }
    virtual soCameraRange* getCameraRangeData(u32 index) { return 0; }
    virtual void resetAll() { }
    virtual void resetCameraRange(u32 index) { }
    virtual void addCameraRangeOffset(Vec3f* offset, u32 index) { }
    virtual void addCameraRangeRect(Rect2D* rect, u32 index) { }
    virtual void addCameraRangeZoom(float zoom, u32 index) { }
    virtual void unRegistCamera(u32 index) { }
    virtual void zoomIn(int, u32 index, Vec2f, float) { }
    virtual void zoomOut() { }
    virtual void getSubjectRange(Rect2D* outRange, u32 index) { }
    virtual Vec3f getSubjectPos(u32 index) { return Vec3f(0.0f, 0.0f, 0.0f); }
    virtual void setPri(u8 pri, int index) { }
    virtual u8 getPri(u32 index) { return 0; }
    virtual void setAdvPri(u8 pri, int index) { }
    virtual u8 getAdvPri(u32 index) { return 0; }
    virtual void setPlayerNo(u8 playerNo, int index) { }
    virtual u8 getPlayerNo(u32 index) { return 0; }
#ifdef FT_FIGHTER_FIELDS
    virtual void setDamage(unsigned short damage, u32 index) { }
#else
    virtual void setDamage(short damage, u32 index) { }
#endif
    virtual void setDamageFly(u32 index) { }
    virtual void exitDamageFly(u32 index) { }
    virtual void setRun(u32 index) { }
    virtual void exitRun(u32 index) { }
    virtual void setDemoDistScaleMul(float, u32 index) { }
    virtual bool isClipIn(bool) { return false; }
    virtual bool isClipInAll(bool) { return false; }
#ifdef SO_NULL_UNIT
    virtual u8 getClipOutStatus(bool) { return 0; }
#else
    virtual s8 getClipOutStatus(bool) { return 0; }
#endif
    virtual soCameraClipSphere* getClipSphere(u32 index) { return 0; }
    virtual bool isLocked() { return false; }
    virtual float getSubjectOffsetY(u32 index) const { return 0.0f; }
    virtual soCameraSubject* getSubject(u32 index) { return 0; }
    virtual void renderDebug() { }
    virtual void getCameraRangeGlobalRect(Rect2D* outRange, u32 index) { }
    virtual void setCameraRangeGlobalRect(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) { }
    virtual void setOffsetGlobalRectCenter(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) { }

    // The native vtable has isObserv before notifyEventAnimCmd.
    virtual bool isObserv(char unk1) { return unk1 == 0x1a; }
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
};
static_assert(sizeof(soCameraModuleSimple) == 0x18, "Class is wrong size!");

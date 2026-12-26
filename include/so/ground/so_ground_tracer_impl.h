// Local shadow of BrawlHeaders/so/ground/so_ground_tracer_impl.h: getDistanceFromCurrentLine returns a float
// (soGroundModuleImpl::getTraceDistanceFromLine forwards it without touching the return registers).
#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_null.h>
#include <types.h>

class soGroundModule;
class grCollisionLineWork;

// SO_GROUND_TRACER_NATIVE (opt-in, the owning unit): the slots of the original interface vtable are 0.
#ifdef SO_GROUND_TRACER_NATIVE
#define SO_GROUND_TRACER_PURE = 0
#else
#define SO_GROUND_TRACER_PURE
#endif

class soGroundTracer : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soGroundTracer(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soGroundTracer();
    virtual bool isTraced() SO_GROUND_TRACER_PURE;
    virtual bool canStart(u32, u8, soGroundModule* groundModule, u32 index, float) SO_GROUND_TRACER_PURE;
#ifdef SO_GROUND_MODULE_IMPL_CTOR
    // BYTES: soGroundModuleImpl::startTrace and renewTrace hand their bool parameters on unconverted.
    virtual bool start(u32, bool, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, bool, float, float, float) SO_GROUND_TRACER_PURE;
#else
    virtual bool start(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, u8, float, float, float) SO_GROUND_TRACER_PURE;
#endif
    virtual Vec2f getTraceTargetVec(soGroundModule* groundModule, u32 index, float) SO_GROUND_TRACER_PURE;
    virtual Vec2f getTraceTargetPosturePos(soGroundModule* groundModule, u32 index, float) SO_GROUND_TRACER_PURE;
    virtual bool isArrived(soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float) SO_GROUND_TRACER_PURE;
    virtual bool canIntercept(u32, u8, soGroundModule* groundModule, u32 index, float) SO_GROUND_TRACER_PURE;
#ifdef SO_GROUND_MODULE_IMPL_CTOR
    virtual bool renew(u32, bool, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float, float) SO_GROUND_TRACER_PURE;
#else
    virtual bool renew(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float, float) SO_GROUND_TRACER_PURE;
#endif
    virtual void end() SO_GROUND_TRACER_PURE;
    virtual void update(bool, soGroundModule* groundModule, u32 index) SO_GROUND_TRACER_PURE;
    virtual Vec2f getGroundMovementSpeed() SO_GROUND_TRACER_PURE;
    virtual float getDistanceFromCurrentLine(soGroundModule* groundModule, u32 index, bool) SO_GROUND_TRACER_PURE;
    virtual Vec2f getVecFromCurrentLine(soGroundModule* groundModule, u32 index) SO_GROUND_TRACER_PURE;
    virtual bool isSameNormalTraceLineCurrentAndNext(soGroundModule* groundModule, u32) SO_GROUND_TRACER_PURE;
    virtual bool isOpenTraceLineCurrentAndNext(soGroundModule* groundModule, u32) SO_GROUND_TRACER_PURE;
    virtual bool isTouchCurrentLine(soGroundModule* groundModule, u32 index) SO_GROUND_TRACER_PURE;
};

class soGroundTracerImpl : public soGroundTracer {
#ifdef SO_GROUND_TRACER_NATIVE
    // BYTES: opt-in for the owning unit: its constructor clears the byte after m_isTraced and default-constructs the ids.
    // HYPOTHESIS: a line id packs the collision's index and the line's index; 0xFFFF is "no line".
    struct TraceLineId {
        u32 m_value;
        TraceLineId() { m_value = 0xFFFF; }
        TraceLineId& operator=(u32 value) { m_value = value; return *this; }
        operator u32&() { return m_value; }
    };
    TraceLineId m_currentLine;
    TraceLineId m_nextLine;
    TraceLineId m_previousLine;
    Vec2f m_position;
    Vec2f m_groundMovementSpeed;
    bool m_isTraced;
    bool unk25;
    char _pad[2];

    // HYPOTHESIS: name; the constructor and end() share these stores.
    void init() {
        m_currentLine = 0xFFFF;
        m_nextLine = 0xFFFF;
        m_previousLine = 0xFFFF;
        Vec2f position(0.0f, 0.0f);
        m_position = position;
        Vec2f speed(0.0f, 0.0f);
        m_groundMovementSpeed = speed;
        m_isTraced = false;
        unk25 = false;
    }
#else
    union {
        char _4[12];
        struct {
            u32 unk8;
            u32 unkC;
            u32 unk10;
        };
    };
    Vec2f m_20;
    Vec2f m_groundMovementSpeed;
    bool m_isTraced;
    char _pad[3];
#endif

public:
    // Out of line in sora_melee (.text 0x311F8; the enemy ground module calls it).
    soGroundTracerImpl();
    // HYPOTHESIS: parameter qualifiers inferred from the callers.
    u32 getStartLineWorkId(u32*, grCollisionLineWork*, u32, u8, soGroundModule*, u32, float);
    // The callers pass the traced point and the distance to keep from the line.
    Vec2f getTraceTargetNormal(const Vec2f*, float);
    virtual ~soGroundTracerImpl();
    virtual bool isTraced();
    virtual bool canStart(u32, u8, soGroundModule* groundModule, u32 index, float);
    virtual bool start(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, u8, float, float, float);
    virtual Vec2f getTraceTargetVec(soGroundModule* groundModule, u32 index, float);
    virtual Vec2f getTraceTargetPosturePos(soGroundModule* groundModule, u32 index, float);
    virtual bool isArrived(soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float);
    virtual bool canIntercept(u32, u8, soGroundModule* groundModule, u32 index, float);
    virtual bool renew(u32, u8, soPostureModule* postureModule, soGroundModule* groundModule, u32 index, float, float);
    virtual void end();
    virtual void update(bool, soGroundModule* groundModule, u32 index);
    virtual Vec2f getGroundMovementSpeed();
    virtual float getDistanceFromCurrentLine(soGroundModule* groundModule, u32 index, bool);
    virtual Vec2f getVecFromCurrentLine(soGroundModule* groundModule, u32 index);
    virtual bool isSameNormalTraceLineCurrentAndNext(soGroundModule* groundModule, u32);
    virtual bool isOpenTraceLineCurrentAndNext(soGroundModule* groundModule, u32);
    virtual bool isTouchCurrentLine(soGroundModule* groundModule, u32 index);
};
static_assert(sizeof(soGroundTracerImpl) == 40, "Class is wrong size!");

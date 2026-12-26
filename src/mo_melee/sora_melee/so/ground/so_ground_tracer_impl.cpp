#define SO_GROUND_ATTACH_WORD_MASK
#define SO_GROUND_TRACER_NATIVE
#include <gf/gf_task_scheduler.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_linework.h>
#include <math.h>
#include <mt/mt_coll2d.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/ground/so_ground_tracer_impl.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/ut/ut_algorithm.h>

// HYPOTHESIS: a line id packs the collision's index and the line's index; 0xffff is "no line".
struct LineId {
    union {
        u32 value;
        struct {
            u16 a;
            u16 b;
        };
    };

    LineId() { value = 0xffff; }
    LineId(const u32& v) : value(v) {}
    bool operator==(LineId other) const { return value == other.value; }
};

// HYPOTHESIS: the original inlines this test in getTraceTargetNormal and in the member of the same name.
static inline bool isSameNormalTraceLineCurrentAndNext(grCollisionLineWork& current, grCollisionLineWork& next) {
    bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
    int enabled;
    if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    if (!enabled) {
        return false;
    }
    valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
    if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    if (!enabled) {
        return false;
    }
    Vec2f currentNormal = current.getNormalVec();
    Vec2f nextNormal = next.getNormalVec();
    currentNormal.normalize();
    nextNormal.normalize();
    return (currentNormal - nextNormal).lengthSq() <= 0.00001f;
}

// HYPOTHESIS: the original inlines this test in getTraceTargetNormal and in the member of the same name.
static inline bool isOpenTraceLineCurrentAndNext(grCollisionLineWork& current, grCollisionLineWork& next, Vec2f& pos) {
    bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
    int enabled;
    if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    if (!enabled) {
        return false;
    }
    valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
    if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    if (!enabled) {
        return true;
    }
    Vec2f farPos = current.getFarSegmetPos(pos);
    Vec2f direction = pos - farPos;
    Vec2f normal = next.getNormalVec();
    direction.normalize();
    normal.normalize();
    return direction.m_x * normal.m_x + direction.m_y * normal.m_y >= 0.0f;
}

// MATCH-ONLY: the unit expands the empty interface destructor in place.
inline soGroundTracer::~soGroundTracer() { }

soGroundTracerImpl::soGroundTracerImpl() : m_position(0.0f, 0.0f), m_groundMovementSpeed(0.0f, 0.0f), m_isTraced(false) {
    init();
}

soGroundTracerImpl::~soGroundTracerImpl() { }

// The offset that keeps a point at the given distance from the current line; at an inner corner both lines count.
// HYPOTHESIS: the callers pass the traced point, which the function never reads.
Vec2f soGroundTracerImpl::getTraceTargetNormal(const Vec2f* pos, float distance) {
    if (distance <= 0.0f) {
        return Vec2f(0.0f, 0.0f);
    }

    grCollisionLineWork current;
    bool ok;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &current)) {
            ok = false;
        } else {
            bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
            int enabled;
            if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return Vec2f(0.0f, 0.0f);
    }

    bool hasNext = true;
    grCollisionLineWork next;
    if (m_nextLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_nextLine);
        if (!grCollision::getLineWork(&id.value, &next)) {
            ok = false;
        } else {
            bool valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
            int enabled;
            if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        hasNext = false;
    }

    Vec2f normal(0.0f, 0.0f);
    Vec2f nextNormal(0.0f, 0.0f);
    if (hasNext == true) {
        normal = current.getNormalVec();
        nextNormal = next.getNormalVec();
    } else {
        normal = current.getNormalVec();
    }
    normal.normalize();
    nextNormal.normalize();

    bool isSameNormal = false;
    bool isOpen = false;
    if (hasNext == true) {
        isSameNormal = ::isSameNormalTraceLineCurrentAndNext(current, next);
        isOpen = ::isOpenTraceLineCurrentAndNext(current, next, m_position);
    }

    Vec2f offset(0.0f, 0.0f);
    if (hasNext == true && !isSameNormal) {
        offset = normal + nextNormal;
        offset.normalize();
        if (!isOpen) {
            Vec2f farPos = current.getFarSegmetPos(m_position);
            Vec2f direction = farPos - m_position;
            distance = distance / (float)sin(offset.angle(&direction));
        }
    } else {
        offset = normal;
        offset.normalize();
    }
    offset *= distance;
    return offset;
}

// The point the trace aims at: the traced position moved off the line by the given distance.
inline Vec2f calcCenter(soGroundTracerImpl* self, const Vec2f& position, Vec2f pos, float t) {
    Vec2f off;
    Vec2f::copy(off, self->getTraceTargetNormal(&pos, t));
    Vec2f r;
    Vec2f::copy(r, position + off);
    return r;
}

// HYPOTHESIS: Vec2f::distance with the difference written by sub (mt_vector.h keeps that body for the Enemy unit);
// this unit inlines it.
static inline float distance(const Vec2f& from, const Vec2f& to) {
    Vec2f disp;
    disp.m_x = from.m_x - to.m_x;
    disp.m_y = from.m_y - to.m_y;
    return disp.length();
}

u32 soGroundTracerImpl::getStartLineWorkId(u32* outLineId, grCollisionLineWork* outWork, u32 touchMask, u8 arg3, soGroundModule* groundModule, u32 index, float distance) {
    Vec2f center = groundModule->getCenterPos(index);
    Vec3f start(center.m_x, center.m_y, 0.0f);
    Vec3f hitPos, hitNormal;
    u32 masks[4] = { 1, 4, 2, 8 };
    Vec3f directions[4] = {
        Vec3f(0.0f, distance, 0.0f),
        Vec3f(distance, 0.0f, 0.0f),
        Vec3f(-1.0f * distance, 0.0f, 0.0f),
        Vec3f(0.0f, -1.0f * distance, 0.0f),
    };
    int touchLineId = 0xffff;
    LineId lineId;
    float nearest = 3.4028235e+38f;
    int i;
    int selected = -1;
    for (i = 0; i < 4; i++) {
        bool hit = false;
        if (touchMask == 0 || touchMask == masks[i]) {
            hit = groundModule->rayCheck(&start, &directions[i], &touchLineId, &hitPos, &hitNormal, arg3);
        }
        if (hit) {
            float length = ::distance(Vec2f(start), Vec2f(hitPos));
            if (nearest > length) {
                nearest = length;
                lineId.value = touchLineId;
                selected = i;
            }
        }
    }
    if (selected < 0) {
        return 0;
    }

    *outLineId = lineId.value;
    touchMask = masks[selected];
    bool ok;
    if (lineId.value == 0xffff) {
        ok = false;
    } else {
        LineId id(lineId);
        if (!grCollision::getLineWork(&id.value, outWork)) {
            ok = false;
        } else {
            bool valid = outWork->m_collisionLine && outWork->m_collisionJoint && outWork->m_collision;
            int enabled;
            if (valid && outWork->m_collisionJoint->m_0x54_4 && outWork->m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    return !ok ? 0 : touchMask;
}

// TODO: clean up, give variables real names
namespace jj_31C88 {
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(void*, void*);

struct A { u8 pad[0x10]; };
struct B {
    u8 pad[0x54];
    u8 flags;
};
struct C {
    u8 pad[0x2C];
    u8 flags;
};

struct Bits {
    u8 hi : 1;
    u8 rest : 7;
};

struct Local {
    A* a;
    B* b;
    C* c;
    u8 byte;
    Bits bits;
};

struct Vec4 {
    float x, y, z, w;
};

struct Id {
    u32 v;
};

struct Self {
    u8 pad[8];
    Id i0;
    Id i1;
    Id i2;
    float f[4];
    u8 b24;
    u8 b25;
};

extern "C" u8 isTraced__18soGroundTracerImplFv(Self* self) {
    int valid = 0;
    Local l;
    l.a = 0;
    l.b = 0;
    l.c = 0;
    l.byte = 0;
    l.bits.hi = 0;

    int ok;
    if (self->i0.v == 0xFFFF) {
        ok = 0;
    } else {
        Id id;
        id = self->i0;
        if (getLineWork__11grCollisionFPUlP19grCollisionLineWork(&id, &l.a) == 0) {
            ok = 0;
        } else {
            if (l.a && l.b && l.c)
                valid = 1;
            int enabled;
            if (valid && ((l.b->flags >> 4) & 1) && ((l.c->flags >> 7) & 1))
                enabled = 1;
            else
                enabled = 0;
            ok = enabled != 0;
        }
    }

    if (!ok) {
        Vec4 v;
        Id none;
        none.v = 0xFFFF;
        self->i0 = none;
        self->i1 = none;
        self->i2 = none;
        self->b24 = 0;
        v.x = 0.0f;
        v.y = 0.0f;
        self->f[0] = v.x;
        self->f[1] = v.y;
        v.z = 0.0f;
        v.w = 0.0f;
        self->f[2] = v.z;
        self->f[3] = v.w;
        self->b25 = 0;
    }
    return self->b24;
}
}

bool soGroundTracerImpl::canStart(u32 arg0, u8 arg1, soGroundModule* groundModule, u32 index, float arg4) {
    grCollisionLineWork work;
    m_currentLine = 0xffff;
    m_previousLine = 0xffff;
    return getStartLineWorkId(&m_currentLine.m_value, &work, arg0, arg1, groundModule, index, arg4);
}

#pragma push
// TODO: clean up, give variables real names
namespace jj_31E40 {
#pragma fp_contract off

struct LineId {
    union {
        u32 value;
        struct {
            u16 a;
            u16 b;
        };
    };

    LineId() { value = 0xffff; }
    LineId(const u32& v) : value(v) {}
};

class TraceState : public soNullable {
public:
    virtual void __dt__18soGroundTracerImplFv();
    virtual bool isTraced();
    virtual void canStart__18soGroundTracerImplFUlUcP14soGroundModuleUlf();
    virtual void start();

    u32 current;
    u32 next;
    u32 other;
    Vec2f target;
    Vec2f movement;
    u8 traced;
    u8 mode;
};

struct GroundData {
    u8 pad[0x54];
    u8 flags;
};

struct Entry {
    grCollisionLine* line;
    GroundData* ground;
    grCollision* collision;
    u8 byte;
    u8 high : 1;
    u8 rest : 7;

    Entry() : line(0), ground(0), collision(0), byte(0), high(0) {}

    bool valid() const {
        return line && ground && collision;
    }

    int enabled() const {
        bool v = valid();
        int result;
        if (v && ((ground->flags >> 4) & 1) &&
            ((*(u8*)((char*)collision + 0x2c) >> 7) & 1))
            result = 1;
        else
            result = 0;
        return result;
    }
};

extern "C" {
u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(LineId*, Entry*);
s32 getStartLineWorkId__18soGroundTracerImplFPUlP19grCollisionLineWorkUlUcP14soGroundModuleUlf(TraceState*, u32*, Entry*, u32, u32, soGroundModule*, u32, float);
u32 getNextLineWork__19grCollisionLineWorkCFRC5Vec2fP19grCollisionLineWork(Entry*, Vec2f*, Entry*);
u16 getLineIndex__11grCollisionFP15grCollisionLine(grCollision*, grCollisionLine*);
void calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(LineId*, const Vec2f*, Vec2f*);
}

#pragma inline all
inline bool loadTraceCurrent(TraceState* self, Entry* entry) {
    if (self->current == 0xffff) return false;
    LineId id(self->current);
    if (!getLineWork__11grCollisionFPUlP19grCollisionLineWork(&id, entry)) return false;
    return entry->enabled() != 0;
}
inline u32 makeTraceId(Entry* context) {
    LineId id;
    id.a = context->collision->m_index;
    id.b = getLineIndex__11grCollisionFP15grCollisionLine(context->collision, context->line);
    return id.value;
}
inline float traceLenSq(const Vec2f& v) {
    return v.m_x*v.m_x+v.m_y*v.m_y;
}
inline float traceSqrt(float sq) {
    return ((float)(double)nw4r::math::FAbs(sq)<=1.1754944e-38f) ? 0.0f : sq*rsqrtf(sq);
}
inline float traceLen(const Vec2f& v) {
    return traceSqrt(traceLenSq(v));
}
inline bool traceWithin(const Vec2f& v, float size) {
    return traceLen(v)<=size;
}
inline Vec2f traceCenter(TraceState* self, Vec2f pos, float t) {
    Vec2f off;
    Vec2f::copy(off,((soGroundTracerImpl*)self)->getTraceTargetNormal(&pos,t));
    Vec2f r;
    Vec2f::copy(r,self->target+off);
    return r;
}
inline float traceSize(soGroundModule* ground) {
    clRhombus2D a,b;
    ground->getRhombus(&a,&b,0);
    Vec2f d;
    Vec2f::copy(d,b.m_downPos-a.m_downPos);
    return traceLen(d);
}
inline bool traceNear(TraceState* self, soPostureModule* posture, soGroundModule* ground, u32 index, float t) {
    Vec3f p=posture->getPos();
    Vec2f initial(p.m_x,p.m_y);
    Vec2f adjusted;
    if(self->mode) adjusted=initial;
    else {
        Vec2f movement;
        Vec2f::copy(movement,ground->getDownPos(index)-ground->getCenterPos(index));
        adjusted=initial-movement;
    }
    Vec2f center;
    Vec2f::copy(center,traceCenter(self,ground->getCenterPos(index),t));
    return traceWithin(adjusted-center,traceSize(ground));
}
extern "C" int start__18soGroundTracerImplFUlUcP15soPostureModuleP14soGroundModuleUlUcfff(
    TraceState* self,
    u32 a,
    u32 b,
    soPostureModule* posture,
    soGroundModule* ground,
    u32 index,
    u8 mode,
    float f1,
    float f2,
    float f3
) {

    if (self->isTraced() == 1)
        return 0;

    self->mode = mode;

    Entry entry;
    if (!loadTraceCurrent(self, &entry)) {
        self->current = 0xffff;
        self->other = 0xffff;
        if (!getStartLineWorkId__18soGroundTracerImplFPUlP19grCollisionLineWorkUlUcP14soGroundModuleUlf(self, &self->current, &entry, a, b, ground, index, f2))
            return 0;
    }

    self->next = 0xffff;
    u32 open = 0;
    Entry next;
    Entry cur = entry;
    clSegment2D seg;
    cur.collision->getSegment(&seg, cur.line);

    Vec2f pos(0.0f, 0.0f);
    if (1.0f == f3)
        pos = seg.m_p1Pos;
    else
        pos = seg.m_p0Pos;

    if (getNextLineWork__19grCollisionLineWorkCFRC5Vec2fP19grCollisionLineWork(&cur, &pos, &next) != 1)
        goto collision_failed;

    int var_r3_2 = 0;
    int var_r5 = 0;
    int enabled = 0;

    if (next.line != 0 && next.ground != 0)
        var_r5 = 1;
    if (var_r5 != 0 && next.collision != 0)
        var_r3_2 = 1;
    if (var_r3_2 != 0 && ((next.ground->flags >> 4) & 1) &&
        ((*(u8*)((char*)next.collision + 0x2c) >> 7) & 1))
        enabled = 1;
    else
        enabled = 0;

    if (enabled)
        goto collision_make_id;
    open = 1;
    goto collision_done;

collision_failed:
    open = 1;
    goto collision_done;

collision_make_id:
    self->next = makeTraceId(&next);

collision_done:
    self->target = pos;
    calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(&LineId(self->current), &ground->getCenterPos(index), &self->movement);
    self->traced = 1;

    if (open == 1) {
        if (traceNear(self, posture, ground, index, f1) == true)
            return 1;
    }

    return 0;
}
}
#pragma pop

Vec2f soGroundTracerImpl::getTraceTargetVec(soGroundModule* groundModule, u32 index, float distance) {
    if (!isTraced()) {
        return Vec2f(0.0f, 0.0f);
    }
    Vec2f center = groundModule->getCenterPos(index);
    Vec2f target = calcCenter(this, m_position, center, distance);
    Vec2f disp = target - center;
    return disp;
}

#pragma push
// TODO: clean up, give variables real names
namespace jj_325B8 {
#pragma fp_contract off
#pragma inline all
#define V10(p) virtual void v##p##0(); virtual void v##p##1(); virtual void v##p##2(); virtual void v##p##3(); virtual void v##p##4(); virtual void v##p##5(); virtual void v##p##6(); virtual void v##p##7(); virtual void v##p##8(); virtual void v##p##9();
namespace matching {
struct GroundBase { u32 unk0, unk4; };
class Ground : public GroundBase {
public:
V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7)
virtual void v80(); virtual void v81(); virtual void v82();
virtual Vec2f getPosA(int);
virtual void v84(); virtual void v85();
virtual Vec2f getPosB(int);
virtual void v87(); virtual void v88(); virtual void v89();
V10(9)
virtual void v100();
virtual void getRhombus(clRhombus2D*,clRhombus2D*,int);
};
struct Id { u32 v; };
class soNullable {
public:
virtual void isNull();
virtual void __dt__18soGroundTracerImplFv();
virtual int isTraced();
virtual void canStart__18soGroundTracerImplFUlUcP14soGroundModuleUlf();
virtual void start();
virtual void getTraceTargetVec();
virtual Vec2f getTraceTargetPosturePos();
virtual void isArrived();
virtual void canIntercept();
virtual void renew();
virtual void end();
virtual void update();
virtual void getGroundMovementSpeed__18soGroundTracerImplFv();
virtual float getDistanceFromCurrentLine(Ground*,int,int);
u32 unk4;
Id id;
u8 padC[8];
Vec2f position;
u8 pad1C[9],flag;
};
}
using namespace matching;
inline Vec2f calcCenter(soNullable* self, Vec2f pos, float t) {
Vec2f off;
Vec2f::copy(off,((soGroundTracerImpl*)self)->getTraceTargetNormal(&pos,t));
Vec2f r;
Vec2f::copy(r,self->position+off);
return r;
}
extern "C" Vec2f getTraceTargetPosturePos__18soGroundTracerImplFP14soGroundModuleUlf(soNullable* self,Ground* ground,int index,float t) {
Vec2f center;
Vec2f movement;
gfTaskScheduler* scheduler=gfTaskScheduler::getInstance();
bool mode;
if(scheduler == 0) mode=false;
else mode=(s32)((*(u32*)scheduler<<8)&0xff800000)>>24>=6;
if(!mode) {
Vec2f zero(0.0f,0.0f);
return zero;
}
if(!self->isTraced()) {
Vec2f zero(0.0f,0.0f);
return zero;
}
Vec2f::copy(center,calcCenter(self,ground->getPosB(index),t));
if(self->flag) return center;
Vec2f::copy(movement,ground->getPosA(index)-ground->getPosB(index));
return center+movement;
}
}
#pragma pop

#pragma push
// TODO: clean up, give variables real names
namespace jj_327D8 {
#pragma fp_contract off
#pragma inline all
extern "C" {
u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(void*,void*);
u32 getNearSegmetIndex__19grCollisionLineWorkCFRC5Vec2f(void*,void*);
void getSegment__11grCollisionFP11clSegment2DP15grCollisionLine(void*,void*,void*);
void projection1__11clSegment2DCFRC5Vec2fR5Vec2f(clSegment2D*,Vec2f*,Vec2f*);
float getProjectionT__11clSegment2DCFRC5Vec2f(clSegment2D*,Vec2f*);
}
#define V10(p) virtual void v##p##0(); virtual void v##p##1(); virtual void v##p##2(); virtual void v##p##3(); virtual void v##p##4(); virtual void v##p##5(); virtual void v##p##6(); virtual void v##p##7(); virtual void v##p##8(); virtual void v##p##9();
namespace matching {
struct GroundBase { u32 unk0, unk4; };
class Ground : public GroundBase {
public:
V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7)
virtual void v80(); virtual void v81(); virtual void v82();
virtual Vec2f getPosA(int);
virtual void v84(); virtual void v85();
virtual Vec2f getPosB(int);
virtual void v87(); virtual void v88(); virtual void v89();
V10(9)
virtual void v100();
virtual void getRhombus(clRhombus2D*,clRhombus2D*,int);
};
struct Id { u32 v; };
class soNullable {
public:
virtual void isNull();
virtual void __dt__18soGroundTracerImplFv();
virtual int isTraced();
virtual void canStart__18soGroundTracerImplFUlUcP14soGroundModuleUlf();
virtual void start();
virtual void getTraceTargetVec();
virtual void getTraceTargetPosturePos();
virtual void isArrived();
virtual void canIntercept();
virtual void renew();
virtual void end();
virtual void update();
virtual void getGroundMovementSpeed__18soGroundTracerImplFv();
virtual float getDistanceFromCurrentLine(Ground*,int,int);
u32 unk4;
Id id;
u8 padC[8];
Vec2f position;
u8 pad1C[9],flag;
};
class Object_vptr_0 {
public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual Vec3f slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
};
}
using namespace matching;
struct Info {
void* line; void* data; void* collision;
u8 tail; u8 high:1; u8 rest:7;
};
inline float lenSq(const Vec2f& v) {
return v.m_x*v.m_x+v.m_y*v.m_y;
}
inline float sqrtSafe(float sq) {
return ((float)(double)nw4r::math::FAbs(sq)<=1.1754944e-38f) ? 0.0f : sq*rsqrtf(sq);
}
inline float len(const Vec2f& v) {
return sqrtSafe(lenSq(v));
}
inline bool isWithin(const Vec2f& v,float size) {
return len(v)<=size;
}
inline Vec2f calcCenter(soNullable* self, Vec2f pos, float t) {
Vec2f off;
Vec2f::copy(off,((soGroundTracerImpl*)self)->getTraceTargetNormal(&pos,t));
Vec2f r;
Vec2f::copy(r,self->position+off);
return r;
}
inline float getSize(Ground* ground) {
clRhombus2D a,b;
ground->getRhombus(&a,&b,0);
Vec2f d;
Vec2f::copy(d,b.m_downPos-a.m_downPos);
return len(d);
}
inline bool checkNear(soNullable* self,Object_vptr_0* src,Ground* ground,int index,float t) {
Vec3f p=src->slot4();
Vec2f initial(p.m_x,p.m_y);
Vec2f adjusted;
if(self->flag) adjusted=initial;
else {
Vec2f movement;
Vec2f::copy(movement,ground->getPosA(index)-ground->getPosB(index));
adjusted=initial-movement;
}
Vec2f center;
Vec2f::copy(center,calcCenter(self,ground->getPosB(index),t));
return isWithin(adjusted-center,getSize(ground));
}
extern "C" int isArrived__18soGroundTracerImplFP15soPostureModuleP14soGroundModuleUlf(soNullable* self,Object_vptr_0* src,Ground* ground,int index,float t) {
gfTaskScheduler* scheduler=gfTaskScheduler::getInstance();
bool mode;
if(scheduler == 0) mode=false;
else mode=(s32)((*(u32*)scheduler<<8)&0xff800000)>>24>=6;
if(!mode) return 0;
if(!self->isTraced())return 0;
if(checkNear(self,src,ground,index,t)==true)return 1;
float angle=self->getDistanceFromCurrentLine(ground,index,0);
float l=getSize(ground);
if((float)(double)nw4r::math::FAbs(t-angle)>=l)return 0;
int valid=0;
Info info;
info.line=0; info.data=0; info.collision=0; info.tail=0; info.high=0;
int ok;
if(self->id.v==0xffff)ok=0;
else {
Id id;
id=self->id;
if(!getLineWork__11grCollisionFPUlP19grCollisionLineWork(&id,&info))ok=0;
else {
if(info.line&&info.data&&info.collision)valid=1;
int enabled;
if(valid&&((*(u8*)((char*)info.data+0x54)>>4)&1)&&((*(u8*)((char*)info.collision+0x2c)>>7)&1))enabled=1;
else enabled=0;
ok=enabled!=0;
}
}
if(!ok)return 0;
Vec2f point;
Vec2f::copy(point,ground->getPosB(index));
clSegment2D seg;
getSegment__11grCollisionFP11clSegment2DP15grCollisionLine(info.collision,&seg,info.line);
int dir=getNearSegmetIndex__19grCollisionLineWorkCFRC5Vec2f(&info,&self->position);
Vec2f intersection;
Vec2f end;
Vec2f::copy(end,calcCenter(self,point,t));
projection1__11clSegment2DCFRC5Vec2fR5Vec2f(&seg,&end,&intersection);
if(!getNearSegmetIndex__19grCollisionLineWorkCFRC5Vec2f(&info,&end)) {
seg.m_p0Pos=intersection;
} else {
seg.m_p1Pos=intersection;
}
float res=getProjectionT__11clSegment2DCFRC5Vec2f(&seg,&point);
if(res>0.0f&&res<1.0f)return 0;
if(dir==0&&res<=0.0f)return 1;
if((u32)dir==1&&res>=1.0f)return 1;
return 0;
}
}
#pragma pop

bool soGroundTracerImpl::canIntercept(u32 touchMask, u8 arg1, soGroundModule* groundModule, u32 index, float distance) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return false;
    }

    LineId lineId;
    grCollisionLineWork target;
    if (touchMask == 8) {
        lineId.value = groundModule->getDownLineId(index);
    } else if (touchMask == 4) {
        lineId.value = groundModule->getRightLineId(index);
    } else if (touchMask == 2) {
        lineId.value = groundModule->getLeftLineId(index);
    } else if (touchMask == 1) {
        lineId.value = groundModule->getUpLineId(index);
    } else if (!getStartLineWorkId(&lineId.value, &target, touchMask, arg1, groundModule, index, distance)) {
        return false;
    }

    bool ok;
    if (lineId.value == 0xffff) {
        ok = false;
    } else {
        LineId id(lineId);
        if (!grCollision::getLineWork(&id.value, &target)) {
            ok = false;
        } else {
            bool valid = target.m_collisionLine && target.m_collisionJoint && target.m_collision;
            int enabled;
            if (valid && target.m_collisionJoint->m_0x54_4 && target.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }
    if (lineId == LineId(m_currentLine)) {
        return false;
    }

    grCollisionLineWork current;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &current)) {
            ok = false;
        } else {
            bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
            int enabled;
            if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }

    Vec2f pos = current.getFarSegmetPos(m_position);
    grCollisionLineWork next;
    if (current.getNextLineWork(pos, &next) == true) {
        bool isSet = false;
        int hasLineJoint = false;
        if (next.m_collisionLine && next.m_collisionJoint) {
            hasLineJoint = true;
        }
        if (hasLineJoint && next.m_collision) {
            isSet = true;
        }
        if (isSet == true) {
            bool valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
            int enabled;
            if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            if ((u32)enabled == 1) {
                LineId nextId;
                nextId.a = next.m_collision->m_index;
                nextId.b = next.m_collision->getLineIndex(next.m_collisionLine);
                if (lineId == nextId) {
                    return false;
                }
            }
        }
    }
    return true;
}

#pragma push
// TODO: clean up, give variables real names
namespace jj_332E8 {
#pragma fp_contract off
#pragma inline all

struct TraceState : soGroundTracer {
    u32 current;
    u32 next;
    u32 previous;
    Vec2f position;
    Vec2f movement;
    u8 flag24;
    u8 flag25;
};

struct CollisionContext {
    grCollisionLine* line;
    grCollisionJoint* joint;
    grCollision* collision;
    u8 byte;
    u8 high : 1;
    u8 rest : 7;
    CollisionContext() {
        line = 0;
        joint = 0;
        collision = 0;
        byte = 0;
        high = 0;
    }
    bool valid() const { return line && joint && collision; }
    int enabled() const {
        if (valid() && joint->m_0x54_4 &&
            ((*(u8*)((char*)collision + 0x2c) >> 7) & 1))
            return 1;
        return 0;
    }
};

extern "C" int getStartLineWorkId__18soGroundTracerImplFPUlP19grCollisionLineWorkUlUcP14soGroundModuleUlf(TraceState*, u32*, CollisionContext*, u32, u32, soGroundModule*, u32, float);
extern "C" int getLineWork__11grCollisionFPUlP19grCollisionLineWork(u32*, CollisionContext*);
extern "C" int getFarSegmetIndex__19grCollisionLineWorkCFRC5Vec2f(CollisionContext*, Vec2f*);
extern "C" Vec2f getFarSegmetPos__19grCollisionLineWorkCFRC5Vec2f(CollisionContext*, Vec2f*);
extern "C" u32 getNextLineWork__19grCollisionLineWorkCFRC5Vec2fP19grCollisionLineWork(CollisionContext*, Vec2f*, CollisionContext*);
extern "C" u16 getLineIndex__11grCollisionFP15grCollisionLine(grCollision*, grCollisionLine*);
extern "C" void calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(u32*, Vec2f*, Vec2f*);

static inline void updateMovement(TraceState* self, Vec2f center, u32& id) {
    id = self->current;
    calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(&id, &center, &self->movement);
}

struct LineId { u32 v; };
static inline bool loadCurrent(TraceState* self, CollisionContext* work) {
    if (self->current == 0xffff) return false;
    LineId local;
    local = *(LineId*)&self->current;
    if (!getLineWork__11grCollisionFPUlP19grCollisionLineWork(&local.v, work)) return false;
    return work->enabled() != 0;
}
static inline bool loadNext(TraceState* self, CollisionContext* work) {
    if (self->next == 0xffff) return false;
    LineId local;
    local = *(LineId*)&self->next;
    if (!getLineWork__11grCollisionFPUlP19grCollisionLineWork(&local.v, work)) return false;
    return work->enabled() != 0;
}
static inline u32 makeId(CollisionContext* context) {
    union { u32 id; struct { u16 collision, line; } parts; } id;
    id.id = 0xffff;
    id.parts.collision = context->collision->m_index;
    id.parts.line = getLineIndex__11grCollisionFP15grCollisionLine(context->collision, context->line);
    return id.id;
}
static inline float lenSq(const Vec2f& v) {
    return v.m_x * v.m_x + v.m_y * v.m_y;
}
static inline float sqrtSafe(float square) {
    return ((float)(double)nw4r::ut::Abs(square) <= 1.1754944e-38f)
        ? 0.0f : square * rsqrtf(square);
}
static inline float length(const Vec2f& v) {
    return sqrtSafe(lenSq(v));
}
static inline Vec2f calcCenter(TraceState* self, Vec2f pos, float value) {
    Vec2f off;
    Vec2f::copy(off, ((soGroundTracerImpl*)self)->getTraceTargetNormal( &pos, value));
    Vec2f result;
    Vec2f::copy(result, self->position + off);
    return result;
}
static inline float getSize(soGroundModule* ground) {
    clRhombus2D current, old;
    ground->getRhombus(&current, &old, 0);
    Vec2f d;
    Vec2f::copy(d, old.m_downPos - current.m_downPos);
    return length(d);
}
static inline bool isWithin(const Vec2f& v, float size) {
    return length(v) <= size;
}
static inline bool arrived(TraceState* self, soPostureModule* posture, soGroundModule* ground, u32 index, float value) {
    Vec3f pos3 = posture->getPos();
    Vec2f pos(pos3.m_x, pos3.m_y);
    Vec2f previous;
    if (self->flag25) previous = pos;
    else {
        Vec2f movement;
        Vec2f::copy(movement, ground->getDownPos(index) - ground->getCenterPos(index));
        previous = pos - movement;
    }
    Vec2f center;
    Vec2f::copy(center, calcCenter(self, ground->getCenterPos(index), value));
    return isWithin(previous - center, getSize(ground));
}

extern "C" int renew__18soGroundTracerImplFUlUcP15soPostureModuleP14soGroundModuleUlff(TraceState* self, u32 line, u32 arg, soPostureModule* posture, soGroundModule* ground, u32 index, float value, float amount) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == 0) active = false;
    else active = (s32)((*(u32*)scheduler << 8) & 0xff800000) >> 24 >= 6;
    if (!active) return 0;
    if (!self->isTraced()) return 0;
    u32 failed = 0;
    CollisionContext work;
    if (line) {
        u32 id = 0xffff;
        if (!getStartLineWorkId__18soGroundTracerImplFPUlP19grCollisionLineWorkUlUcP14soGroundModuleUlf(self, &id, &work, line, arg, ground, index, amount)) return 0;
        CollisionContext oldWork;
        if (!loadCurrent(self, &oldWork)) return 0;
        int side = getFarSegmetIndex__19grCollisionLineWorkCFRC5Vec2f(&oldWork, &self->position);
        clSegment2D segment;
        work.collision->getSegment(&segment, work.line);
        if (!side) self->position = segment.m_p0Pos;
        else self->position = segment.m_p1Pos;
        self->previous = self->current;
        self->current = id;
    } else {
        if (loadNext(self, &work) == 1) {
            self->previous = self->current;
            self->current = self->next;
        } else failed = 1;
        if (failed == 1) {
            if (arrived(self, posture, ground, index, value) == 1) return 1;
            return 0;
        }
    }
    if (!loadCurrent(self, &work)) return 0;
    self->next = 0xffff;
    u32 movementId;
    CollisionContext nextWork;
    CollisionContext copy = work;
    Vec2f point;
    Vec2f::copy(point, self->position);
    point = getFarSegmetPos__19grCollisionLineWorkCFRC5Vec2f(&copy, &point);
    if (getNextLineWork__19grCollisionLineWorkCFRC5Vec2fP19grCollisionLineWork(&copy, &point, &nextWork) == 1) {
        bool valid = nextWork.line && nextWork.joint && nextWork.collision;
        if (valid && nextWork.enabled()) goto next_valid;
        failed = 1;
        goto next_done;
    }
    failed = 1;
    goto next_done;
next_valid:
    self->next = makeId(&nextWork);
next_done:
    self->position = point;
    updateMovement(self, ground->getCenterPos(index), movementId);
    if (failed == 1) {
        if (arrived(self, posture, ground, index, value) == 1) return 1;
    }
    return 0;
}
}
#pragma pop

void soGroundTracerImpl::end() {
    if (isTraced()) {
        init();
    }
}

// TODO: clean up, give variables real names
namespace jj_33EA8 {
struct Vec2 {
    f32 x;
    f32 y;
};

struct QBits {
    u8 hi : 1;
    u8 rest : 7;
};

struct Line {
    u32 a;
    void* b;
    void* c;
    u8 d;
    QBits q;

    Line() {
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        q.hi = 0;
    }
};

class soNullable {
public:
    virtual void isNull();
    virtual void __dt__18soGroundTracerImplFv();
    virtual int isTraced();
    virtual void canStart__18soGroundTracerImplFUlUcP14soGroundModuleUlf();
    virtual void start();
    virtual void getTraceTargetVec();
    virtual void getTraceTargetPosturePos();
    virtual void isArrived();
    virtual void canIntercept();
    virtual void renew();
    virtual void end();

    u8 pad_4[4];
    u32 unk8;
    u8 pad_c[8];
    Vec2 pos;
    Vec2 vel;
};

struct Obj2Prefix {
    u32 pad[2];
};

class Obj2 : public Obj2Prefix {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual Vec2 slot86(s32);

    u8 pad[8];
};

struct Id {
    u32 v;
};

struct IdRead {
    u8 pad[8];
    Id value;
};

extern "C" u32 getLineWork__11grCollisionFPUlP19grCollisionLineWork(void*, void*);
extern "C" void calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(u32*, void*, f32*);
extern "C" Vec2 getNearSegmetPos__19grCollisionLineWorkCFRC5Vec2f(void*, void*);

extern "C" void update__18soGroundTracerImplFbP14soGroundModuleUl(soNullable* self, u32 arg1, Obj2* arg2, s32 arg3, u32 arg4) {
    u32 contextId;
    u32 queryId;

    if (self->isTraced() != 0) {
        bool flag = false;
        Line l;
        s32 ok;

        if (((IdRead*)self)->value.v == 0xFFFF) {
            ok = 0;
        } else {
            Id id;
            id = ((IdRead*)self)->value;
            if (getLineWork__11grCollisionFPUlP19grCollisionLineWork(&id, &l) == 0) {
                ok = 0;
            } else {
                flag = (l.a != 0) && (l.b != 0) && (l.c != 0);
                int result;
                if (flag && ((((u8*)l.b)[0x54] >> 4) & 1) &&
                    ((((u8*)l.c)[0x2C] >> 7) & 1)) {
                    result = 1;
                } else {
                    result = 0;
                }
                ok = result != 0;
            }
        }

        if (!ok) {
            self->end();
            return;
        }

        if (arg1 != 1) {
            Vec2 zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            self->vel = zero;

            Vec2 r = arg2->slot86(arg3);
            contextId = self->unk8;
            calcLineVector__11grCollisionFRCUlRC5Vec2fP5Vec2f(&contextId, &r, &self->vel.x);

            Vec2 p = getNearSegmetPos__19grCollisionLineWorkCFRC5Vec2f(&l, &self->pos);
            self->pos = p;
        }
    }
}
}

Vec2f soGroundTracerImpl::getGroundMovementSpeed() {
    if (!isTraced()) {
        return Vec2f(0.0f, 0.0f);
    }
    return m_groundMovementSpeed;
}

float soGroundTracerImpl::getDistanceFromCurrentLine(soGroundModule* groundModule, u32 index, bool limit) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return 3.4028235e+38f;
    }
    if (!isTraced()) {
        return 3.4028235e+38f;
    }

    grCollisionLineWork work;
    bool ok;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &work)) {
            ok = false;
        } else {
            bool valid = work.m_collisionLine && work.m_collisionJoint && work.m_collision;
            int enabled;
            if (valid && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return 3.4028235e+38f;
    }

    Vec2f center = groundModule->getCenterPos(index);
    Vec2f foot = center;
    clSegment2D segment;
    work.m_collision->getSegment(&segment, work.m_collisionLine);
    if (limit == true) {
        segment.projection(center, foot, 0.0f, 1.0f);
    } else {
        segment.projection1(center, foot);
    }
    return ::distance(center, foot);
}

Vec2f soGroundTracerImpl::getVecFromCurrentLine(soGroundModule* groundModule, u32 index) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return Vec2f(0.0f, 0.0f);
    }
    if (!isTraced()) {
        return Vec2f(0.0f, 0.0f);
    }

    grCollisionLineWork work;
    bool ok;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &work)) {
            ok = false;
        } else {
            bool valid = work.m_collisionLine && work.m_collisionJoint && work.m_collision;
            int enabled;
            if (valid && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return Vec2f(0.0f, 0.0f);
    }

    Vec2f center = groundModule->getCenterPos(index);
    Vec2f foot = center;
    clSegment2D segment;
    work.m_collision->getSegment(&segment, work.m_collisionLine);
    segment.projection(center, foot, 0.0f, 1.0f);
    Vec2f disp = foot - center;
    return disp;
}

bool soGroundTracerImpl::isSameNormalTraceLineCurrentAndNext(soGroundModule* groundModule, u32 index) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return false;
    }
    if (!isTraced()) {
        return false;
    }

    grCollisionLineWork next;
    bool ok;
    if (m_nextLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_nextLine);
        if (!grCollision::getLineWork(&id.value, &next)) {
            ok = false;
        } else {
            bool valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
            int enabled;
            if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }

    grCollisionLineWork current;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &current)) {
            ok = false;
        } else {
            bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
            int enabled;
            if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }

    return ::isSameNormalTraceLineCurrentAndNext(current, next);
}

bool soGroundTracerImpl::isOpenTraceLineCurrentAndNext(soGroundModule* groundModule, u32 index) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return true;
    }
    if (!isTraced()) {
        return true;
    }

    grCollisionLineWork next;
    bool ok;
    if (m_nextLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_nextLine);
        if (!grCollision::getLineWork(&id.value, &next)) {
            ok = false;
        } else {
            bool valid = next.m_collisionLine && next.m_collisionJoint && next.m_collision;
            int enabled;
            if (valid && next.m_collisionJoint->m_0x54_4 && next.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return true;
    }

    grCollisionLineWork current;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &current)) {
            ok = false;
        } else {
            bool valid = current.m_collisionLine && current.m_collisionJoint && current.m_collision;
            int enabled;
            if (valid && current.m_collisionJoint->m_0x54_4 && current.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }

    return ::isOpenTraceLineCurrentAndNext(current, next, m_position);
}

bool soGroundTracerImpl::isTouchCurrentLine(soGroundModule* groundModule, u32 index) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    bool active;
    if (scheduler == NULL) {
        active = false;
    } else {
        active = scheduler->getProcessType() >= 6;
    }
    if (!active) {
        return false;
    }
    if (!isTraced()) {
        return true;
    }

    grCollisionLineWork work;
    bool ok;
    if (m_currentLine == 0xffff) {
        ok = false;
    } else {
        LineId id(m_currentLine);
        if (!grCollision::getLineWork(&id.value, &work)) {
            ok = false;
        } else {
            bool valid = work.m_collisionLine && work.m_collisionJoint && work.m_collision;
            int enabled;
            if (valid && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            ok = enabled != 0;
        }
    }
    if (!ok) {
        return false;
    }

    LineId lineIds[8];
    if (groundModule->isTouch(8, index) == true) {
        lineIds[0].value = groundModule->getDownLineId(index);
    }
    if (groundModule->isTouch(4, index) == true) {
        lineIds[1].value = groundModule->getRightLineId(index);
    }
    if (groundModule->isTouch(2, index) == true) {
        lineIds[2].value = groundModule->getLeftLineId(index);
    }
    if (groundModule->isTouch(1, index) == true) {
        lineIds[3].value = groundModule->getUpLineId(index);
    }
    if (groundModule->isTouch(0x40, index) == true) {
        lineIds[4].value = groundModule->getDownLeftLineId(index);
    }
    if (groundModule->isTouch(0x80, index) == true) {
        lineIds[5].value = groundModule->getDownRightLineId(index);
    }
    if (groundModule->isTouch(0x10, index) == true) {
        lineIds[6].value = groundModule->getUpLeftLineId(index);
    }
    if (groundModule->isTouch(0x20, index) == true) {
        lineIds[7].value = groundModule->getUpRightLineId(index);
    }
    for (int i = 0; i < 8; i++) {
        if (lineIds[i].value != 0xffff) {
            if (lineIds[i] == LineId(m_currentLine)) {
                return true;
            }
        }
    }
    return false;
}

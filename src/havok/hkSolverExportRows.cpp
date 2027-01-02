#include <havok/hkSolverInfo.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkVelocityAccumulatorOffset.h>
#include <havok/hkVector4.h>
#include <types.h>

// Keep the row routines together with the TOI query. The two export tables
// have independent alignment in the Wii binary. The exact file boundary is inferred.
//   0x8029FD38  integrateRhsPair
//   0x802A0088  integrateRhs
//   0x802A021C  integrateAngularRhs
//   0x802A02D8  integrateRhs2Lin2Ang
//   0x802A04EC  hkSolveGetToiViolatingConstraintVelocity

namespace jj_8029FD38 {
#pragma fp_contract on

struct B {
    u8 pad[0x40];
    hkVector4 linear;  // 0x40
    hkVector4 angular; // 0x50
    const hkVector4& getSumLinearVel() const { return linear; }
    const hkVector4& getSumAngularVel() const { return angular; }
};
struct J {
    hkVector4 linear;
    hkVector4 angularA;
    hkVector4 angularB;
    const hkVector4& getLinear() const { return linear; }
    const hkVector4& getAngularA() const { return angularA; }
    const hkVector4& getAngularB() const { return angularB; }
};

// HYPOTHESIS: Havok's inline hkSolverExport integrateRhs, once per 1Lin2Ang row: the row's target velocity times the
// tau factor minus the velocity (from the summed velocities at 0x40 / 0x50) times the velocity factor.
static inline hkReal integrateRow(const B* a, const B* b, const J* j, hkReal fa, hkReal fb) {
    hkVector4 projA;
    hkVector4 lin;
    hkVector4 projB;
    projA.setMul4(a->getSumAngularVel(), j->getAngularA());
    lin.setSub4(a->getSumLinearVel(), b->getSumLinearVel());
    projB.setMul4(b->getSumAngularVel(), j->getAngularB());
    lin.setMul4(lin, j->getLinear());
    projA.add4(projB);
    projA.add4(lin);
    hkReal dot = (projA.x + projA.y) + projA.z;
    hkReal rhs = fa * j->linear.w;
    hkReal v = dot * fb;
    return rhs - v;
}

// Map name hkSolverExport__integrateRhsPair: integrateRhs for two consecutive 1Lin2Ang rows.
extern "C" void fn_8029FD38(const B* a, const B* b, const J* j, float* out, float fa, float fb) {
    const J* second = j + 1;
    out[0] = integrateRow(a, b, j, fa, fb);
    out[1] = integrateRow(a, b, second, fa, fb);
}
}

namespace jj_802A0088 {
#pragma fp_contract on

struct B {
    u8 pad[0x40];
    hkVector4 linear;  // 0x40
    hkVector4 angular; // 0x50
};
struct J {
    hkVector4 linear;
    hkVector4 angularA;
    hkVector4 angularB;
};

// Map name hkSolverExport__integrateRhs: the target velocity term minus the velocity term of one 1Lin2Ang row.
extern "C" float fn_802A0088(const B* a, const B* b, const J* j, float fa, float fb) {
    hkVector4 projA;
    hkVector4 lin;
    hkVector4 projB;
    projA.setMul4(a->angular, j->angularA);
    lin.setSub4(a->linear, b->linear);
    projB.setMul4(b->angular, j->angularB);
    lin.setMul4(lin, j->linear);
    projA.add4(projB);
    projA.add4(lin);
    hkReal rhs = fa * j->linear(3);
    hkSimdReal dot = projA.horizontalAdd3();
    hkSimdReal vel = dot * fb;
    return rhs - vel;
}
}

namespace jj_802A021C {
#pragma fp_contract on

struct B {
    u8 pad[0x50];
    hkVector4 angular; // 0x50
    const hkVector4& getAngular() const { return angular; }
};
struct J {
    hkVector4 angularA;
    hkVector4 angularB;
    const hkVector4& getAngularA() const { return angularA; }
    const hkVector4& getAngularB() const { return angularB; }
};

extern "C" float fn_802A021C(const B* a, const B* b, const J* j, float fa, float fb) {
    hkVector4 projA;
    hkVector4 projB;
    projA.setMul4(a->getAngular(), j->getAngularA());
    projB.setMul4(b->getAngular(), j->getAngularB());
    projA.add4(projB);
    hkReal dot = (projA.x + projA.y) + projA.z;
    return fa * j->angularB.w - dot * fb;
}
}

namespace jj_802A02D8 {
#pragma fp_contract on

struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x40]; V linear, angular; };
struct C { V linearA, linearB, angularA, angularB; };
struct L { V linearB, linearA, angularB, angularA; };

extern "C" float fn_802A02D8(const B* a, const B* b, const C* c, float fa, float fb) {
    L l;
    l.angularA.x = a->angular.x * c->angularA.x;
    l.angularA.y = a->angular.y * c->angularA.y;
    l.angularA.z = a->angular.z * c->angularA.z;
    l.angularA.w = a->angular.w * c->angularA.w;
    l.angularB.x = b->angular.x * c->angularB.x;
    l.angularB.y = b->angular.y * c->angularB.y;
    l.angularB.z = b->angular.z * c->angularB.z;
    l.angularB.w = b->angular.w * c->angularB.w;
    l.linearA.x = a->linear.x * c->linearA.x;
    l.linearA.y = a->linear.y * c->linearA.y;
    l.linearA.z = a->linear.z * c->linearA.z;
    l.linearA.w = a->linear.w * c->linearA.w;
    l.linearB.x = b->linear.x * c->linearB.x;
    l.linearB.y = b->linear.y * c->linearB.y;
    l.linearB.z = b->linear.z * c->linearB.z;
    l.linearB.w = b->linear.w * c->linearB.w;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.linearA.x -= l.linearB.x;
    l.linearA.y -= l.linearB.y;
    l.linearA.z -= l.linearB.z;
    l.linearA.w -= l.linearB.w;
    l.angularA.x += l.linearA.x;
    l.angularA.y += l.linearA.y;
    l.angularA.z += l.linearA.z;
    l.angularA.w += l.linearA.w;
    float d = l.angularA.z + (l.angularA.x + l.angularA.y);
    float f = d * fb;
    float s = fa * c->linearA.w;
    return s - f;
}
}

// Map name hkSolverExport__hkSolveGetToiViolatingConstraintVelocity: walks the schemas of one constraint (from its
// header) and writes the relative velocity of every contact row (clipped to approaching, non-positive values for
// the plain contact rows) to out, at most maxResults of them. Returns how many were written.
// HYPOTHESIS: the parameter meanings and the names; the accumulator layout comes from the loads.
// TODO: clean up (draft).
namespace jj_802A04EC {
struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x10]; V linear, angular; };
struct J { V linear, angularA, angularB; };
struct L { V angularA, linear, angularB; };

#define schemaWord(s) (*(int*)(s))
#define schemaType(s) (schemaWord(s) >> 24)
static inline int getType(const char* s) { int type = schemaWord(s) >> 24; return type; }
#define schemaSize(s) (schemaWord(s) & 0xFFFF)
static inline int getSize(const char* s) { int size = schemaWord(s) & 0xFFFF; return size; }

static inline const B* bodyA(const char* header, const char* accumulators) { return (const B*)(accumulators + *(int*)(header + 8)); }
static inline const B* bodyB(const char* header, const char* accumulators) { return (const B*)(accumulators + *(int*)(header + 0xC)); }
static inline char* nextSchema(char* s) { return s + getSize(s); }
// BYTES: returning hkSimdReal (not float) turns copy propagation off in fn_802A04EC, as the target's registers need.
static inline hkSimdReal rowVelocity(L& l, const B* a, const B* b, const J* j) {
    l.angularA.x = a->angular.x * j->angularA.x;
    l.angularA.y = a->angular.y * j->angularA.y;
    l.angularA.z = a->angular.z * j->angularA.z;
    l.angularA.w = a->angular.w * j->angularA.w;
    l.linear.x = a->linear.x - b->linear.x;
    l.linear.y = a->linear.y - b->linear.y;
    l.linear.z = a->linear.z - b->linear.z;
    l.linear.w = a->linear.w - b->linear.w;
    l.angularB.x = b->angular.x * j->angularB.x;
    l.angularB.y = b->angular.y * j->angularB.y;
    l.angularB.z = b->angular.z * j->angularB.z;
    l.angularB.w = b->angular.w * j->angularB.w;
    l.linear.x *= j->linear.x;
    l.linear.y *= j->linear.y;
    l.linear.z *= j->linear.z;
    l.linear.w *= j->linear.w;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.angularA.x += l.linear.x;
    l.angularA.y += l.linear.y;
    l.angularA.z += l.linear.z;
    l.angularA.w += l.linear.w;
    return l.angularA.z + (l.angularA.x + l.angularA.y);
}

extern "C" int fn_802A04EC(const void* info, char* header, char* accumulators, char* jacobians, int maxResults,
                           float* out) {
    char* schema = header + 0x18;
    char* jac;
    const B* accA = bodyA(header, accumulators);
    const B* accB = bodyB(header, accumulators);
    int count = 0;
    jac = jacobians + *(int*)(header + 4);
    for (;;) {
        int type = getType(schema);
        switch (type) {
        case 5:
        case 10:
        case 11:
            do {
                jac += 0x20;
                schema = nextSchema(schema);
            } while (type == getType(schema));
            break;
        case 6:
        case 7:
        case 12:
            do {
                jac += 0x30;
                schema = nextSchema(schema);
            } while (type == getType(schema));
            break;
        case 2:
            schema = nextSchema(schema);
            break;
        case 16:
            jac += 0x20;
            schema = nextSchema(schema);
            break;
        case 17:
            jac += 0x10;
            schema = nextSchema(schema);
            break;
        case 21:
            schema += *(int*)(schema + 4);
            break;
        case 0:
        case 1:
            return count;
        case 9:
            return count;
        case 8:
            return count;
        case 3: {
            if (count + 1 > maxResults) {
                return count;
            }
            count++;
            L l;
            float v = rowVelocity(l, accA, accB, (const J*)jac);
            out[0] = (0.0f < v) ? 0.0f : v;
            out++;
            jac += 0x30;
            schema = nextSchema(schema);
            break;
        }
        case 4: {
            if (count + 2 > maxResults) {
                return count;
            }
            count += 2;
            L l0;
            float v0 = rowVelocity(l0, accA, accB, (const J*)jac);
            out[0] = (0.0f < v0) ? 0.0f : v0;
            L l1;
            float v1 = rowVelocity(l1, accA, accB, (const J*)jac + 1);
            out[1] = (0.0f < v1) ? 0.0f : v1;
            out += 2;
            jac += 0x60;
            schema = nextSchema(schema);
            break;
        }
        case 13:
            jac += 0x20;
            schema = nextSchema(schema);
            break;
        case 14:
        case 15: {
            if (count + 1 > maxResults) {
                return count;
            }
            count++;
            L l;
            out[0] = rowVelocity(l, accA, accB, (const J*)jac);
            out++;
            jac += 0x30;
            schema = nextSchema(schema);
            break;
        }
        case 19:
            schema = nextSchema(schema);
            break;
        }
    }
}
}

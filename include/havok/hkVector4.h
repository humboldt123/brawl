#pragma once

#include <havok/hkBase.h>
#include <math.h>

// Havok math scalar. Shared by all hk math headers.
typedef float hkReal;
// Scalar result of the length reductions (lengthSquared3, length3, ...). HYPOTHESIS: the alignment attribute sits
// on the typedef. BYTES: CodeWarrior turns copy propagation off in any function holding a value of a type
// aligned this way, including the return value of an inline function whose return expression computes one
// (a return that just forwards another call does not count), which is what gives most vector-math functions their timer form:
// the hkBool of HK_TIMER_BEGIN/END becomes a bool before the branch (extsb; neg; or; srwi.). Functions without
// such a value keep the folded extsb. test. The attribute does not change the layout of a float.
typedef hkReal hkSimdReal __attribute__((aligned(4)));

struct hkRotation;
struct hkQuaternion;
struct hkTransform;

// Reciprocal square root: the hardware estimate refined by one Newton step, +infinity for x <= 0 (the form
// inlined by hkVector4::length3 and normalize3).
static inline hkReal hkVector4_sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
#ifdef HK_VECTOR4_PLAIN_OPERANDS
    // BYTES: opt-in; the coin shooter is built without contracted operations and shows a plain subtraction from three.
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * (3.0f - r * (x * r));
#else
    hkReal r = (hkReal)__frsqrte(x);
    return (0.5f * r) * -(r * (x * r) - 3.0f);
#endif
}

// 16-byte aligned 4-float vector (x, y, z, w). Layout from the hk*Class reflection units.
// Member names are the usual Havok names for x/y/z/w (HYPOTHESIS: the original names are not in the image).
struct hkVector4 {
    hkReal x; // 0x00
    hkReal y; // 0x04
    hkReal z; // 0x08
    hkReal w; // 0x0C

#ifndef HK_VECTOR4_OUTLINE_SETMUL3
    hkVector4() {}
    hkVector4(hkReal xx, hkReal yy, hkReal zz, hkReal ww) { set(xx, yy, zz, ww); }
#endif
#ifdef HK_VECTOR4_XYZ_CTOR
    // HYPOTHESIS: a point constructor (w is cleared last). The aligned hkSimdReal parameter matters to the callers' code.
    hkVector4(hkSimdReal xx, hkReal yy, hkReal zz) { x = xx; y = yy; z = zz; w = 0.0f; }
#endif

    // User-declared copy: the image has an out-of-line weak hkVector4::__as (4 lfs + 4 stfs) and copies
    // hkVector4 members as floats, never as words.
    void operator=(const hkVector4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }

    void set(hkReal xx, hkReal yy, hkReal zz, hkReal ww) {
        x = xx;
        y = yy;
        z = zz;
        w = ww;
    }

    // Inline helpers in the Havok style (HYPOTHESIS: semantics from the Havok names, not asm-verified yet).
    // Havok's FPU form: one chained assignment, which stores w first.
    void setZero4() { x = y = z = w = 0.0f; }
    // The w word holds an integer (the convex shapes keep vertex ids there).
    void setIntW(int value) { *(int*)&w = value; }
    void setXYZ0(const hkVector4& a) {
        x = a.x;
        y = a.y;
        z = a.z;
        w = 0.0f;
    }
    // Lane order x..w through the double fabs (fabs + frsp), like its weak copy in hkSimpleContactConstraintInfo.
    void setAbs4(const hkVector4& a) {
        x = (hkReal)fabs(a.x);
        y = (hkReal)fabs(a.y);
        z = (hkReal)fabs(a.z);
        w = (hkReal)fabs(a.w);
    }
    // BYTES: the lane form is the image's out-of-line copy (0x802DB848) and what the inlined flips need.
    void setNeg3(const hkVector4& a) {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = a.w;
    }
    // Lane order x..w, like its out-of-line weak copy in hkSimulation.
    void setNeg4(const hkVector4& a) {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = -a.w;
    }
    void setAdd4(const hkVector4& a, const hkVector4& b) { x = a.x + b.x; y = a.y + b.y; z = a.z + b.z; w = a.w + b.w; }
    void setSub4(const hkVector4& a, const hkVector4& b) { x = a.x - b.x; y = a.y - b.y; z = a.z - b.z; w = a.w - b.w; }
    // HYPOTHESIS: vector-first overload (no image evidence for this argument order).
    void setMul4(const hkVector4& a, hkReal s) { set(a.x * s, a.y * s, a.z * s, a.w * s); }
    // this = s * a. Scalar-first products, lane order x..w: hkSolver's out-of-line weak copy (vector in r4,
    // scalar in f1).
    void setMul4(hkReal s, const hkVector4& a) {
        x = s * a.x;
        y = s * a.y;
        z = s * a.z;
        w = s * a.w;
    }
    // The three lanes are computed before the stores (this = a x b, w = 0). BYTES: this one body gives the out-of-line
    // weak copy in hkSimpleContactConstraintInfo.o and the inlined copies in hkGsk, hkGskManifoldUtil,
    // hkCollideTriangleUtil and hkContinuousGsk.
    void setCross(const hkVector4& a, const hkVector4& b) {
        hkReal nx = a.y * b.z - a.z * b.y;
        hkReal ny = a.z * b.x - a.x * b.z;
        hkReal nz = a.x * b.y - a.y * b.x;
        set(nx, ny, nz, 0.0f);
    }
    // In place, lane order x..w (the out-of-line weak copy in hkSimpleContactConstraintInfo loads x first).
    void mul4(hkReal s) {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
    }
    void add4(const hkVector4& a) {
        x += a.x;
        y += a.y;
        z += a.z;
        w += a.w;
    }
    void sub4(const hkVector4& a) {
        x -= a.x;
        y -= a.y;
        z -= a.z;
        w -= a.w;
    }
    // Added from asm-verified callers (hkCollideCapsuleUtil, hkRigidMotionUtil, hkBoxBoxCollisionDetection).
    void setAll(hkReal v) { set(v, v, v, v); }
    // Bit mask of the lanes that are negative: x -> 8, y -> 4, z -> 2, w -> 1.
    int compareLessThanZero4() const {
        return ((x < 0.0f) << 3) | ((y < 0.0f) << 2) | ((z < 0.0f) << 1) | (w < 0.0f);
    }
    // Bit mask of the lanes where this < a: x -> 8, y -> 4, z -> 2, w -> 1 (weak copy in hkBoxBoxCollisionDetection).
    int compareLessThan4(const hkVector4& a) const {
        return ((x < a.x) << 3) | ((y < a.y) << 2) | ((z < a.z) << 1) | (w < a.w);
    }
    // Bit mask of the lanes where this <= a, same lane bits (hkAabb::contains in hkBvTreeAgent::calcAabbAndQueryTree).
    int compareLessEqual4(const hkVector4& a) const {
        return ((x <= a.x) << 3) | ((y <= a.y) << 2) | ((z <= a.z) << 1) | (w <= a.w);
    }
    // True when |this - v| <= epsilon in x, y and z (w is computed but masked out). HYPOTHESIS: the name; the shape
    // is inlined once per column in hkMatrix3::isApproximatelyEqual and once in hkRotation::isOrthonormal (there the
    // target puts eps above diff on the stack, which this declaration order gives; isApproximatelyEqual is unchanged).
    hkBool equals3(const hkVector4& v, hkReal epsilon) const {
        hkVector4 diff;
        hkVector4 eps;
        eps.setAll(epsilon);
        // HYPOTHESIS: set() order here (the lane-wise setSub4 scores lower in hkMatrix3::isApproximatelyEqual).
        diff.set(x - v.x, y - v.y, z - v.z, w - v.w);
        diff.setAbs4(diff);
        return (eps.compareLessThan4(diff) & 0xE) == 0;
    }
    // Lane-wise reciprocal (out of line: defined in src/havok/hkRigidMotionUtil.cpp).
    void setReciprocal4(const hkVector4& a);
    // Lane-wise product in place: this *= a (out of line: defined in src/havok/hkRigidMotionUtil.cpp).
    void mul4(const hkVector4& a);
    // Lane-wise product: this = a * b.
    // Lane order x..w, like its out-of-line weak copy in hkBoxBoxCollisionDetection.o.
    void setMul4(const hkVector4& a, const hkVector4& b) {
        x = a.x * b.x;
        y = a.y * b.y;
        z = a.z * b.z;
        w = a.w * b.w;
    }
    // Lane-wise minimum, a < b ? a : b per lane (sphere/box agent).
    void setMin4(const hkVector4& a, const hkVector4& b) {
        x = a.x < b.x ? a.x : b.x;
        y = a.y < b.y ? a.y : b.y;
        z = a.z < b.z ? a.z : b.z;
        w = a.w < b.w ? a.w : b.w;
    }
    // Lane-wise maximum, a > b ? a : b per lane (hkBvTreeAgent's swept box).
    void setMax4(const hkVector4& a, const hkVector4& b) {
        x = a.x > b.x ? a.x : b.x;
        y = a.y > b.y ? a.y : b.y;
        z = a.z > b.z ? a.z : b.z;
        w = a.w > b.w ? a.w : b.w;
    }
    // Flips the sign of each lane of this where the lane of s is negative (integer xor of the sign bits).
    void setFlipSign4(const hkVector4& a, const hkVector4& s) {
        ((u32*)this)[0] = ((const u32*)&a)[0] ^ (((const u32*)&s)[0] & 0x80000000);
        ((u32*)this)[1] = ((const u32*)&a)[1] ^ (((const u32*)&s)[1] & 0x80000000);
        ((u32*)this)[2] = ((const u32*)&a)[2] ^ (((const u32*)&s)[2] & 0x80000000);
        ((u32*)this)[3] = ((const u32*)&a)[3] ^ (((const u32*)&s)[3] & 0x80000000);
    }
    // this += s * a, lane order x..w (hkQuaternion::setMul).
    void addMul4(hkReal s, const hkVector4& a) {
        x += s * a.x;
        y += s * a.y;
        z += s * a.z;
        w += s * a.w;
    }
    // this -= s * a, lane order x..w (hkSimpleConstraintUtil_applyImpulse).
    void subMul4(hkReal s, const hkVector4& a) {
        x -= s * a.x;
        y -= s * a.y;
        z -= s * a.z;
        w -= s * a.w;
    }
    // this = a + s * b, lane order x..w (its weak out-of-line copy is in hkGsk).
    void setAddMul4(const hkVector4& a, const hkVector4& b, hkReal s) {
        x = a.x + s * b.x;
        y = a.y + s * b.y;
        z = a.z + s * b.z;
        w = a.w + s * b.w;
    }
    // this = (1 - t) * a + t * b (hkMultiRayConvexAgent's hit point).
    void setInterpolate4(const hkVector4& a, const hkVector4& b, hkReal t) {
        hkReal s = 1.0f - t;
        x = s * a.x + t * b.x;
        y = s * a.y + t * b.y;
        z = s * a.z + t * b.z;
        w = s * a.w + t * b.w;
    }
    // Component access by index (x, y, z, w).
    hkReal& operator[](int i) { return (&x)[i]; }
    hkReal getSimdAt(int i) const { return (&x)[i]; }
    hkReal dot3(const hkVector4& a) const { return x * a.x + y * a.y + z * a.z; }
    // Element access (out of line at 0x800966A4, __cl__9hkVector4Fi).
    hkReal& operator()(int i) { return (&x)[i]; }
    // Const element access (out-of-line copy in hkSolver.o, map name hkVector4::operator() 1).
    const hkReal& operator()(int i) const { return (&x)[i]; }
    // All four lanes = v (map name setAll3; its out-of-line copy in hkBoxBoxCollisionDetection.o stores x..w).
    void setAll3(hkReal v) {
        x = v;
        y = v;
        z = v;
        w = v;
    }
    // Face feature bits of a box from a direction: x/y/z lanes that are negative give 0x80/0x40/0x20, and the
    // sign of s gives 0x08. Weak copy in hkBoxBoxCollisionDetection.o. HYPOTHESIS: the meaning of the bits.
    int calcFaceFeatureBitSetFromAxisMap(hkReal s) const {
        int mask = compareLessThanZero4() & 0xe;
        return (mask << 4) | ((*(u32*)&s >> 28) & 8);
    }
    // Index of the largest of x, y, z (returned in index) and its plane bit (0x80, 0x40, 0x20). The direction is not
    // read (weak copy in hkBoxBoxCollisionDetection.o).
    int getMaxPlaneMask3(const hkVector4& dir, int& index) const {
        int i;
        int mask;
        if (x > y) {
            i = 0;
            mask = 0x80;
        } else {
            i = 1;
            mask = 0x40;
        }
        if (z > (&x)[i]) {
            i = 2;
            mask = 0x20;
        }
        index = i;
        return mask;
    }
    hkSimdReal lengthSquared3() const { return x * x + y * y + z * z; }
    hkSimdReal lengthSquared4() const { return dot3(*this) + w * w; }
    // 1 / (approximate reciprocal square root): the out-of-line copy in hkSimpleContactConstraintInfo.o.
    hkSimdReal length3() const { return 1.0f / hkVector4_sqrtInverse(lengthSquared3()); }
    // 1 / length3 by the estimate and one Newton step, 0 for a zero vector. BYTES: the estimate stays a double local
    // here (hkVector4_sqrtInverse rounds it at once). HYPOTHESIS: the name (public Havok SDK).
    hkReal lengthInverse3() const {
        hkReal lenSq = lengthSquared3();
        if (lenSq) {
            if (lenSq <= 0.0f) {
                u32 bits = 0x7f800000;
                return *(hkReal*)&bits;
            }
            double estimate = __frsqrte(lenSq);
            hkReal r = (hkReal)estimate;
            return (0.5f * r) * -(r * (lenSq * r) - 3.0f);
        }
        return 0.0f;
    }
    // All four lanes are scaled; a zero vector stays zero (out-of-line copy in hkSimpleContactConstraintInfo.o).
    void normalize3() {
#ifdef HK_VECTOR4_PLAIN_OPERANDS
        // BYTES: opt-in, see hkVector4_sqrtInverse; here the estimate stays in one register.
        hkReal inv = 0.0f;
        hkReal lenSq = x * x + y * y + z * z;
        if (lenSq != inv) {
            if (lenSq <= 0.0f) {
                u32 bits = 0x7f800000;
                inv = *(hkReal*)&bits;
            } else {
                hkReal r = (hkReal)__frsqrte(lenSq);
                inv = (0.5f * r) * (3.0f - r * (lenSq * r));
            }
        }
        mul4(inv);
#else
        mul4(lengthInverse3());
#endif
    }

    // Transforms by a rigid transform / rotation. Asm-verified in src/havok/hkVector4.cpp (once matched).
    // setTransformedPos: this = R * v + t.   setRotatedDir: this = R * v.
    void setTransformedPos(const hkTransform& t, const hkVector4& v);
    void setTransformedInversePos(const hkTransform& t, const hkVector4& v);
    // Inline form of setTransformedPos (same body); defined in hkTransform.h. Inlined by the sphere agents.
    inline void _setTransformedPos(const hkTransform& t, const hkVector4& v);
    // Inline form of setTransformedInversePos (same body); defined in hkTransform.h. Inlined by the sphere agents.
    inline void _setTransformedInversePos(const hkTransform& t, const hkVector4& v);
    void setRotatedDir(const hkRotation& r, const hkVector4& v);
    // this = q * v * conjugate(q) (weak copy in hkFootPlacementIkSolver.o).
    void setRotatedDir(const hkQuaternion& q, const hkVector4& v);
    // Inline forms of the quaternion rotations; defined in hkQuaternion.h.
    inline void _setRotatedDir(const hkQuaternion& q, const hkVector4& v);
    inline void _setRotatedInverseDir(const hkQuaternion& q, const hkVector4& v);
    // Inline form of setReciprocal4 (the same body as its out-of-line copy in hkRigidMotionUtil.o; inlined by
    // hkQsTransform::setInverse).
    void _setReciprocal4(const hkVector4& a) {
        const hkReal one = 1.0f;
        x = one / a.x;
        y = one / a.y;
        z = one / a.z;
        if (a.w != 0.0f) {
            w = one / a.w;
        } else {
            w = one;
        }
    }
    // this = a + b * c, lane order x..w.
    void setAddMul4(const hkVector4& a, const hkVector4& b, const hkVector4& c) {
        x = a.x + b.x * c.x;
        y = a.y + b.y * c.y;
        z = a.z + b.z * c.z;
        w = a.w + b.w * c.w;
    }
    // this += a * b, lane order x..w.
    void addMul4(const hkVector4& a, const hkVector4& b) {
        x += a.x * b.x;
        y += a.y * b.y;
        z += a.z * b.z;
        w += a.w * b.w;
    }
    void setRotatedInverseDir(const hkRotation& r, const hkVector4& v);
    // Column-major product: this = m.col0 * v.x + m.col1 * v.y + m.col2 * v.z, w = 0. The inline behind
    // setRotatedDir (byte-identical); defined in hkRotation.h. hkSolver.cpp defines HK_VECTOR4_OUTLINE_SETMUL3
    // to keep its out-of-line weak copy until the solver functions that fail to inline it are decompiled.
    // this = R * v, w = 0. Named by its weak out-of-line copy in hkGenericConstraintData; defined in hkRotation.h.
    inline void _setRotatedDir(const hkRotation& r, const hkVector4& v);
    // this = R^T * v (each lane is v dotted with one column), w = 0. Named by its weak out-of-line copy in
    // hkBoxBoxCollisionDetection; defined in hkRotation.h.
    inline void _setRotatedInverseDir(const hkRotation& r, const hkVector4& v);
#ifdef HK_VECTOR4_OUTLINE_SETMUL3
    void _setMul3(const hkRotation& m, const hkVector4& v);
#else
    inline void _setMul3(const hkRotation& m, const hkVector4& v);
#endif
} __attribute__((aligned(16)));

// The zero vector (hkVector4.cpp); setLinearVelocity(hkVector4::getZero()) style callers read it directly.
extern hkVector4 hkVector4Zero;

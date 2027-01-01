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

// HYPOTHESIS: the hardware estimate comes through an inline of its own (the name is ours).
static inline double hkVector4_frsqrte(hkReal x) { return __frsqrte(x); }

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
    hkReal r = (hkReal)hkVector4_frsqrte(x);
    return (0.5f * r) * -(r * (x * r) - 3.0f);
#endif
}

// The same reciprocal square root with the estimate kept in a double local before it is rounded: the form inlined by
// hkVector4::lengthInverse3 and hkSweptTransformUtil::_stepMotionState. HYPOTHESIS: a second helper; the name is ours.
static inline hkReal hkVector4_sqrtInverseEstimate(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// 16-byte aligned 4-float vector (x, y, z, w). Layout from the hk*Class reflection units.
// Member names are the usual Havok names for x/y/z/w (HYPOTHESIS: the original names are not in the image).
// MATCH-ONLY: taking the lane through an inline gives the registers of the weak setAbs4 copy.
inline hkReal hkAbsLane(hkReal v) {
    return (hkReal)fabs(v);
}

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
        hkReal fx = hkAbsLane(a.x);
        hkReal fy = hkAbsLane(a.y);
        hkReal fz = hkAbsLane(a.z);
        hkReal fw = hkAbsLane(a.w);
        x = fx;
        y = fy;
        z = fz;
        w = fw;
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
#ifdef HK_VECTOR4_SUB4_BY_INDEX
    // MATCH-ONLY: the lanes through operator()(int). Same difference; opt-in per unit.
    void setSub4(const hkVector4& a, const hkVector4& b) { x = a(0) - b(0); y = a(1) - b(1); z = a(2) - b(2); w = a(3) - b(3); }
#else
    void setSub4(const hkVector4& a, const hkVector4& b) { x = a.x - b.x; y = a.y - b.y; z = a.z - b.z; w = a.w - b.w; }
#endif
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
#ifdef HK_VECTOR4_CROSS_BY_INDEX
        // MATCH-ONLY: the lanes read through operator()(int), like dot3Lanes. Same product; opt-in per unit.
        hkReal nx = a(1) * b(2) - a(2) * b(1);
        hkReal ny = a(2) * b(0) - a(0) * b(2);
        hkReal nz = a(0) * b(1) - a(1) * b(0);
#else
        hkReal nx = a.y * b.z - a.z * b.y;
        hkReal ny = a.z * b.x - a.x * b.z;
        hkReal nz = a.x * b.y - a.y * b.x;
#endif
        set(nx, ny, nz, 0.0f);
    }
    // TODO: clean up: the same product with each lane passed straight to set(). Some near-miss callers (hkMatrix3's
    // inverses, the atom builders) come closer with it than with setCross; the image only proves setCross above.
    void setCrossLegacy(const hkVector4& a, const hkVector4& b) {
        set(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x, 0.0f);
    }
    // TODO: clean up: the same product stored lane by lane, for the near-miss callers that come closer with it
    // (hkReportContactMgr, hkQsTransform, hkJacobianBuilder).
    void setCrossLanes(const hkVector4& a, const hkVector4& b) {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
        w = 0.0f;
    }
#ifdef HK_VECTOR4_LANE_VARIANTS
    // HYPOTHESIS: the math with every lane, read or written, through operator()(int); opt-in per unit. The convex
    // units that define the macro only match with these forms, next to the plain ones above.
    void setSub4Lanes(const hkVector4& a, const hkVector4& b) {
        (*this)(0) = a(0) - b(0);
        (*this)(1) = a(1) - b(1);
        (*this)(2) = a(2) - b(2);
        (*this)(3) = a(3) - b(3);
    }
    void setCrossByLane(const hkVector4& a, const hkVector4& b) {
        (*this)(0) = a(1) * b(2) - a(2) * b(1);
        (*this)(1) = a(2) * b(0) - a(0) * b(2);
        (*this)(2) = a(0) * b(1) - a(1) * b(0);
        (*this)(3) = 0.0f;
    }
    void mul4Lanes(hkReal s) {
        (*this)(0) *= s;
        (*this)(1) *= s;
        (*this)(2) *= s;
        (*this)(3) *= s;
    }
    void setAllLanes(hkSimdReal v) {
        (*this)(0) = v;
        (*this)(1) = v;
        (*this)(2) = v;
        (*this)(3) = v;
    }
    // Each lane is stored before the next one is read.
    void setAbs4Lanes(const hkVector4& a) {
        x = hkAbsLane(a.x);
        y = hkAbsLane(a.y);
        z = hkAbsLane(a.z);
        w = hkAbsLane(a.w);
    }
#endif
    // In place, lane order x..w (the out-of-line weak copy in hkSimpleContactConstraintInfo loads x first).
    void mul4(hkReal s) {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
    }
    void add4(const hkVector4& a) {
#ifdef HK_VECTOR4_ADD4_BY_INDEX
        // MATCH-ONLY: the lanes through operator()(int). Same sum; opt-in per unit.
        (*this)(0) += a(0);
        (*this)(1) += a(1);
        (*this)(2) += a(2);
        (*this)(3) += a(3);
#elif defined(HK_VECTOR4_ADD4_ARG_BY_INDEX)
        // MATCH-ONLY: only the argument's lanes through operator()(int).
        x += a(0);
        y += a(1);
        z += a(2);
        w += a(3);
#else
        x += a.x;
        y += a.y;
        z += a.z;
        w += a.w;
#endif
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
    // HYPOTHESIS: the solver sums three indexed lanes with an hkSimdReal result.
    hkSimdReal horizontalAdd3() const { return ((*this)(0) + (*this)(1)) + (*this)(2); }
    hkReal dot3(const hkVector4& a) const { return x * a.x + y * a.y + z * a.z; }
    // dot3 read through the const element accessor and returned as hkSimdReal. HYPOTHESIS: a second form of the same
    // product, name ours. BYTES: hkMatrix3::invert and the weak hkQuaternion::setMul in hkPoweredChainData match only
    // with this form (accessor and return type together); other units match only with dot3 above.
    hkSimdReal dot3Lanes(const hkVector4& a) const {
        return (*this)(0) * a(0) + (*this)(1) * a(1) + (*this)(2) * a(2);
    }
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
#ifdef HK_VECTOR4_LENGTH_SQUARED_DOT3
    // BYTES: the contact builder emits the out-of-line dot product with lengthSquared3, before normalize3.
    hkSimdReal lengthSquared3() const { return dot3(*this); }
#else
    hkSimdReal lengthSquared3() const { return x * x + y * y + z * z; }
#endif
    hkSimdReal lengthSquared4() const { return x * x + y * y + z * z + w * w; }
    // 1 / (approximate reciprocal square root): the out-of-line copy in hkSimpleContactConstraintInfo.o.
#ifdef HK_SIMULATION_OUTLINE_VECTOR_LENGTH
    // BYTES: hkSimulation uses the contact builder's copies without emitting their constants here.
    hkSimdReal length3() const;
#else
    hkSimdReal length3() const { return 1.0f / hkVector4_sqrtInverse(lengthSquared3()); }
#endif
    // 1 / length3 by the estimate and one Newton step, 0 for a zero vector. BYTES: the estimate stays a double local
    // here (hkVector4_sqrtInverse rounds it at once). HYPOTHESIS: the name (public Havok SDK).
    hkReal lengthInverse3() const {
        hkReal lenSq = lengthSquared3();
        if (lenSq) {
            return hkVector4_sqrtInverseEstimate(lenSq);
        }
        return 0.0f;
    }
    // All four lanes are scaled; a zero vector stays zero (out-of-line copy in hkSimpleContactConstraintInfo.o).
#ifdef HK_SIMULATION_OUTLINE_VECTOR_LENGTH
    void normalize3();
#else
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
#endif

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
        x = 1.0f / a.x;
        y = 1.0f / a.y;
        z = 1.0f / a.z;
        if (a.w != 0.0f) {
            w = 1.0f / a.w;
        } else {
            w = 1.0f;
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

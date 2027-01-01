#pragma once

#include <havok/hkVector4.h>

// Unit quaternion stored as (x, y, z, w) in m_vec.
struct hkQuaternion {
    hkVector4 m_vec; // 0x00

    hkQuaternion() {}
#ifdef HK_QUATERNION_INLINE_COPY
    // BYTES: hkSimulation emits the copy with the accessors used by processAgentsOfEntities.
    hkQuaternion(const hkQuaternion& q) : m_vec(q.m_vec) {}
#endif
    hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w) { m_vec.set(x, y, z, w); }
    // Out of line (hkSimulation.o): rotation by angle around axis.
#ifdef HK_QUATERNION_AXIS_ANGLE_INLINE
    // BYTES: opt-in; the coin of the coin shooter calls setAxisAngle directly, with the constructor expanded in place.
    hkQuaternion(const hkVector4& axis, hkReal angle) { setAxisAngle(axis, angle); }
#else
    hkQuaternion(const hkVector4& axis, hkReal angle);
#endif

    // HYPOTHESIS: conversion from a rotation matrix (hkMathUtil builds its quaternion as a temporary with it).
    explicit hkQuaternion(const hkRotation& r) { set(r); }

    void setIdentity() { m_vec.set(0.0f, 0.0f, 0.0f, 1.0f); }
    void setAxisAngle(const hkVector4& axis, hkReal angle);
    // Builds the quaternion from a rotation matrix (calls hkQuadReal::quaternionFromRotatation).
    void set(const hkRotation& r);
    void setFlippedRotation(const hkQuaternion& q);
    // The shortest rotation from "from" to "to", scaled down by gain (weak copy in hkTwoJointsIkSolver.o).
    void setShortestRotationDamped(hkReal gain, const hkVector4& from, const hkVector4& to);
    // this = conjugate(q0) * q1 (out of line in hkSimulation.o).
    void setInverseMul(const hkQuaternion& q0, const hkQuaternion& q1);
    // Scales to unit length; defined in src/havok/hkFootPlacementIkSolver.cpp.
    void normalize();
    // Quaternion product this = q0 * q1: imaginary part q0 x q1 + q0.w * q1 + q1.w * q0, real part
    // q0.w * q1.w - q0 . q1. HYPOTHESIS: the exact statement form. The dead w lane of the temporary comes from
    // hkTransformAgent::processCollision; the opt-in body from the weak copy in hkPoweredChainData (exact with it).
    // The real part. HYPOTHESIS: the accessor and its name.
    hkReal getReal() const { return m_vec.w; }
    void setMul(const hkQuaternion& q0, const hkQuaternion& q1) {
#ifdef HK_QUATERNION_SETMUL_REAL_REFS
        // BYTES: opt-in; hkQsTransform::setMul, the weak copy in hkPoweredChainData, both copies in hkRigidMotionUtil
        // (hkLookAtIkSolver has a variant of its own).
        hkVector4 vec;
        vec.setCross(q0.m_vec, q1.m_vec);
        vec.addMul4(q0.getReal(), q1.m_vec);
        vec.addMul4(q1.getReal(), q0.m_vec);
        const hkReal w = q0.getReal() * q1.getReal() - q0.m_vec.dot3Lanes(q1.m_vec);
#else
        // TODO: clean up: the near-miss hkTransformAgent::processCollision still scores higher with this form.
        const hkVector4& rI = q0.m_vec;
        const hkVector4& qI = q1.m_vec;
        hkVector4 vec;
        vec.setCross(rI, qI);
        const hkReal rR = q0.m_vec.w;
        const hkReal qR = q1.m_vec.w;
        vec.addMul4(q0.getReal(), qI);
        vec.addMul4(q1.getReal(), rI);
        const hkReal w = rR * qR - rI.dot3(qI);
#endif
        m_vec = vec;
        m_vec.w = w;
    }
};

// Helper class from the symbol names (hkQuadReal__quaternionFromRotatation); also the plain 4-float constant type.
struct hkQuadReal {
    hkReal x, y, z, w;

    static void quaternionFromRotatation(hkQuaternion* out, const hkRotation& r);
} __attribute__((aligned(16)));

// (-0.5, -0.5, -0.5, -0.5) at 0x8040F870, read by the inline quaternion rotations (hkQsTransform, the IK solvers).
// HYPOTHESIS: the name and the owning unit (hkMathTypes.cpp; the only quad constant the linker kept).
extern const hkQuadReal hkQuadRealMinusHalf;

// TODO: clean up: the cross product form of _setRotatedDir. Every unit uses setCross now;
// hkFootPlacementIkSolver still names it before the include.
#ifndef HK_QUATERNION_ROTATED_DIR_CROSS
#define HK_QUATERNION_ROTATED_DIR_CROSS setCross
#endif

// this = q * v * conjugate(q): 2 * ((w*w - 1/2) v + (q.v) q + w (q x v)), all four lanes (the weak copy in
// hkFootPlacementIkSolver.o; inlined by hkLookAtIkSolver).
// MATCH-ONLY opt-in: HK_QUATERNION_ROTATED_DIR_OUT_OF_LINE makes this body the out-of-line setRotatedDir (hkFootPlacementIkSolver).
#ifdef HK_QUATERNION_ROTATED_DIR_OUT_OF_LINE
void hkVector4::setRotatedDir(const hkQuaternion& quat, const hkVector4& direction) {
#else
inline void hkVector4::_setRotatedDir(const hkQuaternion& quat, const hkVector4& direction) {
#endif
    hkVector4 minusHalf;
    minusHalf = reinterpret_cast<const hkVector4&>(hkQuadRealMinusHalf);
    hkVector4 qreal;
    qreal.setAll(quat.m_vec.w);
    hkVector4 q2minus1;
    q2minus1.setAddMul4(minusHalf, qreal, qreal);
    hkVector4 ret;
    ret.setMul4(direction, q2minus1);
#if defined(HK_QUATERNION_ROTATED_DIR_OUT_OF_LINE) || defined(HK_VECTOR4_CROSS_BY_INDEX)
    // The dot product is read by index in the units that read the cross product by index (hkQsTransform::setMul).
    const hkVector4& imag = quat.m_vec;
    const hkReal imagDotDir = quat.m_vec.dot3Lanes(direction);
    ret.addMul4(imagDotDir, imag);
#else
    const hkReal imagDotDir = quat.m_vec.dot3(direction);
    ret.addMul4(imagDotDir, quat.m_vec);
#endif
    hkVector4 imagCrossDir;
    imagCrossDir.HK_QUATERNION_ROTATED_DIR_CROSS(quat.m_vec, direction);
    ret.addMul4(imagCrossDir, qreal);
    setAdd4(ret, ret);
}

// this = conjugate(q) * v * q: as _setRotatedDir with the cross product reversed (inlined by hkQsTransform::setInverse).
inline void hkVector4::_setRotatedInverseDir(const hkQuaternion& quat, const hkVector4& direction) {
    hkVector4 minusHalf;
    minusHalf = reinterpret_cast<const hkVector4&>(hkQuadRealMinusHalf);
    hkVector4 qreal;
    qreal.setAll(quat.m_vec.w);
    hkVector4 q2minus1;
    q2minus1.setAddMul4(minusHalf, qreal, qreal);
    hkVector4 ret;
    ret.setMul4(direction, q2minus1);
    const hkReal imagDotDir = quat.m_vec.dot3Lanes(direction);
    ret.addMul4(imagDotDir, quat.m_vec);
    hkVector4 imagCrossDir;
    imagCrossDir.setCross(direction, quat.m_vec);
    ret.addMul4(imagCrossDir, qreal);
    setAdd4(ret, ret);
}

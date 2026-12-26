#pragma once

#include <havok/hkVector4.h>

// Unit quaternion stored as (x, y, z, w) in m_vec.
struct hkQuaternion {
    hkVector4 m_vec; // 0x00

    hkQuaternion() {}
    hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w) { m_vec.set(x, y, z, w); }
    // Out of line (hkSimulation.o): rotation by angle around axis.
#ifdef HK_QUATERNION_AXIS_ANGLE_INLINE
    // BYTES: opt-in; the coin of the coin shooter calls setAxisAngle directly, with the constructor expanded in place.
    hkQuaternion(const hkVector4& axis, hkReal angle) { setAxisAngle(axis, angle); }
#else
    hkQuaternion(const hkVector4& axis, hkReal angle);
#endif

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
    // hkTransformAgent::processCollision; the reference views and the late real-part locals from the weak copy in
    // hkPoweredChainData (82.8; left: the 0.0f load before the real parts).
    void setMul(const hkQuaternion& q0, const hkQuaternion& q1) {
        const hkVector4& rI = q0.m_vec;
        const hkVector4& qI = q1.m_vec;
        hkVector4 vec;
        vec.setCross(rI, qI);
        const hkReal rR = q0.m_vec.w;
        const hkReal qR = q1.m_vec.w;
        vec.addMul4(rR, qI);
        vec.addMul4(qR, rI);
        const hkReal w = rR * qR - rI.dot3(qI);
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

// this = q * v * conjugate(q): 2 * ((w*w - 1/2) v + (q.v) q + w (q x v)), all four lanes (the weak copy in
// hkFootPlacementIkSolver.o; inlined by hkLookAtIkSolver).
inline void hkVector4::_setRotatedDir(const hkQuaternion& quat, const hkVector4& direction) {
    hkVector4 minusHalf;
    minusHalf = reinterpret_cast<const hkVector4&>(hkQuadRealMinusHalf);
    hkVector4 qreal;
    qreal.setAll(quat.m_vec.w);
    hkVector4 q2minus1;
    q2minus1.setAddMul4(minusHalf, qreal, qreal);
    hkVector4 ret;
    ret.setMul4(direction, q2minus1);
    const hkReal imagDotDir = quat.m_vec.dot3(direction);
    ret.addMul4(imagDotDir, quat.m_vec);
    hkVector4 imagCrossDir;
    imagCrossDir.setCross(quat.m_vec, direction);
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
    const hkReal imagDotDir = quat.m_vec.dot3(direction);
    hkVector4 ret;
    ret.setMul4(direction, q2minus1);
    ret.addMul4(imagDotDir, quat.m_vec);
    hkVector4 imagCrossDir;
    imagCrossDir.setCross(direction, quat.m_vec);
    ret.addMul4(imagCrossDir, qreal);
    setAdd4(ret, ret);
}

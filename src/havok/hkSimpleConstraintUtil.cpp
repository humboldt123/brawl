// Havok translation unit hkSimpleConstraintUtil.o (main.dol 0x80295788-0x80296734).
// Functions in address order:
//   0x80295788  1884  hkSimpleConstraintUtil_InitInfo
//   0x80295EE4   604  hkSimpleConstraintUtil_applyImpulse
//   0x80296140   512  hkSimpleConstraintUtil_getPointVelocity
//   0x80296340  1012  hkSimpleConstraintUtil_Collide

#define HK_MATRIX3_MUL_BY_COLUMN // MATCH-ONLY: both inline matrix products in InitInfo.
#define HK_ROTATED_DIR_BY_INDEX_X_FIRST // MATCH-ONLY: lane order in hkSimpleConstraintUtil_applyImpulse.
#include <havok/hkSimpleConstraintUtil.h>
#include <havok/hkMath.h>
#include <havok/hkJacobianRowUtil.h>

// Collide calls applyImpulse and getPointVelocity out of line.
#pragma auto_inline off

// HYPOTHESIS: Havok's inverse of a symmetric matrix from its cofactor columns; eps^3 keeps the determinant from being 0.
static inline void hkSimpleConstraint_invertSymmetric(const hkMatrix3& in, hkReal eps, hkMatrix3& out) {
    hkVector4 r0;
    hkSetCrossByIndex(r0, in.m_col1, in.m_col2);
    hkVector4 r1;
    hkSetCrossByIndex(r1, in.m_col2, in.m_col0);
    hkVector4 r2;
    hkSetCrossByIndex(r2, in.m_col0, in.m_col1);

    hkReal det = eps * eps * eps + in.m_col0.dot3(r0);
    hkReal invDet = 1.0f / det;
    out.m_col0.setMul4(invDet, r0);
    out.m_col1.setMul4(invDet, r1);
    out.m_col2.setMul4(invDet, r2);
}

// HYPOTHESIS: Havok's hkAddByteOffset(base, i * sizeof(T)) on the body array, as an inline of its own (the target adds the
// byte offset to the base once per pass instead of stepping a pointer).
static inline hkSimpleConstraintInfoBodyInfo& hkSimpleConstraint_getBodyInfo(hkSimpleConstraintInfo& info, int i) {
    return *(hkSimpleConstraintInfoBodyInfo*)((char*)info.m_bodyInfo + i * sizeof(hkSimpleConstraintInfoBodyInfo));
}

// Map name hkSimpleConstraintUtil_InitInfo: the Jacobians of both bodies for the constraint frame `base`, the inverse
// mass matrix in that frame (m_invMassMatrix, with 1 / m00 in col0.w and 1 / det of the y/z block in col1.w) and its
// inverse (m_massMatrix).
void hkSimpleConstraintUtil_InitInfo(const hkSimpleConstraintInfoInitInput& inA, const hkSimpleConstraintInfoInitInput& inB,
                                     const hkMatrix3& base, hkSimpleConstraintInfo& info) {
    hkReal invMassSum = inA.m_invMass + inB.m_invMass;
    info.m_invMassMatrix.setDiagonal(invMassSum, invMassSum, invMassSum);
    info.m_base = *(const hkRotation*)&base;
    const hkSimpleConstraintInfoInitInput* in = &inA;
    for (int i = 0; i < 2; i++) {
        hkSimpleConstraintInfoBodyInfo& bi = hkSimpleConstraint_getBodyInfo(info, i);
        bi.m_jacT.m_col0.setCross(in->m_massRelPos, base.m_col0);
        bi.m_jacT.m_col1.setCross(in->m_massRelPos, base.m_col1);
        bi.m_jacT.m_col2.setCross(in->m_massRelPos, base.m_col2);
        bi.m_invIjac._setMul(in->m_invInertia, bi.m_jacT);
        hkReal t;
        t = bi.m_jacT.m_col1.x;
        bi.m_jacT.m_col1.x = bi.m_jacT.m_col0.y;
        bi.m_jacT.m_col0.y = t;
        t = bi.m_jacT.m_col2.x;
        bi.m_jacT.m_col2.x = bi.m_jacT.m_col0.z;
        bi.m_jacT.m_col0.z = t;
        t = bi.m_jacT.m_col2.y;
        bi.m_jacT.m_col2.y = bi.m_jacT.m_col1.z;
        bi.m_jacT.m_col1.z = t;
        hkMatrix3 tmp;
        tmp._setMul(bi.m_jacT, bi.m_invIjac);
        info.m_invMassMatrix.m_col0.add4(tmp.m_col0);
        info.m_invMassMatrix.m_col1.add4(tmp.m_col1);
        info.m_invMassMatrix.m_col2.add4(tmp.m_col2);
        bi.m_invMass = in->m_invMass;
        bi.m_mass = 1.0f / (bi.m_invMass + 1.1920929e-07f);
        in = &inB;
    }
    hkSimpleConstraint_invertSymmetric(info.m_invMassMatrix, 1.1920929e-07f, info.m_massMatrix);
    hkMatrix3& m = info.m_invMassMatrix;
    m.m_col0.w = 1.0f / (1.1920929e-07f + m.m_col0.x);
    hkReal d1 = m.m_col1.y * m.m_col2.z - m.m_col2.y * m.m_col1.z;
    m.m_col1.w = 1.0f / (1.1920929e-07f + d1);
}

// Map name hkSimpleConstraintUtil_applyImpulse. The impulse is given in the constraint frame (m_base).
void hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& bodyA,
                                         hkBodyVelocity& bodyB) {
    hkVector4 worldImpulse;
    hkSetRotatedDirByIndex(worldImpulse, info.m_base, impulse);
    hkSimdReal invMassA = info.m_bodyInfo[0].m_invMass;
    bodyA.m_linear.addMul4(invMassA, worldImpulse);
    hkSimdReal invMassB = info.m_bodyInfo[1].m_invMass;
    bodyB.m_linear.subMul4(invMassB, worldImpulse);
    hkVector4 angA;
    hkSetRotatedDirByIndex(angA, info.m_bodyInfo[0].m_invIjac, impulse);
    bodyA.m_angular.add4(angA);
    hkVector4 angB;
    hkSetRotatedDirByIndex(angB, info.m_bodyInfo[1].m_invIjac, impulse);
    bodyB.m_angular.sub4(angB);
    bodyA.m_angular.w = 0.0f;
    bodyB.m_angular.w = 0.0f;
    bodyA.m_linear.w = 0.0f;
    bodyB.m_linear.w = 0.0f;
}

// Map name hkSimpleConstraintUtil_getPointVelocity: relative velocity of the two bodies at the constraint point, in the
// constraint frame.
void hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& bodyA, hkBodyVelocity& bodyB,
                                             hkVector4& out) {
    const hkRotation& jacA = info.m_bodyInfo[0].m_jacT;
    const hkRotation& jacB = info.m_bodyInfo[1].m_jacT;
    const hkVector4& angVelA = bodyA.m_angular;
    const hkVector4& angVelB = bodyB.m_angular;
    hkVector4 angular;
    angular._setMul3(jacA, angVelA);
    hkVector4 angB;
    angB._setMul3(jacB, angVelB);
    hkVector4 linear;
    linear.setSub4(bodyA.m_linear, bodyB.m_linear);
    angular.sub4(angB);
    linear._setRotatedInverseDir(info.m_base, linear);
    out.setAdd4(angular, linear);
}

// Map name hkSimpleConstraintUtil_Collide: one collision response along the constraint frame's x axis (normal) with a
// friction cone on y / z. Returns the normal impulse applied.
hkReal hkSimpleConstraintUtil_Collide(const hkSimpleConstraintInfo& info, const hkSimpleConstraintUtilCollideParams& params,
                                      hkBodyVelocity& bodyA, hkBodyVelocity& bodyB) {
    hkVector4 vel;
    hkSimpleConstraintUtil_getPointVelocity(info, bodyA, bodyB, vel);
    if (vel.x > params.m_maxApproachSpeed) {
        vel.x = params.m_maxApproachSpeed;
        if (vel.x >= params.m_extraSeparatingVelocity) {
            return 0.0f;
        }
    }
    vel.setNeg4(vel);
    vel.x *= 1.0f + params.m_restitution;
    vel.x += params.m_extraSeparatingVelocity;

    hkVector4 impulse;
    impulse._setMul3(*(const hkRotation*)&info.m_massMatrix, vel);
    hkVector4 sq;
    sq.setMul4(impulse, impulse);
    hkReal maxSq = params.m_friction * params.m_friction * sq.getSimdAt(0);
    if (sq.y + sq.z > maxSq) {
        hkReal velSq = vel.y * vel.y + vel.z * vel.z;
        impulse.setZero4();
        hkReal t = info.m_invMassMatrix.m_col0.getSimdAt(3) * vel.getSimdAt(0);
        impulse.x += t;
        vel.subMul4(t, info.m_invMassMatrix.m_col0);
        hkReal velY = vel.y;
        hkReal velZ = vel.z;
        const hkMatrix3& m = info.m_invMassMatrix;
        // Both tangent rows subtract the same rounded product (the z velocity in each).
        hkSimdReal crossTerm = velZ * m.m_col2.y;
        const hkReal invDet = m.m_col1.getSimdAt(3);
        hkReal y = invDet * (velY * m.m_col1.getSimdAt(1) - crossTerm);
        hkReal z = invDet * (velZ * m.m_col2.z - crossTerm);
        hkReal lenSq = y * y + z * z;
        hkSimdReal maxImpulse = params.m_friction * impulse.x;
        maxSq = maxImpulse * maxImpulse;
        if (lenSq > maxSq) {
            hkReal f = 1.0f / hkVector4_sqrtInverse(maxSq / lenSq);
            y *= f;
            z *= f;
        }
        impulse.y = y;
        impulse.z = z;
        vel.subMul4(y, info.m_invMassMatrix.m_col1);
        vel.subMul4(z, info.m_invMassMatrix.m_col2);
        hkReal correction = info.m_invMassMatrix.m_col0.getSimdAt(3) * vel.getSimdAt(0);
        hkReal extra;
        if (0.0f > correction) {
            extra = 0.0f;
        } else {
            extra = correction;
        }
        impulse.x += extra;
        vel.subMul4(extra, info.m_invMassMatrix.m_col0);
        hkReal restSq = vel.y * vel.y + vel.z * vel.z;
        restSq = (restSq < velSq) ? restSq : velSq;
        hkReal restVel = hkVector4_sqrtEstimate(restSq);
        hkReal mass = info.m_invMassMatrix.m_col0.getSimdAt(3);
        impulse.x += mass * restVel * params.m_rollingFriction;
    }
    hkSimpleConstraintUtil_applyImpulse(info, impulse, bodyA, bodyB);
    return impulse.x;
}

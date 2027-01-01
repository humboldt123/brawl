#pragma once

// Inline helpers of the one-dimensional Jacobian row builders (hk1dBilateralConstraintBuildJacobian.o,
// hkBuildJacobianFromAtoms.o): the row layouts and the core-frame / diagonal computations they share.

#include <havok/hkVector4ByIndex.h>
#include <havok/hkVector4.h>
#include <havok/hkRotation.h>
#include <havok/hkVelocityAccumulator.h>

// Two-angular Jacobian row (0x20 bytes): the angular parts for body A and B; the w lanes hold the inverse of the
// Jacobian diagonal and the right-hand side. HYPOTHESIS: member names (Havok 4 hk2AngJacobian).
struct hk2AngJacobianRow {
    hkVector4 m_angular[2]; // 0x00

    hkReal& getInvJacDiag() { return m_angular[0].w; }
    hkReal& getRhs() { return m_angular[1].w; }
};

static inline const hkRotation& hkCoreFromWorld(const hkVelocityAccumulator* acc) {
    return *(const hkRotation*)&acc->unk50;
}

// Squared angular parts weighted by the bodies' inverse inertias, summed over x, y and z.
static inline void hkGetAngularDiag(const hk2AngJacobianRow& jac, const hkVelocityAccumulator* bodyA,
                                    const hkVelocityAccumulator* bodyB, hkSimdReal& diag) {
    hkVector4 a;
    a.setMul4(jac.m_angular[0], jac.m_angular[0]);
    hkVector4 b;
    b.setMul4(jac.m_angular[1], jac.m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    diag = a.z + (a.x + a.y);
}

// The same diagonal with the B product formed first, as the angular limit and angular friction rows inline it
// (the temporaries' stack slots and schedule follow). HYPOTHESIS: a separate Havok inline.
static inline hkSimdReal hkGetAngularDiagBA(const hkVector4& angA, const hkVector4& angB,
                                            const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB) {
    hkVector4 b;
    b.setMul4(angB, angB);
    hkVector4 a;
    a.setMul4(angA, angA);
    b.setMul4(b, bodyB->unk30);
    a.setMul4(a, bodyA->unk30);
    a.add4(b);
    return a.z + (a.x + a.y);
}

// dst = the negated direction rotated into the body's core frame.
static inline void hkSetNegRotatedDir(hkVector4& dst, const hkVelocityAccumulator* body, const hkVector4& dir) {
    hkVector4 neg;
    neg.setNeg4(dir);
    dst._setRotatedDir(hkCoreFromWorld(body), neg);
}

// One-linear two-angular Jacobian row (0x30 bytes): the linear part (w: the right-hand side), the angular parts
// of body A (w: the inverse of the Jacobian diagonal) and body B (w: the diagonal). HYPOTHESIS: member names
// (Havok 4 hk1Lin2AngJacobian).
struct hk1Lin2AngJacobianRow {
    hkVector4 m_linear0;    // 0x00
    hkVector4 m_angular[2]; // 0x10
};

// Fills the linear part with the constrained direction and the angular parts with the lever arms (pivots minus
// the bodies' centers of mass, 0x40 of the accumulators) crossed with it, in the bodies' core frames.
static inline void hk1Lin2AngSetJacobian(hk1Lin2AngJacobianRow* jac, const hkVector4& pivotA, const hkVector4& pivotB,
                                         const hkVector4& dof,
                                         const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB) {
    jac->m_linear0 = dof;
    hkVector4 relA;
    relA.setSub4(pivotA, bodyA->unk40);
    hkVector4 relB;
    relB.setSub4(pivotB, bodyB->unk40);
    hkVector4 crossA;
    crossA.setCrossLanes(relA, dof);
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = crossA;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), crossA);
    }
    hkVector4 crossB;
    crossB.setCrossLanes(dof, relB);
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1] = crossB;
    } else {
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), crossB);
    }
}

// One linear row between two pivots: the direction, the lever arms crossed with it in the bodies' core frames, the
// diagonal in the second angular part's w, tau over it in the first's, and the scaled pivot distance along the
// direction as the rhs. HYPOTHESIS: the inlined hkJacobianBuilder step (its out-of-line form is not in the binary).
static inline void hkBuildLinearAndRhs(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                    const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& direction,
                                    hk1Lin2AngJacobianRow* jac, hkReal rhsFactor, hkReal tau) {
    hkVector4 relA;
    hkVector4 relB;
    hkVector4 crossA;
    hkVector4 crossB;
    hkVector4 sep;
    jac->m_linear0 = direction;
    relA.setSub4(pivotA, bodyA->unk40);
    relB.setSub4(pivotB, bodyB->unk40);
    crossA.setCross(relA, direction);
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = crossA;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), crossA);
    }
    crossB.setCross(direction, relB);
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1] = crossB;
    } else {
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), crossB);
    }
    hkVector4 b;
    hkVector4 a;
    a.setMul4(jac->m_angular[0], jac->m_angular[0]);
    b.setMul4(jac->m_angular[1], jac->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    hkSimdReal diag;
    hkSimdReal massInv = 1.1920929e-07f + (bodyA->unk30(3) + bodyB->unk30(3));
    hkSimdReal angular = a.z + (a.x + a.y);
    diag = angular + massInv;
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = tau / diag;
    sep.setSub4(pivotB, pivotA);
    hkReal rhs = sep.dot3(direction) * rhsFactor;
    jac->m_linear0.w = rhs;
}

// The Jacobian diagonal: the angular parts squared and weighted by the inverse inertias, plus both inverse masses.
static inline hkSimdReal hk1Lin2AngGetDiag(const hk1Lin2AngJacobianRow* jac, const hkVelocityAccumulator* bodyA,
                                           const hkVelocityAccumulator* bodyB) {
    hkVector4 a;
    a.setMul4(jac->m_angular[0], jac->m_angular[0]);
    hkVector4 b;
    b.setMul4(jac->m_angular[1], jac->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    return a.z + (a.x + a.y) + (1.1920929e-07f + (bodyA->unk30.w + bodyB->unk30.w));
}

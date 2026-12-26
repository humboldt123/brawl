#include <types.h>
// Havok translation unit hk1dBilateralConstraintBuildJacobian.o (main.dol 0x8028D8BC-0x8028F9AC): the
// one-dimensional Jacobian row builders the atom builders of hkBuildJacobianFromAtoms call, and the schema writers
// of the inverse-mass and velocity modifiers. Names from the DebugMode map. Functions in address order:
//   0x8028D8BC     4  hkLoadVelocityAccumulators
//   0x8028D8C0   988  hk1dAngularBilateralConstraintBuildJacobian
//   0x8028DC9C   996  hk1dAngularFrictionBuildJacobian
//   0x8028E080  1060  hk1dLinearFrictionBuildJacobian
//   0x8028E4A4  1092  hk1dLinearBilateralConstraintBuildJacobian
//   0x8028E8E8  1112  hk1dLinearBilateralConstraintUserTauBuildJacobian
//   0x8028ED40  1128  hk1dLinearLimitBuildJacobian
//   0x8028F1A8  1868  hkStabilizedBallSocketConstraintBuildJacobian
//   0x8028F8F4   108  hkSetInvMassBuildJacobian
//   0x8028F960    76  hkAddVelocityBuildJacobian

// The builder steps and hk2AngJacobian::next are inlined in this unit.
#define HK_JACOBIAN_BUILDER_INLINE
#include <havok/hkVector4.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianBuilder.h>
#include <havok/hk2AngJacobian.h>

// Empty on this platform (the chain constraint datas still call it). HYPOTHESIS: parameters.
void hkLoadVelocityAccumulators(const hkConstraintQueryIn& in) {}

// Schema header word: the schema type in the top byte, the schema size in the low half.
struct hkModifierSchemaHeader {
    u32 m_tag; // 0x00
};

// One angular row pair: the angular Jacobians of the perpendicular axis, the rhs from the error axes' dot product,
// then the schema (type 0x0D, 0x0A, size 4). HYPOTHESIS: the roles of the info members (their names do not match
// their use here).
void hk1dAngularBilateralConstraintBuildJacobian(const hk1dAngularBilateralInfo& info, const hkConstraintQueryIn& in,
                                                 hkConstraintQueryOut& out) {
    hkJacobianBuilder* jac = (hkJacobianBuilder*)out.m_jacobians.m_value;
    hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, info.m_perpZeroErrorAxisAinW, jac, in.m_tau);
    hkSimdReal rhs = -info.m_zeroErrorAxisAinW.dot3(info.m_constrainedDofBinW);
    hkModifierSchemaHeader* schema = (hkModifierSchemaHeader*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x0d0a0004;
    out.m_jacobians = (hkJacobianElement*)((hk2AngJacobian*)jac)->next(1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    jac->buildAngularEnd(rhs, in.m_contactRhsScale);
}

// Writes the inverse-mass modifier schema (type 0x10, size 4) and the two bodies' inverse-mass vectors into the
// Jacobian stream. HYPOTHESIS: parameter names; the query input is not read.
void hkSetInvMassBuildJacobian(const hkVector4& invMassA, const hkVector4& invMassB, const hkConstraintQueryIn& in,
                               hkConstraintQueryOut& out) {
    hkReal* jac = (hkReal*)(hkJacobianElement*)out.m_jacobians;
    hkModifierSchemaHeader* schema = (hkModifierSchemaHeader*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x10050004;
    jac[0] = invMassA.x;
    jac[1] = invMassA.y;
    jac[2] = invMassA.z;
    jac[3] = invMassA.w;
    jac[4] = invMassB.x;
    jac[5] = invMassB.y;
    jac[6] = invMassB.z;
    jac[7] = invMassB.w;
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians + 0x20);
}

// Writes the velocity modifier schema (type 0x11, size 4) and the velocity to add into the Jacobian stream.
// HYPOTHESIS: parameter names; the query input is not read.
void hkAddVelocityBuildJacobian(const hkVector4& velocity, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkReal* jac = (hkReal*)(hkJacobianElement*)out.m_jacobians;
    hkModifierSchemaHeader* schema = (hkModifierSchemaHeader*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x11040004;
    jac[0] = velocity.x;
    jac[1] = velocity.y;
    jac[2] = velocity.z;
    jac[3] = velocity.w;
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians + 0x10);
}

#include <havok/hkRotation.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianSchema.h>
#include <havok/hkJacobianRowUtil.h>

// Friction schema of the angular friction rows (0x0C bytes). HYPOTHESIS: member names.
struct hk1dAngularFrictionSchemaData {
    u32 m_tag;                  // 0x00
    hkReal m_virtMassFactor;    // 0x04
    hkReal m_maxFrictionTorque; // 0x08
};

void hk1dAngularFrictionBuildJacobian(const hk1dAngularFrictionInfo& info, const hkConstraintQueryIn& in,
                                      hkConstraintQueryOut& out) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hk1dAngularFrictionSchemaData* schema = (hk1dAngularFrictionSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    const hkVector4* dof = info.m_constrainedDofW;
    const hkSolverResults* results = (const hkSolverResults*)info.m_solverResults;
    for (int i = info.m_numFriction - 1; i >= 0; i--) {
        const hkVelocityAccumulator* bodyB = in.m_bodyB;
        const hkVelocityAccumulator* bodyA = in.m_bodyA;
        if (bodyA->m_matrixIsIdentity) {
            jac->m_angular[0] = *dof;
        } else {
            jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), *dof);
        }
        if (bodyB->m_matrixIsIdentity) {
            jac->m_angular[1].setNeg4(*dof);
        } else {
            hkSetNegRotatedDir(jac->m_angular[1], bodyB, *dof);
        }
        dof++;
        hkSimdReal diag = hkGetAngularDiagBA(jac->m_angular[0], jac->m_angular[1], bodyA, bodyB) + 1.1920929e-07f;
        jac->getInvJacDiag() = 1.0f / diag;
        schema->m_tag = 0x0A0A000C;
        schema->m_maxFrictionTorque = info.m_maxFrictionTorque * in.unk04;
        schema->m_virtMassFactor = 1.0f;
        schema++;
        jac->getRhs() = results->m_internalSolverData * in.m_builderParam;
        results++;
        jac++;
    }
    out.m_jacobians = (hkJacobianElement*)jac;
    out.m_jacobianSchemas = (hkJacobianSchema*)schema;
}

static inline void hk1dLinearBilateralImpl(const hk1dLinearBilateralInfo& info, const hkConstraintQueryIn& in,
                                           hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    const hkVector4& dof = info.m_constrainedDofW;
    hkReal tau = in.m_tau;
    HK_1LIN2ANG_SET_JACOBIAN(jac, info.m_pivotA, info.m_pivotA, dof, bodyA, bodyB);
    // TODO: clean up: an unused pivot difference (pivotA - pivotA) the target computes and spills.
    hkVector4 unused;
    HK_1LIN2ANG_GET_DIAG(diag, jac, bodyA, bodyB);
    unused.setSub4(info.m_pivotA, info.m_pivotA);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = tau / diag;
    hkVector4 sep;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    jac->m_linear0.w = sep.dot3(info.m_constrainedDofW) * in.m_contactRhsScale;
    schema->m_tag = 0x0E090004;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = schema + 1;
}

// Schema of the linear friction row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearFrictionSchemaData {
    u32 m_tag;                 // 0x00
    hkReal m_virtMassFactor;   // 0x04
    hkReal m_maxFrictionForce; // 0x08
};

// hk1dLinearFrictionBuildJacobian (map name). TODO: clean up: rename once the callers use the C++ declaration.
static inline void hk1dLinearFrictionImpl(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hkReal tau = in.m_tau;
    HK_1LIN2ANG_SET_JACOBIAN(jac, info.m_pivot, info.m_pivot, info.m_constrainedDofW, bodyA, bodyB);
    HK_1LIN2ANG_GET_DIAG(diag, jac, bodyA, bodyB);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = tau / diag;
    hk1dLinearFrictionSchemaData* schema = (hk1dLinearFrictionSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x0709000C;
    schema->m_maxFrictionForce = info.m_maxFrictionForce * in.unk04;
    schema->m_virtMassFactor = 1.0f;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    jac->m_linear0.w = ((const hkSolverResults*)info.m_solverResults)->m_internalSolverData * in.m_contactRhsScale;
}

extern "C" void fn_8028E080(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hk1dLinearFrictionImpl(info, in, out);
}

void hk1dLinearBilateralConstraintBuildJacobian(const hk1dLinearBilateralInfo& info, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out) {
    hk1dLinearBilateralImpl(info, in, out);
}

// Input of the soft linear row: the bilateral input plus the user tau and damping (0x38 bytes). HYPOTHESIS: names.
struct hk1dLinearBilateralUserTauInfo : hk1dLinearBilateralInfo {
    hkReal m_tau;     // 0x30
    hkReal m_damping; // 0x34
};

// Schema of the soft linear row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearUserTauSchemaData {
    u32 m_tag;        // 0x00
    hkReal m_tau;     // 0x04
    hkReal m_damping; // 0x08
};

// hk1dLinearBilateralConstraintUserTauBuildJacobian (map name). TODO: clean up: rename once the caller uses the
// C++ declaration.
static inline void hk1dLinearBilateralUserTauImpl(const hk1dLinearBilateralUserTauInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hk1dLinearUserTauSchemaData* schema = (hk1dLinearUserTauSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    HK_1LIN2ANG_SET_JACOBIAN(jac, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, bodyA, bodyB);
    HK_1LIN2ANG_GET_DIAG(diag, jac, bodyA, bodyB);
    hkVector4 sep;
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    jac->m_linear0.w = in.m_contactRhsScale * sep.dot3(info.m_constrainedDofW);
    schema->m_tag = 0x0F09000C;
    schema->m_tau = info.m_tau;
    schema->m_damping = info.m_damping;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}

extern "C" void fn_8028E8E8(const hk1dLinearBilateralUserTauInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hk1dLinearBilateralUserTauImpl(info, in, out);
}

// Schema of the linear limit row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearLimitSchemaData {
    u32 m_tag;     // 0x00
    hkReal m_min;  // 0x04
    hkReal m_max;  // 0x08
};

static inline void hk1dLinearLimitImpl(const hk1dLinearLimitInfo& info, const hkConstraintQueryIn& in,
                                  hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    HK_1LIN2ANG_SET_JACOBIAN(jac, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, bodyA, bodyB);
    HK_1LIN2ANG_GET_DIAG(diag, jac, bodyA, bodyB);
    hkVector4 sep;
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    hkReal factor = in.m_contactRhsScale;
    jac->m_linear0.w = factor * sep.dot3(info.m_constrainedDofW);
    hk1dLinearLimitSchemaData* schema = (hk1dLinearLimitSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x0C09000C;
    schema->m_min = info.m_min * -factor;
    schema->m_max = info.m_max * -factor;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}

void hk1dLinearLimitBuildJacobian(const hk1dLinearLimitInfo& info, const hkConstraintQueryIn& in,
                                  hkConstraintQueryOut& out) {
    hk1dLinearLimitImpl(info, in, out);
}

// The ball-socket builder of hkBuildJacobianFromAtoms.o (three linear rows along the world axes).
extern "C" void fn_80287B04(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out);
extern hkMatrix3 lbl_804864F0; // HYPOTHESIS: the identity matrix (hkMathUtil.cpp)

static inline hkReal hkStabilizedSqrt(hkReal x) {
    return 1.0f / hkVector4_sqrtInverse(x);
}

// hkStabilizedBallSocketConstraintBuildJacobian (map name): the ball-socket rows; when the pivots are further apart
// than maxAllowedErrorDistance (scaled like the rhs), the rows are rebuilt with both pivots pulled towards their
// bodies' centers of mass by the fourth root of the overshoot ratio, and the rhs values are scaled by that root.
// TODO: clean up: C++ linkage (the chain constraint datas call it by this label).
extern "C" void fn_8028F1A8(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out, hkReal maxAllowedErrorDistance) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    fn_80287B04(pivotA, pivotB, in, out);

    hkVector4 rhs;
    rhs.x = jac[0].m_linear0.w;
    rhs.y = jac[1].m_linear0.w;
    rhs.z = jac[2].m_linear0.w;
    hkReal length = rhs.length3();
    hkReal maxLength = maxAllowedErrorDistance * in.m_contactRhsScale;
    if (length > maxLength) {
        hkReal factor = maxLength / length;
        hkReal s = hkStabilizedSqrt(hkStabilizedSqrt(factor));
        hkVector4 newPivotA;
        newPivotA.setInterpolate4(bodyA->unk40, pivotA, s);
        hkVector4 newPivotB;
        newPivotB.setInterpolate4(bodyB->unk40, pivotB, s);

        hkVector4 sep;
        sep.setSub4(newPivotB, newPivotA);
        const hkVector4* axis = &lbl_804864F0.m_col0;
        for (int i = 0; i < 3; i++) {
            hk1Lin2AngSetJacobian(jac, newPivotA, newPivotB, *axis, bodyA, bodyB);
            hkSimdReal diag = hk1Lin2AngGetDiag(jac, bodyA, bodyB);
            jac->m_angular[1].w = diag;
            jac->m_angular[0].w = in.m_tau / diag;
            jac->m_linear0.w = in.m_contactRhsScale * sep.dot3(*axis);
            axis++;
            jac++;
        }
        jac[-3].m_linear0.w = s * rhs.x;
        jac[-2].m_linear0.w = s * rhs.y;
        jac[-1].m_linear0.w = s * rhs.z;
    }
}

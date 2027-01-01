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
// MATCH-ONLY: the vector inlines that read their lanes by index.
#define HK_VECTOR4_CROSS_BY_INDEX
#define HK_VECTOR4_ADD4_ARG_BY_INDEX
#define HK_VECTOR4_SUB4_BY_INDEX
#include <havok/hkVector4.h>
#include <havok/hkMath.h>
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
    hkJacobianBuilder* jac = (hkJacobianBuilder*)out.m_jacobians.m_value;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    const hkVector4* dof = info.m_constrainedDofW;
    const hkSolverResults* results = (const hkSolverResults*)info.m_solverResults;
    for (int i = info.m_numFriction - 1; i >= 0; i--) {
        hk1dAngularFrictionSchemaData* data = (hk1dAngularFrictionSchemaData*)schema;
        hkJacobianBuilder::buildAngularBegin(in.m_bodyA, in.m_bodyB, *dof, jac, 1.0f);
        dof++;
        hkReal maxImpulse = info.m_maxFrictionTorque * in.unk04;
        data->m_tag = 0x0A0A000C;
        data->m_maxFrictionTorque = maxImpulse;
        data->m_virtMassFactor = 1.0f;
        schema = (hkJacobianSchema*)(data + 1);
        jac->buildAngularEnd(results->m_internalSolverData, in.m_builderParam);
        results++;
        jac = (hkJacobianBuilder*)((hk2AngJacobian*)jac)->next(1);
    }
    out.m_jacobians = (hkJacobianElement*)jac;
    out.m_jacobianSchemas = schema;
}

// Schema of the linear friction row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearFrictionSchemaData {
    u32 m_tag;                 // 0x00
    hkReal m_virtMassFactor;   // 0x04
    hkReal m_maxFrictionForce; // 0x08
};

// HYPOTHESIS: the row step of the one-linear two-angular Jacobian (hk1Lin2AngJacobian::next, inlined).
static inline hkJacobianBuilder* hkNextRow(hkJacobianBuilder* jac, int n) { return jac + n; }

// hk1dLinearFrictionBuildJacobian (map name). TODO: clean up: rename once the callers use the C++ declaration.
extern "C" void fn_8028E080(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hkJacobianBuilder* jac = (hkJacobianBuilder*)out.m_jacobians.m_value;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, info.m_pivot, info.m_constrainedDofW, jac, in.m_tau);
    hkReal lastData = ((const hkSolverResults*)info.m_solverResults)->m_internalSolverData;
    hk1dLinearFrictionSchemaData* schema = (hk1dLinearFrictionSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    hkReal maxImpulse = info.m_maxFrictionForce * in.unk04;
    schema->m_tag = 0x0709000C;
    schema->m_maxFrictionForce = maxImpulse;
    schema->m_virtMassFactor = 1.0f;
    out.m_jacobians = (hkJacobianElement*)hkNextRow(jac, 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    jac->m_lastPosition.w = lastData * in.m_contactRhsScale;
}

void hk1dLinearBilateralConstraintBuildJacobian(const hk1dLinearBilateralInfo& info, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    hkModifierSchemaHeader* data = (hkModifierSchemaHeader*)schema;
    hkBuildLinearAndRhs(bodyA, bodyB, info.m_pivotA, info.m_pivotA, info.m_constrainedDofW, jac, in.m_contactRhsScale, in.m_tau);
    hkVector4 sep;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    hkReal rhs = sep.dot3(info.m_constrainedDofW) * in.m_contactRhsScale;
    jac->m_linear0.w = rhs;
    data->m_tag = 0x0E090004;
    jac++;
    out.m_jacobians = (hkJacobianElement*)jac;
    schema = (hkJacobianSchema*)(data + 1);
    out.m_jacobianSchemas = schema;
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
extern "C" void fn_8028E8E8(const hk1dLinearBilateralUserTauInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    hk1dLinearUserTauSchemaData* data = (hk1dLinearUserTauSchemaData*)schema;
    hkBuildLinearAndRhs(bodyA, bodyB, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, jac, in.m_contactRhsScale, 1.0f);
    hkReal tau = info.m_tau;
    hkReal damping = info.m_damping;
    data->m_tag = 0x0F09000C;
    data->m_tau = tau;
    data->m_damping = damping;
    jac++;
    out.m_jacobians = (hkJacobianElement*)jac;
    schema = (hkJacobianSchema*)(data + 1);
    out.m_jacobianSchemas = schema;
}

// Schema of the linear limit row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearLimitSchemaData {
    u32 m_tag;     // 0x00
    hkReal m_min;  // 0x04
    hkReal m_max;  // 0x08
};

void hk1dLinearLimitBuildJacobian(const hk1dLinearLimitInfo& info, const hkConstraintQueryIn& in,
                                  hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkBuildLinearAndRhs(bodyA, bodyB, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, jac, in.m_contactRhsScale, in.m_tau);
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    hk1dLinearLimitSchemaData* data = (hk1dLinearLimitSchemaData*)schema;
    hkReal factor = -in.m_contactRhsScale;
    hkReal scaledMin = info.m_min * factor;
    hkReal scaledMax = info.m_max * factor;
    data->m_tag = 0x0C09000C;
    data->m_min = scaledMin;
    data->m_max = scaledMax;
    jac++;
    out.m_jacobians = (hkJacobianElement*)jac;
    schema = (hkJacobianSchema*)(data + 1);
    out.m_jacobianSchemas = schema;
}

// The ball-socket builder of hkBuildJacobianFromAtoms.o (three linear rows along the world axes).
extern "C" void fn_80287B04(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out);
extern hkMatrix3 lbl_804864F0; // HYPOTHESIS: the identity matrix (hkMathUtil.cpp)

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
    hkReal length = hkVector4_sqrtEstimate(rhs.lengthSquared3());
    hkReal maxLength = maxAllowedErrorDistance * in.m_contactRhsScale;
    if (length > maxLength) {
        hkReal factor = maxLength / length;
        hkReal s = hkVector4_sqrtEstimate(hkVector4_sqrtEstimate(factor));
        hkVector4 newPivotA;
        newPivotA.setInterpolate4(bodyA->unk40, pivotA, s);
        hkVector4 newPivotB;
        newPivotB.setInterpolate4(bodyB->unk40, pivotB, s);

        const hkVector4* axis = &lbl_804864F0.m_col0;
        for (int i = 0; i < 3; i++) {
            hkBuildLinearAndRhs(bodyA, bodyB, newPivotA, newPivotB, *axis, jac, in.m_contactRhsScale, in.m_tau);
            axis++;
            jac++;
        }
        jac[-3].m_linear0.w = s * rhs.x;
        jac[-2].m_linear0.w = s * rhs.y;
        jac[-1].m_linear0.w = s * rhs.z;
    }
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

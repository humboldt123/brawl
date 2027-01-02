#include <types.h>
// Havok translation unit hkBuildJacobianFromAtoms.o (main.dol 0x80287B04-0x8028D8BC): the shared Jacobian helpers,
// the atom-list builder and the jacobian builders of the constraint atoms, each followed by its atom's
// numSolverResults. Names from the DebugMode map. Functions in address order:
//   0x80287B04  1252  hkBallSocketConstraintBuildJacobian
//   0x80287FE8   992  hk1dAngularLimitBuildJacobian
//   0x802883C8   992  _hk1dAngularLimitBuildJacobian
//   0x802887A8   772  hk1dAngularVelocityMotorBeginJacobian
//   0x80288AAC   116  hk1dAngularVelocityMotorCommitJacobian
//   0x80288B20    32  hkReplacePreviousRhs
//   0x80288B40    68  hkBeginConstraints
//   0x80288B84    68  _hkBeginConstraints (out-of-line copy of the inline)
//   0x80288BC8  2708  hkSolverBuildJacobianFromAtomsNotContact
//   0x8028965C   172  hkConstraintQueryIn copy constructor (weak)
//   0x80289708   260  hkTransform copy constructor (weak)
//   0x8028980C     8  hkPadSpu<const hkTransform*>::val (weak)
//   0x80289814     8  hkPadSpu<void*>::val (weak)
//   0x8028981C     8  hkEnum<hkConstraintAtom::AtomType, u16> conversion (weak)
//   0x80289824    32  hkBridgeConstraintAtom::callBridgeFromAtom
//   0x80289844    12  hkBridgeConstraintAtom::numSolverResults
//   0x80289850   940  hkSetLocalTransformsConstraintAtom::setLocalTransformsFromAtom
//   0x80289BFC     8  numSolverResults (hkSetLocalTransformsConstraintAtom)
//   0x80289C04   264  hkSetLocalTranslationsConstraintAtom::setLocalTranslationsFromAtom
//   0x80289D0C     8  numSolverResults (hkSetLocalTranslationsConstraintAtom)
//   0x80289D14   812  hkSetLocalRotationsConstraintAtom::setLocalRotationsFromAtom
//   0x8028A040     8  numSolverResults (hkSetLocalRotationsConstraintAtom)
//   0x8028A048  1252  buildJacobianFromBallSocketAtom
//   0x8028A52C     8  numSolverResults
//   0x8028A534   444  fn_8028A534
//   0x8028A6F0     8  numSolverResults
//   0x8028A6F8   168  hkLinConstraintAtom::buildJacobianFromLinAtom
//   0x8028A7A0     8  numSolverResults
//   0x8028A7A8   184  buildJacobianFromLinSoftAtom
//   0x8028A860     8  numSolverResults
//   0x8028A868   172  hkLinLimitConstraintAtom::buildJacobianFromLinLimitAtom
//   0x8028A914     8  numSolverResults
//   0x8028A91C   204  buildJacobianFromLinFrictionAtom
//   0x8028A9E8    32  hkSkipSolverResults
//   0x8028AA08     8  numSolverResults
//   0x8028AA10   456  buildJacobianFromLinMotorAtom
//   0x8028ABD8     8  numSolverResults
//   0x8028ABE0   320  buildJacobianFrom2dAngAtom
//   0x8028AD20     8  numSolverResults
//   0x8028AD28   268  buildJacobianFromAngAtom (fn_8028AD28 below)
//   0x8028AE34     8  numSolverResults
//   0x8028AE3C   684  buildJacobianFromAngLimitAtom
//   0x8028B0E8     8  numSolverResults
//   0x8028B0F0   568  buildJacobianFromConeLimitAtom
//   0x8028B328     8  numSolverResults
//   0x8028B330   680  bulidJacobianFromTwistLimitAtom
//   0x8028B5D8     8  numSolverResults
//   0x8028B5E0   140  buildJacobianFromAngFrictionAtom
//   0x8028B66C     8  numSolverResults
//   0x8028B674  1620  buildJacobianFromAngMotorAtom
//   0x8028BCC8     8  numSolverResults
//   0x8028BCD0  2472  buildJacobianFromRagdollMotorAtom
//   0x8028C678     8  numSolverResults
//   0x8028C680  2340  buildJacobianFromPulleyAtom
//   0x8028CFA4     8  numSolverResults
//   0x8028CFAC   472  buildJacobianFromSoftContactModifier
//   0x8028D184     8  numSolverResults (hkSoftContactModifierConstraintAtom)
//   0x8028D18C   736  fn_8028D18C
//   0x8028D46C     8  numSolverResults (hkMassChangerModifierConstraintAtom)
//   0x8028D474   340  fn_8028D474
//   0x8028D5C8     8  fn_8028D5C8
//   0x8028D5D0   712  fn_8028D5D0
//   0x8028D898     8  fn_8028D898
//   0x8028D8A0     4  hkEndConstraints
//   0x8028D8A4     8  hkAddByteOffsetCpuPtr<void*> (weak)
//   0x8028D8AC     8  hkAddByteOffsetConst<const hkConstraintAtom> (weak)
//   0x8028D8B4     8  hkPadSpu<void*>::operator= (weak)

#include <havok/hkSetLocalTranslationsConstraintAtom.h>
#include <havok/hkSetLocalRotationsConstraintAtom.h>
#include <havok/hkLinSoftConstraintAtom.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianSchema.h>
#include <havok/hkRotation.h>
#include <havok/hkJacobianRowUtil.h>
#include <havok/hkAgent1nTrack.h> // hkAddByteOffset
// The builder steps and hk2AngJacobian::next are inlined in this unit.
#define HK_JACOBIAN_BUILDER_INLINE
#include <havok/hkJacobianBuilder.h>
#include <havok/hk2AngJacobian.h>

#include <havok/hkSetLocalTransformsConstraintAtom.h>
#include <havok/hkTransform.h>
#include <havok/hkMath.h>
#include <havok/hkMotorBuildJacobian.h>
#include <havok/hkSimpleContactConstraintAtom.h>

// The contact atom's builder (hkSimpleContactConstraintData.o).
void hkSimpleContactConstraintDataBuildJacobian(hkSimpleContactConstraintAtom* atom, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out);
void hkAddVelocityBuildJacobian(const hkVector4& velocity, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Motor schema (type 5, 0x1C bytes). HYPOTHESIS: member names.
struct hkJacobianMotorSchemaData {
    u32 m_tag;         // 0x00
    hkReal m_one;      // 0x04
    hkReal m_tau;      // 0x08
    hkReal m_damping;  // 0x0C
    hkReal m_maxForce; // 0x10
    hkReal m_minForce; // 0x14
    hkReal m_velocity; // 0x18
};

// Header schema written in front of every constraint's rows (type 1, 0x18 bytes). HYPOTHESIS: member names.
struct hkJacobianHeaderSchemaData {
    u32 m_tag;                // 0x00
    int m_jacobianOffset;     // 0x04 the rows' offset from the Jacobian base
    u32 m_accumulatorAOffset; // 0x08
    u32 m_accumulatorBOffset; // 0x0C
    int m_solverResultStride; // 0x10 HYPOTHESIS
    void* m_solverResults;    // 0x14
};

// Byte distance from base to ptr.
static inline int hkGetByteOffsetInt(const void* base, const void* ptr) {
    return (const char*)ptr - (const char*)base;
}

extern hkMatrix3 lbl_804864F0; // HYPOTHESIS: the identity matrix (hkMathUtil.cpp)

// hkBallSocketConstraintBuildJacobian (map name): three linear rows, one per world axis, pulling pivotA and
// pivotB together. TODO: clean up: C++ linkage.
static inline void hkBallSocketBuildJacobianBody(const hkVector4& pivotA, const hkVector4& pivotB,
                                                 const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    const hkVector4* axis = &lbl_804864F0.m_col0;
    for (int i = 0; i < 3; i++) {
        hkBuildLinearAndRhs(bodyA, bodyB, pivotA, pivotB, *axis, jac, in.m_contactRhsScale, in.m_tau);
        axis++;
        jac++;
        schema->m_tag = 0x0E090004;
        schema++;
    }
    out.m_jacobians = (hkJacobianElement*)jac;
    out.m_jacobianSchemas = schema;
}

extern "C" void fn_80287B04(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hkBallSocketBuildJacobianBody(pivotA, pivotB, in, out);
}

// Schema of the angular limit row (0x10 bytes). HYPOTHESIS: member names.
struct hk1dAngularLimitSchemaData {
    u32 m_tag;      // 0x00
    hkReal m_min;   // 0x04
    hkReal m_max;   // 0x08
    hkReal m_tau;   // 0x0C
};

// HYPOTHESIS: compute the two impulse bounds together. MATCH-ONLY: the output references keep
// the bounds in the caller's registers in both the inline and out-of-line angular limit rows.
static inline void hkCalcLimitImpulses(const hk1dAngularLimitInfo& info, hkReal factor, hkReal tau,
                                       hkReal& minImpulse, hkReal& maxImpulse) {
    minImpulse = tau * (info.m_min * factor);
    maxImpulse = tau * (info.m_max * factor);
}

// hkJacobianBuilder::buildAngularBegin as inlined for angular limits in this unit. The motor row uses
// unit gain, while the limit scales the reciprocal by tau. Both use the two-angular row layout.
// MATCH-ONLY: bind epsilon by reference and accumulate it in the diagonal. The separate denominator
// used by angular friction changes the register order in the inlined limit wrapper.
static inline void hkLimitBuildAngularBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                            const hkVector4& direction, hk2AngJacobianRow* jac, hkReal tau) {
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = direction;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), direction);
    }
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1].setNeg4(direction);
    } else {
        hkVector4 neg;
        neg.setNeg4(direction);
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), neg);
    }
    hkSimdReal sum;
    const hkSimdReal& eps = 1.1920929e-07f;
    hkGetAngularDiag(*jac, bodyA, bodyB, sum);
    sum += eps;
    jac->getInvJacDiag() = tau / sum;
}

extern "C" inline void fn_802883C8(const hk1dAngularLimitInfo& info, const hkConstraintQueryIn& in,
                                   hkConstraintQueryOut& out);

// hk1dAngularLimitBuildJacobian (map name). TODO: clean up: give it C++ linkage once the callers do.
extern "C" void fn_80287FE8(const hk1dAngularLimitInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    fn_802883C8(info, in, out);
}

// _hk1dAngularLimitBuildJacobian (map name), the angular limit row: both angular parts from the limited axis, the
// limits and the current angle scaled by the negative rhs factor. Inlined into hk1dAngularLimitBuildJacobian; the
// unit also keeps this out-of-line copy. TODO: clean up: C++ linkage.
extern "C" inline void fn_802883C8(const hk1dAngularLimitInfo& info, const hkConstraintQueryIn& in,
                                   hkConstraintQueryOut& out) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)out.m_jacobians.m_value;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    hk1dAngularLimitSchemaData* data = (hk1dAngularLimitSchemaData*)schema;
    hkReal tau = info.m_tau;
    hkLimitBuildAngularBegin(in.m_bodyA, in.m_bodyB, info.m_constrainedDofW, jac, tau);
    hkReal minImpulse;
    hkReal maxImpulse;
    hkCalcLimitImpulses(info, -in.m_builderParam, tau, minImpulse, maxImpulse);
    data->m_tag = 0x0B0A0010;
    data->m_min = minImpulse;
    data->m_max = maxImpulse;
    data->m_tau = tau;
    hkReal rhs = info.m_computedAngle * -in.m_builderParam;
    schema = (hkJacobianSchema*)(data + 1);
    out.m_jacobianSchemas = schema;
    out.m_jacobians = (hkJacobianElement*)((hk2AngJacobian*)jac)->next(1);
    jac->getRhs() = rhs;
}

// hk1dAngularVelocityMotorBeginJacobian (map name): the angular parts of a motor row from the motor axis; the
// inverse of the Jacobian diagonal also goes to the motor input. TODO: clean up: C++ linkage.
// The body of hk1dAngularVelocityMotorBeginJacobian (inlined into the angular motor builders). TODO: clean up: the
// out-of-line copy below repeats it (calling the inline from there scores lower).
static inline void hk1dAngularVelocityMotorBeginJacobianBody(const hkVector4& axis, const hkConstraintQueryIn& in,
                                                             hkJacobianElement* jacElem,
                                                             hkConstraintMotorInput* motorInput) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)jacElem;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = axis;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), axis);
    }
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1].setNeg4(axis);
    } else {
        hkVector4 neg;
        neg.setNeg4(axis);
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), neg);
    }
    hkSimdReal eps = 1.1920929e-07f;
    hkSimdReal diag;
    hkGetAngularDiag(*jac, bodyA, bodyB, diag);
    diag += eps;
    jac->getInvJacDiag() = 1.0f / diag;
    motorInput->unk00 = jac->getInvJacDiag();
}

// MATCH-ONLY: the single-axis motor inlines this entry point with a separate biased
// diagonal. The ragdoll row above reuses the diagonal in place.
#pragma push
#pragma inline_max_auto_size(2000)
extern "C" void fn_802887A8(const hkVector4& axis, const hkConstraintQueryIn& in, hkJacobianElement* jacElem,
                            hkConstraintMotorInput* motorInput) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)jacElem;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = axis;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), axis);
    }
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1].setNeg4(axis);
    } else {
        hkVector4 neg;
        neg.setNeg4(axis);
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), neg);
    }
    // MATCH-ONLY: the reference gives the epsilon its register ahead of the diagonal's.
    const hkReal& eps = 1.1920929e-07f;
    hkSimdReal diag;
    hkGetAngularDiag(*jac, bodyA, bodyB, diag);
    hkSimdReal regularized = diag + eps;
    jac->getInvJacDiag() = 1.0f / regularized;
    motorInput->unk00 = jac->getInvJacDiag();
}

#pragma pop

// HYPOTHESIS: the angular motor builder reaches the exported routine one inline level deeper.
static inline void hk1dAngularVelocityMotorBeginJacobianInline(const hkVector4& axis, const hkConstraintQueryIn& in,
                                                               hkJacobianElement* jacElem,
                                                               hkConstraintMotorInput* motorInput) {
    fn_802887A8(axis, in, jacElem, motorInput);
}

// HYPOTHESIS: the row after `jac` as the output's Jacobian cursor (the name is ours).
static inline hkJacobianElement* hkNextJacobianRow(hk2AngJacobianRow* jac) { return (hkJacobianElement*)(jac + 1); }

// Ends the motor rows: writes the motor schema and the rhs of the last row (the info loads stay after the schema
// stores because hk1dAngularVelocityMotorInfo has a mutable member).
static inline void hk1dAngularVelocityMotorCommitJacobianBody(const hk1dAngularVelocityMotorInfo& info,
                                                              const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianMotorSchemaData* schema = (hkJacobianMotorSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    hkReal s = in.unk04;
    schema->m_tau = info.m_tauFactor * s;
    schema->m_damping = info.m_dampFactor * s;
    schema->m_maxForce = info.m_maxForce;
    schema->m_minForce = info.m_minForce;
    schema->m_velocity = info.m_velocityFactor;
    schema->m_one = 1.0f;
    schema->m_tag = 0x050A001C;
    jac->m_angular[1].w = info.m_rhsFactor * in.m_builderParam;
    out.m_jacobians = hkNextJacobianRow(jac);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}

void hk1dAngularVelocityMotorCommitJacobian(const hk1dAngularVelocityMotorInfo& info, const hkConstraintQueryIn& in,
                                            hkConstraintQueryOut& out) {
    hk1dAngularVelocityMotorCommitJacobianBody(info, in, out);
}

// Overwrites the rhs (word 3) of the row `rowsBack` rows (0x30 bytes each) behind the Jacobian cursor.
// HYPOTHESIS: parameter order and names.
void hkReplacePreviousRhs(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, int rowsBack, hkReal rhs) {
    char* row = (char*)(hkJacobianElement*)out.m_jacobians;
    row -= (s16)rowsBack * 0x30;
    ((hkReal*)row)[3] = rhs * in.m_builderParam;
}

// Writes the header schema of a constraint. The out-of-line copy of the inline follows hkBeginConstraints (the
// atom-list builder calls it).
static inline void hkBeginConstraintsBody(const hkConstraintQueryIn& in, hkConstraintQueryOut& out,
                                          void* solverResults, int solverResultStride) {
    hkJacobianHeaderSchemaData* h = (hkJacobianHeaderSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    int offset = hkGetByteOffsetInt((hkJacobianElement*)out.m_jacobiansBase, (hkJacobianElement*)out.m_jacobians);
    u32 accA = in.m_accumulatorAOffset;
    h->m_tag = 0x01010018;
    h->m_jacobianOffset = offset;
    h->m_accumulatorAOffset = accA;
    h->m_accumulatorBOffset = in.m_accumulatorBOffset;
    h->m_solverResults = solverResults;
    h->m_solverResultStride = solverResultStride;
    out.m_jacobianSchemas = (hkJacobianSchema*)(h + 1);
}

void hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, void* solverResults,
                        int solverResultStride) {
    hkBeginConstraintsBody(in, out, solverResults, solverResultStride);
}

// The same body written out (the target's copy of the inline is register-allocated as a function of its own).
void _hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, void* solverResults,
                         int solverResultStride) {
    hkJacobianHeaderSchemaData* h = (hkJacobianHeaderSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    int offset = hkGetByteOffsetInt((hkJacobianElement*)out.m_jacobiansBase, (hkJacobianElement*)out.m_jacobians);
    u32 accA = in.m_accumulatorAOffset;
    h->m_tag = 0x01010018;
    h->m_jacobianOffset = offset;
    h->m_accumulatorAOffset = accA;
    h->m_accumulatorBOffset = in.m_accumulatorBOffset;
    h->m_solverResults = solverResults;
    h->m_solverResultStride = solverResultStride;
    out.m_jacobianSchemas = (hkJacobianSchema*)(h + 1);
}

// The two cone-limit lookup tables precede the constants for the remaining atom handlers.
static const hkReal s_coneAngleScale[2] = {1.0f, -1.0f};
static const hkReal s_coneAngleOffset[2] = {0.0f, 1.5707964f};

// The dispatcher comes before its handlers in this object.
extern "C" void fn_8028965C(hkConstraintQueryIn* dst, const hkConstraintQueryIn* src);
extern "C" void __ct__11hkTransformFRC11hkTransform(hkTransform* self, const hkTransform& t);
extern "C" const hkTransform* fn_8028980C(const hkPadSpu<const hkTransform*>* p);
extern "C" void* fn_80289814(const hkPadSpu<void*>* p);
extern "C" int fn_8028981C(const u16* type);
extern "C" void fn_8028A048(const void* atom, const hkConstraintQueryIn& in, const hkTransform& baseA,
                            const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" int fn_8028A52C(u32);
extern "C" int fn_8028A6F0(u32);
extern "C" int fn_8028A7A0(u32);
extern "C" void fn_8028A91C(const hkLinFrictionConstraintAtom& atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028AA10(const hkLinMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028AD28(const hkAngConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028B674(const hkAngMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028BCD0(const hkRagdollMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028C680(const hkPulleyConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028CFAC(const hkSoftContactModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028D18C(const hkMassChangerModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" void fn_8028D474(const hkViscousSurfaceModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" int fn_8028D5C8(u32);
extern "C" void fn_8028D5D0(const hkMovingSurfaceModifierConstraintAtom* atom, hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out);
extern "C" int fn_8028D898(u32);
extern "C" void* fn_8028D8A4(void* base, int offset);
extern "C" const void* fn_8028D8AC(const void* base, int offset);
extern "C" void** fn_8028D8B4(void** slot, void* value);

void hkSkipSolverResults(int numSolverResults, hkConstraintQueryOut& out);

#pragma push
// TODO: clean up, give variables real names
namespace jj_80288BC8 {
#pragma use_lmw_stmw on

typedef unsigned int u32;

extern "C" void hkEndConstraints__Fv(void);
extern "C" void hkSkipSolverResults__FiR20hkConstraintQueryOut(int, int);

extern "C" void callBridgeFromAtom__22hkBridgeConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransformR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" int numSolverResults__22hkBridgeConstraintAtomCFv(u32);
extern "C" void setLocalTransformsFromAtom__34hkSetLocalTransformsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform(u32, void *, void *, void *, int);
extern "C" int numSolverResults__34hkSetLocalTransformsConstraintAtomCFv(u32);
extern "C" void setLocalTranslationsFromAtom__36hkSetLocalTranslationsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform(u32, void *, void *, void *, int);
extern "C" int numSolverResults__36hkSetLocalTranslationsConstraintAtomCFv(u32);
extern "C" void setLocalRotationsFromAtom__33hkSetLocalRotationsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform(u32, void *, void *, void *, int);
extern "C" int numSolverResults__33hkSetLocalRotationsConstraintAtomCFv(u32);
extern "C" void buildJacobianFromStiffSpringAtom__27hkStiffSpringConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" void buildJacobianFromLinAtom__19hkLinConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" void buildJacobianFromLinSoftAtom__23hkLinSoftConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" int numSolverResults__23hkLinSoftConstraintAtomCFv(u32);
extern "C" void buildJacobianFromLinLimitAtom__24hkLinLimitConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" int numSolverResults__24hkLinLimitConstraintAtomCFv(u32);
extern "C" int numSolverResults__27hkLinFrictionConstraintAtomCFv(u32);
extern "C" int numSolverResults__24hkLinMotorConstraintAtomCFv(u32);
extern "C" void buildJacobianFrom2dAngAtom__21hk2dAngConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" int numSolverResults__21hk2dAngConstraintAtomCFv(u32);
extern "C" int numSolverResults__19hkAngConstraintAtomCFv(u32);
extern "C" void buildJacobianFromAngFrictionAtom__27hkAngFrictionConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hkConstraintQueryOut(u32, void *, void *, void *, int);
extern "C" int numSolverResults__27hkAngFrictionConstraintAtomCFv(u32);
extern "C" int numSolverResults__24hkAngMotorConstraintAtomCFv(u32);
extern "C" int numSolverResults__28hkRagdollMotorConstraintAtomCFv(u32);
extern "C" int numSolverResults__22hkPulleyConstraintAtomCFv(u32);
extern "C" int numSolverResults__35hkSoftContactModifierConstraintAtomCFv(u32);
extern "C" int numSolverResults__35hkMassChangerModifierConstraintAtomCFv(u32);

extern "C" int buildJacobianFromAngLimitAtom__24hkAngLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut(u32, void *, void *, void *, void *, int);
extern "C" int numSolverResults__24hkAngLimitConstraintAtomCFv(u32);
extern "C" int buildJacobianFromConeLimitAtom__25hkConeLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut(u32, void *, void *, void *, void *, int);
extern "C" int numSolverResults__25hkConeLimitConstraintAtomCFv(u32);
extern "C" int bulidJacobianFromTwistLimitAtom__26hkTwistLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut(u32, void *, void *, void *, void *, int);
extern "C" int numSolverResults__26hkTwistLimitConstraintAtomCFv(u32);

#define ADVANCE(length, amount) \
    { \
        int n; \
        old = p; \
        p += amount; \
        n = length(old) * 8; \
        fn_8028D8B4(&st.copy.unk44.m_value, fn_8028D8A4(fn_80289814(&st.copy.unk44), n)); \
        fn_8028D8B4(&st.copy.unk50.m_value, fn_8028D8A4(fn_80289814(&st.copy.unk50), n)); \
    }

#define HANDLE(value, handler, length, amount) \
    case value: \
        handler(p, &st.copy, st.mat1, st.mat2, context); \
        ADVANCE(length, amount); \
        break

#define HANDLE_RESULT(value, handler, length, amount) \
    case value: \
        result = handler(p, &st.copy, st.mat1, st.mat2, st.tmp, context); \
        ADVANCE(length, amount); \
        if (result) goto pass; else goto fail; \
        break

// The hkTransform copy constructor defined above stays a call here, as in the target.
#pragma push
#pragma dont_inline on
extern "C" void fn_80288BC8(u32 p, int size, void *input, int context)
{
    struct {
        char tmp[0x20];
        char mat2[0x40];
        char mat1[0x40];
        hkConstraintQueryIn copy;
    } st __attribute__((aligned(16)));
    u32 end, old;
    int result;

    fn_8028965C(&st.copy, (const hkConstraintQueryIn*)input);
    end = (u32)fn_8028D8AC((const void*)p, size);
    __ct__11hkTransformFRC11hkTransform((hkTransform*)st.mat1, *fn_8028980C(&st.copy.m_transformA));
    __ct__11hkTransformFRC11hkTransform((hkTransform*)st.mat2, *fn_8028980C(&st.copy.m_transformB));
    _hkBeginConstraints(st.copy, *(hkConstraintQueryOut*)context,
                        fn_80289814(&st.copy.unk44), 8);

    while (p < end) {
again:
        switch (fn_8028981C(&((const hkConstraintAtom*)p)->m_type)) {
        case 0:
            p = (p + 15) & ~15;
            goto again;
        HANDLE(1, callBridgeFromAtom__22hkBridgeConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransformR20hkConstraintQueryOut, numSolverResults__22hkBridgeConstraintAtomCFv, 12);
        HANDLE(2, setLocalTransformsFromAtom__34hkSetLocalTransformsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform, numSolverResults__34hkSetLocalTransformsConstraintAtomCFv, 144);
        HANDLE(3, setLocalTranslationsFromAtom__36hkSetLocalTranslationsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform, numSolverResults__36hkSetLocalTranslationsConstraintAtomCFv, 48);
        HANDLE(4, setLocalRotationsFromAtom__33hkSetLocalRotationsConstraintAtomCFRC19hkConstraintQueryInR11hkTransformR11hkTransform, numSolverResults__33hkSetLocalRotationsConstraintAtomCFv, 112);
        case 5:
            fn_8028A048((const void*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(fn_8028A52C, 2);
            break;
        HANDLE(6, buildJacobianFromStiffSpringAtom__27hkStiffSpringConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut, fn_8028A6F0, 8);
        HANDLE(7, buildJacobianFromLinAtom__19hkLinConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut, fn_8028A7A0, 4);
        HANDLE(8, buildJacobianFromLinSoftAtom__23hkLinSoftConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut, numSolverResults__23hkLinSoftConstraintAtomCFv, 12);
        HANDLE(9, buildJacobianFromLinLimitAtom__24hkLinLimitConstraintAtomCFRC19hkConstraintQueryInRC11hkTransformRC11hkTransformR20hkConstraintQueryOut, numSolverResults__24hkLinLimitConstraintAtomCFv, 12);
        case 10:
            fn_8028A91C(*(const hkLinFrictionConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2, *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__27hkLinFrictionConstraintAtomCFv, 8);
            break;
        case 11:
            fn_8028AA10((const hkLinMotorConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__24hkLinMotorConstraintAtomCFv, 16);
            break;
        HANDLE(12, buildJacobianFrom2dAngAtom__21hk2dAngConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hkConstraintQueryOut, numSolverResults__21hk2dAngConstraintAtomCFv, 4);
        case 13:
            fn_8028AD28((const hkAngConstraintAtom*)p, st.copy,
                        *(const hkRotation*)st.mat1, *(const hkRotation*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__19hkAngConstraintAtomCFv, 4);
            break;
        HANDLE_RESULT(14, buildJacobianFromAngLimitAtom__24hkAngLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut, numSolverResults__24hkAngLimitConstraintAtomCFv, 16);
        HANDLE_RESULT(16, buildJacobianFromConeLimitAtom__25hkConeLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut, numSolverResults__25hkConeLimitConstraintAtomCFv, 20);
        HANDLE_RESULT(15, bulidJacobianFromTwistLimitAtom__26hkTwistLimitConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hk1dAngularLimitInfoR20hkConstraintQueryOut, numSolverResults__26hkTwistLimitConstraintAtomCFv, 20);
        HANDLE(17, buildJacobianFromAngFrictionAtom__27hkAngFrictionConstraintAtomCFRC19hkConstraintQueryInRC10hkRotationRC10hkRotationR20hkConstraintQueryOut, numSolverResults__27hkAngFrictionConstraintAtomCFv, 12);
        case 18:
            fn_8028B674((const hkAngMotorConstraintAtom*)p, st.copy,
                        ((const hkTransform*)st.mat1)->m_rotation, ((const hkTransform*)st.mat2)->m_rotation,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__24hkAngMotorConstraintAtomCFv, 20);
            break;
        case 19:
            fn_8028BCD0((const hkRagdollMotorConstraintAtom*)p, st.copy,
                        ((const hkTransform*)st.mat1)->m_rotation, ((const hkTransform*)st.mat2)->m_rotation,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__28hkRagdollMotorConstraintAtomCFv, 80);
            break;
        case 20:
            fn_8028C680((const hkPulleyConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__22hkPulleyConstraintAtomCFv, 64);
            break;
        case 23:
            fn_8028CFAC((const hkSoftContactModifierConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__35hkSoftContactModifierConstraintAtomCFv, 32);
            break;
        case 24:
            fn_8028D18C((const hkMassChangerModifierConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(numSolverResults__35hkMassChangerModifierConstraintAtomCFv, 32);
            break;
        case 25:
            fn_8028D474((const hkViscousSurfaceModifierConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(fn_8028D5C8, 16);
            break;
        case 26:
            fn_8028D5D0((const hkMovingSurfaceModifierConstraintAtom*)p, st.copy,
                        *(const hkTransform*)st.mat1, *(const hkTransform*)st.mat2,
                        *(hkConstraintQueryOut*)context);
            ADVANCE(fn_8028D898, 32);
            break;
        }
        continue;
fail:
        fn_802883C8(*(const hk1dAngularLimitInfo*)st.tmp, st.copy,
                     *(hkConstraintQueryOut*)context);
        continue;
pass:
        hkSkipSolverResults__FiR20hkConstraintQueryOut(1, context);
    }
    hkEndConstraints__Fv();
}
#pragma pop
}

#pragma pop

static inline void hkCopyQueryInFields(hkConstraintQueryIn* dst, const hkConstraintQueryIn* src) {
    dst->unk00.m_value = src->unk00.m_value;
    dst->unk04.m_value = src->unk04.m_value;
    dst->m_builderParam.m_value = src->m_builderParam.m_value;
    dst->m_rhsParam.m_value = src->m_rhsParam.m_value;
    dst->unk10.m_value = src->unk10.m_value;
    dst->unk14.m_value = src->unk14.m_value;
    dst->m_frictionScale.m_value = src->m_frictionScale.m_value;
    dst->m_contactRhsScale.m_value = src->m_contactRhsScale.m_value;
    dst->m_tau.m_value = src->m_tau.m_value;
    dst->m_frictionRhsScale.m_value = src->m_frictionRhsScale.m_value;
    dst->m_bodyA.m_value = src->m_bodyA.m_value;
    dst->m_bodyB.m_value = src->m_bodyB.m_value;
    dst->m_transformA.m_value = src->m_transformA.m_value;
    dst->m_transformB.m_value = src->m_transformB.m_value;
    dst->unk38.m_value = src->unk38.m_value;
    dst->unk3C.m_value = src->unk3C.m_value;
    dst->unk40.m_value = src->unk40.m_value;
    dst->unk44.m_value = src->unk44.m_value;
    dst->m_accumulatorAOffset.m_value = src->m_accumulatorAOffset.m_value;
    dst->m_accumulatorBOffset.m_value = src->m_accumulatorBOffset.m_value;
    dst->unk50.m_value = src->unk50.m_value;
}

// Copy each query field as its own scalar, as in the out-of-line query copy constructor.
extern "C" void fn_8028965C(hkConstraintQueryIn* dst, const hkConstraintQueryIn* src) {
    hkCopyQueryInFields(dst, src);
}

// HYPOTHESIS: the vector's storage as a 16-byte quad copied by value as two doubles.
union hkTransformCopyQuad {
    double d[2];
    hkReal v[4];
} __attribute__((aligned(16)));

static inline void hkTransformCopy_setQuad(hkVector4& d, const hkTransformCopyQuad& q) {
    d.x = q.v[0];
    d.y = q.v[1];
    d.z = q.v[2];
    d.w = q.v[3];
}

static inline void hkTransformCopy_getQuad(hkTransformCopyQuad& q, const hkVector4& s) {
    double d0 = ((const double*)&s)[0];
    double d1 = ((const double*)&s)[1];
    q.d[0] = d0;
    q.d[1] = d1;
}

// The hkTransform copy constructor (weak in the image; the atom-list builder calls it out of line), under its
// mangled name: each vector goes through a by-value quad copied as two doubles.
extern "C" void __ct__11hkTransformFRC11hkTransform(hkTransform* self, const hkTransform& t) {
    hkTransformCopyQuad q0, q1, q2, q3;
    hkTransformCopy_getQuad(q0, t.m_rotation.m_col0);
    hkTransformCopy_getQuad(q1, t.m_rotation.m_col1);
    hkTransformCopy_getQuad(q2, t.m_rotation.m_col2);
    hkTransformCopy_getQuad(q3, t.m_translation);
    hkTransformCopy_setQuad(self->m_rotation.m_col0, q0);
    hkTransformCopy_setQuad(self->m_rotation.m_col1, q1);
    hkTransformCopy_setQuad(self->m_rotation.m_col2, q2);
    hkTransformCopy_setQuad(self->m_translation, q3);
}

// More out-of-line copies the atom-list builder calls: hkPadSpu<const hkTransform*>::val, hkPadSpu<void*>::val and
// the hkEnum<AtomType, u16> conversion. They keep their map labels.
extern "C" const hkTransform* fn_8028980C(const hkPadSpu<const hkTransform*>* p) {
    return p->m_value;
}

extern "C" void* fn_80289814(const hkPadSpu<void*>* p) {
    return p->m_value;
}

// hkConstraintAtom exposes the enum storage directly as a u16.
extern "C" int fn_8028981C(const u16* type) {
    return *type;
}

// The bridge's builder takes the constraint data; the header written for the bridge atom is taken back first.
void hkBridgeConstraintAtom::callBridgeFromAtom(const hkConstraintQueryIn& in, hkTransform& baseA, hkTransform& baseB,
                                                hkConstraintQueryOut& out) const {
    out.m_jacobianSchemas = (hkJacobianSchema*)((char*)(hkJacobianSchema*)out.m_jacobianSchemas - 0x18);
    m_buildJacobianFunc(m_constraintData, in, out);
}

int hkBridgeConstraintAtom::numSolverResults() const {
    return 100000;
}

// this = a * b with b's rotation columns and translation all rotated by a (the body of hkTransform::setMul, inlined
// here; b is read through a separate pointer indexed per row, which keeps its base out of the loop addressing).
static inline void hkTransform_setMul(hkTransform& t, const hkTransform& a, const hkTransform& b) {
    hkRotation r = a.m_rotation;
    const hkTransform* bp = &b;
    for (int i = 0; i < 4; i++) {
        hkReal* out = &t.m_rotation.m_col0.x + i * 4;
        hkReal x = (&bp->m_rotation.m_col0.x)[i * 4 + 0];
        hkReal y = (&bp->m_rotation.m_col0.x)[i * 4 + 1];
        hkReal z = (&bp->m_rotation.m_col0.x)[i * 4 + 2];
        out[0] = x * r.m_col0.x + y * r.m_col1.x + z * r.m_col2.x;
        out[1] = x * r.m_col0.y + y * r.m_col1.y + z * r.m_col2.y;
        out[2] = x * r.m_col0.z + y * r.m_col1.z + z * r.m_col2.z;
        out[3] = 0.0f;
    }
    t.m_translation.add4(a.m_translation);
}

// Moves the constraint space of both bodies: base = world transform * atom's local transform.
void hkSetLocalTransformsConstraintAtom::setLocalTransformsFromAtom(const hkConstraintQueryIn& in, hkTransform& baseA,
                                                                    hkTransform& baseB) const {
    hkTransform_setMul(baseA, *in.m_transformA.m_value, m_transformA);
    hkTransform_setMul(baseB, *in.m_transformB.m_value, m_transformB);
}

int hkSetLocalTransformsConstraintAtom::numSolverResults() const {
    return 0;
}

// this = t * v (the body of hkVector4::setTransformedPos with the components read in x, y, z order).
static inline void hkVector4_setTransformedPos(hkVector4& o, const hkTransform& t, const hkVector4& v) {
    const hkRotation& r = t.m_rotation;
    hkReal vx = v.x;
    hkReal vy = v.y;
    hkReal vz = v.z;
    o.x = t.m_translation.x + (vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x);
    o.y = t.m_translation.y + (vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y);
    o.z = t.m_translation.z + (vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z);
    o.w = 0.0f;
}

// Moves the constraint pivots: base translation = world transform * atom's local translation.
void hkSetLocalTranslationsConstraintAtom::setLocalTranslationsFromAtom(const hkConstraintQueryIn& in,
                                                                        hkTransform& baseA, hkTransform& baseB) const {
    hkVector4_setTransformedPos(baseA.m_translation, *in.m_transformA, m_translationA);
    hkVector4_setTransformedPos(baseB.m_translation, *in.m_transformB, m_translationB);
}

int hkSetLocalTranslationsConstraintAtom::numSolverResults() const {
    return 0;
}

// rotation = a's rotation * b's rotation: the column loop of hkTransform::setMul without the translation.
// HYPOTHESIS: the target runs the loop four times (two unrolled iterations of two), as here.
static inline void hkRotation_setMul(hkTransform& t, const hkTransform& a, const hkTransform& b) {
    hkRotation r = a.m_rotation;
    const hkRotation& br = b.m_rotation;
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    for (int i = 0; i < 4; i++) {
        const hkVector4& c = br.getColumn(i);
        hkVector4& out = (&t.m_rotation.m_col0)[i];
        hkReal z = c.z;
        hkReal y = c.y;
        hkReal x = c.x;
        out.x = x * r.m_col0.x + y * r.m_col1.x + z * r.m_col2.x;
        out.y = x * r.m_col0.y + y * r.m_col1.y + z * r.m_col2.y;
        out.z = x * r.m_col0.z + y * r.m_col1.z + z * r.m_col2.z;
        out.w = 0.0f;
    }
}

// Turns the constraint space of both bodies: base rotation = world rotation * atom's local rotation.
void hkSetLocalRotationsConstraintAtom::setLocalRotationsFromAtom(const hkConstraintQueryIn& in, hkTransform& baseA,
                                                                  hkTransform& baseB) const {
    hkRotation_setMul(baseA, *in.m_transformA.m_value, (const hkTransform&)m_rotationA);
    hkRotation_setMul(baseB, *in.m_transformB.m_value, (const hkTransform&)m_rotationB);
}

int hkSetLocalRotationsConstraintAtom::numSolverResults() const {
    return 0;
}

// hkBallSocketConstraintAtom::buildJacobianFromBallSocketAtom (map name): the ball socket rows between the
// translations of the two constraint frames. TODO: clean up: give it the member signature once the atom class
// and its handler table caller exist.
extern "C" void fn_8028A048(const void* atom, const hkConstraintQueryIn& in, const hkTransform& baseA,
                            const hkTransform& baseB, hkConstraintQueryOut& out) {
    hkBallSocketBuildJacobianBody(baseA.m_translation, baseB.m_translation, in, out);
}

// Like the other numSolverResults calls, the dispatcher passes the atom address even for constant counts.
extern "C" int fn_8028A52C(u32) {
    return 3;
}

// Keeps the pivots m_length apart: one linear row along the current pivot separation (the first base axis of the
// identity when the pivots coincide), with the rhs of that row replaced by the length error.
void hkStiffSpringConstraintAtom::buildJacobianFromStiffSpringAtom(const hkConstraintQueryIn& in,
                                                                   const hkTransform& baseA, const hkTransform& baseB,
                                                                   hkConstraintQueryOut& out) const {
    hk1dLinearBilateralInfo info;
    info.m_pivotA = baseA.m_translation;
    info.m_pivotB = baseB.m_translation;
    hkVector4 separation;
    separation.setSub4(info.m_pivotA, info.m_pivotB);
    hkReal length = separation.length3();
    separation.mul4(1.0f / length);
    if (length > 0.0f) {
        info.m_constrainedDofW = separation;
    } else {
        info.m_constrainedDofW = hkTransform::getIdentity().getColumn(0);
        length = 0.0f;
    }
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    hkReal* row = (hkReal*)((char*)(hkJacobianElement*)out.m_jacobians - 0x30);
    row[3] = (m_length - length) * in.m_builderParam;
}

extern "C" int fn_8028A6F0(u32) {
    return 1;
}

// Keeps the pivots on a plane: one linear row along the axis of body B's base picked by the atom.
void hkLinConstraintAtom::buildJacobianFromLinAtom(const hkConstraintQueryIn& in, const hkTransform& baseA,
                                                   const hkTransform& baseB, hkConstraintQueryOut& out) const {
    hk1dLinearBilateralInfo info;
    info.m_pivotA = baseA.m_translation;
    info.m_pivotB = baseB.m_translation;
    info.m_constrainedDofW = baseB.getColumn(m_axisIndex);
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
}

extern "C" int fn_8028A7A0(u32) {
    return 0x1;
}

// Helper in another TU (not yet named): HYPOTHESIS hk1dLinearBilateralUserTauBuildJacobian(info, in, out).
extern "C" void fn_8028E8E8(const void* info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// HYPOTHESIS: hk1dLinearBilateralUserTauInfo (pivots, constrained axis, tau, damping).
struct hkLinSoftAtomScratch {
    hkVector4 m_pivotA;          // 0x00
    hkVector4 m_pivotB;          // 0x10
    hkVector4 m_constrainedDofW; // 0x20
    float m_tau;                 // 0x30
    float m_damping;             // 0x34
};

void hkLinSoftConstraintAtom::buildJacobianFromLinSoftAtom(const hkConstraintQueryIn& in, const hkTransform& baseA,
                                                           const hkTransform& baseB, hkConstraintQueryOut& out) const {
    hkLinSoftAtomScratch info;
    info.m_pivotA = baseA.m_translation;
    info.m_pivotB = baseB.m_translation;
    info.m_constrainedDofW = baseB.getColumn(m_axisIndex);
    info.m_tau = m_tau;
    info.m_damping = m_damping;
    fn_8028E8E8(&info, in, out);
}

int hkLinSoftConstraintAtom::numSolverResults() const {
    return 1;
}

// Keeps the pivots' distance along body B's first base axis within [m_min, m_max]. The target reads column 0 of
// the base, not the column of m_axisIndex.
void hkLinLimitConstraintAtom::buildJacobianFromLinLimitAtom(const hkConstraintQueryIn& in, const hkTransform& baseA,
                                                             const hkTransform& baseB, hkConstraintQueryOut& out) const {
    hk1dLinearLimitInfo info;
    info.m_pivotA = baseA.m_translation;
    info.m_pivotB = baseB.m_translation;
    info.m_min = m_min;
    info.m_max = m_max;
    info.m_constrainedDofW = baseB.getColumn(0);
    hk1dLinearLimitBuildJacobian(info, in, out);
}

int hkLinLimitConstraintAtom::numSolverResults() const {
    return 1;
}

extern "C" void fn_8028A91C(const hkLinFrictionConstraintAtom& atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    if (atom.m_isEnabled && atom.m_maxFrictionForce > 0.0f) {
        hk1dLinearFrictionInfo info;
        info.m_pivot = baseA.m_translation;
        info.m_constrainedDofW = baseB.m_rotation.getColumn(atom.m_frictionAxis);
        info.m_maxFrictionForce = atom.m_maxFrictionForce;
        info.m_solverResults = in.unk44;
        fn_8028E080(info, in, out);
    } else {
        hkSkipSolverResults(1, out);
    }
}

// Schema that makes the solver step over solver results nobody writes (8 bytes).
// HYPOTHESIS: the names; 0x13 is the schema type and 2 a flag of the header word.
struct hkJacobianSkipSchema : hkJacobianSchema {
    u8 m_numSolverResults; // 0x04
};

enum {
    HK_JACOBIAN_SKIP_SCHEMA_TAG = 0x13020008,
};

void hkSkipSolverResults(int numSolverResults, hkConstraintQueryOut& out) {
    hkJacobianSkipSchema* schema = (hkJacobianSkipSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = HK_JACOBIAN_SKIP_SCHEMA_TAG;
    schema->m_numSolverResults = numSolverResults;
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}

int hkLinFrictionConstraintAtom::numSolverResults() const {
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
// hk1dLinearVelocityMotorBeginJacobian (hkMotorBuildJacobian.o). HYPOTHESIS: the parameters.
extern "C" void fn_80295374(const hkVector4& dir, const hkVector4& pivot, const hkConstraintQueryIn& in,
                            hkJacobianElement* jac, hkConstraintMotorInput* motorInput);

// Pointer plus a byte offset (Havok's hkAddByteOffset, inlined here).
template <typename T>
static inline T* hkAddByteOffsetT(void* base, int offset) {
    return (T*)((char*)base + offset);
}

// buildJacobianFromLinMotorAtom (map name): drives the pivots' distance along a column of body B's base towards
// the target position. The motor's previous target and an initialized flag live in the solver results at the
// atom's offsets. Without a motor (or disabled) the solver result is skipped.
extern "C" void fn_8028AA10(const hkLinMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    u8& initialized = *hkAddByteOffsetT<u8>(in.unk44, atom->m_initializedOffset);
    hkReal& previousTarget = *hkAddByteOffsetT<hkReal>(in.unk44, atom->m_previousTargetPositionOffset);
    if (atom->m_isEnabled) {
        hkConstraintMotor* motor = atom->m_motor;
        if (motor != NULL) {
            if (!initialized) {
                previousTarget = atom->m_targetPosition;
            }
            hkConstraintMotorInput input;
            hkMotorBuildJacobian output;
            input.m_lastResults.m_impulseApplied = 0.0f;
            input.m_lastResults.m_internalSolverData = 0.0f;
            fn_80295374(baseB.getColumn(atom->m_motorAxis), baseA.m_translation, in, out.m_jacobians, &input);
            input.m_stepInfo = &in;
            hkVector4 diff;
            diff.setSub4(baseA.m_translation, baseB.m_translation);
            input.m_lastResults = *(hkSolverResults*)(void*)in.unk44;
            const hkVector4& axis = baseB.getColumn(atom->m_motorAxis);
            input.m_deltaTarget = atom->m_targetPosition - previousTarget;
            hkSimdReal position = diff.dot3(axis);
            input.m_positionError = previousTarget - position;
            ((hkMotorBuildJacobian*)motor)->hkCalcMotorData((const u8*)&input, (float*)&output);
            output.hk1dLinearVelocityMotorCommitJacobian((const hkVector4*)&in, (hkMotorJacobianCursor*)&out);
            if (previousTarget != atom->m_targetPosition || !initialized) {
                previousTarget = atom->m_targetPosition;
                initialized = true;
            }
            return;
        }
    }
    hkSkipSolverResults(1, out);
}
#pragma pop

int hkLinMotorConstraintAtom::numSolverResults() const {
    return 1;
}

// Byte offsets of the rotation columns, x y z repeated, so [i + 1] and [i + 2] are the two axes after axis i.
// HYPOTHESIS: the layout (only entries 1..4 are read here); not named in the map.
extern "C" const u8 lbl_8040F958[12];

// The rotation column at a byte offset taken from lbl_8040F958.
static inline const hkVector4& hkRotation_columnAt(const hkRotation& r, int offset) {
    return *(const hkVector4*)((const char*)&r + offset);
}

// Two angular rows: the free axis of A must stay perpendicular to the two other axes of B.
void hk2dAngConstraintAtom::buildJacobianFrom2dAngAtom(const hkConstraintQueryIn& in, const hkRotation& baseA,
                                                       const hkRotation& baseB, hkConstraintQueryOut& out) const {
    int axis1 = lbl_8040F958[m_freeRotationAxis + 1];
    int axis2 = lbl_8040F958[m_freeRotationAxis + 2];
    hk1dAngularBilateralInfo info;
    const hkVector4* axisA = &baseA.m_col0 + m_freeRotationAxis;
    info.m_zeroErrorAxisAinW = *axisA;
    info.m_constrainedDofBinW = hkRotation_columnAt(baseB, axis1);
    info.m_perpZeroErrorAxisAinW = hkRotation_columnAt(baseB, axis2);
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    // TODO: clean up: the second pair through a column pointer; reusing the helper keeps the two addresses
    // across the call (the target recomputes them from baseB and the offsets).
    const char* cols = (const char*)&baseB.m_col0;
    info.m_constrainedDofBinW = *(const hkVector4*)(cols + axis2);
    info.m_perpZeroErrorAxisAinW.setNeg4(*(const hkVector4*)(cols + axis1));
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
}

int hk2dAngConstraintAtom::numSolverResults() const {
    return 2;
}

extern "C" void fn_8028AD28(const hkAngConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out) {
    hk1dAngularBilateralInfo info;
    const u8* base = lbl_8040F958;
    const hkVector4 *perp, *zero, *dof;
    for (int i = atom->m_firstConstrainedAxis; i < atom->m_firstConstrainedAxis + atom->m_numConstrainedAxes; ++i) {
        zero = (const hkVector4*)((const char*)&baseA + ((const u8*)(i + (u32)base))[1]);
        dof = (const hkVector4*)((const char*)&baseB + ((const u8*)(i + (u32)base))[2]);
        perp = (const hkVector4*)((const char*)&baseA + base[i]);
        info.m_perpZeroErrorAxisAinW = *perp;
        info.m_zeroErrorAxisAinW = *zero;
        info.m_constrainedDofBinW = *dof;
        hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    }
}

int hkAngConstraintAtom::numSolverResults() const {
    return m_numConstrainedAxes;
}

// Angular limit around one axis: the angle between the next axis of A and the axis after it of B, measured in
// the plane of the limit axis; the previous step's angle (from the solver results) picks the branch.
// HYPOTHESIS: the solver results layout (the angle at +4, stored negated).
int hkAngLimitConstraintAtom::buildJacobianFromAngLimitAtom(const hkConstraintQueryIn& in, const hkRotation& baseA,
                                                            const hkRotation& baseB, hk1dAngularLimitInfo& info,
                                                            hkConstraintQueryOut& out) const {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    if (m_isEnabled) {
        int zeroErrorAxisAOffset = lbl_8040F958[m_limitAxis + 1];
        int zeroErrorAxisBOffset = lbl_8040F958[m_limitAxis + 2];
        info.m_tau = m_angularLimitsTauFactor * in.unk38;
        info.m_constrainedDofW = (&baseA.m_col0)[m_limitAxis];
        hkVector4 zeroErrorAxisA = hkRotation_columnAt(baseA, zeroErrorAxisAOffset);
        hkVector4 zeroErrorAxisB = hkRotation_columnAt(baseB, zeroErrorAxisBOffset);
        hkReal cosAngle = zeroErrorAxisB.dot3(zeroErrorAxisA);
        hkVector4 constrainedDofB = (&baseB.m_col0)[m_limitAxis];
        info.m_min = m_minAngle;
        info.m_max = m_maxAngle;
        hkVector4 perpZeroErrorAxisB;
        perpZeroErrorAxisB.setCross(zeroErrorAxisB, constrainedDofB);
        hkReal sinAngle = perpZeroErrorAxisB.dot3(zeroErrorAxisA);
        info.m_computedAngle = hkMathTypes::hkMath_atan2fApproximation(cosAngle, sinAngle);
        hkReal previousAngle = -1.0f * ((const hkReal*)(void*)in.unk44)[1];
        while (previousAngle - info.m_computedAngle > 3.1415927f) {
            info.m_computedAngle += 6.2831855f;
        }
        while (info.m_computedAngle - previousAngle > 3.1415927f) {
            info.m_computedAngle -= 6.2831855f;
        }
        return 0;
    }
    return 1;
}

int hkAngLimitConstraintAtom::numSolverResults() const {
    return 1;
}

// Cone limit: the angle between A's twist axis and B's reference axis, measured from alignment or from
// perpendicularity depending on the mode, limited around the axis perpendicular to both. Returns 1 (no row) when
// the axes are (nearly) parallel.
int hkConeLimitConstraintAtom::buildJacobianFromConeLimitAtom(const hkConstraintQueryIn& in, const hkRotation& baseA,
                                                               const hkRotation& baseB, hk1dAngularLimitInfo& info,
                                                               hkConstraintQueryOut& out) const {
    const hkVector4& twistAxisA = baseA.getColumn(m_twistAxisInA);
    const hkVector4& refAxisB = baseB.getColumn(m_refAxisInB);
    hkVector4 perp;
    hkReal cx = twistAxisA.y * refAxisB.z - twistAxisA.z * refAxisB.y;
    hkReal cy = twistAxisA.z * refAxisB.x - twistAxisA.x * refAxisB.z;
    hkReal cz = twistAxisA.x * refAxisB.y - twistAxisA.y * refAxisB.x;
    perp.set(cx, cy, cz, 0.0f);
    hkSimdReal sinAngleSq = perp.lengthSquared3();
    if (sinAngleSq < 1.1920929e-07f) {
        return 1;
    }
    hkReal sinAngle = 1.0f / hkVector4_sqrtInverseEstimate(sinAngleSq);
    hkReal cosAngle = twistAxisA.dot3(refAxisB);
    int mode = (u8)m_angleMeasurementMode;
    hkReal angle = hkMathTypes::hkMath_atan2fApproximation(sinAngle, cosAngle);
    const hkReal* scale = s_coneAngleScale;
    // MATCH-ONLY: one shared byte displacement for both tables; plain indexing scales the index twice.
    int modeOffset = mode * sizeof(hkReal);
    hkReal computedAngle = angle * (*hkAddByteOffset(scale, modeOffset))
                         + *hkAddByteOffset(s_coneAngleOffset, modeOffset);
    info.m_tau = m_angularLimitsTauFactor * in.unk38;
    hkReal sign = scale[1 - (u8)m_angleMeasurementMode];
    perp.mul4(hkVector4_sqrtInverseEstimate(sinAngleSq));
    info.m_constrainedDofW.setMul4(sign, perp);
    info.m_computedAngle = computedAngle;
    info.m_min = m_minAngle;
    info.m_max = m_maxAngle;
    return 0;
}

int hkConeLimitConstraintAtom::numSolverResults() const {
    return 1;
}

// Twist limit: the twist angle around the half-way axis of the two twist axes, measured from B's reference axis
// projected into the plane perpendicular to that axis. The tau is scaled down by the squared cosine of the half
// angle between the twist axes. HYPOTHESIS: the original name keeps the map's spelling ("bulid").
// HYPOTHESIS: the builder as a function of its own that takes the atom by reference and is inlined into the member
// (the PC SDK 6.6 library has this builder as a free function with that signature).
static inline int hkBuildJacobianFromTwistLimitAtom(const hkTwistLimitConstraintAtom& atom,
                                                    const hkConstraintQueryIn& in, const hkRotation& baseA,
                                                    const hkRotation& baseB, hk1dAngularLimitInfo& info,
                                                    hkConstraintQueryOut& out) {
    const hkVector4& twistAxisA = baseA.getColumn(atom.m_twistAxis);
    const hkVector4& twistAxisB = baseB.getColumn(atom.m_twistAxis);
    info.m_constrainedDofW = twistAxisA;
    info.m_min = atom.m_minAngle;
    info.m_max = atom.m_maxAngle;
    hkVector4 axis;
    axis.setAdd4(twistAxisB, twistAxisA);
    hkSimdReal lengthSq = axis.lengthSquared3();
    const hkVector4& refAxisB = baseB.getColumn(atom.m_refAxis);
    const hkVector4& refAxisA = baseA.getColumn(atom.m_refAxis);
    hkReal length = 1.0f / hkVector4_sqrtInverse(lengthSq);
    hkReal cosHalfAngle;
    if (length > 1e-16f) {
        cosHalfAngle = 0.5f * length;
        hkReal invLength = 1.0f / length;
        axis.mul4(invLength);
    } else {
        axis = twistAxisB;
        cosHalfAngle = 0.0f;
    }
    double cosHalf = cosHalfAngle;
    hkRotation basis;
    basis.m_col0 = axis;
    hkSetCrossByIndex(basis.m_col1, axis, refAxisB);
    hkSetCrossByIndex(basis.m_col2, basis.m_col1, axis);
    hkReal cosAngle = basis.m_col1.dot3(refAxisA);
    hkReal sinAngle = basis.m_col2.dot3(refAxisA);
    hkReal angle = hkMathTypes::hkMath_atan2fApproximation(cosAngle, sinAngle);
    info.m_computedAngle = angle;
    info.m_constrainedDofW = axis;
    info.m_tau = hkReal(cosHalf) * (hkReal(cosHalf) * (atom.m_angularLimitsTauFactor * in.unk38));
    return 0;
}

int hkTwistLimitConstraintAtom::bulidJacobianFromTwistLimitAtom(const hkConstraintQueryIn& in, const hkRotation& baseA,
                                                                const hkRotation& baseB, hk1dAngularLimitInfo& info,
                                                                hkConstraintQueryOut& out) const {
    return hkBuildJacobianFromTwistLimitAtom(*this, in, baseA, baseB, info, out);
}

int hkTwistLimitConstraintAtom::numSolverResults() const {
    return 1;
}

// Without friction the atom's solver results are skipped.
void hkAngFrictionConstraintAtom::buildJacobianFromAngFrictionAtom(const hkConstraintQueryIn& in,
                                                                   const hkRotation& baseA, const hkRotation& baseB,
                                                                   hkConstraintQueryOut& out) const {
    if (m_isEnabled && m_maxFrictionTorque) {
        hk1dAngularFrictionInfo info;
        info.m_constrainedDofW = &(&baseA.m_col0)[m_firstFrictionAxis];
        info.m_maxFrictionTorque = m_maxFrictionTorque;
        info.m_numFriction = m_numFrictionAxes;
        info.m_solverResults = in.unk44;
        hk1dAngularFrictionBuildJacobian(info, in, out);
    } else {
        hkSkipSolverResults(m_numFrictionAxes, out);
    }
}

int hkAngFrictionConstraintAtom::numSolverResults() const {
    return m_numFrictionAxes;
}

// The index triples (axis, next, after next) of the three rotation axes. HYPOTHESIS: a local table in the original.
struct hkAxisPermutationTable {
    int m_index[9];
};
extern "C" const hkAxisPermutationTable lbl_8040F964;

// HYPOTHESIS: one of the atom's words in the constraint's runtime block, as an inline (the name is ours).
template <typename T>
static inline T* hkAtomRuntime(const hkConstraintQueryIn& in, int offset) {
    return (T*)((char*)(void*)in.unk44 + offset);
}

// hkAngMotorConstraintAtom builder: the current angle around the motor axis (B's next axis against A's, wound
// towards the angle of the corresponding angular limit), then one motor row driven by the constraint motor.
// The runtime keeps the initialized flag and the previous target angle at the atom's offsets.
// TODO: clean up: C++ linkage (the atom-list builder calls it by this label).
extern "C" void fn_8028B674(const hkAngMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out) {
    u8* initialized = hkAtomRuntime<u8>(in, atom->m_initializedOffset);
    hkConstraintMotor* motor = atom->m_motor;
    hkReal* previousTargetAngle = hkAtomRuntime<hkReal>(in, atom->m_previousTargetAngleOffset);
    if (motor && atom->m_isEnabled) {
        hkAxisPermutationTable perm = lbl_8040F964;
        const hkVector4& zeroErrorAxisA = baseA.getColumn(perm.m_index[atom->m_motorAxis * 3 + 1]);
        const hkVector4& zeroErrorAxisB = baseB.getColumn(perm.m_index[atom->m_motorAxis * 3 + 2]);
        hkReal cosAngle = zeroErrorAxisB.dot3Lanes(zeroErrorAxisA);
        hkVector4 perpZeroErrorAxisB;
        perpZeroErrorAxisB.setCross(zeroErrorAxisB, baseB.getColumn(atom->m_motorAxis));
        hkReal sinAngle = perpZeroErrorAxisB.dot3Lanes(zeroErrorAxisA);
        hkReal currentAngle = hkMathTypes::hkMath_atan2fApproximation(cosAngle, sinAngle);
        if (atom->m_correspondingAngLimitSolverResultOffset) {
            hkReal limitAngle = -1.0f * ((const hkReal*)((char*)(void*)in.unk44 + atom->m_correspondingAngLimitSolverResultOffset))[1];
            while (limitAngle - currentAngle > 3.1415927f) {
                currentAngle += 6.2831855f;
            }
            while (currentAngle - limitAngle > 3.1415927f) {
                currentAngle -= 6.2831855f;
            }
        }
        if (!*initialized) {
            *previousTargetAngle = currentAngle;
        }
        hkConstraintMotorInput motorIn;
        hk1dAngularVelocityMotorInfo info;
        motorIn.m_lastResults.m_impulseApplied = 0.0f;
        motorIn.m_lastResults.m_internalSolverData = 0.0f;
        hk1dAngularVelocityMotorBeginJacobianInline(baseA.getColumn(atom->m_motorAxis), in, out.m_jacobians, &motorIn);
        motorIn.m_stepInfo = &in;
        motorIn.m_lastResults = *(const hkSolverResults*)(void*)in.unk44;
        motorIn.m_deltaTarget = atom->m_targetAngle - *previousTargetAngle;
        motorIn.m_positionError = *previousTargetAngle - currentAngle;
        ((hkMotorBuildJacobian*)motor)->hkCalcMotorData((const u8*)&motorIn, (float*)&info);
        hk1dAngularVelocityMotorCommitJacobianBody(info, in, out);
        if (*previousTargetAngle != atom->m_targetAngle || !*initialized) {
            *previousTargetAngle = atom->m_targetAngle;
            *initialized = 1;
        }
    } else {
        hkSkipSolverResults(1, out);
    }
}

int hkAngMotorConstraintAtom::numSolverResults() const {
    return 1;
}

// Index triples of the ragdoll motors: motor i turns around axis lbl_8040F988[i] and measures its angle from axis
// lbl_8040F994[i]. HYPOTHESIS: local tables in the original.
struct hkAxisIndexTriple {
    int m_index[3];
};
extern "C" const hkAxisIndexTriple lbl_8040F988;
extern "C" const hkAxisIndexTriple lbl_8040F994;

// MATCH-ONLY: keep the squared length and the double estimate in the same inline. Both
// ragdoll angle calculations use distinct registers for the estimate and its rounded value.
static inline hkReal inverseLength3(const hkVector4& v) {
    hkReal x = v.x * v.x + v.y * v.y + v.z * v.z;
    if (x <= 0.0f) {
        return hkVector4_sqrtInverseEstimate(0.0f);
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// The angle of a ragdoll motor: the twist axis is the half-way axis of the two frames' axis columns (B's column when
// they cancel), and the angle is that of the reference column of the other frame around it, measured from B's
// reference column.
static inline hkReal hkRagdollMotorCalcAngle(const hkVector4& axisOther, const hkVector4& axisB,
                                             const hkVector4& refOther, const hkVector4& refB, hkVector4& twistAxisOut) {
    hkVector4 twistAxis;
    twistAxis.setAdd4(axisB, axisOther);
    hkSimdReal len = 1.0f / inverseLength3(twistAxis);
    if (len > 1e-16f) {
        twistAxis.mul4(1.0f / len);
    } else {
        twistAxis = axisB;
    }
    hkRotation basis;
    basis.m_col0 = twistAxis;
    hkSetCrossByIndex(basis.m_col1, twistAxis, refB);
    hkSetCrossByIndex(basis.m_col2, basis.m_col1, twistAxis);
    hkReal cosAngle = basis.m_col1.dot3(refOther);
    hkReal sinAngle = basis.m_col2.dot3(refOther);
    hkReal angle = hkMathTypes::hkMath_atan2fApproximation(cosAngle, sinAngle);
    twistAxisOut = twistAxis;
    return angle;
}

// One ragdoll motor row: the motor's begin-Jacobian, motor data and commit, then the stored target angle.
static inline void hkRagdollMotorBuildRow(const hkVector4& motorAxis, hkReal currentAngle, hkReal targetAngle,
                                          hkConstraintMotor* motor, u8* initialized, hkReal* previousTargetAngles, int i,
                                          hkConstraintMotorInput& motorIn,
                                          const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
        if (!*initialized) {
            previousTargetAngles[i] = currentAngle;
            *initialized = 1;
        }
        hk1dAngularVelocityMotorBeginJacobianBody(motorAxis, in, out.m_jacobians, &motorIn);
        motorIn.m_lastResults = ((const hkSolverResults*)(void*)in.unk44)[i];
        motorIn.m_deltaTarget = targetAngle - previousTargetAngles[i];
        motorIn.m_positionError = previousTargetAngles[i] - currentAngle;
        hk1dAngularVelocityMotorInfo info;
        ((hkMotorBuildJacobian*)motor)->hkCalcMotorData((const u8*)&motorIn, (float*)&info);
        hk1dAngularVelocityMotorCommitJacobian(info, in, out);
        if (previousTargetAngles[i] != targetAngle) {
            previousTargetAngles[i] = targetAngle;
        }
}

// HYPOTHESIS: accessors of the atom's runtime data, as inlines (their results are coloured before the named locals).
static inline hkReal* hkRagdollMotorAtom_getPreviousTargetAngles(const hkRagdollMotorConstraintAtom* atom, char* runtime) {
    return (hkReal*)(runtime + atom->m_previousTargetAnglesOffset);
}
static inline u8* hkRagdollMotorAtom_getInitialized(const hkRagdollMotorConstraintAtom* atom, char* runtime) {
    return (u8*)(runtime + atom->m_initializedOffset);
}

// hkRagdollMotorConstraintAtom builder: three motor rows, one per motor, each driving the angle around the
// half-way axis of B's frame and the target frame (B's world rotation times m_targetFrameAinB).
// TODO: clean up: C++ linkage (the atom-list builder calls it by this label).
extern "C" void fn_8028BCD0(const hkRagdollMotorConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkRotation& baseA, const hkRotation& baseB, hkConstraintQueryOut& out) {
    char* runtime = (char*)(void*)in.unk44;
    u8* initialized = hkRagdollMotorAtom_getInitialized(atom, runtime);
    hkReal* previousTargetAngles = hkRagdollMotorAtom_getPreviousTargetAngles(atom, runtime);
    if (atom->m_isEnabled) {
        hkRotation targetFrame;
        hkMatrix3_setMulMat3Mat3(&targetFrame, (const hkMatrix3*)(const hkTransform*)in.m_transformB,
                                 &atom->m_targetFrameAinB);
        hkConstraintMotorInput motorIn;
        motorIn.m_lastResults.m_impulseApplied = 0.0f;
        motorIn.m_lastResults.m_internalSolverData = 0.0f;
        motorIn.m_stepInfo = &in;
        hkAxisIndexTriple axes = lbl_8040F988;
        hkAxisIndexTriple refs = lbl_8040F994;
        for (int i = 0; i < 3; i++) {
            hkConstraintMotor* motor = atom->m_motors[i];
            if (motor) {
                hkVector4 motorAxis;
                // TODO: clean up: double locals give the frsp conversions at their float uses, as in the target.
                double currentAngle =
                    hkRagdollMotorCalcAngle(baseA.getColumn(axes.m_index[i]), baseB.getColumn(axes.m_index[i]),
                                            baseA.getColumn(refs.m_index[i]), baseB.getColumn(refs.m_index[i]),
                                            motorAxis);
                // MATCH-ONLY: one-element array, keeps the target angle in its original register (see ntCollectData).
                double targetAngle[1];
                targetAngle[0] =
                    hkRagdollMotorCalcAngle(targetFrame.getColumn(axes.m_index[i]), baseB.getColumn(axes.m_index[i]),
                                            targetFrame.getColumn(refs.m_index[i]), baseB.getColumn(refs.m_index[i]),
                                            motorAxis);
                hkRagdollMotorBuildRow(motorAxis, currentAngle, targetAngle[0], motor, &initialized[i],
                                       previousTargetAngles, i, motorIn,
                                       in, out);
            } else {
                hkSkipSolverResults(1, out);
            }
        }
    } else {
        hkSkipSolverResults(3, out);
    }
}

int hkRagdollMotorConstraintAtom::numSolverResults() const {
    return 3;
}

// Pulley input: the bodies' rope attachments and the fixed pulley pivots in world space. HYPOTHESIS: names.
struct hkPulleyJacobianInfo {
    hkVector4 m_pivotA;          // 0x00
    hkVector4 m_pivotB;          // 0x10
    hkVector4 m_fixedPivotA;     // 0x20
    hkVector4 m_fixedPivotB;     // 0x30
    hkReal m_ropeLength;         // 0x40
    hkReal m_leverageOnBodyB;    // 0x44
};

// Pulley row (0x40 bytes): the rope directions at A and (scaled by the leverage) at B, then the angular parts.
// The w lanes hold the right-hand side (0x0C) and the inverse of the Jacobian diagonal (0x2C).
// HYPOTHESIS: member names (Havok 4 hk2Lin2AngJacobian?).
struct hkPulleyJacobianRow {
    hkVector4 m_linear[2];  // 0x00
    hkVector4 m_angular[2]; // 0x20
};

// Input of the two-linear row builder. HYPOTHESIS: hkJacobianBuilder::build2LinearAndRhsInfo of the PC SDK; member
// names ours.
struct hkBuild2LinearAndRhsInfo {
    const hkVelocityAccumulator* m_bodyA; // 0x00
    const hkVelocityAccumulator* m_bodyB; // 0x04
    hkVector4 m_pivotA;                   // 0x10
    hkVector4 m_pivotB;                   // 0x20
    hkVector4 m_directionA;               // 0x30
    hkVector4 m_directionB;               // 0x40
    hkVector4 m_fixedPivotA;              // 0x50
    hkVector4 m_fixedPivotB;              // 0x60
    hkReal m_ropeLength;                  // 0x70
    hkReal m_leverageOnBodyB;             // 0x74
    hkReal m_rhsFactor;                   // 0x78
    hkReal m_tau;                         // 0x7C
} __attribute__((aligned(16)));

// HYPOTHESIS: hkpVelocityAccumulator::getCenterOfMassInWorld of the PC SDK.
static inline const hkVector4& hkGetCenterOfMassInWorld(const hkVelocityAccumulator* acc) { return acc->unk40; }

// HYPOTHESIS: hkJacobianBuilder::build2LinearAndRhs of the PC SDK, the two-direction form of hkBuildLinearAndRhs.
static inline void hkBuild2LinearAndRhs(const hkBuild2LinearAndRhsInfo& s, hkPulleyJacobianRow& jac) {
    const hkVector4& directionA = s.m_directionA;
    const hkVector4& directionB = s.m_directionB;
    hkVector4 ropeDirB;
    hkVector4 relA;
    hkVector4 relB;
    hkVector4 crossA;
    hkVector4 crossB;
    hkVector4 ropeA;
    hkVector4 ropeB;
    ropeDirB.setMul4(s.m_leverageOnBodyB, directionB);
    jac.m_linear[0] = directionA;
    jac.m_linear[1] = ropeDirB;
    relA.setSub4(s.m_pivotA, hkGetCenterOfMassInWorld(s.m_bodyA));
    relB.setSub4(s.m_pivotB, hkGetCenterOfMassInWorld(s.m_bodyB));
    crossA.setCross(relA, directionA);
    if (s.m_bodyA->m_matrixIsIdentity) {
        jac.m_angular[0] = crossA;
    } else {
        jac.m_angular[0]._setRotatedDir(hkCoreFromWorld(s.m_bodyA), crossA);
    }
    crossB.setCross(ropeDirB, relB);
    if (s.m_bodyB->m_matrixIsIdentity) {
        jac.m_angular[1] = crossB;
    } else {
        jac.m_angular[1]._setRotatedDir(hkCoreFromWorld(s.m_bodyB), crossB);
    }
    hkVector4 b;
    hkVector4 a;
    a.setMul4(jac.m_angular[0], jac.m_angular[0]);
    b.setMul4(jac.m_angular[1], jac.m_angular[1]);
    hkReal leverage = s.m_leverageOnBodyB;
    const hkVelocityAccumulator* bodyA = s.m_bodyA;
    const hkVelocityAccumulator* bodyB = s.m_bodyB;
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    leverage *= leverage;
    hkSimdReal massInv = 1.1920929e-07f + (leverage * bodyB->unk30(3) + bodyA->unk30(3));
    hkSimdReal angular = a.horizontalAdd3();
    hkSimdReal diag = angular + massInv;
    jac.m_angular[0].w = s.m_tau / diag;
    ropeA.setSub4(s.m_fixedPivotA, s.m_pivotA);
    ropeB.setSub4(s.m_pivotB, s.m_fixedPivotB);
    hkReal lenA = hkVector4_sqrtEstimate(ropeA.lengthSquared3());
    hkReal lenB = hkVector4_sqrtEstimate(ropeB.lengthSquared3());
    hkReal rhs = lenA + s.m_leverageOnBodyB * lenB;
    rhs -= s.m_ropeLength;
    jac.m_linear[0].w = rhs * s.m_rhsFactor;
}

// Schema of the pulley row (0x0C bytes). HYPOTHESIS: the layout past the tag.
struct hk1dPulleySchemaData {
    u32 m_tag;   // 0x00
    u8 unk04[8]; // 0x04
};

// HYPOTHESIS: hkPulleyConstraintBuildJacobian of the PC SDK, inlined into the atom's builder.
static inline void hkPulleyConstraintBuildJacobian(const hkPulleyJacobianInfo& info, const hkConstraintQueryIn& in,
                                                   hkConstraintQueryOut& out) {
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hkJacobianElement* element = (hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    hk1dPulleySchemaData* data = (hk1dPulleySchemaData*)schema;
    hkBuild2LinearAndRhsInfo s;
    s.m_directionA.setSub4(info.m_fixedPivotA, info.m_pivotA);
    s.m_directionB.setSub4(info.m_pivotB, info.m_fixedPivotB);
    if (s.m_directionA.lengthSquared3() > 1.1920929e-07f) {
        s.m_directionA.normalize3();
    } else {
        s.m_directionA = hkTransform::getIdentity().getColumn(0);
    }
    if (s.m_directionB.lengthSquared3() > 1.1920929e-07f) {
        s.m_directionB.normalize3();
    } else {
        s.m_directionB.setNeg4(hkTransform::getIdentity().getColumn(0));
    }
    s.m_bodyA = bodyA;
    s.m_bodyB = bodyB;
    s.m_pivotA = info.m_pivotA;
    s.m_pivotB = info.m_pivotB;
    s.m_fixedPivotA = info.m_fixedPivotA;
    s.m_fixedPivotB = info.m_fixedPivotB;
    s.m_ropeLength = info.m_ropeLength;
    s.m_leverageOnBodyB = info.m_leverageOnBodyB;
    s.m_rhsFactor = in.m_builderParam;
    s.m_tau = in.m_tau;
    hkPulleyJacobianRow* jac = (hkPulleyJacobianRow*)element;
    hkBuild2LinearAndRhs(s, *jac);
    data->m_tag = 0x120B000C;
    element = (hkJacobianElement*)(jac + 1);
    out.m_jacobians = element;
    schema = (hkJacobianSchema*)(data + 1);
    out.m_jacobianSchemas = schema;
}

// hkPulleyConstraintAtom builder: one row keeping lenA + leverage * lenB equal to the rope length, where lenA runs
// from body A's pivot (baseA's translation) to the fixed pivot A and lenB from the fixed pivot B to body B's pivot.
// TODO: clean up: C++ linkage (the atom-list builder calls it by this label).
extern "C" void fn_8028C680(const hkPulleyConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    hkPulleyJacobianInfo info;
    info.m_pivotA = baseA.m_translation;
    info.m_pivotB = baseB.m_translation;
    info.m_fixedPivotA = atom->m_fixedPivotAinWorld;
    info.m_fixedPivotB = atom->m_fixedPivotBinWorld;
    info.m_ropeLength = atom->m_ropeLength;
    info.m_leverageOnBodyB = atom->m_leverageOnBodyB;
    hkPulleyConstraintBuildJacobian(info, in, out);
}

int hkPulleyConstraintAtom::numSolverResults() const {
    return 1;
}

void hkInitHeader(const hkConstraintQueryIn& in, void* solverResults, int solverResultStride, hkConstraintQueryOut& out);
void hkSetInvMassBuildJacobian(const hkVector4& invMassA, const hkVector4& invMassB, const hkConstraintQueryIn& in,
                               hkConstraintQueryOut& out);

// hkSolverBuildJacobianFromAtomsNotContact (declared here at global scope for modifier calls).
extern "C" void fn_80288BC8(u32 atoms, int sizeOfAllAtoms, void* in, int out);

// The query input as raw words: the modifiers copy it with word moves before patching it.
struct hkConstraintQueryInWords {
    u32 w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50;
};

static inline void hkCopyQueryInWords(hkConstraintQueryInWords& d, const hkConstraintQueryInWords& s) {
    d.w00 = s.w00;
    d.w04 = s.w04;
    d.w08 = s.w08;
    d.w0C = s.w0C;
    d.w10 = s.w10;
    d.w14 = s.w14;
    d.w18 = s.w18;
    d.w1C = s.w1C;
    d.w20 = s.w20;
    d.w24 = s.w24;
    d.w28 = s.w28;
    d.w2C = s.w2C;
    d.w30 = s.w30;
    d.w34 = s.w34;
    d.w38 = s.w38;
    d.w3C = s.w3C;
    d.w40 = s.w40;
    d.w44 = s.w44;
    d.w48 = s.w48;
    d.w4C = s.w4C;
    d.w50 = s.w50;
}

// TODO: clean up: hkConstraintAtom::isContact returning a signed char gives the target's direct cntlzw/extsb.
// test (the hkBool version gets the propagation-off form here because of the aligned local).
static inline s8 hkIsContactAtomS8(const hkConstraintAtom* atom) {
    return atom->m_type == hkConstraintAtom::TYPE_CONTACT;
}

// hkSoftContactModifierConstraintAtom::buildJacobianFromSoftContactModifier (map name). Drops the header schema
// already written for the modifier, raises each contact point's minimum (m_internalDataA) by the distance the
// maximum acceleration allows within one step, and builds the child atoms with tau and the two damping terms
// scaled by the atom's tau. HYPOTHESIS: the meaning of in.unk00 / unk04 / unk38 / unk3C.
// TODO: clean up: member signature once the handler table caller is decompiled.
extern "C" void fn_8028CFAC(const hkSoftContactModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    hkReal tau = atom->m_tau;
    out.m_jacobianSchemas = (hkJacobianSchema*)((u8*)(hkJacobianSchema*)out.m_jacobianSchemas - 0x18);
    hkConstraintQueryIn local __attribute__((aligned(16)));
    hkCopyQueryInWords(*(hkConstraintQueryInWords*)&local, *(const hkConstraintQueryInWords*)&in);
    local.m_tau = tau * in.m_tau;
    local.unk38 = tau * in.unk38;
    local.unk3C = tau * in.unk3C;
    hkConstraintAtom* walk = atom->m_child;
    while (walk->getType() >= 0x17) {
        walk = ((hkModifierConstraintAtom*)walk)->m_child;
    }
    hkSimpleContactConstraintAtom* contact = (hkSimpleContactConstraintAtom*)walk;
    hkContactPointProperties* props = contact->getContactPointProperties();
    hkContactPoint* cp = contact->getContactPoints();
    for (int i = contact->m_numContactPoints; i > 0; i--) {
        hkReal dist = cp->m_normal.getSimdAt(3);
        hkReal minDist = dist + atom->m_maxAcceleration * in.unk04 * in.unk00 / atom->m_tau;
        hkReal cur = props->m_internalDataA;
        if (minDist < cur) {
            props->m_internalDataA = minDist;
        }
        cp++;
        props++;
    }
    hkConstraintAtom* child = atom->m_child;
    int childSize = atom->m_childSize;
    if (hkIsContactAtomS8(child)) {
        hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)child, local, out);
    } else {
        fn_80288BC8((u32)child, childSize, &local, (int)&out);
    }
}

int hkSoftContactModifierConstraintAtom::numSolverResults() const {
    return 0;
}

// Copies the query input member by member (the inlined copy constructor: floats as floats, the other members as
// words). TODO: clean up: the word views keep the later pointer reads of the source from being folded into the
// copy (the target reloads in.m_bodyA after the copy).
static inline void hkCopyQueryIn(hkConstraintQueryIn& d, const hkConstraintQueryIn& s) {
    d.unk00.m_value = s.unk00.m_value;
    d.unk04.m_value = s.unk04.m_value;
    d.m_builderParam.m_value = s.m_builderParam.m_value;
    d.m_rhsParam.m_value = s.m_rhsParam.m_value;
    d.unk10.m_value = s.unk10.m_value;
    d.unk14.m_value = s.unk14.m_value;
    d.m_frictionScale.m_value = s.m_frictionScale.m_value;
    d.m_contactRhsScale.m_value = s.m_contactRhsScale.m_value;
    d.m_tau.m_value = s.m_tau.m_value;
    d.m_frictionRhsScale.m_value = s.m_frictionRhsScale.m_value;
    *(u32*)&d.m_bodyA = *(const u32*)&s.m_bodyA;
    *(u32*)&d.m_bodyB = *(const u32*)&s.m_bodyB;
    *(u32*)&d.m_transformA = *(const u32*)&s.m_transformA;
    *(u32*)&d.m_transformB = *(const u32*)&s.m_transformB;
    d.unk38.m_value = s.unk38.m_value;
    d.unk3C.m_value = s.unk3C.m_value;
    *(u32*)&d.unk40 = *(const u32*)&s.unk40;
    *(u32*)&d.unk44 = *(const u32*)&s.unk44;
    *(u32*)&d.m_accumulatorAOffset = *(const u32*)&s.m_accumulatorAOffset;
    *(u32*)&d.m_accumulatorBOffset = *(const u32*)&s.m_accumulatorBOffset;
    *(u32*)&d.unk50 = *(const u32*)&s.unk50;
}

// hkMassChangerModifierConstraintAtom::buildJacobianFromMassChangerModifier (map name). Replaces the modifier's
// header, scales both bodies' inverse masses (accumulator 0x30) by the atom's factors while the child atoms are
// built, then restores them; each phase is announced to the solver with an inverse-mass schema.
// TODO: clean up: member signature once the handler table caller is decompiled.
extern "C" void fn_8028D18C(const hkMassChangerModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    hkConstraintQueryIn local __attribute__((aligned(16)));
    hkCopyQueryIn(local, in);
    hkReal factorA = atom->m_factorA;
    hkReal factorB = atom->m_factorB;
    hkConstraintAtom* child = atom->m_child;
    int childSize = atom->m_childSize;
    out.m_jacobianSchemas = (hkJacobianSchema*)((u8*)(hkJacobianSchema*)out.m_jacobianSchemas - 0x18);
    hkInitHeader(local, NULL, 0, out);
    // TODO: clean up: the non-const view makes the target's reloads of the bodies after hkInitHeader.
    hkConstraintQueryIn& min = const_cast<hkConstraintQueryIn&>(in);
    hkVelocityAccumulator* bodyA = (hkVelocityAccumulator*)min.m_bodyA.m_value;
    hkVelocityAccumulator* bodyB = (hkVelocityAccumulator*)min.m_bodyB.m_value;
    hkTransformCopyQuad savedA;
    hkTransformCopy_getQuad(savedA, bodyA->unk30);
    hkTransformCopyQuad savedB;
    hkTransformCopy_getQuad(savedB, bodyB->unk30);
    hkVector4 scaledA;
    scaledA.setMul4(factorA, *(const hkVector4*)&savedA);
    hkVector4 scaledB;
    scaledB.setMul4(factorB, *(const hkVector4*)&savedB);
    bodyA->unk30.mul4(factorA);
    bodyB->unk30.mul4(factorB);
    hkSetInvMassBuildJacobian(scaledA, scaledB, local, out);
    if (child->isContact()) {
        hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)child, local, out);
    } else {
        fn_80288BC8((u32)child, childSize, &local, (int)&out);
    }
    hkTransformCopy_setQuad(bodyA->unk30, savedA);
    hkTransformCopy_setQuad(bodyB->unk30, savedB);
    hkSetInvMassBuildJacobian(*(const hkVector4*)&savedA, *(const hkVector4*)&savedB, local, out);
}

int hkMassChangerModifierConstraintAtom::numSolverResults() const {
    return 0;
}

extern "C" void fn_80295148(hkSimpleContactConstraintDataInfo* info);

// Remove the modifier header and update the contact at the end of the modifier chain before processing the child.
extern "C" void fn_8028D474(const hkViscousSurfaceModifierConstraintAtom* atom, const hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    out.m_jacobianSchemas = (hkJacobianSchema*)((u8*)(hkJacobianSchema*)out.m_jacobianSchemas - 0x18);
    hkConstraintQueryIn local __attribute__((aligned(16)));
    hkCopyQueryInFields(&local, &in);
    hkConstraintAtom* walk = atom->m_child;
    while (walk->getType() >= 0x17) {
        walk = ((hkModifierConstraintAtom*)walk)->m_child;
    }
    hkSimpleContactConstraintAtom* contact = (hkSimpleContactConstraintAtom*)walk;
    fn_80295148(&contact->m_info);

    hkConstraintAtom* child = atom->m_child;
    int childSize = atom->m_childSize;
    if (hkIsContactAtomS8(child)) {
        hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)child, local, out);
    } else {
        fn_80288BC8((u32)child, childSize, &local, (int)&out);
    }
}

extern "C" int fn_8028D5C8(u32) {
    return 0;
}

// hkMovingSurfaceModifierConstraintAtom::buildJacobianFromMovingSurfaceModifier (HYPOTHESIS: name). Replaces the
// modifier's header (the solver results are the child contact atom's point properties), takes the part of the
// surface velocity that is tangent to the first contact normal, adds it to body A's velocity while the child
// atoms are built and announces it to the solver with add-velocity schemas (added, then removed).
// TODO: clean up: member signature once the handler table caller is decompiled.
extern "C" void fn_8028D5D0(const hkMovingSurfaceModifierConstraintAtom* atom, hkConstraintQueryIn& in,
                            const hkTransform& baseA, const hkTransform& baseB, hkConstraintQueryOut& out) {
    hkTransformCopyQuad vel;
    hkTransformCopy_getQuad(vel, atom->m_velocity);
    hkSimpleContactConstraintAtom* contact = (hkSimpleContactConstraintAtom*)atom->m_child;
    hkConstraintAtom* child = atom->m_child;
    int childSize = atom->m_childSize;
    hkConstraintQueryIn local __attribute__((aligned(16)));
    hkCopyQueryIn(local, in);
    out.m_jacobianSchemas = (hkJacobianSchema*)((u8*)(hkJacobianSchema*)out.m_jacobianSchemas - 0x18);
    hkInitHeader(in, contact->getContactPointProperties(), sizeof(hkContactPointProperties), out);
    hkVector4 tangent;
    hkTransformCopyQuad normal;
    hkTransformCopy_getQuad(normal, contact->getContactPoints()->m_normal);
    const hkVector4& v = *(const hkVector4*)&vel;
    const hkVector4& n = *(const hkVector4*)&normal;
    hkReal dot = n.dot3(v);
    hkVelocityAccumulator* bodyA = (hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA;
    tangent = v;
    tangent.subMul4(dot, n);
    tangent.setNeg4(tangent);
    hkAddVelocityBuildJacobian(tangent, local, out);
    hkTransformCopyQuad saved;
    hkTransformCopy_getQuad(saved, bodyA->m_linearVel);
    bodyA->m_linearVel.add4(tangent);
    if (child->isContact()) {
        hkSimpleContactConstraintDataBuildJacobian(contact, local, out);
    } else {
        fn_80288BC8((u32)child, childSize, &local, (int)&out);
    }
    hkTransformCopy_setQuad(bodyA->m_linearVel, saved);
    tangent.setNeg4(tangent);
    hkAddVelocityBuildJacobian(tangent, local, out);
}

extern "C" int fn_8028D898(u32) {
    return 0;
}

// The end of a constraint's rows writes nothing. HYPOTHESIS: parameters.
void hkEndConstraints() {}

// Out-of-line copies of templates the atom-list builder calls (hkAddByteOffsetCpuPtr<void*>,
// hkAddByteOffsetConst<const hkConstraintAtom>, hkPadSpu<void*>::operator=); they keep their map labels.
extern "C" void* fn_8028D8A4(void* base, int offset) {
    return (char*)base + offset;
}

extern "C" const void* fn_8028D8AC(const void* base, int offset) {
    return (const char*)base + offset;
}

extern "C" void** fn_8028D8B4(void** slot, void* value) {
    *slot = value;
    return slot;
}

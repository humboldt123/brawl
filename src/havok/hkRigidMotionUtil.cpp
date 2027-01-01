// Havok translation unit hkRigidMotionUtil.o (main.dol 0x802E61F0-0x802E7878).
// Functions in address order:
//   0x802E61F0  1496  hkRigidMotionUtilStep
//   0x802E67C8  1344  _stepMotionState
//   0x802E6D08     8  hkAddByteOffset<8hkMotion>
//   0x802E6D10   552  hkRigidMotionUtilApplyForcesAndStep
//   0x802E6F38     8  __opQ28hkMotion10MotionType
//   0x802E6F40    76  setReciprocal4
//   0x802E6F8C    68  mul4
//   0x802E6FD0  1412  hkRigidMotionUtilApplyForcesAndBuildAccumulators
//   0x802E7554   788  hkRigidMotionUtilApplyAccumulators
//   0x802E7868     8  getSumAngularVel
//   0x802E7870     8  setDeactivationCounter
// Opt-in: the quaternion product reads the real parts through the accessor.
#define HK_QUATERNION_SETMUL_REAL_REFS
#include <havok/hkMotion.h>
#include <havok/hkRigidMotionUtil.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkMath.h>
#include <havok/hkStepInfo.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkTransform.h>
#include <havok/hkMatrix3.h>
#include <havok/hkRotation.h>
#include <havok/hkQuaternion.h>
#include <havok/hkSweptTransform.h>

// Moves the motion state over the step: the end of the swept transform becomes its start, the linear and angular
// velocities are clipped to the motion state's maxima and integrated (the rotation through a polynomial
// approximation of the half-angle quaternion), and the transform is rebuilt from the new end pose. Inlined by
// hkRigidMotionUtilStep; its weak copy is called by the two loops compiled without inlining.
inline void hkSweptTransformUtil::_stepMotionState(const hkStepInfo& info, hkVector4& linearVelocity,
                                                   hkVector4& angularVelocity, hkMotionState& motionState) {
    hkSweptTransform& st = motionState.m_sweptTransform;
    st.m_centerOfMass0 = st.m_centerOfMass1;
    st.m_centerOfMass0.w = info.m_startTime;
    hkReal linVelSq = linearVelocity.lengthSquared3();
    if (linVelSq > motionState.m_maxLinearVelocity * motionState.m_maxLinearVelocity) {
        linearVelocity.mul4(motionState.m_maxLinearVelocity * hkVector4_sqrtInverseEstimate(linVelSq));
    }
    st.m_centerOfMass1.addMul4(info.m_deltaTime, linearVelocity);
    st.m_centerOfMass1.w = info.m_invDeltaTime;
    hkQuaternion rotation = st.m_rotation1;
    st.m_rotation0 = rotation;
    hkQuaternion dq;
    dq.m_vec.setMul4(0.5f * info.m_deltaTime, angularVelocity);
    // x = (angle / pi)^2 with angle = 2 |dq|; the clip keeps it below 0.9.
    hkReal x = 0.40528470f * dq.m_vec.lengthSquared3();
    hkReal maxAngle = info.m_deltaTime * motionState.m_maxAngularVelocity;
    hkReal clip = (0.9f < maxAngle) ? 0.9f : maxAngle;
    if (x <= clip * clip) {
        hkReal x2 = x * x;
        hkReal dw = 1.0f - 0.82294798f * x - 0.13052900f * x2 - x2 * (0.04440800f * x);
        dq.m_vec.w = dw;
    } else {
        hkReal scale = clip * hkVector4_sqrtInverseEstimate(x);
        x = clip * clip;
        hkReal x2 = x * x;
        angularVelocity.mul4(scale);
        dq.m_vec.mul4(scale);
        hkReal dw = 1.0f - 0.82294798f * x - 0.13052900f * x2 - x2 * (0.04440800f * x);
        dq.m_vec.w = dw;
    }
    rotation.setMul(dq, rotation);
    hkReal lenSq = rotation.m_vec.lengthSquared4();
    hkReal inv = lenSq ? hkVector4_sqrtInverseEstimate(lenSq) : 0.0f;
    rotation.m_vec.mul4(inv);
    motionState.m_deltaAngle.setAdd4(dq.m_vec, dq.m_vec);
    motionState.m_deltaAngle.w = 3.14159274f * (1.0f / hkVector4_sqrtInverseEstimate(x));
    st.m_rotation1 = rotation;
    calcTransAtT1(st, motionState.m_transform);
}

// Steps the motions of the entities over the step without touching their velocities (no forces, no solver).
void hkRigidMotionUtil::hkRigidMotionUtilStep(const hkStepInfo& info, hkEntity** entities, int numEntities,
                                              int motionOffset) {
    for (int i = numEntities - 1; i >= 0; entities++, i--) {
        hkMotion* motion = (hkMotion*)((char*)*entities + motionOffset);
        hkSweptTransformUtil::_stepMotionState(info, motion->m_linearVelocity, motion->m_angularVelocity,
                                               motion->getMotionState());
    }
}

template hkMotion* hkAddByteOffset<hkMotion>(hkMotion*, int);

// BYTES: the two step loops are compiled without inlining; every accessor is a call to its out-of-line copy.
#pragma push
#pragma dont_inline on
// Integrates the motions of the entities without a solver: gravity and damping on the velocities, then the motion
// state step. A thin box keeps its angular momentum (not its angular velocity) over the step.
void hkRigidMotionUtil::hkRigidMotionUtilApplyForcesAndStep(const hkStepInfo& info, const hkVector4& deltaVel,
                                                            hkEntity** entities, int numEntities, int motionOffset) {
    for (int i = numEntities - 1; i >= 0; entities++, i--) {
        hkMotion* motion = hkAddByteOffset((hkMotion*)*entities, motionOffset);
        switch (motion->m_type) {
        case hkMotion::MOTION_THIN_BOX_INERTIA: {
            motion->m_linearVelocity.add4(deltaVel);
            {
                hkReal deltaTime = info.m_deltaTime;
                motion->m_linearVelocity.mul4(
                    hkMath::max2f(0.0f, 1.0f - deltaTime * motion->m_motionState.m_linearDamping));
                motion->m_angularVelocity.mul4(
                    hkMath::max2f(0.0f, 1.0f - deltaTime * motion->m_motionState.m_angularDamping));
            }
            hkVector4 angularMomentum;
            hkVector4 localVelocity;
            localVelocity.setRotatedInverseDir(motion->getTransform().getRotation(), motion->m_angularVelocity);
            hkVector4 inertia;
            inertia.setReciprocal4(motion->m_inertiaAndMassInv);
            localVelocity.mul4(inertia);
            angularMomentum.setRotatedDir(motion->getTransform().getRotation(), localVelocity);
            hkSweptTransformUtil::_stepMotionState(info, motion->m_linearVelocity, motion->m_angularVelocity,
                                                   motion->m_motionState);
            hkVector4 localMomentum;
            localMomentum.setRotatedInverseDir(motion->getTransform().getRotation(), angularMomentum);
            localMomentum.mul4(motion->m_inertiaAndMassInv);
            motion->m_angularVelocity.setRotatedDir(motion->getTransform().getRotation(), localMomentum);
            break;
        }
        case hkMotion::MOTION_FIXED:
            break;
        default:
            motion->m_linearVelocity.add4(deltaVel);
            {
                hkReal deltaTime = info.m_deltaTime;
                motion->m_linearVelocity.mul4(
                    hkMath::max2f(0.0f, 1.0f - deltaTime * motion->m_motionState.m_linearDamping));
                motion->m_angularVelocity.mul4(
                    hkMath::max2f(0.0f, 1.0f - deltaTime * motion->m_motionState.m_angularDamping));
            }
            // fall through
        case hkMotion::MOTION_KEYFRAMED:
            hkSweptTransformUtil::_stepMotionState(info, motion->m_linearVelocity, motion->m_angularVelocity,
                                                   motion->m_motionState);
            break;
        }
    }
}

#pragma pop

// Lane-wise reciprocal. A zero w lane gives 1.0f.
void hkVector4::setReciprocal4(const hkVector4& a) {
    x = 1.0f / a.x;
    y = 1.0f / a.y;
    z = 1.0f / a.z;
    if (a.w != 0.0f) {
        w = 1.0f / a.w;
    } else {
        w = 1.0f;
    }
}

// Lane-wise product in place: this *= a.
void hkVector4::mul4(const hkVector4& a) {
    x *= a.x;
    y *= a.y;
    z *= a.z;
    w *= a.w;
}

// max(a, b) inline (the step loops above call hkMath::max2f out of line).
static inline hkReal hkRigidMotionUtil_max2(hkReal a, hkReal b) { return a > b ? a : b; }

// hkRigidMotionUtilApplyForcesAndBuildAccumulators: damps the velocities of the entities' motions and builds one
// velocity accumulator per entity (0x80 bytes each); returns the accumulator after the last one. Box inertias get
// the transposed rotation as the accumulator frame and their angular velocity in that frame; spheres, keyframed and
// fixed motions an identity (or zero) frame. HYPOTHESIS: the parameters (accumulatorsBase is not read).
extern "C" hkVelocityAccumulator* fn_802E6FD0(const hkStepInfo& info, hkEntity* const* entities, int numEntities,
                                               int motionOffset, char* accumulatorsBase,
                                               hkVelocityAccumulator* accumulators) {
    for (int i = numEntities - 1; i >= 0; entities++, accumulators++, i--) {
        hkMotion* motion = (hkMotion*)((char*)*entities + motionOffset);
        hkVelocityAccumulator* acc = accumulators;
        switch (motion->m_type) {
        case hkMotion::MOTION_INVALID:
        case hkMotion::MOTION_BOX_INERTIA:
        case hkMotion::MOTION_STABILIZED_BOX_INERTIA:
        case hkMotion::MOTION_THIN_BOX_INERTIA: {
            hkReal deltaTime = info.m_deltaTime;
            motion->m_linearVelocity.mul4(
                hkRigidMotionUtil_max2(0.0f, 1.0f - deltaTime * motion->m_motionState.m_linearDamping));
            motion->m_angularVelocity.mul4(
                hkRigidMotionUtil_max2(0.0f, 1.0f - deltaTime * motion->m_motionState.m_angularDamping));
            ((hkMatrix3*)&acc->unk50)->setTranspose(*(const hkMatrix3*)&motion->getTransform().getRotation());
            acc->m_type = 0;
            acc->unk30 = motion->m_inertiaAndMassInv;
            acc->m_linearVel = motion->m_linearVelocity;
            const hkSweptTransform& st = motion->m_motionState.m_sweptTransform;
            // TODO: clean up (the split product gives the target's register order).
            hkReal d = info.m_startTime - st.m_centerOfMass0.w;
            hkReal t = st.m_centerOfMass1.w;
            t = d * t;
            acc->unk40.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
            acc->m_angularVel._setRotatedDir(*(const hkRotation*)&acc->unk50, motion->m_angularVelocity);
            acc->m_matrixIsIdentity = false;
            *(u32*)acc->unk08 = motion->m_motionState.m_deactivationClass;
            acc->unk4 = motion->m_motionState.m_deactivationCounter;
            break;
        }
        case hkMotion::MOTION_SPHERE_INERTIA:
        case hkMotion::MOTION_STABILIZED_SPHERE_INERTIA: {
            hkReal deltaTime = info.m_deltaTime;
            motion->m_linearVelocity.mul4(
                hkRigidMotionUtil_max2(0.0f, 1.0f - deltaTime * motion->m_motionState.m_linearDamping));
            motion->m_angularVelocity.mul4(
                hkRigidMotionUtil_max2(0.0f, 1.0f - deltaTime * motion->m_motionState.m_angularDamping));
            acc->m_type = 0;
            acc->unk30 = motion->m_inertiaAndMassInv;
            const hkSweptTransform& st = motion->m_motionState.m_sweptTransform;
            // TODO: clean up (the split product gives the target's register order).
            hkReal d = info.m_startTime - st.m_centerOfMass0.w;
            hkReal t = st.m_centerOfMass1.w;
            t = d * t;
            acc->unk40.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
            acc->m_angularVel = motion->m_angularVelocity;
            acc->m_linearVel = motion->m_linearVelocity;
            ((hkMatrix3*)&acc->unk50)->setIdentity();
            acc->m_matrixIsIdentity = true;
            *(u32*)acc->unk08 = motion->m_motionState.m_deactivationClass;
            acc->unk4 = motion->m_motionState.m_deactivationCounter;
            break;
        }
        case hkMotion::MOTION_FIXED:
            acc->m_type = 1;
            acc->m_matrixIsIdentity = true;
            acc->unk30.setZero4();
            acc->m_linearVel.setZero4();
            acc->m_angularVel.setZero4();
            acc->unk40.setZero4();
            ((hkMatrix3*)&acc->unk50)->setZero();
            break;
        case hkMotion::MOTION_KEYFRAMED:
            acc->m_type = 1;
            acc->unk30.setZero4();
            acc->unk40 = motion->m_motionState.m_sweptTransform.m_centerOfMass1;
            acc->m_angularVel = motion->m_angularVelocity;
            acc->m_linearVel = motion->m_linearVelocity;
            ((hkMatrix3*)&acc->unk50)->setIdentity();
            acc->m_matrixIsIdentity = true;
            break;
        }
    }
    return accumulators;
}

#pragma push
#pragma dont_inline on
// Writes the solver's velocities back into the motions and steps them. The accumulators follow the order of the
// entities (0x80 bytes each); how the summed velocities turn into the motion's velocities depends on the motion
// type (box inertias keep the angular velocity in the solver's local frame).
void hkRigidMotionUtil::hkRigidMotionUtilApplyAccumulators(const hkStepInfo& info,
                                                           hkVelocityAccumulator* accumulators, hkEntity** entities,
                                                           int numEntities, int motionOffset, void* unk5) {
    hkVelocityAccumulator* accumulator = accumulators;
    for (int i = numEntities - 1; i >= 0; entities++, accumulator++, i--) {
        hkMotion* motion = hkAddByteOffset((hkMotion*)*entities, motionOffset);
        switch (motion->m_type) {
        case hkMotion::MOTION_INVALID:
        case hkMotion::MOTION_THIN_BOX_INERTIA: {
            motion->m_linearVelocity = *accumulator->getSumLinearVel();
            motion->m_angularVelocity._setRotatedDir(motion->getTransform().getRotation(),
                                                     *accumulator->getSumAngularVel());
            motion->setDeactivationCounter(accumulator->unk4);
            hkVector4 angularMomentum;
            hkVector4 localVelocity;
            localVelocity.setRotatedInverseDir(motion->getTransform().getRotation(), motion->m_angularVelocity);
            hkVector4 inertia;
            inertia.setReciprocal4(motion->m_inertiaAndMassInv);
            localVelocity.mul4(inertia);
            angularMomentum.setRotatedDir(motion->getTransform().getRotation(), localVelocity);
            hkSweptTransformUtil::_stepMotionState(info, motion->m_linearVelocity, motion->m_angularVelocity,
                                                   motion->m_motionState);
            motion->m_linearVelocity = accumulator->m_linearVel;
            hkVector4 localMomentum;
            localMomentum.setRotatedInverseDir(motion->getTransform().getRotation(), angularMomentum);
            localMomentum.mul4(motion->m_inertiaAndMassInv);
            motion->m_angularVelocity.setRotatedDir(motion->getTransform().getRotation(), localMomentum);
            break;
        }
        case hkMotion::MOTION_STABILIZED_BOX_INERTIA:
            accumulator->getSumAngularVel()->setRotatedDir(motion->getTransform().getRotation(),
                                                           *accumulator->getSumAngularVel());
            accumulator->m_angularVel = *accumulator->getSumAngularVel();
            accumulator->m_linearVel = *accumulator->getSumLinearVel();
            goto SPHERE;
        case hkMotion::MOTION_STABILIZED_SPHERE_INERTIA:
            accumulator->m_angularVel = *accumulator->getSumAngularVel();
            accumulator->m_linearVel = *accumulator->getSumLinearVel();
            goto SPHERE;
        case hkMotion::MOTION_KEYFRAMED:
            accumulator->m_linearVel = motion->m_linearVelocity;
            accumulator->m_angularVel = motion->m_angularVelocity;
            *accumulator->getSumLinearVel() = motion->m_linearVelocity;
            *accumulator->getSumAngularVel() = motion->m_angularVelocity;
            goto STEP;
        case hkMotion::MOTION_BOX_INERTIA:
            accumulator->getSumAngularVel()->setRotatedDir(motion->getTransform().getRotation(),
                                                           *accumulator->getSumAngularVel());
            accumulator->m_angularVel._setRotatedDir(motion->getTransform().getRotation(), accumulator->m_angularVel);
            // fall through
        case hkMotion::MOTION_SPHERE_INERTIA:
        SPHERE:
            motion->setDeactivationCounter(accumulator->unk4);
        STEP:
            hkSweptTransformUtil::_stepMotionState(info, *accumulator->getSumLinearVel(),
                                                   *accumulator->getSumAngularVel(), motion->m_motionState);
            motion->m_linearVelocity = accumulator->m_linearVel;
            motion->m_angularVelocity = accumulator->m_angularVel;
            break;
        }
    }
}
#pragma pop

hkVector4* hkVelocityAccumulator::getSumAngularVel() {
    return reinterpret_cast<hkVector4*>(reinterpret_cast<char*>(this) + 0x50);
}

void hkMotion::setDeactivationCounter(int deactivationCounter) {
    m_motionState.m_deactivationCounter = deactivationCounter;
}

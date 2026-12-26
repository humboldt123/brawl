// Brawl physics wrapper translation unit ph_ik_two_joint_solver.o (main.dol 0x800985D8-0x80099978).
// Not yet decompiled. Functions in address order with their map names:
//   0x800985D8   208  init
//   0x800986A8     4  init
//   0x800986AC   576  update (fn_800986AC)
//   0x800988EC  1320  updateToeInsideCurve (fn_800988EC)
//   0x80098E14  2336  updateToeCurve (fn_80098E14)
//   0x80099734   156  setSolverParamData
//   0x800997D0    64  isHaveNodeFromhkIndex
//   0x80099810    20  savedParam
//   0x80099824    20  applyParam
//   0x80099838   320  updateInsideStepDir (fn_80099838)
#include <math.h>
#include <ph/phIkTwoJointSolver.h>
#include <havok/hkMatrix4.h>
#include <havok/hkPose.h>

// HYPOTHESIS: the static zero vector of hkVector4.o (copied there during static initialisation).
extern hkVector4 lbl_80532550;

void phIkTwoJointSolver::SetupInfo::init() {
    unk00 = -1;
    unk04[0] = -1;
    unk04[1] = -1;
    unk04[2] = -1;
    unk04[3] = -1;
    unk10 = hkVector4(-1.0f, 0.0f, 0.0f, 0.0f);
    unk20[0] = -1.0f;
    unk20[1] = 1.0f;
    unk20[2] = 1.0f;
    unk20[3] = 1.0f;
    unk30 = lbl_80532550;
    unk40 = lbl_80532550;
    unk50[0] = 3.1415927f;
    unk50[1] = 3.1415927f;
    unk58[0] = 5.0f;
    unk58[1] = 5.0f;
}

void phIkTwoJointSolver::init() {}

void phIkTwoJointSolver::setSolverParamData(const f32* param) {
    f32 cos0 = cos(0.017453292f * param[0]);
    f32 angle1 = 0.017453292f * param[1];
    m_cosAngle0 = cos0;
    m_cosAngle1 = cos(angle1);
    unk38 = 1.0f;
    unk3C = 1.0f;
    m_param68[0] = param[4];
    m_param68[1] = param[5];
    m_param[0] = 0.017453292f * param[6];
    m_param[1] = 0.017453292f * param[7];
}

bool phIkTwoJointSolver::isHaveNodeFromhkIndex(int hkIndex) const {
    if (hkIndex == m_hkIndex[0] || hkIndex == m_hkIndex[1] || hkIndex == m_hkIndex[2] || hkIndex == m_hkIndex[3]) {
        return true;
    }
    return false;
}

void phIkTwoJointSolver::savedParam() {
    m_savedParam[0] = m_param[0];
    m_savedParam[1] = m_param[1];
}

void phIkTwoJointSolver::applyParam() {
    m_param[0] = m_savedParam[0];
    m_param[1] = m_savedParam[1];
}

// Reciprocal square root (estimate plus one Newton step, +infinity for x <= 0) in the order the ph units use.
static inline hkReal phIkSqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    hkReal r = (hkReal)__frsqrte(x);
    return (0.5f * r) * (3.0f - r * (x * r));
}

// Same, with the estimate kept in double until the Newton step (frsqrte and frsp in separate registers).
static inline hkReal phIkSqrtInverseD(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * (3.0f - r * (x * r));
}

// Interface of the Havok two-joint IK solver (hkTwoJointsIkSolver.o, not decompiled yet; no header exists).
struct hkTwoJointsIkSolver {
    struct Setup {
        s16 m_firstJointIdx;          // 0x00
        s16 m_secondJointIdx;         // 0x02
        s16 m_endBoneIdx;             // 0x04
        hkVector4 m_hingeAxisLS;      // 0x10
        hkReal m_cosineMaxHingeAngle; // 0x20
        hkReal m_cosineMinHingeAngle; // 0x24
        hkReal m_firstJointIkGain;    // 0x28
        hkReal m_secondJointIkGain;   // 0x2C
        hkVector4 m_endTargetMS;      // 0x30

        Setup() {
            m_firstJointIdx = -1;
            m_secondJointIdx = -1;
            m_endBoneIdx = -1;
            m_hingeAxisLS = hkVector4Zero;
            m_cosineMaxHingeAngle = -1.0f;
            m_cosineMinHingeAngle = 1.0f;
            m_firstJointIkGain = 1.0f;
            m_secondJointIkGain = 1.0f;
            m_endTargetMS = hkVector4Zero;
        }
    };
    static hkBool solve(const Setup& setup, hkPose& pose);
};

// update: pulls the heel target down when it is out of reach, then runs the Havok two-joint solver on the
// three nodes.
extern "C" void fn_800986AC(phIkTwoJointSolver* self, hkPose* pose) {
    hkArray<hkQsTransform>& modelSpace = pose->accessPoseModelSpace();
    // TODO: clean up: the set-up block is reached through a cast until the solver header embeds SetupInfo.
    phIkTwoJointSolver::SetupInfo& info = *(phIkTwoJointSolver::SetupInfo*)((char*)self + 0x10);
    self->m_endPosition = modelSpace[self->m_hkIndex[2]].m_translation;
    hkVector4 diff;
    hkVector4 base(info.unk30.x, self->m_stressRef[1], info.unk30.z, 0.0f);
    diff.setSub4(info.unk30, base);
    hkReal distance = 1.0f / phIkSqrtInverseD(diff.lengthSquared3());
    self->m_inReach = 1;
    hkReal reach = self->m_param68[0] * self->m_reachScale;
    if (distance >= reach) {
        info.unk30.y -= distance - reach;
        self->m_inReach = 0;
    }
    hkTwoJointsIkSolver::Setup setup;
    setup.m_firstJointIdx = self->m_hkIndex[0];
    setup.m_secondJointIdx = self->m_hkIndex[1];
    setup.m_endBoneIdx = self->m_hkIndex[2];
    setup.m_hingeAxisLS = info.unk10;
    setup.m_cosineMaxHingeAngle = self->m_cosAngle0;
    setup.m_cosineMinHingeAngle = self->m_cosAngle1;
    setup.m_firstJointIkGain = self->unk38;
    setup.m_secondJointIkGain = self->unk3C;
    setup.m_endTargetMS = info.unk30;
    hkTwoJointsIkSolver::solve(setup, *pose);
}

// Interface of the Havok look-at IK solver (hkLookAtIkSolver.o, not decompiled yet; no header exists).
struct hkLookAtIkSolver {
    struct Setup {
        hkVector4 m_fwdLS;          // 0x00
        hkVector4 m_eyePositionLS;  // 0x10
        hkReal m_limitAngle;        // 0x20
    };
    static hkBool solve(const Setup& setup, const hkVector4& targetMS, hkReal gain, hkQsTransform& boneModelSpace);
};

// HYPOTHESIS: the static identity quaternion (bss, filled during static initialisation).
extern hkQuaternion lbl_80532500;

static inline void phIkNormalize3(hkVector4& v) {
    hkReal lenSq = v.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = phIkSqrtInverse(lenSq);
    }
    v.mul4(inv);
}

static inline void phIkNormalize3D(hkVector4& v) {
    hkReal lenSq = v.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = phIkSqrtInverseD(lenSq);
    }
    v.mul4(inv);
}

// TODO: clean up: 99.86: the eye normalization keeps its squared length in f4 (target f3); the second
// assignment of eye and the copy through translation reproduce dead stack stores of the target.
// updateToeInsideCurve: turns the end node towards the point one unit along its y axis, seen from the node.
extern "C" void fn_800988EC(phIkTwoJointSolver* self, hkPose* pose) {
    hkQsTransform endTransform;
    hkMatrix4 matrix;
    hkLookAtIkSolver::Setup setup;
    hkReal m[16];
    hkQsTransform local;
    hkQsTransform pointTransform;
    hkQsTransform inverse;
    hkVector4 middle;
    hkVector4 end;
    hkVector4 forward;
    hkVector4 point;
    hkVector4 eye;
    hkVector4 target;
    hkVector4 translation;

    hkArray<hkQsTransform>& modelSpace = pose->accessPoseModelSpace();
    hkQsTransform* endBone = pose->accessBoneModelSpace(self->m_hkIndex[2], 1);
    middle = modelSpace[self->m_hkIndex[1]].m_translation;
    end = modelSpace[self->m_hkIndex[2]].m_translation;
    endTransform = modelSpace[self->m_hkIndex[2]];
    endTransform.get4x4ColumnMajor(m);
    matrix.set4x4ColumnMajor(m);
    point = matrix.m_col1;
    hkReal lenSq = point.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = phIkSqrtInverse(lenSq);
    }
    point.mul4(inv);
    point.add4(end);
    inverse.setInverse(endTransform);
    pointTransform.m_translation = point;
    pointTransform.m_rotation = lbl_80532500;
    pointTransform.m_scale.set(1.0f, 1.0f, 1.0f, 1.0f);
    local.setMul(inverse, pointTransform);
    translation = local.m_translation;
    forward = translation;
    phIkNormalize3(forward);
    if (self->m_stepDirMode == 1) {
        forward.setNeg4(forward);
    }
    if (!self->m_useStepDir) {
        eye.setSub4(middle, end);
        phIkNormalize3D(eye);
    } else {
        eye = self->m_insideStepDir;
    }
    eye = self->m_insideStepDir;
    target = end;
    target.add4(self->m_normal);
    setup.m_fwdLS = forward;
    setup.m_eyePositionLS = eye;
    setup.m_limitAngle = self->m_param[0];
    hkLookAtIkSolver::solve(setup, target, self->unk38, *endBone);
}

// TODO: clean up: 99.44: the toe direction's normalization keeps its factor in f0 (target f12) through the cross
// products; the second copy through translation reproduces a dead stack store of the target.
// updateToeCurve: pulls the toe target down when it is out of reach, then turns the end node so that its forward
// axis points at the toe node.
extern "C" void fn_80098E14(phIkTwoJointSolver* self, hkPose* pose) {
    hkQsTransform endTransform;
    hkLookAtIkSolver::Setup setup;
    hkQsTransform local;
    hkQsTransform pointTransform;
    hkQsTransform inverse;
    hkVector4 middle;
    hkVector4 end;
    hkVector4 toe;
    hkVector4 diff;
    hkVector4 base;
    hkVector4 offset;
    hkVector4 eye;
    hkVector4 legDir;
    hkVector4 toeDir;
    hkVector4 side;
    hkVector4 up;
    hkVector4 target;
    hkVector4 forward;
    hkVector4 toePosition;
    hkVector4 translation;

    hkArray<hkQsTransform>& modelSpace = pose->accessPoseModelSpace();
    // TODO: clean up: the set-up block is reached through a cast until the solver header embeds SetupInfo.
    phIkTwoJointSolver::SetupInfo& info = *(phIkTwoJointSolver::SetupInfo*)((char*)self + 0x10);
    middle = modelSpace[self->m_hkIndex[1]].m_translation;
    end = modelSpace[self->m_hkIndex[2]].m_translation;
    toe = modelSpace[self->m_hkIndex[3]].m_translation;
    base.set(info.unk40.x, self->m_stressRef[1], info.unk40.z, 0.0f);
    diff.setSub4(info.unk40, base);
    hkReal distance = 1.0f / phIkSqrtInverseD(diff.lengthSquared3());
    self->unk05 = 1;
    if (distance >= self->m_param68[1]) {
        info.unk40.y -= distance - self->m_param68[1];
        self->unk05 = 0;
    }
    offset.setSub4(info.unk40, end);
    hkQsTransform* endBone = pose->accessBoneModelSpace(self->m_hkIndex[2], 1);
    if (!self->m_useStepDir) {
        legDir.setSub4(middle, end);
        phIkNormalize3(legDir);
        toeDir.setSub4(toe, end);
        phIkNormalize3(toeDir);
        side.setCross(toeDir, legDir);
        phIkNormalize3(side);
        up.setCross(legDir, side);
        phIkNormalize3(up);
        eye = up;
    } else {
        eye.setSub4(toe, end);
        phIkNormalize3D(eye);
    }
    target.setAdd4(end, offset);
    toePosition = modelSpace[self->m_hkIndex[3]].m_translation;
    endTransform = modelSpace[self->m_hkIndex[2]];
    inverse.setInverse(endTransform);
    pointTransform.m_translation = toePosition;
    pointTransform.m_rotation = lbl_80532500;
    pointTransform.m_scale.set(1.0f, 1.0f, 1.0f, 1.0f);
    local.setMul(inverse, pointTransform);
    translation = local.m_translation;
    forward = translation;
    phIkNormalize3(forward);
    setup.m_fwdLS = forward;
    setup.m_eyePositionLS = eye;
    setup.m_limitAngle = self->m_param[1];
    hkLookAtIkSolver::solve(setup, target, self->unk38, *endBone);
}

// updateInsideStepDir: the y axis of node m_hkIndex[2] in model space, normalized, flipped in mode 1.
extern "C" void fn_80099838(phIkTwoJointSolver* self, hkPose* pose) {
    hkMatrix4 matrix;
    hkReal transform[16];
    hkArray<hkQsTransform>& modelSpace = pose->accessPoseModelSpace();
    modelSpace[self->m_hkIndex[2]].get4x4ColumnMajor(transform);
    matrix.set4x4ColumnMajor(transform);
    self->m_insideStepDir = matrix.m_col1;
    hkReal lenSq = self->m_insideStepDir.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) { // TODO: clean up: compared with inv (not 0.0f) for the fcmpu operand order
        inv = phIkSqrtInverse(lenSq);
    }
    self->m_insideStepDir.mul4(inv);
    if (self->m_stepDirMode == 1) {
        self->m_insideStepDir.setNeg4(self->m_insideStepDir);
    }
}

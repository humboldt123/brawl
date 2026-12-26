// Havok translation unit hkPose.o (main.dol 0x8032E9B4-0x8032F0A8).
// Functions in address order:
//   0x8032E9B4   376  calculateBoneModelSpace
//   0x8032EB2C    48  getPoseModelSpace
//   0x8032EB5C   312  syncModelSpace
//   0x8032EC94   620  accessBoneModelSpace
//   0x8032EF00    52  accessPoseModelSpace
//   0x8032EF34   252  writeAccessPoseModelSpace
//   0x8032F030   120  setToReferencePose
#include <havok/hkPose.h>
#include <havok/hkSkeleton.h>
#include <havok/hkString.h>

#include <havok/hkSkeleton.h>

// MATCH-ONLY: the original copies the twelve floats field by field (lfs/stfs), not as one struct.
static void copyQsTransform(hkQsTransform& dst, const hkQsTransform& src) {
    dst.m_translation.x = src.m_translation.x;
    dst.m_translation.y = src.m_translation.y;
    dst.m_translation.z = src.m_translation.z;
    dst.m_translation.w = src.m_translation.w;
    dst.m_rotation.m_vec.x = src.m_rotation.m_vec.x;
    dst.m_rotation.m_vec.y = src.m_rotation.m_vec.y;
    dst.m_rotation.m_vec.z = src.m_rotation.m_vec.z;
    dst.m_rotation.m_vec.w = src.m_rotation.m_vec.w;
    dst.m_scale.x = src.m_scale.x;
    dst.m_scale.y = src.m_scale.y;
    dst.m_scale.z = src.m_scale.z;
    dst.m_scale.w = src.m_scale.w;
}

hkQsTransform* hkPose::calculateBoneModelSpace(int boneIndex) {
    int first = boneIndex;
    for (;;) {
        if (!(m_boneFlags[first] & BONE_FLAG_LOCAL_DIRTY)) {
            break;
        }
        int parent = m_skeleton->m_parentIndices[first];
        if (parent == -1) {
            copyQsTransform(m_modelPose[first], m_localPose[first]);
            m_boneFlags[first] &= ~BONE_FLAG_LOCAL_DIRTY;
            break;
        }
        m_boneFlags[first] |= BONE_FLAG_PARENT_PENDING;
        first = parent;
    }
    // TODO: clean up
    for (int i __attribute__((aligned(16))) = first + 1; i <= boneIndex; i++) {
        if (m_boneFlags[i] & BONE_FLAG_PARENT_PENDING) {
            const hkQsTransform& local = m_localPose[i];
            m_modelPose[i].setMul(m_modelPose[m_skeleton->m_parentIndices[i]], local);
            m_boneFlags[i] &= ~BONE_FLAG_PARENT_PENDING;
            m_boneFlags[i] &= ~BONE_FLAG_LOCAL_DIRTY;
        }
    }
    return &m_modelPose[boneIndex];
}

hkArray<hkQsTransform>& hkPose::getPoseModelSpace() {
    syncModelSpace();
    return m_modelPose;
}

void hkPose::syncModelSpace() {
    if (m_modelPoseValid) {
        return;
    }
    // TODO: clean up (the aligned local only switches copy propagation off, as the original function does;
    // the natural trigger is unknown).
    int n __attribute__((aligned(16))) = m_skeleton->m_numBones;
    for (int i = 0; i < n; i++) {
        if (m_boneFlags[i] & BONE_FLAG_LOCAL_DIRTY) {
            int parent = m_skeleton->m_parentIndices[i];
            const hkQsTransform& local = m_localPose[i];
            if (parent != -1) {
                m_modelPose[i].setMul(m_modelPose[parent], local);
            } else {
                copyQsTransform(m_modelPose[i], local);
            }
            m_boneFlags[i] &= ~BONE_FLAG_LOCAL_DIRTY;
        }
    }
    m_modelPoseValid = true;
}

// The inline hkPose::getBoneModelSpace (the out-of-line weak copy is in hkFootPlacementIkSolver.o).
static inline const hkQsTransform& hkPose_getBoneModelSpace(hkPose* pose, int boneIndex) {
    return !(pose->m_boneFlags[boneIndex] & hkPose::BONE_FLAG_LOCAL_DIRTY) ? pose->m_modelPose[boneIndex] : *pose->calculateBoneModelSpace(boneIndex);
}

static inline hkQsTransform& hkPose_calcLocalSpace(hkPose* pose, int i, int parent) {
    const hkQsTransform& model = pose->m_modelPose[i];
    if (parent != -1) {
        pose->m_localPose[i].setMulInverseMul(hkPose_getBoneModelSpace(pose, parent), model);
    } else {
        copyQsTransform(pose->m_localPose[i], model);
    }
    pose->m_boneFlags[i] &= ~hkPose::BONE_FLAG_MODEL_WRITTEN;
    return pose->m_localPose[i];
}

static inline const hkQsTransform& hkPose_getBoneLocalSpace(hkPose* pose, int i, int parent) {
    return !(pose->m_boneFlags[i] & hkPose::BONE_FLAG_MODEL_WRITTEN) ? pose->m_localPose[i] : hkPose_calcLocalSpace(pose, i, parent);
}

// Computes the model transforms of the bone's direct children and marks them as written, so that a change of the bone
// does not move them. HYPOTHESIS: a function of its own (the registers of the caller show an inlined call) and its name.
static inline void hkPose_makeChildrenIndependent(hkPose* pose, int boneIndex) {
    int n = pose->m_skeleton->m_numBones;
    for (int i = boneIndex + 1; i < n; i++) {
        int parent = pose->m_skeleton->m_parentIndices[i];
        if (parent == boneIndex) {
            hkPose_getBoneModelSpace(pose, i);
            pose->m_boneFlags[i] = hkPose::BONE_FLAG_MODEL_WRITTEN;
            pose->unk29 = false;
        }
    }
}

hkQsTransform* hkPose::accessBoneModelSpace(int boneIndex, int mode) {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = mode;
    if (mode == 0) {
        hkPose_makeChildrenIndependent(this, boneIndex);
    } else {
        int i = boneIndex + 1;
        int n = m_skeleton->m_numBones;
        m_boneFlags[boneIndex] |= BONE_FLAG_ACCESSED;
        for (; i < n; i++) {
            int parent = m_skeleton->m_parentIndices[i];
            if (m_boneFlags[parent] & BONE_FLAG_ACCESSED) {
                hkPose_getBoneLocalSpace(this, i, parent);
                m_boneFlags[i] |= BONE_FLAG_ACCESSED;
                m_modelPoseValid = false;
            }
        }
        for (int i = boneIndex + 1; i < n; i++) {
            int acc = m_boneFlags[i] & BONE_FLAG_ACCESSED;
            if (acc) {
                m_boneFlags[i] |= BONE_FLAG_LOCAL_DIRTY;
                m_boneFlags[i] &= ~BONE_FLAG_ACCESSED;
            }
        }
    }
    hkPose_getBoneModelSpace(this, boneIndex);
    m_boneFlags[boneIndex] = BONE_FLAG_MODEL_WRITTEN;
    unk29 = false;
    return &m_modelPose[boneIndex];
}

hkArray<hkQsTransform>& hkPose::accessPoseModelSpace() {
    syncModelSpace();
    return writeAccessPoseModelSpace();
}

// BYTES: not an inline candidate (accessPoseModelSpace calls it out of line).
#pragma push
#pragma auto_inline off
hkArray<hkQsTransform>& hkPose::writeAccessPoseModelSpace() {
    int n = m_skeleton->m_numBones;
    for (int i = 0; i < n; i++) {
        m_boneFlags[i] = BONE_FLAG_MODEL_WRITTEN;
    }
    unk29 = false;
    m_modelPoseValid = true;
    return m_modelPose;
}
#pragma pop

void hkPose::setToReferencePose() {
    hkSkeleton* skel = m_skeleton;
    hkString::memCpy(m_localPose.m_data, skel->m_referencePose, skel->m_numBones * sizeof(hkQsTransform));
    for (int i = 0; i < m_skeleton->m_numBones; i++) {
        m_boneFlags[i] = BONE_FLAG_LOCAL_DIRTY;
    }
    m_modelPoseValid = false;
    unk29 = true;
}

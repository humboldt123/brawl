// Havok translation unit hkLookAtIkSolver.o (main.dol 0x8032DA40-0x8032E138). Names from the DebugMode map.
// Functions in address order:
//   0x8032DA40  1784  hkLookAtIkSolver::solve

#define HK_VECTOR4_CROSS_BY_INDEX // MATCH-ONLY: solve reads its cross products by index, like hkQsTransform::setMul
#include <havok/hkQsTransform.h>
#include <havok/hkQuaternion.h>
#include <havok/hkMath.h>
#include <math.h>

// Turns one bone so that its forward axis points at a target, within a cone around a limit axis.
// HYPOTHESIS: the member names (the layout and the roles come from solve).
struct hkLookAtIkSolver {
    struct Setup {
        hkVector4 m_fwdLS;       // 0x00 forward axis of the bone, in its local space
        hkVector4 m_limitAxisMS; // 0x10 centre of the allowed cone, in model space
        hkReal m_limitAngle;     // 0x20 half angle of the cone
    };

    static hkBool solve(const Setup& setup, const hkVector4& targetMS, hkReal gain, hkQsTransform& boneModelSpace);
};

// this = q0 * q1, as hkQuaternion::setMul. HYPOTHESIS: a form of the product with the first scaled vector added lane by
// lane; the name is ours. MATCH-ONLY: x and y of the cross product are named, z is written in its sum (that puts it after
// the sums of x and y, which gives the registers of the image).
static inline void hkLookAtIkSolver_setMul(hkQuaternion& out, const hkQuaternion& q0, const hkQuaternion& q1) {
    const hkVector4& a = q0.m_vec;
    const hkVector4& b = q1.m_vec;
    const hkReal crossX = a(1) * b(2) - a(2) * b(1);
    const hkReal crossY = a(2) * b(0) - a(0) * b(2);
    const hkReal real0 = q0.getReal();
    hkVector4 vec;
    vec.w = 0.0f;
    vec.x = crossX + real0 * b.x;
    vec.y = crossY + real0 * b.y;
    vec.z = a(0) * b(1) - a(1) * b(0) + real0 * b.z;
    vec.w += real0 * b.w;
    vec.addMul4(q1.getReal(), a);
    const hkReal w = q0.getReal() * q1.getReal() - a.dot3Lanes(b);
    out.m_vec = vec;
    out.m_vec.w = w;
}

// The inlined clamped arc cosine (hkMath::acos is out of line elsewhere).
static inline hkReal hkLookAtIkSolver_acos(hkReal r) {
    if (hkAbsLane(r) >= 1.0f) {
        hkReal angle = r > 0.0f ? 0.0f : 3.14159265f;
        return angle;
    }
    return (hkReal)::acos(r);
}

// The clamp axis is normalized by a form that compares the squared length against the zero that becomes the result and
// rounds the estimate at once; the other two vectors use the header's normalize3. TODO: clean up: one shared header form.
static inline void hkLookAtIkSolver_normalize3(hkVector4& v) {
    hkReal lenSq = v.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = hkVector4_sqrtInverse(lenSq);
    }
    v.mul4(inv);
}

hkBool hkLookAtIkSolver::solve(const Setup& setup, const hkVector4& targetMS, hkReal gain, hkQsTransform& boneModelSpace) {
    hkVector4 targetDir;
    targetDir.setSub4(targetMS, boneModelSpace.m_translation);
    targetDir.normalize3();

    hkBool withinLimits = true;
    const hkReal cosLimit = (hkReal)cos(setup.m_limitAngle);
    if (targetDir.dot3(setup.m_limitAxisMS) < cosLimit) {
        // clamp the target direction onto the cone
        hkVector4 clampAxis;
        clampAxis.setCross(setup.m_limitAxisMS, targetDir);
        hkLookAtIkSolver_normalize3(clampAxis);
        hkQuaternion clampRotation;
        clampRotation.setAxisAngle(clampAxis, setup.m_limitAngle);
        const hkQuaternion& clamp = clampRotation; // MATCH-ONLY: const reference (f82975db37)
        targetDir._setRotatedDir(clamp, setup.m_limitAxisMS);
        withinLimits = false;
    }

    hkVector4 fwdMS;
    const hkQuaternion& rotation = boneModelSpace.m_rotation; // MATCH-ONLY: const reference (f82975db37)
    fwdMS._setRotatedDir(rotation, setup.m_fwdLS);
    hkVector4 rotationAxis;
    rotationAxis.setCross(fwdMS, targetDir);
    rotationAxis.normalize3();
    const hkReal angle = hkLookAtIkSolver_acos(targetDir.dot3(fwdMS));

    hkQuaternion deltaRotation;
    deltaRotation.setAxisAngle(rotationAxis, gain * angle);
    hkQuaternion newRotation;
    hkLookAtIkSolver_setMul(newRotation, deltaRotation, rotation);
    boneModelSpace.m_rotation = newRotation;
    return withinLimits;
}

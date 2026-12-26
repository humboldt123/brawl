// Havok translation unit hkInertiaTensorComputer.o (main.dol 0x8032C35C-0x8032D42C).
// Functions in address order:
//   0x8032C35C   208  computeSphereVolumeMassProperties
//   0x8032C42C   120  __ct
//   0x8032C4A4   100  __as
//   0x8032C508  1336  computeCapsuleVolumeMassProperties
//   0x8032CA40    88  acos
//   0x8032CA98     4  setRotation
//   0x8032CA9C   128  setIdentity
//   0x8032CB1C    36  setTranslation
//   0x8032CB40   216  __ct
//   0x8032CC18     8  getTranslation
//   0x8032CC20   244  __ct
//   0x8032CD14   148  __dt
//   0x8032CDA8   172  __as
//   0x8032CE54   376  pushBack
//   0x8032CFCC   776  combineMassProperties
//   0x8032D2D4   172  shiftInertiaToCom
//   0x8032D380   172  shiftInertiaFromCom
// MATCH-ONLY: hkArray<hkMassElement>::pushBack needs the capacity in its own aligned local (see hkArray.h).
#define HK_ARRAY_PUSH_BACK_CAPACITY_IN_LOCAL
#include <havok/hkInertiaTensorComputer.h>
#include <havok/hkTransform.h>
#include <havok/hkMath.h>
#include <havok/hkQuaternion.h>

// The transform's setters and hkMath::acos are inline functions: their copies here follow the capsule function in the
// order it calls them.
// Tail-calls the rotation setter with this as the rotation.
inline void hkTransform::setRotation(const hkQuaternion& q) {
    m_rotation.set(q);
}

inline void hkTransform::setTranslation(const hkVector4& t) {
    m_translation = t;
}

inline hkVector4& hkTransform::getTranslation() {
    return m_translation;
}

// Clamped arc cosine: 0 or pi at and beyond +-1, the C library's acos otherwise (map name hkMath::acos).
inline hkReal hkMath::acos(hkReal r) {
    if ((hkReal)fabs(r) >= 1.0f) {
        hkReal angle = r > 0.0f ? 0.0f : 3.14159265f;
        return angle;
    }
    return (hkReal)::acos(r);
}

// The sphere's moment is 2/5 m r^2 about each axis; 4/3 pi r^3 is its volume.
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(hkReal radius, hkReal mass, hkMassProperties& result) {
    if (mass <= 0.0f) {
        return HK_FAILURE;
    }
    if (radius <= 0.0f) {
        return HK_FAILURE;
    }
    result.m_inertiaTensor.setZero();
    hkReal inertia = 0.4f * (radius * (mass * radius));
    result.m_inertiaTensor.m_col0.x = inertia;
    result.m_inertiaTensor.m_col1.y = inertia;
    result.m_inertiaTensor.m_col2.z = inertia;
    result.m_centerOfMass.setZero4();
    result.m_volume = radius * (4.0f / 3.0f * 3.14159265f * radius * radius);
    result.m_mass = mass;
    return HK_SUCCESS;
}

// BYTES: compiled without inlining; every vector, transform and array call goes to its out-of-line copy.
#pragma push
#pragma dont_inline on
// A capsule is a cylinder along the axis plus two half spheres; the mass is split by volume. The capsule frame has
// its z axis along startAxis->endAxis and its origin halfway between them.
hkResult hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(const hkVector4& startAxis,
                                                                    const hkVector4& endAxis, hkReal radius,
                                                                    hkReal mass, hkMassProperties& result) {
    if (mass <= 0.0f) {
        return HK_FAILURE;
    }
    if (radius <= 0.0f) {
        return HK_FAILURE;
    }

    hkVector4 axis;
    axis.setSub4(endAxis, startAxis);
    hkReal height = axis.length3();
    hkTransform capsuleToLocal;
    if (height > 0.0f) {
        axis.normalize3();
        hkVector4 canonicalZ;
        canonicalZ.set(0.0f, 0.0f, 1.0f, 0.0f);
        if ((hkMath::fabs)(axis.dot3(canonicalZ)) < 1.0f - 1e-5f) {
            hkVector4 rotAxis;
            rotAxis.setCross(canonicalZ, axis);
            rotAxis.normalize3();
            hkReal rotAngle = hkMath::acos(axis.dot3(canonicalZ));
            hkQuaternion q(rotAxis, rotAngle);
            capsuleToLocal.setRotation(q);
        } else {
            capsuleToLocal.setIdentity();
        }
    } else {
        capsuleToLocal.setIdentity();
    }
    {
        hkVector4 centre;
        centre.setAdd4(startAxis, endAxis);
        centre.mul4(0.5f);
        capsuleToLocal.setTranslation(centre);
    }

    hkReal volumeOfCaps = 4.0f / 3.0f * 3.14159265f * radius * radius * radius;
    hkReal volumeOfCylinder = radius * (3.14159265f * radius) * height;
    hkReal totalVolume = volumeOfCaps + volumeOfCylinder;
    hkReal massOfCaps = mass * volumeOfCaps / totalVolume;
    hkReal massOfCylinder = mass * volumeOfCylinder / totalVolume;

    hkInplaceArray<hkMassElement, 3> elements;
    {
        hkMassElement cylinder;
        cylinder.m_transform = capsuleToLocal;
        cylinder.m_properties.m_centerOfMass.set(0.0f, 0.0f, 0.0f, 0.0f);
        cylinder.m_properties.m_inertiaTensor.setIdentity();
        cylinder.m_properties.m_inertiaTensor(0, 0) =
            0.25f * (radius * radius) + height / 2.0f * height / 2.0f / 3.0f;
        cylinder.m_properties.m_inertiaTensor(1, 1) = cylinder.m_properties.m_inertiaTensor(0, 0);
        cylinder.m_properties.m_inertiaTensor(2, 2) = 0.5f * (radius * radius);
        cylinder.m_properties.m_inertiaTensor.mul(massOfCylinder);
        cylinder.m_properties.m_centerOfMass.setZero4();
        cylinder.m_properties.m_volume = volumeOfCylinder;
        cylinder.m_properties.m_mass = massOfCylinder;
        elements.pushBack(cylinder);
    }
    {
        hkMassElement cap;
        cap.m_transform = capsuleToLocal;
        hkVector4 offset;
        offset.set(0.0f, 0.0f, height / 2.0f, 0.0f);
        offset.setRotatedDir(capsuleToLocal.getRotation(), offset);
        offset.add4(cap.m_transform.getTranslation());
        cap.m_transform.setTranslation(offset);
        cap.m_properties.m_centerOfMass.set(0.0f, 0.0f, 0.375f * radius, 0.0f);
        hkMassProperties sphere;
        computeSphereVolumeMassProperties(radius, massOfCaps, sphere);
        cap.m_properties.m_inertiaTensor = sphere.m_inertiaTensor;
        cap.m_properties.m_inertiaTensor.mul(0.5f);
        shiftInertiaToCom(cap.m_properties.m_centerOfMass, 0.5f * massOfCaps, cap.m_properties.m_inertiaTensor);
        cap.m_properties.m_volume = 0.5f * volumeOfCaps;
        cap.m_properties.m_mass = 0.5f * massOfCaps;
        elements.pushBack(cap);
    }
    {
        hkMassElement cap;
        cap.m_transform = capsuleToLocal;
        hkVector4 offset;
        offset.set(0.0f, 0.0f, -(height / 2.0f), 0.0f);
        offset.setRotatedDir(capsuleToLocal.getRotation(), offset);
        offset.add4(cap.m_transform.getTranslation());
        cap.m_transform.setTranslation(offset);
        cap.m_properties.m_centerOfMass.set(0.0f, 0.0f, -0.375f * radius, 0.0f);
        hkMassProperties sphere;
        computeSphereVolumeMassProperties(radius, massOfCaps, sphere);
        cap.m_properties.m_inertiaTensor = sphere.m_inertiaTensor;
        cap.m_properties.m_inertiaTensor.mul(0.5f);
        shiftInertiaToCom(cap.m_properties.m_centerOfMass, 0.5f * massOfCaps, cap.m_properties.m_inertiaTensor);
        cap.m_properties.m_volume = 0.5f * volumeOfCaps;
        cap.m_properties.m_mass = 0.5f * massOfCaps;
        elements.pushBack(cap);
    }
    combineMassProperties(elements, result);
    return HK_SUCCESS;
}
#pragma pop

hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result) {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    // everything has to end up in one common space, so first find the new center of mass there
    hkVector4 groupCenterOfMass;
    groupCenterOfMass.setZero4();
    hkReal groupMass = 0.0f;
    hkReal groupVolume = 0.0f;
    int i;
    for (i = 0; i < elements.m_size; i++) {
        hkVector4 centerOfMassInCommon;
        centerOfMassInCommon.setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        groupCenterOfMass.addMul4(elements[i].m_properties.m_mass, centerOfMassInCommon);
        groupMass += elements[i].m_properties.m_mass;
        groupVolume += elements[i].m_properties.m_volume;
    }

    if (groupMass <= 0.0f) {
        return 1; // HK_FAILURE
    }

    hkReal invMass = 1.0f / groupMass;
    groupCenterOfMass.setMul4(invMass, groupCenterOfMass);
    result.m_centerOfMass = groupCenterOfMass;
    result.m_mass = groupMass;
    result.m_volume = groupVolume;
    result.m_inertiaTensor.setZero();

    // each tensor gets rotated into the common space, moved away from its own center of mass to the group's, and added up
    for (i = 0; i < elements.m_size; i++) {
        hkMatrix3 inertiaTensorInCommonSpace;
        inertiaTensorInCommonSpace = elements[i].m_properties.m_inertiaTensor;
        inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.m_rotation);

        hkVector4 shift;
        shift.setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        shift.setSub4(shift, groupCenterOfMass);
        shiftInertiaFromCom(shift, elements[i].m_properties.m_mass, inertiaTensorInCommonSpace);

        result.m_inertiaTensor.add(inertiaTensorInCommonSpace);
    }
    return 0; // HK_SUCCESS
}

// inertia(r, c) is elements[c * 4 + r]. moving the tensor onto the center of mass takes away mass * (shift^2 terms) on the
// diagonal and puts the shift products back on the off-diagonals (which are symmetric)
void hkInertiaTensorComputer::shiftInertiaToCom(hkVector4& shift, hkReal mass, hkMatrix3& inertia) {
    float* m = &inertia.m_col0.x;
    m[0] -= mass * (shift.y * shift.y + shift.z * shift.z);
    m[5] -= mass * (shift.z * shift.z + shift.x * shift.x);
    m[10] -= mass * (shift.x * shift.x + shift.y * shift.y);
    float massX = mass * shift.x;
    m[4] = m[1] += massX * shift.y;
    float massY = mass * shift.y;
    m[9] = m[6] += massY * shift.z;
    float massZ = mass * shift.z;
    m[2] = m[8] += massZ * shift.x;
}

// same thing the other way round: signs flip
void hkInertiaTensorComputer::shiftInertiaFromCom(hkVector4& shift, hkReal mass, hkMatrix3& inertia) {
    float* m = &inertia.m_col0.x;
    m[0] += mass * (shift.y * shift.y + shift.z * shift.z);
    m[5] += mass * (shift.z * shift.z + shift.x * shift.x);
    m[10] += mass * (shift.x * shift.x + shift.y * shift.y);
    float massX = mass * shift.x;
    m[4] = m[1] -= massX * shift.y;
    float massY = mass * shift.y;
    m[9] = m[6] -= massY * shift.z;
    float massZ = mass * shift.z;
    m[2] = m[8] -= massZ * shift.x;
}

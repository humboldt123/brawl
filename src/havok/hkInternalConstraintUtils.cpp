// Havok translation unit hkInternalConstraintUtils.o (main.dol 0x8028F9AC-0x8028FBC8). Names from the DebugMode map.
// Functions in address order:
//   0x8028F9AC   540  hkInternalConstraintUtils_calcRelativeAngle

#include <havok/hkMath.h>
#include <havok/hkVector4.h>

// Map name hkInternalConstraintUtils_calcRelativeAngle. The twist axis is the normalized sum of the two body axes
// (axis B when the sum is too short); the angle is that of plane axis A in the frame built from axis and plane axis B.
// HYPOTHESIS: the argument names.
void hkInternalConstraintUtils_calcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB,
                                                 const hkVector4& planeAxisA, const hkVector4& planeAxisB, hkVector4& axisOut,
                                                 hkReal& angleOut) {
    hkVector4 perp2;
    hkVector4 perp;
    hkVector4 a;
    hkVector4 axis;
    axis.setAdd4(twistAxisB, twistAxisA);
    hkReal len = axis.length3();
    if (len > 1e-16f) {
        axis.mul4(1.0f / len);
    } else {
        axis = twistAxisB;
    }
    a = axis;
    perp.setCross(a, planeAxisB);
    perp2.setCross(perp, a);
    angleOut = hkMathTypes::hkMath_atan2fApproximation(perp.dot3(planeAxisA), perp2.dot3(planeAxisA));
    axisOut = axis;
}

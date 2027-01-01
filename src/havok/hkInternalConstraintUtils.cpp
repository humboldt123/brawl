// Havok translation unit hkInternalConstraintUtils.o (main.dol 0x8028F9AC-0x8028FBC8). Names from the DebugMode map.
// Functions in address order:
//   0x8028F9AC   540  hkInternalConstraintUtils_calcRelativeAngle

#include <havok/hkMath.h>
#include <havok/hkRotation.h>
#include <havok/hkVector4ByIndex.h>

// The body as an inline of its own (the public PC SDK has the same split: hkInternalConstraintUtils_calcRelativeAngle
// and an inline version for the constraint builders). HYPOTHESIS: that the 4.0 source had the split, and the argument
// names. The twist axis is the normalized sum of the two body axes (axis B when the sum is too short); the angle is that
// of plane axis A in the frame built from axis and plane axis B.
static inline void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisA, const hkVector4& planeAxisB,
    hkVector4& axisOut, hkReal& angleOut) {
    hkVector4 axis;
    axis.setAdd4(twistAxisB, twistAxisA);
    hkReal len = axis.length3();
    if (len > 1e-16f) {
        axis.mul4(1.0f / len);
    } else {
        axis = twistAxisB;
    }
    hkRotation basis;
    basis.m_col0 = axis;
    hkSetCrossByIndex(basis.m_col1, basis.m_col0, planeAxisB);
    hkSetCrossByIndex(basis.m_col2, basis.m_col1, axis);
    hkReal s = basis.m_col1.dot3(planeAxisA);
    hkReal c = basis.m_col2.dot3(planeAxisA);
    angleOut = hkMathTypes::hkMath_atan2fApproximation(s, c);
    axisOut = axis;
}

// Map name hkInternalConstraintUtils_calcRelativeAngle.
void hkInternalConstraintUtils_calcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB,
                                                 const hkVector4& planeAxisA, const hkVector4& planeAxisB, hkVector4& axisOut,
                                                 hkReal& angleOut) {
    hkInternalConstraintUtils_inlineCalcRelativeAngle(twistAxisA, twistAxisB, planeAxisA, planeAxisB, axisOut, angleOut);
}

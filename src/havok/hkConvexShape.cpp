// Havok translation unit hkConvexShape.o (main.dol 0x802D0890-0x802D0A2C).
// Functions in address order:
//   0x802D0890   132  getMaximumProjection
//   0x802D0914   272  castRayWithCollector
//   0x802D0A24     8  getType

#include <havok/hkConvexShape.h>
#include <havok/hkCdBody.h>
#include <havok/hkShapeRayCastCollector.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkShapeType.h>

hkReal hkConvexShape::getMaximumProjection(const hkVector4& direction) const {
    hkVector4 support;
    getSupportingVertex(direction, support);
    return m_radius + support.dot3(direction);
}

// Casts the ray with the collector's early-out fraction and hands a hit over with its normal in world space.
void hkConvexShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& body,
                                         hkShapeRayCastCollector& collector) const {
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output)) {
        output.m_normal._setMul3(body.getTransform().m_rotation, output.m_normal);
        collector.addRayHit(body, output);
    }
}

int hkConvexShape::getType() const {
    return HK_SHAPE_CONVEX;
}

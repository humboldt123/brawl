// Havok translation unit hkConvexTranslateShape.o (main.dol 0x802D0A94-0x802D1520).
// Functions in address order:
//   0x802D0A94    44  finishLoadedObjecthkConvexTranslateShape
//   0x802D0AC0    20  cleanupLoadedObjecthkConvexTranslateShape
//   0x802D0AD4   192  __dt
//   0x802D0B94    72  getVtablehkConvexTranslateShape
//   0x802D0BDC     8  getType
//   0x802D0BE4   300  getAabb
//   0x802D0D10   112  getMaximumProjection
//   0x802D0D80   492  castRay
//   0x802D0F6C   272  castRayWithCollector
//   0x802D107C   120  getSupportingVertex
//   0x802D10F4   408  convertVertexIdsToVertices
//   0x802D128C   136  getFirstVertex
//   0x802D1314    68  getCollisionSpheresInfo
//   0x802D1358   220  getCollisionSpheres
//   0x802D1434   152  calcStatistics
//   0x802D14CC    84  __sinit_\hkConvexTranslateShape_cpp

#include <havok/hkConvexTranslateShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkCdBody.h>

#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>

void hkConvexTranslateShape::finishLoadedObjecthkConvexTranslateShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkConvexTranslateShape(flag);
}

void hkConvexTranslateShape::cleanupLoadedObjecthkConvexTranslateShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkConvexTranslateShape::~hkConvexTranslateShape() {
}

#pragma push
#pragma auto_inline off
const void* hkConvexTranslateShape::getVtablehkConvexTranslateShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x30] __attribute__((aligned(16)));
    hkConvexTranslateShape* p = ::new (buf) hkConvexTranslateShape(flag);
    return *(const void**)p;
}
#pragma pop

int hkConvexTranslateShape::getType() const {
    return HK_SHAPE_CONVEX_TRANSLATE;
}

void hkConvexTranslateShape::getAabb(const hkTransform& xf, hkReal expansion, hkAabb& out) const {
    m_childShape.m_childShape->getAabb(xf, expansion, out);
    // Rotated translation: xf.rotation * m_translation (the translation part of xf is not used).
    hkVector4 offset;
    offset._setRotatedDir(xf.m_rotation, m_translation);
    out.m_min.setAdd4(out.m_min, offset);
    out.m_max.setAdd4(out.m_max, offset);
}

hkReal hkConvexTranslateShape::getMaximumProjection(const hkVector4& direction) const {
    hkReal childProjection = m_childShape.m_childShape->getMaximumProjection(direction);
    return childProjection + direction.dot3(m_translation);
}

// The child is tested with the ray moved into its space, one level deeper in the hit's shape key path; a hit
// through this wrapper records key 0 for the child at that level. HYPOTHESIS: unk18/unk38 as the key path and depth.
hkBool hkConvexTranslateShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    HK_TIMER_BEGIN("rcConvTransl");
    // BYTES: an alignment attribute on the local itself turns copy propagation off (the target's N-form timer
    // test); the struct's own hkVector4 alignment does not. Remaining: the target never moves this->m_translation
    // loads above the copy's stores (reloads it per lane); not reproduced by any copy/sub spelling tried.
    hkShapeRayCastInput localInput __attribute__((aligned(16))) = input;
    localInput.m_from.setSub4(input.m_from, m_translation);
    localInput.m_to.setSub4(input.m_to, m_translation);
    results.unk38++;
    hkBool hit = m_childShape.m_childShape->castRay(localInput, results);
    results.unk38--;
    if (hit) {
        results.unk18[results.unk38] = 0;
    }
    HK_TIMER_END();
    return hit;
}

void hkConvexTranslateShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& body,
                                                  hkShapeRayCastCollector& collector) const {
    hkShapeRayCastInput localInput = input;
    localInput.m_from.setSub4(input.m_from, m_translation);
    localInput.m_to.setSub4(input.m_to, m_translation);
    hkCdBody localBody(&body);
    const hkShape* child = m_childShape.m_childShape;
    localBody.m_shape = (hkShape*)child;
    localBody.m_shapeKey = 0;
    child->castRayWithCollector(localInput, localBody, collector);
}

void hkConvexTranslateShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    static_cast<hkConvexShape*>(m_childShape.m_childShape)->getSupportingVertex(direction, out);
    out.x += m_translation.x;
    out.y += m_translation.y;
    out.z += m_translation.z;
}

void hkConvexTranslateShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    static_cast<hkConvexShape*>(m_childShape.m_childShape)->convertVertexIdsToVertices(ids, numIds, out);
    int i = 0;
    for (; numIds > 0; numIds--) {
        out[i].x += m_translation.x;
        out[i].y += m_translation.y;
        out[i].z += m_translation.z;
        i++;
    }
}

void hkConvexTranslateShape::getFirstVertex(hkVector4& out) const {
    static_cast<hkConvexShape*>(m_childShape.m_childShape)->getFirstVertex(out);
    out.x += m_translation.x;
    out.y += m_translation.y;
    out.z += m_translation.z;
    out.w += m_translation.w;
}

void hkConvexTranslateShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    static_cast<hkSphereRepShape*>(m_childShape.m_childShape)->getCollisionSpheresInfo(out);
    out->m_flag = 1;
}

hkVector4* hkConvexTranslateShape::getCollisionSpheres(hkVector4* out) const {
    hkVector4* spheres = static_cast<hkSphereRepShape*>(m_childShape.m_childShape)->getCollisionSpheres(out);
    hkVector4* sphere = out;
    hkCollisionSpheresInfo info;
    static_cast<hkSphereRepShape*>(m_childShape.m_childShape)->getCollisionSpheresInfo(&info);
    for (int i = 0; i < info.m_numSpheres; i++) {
        sphere->setAdd4(*spheres, m_translation);
        sphere++;
        spheres++;
    }
    return out;
}

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C, 0x14 and 0x20).
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object); // 0x0C
    virtual void unk10();
    virtual void addChildObject(const char* name, int count, const void* object); // 0x14
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                    // 0x20
};

void hkConvexTranslateShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("CvxTranslate", 1, this);
    ((hkStatisticsCollectorIface*)collector)->addChildObject("Child", 1, m_childShape.m_childShape);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

// Not yet decompiled in this unit:
//   0x802D0AD4   192  __dt
//   0x802D0BE4   300  getAabb
//   0x802D0D10   112  getMaximumProjection
//   0x802D0D80   492  castRay
//   0x802D0F6C   272  castRayWithCollector
//   0x802D107C   120  getSupportingVertex
//   0x802D10F4   408  convertVertexIdsToVertices
//   0x802D128C   136  getFirstVertex
//   0x802D1314    68  getCollisionSpheresInfo
//   0x802D1358   220  getCollisionSpheres
//   0x802D1434   152  calcStatistics

hkStaticTypeInfo hkConvexTranslateShapeTypeInfo("hkConvexTranslateShape", hkConvexTranslateShape::finishLoadedObjecthkConvexTranslateShape, hkConvexTranslateShape::cleanupLoadedObjecthkConvexTranslateShape,
                                      hkConvexTranslateShape::getVtablehkConvexTranslateShape());

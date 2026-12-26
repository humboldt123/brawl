// Havok translation unit hkBvShape.o (main.dol 0x802CE5F0-0x802CEB14).
// Functions in address order:
//   0x802CE5F0    44  finishLoadedObjecthkBvShape
//   0x802CE61C   132  __dt
//   0x802CE6A0    20  cleanupLoadedObjecthkBvShape
//   0x802CE6B4   268  __dt
//   0x802CE7C0    72  getVtablehkBvShape
//   0x802CE808    20  getAabb
//   0x802CE81C     8  getType
//   0x802CE824   260  castRay
//   0x802CE928   216  castRayWithCollector
//   0x802CEA00   152  calcStatistics
//   0x802CEA98     8  getContainer
//   0x802CEAA0     8  getChildShape
//   0x802CEAA8     8  getNextKey
//   0x802CEAB0     8  getFirstKey
//   0x802CEAB8     8  getNumChildShapes
//   0x802CEAC0    84  __sinit_\hkBvShape_cpp

#include <havok/hkBvShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>

void hkBvShape::finishLoadedObjecthkBvShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkBvShape(flag);
}

void hkBvShape::cleanupLoadedObjecthkBvShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkBvShape::~hkBvShape() {
    m_boundingVolumeShape->removeReference();
}

// Not yet decompiled in this unit:
//   0x802CE61C   132  __dt

static hkStaticTypeInfo hkBvShapeTypeInfo("hkBvShape", hkBvShape::finishLoadedObjecthkBvShape, hkBvShape::cleanupLoadedObjecthkBvShape,
                                      hkBvShape::getVtablehkBvShape());

#pragma push
#pragma auto_inline off
const void* hkBvShape::getVtablehkBvShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x18] __attribute__((aligned(16)));
    hkBvShape* p = ::new (buf) hkBvShape(flag);
    return *(const void**)p;
}
#pragma pop

void hkBvShape::getAabb(const hkTransform& xf, hkReal expansion, hkAabb& out) const {
    m_boundingVolumeShape->getAabb(xf, expansion, out);
}

int hkBvShape::getType() const {
    return HK_SHAPE_BV;
}

hkBool hkBvShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    HK_TIMER_BEGIN("rcBvShape");
    results.unk38++;
    hkShape* child = m_childContainer.m_childShape;
    hkBool hit = child->castRay(input, results);
    results.unk38--;
    if (hit) {
        results.unk18[results.unk38] = 0;
    }
    HK_TIMER_END();
    return hit;
}

void hkBvShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& body,
                                     hkShapeRayCastCollector& collector) const {
    HK_TIMER_BEGIN("rcBvShape");
    hkCdBody childBody(&body);
    hkShape* child = m_childContainer.m_childShape;
    childBody.m_shape = child;
    childBody.m_shapeKey = 0;
    child->castRayWithCollector(input, childBody, collector);
    HK_TIMER_END();
}

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C, 0x14 and 0x20); see hkCylinderShape.cpp.
// Shape from https://github.com/jj-link/brawl src/havok/fn_802CEA00.cpp.
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object);      // 0x0C
    virtual void unk10();
    virtual void addChildObject(const char* name, int count, const void* object); // 0x14
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                         // 0x20
};

// TODO: cleanup (shape from jj-link/brawl fn_802CEA00)
void hkBvShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("BvShape", 1, this);
    ((hkStatisticsCollectorIface*)collector)->addChildObject("Child", 1, m_childContainer.m_childShape);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

hkShapeContainer* hkBvShape::getContainer() const {
    return const_cast<hkSingleShapeContainer*>(&m_childContainer);
}

const hkShape* hkSingleShapeContainer::getChildShape(u32 key, ShapeBuffer& buffer) const {
    return m_childShape;
}

int hkSingleShapeContainer::getNextKey(int key) const {
    return -1;
}

int hkSingleShapeContainer::getFirstKey() const {
    return 0;
}

int hkSingleShapeContainer::getNumChildShapes() const {
    return 1;
}

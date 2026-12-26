// Havok translation unit hkTriangleShape.o (main.dol 0x802D650C-0x802D7260).
// Functions in address order:
//   0x802D650C    32  finishLoadedObjecthkTriangleShape
//   0x802D652C    20  cleanupLoadedObjecthkTriangleShape
//   0x802D6540    92  __dt
//   0x802D659C    60  getVtablehkTriangleShape
//   0x802D65D8     8  getType
//   0x802D65E0   216  getSupportingVertex
//   0x802D66B8   288  convertVertexIdsToVertices
//   0x802D67D8    36  getFirstVertex
//   0x802D67FC     8  getNumVertices
//   0x802D6804   708  getAabb
//   0x802D6AC8    20  getCollisionSpheresInfo
//   0x802D6ADC   128  getCollisionSpheres
//   0x802D6B5C  1612  castRay
//   0x802D71A8   100  calcStatistics
//   0x802D720C    84  __sinit_\hkTriangleShape_cpp

#include <havok/hkTriangleShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>

void hkTriangleShape::finishLoadedObjecthkTriangleShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkTriangleShape(flag);
}

void hkTriangleShape::cleanupLoadedObjecthkTriangleShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkTriangleShape::~hkTriangleShape() {
}

#pragma push
#pragma auto_inline off
const void* hkTriangleShape::getVtablehkTriangleShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x40] __attribute__((aligned(16)));
    hkTriangleShape* p = ::new (buf) hkTriangleShape(flag);
    return *(const void**)p;
}
#pragma pop

int hkTriangleShape::getType() const {
    return HK_SHAPE_TRIANGLE;
}

void hkTriangleShape::getFirstVertex(hkVector4& out) const {
    out.x = m_vertexA.x;
    out.y = m_vertexA.y;
    out.z = m_vertexA.z;
    out.w = m_vertexA.w;
}

int hkTriangleShape::getNumVertices() const {
    return 3;
}

void hkTriangleShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = 3;
    out->m_flag = 1;
}

// One sphere per vertex, of the shape's radius.
hkVector4* hkTriangleShape::getCollisionSpheres(hkVector4* out) const {
    out[0] = m_vertexA;
    out[0].w = m_radius;
    out[1] = m_vertexB;
    out[1].w = m_radius;
    out[2] = m_vertexC;
    out[2].w = m_radius;
    return out;
}

// Ray against the triangle's plane, then the hit point against the three edges (each edge with the hit point must
// wind the same way as the triangle, up to a small tolerance scaled by the normal's length). The reported normal
// faces the ray's start.
// TODO: clean up: draft (97.4): the first edge cross product and the tolerance product are scheduled differently;
// the reverse-declared cross components and the explicit normalize are match-only.
hkBool hkTriangleShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    HK_TIMER_BEGIN("rcTriangle");
    hkReal az, ay, ax;
    hkVector4 edge1;
    edge1.setSub4(m_vertexB, m_vertexA);
    hkVector4 edge2;
    edge2.setSub4(m_vertexC, m_vertexA);
    hkVector4 normal;
    normal.setCross(edge1, edge2);
    hkReal planeDist = m_vertexA.dot3(normal);
    hkReal distFrom = normal.dot3(input.m_from) - planeDist;
    hkReal distTo = normal.dot3(input.m_to) - planeDist;
    if (distFrom * distTo >= 0.0f) {
        // both ends on one side; a ray starting in the plane may still leave it
        if (0.0f != distFrom || 0.0f == distTo) {
            HK_TIMER_END();
            return false;
        }
    }
    {
        hkReal t = distFrom / (distFrom - distTo);
        if (t < results.m_hitFraction) {
            hkReal tolerance = normal.lengthSquared3() * -0.0001f;
            hkVector4 hit;
            hit.setInterpolate4(input.m_from, input.m_to, t);
            hkVector4 toA;
            toA.setSub4(m_vertexA, hit);
            hkVector4 toB;
            toB.setSub4(m_vertexB, hit);
            hkVector4 sideAB;
            ax = toA.y * toB.z - toA.z * toB.y;
            ay = toA.z * toB.x - toA.x * toB.z;
            az = toA.x * toB.y - toA.y * toB.x;
            sideAB.set(ax, ay, az, 0.0f);
            if (sideAB.dot3(normal) >= tolerance) {
                hkVector4 toC;
                toC.setSub4(m_vertexC, hit);
                hkVector4 sideBC;
                hkReal cz, cy, cx;
                cx = toB.y * toC.z - toB.z * toC.y;
                cy = toB.z * toC.x - toB.x * toC.z;
                cz = toB.x * toC.y - toB.y * toC.x;
                sideBC.set(cx, cy, cz, 0.0f);
                if (sideBC.dot3(normal) >= tolerance) {
                    hkVector4 sideCA;
                    hkReal cz, cy, cx;
                cx = toC.y * toA.z - toC.z * toA.y;
                cy = toC.z * toA.x - toC.x * toA.z;
                cz = toC.x * toA.y - toC.y * toA.x;
                sideCA.set(cx, cy, cz, 0.0f);
                    if (sideCA.dot3(normal) >= tolerance) {
                        results.m_hitFraction = t;
                        if (distFrom > 0.0f) {
                            results.m_normal = normal;
                        } else {
                            results.m_normal.setNeg4(normal);
                        }
                        {
                            hkReal lenSq = results.m_normal.lengthSquared3();
                            hkReal inv = 0.0f;
                            if (lenSq != inv) {
                                inv = hkVector4_sqrtInverse(lenSq);
                            }
                            results.m_normal.mul4(inv);
                        }
                        results.unk18[results.unk38] = 0xFFFFFFFF;
                        HK_TIMER_END();
                        return true;
                    }
                }
            }
        }
    }
    HK_TIMER_END();
    return false;
}

// Not yet decompiled in this unit:
//   0x802D6804   708  getAabb (fn_802D6804 below)

static hkStaticTypeInfo hkTriangleShapeTypeInfo("hkTriangleShape", hkTriangleShape::finishLoadedObjecthkTriangleShape, hkTriangleShape::cleanupLoadedObjecthkTriangleShape,
                                      hkTriangleShape::getVtablehkTriangleShape());

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C and 0x20); see hkCylinderShape.cpp.
// Shape from https://github.com/jj-link/brawl src/havok/fn_802D71A8.cpp.
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object); // 0x0C
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                    // 0x20
};

// TODO: cleanup (shape from jj-link/brawl fn_802D71A8)
void hkTriangleShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("TriangleShp", 1, this);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

// TODO: clean up, give variables real names
namespace jj_802D6804 {
extern "C" void fn_802878F0(float *out, void *m, float *v);

extern "C" void fn_802D6804(float *a, void *m, float *out, float r)
{
    float rad[4] __attribute__((aligned(16)));
    float c0[4] __attribute__((aligned(16)));
    float c1[4] __attribute__((aligned(16)));
    float c2[4] __attribute__((aligned(16)));
    float *p = a + 4;
    float t = r + a[3];

    rad[0] = t;
    rad[1] = t;
    rad[2] = t;
    rad[3] = t;

    fn_802878F0(c0, m, p);
    float *q = a + 8;
    fn_802878F0(c1, m, q);
    float *s = a + 12;
    fn_802878F0(c2, m, s);

    out[0] = (c0[0] < c1[0]) ? c0[0] : c1[0];
    out[1] = (c0[1] < c1[1]) ? c0[1] : c1[1];
    out[2] = (c0[2] < c1[2]) ? c0[2] : c1[2];
    out[3] = (c0[3] < c1[3]) ? c0[3] : c1[3];
    out[4] = (c0[0] > c1[0]) ? c0[0] : c1[0];
    out[5] = (c0[1] > c1[1]) ? c0[1] : c1[1];
    out[6] = (c0[2] > c1[2]) ? c0[2] : c1[2];
    out[7] = (c0[3] > c1[3]) ? c0[3] : c1[3];

    out[0] = (out[0] < c2[0]) ? out[0] : c2[0];
    out[1] = (out[1] < c2[1]) ? out[1] : c2[1];
    out[2] = (out[2] < c2[2]) ? out[2] : c2[2];
    out[3] = (out[3] < c2[3]) ? out[3] : c2[3];
    out[4] = (out[4] > c2[0]) ? out[4] : c2[0];
    out[5] = (out[5] > c2[1]) ? out[5] : c2[1];
    out[6] = (out[6] > c2[2]) ? out[6] : c2[2];
    out[7] = (out[7] > c2[3]) ? out[7] : c2[3];

    out[0] = out[0] - rad[0];
    out[1] = out[1] - rad[1];
    out[2] = out[2] - rad[2];
    out[3] = out[3] - rad[3];
    out[4] = out[4] + rad[0];
    out[5] = out[5] + rad[1];
    out[6] = out[6] + rad[2];
    out[7] = out[7] + rad[3];
}
}


// The vertex furthest along the direction; w holds its byte offset from m_vertexA (the vertex id).
void hkTriangleShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    hkVector4 dots;
    dots.x = direction.dot3(m_vertexA);
    dots.y = direction.dot3(m_vertexB);
    dots.z = direction.dot3(m_vertexC);
    dots.w = 0.0f;
    int vertexId;
    hkReal best;
    if (dots.z > dots.y) {
        vertexId = 0x20;
        best = dots.z;
    } else {
        vertexId = 0x10;
        best = dots.y;
    }
    if (dots.x > best) {
        vertexId = 0;
    }
    const hkVector4* vertices = &m_vertexA;
    out = *(const hkVector4*)((const char*)vertices + vertexId);
    out.setIntW(vertexId);
}

// Vertex ids are byte offsets from m_vertexA; w keeps the id. Same body as the capsule's: only the registers of the
// vertex base and the count differ from the target.
void hkTriangleShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    const hkVector4* vertices = &m_vertexA;
    for (int i = 0; i <= numIds - 1; i++) {
        int id = ids[i];
        out[i] = *(const hkVector4*)((const char*)vertices + id);
        out[i].setIntW(id);
    }
}

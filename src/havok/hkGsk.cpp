// Havok translation unit hkGsk.o (main.dol 0x803183A0-0x8031C8CC).
// Functions in address order:
//   0x803183A0   716  findClosestTriangleBackup
//   0x8031866C  1352  checkTriangleBoundaries
//   0x80318BB4    28  isNegative
//   0x80318BD0     8  setFeatureChange
//   0x80318BD8  1372  findClosestTriangle
//   0x80319134  1940  processEdgeTriangle
//   0x803198C8  1352  getClosestFeature
//   0x80319E10   880  transformPoints
//   0x8031A180  1612  reduceDimension
//   0x8031A7CC   724  process_point_edge
//   0x8031AAA0    36  __as
//   0x8031AAC4   128  hkGskCalcSupportDistSquared
//   0x8031AB44   312  exitAndExportCacheImpl
//   0x8031AC7C   208  convertFeatureToClosestDistance
//   0x8031AD4C    68  setAddMul4
//   0x8031AD90   868  getClosestPoint
//   0x8031B0F4  2312  handlePenetration
//   0x8031B9FC   932  reduceDimensionExtended
//   0x8031BDA0  2860  hkGskRecalcContactInternal

#include <havok/hkMath.h>
#include <havok/hkGsk.h>
#include <havok/hkConvexShape.h>
#include <havok/hkTransform.h>
// hkCollideTriangleUtil::getNextModulo3/getPrevModulo3 are inlined in this unit.
#define HK_COLLIDE_TRIANGLE_UTIL_INLINE_MODULO3
#include <havok/hkCollideTriangleUtil.h>

void hkGsk::setFeatureChange(int value) {
    unk14 = value;
}

// The vertex id a simplex vertex keeps in its w word.
static inline u16 hkGsk_vertexId(const hkVector4& v) {
    return (u16)*(const int*)&v.w;
}

// Writes the simplex back to the cache: the dimensions, then each body's vertex ids sorted in descending order
// (B's after A's). The three-element sort swaps the last two back when exactly one swap happened, which keeps the
// winding of a triangle.
// BYTES: the parameter is __restrict (the loads of the simplex move above the stores to the cache).
// TODO: clean up: the cache comes in as void* (the symbol name); its type is hkGskCache.
void hkGsk::exitAndExportCacheImpl(void* __restrict arg) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    hkGskCache& cache = *(hkGskCache*)arg;
    int dimB = m_dimB;
    int dimA = m_dimA;
    cache.m_dimA = dimA;
    cache.m_dimB = dimB;
    {
        const hkVector4* v = verticesA();
        u16 v0 = hkGsk_vertexId(v[0]);
        if (dimA >= 2) {
            int swaps = 0;
            u16 v1 = hkGsk_vertexId(v[1]);
            if (v1 > v0) {
                u16 t = v1;
                v1 = v0;
                v0 = t;
                swaps = 1;
            }
            if (dimA > 2) {
                u16 v2 = hkGsk_vertexId(v[2]);
                if (v2 > v0) {
                    u16 t = v2;
                    v2 = v0;
                    v0 = t;
                    swaps++;
                }
                if (swaps == 1) {
                    u16 t = v2;
                    v2 = v1;
                    v1 = t;
                }
                cache.m_vertices[2] = v2;
            }
            cache.m_vertices[1] = v1;
        }
        cache.m_vertices[0] = v0;
    }
    {
        int dimB = m_dimB;
        const hkVector4* v = verticesB();
        u16 v0 = hkGsk_vertexId(v[0]);
        if (dimB >= 2) {
            int swaps = 0;
            u16 v1 = hkGsk_vertexId(v[1]);
            if (v1 > v0) {
                u16 t = v1;
                v1 = v0;
                v0 = t;
                swaps = 1;
            }
            if (dimB > 2) {
                u16 v2 = hkGsk_vertexId(v[2]);
                if (v2 > v0) {
                    u16 t = v2;
                    v2 = v0;
                    v0 = t;
                    swaps++;
                }
                if (swaps == 1) {
                    u16 t = v2;
                    v2 = v1;
                    v1 = t;
                }
                cache.m_vertices[m_dimA + 2] = v2;
            }
            cache.m_vertices[m_dimA + 1] = v1;
        }
        cache.m_vertices[m_dimA] = v0;
    }
}

// The plane gives the normal and the distance (its w). The point: the single vertex of A, the single vertex of B
// moved along the plane by the distance, or the point kept at 0x130 (weights 1, 0 and 0.5).
void hkGsk::convertFeatureToClosestDistance(const hkVector4& plane, hkGskClosestDistance& out) const {
    out.m_distance = plane.w;
    out.m_normal = plane;
    if (m_dimA == 1) {
        out.m_position = vectorAt(0x20);
        out.m_weight = 1.0f;
    } else if (m_dimB == 1) {
        out.m_position.setAddMul4(vectorAt(0xA0), plane, plane.w);
        out.m_weight = 0.0f;
    } else {
        out.m_position = vectorAt(0x130);
        out.m_weight = 0.5f;
    }
}

// Signed squared distance of the support point difference a - b along the direction.
hkReal hkGskCalcSupportDistSquared(const hkVector4& direction, const hkVector4& a, const hkVector4& b) {
    hkVector4 diff;
    diff.setSub4(a, b);
    hkReal dist = diff.dot3(direction);
    hkReal absDist = (hkReal)__fabs(dist);
    return dist * absDist;
}

// Weak inline copies emitted in this unit; extern "C" placeholders under their fn_ names until the
// instantiating callers are written (shape from https://github.com/jj-link/brawl src/havok/fn_<addr>.cpp).
// hkCdVertex::operator=
// TODO: cleanup (shape from jj-link/brawl fn_8031AAA0)
extern "C" void fn_8031AAA0(float* d, const float* s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// Shape from https://github.com/jj-link/brawl src/havok/fn_80318BB4.cpp.
// hkMath::isNegative-style sign mask (returns 8 for a negative value).
// TODO: cleanup (shape from jj-link/brawl fn_80318BB4)
extern "C" int fn_80318BB4(float f) {
    if (f < 0.0f) {
        return 8;
    }
    return 0;
}

// TODO: cleanup (shape from jj-link/brawl fn_80319E10)
// fn_80319E10: body from https://github.com/jj-link/brawl src/havok/fn_80319E10.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
namespace jj_fn_80319E10 {
#pragma fp_contract on

struct V { float x,y,z,w; } __attribute__((aligned(16)));
struct M {
    V a,b,c,d;
    M() {}
    M(const M& o) { *this = o; }
    M& operator=(const M& o) {
        a.x=o.a.x; a.y=o.a.y; a.z=o.a.z; a.w=o.a.w;
        b.x=o.b.x; b.y=o.b.y; b.z=o.b.z; b.w=o.b.w;
        c.x=o.c.x; c.y=o.c.y; c.z=o.c.z; c.w=o.c.w;
        d.x=o.d.x; d.y=o.d.y; d.z=o.d.z; d.w=o.d.w;
        return *this;
    }
};
extern "C" const f32 lbl_805A46B8;

extern "C" void fn_80319E10(const M* mat, const float* in, int count, float* out) {
    M n;
    M m = *mat;
    n = m;
    for (int i = 0; i < count; ++i) {
        int j = i * 4;
        float* dst = out + j;
        const float* src = in + j;
        float z = src[2], y = src[1], x = src[0];
        dst[0] = n.d.x + (x*n.a.x + y*n.b.x + z*n.c.x);
        dst[1] = n.d.y + (x*n.a.y + y*n.b.y + z*n.c.y);
        dst[2] = n.d.z + (x*n.a.z + y*n.b.z + z*n.c.z);
        dst[3] = lbl_805A46B8;
    }
}
} // namespace jj_fn_80319E10

// TODO: clean up, give variables real names
namespace jj_8031AD90 {
#pragma fp_contract on
#pragma opt_dead_assignments off
#pragma opt_unroll_loops off
struct Vec { float v[4]; Vec(); } __attribute__((aligned(16)));
struct State {
 int countA, countB, limitA, limitB;
 char flag; char pad[3]; int changed; char pad1[8];
 Vec a[4]; Vec unused[4]; Vec b[4]; Vec localB[4];
 Vec dir; float pad3[16]; int status;
 State() : flag(0) {}
};
inline Vec::Vec() {}
class Object_vptr_0 {
public:
 virtual void slot0(); virtual void slot1(); virtual void slot2();
 virtual void slot3(); virtual void slot4(); virtual void slot5();
 virtual void slot6(); virtual void slot7(); virtual void slot8();
 virtual void slot9(); virtual void slot10();
 virtual void slot11(void*, int, Vec*);
 char pad[8]; float radius;
};
struct Body {
 void* transform; float* mat;
 Object_vptr_0* shape_a; Object_vptr_0* shape_b; float threshold;
};
struct Flags { char pad[8]; signed char f0, f1, f2, f3; };
extern "C" int fn_803198C8(hkGsk*, const hkConvexShape*, const hkConvexShape*, const hkTransform*, hkVector4*);
extern const float lbl_805A46B8;
inline Object_vptr_0* prepareFirstShape(State* state, Object_vptr_0* shape, int count) {
 state->countA = count;
 return shape;
}
inline void addScaled(Vec* out, float t, const Vec& direction, const float* base) {
 float x = t * direction.v[0] + base[0];
 float y = t * direction.v[1] + base[1];
 float z = t * direction.v[2] + base[2];
 float w = t * direction.v[3] + base[3];
 out->v[0] = x; out->v[1] = y; out->v[2] = z; out->v[3] = w;
}
extern "C" int fn_8031AD90(Body* __restrict body, Flags* flags, Vec* out1, Vec* out2) {
 Vec v;
 Vec result;
 State state;
 Object_vptr_0* shapeB = body->shape_b;
 Object_vptr_0* shapeA = prepareFirstShape(&state, body->shape_a, flags->f0);
 state.countB = flags->f1;
 state.limitA = flags->f2;
 state.limitB = flags->f3;
 state.changed = 0;
 shapeA->slot11(flags, state.countA, state.a);
 shapeB->slot11((char*)flags + state.countA * 2, state.countB, state.localB);
 fn_803198C8((hkGsk*)&state, (const hkConvexShape*)body->shape_a, (const hkConvexShape*)body->shape_b,
             (const hkTransform*)body->transform, (hkVector4*)&v);
 if (state.changed) ((hkGsk*)&state)->exitAndExportCacheImpl(flags);
 Object_vptr_0* first = body->shape_a;
 Object_vptr_0* second = body->shape_b;
 float* m = body->mat;
 float w_a = first->radius;
 float x = v.v[0], y = v.v[1], z = v.v[2];
 float w_b = second->radius;
 float diff = (v.v[3] - w_a) - w_b;
 out1->v[0] = z * m[8] + (x * m[0] + y * m[4]);
 out1->v[1] = z * m[9] + (x * m[1] + y * m[5]);
 out1->v[2] = z * m[10] + (x * m[2] + y * m[6]);
 out1->v[3] = diff;
 if (diff < body->threshold) {
  if (state.countA == 1) {
   float t = second->radius - v.v[3];
   addScaled(&result, t, v, state.a[0].v);
  } else if (state.countB == 1) {
   float t = second->radius;
   addScaled(&result, t, v, state.b[0].v);
  } else {
   float t = second->radius - v.v[3];
   addScaled(&result, t, v, state.pad3);
  }
  m = body->mat;
  float pz = result.v[2], py = result.v[1], px = result.v[0];
  out2->v[0] = m[12] + (pz * m[8] + (px * m[0] + py * m[4]));
  out2->v[1] = m[13] + (pz * m[9] + (px * m[1] + py * m[5]));
  out2->v[2] = m[14] + (pz * m[10] + (px * m[2] + py * m[6]));
  out2->v[3] = lbl_805A46B8;
  return 0;
 }
 return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_8031AD4C {
#pragma fp_contract on

extern "C" void setAddMul4__9hkVector4FRC9hkVector4RC9hkVector4f(float* dest, const float* src1, const float* src2, float scale) {
    dest[0] = src1[0] + scale * src2[0];
    dest[1] = src1[1] + scale * src2[1];
    dest[2] = src1[2] + scale * src2[2];
    dest[3] = src1[3] + scale * src2[3];
}
}

// fn_8031A7CC (map name process_point_edge): the simplex is an edge v[0]-v[1] and the new point lies past one of
// its ends or beside it. Beside it the search direction becomes the edge's normal towards the point (sign picks
// the side convention); past an end the edge drops that vertex and the direction is the point minus the kept one.
// HYPOTHESIS: the parameter names; 8 is the sign value the callers pass (the vector comparison mask bit).
// BYTES: point is not const (the target reloads it after every store to direction).
// TODO: clean up: fn_ name and the int sign flags.
extern "C" void fn_8031A7CC(hkVector4& point, hkVector4* vertices, int* dimension, hkVector4& direction,
                            int sign) {
    hkVector4 edge;
    edge.setSub4(vertices[1], vertices[0]);
    hkVector4 d1;
    d1.setSub4(vertices[1], point);
    hkVector4 d0;
    d0.setSub4(vertices[0], point);
    hkReal dot1 = d1.dot3(edge);
    hkReal dot0 = d0.dot3(edge);
    int side1 = (dot1 < 0.0f) ? 8 : 0;
    int side0 = (dot0 < 0.0f) ? 8 : 0;
    if (side1 != side0) {
        hkVector4 normal;
        normal.setCross(d1, d0);
        if (sign == 8) {
            direction.setCross(edge, normal);
        } else {
            direction.setCross(normal, edge);
        }
    } else {
        if (side1 != 0) {
            vertices[0] = vertices[1];
            vertices[4] = vertices[5];
        }
        (*dimension)--;
        if (sign == 8) {
            direction.setSub4(point, vertices[0]);
        } else {
            direction.setSub4(vertices[0], point);
        }
    }
}

// fn_803183A0 (map name findClosestTriangleBackup): for each face of the tetrahedron v[0..3] through v[i] whose two
// neighbour distances are both non-negative, marks (-1) the neighbour on the far side of the point; returns the first
// face whose distance stays positive, or -1.
// TODO: clean up: draft (76%): the target walks the index table with a pointer and an index side by side and keeps
// more induction variables; fn_ name and the raw distance array.
extern "C" int fn_803183A0(const hkVector4& point, const hkVector4* vertices, hkReal* distances) {
    for (int i = 0; i < 3; i++) {
        int b = hkCollideTriangleUtil::getNextModulo3(i);
        int a = hkCollideTriangleUtil::getPrevModulo3(i);
        if (distances[b] >= 0.0f && distances[a] >= 0.0f) {
            hkVector4 eB;
            eB.setSub4(vertices[b], vertices[i]);
            hkVector4 eA;
            eA.setSub4(vertices[a], vertices[i]);
            hkVector4 d;
            d.setSub4(point, vertices[i]);
            hkVector4 e3;
            e3.setSub4(vertices[3], vertices[i]);
            hkSimdReal dB = d.dot3(eB);
            hkSimdReal dA = d.dot3(eA);
            hkSimdReal eeB = e3.dot3(eB);
            hkSimdReal eeA = e3.dot3(eA);
            if (dB * eeA < dA * eeB) {
                distances[a] = -1.0f;
            } else {
                distances[b] = -1.0f;
            }
        }
    }
    if (distances[0] > 0.0f) {
        return 0;
    }
    if (distances[1] > 0.0f) {
        return 1;
    }
    if (distances[2] > 0.0f) {
        return 2;
    }
    return -1;
}

// fn_8031866C (map name checkTriangleBoundaries): the signs of the point against the three edges of the triangle
// (vertices 0..2, their partners at 4..6). Returns the edge mask (x: edge 1-2, y: edge 2-0, z: edge 0-1; 14 when the
// point lies inside all three). With flag set the triangle's normal becomes the solver's plane; a point inside but
// below the plane flips the plane and the winding of the triangle (vertices 0 and 1 swap).
// HYPOTHESIS: 0x120 is the separating plane and 0x160 the edge distances.
// TODO: clean up: fn_ name and the raw offsets of the solver state.
extern "C" int fn_8031866C(hkGsk* gsk, const hkVector4* point, hkVector4* triangle, int flag) {
    hkVector4 e12;
    hkVector4 e20;
    hkVector4 e01;
    hkVector4 normal;
    hkVector4 dots;
    hkVector4 d1;
    hkVector4 d2;
    hkVector4 d0;
    hkVector4 c1;
    hkVector4 c2;
    hkVector4 c0;
    e12.setSub4(triangle[2], triangle[1]);
    e20.setSub4(triangle[0], triangle[2]);
    e01.setSub4(triangle[1], triangle[0]);
    normal.setCross(e12, e20);
    d1.setSub4(*point, triangle[1]);
    d2.setSub4(*point, triangle[2]);
    d0.setSub4(*point, triangle[0]);
    c1.setCross(d1, e12);
    c2.setCross(d2, e20);
    // MATCH-ONLY: the two unused results split the scheduling blocks where the image does.
    dots.compareLessThanZero4();
    dots.compareLessThanZero4();
    c0.setCross(d0, e01);
    dots.x = c1.dot3(normal);
    dots.y = c2.dot3(normal);
    dots.z = c0.dot3(normal);
    dots.w = 0.0f;
    gsk->vectorAt(0x160) = dots;
    int mask = dots.compareLessThanZero4() & 0xe;
    if (flag) {
        gsk->vectorAt(0x120) = normal;
        if (mask == 14) {
            hkVector4 diff;
            diff.setSub4(gsk->m_verticesA[0], gsk->unkA0[0]);
            int side = (normal.dot3(diff) < 0.0f) ? 8 : 0;
            if (side) {
                gsk->vectorAt(0x120).setNeg4(normal);
                hkVector4 t0 = triangle[0];
                triangle[0] = triangle[1];
                triangle[1] = t0;
                hkVector4 t4 = triangle[4];
                triangle[4] = triangle[5];
                triangle[5] = t4;
                hkReal d = gsk->vectorAt(0x160).x;
                gsk->vectorAt(0x160).x = gsk->vectorAt(0x160).y;
                gsk->vectorAt(0x160).y = d;
                gsk->unk14 = 1;
            }
        }
    }
    return mask;
}

// fn_80318BD8 (map name findClosestTriangle): the point against the three faces of the tetrahedron v[0..3] through
// v[3] (face i is opposite v[i]). Each face gets its signed squared distance ratio; the faces are sorted and the
// largest one wins when it clearly beats the next (index of the face), -1 when the point is inside all faces,
// otherwise fn_803183A0 picks the face. HYPOTHESIS: scale only weights the point offset.
// TODO: clean up: fn_ name; the sorted index does not follow the swaps (as in the target).
extern "C" int fn_80318BD8(const hkVector4& point, const hkVector4* vertices, hkReal scale) {
    hkVector4 normals[3];
    hkVector4 e12;
    hkVector4 e20;
    hkVector4 e01;
    hkVector4 e03;
    hkVector4 e13;
    hkVector4 e23;
    hkVector4 d;
    hkVector4 dists;
    hkVector4 absDists;
    hkVector4 sq;
    hkReal ratio[3];
    e12.setSub4(vertices[2], vertices[1]);
    e20.setSub4(vertices[0], vertices[2]);
    e01.setSub4(vertices[1], vertices[0]);
    e03.setSub4(vertices[3], vertices[0]);
    e13.setSub4(vertices[3], vertices[1]);
    e23.setSub4(vertices[3], vertices[2]);
    normals[0].setCross(e12, e13);
    normals[1].setCross(e20, e23);
    normals[2].setCross(e01, e03);
    d.setSub4(point, vertices[3]);
    d.mul4(scale);
    dists.x = d.dot3(normals[0]);
    dists.y = d.dot3(normals[1]);
    dists.z = d.dot3(normals[2]);
    dists.w = 0.0f;
    absDists.setAbs4(dists);
    sq.setMul4(dists, absDists);
    for (int i = 0; i < 3; i++) {
        hkReal len = normals[i].lengthSquared3();
        if (len != 0.0f) {
            ratio[i] = sq(i) / len;
        } else {
            ratio[i] = 3.40282e38f;
        }
    }
    int idx = 1;
    if (ratio[0] > ratio[1]) {
        hkReal t = ratio[0];
        ratio[0] = ratio[1];
        ratio[1] = t;
        idx = 0;
    }
    if (ratio[1] > ratio[2]) {
        hkReal t = ratio[1];
        ratio[1] = ratio[2];
        ratio[2] = t;
        if (ratio[0] > ratio[1]) {
            t = ratio[0];
            ratio[0] = ratio[1];
            ratio[1] = t;
        }
    } else {
        idx = 2;
    }
    if (ratio[2] < 1.0000001e-6f) {
        return -1;
    }
    if (ratio[2] > 1.1f * ratio[1]) {
        return idx;
    }
    hkVector4 copy = dists;
    return fn_803183A0(point, vertices, &copy(0));
}

extern "C" int fn_8031A180(hkGsk* gsk);
extern "C" void fn_8031B0F4(hkGsk* gsk, const hkConvexShape* shapeA, const hkConvexShape* shapeB,
                            const hkTransform* aTb);

// The plane of the closest feature (0x120) and the penetration side flag (0x170: 8 or -8 when one body may not grow
// its simplex). HYPOTHESIS: the meanings. TODO: clean up: raw offsets (an accessor would be called out of line here).
#define HKGSK_PLANE(gsk) (*(hkVector4*)(gsk)->unk120)
#define HKGSK_SIDE(gsk) (*(int*)((gsk)->unk120 + 0x50))

#pragma push
#pragma dont_inline on
// fn_803198C8 (map name getClosestFeature): GJK iteration. B's simplex goes into A's frame, then each round reduces
// the simplex to the closest feature and grows it by the support vertex of A (odd rounds first) or B along the
// plane, until neither support vertex gets closer than eps * |plane|^2 (eps doubles every round). Exports the
// normalized plane with the distance in w. Returns 4 when the simplex degenerates and the solver may not handle
// penetration (flag at 0x10), 0 otherwise.
// TODO: clean up: fn_ name; the callees fn_8031A180 (reduceDimension) and fn_8031B0F4 (handlePenetration) are not
// written yet.
extern "C" int fn_803198C8(hkGsk* gsk, const hkConvexShape* shapeA, const hkConvexShape* shapeB,
                           const hkTransform* aTb, hkVector4* out) {
    jj_fn_80319E10::fn_80319E10((const jj_fn_80319E10::M*)aTb, (const float*)gsk->m_verticesB, gsk->m_dimB,
                                (float*)gsk->unkA0);
    hkReal eps = 1e-10f;
    int iter = 0;
    for (;;) {
        eps *= 2.0f;
        int oldDim = gsk->m_dimA + gsk->m_dimB;
        iter++;
        int result = fn_8031A180(gsk);
        hkReal len2 = HKGSK_PLANE(gsk).lengthSquared3();
        gsk->unk14 |= (gsk->m_dimA + gsk->m_dimB) - oldDim;
        hkVector4 diff;
        diff.setSub4(gsk->m_verticesA[0], gsk->unkA0[0]);
        hkReal dist = diff.dot3(HKGSK_PLANE(gsk));
        hkReal limit;
        if (result != 0 || dist * (hkMath::fabs)(dist) <= (limit = eps * len2) || len2 < eps) {
            if (!(bool)*(const hkBool*)&gsk->unk10) {
                fn_8031B0F4(gsk, shapeA, shapeB, aTb);
                break;
            }
            if (gsk->m_dimA + gsk->m_dimB > 4) {
                if (gsk->m_dimA > gsk->m_dimB) {
                    gsk->m_dimA = 3;
                    gsk->m_dimB = 1;
                } else {
                    gsk->m_dimA = 1;
                    gsk->m_dimB = 3;
                }
            }
            return 4;
        }
        result = iter & 1;
        if (result && gsk->m_dimA != gsk->unk8 && HKGSK_SIDE(gsk) != 8) {
            hkVector4 dir;
            dir.setNeg4(HKGSK_PLANE(gsk));
            shapeA->getSupportingVertex(dir, gsk->m_verticesA[gsk->m_dimA]);
            if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[0]) > limit) {
                switch (gsk->m_dimA) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[2]) < limit) {
                        goto searchB;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[1]) < limit) {
                        goto searchB;
                    }
                }
                gsk->m_dimA++;
                gsk->setFeatureChange(1);
                continue;
            }
        }
    searchB:
        if (gsk->m_dimB != gsk->unkC && HKGSK_SIDE(gsk) != -8) {
            hkVector4 dir;
            dir._setRotatedInverseDir(aTb->getRotation(), HKGSK_PLANE(gsk));
            shapeB->getSupportingVertex(dir, gsk->m_verticesB[gsk->m_dimB]);
            if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesB[gsk->m_dimB], gsk->m_verticesB[0]) > limit) {
                switch (gsk->m_dimB) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesB[gsk->m_dimB], gsk->m_verticesB[2]) < limit) {
                        goto searchA;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesB[gsk->m_dimB], gsk->m_verticesB[1]) < limit) {
                        goto searchA;
                    }
                }
                gsk->unkA0[gsk->m_dimB]._setTransformedPos(*aTb, gsk->m_verticesB[gsk->m_dimB]);
                gsk->m_dimB++;
                gsk->setFeatureChange(1);
                continue;
            }
        }
    searchA:
        if (result) {
            break;
        }
        if (gsk->m_dimA != gsk->unk8 && HKGSK_SIDE(gsk) != 8) {
            hkVector4 dir;
            dir.setNeg4(HKGSK_PLANE(gsk));
            shapeA->getSupportingVertex(dir, gsk->m_verticesA[gsk->m_dimA]);
            if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[0]) > limit) {
                switch (gsk->m_dimA) {
                case 3:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[2]) < limit) {
                        break;
                    }
                case 2:
                    if (hkGskCalcSupportDistSquared(dir, gsk->m_verticesA[gsk->m_dimA], gsk->m_verticesA[1]) < limit) {
                        break;
                    }
                default:
                    gsk->m_dimA++;
                    gsk->setFeatureChange(1);
                    continue;
                }
            }
        }
        break;
    }
    hkVector4 d;
    d.setSub4(gsk->m_verticesA[0], gsk->unkA0[0]);
    HKGSK_PLANE(gsk).normalize3();
    *out = HKGSK_PLANE(gsk);
    hkReal dist = d.dot3(HKGSK_PLANE(gsk));
    (*out)(3) = dist;
    HKGSK_PLANE(gsk)(3) = dist;
    return 0;
}
#pragma pop

// fn_80319134 (map name processEdgeTriangle): the simplex is an edge of one body (edge[0..1], partners at 4..5) and
// a triangle of the other (triangle[0..2], partners at 4..6). Returns 1 when the edge pierces the triangle (the
// bodies overlap), 0 when the edge shrinks to a vertex (dimEdge drops; sign goes to the side flag at 0x170 in the
// second form), 2 when the triangle shrinks to the edge closest to the edge (dimTriangle drops). flag selects the
// form: with it the triangle's own normal decides, without it the solver's plane (0x120) and the edge distances
// that fn_8031866C left at 0x160.
// TODO: clean up: fn_ name and the raw solver offsets.
// TODO: clean up: local swap helper (its temporaries take the lowest stack slots, as in the target).
static inline void hkGsk_swapVector(hkVector4& a, hkVector4& b) {
    hkVector4 t = a;
    a = b;
    b = t;
}

extern "C" int fn_80319134(hkGsk* gsk, hkVector4* edge, hkVector4* triangle, int* dimEdge, int* dimTriangle,
                           const hkBool& flag, int sign) {
    int dummy __attribute__((aligned(16))) = 0; // TODO: clean up (match-only: keeps the hkBool test materialised)
    if (flag) {
        hkVector4 e1;
        e1.setSub4(triangle[1], triangle[2]);
        hkVector4 e0;
        e0.setSub4(triangle[0], triangle[2]);
        hkVector4 normal;
        // hkVector4::setCross(e1, e0), written out: the header's version evaluates in another order.
        hkReal nx = e1.y * e0.z - e1.z * e0.y;
        hkReal ny = e1.z * e0.x - e1.x * e0.z;
        hkReal nz = e1.x * e0.y - e1.y * e0.x;
        normal.set(nx, ny, nz, 0.0f);
        hkVector4 dA;
        dA.setSub4(edge[0], triangle[0]);
        hkVector4 dB;
        dB.setSub4(edge[1], triangle[0]);
        hkReal distA = normal.dot3(dA);
        hkReal distB = normal.dot3(dB);
        int sideA = (distA < 0.0f) ? 8 : 0;
        int sideB = (distB < 0.0f) ? 8 : 0;
        hkVector4 p;
        hkVector4 dir;
        if (sideA == sideB) {
            goto sameSide;
        }
        {
            hkReal t = distA / (distA - distB);
            hkVector4* pp = &p;
            pp->setInterpolate4(edge[0], edge[1], t);
            if (fn_8031866C(gsk, pp, triangle, 0) == 14) {
                return 1;
            }
        }
    lineSeg:
        dir.setSub4(edge[1], edge[0]);
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r1;
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r0;
        hkCollideTriangleUtil::closestLineSegLineSeg(edge[0], dir, triangle[2], e1, r1);
        hkCollideTriangleUtil::closestLineSegLineSeg(edge[0], dir, triangle[2], e0, r0);
        int k = r1.m_distanceSquared > r0.m_distanceSquared;
        triangle[k] = triangle[2];
        triangle[k + 4] = triangle[6];
        (*dimTriangle)--;
        return 2;
    sameSide:
        // TODO: clean up: the goto layout is match-only.
        hkReal absB = (hkReal)fabs(distB);
        hkReal absA = (hkReal)fabs(distA);
        if (absA > absB) {
            hkGsk_swapVector(edge[0], edge[1]);
            hkGsk_swapVector(edge[4], edge[5]);
        }
        if (fn_8031866C(gsk, edge, triangle, 8) != 14) {
            goto lineSeg;
        }
        (*dimEdge)--;
        return 0;
    }

    hkVector4 oldDots;
    hkVector4 d1;
    hkVector4 d0;
    oldDots = gsk->vectorAt(0x160);
    d1.setSub4(edge[1], triangle[0]);
    hkReal dist1 = gsk->vectorAt(0x120).dot3(d1);
    d0.setSub4(edge[0], triangle[0]);
    hkReal dist0 = gsk->vectorAt(0x120).dot3(d0);
    if (((dist0 * dist1) < 0.0f ? 8 : 0) != 0) {
        hkReal t = dist0 / (dist0 - dist1);
        hkVector4 p;
        hkVector4* pp = &p;
        pp->setInterpolate4(edge[0], edge[1], t);
        if (fn_8031866C(gsk, pp, triangle, 0) == 14) {
            return 1;
        }
    }
    int mask = fn_8031866C(gsk, &edge[1], triangle, 0);
    if (mask == 14) {
        (*dimEdge)--;
        edge[0] = edge[1];
        edge[4] = edge[5];
        *(int*)(gsk->unk120 + 0x50) = sign;
        return 0;
    }
    const hkVector4& dots = gsk->vectorAt(0x160);
    if (mask == 6) {
        goto drop0;
    } else if (mask == 10) {
        goto drop1;
    } else if (mask == 12) {
        goto keep;
    } else if (mask == 8) {
        hkReal u = dots.y - oldDots.y;
        hkReal v = dots.z - oldDots.z;
        if (!(u * oldDots.z > v * oldDots.y)) {
            goto drop1;
        }
        goto keep;
    } else if (mask == 4) {
        hkReal u = dots.z - oldDots.z;
        hkReal v = dots.x - oldDots.x;
        if (!(u * oldDots.x > v * oldDots.z)) {
            goto keep;
        }
        goto drop0;
    } else if (mask == 2) {
        hkReal u = dots.x - oldDots.x;
        hkReal v = dots.y - oldDots.y;
        if (u * oldDots.y > v * oldDots.x) {
            goto drop1;
        }
    }
drop0:
    (*dimTriangle)--;
    triangle[0] = triangle[2];
    triangle[4] = triangle[6];
    return 2;
drop1:
    (*dimTriangle)--;
    triangle[1] = triangle[2];
    triangle[5] = triangle[6];
    return 2;
keep:
    (*dimTriangle)--;
    return 2;
}


#pragma push
#pragma dont_inline on
// Signed edge of fn_8031866C's mask (negative: a vertex region, -8 + vertex).
static const s8 s_gskEdgeFromMask[16] = {-1, -1, 2, -1, 1, -1, -8, -1, 0, -1, -7, -1, -6, -1, -1, -1};

// fn_8031A180 (map name reduceDimension): reduces the simplex pair (A's dimA vertices at 0x20 with B's in A's frame at
// 0xA0) to the closest feature pair and sets the plane (0x120) towards it. Each simplex shape (dimA, dimB) has its
// case; the cases that drop vertices go on with the smaller shape. Returns 1 when the shape is not handled (or the
// origin is inside), 0 otherwise (0x174 keeps dimB).
// TODO: clean up: fn_ name; the B-side vertices are hkCdVertex (their copies go through fn_8031AAA0), the plane and
// the side flag are raw offsets.
extern "C" int fn_8031A180(hkGsk* gsk) {
    HKGSK_SIDE(gsk) = 0;
    for (;;) {
        switch ((gsk->m_dimA << 3) | gsk->m_dimB) {
        case 9:
            HKGSK_PLANE(gsk).setSub4(gsk->m_verticesA[0], gsk->unkA0[0]);
            goto done;
        case 10:
        case10:
            fn_8031A7CC(gsk->m_verticesA[0], gsk->unkA0, &gsk->m_dimB, HKGSK_PLANE(gsk), 8);
            goto done;
        case 17:
        case17:
            fn_8031A7CC(gsk->unkA0[0], gsk->m_verticesA, &gsk->m_dimA, HKGSK_PLANE(gsk), -8);
            goto done;
        case 11:
        case11: {
            int mask = fn_8031866C(gsk, &gsk->m_verticesA[0], gsk->unkA0, 8);
            if (mask == 14) {
                goto done;
            }
            int e = s_gskEdgeFromMask[mask];
            if (e < 0) {
                e += 8;
                if (e > 3) {
                    e = 1;
                }
                gsk->m_dimB--;
                gsk->unkA0[e] = gsk->unkA0[2];
                fn_8031AAA0((float*)&gsk->m_verticesB[e], (const float*)&gsk->m_verticesB[2]);
                goto case10;
            }
            int a = lbl_805A47DC[e];
            int b = lbl_805A47DC[e + 2];
            hkVector4 d0;
            d0.setSub4(gsk->m_verticesA[0], gsk->unkA0[e]);
            hkVector4 d1;
            d1.setSub4(gsk->unkA0[a], gsk->unkA0[e]);
            hkVector4 d2;
            d2.setSub4(gsk->unkA0[b], gsk->unkA0[e]);
            if (fn_80318BB4(d0.dot3(d1))) {
                gsk->m_dimB = 2;
                gsk->unkA0[a] = gsk->unkA0[2];
                fn_8031AAA0((float*)&gsk->m_verticesB[a], (const float*)&gsk->m_verticesB[2]);
            } else {
                gsk->m_dimB = 2;
                gsk->unkA0[b] = gsk->unkA0[2];
                fn_8031AAA0((float*)&gsk->m_verticesB[b], (const float*)&gsk->m_verticesB[2]);
                continue;
            }
            if (fn_80318BB4(d0.dot3(d2))) {
                if (b == gsk->m_dimB) {
                    b = a;
                }
                gsk->m_dimB--;
                gsk->unkA0[b] = gsk->unkA0[gsk->m_dimB];
                fn_8031AAA0((float*)&gsk->m_verticesB[b], (const float*)&gsk->m_verticesB[gsk->m_dimB]);
            }
            continue;
        }
        case 25:
        case25: {
            int mask = fn_8031866C(gsk, &gsk->unkA0[0], gsk->m_verticesA, -8);
            if (mask == 14) {
                goto done;
            }
            int e = s_gskEdgeFromMask[mask];
            if (e < 0) {
                e += 8;
                if (e > 3) {
                    e = 1;
                }
                gsk->m_dimA--;
                fn_8031AAA0((float*)&gsk->m_verticesA[e], (const float*)&gsk->m_verticesA[2]);
                goto case17;
            }
            int a = lbl_805A47DC[e];
            int b = lbl_805A47DC[e + 2];
            hkVector4 d0;
            d0.setSub4(gsk->unkA0[0], gsk->m_verticesA[e]);
            hkVector4 d1;
            d1.setSub4(gsk->m_verticesA[a], gsk->m_verticesA[e]);
            hkVector4 d2;
            d2.setSub4(gsk->m_verticesA[b], gsk->m_verticesA[e]);
            if (fn_80318BB4(d0.dot3(d1))) {
                gsk->m_dimA = 2;
                fn_8031AAA0((float*)&gsk->m_verticesA[a], (const float*)&gsk->m_verticesA[2]);
            } else {
                gsk->m_dimA = 2;
                fn_8031AAA0((float*)&gsk->m_verticesA[b], (const float*)&gsk->m_verticesA[2]);
                continue;
            }
            if (fn_80318BB4(d0.dot3(d2))) {
                if (b == gsk->m_dimA) {
                    b = a;
                }
                gsk->m_dimA--;
                fn_8031AAA0((float*)&gsk->m_verticesA[b], (const float*)&gsk->m_verticesA[gsk->m_dimA]);
            }
            continue;
        }
        case 19: {
            int result = fn_80319134(gsk, gsk->m_verticesA, gsk->unkA0, &gsk->m_dimA, &gsk->m_dimB,
                                     hkBool(*(int*)(gsk->unk120 + 0x54) == 2), 8);
            switch (result) {
            case 1:
                goto fail;
            case 2:
                goto case18;
            case 0:
            default:
                goto done;
            }
        }
        case 26: {
            int result = fn_80319134(gsk, gsk->unkA0, gsk->m_verticesA, &gsk->m_dimB, &gsk->m_dimA,
                                     hkBool(*(int*)(gsk->unk120 + 0x54) == 2), -8);
            switch (result) {
            case 1:
                goto fail;
            case 2:
                break;
            case 0:
            default:
                goto done;
            }
        }
        case 18:
        case18: {
            hkVector4 edgeA;
            edgeA.setSub4(gsk->m_verticesA[1], gsk->m_verticesA[0]);
            hkVector4 edgeB;
            edgeB.setSub4(gsk->unkA0[1], gsk->unkA0[0]);
            int result = hkCollideTriangleUtil::closestLineSegLineSeg(
                gsk->m_verticesA[0], edgeA, gsk->unkA0[0], edgeB,
                *(hkCollideTriangleUtil::ClosestLineSegLineSegResult*)(gsk->unk120 + 0x10));
            if (result == 0) {
                HKGSK_PLANE(gsk).setCross(edgeA, edgeB);
                hkVector4 d;
                d.setSub4(gsk->m_verticesA[0], gsk->unkA0[0]);
                if (fn_80318BB4(HKGSK_PLANE(gsk).dot3(d))) {
                    HKGSK_PLANE(gsk).setNeg4(HKGSK_PLANE(gsk));
                }
                goto done;
            }
            if (result & 1) {
                fn_8031AAA0((float*)&gsk->m_verticesA[0], (const float*)&gsk->m_verticesA[1]);
                gsk->m_dimA = 1;
            } else if (result & 2) {
                gsk->m_dimA = 1;
            }
            if (result & 4) {
                gsk->unkA0[0] = gsk->unkA0[1];
                fn_8031AAA0((float*)&gsk->m_verticesB[0], (const float*)&gsk->m_verticesB[1]);
                gsk->m_dimB = 1;
            } else if (result & 8) {
                gsk->m_dimB = 1;
            }
            continue;
        }
        case 12: {
            int i = fn_80318BD8(gsk->m_verticesA[0], gsk->unkA0, 1.0f);
            if (i < 0) {
                goto fail;
            }
            gsk->m_dimB--;
            gsk->unkA0[i] = gsk->unkA0[3];
            fn_8031AAA0((float*)&gsk->m_verticesB[i], (const float*)&gsk->m_verticesB[3]);
            goto case11;
        }
        case 33: {
            int i = fn_80318BD8(gsk->unkA0[0], gsk->m_verticesA, -1.0f);
            if (i < 0) {
                goto fail;
            }
            gsk->m_dimA--;
            fn_8031AAA0((float*)&gsk->m_verticesA[i], (const float*)&gsk->m_verticesA[3]);
            goto case25;
        }
        case 0:
        default:
            goto fail;
        }
    }
fail:
    return 1;
done:
    *(int*)(gsk->unk120 + 0x54) = gsk->m_dimB;
    return 0;
}
#pragma pop




// fn_8031B0F4 (map name handlePenetration): the simplex is padded to a tetrahedron (repeating vertices, or 3 points
// when one side is a triangle and the other a vertex), the penetration depth search runs on it, and the simplex the
// search leaves (vertex ids in w; equal ids are folded) becomes the new closest feature. HYPOTHESIS: the name.
// TODO: clean up: fn_ name, raw w ids.
extern "C" int fn_8031EB28(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                           hkVector4* verticesA, hkVector4* verticesB, hkVector4* points, hkReal epsilon,
                           int* numPoints, void* out);
// MATCH-ONLY: the comma form reads the id like the inlined getter of the original vertex class.
#define HKGSK_ID(v) (0, *(const int*)&(v).w)

extern "C" void fn_8031B0F4(hkGsk* gsk, const hkConvexShape* shapeA, const hkConvexShape* shapeB,
                            const hkTransform* aTb) {
    int dummy __attribute__((aligned(16))) = 0; // TODO: clean up (match-only: copy propagation off)
    int numPoints = 4;
    if (gsk->m_dimB >= 3) {
        if (gsk->m_dimB > 3) {
            gsk->m_verticesA[3] = gsk->m_verticesA[0];
        } else if (gsk->m_dimA > 1) {
            gsk->m_verticesA[3] = gsk->m_verticesA[1];
            gsk->m_verticesB[3] = gsk->m_verticesB[0];
            gsk->unkA0[3] = gsk->unkA0[0];
        } else {
            numPoints = 3;
        }
        gsk->m_verticesA[1] = gsk->m_verticesA[0];
        gsk->m_verticesA[2] = gsk->m_verticesA[0];
    } else if (gsk->m_dimA >= 3) {
        if (gsk->m_dimA > 3) {
            gsk->m_verticesB[3] = gsk->m_verticesB[0];
            gsk->unkA0[3] = gsk->unkA0[0];
        } else if (gsk->m_dimB > 1) {
            gsk->m_verticesA[3] = gsk->m_verticesA[0];
            gsk->m_verticesB[3] = gsk->m_verticesB[1];
            gsk->unkA0[3] = gsk->unkA0[1];
        } else {
            numPoints = 3;
        }
        gsk->m_verticesB[1] = gsk->m_verticesB[0];
        gsk->unkA0[1] = gsk->unkA0[0];
        gsk->m_verticesB[2] = gsk->m_verticesB[0];
        gsk->unkA0[2] = gsk->unkA0[0];
    } else {
        numPoints = 1;
    }

    hkVector4 points[4];
    for (int i = 0; i < numPoints; i++) {
        points[i].setSub4(gsk->m_verticesA[i], gsk->unkA0[i]);
    }
    hkGskClosestDistance out;
    fn_8031EB28(shapeA, shapeB, *aTb, gsk->m_verticesA, gsk->m_verticesB, points, 1e-4f, &numPoints, &out);

    if (numPoints == 1) {
        gsk->m_dimB = 1;
        gsk->m_dimA = 1;
    } else {
        gsk->m_dimB = 3;
        gsk->m_dimA = 3;
        if (HKGSK_ID(gsk->m_verticesA[1]) == HKGSK_ID(gsk->m_verticesA[2])) {
            gsk->m_dimA = 2;
        } else if (HKGSK_ID(gsk->m_verticesA[0]) == HKGSK_ID(gsk->m_verticesA[2])) {
            gsk->m_dimA = 2;
        }
        if (gsk->m_dimA >= 2 && HKGSK_ID(gsk->m_verticesA[0]) == HKGSK_ID(gsk->m_verticesA[1])) {
            gsk->m_dimA--;
            gsk->m_verticesA[0] = gsk->m_verticesA[gsk->m_dimA];
        }
        if (HKGSK_ID(gsk->m_verticesB[1]) == HKGSK_ID(gsk->m_verticesB[2])) {
            gsk->m_dimB--;
        } else if (HKGSK_ID(gsk->m_verticesB[0]) == HKGSK_ID(gsk->m_verticesB[2])) {
            gsk->m_dimB--;
        }
        if (gsk->m_dimB >= 2 && HKGSK_ID(gsk->m_verticesB[0]) == HKGSK_ID(gsk->m_verticesB[1])) {
            gsk->m_dimB--;
            gsk->m_verticesB[0] = gsk->m_verticesB[gsk->m_dimB];
        }
        hkTransform t;
        hkVector4 dirA;
        hkVector4 dirB;
        // The columns go through locals before they reach the copy (their stack slots prove it).
        hkVector4 col0 = aTb->m_rotation.m_col0;
        hkVector4 col1 = aTb->m_rotation.m_col1;
        hkVector4 col2 = aTb->m_rotation.m_col2;
        hkVector4 translation = aTb->m_translation;
        t.m_rotation.m_col0 = col0;
        t.m_rotation.m_col1 = col1;
        t.m_rotation.m_col2 = col2;
        t.m_translation = translation;
        int nB = gsk->m_dimB;
        for (int i = 0; i < nB; i++) {
            gsk->unkA0[i]._setTransformedPos(t, gsk->m_verticesB[i]);
        }
        if (gsk->m_dimA + gsk->m_dimB > 4) {
            gsk->reduceDimensionExtended();
        }
        if (gsk->m_dimA == 2 && gsk->m_dimB == 2) {
            dirA.setSub4(gsk->m_verticesA[1], gsk->m_verticesA[0]);
            dirB.setSub4(gsk->unkA0[1], gsk->unkA0[0]);
            hkCollideTriangleUtil::closestLineSegLineSeg(
                gsk->m_verticesA[0], dirA, gsk->unkA0[0], dirB,
                *(hkCollideTriangleUtil::ClosestLineSegLineSegResult*)(gsk->unk120 + 0x10));
        }
    }
    HKGSK_PLANE(gsk) = out.m_normal;
    gsk->unk14 = 1;
}
#undef HKGSK_ID

// A vertex of one body inside the other's triangle becomes the whole simplex of that body; otherwise the closest
// pair of edges is kept (the vertex of each triangle not on that edge is dropped).
// BYTES: the best distance is an hkSimdReal (copy propagation off: the loops keep the index and its byte offset
// side by side instead of folding the base into pointer induction variables).
void hkGsk::reduceDimensionExtended() {
    if (m_dimB == 3) {
        for (int i = 0; i < m_dimA; i++) {
            if (fn_8031866C(this, &m_verticesA[i], unkA0, 0) == 14) {
                m_verticesA[0] = m_verticesA[i];
                m_dimA = 1;
                return;
            }
        }
    }
    if (m_dimA == 3) {
        for (int i = 0; i < m_dimB; i++) {
            if (fn_8031866C(this, &unkA0[i], m_verticesA, 0) == 14) {
                m_verticesB[0] = m_verticesB[i];
                unkA0[0] = unkA0[i];
                m_dimB = 1;
                return;
            }
        }
    }
    int numA = (m_dimA == 3) ? 3 : 1;
    int numB = (m_dimB == 3) ? 3 : 1;
    hkSimdReal best = 3.40282346638528859812e+38f;
    int bestA = 0;
    int bestB = 0;
    for (int i = 0; i < numA; i++) {
        for (int j = 0; j < numB; j++) {
            hkVector4 edgeA;
            edgeA.setSub4(m_verticesA[hkCollideTriangleUtil::getNextModulo3(i)], m_verticesA[i]);
            hkVector4 edgeB;
            edgeB.setSub4(unkA0[hkCollideTriangleUtil::getNextModulo3(j)], unkA0[j]);
            hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
            hkCollideTriangleUtil::closestLineSegLineSeg(m_verticesA[i], edgeA, unkA0[j], edgeB, result);
            if (result.m_distanceSquared < best) {
                best = result.m_distanceSquared;
                bestA = i;
                bestB = j;
            }
        }
    }
    if (numA == 3) {
        m_dimA--;
        m_verticesA[hkCollideTriangleUtil::getPrevModulo3(bestA)] = m_verticesA[m_dimA];
    }
    if (numB == 3) {
        m_dimB--;
        int k = hkCollideTriangleUtil::getPrevModulo3(bestB);
        m_verticesB[k] = m_verticesB[m_dimB];
        unkA0[k] = unkA0[m_dimB];
    }
}

// fn_8031BDA0 (map name hkGskRecalcContactInternal): the contact (position on A's side and the normal with the
// distance in w) of the closest feature pair, keyed like reduceDimension by (dimA << 3) | dimB. A vertex pair takes
// the plane when the pair is nearly along it; edge pairs use the cross product of the edges unless they are nearly
// parallel; a triangle uses its own normal, turned to the plane's side. HYPOTHESIS: the parameter names.
// TODO: clean up: fn_ name; the triangle normal and sign flips are spelled out lane-wise for the match.
extern "C" void fn_8031BDA0(hkVector4* verticesA, hkVector4* verticesB, int dimA, int dimB,
                            const hkVector4& plane, hkVector4& position, hkVector4& normal) {
    // TODO: clean up: one declaration block for all cases (the image's stack slot order).
    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    hkVector4 d10;
    hkVector4 d17;
    hkVector4 d11;
    hkVector4 eB2;
    hkVector4 eB1;
    hkVector4 eB0;
    hkVector4 d25;
    hkVector4 eA2;
    hkVector4 eA1;
    hkVector4 eA0;
    hkVector4 d18;
    hkVector4 sum;
    hkVector4 sqB;
    hkVector4 sqA;
    hkVector4 dB;
    hkVector4 dA;
    switch ((dimA << 3) | dimB) {
    case 9: {
        normal.setSub4(verticesA[0], verticesB[0]);
        hkReal dot = plane.dot3(normal);
        hkReal len2 = normal.lengthSquared3();
        hkReal dist;
        if (1000.0f * dot < len2) {
            dist = normal.dot3(plane);
            normal = plane;
        } else {
            dist = normal.length3();
            normal.mul4(1.0f / dist);
        }
        normal.w = dist;
        position = verticesA[0];
        break;
    }
    case 10: {
        d10.setSub4(verticesA[0], verticesB[0]);
        normal = plane;
        normal.w = plane.dot3(d10);
        position = verticesA[0];
        break;
    }
    case 17: {
        d17.setSub4(verticesB[0], verticesA[0]);
        normal = plane;
        hkReal dist = plane.dot3(d17);
        position = verticesB[0];
        position.subMul4(dist, normal);
        normal.w = -dist;
        break;
    }
    case 11: {
        eB0.setSub4(verticesB[2], verticesB[1]);
        eB1.setSub4(verticesB[0], verticesB[2]);
        eB2.setSub4(verticesB[1], verticesB[0]);
        normal.setCross(eB0, eB1);
        hkReal len2 = normal.lengthSquared3();
        hkReal inv = 0.0f;
        if (len2 != 0.0f) {
            inv = hkVector4_sqrtInverse(len2);
        }
        if (((normal.dot3(plane) < 0.0f) ? 8 : 0) != 0) {
            normal.setNeg4(normal);
        }
        normal.mul4(inv);
        d11.setSub4(verticesB[0], verticesA[0]);
        hkReal dist = d11.dot3(normal);
        position = verticesB[0];
        position.subMul4(dist, normal);
        normal.w = -dist;
        break;
    }
    case 25: {
        eA0.setSub4(verticesA[2], verticesA[1]);
        eA1.setSub4(verticesA[0], verticesA[2]);
        eA2.setSub4(verticesA[1], verticesA[0]);
        normal.setCross(eA0, eA1);
        hkReal len2 = normal.lengthSquared3();
        hkReal inv = 0.0f;
        if (len2 != 0.0f) {
            inv = hkVector4_sqrtInverse(len2);
        }
        if (((normal.dot3(plane) < 0.0f) ? 8 : 0) != 0) {
            normal.setNeg4(normal);
        }
        normal.mul4(inv);
        d25.setSub4(verticesA[0], verticesB[0]);
        hkReal dist = d25.dot3(normal);
        position = verticesA[0];
        normal.w = dist;
        break;
    }
    case 18: {
        dA.setSub4(verticesA[1], verticesA[0]);
        dB.setSub4(verticesB[1], verticesB[0]);
        hkCollideTriangleUtil::closestLineSegLineSeg(verticesA[0], dA, verticesB[0], dB, result);
        normal.setCross(dA, dB);
        hkReal len2 = normal.lengthSquared3();
        sqA.setMul4(dA, dA);
        sqB.setMul4(dB, dB);
        sum.setAdd4(sqA, sqB);
        hkReal total = sum.x + sum.y + sum.z;
        if (0.001f * len2 > total * total) {
            if (((normal.dot3(plane) < 0.0f) ? 8 : 0) != 0) {
                normal.setNeg4(normal);
            }
            hkReal nLen2 = normal.lengthSquared3();
            hkReal nInv = 0.0f;
            if (nLen2 != 0.0f) {
                nInv = hkVector4_sqrtInverse(nLen2);
            }
            normal.mul4(nInv);
        } else {
            normal = plane;
        }
        d18.setSub4(verticesA[0], verticesB[0]);
        position = result.m_closestPointA;
        normal.w = d18.dot3(normal);
        break;
    }
    case 0:
    default:
        break;
    }
}

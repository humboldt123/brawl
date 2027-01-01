// Havok translation unit hkGskCache.o (main.dol 0x8031C8CC-0x8031FEFC).
// Functions in address order:
//   0x8031C8CC  1176  initTriangle
//   0x8031CD64   496  init
//   0x8031CF54   436  findBestProjection
//   0x8031D108   424  case0To1
//   0x8031D2B0   364  case1To2
//   0x8031D41C   676  case2To3
//   0x8031D6C0   112  case3To4
//   0x8031D730   460  getPointForSimplex
//   0x8031D8FC   176  addPointToSimplex
//   0x8031D9AC   556  tryToExpandPolytope
//   0x8031DBD8   776  convertResultToFeature
//   0x8031DEE0  2076  builtTetrahedron
//   0x8031E6FC   836  calculatePenetrationDepth
//   0x8031EA40    76  rand01
//   0x8031EA8C   156  randomVector
//   0x8031EB28   576  hkCalculatePenetrationDepth
//   0x8031ED68  1632  hkCalcMultiPenetrationDepth
//   0x8031F458   516  hkCvxCvxDistByHeuristicSamplingPerformSample
//   0x8031F65C  2208  hkCvxCvxDistByHeuristicSampling

// fn_8031D6C0: body from https://github.com/jj-link/brawl src/havok/fn_8031D6C0.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8031D6C0 {
struct Obj {
    char pad[0x40];
    float threshold;
    char pad2[0x24];
    void* c;
};
struct Matrix { float m[4][4]; } __attribute__((aligned(16)));
extern "C" void fn_8031CF54(Obj*, void*, void*, Matrix*, float*);
extern "C" void fn_8031D8FC(Obj*, const Matrix*);
// TODO: cleanup (shape from jj-link/brawl fn_8031D6C0)
extern "C" int fn_8031D6C0(Obj* self, void* arg) {
    Matrix matrix;
    float value;
    fn_8031CF54(self, arg, self->c, &matrix, &value);
    if (value < self->threshold) return 1;
    fn_8031D8FC(self, &matrix);
    return 0;
}
} // namespace jj_fn_8031D6C0

#include <havok/hkVector4.h>
#include <havok/hkVector4ByIndex.h>

// Penetration depth helpers (only the random number source is written so far).
struct hkConvexPenetrationUtil {
    // (never inlined: randomVector calls it out of line)
    static hkReal rand01(int* seed) __attribute__((never_inline));
};

// Linear congruential step; returns the new 31-bit seed scaled to [0, 1].
hkReal hkConvexPenetrationUtil::rand01(int* seed) {
    int next = (*seed * 1103515245 + 12345) & 0x7fffffff;
    *seed = next;
    return (hkReal)next / (hkReal)0x7fffffff;
}

// fn_8031EA8C: body from https://github.com/jj-link/brawl src/havok/fn_8031EA8C.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8031EA8C {

// TODO: cleanup (shape from jj-link/brawl fn_8031EA8C)
extern "C" void fn_8031EA8C(int arg0, float* arg1, float farg0, float farg1) {
    int sp8 = arg0;
    arg1[0] = (farg1 - farg0) * (farg0 + hkConvexPenetrationUtil::rand01(&sp8));
    arg1[1] = (farg1 - farg0) * (farg0 + hkConvexPenetrationUtil::rand01(&sp8));
    arg1[2] = (farg1 - farg0) * (farg0 + hkConvexPenetrationUtil::rand01(&sp8));
}
} // namespace jj_fn_8031EA8C

// fn_8031D8FC: body from https://github.com/jj-link/brawl src/havok/fn_8031D8FC.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8031D8FC {
struct Vec4 {
    float x, y, z, w;
};

struct Obj {
    char pad[0x60];
    Vec4* a;
    Vec4* b;
    Vec4* c;
    int* index;
};

struct Matrix {
    float m[3][4];
};

// TODO: cleanup (shape from jj-link/brawl fn_8031D8FC)
extern "C" void fn_8031D8FC(Obj* self, const Matrix* src) {
    Vec4* e = &self->c[*self->index];
    e->x = src->m[0][0];
    e->y = src->m[0][1];
    e->z = src->m[0][2];
    e->w = src->m[0][3];

    e = &self->a[*self->index];
    e->x = src->m[1][0];
    e->y = src->m[1][1];
    e->z = src->m[1][2];
    e->w = src->m[1][3];

    e = &self->b[*self->index];
    e->x = src->m[2][0];
    e->y = src->m[2][1];
    e->z = src->m[2][2];
    e->w = src->m[2][3];

    ++*self->index;
}
} // namespace jj_fn_8031D8FC

// fn_8031D2B0: body from https://github.com/jj-link/brawl src/havok/fn_8031D2B0.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8031D2B0 {
#pragma fp_contract on

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 row[4];
} __attribute__((aligned(16)));

struct Obj {
    char pad[0x68];
    Vec4* pos;
};

extern "C" void fn_8031D730(Obj* self, const Vec4* in, Matrix* out);
extern "C" void fn_8031D8FC(Obj* self, const Matrix* src);

// TODO: cleanup (shape from jj-link/brawl fn_8031D2B0)
extern "C" void fn_8031D2B0(Obj* self) {
    Matrix a;
    Matrix b;
    Vec4 d;
    Vec4 neg;
    Vec4 r;
    Vec4* m;
    float dp;
    float dq;

    m = self->pos;
    fn_8031D730(self, m, &a);
    d.x = a.row[0].x - self->pos->x;
    d.y = a.row[0].y - self->pos->y;
    d.z = a.row[0].z - self->pos->z;
    d.w = a.row[0].w - self->pos->w;
    dp = d.x * d.x + d.y * d.y + d.z * d.z;
    neg.x = -m->x;
    neg.y = -m->y;
    neg.z = -m->z;
    neg.w = -m->w;
    fn_8031D730(self, &neg, &b);
    r.x = b.row[0].x - self->pos->x;
    r.y = b.row[0].y - self->pos->y;
    r.z = b.row[0].z - self->pos->z;
    r.w = b.row[0].w - self->pos->w;
    dq = r.x * r.x + r.y * r.y + r.z * r.z;
    if (dp >= dq) {
        fn_8031D8FC(self, &a);
    } else {
        fn_8031D8FC(self, &b);
    }
}
} // namespace jj_fn_8031D2B0

// fn_8031D9AC: body from https://github.com/jj-link/brawl src/havok/fn_8031D9AC.cpp (namespaced; callee rebound to our C++ name).
#include <types.h>
#include <havok/hkRotation.h>
namespace jj_fn_8031D9AC {
#pragma fp_contract on
struct Vec4 { float x, y, z, w; };
struct Bounds { unsigned char pad[0x40]; float v[4]; };
struct Shape { unsigned char pad[0x14]; Vec4* first; unsigned char pad2[0x0C]; Vec4* second; unsigned char pad3[0x0C]; Vec4* third; };
struct Obj { unsigned char pad[0x0C]; int a; int b; };
extern "C" int fn_8031FEFC(void*, Shape*, Vec4*, int*, int*);
extern "C" int fn_803201D8(void*, int, int, Vec4*);
// TODO: cleanup (shape from jj-link/brawl fn_8031D9AC)
extern "C" int fn_8031D9AC(Bounds* bounds, Obj* object, Shape* shape, Vec4* point, int* result) {
 float transformed[4] __attribute__((aligned(16)));
 float d[3][4];
 int first;
 int second;
 Vec4* p0 = shape->first;
 d[0][0] = point->x - p0->x;
 d[0][1] = point->y - p0->y;
 d[0][2] = point->z - p0->z;
 d[0][3] = point->w - p0->w;
 Vec4* p1 = shape->second;
 d[1][0] = point->x - p1->x;
 d[1][1] = point->y - p1->y;
 d[1][2] = point->z - p1->z;
 d[1][3] = point->w - p1->w;
 Vec4* p2 = shape->third;
 d[2][0] = point->x - p2->x;
 d[2][1] = point->y - p2->y;
 d[2][2] = point->z - p2->z;
 d[2][3] = point->w - p2->w;
 ((hkVector4*)(transformed))->setRotatedInverseDir(*(const hkRotation*)(d[0]), *(const hkVector4*)(shape));
 if (((transformed[0] < bounds->v[0]) << 3 | (transformed[1] < bounds->v[1]) << 2 |
     (transformed[2] < bounds->v[2]) << 1 | (transformed[3] < bounds->v[3])) & 0xe) {
  *result = 0; return 1;
 }
 first = 0;
 if (fn_8031FEFC(object, shape, point, &first, &second)) { *result = 3; return 1; }
 if (0x37 - object->b + object->a < first) { *result = 2; return 1; }
 if (fn_803201D8(object, first, second, point)) { *result = 3; return 1; }
 return 0;
}
} // namespace jj_fn_8031D9AC

// fn_8031CD64: body from https://github.com/jj-link/brawl src/havok/fn_8031CD64.cpp (namespaced; callee rebound to our C++ name).
#include <types.h>
#include <havok/hkRotation.h>
#include <havok/hkTransform.h>
#include <havok/hkGskCache.h>
namespace jj_fn_8031CD64 {
struct V4 {
    float x;
    float y;
    float z;
    float w;
};

struct Out {
    short a;
    short b;
    unsigned short c;
    unsigned short d;
    unsigned char e;
    unsigned char f;
    unsigned char g;
    unsigned char h;
};

struct Iface {
    virtual void s0() = 0;
    virtual void s1() = 0;
    virtual void s2() = 0;
    virtual void s3() = 0;
    virtual void s4() = 0;
    virtual void s5() = 0;
    virtual void s6() = 0;
    virtual void s7() = 0;
    virtual void s8() = 0;
    virtual void s9() = 0;
    virtual void get2(V4* a, V4* b) = 0;
    virtual void s11() = 0;
    virtual void get1(V4* a) = 0;
    virtual int get0() = 0;
};

struct Frame {
    V4 v10;
    V4 v20;
    V4 v30;
    V4 v40;
    V4 v50;
    V4 v60;
    V4 v70;
} __attribute__((aligned(16)));


} // namespace jj_fn_8031CD64

// TODO: cleanup (shape from jj-link/brawl fn_8031CD64)
void hkGskCache::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb) {
    using namespace jj_fn_8031CD64;
    int arg3 = (int)&aTb;
    Iface* arg2 = (Iface*)shapeB;
    Iface* arg1 = (Iface*)shapeA;
    Out* arg0 = (Out*)this;
    Frame f;

    arg1->get1(&f.v70);
    arg2->get1(&f.v60);
    ((hkVector4*)(&f.v50))->setTransformedPos(*(const hkTransform*)(arg3), *(const hkVector4*)(&f.v60));

    f.v40.x = f.v50.x - f.v70.x;
    f.v40.y = f.v50.y - f.v70.y;
    f.v40.z = f.v50.z - f.v70.z;
    f.v40.w = f.v50.w - f.v70.w;

    arg1->get2(&f.v40, &f.v30);
    arg0->a = (short)*(int*)&f.v30.w;

    f.v40.x = f.v50.x - f.v30.x;
    f.v40.y = f.v50.y - f.v30.y;
    f.v40.z = f.v50.z - f.v30.z;
    f.v40.w = f.v50.w - f.v30.w;
    ((hkVector4*)(&f.v20))->setRotatedInverseDir(*(const hkRotation*)(arg3), *(const hkVector4*)(&f.v40));

    f.v20.x = -f.v20.x;
    f.v20.y = -f.v20.y;
    f.v20.z = -f.v20.z;
    f.v20.w = -f.v20.w;

    arg2->get2(&f.v20, &f.v10);
    arg0->b = (short)*(int*)&f.v10.w;
    arg0->c = 0xFFFF;
    arg0->d = 0xFFFF;
    arg0->e = 1;
    arg0->f = 1;
    arg0->g = (unsigned char)arg1->get0();
    arg0->h = (unsigned char)arg2->get0();
}

// TODO: clean up, give variables real names
namespace jj_8031F458 {
#pragma fp_contract on
extern "C" { extern const float lbl_805A4728; }
class Object_vptr_0 {
public:
virtual void slot0(); virtual void slot1(); virtual void slot2();
virtual void slot3(); virtual void slot4(); virtual void slot5();
virtual void slot6(); virtual void slot7(); virtual void slot8();
virtual void slot9(); virtual void slot10(float*, float*);
};
inline void set4(float* p,float x,float y,float z,float w) {p[0]=x;p[1]=y;p[2]=z;p[3]=w;}
struct Vec4 { float x,y,z,w; };
inline void prepare(const float* v,float* out,float* tmp) {
float x=v[0], y=v[1], z=v[2], w=v[3];
set4(out+8,x,y,z,w);
set4(tmp,-x,-y,-z,-w);
}
inline void rotateInverse(float* dst, const float* m, const float* v) {
float x=v[0], z=v[2], y=v[1];
float b0=x*m[0]+y*m[1]+z*m[2];
float b1=x*m[4]+y*m[5]+z*m[6];
float b2=x*m[8]+y*m[9]+z*m[10];
set4(dst,b0,b1,b2,lbl_805A4728);
}
inline void transformPoint(float* dst, const float* m, const float* v) {
float x=v[0], y=v[1], z=v[2];
float px=m[12]+(x*m[0]+y*m[4]+z*m[8]);
float py=m[13]+(x*m[1]+y*m[5]+z*m[9]);
float pz=m[14]+(x*m[2]+y*m[6]+z*m[10]);
set4(dst,px,py,pz,lbl_805A4728);
}
inline void subtract4(float* dst, const float* a, const float* b) {
float x=a[0]-b[0], y=a[1]-b[1], z=a[2]-b[2], w=a[3]-b[3];
set4(dst,x,y,z,w);
}
inline float dot3(const float* a, const float* b) {
return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
extern "C" void fn_8031F458(Object_vptr_0* a0,Object_vptr_0* a1,float* m, const Vec4 direction,float* out) {
const float* v=(const float*)&direction;
Vec4 neg __attribute__((aligned(16)));
Vec4 rotated __attribute__((aligned(16)));
Vec4 transformed __attribute__((aligned(16)));
Vec4 delta __attribute__((aligned(16)));
prepare(v,out,(float*)&neg);
a0->slot10((float*)&neg,out);
float* rotatedPtr=(float*)&rotated;
rotateInverse(rotatedPtr,m,v);
a1->slot10(rotatedPtr,out+4);
float d3, d2, d1, d0;
float mp3, mp2, mp1, mp0;
float pz=out[6], py=out[5], px=out[4];
mp0=m[12]+(px*m[0]+py*m[4]+pz*m[8]);
mp1=m[13]+(px*m[1]+py*m[5]+pz*m[9]);
mp2=m[14]+(px*m[2]+py*m[6]+pz*m[10]);
mp3=lbl_805A4728;
d0=out[0]-mp0;
d1=out[1]-mp1;
d2=out[2]-mp2;
d3=out[3]-mp3;
out[11]=d2*out[10]+(d0*out[8]+d1*out[9]);
transformed.x=mp0; transformed.y=mp1; transformed.z=mp2; transformed.w=mp3;
delta.x=d0; delta.y=d1; delta.z=d2; delta.w=d3;
}
}

// TODO: clean up, give variables real names
namespace jj_8031C8CC {
#pragma fp_contract on
extern "C" { extern const float lbl_805A46F0; }
struct V { float x,y,z,w; } __attribute__((aligned(16)));
struct M {
 V a,b,c,d;
 M() {}
 M(const M& o) { *this=o; }
 M& operator=(const M& o) {
 a.x=o.a.x; a.y=o.a.y; a.z=o.a.z; a.w=o.a.w;
 b.x=o.b.x; b.y=o.b.y; b.z=o.b.z; b.w=o.b.w;
 c.x=o.c.x; c.y=o.c.y; c.z=o.c.z; c.w=o.c.w;
 d.x=o.d.x; d.y=o.d.y; d.z=o.d.z; d.w=o.d.w;
 return *this;
 }
};
class Object_vptr_0 { public:
virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
virtual void slot8(); virtual void slot9(); virtual void slot10(V*, int*);
virtual void slot11(); virtual void slot12(V*); virtual int slot13();
};
struct Out { short a,b,c,d; unsigned char e,f,g,h; };
struct Points { char pad[16]; V v[3]; };
inline void copyMatrix(M* n,const M* mat) {
 V md,mc,mb,ma;
 ma.x=mat->a.x;
 ma.y=mat->a.y;
 ma.z=mat->a.z;
 ma.w=mat->a.w;
 mb.x=mat->b.x;
 mb.y=mat->b.y;
 mb.z=mat->b.z;
 mb.w=mat->b.w;
 mc.x=mat->c.x;
 mc.y=mat->c.y;
 mc.z=mat->c.z;
 mc.w=mat->c.w;
 md.x=mat->d.x;
 md.y=mat->d.y;
 md.z=mat->d.z;
 md.w=mat->d.w;
 n->a.x=ma.x;
 n->a.y=ma.y;
 n->a.z=ma.z;
 n->a.w=ma.w;
 n->b.x=mb.x;
 n->b.y=mb.y;
 n->b.z=mb.z;
 n->b.w=mb.w;
 n->c.x=mc.x;
 n->c.y=mc.y;
 n->c.z=mc.z;
 n->c.w=mc.w;
 n->d.x=md.x;
 n->d.y=md.y;
 n->d.z=md.z;
 n->d.w=md.w;
}
inline void cross(V& normal,const V& a,const V& b) {
 float x=a.y*b.z-a.z*b.y;
 float y=a.z*b.x-a.x*b.z;
 float z=a.x*b.y-a.y*b.x;
 normal.x=x; normal.y=y; normal.z=z; normal.w=lbl_805A46F0;
}
extern "C" void initTriangle__10hkGskCacheFPC13hkConvexShapePC13hkConvexShapeRC11hkTransform(Out* out, Object_vptr_0* obj, Points* pts, const M* mat) {
 V result[3];
 V a,b,normal,center,diff;
 float* dst;
 const V* input=pts->v;
 out->b=0; out->c=16; out->d=32;
 M n;
 copyMatrix(&n,mat);
 for(int i=0;i<3;i++) {
 int j=i*4;
 dst=(float*)result+j;
 const float* src=(const float*)input+j;
 float x=src[0],z=src[2],y=src[1];
 dst[0]=n.d.x+(x*n.a.x+y*n.b.x+z*n.c.x);
 dst[1]=n.d.y+(x*n.a.y+y*n.b.y+z*n.c.y);
 dst[2]=n.d.z+(x*n.a.z+y*n.b.z+z*n.c.z);
 dst[3]=lbl_805A46F0;
 }
 a.x=result[1].x-result[0].x; a.y=result[1].y-result[0].y;
 a.z=result[1].z-result[0].z; a.w=result[1].w-result[0].w;
 b.x=result[2].x-result[1].x; b.y=result[2].y-result[1].y;
 b.z=result[2].z-result[1].z; b.w=result[2].w-result[1].w;
 cross(normal,a,b);
 obj->slot12(&center);
 diff.x=center.x-result[0].x; diff.y=center.y-result[0].y;
 diff.z=center.z-result[0].z; diff.w=center.w-result[0].w;
 float dot=diff.x*normal.x+diff.y*normal.y+diff.z*normal.z;
 int sign=(dot<lbl_805A46F0)?8:0;
 if(sign) { normal.x=-normal.x; normal.y=-normal.y; normal.z=-normal.z; normal.w=-normal.w; }
 int local[4];
 obj->slot10(&normal,local);
 out->a=(short)local[3]; out->e=1; out->f=3;
 out->g=obj->slot13(); out->h=3;
}
}

#include <havok/hkTransform.h>
#include <havok/hkVector4.h>
// fn_8031D108 (map name case0To1): the first simplex point, searched against the current direction (or a fixed axis
// when the direction is shorter than the tolerance). A point within the tolerance of the origin ends the search with
// its distance.
namespace hkGskCache_case0To1 {
#pragma fp_contract on
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct Matrix {
    Vec4 row[4];
} __attribute__((aligned(16)));
struct Obj {
    char pad[0x30];
    Vec4 m_direction; // 0x30
    char pad40[0x10];
    float m_tolerance; // 0x50
    char pad54[0x68 - 0x54];
    Vec4* m_points; // 0x68
};
struct Out {
    Vec4 m_normal;     // 0x00
    Vec4 m_point;      // 0x10
    float m_distance;  // 0x20
    float m_weight;    // 0x24
};
// The reciprocal square root with the estimate held as a double (frsqrte and frsp in separate registers).
static inline float sqrtInverse(float x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(float*)&bits;
    }
    double e = __frsqrte(x);
    float r = (float)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}
extern "C" void fn_8031D730(Obj* self, const Vec4* in, Matrix* out);
extern "C" void fn_8031D8FC(Obj* self, const Matrix* src);

// BYTES: returns hkBool (the one-byte struct comes back in the high byte of r3: lis r3, 0x100).
// TODO: clean up: the raw layout structs above stand in for the penetration util's class.
extern "C" hkBool fn_8031D108(Obj* self, Out* out) {
    Vec4 dir;
    Matrix support;
    float lenSq = self->m_direction.x * self->m_direction.x + self->m_direction.y * self->m_direction.y +
                  self->m_direction.z * self->m_direction.z;
    dir.x = -self->m_direction.x;
    dir.y = -self->m_direction.y;
    dir.z = -self->m_direction.z;
    dir.w = -self->m_direction.w;
    if (lenSq <= self->m_tolerance) {
        dir = *(const Vec4*)&lbl_804864F0.m_col1;
    }
    fn_8031D730(self, &dir, &support);
    fn_8031D8FC(self, &support);
    Vec4* p = self->m_points;
    float distSq = p->x * p->x + p->y * p->y + p->z * p->z;
    if (distSq <= self->m_tolerance) {
        out->m_distance = 1.0f / sqrtInverse(distSq);
        out->m_normal = dir;
        out->m_point = support.row[1];
        out->m_weight = 0.5f;
        return true;
    }
    return false;
}
} // namespace hkGskCache_case0To1

#include <havok/hkConvexShape.h>

// fn_8031D730 (map name getPointForSimplex): the support point of the Minkowski difference A - B in direction dir
// (A's space): A's supporting vertex, B's for the opposite direction rotated into B's space, and their difference.
namespace hkGskCache_getPointForSimplex {
#pragma fp_contract on
struct Obj {
    hkTransform m_aTb;                // 0x00
    char pad40[0x54 - 0x40];
    const hkConvexShape* m_shapeA;    // 0x54
    const hkConvexShape* m_shapeB;    // 0x58
};
// The support point (A - B) and the two shape vertices.
struct SupportPoint {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
};

// TODO: clean up: raw layout struct for the penetration util's class.
extern "C" void fn_8031D730(Obj* self, const hkVector4& dir, SupportPoint& out) {
    self->m_shapeA->getSupportingVertex(dir, out.m_vertexA);
    hkVector4 negDir;
    negDir.setNeg4(dir);
    hkVector4 dirInB;
    const hkRotation& r = self->m_aTb.m_rotation;
    hkReal ny = negDir.y;
    hkReal nx = negDir.x;
    hkReal nz = negDir.z;
    dirInB.x = nx * r.m_col0.x + ny * r.m_col0.y + nz * r.m_col0.z;
    dirInB.y = nx * r.m_col1.x + ny * r.m_col1.y + nz * r.m_col1.z;
    dirInB.z = nx * r.m_col2.x + ny * r.m_col2.y + nz * r.m_col2.z;
    dirInB.w = 0.0f;
    self->m_shapeB->getSupportingVertex(dirInB, out.m_vertexB);
    hkVector4 vertexBInA;
    {
        const hkVector4& v = out.m_vertexB;
        const hkTransform& t = self->m_aTb;
        hkReal vy = v.y;
        hkReal vz = v.z;
        hkReal vx = v.x;
        vertexBInA.x = t.m_translation.x + (vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x);
        vertexBInA.y = t.m_translation.y + (vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y);
        vertexBInA.z = t.m_translation.z + (vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z);
        vertexBInA.w = 0.0f;
    }
    out.m_point.setSub4(out.m_vertexA, vertexBInA);
}
} // namespace hkGskCache_getPointForSimplex

// fn_8031CF54 (map name findBestProjection): the support points in direction dir and in the opposite direction;
// keeps the one that projects farther from the reference point along its direction, and that distance.
namespace hkGskCache_findBestProjection {
#pragma fp_contract on
// The support point of getPointForSimplex plus a word after it (copied with the point).
struct SupportPoint {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    int unk30;           // 0x30
};
extern "C" void fn_8031D730(void* self, const hkVector4& dir, SupportPoint& out);

// TODO: clean up: raw layout structs for the penetration util's class.
extern "C" void fn_8031CF54(void* self, const hkVector4& dir, const hkVector4& reference, SupportPoint& out,
                            float& distance) {
    hkVector4 negDir;
    negDir.setNeg4(dir);
    SupportPoint pointA;
    fn_8031D730(self, dir, pointA);
    fn_8031D730(self, negDir, out);
    hkVector4 dA;
    dA.setSub4(pointA.m_point, reference);
    float projA = dA.dot3(dir);
    hkVector4 dB;
    dB.setSub4(out.m_point, reference);
    float projB = dB.dot3(negDir);
    if (projA >= projB) {
        out = pointA;
        distance = projA;
    } else {
        distance = projB;
    }
}
} // namespace hkGskCache_findBestProjection

// fn_8031D41C (map name case2To3): with two simplex points, searches along the two directions perpendicular to their
// edge (one perpendicular built from the edge's two largest components, the second their cross product) and adds the
// support point that projects farther.
namespace hkGskCache_case2To3 {
#pragma fp_contract on
struct SupportPoint {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    int unk30;           // 0x30
};
struct Obj {
    char pad[0x68];
    hkVector4* m_points; // 0x68
};
// The reciprocal square root with the estimate held as a double (frsqrte and frsp in separate registers).
static inline float sqrtInverseD(float x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(float*)&bits;
    }
    double e = __frsqrte(x);
    float r = (float)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}
extern "C" void fn_8031CF54(void* self, const hkVector4& dir, const hkVector4& reference, SupportPoint& out,
                            float& distance);
extern "C" void fn_8031D8FC(Obj* self, const SupportPoint& point);

// A vector perpendicular to v, built from its two largest components. HYPOTHESIS: the names of this helper and the next.
static inline void setPerpendicular(const hkVector4& v, hkVector4& out) {
    int minIndex = 0;
    int a = 1;
    int b = 2;
    hkReal az, ay, minValue;
    minValue = (hkReal)fabs(v.x);
    ay = (hkReal)fabs(v.y);
    az = (hkReal)fabs(v.z);
    if (ay < minValue) {
        minValue = ay;
        a = 0;
        minIndex = 1;
    }
    if (az < minValue) {
        b = minIndex;
        minIndex = 2;
    }
    out(minIndex) = 0.0f;
    out(3) = 0.0f;
    out(a) = v(b);
    out(b) = -v(a);
}

// out = a x b; the lanes are computed first, then stored together.
static inline void crossInto(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    hkReal cx = a.y * b.z - a.z * b.y;
    hkReal cy = a.z * b.x - a.x * b.z;
    hkReal cz = a.x * b.y - a.y * b.x;
    out.set(cx, cy, cz, 0.0f);
}
// TODO: clean up: raw layout structs for the penetration util's class.
extern "C" void fn_8031D41C(Obj* self) {
    hkVector4 edge;
    edge.setSub4(self->m_points[0], self->m_points[1]);
    hkVector4 perp;
    setPerpendicular(edge, perp);
    hkVector4 cross;
    crossInto(cross, edge, perp);
    {
        hkReal lenSq = perp.lengthSquared3();
        hkReal inv = 0.0f;
        if (lenSq != inv) {
            inv = sqrtInverseD(lenSq);
        }
        perp.mul4(inv);
    }
    {
        hkReal lenSq = cross.lengthSquared3();
        hkReal inv = 0.0f;
        if (lenSq != inv) {
            inv = hkVector4_sqrtInverse(lenSq);
        }
        cross.mul4(inv);
    }
    SupportPoint pointA;
    float distA;
    fn_8031CF54(self, perp, *self->m_points, pointA, distA);
    SupportPoint pointB;
    float distB;
    fn_8031CF54(self, cross, *self->m_points, pointB, distB);
    if (distA > distB) {
        fn_8031D8FC(self, pointA);
    } else {
        fn_8031D8FC(self, pointB);
    }
}
} // namespace hkGskCache_case2To3

// fn_8031DBD8 (map name convertResultToFeature): walks from the polytope face nearest to the origin until the
// origin's projection lies inside the face (at most ten steps), then exports the face's three vertices as the
// simplex, the closest point on A (barycentric) and the negated face plane.
namespace hkGskCache_convertResultToFeature {
#pragma fp_contract on
struct Vertex {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
};
struct Edge {
    Vertex* m_vertex; // 0x00
    u8 unk4[0xC];
};
struct Face {
    hkVector4 m_normal; // 0x00
    hkReal m_distance;  // 0x10
    Edge m_edges[3];    // 0x14
};
struct Obj {
    char pad[0x60];
    hkVector4* m_verticesA; // 0x60
    hkVector4* m_verticesB; // 0x64
    hkVector4* m_points;    // 0x68
    int* m_numPoints;       // 0x6C
};
struct Out {
    hkVector4 m_normal;   // 0x00
    hkVector4 m_pointA;   // 0x10
    hkReal m_distance;    // 0x20
};
extern "C" void fn_803249DC(const hkVector4* p, const hkVector4* a, const hkVector4* b, const hkVector4* c,
                            hkVector4* out);
extern "C" Face* fn_80320C44(void* polytope, Face* face);

static inline void addTwo(hkVector4& out, hkReal a, const hkVector4& v0, hkReal b, const hkVector4& v1) {
    hkReal x = a * v0.x + b * v1.x;
    hkReal y = a * v0.y + b * v1.y;
    hkReal z = a * v0.z + b * v1.z;
    hkReal w = a * v0.w + b * v1.w;
    out.set(x, y, z, w);
}
static inline hkVector4 combine(hkReal a, const hkVector4& v0, hkReal b, const hkVector4& v1) {
    hkVector4 r;
    r.setMul4(a, v0);
    r.addMul4(b, v1);
    return r;
}
// out = s * a and out += s * a, lane by lane in a loop (the target keeps the unrolled loops' block boundaries).
// HYPOTHESIS: the names.
static inline void mulInto(hkVector4& out, hkReal s, const hkVector4& a) {
    for (int i = 0; i < 4; i++) {
        out(i) = s * a(i);
    }
}
static inline void addMulInto(hkVector4& out, hkReal s, const hkVector4& a) {
    for (int i = 0; i < 4; i++) {
        out(i) += s * a(i);
    }
}

// TODO: clean up: raw layout structs for the penetration util and its polytope.
extern "C" void fn_8031DBD8(Obj* self, void* polytope, Face* face, Out* out) {
    hkVector4 bary;
    for (int i = 0; i < 10; i++) {
        self->m_points[0] = face->m_edges[0].m_vertex->m_point;
        self->m_points[1] = face->m_edges[1].m_vertex->m_point;
        self->m_points[2] = face->m_edges[2].m_vertex->m_point;
        fn_803249DC(&hkVector4Zero, &self->m_points[0], &self->m_points[1], &self->m_points[2], &bary);
        if (!(bary.x < 0.0f || bary.y < 0.0f || bary.z < 0.0f)) {
            break;
        }
        face = fn_80320C44(polytope, face);
    }
    const Vertex* v = face->m_edges[0].m_vertex;
    self->m_verticesA[0] = v->m_vertexA;
    self->m_verticesB[0] = v->m_vertexB;
    v = face->m_edges[1].m_vertex;
    self->m_verticesA[1] = v->m_vertexA;
    self->m_verticesB[1] = v->m_vertexB;
    v = face->m_edges[2].m_vertex;
    self->m_verticesA[2] = v->m_vertexA;
    self->m_verticesB[2] = v->m_vertexB;
    *self->m_numPoints = 3;
    hkVector4 pointA;
    mulInto(pointA, bary.x, self->m_verticesA[0]);
    pointA.addMul4(bary.y, self->m_verticesA[1]);
    addMulInto(pointA, bary.z, self->m_verticesA[2]);
    out->m_pointA = pointA;
    out->m_distance = -face->m_distance;
    out->m_normal.setNeg4(face->m_normal);
}
} // namespace hkGskCache_convertResultToFeature

// fn_8031DEE0 (map name builtTetrahedron): grows the simplex the GSK handed over (by its point count) to a tetrahedron
// around the origin. A degenerate step drops the last point and runs the previous step again (once: a second failure
// gives result 3). Returns 1 when the search ends here (a result was written, or it failed), 0 with a tetrahedron.
namespace hkGskCache_builtTetrahedron {
#pragma fp_contract on
using hkGskCache_case2To3::setPerpendicular;
using hkGskCache_case2To3::crossInto;
struct Util {
    hkTransform m_aTb;      // 0x00
    hkVector4 m_epsilon;    // 0x40
    hkReal m_epsilonSq;     // 0x50
    u8 unk54[0x60 - 0x54];
    hkVector4* m_verticesA; // 0x60
    hkVector4* m_verticesB; // 0x64
    hkVector4* m_points;    // 0x68
    int* m_numPoints;       // 0x6C
};
struct Out {
    hkVector4 m_normal;  // 0x00
    hkVector4 m_pointA;  // 0x10
    hkReal m_distance;   // 0x20
    hkReal m_weight;     // 0x24
};
extern "C" hkBool fn_8031D108(Util* util, Out* out);
extern "C" void fn_8031D2B0(Util* util);
extern "C" void fn_8031D41C(Util* util);
extern "C" int fn_8031D6C0(Util* util, const hkVector4* dir);
extern "C" void fn_803249DC(const hkVector4* p, const hkVector4* a, const hkVector4* b, const hkVector4* c,
                            hkVector4* out);

// Reciprocal square root through a double estimate (the target keeps the frsqrte result in its own register).
static inline hkReal sqrtInverseD(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// A zero vector stays zero. HYPOTHESIS: the names of these helpers. The two calls use a different estimate form.
static inline void normalize(hkVector4& v, hkReal lenSq) {
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = sqrtInverseD(lenSq);
    }
    v.mul4(inv);
}
static inline void normalize2(hkVector4& v, hkReal lenSq) {
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = hkVector4_sqrtInverse(lenSq);
    }
    v.mul4(inv);
}

static inline hkReal absR(hkReal x) {
    return (hkReal)fabs(x);
}
static inline void absInto(hkVector4& out, const hkVector4& a) {
    out.x = absR(a.x);
    out.y = absR(a.y);
    out.z = absR(a.z);
    out.w = absR(a.w);
}

// out = bary.x * v0 + bary.y * v1 + bary.z * v2.
static inline void barycentric(hkVector4& out, const hkVector4& bary, const hkVector4& v0, const hkVector4& v1,
                               const hkVector4& v2) {
    out.setMul4(bary.x, v0);
    out.addMul4(bary.y, v1);
    out.addMul4(bary.z, v2);
}

// TODO: clean up: raw layout structs for the penetration util's class; callees keep their fn_ names.
extern "C" int fn_8031DEE0(Util* util, Out* out, int* result) {
    int lastCase = -1;
    hkVector4 cross;
    switch (*util->m_numPoints) {
    case 0:
    CASE_0:
        if (fn_8031D108(util, out)) {
            *result = 0;
            return 1;
        }
        lastCase = 0;
    case 1:
    CASE_1:
        if (util->m_points[0].lengthSquared3() <= util->m_epsilonSq) {
            if (lastCase < 0) {
                --*util->m_numPoints;
                goto CASE_0;
            }
            *result = 3;
            return 1;
        }
        lastCase = 1;
        fn_8031D2B0(util);
    case 2:
    CASE_2: {
        hkVector4 edge;
        edge.setSub4(util->m_points[0], util->m_points[1]);
        if (edge.lengthSquared3() <= util->m_epsilonSq) {
            if (lastCase < 1) {
                --*util->m_numPoints;
                goto CASE_1;
            }
            *result = 3;
            return 1;
        }
        lastCase = 2;
        fn_8031D41C(util);
    }
    case 3:
    CASE_3: {
        hkVector4 edge0;
        edge0.setSub4(util->m_points[0], util->m_points[1]);
        hkVector4 edge1;
        edge1.setSub4(util->m_points[1], util->m_points[2]);
        crossInto(cross, edge0, edge1);
        hkReal lenSq = cross.lengthSquared3();
        if (0.0f == lenSq) {
            if (lastCase < 2) {
                --*util->m_numPoints;
                goto CASE_2;
            }
            // The three points lie on a line through the origin.
            out->m_distance = 0.0f;
            hkVector4 edge;
            edge.setSub4(util->m_points[0], util->m_points[1]);
            setPerpendicular(edge, out->m_normal);
            normalize2(out->m_normal, out->m_normal.lengthSquared3());
            hkVector4 abs0;
            absInto(abs0, util->m_points[0]);
            hkVector4 abs1;
            absInto(abs1, util->m_points[1]);
            hkReal sum = abs0.x + abs0.y + abs0.z;
            hkReal t = sum / (sum + sum + 1.1920929e-07f);
            out->m_pointA.setInterpolate4(util->m_verticesA[0], util->m_verticesA[1], t);
            out->m_weight = 0.5f;
            *result = 0;
            return 1;
        }
        lastCase = 3;
        normalize(cross, lenSq);
        if (fn_8031D6C0(util, &cross) == 1) {
            out->m_distance = 0.0f;
            out->m_normal = cross;
            hkVector4 bary;
            fn_803249DC(&hkVector4Zero, &util->m_points[0], &util->m_points[1], &util->m_points[2], &bary);
            hkVector4 pointA;
            barycentric(pointA, bary, util->m_verticesA[0], util->m_verticesA[1], util->m_verticesA[2]);
            out->m_pointA = pointA;
            out->m_weight = 0.5f;
            *result = 0;
            return 1;
        }
    }
    case 4: {
        hkVector4 edge0;
        edge0.setSub4(util->m_points[0], util->m_points[1]);
        hkVector4 edge1;
        edge1.setSub4(util->m_points[1], util->m_points[2]);
        crossInto(cross, edge0, edge1);
        hkSimdReal lenSq = cross.lengthSquared3();
        hkVector4 edge2;
        edge2.setSub4(util->m_points[3], util->m_points[0]);
        hkSimdReal volume = edge2.dot3(cross);
        if (volume * volume <= util->m_epsilonSq * lenSq) {
            if (lastCase < 3) {
                --*util->m_numPoints;
                goto CASE_3;
            }
            *result = 3;
            return 1;
        }
        lastCase = 4; // BYTES: never read again, but it keeps the branch out of the switch
        break;
    }
    default:
        *result = 3;
        return 1;
    }
    *result = 0;
    return 0;
}
} // namespace hkGskCache_builtTetrahedron

#include <havok/hkMonitorStream.h>

// fn_8031EB28 (map name hkCalculatePenetrationDepth): runs the expanding polytope search of hkConvexPenetrationUtil
// on the simplex of a penetrating GSK; when that search fails (result 3) the heuristic sampling gives a single
// point instead.
namespace hkGskCache_hkCalculatePenetrationDepth {
#pragma fp_contract on
// The penetration util (stack object, 0x70 bytes). HYPOTHESIS: the names; the arrays are the simplex the GSK
// handed over (A's vertices, B's vertices, their differences) and its point count.
struct hkConvexPenetrationUtil {
    hkTransform m_aTb;                // 0x00
    hkVector4 m_epsilon;              // 0x40
    hkReal m_epsilonSq;               // 0x50
    const hkConvexShape* m_shapeA;    // 0x54
    const hkConvexShape* m_shapeB;    // 0x58
    int unk5C;                        // 0x5C
    hkVector4* m_verticesA;           // 0x60
    hkVector4* m_verticesB;           // 0x64
    hkVector4* m_points;              // 0x68
    int* m_numPoints;                 // 0x6C

    hkConvexPenetrationUtil(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                            hkReal epsilon, hkVector4* verticesA, hkVector4* verticesB, hkVector4* points,
                            int* numPoints)
        : m_aTb(aTb), m_shapeA(shapeA), m_shapeB(shapeB) {
        m_epsilon.x = epsilon;
        m_epsilon.y = epsilon;
        m_epsilon.z = epsilon;
        m_epsilon.w = epsilon;
        m_epsilonSq = epsilon * epsilon;
        m_verticesA = verticesA;
        m_verticesB = verticesB;
        unk5C = 0;
        m_points = points;
        m_numPoints = numPoints;
    }
};
extern "C" int fn_8031E6FC(hkConvexPenetrationUtil* util, void* out);
extern "C" void fn_8031F65C(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                            hkVector4* verticesA, hkVector4* verticesB, void* out);

// TODO: clean up: raw function names (fn_) and the util class layout; the timer brackets use the RELOAD spelling.
extern "C" int fn_8031EB28(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                           hkVector4* verticesA, hkVector4* verticesB, hkVector4* points, hkReal epsilon,
                           int* numPoints, void* out) {
    HK_MONITOR_TIMER_COMMAND_RELOAD("TtPenetration");
    hkSimdReal eps = epsilon;
    hkConvexPenetrationUtil util(shapeA, shapeB, aTb, eps, verticesA, verticesB, points, numPoints);
    int result = fn_8031E6FC(&util, out);
    if (result == 3) {
        fn_8031F65C(shapeA, shapeB, aTb, verticesA, verticesB, out);
        *numPoints = 1;
        result = 1;
    }
    HK_MONITOR_TIMER_COMMAND_RELOAD("Et");
    return result;
}
} // namespace hkGskCache_hkCalculatePenetrationDepth

// fn_8031E6FC (map name calculatePenetrationDepth): the expanding polytope search. Builds a tetrahedron from the
// simplex, then repeatedly adds the support point in the direction of the face nearest to the origin until the
// polytope cannot grow (result from tryToExpandPolytope) or is full (55 vertices, result 2), and exports the result.
// A degenerate start (result 3) is retried once with the simplex reduced to one point and then up to twenty times
// with B's position jittered by a random vector.
namespace hkGskCache_calculatePenetrationDepth {
#pragma fp_contract on
struct Vertex {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    int unk30;           // 0x30
};
struct Edge {
    Vertex* m_vertex; // 0x00
    u8 unk4[0xC];
};
struct Face {
    hkVector4 m_normal; // 0x00
    hkReal m_distance;  // 0x10
    Edge m_edges[3];    // 0x14
};
// The polytope on the stack (0x2F30 bytes). HYPOTHESIS: the names; 0x00-0x07, 0x14-0x1F and the block between the
// vertices and the faces are not read here.
struct Polytope {
    u8 unk0[0x8];
    int m_numVertices;      // 0x08
    int unkC;               // 0x0C
    int m_numFaces;         // 0x10
    u8 unk14[0x20 - 0x14];
    Vertex m_vertices[55];  // 0x20
    u8 unkDE0[0xF70 - 0xDE0];
    Face m_faces[100];      // 0xF70
};
struct Util {
    hkTransform m_aTb;      // 0x00
    u8 unk40[0x5C - 0x40];
    int m_numRetries;       // 0x5C
    hkVector4* m_verticesA; // 0x60
    hkVector4* m_verticesB; // 0x64
    hkVector4* m_points;    // 0x68
    int* m_numPoints;       // 0x6C
};
extern "C" int fn_8031DEE0(Util* util, void* out, int* result);
extern "C" void fn_80320840(Polytope* polytope);
extern "C" void fn_8031D730(Util* util, const hkVector4& dir, Vertex& out);
extern "C" int fn_8031D9AC(Util* util, Polytope* polytope, Face* face, Vertex* vertex, int* result);
extern "C" void fn_8031DBD8(Util* util, Polytope* polytope, Face* face, void* out);
extern "C" void fn_8031EA8C(int seed, hkVector4* out, float lo, float hi);

// The face nearest to the origin (HYPOTHESIS: the name; an inline of its own, the caller's code order shows it).
static inline Face* nearestFace(Polytope& p) {
    Face* face = &p.m_faces[0];
    Face* near = face;
    hkSimdReal minDistance = face->m_distance;
    for (int k = p.m_numFaces - 2; k >= 0; k--) {
        face++;
        hkReal distance = face->m_distance;
        if (distance < minDistance) {
            minDistance = distance;
            near = face;
        }
    }
    return near;
}

// TODO: clean up: raw layout structs for the util and its polytope; callees keep their fn_ names.
extern "C" int fn_8031E6FC(Util* util, void* out) {
    for (;;) {
        int result = 0;
        if (fn_8031DEE0(util, out, &result) == 1) {
            if (result != 3) {
                return result;
            }
        } else {
            Polytope polytope;
            {
                const hkVector4* verticesA;
                const hkVector4* verticesB;
                const hkVector4* points;
                points = util->m_points; // BYTES: assigned in reverse for the load order
                verticesB = util->m_verticesB;
                verticesA = util->m_verticesA;
                Vertex* v = polytope.m_vertices;
                polytope.m_numVertices = 4;
                for (int k = 0; k < 4; k++) {
                    v->m_vertexA = *verticesA;
                    v->m_vertexB = *verticesB;
                    v->m_point = *points;
                    v->unk30 = 0;
                    verticesA++;
                    verticesB++;
                    points++;
                    v++;
                }
            }
            fn_80320840(&polytope);
            polytope.unkC = 0;
            Face* best;
            do {
                best = nearestFace(polytope);
                Vertex* vertex = &polytope.m_vertices[polytope.m_numVertices++];
                vertex->unk30 = 0;
                fn_8031D730(util, best->m_normal, *vertex);
                if (fn_8031D9AC(util, &polytope, best, vertex, &result) == 1) {
                    goto DONE;
                }
            } while (hkBool(polytope.m_numVertices < 55));
            result = 2;
        DONE:
            if (result != 3) {
                fn_8031DBD8(util, &polytope, best, out);
                return result;
            }
        }
        if (result == 3) {
            if (++util->m_numRetries == 1) {
                *util->m_numPoints = 1;
                continue;
            }
            if (util->m_numRetries < 20) {
                *util->m_numPoints = 0;
                hkVector4 jitter;
                fn_8031EA8C(util->m_numRetries, &jitter, -0.0001f, 0.0001f);
                jitter.add4(util->m_aTb.m_translation);
                util->m_aTb.m_translation = jitter;
            } else {
                return result;
            }
        }
    }
}
} // namespace hkGskCache_calculatePenetrationDepth

#include <havok/hkUnionFind.h>
#include <havok/hkContactPoint.h>
// hkCalcMultiPenetrationDepth (map name): the expanding polytope search run for one shape A against up
// to two shapes B at once. Each B gets a job (penetration util + simplex + polytope); jobs whose GSK already
// separates them are dropped; the remaining polytopes are expanded in lock step along a shared direction
// (fn_80320E7C), and each job's contact point is written in world space.
namespace hkGskCache_calculatePenetrationDepths {
#pragma fp_contract on
using hkGskCache_hkCalculatePenetrationDepth::hkConvexPenetrationUtil;
struct Vertex {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    int unk30;           // 0x30
    u8 pad34[0xC];
};
struct Face {
    hkVector4 m_normal; // 0x00
};
// HYPOTHESIS: the names; only the fields read here are laid out.
struct Polytope {
    u8 unk0[0x8];
    int m_numVertices;     // 0x08
    int unkC;              // 0x0C
    u8 unk10[0x20 - 0x10];
    Vertex m_vertices[55]; // 0x20
};
// One job per shape B (0x3000 bytes).
struct Job {
    hkConvexPenetrationUtil m_util; // 0x00
    hkVector4 m_verticesA[4];       // 0x70
    hkVector4 m_verticesB[4];       // 0xB0
    hkVector4 m_points[4];          // 0xF0
    int m_numPoints;                // 0x130
    const hkConvexShape* m_shapeB;  // 0x134
    hkContactPoint* m_out;          // 0x138
    u8 pad13C[0x140 - 0x13C];
    Polytope m_polytope;            // 0x140
    u8 pad[0x2FF0 - 0x140 - sizeof(Polytope)];
    Face* m_best;                   // 0x2FF0
    u8 pad2FF4[0xC];
};
struct DepthOut {
    hkVector4 m_point;   // 0x00
    hkVector4 m_pointA;  // 0x10
    hkVector4 m_pointB;  // 0x20
};
extern "C" int fn_8031DEE0(hkConvexPenetrationUtil* util, void* out, int* result);
extern "C" void fn_80320840(Polytope* polytope);
extern "C" void fn_8031D730(hkConvexPenetrationUtil* util, const hkVector4& dir, Vertex& out);
extern "C" int fn_8031D9AC(hkConvexPenetrationUtil* util, Polytope* polytope, Face* face, Vertex* vertex,
                           int* result);
extern "C" void fn_8031DBD8(hkConvexPenetrationUtil* util, Polytope* polytope, Face* face, DepthOut* out);
extern "C" void fn_80320E7C(Polytope* a, Polytope* b, hkVector4* dir, Face** bestA, Face** bestB);

// The penetration util's constructor body, run on the job's storage (no placement-new null check).
static inline void initUtil(hkConvexPenetrationUtil& u, const hkConvexShape* shapeA, const hkConvexShape* shapeB,
                            const hkTransform& aTb, hkReal epsilon, hkVector4* verticesA, hkVector4* verticesB,
                            hkVector4* points, int* numPoints) {
    u.m_aTb = aTb;
    u.m_shapeA = shapeA;
    u.m_shapeB = shapeB;
    u.m_epsilon.x = epsilon;
    u.m_epsilon.y = epsilon;
    u.m_epsilon.z = epsilon;
    u.m_epsilon.w = epsilon;
    u.m_epsilonSq = epsilon * epsilon;
    u.m_verticesA = verticesA;
    u.m_verticesB = verticesB;
    u.unk5C = 0;
    u.m_points = points;
    u.m_numPoints = numPoints;
}

} // namespace hkGskCache_calculatePenetrationDepths
using namespace hkGskCache_calculatePenetrationDepths;

// TODO: clean up: raw layout structs for the jobs; callees keep their fn_ names.
int hkCalcMultiPenetrationDepth(const hkTransform& transform, const hkConvexShape* shapeA, const hkConvexShape** shapesB,
                                int numShapes, const hkTransform& aTb, hkContactPoint** outs) {
    hkLocalBuffer<Job> jobs(numShapes);
    int numJobs = 0;
    for (int i = 0; i < numShapes; i++) {
        Job* job = &jobs[numJobs];
        job->m_shapeB = shapesB[i];
        job->m_out = outs[i];
        job->m_numPoints = 0;
        initUtil(job->m_util, shapeA, shapesB[i], aTb, 0.0001f, job->m_verticesA, job->m_verticesB, job->m_points,
                 &job->m_numPoints);
        DepthOut scratch;
        int result;
        if (fn_8031DEE0(&job->m_util, &scratch, &result) == 1) {
            numShapes--;
        } else {
            job->m_polytope.m_numVertices = 4;
            const hkVector4* verticesA;
            const hkVector4* verticesB;
            const hkVector4* points;
            points = job->m_points;
            verticesB = job->m_verticesB;
            verticesA = job->m_verticesA;
            Vertex* v = job->m_polytope.m_vertices;
            numJobs++;
            for (int k = 0; k < 4; k++) {
                v->m_vertexA = *verticesA;
                v->m_vertexB = *verticesB;
                v->m_point = *points;
                v->unk30 = 0;
                verticesA++;
                verticesB++;
                points++;
                v++;
            }
            fn_80320840(&job->m_polytope);
            job->m_polytope.unkC = 0;
        }
    }
    if (numShapes > 2) {
        numShapes = 2;
    }
    if (numShapes < 2) {
        return 1;
    }
    int results[2];
    results[0] = 0;
    results[1] = 0;
    hkVector4 dir;
    int expanded;
    do {
        fn_80320E7C(&jobs[0].m_polytope, &jobs[1].m_polytope, &dir, &jobs[0].m_best, &jobs[1].m_best);
        expanded = 0;
        for (int k = 0; k < numShapes; k++) {
            Job* job = &jobs[k];
            // A job is skipped while its polytope has fewer than 55 vertices: the image tests it this way round (the
            // opposite of calculatePenetrationDepth's loop condition).
            bool skip = results[k] == 2 || hkBool(job->m_polytope.m_numVertices < 55);
            if (skip) {
                continue;
            }
            Vertex* vertex = &job->m_polytope.m_vertices[job->m_polytope.m_numVertices++];
            vertex->unk30 = 0;
            fn_8031D730(&job->m_util, job->m_best->m_normal, *vertex);
            if (fn_8031D9AC(&job->m_util, &job->m_polytope, job->m_best, vertex, &results[k]) == 1) {
                if (results[k] == 3) {
                    return 1;
                }
            } else {
                expanded = 1;
            }
        }
    } while (expanded);
    hkVector4 negDir;
    negDir.setNeg4(dir);
    hkSimdReal vx = negDir.x;
    hkSimdReal vy = negDir.y;
    hkSimdReal vz = negDir.z;
    hkReal radiusA = shapeA->m_radius;
    const hkReal& distance = -dir.w - radiusA;
    for (int k = 0; k < numShapes; k++) {
        Job* job = &jobs[k];
        DepthOut out;
        fn_8031DBD8(&job->m_util, &job->m_polytope, job->m_best, &out);
        const hkRotation& r = transform.getRotation();
        hkVector4& n = job->m_out->m_normal;
        n.x = vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x;
        n.y = vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y;
        n.z = vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z;
        n.w = 0.0f;
        hkVector4 position;
        position._setTransformedPos(transform, out.m_pointA);
        hkReal radiusB = job->m_shapeB->m_radius;
        job->m_out->m_position = position;
        job->m_out->m_normal.w = distance - radiusB;
    }
    return 0;
}

// fn_8031F65C (map name hkCvxCvxDistByHeuristicSampling): the penetration direction by sampling. Starts with the six
// axis directions, then tries four directions around the best one with a shrinking step.
namespace hkGskCache_hkCvxCvxDistByHeuristicSampling {
#pragma fp_contract on
struct Sample {
    hkVector4 m_pointA; // 0x00
    hkVector4 m_pointB; // 0x10
    hkVector4 m_plane;  // 0x20: the direction, the distance along it in w
};
struct Out {
    hkVector4 m_normal; // 0x00
    hkVector4 m_pointA; // 0x10
    hkReal m_distance;  // 0x20
    hkReal m_weight;    // 0x24
};
using hkGskCache_case2To3::setPerpendicular;
using hkGskCache_case2To3::crossInto;
extern "C" void fn_8031F458(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                            const hkVector4& dir, Sample& out);

// BYTES: the estimate is held as a double by an inline of its own.
static inline double estimateSqrtInverse(double x) {
    return __frsqrte(x);
}

// One Newton step on the estimate; infinity for zero or less.
static inline hkReal sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    hkReal r = (hkReal)estimateSqrtInverse(x);
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

static inline hkReal lengthInverse(const hkVector4& v) {
    hkReal zero = 0.0f;
    hkReal lenSq = v.lengthSquared3();
    if (lenSq != zero) {
        return sqrtInverse(lenSq);
    }
    return 0.0f;
}

// BYTES: the two differences read their lanes by index; the first direction is measured by the vector's own
// lengthInverse3, the perpendicular by the inline above. Callees keep their fn_ names.
extern "C" void fn_8031F65C(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                            hkVector4* verticesA, hkVector4* verticesB, Out* out) {
    Sample best;
    best.m_plane.w = -3.40282e+38f;
    {
        Sample sample;
        for (int i = 0; i < 3; i++) {
            hkVector4 dir = lbl_804864F0.getColumn(i);
            fn_8031F458(shapeA, shapeB, aTb, dir, sample);
            if (sample.m_plane.w > best.m_plane.w) {
                best = sample;
            }
            dir.setNeg4(dir);
            fn_8031F458(shapeA, shapeB, aTb, dir, sample);
            if (sample.m_plane.w > best.m_plane.w) {
                best = sample;
            }
        }
    }
    hkReal step = 1.0f;
    while (step > 0.001f) {
        Sample sample;
        step *= 0.99f;
        hkVector4 perp;
        setPerpendicular(best.m_plane, perp);
        perp.mul4(lengthInverse(perp));
        hkVector4 cross;
        cross.setCrossLanes(best.m_plane, perp);
        perp.mul4(step);
        cross.mul4(step);
        hkVector4 dir0;
        dir0.setAdd4(best.m_plane, perp);
        hkVector4 dir1;
        hkSetSub4ByIndex(dir1, best.m_plane, perp);
        hkVector4 dir2;
        dir2.setAdd4(best.m_plane, cross);
        hkVector4 dir3;
        hkSetSub4ByIndex(dir3, best.m_plane, cross);
        hkReal inv = dir0.lengthInverse3();
        dir0.mul4(inv);
        dir1.mul4(inv);
        dir2.mul4(inv);
        dir3.mul4(inv);
        fn_8031F458(shapeA, shapeB, aTb, dir0, sample);
        if (sample.m_plane.w > best.m_plane.w) {
            best = sample;
            continue;
        }
        fn_8031F458(shapeA, shapeB, aTb, dir1, sample);
        if (sample.m_plane.w > best.m_plane.w) {
            best = sample;
            continue;
        }
        fn_8031F458(shapeA, shapeB, aTb, dir2, sample);
        if (sample.m_plane.w > best.m_plane.w) {
            best = sample;
            continue;
        }
        fn_8031F458(shapeA, shapeB, aTb, dir3, sample);
        if (sample.m_plane.w > best.m_plane.w) {
            best = sample;
            continue;
        }
        step *= 0.5f;
    }
    *verticesA = best.m_pointA;
    *verticesB = best.m_pointB;
    out->m_distance = best.m_plane.w;
    out->m_normal = best.m_plane;
    out->m_pointA = best.m_pointA;
    out->m_weight = 0.5f;
}
} // namespace hkGskCache_hkCvxCvxDistByHeuristicSampling

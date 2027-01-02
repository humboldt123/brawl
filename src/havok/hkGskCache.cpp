#include <types.h>
#include <havok/hkVector4.h>
#include <havok/hkVector4ByIndex.h>
#include <havok/hkRotation.h>
#include <havok/hkTransform.h>
#include <havok/hkGskCache.h>

// TODO: clean up, give variables real names
namespace jj_8031C8CC {
#pragma fp_contract on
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
 normal.x=x; normal.y=y; normal.z=z; normal.w=0.0f;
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
 dst[3]=0.0f;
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
 int sign=(dot<0.0f)?8:0;
 if(sign) { normal.x=-normal.x; normal.y=-normal.y; normal.z=-normal.z; normal.w=-normal.w; }
 int local[4];
 obj->slot10(&normal,local);
 out->a=(short)local[3]; out->e=1; out->f=3;
 out->g=obj->slot13(); out->h=3;
}
}

// fn_8031CD64: body from https://github.com/jj-link/brawl src/havok/fn_8031CD64.cpp (namespaced; callee rebound to our C++ name).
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

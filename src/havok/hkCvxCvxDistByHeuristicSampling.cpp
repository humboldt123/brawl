#include <types.h>
#include <havok/hkVector4.h>
#include <havok/hkVector4ByIndex.h>
#include <havok/hkRotation.h>
#include <havok/hkTransform.h>
#include <havok/hkGskCache.h>
#include <havok/hkConvexShape.h>
#include <havok/hkPenetrationMath.h>

// TODO: clean up, give variables real names
namespace jj_8031F458 {
#pragma fp_contract on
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
set4(dst,b0,b1,b2,0.0f);
}
inline void transformPoint(float* dst, const float* m, const float* v) {
float x=v[0], y=v[1], z=v[2];
float px=m[12]+(x*m[0]+y*m[4]+z*m[8]);
float py=m[13]+(x*m[1]+y*m[5]+z*m[9]);
float pz=m[14]+(x*m[2]+y*m[6]+z*m[10]);
set4(dst,px,py,pz,0.0f);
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
mp3=0.0f;
d0=out[0]-mp0;
d1=out[1]-mp1;
d2=out[2]-mp2;
d3=out[3]-mp3;
out[11]=d2*out[10]+(d0*out[8]+d1*out[9]);
transformed.x=mp0; transformed.y=mp1; transformed.z=mp2; transformed.w=mp3;
delta.x=d0; delta.y=d1; delta.z=d2; delta.w=d3;
}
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

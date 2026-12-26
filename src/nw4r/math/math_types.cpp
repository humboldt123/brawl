// Adapted from the CC0 OGWS decompilation (kiwi515/ogws, 27fa94a).
// Native Brawl interfaces and emitted ranges are verified separately.
#include <nw4r/math.h>

#define FSEL_MAX(_fx, _fy)                                                     \
    fx = (_fx);                                                                \
    fy = (_fy);                                                                \
    dt = fx - fy;                                                              \
    ASM ( fsel work, dt, fx, fy )

#define FSEL_MIN(_fx, _fy)                                                     \
    fx = (_fx);                                                                \
    fy = (_fy);                                                                \
    dt = fy - fx;                                                              \
    ASM ( fsel work, dt, fx, fy )

namespace nw4r {
namespace math {

VEC2* VEC2Maximize(VEC2* pOut, const VEC2* pA, const VEC2* pB) {
    register f32 fx, fy;
    register f32 dt, work;

    FSEL_MAX(pA->x, pB->x);
    pOut->x = work;

    FSEL_MAX(pA->y, pB->y);
    pOut->y = work;

    return pOut;
}

VEC2* VEC2Minimize(VEC2* pOut, const VEC2* pA, const VEC2* pB) {
    register f32 fx, fy;
    register f32 dt, work;

    FSEL_MIN(pA->x, pB->x);
    pOut->x = work;

    FSEL_MIN(pA->y, pB->y);
    pOut->y = work;

    return pOut;
}

// Normalize both lanes with the same reciprocal-square-root estimate.
VEC2* VEC2Normalize(register VEC2* pOut, register const VEC2* pIn) {
    register f32 half = 0.5f, three = 3.0f;
    register f32 v, squared, sum, estimate, work;
    ASM (
        psq_l v, 0(pIn), 0, 0
        ps_mul squared, v, v
        ps_sum0 sum, squared, squared, squared
        frsqrte estimate, sum
        fmuls work, estimate, estimate
        fmuls half, estimate, half
        fnmsubs work, work, sum, three
        fmuls estimate, work, half
        ps_muls0 v, v, estimate
        psq_st v, 0(pOut), 0, 0
    )
    return pOut;
}

MTX33* MTX33Identity(register MTX33* pMtx) {
    register f32 c_00 = 0.0f, c_10 = 1.0f;
    register f32 c_11;

    ASM (
        ps_merge00 c_11, c_10, c_00

        psq_st c_00, MTX33._02(pMtx), 0, 0 // _02=0, _10=0
        psq_st c_00, MTX33._20(pMtx), 0, 0 // _20=0, _21=0
        psq_st c_11, MTX33._00(pMtx), 0, 0 // _00=1, _01=0
        psq_st c_11, MTX33._11(pMtx), 0, 0 // _11=1, _12=0

        stfs c_10,   MTX33._22(pMtx)       // _22=1
    )

    return pMtx;
}

MTX33* MTX34ToMTX33(register MTX33* pOut, register const MTX34* pIn) {
    register f32 row0a, row0b, row1a, row1b, row2a, row2b;

    ASM (
        psq_l row0a, MTX34._00(pIn), 0, 0
        psq_l row0b, MTX34._02(pIn), 0, 0
        psq_l row1a, MTX34._10(pIn), 0, 0
        psq_l row1b, MTX34._12(pIn), 0, 0
        psq_l row2a, MTX34._20(pIn), 0, 0
        psq_l row2b, MTX34._22(pIn), 0, 0

        psq_st row0a, MTX33._00(pOut), 0, 0
        psq_st row0b, MTX33._02(pOut), 1, 0
        psq_st row1a, MTX33._10(pOut), 0, 0
        psq_st row1b, MTX33._12(pOut), 1, 0
        psq_st row2a, MTX33._20(pOut), 0, 0
        psq_st row2b, MTX33._22(pOut), 1, 0
    )

    return pOut;
}


asm u32 MTX34InvTranspose(register MTX33* pOut, register const MTX34* pIn){
    // clang-format off
    nofralloc

    /**
     * Calculate determinant of 3x3 submatrix
     * [a b c X]
     * [d e f X]
     * [g h i X]
     */

    psq_l      f0, MTX34._00(pIn), 1, 0 // (a, 1.0)
    psq_l      f1, MTX34._01(pIn), 0, 0 // (b, c)
    psq_l      f2, MTX34._10(pIn), 1, 0 // (d, 1.0)
    ps_merge10 f6, f1, f0               // (c, a)
    psq_l      f3, MTX34._11(pIn), 0, 0 // (e, f)
    psq_l      f4, MTX34._20(pIn), 1, 0 // (g, 1.0)
    ps_merge10 f7, f3, f2               // (f, d)
    psq_l      f5, MTX34._21(pIn), 0, 0 // (h, i)

    ps_mul     f11, f3, f6      // (e*c,       f*a)
    ps_merge10 f8,  f5, f4      // (i,         g)
    ps_mul     f13, f5, f7      // (h*f,       i*d)
    ps_msub    f11, f1, f7, f11 // (b*f - e*c, c*d - f*a)
    ps_mul     f12, f1, f8      // (b*i,       c*g)

    ps_msub f13, f3, f8, f13 // (e*i - h*f, f*g - i*d)
    ps_msub f12, f5, f6, f12 // (h*c - b*i, i*a - c*g)

    // TODO(kiwi) Stop being lazy and finish documentation
    ps_mul  f10, f3, f4
    ps_mul  f9, f0, f5
    ps_mul  f8, f1, f2
    ps_msub f10, f2, f5, f10
    ps_msub f9, f1, f4, f9
    ps_msub f8, f0, f3, f8
    ps_mul  f7, f0, f13
    ps_sub  f1, f1, f1 // Set f1 to zero
    ps_madd f7, f2, f12, f7
    ps_madd f7, f4, f11, f7

    // Zero determinant = singular matrix, inverse does not exist
    ps_cmpo0 cr0, f7, f1
    bne inverse_exists

    li r3, FALSE
    blr

inverse_exists:
    fres     f0, f7
    ps_add   f6, f0, f0
    ps_mul   f5, f0, f0
    ps_nmsub f0, f7, f5, f6
    ps_add   f6, f0, f0
    ps_mul   f5, f0, f0
    ps_nmsub f0, f7, f5, f6
    ps_muls0 f13, f13, f0
    ps_muls0 f12, f12, f0
    psq_st   f13, MTX33._00(pOut), 0, 0
    ps_muls0 f11, f11, f0
    psq_st   f12, MTX33._10(pOut), 0, 0
    ps_muls0 f10, f10, f0
    psq_st   f11, MTX33._20(pOut), 0, 0
    ps_muls0 f9, f9, f0
    psq_st   f10, MTX33._02(pOut), 1, 0
    ps_muls0 f8, f8, f0
    psq_st   f9, MTX33._12(pOut),  1, 0
    psq_st   f8, MTX33._22(pOut),  1, 0

    // Inverse matrix exists
    li r3, TRUE
    blr
    // clang-format on
}

MTX34* MTX34Zero(register MTX34* pMtx) {
    register f32 c_zero = 0.0f;

    ASM (
        psq_st c_zero, MTX34._00(pMtx), 0, 0
        psq_st c_zero, MTX34._02(pMtx), 0, 0
        psq_st c_zero, MTX34._10(pMtx), 0, 0
        psq_st c_zero, MTX34._12(pMtx), 0, 0
        psq_st c_zero, MTX34._20(pMtx), 0, 0
        psq_st c_zero, MTX34._22(pMtx), 0, 0
    )

    return pMtx;
}

MTX34* MTX34Scale(register MTX34* pOut, register const MTX34* pIn,
                  register const VEC3* pScale) {
    register f32 xy, z;
    register f32 row0a, row0b;
    register f32 row1a, row1b;
    register f32 row2a, row2b;

    ASM (
        psq_l xy, VEC3.x(pScale), 0, 0 // (XXXX, YYYY)
        psq_l z,  VEC3.z(pScale), 1, 0 // (ZZZZ, 1111)

        psq_l row0a, MTX34._00(pIn), 0, 0
        psq_l row0b, MTX34._02(pIn), 0, 0
        psq_l row1a, MTX34._10(pIn), 0, 0
        psq_l row1b, MTX34._12(pIn), 0, 0
        psq_l row2a, MTX34._20(pIn), 0, 0
        psq_l row2b, MTX34._22(pIn), 0, 0

        ps_mul row0a, row0a, xy
        ps_mul row0b, row0b, z
        ps_mul row1a, row1a, xy
        ps_mul row1b, row1b, z
        ps_mul row2a, row2a, xy
        ps_mul row2b, row2b, z

        psq_st row0a, MTX34._00(pOut), 0, 0
        psq_st row0b, MTX34._02(pOut), 0, 0
        psq_st row1a, MTX34._10(pOut), 0, 0
        psq_st row1b, MTX34._12(pOut), 0, 0
        psq_st row2a, MTX34._20(pOut), 0, 0
        psq_st row2b, MTX34._22(pOut), 0, 0
    )

    return pOut;
}

MTX34* MTX34Trans(register MTX34* pOut, register const MTX34* pIn,
                  register const VEC3* pTrans) {
    register f32 xy, z;
    register f32 row0a, row0b;
    register f32 row1a, row1b;
    register f32 row2a, row2b;
    register f32 work0, work1, work2;

    ASM (
        psq_l xy, VEC3.x(pTrans), 0, 0 // (XXXX, YYYY)
        psq_l z,  VEC3.z(pTrans), 1, 0 // (ZZZZ, 1111)

        /**
         * Copy inner 3x3 matrix
         */

        psq_l row0a, MTX34._00(pIn), 0, 0
        psq_l row0b, MTX34._02(pIn), 0, 0
        psq_l row1a, MTX34._10(pIn), 0, 0
        psq_l row1b, MTX34._12(pIn), 0, 0
        psq_l row2a, MTX34._20(pIn), 0, 0
        psq_l row2b, MTX34._22(pIn), 0, 0

        psq_st row0a, MTX34._00(pOut), 0, 0
        psq_st row0b, MTX34._02(pOut), 0, 0
        psq_st row1a, MTX34._10(pOut), 0, 0
        psq_st row1b, MTX34._12(pOut), 0, 0
        psq_st row2a, MTX34._20(pOut), 0, 0
        psq_st row2b, MTX34._22(pOut), 0, 0

        /**
         * Perform translation
         */

        ps_mul  work0, row0a, xy            // (_00*x, _01*y)
        ps_madd work1, row0b, z, work0      // (_02*z + _00*x, _03 + _01*y)
        ps_sum0 work2, work1, work2, work1
        psq_st  work2, MTX34._03(pOut), 1, 0

        ps_mul  work0, row1a, xy            // (_10*x, _11*y)
        ps_madd work1, row1b, z, work0      // (_12*z + _10*x, _13 + _11*y)
        ps_sum0 work2, work1, work2, work1
        psq_st  work2, MTX34._13(pOut), 1, 0

        ps_mul  work0, row2a, xy            // (_20*x, _21*y)
        ps_madd work1, row2b, z, work0      // (_22*z + _20*x, _23 + _21*y)
        ps_sum0 work2, work1, work2, work1
        psq_st  work2, MTX34._23(pOut), 1, 0
    )

    return pOut;
}

MTX34* MTX34RotAxisFIdx(MTX34* pMtx, const VEC3* pAxis, f32 fidx) {
    PSMTXRotAxisRad(*pMtx, *pAxis, NW4R_MATH_FIDX_TO_RAD(fidx));
    return pMtx;
}

// Shared with the scalar functions in math_triangular.cpp: sine, cosine and their slopes for each of 256 steps.
struct SinCosSample {
    f32 sin_val;   // at 0x0
    f32 cos_val;   // at 0x4
    f32 sin_delta; // at 0x8
    f32 cos_delta; // at 0xC
};
extern const SinCosSample sSinCosTbl[];

static const f32 scWrap[2] = {65536.0f, 65536.0f};

// Z * Y * X rotation. The three angles are looked up together in paired lanes, like SinCosFIdx does for one:
// wrap |angle| to 65536, split it into a table index and a fraction (through the integer quantizer), interpolate,
// and negate the sine of a negative angle.
MTX34* MTX34RotXYZFIdx(register MTX34* pMtx, register f32 fx, register f32 fy, register f32 fz) {
    f32 quantized[2];
    register f32* pQuantized = quantized;
    register const SinCosSample* table = sSinCosTbl;
    register const f32* pWrap = scWrap;
    register const SinCosSample* sample;
    register const SinCosSample* sampleY;
    register u32 index;
    // The first three hold the wrap value, its negative and zero until the results replace them.
    register f32 scX, scY, scZ;
    register f32 absXY, absZ, xy, frac, slope, negated;

    // BYTES: volatile, so that the block keeps its instruction order as in the original.
    ASM_VOLATILE (
        psq_lx     scX, 0, pWrap, 0, 0
        ps_merge00 xy, fx, fy
        ps_merge00 scX, scX, scX
        ps_abs     absXY, xy
        ps_neg     scY, scX
        ps_sub     scZ, scX, scX
        ps_cmpu0   cr0, absXY, scX
        ble        wrapped_x
    wrap_x:
        ps_sum0    absXY, absXY, absXY, scY
        ps_cmpu0   cr0, absXY, scX
        bgt        wrap_x
    wrapped_x:
        ps_cmpu1   cr0, absXY, scX
        ble        wrapped_y
        ps_merge10 absXY, absXY, absXY
    wrap_y:
        ps_sum0    absXY, absXY, absXY, scY
        ps_cmpu0   cr0, absXY, scX
        bgt        wrap_y
        ps_merge10 absXY, absXY, absXY
    wrapped_y:
        psq_st     absXY, 0(pQuantized), 0, 3
        psq_l      frac, 0(pQuantized), 0, 3
        fabs       absZ, fz
        lwz        index, 0(pQuantized)
        fcmpu      cr0, absZ, scX
        ble        wrapped_z
    wrap_z:
        fsubs      absZ, absZ, scX
        fcmpu      cr0, absZ, scX
        bgt        wrap_z
    wrapped_z:
        psq_st     absZ, 0(pQuantized), 1, 3
        rlwinm     sample, index, 20, 20, 27
        add        sample, table, sample
        ps_sub     frac, absXY, frac
        psq_l      absXY, 0(sample), 0, 0
        rlwinm     sampleY, index, 4, 20, 27
        psq_l      slope, 8(sample), 0, 0
        ps_cmpu0   cr0, xy, scZ
        add        sampleY, table, sampleY
        ps_madds0  scX, slope, frac, absXY
        psq_l      absXY, 0(sampleY), 0, 0
        psq_l      slope, 8(sampleY), 0, 0
        lhz        index, 0(pQuantized)
        bge        positive_x
        ps_neg     negated, scX
        ps_merge01 scX, negated, scX
    positive_x:
        ps_madds1  scY, slope, frac, absXY
        psq_l      frac, 0(pQuantized), 1, 3
        rlwinm     index, index, 4, 20, 27
        ps_cmpu1   cr0, xy, scZ
        add        sample, table, index
        fsubs      frac, absZ, frac
        psq_l      absXY, 0(sample), 0, 0
        psq_l      slope, 8(sample), 0, 0
        bge        positive_y
        ps_neg     negated, scY
        ps_merge01 scY, negated, scY
    positive_y:
        fcmpu      cr0, fz, scZ
        ps_madds0  scZ, slope, frac, absXY
        bge        positive_z
        ps_neg     negated, scZ
        ps_merge01 scZ, negated, scZ
    positive_z:
        // scX, scY, scZ: (sine, cosine) of each angle
        ps_neg     fz, scX
        ps_muls1   absZ, scZ, scY
        ps_sub     frac, scX, scX
        ps_merge10 fz, fz, scX
        ps_merge10 xy, absZ, absZ
        ps_muls0   absXY, scX, scZ
        psq_st     frac, MTX34._23(pMtx), 1, 0
        ps_muls0   slope, fz, scZ
        psq_st     xy, MTX34._00(pMtx), 1, 0
        ps_muls1   xy, scX, scZ
        ps_muls1   scZ, fz, scZ
        ps_madds0  xy, xy, scY, slope
        ps_neg     scZ, scZ
        psq_st     xy, MTX34._01(pMtx), 0, 0
        ps_merge00 xy, frac, absZ
        psq_st     xy, MTX34._03(pMtx), 0, 0
        ps_madds0  xy, absXY, scY, scZ
        psq_st     xy, MTX34._11(pMtx), 0, 0
        ps_neg     xy, scY
        ps_merge00 xy, frac, xy
        psq_st     xy, MTX34._13(pMtx), 0, 0
        ps_muls1   xy, scX, scY
        psq_st     xy, MTX34._21(pMtx), 0, 0
    )
    return pMtx;
}

// Copy the linear 3x3 portion; the caller retains the translation column.
MTX34* MTX33ToMTX34(register MTX34* pOut, register const MTX33* pIn) {
    register f32 row0, row1, row2, z0, z1, z2;
    ASM (
        psq_l row0, MTX33._00(pIn), 0, 0
        psq_l row1, MTX33._10(pIn), 0, 0
        psq_l row2, MTX33._20(pIn), 0, 0
        lfs z0, MTX33._02(pIn)
        lfs z1, MTX33._12(pIn)
        lfs z2, MTX33._22(pIn)
        psq_st row0, MTX34._00(pOut), 0, 0
        psq_st row1, MTX34._10(pOut), 0, 0
        psq_st row2, MTX34._20(pOut), 0, 0
        stfs z0, MTX34._02(pOut)
        stfs z1, MTX34._12(pOut)
        stfs z2, MTX34._22(pOut)
    )
    return pOut;
}

VEC3* VEC3TransformNormal(VEC3* pOut, const MTX34* pMtx, const VEC3* pVec) {
    VEC3 tmp;
    tmp.x = pMtx->_00 * pVec->x + pMtx->_01 * pVec->y + pMtx->_02 * pVec->z;
    tmp.y = pMtx->_10 * pVec->x + pMtx->_11 * pVec->y + pMtx->_12 * pVec->z;
    tmp.z = pMtx->_20 * pVec->x + pMtx->_21 * pVec->y + pMtx->_22 * pVec->z;

    pOut->x = tmp.x;
    pOut->y = tmp.y;
    pOut->z = tmp.z;

    return pOut;
}

MTX44* MTX44Identity(register MTX44* pMtx) {
    register f32 c_zero = 0.0f, c_one = 1.0f;
    register f32 c_01, c_10;

    ASM (
        ps_merge01 c_01, c_zero, c_one
        ps_merge10 c_10, c_one, c_zero

        psq_st c_zero, MTX44._02(pMtx), 0, 0  // _02=0, _03=0
        psq_st c_zero, MTX44._12(pMtx), 0, 0  // _12=0, _13=0
        psq_st c_zero, MTX44._20(pMtx), 0, 0  // _20=0, _21=0
        psq_st c_01,   MTX44._10(pMtx), 0, 0  // _10=0, _11=1
        psq_st c_10,   MTX44._00(pMtx), 0, 0  // _00=1, _01=0
        psq_st c_10,   MTX44._22(pMtx), 0, 0  // _22=1, _23=0
        psq_st c_zero, MTX44._30(pMtx), 0, 0  // _30=0, _31=0
        psq_st c_01,   MTX44._32(pMtx), 0, 0  // _32=0, _33=1
    )

    return pMtx;
}

MTX44* MTX44Copy(register MTX44* pDst, register const MTX44* pSrc) {
    register f32 row0a, row0b;
    register f32 row1a, row1b;
    register f32 row2a, row2b;
    register f32 row3a, row3b;

    ASM (
        psq_l row0a, MTX44._00(pSrc), 0, 0
        psq_l row0b, MTX44._02(pSrc), 0, 0
        psq_l row1a, MTX44._10(pSrc), 0, 0
        psq_l row1b, MTX44._12(pSrc), 0, 0
        psq_l row2a, MTX44._20(pSrc), 0, 0
        psq_l row2b, MTX44._22(pSrc), 0, 0
        psq_l row3a, MTX44._30(pSrc), 0, 0
        psq_l row3b, MTX44._32(pSrc), 0, 0

        psq_st row0a, MTX44._00(pDst), 0, 0
        psq_st row0b, MTX44._02(pDst), 0, 0
        psq_st row1a, MTX44._10(pDst), 0, 0
        psq_st row1b, MTX44._12(pDst), 0, 0
        psq_st row2a, MTX44._20(pDst), 0, 0
        psq_st row2b, MTX44._22(pDst), 0, 0
        psq_st row3a, MTX44._30(pDst), 0, 0
        psq_st row3b, MTX44._32(pDst), 0, 0
    )

    return pDst;
}

// This native overload reads a fourth matrix row and divides by homogeneous W.
// The historical map label calling it an MTX34 transform is inconsistent with those accesses.
VEC3* VEC3TransformCoord(VEC3* pOut, const MTX44* pMtx, const VEC3* pVec) {
    f32 invW;
    VEC3 transformed;

    invW = pVec->x * pMtx->_30 + pVec->y * pMtx->_31 + pVec->z * pMtx->_32 + pMtx->_33;
    invW = 1.0f / invW;
    transformed.x = pVec->x * pMtx->_00 + pVec->y * pMtx->_01 + pVec->z * pMtx->_02 + pMtx->_03;
    transformed.y = pVec->x * pMtx->_10 + pVec->y * pMtx->_11 + pVec->z * pMtx->_12 + pMtx->_13;
    transformed.z = pVec->x * pMtx->_20 + pVec->y * pMtx->_21 + pVec->z * pMtx->_22 + pMtx->_23;
    pOut->x = invW * transformed.x;
    pOut->y = invW * transformed.y;
    pOut->z = invW * transformed.z;
    return pOut;
}

} // namespace math
} // namespace nw4r

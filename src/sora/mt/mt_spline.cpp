#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SCALE_Z_FIRST
#include <mt/mt_spline.h>
#include <mt/mt_vector.h>
#include <types.h>

// HYPOTHESIS: names; only this function uses a four-component vector and a 4x4 matrix.
struct mtSplineVec4 {
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct mtSplineMatrix {
    float m_rows[4][4];
};

// The cubic Bezier basis: row i holds the factors of the power 3 - i of t for the four control points.
mtSplineMatrix g_mtBezierBasis __attribute__((aligned(8))) = {{
    { -1.0f, 3.0f, -3.0f, 1.0f },
    { 3.0f, -6.0f, 3.0f, 0.0f },
    { -3.0f, 3.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
}};

// out = v * m (a row vector times the matrix). The original is hand-scheduled paired-single code, which MWCC only makes
// from asm.
static inline void mtSplineMul(register mtSplineVec4* out, register const mtSplineVec4* v, register const mtSplineMatrix* m) {
    register f32 evenXY, evenZW, vXY, outXY, outZW, oddXY, oddZW, vZW;
    // clang-format off
    asm {
        psq_l     evenXY, 0x00(m), 0, 0
        psq_l     evenZW, 0x08(m), 0, 0
        psq_l     vXY, mtSplineVec4.m_x(v), 0, 0
        ps_muls0  outXY, evenXY, vXY
        ps_muls0  outZW, evenZW, vXY
        psq_l     oddXY, 0x10(m), 0, 0
        psq_l     oddZW, 0x18(m), 0, 0
        ps_madds1 outXY, oddXY, vXY, outXY
        ps_madds1 outZW, oddZW, vXY, outZW
        psq_l     evenXY, 0x20(m), 0, 0
        psq_l     evenZW, 0x28(m), 0, 0
        psq_l     vZW, mtSplineVec4.m_z(v), 0, 0
        ps_madds0 outXY, evenXY, vZW, outXY
        ps_madds0 outZW, evenZW, vZW, outZW
        psq_l     oddXY, 0x30(m), 0, 0
        psq_l     oddZW, 0x38(m), 0, 0
        ps_madds1 outXY, oddXY, vZW, outXY
        ps_madds1 outZW, oddZW, vZW, outZW
        psq_st    outXY, mtSplineVec4.m_x(out), 0, 0
        psq_st    outZW, mtSplineVec4.m_z(out), 0, 0
    }
    // clang-format on
}

void mtBezierCurve(float t, Vec3f points[4], Vec3f* outPoint) {
    mtSplineVec4 powers;
    mtSplineVec4 weights;
    powers.m_x = t * (t * t);
    powers.m_y = t * t;
    powers.m_z = t;
    powers.m_w = 1.0f;
    mtSplineMul(&weights, &powers, &g_mtBezierBasis);
    *outPoint = points[0] * weights.m_x + points[1] * weights.m_y + points[2] * weights.m_z + points[3] * weights.m_w;
}

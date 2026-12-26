#include <types.h>
// Havok translation unit hkPoweredChainSolverUtil.o (main.dol 0x80290594-0x80293CBC).
// Not yet decompiled. Functions in address order:
//   0x80290594  1016  hkPoweredChainBuildJacobian
//   0x8029098C   308  hkPoweredChain_BuildConstraintMatrixAndLuDecomposition
//   0x80290AC0     4  __ct
//   0x80290AC4   288  setZero
//   0x80290BE4  1676  hkPoweredChain_ComputeConstraintMatrix_DiagonalAtRow
//   0x80291270    20  __cl
//   0x80291284   824  hkPoweredChain_ComputeConstraintMatrix_NextOffDiagonalAtR
//   0x802915BC     8  __ct
//   0x802915C4   888  hkPoweredChain_UpdateLuDecomposition
//   0x8029193C   820  __as
//   0x80291C70   360  hkPoweredChain_ComputeConstraintMatrixLuDecomposition_For
//   0x80291DD8    16  max2<f>
//   0x80291DE8   820  __ct
//   0x8029211C   148  hkPoweredChain_DisableMotorInMatrixRow_ThisConstraint
//   0x802921B0   172  hkPoweredChain_DisableMotorInMatrixRow_NextConstraint
//   0x8029225C  2248  hkPoweredChain_CalculateVelocities
//   0x80292B24    84  hkPoweredChain_OverwriteVelocityWithExplicitImpulse
//   0x80292B78   964  hkPoweredChain_RestoreVelocityValue
//   0x80292F3C   332  hkPoweredChain_SolveConstraintMatrix_ComputeVectorG
//   0x80293088   636  hkPoweredChain_ScanAndDisableMotors
//   0x80293304  2488  hkPoweredChain_ScanAndEnableMotors

// Function bodies below are taken from https://github.com/jj-link/brawl.

namespace hkMath {
// Map name max2<f> (its out-of-line copy is the symbol max2f below).
template <class T>
inline T max2(T a, T b) {
    return a > b ? a : b;
}
float max2f(float a, float b) {
    if (a > b) {
        return a;
    }
    return b;
}
}

// Shape from https://github.com/jj-link/brawl src/havok/fn_80292B24.cpp.
// hkPoweredChain_OverwriteVelocityWithExplicitImpulse
struct hkPoweredChainMotorEntry_80292B24 {
    float x, a, b, c, d, e;
};
struct hkPoweredChainMotorInput_80292B24 {
    unsigned char flags;
    unsigned char pad[3];
    hkPoweredChainMotorEntry_80292B24 entries[3];
};
struct hkPoweredChainMotorOutput_80292B24 {
    unsigned char pad[16];
    float values[4];
};
// TODO: cleanup (shape from jj-link/brawl fn_80292B24)
extern "C" void fn_80292B24(int index, int channel, hkPoweredChainMotorInput_80292B24* input,
                            hkPoweredChainMotorOutput_80292B24* output) {
    float value;
    hkPoweredChainMotorInput_80292B24* in = &input[index];
    hkPoweredChainMotorOutput_80292B24* out = &output[index];
    if ((((int)in->flags >> (channel * 2)) & 3) == 1)
        value = in->entries[channel].a;
    else
        value = in->entries[channel].b;
    out->values[channel] = value;
}

// hkPoweredChain_DisableMotorInMatrixRow_ThisConstraint (map name): for every motor axis flagged in the two-bit
// fields, clears that axis' row of the angular half in the matrix (and in the next constraint's matrix when there is
// one) and puts 1 on the diagonal of the first.
#include <havok/hkMatrix6.h>
extern "C" void fn_8029211C(const hkPoweredChainMotorInput_80292B24& motors, hkBool hasNext, hkMatrix6& matrix,
                            hkMatrix6& nextMatrix) {
    if (motors.flags != 0) {
        for (int i = 0; i < 3; i++) {
            if ((motors.flags >> (i << 1)) & 3) {
                hkVector4* columns = &matrix.m_m[1][0].m_col0; // the columns of blocks (1, 0) and (1, 1)
                for (int j = 0; j < 6; j++) {
                    columns[j](i) = 0.0f;
                }
                matrix.m_m[1][1].getColumn(i)(i) = 1.0f;
                if (hasNext) {
                    hkVector4* nextColumns = &nextMatrix.m_m[1][0].m_col0;
                    for (int j = 0; j < 6; j++) {
                        nextColumns[j](i) = 0.0f;
                    }
                }
            }
        }
    }
}

// fn_802921B0: body from https://github.com/jj-link/brawl src/havok/fn_802921B0.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802921B0 {
extern "C" {
extern "C" float lbl_805A3E00;

// TODO: cleanup (shape from jj-link/brawl fn_802921B0)
void fn_802921B0(unsigned char* arg0, float* arg1) {
    int flags = *arg0;
    if (flags != 0) {
        float v = lbl_805A3E00;
        for (int i = 0; i < 3; ++i) {
            if ((flags >> (i << 1)) & 3) {
                arg1[12 + i * 4 + 3] = v;
                arg1[12 + i * 4 + 2] = v;
                arg1[12 + i * 4 + 1] = v;
                arg1[12 + i * 4] = v;
                arg1[36 + i * 4 + 3] = v;
                arg1[36 + i * 4 + 2] = v;
                arg1[36 + i * 4 + 1] = v;
                arg1[36 + i * 4] = v;
            }
            flags = *arg0;
        }
    }
}
}
} // namespace jj_fn_802921B0

// fn_80292F3C: body from https://github.com/jj-link/brawl src/havok/fn_80292F3C.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkMatrix6.h>
namespace jj_fn_80292F3C {
struct Block {
    float v[8];
};

struct Context {
    int unk0;
    int count;
    char pad8[0x18];
    char* matrices;
    char pad24[8];
    Block* values;
};

extern "C" const float lbl_805A3E00;

// TODO: cleanup (shape from jj-link/brawl fn_80292F3C)
extern "C" void fn_80292F3C(Context* ctx, Block* out)
{
    Block tmp __attribute__((aligned(16)));
    int m, v;
    Block* base = out + 1;
    int i;

    base[-1].v[0] = base[-1].v[1] = base[-1].v[2] = base[-1].v[3] = lbl_805A3E00;
    base[-1].v[4] = base[-1].v[5] = base[-1].v[6] = base[-1].v[7] = lbl_805A3E00;

    for (i = 0, m = 0, v = 0; i < ctx->count;
         m += 0x3c0, v += 0x20, ++i) {
        const Block* p = (const Block*)((const char*)ctx->values + v);
        hkMatrix6SetMulV(*(hkVector8*)(&tmp), *(const hkMatrix6*)(ctx->matrices + m), *(const hkVector8*)(base + (i - 1)));

        const void* matrix = ctx->matrices + m + 0xc0;
        tmp.v[0] = p->v[0] - tmp.v[0];
        tmp.v[1] = p->v[1] - tmp.v[1];
        tmp.v[2] = p->v[2] - tmp.v[2];
        tmp.v[3] = p->v[3] - tmp.v[3];
        tmp.v[4] = p->v[4] - tmp.v[4];
        tmp.v[5] = p->v[5] - tmp.v[5];
        tmp.v[6] = p->v[6] - tmp.v[6];
        tmp.v[7] = p->v[7] - tmp.v[7];

        hkMatrix6SetMulV(*(hkVector8*)((Block*)((char*)base + v)), *(const hkMatrix6*)(matrix), *(const hkVector8*)(&tmp));
    }
}
} // namespace jj_fn_80292F3C

// TODO: cleanup (shape from jj-link/brawl fn_80291DE8)
// fn_80291DE8: body from https://github.com/jj-link/brawl src/havok/fn_80291DE8.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
namespace jj_fn_80291DE8 {
extern "C" void fn_80291DE8(float *dst, const float *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
    dst[16] = src[16];
    dst[17] = src[17];
    dst[18] = src[18];
    dst[19] = src[19];
    dst[20] = src[20];
    dst[21] = src[21];
    dst[22] = src[22];
    dst[23] = src[23];
    dst[24] = src[24];
    dst[25] = src[25];
    dst[26] = src[26];
    dst[27] = src[27];
    dst[28] = src[28];
    dst[29] = src[29];
    dst[30] = src[30];
    dst[31] = src[31];
    dst[32] = src[32];
    dst[33] = src[33];
    dst[34] = src[34];
    dst[35] = src[35];
    dst[36] = src[36];
    dst[37] = src[37];
    dst[38] = src[38];
    dst[39] = src[39];
    dst[40] = src[40];
    dst[41] = src[41];
    dst[42] = src[42];
    dst[43] = src[43];
    dst[44] = src[44];
    dst[45] = src[45];
    dst[46] = src[46];
    dst[47] = src[47];
}
} // namespace jj_fn_80291DE8

// TODO: clean up, give variables real names
extern "C" void fn_80290AC0(void) {}

extern "C" void fn_802915BC(void* self, unsigned char value) {
    *(unsigned char*)((unsigned char*)self + 0x0) = value;
}

// TODO: clean up, give variables real names
namespace jj_80291270 {
extern "C" int fn_80291270(int arg0, int arg1, int arg2) {
    return (arg2 << 4) + (arg1 << 2) + arg0;
}
}

// TODO: clean up, give variables real names
namespace jj_80290AC4 {
extern const float lbl_805A3E00;
extern "C" void fn_80290AC4(float *p)
{
    float arr[16] __attribute__((aligned(16)));
    float zero = lbl_805A3E00;
    p[0] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    p[4] = zero;
    p[5] = zero;
    p[6] = zero;
    p[7] = zero;
    p[8] = zero;
    p[9] = zero;
    p[10] = zero;
    p[11] = zero;
    p[12] = zero;
    p[13] = zero;
    p[14] = zero;
    p[15] = zero;
    p[16] = zero;
    p[17] = zero;
    p[18] = zero;
    p[19] = zero;
    p[20] = zero;
    p[21] = zero;
    p[22] = zero;
    p[23] = zero;
    p[24] = zero;
    p[25] = zero;
    p[26] = zero;
    p[27] = zero;
    p[28] = zero;
    p[29] = zero;
    p[30] = zero;
    p[31] = zero;
    p[32] = zero;
    p[33] = zero;
    p[34] = zero;
    p[35] = zero;
    p[36] = zero;
    p[37] = zero;
    p[38] = zero;
    p[39] = zero;
    p[40] = zero;
    p[41] = zero;
    p[42] = zero;
    p[43] = zero;
    p[44] = zero;
    p[45] = zero;
    p[46] = zero;
    p[47] = zero;
    arr[15] = zero;
    arr[14] = zero;
    arr[13] = zero;
    arr[12] = zero;
    arr[11] = zero;
    arr[10] = zero;
    arr[9] = zero;
    arr[8] = zero;
    arr[7] = zero;
    arr[6] = zero;
    arr[5] = zero;
    arr[4] = zero;
    arr[3] = zero;
    arr[2] = zero;
    arr[1] = zero;
    arr[0] = zero;
}
}

namespace jj_80291C70 {
typedef struct hkMath {
    f32 unk0;
} hkMath;

typedef struct Block {
    f32 v[48];
} __attribute__((aligned(16))) Block;

extern f32 lbl_805A3E04;

extern void fn_80291DE8(void *dst, const void *src);
extern void fn_8029211C(void *a, void *b, void *c, void *d);
extern void fn_802921B0(void *a, const void *b);
extern "C" void hkMatrix6SetTranspose(void *dst, const void *src);
extern void fn_80290AC0(void *p);
extern "C" void hkMatrix6SetMul(void *out, const void *a, const void *b);
extern void fn_8029193C(void *dst, const void *src);
extern "C" void hkMatrix6Sub(void *dst, const void *src);
extern "C" void hkMatrix6SetInvert(void *dst, const void *src);
extern hkMath *fn_80291270(void *base, s32 i, s32 j);
extern "C" f32 max2f__6hkMathFff(f32 a, f32 b);

extern "C" void fn_80291C70(u8 *arg0, u8 *base, void *arg2, void *arg3, void **arg4)
{
    Block t260, t1A0, tE0, t20;
    s32 i;
    hkMath *a, *b;
    u8 flag;

    fn_80291DE8(&t260, base + 0x240);
    fn_80291DE8(&t1A0, base + 0x300);
    flag = *arg0;
    fn_8029211C(arg2, &flag, &t260, &t1A0);
    fn_802921B0(arg2, arg3);
    hkMatrix6SetTranspose(base, arg3);
    fn_80290AC0(&tE0);
    hkMatrix6SetMul(&tE0, base, *arg4);
    fn_8029193C(base + 0xC0, &t260);
    hkMatrix6Sub(base + 0xC0, &tE0);

    i = 0;
    do {
        a = fn_80291270(base + 0xC0, i, i);
        b = fn_80291270(base + 0x150, i, i);
        a->unk0 = max2f__6hkMathFff(a->unk0, lbl_805A3E04);
        {
            f32 threshold = lbl_805A3E04;
            b->unk0 = max2f__6hkMathFff(b->unk0, threshold);
        }
        i++;
    } while (i < 3);

    fn_80290AC0(&t20);
    fn_8029193C(&t20, base + 0xC0);
    hkMatrix6SetInvert(base + 0xC0, &t20);
    hkMatrix6SetMul(base + 0x180, base + 0xC0, &t1A0);
    fn_8029193C(arg3, base + 0x300);
    *arg4 = base + 0x180;
}
}

// TODO: clean up, give variables real names
namespace jj_8029193C {
extern "C" void fn_8029193C(float *dst, const float *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
    dst[16] = src[16];
    dst[17] = src[17];
    dst[18] = src[18];
    dst[19] = src[19];
    dst[20] = src[20];
    dst[21] = src[21];
    dst[22] = src[22];
    dst[23] = src[23];
    dst[24] = src[24];
    dst[25] = src[25];
    dst[26] = src[26];
    dst[27] = src[27];
    dst[28] = src[28];
    dst[29] = src[29];
    dst[30] = src[30];
    dst[31] = src[31];
    dst[32] = src[32];
    dst[33] = src[33];
    dst[34] = src[34];
    dst[35] = src[35];
    dst[36] = src[36];
    dst[37] = src[37];
    dst[38] = src[38];
    dst[39] = src[39];
    dst[40] = src[40];
    dst[41] = src[41];
    dst[42] = src[42];
    dst[43] = src[43];
    dst[44] = src[44];
    dst[45] = src[45];
    dst[46] = src[46];
    dst[47] = src[47];
}
}


// hkPoweredChain_BuildConstraintMatrixAndLuDecomposition (map name): fills the diagonal and next off-diagonal 6x6
// blocks of every constraint's matrix entry (0x3C0 bytes each; the last constraint has no off-diagonal block),
// then runs the LU decomposition forward over the chain.
// TODO: clean up, give variables real names
namespace hkPoweredChainBuildMatrixAndLu {
struct Block {
    float m[48];
} __attribute__((aligned(16)));
struct Flag {
    unsigned char m_value;
};

extern "C" void fn_80290AC4(float* p);
extern "C" void fn_802915BC(void* self, unsigned char value);
extern "C" void fn_80291C70(u8* arg0, u8* base, void* arg2, void* arg3, void** arg4);
extern "C" void fn_80290BE4(int row, void* a, void* c, void* d, void* e, void* f, void* out);
extern "C" void fn_80291284(int row, void* c, void* d, void* e, void* f, void* out);

extern "C" void fn_8029098C(int n, void* a, u8* lu, void* c, void* d, void* e, void* f, u8* entries) {
    Block tmp;
    ((void (*)(void*))fn_80290AC0)(&tmp);
    fn_80290AC4(tmp.m);
    void* tmpPtr = &tmp;
    u8* entry;
    int i;
    for (i = 0, entry = entries; i < n; i++) {
        fn_80290BE4(i, a, c, d, e, f, entry + 0x240);
        if (i < n - 1) {
            fn_80291284(i, c, d, e, f, entry + 0x300);
        } else {
            fn_80290AC4((float*)(entry + 0x300));
        }
        entry += 0x3c0;
    }
    for (i = 0; i < n; i++) {
        Flag flag;
        fn_802915BC(&flag, (n - 1 - i) != 0);
        Flag copy = flag;
        fn_80291C70(&copy.m_value, entries, lu, &tmp, &tmpPtr);
        lu += 0x4c;
        entries += 0x3c0;
    }
}
}

// hkPoweredChain_ScanAndDisableMotors (map name): walks the chain from the last constraint down, takes each
// constraint's velocity error (its target velocity minus the matrix block at 0x180 times the running error) and,
// for every enabled motor axis, how far the angular error lies outside the axis' scaled force range; the worst
// axis gets disabled at the side it ran past (1 = past the minimum, 3 = past the maximum).
// HYPOTHESIS: the member meanings; the chain layout is taken from the offsets the target reads.
// TODO: clean up: give the chain a real struct.
namespace hkPoweredChainScanDisable {
struct Vec8 {
    hkVector4 m_lin;
    hkVector4 m_ang;
} __attribute__((aligned(16)));
struct MatrixEntry {
    u8 unk000[0x180];
    hkMatrix6 m_block; // 0x180
    u8 unk240[0x3C0 - 0x240];
};
struct Chain {
    u8 unk00[4];
    int m_numConstraints;              // 0x04
    u8 unk08[0x20 - 0x08];
    MatrixEntry* m_entries;            // 0x20
    hkPoweredChainMotorInput_80292B24* m_motors; // 0x24
    Vec8* m_velocities;                // 0x28 (entry i + 1 belongs to constraint i)
};
extern "C" void fn_80293088(const Chain* chain, int* constraintOut, int* axisOut, float* valueOut) {
    const Vec8* velocities;
    int worstConstraint;
    int worstAxis;
    int i;
    i = chain->m_numConstraints - 1;
    velocities = chain->m_velocities + 1;
    Vec8 err __attribute__((aligned(16)));
    err.m_lin.setZero4();
    err.m_ang.setZero4();
    float worst = 0.0f;
    worstConstraint = -1;
    worstAxis = -1;
    for (; i >= 0; i--) {
        Vec8 prod __attribute__((aligned(16)));
        hkMatrix6SetMulV(*(hkVector8*)&prod, chain->m_entries[i].m_block, *(const hkVector8*)&err);
        err.m_lin.setSub4(velocities[i].m_lin, prod.m_lin);
        err.m_ang.setSub4(velocities[i].m_ang, prod.m_ang);
        for (int j = 0; j < 3; j++) {
            const hkPoweredChainMotorInput_80292B24& motor = chain->m_motors[i];
            if (((motor.flags >> (j * 2)) & 3) == 0) {
                const float v = err.m_ang(j);
                const hkPoweredChainMotorEntry_80292B24& e = motor.entries[j];
                float d = hkMath::max2<float>(v - 1.05f * e.a, -v + 1.05f * e.b);
                if (d > worst) {
                    worst = d;
                    *valueOut = v;
                    worstConstraint = i;
                    worstAxis = j;
                }
            }
        }
    }
    if (worstConstraint >= 0) {
        float value = *valueOut;
        float limit = chain->m_motors[worstConstraint].entries[worstAxis].a;
        int state = value > limit ? 1 : 3;
        hkPoweredChainMotorInput_80292B24& motor = chain->m_motors[worstConstraint];
        int bits = (state & 3) << (worstAxis * 2);
        int kept = motor.flags & (u8)~(3 << (worstAxis * 2));
        motor.flags = (u8)(kept | (u8)bits);
        *constraintOut = worstConstraint;
        *axisOut = worstAxis;
    }
}
}

// hkPoweredChain_UpdateLuDecomposition (map name): redoes the forward LU pass from the constraint before `start`
// to the end of the chain, seeded with that constraint's off-diagonal block (0x300) and its 0x180 block, or with
// zero when starting at the first constraint.
// HYPOTHESIS: the block meanings.
namespace hkPoweredChainUpdateLu {
struct Entry {
    u8 unk000[0x180];
    hkMatrix6 m_block180; // 0x180
    u8 unk240[0x300 - 0x240];
    hkMatrix6 m_block300; // 0x300
};
extern "C" void fn_80291C70(hkBool hasNext, Entry& entry, hkPoweredChainMotorInput_80292B24& motors, hkMatrix6& prev,
                            hkMatrix6*& prevPtr);

extern "C" void fn_802915C4(int start, int n, hkPoweredChainMotorInput_80292B24* motors, Entry* entries) {
    int i = start - 1;
    if (i < 0) {
        i = 0;
    }
    hkMatrix6 prev __attribute__((aligned(16)));
    hkMatrix6* prevPtr;
    if (i != 0) {
        // MATCH-ONLY: the unused matrix gives the target's second constructor loop, and the copy goes column by
        // column so that the scheduler places the address of m_block180 as in the target.
        hkMatrix6 unused __attribute__((aligned(16)));
        prev.m_m[0][0].getColumn(0) = entries[i - 1].m_block300.m_m[0][0].getColumn(0);
        prev.m_m[0][0].getColumn(1) = entries[i - 1].m_block300.m_m[0][0].getColumn(1);
        prev.m_m[0][0].getColumn(2) = entries[i - 1].m_block300.m_m[0][0].getColumn(2);
        prev.m_m[0][1].getColumn(0) = entries[i - 1].m_block300.m_m[0][1].getColumn(0);
        prev.m_m[0][1].getColumn(1) = entries[i - 1].m_block300.m_m[0][1].getColumn(1);
        prev.m_m[0][1].getColumn(2) = entries[i - 1].m_block300.m_m[0][1].getColumn(2);
        prev.m_m[1][0].getColumn(0) = entries[i - 1].m_block300.m_m[1][0].getColumn(0);
        prev.m_m[1][0].getColumn(1) = entries[i - 1].m_block300.m_m[1][0].getColumn(1);
        prev.m_m[1][0].getColumn(2) = entries[i - 1].m_block300.m_m[1][0].getColumn(2);
        prev.m_m[1][1].getColumn(0) = entries[i - 1].m_block300.m_m[1][1].getColumn(0);
        prev.m_m[1][1].getColumn(1) = entries[i - 1].m_block300.m_m[1][1].getColumn(1);
        prev.m_m[1][1].getColumn(2) = entries[i - 1].m_block300.m_m[1][1].getColumn(2);
        prevPtr = &entries[i - 1].m_block180;
    } else {
        prevPtr = &prev;
        prev.setZero();
    }
    for (; i < n; i++) {
        hkPoweredChainMotorInput_80292B24& input = motors[i];
        fn_80291C70((n - 1 - i) != 0, entries[i], input, prev, prevPtr);
    }
}
}

// hkPoweredChain_ComputeConstraintMatrix_NextOffDiagonalAtRow (map name): the 6x6 coupling block between constraint
// `row` and constraint row + 1 through their shared body (the accumulator of body row + 1): for every pair of rows
// (i of this constraint, j of the next), the products of the Jacobian parts that act on the shared body, weighted
// by its inverse inertia and mass. Linear rows (0x30: linear, angular A, angular B) give block (0, 0), angular rows
// (0x20: angular A, angular B) block (1, 1), mixed pairs the off-diagonal blocks.
// HYPOTHESIS: the row layouts and the member names.
// TODO: clean up: C++ linkage (the matrix builder calls it by this label).
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkMatrix6.h>

struct hkPoweredChainLinearRow {
    hkVector4 m_linear;   // 0x00
    hkVector4 m_angularA; // 0x10
    hkVector4 m_angularB; // 0x20
};

struct hkPoweredChainAngularRow {
    hkVector4 m_angularA; // 0x00
    hkVector4 m_angularB; // 0x10
};

// Lane-wise product in place (the inline form of hkVector4::mul4(const hkVector4&)).
static inline void hkPoweredChain_mul4(hkVector4& v, const hkVector4& a) {
    v.x *= a.x;
    v.y *= a.y;
    v.z *= a.z;
    v.w *= a.w;
}

static inline hkReal hkPoweredChain_horizontalAdd3(const hkVector4& v) {
    return v.z + (v.x + v.y);
}

// The off-diagonal entries of one pair of rows (each block was an inline call: its temporaries get the target's
// stack slots). HYPOTHESIS: Havok's helper split.
static inline hkReal hkPoweredChain_linearOffDiagonal(const hkPoweredChainLinearRow& li,
                                                      const hkPoweredChainLinearRow& lj,
                                                      const hkVelocityAccumulator* acc) {
    hkVector4 lin;
    lin.setMul4(li.m_linear, lj.m_linear);
    hkVector4 ang;
    ang.setMul4(li.m_angularB, lj.m_angularA);
    hkVector4 invMass;
    invMass.setAll(acc->unk30.w);
    hkVector4 linW;
    linW.setMul4(invMass, lin);
    hkPoweredChain_mul4(ang, acc->unk30);
    ang.sub4(linW);
    return hkPoweredChain_horizontalAdd3(ang);
}

static inline hkReal hkPoweredChain_angularOffDiagonal(const hkVector4& a, const hkVector4& b,
                                                       const hkVelocityAccumulator* acc) {
    hkVector4 ang;
    ang.setMul4(a, b);
    hkPoweredChain_mul4(ang, acc->unk30);
    return hkPoweredChain_horizontalAdd3(ang);
}

extern "C" void fn_80291284(int row, hkPoweredChainLinearRow* linear, hkPoweredChainAngularRow* angular,
                            int* accumulatorOffsets, char* accumulators, hkMatrix6& out) {
    // TODO: clean up: the entries are written through float pointers (every store may alias the inputs).
    for (int i = 0; i < 3; i++) {
        hkPoweredChainLinearRow& li = linear[row * 3 + i];
        hkPoweredChainAngularRow& ai = angular[row * 3 + i];
        for (int j = 0; j < 3; j++) {
            hkVelocityAccumulator* acc =
                (hkVelocityAccumulator*)(accumulators + accumulatorOffsets[row + 1]);
            hkPoweredChainLinearRow& lj = linear[row * 3 + j + 3];
            hkPoweredChainAngularRow& aj = angular[row * 3 + j + 3];
            hkVector4* col = &((hkVector4*)&out)[j];
            ((hkReal*)&col[0])[i] = hkPoweredChain_linearOffDiagonal(li, lj, acc);
            ((hkReal*)&col[9])[i] = hkPoweredChain_angularOffDiagonal(ai.m_angularB, aj.m_angularA, acc);
            ((hkReal*)&col[3])[i] = hkPoweredChain_angularOffDiagonal(li.m_angularB, aj.m_angularA, acc);
            ((hkReal*)&col[6])[i] = hkPoweredChain_angularOffDiagonal(ai.m_angularB, lj.m_angularA, acc);
        }
    }
}

// One Jacobian pair of the powered chain (the angular parts of the two bodies). HYPOTHESIS: roles.
struct hkPoweredChainVelocityJacobian {
    hkVector4 m_angularA; // 0x00
    hkVector4 m_angularB; // 0x10
};
// The chain solver's working data. HYPOTHESIS: names; only the members read here.
struct hkPoweredChainRestoreInfo {
    const hkVelocityAccumulator* m_bodyInfo;          // 0x00 HYPOTHESIS: the scale at 0x40 is the inverse dt
    u8 unk04[0x10];                                   // 0x04
    const hkPoweredChainVelocityJacobian* m_jacobians; // 0x14
    const int* m_accumulatorOffsets;                  // 0x18
    const char* m_accumulators;                       // 0x1c
    u8 unk20[4];                                      // 0x20
    hkPoweredChainMotorInput_80292B24* m_motors;      // 0x24
};

// hkPoweredChain_RestoreVelocityValue (map name): the velocity value of one motor axis rebuilt from the bodies'
// velocities (the angular velocity minus the frame velocity at 0x50) projected on the axis's Jacobians.
// TODO: clean up: raw member layouts.
extern "C" void fn_80292B78(int row, int channel, const hkPoweredChainRestoreInfo* info,
                            hkPoweredChainMotorOutput_80292B24* output) {
    const hkVelocityAccumulator* accA =
        (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row]);
    const hkVelocityAccumulator* accB =
        (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row + 1]);
    const hkPoweredChainVelocityJacobian& jac = info->m_jacobians[row * 3 + channel];
    const hkPoweredChainMotorEntry_80292B24& motor = info->m_motors[row].entries[channel];
    // TODO: clean up: declared in the target's stack order.
    hkVector4 sum;
    hkVector4 velProjB;
    hkVector4 velProjA;
    hkVector4 velB;
    hkVector4 velA;
    hkVector4 vel;
    hkVector4 projB;
    hkVector4 projA;
    hkVector4 diffB;
    hkVector4 diffA;
    hkVector4 diff;

    diffA.setSub4(accA->m_angularVel, accA->unk50);
    diffB.setSub4(accB->m_angularVel, accB->unk50);
    projA.setMul4(diffA, jac.m_angularA);
    projB.setMul4(diffB, jac.m_angularB);
    hkReal e = motor.e;
    hkReal d = motor.d;

    velA = accA->unk50;
    velB = accB->unk50;
    velProjA.setMul4(velA, jac.m_angularA);
    velProjB.setMul4(velB, jac.m_angularB);
    vel.setAdd4(velProjA, velProjB);
    vel.mul4(d * info->m_bodyInfo->unk40.x);

    diff.setAdd4(projA, projB);
    diff.mul4(e);

    sum.setAdd4(vel, diff);
    output[row].values[channel] = d * jac.m_angularB.w - (sum.z + (sum.x + sum.y));
}

// hkPoweredChain_ComputeConstraintMatrix_DiagonalAtRow (map name): the 6x6 block of one chain link with itself.
// The linear (upper left) and angular (lower right) 3x3 blocks are symmetric and built from the upper triangle;
// their diagonals are scaled by cfm[1] / cfm[3] and offset by cfm[0] / cfm[2]. The lower left block couples the
// angular rows with the linear rows' angular parts, and the upper right block is its transpose.
// TODO: clean up: raw float views of the blocks.
extern "C" void fn_80290BE4(int row, const hkReal* cfm, hkPoweredChainLinearRow* linear,
                            hkPoweredChainAngularRow* angular, int* accumulatorOffsets, char* accumulators,
                            hkMatrix6& out) {
    hkVector4* col = (hkVector4*)&out;
    for (int i = 0; i < 3; i++) {
        hkPoweredChainLinearRow& li = linear[row * 3 + i];
        hkPoweredChainAngularRow& ai = angular[row * 3 + i];
        for (int j = i; j < 3; j++) {
            hkVelocityAccumulator* accA = (hkVelocityAccumulator*)(accumulators + accumulatorOffsets[row]);
            hkVelocityAccumulator* accB = (hkVelocityAccumulator*)(accumulators + accumulatorOffsets[row + 1]);
            {
                hkPoweredChainLinearRow& lj = linear[row * 3 + j];
                hkVector4 lin;
                lin.setMul4(li.m_linear, lj.m_linear);
                hkVector4 angA;
                angA.setMul4(li.m_angularA, lj.m_angularA);
                hkVector4 angB;
                angB.setMul4(li.m_angularB, lj.m_angularB);
                hkVector4 invMassA;
                invMassA.setAll(accA->unk30.w);
                hkVector4 invMassB;
                invMassB.setAll(accB->unk30.w);
                hkVector4 linA;
                linA.setMul4(invMassA, lin);
                hkVector4 linB;
                linB.setMul4(invMassB, lin);
                linA.add4(linB);
                hkPoweredChain_mul4(angA, accA->unk30);
                hkPoweredChain_mul4(angB, accB->unk30);
                angA.add4(angB);
                angA.add4(linA);
                hkReal v = hkPoweredChain_horizontalAdd3(angA);
                ((hkReal*)&col[j])[i] = v;
                ((hkReal*)&col[i])[j] = v;
            }
            {
                hkPoweredChainAngularRow& aj = angular[row * 3 + j];
                hkVector4 angA;
                angA.setMul4(ai.m_angularA, aj.m_angularA);
                hkVector4 angB;
                angB.setMul4(ai.m_angularB, aj.m_angularB);
                hkPoweredChain_mul4(angA, accA->unk30);
                hkPoweredChain_mul4(angB, accB->unk30);
                angA.add4(angB);
                hkReal v = hkPoweredChain_horizontalAdd3(angA);
                ((hkReal*)&col[j + 9])[i] = v;
                ((hkReal*)&col[i + 9])[j] = v;
            }
        }
        ((hkReal*)&col[i])[i] *= cfm[1];
        ((hkReal*)&col[i + 9])[i] *= cfm[3];
        ((hkReal*)&col[i])[i] += cfm[0];
        ((hkReal*)&col[i + 9])[i] += cfm[2];
    }

    for (int i = 0; i < 3; i++) {
        hkPoweredChainAngularRow& ai = angular[row * 3 + i];
        for (int j = 0; j < 3; j++) {
            hkPoweredChainLinearRow& lj = linear[row * 3 + j];
            hkVelocityAccumulator* accA = (hkVelocityAccumulator*)(accumulators + accumulatorOffsets[row]);
            hkVelocityAccumulator* accB = (hkVelocityAccumulator*)(accumulators + accumulatorOffsets[row + 1]);
            hkVector4 angA;
            angA.setMul4(ai.m_angularA, lj.m_angularA);
            hkVector4 angB;
            angB.setMul4(ai.m_angularB, lj.m_angularB);
            hkPoweredChain_mul4(angA, accA->unk30);
            hkPoweredChain_mul4(angB, accB->unk30);
            angA.add4(angB);
            ((hkReal*)&col[j + 6])[i] = hkPoweredChain_horizontalAdd3(angA);
        }
    }

    // The upper right block: the transpose of the lower left one (fourth lanes cleared).
    hkReal* d = (hkReal*)&col[3];
    const hkReal* s = (const hkReal*)&col[6];
    hkReal zero = 0.0f;
    d[0] = s[0];
    d[5] = s[5];
    d[10] = s[10];
    d[3] = zero;
    d[7] = zero;
    d[11] = zero;
    d[1] = s[4];
    d[4] = s[1];
    d[2] = s[8];
    d[8] = s[2];
    d[6] = s[9];
    d[9] = s[6];
}

#include <havok/hkConstraintQueryIn.h>

// One motor setup of the chain as the schema stores it (copied member-wise: the flags byte, then the entries).
struct hkPoweredChainMotorSetup {
    u8 m_flags;                                      // 0x00
    hkPoweredChainMotorEntry_80292B24 m_entries[3];  // 0x04
};

// The powered chain's build input. HYPOTHESIS: names; only the members read here.
struct hkPoweredChainBuildJacobianParams {
    int m_numConstraints;                 // 0x00
    hkReal unk04;                         // 0x04
    hkReal unk08;                         // 0x08
    hkReal m_cfm[4];                      // 0x0c
    const int* m_accumulatorOffsets;      // 0x1c (numConstraints + 1)
    char* m_accumulators;                 // 0x20
    const hkPoweredChainMotorSetup* m_motors; // 0x24
    hkReal unk28;                         // 0x28
    u32 unk2C;                            // 0x2c
    hkPoweredChainLinearRow* m_rows;      // 0x30 the linear rows, then the angular rows
};

// The schema the chain writes (tag 0x18, 0x08, then its size), followed by the accumulator offsets and the motors.
struct hkPoweredChainSchema {
    u32 m_tag;                 // 0x00
    u32 unk04;                 // 0x04
    int m_numConstraints;      // 0x08
    hkReal unk0C;              // 0x0c
    hkReal unk10;              // 0x10
    hkReal unk14;              // 0x14
    int m_accumulatorOffsets[1]; // 0x18
};

// hkPoweredChainBuildJacobian (map name): writes the chain's schema (offsets and motor setups copied in), then
// builds the constraint matrices and their LU decomposition into the Jacobian buffer and advances both buffers.
// TODO: clean up: C linkage, and the LU builder is called with a ninth (stack) argument its definition lacks.
extern "C" void fn_80290594(const hkPoweredChainBuildJacobianParams* params, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    int n = params->m_numConstraints;
    hkPoweredChainSchema* schema = (hkPoweredChainSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_numConstraints = n;
    hkReal tau = params->unk04;
    hkReal damping = params->unk08;
    schema->unk10 = tau;
    schema->unk14 = damping;
    schema->unk04 = params->unk2C;
    int size = (n + 1) * 4;
    size += n * sizeof(hkPoweredChainMotorSetup);
    schema->m_tag = 0x18080000 | (size + 0x18);
    const hkPoweredChainMotorSetup* srcMotors = params->m_motors;
    int numOffsets = n + 1;
    // HYPOTHESIS: the original schema set-up (both copy loops included) was one inlined member function; the
    // registers of the loops only match when they sit in an inline that takes the two source arrays.
    const int* srcOffsets = params->m_accumulatorOffsets;
    int* dstOffsets = schema->m_accumulatorOffsets;
    for (int i = 0; i < numOffsets; i++) {
        *dstOffsets++ = *srcOffsets++;
    }
    hkPoweredChainMotorSetup* dstMotors =
        (hkPoweredChainMotorSetup*)(schema->m_accumulatorOffsets + schema->m_numConstraints + 1);
    for (int i = 0; i < n; i++) {
        *dstMotors++ = *srcMotors++;
    }
    schema->unk0C = params->unk28;
    schema->unk04 = params->unk2C;

    int matrixSize = n * 0x3c0;
    ((void (*)(int, const hkReal*, const hkPoweredChainMotorSetup*, hkPoweredChainLinearRow*,
               hkPoweredChainLinearRow*, int*, char*, hkJacobianElement*, int))hkPoweredChainBuildMatrixAndLu::fn_8029098C)(
        params->m_numConstraints, params->m_cfm, params->m_motors, params->m_rows,
        params->m_rows + schema->m_numConstraints * 3, schema->m_accumulatorOffsets, params->m_accumulators,
        out.m_jacobians, matrixSize);

    char* jac = (char*)(hkJacobianElement*)out.m_jacobians + matrixSize;
    jac += (n + 1) * 32;
    jac += n * 32;
    out.m_jacobians = (hkJacobianElement*)jac;
    out.m_jacobianSchemas = (hkJacobianSchema*)((char*)(hkJacobianSchema*)out.m_jacobianSchemas + (schema->m_tag & 0xffff));
}

// hkPoweredChain_ScanAndEnableMotors (map name): walks the chain from the last constraint down, rebuilding each
// constraint's velocity from the LU blocks (the transposed off-diagonal block of the constraint before it, or the
// identity at the first one, and the 0x240 / 0x300 blocks times the two following velocities). Every motor axis
// held at a limit (state 1 = minimum, 3 = maximum) whose velocity has come back inside the limit's velocity
// value is a candidate; the one farthest inside is enabled again (state 0).
// HYPOTHESIS: the block and state meanings. TODO: clean up: give the chain and its blocks real structs.
namespace hkPoweredChainScanEnable {
struct Vec8 {
    hkVector4 m_lin;
    hkVector4 m_ang;
} __attribute__((aligned(16)));
struct M3 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    M3() {}
    void setZero() {
        hkVector4 zero;
        zero.setZero4();
        m_col0 = zero;
        m_col1 = zero;
        m_col2 = zero;
    }
    void setIdentity() {
        setZero();
        hkReal one = 1.0f;
        m_col0.x = one;
        m_col1.y = one;
        m_col2.z = one;
    }
};
struct M6 {
    M3 m_m[4];
    M6() {}
};
struct Entry {
    u8 unk000[0x180];
    hkMatrix6 m_block180; // 0x180
    hkMatrix6 m_block240; // 0x240
    hkMatrix6 m_block300; // 0x300
};
struct Chain {
    const hkVelocityAccumulator* m_bodyInfo;           // 0x00
    int m_numConstraints;                              // 0x04
    u8 unk08[0x14 - 0x08];                             // 0x08
    const hkPoweredChainVelocityJacobian* m_jacobians; // 0x14
    const int* m_accumulatorOffsets;                   // 0x18
    const char* m_accumulators;                        // 0x1c
    Entry* m_entries;                                  // 0x20
    hkPoweredChainMotorInput_80292B24* m_motors;       // 0x24
    Vec8* m_velocities;                                // 0x28 (entry i + 1 belongs to constraint i)
};

// The motor axis' velocity value, as hkPoweredChain_RestoreVelocityValue computes it.
static inline hkReal velocityValue(int row, int channel, const Chain* info) {
    const hkVelocityAccumulator* accA =
        (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row]);
    const hkVelocityAccumulator* accB =
        (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row + 1]);
    const hkPoweredChainVelocityJacobian& jac = info->m_jacobians[row * 3 + channel];
    const hkPoweredChainMotorEntry_80292B24& motor = info->m_motors[row].entries[channel];
    hkVector4 sum;
    hkVector4 velProjB;
    hkVector4 velProjA;
    hkVector4 velB;
    hkVector4 velA;
    hkVector4 vel;
    hkVector4 projB;
    hkVector4 projA;
    hkVector4 diffB;
    hkVector4 diffA;
    hkVector4 diff;

    diffA.setSub4(accA->m_angularVel, accA->unk50);
    diffB.setSub4(accB->m_angularVel, accB->unk50);
    projA.setMul4(diffA, jac.m_angularA);
    projB.setMul4(diffB, jac.m_angularB);
    hkReal e = motor.e;
    hkReal d = motor.d;

    velA = accA->unk50;
    velB = accB->unk50;
    velProjA.setMul4(velA, jac.m_angularA);
    velProjB.setMul4(velB, jac.m_angularB);
    vel.setAdd4(velProjA, velProjB);
    vel.mul4(d * info->m_bodyInfo->unk40.x);

    diff.setAdd4(projA, projB);
    diff.mul4(e);

    sum.setAdd4(vel, diff);
    return d * jac.m_angularB.w - (sum.z + (sum.x + sum.y));
}

extern "C" void fn_80293304(Chain* chain, int* constraintOut, int* axisOut) {
    hkReal best = 0.0f;
    int bestConstraint = -1;
    int bestAxis = -1;
    const Vec8* velocities = chain->m_velocities + 1;
    Vec8 next2;
    Vec8 next;
    Vec8 cur;
    next2.m_lin.setZero4();
    next2.m_ang.setZero4();
    next.m_lin.setZero4();
    next.m_ang.setZero4();
    cur.m_lin.setZero4();
    cur.m_ang.setZero4();
    {
        Vec8 prod;
        hkMatrix6SetMulV(*(hkVector8*)&prod, chain->m_entries[chain->m_numConstraints - 1].m_block180,
                         *(const hkVector8*)&cur);
        const Vec8& vel = velocities[chain->m_numConstraints - 1];
        cur.m_lin.setSub4(vel.m_lin, prod.m_lin);
        cur.m_ang.setSub4(vel.m_ang, prod.m_ang);
    }
    for (int i = chain->m_numConstraints - 1; i >= 0; i--) {
        int prev = i - 1;
        next2 = next;
        next = cur;
        // TODO: clean up: the target sign-extends the index as a short.
        Entry* prevEntry = &chain->m_entries[(short)prev];
        if (prev >= 0) {
            Vec8 prod;
            hkMatrix6SetMulV(*(hkVector8*)&prod, prevEntry->m_block180, *(const hkVector8*)&cur);
            const Vec8& vel = velocities[prev];
            cur.m_lin.setSub4(vel.m_lin, prod.m_lin);
            cur.m_ang.setSub4(vel.m_ang, prod.m_ang);
        } else {
            cur.m_lin.setZero4();
            cur.m_ang.setZero4();
        }
        M6 m;
        if (prev >= 0) {
            hkMatrix6SetTranspose(*(hkMatrix6*)&m, prevEntry->m_block300);
        } else {
            m.m_m[0].setIdentity();
            m.m_m[1].setZero();
            m.m_m[2].setZero();
            m.m_m[3].setIdentity();
        }
        Vec8 sum;
        Vec8 prod;
        hkMatrix6SetMulV(*(hkVector8*)&sum, *(const hkMatrix6*)&m, *(const hkVector8*)&cur);
        hkMatrix6SetMulV(*(hkVector8*)&prod, prevEntry[1].m_block240, *(const hkVector8*)&next);
        sum.m_lin.add4(prod.m_lin);
        sum.m_ang.add4(prod.m_ang);
        hkMatrix6SetMulV(*(hkVector8*)&prod, prevEntry[1].m_block300, *(const hkVector8*)&next2);
        sum.m_lin.add4(prod.m_lin);
        sum.m_ang.add4(prod.m_ang);
        for (int j = 0; j < 3; j++) {
            int state = ((int)chain->m_motors[i].flags >> (j * 2)) & 3;
            if (state == 3 || state == 1) {
                hkReal value = velocityValue(i, j, chain);
                hkReal v = (&sum.m_ang.x)[j];
                if ((state == 3 && v <= value) || (state == 1 && v >= value)) {
                    hkReal d = __fabs(v - value);
                    if (d > best) {
                        best = d;
                        bestConstraint = i;
                        bestAxis = j;
                    }
                }
            }
        }
    }
    if (bestConstraint >= 0) {
        hkPoweredChainMotorInput_80292B24* motor = &chain->m_motors[bestConstraint];
        int state = 0;
        int shift = bestAxis * 2;
        motor->flags = (u8)((motor->flags & (u8)~(3 << shift)) | (u8)((state & 3) << shift));
        *constraintOut = bestConstraint;
        *axisOut = bestAxis;
    }
}
} // namespace hkPoweredChainScanEnable

// hkPoweredChain_CalculateVelocities (map name): for every link and axis, the velocity values of the linear rows
// (from both bodies' linear and angular velocities, with the chain's tau at 0x08 and damping at 0x0C) and of the
// angular motor rows (as hkPoweredChain_RestoreVelocityValue computes them); the w lanes are cleared.
// HYPOTHESIS: the tau / damping roles. TODO: clean up: raw layouts.
namespace hkPoweredChainCalculateVelocities {
struct Info {
    const hkVelocityAccumulator* m_bodyInfo;           // 0x00
    int m_numConstraints;                              // 0x04
    hkReal m_tau;                                      // 0x08
    hkReal m_damping;                                  // 0x0C
    const hkPoweredChainLinearRow* m_linear;           // 0x10
    const hkPoweredChainVelocityJacobian* m_angular;   // 0x14
    const int* m_accumulatorOffsets;                   // 0x18
    const char* m_accumulators;                        // 0x1c
    u8 unk20[4];                                       // 0x20
    hkPoweredChainMotorInput_80292B24* m_motors;       // 0x24
};
struct Output {
    hkReal m_linear[4];
    hkReal m_angular[4];
};

extern "C" void fn_8029225C(const Info* info, Output* out) {
    const hkPoweredChainLinearRow* linear = info->m_linear;
    const hkPoweredChainVelocityJacobian* angular = info->m_angular;
    for (int row = 0; row < info->m_numConstraints; row++) {
        const hkVelocityAccumulator* accA =
            (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row]);
        const hkVelocityAccumulator* accB =
            (const hkVelocityAccumulator*)(info->m_accumulators + info->m_accumulatorOffsets[row + 1]);
        for (int ch = 0; ch < 3; ch++) {
            {
                const hkPoweredChainLinearRow& jac = linear[ch];
                // TODO: clean up: declared in the target's stack order.
                hkVector4 sum;
                hkVector4 velProjB;
                hkVector4 velProjA;
                hkVector4 velLin;
                hkVector4 linB;
                hkVector4 linA;
                hkVector4 velB;
                hkVector4 velA;
                hkVector4 vel;
                hkVector4 projB;
                hkVector4 projA;
                hkVector4 diffLin;
                hkVector4 diffB;
                hkVector4 diffLinB;
                hkVector4 diffA;
                hkVector4 diffLinA;
                hkVector4 diff;

                diffLinA.setSub4(accA->m_linearVel, accA->unk40);
                diffA.setSub4(accA->m_angularVel, accA->unk50);
                diffLinB.setSub4(accB->m_linearVel, accB->unk40);
                diffB.setSub4(accB->m_angularVel, accB->unk50);
                diffLin.setSub4(diffLinA, diffLinB);
                projA.setMul4(diffA, jac.m_angularA);
                projB.setMul4(diffB, jac.m_angularB);
                projA.add4(projB);
                hkPoweredChain_mul4(diffLin, jac.m_linear);
                hkReal tau = info->m_tau;
                hkReal damping = info->m_damping;

                velA = accA->unk50;
                velB = accB->unk50;
                linA = accA->unk40;
                linB = accB->unk40;
                velLin.setSub4(linA, linB);
                hkPoweredChain_mul4(velLin, jac.m_linear);
                velProjA.setMul4(velA, jac.m_angularA);
                velProjB.setMul4(velB, jac.m_angularB);
                velProjA.add4(velProjB);
                vel.setAdd4(velProjA, velLin);
                vel.mul4(tau * info->m_bodyInfo->unk40.x);

                diff.setAdd4(projA, diffLin);
                diff.mul4(damping);

                sum.setAdd4(vel, diff);
                out[row].m_linear[ch] = tau * jac.m_linear.w - (sum.z + (sum.x + sum.y));
            }
            {
                const hkPoweredChainVelocityJacobian& jac = angular[ch];
                const hkPoweredChainMotorEntry_80292B24& motor = info->m_motors[row].entries[ch];
                hkVector4 sum;
                hkVector4 velProjB;
                hkVector4 velProjA;
                hkVector4 velB;
                hkVector4 velA;
                hkVector4 vel;
                hkVector4 projB;
                hkVector4 projA;
                hkVector4 diffB;
                hkVector4 diffA;
                hkVector4 diff;

                diffA.setSub4(accA->m_angularVel, accA->unk50);
                diffB.setSub4(accB->m_angularVel, accB->unk50);
                projA.setMul4(diffA, jac.m_angularA);
                projB.setMul4(diffB, jac.m_angularB);
                hkReal e = motor.e;
                hkReal d = motor.d;

                velA = accA->unk50;
                velB = accB->unk50;
                velProjA.setMul4(velA, jac.m_angularA);
                velProjB.setMul4(velB, jac.m_angularB);
                vel.setAdd4(velProjA, velProjB);
                vel.mul4(d * info->m_bodyInfo->unk40.x);

                diff.setAdd4(projA, projB);
                diff.mul4(e);

                sum.setAdd4(vel, diff);
                out[row].m_angular[ch] = d * jac.m_angularB.w - (sum.z + (sum.x + sum.y));
            }
        }
        out[row].m_linear[3] = 0.0f;
        out[row].m_angular[3] = 0.0f;
        linear += 3;
        angular += 3;
    }
}
} // namespace hkPoweredChainCalculateVelocities

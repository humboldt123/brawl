#include <havok/hkSolverInfo.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkVelocityAccumulatorOffset.h>
#include <havok/hkVector4.h>
#include <types.h>
// The first dispatch table spans 0x80486680..0x804866E4. The next table starts
// on an 8-byte boundary at 0x804866E8 in hkSolverExportRows.cpp.
// 0x8029F334  hkExportImpulsesAndRhs

namespace jj_8029FD38 {
struct B;
struct J;
extern "C" void fn_8029FD38(const B* a, const B* b, const J* j, float* out, float fa, float fb);
}
namespace jj_802A0088 {
struct B;
struct J;
extern "C" float fn_802A0088(const B* a, const B* b, const J* j, float fa, float fb);
}
namespace jj_802A021C {
struct B;
struct J;
extern "C" float fn_802A021C(const B* a, const B* b, const J* j, float fa, float fb);
}
namespace jj_802A02D8 {
struct B;
struct C;
extern "C" float fn_802A02D8(const B* a, const B* b, const C* c, float fa, float fb);
}
// Map name hkSolverExport__hkExportImpulsesAndRhs: walks the Jacobian schemas after the solver ran and writes, for
// every row, the accumulated impulse (from the solver temps) and the right hand side of the final velocities into
// the solver results of its constraint. Header schemas (type 1) select the bodies, the Jacobians and the results.
// HYPOTHESIS: the schema type meanings and the names; the layouts come from the loads.
// TODO: clean up (draft).
namespace jj_8029F334 {
struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct Acc {
    char pad[0x10];
    hkVector4 unk10; // 0x10
    char pad20[0x20];
    hkVector4 unk40; // 0x40
};
// HYPOTHESIS: the schema tag as bit fields (type, sub type, size); the target reads the sub type as one.
struct Tag {
    int m_type : 8;
    int m_subType : 8;
    unsigned int m_size : 16;
};
// One-linear, two-angular row (0x30 bytes).
struct Jac1Lin2Ang { V linear, angularA, angularB; };
// HYPOTHESIS: the motor limit names. Same 0x4C layout as the input of fn_80292B24.
struct MotorEntry {
    hkReal m_unk00;
    hkReal m_minImpulse;
    hkReal m_maxImpulse;
    hkReal m_unk0C;
    hkReal m_unk10;
    hkReal m_unk14;
};
struct MotorInput {
    u8 m_flags;
    u8 m_pad[3];
    MotorEntry m_entries[3];
};
struct Result {
    float m_impulse;
    float m_rhs;
};

static inline int schemaType(const char* schema) { return *(const int*)schema >> 24; }
static inline int schemaSubType(const char* schema) { return ((const Tag*)schema)->m_subType; }
static inline int schemaSize(const char* schema) {
    return *(const int*)schema & 0xFFFF;
}

#define EXP_A ((const jj_8029FD38::B*)accA)
#define EXP_B ((const jj_8029FD38::B*)accB)

// HYPOTHESIS: small inline steps over the schema data (Havok's hkAddByteOffset; the offsets and motors follow the schema).
static inline char* addByteOffset(void* base, int offset) { return (char*)base + offset; }
static inline char* getOffsetsBase(char* schema) { return schema + 0x18; }
static inline int getLimitState(int flags, int axis) { return (flags >> (axis * 2)) & 3; }
static inline int getNumLinks(const char* schema) { return *(int*)(schema + 4); }
static inline int getNumMotorLinks(const char* schema) { return *(int*)(schema + 8); }
static inline int getSocketRows(const char* schema) { return getNumLinks(schema) * 3; }
static inline int getPoweredRows(const char* schema) { return getNumMotorLinks(schema) * 3; }
// HYPOTHESIS: one helper per temporary array of the chain sections; each takes the element count of its array.
static inline int getPoweredLinearSize(const char* schema) { return getPoweredRows(schema) * 0x30; }
static inline int getPoweredBodySize(int numBodies) { return numBodies * 0x20; }
static inline char* skipSocketBodies(char* base, int numBodies) { return base + numBodies * 0x10; }
static inline char* skipPoweredAngulars(char* base, int numRows) { return base + numRows * 0x20; }
static inline char* skipPoweredMatrices(char* base, int numLinks) { return base + numLinks * 0x3C0; }
static inline char* skipPoweredBodies(char* base, int numBodies) {
    return addByteOffset(base, getPoweredBodySize(numBodies));
}
static inline char* getMotorsBase(char* schema) {
    return getOffsetsBase(schema) + *(int*)(schema + 8) * 4 + 4;
}
static inline const MotorInput& getMotor(char* schema, int offset) {
    return *(const MotorInput*)addByteOffset(getMotorsBase(schema), offset);
}

// HYPOTHESIS: the row loop of the ball socket chain is a helper of its own.
static inline void exportChainRows(const char* schema, const hkVelocityAccumulatorOffset* offsets,
                                   const hkVelocityAccumulator* accumulators, char*& j, float dt, float iterD,
                                   const float*& impulses, char*& results, int stride) {
    for (int i = 0; i < getSocketRows(schema); i++) {
        hkSimdReal rhs = jj_802A0088::fn_802A0088(
            (const jj_802A0088::B*)offsets[i].getAccumulator((const u8*)accumulators),
            (const jj_802A0088::B*)offsets[i + 1].getAccumulator((const u8*)accumulators),
            (const jj_802A0088::J*)j, dt, iterD);
        ((Result*)results)->m_impulse = *impulses++;
        ((Result*)results)->m_rhs = rhs;
        results += stride;
        j += 0x30;
    }
}

extern "C" void fn_8029F334(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                            void* jacobians, const float* temps) {
    // HYPOTHESIS: the step time is kept under its own name; dt is the factor of undamped rows.
    const hkReal deltaTime = info.m_unk124;
    float dt;
    float iterD;
    float frictionTauD;
    float tauD;
    float motorFactor;
    hkVector4 rhs9;
    hkVector4 rhs8;
    hkVector4 rhs4;
    tauD = deltaTime * info.m_dampDivTau;
    frictionTauD = deltaTime * info.m_dampDivFrictionTau;
    iterD = deltaTime * (float)info.m_unk12C;
    dt = deltaTime;
    motorFactor = 1.5f;
    // MATCH-ONLY: the order of these declarations picks the registers.
    int k;
    int rec;
    const u8* b;
    const u8* a;
    char* ang;
    char* lin;
    char* results;
    char* jac;
    char* schema = (char*)schemas;
    const float* impulses = temps; // MATCH-ONLY: a local rather than the parameter
    int step;
    int link;
    char* accB;
    char* accA;
    int stride;
    goto header;
    for (;;) {
        int type = schemaType(schema);
        switch (type) {
        case 1:
        header:
            jac = (char*)jacobians + *(int*)(schema + 4);
            results = *(char**)(schema + 0x14);
            stride = *(int*)(schema + 0x10);
            accA = (char*)accumulators + *(int*)(schema + 8);
            accB = (char*)accumulators + *(int*)(schema + 0xC);
            schema += 0x18;
            if (results == 0) {
                // no results wanted: skip the rows of this constraint
                while (schemaType(schema) > 1 && schemaType(schema) < 0x14) {
                    if (schemaSubType(schema) >= 9) {
                        impulses++;
                        if (schemaSubType(schema) >= 12) {
                            impulses++;
                            if (schemaSubType(schema) == 13) {
                                impulses++;
                            }
                        }
                    }
                    schema += schemaSize(schema);
                }
            }
            break;
        case 19: {
            int n = *(u8*)(schema + 4);
            schema += schemaSize(schema);
            results += stride * n;
            break;
        }
        case 4: {
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs4.x, tauD, iterD);
            jac += 0x60;
            schema += 8;
            Result* r = (Result*)results;
            r->m_impulse = impulses[0];
            r->m_rhs = rhs4.x;
            r = (Result*)((char*)r + stride);
            r->m_impulse = impulses[1];
            r->m_rhs = rhs4.y;
            results = (char*)r + stride;
            impulses += 2;
            break;
        }
        case 3:
        case 12:
        case 14:
        case 15:
            do {
                // BYTES: hkSimdReal (not float) keeps the compiler from merging the repeated loads and products here.
                hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
                                                     (const jj_802A0088::J*)jac, tauD, iterD);
                ((Result*)results)->m_impulse = *impulses++;
                jac += 0x30;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 17: {
            Acc* a = (Acc*)accA;
            const hkVector4& v = *(const hkVector4*)jac;
            a->unk10.add4(v);
            a->unk40.add4(v);
            jac += 0x10;
            schema += schemaSize(schema);
            break;
        }
        case 6:
        case 7: {
            hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
                                                 (const jj_802A0088::J*)jac, tauD, iterD);
            rhs = *(float*)(schema + 4) * rhs;
            jac += 0x30;
            ((Result*)results)->m_impulse = *impulses++;
            ((Result*)results)->m_rhs = rhs;
            results += stride;
            schema += schemaSize(schema);
            break;
        }
        case 11:
        case 13:
            do {
                hkSimdReal rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                     (const jj_802A021C::J*)jac, dt, iterD);
                ((Result*)results)->m_impulse = *impulses++;
                jac += 0x20;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 5:
        case 10:
            do {
                hkSimdReal rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                     (const jj_802A021C::J*)jac, dt, iterD);
                rhs = *(float*)(schema + 4) * rhs;
                jac += 0x20;
                ((Result*)results)->m_impulse = *impulses++;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 18: {
            hkSimdReal rhs = jj_802A02D8::fn_802A02D8((const jj_802A02D8::B*)accA, (const jj_802A02D8::B*)accB,
                                                 (const jj_802A02D8::C*)jac, tauD, iterD);
            ((Result*)results)->m_impulse = *impulses++;
            jac += 0x40;
            ((Result*)results)->m_rhs = rhs;
            results += stride;
            schema += schemaSize(schema);
            break;
        }
        case 8: {
            // friction pair: the results go to the friction slots of the schema
            Result* r = *(Result**)(schema + 4);
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs8.x, frictionTauD, iterD);
            float s = *(float*)(schema + 0x10);
            jac += 0x60;
            rhs8.mul4(s);
            r->m_impulse = impulses[0];
            r->m_rhs = rhs8.x;
            int st = *(int*)(schema + 0x14);
            schema += 0x18;
            r = (Result*)addByteOffset(r, st);
            r->m_impulse = impulses[1];
            r->m_rhs = rhs8.y;
            impulses += 2;
            break;
        }
        case 9: {
            // friction pair and the angular friction row
            Result* r = *(Result**)(schema + 4);
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs9.x, frictionTauD, iterD);
            float s = *(float*)(schema + 0x10);
            rhs9.mul4(s);
            float rhs2 = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                  (const jj_802A021C::J*)(jac + 0x60), frictionTauD, iterD);
            jac += 0x80;
            rhs2 = *(float*)(schema + 0x10) * rhs2;
            r->m_impulse = impulses[0];
            r->m_rhs = rhs9.x;
            r = (Result*)addByteOffset(r, *(int*)(schema + 0x14));
            r->m_impulse = impulses[1];
            r->m_rhs = rhs9.y;
            r = (Result*)addByteOffset(r, *(int*)(schema + 0x14));
            schema += 0x1C;
            r->m_impulse = impulses[2];
            r->m_rhs = rhs2;
            impulses += 3;
            break;
        }
        case 22: {
            // Stiff spring chain with one linear row per link.
            int i;
            char* j = jac;
            if (results) {
                const hkVelocityAccumulatorOffset* offsets = (const hkVelocityAccumulatorOffset*)(schema + 0x10);
                for (i = 0; i < *(int*)(schema + 4); i++) {
                    hkSimdReal rhs = jj_802A0088::fn_802A0088(
                        (const jj_802A0088::B*)offsets[i].getAccumulator((const u8*)accumulators),
                        (const jj_802A0088::B*)offsets[i + 1].getAccumulator((const u8*)accumulators),
                        (const jj_802A0088::J*)j, dt, iterD);
                    ((Result*)results)->m_impulse = *impulses++;
                    ((Result*)results)->m_rhs = rhs;
                    results += stride;
                    j += 0x30;
                }
            } else {
                impulses += *(int*)(schema + 4);
            }
            jac = (char*)(((u32)(addByteOffset(addByteOffset(jac, *(int*)(schema + 4) * 0x30),
                                               *(int*)(schema + 4) * 0xC) +
                                 (*(int*)(schema + 4) + 1) * 4) + 0xF) & ~0xF);
            schema += schemaSize(schema);
            break;
        }
        case 23: {
            // Ball socket chain with three linear rows per link.
            ang = jac; // MATCH-ONLY: shares the row cursor of case 24
            if (results) {
                const hkVelocityAccumulatorOffset* offsets = (const hkVelocityAccumulatorOffset*)(schema + 0x10);
                exportChainRows(schema, offsets, accumulators, ang, dt, iterD, impulses, results, stride);
            } else {
                impulses += getSocketRows(schema);
            }
            jac = skipSocketBodies(addByteOffset(addByteOffset(jac, getSocketRows(schema) * 0x30),
                                                 getNumLinks(schema) * 0x90),
                                   getNumLinks(schema) + 1);
            schema += schemaSize(schema);
            break;
        }
        case 24: {
            // powered chain: three linear and three angular rows per link, the angular ones clipped by the motors
            for (int i = 0; i < *(int*)(schema + 8); i++) {
                const hkVelocityAccumulatorOffset* offs = (const hkVelocityAccumulatorOffset*)(schema + 0x18);
                const MotorInput* motors = (const MotorInput*)(offs + *(int*)(schema + 8) + 1);
                (*(u8**)(schema + 4))[i] = motors[i].m_flags;
            }
            int n = *(int*)(schema + 8);
            ang = (char*)((Jac1Lin2Ang*)jac + n * 3);
            lin = jac;
            if (results) {
                const hkVelocityAccumulatorOffset* offsets = (const hkVelocityAccumulatorOffset*)(schema + 0x18);
                step = stride * 6;
                rec = 0;
                for (link = 0; link < *(int*)(schema + 8); link++) {
                    a = offsets[link].getAccumulator((const u8*)accumulators);
                    b = offsets[link + 1].getAccumulator((const u8*)accumulators);
                    for (k = 0; k < 3; k++) {
                        hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)a, (const jj_802A0088::B*)b,
                                                             (const jj_802A0088::J*)(lin + k * 0x30), dt, iterD);
                        ((Result*)results)[k].m_impulse = impulses[k];
                        ((Result*)results)[k].m_rhs = rhs;
                        rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)a, (const jj_802A021C::B*)b,
                                                       (const jj_802A021C::J*)(ang + k * 0x20), dt, iterD);
                        ((Result*)results)[k + 3].m_impulse = impulses[k + 3];
                        ((Result*)results)[k + 3].m_rhs = rhs;
                        const MotorInput& motor = getMotor(schema, rec);
                        if (getLimitState(motor.m_flags, k) == 3) {
                            const MotorEntry& mk = motor.m_entries[k];
                            float angularInvMass = ((const float*)addByteOffset(ang, k * 0x20))[3];
                            const float limitRatio = mk.m_maxImpulse / angularInvMass;
                            float lim = motorFactor * (limitRatio * info.m_unk124 / mk.m_unk10);
                            rhs = rhs > lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                        if (getLimitState(motor.m_flags, k) == 1) {
                            const MotorEntry& mk = motor.m_entries[k];
                            float angularInvMass = ((const float*)addByteOffset(ang, k * 0x20))[3];
                            const float limitRatio = mk.m_minImpulse / angularInvMass;
                            float lim = motorFactor * (limitRatio * info.m_unk124 / mk.m_unk10);
                            rhs = rhs < lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                    }
                    impulses += 6;
                    lin += 0x90;
                    ang += 0x60;
                    rec += sizeof(MotorInput);
                    results += step;
                }
            } else {
                impulses += n * 6;
            }
            jac = skipPoweredBodies(
                      skipPoweredMatrices(
                          skipPoweredAngulars(addByteOffset(jac, getPoweredLinearSize(schema)), getPoweredRows(schema)),
                          getNumMotorLinks(schema)),
                      getNumMotorLinks(schema) + 1) +
                  getNumMotorLinks(schema) * 0x20;
            schema += schemaSize(schema);
            break;
        }
        case 16:
            jac += 0x20;
            schema += schemaSize(schema);
            break;
        case 2:
            schema += schemaSize(schema);
            break;
        case 21:
            schema += *(int*)(schema + 4);
            break;
        case 0:
            return;
        }
    }
}
#undef EXP_A
#undef EXP_B
}

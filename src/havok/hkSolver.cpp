// TODO: clean up - raw offset accesses kept to get a match; define the struct with named fields and replace the *(T*)(p + 0x..) casts with readable member accesses
// Havok translation unit hkSolver.o (main.dol 0x80296734-0x8029F098).
// Not yet decompiled. Functions in address order:
//   0x80296734     4  hkSolveUpload
//   0x80296738     4  hkDebugPrintfAccumulators
//   0x8029673C  1948  hkSolver_solveStiffSpringChain
//   0x80296ED8     8  hkAddByteOffset<17hkJacobianElement>
//   0x80296EE0    12  getAccumulator
//   0x80296EEC     4  loadVelocityAccumulators
//   0x80296EF0  1364  getLinearDv0UserTau
//   0x80297444    68  add4
//   0x80297488    12  __cl
//   0x80297494     4  popVelocityAccumulators
//   0x80297498   648  applyImpulse
//   0x80297720    52  setMul4
//   0x80297754     4  storeVelocityAccumulators
//   0x80297758   828  hkSolver_solveBallAndSocketChain
//   0x80297A94     8  getAccumulatorOffsetsBase
//   0x80297A9C    24  getMatrixBuffer
//   0x80297AB4    32  getTempBuffer
//   0x80297AD4   108  _setMul3
//   0x80297B40    12  getSimdAt
//   0x80297B4C  1604  hkSolver_solvePoweredChain
//   0x80298190     8  __ct
//   0x80298198    24  getAngularJacobians
//   0x802981B0     8  getAccumulatorOffsetsBase
//   0x802981B8    32  getMatrixBuffer
//   0x802981D8    20  getChildConstraintStatusBase
//   0x802981EC    40  getTempBuffer
//   0x80298214    52  getVelocityBuffer
//   0x80298248     8  getAngularRhs
//   0x80298250     8  setAngularRhs
//   0x80298258     8  __opi
//   0x80298260    20  getState
//   0x80298274    40  setZero8
//   0x8029829C   620  _setMul6
//   0x80298508   132  setSub8
//   0x8029858C   424  applyAngularImpulse
//   0x80298734     8  __as
//   0x8029873C     8  __as
//   0x80298744     8  __as
//   0x8029874C     8  __as
//   0x80298754     8  __as
//   0x8029875C     8  __as
//   0x80298764     8  __as
//   0x8029876C     8  __as
//   0x80298774     8  __as
//   0x8029877C     8  __opP14hk2AngJacobian
//   0x80298784     8  __opP26hk3dAngularMotorSolverInfo
//   0x8029878C     8  __opP9hkVector8
//   0x80298794     8  __opP30hkConstraintChainMatrix6Triple
//   0x8029879C     8  __opP27hkVelocityAccumulatorOffset
//   0x802987A4     8  __opP18hk1Lin2AngJacobian
//   0x802987AC  1788  hkSolveStepJacobians
//   0x80298EA8     4  loadFixedRegisters
//   0x80298EAC  2324  stepJacobian
//   0x802997C0    12  getSchemaType
//   0x802997CC     4  prefetchVelocityAccumulators
//   0x802997D0    12  getBodyA
//   0x802997DC    12  getBodyB
//   0x802997E8    12  getJacobian
//   0x802997F4     8  hkAddByteOffset<16hkJacobianSchema>
//   0x802997FC    12  getSchemaSize
//   0x80299808  1020  solveSingleContact
//   0x80299C04    12  next
//   0x80299C10  2736  solvePairContact
//   0x8029A6C0  2248  solve3dFriction
//   0x8029AF88    12  next
//   0x8029AF94  1804  solve2dFriction
//   0x8029B6A0     4  as2Ang
//   0x8029B6A4   624  solve1dAngFriction
//   0x8029B914  1440  solve1dAngLimits
//   0x8029BEB4  1160  solve1dAngularMotor
//   0x8029C33C   664  solve1dAngular
//   0x8029C5D4   984  solve1dBilateral
//   0x8029C9AC  1764  solve1dBilateralUserTau
//   0x8029D090   984  solve1dFriction
//   0x8029D468  1524  solve1dLinLimits
//   0x8029DA5C  1868  solve1dLinearMotor
//   0x8029E1A8  1204  solvePulley
//   0x8029E65C    12  next
//   0x8029E668     8  getSumLinearVel
//   0x8029E670     8  hkAddByteOffset<20hkJacobianGotoSchema>
//   0x8029E678     4  storeDelayedResult
//   0x8029E67C    44  getEnd
//   0x8029E6A8    44  getEnd
//   0x8029E6D4    60  getEnd
//   0x8029E710   416  hkSolveConstraints
//   0x8029E8B0   232  applyVelField
//   0x8029E998     4  

// BYTES: hkSolver's weak out-of-line hkVector4::_setMul3 is emitted by solver functions that are not decompiled
// yet, so it is defined below as a plain function instead of using the header inline.
#define HK_VECTOR4_OUTLINE_SETMUL3
#include <havok/hkSolver.h>
#include <havok/hkPadSpu.h>
#include <havok/hkJacobianSchema.h>
#include <havok/hkJacobianPairContactSchema.h>
#include <havok/hkJacobianHeaderSchema.h>
#include <havok/hkJacobianBuilder.h>
#include <havok/hkJacobianElement.h>
#include <havok/hkJacobianBallSocketChainSchema.h>
#include <havok/hkJacobianPoweredChainSchema.h>
#include <havok/hkJacobianStiffSpringChainSchema.h>
#include <havok/hkVelocityAccumulatorOffset.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkRotation.h>
#include <havok/hk1Lin2AngJacobian.h>
#include <havok/hk2Lin2AngJacobian.h>
#include <havok/hk2AngJacobian.h>
#include <havok/hk3dAngularMotorSolverInfo.h>
#include <havok/hkChainSolverInfo.h>
#include <havok/hkVector8.h>
#include <havok/hkMatrix6.h>
#include <havok/hkVector4.h>
#include <types.h>

void hkSolver::hkSolveUpload() {}

void hkDebugPrintfAccumulators(int step, const hkSolverInfo& info, hkVelocityAccumulator* accumulators) {}

u8* hkVelocityAccumulatorOffset::getAccumulator(u8* base) const {
    return base + m_offset;
}

void hkSolver::loadVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b) {}

void hkSolver::popVelocityAccumulators() {}

void hkSolver::storeVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b) {}

// Pointer plus a byte offset (map name hkAddByteOffset).
// MATCH-ONLY: the reference parameters (hkSolveStepJacobians below keeps the offset of every step in a register).
template <class T>
static inline T* hkAddByteOffset(T* const& base, const int& offset) {
    return (T*)((char*)base + offset);
}

u8* hkJacobianBallSocketChainSchema::getAccumulatorOffsetsBase() const {
    return (u8*)this + 0x10;
}

u8* hkJacobianBallSocketChainSchema::getMatrixBuffer(u8* base) const {
    return hkAddByteOffset(base, ((m_numChains << 2) - m_numChains) * 0x30);
}

u8* hkJacobianBallSocketChainSchema::getTempBuffer(u8* base) const {
    return hkAddByteOffset(getMatrixBuffer(base), m_numChains * 0x90);
}

hkChainSolverInfo::hkChainSolverInfo(u32 v) {
    m_word00 = v;
}

u8* hkJacobianPoweredChainSchema::getAngularJacobians(u8* base) const {
    return hkAddByteOffset(base, ((m_numChains << 2) - m_numChains) * 0x30);
}

u8* hkJacobianPoweredChainSchema::getAccumulatorOffsetsBase() const {
    return (u8*)this + 0x18;
}

u8* hkJacobianPoweredChainSchema::getMatrixBuffer(u8* base) const {
    int n = m_numChains;
    return hkAddByteOffset(getAngularJacobians(base), ((n << 2) - n) * 0x20);
}

u8* hkJacobianPoweredChainSchema::getChildConstraintStatusBase() const {
    return (u8*)this + m_numChains * 4 + 0x1C;
}

u8* hkJacobianPoweredChainSchema::getTempBuffer(u8* base) const {
    return hkAddByteOffset(hkAddByteOffset(getAngularJacobians(base), ((m_numChains << 2) - m_numChains) * 0x20),
                           m_numChains * 0x3C0);
}

u8* hkJacobianPoweredChainSchema::getVelocityBuffer(u8* base) const {
    return hkAddByteOffset(hkAddByteOffset(getMatrixBuffer(base), m_numChains * 0x3C0), (m_numChains + 1) * 0x20);
}

float hk2AngJacobian::getAngularRhs() const {
    return *(float*)((u8*)this + 0x1C);
}

void hk2AngJacobian::setAngularRhs(float f) {
    *(float*)((u8*)this + 0x1C) = f;
}

int hk3dAngularMotorSolverInfo::getState(int index) const {
    return (m_states >> (index << 1)) & 3;
}

void hkSolver::storeDelayedResult(int result) {}

void hkSolver::prefetchVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b) {}

void hkSolver::loadFixedRegisters() {}

hkJacobianElement* hkJacobianElement::as2Ang() {
    return this;
}

// MATCH-ONLY: Keep byte counts separate from the region pointers in these three
// layouts. When inlined into the stepper, they compete with the result stride.
u8* hkJacobianBallSocketChainSchema::getEnd(u8* base) const {
    const u32 linearRows = (m_numChains << 2) - m_numChains;
    const u32 linearBytes = linearRows * 0x30;
    u8* matrix = base + linearBytes;
    u8* temp = matrix + m_numChains * 0x90;
    return temp + (m_numChains + 1) * 0x10;
}

u8* hkJacobianPoweredChainSchema::getEnd(u8* base) const {
    // MATCH-ONLY: Declare the two cursors before the sizes so they share r6 in the stepper.
    // The count references keep the row and body counts in r3 and r4 through the size calculations.
    u8* angular;
    u8* matrix;

    const u32 n = m_numChains;
    const u32 matrixBytes = n * 0x3C0;
    const u32& numBodies = n + 1;
    const u32 tempBytes = numBodies * 0x20;
    const u32& linearRows = (n << 2) - n;
    const u32 angularBytes = linearRows * 0x20;
    const u32 velocityBytes = n * 0x20;
    const u32 linearBytes = linearRows * 0x30;

    angular = base + linearBytes;
    matrix = angular + angularBytes;
    u8* temp = matrix + matrixBytes;
    u8* velocity = temp + tempBytes;
    return velocity + velocityBytes;
}

u8* hkJacobianStiffSpringChainSchema::getEnd(u8* base) const {
    const u32 linearBytes = m_numChains * 0x30;
    const u32 matrixBytes = m_numChains * 0xC;
    u8* matrix = base + linearBytes;
    u8* temp = matrix + matrixBytes;
    u8* end = temp + (m_numChains + 1) * 4;
    return (u8*)(((u32)end + 0xF) & ~0xF);
}

s32 hkJacobianSchema::getSchemaType() const {
    return (s32)m_tag >> 24;
}

u32 hkJacobianSchema::getSchemaSize() const {
    return m_tag & 0xFFFF;
}

u8* hkJacobianHeaderSchema::getBodyA(u8* base) const {
    return base + unk08;
}

u8* hkJacobianHeaderSchema::getBodyB(u8* base) const {
    return base + unk0C;
}

u8* hkJacobianHeaderSchema::getJacobian(u8* base) const {
    return base + unk04;
}

hk1Lin2AngJacobian* hk1Lin2AngJacobian::next(int n) const {
    return (hk1Lin2AngJacobian*)((u8*)this + n * 0x30);
}

hk2Lin2AngJacobian* hk2Lin2AngJacobian::next(int n) const {
    return (hk2Lin2AngJacobian*)((u8*)this + n * 0x40);
}

hk2AngJacobian* hk2AngJacobian::next(int n) const {
    return (hk2AngJacobian*)((u8*)this + n * 0x20);
}

hkVector4* hkVelocityAccumulator::getSumLinearVel() {
    return (hkVector4*)((u8*)this + 0x40);
}

void hkVector8::setZero8() {
    m_v[3] = 0.0f;
    m_v[2] = 0.0f;
    m_v[1] = 0.0f;
    m_v[0] = 0.0f;
    m_v[7] = 0.0f;
    m_v[6] = 0.0f;
    m_v[5] = 0.0f;
    m_v[4] = 0.0f;
}

// Out-of-line copy of hkVector8::_setMul6 (6x6 block matrix times an 8-vector; the w lanes come out 0).
static inline void hkSolver_mul3(hkVector4& out, const hkMatrix3& m, const hkVector4& v) {
    hkSimdReal vx = v.x;
    hkSimdReal vy = v.y;
    hkSimdReal vz = v.z;
    out.x = vx * m.m_col0(0) + vy * m.m_col1(0) + vz * m.m_col2(0);
    out.y = vx * m.m_col0(1) + vy * m.m_col1(1) + vz * m.m_col2(1);
    out.z = vx * m.m_col0(2) + vy * m.m_col1(2) + vz * m.m_col2(2);
    out.w = 0.0f;
}

extern "C" void fn_8029829C(hkVector8* out, const hkMatrix6* m, const hkVector8* v) {
    const hkVector4& vlo = *(const hkVector4*)&v->m_v[0];
    const hkVector4& vhi = *(const hkVector4*)&v->m_v[4];
    hkVector4& lo = *(hkVector4*)&out->m_v[0];
    hkVector4& hi = *(hkVector4*)&out->m_v[4];
    hkVector4 tmp[2];
    hkSolver_mul3(tmp[0], m->m_m[0][0], vlo);
    hkSolver_mul3(lo, m->m_m[0][1], vhi);
    hkSolver_mul3(tmp[1], m->m_m[1][0], vlo);
    hkSolver_mul3(hi, m->m_m[1][1], vhi);
    lo.add4(tmp[0]);
    hi.add4(tmp[1]);
}

void hkVector8::setSub8(const hkVector8& a, const hkVector8& b) {
    m_v[0] = a.m_v[0] - b.m_v[0];
    m_v[1] = a.m_v[1] - b.m_v[1];
    m_v[2] = a.m_v[2] - b.m_v[2];
    m_v[3] = a.m_v[3] - b.m_v[3];
    m_v[4] = a.m_v[4] - b.m_v[4];
    m_v[5] = a.m_v[5] - b.m_v[5];
    m_v[6] = a.m_v[6] - b.m_v[6];
    m_v[7] = a.m_v[7] - b.m_v[7];
}

// Column-major product: this = m.col0 * v.x + m.col1 * v.y + m.col2 * v.z (columns are 0x10 apart).
void hkVector4::_setMul3(const hkRotation& m, const hkVector4& v) {
    hkReal vx = v.x;
    hkReal vy = v.y;
    hkReal vz = v.z;
    x = vx * m.m_col0.x + vy * m.m_col1.x + vz * m.m_col2.x;
    y = vx * m.m_col0.y + vy * m.m_col1.y + vz * m.m_col2.y;
    z = vx * m.m_col0.z + vy * m.m_col1.z + vz * m.m_col2.z;
    w = 0.0f;
}

void hkSolver::applyVelField(hkVector4* vel, u8* rec) {
    hkVelocityAccumulator* row = (hkVelocityAccumulator*)rec;
    // MATCH-ONLY: every lane keeps its own field and accumulator value; the declaration order gives the registers.
    hkReal vw, vz, vy, vx;
    hkReal aw, az, ay, ax;
    hkSimdReal zero = 0.0f;
    for (;;) {
        switch (row->m_type) {
            case 1:
                row->unk40.w = zero;
                row->unk40.z = zero;
                row->unk40.y = zero;
                row->unk40.x = zero;
                row->unk50.w = zero;
                row->unk50.z = zero;
                row->unk50.y = zero;
                row->unk50.x = zero;
                ++row;
                break;
            case 0:
                do {
                    row->unk40.w = zero;
                    vx = vel->x;
                    row->unk40.z = zero;
                    vy = vel->y;
                    row->unk40.y = zero;
                    vz = vel->z;
                    row->unk40.x = zero;
                    vw = vel->w;
                    row->unk50.w = zero;
                    row->unk50.z = zero;
                    row->unk50.y = zero;
                    row->unk50.x = zero;
                    ax = row->m_linearVel.x;
                    vx = ax + vx;
                    row->m_linearVel.x = vx;
                    ay = row->m_linearVel.y;
                    vy = ay + vy;
                    row->m_linearVel.y = vy;
                    az = row->m_linearVel.z;
                    vz = az + vz;
                    row->m_linearVel.z = vz;
                    aw = row->m_linearVel.w;
                    vw = aw + vw;
                    row->m_linearVel.w = vw;
                    ++row;
                } while (hkBool(row->m_type == 0));
                break;
            case 2:
                return;
            default:
                *(int*)0 = 0;
                break;
        }
    }
}

// HYPOTHESIS: applyAngularImpulse as an inline: one angular row's impulse on both bodies.
static inline void hkSolver_applyAngularImpulse(hkReal impulse, const hkVector4* angular, hkVelocityAccumulator* a,
                                                hkVelocityAccumulator* b, hkReal* sum) {
    hkVector4 db;
    hkVector4 da;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    da.setMul4(da, angular[0]);
    db.setMul4(db, angular[1]);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    hkReal total = *sum;
    total += impulse;
    *sum = total;
}

void hkSolver::applyAngularImpulse(hkReal impulse, const hkVector8* jac, hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum) {
    hkSolver_applyAngularImpulse(impulse, (const hkVector4*)jac->m_v, a, b, sum);
}

// Function bodies below are taken from https://github.com/jj-link/brawl.

extern "C" int fn_80296ED8(int arg0, int arg1) {
    return arg0 + arg1;
}

extern "C" const hkReal* fn_80297488(const hkReal* v, int i) {
    return v + i;
}

extern "C" float fn_80297B40(float* table, int index)
{
    return table[index];
}

extern "C" int fn_802997F4(int arg0, int arg1) {
    return arg0 + arg1;
}

// Unnamed static flag (lbl_805A0EF8); initialised through hkBool(bool) so the TU gets a __sinit.
// HYPOTHESIS: a debug/config switch of the unit; nothing in the written code reads it yet.
static hkBool s_hkSolver_unk(false);

// Per-step state handed to the jacobian stepper: the step index and a factor that is 1 on the first micro step
// and 0 after it. HYPOTHESIS: the names.
struct hkSolverStepTemp {
    int m_step;                     // 0x00
    hkPadSpu<hkReal> m_firstFactor; // 0x04
};
extern "C" int fn_80298EAC(const hkSolverInfo& info, hkSolverStepTemp& temp, char* schema, u8* base,
                           u8* jacobians, hkReal* sum);
extern "C" void fn_8029E99C(const hkSolverInfo& info, hkVector4* velField, int lastStep, hkVector4* damping,
                            hkVelocityAccumulator* accumulators);
extern "C" bool fn_8029F0C8(int product);

// Row solvers dispatched by the stepper (map names hkSolver__solve*); the 1d rows get the solver temp and the schema,
// the contact / friction / pulley rows only the schema. The last argument is the stepper's delayed result.
extern "C" void fn_80299808(const hkSolverInfo& info, void* temp, void* unk, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_80299C10(const hkSolverInfo& info, const hkJacobianPairContactSchema& schema, const void* jac,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029A6C0(const hkSolverInfo& info, void* schema, const void* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029AF94(const hkSolverInfo& info, void* schema, const void* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029B6A4(const hkSolverInfo& info, void* temp, hkReal* fr, const hkVector8* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029B914(const hkSolverInfo& info, void* temp, void* schema, void* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
struct hkSolverMotorSchema;
extern "C" void fn_8029BEB4(const hkSolverInfo& info, hkSolverStepTemp& temp, hkSolverMotorSchema& schema, hkVector4* angular,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029C33C(const hkSolverInfo& info, void* temp, void* unk, hkVector8* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029C5D4(const hkSolverInfo& info, void* temp, void* unk, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029C9AC(const hkSolverInfo& info, void* temp, const hkReal* schema, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029D090(const hkSolverInfo& info, void* temp, hkReal* fr, hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029D468(const hkSolverInfo& info, void* temp, hkReal* fr, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
struct hkSolverMotorSchema;
extern "C" void fn_8029DA5C(const hkSolverInfo& info, void* temp, hkSolverMotorSchema* schema, hkVector4* jac,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029E1A8(const hkSolverInfo& info, void* schema, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed);
extern "C" void fn_8029673C(const hkSolverInfo& info, hkSolverStepTemp& temp, void* accumulators, void* schema,
                            hkJacobianElement* jac, hkReal* sum);
extern "C" void fn_80297758(const hkSolverInfo& info, hkSolverStepTemp& temp, u8* accumulators,
                            hkJacobianBallSocketChainSchema* schema, hkJacobianElement* element,
                            hkReal* impulses);
extern "C" void fn_80297B4C(const hkSolverInfo& info, hkSolverStepTemp& temp, u8* accumulators,
                            const hkJacobianPoweredChainSchema* schema, hkJacobianElement* element,
                            hkReal* impulses);

extern "C" int fn_80298258(const int* p);
extern "C" void fn_80297720(float* out, const float* v, float s);
extern "C" void add4__9hkVector4FRC9hkVector4(float* a, const float* b);
extern "C" char* fn_8029E670(char* p, int offset);

#define HK_SCHEMA(s) ((hkJacobianSchema*)(s))
#define HK_NEXT_SCHEMA(s) ((char*)fn_802997F4((int)(s), HK_SCHEMA(s)->getSchemaSize()))

// Map name hkSolver__hkSolveStepJacobians: the stepper with everything inlined, for a single step (step 0).
// The inputs are raw regions of hkConstraintSolverResources. The result cursor advances by one hkReal
// per solver result. Keeping the switch here preserves the case 0 branch to the epilogue.
extern "C" void fn_802987AC(const hkSolverInfo* solverInfo, char* schemas, char* accumulators,
                            char* jacobianBuffer, char* results) {
    hkSolverStepTemp temp;
    temp.m_firstFactor.m_value = 0.0f;
    temp.m_step = 0;
    hkReal* sum = (hkReal*)results;
    hkJacobianElement* jac;
    char* schema = schemas;
    hkVelocityAccumulator* b;
    hkVelocityAccumulator* a;
    int delayed = 0;

    goto header;
    for (;;) {
        switch (HK_SCHEMA(schema)->getSchemaType()) {
        case 1:
        case1:
            hkSolver::prefetchVelocityAccumulators(
                (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyA((u8*)accumulators),
                (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyB((u8*)accumulators));
            hkSolver::storeVelocityAccumulators(a, b);
        header:
            a = (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyA((u8*)accumulators);
            b = (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyB((u8*)accumulators);
            hkSolver::loadVelocityAccumulators(a, b);
            jac = (hkJacobianElement*)((hkJacobianHeaderSchema*)schema)->getJacobian((u8*)jacobianBuffer);
            schema += 0x18;
            break;
        case 19:
            schema = HK_NEXT_SCHEMA(schema);
            break;
        case 3:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_80299808(*solverInfo, &temp, schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 4;
            } while (HK_SCHEMA(schema)->getSchemaType() == 3);
            break;
        case 4: {
            hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
            fn_80299C10(*solverInfo, *(const hkJacobianPairContactSchema*)schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            schema += 8;
            sum += 2;
            if (HK_SCHEMA(schema)->getSchemaType() != 4) {
                break;
            }
            j = (hk1Lin2AngJacobian*)jac;
            fn_80299C10(*solverInfo, *(const hkJacobianPairContactSchema*)schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            schema += 8;
            sum += 2;
            if (HK_SCHEMA(schema)->getSchemaType() != 9) {
                break;
            }
        }
        case 9:
            fn_8029A6C0(*solverInfo, schema, jac, a, b, sum, &delayed);
            sum += 3;
            jac = (hkJacobianElement*)((hk2AngJacobian*)((u8*)jac + 0x60))->next(1);
            {
                int t = HK_SCHEMA(schema + 0x1C)->getSchemaType();
                schema += 0x1C;
                if (t == 1) {
                    goto case1;
                }
            }
            break;
        case 8: {
            hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
            fn_8029AF94(*solverInfo, schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            sum += 2;
            {
                int t = HK_SCHEMA(schema + 0x18)->getSchemaType();
                schema += 0x18;
                if (t == 1) {
                    goto case1;
                }
            }
            break;
        }
        case 10:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029B6A4(*solverInfo, &temp, (hkReal*)schema, (hkVector8*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0xC;
            } while (HK_SCHEMA(schema)->getSchemaType() == 10);
            break;
        case 11:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029B914(*solverInfo, &temp, schema, j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0x10;
            } while (HK_SCHEMA(schema)->getSchemaType() == 11);
            break;
        case 5:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029BEB4(*solverInfo, temp, *(hkSolverMotorSchema*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0x1C;
            } while (HK_SCHEMA(schema)->getSchemaType() == 5);
            break;
        case 13:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029C33C(*solverInfo, &temp, schema, (hkVector8*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 4;
            } while (HK_SCHEMA(schema)->getSchemaType() == 13);
            break;
        case 14:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_8029C5D4(*solverInfo, &temp, schema, (const hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 4;
            } while (HK_SCHEMA(schema)->getSchemaType() == 14);
            break;
        case 15:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_8029C9AC(*solverInfo, &temp, (const hkReal*)schema, (const hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0xC;
            } while (HK_SCHEMA(schema)->getSchemaType() == 15);
            break;
        case 7:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_8029D090(*solverInfo, &temp, (hkReal*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0xC;
            } while (HK_SCHEMA(schema)->getSchemaType() == 7);
            break;
        case 12:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_8029D468(*solverInfo, &temp, (hkReal*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0xC;
            } while (HK_SCHEMA(schema)->getSchemaType() == 12);
            break;
        case 6:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac;
                fn_8029DA5C(*solverInfo, &temp, (hkSolverMotorSchema*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                schema += 0x1C;
            } while (HK_SCHEMA(schema)->getSchemaType() == 6);
            break;
        case 18:
            fn_8029E1A8(*solverInfo, schema, (const hkVector4*)jac, a, b, sum, &delayed);
            jac = (hkJacobianElement*)((hk2Lin2AngJacobian*)jac)->next(1);
            sum += 1;
            schema += 0xC;
            break;
        case 16:
            hkSolver::storeVelocityAccumulators(a, b);
            a->unk30 = ((hkVector4*)jac)[0];
            b->unk30 = ((hkVector4*)jac)[1];
            jac = (hkJacobianElement*)((u8*)jac + 0x20);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 17: {
            hkSolver::storeVelocityAccumulators(a, b);
            struct {
                float x, y, z, w;
            } __attribute__((aligned(16))) dv;
            hkSimdReal factor =
                *fn_80297488(&solverInfo->m_integrateVelocityFactor.x, 0) * (hkReal)fn_80298258(&temp.m_step);
            fn_80297720(&dv.x, (const float*)jac, factor);
            add4__9hkVector4FRC9hkVector4(&a->m_linearVel.x, (const float*)jac);
            add4__9hkVector4FRC9hkVector4(&a->m_linearVel.x, &dv.x);
            add4__9hkVector4FRC9hkVector4(&a->getSumLinearVel()->x, &dv.x);
            jac = (hkJacobianElement*)fn_80296ED8((int)jac, 0x10);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        }
        case 2:
            schema = HK_NEXT_SCHEMA(schema);
            break;
        case 21:
            schema = fn_8029E670(schema, *(int*)(schema + 4));
            break;
        case 0:
            hkSolver::storeDelayedResult(delayed);
            hkSolver::storeVelocityAccumulators(a, b);
            return;
        case 22:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_8029673C(*solverInfo, temp, accumulators, schema, jac, sum);
            {
                int n = ((const hkJacobianStiffSpringChainSchema*)schema)->m_numChains;
                sum += n;
                hkJacobianElement* end =
                    (hkJacobianElement*)((const hkJacobianStiffSpringChainSchema*)schema)->getEnd((u8*)jac);
                schema = HK_NEXT_SCHEMA(schema);
                jac = end;
            }
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 23:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_80297758(*solverInfo, temp, (u8*)accumulators, (hkJacobianBallSocketChainSchema*)schema, jac, sum);
            {
                hkJacobianElement* end =
                    (hkJacobianElement*)((const hkJacobianBallSocketChainSchema*)schema)->getEnd((u8*)jac);
                int n = ((const hkJacobianBallSocketChainSchema*)schema)->m_numChains;
                sum += n * 3;
                schema = HK_NEXT_SCHEMA(schema);
                jac = end;
            }
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 24:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_80297B4C(*solverInfo, temp, (u8*)accumulators, (const hkJacobianPoweredChainSchema*)schema, jac, sum);
            {
                const hkJacobianPoweredChainSchema* chain = (const hkJacobianPoweredChainSchema*)schema;
                // MATCH-ONLY: Keep the six-result stride in r0 across the first two cursor advances.
                const int& numResults = int(chain->m_numChains) * 6;
                hkJacobianElement* end = (hkJacobianElement*)chain->getEnd((u8*)jac);
                sum += numResults;
                schema = HK_NEXT_SCHEMA(schema);
                jac = end;
            }
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        default:
            *(int*)0 = 0;
            return;
        }
    }
}

// Map name hkSolver__stepJacobian: one pass over the schema stream. Header schemas switch the body pair (storing the
// previous pair's velocities), every row schema runs its solver and advances the Jacobian and result pointers.
// TODO: clean up (draft): the chain solvers and this stepper are built without inlining.
#pragma push
#pragma dont_inline on
extern "C" int fn_80298EAC(const hkSolverInfo& info, hkSolverStepTemp& temp, char* schemas, u8* base,
                           u8* jacobians, hkReal* sum) {
    hkVelocityAccumulator* a;
    hkVelocityAccumulator* b;
    char* schema = schemas;
    int delayed = 0;
    hkJacobianElement* jac;
    goto header;
    for (;;) {
        switch (HK_SCHEMA(schema)->getSchemaType()) {
        case 1:
        case1:
            hkSolver::prefetchVelocityAccumulators(
                (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyA(base),
                (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyB(base));
            hkSolver::storeVelocityAccumulators(a, b);
        header:
            a = (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyA(base);
            b = (hkVelocityAccumulator*)((hkJacobianHeaderSchema*)schema)->getBodyB(base);
            hkSolver::loadVelocityAccumulators(a, b);
            jac = (hkJacobianElement*)((hkJacobianHeaderSchema*)schema)->getJacobian(jacobians);
            schema += 0x18;
            break;
        case 19:
            schema = HK_NEXT_SCHEMA(schema);
            break;
        case 3:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_80299808(info, &temp, schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 4)->getSchemaType();
                schema += 4;
                if (t != 3) {
                    break;
                }
            } while (true);
            break;
        case 4: {
            hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
            fn_80299C10(info, *(const hkJacobianPairContactSchema*)schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            schema += 8;
            sum += 2;
            if (HK_SCHEMA(schema)->getSchemaType() != 4) {
                break;
            }
            j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
            fn_80299C10(info, *(const hkJacobianPairContactSchema*)schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            schema += 8;
            sum += 2;
            if (HK_SCHEMA(schema)->getSchemaType() != 9) {
                break;
            }
        }
        case 9:
            fn_8029A6C0(info, schema, jac, a, b, sum, &delayed);
            jac = (hkJacobianElement*)((hk2AngJacobian*)((u8*)jac + 0x60))->next(1);
            sum += 3;
            {
                int t = HK_SCHEMA(schema + 0x1C)->getSchemaType();
                schema += 0x1C;
                if (t == 1) {
                    goto case1;
                }
            }
            break;
        case 8: {
            hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
            fn_8029AF94(info, schema, j, a, b, sum, &delayed);
            jac = (hkJacobianElement*)j->next(2);
            sum += 2;
            {
                int t = HK_SCHEMA(schema + 0x18)->getSchemaType();
                schema += 0x18;
                if (t == 1) {
                    goto case1;
                }
            }
            break;
        }
        case 10:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029B6A4(info, &temp, (hkReal*)schema, (hkVector8*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0xC)->getSchemaType();
                schema += 0xC;
                if (t != 10) {
                    break;
                }
            } while (true);
            break;
        case 11:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029B914(info, &temp, schema, j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0x10)->getSchemaType();
                schema += 0x10;
                if (t != 11) {
                    break;
                }
            } while (true);
            break;
        case 5:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029BEB4(info, temp, *(hkSolverMotorSchema*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0x1C)->getSchemaType();
                schema += 0x1C;
                if (t != 5) {
                    break;
                }
            } while (true);
            break;
        case 13:
            do {
                hk2AngJacobian* j = (hk2AngJacobian*)jac->as2Ang();
                fn_8029C33C(info, &temp, schema, (hkVector8*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 4)->getSchemaType();
                schema += 4;
                if (t != 13) {
                    break;
                }
            } while (true);
            break;
        case 14:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_8029C5D4(info, &temp, schema, (const hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 4)->getSchemaType();
                schema += 4;
                if (t != 14) {
                    break;
                }
            } while (true);
            break;
        case 15:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_8029C9AC(info, &temp, (const hkReal*)schema, (const hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0xC)->getSchemaType();
                schema += 0xC;
                if (t != 15) {
                    break;
                }
            } while (true);
            break;
        case 7:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_8029D090(info, &temp, (hkReal*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0xC)->getSchemaType();
                schema += 0xC;
                if (t != 7) {
                    break;
                }
            } while (true);
            break;
        case 12:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_8029D468(info, &temp, (hkReal*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0xC)->getSchemaType();
                schema += 0xC;
                if (t != 12) {
                    break;
                }
            } while (true);
            break;
        case 6:
            do {
                hk1Lin2AngJacobian* j = (hk1Lin2AngJacobian*)jac->as1Lin2Ang();
                fn_8029DA5C(info, &temp, (hkSolverMotorSchema*)schema, (hkVector4*)j, a, b, sum, &delayed);
                jac = (hkJacobianElement*)j->next(1);
                sum += 1;
                int t = HK_SCHEMA(schema + 0x1C)->getSchemaType();
                schema += 0x1C;
                if (t != 6) {
                    break;
                }
            } while (true);
            break;
        case 18:
            fn_8029E1A8(info, schema, (const hkVector4*)jac, a, b, sum, &delayed);
            jac = (hkJacobianElement*)((hk2Lin2AngJacobian*)jac)->next(1);
            sum += 1;
            schema += 0xC;
            break;
        case 16:
            hkSolver::storeVelocityAccumulators(a, b);
            a->unk30 = ((hkVector4*)jac)[0];
            b->unk30 = ((hkVector4*)jac)[1];
            jac = (hkJacobianElement*)((u8*)jac + 0x20);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 17: {
            hkSolver::storeVelocityAccumulators(a, b);
            struct {
                float x, y, z, w;
            } __attribute__((aligned(16))) dv;
            fn_80297720(&dv.x, (const float*)jac, *fn_80297488(&info.m_integrateVelocityFactor.x, 0) * (hkReal)fn_80298258(&temp.m_step));
            add4__9hkVector4FRC9hkVector4(&a->m_linearVel.x, (const float*)jac);
            add4__9hkVector4FRC9hkVector4(&a->m_linearVel.x, &dv.x);
            add4__9hkVector4FRC9hkVector4(&a->getSumLinearVel()->x, &dv.x);
            jac = (hkJacobianElement*)fn_80296ED8((int)jac, 0x10);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        }
        case 2:
            schema = HK_NEXT_SCHEMA(schema);
            break;
        case 21:
            schema = fn_8029E670(schema, *(int*)(schema + 4));
            break;
        case 0:
            hkSolver::storeDelayedResult(delayed);
            hkSolver::storeVelocityAccumulators(a, b);
            return 0;
        case 22:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_8029673C(info, temp, base, schema, jac, sum);
            sum += ((hkJacobianStiffSpringChainSchema*)schema)->m_numChains;
            jac = (hkJacobianElement*)((hkJacobianStiffSpringChainSchema*)schema)->getEnd((u8*)jac);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 23:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_80297758(info, temp, base, (hkJacobianBallSocketChainSchema*)schema, jac, sum);
            sum += ((hkJacobianBallSocketChainSchema*)schema)->m_numChains * 3;
            jac = (hkJacobianElement*)((hkJacobianBallSocketChainSchema*)schema)->getEnd((u8*)jac);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        case 24:
            hkSolver::storeVelocityAccumulators(a, b);
            fn_80297B4C(info, temp, base, (const hkJacobianPoweredChainSchema*)schema, jac, sum);
            sum += ((hkJacobianPoweredChainSchema*)schema)->m_numChains * 6;
            jac = (hkJacobianElement*)((hkJacobianPoweredChainSchema*)schema)->getEnd((u8*)jac);
            schema = HK_NEXT_SCHEMA(schema);
            hkSolver::loadFixedRegisters();
            hkSolver::loadVelocityAccumulators(a, b);
            break;
        default:
            *(int*)0 = 0;
            return 0;
        }
    }
}
#pragma pop
#undef HK_SCHEMA
#undef HK_NEXT_SCHEMA

// Runs the solver: the velocity field once, then for each step its micro steps over the jacobians and the
// integration of the accumulators. Fails (0) when the product check (processFlyingColors) fails on first use.
// TODO: clean up: the callees keep their fn_ names; the velocity field is copied as two doubles.
extern "C" bool hkSolveConstraints(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                                     void* elemTemp, void* elemTempEnd) {
    if (!(bool)s_hkSolver_unk) {
        s_hkSolver_unk = fn_8029F0C8(0);
        if (!(bool)s_hkSolver_unk) {
            return false;
        }
    }
    hkVector4 damping;
    hkVector4 velField;
    ((double*)&velField)[0] = ((const double*)&info.m_unk10)[0];
    ((double*)&velField)[1] = ((const double*)&info.m_unk10)[1];
    ((hkSolver*)&info)->applyVelField(&velField, (u8*)accumulators);
    hkSimdReal d = info.m_unk138 * *(const hkReal*)((const u8*)&info + 0x40);
    damping.x = d;
    damping.y = d;
    damping.z = d;
    damping.w = d;
    int n;
    for (int i = 0; i < info.m_unk12C; i++) {
        hkSolverStepTemp temp;
        temp.m_step = i;
        temp.m_firstFactor.m_value = 1.0f;
        n = info.m_unk130;
        do {
            hkDebugPrintfAccumulators(i, info, accumulators);
            fn_80298EAC(info, temp, (char*)schemas, (u8*)accumulators, (u8*)elemTemp, (hkReal*)elemTempEnd);
            temp.m_firstFactor.m_value = 0.0f;
        } while (--n > 0);
        int last = 0;
        if (i == info.m_unk12C - 1) {
            last = 1;
            hkDebugPrintfAccumulators(99, info, accumulators);
        }
        fn_8029E99C(info, &velField, last, &damping, accumulators);
    }
    return true;
}

// Copies a vector lane by lane through the float registers.
static inline void hkSolver_copy4(hkVector4& out, const hkVector4& a) {
    out.x = a.x;
    out.y = a.y;
    out.z = a.z;
    out.w = a.w;
}

// True for a rigid body (type 0), which gets the deactivation check and the velocity field.
static inline hkBool hkSolver_isRigid(const hkVelocityAccumulator* acc) { return acc->m_type == 0; }
// Bit mask of the x, y and z lanes where a < b.
static inline int hkSolver_lessThan3(const hkVector4& a, const hkVector4& b) { return a.compareLessThan4(b) & 0xE; }
// Puts a slow rigid body to sleep once it has stayed below its thresholds for enough steps.
static inline void hkSolver_checkDeactivation(const hkSolverInfo& info, hkVelocityAccumulator* acc) {
                // BYTES: the four vectors take their stack slots in declaration order; the class entry is
                // looked up once, and the "one" vector is filled after the threshold sum.
                hkVector4 t;
                hkVector4 absLin;
                hkVector4 absAng;
                hkVector4 one;
                absLin.setAbs4(acc->m_linearVel);
                absAng.setAbs4(acc->m_angularVel);
                int cls = *(int*)acc->unk08;
                const hkSolverInfo::DeactivationInfo& di = info.m_deactivationInfo[cls];
                t.setMul4(di.m_linearVelocityThresholdInv, absLin);
                t.addMul4(di.m_angularVelocityThresholdInv, absAng);
                one.setAll(info.m_one);
                if (hkSolver_lessThan3(one, t) == 0) {
                    hkVector4 rel;
                    rel.setAll(di.m_relativeSleepVelocityThreshold);
                    if (hkSolver_lessThan3(rel, t) == 0) {
                        if (acc->unk4 != 0) {
                            acc->unk4--;
                        }
                        acc->m_angularVel.setZero4();
                        acc->m_linearVel.setZero4();
                        return;
                    }
                    acc->m_angularVel.mul4(di.m_slowObjectVelocityMultiplier);
                    acc->m_linearVel.mul4(di.m_slowObjectVelocityMultiplier);
                }
                acc->unk4 = di.m_stepsToDeactivate;
}

// Moves one accumulator's velocity delta into its summed velocities: the summed velocities gain the delta times the
// integrate factor; on the last step they are damped and the delta stays in the velocities, otherwise the velocities
// become delta + sum (+ the velocity field on the linear part).
static inline void hkSolver_integrateAccumulator(const hkSolverInfo& info, hkVelocityAccumulator* acc,
                                                 const hkVector4& velField, int lastStep, const hkVector4* damping) {
    hkVector4 dl;
    hkVector4 da;
    dl.setSub4(acc->m_linearVel, acc->unk40);
    da.setSub4(acc->m_angularVel, acc->unk50);
    // BYTES: an hkSimdReal value (not hkReal) gives the target's loop-end test in fn_8029E99C.
    hkSimdReal f = info.m_integrateVelocityFactor.x;
    acc->unk40.addMul4(f, dl);
    acc->unk50.addMul4(f, da);
    if (lastStep == 0) {
        dl.add4(acc->unk40);
        da.add4(acc->unk50);
        dl.add4(velField);
    } else {
        hkReal sumX = acc->unk40.x;
        hkReal d0 = damping->x;
        hkReal d1 = damping->y;
        hkReal d2 = damping->z;
        hkReal d3 = damping->w;
        acc->unk40.x = sumX * d0;
        acc->unk40.y *= d1;
        acc->unk40.z *= d2;
        acc->unk40.w *= d3;
        acc->unk50.x *= d0;
        acc->unk50.y *= d1;
        acc->unk50.z *= d2;
        acc->unk50.w *= d3;
    }
    hkSolver_copy4(acc->m_linearVel, dl);
    hkSolver_copy4(acc->m_angularVel, da);
}

// Map name hkSolver__integrateVelocities (HYPOTHESIS: matched by shape). Walks the accumulators until the end
// marker (type 2): rigid bodies (type 0) first run the deactivation check of their class (the int at 0x08) and
// integrate with the velocity field, fixed / keyframed ones (type 1) integrate without it.
// TODO: clean up (draft).
// MATCH-ONLY: the steppers call this function out of line.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029E99C(const hkSolverInfo& info, hkVector4* velField, int lastStep, hkVector4* damping,
                            hkVelocityAccumulator* acc) {
    for (;;) {
        switch (acc->m_type) {
        case 1:
            hkSolver_integrateAccumulator(info, acc, hkVector4Zero, lastStep, damping);
            acc++;
            break;
        case 0:
            do {
                hkSolver_checkDeactivation(info, acc);
                hkSolver_integrateAccumulator(info, acc, *velField, lastStep, damping);
                acc++;
            } while (hkSolver_isRigid(acc));
            break;
        case 2:
            return;
        }
    }
}
#pragma pop

// Weak inline copies emitted in this unit; extern "C" placeholders under their fn_ names until the
// instantiating callers are written (shape from https://github.com/jj-link/brawl src/havok/fn_<addr>.cpp).
// hkPadSpu<int>::operator int
// TODO: cleanup (shape from jj-link/brawl fn_80298258)
extern "C" int fn_80298258(const int* p) { return *p; }
// hkPadSpu<T>::operator=(T) for int, float, hk1Lin2AngJacobian*, hk2AngJacobian*, hkVelocityAccumulatorOffset*,
// hkVelocityAccumulator*, hkConstraintChainMatrix6Triple*, hk3dAngularMotorSolverInfo*, hkVector8*
// TODO: cleanup (shape from jj-link/brawl fn_80298734)
extern "C" void fn_80298734(int* p, int v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_8029873C)
extern "C" void fn_8029873C(float* p, float v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_80298744)
extern "C" void fn_80298744(void** p, void* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_8029874C)
extern "C" void fn_8029874C(void** p, void* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_80298754)
extern "C" void fn_80298754(void** p, void* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_8029875C)
extern "C" void fn_8029875C(void** p, void* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_80298764)
extern "C" void fn_80298764(void** p, void* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_8029876C)
extern "C" void fn_8029876C(hk3dAngularMotorSolverInfo** p, hk3dAngularMotorSolverInfo* v) { *p = v; }
// TODO: cleanup (shape from jj-link/brawl fn_80298774)
extern "C" void fn_80298774(void** p, void* v) { *p = v; }
// hkPadSpu<T>::operator T for hk2AngJacobian*, hk3dAngularMotorSolverInfo*, hkVector8*,
// hkConstraintChainMatrix6Triple*, hkVelocityAccumulatorOffset*, hk1Lin2AngJacobian*
// TODO: cleanup (shape from jj-link/brawl fn_8029877C)
extern "C" void* fn_8029877C(void* const* p) { return *p; }
// TODO: cleanup (shape from jj-link/brawl fn_80298784)
extern "C" hk3dAngularMotorSolverInfo* fn_80298784(hk3dAngularMotorSolverInfo* const* p) { return *p; }
// The temporary and velocity buffers both hold hkVector8 rows.
extern "C" hkVector8* fn_8029878C(void* const* p) { return static_cast<hkVector8*>(*p); }
// TODO: cleanup (shape from jj-link/brawl fn_80298794)
extern "C" void* fn_80298794(void* const* p) { return *p; }
// TODO: cleanup (shape from jj-link/brawl fn_8029879C)
extern "C" void* fn_8029879C(void* const* p) { return *p; }
// TODO: cleanup (shape from jj-link/brawl fn_802987A4)
extern "C" void* fn_802987A4(void* const* p) { return *p; }
// hkAddByteOffset<hkJacobianGotoSchema>
// TODO: cleanup (shape from jj-link/brawl fn_8029E670)
extern "C" char* fn_8029E670(char* p, int offset) { return p + offset; }
// hkVector4::setMul4(hkSimdReal, const hkVector4&)
// TODO: cleanup (shape from jj-link/brawl fn_80297720)
extern "C" void fn_80297720(float* out, const float* v, float s) {
    out[0] = s * v[0];
    out[1] = s * v[1];
    out[2] = s * v[2];
    out[3] = s * v[3];
}
// hkVector4::add4
// TODO: cleanup (shape from jj-link/brawl add4__9hkVector4FRC9hkVector4)
extern "C" void add4__9hkVector4FRC9hkVector4(float* a, const float* b) {
    a[0] += b[0];
    a[1] += b[1];
    a[2] += b[2];
    a[3] += b[3];
}

// Map name hkSolver__applyImpulse: one linear + two angular row impulse (jac = linear, angular A, angular B), the
// linear part scaled by each body's inverse mass (unk30.w).
// HYPOTHESIS: inline, since the stiff spring chain's backward pass holds a copy of it.
extern "C" inline void fn_80297498(hkReal impulse, const hkVector4* jac, hkVelocityAccumulator* a,
                                   hkVelocityAccumulator* b, hkReal* sum) {
    hkVector4 da;
    hkVector4 db;
    hkVector4 la;
    hkVector4 lb;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    // BYTES: w read through the by-value getter: both copies of this body end a scheduling block where it puts them.
    la.setAll(da.getSimdAt(3));
    lb.setAll(db.getSimdAt(3));
    la.setMul4(la, jac[0]);
    lb.setMul4(lb, jac[0]);
    a->m_linearVel.x += la.x;
    a->m_linearVel.y += la.y;
    a->m_linearVel.z += la.z;
    b->m_linearVel.x -= lb.x;
    b->m_linearVel.y -= lb.y;
    b->m_linearVel.z -= lb.z;
    da.setMul4(da, jac[1]);
    db.setMul4(db, jac[2]);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    *sum += impulse;
}

extern "C" float fn_80296EF0(const hkVector4* jac, const hkVelocityAccumulator* a, const hkVelocityAccumulator* b,
                             const hkSolverInfo& info, hkReal tau, hkReal damping);

// A velocity row copied as two doubles (as the velocity field is in hkSolveConstraints).
struct hkSolverVelD : public hkVector4 {
    hkSolverVelD() {}
    hkSolverVelD(const hkVector4& v) { copy(v); }
    hkSolverVelD(const hkSolverVelD& v) { copy(v); }
    void copy(const hkVector4& v) {
        ((double*)this)[0] = ((const double*)&v)[0];
        ((double*)this)[1] = ((const double*)&v)[1];
    }
};

// HYPOTHESIS: Havok reads the accumulators, the Jacobian rows and the solver info through inline accessors.
static inline const hkVector4& hkSolver_sumLin(const hkVelocityAccumulator* a) { return a->unk40; }
static inline const hkVector4& hkSolver_sumAng(const hkVelocityAccumulator* a) { return a->unk50; }
static inline const hkVector4& hkSolver_jl(const hkVector4* j) { return j[0]; }
static inline const hkVector4& hkSolver_ja(const hkVector4* j) { return j[1]; }
static inline const hkVector4& hkSolver_jb(const hkVector4* j) { return j[2]; }
static inline const hkVector4& hkSolver_lin(const hkVelocityAccumulator* a) { return a->m_linearVel; }
static inline const hkVector4& hkSolver_invFactor(const hkSolverInfo& info) { return info.m_invIntegrateVelocityFactor; }

// Map name hkSolver__getLinearDv0UserTau (HYPOTHESIS: matched by shape): velocity error of one linear chain row,
// the current step's part scaled by the damping plus the summed part scaled by tau and the solver's factor.
// HYPOTHESIS: the roles of tau / damping (they come from the chain schema).
// TODO: clean up (draft).
// HYPOTHESIS: declared inline: the bilateral and motor rows inline it, the chains call it.
extern "C" inline float fn_80296EF0(const hkVector4* jac, const hkVelocityAccumulator* a, const hkVelocityAccumulator* b,
                                    const hkSolverInfo& info, hkReal tau, hkReal damping) {
    hkVector4 v;
    hkVector4 va;
    hkVector4 wa;
    hkVector4 vb;
    hkVector4 wb;
    hkVector4 dv;
    hkVector4 pa;
    hkVector4 pb;
    hkVector4 s;
    va.setSub4(hkSolver_lin(a), hkSolver_sumLin(a));
    wa.setSub4(a->m_angularVel, hkSolver_sumAng(a));
    vb.setSub4(hkSolver_lin(b), hkSolver_sumLin(b));
    wb.setSub4(b->m_angularVel, hkSolver_sumAng(b));
    dv.setSub4(va, vb);
    pa.setMul4(wa, hkSolver_ja(jac));
    pb.setMul4(wb, hkSolver_jb(jac));
    dv.setMul4(dv, hkSolver_jl(jac));
    pa.add4(pb);
    v.setAdd4(pa, dv);
    hkSolverVelD sumLinA = a->unk40;
    hkSolverVelD sumAngA = a->unk50;
    hkSolverVelD sumLinB = b->unk40;
    hkSolverVelD sumAngB = b->unk50;
    hkVector4 ds;
    hkVector4 sa;
    hkVector4 sb;
    ds.setSub4(sumLinA, sumLinB);
    sa.setMul4(sumAngA, hkSolver_ja(jac));
    sb.setMul4(sumAngB, hkSolver_jb(jac));
    ds.setMul4(ds, hkSolver_jl(jac));
    sa.add4(sb);
    s.setAdd4(sa, ds);
    s.mul4(tau * hkSolver_invFactor(info).getSimdAt(0));
    v.mul4(damping);
    hkVector4 r;
    r.setAdd4(s, v);
    hkReal dot = (r.x + r.y) + r.z;
    hkReal error = tau * hkSolver_jl(jac).w - dot;
    return error;
}

// MATCH-ONLY: a second copy of the getLinearDv0UserTau body (fn_80296EF0) for the stiff spring chain, which inlines it.
// BYTES: the target computes each Jacobian row's address in a temporary that is numbered after the accumulators, which is
// how a row read straight from the argument behaves; through the row accessors the row takes a local's place instead.
// TODO: clean up - fn_80296EF0 itself should use this once one body is shown to be exact in all its copies.
static inline hkReal hkSolver_linearDv0UserTau(const hkVector4* jac, const hkVelocityAccumulator* a,
                                               const hkVelocityAccumulator* b, const hkSolverInfo& info, hkReal tau,
                                               hkReal damping) {
    hkVector4 v;
    hkVector4 va;
    hkVector4 wa;
    hkVector4 vb;
    hkVector4 wb;
    hkVector4 dv;
    hkVector4 pa;
    hkVector4 pb;
    hkVector4 s;
    va.setSub4(hkSolver_lin(a), hkSolver_sumLin(a));
    wa.setSub4(a->m_angularVel, hkSolver_sumAng(a));
    vb.setSub4(hkSolver_lin(b), hkSolver_sumLin(b));
    wb.setSub4(b->m_angularVel, hkSolver_sumAng(b));
    dv.setSub4(va, vb);
    pa.setMul4(wa, jac[1]);
    pb.setMul4(wb, jac[2]);
    dv.setMul4(dv, jac[0]);
    pa.add4(pb);
    v.setAdd4(pa, dv);
    hkSolverVelD sumLinA = hkSolver_sumLin(a);
    hkSolverVelD sumAngA = hkSolver_sumAng(a);
    hkSolverVelD sumLinB = hkSolver_sumLin(b);
    hkSolverVelD sumAngB = hkSolver_sumAng(b);
    hkVector4 ds;
    hkVector4 sa;
    hkVector4 sb;
    ds.setSub4(sumLinA, sumLinB);
    sa.setMul4(sumAngA, jac[1]);
    sb.setMul4(sumAngB, jac[2]);
    ds.setMul4(ds, jac[0]);
    sa.add4(sb);
    s.setAdd4(sa, ds);
    s.mul4(tau * hkSolver_invFactor(info).getSimdAt(0));
    v.mul4(damping);
    hkVector4 r;
    r.setAdd4(s, v);
    hkReal dot = (r.x + r.y) + r.z;
    hkReal error = tau * hkSolver_jl(jac).w - dot;
    return error;
}

// The body of applyImpulse (fn_80297498) for the callers that inline it.
// TODO: clean up - fn_80297498 itself should use this once it is shown to stay exact.
static inline void hkSolver_applyLinearImpulse(hkReal impulse, const hkVector4* jac, hkVelocityAccumulator* a,
                                               hkVelocityAccumulator* b, hkReal* sum) {
    const hkVector4& j0 = jac[0];
    const hkVector4& j1 = jac[1];
    const hkVector4& j2 = jac[2];
    hkVector4 lb;
    hkVector4 la;
    hkVector4 db;
    hkVector4 da;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    la.setAll(da.w);
    lb.setAll(db.w);
    la.setMul4(la, j0);
    lb.setMul4(lb, j0);
    a->m_linearVel.x += la.x;
    a->m_linearVel.y += la.y;
    a->m_linearVel.z += la.z;
    b->m_linearVel.x -= lb.x;
    b->m_linearVel.y -= lb.y;
    b->m_linearVel.z -= lb.z;
    da.setMul4(da, j1);
    db.setMul4(db, j2);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    hkReal old = *sum;
    old += impulse;
    *sum = old;
}

// HYPOTHESIS: the stiff spring schema's buffer getters, like the ball and socket chain schema's (48-byte row and three
// floats per link).
static inline const hkVelocityAccumulatorOffset* hkSolver_ssAccumulatorOffsets(const hkJacobianStiffSpringChainSchema* s) {
    return (const hkVelocityAccumulatorOffset*)((u8*)s + 0x10);
}
static inline u8* hkSolver_ssMatrixBuffer(const hkJacobianStiffSpringChainSchema* s, u8* base) {
    return base + s->m_numChains * 0x30;
}
static inline u8* hkSolver_ssTempBuffer(const hkJacobianStiffSpringChainSchema* s, u8* base) {
    // BYTES: the target gives this size a local's register (numbered below the 48-byte one).
    u32 matrixSize = s->m_numChains * 0xC;
    return hkSolver_ssMatrixBuffer(s, base) + matrixSize;
}

// Map name hkSolver__hkSolver_solveStiffSpringChain (HYPOTHESIS: matched by shape): one linear row per link; the
// forward pass eliminates through the chain's (lower, diagonal, upper) floats into the temp values, the backward pass
// back-substitutes and applies each link's impulse.
// TODO: clean up (draft).
extern "C" void fn_8029673C(const hkSolverInfo& info, hkSolverStepTemp& temp, void* accumulators, void* schemaData,
                            hkJacobianElement* element, hkReal* impulses) {
    const hkJacobianStiffSpringChainSchema* schema = (const hkJacobianStiffSpringChainSchema*)schemaData;
    int n = schema->m_numChains;
    const hkVelocityAccumulatorOffset* offsets = hkSolver_ssAccumulatorOffsets(schema);
    const hkVector4 (*jac)[3] = (const hkVector4 (*)[3])element;
    hkReal (*lu)[3] = (hkReal (*)[3])hkSolver_ssMatrixBuffer(schema, (u8*)element);
    hkReal* t = (hkReal*)hkSolver_ssTempBuffer(schema, (u8*)element) + 1;
    t[-1] = 0.0f;
    for (int i = 0; i < n; i++) {
        hkVelocityAccumulator* a = (hkVelocityAccumulator*)offsets[i].getAccumulator((u8*)accumulators);
        hkVelocityAccumulator* b = (hkVelocityAccumulator*)offsets[i + 1].getAccumulator((u8*)accumulators);
        hkReal dv = hkSolver_linearDv0UserTau(jac[i], a, b, info, schema->m_tau, schema->m_damping);
        t[i] = (dv - lu[i][0] * t[i - 1]) / lu[i][1];
    }
    hkSimdReal x = 0.0f;
    for (int i = n - 1; i >= 0; i--) {
        hkVelocityAccumulator* a = (hkVelocityAccumulator*)offsets[i].getAccumulator((u8*)accumulators);
        hkVelocityAccumulator* b = (hkVelocityAccumulator*)offsets[i + 1].getAccumulator((u8*)accumulators);
        x = t[i] - lu[i][2] * x;
        fn_80297498(x, jac[i], a, b, impulses + i);
    }
}

// Map name hkSolver__hkSolver_solveBallAndSocketChain: forward pass computes the per-link velocity errors (three
// linear rows per link) and eliminates them through the chain's block matrices into the temp vectors, the backward
// pass back-substitutes and applies the three impulses of each link.
// HYPOTHESIS: the parameter meanings; the schema floats at 0x08 / 0x0C are what getLinearDv0UserTau takes.
#pragma push
#pragma dont_inline on
extern "C" void fn_80297758(const hkSolverInfo& info, hkSolverStepTemp& temp, u8* accumulators,
                            hkJacobianBallSocketChainSchema* schema, hkJacobianElement* element,
                            hkReal* impulses) {
    int n = schema->m_numChains;
    hkJacobianBuilder* jac = element->as1Lin2Ang();
    hkVelocityAccumulatorOffset* offsets = (hkVelocityAccumulatorOffset*)schema->getAccumulatorOffsetsBase();
    // Three 3x3 blocks per link.
    hkMatrix3(*matrices)[3] = (hkMatrix3(*)[3])schema->getMatrixBuffer((u8*)jac);
    hkVector4* work = (hkVector4*)schema->getTempBuffer((u8*)jac) + 1;
    work[-1].setZero4();
    for (int i = 0; i < n; i++) {
        hkVelocityAccumulator* a = (hkVelocityAccumulator*)offsets[i].getAccumulator(accumulators);
        hkVelocityAccumulator* b = (hkVelocityAccumulator*)offsets[i + 1].getAccumulator(accumulators);
        hkSolver::loadVelocityAccumulators(a, b);
        hkVector4 dv;
        dv(0) = fn_80296EF0(&jac[0].m_lastPosition, a, b, info, schema->m_tau, schema->m_damping);
        dv(1) = fn_80296EF0(&jac[1].m_lastPosition, a, b, info, schema->m_tau, schema->m_damping);
        dv(2) = fn_80296EF0(&jac[2].m_lastPosition, a, b, info, schema->m_tau, schema->m_damping);
        dv(3) = 0.0f;
        hkSolver::popVelocityAccumulators();
        hkVector4 t;
        t._setMul3(*(const hkRotation*)&matrices[i][0], work[i - 1]);
        t.setSub4(dv, t);
        work[i]._setMul3(*(const hkRotation*)&matrices[i][1], t);
        jac += 3;
    }
    hkVector4 x;
    x.setZero4();
    jac = element->as1Lin2Ang();
    for (int i = n - 1; i >= 0; i--) {
        hkVelocityAccumulator* a = (hkVelocityAccumulator*)offsets[i].getAccumulator(accumulators);
        hkVelocityAccumulator* b = (hkVelocityAccumulator*)offsets[i + 1].getAccumulator(accumulators);
        int k = i * 3;
        hkVector4 t;
        t._setMul3(*(const hkRotation*)&matrices[i][2], x);
        x.setSub4(work[i], t);
        hkSolver::loadVelocityAccumulators(a, b);
        fn_80297498(fn_80297B40(&x.x, 0), &jac[k].m_lastPosition, a, b, impulses + k);
        fn_80297498(fn_80297B40(&x.x, 1), &jac[k + 1].m_lastPosition, a, b, impulses + (k + 1));
        fn_80297498(fn_80297B40(&x.x, 2), &jac[k + 2].m_lastPosition, a, b, impulses + (k + 2));
        hkSolver::storeVelocityAccumulators(a, b);
    }
}
#pragma pop

extern "C" void fn_80298734(int* p, int v);
extern "C" void fn_8029873C(float* p, float v);
extern "C" void fn_80298744(void** p, void* v);
extern "C" void fn_8029874C(void** p, void* v);
extern "C" void fn_80298754(void** p, void* v);
extern "C" void fn_8029875C(void** p, void* v);
extern "C" void fn_80298764(void** p, void* v);
extern "C" void fn_8029876C(hk3dAngularMotorSolverInfo** p, hk3dAngularMotorSolverInfo* v);
extern "C" void fn_80298774(void** p, void* v);
extern "C" void* fn_8029877C(void* const* p);
extern "C" hk3dAngularMotorSolverInfo* fn_80298784(hk3dAngularMotorSolverInfo* const* p);
extern "C" hkVector8* fn_8029878C(void* const* p);
extern "C" void* fn_80298794(void* const* p);
extern "C" void* fn_8029879C(void* const* p);
extern "C" void* fn_802987A4(void* const* p);
extern "C" void fn_8029225C(hkChainSolverInfo* info, void* velocities);
extern "C" void fn_80292F3C(hkChainSolverInfo* info, void* temp);
extern "C" void fn_80293304(const hkChainSolverInfo* info, int* index, int* channel, hkReal* value,
                            hk3dAngularMotorSolverInfo* status);
extern "C" void fn_80293088(const hkChainSolverInfo* info, int* index, int* channel, hkReal* value,
                            hk3dAngularMotorSolverInfo* status);
extern "C" void fn_802915C4(int index, int numChains, hk3dAngularMotorSolverInfo* status, void* matrices);
extern "C" void fn_80292B78(int index, int channel, const hkChainSolverInfo* info, hkVector8* velocities);
extern "C" void fn_80292B24(int index, int channel, hk3dAngularMotorSolverInfo* status, hkVector8* velocities);
extern "C" void fn_8029829C(hkVector8* out, const hkMatrix6* m, const hkVector8* v);

// Map name hkSolver__hkSolver_solvePoweredChain: refreshes the motor right-hand sides, builds the chain system
// (constraint-status clamping in two passes), then back-substitutes and applies the three linear and three angular
// impulses of each link.
// HYPOTHESIS: the callee roles; the chain info fields are filled through hkPadSpu setters.
#pragma push
#pragma dont_inline on
extern "C" void fn_80297B4C(const hkSolverInfo& info, hkSolverStepTemp& temp, u8* accumulators,
                            const hkJacobianPoweredChainSchema* schema, hkJacobianElement* element,
                            hkReal* impulses) {
    hkChainSolverInfo ci((u32)&info);
    fn_80298734(&ci.m_numChains, schema->m_numChains);
    fn_8029873C(&ci.m_tau, schema->m_tau);
    fn_8029873C(&ci.m_damping, schema->m_damping);
    fn_80298744(&ci.m_jacobians, element->as1Lin2Ang());
    fn_8029874C(&ci.m_angularJacobians, schema->getAngularJacobians((u8*)element));
    fn_80298754(&ci.m_accumulatorOffsets, schema->getAccumulatorOffsetsBase());
    fn_8029875C(&ci.m_accumulators, accumulators);
    fn_80298764(&ci.m_matrices, schema->getMatrixBuffer((u8*)element));
    fn_8029876C(&ci.m_childStatus, (hk3dAngularMotorSolverInfo*)schema->getChildConstraintStatusBase());
    fn_80298774(&ci.m_tempBuffer, schema->getTempBuffer((u8*)element));
    fn_80298774(&ci.m_velocityBuffer, schema->getVelocityBuffer((u8*)element));
    hk2AngJacobian* aj = (hk2AngJacobian*)fn_8029877C(&ci.m_angularJacobians);
    for (int i = 0; i < fn_80298258(&ci.m_numChains); i++) {
        for (int k = 0; k < 3; k++) {
            hkReal rhs = aj->getAngularRhs();
            hkReal f = temp.m_firstFactor;
            hkReal v = fn_80298784(&ci.m_childStatus)[i].m_entries[k].m_rhs;
            aj->setAngularRhs(rhs + v * f);
            // TODO: clean up - hk2AngJacobian has no declared size yet (it is 0x20 bytes).
            aj = (hk2AngJacobian*)((hkVector8*)aj + 1);
        }
    }
    fn_8029225C(&ci, fn_8029878C(&ci.m_velocityBuffer));
    for (int i = 0; i < fn_80298258(&ci.m_numChains); i++) {
        for (int k = 0; k < 3; k++) {
            if (fn_80298784(&ci.m_childStatus)[i].getState(k) == 2) {
                (*(hkVector4*)&fn_8029878C(&ci.m_velocityBuffer)[i].m_v[4])(k) = 0.0f;
            } else if (fn_80298784(&ci.m_childStatus)[i].getState(k) != 0) {
                fn_80292B24(i, k, fn_80298784(&ci.m_childStatus), fn_8029878C(&ci.m_velocityBuffer));
            }
        }
    }
    for (;;) {
        fn_80292F3C(&ci, fn_8029878C(&ci.m_tempBuffer));
        int index = -1;
        int channel = -1;
        hkReal value = 0.0f;
        fn_80293304(&ci, &index, &channel, &value, fn_80298784(&ci.m_childStatus));
        if (index < 0) {
            break;
        }
        fn_802915C4(index, fn_80298258(&ci.m_numChains), fn_80298784(&ci.m_childStatus), fn_80298794(&ci.m_matrices));
        fn_80292B78(index, channel, &ci, fn_8029878C(&ci.m_velocityBuffer));
    }
    for (;;) {
        fn_80292F3C(&ci, fn_8029878C(&ci.m_tempBuffer));
        int index = -1;
        int channel = -1;
        hkReal value = 0.0f;
        fn_80293088(&ci, &index, &channel, &value, fn_80298784(&ci.m_childStatus));
        if (index < 0) {
            break;
        }
        fn_802915C4(index, fn_80298258(&ci.m_numChains), fn_80298784(&ci.m_childStatus), fn_80298794(&ci.m_matrices));
        fn_80292B24(index, channel, fn_80298784(&ci.m_childStatus), fn_8029878C(&ci.m_velocityBuffer));
    }
    hkVector8* work = fn_8029878C(&ci.m_tempBuffer) + 1;
    hkVector8 x;
    x.setZero8();
    for (int i = fn_80298258(&ci.m_numChains) - 1; i >= 0; i--) {
        int k = i * 3;
        int l = i * 6;
        hkVector8 t;
        fn_8029829C(&t, &((const hkMatrix6(*)[5])fn_80298794(&ci.m_matrices))[i][2], &x);
        x.setSub8(work[i], t);
        hkVelocityAccumulator* a =
            (hkVelocityAccumulator*)((hkVelocityAccumulatorOffset*)fn_8029879C(&ci.m_accumulatorOffsets))[i].getAccumulator(accumulators);
        hkVelocityAccumulator* b =
            (hkVelocityAccumulator*)((hkVelocityAccumulatorOffset*)fn_8029879C(&ci.m_accumulatorOffsets))[i + 1].getAccumulator(accumulators);
        hkSolver::loadVelocityAccumulators(a, b);
        fn_80297498(fn_80297B40(&x.m_v[0], 0), &((const hkJacobianBuilder*)fn_802987A4(&ci.m_jacobians))[k].m_lastPosition, a, b, impulses + l);
        fn_80297498(fn_80297B40(&x.m_v[0], 1), &((const hkJacobianBuilder*)fn_802987A4(&ci.m_jacobians))[k + 1].m_lastPosition, a, b, impulses + (l + 1));
        fn_80297498(fn_80297B40(&x.m_v[0], 2), &((const hkJacobianBuilder*)fn_802987A4(&ci.m_jacobians))[k + 2].m_lastPosition, a, b, impulses + (l + 2));
        hkSolver::applyAngularImpulse(fn_80297B40(&x.m_v[4], 0), (hkVector8*)fn_8029877C(&ci.m_angularJacobians) + k, a, b, impulses + (l + 3));
        hkSolver::applyAngularImpulse(fn_80297B40(&x.m_v[4], 1), (hkVector8*)fn_8029877C(&ci.m_angularJacobians) + (k + 1), a, b, impulses + (l + 4));
        hkSolver::applyAngularImpulse(fn_80297B40(&x.m_v[4], 2), (hkVector8*)fn_8029877C(&ci.m_angularJacobians) + (k + 2), a, b, impulses + (l + 5));
        hkSolver::storeVelocityAccumulators(a, b);
    }
}
#pragma pop

// J . (wA, wB) of one angular row, the velocities taken by value.
static inline void hkSolver_angularDot(hkVector4& out, const hkVector4& a, const hkVector4& b,
                                       const hkVector4* angular) {
    hkVector4 qb;
    hkVector4 qa;
    hkSolverVelD sb;
    hkSolverVelD sa;
    sa.copy(a);
    sb.copy(b);
    qa.setMul4(sa, angular[0]);
    qb.setMul4(sb, angular[1]);
    out.setAdd4(qa, qb);
}

// Angular limits schema. HYPOTHESIS: the field names.
struct hkSolverAngLimitsSchema {
    u32 m_tag;        // 0x00
    hkReal m_maxLimit; // 0x04
    hkReal m_minLimit; // 0x08
    hkReal m_tau;      // 0x0C
};

// Velocity error of one angular limit row: the current step's part scaled by the solver's damping plus the summed
// part scaled by tau and the solver's factor.
// HYPOTHESIS: the three lane sum of two accumulated products.
static inline hkReal hkSolver_sumDot(const hkVector4& a, const hkVector4& b) {
    hkVector4 r;
    r.setAdd4(a, b);
    return (r.x + r.y) + r.z;
}

static inline hkReal hkSolver_angularDv0(const hkVector4* angular, const hkVelocityAccumulator* a,
                                         const hkVelocityAccumulator* b, const hkSolverInfo& info, hkReal tau,
                                         hkReal damping) {
    hkVector4 v;
    hkVector4 da;
    hkVector4 db;
    hkVector4 pa;
    hkVector4 pb;
    da.setSub4(a->m_angularVel, a->unk50);
    db.setSub4(b->m_angularVel, b->unk50);
    pa.setMul4(da, angular[0]);
    pb.setMul4(db, angular[1]);
    v.setAdd4(pa, pb);
    hkVector4 q;
    hkReal rhs = angular[1].w;
    hkSolver_angularDot(q, a->unk50, b->unk50, angular);
    q.mul4(tau * info.m_invIntegrateVelocityFactor.x);
    v.mul4(damping);
    return tau * rhs - hkSolver_sumDot(q, v);
}

// Map name hkSolver__solveAngularLimits (HYPOTHESIS: matched by shape): one angular limit row; only a violated limit
// (above the max or below the min) produces an impulse.
// TODO: clean up (draft).
// MATCH-ONLY: with the dot product in a helper this is small enough to be auto-inlined into its callers.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029B914(const hkSolverInfo& info, void* temp, void* schemaData, void* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    const hkSolverAngLimitsSchema* schema = (const hkSolverAngLimitsSchema*)schemaData;
    const hkVector4* angular = (const hkVector4*)jac;
    hkReal x = hkSolver_angularDv0(angular, a, b, info, schema->m_tau, info.m_unk08);
    const hkReal& invJacDiag = angular[0].w;
    hkReal d = x - schema->m_maxLimit;
    if (d > 0.0f) {
        d *= invJacDiag;
        hkSolver_applyAngularImpulse(d, angular, a, b, sum);
    } else {
        d = x - schema->m_minLimit;
        if (d < 0.0f) {
            d *= invJacDiag;
            hkSolver_applyAngularImpulse(d, angular, a, b, sum);
        }
    }
}
#pragma pop

// Motor schema (the row data the linear and angular motor solvers read and write).
// HYPOTHESIS: the field names.
struct hkSolverMotorSchema {
    u32 m_tag;             // 0x00
    hkReal m_impulseScale; // 0x04 written when the impulse gets clamped
    hkReal m_maxImpulse;   // 0x08
    hkReal m_minImpulse;   // 0x0C
    hkReal m_velocity;     // 0x10
    hkReal m_tau;          // 0x14
    hkReal m_damping;      // 0x18
};

// Map name hkSolver__solveAngularMotor (HYPOTHESIS: matched by shape): one angular motor row; the target velocity
// moves the rhs, the impulse mixes the current and the summed velocity errors and gets clamped to the motor's range.
// TODO: clean up (draft).
// MATCH-ONLY: with its helpers this is small enough to be auto-inlined into the solver loops; the binary calls it.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029BEB4(const hkSolverInfo& info, hkSolverStepTemp& temp, hkSolverMotorSchema& schema, hkVector4* angular,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkReal rhs = angular[1].w;
    hkReal factor = temp.m_firstFactor.m_value;
    angular[1].w = schema.m_velocity * factor + rhs;
    hkReal error = hkSolver_angularDv0(angular, a, b, info, schema.m_tau, schema.m_damping);
    const hkReal& invJacDiag = angular[0].w;
    hkReal impulse = error * invJacDiag;
    if (impulse > schema.m_maxImpulse) {
        schema.m_impulseScale = schema.m_maxImpulse / impulse;
        impulse = schema.m_maxImpulse;
    } else if (impulse < schema.m_minImpulse) {
        hkReal scale = schema.m_minImpulse / impulse;
        impulse = schema.m_minImpulse;
        schema.m_impulseScale = scale;
    }
    hkSolver_applyAngularImpulse(impulse, angular, a, b, sum);
}
#pragma pop

// Map name hkSolver__solve1dAngular: one angular row; impulse = (rhs - J.v) * invJacDiag, applied to both bodies.
extern "C" void fn_8029C33C(const hkSolverInfo& info, void* temp, void* unk, hkVector8* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    const hkVector4* j0 = (const hkVector4*)jac->m_v;
    const hkVector4* j1 = j0 + 1;
    hkVector4 pb;
    hkVector4 pa;
    pa.setMul4(a->m_angularVel, *j0);
    pb.setMul4(b->m_angularVel, *j1);
    pa.add4(pb);
    hkReal dot = (pa.x + pa.y) + pa.z;
    hkReal error = j1->w - dot;
    hkReal impulse = error * j0->w;
    // MATCH-ONLY: the reference keeps the original register order.
    const hkReal& impulse2 = impulse;
    hkVector4 da;
    hkVector4 db;
    da.setMul4(impulse2, a->unk30);
    db.setMul4(impulse2, b->unk30);
    da.setMul4(da, *j0);
    db.setMul4(db, *j1);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    *sum += impulse;
}

// Map name hkSolver__solve1dBilateral: one linear+angular row; impulse = (rhs - J.v) * invJacDiag.
extern "C" void fn_8029C5D4(const hkSolverInfo& info, void* temp, void* unk, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkVector4 pbb;
    hkVector4 paa;
    hkVector4 pl;
    pl.setSub4(a->m_linearVel, b->m_linearVel);
    paa.setMul4(a->m_angularVel, jac[1]);
    pbb.setMul4(b->m_angularVel, jac[2]);
    pl.setMul4(pl, jac[0]);
    paa.add4(pbb);
    paa.add4(pl);
    hkReal dot = (paa.x + paa.y) + paa.z;
    hkReal error = jac[0].w - dot;
    hkReal impulse = error * jac[1].w;
    hkVector4 da;
    hkVector4 db;
    hkVector4 la;
    hkVector4 lb;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    la.setMul4(da.w, jac[0]);
    lb.setMul4(db.w, jac[0]);
    // MATCH-ONLY: the position of the two angular products among the velocity updates gives the instruction order.
    da.setMul4(da, jac[1]);
    a->m_linearVel.x += la.x;
    a->m_linearVel.y += la.y;
    a->m_linearVel.z += la.z;
    b->m_linearVel.x -= lb.x;
    b->m_linearVel.y -= lb.y;
    b->m_linearVel.z -= lb.z;
    a->m_angularVel.x += da.x;
    db.setMul4(db, jac[2]);
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    *sum += impulse;
}

// Map name hkSolver__solve1dBilateralUserTau (HYPOTHESIS: matched by shape): one linear+angular row with the
// schema's own tau / damping; the velocity error is getLinearDv0UserTau's, applied like applyImpulse.
// TODO: clean up (draft).
// MATCH-ONLY: the steppers call this function out of line.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029C9AC(const hkSolverInfo& info, void* temp, const hkReal* schema, const hkVector4* jac,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkReal dv = fn_80296EF0(jac, a, b, info, schema[1], schema[2]);
    hkSolver_applyLinearImpulse(dv * hkSolver_ja(jac).getSimdAt(3), jac, a, b, sum);
}
#pragma pop

// Map name hkSolver__solve1dFriction: a bilateral row whose impulse is clamped to fr[2]; the clamp factor goes to fr[1].
// MATCH-ONLY: the steppers call this function out of line.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029D090(const hkSolverInfo& info, void* temp, hkReal* fr, hkVector4* __restrict jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkVector4 pb;
    hkVector4 pa;
    hkVector4 pl;
    pl.setSub4(a->m_linearVel, b->m_linearVel);
    pa.setMul4(a->m_angularVel, jac[1]);
    pb.setMul4(b->m_angularVel, jac[2]);
    pl.setMul4(pl, jac[0]);
    pa.add4(pb);
    pa.add4(pl);
    hkReal dot = (pa.x + pa.y) + pa.z;
    hkReal dv = hkSolver_jl(jac).w - dot;
    hkReal impulse = dv * hkSolver_ja(jac).w;
    hkReal absImpulse = fabs(impulse);
    hkReal maxImpulse = fr[2];
    if (absImpulse > maxImpulse) {
        hkReal factor = maxImpulse / absImpulse;
        fr[1] = factor;
        impulse *= factor;
    }
    hkSolver_applyLinearImpulse(impulse, jac, a, b, sum);
}
#pragma pop

// Map name hkSolver__solve1dAngFriction: solve1dAngular with the impulse clamped to fr[2]; the clamp factor goes to fr[1].
extern "C" void fn_8029B6A4(const hkSolverInfo& info, void* temp, hkReal* fr, const hkVector8* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    const hkVector4* angular = (const hkVector4*)jac->m_v;
    hkVector4 pb;
    hkVector4 pa;
    pa.setMul4(a->m_angularVel, angular[0]);
    pb.setMul4(b->m_angularVel, angular[1]);
    pa.add4(pb);
    hkSimdReal dot = pa.horizontalAdd3();
    hkSimdReal error = angular[1].w - dot;
    hkReal impulse = error * angular[0](3);
    hkReal maxImpulse = fr[2];
    hkReal absImpulse = fabs(impulse);
    if (absImpulse > maxImpulse) {
        hkReal factor = maxImpulse / absImpulse;
        impulse *= factor;
        fr[1] = factor;
    }
    hkVector4 da;
    hkVector4 db;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    da.setMul4(da, angular[0]);
    db.setMul4(db, angular[1]);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    hkReal total = *sum;
    *sum = total + impulse;
}

// HYPOTHESIS: the two rows of a pair are applied by one inline helper.
static inline void hkSolver_applyImpulse01(hkReal impulse0, hkReal impulse1, const hkVector4* jac,
                                           hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum) {
    hkSolver_applyLinearImpulse(impulse0, jac, a, b, sum);
    hkSolver_applyLinearImpulse(impulse1, jac + 3, a, b, sum + 1);
}

// Map name hkSolver__solvePairContact (HYPOTHESIS: matched by shape): two contact rows solved together through the
// schema's off-diagonal term (0x04); when the pair solution pushes on only one contact the rows fall back to the
// single contact solutions (contact 1 first, then contact 0), which only push.
// TODO: clean up (draft).
extern "C" void fn_80299C10(const hkSolverInfo& info, const hkJacobianPairContactSchema& schema, const void* jacobian,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    const hkVector4* ja = (const hkVector4*)jacobian;
    hkVector4 rhs;
    hkVector4 pl1;
    hkVector4 paa1;
    hkVector4 pbb1;
    hkVector4 pl0;
    hkVector4 paa0;
    hkVector4 pbb0;
    pl0.setSub4(a->m_linearVel, b->m_linearVel);
    paa0.setMul4(a->m_angularVel, ja[1]);
    pbb0.setMul4(b->m_angularVel, ja[2]);
    pl0.setMul4(pl0, ja[0]);
    paa0.add4(pbb0);
    paa0.add4(pl0);
    hkReal err0 = ja[0].w - ((paa0.x + paa0.y) + paa0.z);
    rhs.x = err0;
    const hkVector4* jb = ja + 3;
    pl1.setSub4(a->m_linearVel, b->m_linearVel);
    paa1.setMul4(a->m_angularVel, jb[1]);
    pbb1 = jb[2];
    pbb1.setMul4(b->m_angularVel, pbb1);
    pl1.setMul4(pl1, jb[0]);
    paa1.add4(pbb1);
    paa1.add4(pl1);
    hkReal err1 = jb[0].w - ((paa1.x + paa1.y) + paa1.z);
    rhs.y = err1;
    hkReal x0 = rhs.y * schema.unk04 + rhs.x * ja[2].w;
    hkReal x1 = rhs.x * schema.unk04 + rhs.y * jb[2].w;
    if (x0 > 0.0f) {
        if (x1 > 0.0f) {
            hkSolver_applyImpulse01(x0, x1, ja, a, b, sum);
        } else {
        single0:
            hkReal i0 = rhs.x * ja[1].getSimdAt(3);
            if (i0 > 0.0f) {
                hkSolver_applyLinearImpulse(i0, ja, a, b, sum);
            }
        }
    } else {
        hkReal i1 = rhs.y * jb[1].getSimdAt(3);
        if (i1 <= 0.0f) {
            goto single0;
        }
        hkSolver_applyLinearImpulse(i1, ja + 3, a, b, sum + 1);
    }
}

// Map name hkSolver__solve3dFriction (HYPOTHESIS: matched by shape): the 2d friction rows plus an angular (2Ang)
// row at 0x60; all three impulses are clamped together to the schema's maximum (0x0C, scale kept at 0x10), the
// angular one is then scaled by the schema float at 0x18.
// TODO: clean up (draft).
extern "C" void fn_8029A6C0(const hkSolverInfo& info, void* schemaData, const void* jacobian, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkReal* schema = (hkReal*)schemaData;
    const hkVector4* jac = (const hkVector4*)jacobian;
    hkVector4 rhs;
    hkVector4 pa2;
    hkVector4 pb2;
    hkVector4 pl1;
    hkVector4 paa1;
    hkVector4 pbb1;
    hkVector4 pl0;
    hkVector4 paa0;
    hkVector4 pbb0;
    const hkVector4& angularB = b->m_angularVel;
    pl0.setSub4(a->m_linearVel, b->m_linearVel);
    paa0.setMul4(a->m_angularVel, jac[1]);
    pbb0.setMul4(angularB, jac[2]);
    pl0.setMul4(pl0, jac[0]);
    paa0.add4(pbb0);
    paa0.add4(pl0);
    // HYPOTHESIS: row 0's error is a named value; the first row's registers only fit the target that way.
    hkReal err0 = jac[0].w - paa0.horizontalAdd3();
    rhs.x = err0;
    pl1.setSub4(a->m_linearVel, b->m_linearVel);
    paa1.setMul4(a->m_angularVel, jac[4]);
    pbb1.setMul4(angularB, jac[5]);
    pl1.setMul4(pl1, jac[3]);
    paa1.add4(pbb1);
    paa1.add4(pl1);
    hkReal err1 = jac[3].w - paa1.horizontalAdd3();
    rhs.y = err1;
    pb2 = jac[7];
    pb2.set(angularB.x * pb2.x, angularB.y * pb2.y, angularB.z * pb2.z, angularB.w * pb2.w);
    pa2.setMul4(a->m_angularVel, jac[6]);
    pa2.add4(pb2);
    hkReal err2 = jac[7].w - pa2.horizontalAdd3();
    rhs.z = err2;
    hkReal i2 = rhs.z * jac[6].w;
    hkReal i0 = rhs.y * schema[2] + rhs.x * jac[2].w;
    hkReal i1 = rhs.x * schema[2] + rhs.y * jac[5].w;
    hkReal max2 = schema[3] * schema[3];
    hkReal mag2 = i2 * i2 + (i0 * i0 + i1 * i1);
    if (mag2 > max2) {
        hkReal f = schema[3] * hkVector4_sqrtInverse(mag2);
        schema[4] = f;
        i0 *= f;
        i1 *= f;
        i2 *= f;
    }
    i2 *= schema[6];
    hkSolver_applyImpulse01(i0, i1, jac, a, b, sum);
    hkSolver_applyAngularImpulse(i2, jac + 6, a, b, sum + 2);
}

// Map name hkSolver__solve2dFriction (HYPOTHESIS: matched by shape): two 1Lin2Ang rows coupled through the schema's
// off-diagonal term (0x08); the impulse pair is clamped to the circle of the schema's maximum (0x0C), the scale is
// kept at 0x10.
// TODO: clean up (draft).
extern "C" void fn_8029AF94(const hkSolverInfo& info, void* schemaData, const void* jacobian, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkReal* schema = (hkReal*)schemaData;
    const hkVector4* jac = (const hkVector4*)jacobian;
    hkVector4 rhs;
    hkVector4 pl1;
    hkVector4 paa1;
    hkVector4 pbb1;
    hkVector4 pl0;
    hkVector4 paa0;
    hkVector4 pbb0;
    pl0.setSub4(a->m_linearVel, b->m_linearVel);
    paa0.setMul4(a->m_angularVel, jac[1]);
    pbb0.setMul4(b->m_angularVel, jac[2]);
    pl0.setMul4(pl0, jac[0]);
    paa0.add4(pbb0);
    paa0.add4(pl0);
    pl1.setSub4(a->m_linearVel, b->m_linearVel);
    // MATCH-ONLY: pbb1 is the scratch vector for both angular products of this row.
    pbb1.setMul4(a->m_angularVel, jac[4]);
    paa1 = pbb1;
    pbb1.setMul4(b->m_angularVel, jac[5]);
    paa1.add4(pbb1);
    pl1.setMul4(pl1, jac[3]);
    paa1.add4(pl1);
    rhs.x = jac[0].w - ((paa0.x + paa0.y) + paa0.z);
    rhs.y = jac[3].w - ((paa1.x + paa1.y) + paa1.z);
    hkReal max2 = schema[3] * schema[3];
    hkReal i0 = rhs.y * schema[2] + rhs.x * jac[2].w;
    hkReal i1 = rhs.x * schema[2] + rhs.y * jac[5].w;
    hkReal mag2 = i0 * i0 + i1 * i1;
    if (mag2 > max2) {
        hkReal f = 1.0f / hkVector4_sqrtInverse(max2 / mag2);
        schema[4] = f;
        i0 *= f;
        i1 *= f;
    }
    hkSolver_applyImpulse01(i0, i1, jac, a, b, sum);
}

// Map name hkSolver__solve1dLinLimits: a bilateral row pushed only while the velocity error leaves [fr[1], fr[2]].
extern "C" void fn_8029D468(const hkSolverInfo& info, void* temp, hkReal* fr, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    const hkVector4& j0 = jac[0];
    const hkVector4& j1 = jac[1];
    const hkVector4& j2 = jac[2];
    hkVector4 pbb;
    hkVector4 paa;
    hkVector4 pl;
    pl.setSub4(a->m_linearVel, b->m_linearVel);
    paa.setMul4(a->m_angularVel, j1);
    pbb.setMul4(b->m_angularVel, j2);
    pl.setMul4(pl, j0);
    paa.add4(pbb);
    paa.add4(pl);
    hkReal x = j0.w - ((paa.x + paa.y) + paa.z);
    hkReal d = x - fr[1];
    if (d > 0.0f) {
        d *= jac[1].w;
        hkSolver_applyLinearImpulse(d, jac, a, b, sum);
    }
    d = x - fr[2];
    if (d < 0.0f) {
        d *= jac[1].w;
        hkSolver_applyLinearImpulse(d, jac, a, b, sum);
    }
}

// Map name hkSolver__solveLinearMotor (HYPOTHESIS: matched by shape): the linear counterpart of solveAngularMotor
// (same schema layout): the target velocity moves the rhs, the impulse is clamped to the motor's range.
// TODO: clean up (draft).
// MATCH-ONLY: the steppers call this function out of line.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029DA5C(const hkSolverInfo& info, void* temp, hkSolverMotorSchema* schema, hkVector4* jac,
                            hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkReal rhs = jac[0].w;
    hkReal factor = ((const hkSolverStepTemp*)temp)->m_firstFactor.m_value;
    rhs += schema->m_velocity * factor;
    jac[0].w = rhs;
    hkReal dv = fn_80296EF0(jac, a, b, info, schema->m_tau, schema->m_damping);
    hkReal impulse = dv * hkSolver_ja(jac).getSimdAt(3);
    if (impulse > schema->m_maxImpulse) {
        hkReal factor = schema->m_maxImpulse / impulse;
        schema->m_impulseScale = factor;
        impulse = schema->m_maxImpulse;
    } else if (impulse < schema->m_minImpulse) {
        hkReal factor = schema->m_minImpulse / impulse;
        schema->m_impulseScale = factor;
        impulse = schema->m_minImpulse;
    }
    hkSolver_applyLinearImpulse(impulse, jac, a, b, sum);
}
#pragma pop

// HYPOTHESIS: the pulley's impulse is applied by a one-use inline like hkSolver_applyLinearImpulse, with a linear row per
// body.
static inline void hkSolver_applyPulleyImpulse(hkReal impulse, const hkVector4* jac, hkVelocityAccumulator* a,
                                               hkVelocityAccumulator* b, hkReal* sum) {
    const hkVector4& j0 = jac[0];
    const hkVector4& j1 = jac[1];
    const hkVector4& j2 = jac[2];
    const hkVector4& j3 = jac[3];
    hkVector4 da;
    hkVector4 db;
    hkVector4 la;
    hkVector4 lb;
    da.setMul4(impulse, a->unk30);
    db.setMul4(impulse, b->unk30);
    la.setAll(da.w);
    lb.setAll(db.w);
    la.setMul4(la, j0);
    lb.setMul4(lb, j1);
    a->m_linearVel.x += la.x;
    a->m_linearVel.y += la.y;
    a->m_linearVel.z += la.z;
    b->m_linearVel.x -= lb.x;
    b->m_linearVel.y -= lb.y;
    b->m_linearVel.z -= lb.z;
    da.setMul4(da, j2);
    db.setMul4(db, j3);
    a->m_angularVel.x += da.x;
    a->m_angularVel.y += da.y;
    a->m_angularVel.z += da.z;
    b->m_angularVel.x += db.x;
    b->m_angularVel.y += db.y;
    b->m_angularVel.z += db.z;
    hkReal total = *sum;
    *sum = total + impulse;
}

// Map name hkSolver__solvePulley (HYPOTHESIS: matched by shape): one pulley row; the two bodies have their own linear
// Jacobians (jac[0] / jac[1]) and angular ones (jac[2] / jac[3]); impulse = (rhs - J.v) * invJacDiag.
// MATCH-ONLY: with the apply half in a helper this is small enough to be auto-inlined into its callers.
#pragma push
#pragma auto_inline off
extern "C" void fn_8029E1A8(const hkSolverInfo& info, void* schema, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkVector4 dl;
    hkVector4 p3;
    hkVector4 p2;
    hkVector4 p1;
    hkVector4 p0;
    p0.setMul4(a->m_linearVel, jac[0]);
    p1.setMul4(b->m_linearVel, jac[1]);
    p2.setMul4(a->m_angularVel, jac[2]);
    p3.setMul4(b->m_angularVel, jac[3]);
    dl.setSub4(p0, p1);
    p2.add4(p3);
    p2.add4(dl);
    hkSimdReal dot = p2.horizontalAdd3();
    hkSimdReal error = jac[0].w - dot;
    hkReal impulse = error * jac[2](3);
    hkSolver_applyPulleyImpulse(impulse, jac, a, b, sum);
}
#pragma pop

// Map name hkSolver__solveSingleContact: a non-penetration row; only a positive velocity error is corrected.
extern "C" void fn_80299808(const hkSolverInfo& info, void* temp, void* unk, const hkVector4* jac, hkVelocityAccumulator* a,
                            hkVelocityAccumulator* b, hkReal* sum, int* delayed) {
    hkVector4 pbb;
    hkVector4 paa;
    hkVector4 pl;
    pl.setSub4(a->m_linearVel, b->m_linearVel);
    paa.setMul4(a->m_angularVel, jac[1]);
    pbb.setMul4(b->m_angularVel, jac[2]);
    pl.setMul4(pl, jac[0]);
    paa.add4(pbb);
    paa.add4(pl);
    hkReal dot = (paa.x + paa.y) + paa.z;
    hkReal error = jac[0].w - dot;
    int negative = (error < 0.0f) ? 8 : 0;
    if (negative == 0) {
        hkReal impulse = error * jac[1].w;
        // MATCH-ONLY: the apply half reads the impulse by reference, like an inlined applyImpulse.
        const hkReal& applied = impulse;
        hkVector4 da;
        hkVector4 db;
        hkVector4 la;
        hkVector4 lb;
        da.setMul4(applied, a->unk30);
        db.setMul4(applied, b->unk30);
        la.setAll(da.w);
        lb.setAll(db.w);
        la.setMul4(la, jac[0]);
        lb.setMul4(lb, jac[0]);
        a->m_linearVel.x += la.x;
        a->m_linearVel.y += la.y;
        a->m_linearVel.z += la.z;
        b->m_linearVel.x -= lb.x;
        b->m_linearVel.y -= lb.y;
        b->m_linearVel.z -= lb.z;
        da.setMul4(da, jac[1]);
        db.setMul4(db, jac[2]);
        a->m_angularVel.x += da.x;
        a->m_angularVel.y += da.y;
        a->m_angularVel.z += da.z;
        b->m_angularVel.x += db.x;
        b->m_angularVel.y += db.y;
        b->m_angularVel.z += db.z;
        *sum += impulse;
    }
}

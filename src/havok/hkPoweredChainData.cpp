// Havok powered chain constraints.
// MATCH-ONLY: Load both pivots in x, y, z order, as in hkBallSocketChainData.
#define HK_TRANSFORM_POS_LOAD_XYZ
#define HK_QUATERNION_SETMUL_REAL_REFS
#include <havok/hkPoweredChainData.h>
#include <havok/hkConstraintMotor.h>
#include <string.h>
#include <havok/hkMotion.h>
#include <types.h>

#include <havok/hkConstraintQueryIn.h>
#include <havok/hkQuaternion.h>
#include <havok/hkRotation.h>
#include <havok/hkMotorBuildJacobian.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkRegistry.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>

void hkPoweredChainData::finishLoadedObjecthkPoweredChainData(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkPoweredChainData(flag);
}

void hkPoweredChainData::cleanupLoadedObjecthkPoweredChainData(void* self) {
    ((hkBaseObject*)self)->~hkBaseObject();
}

// Called out of line during registration.
#pragma push
#pragma auto_inline off
const void* hkPoweredChainData::getVtablehkPoweredChainData() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[sizeof(hkPoweredChainData)] __attribute__((aligned(16)));
    ::new (buf) hkPoweredChainData(flag);
    const void* vtable;
    __memcpy(&vtable, buf, sizeof(vtable));
    return vtable;
}
#pragma pop

hkPoweredChainData::hkPoweredChainData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag), m_chain(flag) {
    m_bridgeAtom.init(m_bridgeAtom.m_constraintData);
    m_bridgeAtom.init(this);
}

hkPoweredChainData::~hkPoweredChainData() {
    for (int i = 0; i < m_chain.getSize(); i++) {
        for (int j = 0; j < 3; j++) {
            hkConstraintMotor* motor = m_chain[i].m_motors[j];
            if (motor) {
                motor->removeReference();
            }
        }
    }
}

// Helper bodies adapted from https://github.com/jj-link/brawl.
int hkPoweredChainData::getType() const {
    return 102;
}

// TODO: cleanup (shape from jj-link/brawl fn_802DAD7C)
extern "C" void fn_802DAD7C(float* d, const float* s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// Info block: the sizes are linear in the chain length n.
void hkPoweredChainData::getConstraintInfo(hkConstraintInfo* info) const {
    ((hkConstraintInfoWithAtoms*)info)->unk10 = (void*)&m_bridgeAtom;
    ((hkConstraintInfoWithAtoms*)info)->unk14 = (u32)((u8*)&m_chain - (u8*)&m_bridgeAtom);
    info->clear();
    info->addHeader();
    int n = m_chain.m_size;
    int nb = n + 1;
    info->m_sizeOfSchemas += nb * 4 + n * 0x4C + 0x18;
    info->m_sizeOfJacobians += nb * 0x20;
    info->m_sizeOfJacobians += n * 0x20;
    info->m_numSolverResults = n * 6;
    // MATCH-ONLY: align the first product so MWCC keeps the two Jacobian contributions separate.
    int x __attribute__((aligned(16))) = n * 0xF0;
    int y = n * 0x3C0;
    info->m_sizeOfJacobians += x + y;
}

void hkPoweredChainData::getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& out) const {
    s32 n = m_chain.m_size;
    s32 a = n * 6;
    out.unk04 = a;
    s32 b = ((n + 3) & ~3) + a * 8;
    out.unk00 = b + n * 16;
}

void* hkPoweredChainData::getConstraintFlags(void* base) const {
    return (u8*)base + ((m_chain.m_size * 6) << 3);
}

// hkConstraintInstance::getRuntime (m_internal->m_runtime), hkMatrix3::getColumn
// TODO: cleanup (shape from jj-link/brawl fn_802DAE54)
extern "C" void* fn_802DAE54(const char* p) { return *(void* const*)(*(const char* const*)(p + 0x28) + 0x20); }

// TODO: cleanup (shape from jj-link/brawl fn_802DB55C)
extern "C" inline void* fn_802DB55C(const char* p) { return *(void* const*)(p + 0x14); }

extern "C" inline int fn_802DB564(int arg0, int arg1) {
    return arg0 + arg1;
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB56C)
extern "C" inline int fn_802DB56C(const char* p) { return *(const int*)(p + 0x4); }

// TODO: cleanup (shape from jj-link/brawl fn_802DB574)
extern "C" inline char* fn_802DB574(char* p) { return p + 0xA0; }

extern "C" inline void fn_802DB57C(int* arg0, int arg1, int arg2) {
    *arg0 = arg2 - arg1;
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB590)
extern "C" inline void* fn_802DB590(void* const* p) { return *p; }

// TODO: cleanup (shape from jj-link/brawl getRotation__11hkTransformCFv)
extern "C" inline void* getRotation__11hkTransformCFv(void* t) { return t; }

extern "C" void set__9hkVector4Fffff(float* p, float a, float b, float c, float d);
extern "C" float fn_802DB704(const float* v);
extern "C" void fn_802DB728(const hkVector4* a, const hkVector4* b, hkVector4* out);
extern "C" void fn_802DB804(float* a, const float* b);
extern "C" void setNeg3__9hkVector4FRC9hkVector4(float* d, const float* s);
extern "C" void fn_802DB878(void*);
namespace jj_802DB87C { extern "C" void __ct__9hkVector4FRC9hkVector4(float* dst, const float* src); }
extern "C" char* fn_802DB8A0(char* p, int i);
namespace jj_fn_802DB8B4 { extern "C" void fn_802DB8B4(float* a, const float* b, float** c, float* d); }
struct hkFloat4A_802DB910;
extern "C" void fn_802DB910(hkFloat4A_802DB910* a, hkFloat4A_802DB910* b);
extern "C" void fn_802DB97C(void** p, void* v);
extern "C" void fn_802DB984(int* destination, const int* source);
namespace jj_fn_802DB990 { struct fn_802DB990_work; }
namespace jj_fn_802DB990 { extern "C" void fn_802DB990(fn_802DB990_work* self, void* value); }
namespace jj_fn_802DB9AC { extern "C" u32 fn_802DB9AC(void* self); }
namespace jj_fn_802DB9B4 { extern "C" u32 fn_802DB9B4(void* self); }
struct hkInplaceArrayHeader_802DB9BC;
extern "C" void fn_802DB9BC(hkInplaceArrayHeader_802DB9BC* a, int size);
namespace jj_fn_802DB9D8 { struct Array; }
namespace jj_fn_802DB9D8 { extern "C" Array* fn_802DB9D8(Array* self, int flag); }
namespace jj_fn_802DBA6C { struct Fn802DBA6C_Class; }
namespace jj_fn_802DBA6C { extern "C" void fn_802DBA6C(Fn802DBA6C_Class* self, s32 arg1); }
namespace jj_fn_802DBAD4 { extern "C" void* fn_802DBAD4(void** p, int index); }
struct hkWordArray_802DBAE4;
extern "C" void fn_802DBAE4(hkWordArray_802DBAE4* array, const int* value);
namespace jj_fn_802DBB04 { extern "C" void fn_802DBB04(void* self, u32 value); }
namespace jj_fn_802DBB0C { extern "C" void fn_802DBB0C(unsigned int* dst, const unsigned int* src); }
namespace jj_fn_802DBB28 { extern "C" void fn_802DBB28(float* dst, float* src); }
namespace jj_fn_802DBB34 { extern "C" void fn_802DBB34(int* destination, const int* source); }
namespace jj_fn_802DBB40 { extern "C" void fn_802DBB40(int* destination, const int* source); }
extern "C" void fn_802DBB4C(hkWordArray_802DBAE4* array, const int* value);
namespace jj_fn_802DBBB8 { extern "C" u32 fn_802DBBB8(void* self); }
namespace jj_fn_802DBBC0 { extern "C" u32 fn_802DBBC0(void* self); }
namespace jj_fn_802DBBC8 { extern "C" u32 fn_802DBBC8(void* self); }
namespace jj_fn_802DBBD0 { extern "C" void fn_802DBBD0(void* p); }
namespace jj_fn_802DBBE0 { struct Vec2f; }
namespace jj_fn_802DBBE0 { extern "C" void fn_802DBBE0(Vec2f *dst, const Vec2f *src); }
namespace jj_fn_802DBBF4 { extern "C" void *fn_802DBBF4(void *self, int index); }
namespace jj_fn_802DBC04 { extern "C" void fn_802DBC04(int* destination, const int* source); }
namespace jj_fn_802DBC10 { extern "C" u32 fn_802DBC10(void* self); }
namespace jj_fn_802DBC18 { extern "C" u32 fn_802DBC18(void* self); }

void hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, void* solverResults,
                        int solverResultStride);
void hkEndConstraints();
void hkLoadVelocityAccumulators(const hkConstraintQueryIn& in);

namespace hkPoweredChainBuild {
extern "C" void* fn_80289814(void* padSpu);
extern "C" void fn_8028965C(void* dst, const hkConstraintQueryIn& src);
extern "C" void fn_8029875C(void* padSpu, const void* value);
extern "C" void* fn_80296ED8(void* base, int offset);
extern "C" float* fn_80297488(void* quaternion, int i);
extern "C" void fn_8029873C(void* padSpu, float value);
extern "C" void fn_802DAA68(void* array, int flag);
extern "C" void fn_802887A8(void* axis, void* in, void* jacobians, void* motorInput);
extern "C" void fn_8028F1A8(const hkVector4& pivotA, const hkVector4& pivotB, const void* in, hkConstraintQueryOut& out,
                            hkReal maxAllowedErrorDistance);
extern "C" void* fn_8028D8B4(void* p, int v);
extern "C" void fn_80290594(void* params, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

struct Storage16 {
    u8 m_bytes[16];
} __attribute__((aligned(16)));

typedef void* (*PtrFn1)(void*);
typedef void* (*PtrFn2)(void*, void*);
typedef void* (*PtrFnI)(void*, int);
typedef void (*VoidFn2)(void*, const void*);
typedef void* (*PtrFn3)(void*, const void*, const void*);
typedef void (*VoidFn3)(void*, const void*, const void*);
typedef int (*IntFn2)(int, int);

} // namespace hkPoweredChainBuild

#pragma push
// BYTES: the original builder calls the small accessors out of line.
#pragma dont_inline on
void hkPoweredChainData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    using namespace hkPoweredChainBuild;
    hkBeginConstraints(in, out, fn_80289814((void*)&in.unk44), 8);
    int resultIndex;
    int motorOffset; // byte offset in the link's three motor pointers
    int rowOffset;
    int quatOffset; // in floats
    hkJacobianSchema* schemas = out.m_jacobianSchemas;

    char inCopyStorage[0x54] __attribute__((aligned(16)));
    fn_8028965C(inCopyStorage, in);
    void* nullPtr;
    ((VoidFn2)fn_802DB984)(inCopyStorage + 0x40, ((PtrFn2)fn_802DB97C)(&nullPtr, 0));
    ((PtrFn2)fn_8028D8B4)(inCopyStorage + 0x44, 0);
    char offsetsStorage[0x8c];
    ((PtrFn2)jj_fn_802DB990::fn_802DB990)(offsetsStorage, 0);
    hkJacobianElement* jacobians = out.m_jacobians;

    char* accumulators;
    char* instance = (char*)((PtrFn1)jj_fn_802DB9AC::fn_802DB9AC)((void*)&in.unk40);
    char* entityA = (char*)((PtrFn1)fn_802DB55C)(instance);
    accumulators = (char*)((IntFn2)fn_802DB564)(
        (int)((PtrFn1)jj_fn_802DB9B4::fn_802DB9B4)((void*)&in.m_bodyA), -*(int*)(entityA + 0x1b0));
    char* chainedEntities = instance + 0x2c;
    int numConstraints = ((int (*)(void*))fn_802DB56C)(chainedEntities) - 1;
    char motorsStorage[0x98c];
    ((PtrFnI)fn_802DB9BC)(motorsStorage, 0);
    ((PtrFnI)jj_fn_802DBA6C::fn_802DBA6C)(motorsStorage, numConstraints);
    {
        char* entity = *(char**)((PtrFnI)jj_fn_802DBAD4::fn_802DBAD4)(chainedEntities, 0);
        const hkMotion* motion = (const hkMotion*)((PtrFn1)fn_802DB574)(entity);
        fn_8029875C(inCopyStorage + 0x2c,
                    (void*)((IntFn2)fn_802DB564)((int)accumulators, *(int*)(entity + 0x1b0)));
        int offset;
        ((VoidFn2)fn_802DBAE4)(offsetsStorage,
            ((PtrFn3)fn_802DB57C)(&offset, accumulators,
                (const hkVelocityAccumulator*)((const hkConstraintQueryIn*)inCopyStorage)->m_bodyB));
        ((VoidFn2)jj_fn_802DBB04::fn_802DBB04)(inCopyStorage + 0x34, &motion->getTransform());
    }
    hkConstraintQueryOut outCopy;
    ((VoidFn2)jj_fn_802DBB0C::fn_802DBB0C)(&outCopy, &out);
    outCopy.m_jacobians = (hkJacobianElement*)fn_80296ED8(((PtrFn1)fn_802DB590)(&out), numConstraints * 0x90);
    ((VoidFn2)jj_fn_802DBB28::fn_802DBB28)(inCopyStorage + 0x1c, inCopyStorage + 0x08);
    fn_8029873C(inCopyStorage + 0x20, 1.0f);

    int i = 0;
    quatOffset = 0;
    resultIndex = 3;
    for (; i < numConstraints; i++) {
        ((VoidFn2)jj_fn_802DBB34::fn_802DBB34)(inCopyStorage + 0x28, inCopyStorage + 0x2c);
        ((VoidFn2)jj_fn_802DBB40::fn_802DBB40)(inCopyStorage + 0x30, inCopyStorage + 0x34);
        {
            char* entity = *(char**)((PtrFnI)jj_fn_802DBAD4::fn_802DBAD4)(chainedEntities, i + 1);
            const hkMotion* motion = (const hkMotion*)((PtrFn1)fn_802DB574)(entity);
            fn_8029875C(inCopyStorage + 0x2c,
                        (void*)((IntFn2)fn_802DB564)((int)accumulators, *(int*)(entity + 0x1b0)));
            int offset;
            ((VoidFn2)fn_802DBB4C)(offsetsStorage,
                ((PtrFn3)fn_802DB57C)(&offset, accumulators,
                    (const hkVelocityAccumulator*)((const hkConstraintQueryIn*)inCopyStorage)->m_bodyB));
            ((VoidFn2)jj_fn_802DBB04::fn_802DBB04)(inCopyStorage + 0x34, &motion->getTransform());
        }
        hkVector4 pivotA;
        pivotA._setTransformedPos(*(const hkTransform*)((PtrFn1)jj_fn_802DBBB8::fn_802DBBB8)(inCopyStorage + 0x30),
                                  m_chain[i].m_pivotInA);
        hkVector4 pivotB;
        pivotB._setTransformedPos(*(const hkTransform*)((PtrFn1)jj_fn_802DBBB8::fn_802DBBB8)(inCopyStorage + 0x34),
                                  m_chain[i].m_pivotInB);
        hkLoadVelocityAccumulators(*(const hkConstraintQueryIn*)inCopyStorage);
        fn_8028F1A8(pivotA, pivotB, inCopyStorage, out, m_maxErrorDistance);
        out.m_jacobianSchemas = schemas;

        hkQuaternion rotA;
        rotA.set(*(const hkRotation*)((PtrFn1)getRotation__11hkTransformCFv)(
            ((PtrFn1)jj_fn_802DBBC0::fn_802DBBC0)(inCopyStorage + 0x30)));
        hkQuaternion rotB;
        rotB.set(*(const hkRotation*)((PtrFn1)getRotation__11hkTransformCFv)(
            ((PtrFn1)jj_fn_802DBBC0::fn_802DBBC0)(inCopyStorage + 0x34)));
        if (m_chain[i].m_switchBodies) {
            ((PtrFn2)fn_802DB910)(&rotA, &rotB);
        }
        hkQuaternion rotBInC;
        rotBInC.setMul(rotB, m_chain[i].m_rotation);
        ((VoidFn2)fn_802DAD7C)(&rotB, &rotBInC);
        hkQuaternion* target = &m_chain[i].m_target;
        float* runtimeQuat = (float*)getMotorRuntimeQuaternions(
                                 ((PtrFn1)jj_fn_802DBBC8::fn_802DBBC8)((void*)&in.unk44)) +
                             quatOffset;
        hkQuaternion previous;
        ((void (*)(void*, float, float, float, float))set__9hkVector4Fffff)(&previous, runtimeQuat[0], runtimeQuat[1],
                                                                   runtimeQuat[2], runtimeQuat[3]);
        if (0.0f == ((float (*)(const void*))fn_802DB704)(&previous)) {
            ((VoidFn2)fn_802DAD7C)(&previous, target);
        }
        hkQuaternion targetInWorld;
        targetInWorld.setMul(rotA, *target);
        hkQuaternion previousInWorld;
        previousInWorld.setMul(rotA, previous);
        runtimeQuat[0] = *fn_80297488(target, 0);
        runtimeQuat[1] = *fn_80297488(target, 1);
        runtimeQuat[2] = *fn_80297488(target, 2);
        runtimeQuat[3] = *fn_80297488(target, 3);
        hkVector4 targetError;
        ((VoidFn3)fn_802DB728)(&rotB, &targetInWorld, &targetError);
        hkVector4 previousError;
        ((VoidFn3)fn_802DB728)(&rotB, &previousInWorld, &previousError);
        ((VoidFn2)fn_802DB804)(&targetError, &previousError);
        if (m_chain[i].m_switchBodies) {
            ((VoidFn2)setNeg3__9hkVector4FRC9hkVector4)(&targetError, &targetError);
            ((VoidFn2)setNeg3__9hkVector4FRC9hkVector4)(&previousError, &previousError);
        }
        char rotationStorage[0x30] __attribute__((aligned(16)));
        ((PtrFn1)fn_802DB878)(rotationStorage);
        ((hkRotation*)rotationStorage)->set(rotB);

        int j;
        for (j = 0, motorOffset = 0, rowOffset = 0; j < 3; j++, rowOffset += 0x18, motorOffset += sizeof(hkConstraintMotor*)) {
            Storage16 axis;
            jj_802DB87C::__ct__9hkVector4FRC9hkVector4((float*)&axis,
                                                       (const float*)((PtrFnI)fn_802DB8A0)(rotationStorage, j));
            char* results = (char*)getSolverResults((hkConstraintRuntime*)((PtrFn1)fn_802DAE54)(instance));
            char motorInput[0x18];
            ((PtrFn1)jj_fn_802DBBD0::fn_802DBBD0)(motorInput);
            fn_802887A8(&axis, inCopyStorage, ((const hkConstraintQueryOut&)outCopy).m_jacobians.operator hkJacobianElement*(), motorInput);
            *(char**)(motorInput + 4) = inCopyStorage;
            ((VoidFn2)jj_fn_802DBBE0::fn_802DBBE0)(motorInput + 8, results + (j + resultIndex) * 8);
            *(float*)(motorInput + 0x10) = targetError(j);
            *(float*)(motorInput + 0x14) = previousError(j);
            char motorOutput[0x18];
            ((hkMotorBuildJacobian*)*(hkConstraintMotor**)((char*)m_chain[i].m_motors + motorOffset))
                ->hkCalcMotorData((const u8*)motorInput, (float*)motorOutput);
            ((void (*)(void*, void*, void*, void*))jj_fn_802DB8B4::fn_802DB8B4)(
                motorOutput, inCopyStorage, &outCopy,
                (char*)((PtrFnI)jj_fn_802DBBF4::fn_802DBBF4)(motorsStorage, i) + rowOffset + 4);
            outCopy.m_jacobianSchemas = schemas;
        }
        quatOffset += 4;
        resultIndex += 6;
    }
    ((VoidFn2)jj_fn_802DBC04::fn_802DBC04)(&out, &outCopy);

    u8* flags = (u8*)getConstraintFlags(((PtrFn1)fn_802DAE54)(instance));
    {
        for (int i = 0; i < numConstraints; i++) {
            *(u8*)((PtrFnI)jj_fn_802DBBF4::fn_802DBBF4)(motorsStorage, i) = flags[i];
        }
    }
    struct Params {
        int m_numConstraints;
        hkReal m_tau;
        hkReal m_damping;
        hkReal m_cfm[4];
        void* m_accumulatorOffsets;
        char* m_accumulators;
        void* m_motors;
        hkReal m_unk28;
        u8* m_flags;
        hkJacobianElement* m_rows;
    } params;
    params.m_numConstraints = numConstraints;
    params.m_tau = m_tau;
    params.m_damping = m_damping;
    params.m_cfm[0] = m_cfm[0];
    params.m_cfm[1] = m_cfm[1];
    params.m_cfm[2] = m_cfm[2];
    params.m_cfm[3] = m_cfm[3];
    params.m_accumulatorOffsets = ((PtrFn1)jj_fn_802DBC10::fn_802DBC10)(offsetsStorage);
    params.m_accumulators = accumulators;
    params.m_motors = ((PtrFn1)jj_fn_802DBC18::fn_802DBC18)(motorsStorage);
    params.m_unk28 = 0.0f;
    params.m_flags = flags;
    params.m_rows = jacobians;
    fn_80290594(&params, in, out);
    ((PtrFnI)jj_fn_802DB9D8::fn_802DB9D8)(motorsStorage, -1);
    hkEndConstraints();
    fn_802DAA68(offsetsStorage, -1);
}
#pragma pop

// hkVector4::set, hkQuaternion::operator=, hkVector4::lengthSquared4, setNeg3, sub4
// TODO: cleanup (shape from jj-link/brawl set__9hkVector4Fffff)
extern "C" void set__9hkVector4Fffff(float* p, float a, float b, float c, float d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}

void* hkPoweredChainData::getMotorRuntimeQuaternions(void* base) const {
    s32 n = m_chain.m_size;
    s32 a = n * 6;
    return (((n + 3) & ~3)) + ((u8*)base + (a << 3));
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB704)
extern "C" float fn_802DB704(const float* v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
}

// HYPOTHESIS: the four-lane dot product read through the const element accessor, like hkVector4::dot3Lanes. The name is ours.
static inline hkSimdReal hkPoweredChain_dot4Lanes(const hkVector4& a, const hkVector4& b) {
    return a(0) * b(0) + a(1) * b(1) + a(2) * b(2) + a(3) * b(3);
}

// hkQuaternion::estimateAngleToLs: twice the vector part of a * conj(b) (w lane: twice b.w * a.w - a.w * b.w),
// negated when the two quaternions point into opposite hemispheres.
// TODO: clean up: hkQuaternion member once the unit's callers are written (map name; weak copy).
extern "C" void fn_802DB728(const hkVector4* a, const hkVector4* b, hkVector4* out) {
    out->setCross(*a, *b);
    out->addMul4(b->w, *a);
    out->subMul4(a->w, *b);
    out->setAdd4(*out, *out);
    hkReal dot = hkPoweredChain_dot4Lanes(*b, *a);
    int mask = dot < 0.0f ? 8 : 0;
    if (mask) {
        out->setNeg4(*out);
    }
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB804)
extern "C" void fn_802DB804(float* a, const float* b) {
    a[0] = a[0] - b[0];
    a[1] = a[1] - b[1];
    a[2] = a[2] - b[2];
    a[3] = a[3] - b[3];
}

// TODO: cleanup (shape from jj-link/brawl setNeg3__9hkVector4FRC9hkVector4)
extern "C" void setNeg3__9hkVector4FRC9hkVector4(float* d, const float* s) {
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
    d[3] = s[3];
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB878)
extern "C" void fn_802DB878(void*) {}

// TODO: clean up, give variables real names
namespace jj_802DB87C {
extern "C" {
void __ct__9hkVector4FRC9hkVector4(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
}
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB8A0)
extern "C" char* fn_802DB8A0(char* p, int i) { return p + i * 16; }

hkSolverResults* hkPoweredChainData::getSolverResults(hkConstraintRuntime* runtime) const {
    return reinterpret_cast<hkSolverResults*>(runtime);
}

// fn_802DB8B4: body from https://github.com/jj-link/brawl src/havok/fn_802DB8B4.cpp (namespaced; labels as in our symbols).
namespace jj_fn_802DB8B4 {
// TODO: cleanup (shape from jj-link/brawl fn_802DB8B4)
extern "C" void fn_802DB8B4(float* a, const float* b, float** c, float* d) {
    const float s = b[1];
    const float s2 = b[2];
    float* const p = *c;
    d[1] = a[2] * s;
    d[2] = a[3] * s;
    d[3] = a[1];
    d[4] = a[4];
    d[5] = a[5];
    d[0] = 1.0f;
    p[7] = a[0] * s2;
    *c = p + 8;
}
} // namespace jj_fn_802DB8B4

// Shape from https://github.com/jj-link/brawl src/havok/fn_802DB910.cpp.
// hkAlgorithm::swap<hkQuaternion>
struct hkFloat4A_802DB910 {
    float x, y, z, w;
} __attribute__((aligned(16)));
// TODO: cleanup (shape from jj-link/brawl fn_802DB910)
extern "C" void fn_802DB910(hkFloat4A_802DB910* a, hkFloat4A_802DB910* b) {
    hkFloat4A_802DB910 temp;
    temp.x = a->x;
    temp.y = a->y;
    temp.z = a->z;
    temp.w = a->w;
    *a = *b;
    *b = temp;
}

// TODO: cleanup (shape from jj-link/brawl fn_802DB97C)
extern "C" void fn_802DB97C(void** p, void* v) { *p = v; }

extern "C" void fn_802DB984(int* destination, const int* source)
{
    *destination = *source;
}

// fn_802DB990: body from https://github.com/jj-link/brawl src/havok/fn_802DB990.cpp (namespaced).
namespace jj_fn_802DB990 {
struct fn_802DB990_work {
    void* m0;
    void* m4;
    unsigned int m8;
};

// TODO: cleanup (shape from jj-link/brawl fn_802DB990)
extern "C" void fn_802DB990(fn_802DB990_work* self, void* value)
{
    self->m0 = (char*)self + 0xc;
    self->m4 = value;
    self->m8 = 0x80000020;
}
} // namespace jj_fn_802DB990

// fn_802DB9AC: body from https://github.com/jj-link/brawl src/havok/fn_802DB9AC.cpp (namespaced).
namespace jj_fn_802DB9AC {
// TODO: cleanup (shape from jj-link/brawl fn_802DB9AC)
extern "C" u32 fn_802DB9AC(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DB9AC

// fn_802DB9B4: body from https://github.com/jj-link/brawl src/havok/fn_802DB9B4.cpp (namespaced).
namespace jj_fn_802DB9B4 {
// TODO: cleanup (shape from jj-link/brawl fn_802DB9B4)
extern "C" u32 fn_802DB9B4(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DB9B4

struct hkInplaceArrayHeader_802DB9BC {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// TODO: cleanup (shape from jj-link/brawl fn_802DB9BC)
extern "C" void fn_802DB9BC(hkInplaceArrayHeader_802DB9BC* a, int size) {
    a->m_data = (char*)a + 0xC;
    a->m_size = size;
    a->m_capacityAndFlags = 0x80000020;
}

// fn_802DB9D8: body from https://github.com/jj-link/brawl src/havok/fn_802DB9D8.cpp (namespaced; memory singletons rebound to our names).
namespace jj_fn_802DB9D8 {
class SoHeapAllocator {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void free(void*, unsigned int, int);
};

struct Array {
    void* data;
    int size;
    unsigned int raw;

    bool isOwned() const {
        return (raw & 0x80000000) == 0;
    }

    void dealloc() {
        hkThreadMemory::s_instance->deallocateChunk(data, (raw & 0x3FFFFFFF) * 0x4C, 0x15);
    }

    ~Array() {
        if (isOwned())
            dealloc();
    }
};

// TODO: cleanup (shape from jj-link/brawl fn_802DB9D8)
extern "C" Array* fn_802DB9D8(Array* self, int flag) {
    if (self) {
        self->~Array();
        if (flag > 0)
            ((SoHeapAllocator*)hkMemory::s_instance)->free(self, 0x98c, 0x15);
    }
    return self;
}
} // namespace jj_fn_802DB9D8

// fn_802DBA6C: body from https://github.com/jj-link/brawl src/havok/fn_802DBA6C.cpp (namespaced).
namespace jj_fn_802DBA6C {
extern "C" void fn_8027CD94(void* a, s32 b, s32 c);

struct Fn802DBA6C_Class {
    s32 m_unk0;
    s32 m_unk4;
    s32 m_unk8;
};

// TODO: cleanup (shape from jj-link/brawl fn_802DBA6C)
extern "C" void fn_802DBA6C(Fn802DBA6C_Class* self, s32 arg1) {
    s32 val = self->m_unk8 & 0x3FFFFFFF;
    if (val < arg1) {
        s32 doubled = val * 2;
        hkArrayUtil::_reserve((hkArrayBase*)self, (arg1 < doubled) ? doubled : arg1, 0x4C);
    }
    self->m_unk4 = arg1;
}
} // namespace jj_fn_802DBA6C

// fn_802DBAD4: body from https://github.com/jj-link/brawl src/havok/fn_802DBAD4.cpp (namespaced).
namespace jj_fn_802DBAD4 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBAD4)
extern "C" void* fn_802DBAD4(void** p, int index) {
    return (char*)*p + index * 4;
}
} // namespace jj_fn_802DBAD4

// hkArray<4-byte>::pushBackUnchecked (weak copy).
struct hkWordArray_802DBAE4 {
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void fn_802DBAE4(hkWordArray_802DBAE4* array, const int* value) {
    int& slot = array->m_data[array->m_size++];
    slot = *value;
}

// fn_802DBB04: body from https://github.com/jj-link/brawl src/havok/fn_802DBB04.cpp (namespaced).
namespace jj_fn_802DBB04 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBB04)
extern "C" void fn_802DBB04(void* self, u32 value) {
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0) = value;
}
} // namespace jj_fn_802DBB04

// fn_802DBB0C: body from https://github.com/jj-link/brawl src/havok/fn_802DBB0C.cpp (namespaced).
namespace jj_fn_802DBB0C {
// TODO: cleanup (shape from jj-link/brawl fn_802DBB0C)
extern "C" void fn_802DBB0C(unsigned int* dst, const unsigned int* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
} // namespace jj_fn_802DBB0C

// fn_802DBB28: body from https://github.com/jj-link/brawl src/havok/fn_802DBB28.cpp (namespaced).
namespace jj_fn_802DBB28 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBB28)
extern "C" void fn_802DBB28(float* dst, float* src) {
    dst[0] = src[0];
}
} // namespace jj_fn_802DBB28

// fn_802DBB34: body from https://github.com/jj-link/brawl src/havok/fn_802DBB34.cpp (namespaced).
namespace jj_fn_802DBB34 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBB34)
extern "C" void fn_802DBB34(int* destination, const int* source)
{
    *destination = *source;
}
} // namespace jj_fn_802DBB34

// fn_802DBB40: body from https://github.com/jj-link/brawl src/havok/fn_802DBB40.cpp (namespaced).
namespace jj_fn_802DBB40 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBB40)
extern "C" void fn_802DBB40(int* destination, const int* source)
{
    *destination = *source;
}
} // namespace jj_fn_802DBB40

// hkArray<4-byte>::pushBack (weak copy).
extern "C" void fn_802DBB4C(hkWordArray_802DBAE4* array, const int* value) {
    if (array->m_size == (array->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil::_reserveMore((hkArrayBase*)array, 4);
    }
    int& slot = array->m_data[array->m_size++];
    slot = *value;
}

// fn_802DBBB8: body from https://github.com/jj-link/brawl src/havok/fn_802DBBB8.cpp (namespaced).
namespace jj_fn_802DBBB8 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBBB8)
extern "C" u32 fn_802DBBB8(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DBBB8

// fn_802DBBC0: body from https://github.com/jj-link/brawl src/havok/fn_802DBBC0.cpp (namespaced).
namespace jj_fn_802DBBC0 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBBC0)
extern "C" u32 fn_802DBBC0(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DBBC0

// fn_802DBBC8: body from https://github.com/jj-link/brawl src/havok/fn_802DBBC8.cpp (namespaced).
namespace jj_fn_802DBBC8 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBBC8)
extern "C" u32 fn_802DBBC8(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DBBC8

// fn_802DBBD0: body from https://github.com/jj-link/brawl src/havok/fn_802DBBD0.cpp (namespaced).
namespace jj_fn_802DBBD0 {
extern "C" {

// TODO: cleanup (shape from jj-link/brawl fn_802DBBD0)
extern "C" void fn_802DBBD0(void* p) {
    float x = 0.0f;
    *(float*)((char*)p + 8) = x;
    *(float*)((char*)p + 12) = x;
}
}
} // namespace jj_fn_802DBBD0

// fn_802DBBE0: body from https://github.com/jj-link/brawl src/havok/fn_802DBBE0.cpp (namespaced).
namespace jj_fn_802DBBE0 {
typedef struct Vec2f {
    float x;
    float y;
} Vec2f;

// TODO: cleanup (shape from jj-link/brawl fn_802DBBE0)
extern "C" void fn_802DBBE0(Vec2f *dst, const Vec2f *src)
{
    dst->x = src->x;
    dst->y = src->y;
}
} // namespace jj_fn_802DBBE0

// fn_802DBBF4: body from https://github.com/jj-link/brawl src/havok/fn_802DBBF4.cpp (namespaced).
namespace jj_fn_802DBBF4 {
extern "C" {
// TODO: cleanup (shape from jj-link/brawl fn_802DBBF4)
extern "C" void *fn_802DBBF4(void *self, int index)
{
    char *base = *(char **)self;
    return base + index * 0x4c;
}
}
} // namespace jj_fn_802DBBF4

// fn_802DBC04: body from https://github.com/jj-link/brawl src/havok/fn_802DBC04.cpp (namespaced).
namespace jj_fn_802DBC04 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBC04)
extern "C" void fn_802DBC04(int* destination, const int* source)
{
    *destination = *source;
}
} // namespace jj_fn_802DBC04

// fn_802DBC10: body from https://github.com/jj-link/brawl src/havok/fn_802DBC10.cpp (namespaced).
namespace jj_fn_802DBC10 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBC10)
extern "C" u32 fn_802DBC10(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DBC10

// fn_802DBC18: body from https://github.com/jj-link/brawl src/havok/fn_802DBC18.cpp (namespaced).
namespace jj_fn_802DBC18 {
// TODO: cleanup (shape from jj-link/brawl fn_802DBC18)
extern "C" u32 fn_802DBC18(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0);
}
} // namespace jj_fn_802DBC18

hkStaticTypeInfo hkPoweredChainDataTypeInfo("hkPoweredChainData",
                                           hkPoweredChainData::finishLoadedObjecthkPoweredChainData,
                                           hkPoweredChainData::cleanupLoadedObjecthkPoweredChainData,
                                           hkPoweredChainData::getVtablehkPoweredChainData());

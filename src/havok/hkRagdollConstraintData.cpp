// Havok translation unit hkRagdollConstraintData.o (main.dol 0x80325BB0-0x80325FDC).
// Functions in address order:
//   0x80325BB0    32  finishLoadedObjecthkRagdollConstraintData
//   0x80325BD0    20  cleanupLoadedObjecthkRagdollConstraintData
//   0x80325BE4    60  getVtablehkRagdollConstraintData
//   0x80325C20    20  getConstraintInfo
//   0x80325C34    20  getRuntimeInfo
//   0x80325C48   396  isValid
//   0x80325DD4   100  getConstraintFrameA
//   0x80325E38   100  getConstraintFrameB
//   0x80325E9C   232  __dt
//   0x80325F84     8  getType
//   0x80325F8C    80  __sinit_\hkRagdollConstraintData_cpp
#include <havok/hkRagdollConstraintData.h>
#include <havok/hkRegistry.h>

// Constraint info block copied from the data at 0x10 (0x12A bytes). Helper lives in another TU.

void hkRagdollConstraintData::finishLoadedObjecthkRagdollConstraintData(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkRagdollConstraintData(flag);
}

// Virtual destructor call with the delete flag.
void cleanupLoadedObjecthkRagdollConstraintData(hkRagdollConstraintData* self) {
    ((hkBaseObject*)self)->~hkBaseObject();
}

#pragma push
#pragma auto_inline off
const void* hkRagdollConstraintData::getVtablehkRagdollConstraintData() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x140] __attribute__((aligned(16)));
    ::new (buf) hkRagdollConstraintData(flag);
    return *(const void**)buf;
}

void hkRagdollConstraintData::getConstraintInfo(hkConstraintInfo* info) {
    u8* end = (u8*)this + 0x13A;
    getConstraintInfoUtil((const hkConstraintAtom*)m_unk10, (u32)(end - m_unk10), *(ConstraintInfo*)info);
}

void hkRagdollConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& infoOut) const {
    infoOut.unk04 = 0xC;
    infoOut.unk00 = 0x70;
}

// Validity chain: each test runs only when the previous one passed.
hkBool hkRagdollConstraintData::isValid() const {
    // MATCH-ONLY: the original pool holds these two constants before the tolerance.
    (void)0.0f;
    (void)-100.0f;
    // MATCH-ONLY: the original frame is aligned to 16 bytes.
    int dummy __attribute__((aligned(16))) = 0;
    hkBool valid = true;
    valid = valid && static_cast<const hkRotation&>(m_constraintFrameA).isOrthonormal(0.001f);
    valid = valid && static_cast<const hkRotation&>(m_constraintFrameB).isOrthonormal(0.001f);
    valid = valid && m_unk118 == -100.0f;
    valid = valid && m_unk11C >= 0.0f;
    valid = valid && m_unk11C < 3.1415927f;
    valid = valid && m_unk12C <= m_unk130;
    valid = valid && m_unk104 <= m_unk108;
    return valid;
}

void hkRagdollConstraintData::getConstraintFrameA(hkMatrix3* out) const {
    *out = m_constraintFrameA;
}

void hkRagdollConstraintData::getConstraintFrameB(hkMatrix3* out) const {
    *out = m_constraintFrameB;
}
#pragma pop

hkRagdollConstraintData::~hkRagdollConstraintData() {
    // MATCH-ONLY: the original frame is aligned to 16 bytes.
    int dummy __attribute__((aligned(16))) = 0;
    for (int i = 0; i < 3; i++) {
        if (m_motors[i]) {
            ((hkReferencedObject*)m_motors[i])->removeReference();
        }
    }
}

int hkRagdollConstraintData::getType() const {
    return 7; // CONSTRAINT_TYPE_RAGDOLL
}

static hkStaticTypeInfo hkRagdollConstraintDataTypeInfo("hkRagdollConstraintData",
    hkRagdollConstraintData::finishLoadedObjecthkRagdollConstraintData,
    (void (*)(void*))cleanupLoadedObjecthkRagdollConstraintData,
    hkRagdollConstraintData::getVtablehkRagdollConstraintData());

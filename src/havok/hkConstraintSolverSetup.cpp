// Havok translation unit hkConstraintSolverSetup.o (main.dol 0x802DF6E4-0x802E0E40).
// Not yet decompiled. Functions in address order:
//   0x802DF6E4    28  integrate
//   0x802DF700   192  oneStepIntegrate
//   0x802DF7C0  2528  solve
//   0x802E01A0   356  initializeSolverState
//   0x802E0304     4  shutdownSolver
//   0x802E0308   916  internalAddAccumulators
//   0x802E069C   828  internalAddJacobianElements
//   0x802E09D8    60  internalIsMemoryOkForNewAccumulators
//   0x802E0A14   880  internalIsMemoryOkForNewJacobianElements
//   0x802E0D84   188  subSolve

// MATCH-ONLY: header variants used by solve() (see hkThreadMemory.h and hkMonitorStream.h).
#define HK_ALLOCATE_STACK_SINGLE_EXIT
#define HK_MONITOR_STREAM_LIMIT_FIRST
#include <havok/hkConstraintSolverSetup.h>
#include <havok/hkRigidMotionUtil.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkEntity.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkConstraintInternal.h>

// solve keeps the call to integrate.
#pragma push
#pragma auto_inline off
void hkConstraintSolverSetup::integrate(void* a, void* b, void* c) {
    hkRigidMotionUtil::hkRigidMotionUtilApplyAccumulators(*(const hkStepInfo*)this,
                                                          (hkVelocityAccumulator*)((u8*)c + 0x80), (hkEntity**)a,
                                                          (int)b, 0xa0, a);
}
#pragma pop

void hkConstraintSolverSetup::oneStepIntegrate(hkEntity** entities, int count, u8* base) {
    for (int i = 0; i < count; i++) {
        hkEntity* entity = entities[i];
        hkVelocityAccumulator* acc = (hkVelocityAccumulator*)(base + entity->m_solverData);
        for (int lane = 0; lane < 4; ++lane) {
            hkSimdReal v = acc->m_linearVel(lane);
            acc->unk40(lane) = v;
        }
        for (int lane = 0; lane < 4; ++lane) {
            hkSimdReal v = acc->m_angularVel(lane);
            acc->unk50(lane) = v;
        }
        // With a zero motion offset the callee expects the motion itself as the entry base.
        hkEntity* motionBase = (hkEntity*)entity->getMotion();
        hkRigidMotionUtil::hkRigidMotionUtilApplyAccumulators(*(const hkStepInfo*)this, acc, &motionBase,
                                                              1, 0, motionBase);
    }
}

void hkConstraintSolverSetup::shutdownSolver() {}

#include <havok/hkMatrix3.h>

// Byte distance from base to p.
static inline int hkGetByteOffsetCpuPtr(const void* base, const void* p) { return (const char*)p - (const char*)base; }
// hkRigidMotionUtil: builds one accumulator per entity and returns the new accumulator cursor.
// HYPOTHESIS: the parameters (step, entities, count, motion offset in an entity, accumulator base, first new one).
extern "C" hkVelocityAccumulator* fn_802E6FD0(const hkStepInfo& info, hkEntity* const* entities, int numEntities,
                                               int motionOffset, char* accumulatorsBase,
                                               hkVelocityAccumulator* accumulators);

// Adds one velocity accumulator per entity (the first call also writes the fixed accumulator at the start of the
// region) and moves their summed velocities into the region-1 velocity buffer. The entity's m_solverData becomes the
// byte offset of its accumulator. HYPOTHESIS: the region names (see hkConstraintSolverResources).
// TODO: clean up (the unsigned count compare comes from the mixed int / unsigned loop condition).
void hkConstraintSolverSetup::internalAddAccumulators(hkConstraintSolverResources& s, hkEntity* const* entities,
                                                      int numEntities) {
    if (numEntities == 0) {
        return;
    }
    if (s.m_region0Cursor == s.m_region0Begin) {
        hkVelocityAccumulator* fixed = (hkVelocityAccumulator*)s.m_region0Cursor;
        fixed->m_type = 1;
        fixed->m_matrixIsIdentity = true;
        fixed->unk30.setZero4();
        fixed->m_linearVel.setZero4();
        fixed->m_angularVel.setZero4();
        fixed->unk40.setZero4();
        ((hkMatrix3*)&fixed->unk50)->setZero();
        s.m_region0Cursor = (char*)(fixed + 1);
        hkVector4* fixedVel = (hkVector4*)s.m_region1Begin;
        hkSimdReal zero = 0.0f;
        for (int v = 1; v >= 0; --v) {
            for (int lane = 3; lane >= 0; --lane) {
                fixedVel[v](lane) = zero;
            }
        }
    }
    for (int i = 0; i < (unsigned int)numEntities; i++) {
        entities[i]->m_solverData = i * (int)sizeof(hkVelocityAccumulator) + hkGetByteOffsetCpuPtr(s.m_region0Begin, s.m_region0Cursor);
    }
    hkVelocityAccumulator* accumulators = (hkVelocityAccumulator*)s.m_region0Cursor;
    hkVector4* vel = (hkVector4*)(s.m_region1Begin + (entities[0]->m_solverData / sizeof(hkVelocityAccumulator)) * 0x20);
    s.m_region0Cursor = (char*)fn_802E6FD0(*s.m_stepInfo, entities, numEntities, 0xa0, s.m_region0Begin, accumulators);
    for (unsigned int i = 0; i < (unsigned int)numEntities; i++) {
        vel[0] = accumulators->unk40;
        vel[1] = accumulators->unk50;
        vel += 2;
        accumulators->unk40.setZero4();
        accumulators->unk50.setZero4();
        accumulators++;
    }
    ((hkVelocityAccumulator*)s.m_region0Cursor)->m_type = 2;
}

#include <havok/hkConstraintQueryIn.h>
#include <havok/hkVector4Util.h>
#include <havok/hkArray.h>

struct hkConstraintData;
struct hkSimpleContactConstraintAtom;
void hkSimpleContactConstraintDataBuildJacobian(hkSimpleContactConstraintAtom* atom, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out);
// hkSolverBuildJacobianFromAtomsNotContact (hkBuildJacobianFromAtoms.o).
extern "C" void fn_80288BC8(void* atoms, int atomsSize, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
// hkConstraintInstance.o: runs the constraint's modifiers before its Jacobians are built. HYPOTHESIS: the role.
extern "C" void fn_802DDAFC(hkConstraintData* data, hkConstraintQueryIn* in, void* modifiers);

// One entry per constraint handed to the solver: where its solver results go (12 bytes).
// HYPOTHESIS: the names; the third word is the smaller allowed penetration depth of the two entities.
struct hkConstraintSchemaInfo {
    hkConstraintInstance* m_constraint;  // 0x00
    void* m_schema;                      // 0x04
    hkReal m_allowedPenetrationDepth;    // 0x08
};

// Builds the Jacobians of the constraints into the solver regions: fills the query input with both bodies'
// accumulators and transforms, moves the summed velocities into the accumulators while the builders run, and records
// each constraint's result pointer in the write-back array. Constraints of priority 4 write into the second results
// area. HYPOTHESIS: the region meanings (see hkConstraintSolverResources) and the raw offsets below.
// TODO: clean up (draft; raw entity / constraint-internal offsets)
void hkConstraintSolverSetup::internalAddJacobianElements(hkConstraintSolverResources& s,
                                                          hkConstraintInstance** constraints, int numConstraints,
                                                          hkArray<hkConstraintSchemaInfo>& constraintStatusWriteBackArray) {
    hkConstraintInternal* ci;
    hkConstraintQueryIn& in = *(hkConstraintQueryIn*)s.m_constraintQueryIn;
    hkConstraintInstance** cur = constraints;
    hkConstraintInstance** end = constraints + numConstraints;
    hkMotion* motions[2];
    hkConstraintQueryOut out;
    out.m_jacobians = (hkJacobianElement*)s.m_region2Cursor;
    for (; cur < end; cur++) {
        hkConstraintInstance* c = *cur;
        const u8 priority = c->m_priority;
        ci = (hkConstraintInternal*)c->m_internal;
        motions[0] = ((hkEntity*)ci->m_unk04[0])->getMotion();
        motions[1] = ((hkEntity*)ci->m_unk04[1])->getMotion();
        int area = priority == hkConstraintInstance::PRIORITY_TOI_FORCED;
        in.m_bodyA = (const hkVelocityAccumulator*)hkAddByteOffsetConst(
            s.m_region0Begin, ((hkEntity*)ci->m_unk04[0])->m_solverData);
        in.m_bodyB = (const hkVelocityAccumulator*)hkAddByteOffsetConst(
            s.m_region0Begin, ((hkEntity*)ci->m_unk04[1])->m_solverData);
        {
            const hkVector4* velA = (const hkVector4*)(s.m_region1Begin + (((hkEntity*)ci->m_unk04[0])->m_solverData /
                                                                           sizeof(hkVelocityAccumulator)) * 0x20);
            const hkVector4* velB = (const hkVector4*)(s.m_region1Begin + (((hkEntity*)ci->m_unk04[1])->m_solverData /
                                                                           sizeof(hkVelocityAccumulator)) * 0x20);
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk40 = velA[0];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk50 = velA[1];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk40 = velB[0];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk50 = velB[1];
        }
        in.m_transformA = &motions[0]->m_motionState.m_transform;
        // MATCH-ONLY: the getter gives B's transform its register after the two motions.
        in.m_transformB = &motions[1]->getTransform();
        in.unk40 = c;
        in.unk44 = (void*)((hkConstraintInternal*)c->m_internal)->m_unk20;
        in.m_accumulatorAOffset = ((hkEntity*)ci->m_unk04[0])->m_solverData;
        in.m_accumulatorBOffset = ((hkEntity*)ci->m_unk04[1])->m_solverData;
        in.unk50 = (void*)((hkConstraintInternal*)c->m_internal)->m_unk20;
        out.m_jacobiansBase = (hkJacobianElement*)s.m_region2Begin;

        hkConstraintSchemaInfo& info = constraintStatusWriteBackArray.expandOne();
        info.m_constraint = c;
        char** results = &s.m_region4Cursor + area * 4;
        info.m_schema = *results;
        const hkEntity* a = (const hkEntity*)ci->m_unk04[0];
        const hkEntity* b = (const hkEntity*)ci->m_unk04[1];
        hkSimdReal depthA = a->m_collidable.m_allowedPenetrationDepth;
        hkSimdReal depthB = b->m_collidable.m_allowedPenetrationDepth;
        info.m_allowedPenetrationDepth = depthA < depthB ? depthA : depthB;
        out.m_jacobianSchemas = (hkJacobianSchema*)*(&s.m_region4Cursor + area * 4);

        if (((hkConstraintInternal*)c->m_internal)->m_unk1B & 1) {
            fn_802DDAFC(c->m_data, &in, *(void**)((char*)c->m_data + 0x2C));
        }
        hkConstraintInternal* ci2 = (hkConstraintInternal*)c->m_internal;
        void* atoms = (void*)ci2->m_unk0C;
        int atomsSize = ci2->m_unk10;
        if (hkBool(*(u16*)atoms == 0x16)) {
            hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)atoms, in, out);
        } else {
            fn_80288BC8(atoms, atomsSize, in, out);
        }
        s.m_region2Cursor = (char*)(hkJacobianElement*)out.m_jacobians;
        *(&s.m_region4Cursor + area * 4) = (char*)(hkJacobianSchema*)out.m_jacobianSchemas;
        s.m_region3Cursor += ((hkConstraintInternal*)c->m_internal)->m_unk18 * 4;

        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk40.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk50.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk40.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk50.setZero4();
    }
    *(u32*)s.m_region4Cursor = 0;
    *(u32*)s.m_region5Cursor = 0;
}

// Function body below is taken from https://github.com/jj-link/brawl (src/havok/fn_802E09D8.cpp).
// hkConstraintSolverSetup::internalIsMemoryOkForNewAccumulators
// TODO: cleanup (shape from jj-link/brawl fn_802E09D8)
extern "C" int fn_802E09D8(const char* o, int, int n) {
    unsigned int a = *(const unsigned int*)(o + 0x4C);
    unsigned int b = *(const unsigned int*)(o + 0xC);
    int d = *(const int*)(o + 0x10) - (int)a;
    if (a == b) n++;
    if ((n << 7) > d - 0x10) return 0;
    return 0x1000000;
}

#include <havok/hkJacobianSchema.h>
#include <havok/hkAgent1nTrack.h>

// Check space for Jacobians, solver results and the two schema streams. Each stream needs a final tag.
// HYPOTHESIS: the byte counts and the split at PRIORITY_TOI_FORCED correspond to the writer above.
hkBool hkConstraintSolverSetup::internalIsMemoryOkForNewJacobianElements(hkConstraintSolverResources& s,
                                                                       hkConstraintInstance** constraints,
                                                                       int numConstraints) {
    // HYPOTHESIS: the local schema cursors use the same wrapper as hkConstraintQueryOut.
    // Its pointer conversion selects a writable slot without advancing the live solver resources.
    hkPadSpu<hkJacobianSchema*> streams[2];
    streams[0] = (hkJacobianSchema*)s.m_region4Cursor;
    streams[1] = (hkJacobianSchema*)s.m_region5Cursor;
    hkJacobianElement* jacobians = (hkJacobianElement*)s.m_region2Cursor;
    char* solverResults = s.m_region3Cursor;
    for (hkConstraintInstance** c = constraints, **end = constraints + numConstraints; c < end; ++c) {
        const hkConstraintInstance* constraint = *c;
        const hkConstraintInternal* ci = (const hkConstraintInternal*)constraint->m_internal;
        const int priority = (u8)constraint->m_priority;
        solverResults += ci->m_unk18 * 4;
        jacobians = hkAddByteOffset(jacobians, ci->m_unk14);
        hkJacobianSchema** stream = streams[priority >= hkConstraintInstance::PRIORITY_TOI_FORCED];
        *stream = hkAddByteOffset(*stream, ci->m_unk16);
    }
    if (jacobians > (hkJacobianElement*)s.m_region2End || solverResults > s.m_region3End ||
        (hkJacobianSchema*)streams[0] + 1 > (hkJacobianSchema*)s.m_region4End ||
        (hkJacobianSchema*)streams[1] + 1 > (hkJacobianSchema*)s.m_region5End) {
        return false;
    }
    return true;
}

extern "C" void fn_802987AC(const hkSolverInfo* solverInfo, char* schemas, char* accumulators,
                            char* jacobianBuffer, char* results);
extern "C" hkReal lbl_805A4310;

// subSolve (based on jj-link/brawl fn_802E0D84). Both callers of fn_802987AC pass the same regions used
// in hkContinuousSimulation. Region 3 advances by four bytes per solver result.
extern "C" void fn_802E0D84(hkConstraintSolverResources& s, int arg) {
    if (arg == 0) {
        s.m_region4Cursor2 = s.m_region4Begin;
        s.m_region5Cursor2 = s.m_region5Begin;
    }
    hkReal* p = (hkReal*)s.m_region3Cursor2;
    hkReal* end;
    hkReal val = lbl_805A4310;
    while (p < (end = (hkReal*)s.m_region3Cursor)) {
        *p = val;
        p++;
    }
    s.m_region3Cursor2 = (char*)end;
    if (s.m_region4Cursor2 != s.m_region4Cursor) {
        fn_802987AC(s.m_solverInfo, s.m_region4Cursor2, s.m_region0Begin, s.m_region2Begin, s.m_region3Begin);
    }
    if (s.m_region5Cursor2 != s.m_region5Cursor) {
        fn_802987AC(s.m_solverInfo, s.m_region5Cursor2, s.m_region0Begin, s.m_region2Begin, s.m_region3Begin);
    }
    s.m_region4Cursor2 = s.m_region4Cursor;
    s.m_region5Cursor2 = s.m_region5Cursor;
}

#include <havok/hkMonitorStream.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkConstraintData.h>

// Monitor value command (8 bytes: the "Mi" name and the value).
// HYPOTHESIS: the Havok macro name (HK_MONITOR_ADD_VALUE); the command layout comes from the stores.
struct hkSolverMonitorValueCommand {
    const char* m_name; // 0x00
    hkReal m_value;     // 0x04
};
// The command is written through the stream's accessors, like the HK_TIMER_*_ACCESSORS macros.
#define HK_MONITOR_ADD_VALUE(NAME, VALUE)                                                    \
    {                                                                                        \
        hkMonitorStream& mStream = hkMonitorStream::getInstance();                           \
        if (mStream.memoryAvailable()) {                                                     \
            hkSolverMonitorValueCommand* h = (hkSolverMonitorValueCommand*)mStream.getEnd(); \
            h->m_name = "Mi" NAME;                                                           \
            h->m_value = VALUE;                                                              \
            mStream.setEnd((char*)(h + 1));                                                  \
        }                                                                                    \
    }

extern "C" bool hkSolveConstraints(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                                   void* jacobians, void* temps);
// hkSolverExport writes the accumulated impulses and velocity errors back to the constraint results.
extern "C" void fn_8029F334(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                            void* jacobians, const float* temps);

// The constraint instance of an internal entry, read as a pointer.
#define HK_CI_CONSTRAINT(ci) (*(hkConstraintInstance**)&(ci)->m_unk00)

// HYPOTHESIS: the transform of an entity's motion was read through a small getter.
static inline const hkTransform* hkTf(hkEntity* e) { return (const hkTransform*)((char*)e + 0xB0); }

// Fills the query input for one constraint and builds its Jacobians.
static inline void hkConstraintSolverSetup_buildJacobian(hkConstraintInternal* ci, char* accumulators,
                                                         hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkEntity* entityA = (hkEntity*)ci->m_unk04[0];
    hkEntity* entityB = (hkEntity*)ci->m_unk04[1];
    in.m_bodyA = (const hkVelocityAccumulator*)(accumulators + entityA->m_solverData);
    in.m_bodyB = (const hkVelocityAccumulator*)(accumulators + entityB->m_solverData);
    in.m_transformA = hkTf(entityA);
    in.m_transformB = hkTf(entityB);
    in.unk40 = HK_CI_CONSTRAINT(ci);
    void* u20 = (void*)ci->m_unk20;
    in.unk44 = u20;
    in.m_accumulatorAOffset = entityA->m_solverData;
    in.m_accumulatorBOffset = entityB->m_solverData;
    in.unk50 = u20;
    void* atoms = (void*)ci->m_unk0C;
    int atomsSize = ci->m_unk10;
    if (hkBool(*(u16*)atoms == 0x16)) {
        hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)atoms, in, out);
    } else {
        fn_80288BC8(atoms, atomsSize, in, out);
    }
}

// Solves the constraints of one island and integrates its entities. The scratch memory comes off the thread stack:
// accumulators (one per entity after the fixed one), Jacobians, solver results and schemas. When they do not fit,
// a second stack block takes whatever overflowed (all of it, the Jacobians and everything after them, or only the
// results and schemas). Constraints of priority 3 and up are built after all the others.
// HYPOTHESIS: the parameter meanings (values is the constraint query input), the region names.
// TODO: clean up (draft).
// HYPOTHESIS: the original split solve() into these helpers (the PC SDK has _buildAccumulators and
// _buildJacobianElements in the same class). Their locals are coloured before those of solve(), as in the target.
// Sets up the fixed-body accumulator, the bodies' accumulators and the end marker.
static inline void hkConstraintSolverSetup_buildAccumulators(const hkStepInfo& stepInfo, hkEntity** entities, int numEntities,
    hkVelocityAccumulator* accumulators) {
    hkVelocityAccumulator* fixed = accumulators;
    fixed->m_type = 1;
    fixed->m_matrixIsIdentity = true;
    fixed->unk30.setZero4();
    fixed->m_linearVel.setZero4();
    fixed->m_angularVel.setZero4();
    fixed->unk40.setZero4();
    hkVector4 zero;
    zero.setZero4();
    ((hkMatrix3*)&fixed->unk50)->m_col0 = zero;
    ((hkMatrix3*)&fixed->unk50)->m_col1 = zero;
    ((hkMatrix3*)&fixed->unk50)->m_col2 = zero;
    for (int i = 0; i < numEntities; i++) {
        u32 offset = (i + 1) * sizeof(hkVelocityAccumulator);
        hkEntity* entity = entities[i];
        if (offset != entity->m_solverData) {
            entity->m_solverData = offset;
        }
    }
    hkVelocityAccumulator* end = fn_802E6FD0(stepInfo, entities, numEntities, 0xa0, (char*)accumulators, accumulators + 1);
    end->m_type = 2;
}

// Builds the Jacobians of all constraints; the ones that do not fit go to jacobianBuffer2, late priorities come last.
static inline void hkConstraintSolverSetup_buildJacobianElements(hkConstraintQueryIn& in, hkEntity** entities, int numEntities,
    hkVelocityAccumulator* accumulators, char* schemas, char* jacobians, char* jacobiansEnd, char* jacobianBuffer2) {
    hkConstraintQueryOut out;
    out.m_jacobians = (hkJacobianElement*)jacobians;
    out.m_jacobiansBase = (hkJacobianElement*)jacobians;
    out.m_jacobianSchemas = (hkJacobianSchema*)schemas;
    hkConstraintInternal* ciEnd;
    hkEntity** e;
    hkEntity** eEnd = entities + numEntities;
    hkInplaceArray<hkConstraintInternal*, 256> lateConstraints;
    for (e = entities; e < eEnd; e++) {
        hkConstraintInternal* ci = (*e)->m_constraintsMaster.begin();
        ciEnd = ci + (*e)->m_constraintsMaster.getSize();
        for (; ci < ciEnd; ci++) {
            if (ci->m_unk1B & 1) {
                in.unk40 = HK_CI_CONSTRAINT(ci);
                in.m_bodyA = (const hkVelocityAccumulator*)((char*)accumulators + HK_CI_CONSTRAINT(ci)->m_entities[0]->m_solverData);
                in.m_bodyB = (const hkVelocityAccumulator*)((char*)accumulators + HK_CI_CONSTRAINT(ci)->m_entities[1]->m_solverData);
                in.unk44 = 0;
                in.m_transformA = (const hkTransform*)HK_CI_CONSTRAINT(ci)->m_entities[0]->m_collidable.m_motion;
                in.m_transformB = (const hkTransform*)HK_CI_CONSTRAINT(ci)->m_entities[1]->m_collidable.m_motion;
                fn_802DDAFC(HK_CI_CONSTRAINT(ci)->m_data, &in, *(void**)((char*)HK_CI_CONSTRAINT(ci)->m_data + 0x2C));
            }
            if ((int)ci->m_unk12 >= 3) {
                lateConstraints.pushBack(ci);
                continue;
            }
            if ((char*)(hkJacobianElement*)out.m_jacobians >= jacobiansEnd) {
                out.m_jacobians = (hkJacobianElement*)jacobianBuffer2;
                jacobiansEnd = (char*)-1;
            }
            hkConstraintSolverSetup_buildJacobian(ci, (char*)accumulators, in, out);
        }
    }
    for (int i = 0; i < lateConstraints.getSize(); i++) {
        hkConstraintInternal* ci = lateConstraints[i];
        if ((char*)(hkJacobianElement*)out.m_jacobians >= jacobiansEnd) {
            out.m_jacobians = (hkJacobianElement*)jacobianBuffer2;
            jacobiansEnd = (char*)-1;
        }
        hkConstraintSolverSetup_buildJacobian(ci, (char*)accumulators, in, out);
    }
    *(u32*)(hkJacobianSchema*)out.m_jacobianSchemas = 0;
}

void hkConstraintSolverSetup::solve(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo,
                                    hkSolverStepValues& values, hkSimulationIsland* island, hkEntity** entities,
                                    int numEntities) {
    int extra;
    HK_TIMER_BEGIN_LIST_ACCESSORS("solver", "memory");
    hkConstraintQueryIn& in = *(hkConstraintQueryIn*)&values;
    int accumulatorsSize;
    int tempsSize;
    char* bufferEnd;
    char* buffer2;
    char* jacobianBuffer2;
    char* buffer;
    hkVelocityAccumulator* accumulators;
    char* jacobians;
    char* jacobiansEnd;
    char* temps;
    char* schemas;
    char* base;
    buffer2 = 0;
    jacobianBuffer2 = 0;
    tempsSize = island->m_constraintInfo.m_numSolverResults * 4 + 8;
    int bufferSize = hkThreadMemory::s_instance->getAvailableStackSize();
    buffer = (char*)hkThreadMemory::s_instance->allocateStack(bufferSize);
    base = buffer;
    bufferEnd = buffer + bufferSize;
    accumulatorsSize = numEntities * (int)sizeof(hkVelocityAccumulator);


allocAccumulators:
    accumulators = (hkVelocityAccumulator*)base;
    base += accumulatorsSize + 0x90;
    jacobians = base;
    base += island->m_constraintInfo.m_sizeOfJacobians;
    jacobiansEnd = base;
allocTemps:
    temps = base;
    base += tempsSize;
    schemas = base;
    base += island->m_constraintInfo.m_sizeOfSchemas + 4;
    if (base > bufferEnd) {
        goto overflow;
    }

    {
        HK_TIMER_SPLIT_LIST_ACCESSORS("BuildAccum");
        hkConstraintSolverSetup_buildAccumulators(stepInfo, entities, numEntities, accumulators);
        for (int i = 0; i < island->m_constraintInfo.m_numSolverResults; i++) {
            ((hkReal*)temps)[i] = 0.0f;
        }
    }

    {
        HK_TIMER_SPLIT_LIST_ACCESSORS("BuildJac");
        hkConstraintSolverSetup_buildJacobianElements(in, entities, numEntities, accumulators, schemas, jacobians, jacobiansEnd, jacobianBuffer2);
    }

    {
        HK_TIMER_SPLIT_LIST_ACCESSORS("solve");
        int ok = hkSolveConstraints(solverInfo, schemas, accumulators, jacobians, temps);
        HK_MONITOR_ADD_VALUE("NumJacobians", (hkReal)island->m_constraintInfo.m_numSolverResults);
        HK_MONITOR_ADD_VALUE("NumEntities", (hkReal)numEntities);
        HK_TIMER_SPLIT_LIST_ACCESSORS("WriteBack");
        if (ok == 1) {
            fn_8029F334(solverInfo, schemas, accumulators, jacobians, (const float*)temps);
            HK_TIMER_SPLIT_LIST_ACCESSORS("Integrate");
            ((hkConstraintSolverSetup*)&stepInfo)->integrate(entities, (void*)numEntities, accumulators);
        }
        HK_TIMER_END_LIST_ACCESSORS();
    }
    if (buffer2) {
        hkThreadMemory::s_instance->deallocateStack(buffer2);
    }
    hkThreadMemory::s_instance->deallocateStack(buffer);
    return;

overflow:
    if (jacobians >= bufferEnd) {
        // even the accumulators do not fit: move everything
        int size = base - buffer;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        base = buffer2;
        bufferEnd = buffer2 + size;
        goto allocAccumulators;
    }
    if (jacobiansEnd >= bufferEnd) {
        // the Jacobians overflow: keep the ones that fit, the rest and everything after them go to the new block
        int maxJac = island->m_constraintInfo.m_maxSizeOfJacobians;
        int fit = (bufferEnd - jacobians) - maxJac;
        extra = island->m_constraintInfo.m_sizeOfJacobians + maxJac - fit;
        int size = tempsSize + extra + island->m_constraintInfo.m_sizeOfSchemas + 4;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        jacobianBuffer2 = buffer2;
        base = buffer2 + extra;
        jacobiansEnd = bufferEnd - island->m_constraintInfo.m_maxSizeOfJacobians;
        bufferEnd = buffer2 + size;
        goto allocTemps;
    }
    {
        int size = tempsSize + island->m_constraintInfo.m_sizeOfSchemas + 4;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        base = buffer2;
        bufferEnd = buffer2 + size;
        goto allocTemps;
    }
}

// Splits the solver buffer into its regions (see hkConstraintSolverResources) and resets the write cursors.
// The regions take 10, 4, 30 and 10 64ths of the buffer, region 4 six tenths of region 0 and region 5 the rest.
void hkConstraintSolverSetup::initializeSolverState(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo,
                                                    const hkConstraintQueryIn& constraintQueryIn, char* buffer,
                                                    int bufferSize, hkConstraintSolverResources& s) {
    s.m_stepInfo = &stepInfo;
    s.m_solverInfo = &solverInfo;
    s.m_constraintQueryIn = &constraintQueryIn;

    int size = bufferSize - bufferSize % 16;
    char* p = buffer;
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region0Begin = p;
    p += size * 10 / 64;
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region0End = p;
    s.m_region1Begin = p;
    p += size * 4 / 64;
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region1End = p;
    s.m_region2Begin = p;
    p += size * 30 / 64;
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region2End = p;
    s.m_region3Begin = p;
    p += size * 10 / 64;
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region3End = p;
    s.m_region4Begin = p;
    // MATCH-ONLY: the named fraction decides the float registers.
    hkReal fraction = 0.6f;
    p += (u32)(fraction * (size * 10) / 64.0f);
    p = (char*)(((u32)p + 15) & ~15);
    s.m_region4End = p;
    s.m_region5Begin = p;
    s.m_region5End = buffer + size;
    s.m_region0Cursor = s.m_region0Begin;
    s.m_region2Cursor = s.m_region2Begin;
    s.m_region3Cursor = s.m_region3Begin;
    s.m_region3Cursor2 = s.m_region3Begin;
    s.m_region4Cursor = s.m_region4Begin;
    s.m_region4Cursor2 = s.m_region4Begin;
    s.m_region5Cursor = s.m_region5Begin;
    s.m_region5Cursor2 = s.m_region5Begin;
}

// Havok translation unit hkPredGskAgent3.o (main.dol 0x803007FC-0x803020E0).
// Not yet decompiled. Functions in address order:
//   0x803007FC   192  registerAgent3
//   0x803008BC   188  create
//   0x80300978    36  getTotalSizeInBytes
//   0x8030099C     8  hkAddByteOffset<v>
//   0x803009A4   396  sepNormal
//   0x80300B30   124  cleanup
//   0x80300BAC    60  removePoint
//   0x80300BE8    72  commitPotential
//   0x80300C30    60  createZombie
//   0x80300C6C    16  destroy
//   0x80300C7C  1128  process
//   0x803010E4    24  getRootCollidable
//   0x803010FC     4  __ct
//   0x80301100  1656  hkGskManifold_init
//   0x80301778     8  getTolerance
//   0x80301780  2400  hkGskAgentUtil_processCollisionNoTim

#include <havok/hkPredGskAgent3.h>
#include <havok/hkGskManifoldUtil.h>
#include <types.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkCollidable.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMath.h>
#include <havok/hkConvexShape.h>
#include <havok/hkShapeType.h>
#include <havok/hkGskCache.h>
#include <havok/hkGsk.h>
#include <havok/hkGskAgentUtil.h>

// The agent3 functions of the predictive GSK agent; predictive, with a symmetric version.
void hkPredGskAgent3::registerAgent3(hkCollisionDispatcher* dispatcher, int typeA, int typeB) {
    hkAgent3Funcs f;
    f.m_createFunc = (hkAgentFunc)create;
    f.m_processFunc = (hkAgentFunc)process;
    f.m_sepNormalFunc = (hkAgentFunc)sepNormal;
    f.m_cleanupFunc = (hkAgentFunc)cleanup;
    f.m_removePointFunc = (hkAgentFunc)removePoint;
    f.m_commitPotentialFunc = (hkAgentFunc)commitPotential;
    f.m_createZombieFunc = (hkAgentFunc)createZombie;
    f.m_destroyFunc = (hkAgentFunc)destroy;
    f.m_isPredictive = true;
    dispatcher->registerAgent3(f, typeA, typeB);
}


// The agent data is the GSK cache followed by an empty manifold; a triangle as shape B has its own cache setup.
void* hkPredGskAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, void* agentData) {
    const hkConvexShape* shapeA = (const hkConvexShape*)input.m_bodyA->m_shape;
    const hkConvexShape* shapeB = (const hkConvexShape*)input.m_bodyB->m_shape;
    hkGskCache* gskCache = (hkGskCache*)agentData;
    if (shapeB->getType() == HK_SHAPE_TRIANGLE) {
        gskCache->initTriangle(shapeA, shapeB, input.m_aTb);
    } else {
        gskCache->init(shapeA, shapeB, input.m_aTb);
    }
    hkGskManifold* gskManifold = (hkGskManifold*)(gskCache + 1);
    entry->m_numContactPoints = 0;
    *(u32*)gskManifold = 0; // the four header counts
    // The cache plus the manifold header and points, rounded up to 16 bytes (the same sum as cleanup).
    u8 a = gskManifold->m_countA;
    u8 b = gskManifold->m_countB;
    u8 c = gskManifold->m_countC;
    u32 size = ((a + b) << 1) + (c << 3);
    return hkAddByteOffset(agentData, (size + 0x1f) & ~0xf);
}

void* hkPredGskAgent3::cleanup(hkGskManifold* dst, hkPredGskAgent3* agent, void* arg) {
    hkGskManifold* manifold = &agent->m_manifold;
    hkGskManifoldUtil::hkGskManifold_cleanup(manifold, arg);
    dst->m_countC = manifold->m_countC;
    u8 a = manifold->m_countA;
    u8 b = manifold->m_countB;
    u8 c = manifold->m_countC;
    u32 size = ((a + b) << 1) + (c << 3);
    return (u8*)agent + ((size + 0x1f) & ~0xf);
}

void hkPredGskAgent3::destroy(void* ctx, hkPredGskAgent3* agent, void* arg) {
    hkGskManifoldUtil::hkGskManifold_cleanup(&agent->m_manifold, arg);
}

void hkPredGskAgent3::removePoint(void* ctx, hkPredGskAgent3* agent, u16 key) {
    hkGskManifold* manifold = &agent->m_manifold;
    u8* p = (u8*)manifold;
    for (int i = 0; i < manifold->m_countC; i++) {
        if (key == *(u16*)(p + 6)) {
            hkGskManifoldUtil::hkGskManifold_removePoint(manifold, i);
            return;
        }
        p += 8;
    }
}

void hkPredGskAgent3::commitPotential(void* ctx, hkPredGskAgent3* agent, u16 key) {
    u8* p;
    hkGskManifold* manifold = &agent->m_manifold;
    int i;
    p = (u8*)manifold;
    for (i = 0; i < manifold->m_countC; i++) {
        if (*(u16*)(p + 6) == 0xFFFF) {
            *(u16*)((u8*)manifold + i * 8 + 6) = key;
            return;
        }
        p += 8;
    }
}

void hkPredGskAgent3::createZombie(void* ctx, hkPredGskAgent3* agent, u16 key) {
    hkGskManifold* manifold = &agent->m_manifold;
    hkGskManifoldEntry* entry = manifold->getEntries();
    for (int i = 0; i < manifold->m_countC; i++) {
        if (entry->key == key) {
            entry->unk0 = 0;
            entry->unk1 = 0;
            return;
        }
        entry++;
    }
}

// BYTES: the whole function is compiled without inlining; every accessor is a call to its out-of-line copy.
#pragma push
#pragma dont_inline on
void* hkPredGskAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData,
                               hkVector4* separatingNormal, hkProcessCollisionOutput& output) {
    HK_TIMER_BEGIN_ACCESSORS("PredGskf3");
    HK_TIMER_BEGIN_LIST_ACCESSORS("intern", "init");

    hkGskCache* gskCache = (hkGskCache*)agentData;
    hkGskManifold* gskManifold = (hkGskManifold*)(gskCache + 1);
    hkReal distAtT1 = input.m_distAtT1;
    {
        const hkCollisionQualityInfo& qi = *input.m_input->m_collisionQualityInfo;
        if (qi.unk10) {
            hkReal radiusA = ((const hkCollidable*)input.m_bodyA->getRootCollidable())->m_allowedPenetrationDepth;
            hkReal radiusB = ((const hkCollidable*)input.m_bodyB->getRootCollidable())->m_allowedPenetrationDepth;
            hkReal allowedPenetrationDepth = hkMath::min2(radiusA, radiusB);
            hkReal distAtT0 = (*separatingNormal)(3);
            hkReal minSeparation = hkMath::min2(qi.unk14[0] * allowedPenetrationDepth,
                                                distAtT0 + qi.unk14[1] * allowedPenetrationDepth);
            if (distAtT1 >= minSeparation) {
                goto QUICK_VERIFY_MANIFOLD;
            }
            hkReal toiSeparation = hkMath::min2(qi.unk14[4] * allowedPenetrationDepth,
                                                distAtT0 + qi.unk14[5] * allowedPenetrationDepth);
            HK_TIMER_SPLIT_LIST_ACCESSORS("toi");
            hk4dGskCollideCalcToi(input, allowedPenetrationDepth, minSeparation, toiSeparation, *gskCache,
                                  *separatingNormal, output);
            goto PROCESS_AT_T1;
        }
    QUICK_VERIFY_MANIFOLD:
        if (distAtT1 > qi.unk0[3]) {
            (*separatingNormal)(3) = distAtT1;
            if (gskManifold->m_countC) {
                HK_TIMER_SPLIT_LIST_ACCESSORS("getPoints");
                hkGskManifoldWork work;
                hkGskManifold_init(*gskManifold, *separatingNormal, *input.m_bodyA, *input.m_bodyB,
                                   input.m_input->getTolerance(), work);
                hkGskManifold_verifyAndGetPoints(*gskManifold, work, 0, output, input.m_contactMgr);
                if (gskManifold->m_countC && output.m_potentialContacts) {
                    *output.m_potentialContacts->m_firstFreeRepresentativeContact++ =
                        output.m_firstFreeContactPoint - gskManifold->m_countC;
                }
            }
            goto END;
        }
    }
PROCESS_AT_T1:
    HK_TIMER_SPLIT_LIST_ACCESSORS("process");
    hkGskAgentUtil_processCollisionNoTim(input, entry, agentData, *gskCache, *gskManifold, *separatingNormal, output);
END:
    entry->m_numContactPoints = gskManifold->m_countC;
    HK_TIMER_END_LIST_ACCESSORS();
    HK_TIMER_END_ACCESSORS();
    return hkAddByteOffset(agentData, (gskManifold->getTotalSizeInBytes() + sizeof(hkGskCache) + 15) & ~15);
}
#pragma pop

u32 hkGskManifold::getTotalSizeInBytes() const {
    const u8* p = &m_countA;
    int a = *p++;
    int b = *p++;
    int c = *p;
    return (a + b) * 2 + c * 8 + 4;
}

// The separating plane of the cached simplex: the normal in world space, w the distance between the surfaces.
void hkPredGskAgent3::sepNormal(const hkAgent3Input& input, void* agentData, hkVector4& separatingNormalOut) {
    hkGskCache& cache = *static_cast<hkGskCache*>(agentData);
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(input.m_bodyB->m_shape);
    hkGsk gsk;
    // hkGsk::init (its out-of-line copy is in hkContinuousGsk.o).
    gsk.m_dimA = cache.m_dimA;
    gsk.m_dimB = cache.m_dimB;
    gsk.unk8 = cache.unkA;
    gsk.unkC = cache.unkB;
    gsk.unk14 = 0;
    shapeA->convertVertexIdsToVertices(&cache.m_vertices[0], gsk.m_dimA, gsk.verticesA());
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.verticesB());
    hkVector4 separation;
    gsk.getClosestFeature(shapeA, shapeB, input.m_aTb, separation);
    if (gsk.unk14) {
        gsk.exitAndExportCacheImpl(&cache);
    }
    separatingNormalOut._setRotatedDir(input.m_bodyA->getTransform().getRotation(), separation);
    hkReal radiusA = shapeA->m_radius;
    hkReal radiusB = shapeB->m_radius;
    separatingNormalOut.w = separation.w - radiusA - radiusB;
}

#include <havok/hkVector4Util.h>



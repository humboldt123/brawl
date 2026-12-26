#pragma once

#include <havok/hkBase.h>
#include <havok/hkArray.h>
#include <havok/hkCollidable.h>
#include <havok/hkMemory.h>
#include <havok/hkMultiThreadLock.h>

struct hkAabb;

// Receives the handles a cast through the broad phase passes; returns the new hit fraction (casts stop behind it).
// HYPOTHESIS: Havok's class and member names; the layout (vtable only, the call in slot 0x0C) is from castRay and castAabb.
struct hkBroadPhaseCastCollector {
    virtual ~hkBroadPhaseCastCollector() {}
    virtual hkReal addBroadPhaseHandle(const hkBroadPhaseHandle* broadPhaseHandle, int castIndex) = 0; // 0x0C
};

// Lock object created when a broad phase is shared between threads. It has no state on this platform: the broad
// phase destructor frees one byte (allocator class 0x13).
struct hkCriticalSection {
    HK_DECLARE_SIZED_DELETE(0x13)
    // hkWorld's constructor news one when it creates the simulation (one byte, class 0x13).
    static void* operator new(unsigned long nbytes) {
        return hkMemory::getInstance().allocateChunk(nbytes, 0x13);
    }
    // HYPOTHESIS: Havok's spin count parameter (ignored on this platform).
    hkCriticalSection(int spinCount = 0) {}
    ~hkCriticalSection() {}
};

// Pair of typed broad-phase handles reported by the broad phase (8 bytes).
// HYPOTHESIS: same layout as the pair used by hkPhantom.cpp (which keeps its own copy).
struct hkBroadPhaseHandlePair {
    hkTypedBroadPhaseHandle* m_a; // 0x00
    hkTypedBroadPhaseHandle* m_b; // 0x04
};

// Broad-phase base class. Its own vtable has only the destructor and calcStatistics, so every other slot is pure; the names
// are those of hk3AxisSweep's overrides in the map (slots 0x3C, 0x40 and 0x50 are unnamed there).
// HYPOTHESIS: the parameter types where the hk3AxisSweep override is not written as a member yet.
struct hkBroadPhase : hkReferencedObject {
    HK_DECLARE_REF_ALLOCATOR(0x1f)

    // Inputs of castRay (several rays from one point) and castAabb. HYPOTHESIS: Havok's type and member names; the
    // layouts are from hk3AxisSweep's two casts.
    struct hkCastRayInput {
        hkVector4 m_from;            // 0x00
        int m_numCasts;              // 0x10
        const hkVector4* m_toBase;   // 0x14
        int m_toStriding;            // 0x18
        const void* m_aabbCacheInfo; // 0x1C (optional; the axes calcAabbCache wrote)
    };
    struct hkCastAabbInput {
        hkVector4 m_from;            // 0x00
        hkVector4 m_to;              // 0x10
        hkVector4 m_halfExtents;     // 0x20
        const void* m_aabbCacheInfo; // 0x30
    };

    hkBroadPhase();
    ~hkBroadPhase();

    // The factory hkWorld's constructor creates its broad phase with (lbl_8059F030 in .sdata).
    // HYPOTHESIS: the name (Havok's hkBroadPhase::s_createSweepAndPruneBroadPhaseFunction).
    static hkBroadPhase* (*s_createSweepAndPruneBroadPhaseFunction)(const hkVector4& worldMin, const hkVector4& worldMax,
                                                                    int numMarkers);

    virtual void addObject(hkBroadPhaseHandle* object, const hkAabb& aabb,
                           hkArray<hkBroadPhaseHandlePair>& pairsOut) = 0;              // 0x10
    virtual void addObjectBatch(hkArray<hkBroadPhaseHandle*>& addObjectList, hkArray<hkAabb>& addAabbList,
                                hkArray<hkBroadPhaseHandlePair>& newPairs) = 0; // 0x14
    virtual void removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut) = 0; // 0x18
    virtual void removeObjectBatch(hkArray<hkBroadPhaseHandle*>& removeObjectList,
                                   hkArray<hkBroadPhaseHandlePair>& delPairsOut) = 0; // 0x1C
    virtual int getNumObjects() const = 0; // 0x20
    virtual void updateAabbs(hkBroadPhaseHandle** objects, const hkAabb* aabbs, int numObjects,
                             hkArray<hkBroadPhaseHandlePair>& addedPairs,
                             hkArray<hkBroadPhaseHandlePair>& removedPairs) = 0; // 0x24
    virtual void defragment() = 0; // 0x28
    virtual void getAllAabbs(hkArray<hkAabb>& aabbs) const = 0; // 0x2C
    virtual void getAabb(const hkBroadPhaseHandle* handle, hkAabb& aabb) const = 0; // 0x30
    virtual void querySingleAabb(const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut) const = 0; // 0x34
    // The pairs overlapping one object already in the broad phase (hkWorld::updateCollisionFilterOnPhantom).
    virtual void reQuerySingleObject(const hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut) = 0; // 0x38
    // Moves every object by the shift (quantized), reporting the shift actually applied.
    virtual void shiftAllObjects(const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                                 hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder) = 0; // 0x3C
    // Moves the extents instead of the objects. HYPOTHESIS: Havok's name.
    virtual void shiftBroadPhase(const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                                 hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder) = 0; // 0x40
    virtual void castRay(const hkCastRayInput& input, hkBroadPhaseCastCollector* collectorBase, int collectorStriding) const = 0; // 0x44
    virtual int getAabbCacheSize() const = 0; // 0x48
    virtual void calcAabbCache(const hkAabb& aabb, void* aabbCacheOut) const = 0; // 0x4C
    virtual void calcAabbCache(const hkArray<hkCollidable*>& overlappingCollidables, void* aabbCacheOut) const = 0; // 0x50
    virtual void castAabb(const hkCastAabbInput& input, hkBroadPhaseCastCollector& collector) const = 0; // 0x54

    // HYPOTHESIS: the two empty out-of-line members after the destructor (no caller, no vtable slot).
    void lockImplementation();
    void unlockImplementation();

    hkMultiThreadLock m_multiThreadLock;   // 0x08
    hkCriticalSection* m_criticalSection; // 0x10
};

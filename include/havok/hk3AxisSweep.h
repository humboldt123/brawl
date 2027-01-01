#pragma once

#include <StaticAssert.h>
#include <havok/hkBase.h>
#include <havok/hkArray.h>
#include <havok/hkAabb.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkCollidable.h>

// Three-axis sweep and prune broad phase.
// Only the fields the recovered code touches are named; the rest stay unkNN.
struct hk3AxisSweep : hkBroadPhase {
    struct hkBpCheckMarker;

    // Object node (16 bytes). m_index holds six endpoint indices into the axis arrays, in the order
    // [0] y-min, [1] z-min, [2] y-max, [3] z-max, [4] x-min, [5] x-max (from getAabbFromNode).
    struct hkBpNode {
        union {
            u16 m_index[6];                // 0x00
            // Packed Y/Z lanes used by the broad-phase separation test.
            struct {
                u32 m_minYZ;
                u32 m_maxYZ;
                u16 m_minX;
                u16 m_maxX;
            };
        };
        hkTypedBroadPhaseHandle* m_handle; // 0x0C; low bit set encodes a check-marker offset

        // HYPOTHESIS: the names (Havok's inline hkBpNode::isMarker / getMarker; inline only, no map symbol). Being
        // inline is what defragment's bytes need: the marker test is a separate load from the handle use.
        int isMarker() const {
            return (u32)m_handle & 1;
        }
        hkBpCheckMarker& getMarker(hkBpCheckMarker* markers) const {
            return *(hkBpCheckMarker*)((u8*)markers + ((u32)m_handle & ~1));
        }

#ifdef HK3AXISSWEEP_NODE_ASSIGN
        // BYTES: nodes are assigned member by member (six halfwords and the handle; defragment), not as words.
        hkBpNode& operator=(const hkBpNode& other) {
            m_index[0] = other.m_index[0];
            m_index[1] = other.m_index[1];
            m_index[2] = other.m_index[2];
            m_index[3] = other.m_index[3];
            m_index[4] = other.m_index[4];
            m_index[5] = other.m_index[5];
            m_handle = other.m_handle;
            return *this;
        }
#endif
    };

    // Axis endpoint (4 bytes), sorted by its 16-bit key. Even keys are minima,
    // odd keys are maxima; the node ID links each endpoint back to its object.
    struct hkBpEndPoint {
        u16 m_value; // 0x00
        u16 m_nodeId; // 0x02
    };

    // A tagged node handle stores the byte offset into the check-marker array.
    // Each marker caches the IDs crossing its X interval.
    struct hkBpCheckMarker {
        static void* operator new(unsigned long, void* where) { return where; }
        static void operator delete(void*, void*) {}
        static void operator delete(void*) {}
        u16 m_nodeId;       // 0x00
        u16 m_value;       // 0x02 X key of this marker
        hkArray<u16> m_list; // 0x04
    };

    // Map name hk3AxisSweep::ValueIntPair (4 bytes; quickSort compares its 16-bit key).
    // HYPOTHESIS: the field names (a key and the index it came from).
    struct ValueIntPair {
        u16 m_value; // 0x00
        u16 m_index; // 0x02
    };

    // Axis: a sorted array of endpoints (12 bytes, the hkArray header).
    struct hkBpAxis : hkArray<hkBpEndPoint> {
        hkBpAxis();
        // An empty axis over caller-owned storage (the AABB cache, calcAabbCacheInternal).
        hkBpAxis(hkBpEndPoint* endPoints, int capacity) : hkArray<hkBpEndPoint>(endPoints, 0, capacity) {}
        static void* operator new(unsigned long, void* where) { return where; }
        static void operator delete(void*, void*) {}
        // BYTES: the axis destructor (run by __destroy_arr) has no deleting branch, as with an empty class delete.
        static void operator delete(void*) {}

        // Lower bound: first endpoint in [begin, end) whose key is not below value.
        const hkBpEndPoint* find(const hkBpEndPoint* begin, const hkBpEndPoint* end, u16 value) const;

        // Inserts two endpoints (minKey, maxKey), each tagged with id, keeping the axis sorted.
        // minIndex and maxIndex receive the final endpoint indices.
        void insert(hkBpNode* node, int id, u16 minKey, u16 maxKey, u16& minIndex, u16& maxIndex);
        void remove(int minIndex, int maxIndex);
    };

    hkAabb m_aabb;       // 0x20 HYPOTHESIS: the name (the world extents the constructor was given)
    hkVector4 m_offsetLow;  // 0x40 HYPOTHESIS: the name; added to an AABB's minimum before quantization
    hkVector4 m_offsetHigh; // 0x50 HYPOTHESIS: the name; added to an AABB's maximum before quantization
    hkVector4 m_scale;   // 0x60 HYPOTHESIS: the name; quantization scale per axis, dequantization uses 1/scale
    hkArray<hkBpNode> m_nodes; // 0x70; the count includes the sentinel
    hkBpAxis m_axes[3]; // 0x7C (x, y, z)
    int m_numMarkers;   // 0xA0 (1 << m_markerBits) - 1, from the constructor
    int m_markerBits;   // 0xA4 bits selecting a check-marker interval from an X key
    hkBpCheckMarker* m_markers; // 0xA8
    f32 unkAC;                  // 0xAC computed by the constructor from the quantization of a unit wide box

    // Map name hk3AxisSweep::hk3AxisSweep. HYPOTHESIS: parameter names (the world extents and the
    // number of check markers).
    hk3AxisSweep(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers);
    ~hk3AxisSweep();

    // Existing node indices shift when the new pair of endpoints is inserted or removed.
    void updateNodesAfterInsert(hkBpNode* nodes, int count, hkBpNode& inserted);
    void updateNodesAfterDelete(hkBpNode* nodes, int count, hkBpNode& removed);
    void setBitsBasedOnXInterval(int count, int minKey, const hkBpNode& node, u32 id, u32* bits);
    void reQuerySingleObject(const hkBroadPhaseHandle* handle, hkArray<hkBroadPhaseHandlePair>& pairs);
    void addObject(hkBroadPhaseHandle* object, const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut);
    void addObjectBatch(hkArray<hkBroadPhaseHandle*>& addObjectList, hkArray<hkAabb>& addAabbList,
                        hkArray<hkBroadPhaseHandlePair>& newPairs);
    void updateAabbs(hkBroadPhaseHandle** objects, const hkAabb* aabbs, int numObjects,
                     hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs);
    // HYPOTHESIS: inline only, expanded in updateAabbs; the names are not known.
    inline void updateAxisX(hkBpNode* nodes, hkBpNode& node, u32 id, u32 minKey, u32 maxKey,
        hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs);
    inline void updateAxisY(hkBpNode* nodes, hkBpNode& node, u32 id, u32 minKey, u32 maxKey,
        hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs);
    inline void updateAxisZ(hkBpNode* nodes, hkBpNode& node, u32 id, u32 minKey, u32 maxKey,
        hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs);
    inline void updateNode(hkBroadPhaseHandle* handle, const u32* minKeys, const u32* maxKeys,
        hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs);
    void querySingleAabb(const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut) const;
    void removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut);
    void removeObjectBatch(hkArray<hkBroadPhaseHandle*>& removeObjectList, hkArray<hkBroadPhaseHandlePair>& delPairsOut);
    // Map name hk3AxisSweep::queryBatchAabbSub. HYPOTHESIS: the parameters (the bit field of the
    // objects to query, the pair list, and a flag passed by value; removeObjectBatch passes false).
    void fn_8030D7C8(u32* bits, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool flag);

    int getNumObjects() const;
    void getAabb(const hkBroadPhaseHandle* handle, hkAabb& aabb) const;
    void getAllAabbs(hkArray<hkAabb>& aabbs) const;
    int getAabbCacheSize() const;
    // The cache of the nodes overlapping a box. HYPOTHESIS: the parameters (as in the overload for a collidable list).
    void calcAabbCache(const hkAabb& aabb, void* aabbCacheOut) const;
    void calcAabbCache(const hkArray<hkCollidable*>& overlappingCollidables, void* aabbCacheOut) const;
    void shiftAllObjects(const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                         hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder);
    void shiftBroadPhase(const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                         hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder);
    void castRay(const hkCastRayInput& input, hkBroadPhaseCastCollector* collectorBase, int collectorStriding) const;
    void castAabb(const hkCastAabbInput& input, hkBroadPhaseCastCollector& collector) const;
    void getAabbFromNode(const hkBpNode* node, hkAabb& aabb) const;
    // Map name hk3AxisSweep::defragment: renumbers the nodes in the order of their X minimum.
    void defragment();

    static void beginOverlap(hkBpNode* a, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs);
    static void endOverlap(hkBpNode* a, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs);
    static void beginOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs);
    static void endOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs);
};

static_assert(sizeof(hk3AxisSweep) == 0xB0, "Broad-phase object size");
static_assert(sizeof(hk3AxisSweep::hkBpNode) == 0x10, "Broad-phase node layout");
static_assert(sizeof(hk3AxisSweep::hkBpEndPoint) == 4, "Broad-phase endpoint layout");
static_assert(sizeof(hk3AxisSweep::hkBpCheckMarker) == 0x10, "Broad-phase marker layout");
static_assert(sizeof(hk3AxisSweep::hkBpAxis) == 0xC, "Broad-phase axis layout");

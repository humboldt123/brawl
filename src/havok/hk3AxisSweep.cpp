// Havok translation unit hk3AxisSweep.o (main.dol 0x8030880C-0x80312F7C).
// Partially recovered. Original function inventory (map names need independent verification):
//   0x8030880C   136  beginOverlap
//   0x80308894   136  endOverlap
//   0x8030891C   220  beginOverlapCheckMarker
//   0x803089F8   256  endOverlapCheckMarker
//   0x80308AF8  3676  updateAabbs
//   0x80309954  2852  __ct
//   0x8030A478    24  __ct
//   0x8030A578   324  __dt
//   0x8030A6BC    32  __dl
//   0x8030A6DC  1328  mergeBatch
//   0x8030AC0C   236  removeBatch
//   0x8030ACF8   268  insert
//   0x8030AE04   552  remove
//   0x8030B02C   428  updateNodesAfterInsert
//   0x8030B1D8   352  updateNodesAfterDelete
//   0x8030B338   900  setBitsBasedOnXInterval
//   0x8030B6BC   456  reQuerySingleObject
//   0x8030B884  1844  addObject
//   0x8030BFB8  1180  removeObject
//   0x8030C454  2608  addObjectBatch
//   0x8030CE84    44  quickSort<Q212hk3AxisSweep12hkBpEndPoint>
//   0x8030CEB0    60  quickSort<Q212hk3AxisSweep12hkBpEndPoint,Q211hkAlgorithm3
//   0x8030CEEC   344  quickSortRecursive<Q212hk3AxisSweep12hkBpEndPoint,Q211hkA
//   0x8030D044  1624  removeObjectBatch
//   0x8030D69C    12  getNumObjects
//   0x8030D6A8   176  getAllAabbs
//   0x8030D758    20  getAabb
//   0x8030D76C    92  find
//   0x8030D7C8  1316  queryBatchAabbSub
//   0x8030DCEC  3484  querySingleAabb
//   0x8030EA88    28  getAabbCacheSize
//   0x8030EAA4  3688  calcAabbCache
//   0x8030FA54   332  calcAabbCache
//   0x8030FBA0   820  calcAabbCacheInternal
//   0x8030FED4  1248  defragment
//   0x803103B4    44  quickSort<Q212hk3AxisSweep12ValueIntPair>
//   0x803103E0    60  quickSort<Q212hk3AxisSweep12ValueIntPair,Q211hkAlgorithm3
//   0x8031041C   344  quickSortRecursive<Q212hk3AxisSweep12ValueIntPair,Q211hkA
//   0x80310694  3864  castRay
//   0x803116CC  4316  castAabb
//   0x803127A8   376  getAabbFromNode
//   0x80312920   532  calcStatistics
//   0x80312B34   564  shiftAllObjects
//   0x80312D68   332  shiftBroadPhase
//   0x80312EB4   140  hk3AxisSweep16CreateBroadPhase
//   0x80312F40    60  __sinit_\hk3AxisSweep_cpp

// BYTES: the constructor and the casts use fused multiply-adds.
#pragma fp_contract on

// BYTES: this unit assigns nodes member by member (see hkBpNode::operator=).
#define HK3AXISSWEEP_NODE_ASSIGN
#include <havok/hk3AxisSweep.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkLocalArray.h>
#include <havok/hkUnionFind.h>
#include <havok/hkCollidable.h>
#include <havok/hkMath.h>
#include <havok/hkMonitorStream.h>

// MATCH-ONLY: the overlap reports are not inlined automatically: updateAabbs calls them out of line.
#pragma push
#pragma auto_inline off
void hk3AxisSweep::beginOverlap(hkBpNode* a, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    hkBroadPhaseHandlePair& pair = pairs.expandOne();
    pair.m_a = a->m_handle;
    pair.m_b = b->m_handle;
}

void hk3AxisSweep::endOverlap(hkBpNode* a, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    hkBroadPhaseHandlePair& pair = pairs.expandOne();
    pair.m_a = a->m_handle;
    pair.m_b = b->m_handle;
}

void hk3AxisSweep::beginOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    if (((u32)b->m_handle & 1) == 0) {
        hkBroadPhaseHandlePair& pair = pairs.expandOne();
        pair.m_a = a->m_handle;
        pair.m_b = b->m_handle;
    } else {
        hkBpCheckMarker* marker = (hkBpCheckMarker*)((u8*)markers + ((u32)b->m_handle & ~1));
        marker->m_list.pushBack((u16)value);
    }
}

void hk3AxisSweep::endOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    u32 handle = (u32)b->m_handle;
    if ((handle & 1) == 0) {
        hkBroadPhaseHandlePair& pair = pairs.expandOne();
        pair.m_a = a->m_handle;
        pair.m_b = b->m_handle;
    } else {
        hkBpCheckMarker* marker = hkAddByteOffset(markers, handle & ~1);
        marker->m_list.removeAt(marker->m_list.indexOf((u16)value));
    }
}
#pragma pop

// MATCH-ONLY: the quantization constants (0x80414330 65536.0, 0x80414340 0.0, 0x804888E0 65532.0; four lanes each) are
// read through their labels as plain arrays, so that the loop keeps the lanes in registers.
extern const hkReal lbl_80414330[4];
extern const hkReal lbl_80414340[4];
extern hkReal lbl_804888E0[4];

// Moves each object's six endpoints along the sorted axes; every crossing of a minimum and a maximum adds or removes a
// pair when the other two axes overlap.
// TODO: not exact yet: only the choice of the saved registers and two instruction swaps differ.
void hk3AxisSweep::updateAabbs(hkBroadPhaseHandle** objects, const hkAabb* aabbs, int numObjects,
    hkArray<hkBroadPhaseHandlePair>& addedPairs, hkArray<hkBroadPhaseHandlePair>& removedPairs) {
    // MATCH-ONLY: the float bits are read back through unions, and the clamps are written lane by lane.
    struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
    hkVector4 high;
    union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
    hkVector4 low;
    union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
    hkBroadPhaseHandle** end = objects + numObjects;
    hkBroadPhaseHandle** cur = objects;
    for (; cur < end; aabbs++, cur++) {
        low.setAdd4(aabbs->m_min, m_offsetLow);
        low.setMul4(low, m_scale);
        low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
        low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
        low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
        low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
        low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
        low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
        low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
        low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
        low.x += lbl_80414330[0];
        low.y += lbl_80414330[1];
        low.z += lbl_80414330[2];
        low.w += lbl_80414330[3];
        lowBits.r[0] = low.x;
        lowKeys.s[0] = lowBits.u[0] >> 7;
        lowBits.r[1] = low.y;
        lowKeys.s[1] = lowBits.u[1] >> 7;
        lowBits.r[2] = low.z;
        lowKeys.s[2] = lowBits.u[2] >> 7;
        lowBits.r[3] = low.w;
        lowKeys.s[3] = lowBits.u[3] >> 7;
        high.setAdd4(aabbs->m_max, m_offsetHigh);
        high.setMul4(high, m_scale);
        high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
        high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
        high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
        high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
        high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
        high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
        high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
        high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
        high.x += lbl_80414330[0];
        high.y += lbl_80414330[1];
        high.z += lbl_80414330[2];
        high.w += lbl_80414330[3];
        highBits.r[0] = high.x;
        highKeys.s[0] = highBits.u[0] >> 7;
        highBits.r[1] = high.y;
        highKeys.s[1] = highBits.u[1] >> 7;
        highBits.r[2] = high.z;
        highKeys.s[2] = highBits.u[2] >> 7;
        highBits.r[3] = high.w;
        highKeys.s[3] = highBits.u[3] >> 7;
        // Minimum keys are even, maximum keys are odd.
        keys.min[0] = lowKeys.k[0] & 0xFFFE;
        keys.min[1] = lowKeys.k[1] & 0xFFFE;
        keys.min[2] = lowKeys.k[2] & 0xFFFE;
        keys.max[0] = highKeys.k[0] | 1;
        keys.max[1] = highKeys.k[1] | 1;
        keys.max[2] = highKeys.k[2] | 1;
        u32 id = (*cur)->m_id;
        hkBpNode* nodes = m_nodes.begin();
        hkBpNode& node = nodes[id];
        {
            u32 maxKey = keys.max[0];
            u32 minKey = keys.min[0];
            {
                int index = node.m_index[4];
                hkBpEndPoint* ep = &m_axes[0][index];
                u32 value;
                while (minKey < (value = ep[-1].m_value)) {
                    u32 otherId = ep[-1].m_nodeId;
                    hkBpNode& other = nodes[otherId];
                    ep[0].m_value = value;
                    ep[0].m_nodeId = otherId;
                    if (value & 1) {
                        u32 nx = node.m_maxYZ;
                        u32 cx = other.m_maxYZ;
                        u32 nm = node.m_minYZ;
                        u32 cm = other.m_minYZ;
                        cx -= nm;
                        nx -= cm;
                        cx |= nx;
                        u32 disjoint = cx & 0x80008000u;
                        other.m_index[5] = index;
                        if (disjoint == 0) {
                            beginOverlapCheckMarker(m_markers, &node, id, &other, addedPairs);
                        }
                    } else {
                        other.m_index[4] = index;
                    }
                    ep[-1].m_nodeId = id;
                    ep--;
                    index--;
                }
                node.m_index[4] = index;
                ep->m_value = minKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[0][node.m_index[5]];
                int delta = 0;
                u32 value;
                while (maxKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if ((value & 1) == 0) {
                        u32 nx = node.m_maxYZ;
                        u32 cx = other.m_maxYZ;
                        u32 nm = node.m_minYZ;
                        u32 cm = other.m_minYZ;
                        cx -= nm;
                        nx -= cm;
                        cx |= nx;
                        u32 disjoint = cx & 0x80008000u;
                        other.m_index[4]--;
                        if (disjoint == 0) {
                            beginOverlapCheckMarker(m_markers, &node, id, &other, addedPairs);
                        }
                    } else {
                        other.m_index[5]--;
                    }
                }
                node.m_index[5] += delta;
            }
            {
                hkBpEndPoint* ep = &m_axes[0][node.m_index[5]];
                int delta = 0;
                u32 value;
                while (maxKey < (value = ep[-1].m_value)) {
                    hkBpNode& other = nodes[ep[-1].m_nodeId];
                    ep[0] = ep[-1];
                    ep[-1].m_nodeId = id;
                    ep--;
                    delta--;
                    if ((value & 1) == 0) {
                        u32 nx = node.m_maxYZ;
                        u32 cx = other.m_maxYZ;
                        u32 nm = node.m_minYZ;
                        u32 cm = other.m_minYZ;
                        cx -= nm;
                        nx -= cm;
                        cx |= nx;
                        u32 disjoint = cx & 0x80008000u;
                        other.m_index[4]++;
                        if (disjoint == 0) {
                            endOverlapCheckMarker(m_markers, &node, id, &other, removedPairs);
                        }
                    } else {
                        other.m_index[5]++;
                    }
                }
                node.m_index[5] += delta;
                ep->m_value = maxKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[0][node.m_index[4]];
                int delta = 0;
                u32 value;
                while (minKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if (value & 1) {
                        u32 nx = node.m_maxYZ;
                        u32 cx = other.m_maxYZ;
                        u32 nm = node.m_minYZ;
                        u32 cm = other.m_minYZ;
                        cx -= nm;
                        nx -= cm;
                        cx |= nx;
                        u32 disjoint = cx & 0x80008000u;
                        other.m_index[5]--;
                        if (disjoint == 0) {
                            endOverlapCheckMarker(m_markers, &node, id, &other, removedPairs);
                        }
                    } else {
                        other.m_index[4]--;
                    }
                }
                node.m_index[4] += delta;
                ep->m_value = minKey;
            }
        }
        {
            u32 maxKey = keys.max[1];
            u32 minKey = keys.min[1];
            {
                int index = node.m_index[0];
                hkBpEndPoint* ep = &m_axes[1][index];
                u32 value;
                while (minKey < (value = ep[-1].m_value)) {
                    u32 otherId = ep[-1].m_nodeId;
                    hkBpNode& other = nodes[otherId];
                    ep[0].m_value = value;
                    ep[0].m_nodeId = otherId;
                    if (value & 1) {
                        int x2 = (s16)(node.m_index[5] - other.m_index[4]);
                        int z2 = (s16)(node.m_index[3] - other.m_index[1]);
                        int x1 = (s16)(other.m_index[5] - node.m_index[4]);
                        int z1 = (s16)(other.m_index[3] - node.m_index[1]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[2] = index;
                        if (disjoint == 0) {
                            beginOverlap(&node, &other, addedPairs);
                        }
                    } else {
                        other.m_index[0] = index;
                    }
                    ep[-1].m_nodeId = id;
                    ep--;
                    index--;
                }
                node.m_index[0] = index;
                ep->m_value = minKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[1][node.m_index[2]];
                int delta = 0;
                u32 value;
                while (maxKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if ((value & 1) == 0) {
                        int x2 = (s16)(node.m_index[5] - other.m_index[4]);
                        int z2 = (s16)(node.m_index[3] - other.m_index[1]);
                        int x1 = (s16)(other.m_index[5] - node.m_index[4]);
                        int z1 = (s16)(other.m_index[3] - node.m_index[1]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[0]--;
                        if (disjoint == 0) {
                            beginOverlap(&node, &other, addedPairs);
                        }
                    } else {
                        other.m_index[2]--;
                    }
                }
                node.m_index[2] += delta;
            }
            {
                hkBpEndPoint* ep = &m_axes[1][node.m_index[2]];
                int delta = 0;
                u32 value;
                while (maxKey < (value = ep[-1].m_value)) {
                    hkBpNode& other = nodes[ep[-1].m_nodeId];
                    ep[0] = ep[-1];
                    ep[-1].m_nodeId = id;
                    ep--;
                    delta--;
                    if ((value & 1) == 0) {
                        int x2 = (s16)(node.m_index[5] - other.m_index[4]);
                        int z2 = (s16)(node.m_index[3] - other.m_index[1]);
                        int x1 = (s16)(other.m_index[5] - node.m_index[4]);
                        int z1 = (s16)(other.m_index[3] - node.m_index[1]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[0]++;
                        if (disjoint == 0) {
                            endOverlap(&node, &other, removedPairs);
                        }
                    } else {
                        other.m_index[2]++;
                    }
                }
                node.m_index[2] += delta;
                ep->m_value = maxKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[1][node.m_index[0]];
                int delta = 0;
                u32 value;
                while (minKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if (value & 1) {
                        int x2 = (s16)(node.m_index[5] - other.m_index[4]);
                        int z2 = (s16)(node.m_index[3] - other.m_index[1]);
                        int x1 = (s16)(other.m_index[5] - node.m_index[4]);
                        int z1 = (s16)(other.m_index[3] - node.m_index[1]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[2]--;
                        if (disjoint == 0) {
                            endOverlap(&node, &other, removedPairs);
                        }
                    } else {
                        other.m_index[0]--;
                    }
                }
                node.m_index[0] += delta;
                ep->m_value = minKey;
            }
        }
        {
            u32 maxKey = keys.max[2];
            u32 minKey = keys.min[2];
            {
                int index = node.m_index[1];
                hkBpEndPoint* ep = &m_axes[2][index];
                u32 value;
                while (minKey < (value = ep[-1].m_value)) {
                    u32 otherId = ep[-1].m_nodeId;
                    hkBpNode& other = nodes[otherId];
                    ep[0].m_value = value;
                    ep[0].m_nodeId = otherId;
                    if (value & 1) {
                        int x2 = (u16)(node.m_index[2] - other.m_index[0]);
                        int z2 = (u16)(node.m_index[5] - other.m_index[4]);
                        int x1 = (u16)(other.m_index[2] - node.m_index[0]);
                        int z1 = (u16)(other.m_index[5] - node.m_index[4]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[3] = index;
                        if (disjoint == 0) {
                            beginOverlap(&node, &other, addedPairs);
                        }
                    } else {
                        other.m_index[1] = index;
                    }
                    ep[-1].m_nodeId = id;
                    ep--;
                    index--;
                }
                node.m_index[1] = index;
                ep->m_value = minKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[2][node.m_index[3]];
                int delta = 0;
                u32 value;
                while (maxKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if ((value & 1) == 0) {
                        int x2 = (u16)(node.m_index[2] - other.m_index[0]);
                        int z2 = (u16)(node.m_index[5] - other.m_index[4]);
                        int x1 = (u16)(other.m_index[2] - node.m_index[0]);
                        int z1 = (u16)(other.m_index[5] - node.m_index[4]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[1]--;
                        if (disjoint == 0) {
                            beginOverlap(&node, &other, addedPairs);
                        }
                    } else {
                        other.m_index[3]--;
                    }
                }
                node.m_index[3] += delta;
            }
            {
                hkBpEndPoint* ep = &m_axes[2][node.m_index[3]];
                int delta = 0;
                u32 value;
                while (maxKey < (value = ep[-1].m_value)) {
                    hkBpNode& other = nodes[ep[-1].m_nodeId];
                    ep[0] = ep[-1];
                    ep[-1].m_nodeId = id;
                    ep--;
                    delta--;
                    if ((value & 1) == 0) {
                        int x2 = (u16)(node.m_index[2] - other.m_index[0]);
                        int z2 = (u16)(node.m_index[5] - other.m_index[4]);
                        int x1 = (u16)(other.m_index[2] - node.m_index[0]);
                        int z1 = (u16)(other.m_index[5] - node.m_index[4]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[1]++;
                        if (disjoint == 0) {
                            endOverlap(&node, &other, removedPairs);
                        }
                    } else {
                        other.m_index[3]++;
                    }
                }
                node.m_index[3] += delta;
                ep->m_value = maxKey;
            }
            {
                hkBpEndPoint* ep = &m_axes[2][node.m_index[1]];
                int delta = 0;
                u32 value;
                while (minKey > (value = ep[1].m_value)) {
                    hkBpNode& other = nodes[ep[1].m_nodeId];
                    ep[0] = ep[1];
                    ep[1].m_nodeId = id;
                    ep++;
                    delta++;
                    if (value & 1) {
                        int x2 = (u16)(node.m_index[2] - other.m_index[0]);
                        int z2 = (u16)(node.m_index[5] - other.m_index[4]);
                        int x1 = (u16)(other.m_index[2] - node.m_index[0]);
                        int z1 = (u16)(other.m_index[5] - node.m_index[4]);
                        u32 disjoint = ((x1 | z1) | (x2 | z2)) & 0x8000;
                        other.m_index[3]--;
                        if (disjoint == 0) {
                            endOverlap(&node, &other, removedPairs);
                        }
                    } else {
                        other.m_index[1]--;
                    }
                }
                node.m_index[1] += delta;
                ep->m_value = minKey;
            }
        }
    }
}

// Node 0 spans the whole world; every check marker gets a node of its own that covers a point on the X axis.
// HYPOTHESIS: unkAC is the correction for the rounding of a dequantized key.
// TODO: not exact yet: only the instruction order of the scale and offset computation differs.
hk3AxisSweep::hk3AxisSweep(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers)
    : m_aabb(worldMin, worldMax) {
    if (numMarkers == 0) {
        numMarkers++;
    }
    int markerBits = -1;
    while (numMarkers > 0) {
        numMarkers >>= 1;
        markerBits++;
    }
    m_nodes.reserveSmart(255);
    m_offsetLow.setZero4();
    m_offsetHigh.setZero4();
    hkReal lo = 10.0f;
    hkReal hi = 11.0f;
    m_scale.setAll(1.0f);
    hkVector4 extent;
    hkVector4 inverse;
    hkVector4 rounding;
    for (int i = 0; i < 23; i++) {
        hkReal mid = 0.5f * (lo + hi);
        hkAabb box;
        // The smallest coordinate at which a box one unit wide leaves the key 11 is found by bisection.
        box.m_min.setAll(mid);
        box.m_max.setAll(mid + 1.0f);
        struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
        hkVector4 high;
        union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
        hkVector4 low;
        union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
        low.setAdd4(box.m_min, m_offsetLow);
        low.setMul4(low, m_scale);
        low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
        low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
        low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
        low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
        low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
        low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
        low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
        low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
        low.x += lbl_80414330[0];
        low.y += lbl_80414330[1];
        low.z += lbl_80414330[2];
        low.w += lbl_80414330[3];
        lowBits.r[0] = low.x;
        lowKeys.s[0] = lowBits.u[0] >> 7;
        lowBits.r[1] = low.y;
        lowKeys.s[1] = lowBits.u[1] >> 7;
        lowBits.r[2] = low.z;
        lowKeys.s[2] = lowBits.u[2] >> 7;
        lowBits.r[3] = low.w;
        lowKeys.s[3] = lowBits.u[3] >> 7;
        high.setAdd4(box.m_max, m_offsetHigh);
        high.setMul4(high, m_scale);
        high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
        high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
        high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
        high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
        high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
        high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
        high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
        high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
        high.x += lbl_80414330[0];
        high.y += lbl_80414330[1];
        high.z += lbl_80414330[2];
        high.w += lbl_80414330[3];
        highBits.r[0] = high.x;
        highKeys.s[0] = highBits.u[0] >> 7;
        highBits.r[1] = high.y;
        highKeys.s[1] = highBits.u[1] >> 7;
        highBits.r[2] = high.z;
        highKeys.s[2] = highBits.u[2] >> 7;
        highBits.r[3] = high.w;
        highKeys.s[3] = highBits.u[3] >> 7;
        keys.min[0] = lowKeys.k[0] & 0xFFFE;
        keys.min[1] = lowKeys.k[1] & 0xFFFE;
        keys.min[2] = lowKeys.k[2] & 0xFFFE;
        keys.max[0] = highKeys.k[0] | 1;
        keys.max[1] = highKeys.k[1] | 1;
        keys.max[2] = highKeys.k[2] | 1;
        if (keys.max[0] < 12) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    extent.setSub4(worldMax, worldMin);
    m_offsetLow.setNeg4(worldMin);
    rounding.setMul4(1.0f / 65532.0f, extent);
    unkAC = 0.5f * (lo + hi) - 11.0f;
    m_offsetHigh.setAdd4(m_offsetLow, rounding);
    m_offsetHigh.w = 0.0f;
    inverse.set(1.0f / extent.x, 1.0f / extent.y, 1.0f / extent.z, 0.0f);
    m_offsetLow.w = 0.0f;
    m_scale.setMul4(65532.0f, inverse);
    m_scale.w = 0.0f;
    if (m_nodes.m_size == m_nodes.getCapacity()) {
        hkArrayUtil::_reserveMore(&m_nodes, sizeof(hkBpNode));
    }
    hkBpNode& node = m_nodes.begin()[m_nodes.m_size++];
    node.m_index[4] = node.m_index[0] = node.m_index[1] = 0;
    m_axes[0].reserveSmart(512 + ((1 << markerBits) - 1) * 2);
    m_axes[1].reserveSmart(512);
    m_axes[2].reserveSmart(512);
    {
        hkBpEndPoint ep;
        ep.m_nodeId = 0;
        ep.m_value = 0;
        m_axes[0].pushBackUnchecked(ep);
        m_axes[1].pushBackUnchecked(ep);
        m_axes[2].pushBackUnchecked(ep);
    }
    m_markerBits = markerBits;
    m_numMarkers = (1 << markerBits) - 1;
    m_markers = NULL;
    if (m_numMarkers != 0) {
        m_markers = (hkBpCheckMarker*)hkMemory::getInstance().allocate(m_numMarkers * sizeof(hkBpCheckMarker), 0x1F);
    }
    for (int i = 0; i < m_numMarkers; i++) {
        hkBpCheckMarker& marker = *new (&m_markers[i]) hkBpCheckMarker;
        hkBpEndPoint ep;
        ep.m_nodeId = m_nodes.getSize();
        ep.m_value = (i + 1) << (16 - m_markerBits);
        marker.m_nodeId = ep.m_nodeId;
        marker.m_value = ep.m_value;
        if (m_nodes.m_size == m_nodes.getCapacity()) {
            hkArrayUtil::_reserveMore(&m_nodes, sizeof(hkBpNode));
        }
        hkBpNode& markerNode = m_nodes.begin()[m_nodes.m_size++];
        markerNode.m_index[4] = m_axes[0].getSize();
        m_axes[0].pushBackUnchecked(ep);
        ep.m_value |= 1;
        markerNode.m_index[5] = m_axes[0].getSize();
        m_axes[0].pushBackUnchecked(ep);
        markerNode.m_handle = (hkTypedBroadPhaseHandle*)(i * sizeof(hkBpCheckMarker) | 1);
        markerNode.m_index[0] = markerNode.m_index[1] = 0;
        markerNode.m_index[2] = markerNode.m_index[3] = 1;
    }
    node.m_index[5] = m_axes[0].getSize();
    node.m_index[2] = m_axes[1].getSize();
    node.m_index[3] = m_axes[2].getSize();
    {
        hkBpEndPoint ep;
        ep.m_nodeId = 0;
        ep.m_value = 0xFFFD;
        m_axes[0].pushBackUnchecked(ep);
        m_axes[1].pushBackUnchecked(ep);
        m_axes[2].pushBackUnchecked(ep);
    }
}

hk3AxisSweep::hkBpAxis::hkBpAxis() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// The axes and the node array are destroyed as members after the body.
hk3AxisSweep::~hk3AxisSweep() {
    for (int i = 0; i < m_numMarkers; i++) {
        m_markers[i].~hkBpCheckMarker();
    }
    hkMemory::getInstance().deallocate(m_markers);
}

// Map name hk3AxisSweep::queryBatchAabbSub: walks the X axis and reports the pairs with at least one object of the
// bit field (markers add the object to their list, or drop it).
// TODO: not exact yet: registers and the order of the test's loads differ.
void hk3AxisSweep::fn_8030D7C8(u32* bits, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool flag) {
    hkInplaceArray<u16, 256> queried;
    hkInplaceArray<u16, 256> others;
    const hkBpEndPoint* end;
    const hkBpEndPoint* ep;
    ep = m_axes[0].begin() + 1;
    end = m_axes[0].begin() + (m_axes[0].getSize() - 1);
    for (; ep < end; ep++) {
        int id = ep->m_nodeId;
        u32 isQueried = (1 << (id & 31)) & bits[id >> 5];
        if (ep->m_value & 1) {
            hkArray<u16>& list = isQueried ? queried : others;
            list.removeAt(list.indexOf((u16)id));
        } else {
            hkBpNode& node = m_nodes[id];
            for (int i = 0; i < queried.getSize(); i++) {
                hkBpNode* nodes = m_nodes.begin();
                hkBpNode* other = &nodes[queried[i]];
                hkBool add = flag;
                hkBpNode* a = other;
                hkBpNode* b = &node;
                if ((((other->m_maxYZ - node.m_minYZ) | (node.m_maxYZ - other->m_minYZ)) & 0x80008000u) == 0) {
                    if (!node.isMarker()) {
                        if (!other->isMarker()) {
                            {
                                hkBroadPhaseHandlePair& pair = pairsOut.expandOne();
                                pair.m_a = other->m_handle;
                                pair.m_b = node.m_handle;
                            }
                            continue;
                        }
                        a = &node;
                        b = other;
                    }
                    int index = a - nodes;
                    hkBpCheckMarker& marker = b->getMarker(m_markers);
                    if (add) {
                        marker.m_list.pushBack((u16)index);
                    } else {
                        marker.m_list.removeAt(marker.m_list.indexOf((u16)index));
                    }
                }
            }
            if (isQueried) {
                for (int i = 0; i < others.getSize(); i++) {
                    hkBpNode* nodes = m_nodes.begin();
                    hkBpNode* other = &nodes[others[i]];
                    hkBool add = flag;
                    hkBpNode* a = other;
                    hkBpNode* b = &node;
                    if ((((node.m_maxYZ - other->m_minYZ) | (other->m_maxYZ - node.m_minYZ)) & 0x80008000u) == 0) {
                        if (!node.isMarker()) {
                            if (!other->isMarker()) {
                                {
                                    hkBroadPhaseHandlePair& pair = pairsOut.expandOne();
                                    pair.m_a = other->m_handle;
                                    pair.m_b = node.m_handle;
                                }
                                continue;
                            }
                            a = &node;
                            b = other;
                        }
                        int index = a - nodes;
                        hkBpCheckMarker& marker = b->getMarker(m_markers);
                        if (add) {
                            marker.m_list.pushBack((u16)index);
                        } else {
                            marker.m_list.removeAt(marker.m_list.indexOf((u16)index));
                        }
                    }
                }
                queried.pushBack((u16)id);
            } else {
                others.pushBack((u16)id);
            }
        }
    }
}

// The timer names of the two box queries. MATCH-ONLY: labels, because the image keeps them as separate .data strings (the
// literals of an inline function both queries expand; its name is unknown, so its body is written out in both).
extern char lbl_80488970[]; // "LtquerySingleAabb"
extern char lbl_80488964[]; // "Stmarker"
extern char lbl_80488958[]; // "Styz-Axis"
extern char lbl_80488948[]; // "StScanBitfield"
extern char lbl_8059F034[3]; // "lt"

// Reports the objects whose boxes overlap the given one. The X axis fills a bit field (from the nearest check marker
// on), the packed Y/Z test then sorts out the candidates.
// MATCH-ONLY: collectNodes and nodesOut are the constant arguments of the expanded inline function (see calcAabbCache).
void hk3AxisSweep::querySingleAabb(const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut) const {
    int collectNodes;
    hkArray<hkBroadPhaseHandlePair>* pairs = &pairsOut;
    hkArray<const hkBpNode*>* nodesOut = NULL;
    collectNodes = 0;
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerBeginListCommand* h = (hkMonitorStream::TimerBeginListCommand*)end;
            h->m_name = lbl_80488970;
            h->m_firstSplitName = lbl_80488964;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    {
    const hkBpNode* block;
    const u32* end;
    u32 candidates;
    const hkBpNode* candidate;
    hkTypedBroadPhaseHandle* object;
    const hkBpEndPoint* begin;
    const u32* word;
    u32* bits;
    int numNodes = m_nodes.getSize();
    object = NULL;
    bits = (u32*)hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * sizeof(u32));
    struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
    union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
    hkVector4 low;
    union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
    hkVector4 high;
    {
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits;
        for (int i = numNodes >> 7; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    low.setAdd4(aabb.m_min, m_offsetLow);
    low.setMul4(low, m_scale);
    low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
    low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
    low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
    low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
    low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
    low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
    low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
    low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
    low.x += lbl_80414330[0];
    low.y += lbl_80414330[1];
    low.z += lbl_80414330[2];
    low.w += lbl_80414330[3];
    lowBits.r[0] = low.x;
    lowKeys.s[0] = lowBits.u[0] >> 7;
    lowBits.r[1] = low.y;
    lowKeys.s[1] = lowBits.u[1] >> 7;
    lowBits.r[2] = low.z;
    lowKeys.s[2] = lowBits.u[2] >> 7;
    lowBits.r[3] = low.w;
    lowKeys.s[3] = lowBits.u[3] >> 7;
    high.setAdd4(aabb.m_max, m_offsetHigh);
    high.setMul4(high, m_scale);
    high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
    high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
    high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
    high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
    high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
    high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
    high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
    high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
    high.x += lbl_80414330[0];
    high.y += lbl_80414330[1];
    high.z += lbl_80414330[2];
    high.w += lbl_80414330[3];
    highBits.r[0] = high.x;
    highKeys.s[0] = highBits.u[0] >> 7;
    highBits.r[1] = high.y;
    highKeys.s[1] = highBits.u[1] >> 7;
    highBits.r[2] = high.z;
    highKeys.s[2] = highBits.u[2] >> 7;
    highBits.r[3] = high.w;
    highKeys.s[3] = highBits.u[3] >> 7;
    // Minimum keys are even, maximum keys are odd.
    keys.min[0] = lowKeys.k[0] & 0xFFFE;
    keys.min[1] = lowKeys.k[1] & 0xFFFE;
    keys.min[2] = lowKeys.k[2] & 0xFFFE;
    keys.max[0] = highKeys.k[0] | 1;
    keys.max[1] = highKeys.k[1] | 1;
    keys.max[2] = highKeys.k[2] | 1;
    int numMarkers = m_numMarkers;
    const hkBpEndPoint* ep = m_axes[0].begin() + 1;
    int minKey;
    if (numMarkers != 0 && (minKey = (int)keys.min[0] >> (16 - m_markerBits)) > 0) {
        const u16* entry;
        const hkBpCheckMarker& marker = m_markers[minKey - 1];
        {
            int id = marker.m_nodeId;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
        entry = marker.m_list.begin();
        for (int i = marker.m_list.m_size - 1; i >= 0; i--) {
            int id = *entry++;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
        const hkBpNode& markerNode = m_nodes.begin()[marker.m_nodeId];
        ep = &m_axes[0][markerNode.m_index[4] + 1];
        const hkBpEndPoint* end = m_axes[0].begin() + markerNode.m_index[5];
        for (; ep < end; ep++) {
            if ((ep->m_value & 1) == 0) {
                int id = ep->m_nodeId;
                u32 mask = 1u << (id & 31);
                bits[id >> 5] &= ~mask;
            }
        }
        ep = &m_axes[0][markerNode.m_index[4] + 1];
    }
    {
        for (; ep->m_value < keys.min[0]; ep++) {
            int id = ep->m_nodeId;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
    }
    {
        for (; ep->m_value < keys.max[0]; ep++) {
            if ((ep->m_value & 1) == 0) {
                int id = ep->m_nodeId;
                u32 mask = 1u << (id & 31);
                bits[id >> 5] ^= mask;
            }
        }
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_80488958;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkBpNode query;
    {
        const hkBpAxis& axis = m_axes[1];
        begin = (const hkBpEndPoint*)axis.m_data;
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.min[1]) - begin;
            query.m_index[0] = index;
        }
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.max[1]) - (begin + 1);
            query.m_index[2] = index;
        }
    }
    {
        const hkBpAxis& axis = m_axes[2];
        begin = (const hkBpEndPoint*)axis.m_data;
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.min[2]) - begin;
            query.m_index[1] = index;
        }
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.max[2]) - (begin + 1);
            query.m_index[3] = index;
        }
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_80488948;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkBroadPhaseHandlePair pair;
    word = bits;
    pair.m_a = object;
    end = word + (m_nodes.getSize() >> 5) + 1;
    block = m_nodes.begin();
    for (; word < end; block += 32, ++word) {
        candidates = *word;
        if (candidates != 0) {
            candidate = block;
            do {
                if ((candidates & 0xF) != 0) {
                    if (candidates & 1) {
                        const hkBpNode& node = *candidate;
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate->m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodesOut->pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 2) {
                        const hkBpNode& node = candidate[1];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[1].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodesOut->pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 4) {
                        const hkBpNode& node = candidate[2];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[2].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodesOut->pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 8) {
                        const hkBpNode& node = candidate[3];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[3].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodesOut->pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                }
                candidates >>= 4;
                candidate += 4;
            } while (candidates != 0);
        }
    }
    hkThreadMemory::s_instance->deallocateStack(bits);
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_8059F034;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
}

// calcAabbCacheInternal (defined below).
extern "C" void fn_8030FBA0(const hk3AxisSweep* sweep, const hkArray<const hk3AxisSweep::hkBpNode*>& nodes,
                            void* aabbCacheOut);

// The same query, but the overlapping nodes are collected and turned into an AABB cache.
// MATCH-ONLY: collectNodes and pairs are the constant arguments of the expanded inline function.
void hk3AxisSweep::calcAabbCache(const hkAabb& aabb, void* aabbCacheOut) const {
    hkLocalArray<const hkBpNode*> nodes(m_nodes.getSize());
    int collectNodes;
    hkArray<hkBroadPhaseHandlePair>* pairs;
    pairs = NULL;
    collectNodes = 1;
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerBeginListCommand* h = (hkMonitorStream::TimerBeginListCommand*)end;
            h->m_name = lbl_80488970;
            h->m_firstSplitName = lbl_80488964;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    {
    const hkBpNode* block;
    const u32* end;
    u32 candidates;
    const hkBpNode* candidate;
    hkTypedBroadPhaseHandle* object;
    const hkBpEndPoint* begin;
    const u32* word;
    u32* bits;
    int numNodes = m_nodes.getSize();
    object = NULL;
    bits = (u32*)hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * sizeof(u32));
    struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
    union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
    hkVector4 low;
    union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
    hkVector4 high;
    {
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits;
        for (int i = numNodes >> 7; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    low.setAdd4(aabb.m_min, m_offsetLow);
    low.setMul4(low, m_scale);
    low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
    low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
    low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
    low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
    low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
    low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
    low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
    low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
    low.x += lbl_80414330[0];
    low.y += lbl_80414330[1];
    low.z += lbl_80414330[2];
    low.w += lbl_80414330[3];
    lowBits.r[0] = low.x;
    lowKeys.s[0] = lowBits.u[0] >> 7;
    lowBits.r[1] = low.y;
    lowKeys.s[1] = lowBits.u[1] >> 7;
    lowBits.r[2] = low.z;
    lowKeys.s[2] = lowBits.u[2] >> 7;
    lowBits.r[3] = low.w;
    lowKeys.s[3] = lowBits.u[3] >> 7;
    high.setAdd4(aabb.m_max, m_offsetHigh);
    high.setMul4(high, m_scale);
    high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
    high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
    high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
    high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
    high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
    high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
    high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
    high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
    high.x += lbl_80414330[0];
    high.y += lbl_80414330[1];
    high.z += lbl_80414330[2];
    high.w += lbl_80414330[3];
    highBits.r[0] = high.x;
    highKeys.s[0] = highBits.u[0] >> 7;
    highBits.r[1] = high.y;
    highKeys.s[1] = highBits.u[1] >> 7;
    highBits.r[2] = high.z;
    highKeys.s[2] = highBits.u[2] >> 7;
    highBits.r[3] = high.w;
    highKeys.s[3] = highBits.u[3] >> 7;
    // Minimum keys are even, maximum keys are odd.
    keys.min[0] = lowKeys.k[0] & 0xFFFE;
    keys.min[1] = lowKeys.k[1] & 0xFFFE;
    keys.min[2] = lowKeys.k[2] & 0xFFFE;
    keys.max[0] = highKeys.k[0] | 1;
    keys.max[1] = highKeys.k[1] | 1;
    keys.max[2] = highKeys.k[2] | 1;
    int numMarkers = m_numMarkers;
    const hkBpEndPoint* ep = m_axes[0].begin() + 1;
    int minKey;
    if (numMarkers != 0 && (minKey = (int)keys.min[0] >> (16 - m_markerBits)) > 0) {
        const u16* entry;
        const hkBpCheckMarker& marker = m_markers[minKey - 1];
        {
            int id = marker.m_nodeId;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
        entry = marker.m_list.begin();
        for (int i = marker.m_list.m_size - 1; i >= 0; i--) {
            int id = *entry++;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
        const hkBpNode& markerNode = m_nodes.begin()[marker.m_nodeId];
        ep = &m_axes[0][markerNode.m_index[4] + 1];
        const hkBpEndPoint* end = m_axes[0].begin() + markerNode.m_index[5];
        for (; ep < end; ep++) {
            if ((ep->m_value & 1) == 0) {
                int id = ep->m_nodeId;
                u32 mask = 1u << (id & 31);
                bits[id >> 5] &= ~mask;
            }
        }
        ep = &m_axes[0][markerNode.m_index[4] + 1];
    }
    {
        for (; ep->m_value < keys.min[0]; ep++) {
            int id = ep->m_nodeId;
            u32 mask = 1u << (id & 31);
            bits[id >> 5] ^= mask;
        }
    }
    {
        for (; ep->m_value < keys.max[0]; ep++) {
            if ((ep->m_value & 1) == 0) {
                int id = ep->m_nodeId;
                u32 mask = 1u << (id & 31);
                bits[id >> 5] ^= mask;
            }
        }
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_80488958;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkBpNode query;
    {
        const hkBpAxis& axis = m_axes[1];
        begin = (const hkBpEndPoint*)axis.m_data;
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.min[1]) - begin;
            query.m_index[0] = index;
        }
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.max[1]) - (begin + 1);
            query.m_index[2] = index;
        }
    }
    {
        const hkBpAxis& axis = m_axes[2];
        begin = (const hkBpEndPoint*)axis.m_data;
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.min[2]) - begin;
            query.m_index[1] = index;
        }
        {
            const hkBpEndPoint* last = axis.begin() + axis.m_size - 2;
            int index = axis.find(begin + 1, last, keys.max[2]) - (begin + 1);
            query.m_index[3] = index;
        }
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_80488948;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkBroadPhaseHandlePair pair;
    word = bits;
    pair.m_a = object;
    end = word + (m_nodes.getSize() >> 5) + 1;
    block = m_nodes.begin();
    for (; word < end; block += 32, ++word) {
        candidates = *word;
        if (candidates != 0) {
            candidate = block;
            do {
                if ((candidates & 0xF) != 0) {
                    if (candidates & 1) {
                        const hkBpNode& node = *candidate;
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate->m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodes.pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 2) {
                        const hkBpNode& node = candidate[1];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[1].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodes.pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 4) {
                        const hkBpNode& node = candidate[2];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[2].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodes.pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                    if (candidates & 8) {
                        const hkBpNode& node = candidate[3];
                        u32 candidateMin = node.m_minYZ;
                        if ((((node.m_maxYZ - query.m_minYZ) | (query.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                            if (!node.isMarker()) {
                                if (!collectNodes) {
                                    pair.m_b = candidate[3].m_handle;
                                    pairs->pushBack(pair);
                                } else {
                                    nodes.pushBackUnchecked(&node);
                                }
                            }
                        }
                    }
                }
                candidates >>= 4;
                candidate += 4;
            } while (candidates != 0);
        }
    }
    hkThreadMemory::s_instance->deallocateStack(bits);
    }
    {
        hkMonitorStream* mStream;
        char* limit;
        char* end;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)end;
            h->m_name = lbl_8059F034;
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    fn_8030FBA0(this, nodes, aabbCacheOut);
}

// Kept out of line: the box queries call it.
#pragma push
#pragma auto_inline off
const hk3AxisSweep::hkBpEndPoint* hk3AxisSweep::hkBpAxis::find(const hkBpEndPoint* begin, const hkBpEndPoint* end, u16 value) const {
    const hkBpEndPoint* lo = begin;
    const hkBpEndPoint* hi = end;
    while (hi - lo > 16) {
        const hkBpEndPoint* mid = lo + ((unsigned)(hi - lo) >> 1);
        if (mid->m_value < value) {
            lo = mid;
        }
        else {
            hi = mid;
        }
    }
    while (lo->m_value < value) {
        lo++;
    }
    return lo;
}
#pragma pop

void hk3AxisSweep::hkBpAxis::insert(hkBpNode* node, int id, u16 minKey, u16 maxKey, u16& minIndex, u16& maxIndex) {
    int newSize = m_size + 2;
    int cap = getCapacity();
    if (cap < newSize) {
        int newCap = (newSize < cap * 2) ? cap * 2 : newSize;
        hkArrayUtil::_reserve(this, newCap, sizeof(hkBpEndPoint));
    }
    m_size = newSize;
    hkBpEndPoint* p = begin() + (newSize - 3);
    while (maxKey <= p->m_value) {
        p[2] = *p;
        p--;
    }
    p[2].m_nodeId = id;
    p[2].m_value = maxKey;
    maxIndex = (p - begin()) + 2;
    while (minKey < p->m_value) {
        p[1] = *p;
        p--;
    }
    p[1].m_value = minKey;
    p[1].m_nodeId = id;
    minIndex = (p - begin()) + 1;
}

int hk3AxisSweep::getNumObjects() const {
    return m_nodes.m_size - 1;
}

void hk3AxisSweep::getAabb(const hkBroadPhaseHandle* handle, hkAabb& aabb) const {
    getAabbFromNode(&m_nodes.begin()[handle->m_id], aabb);
}

int hk3AxisSweep::getAabbCacheSize() const {
    return (m_nodes.m_size - m_numMarkers) * 2 * sizeof(hkBpAxis) + 0x24;
}

void hk3AxisSweep::getAllAabbs(hkArray<hkAabb>& aabbs) const {
    if (aabbs.getCapacity() < m_nodes.m_size - m_numMarkers) {
        hkArrayUtil::_reserve(&aabbs, m_nodes.m_size - m_numMarkers, sizeof(hkAabb));
    }
    aabbs.m_size = m_nodes.m_size - m_numMarkers;
    int out = 0;
    for (int i = 0; i < m_nodes.m_size; i++) {
        const hkBpNode* node = &m_nodes.begin()[i];
        if (((u32)node->m_handle & 1) == 0) {
            getAabbFromNode(node, aabbs.begin()[out++]);
        }
    }
}

#pragma auto_inline off
void hk3AxisSweep::getAabbFromNode(const hkBpNode* node, hkAabb& aabb) const {
    const hkBpEndPoint* xEnds = (const hkBpEndPoint*)m_axes[0].m_data;
    const hkBpEndPoint* yEnds = (const hkBpEndPoint*)m_axes[1].m_data;
    const hkBpEndPoint* zEnds = (const hkBpEndPoint*)m_axes[2].m_data;
    float invX = 1.0f / m_scale.x;
    float invY = 1.0f / m_scale.y;
    float invZ = 1.0f / m_scale.z;
    const hkVector4& offset = m_offsetLow;
    hkVector4 lo;
    hkVector4 hi;
    lo.x = (float)xEnds[node->m_index[4]].m_value * invX;
    hi.x = (float)xEnds[node->m_index[5]].m_value * invX;
    lo.y = (float)yEnds[node->m_index[0]].m_value * invY;
    hi.y = (float)yEnds[node->m_index[2]].m_value * invY;
    lo.z = (float)zEnds[node->m_index[1]].m_value * invZ;
    hi.z = (float)zEnds[node->m_index[3]].m_value * invZ;
    lo.w = 0.0f;
    hi.w = 0.0f;
    lo.sub4(offset);
    hi.sub4(offset);
    aabb.m_min = lo;
    aabb.m_max = hi;
}
#pragma auto_inline reset

// Removing the minimum shifts the endpoints between min and max by one;
// the remainder shifts by two once both endpoints have been removed.
// MATCH-ONLY: kept out of line (removeObject calls it).
#pragma push
#pragma auto_inline off
void hk3AxisSweep::hkBpAxis::remove(int minIndex, int maxIndex) {
    hkBpEndPoint* cursor = begin() + minIndex;
    hkBpEndPoint* beforeMax = begin() + maxIndex - 1;
    for (; cursor < beforeMax; ++cursor) {
        *cursor = cursor[1];
    }
    m_size -= 2;
    hkBpEndPoint* end = begin() + m_size;
    for (; cursor < end; ++cursor) {
        *cursor = cursor[2];
    }
}
#pragma pop


void hk3AxisSweep::updateNodesAfterInsert(hkBpNode* nodes, int count, hkBpNode& inserted) {
    // Compare against positions before insertion: min shifted by one, max by two. The bounds are also kept as two
    // aligned nodes on the stack (stored, never read back), as in the original.
    hkBpNode lo __attribute__((aligned(16)));
    hkBpNode hi __attribute__((aligned(16)));
    u16 yMax;
    u16 yMin;
    u16 xMin;
    u16 xMax;
    u16 zMin;
    u16 zMax;
    hkBpNode* end;
    xMin = inserted.m_index[4] - 1;
    yMin = inserted.m_index[0] - 1;
    zMin = inserted.m_index[1] - 1;
    xMax = inserted.m_index[5] - 2;
    yMax = inserted.m_index[2] - 2;
    zMax = inserted.m_index[3] - 2;
    end = nodes + count;
    lo.m_index[4] = xMin;
    lo.m_index[5] = xMin;
    lo.m_index[0] = yMin;
    lo.m_index[2] = yMin;
    lo.m_index[1] = zMin;
    lo.m_index[3] = zMin;
    hi.m_index[4] = xMax;
    hi.m_index[5] = xMax;
    hi.m_index[0] = yMax;
    hi.m_index[2] = yMax;
    hi.m_index[1] = zMax;
    hi.m_index[3] = zMax;
    for (; nodes < end; ++nodes) {
        nodes->m_index[4] += (u16)((nodes->m_index[4] > xMin) + (nodes->m_index[4] > xMax));
        nodes->m_index[0] += (u16)((nodes->m_index[0] > yMin) + (nodes->m_index[0] > yMax));
        nodes->m_index[5] += (u16)((nodes->m_index[5] > xMin) + (nodes->m_index[5] > xMax));
        nodes->m_index[2] += (u16)((nodes->m_index[2] > yMin) + (nodes->m_index[2] > yMax));
        nodes->m_index[1] += (u16)((nodes->m_index[1] > zMin) + (nodes->m_index[1] > zMax));
        nodes->m_index[3] += (u16)((nodes->m_index[3] > zMin) + (nodes->m_index[3] > zMax));
    }
}

void hk3AxisSweep::updateNodesAfterDelete(hkBpNode* nodes, int count, const hkBpNode& removed) {
    // BYTES: the bounds are also kept as two aligned nodes on the stack (stored, never read back).
    hkBpNode lo __attribute__((aligned(16)));
    hkBpNode hi __attribute__((aligned(16)));
    u16 zMax;
    u16 yMax;
    u16 xMax;
    u16 zMin;
    u16 yMin;
    u16 xMin;
    hkBpNode* end;
    xMin = removed.m_index[4];
    yMin = removed.m_index[0];
    zMin = removed.m_index[1];
    xMax = removed.m_index[5];
    yMax = removed.m_index[2];
    zMax = removed.m_index[3];
    end = nodes + count;
    lo.m_index[4] = xMin;
    lo.m_index[5] = xMin;
    lo.m_index[0] = yMin;
    lo.m_index[2] = yMin;
    lo.m_index[1] = zMin;
    lo.m_index[3] = zMin;
    lo.m_handle = (hkTypedBroadPhaseHandle*)-1;
    hi.m_index[4] = xMax;
    hi.m_index[5] = xMax;
    hi.m_index[0] = yMax;
    hi.m_index[2] = yMax;
    hi.m_index[1] = zMax;
    hi.m_index[3] = zMax;
    hi.m_handle = (hkTypedBroadPhaseHandle*)-1;
    for (; nodes != end; ++nodes) {
        nodes->m_index[4] -= (u16)((nodes->m_index[4] > xMin) + (nodes->m_index[4] > xMax));
        nodes->m_index[5] -= (u16)((nodes->m_index[5] > xMin) + (nodes->m_index[5] > xMax));
        nodes->m_index[0] -= (u16)((nodes->m_index[0] > yMin) + (nodes->m_index[0] > yMax));
        nodes->m_index[2] -= (u16)((nodes->m_index[2] > yMin) + (nodes->m_index[2] > yMax));
        nodes->m_index[1] -= (u16)((nodes->m_index[1] > zMin) + (nodes->m_index[1] > zMax));
        nodes->m_index[3] -= (u16)((nodes->m_index[3] > zMin) + (nodes->m_index[3] > zMax));
    }
}

// Build candidates on X before testing their Y/Z intervals. Crossing either
// endpoint toggles a node's bit; a minimum inside our interval adds that node.
void hk3AxisSweep::setBitsBasedOnXInterval(int count, int minKey, const hkBpNode& node,
                                         u32 id, u32* bits) {
    int minIndex = node.m_index[4];
    int maxIndex = node.m_index[5];
    // The native implementation clears whole 128-bit vectors, including padding.
    hkVector4 zero __attribute__((aligned(16)));
    zero.setZero4();
    hkVector4* clear = (hkVector4*)bits;
    for (int i = count >> 7; i >= 0; --i) {
        *clear++ = zero;
    }
    const hkBpEndPoint* cursor = m_axes[0].begin() + 1;
    int numMarkers = m_numMarkers;
    if (numMarkers != 0 && (minKey >>= 16 - m_markerBits) > 0) {
        const hkBpCheckMarker& marker = m_markers[minKey - 1];
        int markerId = marker.m_nodeId;
        int word = markerId >> 5;
        u32 mask = 1u << (markerId & 31);
        bits[word] ^= mask;
        const u16* entry = marker.m_list.begin();
        for (int i = marker.m_list.m_size - 1; i >= 0; --i, ++entry) {
            int otherId = *entry;
            if (otherId != id) {
                int word = otherId >> 5;
                u32 mask = 1u << (otherId & 31);
                bits[word] ^= mask;
            }
        }
        const hkBpNode& markerNode = m_nodes.begin()[marker.m_nodeId];
        int markerMin = markerNode.m_index[4];
        int markerMax = markerNode.m_index[5];
        cursor = m_axes[0].begin() + (markerMin + 1);
        const hkBpEndPoint* end = m_axes[0].begin() + markerMax;
        for (; cursor < end; ++cursor) {
            if ((cursor->m_value & 1) == 0) {
                int otherId = cursor->m_nodeId;
                int word = otherId >> 5;
                u32 mask = 1u << (otherId & 31);
                bits[word] &= ~mask;
            }
        }
        cursor = m_axes[0].begin() + (markerNode.m_index[4] + 1);
    }
    const hkBpEndPoint* min = m_axes[0].begin() + minIndex;
    for (; cursor < min; ++cursor) {
        int otherId = cursor->m_nodeId;
        int word = otherId >> 5;
        u32 mask = 1u << (otherId & 31);
        bits[word] ^= mask;
    }
    ++cursor;
    const hkBpEndPoint* max = m_axes[0].begin() + maxIndex;
    for (; cursor < max; ++cursor) {
        if ((cursor->m_value & 1) == 0) {
            int otherId = cursor->m_nodeId;
            int word = otherId >> 5;
            u32 mask = 1u << (otherId & 31);
            bits[word] ^= mask;
        }
    }
}

void hk3AxisSweep::reQuerySingleObject(const hkBroadPhaseHandle* handle,
                                      hkArray<hkBroadPhaseHandlePair>& pairs) {
    u32* bits;
    const u32* word;
    const hkBpNode* query;
    const hkBpNode* block;
    const u32* end;
    int count = m_nodes.m_size;
    bits = (u32*)hkThreadMemory::s_instance->allocateStack(((count >> 5) + 8) * sizeof(u32));
    word = bits;
    query = &m_nodes.begin()[handle->m_id];
    setBitsBasedOnXInterval(count, m_axes[0][query->m_index[4]].m_value,
                           *query, (u16)handle->m_id, bits);
    hkBroadPhaseHandlePair pair;
    pair.m_a = (hkTypedBroadPhaseHandle*)handle;
    end = bits + (m_nodes.m_size >> 5) + 1;
    block = m_nodes.begin();
    for (; word < end; block += 32, ++word) {
        const hkBpNode* candidate = block;
        u32 candidates = *word;
        while (candidates != 0) {
            if ((candidates & 0xFF) == 0) {
                candidates >>= 8;
                candidate += 8;
                continue;
            }
            if (candidates & 1) {
                // Two packed 16-bit comparisons reject disjoint Y/Z intervals.
                // TODO: clean up: only the candidate's min is held in a local (load order)
                u32 candidateMin = candidate->m_minYZ;
                if ((((candidate->m_maxYZ - query->m_minYZ) | (query->m_maxYZ - candidateMin)) & 0x80008000u) == 0 &&
                    ((u32)candidate->m_handle & 1) == 0) {
                    pair.m_b = candidate->m_handle;
                    pairs.pushBack(pair);
                }
            }
            candidates >>= 1;
            ++candidate;
        }
    }
    hkThreadMemory::s_instance->deallocateStack(bits);
}

// Quantizes the box, inserts its endpoints, and reports the pairs of the new object (markers list its id instead).
void hk3AxisSweep::addObject(hkBroadPhaseHandle* object, const hkAabb& aabb,
    hkArray<hkBroadPhaseHandlePair>& pairsOut) {
    // MATCH-ONLY: the float bits are read back through unions, and the clamps are written lane by lane.
    struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
    hkVector4 high;
    union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
    hkVector4 low;
    union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
    union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
    low.setAdd4(aabb.m_min, m_offsetLow);
    low.setMul4(low, m_scale);
    low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
    low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
    low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
    low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
    low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
    low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
    low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
    low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
    low.x += lbl_80414330[0];
    low.y += lbl_80414330[1];
    low.z += lbl_80414330[2];
    low.w += lbl_80414330[3];
    lowBits.r[0] = low.x;
    lowKeys.s[0] = lowBits.u[0] >> 7;
    lowBits.r[1] = low.y;
    lowKeys.s[1] = lowBits.u[1] >> 7;
    lowBits.r[2] = low.z;
    lowKeys.s[2] = lowBits.u[2] >> 7;
    lowBits.r[3] = low.w;
    lowKeys.s[3] = lowBits.u[3] >> 7;
    high.setAdd4(aabb.m_max, m_offsetHigh);
    high.setMul4(high, m_scale);
    high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
    high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
    high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
    high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
    high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
    high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
    high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
    high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
    high.x += lbl_80414330[0];
    high.y += lbl_80414330[1];
    high.z += lbl_80414330[2];
    high.w += lbl_80414330[3];
    highBits.r[0] = high.x;
    highKeys.s[0] = highBits.u[0] >> 7;
    highBits.r[1] = high.y;
    highKeys.s[1] = highBits.u[1] >> 7;
    highBits.r[2] = high.z;
    highKeys.s[2] = highBits.u[2] >> 7;
    highBits.r[3] = high.w;
    highKeys.s[3] = highBits.u[3] >> 7;
    // Minimum keys are even, maximum keys are odd.
    keys.min[0] = lowKeys.k[0] & 0xFFFE;
    keys.min[1] = lowKeys.k[1] & 0xFFFE;
    keys.min[2] = lowKeys.k[2] & 0xFFFE;
    keys.max[0] = highKeys.k[0] | 1;
    keys.max[1] = highKeys.k[1] | 1;
    keys.max[2] = highKeys.k[2] | 1;
    u32* word;
    u16 marked;
    u32 candidates;
    const hkBpNode* candidate;
    const u32* end;
    const hkBpNode* block;
    hkBpNode* nodes;
    int id = m_nodes.getSize();
    if (m_nodes.m_size == m_nodes.getCapacity()) {
        hkArrayUtil::_reserveMore(&m_nodes, sizeof(hkBpNode));
    }
    hkBpNode& node = m_nodes.begin()[m_nodes.m_size++];
    nodes = m_nodes.begin();
    m_axes[0].insert(nodes, id, keys.min[0], keys.max[0], node.m_index[4], node.m_index[5]);
    m_axes[1].insert(nodes, id, keys.min[1], keys.max[1], node.m_index[0], node.m_index[2]);
    m_axes[2].insert(nodes, id, keys.min[2], keys.max[2], node.m_index[1], node.m_index[3]);
    updateNodesAfterInsert(nodes, id, node);
    node.m_handle = (hkTypedBroadPhaseHandle*)object;
    object->m_id = id;
    int numNodes = m_nodes.getSize();
    hkLocalBuffer<u32> bits((numNodes >> 5) + 8);
    word = bits.m_data;
    setBitsBasedOnXInterval(numNodes, keys.min[0], node, (u16)id, word);
    hkBroadPhaseHandlePair pair;
    pair.m_a = (hkTypedBroadPhaseHandle*)object;
    end = word + (m_nodes.getSize() >> 5) + 1;
    block = m_nodes.begin();
    for (; word < end; block += 32, ++word) {
        candidate = block;
        candidates = *word;
        while (candidates != 0) {
            if ((candidates & 0xFF) == 0) {
                candidates >>= 8;
                candidate += 8;
                continue;
            }
            if (candidates & 1) {
                u32 cm = candidate->m_minYZ;
                u32 nm = node.m_minYZ;
                u32 cx = candidate->m_maxYZ;
                u32 nx = node.m_maxYZ;
                nx -= cm;
                cx -= nm;
                cx |= nx;
                if ((cx & 0x80008000u) == 0) {
                    if (!candidate->isMarker()) {
                        pair.m_b = candidate->m_handle;
                        pairsOut.pushBack(pair);
                    } else {
                        marked = id;
                        candidate->getMarker(m_markers).m_list.pushBack(marked);
                    }
                }
            }
            candidates >>= 1;
            ++candidate;
        }
    }
}

// The pairs the object was in are reported (a marker drops the object from its list instead), its endpoints are
// removed from the axes, and the last node moves into its slot (taking over its id).
void hk3AxisSweep::removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut) {
    // TODO: clean up: the locals are declared up front in the order of the target's register allocation.
    u32* word;
    u32 candidates;
    const hkBpNode* candidate;
    const u32* end;
    const hkBpNode* block;
    int numNodes = m_nodes.getSize();
    u32 id = object->m_id;
    hkBpNode& node = m_nodes[id];
    {
        hkLocalBuffer<u32> bits(((u32)numNodes >> 5) + 8);
        word = bits.m_data;
        setBitsBasedOnXInterval(numNodes, m_axes[0][node.m_index[4]].m_value, node, (u16)id, word);
        hkBroadPhaseHandlePair pair;
        pair.m_a = (hkTypedBroadPhaseHandle*)object;
        end = word + (m_nodes.getSize() >> 5) + 1;
        block = m_nodes.begin();
        for (; word < end; block += 32, ++word) {
            candidate = block;
            candidates = *word;
            while (candidates != 0) {
                if ((candidates & 0xFF) == 0) {
                    candidates >>= 8;
                    candidate += 8;
                    continue;
                }
                if (candidates & 1) {
                    u32 candidateMin = candidate->m_minYZ;
                    if ((((candidate->m_maxYZ - node.m_minYZ) | (node.m_maxYZ - candidateMin)) & 0x80008000u) == 0) {
                        if (!candidate->isMarker()) {
                            pair.m_b = candidate->m_handle;
                            pairsOut.pushBack(pair);
                        } else {
                            hkArray<u16>& list = candidate->getMarker(m_markers).m_list;
                            list.removeAt(list.indexOf((u16)id));
                        }
                    }
                }
                candidates >>= 1;
                ++candidate;
            }
        }
    }
    hkBpNode* nodes = m_nodes.begin();
    m_axes[0].remove(node.m_index[4], node.m_index[5]);
    m_axes[1].remove(node.m_index[0], node.m_index[2]);
    m_axes[2].remove(node.m_index[1], node.m_index[3]);
    updateNodesAfterDelete(nodes, numNodes, node);
    if (id < numNodes - 1) {
        node = m_nodes[numNodes - 1];
        m_axes[0][node.m_index[4]].m_nodeId = id;
        m_axes[0][node.m_index[5]].m_nodeId = id;
        if (!node.isMarker()) {
            m_axes[1][node.m_index[0]].m_nodeId = id;
            m_axes[1][node.m_index[2]].m_nodeId = id;
            m_axes[2][node.m_index[1]].m_nodeId = id;
            m_axes[2][node.m_index[3]].m_nodeId = id;
            node.m_handle->m_id = id;
        } else {
            node.getMarker(m_markers).m_nodeId = id;
        }
        // The moved object is listed (under its old id) by the markers its X interval covers.
        if (m_numMarkers != 0 && !node.isMarker()) {
            int minMarker = m_axes[0][node.m_index[4]].m_value >> (16 - m_markerBits);
            if (minMarker > 0) {
                if (m_nodes[m_markers[minMarker - 1].m_nodeId].m_index[5] > node.m_index[4]) {
                    minMarker--;
                }
            }
            int maxMarker = (m_axes[0][node.m_index[5]].m_value >> (16 - m_markerBits)) - 1;
            for (int i = minMarker; i <= maxMarker; i++) {
                hkArray<u16>& list = m_markers[i].m_list;
                list[list.indexOf((u16)(numNodes - 1))] = id;
            }
        }
    }
    m_nodes.setSize(numNodes - 1);
}

// mergeBatch and the endpoint sort (both defined below).
extern "C" void fn_8030A6DC(hk3AxisSweep::hkBpAxis* axis, hk3AxisSweep::hkBpNode* nodes, int count, int extra,
                            int tableIndex, hk3AxisSweep::hkBpEndPoint* dst);
extern "C" void fn_8030CE84(void* a, int n);

// removeBatch (defined below).
extern "C" void fn_8030AC0C(hk3AxisSweep::hkBpAxis* axis, hk3AxisSweep::hkBpNode* nodes, int axisIndex, int** remap);

// Room for the new nodes and endpoints is made first; the endpoints are written unsorted behind the old ones, sorted
// among themselves and merged into each axis. The new pairs are then found through queryBatchAabbSub over a bit field.
void hk3AxisSweep::addObjectBatch(hkArray<hkBroadPhaseHandle*>& addObjectList, hkArray<hkAabb>& addAabbList,
    hkArray<hkBroadPhaseHandlePair>& newPairs) {
    if (addAabbList.getSize() < 1) {
        return;
    }
    int oldSizeY, oldSizeX, oldSizeZ, oldNumNodes;
    int firstId = m_nodes.getSize();
    int numAdd = addObjectList.getSize();
    oldNumNodes = m_nodes.m_size;
    m_nodes.setSize(oldNumNodes + numAdd);
    int oldSizes[3];
    oldSizes[0] = m_axes[0].getSize();
    oldSizes[1] = m_axes[1].getSize();
    oldSizes[2] = m_axes[2].getSize();
    hkBpEndPoint* added[3];
    oldSizeX = m_axes[0].m_size;
    m_axes[0].setSize(oldSizeX + numAdd * 2);
    added[0] = &m_axes[0][oldSizeX];
    oldSizeY = m_axes[1].m_size;
    m_axes[1].setSize(oldSizeY + numAdd * 2);
    added[1] = &m_axes[1][oldSizeY];
    oldSizeZ = m_axes[2].m_size;
    m_axes[2].setSize(oldSizeZ + numAdd * 2);
    added[2] = &m_axes[2][oldSizeZ];
    for (int i = 0; i < numAdd; i++) {
        struct { u32 min[4]; u32 max[4]; } keys __attribute__((aligned(16)));
        hkVector4 high;
        union { hkReal r[4]; u32 u[4]; } highBits __attribute__((aligned(16)));
        hkVector4 low;
        union { hkReal r[4]; u32 u[4]; } lowBits __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } highKeys __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } lowKeys __attribute__((aligned(16)));
        const hkAabb& aabb = addAabbList[i];
        // MATCH-ONLY: the float bits are read back through unions, and the clamps are written lane by lane.
        low.setAdd4(aabb.m_min, m_offsetLow);
        low.setMul4(low, m_scale);
        low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
        low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
        low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
        low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
        low.x = low.x > lbl_80414340[0] ? low.x : lbl_80414340[0];
        low.y = low.y > lbl_80414340[1] ? low.y : lbl_80414340[1];
        low.z = low.z > lbl_80414340[2] ? low.z : lbl_80414340[2];
        low.w = low.w > lbl_80414340[3] ? low.w : lbl_80414340[3];
        low.x += lbl_80414330[0];
        low.y += lbl_80414330[1];
        low.z += lbl_80414330[2];
        low.w += lbl_80414330[3];
        lowBits.r[0] = low.x;
        lowKeys.s[0] = lowBits.u[0] >> 7;
        lowBits.r[1] = low.y;
        lowKeys.s[1] = lowBits.u[1] >> 7;
        lowBits.r[2] = low.z;
        lowKeys.s[2] = lowBits.u[2] >> 7;
        lowBits.r[3] = low.w;
        lowKeys.s[3] = lowBits.u[3] >> 7;
        high.setAdd4(aabb.m_max, m_offsetHigh);
        high.setMul4(high, m_scale);
        high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
        high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
        high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
        high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
        high.x = high.x > lbl_80414340[0] ? high.x : lbl_80414340[0];
        high.y = high.y > lbl_80414340[1] ? high.y : lbl_80414340[1];
        high.z = high.z > lbl_80414340[2] ? high.z : lbl_80414340[2];
        high.w = high.w > lbl_80414340[3] ? high.w : lbl_80414340[3];
        high.x += lbl_80414330[0];
        high.y += lbl_80414330[1];
        high.z += lbl_80414330[2];
        high.w += lbl_80414330[3];
        highBits.r[0] = high.x;
        highKeys.s[0] = highBits.u[0] >> 7;
        highBits.r[1] = high.y;
        highKeys.s[1] = highBits.u[1] >> 7;
        highBits.r[2] = high.z;
        highKeys.s[2] = highBits.u[2] >> 7;
        highBits.r[3] = high.w;
        highKeys.s[3] = highBits.u[3] >> 7;
        keys.min[0] = lowKeys.k[0] & 0xFFFE;
        keys.min[1] = lowKeys.k[1] & 0xFFFE;
        keys.min[2] = lowKeys.k[2] & 0xFFFE;
        keys.max[0] = highKeys.k[0] | 1;
        keys.max[1] = highKeys.k[1] | 1;
        keys.max[2] = highKeys.k[2] | 1;
        int id = firstId + i;
        hkBroadPhaseHandle* object = addObjectList[i];
        m_nodes[id].m_handle = (hkTypedBroadPhaseHandle*)object;
        object->m_id = id;
        added[0][i + i].m_value = keys.min[0];
        added[0][i + i].m_nodeId = id;
        added[0][i + i + 1].m_value = keys.max[0];
        added[0][i + i + 1].m_nodeId = id;
        added[1][i + i].m_value = keys.min[1];
        added[1][i + i].m_nodeId = id;
        added[1][i + i + 1].m_value = keys.max[1];
        added[1][i + i + 1].m_nodeId = id;
        added[2][i + i].m_value = keys.min[2];
        added[2][i + i].m_nodeId = id;
        added[2][i + i + 1].m_value = keys.max[2];
        added[2][i + i + 1].m_nodeId = id;
    }
    hkBpNode* nodes = m_nodes.begin();
    for (int i = 0; i < 3; i++) {
        fn_8030CE84(added[i], numAdd * 2);
    }
    hkBpEndPoint* buffer = (hkBpEndPoint*)hkThreadMemory::s_instance->allocateStack(oldSizes[0] * sizeof(hkBpEndPoint));
    for (int i = 0; i < 3; i++) {
        fn_8030A6DC(&m_axes[i], nodes, oldSizes[i], numAdd * 2, i, buffer);
    }
    hkThreadMemory::s_instance->deallocateStack(buffer);
    if (m_numMarkers != 0) {
        {
            int n = numAdd * 2;
            for (int i = 0; i < m_numMarkers; i++) {
                hkBpNode& markerNode = m_nodes[m_markers[i].m_nodeId];
                markerNode.m_index[2] += n;
                markerNode.m_index[3] += n;
            }
        }
    }
    int numNodes = m_nodes.getSize();
    int numBytes = numNodes >> 3;
    u32* bits = (u32*)hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * sizeof(u32));
    {
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits;
        for (int i = numBytes >> 4; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    {
        int id;
        int bit;
        int word;
        for (int i = 0; i < numAdd; i++) {
            id = firstId + i;
            word = id >> 5;
            bit = 1 << (id & 31);
            bits[word] ^= bit;
        }
    }
    fn_8030D7C8(bits, newPairs, true);
    hkThreadMemory::s_instance->deallocateStack(bits);
}

// The pairs of the removed objects are reported through queryBatchAabbSub over their bit field; their nodes are then
// compacted (the last live node fills each hole), the axes renumbered through the old-to-new map, and the markers'
// X intervals shrunk by the endpoints removed.
void hk3AxisSweep::removeObjectBatch(hkArray<hkBroadPhaseHandle*>& removeObjectList,
                                     hkArray<hkBroadPhaseHandlePair>& delPairsOut) {
    // TODO: clean up: the count of removed objects is declared first, as the target's register allocation needs.
    int numRemove = removeObjectList.getSize();
    int numNodes = m_nodes.getSize();
    int numBytes = numNodes >> 3;
    u32* bits = (u32*)hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * sizeof(u32));
    {
        // The bit field is cleared in whole 128-bit vectors.
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits;
        for (int i = numBytes >> 4; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    for (int i = 0; i < numRemove; i++) {
        int id = removeObjectList[i]->m_id;
        bits[id >> 5] ^= 1u << (id & 31);
    }
    fn_8030D7C8(bits, delPairsOut, false);
    hkThreadMemory::s_instance->deallocateStack(bits);

    // The removed nodes point at a placeholder handle until they are compacted away.
    int* remap;
    hkBroadPhaseHandle removed;
    removed.m_id = 0;
    for (int i = 0; i < numRemove; i++) {
        m_nodes[removeObjectList[i]->m_id].m_handle = (hkTypedBroadPhaseHandle*)&removed;
        removeObjectList[i]->m_id = 0;
    }
    remap = (int*)hkThreadMemory::s_instance->allocateStack(numNodes * sizeof(int));
    int last = numNodes - 1;
    for (int i = 0; i <= last;) {
        hkBpNode& lastNode = m_nodes[last];
        if (lastNode.m_handle == (hkTypedBroadPhaseHandle*)&removed) {
            remap[last] = -1;
            last--;
            continue;
        }
        hkBpNode& node = m_nodes[i];
        if (node.m_handle == (hkTypedBroadPhaseHandle*)&removed) {
            node = lastNode;
            remap[last] = i;
            remap[i] = -1;
            if (!node.isMarker()) {
                node.m_handle->m_id = i;
            } else {
                node.getMarker(m_markers).m_nodeId = i;
            }
            last--;
        } else {
            remap[i] = i;
        }
        i++;
    }
    numNodes = last + 1;
    m_nodes.setSize(numNodes);
    fn_8030AC0C(&m_axes[0], m_nodes.begin(), 0, &remap);
    fn_8030AC0C(&m_axes[1], m_nodes.begin(), 1, &remap);
    fn_8030AC0C(&m_axes[2], m_nodes.begin(), 2, &remap);
    if (m_numMarkers != 0) {
        for (int i = 0; i < m_numMarkers; i++) {
            hkBpCheckMarker& marker = m_markers[i];
            hkBpNode& markerNode = m_nodes[marker.m_nodeId];
            markerNode.m_index[2] -= numRemove * 2;
            markerNode.m_index[3] -= numRemove * 2;
            for (int j = 0; j < marker.m_list.getSize(); j++) {
                marker.m_list[j] = remap[marker.m_list[j]];
            }
        }
    }
    hkThreadMemory::s_instance->deallocateStack(remap);
}

// Factory of the 3-axis sweep broadphase (map name hk3AxisSweep16CreateBroadPhase).


hkBroadPhase* hk3AxisSweep16CreateBroadPhase(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers) {
    return new hk3AxisSweep(worldMin, worldMax, numMarkers);
}

// Six words filled by the __sinit (lbl_805332B0, 16-aligned .bss); read by three functions of the unit through a
// base pointer. HYPOTHESIS: a constructed table of per-axis offsets; the meaning of the values is not recovered.
struct hk3AxisSweepStaticTable {
    int m_values[6];
    hk3AxisSweepStaticTable() {
        m_values[0] = 8;
        m_values[1] = 10;
        m_values[2] = 0;
        m_values[3] = 4;
        m_values[4] = 2;
        m_values[5] = 6;
    }
};
static hk3AxisSweepStaticTable s_hk3AxisSweepStaticTable;

// Weak inline copies emitted in this unit; extern "C" placeholders under their fn_ names until the
// instantiating callers are written (shape from https://github.com/jj-link/brawl src/havok/fn_<addr>.cpp).
// hkAlgorithm::quickSort<hk3AxisSweep::hkBpEndPoint> / <hk3AxisSweep::ValueIntPair> and their less<> overloads
extern "C" void fn_8030CEEC(void* a, int lo, int hi, unsigned char* cmp);
extern "C" void fn_8031041C(void* a, int lo, int hi, unsigned char* cmp);
extern "C" void fn_8030CEB0(void* a, int n, unsigned char* cmp);
extern "C" void fn_803103E0(void* a, int n, unsigned char* cmp);
// TODO: cleanup (shape from jj-link/brawl fn_8030CE84)
// Not inlined: calcAabbCacheInternal (fn_8030FBA0) calls it.
#pragma push
#pragma auto_inline off
extern "C" void fn_8030CE84(void* a, int n) {
    unsigned char c = 0;
    fn_8030CEB0(a, n, &c);
}
#pragma pop
#pragma push
#pragma dont_inline on
// TODO: cleanup (shape from jj-link/brawl fn_8030CEB0)
extern "C" void fn_8030CEB0(void* a, int n, unsigned char* cmp) {
    if (n > 1) {
        unsigned char c = *cmp;
        fn_8030CEEC(a, 0, n - 1, &c);
    }
}
#pragma pop
// TODO: cleanup (shape from jj-link/brawl fn_803103B4)
// Not inlined: defragment calls it.
#pragma push
#pragma auto_inline off
extern "C" void fn_803103B4(void* a, int n) {
    unsigned char c = 0;
    fn_803103E0(a, n, &c);
}
#pragma pop
#pragma push
#pragma dont_inline on
// TODO: cleanup (shape from jj-link/brawl fn_803103E0)
extern "C" void fn_803103E0(void* a, int n, unsigned char* cmp) {
    if (n > 1) {
        unsigned char c = *cmp;
        fn_8031041C(a, 0, n - 1, &c);
    }
}
#pragma pop

// fn_8030CEEC: body from https://github.com/jj-link/brawl src/havok/fn_8030CEEC.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8030CEEC {
struct Pair { unsigned short key; unsigned short val; };
struct Flag { signed char value; Flag(bool b) : value(b) {} operator bool() const { return value != 0; } };
struct Comp {
    Flag operator()(const Pair& a, const Pair& b) const { return (int)a.key - (int)b.key < 0; }
};
// TODO: cleanup (shape from jj-link/brawl fn_8030CEEC)
extern "C" void fn_8030CEEC(Pair* arr, int lo, int hi, Comp comp) {
top:
    Pair pivot __attribute__((aligned(16)));
    pivot = arr[(unsigned int)(lo + hi) >> 1];
    int j = hi;
    int i = lo;
    do {
        while (comp(arr[i], pivot)) { ++i; }
        while (comp(pivot, arr[j])) { --j; }
        if (j >= i) {
            if (j != i) {
                Pair temp __attribute__((aligned(16)));
                temp = arr[j];
                arr[j] = arr[i];
                arr[i] = temp;
            }
            --j;
            ++i;
        }
    } while (i <= j);
    if (lo < j) {
        fn_8030CEEC(arr, lo, j, comp);
    }
    if (i < hi) { lo = i; goto top; }
}
} // namespace jj_fn_8030CEEC

// fn_8031041C: body from https://github.com/jj-link/brawl src/havok/fn_8031041C.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_8031041C {
struct Pair { unsigned short key; unsigned short val; };
struct Flag { signed char value; Flag(bool b) : value(b) {} operator bool() const { return value != 0; } };
struct Comp {
    Flag operator()(const Pair& a, const Pair& b) const { return (int)a.key - (int)b.key < 0; }
};

// TODO: cleanup (shape from jj-link/brawl fn_8031041C)
extern "C" void fn_8031041C(Pair* arr, int lo, int hi, Comp comp) {
top:
    Pair pivot __attribute__((aligned(16)));
    pivot = arr[(unsigned int)(lo + hi) >> 1];
    int j = hi;
    int i = lo;
    do {
        while (comp(arr[i], pivot)) { ++i; }
        while (comp(pivot, arr[j])) { --j; }
        if (j >= i) {
            if (j != i) {
                Pair temp __attribute__((aligned(16)));
                temp = arr[j];
                arr[j] = arr[i];
                arr[i] = temp;
            }
            --j;
            ++i;
        }
    } while (i <= j);
    if (lo < j) {
        fn_8031041C(arr, lo, j, comp);
    }
    if (i < hi) { lo = i; goto top; }
}
} // namespace jj_fn_8031041C

// fn_80312920: body from https://github.com/jj-link/brawl src/havok/fn_80312920.cpp (namespaced; callee rebound to our C++ name).
#include <types.h>
namespace jj_fn_80312920 {
#pragma use_lmw_stmw on
extern "C" char lbl_80414360[];
class Object_vptr_0 {
public:
virtual void slot0();
virtual void slot1(const char*, int, void*);
virtual void slot2(const char*, int, void*, u32, u32);
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
};
class Class_804888F8 {
public:
virtual void fn_8030A578();
virtual void fn_80312920();
virtual void fn_8030B884();
virtual void fn_8030C454();
virtual void fn_8030BFB8();
virtual void fn_8030D044();
virtual void fn_8030D69C();
};
struct Ent { char pad[4]; void* ptr; u32 count; u32 flags; };
struct Self {
char pad0[0x70];
void* p70; u32 c74; u32 f78;
void* p7c; u32 c80; u32 f84;
void* p88; u32 c8c; u32 f90;
void* p94; u32 c98; u32 f9c;
u32 fa0; char padA4[4]; Ent* paa8;
};
inline void start(Self* self, Object_vptr_0* r, char* name, int size) {
r->slot1(name,size,self);
}
// TODO: cleanup (shape from jj-link/brawl fn_80312920)
extern "C" void fn_80312920(Self* self,Object_vptr_0* r) {
char* base=lbl_80414360;
start(self,r,base+0x3D,4);
char* s48=base+0x48;
if (!(self->f78 & 0x80000000)) r->slot2(s48,4,self->p70,self->c74*16,self->f78*16);
char* s4e=lbl_80414360+0x4E;
if (!(self->f84 & 0x80000000)) r->slot2(s4e,4,self->p7c,self->c80*4,self->f84*4);
s4e=lbl_80414360+0x4E;
if (!(self->f90 & 0x80000000)) r->slot2(s4e,4,self->p88,self->c8c*4,self->f90*4);
s4e=lbl_80414360+0x4E;
if (!(self->f9c & 0x80000000)) r->slot2(s4e,4,self->p94,self->c98*4,self->f9c*4);
if(self->fa0!=0) r->slot2(lbl_80414360+0x53,4,self->paa8,self->fa0*16,0);
char* p53;
int off;
int i=0;
if((int)self->fa0>0) {
off=0;
p53=lbl_80414360+0x53;
for(;i<(int)self->fa0;off+=16,i++) {
Ent* e=(Ent*)((char*)self->paa8+off);
if(!(e->flags&0x80000000)) r->slot2(p53,8,e->ptr,e->count*2,(e->flags&0x3FFFFFFF)*2);
}
}
r->slot6();
}
} // namespace jj_fn_80312920

// shiftAllObjects: quantizes the shift per axis (to an even step so endpoint parity is kept), reports the shift that
// quantization gives, and moves every endpoint except the two sentinels by it; an endpoint that would leave the
// range is clamped to its edge and its object is reported as entering the border. HYPOTHESIS: parameter names.
extern "C" void fn_80312B34(hk3AxisSweep* sweep, const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                            hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder) {
    // MATCH-ONLY: the explicit alignment turns copy propagation off as in the original (indexed loops).
    hkVector4 shift __attribute__((aligned(16))) = shiftDistance;
    int intShift[3];
    for (int i = 0; i < 3; i++) {
        hkReal value = shift(i);
        intShift[i] = hkMath::hkFloatToInt(value * sweep->m_scale(i)) & ~1;
        shift(i) = hkReal(intShift[i]) / sweep->m_scale(i);
    }
    effectiveShiftDistanceOut = shift;
    for (int axisIndex = 0; axisIndex < 3; axisIndex++) {
        hk3AxisSweep::hkBpAxis& axis = sweep->m_axes[axisIndex];
        int axisShift = intShift[axisIndex];
        for (int i = 1; i < axis.getSize() - 1; i++) {
            hk3AxisSweep::hkBpEndPoint& ep = axis[i];
            int value = ep.m_value;
            if (value > 1 && value < 0xFFFC) {
                int newValue = value + axisShift;
                if (newValue < 0) {
                    newValue = value & 1;
                    objectsEnteringBroadphaseBorder.pushBack(sweep->m_nodes[ep.m_nodeId].m_handle);
                } else if (newValue >= 0xFFFC) {
                    newValue = (value & 1) | 0xFFFC;
                    objectsEnteringBroadphaseBorder.pushBack(sweep->m_nodes[ep.m_nodeId].m_handle);
                }
                ep.m_value = newValue;
            }
        }
    }
}

// shiftBroadPhase: shifts every object the opposite way, moves the dequantization offsets by the shift actually
// applied (the upper offset stays one quantization step above the lower one) and reports that shift.
// HYPOTHESIS: the names of the offsets at 0x40 and 0x50.
extern "C" void fn_80312D68(hk3AxisSweep* sweep, const hkVector4& shiftDistance, hkVector4& effectiveShiftDistanceOut,
                            hkArray<hkBroadPhaseHandle*>& objectsEnteringBroadphaseBorder) {
    hkVector4 negShift;
    negShift.setNeg4(shiftDistance);
    hkVector4 effectiveShift;
    sweep->shiftAllObjects(negShift, effectiveShift, objectsEnteringBroadphaseBorder);
    hkVector4& offsetLow = sweep->m_offsetLow;
    hkVector4& offsetHigh = sweep->m_offsetHigh;
    offsetLow.add4(effectiveShift);
    hkVector4 step;
    step.set(1.0f / sweep->m_scale.x, 1.0f / sweep->m_scale.y, 1.0f / sweep->m_scale.z, 0.0f);
    offsetHigh.setAdd4(offsetLow, step);
    effectiveShiftDistanceOut.setNeg4(effectiveShift);
}

// removeBatch: compacts one axis after objects were removed. remap gives each old node index its new index (negative
// for a removed node); kept endpoints are renumbered and each node's endpoint index for this axis (min or max,
// chosen by the endpoint key's low bit, at the offsets of the static table) is updated.
// HYPOTHESIS: the parameter types.
extern "C" void fn_8030AC0C(hk3AxisSweep::hkBpAxis* axis, hk3AxisSweep::hkBpNode* nodes, int axisIndex, int** remap) {
    const int* offsets = &s_hk3AxisSweepStaticTable.m_values[axisIndex * 2];
    int newSize = 0;
    hk3AxisSweep::hkBpEndPoint* end = axis->begin() + axis->getSize();
    hk3AxisSweep::hkBpEndPoint* dst = axis->begin();
    for (hk3AxisSweep::hkBpEndPoint* src = axis->begin(); src < end; src++) {
        int node = (*remap)[src->m_nodeId];
        if (node >= 0) {
            u16 value = src->m_value;
            dst->m_value = value;
            u16* slot = (u16*)((char*)&nodes[node] + offsets[value & 1]);
            dst->m_nodeId = node;
            *slot = newSize;
            dst++;
            newSize++;
        }
    }
    axis->setSize(newSize);
}

// Kept out of line (calcAabbCache, fn_8030FA54, calls it).
#pragma push
#pragma auto_inline off

// The cache axes wrap the endpoint storage that follows them in the cache block.
// HYPOTHESIS: a stand-in for the axis constructor over a buffer; the placement delete makes the new-expressions
// keep their cleanup records on the stack, as the target does.
struct hk3AxisSweepCacheAxis : hkArray<hk3AxisSweep::hkBpEndPoint> {
    static void* operator new(unsigned long, void* where) { return where; }
    static void operator delete(void*, void*) {}
    hk3AxisSweepCacheAxis(hk3AxisSweep::hkBpEndPoint* buffer, int capacity)
        : hkArray<hk3AxisSweep::hkBpEndPoint>(buffer, 0, capacity) {}
};

// calcAabbCacheInternal: three sorted axes of the endpoints of the given nodes, behind min and max sentinels.
// HYPOTHESIS: the parameter types.
extern "C" void fn_8030FBA0(const hk3AxisSweep* sweep, const hkArray<const hk3AxisSweep::hkBpNode*>& nodes, void* aabbCacheOut) {
    typedef hk3AxisSweep::hkBpEndPoint EP;
    hkArray<EP>* axes = (hkArray<EP>*)aabbCacheOut;
    EP* buffer = (EP*)(axes + 3);
    const int capacity = nodes.getSize() * 2 + 2;
    new (&axes[0]) hk3AxisSweepCacheAxis(buffer, capacity);
    new (&axes[1]) hk3AxisSweepCacheAxis(buffer + capacity, capacity);
    new (&axes[2]) hk3AxisSweepCacheAxis(buffer + capacity * 2, capacity);
    int i = nodes.getSize();
    EP minEnd;
    minEnd.m_value = 0;
    minEnd.m_nodeId = 0;
    const hk3AxisSweep::hkBpNode* const* n = nodes.begin();
    i--;
    axes[0].pushBackUnchecked(minEnd);
    axes[1].pushBackUnchecked(minEnd);
    axes[2].pushBackUnchecked(minEnd);
    for (; i >= 0; i--) {
        axes[0].pushBackUnchecked(sweep->m_axes[0][(*n)->m_index[4]]);
        axes[0].pushBackUnchecked(sweep->m_axes[0][(*n)->m_index[5]]);
        axes[1].pushBackUnchecked(sweep->m_axes[1][(*n)->m_index[0]]);
        axes[1].pushBackUnchecked(sweep->m_axes[1][(*n)->m_index[2]]);
        axes[2].pushBackUnchecked(sweep->m_axes[2][(*n)->m_index[1]]);
        axes[2].pushBackUnchecked(sweep->m_axes[2][(*n)->m_index[3]]);
        n++;
    }
    for (int j = 0; j < 3; j++) {
        fn_8030CE84(axes[j].begin() + 1, axes[j].getSize() - 1);
    }
    EP maxEnd;
    maxEnd.m_value = 0xFFFC;
    maxEnd.m_nodeId = 0;
    axes[0].pushBackUnchecked(maxEnd);
    axes[1].pushBackUnchecked(maxEnd);
    axes[2].pushBackUnchecked(maxEnd);
}

#pragma pop

// calcAabbCache: the cache of the broad-phase nodes of the given collidables.
extern "C" void fn_8030FA54(hk3AxisSweep* sweep, const hkArray<hkCollidable*>& collidables, void* aabbCacheOut) {
    hkLocalArray<const hk3AxisSweep::hkBpNode*> nodes(collidables.getSize());
    for (int i = 0; i < collidables.getSize(); i++) {
        nodes.pushBackUnchecked(&sweep->m_nodes[collidables[i]->m_broadPhaseHandle.m_id]);
    }
    fn_8030FBA0(sweep, nodes, aabbCacheOut);
}

// The nodes are reordered by the key of their X minimum (the sentinel at 0 stays first); handles, check markers,
// marker lists and the endpoints of all three axes are renumbered through the old-to-new map.
void hk3AxisSweep::defragment() {
    int numNodes = m_nodes.getSize();
    hkLocalBuffer<hkBpNode> oldNodes(numNodes);
    hkLocalBuffer<ValueIntPair> order(numNodes);
    hkLocalBuffer<int> remap(numNodes);
    for (int i = 0; i < m_nodes.getSize(); i++) {
        oldNodes[i] = m_nodes[i];
        order[i].m_value = m_axes[0][m_nodes[i].m_index[4]].m_value;
        order[i].m_index = i;
    }
    fn_803103B4(&order[1], numNodes - 1);
    for (int i = 0; i < m_nodes.getSize(); i++) {
        remap[order[i].m_index] = i;
        m_nodes[i] = oldNodes[order[i].m_index];
    }
    for (int i = 1; i < m_nodes.getSize(); i++) {
        hkBpNode& node = m_nodes[i];
        if (!node.isMarker()) {
            node.m_handle->m_id = i;
        } else {
            node.getMarker(m_markers).m_nodeId = i;
        }
    }
    for (int i = 0; i < m_numMarkers; i++) {
        hkBpCheckMarker& marker = m_markers[i];
        for (int j = marker.m_list.getSize() - 1; j >= 0; j--) {
            marker.m_list[j] = remap[marker.m_list[j]];
        }
    }
    for (int axis = 0; axis < 3; axis++) {
        hkBpAxis& a = m_axes[axis];
        hkBpEndPoint* ep = a.begin();
        for (int i = 0; i < a.getSize(); i++) {
            ep[i].m_nodeId = remap[ep[i].m_nodeId];
        }
    }
}

// Map name hk3AxisSweep::hkBpAxis::mergeBatch: merges the extra endpoints sorted behind the first count ones into the
// axis (dst holds a copy of the old ones) and writes each endpoint's new index to its node.
extern "C" const int lbl_805332B0[];

extern "C" void fn_8030A6DC(hk3AxisSweep::hkBpAxis* axis, hk3AxisSweep::hkBpNode* nodes, int count, int extra,
                            int tableIndex, hk3AxisSweep::hkBpEndPoint* dst) {
    int i;
    for (i = 0; i < count; ++i) {
        dst[i] = axis->begin()[i];
    }

    hk3AxisSweep::hkBpEndPoint* out = axis->begin() + 1;
    hk3AxisSweep::hkBpEndPoint* leftEnd = dst + count - 1;
    hk3AxisSweep::hkBpEndPoint* left = dst + 1;
    hk3AxisSweep::hkBpEndPoint* base = axis->begin();
    hk3AxisSweep::hkBpEndPoint* right = base + count;
    hk3AxisSweep::hkBpEndPoint* rightEnd = base + (count + extra);

    while (left->m_value < right->m_value) {
        ++left;
        ++out;
    }

    if (left < leftEnd && right < rightEnd) {
        do {
            if (left->m_value < right->m_value) {
                *out = *left++;
                *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->m_value & 1)] +
                         (int)&nodes[out->m_nodeId]) = out - axis->begin();
                ++out;
                if (left >= leftEnd) {
                    break;
                }
            } else {
                *out = *right++;
                *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->m_value & 1)] +
                         (int)&nodes[out->m_nodeId]) = out - axis->begin();
                ++out;
                if (right >= rightEnd) {
                    break;
                }
            }
        } while (1);
    }

    while (right < rightEnd) {
        *out = *right++;
        *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->m_value & 1)] +
                 (int)&nodes[out->m_nodeId]) = out - axis->begin();
        ++out;
    }

    while (left <= leftEnd) {
        *out = *left++;
        *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->m_value & 1)] +
                 (int)&nodes[out->m_nodeId]) = out - axis->begin();
        ++out;
    }
}

// Lower clamp of the cast keys (its own copy of four zeros in the image).
extern const hkReal lbl_80414350[4];

// Casts rays from one common point: the objects around the point come from its position on the three axes, then each
// ray steps through the endpoints in the order it crosses them.
// MATCH-ONLY: the raised inline limit (the stack buffers are expanded in full).
#pragma push
#pragma inline_max_size(3000)
void hk3AxisSweep::castRay(const hkCastRayInput& input, hkBroadPhaseCastCollector* collectorBase, int collectorStriding) const {
    u32 iFrom[4] __attribute__((aligned(16)));
    const hkBpEndPoint* start[3];
    const hkBpEndPoint* cur[3];
    u8* flags;
    hkVector4 invDir;
    hkVector4 offset;
    int step[4];
    hkVector4 to;
    hkVector4 dir;
    hkReal frac[4] __attribute__((aligned(16)));
    {
        hkVector4 from;
        union { hkReal r[4]; u32 u[4]; } fromBits __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } fromKeys __attribute__((aligned(16)));
    from.setAdd4(input.m_from, m_offsetLow);
    from.setMul4(from, m_scale);
    from.x = from.x < lbl_804888E0[0] ? from.x : lbl_804888E0[0];
    from.y = from.y < lbl_804888E0[1] ? from.y : lbl_804888E0[1];
    from.z = from.z < lbl_804888E0[2] ? from.z : lbl_804888E0[2];
    from.w = from.w < lbl_804888E0[3] ? from.w : lbl_804888E0[3];
    from.x = from.x > lbl_80414350[0] ? from.x : lbl_80414350[0];
    from.y = from.y > lbl_80414350[1] ? from.y : lbl_80414350[1];
    from.z = from.z > lbl_80414350[2] ? from.z : lbl_80414350[2];
    from.w = from.w > lbl_80414350[3] ? from.w : lbl_80414350[3];
    from.x += lbl_80414330[0];
    from.y += lbl_80414330[1];
    from.z += lbl_80414330[2];
    from.w += lbl_80414330[3];
    fromBits.r[0] = from.x;
    fromKeys.s[0] = fromBits.u[0] >> 7;
    fromBits.r[1] = from.y;
    fromKeys.s[1] = fromBits.u[1] >> 7;
    fromBits.r[2] = from.z;
    fromKeys.s[2] = fromBits.u[2] >> 7;
    fromBits.r[3] = from.w;
    fromKeys.s[3] = fromBits.u[3] >> 7;
        iFrom[0] = fromKeys.k[0];
        iFrom[1] = fromKeys.k[1];
        iFrom[2] = fromKeys.k[2];
        iFrom[3] = fromKeys.k[3];
    }
    {
        char* end;
        hkMonitorStream* mStream;
        char* limit;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerBeginListCommand* h = (hkMonitorStream::TimerBeginListCommand*)end;
            h->m_name = "Lthk3AxisSweep";
            h->m_firstSplitName = "Stmemory";
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkLocalBuffer<u8> bits(m_nodes.getSize() + 16);
    {
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits.m_data;
        for (int i = m_nodes.getSize() >> 4; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    HK_TIMER_SPLIT_LIST("bitfield");
    {
        const hkBpAxis* axes = input.m_aabbCacheInfo ? (const hkBpAxis*)input.m_aabbCacheInfo : m_axes;
        u8* flags = bits.m_data;
        int mask = 0x11;
        for (int i = 0; i < 3; i++) {
            const hkBpEndPoint* eps = axes[i].begin();
            int size = axes[i].getSize();
            const hkBpEndPoint* ep;
            if (iFrom[i] < eps[size >> 1].m_value) {
                ep = eps + 1;
                const hkBpEndPoint* end = eps + (size - 4);
                while (ep < end && ep[3].m_value <= iFrom[i]) {
                    flags[ep[0].m_nodeId] ^= mask;
                    flags[ep[1].m_nodeId] ^= mask;
                    flags[ep[2].m_nodeId] ^= mask;
                    flags[ep[3].m_nodeId] ^= mask;
                    ep += 4;
                }
                while (ep->m_value <= iFrom[i]) {
                    flags[ep->m_nodeId] ^= mask;
                    ep++;
                }
            } else {
                ep = eps + (size - 2);
                const hkBpEndPoint* end = eps + 4;
                while (ep >= end && ep[-3].m_value > iFrom[i]) {
                    flags[ep[0].m_nodeId] ^= mask;
                    flags[ep[-1].m_nodeId] ^= mask;
                    flags[ep[-2].m_nodeId] ^= mask;
                    flags[ep[-3].m_nodeId] ^= mask;
                    ep -= 4;
                }
                while (ep->m_value > iFrom[i]) {
                    flags[ep->m_nodeId] ^= mask;
                    ep--;
                }
                ep++;
            }
            start[i] = ep;
            mask <<= 1;
        }
    }
    HK_TIMER_SPLIT_LIST("StartOverlaps");
    hkLocalBuffer<hkReal> hitFraction(input.m_numCasts);
    for (int i = 0; i < input.m_numCasts; i++) {
        hitFraction[i] = 1.0f;
    }
    {
        const hkBpNode* node = m_nodes.begin();
        const u8* bit = bits.m_data;
        const u8* end = bit + (m_nodes.getSize() & ~3) + 4;
        while (bit < end) {
            const u32* words = (const u32*)bit;
            if (((words[0] + 0x01010101) & 0x08080808) == 0) {
                if (((words[1] + 0x01010101) & 0x08080808) == 0) {
                    if (((words[2] + 0x01010101) & 0x08080808) == 0) {
                        node += 12;
                        bit += 12;
                        continue;
                    }
                    node += 8;
                    bit += 8;
                    continue;
                }
                node += 4;
                bit += 4;
                continue;
            }
            if (bit[0] == 0x77 && !node->isMarker()) {
                hkBroadPhaseCastCollector* collector = collectorBase;
                for (int i = 0; i < input.m_numCasts; i++) {
                    hkReal fraction = collector->addBroadPhaseHandle(node->m_handle, i);
                    hitFraction[i] = hitFraction[i] < fraction ? hitFraction[i] : fraction;
                    collector = hkAddByteOffset(collector, collectorStriding);
                }
            }
            if (bit[1] == 0x77 && !node[1].isMarker()) {
                hkBroadPhaseCastCollector* collector = collectorBase;
                for (int i = 0; i < input.m_numCasts; i++) {
                    hkReal fraction = collector->addBroadPhaseHandle(node[1].m_handle, i);
                    hitFraction[i] = hitFraction[i] < fraction ? hitFraction[i] : fraction;
                    collector = hkAddByteOffset(collector, collectorStriding);
                }
            }
            if (bit[2] == 0x77 && !node[2].isMarker()) {
                hkBroadPhaseCastCollector* collector = collectorBase;
                for (int i = 0; i < input.m_numCasts; i++) {
                    hkReal fraction = collector->addBroadPhaseHandle(node[2].m_handle, i);
                    hitFraction[i] = hitFraction[i] < fraction ? hitFraction[i] : fraction;
                    collector = hkAddByteOffset(collector, collectorStriding);
                }
            }
            if (bit[3] == 0x77 && !node[3].isMarker()) {
                hkBroadPhaseCastCollector* collector = collectorBase;
                for (int i = 0; i < input.m_numCasts; i++) {
                    hkReal fraction = collector->addBroadPhaseHandle(node[3].m_handle, i);
                    hitFraction[i] = hitFraction[i] < fraction ? hitFraction[i] : fraction;
                    collector = hkAddByteOffset(collector, collectorStriding);
                }
            }
            node += 4;
            bit += 4;
        }
    }
    bits[0] = 0x88;
    HK_TIMER_SPLIT_LIST("Walk");
    int numNodes = m_nodes.getSize();
    hkBroadPhaseCastCollector* collector = collectorBase;
    for (int castIndex = 0; castIndex < input.m_numCasts; castIndex++) {
        cur[0] = start[0];
        cur[1] = start[1];
        cur[2] = start[2];
        hkReal hit = hitFraction[castIndex];
        to = *hkAddByteOffset(input.m_toBase, input.m_toStriding * castIndex);
        dir.setSub4(to, input.m_from);
        for (int i = 0; i < 3; i++) {
            hkReal absLength;
            hkReal length = m_scale(i) * dir(i);
            absLength = hkReal(fabs(length));
            hkReal fromKey = m_scale(i) * (input.m_from(i) + m_offsetLow(i));
            hkReal toKey = m_scale(i) * (to(i) + m_offsetLow(i));
            if (absLength < 1.1920929e-7f * fromKey || absLength < 1.1920929e-7f * toKey) {
                invDir(i) = 0.0f;
                offset(i) = -2.0f;
            } else {
                hkReal inverse = 1.0f / length;
                step[i] = sizeof(hkBpEndPoint);
                if (length < 0.0f) {
                    step[i] = -(int)sizeof(hkBpEndPoint);
                    cur[i]--;
                }
                invDir(i) = inverse;
                hkReal d = fromKey - unkAC;
                offset(i) = d * inverse;
            }
        }
        frac[0] = hkReal(cur[0]->m_value) * invDir.x - offset.x;
        frac[1] = hkReal(cur[1]->m_value) * invDir.y - offset.y;
        frac[2] = hkReal(cur[2]->m_value) * invDir.z - offset.z;
        flags = &bits[0];
        for (;;) {
            int axis;
            if (frac[0] < frac[1]) {
                if (frac[0] < frac[2]) {
                    axis = 0;
                } else {
                    axis = 2;
                }
            } else {
                if (frac[1] < frac[2]) {
                    axis = 1;
                } else {
                    axis = 2;
                }
            }
            if (frac[axis] > hit) {
                break;
            }
            u16 oldValue;
            u16 newValue;
            do {
                int id = cur[axis]->m_nodeId;
                flags[id] ^= 0x10 << axis;
                if (flags[id] >= 0x70) {
                    if (id == 0) {
                        frac[axis] = 2.0f;
                        goto nextAxis;
                    }
                    const hkBpNode& node = m_nodes[id];
                    if (!node.isMarker()) {
                        hkReal fraction = collector->addBroadPhaseHandle(node.m_handle, castIndex);
                        hit = hit < fraction ? hit : fraction;
                    }
                }
                oldValue = cur[axis]->m_value;
                const hkBpEndPoint* next = hkAddByteOffset(cur[axis], step[axis]);
                newValue = next->m_value;
                cur[axis] = next;
            } while (oldValue == newValue);
            frac[axis] = hkReal((u16)newValue) * invDir(axis) - offset(axis);
        nextAxis:;
        }
        if (castIndex < input.m_numCasts - 1) {
            u32* word = (u32*)bits.m_data;
            u32* end = (u32*)(bits.m_data + (numNodes & ~3) + 4);
            u32 mask = 0x0F0F0F0F;
            for (; word < end; word += 2) {
                u32 a = word[0];
                u32 b = word[1];
                a &= mask;
                b &= mask;
                a |= a << 4;
                b |= b << 4;
                word[0] = a;
                word[1] = b;
            }
        }
        collector = hkAddByteOffset(collector, collectorStriding);
    }
    HK_TIMER_END_LIST();
}

// Casts a box: the objects around its start are reported first, then the box's leading and trailing faces step through
// the endpoints. A leading face crossing the start of an object adds it, a trailing face crossing its end drops it.
// MATCH-ONLY: the raised inline limit, the references of the swap and the separate end pointer in the bit field loop.
void hk3AxisSweep::castAabb(const hkCastAabbInput& input, hkBroadPhaseCastCollector& collector) const {
    u32 iMin[4] __attribute__((aligned(16)));
    u32 iMax[4] __attribute__((aligned(16)));
    hkVector4 aabbMin;
    hkVector4 aabbMax;
    const hkBpEndPoint* minEnd[3];
    const hkBpEndPoint* maxEnd[3];
    hkVector4 invDir;
    hkVector4 minOffset;
    hkVector4 maxOffset;
    int step[3];
    int maxParity[3];
    int minParity[3];
    hkVector4 dir;
    hkReal minFrac[3];
    hkReal maxFrac[3];
    aabbMin.setSub4(input.m_from, input.m_halfExtents);
    aabbMax.setAdd4(input.m_from, input.m_halfExtents);
    {
        hkVector4 low;
        union { hkReal r[4]; u32 u[4]; } bits __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } keys __attribute__((aligned(16)));
        low.setAdd4(aabbMin, m_offsetLow);
        low.setMul4(low, m_scale);
        low.x = low.x < lbl_804888E0[0] ? low.x : lbl_804888E0[0];
        low.y = low.y < lbl_804888E0[1] ? low.y : lbl_804888E0[1];
        low.z = low.z < lbl_804888E0[2] ? low.z : lbl_804888E0[2];
        low.w = low.w < lbl_804888E0[3] ? low.w : lbl_804888E0[3];
        low.x = low.x > lbl_80414350[0] ? low.x : lbl_80414350[0];
        low.y = low.y > lbl_80414350[1] ? low.y : lbl_80414350[1];
        low.z = low.z > lbl_80414350[2] ? low.z : lbl_80414350[2];
        low.w = low.w > lbl_80414350[3] ? low.w : lbl_80414350[3];
        low.x += lbl_80414330[0];
        low.y += lbl_80414330[1];
        low.z += lbl_80414330[2];
        low.w += lbl_80414330[3];
        bits.r[0] = low.x;
        keys.s[0] = bits.u[0] >> 7;
        bits.r[1] = low.y;
        keys.s[1] = bits.u[1] >> 7;
        bits.r[2] = low.z;
        keys.s[2] = bits.u[2] >> 7;
        bits.r[3] = low.w;
        keys.s[3] = bits.u[3] >> 7;
        iMin[0] = keys.k[0];
        iMin[1] = keys.k[1];
        iMin[2] = keys.k[2];
        iMin[3] = keys.k[3];
    }
    {
        hkVector4 high;
        union { hkReal r[4]; u32 u[4]; } bits __attribute__((aligned(16)));
        union { u16 k[8]; s16 s[8]; } keys __attribute__((aligned(16)));
        high.setAdd4(aabbMax, m_offsetLow);
        high.setMul4(high, m_scale);
        high.x = high.x < lbl_804888E0[0] ? high.x : lbl_804888E0[0];
        high.y = high.y < lbl_804888E0[1] ? high.y : lbl_804888E0[1];
        high.z = high.z < lbl_804888E0[2] ? high.z : lbl_804888E0[2];
        high.w = high.w < lbl_804888E0[3] ? high.w : lbl_804888E0[3];
        high.x = high.x > lbl_80414350[0] ? high.x : lbl_80414350[0];
        high.y = high.y > lbl_80414350[1] ? high.y : lbl_80414350[1];
        high.z = high.z > lbl_80414350[2] ? high.z : lbl_80414350[2];
        high.w = high.w > lbl_80414350[3] ? high.w : lbl_80414350[3];
        high.x += lbl_80414330[0];
        high.y += lbl_80414330[1];
        high.z += lbl_80414330[2];
        high.w += lbl_80414330[3];
        bits.r[0] = high.x;
        keys.s[0] = bits.u[0] >> 7;
        bits.r[1] = high.y;
        keys.s[1] = bits.u[1] >> 7;
        bits.r[2] = high.z;
        keys.s[2] = bits.u[2] >> 7;
        bits.r[3] = high.w;
        keys.s[3] = bits.u[3] >> 7;
        iMax[0] = keys.k[0];
        iMax[1] = keys.k[1];
        iMax[2] = keys.k[2];
        iMax[3] = keys.k[3];
    }
    {
        char* end;
        hkMonitorStream* mStream;
        char* limit;
        mStream = &hkMonitorStream::getInstance();
        limit = mStream->unkC;
        end = mStream->unk4;
        if (hkBool(end < limit)) {
            hkMonitorStream::TimerBeginListCommand* h = (hkMonitorStream::TimerBeginListCommand*)end;
            h->m_name = "Lthk3AxisSweep";
            h->m_firstSplitName = "Stbitfield";
            h->m_time = hkMonitorStream_getTicks();
            mStream->unk4 = (char*)(h + 1);
        }
    }
    hkLocalBuffer<u8> bits(m_nodes.getSize() + 16);
    {
        hkVector4 zero;
        zero.setZero4();
        hkVector4* clear = (hkVector4*)bits.m_data;
        for (int i = m_nodes.getSize() >> 4; i >= 0; i--) {
            *clear++ = zero;
        }
    }
    {
        const hkBpAxis* axes = input.m_aabbCacheInfo ? (const hkBpAxis*)input.m_aabbCacheInfo : m_axes;
        u8* flags = bits.m_data;
        int mask = 1;
        for (int i = 0; i < 3; i++) {
            const hkBpEndPoint* eps = axes[i].begin();
            int size = axes[i].getSize();
            const hkBpEndPoint* ep;
            if (iMin[i] < eps[size >> 1].m_value) {
                ep = eps + 1;
                const hkBpEndPoint* end = eps + (size - 4);
                while (ep < end && ep[3].m_value <= iMin[i]) {
                    flags[ep[0].m_nodeId] ^= mask;
                    flags[ep[1].m_nodeId] ^= mask;
                    flags[ep[2].m_nodeId] ^= mask;
                    flags[ep[3].m_nodeId] ^= mask;
                    ep += 4;
                }
                while (ep->m_value <= iMin[i]) {
                    flags[ep->m_nodeId] ^= mask;
                    ep++;
                }
                minEnd[i] = ep;
                while (ep->m_value <= iMax[i]) {
                    flags[ep->m_nodeId] ^= mask & ((ep->m_value & 1) - 1);
                    ep++;
                }
                maxEnd[i] = ep;
            } else {
                ep = eps + (size - 2);
                const hkBpEndPoint* end = eps + 4;
                while (ep >= end && ep[-3].m_value > iMax[i]) {
                    flags[ep[0].m_nodeId] ^= mask;
                    flags[ep[-1].m_nodeId] ^= mask;
                    flags[ep[-2].m_nodeId] ^= mask;
                    flags[ep[-3].m_nodeId] ^= mask;
                    ep -= 4;
                }
                while (ep->m_value > iMax[i]) {
                    flags[ep->m_nodeId] ^= mask;
                    ep--;
                }
                const hkBpEndPoint* t = ep + 1;
                maxEnd[i] = t;
                while (ep->m_value > iMin[i]) {
                    flags[ep->m_nodeId] ^= mask & -(ep->m_value & 1);
                    ep--;
                }
                minEnd[i] = ep + 1;
            }
            mask <<= 1;
        }
    }
    HK_TIMER_SPLIT_LIST("StartOverlaps");
    hkReal hit = 1.0f;
    {
        const hkBpNode* node = m_nodes.begin();
        const u8* bit = bits.m_data;
        const u8* end = bit + (m_nodes.getSize() & ~3) + 4;
        while (bit < end) {
            if (((*(const u32*)bit + 0x01010101) & 0x08080808) != 0) {
                if (bit[0] == 7 && !node->isMarker()) {
                    hkReal fraction = collector.addBroadPhaseHandle(node->m_handle, 0);
                    hit = hit < fraction ? hit : fraction;
                }
                if (bit[1] == 7 && !node[1].isMarker()) {
                    hkReal fraction = collector.addBroadPhaseHandle(node[1].m_handle, 0);
                    hit = hit < fraction ? hit : fraction;
                }
                if (bit[2] == 7 && !node[2].isMarker()) {
                    hkReal fraction = collector.addBroadPhaseHandle(node[2].m_handle, 0);
                    hit = hit < fraction ? hit : fraction;
                }
                if (bit[3] == 7 && !node[3].isMarker()) {
                    hkReal fraction = collector.addBroadPhaseHandle(node[3].m_handle, 0);
                    hit = hit < fraction ? hit : fraction;
                }
            }
            node += 4;
            bit += 4;
        }
    }
    HK_TIMER_SPLIT_LIST("Walk");
    dir.setSub4(input.m_to, input.m_from);
    for (int i = 0; i < 3; i++) {
        hkReal absLength;
        hkReal length = m_scale(i) * dir(i);
        absLength = hkReal(fabs(length));
        if (length > 0.0f) {
            step[i] = sizeof(hkBpEndPoint);
            minParity[i] = 0;
            maxParity[i] = 1;
        } else {
            step[i] = -(int)sizeof(hkBpEndPoint);
            {
                const hkBpEndPoint* t = minEnd[i];
                minEnd[i] = maxEnd[i];
                maxEnd[i] = t;
            }
            {
                hkReal& b = aabbMax(i);
                hkReal& a = aabbMin(i);
                hkReal t = a;
                a = b;
                b = t;
            }
            {
                u32 t = iMin[i];
                iMin[i] = iMax[i];
                iMax[i] = t;
            }
            minEnd[i]--;
            maxEnd[i]--;
            minParity[i] = 1;
            maxParity[i] = 0;
        }
        hkReal fromKey = m_scale(i) * (aabbMin(i) + m_offsetLow(i));
        hkReal toKey = m_scale(i) * (input.m_to(i) + m_offsetLow(i));
        if (absLength < 1.1920929e-7f * fromKey || absLength < 1.1920929e-7f * toKey) {
            invDir(i) = 0.0f;
            minOffset(i) = -2.0f;
            maxOffset(i) = -2.0f;
        } else {
            hkReal inverse = 1.0f / length;
            hkReal maxKey = m_scale(i) * (aabbMax(i) + m_offsetLow(i));
            invDir(i) = inverse;
            hkReal d = fromKey - unkAC;
            minOffset(i) = d * inverse;
            hkReal e = maxKey - unkAC;
            maxOffset(i) = e * inverse;
        }
    }
    minFrac[0] = hkReal(minEnd[0]->m_value) * invDir.x - minOffset.x;
    minFrac[1] = hkReal(minEnd[1]->m_value) * invDir.y - minOffset.y;
    minFrac[2] = hkReal(minEnd[2]->m_value) * invDir.z - minOffset.z;
    maxFrac[0] = hkReal(maxEnd[0]->m_value) * invDir.x - maxOffset.x;
    maxFrac[1] = hkReal(maxEnd[1]->m_value) * invDir.y - maxOffset.y;
    maxFrac[2] = hkReal(maxEnd[2]->m_value) * invDir.z - maxOffset.z;
    u8* flags = &bits[0];
    flags[0] = 8;
    int minAxis;
    int maxAxis;
    if (minFrac[0] < minFrac[1]) {
        if (minFrac[0] < minFrac[2]) {
            minAxis = 0;
        } else {
            minAxis = 2;
        }
    } else {
        if (minFrac[1] < minFrac[2]) {
            minAxis = 1;
        } else {
            minAxis = 2;
        }
    }
    if (maxFrac[0] < maxFrac[1]) {
        if (maxFrac[0] < maxFrac[2]) {
            maxAxis = 0;
        } else {
            maxAxis = 2;
        }
    } else {
        if (maxFrac[1] < maxFrac[2]) {
            maxAxis = 1;
        } else {
            maxAxis = 2;
        }
    }
    for (;;) {
        if (maxFrac[maxAxis] < minFrac[minAxis]) {
            if (maxFrac[maxAxis] > hit) {
                break;
            }
            u16 oldValue;
            u16 newValue;
            do {
                int id = maxEnd[maxAxis]->m_nodeId;
                int flip = (maxParity[maxAxis] ^ (maxEnd[maxAxis]->m_value & 1)) << maxAxis;
                flags[id] ^= flip;
                if (flags[id] >= 7 && flip != 0) {
                    if (id == 0) {
                        maxFrac[maxAxis] = 2.0f;
                        if (maxFrac[0] < maxFrac[1]) {
                            if (maxFrac[0] < maxFrac[2]) {
                                maxAxis = 0;
                            } else {
                                maxAxis = 2;
                            }
                        } else {
                            if (maxFrac[1] < maxFrac[2]) {
                                maxAxis = 1;
                            } else {
                                maxAxis = 2;
                            }
                        }
                        goto nextAxis;
                    }
                    const hkBpNode& node = m_nodes[id];
                    if (!node.isMarker()) {
                        hkReal fraction = collector.addBroadPhaseHandle(node.m_handle, 0);
                        hit = hit < fraction ? hit : fraction;
                    }
                }
                oldValue = maxEnd[maxAxis]->m_value;
                const hkBpEndPoint* next = hkAddByteOffset(maxEnd[maxAxis], step[maxAxis]);
                newValue = next->m_value;
                maxEnd[maxAxis] = next;
            } while (oldValue == newValue);
            maxFrac[maxAxis] = hkReal(newValue) * invDir(maxAxis) - maxOffset(maxAxis);
            if (maxFrac[0] < maxFrac[1]) {
                if (maxFrac[0] < maxFrac[2]) {
                    maxAxis = 0;
                } else {
                    maxAxis = 2;
                }
            } else {
                if (maxFrac[1] < maxFrac[2]) {
                    maxAxis = 1;
                } else {
                    maxAxis = 2;
                }
            }
        } else {
            if (minFrac[minAxis] > hit) {
                break;
            }
            u16 oldValue;
            u16 newValue;
            do {
                int id = minEnd[minAxis]->m_nodeId;
                flags[id] ^= (minParity[minAxis] ^ (minEnd[minAxis]->m_value & 1)) << minAxis;
                if (flags[id] > 8) {
                    minFrac[minAxis] = 2.0f;
                    if (minFrac[0] < minFrac[1]) {
                        if (minFrac[0] < minFrac[2]) {
                            minAxis = 0;
                        } else {
                            minAxis = 2;
                        }
                    } else {
                        if (minFrac[1] < minFrac[2]) {
                            minAxis = 1;
                        } else {
                            minAxis = 2;
                        }
                    }
                    goto nextAxis;
                }
                oldValue = minEnd[minAxis]->m_value;
                const hkBpEndPoint* next = hkAddByteOffset(minEnd[minAxis], step[minAxis]);
                newValue = next->m_value;
                minEnd[minAxis] = next;
            } while (oldValue == newValue);
            minFrac[minAxis] = hkReal(newValue) * invDir(minAxis) - minOffset(minAxis);
            if (minFrac[0] < minFrac[1]) {
                if (minFrac[0] < minFrac[2]) {
                    minAxis = 0;
                } else {
                    minAxis = 2;
                }
            } else {
                if (minFrac[1] < minFrac[2]) {
                    minAxis = 1;
                } else {
                    minAxis = 2;
                }
            }
        }
    nextAxis:;
    }
    HK_TIMER_END_LIST();
}
#pragma pop

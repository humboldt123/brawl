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

// BYTES: this unit assigns nodes member by member (see hkBpNode::operator=).
#define HK3AXISSWEEP_NODE_ASSIGN
#include <havok/hk3AxisSweep.h>
#include <havok/hkLocalArray.h>
#include <havok/hkUnionFind.h>
#include <havok/hkCollidable.h>
#include <havok/hkMath.h>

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

// Index of the first entry equal to value, or -1.
static int findCheckMarkerEntry(const hkArray<u16>& list, u16 value) {
    for (int i = 0; i < list.m_size; i++) {
        if (((u16*)list.m_data)[i] == value) {
            return i;
        }
    }
    return -1;
}

void hk3AxisSweep::beginOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    if (((u32)b->m_handle & 1) == 0) {
        beginOverlap(a, b, pairs);
    } else {
        hkBpCheckMarker* marker = (hkBpCheckMarker*)((u8*)markers + ((u32)b->m_handle & ~1));
        marker->m_list.pushBack((u16)value);
    }
}

void hk3AxisSweep::endOverlapCheckMarker(hkBpCheckMarker* markers, hkBpNode* a, u32 value, hkBpNode* b, hkArray<hkBroadPhaseHandlePair>& pairs) {
    if (((u32)b->m_handle & 1) == 0) {
        endOverlap(a, b, pairs);
    } else {
        hkBpCheckMarker* marker = (hkBpCheckMarker*)((u8*)markers + ((u32)b->m_handle & ~1));
        int index = findCheckMarkerEntry(marker->m_list, (u16)value);
        marker->m_list.removeAt(index);
    }
}

hk3AxisSweep::hkBpAxis::hkBpAxis() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// The node array's destructor, out of line here in the original. HYPOTHESIS: the missing constructor's cleanup
// emits it; the explicit instantiation stands in until that constructor is written.
template hkArray<hk3AxisSweep::hkBpNode>::~hkArray();

// The axes and the node array are destroyed as members after the body.
hk3AxisSweep::~hk3AxisSweep() {
    for (int i = 0; i < m_numMarkers; i++) {
        m_markers[i].~hkBpCheckMarker();
    }
    hkMemory::getInstance().deallocate(m_markers);
}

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
    float invX = 1.0f / m_scale[0];
    float invY = 1.0f / m_scale[1];
    float invZ = 1.0f / m_scale[2];
    // TODO: clean up: m_offset and unk4C are one hkVector4 (unk4C is its w).
    const hkVector4& offset = *(const hkVector4*)m_offset;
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
    u16 yMin = inserted.m_index[0] - 1;
    u16 zMin = inserted.m_index[1] - 1;
    u16 xMin = inserted.m_index[4] - 1;
    u16 xMax = inserted.m_index[5] - 2;
    u16 yMax = inserted.m_index[2] - 2;
    u16 zMax = inserted.m_index[3] - 2;
    lo.m_index[4] = xMin; lo.m_index[5] = xMin;
    lo.m_index[0] = yMin; lo.m_index[2] = yMin;
    lo.m_index[1] = zMin; lo.m_index[3] = zMin;
    hi.m_index[4] = xMax; hi.m_index[5] = xMax;
    hi.m_index[0] = yMax; hi.m_index[2] = yMax;
    hi.m_index[1] = zMax; hi.m_index[3] = zMax;
    hkBpNode* end = nodes + count;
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
    u16 xMin = removed.m_index[4];
    u16 yMin = removed.m_index[0];
    u16 zMin = removed.m_index[1];
    u16 xMax = removed.m_index[5];
    u16 yMax = removed.m_index[2];
    u16 zMax = removed.m_index[3];
    hkBpNode* end = nodes + count;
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
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    int minIndex = node.m_index[4];
    int maxIndex = node.m_index[5];
    // The native implementation clears whole 128-bit vectors, including padding.
    hkVector4 zero;
    zero.setZero4();
    hkVector4* clear = (hkVector4*)bits;
    int vectors = (count >> 7) + 1;
    for (int i = 0; i < vectors; ++i) {
        clear[i] = zero;
    }
    const hkBpEndPoint* cursor = m_axes[0].begin() + 1;
    if (m_numMarkers != 0 && (minKey >>= 16 - m_markerBits) > 0) {
        const hkBpCheckMarker& marker = m_markers[minKey - 1];
        int markerId = marker.m_nodeId;
        bits[markerId >> 5] ^= 1u << (markerId & 31);
        const u16* entry = marker.m_list.begin();
        for (int i = marker.m_list.m_size - 1; i >= 0; --i, ++entry) {
            int otherId = *entry;
            if (otherId != id) bits[otherId >> 5] ^= 1u << (otherId & 31);
        }
        const hkBpNode& markerNode = m_nodes.begin()[marker.m_nodeId];
        cursor = m_axes[0].begin() + (markerNode.m_index[4] + 1);
        const hkBpEndPoint* end = m_axes[0].begin() + markerNode.m_index[5];
        for (; cursor < end; ++cursor) {
            if ((cursor->m_value & 1) == 0) {
                int otherId = cursor->m_nodeId;
                bits[otherId >> 5] &= ~(1u << (otherId & 31));
            }
        }
        cursor = m_axes[0].begin() + (markerNode.m_index[4] + 1);
    }
    const hkBpEndPoint* min = m_axes[0].begin() + minIndex;
    for (; cursor < min; ++cursor) {
        int otherId = cursor->m_nodeId;
        bits[otherId >> 5] ^= 1u << (otherId & 31);
    }
    ++cursor;
    const hkBpEndPoint* max = m_axes[0].begin() + maxIndex;
    for (; cursor < max; ++cursor) {
        if ((cursor->m_value & 1) == 0) {
            int otherId = cursor->m_nodeId;
            bits[otherId >> 5] ^= 1u << (otherId & 31);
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

// removeBatch (defined below).
extern "C" void fn_8030AC0C(hk3AxisSweep::hkBpAxis* axis, hk3AxisSweep::hkBpNode* nodes, int axisIndex, int** remap);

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
        intShift[i] = hkMath::hkFloatToInt(value * sweep->m_scale[i]) & ~1;
        shift(i) = hkReal(intShift[i]) / sweep->m_scale[i];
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
    hkVector4& offsetLow = *(hkVector4*)sweep->m_offset;
    hkVector4& offsetHigh = *(hkVector4*)sweep->unk50;
    offsetLow.add4(effectiveShift);
    hkVector4 step;
    step.set(1.0f / sweep->m_scale[0], 1.0f / sweep->m_scale[1], 1.0f / sweep->m_scale[2], 0.0f);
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
extern "C" void fn_8030FBA0(hk3AxisSweep* sweep, const hkArray<const hk3AxisSweep::hkBpNode*>& nodes, void* aabbCacheOut) {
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

// TODO: clean up, give variables real names
namespace jj_8030A6DC {
struct Pair {
    u16 key;
    u16 value;
};

extern "C" const int lbl_805332B0[];

extern "C" void fn_8030A6DC(
    Pair **arg0, char *arg1, int count, int extra, int tableIndex, Pair *dst)
{
    int i;
    for (i = 0; i < count; ++i) {
        dst[i] = (*arg0)[i];
    }

    Pair *out = *arg0 + 1;
    Pair *leftEnd = dst + count - 1;
    Pair *left = dst + 1;
    Pair *base = *arg0;
    Pair *right = base + count;
    Pair *rightEnd = base + (count + extra);

    while (left->key < right->key) {
        ++left;
        ++out;
    }

    if (left < leftEnd && right < rightEnd) {
        do {
            if (left->key < right->key) {
                *out = *left++;
                *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->key & 1)] +
                         (int)(arg1 + out->value * 16)) = out - *arg0;
                ++out;
                if (left >= leftEnd) {
                    break;
                }
            } else {
                *out = *right++;
                *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->key & 1)] +
                         (int)(arg1 + out->value * 16)) = out - *arg0;
                ++out;
                if (right >= rightEnd) {
                    break;
                }
            }
        } while (1);
    }

    while (right < rightEnd) {
        *out = *right++;
        *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->key & 1)] +
                 (int)(arg1 + out->value * 16)) = out - *arg0;
        ++out;
    }

    while (left <= leftEnd) {
        *out = *left++;
        *(u16 *)(lbl_805332B0[tableIndex * 2 + (out->key & 1)] +
                 (int)(arg1 + out->value * 16)) = out - *arg0;
        ++out;
    }
}
}


// Havok translation unit hkBoxBoxCollisionDetection.o (main.dol 0x80302C78-0x8030880C).
// Partly decompiled. Functions in address order:
//   0x80302C78   908  checkCompleteness
//   0x80303004     8  getNumPoints
//   0x8030300C    12  setComplete
//   0x80303018  1768  addAdditionalEdgeHelper
//   0x80303700     4  __ct
//   0x80303704  1560  addPoint
//   0x80303D1C    12  getColumn
//   0x80303D28   592  tryToAddPointOnEdge
//   0x80303F78    12  __ct
//   0x80303F84  2704  checkIntersection
//   0x80304A14    96  compareLessThan4
//   0x80304A74   108  _setRotatedInverseDir
//   0x80304AE0   228  setvdProj
//   0x80304BC4    68  setAdd4
//   0x80304C08   260  rsqrtAll3
//   0x80304D0C    68  setMul4
//   0x80304D50    56  cmpAllGT3
//   0x80304D88   100  selectIfGT3
//   0x80304DEC  3176  findClosestPoint
//   0x80305A54    20  setAll3
//   0x80305A68   108  calcFaceFeatureBitSetFromAxisMap
//   0x80305AD4    12  __ct
//   0x80305AE0  1136  isValidEdgeEdge
//   0x80305F50  1108  calculateClosestPoint
//   0x803063A4   128  initWorkVariables
//   0x80306424   568  calcManifold
//   0x8030665C  1860  refreshManifold
//   0x80306DA0   336  queryManifoldNormalConsistency
//   0x80306EF0    12  isComplete
//   0x80306EFC   176  calcManifoldNormal
//   0x80306FAC   652  checkManifoldNormalConsistency
//   0x80307238    40  getNumContactPoints
//   0x80307260   936  findAdditionalManifoldPoints
//   0x80307608    76  getMaxPlaneMask3
//   0x80307654  2248  tryToAddPointFaceA
//   0x80307F1C  2256  tryToAddPointFaceB
//   0x803087EC    12  getAttemptToFindAllEdges
//   0x803087F8    20  mod3

#include <havok/hkBoxBoxCollisionDetection.h>
#include <havok/hkBoxBoxAgent.h>
#include <havok/hkBoxBoxUtils.h>
#include <havok/hkGskEdgeNormal.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkMath.h>
#include <havok/hkVector4Util.h>
#include <havok/hkVector4ByIndex.h>
#include <havok/hkVector4PerpendicularVector.h>
#include <types.h>

const int hkBoxBoxUtils::s_mod3Table[] = {0, 1, 2, 0, 1, 2, 0, 1, 2};

void hkBoxBoxUtils::cmpAllGT3(const hkVector4& a, const hkReal& b, int& out) {
    out = (a.x > b || a.y > b || a.z > b) ? 1 : 0;
}

inline void hkBoxBoxUtils::selectIfGT3(hkVector4& dst, const hkReal& value, const hkVector4& cond, const hkReal& threshold) {
    dst.x = (cond.x > threshold) ? value : dst.x;
    dst.y = (cond.y > threshold) ? value : dst.y;
    dst.z = (cond.z > threshold) ? value : dst.z;
}

// The 12 box edges keep a 2-bit count each in an int (edge e at bits 2e, 2e+1); a count stops at 2.
static inline void addEdge(int& edgeMask, int edge) {
    int bit = 1 << (edge * 2);
    if (!((bit << 1) & edgeMask)) {
        edgeMask += bit;
    }
}

// Axis of the face plane bit (0x80, 0x40, 0x20) of getMaxPlaneMask3, given shifted down by four.
static inline int getAxisFromPlaneMask(int planeMask) {
    if (planeMask & 8) {
        return 0;
    }
    return (planeMask & 4) ? 1 : 2;
}

// The edges of a box vertex (bits 0x80/0x40/0x20 of the feature id give the signs) that do not lie in the face
// orthogonal to axis.
static inline void addVertexEdges(int& edgeMask, int featureId, int axis) {
    featureId >>= 4;
    int x = !(featureId & 8);
    int y = !(featureId & 4);
    int z = !(featureId & 2);
    if (axis != 0) {
        addEdge(edgeMask, y + z * 2);
    }
    if (axis != 1) {
        addEdge(edgeMask, x + z * 2 + 4);
    }
    if (axis != 2) {
        addEdge(edgeMask, x + y * 2 + 8);
    }
}

// The edge feature id: direction in the low nibble, the signs of the other two axes in 0x80/0x40/0x20.
static inline void addEdgeFeature(int& edgeMask, int featureId) {
    int dir = featureId & 0xf;
    featureId >>= 4;
    int x = !(featureId & 8);
    int y = !(featureId & 4);
    int z = !(featureId & 2);
    if (dir == 0) {
        addEdge(edgeMask, y + z * 2);
    } else if (dir == 1) {
        addEdge(edgeMask, x + z * 2 + 4);
    } else {
        addEdge(edgeMask, x + y * 2 + 8);
    }
}

void hkBoxBoxCollisionDetection::checkCompleteness(hkBoxBoxManifold& manifold, int planeMaskA, int planeMaskB) {
    int numPoints = manifold.getNumPoints();
    if (numPoints < 3) {
        return;
    }
    if (manifold.unk20 >= 4) {
        manifold.m_complete = true;
        return;
    }
    planeMaskA >>= 4;
    int axisA = getAxisFromPlaneMask(planeMaskA);
    planeMaskB >>= 4;
    int axisB = getAxisFromPlaneMask(planeMaskB);
    int edgesA = 0;
    int edgesB = 0;
    for (int i = 0; i < numPoints; i++) {
        const hkBoxBoxManifold::Point& point = manifold.m_points[i];
        if (point.unk0 <= 2) {
            addVertexEdges(edgesB, point.unk1, axisB);
        } else if (point.unk0 <= 6) {
            addVertexEdges(edgesA, point.unk1, axisA);
        } else {
            addEdgeFeature(edgesA, point.unk0);
            addEdgeFeature(edgesB, point.unk1);
        }
    }
    int open = (edgesA & 0x555555) > 0 || (edgesB & 0x555555) > 0;
    manifold.m_complete = open == 0;
}

int hkBoxBoxManifold::getNumPoints() const {
    return m_numPoints;
}

void hkBoxBoxManifold::setComplete(const hkBool& complete) {
    m_complete = complete;
}

hkBool hkBoxBoxManifold::isComplete() const {
    return m_complete;
}

// True when the manifold already holds a point with the same two features (searched from the last point).
static inline hkBool hasFeaturePair(const hkBoxBoxManifold& manifold, const hkFeatureContactPoint& fcp) {
    for (int i = manifold.m_numPoints - 1; i >= 0; i--) {
        if (manifold.m_points[i].unk0 == fcp.m_featureIdA && manifold.m_points[i].unk1 == fcp.m_featureIdB) {
            return true;
        }
    }
    return false;
}

// _setTransformedPos with the vector's lanes read x, y, z (the inline reads z, y, x).
// TODO: clean up (only the lane read order differs from hkVector4::_setTransformedPos; it picks the image's float
// registers in addPoint).
static inline void hkBoxBox_transformPos(hkVector4& out, const hkTransform& t, const hkVector4& v) {
    const hkRotation& r = t.m_rotation;
    hkReal vx = v.x;
    hkReal vy = v.y;
    hkReal vz = v.z;
    out.x = t.m_translation.x + (vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x);
    out.y = t.m_translation.y + (vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y);
    out.z = t.m_translation.z + (vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z);
    out.w = 0.0f;
}

static inline hkBool isManifoldFull(const hkBoxBoxManifold& manifold) {
    return (unsigned)manifold.getNumPoints() >= 8u;
}

// BYTES: inlined into addPoint: the distance is then coloured before the normal's scale in tryToAddPointFaceA/B.
inline void hkContactPoint::setDistance(hkReal distance) {
    m_normal.w = distance;
}

// Adds the closest-feature point to the manifold and hands it to the contact manager. Returns 1 when the point is
// not added (too close to a vertex point already in the manifold, the manifold is full or the normal flips).
inline int hkBoxBoxCollisionDetection::addPoint(hkBoxBoxManifold& manifold, const hkFeaturePointCache& cache,
                                         hkFeatureContactPoint& fcp) {
    if (fcp.m_featureIdA <= 6) {
        hkVector4 pos;
        hkVector4 diff;
        if (fcp.m_featureIdA <= 2) {
            hkBoxBox_transformPos(pos, m_wTb, cache.unk10);
        } else {
            hkBoxBox_transformPos(pos, m_wTa, cache.unk0);
        }
        for (int i = 0; i < manifold.m_numPoints; i++) {
            if (manifold.m_points[i].unk0 <= 6) {
                diff.setSub4(pos, m_result->m_contactPoints[i].m_contact.m_position);
                if (diff.lengthSquared3() <= m_boundaryTolerance * m_boundaryTolerance + 1.1920929e-7f) {
                    return 1;
                }
            }
        }
    }
    if (isManifoldFull(manifold)) {
        return 1;
    }
    int index = manifold.addPoint((int)&m_bodyA, (int)&m_bodyB, (hkBoxBoxManifold::Point*)&fcp);
    if (index >= 0) {
        hkProcessCdPoint* cp = m_result->m_firstFreeContactPoint;
        if (cache.m_featureIndex <= 2) {
            int axis = fcp.m_featureIdA;
            cp->m_contactPointId = fcp.m_contactPointId;
            hkBoxBox_transformPos(cp->m_contact.m_position, m_wTb, cache.unk10);
            cp->m_contact.m_normal.setMul4(-cache.m_normalScale, m_wTa.getColumn(axis));
            cp->m_contact.setDistance(cache.m_distance);
        } else if (cache.m_featureIndex <= 6) {
            int axis = fcp.m_featureIdA - 4;
            cp->m_contactPointId = fcp.m_contactPointId;
            hkBoxBox_transformPos(cp->m_contact.m_position, m_wTa, cache.unk0);
            cp->m_contact.m_normal.setMul4(-cache.m_normalScale, m_wTb.getColumn(axis));
            cp->m_contact.setDistance(cache.m_distance);
        } else {
            cp->m_contactPointId = fcp.m_contactPointId;
            hkBoxBox_transformPos(cp->m_contact.m_position, m_wTa, cache.unk0);
            cp->m_contact.m_normal._setRotatedDir(m_wTa.getRotation(), cache.m_normal);
            cp->m_contact.setDistance(cache.m_distance);
        }
        if (manifold.getNumPoints() > 1) {
            if (m_result->m_firstFreeContactPoint[-1].m_contact.m_normal.dot3(cp->m_contact.m_normal) <= 0.0f) {
                manifold.removePoint(index);
                return 1;
            }
        }
        hkBoxBoxManifold::Point& entry = manifold.m_points[index];
        entry.unk2 = m_contactMgr->addContactPoint(m_bodyA, m_bodyB, *m_env, *m_result, 0, cp->m_contact);
        if (manifold.m_points[index].unk2 == 0xffff) {
            manifold.removePoint(index);
        } else {
            m_result->m_firstFreeContactPoint++;
            fcp.m_contactPointId = manifold.m_points[index].unk2;
            cp->m_contactPointId = manifold.m_points[index].unk2;
            if (fcp.m_featureIdA <= 6) {
                manifold.unk20++;
            }
        }
    }
    return 0;
}

// Adds the edge-edge point of fcp's two edges when the edges really cross and the point is not much closer than
// minDist (the closest distance of the manifold).
void hkBoxBoxCollisionDetection::addAdditionalEdgeHelper(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp,
                                                         hkReal minDist) {
    if (hasFeaturePair(manifold, fcp)) {
        return;
    }
    hkFeaturePointCache cache;
    cache.m_featureIndex = fcp.m_featureIdA;
    cache.m_featureIndexB = fcp.m_featureIdB;
    if (isValidEdgeEdge(cache)) {
        if (cache.m_distance >= 0.999f * minDist) {
            addPoint(manifold, cache, fcp);
        }
    }
}

void hkBoxBoxCollisionDetection::tryToAddPointOnEdge(hkBoxBoxManifold& manifold, int edgeA, int edgeB, int nextA,
                                                     int nextB, const hkVector4& normalA, const hkVector4& normalB,
                                                     hkSimdReal minDist) {
    hkFeatureContactPoint fcp;
    hkVector4 dirB;
    hkVector4 dirA;
    dirA = normalA;
    dirB = normalB;
    dirA(edgeA) = 1.0f;
    dirB(edgeB) = 1.0f;
    int maskA = dirA.compareLessThanZero4() & 0xe;
    int maskB = dirB.compareLessThanZero4() & 0xe;
    fcp.m_featureIdA = edgeA | 0x10 | (maskA << 4);
    fcp.m_featureIdB = edgeB + ((maskB ^ 0xe) << 4);
    addAdditionalEdgeHelper(manifold, fcp, minDist);
    int bitA = 1 << (4 + (nextA == 0 ? 3 : (nextA == 1 ? 2 : 1)));
    int bitB = 1 << (4 + (nextB == 0 ? 3 : (nextB == 1 ? 2 : 1)));
    fcp.m_featureIdA ^= bitA;
    addAdditionalEdgeHelper(manifold, fcp, minDist);
    fcp.m_featureIdB ^= bitB;
    addAdditionalEdgeHelper(manifold, fcp, minDist);
    fcp.m_featureIdA ^= bitA;
    addAdditionalEdgeHelper(manifold, fcp, minDist);
}

void hkBoxBoxCollisionDetection::setvdProj(const hkRotation& bRa, int i, int j, hkVector4& out) {
    hkVector4 a;
    a.setMul4(m_dinA(j), bRa.getColumn(i));
    hkVector4 b;
    b.setMul4(m_dinA(i), bRa.getColumn(j));
    out.setSub4(a, b);
    out.setAbs4(out);
}

// Limits of the edge-edge separation tests (all three call sites share the two constants).
static const hkReal s_edgeSeparationLimit = -1e17f;
static const hkReal s_edgeInvLengthLimit = 999.99994f;

// Box vertex signs indexed by the 0x80/0x40/0x20 bits of a feature id (bit set: negative lane).
static const hkReal s_vertexSigns[8][4] __attribute__((aligned(16))) = {
    {1.0f, 1.0f, 1.0f, 0.0f},   {1.0f, 1.0f, -1.0f, 0.0f},   {1.0f, -1.0f, 1.0f, 0.0f},   {1.0f, -1.0f, -1.0f, 0.0f},
    {-1.0f, 1.0f, 1.0f, 0.0f},  {-1.0f, 1.0f, -1.0f, 0.0f},  {-1.0f, -1.0f, 1.0f, 0.0f},  {-1.0f, -1.0f, -1.0f, 0.0f},
};

static inline const hkVector4& getVertexSigns(int featureId) {
    return *(const hkVector4*)s_vertexSigns[(featureId >> 5) & 7];
}

hkBool hkBoxBoxCollisionDetection::isValidEdgeEdge(hkFeaturePointCache& cache) {
    hkVector4 vertexA;
    hkVector4 edgeB;
    hkVector4 diff;
    hkVector4 vertexB;
    hkVector4 normal;
    hkVector4 halfEdgeA;

    // An edge id packs its direction in bits 0..3 and its start vertex in bits 5..7.
    // HYPOTHESIS: the vertex's sign row is taken as a byte offset into the table, (id >> 1) & 0x70, where the point/face
    // tests index it. Only A's signs are named, because only they are used again below. m_aTb.m_rotation is bound once:
    // both the edge direction and the instruction order of the target need it loaded before the first product.
    const int dirA = cache.m_featureIndex & 0xf;
    const hkVector4& signsA = *(const hkVector4*)hkAddByteOffsetConst(s_vertexSigns, (cache.m_featureIndex >> 1) & 0x70);
    const int dirB = cache.m_featureIndexB & 0xf;
    const hkRotation& bRa = m_aTb.m_rotation;

    hkSetMul4ByIndex(vertexA, signsA, m_radiusA);
    hkSetMul4ByIndex(vertexB, *(const hkVector4*)hkAddByteOffsetConst(s_vertexSigns, (cache.m_featureIndexB >> 1) & 0x70), m_radiusB);
    edgeB.setMul4(2.0f * m_radiusB(dirB), bRa.getColumn(dirB));
    hkSetTransformedPosByIndex(vertexB, m_aTb, vertexB);
    diff.setSub4(vertexB, vertexA);

    hkReal lenA = -2.0f * m_radiusA(dirA);
    hkReal dotAB = lenA * edgeB(dirA);
    hkReal lenSqA = lenA * lenA;
    hkReal lenSqB = 4.0f * (m_radiusB(dirB) * m_radiusB(dirB));
    hkReal dotDB = edgeB.dot3(diff);
    hkReal dotDA = lenA * diff(dirA);
    // The determinant itself is not used again; the numerator below becomes the parameter s in place.
    hkReal absDet = (hkMath::fabs)(lenSqA * lenSqB - dotAB * dotAB);
    hkReal s = dotDA * lenSqB - dotDB * dotAB;
    if (s <= 1.1920929e-7f * absDet || s >= 0.9999999f * absDet) {
        return false;
    }
    s /= absDet;
    hkReal tNum = s * dotAB - dotDB;
    if (tNum <= 1.1920929e-7f * lenSqB || tNum >= 0.9999999f * lenSqB) {
        return false;
    }

    vertexA(dirA) += lenA * s;

    halfEdgeA.setZero4();
    halfEdgeA(dirA) = 0.5f * lenA;

    normal.setCross(halfEdgeA, edgeB);
    hkSimdReal len = hkVector4_sqrtEstimate(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    normal.mul4(1.0f / len);
    if (len < m_minEdgeNormalLength) {
        return false;
    }
    if (normal.dot3(signsA) < 0.0f) {
        normal.setNeg4(normal);
    }
    hkReal dist = normal.dot3(diff);
    if (dist > m_boundaryTolerance) {
        return false;
    }
    cache.unk0 = vertexA;
    cache.m_normal.setNeg4(normal);
    cache.m_distance = dist;
    return true;
}

hkBool hkBoxBoxCollisionDetection::calculateClosestPoint(hkContactPoint& contact) {
    hkBool found = false;
    hkBoxBoxManifold manifold;
    hkFeatureContactPoint fcp;
    initWorkVariables();
    if (!checkIntersection(m_tolerance4)) {
        hkFeaturePointCache cache;
        if (findClosestPoint(manifold, fcp, cache) == 2) {
            found = true;
            hkProcessCdPoint point;
            if (cache.m_featureIndex <= 2) {
                point.m_contactPointId = fcp.m_contactPointId;
                const hkTransform& wTa = m_wTa;
                point.m_contact.m_position._setTransformedPos(m_wTb, cache.unk10);
                hkReal dist = cache.m_distance;
                point.m_contact.m_normal.setMul4(-cache.m_normalScale, wTa.getColumn(fcp.m_featureIdA));
                point.m_contact.m_normal.w = dist;
            } else if (cache.m_featureIndex <= 6) {
                point.m_contactPointId = fcp.m_contactPointId;
                point.m_contact.m_position._setTransformedPos(m_wTa, cache.unk0);
                hkReal dist = cache.m_distance;
                point.m_contact.m_normal.setMul4(-cache.m_normalScale, m_wTb.getColumn(fcp.m_featureIdA - 4));
                point.m_contact.m_normal.w = dist;
            } else {
                point.m_contactPointId = fcp.m_contactPointId;
                point.m_contact.m_position._setTransformedPos(m_wTa, cache.unk0);
                // Read through a pointer reference so that m_wTa is loaded a second time, as the target does.
                const hkTransform* const& wTa = &m_wTa;
                point.m_contact.m_normal._setRotatedDir(wTa->getRotation(), cache.m_normal);
                point.m_contact.m_normal.w = cache.m_distance;
            }
            if (fcp.m_featureIdA > 2) {
                const hkVector4& normal = point.m_contact.m_normal;
                hkReal dist = normal.w;
                point.m_contact.m_position.addMul4(-dist, normal);
            }
            const hkVector4& normal = point.m_contact.m_normal;
            contact.m_normal = normal;
            contact.m_position = point.m_contact.m_position;
            contact.m_normal.w = normal.w;
        }
    }
    return found;
}

void hkBoxBoxCollisionDetection::calcManifoldNormal(hkVector4& normal, const hkFeatureContactPoint& fcp,
                                                    hkFeaturePointCache& cache, const hkBool& isEdgeEdge) {
    hkSimdReal dist;
    if (cache.m_featureIndex <= 2) {
        normal.setZero4();
        dist = cache.m_normalScale;
        normal(fcp.m_featureIdA) = -dist;
    } else if (cache.m_featureIndex <= 6) {
        dist = cache.m_normalScale;
        normal.setMul4(-dist, m_aTb.getRotation().getColumn(fcp.m_featureIdA - 4));
    } else {
        normal = cache.m_normal;
    }
}

hkBool hkBoxBoxCollisionDetection::queryManifoldNormalConsistency(hkBoxBoxManifold& manifold) {
    if (manifold.getNumPoints() < 2) {
        manifold.m_manifoldNormalValid = false;
        return true;
    }
    if (!(bool)manifold.m_manifoldNormalValid) {
        manifold.m_manifoldNormalB._setRotatedInverseDir(m_aTb.getRotation(), manifold.m_manifoldNormal);
        manifold.m_manifoldNormalValid = true;
    }
    hkVector4 normal;
    normal._setRotatedDir(m_aTb.getRotation(), manifold.m_manifoldNormalB);
    hkSimdReal dot = manifold.m_manifoldNormal.dot3(normal);
    return dot < 0.95f;
}

void hkBoxBoxCollisionDetection::checkManifoldNormalConsistency(hkBoxBoxManifold& manifold) {
    hkVector4 normal;
    normal.setRotatedDir(m_wTa.getRotation(), manifold.m_manifoldNormal);
    int pointIndex = m_result->getNumContactPoints() - manifold.getNumPoints();
    hkReal minDot = 0.95f;
    for (int i = 0; i < manifold.getNumPoints();) {
        hkProcessCdPoint& point = m_result->m_contactPoints[pointIndex];
        hkSimdReal dot = point.m_contact.m_normal.dot3(normal);
        if (dot < minDot) {
            hkProcessCdPoint* last = m_result->m_firstFreeContactPoint;
            point = last[-1];
            if (manifold.m_points[i].unk0 <= 6) {
                manifold.unk20--;
            }
            m_contactMgr->removeContactPoint(manifold.m_points[i].unk2);
            manifold.removePoint(i);
            m_result->m_firstFreeContactPoint--;
        } else {
            i++;
            pointIndex++;
        }
    }
    if (manifold.getNumPoints() < 2) {
        manifold.m_manifoldNormalValid = false;
    } else {
        manifold.m_manifoldNormalB._setRotatedInverseDir(m_aTb.getRotation(), manifold.m_manifoldNormal);
        manifold.m_manifoldNormalValid = true;
    }
}

// .sdata epsilons of the support vertex search (not this unit's data).
extern "C" hkReal lbl_8059F020; // 1e-5
extern "C" hkReal lbl_8059F024; // 0
extern "C" hkReal lbl_8059F028; // -1e-5
extern "C" hkReal lbl_8059F02C; // 0

// HYPOTHESIS: a rotation's row with the last column read first (hkMatrix3::getRow reads the first column first).
static inline void hkBoxBox_getRow(hkVector4& out, const hkRotation& r, int row) {
    hkReal z = r.getColumn(2)(row);
    hkReal y = r.getColumn(1)(row);
    hkReal x = r.getColumn(0)(row);
    out.set(x, y, z, 0.0f);
}

// HYPOTHESIS: hkSetTransformedPosByIndex with the vector's lanes read z, y, x, as in hkVector4::_setTransformedPos.
static inline void hkBoxBox_setTransformedPos(hkVector4& out, const hkTransform& t, const hkVector4& v) {
    hkReal v2 = v(2);
    hkReal v1 = v(1);
    hkReal v0 = v(0);
    out.x = t.getColumn(0)(0) * v0 + t.getColumn(1)(0) * v1 + t.getColumn(2)(0) * v2 + t.m_translation(0);
    out.y = t.getColumn(0)(1) * v0 + t.getColumn(1)(1) * v1 + t.getColumn(2)(1) * v2 + t.m_translation(1);
    out.z = t.getColumn(0)(2) * v0 + t.getColumn(1)(2) * v1 + t.getColumn(2)(2) * v2 + t.m_translation(2);
    out.w = 0.0f;
}

// HYPOTHESIS: hkSetRotatedInverseDirByIndex with the vector's lanes read z, y, x.
static inline void hkBoxBox_setRotatedInverseDir(hkVector4& out, const hkRotation& r, const hkVector4& v) {
    hkReal v2 = v(2);
    hkReal v1 = v(1);
    hkReal v0 = v(0);
    out(0) = r.getColumn(0)(0) * v0 + r.getColumn(0)(1) * v1 + r.getColumn(0)(2) * v2;
    out(1) = r.getColumn(1)(0) * v0 + r.getColumn(1)(1) * v1 + r.getColumn(1)(2) * v2;
    out(2) = r.getColumn(2)(0) * v0 + r.getColumn(2)(1) * v1 + r.getColumn(2)(2) * v2;
    out(3) = 0.0f;
}

// HYPOTHESIS: hkVector4::_setTransformedInversePos with every element read by index.
static inline void hkBoxBox_setTransformedInversePos(hkVector4& out, const hkTransform& t, const hkVector4& v) {
    hkReal v2, v1, v0;
    v0 = v(0) - t.m_translation(0);
    v1 = v(1) - t.m_translation(1);
    v2 = v(2) - t.m_translation(2);
    out.x = t.getColumn(0)(0) * v0 + t.getColumn(0)(1) * v1 + t.getColumn(0)(2) * v2;
    out.y = t.getColumn(1)(0) * v0 + t.getColumn(1)(1) * v1 + t.getColumn(1)(2) * v2;
    out.z = t.getColumn(2)(0) * v0 + t.getColumn(2)(1) * v1 + t.getColumn(2)(2) * v2;
    out.w = 0.0f;
}

// Picks the axis of largest separation (up to 8 times): a face of A (0..2) gives B's support vertex, a face of B
// (4..6) A's, an edge pair (8 and above) the two edges. Returns 1 when the feature pair is already in the manifold,
// 2 when the feature pair is valid (fcp and cache filled), 0 when no axis gave one.
int hkBoxBoxCollisionDetection::findClosestPoint(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp,
                                                 hkFeaturePointCache& cache) {
    for (int iter = 8; iter > 0; iter--) {
        hkReal best = m_sepDist[0](0);
        unsigned int idx = 0;
        for (int i = 0; i < 5; i++) {
            if (m_sepDist[i](0) > best) {
                idx = i * 4;
                best = m_sepDist[i](0);
            }
            if (m_sepDist[i](1) > best) {
                idx = i * 4 + 1;
                best = m_sepDist[i](1);
            }
            if (m_sepDist[i](2) > best) {
                idx = i * 4 + 2;
                best = m_sepDist[i](2);
            }
        }

        if (idx <= 2) {
            fcp.m_featureIdA = idx;
            cache.m_featureIndex = idx;
            hkVector4 eps;
            hkVector4 axis;
            hkBoxBox_getRow(axis, m_aTb.getRotation(), idx);
            if (m_dinA(idx) < 0.0f) {
                cache.m_normalScale = -1.0f;
                cache.unk10 = m_radiusB;
            } else {
                cache.m_normalScale = 1.0f;
                cache.unk10.setNeg4(m_radiusB);
            }
            eps.setAll(-1e-5f);
            hkBoxBoxUtils::selectIfGT3(eps, lbl_8059F020, m_dinB, lbl_8059F024);
            hkSimdReal scale = cache.m_normalScale;
            hkMul4ByIndex(eps, scale);
            hkAdd4ByIndex(axis, eps);
            cache.unk10.setFlipSign4(cache.unk10, axis);
            hkBoxBox_setTransformedPos(cache.unk0, m_aTb, cache.unk10);
            fcp.m_featureIdB = cache.unk10.calcFaceFeatureBitSetFromAxisMap(cache.m_normalScale);
            if (hasFeaturePair(manifold, fcp)) {
                return 1;
            }
            hkVector4 absA;
            absA.setAbs4(cache.unk0);
            hkBool inside;
            if ((absA.compareLessThan4(m_radiusPlusTolA) & 0xe) == 0xe) {
                int a = cache.m_featureIndex;
                cache.m_distance = cache.m_normalScale * cache.unk0(a) - m_radiusA(a);
                inside = true;
            } else {
                inside = false;
            }
            if (inside) {
                return 2;
            }
        } else if (idx <= 6) {
            int b = idx - 4;
            fcp.m_featureIdA = idx;
            cache.m_featureIndex = b + 4;
            hkVector4 eps;
            hkVector4 axis = m_aTb.getRotation().getColumn(b);
            if (m_dinB(b) < 0.0f) {
                cache.m_normalScale = -1.0f;
                cache.unk0.setNeg4(m_radiusA);
            } else {
                cache.m_normalScale = 1.0f;
                cache.unk0 = m_radiusA;
            }
            eps.setAll(1e-5f);
            hkBoxBoxUtils::selectIfGT3(eps, lbl_8059F028, m_dinA, lbl_8059F02C);
            hkMul4ByIndex(eps, -cache.m_normalScale);
            hkAdd4ByIndex(axis, eps);
            cache.unk0.setFlipSign4(cache.unk0, axis);
            hkBoxBox_setTransformedInversePos(cache.unk10, m_aTb, cache.unk0);
            fcp.m_featureIdB = cache.unk0.calcFaceFeatureBitSetFromAxisMap(cache.m_normalScale);
            if (hasFeaturePair(manifold, fcp)) {
                return 1;
            }
            hkVector4 absB;
            absB.setAbs4(cache.unk10);
            hkBool inside;
            if ((absB.compareLessThan4(m_radiusPlusTolB) & 0xe) == 0xe) {
                int a = cache.m_featureIndex - 4;
                cache.m_distance = -cache.m_normalScale * cache.unk10(a) - m_radiusB(a);
                inside = true;
            } else {
                inside = false;
            }
            if (inside) {
                return 2;
            }
        } else {
            unsigned int e = idx - 8;
            hkVector4 nB;
            hkVector4 n;
            hkVector4 edgeB;
            hkVector4 edgeA;
            cache.m_featureIndex = e >> 2;
            cache.m_featureIndexB = e & 3;
            edgeA.setZero4();
            edgeA(e >> 2) = 1.0f;
            edgeB = m_aTb.getRotation().getColumn(e & 3);
            hkGsk_calcEdgeNormal(n, edgeA, edgeB);
            if (n.dot3(m_dinA) < 0.0f) {
                n.setNeg4(n);
            }
            hkBoxBox_setRotatedInverseDir(nB, m_aTb.getRotation(), n);
            cache.unk0 = n;
            cache.unk10 = nB;
            // The edge indices are read back from the cache here, as in edgeEdgeValidationDataFromFeatureIndex of the PC SDK.
            int ia, ib;
            ib = cache.m_featureIndexB;
            ia = cache.m_featureIndex;
            hkVector4 signB;
            hkVector4 signA;
            signA = cache.unk0;
            signB = cache.unk10;
            signA(ia) = 1.0f;
            signB(ib) = 1.0f;
            int maskA = signA.compareLessThanZero4();
            int maskB = signB.compareLessThanZero4();
            fcp.m_featureIdA = (ia | 0x10) | ((maskA & 0xe) << 4);
            fcp.m_featureIdB = ib + (((maskB & 0xe) ^ 0xe) << 4);
            cache.m_featureIndex = fcp.m_featureIdA;
            cache.m_featureIndexB = fcp.m_featureIdB;
            if (hasFeaturePair(manifold, fcp)) {
                return 1;
            }
            if (isValidEdgeEdge(cache)) {
                return 2;
            }
        }
        m_sepDist[idx >> 2](idx & 3) = -3.40282e38f;
    }
    return 0;
}

// The vertex featureB of B against the face axis featureA (0..2) of A: fills cache with the vertex in both frames, the
// face normal's sign and the distance along the axis, and tells whether the vertex lies within A's face.
inline hkBool hkBoxBoxCollisionDetection::checkPointFaceA(hkFeaturePointCache& cache, int featureA, int featureB) {
    hkVector4 absA;
    hkReal sign = 1.0f;
    *(int*)&sign |= (featureB & 8) << 28;
    cache.m_featureIndex = featureA;
    cache.m_normalScale = sign;
    cache.unk10.setMul4(m_radiusB, getVertexSigns(featureB));
    cache.unk0._setTransformedPos(m_aTb, cache.unk10);
    absA.setAbs4(cache.unk0);
    if ((absA.compareLessThan4(m_radiusPlusTolA) & 0xe) == 0xe) {
        const hkVector4& vertex = cache.unk0;
        cache.m_distance = sign * vertex(featureA) - m_radiusA(featureA);
        return true;
    }
    return false;
}

// The same for the vertex featureB of A against the face axis featureA - 4 of B.
inline hkBool hkBoxBoxCollisionDetection::checkPointFaceB(hkFeaturePointCache& cache, int featureA, int featureB) {
    hkVector4 absB;
    hkReal sign = 1.0f;
    *(int*)&sign |= (featureB & 8) << 28;
    cache.m_featureIndex = featureA;
    cache.m_normalScale = sign;
    cache.unk0.setMul4(m_radiusA, getVertexSigns(featureB));
    cache.unk10._setTransformedInversePos(m_aTb, cache.unk0);
    absB.setAbs4(cache.unk10);
    if ((absB.compareLessThan4(m_radiusPlusTolB) & 0xe) == 0xe) {
        int axis = featureA - 4;
        const hkVector4& vertex = cache.unk10;
        cache.m_distance = -sign * vertex(axis) - m_radiusB(axis);
        return true;
    }
    return false;
}

// HYPOTHESIS: out-first wrapper of the rotation, the extra inline level gives the target's lane registers.
static inline void hkBoxBox_rotateDir(hkVector4& out, const hkRotation& r, const hkVector4& v) {
    out._setRotatedDir(r, v);
}

// Re-validates every manifold point against the current transforms: a point whose features still touch is written
// to the output again, the others are removed (with their contact point).
// MATCH-ONLY: both face normals use an XY loop, then Z and the distance in W. Extending the loop to Z
// changes the last product register. Using setMul4 reverses the two constant loads before the point loop.
void hkBoxBoxCollisionDetection::refreshManifold(hkBoxBoxManifold& manifold) {
    hkBoxBoxManifold::Point* point;
    for (int i = 0; i < manifold.m_numPoints;) {
        point = &manifold.m_points[i];
        int featureA = point->unk0;
        if (featureA <= 2) {
            hkFeaturePointCache cache;
            if (checkPointFaceA(cache, featureA, point->unk1)) {
                i++;
                hkProcessCdPoint* cp = m_result->m_firstFreeContactPoint;
                m_result->m_firstFreeContactPoint++;
                int axis = point->unk0;
                cp->m_contactPointId = point->unk2;
                cp->m_contact.m_position._setTransformedPos(m_wTb, cache.unk10);
                hkReal dist = cache.m_distance;
                hkReal scale = -cache.m_normalScale;
                const hkVector4& column = m_wTa.getColumn(axis);
                for (int k = 0; k < 2; ++k) {
                    cp->m_contact.m_normal(k) = scale * column(k);
                }
                cp->m_contact.m_normal.z = scale * column.z;
                cp->m_contact.m_normal.w = dist;
                continue;
            }
        } else if (featureA <= 6) {
            hkFeaturePointCache cache;
            if (checkPointFaceB(cache, featureA, point->unk1)) {
                i++;
                hkProcessCdPoint* cp = m_result->m_firstFreeContactPoint;
                m_result->m_firstFreeContactPoint++;
                int axis = point->unk0 - 4;
                cp->m_contactPointId = point->unk2;
                cp->m_contact.m_position._setTransformedPos(m_wTa, cache.unk0);
                hkReal dist = cache.m_distance;
                hkReal scale = -cache.m_normalScale;
                const hkVector4& column = m_wTb.getColumn(axis);
                for (int k = 0; k < 2; ++k) {
                    cp->m_contact.m_normal(k) = scale * column(k);
                }
                cp->m_contact.m_normal.z = scale * column.z;
                cp->m_contact.m_normal.w = dist;
                continue;
            }
        } else {
            hkFeaturePointCache cache;
            cache.m_featureIndex = featureA;
            cache.m_featureIndexB = point->unk1;
            if (isValidEdgeEdge(cache)) {
                i++;
                hkProcessCdPoint* cp = m_result->m_firstFreeContactPoint;
                m_result->m_firstFreeContactPoint++;
                cp->m_contactPointId = point->unk2;
                cp->m_contact.m_position._setTransformedPos(m_wTa, cache.unk0);
                hkBoxBox_rotateDir(cp->m_contact.m_normal, m_wTa.getRotation(), cache.m_normal);
                cp->m_contact.m_normal.w = cache.m_distance;
                continue;
            }
        }
        if (manifold.m_points[i].unk0 <= 6) {
            manifold.unk20--;
        }
        m_contactMgr->removeContactPoint(manifold.m_points[i].unk2);
        manifold.removePoint(i);
    }
}

#pragma push
#pragma dont_inline on

int hkBoxBoxCollisionDetection::checkIntersection(const hkVector4& tolerance) {
    hkRotation aRbAbs;
    aRbAbs.getColumn(0).setAbs4(m_aTb.getRotation().getColumn(0));
    aRbAbs.getColumn(1).setAbs4(m_aTb.getRotation().getColumn(1));
    aRbAbs.getColumn(2).setAbs4(m_aTb.getRotation().getColumn(2));

    // face axes of A
    hkVector4 projB;
    projB._setRotatedDir(aRbAbs, m_radiusB);
    hkVector4 sepA;
    sepA.setAbs4(m_dinA);
    projB.add4(m_radiusA);
    sepA.sub4(projB);
    if (tolerance.compareLessThan4(sepA) & 0xe) {
        return 1;
    }
    m_sepDist[0] = sepA;

    // face axes of B
    hkVector4 projA;
    projA._setRotatedInverseDir(aRbAbs, m_radiusA);
    hkVector4 sepB;
    sepB.setAbs4(m_dinB);
    projA.add4(m_radiusB);
    sepB.sub4(projA);
    if (tolerance.compareLessThan4(sepB) & 0xe) {
        return 1;
    }
    m_sepDist[1] = sepB;

    // edge axes
    // The const element access: the original calls that weak copy (fn_80297488), not the non-const one.
    hkRotation bRa;
    bRa.setTranspose(m_aTb.getRotation());
    hkVector4 sq0(bRa.getColumn(0));
    hkVector4 sq1(bRa.getColumn(1));
    hkVector4 sq2(bRa.getColumn(2));
    sq0.mul4(sq0);
    sq1.mul4(sq1);
    sq2.mul4(sq2);

    {
        hkVector4 sep;
        setvdProj(bRa, 1, 2, sep);
        hkVector4 radius;
        radius.set(aRbAbs(2, 0) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(1, 0) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(0, 2) * ((const hkVector4&)m_radiusB)(1) + aRbAbs(0, 1) * ((const hkVector4&)m_radiusB)(2),
                   aRbAbs(2, 1) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(1, 1) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(0, 2) * ((const hkVector4&)m_radiusB)(0) + aRbAbs(0, 0) * ((const hkVector4&)m_radiusB)(2),
                   aRbAbs(2, 2) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(1, 2) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(0, 1) * ((const hkVector4&)m_radiusB)(0) + aRbAbs(0, 0) * ((const hkVector4&)m_radiusB)(1),
                   0.0f);
        hkVector4 invLen;
        invLen.setAdd4(sq2, sq1);
        sep.sub4(radius);
        hkBoxBoxUtils::rsqrtAll3(invLen);
        sep.setMul4(invLen, sep);
        int separated = tolerance.compareLessThan4(sep) & 0xe;
        hkBoxBoxUtils::cmpAllGT3(sep, m_boundaryTolerance, separated);
        if (separated) {
            return 1;
        }
        hkBoxBoxUtils::selectIfGT3(sep, s_edgeSeparationLimit, invLen, s_edgeInvLengthLimit);
        m_sepDist[2] = sep;
    }
    {
        hkVector4 sep;
        setvdProj(bRa, 2, 0, sep);
        hkVector4 radius;
        radius.set(aRbAbs(2, 0) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 0) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(1, 2) * ((const hkVector4&)m_radiusB)(1) + aRbAbs(1, 1) * ((const hkVector4&)m_radiusB)(2),
                   aRbAbs(2, 1) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 1) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(1, 2) * ((const hkVector4&)m_radiusB)(0) + aRbAbs(1, 0) * ((const hkVector4&)m_radiusB)(2),
                   aRbAbs(2, 2) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 2) * ((const hkVector4&)m_radiusA)(2) + aRbAbs(1, 1) * ((const hkVector4&)m_radiusB)(0) + aRbAbs(1, 0) * ((const hkVector4&)m_radiusB)(1),
                   0.0f);
        hkVector4 invLen;
        invLen.setAdd4(sq2, sq0);
        sep.sub4(radius);
        hkBoxBoxUtils::rsqrtAll3(invLen);
        sep.setMul4(invLen, sep);
        int separated = tolerance.compareLessThan4(sep) & 0xe;
        hkBoxBoxUtils::cmpAllGT3(sep, m_boundaryTolerance, separated);
        if (separated) {
            return 1;
        }
        hkBoxBoxUtils::selectIfGT3(sep, s_edgeSeparationLimit, invLen, s_edgeInvLengthLimit);
        m_sepDist[3] = sep;
    }
    {
        hkVector4 sep;
        setvdProj(bRa, 0, 1, sep);
        hkVector4 radius;
        radius.set(aRbAbs(1, 0) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 0) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(2, 2) * ((const hkVector4&)m_radiusB)(1) + aRbAbs(2, 1) * ((const hkVector4&)m_radiusB)(2),
                   aRbAbs(1, 1) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 1) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(2, 0) * ((const hkVector4&)m_radiusB)(2) + aRbAbs(2, 2) * ((const hkVector4&)m_radiusB)(0),
                   aRbAbs(1, 2) * ((const hkVector4&)m_radiusA)(0) + aRbAbs(0, 2) * ((const hkVector4&)m_radiusA)(1) + aRbAbs(2, 1) * ((const hkVector4&)m_radiusB)(0) + aRbAbs(2, 0) * ((const hkVector4&)m_radiusB)(1),
                   0.0f);
        hkVector4 invLen;
        invLen.setAdd4(sq1, sq0);
        sep.sub4(radius);
        hkBoxBoxUtils::rsqrtAll3(invLen);
        sep.setMul4(invLen, sep);
        int separated = tolerance.compareLessThan4(sep) & 0xe;
        hkBoxBoxUtils::cmpAllGT3(sep, m_boundaryTolerance, separated);
        if (separated) {
            return 1;
        }
        hkBoxBoxUtils::selectIfGT3(sep, s_edgeSeparationLimit, invLen, s_edgeInvLengthLimit);
        m_sepDist[4] = sep;
    }
    return 0;
}

void hkBoxBoxCollisionDetection::calcManifold(hkBoxBoxManifold& manifold) {
    initWorkVariables();
    hkProcessCdPoint* firstPoint = m_result->m_firstFreeContactPoint;
    refreshManifold(manifold);
    hkBool normalChanged = queryManifoldNormalConsistency(manifold);
    bool done = !(bool)normalChanged && manifold.isComplete();
    if (done) {
        return;
    }

    int separated;
    if (manifold.m_numPoints) {
        hkReal minDist = firstPoint->m_contact.getDistance();
        for (int i = manifold.m_numPoints - 1; i > 0; i--) {
            minDist = hkMath::min2(minDist, firstPoint[i].m_contact.getDistance());
        }
        // The const element access: the original calls that weak copy (fn_80297488), not the non-const one.
        minDist -= 0.05f * ((const hkVector4&)m_tolerance4)(0);
        hkVector4 tolerance;
        tolerance.setAll3(minDist);
        separated = checkIntersection(tolerance);
    } else {
        separated = checkIntersection(m_tolerance4);
    }
    if (separated) {
        return;
    }

    hkFeatureContactPoint fcp;
    hkFeaturePointCache cache;
    int result = findClosestPoint(manifold, fcp, cache);
    if (normalChanged && result) {
        calcManifoldNormal(manifold.m_manifoldNormal, fcp, cache, hkBool(result == 2));
        if (manifold.m_manifoldNormalValid) {
            checkManifoldNormalConsistency(manifold);
        }
    }
    if (result == 2) {
        if (!addPoint(manifold, cache, fcp)) {
            findAdditionalManifoldPoints(manifold, fcp);
        }
    }
}

void hkBoxBoxCollisionDetection::findAdditionalManifoldPoints(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp) {
    if (manifold.getNumPoints() < 1) {
        return;
    }
    hkVector4 dirA;
    hkVector4 dirB;
    int firstIndex = m_result->getNumContactPoints() - manifold.getNumPoints();
    hkVector4 absA;
    hkVector4 absB;
    const hkVector4& normal = m_result->m_contactPoints[firstIndex].m_contact.getNormal();
    dirA._setRotatedInverseDir(m_wTa.getRotation(), normal);
    dirB._setRotatedInverseDir(m_wTb.getRotation(), normal);
    dirA.setNeg4(dirA);
    absA.setAbs4(dirA);
    absB.setAbs4(dirB);
    int axisA;
    int axisB;
    int planeMaskA = absA.getMaxPlaneMask3(dirA, axisA);
    int planeMaskB = absB.getMaxPlaneMask3(dirB, axisB);
    if (absA(axisA) < 0.98f || absB(axisB) < 0.98f) {
        return;
    }

    hkFeatureContactPoint fcpB;
    hkReal dinA = m_dinA(axisA);
    hkReal dinB = m_dinB(axisB);
    fcp.m_featureIdB = dirB.calcFaceFeatureBitSetFromAxisMap(dinA);
    fcpB.m_featureIdB = dirA.calcFaceFeatureBitSetFromAxisMap(dinB);
    fcp.m_featureIdA = axisA;
    fcpB.m_featureIdA = axisB + 4;

    hkReal minDist = 1.0f;
    for (int i = 0; i < manifold.getNumPoints(); i++) {
        hkReal dist = m_result->m_contactPoints[firstIndex + i].m_contact.getDistance();
        if (dist < minDist) {
            minDist = dist;
        }
    }

    tryToAddPointFaceA(manifold, fcp, planeMaskB, minDist);
    tryToAddPointFaceB(manifold, fcpB, planeMaskA, minDist);

    if (manifold.unk20 >= 4) {
        manifold.setComplete(hkBool(true));
        return;
    }

    if (hkBoxBoxAgent::getAttemptToFindAllEdges()) {
        hkFeatureContactPoint fcpEdge;
        int a1 = hkBoxBoxUtils::mod3(axisA + 1);
        int a2 = hkBoxBoxUtils::mod3(axisA + 2);
        int b1 = hkBoxBoxUtils::mod3(axisB + 1);
        int b2 = hkBoxBoxUtils::mod3(axisB + 2);
        dirB.setNeg4(dirB);
        tryToAddPointOnEdge(manifold, a1, b1, a2, b2, dirA, dirB, minDist);
        tryToAddPointOnEdge(manifold, a1, b2, a2, b1, dirA, dirB, minDist);
        tryToAddPointOnEdge(manifold, a2, b1, a1, b2, dirA, dirB, minDist);
        tryToAddPointOnEdge(manifold, a2, b2, a1, b1, dirA, dirB, minDist);
    }
    checkCompleteness(manifold, planeMaskA, planeMaskB);
}

#pragma pop

// Vertex sign bits (0x80 x, 0x40 y, 0x20 z) flipped to reach the other vertices of a face from the closest one.
static const u16 s_faceVertexFlips[8] = {0xa0, 0xc0, 0x60, 0x80, 0x40, 0x20, 0x00, 0x00};


void hkBoxBoxCollisionDetection::tryToAddPointFaceA(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, u16 planeMask,
                                                    hkReal minDist) {
    for (int i = 0; i < 7; i++) {
        int flip = s_faceVertexFlips[i];
        if (flip & planeMask) {
            continue;
        }
        flip ^= fcp.m_featureIdB;
        hkFeatureContactPoint point = fcp;
        u16 flipped = flip;
        point.m_featureIdB = flipped | (fcp.m_featureIdB & 0xff0f);
        if (hasFeaturePair(manifold, point)) {
            continue;
        }

        hkFeaturePointCache cache;
        if (!(bool)checkPointFaceA(cache, point.m_featureIdA, point.m_featureIdB)) {
            continue;
        }
        if (!(cache.m_distance >= minDist - 1.1920929e-7f)) {
            continue;
        }

        addPoint(manifold, cache, point);
    }
}

void hkBoxBoxCollisionDetection::tryToAddPointFaceB(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, u16 planeMask,
                                                    hkReal minDist) {
    for (int i = 0; i < 7; i++) {
        int flip = s_faceVertexFlips[i];
        if (flip & planeMask) {
            continue;
        }
        flip ^= fcp.m_featureIdB;
        hkFeatureContactPoint point = fcp;
        u16 flipped = flip;
        point.m_featureIdB = flipped | (fcp.m_featureIdB & 0xff0f);
        if (hasFeaturePair(manifold, point)) {
            continue;
        }

        hkFeaturePointCache cache;
        if (!(bool)checkPointFaceB(cache, point.m_featureIdA, point.m_featureIdB)) {
            continue;
        }
        if (!(cache.m_distance >= minDist - 1.1920929e-7f)) {
            continue;
        }

        addPoint(manifold, cache, point);
    }
}

// Function bodies below are taken from https://github.com/jj-link/brawl.

extern "C" void fn_80305AD4(unsigned char* r3, unsigned char* r4) {
    *r3 = *r4;
}

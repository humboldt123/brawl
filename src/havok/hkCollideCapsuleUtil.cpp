#define HK_TRANSFORM_NONCONST_GETROTATION // BYTES: both getRotation calls in CapsVsTri target the non-const overload.
#define HK_VECTOR4_LANE_VARIANTS // MATCH-ONLY: calcTrianglePlaneDirections
#include <types.h>
// Havok translation unit hkCollideCapsuleUtil.o (main.dol 0x803227F4-0x803249DC).
// Functions in address order:
//   0x803227F4  3000  hkCollideCapsuleUtilManifoldCapsVsCaps
//   0x803233AC     8  setDistance
//   0x803233B4   976  hkCollideCapsuleUtilClostestPointCapsVsCaps
//   0x80323784     4  __ct
//   0x80323788  2496  hkCollideCapsuleUtilCapsVsTri
//   0x80324148   836  hkCollideCapsuleUtil_calcTrianglePlaneDirections
//   0x8032448C  1000  mul4xyz1Points
//   0x80324874    20  setAll
//   0x80324888    84  compareLessThanZero4
//   0x803248DC    92  setInterpolate4
//   0x80324938    48  getRow
//   0x80324968     4  __ct
//   0x8032496C    24  getNextModulo3
//   0x80324984    20  getPrevModulo3
//   0x80324998    68  __as

// getRow (weak copy in this unit) adds each column offset to `this` before indexing: hkMatrix3 is read with
// copy propagation off.
#pragma push
#pragma opt_propagation off
#include <havok/hkMatrix3.h>
#pragma pop
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkContactPoint.h>
#include <havok/hkCdPoint.h>
#include <havok/hkMath.h>
#include <havok/hkVector4Util.h>
#include <havok/hkAgent1nTrack.h> // hkAddByteOffset
#include <havok/hkVector4PerpendicularVector.h>

#define HK_REAL_EPSILON 1.192092896e-07f

// Lookup table of the modulo-3 successor/predecessor (other unit, referenced by its symbol).
extern "C" const s8 lbl_805A47DC[];

// The accessors are inlined in ManifoldCapsVsCaps (each use takes the address again) and called in CapsVsTri, which is built
// without inlining.
inline hkVector4& hkContactPoint::getSeparatingNormal() { return m_normal; }
inline hkReal hkContactPoint::getDistance() const { return m_normal.w; }

// HYPOTHESIS: an inline maximum taken by value.
static inline hkReal hkMaxLane(hkReal a, hkReal b) {
    return a > b ? a : b;
}

// HYPOTHESIS: hkVector4::normalize3 with the rounded estimate of length3 (the name is ours). BYTES: both normalizations
// of ManifoldCapsVsCaps round the estimate at once.
static inline hkReal lengthInverseRounded3(const hkVector4& v) {
    hkReal lenSq = v.lengthSquared3();
    if (lenSq) {
        return hkVector4_sqrtInverse(lenSq);
    }
    return 0.0f;
}
static inline void normalizeRounded3(hkVector4& v) { v.mul4(lengthInverseRounded3(v)); }

// HYPOTHESIS: inline of its own (the name is ours): sets the normal of a contact and returns its distance.
static inline hkReal setContactNormal(const hkVector4& diff2, hkReal distSq2, const hkVector4& defaultNormal, hkVector4& normal) {
    hkReal dist2 = 1.0f / hkVector4_sqrtInverseEstimate(distSq2);
    normal = diff2;
    if (distSq2 > HK_REAL_EPSILON) {
        normalizeRounded3(normal);
    } else {
        normal = defaultNormal;
    }
    return dist2;
}

// HYPOTHESIS: an inline helper (the name is ours): replaces the contact when p and q are closer than it is now.
static inline void hkCollideCapsuleUtil_updateContact(const hkVector4& p, hkReal capsARadius, const hkVector4& q, hkReal capsBRadius,
        const hkVector4& defaultNormal, hkContactPoint* cp) {
    hkVector4 diff2;
    hkReal radiusSum2 = capsARadius + capsBRadius;
    hkReal maxD = radiusSum2 + cp->m_normal.w;
    diff2.setSub4(p, q);
    hkReal distSq2 = diff2.lengthSquared3();
    if (distSq2 < maxD * maxD) {
        hkReal dist2 = setContactNormal(diff2, distSq2, defaultNormal, cp->m_normal);
        cp->m_position.setAddMul4(p, cp->m_normal, capsBRadius - dist2);
        cp->m_normal.w = dist2 - radiusSum2;
    }
}

// Up to three contacts between two capsules: the closest points of the two axes, and for (near) parallel axes the
// two ends of the overlap. Each contact replaces points[i] only when it is closer than points[i]'s distance.
void hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsA, hkReal capsARadius, const hkVector4* capsB,
                                            hkReal capsBRadius, hkContactPoint* points) {
    hkVector4 A[2];
    hkVector4 dA;
    hkVector4 dB;
    hkVector4 d;
    hkVector4 pointA;
    hkVector4 pointB;
    hkVector4 diff;
    hkVector4 p;
    hkVector4 q;
    dA.setSub4(capsA[1], capsA[0]);
    dB.setSub4(capsB[1], capsB[0]);
    hkReal ab = dA.dot3(dB);
    if (ab < 0.0f) {
        dA.setNeg4(dA);
        ab = -ab;
        A[0] = capsA[1];
        A[1] = capsA[0];
    } else {
        A[0] = capsA[0];
        A[1] = capsA[1];
    }
    d.setSub4(capsB[0], A[0]);
    hkReal ad = dA.dot3(d);
    hkReal bd = dB.dot3(d);
    hkReal aa = dA.dot3(dA);
    hkReal bb = dB.dot3(dB);
    hkReal absDet = hkAbsLane(aa * bb - ab * ab);
    hkReal absAB = hkAbsLane(aa * bb);
    hkReal t = ad * bb - bd * ab;
    hkReal tol = 9.536743e-07f * (ab * ab + absAB);
    int flags;
    if (t * absDet >= absDet * absDet) {
        t = 1.0f;
        flags = 1;
    } else if (t <= 0.0f) {
        t = 0.0f;
        flags = 2;
    } else if (absDet > tol) {
        t = t / absDet;
        flags = 0;
    } else {
        t = 1.0f;
        flags = 1;
    }
    hkReal u = t * ab - bd;
    if (u >= bb) {
        u = 1.0f;
        flags = 4;
    } else if (u <= 0.0f) {
        u = 0.0f;
        flags = 8;
    } else {
        u = u / bb;
        goto done;
    }
    t = u * ab + ad;
    if (t <= 0.0f) {
        t = 0.0f;
        flags |= 2;
    } else if (t >= aa) {
        t = 1.0f;
        flags |= 1;
    } else {
        t = t / aa;
    }
done:
    hkReal radiusSum = capsARadius + capsBRadius;
    pointA.setAddMul4(A[0], dA, t);
    pointB.setAddMul4(capsB[0], dB, u);
    diff.setSub4(pointA, pointB);
    hkReal m = hkMaxLane(HK_REAL_EPSILON, radiusSum + points[0].getDistance());
    hkReal distSq = diff.lengthSquared3();
    hkReal dist;
    if (distSq < m * m) {
        points[0].getSeparatingNormal() = diff;
        if (distSq < HK_REAL_EPSILON) {
            dist = 0.0f;
            hkVector4Util_calculatePerpendicularVector(dA, points[0].getSeparatingNormal());
            normalizeRounded3(points[0].getSeparatingNormal());
        } else {
            hkReal inv = hkVector4_sqrtInverseEstimate(distSq);
            dist = inv * distSq;
            points[0].getSeparatingNormal().mul4(inv);
        }
        points[0].m_position.setAddMul4(pointA, points[0].getSeparatingNormal(), capsBRadius - dist);
        points[0].m_normal.w = dist - radiusSum;
    } else {
        hkReal inv = hkVector4_sqrtInverseEstimate(distSq);
        hkReal length = inv * distSq;
        points[0].getSeparatingNormal() = diff;
        points[0].getSeparatingNormal().mul4(inv);
        points[0].m_normal.w = length - radiusSum;
        return;
    }
    if (absDet > bb * (0.2f * aa)) {
        return;
    }
    {
        hkReal invAB = 1.0f / (aa * bb);
        hkReal invA = bb * invAB;
        hkReal invB = aa * invAB;
        hkReal projB = -bd;
        hkReal projA = ad;
        hkContactPoint* cp = points + 1;
        p = A[0];
        q = capsB[0];
        int n = 0;
        int mask = 10;
        for (;; n++) {
            if (!(flags & mask)) {
                if (projB > 0.0f) {
                    if (projB > bb) {
                        goto next;
                    }
                    if (projA > 0.0f) {
                        if (projA > aa) {
                            goto next;
                        }
                        if (invB * (projB * projB) > invA * (projA * projA)) {
                            p.addMul4(projA * invA, dA);
                        } else {
                            q.addMul4(projB * invB, dB);
                        }
                    } else {
                        q.addMul4(projB * invB, dB);
                    }
                } else if (projA > 0.0f) {
                    if (projA > aa) {
                        goto next;
                    }
                    p.addMul4(projA * invA, dA);
                }
                hkCollideCapsuleUtil_updateContact(p, capsARadius, q, capsBRadius, points[0].m_normal, cp);
            }
        next:
            if (n == 1) {
                return;
            }
            p = A[1];
            q = capsB[1];
            projB = bb - projB - ab;
            projA = aa - projA - ab;
            dA.setNeg4(dA);
            dB.setNeg4(dB);
            mask = 5;
            cp++;
        }
    }
}

// hkContactPoint::setDistance: writes the w component of the normal (the contact distance).
void hkContactPoint::setDistance(hkReal distance) {
    m_normal.w = distance;
}

// The contact normal for axes on top of each other: any vector perpendicular to the first axis.
static inline void setPerpendicularNormal(const hkVector4& axis, hkContactPoint& cpoint) {
    hkVector4Util_calculatePerpendicularVector(axis, cpoint.m_normal);
}

// TODO: clean up: `dist` is declared early only for its register.
// Closest points of the two capsule axes. Fails (returns 1) when they are farther apart than the radii plus the
// tolerance. The normal is the difference of the closest points, or for (near) parallel axes the cross product
// of the axes, or any vector perpendicular to the first axis when the axes overlap.
hkResult hkCollideCapsuleUtilClostestPointCapsVsCaps(const hkVector4* capsA, hkReal capsARadius, const hkVector4* capsB,
                                                     hkReal capsBRadius, hkReal collisionTolerance, hkContactPoint& cpoint) {
    hkVector4 dA;
    dA.setSub4(capsA[1], capsA[0]);
    hkVector4 dB;
    dB.setSub4(capsB[1], capsB[0]);
    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    int flags = hkCollideTriangleUtil::closestLineSegLineSeg(capsA[0], dA, capsB[0], dB, result);
    hkReal dist;
    hkReal radiusSum = capsARadius + capsBRadius;
    hkReal maxDist = collisionTolerance + radiusSum;
    if (result.m_distanceSquared > maxDist * maxDist) {
        return 1;
    }
    dist = 1.0f / hkVector4_sqrtInverse(result.m_distanceSquared);
    if (flags) {
        if (result.m_distanceSquared > 0.0f) {
            cpoint.m_normal = result.m_closestAminusClosestB;
            goto normalize;
        }
    } else {
        hkVector4 cross;
        cross.setCross(dA, dB);
        if (cross.lengthSquared3() > HK_REAL_EPSILON) {
            if (cross.dot3(result.m_closestAminusClosestB) < 0.0f) {
                cross.setNeg4(cross);
            }
            cpoint.m_normal = cross;
            goto normalize;
        }
    }
    {
        setPerpendicularNormal(dA, cpoint);
    }
normalize:
    {
        hkReal lenSq = cpoint.m_normal.lengthSquared3();
        hkReal inv = 0.0f;
        if (lenSq != inv) {
            inv = hkVector4_sqrtInverse(lenSq);
        }
        cpoint.m_normal.mul4(inv);
    }
    cpoint.m_position.setAddMul4(result.m_closestPointA, cpoint.m_normal, capsBRadius - dist);
    cpoint.setDistance(dist - radiusSum);
    return 0;
}

// Plane directions of the triangle's three edges (rows of the rotation, w = plane offset) and its normal
// (out-of-line copy at 0x80324148, not written yet).
void hkCollideCapsuleUtil_calcTrianglePlaneDirections(const hkVector4* triVertices,
                                                      const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                                      hkTransform& planeEquationsOut, hkVector4& normalOut);
// Up to three contacts between two capsules (0x803227F4, defined above).
void hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* capsBPoints,
                                            hkReal capsBRadius, hkContactPoint* points);

// Capsule against a (thick) triangle. The capsule end points are moved into the triangle's plane space: lanes
// x, y, z are the distances to the three edge planes, w the distance to the triangle plane. Up to three contacts.
// Compiled without inlining (every vector accessor is an out-of-line call).
// MATCH-ONLY: each face case shares one byte offset between the projected and original endpoint arrays
// so it survives the intervening calls.
#pragma push
#pragma dont_inline on
void hkCollideCapsuleUtilCapsVsTri(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* triVertices,
                                   hkReal triBRadius, const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                   hkReal collisionTolerance, int searchManifold, hkContactPoint* points) {
    hkTransform planeEquations;
    hkVector4 triangleNormal;
    hkCollideCapsuleUtil_calcTrianglePlaneDirections(triVertices, cache, planeEquations, triangleNormal);

    hkVector4 projectedPoint[2];
    projectedPoint[0].setSub4(capsAPoints[0], triVertices[0]);
    projectedPoint[1].setSub4(capsAPoints[1], triVertices[0]);
    hkVector4Util::mul4xyz1Points(planeEquations, projectedPoint, 2, projectedPoint);

    const hkReal radiusSum = capsARadius + triBRadius;
    const hkReal maxDist = radiusSum + collisionTolerance;
    // BYTES: a plain variable (the target keeps the value in a register for the three calls; a literal or a const
    // local is re-loaded each time).
    hkReal realMax = HK_REAL_MAX;
    points[0].setDistance(realMax);
    points[1].setDistance(realMax);
    points[2].setDistance(realMax);

    {
        hkVector4 maxDist4;
        maxDist4.setAll(maxDist);
        int outside0 = maxDist4.compareLessThan4(projectedPoint[0]);
        if ((outside0 & maxDist4.compareLessThan4(projectedPoint[1])) ||
            (projectedPoint[0](3) < -maxDist && projectedPoint[1](3) < -maxDist)) {
            return;
        }
    }

    int mask[2];
    mask[0] = projectedPoint[0].compareLessThanZero4();
    mask[1] = projectedPoint[1].compareLessThanZero4();

    if ((mask[0] ^ mask[1]) & 1) {
        hkReal t = projectedPoint[0](3) / (projectedPoint[0](3) - projectedPoint[1](3));
        hkVector4 intersection;
        intersection.setInterpolate4(projectedPoint[0], projectedPoint[1], t);
        if ((intersection.compareLessThanZero4() & 0xe) == 0xe) {
            points++;
            points->setDistance(-HK_REAL_MAX);
            int* m = mask;
            hkVector4* proj = projectedPoint;
            // BYTES: the target walks three pointers here, the index form shares one offset.
            const hkVector4* capsPoint = capsAPoints;
            for (int i = 0; i < 2; i++, proj++, capsPoint++, m++) {
                if ((*m & 0xe) == 0xe) {
                    hkReal dist = -(hkMath::fabs)((*proj)(3)) - radiusSum;
                    if (dist > points->getDistance()) {
                        if (*m & 1) {
                            points->getSeparatingNormal() = triangleNormal;
                            points->getPosition().setAddMul4(*capsPoint, triangleNormal, triBRadius - (*proj)(3));
                        } else {
                            points->getSeparatingNormal().setNeg4(triangleNormal);
                            points->getPosition().setAddMul4(*capsPoint, triangleNormal, -triBRadius - (*proj)(3));
                        }
                        points->setDistance(dist);
                    }
                }
            }

            hkVector4 dir;
            dir.setSub4(projectedPoint[1], projectedPoint[0]);
            for (int j = 0; j < 3; j++) {
                hkReal dw = dir(3);
                hkReal dj = dir(j);
                hkReal invLen2 = 1.0f / (dw * dw + dj * dj);
                hkReal c = dj * projectedPoint[0](3) - dw * projectedPoint[0](j);
                c *= c;
                hkReal distSq = invLen2 * c;
                hkReal maxD = radiusSum + points->getDistance();
                if (distSq < maxD * maxD) {
                    hkReal f = dj * projectedPoint[0](j) + dw * projectedPoint[0](3);
                    f *= -invLen2;
                    if (f > -0.0001f && f < 1.0001f) {
                        hkVector4 row;
                        planeEquations.getRotation().getRow(j, row);
                        if (dw < 0.0f) {
                            dw = -dw;
                            dj = -dj;
                        }
                        row.mul4(dw);
                        points->getSeparatingNormal().setAddMul4(row, triangleNormal, -dj);
                        points->getSeparatingNormal().normalize3();
                        hkVector4 cp;
                        cp.setInterpolate4(capsAPoints[0], capsAPoints[1], f);
                        hkReal d = -(hkMath::sqrt)(distSq);
                        points->getPosition().setAddMul4(cp, points->getNormal(), triBRadius - d);
                        points->setDistance(d - radiusSum);
                    }
                }
            }
            return;
        }
    }

    int andMask;
    int i = 0;
    hkVector4 capsDir;
    capsDir.setSub4(capsAPoints[1], capsAPoints[0]);
    int checkBoth = 0;
    int orMask = mask[0] | mask[1];
    if ((orMask & 0xe) != 0xe) {
        if (searchManifold) {
            points[0].setDistance(collisionTolerance);
            points[1].setDistance(collisionTolerance);
            points[2].setDistance(collisionTolerance);
            hkContactPoint best;
            best.getSeparatingNormal()(3) = HK_REAL_MAX;
            hkVector4 edge[2];
            int bit = 8;
            for (int j = 0; j < 3; j++, bit >>= 1) {
                if (bit & orMask) {
                    continue;
                }
                edge[0] = triVertices[hkCollideTriangleUtil::getNextModulo3(j)];
                edge[1] = triVertices[hkCollideTriangleUtil::getPrevModulo3(j)];
                hkCollideCapsuleUtilManifoldCapsVsCaps(capsAPoints, capsARadius, edge, triBRadius, points);
                if (points->getSeparatingNormal()(3) > best.getSeparatingNormal()(3)) {
                    *points = best;
                } else {
                    best = *points;
                }
            }
            return;
        }
        // HYPOTHESIS: the target enters the edge loop directly with the flag set (a jump into the loop body);
        // a flag test at the top of the loop body instead scores lower.
        checkBoth = 1;
        goto edges;
    }

    for (; i < 2; i++, points++) {
        if ((mask[i] & 0xe) == 0xe) {
            if (mask[i] & 1) {
                int offset = i * sizeof(hkVector4);
                hkVector4& p = *(hkVector4*)((char*)projectedPoint + offset);
                points->getPosition().setAddMul4(
                    *(const hkVector4*)((const char*)capsAPoints + offset), triangleNormal, -triBRadius - p(3));
                points->getSeparatingNormal().setNeg4(triangleNormal);
                points->setDistance(-p(3) - radiusSum);
            } else {
                int offset = i * sizeof(hkVector4);
                hkVector4& p = *(hkVector4*)((char*)projectedPoint + offset);
                points->getPosition().setAddMul4(
                    *(const hkVector4*)((const char*)capsAPoints + offset), triangleNormal, triBRadius - p(3));
                points->getSeparatingNormal() = triangleNormal;
                points->setDistance(p(3) - radiusSum);
            }
        } else {
        edges:
            andMask = mask[0] & mask[1];
            int bit = 8;
            for (int j = 0; j < 3; j++, bit >>= 1) {
                if (checkBoth == 0) {
                    if (bit & mask[i]) {
                        continue;
                    }
                } else if (bit & andMask) {
                    continue;
                }
                int next = hkCollideTriangleUtil::getNextModulo3(j);
                int prev = hkCollideTriangleUtil::getPrevModulo3(j);
                const hkVector4& start = triVertices[next];
                hkVector4 edgeDir;
                edgeDir.setSub4(triVertices[prev], start);
                hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
                int flags = hkCollideTriangleUtil::closestLineSegLineSeg(capsAPoints[0], capsDir, start, edgeDir, result);
                hkReal maxD = radiusSum + points->getDistance();
                if (result.m_distanceSquared < maxD * maxD) {
                if (flags & (1 << i)) {
                    if (checkBoth == 0) {
                        continue;
                    }
                    i = 1; // HYPOTHESIS: the target sets the endpoint index to 1 here (li r29, 1).
                }
                hkVector4 normal;
                if (flags == 0) {
                    normal.setCross(capsDir, edgeDir);
                } else if (result.m_distanceSquared <= HK_REAL_EPSILON * HK_REAL_EPSILON) {
                    planeEquations.getRotation().getRow(j, result.m_closestAminusClosestB);
                    normal.setCross(capsDir, edgeDir);
                    if (normal.lengthSquared3() <= HK_REAL_EPSILON * HK_REAL_EPSILON) {
                        normal = result.m_closestAminusClosestB;
                    }
                } else {
                    normal = result.m_closestAminusClosestB;
                }
                normal.normalize3();
                hkReal dist = normal.dot3(result.m_closestAminusClosestB);
                if (dist < 0.0f) {
                    dist = -dist;
                    normal.setNeg4(normal);
                }
                points->getPosition().setAddMul4(result.m_closestPointA, normal, triBRadius - dist);
                points->getSeparatingNormal() = normal;
                points->setDistance(dist - radiusSum);
                }
            }
        }
        if (checkBoth) {
            return;
        }
    }
}
#pragma pop

// In-place transpose of the 3x3 part (the w lanes stay).
static inline void hkCollideCapsuleUtil_transpose3(hkMatrix3& m) {
    hkReal t;
    t = m(0, 1);
    m(0, 1) = m(1, 0);
    m(1, 0) = t;
    t = m(0, 2);
    m(0, 2) = m(2, 0);
    m(2, 0) = t;
    t = m(1, 2);
    m(1, 2) = m(2, 1);
    m(2, 1) = t;
}

// MATCH-ONLY: the cross product a x b with every lane, read or written, through operator()(int); the three values are
// computed before the stores (setCrossByLane stores each lane at once).
static inline void hkCollideCapsuleUtil_setCross(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    hkReal nx = a(1) * b(2) - a(2) * b(1);
    hkReal ny = a(2) * b(0) - a(0) * b(2);
    hkReal nz = a(0) * b(1) - a(1) * b(0);
    out(0) = nx;
    out(1) = ny;
    out(2) = nz;
    out(3) = 0.0f;
}

// MATCH-ONLY: out = a * s lane by lane, vector first (the setMul4 forms in hkVector4.h put the scalar first or go
// through set()).
static inline void hkCollideCapsuleUtil_setScaled(hkVector4& out, const hkVector4& a, hkReal s) {
    out.x = a.x * s;
    out.y = a.y * s;
    out.z = a.z * s;
    out.w = a.w * s;
}

// The unit edges e0 = v2 - v1, e1 = v0 - v2, e2 = v1 - v0 and the unit normal n = e0 x e1 (lengths from the cache).
// Row i of the rotation is the inward edge plane direction e_i x n, its w lane the normal; the translation holds
// the plane offset of the first edge.
void hkCollideCapsuleUtil_calcTrianglePlaneDirections(const hkVector4* triVertices,
                                                      const hkCollideTriangleUtil::PointTriangleDistanceCache& cache,
                                                      hkTransform& planeEquationsOut, hkVector4& normalOut) {
    hkVector4 e0;
    e0.setSub4(triVertices[2], triVertices[1]);
    hkVector4 e1;
    e1.setSub4(triVertices[0], triVertices[2]);
    hkVector4 e2;
    e2.setSub4(triVertices[1], triVertices[0]);
    hkVector4 normal;
    normal.setCross(e0, e1);
    hkCollideCapsuleUtil_setScaled(normalOut, normal, cache.m_invNormalLen);
    normal = normalOut;
    hkSimdReal invLen0 = cache.m_invEdgeLen[0];
    hkSimdReal invLen1 = cache.m_invEdgeLen[1];
    hkSimdReal invLen2 = cache.m_invEdgeLen[2];
    hkMatrix3& rot = planeEquationsOut.m_rotation;
    hkVector4& c0 = rot.getColumn(0);
    hkVector4& c1 = rot.getColumn(1);
    hkVector4& c2 = rot.getColumn(2);
    e0.mul4Lanes(invLen0);
    e1.mul4Lanes(invLen1);
    e2.mul4Lanes(invLen2);
    hkCollideCapsuleUtil_setCross(c0, e0, normal);
    hkCollideCapsuleUtil_setCross(c1, e1, normal);
    hkCollideCapsuleUtil_setCross(c2, e2, normal);
    hkCollideCapsuleUtil_transpose3(rot);
    c0.w = normalOut.x;
    c1.w = normalOut.y;
    c2.w = normalOut.z;
    planeEquationsOut.m_translation.setZero4();
    planeEquationsOut.m_translation.x = -cache.m_invEdgeLen[0] * cache.m_normalLen;
}

// The table holds the predecessors at [0..2] and the successors at [2..4].
int hkCollideTriangleUtil::getNextModulo3(int i) {
    return lbl_805A47DC[i + 2];
}

int hkCollideTriangleUtil::getPrevModulo3(int i) {
    return lbl_805A47DC[i];
}

#pragma fp_contract on
void hkVector4Util::mul4xyz1Points(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut) {
    hkTransform transform;
    hkTransform copy = t;
    transform = copy;
    for (int i = 0; i < numVectors; ++i) {
        int offset = i * sizeof(hkVector4);
        hkVector4& dst = *hkAddByteOffset(vOut, offset);
        const hkVector4& src = *hkAddByteOffset(vIn, offset);
        hkReal z = src.z, y = src.y, x = src.x;
        dst.x = transform.m_translation.x
               + (x * transform.m_rotation.m_col0.x + y * transform.m_rotation.m_col1.x + z * transform.m_rotation.m_col2.x);
        dst.y = transform.m_translation.y
               + (x * transform.m_rotation.m_col0.y + y * transform.m_rotation.m_col1.y + z * transform.m_rotation.m_col2.y);
        dst.z = transform.m_translation.z
               + (x * transform.m_rotation.m_col0.z + y * transform.m_rotation.m_col1.z + z * transform.m_rotation.m_col2.z);
        dst.w = transform.m_translation.w
               + (x * transform.m_rotation.m_col0.w + y * transform.m_rotation.m_col1.w + z * transform.m_rotation.m_col2.w);
    }
}

#include <types.h>
// Havok translation unit hkCollideCapsuleUtil.o (main.dol 0x803227F4-0x80325184).
// Not yet decompiled. Functions in address order:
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
//   0x803249DC  1020  calcBarycentricCoordinates
//   0x80324DD8   604  closestLineSegLineSeg
//   0x80325034   336  closestPointLineSeg


#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkContactPoint.h>
#include <havok/hkCdPoint.h>
#include <havok/hkMath.h>
#include <havok/hkVector4Util.h>

#define HK_REAL_EPSILON 1.192092896e-07f

// Lookup table of the modulo-3 successor/predecessor (other unit, referenced by its symbol).
extern "C" const s8 lbl_805A47DC[];

// The reciprocal square root with the estimate held in a double (+inf for x <= 0).
static inline hkReal hkCollideCapsuleUtil_sqrtInvD(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// TODO: clean up: draft (93.2; every scalar local declared up front in a hill-climbed order, match-only): ab/aa/bb, radiusSum and the loop values take other registers (the target keeps ab, aa,
// bb in f4/f0/f3), and a few loads/products in the dot products are scheduled differently. The statement order of
// the dot products and of the loop step is chosen for the schedule.
// Up to three contacts between two capsules: the closest points of the two axes, and for (near) parallel axes the
// two ends of the overlap. Each contact replaces points[i] only when it is closer than points[i]'s distance.
void hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsA, hkReal capsARadius, const hkVector4* capsB,
                                            hkReal capsBRadius, hkContactPoint* points) {
    hkReal invB;
    hkReal projA;
    hkReal distSq;
    hkReal dist;
    int k;
    hkReal m;
    hkReal az;
    hkReal maxDist;
    int mask;
    hkReal ax;
    hkReal ad;
    hkReal ab;
    hkReal u;
    hkReal bd;
    hkReal invA;
    hkReal det;
    hkReal absDet;
    hkReal dist2;
    int i;
    hkReal tol;
    hkReal absAB;
    hkReal invAB;
    hkReal projB;
    hkContactPoint* cp;
    hkReal radiusSum2;
    int n;
    hkReal aa;
    hkReal radiusSum;
    hkReal t;
    hkReal maxD;
    hkReal distSq2;
    hkReal bb;
    hkReal ay;
    int j;
    hkVector4 A[2];
    hkVector4 dA;
    hkVector4 dB;
    hkVector4 d;
    hkVector4 pointA;
    hkVector4 pointB;
    hkVector4 diff;
    hkVector4 p;
    hkVector4 q;
    hkVector4 diff2;
    dA.setSub4(capsA[1], capsA[0]);
    dB.setSub4(capsB[1], capsB[0]);
    ab = dA.dot3(dB);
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
    bb = dB.dot3(dB);
    aa = dA.dot3(dA);
    bd = dB.dot3(d);
    ad = dA.dot3(d);
    det = aa * bb - ab * ab;
    t = ad * bb - bd * ab;
    absDet = (hkReal)fabs(det);
    absAB = (hkReal)fabs(aa * bb);
    tol = 9.536743e-07f * (ab * ab + absAB);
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
    u = t * ab - bd;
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
    radiusSum = capsARadius + capsBRadius;
    maxDist = radiusSum + points[0].m_normal.w;
    pointA.setAddMul4(A[0], dA, t);
    pointB.setAddMul4(capsB[0], dB, u);
    diff.setSub4(pointA, pointB);
    m = (HK_REAL_EPSILON > maxDist) ? HK_REAL_EPSILON : maxDist;
    distSq = diff.lengthSquared3();
    if (distSq < m * m) {
        hkReal dist;
        hkVector4& normal = points[0].m_normal;
        points[0].m_normal = diff;
        if (distSq < HK_REAL_EPSILON) {
            ax = (hkReal)fabs(dA.x);
            ay = (hkReal)fabs(dA.y);
            az = (hkReal)fabs(dA.z);
            k = 0;
            i = 1;
            j = 2;
            if (ay < ax) {
                ax = ay;
                i = 0;
                k = 1;
            }
            if (az < ax) {
                j = k;
                k = 2;
            }
            normal(k) = 0.0f;
            normal.w = 0.0f;
            normal(i) = dA(j);
            normal(j) = -dA(i);
            hkReal lenSq = points[0].m_normal.lengthSquared3();
            hkReal inv = 0.0f;
            if (lenSq != inv) {
                inv = hkCollideCapsuleUtil_sqrtInvD(lenSq);
            }
            points[0].m_normal.mul4(inv);
            dist = 0.0f;
        } else {
            hkReal inv = hkCollideCapsuleUtil_sqrtInvD(distSq);
            dist = inv * distSq;
            points[0].m_normal.mul4(inv);
        }
        points[0].m_position.setAddMul4(pointA, points[0].m_normal, capsBRadius - dist);
        points[0].m_normal.w = dist - radiusSum;
    } else {
        hkReal inv = hkCollideCapsuleUtil_sqrtInvD(distSq);
        dist = inv * distSq;
        points[0].m_normal.x = diff.x * inv;
        points[0].m_normal.y = diff.y * inv;
        points[0].m_normal.z = diff.z * inv;
        points[0].m_normal.w = dist - radiusSum;
        return;
    }
    if (absDet > bb * (0.2f * aa)) {
        return;
    }
    {
        invAB = 1.0f / (aa * bb);
        invA = bb * invAB;
        invB = aa * invAB;
        projB = -bd;
        projA = ad;
        cp = points + 1;
        p = A[0];
        q = capsB[0];
        n = 0;
        mask = 10;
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
                {
                    radiusSum2 = capsARadius + capsBRadius;
                    maxD = radiusSum2 + cp->m_normal.w;
                    diff2.setSub4(p, q);
                    distSq2 = diff2.lengthSquared3();
                    if (distSq2 < maxD * maxD) {
                        dist2 = 1.0f / hkCollideCapsuleUtil_sqrtInvD(distSq2);
                        cp->m_normal = diff2;
                        if (distSq2 > HK_REAL_EPSILON) {
                            hkReal lenSq = cp->m_normal.lengthSquared3();
                            hkReal inv;
                            if (lenSq != 0.0f) {
                                inv = hkCollideCapsuleUtil_sqrtInvD(lenSq);
                            } else {
                                inv = 0.0f;
                            }
                            cp->m_normal.mul4(inv);
                        } else {
                            cp->m_normal = points[0].m_normal;
                        }
                        cp->m_position.setAddMul4(p, cp->m_normal, capsBRadius - dist2);
                        cp->m_normal.w = dist2 - radiusSum2;
                    }
                }
            }
        next:
            if (n == 1) {
                return;
            }
            p = A[1];
            q = capsB[1];
            dA.setNeg4(dA);
            dB.setNeg4(dB);
            projB = bb - projB - ab;
            projA = aa - projA - ab;
            mask = 5;
            cp++;
        }
    }
}

// hkContactPoint::setDistance: writes the w component of the normal (the contact distance).
void hkContactPoint::setDistance(hkReal distance) {
    m_normal.w = distance;
}

// TODO: clean up: draft (99.88): the perpendicular index i and the dA base swap r4/r6; `dist` is declared early
// only for its register.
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
        hkVector4& normal = cpoint.m_normal;
        hkReal ax = (hkReal)fabs(dA.x);
        hkReal ay = (hkReal)fabs(dA.y);
        hkReal az = (hkReal)fabs(dA.z);
        int k = 0;
        int i = 1;
        int j = 2;
        if (ay < ax) {
            ax = ay;
            i = 0;
            k = 1;
        }
        if (az < ax) {
            j = k;
            k = 2;
        }
        normal(k) = 0.0f;
        normal.w = 0.0f;
        normal(i) = dA(j);
        normal(j) = -dA(i);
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
// Compiled without inlining (every vector accessor is an out-of-line call). 98.9%: the float registers of
// triBRadius, the hoisted loop constants and the edge components are coloured in a different order.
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
                hkReal distSq = invLen2 * (c * c);
                hkReal maxD = radiusSum + points->getDistance();
                if (distSq < maxD * maxD) {
                    hkReal f = (dj * projectedPoint[0](j) + dw * projectedPoint[0](3)) * -invLen2;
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
                const hkVector4& c = capsAPoints[i];
                hkVector4& p = projectedPoint[i];
                points->getPosition().setAddMul4(c, triangleNormal, -triBRadius - p(3));
                points->getSeparatingNormal().setNeg4(triangleNormal);
                points->setDistance(-p(3) - radiusSum);
            } else {
                const hkVector4& c = capsAPoints[i];
                hkVector4& p = projectedPoint[i];
                points->getPosition().setAddMul4(c, triangleNormal, triBRadius - p(3));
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

// TODO: clean up: draft (65.6): the target keeps the column 0 stores of rot(1,0)/rot(2,0) before the transposition
// overwrites them (ours drops them as dead), loads all cache scalars up front and colours the registers differently.
// The scaling of each edge right before its cross product only helps the schedule.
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
    normalOut.setMul4(cache.m_invNormalLen, normal);
    normal = normalOut;
    hkMatrix3& rot = planeEquationsOut.m_rotation;
    e0.mul4(cache.m_invEdgeLen[0]);
    rot.getColumn(0).setCross(e0, normal);
    e1.mul4(cache.m_invEdgeLen[1]);
    rot.getColumn(1).setCross(e1, normal);
    e2.mul4(cache.m_invEdgeLen[2]);
    rot.getColumn(2).setCross(e2, normal);
    hkCollideCapsuleUtil_transpose3(rot);
    rot(3, 0) = normalOut.x;
    rot(3, 1) = normalOut.y;
    rot(3, 2) = normalOut.z;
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

// The dot products are evaluated in this order on purpose (det inline in the fabs for its register).
// Closest points of the segments a + t*dA and b + u*dB (t, u in [0, 1]). The flags tell which end clamped the
// result: 1 / 2 for t = 1 / 0, 4 / 8 for u = 1 / 0.
int hkCollideTriangleUtil::closestLineSegLineSeg(const hkVector4& a, const hkVector4& dA, const hkVector4& b,
                                                 const hkVector4& dB, ClosestLineSegLineSegResult& result) {
    hkVector4 d;
    d.setSub4(b, a);
    hkReal ab = dA.dot3(dB);
    hkReal ad = dA.dot3(d);
    hkReal bd = dB.dot3(d);
    hkReal aa = dA.dot3(dA);
    hkReal bb = dB.dot3(dB);
    hkReal t = ad * bb - bd * ab;
    hkReal absDet = (hkReal)__fabs(aa * bb - ab * ab);
    int flags;
    if (t * absDet >= absDet * absDet) {
        t = 1.0f;
        flags = 1;
    } else if (t <= 0.0f) {
        t = 0.0f;
        flags = 2;
    } else if (absDet > 9.536743e-07f * (aa * bb + ab * ab)) {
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
    result.m_closestPointA.setAddMul4(a, dA, t);
    hkVector4 pointB;
    pointB.setAddMul4(b, dB, u);
    result.m_closestAminusClosestB.setSub4(result.m_closestPointA, pointB);
    result.m_distanceSquared = result.m_closestAminusClosestB.lengthSquared3();
    return flags;
}

// Closest point on the segment a..b to p. The parameter is the projection of (p - a) on (b - a).
int hkCollideTriangleUtil::closestPointLineSeg(const hkVector4& p, const hkVector4& a, const hkVector4& b, hkVector4& out) {
    hkVector4 ap;
    hkVector4 ab;
    ap.setSub4(p, a);
    ab.setSub4(b, a);
    hkReal dot = ab.dot3(ap);
    hkReal lenSq = ab.lengthSquared3();
    if (dot <= 0.0f) {
        out = a;
        return 8;
    }
    if (dot >= lenSq) {
        out.setAdd4(a, ab);
        return 4;
    }
    out.setAddMul4(a, ab, dot / lenSq);
    return 0;
}

// TODO: clean up, give variables real names
namespace jj_8032448C {
#pragma fp_contract on
struct V { float x,y,z,w; } __attribute__((aligned(16)));
struct M {
    V a,b,c,d;
    M() {}
    M(const M& o) { *this = o; }
    M& operator=(const M& o) {
        a.x=o.a.x; a.y=o.a.y; a.z=o.a.z; a.w=o.a.w;
        b.x=o.b.x; b.y=o.b.y; b.z=o.b.z; b.w=o.b.w;
        c.x=o.c.x; c.y=o.c.y; c.z=o.c.z; c.w=o.c.w;
        d.x=o.d.x; d.y=o.d.y; d.z=o.d.z; d.w=o.d.w;
        return *this;
    }
};
extern "C" void fn_8032448C(const M* mat, const float* in, int count, float* out) {
    M n;
    M m = *mat;
    n = m;
    for (int i = 0; i < count; ++i) {
        int j = i * 4;
        float* dst = out + j;
        const float* src = in + j;
        float z = src[2], y = src[1], x = src[0];
        dst[0] = n.d.x + (x*n.a.x + y*n.b.x + z*n.c.x);
        dst[1] = n.d.y + (x*n.a.y + y*n.b.y + z*n.c.y);
        dst[2] = n.d.z + (x*n.a.z + y*n.b.z + z*n.c.z);
        dst[3] = n.d.w + (x*n.a.w + y*n.b.w + z*n.c.w);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_803249DC {
#pragma fp_contract on

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct V3 { f32 x, y, z; };

extern const f32 lbl_805A47C8;
extern const f32 lbl_805A47CC;

static inline f32 dot3(const V4& a, const V4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern "C" void fn_803249DC(const V4* p, const V4* a, const V4* b, const V4* c, V3* out) {
    V4 cb;
    V4 ab;
    ab.x = a->x - b->x;
    ab.y = a->y - b->y;
    ab.z = a->z - b->z;
    ab.w = a->w - b->w;
    cb.x = c->x - b->x;
    cb.y = c->y - b->y;
    cb.z = c->z - b->z;
    cb.w = c->w - b->w;

    f32 aa = dot3(ab, ab);
    f32 cc = dot3(cb, cb);
    f32 ac = dot3(cb, ab);
    f32 det = aa * cc;
    f32 acac = ac * ac;
    det = det - acac;

    if (det > lbl_805A47C8) {
        f32 inv = lbl_805A47CC / det;
        V4 bp;
        bp.x = b->x - p->x;
        bp.y = b->y - p->y;
        bp.z = b->z - p->z;
        bp.w = b->w - p->w;
        f32 w0 = dot3(bp, ab);
        f32 w1 = dot3(bp, cb);
        f32 s = w1 * ac - cc * w0;
        f32 t = w0 * ac - aa * w1;
        det = det - s;
        det = det - t;
        out->x = inv * s;
        out->z = inv * t;
        out->y = inv * det;
        return;
    }

    V4 ca;
    ca.x = a->x - c->x;
    ca.y = a->y - c->y;
    ca.z = a->z - c->z;
    ca.w = a->w - c->w;
    f32 dd = dot3(ca, ca);

    if (aa >= cc) {
        if (dd >= aa) {
            out->y = lbl_805A47C8;
            if (dd > lbl_805A47C8) {
                V4 pc;
                pc.x = p->x - c->x;
                pc.y = p->y - c->y;
                pc.z = p->z - c->z;
                pc.w = p->w - c->w;
                f32 t = dot3(pc, ca) / dd;
                out->x = t;
                out->z = lbl_805A47CC - t;
            } else {
                out->x = lbl_805A47C8;
                out->z = out->x;
            }
        } else {
            V4 pb;
            pb.x = p->x - b->x;
            pb.y = p->y - b->y;
            pb.z = p->z - b->z;
            pb.w = p->w - b->w;
            out->z = lbl_805A47C8;
            f32 t = dot3(pb, ab) / aa;
            out->x = t;
            out->y = lbl_805A47CC - t;
        }
        return;
    }

    if (dd >= cc) {
        V4 pc;
        pc.x = p->x - c->x;
        pc.y = p->y - c->y;
        pc.z = p->z - c->z;
        pc.w = p->w - c->w;
        out->y = lbl_805A47C8;
        f32 t = dot3(pc, ca) / dd;
        out->x = t;
        out->z = lbl_805A47CC - t;
    } else {
        V4 pb;
        pb.x = p->x - b->x;
        pb.y = p->y - b->y;
        pb.z = p->z - b->z;
        pb.w = p->w - b->w;
        out->x = lbl_805A47C8;
        f32 t = dot3(pb, cb) / cc;
        out->z = t;
        out->y = lbl_805A47CC - t;
    }
}
}


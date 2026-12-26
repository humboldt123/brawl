#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector4.h>

// Closest-distance result of hkGsk::convertFeatureToClosestDistance. HYPOTHESIS: names from what is written
// (the plane as normal and distance, a point on the closest feature and a weight 1, 0 or 0.5).
struct hkGskClosestDistance {
    hkVector4 m_normal;   // 0x00
    hkVector4 m_position; // 0x10
    hkReal m_distance;    // 0x20
    hkReal m_weight;      // 0x24
};

// GJK / separating-axis solver state (map name hkGsk). Only the members touched by the functions recovered so far are
// named; the object size and the rest of the layout are not known yet.
#include <havok/hkGskCache.h>
struct hkConvexShape;
struct hkTransform;

// Input of hkGsk::getClosestPoint. HYPOTHESIS: the names.
struct hkGskClosestPointInput {
    const hkTransform* m_aTb;        // 0x00 B in A's space
    const hkTransform* m_transformA; // 0x04
    const hkConvexShape* m_shapeA;   // 0x08
    const hkConvexShape* m_shapeB;   // 0x0C
    hkSimdReal m_tolerance;          // 0x10
};

// A vertex of a convex shape: the position with the vertex id in the w word (map name hkCdVertex; its generated
// operator= is out of line in hkGsk.o). HYPOTHESIS: the base class and the accessor name.
struct hkCdVertex : hkVector4 {
    int getId() const { return *(const int*)&w; }
};

struct hkGsk {
    int m_dimA;    // 0x00 HYPOTHESIS: number of simplex vertices on body A (1: the closest feature is a vertex of A)
    int m_dimB;    // 0x04 HYPOTHESIS: the same for body B
    int unk8;      // 0x08 copied from the cache's unkA
    int unkC;      // 0x0C copied from the cache's unkB
    u8 unk10; // 0x10 cleared by the constructor
    // BYTES: mutable (some member of hkGsk is: its const members keep their loads after stores to the outputs).
    // HYPOTHESIS: this one.
    mutable int unk14; // 0x14 HYPOTHESIS: feature-change flag, written by setFeatureChange
    // The simplex vertices fetched from the shapes and two more vector arrays (hkGskBaseAgent's getPenetrations
    // constructs four arrays of four vectors from 0x20 to 0x120). HYPOTHESIS: the names, and the 0x60 bytes after
    // them (the object is 0x180 bytes in staticGetPenetrations' frame).
    hkCdVertex m_verticesA[4]; // 0x20
    hkVector4 unk60[4];        // 0x60
    hkVector4 unkA0[4];        // 0xA0
    hkCdVertex m_verticesB[4]; // 0xE0
    u8 unk120[0x60];           // 0x120

    // BYTES: inline (hkGskBaseAgent::staticGetPenetrations inlines it). The out-of-line copy in hkContinuousGsk.o
    // comes from a call there that is not inlined (hk4dGskCollideCalcToi, not written yet), so until that caller
    // exists hkContinuousGsk.cpp defines the constructor out of line itself.
    // TODO: clean up: drop HK_GSK_OUTLINE_CTOR once hk4dGskCollideCalcToi is written.
#ifdef HK_GSK_OUTLINE_CTOR
    hkGsk() __attribute__((never_inline));
#else
    hkGsk() : unk10(0) {}
#endif

    // Takes the simplex of the cache and fetches its vertices from the two shapes (A's at 0x20, B's at 0xE0).
    void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkGskCache& cache);
    hkCdVertex* verticesA() { return m_verticesA; }
    hkCdVertex* verticesB() { return m_verticesB; }

    void setFeatureChange(int value);
    // Turns the separating plane of the closest feature into a closest-distance result (see the .cpp).
    void convertFeatureToClosestDistance(const hkVector4& plane, hkGskClosestDistance& out) const;
    // Vector stored at a byte offset of the solver state (the vertex arrays are not laid out yet).
    const hkVector4& vectorAt(int offset) const { return *(const hkVector4*)((const char*)this + offset); }
    hkVector4& vectorAt(int offset) { return *(hkVector4*)((char*)this + offset); }
    // HYPOTHESIS: exports the cache when the feature-change flag is set (tail call to exitAndExportCacheImpl).
    void checkForChangesAndUpdateCache(void* arg);
    // HYPOTHESIS: argument not identified; passed through unchanged by checkForChangesAndUpdateCache.
    void exitAndExportCacheImpl(void* arg);
    // Runs the solver from the simplex: separatingNormal becomes the plane from B to A (A's space, w the distance).
    // Returns 0 on success, 4 when the bodies overlap and the solver may not handle the penetration (unk10).
    int getClosestFeature(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb,
                          hkVector4& separatingNormal);
    // The separating normal in world space (w the distance between the surfaces) and the closest point on A in world
    // space, from the simplex of the cache; fails when the surfaces are further apart than the tolerance.
    static hkResult getClosestPoint(const hkGskClosestPointInput& input, hkGskCache& cache, hkVector4& normal,
                                    hkVector4& pointOnA);
    // The steps of getClosestFeature (map names; see the .cpp). HYPOTHESIS: the parameter names.
    int reduceDimension();
    void handlePenetration(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb);
    int checkTriangleBoundaries(const hkVector4& point, hkVector4* triangle, int flag);
    int processEdgeTriangle(hkVector4* edge, hkVector4* triangle, int* dimEdge, int* dimTriangle, const hkBool& flag,
                            int sign);
    // Drops the vertices of the simplex triangles that the closest feature does not need (map name).
    void reduceDimensionExtended();
};

// The contact of the closest feature pair of a simplex (map name; see hkGsk.cpp). HYPOTHESIS: the parameter names.
void hkGskRecalcContactInternal(hkVector4* verticesA, hkVector4* verticesB, int dimA, int dimB, const hkVector4& plane,
                                hkVector4& position, hkVector4& normal);

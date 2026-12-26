#pragma once

#include <StaticAssert.h>
#include <havok/hkArray.h>
#include <havok/hkVector4.h>
#include <nw4r/math/math_types.h>

struct ph2ndaryLine;

// HYPOTHESIS: owned link object of a line; its first word is the parent line (setLocalSpace reads the parent's
// local matrix through it, the destructor deletes the link only when that word is null).
struct phOwnedBlock {
    phOwnedBlock(ph2ndaryLine* parent, ph2ndaryLine* child, const nw4r::math::VEC3& a, f32 b, const nw4r::math::VEC3& c,
                 const nw4r::math::VEC3& d, f32 e, f32 f, f32 g, f32 h)
        : m_parent(parent), m_child(child), unk08(a), unk14(b), unk18(c), unk24(d), unk30(e), unk34(f), unk38(g), unk3C(h) {}
    ~phOwnedBlock() {} // HYPOTHESIS: inline destructor (the delete keeps its own null check)
    ph2ndaryLine* m_parent;      // 0x00
    ph2ndaryLine* m_child;       // 0x04, the line that owns the link
    // Constraint space of the parent, copied from the ragdoll constraint data by ph2ndaryContainer.
    nw4r::math::VEC3 unk08;      // 0x08, twist axis (frame B, column 0)
    f32 unk14;                   // 0x14, hkRagdollConstraintData::m_unk11C
    nw4r::math::VEC3 unk18;      // 0x18, plane axis (frame B, column 1)
    nw4r::math::VEC3 unk24;      // 0x24, the plane axis reversed
    f32 unk30;                   // 0x30, hkRagdollConstraintData::m_unk130
    f32 unk34;                   // 0x34, hkRagdollConstraintData::m_unk12C
    f32 unk38;                   // 0x38
    f32 unk3C;                   // 0x3C
};

// Secondary line constraint (a chain of nodes driven by the 2ndary controller). Only the members touched by
// the destructor and the matrix updates are recovered so far; the rest of the layout is unknown.
struct ph2ndaryLine {
    ph2ndaryLine();   // inline, defined in ph_2ndary_container.cpp
    ~ph2ndaryLine();

    void updateMatrixForMyPosture();
    void updateMatrixForMotion(const nw4r::math::MTX34* mtx);
    void updateMatrix(const nw4r::math::MTX34* mtx, nw4r::math::VEC3* tip, nw4r::math::VEC3* root);

    int unk00;                      // 0x00, -1 at construction, 0 for a line made from a capsule, 1 for any other body
    nw4r::math::VEC3 unk04;         // 0x04, tip position at construction
    nw4r::math::VEC3 unk10;         // 0x10, root position at construction
    nw4r::math::VEC3 unk1C;         // 0x1C, tip position written by updateMatrixForMotion
    nw4r::math::VEC3 unk28;         // 0x28, root position written by updateMatrixForMotion
    nw4r::math::VEC3 unk34;         // 0x34, tip position written by updateMatrixForMyPosture
    nw4r::math::VEC3 unk40;         // 0x40, root position written by updateMatrixForMyPosture
    nw4r::math::VEC3 unk4C;         // 0x4C, HYPOTHESIS: previous tip position (the jj Node view in ph_2ndary_world.cpp)
    nw4r::math::VEC3 unk58;         // 0x58, HYPOTHESIS: previous root position (checkCollisionHit's lower bound)
    u8 unk64[0x70 - 0x64];          // 0x64
    nw4r::math::VEC3 unk70;         // 0x70, scale of the line (ph2ndaryMain copies the weapon scale here)
    f32 unk7C;                      // 0x7C, radius of the rigid body's convex shape
    f32 unk80;                      // 0x80, offset of the tip along the local x axis
    f32 unk84;                      // 0x84, tip-to-root distance written by the matrix updates
    f32 unk88;                      // 0x88, unscaled length: ph2ndaryMain sets unk80 and unk84 to it times unk70.y
    u8 unk8C[0x90 - 0x8C];          // 0x8C
    char m_nodeName[0xB0 - 0x90];   // 0x90, model node name: the rigid body's name without its first 8 characters
    f32 unkB0;                      // 0xB0, mass of the rigid body; 0.0f marks a line that initCallBack records
    f32 unkB4;                      // 0xB4, restitution of the rigid body
    f32 unkB8;                      // 0xB8, friction of the rigid body
    f32 unkBC;                      // 0xBC
    hkVector4 unkC0;                // 0xC0, centre of mass of the rigid body
    f32 unkD0;                      // 0xD0, diagonal of the inertia tensor of the rigid body
    f32 unkD4;                      // 0xD4
    f32 unkD8;                      // 0xD8
    nw4r::math::MTX34 unkDC;        // 0xDC, own posture matrix used by updateMatrixForMyPosture
    nw4r::math::MTX34 unk10C;       // 0x10C, posture relative to the parent line (operationExecuteSleepCreateLocalSpace)
    nw4r::math::MTX34 unk13C;       // 0x13C, node matrix of the animation (ph2ndaryMain, setLocalSpace)
    nw4r::math::MTX34 unk16C;       // 0x16C, matrix relative to the previous line (setWeaponFallWire)
    u8 unk19C[0x1A0 - 0x19C];       // 0x19C
    u32 m_id;                       // 0x1A0, line id matched by setAwake
    f32 unk1A4;                     // 0x1A4, 1.0f at construction
    u8 unk1A8;                      // 0x1A8 HYPOTHESIS: flag read by ph2ndaryController::initCallBack
    u8 unk1A9[0x1AC - 0x1A9];       // 0x1A9
    nw4r::math::VEC3 unk1AC;        // 0x1AC, first vertex of a massless body's shape
    nw4r::math::VEC3 unk1B8;        // 0x1B8
    u8 m_winding;                   // 0x1C4, cleared by ph2ndaryController::resetWinding
    u8 unk1C5[0x1C8 - 0x1C5];       // 0x1C5
    nw4r::math::VEC3 unk1C8;        // 0x1C8, cleared by set2ndLineInertia (HYPOTHESIS: vector)
    f32 unk1D4;                     // 0x1D4, set by set2ndLineInertiaValue (HYPOTHESIS: float)
    nw4r::math::VEC3 unk1D8;        // 0x1D8, cleared by set2ndLineInertia (HYPOTHESIS: vector)
    f32 unk1E4;                     // 0x1E4, set by set2ndLineInertiaValue (HYPOTHESIS: float)
    f32 unk1E8;                     // 0x1E8, set by set2ndLineInertiaValue (HYPOTHESIS: float)
    f32 unk1EC;                     // 0x1EC, vertical offset per frame, changed by getSamusRandomAccel (lastNodeMove)
    int unk1F0;                     // 0x1F0, compared with 0x65/0x67/0x69 by ph2ndary2Controller::get2ndaryUndispNode
    u8 unk1F4;                      // 0x1F4, cleared for the mantle and hair nodes (ph2ndaryContainer)
    u8 unk1F5;                      // 0x1F5
    u8 unk1F6;                      // 0x1F6, cleared for the RBndn and LBndn nodes (ph2ndaryContainer)
    u8 unk1F7;                      // 0x1F7
    phOwnedBlock* m_block;          // 0x1F8 HYPOTHESIS: owned object, deleted when its first word is 0
    hkArray<phOwnedBlock*> m_array; // 0x1FC, links to the lines that hang on this one (ph2ndaryContainer)
};
static_assert(sizeof(ph2ndaryLine) == 0x210, "ph2ndaryLine size");

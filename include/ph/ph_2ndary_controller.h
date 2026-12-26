#pragma once

#include <havok/hkArray.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>
#include <types.h>

namespace nw4r {
namespace g3d {
class ScnMdl;
}
}

class ph2ndaryWorld;
class ph2ndaryLine;


// Weapon / secondary-physics controller (main.dol map class ph2ndaryController).
// Object size 0xF4, created by phInterface::get2ndaryController.
class ph2ndaryController {
public:
    ph2ndaryController(void* owner, int a, int b);
    ~ph2ndaryController();

    // HYPOTHESIS: the parameter meanings of both come from the registers and the calls in soPhysicsModuleImpl.
    // TODO: clean up, matrices and scnMdl are the two pointers of ph2ndaryMain; soPhysicsModuleImpl passes them as ints.
    void calacCallBackTimingCFor2ndary(int matrices, int scnMdl, int divisor, int a);
    // One frame of the secondary motion: takes the node matrices over, moves the lines and writes them back.
    void ph2ndaryMain(nw4r::math::MTX34* matrices, nw4r::g3d::ScnMdl* scnMdl, int a, u8 useOther, int otherId, int divisor);
    int get2ndaryLastNode(u32* nodes, nw4r::g3d::ResMdl resMdl);
    void setUndispNode(nw4r::g3d::ScnMdl* scnMdl);
    int get2ndaryUndispNode(u32* nodes, nw4r::g3d::ResMdl resMdl);
    int getWeaponLineCount();
    u32 getWeaponStartID(int index);
    void setLastVelocity(const Vec3f* velocity, int lineIndex, u8 a); // HYPOTHESIS: parameter types
    void setWeaponType(int type); // HYPOTHESIS: int parameter
    void set2Vector(const Vec3f* first, const Vec3f* second); // HYPOTHESIS: pointer parameters
    // Adds power to line index and, scaled by each line's inertia factor (unk1D4) step by step, to the lines before it
    // and after it.
    void setPower(int index, const nw4r::math::VEC3* power);
    // Lays the weapon lines out straight along the first line's direction (each line at its own length from the
    // previous one) and rebuilds their matrices; then all lines count as active.
    void setWeaponFallWire();
    // Places the lines between the two set2Vector points; a non-zero argument also turns the first line towards the
    // second point. HYPOTHESIS: int parameter (the map gives none; callers pass 0 or 1).
    void pos2MoveSub(int turnFirst);
    void pos2MoveSub2(int turnFirst);
    // Bends the active lines into an arc between the two set2Vector points (pos2MoveSub when they are too short).
    void pos2Connect();
    // Pays the lines out along m_lastVelocity from the last node (unk43 counts them), or moves them all while winding.
    void lastNodeMove();
    void resetWinding();
    void setAwake(bool awake, u32 lineId); // HYPOTHESIS: parameter types
    void setSleep(bool sleep);
    bool isHitCollisionLastNode2Pos(u32 mask);
    void processDefault();
    void draw();
    void setLastNodeHit(nw4r::math::MTX34* matrices, nw4r::g3d::ResMdl resMdl); // HYPOTHESIS: parameter types
    void call1Line(nw4r::math::MTX34* matrices, nw4r::g3d::ResMdl resMdl, int first, int divisor); // HYPOTHESIS: parameter types
    void initCallBack(const nw4r::math::MTX34* matrices, nw4r::g3d::ResMdl resMdl); // HYPOTHESIS: parameter types
    void initNode(nw4r::math::MTX34* matrices, nw4r::g3d::ResMdl resMdl); // HYPOTHESIS: parameter types
    bool applyFeedback(f32 scale, int a, nw4r::g3d::ResMdl resMdl, Vec3f* position); // HYPOTHESIS: parameter types

    hkArray<ph2ndaryLine*> m_lines;   // 0x00 (data, count, capacity)
    u8 unk0C;                         // 0x0C
    u8 unk0D;                         // 0x0D, read by setAwake
    u8 unk0E;                         // 0x0E
    u8 unk0F;                         // 0x0F
    u8 unk10;                         // 0x10 HYPOTHESIS: cleared by the constructor
    u8 unk11;                         // 0x11 HYPOTHESIS
    u8 unk12[2];                      // 0x12
    f32 unk14;                        // 0x14 HYPOTHESIS: 0.0f at construction
    f32 unk18;                        // 0x18 HYPOTHESIS: 1.0f at construction
    int unk1C;                        // 0x1C HYPOTHESIS
    u8 unk20;                         // 0x20, latched from a global flag by setLastVelocity
    u8 unk21[3];                      // 0x21
    int unk24;                        // 0x24, id returned by ph2ndaryWorld::addConstraintArray (HYPOTHESIS)
    int unk28;                        // 0x28 HYPOTHESIS: third constructor argument
    int unk2C;                        // 0x2C HYPOTHESIS: -1 at construction
    int unk30;                        // 0x30, last line index
    int unk34;                        // 0x34 HYPOTHESIS
    int unk38;                        // 0x38 HYPOTHESIS: second constructor argument
    f32 m_gravity;                    // 0x3C, set by soPhysicsModuleImpl::set2ndGravity
    u8 m_active;                      // 0x40, weapon type (set to 1 by the owner)
    u8 unk41;                         // 0x41
    u8 unk42;                         // 0x42
    u8 unk43;                         // 0x43, line count limit
    Vec3f m_lastVelocity;             // 0x44
    f32 unk50;                        // 0x50
    u8 unk54;                         // 0x54
    u8 unk55;                         // 0x55
    u8 unk56;                         // 0x56
    u8 unk57;                         // 0x57
    u8 unk58;                         // 0x58
    u8 unk59;                         // 0x59
    u8 unk5A;                         // 0x5A
    u8 unk5B;                         // 0x5B
    u8 m_winding;                     // 0x5C, cleared by resetWinding
    u8 unk5D;                         // 0x5D
    u8 unk5E;                         // 0x5E HYPOTHESIS
    u8 unk5F;                         // 0x5F
    f32 unk60;                        // 0x60 HYPOTHESIS
    u8 unk64;                         // 0x64, set by set2ndLineInertia
    u8 m_waver;                       // 0x65, set by soPhysicsModuleImpl::set2ndBothWaver
    u8 unk66[0x68 - 0x66];            // 0x66
    Mtx m_vectorMtx1;                 // 0x68, set by set2Vector
    Mtx m_vectorMtx2;                 // 0x98, set by set2Vector
    u8 m_sleep;                       // 0xC8
    u8 unkC9;                         // 0xC9
    u8 m_awake;                       // 0xCA
    u8 unkCB;                         // 0xCB
    hkArray<int> unkCC;               // 0xCC HYPOTHESIS: indices of lines recorded by initCallBack
    hkArray<u8> m_sleepFlags;         // 0xD8, one flag per entry
    int m_awakeIndex;                 // 0xE4, index of the line awakened by setAwake
    u8 unkE8;                         // 0xE8
#ifdef SO_PHYSICS_MODULE_IMPL_UNIT
    bool unkE9;                       // 0xE9
#else
    u8 unkE9;                         // 0xE9
#endif
    u8 unkEA[0xEC - 0xEA];            // 0xEA
    u32 m_flags;                      // 0xEC
    f32 m_weaponScale;                // 0xF0, set by soPhysicsModuleImpl::set2ndWeaponScale
};
static_assert(sizeof(ph2ndaryController) == 0xF4, "ph2ndaryController size");

// Pair wrapper (main.dol map class ph2ndary2Controller). Object size 0x0C.
class ph2ndary2Controller {
public:
    ph2ndary2Controller(void* a, void* b);
    ~ph2ndary2Controller();

    bool isHitCollisionLastNode2Pos();
    int get2ndaryLastNode(u32* nodes, nw4r::g3d::ResMdl resMdl);
    void setUndispNode(nw4r::g3d::ScnMdl* scnMdl);
    int get2ndaryUndispNode(u32* nodes, nw4r::g3d::ResMdl resMdl);
    int get2ndaryUndispNodeSamus(ph2ndaryController* controller, int index, int count, u32* nodes,
                                 nw4r::g3d::ResMdl resMdl);
    bool applyFeedback(f32 scale, int a, nw4r::g3d::ResMdl resMdl, Vec3f* position); // HYPOTHESIS: parameter types

    ph2ndaryController* m_controller[2];   // 0x00, 0x04
    u8 unk08[3];                           // 0x08..0x0A
};

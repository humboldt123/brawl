#pragma once

#include <havok/hkArray.h>
#include <types.h>

class Vec2f;
class clSegment2D;
class gfArea;
class grCollCollection;
struct ph2ndaryLine;
namespace nw4r {
namespace math {
struct VEC3;
struct MTX34;
}
}

// Secondary-motion world (map class ph2ndaryWorld). Offsets come from the asm of
// src/sora/ph/ph_2ndary_world.cpp. Field names are HYPOTHESIS; unkNN marks fields not yet seen in the asm.
class ph2ndaryWorld {
public:
    ph2ndaryWorld();
    ~ph2ndaryWorld();
    // One entry of the constraint list: kind byte, owning pointer and an id.
    struct ConstraintEntry {
        u8 kind;   // 0x00
        void* ptr; // 0x04
        s32 id;    // 0x08
    };

    // HYPOTHESIS: body of one wind area record (the kind halfword is compared against 12 and 13).
    struct WindEntry {
        u16 m_kind;        // 0x00, 13 with m_angle 361 blows away from the area centre (getNodeWindArray)
        u8 _02[2];         // 0x02
        f32 m_strength;    // 0x04
        f32 m_angle;       // 0x08, degrees (361: radial)
        f32 m_period;      // 0x0C, gust period in frames (HYPOTHESIS: 1000 / 300 / 120.01 mean steady wind)
        f32 m_gust;        // 0x10, gust strength (HYPOTHESIS)
        f32 m_radialScale; // 0x14, added strength per unit of distance from the centre (radial wind)
        u8 _18[4];         // 0x18
        s32 m_turbulence;  // 0x1C, 0..100 (HYPOTHESIS: percent of random variation)
    };
    // HYPOTHESIS: one record of the stage wind table (stride 0x24).
    struct WindElement {
        u32 m_id;          // 0x00
        WindEntry m_entry; // 0x04
    };

    // Returns the id of the new entry, or -1 when ptr is already in the list.
    s32 addConstraintArray(void* ptr, const u8* kind);
    void removeConstraintArray(void* ptr);
    f32 getSamusRandomAccel(f32 a, f32 b, f32 c);
    // HYPOTHESIS: parameter types from the register use.
    void getWindArray();
    // Adds the wind of the wind areas around the line's root to its tip position, unless the strongest wind is zero.
    void setNodeWindArray(ph2ndaryLine* line);
    // True when the segment from the line's root (raised by 1) down to its tip crosses a collision line of the
    // collection whose sides are selected by mode (1: left/right walls, 2: floors, 4: ceilings); hitPos gets the crossing.
    s32 checkCollisionHit(ph2ndaryLine* line, u8 mode, Vec2f* hitPos);
    // Moves the line after to (to + 1) by the offset between the tip positions of lines to and from: its matrix and
    // positions become those of the line after from, shifted by that offset (map name: same zelda).
    // BYTES: the original keeps it out of line in operationExecute (same file); this form is auto-inlined otherwise.
    void sameZelda(int from, int to, hkArray<ph2ndaryLine*>* lines) __attribute__((never_inline));
    // HYPOTHESIS: returns the strength of area's wind (entry) at line and writes its vector to wind; not decompiled.
    f32 getNodeWindArray(ph2ndaryLine* line, gfArea* area, WindEntry* entry, nw4r::math::VEC3* wind);
    u32 isCollisionBetweenPoints(const Vec2f* from, const Vec2f* to);
    // HYPOTHESIS: crossings of the circle swept by move (centre move->m_p1Pos through move->m_p0Pos) with the
    // vertical / horizontal line through seg; returned by value, defined in ph_2ndary_world.cpp.
    struct CorrectResult;
    CorrectResult correctCollisionVertical(const clSegment2D* seg, const clSegment2D* move);
    CorrectResult correctCollisionLevel(const clSegment2D* seg, const clSegment2D* move);
    // Same for a sloped seg: crossings of that circle with the line through seg, each flagged when it lies in seg's box.
    CorrectResult correctCollisionSlope(const clSegment2D* seg, const clSegment2D* move);
    // HYPOTHESIS: argument types inferred from forwarding and gravity register use.
    void operationAwakeExecute(ph2ndaryLine* line, ph2ndaryLine* body, const f32* gravity,
                               int flag1, int flag2, int flag3, int flag4,
                               u8 flag5, u8 flag6, u8 flag7, u8 flag8,
                               u8 flag9, int index, u8 flag10, u8 flag11);
    // Poses the sleeping line and the lines below it from matrix; a non-zero createLocalSpace first stores their
    // postures relative to their parent lines. HYPOTHESIS: parameter types.
    void operationExecuteSleep(ph2ndaryLine* line, const nw4r::math::MTX34* matrix, int createLocalSpace);
    void operationExecuteSleepCreateLocalSpace(ph2ndaryLine* line);
    void operationExecuteSleepRestructuring(ph2ndaryLine* line, nw4r::math::MTX34 matrix);
    // Swings a weapon line to the gravity direction, then its children; always returns 0.
    int operationGravityWeapon(ph2ndaryLine* line);
    // HYPOTHESIS: argument types inferred from register use and recursive calls.
    int operationGravity(ph2ndaryLine* line, ph2ndaryLine* body, const f32* gravity,
                         int flag1, int flag2, int flag3, int flag4,
                         u8 flag5, u8 flag6, u8 flag7, u8 flag8);

    hkArray<ConstraintEntry> m_constraints; // 0x00: data, size and capacity word
    union {
        u8 unk0C[0x48 - 0x0C];
        struct {
            s32 unkC;
            grCollCollection* unk10;
            u8 unk14;
            WindEntry* unk18;
            gfArea* unk1C;
            // HYPOTHESIS: four-byte array elements; only base storage is exposed.
            hkArrayBase unk20;
            hkArrayBase unk2C;
            u8 unk38;
            u8 unk39;
            u8 unk3A;
            u8 unk3B;
            u8 unk3C;
            u8 unk3D;
            u32 unk40;
            f32 unk44;
        };
    };
    f32 m_unk48;                          // 0x48, scale used by getSamusRandomAccel (HYPOTHESIS: a random-accel factor)
    union {
        u8 unk4C[0x6C - 0x4C];
        struct {
            u32 unk4CValue;
            u8 unk50;
            u32 unk54;
            f32 unk58;
            u32 unk5C;
            u32 unk60;
            u32 unk64;
            u8 unk68;
        };
    };
    s32 m_nextId;                         // 0x6C, id given to the next constraint
};

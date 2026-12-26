#pragma once

// Local shadow of BrawlHeaders' ec/ec_trace.h: adds the members ec_trace.cpp works on and the texture parameter's type.
#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <nw4r/g3d/g3d_restex.h>
#include <revolution/GX.h>
#include <types.h>

// HYPOTHESIS: one trace segment, a pair of points.
struct tag_TraceBuf {
    Vec3f a;
    Vec3f b;
};

struct ecTrace {
    tag_TraceBuf* unk0; // HYPOTHESIS: ring buffer of the trace's segments (unk8 elements)
    Vec3f* unk4;        // HYPOTHESIS: the direction of the node at each segment (tube traces only)
    u16 unk8; // HYPOTHESIS: number of segments the buffers hold
    u16 unkA; // HYPOTHESIS: number of segments recorded so far
    u16 unkC; // HYPOTHESIS: index of the newest point
    u8 unkE;
    u8 unkF;
    u32 unk10;
    f32 unk14;
    f32 unk18;
    ecTrace* m_prev;
    ecTrace* m_next;
    u32 m_id;
    u32 unk28;
    u32 unk2C;
    union { s32 unk30; GXColor unk30Color; }; // HYPOTHESIS: trace colors
    union { s32 unk34; GXColor unk34Color; };
    union { s32 unk38; GXColor unk38Color; };
    union { s32 unk3C; GXColor unk3CColor; };
    nw4r::g3d::ResTex unk40;
    u32 unk44;
    u16 unk48;
    u16 unk4A;
    Vec3f unk4C;
    Vec3f unk58;
    Vec3f unk64;
    u8 unk70; // HYPOTHESIS: also the number of sides of the tube draw_tube builds (read unsigned there)
    u8 unk71[0x3];
    f32 unk74; // HYPOTHESIS: texture width of the tube (split evenly between the sides)
    f32 unk78;
    u32 unk7C;
    u32 unk80;

    ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6);
    ecTrace(u32 p1, const nw4r::g3d::ResTex& p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7);
    ~ecTrace();
    bool init();
    void end(u32 p1, u32 p2);
    void pause(bool paused);
    bool update_just();
    void renderXlu();
    inline void endInline(u32 p1, u32 p2);
    void update_odd(f32 p1);
    void set_vtx(const Vec3f* pos1, const Vec3f* pos2, f32 frame, f32 len, f32 texV0, f32 texV1);
    void make_vtx(tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div, f32 frame, f32 len);
    // HYPOTHESIS: parameter roles from the register use (positions: one per division, local: the two tube points
    // around the origin, angles: start and end x/y/z rotations).
    void make_vtx_tube(const Vec3f* positions, const Vec3f* local, u32 div, Vec3f* origin, const Vec3f* rotations,
                       f32 frame, f32 texV0, f32 texV1, f32 len);
    // HYPOTHESIS: parameter roles from the register use; draws one side of the tube from the point at index backwards.
    void draw_tube(f32* angles, const Vec3f* rotations, s32 side, const Vec3f* positions, s32 index, s32 count,
                   f32 frame, f32 len);
    // HYPOTHESIS: the shared point update of update_just and update_odd.
    inline void setPoint(s32 idx);
};
static_assert(sizeof(ecTrace) == 0x84, "Class is the wrong size!");

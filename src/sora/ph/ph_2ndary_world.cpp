#include <nw4r/ut/ut_algorithm.h>
#include <nw4r/math/math_types.h>
#include <nw4r/math/math_arithmetic.h>
#include <mt/mt_common.h>
#include <types.h>
#include <math.h>
#include <gf/gf_area_manager.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_collection.h>
#include <gr/collision/gr_collision_test_types.h>
#include <mt/mt_coll2d.h>
#include <ph/ph_math.h>
#include <ph/ph_2ndary_constraint.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <mt/mt_vector.h>
#include <ph/ph2ndaryWorld.h>
#include <gf/gf_slow_manager.h>
#include <gm/gm_global.h>

// Brawl physics wrapper translation unit ph_2ndary_world.o (main.dol 0x80082438-0x8008AC5C).
// Not yet decompiled. Functions in address order with their map names:
//   0x80082438   268  __ct
//   0x80082544   456  __dt
//   0x8008270C  2256  operationExecute
//   0x80082FDC   464  sameZelda
//   0x800831AC   484  samePeach
//   0x80083390   548  operationAwakeExecute
//   0x800835B4   808  constraintInertiaChild
//   0x800838DC  3144  operationGravityWeapon
//   0x80084524  1460  operationGravityWeaponTrunModelMatrix
//   0x80084AD8  1776  operationWeapon
//   0x800851C8  4776  operationGravity
//   0x80086470   204  getSamusRandomAccel
//   0x8008653C   212  addConstraintArray
//   0x80086610   132  removeConstraintArray
//   0x80086694   184  updateCollision
//   0x8008674C   156  updateCollision2Pos
//   0x800867E8   728  checkCollisionHit
//   0x80086AC0  2188  chCollisionGround
//   0x8008734C   880  correctCollisionSlope
//   0x800876BC   416  correctCollisionVertical
//   0x8008785C   416  correctCollisionLevel
//   0x800879FC  5564  chCollisionGround2
//   0x80088FB8   620  chCollisionRigidBody
//   0x80089224   460  getWindArray
//   0x800893F0   452  setNodeWindArray
//   0x800895B4  1784  getNodeWindArray
//   0x80089CAC  1824  operationExecuteSleep
//   0x8008A3CC   900  operationExecuteSleepCreateLocalSpace
//   0x8008A750   876  operationExecuteSleepRestructuring
//   0x8008AABC   416  isCollisionBetweenPoints


extern const f32 lbl_805A1BB8;
extern const f32 lbl_805A1BBC;
extern const f32 lbl_805A1C14;

void ph2ndaryWorld::operationAwakeExecute(ph2ndaryLine* line, ph2ndaryLine* body, const f32* gravity,
                                        int flag1, int flag2, int flag3, int flag4,
                                        u8 flag5, u8 flag6, u8 flag7, u8 flag8,
                                        u8 flag9, int index, u8 flag10, u8 flag11) {
    if (gfSlowManager::getSlowRate() != 1) {
        unk3C = 1;
        unk40 = 1;
        if (g_GameGlobal->isPrevJustGameFrame() == true) {
            unk40 = 1;
        } else if (g_GameGlobal->isJustGameFrame() == true) {
            unk40 = 0;
        } else {
            unk40 = 2;
        }
        m_unk48 = 1.0f / gfSlowManager::getSlowRate();
        f32 frame = g_GameGlobal->getGameFrame();
        unk44 = frame - (int)frame;
    } else {
        unk44 = 0.0f;
        m_unk48 = 1.0f;
        unk3C = 0;
        unk3D = 0;
    }
    if ((s32)unk4CValue > 1) {
        m_unk48 /= (s32)unk4CValue;
    }
    getWindArray();
    operationGravity(line, body, gravity, flag1, flag2, flag3, flag4,
                     flag5, flag6, flag7, flag11);
    if (unk2C.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(unk2C.m_data, (unk2C.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
    }
    unk2C.m_data = 0;
    unk2C.m_size = 0;
    unk2C.m_capacityAndFlags = (unk2C.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    if (unk20.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(unk20.m_data, (unk20.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
    }
    unk20.m_data = 0;
    unk20.m_size = 0;
    unk20.m_capacityAndFlags = (unk20.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
}

ph2ndaryWorld::ph2ndaryWorld() {
    unkC = -1;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20.m_data = hkThreadMemory::s_instance->allocateChunk(0, 0x15);
    unk20.m_size = 0;
    unk20.m_capacityAndFlags = 0;
    unk2C.m_data = hkThreadMemory::s_instance->allocateChunk(0, 0x15);
    unk2C.m_size = 0;
    unk2C.m_capacityAndFlags = 0;
    unk38 = 1;
    unk39 = 0;
    unk3A = 0;
    unk3B = 0;
    unk3C = 0;
    unk3D = 0;
    unk40 = 0;
    unk44 = lbl_805A1BB8;
    m_unk48 = lbl_805A1BB8;
    unk4CValue = 1;
    unk50 = 0;
    unk54 = 0;
    unk58 = lbl_805A1BBC;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 1;
    m_nextId = 0;
    unk10 = new (Heaps::Physics) grCollCollection(0xDC);
}

s32 ph2ndaryWorld::addConstraintArray(void* ptr, const u8* kind) {
    for (int i = 0; i < m_constraints.getSize(); i++) {
        if (((ConstraintEntry*)m_constraints.m_data)[i].ptr == ptr) {
            return -1;
        }
    }
    u8 k = *kind;
    s32 id = m_nextId;
    ConstraintEntry& entry = m_constraints.expandOne();
    entry.kind = k;
    entry.ptr = ptr;
    entry.id = id;
    return m_nextId++;
}

f32 ph2ndaryWorld::getSamusRandomAccel(f32 a, f32 b, f32 c) {
    f32 r = lbl_805A1BBC * randf();
    if (r > lbl_805A1C14) {
        if (a < lbl_805A1BB8) {
            return a - m_unk48 * (b * (lbl_805A1BBC * randf()));
        }
        return a + m_unk48 * (c * (lbl_805A1BBC * randf()));
    }
    return lbl_805A1BB8;
}

void ph2ndaryWorld::removeConstraintArray(void* ptr) {
    for (int i = 0; i < m_constraints.m_size; i++) {
        if (((ConstraintEntry*)m_constraints.m_data)[i].ptr == ptr) {
            ((ConstraintEntry*)m_constraints.m_data)[i].ptr = 0;
            m_constraints.m_size--;
            ConstraintEntry* last = &((ConstraintEntry*)m_constraints.m_data)[m_constraints.m_size];
            ConstraintEntry* cur = &((ConstraintEntry*)m_constraints.m_data)[i];
            cur->kind = last->kind;
            cur->ptr = last->ptr;
            cur->id = last->id;
            return;
        }
    }
}
u32 ph2ndaryWorld::isCollisionBetweenPoints(const Vec2f* from, const Vec2f* to) {
    Vec2f dir = *to - *from;
    dir.normalize();
    grCollSegmentEx moveSeg;
    moveSeg.m_segment.m_p0Pos = *to;
    moveSeg.m_segment.m_p1Pos = *from;
    moveSeg.m_unk10 = 0;
    u32 result = 0;
    for (u32 i = 0; i < unk10->m_lineWorks.m_num; i++) {
        grCollisionLineWork* lineWork = &unk10->m_lineWorks.m_works[i];
        grCollSegmentEx lineSeg;
        lineWork->m_collision->getSegment(&lineSeg, lineWork->m_collisionLine, 0);
        Vec2f normal = lineWork->getNormalVec();
        normal.normalize();
        if (!(dir.m_x * normal.m_x + dir.m_y * normal.m_y > 0.0f)) {
            if (!lineWork->m_collisionLine->m_isTargetOther) {
                if (clSegment2D::checkIntersect(&lineSeg.m_segment, &moveSeg.m_segment)) {
                    if (lineWork->m_collisionLine->m_isLeft || lineWork->m_collisionLine->m_isRight) {
                        result |= 1;
                    }
                    if (lineWork->m_collisionLine->m_isUnder) {
                        result |= 2;
                    }
                    if (lineWork->m_collisionLine->m_isUpper) {
                        result |= 4;
                    }
                }
            }
        }
    }
    return result;
}

// HYPOTHESIS: stage wind table, a pointer to it lives in lbl_8049DEC8.
struct WindTable {
    u8 _00[0x7C];
    ph2ndaryWorld::WindElement* m_elements; // 0x7C
    u32 m_count;                            // 0x80
};
extern WindTable* lbl_8049DEC8[];

void ph2ndaryWorld::getWindArray() {
    if (unk2C.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(unk2C.m_data, (unk2C.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
    }
    unk2C.m_data = 0;
    unk2C.m_size = 0;
    unk2C.m_capacityAndFlags = (unk2C.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    if (unk20.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(unk20.m_data, (unk20.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
    }
    unk20.m_data = 0;
    unk20.m_size = 0;
    unk20.m_capacityAndFlags = (unk20.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    if (unk50) {
        unk14 = 0;
        return;
    }
    int found = 0;
    for (u32 i = 0; i < lbl_8049DEC8[0]->m_count; i++) {
        WindElement* element = &lbl_8049DEC8[0]->m_elements[i];
        unk18 = &element->m_entry;
        if (unk18->m_kind == 12 || unk18->m_kind == 13) {
            unk1C = lbl_8059FF90->testIDInclude(0x1A, element->m_id);
            if (unk1C != 0) {
                if (unk2C.m_size == (unk2C.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK)) {
                    hkArrayUtil::_reserveMore(&unk2C, 4);
                }
                ((gfArea**)unk2C.m_data)[unk2C.m_size++] = unk1C;
                if (unk20.m_size == (unk20.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK)) {
                    hkArrayUtil::_reserveMore(&unk20, 4);
                }
                ((WindEntry**)unk20.m_data)[unk20.m_size++] = unk18;
                found = 1;
            }
        }
    }
    if (!found) {
        unk14 = 0;
    } else {
        unk14 = 1;
    }
}

static inline bool finiteComponent(float value) {
    bool result = true;
    if ((unsigned char)(*(unsigned int*)&value >> 23) == 0xFF)
        result = false;
    return result;
}

static inline bool finiteVector(const Vec2f& value) {
    return finiteComponent(value.m_x) && finiteComponent(value.m_y);
}

s32 ph2ndaryWorld::checkCollisionHit(ph2ndaryLine* line, u8 mode, Vec2f* hitPos) {
    s32 hit = 0;
    Vec2f root(line->unk40.x, line->unk40.y + 1.0f);
    Vec2f tip(line->unk34.x, line->unk34.y);
    Vec2f prevRoot(line->unk58.x, line->unk58.y + 1.0f);
    if (!finiteVector(root)) {
        return 0;
    }
    if (!finiteVector(tip)) {
        return 0;
    }
    if (tip.m_y >= prevRoot.m_y) {
        return 0;
    }
    if (tip.m_y >= root.m_y) {
        return 0;
    }
    Vec2f dir = tip - root;
    // HYPOTHESIS: the length of the path is computed and never used (only the rsqrtf call is left).
    float lengthSq = dir.m_x * dir.m_x + dir.m_y * dir.m_y;
    float magnitude = __fabs(lengthSq);
    float length = magnitude <= 1.17549435e-38f ? 0.0f : lengthSq * rsqrtf(lengthSq);
    grCollSegmentEx path;
    path.m_segment.m_p0Pos = root;
    path.m_segment.m_p1Pos = tip;
    path.m_unk10 = 0;
    for (u32 i = 0; i < unk10->m_lineWorks.m_num; i++) {
        // BYTES: the reference gives work its register.
        grCollisionLineWork* const& work = &unk10->m_lineWorks.m_works[i];
        if (work->m_collisionLine->m_isTargetOther || !work->m_collisionJoint->m_0x54_6) {
            continue;
        }
        grCollSegmentEx segment;
        work->m_collision->getSegment(&segment, work->m_collisionLine, 0);
        if (clSegment2D::checkIntersect2(&segment.m_segment, &path.m_segment, hitPos)) {
            if ((mode & 1) && (work->m_collisionLine->m_isLeft || work->m_collisionLine->m_isRight)) {
                hit = 1;
                break;
            }
            if ((mode & 2) && work->m_collisionLine->m_isUnder) {
                hit = 1;
                break;
            }
            if ((mode & 4) && work->m_collisionLine->m_isUpper) {
                hit = 1;
                break;
            }
        }
    }
    return hit;
}

// Wind of area (described by entry) at the line's tip: the blow direction (fixed angle, or away from the area centre)
// with a periodic gust and random turbulence, divided by the line's weight; returns the wind strength.
f32 ph2ndaryWorld::getNodeWindArray(ph2ndaryLine* line, gfArea* area, WindEntry* entry, nw4r::math::VEC3* wind) {
    // MATCH-ONLY: the zeroes of period and gust are overwritten before their first use.
    f32 angle = 0.0f;
    f32 period = 0.0f;
    f32 gust = 0.0f;
    f32 strength = 0.0f;
    angle = strength;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 gustVec;
    nw4r::math::VEC3 jitter;
    nw4r::math::VEC3 base;
    dir.z = 0.0f;
    bool radial = false;
    if (entry->m_kind == 13 && entry->m_angle == 361.0f) {
        radial = true;
        Vec2f center;
        center.m_y = 0.0f;
        center.m_x = (area->m_aabBox.m_unk1 + area->m_aabBox.m_unk3) / 2.0f;
        center.m_y = (area->m_aabBox.m_unk2 + area->m_aabBox.m_unk4) / 2.0f;
        dir.x = line->unk34.x - center.m_x;
        dir.y = line->unk34.y - center.m_y;
        strength = PSVECMag(dir);
        if (strength != 0.0f) {
            PSVECNormalize(dir, dir);
        }
        strength = entry->m_strength + strength * entry->m_radialScale;
        if (strength < 0.0f) {
            strength = 0.0f;
        }
    }
    if (!radial) {
        strength = entry->m_strength;
        angle = 0.017453292f * entry->m_angle;
    }
    strength *= 6.0f;
    period = entry->m_period;
    gust = entry->m_gust;
    s32 turbulence = entry->m_turbulence;
    if (turbulence > 100) {
        turbulence = 100;
    } else if (turbulence < 0) {
        turbulence = 0;
    }
    if (!radial) {
        dir.x = mtCosf(angle);
        dir.y = mtSinf(angle);
    }
    // Direction before scaling, not used by the shipped build.
    base.x = dir.x;
    base.y = dir.y;
    base.z = dir.z;
    dir *= strength;
    u32 frame = g_GameGlobal->getGameFrameForPhysics();
    u32 phase = 0;
    f32 slowPhase = 0.0f;
    if (period >= 1.0f) {
        u32 elapsed = frame - unk5C;
        s32 offset = (s32)(line->unk34.x + line->unk34.y);
        if (offset < 0) {
            offset = -offset;
        }
        if (elapsed >= (u32)(period * unk58) || frame < unk5C) {
            unk58 = unk58 + period * 0.02f * randf() - period * 0.01f;
            if (unk58 < (f32)(100 - turbulence) * 0.01f) {
                unk58 = (f32)(100 - turbulence) * 0.01f;
            } else if ((f32)(turbulence + 100) * 0.01f < unk58) {
                unk58 = (f32)(turbulence + 100) * 0.01f;
            }
            unk5C = frame;
            phase = 0;
        } else {
            phase = (elapsed + (offset * (u32)(period * unk58)) / (s32)(gust * 80.0f)) % (u32)period;
        }
        gust *= unk58;
        angle = 0.017453292f * (f32)((phase * 360) / (u32)(period * unk58));
        // HYPOTHESIS: a third, unused cycle (its conversions survive, the rest was dropped).
        u32 unusedCycle = frame % (u32)(period * 3.7f);
        f32 unusedPhase = 0.017453292f * (f32)((unusedCycle * 360) / (u32)(period * 3.7f));
        elapsed = frame % (u32)(period * 2.3f);
        slowPhase = 0.017453292f * (f32)((elapsed * 360) / (u32)(period * 2.3f));
    } else {
        angle = 0.0f;
    }
    if (period == 1000.0f) {
        unk68 = 1;
    } else if (period == 300.0f) {
        unk68 = 1;
    } else if (period == 120.01f) {
        unk68 = 1;
    } else if (frame - unk60 >= unk64 + phase % 10 || frame < unk60) {
        unk60 = frame;
        if (unk68) {
            f32 r = randf();
            f32 one = 1.0f;
            r = one * r;
            r = one - r * r;
            unk64 = randi((s32)(0.5f * (r * period))) + 4;
            unk68 = 0;
        } else {
            unk64 = randi((s32)period * 3);
            unk68 = 1;
        }
    }
    if (!unk68) {
        *wind = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        return strength + gust;
    }
    gustVec.x = mtCosf(angle);
    gustVec.y = mtSinf(angle);
    gustVec.z = 0.0f;
    gustVec *= gust * (1.0f + 0.25f * mtCosf(slowPhase));
    if ((frame & 1) == 0) {
        jitter.z = 0.0f;
        if (turbulence > 1) {
            s32 r = randi(turbulence * turbulence);
            jitter.x = (f32)((r / turbulence) % turbulence - turbulence / 2);
            jitter.y = (f32)(r % turbulence - turbulence / 2);
            jitter /= 34.0f;
        } else {
            jitter = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        }
        dir += gustVec + jitter;
    } else {
        dir += gustVec;
    }
    if (line->unkB0 != 0.0f) {
        dir /= line->unkB0;
    } else {
        dir /= 5.0f;
    }
    *wind = dir * m_unk48;
    return strength + gust;
}

void ph2ndaryWorld::setNodeWindArray(ph2ndaryLine* line) {
    if (unk14 && line->unkB0 != 0.0f) {
        nw4r::math::VEC3 root;
        root = line->unk40;
        float strongest = 0.0f;
        bool noWind = false;
        nw4r::math::VEC3 sum(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < unk2C.m_size; i++) {
            gfArea* area = ((gfArea**)unk2C.m_data)[i];
            float y = root.y;
            float x = root.x;
            if (area->m_aabBox.m_unk1 <= x && x <= area->m_aabBox.m_unk3 && area->m_aabBox.m_unk2 <= y &&
                y <= area->m_aabBox.m_unk4) {
                nw4r::math::VEC3 wind;
                float strength = getNodeWindArray(line, area, ((WindEntry**)unk20.m_data)[i], &wind);
                if (strength > strongest) {
                    strongest = strength;
                    noWind = 0.0f == wind.x * wind.x + wind.y * wind.y + wind.z * wind.z;
                }
                Vec3fAdd((Vec3f*)&sum, (const Vec3f*)&sum, (const Vec3f*)&wind);
            }
        }
        if (!noWind) {
            line->unk34 += sum;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_8008674C {

struct Rect {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct Node {
    Rect rect;
    u8 pad[10];
    s16 flag;
};

struct Obj {
    u8 pad[16];
    Node* node;
};

extern "C" void collect__16grCollCollectionFUsP11grCollision(Node*, int, int);

// TODO: clean up, give variables real names
extern "C" void fn_8008674C(Obj* self, const Vec2f* a, const Vec2f* b) {
    register f32 t0, t1, t2, by, ay, bx, ax;
    Rect rect;

    bx = b->m_x;
    ax = a->m_x;
    by = b->m_y;
    ay = a->m_y;
    asm { ps_sub t0, ax, bx }
    asm { ps_sub t1, ax, bx }
    asm { ps_sub t2, ay, by }
    asm { ps_sel t0, t0, bx, ax }
    asm { ps_sel t1, t1, ax, bx }
    asm { ps_sel t2, t2, by, ay }
    rect.left = t0;
    rect.top = t2;
    rect.right = t1;
    asm { ps_sub t0, ay, by }
    asm { ps_sel t0, t0, ay, by }
    rect.bottom = t0;

    self->node->flag = 0;
    __memcpy(&self->node->rect, &rect, sizeof(rect));
    collect__16grCollCollectionFUsP11grCollision(self->node, 0, 0);
}
}

namespace jj_80086694 {
struct RectF { float l, t, r, b; };
struct RectI { int l, t, r, b; };
struct Buf { RectF rect; char pad[10]; short flag; };
struct Outer { char pad[16]; Buf* buf; };
extern "C" void collect__16grCollCollectionFUsP11grCollision(Buf*, int, int);

static inline void makeRect(RectF& r, const Vec2f& a, const Vec2f& b) {
    register float t0, t2, t1, t3, ax, bx, by, ay;
    bx = b.m_x;
    ax = a.m_x;
    by = b.m_y;
    ay = a.m_y;
    asm { ps_sub t0, bx, ax }
    asm { ps_sub t1, bx, ax }
    asm { ps_sub t2, by, ay }
    asm { ps_sel t0, t0, ax, bx }
    asm { ps_sub t3, by, ay }
    asm { ps_sel t2, t2, ay, by }
    asm { ps_sel t1, t1, bx, ax }
    asm { ps_sel t3, t3, by, ay }
    r.l = t0;
    r.t = t2;
    r.r = t1;
    r.b = t3;
}

// TODO: clean up, give variables real names
extern "C" void fn_80086694(Outer* self, const Vec2f* pos, const float* radius) {
    self->buf->flag = 0;
    Vec2f b(pos->m_x + *radius, pos->m_y - *radius);
    Vec2f a(pos->m_x - *radius, pos->m_y + *radius);
    RectF r;
    makeRect(r, a, b);
    *(RectI*)&self->buf->rect = *(RectI*)&r;
    collect__16grCollCollectionFUsP11grCollision(self->buf, 0, 0);
}
}

// TODO: clean up, give variables real names
namespace jj_800831AC {


struct Block48 {
    u32 w[12];
};

struct FTElement {
    u32 pad[13];
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 normal;
    u32 pad2[36];
    Block48 data;
};

extern "C" void PSMTXTransApply(void* pIn, void* pOut, f32 x, f32 y, f32 z);

// TODO: clean up, give variables real names
extern "C" void fn_800831AC(s32 unused, s32 i, s32 j, FTElement*** pArr) {
    s32 oj = j << 2;
    s32 oi = i << 2;
    nw4r::math::VEC3 posI, posJ;
    Block48 buf;

    s32 off;
    s32 k = 1;

    posI.x = (*pArr)[i]->pos.x;
    posI.y = (*pArr)[i]->pos.y;
    posI.z = (*pArr)[i]->pos.z;
    posJ.x = (*pArr)[j]->pos.x;
    posJ.y = (*pArr)[j]->pos.y;
    posJ.z = (*pArr)[j]->pos.z;

    nw4r::math::VEC3 diff;
    diff = posJ - posI;

    off = 4;
    do {
        FTElement* src = *reinterpret_cast<FTElement**>(
            reinterpret_cast<u8*>(*pArr) + oi + off);
        PSMTXTransApply(&src->data, &buf, diff.x, diff.y, diff.z);

        FTElement* dst = *reinterpret_cast<FTElement**>(
            reinterpret_cast<u8*>(*pArr) + oj + off);
        dst->data = buf;

        (*reinterpret_cast<FTElement**>(
            reinterpret_cast<u8*>(oj + reinterpret_cast<u32>(*pArr)) + off))->pos =
            (*reinterpret_cast<FTElement**>(
                reinterpret_cast<u8*>(*pArr) + oi + off))->pos + diff;
        (*reinterpret_cast<FTElement**>(
            reinterpret_cast<u8*>(oj + reinterpret_cast<u32>(*pArr)) + off))->normal =
            (*reinterpret_cast<FTElement**>(
                reinterpret_cast<u8*>(*pArr) + oi + off))->normal + diff;
        ++k;
        off += 4;
    } while (k < 3);
}
}

namespace jj_80088FB8 {
using namespace nw4r::math;
struct A {
    char pad00[0x34];
    VEC3 pos;
    VEC3 prev;
    char pad4c[0x30];
    float radius;
    char pad80[0x38];
    float weight;
};
struct B {
    char pad00[0x74];
    float scale;
    char pad78[4];
    float radius;
    char pad80[0xbc];
    MTX34 matrix;
    char pad16c[0x40];
    VEC3 offset;
    VEC3 pos;
};
extern "C" {
extern "C" const float lbl_805A1BB8;
void PSMTXIdentity(MTX34*);
void PSMTXTransApply(const MTX34*, MTX34*, float, float, float);
void PSMTXConcat(const MTX34*, const MTX34*, MTX34*);
float PSVECMag(const VEC3*);
void PSVECNormalize(const VEC3*, VEC3*);
// TODO: clean up, give variables real names
int fn_80088FB8(void*, A* a, B* b) {
    int result = 0;
    if (lbl_805A1BB8 != a->weight && b != 0) {
        MTX34 identity, translation, combined;
        PSMTXIdentity(&identity);
        PSMTXTransApply(&identity, &translation, b->offset.x, b->offset.y, b->offset.z);
        PSMTXConcat(&b->matrix, &translation, &combined);
        b->pos.x = combined._03;
        float r1 = b->radius;
        r1 *= b->scale;
        b->pos.y = combined._13;
        b->pos.z = combined._23;
        VEC3 delta = a->pos - a->prev;
        float length = PSVECMag(&delta);
        float r2 = a->radius;
        float sum = r1 + r2;
        int active = 1;
        int i = 0;
        while (active) {
            if (i > 3) break;
            VEC3 diff = a->pos - b->pos;
            if (PSVECMag(&diff) < sum) {
                PSVECNormalize(&diff, &diff);
                a->pos = b->pos + diff * (r1 + r2);
                VEC3 move;
                VEC3Sub(&move, &a->pos, &a->prev);
                if (length < PSVECMag(&move)) {
                    PSVECNormalize(&move, &move);
                    a->pos = a->prev + move * length;
                } else {
                    active = 0;
                }
                result = 1;
            } else {
                active = 0;
            }
            ++i;
        }
    }
    return result;
}
}
}

namespace jj_800835B4 {

using namespace nw4r::math;

struct Node;
struct Link { Node* parent; Node* child; };
struct Node {
    char pad0[0x34];
    VEC3 position;
    VEC3 previous;
    char pad4c[0x34];
    float length;
    char pad84[0x2c];
    float weight;
    char padb4[0x114];
    VEC3 velocity;
    float damping;
    VEC3 acceleration;
    float factor;
    char pad1e8[0x10];
    Link* parent;
};

extern "C" float PSVECMag(const VEC3*);
extern "C" void PSVECNormalize(const VEC3*, VEC3*);
extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BBC;
extern "C" const float lbl_805A1BD0;
extern "C" const float lbl_805A1BD4;
extern "C" const float lbl_805A1BD8;
extern "C" const float lbl_805A1BDC;
extern "C" const float lbl_805A1BE0;
extern "C" const float lbl_805A1BE4;
extern "C" const float lbl_805A1BE8;

// TODO: clean up, give variables real names
extern "C" void fn_800835B4(void* self, Node* node, int arg2, int arg3)
{
    if (lbl_805A1BB8 != node->weight && node->parent != 0) {
        VEC3 previous = node->previous;
        VEC3 position = node->position;
        if (arg2 == 0) {
            if (arg3 != 0) {
                position += node->velocity;
                position += node->acceleration * node->factor;
                node->velocity += node->acceleration * lbl_805A1BD0;
                node->velocity *= node->damping;
            }
        } else {
            float scale = lbl_805A1BD4;
            float accelerationScale = lbl_805A1BD8;
            if (lbl_805A1BB8 != node->length) {
                if (node->length >= lbl_805A1BDC) {
                    scale *= mtSqrtf(lbl_805A1BBC + (node->length - lbl_805A1BDC) / lbl_805A1BE0);
                    if (scale > lbl_805A1BE4)
                        scale = lbl_805A1BE4;
                } else {
                    scale *= mtSqrtf(lbl_805A1BBC - (lbl_805A1BDC - node->length) / lbl_805A1BE8);
                }
            }
            position += node->velocity;
            position += node->acceleration * scale;
            node->velocity += node->acceleration * accelerationScale;
            node->velocity *= node->damping;
        }
        VEC3 direction = position - previous;
        if (lbl_805A1BB8 != PSVECMag(&direction))
            PSVECNormalize(&direction, &direction);
        previous = position - direction * node->length;
        node->position.x = position.x;
        node->previous = previous;
        node->position.y = position.y;
        node->position.z = position.z;
    }
    if (node->parent != 0)
        fn_800835B4(self, node->parent->parent, arg2, arg3);
}
}

// Poses the sleeping line and the lines below it from matrix; the postures relative to the parent lines are stored first
// when asked. The original expands both recursive functions below three levels deep.
void ph2ndaryWorld::operationExecuteSleep(ph2ndaryLine* line, const nw4r::math::MTX34* matrix, int createLocalSpace) {
    if (createLocalSpace) {
        operationExecuteSleepCreateLocalSpace(line);
    }
    operationExecuteSleepRestructuring(line, *matrix);
}

void ph2ndaryWorld::operationExecuteSleepCreateLocalSpace(ph2ndaryLine* line) {
    if (line->m_block) {
        nw4r::math::MTX34 parent = line->m_block->m_parent->unkDC;
        nw4r::math::MTX34 inverse;
        nw4r::math::MTX34 local;
        nw4r::math::MTX34Inv(&inverse, &parent);
        nw4r::math::MTX34Mult(&local, &inverse, &line->unkDC);
        line->unk10C = local;
    }
    for (int i = 0; i < line->m_array.getSize(); i++) {
        // MATCH-ONLY: the comma makes the child a value of the call instead of a named one (register order)
        operationExecuteSleepCreateLocalSpace((0, line->m_array[i]->m_child));
    }
}

void ph2ndaryWorld::operationExecuteSleepRestructuring(ph2ndaryLine* line, nw4r::math::MTX34 matrix) {
    if (line->m_block) {
        nw4r::math::MTX34Mult(&line->unkDC, &matrix, &line->unk10C);
    } else {
        line->unkDC = matrix;
    }
    for (int i = 0; i < line->m_array.getSize(); i++) {
        phOwnedBlock* link = line->m_array[i];
        if (link) {
            ph2ndaryLine* child = (0, link->m_child); // MATCH-ONLY: comma as above
            operationExecuteSleepRestructuring(child, line->unkDC);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_80084524 {
using namespace nw4r::math;

struct Node;
struct Link { Node* parent; Node* child; };
struct Node {
    char pad00[0x80];
    float length;
    char pad84[0x2C];
    float weight;
    char padB4[0x28];
    MTX34 matrix;
    char pad10C[0xB8];
    unsigned char flag;
    char pad1C5[0x33];
    Link* parent;
    Link** children;
    int childCount;
};
struct Context {
    char pad00[0x3A];
    unsigned char flag;
    unsigned char flip;
};
extern "C" {
void PSMTXIdentity(MTX34*);
void PSVECCrossProduct(const VEC3*, const VEC3*, VEC3*);
void MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(MTX34*, const VEC3*, float);
void MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(MTX34*, float, float, float);
void PSMTXTransApply(const MTX34*, MTX34*, float, float, float);
void PSMTXConcat(const MTX34*, const MTX34*, MTX34*);
extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BBC;
extern "C" const float lbl_805A1BFC;
extern "C" const float lbl_805A1C00;
extern "C" const float lbl_805A1C04;
}
// TODO: clean up, give variables real names
extern "C" void fn_80084524(Context* self, Node* node) {
    if (lbl_805A1BB8 != node->weight || node->parent == 0) {
        MTX34 identity;
        PSMTXIdentity(&identity);
        MTX34 current = node->matrix;
        VEC3 direction(node->length, lbl_805A1BB8, lbl_805A1BB8);
        VEC3 up(lbl_805A1BB8, lbl_805A1BBC, lbl_805A1BB8);
        VEC3 axis;
        PSVECCrossProduct(&up, &direction, &axis);
        MTX34 rotation;
        MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(&rotation, &axis, lbl_805A1BFC);
        MTX34 translation;
        PSMTXTransApply(&identity, &translation, direction.x, direction.y, direction.z);
        MTX34 combined;
        PSMTXConcat(&translation, &rotation, &combined);
        if (node->flag && node->parent) {
            node->matrix = node->parent->parent->matrix;
        } else {
            PSMTXConcat(&current, &combined, &current);
            node->matrix = current;
        }
    } else if (node->parent) {
        node->matrix = node->parent->parent->matrix;
    }
    if (self->flag) {
        if (self->flip) {
            MTX34 current;
            MTX34 rotation;
            MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, lbl_805A1BFC, lbl_805A1BB8, lbl_805A1BB8);
            current = node->matrix;
            PSMTXConcat(&current, &rotation, &current);
            node->matrix = current;
        }
        if (node->parent == 0) {
            MTX34 current;
            MTX34 rotation;
            MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, lbl_805A1BB8, lbl_805A1BB8, lbl_805A1C00);
            current = node->matrix;
            PSMTXConcat(&current, &rotation, &current);
            node->matrix = current;
        } else if (node->parent && node->parent->parent->parent == 0) {
            MTX34 current;
            MTX34 rotation;
            MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, lbl_805A1BB8, lbl_805A1BB8, lbl_805A1C04);
            current = node->matrix;
            PSMTXConcat(&current, &rotation, &current);
            node->matrix = current;
        }
    }
    int offset;
    int i;
    i = 0;
    offset = 0;
    for (; i < node->childCount; offset += 4, ++i) {
        Link* link = *(Link**)((char*)node->children + offset);
        if (link)
            fn_80084524(self, link->child);
    }
}
}

namespace jj_80084AD8 {
using namespace nw4r::math;

struct Node;
struct Link { Node* parent; Node* child; };
struct Node {
    int kind;
    char pad04[0x24];
    VEC3 initial;
    VEC3 position;
    VEC3 anchor;
    VEC3 previous;
    VEC3 oldAnchor;
    char pad64[0x1c];
    float length;
    char pad84[0x2c];
    float weight;
    char padB4[0x28];
    MTX34 matrix;
    char pad10C[0xec];
    Link* parent;
    Link** children;
    int childCount;
};
struct Context {
    char pad00[0x3c];
    unsigned char flag;
    char pad3D[3];
    int mode;
    float pad44;
    float scale;
};

extern "C" {
void PSMTXIdentity(MTX34*);
void PSMTXInverse(const MTX34*, MTX34*);
void PSMTXConcat(const MTX34*, const MTX34*, MTX34*);
void getNWMatrixSeparation__6phMathFPCQ34nw4r4math5MTX34PQ34nw4r4math5MTX34PQ34nw4r4math5MTX34(const MTX34*, MTX34*, MTX34*);
float PSVECMag(const VEC3*);
void PSVECNormalize(const VEC3*, VEC3*);
int fn_800879FC(Context*, Node*, unsigned int, int);
void updateMatrixForMyPosture__12ph2ndaryLineFv(Node*);
extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BBC;
extern "C" const float lbl_805A1C08;
extern "C" const float lbl_805A1C0C;
}

// TODO: clean up, give variables real names
extern "C" int fn_80084AD8(Context* self, Node* node, int unused,
    float* scale, void* arg4, int useInitial, unsigned int mode,
    unsigned char depth, unsigned char a, unsigned char b, unsigned char c) {
    int offset;
    unsigned int nextDepth;
    int result = 0;
    int hit = 0;
    int moved = 0;
    MTX34 identity;
    PSMTXIdentity(&identity);
    VEC2 contact;
    if (lbl_805A1BB8 != node->weight && node->parent != 0 &&
        (mode == 0 || depth == 0)) {
        MTX34 parent = node->parent->parent->matrix;
        if (node->kind == 0) {
            VEC3 target;
            if (lbl_805A1BB8 != node->parent->parent->weight)
                target = node->parent->parent->position;
            else if (useInitial)
                target = node->initial;
            else
                target = node->anchor;
            VEC3 delta = target - node->anchor;
            node->anchor += delta;
            if (mode != 3)
                ((ph2ndaryWorld*)self)->setNodeWindArray((ph2ndaryLine*)node); // ph2ndaryWorld::setNodeWindArray
            VEC3 acceleration;
            if (mode == 1 || mode == 3)
                acceleration = VEC3(lbl_805A1BB8, lbl_805A1BB8, lbl_805A1BB8);
            else
                acceleration = VEC3(lbl_805A1BB8, lbl_805A1C08, lbl_805A1BB8);
            node->position += acceleration * node->weight * *scale * self->scale;
            VEC3 direction = node->position - node->anchor;
            if (lbl_805A1BB8 != PSVECMag(&direction))
                PSVECNormalize(&direction, &direction);
            node->position = node->anchor + direction * node->length;
            if ((!self->flag || !self->mode) &&
                (node->childCount == 0 ||
                 (node->childCount != 0 && node->children[0]->child->kind != 0))) {
                if (direction.x >= lbl_805A1BB8) {
                    node->position.x += lbl_805A1C0C;
                    node->anchor.x -= lbl_805A1BBC;
                    node->oldAnchor.x -= lbl_805A1BBC;
                } else {
                    node->position.x -= lbl_805A1C0C;
                    node->anchor.x += lbl_805A1BBC;
                    node->oldAnchor.x += lbl_805A1BBC;
                }
                hit = ((ph2ndaryWorld*)self)->checkCollisionHit((ph2ndaryLine*)node, a, (Vec2f*)&contact);
                if (direction.x >= lbl_805A1BB8) {
                    node->position.x -= lbl_805A1C0C;
                    node->anchor.x += lbl_805A1BBC;
                    node->oldAnchor.x += lbl_805A1BBC;
                } else {
                    node->position.x += lbl_805A1C0C;
                    node->anchor.x -= lbl_805A1BBC;
                    node->oldAnchor.x -= lbl_805A1BBC;
                }
            }
            if (mode != 3) {
                moved = fn_800879FC(self, node, mode, 0);
                if (mode != 0 && hit != 0)
                    moved = 1;
            }
            MTX34 inverse;
            PSMTXInverse(&parent, &inverse);
            MTX34 base = identity;
            if (mode != 3) {
                MTX34 combined;
                MTX34 current = node->matrix;
                PSMTXConcat(&inverse, &current, &combined);
                MTX34 local, rotation, scaling;
                getNWMatrixSeparation__6phMathFPCQ34nw4r4math5MTX34PQ34nw4r4math5MTX34PQ34nw4r4math5MTX34(&combined, &rotation, &scaling);
                PSMTXConcat(&rotation, &base, &local);
                PSMTXConcat(&parent, &local, &node->matrix);
            }
            updateMatrixForMyPosture__12ph2ndaryLineFv(node);
        }
    }
    if (hit == 0)
        node->previous = node->position;
    else {
        node->previous.x = contact.x;
        node->previous.y = contact.y;
    }
    node->oldAnchor = node->anchor;
    nextDepth = depth - 1;
    int i = 0;
    offset = 0;
    for (; i < node->childCount; offset += 4, ++i) {
        if (*(int*)((char*)node->children + offset) != 0) {
            if (mode == 1 && depth >= 1)
                result = fn_80084AD8(self, (*(Link**)((char*)node->children + offset))->child, 0, scale,
                    arg4, useInitial, mode, (unsigned char)nextDepth, a, b, c);
            else
                result = fn_80084AD8(self, (*(Link**)((char*)node->children + offset))->child, 0, scale,
                    arg4, useInitial, mode, 0, a, b, c);
        }
    }
    if (result != 0) return result;
    if (hit != 0) return 2;
    if (moved != 0 && (node->childCount == 0 ||
        (node->childCount != 0 && node->children[0]->child->kind != 0)))
        return 1;
    return 0;
}
}

namespace jj_80086AC0 {


extern "C" {
extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BBC;
extern "C" const float lbl_805A1BE4;
extern "C" const float lbl_805A1C20;

float mtSqrtf__Ff(float);
float rsqrtf__Ff(float);
void normalize__5Vec2fFv(Vec2f*);
int checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(void*, void*);
void getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(void*, void*, void*, int);
}

struct CollisionEntry {
    void* object;
    char padding[4];
    void* owner;
    char padding2[4];
};

struct CollisionList {
    char padding[0x1A];
    unsigned short count;
    CollisionEntry* entries;
};

struct CollisionOwner {
    char padding[0x10];
    CollisionList* list;
};

struct Segment2 {
    Vec2f a;
    Vec2f b;
    int flags;
};

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80086AC0(CollisionOwner* self, unsigned char* arg1, int arg2) {
    Vec2f start(
        *(float*)(arg1 + 0x40),
        lbl_805A1BBC + *(float*)(arg1 + 0x44));
    Vec2f end(
        *(float*)(arg1 + 0x34),
        *(float*)(arg1 + 0x38));
    Vec2f previous(
        *(float*)(arg1 + 0x58),
        lbl_805A1BBC + *(float*)(arg1 + 0x5C));

    int result = 0;
    if (!finiteVector(start))
        return 0;
    if (!finiteVector(end))
        return 0;

    Vec2f movement;
    Vec2f::copy(movement, end - start);
    float radius = mtSqrtf__Ff(
        movement.m_x * movement.m_x + movement.m_y * movement.m_y);

    Segment2 movementSegment;
    movementSegment.a = start;
    movementSegment.b = end;
    movementSegment.flags = 0;

    CollisionEntry* entry;
    int offset;
    unsigned int i;
    i = 0;
    offset = 0;
    while (i < self->list->count) {
        entry = (CollisionEntry*)((char*)self->list->entries + offset);
        Segment2 collision;
        getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(entry->owner, &collision, entry->object, 0);

        if (checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&collision, &movementSegment)) {
            if (arg2 == 0) {
                unsigned char flags = *((unsigned char*)entry->object + 0xF);
                if (((flags >> 2) & 1) || ((flags >> 3) & 1)) {
                    result = 0;
                    goto next;
                }
            }

            Vec2f left;
            Vec2f right;
            Vec2f::copy(left, collision.a);
            Vec2f::copy(right, collision.b);
            if (collision.a.m_x > collision.b.m_x) {
                left = collision.b;
                right = collision.a;
            }

            Vec2f direction;
            Vec2f relative;
            Vec2f::copy(direction, right - left);
            Vec2f::copy(relative, start - left);
            float absolute;
            float dot = direction.m_x * relative.m_x +
                        direction.m_y * relative.m_y;
            float lengthSquared = direction.m_x * direction.m_x + direction.m_y * direction.m_y;
            absolute = (float)(double)nw4r::ut::Abs(lengthSquared);
            float length = absolute <= lbl_805A1C20
                ? lbl_805A1BB8
                : lengthSquared * rsqrtf__Ff(lengthSquared);

            normalize__5Vec2fFv(&direction);
            float projection = dot / length;
            Vec2f projected;
            Vec2f perpendicular;
            Vec2f::copy(projected, left + direction * projection);
            Vec2f::copy(perpendicular, start - projected);
            float perpendicularSquared = perpendicular.lengthSq();
            float perpendicularLength =
                (float)(double)nw4r::ut::Abs(perpendicularSquared) <= lbl_805A1C20
                ? lbl_805A1BB8
                : perpendicularSquared * rsqrtf__Ff(perpendicularSquared);

            radius = mtSqrtf__Ff((float)(double)nw4r::ut::Abs(
                radius * radius - perpendicularLength * perpendicularLength));
            normalize__5Vec2fFv(&relative);
            normalize__5Vec2fFv(&movement);

            float distance;
            if (end.m_x - previous.m_x > lbl_805A1BB8)
                distance = projection + radius;
            else
                distance = projection - radius;

            Vec2f intersection;
            Vec2f::copy(intersection, left + direction * distance);
            float lower;
            float upper;
            if (left.m_x < right.m_x) {
                lower = left.m_x;
                upper = right.m_x;
            } else {
                lower = right.m_x;
                upper = left.m_x;
            }

            if (intersection.m_x > lower && intersection.m_x < upper) {
                *(float*)(arg1 + 0x34) = intersection.m_x;
                *(float*)(arg1 + 0x38) = intersection.m_y;
            } else {
                Vec2f fromLeft;
                Vec2f::copy(fromLeft, intersection - left);
                float leftSquared = fromLeft.lengthSq();
                float leftDistance =
                    (float)(double)nw4r::ut::Abs(leftSquared) <= lbl_805A1C20
                    ? lbl_805A1BB8
                    : leftSquared * rsqrtf__Ff(leftSquared);

                Vec2f fromRight;
                Vec2f::copy(fromRight, intersection - right);
                float rightSquared = fromRight.lengthSq();
                float rightDistance =
                    (float)(double)nw4r::ut::Abs(rightSquared) <= lbl_805A1C20
                    ? lbl_805A1BB8
                    : rightSquared * rsqrtf__Ff(rightSquared);

                Vec2f adjustment;
                Vec2f origin(
                    *(float*)(arg1 + 0x40),
                    *(float*)(arg1 + 0x44));
                if (leftDistance < rightDistance) {
                    Vec2f along;
                    Vec2f::copy(along, right - left);
                    normalize__5Vec2fFv(&along);
                    Vec2f point;
                    Vec2f::copy(point, left + along * lbl_805A1BE4);
                    adjustment = point - origin;
                } else {
                    Vec2f along;
                    Vec2f::copy(along, left - right);
                    normalize__5Vec2fFv(&along);
                    Vec2f point;
                    Vec2f::copy(point, right + along * lbl_805A1BE4);
                    adjustment = point - origin;
                }

                normalize__5Vec2fFv(&adjustment);
                Vec2f answer;
                Vec2f::copy(answer, origin + adjustment * *(float*)(arg1 + 0x80));
                *(float*)(arg1 + 0x34) = answer.m_x;
                *(float*)(arg1 + 0x38) = answer.m_y;
            }

            result = 1;
            break;
        }

    next:
        offset += 0x10;
        ++i;
    }

    return result;
}
}

namespace jj_8008270C {

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct Matrix34 {
    float m[3][4];
};

extern "C" void getScalingFactor__FP6MatrixP5Vec3f(const Matrix34*, Vec3*);

// TODO: clean up, give variables real names
static inline Vec3 getScale(const Matrix34* m)
{
    Vec3 v;
    getScalingFactor__FP6MatrixP5Vec3f(m, &v);
    return v;
}

struct Entry {
    char pad00[0x70];
    Vec3 scale;
    char pad7C[0x34];
    float value;
    char padB4[0x28];
    Matrix34 matrix;
    char pad10C[0xE4];
    int kind;
    char pad1F4[4];
    int state;
    char pad1FC[4];
    int disabled;
};

struct EntryList {
    Entry** entries;
    int count;
    Entry*& at(int i) { return entries[i]; }
};

struct Group {
    unsigned char enabled;
    char pad01[3];
    EntryList* list;
    int id;
};

struct Manager {
    Group* groups;
    int count;
    char pad08[0x18];
    void* buffer20;
    int size24;
    unsigned int flags28;
    void* buffer2C;
    int size30;
    unsigned int flags34;
    unsigned char flag38;
    unsigned char flag39;
    unsigned char flag3A;
    unsigned char flag3B;
    unsigned char slow;
    unsigned char flag3D;
    char pad3E[2];
    int slowMode;
    float frameFraction;
    float rate;
    int divisor;
    unsigned int raw34() const { return flags34; }
    unsigned int raw28() const { return flags28; }
};

extern "C" {
unsigned int isPrevJustGameFrame__10GameGlobalCFv(void*);
unsigned int isJustGameFrame__10GameGlobalCFv(void*);
void copy__6MatrixCFP6Matrix(const Matrix34*, Matrix34*);
void getWindArray__13ph2ndaryWorldFv(Manager*);
void fn_800835B4(Manager*, Entry*, unsigned char, unsigned char);
void fn_80084524(Manager*, Entry*);
int fn_80084AD8(Manager*, Entry*, Entry*, int, int, unsigned char, int, int,
                unsigned char, unsigned char, unsigned char);
int operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(Manager*, Entry*, Entry*, int, int, unsigned char, int, int,
                unsigned char, unsigned char, unsigned char, unsigned char);
void fn_800831AC(Manager*, int, int, EntryList*);
void deallocateChunk__14hkThreadMemoryFPvii(void*, void*, unsigned int, int);
extern "C" void* s_instance__14hkThreadMemory;
}

extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BBC;
extern "C" const double lbl_805A1BC0;
extern "C" const double lbl_805A1BC8;

static int findGroup(Manager* self, int id)
{
    for (int i = 0; i < self->count; ++i) {
        if (self->groups[i].id == id)
            return i;
    }
    return -1;
}

// TODO: clean up, give variables real names
extern "C" int fn_8008270C(
    Manager* self, int id, int* index, int arg3, int arg4, unsigned char arg5,
    int arg6, int arg7, unsigned char arg8, unsigned char arg9,
    unsigned char arg10, unsigned char arg11, unsigned char otherGroup,
    int otherId, unsigned char arg14, unsigned char arg15)
{
    int groupIndex = findGroup(self, id);

    if (otherGroup && otherId != -1)
        otherId = findGroup(self, otherId);

    if (gfSlowManager::getSlowRate() != 1) {
        self->slow = 1;
        self->slowMode = 1;

        if (isPrevJustGameFrame__10GameGlobalCFv(g_GameGlobal) == 1)
            self->slowMode = 1;
        else if (isJustGameFrame__10GameGlobalCFv(g_GameGlobal) == 1)
            self->slowMode = 0;
        else
            self->slowMode = 2;

        self->rate = lbl_805A1BBC / (float)gfSlowManager::getSlowRate();
        float frame = g_GameGlobal->getGameFrame();
        self->frameFraction = frame - (float)(int)frame;
    } else {
        self->frameFraction = lbl_805A1BB8;
        self->rate = lbl_805A1BBC;
        self->slow = 0;
        self->flag3D = 0;
    }

    if (self->divisor > 1)
        self->rate /= (float)self->divisor;

    int result = 0;
    if (groupIndex != -1 && self->groups[groupIndex].enabled) {
        getWindArray__13ph2ndaryWorldFv(self);

        Group* group = self->groups + groupIndex;
        EntryList* list = group->list;
        EntryList* other;
        if (otherGroup)
            other = self->groups[otherId].list;

        for (int i = list->count - 1; i >= 0; --i) {
            if (list->at(i)->disabled == 0 &&
                (lbl_805A1BB8 != list->at(i)->value || list->at(i)->state != 0) &&
                (arg6 != 0 || *index != -1 || !arg11 || self->flag39)) {
                fn_800835B4(self, list->at(i), arg11, arg14);
            }
        }

        for (int i = 0; i < list->count; ++i) {
            if (lbl_805A1BB8 == list->at(i)->value && list->at(i)->state == 0) {
                int kind = list->at(i)->kind;
                if (kind == 0 || kind % 2 != 0) {
                    if (arg6 != 0) {
                        result = fn_80084AD8(
                            self, list->at(i), 0, arg3, arg4, arg5,
                            arg6, arg7, arg8, arg9, arg10);
                    } else if (*index == -1) {
                        if (!arg11) {
                            result = operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(
                                self, list->at(i), 0, arg3, arg4, arg5,
                                arg6, arg7, arg8, arg9, arg10, arg15);
                        } else {
                            if (kind == 101) {
                                self->flag3A = 1;
                                self->flag3B = arg5;
                            } else {
                                self->flag3A = 0;
                            }

                            self->flag38 = 1;
                            result = ((ph2ndaryWorld*)self)->operationGravityWeapon((ph2ndaryLine*)list->at(i));
                            fn_80084524(self, list->at(i));
                            self->flag39 = 1;
                        }
                    } else if (!otherGroup) {
                        Matrix34 matrix;
                        Vec3 scale;

                        copy__6MatrixCFP6Matrix(&list->at(*index)->matrix, &matrix);
                        scale = getScale(&matrix);
                        int idx = *index;
                        list->at(idx)->scale = scale;

                        result = operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(
                            self, list->at(i), list->at(idx),
                            arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10,
                            arg15);
                    } else {
                        Matrix34 matrix;
                        Vec3 scale;

                        copy__6MatrixCFP6Matrix(&other->at(0)->matrix, &matrix);
                        scale = getScale(&matrix);
                        other->at(0)->scale = scale;

                        result = operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(
                            self, list->at(i), other->at(0), arg3,
                            arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg15);
                    }
                }
            }
        }

        for (int i = 0; i < list->count; ++i) {
            int kind = list->entries[i]->kind;

            if (kind == 1) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 2) {
                        ((ph2ndaryWorld*)self)->sameZelda(i, j, (hkArray<ph2ndaryLine*>*)list);
                        break;
                    }
                }
            } else if (kind == 3) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 4) {
                        ((ph2ndaryWorld*)self)->sameZelda(i, j, (hkArray<ph2ndaryLine*>*)list);
                        break;
                    }
                }
            } else if (kind == 5) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 6) {
                        ((ph2ndaryWorld*)self)->sameZelda(i, j, (hkArray<ph2ndaryLine*>*)list);
                        break;
                    }
                }
            } else if (kind == 7) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 8) {
                        ((ph2ndaryWorld*)self)->sameZelda(i, j, (hkArray<ph2ndaryLine*>*)list);
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < list->count; ++i) {
            int kind = list->entries[i]->kind;

            if (kind == 9) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 10) {
                        fn_800831AC(self, i, j, list);
                        break;
                    }
                }
            } else if (kind == 11) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 12) {
                        fn_800831AC(self, i, j, list);
                        break;
                    }
                }
            } else if (kind == 13) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 14) {
                        fn_800831AC(self, i, j, list);
                        break;
                    }
                }
            } else if (kind == 15) {
                for (int j = 0; j < list->count; ++j) {
                    if (list->entries[j]->kind == 16) {
                        fn_800831AC(self, i, j, list);
                        break;
                    }
                }
            }
        }
    }

    if (!(self->flags34 & 0x80000000))
        deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->buffer2C, self->raw34() * 4, 0x15);

    self->buffer2C = 0;
    self->size30 = 0;
    self->flags34 = (self->flags34 & 0x40000000) | 0x80000000;

    if (!(self->flags28 & 0x80000000))
        deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->buffer20, self->raw28() * 4, 0x15);

    self->buffer20 = 0;
    self->size24 = 0;
    self->flags28 = (self->flags28 & 0x40000000) | 0x80000000;

    return result;
}
}

// HYPOTHESIS: layout from correctCollisionVertical / correctCollisionLevel (flag 1 when the line misses the circle).
struct ph2ndaryWorld::CorrectResult {
    u8 m_failed;   // 0x00
    Vec2f m_p;     // 0x04
    u8 m_pValid;   // 0x0C
    Vec2f m_q;     // 0x10
    u8 m_qValid;   // 0x18
};

ph2ndaryWorld::CorrectResult ph2ndaryWorld::correctCollisionVertical(const clSegment2D* seg, const clSegment2D* move) {
    CorrectResult result;
    result.m_failed = false;
    result.m_p.m_x = 0.0f;
    result.m_p.m_y = 0.0f;
    result.m_pValid = false;
    result.m_q.m_x = 0.0f;
    result.m_q.m_y = 0.0f;
    result.m_qValid = false;
    f32 dy = (f32)pow(move->m_p0Pos.m_y - move->m_p1Pos.m_y, 2.0);
    f32 dx = (f32)pow(move->m_p0Pos.m_x - move->m_p1Pos.m_x, 2.0);
    f32 sx = seg->m_p0Pos.m_x - move->m_p1Pos.m_x;
    double r = dx + dy;
    double c = (f32)pow(sx, 2.0) - r;
    double a = 1.0;
    f32 b = -2.0f * move->m_p1Pos.m_y;
    c += (f32)pow(move->m_p1Pos.m_y, 2.0);
    double disc = pow(b, 2.0) - 4.0 * a * c;
    if (disc >= 0.0) {
        result.m_p.m_x = seg->m_p0Pos.m_x;
        result.m_p.m_y = (-b + sqrt(disc)) / (2.0 * a);
        result.m_q.m_x = seg->m_p0Pos.m_x;
        result.m_q.m_y = (-b - sqrt(disc)) / (2.0 * a);
        result.m_failed = false;
    } else {
        result.m_failed = true;
    }
    return result;
}

ph2ndaryWorld::CorrectResult ph2ndaryWorld::correctCollisionLevel(const clSegment2D* seg, const clSegment2D* move) {
    CorrectResult result;
    result.m_failed = false;
    result.m_p.m_x = 0.0f;
    result.m_p.m_y = 0.0f;
    result.m_pValid = false;
    result.m_q.m_x = 0.0f;
    result.m_q.m_y = 0.0f;
    result.m_qValid = false;
    f32 dy = (f32)pow(move->m_p0Pos.m_y - move->m_p1Pos.m_y, 2.0);
    f32 dx = (f32)pow(move->m_p0Pos.m_x - move->m_p1Pos.m_x, 2.0);
    f32 sy = seg->m_p0Pos.m_y - move->m_p1Pos.m_y;
    double r = dx + dy;
    double c = (f32)pow(sy, 2.0) - r;
    double a = 1.0;
    f32 b = -2.0f * move->m_p1Pos.m_x;
    c += (f32)pow(move->m_p1Pos.m_x, 2.0);
    double disc = pow(b, 2.0) - 4.0 * a * c;
    if (disc >= 0.0) {
        result.m_p.m_x = (-b + sqrt(disc)) / (2.0 * a);
        result.m_p.m_y = seg->m_p0Pos.m_y;
        result.m_q.m_x = (-b - sqrt(disc)) / (2.0 * a);
        result.m_q.m_y = seg->m_p0Pos.m_y;
        result.m_failed = false;
    } else {
        result.m_failed = true;
    }
    return result;
}

// HYPOTHESIS: an inline box test (pos within the box spanned by the segment's ends), written once per crossing.
static inline bool isInSegmentBox(const clSegment2D* seg, const Vec2f& pos) {
    float x1 = seg->m_p1Pos.m_x;
    float x0 = seg->m_p0Pos.m_x;
    float y1 = seg->m_p1Pos.m_y;
    float y0 = seg->m_p0Pos.m_y;
    float minX = nw4r::math::FSelect(x0 - x1, x1, x0);
    float minY = nw4r::math::FSelect(y0 - y1, y1, y0);
    float maxX = nw4r::math::FSelect(x0 - x1, x0, x1);
    float maxY = nw4r::math::FSelect(y0 - y1, y0, y1);
    if (minX <= pos.m_x && pos.m_x <= maxX && minY <= pos.m_y && pos.m_y <= maxY) {
        return true;
    }
    return false;
}

ph2ndaryWorld::CorrectResult ph2ndaryWorld::correctCollisionSlope(const clSegment2D* seg, const clSegment2D* move) {
    CorrectResult result;
    result.m_failed = false;
    result.m_p.m_x = 0.0f;
    result.m_p.m_y = 0.0f;
    result.m_pValid = false;
    result.m_q.m_x = 0.0f;
    result.m_q.m_y = 0.0f;
    result.m_qValid = false;
    Vec2f left = seg->m_p0Pos.m_x <= seg->m_p1Pos.m_x ? seg->m_p0Pos : seg->m_p1Pos;
    Vec2f right = seg->m_p0Pos.m_x <= seg->m_p1Pos.m_x ? seg->m_p1Pos : seg->m_p0Pos;
    double centerY = move->m_p1Pos.m_y;
    double centerX = move->m_p1Pos.m_x;
    double fromX = move->m_p0Pos.m_x;
    double rightX = right.m_x;
    double rightY = right.m_y;
    double leftX = left.m_x;
    double leftY = left.m_y;
    double dy2 = pow(move->m_p0Pos.m_y - centerY, 2.0);
    double dx2 = pow(fromX - centerX, 2.0);
    double r = dx2 + dy2;
    double slope = (rightY - leftY) / ((rightX - leftX) + 0.0001f);
    double intercept = rightY + -slope * rightX;
    double offset = intercept - centerY;
    double a = 1.0 + pow(slope, 2.0);
    double b = -2.0 * centerX + 2.0 * offset * slope;
    double c = (pow(centerX, 2.0) + pow(offset, 2.0)) - r;
    double disc = pow(b, 2.0) - 4.0 * a * c;
    if (disc >= 0.0) {
        result.m_p.m_x = (-b + sqrt(disc)) / (2.0 * a);
        result.m_p.m_y = intercept + slope * result.m_p.m_x;
        result.m_q.m_x = (-b - sqrt(disc)) / (2.0 * a);
        result.m_q.m_y = intercept + slope * result.m_q.m_x;
        result.m_pValid = isInSegmentBox(seg, result.m_p);
        result.m_qValid = isInSegmentBox(seg, result.m_q);
        result.m_failed = false;
    } else {
        result.m_failed = true;
    }
    return result;
}

void ph2ndaryWorld::sameZelda(int from, int to, hkArray<ph2ndaryLine*>* lines) {
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 fromTip;
    nw4r::math::VEC3 toTip;
    nw4r::math::VEC3 offset;
    fromTip = (*lines)[from]->unk34;
    toTip = (*lines)[to]->unk34;
    offset = toTip - fromTip;
    for (int i = 1; i < 2; i++) {
        PSMTXTransApply((*lines)[from + i]->unkDC, mtx, offset.x, offset.y, offset.z);
        (*lines)[to + i]->unkDC = mtx;
        (*lines)[to + i]->unk34 = (*lines)[from + i]->unk34 + offset;
        (*lines)[to + i]->unk40 = (*lines)[from + i]->unk40 + offset;
    }
}

namespace jj_800879FC {

struct GroundData { u8 pad[0x54]; u8 flags; };
struct LineData {
    u8 pad[0xf];
    u8 high : 3;
    u8 target : 1;
    u8 right : 1;
    u8 left : 1;
    u8 upper : 1;
    u8 under : 1;
};
struct Entry {
    LineData* line;
    GroundData* ground;
    void* collision;
    u8 byte;
    u8 flag : 1;
    u8 rest : 7;
    bool valid() const { return line && ground && collision; }
    int enabled() const {
        bool ok = valid();
        if (ok && ((ground->flags >> 4) & 1) &&
            ((*(u8*)((char*)collision + 0x2c) >> 7) & 1)) return 1;
        return 0;
    }
    int pairEnabled() const {
        bool ok = false;
        bool pair = line && ground;
        if (pair && collision) ok = true;
        if (ok && ((ground->flags >> 4) & 1) &&
            ((*(u8*)((char*)collision + 0x2c) >> 7) & 1)) return 1;
        return 0;
    }
};
struct List { u8 pad[0x1a]; u16 count; Entry* entries; };
struct Self { u8 pad[0x10]; List* list; };
struct Segment : clSegment2D { int extra; };
struct Hit { u8 failed; Vec2f p; u8 pValid; Vec2f q; u8 qValid; };

extern "C" {
void normalize__5Vec2fFv(Vec2f*);
int checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(Segment*, Segment*);
int checkIntersect__10clCircle2DCFRC11clSegment2D(clCircle2D*, Segment*);
void correctCollisionSlope__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(Hit*, Self*, Segment*, Segment*);
void correctCollisionVertical__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(Hit*, Self*, Segment*, Segment*);
void correctCollisionLevel__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(Hit*, Self*, Segment*, Segment*);
void getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(void*, Segment*, void*, int);
void getPos0__19grCollisionLineWorkCFP5Vec2f(Entry*, Vec2f*);
void getPos1__19grCollisionLineWorkCFP5Vec2f(Entry*, Vec2f*);
void getNext__19grCollisionLineWorkCFP19grCollisionLineWork(Entry*, Entry*);
void getPrev__19grCollisionLineWorkCFP19grCollisionLineWork(Entry*, Entry*);
Vec2f getNearSegmetPos__19grCollisionLineWorkCFRC5Vec2f(Entry*, Vec2f*);
Vec2f getNormalVec__19grCollisionLineWorkCFv(Entry*);
float rsqrtf__Ff(float);
extern "C" const float lbl_805A1BB8;
extern "C" const float lbl_805A1BD8;
extern "C" const float lbl_805A1C20;
extern "C" const float lbl_805A1C24;
extern "C" const float lbl_805A1C5C;
}

// TODO: clean up, give variables real names
static inline float norm(Vec2f& v) {
    float d = v.lengthSq();
    return (float)(double)nw4r::ut::Abs(d) <= lbl_805A1C20
        ? lbl_805A1BB8 : d * rsqrtf__Ff(d);
}
static inline void add(Vec2f& a, const Vec2f& b) {
    a.m_x = a.m_x + b.m_x;
    a.m_y = a.m_y + b.m_y;
}
static inline void setCircle(clCircle2D& out, float x, float y, float radius) {
    out.m_centerPos.m_x = x;
    out.m_centerPos.m_y = y;
    out.m_radius = radius;
}
static inline void setVec(Vec2f& out, float x, float y) {
    out.m_x = x;
    out.m_y = y;
}
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define SOLVE(h,s) \
    if ((float)(double)nw4r::ut::Abs((s).m_p0Pos.m_x - (s).m_p1Pos.m_x) < lbl_805A1C24) \
        correctCollisionVertical__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(&(h), self, &(s), &movement); \
    else if ((float)(double)nw4r::ut::Abs((s).m_p0Pos.m_y - (s).m_p1Pos.m_y) < lbl_805A1C24) \
        correctCollisionLevel__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(&(h), self, &(s), &movement); \
    else correctCollisionSlope__13ph2ndaryWorldFPC11clSegment2DPC11clSegment2D(&(h), self, &(s), &movement);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800879FC(Self* self, char* arg, int unused, int ignore) {
    Segment movement;
    Segment segment;
    Hit initial;
    Segment segmentA;
    Segment segmentB;
    Hit hitA;
    Hit hitB;
    Hit hitC;
    Hit hitD;
    Entry neighborA;
    Entry neighborB;
    clCircle2D circleA;
    clCircle2D circleB;
    Vec2f end;
    Vec2f start;
    Vec2f forward;
    Vec2f backward;
    Vec2f result;
    Vec2f pointA;
    Vec2f pointB;
    Vec2f normal;
    Vec2f endpointA;
    Vec2f endpointB;
    Vec2f edgeNormal;
    Vec2f edgeA;
    Vec2f edgeB;
    Vec2f neighborPointA;
    Vec2f towardA;
    Vec2f normalA;
    Vec2f neighborPointB;
    Vec2f towardB;
    Vec2f normalB;
    Vec2f alongA;
    Vec2f alongB;
    Vec2f extendedA;
    Vec2f extendedB;
    Vec2f distAA;
    Vec2f distAB;
    Vec2f otherNormalA;
    Vec2f deltaA;
    Vec2f otherNormalB;
    Vec2f deltaB;
    Vec2f distBA;
    Vec2f distBB;
    Vec2f otherNormalC;
    Vec2f deltaC;
    Vec2f otherNormalD;
    Vec2f deltaD;
    Vec2f previous;
    Vec2f finalA;
    Vec2f finalB;
    end = *(Vec2f*)(arg+0x34);
    start = *(Vec2f*)(arg+0x40);
    Entry* e;
    int offset;
    int found = 0;
    Vec2f::copy(forward, end - start);
    Vec2f::copy(backward, start - end);
    normalize__5Vec2fFv(&forward);
    normalize__5Vec2fFv(&backward);
    add(start, backward * lbl_805A1BD8);
    add(end, forward * lbl_805A1BD8);
    movement.m_p0Pos = end;
    movement.m_p1Pos = start;
    movement.extra = 0;
    pointA.m_x = lbl_805A1BB8;
    pointA.m_y = lbl_805A1BB8;
    pointB.m_x = lbl_805A1BB8;
    pointB.m_y = lbl_805A1BB8;
    int blockedA = 0;
    int blockedB = 0;
    unsigned int i = 0;
    offset = 0;
    while (i < self->list->count) {
        e = (Entry*)((char*)self->list->entries + offset);
        if (!e->line->target) goto next;
        if (!((e->ground->flags >> 6) & 1)) goto next;
        getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(e->collision, &segment, e->line, 0);
        if (e->line->left || e->line->right) {
            if (B(arg,0x1f4) == 0) { found = 0; goto next; }
        }
        if (ignore) {
            if (e->line->under) goto next;
            if (e->line->upper) goto next;
        }
        Vec2f::copy(normal, getNormalVec__19grCollisionLineWorkCFv(e));
        normalize__5Vec2fFv(&normal);
        if (forward.m_x * normal.m_x + forward.m_y * normal.m_y > lbl_805A1BB8) goto next;
        if (!checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&segment, &movement)) goto next;
        found = 1;
        result = end;
        SOLVE(initial,segment)
        if (!initial.failed) { pointA = initial.p; pointB = initial.q; }
        endpointA.m_x = lbl_805A1BB8;
        endpointA.m_y = lbl_805A1BB8;
        endpointB.m_x = lbl_805A1BB8;
        endpointB.m_y = lbl_805A1BB8;
        neighborA.line = 0; neighborA.ground = 0; neighborA.collision = 0; neighborA.byte = 0; neighborA.flag = 0;
        neighborB.line = 0; neighborB.ground = 0; neighborB.collision = 0; neighborB.byte = 0; neighborB.flag = 0;
        getPrev__19grCollisionLineWorkCFP19grCollisionLineWork(e,&neighborA);
        getNext__19grCollisionLineWorkCFP19grCollisionLineWork(e,&neighborB);
        if (e->enabled()) {
            Vec2f::copy(edgeNormal,getNormalVec__19grCollisionLineWorkCFv(e));
            normalize__5Vec2fFv(&edgeNormal);
            getPos0__19grCollisionLineWorkCFP5Vec2f(e,&edgeA);
            getPos1__19grCollisionLineWorkCFP5Vec2f(e,&edgeB);
            if (neighborA.pairEnabled()) {
                getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(neighborA.collision,&segmentA,neighborA.line,0);
                getPos0__19grCollisionLineWorkCFP5Vec2f(&neighborA,&neighborPointA);
                endpointA = getNearSegmetPos__19grCollisionLineWorkCFRC5Vec2f(e,&neighborPointA);
                Vec2f::copy(towardA,start-endpointA);
                normalize__5Vec2fFv(&towardA);
                Vec2f::copy(normalA,getNormalVec__19grCollisionLineWorkCFv(&neighborA));
                normalize__5Vec2fFv(&normalA);
                float dotA = normalA.m_x*towardA.m_x + normalA.m_y*towardA.m_y;
                float dotB = edgeNormal.m_x*towardA.m_x + edgeNormal.m_y*towardA.m_y;
                blockedA = 0;
                if (dotA > lbl_805A1BB8 && dotB > lbl_805A1BB8) blockedA = 1;
            } else { endpointA = edgeA; endpointB = edgeB; }
            if (neighborB.pairEnabled()) {
                getSegment__11grCollisionFP15grCollSegmentExP15grCollisionLinei(neighborB.collision,&segmentB,neighborB.line,0);
                getPos0__19grCollisionLineWorkCFP5Vec2f(&neighborB,&neighborPointB);
                endpointB = getNearSegmetPos__19grCollisionLineWorkCFRC5Vec2f(e,&neighborPointB);
                Vec2f::copy(towardB,start-endpointB);
                normalize__5Vec2fFv(&towardB);
                Vec2f::copy(normalB,getNormalVec__19grCollisionLineWorkCFv(&neighborB));
                normalize__5Vec2fFv(&normalB);
                float dotA = normalB.m_x*towardB.m_x + normalB.m_y*towardB.m_y;
                float dotB = edgeNormal.m_x*towardB.m_x + edgeNormal.m_y*towardB.m_y;
                blockedB = 0;
                if (dotA > lbl_805A1BB8 && dotB > lbl_805A1BB8) blockedB = 1;
            } else { endpointA = edgeA; endpointB = edgeB; }
        }
        Vec2f::copy(alongA,endpointA-start);
        Vec2f::copy(alongB,endpointB-start);
        normalize__5Vec2fFv(&alongA);
        normalize__5Vec2fFv(&alongB);
        Vec2f::copy(extendedA,start+alongA*F(arg,0x84));
        Vec2f::copy(extendedB,start+alongB*F(arg,0x84));
        setCircle(circleA,pointA.m_x,pointA.m_y,lbl_805A1C5C);
        setCircle(circleB,pointB.m_x,pointB.m_y,lbl_805A1C5C);
        if (!checkIntersect__10clCircle2DCFRC11clSegment2D(&circleA,&segment)) {
            Vec2f::copy(distAA,endpointA-pointA);
            Vec2f::copy(distAB,endpointB-pointA);
            float lengthA = norm(distAA);
            float lengthB = norm(distAB);
            if (lengthA < lengthB) {
                if (!blockedA) { pointA = extendedA; goto second; }
                if (!neighborA.enabled()) goto second;
                Vec2f::copy(otherNormalA,getNormalVec__19grCollisionLineWorkCFv(&neighborA));
                Vec2f::copy(deltaA,pointA-endpointA);
                if (otherNormalA.m_x*deltaA.m_x+otherNormalA.m_y*deltaA.m_y < lbl_805A1BB8) {
                    if (!blockedB) pointA = extendedB;
                    goto second;
                }
                if (!checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&segmentA,&movement)) goto second;
                SOLVE(hitA,segmentA)
                if (!hitA.failed) {
                    if (hitA.pValid && hitA.qValid) { pointA = hitA.q; goto second; }
                    if (hitA.pValid) { pointA = hitA.p; goto second; }
                    if (hitA.qValid) { pointA = hitA.q; goto second; }
                    pointA = extendedA;
                } else pointA = extendedA;
                goto second;
            } else {
                if (!blockedB) { pointA = extendedB; goto second; }
                if (!neighborB.enabled()) goto second;
                Vec2f::copy(otherNormalB,getNormalVec__19grCollisionLineWorkCFv(&neighborB));
                Vec2f::copy(deltaB,pointA-endpointB);
                if (otherNormalB.m_x*deltaB.m_x+otherNormalB.m_y*deltaB.m_y < lbl_805A1BB8) {
                    if (!blockedA) pointA = extendedA;
                    goto second;
                }
                if (!checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&segmentB,&movement)) goto second;
                SOLVE(hitB,segmentB)
                if (!hitB.failed) {
                    if (hitB.pValid && hitB.qValid) { pointA = hitB.p; goto second; }
                    if (hitB.pValid) { pointA = hitB.p; goto second; }
                    if (hitB.qValid) { pointA = hitB.q; goto second; }
                    pointA = extendedB;
                } else pointA = extendedB;
            }
        }
second:
        if (!checkIntersect__10clCircle2DCFRC11clSegment2D(&circleB,&segment)) {
            Vec2f::copy(distBA,endpointA-pointB);
            Vec2f::copy(distBB,endpointB-pointB);
            float lengthA = norm(distBA);
            float lengthB = norm(distBB);
            if (lengthA < lengthB) {
                if (!blockedA) { pointB = extendedA; goto adjust; }
                if (!neighborA.enabled()) goto adjust;
                Vec2f::copy(otherNormalC,getNormalVec__19grCollisionLineWorkCFv(&neighborA));
                Vec2f::copy(deltaC,pointB-endpointA);
                if (otherNormalC.m_x*deltaC.m_x+otherNormalC.m_y*deltaC.m_y < lbl_805A1BB8) {
                    if (!blockedB) pointB = extendedB;
                    goto adjust;
                }
                if (!checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&segmentA,&movement)) goto adjust;
                SOLVE(hitC,segmentA)
                if (!hitC.failed) {
                    if (hitC.pValid && hitC.qValid) { pointB = hitC.q; goto adjust; }
                    if (hitC.pValid) { pointB = hitC.p; goto adjust; }
                    if (hitC.qValid) { pointB = hitC.q; goto adjust; }
                    pointB = extendedA;
                } else pointB = extendedA;
                goto adjust;
            } else {
                if (!blockedB) { pointB = extendedB; goto adjust; }
                if (!neighborB.enabled()) goto adjust;
                Vec2f::copy(otherNormalD,getNormalVec__19grCollisionLineWorkCFv(&neighborB));
                Vec2f::copy(deltaD,pointB-endpointB);
                if (otherNormalD.m_x*deltaD.m_x+otherNormalD.m_y*deltaD.m_y < lbl_805A1BB8) {
                    if (!blockedA) pointB = extendedA;
                    goto adjust;
                }
                if (!checkIntersect__11clSegment2DFPC11clSegment2DPC11clSegment2D(&segmentB,&movement)) goto adjust;
                SOLVE(hitD,segmentB)
                if (!hitD.failed) {
                    if (hitD.pValid && hitD.qValid) { pointB = hitD.p; goto adjust; }
                    if (hitD.pValid) { pointB = hitD.p; goto adjust; }
                    if (hitD.qValid) { pointB = hitD.q; goto adjust; }
                    pointB = extendedB;
                } else pointB = extendedB;
            }
        }
adjust:
        add(pointA, normal*lbl_805A1BD8);
        add(pointB, normal*lbl_805A1BD8);
next:
        offset += 0x10;
        ++i;
    }
    if (found) {
        setVec(previous,F(arg,0x4c),F(arg,0x50));
        Vec2f::copy(finalA,pointA-previous);
        Vec2f::copy(finalB,pointB-previous);
        float a = norm(finalA);
        float b = norm(finalB);
        result.m_x = (a < b ? pointA : pointB).m_x;
        result.m_y = (a < b ? pointA : pointB).m_y;
        F(arg,0x34) = result.m_x;
        F(arg,0x38) = result.m_y;
    }
    return found;
}
}

// TODO: clean up, give variables real names
namespace jj_80082544 {
extern "C" void deallocateChunk__14hkThreadMemoryFPvii(void*, void*, unsigned int, int);
extern "C" void* __dt__16grCollCollectionFv(char*, int);
extern "C" void __dl__FPv(void*);
extern "C" void* s_instance__14hkThreadMemory;

struct Array {
    void* data;
    int size;
    unsigned int raw;
    unsigned int rawValue() const { return raw; }
};
struct Child {
    char pad[0x1a];
    unsigned short value;
};
struct Object {
    Array a;
    int unkC;
    Child* child;
    char pad[0xc];
    Array b;
    Array c;
};
extern "C" Object* __dt__13ph2ndaryWorldFv(Object* self, int flag) {
    if (self) {
        self->child->value = 0;
        if (self->child) {
            __dt__16grCollCollectionFv((char*)self->child, 1);
            self->child = 0;
        }
        if (!(self->a.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->a.data, (self->a.rawValue() & 0x3fffffff) * 12, 0x15);
        }
        self->a.data = 0;
        self->a.size = 0;
        self->a.raw = (self->a.raw & 0x40000000) | 0x80000000;
        if (!(self->c.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->c.data, self->c.rawValue() << 2, 0x15);
        }
        self->c.data = 0;
        self->c.size = 0;
        self->c.raw = (self->c.raw & 0x40000000) | 0x80000000;
        if (!(self->b.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->b.data, self->b.rawValue() << 2, 0x15);
        }
        self->b.data = 0;
        self->b.size = 0;
        self->b.raw = (self->b.raw & 0x40000000) | 0x80000000;
        if ((unsigned int)self + 0x2c != 0 && !(self->c.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->c.data, self->c.rawValue() << 2, 0x15);
        }
        if ((unsigned int)self + 0x20 != 0 && !(self->b.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->b.data, self->b.rawValue() << 2, 0x15);
        }
        if (self != 0 && !(self->a.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->a.data, (self->a.rawValue() & 0x3fffffff) * 12, 0x15);
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_800851C8 {

using namespace nw4r::math;

struct Node;
struct Link {
    Node* parent;
    Node* child;
    VEC3 axis0;
    f32 limit0;
    VEC3 axis1;
    VEC3 axis2;
    f32 limit1;
    f32 limit2;
};
struct Node {
    s32 kind;
    char pad04[0x24];
    VEC3 initial;
    VEC3 position;
    VEC3 anchor;
    VEC3 previous;
    VEC3 oldAnchor;
    char pad64[0x20];
    f32 length;
    char pad88[0x28];
    f32 weight;
    char padB4[0x0c];
    f32 blend;
    f32 gravityThreshold;
    char padC8[8];
    f32 time;
    f32 duration;
    char padD8[4];
    MTX34 matrix;
    char pad10C[0x60];
    MTX34 localMatrix;
    char pad19C[0x28];
    u8 matrixFlag;
    char pad1C5[0x13];
    VEC3 velocity;
    char pad1E4[8];
    f32 disturbance;
    char pad1F0[5];
    u8 movementFlag;
    u8 collisionFlag;
    char pad1F7;
    Link* parent;
    Link** children;
    s32 childCount;
};
struct Context {
    char pad00[0x48];
    f32 scale;
};
extern "C" {
void PSMTXIdentity(MTX34*);
void PSMTXInverse(const MTX34*, MTX34*);
void PSMTXConcat(const MTX34*, const MTX34*, MTX34*);
void PSMTXTransApply(const MTX34*, MTX34*, f32, f32, f32);
void PSMTXScaleApply(const MTX34*, MTX34*, f32, f32, f32);
void copy__6MatrixCFP6Matrix(const MTX34*, MTX34*);
void fn_8003E5B4(MTX34*);
void getScalingFactor__FP6MatrixP5Vec3f(const MTX34*, VEC3*);
void getNWMatrixSeparation__6phMathFPCQ34nw4r4math5MTX34PQ34nw4r4math5MTX34PQ34nw4r4math5MTX34(const MTX34*, MTX34*, MTX34*);
f32 getAngleForNW2Vector__6phMathFPQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(VEC3, VEC3);
void fn_8009BC34(MTX34*, VEC3, const f32&);
void PSVECNormalize(const VEC3*, VEC3*);
f32 PSVECMag(const VEC3*);
void PSVECCrossProduct(const VEC3*, const VEC3*, VEC3*);
s32 fn_800879FC(Context*, Node*, u8, s32);
void fn_80088FB8(Context*, Node*, s32);
void updateMatrix__12ph2ndaryLineFPCQ34nw4r4math5MTX34PQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(Node*, const MTX34*, VEC3*, VEC3*);
void updateMatrixForMyPosture__12ph2ndaryLineFv(Node*);
s32 memcmp(const void*, const void*, u32);
extern "C" const f32 lbl_805A1BB8;
extern "C" const f32 lbl_805A1BBC;
extern "C" const f32 lbl_805A1BD8;
extern "C" const f32 lbl_805A1BEC;
extern "C" const f32 lbl_805A1BF0;
extern "C" const f32 lbl_805A1C10;
extern "C" const f32 lbl_805A1C14;
extern "C" const f32 lbl_805A1C18;
extern "C" const f32 lbl_805A1C1C;
}
static inline bool different(const MTX34& a, const MTX34& b) {
    return memcmp(&a, &b, 0x30) != 0;
}
static inline bool isSmall(f32 value) {
    bool result = false;
    if (f32(fabs(value)) < lbl_805A1BF0)
        result = true;
    return result;
}
static inline bool isNan(f32 value) {
    u32 bits = *(u32*)&value;
    bool result = false;
    if (((bits >> 23) & 255) == 255 && (bits & 0x7fffff) != 0)
        result = true;
    return result;
}
static inline bool matrixIsNan(const MTX34& matrix) {
    bool result = isNan(matrix._00);
    result = result || isNan(matrix._01);
    result = result || isNan(matrix._02);
    result = result || isNan(matrix._03);
    result = result || isNan(matrix._10);
    result = result || isNan(matrix._11);
    result = result || isNan(matrix._12);
    result = result || isNan(matrix._13);
    result = result || isNan(matrix._20);
    result = result || isNan(matrix._21);
    result = result || isNan(matrix._22);
    result = result || isNan(matrix._23);
    return result;
}
extern "C" s32 operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(
    Context* self, Node* node, s32 arg2, f32* scale,
    s32 useParentPosition, s32 useInitial, s32 suppressMovement,
    s32 conditionalParent, u8 collisionMode, u8 timeMode,
    u8 randomize, u8 constrain)
{
    s32 offset;
    s32 result = 0;
    s32 hit = 0;
    s32 moved = 0;
    MTX34 identity;
    MTX34 parentMatrix, normalizedParent, scaled, normalizedScale;
    MTX34 inverse, positionMatrix, anchorMatrix, rotation, unusedTranslation;
    MTX34 localRotation, localScale, transformed;
    MTX34 correctionResult, correctionCopy, correctionSecond, correctionThird;
    MTX34 local, kindLocal, translated, rotationResult;
    VEC2 contact;
    PSMTXIdentity(&identity);
    f32 time = node->time;
    f32 duration = node->duration;
    if (lbl_805A1BB8 != node->weight &&
        (timeMode != 2 || time < duration * lbl_805A1C10) &&
        node->parent != 0)
    {
        parentMatrix = node->parent->parent->matrix;
        if (constrain) {

            VEC3 unit(lbl_805A1BBC, lbl_805A1BBC, lbl_805A1BBC);
            copy__6MatrixCFP6Matrix(&parentMatrix, &normalizedParent);
            fn_8003E5B4(&normalizedParent);
            scaled = normalizedParent;
            PSMTXScaleApply(&scaled, &scaled, unit.x, unit.y, unit.z);
            translated = scaled;
            translated._03 = parentMatrix._03;
            translated._13 = parentMatrix._13;
            translated._23 = parentMatrix._23;
            parentMatrix = translated;
        }
        if (node->kind == 0) {
            VEC3 target;
            if (useParentPosition)
                target = node->parent->parent->position;
            else if (lbl_805A1BB8 != node->parent->parent->weight)
                target = node->parent->parent->position;
            else if (useInitial)
                target = node->initial;
            else
                target = node->anchor;
            VEC3 delta = target - node->anchor;
            node->anchor += delta;
            if (randomize) {
                f32 old = node->disturbance;
                f32 adjustment;
                if (lbl_805A1BBC * randf() > lbl_805A1C14) {
                    if (old < lbl_805A1BB8)
                        adjustment = old - self->scale *
                            (lbl_805A1BD8 * (lbl_805A1BBC * randf()));
                    else
                        adjustment = old + self->scale *
                            (lbl_805A1BD8 * (lbl_805A1BBC * randf()));
                } else {
                    adjustment = lbl_805A1BB8;
                }
                node->disturbance = node->disturbance - adjustment;
                node->anchor.y += node->disturbance;
            }
            ((ph2ndaryWorld*)self)->setNodeWindArray((ph2ndaryLine*)node); // ph2ndaryWorld::setNodeWindArray
            bool limited = f32(fabs(node->gravityThreshold)) >= lbl_805A1C18;
            if (!limited) {
                node->position += VEC3(lbl_805A1BB8, lbl_805A1BEC, lbl_805A1BB8) *
                    node->weight * *scale * self->scale;
            }
            VEC3 direction = node->position - node->anchor;
            if (lbl_805A1BB8 != PSVECMag(&direction))
                PSVECNormalize(&direction, &direction);
            node->position = node->anchor + direction * node->length;
            if (node->collisionFlag)
                fn_80088FB8(self, node, arg2);
            if (constrain &&
                (node->childCount == 0 ||
                 (node->childCount != 0 && node->children[0]->child->kind != 0)))
                hit = ((ph2ndaryWorld*)self)->checkCollisionHit((ph2ndaryLine*)node, collisionMode, (Vec2f*)&contact);
            moved = fn_800879FC(self, node, constrain, 0);
            if (!suppressMovement) {
                if (hit) moved = 1;
                if (!node->movementFlag) moved = 1;
            } else {
                moved = 0;
            }
            VEC3 oldStart;
            VEC3 oldEnd;
            updateMatrix__12ph2ndaryLineFPCQ34nw4r4math5MTX34PQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node, &node->localMatrix, &oldStart, &oldEnd);
            VEC3 matrixScale;
            copy__6MatrixCFP6Matrix(&parentMatrix, &normalizedScale);
            getScalingFactor__FP6MatrixP5Vec3f(&normalizedScale, &matrixScale);
            if (isSmall(matrixScale.x) ||
                isSmall(matrixScale.y) ||
                isSmall(matrixScale.z))
                parentMatrix = identity;
            PSMTXInverse(&parentMatrix, &inverse);
            PSMTXTransApply(&identity, &positionMatrix,
                        node->position.x, node->position.y, node->position.z);
            PSMTXTransApply(&identity, &anchorMatrix,
                        node->anchor.x, node->anchor.y, node->anchor.z);
            PSMTXConcat(&inverse, &positionMatrix, &positionMatrix);
            PSMTXConcat(&inverse, &anchorMatrix, &anchorMatrix);
            VEC3 localPosition;
            localPosition.x = positionMatrix._03;
            localPosition.y = positionMatrix._13;
            localPosition.z = positionMatrix._23;
            VEC3 localAnchor;
            localAnchor.x = anchorMatrix._03;
            localAnchor.y = anchorMatrix._13;
            localAnchor.z = anchorMatrix._23;
            VEC3 oldDirection = oldStart - oldEnd;
            VEC3 newDirection = localPosition - localAnchor;
            if (limited) {
                VEC3 difference;
                difference = newDirection - oldDirection;
                difference *= node->blend;
                newDirection = oldDirection + difference;
            }
            f32 angle = getAngleForNW2Vector__6phMathFPQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(oldDirection, newDirection);
            VEC3 axis;
            PSVECCrossProduct(&oldDirection, &newDirection, &axis);
            fn_8009BC34(&rotationResult, axis, angle);
            rotation = rotationResult;
            PSMTXTransApply(&identity, &unusedTranslation,
                        localAnchor.x, localAnchor.y, localAnchor.z);
            if (different(rotation, identity)) {
                getNWMatrixSeparation__6phMathFPCQ34nw4r4math5MTX34PQ34nw4r4math5MTX34PQ34nw4r4math5MTX34(&node->localMatrix, &localRotation, &localScale);
                PSMTXConcat(&rotation, &localScale, &transformed);
                VEC3 start;
                VEC3 end;
                updateMatrix__12ph2ndaryLineFPCQ34nw4r4math5MTX34PQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node, &transformed, &start, &end);
                VEC3 currentDirection = start - end;
                if (!constrain) {
                    f32 currentAngle = getAngleForNW2Vector__6phMathFPQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node->parent->axis0, currentDirection);
                    if (currentAngle > node->parent->limit0) {
                        VEC3* reference = &node->parent->axis0;
                        f32 correction = currentAngle - ((f32*)reference)[3];
                        VEC3 correctionAxis;
                        PSVECCrossProduct(reference, &currentDirection, &correctionAxis);
                        fn_8009BC34(&correctionResult, correctionAxis, -correction);
                        correctionCopy = correctionResult;
                        PSMTXConcat(&correctionCopy, &transformed, &transformed);
                        updateMatrix__12ph2ndaryLineFPCQ34nw4r4math5MTX34PQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node, &transformed, &start, &end);
                        currentDirection = start - end;
                    }
                }
                if (!constrain) {
                    f32 currentAngle = getAngleForNW2Vector__6phMathFPQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node->parent->axis1, currentDirection);
                    if (currentAngle < lbl_805A1C1C) {
                        f32 difference = lbl_805A1C1C - currentAngle;
                        if (difference > node->parent->limit1) {
                            f32 correction = difference - node->parent->limit1;
                            VEC3 correctionAxis;
                            PSVECCrossProduct(&node->parent->axis1, &currentDirection, &correctionAxis);
                            fn_8009BC34(&correctionSecond, correctionAxis, correction);
                            PSMTXConcat(&correctionSecond, &transformed, &transformed);
                        }
                    } else {
                        currentAngle = getAngleForNW2Vector__6phMathFPQ34nw4r4math4VEC3PQ34nw4r4math4VEC3(node->parent->axis2, currentDirection);
                        f32 limit = node->parent->limit2;
                        f32 difference = lbl_805A1C1C - currentAngle;
                        limit = f32(fabs(limit));
                        if (difference > limit) {
                            f32 correction = difference - limit;
                            VEC3 correctionAxis;
                            PSVECCrossProduct(&node->parent->axis2, &currentDirection, &correctionAxis);
                            fn_8009BC34(&correctionThird, correctionAxis, correction);
                            PSMTXConcat(&correctionThird, &transformed, &transformed);
                        }
                    }
                }
                PSMTXConcat(&localRotation, &transformed, &transformed);
                local = transformed;
                if (node->matrixFlag) {
                    if (conditionalParent) {
                        if (lbl_805A1BB8 != node->parent->parent->weight)
                            node->matrix = parentMatrix;
                    } else {
                        node->matrix = parentMatrix;
                    }
                } else {
                    PSMTXConcat(&parentMatrix, &local, &node->matrix);
                }
                updateMatrixForMyPosture__12ph2ndaryLineFv(node);
            } else {
                if (matrixIsNan(node->localMatrix)) {}
                PSMTXConcat(&parentMatrix, &node->localMatrix, &node->matrix);
                updateMatrixForMyPosture__12ph2ndaryLineFv(node);
            }
        } else {
            kindLocal = node->localMatrix;
            PSMTXConcat(&parentMatrix, &kindLocal, &node->matrix);
            updateMatrixForMyPosture__12ph2ndaryLineFv(node);
        }
        VEC3 velocity;
        velocity = node->position - node->previous;
        node->velocity = velocity;
        node->previous = node->position;
        node->oldAnchor = node->anchor;
    } else {
        node->previous = node->position;
        node->oldAnchor = node->anchor;
    }
    s32 i = 0;
    offset = 0;
    for (; i < *(s32*)((char*)node + 0x200); offset += 4, ++i) {
        if (*(s32*)((char*)node->children + offset) != 0)
            result = operationGravity__13ph2ndaryWorldFP12ph2ndaryLineP12ph2ndaryLinePCfiiiiUcUcUcUc(self,
                                 (*(Link**)((char*)node->children + offset))->child, arg2, scale,
                                 useParentPosition, useInitial, 0,
                                 conditionalParent, collisionMode, timeMode,
                                 randomize, constrain);
    }
    if (result % 10 != 0 && result / 10 != 0)
        return result;
    if (result % 10 == 0) {
        if (hit) result += 2;
        else if (moved &&
                 (node->childCount == 0 ||
                  (node->childCount != 0 && node->children[0]->child->kind != 0)))
            result += 1;
    }
    if (result / 10 == 0 && moved) {
        if ((lbl_805A1BB8 != node->weight && node->parent != 0) || node->kind != 0) {
            if (node->parent == 0 || node->parent->parent->kind == 0)
                goto done;
        }
        result += 10;
    }
done:
    return result;
}
}

// Swings a weapon line from its rest direction (+x) to the gravity direction, then updates its children. A line that
// has no weight takes over its parent's posture. Map name: operationGravityWeapon.
int ph2ndaryWorld::operationGravityWeapon(ph2ndaryLine* line) {
    using namespace jj_800851C8;
    if (0.0f != line->unkB0 || !line->m_block) {
        MTX34 identity;
        MTX34 world;
        MTX34 inverse;
        MTX34 anchorMtx;
        MTX34 tipMtx;
        MTX34 originMtx;
        MTX34 lengthMtx;
        MTX34 localAnchorMtx;
        MTX34 localTipMtx;
        MTX34 translation;
        MTX34 rotation;
        MTX34 rotatedOrigin;
        MTX34 rotatedLength;
        MTX34 anchorResult;
        MTX34 tipResult;
        PSMTXIdentity(&identity);
        VEC3 zero(0.0f, 0.0f, 0.0f);
        VEC3 axisX(1.0f, 0.0f, 0.0f);
        VEC3 anchor = line->unk40;
        VEC3 tip = line->unk34;
        VEC3 origin(0.0f, 0.0f, 0.0f);
        VEC3 length(line->unk80, 0.0f, 0.0f);
        if (line->m_block) {
            anchor += line->m_block->m_parent->unk34 - line->unk40;
        }
        VEC3 gravity(0.0f, -0.098f, 0.0f);
        gravity *= line->unkB0;
        tip += gravity * m_unk48;
        VEC3 direction = tip - anchor;
        if (0.0f != PSVECMag(&direction)) {
            PSVECNormalize(&direction, &direction);
        }
        tip = anchor + direction * line->unk80;
        if ((!unk3C || !unk40) && 0.0f != line->unkB0 && line->m_block) {
            line->unk40 = anchor;
            line->unk34 = tip;
            if (fn_800879FC((Context*)this, (Node*)line, 1, 1)) {
                anchor = line->unk40;
                tip = line->unk34;
                unk38 = 0;
            }
        }
        world = identity;
        if (line->m_block) {
            world = line->m_block->m_parent->unkDC;
        } else {
            VEC3 offset = anchor - zero;
            PSMTXTransApply(&identity, &world, offset.x, offset.y, offset.z);
        }
        PSMTXInverse(&world, &inverse);
        PSMTXTransApply(&identity, &anchorMtx, anchor.x, anchor.y, anchor.z);
        PSMTXTransApply(&identity, &tipMtx, tip.x, tip.y, tip.z);
        PSMTXTransApply(&identity, &originMtx, origin.x, origin.y, origin.z);
        PSMTXTransApply(&identity, &lengthMtx, length.x, length.y, length.z);
        PSMTXConcat(&inverse, &anchorMtx, &localAnchorMtx);
        PSMTXConcat(&inverse, &tipMtx, &localTipMtx);
        VEC3 localAnchor;
        localAnchor.x = localAnchorMtx._03;
        localAnchor.y = localAnchorMtx._13;
        localAnchor.z = localAnchorMtx._23;
        VEC3 localTip;
        localTip.x = localTipMtx._03;
        localTip.y = localTipMtx._13;
        localTip.z = localTipMtx._23;
        VEC3 offset = localAnchor - zero;
        PSMTXTransApply(&identity, &translation, offset.x, offset.y, offset.z);
        rotation = identity;
        VEC3 restDirection = axisX;
        VEC3 localDirection = localTip - localAnchor;
        f32 angle = phMath::getAngleForNW2Vector(&(VEC3&)VEC3(restDirection), &(VEC3&)VEC3(localDirection));
        if (!(PSVECMag(&localDirection) < 0.00001f)) {
            if (f32(fabs(angle)) < 3.1101768f) {
                PSVECNormalize(&restDirection, &restDirection);
                PSVECNormalize(&localDirection, &localDirection);
                VEC3 axis;
                PSVECCrossProduct(&restDirection, &localDirection, &axis);
                MTX34 axisRotation;
                fn_8009BC34(&axisRotation, axis, angle);
                rotation = axisRotation;
                if (matrixIsNan(rotation)) {}
            } else {
                MTX34RotXYZRad(&rotation, 0.0f, 0.0f, angle);
            }
        }
        PSMTXConcat(&rotation, &originMtx, &rotatedOrigin);
        PSMTXConcat(&rotation, &lengthMtx, &rotatedLength);
        PSMTXConcat(&translation, &rotatedOrigin, &rotatedOrigin);
        PSMTXConcat(&translation, &rotatedLength, &rotatedLength);
        PSMTXConcat(&world, &rotatedOrigin, &anchorResult);
        PSMTXConcat(&world, &rotatedLength, &tipResult);
        VEC3 newAnchor;
        newAnchor.x = anchorResult._03;
        newAnchor.y = anchorResult._13;
        newAnchor.z = anchorResult._23;
        VEC3 newTip;
        newTip.x = tipResult._03;
        newTip.y = tipResult._13;
        newTip.z = tipResult._23;
        if (line->m_winding && line->m_block) {
            line->unkDC = line->m_block->m_parent->unkDC;
            line->unk40 = line->m_block->m_parent->unk40;
            line->unk34 = line->m_block->m_parent->unk34;
        } else {
            line->unkDC = anchorResult;
            line->unk40 = newAnchor;
            line->unk34 = newTip;
        }
        if (unk38) {
            VEC3 velocity;
            velocity = line->unk34 - line->unk4C;
            line->unk1D8 = velocity;
        } else {
            line->unk1D8 = VEC3(0.0f, 0.0f, 0.0f);
        }
        line->unk4C = line->unk34;
        line->unk58 = line->unk40;
    } else if (line->m_block) {
        line->unkDC = line->m_block->m_parent->unkDC;
        line->unk40 = line->m_block->m_parent->unk40;
        line->unk34 = line->m_block->m_parent->unk34;
        line->unk4C = line->unk34;
        line->unk58 = line->unk40;
    }
    if (!unk39) {
        line->unk1D8 = VEC3(0.0f, 0.0f, 0.0f);
    }
    for (int i = 0; i < line->m_array.m_size; i++) {
        Link* link = ((Link**)line->m_array.m_data)[i];
        if (link) {
            operationGravityWeapon((ph2ndaryLine*)link->child);
        }
    }
    return 0;
}

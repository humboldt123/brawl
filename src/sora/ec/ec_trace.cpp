#include <types.h>
// BYTES: the inline forms of mt/mt_vector.h this unit expands (each paired-single value in its own register variable);
// init passes the Vec3f constructor to the array new.
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_CTOR_IN_UNIT
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_SUB_FRESH_REGS
#include <mt/mt_vector.h>
#include <math.h>
#include <mt/mt_trig.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <ec/ec_trace.h>
#include <gf/gf_camera.h>
#include <gf/gf_draw.h>
#include <nw4r/math/math_arithmetic.h>
#include <mt/mt_matrix.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/GX/GXVert.h>
#include <revolution/GX.h>
#include <sr/sr_common.h>

struct ecMgr {
    void endEffect(u32 arg0);
};

extern ecMgr* g_ecMgr;
extern "C" void fn_8001AA88(GXTexObj* texObj, nw4r::g3d::ResTex tex); // map name: gfTexObjSetResTex
extern "C" void GXInitTexObjWrapMode(GXTexObj* obj, GXTexWrapMode wrapS, GXTexWrapMode wrapT); // SDK function, not in the header
extern "C" int fn_8005F79C(ecMgr*); // map name: ecMgr::getFlatMode
// HYPOTHESIS: DOL helpers (map: unnamed). fn_800613B8 builds a node's world matrix from a model, a node index and an
// extra scale/rotation/translation; fn_8003ECA0 sets a matrix to a rotation by Euler angles.
extern "C" void fn_800613B8(Matrix* out, u32 model, u16 node, const Vec3f* scale, const Vec3f* rot,
                            const Vec3f* trans);
extern "C" void fn_8003ECA0(Matrix* mtx, float x, float y, float z);
// HYPOTHESIS: Matrix::rotX (map name; unnamed in symbols.txt).
extern "C" void fn_8003EA9C(Matrix* mtx, float angle);

void make_pos_tbl(Vec3f* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div);
void create_new_seg2(tag_TraceBuf* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle);
void create_new_seg2_test(tag_TraceBuf* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, f32 rate);

// HYPOTHESIS: end is an inline member in the original's header; update_just has it inlined.
inline void ecTrace::endInline(u32 p1, u32 p2) {
    f32 ratio;

    if (unkF == 0) {
        if (p2 == 0) {
            unkF = 1;
            if (p1 == 0) {
                ratio = -1.0f;
            } else {
                ratio = -1.0f / (f32) p1;
            }
            unk78 = ratio;
            return;
        }
        unk7C = p2;
        unk80 = p1;
        return;
    }
    if (unkF == 1) {
        if (p1 == 0) {
            ratio = -1.0f;
        } else {
            ratio = -1.0f / (f32) p1;
        }
        unk78 = ratio;
    }
}

inline void ecTrace::setPoint(s32 idx) {
    Vec3f* p4;
    tag_TraceBuf* pt = &unk0[idx];
    Vec3f scale(1.0f, 1.0f, 1.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    Vec3f trans(0.0f, 0.0f, 0.0f);
    Matrix mtx(true);
    fn_800613B8(&mtx, unk44, unk48, &scale, &rot, &trans);
    PSMTXMultVec(mtx.m, (const Vec*) &unk4C, (Vec*) &pt->a);
    p4 = unk4;
    if (p4 != NULL) {
        Vec3f angles;
        mtx.getRotate(&angles);
        Matrix rmtx(true);
        fn_8003ECA0(&rmtx, angles.m_x, angles.m_y, angles.m_z);
        rmtx.mulPos(&unk64, &p4[idx]);
    }
    fn_800613B8(&mtx, unk44, unk4A, &scale, &rot, &trans);
    PSMTXMultVec(mtx.m, (const Vec*) &unk58, (Vec*) &pt->b);
}

ecTrace::ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6) {
    unk30 = -1;
    unk34 = -1;
    unk38 = -1;
    unk3C = -1;
    unk40 = nw4r::g3d::ResTex(NULL);
    unk8 = p1 + 1;
    unk70 = p5;
    init();
    unkE |= 1;
    if (p6 != 0) {
        unkE |= 2;
    }
    unk44 = p2;
    unk48 = (s16) p3;
    unk4A = (s16) p4;
}

ecTrace::ecTrace(u32 p1, const nw4r::g3d::ResTex& p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7) {
    unk30 = -1;
    unk34 = -1;
    unk38 = -1;
    unk3C = -1;
    unk40 = nw4r::g3d::ResTex(NULL);
    unk8 = p1 + 1;
    unk70 = p6;
    init();
    if (p7 != 0) {
        unkE |= 2;
    }
    unk40 = p2;
    unk44 = p3;
    unk48 = (s16) p4;
    unk4A = (s16) p5;
}

// Allocates the segment buffer (and the direction buffer of a tube trace) and resets the state; always returns true.
bool ecTrace::init() {
    unk0 = NULL;
    unk4 = NULL;
    if (unk8 - 1 >= 2) {
        unk0 = new (Heaps::Effect) tag_TraceBuf[unk8];
        if (unk70 != 0) {
            unk4 = new (Heaps::Effect) Vec3f[unk8];
            if (unk4 == NULL) {
                if (unk0 != NULL) {
                    delete[] unk0;
                    unk0 = NULL;
                }
            } else {
                unk64 = Vec3f(0.0f, 0.0f, 1.0f);
            }
        }
    }
    unkF = 0;
    unk10 = 0;
    unkE = 0;
    if (fn_8005F79C(g_ecMgr) != 0) {
        unkE |= 8;
    }
    unk38 = -1;
    unk3C = -1;
    unkA = 0;
    unkC = 0;
    unk2C = 0;
    unk30Color = unk38Color;
    unk34Color = unk3CColor;
    unk14 = 1.0f;
    unk74 = 1.0f;
    unk4C = unk58 = Vec3f(0.0f, 0.0f, 0.0f);
    unk7C = 0;
    unk18 = 0.0f;
    return true;
}

ecTrace::~ecTrace() {
    if (unk0 != NULL) {
        delete[] unk0;
        unk0 = NULL;
    }
    if (unk4 != NULL) {
        delete[] unk4;
        unk4 = NULL;
    }
    g_ecMgr->endEffect(unk2C);
}

bool ecTrace::update_just() {
    s32 last = unk8 - 1;
    if (!(unkE & 0x10)) {
        if (unkA < last) {
            unkA++;
        }
        if (unk0 != NULL) {
            unkC++;
            if (unkC >= unk8) {
                unkC = 0;
            }
            setPoint(unkC);
        }
        unk18 = 0.0f;
        unkE &= ~4;
    }
    unk10++;
    if (unkF == 0) {
        if (unk7C != 0 && --unk7C == 0) {
            endInline(unk80, 0);
        }
    } else if (unkF == 1) {
        if ((unk14 += unk78) <= 0.0f) {
            return false;
        }
    }
    return true;
}

void ecTrace::update_odd(f32 p1) {
    if (!(unkE & 0x10)) {
        if (unk0 != NULL) {
            s32 idx = unkC + 1;
            if (idx >= unk8) {
                idx = 0;
            }
            setPoint(idx);
        }
        unk18 += p1;
        unkE |= 4;
    }
}

// HYPOTHESIS: how finely a trace segment is subdivided for its bend angle.
static inline s32 traceTubeDivisions(f32 angle) {
    if (angle < 0.049087387f) {
        return 0;
    } else if (angle < 0.09817477f) {
        return 1;
    } else if (angle < 0.19634955f) {
        return 3;
    } else if (angle < 0.3926991f) {
        return 7;
    }
    return 15;
}

// HYPOTHESIS: the original inlines Vec3f::angle and Vec3f::length here; their bodies are written like mt_vector.cpp's angle and
// the header's Vec2f::length.
inline float Vec3f::angle(const Vec3f* v) const {
    float angle;
    float lengthProduct = lengthSq() * v->lengthSq();
    if (lengthProduct == 0.0f) {
        angle = 0.0f;
    } else {
        float dot = m_x * v->m_x + m_y * v->m_y + m_z * v->m_z;
        float cosine = dot * rsqrtf(lengthProduct);
        cosine = nw4r::math::FSelect(cosine - -1.0f, cosine, -1.0f);
        cosine = nw4r::math::FSelect(cosine - 1.0f, 1.0f, cosine);
        angle = acosf(cosine);
    }
    return angle;
}

inline float Vec3f::length() {
    float lengthSquared = lengthSq();
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

void ecTrace::renderXlu() {
    if (unk0 == NULL) {
        return;
    }
    if (unkA < 1 || (unkA == 1 && !(unkE & 4))) {
        return;
    }
    gfCameraManager::getManager()->m_cameras[0].setGX();
    if (unkE & 1) {
        gfDrawSetVtxPosColorPrimEnvironment();
    } else {
        gfDrawSetVtxPosColorTexPrimEnvironment();
        GXTexObj texObj;
        fn_8001AA88(&texObj, unk40);
        GXInitTexObjWrapMode(&texObj, GX_CLAMP, GX_REPEAT);
        GXLoadTexObj(&texObj, GX_TEXMAP0);
    }
    if (unkE & 2) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    }
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(true, GX_LEQUAL, false);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    s32 newest;
    s32 savedIndex = -1;
    tag_TraceBuf saved;
    s32 count;
    f32 start;
    f32 len;
    s32 size = unk8;
    s32 last = size - 1;
    if (unkE & 4) {
        newest = unkC + 1;
        if (newest >= size) {
            newest -= size;
        }
        count = unkA;
        start = unk18 - 1.0f;
        if (count == last) {
            // The oldest segment is shortened for this frame only.
            savedIndex = unkC + 2;
            if (savedIndex >= size) {
                savedIndex -= size;
            }
            __memcpy(&saved, &unk0[savedIndex], sizeof(tag_TraceBuf));
            tag_TraceBuf shortened;
            tag_TraceBuf* oldest = &unk0[savedIndex];
            create_new_seg2_test(&shortened, oldest,
                                 savedIndex + 1 >= size ? unk0 : oldest + 1, NULL, unk18);
            oldest = &unk0[savedIndex];
            // BYTES: the two points are copied as words, one after the other.
            __memcpy(&oldest->a, &shortened.a, sizeof(Vec3f));
            __memcpy(&oldest->b, &shortened.b, sizeof(Vec3f));
            len = (f32)(count - 1);
        } else {
            len = (f32)count + start;
        }
    } else {
        count = unkA - 1;
        newest = unkC;
        start = 0.0f;
        len = (f32)count;
    }
    if (unk4 == NULL) {
        f32* angles = new (Heaps::Tmp) f32[count];
        s32 total = 0;
        if (angles != NULL) {
            s32 i;
            s32 n;
            f32* out = angles;
            tag_TraceBuf* seg = &unk0[newest];
            for (i = newest, n = 0; i >= 0 && n < count; i--, seg--, n++, out++) {
                tag_TraceBuf* prev = i > 0 ? seg - 1 : &unk0[unk8 - 1];
                Vec3f dirB;
                Vec3f dirA;
                dirA = seg->b - seg->a;
                dirB = prev->b - prev->a;
                *out = dirA.angle(&dirB);
                total += traceTubeDivisions(*out);
            }
            if (n < count) {
                i = unk8 - 1;
                seg = &unk0[i];
                // BYTES: the second test of the same compare is in the original.
                if (n < count) {
                    for (; n < count; i--, seg--, n++, out++) {
                        tag_TraceBuf* prev = i > 0 ? seg - 1 : &unk0[unk8 - 1];
                        Vec3f dirB;
                        Vec3f dirA;
                        dirA = seg->b - seg->a;
                        dirB = prev->b - prev->a;
                        *out = dirA.angle(&dirB);
                        total += traceTubeDivisions(*out);
                    }
                }
            }
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, (count + total + 1) * 2);
            f32* angle = angles;
            seg = &unk0[newest];
            for (n = 0; newest > 0 && n < count; newest--, seg--, n++, angle++) {
                make_vtx(seg, seg - 1, angle, traceTubeDivisions(*angle), (f32)n + start, len);
            }
            if (newest == 0) {
                if (n < count) {
                    make_vtx(seg, &unk0[unk8 - 1], angle, traceTubeDivisions(*angle), (f32)n + start, len);
                } else {
                    make_vtx(seg, &unk0[unk8 - 1], angle, 0, (f32)n + start, len);
                }
                n++;
                angle++;
                seg = &unk0[unk8 - 1];
            }
            for (; n < count; seg--, n++, angle++) {
                make_vtx(seg, seg - 1, angle, traceTubeDivisions(*angle), (f32)n + start, len);
            }
            if (n <= count) {
                make_vtx(seg, seg - 1, angle, 0, (f32)n + start, len);
            }
        }
        if (angles != NULL) {
            delete[] angles;
        }
    } else {
        f32* angles = new (Heaps::Tmp) f32[count];
        Vec3f* rotations = new (Heaps::Tmp) Vec3f[count + 1];
        Vec3f* positions = NULL;
        s32 total = 0;
        do {
            if (angles == NULL || rotations == NULL) {
                break;
            }
            s32 i;
            s32 n;
            f32* out = angles;
            Vec3f* rotation = rotations;
            tag_TraceBuf* seg = &unk0[newest];
            Vec3f* direction = &unk4[newest];
            for (i = newest, n = 0; i >= 0 && n < count; i--, seg--, direction--, n++, out++, rotation++) {
                tag_TraceBuf* prev = i > 0 ? seg - 1 : &unk0[unk8 - 1];
                Vec3f dirB;
                Vec3f dirA;
                dirA = seg->b - seg->a;
                dirB = prev->b - prev->a;
                *out = dirA.angle(&dirB);
                total += traceTubeDivisions(*out);
                // Euler angles that turn the y axis to the segment's direction and the z axis along its two points.
                // BYTES: across points at the temporary (also in the two copies below).
                {
                    Vec3f normal = *direction;
                    Vec3f* across = &(seg->b - seg->a);
                    Matrix mtx(true);
                    f32 y = atan2f(normal.m_x, normal.m_z);
                    mtx.setRotateY(-y);
                    mtx.mulPos(&normal, &normal);
                    mtx.mulPos(across, across);
                    f32 x = atan2f(normal.m_z, normal.m_y);
                    mtx.setRotateX(-x);
                    mtx.mulPos(&normal, &normal);
                    mtx.mulPos(across, across);
                    f32 z = atan2f(across->m_x, across->m_z);
                    mtx.setRotateY(-z);
                    rotation->m_y = y;
                    rotation->m_x = x;
                    rotation->m_z = z;
                }
            }
            if (n < count) {
                i = unk8 - 1;
                seg = &unk0[i];
                direction = &unk4[i];
                // BYTES: the second test of the same compare is in the original.
                if (n < count) {
                    for (; n < count; i--, seg--, direction--, n++, out++, rotation++) {
                        tag_TraceBuf* prev = i > 0 ? seg - 1 : &unk0[unk8 - 1];
                        Vec3f dirB;
                        Vec3f dirA;
                        dirA = seg->b - seg->a;
                        dirB = prev->b - prev->a;
                        *out = dirA.angle(&dirB);
                        total += traceTubeDivisions(*out);
                        {
                            Vec3f normal = *direction;
                            Vec3f* across = &(seg->b - seg->a);
                            Matrix mtx(true);
                            f32 y = atan2f(normal.m_x, normal.m_z);
                            mtx.setRotateY(-y);
                            mtx.mulPos(&normal, &normal);
                            mtx.mulPos(across, across);
                            f32 x = atan2f(normal.m_z, normal.m_y);
                            mtx.setRotateX(-x);
                            mtx.mulPos(&normal, &normal);
                            mtx.mulPos(across, across);
                            f32 z = atan2f(across->m_x, across->m_z);
                            mtx.setRotateY(-z);
                            rotation->m_y = y;
                            rotation->m_x = x;
                            rotation->m_z = z;
                        }
                    }
                }
            }
            if (i < 0) {
                seg = &unk0[unk8 - 1];
                direction = &unk4[unk8 - 1];
            }
            {
                Vec3f normal = *direction;
                Vec3f* across = &(seg->b - seg->a);
                Matrix mtx(true);
                f32 y = atan2f(normal.m_x, normal.m_z);
                mtx.setRotateY(-y);
                mtx.mulPos(&normal, &normal);
                mtx.mulPos(across, across);
                f32 x = atan2f(normal.m_z, normal.m_y);
                mtx.setRotateX(-x);
                mtx.mulPos(&normal, &normal);
                mtx.mulPos(across, across);
                f32 z = atan2f(across->m_x, across->m_z);
                mtx.setRotateY(-z);
                rotation->m_y = y;
                rotation->m_x = x;
                rotation->m_z = z;
            }
            if (total > 0) {
                positions = new (Heaps::Tmp) Vec3f[total];
                if (positions == NULL) {
                    break;
                }
                Vec3f* position = positions;
                f32* angle = angles;
                seg = &unk0[newest];
                s32 div;
                for (i = newest, n = 0; i > 0 && n < count; angle++, i--, seg--, position += div, n++) {
                    div = traceTubeDivisions(*angle);
                    make_pos_tbl(position, seg, seg - 1, angle, div);
                }
                if (i == 0) {
                    if (n < count) {
                        div = traceTubeDivisions(*angle);
                        make_pos_tbl(position, seg, &unk0[unk8 - 1], angle, div);
                        position += div;
                    } else {
                        make_pos_tbl(position, seg, &unk0[unk8 - 1], angle, 0);
                    }
                    n++;
                    angle++;
                    seg = &unk0[unk8 - 1];
                }
                for (; n < count; seg--, n++, angle++, position += div) {
                    div = traceTubeDivisions(*angle);
                    make_pos_tbl(position, seg, seg - 1, angle, div);
                }
                if (n <= count) {
                    make_pos_tbl(position, seg, seg - 1, angle, 0);
                }
            }
            for (s32 side = 0; side < unk70; side++) {
                GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, (count + total + 1) * 2);
                draw_tube(angles, rotations, side, positions, newest, count, start, len);
            }
        } while (false);
        if (angles != NULL) {
            delete[] angles;
        }
        if (rotations != NULL) {
            delete[] rotations;
        }
        if (positions != NULL) {
            delete[] positions;
        }
    }
    if (savedIndex >= 0) {
        __memcpy(&unk0[savedIndex].a, &saved.a, sizeof(Vec3f));
        __memcpy(&unk0[savedIndex].b, &saved.b, sizeof(Vec3f));
    }
}

void ecTrace::make_vtx(tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div, f32 frame, f32 len) {
    tag_TraceBuf buf[15];
    f32 span = 1.0f;
    s32 i;
    tag_TraceBuf* p;

    if (frame < 0.0f) {
        span = 1.0f + frame;
        frame = 0.0f;
    } else if (frame > len - 1.0f) {
        if (frame > len) {
            frame = len;
        }
        span = len - frame;
    }
    set_vtx(&a->a, &a->b, frame, len, 0.0f, 1.0f);
    if (div != 0) {
        switch (div) {
        case 1:
            create_new_seg2(&buf[0], a, b, angle);
            set_vtx(&buf[0].a, &buf[0].b, frame + 0.5f * span, len, 0.0f, 1.0f);
            break;
        case 3:
            create_new_seg2(&buf[1], a, b, angle);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], b, 0);
            p = buf;
            for (i = 0; i < 3; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 4.0f, len, 0.0f, 1.0f);
            }
            break;
        case 7:
            create_new_seg2(&buf[3], a, b, angle);
            create_new_seg2(&buf[1], a, &buf[3], 0);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], &buf[3], 0);
            create_new_seg2(&buf[5], &buf[3], b, 0);
            create_new_seg2(&buf[4], &buf[3], &buf[5], 0);
            create_new_seg2(&buf[6], &buf[5], b, 0);
            p = buf;
            for (i = 0; i < 7; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 8.0f, len, 0.0f, 1.0f);
            }
            break;
        case 15:
            create_new_seg2(&buf[7], a, b, angle);
            create_new_seg2(&buf[3], a, &buf[7], 0);
            create_new_seg2(&buf[11], &buf[7], b, 0);
            create_new_seg2(&buf[1], a, &buf[3], 0);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], &buf[3], 0);
            create_new_seg2(&buf[5], &buf[3], &buf[7], 0);
            create_new_seg2(&buf[4], &buf[3], &buf[5], 0);
            create_new_seg2(&buf[6], &buf[5], &buf[7], 0);
            create_new_seg2(&buf[13], &buf[11], b, 0);
            create_new_seg2(&buf[14], &buf[13], b, 0);
            create_new_seg2(&buf[12], &buf[11], &buf[13], 0);
            create_new_seg2(&buf[9], &buf[7], &buf[11], 0);
            create_new_seg2(&buf[8], &buf[7], &buf[9], 0);
            create_new_seg2(&buf[10], &buf[9], &buf[11], 0);
            p = buf;
            for (i = 0; i < 15; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 16.0f, len, 0.0f, 1.0f);
            }
            break;
        }
    }
}

// Writes the start points of the div segments that subdivide the bend from a to b to out.
void make_pos_tbl(Vec3f* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div) {
    tag_TraceBuf buf[15];

    if (div != 0) {
        s32 idx = -1;
        switch (div) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            break;
        case 1:
            create_new_seg2(&buf[0], a, b, angle);
            idx = 0;
            break;
        case 3:
            create_new_seg2(&buf[1], a, b, angle);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], b, 0);
            idx = 2;
            break;
        case 7:
            create_new_seg2(&buf[3], a, b, angle);
            create_new_seg2(&buf[1], a, &buf[3], 0);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], &buf[3], 0);
            create_new_seg2(&buf[5], &buf[3], b, 0);
            create_new_seg2(&buf[4], &buf[3], &buf[5], 0);
            create_new_seg2(&buf[6], &buf[5], b, 0);
            idx = 6;
            break;
        case 15:
            create_new_seg2(&buf[7], a, b, angle);
            create_new_seg2(&buf[3], a, &buf[7], 0);
            create_new_seg2(&buf[11], &buf[7], b, 0);
            create_new_seg2(&buf[1], a, &buf[3], 0);
            create_new_seg2(&buf[0], a, &buf[1], 0);
            create_new_seg2(&buf[2], &buf[1], &buf[3], 0);
            create_new_seg2(&buf[5], &buf[3], &buf[7], 0);
            create_new_seg2(&buf[4], &buf[3], &buf[5], 0);
            create_new_seg2(&buf[6], &buf[5], &buf[7], 0);
            create_new_seg2(&buf[13], &buf[11], b, 0);
            create_new_seg2(&buf[14], &buf[13], b, 0);
            create_new_seg2(&buf[12], &buf[11], &buf[13], 0);
            create_new_seg2(&buf[9], &buf[7], &buf[11], 0);
            create_new_seg2(&buf[8], &buf[7], &buf[9], 0);
            create_new_seg2(&buf[10], &buf[9], &buf[11], 0);
            idx = 14;
            break;
        }

        {
            tag_TraceBuf* src = &buf[idx];
            Vec3f* dst = &out[idx];
            for (u32 i = idx; (s32)i >= 0; i--) {
                dst->m_x = src->a.m_x;
                dst->m_y = src->a.m_y;
                dst->m_z = src->a.m_z;
                dst--;
                src--;
            }
        }
    }
}

void ecTrace::make_vtx_tube(const Vec3f* positions, const Vec3f* local, u32 div, Vec3f* origin, const Vec3f* rotations,
                            f32 frame, f32 texV0, f32 texV1, f32 len) {
    tag_TraceBuf buf[15];
    f32 span = 1.0f;

    if (frame < 0.0f) {
        span = 1.0f + frame;
        frame = 0.0f;
    } else if (frame > len - 1.0f) {
        if (frame > len) {
            frame = len;
        }
        span = len - frame;
    }
    Matrix mtx(true);
    mtx.setRotateY(rotations[0].m_y);
    fn_8003EA9C(&mtx, rotations[0].m_x);
    mtx.rotY(rotations[0].m_z);
    Vec3f p0;
    Vec3f p1;
    mtx.mulPos(&local[0], &p0);
    mtx.mulPos(&local[1], &p1);
    set_vtx(&(p0 + *origin), &(p1 + *origin), frame, len, texV0, texV1);
    if (div != 0 && div <= 15) {
        f32 step = 1.0f / (f32)(div + 1);
        Vec3f from = rotations[0];
        Vec3f to = rotations[1];
        // Each start angle half a turn or more away from its end angle is wrapped by a full turn (short way round).
        Vec3f diff;
        diff = from - to;
        if (nw4r::math::FAbs(diff.m_x) >= 3.1415927f) {
            if (from.m_x < to.m_x) {
                from.m_x += 6.2831855f;
            } else {
                from.m_x -= 6.2831855f;
            }
        }
        if (nw4r::math::FAbs(diff.m_y) >= 3.1415927f) {
            if (from.m_y < to.m_y) {
                from.m_y += 6.2831855f;
            } else {
                from.m_y -= 6.2831855f;
            }
        }
        if (nw4r::math::FAbs(diff.m_z) >= 3.1415927f) {
            if (from.m_z < to.m_z) {
                from.m_z += 6.2831855f;
            } else {
                from.m_z -= 6.2831855f;
            }
        }
        for (u32 i = 0; i < div; i++) {
            f32 t = step * (span * (f32)(s32)(i + 1));
            diff = from * (1.0f - t) + to * t;
            mtx.setTrans(positions[i].m_x, positions[i].m_y, positions[i].m_z);
            mtx.rotY(diff.m_y);
            fn_8003EA9C(&mtx, diff.m_x);
            mtx.rotY(diff.m_z);
            tag_TraceBuf* p = &buf[i];
            mtx.mulPos(&local[0], &p->a);
            mtx.mulPos(&local[1], &p->b);
            set_vtx(&p->a, &p->b, frame + t, len, texV0, texV1);
        }
    }
}

void ecTrace::set_vtx(const Vec3f* pos1, const Vec3f* pos2, f32 frame, f32 len, f32 texV0, f32 texV1) {
    f32 rate = 1.0f - frame / len;
    nw4r::ut::Color color;
    f32 z1 = pos1->m_z;
    f32 z2 = pos2->m_z;
    if (unkE & 8) {
        z1 *= 0.07f;
        z2 *= 0.07f;
    }
    GXPosition3f32(pos1->m_x, pos1->m_y, z1);
    color.r = (unk30Color.r * rate + unk34Color.r * (1.0f - rate)) * unk14;
    color.g = (unk30Color.g * rate + unk34Color.g * (1.0f - rate)) * unk14;
    color.b = (unk30Color.b * rate + unk34Color.b * (1.0f - rate)) * unk14;
    color.a = (unk30Color.a * rate + unk34Color.a * (1.0f - rate)) * unk14;
    GXColor1u32(color);
    GXTexCoord2f32(rate, texV1);
    GXPosition3f32(pos2->m_x, pos2->m_y, z2);
    color.r = (unk38Color.r * rate + unk3CColor.r * (1.0f - rate)) * unk14;
    color.g = (unk38Color.g * rate + unk3CColor.g * (1.0f - rate)) * unk14;
    color.b = (unk38Color.b * rate + unk3CColor.b * (1.0f - rate)) * unk14;
    color.a = (unk38Color.a * rate + unk3CColor.a * (1.0f - rate)) * unk14;
    GXColor1u32(color);
    GXTexCoord2f32(rate, texV0);
}

// Builds the segment halfway between a and b: their midpoints, pushed out along the halfway direction onto the arc that
// bends a's direction into b's. angle is the angle between the two directions when the caller knows it (NULL: computed
// here).
// MATCH-ONLY: __restrict (here and on create_new_seg2_test) lets the loads from a and b move over the stores to out.
void create_new_seg2(tag_TraceBuf* out, tag_TraceBuf* __restrict a, tag_TraceBuf* __restrict b, f32* angle) {
    Vec3f dir;
    Vec3f dirA;
    Vec3f dirB;
    dirA = a->b - a->a;
    dirB = b->b - b->a;
    f32 theta;
    if (angle != NULL) {
        theta = *angle;
    } else {
        f32 lengthProduct = dirA.lengthSq() * dirB.lengthSq();
        if (lengthProduct == 0.0f) {
            theta = 0.0f;
        } else {
            f32 dot = dirA.m_x * dirB.m_x + dirA.m_y * dirB.m_y + dirA.m_z * dirB.m_z;
            f32 cosine = dot * rsqrtf(lengthProduct);
            cosine = nw4r::math::FSelect(cosine - -1.0f, cosine, -1.0f);
            cosine = nw4r::math::FSelect(cosine - 1.0f, 1.0f, cosine);
            theta = acosf(cosine);
        }
    }
    theta *= 0.5f;
    if (nw4r::math::FAbs(theta) <= 0.001f) {
        out->a = a->a * 0.5f + b->a * 0.5f;
        out->b = a->b * 0.5f + b->b * 0.5f;
    } else {
        dirA.slerp(&dirB, &dir, 0.5f);
        dir.normalize();
        f32 chord = 0.5f * (b->a - a->a).length();
        f32 radius = chord / sinf(theta);
        f32 bulge = cosf(theta);
        bulge = radius * bulge;
        bulge = radius - bulge;
        out->a = (a->a + b->a) * 0.5f;
        Vec3fAdd(&out->a, &out->a, &(dir * bulge));
        chord = 0.5f * (b->b - a->b).length();
        radius = chord / sinf(theta);
        bulge = cosf(theta);
        bulge = radius * bulge;
        bulge = radius - bulge;
        out->b = (a->b + b->b) * 0.5f;
        Vec3fAdd(&out->b, &out->b, &(dir * bulge));
    }
}

// create_new_seg2 generalised to the point at rate (0: a, 1: b) instead of halfway; renderXlu calls it.
void create_new_seg2_test(tag_TraceBuf* out, tag_TraceBuf* __restrict a, tag_TraceBuf* __restrict b, f32* angle, f32 rate) {
    Vec3f dir;
    Vec3f dirA;
    Vec3f dirB;
    dirA = a->b - a->a;
    dirB = b->b - b->a;
    f32 theta;
    if (angle != NULL) {
        theta = *angle;
    } else {
        f32 lengthProduct = dirA.lengthSq() * dirB.lengthSq();
        if (lengthProduct == 0.0f) {
            theta = 0.0f;
        } else {
            f32 dot = dirA.m_x * dirB.m_x + dirA.m_y * dirB.m_y + dirA.m_z * dirB.m_z;
            f32 cosine = dot * rsqrtf(lengthProduct);
            cosine = nw4r::math::FSelect(cosine - -1.0f, cosine, -1.0f);
            cosine = nw4r::math::FSelect(cosine - 1.0f, 1.0f, cosine);
            theta = acosf(cosine);
        }
    }
    theta *= (1.0f - rate);
    if (nw4r::math::FAbs(theta) <= 0.001f) {
        out->a = a->a * (1.0f - rate) + b->a * rate;
        out->b = a->b * (1.0f - rate) + b->b * rate;
    } else {
        dirA.slerp(&dirB, &dir, rate);
        dir.normalize();
        f32 chord = rate * (b->a - a->a).length();
        f32 radius = chord / sinf(theta);
        f32 bulge = cosf(theta);
        bulge = radius * bulge;
        bulge = radius - bulge;
        out->a = a->a * (1.0f - rate) + b->a * rate;
        Vec3fAdd(&out->a, &out->a, &(dir * bulge));
        chord = rate * (b->b - a->b).length();
        radius = chord / sinf(theta);
        bulge = cosf(theta);
        bulge = radius * bulge;
        bulge = radius - bulge;
        out->b = a->b * (1.0f - rate) + b->b * rate;
        Vec3fAdd(&out->b, &out->b, &(dir * bulge));
    }
}

void ecTrace::draw_tube(f32* angles, const Vec3f* rotations, s32 side, const Vec3f* positions, s32 index, s32 count,
                        f32 frame, f32 len) {
    s32 i = 0;
    f32 texV0;
    f32 texV1 = unk74 / (f32)unk70;
    texV0 = (f32)(side + 1) * texV1;
    texV1 *= (f32)side;
    Vec3f edge0;
    Vec3f edge1;
    f32 sine = sinf((f32)side * 3.1415927f * (2.0f / (f32)unk70));
    f32 cosine = cosf((f32)side * 3.1415927f * (2.0f / (f32)unk70));
    edge0 = Vec3f(sine, 0.0f, cosine);
    f32 sine1 = sinf((f32)(side + 1) * 3.1415927f * (2.0f / (f32)unk70));
    f32 cosine1 = cosf((f32)(side + 1) * 3.1415927f * (2.0f / (f32)unk70));
    edge1 = Vec3f(sine1, 0.0f, cosine1);
    tag_TraceBuf local;
    tag_TraceBuf* seg = &unk0[index];
    for (; index >= 0 && i < count; index--, i++, angles++) {
        f32 segLen = seg->b.distance(&seg->a);
        local.a = edge0 * segLen;
        local.b = edge1 * segLen;
        s32 div = traceTubeDivisions(*angles);
        make_vtx_tube(positions, &local.a, div, &seg->a, rotations, (f32)i + frame, texV0, texV1, len);
        rotations++;
        seg--;
        positions += div;
    }
    if (index < 0) {
        seg = &unk0[unk8 - 1];
        for (; i < count; i++, angles++) {
            f32 segLen = seg->b.distance(&seg->a);
            local.a = edge0 * segLen;
            local.b = edge1 * segLen;
            s32 div = traceTubeDivisions(*angles);
            make_vtx_tube(positions, &local.a, div, &seg->a, rotations, (f32)i + frame, texV0, texV1, len);
            rotations++;
            seg--;
            positions += div;
        }
    }
    {
        f32 segLen = seg->b.distance(&seg->a);
        local.a = edge0 * segLen;
        local.b = edge1 * segLen;
        make_vtx_tube(positions, &local.a, 0, &seg->a, rotations, (f32)i + frame, texV0, texV1, len);
    }
}

void ecTrace::end(u32 p1, u32 p2) {
    endInline(p1, p2);
}

void ecTrace::pause(bool paused) {
    if (paused) {
        unkE |= 0x10;
    } else {
        unkE &= ~0x10;
    }
}

// BYTES: defined after the functions, so that init passes its out-of-line copy to the array new.
inline Vec3f::Vec3f() { }

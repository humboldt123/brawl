#define MT_VEC3F_SCALE_XY_IN_PLACE // BYTES: preserve the adventure subject blend's paired-single register order.
#define CM_ADVENTURE_CONTROLLER_IMPL
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adventure.h>
#include <cm/cm_quake.h>
#include <math.h>
#include <mt/mt_ps_minmax.h>
#include <types.h>

extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;
extern "C" {
extern float lbl_805A1F90;
extern float lbl_805A1FA0;
extern float lbl_805A1FD8;
extern float lbl_805A1FBC;
extern float lbl_805A1FDC;
extern float lbl_805A1FCC;
// const: the constructor's loads of these move freely past its stores.
extern const float lbl_805A1F94;
extern const float lbl_805A1F98;
extern const float lbl_805A1F9C;
}

float lbl_80454DD8[8] = { 0.05f, 0.05f, 0.2f, 0.3f, 0.5f, 1.0f, 0.0f, 0.0f };

// HYPOTHESIS: zero-initialized words used by the original static initializer.
unsigned char lbl_805A0290[0x8] __attribute__((aligned(4))) = { 0 };

// HYPOTHESIS: cmQuake's instance getter (the map's name is unknown); the cm_quake unit defines it under this name.
extern "C" cmQuake* fn_8009D2DC();

// HYPOTHESIS: an inline getter for the current quake amplitude (its two components scaled by the strength).
static inline Vec2f getQuakeAmplitude(cmQuake* quake) {
    return Vec2f(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
}

// Defined ahead of the other functions so a zero follows the 0.4 constant in this unit's pool, as the original's
// trailing pool padding does.
void cmAdventureController::setQuakeAtOffset() {
    float dist = _DC;
    Vec2f amp = getQuakeAmplitude(fn_8009D2DC());
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    float aspect = camera->m_aspect;
    float ampX = amp.m_x;
    float ampY = amp.m_y;
    float fov = camera->unkD0;
    float height = dist * (float)tan(0.5f * fov);
    float halfW = 0.5f * camera->m_viewportWidth;
    float halfH = 0.5f * camera->m_viewportHeight;
    float scale = 0.4f;
    Vec3f offset(scale * (ampX * (aspect * (height / halfW))),
                 scale * (ampY * (height / halfH)), 0.0f);
    camera->m_0x9C = offset;
}

cmAdventureController::cmAdventureController()
    : unk8_mode(0), unk9_mode(0), unkA_mode(0), unkB_0(0), unkB_1(0), unkB_3(0), unkB_4(0), unkB_5(0),
      _E(0), _F(30), _18(0.5f), _1C(120.0f), _68(0.0f), _6C(0.0f), _70(0.0f), _74(0.0f), _78(0.0f), _7C(0.0f),
      _80(0.0f, 0.0f, 0.0f), unkA0(NULL), _A4(0.0f), _A8(0.0f), _AC(0.0f), _B0(lbl_805A1F94, lbl_805A1F94, lbl_805A1F94),
      _BC(lbl_805A1F98, lbl_805A1F98, lbl_805A1F98), _C8(lbl_805A1F9C, lbl_805A1F9C, lbl_805A1F9C), _D4(0.05f), _D8(2.0f), _DC(200.0f), _E0(0.1f),
      m_subject(NULL), _100(0.0f), _104(0.0f), _108(-0.5f), _10C(15), _110(0.0f, 0.0f, 0.0f),
      m_targetInsteadFighterPosition(0.0f, 0.0f, 0.0f), _128(1.0f), _12C(0.5f), _130(Vec2f(0.0f, 0.0f)),
      _138(0.0f, 0.0f, 0.0f), unk144(1) {
    _20.m_x = _20.m_y = _20.m_z = 0.0f;
    _38.m_x = _38.m_y = _38.m_z = 0.0f;
    _2C.m_x = _2C.m_y = _2C.m_z = 0.0f;
    _50.m_x = _50.m_y = _50.m_z = 0.0f;
    _8C.m_x = _8C.m_y = _8C.m_z = 0.0f;
    _5C.m_x = _5C.m_y = _5C.m_z = 0.0f;
    _10 = 0;
    _12 = 120;
    _14 = 1;
    _6C = 25.0f;
    _70 = 25.0f;
    _E8 = Vec2f(25.0f, 0.0f);
    _F0 = Vec2f(25.0f, -35.0f);
    _F8 = Vec2f(0.0f, 0.0f);
}

void cmAdventureController::setTargetWeightTable(float* table) {
    float f0, f1, f2, f3, f4, f5;
    f5 = table[0];
    f4 = table[1];
    f3 = table[2];
    f2 = table[3];
    f1 = table[4];
    f0 = table[5];
    lbl_80454DD8[0] = f5;
    lbl_80454DD8[1] = f4;
    lbl_80454DD8[2] = f3;
    lbl_80454DD8[3] = f2;
    lbl_80454DD8[4] = f1;
    lbl_80454DD8[5] = f0;
}

void cmAdventureController::calcOtherSubjectEffect() {
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    Vec3f target;
    target.m_x = camera->m_targetPos.m_x;
    target.m_y = camera->m_targetPos.m_y;
    target.m_z = camera->m_targetPos.m_z;
    Vec3f position = _38;
    float totalWeight = lbl_805A1FBC;
    float maxDistance;
    float minDistance = lbl_805A1FD8;
    maxDistance = lbl_805A1FDC;
    Vec3f weightedPosition;
    Vec3f normalizedPosition;

    for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = lbl_8049DEDC.GetBeginIter();
         it != lbl_8049DEDC.GetEndIter(); ++it) {
        cmSubject* subject = &*it;
        if (subject->m_isLoupeTarget) {
            u8 priority = subject->m_advPri;
            if (priority != 5) {
                Vec2f delta(target.m_x - subject->m_pos.m_x, target.m_y - subject->m_pos.m_y);
                float distanceSquared = delta.m_x * delta.m_x + delta.m_y * delta.m_y;
                double absoluteDistanceSquared = __fabs(distanceSquared);
                float magnitude = absoluteDistanceSquared;
                float distance;
                if (magnitude <= minDistance) distance = lbl_805A1F90;
                else distance = distanceSquared * rsqrtf(distanceSquared);
                if (distance > maxDistance) continue;
                float weight = lbl_80454DD8[priority];
                totalWeight += weight;
                Vec3fScale(&weightedPosition, &subject->m_pos, weight);
                Vec3fAdd(&position, &position, &weightedPosition);
            }
        }
    }

    float reciprocalWeight = lbl_805A1FBC / totalWeight;
    Vec3fScale(&normalizedPosition, &position, reciprocalWeight);
    _38 = normalizedPosition;
    position = normalizedPosition;
}

void cmAdventureController::correctSub(const clSegment2D& segment, Vec2f& pos, const Vec2f& halfSize) {
    Vec2f hit;
    float minX = psMin(segment.m_p0Pos.m_x, segment.m_p1Pos.m_x);
    float maxX = psMax(segment.m_p0Pos.m_x, segment.m_p1Pos.m_x);
    Vec2f normal = segment.getNormal();
    float minY = psMin(segment.m_p0Pos.m_y, segment.m_p1Pos.m_y);
    float maxY = psMax(segment.m_p0Pos.m_y, segment.m_p1Pos.m_y);

    if (minX <= pos.m_x && pos.m_x <= maxX && segment.projectionX(pos, hit)) {
        float top = pos.m_y + halfSize.m_y;
        float bottom = pos.m_y - halfSize.m_y;
        if (normal.m_y < 0.0f && pos.m_y < hit.m_y && hit.m_y < top) {
            if (!(unk145 & 1)) {
                if (unk145 & 2) {
                    pos.m_y = lbl_805A1FA0 * (pos.m_y + (hit.m_y - halfSize.m_y));
                } else {
                    pos.m_y = hit.m_y - halfSize.m_y;
                }
                unk145 |= 1;
            }
        }
        if (normal.m_y > 0.0f && pos.m_y > hit.m_y && hit.m_y > bottom) {
            if (!(unk145 & 2)) {
                if (unk145 & 1) {
                    pos.m_y = lbl_805A1FA0 * (pos.m_y + (hit.m_y + halfSize.m_y));
                } else {
                    pos.m_y = hit.m_y + halfSize.m_y;
                }
                unk145 |= 2;
            }
        }
    }

    if (minY <= pos.m_y && pos.m_y <= maxY && segment.projectionY(pos, hit)) {
        float right = pos.m_x + halfSize.m_x;
        float left = pos.m_x - halfSize.m_x;
        if (normal.m_x < 0.0f && left < hit.m_x && hit.m_x < right) {
            if (!(unk145 & 4)) {
                if (unk145 & 8) {
                    pos.m_x = lbl_805A1FA0 * (pos.m_x + (hit.m_x - halfSize.m_x));
                } else {
                    pos.m_x = hit.m_x - halfSize.m_x;
                }
                unk145 |= 4;
            }
        }
        if (normal.m_x > 0.0f && pos.m_x + halfSize.m_x > hit.m_x && hit.m_x > left) {
            if (!(unk145 & 8)) {
                if (unk145 & 4) {
                    pos.m_x = lbl_805A1FA0 * (pos.m_x + (hit.m_x + halfSize.m_x));
                } else {
                    pos.m_x = hit.m_x + halfSize.m_x;
                }
                unk145 |= 8;
            }
        }
    }
}

// Writes a polygon vertex's x and y; y is read first.
static inline void setXY(float& x, float& y, const Vec3f* p) {
    float a, b;
    b = p->m_y;
    a = p->m_x;
    x = a;
    y = b;
}

// The view box around the target, widened by the margin.
static inline void makeViewBox(clAABBox2D* box, float left, float bottom, float right, float top) {
    float margin = lbl_805A1FCC;
    float bottomFinal = bottom;
    float leftFinal = left - margin;
    box->m_unk2 = bottomFinal;
    box->m_unk1 = leftFinal;
    float topFinal = margin + top;
    box->m_unk3 = margin + right;
    box->m_unk4 = topFinal;
}

void cmAdventureController::correct(Vec2f* arg) {
    clAABBox2D box;
    clAABBox2D other;
    clSegment2D edge;
    Vec2f pos;
    Vec2f half;
    float x, y;
    float hx = lbl_805A1FA0 * unk98;
    float hy = lbl_805A1FA0 * unk9C;
    x = arg->m_x;
    y = arg->m_y;
    pos.m_x = x;
    pos.m_y = y;
    makeViewBox(&box, x - hx, (y - hy) - lbl_805A1FCC, x + hx, y + hy);
    {
        cmAdventurePolygon* poly;
        int outerOffset;
        int innerOffset;
        cmAdventurePolygonCollection* mesh;
        u32 i;
        u32 j;
        mesh = unkA0;
        if (mesh) {
            half.m_x = hx;
            half.m_y = hy;
            i = 0;
            outerOffset = 0;
            for (; i < mesh->m_count; outerOffset += 0x40, ++i) {
                poly = (cmAdventurePolygon*)((char*)mesh->m_polygons + outerOffset);
                setXY(other.m_unk1, other.m_unk2, &poly->m_min);
                setXY(other.m_unk3, other.m_unk4, &poly->m_max);
                if (box.checkIntersect1(other)) {
                    j = 0;
                    innerOffset = 0;
                    for (; j < (u16)*(short*)poly; innerOffset += 0xC, ++j) {
                        if (j == (u32)(poly->m_numVertices - 1)) {
                            Vec3f* p;
                            Vec3f* items = poly->m_vertices;
                            p = (Vec3f*)((char*)items + innerOffset);
                            setXY(edge.m_p0Pos.m_x, edge.m_p0Pos.m_y, p);
                            setXY(edge.m_p1Pos.m_x, edge.m_p1Pos.m_y, items);
                        } else {
                            Vec3f* p = (Vec3f*)((char*)poly->m_vertices + innerOffset);
                            setXY(edge.m_p0Pos.m_x, edge.m_p0Pos.m_y, p);
                            setXY(edge.m_p1Pos.m_x, edge.m_p1Pos.m_y, p + 1);
                        }
                        if (box.checkIntersect(edge))
                            correctSub(edge, pos, half);
                    }
                }
            }
            arg->m_x = pos.m_x;
            arg->m_y = pos.m_y;
        }
    }
}

void cmAdventureController::correct_lockzone(Vec2f* pos) {
    float halfScale = lbl_805A1FA0;
    float halfWidth = halfScale * unk98;
    float centerX = pos->m_x;
    float centerY = pos->m_y;
    float halfHeight = halfScale * unk9C;
    float left = centerX - halfWidth;
    Vec2f position;
    position.m_x = centerX;
    float bottom = centerY - halfHeight;
    float top = centerY + halfHeight;
    position.m_y = centerY;
    float right = centerX + halfWidth;
    clAABBox2D viewBounds;
    viewBounds.m_unk1 = left;
    viewBounds.m_unk2 = bottom;
    viewBounds.m_unk3 = right;
    viewBounds.m_unk4 = top;

    CameraController* controller = CameraController::getInstance();
    const Rect2D& stageBounds = controller->m_stageCameraBounds;
    clSegment2D segments[4] = {
        clSegment2D(Vec2f(stageBounds.m_left, stageBounds.m_up),
                    Vec2f(stageBounds.m_left, stageBounds.m_down)),
        clSegment2D(Vec2f(stageBounds.m_left, stageBounds.m_down),
                    Vec2f(stageBounds.m_right, stageBounds.m_down)),
        clSegment2D(Vec2f(stageBounds.m_right, stageBounds.m_down),
                    Vec2f(stageBounds.m_right, stageBounds.m_up)),
        clSegment2D(Vec2f(stageBounds.m_right, stageBounds.m_up),
                    Vec2f(stageBounds.m_left, stageBounds.m_up)),
    };

    Vec2f halfSize(halfWidth, halfHeight);
    for (int i = 0; i < 4; i++) {
        clSegment2D& segment = segments[i];
        if (viewBounds.checkIntersect(segment)) correctSub(segment, position, halfSize);
    }

    float rightBound = stageBounds.m_right;
    float horizontalRange;
    float leftBound = stageBounds.m_left;
    float halfWidthLimit = unk98;
    horizontalRange = rightBound - leftBound;
    if (halfWidthLimit > horizontalRange) {
        position.m_x = leftBound + lbl_805A1FA0 * horizontalRange;
    }
    float topBound = stageBounds.m_up;
    float verticalRange;
    float bottomBound = stageBounds.m_down;
    float halfHeightLimit = unk9C;
    verticalRange = topBound - bottomBound;
    if (halfHeightLimit > verticalRange) {
        position.m_y = bottomBound + lbl_805A1FA0 * verticalRange;
    }
    *pos = position;
}

void cmAdventureController::resetTarget() {
    searchSubject();
    Vec3f target1 = getTargetPos();
    _5C = target1;
    Vec3f target2 = getTargetPos();
    _50 = target2;
    Vec3f target3 = getTargetPos();
    _2C = target3;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    _80 = zero;
}

cmAdventureFreeController::cmAdventureFreeController() {
    unkB_3 = 1;
}

void cmAdventureController::initialize() {
    _1C = 120.0f;
}

void cmAdventureController::draw() {}

// TODO: clean up, give variables real names
namespace jj_800A59D0 {
struct Foo {
    char pad[0x12c];
    float x;
};

extern "C" void fn_800A59D0(Foo* a, const float* b) {
    a->x = *b;
}
}

namespace jj_800A59DC {
struct Obj {
    char pad[0x18];
    float a;
};

extern "C" {
// TODO: clean up, give variables real names
void fn_800A59DC(Obj* dst, const float* src) {
    dst->a = src[0];
}
}
}

namespace jj_800A41E4 {
// TODO: clean up, give variables real names
extern "C" void fn_800A41E4(void *dst, const void *src)
{
    const unsigned int *s = (const unsigned int *)src;
    unsigned int *d = (unsigned int *)dst;
    d[0] = s[0x11C / 4];
    d[1] = s[0x120 / 4];
    d[2] = s[0x124 / 4];
}
}

namespace jj_800A5990 {
extern "C" float lbl_805A1F90;
extern "C" float lbl_805A1FF8;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800A5990(char* arg0, float* arg1)
{
    char* r5 = *(char**)arg0;
    if (r5 != 0) {
        float a = *arg1;
        float f1 = lbl_805A1FF8 * a;
        *(float*)(arg0 + 0x134) = lbl_805A1F90;
        *(float*)(arg0 + 0x130) = f1;
        *(float*)(r5 + 0xC0) = f1;
        *(float*)(r5 + 0xC4) = *(float*)(arg0 + 0x134);
    }
}
}

namespace jj_800A4200 {


struct CameraThing {
    char pad[0x60];
    float x;
    float y;
    float z;
    char pad6c[0x8e];
    u16 flags;
};

extern "C" CameraController* getInstance__16CameraControllerFv();

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800A4200(void* self, const void* pos) {
    CameraController* cc;
    CameraThing* t;
    *(float*)((char*)self + 0x11c) = *(const float*)pos;
    *(float*)((char*)self + 0x120) = *((const float*)pos + 1);
    *(float*)((char*)self + 0x124) = *((const float*)pos + 2);
    cc = getInstance__16CameraControllerFv();
    if ((int)cc->m_currentControllerKind == CameraController::Adventure) {
        t = *(CameraThing**)self;
        t->x = *(float*)((char*)self + 0x11c);
        t->y = *(float*)((char*)self + 0x120);
        t->z = *(float*)((char*)self + 0x124);
        t->flags |= 2;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_800A58C0 {
extern "C" const float lbl_805A1F90;
namespace init { extern "C" float lbl_805A1F90; }
struct Vec2 { float x, y; }; struct Vec3 { float x,y,z; };
struct Obj { char pad0[11]; unsigned char flags; char pad1[0x20]; Vec3 a,b,c,d,e; char pad2[0x18]; Vec3 zero; char pad3[0x5c]; float offsetX,offsetY; char pad4[0x20]; Vec3 f,g; };
// TODO: clean up, give variables real names
extern "C" void fn_800A58C0(Obj* p, Vec2* input, int useOffset, float scale) {
 float y=input->y; float x=input->x;
 struct Position { Vec2 xy; float z; } pos={{x,y},init::lbl_805A1F90};
 if(useOffset){pos.xy.x += p->offsetX * scale; pos.xy.y += p->offsetY;}
 Vec3& value=*reinterpret_cast<Vec3*>(&pos);
 p->e=value; p->d=value; p->b=value; p->c=value; p->a=value; p->f=value; p->g=value;
 Vec3 zero={lbl_805A1F90,lbl_805A1F90,lbl_805A1F90}; p->zero=zero; p->flags |= 4;
}
}

#include <nw4r/ut/ut_LinkList.h>
// TODO: clean up, give variables real names
namespace jj_800A4154 {

struct Node {
    Node* next;
    u32 pad4;
    u32 flags;
    u8 padC[2];
    u16 s14;
};

struct Head {
    u32 count;
    Node head;
};

extern "C" Head lbl_8049DEDC;

struct Object {
    u8 pad0[0xB];
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 rest : 6;
    u16 id;
    u8 padE[0xD6];
    Node* node;
};

inline Node* findNode(Head* head) {
    nw4r::ut::LinkList<Node, 0>* list =
        (nw4r::ut::LinkList<Node, 0>*)head;
    Node* found = 0;

    if (head->count != 0) {
        nw4r::ut::LinkList<Node, 0>::Iterator it = list->GetBeginIter();
        for (; it != list->GetEndIter(); it++) {
            u32 f = it->flags;
            if (((f >> 16) & 1) && ((f >> 23) & 7) == 5) {
                found = &*it;
                break;
            }
        }
    }
    return found;
}

extern "C" void searchSubject__21cmAdventureControllerFv(Object* p) {
    Node* found = findNode(&lbl_8049DEDC);
    p->node = found;
    p->id = 0;
    p->bit6 = p->bit7;
    p->bit7 = 0;

    if (found) {
        p->id = found->s14;
        p->bit7 = (found->flags >> 15) & 1;
    }
}
}


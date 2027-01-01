#define ST_SHADOW_UNIT
// BYTES: the length error text of std::vector sits among the unit's own data.
#define MSL_VECTOR_LENGTH_ERROR_TEXT "vector length error"
#define GR_LINEWORK_VALID_FLAG_FIRST // BYTES: the code of drawADVShadow initialises the final flag first
// BYTES: abort does not return, so the error paths of the vectors stay out of the loops around them.
extern "C" void abort() __attribute__((noreturn));
#include <gf/gf_3d_scene.h>
#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <st_mariopast/nw4r_scnproc.h>
#include <gr/ground.h>
// BYTES: as in gf_3d_scene.cpp, the vector growth path assumes abort never returns (each inlined error path sets its
// message up again inside the loop).
extern "C" void abort() __attribute__((noreturn));
// BYTES: the text sits among the data of this unit and is set up for the call through __msl_error.
#define MSL_VECTOR_LENGTH_ERROR_TEXT "vector length error"
#include <st/st_shadow.h>
#include <memory.h>
#include <gf/gf_draw.h>
#include <nw4r/math/math_arithmetic.h>
#include <revolution/OS/OSFastCast.h>
#include <revolution/GX.h>
#include <math.h>
#include <nw4r/ut/ut_Color.h>
#include <st/stage.h>
#include <types.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
// MATCH-ONLY: use the single-result-register variant of the shared min/max helpers.
#define GR_COLL_LINE_MATERIAL_BYTE
#include <mt/mt_ps_minmax.h>
#undef GR_COLL_LINE_MATERIAL_BYTE
#include <revolution/OS/OSTime.h>
#include <gr/collision/gr_collision_test_types.h>

// HYPOTHESIS: the MSL pointer specialization stores its allocator before the
// vector of void pointers. The nested vector destroys its elements in reverse.
// BYTES: this unit's MSL vector of pointers moves the old elements with memcpy and clears them.
namespace std {
template<> class __vec_storage<void*, allocator<void*> > : public __vec_deleter<void*, allocator<void*> > {
protected:
    u32 grownCapacity(u32 needed) const {
        u32 capacity = this->capacity_;
        if (needed > this->max_size() - capacity) {
            __vector_length_error();
        }
        if (capacity < this->max_size() / 3) {
            return capacity + max<u32>((capacity + 1) * 3 / 5, needed);
        }
        if (capacity < this->max_size() / 3 * 2) {
            return capacity + max<u32>((capacity + 1) / 2, needed);
        }
        return this->max_size();
    }

    // HYPOTHESIS: moves the elements of the vector in front of the ones already in the buffer.
    static void moveFront(__vec_split_buffer<void*>& buffer, void** first, void** const& last) {
        s32 count = last - first;
        buffer.front_ -= count;
        memcpy(buffer.data_ + buffer.front_, first, count * sizeof(void*));
        memset(first, 0, count * sizeof(void*));
        buffer.size_ += count;
    }

public:
    void push_back(void* const& value) {
        if (this->size_ < this->capacity()) {
            this->size_ = this->size_ + 1;
            this->data_[this->size_ - 1] = value;
        } else {
            if (this->max_size() - this->capacity_ < 1) {
                __vector_length_error();
            }
            __vec_split_buffer<void*> buffer(this->capacity_);
            buffer.allocate(grownCapacity(this->size_ + 1 - this->capacity_), this->size_);
            buffer.push_back(value);
            moveFront(buffer, this->data_, this->data_ + this->size_);
            this->size_ = 0;
            swap(this->capacity_, buffer.capacity_);
            swap(this->data_, buffer.data_);
            this->size_ = buffer.size_;
            buffer.size_ = 0;
        }
    }
};
}

namespace std {
template<> class __vec_storage<nw4r::g3d::ScnObj*, allocator<nw4r::g3d::ScnObj*> > : public vector<void*> {
public:
    ~__vec_storage() {}
    nw4r::g3d::ScnObj* operator[](u32 index) { return static_cast<nw4r::g3d::ScnObj*>(vector<void*>::operator[](index)); }
};
template<> class vector<nw4r::g3d::ScnObj*> {
    allocator<nw4r::g3d::ScnObj*> allocator_;
    __vec_storage<nw4r::g3d::ScnObj*, allocator<nw4r::g3d::ScnObj*> > storage_;
public:
    vector() {}
    ~vector() {}
    void push_back(nw4r::g3d::ScnObj* const& value) { storage_.push_back(reinterpret_cast<void* const&>(value)); }
    u32 size() const { return storage_.size(); }
    nw4r::g3d::ScnObj* operator[](u32 index) { return storage_[index]; }
};

template<> class __vec_deleter<vector<nw4r::g3d::ScnObj*>,allocator<vector<nw4r::g3d::ScnObj*> > > {
    typedef vector<nw4r::g3d::ScnObj*> T;
protected:
    T* data_;
    u32 size_;
    u32 capacity_;
    __vec_deleter() : data_(0), size_(0), capacity_(0) {}
    ~__vec_deleter() {
        if (data_) {
            clear();
            operator delete(data_);
        }
    }
public:
    void clear() { erase(size_); }
    void erase(u32 count) {
        T* end = data_ + size_;
        u32& size = size_;
        size -= count;
        while (count) {
            (--end)->~T();
            --count;
        }
    }
};
}

void stShadow::renderPre() {
    // MATCH-ONLY: order of the shared literal pool used by the shadow passes (the last three belong to
    // fn_27_229644 and keep drawADVShadow's literals at their original offsets).
    (void)(0.0f, 10.0f, 1.5f, 5.0f, -2000.0f, 0.1f, 110.0f);
    OSGetTime();
    unk70 = g_Stage;
    std::vector<std::vector<nw4r::g3d::ScnObj*> > objects;
    objects.clear();
    std::vector<nw4r::g3d::ScnObj*> lists[4];
    for (ShadowObject* object = static_cast<ShadowObject*>(unk84.getHead()); object;
         object = static_cast<ShadowObject*>(object->m_next)) {
        fn_27_229644(object);
    }
    for (u32 i = 0; i < 4; ++i) unk24C[i].unkE = 0;
    registShadowObj(lists);
    u32 num = 0;
    for (u32 i = 0; i < 4; ++i) if (unk24C[i].active) ++num;
    unk4C.m_numTextures = num;

    u32 index = 0;
    for (u32 i = 0; i < 4; ++i) {
        if (unk24C[i].active) {
            u32 j;
            gfSceneRoot::ShadowTexture& tex = unk48[index];
            u32 count = lists[i].size();
            const jj_228FD8::Ref& ref = unk24C[i];
            tex.m_texObj = ref.unk8;
            tex.m_width = ref.unk4->m_width;
            tex.m_height = ref.unk4->m_height;
            if (!unk43_0) {
                tex.m_numObjs = count;
                for (j = 0; j < count; ++j) tex.m_objs[j] = lists[i][j];
            } else {
                tex.m_numObjs = 0;
            }
            ++index;
        }
    }
    u32 count = 0;
    Vec3f& lo = unk4C.m_boxMin;
    Vec3f& hi = unk4C.m_boxMax;
    for (ShadowObject* object = static_cast<ShadowObject*>(unk84.getHead()); object;
         object = static_cast<ShadowObject*>(object->m_next), ++count) {
        float radius = object->unk18;
        float depth = psMin(radius, 10.0f);
        if (!count) {
            lo.set(object->unkC - radius, object->unk10 - radius, object->unk14 - depth);
            hi.set(object->unkC + radius, object->unk10 + radius, object->unk14 + depth);
        } else {
            lo.m_x = psMin(lo.m_x, object->unkC - radius);
            lo.m_y = psMin(lo.m_y, object->unk10 - radius);
            lo.m_z = psMin(lo.m_z, object->unk14 - depth);
            hi.m_x = psMax(hi.m_x, object->unkC + radius);
            hi.m_y = psMax(hi.m_y, object->unk10 + radius);
            hi.m_z = psMax(hi.m_z, object->unk14 + depth);
        }
    }
    if (count) {
        hi.m_y += 5.0f;
    } else {
        lo.m_x = 0.0f;
        lo.m_y = 0.0f;
        lo.m_z = 0.0f;
        hi.m_x = 0.0f;
        hi.m_y = 0.0f;
        hi.m_z = 0.0f;
    }
    unk4C.m_mode = count;
    g_gfSceneRoot->m_shadowInfo = &unk4C;
    OSGetTime();
}

stShadow::ShadowObject::ShadowObject() : unk1c(0xFFFF) { }

// Builds the shadow pool: numObjects shadow objects on the free list, one shadow texture (with numObjects
// object slots) per layer, and the two draw procedures for the adventure shadows of the ground layers.
stShadow::stShadow(int numLayers, int numObjects) : gfTask("stShadow", Category_Stage, 0xE, 6, true),
    unk40(true), unk41(false), unk43_0(0), unk44(numLayers), unk46(numObjects), unk74(NULL), unk78(NULL) {
    unk4C.m_numTextures = 0;
    unk4C.m_boxMin.m_x = 0.0f;
    unk4C.m_boxMin.m_y = 0.0f;
    unk4C.m_boxMin.m_z = 0.0f;
    unk4C.m_boxMax.m_x = 0.0f;
    unk4C.m_boxMax.m_y = 0.0f;
    unk4C.m_boxMax.m_z = 0.0f;
    unk4C.m_debugTexture = -1;
    unk80 = new (Heaps::StageInstance) ShadowObject[unk46];
    clearShadowObject();
    unk48 = new (Heaps::StageInstance) gfSceneRoot::ShadowTexture[unk44];
    for (u32 i = 0; i < unk44; i++) {
        unk48[i].m_objs = new (Heaps::StageInstance) nw4r::g3d::ScnObj*[unk46];
    }
    for (int i = 0; i < 36; i++) {
        unk9c[i].unk0_40 = false;
        unk9c[i].unk8 = 0;
        unk9c[i].unk4 = 0;
    }
    for (int i = 0; i < 4; i++) {
        unk24C[i].active = 0;
        unk24C[i].unkD = 0;
        unk24C[i].unkE = 0;
    }
    unk42 = 0;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
    unk74 = nw4r::g3d::ScnProc::Construct(allocator, NULL, advDrawShadowProc, false, true);
    unk78 = nw4r::g3d::ScnProc::Construct(allocator, NULL, advDrawShadowProc_gr2, false, true);
    unk74->SetPriorityDrawOpa(0xFF);
    unk78->SetPriorityDrawOpa(0xFF);
    unk74->SetPriorityDrawXlu(0xFF);
    unk78->SetPriorityDrawXlu(0xFF);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk74));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Ground2, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk78));
}

void stShadow::eraseShadowObject(nw4r::g3d::ScnMdl* model) {
    ShadowObject* object = static_cast<ShadowObject*>(unk84.getHead());
    while (object) {
        ShadowObject* next = static_cast<ShadowObject*>(object->m_next);
        if (object->unk8 == (u32)model) {
            unk84.remove(object);
            unk90.addTail(object);
            break;
        }
        object = next;
    }
}

void stShadow::addShadowObject(u32 id, const Vec3f* pos, float size, u32 arg3, float height, u32 arg5) {
    gfCamera::ClipSphere sphere;
    sphere.center.set(pos->m_x, pos->m_y - height, pos->m_z);
    sphere.radius = 1.5f * size;
    if (gfCameraManager::getManager()->getCamera(0)->isClipIn(&sphere) && unk40 && !unk41) {
        ShadowObject* object = static_cast<ShadowObject*>(unk90.getHead());
        if (object) {
            unk90.remove(object);
            object->unk8 = id;
            object->unkC = pos->m_x;
            object->unk10 = pos->m_y;
            object->unk14 = pos->m_z;
            object->unk18 = size;
            object->unk20 = NULL;
            object->unk24 = 0;
            object->unk1c = 0xFFFF;
            object->unk28 = arg3;
            object->unk2C = height;
            object->unk30 = arg5;
            unk84.addTail(object);
            ++unk7c;
        }
    }
}

void stShadow::advDrawShadowProc(nw4r::g3d::ScnProc*, bool opa) {
    if (!opa) {
        stShadow* shadow = g_Stage->m_shadow;
        if (shadow && shadow->unk43_0 == 1) {
            shadow->drawADVShadow(0);
        }
    }
}

void stShadow::advDrawShadowProc_gr2(nw4r::g3d::ScnProc*, bool opa) {
    if (!opa) {
        stShadow* shadow = g_Stage->m_shadow;
        if (shadow && shadow->unk43_0 == 1) {
            shadow->drawADVShadow(1);
        }
    }
}

// The line id stored in a shadow object, as its two halves (collision index, line index).
struct stShadowLineId {
    u16 collisionIndex;
    u16 lineIndex;
};

extern "C" void fn_8001AA88(GXTexObj* texObj, nw4r::g3d::ResTex tex);

// fsel clamp of value into [lo, hi].
static inline float stShadowClamp(float value, float lo, float hi) {
    float diff = value - lo;
    value = nw4r::math::FSelect(diff, value, lo);
    diff = value - hi;
    return nw4r::math::FSelect(diff, hi, value);
}

static inline void stShadowGetLineWork(const u32& src, grCollisionLineWork* out) {
    u32 lineId = src;
    grCollision::getLineWork(&lineId, out);
}

// HYPOTHESIS: helper name.
static inline bool stShadowIsLineValid(const grCollisionLineWork& work) {
    return work.isValid();
}

#pragma push
#pragma opt_lifetimes off // BYTES: the original keeps one register per variable
// Draws the adventure shadow of each object of one layer as a textured strip that follows the floor under it.
void stShadow::drawADVShadow(u32 layer) {
    ShadowObject* object = static_cast<ShadowObject*>(unk84.getHead());
    nw4r::g3d::ResTex tex(NULL);
    if (g_Stage) {
        tex = g_Stage->m_shadowTex;
    }
    if (tex.IsValid()) {
        gfDrawSetVtxPosColorTexPrimEnvironment();
        gfCameraManager::getManager()->getCamera(0)->setGX();
        GXSetZMode(1, GX_LEQUAL, 0);
        GXSetColorUpdate(1);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetCullMode(GX_CULL_NONE);
        GXTexObj texObj;
        fn_8001AA88(&texObj, tex);
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        nw4r::ut::Color fogColor(0xFF, 0xFF, 0xFF, 0xFF);
        GXSetFog(GX_FOG_NONE, fogColor, 0.0f, 1000.0f, 1.0f, 1000.0f);
        grCollisionLineWork work;
        float z, y, left, right, ratio, width;
        for (; object; object = static_cast<ShadowObject*>(object->m_next)) {
            Ground* ground = static_cast<Ground*>(object->unk20);
            u32 objectLayer = 0; // 1 for the shadow of a gr2 ground
            stShadowLineId id = *reinterpret_cast<stShadowLineId*>(&object->unk1c);
            if (ground && ground->m_isGr2) {
                objectLayer = 1;
            }
            if (objectLayer != layer) continue;
            if (*reinterpret_cast<u32*>(&id) == 0xFFFF) continue;
            stShadowGetLineWork(*reinterpret_cast<u32*>(&id), &work);
            if (!stShadowIsLineValid(work)) continue;
            grCollSegmentEx segment;
            work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
            z = object->unk14;
            y = object->unk10;
            Vec2f projection;
            Vec2f position;
            position.m_x = object->unkC;
            position.m_y = object->unk10;
            segment.m_segment.projectionX(position, projection);
            ratio = stShadowClamp(((float)__fabs(y - projection.m_y) - object->unk2C) / 70.0f, 0.0f, 1.0f);
            if (ratio >= 0.99f) continue;
            float size = 0.5f * object->unk18;
            float shrink = 1.0f - ratio;
            float depth = stShadowClamp(size, 0.01f, 15.0f);
            width = shrink * size;
            left = object->unkC - width;
            right = object->unkC + width;
            u32 count = 16;
            Vec2f points[16];
            float texCoords[16];
            calcAdvShadowPoints(&work, left, right, points, &count);
            for (u32 i = 0; i < count; ++i) {
                texCoords[i] = (points[i].m_x - left) / (right - left);
                points[i].m_y += 0.5f;
            }
            float margin = 60.0f;
            float fade = stShadowClamp((object->unk2C + (margin - (float)__fabs(y - projection.m_y))) / (margin + object->unk2C), 0.0f, 1.0f);
            u8 alpha = __OSf32tou8(102.0f * fade);
            float offset = depth * (1.0f - ratio);
            GXColor color;
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
            color.a = alpha;
            float back = z - offset;
            float front = z + offset;
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, count * 2);
            for (u32 i = 0; i < count; ++i) {
                GXPosition3f32(points[i].m_x, points[i].m_y, front);
                GXColor1u32(*reinterpret_cast<u32*>(&color));
                GXTexCoord2f32(texCoords[i], 0.0f);
                GXPosition3f32(points[i].m_x, points[i].m_y, back);
                GXColor1u32(*reinterpret_cast<u32*>(&color));
                GXTexCoord2f32(texCoords[i], 1.0f);
            }
            GXEnd();
        }
    }
}
#pragma pop


void stShadow::calcAdvShadowPoints(grCollisionLineWork* line, float left, float right, Vec2f* points, u32* count) {
    Vec2f leftPoints[8];
    Vec2f rightPoints[8];
    grCollSegmentEx segment;
    Vec2f* cursor;
    u32 rightCount;
    u32 leftCount = 0;
    grCollisionLineWork current;
    grCollisionLineWork adjacent;
    Vec2f position;
    Vec2f projection;
    cursor = leftPoints;
    current = *line;
    do {
        current.m_collision->getSegment(&segment, current.m_collisionLine, 0);
        if (left < segment.m_segment.m_p0Pos.m_x) {
            *cursor++ = segment.m_segment.m_p0Pos;
            ++leftCount;
        } else {
            position.m_x = left;
            position.m_y = 0.0f;
            segment.m_segment.projectionX(position, projection);
            leftPoints[leftCount].m_x = projection.m_x;
            leftPoints[leftCount].m_y = projection.m_y;
            ++leftCount;
            break;
        }
        if (!current.getPrev(&adjacent) || !adjacent.m_collisionLine->m_isUnder) break;
        current = adjacent;
    } while (true);
    for (u32 index = 0; index < leftCount; ++index) {
        points[index] = leftPoints[leftCount - 1 - index];
    }
    current = *line;
    rightCount = 0;
    cursor = rightPoints;
    do {
        current.m_collision->getSegment(&segment, current.m_collisionLine, 0);
        if (segment.m_segment.m_p1Pos.m_x < right) {
            *cursor++ = segment.m_segment.m_p1Pos;
            ++rightCount;
        } else {
            position.m_x = right;
            position.m_y = 0.0f;
            segment.m_segment.projectionX(position, projection);
            rightPoints[rightCount].m_x = projection.m_x;
            rightPoints[rightCount].m_y = projection.m_y;
            ++rightCount;
            break;
        }
        current.getNext(&adjacent);
        if (!current.getNext(&adjacent) || !adjacent.m_collisionLine->m_isUnder) break;
        current = adjacent;
    } while (true);
    u32 outputIndex = leftCount;
    for (u32 index = 0; index < rightCount; ++index) {
        points[outputIndex] = rightPoints[index];
        ++outputIndex;
    }
    *count = leftCount + rightCount;
}

#include <nw4r/g3d/g3d_resmat.h>
// The stage's shadow pool; the scene root draws the shadow textures of its layers.
stShadow* stShadow::create(int numLayers, int numObjects) {
    stShadow* shadow = new (Heaps::StageInstance) stShadow(numLayers, numObjects);
    g_gfSceneRoot->m_shadowTextures = shadow->unk48;
    return shadow;
}

stShadow::~stShadow() {
    if (unk80) {
        delete[] unk80;
    }
    for (u32 i = 0; i < unk44; i++) {
        if (unk48[i].m_objs) {
            delete[] unk48[i].m_objs;
        }
    }
    if (unk48) {
        delete[] unk48;
    }
    g_gfSceneRoot->m_shadowTextures = NULL;
    g_gfSceneRoot->m_shadowInfo = NULL;
    g_gfSceneRoot->remove(gfSceneRoot::Layer_Ground, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk74));
    unk74->Destroy();
    unk74 = NULL;
    g_gfSceneRoot->remove(gfSceneRoot::Layer_Ground, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk78));
    unk78->Destroy();
    unk78 = NULL;
}

// Returns every shadow object to the free list.
void stShadow::clearShadowObject() {
    unk84.m_head = unk84.m_tail = NULL;
    unk84.m_length = 0;
    unk90.m_head = unk90.m_tail = NULL;
    unk90.m_length = 0;
    for (u32 i = 0; i < unk46; i++) {
        unk90.addTail(&unk80[i]);
    }
    unk7c = 0;
}

// TODO: clean up, give variables real names
namespace jj_228DF4 {
extern "C" void* GetResMat__Q34nw4r3g3d6ResMdlCFi(s32*, u8, void*);
extern "C" u32 GetResTex__Q34nw4r3g3d14ResTexPlttInfoCFv(void**);
struct Slot { u8 flags; u8 a; u8 b; u8 c; u8 d; void* data; };
extern "C" s32 fn_27_228DF4(void* arg0, void* arg1)
{
            u8 flags;
    u8* a1 = (u8*)arg1;
    u8* base = (u8*)arg0;
    s32 result = 0;
    u8 flag = 0;
    Slot* r28 = 0;
    if ((a1[0] >> 7) & 1) flag = 1;
    s32 p = *(s32*)(a1 + 8);
    s32 q = *(s32*)(p + 0x44);
    s32 r = *(s32*)(q + a1[1] * 4);
    s32 resource = *(s32*)(r + 0xE8);
    void* matResult = GetResMat__Q34nw4r3g3d6ResMdlCFi(&resource, a1[2], (void*)r);
    u8* matPtr = (u8*)matResult;
    s32 offset30 = *(s32*)(matPtr + 0x30);
    void* spC;
    if (offset30 != 0) spC = (void*)(matPtr + offset30);
    else spC = 0;
    u32 id = GetResTex__Q34nw4r3g3d14ResTexPlttInfoCFv(&spC);
    nw4r::g3d::ResTexObj tex(matPtr + 0x3c);
    void* texResult = tex.GetTexObj((GXTexMapID)a1[3]);
    s32 idx = 0;
    Slot* ptr = (Slot*)(base + 0x9c);
    for (s32 i = 0; i < 36; i++) {
        if (!((ptr->flags >> 6) & 1)) {
            result = 1;
            flags = a1[0];
            ptr->flags = flags;
            ptr->a = a1[1];
            ptr->b = a1[2];
            ptr->c = a1[3];
            ptr->d = a1[4];
            ptr->data = *(void**)(a1 + 8);
            ptr->flags = flags | 0x40;
            r28 = (Slot*)(base + 0x9c) + idx;
            break;
        } else {
            ptr++;
            idx++;
        }
    }
    if (result != 0) {
        u8* ptr2 = base + 0x24c;
        s32 found = 0;
        for (s32 i = 0; i < 4; i++) {
            if (ptr2[0] != 0 && *(u32*)(ptr2 + 4) == id) {
                found = 1;
                ptr2[0xd] += flag;
                ptr2[0xc] += 1;
                r28->d = (u8)i;
                break;
            }
            ptr2 += 16;
        }
        if (found == 0) {
            u8* ptr3 = base + 0x24c;
            for (s32 i = 0; i < 4; i++) {
                if (ptr3[0] == 0) {
                    ptr3[0] = 1;
                    ptr3[0xc] = 1;
                    ptr3[0xd] = flag;
                    r28->d = (u8)i;
                    *(u32*)(ptr3 + 4) = id;
                    *(s32*)(ptr3 + 8) = (s32)texResult;
                    break;
                }
                ptr3 += 16;
            }
        }
    }
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_228FD8 {
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct ModelEntry {
    u8 pad[0xE8];
    void* resource;
};

struct Model {
    u8 pad[0x44];
    ModelEntry** entries;
};

struct Slot {
    u8 unused : 1;
    u8 active : 1;
    u8 flags : 6;
    u8 modelIndex;
    u8 materialIndex;
    u8 pad[5];
    Model* model;
};

struct State {
    u8 pad[0x9C];
    Slot slots[36];
    Ref refs[4];
};

struct Material {
    u8 pad[0x30];
    s32 offset;
};

extern "C" Material* GetResMat__Q34nw4r3g3d6ResMdlCFi(void*, u32);
extern "C" u32 GetResTex__Q34nw4r3g3d14ResTexPlttInfoCFv(void**);

extern "C" void fn_27_228FD8(State* self, Model* model)
{
    Slot* slot = self->slots;
    for (u32 i = 0; i < 36; ++i, ++slot) {
        if (slot->active && slot->model == model) {
            slot->active = 0;
            void* resource = slot->model->entries[slot->modelIndex]->resource;
            Material* mat = GetResMat__Q34nw4r3g3d6ResMdlCFi(&resource, slot->materialIndex);
            void* data = mat->offset ? (u8*)mat + mat->offset : 0;
            u32 id = GetResTex__Q34nw4r3g3d14ResTexPlttInfoCFv(&data);
            Ref* ref = self->refs;
            while (i < 4) {
                if (ref->active && ref->id == id) {
                    if (--ref->count == 0)
                        ref->active = 0;
                    break;
                }
                ++ref;
            }
        }
    }
}
}


namespace nw4r { namespace g3d {
struct ResDicData;
class ResDic : public ResCommon<ResDicData> {
public:
    explicit ResDic(void* data) : ResCommon<ResDicData>(data) {}
    void* operator[](const char*) const;
};
} }

namespace jj_228C74 {
struct GroundInfo {
    u8 collisionCheck : 1;
    u8 used : 1;
    u8 : 6;
    u8 modelIndex;
    u8 matIndex;
    u8 texIndex;
    u8 pad4[4];
    Ground* ground;
};

struct UserDataEntry {
    u32 unk0;
    s32 dataOffset;
};

struct UserData {
    u32 size;
};

extern "C" UserData* GetResUserData__Q34nw4r3g3d6ResMatFv(nw4r::g3d::ResMat*);
extern "C" s32 fn_27_228DF4(stShadow* shadow, GroundInfo* info);

// Ground::startup registers the shadow materials of each model here.
extern "C" s32 fn_27_228C74(stShadow* shadow, Ground* ground) {
    u32 modelCount = ground->getModelCount();
    void* dicData;
    s32 registered = 0;
    for (u32 i = 0; i < modelCount; i++) {
        nw4r::g3d::ResMdl mdl(*(void**)((u8*)ground->m_sceneModels[i] + 0xE8));
        for (u32 j = 0; j < mdl.GetResMatNumEntries(); j++) {
            nw4r::g3d::ResMat mat = mdl.GetResMat(j);
            UserData* userData = GetResUserData__Q34nw4r3g3d6ResMatFv(&mat);
            if (userData != NULL) {
                dicData = userData + 1;
                const char* name = "shadow";
                UserDataEntry* entry = (UserDataEntry*)nw4r::g3d::ResDic(dicData)[name];
                if (entry != NULL) {
                    s32* value = entry->dataOffset != 0 ? (s32*)((u8*)entry + entry->dataOffset) : NULL;
                    s32 texIndex = *value;
                    if (texIndex >= 0) {
                        GroundInfo info;
                        info.ground = ground;
                        info.modelIndex = i;
                        info.matIndex = j;
                        info.texIndex = texIndex;
                        info.used = 0;
                        const char* check = "shadow_collision_check";
                        if (nw4r::g3d::ResDic(dicData)[check] != NULL) {
                            info.collisionCheck = 1;
                        } else {
                            info.collisionCheck = 0;
                        }
                        fn_27_228DF4(shadow, &info);
                        registered = 1;
                    }
                }
            }
        }
    }
    return registered;
}
}

// The layout of a shadow material record (see jj_228C74::GroundInfo).
struct stShadowMaterialSlot {
    u8 collisionCheck : 1;
    u8 used : 1;
    u8 : 6;
    u8 modelIndex;
    u8 matIndex;
    u8 texIndex;
    u8 refIndex;
    u8 pad5[3];
    Ground* ground;
};

static inline bool stShadowIsTarget(const stShadowMaterialSlot& slot, const stShadow::ShadowObject* object) {
    bool result = false;
    if (!slot.collisionCheck) {
        result = true;
    } else if (object->unk20 && slot.ground == object->unk20 && slot.modelIndex == object->unk24) {
        result = true;
    }
    return result;
}

// Adds each shadow object's scene object to the list of every shadow texture that one of the materials uses.
void stShadow::registShadowObj(std::vector<nw4r::g3d::ScnObj*>* lists) {
    std::vector<nw4r::g3d::ScnObj*>* list;
    ShadowObject* object;
    for (object = static_cast<ShadowObject*>(unk84.getHead()); object; object = static_cast<ShadowObject*>(object->m_next)) {
        bool added[4];
        added[0] = false;
        added[1] = false;
        added[2] = false;
        added[3] = false;
        for (u32 i = 0; i < 36; ++i) {
            stShadowMaterialSlot* slot = &reinterpret_cast<stShadowMaterialSlot*>(unk9c)[i];
            if (stShadowIsTarget(*slot, object)) {
                u8 index = slot->refIndex;
                if (!added[index]) {
                    if (lists[index].size() < unk46) {
                        ++unk24C[index].unkE;
                        lists[index].push_back(reinterpret_cast<nw4r::g3d::ScnObj* const&>(object->unk8));
                        added[index] = true;
                    }
                }
            }
        }
    }
}


// HYPOTHESIS: find the highest eligible floor beneath this shadow and remember its ground and model.
int stShadow::fn_27_229644(ShadowObject* object) {
    float best = -2000.0f;
    float top = 0.1f;
    float radius = object->unk18;
    clAABBox2D bounds;
    bounds.m_unk2 = object->unk10 - 110.0f;
    bounds.m_unk4 = object->unk10 + top;
    bounds.m_unk1 = object->unkC - radius;
    bounds.m_unk3 = object->unkC + radius;
    object->unk1c = 0xFFFF;
    u32 other = object->unk30 & 1;

    // The global list links each grCollision at its m_next field, at offset 0x30.
    typedef nw4r::ut::LinkList<nw4r::ut::LinkListNode, 0> grCollisionNodeList;
    grCollisionNodeList* const& list = (grCollisionNodeList*)&g_grCollisionList;
    for (grCollisionNodeList::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
        u32 jointCount;
        grCollisionJoint* joint;
        grCollision* collision = (grCollision*)((u8*)&*it - 0x30);
        if (!collision->m_isEnabled || (u32)collision == object->unk28)
            continue;
        jointCount = collision->m_jointLen;
        float x = object->unkC;
        float y = object->unk10;
        for (u32 i = 0; i < jointCount; ++i) {
            joint = collision->getJoint(i);
            if (!joint->m_0x54_6 || !bounds.checkIntersect1(joint->m_aabBox))
                continue;
            u32 j;
            u32 lineCount = joint->m_lineLen;
            for (j = 0; j < lineCount; ++j) {
                grCollisionLine* line = joint->getLine(j);
                if (!line->m_isUnder || (other && !line->m_isTargetOther))
                    continue;
                grCollSegmentEx segment;
                collision->getSegment(&segment, line, 0);
                Vec2f& a = segment.m_segment.m_p0Pos;
                Vec2f& b = segment.m_segment.m_p1Pos;
                if (bounds.m_unk2 > psMax(a.m_y, b.m_y))
                    continue;
                if (a.m_x < x && x <= b.m_x) {
                    float height = a.m_y + (b.m_y - a.m_y) * ((x - a.m_x) / (b.m_x - a.m_x));
                    if (5.0f + y > height && height > best) { // 5 units above the object
                        object->unk1c = collision->getLineId(line);
                        best = height;
                        if (joint->m_ground) {
                            object->unk20 = joint->m_ground;
                            object->unk24 = joint->_0x4E;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

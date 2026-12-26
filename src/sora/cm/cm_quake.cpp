#include <sr/sr_common.h>
#define NW4R_G3D_CHR_ANM_RESULT_FIELDS
#include <nw4r/g3d/g3d_calcworld.h>
#include <cm/cm_quake.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
unsigned char lbl_805A0280[0x8] __attribute__((aligned(4))) = { 0 };

void cmQuake::init() {
    unk10_0 = 0;
    unk14[0] = 0;
    unk14[1] = 0;
    unk14[2] = 0;
    unk14[3] = 0;
    unk14[4] = 0;
    unk14[5] = 0;
    unk0 = unk4 = 0.0f;
    unk8 = 1.0f;
    unkC = 1.0f;
    for (int index = 0; index < 16; ++index) {
        unk2C[index].unk0 = unk2C[index].unk4 = unk2C[index].unk8 = 0.0f;
        unk2C[index].unkC = 0;
        unk12C[index].unk0 = unk12C[index].unk4 = unk12C[index].unk8 = 0.0f;
        unk12C[index].unkC = 0;
    }
    unk270 = 0;
    unk258 = 0.0f;
    unk25C = 0.0f;
    unk260 = 0.0f;
    unk264 = 0.0f;
    unk268 = 0.0f;
    unk26C = 0.0f;
}

// HYPOTHESIS: five animation-name pointers followed by the remaining rodata word.
extern const struct { struct { const char* unk0[5]; } unk0; u32 unk14; } lbl_804078E0;

bool cmQuake::loadResource(const void* resource, u32 size, Heaps::HeapType heap) {
    if (!resource || !size) return false;
    if (unk22C) {
        if (unk22C) {
            gfHeapManager::free(unk22C);
            unk22C = NULL;
        }
        for (int index = 0; index < 5; ++index) {
            unk230[index] = NULL;
            unk244[index] = 0.0f;
        }
    }
    void* buffer = gfHeapManager::alloc(heap, size, 32);
    if (!buffer) return false;
    memcpy(buffer, resource, size);
    unk22C = buffer;
    nw4r::g3d::ResFile file(buffer);
    gfHeapManager::getMEMAllocator(heap);
    __typeof__(lbl_804078E0.unk0) names = lbl_804078E0.unk0;
    for (int index = 0; index < 5; ++index) {
        unk230[index] = file.GetResAnmChr(names.unk0[index]).ptr();
        if (unk230[index]) unk244[index] = static_cast<int>(unk230[index]->m_animLength);
    }
    return true;
}

void cmQuake::reqQuake(Amplitude amplitude, Vec3f* offset) {
    switch (amplitude) {
    case Amplitude_M:
        if (!(unk270 & 1)) unk26C = 0.0f;
        unk258 = 0.0f;
        unk270 |= 1;
        break;
    case Amplitude_S_Half:
        if ((unk270 & 2) && unk25C < 6.0f) break;
        unk25C = 0.0f;
        unk270 |= 2;
        break;
    case Amplitude_S:
        if ((unk270 & 4) && unk260 < 6.0f) break;
        unk260 = 0.0f;
        unk270 |= 4;
        break;
    case Amplitude_L:
        if ((unk270 & 8) && unk264 < 7.0f) break;
        unk264 = 0.0f;
        unk270 |= 8;
        break;
    case Amplitude_XL:
        if ((unk270 & 0x10) && unk268 < 11.0f) break;
        unk268 = 0.0f;
        unk270 |= 0x10;
        break;
    }
    for (int index = 0; index < 16; ++index) {
        if (unk2C[index].unkC == 0) {
            unk2C[index].unkC = amplitude;
            float x = offset->m_x;
            float y = offset->m_y;
            unk2C[index].unk0 = x;
            float z = offset->m_z;
            unk2C[index].unk4 = y;
            unk2C[index].unk8 = z;
        }
    }
}

// cmQuake's per-frame update (no name in the map; src/sora/cm/cm_camera_controller.cpp calls it by this stand-in name):
// moves the requests of this frame to the history, then plays the longest requested amplitude from its animation.
// TODO(wave10): 89.6%, the frame wrap picks other float registers.
extern "C" void fn_8009D744(cmQuake* self, float delta) {
    // BYTES: the history array directly follows the current one; the original walks both off one pointer.
    cmQuake::Request* current = self->unk2C;
    for (int index = 0; index < 16; ++index, ++current) {
        current[16] = *current;
        current->unkC = 0;
    }
    u32 requested = self->unk270 & 0x1F;
    if (requested == 0) {
        self->unk10_0 = 0;
        return;
    }
    int strongest = 0;
    for (u32 rest = requested >> 1; rest != 0 && strongest < 5; rest >>= 1) {
        ++strongest;
    }
    self->unk10_0 = strongest + 1;
    float frame = self->m_frames[strongest];
    if (strongest == 0) {
        frame = self->unk26C;
    }
    if (self->unk22C != NULL) {
        nw4r::g3d::ChrAnmResult result;
        Vec3f translate;
        // BYTES: unk230 holds the ResAnmChr data pointers, which is what the one-pointer ResAnmChr wraps.
        reinterpret_cast<nw4r::g3d::ResAnmChr*>(&self->unk230[strongest])->GetAnmResult(&result, 0, frame);
        result.GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&translate));
        self->unk0 = translate.m_x;
        self->unk4 = translate.m_y;
        if (strongest == 1) {
            self->unk0 *= 0.5f;
            self->unk4 *= 0.5f;
        }
    }
    if (requested & 1) {
        self->unk26C += delta;
        float loop = self->unk26C;
        if (loop >= self->unk244[0]) {
            loop -= self->unk244[0];
        }
        self->unk26C = loop;
    }
    for (int index = 0; requested != 0 && index < 5; requested >>= 1, ++index) {
        if (requested & 1) {
            float next = delta + self->m_frames[index];
            if (next >= self->unk244[index]) {
                self->unk270 &= ~(1 << index);
                next = 0.0f;
            }
            self->m_frames[index] = next;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_8009D2DC {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void init__7cmQuakeFv(void*);
extern "C" void* lbl_805A0280;
extern "C" const float lbl_805A1DC8;
inline void clear(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_8009D2DC() {
    if (lbl_805A0280 == 0) {
        char* p = (char*)__nw__FUlQ25Heaps8HeapType(0x274, 1);
        if (p != 0) {
            *(int*)(p + 0x22C) = 0;
            clear((int*)(p + 0x230), (int*)(p + 0x244));
            init__7cmQuakeFv(p);
            *(float*)(p + 0x244) = lbl_805A1DC8;
            *(float*)(p + 0x248) = lbl_805A1DC8;
            *(float*)(p + 0x24C) = lbl_805A1DC8;
            *(float*)(p + 0x250) = lbl_805A1DC8;
            *(float*)(p + 0x254) = lbl_805A1DC8;
        }
        lbl_805A0280 = p;
    }
    return lbl_805A0280;
}
}

// TODO: clean up, give variables real names
namespace jj_8009DEE8 {

extern "C" {
void init__7cmQuakeFv(void*);
extern void* lbl_805A0280;
extern const float lbl_805A1DC8;
}
inline void clear(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_8009DEE8() {
    if (lbl_805A0280 == 0) {
        char* p = static_cast<char*>(operator new(0x274, (Heaps::HeapType)1));
        if (p != 0) {
            *reinterpret_cast<int*>(p + 0x22C) = 0;
            clear(reinterpret_cast<int*>(p + 0x230), reinterpret_cast<int*>(p + 0x244));
            init__7cmQuakeFv(p);
            float* f = reinterpret_cast<float*>(p + 0x244);
            f[0] = lbl_805A1DC8;
            f[1] = lbl_805A1DC8;
            f[2] = lbl_805A1DC8;
            f[3] = lbl_805A1DC8;
            f[4] = lbl_805A1DC8;
        }
        lbl_805A0280 = p;
    }
    char* s = static_cast<char*>(lbl_805A0280);
    *reinterpret_cast<int*>(s + 0x14) = 0;
    *reinterpret_cast<int*>(s + 0x18) = 0;
    *reinterpret_cast<int*>(s + 0x1C) = 0;
    *reinterpret_cast<int*>(s + 0x20) = 0;
    *reinterpret_cast<int*>(s + 0x24) = 0;
    *reinterpret_cast<int*>(s + 0x28) = 0;
}
}

namespace jj_8009E090 {
struct Obj {
    float x, y, z, w;
    unsigned char pad10[0x22C - 0x10];
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234[4];
    float unk244[5];
};

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void init__7cmQuakeFv(Obj* p);
extern "C" Obj* lbl_805A0280;
extern "C" const float lbl_805A1DC8;

inline void zeroRange(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}

// TODO: clean up, give variables real names
extern "C" void fn_8009E090(float farg0) {
    if (lbl_805A0280 == 0) {
        Obj* obj = (Obj*)__nw__FUlQ25Heaps8HeapType(0x274, 1);
        if (obj != 0) {
            obj->unk22C = 0;
            zeroRange((int*)&obj->unk230, (int*)obj->unk244);
            init__7cmQuakeFv(obj);
            obj->unk244[0] = lbl_805A1DC8;
            obj->unk244[1] = lbl_805A1DC8;
            obj->unk244[2] = lbl_805A1DC8;
            obj->unk244[3] = lbl_805A1DC8;
            obj->unk244[4] = lbl_805A1DC8;
        }
        lbl_805A0280 = obj;
    }
    lbl_805A0280->z = lbl_805A0280->w * farg0;
}
}


// TODO: clean up, give variables real names
namespace jj_cmRemoveQuake {
struct Obj {
    float x, y, z, w;
    int unk10;
    unsigned int unk14[6];
    unsigned char pad2C[0x22C - 0x2C];
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234[4];
    float unk244[5];
};

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void init__7cmQuakeFv(Obj* p);
extern "C" Obj* lbl_805A0280;
extern "C" const float lbl_805A1DC8;

inline void zeroRange(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}

// HYPOTHESIS: the quake singleton is created on first use; removes request `index`.
inline void cmRemoveQuake_(int index) {
    if (lbl_805A0280 == 0) {
        Obj* obj = (Obj*)__nw__FUlQ25Heaps8HeapType(0x274, 1);
        if (obj != 0) {
            obj->unk22C = 0;
            zeroRange((int*)&obj->unk230, (int*)obj->unk244);
            init__7cmQuakeFv(obj);
            obj->unk244[0] = lbl_805A1DC8;
            obj->unk244[1] = lbl_805A1DC8;
            obj->unk244[2] = lbl_805A1DC8;
            obj->unk244[3] = lbl_805A1DC8;
            obj->unk244[4] = lbl_805A1DC8;
        }
        lbl_805A0280 = obj;
    }
    lbl_805A0280->unk14[index] = 0;
}
}
void cmRemoveQuake(int index) { jj_cmRemoveQuake::cmRemoveQuake_(index); }

// TODO: clean up, give variables real names
namespace jj_cmReqQuake {
struct Obj {
    float x, y, z, w;
    unsigned char pad10[0x22C - 0x10];
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234[4];
    float unk244[5];
};

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void init__7cmQuakeFv(Obj* p);
extern "C" Obj* lbl_805A0280;
extern "C" const float lbl_805A1DC8;

inline void zeroRange(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}

inline void cmReqQuake_(cmQuake::Amplitude amplitude, Vec3f* offset) {
    if (lbl_805A0280 == 0) {
        Obj* obj = (Obj*)__nw__FUlQ25Heaps8HeapType(0x274, 1);
        if (obj != 0) {
            obj->unk22C = 0;
            zeroRange((int*)&obj->unk230, (int*)obj->unk244);
            init__7cmQuakeFv(obj);
            obj->unk244[0] = lbl_805A1DC8;
            obj->unk244[1] = lbl_805A1DC8;
            obj->unk244[2] = lbl_805A1DC8;
            obj->unk244[3] = lbl_805A1DC8;
            obj->unk244[4] = lbl_805A1DC8;
        }
        lbl_805A0280 = obj;
    }
    ((cmQuake*)lbl_805A0280)->reqQuake(amplitude, offset);
}
}
void cmReqQuake(cmQuake::Amplitude amplitude, Vec3f* offset) { jj_cmReqQuake::cmReqQuake_(amplitude, offset); }

// TODO: clean up, give variables real names
namespace jj_8009E23C {
struct Obj {
    float x, y, z, w;
    int unk10;
    unsigned char pad14[0x22C - 0x14];
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234[4];
    float unk244[5];
};

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void init__7cmQuakeFv(Obj* p);
extern "C" Obj* lbl_805A0280;
extern "C" const float lbl_805A1DC8;

inline void zeroRange(int* begin, int* end) {
    int* p = begin;
    do { *p = 0; ++p; } while (p < end);
}

extern "C" int cmGetQuakeAmplitude__Fv() {
    if (lbl_805A0280 == 0) {
        Obj* obj = (Obj*)__nw__FUlQ25Heaps8HeapType(0x274, 1);
        if (obj != 0) {
            obj->unk22C = 0;
            zeroRange((int*)&obj->unk230, (int*)obj->unk244);
            init__7cmQuakeFv(obj);
            obj->unk244[0] = lbl_805A1DC8;
            obj->unk244[1] = lbl_805A1DC8;
            obj->unk244[2] = lbl_805A1DC8;
            obj->unk244[3] = lbl_805A1DC8;
            obj->unk244[4] = lbl_805A1DC8;
        }
        lbl_805A0280 = obj;
    }
    return lbl_805A0280->unk10 >> 24;
}
}

#define ST_ADVENTURE2_IMPL
// muAdvSaveLoadTask with muAdvSaveTask and muAdvLoadTask: the save and load menus of the adventure mode.
#include <types.h>

#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_status.h>
#include <gm/gm_global.h>
#include <math.h>
#include <memory.h>
#include <mu/adv/mu_adv_saveload.h>
#include <mu/menu.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <nw4r/g3d/g3d_anmtexpat.h>
#include <nw4r/g3d/g3d_anmvis.h>
#include <nw4r/math.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>

#include <stl/bitset>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <ut/ut_list.h>

inline muRecorder::Data::~Data() { reset(0); }

// muMenuController::getPadStatus(merge...): the pad status of the pads of the controller, merged (main.dol, no name).
extern "C" gfPadStatus fn_800B9F90(muMenuController* controller, int unk);
// muMenuController::getControllerID() (main.dol, no name).
extern "C" u8 fn_800BA3D8(muMenuController* controller);
// nw4r::g3d::ScnGroup::Construct(allocator, size, maxChildren) (main.dol, no name).
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int maxChildren);

// The selected character of the save data to the number of its picture.
static short lbl_40_data_17DC0[34] = { 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16,
                                       17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33 };

// A name that is put together from a text and numbers; each step works on a copy (as in mu_vc_trial.cpp).
template <int N>
struct muVCTrialName {
    char m_str[N];

    muVCTrialName() { m_str[0] = '\0'; }
    muVCTrialName(const char* const& str) {
        m_str[0] = '\0';
        strcat(m_str, str);
    }
    void append(const s32& no) { sprintf(m_str + strlen(m_str), "%d", no); }
    // The name with the separator before the number of an animation.
    muVCTrialName separated() const {
        muVCTrialName name = *this;
        strcat(name.m_str, "__");
        return name;
    }
    // The name with a text appended.
    muVCTrialName operator+(const char* str) const {
        muVCTrialName name = *this;
        strcat(name.m_str, str);
        return name;
    }
    // The name with a number appended.
    friend muVCTrialName operator+(muVCTrialName name, const int& no) {
        char* end = name.m_str + strlen(name.m_str);
        sprintf(end, "%d", no);
        return name;
    }
};

// A text of the message file: where it is and how long it is.
struct muVCTrialMsgText {
    const char* m_text;
    int m_size;

    muVCTrialMsgText(MuMsg* msg, u32 index) { m_text = msg->getMsgData(index, &m_size); }
};

// A text that is put together from several texts of the message file.
template <int N>
struct muVCTrialText {
    char m_data[N];
    int m_size;

    muVCTrialText() : m_size(0) { }
    void append(const char* text, u32 size) {
        char* dst = m_data + m_size;
        int used = m_size;
        memcpy(dst, text, size);
        m_size = used + size;
    }
    void append(const muVCTrialMsgText& text) { append(text.m_text, text.m_size); }
    void append(int no) {
        muVCTrialName<N + 1> name;
        name.append(no);
        append(name.m_str, strlen(name.m_str));
    }
    // Appends a text, a number and another text.
    void append(const muVCTrialMsgText& before, const s32& no, const muVCTrialMsgText& after) {
        append(before);
        muVCTrialName<N + 1> name;
        name.append(no);
        append(name.m_str, strlen(name.m_str));
        append(after);
    }
};

// Makes a group for at most maxChildren objects on a model.
static inline nw4r::g3d::ScnMdlExpand* createExpand(Heaps::HeapType heap, int maxChildren, nw4r::g3d::ScnMdl* model) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
    return nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, maxChildren, model);
}

// The name of the model of an object (from the resource of the model), which the names of its animations start with.
static inline const char* getMdlName(MuObject* object) {
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    return data.m_toName != 0 ? (const char*)&data + data.m_toName : NULL;
}

// Each sets an animation of an object by its number: the name is the name of the model, the separator and the number.
static inline void setVisAnim(MuObject* object, int no) {
    object->changeVisAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setTexPatAnim(MuObject* object, int no) {
    object->changeTexPatAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setClrAnim(MuObject* object, int no) {
    object->changeClrAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setNodeAnim(MuObject* object, int no) {
    object->changeNodeAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setTexSrtAnim(MuObject* object, int no) {
    object->changeTexSrtAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

// Makes an object of a model file.
static inline MuObject* createObject(nw4r::g3d::ResFile* file, const char* name, int priority, Heaps::HeapType heap) {
    return MuObject::create(file, name, priority, NULL, heap);
}

// MATCH-ONLY: the original calls it from renderPre.
#pragma auto_inline off
// TODO: clean up, give variables real names
namespace jj_42DF8 {
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct GXColor {
    u8 r, g, b, a;
};

struct CopiedMatAccess {
    u32 data[13];
};

extern "C" {
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(
    void*, void*, u32);
void* GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(void*, bool);
void GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(void*, u32, u8*, s32*, s32*, s32*, s32*, s32*);
void GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(void*, u32, u8, s32, s32, s32, s32, s32);
void GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(void*, u32, GXColor*);
void GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(void*, u32, GXColor);
}

extern "C" void fn_40_42DF8(MuObject* self, u32 index, s32 alpha) {
    CopiedMatAccess access;
    __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(
        &access, self->m_scnMdl, index);
    void* channels = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, true);
    u32 channel = 2;

    for (s32 i = 0; i < 2; ++i) {
        s32 source, light, diffuse, attenuation, mask;
        u8 enable;
        GXColor color;

        GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(&channels, channel, &enable, &source, &light,
                    &diffuse, &attenuation, &mask);
        light = 0;
        GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(&channels, channel, enable, source, light,
                    diffuse, attenuation, mask);
        GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(&channels, channel, &color);
        color.a = color.a * alpha / 255;
        GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(&channels, channel, color);
        channel = 3;
    }
}
}

#pragma auto_inline reset

// TODO: clean up, give variables real names
namespace jj_42F04 {

extern "C" {
extern char __files[];
extern char lbl_40_data_17D98[];
int fprintf(void*, const char*, ...);
void abort();
void utf16to8__7MessageFPcPCw(char*, const void*);
}

struct BitReference {
    const unsigned int* words;
    unsigned int index;
    BitReference(const unsigned int* w, unsigned int i) : words(w), index(i) {}
    operator bool() const {
        unsigned int i = index;
        if (i >= 51) {
            fprintf(__files + 0xA0, lbl_40_data_17D98);
            abort();
        }
        return (words[i >> 5] & (1 << (i & 31))) != 0;
    }
};
struct Bits {
    unsigned int words[2];
    BitReference operator[](unsigned int i) const { return BitReference(words, i); }
};
typedef s64 Pair;
struct Entry { int a; int used; char pad[12]; };
struct GameData {
    Entry entries[34];
    float value;
    int pad2AC;
    int selected;
    char pad2B4[0x5FC-0x2B4];
    unsigned char kind;
    char pad5FD[0x6CC-0x5FD];
    unsigned int mode;
    char pad6D0[0x4898-0x6D0];
    Bits bits;
    char pad48A0[0x4900-0x48A0];
    Pair pair;
};
struct Save {
    char pad[12];
    unsigned char enabled;
    char padD;
    char name[18];
    GameData data;
};
typedef muAdvSaveLoadTask::SlotInfo Menu;
struct IdList { int values[42]; };
extern "C" void fn_40_42F04(Menu* self, short id, Save* save) {
    self->m_id = id;
    if (!save) {
        self->m_enabled = false;
        return;
    }
    IdList ids = { { 0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 19, 20, 21, 22, 24, 25, 4, 26, 27, 28, -1, -1, -1, -1, 35, 36, 37, 38, 39, 23, -1, 40, -1, 41, 42, 43 } };
    GameData* data = &save->data;
    self->m_enabled = save->enabled != 0;
    if (self->m_enabled) {
        self->m_kind = data->kind;
        self->m_ticks = data->pair;
        int value = (int)data->value;
        self->m_count = 42;
        self->m_value = value;
        self->m_mode = data->mode;
        self->m_count = 0;
        for (int i=0; i<42; ++i) {
            int kind = ids.values[i];
            bool usable;
            if (i == 26) {
                usable = data->bits[29] || data->bits[31];
                if (!usable) usable = data->bits[33];
            } else {
                usable = kind >= 0;
                if (usable) usable = data->bits[kind];
            }
            if (usable) {
                int other = -1;
                switch (kind) {
                case 15: other = 14; break;
                case 4: other = 3; break;
                }
                bool hasOther = other >= 0;
                if (hasOther) hasOther = data->bits[other];
                if (hasOther) usable = false;
                if (usable) {
                    unsigned char count = self->m_count;
                    self->m_list[count] = i;
                    self->m_count = count + 1;
                }
            }
        }
        utf16to8__7MessageFPcPCw(self->m_name, save->name);
        int selected = 0;
        for (int i=0; i<34; ++i) {
            if (data->entries[i].used) selected = i;
        }
        if (self->m_mode) selected = data->selected;
        self->m_selected = selected;
        self->m_mapped = lbl_40_data_17DC0[(short)selected];
    }
}
}

muAdvSaveLoadTask::muAdvSaveLoadTask(const muAdvSaveTaskParam* param, Heaps::HeapType heap, Heaps::HeapType resHeap, bool p4)
    : StandardMenu("AdvSaveLoad", param->unk0, resHeap == Heaps::MenuResource ? resHeap : static_cast<Heaps::HeapType>(0xFF)),
      unk1AC(heap), unk1B0(resHeap), unk1B8(0), unk1BC(0), unk1414(0), unk1418(-1), unk141C(-1), unk1420(0),
      unk1421(true), unk1422(false), unk1424(0), unk1428(0), unk142C(0), unk1430(0), unk1434(0.0f), unk1438(0.0f),
      unk143C(0x10), unk1440(false), unk1441(p4), unk1442(false), unk1443(false), unk1444(0) {
    unk2C_b1 = false;
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, true);
    m_unk42_5 = true;
}

// TODO: clean up, give variables real names
namespace jj_436B8 {
extern "C" void reset__Q210muRecorder4DataFPv(void*, int);
extern "C" void __dl__FPv(void*);

extern "C" void* fn_40_436B8(void* p, int del) {
    if (p) {
        reset__Q210muRecorder4DataFPv(p, 0);
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_43710 {
typedef unsigned char u8;

struct StageObject {
    u8 pad0[8];
    void* node;
    void* vtable;
    gfFileIOHandle handle;
};

extern "C" void clear__Q27utility8AutoFileFv(void*);
extern "C" void removeExist__6utListFP10utListNode(void*, void*);
extern "C" void __dl__FPv(void*);
extern "C" u8 lbl_40_data_182F8[];
extern "C" u8 lbl_8049E550[];

extern "C" StageObject* fn_40_43710(StageObject* self, int deleting) {
    if (self != 0) {
        self->vtable = lbl_40_data_182F8;
        clear__Q27utility8AutoFileFv(self);
        self->handle.release();
        self->handle.~gfFileIOHandle();
        if (self != 0) {
            if (self != 0) {
                removeExist__6utListFP10utListNode(lbl_8049E550, self);
                self->node = 0;
                if (self != 0) {
                    if (self->node != 0) {
                        removeExist__6utListFP10utListNode(0, self);
                        self->node = 0;
                    }
                }
            }
        }
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_437D0 {
extern "C" void fn_40_437D0(int* value)
{
    *value = 0;
}
}

muAdvSaveLoadTask::SaveBox::SaveBox() {}
muAdvSaveLoadTask::SaveBox::~SaveBox() {}

// TODO: clean up, give variables real names
namespace jj_43A04 {

extern "C" {
void setClearDepthBufferState__11gfSceneRootFQ211gfSceneRoot9LayerTypeb(void*, int, unsigned);
void detachMuObject__5MuMsgFP8MuObject(void*, void*);
void __dt__5MuMsgFv(void*, int);
void __destroy_arr(void*, void (*)(void*, int), int, int);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void exit__6gfTaskFv(void*);
void clear__Q27utility8AutoFileFv(void*, void*);
void release__14gfFileIOHandleFv(void*);
void __dt__14gfFileIOHandleFv(void*, int);
void removeExist__6utListFP10utListNode(void*, void*);
void __dt__Q27utility12StandardTaskFv(void*, int);
void __dl__FPv(void*);
void __dt__Q217muAdvSaveLoadTask7SaveBoxFv(void*, int);
void fn_40_436B8(void*, int);
extern char lbl_40_data_181C0[];
extern char lbl_40_data_182F8[];
extern char __vt__Q27utility11AutoResFile[];
extern char lbl_8049E550[];
extern char* g_gfSceneRoot;
}

class Obj5C { char pad[0x5C]; public: virtual void f(int); };

extern "C" void* fn_40_43A04(void* self, int arg) {
    char* s = (char*)self;
    unsigned int i;
    char* p;
    if (self) {
        *(void**)(s + 0x3C) = lbl_40_data_181C0;
        setClearDepthBufferState__11gfSceneRootFQ211gfSceneRoot9LayerTypeb(g_gfSceneRoot, 8, 0);
        p = s;
        i = 0;
        do {
            detachMuObject__5MuMsgFP8MuObject(*(void**)(s + 0x1888), *(void**)(p + 0x1580));
            i++;
            p += 0xC0;
        } while (i < 4U);
        if ((void*)(s + 0x1890)) {
            void* t = *(void**)(s + 0x1890);
            if (t) exit__6gfTaskFv(t);
            *(void**)(s + 0x1890) = 0;
        }
        if ((void*)(s + 0x188C)) {
            void* t = *(void**)(s + 0x188C);
            if (t) exit__6gfTaskFv(t);
            *(void**)(s + 0x188C) = 0;
        }
        if ((void*)(s + 0x1888)) {
            __dt__5MuMsgFv(*(void**)(s + 0x1888), 1);
        }
        __destroy_arr(s + 0x1580, __dt__Q217muAdvSaveLoadTask7SaveBoxFv, 0xC0, 4);
        if ((void*)(s + 0x157C)) {
            void* o = *(void**)(s + 0x157C);
            if (o) Destroy__Q34nw4r3g3d6G3dObjFv(o);
            *(void**)(s + 0x157C) = 0;
        }
        if ((void*)(s + 0x1578)) {
            void* o = *(void**)(s + 0x1578);
            if (o) Destroy__Q34nw4r3g3d6G3dObjFv(o);
            *(void**)(s + 0x1578) = 0;
        }
        if ((void*)(s + 0x1574)) {
            void* o = *(void**)(s + 0x1574);
            if (o) ((Obj5C*)o)->f(1);
        }
        if ((void*)(s + 0x1570)) {
            void* o = *(void**)(s + 0x1570);
            if (o) ((Obj5C*)o)->f(1);
        }
        if ((void*)(s + 0x156C)) {
            void* o = *(void**)(s + 0x156C);
            if (o) ((Obj5C*)o)->f(1);
        }
        if ((void*)(s + 0x1568)) {
            void* o = *(void**)(s + 0x1568);
            if (o) ((Obj5C*)o)->f(1);
        }
        if ((void*)(s + 0x1564)) {
            void* o = *(void**)(s + 0x1564);
            if (o) ((Obj5C*)o)->f(1);
        }
        if ((void*)(s + 0x1560)) {
            void* o = *(void**)(s + 0x1560);
            if (o) Destroy__Q34nw4r3g3d6G3dObjFv(o);
            *(void**)(s + 0x1560) = 0;
        }
        if ((void*)(s + 0x1548)) {
            *(void**)(s + 0x1554) = lbl_40_data_182F8;
            clear__Q27utility8AutoFileFv(s + 0x1548, lbl_40_data_182F8);
            release__14gfFileIOHandleFv(s + 0x1558);
            __dt__14gfFileIOHandleFv(s + 0x1558, -1);
            if ((void*)(s + 0x1548)) {
                if ((void*)(s + 0x1548)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x1548);
                    *(void**)(s + 0x1550) = 0;
                    if ((void*)(s + 0x1548)) {
                        if (*(void**)(s + 0x1550)) {
                            removeExist__6utListFP10utListNode(0, s + 0x1548);
                            *(void**)(s + 0x1550) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x1530)) {
            *(void**)(s + 0x153C) = lbl_40_data_182F8;
            clear__Q27utility8AutoFileFv(s + 0x1530, lbl_40_data_182F8);
            release__14gfFileIOHandleFv(s + 0x1540);
            __dt__14gfFileIOHandleFv(s + 0x1540, -1);
            if ((void*)(s + 0x1530)) {
                if ((void*)(s + 0x1530)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x1530);
                    *(void**)(s + 0x1538) = 0;
                    if ((void*)(s + 0x1530)) {
                        if (*(void**)(s + 0x1538)) {
                            removeExist__6utListFP10utListNode(0, s + 0x1530);
                            *(void**)(s + 0x1538) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x1518)) {
            *(void**)(s + 0x1524) = lbl_40_data_182F8;
            clear__Q27utility8AutoFileFv(s + 0x1518, lbl_40_data_182F8);
            release__14gfFileIOHandleFv(s + 0x1528);
            __dt__14gfFileIOHandleFv(s + 0x1528, -1);
            if ((void*)(s + 0x1518)) {
                if ((void*)(s + 0x1518)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x1518);
                    *(void**)(s + 0x1520) = 0;
                    if ((void*)(s + 0x1518)) {
                        if (*(void**)(s + 0x1520)) {
                            removeExist__6utListFP10utListNode(0, s + 0x1518);
                            *(void**)(s + 0x1520) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x14E4)) {
            *(void**)(s + 0x1514) = __vt__Q27utility11AutoResFile;
            *(void**)(s + 0x14F4) = __vt__Q27utility11AutoResFile + 8;
            clear__Q27utility8AutoFileFv(s + 0x14F8, __vt__Q27utility11AutoResFile);
            *(void**)(s + 0x14E4) = 0;
            *(char*)(s + 0x1510) = 0;
            if ((void*)(s + 0x14F8)) {
                *(void**)(s + 0x1504) = lbl_40_data_182F8;
                clear__Q27utility8AutoFileFv(s + 0x14F8, lbl_40_data_182F8);
                release__14gfFileIOHandleFv(s + 0x1508);
                __dt__14gfFileIOHandleFv(s + 0x1508, -1);
                if ((void*)(s + 0x14F8)) {
                    if ((void*)(s + 0x14F8)) {
                        removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x14F8);
                        *(void**)(s + 0x1500) = 0;
                        if ((void*)(s + 0x14F8)) {
                            if (*(void**)(s + 0x1500)) {
                                removeExist__6utListFP10utListNode(0, s + 0x14F8);
                                *(void**)(s + 0x1500) = 0;
                            }
                        }
                    }
                }
            }
            if ((void*)(s + 0x14E8)) {
                if ((void*)(s + 0x14E8)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x14E8);
                    *(void**)(s + 0x14F0) = 0;
                    if ((void*)(s + 0x14E8)) {
                        if (*(void**)(s + 0x14F0)) {
                            removeExist__6utListFP10utListNode(0, s + 0x14E8);
                            *(void**)(s + 0x14F0) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x14B0)) {
            *(void**)(s + 0x14E0) = __vt__Q27utility11AutoResFile;
            *(void**)(s + 0x14C0) = __vt__Q27utility11AutoResFile + 8;
            clear__Q27utility8AutoFileFv(s + 0x14C4, __vt__Q27utility11AutoResFile);
            *(void**)(s + 0x14B0) = 0;
            *(char*)(s + 0x14DC) = 0;
            if ((void*)(s + 0x14C4)) {
                *(void**)(s + 0x14D0) = lbl_40_data_182F8;
                clear__Q27utility8AutoFileFv(s + 0x14C4, lbl_40_data_182F8);
                release__14gfFileIOHandleFv(s + 0x14D4);
                __dt__14gfFileIOHandleFv(s + 0x14D4, -1);
                if ((void*)(s + 0x14C4)) {
                    if ((void*)(s + 0x14C4)) {
                        removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x14C4);
                        *(void**)(s + 0x14CC) = 0;
                        if ((void*)(s + 0x14C4)) {
                            if (*(void**)(s + 0x14CC)) {
                                removeExist__6utListFP10utListNode(0, s + 0x14C4);
                                *(void**)(s + 0x14CC) = 0;
                            }
                        }
                    }
                }
            }
            if ((void*)(s + 0x14B4)) {
                if ((void*)(s + 0x14B4)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x14B4);
                    *(void**)(s + 0x14BC) = 0;
                    if ((void*)(s + 0x14B4)) {
                        if (*(void**)(s + 0x14BC)) {
                            removeExist__6utListFP10utListNode(0, s + 0x14B4);
                            *(void**)(s + 0x14BC) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x147C)) {
            *(void**)(s + 0x14AC) = __vt__Q27utility11AutoResFile;
            *(void**)(s + 0x148C) = __vt__Q27utility11AutoResFile + 8;
            clear__Q27utility8AutoFileFv(s + 0x1490, __vt__Q27utility11AutoResFile);
            *(void**)(s + 0x147C) = 0;
            *(char*)(s + 0x14A8) = 0;
            if ((void*)(s + 0x1490)) {
                *(void**)(s + 0x149C) = lbl_40_data_182F8;
                clear__Q27utility8AutoFileFv(s + 0x1490, lbl_40_data_182F8);
                release__14gfFileIOHandleFv(s + 0x14A0);
                __dt__14gfFileIOHandleFv(s + 0x14A0, -1);
                if ((void*)(s + 0x1490)) {
                    if ((void*)(s + 0x1490)) {
                        removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x1490);
                        *(void**)(s + 0x1498) = 0;
                        if ((void*)(s + 0x1490)) {
                            if (*(void**)(s + 0x1498)) {
                                removeExist__6utListFP10utListNode(0, s + 0x1490);
                                *(void**)(s + 0x1498) = 0;
                            }
                        }
                    }
                }
            }
            if ((void*)(s + 0x1480)) {
                if ((void*)(s + 0x1480)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x1480);
                    *(void**)(s + 0x1488) = 0;
                    if ((void*)(s + 0x1480)) {
                        if (*(void**)(s + 0x1488)) {
                            removeExist__6utListFP10utListNode(0, s + 0x1480);
                            *(void**)(s + 0x1488) = 0;
                        }
                    }
                }
            }
        }
        if ((void*)(s + 0x1448)) {
            *(void**)(s + 0x1478) = __vt__Q27utility11AutoResFile;
            *(void**)(s + 0x1458) = __vt__Q27utility11AutoResFile + 8;
            clear__Q27utility8AutoFileFv(s + 0x145C, __vt__Q27utility11AutoResFile);
            *(void**)(s + 0x1448) = 0;
            *(char*)(s + 0x1474) = 0;
            if ((void*)(s + 0x145C)) {
                *(void**)(s + 0x1468) = lbl_40_data_182F8;
                clear__Q27utility8AutoFileFv(s + 0x145C, lbl_40_data_182F8);
                release__14gfFileIOHandleFv(s + 0x146C);
                __dt__14gfFileIOHandleFv(s + 0x146C, -1);
                if ((void*)(s + 0x145C)) {
                    if ((void*)(s + 0x145C)) {
                        removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x145C);
                        *(void**)(s + 0x1464) = 0;
                        if ((void*)(s + 0x145C)) {
                            if (*(void**)(s + 0x1464)) {
                                removeExist__6utListFP10utListNode(0, s + 0x145C);
                                *(void**)(s + 0x1464) = 0;
                            }
                        }
                    }
                }
            }
            if ((void*)(s + 0x144C)) {
                if ((void*)(s + 0x144C)) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x144C);
                    *(void**)(s + 0x1454) = 0;
                    if ((void*)(s + 0x144C)) {
                        if (*(void**)(s + 0x1454)) {
                            removeExist__6utListFP10utListNode(0, s + 0x144C);
                            *(void**)(s + 0x1454) = 0;
                        }
                    }
                }
            }
        }
        __destroy_arr(s + 0x1348, fn_40_436B8, 4, 0x33);
        if ((void*)(s + 0x1B4)) {
            void* t = *(void**)(s + 0x1B4);
            if (t) exit__6gfTaskFv(t);
            *(void**)(s + 0x1B4) = 0;
        }
        if (self) __dt__Q27utility12StandardTaskFv(self, 0);
        if (arg > 0) {
            void* p2 = self;
            __dl__FPv(p2);
        }
    }
    return self;
}
}

void muAdvSaveLoadTask::loadResource() {
    unk1448.request("/menu/common/Wait.brres", unk1B0, 0);
    unk147C.request("/menu/cmnwindow/wifi_notice_wnd.brres", unk1B0, 0);
    unk14B0.request("/menu/common/CharaFaceTex.brres", unk1B0, 0);
    unk14E4.request("/menu/adventure/name_sel.brres", unk1B0, 0);
    unk1518.request("/menu/msg/adv_save_load.msbin", unk1B0, 0);
    unk1530.request("/menu/msg/adv_selmap.msbin", unk1B0, 0);
    unk1548.request("/menu/msg/wifi_common.msbin", unk1B0, 0);
    muMenu::loadMenuSound();
}


void muAdvSaveLoadTask::createModel() {
    muVCTrialName<33> pos("pos0");
    unk143C = 0x10;
    unk1560.reset(fn_801AB6CC(gfHeapManager::getMEMAllocator(unk1AC), NULL, 5));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info,
                       static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::ScnObj*>(unk1560.get())));
    nw4r::g3d::ScnGroup* group = unk1560.get();

    unk1564.reset(createObject(&unk14E4, "MenAdvMenu0000_TopN", unk143C++, unk1B0));
    group->Insert(group->Size(), unk1564->m_sceneModel);

    unk1568.reset(createObject(&unk14E4, "MenAdvSave0000_TopN", unk143C++, unk1B0));
    unk1578.reset(createExpand(unk1AC, 2, unk1568->m_sceneModel));
    group->Insert(group->Size(), unk1578.get());

    unk156C.reset(createObject(&unk14E4, "MenAdvSave0001_TopN", unk143C++, unk1B0));
    unk157C.reset(createExpand(unk1AC, 5, unk156C->m_sceneModel));
    group->Insert(group->Size(), unk157C.get());

    for (u32 i = 0; i < 4; i++) {
        SaveBox& box = unk1580[i];
        unk143C = 0x18;
        box.unk0.reset(createObject(&unk14E4, "MenAdvSave0002_TopN", unk143C++, unk1B0));
        MuObject* object = box.unk0.get();
        setVisAnim(object, 0);
        box.unk0->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        object = box.unk0.get();
        setTexPatAnim(object, 0);
        box.unk0->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        nw4r::g3d::ScnMdlExpand* expand = createExpand(unk1AC, 4, box.unk0->m_sceneModel);
        box.unkB8.reset(expand);
        {
            muVCTrialName<33> node = pos + (int)i;
            unk157C->PushBack(expand, node.m_str);
        }

        box.unk4.reset(createObject(&unk14E4, "MenAdvSave0003_TopN", unk143C, unk1B0));
        {
            muVCTrialName<33> node = pos + 0;
            box.unkB8->PushBack(box.unk4->m_sceneModel, node.m_str);
        }
        object = box.unk4.get();
        setTexPatAnim(object, 0);
        box.unk4->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        object = box.unk4.get();
        setClrAnim(object, 0);
        box.unk4->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);

        box.unk8.reset(createObject(&unk14E4, "MenAdvSave0004_TopN", unk143C, unk1B0));
        object = box.unk8.get();
        setNodeAnim(object, 0);
        object = box.unk8.get();
        setClrAnim(object, 0);
        object = box.unk8.get();
        setTexSrtAnim(object, 0);

        // MATCH-ONLY: the two names are constant references: only the one of the loop below is kept in a register.
        const char* const& mdlName = "MenAdvSave0005_TopN";
        box.unkC.reset(MuObject::create(&unk14E4, mdlName, unk143C, NULL, unk1B0));
        object = box.unkC.get();
        setNodeAnim(object, 0);
        box.unkC->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        expand = createExpand(unk1AC, 42, box.unkC->m_sceneModel);
        box.unkBC.reset(expand);
        {
            muVCTrialName<33> node = pos + 2;
            box.unkB8->PushBack(expand, node.m_str);
        }
        for (u32 j = 0; j < 42; j++) {
            const char* const& name = "MenAdvSave0006_TopN";
            std::auto_ptr<MuObject>* face = &box.unk10[j];
            face->reset(MuObject::create(&unk14E4, name, unk143C++, NULL, unk1B0));
        }
    }

    unk1570.reset(createObject(&unk14E4, "MenAdvSave0007_TopN", unk143C++, unk1B0));
    MuObject* object = unk1570.get();
    setClrAnim(object, 0);

    unk1574.reset(createObject(&unk14E4, "MenAdvSave0010_TopN", unk143C++, unk1B0));
    {
        muVCTrialName<33> node = pos + 0;
        unk1578->PushBack(unk1574->m_sceneModel, node.m_str);
    }
    object = unk1574.get();
    setVisAnim(object, 1);
    unk1574->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    object = unk1574.get();
    setClrAnim(object, 0);

    nw4r::g3d::ResMdl& resMdl = unk1574->m_resMdl;
    unk1880 = resMdl.GetResNode("upN");
    unk1884 = resMdl.GetResNode("downN");

    // MATCH-ONLY: the comma expression sets the register of the message data.
    unk1B4.reset(new (unk1AC) muRecorder(1, unk1448, unk147C, (0, unk1548.m_handle.getBuffer()), unk1560.get(), 0x20,
                                         unk1AC, unk1B0, 0, fn_800BA3D8(&m_controller), "muRecorder"));
    initMsg();
    updatePanel();
}

void muAdvSaveLoadTask::initMsg() {
    unk1888.reset(MuMsg::create(1, unk1AC, unk1B0));
    unk1888->allocMsgBuf(0x100, 24);
    void* messages = unk1518.m_handle.getBuffer();
    unk1888->setMsgData(messages);
    u32 message = 0;
    for (u32 box = 0; box < 4; ++box) {
        for (int line = 0; line < 6; ++line, ++message) {
            float size = line <= 3 ? 1.0f / 12.0f : 1.0f / 18.0f;
            unk1888->attachScnMdlSimple(message, unk1580[box].unk0->m_sceneModel, line, size);
            MuMsg::AlignMode align;
            switch (line) {
            case 0: case 1: case 2: case 3: align = MuMsg::Align_Center; break;
            case 4: case 5: align = MuMsg::Align_Left; break;
            }
            unk1888->setAlignMode(message, align);
        }
    }
}

// A text of the message file by its number: where it is and how long it is.
struct muMsgIndexText {
    char* m_text;
    u32 m_size;

    muMsgIndexText(void* data, u32 index) { Message::getPrintIndexData(data, index, &m_text, &m_size); }
};

void muAdvSaveLoadTask::dispMsg(const SlotInfo& info, u32 panel, float scroll) {
    float visible = 1.0f;
    if (panel == 0) {
        visible = 1.0f - scroll;
    } else if (panel == 3) {
        visible = scroll;
    }
    u8 alpha = 255.0f * visible;
    u32 first = panel * 6;
    u32 line = first;
    unk1888->setFontColor(line++, 0, 0, 0, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 5, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 6, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 7, alpha);
    unk1888->setFontColor(line++, 0xFF, 0xFF, 0xFF, alpha);
    unk1888->setFontColor(line++, 0xFF, 0xFF, 0xFF, alpha);

    u32 msg = first;
    if (info.m_name[0] == '\0') {
        unk1888->printIndex(msg++, 4, NULL);
    } else {
        unk1888->printf(msg++, info.m_name);
    }
    {
        muVCTrialText<0x80> text;
        muVCTrialMsgText unit(unk1888.get(), 7);
        text.append(info.m_value);
        text.append(unit);
        unk1888->printData(msg++, text.m_data, text.m_size);
        msg++;
    }
    {
        u32 sec = info.m_ticks / OS_TIME_SPEED;
        u32 min = sec / 60;
        u32 hour = min / 60;
        min -= hour * 60;
        char time[0x20];
        if (hour != 0) {
            sprintf(time, "%d:%02d", hour, min);
        } else {
            sprintf(time, " 0:%02d", min);
        }
        unk1888->printf(msg++, time);
        msg++;
    }
    {
        muVCTrialText<0x80> text;
        muMsgIndexText mapped(unk1530.m_handle.getBuffer(), info.m_mapped);
        text.append(mapped.m_text, mapped.m_size);
        unk1888->printData(msg++, text.m_data, text.m_size);
    }
}

void muAdvSaveLoadTask::update() {
    controllProc();
    updateScroll();
    updatePanel();
}

bool muAdvSaveLoadTask::loading(bool advance) {
    if (unk1418 < 0) return true;
    if (unk1B4->unk100 != 0) return false;
    if (unk141C >= 0) return true;
    {
        muRecorder::Data data = unk1B4->getAdvData();
        muRecorder::Data& destination = unk1348[unk1418];
        void* buffer = data.unk0;
        data.unk0 = 0;
        destination.reset(buffer);
    }
    initSlotList(unk1418 + 1);
    if (unk1B4->unk104 != 0) {
        unk141C = unk1418;
        return false;
    }
    if (advance && unk1418 >= 0 && unk141C < 0) {
        if ((u32)unk1418 < 50) {
            ++unk1418;
            unk1B4->loadAdv(unk1418);
        } else {
            unk1418 = -1;
        }
    }
    return true;
}

muRecorder::Data muRecorder::getAdvData() {
    Data data;
    void* buffer = m_advData.unk0;
    m_advData.unk0 = 0;
    data.reset(buffer);
    return data;
}

// The speed of the sub stick, up and down.
static inline float getStickSpeed(muMenuController* controller) {
    gfPadStatus pad = fn_800B9F90(controller, 0);
    return utility::adjustStick(pad.m_subStickY, 0.1f, 0.5f);
}

// Opens a notice window when a slot could not be loaded and goes on with the next slot; true if there was no error.
// HYPOTHESIS: an inline of the original without a name in the map.
inline bool muAdvSaveLoadTask::checkLoadError() {
    if (unk141C >= 0) {
        muVCTrialText<0x200> text;
        if (unk141C > 0) {
            text.append(muVCTrialMsgText(unk1888.get(), 1), unk141C, muVCTrialMsgText(unk1888.get(), 2));
        } else {
            text.append(muVCTrialMsgText(unk1888.get(), 3));
        }
        int size;
        void* group = unk1560.get();
        size = text.m_size;
        unk188C.reset(fn_800BF048(0, text.m_data, size, &unk147C, group, unk143C, 0, unk1AC, unk1B0, 0, 0,
                                  fn_800BA3D8(&m_controller)));
        unk141C = -1;
        if (unk1418 >= 0 && unk141C < 0) {
            if ((u32)unk1418 < 50) {
                ++unk1418;
                unk1B4->loadAdv(unk1418);
            } else {
                unk1418 = -1;
            }
        }
        return false;
    }
    return true;
}

// Takes the whole part out of a value and leaves the rest in it.
static inline int takeWhole(float& value) {
    float whole;
    value = modff(value, &whole);
    return whole;
}

// Moves the list by the sub stick.
static inline void scrollByStick(muAdvSaveLoadTask* task) {
    task->unk1438 += getStickSpeed(&task->m_controller);
    if (__fabsf(task->unk1438) >= 1.0f) {
        task->moveScrollCore(-takeWhole(task->unk1438));
    }
}

// HYPOTHESIS: the original is a coroutine whose states are source lines (like muRecorder::processDefault).
void muAdvSaveLoadTask::controllProc() {
    gfPadStatus pad = fn_800B9F90(&m_controller, 0);
    switch (unk1430) {
    case 0:
        unk1430 = 821;
    case 821:
        unk1B4->check();
        unk1430 = 825;
        break;
    case 825:
        if (!muMenu::isLoadFinishMenuSound()) {
            break;
        }
        if (--unk142C > 0) {
            break;
        }
        unk142C = 0;
        if (unk1B4->unk100 != 0) {
            break;
        }
        if (!onCheckFinished(unk1B4->unk104 == 0)) {
            goto finish;
        }
        unk1418 = 0;
        unk1B4->loadAdv(unk1418);
        unk1430 = 849;
        break;
    case 849:
        loading(true);
        if (unk1BC < 1) {
            break;
        }
    select:
        unk1440 = false;
        unk1430 = 860;
        break;
    case 860: {
        unk1B8 = 0;
        loading(true);
        bool isOk = checkLoadError();
        if (!isOk) {
            goto decided;
        }

        if (unk1BC <= 3) {
            unk1424 = 0;
        } else if (m_controller.m_trigger & 1) {
            if (unk1424 != 0) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            unk1424 = 0;
        } else if (m_controller.m_trigger & 2) {
            if (unk1424 != 1) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            unk1424 = 1;
        }

        if (unk1443) {
            float whole;
            float rest = modff(unk1434, &whole);
            int top = whole;
            int last = top + (0.0f == rest ? -1 : 0);
            const int& bottom = last + 4;
            int cursor = unk1414;
            if (cursor >= top && cursor < bottom) {
                unk1443 = false;
            }
        } else {
            switch (unk1424) {
            case 0:
                if (moveCursor()) {
                    goto decided;
                }
                break;
            case 1: {
                int prev = unk1414;
                if (m_controller.m_trigger & 8) {
                    moveScrollCore(-3);
                } else if (m_controller.m_trigger & 4) {
                    moveScrollCore(3);
                } else if (m_controller.m_held == 0) {
                    scrollByStick(this);
                }
                if (prev != unk1414 && unk1444 <= 0) {
                    unk1444 = 3;
                    g_sndSystem->playSE(static_cast<SndID>(7), -1, 0, 0, -1);
                }
                break;
            }
            }
        }
        if (!(m_controller.m_held & 0xC)) {
            if (0.0f == utility::adjustStick(fn_800B9F90(&m_controller, 0).m_subStickY, 0.1f, 0.5f)) {
                unk1442 = false;
            }
        }
        if (pad.m_buttonsPressedThisFrame.bits & 0x200) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            onCancel();
            unk1440 = true;
            goto decided;
        }
        return;
    }
    decided:
        unk1430 = 908;
        break;
    case 908:
        loading(true);
        if (unk188C.get() != NULL) {
            if (unk188C->m_step != 3) {
                break;
            }
            unk1420 = unk188C->m_selected;
            unk1421 = unk1421 && unk1420 == 0;
            unk188C.reset(NULL);
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            if (unk1420 == 0) {
                goto select;
            }
        }
        if (unk1440) {
            goto finish;
        }
        unk1430 = 937;
        break;
    case 937:
        if (!loading(false)) {
            break;
        }
        onDecided();
        unk1430 = 946;
        break;
    case 946:
        if (unk1B4->unk100 != 0) {
            break;
        }
        afterDecided();
        unk1430 = 955;
        break;
    case 955:
        if (unk1B4->unk100 != 0) {
            break;
        }
        if (unk1418 >= 0 && unk141C < 0) {
            if ((u32)unk1418 < 50) {
                ++unk1418;
                unk1B4->loadAdv(unk1418);
            } else {
                unk1418 = -1;
            }
        }
        if (unk1441) {
            goto select;
        }
    finish:
        if (unk1422) {
            unk1890.reset(utility::FadeOutTask::create(unk1AC));
        }
        unk1418 = -1;
        unk1430 = 973;
        break;
    case 973:
        if (unk1890.get() != NULL && !unk1890->isEnd()) {
            break;
        }
        if (unk1B4->unk100 != 0) {
            break;
        }
        unk1B8 = 1;
        break;
    }
}

bool muAdvSaveLoadTask::moveCursor() {
    gfPadStatus pad = fn_800B9F90(&m_controller, 0);
    u32 trigger = m_controller.m_trigger;
    int prev = unk1414;
    bool isScroll = false;
    if (pad.m_buttonsPressedThisFrame.bits & 0x100) {
        bool isSelected = onSelected();
        if (isSelected) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
        return isSelected;
    }
    if (trigger & 8) {
        unk1414 = prev - 1 > 0 ? prev - 1 : 0;
        unk1428 = unk1428 < unk1414 ? unk1428 : unk1414;
    } else if (trigger & 4) {
        int cursor = prev + 1;
        int last = unk1BC - 1;
        unk1414 = cursor < last ? cursor : last;
        int top = unk1414 - 2;
        unk1428 = unk1428 > top ? unk1428 : top;
    } else if (m_controller.m_held == 0) {
        isScroll = true;
        unk1438 += getStickSpeed(&m_controller);
        if (__fabsf(unk1438) >= 1.0f) {
            float whole;
            unk1438 = modff(unk1438, &whole);
            moveScrollCore(-(int)whole);
        }
    }
    if (prev != unk1414) {
        if (isScroll) {
            if (unk1444 <= 0) {
                unk1444 = 3;
                g_sndSystem->playSE(static_cast<SndID>(7), -1, 0, 0, -1);
            }
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
    }
    return false;
}

void muAdvSaveLoadTask::moveScrollCore(int amount) {
    int maximum = unk1BC - 3;
    if (maximum <= 0) return;
    int selection = unk1414 - unk1428;
    unk1428 += amount;
    bool wrap = !unk1442 && unk1418 < 0;
    if (unk1428 < 0) {
        unk1443 = wrap && unk1428 <= amount;
        unk1428 = unk1443 ? maximum : 0;
    } else if (unk1428 > maximum) {
        unk1443 = wrap && unk1428 >= maximum + amount;
        unk1428 = unk1443 ? 0 : maximum;
    }
    unk1414 = unk1428 + selection;
    unk1442 = true;
}


void muAdvSaveLoadTask::updateScroll() {
    int wait = unk1444 - 1;
    unk1444 = wait > 0 ? wait : 0;
    unk1578->Remove(unk1574->m_sceneModel);
    if (unk1BC > 3) {
        muVCTrialName<17> pos("pos0");
        muVCTrialName<17> node = pos + 0;
        unk1578->PushBack(unk1574->m_sceneModel, node.m_str);

        float target = unk1428;
        float step = 0.1f * (target - unk1434);
        unk1434 += step;
        if (nw4r::math::FAbs(step) < 1e-5f) {
            unk1434 = target;
        }
        float low = -33.4f;
        float count = unk1BC;
        float y = 35.4f * (-unk1434 / count);
        float above = y - low;
        y = nw4r::math::FSelect(above, y, low);
        Vec3f up(0.0f, y, 0.0f);
        unk1880.SetTranslate(up.m_x, up.m_y, up.m_z);
        int shown = unk1BC < 3 ? unk1BC : 3;
        const float& bottom = 35.4f * (-(unk1434 + shown) / count);
        Vec3f down(0.0f, nw4r::math::FSelect(bottom - -2.0f, -2.0f, bottom) - y, 0.0f);
        unk1884.SetTranslate(down.m_x, down.m_y, down.m_z);
        unk1574->setFrameVisible((int)(unk1424 == 1));
    }
}

extern const float lbl_40_rodata_B38[2];

static inline muVCTrialName<17> getFaceNode(const char* const& prefix, int no) {
    const char* zero = no < 10 ? "0" : "";
    return muVCTrialName<17>(prefix) + zero + no;
}

void muAdvSaveLoadTask::updatePanel() {
    muVCTrialName<33> pos("pos0");
    SaveBox* boxes;
    int cursor = unk1414;
    float whole;
    float rest = modff(unk1434, &whole);
    int top = whole;
    int left = unk1BC - top;
    cursor -= top;
    int count = left < 4 ? left : 4;

    Vec3f trans(0.0f, lbl_40_rodata_B38[0] * rest, 0.0f);
    unk156C->setTrans(&trans);
    unk157C->Remove(unk1570->m_sceneModel);
    if (unk1424 == 0 && cursor >= 0 && cursor < count) {
        muVCTrialName<33> node = pos + cursor;
        unk157C->PushBack(unk1570->m_sceneModel, node.m_str);
    }

    boxes = unk1580;
    for (int i = 0; i < count; i++) {
        const SlotInfo& info = unk1C0[top + i];
        SaveBox& box = boxes[i];
        int kind = 3;
        if (info.m_id == 0) {
            kind = 1;
        }
        if (!info.m_enabled) {
            int shown = 2;
            if (kind == 1) {
                shown = 0;
            }
            kind = shown;
        }
        box.unk0->setFrameVisible(kind);
        box.unk0->setFrameTex(info.m_id);
        switch (kind) {
        case 1:
        case 3: {
            float frame = info.m_kind + 1;
            box.unk4->setFrameTex(frame);
            box.unk4->setFrameMatCol(frame);
            box.unkB8->Remove(box.unk8->m_sceneModel);
            if (info.m_mode) {
                muVCTrialName<33> node = pos + 1;
                box.unkB8->PushBack(box.unk8->m_sceneModel, node.m_str);
            }
            box.unkC->setFrameNode(info.m_count - 1);
            for (u32 j = 0; j < 42; j++) {
                box.unkBC->Remove(box.unk10[j]->m_sceneModel);
            }
            for (int j = 0; j < info.m_count; j++) {
                std::auto_ptr<MuObject>* face = &box.unk10[j];
                (*face)->changeMaterialTex("Char_Face_Mat", info.m_list[j] + 1, &unk14B0);
                muVCTrialName<17> node = getFaceNode("pos", j);
                box.unkBC->PushBack((*face)->m_sceneModel, node.m_str);
            }
            dispMsg(info, i, rest);
            break;
        }
        case 0:
        case 2: {
            int frame = 0;
            box.unk4->setFrameTex(frame);
            box.unk4->setFrameMatCol(frame);
            box.unkB8->Remove(box.unk8->m_sceneModel);
            for (u32 j = 0; j < 42; j++) {
                box.unkBC->Remove(box.unk10[j]->m_sceneModel);
            }
            u32 line = i * 6;
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            break;
        }
        }
    }

    for (u32 i = 0; i < 4; i++) {
        SaveBox& box = boxes[i];
        unk157C->Remove(box.unkB8.get());
        if ((int)i < count || 0.0f != rest) {
            muVCTrialName<33> node = pos + (int)i;
            unk157C->PushBack(box.unkB8.get(), node.m_str);
        }
    }
}

// The alpha of a material: all but the panel's own keep the full one.
static inline u8 getMatAlpha(u32 i, u32 panel, u8 alpha, int panelAlpha) { return i != panel ? alpha : (u8)panelAlpha; }

// Sets the alpha of the materials of an object: one for the panel itself (lambert235) and one for all the others.
static inline void setPanelAlpha(MuObject* object, u8 alpha, bool hasPanel) {
    nw4r::g3d::ResMdl* const mdl = &object->m_resMdl;
    nw4r::g3d::ResMat mat = mdl->GetResMat("lambert235");
    u32 panel = (u32)-1;
    if (hasPanel) {
        panel = mat.IsValid() ? mat.ref().m_id : (u32)-1;
    }
    const int& panelAlpha = alpha * 0x33 / 255;
    for (u32 i = 0; i < mdl->GetResMatNumEntries(); i++) {
        jj_42DF8::fn_40_42DF8(object, i, getMatAlpha(i, panel, alpha, panelAlpha));
    }
}

void muAdvSaveLoadTask::renderPre() {
    if (m_unk42_6) {
        float whole;
        float rest = modff(unk1434, &whole);
        float visible = 1.0f - rest;
        int index = 0;
        for (int i = 0; i < 2; i++) {
            SaveBox& box = unk1580[index];
            u8 alpha = 255.0f * visible;
            setPanelAlpha(box.unk0.get(), alpha, true);
            setPanelAlpha(box.unk4.get(), alpha, false);
            setPanelAlpha(box.unk8.get(), alpha, false);
            setPanelAlpha(box.unkC.get(), alpha, false);
            for (u32 j = 0; j < 42; j++) {
                setPanelAlpha(box.unk10[j].get(), alpha, false);
            }
            visible = rest;
            index = 3;
        }
    }
}

muAdvSaveTask* muAdvSaveTask::create(const muAdvSaveTaskParam* param, Heaps::HeapType p2, u32 p3) {
    return new (p2) muAdvSaveTask(param, p2, static_cast<Heaps::HeapType>(p3));
}

// TODO: clean up, give variables real names
namespace jj_475CC {
extern "C" {
void fn_40_43A04(void* p, int flag);
void __dl__FPv(void* p);
}

extern "C" void* fn_40_475CC(void* p, int n) {
    if (p) {
        fn_40_43A04(p, 0);
        if (n > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_47624 {
extern "C" void* fn_40_47624(void* a, void* b)
{
    return b;
}
}

// TODO: clean up, give variables real names
namespace jj_4762C {
extern "C" void fn_40_42F04(void* a, int b, int c);

extern "C" void fn_40_4762C(void* arg1, int arg2) {
    char* base = (char*)arg1;
    int* field = (int*)(base + 0x1bc);
    *field = 0;
    int* ptr = (int*)(base + 4);
    for (int i = 1; i < arg2; i++) {
        int idx = *field;
        *field = idx + 1;
        int val = ptr[0x4D2];
        fn_40_42F04(base + idx * 0x58 + 0x1c0, i, val);
        ptr++;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_476B8 {
extern "C" {
void exit__6gfTaskFv(void* task);
unsigned char fn_800BA3D8(void* a, void* b);
void* fn_800BEEB8(int a1, int a2, int a3, void* a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);
}

extern "C" s32 fn_40_476B8(u8* self) {
    u8* p = self + *(s32*)(self + 0x1414) * 0x58;
    s32 mode = 9;
    if ((p[0x1C0] >> 7) & 1) {
        mode = 0xB;
    }
    u8* p1888 = *(u8**)(self + 0x1888);
    s32 r30 = *(s32*)(self + 0x1560);
    s32 r29 = *(s32*)(p1888 + 4);
    s32 b = fn_800BA3D8(self + 0x100, p1888) & 0xFF;
    void* task = fn_800BEEB8(1, r29, mode, self + 0x147C, r30, *(s32*)(self + 0x143C), 0,
                             *(s32*)(self + 0x1AC), *(s32*)(self + 0x1B0), 0, 0, b);
    void* old = *(void**)(self + 0x188C);
    if (old != 0) {
        exit__6gfTaskFv(old);
    }
    *(void**)(self + 0x188C) = task;
    return 1;
}
}

// Adds the time since the last update to the play time of the adventure (as adAutoSave::init).
static inline void updatePlayTime() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (!adv->m_flags.m_unk1 && !adv->m_flags.m_unk0) {
        s64 playTicks, totalTicks, playElapsed, totalElapsed;
        gmAdvData* advData;
        u32 ticksPerSecond, frameTicks;
        GameGlobal* game;
        playTicks = adv->m_playTicks;
        totalTicks = adv->m_totalTicks;
        s64 now = OSGetTime();
        game = g_GameGlobal;
        advData = game->m_advData;
        ticksPerSecond = OS_TIME_SPEED;
        playElapsed = now - advData->m_playStamp;
        totalElapsed = now - advData->m_totalStamp;
        frameTicks = ticksPerSecond / 60;
        playElapsed -= playElapsed % frameTicks;
        totalElapsed -= totalElapsed % frameTicks;
        if (!advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        s64 limit = (s64)ticksPerSecond * 3599999;
        if (playTicks > limit) {
            playTicks = limit;
        }
        if (totalTicks > limit) {
            totalTicks = limit;
        }
        advData->m_playTicks = playTicks;
        game->m_advData->m_totalTicks = totalTicks;
        game->m_advData->m_playFrames += playElapsed / frameTicks;
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        gmAdvData* stamps = g_GameGlobal->m_advData;
        stamps->m_playStamp = OSGetTime();
        stamps = g_GameGlobal->m_advData;
        stamps->m_totalStamp = OSGetTime();
    }
}

// Updates the play time of the adventure, puts its save data into a slot and writes it.
static inline void saveSlot(muAdvSaveTask* task, s32 slot) {
    updatePlayTime();

    GameGlobal* game = g_GameGlobal;
    void* data = gfHeapManager::alloc(task->unk1B0, GameGlobal::getAdventureSaveDataSize());
    game->getAdventureSaveData(data);
    task->unk1348[slot].reset(data);
    task->initSlotList(task->unk1BC + 1);
    task->unk1B4->saveAdv(slot);
}

void muAdvSaveTask::onDecided() {
    saveSlot(this, unk1C0[unk1414].m_id);
}

// TODO: clean up, give variables real names
namespace jj_47A64 {
extern "C" {
void saveAdv__10muRecorderFUl(void* a, int b);

void fn_40_47A64(void* self)
{
    saveAdv__10muRecorderFUl(*(void**)((char*)self + 0x1b4), 0);
}
}
}

// TODO: clean up, give variables real names
namespace jj_47A70 {
extern "C" {
void exit__6gfTaskFv(void* task);
unsigned char fn_800BA3D8(void* a, void* b);
void* fn_800BEEB8(int a1, int a2, int a3, void* a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);
}

extern "C" void fn_40_47A70(unsigned char* self) {
    if (self[0x1421] != 0) {
        unsigned char* p = *(unsigned char**)(self + 0x1888);
        int r31 = *(int*)(self + 0x1560);
        int r30 = *(int*)(p + 4);
        int b = fn_800BA3D8(self + 0x100, p);
        int b1b0 = *(int*)(self + 0x1B0);
        void* task = fn_800BEEB8(1, r30, 0xC, self + 0x147C, r31, *(int*)(self + 0x143C), 0, *(int*)(self + 0x1AC), b1b0, 0, 0, b & 0xFF);
        void* old = *(void**)(self + 0x188C);
        if (old != 0) {
            exit__6gfTaskFv(old);
        }
        *(void**)(self + 0x188C) = task;
    }
}
}

muAdvLoadTask* muAdvLoadTask::create(const muAdvLoadTaskParam* param) {
    return new (Heaps::MenuInstance) muAdvLoadTask(param, Heaps::MenuInstance, Heaps::MenuResource);
}

// TODO: clean up, give variables real names
namespace jj_47B90 {
extern "C" s32 fn_40_47B90(void) {
    return 0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_47B98 {
extern "C" void fn_40_42F04(void* a, int b, int c);

extern "C" void fn_40_47B98(char* base, int n) {
    *(int*)(base + 0x1bc) = 0;
    int* q = (int*)base;
    for (int i = 0; i < n; i++) {
        int cnt = *(int*)(base + 0x1bc);
        char* t = base;
        t = t + cnt * 0x58;
        char* p = t + 0x1c0;
        fn_40_42F04(p, i, q[0x1348 / 4]);
        if (i == 0 || ((p[0] >> 7) & 1)) {
            *(int*)(base + 0x1bc) = *(int*)(base + 0x1bc) + 1;
        }
        q++;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_47C30 {
typedef unsigned char u8;
typedef int s32;

extern "C" {
void exit__6gfTaskFv(void* task);
unsigned char fn_800BA3D8(void* a, void* b);
void* fn_800BEEB8(int a1, int a2, int a3, void* a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);
}

extern "C" s32 fn_40_47C30(u8* self) {
    u8* p = self + *(s32*)(self + 0x1414) * 0x58;
    short idx = *(short*)(p + 0x202);
    s32 v = *(s32*)(self + idx * 4 + 0x1348);

    if (((p[0x1C0] >> 7) & 1) && v != 0) {
        u8* p1888 = *(u8**)(self + 0x1888);
        s32 r30 = *(s32*)(self + 0x1560);
        s32 r29 = *(s32*)(p1888 + 4);
        s32 b = fn_800BA3D8(self + 0x100, p1888) & 0xFF;
        void* task = fn_800BEEB8(1, r29, 0xA, self + 0x147C, r30, *(s32*)(self + 0x143C), 0,
                                 *(s32*)(self + 0x1AC), *(s32*)(self + 0x1B0), 0, 0, b);
        void* old = *(void**)(self + 0x188C);
        if (old != 0) {
            exit__6gfTaskFv(old);
        }
        *(void**)(self + 0x188C) = task;
    } else {
        u8* p1888 = *(u8**)(self + 0x1888);
        s32 r29 = *(s32*)(self + 0x1560);
        s32 r30 = *(s32*)(p1888 + 4);
        s32 b = fn_800BA3D8(self + 0x100, p1888) & 0xFF;
        void* task = fn_800BEEB8(0, r30, 0, self + 0x147C, r29, *(s32*)(self + 0x143C), 0,
                                 *(s32*)(self + 0x1AC), *(s32*)(self + 0x1B0), 0, 0, b);
        void* old = *(void**)(self + 0x188C);
        if (old != 0) {
            exit__6gfTaskFv(old);
        }
        *(void**)(self + 0x188C) = task;
    }
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_47D80 {
extern "C" void fn_8004EFA8(void* a, void* b);

extern "C" {
void fn_40_47D80(char* self) {
    int idx = *(int*)(self + 0x1414);
    char* p = self + idx * 0x58;
    short s = *(short*)(p + 0x202);
    void* arg = *(void**)(self + (s << 2) + 0x1348);
    fn_8004EFA8(g_GameGlobal, arg);
    *(bool*)(self + 0x1422) = true;
}
}
}

// TODO: clean up, give variables real names
namespace jj_47DD8 {
extern "C" void fn_40_47DD8(void) {}
}

// TODO: clean up, give variables real names
namespace jj_47DDC {
extern "C" void fn_40_47DDC(void) {}
}

// TODO: clean up, give variables real names
namespace jj_47DE0 {
extern "C" u8 isLoaded__13muAdvLoadTaskCFv(void* self) {
    return *reinterpret_cast<u8*>(reinterpret_cast<u8*>(self) + 0x1420);
}
}

// TODO: clean up, give variables real names
namespace jj_47DE8 {
extern "C" s32 checkLoadFinish__13muVCTrialTaskCFv(void) {
    return 0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_47DF0 {
extern "C" s32 fn_40_47DF0(void) {
    return 0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_47DF8 {
extern "C" {
void fn_40_43A04(void* self, int arg);
void __dl__FPv(void* p);

void* fn_40_47DF8(void* self, int flag) {
    if (self != 0) {
        fn_40_43A04(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
}

bool utility::StandardTask::preLoad() { return true; }
bool utility::StandardTask::checkLoadFinish() const { return true; }

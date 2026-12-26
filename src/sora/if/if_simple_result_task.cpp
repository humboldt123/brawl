#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <gf/gf_task.h>
#include <gf/gf_3d_scene.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <mt/mt_prng.h>
#include <snd/snd_system.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <gf/gf_file_io_handle.h>
#include <ut/ut_list.h>
#include <mu/mu_msg.h>
#include <gm/gm_global.h>
#include <if/if_simple_result_task.h>
#include <types.h>
#include <gm/gm_result_info.h>
#include <stdio.h>
#include <string.h>

// The animation descriptors point at writable node names. The coin task changes the
// suffix of the last one. The model and message strings between them share this data pool.
char lbl_8045AF88[] = "ItrSimpleClear0001_TopN__0";
MuAnimNameData lbl_8045AFA4 = {0, 99, 0, lbl_8045AF88, 17};
char lbl_8045AFB8[] = "ItrSimpleClear0002_TopN__0";
char lbl_8045AFD4[] = "ItrSimpleClear0002_TopN__1";
static MuAnimNameData lbl_8045AFF0[] = {
    {0, 99, 0, lbl_8045AFB8, 17}, {0, 60, 1, lbl_8045AFD4, 17}
};
char lbl_8045B018[] = "ItrSimpleClear0010_TopN__0";
char lbl_8045B034[] = "ItrSimpleClear0010_TopN__1";
static MuAnimNameData lbl_8045B050[] = {
    {0, 99, 0, lbl_8045B018, 17}, {0, 60, 1, lbl_8045B034, 17}
};
char lbl_8045B078[] = "ItrSimpleClear0012_TopN__0";
char lbl_8045B094[] = "ItrSimpleClear0012_TopN__1";
static MuAnimNameData lbl_8045B0B0[] = {
    {0, 99, 0, lbl_8045B078, 1}, {0, 60, 1, lbl_8045B094, 1}, {0, 0, 0, lbl_8045B078, 3}
};
char lbl_8045B0EC[] = "ifSimpleResultTask";
char lbl_8045B100[] =
    "/menu/defaultcamera/CharacterSelect\0"
    "/menu/intro/clear/clear.brres\0\0\0"
    "/menu/msg/simple_result.msbin\0\0\0"
    "ItrSimpleClear0012_TopN__0\0\0"
    "ItrSimpleClear0000_TopN\0"
    "ItrSimpleClear0030_TopN\0"
    "ItrSimpleClear0001_TopN\0"
    "ItrSimpleClear0003_TopN\0"
    "ItrSimpleClear0011_TopN\0"
    "ItrSimpleClear0003_TopN__%d\0"
    "ItrSimpleClear0011_TopN__%d\0"
    "ItrSimpleClear0002_TopN\0"
    "ItrSimpleClear0010_TopN\0"
    "ItrSimpleClear0002_TopN__%d\0"
    "ItrSimpleClear0010_TopN__%d\0"
    "ItrSimpleClear0004_TopN\0"
    "ItrSimpleClear0012_TopN\0"
    "ItrSimpleClear0020_TopN\0"
    "ItrSimpleClear0021_TopN\0"
    "ItrSimpleClear0015_TopN\0"
    "ItrSimpleClear0013_TopN\0"
    "screenMat\0\0\0"
    "STAGE %d\0\0\0\0"
    "BONUS STAGE";
char lbl_8045B34C[] = "ItrSimpleClear0020_TopN__0";
static MuAnimNameData lbl_8045B368 = {0, 45, 0, lbl_8045B34C, 19};
extern char lbl_8059E2F0[6];

ifSimpleResCoinTask::ifSimpleResCoinTask(MuObject** objects, u32 count)
    : gfTask("ifSimpleResultCoinTask", Category_Info, 14, 6, true) {
    unk40 = 0;
    unkD50 = 0;
    unk48 = count;
    unk44 = count;
    unk4C = objects;
    for (u32 i = 0; i < 64; ++i) {
        unk50[i].unk0 = 0;
    }
    unk4C[7]->getPos(&unkD54, lbl_8059E2F0);

    u32 thresholds[] = {6, 17, 33, 55, 80};
    u32 value = g_GameGlobal->m_resultInfo->m_playersResultInfo[0].m_unk238 / 10;
    u32 index = 0;
    for (; index < 5; ++index) {
        if (value < thresholds[index]) {
            break;
        }
    }
    sprintf((char*)lbl_8045B368.m_name, "ItrSimpleClear0020_TopN__%d", index);
}

ifSimpleResCoinTask::~ifSimpleResCoinTask() {}

// TODO: clean up, give variables real names
namespace jj_800EE5EC {
extern "C" int fn_800EE5EC(int* p) {
    return p[16] == 2;
}
}

// TODO: clean up, give variables real names
namespace jj_800ED910 {
typedef unsigned char u8;

struct gfFileIOHandle {
    void release();
    ~gfFileIOHandle();
};

struct Obj {
    u8 pad0[8];
    void* node;
    void* vtable;
    gfFileIOHandle handle;
};

extern "C" void fn_800FABEC(void*);
extern "C" void removeExist__6utListFP10utListNode(void*, void*);
extern "C" void __dl__FPv(void*);
extern "C" u8 lbl_8045B4B8[];
extern "C" u8 lbl_8049E550[];

// TODO: clean up, give variables real names
extern "C" Obj* fn_800ED910(Obj* self, int deleting) {
    if (self != 0) {
        self->vtable = lbl_8045B4B8;
        fn_800FABEC(self);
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
namespace jj_800ED9D0 {

struct Sub {
    utListNode links;
    void* node;
    void* vtable;
    gfFileIOHandle handle;
};
struct Sub2 {
    utListNode links;
    void* node;
};
struct Obj {
    unsigned int field0;
    Sub2 sub2;
    void* vtable;
    Sub sub;
    unsigned char pad28[4];
    unsigned char byte2c;
    void* vtable2;
};
extern "C" {
void fn_800FABEC(void*);
void __dl__FPv(void*);
extern "C" char lbl_8045C4BC[];
extern "C" char lbl_8045B4B8[];
extern "C" utList lbl_8049E550;
}
// TODO: clean up, give variables real names
extern "C" void* fn_800ED9D0(Obj* object, int deleting) {
    if (object) {
        object->vtable2 = lbl_8045C4BC;
        object->vtable = lbl_8045C4BC + 8;
        fn_800FABEC(&object->sub);
        int zero = 0;
        object->field0 = zero;
        object->byte2c = zero;
        if (&object->sub != 0) {
            object->sub.vtable = lbl_8045B4B8;
            fn_800FABEC(&object->sub);
            object->sub.handle.release();
            object->sub.handle.~gfFileIOHandle();
            if (&object->sub != 0) {
                if (&object->sub != 0) {
                    lbl_8049E550.removeExist(&object->sub.links);
                    object->sub.node = (void*)zero;
                    if (&object->sub != 0) {
                        if (object->sub.node != 0) {
                            ((utList*)0)->removeExist(&object->sub.links);
                            object->sub.node = (void*)zero;
                        }
                    }
                }
            }
        }
        if (&object->sub2 != 0) {
            if (&object->sub2 != 0) {
                lbl_8049E550.removeExist(&object->sub2.links);
                int zero2 = 0;
                object->sub2.node = (void*)zero2;
                if (&object->sub2 != 0) {
                    if (object->sub2.node != 0) {
                        ((utList*)0)->removeExist(&object->sub2.links);
                        object->sub2.node = (void*)zero2;
                    }
                }
            }
        }
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}

namespace jj_800EE600 {
extern "C" char lbl_8059E2F8[3];
extern "C" char lbl_8059E2FC[7];
extern "C" char* lbl_8045B674[19];
struct Context {
    char pad0[0x194];
    MuMsg* msg0;
    MuMsg* msg1;
    char pad1[0x78];
    gfFileIOHandle handle;
    char pad2[0x14];
    unsigned int value0;
    unsigned int value1;
    unsigned int value2;
    unsigned int value3;
    char pad3[0x14];
    unsigned char flag;
};
// TODO: clean up, give variables real names
extern "C" void fn_800EE600(Context* self, int arg1, int arg2) {
    unsigned char* result = (unsigned char*)g_GameGlobal->m_resultInfo;
    self->msg1->printf(0, lbl_8059E2F8, self->value1);
    if (*result == 4) {
        self->msg1->printIndex(1, 8, self->handle.getBuffer());
    } else if (arg1) {
        self->msg1->printf(1, lbl_8059E2F8, self->value2);
    } else {
        self->msg1->printf(1, lbl_8059E2FC, self->value2 / 100, lbl_8045B674[16], 100);
    }
    if (self->flag) {
        self->msg1->printIndex(2, 8, self->handle.getBuffer());
    } else if (arg2) {
        self->msg1->printf(2, lbl_8059E2F8, self->value3);
    } else {
        self->msg1->printf(2, lbl_8059E2FC, self->value3 / 100, lbl_8045B674[16], 100);
    }
    self->msg0->printf(0, lbl_8059E2F8, self->value0);
}
}

// TODO: clean up, give variables real names
namespace jj_800EE260 {

extern "C" {
void fn_80075F1C(void*, unsigned int, int);
void fn_8000D7B8(void*);
void fn_800B8A0C(void*, int);
void fn_800FABEC(void*, void*);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
extern "C" void* g_sndSystem;
extern "C" char* g_gfSceneRoot;
extern "C" char lbl_8045B3B0[];
extern "C" char lbl_8045B4B8[];
extern "C" char lbl_8045C4BC[];
extern "C" utList lbl_8049E550;
}
class gfPad5CProbe { public: char pad[0x5C]; };
class gfVCallProbe : public gfPad5CProbe {
public:
    virtual void f(int);
};

inline void clearSceneGroup() {
        nw4r::g3d::ScnGroup* group = *(nw4r::g3d::ScnGroup**)(g_gfSceneRoot + 0x450);
        while (group->sceneItemsCount != 0) {
            if (group->sceneItemsCount != 0) {
                group->Remove((u32)(group->sceneItemsCount - 1));
            }
        }
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_800EE260(void* self, int arg1) {
    char* s = (char*)self;
    if (self != 0) {
        unsigned int i;
        char* p;
        *(void**)(s + 0x3C) = lbl_8045B3B0;
        unsigned int sound = *(unsigned int*)(s + 0x278);
        if (sound != 0xFFFFFFFF) {
            fn_80075F1C(g_sndSystem, sound, 0);
        }
        clearSceneGroup();
        p = s;
        i = 0;
        do {
            nw4r::g3d::G3dObj* o = *(nw4r::g3d::G3dObj**)(p + 0x188);
            if (o != 0) {
                o->Destroy();
                *(void**)(p + 0x188) = 0;
            }
            i++;
            p += 4;
        } while (i < 2);
        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x5C);
            if (o != 0) {
                if (o != 0) {
                    ((gfVCallProbe*)o)->f(1);
                }
                *(void**)(p + 0x5C) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x4B);
        fn_8000D7B8(g_gfSceneRoot);
        fn_800B8A0C(*(void**)(s + 0x198), 1);
        fn_800B8A0C(*(void**)(s + 0x194), 1);
        (*(gfTask**)(s + 0x190))->exit();
        *(void**)(s + 0x190) = 0;
        if (*(gfTask**)(s + 0x21C) != 0) {
            (*(gfTask**)(s + 0x21C))->exit();
            *(void**)(s + 0x21C) = 0;
        }
        if (*(void**)(s + 0x254) != 0) {
            gfHeapManager::free(*(void**)(s + 0x254));
        }

        if ((void*)(s + 0x204) != 0) {
            *(void**)(s + 0x210) = lbl_8045B4B8;
            fn_800FABEC(s + 0x204, lbl_8045B4B8);
            ((gfFileIOHandle*)(s + 0x214))->release();
            __dt__14gfFileIOHandleFv(s + 0x214, -1);

            if ((void*)(s + 0x204) != 0) {
                if ((void*)(s + 0x204) != 0) {
                    lbl_8049E550.removeExist((utListNode*)(s + 0x204));
                    *(void**)(s + 0x20C) = 0;
                    if ((void*)(s + 0x204) != 0) {
                        if (*(void**)(s + 0x20C) != 0) {
                            ((utList*)0)->removeExist((utListNode*)(s + 0x204));
                            *(void**)(s + 0x20C) = 0;
                        }
                    }
                }
            }

        }

        if ((void*)(s + 0x1D0) != 0) {
            *(void**)(s + 0x200) = lbl_8045C4BC;
            *(char**)(s + 0x1E0) = lbl_8045C4BC + 8;
            fn_800FABEC(s + 0x1E4, lbl_8045C4BC);
            *(int*)(s + 0x1D0) = 0;
            *(signed char*)(s + 0x1FC) = 0;

        if ((void*)(s + 0x1E4) != 0) {
            *(void**)(s + 0x1F0) = lbl_8045B4B8;
            fn_800FABEC(s + 0x1E4, lbl_8045B4B8);
            ((gfFileIOHandle*)(s + 0x1F4))->release();
            __dt__14gfFileIOHandleFv(s + 0x1F4, -1);

            if ((void*)(s + 0x1E4) != 0) {
                if ((void*)(s + 0x1E4) != 0) {
                    lbl_8049E550.removeExist((utListNode*)(s + 0x1E4));
                    *(void**)(s + 0x1EC) = 0;
                    if ((void*)(s + 0x1E4) != 0) {
                        if (*(void**)(s + 0x1EC) != 0) {
                            ((utList*)0)->removeExist((utListNode*)(s + 0x1E4));
                            *(void**)(s + 0x1EC) = 0;
                        }
                    }
                }
            }

        }

            if ((void*)(s + 0x1D4) != 0) {
                if ((void*)(s + 0x1D4) != 0) {
                    lbl_8049E550.removeExist((utListNode*)(s + 0x1D4));
                    *(void**)(s + 0x1DC) = 0;
                    if ((void*)(s + 0x1D4) != 0) {
                        if (*(void**)(s + 0x1DC) != 0) {
                            ((utList*)0)->removeExist((utListNode*)(s + 0x1D4));
                            *(void**)(s + 0x1DC) = 0;
                        }
                    }
                }
            }

        }

        if ((void*)(s + 0x19C) != 0) {
            *(void**)(s + 0x1CC) = lbl_8045C4BC;
            *(char**)(s + 0x1AC) = lbl_8045C4BC + 8;
            fn_800FABEC(s + 0x1B0, lbl_8045C4BC);
            *(int*)(s + 0x19C) = 0;
            *(signed char*)(s + 0x1C8) = 0;

        if ((void*)(s + 0x1B0) != 0) {
            *(void**)(s + 0x1BC) = lbl_8045B4B8;
            fn_800FABEC(s + 0x1B0, lbl_8045B4B8);
            ((gfFileIOHandle*)(s + 0x1C0))->release();
            __dt__14gfFileIOHandleFv(s + 0x1C0, -1);

            if ((void*)(s + 0x1B0) != 0) {
                if ((void*)(s + 0x1B0) != 0) {
                    lbl_8049E550.removeExist((utListNode*)(s + 0x1B0));
                    *(void**)(s + 0x1B8) = 0;
                    if ((void*)(s + 0x1B0) != 0) {
                        if (*(void**)(s + 0x1B8) != 0) {
                            ((utList*)0)->removeExist((utListNode*)(s + 0x1B0));
                            *(void**)(s + 0x1B8) = 0;
                        }
                    }
                }
            }

        }

            if ((void*)(s + 0x1A0) != 0) {
                if ((void*)(s + 0x1A0) != 0) {
                    lbl_8049E550.removeExist((utListNode*)(s + 0x1A0));
                    *(void**)(s + 0x1A8) = 0;
                    if ((void*)(s + 0x1A0) != 0) {
                        if (*(void**)(s + 0x1A8) != 0) {
                            ((utList*)0)->removeExist((utListNode*)(s + 0x1A0));
                            *(void**)(s + 0x1A8) = 0;
                        }
                    }
                }
            }

        }

        __dt__6gfTaskFv(s, 0);
        if (arg1 > 0) {
            operator delete(s);
        }
    }
    return self;
}
}

// HYPOTHESIS: the score fields and flags are shared by the running and final bonus displays.
class ifSimpleResultTask : public gfTask {
public:
    u8 unk40[0x1C];
    MuObject* unk5C[75];
    nw4r::g3d::G3dObj* unk188[2];
    gfTask* unk190;
    MuMsg* unk194;
    MuMsg* unk198;
    u8 unk19C[0x78];
    gfFileIOHandle unk214;
    u32 unk218;
    ifSimpleResCoinTask* unk21C;
    u8 unk220[0x10];
    u32 unk230;
    u32 unk234;
    u32 unk238;
    u32 unk23C;
    u32 unk240;
    bool unk244;
    int unk248;
    int unk24C;
    bool unk250;
    u8 unk251[0x27];
    u32 unk278;

    // HYPOTHESIS: resolveTargetBonus in the map, between initMdlData and resolveAllBonus.
    void fn_800EEFD4(int count);
    void resolveAllBonus();
};

extern int lbl_80408B20[][2];
extern char lbl_8059E338[3];
extern char lbl_8059E2F8[3];

void ifSimpleResultTask::fn_800EEFD4(int count) {
    u32 difficulty = g_GameGlobal->m_resultInfo->m_unk1374;
    u32 length;
    u32 offset;
    u32 extraOffset;
    int points = lbl_80408B20[difficulty][0];
    int bonus = lbl_80408B20[difficulty][1];
    struct {
        char data[128];
        u32 size;
    } line, extra, number;
    line.size = 0;
    u32 size;
    char* text;
    Message::getPrintIndexData(unk214.getBuffer(), 14, &text, &size);
    number.data[0] = 0;
    sprintf(number.data + strlen(number.data), lbl_8059E338, points);
    length = strlen(number.data);
    offset = line.size;
    memcpy(line.data + offset, number.data, length);
    line.size = offset + length;
    length = size;
    offset = line.size;
    memcpy(line.data + offset, text, length);
    line.size = offset + length;
    unk198->printData(3, line.data, line.size);

    unk230 = unk234 + unk238;
    if (unk24C > 0) {
        unk230 += count * points;
        if (count == 10 && unk24C == 10) {
            unk230 += bonus;
            extra.size = 0;
            u32 bonusSize;
            char* bonusText;
            Message::getPrintIndexData(unk214.getBuffer(), difficulty + 9, &bonusText, &bonusSize);
            extraOffset = extra.size;
            u32 extraLength = bonusSize;
            memcpy(extra.data + extraOffset, bonusText, extraLength);
            extra.size = extraOffset + extraLength;
            unk198->printData(4, extra.data, extra.size);
            unk198->printf(6, lbl_8059E2F8, bonus);
        }
    }
}

extern int lbl_80408B48[5];

void ifSimpleResultTask::resolveAllBonus() {
    unk230 = unk234 + unk238;
    MuObject* object = unk5C[6];
    if (unk250 || unk244) {
        object->setAnimName(&lbl_8045B0B0[1], true);
    }
    object->setFrameNode(object->getNodeAnimLength());
    unk5C[3]->setAnimName(&lbl_8045AFF0[1], true);
    unk5C[5]->setAnimName(&lbl_8045B050[1], true);
    if (unk250 && unk24C > 0) {
        if (unk24C == 10 && unk248 != unk24C - 1) {
            g_sndSystem->playSE(static_cast<SndID>(0x27), -1, 0, 0, -1);
        }
        unk248 = unk24C - 1;
        MuObject* counter = unk5C[8];
        counter->changeAnimN(unk248, 3, false, false);
        counter->setFrameFlg(counter->getNodeAnimLength(), 3);
        fn_800EEFD4(unk24C);
    }
    if (unk244) {
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        u32 label = 3;
        u32 value = 5;
        u8 flags = ((u8*)result)[0xE];
        bool perfect = (flags >> 6) & 1;
        bool cleared = (flags >> 4) & 1;
        bool penalty = !((flags >> 5) & 1);
        if (perfect) {
            unk198->printIndex(label++, 0, unk214.getBuffer());
            unk198->printf(value++, lbl_8059E2F8, 300000);
            unk230 += 300000;
        } else if (cleared) {
            unk198->printIndex(label++, 1, unk214.getBuffer());
            unk198->printf(value++, lbl_8059E2F8, 10000);
            unk230 += 10000;
        } else if (penalty) {
            unk198->printIndex(label++, 2, unk214.getBuffer());
            unk198->printf(value++, lbl_8059E2F8, -20000);
            unk230 -= 20000;
        }
        const u32& difficulty = u32(result->m_unk1374);
        u32 indices[] = {3, 4, 5, 6, 7};
        void* buffer = unk214.getBuffer();
        u32 message = indices[difficulty];
        unk198->printIndex(label, message, buffer);
        int bonus = lbl_80408B48[difficulty];
        unk198->printf(value, lbl_8059E2F8, bonus);
        unk230 += bonus;
    }
}

// BYTES: the original small-data constants for rotation, emission timing and gravity.
extern const float lbl_805A2564;
extern const float lbl_805A2570;
extern const float lbl_805A2574;
extern const float lbl_805A2578;
extern const float lbl_805A2580;

void ifSimpleResCoinTask::processAnim() {
    if (unk40 == (u32)(1.5f * unk44)) {
        unk4C[7]->setAnimName(&lbl_8045B368, false);
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk4C[7]->m_scnMdl);
    }
    if (unk40 == unkD50) {
        for (u32 i = 0; i < 64; ++i) {
            if (!unk50[i].unk0) {
                unk50[i].unk0 = true;
                unk50[i].unk10 = unkD54;
                unk50[i].unk10.m_x += 12.0f * randaf();
                unk50[i].unk10.m_y += 4.0f + 8.0f * randaf();
                unk50[i].unk4.set(lbl_805A2564 * randaf(), lbl_805A2564 * randaf(), 0.0f);
                unk50[i].unk1C = false;
                unk50[i].unk20 = -15.0f + 5.0f * randaf();
                unk50[i].unk30 = 0;
                g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk4C[i + 11]->m_scnMdl);
                --unk48;
                break;
            }
        }
        if (unk48 != 0) {
            unkD50 += (u32)(lbl_805A2570 * unk44) / unk48;
        }
    }

    for (u32 i = 0; i < 64; ++i) {
        struct unk50& coin = unk50[i];
        if (!coin.unk0) {
            continue;
        }
        Vec3f pos;
        if (!coin.unk1C) {
            u16 frame = coin.unk30;
            float fall = lbl_805A2574 * (frame * frame);
            fall = fall * lbl_805A2578;
            pos = coin.unk10;
            pos.m_y += fall;
            if (pos.m_y <= coin.unk20) {
                coin.unk1C = true;
                coin.unk28 = lbl_805A2574 * -coin.unk30 / 1.5f + 0.6f * randaf();
                float lateral = randaf();
                coin.unk24 = lateral * lbl_805A2580;
                coin.unk10 = pos;
                Vec3fScale(&coin.unk4, &coin.unk4, 2.0f);
                coin.unk30 = 0;
            }
        } else {
            u16 frame = coin.unk30;
            float velocity = coin.unk28 * frame;
            float fall = -0.12f * (frame * frame);
            fall = fall * lbl_805A2578;
            fall = velocity + fall;
            pos = coin.unk10;
            pos.m_y += fall;
            pos.m_x += coin.unk24 * coin.unk30;
            if (pos.m_y <= -23.0f) {
                coin.unk0 = false;
                g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4->Remove(unk4C[i + 11]->m_scnMdl);
            }
        }
        unk4C[i + 11]->setTrans(&pos);
        Vec3f rotation;
        rotation = unk4C[i + 11]->unk48;
        Vec3fAdd(&rotation, &rotation, &coin.unk4);
        unk4C[i + 11]->setObjRotate(&rotation);
        ++coin.unk30;
    }
    ++unk40;
}

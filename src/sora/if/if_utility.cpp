#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_task.h>
#include <ef/ef_screen.h>
#include <gm/gm_global.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_pad_status.h>
#include <ut/ut_list.h>
#include <GX.h>
#include <gf/gf_application.h>
#include <if/if_utility.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <types.h>

utLoaderList lbl_8049E550 __attribute__((aligned(8)));

bool utility::Loader::isLoadFinish() {
    utListNode* node = lbl_8049E550.m_list.getHead();
    utListNode* end = 0;
    for (; node != end; node = node->m_next) {
        if (!static_cast<Loader*>(node)->loading()) return false;
    }
    return true;
}

bool utility::AutoResFile::loading() {
    if (!m_file.m_handle.isReady()) return false;
    if (!m_isInit && m_file.m_handle.getReturnStatus() == 0) {
        static_cast<nw4r::g3d::ResFile&>(*this) = nw4r::g3d::ResFile(m_file.m_handle.getBuffer());
        nw4r::g3d::ResFile::Init(this);
        m_isInit = true;
    }
    return true;
}




void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* object, u32 flag);
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* object, u32 timing);

utility::DepthScaler::DepthScaler(MuObject& object, float first, float second)
    : unk4(first), unk8(second) {
    nw4r::g3d::ScnObj* model = object.m_sceneModel;
    model->m_callback = this;
    ScnObj_EnableCallbackExecOp(model, 1);
    ScnObj_EnableCallbackExecOp(model, 4);
    ScnObj_EnableCallbackTiming(model, 0x10);
    ScnObj_EnableCallbackTiming(model, 0x20);
}

void utility::DepthScaler::setZScaleOffset(nw4r::g3d::ScnObj::Timing timing) const {
    switch (timing) {
    case nw4r::g3d::ScnObj::CALLBACK_TIMING_A:
        GXSetZScaleOffset(unk4, 1.0f - unk4);
        GXSetZMode(true, GX_LEQUAL, true);
        break;
    case nw4r::g3d::ScnObj::CALLBACK_TIMING_C:
        GXSetZScaleOffset(1.0f, 0.0f);
        GXSetZMode(false, GX_LEQUAL, false);
        break;
    case 3:
        break;
    }
}

void utility::DepthScaler::ExecCallback_DRAW_OPA(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj*, u32, void*) {
    setZScaleOffset(timing);
}

void utility::DepthScaler::ExecCallback_DRAW_XLU(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj*, u32, void*) {
    setZScaleOffset(timing);
}


utility::DepthClearer::DepthClearer(gfSceneRoot::LayerType layer) : unk0(layer) {
    g_gfSceneRoot->setClearDepthBufferState(layer, true);
}

utility::DepthClearer::~DepthClearer() {
    g_gfSceneRoot->setClearDepthBufferState(unk0, false);
}

float utility::adjustStick(int stick, float low, float high) {
    float value = 0.0078125f * stick;
    float magnitude = __fabsf(value);
    float speed = high;
    if (magnitude < 0.1f) {
        speed = 0.0f;
    } else if (magnitude > 0.7f) {
        if (value < 0.0f) {
            speed = -speed;
        }
    } else {
        float ramp = (magnitude - 0.1f) / 0.6f;
        float weighted = ramp * 0.25f;
        float sign = 1.0f;
        float blend = weighted / (weighted + (1.0f - ramp));
        float result = low * (1.0f - blend) + speed * blend;
        if (value < 0.0f) {
            sign = -1.0f;
        }
        speed = result * sign;
    }
    return speed;
}

inline utility::FadeOutTask::FadeOutTask()
    : gfTask("FadeOutTask", Category_Menu, 0x10, 0xD, true), unk40(0x20), m_fillHandle(0xFF) {
    unk2C_b1 = false;
    GXColor black = { 0, 0, 0, 255 };
    u32 handle = g_efScreen->requestFill(30.0f, 8, 0, &black);
    m_fillHandle = handle >> 24;
}

utility::FadeOutTask* utility::FadeOutTask::create(Heaps::HeapType heap) {
    return new (heap) FadeOutTask;
}

void utility::FadeOutTask::processDefault() {
    --unk40;
}

void utility::AutoFile::clear() {
    if (m_isRequested) {
        if (m_handle.isReady()) {
            gfHeapManager::free(m_handle.getBuffer());
        } else {
            m_handle.cancelRequest();
        }
        m_handle.release();
        m_isRequested = false;
    }
}

void utility::AutoFile::request(const char* path, Heaps::HeapType heap, int unk) {
    clear();
    m_isRequested = true;
    m_handle.readRequest(path, heap, unk, 0);
}

utility::StandardTask::StandardTask(const char* name, Heaps::HeapType resHeap)
    : gfTask(name, Category_Menu, 0xF, 8, true), m_unk40(0), m_unk42_7(true), m_unk42_6(false), m_unk42_5(false),
      m_resHeap(resHeap) {
    m_cameraPath.m_str[0] = 0;
    strcat(m_cameraPath.m_str, "/menu/defaultcamera/CharacterSelect");
}

utility::StandardMenu::StandardMenu(const char* name, int pads, Heaps::HeapType resHeap) : StandardTask(name, resHeap) {
    fn_800B96E8(&m_controller, pads);
}

utility::StandardTask::~StandardTask() {
    if (m_unk42_5) {
        g_gfApplication->unkD0.startKeepScreen();
    }
    g_gfSceneRoot->removeInfoCamResAnm();
}

utility::DepthScaler::~DepthScaler() { }

// TODO: clean up, give variables real names
extern "C" s32 fn_800FB3A4(void) {
    return 0x1;
}

// TODO: clean up, give variables real names
extern "C" s32 fn_800FB3AC(void) {
    return 0x1;
}

// TODO: clean up, give variables real names
namespace jj_800FB828 {
extern "C" unsigned int fn_800FB828(const unsigned int *object)
{
    return object[0x10] >> 31;
}
}

namespace jj_800FB554 {
extern "C" void fn_800B9984(void*);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800FB554(unsigned char* self)
{
    fn_800B9984(self + 0x100);
    *(int*)(self + 0x1a8) = utility::getMenuKey(reinterpret_cast<muMenuController*>(self + 0x100));
    reinterpret_cast<utility::StandardTask*>(self)->utility::StandardTask::processDefault();
}
}

namespace jj_800FB3B4 {
extern "C" {
void* GetResAnmScn__Q34nw4r3g3d7ResFileFi(void*, int);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(void*, void*);
void setInfoCamResAnm__11gfSceneRootFPQ34nw4r3g3d9ResAnmScn(void*, void*);
extern void* g_gfSceneRoot;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_800FB3B4(void* self) {
    char* p = (char*)self;
    if (*(void**)(p + 0x48)) {
        void* spC;
        void* sp8;
        spC = GetResAnmScn__Q34nw4r3g3d7ResFileFi(p + 0x48, 0);
        sp8 = spC;
        Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&spC, &sp8);
        setInfoCamResAnm__11gfSceneRootFPQ34nw4r3g3d9ResAnmScn(g_gfSceneRoot, &spC);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_800FB834 {
extern "C" void __dt__6gfTaskFv(void*, int);
extern "C" void __dl__FPv(void*);
extern "C" void cancelFill__8efScreenFP14efScreenHandlef(void*, const unsigned char*, float);
extern "C" void* g_efScreen;
extern "C" char lbl_8045C278[];
extern "C" const float lbl_805A26D0;

struct Task {
    char pad[0x3C];
    void* vtable;
    char pad40[4];
    unsigned char effect;
};

// TODO: clean up, give variables real names
extern "C" void* fn_800FB834(Task* self, int flags) {
    unsigned char effect;

    if (self != 0) {
        unsigned char b = self->effect;
        self->vtable = lbl_8045C278;
        float f = lbl_805A26D0;
        effect = b;
        cancelFill__8efScreenFP14efScreenHandlef(g_efScreen, &effect, f);

        if (self != 0) {
            __dt__6gfTaskFv(self, 0);
        }

        if (flags > 0) {
            __dl__FPv(self);
        }
    }

    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_800FB8BC {

extern "C" {

void startKeepScreen__17gfKeepFrameBufferFv(void*);
void removeInfoCamResAnm__11gfSceneRootFv(void*);
int isReady__14gfFileIOHandleCFv(const void*);
void* getBuffer__14gfFileIOHandleCFv(const void*);
void free__13gfHeapManagerFPv(void*);
void cancelRequest__14gfFileIOHandleFv(void*);
void release__14gfFileIOHandleFv(void*);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
void removeExist__6utListFP10utListNode(void*, void*);

extern char lbl_8045C41C[];
extern char lbl_8045C4BC[];
extern char __vt__Q27utility8AutoFile[];
extern char lbl_8049E550[];
extern char* g_gfApplication;
extern char* g_gfSceneRoot;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void* fn_800FB8BC(void* self, int arg1) {
    char* s = (char*)self;

    if (self != 0) {
        if (self != 0) {
            *(void**)(s + 0x3C) = lbl_8045C41C;
            if (((*(unsigned char*)(s + 0x42) >> 5) & 1) != 0) {
                startKeepScreen__17gfKeepFrameBufferFv(g_gfApplication + 0xD0);
            }

            removeInfoCamResAnm__11gfSceneRootFv(g_gfSceneRoot);

            if ((void*)(s + 0x48) != 0) {
                *(void**)(s + 0x78) = lbl_8045C4BC;
                *(char**)(s + 0x58) = lbl_8045C4BC + 8;

                if (*(unsigned char*)(s + 0x70) != 0) {
                    if (isReady__14gfFileIOHandleCFv(s + 0x6C)) {
                        void* buf = getBuffer__14gfFileIOHandleCFv(s + 0x6C);
                        free__13gfHeapManagerFPv(buf);
                    } else {
                        cancelRequest__14gfFileIOHandleFv(s + 0x6C);
                    }
                    release__14gfFileIOHandleFv(s + 0x6C);
                    *(unsigned char*)(s + 0x70) = 0;
                }

                *(int*)(s + 0x48) = 0;
                *(signed char*)(s + 0x74) = 0;

                if ((void*)(s + 0x5C) != 0) {
                    *(void**)(s + 0x68) = __vt__Q27utility8AutoFile;

                    if (*(unsigned char*)(s + 0x70) != 0) {
                        if (isReady__14gfFileIOHandleCFv(s + 0x6C)) {
                            void* buf = getBuffer__14gfFileIOHandleCFv(s + 0x6C);
                            free__13gfHeapManagerFPv(buf);
                        } else {
                            cancelRequest__14gfFileIOHandleFv(s + 0x6C);
                        }
                        release__14gfFileIOHandleFv(s + 0x6C);
                        *(unsigned char*)(s + 0x70) = 0;
                    }

                    release__14gfFileIOHandleFv(s + 0x6C);
                    __dt__14gfFileIOHandleFv(s + 0x6C, -1);

                    if ((void*)(s + 0x5C) != 0) {
                        if ((void*)(s + 0x5C) != 0) {
                            removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x5C);
                            *(void**)(s + 0x64) = 0;

                            if ((void*)(s + 0x5C) != 0) {
                                if (*(void**)(s + 0x64) != 0) {
                                    removeExist__6utListFP10utListNode(0, s + 0x5C);
                                    *(void**)(s + 0x64) = 0;
                                }
                            }
                        }
                    }
                }

                if ((void*)(s + 0x4C) != 0) {
                    if ((void*)(s + 0x4C) != 0) {
                        removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x4C);
                        *(void**)(s + 0x54) = 0;

                        if ((void*)(s + 0x4C) != 0) {
                            if (*(void**)(s + 0x54) != 0) {
                                removeExist__6utListFP10utListNode(0, s + 0x4C);
                                *(void**)(s + 0x54) = 0;
                            }
                        }
                    }
                }
            }

            __dt__6gfTaskFv(s, 0);
        }

        if (arg1 > 0) {
            __dl__FPv(s);
        }
    }

    return self;
}

}
}



// HYPOTHESIS: one menu key: the three combinations (GameCube pad, Wii Remote, Nunchuk) that press it, and whether the
// key looks at the repeating press instead of the plain press. A combination is the set of buttons that must be
// held outside of the mask and the mask of the buttons that may press it.
struct MenuKeyCombo {
    u32 m_buttons;
    u32 m_mask;
};

struct MenuKeyEntry {
    u8 m_useRepeat;
    MenuKeyCombo m_combo[3];
};

static MenuKeyEntry sMenuKeys[9] = {
    { 0, { { 0x00000000, 0x00101000 }, { 0x00000000, 0x00101000 }, { 0x00000000, 0x00101000 } } },
    { 0, { { 0x00000000, 0x00000100 }, { 0x00000000, 0x00020100 }, { 0x00000000, 0x00200100 } } },
    { 0, { { 0x00000000, 0x00000200 }, { 0x00000000, 0x00010200 }, { 0x00000000, 0x00400200 } } },
    { 1, { { 0x00000000, 0x00000840 }, { 0x00400040, 0x00010200 }, { 0x00000000, 0x00010000 } } },
    { 1, { { 0x00000000, 0x00000420 }, { 0x00400040, 0x00020100 }, { 0x00000000, 0x00020000 } } },
    { 1, { { 0x00000000, 0x00000800 }, { 0x00400040, 0x00010200 }, { 0x00000000, 0x00010000 } } },
    { 1, { { 0x00000000, 0x00000400 }, { 0x00400040, 0x00020100 }, { 0x00000000, 0x00020000 } } },
    { 1, { { 0x00000000, 0x00000040 }, { 0x00000000, 0x00000000 }, { 0x00000000, 0x00000000 } } },
    { 1, { { 0x00000000, 0x00000020 }, { 0x00000000, 0x00000000 }, { 0x00000000, 0x00000000 } } },
};

u32 utility::getMenuKey(muMenuController* controller) {
    u32 keys = 0;
    u8 pads = controller->unk4;
    for (int pad = 0; pad < 8; pad++) {
        if (pads & (1 << pad)) {
            gfPadStatus status;
            g_gfPadSystem->getSysPadStatus(pad, &status);
            u32 bit = 1;
            const MenuKeyEntry* entry = sMenuKeys;
            for (int i = 0; i < 9; i++) {
                const MenuKeyCombo* combo;
                switch (status.m_controllerType) {
                case gfPadType::NUNCHUK:
                    combo = &entry->m_combo[2];
                    break;
                case gfPadType::WIIMOTE:
                    combo = &entry->m_combo[1];
                    break;
                default:
                    combo = &entry->m_combo[0];
                    break;
                }
                u32 pressed = status.m_buttonsPressedThisFrame.bits;
                if (entry->m_useRepeat) {
                    pressed = status.m_buttonsPressedThisFrame2.bits;
                }
                u32 outside = ~combo->m_mask;
                if (combo->m_buttons == (status.m_buttonsCurrentFrame2.bits & outside) && pressed != 0 &&
                    (pressed & outside) == 0) {
                    keys |= bit;
                }
                bit <<= 1;
                entry++;
            }
        }
    }
    if (controller->m_subRepeat & 0x5) {
        keys |= 0x80;
    } else if (controller->m_subRepeat & 0xA) {
        keys |= 0x100;
    }
    return keys;
}

// The state is the upper half of the word at 0x40: 0x147 loads the resources, 0x14f waits for them and builds the
// menu, 0x166 runs it.
void utility::StandardTask::processDefault() {
    switch (m_unk40) {
    case 0:
        m_unk40 = 0x147;
    case 0x147:
        if (!preLoad()) {
            return;
        }
        if (m_resHeap != Heaps::Invalid && m_cameraRes.ptr() == NULL) {
            Path path = m_cameraPath;
            u8 isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
            const char* suffix = ".brres";
            if (isWidescreen) {
                suffix = "Wide.brres";
            }
            strcat(path.m_str, suffix);
            m_cameraRes.request(path.m_str, m_resHeap, 0);
        } else {
            m_cameraRes.unlink();
        }
        loadResource();
        m_unk40 = 0x14F;
        break;
    case 0x14F:
        if (!Loader::isLoadFinish()) {
            return;
        }
        if (!checkLoadFinish()) {
            return;
        }
        setupScene();
        createModel();
        m_unk42_6 = true;
        update();
        if (m_unk42_5) {
            g_gfApplication->unkD0.endKeepScreen();
        }
        m_unk40 = 0x166;
        break;
    case 0x166:
        update();
        break;
    }
    if (m_unk42_7) {
        g_gfSceneRoot->layerUpdateFrame(8);
    }
}

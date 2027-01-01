#define SC_MELEE_FULL
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_task.h>
#include <gf/gf_3d_scene.h>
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

template <class T>
utLoaderList utility::AutoList<T>::s_list __attribute__((aligned(8)));

float utility::adjustStick(int stick, float low, float high) {
    float result, weighted, sign, ramp, blend;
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
        ramp = (magnitude - 0.1f) / (0.7f - 0.1f);
        weighted = ramp / 4.0f;
        sign = 1.0f;
        blend = weighted / (weighted + (1.0f - ramp));
        result = low * (1.0f - blend) + speed * blend;
        if (value < 0.0f) {
            sign = -1.0f;
        }
        speed = result * sign;
    }
    return speed;
}

bool utility::Loader::isLoadFinish() {
    utListNode* node = AutoList<Loader>::s_list.getHead();
    utListNode* end = 0;
    for (; node != end; node = node->m_next) {
        if (!static_cast<Loader*>(node)->loading()) return false;
    }
    return true;
}

void utility::AutoFile::clear() {
    if (m_isRequested) {
        if (AutoFile::loading()) {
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

// inline in the class declaration; this is the only copy.
inline bool utility::AutoFile::loading() {
    return m_handle.isReady();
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
            u32 outside;
            u32 bit = 1;
            for (int i = 0; i < 9; i++) {
                const MenuKeyEntry* entry = &sMenuKeys[i];
                const MenuKeyCombo* combo;
                switch (status.m_controllerType) {
                case gfPadType::GCC:
                case gfPadType::WII_CLASSIC:
                default:
                    combo = &entry->m_combo[0];
                    break;
                case gfPadType::WIIMOTE:
                    combo = &entry->m_combo[1];
                    break;
                case gfPadType::NUNCHUK:
                    combo = &entry->m_combo[2];
                    break;
                }
                u32 pressed = entry->m_useRepeat ? status.m_buttonsPressedThisFrame2.bits : status.m_buttonsPressedThisFrame.bits;
                outside = ~combo->m_mask;
                if (combo->m_buttons == (status.m_buttonsCurrentFrame2.bits & outside) && pressed != 0 &&
                    (pressed & outside) == 0) {
                    keys |= bit;
                }
                bit <<= 1;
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

utility::StandardTask::~StandardTask() {
    if (m_unk42_5) {
        g_gfApplication->unkD0.startKeepScreen();
    }
    g_gfSceneRoot->removeInfoCamResAnm();
}

// The state is the upper half of the word at 0x40: 0x147 loads the resources, 0x14f waits for them and builds the
// menu, 0x166 runs it.
static inline const char* appendResSuffix(utility::Path& p, u8 wide) { char* dst = p.m_str; strcat(dst, getCameraSuffix(wide)); return p.m_str; }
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
            m_cameraRes.request(appendResSuffix(path, isWidescreen), m_resHeap, 0);
        } else {
            m_cameraRes.unlink();
        }
        loadResource();
        m_unk40 = 0x14F;
        break;
    case 0x14F:
        if (!Loader::isLoadFinish() || !checkLoadFinish()) {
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

// The defaults of the steps of the task that a menu can replace.
bool utility::StandardTask::preLoad() {
    return true;
}

bool utility::StandardTask::checkLoadFinish() const {
    return true;
}

void utility::StandardTask::setupScene() {
    if (m_cameraRes.ptr() != NULL) {
        nw4r::g3d::ResAnmScn camera = m_cameraRes.GetResAnmScn(0);
        camera.Bind();
        g_gfSceneRoot->setInfoCamResAnm(&camera);
    }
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

void utility::StandardMenu::processDefault() {
    fn_800B9984(&m_controller);
    m_input = getMenuKey(&m_controller);
    StandardTask::processDefault();
}

inline utility::FadeOutTask::FadeOutTask()
    : WipeTask("FadeOutTask", Category_Menu, 0x10, 0xD, true), unk40(0x20) {
    GXColor black = { 0, 0, 0, 255 };
    // MATCH-ONLY: MWCC loads the priority before the layer only from a local of enum type. HYPOTHESIS: an enum with this
    // value exists in the original; its name is unknown.
    enum { Priority_0 } priority = Priority_0;
    m_fillHandle = g_efScreen->requestFill(30.0f, 8, priority, &black);
}

utility::FadeOutTask* utility::FadeOutTask::create(Heaps::HeapType heap) {
    return new (heap) FadeOutTask;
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

void utility::FadeOutTask::processDefault() {
    --unk40;
}

bool utility::FadeOutTask::isFinish() const {
    return unk40 < 0;
}

utility::FadeOutTask::~FadeOutTask() {
    efScreenHandle handle = m_fillHandle;
    g_efScreen->cancelFill(&handle, 1.0f);
}

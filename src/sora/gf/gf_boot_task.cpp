#include <ec/ec_mgr.h>
#include <gf/gf_boot_task.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_quake.h>
#include <gf/gf_application.h>
#include <gf/gf_module.h>
#include <gf/gf_scene.h>
#include <memory.h>
#include <mu/mu_msg_font_mngr.h>
#include <ms/ms_resfont.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <snd/snd_bgm.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: boot sequence phase values, names not recovered.
s32 lbl_8059C4B0 = 0;
s32 lbl_8059C4B4 = 1;
s32 lbl_8059C4B8 = 1;
s32 lbl_8059C4BC = 1;
s32 lbl_8059C4C0 = 2;

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
gfBootTask::PreLoadDataBuffer lbl_804948C0[3] __attribute__((aligned(8)));
// HYPOTHESIS: the loaded effect packs (ef_common.pac, ef_pokemon.pac): file buffer and size.
struct gfBootEffectPack {
    void* m_buffer;
    u32 m_size;
};
gfBootEffectPack lbl_804948D8[2] __attribute__((aligned(8)));
gfBootItemArchive* lbl_8059FFB8;
// HYPOTHESIS: untyped placeholder for the zero-initialized .sbss of this unit, size from the original layout.
// HYPOTHESIS: set once the common resources are loaded; later boots skip the file reads.
bool lbl_8059FFBC __attribute__((aligned(4))) = false;

gfBootItemArchive* globalGetItemArchive() {
    return lbl_8059FFB8;
}

gfBootTask* gfBootTask::create(bool flag) {
    return new (Heaps::System) gfBootTask(flag);
}

gfBootTask::gfBootTask(bool flag)
    : gfTask("gfBootTask", Category_None, 0xE, 1, true), unk40_b7(true), unk4C(0), unk50(0), unk5C(0),
      unk7C(lbl_8059C4B0), unk80(0) {
    unk40_x = 0;
    unk60 = 0;
    unk40_b6 = flag;
    unk42 = 0;
    unk7C = lbl_8059C4B0;
    unk80 = 0;
    lbl_8059FFB8 = new (Heaps::ItemResource) gfBootItemArchive;
}

gfBootTask::~gfBootTask() { }

gfBootTask::PreLoadDataBuffer gfBootTask::getPreLoadDataBuffer(s32 index) {
    return lbl_804948C0[index];
}

extern "C" cmQuake* fn_8009D2DC();
extern void* lbl_805A0058;
extern u32 lbl_805A005C;
extern "C" void fn_8005EA4C(ecMgr* mgr, int resourceId, void* data, u32 size, int unk1, int unk2);
// ecMgr::loadResource and the cmQuake singleton getter are not named in the symbols yet (stand-ins as in ec_mgr.cpp).

// HYPOTHESIS: the state machine of the boot task (map name gfBootTask::processDefault). It reads and unpacks
// system/common2.pac, then hands its parts (quake and rumble data, the preload buffers, the fonts, the camera
// parameters, the bgm tables and the first modules) to the systems that use them.
extern "C" void fn_800244C4(const void* heapInfos);
extern const char lbl_804221E8[];

void gfBootTask::processDefault() {
    int nodeSize = 0;
    switch (unk80) {
    case 0:
        unk7C = lbl_8059C4B4;
        unk80 = 0x83;
    case 0x83:
        fn_800244C4(lbl_804221E8);
        m_handle44.readRequest("/system/common2.pac", Heaps::InfoExtraResource, 0, 0);
    case 0x8A:
        if (!m_handle44.isReady()) {
            unk7C = lbl_8059C4B8;
            unk80 = 0x8A;
            break;
        }
        nodeSize = CXGetUncompressedSize(m_handle44.getBuffer());
        unk84 = gfHeapManager::alloc(Heaps::MenuResource, nodeSize);
        CXUncompressLZ(m_handle44.getBuffer(), unk84);
        DCFlushRange(unk84, nodeSize);
        gfHeapManager::free(m_handle44.getBuffer());
        m_handle44.release();
        unk54 = new (Heaps::MenuResource) gfArchive;
        unk54->m_Heap = gfHeapManager::getHeap(Heaps::MenuResource);
        unk54->setFileImage(unk84, nodeSize, Heaps::MenuResource);
        void* quake = unk54->getData(Data_Type_Misc, 2, &nodeSize, 0xFFFE);
        fn_8009D2DC()->loadResource(quake, nodeSize, Heaps::SystemFW);
        lbl_805A0058 = unk54->getData(Data_Type_Misc, 5, &nodeSize, 0xFFFE);
        lbl_805A005C = nodeSize;
        g_gfPadSystem->createRumbleSystem();
        lbl_805A0058 = NULL;
        lbl_805A005C = 0;
        void* data = unk54->getData(Data_Type_Misc, 6, &nodeSize, 0xFFFE);
        void* copy = gfHeapManager::alloc(Heaps::HeapType(0x2E), nodeSize);
        memcpy(copy, data, nodeSize);
        lbl_804948C0[2].addr = static_cast<u8*>(copy);
        lbl_804948C0[2].size = nodeSize;
        data = unk54->getData(Data_Type_Misc, 7, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::HeapType(0x2E), nodeSize);
        memcpy(copy, data, nodeSize);
        lbl_804948C0[0].addr = static_cast<u8*>(copy);
        lbl_804948C0[0].size = nodeSize;
        data = unk54->getData(Data_Type_Misc, 8, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::HeapType(0x2E), nodeSize);
        memcpy(copy, data, nodeSize);
        lbl_804948C0[1].addr = static_cast<u8*>(copy);
        lbl_804948C0[1].size = nodeSize;
        data = unk54->getData(Data_Type_Misc, 9, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::HeapType(0x30), nodeSize);
        memcpy(copy, data, nodeSize);
        FontData::loadHiraganaFont(copy);
        data = unk54->getData(Data_Type_Misc, 10, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::HeapType(0x30), nodeSize);
        memcpy(copy, data, nodeSize);
        FontData::loadMeleeFont(copy);
        g_MuMsgFontMngr.m_locked = false;
        g_MuMsgFontMngr.loadFont(2, 0xFF, 0);
        g_MuMsgFontMngr.loadFont(8, 0xFF, 0);
        g_MuMsgFontMngr.m_locked = true;
        g_cmAIController->setCameraParam(static_cast<const float*>(unk54->getData(Data_Type_Misc, 1, &nodeSize, 0xFFFE)));
        data = unk54->getData(Data_Type_Misc, 14, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::Sound, nodeSize);
        memcpy(copy, data, nodeSize);
        sndBgmRateSystem* rateSystem = lbl_805A01D8;
        rateSystem->m_rateArchive = copy;
        rateSystem->m_rateArchiveSize = nodeSize;
        data = unk54->getData(Data_Type_Misc, 13, &nodeSize, 0xFFFE);
        copy = gfHeapManager::alloc(Heaps::Sound, nodeSize);
        memcpy(copy, data, nodeSize);
        rateSystem = lbl_805A01D8;
        rateSystem->m_titleArchive = copy;
        rateSystem->m_titleArchiveSize = nodeSize;
        g_gfModuleManager->setTempolaryLoadHeap(Heaps::MenuResource);
        gfModuleHeader* header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 11, &nodeSize, 0xFFFE));
        // BYTES: the callee's mangled name says int*, but the original passes the size itself.
        g_gfModuleManager->loadModuleRequestOnImage("sora_melee.rel", Heaps::OverlayCommon, header, reinterpret_cast<int*>(nodeSize));
        header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 12, &nodeSize, 0xFFFE));
        g_gfModuleManager->loadModuleRequestOnImage("sora_scene.rel", Heaps::OverlayCommon, header, reinterpret_cast<int*>(nodeSize));
        header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 15, &nodeSize, 0xFFFE));
        g_gfModuleManager->loadModuleRequestOnImage("sora_menu_boot.rel", Heaps::OverlayMenu, header, reinterpret_cast<int*>(nodeSize));
        gfSceneManager::getInstance()->setLoadModuleName("sora_menu_boot.rel", "scBoot", true, false);
        if (g_gfApplication->m_e4 >> 24 == 1) {
            header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 16, &nodeSize, 0xFFFE));
            g_gfModuleManager->loadModuleRequestOnImage("sora_menu_title.rel", Heaps::OverlayMenu, header, reinterpret_cast<int*>(nodeSize));
            gfSceneManager::getInstance()->setLoadModuleName("sora_menu_title.rel", "scStrap", false, false);
        } else {
            header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 16, &nodeSize, 0xFFFE));
            g_gfModuleManager->loadModuleRequestOnImage("sora_menu_title.rel", Heaps::OverlayMenu, header, reinterpret_cast<int*>(nodeSize));
            gfSceneManager::getInstance()->setLoadModuleName("sora_menu_title.rel", "scStrap", false, false);
            header = static_cast<gfModuleHeader*>(unk54->getData(Data_Type_Misc, 17, &nodeSize, 0xFFFE));
            g_gfModuleManager->loadModuleRequestOnImage("sora_menu_title_sunset.rel", Heaps::OverlayMenu, header, reinterpret_cast<int*>(nodeSize));
            gfSceneManager::getInstance()->setLoadModuleName("sora_menu_title_sunset.rel", "scTitle", false, false);
        }
        delete unk54;
        gfHeapManager::free(unk84);
        unk84 = NULL;
        unk7C = lbl_8059C4BC;
            unk80 = 0x107;
        break;
    case 0x107:
        exit();
        unk7C = lbl_8059C4C0;
        unk80 = 0x18C;
        break;
    }
}

// HYPOTHESIS: the boot step that loads the common effect packs, the camera quake and the rumble list (map name
// gfBootLoadCommonResource::proc); the state is the top byte of the first word.

void gfBootLoadCommonResource::proc() {
    switch (unk0) {
    case 0:
        if (lbl_8059FFBC) {
            fn_8005EA4C(g_ecMgr, 0, lbl_804948D8[0].m_buffer, lbl_804948D8[0].m_size, 0, 0xFF);
            fn_8005EA4C(g_ecMgr, 0x104, lbl_804948D8[1].m_buffer, lbl_804948D8[1].m_size, 0, 0xFF);
            unk0 = 7;
            return;
        }
    case 1:
        m_handle4.readRequest("/effect/ef_common.pac", Heaps::CommonResource, 0, 0);
        m_handle8.readRequest("/effect/ef_pokemon.pac", Heaps::CommonResource, 0, 0);
        unk0 = 2;
        break;
    case 2: {
        bool bothReady = true;
        if (!m_handle4.isReady()) {
            bothReady = false;
        }
        if (!m_handle8.isReady()) {
            bothReady = false;
        }
        if (m_handle4.isReady()) {
            m_handle4.getReturnStatus();
            u32 size = m_handle4.getSize();
            lbl_804948D8[0].m_buffer = m_handle4.getBuffer();
            lbl_804948D8[0].m_size = size;
        }
        if (m_handle8.isReady()) {
            m_handle8.getReturnStatus();
            u32 size = m_handle8.getSize();
            lbl_804948D8[1].m_buffer = m_handle8.getBuffer();
            lbl_804948D8[1].m_size = size;
        }
        if (!bothReady) {
            return;
        }
        fn_8005EA4C(g_ecMgr, 0, lbl_804948D8[0].m_buffer, lbl_804948D8[0].m_size, 0, 0xFF);
        fn_8005EA4C(g_ecMgr, 0x104, lbl_804948D8[1].m_buffer, lbl_804948D8[1].m_size, 0, 0xFF);
        m_handle4.release();
        m_handle8.release();
        unk0 = 3;
    }
    case 3:
        // HYPOTHESIS: byte 0x11 of the quake is set once its resource is loaded.
        if (*(reinterpret_cast<u8*>(fn_8009D2DC()) + 0x11) == 1) {
            unk0 = 5;
        } else {
            m_handle4.readRequest("/system/cam_quake.brres", Heaps::CommonResource, 0, 0);
            unk0 = 4;
            break;
        }
        goto readQuake;
    case 4:
    readQuake:
        if (m_handle4.isReady()) {
            m_handle4.getReturnStatus();
            u32 size = m_handle4.getSize();
            void* buffer = m_handle4.getBuffer();
            fn_8009D2DC()->loadResource(buffer, size, Heaps::SystemFW);
            m_handle4.release();
            unk0 = 5;
            goto readRumble;
        }
        break;
    case 5:
    readRumble:
        m_handle4.readRequest("/system/rumble_list.pac", Heaps::MenuResource, 0, 0);
        unk0 = 6;
        break;
    case 6:
        if (m_handle4.isReady()) {
            m_handle4.getReturnStatus();
            u32 size = m_handle4.getSize();
            lbl_805A0058 = m_handle4.getBuffer();
            lbl_805A005C = size;
            g_gfPadSystem->createRumbleSystem();
            lbl_805A0058 = NULL;
            lbl_805A005C = 0;
            gfHeapManager::free(m_handle4.getBuffer());
            m_handle4.release();
            unk0 = 7;
        } else {
            break;
        }
    case 7:
        lbl_8059FFBC = true;
        break;
    }
}

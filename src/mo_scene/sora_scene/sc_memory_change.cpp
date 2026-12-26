#include <ec/ec_mgr.h>
#define SC_MEMORY_CHANGE_ADD_SLOT
#include <ft/ft_manager.h>
#undef SC_MEMORY_CHANGE_ADD_SLOT
#include <ft/ft_system.h>
#include <gf/gf_archive.h>
#include <gf/gf_boot_task.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_module.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <it/it_manager.h>
#include <memory.h>
#define SC_MEMORY_CHANGE_MENU_API
#include <mu/menu.h>
#undef SC_MEMORY_CHANGE_MENU_API
#include <mu/mu_resource_loader.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <sc/sc_melee_local.h>
#include <sc/sc_memory_change.h>
#include <st/loader/st_loader_player.h>
#include <snd/snd_system.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <revolution/os.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>

// A word of the sora_scene data the memory change scene starts with.
// TODO: clean up - name it (its owner unit is not decompiled).
extern void* lbl_1_data_128;

// A static pair of the module that its initializer function fills in (the same shape as the one of scCharacterRoll).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scMemoryChangeEntry {
    int m_id;
    int m_shown;
    scMemoryChangeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scMemoryChangeEntry s_entryHidden(0xFF, 0);
static scMemoryChangeEntry s_entryShown(0xFF, 1);

// HYPOTHESIS: the loader and the archive of the menu pack that the scene module keeps (bss words 0x18, 0x1C).
static scResourceLoader* lbl_1_bss_18;
static gfArchive* lbl_1_bss_1C;

// Reads the packs that the menu shares and copies the ones of the NAND cache (HYPOTHESIS: from the name and the calls of
// loadFiles); the first two pairs of words are the state word and the line loadFiles and loadFiles2 go on from.
class stDecentralizationNandLoader {
public:
    void* m_unk0;
    int m_unk4;
    void* m_unk8;
    int m_unkC;
    u8 m_unk10; // loadFiles2 is done
    u8 m_unk11;
    u8 m_unk12; // loadFiles is done
    u8 m_unk13;
    gfArchive* m_unk14;
    gfArchive* m_unk18;
    gfFileIOHandle m_unk1C;
    gfFileIOHandle m_unk20;
    u32 m_unk24;
    u32 m_unk28;
    u32 m_unk2C;
    u8 m_unk30;
    void* m_unk34;

    inline stDecentralizationNandLoader();
    void loadFiles(u32 kind, Heaps::HeapType heap, Heaps::HeapType resHeap);
    void loadFiles2(u32 kind, Heaps::HeapType heap, Heaps::HeapType resHeap);
};
static_assert(sizeof(stDecentralizationNandLoader) == 0x38, "Class is wrong size!");
static stDecentralizationNandLoader* lbl_1_bss_20;

stDecentralizationNandLoader::stDecentralizationNandLoader()
    : m_unk0(lbl_1_data_128), m_unk4(0), m_unk8(lbl_1_data_128), m_unkC(0) {
    lbl_1_bss_20 = this;
    m_unk0 = lbl_1_data_128;
    m_unk4 = 0;
    m_unk10 = 0;
    m_unk11 = 0;
    m_unk12 = 0;
    m_unk13 = 0;
    m_unk24 = 0;
    m_unk28 = 0;
    m_unk2C = 0;
    m_unk30 = 0;
    m_unk34 = NULL;
}

scMemoryChange* scMemoryChange::create() {
    return new (Heaps::GlobalMode) scMemoryChange();
}

scMemoryChange::scMemoryChange() : gfScene("scMemoryChange") {
    m_unk8 = lbl_1_data_128;
    m_step = 0;
    m_unk1C = lbl_1_data_128;
    m_unk20 = 0;
    m_unk18 = 0;
    m_unk10[0] = 2;
    m_unk10[1] = 2;
    m_unk13_0 = 0;
    m_unk13_1 = 0;
    m_unk13_2 = 0;
    m_unk13_3 = 0;
    m_unk13_4 = 0;
    m_unk13_5 = 0;
    m_unk13_6 = 0;
    m_unk13_7 = 0;
    m_unk14_0 = 0;
    m_unk14_1 = 0;
    m_unk14_2 = 0;
    m_unk14_3 = 0;
    m_unk14_4 = 0;
    m_unk14_5 = 0;
    m_unk14_6 = 0;
    m_unk15 = 0;
    m_unk16 = 0;
    m_unk12 = 0;
    lbl_1_bss_18 = NULL;
    lbl_1_bss_1C = NULL;
    m_unk38 = NULL;
    lbl_1_bss_18 = new (Heaps::HeapType(0x2E)) scResourceLoader();
    lbl_1_bss_1C = new (Heaps::HeapType(0x2E)) gfArchive();
    m_unk38 = new (Heaps::HeapType(0x2E)) stDecentralizationNandLoader();
    m_unk1C = lbl_1_data_128;
    m_unk20 = 0;
    for (int i = 0; i < 4; i++) {
        m_unk28[i] = -1;
    }
}

void scMemoryChange::start() {
    stLoaderManager::create();
    m_unk8 = lbl_1_data_128;
    m_step = 0;
    m_unk12 = 0;
}

s32 scMemoryChange::exit() {
    return 0;
}

// HYPOTHESIS: the player loader byte 0x5D has a pause bit at 0x04 (bit 26) that the scene sets for every loader.
struct scLoaderPauseFlags {
    u8 m_unk0[0x5D];
    u8 m_unk5D_b7 : 1;
    u8 m_unk5D_b6 : 1;
    u8 m_pause : 1;
    u8 m_unk5D_b4 : 1;
    u8 m_unk5D_b3 : 1; // cleared by resolveNetworkCharacter
    u8 m_unk5D_b2 : 1;
    u8 m_unk5D_b1 : 1;
    u8 m_unk5D_b0 : 1;
};

// MATCH-ONLY: the messages and state words are read through the label of the unit's data, which is not split yet.
int scMemoryChange::findCharacter(int index, u32 kind, u32 color) {
    const char* const& messages = (const char*)&lbl_1_data_128;
    stLoaderPlayer** const loaders = g_stLoaderManager->m_loaderPlayers;
    if (loaders[index]->m_slotId == -1) {
        return -1;
    }
    if (kind == loaders[index]->m_characterKind && color == (u8)loaders[index]->_0x5b[0] && index == loaders[index]->m_slotId) {
        OSReport(messages + 0x104);
        return index;
    }
    for (int i = 0; i < 4; i++) {
        if (loaders[i]->m_slotId != -1 && kind == loaders[i]->m_characterKind && color == (u8)loaders[i]->_0x5b[0]) {
            OSReport(messages + 0x114);
            return i;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (loaders[i]->m_slotId != -1 && kind == loaders[i]->m_characterKind) {
            OSReport(messages + 0x128);
            return i;
        }
    }
    return -1;
}

extern const char lbl_1_data_25C[];

// Moves the characters that the player loaders already hold to the players that want them.
void scMemoryChange::resolveNetworkCharacter() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            static_cast<scLoaderPauseFlags*>(static_cast<void*>(g_stLoaderManager->m_loaderPlayers[i]))->m_unk5D_b3 = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        gmPlayerInitData* initData = &melee->m_playersInitData[i];
        OSReport(lbl_1_data_25C, i, initData->m_characterKind, (u8)initData->m_colorFileNo);
        int found = findCharacter(i, initData->m_characterKind, (u8)initData->m_colorFileNo);
        if (found != -1) {
            u8 kind = g_stLoaderManager->m_loaderPlayers[i]->m_characterKind;
            char color = g_stLoaderManager->m_loaderPlayers[i]->_0x5b[0];
            int slotId = g_stLoaderManager->m_loaderPlayers[i]->m_slotId;
            u8 unk56 = g_stLoaderManager->m_loaderPlayers[i]->m_56;
            g_stLoaderManager->m_loaderPlayers[i]->m_characterKind = g_stLoaderManager->m_loaderPlayers[found]->m_characterKind;
            g_stLoaderManager->m_loaderPlayers[i]->_0x5b[0] = g_stLoaderManager->m_loaderPlayers[found]->_0x5b[0];
            g_stLoaderManager->m_loaderPlayers[i]->m_slotId = g_stLoaderManager->m_loaderPlayers[found]->m_slotId;
            g_stLoaderManager->m_loaderPlayers[i]->m_56 = g_stLoaderManager->m_loaderPlayers[found]->m_56;
            g_stLoaderManager->m_loaderPlayers[found]->m_characterKind = kind;
            g_stLoaderManager->m_loaderPlayers[found]->_0x5b[0] = color;
            g_stLoaderManager->m_loaderPlayers[found]->m_slotId = slotId;
            g_stLoaderManager->m_loaderPlayers[found]->m_56 = unk56;
        }
    }
}

// Adds the slots of the four zako fighters and boots them one after the other, a step at a time.
bool scMemoryChange::addSlotZakoFighter() {
    void** base = &lbl_1_data_128;
    switch (m_unk20) {
    case 0:
        m_unk1C = base[0x54];
        m_unk20 = 0x50a;
    case 0x50a:
        for (m_unk24 = 0; m_unk24 < 4; m_unk24++) {
            m_unk28[m_unk24] = g_ftManager->addSlot(m_unk24 + 0x2E, 0, 0, m_unk24 + 3);
            while (!g_ftManager->isReadyRemoveSlot(m_unk28[m_unk24])) {
                m_unk1C = base[0x55];
                m_unk20 = 0x513;
                goto end;
            case 0x513:;
            }
            g_ftManager->addBootResource(m_unk28[m_unk24], 0);
            while (!g_ftManager->isReadyRemoveSlot(m_unk28[m_unk24])) {
                m_unk1C = base[0x56];
                m_unk20 = 0x518;
                goto end;
            case 0x518:;
            }
        }
        m_unk1C = base[0x57];
        m_unk20 = 0x51d;
    }
end:
    return m_unk24 < 4;
}

// HYPOTHESIS: the original hands back the buffer word (the callers ignore it).
extern "C" u32 fn_1_3C68(scResourceLoader* loader, int heap, const char* path, gfArchive* archive, int size) {
    if (!loader->m_flagC) {
        loader->m_unk08 = gfHeapManager::getMaxFreeSize((Heaps::HeapType)heap) - 0x800 - size;
        loader->m_unk10 = (u32)gfHeapManager::alloc((Heaps::HeapType)heap, loader->m_unk08);
        int fileSize = gfFileIO::getFileSize(path);
        loader->m_unk04 = loader->m_unk10 + loader->m_unk08 - fileSize;
        if (loader->m_flagB) {
            loader->m_handle.readRequestCached(path, (void*)loader->m_unk04, 0, 0);
        } else {
            loader->m_handle.readRequest(path, (void*)loader->m_unk04, 0, 0);
        }
        loader->m_flagA = 0;
        loader->m_unk14 = heap;
        loader->m_unk18 = (u32)archive;
        loader->m_flagC = 1;
    }
    return loader->m_unk10;
}

// Starts reading the menu main pack with the kept loader, unless it was requested before.
extern "C" void fn_1_3AC0() {
    fn_1_3C68(lbl_1_bss_18, 0x29, "menu2/mu_menumain.pac", lbl_1_bss_1C, 0);
}

// HYPOTHESIS: m_unk04 is the end of the file data inside the buffer, m_unk08 the buffer size, m_unk0C the size
// once uncompressed, m_unk10 the buffer, m_unk14 its heap and m_unk18 the archive the pack is handed to;
// m_flagC says the read was requested, m_flagA that it is done, m_flagB that it goes through the cache.
void scResourceLoader::freeResource() {
    if (m_unk10) {
        gfHeapManager::free(reinterpret_cast<void*>(m_unk10));
    }
    m_unk04 = 0;
    m_unk08 = 0;
    m_unk0C = 0;
    m_unk10 = 0;
    m_unk18 = 0;
    m_unk14 = 0xFF;
    m_flagA = 0;
    m_flagC = 0;
}

bool scResourceLoader::isLoaded() {
    if (!m_flagC) {
        return false;
    }
    if (m_flagA == 1) {
        return true;
    }
    if (!m_handle.isReady()) {
        return false;
    }
    m_unk0C = CXGetUncompressedSize(reinterpret_cast<void*>(m_unk04));
    CXUncompressLZ(reinterpret_cast<void*>(m_unk04), reinterpret_cast<void*>(m_unk10));
    DCFlushRange(reinterpret_cast<void*>(m_unk10), m_unk0C);
    if (m_unk18) {
        reinterpret_cast<gfArchive*>(m_unk18)->setFileImage(reinterpret_cast<void*>(m_unk10), m_unk0C,
                                                            static_cast<Heaps::HeapType>(m_unk14));
    }
    m_flagA = 1;
    return true;
}

void* scResourceLoader::loadResourceFullWork(Heaps::HeapType heap, const char* path, gfArchive* archive, int size) {
    if (!m_flagC) {
        u32 fileSize = gfFileIO::getFileSize(path);
        if (size == 0) {
            size = (static_cast<u32>(2.5f * fileSize) & ~0x1F) + 0x800;
        }
        m_unk08 = size;
        m_unk10 = reinterpret_cast<u32>(gfHeapManager::alloc(heap, size));
        m_unk04 = m_unk10 + m_unk08 - fileSize;
        if (m_flagB) {
            m_handle.readRequestCached(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        } else {
            m_handle.readRequest(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        }
        m_unk14 = heap;
        m_flagA = 0;
        m_flagC = 1;
        m_unk18 = reinterpret_cast<u32>(archive);
    }
    return reinterpret_cast<void*>(m_unk10);
}

static inline void resolveResource(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F04(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F84(scResourceLoader* loader, gfArchive* archive, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    gfArchive* tmp = new (Heaps::HeapType(loader->m_unk14)) gfArchive();
    tmp->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    resolveResource(loader, archive, tmp, index);
    delete tmp;
}

// Tells whether the kept loader has read the menu main pack.
extern "C" bool fn_1_3BAC() {
    scResourceLoader* loader = lbl_1_bss_18;
    if (!loader->m_flagC) {
        return false;
    }
    if (loader->m_flagA == 1) {
        return true;
    }
    if (!loader->m_handle.isReady()) {
        return false;
    }
    loader->m_unk0C = CXGetUncompressedSize((void*)loader->m_unk04);
    CXUncompressLZ((void*)loader->m_unk04, (void*)loader->m_unk10);
    DCFlushRange((void*)loader->m_unk10, loader->m_unk0C);
    if (loader->m_unk18 != 0) {
        ((gfArchive*)loader->m_unk18)->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    }
    loader->m_flagA = 1;
    return true;
}

extern "C" void fn_1_40E0(int pause) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            static_cast<scLoaderPauseFlags*>(static_cast<void*>(g_stLoaderManager->m_loaderPlayers[i]))->m_pause = pause;
        }
    }
}

// sora_melee: a helper of stLoaderPlayer without a name yet.
// TODO: clean up - name it.
extern "C" bool fn_27_23EB6C(stLoaderPlayer* loader);

extern "C" bool fn_1_385C(bool wait) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            if (!g_stLoaderManager->m_loaderPlayers[i]->isEmpty()) {
                if (!wait) {
                    if (!g_stLoaderManager->m_loaderPlayers[i]->isLoad()) {
                        return false;
                    }
                } else {
                    if (!fn_27_23EB6C(g_stLoaderManager->m_loaderPlayers[i])) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

extern const u8 lbl_1_rodata_0[4];

extern "C" void fn_800DA0B4(u8 status);

// Requests the characters that the players of the wifi room picked, on the player loaders that are free, and tells the
// room whether all loaders are done.
void scMemoryChange::requestPreloadNetworkCharacter() {
    if (g_muWifiInterfaceTask == NULL) {
        return;
    }
    u8 kinds[4];
    u8 colors[4];
    u8 count = 0;
    for (int i = 0; i < 4; i++) {
        colors[i] = 0;
        kinds[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        int kind;
        u8 color = 0;
        bool connected = false;
        bool result = g_muWifiInterfaceTask->getWifiPlayerInfo(i, &kind, &color, &connected);
        if (!connected || kind == 0x3E || result == true) {
            continue;
        }
        if (g_muWifiInterfaceTask->unk6CData == 7) {
            int team = g_muWifiInterfaceTask->getAssignedTeamColor(i);
            if (team >= 3) {
                team = 0;
            }
            if (team < 0) {
                team = 0;
            }
            u8 teamColor = lbl_1_rodata_0[team];
            int menuKind = muMenu::exchangeGmCharacterKind2MuSelchkind(kind);
            int colorNo;
            if (menuKind == Selch_SelectNone) {
                colorNo = 0;
            } else {
                colorNo = muMenu::getCharColorNo(menuKind, teamColor);
                colorNo = colorNo < 0 ? 0 : colorNo;
            }
            color = colorNo;
            colors[count] = color;
        } else {
            colors[count] = color;
        }
        kinds[count] = kind;
        count++;
    }
    u8 indices[4];
    u8 freeCount = 0;
    for (int i = 0; i < 4; i++) {
        if (!static_cast<scLoaderPauseFlags*>(static_cast<void*>(g_stLoaderManager->m_loaderPlayers[i]))->m_unk5D_b2) {
            indices[freeCount++] = i;
        }
    }
    int num = freeCount;
    if (freeCount > count) {
        num = count;
    }
    for (int i = 0; i < num; i++) {
        u8 color = colors[i];
        int menuKind = muMenu::exchangeGmCharacterKind2MuSelchkind(kinds[i]);
        int fileNo;
        if (menuKind == Selch_SelectNone) {
            fileNo = 0;
        } else {
            fileNo = muMenu::getFighterColorFileNo(menuKind, color);
        }
        requestPreloadCharacter(indices[i], kinds[i], (u8)fileNo);
    }
    fn_800DA0B4(fn_1_385C(true));
}

void scMemoryChange::requestPreloadCharacter(int index, u32 kind, u32 color) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (kind != melee->m_playersInitData[index].m_characterKind || color != (u8)melee->m_playersInitData[index].m_colorFileNo) {
        melee->m_playersInitData[index].m_state = 0;
        melee->m_playersInitData[index].m_characterKind = kind;
        melee->m_playersInitData[index].m_colorFileNo = color;
        melee->m_playersInitData[index]._0x1D[0] &= ~0x18;
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->requestOnce();
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->m_mode = stLoaderPlayer::Mode_Entry;
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            fn_27_23BB10(g_stLoaderManager->m_loaderPlayers[index]);
        }
    }
}

extern "C" void fn_800151FC(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset, int size, u32 id);

extern "C" void fn_8005EA4C(ecMgr* mgr, int resourceId, void* data, u32 size, int unk1, int unk2);
extern gfBootItemArchive* lbl_8059FFB8;

// Unpacks system/common3.pac and hands its parts to the systems that use them: the sound groups, the first menu modules,
// the common fighter and effect data and the item archives; the two fonts go to the NAND cache. A step at a time, as
// loadFiles.
void stDecentralizationNandLoader::loadFiles2(u32 kind, Heaps::HeapType heap, Heaps::HeapType resHeap) {
    void** base = &lbl_1_data_128;
    int size;
    const char** names;
    if (m_unk10 == 1) {
        return;
    }
    gfSceneManager::getInstance()->loadModule();
    switch (m_unkC) {
    case 0:
        m_unk8 = base[0x99];
        m_unkC = 0x5e5;
    case 0x5e5:
        m_unk20.readRequest(((const char**)(base + 0x63))[0], resHeap, 0, 0);
        while (!m_unk20.isReady()) {
            m_unk8 = base[0x9a];
            m_unkC = 0x5e8;
            return;
        case 0x5e8:;
        }
        size = CXGetUncompressedSize(m_unk20.getBuffer());
        m_unk34 = gfHeapManager::alloc(heap, size);
        CXUncompressLZ(m_unk20.getBuffer(), m_unk34);
        DCFlushRange(m_unk34, size);
        gfHeapManager::free(m_unk20.getBuffer());
        m_unk20.release();
        m_unk18 = new (heap) gfArchive();
        m_unk18->m_Heap = gfHeapManager::getHeap(heap);
        m_unk18->setFileImage(m_unk34, size, heap);
        while (!g_sndSystem->m_initFinished) {
            m_unk8 = base[0x9b];
            m_unkC = 0x5fc;
            return;
        case 0x5fc:;
        }
        g_sndSystem->loadSoundGroup((SndGroupID)0xD6, 0, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0x76, 2, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0x0, 0, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0xD5, 0, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0xD7, 0, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0xD8, 0, true);
        g_sndSystem->loadSoundGroup((SndGroupID)0x27, 0, true);
        const char** const& moduleNames = (const char**)(base + 0x94);
        for (m_unk2C = 0; m_unk2C < 5; m_unk2C++) {
            gfModuleHeader* header = (gfModuleHeader*)m_unk18->getData(Data_Type_Misc, m_unk2C + 0xB, &size, 0xFFFE);
            g_gfModuleManager->loadModuleRequestOnImage(moduleNames[m_unk2C], Heaps::HeapType(0x32), header, (int*)size);
            gfSceneManager::getInstance()->setLoadModuleName(moduleNames[m_unk2C], (const char*)(base + 0xA5), true, false);
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 6, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(0xA), size);
        memcpy(buffer, data, size);
        g_ftSystem.setCommonResourceData((u32)buffer, size);
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 7, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(0xA), size);
        memcpy(buffer, data, size);
        fn_8005EA4C(g_ecMgr, 0, buffer, size, 0, 0xFF);
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 8, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(0xA), size);
        memcpy(buffer, data, size);
        fn_8005EA4C(g_ecMgr, 0x104, buffer, size, 0, 0xFF);
        }
        lbl_8059FFB8->m_archive0.m_Heap = gfHeapManager::getHeap(Heaps::HeapType(8));
        lbl_8059FFB8->m_archive1.m_Heap = gfHeapManager::getHeap(Heaps::HeapType(8));
        lbl_8059FFB8->m_archive2.m_Heap = gfHeapManager::getHeap(Heaps::HeapType(8));
        lbl_8059FFB8->m_archive3.m_Heap = gfHeapManager::getHeap(Heaps::HeapType(8));
        lbl_8059FFB8->m_archive4.m_Heap = gfHeapManager::getHeap(Heaps::HeapType(8));
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 0, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        *(void**)&lbl_8059FFB8->unk280[0] = buffer;
        *(u32*)&lbl_8059FFB8->unk280[4] = size;
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 1, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        lbl_8059FFB8->m_archive4.setFileImage(buffer, size, Heaps::HeapType(8));
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 2, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        lbl_8059FFB8->m_archive3.setFileImage(buffer, size, Heaps::HeapType(8));
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 3, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        lbl_8059FFB8->m_archive1.setFileImage(buffer, size, Heaps::HeapType(8));
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 4, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        lbl_8059FFB8->m_archive0.setFileImage(buffer, size, Heaps::HeapType(8));
        }
        {
        void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, 5, &size, 0xFFFE);
        buffer = gfHeapManager::alloc(Heaps::HeapType(8), size);
        memcpy(buffer, data, size);
        lbl_8059FFB8->m_archive2.setFileImage(buffer, size, Heaps::HeapType(8));
        }
        globalGetItemArchive();
        itItemStartupArchive startup;
        startup.words[0] = (int)&lbl_8059FFB8->m_archive0;
        startup.words[1] = (int)&lbl_8059FFB8->m_archive1;
        startup.words[2] = (int)&lbl_8059FFB8->m_archive2;
        startup.words[3] = (int)&lbl_8059FFB8->m_archive3;
        startup.words[4] = (int)&lbl_8059FFB8->m_archive4;
        startup.words[5] = *(int*)&lbl_8059FFB8->unk280[0];
        startup.words[6] = *(int*)&lbl_8059FFB8->unk280[4];
        itManager::setStartupArchive(&startup);
        for (m_unk24 = 0; m_unk24 < 2; m_unk24++) {
            void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, m_unk24 + 9, &size, 0xFFFE);
            names = (const char**)(base + 0x74);
            names += m_unk24;
            m_unk1C.writeNAND(data, size, *names);
            while (!m_unk1C.isReady()) {
                m_unk8 = base[0x9c];
                m_unkC = 0x63a;
                return;
            case 0x63a:;
            }
            m_unk1C.release();
        }
        delete m_unk18;
        gfHeapManager::free(m_unk34);
        m_unk34 = NULL;
        while (!g_sndSystem->isFinishLoad1(0xD6)) {
            m_unk8 = base[0x9d];
            m_unkC = 0x646;
            return;
        case 0x646:;
        }
        while (!g_sndSystem->isFinishLoad1(0x76)) {
            m_unk8 = base[0x9e];
            m_unkC = 0x647;
            return;
        case 0x647:;
        }
        while (!g_sndSystem->isFinishLoad1(0)) {
            m_unk8 = base[0x9f];
            m_unkC = 0x648;
            return;
        case 0x648:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD5)) {
            m_unk8 = base[0xa0];
            m_unkC = 0x649;
            return;
        case 0x649:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD7)) {
            m_unk8 = base[0xa1];
            m_unkC = 0x64a;
            return;
        case 0x64a:;
        }
        while (!g_sndSystem->isFinishLoad1(0xD8)) {
            m_unk8 = base[0xa2];
            m_unkC = 0x64b;
            return;
        case 0x64b:;
        }
        while (!g_sndSystem->isFinishLoad1(0x27)) {
            m_unk8 = base[0xa3];
            m_unkC = 0x64c;
            return;
        case 0x64c:;
        }
        m_unk10 = 1;
        m_unk8 = base[0xa4];
        m_unkC = 0x651;
    }
}

// Unpacks the packs of motions and menus and writes their files to the NAND cache, a step at a time: it hands back
// control while a file is not ready and goes on from there the next time.
// HYPOTHESIS: the parameters from their use; only kind 3 writes the files. The state words are read through the label of
// the unit's data, which is not split yet.
void stDecentralizationNandLoader::loadFiles(u32 kind, Heaps::HeapType heap, Heaps::HeapType resHeap) {
    void** base = &lbl_1_data_128;
    int size;
    const char** names;
    if (m_unk12 == 1) {
        return;
    }
    gfSceneManager::getInstance()->loadModule();
    loadFiles2(kind, heap, resHeap);
    switch (m_unk4) {
    case 0:
        m_unk0 = (base)[0x149];
        m_unk4 = 0x675;
    case 0x675:
        while (!(m_unk10)) {
            m_unk0 = (base)[0x14a];
            m_unk4 = 0x677;
            return;
        case 0x677:;
        }
        if (kind == 3) {
        m_unk14 = new (heap) gfArchive();
        m_unk18 = new (resHeap) gfArchive();
        fn_800151FC(m_unk14, ((const char**)(base + 0xB7))[0], heap, 0, 0, 0xFF);
        while (!(m_unk14->unk9)) {
            m_unk0 = (base)[0x14b];
            m_unk4 = 0x67f;
            return;
        case 0x67f:;
        }
        fn_800151FC(m_unk18, ((const char**)(base + 0xB7))[1], resHeap, 0, 0, 0xFF);
        for (m_unk24 = 0; m_unk24 < 4; m_unk24++) {
            void* data = m_unk14->getData(Data_Type_Misc, m_unk24, &size, 0xFFFE);
            names = (const char**)(base + 0x13C);
            names += m_unk24;
            m_unk1C.writeNAND(data, size, *names);
            while (!(m_unk1C.isReady())) {
                m_unk0 = (base)[0x14c];
                m_unk4 = 0x686;
                return;
            case 0x686:;
            }
            m_unk1C.release();
        }
        delete m_unk14;
        while (!(m_unk18->unk9)) {
            m_unk0 = (base)[0x14d];
            m_unk4 = 0x68a;
            return;
        case 0x68a:;
        }
        m_unk14 = new (heap) gfArchive();
        fn_800151FC(m_unk14, ((const char**)(base + 0xB7))[2], heap, 0, 0, 0xFF);
        for (m_unk24 = 0; m_unk24 < 5; m_unk24++) {
            void* buffer;
        void* data = m_unk18->getData(Data_Type_Misc, m_unk24, &size, 0xFFFE);
            names = (const char**)(base + 0x13C);
            names += m_unk24 + 4;
            m_unk1C.writeNAND(data, size, *names);
            while (!(m_unk1C.isReady())) {
                m_unk0 = (base)[0x14e];
                m_unk4 = 0x691;
                return;
            case 0x691:;
            }
            m_unk1C.release();
        }
        delete m_unk18;
        while (!(m_unk14->unk9)) {
            m_unk0 = (base)[0x14f];
            m_unk4 = 0x695;
            return;
        case 0x695:;
        }
        for (m_unk24 = 0; m_unk24 < 4; m_unk24++) {
            void* data = m_unk14->getData(Data_Type_Misc, m_unk24, &size, 0xFFFE);
            names = (const char**)(base + 0x13C);
            names += m_unk24 + 9;
            m_unk1C.writeNAND(data, size, *names);
            while (!(m_unk1C.isReady())) {
                m_unk0 = (base)[0x150];
                m_unk4 = 0x69a;
                return;
            case 0x69a:;
            }
            m_unk1C.release();
        }
        delete m_unk14;
        }
        m_unk11 = 1;
        m_unk12 = 1;
        m_unk0 = (base)[0x151];
        m_unk4 = 0x6a1;
    }
}

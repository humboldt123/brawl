#pragma once
// Local BrawlHeaders shadow: names the setup-request state behind the loader pointers and adds the sequenced
// setup calls (sora_melee 0x23A508, 0x23A528). The loader pointers are unchanged.

#include <StaticAssert.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator_sequence.h>
#include <gm/gm_lib.h>
#include <types.h>

class stLoaderManager {
public:
    union {
        struct {
            stLoaderPlayer* m_loaderPlayers[MAX_PLAYERS];
            void* m_loaderStage;
            void* m_loaderStageAlt;
            void* m_loaderStageSe;
            void* m_loaderPokemonSe;
            void* m_loaderInfo;
            void* m_loaderSandbag;
            void* m_loaderStageAdvCommon;
        };
        stLoader* m_loaders[14]; // the same loaders by index (the kinds of createLoader share some of them)
    };
    // HYPOTHESIS: the bit set of created managers, the set the current setup wants, the set already set up and the
    // last requested set; the two flags mark a pending request and a finished setup, and the last two words are the
    // position of the setup sequence.
    u32 unk38;
    u32 unk3C;
    u32* unk40;
    u32* m_request;
    bool m_isRequested;
    bool m_isSetupDone;
    stOperatorSequence m_sequence; // 0x4C

    // HYPOTHESIS: parameter types from the callers' register use.
    void sqSetupRequest(const u32* request);
    bool sqSetupSync(bool wait);
    stLoaderManager();
    static void create();
    static stLoader* createLoader(u32 kind, const u32* request); // HYPOTHESIS: the request is not used
    bool sqSetupSyncDo(); // map name; one step of the setup sequence
    // HYPOTHESIS: inlines of sqSetupSyncDo; kinds is a bit set of the kinds of createLoader.
    bool lockLoaders(u32 kinds);
    bool isRemoving(u32 kinds);
    void removeLoaders(u32 kinds);
    void destroyManagers(u32 managers);
    void createLoaders(u32 kinds, const u32* request);
};
static_assert(sizeof(stLoaderManager) == 0x54, "Class is wrong size!");

extern stLoaderManager* g_stLoaderManager;

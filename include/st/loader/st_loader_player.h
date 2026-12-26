#pragma once
// Local BrawlHeaders shadow: adds the stLoaderPlayer constructor that stLoaderSandBag calls (sora_melee 0x23B4F4).
// The rest of the class is unchanged.

#include <StaticAssert.h>
#include <st/loader/st_loader.h>
#include <types.h>

class stLoaderPlayer : public stLoader {
public:
    enum Mode {
        Mode_Entry = 0x1,
        Mode_Appear = 0x2,
        Mode_Result = 0x6,
    };

    u32 m_playerId;
    int m_entryId;
    int m_slotId;
    char _0x54[2];
    u8 m_56;
    u8 m_mode; // a Mode; a plain byte: the native code reads it with lbz
#ifdef SC_MELEE_FULL
    u8 m_58;
    char _0x59;
#else
    char _0x58[2];
#endif
    u8 m_characterKind; // a gmCharacterKind; a plain byte: the native code reads it with lbz
#ifdef SC_MELEE_FULL
    u8 m_colorFileNo; // 0x5B: a plain byte like m_characterKind
    char _0x5c;
    bool m_5d_7 : 1; // 0x5D
    bool m_5d_6 : 1; // HYPOTHESIS: scMelee::start sets it, process clears it for the players of other consoles
    bool m_5d_5 : 1;
    bool m_5d_4 : 1;
    bool m_5d_3 : 1;
    bool m_5d_2 : 1;
    bool m_5d_1 : 1;
    bool m_5d_0 : 1;
    char _0x5e[2];
#else
    char _0x5b[5];
#endif

    // HYPOTHESIS: the player id type follows m_playerId.
    stLoaderPlayer(u32 playerId);
    void entryEntityResult();
    void fn_27_23BC0C(); // placeholder name: makes the ftManager entry and sets up its owner

    virtual void processBegin();
    virtual ~stLoaderPlayer();
    virtual void entryEntity();
    virtual void removeEntity();
    virtual bool isLoad();
    virtual bool isEmpty();
    virtual void setSuddenDeath();
    virtual void entryInfoBefore();
    virtual void entryInfo(bool);
    virtual void removeInfo();
    virtual void entryEntitySuddenDeath();
    virtual void entryEntityRebirth();
    virtual void entryEntityRebirthAdventure(u8);
    virtual void lockEntity();
    virtual void unlockEntity();
    virtual bool isEntry();
    virtual gmPlayerInitData* getWatchPlayerInitData();
    // TODO: clean up - placeholder names for the non-virtual helpers.
    void advanceLoadedState();  // sora_melee 0x23E710
    bool checkPokemonTrainer(); // sora_melee 0x23E728
    bool isLoading();           // sora_melee 0x23E798
};
static_assert(sizeof(stLoaderPlayer) == 0x60, "Class is wrong size!");

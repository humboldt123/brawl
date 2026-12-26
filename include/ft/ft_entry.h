#pragma once
// SHADOW of BrawlHeaders/ft/ft_entry.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)
// Also names the flag bytes at 0xF/0x11 and declares the ftEntry member functions the fighter manager (ft_manager.cpp) calls.

#include <StaticAssert.h>
#include <so/event/so_event_presenter.h>
#include <types.h>
#include <ft/ft_input.h>
#include <gm/gm_lib.h>
#include <mt/mt_vector.h>
#ifdef FT_ENTRY_UNIT
#include <ft/ft_change_succeed_work.h>
#include <ft/ft_event_unit_instance.h>
#include <so/event/so_event_manage_module_impl.h>
#endif

class Fighter;
class soDamageAttackerInfo;
class ftOwner;

enum ftKind {
    Fighter_Mario = 0x0,
    Fighter_DonkeyKong = 0x1,
    Fighter_Donkey = 0x1,
    Fighter_Link = 0x2,
    Fighter_Samus = 0x3,
    Fighter_Yoshi = 0x4,
    Fighter_Kirby = 0x5,
    Fighter_Fox = 0x6,
    Fighter_Pikachu = 0x7,
    Fighter_Luigi = 0x8,
    Fighter_CaptainFalcon = 0x9,
    Fighter_Captain = 0x9,
    Fighter_Ness = 0xA,
    Fighter_Bowser = 0xb,
    Fighter_Koopa = 0xb,
    Fighter_Peach = 0xc,
    Fighter_Zelda = 0xd,
    Fighter_Sheik = 0xe,
    Fighter_Popo = 0xf,
    Fighter_Nana = 0x10,
    Fighter_Marth = 0x11,
    Fighter_MrGameAndWatch = 0x12,
    Fighter_GameWatch = 0x12,
    Fighter_Falco = 0x13,
    Fighter_Ganondorf = 0x14,
    Fighter_Ganon = 0x14,
    Fighter_Wario = 0x15,
    Fighter_MetaKnight = 0x16,
    Fighter_Pit = 0x17,
    Fighter_ZeroSuitSamus = 0x18,
    Fighter_SZeroSuit = 0x18,
    Fighter_Olimar = 0x19,
    Fighter_Pikmin = 0x19,
    Fighter_Lucas = 0x1a,
    Fighter_DiddyKong = 0x1b,
    Fighter_Diddy = 0x1b,
    Fighter_PokemonTrainer = 0x1c,
    Fighter_PokeTrainer = 0x1c,
    Fighter_Charizard = 0x1d,
    Fighter_PokeLizardon = 0x1d,
    Fighter_Squirtle = 0x1e,
    Fighter_PokeZenigame = 0x1e,
    Fighter_Ivysaur = 0x1f,
    Fighter_PokeFushigisou = 0x1f,
    Fighter_KingDedede = 0x20,
    Fighter_Dedede = 0x20,
    Fighter_Lucario = 0x21,
    Fighter_Ike = 0x22,
    Fighter_ROB = 0x23,
    Fighter_Robot = 0x23,
    Fighter_Jigglypuff = 0x25,
    Fighter_Purin = 0x25,
    Fighter_ToonLink = 0x29,
    Fighter_Wolf = 0x2c,
    Fighter_Snake = 0x2e,
    Fighter_Sonic = 0x2f,
    Fighter_Mewtwo = 0x26,
    Fighter_Roy = 0x27,
    Fighter_PlusleMinun = 0x24,
    Fighter_PraMai = 0x24,
    Fighter_DrMario = 0x28,
    Fighter_ToonZelda = 0x2a,
    Fighter_ToonSheik = 0x2b,
    Fighter_DixieKong = 0x2d,
    Fighter_Dixie = 0x2d,
    Fighter_GigaBowser = 0x30,
    Fighter_GKoopa = 0x30,
    Fighter_WarioMan = 0x31,
    Fighter_Alloy_Red = 0x32,
    Fighter_Zako_Boy = 0x32,
    Fighter_Alloy_Blue = 0x33,
    Fighter_Zako_Girl = 0x33,
    Fighter_Alloy_Yellow = 0x34,
    Fighter_Zako_Child = 0x34,
    Fighter_Alloy_Green = 0x35,
    Fighter_Zako_Ball = 0x35,
    Fighter_MarioD = 0x36,
    Fighter_Count = 0x37,
};
typedef ftKind FighterKind;

// FT_POKEMON_EVENT_ARGS (opt-in, the Pokemon's event manage module): the module passes an argument to three of the events.
// HYPOTHESIS: the original declares them for everybody; the default view keeps the argumentless names of symbols.txt.
#ifdef FT_POKEMON_EVENT_ARGS
class soDamage;
#endif
class ftEntryEventObserver : public soEventObserver<ftEntryEventObserver> {
public:
#ifdef FT_FIGHTER_FIELDS
    ftEntryEventObserver(short param1, s8 param2) : soEventObserver<ftEntryEventObserver>(0x2) {
        initialize(param1, param2);
    }
#endif
#ifdef FT_MODULE_BUILDER
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
    virtual void notifyEventSetDamage(float);
    virtual void notifyEventBeat();
#ifdef FT_ENTRY_UNIT
    virtual void notifyEventDeadPartner(int instanceIndex, int unk);
#elif defined(FT_MODULE_BUILDER)
    virtual void notifyEventDeadPartner(int index) { }
#else
    virtual void notifyEventDeadPartner(int index);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPartnerResourcePrepared() { }
#else
    virtual void notifyEventPartnerResourcePrepared();
#endif
    virtual void notifyEventChangeAdvUnit();
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventWarp() { }
#else
    virtual void notifyEventWarp();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonStart(int) { }
#else
    virtual void notifyEventPokemonStart(int);
#endif
#ifdef FT_MODULE_BUILDER
    virtual bool notifyEventPokemonRequestChange(Vec3f*, float*) { return false; } // HYPOTHESIS: bool (the REL stub is li r3,0)
#else
    virtual bool notifyEventPokemonRequestChange(Vec3f*, float*);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonTrainerUpdate() { }
#else
    virtual void notifyEventPokemonTrainerUpdate();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonCollect() { }
#else
    virtual void notifyEventPokemonCollect();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonChangeCancel() { }
#else
    virtual void notifyEventPokemonChangeCancel();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonSpecial(int, int) { }
#else
    virtual void notifyEventPokemonSpecial(int, int);
#endif
#ifdef FT_POKEMON_EVENT_ARGS
    virtual void notifyEventPokemonAppeal(int) { }
#elif defined(FT_MODULE_BUILDER)
    virtual void notifyEventPokemonAppeal() { }
#else
    virtual void notifyEventPokemonAppeal();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventSetRumble(int, bool) { }
#else
    virtual void notifyEventSetRumble(int, bool);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventStopRumble(int) { }
#else
    virtual void notifyEventStopRumble(int);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonRebirthEnd() { }
#else
    virtual void notifyEventPokemonRebirthEnd();
#endif
#ifdef FT_POKEMON_EVENT_ARGS
    virtual void notifyEventPokemonAttack(float) { }
#elif defined(FT_MODULE_BUILDER)
    virtual void notifyEventPokemonAttack() { }
#else
    virtual void notifyEventPokemonAttack();
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventPokemonInflict() { }
#else
    virtual void notifyEventPokemonInflict();
#endif
#ifdef FT_POKEMON_EVENT_ARGS
    virtual void notifyEventPokemonDamage(soDamage*) { }
#elif defined(FT_MODULE_BUILDER)
    virtual void notifyEventPokemonDamage() { }
#else
    virtual void notifyEventPokemonDamage();
#endif
#ifdef FT_ENTRY_UNIT
    virtual void notifyEventPokeTrainerReplace(int index); // HYPOTHESIS: int; ftEntry passes its argument unnarrowed
#elif defined(FT_MODULE_BUILDER)
    virtual void notifyEventPokeTrainerReplace(u8) { }
#else
    virtual void notifyEventPokeTrainerReplace(u8);
#endif
    virtual void notifyEventPikminFinalAttack(float, int);
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventKirbyResourceLoaded(int index) { }
#else
    virtual void notifyEventKirbyResourceLoaded(int index);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventKirbyResourceUnLoaded(int index) { }
#else
    virtual void notifyEventKirbyResourceUnLoaded(int index);
#endif
#ifdef FT_MODULE_BUILDER
    virtual void notifyEventExitFighter(int, int) { }
#else
    virtual void notifyEventExitFighter(int, int);
#endif
    char _spacer1[2];
};
static_assert(sizeof(ftEntryEventObserver) == 12, "Class is wrong size!");

#ifdef FT_ENTRY_UNIT
class cmSubject;
// HYPOTHESIS: the entry request ftManager::entry hands over; the fields follow the ftEntry members they are copied to.
struct ftEntryParam {
    int unk0;
    int m_playerNo;
    gmCharacterKind m_characterKind;
    int m_pointTeam;
    int m_inputType;
    int m_cpuType;
    int unk18;
    int m_contNo;
    u8 m_color;
    s8 m_subColor;
    u8 m_instanceIndex;
    u8 unk23;
};
#endif

class ftEntry {
public:
#ifdef FT_ENTRY_UNIT
    ftEntry();
    void init(u8 entryCount, const ftKind* kinds, const ftEntryParam* param, int slotIndex, HeapType heap);
    void processTemporaryCamera();
    void startGame();
    void start(bool isRebirth);
    void restart();
    void process();
#endif
    virtual ~ftEntry();

    struct Instance {
        ftKind m_kind;
        Fighter* m_fighter;
    };

#ifdef FT_ENTRY_UNIT
    int m_entryId;
    u8 m_entryCount;
    u8 m_prevInstanceIndex; // 0x9: the instance that leaves in a change (0xFF: none)
    u8 m_activeInstanceIndex;
    u8 m_nextInstanceIndex; // 0xB: the instance that comes in with startChange
    u8 unkC; // the start mode given to toStartSequence (startGame switches on it)
    u8 m_changeStep; // 0xD: resource exchange step of a change (process)
    u8 _0xe; // HYPOTHESIS: kind of character: 1 with a trainer, 2 with a sub fighter, 0x20 no Final Smash
    u8 unkF; // state: 3 change, 4 change done, 5 start, 6 in battle, 7 free
    u8 _0x10; // Final Smash resources: 0 none, 1 loaded, 2 to be removed, 3 removal requested
    union {
        u8 m_flags11;
        struct {
            bool unk11_80 : 1;
            bool unk11_40 : 1;
            bool unk11_20 : 1;
            bool unk11_10 : 1;
            bool unk11_08 : 1;
            u8 unk11_04 : 1; // instances are still to be created (createInstance skips the standby Pokemon)
            u8 unk11_02 : 1;
            bool unk11_01 : 1;
        };
    };
    char _0x12[2];
    int m_changePose; // 0x14 (prepareChange)
    int m_slotIndex;
    int m_finalRemoveWait; // 0x1C frames until the Final Smash resources are removed
    int m_scalingKind; // 0x20 pending scaling request, -1: none
    int m_scalingType; // 0x24
#else
    int m_entryId;
    u8 m_entryCount;
    char _0x9;
    s8 m_activeInstanceIndex;
    char _0xb;
    u8 unkC;
    bool m_isReady;
    char _0xe;
    u8 unkF; // 6 means CPU-controlled (ftManager::isCpuActive)
    char _0x10;
    union {
        u8 m_flags11; // flag byte at 0x11, written whole by some callers
        struct {
            bool unk11_80 : 1;
            bool unk11_40 : 1;
            bool unk11_20 : 1;
            bool unk11_10 : 1;
            bool unk11_08 : 1;
            bool unk11_04 : 1;
            u8 unk11_02 : 1; // HYPOTHESIS: set on the partner entry while hearts are swapped (read through isHeartSwapped)
            bool unk11_01 : 1;
        };
    };
    char _0x12[6];
    int m_slotIndex;
    char _0x1c[10];
    u8 m_finalSmashAmount; // custom - how full the FS meter is in REX's FS meter special mode
    char _0x1e[1];
#endif
    ftOwner* m_owner;
    ftInput* m_input;
    Instance m_instances[4];
    int m_heartSwapEntryId;
#ifdef FT_ENTRY_UNIT
    ftEntryParam m_param; // 0x54: copy of the entry request
    ftChangeSucceedWork m_changeSucceedWork; // 0x78
    cmSubject* m_temporaryCamera; // 0x190
    int m_temporaryCameraFrame; // 0x194 frames left, -1: no limit
    int m_interpolateCameraFrame; // 0x198 frames left of the move to m_interpolateCameraPos, -1: none
    Vec3f m_interpolateCameraPos; // 0x19C
    float m_interpolateCameraRate; // 0x1A8
    soInstanceManagerSimpleEntity<soEventUnit*, soArrayVector<soInstanceUnit<soEventUnit*>, 1> > m_eventManageEntity; // 0x1AC
    soEventManageModuleImpl m_eventManageModule; // 0x1D4
    soEventUnitWithWorkArea<ftEntryEventObserver, 4> m_eventUnit; // 0x1E8
#elif defined(FT_INPUT_UNIT)
    char _0x54[4];
    int m_playerNo;
    gmCharacterKind m_characterKind;
    int m_pointTeam;
    int m_inputType;                 // 0x64 HYPOTHESIS: 0 = human pad, 1 = CPU
    int m_cpuType;                   // 0x68
    int unk6C;
    int m_contNo;                    // 0x70 HYPOTHESIS: the controller number handed to the Input objects
    char _0x74[0x244 - 0x74];
#else
    char _0x54[4];
    int m_playerNo;
    gmCharacterKind m_characterKind;
    int m_pointTeam;
    char _0x64[480];
#endif

    bool isHeartSwapped() const { return unk11_02; } // HYPOTHESIS: see unk11_02
    void preExit();
    void exit();
    void createInstance();
    void startSubFighter();
    // HYPOTHESIS: the fighter of the entry (idx != 0: also the sub fighter) nearest to target; out_min receives the
    // squared distance. The last argument restricts the search to one side.
    Fighter* fn_27_115E3C(Vec3f* target, int idx, float* out_min, float f);
    void toStartSequence(u8 mode);
    void setWarp(Vec3f* pos, float lr, u32 flags);
    void standby(int unk);
    void standbyAdvFollow();
    void disappearTrainer();
    int getTeam(bool unk2, bool unk3);
    int getTeam2nd(bool unk);
    void setVisibilityTrainer(bool visible);
    bool isProcessTechnique();
    int isExistFighter(int kind);
    int getCurrentInstanceGmKind();
    void notifyKirbyResourceLoaded(int index);
    void notifyKirbyResourceUnLoaded(int index);
    void notifyExitFighter(int slotIndex, int unk);
    void setTemporaryCamera(float lr, Rect2D* range, Vec3f* pos, int frame);
    void setIntarpolateTemporaryCamera(float unk1, float unk2, int unk3, int unk4);
    void startChange(int unk1, bool unk2, bool unk3);
    void prepareChange(float lr, Vec3f* pos, int changePose);
    void setContNo(int contNo);
    bool addDragoon(u32 variation, bool unk);
    void removeDragoon(int index, bool unk);
    void removeDragoonAll(bool unk);
    int getDragoonCount(bool unk);
    int getDragoonVariation(int index, bool unk);
    void setSlow(bool setStatus, int strength, int duration, bool isTimer);
    void toKnockOut(soDamageAttackerInfo* attackerInfo);
    void notifyBeat();
    void setCurry();
    void setZoom(float unk1, int unk2, int unk3);
    void setScaling(int kind, int type); // Fighter::Scaling::Kind, Fighter::Scaling::Type
    void setSuperStar();
    void setHeal(float heal);
    void entryEnd();
    void resultEnd();
    void notifyReplacePokeTrainer(int unk);
    bool setFinal(bool isDiscretion);
    void exitFinal(int unk);
    void leaveBattle(bool unk);
    void notifyDead(int unk);
    void notifyPikminFinalAttack(float unk1, int unk2);
    int getRank();
    int getRankPoint();
#ifdef FT_ENTRY_UNIT
    void startResult();

    // The trainer's Pokemon that are neither active nor the trainer himself (instance 3).
    bool isStandbyPokemon(u8 index) const {
        if ((_0xe & 1) && index != (u8)m_activeInstanceIndex && index != 3) {
            return true;
        }
        return false;
    }
    // The flags read through the normalizing bool conversion.
    bool isChangeCamera() const { return static_cast<u8>(unk11_40); }
    bool isChangeReady() const { return static_cast<u8>(unk11_20); }
    bool isChanging() const { return static_cast<u8>(unk11_10); }
    bool hasTrainer() const { return _0xe & 1; }
    Fighter* getFighter(int index) { return m_instances[index].m_fighter; }
    void setTemporaryCameraPos(Vec3f* pos);
    void startFighter(Vec3f* pos, float lr, int kind, bool isAdventure);
    void restartFighter(Vec3f* pos, float lr, int kind);
    void removeTemporaryCamera();
    void notifyChangeEnd();
    void endChangeSucceed();
    bool isHeartSwapEnable();
    bool isInRange(const Vec3f* pos, float radius);
    void setTeam(int team, int pointTeam, bool isEnd);
#endif
};
static_assert(sizeof(ftEntry) == 0x244, "Class is wrong size!");

// Local shadow of BrawlHeaders' gm/gm_global_mode_melee.h (see AGENTS.md section 6): names the melee/player init fields
// that gm_common.cpp writes (gmInitMeleeDataDefault, gmInitPlayerDataDefault, gmSetRuleToGlobalModeMelee). Padding that
// was split up is kept as an anonymous union with its original array, so every old name still works. Roles are
// HYPOTHESIS unless noted.
#pragma once

#include <StaticAssert.h>
#include <gm/gm_lib.h>
#include <types.h>

#include <it/it_create.h>

class gmItSwitch {
public:
    bool gmCheckItemSwitch(itKind kind);
    enum Frequency {
        Frequency_None = 0x0,
        Frequency_Low = 0x1,
        Frequency_Medium = 0x2,
        Frequency_High = 0x3,
        Frequency_VeryHigh = 0x4, // Custom
        Frequency_Intense = 0x5,  // Custom
        Frequency_BombRain = 0x6  // Custom
    };

    struct ItemSwitch {
        union {
            struct {
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool m_cd : 1;
                bool m_trophy : 1;
                bool m_sticker : 1;
                bool m_screwAttack : 1;
                bool m_franklinBadge : 1;
                bool m_teamHealer : 1;
                bool m_soccerBall : 1;
                bool m_unira : 1;
                bool m_spring : 1;
                bool m_bumper : 1;
                bool m_bananaPeel : 1;
                bool m_greenShell : 1;
                bool m_mrSaturn : 1;
                bool m_hothead : 1;
                bool m_pitfall : 1;
                bool m_smokeBall : 1;
                bool m_freezie : 1;
                bool m_dekuNut : 1;
                bool m_smartBomb : 1;
                bool m_gooeyBomb : 1;
                bool m_motionSensorBomb : 1;
                bool m_bobOmb : 1;
                bool m_crackerLauncher : 1;
                bool m_fireFlower : 1;
                bool m_rayGun : 1;
                bool m_superScope : 1;
                bool m_goldenHammer : 1;
                bool m_hammer : 1;
                bool m_starRod : 1;
                bool m_lipStick : 1;
                bool m_fan : 1;
                bool m_homeRunBat : 1;
                bool m_beamSword : 1;
                bool m_lightning : 1;
                bool m_timer : 1;
                bool m_superspicyCurry : 1;
                bool m_bunnyHood : 1;
                bool m_metalBox : 1;
                bool m_starman : 1;
                bool m_warpStar : 1;
                bool m_poisonMushroom : 1;
                bool m_superMushroom : 1;
                bool m_dragoonParts : 1;
                bool m_heartContainer : 1;
                bool m_maximTomato : 1;
                bool m_food : 1;
                bool m_sandBag : 1;
                bool m_blastBox : 1;
                bool m_containers : 1;
                bool m_pokeBall : 1;
                bool m_assistTrophy : 1;
                bool m_smashBall : 1;
            };
            struct { // Custom
                bool m_extra3 : 1;
                bool m_extra2 : 1;
                bool m_extra1 : 1;
                bool m_containerPartyBall : 1;
                bool m_containerRollingCrate : 1;
                bool m_containerCrate : 1;
                bool m_containerBarrel : 1;
                bool m_containerCapsule : 1;
                bool m_containersExplode : 1;
                bool m_containersHaveEnemies : 1;
                bool m_containersHaveItems : 1;
                bool m_passiveAggression : 1;
                bool m_mayhem : 1;
                bool m_extra : 1;
                bool m_stage : 1;
                bool m_screwAttack : 1;
                bool m_franklinBadge : 1;
                bool m_teamHealer : 1;
                bool m_soccerBall : 1;
                bool m_unira : 1;
                bool m_spring : 1;
                bool m_bumper : 1;
                bool m_bananaPeel : 1;
                bool m_greenShell : 1;
                bool m_mrSaturn : 1;
                bool m_hothead : 1;
                bool m_pitfall : 1;
                bool m_smokeBall : 1;
                bool m_freezie : 1;
                bool m_dekuNut : 1;
                bool m_smartBomb : 1;
                bool m_gooeyBomb : 1;
                bool m_motionSensorBomb : 1;
                bool m_bobOmb : 1;
                bool m_crackerLauncher : 1;
                bool m_fireFlower : 1;
                bool m_rayGun : 1;
                bool m_superScope : 1;
                bool m_goldenHammer : 1;
                bool m_hammer : 1;
                bool m_starRod : 1;
                bool m_lipStick : 1;
                bool m_fan : 1;
                bool m_homeRunBat : 1;
                bool m_beamSword : 1;
                bool m_lightning : 1;
                bool m_timer : 1;
                bool m_superspicyCurry : 1;
                bool m_bunnyHood : 1;
                bool m_metalBox : 1;
                bool m_starman : 1;
                bool m_warpStar : 1;
                bool m_poisonMushroom : 1;
                bool m_superMushroom : 1;
                bool m_dragoonParts : 1;
                bool m_heartContainer : 1;
                bool m_maximTomato : 1;
                bool m_food : 1;
                bool m_sandBag : 1;
                bool m_blastBox : 1;
                bool m_containers : 1;
                bool m_pokeBall : 1;
                bool m_assistTrophy : 1;
                bool m_smashBall : 1;
            } ex;
            // HYPOTHESIS: the whole switch as one doubleword. gmInitMeleeDataDefault sets it with one 64-bit store
            // (low word first), gmCheckItemSwitch shifts it by 32, and the records pad it to an 8-byte boundary.
            u64 m_mask;
        };
    } m_item;

    struct PokemonSwitch {
        union {
            struct {
                bool : 1;
                bool : 1;
                bool m_bonsly : 1;
                bool m_suicune : 1;
                bool m_wobuffet : 1;
                bool m_gardevoir : 1;
                bool m_goldeen : 1;
                bool m_togepi : 1;
                bool m_piplup : 1;
                bool m_meowth : 1;
                bool m_mew : 1;
                bool m_metagross : 1;
                bool m_electrode : 1;
                bool m_weavile : 1;
                bool m_manaphy : 1;
                bool m_lugia : 1;
                bool m_latiasLatios : 1;
                bool m_kyogre : 1;
                bool m_bellosom : 1;
                bool m_snorlax : 1;
                bool m_jirachi : 1;
                bool m_hoOh : 1;
                bool m_staryu : 1;
                bool m_gulpin : 1;
                bool m_groudon : 1;
                bool m_deoxys : 1;
                bool m_munchlax : 1;
                bool m_moltres : 1;
                bool m_entei : 1;
                bool m_chikorita : 1;
                bool m_celebi : 1;
                bool m_torchic : 1;
            };
            struct { // Custom
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool m_bonsly : 1;
                bool m_suicune : 1;
                bool m_wobuffet : 1;
                bool m_gardevoir : 1;
                bool m_goldeen : 1;
                bool m_togepi : 1;
                bool m_piplup : 1;
                bool m_meowth : 1;
                bool m_metagross : 1;
                bool m_electrode : 1;
                bool m_weavile : 1;
                bool m_manaphy : 1;
                bool m_lugia : 1;
                bool m_latiasLatios : 1;
                bool m_kyogre : 1;
                bool m_bellosom : 1;
                bool m_snorlax : 1;
                bool m_hoOh : 1;
                bool m_staryu : 1;
                bool m_gulpin : 1;
                bool m_groudon : 1;
                bool m_deoxys : 1;
                bool m_munchlax : 1;
                bool m_moltres : 1;
                bool m_entei : 1;
                bool m_chikorita : 1;
                bool m_torchic : 1;
            } ex;
            u32 m_mask; // HYPOTHESIS: the whole switch as one word (gmInitMeleeDataDefault, gmCheckItemSwitch)
        };
    } m_pokemon;

    struct AssistSwitch {
        union {
            struct {
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool m_drWright : 1;
                bool m_waluigi : 1;
                bool m_tingle : 1;
                bool m_infantryTank : 1;
                bool m_starfy : 1;
                bool m_shadow : 1;
                bool m_saki : 1;
                bool m_isaac : 1;
                bool m_mrResetti : 1;
                bool m_nintendog : 1;
                bool m_metroid : 1;
                bool m_littleMac : 1;
                bool m_lyn : 1;
                bool m_jillDozer : 1;
                bool m_katAna : 1;
                bool m_helirin : 1;
                bool m_hammerBro : 1;
                bool m_knuckleJoe : 1;
                bool m_lakitu : 1;
                bool m_jeff : 1;
                bool m_excitebike : 1;
                bool m_devil : 1;
                bool m_samuraiGoroh : 1;
                bool m_rayMKII : 1;
                bool m_grayFox : 1;
                bool m_barbara : 1;
                bool m_andross : 1;
            };
            u32 m_mask; // HYPOTHESIS: the whole switch as one word (gmInitMeleeDataDefault, gmCheckItemSwitch)
        };
    } m_assist;
};
static_assert(sizeof(gmItSwitch) == 0x10, "Class is wrong size!");

// HYPOTHESIS: the 8-byte value gmCharaFlag::setGlobalCharaData (0x80051F28) returns: a bit set of 64 fighters. It is
// returned through a hidden pointer, so the type is not a plain aggregate.
struct gmCharaFlagWords {
    u32 m_word0;
    u32 m_word1;
    gmCharaFlagWords() {}
};

class gmMeleeInitData {
public:
    // A GameMode in an unsigned byte bit field: the stages read it with lbz + rlwinm (unsigned); an enum-typed bit field
    // was compiled and reads it differently (stBattleField::getFighterStartPos 97.9%).
    u8 m_gameMode : 6;
    char _0x0_0 : 2;
    u8 m_gameRule : 3; // GameRule; a plain byte bit field here, the native code reads and writes this byte directly
    u8 m_numPlayers : 3;
    bool m_0x1_1 : 1; // set once the time limit is configured (gmSetRuleToGlobalModeMelee)
    bool m_0x1_0 : 1;
    bool m_0x2_7 : 1; // 0x02
    bool m_0x2_6 : 1;
    bool m_0x2_5 : 1;
    bool m_0x2_4 : 1;
    bool m_0x2_3 : 1;
    bool m_0x2_2 : 1;
    bool m_0x2_1 : 1;
    bool m_isTeamAttack : 1;
    bool m_0x3_7 : 1; // 0x03
    bool m_0x3_6 : 1;
    bool m_isStamina : 1;
    bool m_0x3_4 : 1;
    bool m_allowPause : 1;
    bool m_0x3_2 : 1;
    bool m_hideDamageGauge : 1;
    bool m_0x3_0 : 1;
#ifdef GM_MELEE_SCORE_DISPLAY_U8
    // HYPOTHESIS: stLoaderPlayer::entryInfo reads this bit as a plain unsigned bit field (it normalizes the bit when
    // it copies it into a bool); a unit opts in to that view.
    u8 m_scoreDisplay : 1; // 0x04
#else
    bool m_scoreDisplay : 1; // 0x04
#endif
    bool m_0x4_6 : 1;
    bool m_0x4_5 : 1;
    bool m_0x4_4 : 1;
    bool m_0x4_3 : 1;
    bool m_0x4_2 : 1;
    bool m_0x4_1 : 1;
    bool m_0x4_0 : 1;
    union {
        char _0x5[0x2]; // 0x05
        struct {
            bool m_0x5_7 : 1;
            bool m_0x5_6 : 1;
            bool m_0x5_5 : 1;
#ifdef SC_MELEE_FULL
            u8 m_0x5_3 : 2; // HYPOTHESIS: the camera setting (1: the fixed camera)
#else
            bool m_0x5_4 : 1;
            bool m_0x5_3 : 1;
#endif
            bool m_0x5_2 : 1;
            bool m_0x5_1 : 1;
            bool m_0x5_0 : 1;
            u8 m_level : 3; // 0x06 HYPOTHESIS: a level setting: the Target Smash level (stLoaderStage), the event difficulty on event stages
            u8 : 5;
        };
        struct {
            u8 : 3;
            u8 m_cameraType : 2; // 0x05 HYPOTHESIS: the camera setting of a Special Brawl (m_0x5_4 and m_0x5_3)
            u8 : 3;
        };
    };
    bool m_0x7_7 : 1; // 0x07
    bool m_0x7_6 : 1;
    bool m_0x7_5 : 1;
    bool m_0x7_4 : 1;
    bool m_0x7_3 : 1;
    bool m_0x7_2 : 1;
    bool m_0x7_1 : 1;
    bool m_isAmplifySongAttack : 1;
    // 0x08: the event of an event match. A plain byte: the stages compare the whole byte (0x2D and 0xAD on Shadow Moses),
    // and Distant Planet splits it with masks (& 0x7F for the event number, & 0x80 for a flag; HYPOTHESIS: co-op).
    u8 m_event;
    u8 m_scoreToWin;                           // custom
    char _0xA[0x1];                            // 0x0A
    bool m_isTeams;                            // 0x0B
    u8 m_corpsKind;                            // 0x0C (gmCorpsKind; a plain byte, see m_gameRule)
    char _0xd[0x1];                            // 0x09
    s8 m_itemFrequency;                        // 0x0E (gmItSwitch::Frequency; a signed byte: the stages test it with lbz + extsb)
    s8 m_suicideScoreMultiplier;               // 0x0F
    union {
        char _0x10[0x02]; // 0x10
        struct {
            u8 m_0x10;
            char _0x11;
        };
    };
    u16 m_stageKind;                           // 0x12 (srStageKind; a plain halfword, see m_gameRule)
    u8 m_subStageKind;                         // 0x14
    char _0x15[0x3];                           // 0x15
    s32 m_timeLimitFrames;                     // 0x18
    char _0x1c[0x5];                           // 0x1C
    bool m_isStaminaKnockback : 1;             // custom
    bool m_isStaminaDeadZoneWrap : 1;          // custom
    bool m_isHazardOff : 1;                    // custom
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    char _0x22[6];

    gmItSwitch m_itSwitch;      // 0x28
    union {
        char _0x38[0x08];        // 0x38
        gmCharaFlagWords m_charaFlags;
    };
    float m_cameraShakeScale;   // 0x40
    union {
        char _0x44[0x04];        // 0x44
        float m_damageRatio;     // the rule's damage ratio, 1.0 by default
    };
    float m_gameSpeed;          // 0x48
    union {
        char _0x4c[0x2C];        // 0x4C
        struct {
            char unk4C[0x08];
            u32 unk54;
        };
        struct {
#ifdef SC_MELEE_FULL
            int m_0x4C;             // HYPOTHESIS: the random seed of the match (scMelee::startPatch, scMelee::start)
#else
            char _0x4c_pad[0x04];
#endif
            u8 m_0x50;           // 0x50
            char _0x51[0x07];
            u8 m_figureRareBit;  // 0x58: the trophy lottery rarity bits of the match (copied from the record)
            u8 m_sealRareBit;    // 0x59: the sticker lottery rarity bits (copied from the record)
            u8 m_isUseRisetsan : 1; // 0x5A: Mr. Resetti appeared in this match (gmSetUseRisetsan, gmCheckRisetsan)
            u8 m_isUseDragoon : 1;  // the Dragoon was assembled in this match (fn_800526E4)
            u8 m_0x5a_5 : 1;
            u8 m_0x5a_4 : 1;
            u8 m_0x5a_3 : 1;
            u8 m_0x5a_2 : 1;
            u8 m_0x5a_1 : 1;
            u8 m_0x5a_0 : 1;
            // HYPOTHESIS: the Home-Run Contest's settings and records (stHomerun reads them).
            bool m_isHomerunSingle;  // 0x5B: one player
            bool m_isHomerunCombi;   // 0x5C: two players throw together
            char _0x5d[0x03];
            int m_homerunTeamA;      // 0x60
            int m_homerunTeamB;      // 0x64
            union {
                struct {
                    u32 m_homerunScoreA;     // 0x68
                    u32 m_homerunScoreB;     // 0x6C
                    u32 m_homerunScoreBest;  // 0x70
                };
                u32 m_homerunScores[4]; // two throws of each player (stOperatorRuleTimeHomerun)
            };
        };
    };
    short m_globalOffenseRatio; // 0x78
    short m_globalDefenseRatio; // 0x7A
    union {
        char _0x7c[0x06];       // 0x7C
        struct {
            u8 m_0x7C_5 : 3;    // 0x7C HYPOTHESIS: a level setting that the boss battles reset
            u8 : 5;
            u8 _0x7D;
            u16 m_0x7E;
            u8 m_0x80;
            u8 m_0x81;          // 0x81
        };
    };
#ifdef SC_MELEE_FULL
    bool m_0x82_7 : 1;          // 0x82
    bool m_0x82_6 : 1;
    u8 : 6;
    char _0x83[0x0D];
#else
    char _0x82[0x0E];           // 0x82
#endif
};
static_assert(sizeof(gmMeleeInitData) == 0x90, "Class is wrong size!");

class gmPlayerInitData {
public:
    u8 m_characterKind; // 0x00 gmCharacterKind (otherwise known as SlotID); a plain byte: every reader and writer uses lbz/stb
    u8 m_state;                          // 0x01
    u8 m_playerId;                       // 0x02
    u8 m_playerNo;                       // 0x03
    s8 m_stockCount;                     // 0x04
    s8 m_colorFileNo;                   // 0x05
    s8 m_colorNo;                      // 0x06
    s8 m_controllerNo;                    // 0x07
    s8 m_startPointIdx;                  // 0x08
    union {
        char _0x9[0x02];                   // 0x09
        struct {
            u8 m_0x9;
            u8 m_0xA;
        };
    };
    s8 m_teamNo;                         // 0x0B
    wchar_t m_name[5];                   // 0x0c
    u16 m_0x16;                          // 0x16
    u8 m_nameIndex;                       // 0x18
    char _0x17;
#ifdef MATCHING
    bool m_isNoVoice;                    // 0x1A
#else
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool m_isNoVoice : 1;
#endif
    bool m_0x1B_7 : 1;                   // 0x1B HYPOTHESIS: set for the slots a multi-man melee fills itself
    bool m_0x1B_6 : 1;
    bool : 1;
    bool m_isMetal : 1;
    bool m_0x1B_3 : 1;
    bool m_isSpycloak : 1;
    bool : 1;
    bool : 1;
    bool m_isStamina : 1;                // 0x1C
    bool m_0x1C_6 : 1;
    bool m_0x1C_5 : 1;                   // HYPOTHESIS: forces the name tag on (stOperatorInfo)
    bool m_isRebirthXlu : 1;
    bool m_isRabbitCap : 1;
    bool m_isFlower : 1;
    bool m_isCurry : 1;
    bool m_isReflector : 1;
    union {
        char _0x1D[1];
        struct {
            bool : 1;
            bool : 1;
            bool : 1;
            bool m_0x1D_4 : 1;           // 0x1D HYPOTHESIS: forces color file 0xC
            bool m_0x1D_3 : 1;           // HYPOTHESIS: forces color file 0xD
            bool : 3;
        };
    };
    u8 m_cpuType;                        // 0x1E
    u8 m_cpuRank;                        // 0x1F
    union {
        char _0x20[0x02];                   // 0x20
        short m_0x20;
    };
    // The setups copy m_0x16, the two members here and the two glow members with lhz: they are unsigned.
    u16 m_startDamage;                 // 0x22
    u16 m_hitPointMax;                 // 0x24
    union {
        char _0x26[0x02];                   // 0x26
        u16 m_handicap;                     // HYPOTHESIS: the handicap that is copied to m_startDamage
    };
    u16 m_glowAttack;                  // 0x28
    u16 m_glowDefense;                 // 0x2A
    float m_attackRatio;                 // 0x2C
    float m_damageRatio;                 // 0x30
    float m_attackReactionMul;           // 0x34
    float m_damageReactionMul;           // 0x38
    union {
        char _0x3C[0x04];                   // 0x3C
        struct {
            u8 m_0x3C;
            u8 m_padNo;                     // 0x3D HYPOTHESIS: the pad that controls the player, 1-based (0: none); WarioWare reads it
            u8 m_0x3E_7 : 1;                // 0x3E HYPOTHESIS: set for a player on a local pad (stGetLocalControllerMask)
#ifdef SC_MELEE_FULL
            u8 m_0x3E_6 : 1;                // HYPOTHESIS: set for a player of another console (scMelee::startPatch)
            u8 : 6;
#else
            u8 : 7;
#endif
            u8 m_0x3F;                      // the player number it was initialised with
        };
    };
    float m_scale;                       // 0x40
    float m_visibilityScale;             // 0x44
    float m_gravity;                     // 0x48
    // BYTES: only this byte is a member; the bytes 0x4D..0x4F are padding, as the way the original copies the struct shows.
    char _0x4C[0x1];                     // 0x4C
    union {
        char _0x50[0xC];                    // 0x50
        struct {
            float m_0x50;                   // 0x50
            float m_0x54;                   // 0x54
            float m_0x58;                   // 0x58
        };
    };
};
static_assert(sizeof(gmPlayerInitData) == 0x5C, "Class is wrong size!");

class gmGlobalModeMelee {
public:
    void gmSetRuleToGlobalModeMelee();
    void gmInitVSMelee();
#ifdef SC_MELEE_FULL
    // BYTES: scMelee copies the mode member by member: three bytes in front, no padding and nothing after the players.
    s8 unk0[3];                // 0x00
#else
    union {
        char _0[0x08];
        struct {
            s8 unk0;
            s8 unk1;
            s8 unk2;
            char unk3[5];
        };
    };                         // 0x00
#endif
    gmMeleeInitData m_meleeInitData;       // 0x08
    gmPlayerInitData m_playersInitData[MAX_PLAYERS]; // 0x98
#ifdef SC_MELEE_FULL
    int : 32;
#else
    char _1[4];
#endif
};
static_assert(sizeof(gmGlobalModeMelee) == 0x320, "Class is wrong size!");

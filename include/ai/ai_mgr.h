#pragma once

// Local shadow of BrawlHeaders/ai/ai_mgr.h: expose native danger-zone cleanup.

#include <StaticAssert.h>
#include <ft/ft_manager.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <mt/mt_vector.h>
#include <types.h>

class aiInput;
class aiStat;
struct AiClBlock;
struct tag_AiClJointList;
class aiWeaponMgr;
class aiEnemyMgr;
class IpHuman;
class grCollision;
class grCollisionJoint;
class grCollisionLine;
struct stMadeinAiData;

// One row of the AI "refer" parameter table (0x36 rows of 0x20 bytes).
// Field names follow the aiParam getters that read them.
struct aiReferPar {
    float m_downAtkRate;   // 0x00: aiParam::get_down_atk_r
    float m_cliffAtkRate;  // 0x04: aiParam::get_cliff_atk_r
    float m_width;         // 0x08: scaled by aiStat::m_scale.m_x in aiParam::get_width
    float m_height;        // 0x0C: scaled by aiStat::m_scale.m_y in aiParam::get_height
    u8 m_downAtkFlag;      // 0x10: aiParam::get_down_atk_f
    u8 m_cliffAtkFlag;     // 0x11: aiParam::get_cliff_atk_f
    char unk12[6];
    float m_airHigh;       // 0x18
    float m_airLength;     // 0x1C
};
static_assert(sizeof(aiReferPar) == 0x20, "Class is wrong size!");

// Identifies a CPU character slot: 0..6 are the players' fighters, 7..13 their sub-characters (Nana).
struct aiChrIdx {
    s8 m_idx;

    aiChrIdx() : m_idx(-1) { }
    aiChrIdx(s8 idx) : m_idx(idx) { }

    static int GetPlayerNo(const aiChrIdx* idx);
    static int GetFighterNo(const aiChrIdx* idx);
    static bool IsValid(const aiChrIdx* idx);
    static bool IsPlayer(const aiChrIdx* idx);
};

// One danger zone: an axis-aligned box that the CPUs avoid (see aiMgr::setDangerZone).
struct aiDangerZone {
    union {
        struct {
            float m_minX;
            float m_minY;
            float m_maxX;
            float m_maxY;
        };
        struct {
            Vec2f m_min;
            Vec2f m_max;
        };
    };
    int m_team;            // -1 = no team (set when the zone is registered, see setDangerTeam)
};
static_assert(sizeof(aiDangerZone) == 0x14, "Class is wrong size!");

class aiMgr : public gfTask, public ftOutsideEventObserver {
    // HYPOTHESIS: layout recovered from ai_mgr.cpp, ai_stat.cpp and ai_input.cpp; the names follow how the members are used.
public:
    enum {
        NumPlayers = 7,
        NumChrs = 14,           // the fighters (0..6) and their sub-characters (7..13)
        NumDangerZones = 24,    // 0..7 the stage's zones, 8..23 the dynamic ones
    };

    aiInput* m_aiInput[NumChrs];        // 0x4C: the CPU input of each character slot (see aiChrIdx; NULL for humans)
    s8 m_chrState[NumChrs];             // 0x84: 1 = registered, -1 = removed (regist_ai_child, removePlayer)
    s8 m_cpuTypeLock[NumPlayers];       // 0x92: >= 0 = the CPU type of the player was chosen by the rules (setCpuType is ignored)
    s8 m_cpuRankLock[NumPlayers];       // 0x99: >= 0 = the CPU rank of the player was chosen by the rules (setCpuRank is ignored)
    u8 m_enable;                        // 0xA0: aiMgr::setEnable
    u8 m_adventureMd;                   // 0xA1: aiMgr::setAdventureMd, copied into aiInput::m_unk112
    u16 m_flags;                        // 0xA2: 0x100 = the stage's danger zones are not used
    aiChrIdx m_unkA4;                   // 0xA4: HYPOTHESIS: the sub-enemy (aiEnemyMgr slot) that the CPUs look at last, -1 = none
                                        // (an aiChrIdx: the constructor sets it to -1 before the members that follow)
    char unkA5[3];
    int m_frame;                        // 0xA8: HYPOTHESIS: counts the processBegin calls since CrearWork
    u8 m_work[0x4C];                    // 0xAC: HYPOTHESIS: per-match work, cleared by CrearWork
    aiStat* m_stat;                     // 0xF8: the aiStat of each character slot (NumChrs, plus one for the enemies)
    aiWeaponMgr* m_weaponMgr;           // 0xFC
    aiEnemyMgr* m_enemyMgr;             // 0x100
    // 0x104: HYPOTHESIS: four records of 0xC bytes; CrearWork clears their first byte in a loop.
    struct {
        u8 m_unk0;
        char unk1[0xB];
    } m_unk104[4];
    void* m_unk134;                     // 0x134: the third part of the common AI pac (pacCmnRegist); cleared by the constructor
    aiReferPar* m_referPar;             // 0x138: the 0x36 rows of the refer parameter table
    void* m_systemPar;                  // 0x13C: aiSystemPar
    gfFileIOHandle m_fileHandle;        // 0x140: HYPOTHESIS: the read of the common AI pac
    void* m_pacData;                    // 0x144: the loaded common AI pac
    u8 m_pacOwned;                      // 0x148: 1 = m_pacData was allocated here and is freed by the destructor
    u8 m_numDangerZones;                // 0x149: the zones in use
    char unk14A[2];
    aiDangerZone m_dangerZone[NumDangerZones]; // 0x14C
    u8 m_dangerAttr[NumDangerZones];    // 0x32C: per zone, bit 0 = in use, the rest an attribute mask
    int m_unk344;                       // 0x344
    tag_AiClJointList* m_jointLists;    // 0x348: m_maxJointLists entries, allocated by the constructor
    AiClBlock* m_blocks;                // 0x34C: m_maxBlocks entries, allocated by the constructor
    u16 m_numBlocks;                    // 0x350
    u16 m_maxBlocks;                    // 0x352
    u16 m_unk354;                       // 0x354
    u16 m_maxJointLists;                // 0x356
    u16 m_unk358;                       // 0x358: HYPOTHESIS: floor block count (aiStat::chkEnableAway needs more than one)
    u16 m_unk35A;                       // 0x35A
    u16 m_unk35C;                       // 0x35C
    char unk35E[2];
    float m_areaLeft;                   // 0x360: HYPOTHESIS: the edges of the stage that the CPUs stay inside
    float m_areaRight;                  // 0x364
    float m_areaTop;                    // 0x368
    float m_areaBottom;                 // 0x36C
    int m_stageKind;                    // 0x370: HYPOTHESIS: the stage that is loaded (compared with Stages::Madein and 0x1C/0x1F)
    int m_unk374;                       // 0x374: processBegin resets it to -999999 every frame
    int m_unk378;                       // 0x378: processBegin resets it to 999999 every frame
    float m_unk37C;                     // 0x37C: HYPOTHESIS: the average aiStat::m_unkC4 of the fighters in the match
    int m_ruleTime;                     // 0x380: HYPOTHESIS: Stage::getFrameRuleTime, 0 in stock matches
    s8 m_numTeams;                      // 0x384: the distinct aiStat::m_unkCC values of the fighters in the match
    u8 m_unk385;                        // 0x385
    u8 m_unk386;                        // 0x386
    char unk387;

public:
    virtual void processBegin();
    virtual void renderDebug();
    virtual ~aiMgr();

    virtual void notifyEventOnDamage(int entryId, u32 hp, soDamage* damage);
    virtual void notifyEventDead(int entryId, int deadCount, Fighter::Dead::Reason deadReason, int respawnFrames);
    virtual void notifyEventChangeStart(int entryId, int playerNo, int activeInstanceIndex, ftKind);
    virtual void notifyEventChangeEnd(int entryId, int playerNo, int activeInstanceIndex, ftKind);

    aiMgr();
    // Creates the manager once (it registers itself as g_aiMgr) and enables or disables it.
    static void create(int enable);
    static void setEnable(int enable);
    // Whether the AI manager runs. BYTES: never_inline, the Pokemon Trainer's wandering module calls the weak copy.
    static int getEnable() __attribute__((never_inline));
    static void pacCmnRegist(void* data, int size, bool owned);
    void CrearWork();
    // HYPOTHESIS: builds or refreshes the floor blocks from the stage collision; 0 while they are not ready yet.
    int update_cl_blocks();
    void setCpuType(int player, int type);
    void setCpuRank(int player, int rank);
    void regist_ai_child(int player, aiInput* input, int chrKind);
    static void setEnablePlayer(int player, int enable, int removeRefer);
    void removeTgtRefer(int player, int onlySelf);

    void* searchAtkData(int ftKind, u32 id);

    void get_blk_goal_dist(AiClBlock** blocks, Vec2f* points, float* dists, AiClBlock* goal);
    AiClBlock* get_random_block(AiClBlock* exclude, int team);
    AiClBlock* get_top_block(int team);
    AiClBlock* get_right_block(int team);
    AiClBlock* get_center_block(int team);
    bool chkUnderFloor(float slope, Vec2f* pos);
    // The block whose joint walk reaches line of joint in collision (aiStat passes the fighter's ground line work).
    AiClBlock* search_blk(grCollision* collision, grCollisionJoint* joint, grCollisionLine* line);
    AiClBlock* search_blk1(u32* key);
    // HYPOTHESIS: on the Stage Builder stage, picks one of the ladders that lead from block to target (at random when
    // there are several) into g_aiLadderArea; false when there is none.
    bool search_ladder(AiClBlock* block, AiClBlock* target, float width, float height);
    // HYPOTHESIS: the segment from -> to against the floor blocks whose flags match mask, skipping ignore; returns the
    // block that is crossed (and the crossing point in hitPos when given).
    AiClBlock* chk_cl_cross2(Vec2f* from, Vec2f* to, u32 mask, Vec2f* hitPos, AiClBlock* ignore);
    bool chk_cl_cross(Vec2f* from, Vec2f* to, u32 mask, Vec2f* hitPos, AiClBlock* ignore);
    // HYPOTHESIS: parameter meaning; the types follow the register use of the original and of its callers.
    // HYPOTHESIS: the parameters follow the call sites (position, found block, unused, team, then three limits).
    u32 get_under_floor(Vec3f* pos, AiClBlock** block, void* unk1, int team, float f1, float f2, float f3);
    // HYPOTHESIS: a floor block for the CPU of input (whose aiStat is stat) to land on safely; NULL when none.
    AiClBlock* get_safe_floor(aiInput* input, aiStat* stat);
    AiClBlock* get_via_blk(AiClBlock* from, int goal, float x, Vec2f* points, int numPoints, int bestOut, float f1, float f2, float distWeight);
    AiClBlock* get_via_blk_team(AiClBlock* from, int goal, float x, int team, Vec2f* points, int numPoints, int bestOut, float f1, float f2, float distWeight);
    // HYPOTHESIS: the float parameters are the ones get_via_blk passes on (aiStat passes the jump length and height);
    // the int is the team that get_via_blk2_team forwards.
    AiClBlock* get_via_blk2_team(AiClBlock* from, Vec2f* pos, AiClBlock* goal, int team, float f1, float f2, float distWeight);
    AiClBlock* get_via_blk2_core(AiClBlock* goal, AiClBlock* from, AiClBlock** blocks, int team, float f1, float f2, float f3);
    // The float arguments come before the team (the original loads the team last at every call).
    bool chk_goto_blk(AiClBlock* to, AiClBlock* from, float f1, float f2, float f3, int team); // HYPOTHESIS: bool return
    // The kind of way from `from` to `to` on the side lr (0 = none; negative = to the left). HYPOTHESIS: parameters.
    s8 chk_goto_blk_core(AiClBlock* to, AiClBlock* from, float width, float height, s8 lr);

    static bool isReady();
    static bool isReadyUpdate();
    static bool isSmallMap();
    static stMadeinAiData* getMadeinAiData(bool includePreparation);
    static aiStat* get_aiStat(const aiChrIdx* idx);
    static aiStat* get_aiStatFinal(); // BYTES: aiInput::update calls it without loading the manager
    void removePlayer(const aiChrIdx* idx);
    static void setAdventureMd(u32 md);

    int getCpuType(int player);
    int getCpuRank(int player);
    int getAiCpuTarget(int player);
    bool chkNanaForceMove(int player);
    bool chkIpHumanUpdate(aiChrIdx* idx);
    // HYPOTHESIS: whether the player's sub-character (Nana) follows its own option mode (md 0x79) and its aiStat lets it.
    bool chkChildOptionMd(int player);
    // HYPOTHESIS: registers the CPU input of a player slot; the parameter names follow how the function uses them.
    void set_ai_player(int player, s8 state, aiInput* input, int ftKind);
    // BYTES: defined in ai_input.cpp, where every caller (md_relax ...) calls it; with -ipa file MWCC inlines it otherwise.
    static aiWeaponMgr* getWeaponMgr() __attribute__((never_inline));
    static void* getAiSystemPar();
    static aiReferPar* getAiReferPar(int index);

    int setDangerZone(Vec2f* p1, Vec2f* p2, int index, bool unk, u8 attr);
    void delDangerZone(int);
    void setDangerAttr(int index, u8 attr);
    void setDangerTeam(int index, int team);
    static bool chkDangerZone(Vec2f* pos, int team, u8 attr);
    // HYPOTHESIS: return value is unused by the stage caller.
    void clearDangerZone(int index);
};
static_assert(sizeof(aiMgr) == 0x388, "Class is wrong size!");

extern aiMgr* g_aiMgr;

inline int aiMgr::getEnable() {
    return g_aiMgr->m_enable;
}

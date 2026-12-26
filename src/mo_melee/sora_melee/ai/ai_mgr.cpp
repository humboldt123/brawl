// BYTES: aiMgr registers with the fighter manager's event module through the s16 manage id that getManageId returns,
// which the original re-extends at every use (the same registration as mlFtEvent's constructor).
#define SO_EVENT_OBSERVER_MANAGE_S16
// BYTES: update_cl_blocks copies the vectors of its records word by word and reads the line material as a byte.
#define MT_VEC2F_IMPLICIT_ASSIGN
#define GR_COLL_LINE_MATERIAL_BYTE
// BYTES: chk_goto_blk has the box of a danger zone built in place.
#define MT_AABB2D_CORNER_CTOR
#include <ai/ai_cl_block.h>
#include <ai/ai_enemy.h>
#include <ai/ai_input.h>
#include <ai/ai_mgr.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <ai/ai_param.h>
#include <ft/ft_manager.h>
#include <gf/gf_archive.h>
#include <gf/gf_area.h>
#include <gf/gf_area_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_util.h>
#include <gm/gm_lib.h>
#include <mt/mt_prng.h>
#include <nw4r/math/math_arithmetic.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_test_types.h>
#include <st/stage.h>
#include <st_madein/st_madein.h>
#include <cm/cm_camera_controller.h>
#include <gm/gm_global.h>
#include <revolution/OS.h>
#include <types.h>
#include <mt/mt_ps_minmax.h>
#include <st/operator/st_operator_appearance_fighter.h>

// The CPU player AI manager (aiMgr) and its helpers. HYPOTHESIS: the member names follow how the functions use them.

extern "C" {
// aiMgr readiness flag: -1 while the AI is disabled, 0.. once the floor information has been prepared
extern s8 lbl_27_data_47BF8;
}

// HYPOTHESIS: debug timings of aiMgr::processBegin (weapon pass, floor blocks, weapon/enemy update, fighter stats).
extern s64 g_aiMgrProcTime[4];
// HYPOTHESIS: the ladder that aiMgr::search_ladder picked last.
extern gfArea* g_aiLadderArea;

// The ladders (Stage Builder parts) that a CPU can climb from one floor block to another (see aiMgr::search_ladder).
// HYPOTHESIS: the member names; the layout follows the original's stack object.
class chkAreaProc : public gfAreaForeachProc {
public:
    AiClBlock* m_block;   // 0x04: the block the CPU stands on (ignored by the collision checks)
    AiClBlock* m_target;  // 0x08: the block to reach
    float m_width;        // 0x0C: margins added around both blocks
    float m_height;       // 0x10
    gfArea* m_areas[16];  // 0x14: the ladders found
    u32 m_numAreas;       // 0x54

    virtual bool exec(gfArea* area);
};

static inline bool aiIndexValid(s8 index) {
    bool valid = false;
    if (index >= 0 && index < 14) {
        valid = true;
    }
    return valid;
}

// HYPOTHESIS: create precedes setEnable in the unit, so the original spells setEnable's body out here instead of calling it.
void aiMgr::create(int enable) {
    if (g_aiMgr == NULL) {
        new (Heaps::System) aiMgr();
    }
    if (g_aiMgr != NULL) {
        g_aiMgr->m_enable = enable;
        if (enable == 0) {
            lbl_27_data_47BF8 = -1;
            if (g_aiMgr->m_weaponMgr != NULL) {
                g_aiMgr->m_weaponMgr->reset();
            }
            if (g_aiMgr->m_enemyMgr != NULL) {
                g_aiMgr->m_enemyMgr->reset();
            }
            g_aiMgr->CrearWork();
        }
    }
    lbl_27_data_47BF8 = -1;
}

// Takes the common AI pac: the refer and system parameter tables and the common script part.
// HYPOTHESIS: owned = the manager frees the data when it is replaced (the caller passes 0).
void aiMgr::pacCmnRegist(void* data, int size, bool owned) {
    if (g_aiMgr != NULL && data != NULL) {
        gfArchive archive;
        archive.setFileImage(data, size, Heaps::Tmp);
        if (g_aiMgr->m_pacData != NULL && g_aiMgr->m_pacOwned) {
            if (g_aiMgr->m_pacData != NULL) {
                gfHeapManager::free(g_aiMgr->m_pacData);
                g_aiMgr->m_pacData = NULL;
            }
            g_aiMgr->m_pacOwned = false;
        }
        g_aiMgr->m_pacData = data;
        g_aiMgr->m_pacOwned = owned;
        aiMgr* mgr = g_aiMgr;
        mgr->m_referPar = static_cast<aiReferPar*>(archive.getData(0, Data_Type_Misc, 0, 0xFFFE));
        mgr->m_systemPar = archive.getData(0, Data_Type_Misc, 1, 0xFFFE);
        mgr->m_unk134 = archive.getData(2, Data_Type_Misc, 0, 0xFFFE);
        if (mgr->m_aiInput != NULL) {
            for (int i = 0; i < NumChrs; i++) {
                if (mgr->m_aiInput[i] != NULL) {
                    mgr->m_aiInput[i]->setCpuType(-1);
                }
            }
        }
    }
}

aiMgr::aiMgr() : gfTask("aiMgr", Category_AI, 5, 6, true), ftOutsideEventObserver(-1, 0) {
    g_aiMgr = this;
    m_stat = new (Heaps::System) aiStat[NumChrs + 1];
    m_weaponMgr = new (Heaps::System) aiWeaponMgr;
    m_enemyMgr = new (Heaps::System) aiEnemyMgr;
    CrearWork();
    m_jointLists = NULL;
    m_blocks = NULL;
    m_maxJointLists = 0x176;
    m_maxBlocks = 0x176;
    if (m_sendID <= -1) {
        soEventManageModule* module = &g_ftManager->m_eventManageModule;
        addObserverSubS16(module->getManageId(), *this, -1);
    }
    for (int i = 0; i < NumChrs; i++) {
        m_aiInput[i] = NULL;
        m_chrState[i] = -1;
    }
    for (int i = 0; i < NumPlayers; i++) {
        m_cpuTypeLock[i] = -1;
    }
    int i = 0;
    while (i < NumPlayers) {
        m_cpuRankLock[i++] = -1;
    }
    m_enable = 1;
    m_adventureMd = 0;
    m_flags = 0;
    m_pacOwned = 0;
    m_pacData = NULL;
    m_unk134 = NULL;
    m_referPar = NULL;
    m_systemPar = NULL;
    if (m_maxJointLists != 0 && m_maxBlocks != 0) {
        m_jointLists = new (Heaps::System) tag_AiClJointList[m_maxJointLists];
        m_blocks = new (Heaps::System) AiClBlock[m_maxBlocks];
    }
}

AiClBlock::AiClBlock() { }

tag_AiClJointList::tag_AiClJointList() { }

aiMgr::~aiMgr() {
    if (m_stat != NULL) {
        delete[] m_stat;
        m_stat = NULL;
    }
    if (m_weaponMgr != NULL) {
        delete m_weaponMgr;
        m_weaponMgr = NULL;
    }
    if (m_enemyMgr != NULL) {
        delete m_enemyMgr;
        m_enemyMgr = NULL;
    }
    if (m_jointLists != NULL) {
        delete[] m_jointLists;
        m_jointLists = NULL;
    }
    if (m_blocks != NULL) {
        delete[] m_blocks;
        m_blocks = NULL;
    }
    if (m_pacOwned == 1 && m_pacData != NULL) {
        gfHeapManager::free(m_pacData);
        m_pacData = NULL;
    }
    g_aiMgr = NULL;
}

bool aiMgr::isReady() {
    return lbl_27_data_47BF8 > 0;
}

bool aiMgr::isReadyUpdate() {
    return lbl_27_data_47BF8 >= 0;
}

void aiMgr::setEnable(int enable) {
    g_aiMgr->m_enable = enable;
    if (enable == 0) {
        lbl_27_data_47BF8 = -1;
        if (g_aiMgr->m_weaponMgr != NULL) {
            g_aiMgr->m_weaponMgr->reset();
        }
        if (g_aiMgr->m_enemyMgr != NULL) {
            g_aiMgr->m_enemyMgr->reset();
        }
        g_aiMgr->CrearWork();
    }
}

void aiMgr::CrearWork() {
    m_frame = 0;
    m_unkA4.m_idx = -1;
    int i = 0;
    while (i < NumDangerZones) {
        m_dangerAttr[i++] = 0;
    }
    m_numDangerZones = 0;
    int record = 0;
    while (record < 4) {
        m_unk104[record++].m_unk0 = 0;
    }
    m_unk344 = 1;
    m_unk35C = 0;
    m_unk35A = 0;
    m_unk358 = 0;
    m_numBlocks = 0;
    m_unk354 = 0;
    m_areaLeft = -99999.9f;
    m_areaBottom = -99999.9f;
    m_areaRight = 99999.9f;
    m_areaTop = 99999.9f;
    m_stageKind = 0;
    m_unk378 = 0;
    m_unk374 = 0;
    m_unk37C = 0.0f;
    m_ruleTime = 0;
    m_numTeams = 0;
    m_unk385 = 0;
    m_unk386 = 0;
    gfMemFill(m_work, 0, sizeof(m_work));
}

// Per frame, while a match is running: reads the stage area the CPUs stay inside (lowered for the stages whose floor
// kills: Jungle Japes, Norfair's magma, Brinstar's acid, Summit's water zones), refreshes the weapons, the floor blocks
// and every fighter's aiStat. The pieces are timed into g_aiMgrProcTime.
void aiMgr::processBegin() {
    ftManager* ftMgr;
    s64 start = OSGetTime();
    ftMgr = g_ftManager;
    Stage* stage;
    if (m_jointLists != NULL && m_enable && (stage = g_Stage) != NULL && (stage->unk40 == 3 || stage->unk40 == 4) &&
        ftMgr->isExistEntry())
    {
        if (stage != NULL) {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            if (melee != NULL) {
                switch (melee->m_meleeInitData.m_gameRule) {
                    case 1:
                        m_ruleTime = 0;
                        break;
                    case 0:
                    case 2:
                    default:
                        m_ruleTime = stage->getFrameRuleTime();
                        break;
                }
            }
            m_stageKind = stage->m_stageKind;
            CameraController* camera = CameraController::getInstance();
            m_areaLeft = camera->unk158;
            m_areaRight = camera->unk15C;
            m_areaTop = camera->unk160;
            m_areaBottom = camera->unk164;
            switch (m_stageKind) {
                case Stages::JungleJapes:
                    m_areaBottom = -40.0f;
                    break;
                case Stages::Norfair: {
                    Stage* st = g_Stage;
                    if (m_areaBottom < st->getMagmaHeight()) {
                        m_areaBottom = st->getMagmaHeight();
                    }
                    break;
                }
                case Stages::Brinstar: {
                    Stage* st = g_Stage;
                    if (m_areaBottom < st->getAcidHeight()) {
                        m_areaBottom = st->getAcidHeight();
                    }
                    break;
                }
                case Stages::Summit:
                    if (m_numDangerZones) {
                        aiDangerZone* zone = m_dangerZone;
                        int i;
                        bool found = false;
                        for (i = 0; i < 8; i++, zone++) {
                            if (m_dangerAttr[i]) {
                                if (!found || m_areaBottom > zone->m_maxY - 5.0f) {
                                    m_areaBottom = zone->m_maxY - 5.0f;
                                    found = true;
                                }
                            }
                        }
                    }
                    break;
            }
        } else {
            m_areaLeft = -99999.9f;
            m_areaBottom = -99999.9f;
            m_areaRight = 99999.9f;
            m_areaTop = 99999.9f;
        }
        m_unk374 = -999999;
        m_unk378 = 999999;
        m_unk37C = 0.0f;
        if (m_unk385) {
            m_unk385--;
        }
        m_unk386 = 0;
        m_weaponMgr->prepare();
        g_aiMgrProcTime[0] = OSGetTime() - start;
        start = OSGetTime();
        if (!update_cl_blocks()) {
            lbl_27_data_47BF8 = 0;
            // HYPOTHESIS: refreshes the aiStat of every fighter and its sub-character, averages their m_unkC4 into
            // m_unk37C and counts the distinct m_unkCC values (teams). The bytes have it written out in both branches.
            m_numTeams = 0;
            int teams[aiMgr::NumPlayers];
            int i;
            int count = 0;
            for (i = 0; i < aiMgr::NumPlayers; i++) {
                if (ftMgr->getEntryId(i) >= 0) {
                    m_stat[i].update(true);
                    (m_stat + aiMgr::NumPlayers)[i].update(true);
                    m_unk37C += m_stat[i].m_unkC4;
                    count++;
                    int j;
                    for (j = 0; j < m_numTeams; j++) {
                        if (teams[j] == m_stat[i].m_unkCC) {
                            break;
                        }
                    }
                    if (j >= m_numTeams) {
                        teams[j] = m_stat[i].m_unkCC;
                        m_numTeams++;
                    }
                }
            }
            if (count > 0) {
                m_unk37C /= count;
            }
        } else {
            g_aiMgrProcTime[1] = OSGetTime() - start;
            s64 t = OSGetTime();
            m_weaponMgr->update();
            m_enemyMgr->update();
            g_aiMgrProcTime[2] = OSGetTime() - t;
            start = OSGetTime();
            m_unkA4.m_idx = -1;
            int teams[aiMgr::NumPlayers];
            int i;
            int count;
            m_numTeams = count = 0;
            for (i = 0; i < aiMgr::NumPlayers; i++) {
                if (ftMgr->getEntryId(i) >= 0) {
                    m_stat[i].update(false);
                    (m_stat + aiMgr::NumPlayers)[i].update(false);
                    m_unk37C += m_stat[i].m_unkC4;
                    count++;
                    int j;
                    for (j = 0; j < m_numTeams; j++) {
                        if (teams[j] == m_stat[i].m_unkCC) {
                            break;
                        }
                    }
                    if (j >= m_numTeams) {
                        teams[j] = m_stat[i].m_unkCC;
                        m_numTeams++;
                    }
                }
            }
            if (count > 0) {
                m_unk37C /= count;
            }
            lbl_27_data_47BF8 = 1;
        }
    }
    m_frame++;
    g_aiMgrProcTime[3] = OSGetTime() - start;
}

void aiMgr::renderDebug() {
}

bool aiChkSegmentCross(const Vec2f* a, const Vec2f* b, const Vec2f* c, const Vec2f* d, Vec2f* cross);
bool aiChkJointCross(tag_AiClJointList* list, tag_AiClJointList* other, const Vec2f* min, const Vec2f* max);

inline clAABBox2D::clAABBox2D(const Vec2f& a, const Vec2f& b) {
    float minX = psMinInPlace(a.m_x, b.m_x);
    float minY = psMinInPlace(a.m_y, b.m_y);
    m_unk1 = minX;
    m_unk2 = minY;
    float maxX = psMaxInPlace(a.m_x, b.m_x);
    float maxY = psMaxInPlace(a.m_y, b.m_y);
    m_unk3 = maxX;
    m_unk4 = maxY;
}


// The squared distance between two points. HYPOTHESIS: an inline of the original as in gr_collision_manager.cpp (name from
// there): the difference vector is a local of the call, not a temporary of the caller.
static inline float vectorLengthSq(const Vec2f& a, const Vec2f& b) {
    Vec2f diff;
    diff.m_x = a.m_x - b.m_x;
    diff.m_y = a.m_y - b.m_y;
    return diff.lengthSq();
}

namespace nw4r {
namespace ut {
namespace {
// The float versions of the nw4r templates. HYPOTHESIS: from the fsel in update_cl_blocks (the templates compare and branch).
template <> inline float Min<float>(float t1, float t2) { return nw4r::math::FSelect(t1 - t2, t2, t1); }
template <> inline float Max<float>(float t1, float t2) { return nw4r::math::FSelect(t1 - t2, t1, t2); }
} // namespace
} // namespace ut
} // namespace nw4r

// Rebuilds the floor blocks from the lines of the stage collision: collects one work entry per run of linked floor
// lines, splits the entries at the danger zones and at the places that a stage needs, marks the hazards of the
// stage, and joins the entries that touch into m_blocks. Returns 0 while there is no usable block.
int aiMgr::update_cl_blocks() {
    // MATCH-ONLY: here and in the blocks below, the order of the declarations and the separate variables of the scan
    // (jointList, scan, lineIndex) and of the last loop (entry) give the original's registers.
    grCollisionJoint* joint;
    u32 numLines;
    u32 i;
    tag_AiClJointList* list;
    grCollisionLine** linePtr;
    // HYPOTHESIS: the work entry of one run of lines; the layout follows the original's 0x34-byte records.
    struct {
        Vec2f m_min;               // 0x00: the bounds
        Vec2f m_max;               // 0x08
        Vec2f m_left;              // 0x10: the ends of the walkable surface
        Vec2f m_right;             // 0x18
        u8 m_teamMask;             // 0x20: AiClBlock::m_teamMask
        u8 m_kind;                 // 0x21: 0 = no floor, 1 = level, 2 = slope, 3 = mixed
        u8 m_joined;               // 0x22: 1 = already part of another block
        u32 m_flags;               // 0x24: AiClBlock::m_flags
        tag_AiClJointList* m_list; // 0x28
        u32 m_id;                  // 0x2C: the id and line of the joint list of the previous update
        grCollisionLine* m_line;   // 0x30
    } *scan;
    tag_AiClJointList* jointList;
    u32 lineIndex;
    __typeof__(scan) works, work, other;
    // HYPOTHESIS: where a block was in the previous update.
    struct {
        Vec2f m_center;            // 0x0
        u32 m_key[2];              // 0x8: see AiClBlock::chk_key
    } *olds, *old;

    Stage* stage = g_Stage;
    __typeof__(works) entry;
    AiClBlock* block;
    int num;
    clAABBox2D box;
    works = static_cast<__typeof__(works)>(gfHeapManager::alloc(Heaps::Tmp, m_maxJointLists * sizeof(*works)));
    m_unk358 = m_unk35A = m_unk35C = 0;
    if (works == NULL) {
        return 0;
    }
    if (static_cast<u32>(m_unk344) > 0xF0000000) {
        m_unk344 = 1;
        m_unk354 = 0;
    } else {
        work = works;
        tag_AiClJointList* list = m_jointLists;
        for (i = 0; i < m_unk354; i++, list++, work++) {
            work->m_id = list->m_id;
            work->m_line = list->m_line;
        }
    }

    {
        jointList = m_jointLists;
        scan = works;
        u32 numJoints;
        int noLedgeL;
        int noLedgeR;
        u32 j;
        int pass;
        int c;
        bool found;
        int count;
        grCollisionLine** lines = static_cast<grCollisionLine**>(gfHeapManager::calloc(Heaps::Tmp, 0x500));
        for (pass = 0; pass < 2; pass++) {
            found = false;
            count = 0;
            if (lines != NULL) {
                // MATCH-ONLY: (0, ...) stands for an inline call of the original; without it the result is copied twice.
                Rect2D range = pass == 0 ? CameraController::getInstance()->m_unk158 : *(0, stage->getAIRange());
                switch (m_stageKind) {
                    case Stages::MushroomyKingdom: {
                        const Vec2f& b = Vec2f(range.m_right - 5.0f, 50.0f + range.m_up);
                        const Vec2f& a = Vec2f(range.m_left + 5.0f, range.m_down + 5.0f);
                        float minX = psMinInPlace(a.m_x, b.m_x);
                        float minY = psMinInPlace(a.m_y, b.m_y);
                        box.m_unk1 = minX;
                        box.m_unk2 = minY;
                        float maxX = psMaxInPlace(a.m_x, b.m_x);
                        float maxY = psMaxInPlace(a.m_y, b.m_y);
                        box.m_unk3 = maxX;
                        box.m_unk4 = maxY;
                        break;
                    }
                    default: {
                        const Vec2f& b = Vec2f(range.m_right - 5.0f, range.m_up - 5.0f);
                        const Vec2f& a = Vec2f(range.m_left + 5.0f, range.m_down + 5.0f);
                        float minX = psMinInPlace(a.m_x, b.m_x);
                        float minY = psMinInPlace(a.m_y, b.m_y);
                        box.m_unk1 = minX;
                        box.m_unk2 = minY;
                        float maxX = psMaxInPlace(a.m_x, b.m_x);
                        float maxY = psMaxInPlace(a.m_y, b.m_y);
                        box.m_unk3 = maxX;
                        box.m_unk4 = maxY;
                        break;
                    }
                }
                for (c = stage->getCollisionNum() - 1; c >= 0; c--) {
                    grCollision* coll = stage->getCollision(c);
                    if (coll != NULL && coll->m_isEnabled && box.checkIntersect1(coll->m_aabBox)) {
                        numJoints = coll->m_jointLen;
                        for (j = 0; j < numJoints; j++) {
                            joint = coll->getJoint(j);
                            if (joint->m_0x54_4 && box.checkIntersect1(joint->m_aabBox)) {
                                numLines = joint->m_lineLen;
                                if (numLines != 0 && numLines <= 0x100) {
                                    gfMemFill(lines, 0, numLines * 5);
                                    for (u32 k = 0; k < numLines; k++) {
                                        lines[k] = joint->getLine(k);
                                    }
                                    noLedgeL = joint->m_0x52 & 0x2000;
                                    noLedgeR = joint->m_0x52 & 0x4000;
                                    for (lineIndex = 0, linePtr = lines; lineIndex < numLines; linePtr++, lineIndex++) {
                                        grCollisionLine* line = *linePtr;
                                        bool right = false;
                                        if (line != NULL && (line->m_unkE & 0x10) && count < m_maxJointLists) {
                                            scan->m_min.m_x = scan->m_min.m_y = scan->m_max.m_x = scan->m_max.m_y = 0.0f;
                                            scan->m_kind = 0;
                                            const grCollisionJoint& flags = *joint;
                                            scan->m_flags = (flags.m_0x54_1 ? 1 : 0) | (joint->m_0x55_3 ? 0x1000 : 0) | (flags.m_0x55_4 ? 0x2000 : 0);
                                            scan->m_left = Vec2f(99999.9f, 99999.9f);
                                            scan->m_right = Vec2f(-99999.9f, 99999.9f);
                                            scan->m_joined = 0;
                                            scan->m_teamMask = 0;
                                            scan->m_list = jointList;
                                            jointList->m_collJoint = joint;
                                            jointList->m_collision = grCollisionHandle(&coll->m_index);
                                            jointList->m_next = NULL;
                                            jointList->m_line = line;
                                            const bool under = line->m_isUnder;
                                            const bool throughable = line->m_isThroughable;
                                            bool edit = line->m_isEdit;
                                            while (true) {
                                                if (!right || line != *linePtr) {
                                                    if (line->m_isUpper == true) {
                                                        scan->m_flags |= 4;
                                                    }
                                                    if (line->m_isLeft == true) {
                                                        scan->m_flags |= 8;
                                                    }
                                                    if (line->m_isRight == true) {
                                                        scan->m_flags |= 0x10;
                                                    }
                                                    if (line->m_isUnder == true) {
                                                        scan->m_flags |= 2;
                                                        if (line->m_isThroughable) {
                                                            scan->m_flags |= 0x20;
                                                        }
                                                        if (line->m_isEdit) {
                                                            scan->m_flags |= 0x20000;
                                                        }
                                                    }
                                                    switch (line->m_materialType) {
                                                        case grCollisionLine::Material_Damage1:
                                                        case grCollisionLine::Material_Damage2:
                                                        case grCollisionLine::Material_Damage3:
                                                            scan->m_flags |= 0x11000;
                                                            break;
                                                    }
                                                    grCollSegmentEx seg;
                                                    Vec2f min;
                                                    Vec2f max;
                                                    Vec2f left;
                                                    Vec2f rightEnd;
                                                    coll->getSegment(&seg, line, 0);
                                                    if (seg.m_segment.m_p0Pos.m_x <= seg.m_segment.m_p1Pos.m_x) {
                                                        min.m_x = seg.m_segment.m_p0Pos.m_x;
                                                        max.m_x = seg.m_segment.m_p1Pos.m_x;
                                                        left = seg.m_segment.m_p0Pos;
                                                        rightEnd = seg.m_segment.m_p1Pos;
                                                    } else {
                                                        min.m_x = seg.m_segment.m_p1Pos.m_x;
                                                        max.m_x = seg.m_segment.m_p0Pos.m_x;
                                                        rightEnd = seg.m_segment.m_p0Pos;
                                                        left = seg.m_segment.m_p1Pos;
                                                    }
                                                    if (seg.m_segment.m_p0Pos.m_y <= seg.m_segment.m_p1Pos.m_y) {
                                                        min.m_y = seg.m_segment.m_p0Pos.m_y;
                                                        max.m_y = seg.m_segment.m_p1Pos.m_y;
                                                    } else {
                                                        min.m_y = seg.m_segment.m_p1Pos.m_y;
                                                        max.m_y = seg.m_segment.m_p0Pos.m_y;
                                                    }
                                                    if (scan->m_kind == 0) {
                                                        scan->m_min = min;
                                                        scan->m_max = max;
                                                        scan->m_kind = 1;
                                                        if (line->m_isUnder == true) {
                                                            scan->m_kind = max.m_y - min.m_y < 0.01f ? 1 : 2;
                                                            scan->m_left = left;
                                                            scan->m_right = rightEnd;
                                                        }
                                                    } else {
                                                        if (scan->m_min.m_x > min.m_x) {
                                                            scan->m_min.m_x = min.m_x;
                                                        }
                                                        if (scan->m_min.m_y > min.m_y) {
                                                            scan->m_min.m_y = min.m_y;
                                                        }
                                                        if (scan->m_max.m_x < max.m_x) {
                                                            scan->m_max.m_x = max.m_x;
                                                        }
                                                        if (scan->m_max.m_y < max.m_y) {
                                                            scan->m_max.m_y = max.m_y;
                                                        }
                                                        if (line->m_isUnder == true) {
                                                            if (max.m_y - min.m_y < 0.01f) {
                                                                if (scan->m_kind == 1) {
                                                                    if (__fabsf(scan->m_min.m_y - max.m_y) >= 0.01f) {
                                                                        scan->m_kind = 3;
                                                                    }
                                                                } else {
                                                                    scan->m_kind = 3;
                                                                }
                                                            } else {
                                                                scan->m_kind = 3;
                                                            }
                                                            if (scan->m_left.m_x > left.m_x) {
                                                                scan->m_left = left;
                                                            }
                                                            if (scan->m_right.m_x < rightEnd.m_x) {
                                                                scan->m_right = rightEnd;
                                                            }
                                                        }
                                                    }
                                                }
                                                if (!right) {
                                                    jointList->m_leftLine = line;
                                                    line = coll->getLeftLine(line);
                                                } else {
                                                    jointList->m_rightLine = line;
                                                    line = coll->getRightLine(line);
                                                }
                                                if (line != NULL) {
                                                    if (line == *linePtr) {
                                                        line = NULL;
                                                    } else if (line->m_isUnder == true) {
                                                        if (!under || throughable != line->m_isThroughable || edit != line->m_isEdit) {
                                                            line = NULL;
                                                        }
                                                    } else if (under) {
                                                        line = NULL;
                                                    }
                                                    if (line != NULL) {
                                                        // Takes the line out of the jointList; a line of another run ends the walk.
                                                        bool taken;
                                                        u32 m;
                                                        grCollisionLine** it;
                                                        for (m = 0, it = lines; m < numLines; it++, m++) {
                                                            if (line == *it) {
                                                                lines[m] = NULL;
                                                                break;
                                                            }
                                                        }
                                                        taken = m < numLines ? true : false;
                                                        if (!taken) {
                                                            line = NULL;
                                                        }
                                                    }
                                                }
                                                if (line == NULL) {
                                                    if (right) {
                                                        break;
                                                    }
                                                    line = *linePtr;
                                                    right = true;
                                                }
                                            }
                                            if (!(scan->m_max.m_x - scan->m_min.m_x < 0.01f && scan->m_max.m_y - scan->m_min.m_y < 0.01f) &&
                                                !(scan->m_min.m_x >= box.m_unk3) && !(scan->m_max.m_x <= box.m_unk1) &&
                                                !(scan->m_min.m_y >= box.m_unk4) && !(scan->m_max.m_y <= box.m_unk2) &&
                                                (m_stageKind != Stages::MushroomyKingdom || (scan->m_flags & 0x2002) != 0x2000))
                                            {
                                                u32 m;
                                                for (m = 0; m < m_unk354; m++) {
                                                    if (works[m].m_line == jointList->m_line) {
                                                        break;
                                                    }
                                                }
                                                if (m < m_unk354) {
                                                    jointList->m_id = works[m].m_id;
                                                } else {
                                                    jointList->m_id = m_unk344;
                                                    m_unk344++;
                                                }
                                                if (!noLedgeL && jointList->m_leftLine->m_isHangR) {
                                                    scan->m_flags |= 0x40;
                                                }
                                                if (!noLedgeR && jointList->m_rightLine->m_isHangL) {
                                                    scan->m_flags |= 0x80;
                                                }
                                                if (scan->m_flags & 2) {
                                                    found = true;
                                                }
                                                count++;
                                                scan++;
                                                jointList++;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (found == true) {
                    break;
                }
            }
        }
        m_unk354 = count;
        if (lines != NULL) {
            gfHeapManager::free(lines);
        }
    }

    num = m_unk354;
    switch (m_stageKind) {
        case Stages::RumbleFalls: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 4) {
                    Vec2f size = work->m_max - work->m_min;
                    if (size.m_x > 12.0f) {
                        if (size.m_x > 45.0f && size.m_x < 55.0f && size.m_y < 30.0f) {
                            setDangerZone(&Vec2f(work->m_min.m_x - 2.0f, work->m_min.m_y - 30.0f),
                                          &Vec2f(2.0f + work->m_max.m_x, work->m_max.m_y - 10.0f), -1, true, 0xC);
                        } else if (size.m_x > 80.0f && size.m_y > 50.0f && work->m_min.m_x < -100.0f) {
                            setDangerZone(&Vec2f(2.0f + work->m_min.m_x, work->m_min.m_y - 30.0f),
                                          &Vec2f(work->m_max.m_x, 10.0f + work->m_max.m_y), -1, true, 0xC);
                        }
                        if (size.m_x > 38.0f && size.m_x < 40.0f && size.m_y > 12.0f) {
                            setDangerZone(&Vec2f(2.0f + work->m_min.m_x, work->m_min.m_y - 30.0f),
                                          &Vec2f(work->m_max.m_x - 2.0f, 10.0f + work->m_max.m_y), -1, true, 0xC);
                        } else {
                            setDangerZone(&Vec2f(2.0f + work->m_min.m_x, work->m_min.m_y - 30.0f),
                                          &Vec2f(work->m_max.m_x - 2.0f, work->m_max.m_y - 10.0f), -1, true, 0xC);
                        }
                    }
                }
            }
            break;
        }
    }

    if (m_numDangerZones) {
        // Cuts the floors at the sides of the dynamic zones; the second round takes only the pieces of the first one.
        __typeof__(works) firstNew;
        __typeof__(works) work;
        u32 first;
        int round;
        aiDangerZone* zone;
        u32 z;
        u32 end;
        int pieces;
        int c;
        __typeof__(works) prev;
        __typeof__(works) newWork;
        first = num;
        newWork = works + num;
        firstNew = newWork;
        for (round = 0; round < 2; round++) {
            end = num;
            zone = &m_dangerZone[8];
            for (z = 8; z < NumDangerZones; z++, zone++) {
                if (m_dangerAttr[z]) {
                    if (round == 0) {
                        work = works;
                        i = 0;
                    } else {
                        i = first;
                        work = firstNew;
                    }
                    for (; i < end; i++, work++) {
                        if (!(work->m_flags & 2) || work->m_max.m_x - work->m_min.m_x < 0.0001f) {
                            continue;
                        }
                        if (work->m_min.m_x >= 1.0f + zone->m_maxX || work->m_max.m_x <= zone->m_minX - 1.0f ||
                            work->m_min.m_y >= zone->m_maxY || work->m_max.m_y <= zone->m_minY)
                        {
                            continue;
                        }
                        if (work->m_min.m_x >= zone->m_minX - 1.0f && work->m_max.m_x <= 1.0f + zone->m_maxX) {
                            continue;
                        }
                        switch (work->m_kind) {
                            case 1:
                            case 2: {
                                Vec2f diff = work->m_right - work->m_left;
                                float end2;
                                float oldRight = work->m_right.m_x;
                                float cut;
                                if (zone->m_minX - 1.0f >= work->m_min.m_x && 1.0f + zone->m_maxX <= work->m_max.m_x) {
                                    pieces = 2;
                                    cut = zone->m_minX - 1.0f;
                                    end2 = 1.0f + zone->m_maxX;
                                } else {
                                    pieces = 1;
                                    if (zone->m_minX >= work->m_min.m_x) {
                                        cut = zone->m_minX - 1.0f;
                                    } else {
                                        cut = 1.0f + zone->m_maxX;
                                    }
                                    end2 = oldRight;
                                }
                                work->m_right.m_x = cut;
                                work->m_right.m_y = work->m_left.m_y + diff.m_y * ((cut - work->m_left.m_x) / diff.m_x);
                                work->m_min.m_x = work->m_left.m_x;
                                work->m_min.m_y = nw4r::ut::Min(work->m_left.m_y, work->m_right.m_y);
                                work->m_max.m_x = work->m_right.m_x;
                                work->m_max.m_y = nw4r::ut::Max(work->m_left.m_y, work->m_right.m_y);
                                work->m_flags |= 0x80400;
                                prev = work;
                                for (c = 0; c < pieces; c++) {
                                    if (num < m_maxJointLists) {
                                        *newWork = *work;
                                        newWork->m_left = prev->m_right;
                                        if (c == 0) {
                                            newWork->m_right.m_x = end2;
                                            newWork->m_right.m_y = work->m_left.m_y + diff.m_y * ((end2 - work->m_left.m_x) / diff.m_x);
                                        } else {
                                            newWork->m_right.m_x = oldRight;
                                            newWork->m_right.m_y = work->m_left.m_y + diff.m_y * ((oldRight - work->m_left.m_x) / diff.m_x);
                                        }
                                        newWork->m_min.m_x = newWork->m_left.m_x;
                                        newWork->m_min.m_y = nw4r::ut::Min(newWork->m_left.m_y, newWork->m_right.m_y);
                                        newWork->m_max.m_x = newWork->m_right.m_x;
                                        newWork->m_max.m_y = nw4r::ut::Max(newWork->m_left.m_y, newWork->m_right.m_y);
                                        newWork->m_flags |= 0x40400;
                                        if (c < pieces - 1) {
                                            newWork->m_flags |= 0x80000;
                                        }
                                        prev = newWork;
                                        newWork++;
                                        num++;
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    switch (m_stageKind) {
        case Stages::MushroomyKingdom: {
            // Sorts the solid floors into rows; a floor right below another one of its row is not used.
            s8 counts[9] = {0};
            __typeof__(works) rows[9][48];
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 0x2002) == 0x2002 && work->m_left.m_y > 20.0f) {
                    int row;
                    for (row = 0; row < 8; row++) {
                        if (work->m_left.m_y < 28.5f + 8.5f * row) {
                            break;
                        }
                    }
                    if (counts[row] < 48) {
                        rows[row][counts[row]++] = work;
                    }
                }
            }
            work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 0x2002) == 0x2002) {
                    int row;
                    for (row = 0; row < 9; row++) {
                        if (work->m_left.m_y < 20.0f + 8.5f * row) {
                            break;
                        }
                    }
                    if (row < 9) {
                        for (int k = 0; k < counts[row]; k++) {
                            other = rows[row][k];
                            if ((other->m_flags & 0x2000) == 0x2000) {
                                float dy = other->m_min.m_y - work->m_min.m_y;
                                if (!(dy < 1.0f) && !(dy > 11.0f)) {
                                    float dx = other->m_min.m_x - work->m_min.m_x;
                                    if (dx > -0.1f && dx < 0.1f) {
                                        work->m_flags &= ~2;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        case Stages::Builder: {
            // Cuts the floors where walls stand on them.
            __typeof__(works) newWork;
            u32 i;
            __typeof__(works) work;
            u32 end;
            int cuts;
            int j;
            int side;
            __typeof__(works) other;
            end = num;
            work = works;
            newWork = works + num;
            for (i = 0; i < end; i++, work++) {
                if (!(work->m_flags & 2)) {
                    continue;
                }
                switch (work->m_kind) {
                    case 1:
                    case 2: {
                        float xs[16];
                        cuts = 0;
                        Vec2f left = work->m_left;
                        Vec2f right = work->m_right;
                        Vec2f dir = right - left;
                        if (!(dir.m_x < 11.0f)) {
                            float slope = dir.m_y / dir.m_x;
                            left.m_x += 1.0f;
                            right.m_x -= 1.0f;
                            other = works;
                            for (j = 0; j < m_unk354; j++, other++) {
                                if (!(other->m_flags & 0x18)) {
                                    continue;
                                }
                                if (other->m_min.m_x < left.m_x && other->m_max.m_x > right.m_x &&
                                    other->m_min.m_y - 10.0f < work->m_min.m_y && other->m_max.m_y - 1.0f > work->m_max.m_y)
                                {
                                    break;
                                }
                                clSegment2D wall;
                                wall.m_p0Pos = other->m_min;
                                wall.m_p1Pos = other->m_max;
                                wall.m_p1Pos.m_x = other->m_min.m_x;
                                wall.m_p0Pos.m_y -= 10.0f;
                                wall.m_p1Pos.m_y -= 1.0f;
                                for (side = 0; side < 2; side++) {
                                    Vec2f cross;
                                    if (aiChkSegmentCross(&left, &right, &wall.m_p0Pos, &wall.m_p1Pos, &cross)) {
                                        int k;
                                        for (k = 0; k < cuts; k++) {
                                            if (nw4r::math::FAbs(xs[k] - cross.m_x) < 1.0f) {
                                                break;
                                            }
                                        }
                                        if (k < cuts) {
                                            continue;
                                        }
                                        cuts++;
                                        xs[k] = cross.m_x;
                                        if (cuts >= sizeof(xs) / sizeof(xs[0])) {
                                            break;
                                        }
                                    }
                                    wall.m_p0Pos.m_x = wall.m_p1Pos.m_x = other->m_max.m_x;
                                }
                                if (cuts >= sizeof(xs) / sizeof(xs[0])) {
                                    break;
                                }
                            }
                            if (j < m_unk354) {
                                work->m_flags &= ~2;
                            } else if (cuts > 0) {
                                left.m_x -= 1.0f;
                                right.m_x += 1.0f;
                                for (int a = 0; a < cuts - 1; a++) {
                                    for (int b = a + 1; b < cuts; b++) {
                                        if (xs[a] < xs[b]) {
                                            float t = xs[a];
                                            xs[a] = xs[b];
                                            xs[b] = t;
                                        }
                                    }
                                }
                                for (int k = 0; k < cuts; k++) {
                                    if (num >= m_maxJointLists) {
                                        break;
                                    }
                                    *newWork = *work;
                                    newWork->m_left.m_x = xs[k];
                                    newWork->m_left.m_y = left.m_y + slope * (xs[k] - left.m_x);
                                    newWork->m_right = right;
                                    newWork->m_min.m_x = newWork->m_left.m_x;
                                    newWork->m_max.m_x = newWork->m_right.m_x;
                                    if (newWork->m_left.m_y < newWork->m_right.m_y) {
                                        newWork->m_min.m_y = newWork->m_left.m_y;
                                        newWork->m_max.m_y = newWork->m_right.m_y;
                                    } else {
                                        newWork->m_min.m_y = newWork->m_right.m_y;
                                        newWork->m_max.m_y = newWork->m_left.m_y;
                                    }
                                    newWork->m_flags |= 0x40400;
                                    if (k > 0) {
                                        newWork->m_flags |= 0x80000;
                                    }
                                    right = newWork->m_left;
                                    num++;
                                    newWork++;
                                }
                                work->m_right = right;
                                work->m_min.m_x = work->m_left.m_x;
                                work->m_max.m_x = work->m_right.m_x;
                                if (work->m_left.m_y < work->m_right.m_y) {
                                    work->m_min.m_y = work->m_left.m_y;
                                    work->m_max.m_y = work->m_right.m_y;
                                } else {
                                    work->m_min.m_y = work->m_right.m_y;
                                    work->m_max.m_y = work->m_left.m_y;
                                }
                                work->m_flags |= 0x80400;
                            }
                        }
                        break;
                    }
                }
            }
            break;
        }
    }

    switch (m_stageKind) {
        case Stages::MushroomyKingdom:
        case Stages::MarioCircuit:
        case Stages::_75m:
        case Stages::FlatZone2:
        case Stages::MarioBros:
        case Stages::BridgeOfEldin:
        case Stages::Builder: {
            // Cuts the long floors into pieces of equal length.
            __typeof__(works) work;
            int cuts;
            int c;
            u32 end;
            __typeof__(works) newWork;
            end = num;
            work = works;
            newWork = works + num;
            for (i = 0; i < end; i++, work++) {
                if (!(work->m_flags & 2)) {
                    continue;
                }
                switch (work->m_kind) {
                    case 1:
                    case 2: {
                        Vec2f diff = work->m_right - work->m_left;
                        cuts = diff.length() / (m_stageKind == Stages::MarioBros ? 75.0f : 120.0f);
                        if (cuts >= 1) {
                            float rate = 1.0f / (cuts + 1);
                            diff *= rate;
                            work->m_right = work->m_left + diff;
                            work->m_min.m_x = work->m_left.m_x;
                            work->m_min.m_y = nw4r::ut::Min(work->m_left.m_y, work->m_right.m_y);
                            work->m_max.m_x = work->m_right.m_x;
                            work->m_max.m_y = nw4r::ut::Max(work->m_left.m_y, work->m_right.m_y);
                            work->m_flags |= 0x80400;
                            if (m_stageKind == Stages::BridgeOfEldin) {
                                work->m_flags |= 0x40000;
                            }
                            __typeof__(works) prev = work;
                            for (c = 0; c < cuts; c++) {
                                if (prev->m_right.m_x >= box.m_unk3) {
                                    break;
                                }
                                if (num < m_maxJointLists) {
                                    *newWork = *work;
                                    newWork->m_left = prev->m_right;
                                    newWork->m_right = newWork->m_left + diff;
                                    newWork->m_min.m_x = newWork->m_left.m_x;
                                    newWork->m_min.m_y = nw4r::ut::Min(newWork->m_left.m_y, newWork->m_right.m_y);
                                    newWork->m_max.m_x = newWork->m_right.m_x;
                                    newWork->m_max.m_y = nw4r::ut::Max(newWork->m_left.m_y, newWork->m_right.m_y);
                                    newWork->m_flags |= 0x40400;
                                    if (c < cuts - 1) {
                                        newWork->m_flags |= 0x80000;
                                    }
                                    prev = newWork;
                                    newWork++;
                                    num++;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            break;
        }
        case Stages::SpearPillar:
        case Stages::CastleSiege:
        case Stages::WarioWare: {
            // Takes the middle out of the wide floors (or the part that the micro-game asks for).
            stMadeinAiData* game = getMadeinAiData(false);
            __typeof__(works) work;
            int c;
            __typeof__(works) prev;
            u32 end;
            __typeof__(works) newWork;
            end = num;
            work = works;
            newWork = works + num;
            for (i = 0; i < end; i++, work++) {
                if (!(work->m_flags & 2)) {
                    continue;
                }
                switch (work->m_kind) {
                    case 1:
                    case 2: {
                        float cutL = -40.0f;
                        float cutR = 40.0f;
                        if (!(work->m_right.m_x - work->m_left.m_x < 120.0f)) {
                            if (game != NULL) {
                                switch (game->m_game) {
                                    case 1:
                                        cutL = game->m_single.m_x - 60.0f;
                                        cutR = 60.0f + game->m_single.m_x;
                                        break;
                                    case 2:
                                        cutL = game->m_single.m_x - 12.0f;
                                        cutR = 12.0f + game->m_single.m_x;
                                        break;
                                    case 3: {
                                        cutL = 15.0f + (game->m_single.m_x - 0.5f * game->m_single.m_z);
                                        cutR = (game->m_single.m_x + 0.5f * game->m_single.m_z) - 15.0f;
                                        break;
                                    }
                                }
                            } else {
                                switch (m_stageKind) {
                                    case Stages::CastleSiege:
                                        cutL = -55.0f;
                                        cutR = 55.0f;
                                        break;
                                    case Stages::WarioWare: {
                                        stMadeinAiData* next = getMadeinAiData(true);
                                        if (next != NULL && next->m_game == 3) {
                                            cutL = -14.0f;
                                            cutR = 14.0f;
                                        }
                                        break;
                                    }
                                }
                            }
                            float oldRight = work->m_right.m_x;
                            work->m_right.m_x = cutL;
                            work->m_min.m_x = work->m_left.m_x;
                            work->m_min.m_y = nw4r::ut::Min(work->m_left.m_y, work->m_right.m_y);
                            work->m_max.m_x = work->m_right.m_x;
                            work->m_max.m_y = nw4r::ut::Max(work->m_left.m_y, work->m_right.m_y);
                            work->m_flags |= 0x80400;
                            prev = work;
                            for (c = 0; c < 2; c++) {
                                if (num < m_maxJointLists) {
                                    *newWork = *work;
                                    newWork->m_left = prev->m_right;
                                    newWork->m_right.m_x = c == 0 ? cutR : oldRight;
                                    newWork->m_min.m_x = newWork->m_left.m_x;
                                    newWork->m_min.m_y = nw4r::ut::Min(newWork->m_left.m_y, newWork->m_right.m_y);
                                    newWork->m_max.m_x = newWork->m_right.m_x;
                                    newWork->m_max.m_y = nw4r::ut::Max(newWork->m_left.m_y, newWork->m_right.m_y);
                                    newWork->m_flags |= 0x40400;
                                    if (c < 1) {
                                        newWork->m_flags |= 0x80000;
                                    }
                                    prev = newWork;
                                    newWork++;
                                    num++;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            break;
        }
        case Stages::Norfair: {
            // Cuts the floors around the capsule.
            Stage* st = g_Stage;
            if (static_cast<u8>(st->getZoneState()) != 4) {
                Vec3f zonePos;
                st->getZonePos(&zonePos);
                __typeof__(works) work;
                int c;
                __typeof__(works) prev;
                u32 end;
                __typeof__(works) newWork;
                end = num;
                work = works;
                newWork = works + num;
                for (i = 0; i < end; i++, work++) {
                    if (!(work->m_flags & 2)) {
                        continue;
                    }
                    switch (work->m_kind) {
                        case 1:
                        case 2: {
                            float cutL = zonePos.m_x - 11.0f;
                            float cutR = 11.0f + zonePos.m_x;
                            if (!(work->m_right.m_x < cutL) && !(work->m_left.m_x > cutR)) {
                                float oldRight = work->m_right.m_x;
                                work->m_right.m_x = cutL;
                                work->m_min.m_x = work->m_left.m_x;
                                work->m_min.m_y = nw4r::ut::Min(work->m_left.m_y, work->m_right.m_y);
                                work->m_max.m_x = work->m_right.m_x;
                                work->m_max.m_y = nw4r::ut::Max(work->m_left.m_y, work->m_right.m_y);
                                work->m_flags |= 0x80400;
                                prev = work;
                                for (c = 0; c < 2; c++) {
                                    if (num < m_maxJointLists) {
                                        *newWork = *work;
                                        newWork->m_left = prev->m_right;
                                        newWork->m_right.m_x = c == 0 ? cutR : oldRight;
                                        newWork->m_min.m_x = newWork->m_left.m_x;
                                        newWork->m_min.m_y = nw4r::ut::Min(newWork->m_left.m_y, newWork->m_right.m_y);
                                        newWork->m_max.m_x = newWork->m_right.m_x;
                                        newWork->m_max.m_y = nw4r::ut::Max(newWork->m_left.m_y, newWork->m_right.m_y);
                                        newWork->m_flags |= 0x40400;
                                        if (c < 1) {
                                            newWork->m_flags |= 0x80000;
                                        }
                                        prev = newWork;
                                        newWork++;
                                        num++;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
            }
            break;
        }
        case Stages::ShadowMoses: {
            // Cuts the ground floor at the two towers.
            float cutL = -70.0f;
            float cutR = 70.0f;
            __typeof__(works) work;
            int c;
            __typeof__(works) prev;
            u32 end;
            __typeof__(works) newWork;
            end = num;
            work = works;
            newWork = works + num;
            for (i = 0; i < end; i++, work++) {
                if (!(work->m_flags & 2)) {
                    continue;
                }
                if (!(work->m_left.m_x > cutL - 10.0f) && !(work->m_right.m_x < 10.0f + cutR)) {
                    float oldRightX = work->m_right.m_x;
                    float oldRightY = work->m_right.m_y;
                    work->m_right.m_x = cutL;
                    work->m_right.m_y = work->m_min.m_y;
                    work->m_min.m_x = work->m_left.m_x;
                    work->m_max.m_x = work->m_right.m_x;
                    work->m_max.m_y = nw4r::ut::Max(work->m_left.m_y, work->m_right.m_y);
                    work->m_flags |= 0x80400;
                    prev = work;
                    for (c = 0; c < 2; c++) {
                        if (num < m_maxJointLists) {
                            *newWork = *work;
                            newWork->m_left = prev->m_right;
                            if (c == 0) {
                                newWork->m_right.m_x = cutR;
                                newWork->m_right.m_y = newWork->m_min.m_y;
                            } else {
                                newWork->m_right.m_x = oldRightX;
                                newWork->m_right.m_y = oldRightY;
                            }
                            newWork->m_min.m_x = newWork->m_left.m_x;
                            newWork->m_min.m_y = nw4r::ut::Min(newWork->m_left.m_y, newWork->m_right.m_y);
                            newWork->m_max.m_x = newWork->m_right.m_x;
                            newWork->m_max.m_y = nw4r::ut::Max(newWork->m_left.m_y, newWork->m_right.m_y);
                            newWork->m_flags |= 0x40400;
                            if (c < 1) {
                                newWork->m_flags |= 0x80000;
                            }
                            prev = newWork;
                            newWork++;
                            num++;
                        }
                    }
                }
            }
            break;
        }
    }

    // The hazards of each stage: 0x1000 = never go there, 0x800 = dangerous for the teams of m_teamMask.
    switch (m_stageKind) {
        case Stages::MushroomyKingdom: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_right.m_x < -40.0f) {
                    work->m_flags |= 0x1000;
                }
            }
            break;
        }
        case Stages::RumbleFalls: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_left.m_y < -50.0f && work->m_right.m_y < -50.0f) {
                    work->m_flags |= 0x1000;
                }
            }
            break;
        }
        case Stages::Norfair: {
            Stage* st = g_Stage;
            if (static_cast<u8>(st->getZoneState()) != 4) {
                Vec3f zonePos;
                st->getZonePos(&zonePos);
                __typeof__(works) work = works;
                for (i = 0; i < num; i++, work++) {
                    if ((work->m_flags & 2) && (zonePos.m_x < work->m_left.m_x || zonePos.m_x > work->m_right.m_x)) {
                        if (__fabsf(work->m_left.m_y - zonePos.m_y) < 10.0f &&
                            __fabsf(0.5f * (work->m_left.m_x + work->m_right.m_x) - zonePos.m_x) < 40.0f)
                        {
                            work->m_flags |= 0x800;
                            work->m_teamMask = 0xFF;
                        } else {
                            work->m_flags |= 0x1000;
                        }
                    }
                }
            }
            break;
        }
        case Stages::Brinstar: {
            float acid = 30.0f + g_Stage->getAcidHeight();
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_min.m_y < 40.0f && work->m_min.m_y < acid) {
                    if (work->m_min.m_y > acid - 22.0f) {
                        work->m_flags |= 0x800;
                        work->m_teamMask = 0xFF;
                    } else {
                        work->m_flags |= 0x1000;
                    }
                }
            }
            break;
        }
        case Stages::RainbowCruise: {
            CameraController* camera = CameraController::getInstance();
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 2) {
                    if (work->m_right.m_x < 35.0f + camera->unk158 || work->m_left.m_x > camera->unk15C - 35.0f ||
                        work->m_min.m_y < 30.0f + camera->unk164 || work->m_max.m_y > camera->unk160 - 50.0f)
                    {
                        work->m_flags |= 0x1000;
                    } else if (work->m_max.m_x - work->m_min.m_x < 12.0f && work->m_min.m_y < 50.0f) {
                        work->m_flags |= 0x800;
                        work->m_teamMask = 0xFF;
                    }
                }
            }
            break;
        }
        case Stages::WarioWare: {
            stMadeinAiData* game = getMadeinAiData(false);
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 2) {
                    if (game == NULL) {
                        stMadeinAiData* next = getMadeinAiData(true);
                        if (next != NULL && next->m_game == 3) {
                            if (work->m_right.m_x < 0.0f || work->m_left.m_x > 0.0f) {
                                work->m_flags |= 0x1000;
                            }
                        } else {
                            if ((work->m_left.m_x < -39.0f && work->m_right.m_x < -39.0f) ||
                                (work->m_left.m_x > 39.0f && work->m_right.m_x > 39.0f))
                            {
                                work->m_flags |= 0x1000;
                            }
                        }
                    } else {
                        switch (game->m_game) {
                            case 0:
                                if (game->m_single.m_flag0) {
                                    if (!game->m_single.m_flag2) {
                                        if (work->m_left.m_x < 0.0f) {
                                            work->m_flags |= 0x1000;
                                        }
                                    } else {
                                        if (work->m_right.m_x > 0.0f) {
                                            work->m_flags |= 0x1000;
                                        }
                                    }
                                }
                                break;
                            case 1:
                            {
                                float x = game->m_single.m_x;
                                if (work->m_left.m_x < x && work->m_right.m_x > x) {
                                    work->m_flags |= 0x1000;
                                }
                                break;
                            }
                            case 2:
                            {
                                float x = game->m_single.m_x;
                                if (work->m_right.m_x < x || work->m_left.m_x > x) {
                                    work->m_flags |= 0x1000;
                                }
                                break;
                            }
                            case 3:
                            {
                                float x = game->m_single.m_x;
                                if (work->m_right.m_x < x || work->m_left.m_x > x) {
                                    work->m_flags |= 0x1000;
                                }
                                break;
                            }
                            case 7:
                                if ((work->m_left.m_x < 0.0f && work->m_right.m_x < 0.0f) ||
                                    (work->m_left.m_x > 0.0f && work->m_right.m_x > 0.0f))
                                {
                                    work->m_flags |= 0x1000;
                                }
                                break;
                        }
                    }
                }
            }
            break;
        }
        case Stages::CastleSiege: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && (work->m_right.m_x < -54.0f || work->m_left.m_x > 54.0f) &&
                    (work->m_right.m_y > 1.0f || work->m_right.m_y < -1.0f))
                {
                    work->m_flags |= 0x1000;
                }
            }
            break;
        }
        case Stages::Corneria:
        case Stages::BigBlue: {
            CameraController* camera = CameraController::getInstance();
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 2) {
                    if (m_stageKind == Stages::BigBlue && work->m_right.m_x - work->m_left.m_x > 200.0f) {
                        work->m_flags &= ~2;
                    } else if (work->m_right.m_x < 80.0f + camera->unk158 || work->m_left.m_x > camera->unk15C - 80.0f ||
                               work->m_min.m_y < 30.0f + camera->unk164 || work->m_max.m_y > camera->unk160 - 50.0f)
                    {
                        work->m_flags |= 0x1000;
                    }
                }
            }
            break;
        }
        case Stages::Summit: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_right.m_x - work->m_left.m_x > 400.0f) {
                    work->m_flags &= ~2;
                }
            }
            break;
        }
        case Stages::_75m: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 2) {
                    if (work->m_left.m_y < 15.0f) {
                        work->m_flags &= ~2;
                    } else if (work->m_left.m_y > 150.0f) {
                        if (work->m_left.m_x < -100.0f || work->m_left.m_y > 160.0f) {
                            work->m_flags |= 0x1000;
                        } else {
                            work->m_flags |= 0x800;
                            work->m_teamMask = 0xFF;
                        }
                    }
                }
            }
            break;
        }
        case Stages::PokemonStadium2: {
            __typeof__(works) work;
            gfAreaManager* areaMgr = lbl_8059FF90;
            work = works;
            for (i = 0; i < num; i++, work++) {
                if (work->m_flags & 2) {
                    Vec3f center(0.5f * (work->m_min.m_x + work->m_max.m_x), 0.5f * (work->m_min.m_y + work->m_max.m_y), 0.0f);
                    if (areaMgr->testPosInclude(0x1B, center)) {
                        work->m_flags |= 0x4800;
                        work->m_teamMask = 0xFF;
                    }
                }
            }
            break;
        }
        case Stages::Onett: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_min.m_y > 0.5f && work->m_min.m_y < 1.5f &&
                    ((work->m_min.m_x < -88.0f && work->m_min.m_x > -90.0f) || (work->m_min.m_x > 44.0f && work->m_min.m_x < 46.0f)))
                {
                    work->m_flags &= ~2;
                }
            }
            // A car on the road.
            aiWeaponMgr* weaponMgr = g_aiMgr->m_weaponMgr;
            if (weaponMgr->search_gimmic(&Vec3f(0.0f, 0.0f, 0.0f), 10000.0f) > 0) {
                aiWeapon* weapon = weaponMgr->near_searched(&Vec3f(0.0f, 0.0f, 0.0f));
                CameraController* camera = CameraController::getInstance();
                if (weapon->m_pos.m_x > camera->unk158) {
                    work = works;
                    for (i = 0; i < num; i++, work++) {
                        if ((work->m_flags & 2) && work->m_min.m_y < 1.0f) {
                            work->m_flags |= 0x4800;
                            work->m_teamMask = 0xFF;
                        }
                    }
                }
            }
            break;
        }
        case Stages::PokemonStadium: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_min.m_y > 0.5f && work->m_min.m_y < 1.5f &&
                    work->m_min.m_x < -74.0f && work->m_min.m_x > -76.0f)
                {
                    work->m_flags &= ~2;
                }
            }
            break;
        }
        case Stages::MarioBros: {
            __typeof__(works) work = works;
            for (i = 0; i < num; i++, work++) {
                if ((work->m_flags & 2) && work->m_left.m_y > 30.0f && work->m_left.m_y < 40.0f &&
                    (work->m_left.m_x > 85.0f || work->m_right.m_x < -85.0f))
                {
                    work->m_flags |= 0x4800;
                    work->m_teamMask = 0xFF;
                }
            }
            break;
        }
    }

    // Clips the floors at the sides of the camera scan.
    {
        CameraController* camera = CameraController::getInstance();
        __typeof__(works) work = works;
        for (i = 0; i < num; i++, work++) {
            switch (work->m_kind) {
                case 1:
                    if (work->m_left.m_x < camera->unk158 && work->m_right.m_x > camera->unk158) {
                        work->m_left.m_x = work->m_min.m_x = camera->unk158;
                    }
                    if (work->m_left.m_x < camera->unk15C && work->m_right.m_x > camera->unk15C) {
                        work->m_right.m_x = work->m_max.m_x = camera->unk15C;
                    }
                    break;
                case 2:
                    if (work->m_left.m_x < camera->unk158 && work->m_right.m_x > camera->unk158) {
                        Vec2f diff = work->m_right - work->m_left;
                        work->m_left.m_x = camera->unk158;
                        work->m_left.m_y += (camera->unk158 - work->m_left.m_x) * (diff.m_y / diff.m_x);
                        work->m_min.m_x = work->m_left.m_x;
                        if (diff.m_y > 0.0f) {
                            work->m_min.m_y = work->m_left.m_y;
                        } else {
                            work->m_max.m_y = work->m_left.m_y;
                        }
                    }
                    if (work->m_left.m_x < camera->unk15C && work->m_right.m_x > camera->unk15C) {
                        Vec2f diff = work->m_left - work->m_right;
                        work->m_right.m_x = camera->unk15C;
                        work->m_right.m_y += (camera->unk15C - work->m_right.m_x) * (diff.m_y / diff.m_x);
                        work->m_max.m_x = work->m_right.m_x;
                        if (diff.m_y > 0.0f) {
                            work->m_min.m_y = work->m_right.m_y;
                        } else {
                            work->m_max.m_y = work->m_right.m_y;
                        }
                    }
                    break;
                case 3:
                    switch (m_stageKind) {
                        case Stages::Onett:
                            if (work->m_left.m_x < camera->unk158 && work->m_right.m_x > camera->unk158) {
                                work->m_left.m_x = work->m_min.m_x = camera->unk158;
                            }
                            if (work->m_left.m_x < camera->unk15C && work->m_right.m_x > camera->unk15C) {
                                work->m_right.m_x = work->m_max.m_x = camera->unk15C;
                            }
                            break;
                    }
                    break;
            }
        }
    }

    if (m_numDangerZones) {
        __typeof__(works) work;
        aiDangerZone* zone;
        u32 z;
        zone = m_dangerZone;
        for (z = 0; z < NumDangerZones; z++, zone++) {
            if (m_dangerAttr[z]) {
                work = works;
                for (i = 0; i < num; i++, work++) {
                    if ((work->m_flags & 2) && !(work->m_max.m_x < zone->m_minX) && !(work->m_min.m_x > zone->m_maxX) &&
                        !(work->m_max.m_y < zone->m_minY) && !(work->m_min.m_y > zone->m_maxY))
                    {
                        if (m_dangerAttr[z] & 8) {
                            work->m_flags |= 0x1000;
                        } else {
                            work->m_flags |= 0x800;
                        }
                        if (zone->m_team >= 0 && zone->m_team < 8) {
                            work->m_teamMask |= static_cast<u8>(~(1 << zone->m_team));
                        } else {
                            work->m_teamMask = 0xFF;
                        }
                    }
                }
            }
        }
    }

    // Joins the entries that touch into blocks; the move of a block since the last update becomes its speed.
    do {
        CameraController* camera;
        __typeof__(old) olds;
        int numOld;
        tag_AiClJointList* list;
        u32 j;
        __typeof__(works) other;
        tag_AiClJointList* l;
        int k;
        __typeof__(olds) old;
        numOld = m_numBlocks;
        olds = NULL;
        camera = CameraController::getInstance();
        if (m_numBlocks != 0) {
            olds = static_cast<__typeof__(olds)>(gfHeapManager::alloc(Heaps::Tmp, m_maxJointLists * sizeof(*olds)));
            if (olds == NULL) {
                break;
            }
            AiClBlock* block = m_blocks;
            __typeof__(olds) old = olds;
            for (i = 0; i < m_numBlocks; i++, block++, old++) {
                old->m_key[0] = block->m_joint->m_id;
                old->m_key[1] = block->m_unk48;
                old->m_center = (block->m_min + block->m_max) * 0.5f;
            }
        }
        m_numBlocks = 0;
        entry = works;
        for (i = 0; i < num; i++, entry++) {
            list = entry->m_list;
            if (entry->m_joined == 0 && (entry->m_flags & 0x1E) &&
                (!(entry->m_flags & 2) || !(entry->m_max.m_x - entry->m_min.m_x < 0.0001f)) && m_numBlocks < m_maxBlocks)
            {
                block = &m_blocks[m_numBlocks];
                block->m_joint = list;
                block->m_unk48 = list->m_id;
                if (i >= m_unk354) {
                    block->m_unk48 += i - m_unk354 + 1;
                }
                block->unk3F = entry->m_kind;
                block->m_teamMask = entry->m_teamMask;
                block->m_flags = entry->m_flags;
                block->m_box.m_unk1 = entry->m_min.m_x;
                block->m_box.m_unk2 = entry->m_min.m_y;
                block->m_box.m_unk3 = entry->m_max.m_x;
                block->m_box.m_unk4 = entry->m_max.m_y;
                block->m_edgeL = entry->m_left;
                block->m_edgeR = entry->m_right;
                block->m_top = entry->m_min.m_y;
                block->m_bottom = entry->m_max.m_y;
                block->m_via = NULL;
                if (entry->m_flags & 2) {
                    j = i + 1;
                    other = &works[j];
                    for (; j < m_unk354; j++, other++) {
                        if (other->m_joined != 0 || !(other->m_flags & 2) || (other->m_flags & 0x23020) != (entry->m_flags & 0x23020)) {
                            continue;
                        }
                        if (entry->m_flags & 0x800) {
                            if (!(other->m_flags & 0x800)) {
                                continue;
                            }
                            if (entry->m_teamMask == other->m_teamMask) {
                            } else {
                                continue;
                            }
                        } else if (other->m_flags & 0x800) {
                            continue;
                        }
                        switch (m_stageKind) {
                            case Stages::WarioWare:
                                continue;
                            case Stages::Skyworld:
                                if (block->m_box.m_unk3 + 0.5f < other->m_min.m_x || block->m_box.m_unk1 - 0.5f > other->m_max.m_x ||
                                    block->m_box.m_unk4 + 5.0f < other->m_min.m_y || block->m_box.m_unk2 - 5.0f > other->m_max.m_y)
                                {
                                    continue;
                                }
                                break;
                            case Stages::GreenGreens:
                                const bool a = entry->m_right.m_x - entry->m_left.m_x < 15.0f;
                                const bool b = other->m_right.m_x - other->m_left.m_x < 15.0f;
                                if (a != b) {
                                    continue;
                                }
                            default: {
                                if (block->m_box.m_unk3 + 0.5f < other->m_min.m_x || block->m_box.m_unk1 - 0.5f > other->m_max.m_x ||
                                    block->m_box.m_unk4 + 0.5f < other->m_min.m_y || block->m_box.m_unk2 - 0.5f > other->m_max.m_y)
                                {
                                    continue;
                                }
                                if (vectorLengthSq(block->m_edgeL, other->m_right) < 0.01f) {
                                    break;
                                }
                                if (vectorLengthSq(block->m_edgeR, other->m_left) < 0.01f) {
                                    break;
                                }
                                for (l = entry->m_list; l != NULL; l = l->m_next) {
                                    if (aiChkJointCross(l, other->m_list, &other->m_min, &other->m_max)) {
                                        break;
                                    }
                                }
                                if (l == NULL) {
                                    continue;
                                }
                                break;
                            }
                        }
                        list->m_next = other->m_list;
                        block->m_unk48 += list->m_next->m_id;
                        list = list->m_next;
                        other->m_joined = 1;
                        block->unk3F = 3;
                        block->m_flags |= other->m_flags;
                        if (block->m_box.m_unk1 > other->m_min.m_x) {
                            block->m_box.m_unk1 = other->m_min.m_x;
                        }
                        if (block->m_box.m_unk2 > other->m_min.m_y) {
                            block->m_box.m_unk2 = block->m_top = other->m_min.m_y;
                        }
                        if (block->m_box.m_unk3 < other->m_max.m_x) {
                            block->m_box.m_unk3 = other->m_max.m_x;
                        }
                        if (block->m_box.m_unk4 < other->m_max.m_y) {
                            block->m_box.m_unk4 = block->m_bottom = other->m_max.m_y;
                        }
                        if (block->m_edgeL.m_x > other->m_left.m_x) {
                            block->m_edgeL = other->m_left;
                        }
                        if (block->m_edgeR.m_x < other->m_right.m_x) {
                            block->m_edgeR = other->m_right;
                        }
                        j = i;
                        other = &works[i];
                    }
                    if ((block->m_box.m_unk1 < camera->unk158 && block->m_box.m_unk3 < camera->unk158) ||
                        (block->m_box.m_unk1 > camera->unk15C && block->m_box.m_unk3 > camera->unk15C) ||
                        (block->m_box.m_unk2 < camera->unk164 && block->m_box.m_unk4 < camera->unk164))
                    {
                        block->m_flags &= ~2;
                    }
                }
                old = olds;
                for (k = numOld; k > 0; k--, old++) {
                    if (block->chk_key(old->m_key) == true) {
                        break;
                    }
                }
                block->m_flags &= ~0x8000;
                if (k > 0) {
                    const Vec2f* move = &((block->m_min + block->m_max) * 0.5f - old->m_center);
                    block->m_unk10 = move->m_x;
                    block->m_unk14 = move->m_y;
                    if (move->m_x * move->m_x + move->m_y * move->m_y > 1e-07f) {
                        block->m_flags |= 0x8000;
                        switch (m_stageKind) {
                            case Stages::MushroomyKingdom:
                                if (block->m_unk14 > 0.3f && block->m_bottom > 60.0f) {
                                    block->m_flags |= 0x1000;
                                } else if (block->m_unk14 < -0.3f && block->m_top < 30.0f) {
                                    block->m_flags |= 0x1000;
                                }
                                break;
                        }
                    }
                } else {
                    const Vec2f* zero = &Vec2f(0.0f, 0.0f);
                    block->m_unk10 = zero->m_x;
                    block->m_unk14 = zero->m_y;
                }
                m_numBlocks++;
            }
        }
        if (olds != NULL) {
            gfHeapManager::free(olds);
        }
    } while (false);

    // Counts the blocks and looks for walls at their ends.
    {
        AiClBlock* block = m_blocks;
        CameraController* camera = CameraController::getInstance();
        for (i = 0; i < m_numBlocks; i++, block++) {
            if (block->m_flags & 2) {
                m_unk358++;
                if (block->m_flags & 0x1000) {
                    m_unk35C++;
                } else if (block->m_flags & 0x800) {
                    m_unk35A++;
                }
                if (block->m_edgeL.m_x <= 20.0f + camera->unk158) {
                    block->m_wallTopL = block->m_edgeL.m_y;
                } else {
                    AiClBlock* wall = chk_cl_cross2(&Vec2f(5.0f + block->m_edgeL.m_x, 1.0f + block->m_edgeL.m_y),
                                                    &Vec2f(block->m_edgeL.m_x - 1.0f, 1.0f + block->m_edgeL.m_y), 8, NULL, NULL);
                    if (wall == NULL) {
                        block->m_flags |= 0x100;
                        block->m_wallTopL = -99999.9f;
                    } else {
                        block->m_wallTopL = wall->m_box.m_unk4;
                    }
                }
                if (block->m_edgeR.m_x >= camera->unk15C - 20.0f) {
                    block->m_wallTopR = block->m_edgeR.m_y;
                } else {
                    AiClBlock* wall = chk_cl_cross2(&Vec2f(block->m_edgeR.m_x - 5.0f, 1.0f + block->m_edgeR.m_y),
                                                    &Vec2f(1.0f + block->m_edgeR.m_x, 1.0f + block->m_edgeR.m_y), 0x10, NULL, NULL);
                    if (wall == NULL) {
                        block->m_flags |= 0x200;
                        block->m_wallTopR = -99999.9f;
                    } else {
                        block->m_wallTopR = wall->m_box.m_unk4;
                    }
                }
            }
        }
    }
    if (works != NULL) {
        gfHeapManager::free(works);
    }
    for (i = 0; i < m_numBlocks; i++) {
        if (m_blocks[i].m_flags & 2) {
            return 1;
        }
    }
    return 0;
}

// The next line of a joint walk: left from m_line to m_leftLine, then right from m_line to m_rightLine, then NULL.
// HYPOTHESIS: an inline of the original (every branch ends in the same assignment).
static inline grCollisionLine* aiNextJointLine(tag_AiClJointList* list, grCollision* coll, grCollisionLine* l, bool& right) {
    if (!right) {
        if (l == list->m_leftLine) {
            if (list->m_line == list->m_rightLine) {
                return NULL;
            }
            grCollisionLine* next = coll->getRightLine(list->m_line);
            right = true;
            return next;
        }
        return coll->getLeftLine(l);
    }
    if (l == list->m_rightLine) {
        return NULL;
    }
    return coll->getRightLine(l);
}

// Whether a floor line of joint `list` that lies in the box min..max crosses a floor line of joint `other` (both
// lists walked as in aiNextJointLine). Lines that are nearly horizontal or vertical must lie inside the box.
// HYPOTHESIS: the name; update_cl_blocks calls it for every joint of a block against the joint of another block.
bool aiChkJointCross(tag_AiClJointList* list, tag_AiClJointList* other, const Vec2f* min, const Vec2f* max) {
    grCollisionLine* l = list->m_line;
    bool walkRight = false;
    if (!list->m_collision.isValid() || !other->m_collision.isValid()) {
        return false;
    }
    grCollision* coll = list->m_collision.getCollision();
    grCollision* otherColl = other->m_collision.getCollision();
    do {
        if (!l->m_isUnder) {
            continue;
        }
        grCollSegmentEx seg;
        Vec2f left;
        Vec2f right;
        coll->getSegment(&seg, l, 0);
        if (seg.m_segment.m_p0Pos.m_x <= seg.m_segment.m_p1Pos.m_x) {
            left = seg.m_segment.m_p0Pos;
            right = seg.m_segment.m_p1Pos;
        } else {
            right = seg.m_segment.m_p0Pos;
            left = seg.m_segment.m_p1Pos;
        }
        if (left.m_x > max->m_x || right.m_x < min->m_x) {
            continue;
        }
        if (left.m_y > max->m_y && right.m_y > max->m_y) {
            continue;
        }
        if (left.m_y < min->m_y && right.m_y < min->m_y) {
            continue;
        }
        if (__fabsf(left.m_y - right.m_y) < 0.01f) {
            if (left.m_y < min->m_y || left.m_y > max->m_y) {
                continue;
            }
        } else if (__fabsf(left.m_x - right.m_x) < 0.01f) {
            if (left.m_x < min->m_x || left.m_x > max->m_x) {
                continue;
            }
        }
        grCollisionLine* otherLine = other->m_line;
        bool otherRight = false;
        do {
            if (!otherLine->m_isUnder) {
                continue;
            }
            grCollSegmentEx otherSeg;
            Vec2f otherLeft;
            Vec2f otherRightEnd;
            otherColl->getSegment(&otherSeg, otherLine, 0);
            if (otherSeg.m_segment.m_p0Pos.m_x <= otherSeg.m_segment.m_p1Pos.m_x) {
                otherLeft = otherSeg.m_segment.m_p0Pos;
                otherRightEnd = otherSeg.m_segment.m_p1Pos;
            } else {
                otherRightEnd = otherSeg.m_segment.m_p0Pos;
                otherLeft = otherSeg.m_segment.m_p1Pos;
            }
            if (left.m_x > otherRightEnd.m_x || right.m_x < otherLeft.m_x) {
                continue;
            }
            if (aiChkSegmentCross(&left, &right, &otherLeft, &otherRightEnd, NULL) == true) {
                return true;
            }
        } while ((otherLine = aiNextJointLine(other, otherColl, otherLine, otherRight)) != NULL);
    } while ((l = aiNextJointLine(list, coll, l, walkRight)) != NULL);
    return false;
}

bool aiMgr::chk_cl_cross(Vec2f* from, Vec2f* to, u32 mask, Vec2f* hitPos, AiClBlock* ignore) {
    return chk_cl_cross2(from, to, mask, hitPos, ignore) != NULL;
}

// The block whose lines the segment from -> to crosses (the crossing nearest to the origin goes to hitPos when given;
// without hitPos the first block found is returned). mask selects the directions that are tested: 2 down, 4 up, 8 left,
// 0x10 right; a vertical movement also tests the side lines and a horizontal one the ceilings.
AiClBlock* aiMgr::chk_cl_cross2(Vec2f* from, Vec2f* to, u32 mask, Vec2f* hitPos, AiClBlock* ignore) {
    Vec2f dir = *to - *from;
    u32 down;
    u32 up;
    u32 left;
    u32 right;
    int i;
    AiClBlock* block = m_blocks;
    float bestDist = 9999980000.0f;
    // MATCH-ONLY: a word whose bits are narrowed to a byte at most steps.
    u32 dirs = 0;
    AiClBlock* best = NULL;
    if (dir.m_y < 0.0f) {
        dirs |= 2;
    }
    if (dir.m_y > 0.0f) {
        dirs = static_cast<u8>(dirs | 4);
    }
    if (dir.m_x < 0.0f) {
        dirs = static_cast<u8>(dirs | 8);
    }
    if (dir.m_x > 0.0f) {
        dirs = static_cast<u8>(dirs | 0x10);
    }
    dirs &= mask;
    if ((dirs & 2) || (dirs & 4)) {
        dirs = static_cast<u8>(dirs | 0x18);
    } else if (dirs & 0x18) {
        dirs = static_cast<u8>(dirs | 4);
    }
    Vec2f min;
    Vec2f max;
    if (from->m_x < to->m_x) {
        min.m_x = from->m_x;
        max.m_x = to->m_x;
    } else {
        min.m_x = to->m_x;
        max.m_x = from->m_x;
    }
    if (from->m_y < to->m_y) {
        min.m_y = from->m_y;
        max.m_y = to->m_y;
    } else {
        min.m_y = to->m_y;
        max.m_y = from->m_y;
    }
    down = dirs & 2;
    up = dirs & 4;
    left = dirs & 8;
    right = dirs & 0x10;
    for (i = 0; i < m_numBlocks; i++, block++) {
        if (block == ignore || (block->m_flags & static_cast<u8>(dirs)) == 0) {
            continue;
        }
        tag_AiClJointList* list = block->m_joint;
        if (max.m_x < block->m_box.m_unk1 || min.m_x > block->m_box.m_unk3 || max.m_y < block->m_box.m_unk2 ||
            min.m_y > block->m_box.m_unk4)
        {
            continue;
        }
        for (; list != NULL; list = list->m_next) {
            grCollisionLine* l = list->m_line;
            bool walkRight = false;
            if (list->m_collision.isValid()) {
                grCollision* coll = list->m_collision.getCollision();
                for (; l != NULL; l = aiNextJointLine(list, coll, l, walkRight)) {
                    if ((down && l->m_isUnder) || (up && l->m_isUpper && !l->m_isThroughable) || (left && l->m_isLeft) ||
                        (right && l->m_isRight))
                    {
                        grCollSegmentEx seg;
                        Vec2f cross;
                        coll->getSegment(&seg, l, 0);
                        if (aiChkSegmentCross(from, to, &seg.m_segment.m_p0Pos, &seg.m_segment.m_p1Pos, &cross) == true) {
                            if (hitPos == NULL) {
                                return block;
                            }
                            float dist = cross.m_x * cross.m_x + cross.m_y * cross.m_y;
                            if (bestDist > dist) {
                                hitPos->m_x = cross.m_x;
                                bestDist = dist;
                                best = block;
                                hitPos->m_y = cross.m_y;
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

// Whether the segments a-b and c-d cross; the crossing point goes to cross when given.
// HYPOTHESIS: the name; a free function of the unit (the callers pass the points in r3-r6, no aiMgr).
bool aiChkSegmentCross(const Vec2f* a, const Vec2f* b, const Vec2f* c, const Vec2f* d, Vec2f* cross) {
    float det = (c->m_x - d->m_x) * (a->m_y - b->m_y) - (a->m_x - b->m_x) * (c->m_y - d->m_y);
    float num = (a->m_x - b->m_x) * (d->m_y - b->m_y) - (d->m_x - b->m_x) * (a->m_y - b->m_y);
    if (__fabsf(det) < 1e-05f) {
        return false;
    }
    float t = num / det;
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    float s;
    if (a->m_x != b->m_x) {
        s = (t * (c->m_x - d->m_x) + (d->m_x - b->m_x)) / (a->m_x - b->m_x);
    } else {
        s = (t * (c->m_y - d->m_y) + (d->m_y - b->m_y)) / (a->m_y - b->m_y);
    }
    if (s < 0.0f || s > 1.0f) {
        return false;
    }
    if (cross != NULL) {
        cross->m_x = a->m_x * s + b->m_x * (1.0f - s);
        cross->m_y = a->m_y * s + b->m_y * (1.0f - s);
    }
    return true;
}

#include <nw4r/ut/ut_algorithm.h>
// TODO: clean up, give variables real names
namespace jj_1ED054 {
extern "C" void* getAIRange__5StageFv(void* self) {
    return reinterpret_cast<u8*>(self) + 0x68;
}
}

// The highest usable floor block under pos (its surface at pos's x) goes to block; with block NULL the first one found
// ends the search. Blocks whose lowest point lies under f1 are skipped. unk1 (an AiClBlock**) additionally gets the block
// that is nearest to pos by a score that prefers blocks below, usable edges and harmless blocks for the team.
// HYPOTHESIS: the meaning of the scores and of f3 (a vertical speed: a falling CPU avoids the blocks above).
u32 aiMgr::get_under_floor(Vec3f* pos, AiClBlock** block, void* unk1, int team, float f1, float f2, float f3) {
    AiClBlock** nearest = static_cast<AiClBlock**>(unk1);
    AiClBlock* best = NULL;
    float bestY = -999999.9f;
    float bestScore = -1.0f;
    int i;
    AiClBlock* cur = m_blocks;
    for (i = 0; i < m_numBlocks; i++, cur++) {
        if (!(cur->m_flags & 2)) {
            continue;
        }
        if (nearest != NULL) {
            bool blocked = false;
            Vec2f edge;
            if (pos->m_x < cur->m_edgeL.m_x) {
                edge = cur->m_edgeL;
                edge.m_x -= 1.0f;
            } else if (pos->m_x > cur->m_edgeR.m_x) {
                edge = cur->m_edgeR;
                edge.m_x += 1.0f;
            } else if (pos->m_x < 0.5f * (cur->m_edgeL.m_x + cur->m_edgeR.m_x)) {
                edge = cur->m_edgeL;
                edge.m_x -= 1.0f;
            } else {
                edge = cur->m_edgeR;
                edge.m_x += 1.0f;
            }
            if (edge.m_y > pos->m_y) {
                edge.m_y -= 0.5f;
                if (chk_cl_cross(&Vec2f(pos->m_x, pos->m_y), &edge, 0xFF, NULL, NULL)) {
                    blocked = true;
                }
            }
            edge.m_x -= pos->m_x;
            edge.m_y -= pos->m_y;
            float score = edge.m_x * edge.m_x + edge.m_y * edge.m_y;
            if (edge.m_y > 0.0f) {
                if (cur->m_flags & 0x1000) {
                    score += 2.0f * (edge.m_y * edge.m_y);
                } else if (cur->chk_fl_danger(team)) {
                    score += 1.5f * (edge.m_y * edge.m_y);
                } else {
                    score += 1.2f * (edge.m_y * edge.m_y);
                }
                if (f3 < -0.5f) {
                    score += 100.0f;
                }
            } else {
                if (cur->m_flags & 0x1000) {
                    score += 5.0f * (edge.m_y * edge.m_y);
                } else if (cur->chk_fl_danger(team)) {
                    score += 2.5f * (edge.m_y * edge.m_y);
                }
            }
            if (blocked) {
                if (edge.m_x > 0.0f) {
                    if (!(cur->m_flags & 0x40)) {
                        score *= 225.0f;
                    } else {
                        score *= 100.0f;
                    }
                } else {
                    if (!(cur->m_flags & 0x80)) {
                        score *= 225.0f;
                    } else {
                        score *= 100.0f;
                    }
                }
            } else if (pos->m_x < cur->m_edgeL.m_x) {
                if (nw4r::ut::Abs(edge.m_y) > 1.0f) {
                    score += nw4r::ut::Abs(edge.m_x) / nw4r::ut::Abs(edge.m_y);
                } else {
                    score += nw4r::ut::Abs(edge.m_x);
                }
                if (!(cur->m_flags & 0x40)) {
                    score *= 25.0f;
                }
            } else if (pos->m_x > cur->m_edgeR.m_x) {
                if (nw4r::ut::Abs(edge.m_y) > 1.0f) {
                    score += nw4r::ut::Abs(edge.m_x) / nw4r::ut::Abs(edge.m_y);
                } else {
                    score += nw4r::ut::Abs(edge.m_x);
                }
                if (!(cur->m_flags & 0x80)) {
                    score *= 25.0f;
                }
            } else if (edge.m_y > 0.0f) {
                if (edge.m_x > 0.0f) {
                    if (!(cur->m_flags & 0x40)) {
                        score *= 36.0f;
                    }
                } else {
                    if (!(cur->m_flags & 0x80)) {
                        score *= 36.0f;
                    }
                }
            }
            if ((cur->m_flags & 0x20000) && cur->m_unk14 < -0.8f) {
                score += 1000000.0f;
            }
            if (bestScore < -0.5f || bestScore > score) {
                bestScore = score;
                *nearest = cur;
            }
        }
        if (pos->m_x < cur->m_edgeL.m_x || pos->m_x > cur->m_edgeR.m_x || pos->m_y < cur->m_top || cur->m_bottom < f1) {
            continue;
        }
        if ((cur->m_flags & 0x20000) && cur->m_unk14 < -0.8f) {
            continue;
        }
        float y;
        if (cur->unk3F == 3) {
            for (tag_AiClJointList* list = cur->m_joint; list != NULL; list = list->m_next) {
                grCollision* coll;
                grCollisionLine* l = list->m_line;
                bool walkRight = false;
                if (list->m_collision.isValid()) {
                    coll = list->m_collision.getCollision();
                    do {
                        if (l->m_isUnder) {
                            grCollSegmentEx seg;
                            Vec2f left;
                            Vec2f right;
                            coll->getSegment(&seg, l, 0);
                            if (seg.m_segment.m_p0Pos.m_x <= seg.m_segment.m_p1Pos.m_x) {
                                left = seg.m_segment.m_p0Pos;
                                right = seg.m_segment.m_p1Pos;
                            } else {
                                right = seg.m_segment.m_p0Pos;
                                left = seg.m_segment.m_p1Pos;
                            }
                            if (!(pos->m_x < left.m_x) && !(pos->m_x > right.m_x)) {
                                float width = right.m_x - left.m_x;
                                if (!(width < 0.0001f)) {
                                    y = left.m_y + (pos->m_x - left.m_x) / width * (right.m_y - left.m_y);
                                    if (!(pos->m_y < y)) {
                                        if (block == NULL) {
                                            return true;
                                        }
                                        if (bestY < y) {
                                            bestY = y;
                                            best = cur;
                                        }
                                    }
                                }
                            }
                        }
                    } while ((l = aiNextJointLine(list, coll, l, walkRight)) != NULL);
                }
            }
            continue;
        }
        switch (cur->unk3F) {
            case 1:
                y = cur->m_top;
                break;
            case 2: {
                float dx = pos->m_x - cur->m_edgeL.m_x;
                y = cur->m_edgeL.m_y + dx / (cur->m_edgeR.m_x - cur->m_edgeL.m_x) * (cur->m_edgeR.m_y - cur->m_edgeL.m_y);
                if (pos->m_y < y) {
                    continue;
                }
                break;
            }
        }
        if (block == NULL) {
            return true;
        }
        if (bestY < y) {
            bestY = y;
            best = cur;
        }
    }
    if (block != NULL) {
        *block = best;
    }
    return best != NULL;
}

// The floor block the CPU of input (stat = its aiStat) lands on best: blocks above it or out of reach of its jump are
// skipped, the others are scored by their distance to it and to the opponents, whether an opponent stands on the block or
// in between, the way both move, and the hazards. HYPOTHESIS: the meaning of the scores.
AiClBlock* aiMgr::get_safe_floor(aiInput* input, aiStat* stat) {
    // MATCH-ONLY: the declaration order follows the saved registers of the original.
    int j;
    AiClBlock* best = NULL;
    int i;
    AiClBlock* block = m_blocks;
    int enemies;
    float bestScore = -10000000.0f;
    float high = aiParam::get_jump_high((aiJumpPar*)&input->m_par, stat);
    float slope = aiParam::get_jump_length((aiJumpPar*)&input->m_par, stat) / high;
    for (i = 0; i < m_numBlocks; i++, block++) {
        float score = 0.0f;
        if (!(block->m_flags & 2) || (block->m_flags & 0x10000)) {
            continue;
        }
        Vec2f pos;
        if (stat->m_pos.m_x < block->m_edgeL.m_x) {
            pos = block->m_edgeL;
        } else if (stat->m_pos.m_x > block->m_edgeR.m_x) {
            pos = block->m_edgeR;
        } else {
            pos = stat->m_speed.m_x < 0.0f ? block->m_edgeL : block->m_edgeR;
        }
        if (stat->m_pos.m_y < pos.m_y) {
            continue;
        }
        Vec2f diff(pos.m_x - stat->m_pos.m_x, pos.m_y - stat->m_pos.m_y);
        if ((stat->m_pos.m_x < block->m_edgeL.m_x || stat->m_pos.m_x > block->m_edgeR.m_x) &&
            nw4r::math::FAbs(diff.m_x) > slope * nw4r::math::FAbs(diff.m_y))
        {
            continue;
        }
        float dist = diff.length();
        if (dist < 200.0f) {
            score += 0.5f * (200.0f - dist);
        }
        if (diff.m_x * stat->m_speed.m_x > 0.0f) {
            score += 30.0f;
        }
        enemies = 0;
        for (j = 0; j < NumPlayers; j++) {
            aiChrIdx idx(j);
                aiStat* other = get_aiStat(&idx);
            if (j == input->m_chrIdx.m_idx || (other->m_flags & 0x8000) || other->m_situation == 15 || other->m_unkCC == stat->m_unkCC) {
                continue;
            }
            enemies++;
        }
        if (enemies > 0) {
            for (j = 0; j < NumPlayers; j++) {
                aiChrIdx idx(j);
                aiStat* other = get_aiStat(&idx);
                if (j == input->m_chrIdx.m_idx || (other->m_flags & 0x8000) || other->m_situation == 15 || other->m_unkCC == stat->m_unkCC) {
                    continue;
                }
                Vec2f edge;
                if (other->m_pos.m_x < block->m_edgeL.m_x) {
                    edge = block->m_edgeR;
                } else if (other->m_pos.m_x > block->m_edgeR.m_x) {
                    edge = block->m_edgeL;
                } else {
                    float mid = 0.5f * (block->m_edgeL.m_x + block->m_edgeR.m_x) - other->m_pos.m_x;
                    if (nw4r::math::FAbs(other->m_speed.m_x) < 0.8f || nw4r::math::FAbs(mid) > 40.0f) {
                        edge.m_x = (mid < 0.0f ? block->m_edgeL : block->m_edgeR).m_x;
                        edge.m_y = (mid < 0.0f ? block->m_edgeL : block->m_edgeR).m_y;
                    } else {
                        edge = other->m_speed.m_x > 0.0f ? block->m_edgeL : block->m_edgeR;
                    }
                }
                Vec2f away;
                away.m_x = edge.m_x - other->m_pos.m_x;
                away.m_y = edge.m_y - other->m_pos.m_y;
                float awayDist = away.length();
                float bonus = 0.0f;
                bonus += awayDist < 200.0f ? awayDist : 200.0f;
                bonus += nw4r::math::FAbs(away.m_x) < 200.0f ? 0.5f * nw4r::math::FAbs(away.m_x) : 100.0f;
                score += 1.5f * bonus;
                if (away.m_x * other->m_speed.m_x > 0.0f) {
                    score += -30.0f;
                }
                if (block == other->m_floor) {
                    score += -100.0f;
                }
                float dx = edge.m_x - stat->m_pos.m_x;
                if (away.m_x * dx > 0.0f && nw4r::math::FAbs(dx) > nw4r::math::FAbs(away.m_x)) {
                    float height = aiParam::get_height(&aiChrIdx(j));
                    // MATCH-ONLY: only the distance test below uses the result of this block; the original still stores the way.
                    Vec2f toOther(other->m_pos.m_x - stat->m_pos.m_x, other->m_pos.m_y + height - stat->m_pos.m_y);
                    if (away.m_x > slope * nw4r::math::FAbs(away.m_y)) {
                        score += -300.0f;
                    }
                }
                away = Vec2f(edge.m_x - stat->m_pos.m_x, edge.m_y - stat->m_pos.m_y);
                float edgeDist = away.length();
                if (edgeDist < 200.0f) {
                    score += 0.5f * (200.0f - edgeDist);
                }
                if (away.m_x * stat->m_speed.m_x > 0.0f) {
                    score += 30.0f;
                }
            }
        }
        if (block->m_flags & 0x1000) {
            score += -600.0f * (enemies + 1);
        } else if (block->chk_fl_danger(stat->m_team)) {
            score += -400.0f * (enemies + 1);
        }
        if (bestScore < score) {
            bestScore = score;
            best = block;
        }
    }
    return best;
}

AiClBlock* aiMgr::search_blk(grCollision* collision, grCollisionJoint* joint, grCollisionLine* line) {
    AiClBlock* block = m_blocks;
    for (int i = 0; i < m_numBlocks; i++, block++) {
        for (tag_AiClJointList* list = block->m_joint; list != NULL; list = list->m_next) {
            if (list->m_collision.isValid()) {
                grCollision* coll = list->m_collision.getCollision();
                if (coll == collision && list->m_collJoint == joint) {
                    bool right = false;
                    for (grCollisionLine* l = list->m_line; l != NULL;) {
                        if (l == line) {
                            return block;
                        }
                        l = aiNextJointLine(list, coll, l, right);
                    }
                }
            }
        }
    }
    return NULL;
}

AiClBlock* aiMgr::search_blk1(u32* key) {
    if (key[0] != 0) {
        AiClBlock* block = m_blocks;
        for (int count = m_numBlocks; count > 0; count--) {
            if (block->chk_key(key) == true) {
                return block;
            }
            block++;
        }
    }
    return NULL;
}

AiClBlock* aiMgr::get_via_blk(AiClBlock* from, int goal, float x, Vec2f* points, int numPoints, int bestOut, float f1, float f2, float distWeight) {
    return get_via_blk_team(from, goal, x, -1, points, numPoints, bestOut, f1, f2, distWeight);
}

// HYPOTHESIS: an inline of the original: the difference vector is a temporary of the call, not a local of the caller.
static inline float aiDistance(Vec2f* from, Vec2f* to) {
    Vec2f disp;
    from->sub(to, &disp);
    return disp.length();
}

// The first block to walk to from `from` towards goal (a random usable block when goal is 0): every block that
// chk_goto_blk accepts is scored by its distance to goal plus distWeight times its distances to the given points and
// the penalties for the hazard, dangerous and pass-through blocks. A reachable block next to goal is taken at once.
// Without bestOut only reachable blocks are kept; with it the lowest-scored block of all is also written to bestOut.
// Returns from when nothing better is found or the tables cannot be allocated.
// HYPOTHESIS: goal and bestOut are ints in the original's signature (the map's mangled name); the callers pass a
// block and the address of an AiClBlock* in them.
AiClBlock* aiMgr::get_via_blk_team(AiClBlock* from, int goal, float x, int team, Vec2f* points, int numPoints, int bestOut, float f1, float f2, float distWeight) {
    int teamBit;
    Vec2f* point;
    AiClBlock** candidate;
    float* candidateDist;
    int n;
    Vec2f* candidatePoint;
    AiClBlock** block;
    float* dist;
    Vec2f* goalPoint;
    int i;
    AiClBlock** blocks = (AiClBlock**)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(AiClBlock*));
    float* dists = (float*)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(float));
    Vec2f* goalPoints = (Vec2f*)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(Vec2f));
    if (blocks == NULL || dists == NULL || goalPoints == NULL) {
        if (blocks != NULL) {
            gfHeapManager::free(blocks);
        }
        if (dists != NULL) {
            gfHeapManager::free(dists);
        }
        if (goalPoints != NULL) {
            gfHeapManager::free(goalPoints);
        }
        return from;
    }
    if (goal == 0) {
        goal = (int)get_random_block(from, team);
    }
    get_blk_goal_dist(blocks, goalPoints, dists, (AiClBlock*)goal);
    if (bestOut == 0) {
        block = blocks;
        dist = dists;
        for (i = 0; i < m_numBlocks; i++, block++, dist++) {
            bool reachable = false;
            if (*block == NULL) {
                continue;
            }
            if (*block != from) {
                reachable = chk_goto_blk(from, *block, x, f1, f2, team);
            }
            if (!reachable) {
                *block = NULL;
                continue;
            }
            if (*dist < 0.1f && distWeight >= 0.0f) {
                AiClBlock* via = *block;
                if (blocks != NULL) {
                    gfHeapManager::free(blocks);
                }
                if (dists != NULL) {
                    gfHeapManager::free(dists);
                }
                if (goalPoints != NULL) {
                    gfHeapManager::free(goalPoints);
                }
                return via;
            }
        }
        float best = 10000000.0f;
        block = blocks;
        dist = dists;
        goalPoint = goalPoints;
        for (i = 0; i < m_numBlocks; i++, block++, dist++, goalPoint++) {
            if (*block == NULL) {
                continue;
            }
            float score = *dist;
            if (points != NULL) {
                Vec2f* point = points;
                for (int j = 0; j < numPoints; point++, j++) {
                    score += distWeight * aiDistance(point, goalPoint);
                }
            }
            if ((*block)->m_flags & 0x10000) {
                score += 10000000.0f;
            } else if ((*block)->m_flags & 0x1000) {
                score += 100000.0f;
            } else if ((*block)->chk_fl_danger(team)) {
                score += 1000.0f;
            }
            if ((*block)->m_flags & 0x20) {
                score += 50.0f;
            }
            if (best > score) {
                best = score;
                from = *block;
            }
        }
        if (blocks != NULL) {
            gfHeapManager::free(blocks);
        }
        if (dists != NULL) {
            gfHeapManager::free(dists);
        }
        if (goalPoints != NULL) {
            gfHeapManager::free(goalPoints);
        }
        return from;
    }
    AiClBlock* via = from;
    AiClBlock* bestBlock = from;
    float best = 10000000.0f;
    float bestScore = 10000000.0f;
    // BYTES: the bit is computed once before the loop (AiClBlock::chk_fl_danger written out).
    teamBit = 1 << team;
    candidate = blocks;
    candidateDist = dists;
    candidatePoint = goalPoints;
    for (n = 0; n < m_numBlocks; n++, candidate++, candidateDist++, candidatePoint++) {
        bool reachable = false;
        if (*candidate == NULL) {
            continue;
        }
        float score = *candidateDist;
        if (*candidate != from) {
            reachable = chk_goto_blk(from, *candidate, x, f1, f2, team);
        }
        if (reachable && score < 0.1f && distWeight >= 0.0f) {
            via = *candidate;
            break;
        }
        if (points != NULL) {
            point = points;
            for (int j = 0; j < numPoints; point++, j++) {
                score += distWeight * aiDistance(point, candidatePoint);
            }
        }
        if ((*candidate)->m_flags & 0x20) {
            score += 50.0f;
        }
        if ((*candidate)->m_flags & 0x10000) {
            score += 10000000.0f;
        } else if ((*candidate)->m_flags & 0x1000) {
            score += 100000.0f;
        } else {
            bool danger;
            if (((*candidate)->m_flags & 0x800) != 0 && (team < 0 || team >= 8 || ((*candidate)->m_teamMask & teamBit) != 0)) {
                danger = true;
            } else {
                danger = false;
            }
            if (danger) {
                score += 1000.0f;
            }
        }
        if (reachable && best > score) {
            best = score;
            via = *candidate;
        }
        if (bestScore > score) {
            bestScore = score;
            bestBlock = *candidate;
        }
    }
    *(AiClBlock**)bestOut = bestBlock;
    if (blocks != NULL) {
        gfHeapManager::free(blocks);
    }
    if (dists != NULL) {
        gfHeapManager::free(dists);
    }
    if (goalPoints != NULL) {
        gfHeapManager::free(goalPoints);
    }
    return via;
}

// BYTES: the original has this function before get_random_block; it follows it here so that the literal pool
// keeps get_random_block's offsets while the unit is incomplete.
// For every block: the block itself (NULL when it is not usable), the end of the block nearest to the centre of goal and
// its distance (goal itself gets its centre and 0). HYPOTHESIS: the name; get_via_blk_team and the block route search
// call it right after picking their goal block.
void aiMgr::get_blk_goal_dist(AiClBlock** blocks, Vec2f* points, float* dists, AiClBlock* goal) {
    AiClBlock* block = m_blocks;
    Vec2f center;
    center = (goal->m_edgeL + goal->m_edgeR) * 0.5f;
    for (int i = 0; i < m_numBlocks; i++, block++) {
        if (!(block->m_flags & 2)) {
            blocks[i] = NULL;
            continue;
        }
        blocks[i] = block;
        if (block == goal) {
            points[i].m_x = 0.5f * (block->m_edgeL.m_x + block->m_edgeR.m_x);
            points[i].m_y = 0.5f * (block->m_edgeL.m_y + block->m_edgeR.m_y);
            dists[i] = 0.0f;
            continue;
        }
        float distL = aiDistance(&block->m_edgeL, &center);
        float distR = aiDistance(&block->m_edgeR, &center);
        if (distL < distR) {
            points[i] = block->m_edgeL;
            dists[i] = distL;
        } else {
            points[i] = block->m_edgeR;
            dists[i] = distR;
        }
    }
}

// Picks a usable block other than exclude at random. The hazard blocks (0x1000) only count for a team-less CPU and the
// blocks dangerous to the team get a small weight. HYPOTHESIS: the name; get_via_blk_team falls back to it when it has
// no goal block.
AiClBlock* aiMgr::get_random_block(AiClBlock* exclude, int team) {
    AiClBlock* block = m_blocks;
    float total = 0.0f;
    for (int i = 0; i < m_numBlocks; i++, block++) {
        if ((block->m_flags & 2) && block != exclude) {
            if (block->m_flags & 0x1000) {
                if (team < 0) {
                    total += 0.0001f;
                }
            } else if (block->chk_fl_danger(team)) {
                total += 0.01f;
            } else {
                total += 1.0f;
            }
        }
    }
    total *= randf();
    block = m_blocks;
    for (int i = 0; i < m_numBlocks - 1; i++, block++) {
        if ((block->m_flags & 2) && block != exclude) {
            if (block->m_flags & 0x1000) {
                if (team < 0) {
                    total -= 0.0001f;
                }
            } else if (block->chk_fl_danger(team)) {
                total -= 0.01f;
            } else {
                total -= 1.0f;
            }
            if (total <= 0.0f) {
                break;
            }
        }
    }
    return block;
}

AiClBlock* aiMgr::get_top_block(int team) {
    int count = m_numBlocks;
    AiClBlock* block = m_blocks;
    float best = -99999.9f;
    AiClBlock* result = NULL;
    for (int i = 0; i < count; i++, block++) {
        u32 flags = block->m_flags;
        float value = block->m_top;
        if ((flags & 2) != 0 && !(value > 100.0f)) {
            if ((flags & 0x10000) != 0) {
                value -= 10000000.0f;
            } else if ((flags & 0x1000) != 0) {
                value -= 100000.0f;
            } else {
                bool danger;
                if ((flags & 0x800) != 0 && (team < 0 || team >= 8 || (block->m_teamMask & (1 << team)) != 0)) {
                    danger = true;
                } else {
                    danger = false;
                }
                if (danger) {
                    value -= 1000.0f;
                }
            }
            if (best < value) {
                best = value;
                result = block;
            }
        }
    }
    return result;
}

AiClBlock* aiMgr::get_right_block(int team) {
    int count = m_numBlocks;
    AiClBlock* block = m_blocks;
    float best = -99999.9f;
    AiClBlock* result = NULL;
    for (int i = 0; i < count; i++, block++) {
        u32 flags = block->m_flags;
        float value = block->m_edgeL.m_x;
        if ((flags & 2) != 0 && !(value > 100.0f)) {
            if ((flags & 0x10000) != 0) {
                value -= 10000000.0f;
            } else if ((flags & 0x1000) != 0) {
                value -= 100000.0f;
            } else {
                bool danger;
                if ((flags & 0x800) != 0 && (team < 0 || team >= 8 || (block->m_teamMask & (1 << team)) != 0)) {
                    danger = true;
                } else {
                    danger = false;
                }
                if (danger) {
                    value -= 1000.0f;
                }
            }
            if (best < value) {
                best = value;
                result = block;
            }
        }
    }
    return result;
}

AiClBlock* aiMgr::get_center_block(int team) {
    int count = m_numBlocks;
    AiClBlock* block = m_blocks;
    AiClBlock* result = NULL;
    float best = 9999980000.0f;
    for (int i = 0; i < count; i++, block++) {
        u32 flags = block->m_flags;
        if ((flags & 2) != 0) {
            Vec2f center;
            center = (block->m_edgeL + block->m_edgeR) * 0.5f;
            center.m_y -= 20.0f;
            float score = center.m_x * center.m_x + center.m_y * center.m_y;
            if (block->m_edgeL.m_x > 0.0f || block->m_edgeR.m_x < 0.0f) {
                score += 100.0f;
            }
            if (block->m_top < 40.0f + m_areaBottom || block->m_bottom > m_areaTop - 40.0f) {
                score += 10000.0f;
            }
            if ((flags & 0x10000) != 0) {
                score += 10000000.0f;
            } else if ((flags & 0x1000) != 0) {
                score += 100000.0f;
            } else {
                bool danger;
                if ((flags & 0x800) != 0 && (team < 0 || team >= 8 || (block->m_teamMask & (1 << team)) != 0)) {
                    danger = true;
                } else {
                    danger = false;
                }
                if (danger) {
                    score += 1000.0f;
                }
            }
            if (best > score) {
                best = score;
                result = block;
            }
        }
    }
    return result;
}

// The first block on the route from `from` towards goal (a random usable block when goal is NULL): the blocks are
// tried in order of their distance to goal, plus the distance from pos weighted by distWeight and penalties for the
// hazard, dangerous and pass-through blocks. Returns from when the tables cannot be allocated.
// HYPOTHESIS: the parameter names; f1 and f2 are passed on to get_via_blk2_core after pos's x.
AiClBlock* aiMgr::get_via_blk2_team(AiClBlock* from, Vec2f* pos, AiClBlock* goal, int team, float f1, float f2, float distWeight) {
    int teamBit;
    AiClBlock** blocks = (AiClBlock**)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(AiClBlock*));
    float* dists = (float*)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(float));
    Vec2f* points = (Vec2f*)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(Vec2f));
    if (blocks == NULL || dists == NULL || points == NULL) {
        if (blocks != NULL) {
            gfHeapManager::free(blocks);
        }
        if (dists != NULL) {
            gfHeapManager::free(dists);
        }
        if (points != NULL) {
            gfHeapManager::free(points);
        }
        return from;
    }
    if (goal == NULL) {
        goal = get_random_block(from, team);
    }
    get_blk_goal_dist(blocks, points, dists, goal);
    // BYTES: the bit is computed once before the loop (AiClBlock::chk_fl_danger written out).
    teamBit = 1 << team;
    AiClBlock** block = blocks;
    float* dist = dists;
    Vec2f* point = points;
    int i;
    for (i = 0; i < m_numBlocks; i++, block++, dist++, point++) {
        if (*block == NULL) {
            continue;
        }
        if (*block == goal) {
            *block = NULL;
            continue;
        }
        Vec2f p;
        p = *pos;
        *dist += distWeight * aiDistance(&p, point);
        if ((*block)->m_flags & 0x10000) {
            *dist += 10000000.0f;
        } else if ((*block)->m_flags & 0x1000) {
            *dist += 100000.0f;
        } else {
            bool danger;
            if (((*block)->m_flags & 0x800) != 0 && (team < 0 || team >= 8 || ((*block)->m_teamMask & teamBit) != 0)) {
                danger = true;
            } else {
                danger = false;
            }
            if (danger) {
                *dist += 1000.0f;
            }
        }
        if ((*block)->m_flags & 0x20) {
            *dist += 50.0f;
        }
    }
    block = blocks;
    dist = dists;
    int j;
    for (i = 0; i < m_numBlocks - 1; i++, block++, dist++) {
        AiClBlock** other = &blocks[i + 1];
        float* otherDist = &dists[i + 1];
        for (j = i + 1; j < m_numBlocks; j++, other++, otherDist++) {
            if (*other != NULL && (*block == NULL || *dist > *otherDist)) {
                AiClBlock* swap = *block;
                float swapDist = *dist;
                *block = *other;
                *other = swap;
                *dist = *otherDist;
                *otherDist = swapDist;
            }
        }
    }
    AiClBlock* via = get_via_blk2_core(from, goal, blocks, team, pos->m_x, f1, f2);
    if (blocks != NULL) {
        gfHeapManager::free(blocks);
    }
    if (dists != NULL) {
        gfHeapManager::free(dists);
    }
    if (points != NULL) {
        gfHeapManager::free(points);
    }
    return via;
}

// One step of the route search between floor blocks: every block still in the table that can be reached from
// `from` is taken out of it and searched from in turn. Returns the block to go to first, or goal when there is no
// route (the caller compares the result with goal).
AiClBlock* aiMgr::get_via_blk2_core(AiClBlock* goal, AiClBlock* from, AiClBlock** blocks, int team, float f1, float f2, float f3) {
    AiClBlock** block;
    AiClBlock** next;
    int j;
    int numReached = 0;
    int i;
    AiClBlock** reached = (AiClBlock**)gfHeapManager::alloc(Heaps::Tmp, m_numBlocks * sizeof(AiClBlock*));
    if (reached == NULL) {
        return goal;
    }
    block = blocks;
    next = reached;
    for (i = 0; i < m_numBlocks; block++, i++) {
        if ((*block) != NULL && chk_goto_blk((*block), from, f1, f2, f3, team)) {
            if ((*block) == goal) {
                if (reached != NULL) {
                    gfHeapManager::free(reached);
                }
                return from;
            }
            *next++ = (*block);
            numReached++;
            (*block) = NULL;
        }
    }
    if (numReached == 0) {
        if (reached != NULL) {
            gfHeapManager::free(reached);
        }
        return goal;
    }
    for (j = 0; j < numReached; j++) {
        AiClBlock* via = get_via_blk2_core(goal, reached[j], blocks, team, f1, f2, f3);
        if (via != goal) {
            if (reached != NULL) {
                gfHeapManager::free(reached);
            }
            return via;
        }
    }
    if (reached != NULL) {
        gfHeapManager::free(reached);
    }
    return goal;
}

// Whether a CPU that jumps width far and height high gets from the block `from` to the block `to` (x = where it stands on
// from). The way is refused when it leads through a danger zone; otherwise chk_goto_blk_core is asked for one side and then
// for the other. from keeps how to go there: m_viaKind = the kind of way, m_lr = the direction, m_via = to or the ladder.
// HYPOTHESIS: parameter names; the kinds 15 and 16 are the ladders of the Stage Builder stage.
bool aiMgr::chk_goto_blk(AiClBlock* to, AiClBlock* from, float x, float width, float height, int team) {
    int lr = x < 0.5f * (to->m_edgeL.m_x + to->m_edgeR.m_x) ? 1 : -1;
    if (to == NULL || from == NULL) {
        return false;
    }
    if (randf() < 0.2f) {
        lr = -lr;
    }
    if (m_numDangerZones != 0) {
        int i;
        clSegment2D way;
        bool check = true;
        if (lr > 0) {
            float x0;
            float y0;
            float x1;
            float y1;
            x1 = 3.0f + from->m_edgeL.m_x;
            y1 = from->m_edgeL.m_y;
            y0 = to->m_edgeR.m_y;
            x0 = to->m_edgeR.m_x - 3.0f;
            way.m_p0Pos.m_x = x0;
            way.m_p0Pos.m_y = y0;
            way.m_p1Pos.m_x = x1;
            way.m_p1Pos.m_y = y1;
        } else {
            float x0;
            float y0;
            float x1;
            float y1;
            x1 = from->m_edgeR.m_x - 3.0f;
            y1 = from->m_edgeR.m_y;
            y0 = to->m_edgeL.m_y;
            x0 = 3.0f + to->m_edgeL.m_x;
            way.m_p0Pos.m_x = x0;
            way.m_p0Pos.m_y = y0;
            way.m_p1Pos.m_x = x1;
            way.m_p1Pos.m_y = y1;
        }
        if ((to->m_flags & 0x1000) || to->chk_fl_danger(team)) {
            if (lr > 0) {
                if (way.m_p0Pos.m_x > way.m_p1Pos.m_x) {
                    check = false;
                }
            } else if (way.m_p0Pos.m_x < way.m_p1Pos.m_x) {
                check = false;
            }
        }
        if (check) {
            for (u32 i = 8; i < NumDangerZones; i++) {
                aiDangerZone* zone = &m_dangerZone[i];
                if (team >= 0 && zone->m_team == team) {
                    continue;
                }
                if (m_dangerAttr[i] == 0 || (m_dangerAttr[i] & 4)) {
                    continue;
                }
                clAABBox2D box(zone->m_min, zone->m_max);
                if (box.checkIntersect(way)) {
                    return false;
                }
            }
            switch (m_stageKind) {
            case 0x15:
                for (i = 0; i < 8; i++) {
                    aiDangerZone* zone = &m_dangerZone[i];
                    if (m_dangerAttr[i] == 0) {
                        continue;
                    }
                    clAABBox2D box(zone->m_min, zone->m_max);
                    if (box.checkIntersect(way)) {
                        return false;
                    }
                }
                break;
            }
        }
    }
    s8 kind;
    lr -= lr * 2;
    kind = chk_goto_blk_core(to, from, width, height, lr);
    if (kind == 0) {
        lr -= lr * 2;
        kind = chk_goto_blk_core(to, from, width, height, lr);
        if (kind == 0) {
            lr = 0;
        }
    }
    switch ((s8)(kind < 0 ? -kind : kind)) {
    case 15:
    case 16:
        from->m_via = g_aiLadderArea;
        lr = x < 0.5f * (g_aiLadderArea->m_aabBox.m_unk1 + g_aiLadderArea->m_aabBox.m_unk3) ? 1 : -1;
        break;
    default:
        if (kind != 0) {
            if (kind > 0) {
                lr = x < from->m_edgeR.m_x ? 1 : -1;
            } else {
                lr = x < from->m_edgeL.m_x ? 1 : -1;
            }
        }
        from->m_via = to;
        break;
    }
    from->m_viaKind = kind;
    from->m_lr = lr;
    return kind != 0;
}

// How the CPU gets from the block `from` to the block `to` on the side lr (1 = to is to the right... see chk_goto_blk):
// 0 = no way, otherwise the kind of way (stored in AiClBlock::m_viaKind), negative when it leads to the other side.
// HYPOTHESIS: the parameter names (width/height = the reach of a jump) and the meaning of the kinds.
s8 aiMgr::chk_goto_blk_core(AiClBlock* to, AiClBlock* from, float width, float height, s8 lr) {
    Vec2f nearPos;
    Vec2f farPos;
    Vec2f toNear;
    Vec2f toFar;
    bool nearWall;
    bool toNearWall;
    bool farWall;
    bool toFarWall;
    int kind = 0;
    float nearHeight;
    float y;
    float wallTop;
    float farHeight;
    if (lr > 0) {
        nearWall = (from->m_flags & 0x200) != 0;
        toNearWall = (to->m_flags & 0x100) != 0;
        farWall = (from->m_flags & 0x100) != 0;
        toFarWall = (to->m_flags & 0x200) != 0;
        nearPos = from->m_edgeR;
        farPos = from->m_edgeL;
        toNear = to->m_edgeL;
        toFar = to->m_edgeR;
        wallTop = to->m_wallTopL;
        nearHeight = height + ((from->m_flags & 0x80) ? 14.0f : -1.0f);
        farHeight = height + ((from->m_flags & 0x40) ? 14.0f : -1.0f);
    } else {
        nearWall = (from->m_flags & 0x100) != 0;
        toNearWall = (to->m_flags & 0x200) != 0;
        farWall = (from->m_flags & 0x200) != 0;
        toFarWall = (to->m_flags & 0x100) != 0;
        nearPos = from->m_edgeL;
        farPos = from->m_edgeR;
        toNear = to->m_edgeR;
        toFar = to->m_edgeL;
        wallTop = to->m_wallTopR;
        nearHeight = height + ((from->m_flags & 0x40) ? 14.0f : -1.0f);
        farHeight = height + ((from->m_flags & 0x80) ? 14.0f : -1.0f);
    }
    if (toNearWall && __fabsf(nearPos.m_x - toNear.m_x) < 0.01f && __fabsf(nearPos.m_y - toNear.m_y) < 0.01f) {
        kind = lr * 9;
    } else if (!(toFarWall && __fabsf(farPos.m_x - toFar.m_x) < 0.01f && __fabsf(farPos.m_y - toFar.m_y) < 0.01f)) {
        if (lr * (nearPos.m_x - toNear.m_x) <= 0.0f) {
            if (nw4r::math::FAbs(nearPos.m_x - toNear.m_x) < width * (2.0f + (toNear.m_y - nearPos.m_y) / height)) {
                float x = toNear.m_x + lr;
                if (!toNearWall && g_aiMgr->m_stageKind == 0x35 && wallTop - toNear.m_y < nearHeight &&
                    nearPos.m_y - toNear.m_y < nearHeight &&
                    !chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(x, 3.0f + wallTop), 0xFF, NULL, NULL) &&
                    !chk_cl_cross(&Vec2f(x, 3.0f + wallTop), &Vec2f(nearPos.m_x - lr, 3.0f + wallTop), 0xFF, NULL, NULL) &&
                    !chk_cl_cross(&Vec2f(nearPos.m_x - lr, 3.0f + wallTop), &Vec2f(nearPos.m_x - lr, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                    kind = lr * 14;
                } else if (nearPos.m_y > toNear.m_y) {
                    float goalX = nearPos.m_x - lr;
                    if (lr * (goalX - x) > 0.0f) {
                        x = goalX;
                    }
                    if (nearPos.m_y - toNear.m_y < nearHeight && nearWall) {
                        if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                            kind = lr;
                        } else if (g_aiMgr->m_stageKind == 5) {
                            if (!chk_cl_cross(&Vec2f(x, 3.0f + nearPos.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                                kind = lr * 7;
                            }
                        } else if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(x, 3.0f + nearPos.m_y), 0xFF, NULL, NULL) &&
                                   !chk_cl_cross(&Vec2f(x, 3.0f + nearPos.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                            kind = lr * 7;
                        } else if (m_stageKind != 8 && m_stageKind != 0x2C) {
                            x -= 6.0f * lr;
                            // MATCH-ONLY: the original spends one more (unused) int to float conversion here.
                            float side = lr;
                            if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(x, 3.0f + nearPos.m_y), 0xFF, NULL, NULL) &&
                                !chk_cl_cross(&Vec2f(x, 3.0f + nearPos.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                                kind = lr * 10;
                            }
                        }
                    }
                } else if (((to->m_flags & 0x20) | (to->m_flags & 0x20000)) && lr * (nearPos.m_x - toNear.m_x) > -10.0f) {
                    kind = lr * 13;
                } else if (toNearWall) {
                    float goalX = nearPos.m_x - lr;
                    if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, to)) {
                        kind = lr * 2;
                    } else if (__fabsf(nearPos.m_x - toNear.m_x) < 2.0f * width) {
                        if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(goalX, 3.0f + toNear.m_y), 0xFF, NULL, NULL) &&
                            !chk_cl_cross(&Vec2f(goalX, 3.0f + toNear.m_y), &Vec2f(goalX, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                            kind = lr * 8;
                        } else {
                            float middle = 0.5f * (nearPos.m_x + farPos.m_x);
                            if (!chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(middle, 3.0f + toNear.m_y), 0xFF, NULL, NULL) &&
                                !chk_cl_cross(&Vec2f(middle, 3.0f + toNear.m_y), &Vec2f(middle, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                                kind = lr * 11;
                            }
                        }
                    }
                }
            } else if (search_ladder(to, from, width, height)) {
                kind = lr * 15;
            }
        } else if (!(lr * (toFar.m_x - farPos.m_x) <= 0.0f)) {
            float length = farPos.m_x - nearPos.m_x;
            if (__fabsf(length) > 0.1f) {
                y = nearPos.m_y + (farPos.m_y - nearPos.m_y) / length * (toNear.m_x - nearPos.m_x);
            } else {
                y = 10.0f + toNear.m_y;
            }
            if (toNear.m_y > y) {
                if (((to->m_flags & 0x20) | (to->m_flags & 0x20000)) &&
                    !chk_cl_cross(&Vec2f(toNear.m_x + lr, toNear.m_y - 1.0f), &Vec2f(toNear.m_x + lr, 3.0f + y), 0xFF, NULL, from)) {
                    kind = lr * -3;
                } else if (toNearWall && toNear.m_x - lr > from->m_edgeL.m_x - 30.0f && toNear.m_x - lr < 30.0f + from->m_edgeR.m_x &&
                           (!chk_cl_cross(&Vec2f(toNear.m_x - 2.0f * lr, 3.0f + toNear.m_y), &Vec2f(farPos.m_x + 2.0f * lr, 3.0f + farPos.m_y), 0xFF, NULL, from) ||
                            (!chk_cl_cross(&Vec2f(toNear.m_x - 6.0f * lr, 3.0f + toNear.m_y), &Vec2f(toNear.m_x - 6.0f * lr, 3.0f + y), 0xFF, NULL, from) &&
                             !chk_cl_cross(&Vec2f(toNear.m_x - 6.0f * lr, 3.0f + y), &Vec2f(farPos.m_x + 2.0f * lr, 3.0f + farPos.m_y), 0xFF, NULL, from)))) {
                    kind = lr * -12;
                }
            } else if (farPos.m_y - toNear.m_y < farHeight) {
                if (farWall && lr * (farPos.m_x - toNear.m_x) >= -5.0f) {
                    if (!chk_cl_cross(&Vec2f(farPos.m_x - lr, 3.0f + toNear.m_y), &Vec2f(farPos.m_x - lr, 3.0f + farPos.m_y), 0xFF, NULL, NULL)) {
                        kind = lr * -4;
                    }
                } else if (lr * (nearPos.m_x - toFar.m_x) < 0.0f) {
                    if (!chk_cl_cross(&Vec2f(toNear.m_x + lr, 3.0f + toNear.m_y), &Vec2f(toNear.m_x + lr, 3.0f + farPos.m_y), 0xFF, NULL, NULL)) {
                        kind = lr * -5;
                    } else {
                        float x = 0.5f * (toNear.m_x + toFar.m_x) - lr;
                        if (lr * (x - nearPos.m_x) < 0.0f &&
                            !chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(x, 3.0f + farPos.m_y), 0xFF, NULL, NULL)) {
                            kind = lr * -6;
                        } else if (m_stageKind == 0x2C && nearWall &&
                                   !chk_cl_cross(&Vec2f(x, 3.0f + toNear.m_y), &Vec2f(x, 3.0f + nearPos.m_y), 0xFF, NULL, NULL) &&
                                   !chk_cl_cross(&Vec2f(x, 3.0f + nearPos.m_y), &Vec2f(nearPos.m_x - lr, 3.0f + nearPos.m_y), 0xFF, NULL, NULL)) {
                            kind = lr * 18;
                        }
                    }
                }
            } else if (search_ladder(to, from, width, height)) {
                kind = lr * -16;
            }
        }
    }
    return kind;
}

bool aiMgr::search_ladder(AiClBlock* block, AiClBlock* target, float width, float height) {
    if (m_stageKind != Stages::Edit) {
        return false;
    }
    chkAreaProc proc;
    proc.m_block = block;
    proc.m_target = target;
    proc.m_numAreas = 0;
    proc.m_width = 1.1f * width;
    proc.m_height = 0.9f * height;
    lbl_8059FF90->forEachArea(&proc, gfArea::Stage_Group_Gimmick_Ladder);
    int num = proc.m_numAreas;
    if (num > 0) {
        int idx;
        if (num == 1) {
            idx = 0;
        } else {
            idx = num * randf();
            int last = num - 1;
            if (idx > last) {
                idx = last;
            }
        }
        g_aiLadderArea = proc.m_areas[idx];
        return true;
    }
    return false;
}

bool aiMgr::chkUnderFloor(float slope, Vec2f* pos) {
    int count = m_numBlocks;
    AiClBlock* block = m_blocks;
    for (int i = 0; i < count; i++, block++) {
        if ((block->m_flags & 2) != 0 && !(block->m_top > pos->m_y)) {
            if (block->m_edgeL.m_x > pos->m_x) {
                if (slope > 0.01f) {
                    if (pos->m_y - block->m_edgeL.m_y > (block->m_edgeL.m_x - pos->m_x) / slope) {
                        return true;
                    }
                } else if (pos->m_y > block->m_edgeL.m_y) {
                    return true;
                }
            } else if (block->m_edgeR.m_x < pos->m_x) {
                if (slope > 0.01f) {
                    if (pos->m_y - block->m_edgeR.m_y > (pos->m_x - block->m_edgeR.m_x) / slope) {
                        return true;
                    }
                } else if (pos->m_y > block->m_edgeR.m_y) {
                    return true;
                }
            } else {
                return true;
            }
        }
    }
    return false;
}

// Turns the CPU of one player (and of its sub-character) on or off. On re-enable the controllers re-apply their
// rank; on disable with removeRefer set, the other CPUs drop the player as a target.
// HYPOTHESIS: aiStat flag 0x40000000 marks a character whose CPU is switched off; the third parameter's name follows
// its only effect.
void aiMgr::setEnablePlayer(int player, int enable, int removeRefer) {
    if (player < 0 || player >= NumPlayers) {
        return;
    }
    if (g_aiMgr->m_aiInput[player] != NULL) {
        g_aiMgr->m_aiInput[player]->setEnable(enable);
    }
    // BYTES: indexing the sub-character half from its start folds the slot into the offset (0x68 + player * 4, sharing
    // player * 4 with the line above); m_aiInput[player + NumPlayers] recomputes (player + 7) * 4.
    if ((g_aiMgr->m_aiInput + NumPlayers)[player] != NULL) {
        (g_aiMgr->m_aiInput + NumPlayers)[player]->setEnable(enable);
    }
    if (enable != 0) {
        aiChrIdx idx;
        idx.m_idx = player;
        get_aiStat(&idx)->m_flags &= ~0x40000000;
        aiChrIdx child;
        child.m_idx = player + NumPlayers;
        get_aiStat(&child)->m_flags &= ~0x40000000;
        aiInput* input = g_aiMgr->m_aiInput[player];
        if (input != NULL) {
            aiInput* childInput = input->m_child;
            // BYTES: the rank is loaded as an unsigned byte and sign-extended into the argument (lbz r0; extsb r4, r0),
            // as aiParam::setRank's own (s8) compare does; the plain s8 member loads straight into r4.
            input->m_par.setRank((s8)(u8)input->m_par.m_rank, 1, 1);
            if (childInput != NULL) {
                childInput->m_par.setRank((s8)(u8)childInput->m_par.m_rank, 1, 1);
            }
        }
    } else if (removeRefer != 0) {
        aiChrIdx idx;
        idx.m_idx = player;
        get_aiStat(&idx)->m_flags |= 0x40000000;
        aiChrIdx child;
        child.m_idx = player + NumPlayers;
        get_aiStat(&child)->m_flags |= 0x40000000;
        g_aiMgr->removeTgtRefer(player, 0);
    }
}

void aiMgr::setAdventureMd(u32 md) {
    u32 current = g_aiMgr->m_adventureMd;
    if (current == md) {
        return;
    }
    g_aiMgr->m_adventureMd = md;
    for (int i = 0; i < 14; i++) {
        aiInput* input = g_aiMgr->m_aiInput[i];
        if (input != NULL) {
            input->m_unk112 = g_aiMgr->m_adventureMd;
        }
    }
}

void aiMgr::set_ai_player(int player, s8 state, aiInput* input, int ftKind) {
    if (m_aiInput != NULL && player >= 0 && player < NumPlayers) {
        m_chrState[player] = state;
        if (input != NULL) {
            m_aiInput[player] = input;
            m_stat[player].init(player, ftKind, input, 0);
            if (m_cpuTypeLock[player] >= 0) {
                m_aiInput[player]->setCpuType(m_cpuTypeLock[player]);
            }
            if (m_cpuRankLock[player] >= 0) {
                aiInput* cpu = m_aiInput[player];
                cpu->m_par.setRank(m_cpuRankLock[player], 0, (cpu->m_flags >> 15) & 1);
            }
        }
        if (m_aiInput[player] != NULL) {
            if (state != 0 && state != m_chrState[player] && input == NULL) {
                m_aiInput[player]->reset();
            }
            aiInput* child = m_aiInput[player]->m_child;
            if (child != NULL) {
                if (state == 0) {
                    aiSystemPar* systemPar = static_cast<aiSystemPar*>(getAiSystemPar());
                    child->m_par.setRank((s8)systemPar->m_childRank, 0, (child->m_flags >> 15) & 1);
                } else {
                    child->m_par.setRank(m_aiInput[player]->m_par.m_rank, 0, (child->m_flags >> 15) & 1);
                }
                child->setCpuType(0);
            }
            m_aiInput[player]->setEnableRumble(state == 0);
        }
    }
}

void aiMgr::setCpuType(int player, int type) {
    if (m_aiInput != NULL && player >= 0 && player < 7) {
        aiInput* input = m_aiInput[player];
        if (input != NULL) {
            if (m_enable != 1 && m_cpuTypeLock[player] >= 0) {
                return;
            }
            input->setCpuType(type);
        }
    }
}

int aiMgr::getCpuType(int player) {
    if (player >= 0 && player < 7 && m_aiInput != NULL && m_aiInput[player] != NULL) {
        return m_aiInput[player]->m_cpuType;
    }
    return 0;
}

void aiMgr::setCpuRank(int player, int rank) {
    if (m_aiInput != NULL && player >= 0 && player < 7) {
        aiInput* input = m_aiInput[player];
        if (input != NULL) {
            if (m_enable == 1 || m_cpuRankLock[player] < 0) {
                aiInput* child = input->m_child;
                input->m_par.setRank((s8)rank, 0, (input->m_flags >> 15) & 1);
                if (child != NULL) {
                    child->m_par.setRank((s8)rank, 0, (child->m_flags >> 15) & 1);
                }
            }
        }
    }
}

int aiMgr::getCpuRank(int player) {
    if (player >= 0 && player < 7 && m_aiInput != NULL && m_aiInput[player] != NULL) {
        return m_aiInput[player]->m_par.m_rank;
    }
    return 0;
}

void aiMgr::regist_ai_child(int player, aiInput* input, int chrKind) {
    int index = player + 7;
    m_chrState[index] = 1;
    m_aiInput[index] = input;
    m_stat[index].init(index, chrKind, input, 0);
    if (input != NULL) {
        input->setEnableRumble(false);
    }
}

void aiMgr::removePlayer(const aiChrIdx* idx) {
    if (aiChrIdx::IsPlayer(idx)) {
        removeTgtRefer(aiChrIdx::GetPlayerNo(idx), 0);
        int slot = idx->m_idx;
        m_chrState[slot] = -1;
        aiInput* input = m_aiInput[slot];
        if (input != NULL) {
            input->setEnableRumble(false);
        }
        m_aiInput[idx->m_idx] = NULL;
        get_aiStat(idx)->init(idx->m_idx, -1, NULL, 0);
    }
}

// Whether the input of the character in this slot still comes from its controller: true until the AI has its floor
// information, and for every slot that the AI has not registered.
bool aiMgr::chkIpHumanUpdate(aiChrIdx* idx) {
    if (aiChrIdx::IsPlayer(idx) && aiChrIdx::GetFighterNo(idx) == 0) {
        int player = aiChrIdx::GetPlayerNo(idx);
        if (m_jointLists == NULL || m_chrState[player] <= 0) {
            return true;
        }
    }
    return false;
}

aiStat* aiMgr::get_aiStat(const aiChrIdx* idx) {
    aiStat* stat;
    if (idx->m_idx >= 0) {
        if (aiIndexValid(idx->m_idx)) {
            stat = &g_aiMgr->m_stat[idx->m_idx];
        } else {
            aiEnemy* enemy = g_aiMgr->m_enemyMgr->getEnemy(idx->m_idx - 14);
            stat = &g_aiMgr->m_stat[14];
            if (g_aiMgr->m_unkA4.m_idx != idx->m_idx - 14 && enemy != NULL) {
                stat->update_enemy(enemy, idx);
                g_aiMgr->m_unkA4.m_idx = idx->m_idx - 14;
            }
        }
    } else {
        stat = &g_aiMgr->m_stat[14];
    }
    return stat;
}

aiStat* aiMgr::get_aiStatFinal() {
    int i = 0;
    do {
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* stat = get_aiStat(&idx);
        if ((stat->m_flags & 0x8000) == 0) {
            if ((stat->m_flags & 0xC00) != 0 || stat->chk_chr_stat(2, 0x12)) {
                return stat;
            }
        }
        i++;
    } while (i < 7);
    return NULL;
}

aiReferPar* aiMgr::getAiReferPar(int index) {
    if (index < 0 || index > 0x35) {
        index = 0;
    }
    return g_aiMgr->m_referPar + index;
}

void* aiMgr::getAiSystemPar() {
    return g_aiMgr->m_systemPar;
}

// Whether a character slot has a registered CPU controller. HYPOTHESIS: an inline of the original, as the same test
// is expanded in several aiMgr functions.
static inline bool aiIsRegistered(aiMgr* mgr, int slot) {
    if (slot >= 0 && slot < aiMgr::NumChrs && mgr->m_chrState[slot] != 0 && mgr->m_aiInput[slot] != NULL)
    {
        return true;
    }
    return false;
}

// A fighter took damage: its CPU reacts, and the CPU whose attack it was (same task id) records the hit.
void aiMgr::notifyEventOnDamage(int entryId, u32 hp, soDamage* damage) {
    int player = g_ftManager->getPlayerNo(entryId);
    if (aiIsRegistered(this, player)) {
        aiChrIdx idx;
        idx.m_idx = player;
        get_aiStat(&idx)->m_damageTeam = damage->m_collisionLog.m_teamNo;
        m_aiInput[idx.m_idx]->damageStart(damage, 0, 0);
    }
    for (int i = 0; i < NumPlayers; i++) {
        aiChrIdx idx;
        idx.m_idx = i;
        aiStat* stat = get_aiStat(&idx);
        if (stat->m_chrKind != -1 && damage->m_collisionLog.m_taskId == stat->m_taskId && m_chrState[i] == 1 &&
            m_aiInput[i] != NULL)
        {
            aiChrIdx victim;
            victim.m_idx = player;
            m_aiInput[i]->swingHit(&victim, damage);
        }
    }
}

void aiMgr::notifyEventDead(int entryId, int deadCount, Fighter::Dead::Reason deadReason, int respawnFrames) {
    int playerNo = g_ftManager->getPlayerNo(entryId);
    removeTgtRefer(playerNo, 1);
    if (playerNo < 0 || playerNo >= 7) {
        return;
    }
    if (g_aiMgr->m_aiInput[playerNo] != NULL) {
        g_aiMgr->m_aiInput[playerNo]->reset();
    }
    if ((&g_aiMgr->m_aiInput[7])[playerNo] != NULL) {
        (&g_aiMgr->m_aiInput[7])[playerNo]->reset();
    }
}

void aiMgr::notifyEventChangeStart(int entryId, int playerNo, int activeInstanceIndex, ftKind kind) {
    setEnablePlayer(playerNo, 0, 1);
    m_unk385 = 0xF0;
}

void aiMgr::notifyEventChangeEnd(int entryId, int playerNo, int activeInstanceIndex, ftKind kind) {
    if (playerNo < 7) {
        if (m_aiInput[playerNo] != NULL) {
            m_aiInput[playerNo]->changeFtKind(kind);
            m_stat[playerNo].change(playerNo, kind, m_aiInput[playerNo], activeInstanceIndex);
        }
    }
}

// A player leaves the target lists: every CPU of that player, and (when onlySelf is 0) every CPU that was after it,
// starts over as if it had been hit. HYPOTHESIS: the parameter names follow the two callers (removePlayer passes 0,
// notifyEventDead 1).
void aiMgr::removeTgtRefer(int player, int onlySelf) {
    for (int i = 0; i < NumChrs; i++) {
        aiChrIdx idx;
        idx.m_idx = i;
        if (get_aiStat(&idx)->m_chrKind != -1 && aiIsRegistered(this, i)) {
            aiInput* input = m_aiInput[i];
            if (input != NULL) {
                if (player == aiChrIdx::GetPlayerNo(&idx) ||
                    (onlySelf == 0 && aiChrIdx::IsValid(&input->m_target) && player == aiChrIdx::GetPlayerNo(&input->m_target)))
                {
                    input->damageStart(NULL, 1, 1);
                }
            }
        }
    }
}

int aiMgr::setDangerZone(Vec2f* p1, Vec2f* p2, int index, bool unk, u8 attr) {
    if (unk || (m_flags & 0x100) == 0) {
        int first;
        int last;
        switch (unk) {
        case 1:
            first = 8;
            last = 0x18;
            break;
        default:
            if (m_stageKind == 0x1F) {
                return -1;
            }
            first = 0;
            last = 8;
            break;
        }
        if (index < first || index >= last) {
            if (index >= 0) {
                return -1;
            }
            index = first;
            for (int i = first; i < last; i++) {
                if (m_dangerAttr[index] == 0) {
                    break;
                }
                index++;
            }
            if ((u32)index >= 0x18) {
                return -1;
            }
        }
        aiDangerZone* zone = &m_dangerZone[index];
        float x1;
        float x0 = p1->m_x;
        x1 = p2->m_x;
        if (x0 > x1) {
            zone->m_maxX = x0;
            zone->m_minX = x1;
        } else {
            zone->m_minX = x0;
            zone->m_maxX = x1;
        }
        float y1;
        float y0 = p1->m_y;
        y1 = p2->m_y;
        if (y0 > y1) {
            zone->m_maxY = y0;
            zone->m_minY = y1;
        } else {
            zone->m_minY = y0;
            zone->m_maxY = y1;
        }
        if (m_dangerAttr[index] == 0) {
            m_numDangerZones++;
            m_dangerAttr[index] = attr | 1;
            zone->m_team = -1;
        }
        return index;
    }
    return -1;
}

void aiMgr::clearDangerZone(int index) {
    if (index == 0 && (m_flags & 0x100) != 0) {
        return;
    }
    int first = 0;
    int last = 0x18;
    switch (index) {
    case 0:
        last = 8;
        break;
    case 1:
        first = 8;
        break;
    }
    for (; first < last; first++) {
        delDangerZone(first);
    }
}

// Danger zones: 24 axis-aligned boxes the CPUs avoid (hazards, projectiles, ...). Slots 0-7 are the stage's zones and
// 8-23 the dynamic ones. m_dangerAttr (one byte per slot, bit 0 = in use, the rest an attribute mask), m_dangerZone (the
// box corners and the team) and m_numDangerZones (the in-use count).
void aiMgr::delDangerZone(int index) {
    if (index < 0 || (u32)index >= 0x18 || m_dangerAttr[index] == 0) {
        return;
    }
    m_dangerAttr[index] = 0;
    m_numDangerZones--;
}

void aiMgr::setDangerAttr(int index, u8 attr) {
    u8 current;
    if (index < 0 || (u32)index >= 0x18 || (current = m_dangerAttr[index]) == 0) {
        return;
    }
    m_dangerAttr[index] = current | attr;
}

void aiMgr::setDangerTeam(int index, int team) {
    if (index < 0 || (u32)index >= 0x18 || m_dangerAttr[index] == 0) {
        return;
    }
    u8* zone = reinterpret_cast<u8*>(this) + index * 0x14;
    *reinterpret_cast<int*>(zone + 0x15C) = team;
}

// Whether a point lies inside an active danger zone (other than the ones registered for the given team, if team >= 0,
// and only those carrying one of the attribute bits, if attr != 0).
bool aiMgr::chkDangerZone(Vec2f* pos, int team, u8 attr) {
    aiMgr* manager = g_aiMgr;
    if (manager->m_numDangerZones != 0) {
        // MATCH-ONLY: the attribute bytes are read through a pointer that starts at the manager, not at m_dangerAttr.
        const u8* base = reinterpret_cast<const u8*>(manager);
        aiDangerZone* zone = manager->m_dangerZone;
        for (int i = 0; i < NumDangerZones; base++, i++, zone++) {
            if (base[offsetof(aiMgr, m_dangerAttr)] != 0 && (team < 0 || zone->m_team != team)) {
                if (attr == 0 || (attr & base[offsetof(aiMgr, m_dangerAttr)]) != 0) {
                    if (!(pos->m_x > zone->m_maxX) && !(pos->m_x < zone->m_minX) && !(pos->m_y > zone->m_maxY) &&
                        !(pos->m_y < zone->m_minY)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

stMadeinAiData* aiMgr::getMadeinAiData(bool includePreparation) {
    if (g_aiMgr->m_stageKind == Stages::Madein && g_Stage != NULL) {
        stMadeinAiData* data = static_cast<stMadeinAiData*>(g_Stage->getMadeinAiData());
        // The stage sets +1 while the microgame is running; +0 exposes its
        // preparation phase only to callers that request it.
        if (data != NULL && (data->m_unk1 != 0 || (includePreparation && data->m_active != 0))) {
            return data;
        }
    }
    return NULL;
}

bool aiMgr::isSmallMap() {
    switch (g_aiMgr->m_stageKind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 9:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1C:
    case 0x1E:
    case 0x21:
    case 0x24:
    case 0x2B:
    case 0x2E:
    case 0x32:
        return true;
    default:
        return false;
    }
}

bool aiMgr::chkNanaForceMove(int player) {
    if (m_aiInput != NULL && player >= 0 && player < 7 && m_aiInput[player + 7] != NULL) {
        aiInput* nana = m_aiInput[player + 7];
        if (nana->m_md == 0x79 && (nana->m_flags & 8) == 0) {
            return true;
        }
    }
    return false;
}

int aiChrIdx::GetPlayerNo(const aiChrIdx* idx) {
    if (idx->m_idx >= 0 && idx->m_idx < 14) {
        return idx->m_idx % 7;
    }
    return idx->m_idx;
}

int aiChrIdx::GetFighterNo(const aiChrIdx* idx) {
    s8 value = idx->m_idx;
    if (value >= 0 && value < 14) {
        return value / 7;
    }
    return 0;
}

bool aiChrIdx::IsValid(const aiChrIdx* idx) {
    return idx->m_idx >= 0;
}

bool aiChrIdx::IsPlayer(const aiChrIdx* idx) {
    bool result = false;
    if (idx->m_idx >= 0) {
        if (idx->m_idx < 14) {
            result = true;
        }
    }
    return result;
}

int aiMgr::getAiCpuTarget(int player) {
    if (player >= 0 && player < 7 && m_aiInput != NULL && m_aiInput[player] != NULL) {
        return m_aiInput[player]->m_target.m_idx;
    }
    return -1;
}

// The attack data of the first enabled CPU that plays ftKind. BYTES: each test reads m_aiInput[i] again (through the
// manager), as the original does; a local copy of the pointer allocates the loop registers differently.
static inline tag_AI_ATK_DATA_HED* aiFindAtkDataHed(aiMgr* mgr, int ftKind) {
    if (mgr->m_aiInput != NULL) {
        for (int i = 0; i < aiMgr::NumChrs; i++) {
            if (mgr->m_aiInput[i] != NULL && (mgr->m_aiInput[i]->m_flags & 0x8000) != 0 &&
                ftKind == mgr->m_aiInput[i]->m_ftKind)
            {
                return (tag_AI_ATK_DATA_HED*)mgr->m_aiInput[i]->m_par.m_atkData;
            }
        }
    }
    return NULL;
}

void* aiMgr::searchAtkData(int ftKind, u32 id) {
    tag_AI_ATK_DATA_HED* hed = aiFindAtkDataHed(this, ftKind);
    if (hed != NULL) {
        return hed->searchAtkData(id);
    }
    return NULL;
}

bool AiClBlock::chk_fl_danger(int team) {
    if ((m_flags & 0x800) != 0) {
        if (team < 0 || team >= 8 || (m_teamMask & (1 << team)) != 0) {
            return true;
        }
    }
    return false;
}

bool aiMgr::chkChildOptionMd(int player) {
    if (player >= 0 && player < 7 && m_aiInput != NULL && m_aiInput[player] != NULL) {
        aiInput* child = m_aiInput[player]->m_child;
        if (child != NULL && child->m_md == 0x79) {
            if ((get_aiStat(&child->m_chrIdx)->m_flags & 0x8000) == 0) {
                return true;
            }
        }
    }
    return false;
}

// Whether the segment from -> to crosses a collision other than ignore.
static inline bool aiChkCross(const Vec2f& from, const Vec2f& to, AiClBlock* ignore) {
    return g_aiMgr->chk_cl_cross(const_cast<Vec2f*>(&from), const_cast<Vec2f*>(&to), 0xFF, NULL, ignore);
}

// Sets box from its corners.
static inline void aiSetBox(clAABBox2D* box, const Vec2f& min, const Vec2f& max) {
    box->m_unk1 = min.m_x;
    box->m_unk2 = min.m_y;
    box->m_unk3 = max.m_x;
    box->m_unk4 = max.m_y;
}

// Keeps a ladder that touches both blocks and from which the near edge of the target can be reached without
// crossing other collisions.
bool chkAreaProc::exec(gfArea* area) {
    if (m_numAreas < 16) {
        clAABBox2D* box = &area->m_aabBox;
        clAABBox2D targetBox;
        aiSetBox(&targetBox, Vec2f(m_target->m_box.m_unk1 - m_width, m_target->m_box.m_unk2 - m_height),
                 Vec2f(m_target->m_box.m_unk3 + m_width, m_target->m_box.m_unk4 + m_height));
        if (box->checkIntersect1(targetBox)) {
            clAABBox2D blockBox;
            aiSetBox(&blockBox, Vec2f(m_block->m_box.m_unk1 - m_width, m_block->m_box.m_unk2 - m_height),
                     Vec2f(m_block->m_box.m_unk3 + m_width, m_block->m_box.m_unk4 + m_height));
            if (box->checkIntersect1(blockBox)) {
                Vec2f to;
                Vec2f from;
                from.m_x = 0.5f * (box->m_unk1 + box->m_unk3);
                if (from.m_x > 0.5f * (m_target->m_edgeL.m_x + m_target->m_edgeR.m_x)) {
                    to = m_target->m_edgeR;
                    to.m_x += 1.0f;
                } else {
                    to = m_target->m_edgeL;
                    to.m_x -= 1.0f;
                }
                to.m_y += 3.0f;
                if (to.m_y < box->m_unk2) {
                    from.m_y = box->m_unk2;
                } else if (to.m_y > box->m_unk4) {
                    from.m_y = box->m_unk4;
                } else {
                    from.m_y = to.m_y;
                }
                // A ladder whose straight path is blocked still counts when the target edge is close enough to be
                // reached with one step across and one step up.
                if (!aiChkCross(from, to, m_block) ||
                    (__fabsf(to.m_x - from.m_x) < 0.5f * m_width && to.m_y - from.m_y < 0.8f * m_height &&
                     !aiChkCross(from, Vec2f(to.m_x, from.m_y), m_block) &&
                     !aiChkCross(Vec2f(to.m_x, from.m_y), to, m_block)))
                {
                    m_areas[m_numAreas] = area;
                    m_numAreas++;
                }
            }
        }
    }
    return true;
}

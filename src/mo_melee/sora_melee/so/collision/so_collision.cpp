#define SO_COLLISION_CTOR_DTOR
#include <so/collision/so_collision_group_impl.h>
#include <cl/cl_collision.h>
#include <so/team/so_team.h>
#include <types.h>

// TODO: clean up: the clManager instance still has its placeholder name (st_loader_manager.cpp refers to it by it).
extern clManager* lbl_27_bss_8;

static inline clManager* getClManager() {
    if (lbl_27_bss_8 == NULL) {
        lbl_27_bss_8 = new (Heaps::System) clManager;
    }
    return lbl_27_bss_8;
}

// The log entry as this group sees it: an entry of a referenced log group lives in the manager.
static inline soCollisionLog* getLogEntry(soCollisionGroupImpl& group, soCollisionLog* log) {
    if (group.isRefLogGroup() == true) {
        return soCollisionManagerGetLog(getCollisionManager(), (u16)log->m_30); // TODO: clean up: m_30 is the entry's index in the manager
    }
    return log;
}

soCollision::soCollision(int taskId, gfTask::Category taskCategory, int kind, int unk4,
                         soArray<soCollisionGroup>* collisionGroupArray, bool unk6) {
    m_kind = unk4;
    m_indirectTeam = kind;
    m_collisionGroupArray = collisionGroupArray;
    m_taskId = taskId;
    m_taskCategory = taskCategory;
    m_isNoTeam = false;
    _20[0] = unk6; // TODO: clean up: name the flag at 0x14
}

soCollision::~soCollision() {
    clean();
}

void soCollision::clean() {
    for (int i = 0; i < m_collisionGroupArray->size(); i++) {
        nw4r::ut::List* list = &getGroup(m_collisionGroupArray, i).m_collisionList;
        while (list->numObjects != 0) {
            newCollision* primitive = (newCollision*)nw4r::ut::List_GetNext(list, NULL);
            nw4r::ut::List_Remove(list, primitive);
            getClManager()->freeCollision(primitive->getType(), primitive);
        }
    }
    initLogAll();
    initPastLogAll(false);
}

newCollision* soCollision::getCollision(u32 index, u32 groupIndex) const {
    return (newCollision*)nw4r::ut::List_GetNth(&getGroup(m_collisionGroupArray, groupIndex).m_collisionList, index);
}

// Clears the hit flag of every collision primitive of the group.
// Makes the group's primitive at index the given type (true when it had to be replaced); missing primitives up to the
// index are appended.
bool soCollision::allocateCollision(u32 index, bool type, u32 groupIndex) {
    nw4r::ut::List* list;
    newCollision* collision;
    int currentType;
    void* next;
    int count;
    list = &getGroup(m_collisionGroupArray, groupIndex).m_collisionList;
    count = list->numObjects;
    if ((int)index < count) {
        currentType = ((newCollision*)nw4r::ut::List_GetNth(&getGroup(m_collisionGroupArray, groupIndex).m_collisionList, index))
                              ->getType();
        if (currentType == type) {
            return false;
        }
        next = nw4r::ut::List_GetNext(list, nw4r::ut::List_GetNth(list, index));
        collision =
            (newCollision*)nw4r::ut::List_GetNth(&getGroup(m_collisionGroupArray, groupIndex).m_collisionList, index);
        nw4r::ut::List_Remove(&getGroup(m_collisionGroupArray, groupIndex).m_collisionList, collision);
        getClManager()->freeCollision(currentType, collision);
        nw4r::ut::List_Insert(list, next, getClManager()->allocateCollision(type));
        return true;
    }
    for (index++; count < (int)index; count++) {
        nw4r::ut::List_Append(list, getClManager()->allocateCollision(type));
    }
    return false;
}

void soCollision::initCheck(u32 groupIndex) {
    nw4r::ut::List* list = &getGroup(m_collisionGroupArray, groupIndex).m_collisionList;
    for (newCollision* collision = NULL; (collision = (newCollision*)nw4r::ut::List_GetNext(list, collision)) != NULL;) {
        collision->m_isActive = false;
    }
}

void soCollision::initLog(u32 groupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).initLog();
}

// Moves this frame's log entries into the past log (absolute hits are dropped) and, unless stopped, ages the past log: an
// entry whose remaining frames (0x1C) run out is returned to the collision manager.
// TODO: clean up: soCollisionLog reads its frame count signed (m_life); this reads it unsigned.
void soCollision::updatePastLog(bool isStop, u32 groupIndex) {
    soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, groupIndex);
    nw4r::ut::List* logList = group.m_refLogList;
    nw4r::ut::List* pastLogList = group.m_refPastLogList;
    soCollisionLog* log = (soCollisionLog*)nw4r::ut::List_GetNext(logList, NULL);
    while (log != NULL) {
        soCollisionLog* next = (soCollisionLog*)nw4r::ut::List_GetNext(logList, log);
        if ((u8)log->_38 == group.m_logGroupKey) {
            nw4r::ut::List_Remove(logList, log);
            if (!log->m_isAbsolute) {
                nw4r::ut::List_Append(pastLogList, log);
            }
        }
        log = next;
    }
    if (group.isRefLogGroup() == true) {
        group.removeLog(&group.m_logList, true, false);
    }
    if (!isStop) {
        soCollisionLog* past = (soCollisionLog*)nw4r::ut::List_GetNext(pastLogList, NULL);
        while (past != NULL) {
            soCollisionLog* next = (soCollisionLog*)nw4r::ut::List_GetNext(pastLogList, past);
            if ((u8)past->_38 == group.m_logGroupKey) {
                u16& frames = *(u16*)&past->m_life;
                if (frames != 0 && --frames == 0) {
                    nw4r::ut::List_Remove(pastLogList, past);
                    soCollisionManagerFreeLog(getCollisionManager(), past);
                }
            }
            past = next;
        }
    }
}

void soCollision::initLogAll() {
    for (int i = 0; i < m_collisionGroupArray->size(); i++) {
        getGroup(m_collisionGroupArray, i).initLog();
    }
}

void soCollision::initPastLog(u32 groupIndex, bool keep) {
    soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, groupIndex);
    group.removeLog(group.m_refPastLogList, true, keep);
    group.removeLog(group.m_refCheckList, true, keep);
}

void soCollision::initPastLogAll(u32 keep) {
    for (int i = 0; i < m_collisionGroupArray->size(); i++) {
        soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, i);
        group.removeLog(group.m_refPastLogList, true, keep);
        group.removeLog(group.m_refCheckList, true, keep);
    }
}

void soCollision::invalidLog(soCollisionLog* collisionLog, u32 groupIndex) {
    if (getGroup(m_collisionGroupArray, groupIndex).isRefLogGroup() == true) {
        collisionLog = soCollisionManagerGetLog(getCollisionManager(), (u16)collisionLog->m_30);
    }
    nw4r::ut::List_Remove(getGroup(m_collisionGroupArray, groupIndex).m_refLogList, collisionLog);
    soCollisionManagerFreeLog(getCollisionManager(), collisionLog);
}

// HYPOTHESIS: names (the map leaves both unnamed); they write the entry as the group sees it.
// TODO: clean up: declare these as soCollision members in so/collision/so_collision.h.
void soCollisionResetLogTaskId(soCollision* collision, soCollisionLog* collisionLog, u32 groupIndex) {
    soCollisionLog* log = getLogEntry(getGroup(collision->m_collisionGroupArray, groupIndex), collisionLog);
    log->m_taskId = -1;
}

void soCollisionSetLogLife(soCollision* collision, soCollisionLog* collisionLog, int life, u32 groupIndex) {
    soCollisionLog* log = getLogEntry(getGroup(collision->m_collisionGroupArray, groupIndex), collisionLog);
    log->m_life = life;
}


// HYPOTHESIS: the field at 0x4 is the team accessor of the owner (slot 0x10 gives the team number), not an int.
class soCollisionTeamView {
public:
    virtual void v8();
    virtual void vC();
    virtual s8 getTeamNo();
};

// Records a hit by another collision's group into this group's past log.
void soCollision::addPastLog(soCollision* collision, u32 index, u32 groupIndex) {
    int taskId;
    int kind;
    u8 situation;
    soCollisionLog* log;
    log = soCollisionManagerAllocateLog(getCollisionManager());
    situation = getGroup(collision->m_collisionGroupArray, index).m_situation;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    kind = collision->m_kind;
    const s8 teamNo = (*(soCollisionTeamView**)&collision->m_indirectTeam)->getTeamNo();
    const u8 taskCategory = collision->m_taskCategory;
    taskId = collision->m_taskId;
    *(int*)&log->_spacer[8] = getGroup(collision->m_collisionGroupArray, index).m_id; // TODO: clean up: name the group id field
    log->m_taskId = taskId;
    log->m_taskCategory = taskCategory;
    log->m_teamNo = teamNo;
    log->m_kind = kind;
    log->_35 = 0;
    log->m_life = 0;
    log->m_collsionIndex = 0;
    log->m_damageIndex = 0;
    log->m_30 = 0;
    log->_38 = 0;
    log->m_pos = zero;
    log->m_isAbsolute = false;
    log->_40 = 1;
    log->_41 = false;
    log->_42 = situation;
    nw4r::ut::List_Append(getGroup(m_collisionGroupArray, groupIndex).m_refPastLogList, log);
}

void* soCollision::getLogList(u32 groupIndex) {
    return &getGroup(m_collisionGroupArray, groupIndex).m_logList;
}

void soCollision::setPosX(float posX, u32 groupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).m_posX = posX;
}

float soCollision::getPosX(u32 groupIndex) const {
    return getGroup(m_collisionGroupArray, groupIndex).m_posX;
}

// The collision situation of each situation kind (0 ground, 7 the last kind, everything else air).
// HYPOTHESIS: indexed by SituationKind.
static soCollision::Situation s_situationTable[8] = {
    soCollision::Situation_Ground, soCollision::Situation_Air, soCollision::Situation_Air, soCollision::Situation_Air,
    soCollision::Situation_Air,    soCollision::Situation_Air, soCollision::Situation_Air, soCollision::Situation_ODD,
};

soCollision::Situation soCollision::getSituation(int situation) {
    return s_situationTable[situation];
}

void soCollision::updateGroup(float posX, float posY, u32 groupIndex) {
    soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, groupIndex);
    group.m_posX = posX;
    group.m_posY = posY;
}

// HYPOTHESIS: the same with the situation the group's hits count for.
void soCollisionUpdateGroupSituation(soCollision* collision, float posX, float posY, u32 groupIndex, u8 situation) {
    soCollisionGroupImpl& group = getGroup(collision->m_collisionGroupArray, groupIndex);
    group.m_posX = posX;
    group.m_posY = posY;
    getGroup(collision->m_collisionGroupArray, groupIndex).m_situation = situation;
}

void soCollisionSetGroupUnk50(soCollision* collision, float value, u32 groupIndex) {
    getGroup(collision->m_collisionGroupArray, groupIndex).m_unk50 = value;
}

void soCollision::initAbsolute(u32 groupIndex) {
    nw4r::ut::List_Init(&getGroup(m_collisionGroupArray, groupIndex).m_absoluteList, 0x10);
    _17[1] = false; // TODO: clean up: name the "has absolute" flag at 0x12
}

// HYPOTHESIS: name; appends an absolute (always hitting) entry to the group.
void soCollisionAddAbsolute(soCollision* collision, u32 groupIndex, void* absolute) {
    nw4r::ut::List_Append(&getGroup(collision->m_collisionGroupArray, groupIndex).m_absoluteList, absolute);
    collision->_17[1] = true;
}

void soCollision::refLogGroup(u32 groupIndex, u32 logGroupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).refLogGroup(logGroupIndex);
}

void soCollision::unRefLogGroup(u32 groupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).initLog();
    getGroup(m_collisionGroupArray, groupIndex).unRefLogGroup();
}

bool soCollision::isRefLogGroup(u32 groupIndex) {
    return getGroup(m_collisionGroupArray, groupIndex).isRefLogGroup();
}

void soCollision::useLogGroup(u32 groupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).useLogGroup();
}

void soCollision::unUseLogGroup(u32 groupIndex) {
    getGroup(m_collisionGroupArray, groupIndex).unUseLogGroup();
}

bool soCollision::isUseLogGroup(u32 groupIndex) {
    return getGroup(m_collisionGroupArray, groupIndex).isUseLogGroup();
}

// HYPOTHESIS: name. Whether the other collision's group already logged a hit by this collision's group (this frame or in
// its past log); a past entry of the other side's own kind that was taken in the air (situation 1) while this group is on
// the ground is dropped instead.
// TODO: clean up: name the log fields used here (0x8 the group id, 0x2A the situation).
bool soCollisionIsLogged(soCollision* collision, u32 index, soCollision* other, u32 otherGroupIndex) {
    u8 situation;
    nw4r::ut::List* pastLogList;
    soCollisionLog* log;
    u32 groupId;
    nw4r::ut::List* logList;
    log = NULL;
    groupId = getGroup(collision->m_collisionGroupArray, index).m_id;
    logList = getGroup(other->m_collisionGroupArray, otherGroupIndex).m_refLogList;
    while ((log = (soCollisionLog*)nw4r::ut::List_GetNext(logList, log)) != NULL) {
        if (*(u32*)&log->_spacer[8] == groupId ||
            ((u32)collision->m_taskId == (u32)log->m_taskId && collision->m_kind != log->m_kind)) {
            return true;
        }
    }
    situation = getGroup(collision->m_collisionGroupArray, index).m_situation;
    pastLogList = getGroup(other->m_collisionGroupArray, otherGroupIndex).m_refPastLogList;
    soCollisionLog* past = (soCollisionLog*)nw4r::ut::List_GetNext(pastLogList, NULL);
    while (past != NULL) {
        soCollisionLog* next = (soCollisionLog*)nw4r::ut::List_GetNext(pastLogList, past);
        if (*(u32*)&past->_spacer[8] == groupId ||
            ((u32)collision->m_taskId == (u32)past->m_taskId && collision->m_kind != past->m_kind)) {
            if ((u8)past->_42 == 1 && situation == 0 && collision->m_kind == past->m_kind) {
                nw4r::ut::List_Remove(pastLogList, past);
                soCollisionManagerFreeLog(getCollisionManager(), past);
            } else {
                return true;
            }
        }
        past = next;
    }
    return false;
}

// Registers the collision for this frame's checks and recomputes each group's bounding box from its active primitives.
void soCollision::addCheckList() {
    soCollisionManagerAddCheckList(getCollisionManager(), this, m_kind);
    int n = m_collisionGroupArray->size();
    for (int i = 0; i < n; i++) {
        newCollision* primitive = NULL;
        soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, i);
        float* bbox = group.m_bbox;
        bbox[0] = bbox[1] = bbox[2] = 3.4028235e38f;
        bbox[3] = bbox[4] = bbox[5] = -3.4028235e38f;
        nw4r::ut::List* list = &getGroup(m_collisionGroupArray, i).m_collisionList;
        while ((primitive = (newCollision*)nw4r::ut::List_GetNext(list, primitive)) != NULL) {
            if (primitive->m_isActive == true) {
                primitive->updateBBox(bbox);
            }
        }
    }
}

// An entry of a group's absolute list: the target of an absolute (always hitting) attack.
// HYPOTHESIS: type and field names; it is the part of soCollisionAttackAbsolute from 0x40 on that
// soCollisionAttackModuleImpl hands to soCollisionAddAbsolute.
struct soCollisionAbsoluteView {
    int m_taskId;          // 0x00
    Vec3f m_pos;           // 0x04
    nw4r::ut::Link m_link; // 0x10
    int m_kind;            // 0x18
    u16 m_groupIndex;      // 0x1C
    u8 m_targetIndex;      // 0x1E
    u8 m_index;            // 0x1F
};

// Logs the absolute hits of this collision into the groups of the collision they are aimed at.
void soCollision::fn_27_36DC0(soCollision* other) {
    int taskId;
    u8 taskCategory;
    int kind;
    u8 collisionIndex;
    u8 damageIndex;
    u8 situation;
    soCollisionLog* log;
    if ((u8)_17[1] == true) {
        for (int i = 0; i < m_collisionGroupArray->size(); i++) {
            soCollisionAbsoluteView* absolute = NULL;
            nw4r::ut::List* list = &getGroup(m_collisionGroupArray, i).m_absoluteList;
            while ((absolute = (soCollisionAbsoluteView*)nw4r::ut::List_GetNext(list, absolute)) != NULL) {
                if ((u32)absolute->m_taskId == (u32)other->m_taskId && absolute->m_kind == other->m_kind) {
                    Vec3f pos = other->getCollision(absolute->m_targetIndex, absolute->m_groupIndex)->getCenterPos();
                    log = soCollisionManagerAllocateLog(getCollisionManager());
                    situation = getGroup(m_collisionGroupArray, i).m_situation;
                    damageIndex = absolute->m_targetIndex;
                    collisionIndex = absolute->m_index;
                    kind = m_kind;
                    const int teamNo = (*(soTeam**)&m_indirectTeam)->getNo();
                    taskCategory = m_taskCategory;
                    taskId = m_taskId;
                    *(int*)&log->_spacer[8] = getGroup(m_collisionGroupArray, i).m_id; // TODO: clean up: name the group id field
                    log->m_taskId = taskId;
                    log->m_taskCategory = taskCategory;
                    log->m_teamNo = teamNo;
                    log->m_kind = kind;
                    log->_35 = i;
                    log->m_life = 0;
                    log->m_collsionIndex = collisionIndex;
                    log->m_damageIndex = damageIndex;
                    log->m_30 = 0;
                    log->_38 = 0;
                    log->m_pos = pos;
                    log->m_isAbsolute = true;
                    log->_40 = 0;
                    log->_41 = false;
                    log->_42 = situation;
                    getGroup(other->m_collisionGroupArray, absolute->m_groupIndex).addLog(log, false);
                }
            }
        }
    }
}

// TODO: clean up: m_indirectTeam holds the team accessor of the owner.
static inline soTeam* getTeam(soCollision* collision) {
    return *(soTeam**)&collision->m_indirectTeam;
}

static inline int get2ndTeamNo(soCollision* collision) {
    return getTeam(collision)->get2nd();
}

// Whether the two collisions belong to the same task or the same team (they never hit each other then).
static inline bool isSameSide(soCollision* collision, soCollision* other) {
    if ((u32)collision->m_taskId == (u32)other->m_taskId) {
        return true;
    }
    if (!collision->m_isNoTeam && !other->m_isNoTeam) {
        int teamNo = getTeam(collision)->getNo();
        if (teamNo != -1 && teamNo == getTeam(other)->getNo()) {
            return true;
        }
        if (get2ndTeamNo(collision) != -1 && get2ndTeamNo(collision) == get2ndTeamNo(other)) {
            return true;
        }
    }
    return false;
}

static inline bool hasActiveCollision(soCollision* collision, u32 groupIndex) {
    newCollision* primitive = NULL;
    nw4r::ut::List* list = &getGroup(collision->m_collisionGroupArray, groupIndex).m_collisionList;
    while ((primitive = (newCollision*)nw4r::ut::List_GetNext(list, primitive)) != NULL) {
        if (primitive->m_isActive == true) {
            return true;
        }
    }
    return false;
}

static inline bool isOverlapBBox(soCollision* collision, u32 groupIndex, soCollision* other, u32 otherGroupIndex) {
    soCollisionGroupImpl& otherGroup = getGroup(other->m_collisionGroupArray, otherGroupIndex);
    soCollisionGroupImpl& group = getGroup(collision->m_collisionGroupArray, groupIndex);
    if (group.m_bbox[3] < otherGroup.m_bbox[0] || otherGroup.m_bbox[3] < group.m_bbox[0] ||
        group.m_bbox[4] < otherGroup.m_bbox[1] || otherGroup.m_bbox[4] < group.m_bbox[1] ||
        group.m_bbox[5] < otherGroup.m_bbox[2] || otherGroup.m_bbox[5] < group.m_bbox[2]) {
        return false;
    }
    return true;
}

// HYPOTHESIS: 0x50 is the direction a group can be hit from (0 any; the map names its setter setCheckLr) and 0x54 the
// facing direction of the group.
static inline bool isCheckLr(soCollision* collision, u32 groupIndex, soCollision* other, u32 otherGroupIndex) {
    if (0.0f != getGroup(collision->m_collisionGroupArray, groupIndex).m_unk50 &&
        getGroup(collision->m_collisionGroupArray, groupIndex).m_unk50 *
                getGroup(other->m_collisionGroupArray, otherGroupIndex).m_posY > 0.0f) {
        return false;
    }
    if (0.0f != getGroup(other->m_collisionGroupArray, otherGroupIndex).m_unk50 &&
        getGroup(other->m_collisionGroupArray, otherGroupIndex).m_unk50 *
                getGroup(collision->m_collisionGroupArray, groupIndex).m_posY > 0.0f) {
        return false;
    }
    return true;
}

// Whether the group's near-hit list already has an entry of the other collision's group.
static inline bool isInCheckList(soCollision* collision, u32 groupIndex, soCollision* other, u32 otherGroupIndex) {
    soCollisionLog* log = NULL;
    u32 groupId = getGroup(other->m_collisionGroupArray, otherGroupIndex).m_id;
    nw4r::ut::List* list = getGroup(collision->m_collisionGroupArray, groupIndex).m_refCheckList;
    while ((log = (soCollisionLog*)nw4r::ut::List_GetNext(list, log)) != NULL) {
        if (*(u32*)&log->_spacer[8] == groupId ||
            ((u32)other->m_taskId == (u32)log->m_taskId && other->m_kind != log->m_kind)) {
            return true;
        }
    }
    return false;
}

static inline bool isNearLogged(soCollision* collision, u32 groupIndex, soCollision* other, u32 otherGroupIndex,
                                bool* isAddCheck) {
    if ((u8)collision->_20[0] == true) {
        if (isInCheckList(collision, groupIndex, other, otherGroupIndex) == true) {
            return true;
        }
        *isAddCheck = true;
    }
    return false;
}

static inline void setLog(soCollisionLog* log, int groupId, int taskId, u8 taskCategory, s8 teamNo, int kind, u8 groupIndex,
                          u8 collisionIndex, u8 damageIndex, const Vec3f& pos, char unk40, bool isNear, u8 situation) {
    *(int*)&log->_spacer[8] = groupId; // TODO: clean up: name the group id field
    log->m_taskId = taskId;
    log->m_taskCategory = taskCategory;
    log->m_teamNo = teamNo;
    log->m_kind = kind;
    log->_35 = groupIndex;
    log->m_life = 0;
    log->m_collsionIndex = collisionIndex;
    log->m_damageIndex = damageIndex;
    log->m_30 = 0;
    log->_38 = 0;
    log->m_pos = pos;
    log->m_isAbsolute = false;
    log->_40 = unk40;
    log->_41 = isNear;
    log->_42 = situation;
}

void soCollision::check(soCollision* other, bool isCheckNear) {
    if (other == this) {
        return;
    }
    if (!isSameSide(this, other)) {
        int groupNum = m_collisionGroupArray->size();
        for (int i = 0; i < groupNum; i++) {
            if (hasActiveCollision(this, i) == true) {
                soCollisionGroupImpl& group = getGroup(m_collisionGroupArray, i);
                int otherGroupNum = other->m_collisionGroupArray->size();
                for (int j = 0; j < otherGroupNum; j++) {
                    if (hasActiveCollision(other, j) == true && isOverlapBBox(this, i, other, j) == true &&
                        !soCollisionIsLogged(this, i, other, j) && !soCollisionIsLogged(other, j, this, i) &&
                        isCheckLr(this, i, other, j) == true) {
                        newCollision* primitive = NULL;
                        soCollisionGroupImpl& otherGroup = getGroup(other->m_collisionGroupArray, j);
                        for (int index = 0;
                             (primitive = (newCollision*)nw4r::ut::List_GetNext(&group.m_collisionList, primitive)) != NULL;
                             index++) {
                            bool isEnd = false;
                            newCollision* otherPrimitive = NULL;
                            bool isLogged = false;
                            for (int otherIndex = 0; (otherPrimitive = (newCollision*)nw4r::ut::List_GetNext(
                                                          &otherGroup.m_collisionList, otherPrimitive)) != NULL;
                                 otherIndex++) {
                                if (primitive->check(otherPrimitive, 1) == true) {
                                    bool isNear;
                                    bool isAddCheck;
                                    bool isAddOtherCheck;
                                    isAddOtherCheck = false;
                                    isAddCheck = false;
                                    isNear = false;
                                    if (isCheckNear == true) {
                                        isNear = primitive->m_distance < 0.1f;
                                        if (isNear == true) {
                                            if (isLogged == true) {
                                                continue;
                                            }
                                            if (isNearLogged(this, i, other, j, &isAddCheck) == true ||
                                                isNearLogged(other, j, this, i, &isAddOtherCheck) == true) {
                                                isLogged = true;
                                                continue;
                                            }
                                        }
                                    }
                                    Vec3f hitPos = primitive->m_hitPos;
                                    soCollisionLog* log = soCollisionManagerAllocateLog(getCollisionManager());
                                    setLog(log, otherGroup.m_id, other->m_taskId, other->m_taskCategory,
                                           getTeam(other)->getNo(), other->m_kind, j, otherIndex, index, hitPos, 1, isNear,
                                           otherGroup.m_situation);
                                    group.addLog(log, isAddCheck);
                                    log = soCollisionManagerAllocateLog(getCollisionManager());
                                    setLog(log, group.m_id, m_taskId, m_taskCategory, getTeam(this)->getNo(), m_kind, i,
                                           index, otherIndex, hitPos, 0, isNear, group.m_situation);
                                    otherGroup.addLog(log, isAddOtherCheck);
                                    if (!isNear) {
                                        isEnd = true;
                                        break;
                                    }
                                }
                            }
                            if (isEnd == true) {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    fn_27_36DC0(other);
    other->fn_27_36DC0(this);
}

int soCollision::getKind() {
    return m_kind;
}

// BYTES: expand the event unit and its two array destructors in the manager.
#define SO_COLLISION_MANAGER_IMPL
#define SO_EVENT_UNIT_WRAPPER_LOCAL_ID
#define SO_ARRAY_VECTOR_INLINE_DTOR
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN
#define WN_EVENT_UNIT_DTOR_INLINE
#include <so/collision/so_collision_group_impl.h>
#include <nw4r/ut/ut_algorithm.h>
#include <types.h>

template <>
inline soInstanceManagerSimpleEntity<soEventUnit*, soArrayVector<soInstanceUnit<soEventUnit*>, 255> >::~soInstanceManagerSimpleEntity() {
}

extern const char lbl_27_data_4B88[];
// Each row pairs two check lists; the flag at +9 turns on the near-hit test of soCollision::check.
extern const struct {
    int unk0;
    int unk4;
    u8 unk8;
    bool m_isCheckNear;
    u8 unkA[2];
} lbl_27_data_4B00[11];

soCollisionManager::soCollisionManager()
    : gfTask(lbl_27_data_4B88, Category_SoCollision, 0, 13, true),
      m_logs(NULL), m_logGroups(NULL), unkB4(0), unkB8(0),
      unk8D4(&m_eventUnitList), unk8E8(unk8D4.getManageId(), -1) {
    // BYTES: the constructor tracks a byte offset alongside the list index.
    int i = 0;
    int offset = 0;
    for (; i < 7; ++i, offset += sizeof(nw4r::ut::List)) {
        void* list = nw4r::ut::AddOffsetToPtr(m_checkLists, offset);
        nw4r::ut::List_Init(static_cast<nw4r::ut::List*>(list), 0x18);
    }
    nw4r::ut::List_Init(&m_freeLogList, 0);
    nw4r::ut::List_Init(&m_freeLogGroupList, 0x2C);
}

// The collision manager is the first unit that needs the weak copy of the event manage module's id getter.
inline s16 soEventManageModuleImpl::getManageId() {
    return m_manageId;
}

soCollisionManager::~soCollisionManager() {
    delete[] m_logs;
    delete[] m_logGroups;
    ::g_soCollisionManager = NULL;
}

extern float lbl_27_data_4B84;

// The stage object supplies the two pool capacities and the settings at +0xB8 and +0xB4.
void soCollisionManager::initialize(int logCount, int groupCount, u8 arg3, int arg4) {
    m_logs = new (Heaps::System) soCollisionLog[logCount];
    for (int i = 0; i < logCount; i++) {
        nw4r::ut::List_Append(&m_freeLogList, &m_logs[i]);
    }
    m_logGroups = new (Heaps::System) soCollisionLogGroup[groupCount];
    for (int i = 0; i < groupCount; i++) {
        m_logGroups[i].m_index = i;
        m_logGroups[i].m_refCount = 0;
        m_logGroups[i].m_useCount = 0;
        m_logGroups[i].m_isLeaveFree = false;
        nw4r::ut::List_Init(&m_logGroups[i].m_logList, 0);
        nw4r::ut::List_Init(&m_logGroups[i].m_pastLogList, 0);
        nw4r::ut::List_Init(&m_logGroups[i].m_checkList, 0);
        nw4r::ut::List_Append(&m_freeLogGroupList, &m_logGroups[i]);
    }
    unkB8 = arg3;
    unkB4 = arg4;
    lbl_27_data_4B84 = 3.402823466e+38f;
}

void soCollisionManager::processCollision() {
    for (int i = 0; i < 11; i++) {
        int first = lbl_27_data_4B00[i].unk0;
        int second = lbl_27_data_4B00[i].unk4;
        bool isCheckNear = lbl_27_data_4B00[i].m_isCheckNear;
        nw4r::ut::List* a = &m_checkLists[first];
        nw4r::ut::List* b = &m_checkLists[second];
        soCollision* lhs = NULL;
        while ((lhs = static_cast<soCollision*>(nw4r::ut::List_GetNext(a, lhs))) != NULL) {
            soCollision* rhs = first == second ? lhs : NULL;
            while ((rhs = static_cast<soCollision*>(nw4r::ut::List_GetNext(b, rhs))) != NULL) {
                lhs->check(rhs, isCheckNear);
            }
        }
    }
}

void soCollisionManagerAddCheckList(soCollisionManager* manager, soCollision* collision, int kind) {
    nw4r::ut::List_Append(&manager->m_checkLists[kind], collision);
}

void soCollisionManagerClearCheckList(soCollisionManager* manager) {
    int i = 0;
    nw4r::ut::List* list = manager->m_checkLists;
    for (; i < 7; i++, list++) {
        nw4r::ut::List_Init(list, 0x18);
    }
}

soCollisionLog* soCollisionManagerAllocateLog(soCollisionManager* manager) {
    soCollisionLog* log = (soCollisionLog*)nw4r::ut::List_GetPrev(&manager->m_freeLogList, NULL);
    nw4r::ut::List_Remove(&manager->m_freeLogList, log);
    return log;
}

void soCollisionManagerFreeLog(soCollisionManager* manager, void* log) {
    nw4r::ut::List_Append(&manager->m_freeLogList, log);
}

u32 soCollisionManagerGetLogIndex(soCollisionManager* manager, soCollisionLog* log) {
    return (u32)((u8*)log - (u8*)manager->m_logs) / sizeof(soCollisionLog);
}

soCollisionLog* soCollisionManagerGetLog(soCollisionManager* manager, int index) {
    return &manager->m_logs[index];
}

int soCollisionManager::allocateLogGroup() {
    soCollisionLogGroup* group = (soCollisionLogGroup*)nw4r::ut::List_GetPrev(&m_freeLogGroupList, NULL);
    nw4r::ut::List_Remove(&m_freeLogGroupList, group);
    return group->m_index;
}

void soCollisionManager::freeLogGroup(int logGroup) {
    nw4r::ut::List_Append(&m_freeLogGroupList, &m_logGroups[logGroup]);
}

u8 soCollisionManagerRefLogGroup(soCollisionManager* manager, int logGroup, int* groupId) {
    soCollisionLogGroup* group = &manager->m_logGroups[logGroup];
    u8 key = group->m_refCount;
    if (key == 0) {
        group->m_groupId = *groupId;
        group->m_useCount = 0;
    } else {
        *groupId = group->m_groupId;
    }
    group->m_refCount = group->m_refCount + 1;
    return key;
}

#pragma opt_loop_invariants off
void soCollisionManagerReleaseLogGroup(soCollisionManager* manager, int logGroup) {
    soCollisionLogGroup* group = &manager->m_logGroups[logGroup];
    while (group->m_logList.numObjects != 0) {
        void* log = nw4r::ut::List_GetNext(&group->m_logList, NULL);
        nw4r::ut::List_Remove(&group->m_logList, log);
        soCollisionManagerFreeLog(manager, log);
    }
    while (group->m_pastLogList.numObjects != 0) {
        void* log = nw4r::ut::List_GetNext(&group->m_pastLogList, NULL);
        nw4r::ut::List_Remove(&group->m_pastLogList, log);
        soCollisionManagerFreeLog(manager, log);
    }
    while (group->m_checkList.numObjects != 0) {
        void* log = nw4r::ut::List_GetNext(&group->m_checkList, NULL);
        nw4r::ut::List_Remove(&group->m_checkList, log);
        soCollisionManagerFreeLog(manager, log);
    }
    group->m_isLeaveFree = false;
}
#pragma opt_loop_invariants reset

void soCollisionManagerUnRefLogGroup(soCollisionManager* manager, int logGroup) {
    manager->m_logGroups[logGroup].m_refCount = manager->m_logGroups[logGroup].m_refCount - 1;
    if (manager->m_logGroups[logGroup].m_refCount == 0 && manager->m_logGroups[logGroup].m_isLeaveFree) {
        soCollisionManagerReleaseLogGroup(manager, logGroup);
    }
}

void soCollisionManager::leaveFreeRefLogGroup(int logGroup) {
    soCollisionLogGroup* group = &m_logGroups[logGroup];
    if (group->m_refCount == 0) {
        soCollisionManagerReleaseLogGroup(this, logGroup);
    } else {
        group->m_isLeaveFree = true;
    }
}

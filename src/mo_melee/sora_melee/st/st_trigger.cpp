#define ST_TRIGGER_IMPL
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure2_gimmick_data.h>
#include <st/st_trigger.h>
#include <ad/ad_keep_manager.h>
#include <gm/gm_global.h>
#include <mt/mt_ps_minmax.h>
#include <st/stage.h>
#include <string.h>
#include <types.h>

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {

    void fn_27_235514(stObsTriggerSquareWindCB* windCB, grGimmickWindData2nd* wnd, s32 p2);


    extern char lbl_27_data_4BCF8[];
    void* __dynamic_cast(void* ptr, long vtblOffset, const void* target, const void* source, int isRef);

} // extern "C"

// HYPOTHESIS: layouts of the stage's enemy/item creators, only the fields stTriggerMng reads.
struct stTriggerEnemyInfo {
    char _pad0[0x1C];
    u16 m_emKindId;
    char _pad1E[0x65 - 0x1E];
    u8 unk65;
    char _pad66[2];
    u8 unk68;
    char _pad69[0x74 - 0x69];
    u8 unk74;
    char _pad75[0x7C - 0x75];
    u16 m_kindId;
    char _pad7E;
    u8 unk7F;
};

struct stTriggerEnemyCreator {
    char _pad0[0x90];
    stTriggerEnemyInfo* m_info;
};

struct stTriggerItemInfo {
    char _pad0[8];
    u32 m_genId;
};

struct stTriggerItemCreator {
    char _pad0[0xC];
    int m_state;
    stTriggerItemInfo* m_info;
};

void stTriggerMng::addEnemyCreatePointerList(stTriggerEnemyCreator* creator) {
    m_enemyCreateList[m_enemyCreateNum] = creator;
    m_enemyCreateNum++;
}

void stTriggerMng::addItemCreatePointerList(stTriggerItemCreator* creator) {
    m_itemCreateList[m_itemCreateNum] = creator;
    m_itemCreateNum++;
}

stTrigger* stTriggerMng::getAdvTriggerFromID(int triggerId, u8 keepKind) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_id == triggerId && trigger->m_keepKind == keepKind) {
            return trigger;
        }
    }
    return NULL;
}

stTrigger* stTriggerMng::getAdvTriggerFromID(stTriggerData* triggerData) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_id == triggerData->m_triggerId && trigger->m_keepKind == triggerData->m_keepKind) {
            return trigger;
        }
    }
    return NULL;
}

void stTriggerMng::eraseObsTrigger(stObsTriggerCB* obsTrigger) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_obsTriggerCB == obsTrigger) {
            trigger->m_isErase = true;
        }
    }
}

void stTriggerMng::eraseActTrigger(stTriggerCB* actTrigger) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->unk20 == actTrigger) {
            trigger->m_isEraseCB = true;
        }
        if (trigger->unk24 == actTrigger) {
            trigger->m_isEraseCB = true;
        }
        if (trigger->unk28 == actTrigger) {
            trigger->m_isEraseCB = true;
        }
    }
}

u16 stTriggerMng::getEnemyKindIdForEmGenerator(u32 index) {
    return m_enemyCreateList[index]->m_info->m_emKindId;
}

extern "C" {
// Names come from the module map only by address.
u32 fn_27_263AD0(Yakumono* yakumono, int index);
void fn_27_263A48(Yakumono* yakumono, bool sleep);
// HYPOTHESIS: the list holds stActTriggerEnemyPop objects, seen here through stTriggerEnemyCreator.
int updateCallBack__20stActTriggerEnemyPopFUlUl(stTriggerEnemyCreator* creator, u32 createId, int message);
bool fn_40_13840(stTriggerEnemyCreator* creator);
int fn_40_138F0(stTriggerEnemyCreator* creator, int kindId, void* desc);
bool fn_40_F8E0(stTriggerItemCreator* creator, u32 genId, void* result);
}

void stTriggerMng::createActTriggerPointerList() {
    if (m_enemyCreateList == NULL) {
        m_enemyCreateList = new (Heaps::StageInstance) stTriggerEnemyCreator*[0x80];
        memset(m_enemyCreateList, 0, 0x200);
    }
    if (m_itemCreateList == NULL) {
        m_itemCreateList = new (Heaps::StageInstance) stTriggerItemCreator*[0x40];
        memset(m_itemCreateList, 0, 0x100);
    }
}

stTrigger* stTriggerMng::createTrigger(Gimmick::AreaKind gimmickKind, int triggerId) {
    stTrigger* trigger = NULL;
    if (triggerId != -1) {
        trigger = getAdvTriggerFromID(triggerId, 0);
    }
    if (trigger == NULL) {
        trigger = new (Heaps::StageInstance) stTrigger(gimmickKind);
        trigger->m_id = triggerId;
        trigger->m_keepKind = 0;
        utListNode* tail;
        for (tail = m_triggerList.getHead(); tail != NULL; tail = tail->m_next) {
        }
        m_triggerList.addTail(trigger);
    }
    if (triggerId == 0 && !trigger->m_isLockValid) {
        trigger->m_isValid = true;
    }
    return trigger;
}

static inline bool getObsAreaID(stObsTriggerCB* cb, int* areaId) {
    if (cb != NULL) {
        if (cb->getAreaID(areaId)) {
            return true;
        }
    }
    return false;
}

stTrigger* stTriggerMng::createTrigger(Gimmick::AreaKind gimmickKind, stTriggerData* triggerData) {
    stTrigger* trigger = NULL;
    int triggerId = triggerData->m_triggerId;
    if (triggerId != -1) {
        trigger = getAdvTriggerFromID(triggerId, triggerData->m_keepKind);
    }
    if (trigger == NULL) {
        trigger = new (Heaps::StageInstance) stTrigger(gimmickKind);
        trigger->m_id = triggerId;
        trigger->m_keepKind = triggerData->m_keepKind;
        utListNode* tail;
        for (tail = m_triggerList.getHead(); tail != NULL; tail = tail->m_next) {
        }
        m_triggerList.addTail(trigger);
    }
    if (triggerId == 0 && !trigger->m_isLockValid) {
        trigger->m_isValid = true;
    }
    return trigger;
}

void stTriggerMng::setValidfromAreaID(u32 areaId) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        int triggerAreaId = 0;
        if (getObsAreaID(trigger->m_obsTriggerCB, &triggerAreaId) && triggerAreaId == areaId) {
            if (!trigger->m_isLockValid) {
                trigger->m_isValid = true;
            }
            break;
        }
    }
}

// HYPOTHESIS: layout of the gimmick information checkGimmickInfofromAreaID fills, and the per-kind table row copied into it.
struct stTriggerGimmickInfo {
    u8 unk0;
    char _pad1;
    u16 m_kind;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u16 unk10;
    char _pad12[2];
};

struct stTriggerGimmickKindEntry {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    char _padA[2];
};
extern stTriggerGimmickKindEntry lbl_27_data_4B8E0[];
extern "C" u32 fn_27_263AE8(Yakumono* yakumono);

static inline void setGimmickKindParam(stTriggerGimmickInfo* info) {
    stTriggerGimmickKindEntry* entry = &lbl_27_data_4B8E0[info->m_kind];
    info->unkC = entry->unk4;
    info->unk10 = entry->unk8;
    info->unk0 = lbl_27_data_4B8E0[info->m_kind].unk0;
}

void stTriggerMng::checkGimmickInfofromAreaID(u32 areaId, stTriggerGimmickInfo* info) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        int triggerAreaId = 0;
        if (getObsAreaID(trigger->m_obsTriggerCB, &triggerAreaId) && triggerAreaId == areaId) {
            info->m_kind = trigger->m_gimmickAreaKind;
            info->unk4 = m_taskId;
            info->unk8 = 0;
            setGimmickKindParam(info);
            break;
        } else if (trigger->m_yakumono != NULL) {
            if (areaId == fn_27_263AD0(trigger->m_yakumono, 0)) {
                info->m_kind = trigger->m_gimmickAreaKind;
                info->unk4 = trigger->m_yakumono->m_taskId;
                info->unk8 = fn_27_263AE8(trigger->m_yakumono);
                setGimmickKindParam(info);
                break;
            }
        }
    }
}

// HYPOTHESIS: the original compiler inlined createTrigger(AreaKind, stTriggerData*) into setTriggerFlag; this repeats its
// body because our compiler keeps the member call.
static inline stTrigger* createTriggerInline(stTriggerMng* manager, Gimmick::AreaKind gimmickKind,
                                             stTriggerData* triggerData) {
    stTrigger* trigger = NULL;
    int triggerId = triggerData->m_triggerId;
    if (triggerId != -1) {
        trigger = manager->getAdvTriggerFromID(triggerId, triggerData->m_keepKind);
    }
    if (trigger == NULL) {
        trigger = new (Heaps::StageInstance) stTrigger(gimmickKind);
        trigger->m_id = triggerId;
        trigger->m_keepKind = triggerData->m_keepKind;
        utListNode* tail;
        for (tail = manager->m_triggerList.getHead(); tail != NULL; tail = tail->m_next) {
        }
        manager->m_triggerList.addTail(trigger);
    }
    if (triggerId == 0 && !trigger->m_isLockValid) {
        trigger->m_isValid = true;
    }
    return trigger;
}

void stTriggerMng::setTriggerFlag(stTriggerData* triggerData) {
    if (triggerData->m_triggerId != 0) {
        stTrigger* trigger = getAdvTriggerFromID(triggerData);
        if (trigger == NULL) {
            if (static_cast<u8>(triggerData->m_keepKind - 1) > 1) {
                return;
            }
            trigger = createTriggerInline(this, Gimmick::Area_None, triggerData);
        }
        if (triggerData->m_isValid) {
            if (!trigger->m_isLockValid) {
                trigger->m_isValid = true;
            }
        } else if (!trigger->m_isLockValid) {
            trigger->m_isValid = false;
        }
    }
}

bool stTriggerMng::getTriggerFlag(stTriggerData* triggerData, bool defaultFlag) {
    if (triggerData->m_triggerId != 0) {
        return getAdvTriggerFromID(triggerData->m_triggerId, triggerData->m_keepKind)->m_isValid;
    }
    return defaultFlag;
}

void stTriggerMng::changeGimmickKindfromAreaID(u32 areaId, int kind) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_yakumono != NULL && areaId == fn_27_263AD0(trigger->m_yakumono, 0)) {
            trigger->m_gimmickAreaKind = static_cast<Gimmick::AreaKind>(kind);
            break;
        }
    }
}

void stTriggerMng::enemyMessageCallback(u32 createId, int message) {
    stTriggerMng* manager = g_stTriggerMng;
    if (manager != NULL) {
        for (u32 i = 0; i < manager->m_enemyCreateNum; i++) {
            updateCallBack__20stActTriggerEnemyPopFUlUl(manager->m_enemyCreateList[i], createId, message);
        }
    }
}

void stTriggerMng::notifyEnemyEventOnHit(u32 createId, u32 senderTaskId, u32 taskId, int senderCategory) {
    Stage* stage = g_Stage;
    if (stage != NULL && stage->m_stageKind == Stages::Adventure) {
        static_cast<stAdventure2*>(stage)->notifyEnemyEventOnHit(createId, senderTaskId, taskId,
                                                                 static_cast<gfTask::Category>(senderCategory));
    }
}

void stTriggerMng::notifyEnemyEventCreateForLeftWnBossPackn(int taskId) {
    Stage* stage = g_Stage;
    if (stage != NULL && stage->m_stageKind == Stages::Adventure) {
        static_cast<stAdventure2*>(stage)->notifyEnemyEventCreateForLeftWnBossPackn(taskId);
    }
}

void stTriggerMng::notifyEnemyEventCreateForRightWnBossPackn(int taskId) {
    Stage* stage = g_Stage;
    if (stage != NULL && stage->m_stageKind == Stages::Adventure) {
        static_cast<stAdventure2*>(stage)->notifyEnemyEventCreateForRightWnBossPackn(taskId);
    }
}

u32 stTriggerMng::getEnemyCreateNum(int kindId) {
    u32 count = 0;
    for (u32 i = 0; i < m_enemyCreateNum; i++) {
        if (static_cast<u32>(kindId) == m_enemyCreateList[i]->m_info->m_kindId) {
            count++;
        }
    }
    return count;
}

bool stTriggerMng::isEnemyCreateBlank(int kindId, u32 index) {
    for (u32 i = 0; i < m_enemyCreateNum; i++) {
        if (static_cast<u32>(kindId) == m_enemyCreateList[i]->m_info->m_kindId) {
            if (index == 0) {
                return fn_40_13840(m_enemyCreateList[i]);
            }
            index--;
        }
    }
    return false;
}

int stTriggerMng::enemyCreateMessage(int kindId, void* desc, int index) {
    for (u32 i = 0; i < m_enemyCreateNum; i++) {
        if (static_cast<u32>(kindId) == m_enemyCreateList[i]->m_info->m_kindId) {
            if (index == 0) {
                return fn_40_138F0(m_enemyCreateList[i], kindId, desc);
            }
            index--;
        }
    }
    return 0;
}

// HYPOTHESIS: the enemy info carries the same (id, keep kind) pair as a stTriggerData; the original compares it with an
// inline helper that takes the key by value.
static inline bool isSameEnemyKey(stTriggerEnemyInfo* info, stTriggerData key) {
    if (info->m_kindId == key.m_triggerId && info->unk7F == key.m_keepKind) {
        return true;
    }
    return false;
}

stTriggerEnemyCreator* stTriggerMng::getEnemyGenerator(stTriggerData* key) {
    for (u32 i = 0; i < m_enemyCreateNum; i++) {
        if (m_enemyCreateList[i]->m_info != NULL) {
            if (isSameEnemyKey(m_enemyCreateList[i]->m_info, *key)) {
                return m_enemyCreateList[i];
            }
        }
    }
    return NULL;
}

void stTriggerMng::unValidItemCreate(int genId) {
    for (u32 i = 0; i < m_itemCreateNum; i++) {
        if (static_cast<u32>(genId) == m_itemCreateList[i]->m_info->m_genId) {
            m_itemCreateList[i]->m_state = 3;
            u8 result;
            fn_40_F8E0(m_itemCreateList[i], genId, &result);
        }
    }
}

bool stTriggerMng::advEventGetItem(u32 genId, void* result) {
    for (u32 i = 0; i < m_itemCreateNum; i++) {
        if (fn_40_F8E0(m_itemCreateList[i], genId, result)) {
            return true;
        }
    }
    return false;
}

int stTriggerMng::getEntryEnemyCountForEmGen(u32 index, int count) {
    int result = 1;
    stTriggerEnemyInfo* info = m_enemyCreateList[index]->m_info;
    if (count >= info->unk65 - 1) {
        if (info->unk68 != 0) {
            result = info->unk74 + 1;
        }
        return result;
    }
    return 0;
}

stTriggerMng::stTriggerMng(const char* taskName) : gfTask(taskName, Category_Ground, 1, 0xD, true) {
    m_enemyCreateList = NULL;
    m_enemyCreateNum = 0;
    m_itemCreateList = NULL;
    m_itemCreateNum = 0;
    unk5C = 0;
    m_isActive = true;
    g_stTriggerMng = this;
    m_triggerList.resetTailFirst();
}

void stTriggerMng::crearTrigger() {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;) {
        stTrigger* next = static_cast<stTrigger*>(trigger->m_next);
        delete trigger;
        trigger = next;
    }
    m_triggerList.resetTailFirst();
    m_isActive = true;
    m_enemyCreateNum = 0;
    m_itemCreateNum = 0;
    if (m_enemyCreateList != NULL) {
        memset(m_enemyCreateList, 0, 0x200);
    }
    if (m_itemCreateList != NULL) {
        memset(m_itemCreateList, 0, 0x100);
    }
}

stTriggerMng::~stTriggerMng() {
    crearTrigger();
    g_stTriggerMng = NULL;
    if (m_enemyCreateList != NULL) {
        delete[] m_enemyCreateList;
    }
    m_enemyCreateList = NULL;
    if (m_itemCreateList != NULL) {
        delete[] m_itemCreateList;
    }
    m_itemCreateList = NULL;
}

void stTriggerMng::setAllAreaSleep(bool sleep) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_obsTriggerCB != NULL) {
            trigger->m_obsTriggerCB->setAreaSleep(sleep);
        } else if (trigger->m_yakumono != NULL) {
            fn_27_263A48(trigger->m_yakumono, sleep);
        }
    }
}

void stTriggerMng::saveKeepTriggerFlag(bool saveStage) {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_isValid == 1) {
            if (trigger->m_keepKind == 1 && saveStage) {
                adKeepManager::getInstance()->setStageFlag(trigger->m_id, true);
            } else if (trigger->m_keepKind == 2) {
                adKeepManager::getInstance()->setGlobalFlag(trigger->m_id, true);
            }
        }
    }
}

void stTriggerMng::setKeepTriggerFlag() {
    for (stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead()); trigger != NULL;
         trigger = static_cast<stTrigger*>(trigger->m_next)) {
        if (trigger->m_keepKind == 1) {
            if (adKeepManager::getInstance()->getStageFlag(trigger->m_id)) {
                if (!trigger->m_isLockValid) {
                    trigger->m_isValid = true;
                }
                trigger->unk14 = 2;
            }
        } else if (trigger->m_keepKind == 2) {
            if (adKeepManager::getInstance()->getGlobalFlag(trigger->m_id)) {
                if (!trigger->m_isLockValid) {
                    trigger->m_isValid = true;
                }
                trigger->unk14 = 2;
            }
        }
    }
}

void stTriggerMng::processBegin() {
    stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead());
    if (m_isActive) {
        for (; trigger != NULL; trigger = static_cast<stTrigger*>(trigger->m_next)) {
            if (g_GameGlobal->isJustGameFrame()) {
                if (trigger->m_obsTriggerCB != NULL) {
                    if (!trigger->m_isLockValid) {
                        trigger->m_obsTriggerCB->resetTrigger();
                    }
                }
                gfCallBack* callback = trigger->m_obsTriggerCB;
                if (callback != NULL) {
                    callback->userProc();
                    for (callback = callback->m_next; callback != NULL; callback = callback->m_next) {
                        callback->userProc();
                    }
                }
                for (stTriggerCB* cb = trigger->unk24; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateBegin();
                }
                for (stTriggerCB* cb = trigger->unk20; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateBegin();
                }
                for (stTriggerCB* cb = trigger->unk28; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateBegin();
                }
            }
        }
    }
}

void stTriggerMng::processFixPosition() {
    stTriggerCB* cb;
    stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead());
    if (m_isActive) {
        for (; trigger != NULL; trigger = static_cast<stTrigger*>(trigger->m_next)) {
            for (cb = trigger->unk24; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                cb->updateFixPosition();
            }
            for (cb = trigger->unk20; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                cb->updateFixPosition();
            }
            for (cb = trigger->unk28; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                cb->updateFixPosition();
            }
        }
    }
}

void stTriggerMng::processGameProc() {
    {
        stTriggerCB* cb;
        stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead());
        if (m_isActive) {
            for (; trigger != NULL; trigger = static_cast<stTrigger*>(trigger->m_next)) {
                for (cb = trigger->unk24; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateEnd();
                }
                for (cb = trigger->unk20; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateEnd();
                }
                for (cb = trigger->unk28; cb != NULL; cb = dynamic_cast<stTriggerCB*>(cb->m_next)) {
                    cb->updateEnd();
                }
            }
        }
    }
    {
        stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead());
        if (m_isActive) {
            for (; trigger != NULL; trigger = static_cast<stTrigger*>(trigger->m_next)) {
                trigger->process();
            }
        }
    }
    {
        stTrigger* trigger = static_cast<stTrigger*>(m_triggerList.getHead());
        stTrigger* next;
        while (trigger != NULL) {
            next = static_cast<stTrigger*>(trigger->m_next);
            if (trigger->m_isErase) {
                m_triggerList.remove(trigger);
            }
            if (trigger->m_isEraseCB) {
                trigger->m_isEraseCB = false;
                if (trigger->unk20 != NULL) {
                    delete trigger->unk20;
                }
                if (trigger->unk24 != NULL) {
                    delete trigger->unk24;
                }
                if (trigger->unk28 != NULL) {
                    delete trigger->unk28;
                }
                trigger->unk20 = NULL;
                trigger->unk24 = NULL;
                trigger->unk28 = NULL;
            }
            trigger = next;
        }
    }
}

extern "C" stObsTriggerSquareHitPointEffectCB* fn_27_23697C(void* self, bool* flag, grGimmickHitPointEffectData* data);

stObsTriggerSquareWaterCB* stTrigger::setWaterTrigger(grGimmickWaterData* data) {
    stObsTriggerSquareWaterCB* cb = new (Heaps::StageInstance) stObsTriggerSquareWaterCB(&m_isValid, data);
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
    return cb;
}

stObsTriggerSquareHitPointEffectCB* stTrigger::setHitPointEffectTrigger(grGimmickHitPointEffectData* data) {
    void* memory = operator new(0x40, Heaps::StageInstance);
    stObsTriggerSquareHitPointEffectCB* cb = static_cast<stObsTriggerSquareHitPointEffectCB*>(memory);
    if (cb != nullptr) {
        cb = fn_27_23697C(cb, &m_isValid, data);
    }
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
    return cb;
}

bool stTrigger::setAreaSleep(bool sleep) {
    if (m_obsTriggerCB != NULL) {
        m_obsTriggerCB->setAreaSleep(sleep);
        return true;
    }
    if (m_yakumono != NULL) {
        fn_27_263A48(m_yakumono, sleep);
        return true;
    }
    return false;
}


stTrigger::~stTrigger() {
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    if (unk20 != nullptr) {
        delete unk20;
    }
    if (unk24 != nullptr) {
        delete unk24;
    }
    if (unk28 != nullptr) {
        delete unk28;
    }
    m_obsTriggerCB = nullptr;
    unk20 = nullptr;
    unk24 = nullptr;
    unk28 = nullptr;
}

void stTrigger::setWindParam(grGimmickWindData2nd* wnd, s32 p2) {
    if (dynamic_cast<stObsTriggerSquareWindCB*>(m_obsTriggerCB) != nullptr) {
        fn_27_235514(dynamic_cast<stObsTriggerSquareWindCB*>(m_obsTriggerCB), wnd, p2);
    }
}


void stTrigger::setValidCallback(gfCallBack* cb) {
    // HYPOTHESIS: slot 0x20 is a gfCallBack list head; the header names it m_yakumono, but setObserveYakumono stores at 0x1C
    gfCallBack* last = *(gfCallBack**)((u8*)this + 0x20);
    if (last != NULL) {
        while (*(gfCallBack**)last != NULL) {
            last = *(gfCallBack**)last;
        }
        *(gfCallBack**)last = cb;
        return;
    }
    *(gfCallBack**)((u8*)this + 0x20) = (gfCallBack*)__dynamic_cast(cb, 4, lbl_27_data_4BCF8, &__RTTI__10gfCallBack, 0);
}

void stTrigger::setKeyAreaTrigger(stGimmickAreaData* areaData, Vec2f pos) {
    stObsTriggerKeyArea* cb = new (Heaps::StageInstance) stObsTriggerKeyArea(&m_isValid, true);
    cb->createArea(areaData, pos);
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
}

void stTrigger::setTruckAreaTrigger(stSimpleAreaData* areaData) {
    stObsTriggerTruckArea* cb = new (Heaps::StageInstance) stObsTriggerTruckArea(&m_isValid, true);
    stGimmickAreaData gimmickAreaData;
    cb->setDefaultGimmickAreaData(areaData, &gimmickAreaData);
    gimmickAreaData.m_group = gfArea::Stage_Group_Space_Normal;
    gimmickAreaData.m_checkTargetGroup = 1 << gfArea::Stage_Group_Gimmick_Normal;
    cb->createArea(&gimmickAreaData, Vec2f(0.0f, 0.0f));
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
}

void stTrigger::setFrameTrigger(float frame) {
    stObsTriggerFrameCB* cb = new (Heaps::StageInstance) stObsTriggerFrameCB(&m_isValid, frame);
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
}

void stTrigger::setCameraTrigger(grDefaultTrigger* data) {
    // HYPOTHESIS: the two corners are first copied into a Rect2D (second corner first), then ordered into the area.
    Rect2D area;
    Rect2D corners;
    corners.m_left = data->m_pos2.m_x;
    corners.m_right = data->m_pos2.m_y;
    corners.m_up = data->m_pos1.m_x;
    corners.m_down = data->m_pos1.m_y;
    area.m_right = psMin(corners.m_down, corners.m_right);
    area.m_down = psMax(corners.m_down, corners.m_right);
    area.m_left = psMin(corners.m_up, corners.m_left);
    area.m_up = psMax(corners.m_up, corners.m_left);
    stObsTriggerCameraReactionCB* cb =
        new (Heaps::StageInstance) stObsTriggerCameraReactionCB(&m_isValid, &area, static_cast<u8>(data->_1[0]));
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
}

void stTrigger::setValidEdgeCallback(gfCallBack* cb) {
    gfCallBack* last = unk24;
    if (last != nullptr) {
        while (last->m_next != nullptr) {
            last = last->m_next;
        }
        last->m_next = cb;
    } else {
        unk24 = dynamic_cast<stTriggerCB*>(cb);
    }
}

void stTrigger::setUnValidEdgeCallback(gfCallBack* cb) {
    gfCallBack* last = unk28;
    if (last != nullptr) {
        while (last->m_next != nullptr) {
            last = last->m_next;
        }
        last->m_next = cb;
    } else {
        unk28 = dynamic_cast<stTriggerCB*>(cb);
    }
}

void stTrigger::setBeltConveyorParam(grGimmickBeltConveyorData* data) {
    if (dynamic_cast<stObsTriggerSquareBeltConveyorCB*>(m_obsTriggerCB) != nullptr) {
        dynamic_cast<stObsTriggerSquareBeltConveyorCB*>(m_obsTriggerCB)->setParam(data);
    }
}

void stTrigger::setBeltConveyorParam(stEarthBeltData* data) {
    if (dynamic_cast<stObsTriggerTriBeltConveyorCB*>(m_obsTriggerCB) != nullptr) {
        dynamic_cast<stObsTriggerTriBeltConveyorCB*>(m_obsTriggerCB)->setParam(data);
    }
}

void stTrigger::setPressureParam(grGimmickPressureAreaData* data) {
    if (dynamic_cast<stObsTriggerSquareBeltConveyorCB*>(m_obsTriggerCB) != nullptr) {
        dynamic_cast<stObsTriggerSquareBeltConveyorCB*>(m_obsTriggerCB)->setParam(data);
    }
}

void stTrigger::setWaterParam(grGimmickWaterData* data) {
    if (dynamic_cast<stObsTriggerSquareWaterCB*>(m_obsTriggerCB) != nullptr) {
        dynamic_cast<stObsTriggerSquareWaterCB*>(m_obsTriggerCB)->setParam(data);
    }
}

stObsTriggerTriBeltConveyorCB* stTrigger::setBeltConveyorTrigger(stEarthBeltData* data) {
    stObsTriggerTriBeltConveyorCB* cb = new (Heaps::StageInstance) stObsTriggerTriBeltConveyorCB(&m_isValid, data);
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
    return cb;
}

stObsTriggerSquareBeltConveyorCB* stTrigger::setPressureAreaTrigger(grGimmickPressureAreaData* data) {
    stObsTriggerSquareBeltConveyorCB* cb = new (Heaps::StageInstance) stObsTriggerSquareBeltConveyorCB(&m_isValid, data);
    if (m_obsTriggerCB != nullptr) {
        delete m_obsTriggerCB;
    }
    m_obsTriggerCB = cb;
    return cb;
}

void stTrigger::process() {
    if (m_isValid == true) {
        if (unk14 == 0 || unk14 == 3) {
            unk14 = 1;
        } else {
            unk14 = 2;
        }
    } else {
        if (unk14 == 1 || unk14 == 2) {
            unk14 = 3;
        } else {
            unk14 = 0;
        }
    }
    switch (unk14) {
    case 1:
        if (unk24 != nullptr) {
            gfCallBack* callback = unk24;
            callback->userProc();
            for (callback = callback->m_next; callback != nullptr; callback = callback->m_next) {
                callback->userProc();
            }
        }
        if (unk20 != nullptr) {
            gfCallBack* callback = unk20;
            callback->userProc();
            for (callback = callback->m_next; callback != nullptr; callback = callback->m_next) {
                callback->userProc();
            }
        }
        break;
    case 2:
        if (unk20 != nullptr) {
            gfCallBack* callback = unk20;
            callback->userProc();
            for (callback = callback->m_next; callback != nullptr; callback = callback->m_next) {
                callback->userProc();
            }
        }
        break;
    case 3:
        if (unk28 != nullptr) {
            gfCallBack* callback = unk28;
            callback->userProc();
            for (callback = callback->m_next; callback != nullptr; callback = callback->m_next) {
                callback->userProc();
            }
        }
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_233640 {
extern "C" void setObserveYakumono__9stTriggerFP8Yakumono(void* self, u32 value) {
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x1c) = value;
}
}

// TODO: clean up, give variables real names
namespace jj_233648 {
extern "C" s32 fn_27_233648(void) {
    return 0x0;
}
}

// TODO: clean up, give variables real names
namespace jj_233650 {
extern "C" s32 fn_27_233650(void) {
    return 0x0;
}
}

// TODO: clean up, give variables real names
namespace jj_233658 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* fn_27_2350AC(void* obj, void* p, void* arg);

struct grGimmickWindData;

struct TriggerAction {
    int value;
    virtual void unused();
    virtual void fn(int del);
};

struct stTrigger {
    char pad0[0x18];
    TriggerAction* action;
    char pad1[0x10];
};

extern "C" void* setWindTrigger__9stTriggerFP17grGimmickWindData(
    stTrigger* self, grGimmickWindData* data)
{
    void* obj = __nw__FUlQ25Heaps8HeapType(0x40, 0xF);

    if (obj)
        obj = fn_27_2350AC(obj, (char*)self + 0x2C, data);

    if (self->action && self->action)
        self->action->fn(1);

    self->action = (TriggerAction*)obj;
    return obj;
}
}

// TODO: clean up, give variables real names
namespace jj_2336E8 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* __ct__24stObsTriggerSquareWindCBFPbP20grGimmickWindData2nd(void* obj, void* p, int arg);

struct Sub {
    int hdr;
    virtual void vf0();
    virtual void vf1(int del);
};

struct Owner {
    char pad[0x18];
    Sub* sub;
};

extern "C" {
void* fn_27_2336E8(Owner* self, int arg) {
    void* obj = __nw__FUlQ25Heaps8HeapType(0x40, 0xf);
    if (obj) {
        obj = __ct__24stObsTriggerSquareWindCBFPbP20grGimmickWindData2nd(obj, (char*)self + 0x2c, arg);
    }
    if (self->sub && self->sub) {
        self->sub->vf1(1);
    }
    self->sub = (Sub*)obj;
    return obj;
}
}
}

// TODO: clean up, give variables real names
namespace jj_233778 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);

struct grGimmickBeltConveyorData;

struct TriggerAction {
    int value;
    virtual void unused();
    virtual ~TriggerAction();
};

extern "C" TriggerAction* fn_27_2356A4(
    void*, void*, grGimmickBeltConveyorData*);

struct stTrigger {
    char pad0[0x18];
    TriggerAction* action;
    char pad1[0x10];
};

extern "C" TriggerAction*
setBeltConveyorTrigger__9stTriggerFP25grGimmickBeltConveyorData(
    stTrigger* self, grGimmickBeltConveyorData* data)
{
    TriggerAction* result =
        (TriggerAction*)__nw__FUlQ25Heaps8HeapType(0x40, 0xF);

    if (result)
        result = fn_27_2356A4(result, (char*)self + 0x2C, data);

    if (self->action)
        delete self->action;

    self->action = result;
    return result;
}
}

// TODO: clean up, give variables real names
namespace jj_233ED8 {
extern "C" void fn_27_233ED8(void) {}
}

// TODO: clean up, give variables real names
namespace jj_233EDC {
extern "C" void fn_27_233EDC(void) {}
}

// TODO: clean up, give variables real names
namespace jj_233EE0 {
extern "C" void fn_27_233EE0(void) {}
}

// TODO: clean up, give variables real names
namespace jj_2340A0 {
extern "C" void* __dynamic_cast(void*, long, const void*, const void*, short);
extern "C" char __RTTI__20stActTriggerEnemyPop[];
extern "C" char lbl_27_data_4BCF8[];
extern "C" char __RTTI__10gfCallBack[];

struct Node { Node* next; int pad; int type; };
struct Object { char pad[0x20]; Node* first; Node* second; };

extern "C" int fn_27_2340A0(Object* self) {
    Node* node = self->first;
    if (node) {
        while (node) {
            if (node->type == 9 && !*(unsigned char*)((char*)__dynamic_cast(node, 4, __RTTI__20stActTriggerEnemyPop, lbl_27_data_4BCF8, 0) + 0xb1))
                return 0;
            node = (Node*)__dynamic_cast(node->next, 4, lbl_27_data_4BCF8, __RTTI__10gfCallBack, 0);
        }
    }
    node = self->second;
    if (node) {
        while (node) {
            if (node->type == 9 && !*(unsigned char*)((char*)__dynamic_cast(node, 4, __RTTI__20stActTriggerEnemyPop, lbl_27_data_4BCF8, 0) + 0xb1))
                return 0;
            node = (Node*)__dynamic_cast(node->next, 4, lbl_27_data_4BCF8, __RTTI__10gfCallBack, 0);
        }
    }
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_2341C4 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* __ct__31stObsTriggerPlayerIncludeAreaCBFPbP6Rect2Db(void*, void*, float*, unsigned int);

struct Object_vptr_4_base { char pad[0x4]; };
class Object_vptr_4 : public Object_vptr_4_base {
public:
    virtual void slot0();
    virtual void slot1(int del);
};

struct Self {
    char pad[0x18];
    Object_vptr_4* obj;
};

struct Source {
    char pad0;
    unsigned char c1;
    char pad[2];
    float f4;
    float f8;
    float fc;
    float f10;
};

extern "C" void fn_27_2341C4(Self* self, const Source* src) {
    float d;
    float c;
    float b;
    float a;
    a = src->f4;
    b = src->fc;
    c = src->f10;
    d = src->f8;
    float arr[4];
    arr[0] = a;
    arr[1] = b;
    arr[2] = c;
    arr[3] = d;
    Object_vptr_4* obj = (Object_vptr_4*)__nw__FUlQ25Heaps8HeapType(0x28, 0xf);
    if (obj) {
        obj = (Object_vptr_4*)__ct__31stObsTriggerPlayerIncludeAreaCBFPbP6Rect2Db(obj, (char*)self + 0x2c, arr, src->c1 != 0);
    }
    if (self->obj && self->obj) {
        self->obj->slot1(1);
    }
    self->obj = obj;
}
}

// TODO: clean up, give variables real names
namespace jj_234414 {
struct Object_vptr_4_base {
    char pad[4];
};

class Object_vptr_4 : public Object_vptr_4_base {
public:
    virtual void slot0();
    virtual ~Object_vptr_4();
};

struct Vec2 {
    float x, y;
};

struct Params {
    u8 type, flag;
    u16 pad;
    float a, b, c, d;
};

struct Rect {
    float a, b, c, d;
};

struct Owner {
    char pad[0x18];
    Object_vptr_4* child;
    char pad2[0x10];
    char sub[1];
};

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" Object_vptr_4* __ct__31stObsTriggerPlayerIncludeAreaCBFPbP6Rect2Db(void*, void*, Rect*, bool);

extern "C" void fn_27_234414(Owner* self, const Vec2* a, const Vec2* b, u8 flag) {
    float by;
    float bx;
    float ay;
    float ax;
    ax = a->x;
    ay = a->y;
    bx = b->x;
    by = b->y;
    Params p;
    p.type = 1;
    p.flag = flag;
    p.pad = 0;
    p.a = ax;
    p.b = ay;
    p.c = bx;
    p.d = by;
    Rect r = { ax, bx, by, ay };
    Object_vptr_4* result =
        (Object_vptr_4*)__nw__FUlQ25Heaps8HeapType(0x28, 0xf);
    if (result) {
        result = __ct__31stObsTriggerPlayerIncludeAreaCBFPbP6Rect2Db(result, self->sub, &r, p.flag != 0);
    }
    if (self->child) {
        delete self->child;
    }
    self->child = result;
}
}

// TODO: clean up, give variables real names
namespace jj_234660 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);

struct Object {
    unsigned int data;
    virtual void unused();
    virtual ~Object();
};

extern "C" Object* fn_40_DBE8(Object*, void*, unsigned int);

struct Owner {
    char pad[0x18];
    Object* object;
    char pad1[0x10];
};

extern "C" void fn_27_234660(Owner* self, unsigned int value) {
    Object* object = (Object*)__nw__FUlQ25Heaps8HeapType(0x14, 0xf);
    if (object)
        object = fn_40_DBE8(object, (char*)self + 0x2c, value);

    if (self->object)
        delete self->object;

    self->object = object;
}
}

// TODO: clean up, give variables real names
namespace jj_2346EC {
extern "C" {
void setObserveFlag__9stTriggerFb(u8* self, u8 val) {
    if (self[0x2f] == 0) {
        self[0x2c] = val;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_234700 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void __ct__14stObsTriggerCBFPbb(void*, void*, unsigned char);
extern "C" bool fn_27_234B2C(void*, void*);
extern "C" char lbl_27_data_4C410[];

struct Trigger {
    unsigned short id;
    unsigned char pad;
    unsigned char kind;
};

struct Data {
    unsigned int head;
    Trigger entries[5];
    unsigned char flag0;
    unsigned char flag1;
};

struct Object {
    unsigned int head;
    void* vtable;
    unsigned int field8;
    unsigned int fieldC;
    void* entries[5];
    unsigned int count;
    bool flag0;
    bool flag1;
};

struct Holder {
    char pad[0x18];
    Object* object;
    char pad1C[0x10];
    char context[1];
};

class Dispatch {
public:
    unsigned int head;
    virtual void v0();
    virtual void destroy(int);
};

inline void init(Object* obj, void* context, bool a, bool b) {
    __ct__14stObsTriggerCBFPbb(obj, context, 0);
    obj->vtable = lbl_27_data_4C410;
    obj->count = 0;
    obj->flag0 = a;
    obj->flag1 = b;
    obj->entries[0] = 0;
    obj->entries[1] = 0;
    obj->entries[2] = 0;
    obj->entries[3] = 0;
    obj->entries[4] = 0;
}

extern "C" void fn_27_234700(Holder* self, Data* data) {
    Object* obj = (Object*)__nw__FUlQ25Heaps8HeapType(0x2C, 15);
    if (obj) {
        init(obj, self->context, data->flag0, data->flag1);
    }

    for (int i = 0; i < 5; ++i) {
        if (data->entries[i].id) {
            fn_27_234B2C(obj, &data->entries[i]);
        }
    }

    if (self->object) {
        if (self->object) {
            ((Dispatch*)self->object)->destroy(1);
        }
    }
    self->object = obj;
}
}


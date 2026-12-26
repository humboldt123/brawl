#define FT_ENTRY_UNIT
#define FT_INSTANCE_MANAGER_UNIT
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define WN_EVENT_UNIT_DTOR_INLINE
#include <cm/cm_subject.h>
#include <ec/ec_mgr.h>
#include <ft/ft_entry.h>
#include <ft/ft_entry_manager.h>
#include <ft/ft_external_value_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_input.h>
#include <ft/ft_owner.h>
#include <ft/ft_owner_impl.h>
#include <ft/ft_slot.h>
#include <ft/ft_slot_manager.h>
#include <ft/fighter.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <so/so_external_value_accesser.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>
#include <types.h>

extern "C" void OSReport(const char* format, ...);
int randi(long max);
extern ftInstanceManager g_ftInstanceManager;
extern int lbl_27_bss_5088; // HYPOTHESIS: a count of the ftSlot unit; the Final Smash resources stay loaded while it is above 0

extern "C" {
// HYPOTHESIS: ftInput::setContNo (unnamed in sora_melee).
void fn_27_124830(ftInput* input, int contNo);
// ftSlot::isExistFinalEffect (name from the map; ft_slot.cpp still defines it under its address).
bool fn_27_120DCC(ftSlot* slot);
// Fighter::setZoom(bool, short, float), declared with int so that the arguments of ftEntry::setZoom pass unchanged.
void setZoom__7FighterFbsf(Fighter* fighter, int enable, int kind, float frames);
// HYPOTHESIS: the index of the area instance `areaId` of an object (-1 if it has none).
int fn_27_8CC68(StageObject* object, int areaId);
}

// The head word of gfTaskScheduler (its process type is private there).
struct ftEntrySchedulerView {
    s32 unk0 : 8;
    s32 m_processType : 8;
};

static inline ftEntry* getEntry(int entryId) {
    return g_ftEntryManager->getEntity(entryId);
}

static inline Fighter* getActiveFighter(ftEntry* entry) {
    return entry->m_instances[entry->m_activeInstanceIndex].m_fighter;
}

ftEntry::ftEntry() :
    m_entryId(-1), m_entryCount(0), m_prevInstanceIndex(0xFF), m_activeInstanceIndex(0xFF), m_nextInstanceIndex(0xFF),
    unkC(0), _0xe(0), unkF(7), _0x10(0), unk11_80(true), unk11_40(false), unk11_20(true), unk11_10(false), unk11_08(false),
    unk11_04(false), unk11_02(false), m_changePose(0), m_slotIndex(-1), m_finalRemoveWait(0), m_scalingKind(-1),
    m_scalingType(-1), m_owner(NULL), m_input(NULL), m_heartSwapEntryId(-1), m_temporaryCamera(NULL),
    m_temporaryCameraFrame(-1), m_interpolateCameraFrame(-1), m_interpolateCameraPos(0.0f, 0.0f, 0.0f),
    m_interpolateCameraRate(0.0f), m_eventManageEntity(), m_eventManageModule(&m_eventManageEntity),
    m_eventUnit(m_eventManageModule.getManageId(), 2) { }

static inline void setInstance(ftEntry::Instance& instance, ftKind kind) {
    instance.m_fighter = NULL;
    instance.m_kind = kind;
}

void ftEntry::init(u8 entryCount, const ftKind* kinds, const ftEntryParam* param, int slotIndex, HeapType heap) {
    m_owner = NULL;
    m_input = NULL;
    m_entryCount = entryCount;
    m_prevInstanceIndex = 0xFF;
    m_activeInstanceIndex = param->m_instanceIndex;
    m_nextInstanceIndex = 0xFF;
    m_heartSwapEntryId = -1;
    unkF = 0;
    unkC = 0;
    _0x10 = 0;
    m_finalRemoveWait = 0;
    unk11_80 = true;
    unk11_10 = false;
    unk11_40 = false;
    unk11_20 = true;
    unk11_08 = false;
    unk11_04 = false;
    unk11_02 = false;
    m_scalingKind = -1;
    m_scalingType = -1;
    m_param = *param;
    _0xe = 0;
    m_slotIndex = slotIndex;
    m_changeSucceedWork.init();
    ftSlot& slot = g_ftSlotManager->m_slots[m_slotIndex];
    m_changeSucceedWork.createDummyFighter(slot.m_instanceHeapType, slot.m_resourceHeapType, slot.m_resourceHeapType);
    for (int i = 0; i < 4; i++) {
        setInstance(m_instances[i], kinds[i]);
    }
    m_input = new (heap) ftInput(this, heap);
    m_input->unk0_80 = false;
    m_owner = new (heap) ftOwnerImpl(m_input->getInput(), m_input->getInputSub(), m_eventManageModule.getManageId());
    m_owner->setFighterColor(param->m_color);
    m_owner->setFighterSubColor(param->m_subColor);
    m_owner->setPointTeam(param->m_pointTeam);
    m_owner->setTeam(g_ftManager->isTeamAttack() == true ? param->m_playerNo : param->m_pointTeam);
    m_owner->setOperationCpu(param->m_inputType == 1);
    switch (param->m_characterKind) {
    case Character_PokeLizardon_Trainer:
    case Character_PokeZenigame_Trainer:
    case Character_PokeFushigisou_Trainer:
        _0xe = 0x5;
        break;
    case Character_IceClimber:
        _0xe = 0x2;
        break;
    case Character_Zelda:
    case Character_Sheik:
        _0xe = 0xC;
        break;
    case Character_Koopa:
    case Character_GKoopa:
        _0xe = 0xCC;
        break;
    case Character_Wario:
    case Character_WarioMan:
        _0xe = 0x5C;
        break;
    case Character_Samus:
    case Character_SZeroSuit:
        _0xe = 0x4C;
        break;
    case Character_PokeLizardon_Solo:
    case Character_PokeZenigame_Solo:
    case Character_PokeFushigisou_Solo:
        _0xe = 0x20;
        break;
    }
    m_temporaryCamera = cmSubjectGetStruct(heap, 1, 0);
    m_temporaryCamera->m_playerNo = param->m_playerNo;
}

void ftEntry::preExit() {
    leaveBattle(true);
}

void ftEntry::exit() {
    for (u8 i = 0; i < m_entryCount; i++) {
        if (m_instances[i].m_fighter != NULL) {
            m_instances[i].m_fighter->deactivate();
        }
    }
    for (u8 i = 0; i < m_entryCount; i++) {
        if (m_instances[i].m_fighter != NULL) {
            g_ftManager->exitFighter(m_slotIndex, m_instances[i].m_kind);
            g_ftInstanceManager.remove(m_instances[i].m_fighter);
            m_instances[i].m_fighter = NULL;
        }
    }
    m_entryCount = 0;
    m_slotIndex = -1;
    if (m_input != NULL) {
        delete m_input;
        m_input = NULL;
    }
    if (m_owner != NULL) {
        delete m_owner;
        m_owner = NULL;
    }
    if (m_temporaryCamera != NULL) {
        delete m_temporaryCamera;
        m_temporaryCamera = NULL;
    }
    g_ftEntryManager->eraseEntry(m_entryId);
    m_entryId = -1;
    unkF = 7;
    m_changeSucceedWork.exit();
    unk11_80 = false;
    ftInput::syncManager();
}

static inline void reportCreate(int entryId, const char* name) {
    OSReport("fighter instance create %.8x %s [gameframe:%d]\n", entryId, name, (int)g_GameGlobal->getGameFrame());
}

// Creates the fighter of an instance from the heaps of the entry's slot.
static inline Fighter* createFighter(ftEntry* entry, u8 index) {
    ftSlot* slot = &g_ftSlotManager->m_slots[entry->m_slotIndex];
    HeapType instanceHeap = slot->m_instanceHeapType;
    HeapType resourceHeap = slot->m_resourceHeapType;
    ftKind kind = entry->m_instances[index].m_kind;
    int entryId = entry->m_entryId;
    ftCreate create = { entryId, kind, instanceHeap, resourceHeap, instanceHeap };
    Fighter* fighter = g_ftInstanceManager.create(&create);
    if (fighter == NULL) {
        OSReport("#failed create instance \n");
        return NULL;
    }
    entry->m_instances[index].m_fighter = fighter;
    reportCreate(entry->m_entryId, fighter->m_taskName);
    return fighter;
}

static inline void standbyInstance(ftEntry::Instance& instance) {
    instance.m_fighter->activate();
    instance.m_fighter->standby(1);
}

// The Pokemon on standby are created later, one per frame (createRestInstance).
void ftEntry::createInstance() {
    for (u8 i = 0; i < m_entryCount; i++) {
        if (isStandbyPokemon(i) == true) {
            unk11_04 = true;
        } else {
            createFighter(this, i);
        }
    }
    for (u8 i = 0; i < m_entryCount; i++) {
        if (m_instances[i].m_fighter != NULL) {
            m_instances[i].m_fighter->postCreate();
            m_instances[i].m_fighter->deactivate();
        }
    }
    if (_0xe & 1) {
        m_instances[3].m_fighter->activate();
        m_instances[3].m_fighter->standby(1);
        standbyInstance(m_instances[m_activeInstanceIndex]);
    } else if (_0xe & 2) {
        m_instances[0].m_fighter->activate();
        m_instances[0].m_fighter->standby(1);
        m_instances[1].m_fighter->activate();
        m_instances[1].m_fighter->standby(1);
    } else {
        standbyInstance(m_instances[m_activeInstanceIndex]);
    }
    m_input->fn_27_1244CC();
}

// HYPOTHESIS: the camera subject keeps a second position at +0x1C and the last movement at +0x60.
inline void ftEntry::setTemporaryCameraPos(Vec3f* pos) {
    m_temporaryCamera->setPos(pos);
    Vec3f* targetPos = &m_temporaryCamera->m_facePos;
    targetPos->m_x = pos->m_x;
    targetPos->m_y = pos->m_y;
    targetPos->m_z = pos->m_z;
}

inline void ftEntry::removeTemporaryCamera() {
    if (m_temporaryCamera != NULL) {
        m_temporaryCamera->m_state = 1;
        m_temporaryCamera->updateDispStatus();
        m_temporaryCamera->unRegist();
    }
    m_temporaryCameraFrame = -1;
}

void ftEntry::processTemporaryCamera() {
    if (m_interpolateCameraFrame >= 0) {
        m_interpolateCameraFrame--;
        if (m_temporaryCamera != NULL) {
            Vec3f prevPos = m_temporaryCamera->m_pos;
            Vec3f pos = prevPos + (m_interpolateCameraPos - prevPos) * m_interpolateCameraRate;
            setTemporaryCameraPos(&pos);
            *reinterpret_cast<Vec3f*>(&m_temporaryCamera->_5C[4]) = pos - prevPos;
        }
        if (m_interpolateCameraFrame < 0) {
            m_interpolateCameraFrame = -1;
            removeTemporaryCamera();
        }
    } else if (m_temporaryCameraFrame >= 0) {
        if (--m_temporaryCameraFrame < 0) {
            removeTemporaryCamera();
        }
    }
    if (m_temporaryCamera != NULL && m_changeSucceedWork.isActiveDummyFighter()) {
        Vec3f pos = m_changeSucceedWork.getDummyFighterPos();
        setTemporaryCameraPos(&pos);
    }
}

void ftEntry::standby(int unk) {
    for (int i = 0; i < m_entryCount; i++) {
        Fighter* fighter = m_instances[i].m_fighter;
        if (fighter != NULL) {
            fighter->standby(unk);
        }
    }
    m_input->setEnable(false);
    unkF = 1;
    unkC = 0;
}

// The sub fighter (instance 1) starts at the owner's start position with the owner's damage.
void ftEntry::startSubFighter() {
    if (_0xe & 2) {
        Vec3f pos = m_owner->getStartPos();
        float lr = m_owner->getStartLr();
        Fighter* sub = m_instances[1].m_fighter;
        sub->start(&pos, lr, m_owner->getDamage(), 1, g_ftManager->m_mode == 1);
    }
}

void ftEntry::standbyAdvFollow() {
    for (int i = 0; i < m_entryCount; i++) {
        Fighter* fighter = m_instances[i].m_fighter;
        if (fighter != NULL) {
            fighter->standbyAdvFollow();
        }
    }
    m_input->setEnable(false);
}

// HYPOTHESIS: the word at +0x28 of the fighter is its task id.
int ftEntry::isExistFighter(int kind) {
    for (int i = 0; (u8)i < m_entryCount; i++) {
        Fighter* fighter = m_instances[(u8)i].m_fighter;
        if (fighter != NULL && (u32)kind == *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fighter) + 0x28)) {
            return i;
        }
    }
    return 0xFF;
}

// The character kind of the active instance: the forms of the characters that change (HYPOTHESIS: the trainer's Pokemon,
// Zelda/Sheik, Samus/Zero Suit) report the form's own kind.
int ftEntry::getCurrentInstanceGmKind() {
    if (_0xe & 1) {
        switch (m_instances[m_activeInstanceIndex].m_kind) {
        case 0x1d:
            return 0x1d;
        case 0x1e:
            return 0x1f;
        case 0x1f:
            return 0x21;
        }
    } else {
        switch (m_param.m_characterKind) {
        case 0xe:
        case 0xf:
            switch (m_instances[m_activeInstanceIndex].m_kind) {
            case 0xd:
                return 0xe;
            case 0xe:
                return 0xf;
            }
            break;
        case 3:
        case 4:
            switch (m_instances[m_activeInstanceIndex].m_kind) {
            case 3:
                return 3;
            case 0x18:
                return 4;
            }
            break;
        }
    }
    return m_param.m_characterKind;
}

void ftEntry::entryEnd() {
    for (u8 i = 0; i < m_entryCount; i++) {
        g_ftSlotManager->m_slots[m_slotIndex].remove(i, 0x2000, 0);
    }
}

void ftEntry::resultEnd() {
    for (u8 i = 0; i < m_entryCount; i++) {
        g_ftSlotManager->m_slots[m_slotIndex].remove(i, 0x4000, 0);
    }
}

void ftEntry::exitFinal(int unk) {
    if ((u32)unk == 1) {
        g_ftSlotManager->m_slots[m_slotIndex].remove(0xFF, 0x1000, 0);
        _0x10 = 0;
    } else {
        _0x10 = 2;
    }
}

bool ftEntry::addDragoon(u32 variation, bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        ftEntry* entry = getEntry(m_heartSwapEntryId);
        entry->m_owner->addDragoon(variation);
        ftOutsideEventPresenter(entry->m_entryId, g_ftManager->m_eventManageModule.getManageId())
            .notifyOutsideEventAddDragoonParts(variation);
        if ((u8)entry->m_owner->getDragoonCount() > 2) {
            ftOutsideEventPresenter(entry->m_entryId, g_ftManager->m_eventManageModule.getManageId())
                .notifyOutsideEventCompDragoonParts();
            return true;
        }
        return false;
    } else {
        m_owner->addDragoon(variation);
        s16 manageId = g_ftManager->m_eventManageModule.getManageId();
        ftOutsideEventPresenter presenter(manageId, m_entryId);
        presenter.notifyOutsideEventAddDragoonParts(variation);
        if ((u8)m_owner->getDragoonCount() > 2) {
            s32 compManageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter compPresenter(compManageId, m_entryId);
            compPresenter.notifyOutsideEventCompDragoonParts();
            return true;
        }
    }
    return false;
}

void ftEntry::removeDragoon(int index, bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        ftEntry* entry = getEntry(m_heartSwapEntryId);
        entry->m_owner->removeDragoon(index);
        ftOutsideEventPresenter(entry->m_entryId, g_ftManager->m_eventManageModule.getManageId())
            .notifyOutsideEventRemoveDragoonParts(index);
    } else {
        m_owner->removeDragoon(index);
        s16 manageId = g_ftManager->m_eventManageModule.getManageId();
        ftOutsideEventPresenter presenter(manageId, m_entryId);
        presenter.notifyOutsideEventRemoveDragoonParts(index);
    }
}

void ftEntry::removeDragoonAll(bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        ftEntry* entry = getEntry(m_heartSwapEntryId);
        entry->m_owner->removeDragoonAll();
        ftOutsideEventPresenter(entry->m_entryId, g_ftManager->m_eventManageModule.getManageId())
            .notifyOutsideEventResetDragoonParts();
    } else {
        m_owner->removeDragoonAll();
        s16 manageId = g_ftManager->m_eventManageModule.getManageId();
        ftOutsideEventPresenter presenter(manageId, m_entryId);
        presenter.notifyOutsideEventResetDragoonParts();
    }
}

int ftEntry::getDragoonCount(bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        return getEntry(m_heartSwapEntryId)->m_owner->getDragoonCount();
    }
    return m_owner->getDragoonCount();
}

int ftEntry::getDragoonVariation(int index, bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        return getEntry(m_heartSwapEntryId)->m_owner->getDragoonVariation(index);
    }
    return m_owner->getDragoonVariation(index);
}

void ftEntry::leaveBattle(bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        g_ftEntryManager->endSwap(false);
    }
    removeDragoonAll(true);
    unk11_02 = true;
}

void ftEntry::toKnockOut(soDamageAttackerInfo* attackerInfo) {
    if (unkF == 6) {
        getActiveFighter(this)->toKnockOut(attackerInfo);
    }
}

void ftEntry::setContNo(int contNo) {
    if (m_heartSwapEntryId != -1 && g_ftEntryManager->m_isProcessHeartSwap == true) {
        ftEntryManager* manager = g_ftEntryManager;
        manager->setSwap(false, manager->m_heartSwapEntryId1, manager->m_heartSwapEntryId2, false, -1);
    }
    fn_27_124830(m_input, contNo);
    m_param.m_contNo = contNo;
}

void ftEntry::setSlow(bool setStatus, int strength, int duration, bool isTimer) {
    if (unkF == 6) {
        getActiveFighter(this)->setSlow(setStatus, strength, duration, isTimer);
        if (_0xe & 2) {
            m_instances[1].m_fighter->setSlow(setStatus, strength, duration, isTimer);
        }
    }
}

void ftEntry::setWarp(Vec3f* pos, float lr, u32 flags) {
    if (unkF == 6) {
        getActiveFighter(this)->warp(pos, lr, flags);
        if (_0xe & 2) {
            m_instances[1].m_fighter->warp(pos, lr, flags);
        }
    }
}

// MATCH-ONLY: the request is read through references, so it is reloaded for every call.
static inline void startEntryScaling(Fighter* fighter, const int& kind, const int& type) {
    fighter->startScaling((Fighter::ScalingKind)kind, (Fighter::ScalingType)type);
}

// HYPOTHESIS: the pending scaling request (m_scalingKind, -1 when none, then m_scalingType).
static inline void applyEntryScaling(ftEntry* entry, int* request) {
    if (request[0] != -1) {
        if (request[0] == 0) {
            if (entry->_0xe & 2) {
                entry->m_instances[0].m_fighter->restoreScaling();
                entry->m_instances[1].m_fighter->restoreScaling();
            } else {
                getActiveFighter(entry)->restoreScaling();
            }
        } else if (entry->_0xe & 2) {
            startEntryScaling(entry->m_instances[0].m_fighter, request[0], request[1]);
            startEntryScaling(entry->m_instances[1].m_fighter, request[0], request[1]);
        } else {
            startEntryScaling(getActiveFighter(entry), request[0], request[1]);
        }
        request[0] = -1;
    }
}

// Applied outside the passes 2..5.
void ftEntry::setScaling(int kind, int type) {
    if (unkF == 6) {
        int* request = &m_scalingKind;
        request[0] = kind;
        request[1] = type;
        gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
        if (scheduler != NULL) {
            int processType = reinterpret_cast<ftEntrySchedulerView*>(scheduler)->m_processType;
            if (processType <= 1 || processType >= 6) {
                applyEntryScaling(this, request);
            }
        }
    }
}

void ftEntry::setCurry() {
    if (unkF == 6) {
        getActiveFighter(this)->setCurry(true, -1);
    }
}

void ftEntry::setSuperStar() {
    if (unkF == 6) {
        getActiveFighter(this)->setSuperStar(true, -1, true);
    }
}

void ftEntry::setZoom(float unk1, int unk2, int unk3) {
    if (unkF == 6) {
        setZoom__7FighterFbsf(getActiveFighter(this), unk2, unk3, unk1);
    }
}

int ftEntry::getTeam(bool useTeamPoint, bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        ftEntry* entry = getEntry(m_heartSwapEntryId);
        if (useTeamPoint == true) {
            return entry->m_param.m_playerNo;
        }
        return entry->m_owner->getTeam();
    }
    if (useTeamPoint == true) {
        return m_param.m_playerNo;
    }
    return m_owner->getTeam();
}

int ftEntry::getTeam2nd(bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        return getEntry(m_heartSwapEntryId)->m_param.m_playerNo;
    }
    return m_param.m_playerNo;
}

// The trainer (instance 3) leaves with the rest of the match unless only one player is left.
void ftEntry::disappearTrainer() {
    if (_0xe & 1) {
        m_instances[3].m_fighter->disappear(g_ftManager->m_mode == 1);
    }
}

bool ftEntry::isProcessTechnique() {
    if ((u8)((u8)unk11_08 != 0) == 1) {
        return true;
    }
    if ((u8)_0x10 != 0) {
        return true;
    }
    if (unkF == 3 && m_changeSucceedWork.unkF8 == 1) {
        return true;
    }
    return false;
}

// HYPOTHESIS: the change target (position, facing and pose).
void ftEntry::prepareChange(float lr, Vec3f* pos, int changePose) {
    // MATCH-ONLY: the position components are read into locals first (all loads precede the stores).
    float z;
    float y;
    float x;
    x = pos->m_x;
    y = pos->m_y;
    z = pos->m_z;
    m_changeSucceedWork.unk0 = x;
    m_changeSucceedWork.unk4 = y;
    m_changeSucceedWork.unk8 = z;
    m_changeSucceedWork.unkC = lr;
    unkC = 7;
    m_changePose = changePose;
    unk11_20 = true;
    if (unkF != 3) {
        unkF = 5;
    }
}

void ftEntry::setHeal(float heal) {
    if (unkF == 6) {
        getActiveFighter(this)->heal(-heal);
        if (_0xe & 2) {
            m_instances[1].m_fighter->heal(-heal);
        }
    }
}

void ftEntry::setVisibilityTrainer(bool visible) {
    if (unkF == 6 && (_0xe & 1)) {
        m_instances[3].m_fighter->setVisibility(visible);
    }
}

// HYPOTHESIS: +0x38 is the entry id counter of pushEntity (starts at 1).
ftEntryManager::ftEntryManager(int entryCapacity) : m_entries(NULL), m_entryCount(entryCapacity) {
    *reinterpret_cast<int*>(_0x38) = 1;
    m_isProcessHeartSwap = false;
    m_heartSwapTimer = -1;
    m_entries = new (static_cast<Heaps::HeapType>(2)) ftEntry[entryCapacity];
    m_entryArrayVector.clear();
    g_ftEntryManager = this;
    m_heartSwapEntryId1 = -1;
    m_heartSwapEntryId2 = -1;
}

ftEntryManager::~ftEntryManager() {
    delete[] m_entries;
    m_entries = NULL;
    g_ftEntryManager = NULL;
}

ftEntry* ftEntryManager::getEntity(u32 entryId) {
    return &m_entries[(u8)entryId];
}

// The instance of the entry whose fighter task has the id.
static inline bool findInstanceFromTaskId(ftEntry* entry, int taskId, int* outInstanceIndex) {
    Fighter* fighter;
    int i;
    for (i = 0; i < entry->m_entryCount; i++) {
        fighter = entry->m_instances[i].m_fighter;
        if (fighter != NULL && (u32)taskId == *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fighter) + 0x28)) {
            if (outInstanceIndex != NULL) {
                *outInstanceIndex = i;
            }
            return true;
        }
    }
    return false;
}

static inline bool findInstanceFromAreaId(ftEntry* entry, int areaId, int* outInstanceIndex) {
    int count = entry->m_entryCount;
    for (int i = 0; i < count; i++) {
        Fighter* fighter = entry->m_instances[i].m_fighter;
        if (fighter != NULL && fn_27_8CC68(fighter, areaId) != -1) {
            if (outInstanceIndex != NULL) {
                *outInstanceIndex = i;
            }
            return true;
        }
    }
    return false;
}

int ftEntryManager::getEntryIdFromAreaId(int areaId, int* outInstanceIndex) {
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        if (findInstanceFromAreaId(static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i), areaId, outInstanceIndex) == true) {
            return static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
        }
    }
    return -1;
}

int ftEntryManager::getEntryIdFromTaskId(int taskId, int* outInstanceIndex) {
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        if (findInstanceFromTaskId(static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i), taskId, outInstanceIndex) == true) {
            return static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
        }
    }
    return -1;
}

int ftEntryManager::getEntryIdFromPlayerNo(int playerNo) {
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        if (playerNo == static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_param.m_playerNo) {
            return static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
        }
    }
    return -1;
}

// HYPOTHESIS: registers the first free entry (state 7) from the start slot (0 for unk 1, else 4) and returns its id
// (a wrapping counter in the high half, the index in the low half), or -1.
int ftEntryManager::pushEntity(int unk) {
    for (int i = (unk == 1) ? 0 : 4; i < (int)m_entryCount; i++) {
        if (m_entries[i].unkF == 7) {
            int counter = *reinterpret_cast<int*>(_0x38);
            int id = (counter << 16) | i;
            counter++;
            *reinterpret_cast<int*>(_0x38) = counter;
            if (counter > 0xFFFF) {
                *reinterpret_cast<int*>(_0x38) = 0;
            }
            ftEntry* entry = &m_entries[i];
            m_entryArrayVector.push(entry);
            m_entries[i].m_entryId = id;
            return id;
        }
    }
    return -1;
}

void ftEntryManager::process() {
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        m_entryArrayVector.at(i)->process();
    }
}

bool ftEntryManager::isValid(int entryId) {
    if (entryId != -1 && (int)(u8)entryId < (int)m_entryCount && m_entries[(u8)entryId].m_entryId == entryId) {
        return true;
    }
    return false;
}

void ftEntryManager::endSwap(bool unk) {
    if (m_isProcessHeartSwap == true) {
        setSwap(false, m_heartSwapEntryId1, m_heartSwapEntryId2, unk, -1);
    }
}

ftEntry::~ftEntry() {
}

void ftEntry::startResult() {
    Vec3f pos = m_owner->getStartPos();
    int startMode = 5;
    gmResultInfo* resultInfo = g_GameGlobal->m_resultInfo;
    gmGlobalModeMelee* modeMelee = g_GameGlobal->m_modeMelee;
    if (resultInfo->m_decisionKind == gmResultInfo::Decision_NoContest) {
        s16 manageId = g_ftManager->m_eventManageModule.getManageId();
        ftOutsideEventPresenter presenter(manageId, m_entryId);
        presenter.notifyOutsideEventResultWin(0);
    } else if ((bool)g_ftManager->m_isTeams == true) {
        if (resultInfo->m_winningTeam == (u8)modeMelee->m_playersInitData[m_param.m_playerNo].m_teamNo) {
            startMode = 4;
        }
    } else {
        u8 idx = modeMelee->m_playersInitData[m_param.m_playerNo].m_playerNo;
        if (resultInfo->m_playersResultInfo[idx].m_rank == 0) {
            startMode = 4;
        }
    }
    if (_0xe & 1) {
        getActiveFighter(this)->start(&pos, 1.0f, 0.0f, startMode, false);
        m_instances[3].m_fighter->trainerStart(1.0f, &pos, &pos, startMode, false);
    } else if (_0xe & 2) {
        getFighter(0)->start(&pos, 1.0f, 0.0f, startMode, false);
        if (!m_owner->isSubFighterStartStandby()) {
            getFighter(1)->start(&pos, 1.0f, 0.0f, startMode, false);
        }
    } else {
        getActiveFighter(this)->start(&pos, 1.0f, 0.0f, startMode, false);
    }
}

#include <mt/mt_vector.h>
// TODO: clean up, give variables real names
namespace jj_113C0C {
struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Inner {
    char pad0[8];
    u32 top : 3;
    u32 mode : 3;
    u32 type : 3;
    u32 sub : 3;
    u32 flag : 1;
    u32 rest : 19;
    char padC[0x10];
    Vec3 pos;
    float value;
    Vec4 a;
    Vec4 b;
    char pad4C[0x14];
    Vec3 zero;
};
struct Self {
    char pad0[0x28];
    void* work;
    char pad2C[0x2c];
    u32 type;
    char pad5C[0x134];
    Inner* inner;
    s32 result;
};
extern "C" {
s32 getAdventureUnitKind__7ftOwnerFv(void*);
void regist__9cmSubjectFv(Inner*);
void setPos__9cmSubjectFP5Vec3f(Inner*, const Vec3*);
void setRange__9cmSubjectFP6Rect2D(Inner*, const Vec4*);
void updateDispStatus__9cmSubjectFv(Inner*);
}
extern float lbl_27_rodata_FB8;

extern "C" void setTemporaryCamera__7ftEntryFfP6Rect2DP5Vec3fi(Self* self, Vec4* arg1, Vec3* arg2, s32 arg3, float farg0) {
    if (self->inner != 0) {
        regist__9cmSubjectFv(self->inner);
        self->inner->mode = 3;
        if (getAdventureUnitKind__7ftOwnerFv(self->work) == 0)
            self->inner->type = 5;
        else
            self->inner->type = 4;
        self->inner->sub = self->type;
        setRange__9cmSubjectFP6Rect2D(self->inner, arg1);
        {
            Inner* p = self->inner;
            float w, z, y, x;
            x = arg1->x;
            y = arg1->y;
            p->b.x = x;
            z = arg1->z;
            p->b.y = y;
            w = arg1->w;
            p->b.z = z;
            p->b.w = w;
        }
        self->inner->value = farg0;
        setPos__9cmSubjectFP5Vec3f(self->inner, arg2);
        Inner* p = self->inner;
        float value, z, y, x;
        x = arg2->x;
        y = arg2->y;
        p->pos.x = x;
        z = arg2->z;
        p->pos.y = y;
        value = lbl_27_rodata_FB8;
        p->pos.z = z;
        Vec3 zero = {value, value, value};
        self->inner->zero = zero;
        self->inner->flag = 0;
        self->inner->top = 0;
        updateDispStatus__9cmSubjectFv(self->inner);
        self->result = arg3;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_113D94 {
struct Vec3f {
    float x;
    float y;
    float z;
};

struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

struct Inner {
    char pad0[0x28];
    float unk28;
    Vec4f unk2C;
    Vec4f unk3C;
};

struct Self {
    char pad0[0x190];
    Inner* unk190;
    s32 unk194;
    u32 unk198;
    Vec3f unk19C;
    float unk1A8;
};

extern "C" void updateDispStatus__9cmSubjectFv(Inner* p);

extern "C" void setIntarpolateTemporaryCamera__7ftEntryFffii(Self* self, Vec3f* v, u32 flags, float f1, float f2) {
    if (self->unk190 != 0 && f1 != self->unk190->unk28) {
        Vec4f a = self->unk190->unk2C;
        self->unk190->unk2C.x = -a.x;
        self->unk190->unk2C.y = -a.y;
        Vec4f b = self->unk190->unk3C;
        self->unk190->unk3C.x = -b.x;
        self->unk190->unk3C.y = -b.y;
        self->unk190->unk28 = f1;
        updateDispStatus__9cmSubjectFv(self->unk190);
    }
    float vz;
    float vy;
    float vx;
    vx = v->x;
    vy = v->y;
    vz = v->z;
    self->unk19C.x = vx;
    self->unk19C.y = vy;
    self->unk19C.z = vz;
    self->unk198 = flags;
    self->unk1A8 = f2;
    self->unk194 = -1;
}
}

void ftEntry::toStartSequence(u8 mode) {
    unkC = mode;
    if (unkF == 3) {
        if (_0xe & 1) {
            startGame();
            unkF = 3;
        }
    } else {
        gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
        if (scheduler != NULL) {
            if (g_GameGlobal->isJustGameFrame() == true) {
                // MATCH-ONLY: the word is copied before the process type is read.
                ftEntrySchedulerView view = *reinterpret_cast<ftEntrySchedulerView*>(scheduler);
                if (view.m_processType <= 1) {
                    startGame();
                    return;
                }
            }
            unkF = 5;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_114ABC {
extern "C" void fn_27_114ABC(void) {}
}

// TODO: clean up, give variables real names
namespace jj_114D80 {
extern "C" void change__7FighterFPvi(void) {}
}

// TODO: clean up, give variables real names
namespace jj_115358 {
extern "C" void fn_27_115358(void) {}
}

// TODO: clean up, give variables real names
namespace jj_11535C {

extern "C" {
unsigned char getRank__7ftEntryFv(char *p)
{
    int idx = *(int *)(p + 0x58);
    char *g = (char *)::g_GameGlobal;
    char *a = *(char **)(g + 0x8);
    char *b = *(char **)(g + 0x18);
    unsigned char sub = *(unsigned char *)(a + idx * 0x5c + 0x9b);
    return *(unsigned char *)(b + sub * 0x2ac + 0x32);
}
}
}

// TODO: clean up, give variables real names
namespace jj_11538C {
typedef unsigned char u8;
typedef int s32;

extern "C" {
extern char* g_GameGlobal;
}

extern "C" void* getRankPoint__7ftEntryFv(char* p) {
    s32 idx = *(s32*)(p + 0x58);
    char* g = g_GameGlobal;
    char* a = *(char**)(g + 0x8) + idx * 0x5c;
    s32 sub = *(u8*)(a + 0x9b);
    char* b = *(char**)(g + 0x18);
    return *(void**)(b + sub * 0x2ac + 0x27c);
}
}

// MATCH-ONLY: the dragoon functions call this constructor out of line.
#pragma auto_inline off
ftOutsideEventPresenter::ftOutsideEventPresenter(int entryId, s16 manageId) :
    soEventPresenter<ftOutsideEventObserver>(manageId, 0, soEventPresenterLocalStoreTag()), m_entryId(entryId) { }
#pragma auto_inline reset

// TODO: clean up, give variables real names
namespace jj_11581C {
struct fn_27_Obj {
    char pad[0xc];
    unsigned char unk_c;
};

extern "C" {
int fn_27_11581C(fn_27_Obj* p) {
    return p->unk_c == 6;
}
}
}

// TODO: clean up, give variables real names
namespace jj_115964 {
extern "C" void disappear__7FighterFb(void) {}
}

extern const float lbl_27_rodata_FB8[4];

Fighter* ftEntry::fn_27_115E3C(Vec3f* target, int idx, float* out_min, float f) {
    const float* constants = lbl_27_rodata_FB8;
    float high;
    float base;
    float min;
    Fighter* ent;
    Fighter* result = 0;
    unsigned char count;

    min = constants[2];

    if (idx == 0)
        count = 1;
    else
        count = m_entryCount;

    high = constants[3];
    int counter = 0;
    base = constants[0];

    for (; counter < (int)count; counter++) {
        if (counter == 0)
            ent = m_instances[m_activeInstanceIndex].m_fighter;
        else
            ent = m_instances[1].m_fighter;

        Vec3f hip = ftExternalValueAccesser::getHipPos(ent);

        if (base != f) {
            if (high == f) {
                if (hip.m_x > target->m_x)
                    break;
            } else {
                if (hip.m_x < target->m_x)
                    break;
            }
        }

        Vec2f goal;
        Vec2f current;
        Vec2f delta;
        current.m_x = hip.m_x;
        current.m_y = hip.m_y;
        goal.m_x = target->m_x;
        goal.m_y = target->m_y;
        delta.m_x = goal.m_x - current.m_x;
        delta.m_y = goal.m_y - current.m_y;
        float dist2 = delta.m_x * delta.m_x + delta.m_y * delta.m_y;

        if (dist2 < min) {
            min = dist2;
            result = ent;
        }
    }

    *out_min = min;
    return result;
}

// ftEntry::setController of the map: starts or stops the controller and its log for every fighter.
extern "C" void fn_27_116CCC(ftEntry* entry, bool isActive, bool isLogActive) {
    for (int i = 0; i < entry->m_entryCount; i++) {
        Fighter* fighter = entry->getFighter(i);
        if (fighter != NULL) {
            fighter->activateController(isActive);
            fighter->activateControllerLog(isLogActive);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_116DD4 {
class Entry { public: char pad[0x3C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual unsigned int check(u32,u32); };
struct Slot { Entry* ptr; u32 pad; };
struct Obj { unsigned char pad[10]; unsigned char index; unsigned char pad2[3]; unsigned char flags; unsigned char type; char pad3[36]; Slot entries[9]; };
extern "C" s32 fn_27_116DD4(const Obj* self,s32 a,s32 b,u32 c) {
    if (self->type != 6) {
        if (self->flags&1) { Entry* p=self->entries[3].ptr; if(p&&p->check(a,b)==1)return 1; }
        if(((ftEntry*)self)->m_changeSucceedWork.isIncludeDummyFighter((float*)a,(Vec3f*)b)==1)return 1;
    } else {
        Entry* p=self->entries[self->index].ptr;
        if(p&&p->check(a,b)==1)return 1;
        if((self->flags&2)&&c==1){Entry* p2=self->entries[1].ptr;if(p2&&p2->check(a,b)==1)return 1;}
    }
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_116F5C {
extern "C" void fn_27_116F5C(void) {}
}

// Entry-event presenter built on the stack by the notify functions (as in ft_owner.cpp).
class ftEntryEventPresenter : public soEventPresenter<ftEntryEventObserver> {
public:
    ftEntryEventPresenter(short manageId, short unitId)
        : soEventPresenter<ftEntryEventObserver>(manageId, unitId, soEventPresenterLocalStore) {}
    virtual ~ftEntryEventPresenter() {}
    void notifyEventBeat() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventBeat();
        }
    }
    void notifyEventDeadPartner(int instanceIndex, int unk) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventDeadPartner(instanceIndex, unk);
        }
    }
    void notifyEventPartnerResourcePrepared() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventPartnerResourcePrepared();
        }
    }
    void notifyEventPokeTrainerReplace(int unk) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventPokeTrainerReplace(unk);
        }
    }
    void notifyEventPikminFinalAttack(float unk1, int unk2) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventPikminFinalAttack(unk1, unk2);
        }
    }
    void notifyEventKirbyResourceLoaded(int index) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventKirbyResourceLoaded(index);
        }
    }
    void notifyEventKirbyResourceUnLoaded(int index) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventKirbyResourceUnLoaded(index);
        }
    }
    void notifyEventExitFighter(int slotIndex, int unk) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < static_cast<int>(list->size()); i++) {
            list->atIndex(i)->notifyEventExitFighter(slotIndex, unk);
        }
    }
};

// TODO: clean up, give variables real names
namespace jj_117340 {
extern "C" void notifyEventDeadPartner__20ftEntryEventObserverFi(void) {}
}

void ftEntry::notifyBeat() {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventBeat();
}

// TODO: clean up, give variables real names
namespace jj_117674 {
extern "C" void fn_27_117674(void) {}
}

void ftEntry::notifyReplacePokeTrainer(int unk) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventPokeTrainerReplace(unk);
}

// TODO: clean up, give variables real names
namespace jj_1179B8 {
extern "C" void notifyEventPokeTrainerReplace__20ftEntryEventObserverFUc(void) {}
}

void ftEntry::notifyPikminFinalAttack(float unk1, int unk2) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventPikminFinalAttack(unk1, unk2);
}

// TODO: clean up, give variables real names
namespace jj_117D0C {
extern "C" void fn_27_117D0C(void) {}
}

void ftEntry::notifyKirbyResourceLoaded(int index) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventKirbyResourceLoaded(index);
}

// TODO: clean up, give variables real names
namespace jj_118050 {
extern "C" void fn_27_118050(void) {}
}

void ftEntry::notifyKirbyResourceUnLoaded(int index) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventKirbyResourceUnLoaded(index);
}

// TODO: clean up, give variables real names
namespace jj_118394 {
extern "C" void fn_27_118394(void) {}
}

void ftEntry::notifyExitFighter(int slotIndex, int unk) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventExitFighter(slotIndex, unk);
}

// TODO: clean up, give variables real names
namespace jj_1186D0 {
extern "C" void fn_27_1186D0(void) {}
}

// TODO: clean up, give variables real names
namespace jj_118E6C {
extern "C" void notifyEventPartnerResourcePrepared__20ftEntryEventObserverFv(void) {}
}

// TODO: clean up, give variables real names
namespace jj_119214 {
struct Data {
    unsigned int unused;
    unsigned int value;
};

struct Container {
    virtual void slot08();
    virtual void slot0C();
    virtual Data** at(int index);
    virtual int size();
};

struct Object {
    unsigned char unused[8];
    Container array;
};

extern "C" int enumEntryId__14ftEntryManagerFi(Object* self, unsigned int* output) {
    int count = 0;
    int size = self->array.size();

    for (int i = 0; i < size; i++) {
        *output++ = (*self->array.at(i))->value;
        count++;
    }

    return count;
}
}


// TODO: clean up, give variables real names
namespace jj_119214 {
// HYPOTHESIS: the entry ids of the entries that include the given fighter; the optional 12-byte infos advance with
// each found entry.
extern "C" int enumIncludeEntryId__14ftEntryManagerFi(Object* self, s32 a, unsigned int* output, char* infos, u32 c) {
    char* info;
    int count = 0;
    int size = self->array.size();
    info = infos;

    for (int i = 0; i < size; i++) {
        u32 found;
        if (infos != NULL) {
            found = jj_116DD4::fn_27_116DD4(reinterpret_cast<const jj_116DD4::Obj*>(*self->array.at(i)), a,
                                             reinterpret_cast<s32>(info), c);
        } else {
            found = jj_116DD4::fn_27_116DD4(reinterpret_cast<const jj_116DD4::Obj*>(*self->array.at(i)), a, 0, c);
        }
        if (found == 1) {
            *output++ = (*self->array.at(i))->value;
            info += 0xC;
            count++;
        }
    }

    return count;
}
}

// The active fighter, or both fighters of a pair (the sub fighter may start on standby).
inline void ftEntry::startFighter(Vec3f* pos, float lr, int kind, bool isAdventure) {
    if (_0xe & 2) {
        getFighter(0)->start(pos, lr, m_owner->getDamage(), kind, isAdventure);
        if (!m_owner->isSubFighterStartStandby()) {
            getFighter(1)->start(pos, lr, m_owner->getDamage(), kind, isAdventure);
        }
    } else {
        getActiveFighter(this)->start(pos, lr, m_owner->getDamage(), kind, isAdventure);
    }
}

inline void ftEntry::restartFighter(Vec3f* pos, float lr, int kind) {
    if (_0xe & 2) {
        getFighter(0)->restart(pos, lr, m_owner->getDamage(), kind);
        if (!m_owner->isSubFighterStartStandby()) {
            getFighter(1)->restart(pos, lr, m_owner->getDamage(), kind);
        }
    } else {
        getActiveFighter(this)->restart(pos, lr, m_owner->getDamage(), kind);
    }
}

inline void ftEntry::notifyChangeEnd() {
    if (isChanging() == true && m_prevInstanceIndex != 0xFF) {
        s16 manageId = g_ftManager->m_eventManageModule.getManageId();
        ftOutsideEventPresenter presenter(manageId, m_entryId);
        presenter.notifyOutsideEventChangeEnd(m_param.m_playerNo, m_activeInstanceIndex, m_instances[m_activeInstanceIndex].m_kind);
        m_input->fn_27_1244CC();
    }
}

// The change is over: the camera, the effect and the dummy fighter that carried it are released.
inline void ftEntry::endChangeSucceed() {
    if (isChanging() == true) {
        removeTemporaryCamera();
        if (m_changeSucceedWork.unkFC != 0) {
            g_ecMgr->endEffect(m_changeSucceedWork.unkFC);
            m_changeSucceedWork.unkFC = 0;
        }
        m_changeSucceedWork.deactivateDummyFighter();
        m_changeSucceedWork.init();
        unk11_10 = false;
    }
}

void ftEntry::startGame() {
    ftOwner* owner;
    switch (unkC) {
    case 1: {
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        Vec3f pos = m_owner->getStartPos();
        float lr = m_owner->getStartLr();
        if (_0xe & 1) {
            Vec3f trainerPos = m_owner->getTrainerStartPos();
            m_instances[3].m_fighter->trainerStart(lr, &trainerPos, &pos, 0, false);
        } else {
            startFighter(&pos, lr, 0, false);
        }
        m_input->setEnable(true);
        unkF = 6;
        break;
    }
    case 2:
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        start(false);
        m_input->setEnable(true);
        unkF = 6;
        break;
    case 5:
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        start(true);
        m_input->setEnable(true);
        unkF = 6;
        break;
    case 3:
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        m_owner->setOnRebirth(true);
        restart();
        if (unkF != 3) {
            m_input->setEnable(true);
            unkF = 6;
        }
        break;
    case 4: {
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        Vec3f pos = m_owner->getStartPos();
        float lr = m_owner->getStartLr();
        if (_0xe & 1) {
            m_instances[3].m_fighter->trainerRestart(lr, &pos.m_x, true, false);
        } else {
            startFighter(&pos, lr, 1, true);
        }
        m_input->setEnable(true);
        unkF = 6;
        break;
    }
    case 6:
        m_input->setEnable(true);
        startResult();
        m_input->setEnable(false);
        unkF = 6;
        break;
    case 7:
        m_input->setEnable(false);
        notifyChangeEnd();
        m_changeSucceedWork.unk5C = m_owner->getDamage();
        getActiveFighter(this)->change(&m_changeSucceedWork, m_changePose);
        endChangeSucceed();
        m_input->setEnable(true);
        unkF = 6;
        break;
    }
    unk11_02 = false;
}

// HYPOTHESIS: the start kind passed on to the fighters is 1 for a first start and 2 for a later one.
void ftEntry::start(bool isRebirth) {
    Vec3f pos = m_owner->getStartPos();
    float lr = m_owner->getStartLr();
    bool isAdventure = g_ftManager->m_mode == 1;
    int kind = 2;
    if (!isRebirth) {
        kind = 1;
    }
    if (_0xe & 1) {
        Vec3f trainerPos = pos;
        if (!isAdventure) {
            trainerPos = m_owner->getTrainerStartPos();
        }
        m_instances[3].m_fighter->trainerStart(lr, &trainerPos, &pos, kind, isAdventure);
        if (isAdventure == true || kind == 2) {
            getActiveFighter(this)->start(&pos, lr, m_owner->getDamage(), kind, isAdventure);
        }
    } else {
        startFighter(&pos, lr, kind, isAdventure);
    }
}

// HYPOTHESIS: outside the adventure mode's main unit the trainer brings the Pokemon back.
void ftEntry::restart() {
    Vec3f pos = m_owner->getStartPos();
    float lr = m_owner->getStartLr();
    bool isAdventureMain = false;
    if (g_ftManager->m_mode == 1 && m_owner->getAdventureUnitKind() == 1) {
        isAdventureMain = true;
    }
    if (_0xe & 1) {
        if (!isAdventureMain) {
            m_instances[3].m_fighter->trainerRestart(lr, &pos.m_x, false, false);
        } else {
            notifyChangeEnd();
            getActiveFighter(this)->restart(&pos, lr, m_owner->getDamage(), isAdventureMain);
            endChangeSucceed();
        }
    } else {
        notifyChangeEnd();
        restartFighter(&pos, lr, isAdventureMain);
        endChangeSucceed();
    }
}

static inline void removeFinalResource(int slotIndex) {
    g_ftSlotManager->m_slots[slotIndex].remove(0xFF, 0x1000, 0);
}

// Hands the Final Smash to the active fighter; the resources of the other entries' Final Smashes leave memory first.
bool ftEntry::setFinal(bool isDiscretion) {
    if (!(_0xe & 0x20)) {
        Fighter* fighter = getActiveFighter(this);
        if (fighter != NULL && fighter->isAcceptFinal() == true) {
            int count = g_ftEntryManager->getEntryCount();
            for (int i = 0; i < count; i++) {
                removeFinalResource(g_ftEntryManager->getEntry(i)->m_slotIndex);
            }
            fighter->setAvailableFinal(isDiscretion);
            ftSlot& slot = g_ftSlotManager->m_slots[m_slotIndex];
            if (_0xe & 1) {
                slot.load(3, 0x1000, 0);
            } else if (_0xe & 2) {
                slot.load(0, 0x1000, 0);
            } else {
                slot.load(m_activeInstanceIndex, 0x1000, 0);
            }
            _0x10 = 1;
            return true;
        }
    }
    return false;
}

// The active fighter leaves; process exchanges the resources and startGame brings the next instance in.
void ftEntry::startChange(int nextInstanceIndex, bool isTemporaryCamera, bool unk3) {
    m_nextInstanceIndex = nextInstanceIndex;
    s16 manageId = g_ftManager->m_eventManageModule.getManageId();
    ftOutsideEventPresenter presenter(manageId, m_entryId);
    presenter.notifyOutsideEventChangeStart(m_param.m_playerNo, m_activeInstanceIndex, m_instances[m_activeInstanceIndex].m_kind);
    getActiveFighter(this)->setupChangeSucceedWork(&m_changeSucceedWork);
    getActiveFighter(this)->deactivate();
    if (isTemporaryCamera == true) {
        setTemporaryCamera(m_changeSucceedWork.unkC, reinterpret_cast<Rect2D*>(m_changeSucceedWork.unkDC),
                           reinterpret_cast<Vec3f*>(&m_changeSucceedWork.unkEC), -1);
    }
    m_input->setEnable(false);
    unk11_80 = false;
    unkC = 7;
    unkF = 3;
    m_changeStep = 0;
    unk11_40 = isTemporaryCamera;
    unk11_10 = true;
    unk11_08 = unk3;
    unk11_20 = !hasTrainer();
    OSReport("#fighter change begin [gameframe:%d] \n", (int)g_GameGlobal->getGameFrame());
}

void ftEntry::notifyDead(int unk) {
    s32 manageId = m_eventManageModule.getManageId();
    ftEntryEventPresenter presenter(manageId, 2);
    presenter.notifyEventDeadPartner(m_activeInstanceIndex, unk);
}

static inline bool createRestInstance(ftEntry* entry) {
    u8 count = entry->m_entryCount;
    for (u8 i = 0; i < count; i++) {
        if (entry->getFighter(i) == NULL) {
            Fighter* fighter = createFighter(entry, i);
            fighter->postCreate();
            fighter->deactivate();
            return true;
        }
    }
    return false;
}

void ftEntry::process() {
    switch (unkF) {
    case 3:
        switch (m_changeStep) {
        case 0: {
            u32 flags;
            ftSlot& slot = g_ftSlotManager->m_slots[m_slotIndex];
            if (unk11_80) {
                m_prevInstanceIndex = m_activeInstanceIndex;
                flags = 0;
                if (!(_0xe & 0x80)) {
                    flags |= 0x100;
                }
                if (!(_0xe & 0x10)) {
                    flags |= 0xC0;
                }
                if (!(_0xe & 0x8)) {
                    flags |= 0x8;
                }
                slot.remove(m_prevInstanceIndex, flags, 0);
                m_activeInstanceIndex = m_nextInstanceIndex;
                slot._0x15d[1] = 0;
                slot.load(m_activeInstanceIndex, flags, 0);
                slot._0x159[1] = m_activeInstanceIndex;
                m_changeStep = 1;
            }
            break;
        }
        case 1: {
            ftSlot& slot = g_ftSlotManager->m_slots[m_slotIndex];
            if (slot.isReadyRemove() == true) {
                if (isChangeCamera() == true || (_0xe & 0x40)) {
                    m_changeStep = 3;
                } else {
                    m_changeStep = 2;
                }
                ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
                presenter.notifyEventPartnerResourcePrepared();
                slot._0x15d[1] = 1;
            }
            break;
        }
        case 2:
            if (isChangeReady() == true) {
                m_changeStep = 3;
            }
            break;
        case 3:
            OSReport("#fighter change end [gameframe:%d] \n", (int)g_GameGlobal->getGameFrame());
            standbyInstance(m_instances[m_activeInstanceIndex]);
            if (isChangeCamera() == true || !(_0xe & 0x40)) {
                unkF = 5;
                startGame();
            } else {
                unkF = 4;
            }
            m_changeStep = 4;
            break;
        }
        break;
    case 5:
        startGame();
        break;
    case 4:
        if (unkC == 3) {
            unkF = 5;
            startGame();
        }
        break;
    }

    switch (_0x10) {
    case 2: {
        ftSlot& slot = g_ftSlotManager->m_slots[m_slotIndex];
        if (lbl_27_bss_5088 <= 0 && fn_27_120DCC(&slot) != true) {
            _0x10 = 3;
            g_ftManager->m_isWaitingDraw = true;
            m_finalRemoveWait = 8;
        }
        break;
    }
    case 3:
        if (m_finalRemoveWait > 0) {
            m_finalRemoveWait--;
        } else if (g_ftManager->isWaitingDraw() != true) {
            g_ftSlotManager->m_slots[m_slotIndex].remove(0xFF, 0x1000, 0);
            _0x10 = 0;
        }
        break;
    }

    processTemporaryCamera();
    m_input->process();
    if (unk11_04 == true) {
        unk11_04 = createRestInstance(this);
    }
}

inline bool ftEntry::isHeartSwapEnable() {
    if (unkF != 6) {
        return false;
    }
    return getActiveFighter(this)->isHeartSwapEnableCondition();
}

// HYPOTHESIS: a fighter in situation 5 cannot be reached.
inline bool ftEntry::isInRange(const Vec3f* pos, float radius) {
    if (unkF == 6) {
        Fighter* fighter = getActiveFighter(this);
        if (soExternalValueAccesser::getSituationKind(fighter) != 5) {
            Vec3f fighterPos = soExternalValueAccesser::getPrevRoughPos(fighter);
            Vec2f diff(pos->m_x - fighterPos.m_x, pos->m_y - fighterPos.m_y);
            float range = radius * radius;
            if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < range) {
                return true;
            }
        }
    }
    return false;
}

inline void ftEntry::setTeam(int team, int pointTeam, bool isEnd) {
    getActiveFighter(this)->setTeam(team, pointTeam, isEnd);
    if (_0xe & 2) {
        m_instances[1].m_fighter->setTeam(team, pointTeam, isEnd);
    }
}

// What an entry hands over to the other one in a heart swap.
struct ftHeartSwapInfo {
    int m_entryId;
    int m_team;
    int m_playerNo;
    float m_damage;
    float m_hitPointMax;
    int m_contNo;
    s8 m_inputType;
    u8 m_cpuType;
    int m_cpuRank;

    void set(int entryId, ftEntry* entry) {
        m_entryId = entryId;
        m_team = entry->m_owner->getTeam();
        m_playerNo = entry->m_param.m_playerNo;
        m_damage = entry->m_owner->getDamage();
        m_hitPointMax = entry->m_owner->getHitPointMax();
        m_contNo = entry->m_param.m_contNo;
        m_inputType = entry->m_input->getType();
        m_cpuType = entry->m_input->getCpuType();
        m_cpuRank = entry->m_input->getCpuRank();
    }
};

void ftEntryManager::setSwap(bool isStart, int entryId1, int entryId2, bool unk, int frame) {
    ftEntry* entry1 = getEntity(entryId1);
    ftEntry* entry2 = getEntity(entryId2);
    ftHeartSwapInfo infos[2] = { 0 };
    infos[0].set(entryId1, entry1);
    infos[1].set(entryId2, entry2);
    for (u32 i = 0; i < 2; i++) {
        ftHeartSwapInfo& other = infos[i == 0];
        ftEntry* entry = getEntity(infos[i].m_entryId);
        entry->m_owner->setHitPointMax(other.m_hitPointMax);
        entry->m_owner->setDamage(other.m_damage, false);
        entry->m_input->setType(other.m_inputType);
        entry->m_input->setCpuType(other.m_cpuType);
        entry->m_input->setCpuRank(other.m_cpuRank);
        if (isStart == true) {
            getActiveFighter(entry)->setHeartSwap(other.m_entryId, -1, unk);
            entry->setTeam(other.m_team, other.m_playerNo, false);
            fn_27_124830(entry->m_input, other.m_contNo);
            entry->m_heartSwapEntryId = other.m_entryId;
        } else {
            entry->m_heartSwapEntryId = -1;
            getActiveFighter(entry)->setHeartSwap(-1, other.m_entryId, unk);
            entry->setTeam(infos[i].m_team, infos[i].m_playerNo, true);
            fn_27_124830(entry->m_input, infos[i].m_contNo);
        }
    }
    if (isStart == true) {
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, -1);
            presenter.notifyEventHeartSwapStart(entryId1, entryId2);
        }
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, entryId1);
            presenter.notifyOutsideEventSetDamage(0.0f, false, false);
        }
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, entryId2);
            presenter.notifyOutsideEventSetDamage(0.0f, false, false);
        }
        m_heartSwapEntryId1 = entryId1;
        m_heartSwapEntryId2 = entryId2;
    } else {
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, -1);
            presenter.notifyEventHeartSwapEnd(entryId1, entryId2);
        }
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, entryId1);
            presenter.notifyOutsideEventSetDamage(0.0f, false, false);
        }
        {
            s16 manageId = g_ftManager->m_eventManageModule.getManageId();
            ftOutsideEventPresenter presenter(manageId, entryId2);
            presenter.notifyOutsideEventSetDamage(0.0f, false, false);
        }
        m_heartSwapEntryId1 = -1;
        m_heartSwapEntryId2 = -1;
    }
    m_heartSwapTimer = frame;
    m_isProcessHeartSwap = isStart;
}

// Swaps the hearts of two random fighters within the radius (Manaphy).
void ftEntryManager::startSwap(Vec3f* pos, float radius, int frame) {
    int entryIds[9];
    int entryCount = 0;
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        if (m_entryArrayVector.at(i)->isHeartSwapEnable() == true && m_entryArrayVector.at(i)->isInRange(pos, radius) == true) {
            int entryId = m_entryArrayVector.at(i)->m_entryId;
            entryIds[entryCount] = entryId;
            entryCount++;
        }
    }
    if (entryCount > 1) {
        if (entryCount > 2) {
            int index = randi(entryCount);
            int entryId1 = entryIds[index];
            int offset = randi(entryCount - 1);
            offset += index;
            int index2 = offset + 1;
            if (index2 >= entryCount) {
                index2 -= entryCount;
            }
            int entryId2 = entryIds[index2];
            entryIds[0] = entryId1;
            entryIds[1] = entryId2;
        }
        if (m_isProcessHeartSwap == true) {
            if ((entryIds[0] == m_heartSwapEntryId1 || entryIds[0] == m_heartSwapEntryId2) &&
                (entryIds[1] == m_heartSwapEntryId1 || entryIds[1] == m_heartSwapEntryId2)) {
                m_heartSwapTimer = frame;
                return;
            }
        }
        endSwap(false);
        setSwap(true, entryIds[0], entryIds[1], true, frame);
    }
}

static inline void applyRequestedScaling(ftEntry* entry) {
    if (entry->unkF == 6) {
        applyEntryScaling(entry, &entry->m_scalingKind);
    }
}

// Ends a heart swap that ran out (it waits while a swapped fighter cannot change back) and applies the scaling requests.
void ftEntryManager::processHit() {
    if (m_isProcessHeartSwap == true && --m_heartSwapTimer <= 0) {
        // MATCH-ONLY: the reference gives the count the register of the original.
        int const& count = m_entryArrayVector.size();
        for (int i = 0; i < count; i++) {
            if (m_entryArrayVector.at(i)->m_heartSwapEntryId != -1 && !m_entryArrayVector.at(i)->isHeartSwapEnable()) {
                m_heartSwapTimer = 60;
                return;
            }
        }
        endSwap(true);
    }
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        applyRequestedScaling(m_entryArrayVector.at(i));
    }
}

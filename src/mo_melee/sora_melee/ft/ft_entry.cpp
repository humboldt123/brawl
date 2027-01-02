#define SO_EVENT_UNIT_IMPL_NO_OBSERVER_NUM
#define SO_EVENT_UNIT_CTOR_IN_CLASS
#define SO_ARRAY_VECTOR_ABSTRACT_DTOR_AFTER_CLEAR
#define SO_ARRAY_FIXED_PURE_IS_NULL
#define FT_ENTRY_ARRAY_AT_THROUGH_BASE
#define SO_ARRAY_VECTOR_NATIVE
#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#define SO_EVENT_UNIT_WORK_AREA_DTOR_OWNER
#define FT_ENTRY_OBSERVER_RECORDS
#define SO_INSTANCE_MANAGER_ADD_PLAIN_RECORD
#define FT_ENTRY_UNIT
#define FT_EVENT_UNIT_INSTANCE_IN_CLASS
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE
#define FT_INSTANCE_MANAGER_UNIT
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#include <so/so_array.h>
// BYTES: the weak members come out template by template, in the reverse order of these first declarations.
template <class T>
class soInstanceManagerFullProperty;
template <class T>
class soEventUnitWrapper;
template <class T>
class soInstanceManagerFixed;
template <class T>
class soInstanceUnitFullProperty;
template <class T>
class soEventUnitImpl;
template <class T, u32 C>
class soInstanceManagerFullPropertyVector;
template <typename T, s32 C>
class soEventUnitWithWorkArea;
#include <ft/ft_event_unit_instance.h>
#include <so/so_instance_manager.h>
// BYTES: the event manager and its record array are complete before ftEntry's event manage entity (their vtables come after the
// entity's two manager bases in .data).
static_assert(sizeof(soInstanceManager<soEventUnit*>) == 0x8, "soInstanceManager size");
static_assert(sizeof(soArrayVector<soInstanceUnit<soEventUnit*>, 1>) == 0x14, "soArrayVector size");
#include <cm/cm_subject.h>
#include <ec/ec_mgr.h>
#include <ft/ft_entry.h>
#include <ft/ft_entry_manager.h>
#include <so/event/so_event_system.h>
// BYTES: the event unit wrapper of the outside observers is complete before ftOutsideEventPresenter (its type record follows the presenter's).
class ftOutsideEventObserver;
static_assert(sizeof(soEventUnitWrapper<ftOutsideEventObserver>) == 0x8, "soEventUnitWrapper size");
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
extern int g_wnFinalArticleCount; // HYPOTHESIS: a count of the ftSlot unit; the Final Smash resources stay loaded while it is above 0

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

inline void ftEntry::setTeam(int team, int pointTeam, bool isEnd) {
    getActiveFighter(this)->setTeam(team, pointTeam, isEnd);
    if (_0xe & 2) {
        m_instances[1].m_fighter->setTeam(team, pointTeam, isEnd);
    }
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
        ftEntry::Instance& inst = m_instances[i];
        if (inst.m_fighter != NULL) {
            g_ftManager->exitFighter(m_slotIndex, inst.m_kind);
            g_ftInstanceManager.remove(inst.m_fighter);
            inst.m_fighter = NULL;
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

static inline const char* nameOf(const Fighter* fighter) {
    return fighter->m_taskName;
}

static inline int idOf(const ftEntry* entry) {
    return entry->m_entryId;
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
    reportCreate(idOf(entry), nameOf(fighter));
    return fighter;
}

static inline void standbyInstance(ftEntry::Instance& instance) {
    instance.m_fighter->activate();
    instance.m_fighter->standby(1);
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

static inline void notifyAdd_(ftEntry* entry, u32 variation) {
    ftOutsideEventPresenter(entry->m_entryId, g_ftManager->m_eventManageModule.getManageId())
        .notifyOutsideEventAddDragoonParts(variation);
}

// BYTES: the request is read through references, so it is reloaded for every call (native reloads m_scalingKind after
// the test; switch, early return, local and direct member forms keep it in one register).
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

// The instance of the entry whose fighter task has the id.
static inline bool findInstanceFromTaskId(ftEntry* entry, int taskId, int* outInstanceIndex) {
    Fighter* fighter;
    int i;
    for (i = 0; i < entry->m_entryCount; i++) {
        fighter = entry->m_instances[i].m_fighter;
        if (fighter != NULL && (u32)taskId == fighter->m_taskId) {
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

// The range and the position are pointers to const: only then are their loads free of the stores to the camera subject
// (each copy loads one value ahead of the store before it, and the zero of the last movement loads behind the y store).
// HYPOTHESIS: cmSubject::setRange and setPos take pointers to const too (their symbols are shared, so they are cast here).
void ftEntry::setTemporaryCamera(float lr, const Rect2D* range, const Vec3f* pos, int frame) {
    if (m_temporaryCamera != NULL) {
        m_temporaryCamera->regist();
        m_temporaryCamera->m_stateB = 3;
        if (m_owner->getAdventureUnitKind() == 0) {
            m_temporaryCamera->m_advPri = 5;
        } else {
            m_temporaryCamera->m_advPri = 4;
        }
        m_temporaryCamera->m_playerNo = m_param.m_playerNo;
        m_temporaryCamera->setRange(const_cast<Rect2D*>(range));
        m_temporaryCamera->m_60 = *range;
        m_temporaryCamera->m_facing = lr;
        m_temporaryCamera->setPos(const_cast<Vec3f*>(pos));
        m_temporaryCamera->m_facePos = *pos;
        m_temporaryCamera->m_lastMove = Vec3f(0.0f, 0.0f, 0.0f);
        m_temporaryCamera->unk8Bit12 = 0;
        m_temporaryCamera->m_state = 0;
        m_temporaryCamera->updateDispStatus();
        m_temporaryCameraFrame = frame;
    }
}

void ftEntry::setIntarpolateTemporaryCamera(float lr, float rate, const Vec3f* pos, int frame) {
    if (m_temporaryCamera != NULL && lr != m_temporaryCamera->m_facing) {
        Rect2D range = m_temporaryCamera->m_range;
        m_temporaryCamera->m_range.m_left = -range.m_left;
        m_temporaryCamera->m_range.m_right = -range.m_right;
        Rect2D range2 = m_temporaryCamera->m_60;
        m_temporaryCamera->m_60.m_left = -range2.m_left;
        m_temporaryCamera->m_60.m_right = -range2.m_right;
        m_temporaryCamera->m_facing = lr;
        m_temporaryCamera->updateDispStatus();
    }
    m_interpolateCameraPos = *pos;
    m_interpolateCameraFrame = frame;
    m_interpolateCameraRate = rate;
    m_temporaryCameraFrame = -1;
}

void ftEntry::processTemporaryCamera() {
    if (m_interpolateCameraFrame >= 0) {
        m_interpolateCameraFrame--;
        if (m_temporaryCamera != NULL) {
            Vec3f prevPos = m_temporaryCamera->m_pos;
            Vec3f pos = prevPos + (m_interpolateCameraPos - prevPos) * m_interpolateCameraRate;
            setTemporaryCameraPos(&pos);
            m_temporaryCamera->m_lastMove = pos - prevPos;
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

void ftEntry::standbyAdvFollow() {
    for (int i = 0; i < m_entryCount; i++) {
        Fighter* fighter = m_instances[i].m_fighter;
        if (fighter != NULL) {
            fighter->standbyAdvFollow();
        }
    }
    m_input->setEnable(false);
}

int ftEntry::isExistFighter(int kind) {
    for (int i = 0; (u8)i < m_entryCount; i++) {
        Fighter* fighter = m_instances[(u8)i].m_fighter;
        if (fighter != NULL && (u32)kind == fighter->m_taskId) {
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
                if (scheduler->getProcessType() <= 1) {
                    startGame();
                    return;
                }
            }
            unkF = 5;
        }
    }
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

static inline void startAt_(ftEntry* e) {
    Vec3f pos = e->m_owner->getStartPos();
    float lr = e->m_owner->getStartLr();
    if (e->_0xe & 1) {
        Vec3f trainerPos = e->m_owner->getTrainerStartPos();
        e->m_instances[3].m_fighter->trainerStart(lr, &trainerPos, &pos, 0, false);
    } else {
        e->startFighter(&pos, lr, 0, false);
    }
}

static inline void restartAt_(ftEntry* e) {
    Vec3f pos = e->m_owner->getStartPos();
    float lr = e->m_owner->getStartLr();
    if (e->_0xe & 1) {
        e->m_instances[3].m_fighter->trainerRestart(lr, &pos.m_x, true, false);
    } else {
        e->startFighter(&pos, lr, 1, true);
    }
}

void ftEntry::startGame() {
    ftOwner* owner;
    switch (unkC) {
    case 1: {
        m_input->setEnable(false);
        owner = m_owner;
        owner->setDamage(owner->getStartDamage(), false);
        startAt_(this);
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
        restartAt_(this);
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

void Fighter::trainerStart(float, Vec3f*, Vec3f*, int, bool) { }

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

// The sub fighter (instance 1) starts at the owner's start position with the owner's damage.
void ftEntry::startSubFighter() {
    if (_0xe & 2) {
        Vec3f pos = m_owner->getStartPos();
        float lr = m_owner->getStartLr();
        Fighter* sub = m_instances[1].m_fighter;
        sub->start(&pos, lr, m_owner->getDamage(), 1, g_ftManager->m_mode == 1);
    }
}

void Fighter::change(void*, int) { }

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

void Fighter::trainerRestart(float, float*, bool, bool) { }

int ftEntry::getRank() {
    u8 playerNo = g_GameGlobal->m_modeMelee->m_playersInitData[m_param.m_playerNo].m_playerNo;
    return g_GameGlobal->m_resultInfo->m_playersResultInfo[playerNo].m_rank;
}

int ftEntry::getRankPoint() {
    u8 playerNo = g_GameGlobal->m_modeMelee->m_playersInitData[m_param.m_playerNo].m_playerNo;
    return g_GameGlobal->m_resultInfo->m_playersResultInfo[playerNo].m_rankCount;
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

// BYTES: native calls this constructor out of line; under -inline auto -ipa file preExit, leaveBattle and the three
// dragoon functions would inline it.
#pragma auto_inline off
ftOutsideEventPresenter::ftOutsideEventPresenter(int entryId, s16 manageId) :
    soEventPresenter<ftOutsideEventObserver>((int)manageId, (s16)0, soEventPresenterLocalStoreTag()), m_entryId(entryId) { }
#pragma auto_inline reset

bool ftEntry::isResult() {
    return unkC == 6;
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

// The trainer (instance 3) leaves with the rest of the match unless only one player is left.
void ftEntry::disappearTrainer() {
    if (_0xe & 1) {
        m_instances[3].m_fighter->disappear(g_ftManager->m_mode == 1);
    }
}

void Fighter::disappear(bool) { }

static inline void removeFinalResource(ftEntry* const& entry) {
    g_ftSlotManager->m_slots[entry->m_slotIndex].remove(0xFF, 0x1000, 0);
}

// Hands the Final Smash to the active fighter; the resources of the other entries' Final Smashes leave memory first.
bool ftEntry::setFinal(bool isDiscretion) {
    if (!(_0xe & 0x20)) {
        Fighter* fighter = getActiveFighter(this);
        if (fighter != NULL && fighter->isAcceptFinal() == true) {
            int count = g_ftEntryManager->getEntryCount();
            for (int i = 0; i < count; i++) {
                removeFinalResource(static_cast<soArray<ftEntry*>&>(g_ftEntryManager->m_entryArrayVector).at(i));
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

void ftEntry::exitFinal(int unk) {
    if ((u32)unk == 1) {
        g_ftSlotManager->m_slots[m_slotIndex].remove(0xFF, 0x1000, 0);
        _0x10 = 0;
    } else {
        _0x10 = 2;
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

// The active fighter leaves; process exchanges the resources and startGame brings the next instance in.
void ftEntry::startChange(int nextInstanceIndex, bool isTemporaryCamera, bool unk3) {
    m_nextInstanceIndex = nextInstanceIndex;
    s16 manageId = g_ftManager->m_eventManageModule.getManageId();
    ftOutsideEventPresenter presenter(manageId, m_entryId);
    presenter.notifyOutsideEventChangeStart(m_param.m_playerNo, m_activeInstanceIndex, m_instances[m_activeInstanceIndex].m_kind);
    getActiveFighter(this)->setupChangeSucceedWork(&m_changeSucceedWork);
    getActiveFighter(this)->deactivate();
    if (isTemporaryCamera == true) {
        setTemporaryCamera(m_changeSucceedWork.unkC, &m_changeSucceedWork.unkDC,
                           &m_changeSucceedWork.unkEC, -1);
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

// HYPOTHESIS: the change target (position, facing and pose).
void ftEntry::prepareChange(float lr, const Vec3f* pos, int changePose) {
    m_changeSucceedWork.m_pos.m_x = pos->m_x;
    m_changeSucceedWork.m_pos.m_y = pos->m_y;
    m_changeSucceedWork.m_pos.m_z = pos->m_z;
    m_changeSucceedWork.unkC = lr;
    unkC = 7;
    m_changePose = changePose;
    unk11_20 = true;
    if (unkF != 3) {
        unkF = 5;
    }
}

Fighter* ftEntry::getNearestFighter(Vec3f* target, int idx, float* out_min, float f) {
    float high;
    float base;
    float min;
    Fighter* ent;
    Fighter* result = 0;
    unsigned char count;

    min = 3.4028235e+38f;

    if (idx == 0)
        count = 1;
    else
        count = m_entryCount;

    high = -1.0f;
    int counter = 0;
    base = 0.0f;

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

void ftEntry::leaveBattle(bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        g_ftEntryManager->endSwap(false);
    }
    removeDragoonAll(true);
    unk11_02 = true;
}

bool ftEntry::addDragoon(u32 variation, bool partner) {
    if (partner == true && m_heartSwapEntryId != -1) {
        ftEntry* entry = getEntry(m_heartSwapEntryId);
        entry->m_owner->addDragoon(variation);
        notifyAdd_(entry, variation);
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

// Applied outside the passes 2..5.
void ftEntry::setScaling(int kind, int type) {
    if (unkF == 6) {
        int* request = &m_scalingKind;
        request[0] = kind;
        request[1] = type;
        gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
        if (scheduler != NULL) {
            int processType = scheduler->getProcessType();
            if (processType <= 1 || processType >= 6) {
                applyEntryScaling(this, request);
            }
        }
    }
}

void ftEntry::setSlow(bool setStatus, int strength, int duration, bool isTimer) {
    if (unkF == 6) {
        getActiveFighter(this)->setSlow(setStatus, strength, duration, isTimer);
        if (_0xe & 2) {
            m_instances[1].m_fighter->setSlow(setStatus, strength, duration, isTimer);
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

void ftEntry::setHeal(float heal) {
    if (unkF == 6) {
        getActiveFighter(this)->heal(-heal);
        if (_0xe & 2) {
            m_instances[1].m_fighter->heal(-heal);
        }
    }
}

// Starts or stops the controller and its log for every fighter.
void ftEntry::setController(bool isActive, bool isLogActive) {
    for (int i = 0; i < m_entryCount; i++) {
        Fighter* fighter = getFighter(i);
        if (fighter != NULL) {
            fighter->activateController(isActive);
            fighter->activateControllerLog(isLogActive);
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

// HYPOTHESIS: const (the map gives no signature). The native reads unkF before the register saves, as a const this
// does; ftChangeSucceedWork::isIncludeDummyFighter is not const (its body reloads m_dummyFighter), so the work is cast.
bool ftEntry::isIncludeFighter(float* rect, Vec3f* out, u32 includeSub) const {
    if (unkF != 6) {
        if (hasTrainer()) {
            Fighter* trainer = m_instances[3].m_fighter;
            if (trainer != NULL && trainer->isInclude(rect, out) == true) {
                return true;
            }
        }
        if (const_cast<ftChangeSucceedWork&>(m_changeSucceedWork).isIncludeDummyFighter(rect, out) == true) {
            return true;
        }
    } else {
        Fighter* fighter = m_instances[m_activeInstanceIndex].m_fighter;
        if (fighter != NULL && fighter->isInclude(rect, out) == true) {
            return true;
        }
        if ((_0xe & 2) && includeSub == 1) {
            Fighter* sub = m_instances[1].m_fighter;
            if (sub != NULL && sub->isInclude(rect, out) == true) {
                return true;
            }
        }
    }
    return false;
}

void ftEntry::setZoom(float unk1, int unk2, int unk3) {
    if (unkF == 6) {
        setZoom__7FighterFbsf(getActiveFighter(this), unk2, unk3, unk1);
    }
}

void ftEntry::setVisibilityTrainer(bool visible) {
    if (unkF == 6 && (_0xe & 1)) {
        m_instances[3].m_fighter->setVisibility(visible);
    }
}

void Fighter::setVisibility(int) { }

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

void ftEntry::notifyDead(int unk) {
    s32 manageId = m_eventManageModule.getManageId();
    ftEntryEventPresenter presenter(manageId, 2);
    presenter.notifyEventDeadPartner(m_activeInstanceIndex, unk);
}

void ftEntryEventObserver::notifyEventDeadPartner(int instanceIndex, int unk) { }

void ftEntry::notifyBeat() {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventBeat();
}

void ftEntryEventObserver::notifyEventBeat() { }

void ftEntry::notifyReplacePokeTrainer(int unk) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventPokeTrainerReplace(unk);
}

void ftEntryEventObserver::notifyEventPokeTrainerReplace(int index) { }

void ftEntry::notifyPikminFinalAttack(float unk1, int unk2) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventPikminFinalAttack(unk1, unk2);
}

void ftEntryEventObserver::notifyEventPikminFinalAttack(float, int) { }

void ftEntry::notifyKirbyResourceLoaded(int index) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventKirbyResourceLoaded(index);
}

void ftEntryEventObserver::notifyEventKirbyResourceLoaded(int) { }

void ftEntry::notifyKirbyResourceUnLoaded(int index) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventKirbyResourceUnLoaded(index);
}

void ftEntryEventObserver::notifyEventKirbyResourceUnLoaded(int) { }

void ftEntry::notifyExitFighter(int slotIndex, int unk) {
    ftEntryEventPresenter presenter(m_eventManageModule.getManageId(), 2);
    presenter.notifyEventExitFighter(slotIndex, unk);
}

void ftEntryEventObserver::notifyEventExitFighter(int, int) { }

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
        if (g_wnFinalArticleCount <= 0 && fn_27_120DCC(&slot) != true) {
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

void ftEntryEventObserver::notifyEventPartnerResourcePrepared() { }

ftEntryManager::ftEntryManager(int entryCapacity) : m_entries(NULL), m_entryCount(entryCapacity) {
    m_entryIdCounter = 1;
    m_isProcessHeartSwap = false;
    m_heartSwapTimer = -1;
    m_entries = new (static_cast<Heaps::HeapType>(2)) ftEntry[entryCapacity];
    m_entryArrayVector.clear();
    g_ftEntryManager = this;
    m_heartSwapEntryId1 = -1;
    m_heartSwapEntryId2 = -1;
}

ftEntry::~ftEntry() {
}

ftEntryManager::~ftEntryManager() {
    delete[] m_entries;
    m_entries = NULL;
    g_ftEntryManager = NULL;
}

bool ftEntryManager::isValid(int entryId) {
    if (entryId != -1 && (int)(u8)entryId < (int)m_entryCount && m_entries[(u8)entryId].m_entryId == entryId) {
        return true;
    }
    return false;
}

ftEntry* ftEntryManager::getEntity(u32 entryId) {
    return &m_entries[(u8)entryId];
}

// HYPOTHESIS: registers the first free entry (state 7) from the start slot (0 for unk 1, else 4) and returns its id
// (a wrapping counter in the high half, the index in the low half), or -1.
int ftEntryManager::pushEntity(int unk) {
    for (int i = (unk == 1) ? 0 : 4; i < (int)m_entryCount; i++) {
        if (m_entries[i].unkF == 7) {
            int counter = m_entryIdCounter;
            int id = (counter << 16) | i;
            counter++;
            m_entryIdCounter = counter;
            if (counter > 0xFFFF) {
                m_entryIdCounter = 0;
            }
            ftEntry* entry = &m_entries[i];
            m_entryArrayVector.push(entry);
            m_entries[i].m_entryId = id;
            return id;
        }
    }
    return -1;
}

int ftEntryManager::enumEntryId(int* entryIds) const {
    int count = 0;
    int size = m_entryArrayVector.size();
    for (int i = 0; i < size; i++) {
        *entryIds++ = static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
        count++;
    }
    return count;
}


int ftEntryManager::enumIncludeEntryId(float* rect, int* entryIds, Vec3f* outs, int includeSub) const {
    Vec3f* out;
    int count = 0;
    int size = m_entryArrayVector.size();
    out = outs;
    for (int i = 0; i < size; i++) {
        bool found;
        if (outs != NULL) {
            found = static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->isIncludeFighter(rect, out, includeSub);
        } else {
            found = static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->isIncludeFighter(rect, NULL, includeSub);
        }
        if (found == true) {
            *entryIds++ = static_cast<const soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
            out++;
            count++;
        }
    }
    return count;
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
    ftHeartSwapInfo* other;
    for (u32 i = 0; i < 2; i++) {
        other = &infos[i == 0];
        ftEntry* entry = getEntity(infos[i].m_entryId);
        entry->m_owner->setHitPointMax(other->m_hitPointMax);
        entry->m_owner->setDamage(other->m_damage, false);
        entry->m_input->setType(other->m_inputType);
        entry->m_input->setCpuType(other->m_cpuType);
        entry->m_input->setCpuRank(other->m_cpuRank);
        if (isStart == true) {
            getActiveFighter(entry)->setHeartSwap(other->m_entryId, -1, unk);
            entry->setTeam(other->m_team, other->m_playerNo, false);
            fn_27_124830(entry->m_input, other->m_contNo);
            entry->m_heartSwapEntryId = other->m_entryId;
        } else {
            entry->m_heartSwapEntryId = -1;
            getActiveFighter(entry)->setHeartSwap(-1, other->m_entryId, unk);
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

static inline int getHeartSwapEntryId1(const ftEntryManager* manager) {
    return manager->m_heartSwapEntryId1;
}

static inline int getHeartSwapEntryId2(const ftEntryManager* manager) {
    return manager->m_heartSwapEntryId2;
}

// Swaps the hearts of two random fighters within the radius (Manaphy).
void ftEntryManager::startSwap(Vec3f* pos, float radius, int frame) {
    int entryIds[9];
    int entryCount = 0;
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        if (static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->isHeartSwapEnable() == true && static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->isInRange(pos, radius) == true) {
            int entryId = static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_entryId;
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
            if ((entryIds[0] == getHeartSwapEntryId1(this) || entryIds[0] == getHeartSwapEntryId2(this)) &&
                (entryIds[1] == getHeartSwapEntryId1(this) || entryIds[1] == getHeartSwapEntryId2(this))) {
                m_heartSwapTimer = frame;
                return;
            }
            endSwap(false);
        }
        setSwap(true, entryIds[0], entryIds[1], true, frame);
    }
}

void ftEntryManager::endSwap(bool unk) {
    if (m_isProcessHeartSwap == true) {
        setSwap(false, m_heartSwapEntryId1, m_heartSwapEntryId2, unk, -1);
    }
}

void ftEntryManager::process() {
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->process();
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
        // BYTES: the reference gives the count the register of the original (plain, const, getter, loop-condition and
        // helper forms are one to six registers off).
        int const& count = m_entryArrayVector.size();
        for (int i = 0; i < count; i++) {
            if (static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->m_heartSwapEntryId != -1 && !static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i)->isHeartSwapEnable()) {
                m_heartSwapTimer = 60;
                return;
            }
        }
        endSwap(true);
    }
    int count = m_entryArrayVector.size();
    for (int i = 0; i < count; i++) {
        applyRequestedScaling(static_cast<soArray<ftEntry*>&>(m_entryArrayVector).at(i));
    }
}

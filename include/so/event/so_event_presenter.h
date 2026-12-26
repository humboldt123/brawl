#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <so/event/so_event_system.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
class StageObject;

template <typename T>
class soEventObserver {
#ifdef SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
    // BYTES: defined below the class (opt-in): the event unit wrapper's RTTI (the dynamic_cast) is made in the
    // pending-template sweep, which puts it at the end of .data (stage RELs).
    s16 addObserverPrivate(s32 manageId, T* obsvr, s8 p3);
#else
    s16 addObserverPrivate(s32 manageId, T* obsvr, s8 p3) {
        soEventManager* evtMgr = soEventSystem::getInstance()->
                                                getManager(manageId);
        if (!evtMgr->getObserverCapacity(obsvr->m_unitID))
            return -1;
        soEventUnitWrapper<T>* evt = dynamic_cast<soEventUnitWrapper<T>*>(
                                     evtMgr->getEventUnit(obsvr->m_unitID));
        if (!evt)
            return -1;
        s16 res = evt->addObserverSub(obsvr, p3);
        return res;
    }
#endif

public:
#ifdef SO_EFFECT_OBSERVER_ADD_EXTERN
    // BYTES: soEffectModuleImpl emits the shield-observer base addObserver out of line.
    virtual void addObserver(s16 param1, s8 param2);
#else
    virtual void addObserver(s16 param1, s8 param2) { }
#endif
    s16 m_manageID;
    s16 m_unitID;
    s16 m_sendID;

#ifdef SO_EVENT_OBSERVER_ID_OUT_OF_LINE
    // MATCH-ONLY: retain an original external specialization's symbol owner.
    s32 getObserverId() const;
#else
    s32 getObserverId() const { return m_sendID; }
#endif
    s32 getUnitId() const { return m_unitID; }
    s32 getManageId() const { return m_manageID; }

#if defined(EM_ENEMY_BUILDER) || defined(SO_EVENT_OBSERVER_CTOR_EXTERN)
    // BYTES: the Enemy unit calls the sora_melee copies of the constructor and of initialize (as does the enemy AI
    // unit, which opts in with SO_EVENT_OBSERVER_CTOR_EXTERN).
    soEventObserver(s16 unitID);
#else
    soEventObserver(s16 unitID) {
        m_manageID = -1;
        m_unitID = unitID;
        m_sendID = -1;
    }
#endif

    void removeObserver(s16 manageId) {
        const soInstanceManager<soEventManager *> &instMgr =
            soEventSystem::getInstance()->getInstanceManager();
        if (instMgr.isContain(manageId) == true) {
            soEventSystem::getInstance()->getManager(m_manageID)
                ->eraseObserver(m_unitID, m_sendID);
        }
        m_sendID = -1;
        m_manageID = -1;
    }

#if (defined(FT_MODULE_BUILDER) && !defined(WN_MARIO_FIREBALL_UNIT) && !defined(SO_EVENT_OBSERVER_DTOR_INLINE)) || defined(SO_EVENT_OBSERVER_DTOR_EXTERN)
    // BYTES: the fighter RELs (and the enemy turn module unit, SO_EVENT_OBSERVER_DTOR_EXTERN) call the sora_melee
    // instance; an inline body would also emit weak copies of the template's vtable and addObserver.
    ~soEventObserver();
#else
    ~soEventObserver() {
        removeObserver(m_manageID);
    }
#endif

    // doldecomp/brawl #152: the team module registers itself by reference.
    void addObserverSub(s32 manageId, T& obsvr, s8 p3) { addObserverSub(manageId, &obsvr, p3); }
#ifdef SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
    // BYTES: an observer whose wrapper RTTI comes after the array instances (opt-in): the stage registration reaches the
    // private member through a forwarder defined below the class, so the private one is only needed in the
    // pending-template sweep (MWCC visits soEventObserver again at its end).
    s16 addObserverPrivateLate(s32 manageId, T* obsvr, s8 p3);
    void addObserverSubLate(s32 manageId, T* obsvr, s8 p3) {
        s32 removeID;
        bool check3, check4, check1, check2;
        check4 = false;
        check3 = false;
        check2 = false;
        check1 = false;
        s32 checkID = m_manageID;

        if (m_manageID >= 0 && m_unitID >= 0)
            check1 = true;
        if (check1 && m_sendID > -1)
            check2 = true;
        if (check2 && soEventSystem::getInstance()->getInstanceManager().isContain(checkID) == true)
            check3 = true;
        if (check3 && soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 1)
            check4 = true;
        if (check4 == true) {
            removeID = m_manageID;
            removeObserver(removeID);
        }
        if (manageId <= -1 || m_unitID <= -1 || soEventSystem::getInstance()->getInstanceManager().isContain(manageId) == false)
            return;
        soEventManager* eventManager = soEventSystem::getInstance()->getManager(manageId);
        if (eventManager->isNullUnit(m_unitID) != true) {
            m_sendID = addObserverPrivateLate(manageId, obsvr, p3);
            if (m_sendID > -1 && m_sendID > -1)
                m_manageID = manageId;
        }
    }
#endif

#if defined(FT_MODULE_BUILDER) || defined(SO_EVENT_OBSERVER_ADD_SUB_EXTERN)
    void addObserverSub(s32 manageId, T* obsvr, s8 p3); // BYTES: a call into sora_melee in the fighter RELs
#else
    void addObserverSub(s32 manageId, T* obsvr, s8 p3) {
#if defined(GR_YAKUMONO_UNIT)
        bool check4 = false;
        bool check3 = false;
        bool check2 = false;
        bool check1 = false;
#elif defined(YK_STAGE_FULL) || defined(SO_EVENT_OBSERVER_INLINE) || defined(SO_EVENT_OBSERVER_CHECK_ORDER) // MATCH-ONLY: preserve the stage registration local order
        s32 removeID;
        bool check3, check4, check1, check2;
        check4 = false;
        check3 = false;
        check2 = false;
        check1 = false;
#else
        bool check3 = false;
        bool check4 = false;
        bool check1 = false;
        bool check2 = false;
#endif
#if !defined(YK_STAGE_FULL) && !defined(SO_EVENT_OBSERVER_INLINE) && !defined(SO_EVENT_OBSERVER_CHECK_ORDER)
        s32 removeID;
#endif
        s32 checkID = m_manageID;

        if (m_manageID >= 0 && m_unitID >= 0)
            check1 = true;
        if (check1 && m_sendID > -1)
            check2 = true;
        if (check2 && soEventSystem::getInstance()->getInstanceManager().
                                                    isContain(checkID) == true)
            check3 = true;
        if (check3 && soEventSystem::getInstance()->getManager(m_manageID)->
                                                    getObserverCapacity(m_unitID) == 1)
            check4 = true;
        if (check4 == true) {
            removeID = m_manageID;
            removeObserver(removeID);
        }
        if (manageId <= -1 || m_unitID <= -1 ||
                              soEventSystem::getInstance()->getInstanceManager().
                                                            isContain(manageId) == false)
            return;
        soEventManager* eventManager = soEventSystem::getInstance()->
                                                      getManager(manageId);
        if (eventManager->isNullUnit(m_unitID) != true) {
            m_sendID = addObserverPrivate(manageId, obsvr, p3);
            if (m_sendID > -1 && m_sendID > -1)
                m_manageID = manageId;
        }
    }
#endif

#ifdef SO_EVENT_OBSERVER_MANAGE_S16
    // MATCH-ONLY: the generic article (Weapon) registers with the manage ID kept as the s16 the event module returned, which the
    // original re-extends at every use; the s32 overload above extends it once.
    void addObserverSubS16(s16 manageId, T* obsvr, s8 p3) {
        s32 removeID;
        soEventManager* eventManager;
        bool check3, check4, check1, check2;
        check4 = false;
        check3 = false;
        check2 = false;
        check1 = false;
        s32 checkID = m_manageID;

        if (m_manageID >= 0 && m_unitID >= 0)
            check1 = true;
        if (check1 && m_sendID > -1)
            check2 = true;
        if (check2 && soEventSystem::getInstance()->getInstanceManager().
                                                    isContain(checkID) == true)
            check3 = true;
        if (check3 && soEventSystem::getInstance()->getManager(m_manageID)->
                                                    getObserverCapacity(m_unitID) == 1)
            check4 = true;
        if (check4 == true) {
            removeID = m_manageID;
            removeObserver(removeID);
        }
        if (manageId <= -1 || m_unitID <= -1 ||
                              soEventSystem::getInstance()->getInstanceManager().
                                                            isContain(manageId) == false)
            return;
        eventManager = soEventSystem::getInstance()->
                                                      getManager(manageId);
        if (eventManager->isNullUnit(m_unitID) != true) {
            m_sendID = addObserverPrivate(manageId, obsvr, p3);
            if (m_sendID > -1 && m_sendID > -1)
                m_manageID = manageId;
        }
    }
    // The CPU AI manager and the match event observer register themselves by reference (no null test when the observer base
    // is taken).
    // MATCH-ONLY: the nested checks without named locals keep the same registers at every inline level.
    void addObserverSubS16(s16 manageId, T& obsvr, s8 p3) {
        if (((((((((getManageId() >= 0 && m_unitID >= 0) ? true : false) &&
                  m_sendID > -1) ? true : false) &&
                soEventSystem::getInstance()->getInstanceManager().isContain(getManageId()) == true) ? true : false) &&
              soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 1) ? true : false) == true) {
            s32 removeID = getManageId();
            removeObserver(removeID);
        }
        if (manageId <= -1 || m_unitID <= -1 ||
                              soEventSystem::getInstance()->getInstanceManager().
                                                            isContain(manageId) == false)
            return;
        soEventManager* eventManager = soEventSystem::getInstance()->
                                                      getManager(manageId);
        if (eventManager->isNullUnit(m_unitID) != true) {
            m_sendID = addObserverPrivate(manageId, &obsvr, p3);
            if (m_sendID > -1 && getObserverId() > -1)
                m_manageID = manageId;
        }
    }
#endif

#if defined(EM_ENEMY_BUILDER) || defined(SO_EVENT_OBSERVER_CTOR_EXTERN)
    void initialize(s16 param1, s8 param2);
#else
    void initialize(s16 param1, s8 param2) {
        addObserver(param1, param2);
    }
#endif

    void setupObserver(s16 manageId) {
        bool bVar5 = false;
        bool bVar4 = false;
        bool bVar3 = false;
        bool bVar2 = false;
        if (-1 < m_manageID && -1 < m_unitID) {
            bVar2 = true;
        }
        if (bVar2 && -1 < m_sendID) {
            bVar3 = true;
        }
        if (bVar3) {
            if (soEventSystem::getInstance()->m_instanceManager.isContain(this->m_manageID)) {
                bVar4 = true;
            }
        }
        if (bVar4) {
            if (soEventSystem::getInstance()->getManager(this->m_manageID)->isExist(m_unitID)) {
                bVar5 = true;
            }
        }
        if (bVar5) {
            if (soEventSystem::getInstance()->m_instanceManager.isContain(this->m_manageID)) {
                soEventSystem::getInstance()->getManager(this->m_manageID)->eraseObserver(m_unitID, m_sendID);
            }
            m_sendID = -1;
            m_manageID = -1;
        }
        if (-1 < manageId && -1 < m_unitID) {
            if (soEventSystem::getInstance()->m_instanceManager.isContain(manageId)) {
                soEventManager* eventManager = soEventSystem::getInstance()->getManager(manageId);
                if (!eventManager->isNullUnit(m_unitID)) {
                    int sendId;
                    if (eventManager->isExist(m_unitID)) {
                        soEventUnitWrapper<T>* eventUnit = dynamic_cast<soEventUnitWrapper<T>*>(eventManager->getEventUnit(m_unitID));
                        if (eventUnit == NULL) {
                            sendId = -1;
                        }
                        else {
                            sendId = eventUnit->addObserverSub(static_cast<T*>(this), -1);
                        }
                    }
                    else {
                        sendId = -1;
                    }
                    this->m_sendID = sendId;
                    if (-1 < sendId) {
                        this->m_manageID = manageId;
                    }
                }
            }
        }
    }

#ifdef SO_EVENT_OBSERVER_CHANGE_MANAGE_ID
    // HYPOTHESIS: re-registers the observer with a new event manager (ftCancelModuleImpl::postInitialize); like setupObserver
    // but tests the cached manage ID with >= 0 and checks the manager before erasing.
    void changeManageId(s16 manageId) {
        s32 checkID = m_manageID;
        bool check4 = false;
        bool check3 = false;
        bool check1 = false;
        bool check2 = false;
        if (checkID >= 0 && m_unitID >= 0) {
            check1 = true;
        }
        if (check1 && m_sendID > -1) {
            check2 = true;
        }
        if (check2 && soEventSystem::getInstance()->m_instanceManager.isContain(checkID) == true) {
            check3 = true;
        }
        if (check3 && soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 1) {
            check4 = true;
        }
        if (check4 == true) {
            s32 removeID = m_manageID;
            if (soEventSystem::getInstance()->m_instanceManager.isContain(removeID) == true) {
                soEventSystem::getInstance()->getManager(m_manageID)->eraseObserver(m_unitID, m_sendID);
            }
            m_sendID = -1;
            m_manageID = -1;
        }
        if (manageId > -1 && m_unitID > -1) {
            if (soEventSystem::getInstance()->m_instanceManager.isContain(manageId)) {
                if (soEventSystem::getInstance()->getManager(manageId)->isNullUnit(m_unitID) != true) {
                    soEventManager* eventManager = soEventSystem::getInstance()->getManager(manageId);
                    int sendId;
                    if (eventManager->getObserverCapacity(m_unitID) == 0) {
                        sendId = -1;
                    } else {
                        soEventUnitWrapper<T>* eventUnit = dynamic_cast<soEventUnitWrapper<T>*>(eventManager->getEventUnit(m_unitID));
                        if (eventUnit == NULL) {
                            sendId = -1;
                        } else {
                            sendId = eventUnit->addObserverSub(static_cast<T*>(this), -1);
                        }
                    }
                    m_sendID = sendId;
                    if (m_sendID > -1 && m_sendID > -1) {
                        m_manageID = manageId;
                    }
                }
            }
        }
    }
#endif
};
static_assert(sizeof(soEventObserver<int>) == 0xC, "Class is wrong size!");
#ifdef SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
template <typename T>
s16 soEventObserver<T>::addObserverPrivateLate(s32 manageId, T* obsvr, s8 p3) {
    return addObserverPrivate(manageId, obsvr, p3);
}
template <typename T>
s16 soEventObserver<T>::addObserverPrivate(s32 manageId, T* obsvr, s8 p3) {
    soEventManager* evtMgr = soEventSystem::getInstance()->getManager(manageId);
    if (!evtMgr->getObserverCapacity(obsvr->m_unitID))
        return -1;
    soEventUnitWrapper<T>* evt = dynamic_cast<soEventUnitWrapper<T>*>(evtMgr->getEventUnit(obsvr->m_unitID));
    if (!evt)
        return -1;
    s16 res = evt->addObserverSub(obsvr, p3);
    return res;
}
#endif

enum soEventPresenterLocalStoreTag { soEventPresenterLocalStore };

template <class T>
class soEventPresenter {
    static soInstanceManagerFullPropertyNull<T*> g_nullObserverList;

    bool getObserverListHelper2() {
        soEventManager* mgr;
        s16 uid = m_unitID;
        mgr = soEventSystem::getInstance()->getManager(m_manageID);

        if (mgr->getObserverCapacity(uid) == 0)
            return false;
#ifdef FT_OWNER_EVENT_SLOTS
        // HYPOTHESIS: a failed cast leaves the list untouched (it was stored as null) and falls through.
        soEventUnitWrapper<T>* evtUnitWrapper =
            dynamic_cast<soEventUnitWrapper<T>*>(mgr->getEventUnit(uid));
        if (evtUnitWrapper)
            m_obsrvrList = evtUnitWrapper->getObserverListSub();
        return m_obsrvrList;
#else
        soEventUnitWrapper<T>* evtUnitWrapper =
            dynamic_cast<soEventUnitWrapper<T>* >(mgr->getEventUnit(uid));
#ifdef SO_EVENT_PRESENTER_STORE_NULL_LIST
        // MATCH-ONLY: the Pokemon Trainer stores the (possibly empty) list result instead of returning early.
        soInstanceManagerFullProperty<T*>* list;
        if (!evtUnitWrapper) {
            list = 0;
        } else {
            list = evtUnitWrapper->getObserverListSub();
        }
        m_obsrvrList = list;
        return m_obsrvrList;
#else
        if (!evtUnitWrapper)
            return false;
        m_obsrvrList = evtUnitWrapper->getObserverListSub();
        return m_obsrvrList;
#endif
#endif
    }

    // HYPOTHESIS: the lookup that getObserverList inlines; a failed lookup also clears the cached list.
    soInstanceManagerFullProperty<T*>* findObserverList() {
#ifdef SO_STATUS_MODULE_IMPL_DEFINE_CTOR
        // BYTES: soStatusModuleImpl's changeStatus expands the lookup one level deeper than the other presenters.
        soInstanceManagerFullProperty<T*>* result;
        lookupObserverListSub(result);
        return result;
#else
// SO_EVENT_PRESENTER_MGR_FIRST (opt-in, the dispose instance manager): the manager is declared before the unit ID.
#if defined(FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID) || defined(SO_ARTICLE_LOG_UNIT) || defined(SO_EVENT_PRESENTER_MGR_FIRST)
        soEventManager* mgr;
#ifdef SO_EVENT_PRESENTER_MGR_FIRST
        s16 uid = getPresenterUnitId();
#else
        s16 uid = m_unitID;
#endif
        mgr = soEventSystem::getInstance()->getManager(m_manageID);
#else
#ifdef FT_OUTSIDE_EVENT_PRESENTER_UNIT
        // BYTES (opt-in): where one notify function is inlined into another, the unit ID is read through the accessor.
        s16 uid = getPresenterUnitId();
#else
        s16 uid = m_unitID;
#endif
#ifdef SO_EVENT_PRESENTER_CHECK_MANAGE_ID_ONLY
        const s16 mId = m_manageID;
        soEventManager* mgr = soEventSystem::getInstance()->getManager(mId);
#else
        soEventManager* mgr = soEventSystem::getInstance()->getManager(m_manageID);
#endif
#endif

        if (mgr->getObserverCapacity(uid) == 0)
            return nullptr;
#ifdef FT_OWNER_EVENT_SLOTS
        soEventUnitWrapper<T>* evtUnitWrapper =
            dynamic_cast<soEventUnitWrapper<T>*>(mgr->getEventUnit(uid));
        return (!evtUnitWrapper) ? NULL : evtUnitWrapper->getObserverListSub();
#else
        soEventUnitWrapper<T>* evtUnitWrapper =
            dynamic_cast<soEventUnitWrapper<T>* >(mgr->getEventUnit(uid));
        return (!evtUnitWrapper) ? NULL : evtUnitWrapper->getObserverListSub();
#endif
#endif
    }

#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
    bool updateObserverList(bool snapshotManageId) {
#elif defined(SO_COLLISION_HIT_PRESENTER_LOOKUP)
    bool updateObserverList(bool useAccessor) {
#else
    bool updateObserverList() {
#endif
#ifdef FT_ENTRY_UNIT
        // MATCH-ONLY (opt-in, ftEntry's notify functions): the contain test and the manager lookup share one fresh
        // read of the manage ID.
        s16 mId;
        if (m_manageID <= -1 || (mId = getPresenterManageId(), !soEventSystem::getInstance()->getInstanceManager().isContain(mId)))
            return false;
        if (soEventSystem::getInstance()->getManager(mId)->getObserverCapacity(m_unitID) == 0) {
            m_obsrvrList = nullptr;
            return false;
        }
        soInstanceManagerFullProperty<T*>* result;
        lookupObserverListSub(result);
        m_obsrvrList = result;
        return m_obsrvrList;
#elif defined(FT_OWNER_EVENT_SLOTS)
        // HYPOTHESIS: one read of the manage ID serves the checks; the lookup reads it again.
        const s16 manageId = m_manageID;
        if (manageId <= -1 || !soEventSystem::getInstance()->getInstanceManager().isContain(manageId))
            return false;
        if (soEventSystem::getInstance()->getManager(manageId)->getObserverCapacity(m_unitID) == 0) {
            m_obsrvrList = nullptr;
            return false;
        }
        soInstanceManagerFullProperty<T*>* result;
        lookupObserverListSub(result);
        m_obsrvrList = result;
        return m_obsrvrList;
#else
// SO_EVENT_PRESENTER_CHECK_MANAGE_ID_ONLY: the checkManageId form of this test alone, for a unit that must keep the s32
// notifyEventAnimCmd of soAnimCmdEventObserver (soModelModuleImpl).
#if defined(SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID) || defined(SO_EVENT_PRESENTER_CHECK_MANAGE_ID_ONLY)
#ifdef SO_COLLISION_HIT_PRESENTER_LOOKUP
        if (m_manageID <= -1 || !checkManageId(useAccessor))
#else
        if (m_manageID <= -1 || !checkManageId())
#endif
            return false;
#else
        const s16 manageId = m_manageID;
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        if (manageId <= -1 || !(snapshotManageId ? checkManageId() : soEventSystem::getInstance()->getInstanceManager().isContain(m_manageID)))
#elif defined(FT_PRESENTER_RELOAD_MANAGE_ID)
        // The contain test reloads the member. The earlier compare still uses manageId.
        if (manageId <= -1 || !soEventSystem::getInstance()->getInstanceManager().isContain(m_manageID))
#else
        if (manageId <= -1 || !soEventSystem::getInstance()->getInstanceManager().isContain(manageId))
#endif
            return false;
#endif
#ifdef SO_EVENT_PRESENTER_CHECK_MANAGE_ID_ONLY
        const s16 unitId = m_unitID;
        const s16 mId = m_manageID;
        if (soEventSystem::getInstance()->getManager(mId)->getObserverCapacity(unitId) == 0) {
#else
        if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
#endif
            m_obsrvrList = nullptr;
            return false;
        }
        m_obsrvrList = findObserverList();
        return m_obsrvrList;
#endif
    }

#if defined(SO_COLLISION_HIT_PRESENTER_LOOKUP) || defined(FT_ENTRY_UNIT)
    s16 getPresenterManageId() const { return m_manageID; }
#endif
#ifdef SO_COLLISION_HIT_PRESENTER_LOOKUP
    bool checkManageId(bool useAccessor = false) const {
        const s16 mId = useAccessor ? getPresenterManageId() : m_manageID;
#else
    bool checkManageId() const {
        const s16 mId = m_manageID;
#endif
        return soEventSystem::getInstance()->getInstanceManager().isContain(mId);
    }

    soInstanceManagerFullProperty<T*>* setupHelper(s16 unitId) {
        soEventManager* mgr = soEventSystem::getInstance()->getManager(m_manageID);
        if (!mgr->getObserverCapacity(unitId))
            return nullptr;
        soEventUnitWrapper<T>* evtUnitWrapper =
            dynamic_cast<soEventUnitWrapper<T>* >(mgr->getEventUnit(unitId));
        return (!evtUnitWrapper) ? NULL : evtUnitWrapper->getObserverListSub();
    }

    void setupPresenter(s16 manageId) {
        if (manageId > -1) {
            if (soEventSystem::getInstance()->getInstanceManager().isContain(-1)) {
                soEventManager* mgr = soEventSystem::getInstance()->getManager(m_manageID);
                if (!mgr->getObserverCapacity(m_unitID))
                    m_obsrvrList = nullptr;
                else
                    m_obsrvrList = setupHelper(m_unitID);
            }
        }
    }

    bool getObserverListHelper() {
        if (m_manageID <= -1 || !checkManageId())
            return false;
        if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
            m_obsrvrList = nullptr;
            return false;
        }
        return getObserverListHelper2();
    }

    // HYPOTHESIS: lookup through a captured list. A failed cast preserves the
    // captured cache; zero capacity clears it before the caller stores it.
    bool getObserverListHelper2Local(soInstanceManagerFullProperty<T*>*& result) {
        s16 uid = m_unitID;
        soEventManager* mgr = soEventSystem::getInstance()->getManager(m_manageID);
        if (mgr->getObserverCapacity(uid) == 0) { result = nullptr; return false; }
        soEventUnitWrapper<T>* wrapper = dynamic_cast<soEventUnitWrapper<T>*>(mgr->getEventUnit(uid));
        // MATCH-ONLY: explicit boolean arms retain the original cast-failure
        // branch when the constructor ignores the helper's return value.
        if (!wrapper) return result == nullptr ? false : true;
        result = wrapper->getObserverListSub();
        return result != nullptr;
    }

    s16 getPresenterUnitId() const { return m_unitID; }

    // Fetches the list of the presenter's unit: null when the unit has no observers or is not a unit of this observer type.
    void lookupObserverListSub(soInstanceManagerFullProperty<T*>*& result) {
        s16 uid = getPresenterUnitId();
        soEventManager* mgr = soEventSystem::getInstance()->getManager(m_manageID);
        if (mgr->getObserverCapacity(uid) == 0) {
            result = NULL;
            return;
        }
        soEventUnitWrapper<T>* wrapper = dynamic_cast<soEventUnitWrapper<T>*>(mgr->getEventUnit(uid));
        result = (!wrapper) ? NULL : wrapper->getObserverListSub();
    }

    // The constructor's lookup: caches the list of a registered manager.
    bool lookupObserverList() {
#ifdef SO_EVENT_PRESENTER_LOOKUP_ONE_MANAGE_ID
        // MATCH-ONLY (opt-in, Kirby's hammer): both tests share one read of the manage ID.
        const s16 manageId = m_manageID;
        if (manageId <= -1 || !soEventSystem::getInstance()->getInstanceManager().isContain(manageId))
            return false;
#else
        if (m_manageID <= -1 || !checkManageId())
            return false;
#endif
        if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
            m_obsrvrList = nullptr;
            return false;
        }
        soInstanceManagerFullProperty<T*>* result;
        lookupObserverListSub(result);
        m_obsrvrList = result;
        return result;
    }

    bool getObserverListHelperLocal(soInstanceManagerFullProperty<T*>* list = nullptr) {
        if (m_manageID <= -1 || !checkManageId())
            return false;
        if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
            m_obsrvrList = nullptr;
            return false;
        }
        soInstanceManagerFullProperty<T*>* result = list;
        bool success = getObserverListHelper2Local(result);
        m_obsrvrList = result;
        return success;
    }

public:
    // NOTE: shadows the BrawlHeaders copy; constructors added by agent/damage
    soEventPresenter() { }
    soEventPresenter(s16 manageId, s16 unitId) : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
        if (manageId > 0) {
            getObserverListHelper();
        }
    }
    // Spring's original constructor tests the untruncated manage ID before
    // looking up the list; it uses the established local-result lookup.
    soEventPresenter(int manageId, short unitId) : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
#ifdef SO_EVENT_PRESENTER_LOOKUP_FROM_MEMBER
        if (manageId > 0) getObserverListHelperLocal(m_obsrvrList);
#else
        if (manageId > 0) getObserverListHelperLocal();
#endif
    }
    // HYPOTHESIS: constructor with the list lookup storing through a local (soAnimCmdInterpreter)
    soEventPresenter(s16 manageId, s16 unitId, bool useLocalLookup) : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
        if (manageId > 0) {
            getObserverListHelperLocal();
        }
    }
    // Constructor of the animation command interpreter's presenter (also the collision hit and model modules'): the
    // manage ID is tested through the member and the lookup fills a local that is stored once. Checked against the
    // original's standalone soAnimCmdInterpreter constructor (it_item.cpp, -O4) and the fighters' copies (-O2): exact.
    // MATCH-ONLY: the tag type selects this variant; the original has one constructor per presenter user.
    soEventPresenter(s16 manageId, s16 unitId, soEventPresenterLocalStoreTag) : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
#if defined(SO_PRESENTER_CTOR_CHECKED_LOOKUP)
        // MATCH-ONLY (opt-in): the log event presenter's global (so_log_event_C5EB0) spells the lookup out with the
        // result local declared first and the manager fetched after the unit ID; checked against its static initializer.
        if (m_manageID > 0) {
            soInstanceManagerFullProperty<T*>* result;
            if (m_manageID > -1 && checkManageId()) {
                if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
                    m_obsrvrList = nullptr;
                } else {
                    soEventManager* mgr;
                    s16 uid = m_unitID;
                    mgr = soEventSystem::getInstance()->getManager(m_manageID);
                    if (mgr->getObserverCapacity(uid) == 0) {
                        result = NULL;
                    } else {
                        soEventUnitWrapper<T>* wrapper = dynamic_cast<soEventUnitWrapper<T>*>(mgr->getEventUnit(uid));
                        result = (!wrapper) ? NULL : wrapper->getObserverListSub();
                    }
                    m_obsrvrList = result;
                }
            }
        }
#elif defined(SO_PRESENTER_CTOR_PARAM_ID)
        // MATCH-ONLY (opt-in): soDisposeInstanceManager::create keeps the constructor argument in a register for the
        // contain test instead of reloading the member.
        if (m_manageID > 0) {
            const s32 id = m_manageID;
            if (id > -1 && soEventSystem::getInstance()->getInstanceManager().isContain(id)) {
                if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
                    m_obsrvrList = nullptr;
                } else {
                    soInstanceManagerFullProperty<T*>* result;
                    lookupObserverListSub(result);
                    m_obsrvrList = result;
                }
            }
        }
#elif defined(FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID)
        // The Pokemon Trainer unit keeps the older spelling of the lookup: instantiating lookupObserverList there stops
        // MWCC on an internal compiler error (CTemplateTools.c line 256).
        if (m_manageID > 0) lookupObserverList();
#else
        if (m_manageID > 0) lookupObserverList();
#endif
    }
    // doldecomp/brawl #152: presenter constructed from a manage id alone (team module).
    soEventPresenter(s16 manageId) : m_manageID(manageId), m_unitID(0), m_obsrvrList(nullptr) {
        if (manageId > 0)
            setupPresenter(manageId);
    }
    virtual ~soEventPresenter() { }
    // HYPOTHESIS: the empty list every presenter falls back to; lets the item manage module's lookup copies name it.
    static soInstanceManagerFullProperty<T*>* getNullObserverList() { return &g_nullObserverList; }

    s16 m_manageID;
    s16 m_unitID;
    soInstanceManagerFullProperty<T*>* m_obsrvrList;

#ifdef IT_SET_MANAGE_ID_OOL
    void setManageId(s16 id);
#else
    void setManageId(s16 id) {
        if (m_manageID != id) {
            m_manageID = id;
            if (m_manageID > -1)
                m_obsrvrList = nullptr;
        }
    }
#endif

#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
    soInstanceManagerFullProperty<T*>* getObserverList(bool snapshotManageId = false) {
#elif defined(SO_COLLISION_HIT_PRESENTER_LOOKUP)
    // MATCH-ONLY: preserve the accessor boundary used by hit-status notifications.
    soInstanceManagerFullProperty<T*>* getObserverList(bool useAccessor = false) {
#else
    soInstanceManagerFullProperty<T*>* getObserverList() {
#endif
        if (m_manageID <= -1)
            return &g_nullObserverList;
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        if (!(m_obsrvrList || updateObserverList(snapshotManageId)))
#elif defined(SO_COLLISION_HIT_PRESENTER_LOOKUP)
        if (!(m_obsrvrList || updateObserverList(useAccessor)))
#else
        if (!(m_obsrvrList || updateObserverList()))
#endif
            return &g_nullObserverList;
#ifdef SO_EVENT_PRESENTER_CHECK_MANAGE_ID_ONLY
        // BYTES: soModelModuleImpl::constructInstance reads both IDs before it asks for the event system.
        const s16 unitId = m_unitID;
        const s16 mId = m_manageID;
        if (soEventSystem::getInstance()->getManager(mId)->getObserverCapacity(unitId) == 0) {
#else
        if (soEventSystem::getInstance()->
                           getManager(m_manageID)->
                           getObserverCapacity(m_unitID) == 0) {
#endif
            m_obsrvrList = nullptr;
            return &g_nullObserverList;
        }
        return m_obsrvrList;
    }
};

class soEventObserverRegistrationDesc : public soNullable {
public:
    soEventObserverRegistrationDesc(bool isNull) : soNullable(isNull) { }
    virtual ~soEventObserverRegistrationDesc();
    virtual bool checkCollisionHit();
    virtual bool checkCollisionAttack();
    virtual bool checkCollisionCatch();
    virtual bool checkGimmick();
    virtual bool checkStatus();
    virtual bool checkAnimCmd();
    virtual bool checkDamage();
    virtual bool checkLink();
    virtual bool checkSituation();
    virtual bool checkModel();
    virtual bool checkMotion();
    virtual bool checkArticle();
    virtual bool checkItemManage();
    virtual bool checkCapture();
    virtual bool checkCollisionShield();
    virtual bool checkCollisionReflector();
    virtual bool checkCollisionAbsorber();
    virtual bool checkCollisionSearch();
    virtual bool checkTurn();
};

class soEventObserverRegistrationDescNull : public soEventObserverRegistrationDesc {
public:
    soEventObserverRegistrationDescNull() : soEventObserverRegistrationDesc(true) { }
    virtual ~soEventObserverRegistrationDescNull() { }
    virtual bool checkCollisionHit() { return true; }
    virtual bool checkCollisionAttack() { return true; }
    virtual bool checkCollisionCatch() { return true; }
    virtual bool checkGimmick() { return true; }
    virtual bool checkStatus() { return true; }
    virtual bool checkAnimCmd(){ return true; }
    virtual bool checkDamage(){ return true; }
    virtual bool checkLink() { return true; }
    virtual bool checkSituation() { return true; }
    virtual bool checkModel() { return true; }
    virtual bool checkMotion() { return true; }
    virtual bool checkArticle() { return true; }
    virtual bool checkItemManage() { return true; }
    virtual bool checkCapture() { return true; }
    virtual bool checkCollisionShield() { return true; }
    virtual bool checkCollisionReflector() { return true; }
    virtual bool checkCollisionAbsorber() { return true; }
    virtual bool checkCollisionSearch() { return true; }
    virtual bool checkTurn() { return true; }
    static soEventObserverRegistrationDesc* getNullInstance();
};

extern soEventObserverRegistrationDescNull g_soEventObserverRegistrationDescNull;

#pragma once

// Local shadow of BrawlHeaders' so/so_dispose_instance_manager.h: the original plus a constructor for
// soDisposeInstanceEventObserver (the fighter manager constructs one as a base; the constructor registers
// through the virtual addObserver, as the fighter manager constructor shows).

#include <StaticAssert.h>
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
#include <so/so_array.h>
#include <so/templates/so_array_value_soDisposeInstanceTerm.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/so_instance_manager.h>
#include <sr/sr_common.h>
#endif
#include <so/event/so_event_presenter.h>
#include <types.h>

class soDisposeInstanceTerm;

#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
class soDisposeInstanceEventObserver;

class soDisposeInstanceEventPresenter : public soEventPresenter<soDisposeInstanceEventObserver> {
public:
    soDisposeInstanceEventPresenter(s16 manageId, s16 unitId)
        : soEventPresenter<soDisposeInstanceEventObserver>(manageId, unitId, soEventPresenterLocalStore) { }
    virtual ~soDisposeInstanceEventPresenter() { }
    void notifyEventDisposeInstance(const soDisposeInstanceTerm& term);
    void notifyEventDrawDone();
    // MATCH-ONLY: the list is a parameter, which gives the original's register order for the list and the loop index.
    void notifyDisposeInstanceTo(soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* list, const soDisposeInstanceTerm& term);
    void notifyDrawDoneTo(soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* list);
};
#endif

class soDisposeInstanceManager {
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    soInstanceManagerSimpleEntity<soEventUnit*, soArrayVector<soInstanceUnit<soEventUnit*>, 8> > m_unitList; // +0x0
    soEventManageModuleImpl m_eventManageModule; // +0x60
    soEventUnitWithWorkArea<soDisposeInstanceEventObserver, 8> m_eventUnit; // +0x74
    soDisposeInstanceEventPresenter m_presenter; // +0x100
    // The queue of models to dispose (soDisposeInstanceTerm array at +0x10C, the manager's own vtable pointer follows at +0xD0C).
    soArrayVector<soDisposeInstanceTerm, 255> m_terms;
#else
    u8 unk0[0xD0C];
#endif

public:
    virtual void notifyDrawDone();
    void req(const soDisposeInstanceTerm& term);
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    soDisposeInstanceManager()
        : m_eventManageModule(&m_unitList)
        , m_eventUnit(m_eventManageModule.getManageId(), -1)
        , m_presenter(m_eventManageModule.getManageId(), 0) {
        m_terms.clear();
    }
#endif

    // Dynamically allocate and populate *g_soDisposeInstanceManager
    static void create();
};
static_assert(sizeof(soDisposeInstanceManager) == 0xD10, "Class is wrong size!");

class soDisposeInstanceEventObserver : public soEventObserver<soDisposeInstanceEventObserver> {
public:
    soDisposeInstanceEventObserver() : soEventObserver<soDisposeInstanceEventObserver>(0) {
        initialize(-1, -1);
    }

    virtual void addObserver(short param1, s8 param2);
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    virtual bool isObserv(u8 kind);
#else
    virtual bool isObserv(); // TODO
#endif
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    virtual void notifyDisposeInstance(u8 kind, u8 subKind, int taskId);
#else
    virtual void notifyDisposeInstance(bool, int, int taskId);
#endif
    virtual void notifyDrawDone(); // TODO
    char _spacer1[2];
};
static_assert(sizeof(soDisposeInstanceEventObserver) == 12, "Class is wrong size!");

#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
inline void soDisposeInstanceEventPresenter::notifyDisposeInstanceTo(soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* list, const soDisposeInstanceTerm& term) {
    for (s32 i = 0; i < static_cast<s32>(list->size()); i++) {
        if (list->atIndex(i)->isObserv(term.unk8)) {
            list->atIndex(i)->notifyDisposeInstance(term.unk8, term.unk9, term.unk4);
        }
    }
}

inline void soDisposeInstanceEventPresenter::notifyEventDisposeInstance(const soDisposeInstanceTerm& term) {
    notifyDisposeInstanceTo(getObserverList(), term);
}

inline void soDisposeInstanceEventPresenter::notifyDrawDoneTo(soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* list) {
    for (s32 i = 0; i < static_cast<s32>(list->size()); i++) {
        list->atIndex(i)->notifyDrawDone();
    }
}

inline void soDisposeInstanceEventPresenter::notifyEventDrawDone() {
    notifyDrawDoneTo(getObserverList());
}
#endif

extern soDisposeInstanceManager* g_soDisposeInstanceManager;

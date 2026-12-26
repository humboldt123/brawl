#define SO_EVENT_UNIT_WRAPPER_LOCAL_ID
#define SO_DISPOSE_INSTANCE_MANAGER_BUILDER
// The instance manager vtable here is the two-argument soInstanceManagerSimple<T, soInstanceUnit<T>> one.
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN
#define SO_PRESENTER_CTOR_PARAM_ID
#define SO_EVENT_PRESENTER_MGR_FIRST
// MATCH-ONLY: the event unit records have a destructor, so the manager builds the array through __construct_array.
#define WN_EVENT_UNIT_DTOR_INLINE
#include <so/so_dispose_instance_manager.h>
#include <so/event/so_event_system.h>
#include <nw4r/g3d/g3d_obj.h>
#include <new>

void soDisposeInstanceManager::req(const soDisposeInstanceTerm& term) {
    m_terms.push(term);
}

bool soDisposeInstanceEventObserver::isObserv(u8) {
    return true;
}

void soDisposeInstanceEventObserver::notifyDrawDone() { }

void soDisposeInstanceManager::create() {
    g_soDisposeInstanceManager = new (Heaps::System) soDisposeInstanceManager;
}

// MATCH-ONLY: the term lookup as its own inline keeps the original's register order in notifyDrawDone.
static inline soDisposeInstanceTerm& vela_AECD0_term(soArrayVector<soDisposeInstanceTerm, 255>& terms, s32 i) {
    return terms.at(i);
}

void soDisposeInstanceManager::notifyDrawDone() {
    s32 num = m_terms.size();
    for (s32 i = 0; i < num; i++) {
        soDisposeInstanceTerm& term = vela_AECD0_term(m_terms, i);
        term.unk0->Destroy();
        m_presenter.notifyEventDisposeInstance(term);
    }
    m_terms.clear();
    m_presenter.notifyEventDrawDone();
}

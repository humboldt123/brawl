#pragma once

// The inline constructor of ftOutsideEventPresenter. ft/ft_manager.h includes it after ftOutsideEventObserver; a unit
// that needs the presenter's event unit wrapper type record right after the presenter class (fighter.cpp) includes it there.
#include <ft/ft_outside_event_presenter.h>

// The event lookup of the presenter constructor is inlined at every use in the original (list stored through a local).
inline ftOutsideEventPresenter::ftOutsideEventPresenter(s16 manageId, int entryId) :
// MATCH-ONLY: ft_manager.cpp (SO_EVENT_OBSERVER_CHECK_ORDER) uses the same lookup.
#if defined(FT_FIGHTER_FIELDS) || defined(FT_ENTRY_UNIT) || defined(SO_EVENT_OBSERVER_CHECK_ORDER)
    soEventPresenter<ftOutsideEventObserver>(manageId, 0, soEventPresenterLocalStoreTag()), m_entryId(entryId) { }
#else
    soEventPresenter<ftOutsideEventObserver>(manageId, 0, true), m_entryId(entryId) { }
#endif
// FT_ENTRY_UNIT: the (entry ID, manage ID) constructor is an ordinary out-of-line function of ft_entry.cpp.

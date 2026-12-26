#pragma once

#include <so/event/so_gimmick_event_presenter.h>

class soModuleAccesser;

// Constructor and presentEventGimmick both store/load the full sender word at
// +0xC; the observer list and its two short IDs belong to the canonical base.
class soGimmickEventPresenter : public soEventPresenter<soGimmickEventObserver> {
public:
#ifdef SO_GIMMICK_EVENT_PRESENTER_INLINE
    // The sora_melee gimmick statuses expand the presenter in place; the Sonic article keeps an out-of-line copy.
#if defined(GR_YAKUMONO_UNIT) || defined(SO_GIMMICK_EVENT_PRESENTER_LOCAL_STORE)
#ifdef SO_GIMMICK_EVENT_PRESENTER_SEND_ID_REF
    // MATCH-ONLY (opt-in): the gimmick status keeps the widened send ID in a compiler temporary.
    soGimmickEventPresenter(s16 manageID, const int& sendID)
#else
    soGimmickEventPresenter(s16 manageID, int sendID)
#endif
        : soEventPresenter<soGimmickEventObserver>(manageID, static_cast<s16>(3), soEventPresenterLocalStore), m_sendID(sendID) { }
#else
    soGimmickEventPresenter(int manageID, int sendID)
        : soEventPresenter<soGimmickEventObserver>(manageID, static_cast<short>(3)), m_sendID(sendID) { }
#endif
    virtual ~soGimmickEventPresenter() { }
#else
    soGimmickEventPresenter(int manageID, int sendID);
    virtual ~soGimmickEventPresenter();
#endif
    void presentEventGimmick(soGimmickEventArgs*, soModuleAccesser*, int observerID);
    int m_sendID;
};
static_assert(sizeof(soGimmickEventPresenter) == 0x10, "Gimmick presenter size");

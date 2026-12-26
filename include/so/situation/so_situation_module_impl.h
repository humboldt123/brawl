// SHADOW of BrawlHeaders/so/situation/so_situation_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call), the public constructor and the
// m_lastKind/m_isFixed/m_isKeepAir fields that so_situation_module_impl.cpp uses.
#pragma once

#include <StaticAssert.h>
#include <so/event/so_event_presenter.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;

class soSituationModule {
public:
    virtual ~soSituationModule();
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual SituationKind getKind() SO_INTERFACE_PURE;
    virtual SituationKind getPrevKind() SO_INTERFACE_PURE;
    virtual bool isSituationChanged() SO_INTERFACE_PURE;
    virtual void setKind(SituationKind kind, bool) SO_INTERFACE_PURE;
    virtual void setKeepAir(bool) SO_INTERFACE_PURE;
    virtual void update() SO_INTERFACE_PURE;
};
static_assert(sizeof(soSituationModule) == 4, "Class is wrong size!");

// HYPOTHESIS: the kinds of the last two setKind calls are one record (activate assigns it whole).
struct soSituationKindHistory {
    SituationKind m_prevKind;
    SituationKind m_lastKind;

    soSituationKindHistory(SituationKind prevKind, SituationKind lastKind) : m_prevKind(prevKind), m_lastKind(lastKind) { }
};

class soSituationModuleImpl : public soSituationModule, public soStatusEventObserver, public soAnimCmdEventObserver, public soEventPresenter<soSituationEventObserver> {
public:
    soSituationModuleImpl(s16 unitId, soModuleAccesser* acc, soEventObserverRegistrationDesc* regDesc);
#ifdef FT_MODULE_BUILDER
private:
#endif
    soModuleAccesser* m_moduleAccesser;
    SituationKind m_kind;
    soSituationKindHistory m_history;
    // HYPOTHESIS: set by setKind (its bool, or the Restraint/Outfield kinds); update leaves the kind alone while it is set.
    u8 m_isFixed : 1;
    u8 m_isKeepAir : 1;
    char _57[3];

public:
    virtual ~soSituationModuleImpl();
    virtual void activate();
    virtual void deactivate();
    virtual SituationKind getKind();
    virtual SituationKind getPrevKind();
    virtual bool isSituationChanged();
    virtual void setKind(SituationKind kind, bool);
    virtual void setKeepAir(bool);
    virtual void update();

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(soSituationModuleImpl) == 60, "Class is wrong size!");
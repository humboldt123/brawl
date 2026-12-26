// Local BrawlHeaders shadow: soAreaModuleImpl log flag and contact-log accessors recovered from so_area_module_impl.o (sora_melee)
// Also what the enemy area module (mo_enemy/sora_enemy/area/em_area_module_impl.cpp) shows of the class: the
// constructor (out of line in sora_melee), the byte fields of soAreaData, the fields of soAreaContactLog, and the two
// accessors that are inline there (opt-in: SO_AREA_MODULE_INLINE_ACCESSORS).
#pragma once

#include <StaticAssert.h>
#include <so/area/so_area_instance.h>
#ifndef SO_NULL_UNIT // so_null.cpp includes it in its own order
#include <so/area/so_area_enviroment_element_checker_impl.h>
#endif
class soAreaEnviromentElementChecker;
typedef soAreaEnviromentElementChecker soAreaEnvironmentElementChecker;
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/situation/so_situation_event_presenter.h>
#include <gf/gf_area.h>
#include <mt/mt_vector.h>
#ifdef SO_ACC_FWD // the fighter units define soAreaModule before the area event classes (ft/builder/ft_class_order.h)
struct stMovementData;
#else
#include <st/st_area_manager.h>
#endif
#include <so/so_null.h>
#include <so/so_array.h>
#include <GX/GXTypes.h>
#include <types.h>

class soModuleAccesser;
class soEventObserverRegistrationDesc;

#include <so/area/so_area_data.h>

// One contact of an area of the module with an area of another object.
// HYPOTHESIS: names, from the enemy area module's checks (checkArea), which hand m_areaId to
// ftManager::getEntryIdFromAreaId and compare m_area with the index of their own area.
struct soAreaContactLog {
    int m_area;     // 0x00 index of this module's area that was touched (getAreaContactCount / getAreaContactLog match it)
    int m_areaId;   // 0x04 gfArea id of the other area
    int unk8;
    u8 m_category;  // 0x0C soAreaData::Category of the owner of the other area
    u8 unkD;
#ifdef SO_AREA_MODULE_IMPL_FULL
    s8 unkE;    // HYPOTHESIS: height of the other area above this one, clamped to a byte
    u8 unkF;
    float unk10; // HYPOTHESIS: offset between the centres of the two areas
    float unk14;
#else
    u8 unkE;
    u8 unkF;
    int unk10;
    int unk14;
#endif
};
static_assert(sizeof(soAreaContactLog) == 0x18, "Class is wrong size!");

struct soAreaWind {
#ifdef SO_AREA_MODULE_IMPL_FULL
    int m_areaIndex; // HYPOTHESIS: index into m_areaInstanceArray, -1 when unused
#else
    char _0x0[4];
#endif
};
static_assert(sizeof(soAreaWind) == 0x4, "Class is wrong size!");

class soAreaModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soAreaModule(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_AREA_MODULE_IMPL_FULL
    virtual ~soAreaModule() {}
#else
    virtual ~soAreaModule();
#endif
    virtual void activate(int ownerId) SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void update() SO_INTERFACE_PURE;
    virtual void clearLog() SO_INTERFACE_PURE;
    virtual void check() SO_INTERFACE_PURE;
    virtual void clean() SO_INTERFACE_PURE;
    virtual void setup(soSet<soAreaData>*) SO_INTERFACE_PURE;
    virtual void addArea(soSet<soAreaData>*) SO_INTERFACE_PURE;
    virtual void setWhole(bool) SO_INTERFACE_PURE;
    virtual gfArea::Group getGroup(u32 index) SO_INTERFACE_PURE;
#ifdef SO_TERRITORY_MODULE_IMPL_UNIT
    // BYTES: setEnable forwards its int flag unchanged through this slot.
    virtual void enableArea(int, int, int) SO_INTERFACE_PURE;
#else
    virtual void enableArea(int, bool, int) SO_INTERFACE_PURE;
#endif
    virtual bool isEnableArea(int) SO_INTERFACE_PURE;
    virtual void resetArea(int) SO_INTERFACE_PURE;
    virtual void setAreaTargetGroupMask(u32 index, u32 mask) SO_INTERFACE_PURE;
    virtual void setAreaTargetLocalGroupMask(u32 index, u32 mask) SO_INTERFACE_PURE;
    virtual void setAreaShape(u32 index, Vec2f*, Vec2f*) SO_INTERFACE_PURE;
    virtual void setAreaShape(u32 index, Vec2f*, float) SO_INTERFACE_PURE;
    virtual void setAreaShapeType(u32 index, soAreaInstance::ShapeType) SO_INTERFACE_PURE;
    virtual void setCenterX0(u32 index, bool) SO_INTERFACE_PURE;
    virtual void setAreaDbgColor(u32 index, GXColor) SO_INTERFACE_PURE;
    virtual int getAreaId(u32 index) const SO_INTERFACE_PURE;
    virtual bool isExistAreaInstance(int) SO_INTERFACE_PURE;
    virtual gfArea* getAreaInstance(u32 index) const SO_INTERFACE_PURE;
    virtual int getAreaIndexFromId(int) SO_INTERFACE_PURE;
    virtual u32 getAreaContactCount(int) SO_INTERFACE_PURE;
    virtual soAreaContactLog* getAreaContactLog(int areaId, int index) SO_INTERFACE_PURE;
    virtual soAreaEnviromentElementChecker* getEnviromentElementChecker() SO_INTERFACE_PURE;
    virtual void setLogOverThrough(bool) SO_INTERFACE_PURE;
    virtual void eraseWind(int) SO_INTERFACE_PURE;
    virtual void createWind(u32, u32, stMovementData*) SO_INTERFACE_PURE;
};

#ifdef SO_ACC_FWD
#include <gf/gf_area_event_reciver.h>
#include <st/st_area_manager.h>
#endif

class soAreaModuleImpl : public soAreaModule, public gfAreaEventReciver, public soAnimCmdEventObserver, public soStatusEventObserver, public soSituationEventObserver {
    friend class ftAreaModuleImpl;
    soArray<soAreaInstance>* m_areaInstanceArray;
    soArray<soAreaContactLog>* m_areaContactLogArray;
    union {
        soAreaEnviromentElementChecker* m_enviromentElementChecker;
        soAreaEnvironmentElementChecker* m_environmentElementChecker;
    };
    soArray<soAreaWind>* m_areaWindArray;
    int m_0x40;
#ifdef SO_AREA_MODULE_IMPL_FULL
    u8 m_category;
#else
    soAreaData::Category m_category : 8;
#endif
    u8 m_logOverThrough : 1;
    u8 m_isWhole : 1;
    u8 m_unk45_lo : 6;
    char _0x46[2];
    soModuleAccesser* m_moduleAccesser;

public:
    // Out of line in sora_melee (fn_27_A34D4).
    soAreaModuleImpl(soModuleAccesser* acc, u8 category, soArray<soAreaInstance>* instances,
                     soArray<soAreaContactLog>* contactLogs, soAreaEnviromentElementChecker* checker,
                     soArray<soAreaWind>* winds, soEventObserverRegistrationDesc* regDesc, int unk8);
    virtual ~soAreaModuleImpl();
    virtual void activate(int ownerId);
    virtual void deactivate();
    virtual void update();
    virtual void clearLog();
    virtual void check();
    virtual void clean();
    virtual void setup(soSet<soAreaData>*);
    virtual void addArea(soSet<soAreaData>*);
    virtual void setWhole(bool);
    virtual gfArea::Group getGroup(u32 index);
    virtual void enableArea(int, bool, int);
    virtual bool isEnableArea(int);
    virtual void resetArea(int);
    virtual void setAreaTargetGroupMask(u32 index, u32 mask);
    virtual void setAreaTargetLocalGroupMask(u32 index, u32 mask);
    virtual void setAreaShape(u32 index, Vec2f*, Vec2f*);
    virtual void setAreaShape(u32 index, Vec2f*, float);
    virtual void setAreaShapeType(u32 index, soAreaInstance::ShapeType);
    virtual void setCenterX0(u32 index, bool);
    virtual void setAreaDbgColor(u32 index, GXColor);
    virtual int getAreaId(u32 index) const;
    virtual bool isExistAreaInstance(int);
    virtual gfArea* getAreaInstance(u32 index) const;
    virtual int getAreaIndexFromId(int);
    virtual u32 getAreaContactCount(int);
    virtual soAreaContactLog* getAreaContactLog(int areaId, int index);
#ifdef SO_AREA_MODULE_INLINE_ACCESSORS
    // Inline in the original (the enemy area module carries weak copies); opt-in, as other units that see them would
    // emit copies of their own.
    virtual soAreaEnviromentElementChecker* getEnviromentElementChecker() { return m_enviromentElementChecker; }
    virtual void setLogOverThrough(bool logOverThrough) { m_logOverThrough = logOverThrough; }
#else
    virtual soAreaEnviromentElementChecker* getEnviromentElementChecker();
    virtual void setLogOverThrough(bool);
#endif
    virtual void eraseWind(int);
    virtual void createWind(u32, u32, stMovementData*);

    virtual void reciveEvent(gfArea*, gfArea*);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
    virtual bool isObserv(char unk1);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);

    // HYPOTHESIS: parameter and return types from the callee's register use.
    s32 getContactLogCount();
    soAreaContactLog* getContactLog(s32 index);
};
static_assert(sizeof(soAreaModuleImpl) == 0x4c, "Class is wrong size!");


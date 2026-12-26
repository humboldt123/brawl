#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <mt/mt_vector.h>
#include <so/collision/so_collision_search_part.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_log.h>
#include <so/collision/so_collision_group.h>
#include <so/event/so_event_presenter.h>
#ifdef SO_COLLISION_SEARCH_OBSERVER_LATE
// Opt-in: the unit includes the observer later itself (BYTES: its weak vtable then precedes the ones of the classes defined before it).
class soCollisionSearchEventObserver;
#else
#include <so/collision/so_collision_search_event_presenter.h>
#endif
#include <so/so_array.h>

class soModuleAccesser;
class soCollisionSearchPart;

class soCollisionSearchModule {
public:
    virtual ~soCollisionSearchModule();
    virtual void activate(float, int taskId);
    virtual void deactivate();
    virtual void begin();
    virtual void clearAll();
    virtual void clear(u32 partIndex);
    virtual void set(u32 partIndex, u32 groupIndex, soCollisionSearchData* collisionSearchData);
    virtual bool isSearch(u32 partIndex);
    virtual float getSize(u32 partIndex);
    virtual void setSize(u32 partIndex, float size);
    virtual void setPos(int nodeIndex, Vec3f* startOffsetPos, Vec3f* endOffsetPos);
    virtual soCollisionSearchData* getData(u32 partIndex);
    virtual void update(float posX, float scale);
    virtual void checkLog();
    virtual bool check();
    virtual int isInflict();
    virtual void invalidLog(soCollisionLog* collisionLog, u32 groupIndex);
    virtual void setCheckInterval(int);
    virtual void renderDebug();
};
static_assert(sizeof(soCollisionSearchModule) == 4, "Class is wrong size!");

class soCollisionSearchModuleImpl : public soCollisionSearchModule, public soStatusEventObserver, public soAnimCmdEventObserver, public soEventPresenter<soCollisionSearchEventObserver> {
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(IT_ITEM_OBSERVER_CTORS)
public:
    soCollisionSearchModuleImpl(soModuleAccesser* acc, int taskId, u8 category, void* parts, bool b);
#ifdef FT_MODULE_BUILDER
private:
#endif
#endif
public:
    soModuleAccesser* m_moduleAccesser;
    soArray<soCollisionSearchPart>* m_collisionSearchPartArray;
    float m_48;
#ifdef GR_UNIT_CLASS_FIRST
    // BYTES: opaque here (the stage units never touch it), so soArrayVector<soCollisionGroup, 1> is first instantiated by the unit's own hit object, as in the original data order.
    u32 m_collisionGroupArrayVector[0x84 / 4];
#else
    soArrayVector<soCollisionGroup,1> m_collisionGroupArrayVector;
#endif
    soCollision m_collision;
    char _208[12];
    Vec3f m_startOffsetPos;
    Vec3f m_endOffsetPos;
    int m_nodeIndex;
    int m_isInflict;
    int m_checkInterval;
    int unk100;
    u8 unk104;
    u8 unk105;
    char _106[2];

    virtual ~soCollisionSearchModuleImpl();
    virtual void activate(float, int taskId);
    virtual void deactivate();
    virtual void begin();
    virtual void clearAll();
    virtual void clear(u32 partIndex);
    virtual void set(u32 partIndex, u32 groupIndex, soCollisionSearchData* collisionSearchData);
    virtual bool isSearch(u32 partIndex);
    virtual float getSize(u32 partIndex);
    virtual void setSize(u32 partIndex, float size);
    virtual void setPos(int nodeIndex, Vec3f* startOffsetPos, Vec3f* endOffsetPos);
    virtual soCollisionSearchData* getData(u32 partIndex);
    virtual void update(float posX, float scale);
    virtual void checkLog();
    virtual bool check();
    virtual int isInflict();
    virtual void invalidLog(soCollisionLog* collisionLog, u32 groupIndex);
    virtual void setCheckInterval(int);
    virtual void renderDebug();

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(soCollisionSearchModuleImpl) == 264, "Class is wrong size!");


// SHADOW of BrawlHeaders/so/collision/so_collision_shield_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call). Built only for fighter RELs.
#pragma once
class soCollisionShieldPart;

#include <StaticAssert.h>
#include <so/so_null.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/collision/so_collision_shield_group.h>
#include <so/collision/so_collision_shield_event_presenter_absorber.h>
#include <so/collision/so_collision_shield_event_presenter_reflector.h>
#include <so/collision/so_collision_shield_event_presenter_shield.h>

class soCollisionShieldModule
{
public:
	virtual ~soCollisionShieldModule();
#ifdef SO_SHIELD_NATIVE
	// Slot 0xC activates one group (the native body passes its fourth argument to the group array), slot 0x10 all of them.
	// BYTES: floats; the group's reset stores them without frsp.
	virtual void activate(float posX, float scale, float lr, int collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void activate(float posX, float scale, float lr, u32 taskId) SO_INTERFACE_PURE;
#else
	virtual void activate(double, double, double) SO_INTERFACE_PURE;
	virtual void activate(double, double, double, u32 taskId) SO_INTERFACE_PURE;
#endif
	virtual void deactivate() SO_INTERFACE_PURE;
	virtual void begin() SO_INTERFACE_PURE;
	virtual void clean() SO_INTERFACE_PURE;
	virtual void add(soCollisionShieldGroupData*, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void add(soCollisionReflectorGroupData*, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void set(u32, soCollisionShieldData*, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void setReflectorData(soCollisionReflectorData*, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void update(double, double, double, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void update(double, double, double) SO_INTERFACE_PURE;
	virtual bool isShield(u32, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void setStatus(u32, u32, u32) SO_INTERFACE_PURE;
	virtual void setStatusAll(u32, u32) SO_INTERFACE_PURE;
#ifdef FT_FIGHTER_FIELDS
	virtual bool isTurn(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE; // BYTES: notifyEventCollisionAttack compares the result unmasked
#else
	virtual u8 isTurn(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#endif
	virtual u8 isFront(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual bool isHop(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual float getHopAngle(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual bool isNoHop(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual void setTurn(bool isTurn, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void setFront(bool isFront, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual void setHop(float hopAngle, bool isHop, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
#ifdef SO_SHIELD_NATIVE
	virtual float getAttackMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual float getSpeedMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual float getLifeMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#else
	virtual double getAttackMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual double getSpeedMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual double getLifeMul(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#endif
	virtual float getAttackLimit(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE; // HYPOTHESIS: returns a float (the reflector power limit)
	virtual u8 isNoMBall(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual int getPartSize(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#ifdef SO_SHIELD_NATIVE
	virtual u32 getTeam() const SO_INTERFACE_PURE; // BYTES: const; the native load of m_moduleAccesser is scheduled before the lr store
#else
	virtual u32 getTeam() SO_INTERFACE_PURE;
#endif
	virtual void checkLog() SO_INTERFACE_PURE;
	virtual bool check() SO_INTERFACE_PURE;
	virtual void renderDebug() SO_INTERFACE_PURE;
	virtual void clearAll() SO_INTERFACE_PURE;
	virtual void clearAll(u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual Vec3f getCenterPos(u32, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
	virtual float getLR(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
	virtual u32 getGroupNum() SO_INTERFACE_PURE;
#if defined(FT_FIGHTER_FIELDS) || defined(SO_NULL_UNIT)
	virtual float getPosX(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#else
	virtual double getPosX(u32 collisionShieldGroupIndex) const SO_INTERFACE_PURE;
#endif
	virtual void setTargetProperty(u32, u32 collisionShieldGroupIndex) SO_INTERFACE_PURE;
};

class soCollisionShieldModuleImpl : public soCollisionShieldModule, public soStatusEventObserver, public soAnimCmdEventObserver
{
#if defined(FT_MODULE_BUILDER) || defined(SO_COLLISION_SHIELD_MODULE_IMPL_CTOR) || defined(IT_ITEM_OBSERVER_CTORS) // the latter: the sora_melee unit defining the constructor
public:
    soCollisionShieldModuleImpl(soModuleAccesser* acc, int taskId, u8 category, soArray<soCollisionShieldPart>* parts, soArray<soCollisionGroup>* groups, soArray<soCollisionShieldGroup>* shieldGroups, void* presenter, int kind, bool b);
private:
#endif
public:
	soModuleAccesser* m_moduleAccesser;
	soArray<soCollisionShieldPart>* m_partArray;
	u32 _24;
	soCollision m_collision;
	u8 _40[0x8];
	soArray<soCollisionShieldGroup>* m_collisionShieldGroupArray;
	// HYPOTHESIS: observer whose slot 0x14 is the collision check.
	soCollisionShieldEventObserver* _4C;
	u8 _50;
	u8 m_collisionOccurred;
	u8 _52;
	u8 _53_padding;

	virtual ~soCollisionShieldModuleImpl();
#ifdef SO_SHIELD_NATIVE
	// Slot 0xC activates one group (the native body passes its fourth argument to the group array), slot 0x10 all of them.
	// BYTES: floats; the group's reset stores them without frsp.
	virtual void activate(float posX, float scale, float lr, int collisionShieldGroupIndex);
	virtual void activate(float posX, float scale, float lr, u32 taskId);
#else
	virtual void activate(double, double, double);
	virtual void activate(double, double, double, u32 taskId);
#endif
	virtual void deactivate();
	virtual void begin();
	virtual void clean();
	virtual void add(soCollisionShieldGroupData*, u32 collisionShieldGroupIndex);
	virtual void add(soCollisionReflectorGroupData*, u32 collisionShieldGroupIndex);
	virtual void set(u32, soCollisionShieldData*, u32 collisionShieldGroupIndex);
	virtual void setReflectorData(soCollisionReflectorData*, u32 collisionShieldGroupIndex);
	virtual void update(double, double, double, u32 collisionShieldGroupIndex);
	virtual void update(double, double, double);
	virtual bool isShield(u32, u32 collisionShieldGroupIndex);
	virtual void setStatus(u32, u32 status, u32 collisionShieldGroupIndex);
	virtual void setStatusAll(u32 status, u32 collisionShieldGroupIndex);
#ifdef FT_FIGHTER_FIELDS
	virtual bool isTurn(u32 collisionShieldGroupIndex) const; // BYTES: notifyEventCollisionAttack compares the result unmasked
#else
	virtual u8 isTurn(u32 collisionShieldGroupIndex) const;
#endif
	virtual u8 isFront(u32 collisionShieldGroupIndex) const;
	virtual bool isHop(u32 collisionShieldGroupIndex) const;
	virtual float getHopAngle(u32 collisionShieldGroupIndex) const;
	virtual bool isNoHop(u32 collisionShieldGroupIndex) const;
	virtual void setTurn(bool isTurn, u32 collisionShieldGroupIndex);
	virtual void setFront(bool isFront, u32 collisionShieldGroupIndex);
	virtual void setHop(float hopAngle, bool isHop, u32 collisionShieldGroupIndex);
#ifdef SO_SHIELD_NATIVE
	virtual float getAttackMul(u32 collisionShieldGroupIndex) const;
	virtual float getSpeedMul(u32 collisionShieldGroupIndex) const;
	virtual float getLifeMul(u32 collisionShieldGroupIndex) const;
#else
	virtual double getAttackMul(u32 collisionShieldGroupIndex) const;
	virtual double getSpeedMul(u32 collisionShieldGroupIndex) const;
	virtual double getLifeMul(u32 collisionShieldGroupIndex) const;
#endif
	virtual float getAttackLimit(u32 collisionShieldGroupIndex) const;
	virtual u8 isNoMBall(u32 collisionShieldGroupIndex) const;
	virtual int getPartSize(u32 collisionShieldGroupIndex) const;
#ifdef SO_SHIELD_NATIVE
	virtual u32 getTeam() const; // BYTES: const; the native load of m_moduleAccesser is scheduled before the lr store
#else
	virtual u32 getTeam();
#endif
	virtual void checkLog();
	virtual bool check();
	virtual void renderDebug();
	virtual void clearAll();
	virtual void clearAll(u32 collisionShieldGroupIndex);
	virtual Vec3f getCenterPos(u32, u32 collisionShieldGroupIndex);
	virtual float getLR(u32 collisionShieldGroupIndex) const;
	virtual u32 getGroupNum();
#if defined(FT_FIGHTER_FIELDS) || defined(SO_NULL_UNIT)
	virtual float getPosX(u32 collisionShieldGroupIndex) const;
#else
	virtual double getPosX(u32 collisionShieldGroupIndex) const;
#endif
	virtual void setTargetProperty(u32, u32 collisionShieldGroupIndex);

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(soCollisionShieldModuleImpl) == 0x54, "Class is wrong size!");

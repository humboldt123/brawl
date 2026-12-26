// SHADOW of BrawlHeaders/so/effect/so_effect_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call). Built only for fighter RELs.
// Also: soEffectModule's destructor is inline (ykEffectModuleImpl's destructor does not call it).
#pragma once
struct soEffectContinual;
struct soEffectTime;
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_EFFECT_NATIVE_PARAMS) || defined(IT_ITEM_OBSERVER_CTORS)
class efScreenHandle;
#endif

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <ec/ec_mgr.h>
#include <so/event/so_event_presenter.h>
#include <so/model/so_model_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/collision/so_collision_shield_event_presenter_shield.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_null.h>
#include <types.h>
#ifdef SO_EFFECT_COMMON_LIST
#include <so/so_array.h>
#endif

class soModuleAccesser;

class soEffectModule : public soNullable {
public:
#ifdef SO_EFFECT_NATIVE_PARAMS
    soEffectModule(bool isNull) : soNullable(isNull) { }
#elif defined(SO_NULL_UNIT)
    soEffectModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soEffectModule() { }
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void begin() SO_INTERFACE_PURE;
    virtual void update(bool) SO_INTERFACE_PURE;
#if defined(SO_EFFECT_NATIVE_PARAMS) && !defined(SO_EFFECT_COMMON_LIST)
    // BYTES: the dummy fighter reads the position it passes on ahead of stores to its own descriptor, which it does only through a
    // const pointer. The owning unit (SO_EFFECT_COMMON_LIST) keeps the parameter types of its symbol.
    virtual u32 req(EfID effectID, const Vec3f* pos, const Vec3f* rot, float scale, u32, int) SO_INTERFACE_PURE;
#else
    virtual u32 req(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32, int) SO_INTERFACE_PURE;
#endif
    virtual u32 req2D(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32) SO_INTERFACE_PURE;
    virtual u32 req(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 req(EfID effectID, int, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* posRange, const Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#else
    virtual bool req(EfID effectID, int, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#endif
    // SO_EFFECT_NATIVE_PARAMS (opt-in): the parameter types the owning unit's code shows. The read-only vectors are const pointers.
    // BYTES: the owning unit loads them ahead of stores to its own vectors, which it does only through const pointers;
    // reqContinual masks bit 0 out of its fourth argument, so that is an integer.
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqAttachGround(EfID effectID, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* rotRange, u32) SO_INTERFACE_PURE;
#else
    virtual u32 reqAttachGround(EfID effectID, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* rotRange, u32) SO_INTERFACE_PURE;
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqFollow(EfID effectID, int, const Vec3f*, const Vec3f*, float scale, bool, u32, u32 effectIDAdd, int) SO_INTERFACE_PURE;
#else
    virtual u32 reqFollow(EfID effectID, int, Vec3f*, Vec3f*, float scale, bool, u32, u32 effectIDAdd, int) SO_INTERFACE_PURE;
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqContinual(EfID effectID, float, int, u32 flags, u32 index) SO_INTERFACE_PURE;
#else
    virtual int reqContinual(EfID effectID, float, int, bool, u32 index) SO_INTERFACE_PURE;
#endif
    virtual void removeContinual(u32 index) SO_INTERFACE_PURE;
    virtual void removeAllContinual() SO_INTERFACE_PURE;
    virtual void reqTime(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, u32) SO_INTERFACE_PURE;
    virtual void reqTimeFollow(EfID effectID, int, int, Vec3f*, Vec3f*, float scale, u32) SO_INTERFACE_PURE;
    virtual void removeTime(int) SO_INTERFACE_PURE;
    virtual void removeAllTime() SO_INTERFACE_PURE;
    virtual void reqEmit(EfID effectID, u32) SO_INTERFACE_PURE;
    virtual void remove(int) SO_INTERFACE_PURE;
    virtual void removeAll(u32) SO_INTERFACE_PURE;
    virtual void kill(int, bool, bool) SO_INTERFACE_PURE;
    virtual void killKind(int effectKind, bool, bool) SO_INTERFACE_PURE;
    virtual void killAll(u32, bool, bool) SO_INTERFACE_PURE;
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, int, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float) SO_INTERFACE_PURE;
#else
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, short, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float) SO_INTERFACE_PURE;
#endif
#ifdef SO_NULL_UNIT
    virtual void removeAfterImage(int, int) SO_INTERFACE_PURE;
#else
    virtual bool removeAfterImage(int, int) SO_INTERFACE_PURE;
#endif
    virtual void removeAllAfterImage(u32, int) SO_INTERFACE_PURE;
    virtual void setPos(int, Vec3f* pos) SO_INTERFACE_PURE;
    virtual void setRot(int, Vec3f* rot) SO_INTERFACE_PURE;
    virtual void setScale(int, Vec3f* scale) SO_INTERFACE_PURE;
    virtual bool isExistEffect(int) SO_INTERFACE_PURE;
    virtual void setVisible(int, bool) SO_INTERFACE_PURE;
#ifdef IT_ITEM_OBSERVER_CTORS // MATCH-ONLY: BaseItem passes its u8 on without turning it into a bool
    virtual void setWhole(int) SO_INTERFACE_PURE;
#else
    virtual void setWhole(bool) SO_INTERFACE_PURE;
#endif
    virtual void reqPause(bool) SO_INTERFACE_PURE;
#ifdef FT_FIGHTER_FIELDS
    // HYPOTHESIS: Fighter supplies a screen color, interpolation frames and blend flags.
    virtual void fillScreen(int index, u32 frames, GXColor* color, int, int flags) SO_INTERFACE_PURE;
#else
    virtual void fillScreen(int index, u32, int, int) SO_INTERFACE_PURE;
#endif
    virtual void clearScreen(int index, u32) SO_INTERFACE_PURE;
    virtual float getDeadEffectRotZ(Vec3f*, bool* out) SO_INTERFACE_PURE;
    // HYPOTHESIS: formal order from native callers; index selects the common
    // effect descriptor and frame is stored in the queued request.
    virtual void reqCommon(int index, float frame) SO_INTERFACE_PURE;
    virtual void removeCommon(int) SO_INTERFACE_PURE;
    virtual void resetCommon() SO_INTERFACE_PURE;
    virtual bool isEndCommon() SO_INTERFACE_PURE;
    virtual bool isExistCommon(int) SO_INTERFACE_PURE;
    virtual void reqScreen(int index) SO_INTERFACE_PURE;
    virtual void removeScreen(int index) SO_INTERFACE_PURE;
    virtual void setSyncVisibility(bool) SO_INTERFACE_PURE;
    virtual bool isSyncVisibility() SO_INTERFACE_PURE;
    virtual void setSyncScale(bool) SO_INTERFACE_PURE;
    virtual bool isSyncScale() SO_INTERFACE_PURE;
    virtual void setShieldEffect(int) SO_INTERFACE_PURE;
    virtual void ignoreScaleZ(bool) SO_INTERFACE_PURE;
};
static_assert(sizeof(soEffectModule) == 8, "Class is wrong size!");

#ifdef SO_EFFECT_SCREEN_MEMBER
#include <so/effect/so_effect_screen.h>
#endif

class soEffectModuleImpl : public soEffectModule, public soAnimCmdEventObserver, public soStatusEventObserver, public soModelEventObserver, public soCollisionAttackEventObserver, public soCollisionShieldEventObserver {
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_EFFECT_NATIVE_PARAMS) || defined(IT_ITEM_OBSERVER_CTORS)
public:
    soEffectModuleImpl(soModuleAccesser* acc, soArray<soEffectContinual>* continuals, void* nodeData, soArray<u32>* u32s, soArray<soEffectTime>* times, void* emitData, soEventObserverRegistrationDesc* regDesc, void* commonData, int n, void* screenData, soArray<efScreenHandle>* screens);
#ifdef FT_MODULE_BUILDER
private:
#endif
#endif
public:
    // HYPOTHESIS: one queued common-effect request. The list unit is 16 bytes with the element at offset 4,
    // and the queue stores this index beside the frame an anim-command reset returned.
    struct soEffectCommonPreserver {
        s32 m_index;
        float m_frame;
    };


    soModuleAccesser* m_moduleAccesser;
    u32 m_groupId; // HYPOTHESIS: the ecMgr group of this module's effects
    soArray<soEffectContinual>* m_continuals;
#ifdef SO_EFFECT_NATIVE_PARAMS
    // The owning unit's constructor stores its arguments here in declaration order.
    void* unk50;
    s32 unk54;
    soArray<u32>* unk58;
#else
    s32 unk50;
    s32 unk54;
    u8 unk58[0x4];
#endif
    soArray<soEffectTime>* m_times;
#ifdef SO_EFFECT_NATIVE_PARAMS
    void* unk60;
#else
    u8 unk60[0x4];
#endif
    s32 unk64;
    int m_shieldEffect;
#ifdef SO_EFFECT_NATIVE_PARAMS
    void* unk6C;
    s32 unk70;
#else
    union {
        u8 unk6C[0x8];
        struct {
            u8 _pad6C[0x4];
            s32 unk70;
        };
    };
#endif
    s32 unk74;
#ifdef SO_EFFECT_COMMON_LIST
    // HYPOTHESIS: the common-effect queue occupies this+0x78. The following bytes stay opaque.
    soArrayList<soEffectCommonPreserver, 10> m_commonEffects;
#ifdef SO_EFFECT_SCREEN_MEMBER
    // HYPOTHESIS: the screen-fill helper the destructor destroys at this+0x124.
#ifdef SO_EFFECT_NATIVE_PARAMS
    void* unk120;
#else
    u8 unk120[0x4];
#endif
    soEffectScreen m_screen;
    // HYPOTHESIS: the group push that every request makes: pushGroup, or one of its two flat-mode forms (ignoreScaleZ).
    void (soEffectModuleImpl::*unk128)(u32 group);
#else
    u8 unk120[0x14];
#endif
#else
    u8 unk78[0xBC];
#endif
    u8 unk134;
    u8 unk135_0 : 1;
    u8 unk135_1 : 1;
    u8 unk135_2 : 1;
    u8 m_isWhole : 1;
    u8 m_isSyncVisibility : 1;
    u8 m_isSyncScale : 1;
    u8 unk135_6 : 2;
    u8 unk136[0x2];

    // HYPOTHESIS: erases one queued common-effect request with this index. Returns whether one was erased.
    bool removeCommonPreserver(int index) __attribute__((never_inline));
    void pushGroup(u32 group); // HYPOTHESIS: parameter type from ecMgr::pushsetCurrentGroup
    void pushGroupIgnoreScaleZ(u32 group); // HYPOTHESIS: pushGroup followed by ecMgr::setFlatMode(false)
    void pushGroupScaleZ(u32 group); // HYPOTHESIS: pushGroup followed by ecMgr::setFlatMode(true)

    virtual ~soEffectModuleImpl();
    virtual void activate();
    virtual void deactivate();
    virtual void begin();
    virtual void update(bool);
#if defined(SO_EFFECT_NATIVE_PARAMS) && !defined(SO_EFFECT_COMMON_LIST)
    virtual u32 req(EfID effectID, const Vec3f* pos, const Vec3f* rot, float scale, u32, int);
#else
    virtual u32 req(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32, int);
#endif
    virtual u32 req2D(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32);
    virtual u32 req(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32);
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 req(EfID effectID, int, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* posRange, const Vec3f* rotRange, bool, u32);
#else
    virtual bool req(EfID effectID, int, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32);
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqAttachGround(EfID effectID, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* rotRange, u32);
#else
    virtual u32 reqAttachGround(EfID effectID, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* rotRange, u32);
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqFollow(EfID effectID, int, const Vec3f*, const Vec3f*, float scale, bool, u32, u32 effectIDAdd, int);
#else
    virtual u32 reqFollow(EfID effectID, int, Vec3f*, Vec3f*, float scale, bool, u32, u32 effectIDAdd, int);
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqContinual(EfID effectID, float, int, u32 flags, u32 index);
#else
    virtual int reqContinual(EfID effectID, float, int, bool, u32 index);
#endif
    virtual void removeContinual(u32 index);
    virtual void removeAllContinual();
    virtual void reqTime(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, u32);
    virtual void reqTimeFollow(EfID effectID, int, int, Vec3f*, Vec3f*, float scale, u32);
    virtual void removeTime(int);
    virtual void removeAllTime();
    virtual void reqEmit(EfID effectID, u32);
    virtual void remove(int);
    virtual void removeAll(u32);
    virtual void kill(int, bool, bool);
    virtual void killKind(int effectKind, bool, bool);
    virtual void killAll(u32, bool, bool);
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, int, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float);
#else
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, short, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float);
#endif
#ifdef SO_NULL_UNIT
    virtual void removeAfterImage(int, int);
#else
    virtual bool removeAfterImage(int, int);
#endif
    virtual void removeAllAfterImage(u32, int);
    virtual void setPos(int, Vec3f* pos);
    virtual void setRot(int, Vec3f* rot);
    virtual void setScale(int, Vec3f* scale);
    virtual bool isExistEffect(int);
    virtual void setVisible(int, bool);
#ifdef IT_ITEM_OBSERVER_CTORS // MATCH-ONLY: BaseItem passes its u8 on without turning it into a bool
    virtual void setWhole(int);
#else
    virtual void setWhole(bool);
#endif
    virtual void reqPause(bool);
#ifdef FT_FIGHTER_FIELDS
    virtual void fillScreen(int index, u32 frames, GXColor* color, int, int flags);
#else
    virtual void fillScreen(int index, u32, int, int);
#endif
    virtual void clearScreen(int index, u32);
    virtual float getDeadEffectRotZ(Vec3f*, bool* out);
    // HYPOTHESIS: formal order from native callers; index selects the common
    // effect descriptor and frame is stored in the queued request.
    virtual void reqCommon(int index, float frame);
    virtual void removeCommon(int);
    virtual void resetCommon();
    virtual bool isEndCommon();
    virtual bool isExistCommon(int);
    virtual void reqScreen(int index);
    virtual void removeScreen(int index);
    virtual void setSyncVisibility(bool);
    virtual bool isSyncVisibility();
    virtual void setSyncScale(bool);
    virtual bool isSyncScale();
    virtual void setShieldEffect(int);
    virtual void ignoreScaleZ(bool);

#ifndef SO_EFFECT_NATIVE_PARAMS
    // BYTES: the owning unit's vtable keeps soCollisionShieldEventObserver's copy (no slot of its own).
    virtual bool notifyEventCollisionShieldCheck();
#endif
    virtual void notifyEventDestructInstance(soModuleAccesser* moduleAccesser);
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
#else
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#endif
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, const soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, const soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
#else
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
#endif
    virtual bool isObserv(char unk1);
};
static_assert(sizeof(soEffectModuleImpl) == 0x138, "Class is wrong size!");

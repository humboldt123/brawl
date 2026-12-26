#pragma once
// SHADOW of BrawlHeaders/so/stageobject.h: inline virtuals of the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <memory.h>
#include <so/so_activate.h>
#include <so/so_array.h>
#include <so/so_kind.h>
#ifdef GR_UNIT_CLASS_FIRST
class soModuleAccesser;
#else
#include <so/so_module_accesser.h>
#endif
#ifndef SO_ACC_FWD
#include <so/event/so_gimmick_event_presenter.h>
#endif
#include <so/link/so_link_event_presenter.h>
#include <so/so_null.h>
#if defined(YK_STAGE_FULL) || defined(WN_WEAPON_BUILDER) || defined(FT_INPUT_UNIT)
#include <ip/ip_null.h>
#endif
#include <types.h>

class StageObject : public gfTask, private soActivatable, public soAnimCmdEventObserver, public soLinkEventObserver {
public:

    struct Link {
        enum No {
            No_Capture = 0x0,
        };

        enum EventKind {
            Event_Deactivate_Parent = 0,
            Event_Dead = 2,
            Event_Deactivate_Node = 4,

            Event_Yoshi_Special_N_Catch = 29,
            Event_Yoshi_Special_N_Swallow = 30,

            Event_Disconnect_Parent = 60,
            Event_Disconnect_Node = 61,
            Event_Touch_Item = 62,
        };
    };

    struct AnimCmd {
        enum Type {
            Type_Update_Node_SRT = 0x1,
            Type_Set_Inactive = 0x2,
            Type_Set_Active = 0x3,
            Type_Set_Air = 0x4,
        };
    };

    soModuleAccesser* m_moduleAccesser;
    soModuleAccesser* getModuleAccesser() const { return m_moduleAccesser; }
    void setModuleAccesser(soModuleAccesser* moduleAccesser);
    StageObject(const char* name, int unk1, int unk2, int unk3, bool unk4, soModuleAccesser* moduleAccesser);
    virtual void processAnim();
    virtual void processUpdate();
    virtual void processPreMapCorrection();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void processCollision();
    virtual void processCatch();
    virtual void processHit();
    virtual void processFixCamera();
#if defined(FT_MODULE_BUILDER) || defined(YK_STAGE_FULL)
    virtual void processGameProc() { }
#else
    virtual void processGameProc();
#endif
    virtual void processEnd();
    virtual void renderPre();
    virtual void processDebug();
    virtual void renderDebug();
    virtual ~StageObject();

    // TODO: Verify params?
    virtual void updatePosture(bool);
    virtual void processFixPositionPreAnimCmd();
#if (defined(YK_STAGE_FULL) && !defined(YK_STAGE_GETINPUT_EXTERN)) || defined(WN_WEAPON_BUILDER) || defined(FT_INPUT_UNIT) // YK_STAGE_GETINPUT_EXTERN (opt-in): a stage unit that is not the first definer of the weak getInput leaves it undefined
    virtual Input* getInput() {
        static IpNull sNullInput;
        return &sNullInput;
    }
#else
    virtual Input* getInput();
#endif
    virtual float getCollisionLr(soModuleAccesser*);
    virtual soKind soGetKind();
    virtual int soGetSubKind();
#if defined(FT_MODULE_BUILDER) || defined(YK_STAGE_FULL)
    virtual bool isActive() { return *(bool*)((u8*)this + 0x44); }
#else
    virtual bool isActive();
#endif
#if defined(YK_STAGE_FULL) || defined(WN_WEAPON_BUILDER)
    virtual bool checkTransitionStatus(u32) { return true; }
#else
    virtual bool checkTransitionStatus(u32);
#endif
    virtual void updateNodeSRT();
#if defined(FT_MODULE_BUILDER) || defined(YK_STAGE_FULL)
    virtual void adjustParentGroundCollision(int unk1, float* unk2) { }
#else
    virtual void adjustParentGroundCollision(int unk1, float* unk2);
#endif
#if defined(YK_STAGE_FULL) || defined(WN_WEAPON_BUILDER)
    virtual bool isTreadPassive() { return false; }
#else
    virtual bool isTreadPassive();
#endif
    virtual void notifyLostGround(soModuleAccesser*);

    virtual bool isObserv(char unk1);
#if defined(FT_FIGHTER_ANIMCMD_LONG) || defined(YK_STAGE_FULL)
    // HYPOTHESIS: the fighter override serves this slot and soAnimCmdEventObserver's (long) with one function (thunk at -0x48).
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
#else
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#endif
    virtual void notifyEventLink(soLinkEventArgs *eventInfo, soModuleAccesser* moduleAccesser, StageObject*, int unk4);

    virtual void notifyArticleEventRemove(int unk1, int* unk2);
    virtual void notifyArticleEventEject(int unk1, int unk2, int* unk3);
    virtual void updateRoughPos();

    // Order as in BrawlHeaders: Enemy::activate evaluates pos (r4) before the two floats.
    void activate(Vec3f* pos, float lr, float, bool);
    void deactivate(bool);
};
static_assert(sizeof(StageObject) == 0x64, "Class is wrong size!");

class BaseItem;
struct soLinkTouchItemEventArgs : public soLinkEventArgs {
    BaseItem* m_item;
    Vec3f m_pos;
    float m_0x18;
    bool m_0x1C;

    inline soLinkTouchItemEventArgs(int eventKind, BaseItem* item, Vec3f& pos, float arg3, bool arg4) : soLinkEventArgs(eventKind), m_item(item), m_pos(pos), m_0x18(arg3), m_0x1C(arg4) {}
    inline soLinkTouchItemEventArgs(BaseItem* item, Vec3f& pos, float arg3, bool arg4) : soLinkEventArgs(StageObject::Link::Event_Touch_Item), m_item(item), m_pos(pos), m_0x18(arg3), m_0x1C(arg4) {}
};
static_assert(sizeof(soLinkTouchItemEventArgs) == 0x20, "Class is wrong size!");

struct UnkLinkEvent : public soLinkEventArgs {

    u32 unk8;

    inline UnkLinkEvent(u32 p1, u32 p3) : soLinkEventArgs(p1), unk8(p3) { }
};

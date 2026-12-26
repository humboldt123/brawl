// SHADOW of BrawlHeaders/so/slope/so_slope_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call). Built only for fighter RELs.
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/so_array.h>
#include <so/so_null.h>

class soModuleAccesser;
class Vec3f;

#include <so/slope/so_slope_status_param.h>

class soSlopeModule {
public:
    virtual ~soSlopeModule();
    virtual void activate() SO_INTERFACE_PURE;
    virtual void setStatus(u32 statusMask, int, bool) SO_INTERFACE_PURE;
    virtual soSlopeStatusParam::StatusMask getStatus() SO_INTERFACE_PURE; // the mask word (plain value: the fighter modules compare it without a temporary)
    virtual void update(bool) SO_INTERFACE_PURE;
    virtual void updateModelTopAngle() SO_INTERFACE_PURE;
    virtual void setTopAngleUnlimit(bool) SO_INTERFACE_PURE;
    virtual void setPartNode(int) SO_INTERFACE_PURE;
    virtual void setInvalidStatus(u32 statusMask) SO_INTERFACE_PURE;
};

class soSlopeModuleImpl : public soSlopeModule, public soStatusEventObserver, public soAnimCmdEventObserver {
#if defined(FT_MODULE_BUILDER) || defined(SO_SLOPE_CTOR)
public:
    // HYPOTHESIS: the byte axis selector is boolean; both update paths test zero/nonzero.
    // The angle follows the accesser: Enemy's constructor loads its 20.0f before the integer arguments.
    soSlopeModuleImpl(soModuleAccesser* acc, float angle, int a, int b, bool useZAxis);
private:
#endif
    soModuleAccesser* m_moduleAccesser;
    int m_leftIkId; // 0x20
    int m_rightIkId; // 0x24
    enum InterpolationKind {
        Interpolation_Top = 0,
        Interpolation_Left = 1,
        Interpolation_Right = 2,
    };
    soSlopeStatusParam::Status m_status;
    char _0x2c[8];
    soArrayVector<soSlopeStatusParam, 1> m_statusParamArrayVector;
    float m_slopeAngle; // 0x4c: angle (degrees) of the ground under the fighter; 0 means flat
    // 0x50: how many frames the top node and the left and right foot take to reach the slope, and how many are left.
    struct Interpolation {
        int m_frameNum;
        int m_restFrame;
    } m_interpolation[3];
    int m_lineChangeFrameNum; // 0x68: the frames the top node takes when the fighter steps onto another ground line
    u32 m_groundLineId; // 0x6c: the ground line of the last update; 0xffff means none
    float m_topAngleLimit; // 0x70
    int m_partNode;
    soSlopeStatusParam::Status m_invalidStatus;
    bool m_0x7C; // the constructor's useZAxis
    bool m_isTopAngleUnlimit;
    char _0x7E[2];
public:
    virtual ~soSlopeModuleImpl();
    virtual void activate();
    virtual void setStatus(u32 statusMask, int, bool);
    virtual soSlopeStatusParam::StatusMask getStatus(); // the mask word (plain value: the fighter modules compare it without a temporary)
    virtual void update(bool);
    virtual void updateModelTopAngle();
    virtual void setTopAngleUnlimit(bool);
    virtual void setPartNode(int);
    virtual void setInvalidStatus(u32 statusMask);

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);

    void changeStatus();
private:
    // HYPOTHESIS: names; update inlines them (defined in so_slope_module_impl.cpp).
    inline void rotateTopNode();
    inline Vec3f getIkEndNodePos(int ikId, int index);
};

#pragma once

#include <so/so_null.h>

// The constructor and concrete vtable place soNullable at 0 and this interface's
// vptr at 8, as with soGroundModule. Unused signatures remain unresolved.
class soJostleModule : SO_NULL_BASE_ACCESS soNull, public soNullable {
public:
#ifdef SO_NULL_UNIT
    soJostleModule(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_JOSTLE_MODULE_INLINE_DTOR
    // BYTES: the implementation's destructor does not call an out-of-line base destructor.
    virtual ~soJostleModule() {}
#else
    virtual ~soJostleModule();
#endif
#ifdef SO_NULL_UNIT
    // The signatures of soJostleModuleNull (module map).
    virtual void activate() = 0;
    virtual void setStatus(u8) = 0;
    virtual void setLayer(int) = 0;
    virtual void setFix(bool) = 0;
    virtual void setIgnoreSpeedX(u8) = 0;
    virtual void sleep(bool) = 0;
    virtual void update() = 0;
    virtual float getSpeedX() = 0;
    virtual void setRefer(int) = 0;
    virtual float getPosZ() = 0;
    virtual void setPushSpeedX(float) = 0;
    virtual void setPriority(int) = 0;
    virtual void setJostleData(void*) = 0;
    virtual void setForceGap(float) = 0;
#elif defined(SO_JOSTLE_NATIVE)
    virtual void activate() = 0;
    virtual void setStatus(u8 status) = 0;
    virtual void setLayer(s8 layer) = 0;
    virtual void setFix(u8 fix) = 0;
    virtual void setIgnoreSpeedX(u8 ignore) = 0;
    virtual void sleep(u8 sleep) = 0;
    virtual void update(s32 layer) = 0;
    virtual float getSpeedX() = 0;
    virtual void setRefer(u8 refer) = 0;
    virtual float getPosZ() = 0;
    virtual void setPushSpeedX(float speed) = 0;
    virtual void setPriority(u8 priority) = 0;
    virtual void setJostleData(s32 data) = 0;
    virtual void setForceGap(u8 gap) = 0;
#else
    virtual void unk10(); // activate; signature unresolved
    virtual void setByte47(u8 value); // setStatus
    virtual void setByte46(int value); // setLayer
    virtual void setByte48(bool value); // setFix
    virtual void setByte4B(u8 value); // setIgnoreSpeedX
    virtual void setByte4A(bool value); // sleep
    virtual void unk30(); // update
    virtual float getSpeedX();
#ifdef SO_JOSTLE_MODULE_SET_REFER_ARG
    virtual void unk38(int refer); // setRefer
#else
    virtual void unk38(); // setRefer
#endif
    virtual float getPosZ();
    virtual void unk40(); // setPushSpeedX
#ifdef SO_JOSTLE_MODULE_SET_PRIORITY_ARG
    virtual void unk44(int priority); // setPriority
#else
    virtual void unk44(); // setPriority
#endif
    virtual void unk48(); // setJostleData
    virtual void unk4C(); // setForceGap
#endif
};
static_assert(sizeof(soJostleModule) == 0xC, "Jostle module interface extent");

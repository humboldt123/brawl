// SHADOW of BrawlHeaders/so/anim/so_anim_cmd_module_impl.h: identical except for the FT_MODULE_BUILDER-guarded declarations
// (constructors/destructors of sora_melee classes that fighter module builders call). Built only for fighter RELs.
#pragma once

#include <StaticAssert.h>
#include <so/anim/so_anim_cmd.h>
#include <so/so_array.h>
#include <so/event/so_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/so_instance_manager.h>
#ifdef SO_ANIM_CMD_REGIST_GENERAL_FLAG
#include <so/so_general_flag.h>
#endif
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_ANIM_CMD_MODULE_IMPL_UNIT) || defined(IT_ITEM_OBSERVER_CTORS)
#include <ac/ac_cmd_interpreter.h>
#endif

class soModuleAccesser;
struct soAnimCmdAddressPackConv;

/*
 * This class is weird, it has a bunch of data before the event presenter vtable and info,
 * but the inheritance info doesn't show any other info. I can't get the layout right while
 * inheriting the presenter, so I commented it and added a spacer.
 * 
 * There is an "acCmdInterpreter" class in the code that seems to do a lot
 * of the same things as this class, but it doesn't seem to be the missing
 * inherited object, as it is about 0x10 bigger than this class. It is perhaps
 * the case that the acCmdInterpreter inherits this, but that class doesn't
 * seem to have provided inheritance info.
 *
 * I'm leaving it like this for now, since it is still somewhat useful/usable.
 */
#if !defined(FT_MODULE_BUILDER) && !defined(WN_EM_SIMPLE_UNIT) && !defined(SO_ANIM_CMD_MODULE_IMPL_UNIT) && !defined(IT_ITEM_OBSERVER_CTORS)
class soAnimCmdInterpreter /*: soEventPresenter<soAnimCmdEventObserver> */ {
public:
    char _inheritance_data[8]; // 0x0; not sure what this is.
    float m_frameSpeed; // 0x8
    soAnimCmd* m_currentCmd; // 0xC
    soAnimCmd* m_startCmd; // 0x10
    char _unk0x14[8]; // 0x14
    soAnimCmd* m_lastWaitCmd; // 0x18
    char _unk0x1C[4]; // 0x1C, event presenter vtable and fields are in here.
    float m_logicalFrame; // 0x20
};
static_assert(sizeof(soAnimCmdInterpreter) == 0x28, "Class is the wrong size!");
#else
#include <so/anim/so_anim_cmd_interpreter.h>
#endif

// The unit of soAnimCmdAddressPackArraySeparate: a triple of acAnimCmdConv*s
struct soAnimCmdAddressPackConv {
    const acAnimCmdConv* addr1;
    const acAnimCmdConv* addr2;
    const acAnimCmdConv* addr3;
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    soAnimCmdAddressPackConv() : addr1(nullptr), addr2(nullptr), addr3(nullptr) { }
    soAnimCmdAddressPackConv(const acAnimCmdConv* a1, const acAnimCmdConv* a2, const acAnimCmdConv* a3) :
        addr1(a1), addr2(a2), addr3(a3) { }
#endif
};

// This class zips together three fixed-size arrays of acAnimCmdConv pointers,
// presenting the resulting aggregate as a fixed-size array of
// soAnimCmdAddressPackConv.
// The constituent arrays do not need to be identical in size; nullptrs are
// filled in to pad out any shorter arrays.
#ifdef SO_NULL_UNIT // BYTES: so_null.cpp emits no copy of its members
class soAnimCmdAddressPackArraySeparate;
#else
class soAnimCmdAddressPackArraySeparate : public soArrayFixed<soAnimCmdAddressPackConv>  {
    soAnimCmdAddressPackConv m_pack;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr1;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr2;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr3;
public:
    soAnimCmdAddressPackConv atSub(s32 index) const {
        if (index < 0) {
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
            return soAnimCmdAddressPackConv();
#else
            soAnimCmdAddressPackConv pack = { nullptr, nullptr, nullptr };
            return pack;
#endif
        }

        const acAnimCmdConv* addr1 = nullptr;
        if (index < m_addrArr3->size())
            addr1 = m_addrArr3->at(index);

        const acAnimCmdConv* addr2 = nullptr;
        if (index < m_addrArr1->size())
            addr2 = m_addrArr1->at(index);

        const acAnimCmdConv* addr3 = nullptr;
        if (index < m_addrArr2->size())
            addr3 = m_addrArr2->at(index);

#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
        return soAnimCmdAddressPackConv(addr1, addr2, addr3);
#else
        soAnimCmdAddressPackConv pack = { addr1, addr2, addr3 };
        return pack;
#endif
    }

    virtual soAnimCmdAddressPackConv& at(s32 index) {
        m_pack = atSub(index);
        return m_pack;
    }

    // UBFIX this function has a bug; don't use the reference it
    // returns! TODO flag callers of this function, if any
    virtual const soAnimCmdAddressPackConv& at(s32 index) const {
        return atSub(index);
    }

    virtual s32 size() const {
        s32 max = m_addrArr3->size();
        if (max < m_addrArr1->size())
            max = m_addrArr1->size();
        if (max < m_addrArr2->size())
            max = m_addrArr2->size();
        return max;
    }

    virtual bool isNull() const { return false; }

#ifdef IT_ANIM_PACK_CTOR_OOL
    soAnimCmdAddressPackArraySeparate(soArrayFixed<const acAnimCmdConv*>* addrs1,
                                      soArrayFixed<const acAnimCmdConv*>* addrs2,
                                      soArrayFixed<const acAnimCmdConv*>* addrs3);
#else
    soAnimCmdAddressPackArraySeparate(soArrayFixed<const acAnimCmdConv*>* addrs1,
                                      soArrayFixed<const acAnimCmdConv*>* addrs2,
                                      soArrayFixed<const acAnimCmdConv*>* addrs3) :
        m_addrArr1(addrs1), m_addrArr2(addrs2), m_addrArr3(addrs3) { }
#endif

#ifdef WN_EM_SIMPLE_UNIT
    virtual ~soAnimCmdAddressPackArraySeparate();
#else
    virtual ~soAnimCmdAddressPackArraySeparate() { }
#endif
};
static_assert(sizeof(soAnimCmdAddressPackArraySeparate) == 0x1C, "Class is the wrong size!");
#endif

class soAnimCmdControlUnit {
public:
    soAnimCmdInterpreter* m_animCmdInterpreter; // 0x0
    soAnimCmdAddressPackArraySeparate* m_animCmdAddressPackArraySeparate; // 0x4
    // The id/attribute fields that used to be listed here belong to soInstanceUnitFullProperty<soAnimCmdControlUnit> (0x10 bytes).
#ifdef IT_ANIM_CMD_CONTROL_UNIT_CTOR_OOL
    // BYTES: item.cpp emits the two-pointer constructor out of line.
    soAnimCmdControlUnit(soAnimCmdInterpreter* interpreter, soAnimCmdAddressPackArraySeparate* pack);
#endif
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    soAnimCmdAddressPackConv getAddressPack(s32 index) const __attribute__((never_inline));
#endif
};
static_assert(sizeof(soAnimCmdControlUnit) == 0x8, "Class is the wrong size!");

class soAnimCmdModule: public soNullable {
public:
#ifdef SO_NULL_UNIT
    soAnimCmdModule(bool isNull = false) : soNullable(isNull) { }
#endif
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    virtual s32 registInterpreter(soAnimCmdControlUnit& unit, const soAttributeFlag& attr); // 0x0C
    virtual void interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame); // 0x10
    virtual void interpretCmdAdjust(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame, float endFrame); // 0x14
    virtual void interpretCmd(s32 id, soModuleAccesser* moduleAccesser, float frame); // 0x18
    virtual void resetInterpreter(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser, s32 index, bool keepFrame, float frame); // 0x1C
    virtual void resetInterpreter(s32 id, soModuleAccesser* moduleAccesser, s32 index, float frame); // 0x20
    virtual void resetInterpreter(s32 id, const acAnimCmdConv* cmd, soModuleAccesser* moduleAccesser); // 0x24
    virtual void resetInterpreter(const soAttributeFlag& attr, const acAnimCmdConv* cmd, soModuleAccesser* moduleAccesser, bool runNow, u32 flag); // 0x28
    virtual void resetInterpreter(const soArray<soAnimCmdAddressPackConv>* packs, soModuleAccesser* moduleAccesser, const soAttributeFlag& attr); // 0x2C
    virtual bool isInterpreterAnimCmd(const soAttributeFlag& attr, s32 index); // 0x30
    virtual void stopInterpreter(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser); // 0x34
#ifdef SO_ANIM_CMD_MODULE_IMPL_CARVED
    // BYTES: the original vtable (lbl_27_data_8238) has a single slot between isInterpreterAnimCmd and isAnimCmdEnd,
    // and activate/deactivate follow the destructor. Opt-in for the carved unit, whose constructor stores the
    // secondary vtable addresses at 0x58 and 0x68.
    void skipNextMotionGroup(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser);
#else
    virtual void skipNextMotionGroup(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser); // 0x38
#endif
    virtual bool isAnimCmdEnd(s32 id); // 0x3C
    virtual float getAnimCmdFrame(s32 id); // 0x40
    virtual void getCmdAddressPack(soArray<soAnimCmdAddressPackConv>* outArr, s32 index, const soAttributeFlag& attr); // 0x44
    virtual void setAddressPackList(s32 id, soAnimCmdAddressPackArraySeparate* list); // 0x48
    virtual u32 getInterpreterNum(); // 0x4C
#ifdef SO_ANIM_CMD_MODULE_IMPL_CARVED
    virtual ~soAnimCmdModule(); // 0x50: the carved unit owns the out-of-line (weak) copy
#else
    virtual ~soAnimCmdModule() { } // 0x50
#endif
#ifdef SO_ANIM_CMD_MODULE_IMPL_CARVED
    virtual void activate(soModuleAccesser* moduleAccesser) = 0;
    virtual void deactivate(soModuleAccesser* moduleAccesser) = 0;
#endif
#else
#ifdef SO_ANIM_CMD_REGIST_GENERAL_FLAG
    // Opt-in for it_item.cpp. BYTES: the attribute that BaseItem's constructor passes is built and destroyed by the
    // out-of-line soGeneralFlag<s16> members (symbols __ct__16soGeneralFlag<s>Fs and __dt__16soGeneralFlag<s>Fv).
    virtual void registInterpreter(const soAnimCmdControlUnit& unit, const soGeneralFlag<s16>& attr);
#else
#ifdef SO_NULL_UNIT
    virtual int registInterpreter(const soAnimCmdControlUnit& unit, const soAttributeFlag& attr);
#else
    virtual void registInterpreter(const soAnimCmdControlUnit& unit, const soAttributeFlag& attr);
#endif
#endif
#ifdef SO_NULL_UNIT
    // The slots and signatures of soAnimCmdModuleNull (its table and the module map). Overloads share a name.
    // TODO: rename the numbered members of the other branch.
    virtual void interpretCmd(float frame, int group, soModuleAccesser* moduleAccesser);
    virtual void interpretCmdAdjust();
    virtual void interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame);
    virtual void resetInterpreter(int group);
    virtual void resetInterpreter(const soAttributeFlag& attr, void* animCmdTable, soModuleAccesser* moduleAccesser, int unk1, int unk2);
    virtual void resetInterpreter(float frame, int group, soModuleAccesser* moduleAccesser, u32 unk);
    virtual void resetInterpreter();
    virtual void resetInterpreter(int group, void* animCmdTable, soModuleAccesser* moduleAccesser);
    virtual bool isInterpreterAnimCmd(int group);
#else
    // HYPOTHESIS: signature from soStatusModuleImpl (frame 0 or 1 with an attribute mask of the command groups to run).
    virtual void interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame);
    virtual void interpretCmdAdjust();
#ifdef SO_ANIM_CMD_INTERPRET_CMD1_FRAME_LAST
    // The frame is the last parameter: every unscheduled caller (the sora_enemy REL: Enemy::activate, the AI module and
    // the AI units) loads the group and the accesser before the frame constant, with the frame's address register
    // after the integer argument registers. The argument registers (r4, r5, f1) are the same either way, so the
    // scheduled DOL callers (BaseItem) match with both orders. Opt-in until those callers are checked too.
    virtual void interpretCmd1(int group, soModuleAccesser* moduleAccesser, float frame);
#else
    // HYPOTHESIS: parameters read off BaseItem::requestAnimEvent (a frame count, the command group and the accesser).
    virtual void interpretCmd1(float frame, int group, soModuleAccesser* moduleAccesser);
#endif
    virtual void resetInterpreter1();
#ifdef SO_ANIM_CMD_RESET_INTERPRETER2_FRAME_LAST
    // The frame is the last parameter here too: the Paratroopa's tread handler (sora_enemy) loads it after the integer
    // arguments. Opt-in for the enemy units, like interpretCmd1's order above.
#define SO_ANIM_CMD_RESET_INTERPRETER2_FRAME_LAST_DECLARED 1
    virtual void resetInterpreter2(int group, soModuleAccesser* moduleAccesser, u32 unk, float frame);
#else
    virtual void resetInterpreter2(float frame, int group, soModuleAccesser* moduleAccesser, u32 unk);
#endif
    // HYPOTHESIS: parameters from Enemy::activate, which hands group 0 the anim cmd table of its parameters (constant
    // 0xA810), runs it once with interpretCmd1 and resets the group with NULL.
    virtual void resetInterpreter3(int group, void* animCmdTable, soModuleAccesser* moduleAccesser);
    // HYPOTHESIS: signature from soStatusModuleImpl, which runs a status's pre-check anim cmd table through it.
    virtual void resetInterpreter4(const soAttributeFlag& attr, void* animCmdTable, soModuleAccesser* moduleAccesser, int unk1, int unk2);
    virtual void isInterpreterAnimCmd();
#endif
    virtual void skipNextMotionGroup();
    virtual bool isAnimCmdEnd();
#ifdef SO_ANIM_CMD_GET_FRAME_TAKES_INDEX
    // BYTES: soEffectModuleImpl::isEndCommon tail-calls this with the stored group in r4 and returns r3 unchanged.
    virtual bool getAnimCmdFrame(int group);
#else
#ifdef SO_NULL_UNIT
    virtual float getAnimCmdFrame();
#else
    virtual int getAnimCmdFrame();
#endif
#endif
    virtual void getCmdAddressPack();
#ifdef SO_ANIM_CMD_ADDRESS_PACK_ARGS
    // BYTES: soLinkModuleImpl::getCmdAddressPackParents forwards the address pack, the motion kind and an out id list
    // through the slot after getCmdAddressPack. Off by default so other units keep the no-argument declaration.
    virtual void setAddressPackList(soArray<soAnimCmdAddressPack>* pack, int motionKind, short* ids);
#else
    virtual void setAddressPackList();
#endif
#if defined(WN_EM_SIMPLE_UNIT) || defined(WN_KIRBY_PIKMIN_UNIT) || defined(SO_ANIM_CMD_UNK44_ARGS)
    virtual void unk44(s32, void*);
#elif !defined(SO_NULL_UNIT)
    virtual void unk44(); // HYPOTHESIS: unnamed slot; the article initialize reads the interpreter count one slot later (0x48)
#endif
    virtual int getInterpreterNum();
#if defined(FT_MODULE_BUILDER) || defined(SO_NULL_UNIT)
    virtual ~soAnimCmdModule() { }
#else
    virtual ~soAnimCmdModule();
#endif
    virtual void activate(soModuleAccesser*);
    virtual void deactivate(soModuleAccesser*);
#endif
};

namespace soAnimCmdControlUnitKind {
    enum Kind {
        ActionMain,
        SubactionMain,
        SubactionGfx,
        SubactionSfx,
        SubactionOther,
        AltSubactionMain,
        AltSubactionGfx,
        AltSubactionSfx,
        AltSubactionOther,
        InfiniteLoop,
        ActionHidden,
        Count,
    };
}

class soAnimCmdModuleImpl:
    public soAnimCmdModule,
    public soStatusEventObserver,
    public soAnimCmdEventObserver
{
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(SO_ANIM_CMD_MODULE_IMPL_CARVED) || defined(IT_ITEM_OBSERVER_CTORS)
public:
    soAnimCmdModuleImpl(short unitId, void* controlUnits);
#endif
#ifdef FT_MODULE_BUILDER
public:
    // MATCH-ONLY: the vtable lives in sora_melee; a non-inline override (key function) keeps this TU from emitting a copy.
#ifdef SO_NULL_UNIT
    virtual int registInterpreter(const soAnimCmdControlUnit& unit, const soAttributeFlag& attr);
#else
    virtual void registInterpreter(const soAnimCmdControlUnit& unit, const soAttributeFlag& attr);
#endif
    virtual ~soAnimCmdModuleImpl() { }
private:
#endif
public:
#ifdef SO_ANIM_CMD_EVENT_OBSERVER_PURE
    // The observer's slots are pure in such a unit (so/anim/so_anim_cmd_event_presenter.h): the overrides.
    virtual bool isObserv(char group);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
#endif
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    soAnimCmdControlUnit* getControlUnit(s32 id) {
        s32 idx = m_animCmdThreads->getIndex(id);
        if (idx < 0) {
            return nullptr;
        }
        return &m_animCmdThreads->atIndexFast(idx);
    }
    virtual s32 registInterpreter(soAnimCmdControlUnit& unit, const soAttributeFlag& attr);
    virtual void interpretCmdAdjust(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame, float endFrame);
    virtual void interpretCmd(s32 id, soModuleAccesser* moduleAccesser, float frame);
    virtual void resetInterpreter(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser, s32 index, bool keepFrame, float frame);
    virtual void resetInterpreter(s32 id, soModuleAccesser* moduleAccesser, s32 index, float frame);
    virtual void resetInterpreter(s32 id, const acAnimCmdConv* cmd, soModuleAccesser* moduleAccesser);
    virtual void resetInterpreter(const soAttributeFlag& attr, const acAnimCmdConv* cmd, soModuleAccesser* moduleAccesser, bool runNow, u32 flag);
    virtual void resetInterpreter(const soArray<soAnimCmdAddressPackConv>* packs, soModuleAccesser* moduleAccesser, const soAttributeFlag& attr);
    virtual bool isInterpreterAnimCmd(const soAttributeFlag& attr, s32 index);
    virtual void stopInterpreter(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser);
#ifdef SO_ANIM_CMD_MODULE_IMPL_CARVED
    void skipNextMotionGroup(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser);
#else
    virtual void skipNextMotionGroup(const soAttributeFlag& attr, soModuleAccesser* moduleAccesser);
#endif
    virtual bool isAnimCmdEnd(s32 id);
    virtual float getAnimCmdFrame(s32 id);
    virtual void getCmdAddressPack(soArray<soAnimCmdAddressPackConv>* outArr, s32 index, const soAttributeFlag& attr);
    virtual void setAddressPackList(s32 id, soAnimCmdAddressPackArraySeparate* list);
    virtual u32 getInterpreterNum();
#ifdef SO_ANIM_CMD_MODULE_IMPL_CARVED
    // Gated: the interpreter-wide helpers sit in separate text ranges of the original unit.
    virtual void interpretCmd(soModuleAccesser* moduleAccesser, const soAttributeFlag& attr, float frame);
    virtual void activate(soModuleAccesser* moduleAccesser);
    virtual void deactivate(soModuleAccesser* moduleAccesser);
    void stopInterpreterAll(soModuleAccesser* moduleAccesser);
#endif
    virtual ~soAnimCmdModuleImpl();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool isObserv(char group);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
    soInstanceManagerFullProperty<soAnimCmdControlUnit>* m_animCmdThreads; // 0x20
#else
    soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, soAnimCmdControlUnitKind::Count>* m_animCmdThreads; // 0x20
#endif
};
static_assert(sizeof(soAnimCmdModuleImpl) == 0x24, "Class is the wrong size!");

/* TODO: soAnimCmdModuleNull */

#pragma once

// soAnimCmdModuleBuilder<soAnimCmdModuleBuildConfig<11, soAnimCmdModuleImpl>> (0xF4 bytes): ctor / dtor in the REL.
//   soAnimCmdModuleBuilder(s16 unitId); the soAnimCmdModuleImpl is at +0, its soInstanceManagerFullPropertyVector at +0x24.
// ftAnimCmdModuleSubBuilder<ftAnimCmdModuleSubBuildConfig<289, 501>> (0x15EC bytes in the module accesser builder after the
// 0x10-byte soArrayContractibleTable<const soStatusData>): eleven soAnimCmdControlUnitBuilder<...> members (one per
// anim cmd thread kind: the disguise unit, units 1-8, the uniq unit 9 and unit 10), built in the ftModuleAccesserBuilder
// constructor.

#include <ft/builder/ft_dol_types.h>
#include <ft/builder/ft_builder_status.h>
#include <ft/ft_fighter_build_data.h>
#include <ac/ac_cmd_interpreter.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/so_instance_manager.h>
#include <so/so_module_accesser.h>
#include <types.h>

#include <ft/builder/ft_dol_instances.h>

typedef const acAnimCmdConv* acAnimCmdConvPtr;
#ifndef WN_MARIO_FIREBALL_UNIT
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soAnimCmdControlUnit>, 11);
FT_DOL_ARRAY_VECTOR(acAnimCmdConvPtr, 289);
FT_DOL_ARRAY_VECTOR(acAnimCmdConvPtr, 288);
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 8);
#ifdef FT_SZEROSUIT_ARTICLE_DTORS
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 1);
#endif
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 10);

// MATCH-ONLY: the constructor of this instance manager (and its vtable) are in sora_melee; only the destructor is
// emitted in the REL. Explicit specialization with the members declared but not defined.
template <>
class soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11> : public soInstanceManagerFullProperty<soAnimCmdControlUnit> {
    soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 11> m_arrayVector; // 0x10
    bool m_unk1;
public:
    soInstanceManagerFullPropertyVector(bool p1);
    ~soInstanceManagerFullPropertyVector() { }
    virtual soAnimCmdControlUnit& at(s32 id);
    virtual soAnimCmdControlUnit& atIndex(s32 idx);
    virtual s32 getId(s32 idx);
    virtual u32 size() const;
    virtual bool isContain(s32 id) const;
    virtual void erase(s32 id);
    virtual void clear();
    virtual void set(const soAnimCmdControlUnit& elm, s32 id);
    virtual s32 add(soAnimCmdControlUnit& elm, s32 id, soAttributeFlag attr, s16 p4);
    virtual u32 capacity();
    virtual soAnimCmdControlUnit& atIndexFast(s32 idx);
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 idx);
    virtual s32 getIndex(s32 id) const;
    virtual void getAttributeArray(soAttributeFlag targetAttr, soArray<soAnimCmdControlUnit*>& arr);
    virtual soAttributeFlag getAttribute(s32 id) const;
    virtual void getPriorityArray(soArray<soAnimCmdControlUnit*>& arr);
};
static_assert(sizeof(soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11>) == 0xD0, "Class is wrong size!");

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN
// BYTES: a unit whose original calls sora_melee's copy of the table assignment and emits none of its own (the Pikmin
// article, Dedede follower's activate).
#define FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T) soArrayContractibleTable& operator=(const soArrayContractibleTable& other);
#else
#define FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T)
#endif
// MATCH-ONLY: soArrayContractibleTable<T> instances whose constructor and destructor are in sora_melee.
#define FT_DOL_CONTRACTIBLE_TABLE(T)                                                           \
    template <>                                                                                \
    class soArrayContractibleTable<T> : public soArrayContractible<T>,                         \
                                        public soConnectable<soArrayContractibleTable<T> > {   \
        T* m_elements;                                                                         \
        s32 m_size;                                                                            \
    public:                                                                                    \
        soArrayContractibleTable();                                                                    soArrayContractibleTable(T* elements, s32 size);                                       \
        FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T)                                                    \
        virtual ~soArrayContractibleTable();                                                   \
        virtual T& at(s32 index);                                                              \
        virtual const T& at(s32 index) const;                                                  \
        virtual void shift();                                                                  \
        virtual void pop();                                                                    \
        virtual void clear();                                                                  \
        virtual s32 size() const;                                                              \
        virtual bool isNull() const;                                                           \
    };                                                                                         \
    static_assert(sizeof(soArrayContractibleTable<T>) == 0x10, "Class is wrong size!")

FT_DOL_CONTRACTIBLE_TABLE(acAnimCmdConvPtr);

// MATCH-ONLY: the null array (constructor, destructor in sora_melee) behind the REL-local singleton below.
template <>
class soArrayNull<const acAnimCmdConv*> : public soArray<const acAnimCmdConv*> {
public:
#ifdef FT_ANIMCMD_ARRAY_NULL_INLINE_CTOR
    // The unit whose original inlines the constructor (it only stores the vtable pointer) defines the macro.
    soArrayNull() { }
#else
    soArrayNull();
#endif
    virtual ~soArrayNull();
    virtual bool isNull() const;
    virtual const acAnimCmdConv*& at(s32 index);
    virtual const acAnimCmdConv* const& at(s32 index) const;
    virtual s32 size() const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual void unshift(const acAnimCmdConv* const&);
    virtual void push(const acAnimCmdConv* const&);
    virtual void insert(s32, const acAnimCmdConv* const&);
    virtual void erase(s32);
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual void set(s32 startingIndex, const acAnimCmdConv* const& element, s32 numIndicesToSet);
};
#endif

// Null objects of sora_melee used as the unused slots of the address packs.
#include <so/so_singleton_concrete.h>

template <typename T>
class soSingletonHolder {
public:
    static T* getInstance() {
        static T instance;
        return &instance;
    }
};

// The shared null array of an element type.
// BYTES: a function template. MWCC instantiates the function templates a constructor reaches after the constructor itself,
// last one first, and a singleton's destructor record is created when its getInstance is instantiated: the Pit bow's
// native .bss has the u32 record of the motion builder before the partial animation record, although the partial
// animation array is fetched first.
template <typename T>
inline soArrayNull<T>* soGetArrayNull() {
    return soSingletonHolder<soArrayNull<T> >::getInstance();
}

// soArrayUtility::pushRange
class soArrayUtility {
public:
    template <typename T>
#ifdef FT_LINK_ORDER
    static void pushRange(soArray<T>* array, const T* src, s32 count) __attribute__((never_inline));
#else
    static void pushRange(soArray<T>* array, const T* src, s32 count);
#endif
};

// Header specialization must have inline linkage when shared by status units.
// MATCH-ONLY: never inlined in the original build. The Pokemon Trainer's unit expands it in the disguise builder.
#ifndef FT_POKETRAINER_DISGUISE_PUSH_RANGE
#pragma dont_inline on
#endif
#ifdef FT_LINK_ORDER
template <typename T>
void soArrayUtility::pushRange(soArray<T>* array, const T* src, s32 count) {
    if (src == 0 || count <= 0)
        return;
    for (s32 i = 0; i < count; i++) {
        array->push(src[i]);
    }
}
#else
template <>
inline void soArrayUtility::pushRange<acAnimCmdConvPtr>(soArray<acAnimCmdConvPtr>* array, const acAnimCmdConvPtr* src, s32 count) {
    if (src == 0 || count <= 0)
        return;
    for (s32 i = 0; i < count; i++) {
        array->push(src[i]);
    }
}
#endif
#pragma dont_inline off

// soArraySelectHolder: see ft_builder_status.h

typedef soSingletonHolder<soArrayNull<const acAnimCmdConv*> > soAnimCmdNullArrayHolder;

// HYPOTHESIS: first members of the control unit builders are held by a wrapper whose inline destructor keeps the
// null check of `this` (seen in the unit destructors).
template <class T>
class soAnimCmdFirstMember {
public:
    T m_member;
    template <class P>
    soAnimCmdFirstMember(P elements, s32 size) : m_member(elements, size) { }
    soAnimCmdFirstMember(s32 size) : m_member(size) { }
    ~soAnimCmdFirstMember() { }
};

#ifdef WN_ANIMCMD_RESET_MODE_BOX
// BYTES: in the Mario fireball's animation command sub builder each reset-mode temporary takes a word-aligned slot below
// the constructor's own locals (the original frame is 16 bytes larger), which a one-byte struct gives and a plain byte
// does not. HYPOTHESIS: the original passes a small reset-mode structure.
struct ftResetModeBox {
    u8 value;
};
inline const u8* ftAddressOf(u8 value) {
    ftResetModeBox box;
    box.value = value;
    return &box.value;
}
#else
// MATCH-ONLY: address of a temporary that lives in the frame of the (inlined) caller.
inline const u8* ftAddressOf(u8 value) {
    return &value;
}
#endif

// The interpreter takes every stack as the eight-entry vector type (HYPOTHESIS: an abstract array in the original).
template <class S>
inline soArrayVector<acCmdInterpreterStackData, 8>* ftInterpreterStack(S* stack) {
    return (soArrayVector<acCmdInterpreterStackData, 8>*)stack;
}
#ifdef WN_ANIMCMD_STACK_PTR_INLINE_CAST
// BYTES (opt-in, Samus's grapple beam): the interpreter stack of a unit whose capacity is not 8, converted to the
// interpreter's stack type through an inline function. The plain cast (WN_ANIMCMD_STACK_PTR_CAST) gives the same
// instructions with the saved registers r24/r25 rotated in threads 2, 3 and the uniq thread; one more inline level creates
// the pointer's temporary before the other constructor arguments.
// HYPOTHESIS: the original interpreter takes the abstract array and this is its conversion.
inline soArrayVector<acCmdInterpreterStackData, 8>* ftAnimCmdStackCast(soArray<acCmdInterpreterStackData>* stack) {
    return (soArrayVector<acCmdInterpreterStackData, 8>*)stack;
}
#endif

// The manage id is read through the soEventManager part of the event manage module.
inline s16 ftGetManageId(const soModuleAccesser* acc) {
    soEventManager& manager = acc->getEventManageModule();
    return manager.getManageId();
}

////////////////////////////////////////
// soAnimCmdModuleBuilder
////////////////////////////////////////

template <u32 N, typename T>
class soAnimCmdModuleBuildConfig {
public:
    typedef T ModuleType;
    enum { ControlUnitNum = N };
};

template <typename BC>
class soAnimCmdModuleBuilder {
    typename BC::ModuleType m_module; // +0
    soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, BC::ControlUnitNum> m_controlUnits; // +0x24
public:
#ifdef WN_SIMPLE_UNIT
    ~soAnimCmdModuleBuilder() __attribute__((never_inline)) { }
#else
    ~soAnimCmdModuleBuilder() { }
#endif
    soAnimCmdModuleBuilder(s16 unitId)
#ifdef WN_SIMPLE_UNIT
        __attribute__((never_inline))
#endif
        : m_module(unitId, &m_controlUnits), m_controlUnits(false) { }
    typename BC::ModuleType* getModule() { return &m_module; }
};

////////////////////////////////////////
// soAnimCmdControlUnitBuilder
////////////////////////////////////////

// Id: thread kind, Attr: soAttributeFlag mask the unit is registered with, Cap: capacity of the command table.
template <int Id, int Attr, int Cap, int Unk0, int Unk1, int Mode, int Unk2, int StackCap>
class soAnimCmdControlUnitBuildConfig {
public:
    enum { UnitId = Id, AttrMask = Attr, Capacity = Cap, InterpMode = Mode, StackCapacity = StackCap };
};

template <class BC>
class soAnimCmdControlUnitBuilder {
    typedef soArrayContractibleTable<const acAnimCmdConv*> TableT;
    typedef soArrayVector<acCmdInterpreterStackData, BC::StackCapacity> StackT;
#ifdef WN_EM_SIMPLE_UNIT
    // BYTES: the enabled threads leave the first word unused. The stack, the null address pack and the interpreter follow.
    u32 unk0;
#else
#ifdef SO_JOSTLE_MODULE_SET_REFER_ARG // the Ice Climbers' fighter builder replaces the tables itself (setAnimCmdData)
public:
#endif
    soAnimCmdFirstMember<TableT> m_table;                                                                   // +0
    u32 unk10;                                                                                              // +0x10
#endif
    soArraySelectHolder<1, StackT, soSingletonHolder<soArrayNull<acCmdInterpreterStackData> > > m_stack;   // +0x14
    soAnimCmdAddressPackArraySeparate m_pack;                                                               // +0xC0
    soAnimCmdInterpreter m_interpreter;                                                                     // +0xDC
public:
    soAnimCmdControlUnitBuilder(soModuleAccesser* acc, void* data0, void* data1, void* data2
#ifdef WN_ANIMCMD_UNIT_FLOAT_ARG
                                ,
                                float step = 1.0f
#endif
                                )
#ifdef WN_ANIMCMD_UNIT_CTOR_OUTLINE
        __attribute__((never_inline))
#endif
        :
#ifdef WN_EM_SIMPLE_UNIT
        m_stack(),
        m_pack((soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance,
               (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance,
               (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),
#else
        m_table((const acAnimCmdConv**)data0, BC::Capacity),
        m_stack(),
        m_pack(&m_table.m_member, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),
#endif
        m_interpreter(ftGetManageId(acc),
#ifdef WN_ANIMCMD_STACK_PTR
                      // BYTES: the stack through the holder's accessor; the original computes it before the manage ID
                      // call and keeps it in a saved register (the cast form below is recomputed after the call).
#if defined(WN_ANIMCMD_STACK_PTR_INLINE_CAST)
                      ftAnimCmdStackCast(m_stack.get()),
#elif defined(WN_ANIMCMD_STACK_PTR_CAST)
                      // BYTES: units whose stack capacity is not 8 (the Samus grapple beam: 2) pass the pointer cast to the interpreter's type.
                      (soArrayVector<acCmdInterpreterStackData, 8>*)m_stack.get(),
#else
                      ftInterpreterStack(m_stack.get()),
#endif
#else
                      (soArrayVector<acCmdInterpreterStackData, 8>*)&m_stack.m_array,
#endif
                      BC::UnitId, BC::InterpMode,
#ifdef WN_ANIMCMD_UNIT_FLOAT_ARG
                      step,
#else
                      1.0f,
#endif
                      ftAddressOf((u8)0)) {
#ifdef WN_EM_SIMPLE_UNIT
        (void)data0;
        (void)data1;
        (void)data2;
#endif
        soAttributeFlag attr(BC::AttrMask);
        soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
    // MATCH-ONLY: MWCC needs an explicit definition for selected weak instantiations.
#ifdef FT_ANIMCMD_UNIT_DTOR_OUTLINE
    ~soAnimCmdControlUnitBuilder();
#else
    ~soAnimCmdControlUnitBuilder() { }
#endif
};

// Unit 9: no command table / address pack of its own (uses the null pack), a deeper interpreter stack.
template <int Id, int StackCap>
class soAnimCmdControlUnitBuildConfigUniq {
public:
    enum { UnitId = Id, StackCapacity = StackCap };
};

template <class BC>
class soAnimCmdControlUnitBuilderUniq {
    soAnimCmdInterpreter m_interpreter;                                                                     // +0
    soArraySelectHolder<1, soArrayVector<acCmdInterpreterStackData, BC::StackCapacity>, soSingletonHolder<soArrayNull<acCmdInterpreterStackData> > > m_stack; // +0x50
public:
    soAnimCmdControlUnitBuilderUniq(soModuleAccesser* acc
#ifdef WN_ANIMCMD_UNIT_FLOAT_ARG
                                    ,
                                    void* = 0, void* = 0, void* = 0, float = 1.0f
#endif
                                    )
#ifdef WN_ANIMCMD_UNIT_CTOR_OUTLINE
        __attribute__((never_inline))
#endif
        :
        m_interpreter(ftGetManageId(acc), (soArrayVector<acCmdInterpreterStackData, 8>*)&m_stack.m_array, BC::UnitId, 1, 1.0f, ftAddressOf((u8)1)),
        m_stack() {
        soAttributeFlag attr(4);
        soAnimCmdControlUnit unit;
        unit.m_animCmdInterpreter = &m_interpreter;
        unit.m_animCmdAddressPackArraySeparate = (soAnimCmdAddressPackArraySeparate*)&soSingletonConcrete<soArrayFixedNull<soAnimCmdAddressPackConv> >::ms_instance;
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
#if defined(FT_ANIMCMD_UNIT_DTOR_OUTLINE) || defined(FT_ANIMCMD_UNIQ_DTOR_OUTLINE)
    ~soAnimCmdControlUnitBuilderUniq();
#endif
};

// Unit 0: the two disguise lists (Cap entries each) instead of a command table.
template <int Id, int Attr, int Cap, int Cap2, int Unk1, int Mode, int Unk2, int StackCap>
class soAnimCmdControlUnitBuildConfigDisguise {
public:
    enum { UnitId = Id, AttrMask = Attr, Capacity = Cap, InterpMode = Mode, StackCapacity = StackCap };
};

struct soAnimCmdDisguiseListEntry {
    s32 index;
    const acAnimCmdConv* value;
};

template <class BC>
class soAnimCmdControlUnitBuilderDisguise {
    typedef soArrayVector<const acAnimCmdConv*, BC::Capacity> ListT;
    typedef soArrayVector<acCmdInterpreterStackData, BC::StackCapacity> StackT;
    soAnimCmdFirstMember<ListT> m_list0;                                                                     // +0
    soArraySelectHolder<1, ListT, soAnimCmdNullArrayHolder> m_list1;                                         // +0x490
    u32 unk920;                                                                                              // +0x920
    soArraySelectHolder<1, StackT, soSingletonHolder<soArrayNull<acCmdInterpreterStackData> > > m_stack;    // +0x924
    soAnimCmdAddressPackArraySeparate m_pack;                                                                // +0x9D0
    soAnimCmdInterpreter m_interpreter;                                                                      // +0x9EC
public:
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
    void pushRange(int index, const acAnimCmdConv* const* commands, s32 count) __attribute__((never_inline));
#endif
    soArray<const acAnimCmdConv*>* getEntryList(int index) {
        switch (index) {
        case 0:
            return &m_list0.m_member;
        case 1:
            return &m_list1.m_array;
        case 2:
            return soAnimCmdNullArrayHolder::getInstance();
        default:
            return soAnimCmdNullArrayHolder::getInstance();
        }
    }

#ifdef FT_LINK_ORDER
    // BYTES, link order: one inline level between the constructor and soArrayUtility::pushRange, whose weak copy follows the
    // null array's getInstance.
    static void pushEntries(soArray<const acAnimCmdConv*>* entries, const acAnimCmdConv* const* commands, s32 count) {
        soArrayUtility::pushRange<const acAnimCmdConv*>(entries, commands, count);
    }
#endif

    void setupDisguiseList(int index, soAnimCmdDisguiseListEntry* list)
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
        __attribute__((never_inline))
#endif
    {
        soArray<const acAnimCmdConv*>* entries = getEntryList(index);
        if (entries->isNull() != true && list != nullptr) {
            for (s32 i = 0;; i++) {
                if (i >= entries->capacity())
                    break;
                if (list[i].index < 0)
                    break;
                const acAnimCmdConv* conv = list[i].value;
                entries->at(list[i].index) = conv;
            }
        }
    }

#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
    // The Pokemon Trainer's unit builds every thread through a call with the three command tables and the playback rate.
    soAnimCmdControlUnitBuilderDisguise(soModuleAccesser* acc, const acAnimCmdConv* const* data0, const acAnimCmdConv* const* data1,
                                        const acAnimCmdConv* const* data2, float step = 1.0f) __attribute__((never_inline)) :
        m_list0(0),
        m_list1(),
        m_stack(),
        m_pack(&m_list0.m_member, &m_list1.m_array, soAnimCmdNullArrayHolder::getInstance()),
        m_interpreter(ftGetManageId(acc), ftInterpreterStack(m_stack.get()), BC::UnitId, BC::InterpMode, step, ftAddressOf((u8)0)) {
        soArrayUtility::pushRange<const acAnimCmdConv*>(&m_list0.m_member, data0, BC::Capacity);
        soArrayUtility::pushRange<const acAnimCmdConv*>(m_list1.get(), data1, BC::Capacity);
        soArrayUtility::pushRange<const acAnimCmdConv*>(soAnimCmdNullArrayHolder::getInstance(), data2, 0);
        soAttributeFlag attr(BC::AttrMask);
        soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
#else
    soAnimCmdControlUnitBuilderDisguise(soModuleAccesser* acc) :
        m_list0(0),
        m_list1(),
        m_stack(),
        m_pack(&m_list0.m_member, &m_list1.m_array, soAnimCmdNullArrayHolder::getInstance()),
        m_interpreter(ftGetManageId(acc), (soArrayVector<acCmdInterpreterStackData, 8>*)&m_stack.m_array, BC::UnitId, BC::InterpMode, 1.0f, ftAddressOf((u8)0)) {
#ifdef FT_LINK_ORDER
        pushEntries(&m_list0.m_member, (const acAnimCmdConv* const*)0, BC::Capacity);
        pushEntries(&m_list1.m_array, (const acAnimCmdConv* const*)0, BC::Capacity);
        pushEntries(soAnimCmdNullArrayHolder::getInstance(), (const acAnimCmdConv* const*)0, 0);
#else
        soArrayUtility::pushRange<const acAnimCmdConv*>(&m_list0.m_member, (const acAnimCmdConv* const*)0, BC::Capacity);
        soArrayUtility::pushRange<const acAnimCmdConv*>(&m_list1.m_array, (const acAnimCmdConv* const*)0, BC::Capacity);
        soArrayUtility::pushRange<const acAnimCmdConv*>(soAnimCmdNullArrayHolder::getInstance(), (const acAnimCmdConv* const*)0, 0);
#endif
        soAttributeFlag attr(BC::AttrMask);
        soAnimCmdControlUnit unit = { &m_interpreter, &m_pack };
        acc->getAnimCmdModule().registInterpreter(unit, attr);
    }
#endif
};

////////////////////////////////////////
// ftAnimCmdModuleSubBuilder
////////////////////////////////////////

#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
template <class BC>
void soAnimCmdControlUnitBuilderDisguise<BC>::pushRange(int index, const acAnimCmdConv* const* commands, s32 count) {
    soArray<const acAnimCmdConv*>* entries = getEntryList(index);
    if (commands != NULL && count > 0) {
        for (s32 i = 0; i < count; ++commands, ++i) {
            entries->push(*commands);
        }
    }
}
#endif

template <u32 NodeNum, u32 CmdNum>
class ftAnimCmdModuleSubBuildConfig {
public:
    typedef soAnimCmdControlUnitBuildConfigDisguise<0, 1, NodeNum, NodeNum, 0, 1, 0, 8> Unit0Config;
    typedef soAnimCmdControlUnitBuildConfig<1, 2, CmdNum, 0, 0, 1, 0, 8> Unit1Config;
    typedef soAnimCmdControlUnitBuildConfig<2, 64, CmdNum, 0, 0, 1, 0, 8> Unit2Config;
    typedef soAnimCmdControlUnitBuildConfig<3, 64, CmdNum, 0, 0, 1, 0, 8> Unit3Config;
    typedef soAnimCmdControlUnitBuildConfig<4, 2, CmdNum, 0, 0, 1, 0, 8> Unit4Config;
    typedef soAnimCmdControlUnitBuildConfig<5, 32, CmdNum, 0, 0, 1, 0, 8> Unit5Config;
    typedef soAnimCmdControlUnitBuildConfig<6, 128, CmdNum, 0, 0, 1, 0, 8> Unit6Config;
    typedef soAnimCmdControlUnitBuildConfig<7, 128, CmdNum, 0, 0, 1, 0, 8> Unit7Config;
    typedef soAnimCmdControlUnitBuildConfig<8, 32, CmdNum, 0, 0, 1, 0, 8> Unit8Config;
    typedef soAnimCmdControlUnitBuildConfigUniq<9, 10> Unit9Config;
    typedef soAnimCmdControlUnitBuildConfig<10, 16, 41, 0, 0, 1, 0, 8> Unit10Config;
};

template <typename BC>
class ftAnimCmdModuleSubBuilder {
public:
    soAnimCmdControlUnitBuilderDisguise<typename BC::Unit0Config> m_unit0; // +0
#ifndef SO_JOSTLE_MODULE_SET_REFER_ARG // the Ice Climbers' fighter builder reaches the units itself (setAnimCmdData)
private:
#endif
    soAnimCmdControlUnitBuilder<typename BC::Unit1Config> m_unit1;
    soAnimCmdControlUnitBuilder<typename BC::Unit2Config> m_unit2;
    soAnimCmdControlUnitBuilder<typename BC::Unit3Config> m_unit3;
    soAnimCmdControlUnitBuilder<typename BC::Unit4Config> m_unit4;
    soAnimCmdControlUnitBuilder<typename BC::Unit5Config> m_unit5;
    soAnimCmdControlUnitBuilder<typename BC::Unit6Config> m_unit6;
    soAnimCmdControlUnitBuilder<typename BC::Unit7Config> m_unit7;
    soAnimCmdControlUnitBuilder<typename BC::Unit8Config> m_unit8;
    soAnimCmdControlUnitBuilderUniq<typename BC::Unit9Config> m_unit9;
    soAnimCmdControlUnitBuilder<typename BC::Unit10Config> m_unit10;
public:
    ftAnimCmdModuleSubBuilder(soModuleAccesser* acc, const ftFighterBuildData& fbd, int commonCount, int uniqueCount) :
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
        m_unit0(acc, 0, 0, 0),
#else
        m_unit0(acc),
#endif
        m_unit1(acc, fbd.getAnimCmdData(1, 0), fbd.getAnimCmdData(1, 1), fbd.getAnimCmdData(1, 2)), m_unit2(acc, fbd.getAnimCmdData(2, 0), fbd.getAnimCmdData(2, 1), fbd.getAnimCmdData(2, 2)), m_unit3(acc, fbd.getAnimCmdData(3, 0), fbd.getAnimCmdData(3, 1), fbd.getAnimCmdData(3, 2)), m_unit4(acc, fbd.getAnimCmdData(4, 0), fbd.getAnimCmdData(4, 1), fbd.getAnimCmdData(4, 2)),
        m_unit5(acc, fbd.getAnimCmdData(5, 0), fbd.getAnimCmdData(5, 1), fbd.getAnimCmdData(5, 2)), m_unit6(acc, fbd.getAnimCmdData(6, 0), fbd.getAnimCmdData(6, 1), fbd.getAnimCmdData(6, 2)), m_unit7(acc, fbd.getAnimCmdData(7, 0), fbd.getAnimCmdData(7, 1), fbd.getAnimCmdData(7, 2)), m_unit8(acc, fbd.getAnimCmdData(8, 0), fbd.getAnimCmdData(8, 1), fbd.getAnimCmdData(8, 2)), m_unit9(acc), m_unit10(acc, fbd.getAnimCmdData(10, 0), fbd.getAnimCmdData(10, 1), fbd.getAnimCmdData(10, 2)) {
        setupDisguiseUnit(fbd, commonCount, uniqueCount);
    }
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
    ~ftAnimCmdModuleSubBuilder() __attribute__((never_inline)) { } // BYTES: the fighter builder's destructor calls it
#else
    ~ftAnimCmdModuleSubBuilder() { }
#endif
    soAnimCmdControlUnitBuilderDisguise<typename BC::Unit0Config>* getDisguiseUnit() { return &m_unit0; }

    // Fills unit 0 (common entries, then the unique ones) and its disguise lists from the fighter data.
    void setupDisguiseUnit(const ftFighterBuildData& fbd, int commonCount, int uniqueCount) {
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
        m_unit0.pushRange(0, (const acAnimCmdConv* const*)fbd.getAnimCmdData(0, 0), commonCount);
        m_unit0.pushRange(1, (const acAnimCmdConv* const*)fbd.getAnimCmdData(0, 1), commonCount);
        m_unit0.pushRange(0, (const acAnimCmdConv* const*)fbd.getFtData()->uniqActionEntryScripts, uniqueCount);
        m_unit0.pushRange(1, (const acAnimCmdConv* const*)fbd.getFtData()->uniqActionExitScripts, uniqueCount);
#else
        const acAnimCmdConv* const* cmds00 = (const acAnimCmdConv* const*)fbd.getAnimCmdData(0, 0);
        soArrayUtility::pushRange<const acAnimCmdConv*>(m_unit0.getEntryList(0), cmds00, commonCount);
        const acAnimCmdConv* const* cmds01 = (const acAnimCmdConv* const*)fbd.getAnimCmdData(0, 1);
        soArrayUtility::pushRange<const acAnimCmdConv*>(m_unit0.getEntryList(1), cmds01, commonCount);
        const acAnimCmdConv* const* cmds0F = (const acAnimCmdConv* const*)fbd.getFtData()->uniqActionEntryScripts;
        soArrayUtility::pushRange<const acAnimCmdConv*>(m_unit0.getEntryList(0), cmds0F, uniqueCount);
        const acAnimCmdConv* const* cmds1F = (const acAnimCmdConv* const*)fbd.getFtData()->uniqActionExitScripts;
        soArrayUtility::pushRange<const acAnimCmdConv*>(m_unit0.getEntryList(1), cmds1F, uniqueCount);
#endif
        m_unit0.setupDisguiseList(0, (soAnimCmdDisguiseListEntry*)fbd.getAnimCmdDisguiseList(false, 0));
        m_unit0.setupDisguiseList(1, (soAnimCmdDisguiseListEntry*)fbd.getAnimCmdDisguiseList(false, 1));
    }
};

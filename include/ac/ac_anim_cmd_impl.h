#pragma once

#include <StaticAssert.h>
#include <so/so_array.h>
#include <so/so_null.h>
#include <types.h>

// TODO: confirm class name
struct acCmdArgConv {
    s32 argType;
    // IntData, StringData, ValueIndexData, FloatData, AddressData, BoolData
    s32 data;
};

#ifdef SO_TEMPLATE_WEAK_775AC
// HYPOTHESIS: the term word of a general term (the first argument of its anim cmd list): the term id and, in the top
// bit, the negation flag.
struct acCmdArgTermData {
    s32 m_word;
    acCmdArgTermData(s32 word) : m_word(word) { }
    ~acCmdArgTermData() { }
};
#endif

class acCmdArg {
    const acCmdArgConv* m_dataPtr;
#ifdef AC_CMD_ARG_NULL_IS_BOOL
    // MATCH-ONLY: a unit whose original keeps the flag in a register compares it without a mask (a bool, not a byte).
    bool m_isNull;
#else
    u8 m_isNull;
#endif
public:
#ifdef SO_TEMPLATE_WEAK_775AC
    acCmdArgTermData getTermData() const __attribute__((never_inline));
#endif
    acCmdArg() : m_dataPtr(0), m_isNull(false) { }
    // HYPOTHESIS: constructor from a data pointer (seen in inlined soTransitionModuleImpl/soControllerModuleImpl::notifyEventAnimCmd).
    acCmdArg(const acCmdArgConv* ptr) : m_dataPtr(ptr), m_isNull(false) { }

    bool isNull() const { return m_isNull; }
    void setNull(bool val) { m_isNull = val; }
    void setDataPtr(const acCmdArgConv* ptr) { m_dataPtr = ptr; }

    // 0: getIntData
    // 1: getFloatData
    // 2: getAddressData
    // 3: getBoolData
    // 4: getStringData
    // 5: getValueIndexData
    s32 getArgType() const {
        if (m_isNull == 1)
            return -1;
        return m_dataPtr->argType;
    }

    s32 getIntData() const {
        if (m_isNull == 1)
            return 0;
        return m_dataPtr->data;
    }

    u32 getValueIndexData() const {
        if (m_isNull == 1) {
            return 0;
        }
        return m_dataPtr->data;
    }

    // HYPOTHESIS: bool argument accessor (conversion happens in the non-null branch).
    bool getBoolData() const {
        if (m_isNull == 1) {
            return false;
        }
        return m_dataPtr->data != 0;
    }

    float getFloatData() const {
        if (m_isNull == 1)
            return 0.0f;
        return m_dataPtr->data / 60000.0f;
    }

    // UBFIX: assumes 32-bit pointer
    void* getAddressData() const {
        if (m_isNull == 1)
            return 0;
        return (void*) m_dataPtr->data;
    }

    // UBFIX: assumes 32-bit pointer
    char* getStringData() const {
        if (m_isNull == 1)
            return 0;
        return (char*) m_dataPtr->data;
    }
};

// HYPOTHESIS: names. The argument reader each module's notifyEventAnimCmd inlines: the argument at index of the list
// (a soArrayContractibleTable consumed front-first with acShiftCmdArg, or a soArrayFixed indexed directly). The extra
// inline level around shift() is in the bytes: a direct args.shift() in the caller inlines the table's shift body,
// the original calls it out of line.
template <typename List>
inline acCmdArg acGetCmdArg(const List& args, s32 index) {
    return acCmdArg(&args.at(index));
}

template <typename List>
inline void acShiftCmdArg(List& args) {
    args.shift();
}

// TODO: confirm class name
struct acAnimCmdConv
{
    s8 group; // group 0 refers to systemCmds, >= 1 notSystemCmds
    s8 type;  // when group == 0, selects one of the 25 systemCmds to interpret
    s8 argNum;
    u8 option;
    const acCmdArgConv* args;
};

// Canonical argument-list wrapper, established by Sonic SpecialSDash RTTI,
// construction, and its out-of-line destructor at original text+0xF608.
struct acCmdArgList {
#ifdef AC_CMD_ARG_LIST_NONCONST
    // Opt-in: a sora_melee unit that builds a soAnimCmdArgList (so_kinetic_module_impl) stores the vtable of the
    // non-const table (__vt__40soArrayContractibleTable<12acCmdArgConv>), so its anim cmds return that one.
    soArrayContractibleTable<acCmdArgConv> argList;
#else
    soArrayContractibleTable<const acCmdArgConv> argList;
#endif

    acCmdArgList() : argList() { }
#ifdef AC_CMD_ARG_LIST_NONCONST
    acCmdArgList(acCmdArgConv* p1, s32 p2) : argList(p1, p2) { }
#else
    acCmdArgList(const acCmdArgConv* p1, s32 p2) : argList(p1, p2) { }
#endif
    // soAnimCmdArgList's constructor (a weak copy in the sora_enemy link module) wraps the table it is given.
#ifdef AC_CMD_ARG_LIST_NONCONST
    acCmdArgList(const soArrayContractibleTable<acCmdArgConv>& list) : argList(list) { }
#else
    acCmdArgList(const soArrayContractibleTable<const acCmdArgConv>& list) : argList(list) { }
#endif

    acCmdArgList& operator=(const acCmdArgList& other) {
        if (this == &other) return *this;
        argList = other.argList;
        return *this;
    }
    ~acCmdArgList() { }
    bool isEmpty() const { return argList.isEmpty(); }
};

class acAnimCmd : public soNullable {
public:
    acAnimCmd() : soNullable(false) { }
    acAnimCmd(bool isNull) : soNullable(isNull) { }

    virtual s8 getGroup() const = 0;
    virtual s8 getType() const = 0;
    virtual s32 getArgNum() const = 0;
    virtual u8 getOption() const = 0;
#ifdef AC_CMD_ARG_LIST_NONCONST
    virtual soArrayContractibleTable<acCmdArgConv> getArgList() = 0;
#else
    virtual soArrayContractibleTable<const acCmdArgConv> getArgList() = 0;
#endif
    virtual bool getArg(acCmdArg* arg, s32 index) const = 0;
    virtual const acAnimCmdConv* getCmdAddress() const = 0;
    virtual bool isArgEmpty() const = 0;
    virtual bool isValid() const = 0;
    virtual ~acAnimCmd() { }
};

class acAnimCmdImpl : public acAnimCmd {
public:
    const acAnimCmdConv* cmdAddr;

    acAnimCmdImpl() : acAnimCmd(false), cmdAddr(0) { }
    virtual s8 getGroup() const;
    virtual s8 getType() const;
    virtual s32 getArgNum() const;
    virtual u8 getOption() const;
#ifdef AC_CMD_ARG_LIST_NONCONST
    virtual soArrayContractibleTable<acCmdArgConv> getArgList();
#else
    virtual soArrayContractibleTable<const acCmdArgConv> getArgList();
#endif
    virtual bool getArg(acCmdArg* arg, s32 index) const;
    virtual const acAnimCmdConv* getCmdAddress() const { return cmdAddr; }
    virtual bool isArgEmpty() const;
    virtual bool isValid() const;
    virtual ~acAnimCmdImpl() { }

    // TODO: made up deadstripped function to make soArrayFixed::isEmpty
    // get emitted earlier
    acCmdArgList getEmptyArgList();
};
static_assert(sizeof(acAnimCmdImpl) == 0xC, "Class is the wrong size!");

class acAnimCmdNull : public acAnimCmd {
public:
    acAnimCmdNull() : acAnimCmd(true) { }

    virtual s8 getGroup() const;
    virtual s8 getType() const;
    virtual s32 getArgNum() const;
    virtual u8 getOption() const;
#ifdef AC_CMD_ARG_LIST_NONCONST
    virtual soArrayContractibleTable<acCmdArgConv> getArgList();
#else
    virtual soArrayContractibleTable<const acCmdArgConv> getArgList();
#endif
    virtual bool getArg(acCmdArg* arg, s32 index) const;
    virtual const acAnimCmdConv* getCmdAddress() const;
    virtual bool isArgEmpty() const;
    virtual bool isValid() const;
    virtual ~acAnimCmdNull();
};

extern acCmdArg g_acCmdArg;
extern acAnimCmdNull g_acAnimCmdNull;

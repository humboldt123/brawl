#pragma once

#include <so/transition/so_transition_module_impl.h>

class soTransitionModuleNull : public soTransitionModule {
public:
    // BYTES: a declared constructor puts the weak copies with the ordinary classes; without one they come out late.
    soTransitionModuleNull() { }
    virtual int checkEstablish(soModuleAccesser* accesser, u32* targetKindOut, int groupID, u16* attrMask, soGeneralTermCache* generalTermCache) { return 0; }
    virtual void enableTerm(int unitID, int groupID) { }
    virtual void unableTerm(int unitID, int groupID) { }
    virtual void enableTermAll(int groupID) { }
    virtual void unableTermAll(int groupID) { }
    virtual void enableTermGroup(int groupID) { }
    virtual void unableTermGroup(int groupID) { }
    virtual bool isEnableTermGroup(int groupID) { return false; }
    virtual int addTerm(int groupID, soTransitionTerm* term, int unitID, u32 targetKind, u16* option) { return -1; }
    virtual void addGeneralTerm(int groupID, int unitID, soGeneralTerm* term) { }
    virtual void addGeneralTermLastTerm(int groupID, soGeneralTerm* term) { }
    virtual void clearTransitionTermAll(int groupID) { }
    virtual int notifyEventAnimCmd(int commandType, soArrayContractibleTable<acCmdArgConv> commandArgList, u8* option, soModuleAccesser* accesser) { return 1; }
    virtual soTransitionInfo* getLastTransitionInfo() {
        soTransitionInfo info;
        info.m_groupId = -1;
        info.m_unitId = -1;
        info._unk08 = 0;
        return &info;
    }
    virtual ~soTransitionModuleNull() { }
};

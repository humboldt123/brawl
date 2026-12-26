#pragma once

#include <so/status/so_status_module_impl.h>

class soStatusModuleNull : public soStatusModule {
public:
    soStatusModuleNull() : soStatusModule(true) { }
    virtual void activate(soModuleAccesser* moduleAccesser) { }
    virtual void deactivate(soModuleAccesser* moduleAccesser) { }
    virtual bool changeStatusRequest(int status, soModuleAccesser* moduleAccesser) { return true; }
    virtual void changeStatusForce(int status, soModuleAccesser* moduleAccesser) { }
    virtual void processFixPosition(soModuleAccesser* moduleAccesser, bool) { }
    virtual void begin() { }
    virtual void execStatus(soModuleAccesser* moduleAccesser) { }
    virtual void execStop(soModuleAccesser* moduleAccesser) { }
    virtual void execMapCorrection(soModuleAccesser* moduleAccesser) { }
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser) { }
    virtual void execFixPos(soModuleAccesser* moduleAccesser) { }
    virtual void execFixCamera(soModuleAccesser* moduleAccesser) { }
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void*) { return false; }
    virtual void checkAttack(soModuleAccesser* moduleAccesser, void*, float) { }
    virtual bool onChangeLr(soModuleAccesser* moduleAccesser, float, float) { return false; }
    virtual void leaveStop(soModuleAccesser* moduleAccesser, int, bool) { }
    virtual int getStatusKind() { return -1; }
    virtual bool isCollisionAttackOccer() { return false; }
    virtual bool isCollisionAttackTarget(u32* collisionAttackCategory) const { return false; }
    virtual void startWatchChange() { }
    virtual bool isChanged() { return false; }
    virtual bool checkTransition(soModuleAccesser* moduleAccesser) { return false; }
    virtual void enableTransitionTermGroup(int groupID) { }
    virtual void unableTransitionTermGroup(int groupID) { }
    virtual bool isEnableTransitionTermGroup(int groupID) { return false; }
    virtual void enableTransitionTermAll(int) { }
    virtual void clearTransitionTermAll(int) { }
    virtual void* getLastStatusTransitionInfo() {
        soTransitionInfo info;
        info.m_groupId = -1;
        info.m_unitId = -1;
        info._unk08 = 0;
        return &info;
    }
    virtual void addRangeUniqProc(soStatusUniqProcess** uniqProcs, u32 numUniqProcs) { }
    virtual char* getStatusName() { return ""; }
    virtual char* getStatusName(int) { return ""; }
    virtual u32 getStatusGroundCorrect(int) { return 0; }
    virtual int getPrevStatusKind(u32) { return -1; }
    virtual void unableTransitionTerm(int, int) { }
    virtual void connectStatusDataList(void*) { }
    virtual void setUniqProc(u32 index, soStatusUniqProcess* uniqProc) { }
    virtual ~soStatusModuleNull() { }
    virtual void changeStatus(int status, soModuleAccesser* moduleAccesser) { }
};

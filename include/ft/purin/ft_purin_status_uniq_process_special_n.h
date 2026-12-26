#pragma once
class soModuleAccesser;
class Vec2f;
#include <so/status/so_status_uniq_process.h>

// Shared by Purin and Kirby's copied Rollout. The native singleton initializer
// associates each four-byte object with the corresponding status vtable.

class ftPurinStatusUniqProcessSpecialNStart : public soStatusUniqProcess {
public:
    ftPurinStatusUniqProcessSpecialNStart() { }
    void checkStartTurn(soModuleAccesser*) __attribute__((never_inline));
    virtual ~ftPurinStatusUniqProcessSpecialNStart();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNStart g_ftPurinStatusUniqProcessSpecialNStart;

class ftPurinStatusUniqProcessSpecialNHold : public soStatusUniqProcess {
public:
    virtual ~ftPurinStatusUniqProcessSpecialNHold();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNHold g_ftPurinStatusUniqProcessSpecialNHold;

class ftPurinStatusUniqProcessSpecialNHoldMax : public soStatusUniqProcess {
public:
    virtual ~ftPurinStatusUniqProcessSpecialNHoldMax();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execFixPosCounter(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNHoldMax g_ftPurinStatusUniqProcessSpecialNHoldMax;

class ftPurinStatusUniqProcessSpecialNRoll : public soStatusUniqProcess {
public:
    void setKineticRollAir(soModuleAccesser*) __attribute__((never_inline));
    virtual ~ftPurinStatusUniqProcessSpecialNRoll();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execFixPosCounter(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNRoll g_ftPurinStatusUniqProcessSpecialNRoll;

class ftPurinStatusUniqProcessSpecialNRollAir : public soStatusUniqProcess {
public:
    virtual ~ftPurinStatusUniqProcessSpecialNRollAir();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execFixPosCounter(soModuleAccesser*);
    virtual void execFixPos(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNRollAir g_ftPurinStatusUniqProcessSpecialNRollAir;

class ftPurinStatusUniqProcessSpecialNTurn : public soStatusUniqProcess {
public:
    void updateKineticTurnGround(soModuleAccesser*) __attribute__((never_inline));
    void setKineticTurnAir(soModuleAccesser*) __attribute__((never_inline));
    virtual ~ftPurinStatusUniqProcessSpecialNTurn();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execFixPosCounter(soModuleAccesser*);
    virtual void execFixPos(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNTurn g_ftPurinStatusUniqProcessSpecialNTurn;

class ftPurinStatusUniqProcessSpecialNEnd : public soStatusUniqProcess {
public:
    virtual ~ftPurinStatusUniqProcessSpecialNEnd();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNEnd g_ftPurinStatusUniqProcessSpecialNEnd;

class ftPurinStatusUniqProcessSpecialNHitEnd : public soStatusUniqProcess {
public:
    virtual ~ftPurinStatusUniqProcessSpecialNHitEnd();
    virtual void initStatus(soModuleAccesser*);
    virtual void execStatus(soModuleAccesser*);
    virtual void execStop(soModuleAccesser*);
    virtual void exitStatus(soModuleAccesser*, int);
};
extern ftPurinStatusUniqProcessSpecialNHitEnd g_ftPurinStatusUniqProcessSpecialNHitEnd;

class ftPurinStatusUniqProcessSpecialNUtility {
public:
    // HYPOTHESIS: source utility methods are static; both native callers use
    // only the module accesser. Bodies confirm hit response and reversal.
    static bool ftProcHitSpecialNPurin(soModuleAccesser*);
    static void ftProcHitWallSpecialNPurin(float, soModuleAccesser*, const Vec2f&);
    static void ftSetPowerPurinSpecialN(soModuleAccesser*);
    static void ftPurinSpecialNInit(soModuleAccesser*);
    static void ftProcDamageTurnPurinSpecialN(soModuleAccesser*);
};

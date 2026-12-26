#pragma once

// The null object of soEventObserverRegistrationDesc.
// Included at the end of the interface's own header, as before; so_null.cpp includes it at its place in the original
// class order (the weak copies come out class by class, the last defined first).

class soEventObserverRegistrationDescNull : public soEventObserverRegistrationDesc {
public:
    soEventObserverRegistrationDescNull() : soEventObserverRegistrationDesc(true) { }
    virtual ~soEventObserverRegistrationDescNull() { }
    virtual bool checkCollisionHit() { return true; }
    virtual bool checkCollisionAttack() { return true; }
    virtual bool checkCollisionCatch() { return true; }
    virtual bool checkGimmick() { return true; }
    virtual bool checkStatus() { return true; }
    virtual bool checkAnimCmd(){ return true; }
    virtual bool checkDamage(){ return true; }
    virtual bool checkLink() { return true; }
    virtual bool checkSituation() { return true; }
    virtual bool checkModel() { return true; }
    virtual bool checkMotion() { return true; }
    virtual bool checkArticle() { return true; }
    virtual bool checkItemManage() { return true; }
    virtual bool checkCapture() { return true; }
    virtual bool checkCollisionShield() { return true; }
    virtual bool checkCollisionReflector() { return true; }
    virtual bool checkCollisionAbsorber() { return true; }
    virtual bool checkCollisionSearch() { return true; }
    virtual bool checkTurn() { return true; }
    static soEventObserverRegistrationDesc* getNullInstance();
};

extern soEventObserverRegistrationDescNull g_soEventObserverRegistrationDescNull;

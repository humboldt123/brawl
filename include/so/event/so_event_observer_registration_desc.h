#pragma once

#include <so/so_null.h>

class soEventObserverRegistrationDesc : public soNullable {
public:
    soEventObserverRegistrationDesc(bool isNull) : soNullable(isNull) { }
#ifdef SO_NULL_UNIT
    virtual ~soEventObserverRegistrationDesc() { }
#else
    virtual ~soEventObserverRegistrationDesc();
#endif
    virtual bool checkCollisionHit();
    virtual bool checkCollisionAttack();
    virtual bool checkCollisionCatch();
    virtual bool checkGimmick();
    virtual bool checkStatus();
    virtual bool checkAnimCmd();
    virtual bool checkDamage();
    virtual bool checkLink();
    virtual bool checkSituation();
    virtual bool checkModel();
    virtual bool checkMotion();
    virtual bool checkArticle();
    virtual bool checkItemManage();
    virtual bool checkCapture();
    virtual bool checkCollisionShield();
    virtual bool checkCollisionReflector();
    virtual bool checkCollisionAbsorber();
    virtual bool checkCollisionSearch();
    virtual bool checkTurn();
};

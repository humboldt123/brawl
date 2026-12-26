// The Enemy unit builds the StageObject virtuals that the SDK defines inline (getInput, isActive, ...) as weak copies,
// like the yakumono stage units: the vtables reference them.
#define YK_STAGE_FULL
// YK_STAGE_FULL gives StageObject the long notifyEventAnimCmd slot; Weapon must override that same slot (see em_prim.cpp).
#define WN_WEAPON_ANIMCMD_LONG
// Its IpNull vtable points at Input::getContNo, as the Enemy unit's does.
#define IP_NULL_INPUT_CONT_NO
#include <em/kokkon/em_kokkon.h>
#include <em/em_shot.h>
#include <so/so_value_accesser.h>

// The Kokkon (Bucculus): an Enemy with five wnemSwHolder articles. The class overrides only its destructor; its own code
// is the activator of its articles, which aims each shot at a target point the AI left in the work floats. Everything
// else in this unit is the module storage and the template instances of em/em_article_mediator.h.

// The shared shot helpers of the enemy activators are declared in em/em_shot.h.

// ---- construction ---------------------------------------------------------------------------------------------------

emKokkon::emKokkon(u32 p1, emCreate* create) :
    Enemy(p1, create, &m_interpolations, &m_areaInstances, m_areaWork, m_targetSearchUnits, m_aiUnits,
          &m_articleMediator, EM_NO_AREA_WINDS, &m_cameraSubjects, reinterpret_cast<soReflectModule*>(g_soReflectModuleNull)),
    m_interpolations(28, 0),
    m_areaInstances(9, 0),
    m_cameraSubjects(1, 0),
    m_articleMediator(&moduleAccesser) { }

emKokkon::~emKokkon() { }

// ---- the activator --------------------------------------------------------------------------------------------------

bool emKokkon::activeArticle(wnemSwHolder* article, soModuleAccesser* moduleAccesser) {
    emShotParam* param = emWeaponUtil::getSimpleWeaponData(moduleAccesser,
            moduleAccesser->getWorkManageModule().getInt(WorkInt_ShotParamId));
    if (param->m_lifeConstantId > ConstantId_CommonLast) {
        emShotLifeConstant* lifeConstant = static_cast<emShotLifeConstant*>(
            soValueAccesser::getConstantIndefinite(moduleAccesser, param->m_lifeConstantId, 0));
        param->m_life = Enemy::getValueFloat(&lifeConstant->m_life, moduleAccesser);
    }
    Vec3f pos = emWeaponUtil::setWeaponStartPosition_Basic(param, moduleAccesser);
    emShotFlag flag;
    emWeaponUtil::setWeaponConstraint_Basic(&flag, param);
    Vec3f target;
    target.m_x = moduleAccesser->getWorkManageModule().getFloat(WorkFloat_ShotTargetX);
    target.m_y = moduleAccesser->getWorkManageModule().getFloat(WorkFloat_ShotTargetY);
    target.m_z = 0.0f;
    emWeaponUtil::calcWeaponStartVector_AimingTarget1(param, moduleAccesser, &pos, &target, 0);
    emWeaponUtil::activeSimpleWeaponHolder(&pos, flag.m_value, article, param, moduleAccesser);
    return false;
}

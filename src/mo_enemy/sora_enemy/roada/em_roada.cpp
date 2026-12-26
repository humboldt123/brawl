// The Enemy unit builds the StageObject virtuals that the SDK defines inline (getInput, isActive, ...) as weak copies,
// like the yakumono stage units: the vtables reference them.
#define YK_STAGE_FULL
// YK_STAGE_FULL gives StageObject the long notifyEventAnimCmd slot; Weapon must override that same slot (see em_prim.cpp).
#define WN_WEAPON_ANIMCMD_LONG
#include <em/roada/em_roada.h>

// The Roada: an Enemy with no articles and no overrides of its own besides its destructor, so this unit only holds the
// module storage the Enemy constructor is handed. Its behavior is the shared Enemy code driven by its parameters,
// AI data and anim cmds.

emRoada::emRoada(u32 p1, emCreate* create) :
    Enemy(p1, create, &m_interpolations, &m_areaInstances, m_areaWork, m_targetSearchUnits, m_aiUnits,
          reinterpret_cast<soArticleMediator*>(g_soArticleMediatorNull), EM_NO_AREA_WINDS, &m_cameraSubjects,
          reinterpret_cast<soReflectModule*>(g_soReflectModuleNull)),
    m_interpolations(17, 0),
    m_areaInstances(9, 0),
    m_cameraSubjects(1, 0) { }

emRoada::~emRoada() { }

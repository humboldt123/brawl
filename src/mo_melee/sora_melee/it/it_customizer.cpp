// The unit also instantiates the soArrayList<itFigureArchive*, 64> size/capacity members (weak copies).
#define SO_JOSTLE_MODULE_SET_PRIORITY_ARG // the Resetti hook passes the priority
#define MT_VEC3F_MUL_INLINE // MATCH-ONLY: the Curry Shot hook scales its vectors with the paired-single helper
#define MT_VEC3F_SCALE_FRESH_REGS // MATCH-ONLY: each load and product gets its own register
#define MT_VEC3F_SCALE_FRESH_REGS_Z_FIRST // MATCH-ONLY: declared in this order
#define MT_VEC3F_SUB_FRESH_REGS // MATCH-ONLY: the hammer's head - base
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_EXTERNAL_isFull
#define SO_ARRAY_LIST_EXTERNAL_shiftFreeArrayIndex
#define SO_ARRAY_LIST_EXTERNAL_getArrayIndex
#define SO_ARRAY_LIST_EXTERNAL_insertSub
#define SO_ARRAY_LIST_EXTERNAL_eraseSub
#include <so/so_array.h>
#define SO_PHOTO_CALL_BACK_EXIT_ARG // itPhotoCallBack reads the photoExit flag, see so/so_photo_call_back.h
#define FT_MARTH_PHOTO_CALLBACK_NOINLINE // the item callback destructor calls the base destructor out of line
#define IT_CUSTOMIZER_BOOL_HOOKS // the hooks below return values, see it/item.h
#define IT_KINETIC_MODULE_IMPL_FULL // the Warp Star calls clearSpeed with the module accesser
#define IT_SEND_TOUCH_MESSAGE_U8 // the Team Healer switches on the touch result
#define SO_MODEL_CHANGE_MATERIAL_TEX_DATA // the trophy hook passes the texture archive as a plain pointer
#include <it/item.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <math.h>
#include <nw4r/math/math_arithmetic.h>
#include <st/stage.h>
#include <st_homerun/st_homerun.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_photo.h>
#include <if/if_resetsan.h>
#include <it/it_figure_manager.h>
#include <ft/ft_external_value_accesser.h>
#include <so/ground/so_ground_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <ft/ft_manager.h>
#define SO_ANIM_CMD_ARG_LIST_FLOAT // the getter returns a float (as its definition does)
#include <so/anim/so_anim_cmd_arg_list.h>
#include <so/team/so_team.h>
#include <so/so_slow.h>
#include <cm/cm_controller_ai.h>
#include <gm/gm_global.h>
#include <mt/mt_trig.h>
#include <gm/gm_common.h>
#define SO_CATCH_MODULE_CLING_SLOTS // the Gokulin link hook turns off the catch's cut event
#include <so/catch/so_catch_module.h>
#include <so/collision/so_collision_catch_module_impl.h>
#include <mt/mt_prng.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <so/so_external_value_accesser.h>
#include <so/so_photo_call_back.h>
#include <types.h>

// The item customizers (the per-item hooks of BaseItem): this unit holds their overrides and destructors; the hooks that
// are not decompiled yet are only declared (so the vtables have their slots). The names of the hooks the module map
// leaves unnamed come from their vtable slots.
// TODO: the remaining hooks and the non-virtual helpers.

class itResetsanCustomizer : public itCustomizer<itResetsanCustomizer> {
public:
    virtual ~itResetsanCustomizer();
    virtual void onConstruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
    // HYPOTHESIS: name and argument types (a new slot of this class, 0x297658): picks the two names the messages fill in
    // (kinds, full-width and UTF-16 strings).
    virtual void getFighterKind(int* kind1, const char** str1, const wchar_t** wstr1, int* kind2, const char** str2,
                                 const wchar_t** wstr2);
};

class itBananaCustomizer : public itCustomizer<itBananaCustomizer> {
public:
    virtual ~itBananaCustomizer();
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
};

class itSmashBallCustomizer : public itCustomizer<itSmashBallCustomizer> {
public:
    virtual ~itSmashBallCustomizer();
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void onUpdateAiDir(BaseItem* item, Vec2f*, Vec2f*, Vec2f*, Vec2f*);
    virtual void onUpdateAiMove(BaseItem* item, Vec2f*, Vec2f*, Vec2f*);
    virtual bool onPreDamageCheck(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool isUseSpeedDamage(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itKatanaAnaCustomizer : public itCustomizer<itKatanaAnaCustomizer> {
public:
    virtual ~itKatanaAnaCustomizer();
    virtual bool onSearchTarget(BaseItem* item, int* taskId, Vec3f pos, int);
};

class itSonansCustomizer : public itCustomizer<itSonansCustomizer> {
public:
    virtual ~itSonansCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
    virtual bool onDamage(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool isUseSpeedDamage(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itSandbagCustomizer : public itCustomizer<itSandbagCustomizer> {
public:
    virtual ~itSandbagCustomizer();
    virtual void onReset(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onNotifyEventCaptureStatus(BaseItem* item);
    virtual bool onDamage(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual void onPreBound(BaseItem* item, Vec2f*, BaseItem::BoundMask);
    virtual bool isUseTurnDamage(BaseItem* item);
    virtual bool isUseSpeedDamage(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itSuperScopeCustomizer : public itCustomizer<itSuperScopeCustomizer> {
public:
    virtual ~itSuperScopeCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
};

class itFireFlowerCustomizer : public itCustomizer<itFireFlowerCustomizer> {
public:
    virtual ~itFireFlowerCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itRayGunCustomizer : public itCustomizer<itRayGunCustomizer> {
public:
    virtual ~itRayGunCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
};

class itRayGunShotCustomizer : public itCustomizer<itRayGunShotCustomizer> {
public:
    virtual ~itRayGunShotCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
};

class itClackerCustomizer : public itCustomizer<itClackerCustomizer> {
public:
    virtual ~itClackerCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
};

class itRipStickCustomizer : public itCustomizer<itRipStickCustomizer> {
public:
    virtual ~itRipStickCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
};

class itStarRodCustomizer : public itCustomizer<itStarRodCustomizer> {
public:
    virtual ~itStarRodCustomizer();
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itBeamSwordCustomizer : public itCustomizer<itBeamSwordCustomizer> {
public:
    virtual ~itBeamSwordCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itFigureCustomizer : public itCustomizer<itFigureCustomizer> {
public:
    virtual ~itFigureCustomizer();
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onRenderPre(BaseItem* item);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itNintendogsHiCustomizer : public itCustomizer<itNintendogsHiCustomizer> {
public:
    virtual ~itNintendogsHiCustomizer();
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onProcessFixCamera(BaseItem* item);
    virtual bool isUseScaleZ(BaseItem* item);
    virtual bool isSafe(BaseItem* item);
};

class itSpringCustomizer : public itCustomizer<itSpringCustomizer> {
public:
    virtual ~itSpringCustomizer();
    virtual void onDestruct(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual void onNotifyEventGimmick(BaseItem* item, soGimmickEventArgs* eventInfo, int* taskId);
    virtual bool onHave(BaseItem* item, int);
};

class itWarioBikeCustomizer : public itCustomizer<itWarioBikeCustomizer> {
public:
    virtual ~itWarioBikeCustomizer();
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onRemoveModelConstraint(BaseItem* item, int);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itChewingCustomizer : public itCustomizer<itChewingCustomizer> {
public:
    virtual ~itChewingCustomizer();
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual bool onHave(BaseItem* item, int);
    virtual bool onReflect(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
};

class itSmokeScreenCustomizer : public itCustomizer<itSmokeScreenCustomizer> {
public:
    virtual ~itSmokeScreenCustomizer();
    virtual void onReset(BaseItem* item);
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual bool onReflect(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
};

class itSmartBombCustomizer : public itCustomizer<itSmartBombCustomizer> {
public:
    virtual ~itSmartBombCustomizer();
    virtual void onReset(BaseItem* item);
};

class itMetroidCustomizer : public itCustomizer<itMetroidCustomizer> {
public:
    virtual ~itMetroidCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual bool onHave(BaseItem* item, int);
    virtual bool isReferenceControlerHave(BaseItem* item);
};

class itTuchCustomizer : public itCustomizer<itTuchCustomizer> {
public:
    virtual ~itTuchCustomizer();
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
};

class itThunderCustomizer : public itCustomizer<itThunderCustomizer> {
public:
    virtual ~itThunderCustomizer();
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual int onResult(BaseItem* item);
};

class itMetalBlockCustomizer : public itCustomizer<itMetalBlockCustomizer> {
public:
    virtual ~itMetalBlockCustomizer();
    virtual bool onDamage(BaseItem* item, int damageStatusKind, soDamageLog*);
};

class itRobotGyroCustomizer : public itCustomizer<itRobotGyroCustomizer> {
public:
    virtual ~itRobotGyroCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itDragoonSetCustomizer : public itCustomizer<itDragoonSetCustomizer> {
public:
    virtual ~itDragoonSetCustomizer();
    virtual void onDestruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onProcessHit(BaseItem* item);
    virtual void onRenderDebug(BaseItem* item);
    virtual bool isUseScaleZ(BaseItem* item);
    virtual bool isConstraintHave(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itDragoonSightCustomizer : public itCustomizer<itDragoonSightCustomizer> {
public:
    virtual ~itDragoonSightCustomizer();
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual int onGetLayerType(BaseItem* item);
};

class itWarpstarCustomizer : public itCustomizer<itWarpstarCustomizer> {
public:
    virtual ~itWarpstarCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual bool isConstraintHave(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itHarisenCustomizer : public itCustomizer<itHarisenCustomizer> {
public:
    virtual ~itHarisenCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itCurryShotCustomizer : public itCustomizer<itCurryShotCustomizer> {
public:
    virtual ~itCurryShotCustomizer();
    virtual void onReset(BaseItem* item);
    virtual void onUpdateKinetic(BaseItem* item);
    virtual void onThrowAttack(BaseItem* item, float, float* lr, Vec3f*, Vec3f*, float* powerMulStatus, bool*);
};

class itHammerCustomizer : public itCustomizer<itHammerCustomizer> {
public:
    virtual ~itHammerCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itGoldenHammerCustomizer : public itCustomizer<itGoldenHammerCustomizer> {
public:
    virtual ~itGoldenHammerCustomizer();
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual bool onHave(BaseItem* item, int);
};

class itPasaranCustomizer : public itCustomizer<itPasaranCustomizer> {
public:
    virtual ~itPasaranCustomizer();
    virtual void onReset(BaseItem* item);
    virtual bool onReflect(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itGreenShellCustomizer : public itCustomizer<itGreenShellCustomizer> {
public:
    virtual ~itGreenShellCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onReflect(BaseItem* item);
    virtual bool isTreadPassive(BaseItem* item);
    virtual bool isUseShake(BaseItem* item);
};

class itBombheiCustomizer : public itCustomizer<itBombheiCustomizer> {
public:
    virtual ~itBombheiCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
};

class itLinkBombCustomizer : public itCustomizer<itLinkBombCustomizer> {
public:
    virtual ~itLinkBombCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
};

class itDevilCustomizer : public itCustomizer<itDevilCustomizer> {
public:
    virtual ~itDevilCustomizer();
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onProcessGameProc(BaseItem* item);
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
};

class itDoseisanCustomizer : public itCustomizer<itDoseisanCustomizer> {
public:
    virtual ~itDoseisanCustomizer();
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
    virtual bool isUseSpeedDamage(BaseItem* item);
};

class itTeamHealingCustomizer : public itCustomizer<itTeamHealingCustomizer> {
public:
    virtual ~itTeamHealingCustomizer();
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
};

class itGokulinCustomizer : public itCustomizer<itGokulinCustomizer> {
public:
    virtual ~itGokulinCustomizer();
    virtual void onDestruct(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onEnumFighter(BaseItem* item, Fighter* fighter);
};

class itHeririnCustomizer : public itCustomizer<itHeririnCustomizer> {
public:
    virtual ~itHeririnCustomizer();
    virtual void onProcessUpdate(BaseItem* item);
};

class itMoneyCustomizer : public itCustomizer<itMoneyCustomizer> {
public:
    virtual ~itMoneyCustomizer();
    virtual void onReset(BaseItem* item);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual bool isSafe(BaseItem* item);
};

class itTingleCustomizer : public itCustomizer<itTingleCustomizer> {
public:
    virtual ~itTingleCustomizer();
    virtual void onDestruct(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
    virtual bool onEnumFighter(BaseItem* item, Fighter* fighter);
};

class itCBoxCustomizer : public itCustomizer<itCBoxCustomizer> {
public:
    virtual ~itCBoxCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual bool onHave(BaseItem* item, int);
    virtual bool onRemoveModelConstraint(BaseItem* item, int);
    virtual bool isUseScaleZ(BaseItem* item);
    virtual bool isUseThrowRotParam(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
};

class itManaphyCustomizer : public itCustomizer<itManaphyCustomizer> {
public:
    virtual ~itManaphyCustomizer();
    virtual void onDestruct(BaseItem* item);
    virtual bool onProcessFixPosition(BaseItem* item);
};

class itJeffCustomizer : public itCustomizer<itJeffCustomizer> {
public:
    virtual ~itJeffCustomizer();
    virtual bool onProcessFixPosition(BaseItem* item);
};

class itJeffPencilCustomizer : public itCustomizer<itJeffPencilCustomizer> {
public:
    virtual ~itJeffPencilCustomizer();
    virtual bool onReflect(BaseItem* item);
};

class itUsagiHatCustomizer : public itCustomizer<itUsagiHatCustomizer> {
public:
    virtual ~itUsagiHatCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual bool isUsePhysics(BaseItem* item);
};

class itBadgeCustomizer : public itCustomizer<itBadgeCustomizer> {
public:
    virtual ~itBadgeCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
};

class itDiddyPeanutsCustomizer : public itCustomizer<itDiddyPeanutsCustomizer> {
public:
    virtual ~itDiddyPeanutsCustomizer();
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual bool isUseSpeedDamage(BaseItem* item);
};

class itLittlemacCustomizer : public itCustomizer<itLittlemacCustomizer> {
public:
    virtual ~itLittlemacCustomizer();
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
};

class itSlowCustomizer : public itCustomizer<itSlowCustomizer> {
public:
    virtual ~itSlowCustomizer();
    virtual int onResult(BaseItem* item);
};

class itShadowCustomizer : public itCustomizer<itShadowCustomizer> {
public:
    virtual ~itShadowCustomizer();
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
};

// itManager (it/it_manager.h pulls in the shared customizer header, whose classes this unit declares itself).
class itManager {
public:
    // TODO: clean up - only the trophy manager member is placed (it/it_manager.h has the full layout).
    char _0[0x14B8];
    itFigureManager* m_figureManager;

    static itManager* getInstance();
    BaseItem* createItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation = 0, int createOwnerTaskId = -1,
                         soResourceModule* resourceModule = NULL, u8 groupNo = 0, int brresId = 0xffff,
                         int texResIndex = 0, int texResId = 0xffff);
    BaseItem* getItemFromKind(int kind);
};

// HYPOTHESIS: the default layer type depends on the item kind; a few kinds defer to a mode value inside itManager.
int itCustomizerInterface::onGetLayerType(BaseItem* item) {
    switch (item->m_kind) {
    case 0x0:
    case 0x4:
    case 0xC:
    case 0x17:
    case 0x1A:
    case 0x28:
    case 0x32:
    case 0x3A:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x49:
        return 3;
    case 0xA0:
        return 5;
    case 0x4B:
    case 0x4C:
        return 0;
    case 0x6E:
    case 0x76:
    case 0x77:
    case 0x86:
    case 0x87:
        {
            int* mgr = reinterpret_cast<int*>(reinterpret_cast<u8*>(itManager::getInstance()));
            int layer = 2;
            if (mgr[0x54 / 4] == 0x24) {
                layer = 0;
            }
            return layer;
        }
    default:
        return 2;
    }
}

void itResetsanCustomizer::onConstruct(BaseItem* item) {
    IfResetsanTask* task = IfResetsanTask::create(item, item->m_itArchive, 0x80);
    if (task != NULL) {
        // TODO: clean up - the window's task id is kept in a BaseItem field that is not declared yet (0x3D2C).
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(item) + 0x3D2C) = task->m_taskId;
    }
}

void itResetsanCustomizer::onReset(BaseItem* item) { item->m_moduleAccesser->getJostleModule().unk44(9); }

void itResetsanCustomizer::getFighterKind(int* kind1, const char** str1, const wchar_t** wstr1, int* kind2,
                                          const char** str2, const wchar_t** wstr2) {
    *kind1 = -1;
    *kind2 = -1;
    *str1 = NULL;
    *str2 = NULL;
    *wstr1 = NULL;
    *wstr2 = NULL;
    ftManager* manager = g_ftManager;
    Fighter* fighters[4];
    Fighter** cursor = fighters;
    int count = 0;
    for (int i = 0; i < 4; i++) {
        int entryId = manager->getEntryId(i);
        if (manager->isValidEntryId(entryId)) {
            Fighter* fighter = manager->getFighter(entryId, -1);
            if (fighter != NULL) {
                *cursor = fighter;
                cursor++;
                count++;
            }
        }
    }
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    if (count > 0 && mode != NULL) {
        int pick = randi(count);
        Fighter* fighter = fighters[pick];
        *kind1 = fighter->getFtKind();
        *str1 = manager->getFighterName(fighter->m_entryId);
        const wchar_t* name = mode->m_playersInitData[manager->getPlayerNo(fighter->m_entryId)].m_name;
        if (name[0] != 0) {
            *wstr1 = name;
        }
        fighters[pick] = fighters[count - 1];
        if (count - 1 > 0) {
            fighter = fighters[randi(count - 1)];
            *kind2 = fighter->getFtKind();
            *str2 = manager->getFighterName(fighter->m_entryId);
            name = mode->m_playersInitData[manager->getPlayerNo(fighter->m_entryId)].m_name;
            if (name[0] != 0) {
                *wstr2 = name;
            }
        }
    }
}

// Hooks that read the item's work variables; the bullet / result counts are int work 0x10000000.
static inline soWorkManageModule& itWork(BaseItem* item) {
    return item->m_moduleAccesser->getWorkManageModule();
}

// TODO: clean up - MATCH-ONLY: this unit's soAnimCmdArgList holds a non-const soArrayContractibleTable<acCmdArgConv>
// (its vtable is the one referenced), so a local copy of the list is built and handed to the getters.
struct itAnimCmdArgList {
    soArrayContractibleTable<acCmdArgConv> m_argList;
    soModuleAccesser* m_moduleAccesser;
    u8 m_errorOnValueFetch;

    itAnimCmdArgList(soModuleAccesser* moduleAccesser, const soArrayContractibleTable<const acCmdArgConv>& argList)
        : m_argList(reinterpret_cast<const soArrayContractibleTable<acCmdArgConv>&>(argList)), m_moduleAccesser(moduleAccesser),
          m_errorOnValueFetch(0) { }
    soAnimCmdArgList* list() { return reinterpret_cast<soAnimCmdArgList*>(this); }
    int getInt(u32 index) { return list()->getInt(index); }
    float getFloat(u32 index) { return list()->getFloat(index); }
    bool getBool(u32 index) { return list()->getBool(index); }
};

// Anim cmd type 0x11 with seven arguments shows a message in Mr. Resetti's window (messages 0x4F and 0x6F name someone).
bool itResetsanCustomizer::onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    switch (acmd->getType()) {
    case 0x11:
        if (acmd->getArgNum() == 7) {
            itAnimCmdArgList args(moduleAccesser, acmd->getArgList());
            s32 msgId = args.getInt(0);
            float delay1 = args.getFloat(1);
            float delay3 = args.getFloat(2);
            float delay4 = args.getFloat(3);
            float delay2 = args.getFloat(4);
            float wait = args.getFloat(5);
            float posY = args.getFloat(6);
            if (!args.m_errorOnValueFetch) {
                // TODO: clean up - the window's task id is a BaseItem field that is not declared yet (0x3D2C).
                u32 taskId = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(item) + 0x3D2C);
                if (taskId != 0xFFFFFFFF) {
                    IfResetsanTask* task = dynamic_cast<IfResetsanTask*>(gfTask::getTask(taskId));
                    if (task != NULL) {
                        if (msgId == 0x4F || msgId == 0x6F) {
                            int kind1;
                            int kind2;
                            soWorkManageModule* work = &itWork(item);
                            const char* str1 = NULL;
                            const char* str2 = NULL;
                            const wchar_t* wstr1 = NULL;
                            const wchar_t* wstr2 = NULL;
                            getFighterKind(&kind1, &str1, &wstr1, &kind2, &str2, &wstr2);
                            work->setInt(kind1, 0x10000002);
                            int nameKind1;
                            const char* nameStr1;
                            const wchar_t* nameWStr1;
                            int nameKind2;
                            const char* nameStr2;
                            const wchar_t* nameWStr2;
                            nameWStr2 = wstr2;
                            nameStr2 = str2;
                            nameKind2 = kind2;
                            nameWStr1 = wstr1;
                            nameStr1 = str1;
                            nameKind1 = kind1;
                            task->m_nameKind1 = nameKind1;
                            task->m_nameStr1 = nameStr1;
                            task->m_nameWStr1 = nameWStr1;
                            task->m_nameKind2 = nameKind2;
                            task->m_nameStr2 = nameStr2;
                            task->m_nameWStr2 = nameWStr2;
                        }
                        if (msgId == 4) {
                            gmSetUseRisetsan();
                        }
                        task->setMessage(msgId, delay1, delay3, delay4, delay2, wait, posY);
                        return true;
                    }
                }
            }
        }
        break;
    }
    return false;
}

// A peel that hits someone while thrown (status 4) bounces off them, away from their facing, faster off heavier fighters.
void itBananaCustomizer::onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId) {
    if (static_cast<u32>(hitTaskId) == 0xFFFFFFFF) {
        return;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 4) {
        return;
    }
    gfTask* task = gfTask::getTask(hitTaskId);
    if (task == NULL) {
        return;
    }
    float lr = 1.0f;
    float weight = 0.5f;
    if (task->m_taskCategory == gfTask::Category_Fighter) {
        Fighter* fighter = dynamic_cast<Fighter*>(task);
        if (fighter == NULL) {
            return;
        }
        lr = soExternalValueAccesser::getLr(fighter);
        weight = ftExternalValueAccesser::getWeight(fighter);
    } else if (task->m_taskCategory == gfTask::Category_Enemy) {
        StageObject* object = dynamic_cast<StageObject*>(task);
        if (object == NULL) {
            return;
        }
        lr = soExternalValueAccesser::getLr(object);
    }
    float angle = 0.017453292f * item->getParamFloat(0x1004);
    if (-1.0f == lr) {
        angle = 3.1415927f - angle;
    }
    weight *= item->getParamFloat(0x1006);
    float speed = item->getParamFloat(0x1005);
    speed += weight;
    weight = speed * (float)sin(angle);
    Vec3f velocity(speed * (float)cos(angle), weight, 0.0f);
    soWorkManageModule* work = &itWork(item);
    work->onFlag(0x12000000);
    work->setInt(item->getParamInt(0x5E24), 0x1000000b);
    item->fall(&velocity, lr);
}

void itSmashBallCustomizer::onUpdateAiDir(BaseItem* item, Vec2f*, Vec2f*, Vec2f*, Vec2f*) { }

// The computer players' owners steer the ball: every fighter closer than its own range pushes (params 0x1A5E-0x1A61;
// the handicap mixes the two ranges), and the ball's AI target (float works 0x11000007 / 0x11000008) moves by the mean.
void itSmashBallCustomizer::onUpdateAiMove(BaseItem* item, Vec2f*, Vec2f*, Vec2f* pos) {
    Vec2f move(0.0f, 0.0f);
    float rangeMin = item->getParamFloat(0x1A5E);
    float rangeMax = item->getParamFloat(0x1A5F);
    float falloff = item->getParamFloat(0x1A60);
    if (falloff < 0.0f) {
        falloff = 0.0f;
    } else if (falloff > 1.0f) {
        falloff = 1.0f;
    }
    if (rangeMax <= 0.0f) {
        return;
    }
    StageObject* fighters[9];
    int count = 0;
    int num = item->enumFighter(fighters, 0);
    for (int i = 0; i < num; i++) {
        Fighter* fighter = static_cast<Fighter*>(fighters[i]);
        float handi = 0.5f * (1.0f + fighter->getOwner()->getAutoHandi());
        if (handi < 0.0f) {
            handi = 0.0f;
        } else if (handi > 1.0f) {
            handi = 1.0f;
        }
        float range = rangeMin * (1.0f - handi) + rangeMax * handi;
        Vec3f hip = ftExternalValueAccesser::getHipPos(fighter);
        Vec2f diff(pos->m_x - hip.m_x, pos->m_y - hip.m_y);
        float distance = diff.length();
        if (distance > 1.0f && distance < range) {
            count++;
            float inverse = 1.0f / distance;
            float weight = (1.0f - falloff) + falloff * (1.0f - distance / rangeMax);
            move += diff * inverse * weight;
        }
    }
    if (count > 0) {
        move.m_x *= 1.0f / static_cast<float>(count);
        move.m_y *= 1.0f / static_cast<float>(count);
    }
    move *= item->getParamFloat(0x1A61);
    soWorkManageModule* work = &itWork(item);
    work->setFloat(pos->m_x + move.m_x, 0x11000007);
    work->setFloat(pos->m_y + move.m_y, 0x11000008);
}

// The ball remembers its last attacker (as the attacking fighter's owner when the attack came from an article).
bool itSmashBallCustomizer::onPreDamageCheck(BaseItem* item, int damageStatusKind, soDamageLog* damageLog) {
    // TODO: clean up - the attacker's task category is read as a plain byte (soDamageLog declares a signed bit field).
    u8 category = reinterpret_cast<u8*>(damageLog)[0x44];
    if (category == 6) {
        return false;
    }
    u32 taskId = damageLog->m_attackerTaskId;
    if (category != gfTask::Category_Fighter) {
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(category), taskId);
        if (task != NULL) {
            taskId = soExternalValueAccesser::getTeamOwnerId(&dynamic_cast<StageObject&>(*task));
            category = gfTask::Category_Fighter;
        }
    }
    soWorkManageModule* work = &itWork(item);
    work->setInt(taskId, 0x10000000);
    work->setInt(category, 0x10000001);
    return true;
}

// Anim cmd type 0x16 with two arguments hands the Final Smash to the fighter they name.
bool itSmashBallCustomizer::onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    switch (acmd->getType()) {
    case 0x16:
        if (acmd->getArgNum() == 2) {
            itAnimCmdArgList args(moduleAccesser, acmd->getArgList());
            u8 category = args.getInt(0);
            int taskId = args.getInt(1);
            if (!args.m_errorOnValueFetch) {
                g_ftManager->setFinalTask(category, taskId);
                return true;
            }
        }
        break;
    }
    return false;
}

// TODO: clean up - placeholder name of BaseItem's target search (it_item.cpp has not decompiled it yet).
extern "C" bool fn_27_287890(BaseItem* item, int* taskId, Vec3f* pos, int);

// Search kind 8 aims at the point mirrored through the owner item.
bool itKatanaAnaCustomizer::onSearchTarget(BaseItem* item, int* taskId, Vec3f pos, int kind) {
    if (kind == 8) {
        gfTask* task = gfTask::getTask(item->m_createOwnerTaskId);
        BaseItem* owner = task != NULL ? dynamic_cast<BaseItem*>(task) : NULL;
        if (owner == NULL) {
            return false;
        }
        if (fn_27_287890(owner, taskId, &pos, 0)) {
            Vec3f ownerPos = soExternalValueAccesser::getPos(owner);
            pos.m_x = pos.m_x - (ownerPos.m_x - pos.m_x);
            pos.m_y = ownerPos.m_y;
            pos.m_z = ownerPos.m_z;
            return true;
        }
    }
    return false;
}

// The damage's knockback speed goes into the float work 0x11000000 and the attack power grows with the damage taken.
bool itSonansCustomizer::onDamage(BaseItem* item, int damageStatusKind, soDamageLog* damageLog) {
    soWorkManageModule* work = &itWork(item);
    float speed = work->getFloat(0x11000000);
    float add = damageLog->m_damageAdd * damageLog->m_lr * item->getParamFloat(0x2937);
    // The speed is only replaced when the new one is larger (the result is not used further).
    double absolute = fabs(speed);
    float absSpeed = absolute;
    if ((float)fabs(add) > absSpeed) {
        speed = add;
    }
    work->setFloat(add, 0x11000000);
    float powerMul = item->getParamFloat(0x2936);
    float powerMax = item->getParamFloat(0x293C);
    float power = damageLog->m_damageAdd * powerMul;
    item->m_moduleAccesser->getCollisionAttackModule().setPowerMul(power > powerMax ? powerMax : power);
    return true;
}

// The rocking: float work 0x11000000 is the angular speed and 0x11000001 the angle, a spring (params 0x2938-0x293B)
// pulls the angle back; the attack power bonus wears off (param 0x293D).
bool itSonansCustomizer::onProcessFixPosition(BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    float speed = work->getFloat(0x11000000);
    if ((float)fabs(speed) <= 0.0f) {
        return true;
    }
    float angle = work->getFloat(0x11000001);
    float rate = soSlow::getInstance()->isOn() ? soSlow::getInstance()->getRate() : 1.0f;
    float back = rate * item->getParamFloat(0x2938);
    float away = rate * item->getParamFloat(0x2939);
    if (angle > 0.0f && speed > 0.0f) {
        speed += away;
    } else if (angle <= 0.0f && speed <= 0.0f) {
        speed -= away;
    } else if (angle > 0.0f && speed <= 0.0f) {
        speed -= back;
    } else if (angle <= 0.0f && speed > 0.0f) {
        speed += back;
    }
    float nextAngle;
    float angleMax = item->getParamFloat(0x293A);
    float stop = item->getParamFloat(0x293B);
    if ((float)fabs(angle) < stop && (float)fabs(speed) < stop) {
        nextAngle = 0.0f;
        speed = nextAngle;
    } else {
        nextAngle = angle + speed * rate;
    }
    if (soSlow::getInstance()->isAdjust()) {
        if (nextAngle > angleMax) {
            nextAngle = angleMax;
            speed *= -0.9f;
        } else if (nextAngle < -angleMax) {
            nextAngle = -angleMax;
            speed *= -0.9f;
        }
    }
    work->setFloat(speed, 0x11000000);
    work->setFloat(nextAngle, 0x11000001);
    float power = item->m_moduleAccesser->getCollisionAttackModule().getPowerMul();
    power -= rate * item->getParamFloat(0x293D);
    if (power < 0.0f) {
        power = 0.0f;
    }
    item->m_moduleAccesser->getCollisionAttackModule().setPowerMul(power);
    Vec3f rot(0.0f, 0.0f, nextAngle);
    item->m_moduleAccesser->getModelModule().setNodeRotate(4, &rot);
    return true;
}

// Each attack check slows the spin (float work 0x11000000) down by a factor until it is zero.
void itSonansCustomizer::onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId) {
    soWorkManageModule& work = itWork(item);
    float speed = work.getFloat(0x11000000);
    if (!((float)fabs(speed) <= 0.0f)) {
        speed *= -1.0f;
        work.setFloat(speed, 0x11000000);
    }
}

void itSandbagCustomizer::onReset(BaseItem* item) { }

bool itSandbagCustomizer::isUseSpeedDamage(BaseItem* item) { return item->m_kind != 0x4f; }

// The hit frame goes into the int work 0x1000000B; the kind of damage (and its level, height and angle) picks the flinch
// motion the bag is thrown into.
bool itSandbagCustomizer::onDamage(BaseItem* item, int damageStatusKind, soDamageLog* damageLog) {
    soModuleAccesser* accesser = item->m_moduleAccesser;
    accesser->getWorkManageModule().setInt(static_cast<int>(damageLog->m_frame), 0x1000000B);
    int motion = -1;
    switch (damageStatusKind) {
    case 8:
        if (damageLog->m_height == 0) {
            motion = static_cast<int>(damageLog->m_level) + 0x17;
        } else if (damageLog->m_height == 2) {
            motion = static_cast<int>(damageLog->m_level) + 0x11;
        } else {
            motion = static_cast<int>(damageLog->m_level) + 0x14;
        }
        break;
    case 4:
        if (damageLog->m_angle > soValueAccesser::getConstantFloat(accesser, 0x7DF, 0) &&
            damageLog->m_angle < soValueAccesser::getConstantFloat(accesser, 0x7E0, 0)) {
            motion = 0x10;
        } else {
            motion = damageLog->m_height + 0xC;
        }
        break;
    case 5:
        motion = 0x10;
        break;
    case 7:
        motion = static_cast<int>(damageLog->m_level) + 8;
        break;
    case 9:
        motion = 0x1B;
        break;
    case 10:
        motion = 0x1B;
        break;
    case 1:
        motion = 0x1D;
        break;
    case 2:
        motion = 0x21;
        break;
    case 3:
        motion = 0x1D;
        break;
    case 6:
        motion = 0x23;
        break;
    case 14:
        motion = 0x23;
        break;
    }
    if (motion >= 0) {
        item->changeMotion(motion, false);
        return accesser->getStatusModule().changeStatusRequest(5, accesser);
    }
    return true;
}

// Bouncing off the ground in motions 11..16 drops the vertical speed.
void itSandbagCustomizer::onPreBound(BaseItem* item, Vec2f* speed, BaseItem::BoundMask mask) {
    if (mask & 1) {
        int motion = item->m_moduleAccesser->getMotionModule().getKind();
        if ((motion >= 12 && motion <= 16) || motion == 11) {
            speed->m_y = 0.0f;
        }
    }
}

bool itSandbagCustomizer::onProcessFixPosition(BaseItem* item) { return true; }

void itSandbagCustomizer::onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4) { }

bool itSandbagCustomizer::onNotifyEventCaptureStatus(BaseItem* item) { return false; }

// Fires a shot (item 0x3E) whose size, speed and ammunition cost follow the charge level (params 0x69AB-0x69B6 and
// 0x1B8A-0x1B9D).
u32 itSuperScopeCustomizer::onShoot(BaseItem* item, u32 charge, float lr, float) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        item->changeMotion(7, false);
        return 0;
    }
    Vec3f pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(1, false);
    pos.m_x += 5.0f * lr * item->getLinkOwnerScale();
    pos.m_z = 0.0f;
    int level;
    int paramIndex;
    BaseItem* shot = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0x3E), 0, item->m_taskId);
    if (shot != NULL) {
        shot->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        shot->setTeamOwnerTaskId(item);
        shot->updateOwnerScale(item);
        if (static_cast<int>(charge) <= item->getParamInt(0x69AB)) {
            level = 0;
        } else if (static_cast<int>(charge) <= item->getParamInt(0x69AC) * 8) {
            level = static_cast<int>(charge) / item->getParamInt(0x69AC) + 1;
        } else {
            level = 9;
        }
        if (level >= 0 && level <= 9) {
            paramIndex = level * 2;
            double speedParam = item->getParamFloat(0x1B8B + paramIndex);
            Vec3f speed(static_cast<float>(speedParam), 0.0f, 0.0f);
            speed.m_x *= lr;
            shot->m_moduleAccesser->getKineticModule().addSpeed(&speed, shot->m_moduleAccesser);
            float scale = item->getParamFloat(0x1B8A + paramIndex);
            shot->m_moduleAccesser->getPostureModule().setScale(scale);
            shot->m_moduleAccesser->getGroundModule().setShapeFlag(static_cast<soGroundShapeImpl::ShapeFlagId>(1), true, 0);
            shot->updateNodeSRT();
            shot->changeMotion(level, false);
            bullets -= item->getParamInt(0x69AD + level);
            if (bullets <= 0) {
                bullets = 0;
            }
        }
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

// A blank shot still uses up ammunition by how long it was charged (params 0x69AB-0x69B6).
u32 itSuperScopeCustomizer::onShootBlanks(BaseItem* item, u32 charge) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        int level;
        if (static_cast<int>(charge) <= item->getParamInt(0x69AB)) {
            level = 0;
        } else if (static_cast<int>(charge) <= item->getParamInt(0x69AC) * 8) {
            level = static_cast<int>(charge) / item->getParamInt(0x69AC) + 1;
        } else {
            level = 9;
        }
        if (level >= 0 && level <= 9) {
            bullets -= item->getParamInt(0x69AD + level);
            if (bullets < 0) {
                bullets = 0;
            }
            work.setInt(bullets, 0x10000000);
        }
    }
    return bullets;
}

int itSuperScopeCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// Shoots a fireball (item 0x19) from node 4 with a random speed (params 0x1482-0x1483) and angle (0x1484-0x1485).
u32 itFireFlowerCustomizer::onShoot(BaseItem* item, u32, float lr, float) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        return 0;
    }
    Vec3f pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(4, false);
    pos.m_z = 0.0f;
    BaseItem* shot = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0x19), 0, item->m_taskId);
    if (shot != NULL) {
        shot->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        shot->setTeamOwnerTaskId(item);
        shot->updateOwnerScale(item);
        float speedMin = shot->getParamFloat(0x1482);
        float speedMax = shot->getParamFloat(0x1483);
        float speed = speedMin + (speedMax - speedMin) * randf();
        float angleMin = shot->getParamFloat(0x1484);
        float angleMax = shot->getParamFloat(0x1485);
        float angle = angleMin + (angleMax - angleMin) * randf();
        Vec3f dir(0.0f, 0.0f, 0.0f);
        mtSinCosf(1.5707964f + -(0.017453292f * angle), &dir.m_y, &dir.m_x);
        dir.m_x *= speed * lr;
        dir.m_y *= speed;
        shot->m_moduleAccesser->getKineticModule().addSpeed(&dir, shot->m_moduleAccesser);
        if (--bullets <= 0) {
            bullets = 0;
            item->changeMotion(10, false);
        }
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

// The last shot plays the empty motion.
u32 itFireFlowerCustomizer::onShootBlanks(BaseItem* item, u32) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        if (--bullets <= 0) {
            bullets = 0;
            item->changeMotion(10, false);
        }
        work.setInt(bullets, 0x10000000);
    }
    return bullets;
}

int itFireFlowerCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

void itFireFlowerCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 2) {
        switch (action) {
        case 0:
            item->changeMotion(8, false);
            break;
        case 1:
            item->changeMotion(9, false);
            break;
        }
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(2, item->m_moduleAccesser);
    }
}

// Fires a shot (item 0x2D) from node 1; an empty gun plays the empty motion.
u32 itRayGunCustomizer::onShoot(BaseItem* item, u32, float lr, float) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        item->changeMotion(8, false);
        return 0;
    }
    Vec3f pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(1, false);
    float scale = item->getLinkOwnerScale();
    pos.m_x += 8.0f * lr * scale;
    pos.m_y += 1.6f * scale;
    pos.m_z = 0.0f;
    BaseItem* shot = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0x2D), 0, item->m_taskId);
    if (shot != NULL) {
        shot->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        shot->setTeamOwnerTaskId(item);
        shot->updateOwnerScale(item);
        Vec3f speed(5.0f * lr, 0.0f, 0.0f);
        shot->m_moduleAccesser->getKineticModule().addSpeed(&speed, shot->m_moduleAccesser);
        if (--bullets <= 0) {
            bullets = 0;
        }
        item->changeMotion(7, false);
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

// Firing without a shot uses up one bullet (int work 0x10000000) and returns what is left.
u32 itRayGunCustomizer::onShootBlanks(BaseItem* item, u32) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        bullets--;
        work.setInt(bullets, 0x10000000);
    }
    return bullets;
}

int itRayGunCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// The shot grows by a seventh of its speed every frame, between 0.001 and param 0x186A.
bool itRayGunShotCustomizer::onProcessFixPosition(BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    float scale = work->getFloat(0x11000000);
    scale += 0.14285715f * (float)fabs(item->getParamFloat(0x3EF));
    float max = item->getParamFloat(0x186A);
    if (scale > max) {
        scale = max;
    } else if (scale < 0.001f) {
        scale = 0.001f;
    }
    Vec3f nodeScale(scale, item->m_moduleAccesser->getPostureModule().getOwnerScale(), scale);
    item->m_moduleAccesser->getModelModule().setNodeScale(0, &nodeScale);
    work->setFloat(scale, 0x11000000);
    return true;
}

// Throws a ball (item 0xE) from node 4 at the given angle (degrees from up) and the speed in float work 0x11000000.
u32 itClackerCustomizer::onShoot(BaseItem* item, u32, float lr, float angle) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        item->changeMotion(7, false);
        return 0;
    }
    float scale = item->getLinkOwnerScale() - 1.0f;
    if (scale < 0.0f) {
        scale = 0.0f;
    }
    Vec3f offset(3.5f * scale, 0.0f, 0.0f);
    Vec3f pos;
    pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(4, &offset, false, false);
    pos.m_z = 0.0f;
    BaseItem* ball = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0xE), 0, item->m_taskId);
    if (ball != NULL) {
        ball->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        ball->setTeamOwnerTaskId(item);
        ball->updateOwnerScale(item);
        float speed = work->getFloat(0x11000000);
        Vec3f dir(0.0f, 0.0f, 0.0f);
        mtSinCosf(1.5707964f + -(0.017453292f * angle), &dir.m_y, &dir.m_x);
        dir.m_x *= speed * lr;
        dir.m_y *= speed;
        ball->m_moduleAccesser->getKineticModule().addSpeed(&dir, ball->m_moduleAccesser);
        if (bullets == 1) {
            ball->changeMotion(1, false);
        }
        if (--bullets <= 0) {
            bullets = 0;
        }
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

u32 itClackerCustomizer::onShootBlanks(BaseItem* item, u32) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        bullets--;
        work.setInt(bullets, 0x10000000);
    }
    return bullets;
}

int itClackerCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// Swinging the stick launches a shot (item 0x30) from node 2; swing kinds 0 and 1 have their own power and speed params.
u32 itRipStickCustomizer::onShoot(BaseItem* item, u32 kind, float lr, float) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        return 0;
    }
    Vec3f pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(2, false);
    pos.m_z = 0.0f;
    BaseItem* shot = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0x30), 0, item->m_taskId);
    if (shot != NULL) {
        shot->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        shot->setTeamOwnerTaskId(item);
        shot->updateOwnerScale(item);
        float power = 1.0f;
        Vec3f speed(lr * item->getParamFloat(0x189C), 0.0f, 0.0f);
        switch (kind) {
        case 0:
            power = item->getParamFloat(0x189F);
            speed.m_x *= item->getParamFloat(0x189D);
            break;
        case 1:
            power = item->getParamFloat(0x18A0);
            speed.m_x *= item->getParamFloat(0x189E);
            break;
        }
        shot->throwAttack(lr, &speed, power);
        if (--bullets <= 0) {
            bullets = 0;
        }
        item->changeMotion(7, false);
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

u32 itRipStickCustomizer::onShootBlanks(BaseItem* item, u32) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        bullets--;
        work.setInt(bullets, 0x10000000);
    }
    return bullets;
}

int itRipStickCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// Swinging the rod launches a star (item 0x3B) from node 2; swing kinds 0 and 1 have their own power and speed params.
u32 itStarRodCustomizer::onShoot(BaseItem* item, u32 kind, float lr, float) {
    soWorkManageModule* work = &itWork(item);
    int bullets = work->getInt(0x10000000);
    if (bullets <= 0) {
        return 0;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 2) {
        return 0;
    }
    Vec3f pos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(2, false);
    pos.m_z = 0.0f;
    BaseItem* star = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &pos, lr, static_cast<itKind>(0x3B), 0, item->m_taskId);
    if (star != NULL) {
        star->m_moduleAccesser->getGroundModule().setTestCollStop(true, 0);
        star->setTeamOwnerTaskId(item);
        star->updateOwnerScale(item);
        Vec3f speed(2.6f * lr, 0.0f, 0.0f);
        float power = 1.0f;
        switch (kind) {
        case 0:
            power = item->getParamFloat(0x1AF7);
            speed.m_x *= item->getParamFloat(0x1AF5);
            break;
        case 1:
            power = item->getParamFloat(0x1AF8);
            speed.m_x *= item->getParamFloat(0x1AF6);
            break;
        }
        star->throwAttack(lr, &speed, power);
        if (bullets > 0 && --bullets == 0) {
            item->m_moduleAccesser->getMotionModule().addOtherAnim(0, 8, false, 0.0f, 1.0f);
            item->m_moduleAccesser->getMotionModule().setOtherAnimRate(0, 0.0f);
            item->m_moduleAccesser->getMotionModule().setOtherAnimFrame(1.0f, 0);
        }
    }
    work->setInt(bullets, 0x10000000);
    return bullets;
}

// The last star plays the empty motion (other anim 8) frozen on its first frame.
u32 itStarRodCustomizer::onShootBlanks(BaseItem* item, u32) {
    soWorkManageModule& work = itWork(item);
    int bullets = work.getInt(0x10000000);
    if (bullets > 0) {
        if (--bullets <= 0) {
            item->m_moduleAccesser->getMotionModule().addOtherAnim(0, 8, false, 0.0f, 1.0f);
            item->m_moduleAccesser->getMotionModule().setOtherAnimRate(0, 0.0f);
            item->m_moduleAccesser->getMotionModule().setOtherAnimFrame(1.0f, 0);
        }
        work.setInt(bullets, 0x10000000);
    }
    return bullets;
}

int itStarRodCustomizer::onGetBullet(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// Swing actions while held: 0x64 plays the swing motion, 0x65 the dash swing.
void itStarRodCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 2) {
        switch (action) {
        case 0x64:
            item->changeMotion(7, false);
            break;
        case 0x65:
            item->changeMotion(1, false);
            break;
        }
    }
}

void itBeamSwordCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 2) {
        switch (action) {
        case 0x64:
            item->changeMotion(2, false);
            break;
        case 0x65:
            item->changeMotion(1, false);
            break;
        }
    }
}

void itFigureCustomizer::onConstruct(BaseItem* item) { }

// The trophy id is the item's variation (1 when it is not a valid trophy).
static inline u32 itGetFigureId(BaseItem* item) {
    u32 id = item->m_variation;
    return itManager::getInstance()->m_figureManager->isValidFigureId(id) ? id : 1;
}

void itFigureCustomizer::onReset(BaseItem* item) {
    itFigureManager* manager = itManager::getInstance()->m_figureManager;
    if (manager->preloadFigureTex(itGetFigureId(item), true)) {
        itWork(item).onFlag(0x12000003);
    }
}

void itFigureCustomizer::onDestruct(BaseItem* item) {
    itFigureManager* manager = itManager::getInstance()->m_figureManager;
    u32 id = itGetFigureId(item);
    if (itWork(item).isFlag(0x12000003)) {
        manager->unloadFigureTex(id, true);
    }
}

// Once the trophy's texture archive is loaded, its texture replaces the item's and the node offset and scale of
// onProcessFixPosition are computed from the texture's size.
void itFigureCustomizer::onRenderPre(BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    if (!work->isFlag(0x12000002)) {
        itFigureManager* manager = itManager::getInstance()->m_figureManager;
        u32 id = itGetFigureId(item);
        nw4r::g3d::ResFileData* texFile = manager->getTexFile(id);
        if (texFile != NULL) {
            const char* texName = manager->getTexName(id);
            if (texName != NULL) {
                if (work->getFloat(0x11000002) <= 0.0f) {
                    nw4r::g3d::ResFile file(texFile);
                    nw4r::g3d::ResFile::Init(&file);
                    nw4r::g3d::ResTex tex = file.GetResTex(texName);
                    if (tex.IsValid()) {
                        Vec2f size;
                        size.m_x = 0.01724138f * tex.ref().m_width;
                        size.m_y = 0.011160715f * tex.ref().m_height;
                        Vec2f offset;
                        Vec2f scale;
                        if (manager->getOffsetAndScale(id, &offset, &scale)) {
                            scale.m_x *= size.m_x;
                            scale.m_y *= size.m_y;
                            Vec2f base(0.0f, 0.0f);
                            work->setFloat(offset.m_x + base.m_x, 0x11000000);
                            work->setFloat(offset.m_y + base.m_y, 0x11000001);
                            work->setFloat(scale.m_x, 0x11000002);
                            work->setFloat(scale.m_y, 0x11000003);
                        }
                    }
                }
                item->m_moduleAccesser->getModelModule().changeMaterialTex(&item->m_moduleAccesser->getResourceModule(), "Collection101_XLU", texName, texFile);
                work->onFlag(0x12000002);
            }
        }
    }
}

// The trophy texture is preloaded once the archive list has room; while its float work 0x11000002 is positive the
// trophy node is moved and scaled by the works.
class itFigureArchive;

template s32 soArrayList<itFigureArchive*, 64>::size() const;
template s32 soArrayList<itFigureArchive*, 64>::capacity() const;

bool itFigureCustomizer::onProcessFixPosition(BaseItem* item) {
    itFigureManager* manager = itManager::getInstance()->m_figureManager;
    soWorkManageModule* work = &itWork(item);
    if (!work->isFlag(0x12000003)) {
        bool full = false;
        int capacity = manager->m_archives.capacity();
        if (manager->m_archives.size() >= capacity || manager->m_archives.size() >= manager->m_preloadMax) {
            full = true;
        }
        if (!full) {
            if (manager->preloadFigureTex(itGetFigureId(item), true)) {
                work->onFlag(0x12000003);
            }
        }
    }
    if (work->getFloat(0x11000002) > 0.0f) {
        float y = work->getFloat(0x11000001);
        Vec3f translate(work->getFloat(0x11000000), y, 3.351592f);
        float scaleY = work->getFloat(0x11000003);
        Vec3f scale(work->getFloat(0x11000002), scaleY, 1.0f);
        soModelModule* model = &item->m_moduleAccesser->getModelModule();
        model->setNodeTranslate(2, &translate);
        model->setNodeScale(2, &scale);
        item->updateNodeSRT();
    }
    return true;
}

// A trophy that touches the Home-Run Contest sandbag is entered on the stage and removed.
// TODO: clean up - the original falls off the end after removing the trophy (no return value on that path).
bool itFigureCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    gfTask* task = gfTask::getTask(searchHitTaskId);
    if (task == NULL) {
        return false;
    }
    BaseItem* hit;
    if (task->m_taskCategory == gfTask::Category_Item && (hit = dynamic_cast<BaseItem*>(task)) != NULL && hit->m_kind == 0x4F) {
        if (g_Stage != NULL && g_Stage->m_stageKind == Stages::HomeRunContest) {
            static_cast<stHomerun*>(g_Stage)->entryFigure(item->m_instanceId, item->m_kind, item->m_variation);
        }
        item->requestLost();
    } else {
        return false;
    }
}

void itFigureCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    soWorkManageModule* work = &itWork(item);
    switch (action) {
    case 0:
        work->onFlag(0x12000000);
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(3, item->m_moduleAccesser);
        break;
    case 1:
        work->onFlag(0x12000001);
        work->offFlag(0x12000008);
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(8, item->m_moduleAccesser);
        break;
    }
}

static inline cmPhotoController* itGetPhotoController() {
    gfCameraController* cm = !CameraController::getInstance() ? 0 :
        CameraController::getInstance()->getCameraController(CameraController::Photo);
    return static_cast<cmPhotoController*>(cm);
}

// Hides an item kind's items while the photo mode runs (the Nintendogs and the Dragoon sight).
class itPhotoCallBack : public cmPhotoCallBack {
public:
    itPhotoCallBack(itKind kind) : m_kind(kind) { }
    virtual ~itPhotoCallBack() { }
    virtual void photoMoved();
    virtual void photoExit(bool* show);

    itKind m_kind; // 0xC
};
static_assert(sizeof(itPhotoCallBack) == 0x10, "Class is wrong size!");

// TODO: clean up - placeholder pair type and names (the same static pair pattern as so_sinit_pair_*.cpp); replace with
// the real static object type once its owner is identified.
struct itCustomizerSinitPair {
    s32 m_a;
    s32 m_b;
    itCustomizerSinitPair(s32 a, s32 b) : m_a(a), m_b(b) { }
};

itCustomizerSinitPair lbl_27_bss_6440(0xFF, 0);
itCustomizerSinitPair lbl_27_bss_6448(0xFF, 1);
// TODO: clean up - placeholder names of the two photo callbacks (from their bss labels).
itPhotoCallBack lbl_27_bss_6460(Item_Assist_Nintendogs_Hi);
itPhotoCallBack lbl_27_bss_6480(Item_Dragoon_Sight);

void itNintendogsHiCustomizer::onConstruct(BaseItem* item) {
    cmPhotoController* photo = itGetPhotoController();
    if (photo) {
        photo->addCallBack(&lbl_27_bss_6460);
    }
}

void itNintendogsHiCustomizer::onDestruct(BaseItem* item) {
    cmPhotoController* photo = itGetPhotoController();
    if (photo) {
        photo->removeCallBack(&lbl_27_bss_6460);
    }
}

// Keeps the item at its offset (float works 0x11000000-0x11000002) in front of the camera, facing it, with the depth
// and the model scale adjusted to the camera's field of view and near distance.
void itNintendogsHiCustomizer::onProcessFixCamera(BaseItem* item) {
    soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
    soWorkManageModule* work = &itWork(item);
    gfCamera* camera = gfCameraManager::getManager() != NULL ? gfCameraManager::getManager()->getCamera(0) : NULL;
    if (camera != NULL) {
        Vec3f offset(work->getFloat(0x11000000), work->getFloat(0x11000001), work->getFloat(0x11000002));
        Matrix mtx(true);
        static_cast<nw4r::math::_MTX34&>(mtx) = camera->m_inverseViewMatrix;
        float baseTan = tanf(0.5235988f);
        float cameraTan = tanf(camera->unkD0);
        float ratio = cameraTan <= 0.0f ? 1.0f : baseTan / cameraTan;
        offset.m_z *= ratio * ratio;
        if (camera->m_near > 5.0f) {
            float scale = camera->m_near / 5.0f;
            offset.m_z *= scale;
            item->setModelScale(scale);
        }
        Vec3f pos;
        mtx.mulPos(&offset, &pos);
        Vec3f cameraRot;
        mtx.getRotate(&cameraRot);
        posture->setPos(&pos);
        Vec3f rot(57.29578f * cameraRot.m_x, 57.29578f * cameraRot.m_y, 57.29578f * cameraRot.m_z);
        rot.m_y -= 90.0f;
        posture->setRot(&rot, 0);
        item->updateNodeSRT();
    }
}

// The spring events whose top position (and shoot parameters) are filled in after construction.
struct itSpringTopEventArgs : public soGimmickSpringEventArgs {
    itSpringTopEventArgs(Gimmick::EventKind kind) : soGimmickSpringEventArgs(kind, 0) { }
};

// Entering status 9 or 0xC, or status 6 from 8 or 0xB, shoots whoever stands on the spring.
void itSpringCustomizer::onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (statusKind == 9 || statusKind == 0xC || (statusKind == 6 && (prevStatusKind == 8 || prevStatusKind == 0xB))) {
        itSpringTopEventArgs args(Gimmick::Spring_Event_Shoot);
        Vec3f rot = item->m_moduleAccesser->getPostureModule().getRot(0);
        args.m_topPos = moduleAccesser->getModelModule().getNodeGlobalPosition(4, false);
        args.m_bounce = item->getParamFloat(0x1AC2);
        args.m_rot = rot.m_z;
        item->presentEventGimmick(&args, -1);
    }
}

// While the spring is in status 8 or 0xB it tells the gimmicks where its top (node 4) is.
bool itSpringCustomizer::onProcessFixPosition(BaseItem* item) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 8 ||
        item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 0xB) {
        itSpringTopEventArgs args(Gimmick::Spring_Event_Pos);
        args.m_topPos = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(4, false);
        item->presentEventGimmick(&args, -1);
    }
    return true;
}

// The spring is pressed (status 8 on the ground, 0xB in the air) and reports its top position.
void itSpringCustomizer::onNotifyEventGimmick(BaseItem* item, soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    if (kind == Gimmick::Event_Exit || kind <= 0x16 || kind >= 0x1A) {
        return;
    }
    switch (kind) {
    case Gimmick::Spring_Event_On:
        if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 6 &&
            (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 8 ||
             item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 0xB)) {
            int status = 8;
            if (item->m_moduleAccesser->getSituationModule().getKind() == 0 &&
                item->m_moduleAccesser->getGroundModule().isTouch(static_cast<grCollStatus::TouchMask>(8), 0)) {
                status = 0xB;
            }
            item->m_moduleAccesser->getStatusModule().changeStatusRequest(status, item->m_moduleAccesser);
        }
        static_cast<soGimmickSpringEventArgs*>(eventInfo)->m_topPos =
            item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(4, false);
        break;
    }
}

// The spring turns to face what it hits (while flag 0x12000001 is set) and presses when the touch is accepted.
bool itSpringCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 6) {
        return false;
    }
    if (itWork(item).isFlag(0x12000001)) {
        gfTask* task = gfTask::getTask(searchHitTaskId);
        StageObject* target = task != NULL ? dynamic_cast<StageObject*>(task) : NULL;
        if (target != NULL) {
            Vec3f targetPos = soExternalValueAccesser::getPos(target);
            Vec3f pos = item->getPos();
            float itemX = pos.m_x;
            float lr = targetPos.m_x >= itemX ? 1.0f : -1.0f;
            item->m_moduleAccesser->getPostureModule().setLr(lr);
            item->m_moduleAccesser->getPostureModule().updateRotYLr();
            Vec3f rot(0.0f, 0.0f, -90.0f * lr);
            item->m_moduleAccesser->getPostureModule().setRot(&rot, 0);
        }
    }
    if (item->sendTouchMessage(searchHitTaskId, searchHitPos, item->getParamFloat(0x1AC3))) {
        int status = 8;
        if (item->m_moduleAccesser->getSituationModule().getKind() == 0) {
            status = 0xB;
        }
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(status, item->m_moduleAccesser);
    }
    return false;
}

// The gimmick event (kind 0x34) the spring sends on pickup and removal.
struct itSpringGimmickEventArgs : public soGimmickEventArgs {
    itSpringGimmickEventArgs() : soGimmickEventArgs(static_cast<Gimmick::EventKind>(0x34), 0) { }
};

bool itSpringCustomizer::onHave(BaseItem* item, int) {
    itSpringGimmickEventArgs args;
    item->presentEventGimmick(&args, -1);
    return true;
}

void itSpringCustomizer::onDestruct(BaseItem* item) {
    itSpringGimmickEventArgs args;
    item->presentEventGimmick(&args, -1);
}

bool itWarioBikeCustomizer::onRemoveModelConstraint(BaseItem* item, int) { return false; }

// Link event 0x840 (HYPOTHESIS: the bike is broken up) takes parameter 2 as its float argument and removes the bike.
void itWarioBikeCustomizer::onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4) {
    switch (*static_cast<int*>(unk1)) {
    case 0x840:
        static_cast<float*>(unk1)[2] = item->getParamFloat(2);
        item->remove();
        break;
    }
}

void itWarioBikeCustomizer::onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    soGroundModule* ground = &item->m_moduleAccesser->getGroundModule();
    ground->setShapeFlag(static_cast<soGroundShapeImpl::ShapeFlagId>(8), true, 0);
    if (prevStatusKind == 2 && statusKind != 2 && statusKind != 6) {
        ground->update(1);
        ground->testGround(0);
        item->updateNodeSRT();
    }
}

bool itChewingCustomizer::onHave(BaseItem* item, int) { return !itWork(item).isFlag(0x12000009); }

// Shown again when the status changes to 2 (except from statuses 2 and 6).
void itChewingCustomizer::onNotifyEventChangeStatus(BaseItem* item, int prevStatus, int status, const soStatusData*, soModuleAccesser*) {
    if (prevStatus == 2) {
        return;
    }
    if (prevStatus == 6) {
        return;
    }
    if (status != 2) {
        return;
    }
    item->setVisibilityWhole((u8)1);
}

template <class T>
static inline T* itCastTask(u32 taskId) {
    if (taskId == 0xFFFFFFFF) {
        return NULL;
    }
    gfTask* task = gfTask::getTask(taskId);
    if (task != NULL) {
        return dynamic_cast<T*>(task);
    }
    return NULL;
}

// The item ignores its thrower (int work 0x10000000) and the thrower's second team.
static inline bool itIsOtherTeam(BaseItem* item, const soCollisionLog* collisionLog) {
    u32 throwerId = itWork(item).getInt(0x10000000);
    if (collisionLog->m_taskId == throwerId) {
        return false;
    }
    if (throwerId != 0xFFFFFFFF) {
        gfTask* task = gfTask::getTask(throwerId);
        StageObject* thrower = task != NULL ? dynamic_cast<StageObject*>(task) : NULL;
        if (thrower != NULL) {
            int team = soExternalValueAccesser::getTeam2ndNo(thrower);
            if (team != -1) {
                u32 targetId = collisionLog->m_taskId;
                if (targetId != 0xFFFFFFFF) {
                    // The original tests the thrower's task here instead of the target's (copy-paste slip).
                    gfTask* targetTask = gfTask::getTask(targetId);
                    StageObject* target = task != NULL ? dynamic_cast<StageObject*>(targetTask) : NULL;
                    if (target != NULL) {
                        int targetTeam = soExternalValueAccesser::getTeam2ndNo(target);
                        if (targetTeam != -1 && targetTeam == team) {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool itChewingCustomizer::onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog) {
    return itIsOtherTeam(item, collisionLog);
}

// A gum hit on a fighter (not in status 0x102) sticks to it at the hit node and takes its holder's team.
bool itChewingCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos) {
    soWorkManageModule* work = &itWork(item);
    gfTask* task = gfTask::getTask(searchHitTaskId);
    if (task == NULL || task->m_taskCategory != gfTask::Category_Fighter) {
        work->offFlag(0x22000005);
        return false;
    }
    Fighter* fighter = dynamic_cast<Fighter*>(task);
    if (fighter == NULL || soExternalValueAccesser::getStatusKind(fighter) == 0x102) {
        work->offFlag(0x22000005);
        return false;
    }
    work->onFlag(0x12000009);
    u32 ownerId = 0xFFFFFFFF;
    if (item->m_moduleAccesser->getLinkModule().isLink(3)) {
        ownerId = item->m_moduleAccesser->getLinkModule().getParentTaskId(3);
    }
    item->have(searchHitTaskId, ftExternalValueAccesser::getNodeIdFromHitNo(searchHitCollisionIndex), -1);
    if (ownerId != 0xFFFFFFFF) {
        item->setTeamOwnerTaskId(ownerId);
    }
    return true;
}

bool itChewingCustomizer::onReflect(BaseItem* item) {
    itWork(item).setInt(-1, 0x10000000);
    return false;
}

void itSmokeScreenCustomizer::onNotifyEventChangeStatus(BaseItem* item, int prevStatus, int status, const soStatusData*, soModuleAccesser*) {
    if (prevStatus == 2) {
        return;
    }
    if (prevStatus == 6) {
        return;
    }
    if (status != 2) {
        return;
    }
    item->setVisibilityWhole((u8)1);
}

// TODO: clean up - the sync-visibility byte at 0x3D27 of BaseItem is written by hand (it_item.cpp reads it the same way).
void itSmokeScreenCustomizer::onReset(BaseItem* item) { *(reinterpret_cast<u8*>(item) + 0x3D27) = 0; }

bool itSmokeScreenCustomizer::onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog) {
    return itIsOtherTeam(item, collisionLog);
}

// A fighter caught in the smoke holds the item at the node it was hit; the item takes the team of its holder.
bool itSmokeScreenCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos) {
    soWorkManageModule* work = &itWork(item);
    gfTask* task = gfTask::getTask(searchHitTaskId);
    if (task == NULL || task->m_taskCategory != gfTask::Category_Fighter) {
        work->offFlag(0x22000005);
        return false;
    }
    work->onFlag(0x12000009);
    item->have(searchHitTaskId, ftExternalValueAccesser::getNodeIdFromHitNo(searchHitCollisionIndex), -1);
    if (item->m_moduleAccesser->getLinkModule().isLink(3)) {
        u32 ownerId = item->m_moduleAccesser->getLinkModule().getParentTaskId(3);
        if (ownerId != 0xFFFFFFFF) {
            item->setTeamOwnerTaskId(ownerId);
        }
    }
    return true;
}

bool itSmokeScreenCustomizer::onReflect(BaseItem* item) {
    itWork(item).setInt(-1, 0x10000000);
    return false;
}

void itSmartBombCustomizer::onReset(BaseItem* item) { *(reinterpret_cast<u8*>(item) + 0x3D27) = 0; }

// Only fighters that are not in status 0x102 can be caught; otherwise the touch flag is cleared.
bool itMetroidCustomizer::onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog) {
    int taskId = collisionLog->m_taskId;
    soWorkManageModule* work = &itWork(item);
    gfTask* task = gfTask::getTask(taskId);
    if (task == NULL || task->m_taskCategory != gfTask::Category_Fighter) {
        work->offFlag(0x22000005);
        return false;
    }
    Fighter* fighter = dynamic_cast<Fighter*>(task);
    if (fighter == NULL || soExternalValueAccesser::getStatusKind(fighter) == 0x102) {
        work->offFlag(0x22000005);
        return false;
    }
    return true;
}

// A fighter caught by the Metroid is held at its Metroid node (any other target at no node).
bool itMetroidCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    gfTask* task = gfTask::getTask(searchHitTaskId);
    if (task == NULL) {
        return false;
    }
    int nodeId = -1;
    if (dynamic_cast<Fighter*>(task) != NULL) {
        nodeId = ftExternalValueAccesser::getMetroidNodeId();
    }
    itWork(item).onFlag(0x12000009);
    item->have(searchHitTaskId, nodeId, -1);
    return true;
}

// Entering status 2 while linked to node 3 sets the link attribute 7 off.
void itMetroidCustomizer::onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (statusKind == 2 && item->m_moduleAccesser->getLinkModule().isLink(3)) {
        item->m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(7), false);
    }
}

bool itMetroidCustomizer::onHave(BaseItem* item, int) { return false; }

// While the global slow motion lets objects move, a Metroid latched onto a fighter in status 0x102 drops off.
bool itMetroidCustomizer::onProcessFixPosition(BaseItem* item) {
    if (!soSlow::getInstance()->isAdjust()) {
        return true;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 2) {
        return true;
    }
    if (item->m_moduleAccesser->getLinkModule().isLink(3)) {
        u32 parentId = item->m_moduleAccesser->getLinkModule().getParentTaskId(3);
        gfTask* task = parentId != 0xFFFFFFFF ? gfTask::getTask(parentId) : NULL;
        Fighter* fighter = task != NULL ? dynamic_cast<Fighter*>(task) : NULL;
        if (fighter != NULL && soExternalValueAccesser::getStatusKind(fighter) == 0x102) {
            Vec3f speed(0.0f, 0.0f, 0.0f);
            item->fall(&speed, 1.0f);
        }
    }
    return true;
}

bool itTuchCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    item->sendTouchMessage(searchHitTaskId, searchHitPos, 0.0f);
    return false;
}

bool itThunderCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    item->sendTouchMessage(searchHitTaskId, searchHitPos, 0.0f);
    return false;
}

int itThunderCustomizer::onResult(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// A direct hit (outside status 6) sends the touch message to the attacker's owner.
bool itMetalBlockCustomizer::onDamage(BaseItem* item, int damageStatusKind, soDamageLog* damageLog) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 6 && damageLog->m_isAttackDirect) {
        Vec3f pos = item->m_moduleAccesser->getPostureModule().getPos();
        item->sendTouchMessage(damageLog->m_attackerTeamOwnerId, &pos, 0.0f);
    }
    return true;
}

void itRobotGyroCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (action == 0) {
        itWork(item).setFloat(rate, 0x11000000);
    }
}

bool itRobotGyroCustomizer::onProcessFixPosition(BaseItem* item) { return true; }

void itDragoonSetCustomizer::onReset(BaseItem* item) {
    if (CameraController::getInstance()) {
        CameraController::getInstance()->setDisableZoomStart();
    }
}

void itDragoonSetCustomizer::onDestruct(BaseItem* item) {
    if (CameraController::getInstance()) {
        CameraController::getInstance()->setDisableZoomEnd();
    }
}

// In motion 3 the camera is forced onto the point given by the float work 0x11000007 / 0x11000008.
void itDragoonSetCustomizer::onProcessHit(BaseItem* item) {
    if (item->m_moduleAccesser->getMotionModule().getKind() == 3) {
        soWorkManageModule* work = &itWork(item);
        float y = work->getFloat(0x11000008);
        float x = work->getFloat(0x11000007);
        Vec3f target(x, y, 0.0f);
        item->m_moduleAccesser->getCameraModule().updateForce(0, &Vec3f(target), &Vec3f(target));
    }
}

// The set steers the camera's aim point by the stick (params 0x13BA-0x13BF, faster the further the camera is) inside
// the camera range; the attack button sets flag 0x12000000.
bool itDragoonSetCustomizer::onProcessFixPosition(BaseItem* item) {
    if (!soSlow::getInstance()->isAdjust()) {
        return true;
    }
    if (item->m_moduleAccesser->getMotionModule().getKind() != 2) {
        return true;
    }
    soWorkManageModule* work = &itWork(item);
    soControllerModule* controller = &item->m_moduleAccesser->getControllerModule();
    Vec2f offset(work->getFloat(0x11000000), work->getFloat(0x11000001));
    cmAIController* cameraController = g_cmAIController;
    if (cameraController == NULL) {
        return false;
    }
    gfCamera* camera = CameraController::getInstance()->getCameraInternal();
    if (camera == NULL) {
        return false;
    }
    Vec3f target(0.0f, 0.0f, 0.0f);
    Vec3f center(0.0f, 0.0f, 0.0f);
    target = camera->m_targetPos;
    center = camera->m_centerPos;
    float speedMin = item->getParamFloat(0x13BA);
    float speedAdd = item->getParamFloat(0x13BB);
    float depth = 0.002f * (float)fabs(center.m_z);
    depth = nw4r::math::FSelect(depth - 0.0f, depth, 0.0f);
    depth = nw4r::math::FSelect(depth - 1.0f, 1.0f, depth);
    float speed = speedMin + speedAdd * depth;
    offset.m_x += speed * (controller->getStickX() * item->getParamFloat(0x13BC));
    offset.m_y += speed * (controller->getStickY() * item->getParamFloat(0x13BD));
    Vec3f pos(offset.m_x + target.m_x, offset.m_y + target.m_y, 0.0f);
    Vec2f margin(item->getParamFloat(0x13BE), item->getParamFloat(0x13BF));
    Vec3f posMin(cameraController->unk16C.m_left - margin.m_x, cameraController->unk16C.m_down - margin.m_y, 0.0f);
    Vec3f posMax(cameraController->unk16C.m_right + margin.m_x, cameraController->unk16C.m_up + margin.m_y, 0.0f);
    pos.m_x = pos.m_x - posMin.m_x >= 0.0f ? pos.m_x : posMin.m_x;
    pos.m_y = pos.m_y - posMin.m_y >= 0.0f ? pos.m_y : posMin.m_y;
    pos.m_x = pos.m_x - posMax.m_x >= 0.0f ? posMax.m_x : pos.m_x;
    pos.m_y = pos.m_y - posMax.m_y >= 0.0f ? posMax.m_y : pos.m_y;
    work->setFloat(pos.m_x - target.m_x, 0x11000000);
    work->setFloat(pos.m_y - target.m_y, 0x11000001);
    work->setFloat(pos.m_x, 0x11000007);
    work->setFloat(pos.m_y, 0x11000008);
    soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
    Vec3f itemPos(pos.m_x, pos.m_y, posture->getPos().m_z);
    posture->setPos(&itemPos);
    item->updateNodeSRT();
    if (controller->getTrigger() & soController::getButtonMask(soController::Pad_Button_Attack)) {
        work->onFlag(0x12000000);
    }
    return true;
}

void itDragoonSetCustomizer::onRenderDebug(BaseItem* item) {
    int kind = item->m_moduleAccesser->getMotionModule().getKind();
    if (kind == 1) {
        return;
    }
}

void itDragoonSightCustomizer::onConstruct(BaseItem* item) {
    cmPhotoController* photo = itGetPhotoController();
    if (photo) {
        photo->addCallBack(&lbl_27_bss_6480);
    }
}

// The sight starts with its two frame animations stopped (the second one on frame 1 in widescreen) and its 2D effect.
void itDragoonSightCustomizer::onReset(BaseItem* item) {
    soMotionModule* motion = &item->m_moduleAccesser->getMotionModule();
    motion->addOtherAnim(0, 1, false, 0.0f, 1.0f);
    motion->setOtherAnimRate(0, 0.0f);
    motion->setOtherAnimFrame(0.0f, 0);
    motion->addOtherAnim(1, 2, false, 0.0f, 1.0f);
    motion->setOtherAnimRate(1, 0.0f);
    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen == 1) {
        motion->setOtherAnimFrame(1.0f, 1);
    } else {
        motion->setOtherAnimFrame(0.0f, 1);
    }
    Vec3f pos;
    Vec3f rot;
    rot.m_x = 0.0f;
    rot.m_y = 0.0f;
    rot.m_z = 0.0f;
    pos.m_x = 0.0f;
    pos.m_y = 0.0f;
    pos.m_z = 0.0f;
    item->m_moduleAccesser->getEffectModule().req2D(static_cast<EfID>(0x70), &pos, &rot, 1.0f, 4);
}

void itDragoonSightCustomizer::onDestruct(BaseItem* item) {
    item->m_moduleAccesser->getEffectModule().killAll(4, false, false);
    cmPhotoController* photo = itGetPhotoController();
    if (photo) {
        photo->removeCallBack(&lbl_27_bss_6480);
    }
}

// Lost when the link event 0x3D arrives with argument 7.
void itDragoonSightCustomizer::onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4) {
    if (*static_cast<int*>(unk1) == 0x3d && unk4 == 7) {
        item->requestLost();
    }
}

// The sight is drawn on screen at the point its Dragoon set (item 0x15) aims at; it disappears once the set fires.
bool itDragoonSightCustomizer::onProcessFixPosition(BaseItem* item) {
    Vec3f translate(0.0f, 0.0f, 0.0f);
    BaseItem* creater = item->getCreaterItem();
    if (creater != NULL && creater->m_kind == Item_Dragoon_Set) {
        soWorkManageModule* work = &itWork(creater);
        if (work->isFlag(0x12000000)) {
            item->remove();
            return false;
        }
        if (g_cmAIController == NULL) {
            return false;
        }
        gfCamera* camera = CameraController::getInstance()->getCameraInternal();
        if (camera == NULL) {
            return false;
        }
        Vec3f target(0.0f, 0.0f, 0.0f);
        target = camera->m_targetPos;
        Vec2f offset(work->getFloat(0x11000000), work->getFloat(0x11000001));
        Vec3f pos(offset.m_x + target.m_x, offset.m_y + target.m_y, 0.0f);
        gfCamera* screenCamera = gfCameraManager::getManager() != NULL ? gfCameraManager::getManager()->getCamera(0) : NULL;
        if (screenCamera == NULL) {
            return false;
        }
        Vec2f screen(0.0f, 0.0f);
        screenCamera->calcProjection3Dto2D(&pos, &screen);
        Vec2f scale;
        if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen == 1) {
            scale.m_x = 0.12f;
            scale.m_y = 0.086f;
        } else {
            scale.m_x = 0.086f;
            scale.m_y = 0.086f;
        }
        float viewport[6];
        viewport[0] = screenCamera->m_viewportX;
        viewport[1] = screenCamera->m_viewportY;
        viewport[2] = screenCamera->m_viewportWidth;
        viewport[3] = screenCamera->m_viewportHeight;
        viewport[4] = screenCamera->m_viewportNear;
        viewport[5] = screenCamera->m_viewportFar;
        translate.m_x = scale.m_x * (screen.m_x - viewport[2] / 2.0f);
        translate.m_y = scale.m_y * -(screen.m_y - viewport[3] / 2.0f);
        Vec3f center(0.0f, 0.0f, 0.0f);
        center = camera->m_centerPos;
        float depth = (float)fabs(center.m_z);
        float frame = 1.0f - 0.002f * depth;
        float frameMin = 0.0f;
        float frameMax = 1.0f;
        float diff = frame - frameMin;
        frame = nw4r::math::FSelect(diff, frame, frameMin);
        diff = frame - frameMax;
        frame = nw4r::math::FSelect(diff, frameMax, frame);
        item->m_moduleAccesser->getMotionModule().setOtherAnimFrame(frame, 0);
    }
    soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
    Vec3f zero(0.0f, 0.0f, 0.0f);
    posture->setPos(&zero);
    item->m_moduleAccesser->getModelModule().setNodeTranslate(2, &translate);
    item->updateNodeSRT();
    return true;
}

// The link event (kind 0x451) the Warp Star sends its rider once.
struct itWarpstarLinkEventArgs : public soLinkEventArgs {
    itWarpstarLinkEventArgs() : soLinkEventArgs(0x451) { }
};

// In motion 3 the star flies sideways by the stick (param 0x1D1A) and tells its rider once.
bool itWarpstarCustomizer::onProcessFixPosition(BaseItem* item) {
    if (!soSlow::getInstance()->isAdjust()) {
        return true;
    }
    if (item->m_moduleAccesser->getMotionModule().getKind() != 3) {
        return true;
    }
    soWorkManageModule* work = &itWork(item);
    soControllerModule* controller = &item->m_moduleAccesser->getControllerModule();
    itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
    Vec3f speed(0.0f, 0.0f, 0.0f);
    float speedMul = item->getParamFloat(0x1D1A);
    float stick = controller->getStickX();
    speed.m_x = stick * speedMul;
    kinetic.clearSpeed(true, item->m_moduleAccesser);
    kinetic.addSpeed(&speed, item->m_moduleAccesser);
    if (!work->isFlag(0x12000000)) {
        itWarpstarLinkEventArgs args;
        item->m_moduleAccesser->getLinkModule().sendEventParents(3, args);
        work->onFlag(0x12000000);
    }
    return true;
}

// Actions 0-3 play the swing motions (0-2 at the given rate); 4 and 5 grow and restore the fan.
void itHarisenCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    switch (action) {
    case 0:
        item->changeMotion(7, false);
        item->m_moduleAccesser->getMotionModule().setRate(rate);
        break;
    case 1:
        item->changeMotion(8, false);
        item->m_moduleAccesser->getMotionModule().setRate(rate);
        break;
    case 2:
        item->changeMotion(9, false);
        item->m_moduleAccesser->getMotionModule().setRate(rate);
        break;
    case 3:
        item->changeMotion(10, false);
        break;
    case 4:
        {
            float scaleMin = item->getParamFloat(0x15AE);
            item->setScaleAnimation(1.0f, scaleMin, 3, item->getParamInt(0x63CE));
        }
        break;
    case 5:
        item->setScaleAnimation(1.0f, -1.0f, 3, 1);
        break;
    }
}

// TODO: clean up - two bytes of itKineticModuleImpl (0x304, 0x305; HYPOTHESIS: a ground mode and its kind) are written
// by hand; name them once the item kinetic module header has the fields.
void itCurryShotCustomizer::onReset(BaseItem* item) {
    itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
    reinterpret_cast<u8*>(&kinetic)[0x304] = 0;
    reinterpret_cast<u8*>(&kinetic)[0x305] = 2;
}

// The thrown curry is scaled by a random factor of its param range, then its speed direction is handed to the
// kinetic module (0 on every other axis) and the speed is cleared.
void itCurryShotCustomizer::onThrowAttack(BaseItem* item, float, float*, Vec3f* speed, Vec3f*, float*, bool*) {
    float speedMin = item->getParamFloat(0x12F2);
    float speedMax = item->getParamFloat(0x12F3);
    float scale = speedMin + (speedMax - speedMin) * randf();
    Vec3fScale(speed, speed, scale);
    itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
    Vec3f dir(static_cast<float>(fabs(speed->m_x)), static_cast<float>(fabs(speed->m_y)), 0.0f);
    dir.normalize();
    Vec3fScale(&dir, &dir, item->getParamFloat(0x12F4));
    Vec3f zero(0.0f, 0.0f, 0.0f);
    Vec3f minusOne(-1.0f, -1.0f, -1.0f);
    kinetic.setAIMoveEnergy(speed, &minusOne, &zero, &zero, &dir, item->m_moduleAccesser);
    speed->m_z = 0.0f;
    speed->m_y = 0.0f;
    speed->m_x = 0.0f;
}

void itCurryShotCustomizer::onUpdateKinetic(BaseItem* item) { }

// Action 0 spawns a shock wave item (0x1E) at the hammer head that is thrown along the head's travel; actions 1 and 2
// switch the hammer motion while it is held.
void itHammerCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 2) {
        soWorkManageModule& work = itWork(item);
        switch (action) {
        case 0:
            if (!work.isFlag(0x12000000)) {
                work.onFlag(0x12000000);
                item->m_moduleAccesser->getStatusModule().changeStatusRequest(2, item->m_moduleAccesser);
                Vec3f offset(0.0f, 8.0f, 0.0f);
                Vec3f head = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(1, &offset, false, false);
                Vec3f base = item->m_moduleAccesser->getModelModule().getNodeGlobalPosition(1, false);
                float lr = item->m_moduleAccesser->getPostureModule().getLr();
                BaseItem* wave = itManager::getInstance()->createItem(&item->getHavedParentSafePos(), &head, lr, static_cast<itKind>(0x1E), 0, item->m_taskId);
                if (wave != NULL) {
                    wave->setTeamOwnerTaskId(item);
                    wave->updateOwnerScale(item);
                    float power = 1.0f;
                    Vec3f dir = head - base;
                    dir.m_z = 0.0f;
                    dir.normalize();
                    float throwLr = dir.m_x >= 0.0f ? power : -1.0f;
                    wave->throwAttack(throwLr, &dir, power);
                }
            }
            break;
        case 1:
            item->changeMotion(7, false);
            break;
        case 2:
            item->changeMotion(1, false);
            break;
        }
    }
}

// Actions 1 and 2 wake and sleep the hammer's attack collision while it is held.
void itGoldenHammerCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 2) {
        switch (action) {
        case 1:
            item->m_moduleAccesser->getCollisionAttackModule().sleep(false);
            break;
        case 2:
            item->m_moduleAccesser->getCollisionAttackModule().sleep(true);
            break;
        }
    }
}

bool itGoldenHammerCustomizer::onHave(BaseItem* item, int) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 2) {
        return true;
    }
    item->changeMotion(9, false);
    return true;
}

// The swing hit sound plays while the hammer is in motion 10.
void itGoldenHammerCustomizer::onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId) {
    if (item->m_moduleAccesser->getMotionModule().getKind() == 10) {
        item->m_moduleAccesser->getSoundModule().playSE((SndID)0x1f52, 0, 0, 0);
    }
}

void itPasaranCustomizer::onReset(BaseItem* item) { }

bool itPasaranCustomizer::onReflect(BaseItem* item) {
    return item->m_moduleAccesser->getStatusModule().changeStatusRequest(5, item->m_moduleAccesser);
}

bool itGreenShellCustomizer::isTreadPassive(BaseItem* item) { return itWork(item).getInt(0x1000000b) == 0; }

// The link event a fighter that treads on an item sends (event 6, ftStatusUniqProcessTread): the item answers whether it
// was handled; m_pos is the position of the fighter.
struct itTreadLinkEventArgs : public soLinkEventArgs {
    bool m_handled;
    bool m_unk6;
    int m_node;
    Vec3f m_pos;
};

// Stepped on (link event 6): the shell takes the stepper's team; a resting shell slides away from the stepper at its
// kind's speed, a sliding one stops (and hops when it is in the air).
void itGreenShellCustomizer::onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4) {
    itTreadLinkEventArgs* args = static_cast<itTreadLinkEventArgs*>(unk1);
    switch (args->m_eventKind) {
    case 6: {
        args->_0x4 = true;
        args->m_unk6 = false;
        args->m_handled = false;
        soWorkManageModule* work = &itWork(item);
        item->setTeamOwnerTaskId(soExternalValueAccesser::getTeamOwnerId(sender));
        float slideSpeed;
        switch (item->m_kind) {
        case Item_GreenShell:
            work->setInt(item->getParamInt(0x6338), 0x1000000c);
            work->onFlag(0x1200000c);
            slideSpeed = item->getParamFloat(0x151A);
            break;
        case Item_Enemy_Koopa1:
            work->setInt(item->getParamInt(0x6D92), 0x1000000c);
            slideSpeed = item->getParamFloat(0x1F74);
            break;
        case Item_Enemy_Koopa2:
            work->setInt(item->getParamInt(0x6DC4), 0x1000000c);
            slideSpeed = item->getParamFloat(0x1FA6);
            break;
        }
        Vec3f pos = soExternalValueAccesser::getPos(item);
        Vec2f speed = item->m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        item->m_moduleAccesser->getKineticModule().clearSpeedAll();
        if ((float)fabs(speed.m_x) <= 0.08f) {
            if (args->m_pos.m_x < pos.m_x) {
                item->m_moduleAccesser->getKineticModule().addSpeed(&Vec3f(slideSpeed, 0.0f, 0.0f), item->getModuleAccesser());
            } else {
                item->m_moduleAccesser->getKineticModule().addSpeed(&Vec3f(-slideSpeed, 0.0f, 0.0f), item->getModuleAccesser());
            }
        } else if (item->m_moduleAccesser->getSituationModule().getKind() == 0) {
            item->m_moduleAccesser->getKineticModule().addSpeed(&Vec3f(0.0f, 1.5f, 0.0f), item->getModuleAccesser());
            item->m_moduleAccesser->getStatusModule().changeStatusRequest(3, item->m_moduleAccesser);
        }
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1FA6), 0, 0, 0);
        break;
    }
    }
}

// The reflected shell keeps the reflect frames of its kind's parameter.
bool itGreenShellCustomizer::onReflect(BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    switch (item->m_kind) {
    case 0x1C:
        work->setInt(item->getParamInt(0x6338), 0x1000000c);
        break;
    case 0x51:
        work->setInt(item->getParamInt(0x6D92), 0x1000000c);
        break;
    case 0x52:
        work->setInt(item->getParamInt(0x6DC4), 0x1000000c);
        break;
    }
    return false;
}

// On the ground the shell spins with its speed, slows down below its kind's speed parameter and faces its direction.
bool itGreenShellCustomizer::onProcessFixPosition(BaseItem* item) {
    if (item->m_moduleAccesser->getSituationModule().getKind() != 0) {
        return true;
    }
    itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
    soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    float absSpeed = (float)fabs(speed.m_x);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    if (absSpeed > 0.08f) {
        rot.m_y = 10.0f * speed.m_x;
    }
    kinetic.setAIRotEnergy(&rot, Vec3f(0.0f, 0.0f, 0.0f), item->getModuleAccesser());
    float slideSpeed = 0.0f;
    switch (item->m_kind) {
    case Item_GreenShell:
        slideSpeed = item->getParamFloat(0x1519);
        break;
    case Item_Enemy_Koopa1:
        slideSpeed = item->getParamFloat(0x1F73);
        break;
    case Item_Enemy_Koopa2:
        slideSpeed = item->getParamFloat(0x1FA5);
        break;
    }
    if (absSpeed < slideSpeed) {
        item->m_moduleAccesser->getKineticModule().mulSpeed(&Vec3f(0.9f, 0.9f, 0.9f), soKineticEnergy::AttributeFlag(1));
    }
    if (speed.m_x > 0.0f && 1.0f != posture->getLr()) {
        posture->setLr(1.0f);
        posture->updateRotYLr();
        item->updateNodeSRT();
    } else if (speed.m_x < 0.0f && -1.0f != posture->getLr()) {
        posture->setLr(-1.0f);
        posture->updateRotYLr();
        item->updateNodeSRT();
    }
    return true;
}

// The Bob-omb swells and shakes as its fuse runs down (fully once flag 0x12000000 is set).
bool itBombheiCustomizer::onProcessFixPosition(BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    soModelModule* model = &item->m_moduleAccesser->getModelModule();
    float rate;
    if (work->isFlag(0x12000000)) {
        rate = 1.0f;
    } else {
        rate = 1.0f - work->getInt(0x1000000b) / 480.0f;
    }
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    float offset = (2.2f - 3.0f) * rate * item->getParam(static_cast<itValueAccesser::ParamFloat>(0xD71));
    float scale = item->getParam(static_cast<itValueAccesser::ParamFloat>(0xD71));
    float angle = -15.0f * rate * scale;
    Vec3f translate(0.0f, 3.0f + offset, 0.0f);
    model->setNodeTranslate(0x12, &translate);
    Vec3f rotate(0.0f, angle, 0.0f);
    model->setNodeRotate(0x12, &rotate);
    return true;
}

bool itLinkBombCustomizer::onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog) { return true; }

// The bomb bounces off whatever its search hits while the bounce flag is set.
bool itLinkBombCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    soWorkManageModule* work = &itWork(item);
    if (work->isFlag(0x12000000)) {
        work->offFlag(0x12000000);
        work->offFlag(0x22000005);
        itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
        kinetic.characterBound(item->m_moduleAccesser, true);
    }
    return false;
}

// The bomb swells and shakes as its fuse (int work 0x1000000B, out of 480 frames) runs down.
bool itLinkBombCustomizer::onProcessFixPosition(BaseItem* item) {
    soModelModule* model = &item->m_moduleAccesser->getModelModule();
    float rate = 1.0f - itWork(item).getInt(0x1000000b) / 480.0f;
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    float offset = (3.5f - 6.3f) * rate * item->getParam(static_cast<itValueAccesser::ParamFloat>(0xD71));
    float scale = item->getParam(static_cast<itValueAccesser::ParamFloat>(0xD71));
    float angle = -9.0f * rate * scale;
    Vec3f translate(0.0f, 6.3f + offset, 0.0f);
    model->setNodeTranslate(4, &translate);
    Vec3f rotate(0.0f, angle, 0.0f);
    model->setNodeRotate(4, &rotate);
    return true;
}

void itDevilCustomizer::onConstruct(BaseItem* item) {
    g_Stage->enableDevil();
}

void itDevilCustomizer::onDestruct(BaseItem* item) {
    if (g_Stage) {
        g_Stage->setDevilScrool(0.0f, 0.0f);
        g_Stage->disableDevil();
    }
}

// While the Devil is out (status 6) the camera offset it pushes decays (and stops below a length of 1).
void itDevilCustomizer::onProcessGameProc(BaseItem* item) {
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 6) {
        soWorkManageModule* work = &itWork(item);
        cmAIController* controller = g_cmAIController;
        if (controller != NULL) {
            Vec2f offset = controller->m_devilOffset;
            float lengthSquared = offset.m_x * offset.m_x + offset.m_y * offset.m_y;
            float length;
            double absolute = __fabs(lengthSquared);
            float magnitude = absolute;
            if (magnitude <= 1.17549435e-38f) {
                length = 0.0f;
            } else {
                length = lengthSquared * rsqrtf(lengthSquared);
            }
            if (length < 1.0f) {
                work->onFlag(0x12000000);
                offset.m_x *= 0.0f;
                offset.m_y *= 0.0f;
            } else {
                offset.m_x *= 0.95f;
                offset.m_y *= 0.95f;
            }
            controller->m_devilOffset = offset;
        }
    }
}

// Anim cmd type 0x12 (one to three arguments: on, x, y) starts or ends the Devil scroll of the stage; the offsets are
// fractions of the stage camera's bounds and also move the item.
bool itDevilCustomizer::onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    itAnimCmdArgList args(moduleAccesser, acmd->getArgList());
    int argNum = acmd->getArgNum();
    switch (acmd->getType()) {
    case 0x12:
        {
            if (argNum < 1 || argNum > 3) {
                return false;
            }
            bool on = args.getBool(0);
            float y;
            float x;
            if (argNum > 1) {
                x = args.getFloat(1);
            } else {
                x = 0.0f;
            }
            if (argNum > 2) {
                y = args.getFloat(2);
            } else {
                y = 0.0f;
            }
            if (args.m_errorOnValueFetch) {
                return false;
            }
            if (on) {
                Vec2f scale(1.0f, 1.0f);
                CameraController* camera = CameraController::getInstance();
                if (camera != NULL) {
                    scale.m_x = 0.004f * (camera->m_stageCameraBounds.m_right - camera->m_stageCameraBounds.m_left);
                    scale.m_y = 0.004f * (camera->m_stageCameraBounds.m_up - camera->m_stageCameraBounds.m_down);
                }
                x *= scale.m_x;
                y *= scale.m_y;
                g_Stage->enableDevil();
                g_Stage->setDevilScrool(x, y);
                soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
                Vec3f pos = posture->getPos();
                pos.m_x += x;
                pos.m_y += y;
                posture->setPos(&pos);
                item->updateNodeSRT();
            } else {
                g_Stage->setDevilScrool(0.0f, 0.0f);
                g_Stage->disableDevil();
            }
            return true;
        }
    }
    return false;
}

void itDoseisanCustomizer::onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId) {
    // HYPOTHESIS: three hit sound effects, one picked at random, then the shared one.
    const SndID seIds[3] = {static_cast<SndID>(0x2080), static_cast<SndID>(0x2081), static_cast<SndID>(0x2082)};
    int index = randi(3);
    item->m_moduleAccesser->getSoundModule().playSE(seIds[index], 0, 0, 0);
    item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1FA6), 0, 0, 0);
}

// TODO: clean up - the original falls off the end in the handled cases (the result register keeps the last call's value).
bool itTeamHealingCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    switch (item->sendTouchMessage(searchHitTaskId, searchHitPos, 0.0f)) {
    case 1:
        item->requestLost();
        break;
    case 2:
        itWork(item).setInt(searchHitTaskId, 0x10000000);
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(7, item->m_moduleAccesser);
        break;
    default:
        return false;
    }
}

// The link event (kind 0x34) the Gooey Bomb sends what it holds when it lets go.
struct itGokulinLinkEventArgs : public soLinkEventArgs {
    itGokulinLinkEventArgs() : soLinkEventArgs(0x34) { }
};

void itGokulinCustomizer::onDestruct(BaseItem* item) {
    if (item->m_moduleAccesser->getLinkModule().isLinked(0) == true) {
        itGokulinLinkEventArgs args;
        item->m_moduleAccesser->getLinkModule().sendEventNodes(0, args, 0);
    }
    if (item->m_moduleAccesser->getLinkModule().isLink(0) == true) {
        item->m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        item->m_moduleAccesser->getLinkModule().unlink(0);
    }
    static_cast<soCatchModule*>(item->m_moduleAccesser->m_enumerationStart->m_catchModule)->offCatchFlag();
}

// TODO: clean up - placeholder name of the sora_melee helper the fighter check goes through (ft_external_value_accesser.cpp).
extern "C" bool fn_27_14D74C(Fighter* fighter);

bool itGokulinCustomizer::onEnumFighter(BaseItem* item, Fighter* fighter) { return fn_27_14D74C(fighter); }

// HYPOTHESIS: the link event (kind 8) that asks the bomb to catch someone; only the fields the bomb writes are named.
struct itGokulinCatchLinkEventArgs : public soLinkEventArgs {
    int m_0x8;
    char _0xC[0x10];
    bool m_0x1C;
};

void itGokulinCustomizer::onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4) {
    if (unk4 == 0) {
        itGokulinCatchLinkEventArgs* args = static_cast<itGokulinCatchLinkEventArgs*>(unk1);
        switch (args->m_eventKind) {
        case 8:
            if (!static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->isCatch() &&
                sender->soGetKind() == StageObject_Fighter) {
                args->_0x4 = true;
                args->m_0x1C = true;
                args->m_0x8 = 0xC;
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->setCatch(-1);
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
                static_cast<soCollisionCatchModule*>(moduleAccesser->m_enumerationStart->m_collisionCatchModule)->clearAll();
                item->setTarget(sender->m_taskId);
            }
            break;
        case 9:
        case 0x3D:
            if (static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->isCatch()) {
                itWork(item).onFlag(0x12000002);
                item->m_moduleAccesser->getStatusModule().changeStatusRequest(0xB, item->m_moduleAccesser);
            }
            break;
        }
    }
}

// Lets go of whatever the bomb holds (link 0).
static inline void itGokulinRelease(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getLinkModule().isLinked(0) == true) {
        itGokulinLinkEventArgs args;
        moduleAccesser->getLinkModule().sendEventNodes(0, args, 0);
    }
    if (moduleAccesser->getLinkModule().isLink(0) == true) {
        moduleAccesser->getLinkModule().removeModelConstraint(true);
        moduleAccesser->getLinkModule().unlink(0);
    }
    static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->offCatchFlag();
}

// Status 0xA (stuck to someone) marks its link 4 and clears the float work 0x11000003; other statuses release the
// holder unless flag 0x12000002 is set.
void itGokulinCustomizer::onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (statusKind == 0xA) {
        if (moduleAccesser->getLinkModule().isLink(4) == true) {
            moduleAccesser->getLinkModule().setAttribute(4, static_cast<soLinkConnection::Attribute>(4), true);
            itWork(item).setFloat(0.0f, 0x11000003);
        }
    } else if (moduleAccesser->getLinkModule().isLinked(0) && !itWork(item).isFlag(0x12000002)) {
        itGokulinRelease(moduleAccesser);
    }
}

// Link event 8 (asked to catch) grabs the sender unless the bomb already holds someone; events 9 and 0x3D (let go)
// set flag 0x12000002 and drop to status 0xB while it holds someone.
// While the Gokulin is in status 0xA, shaking the controller (clatter time) switches it between its two motions.
bool itGokulinCustomizer::onProcessFixPosition(BaseItem* item) {
    if (soSlow::getInstance()->isAdjust() == false) {
        return true;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 0xA) {
        return true;
    }
    float clatter = item->m_moduleAccesser->getControllerModule().getClatterTime(0);
    soWorkManageModule* work = &itWork(item);
    float previous = work->getFloat(0x11000003);
    if (0.0f != previous && previous - clatter > 1.5f) {
        if (!work->isFlag(0x12000003)) {
            work->onFlag(0x12000003);
            item->changeMotion(6, false);
            item->m_moduleAccesser->getMotionModule().setRate(item->getParamFloat(0x2486));
        }
    } else if (work->isFlag(0x12000003)) {
        if (item->m_moduleAccesser->getMotionModule().getKind() == 6 && item->m_moduleAccesser->getMotionModule().isLooped()) {
            work->offFlag(0x12000003);
            item->changeMotion(4, false);
            item->m_moduleAccesser->getMotionModule().setRate(1.0f);
        }
    }
    work->setFloat(clatter, 0x11000003);
    return true;
}

void itHeririnCustomizer::onProcessUpdate(BaseItem* item) { }

void itMoneyCustomizer::onReset(BaseItem* item) {
    item->m_moduleAccesser->getCollisionSearchModule().setCheckInterval(6);
    if (item->m_kind == 0xf) {
        itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(item->m_moduleAccesser->getKineticModule());
        reinterpret_cast<u8*>(&kinetic)[0x304] = 0;
        reinterpret_cast<u8*>(&kinetic)[0x305] = 5;
    }
}

// Action 0 makes the coin visible again and lets it be picked up.
void itMoneyCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    soWorkManageModule& work = itWork(item);
    switch (action) {
    case 0:
        item->setVanishMode(false);
        work.offFlag(0x12000008);
        item->m_moduleAccesser->getAreaModule().setWhole(0);
        item->m_moduleAccesser->getStatusModule().changeStatusRequest(5, item->m_moduleAccesser);
        break;
    }
}

// The owner's own coin search is ignored while int work 0x1000000B is positive.
bool itMoneyCustomizer::onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog) {
    if (collisionLog->m_taskId == static_cast<u32>(item->m_createOwnerTaskId)) {
        if (itWork(item).getInt(0x1000000b) > 0) {
            return false;
        }
    }
    return true;
}

bool itMoneyCustomizer::onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8, Vec3f* searchHitPos) {
    item->sendTouchMessage(searchHitTaskId, searchHitPos, 0.0f);
    return false;
}

bool itMoneyCustomizer::isSafe(BaseItem* item) { return item->isVanishMode(); }

// Ends Tingle's effect (int work 0x10000000): effect 2 restores the other fighters' footing, effect 4 the owner's zoom.
// TODO: clean up - placeholder name of this non-virtual itTingleCustomizer helper (0x29EF44), defined with C linkage so
// the hooks' calls keep its symbol; ftManager::enumEntryId is declared with an int but takes the entry id array.
extern "C" void fn_27_29EF44(itTingleCustomizer* self, BaseItem* item) {
    soWorkManageModule* work = &itWork(item);
    int effect = work->getInt(0x10000000);
    if (effect < 0) {
        return;
    }
    int entryIds[8];
    int entryCount = g_ftManager->enumEntryId(reinterpret_cast<int>(entryIds));
    u32 ownerTaskId = item->m_moduleAccesser->getTeamModule().getTeamOwnerId();
    switch (effect) {
    case 2:
        for (int i = 0; i < entryCount; i++) {
            int entryId = entryIds[i];
            if (g_ftManager->isValidEntryId(entryId) && entryId != g_ftManager->getEntryIdFromTaskId(ownerTaskId, NULL)) {
                g_ftManager->getOwner(entryId)->setSlipMul(1.0f);
                g_ftManager->getOwner(entryId)->setSlipInterval(true);
            }
        }
        break;
    case 4:
        if (ownerTaskId != 0xFFFFFFFF) {
            int entryId = g_ftManager->getEntryIdFromTaskId(ownerTaskId, NULL);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setZoom(entryId, 1.0f, 0, 1);
            }
        }
        break;
    }
    work->setInt(-1, 0x10000000);
}

void itTingleCustomizer::onDestruct(BaseItem* item) { fn_27_29EF44(this, item); }

bool itTingleCustomizer::onEnumFighter(BaseItem* item, Fighter* fighter) {
    return soExternalValueAccesser::getWorkInt(reinterpret_cast<StageObject*>(fighter), 0x12000023) == 0;
}

// Starts Tingle's effect once flag 0x12000000 is set: 1 gives everyone curry, 2 makes the others slip, 4 zooms on the
// owner. Flag 0x12000001 says whether the owner can be helped (no Final Smash running and an owner exists).
bool itTingleCustomizer::onProcessFixPosition(BaseItem* item) {
    if (!soSlow::getInstance()->isAdjust()) {
        return true;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() == 6) {
        fn_27_29EF44(this, item);
        return true;
    }
    soWorkManageModule* work = &itWork(item);
    u32 ownerTaskId = item->m_moduleAccesser->getTeamModule().getTeamOwnerId();
    bool hasOwner = false;
    if (!g_ftManager->isProcessTechnique() && ownerTaskId != 0xFFFFFFFF) {
        hasOwner = true;
    }
    work->setFlag(hasOwner, 0x12000001);
    if (!work->isFlag(0x12000000)) {
        return true;
    }
    work->offFlag(0x12000000);
    int effect = work->getInt(0x10000000);
    if (effect < 0) {
        return true;
    }
    int entryIds[8];
    int entryCount = g_ftManager->enumEntryId(reinterpret_cast<int>(entryIds));
    switch (effect) {
    case 1:
        for (int i = 0; i < entryCount; i++) {
            g_ftManager->setCurry(entryIds[i]);
        }
        break;
    case 2:
        for (int i = 0; i < entryCount; i++) {
            int entryId = entryIds[i];
            if (entryId != g_ftManager->getEntryIdFromTaskId(ownerTaskId, NULL)) {
                g_ftManager->getOwner(entryId)->setSlipMul(100.0f);
                g_ftManager->getOwner(entryId)->setSlipInterval(false);
            }
        }
        break;
    case 4:
        if (hasOwner) {
            g_ftManager->setZoom(g_ftManager->getEntryIdFromTaskId(ownerTaskId, NULL), 1.0f, 1, 0x3C);
        }
        break;
    }
    return true;
}

bool itCBoxCustomizer::isUseThrowRotParam(BaseItem* item) { return !itWork(item).isFlag(0x12000000); }

// A box held by someone else is unlinked from its previous holder.
bool itCBoxCustomizer::onHave(BaseItem* item, int taskId) {
    if (item->m_moduleAccesser->getLinkModule().isLink(1) &&
        static_cast<u32>(taskId) != static_cast<u32>(item->m_moduleAccesser->getLinkModule().getParentTaskId(1))) {
        item->m_moduleAccesser->getLinkModule().unlink(1);
    }
    return true;
}

// The box is tilted back when it is let go (and set down a bit further when flag 0x12000000 is on).
bool itCBoxCustomizer::onRemoveModelConstraint(BaseItem* item, int) {
    Vec3f rot = item->m_moduleAccesser->getPostureModule().getRot(0);
    rot.m_x -= 7.0f;
    rot.m_y += 90.0f * item->m_moduleAccesser->getPostureModule().getLr();
    if (itWork(item).isFlag(0x12000000)) {
        rot.m_x -= 15.0f;
        Vec3f pos = item->m_moduleAccesser->getPostureModule().getPos();
        pos.m_x += 1.0f;
        pos.m_z += 0.5f;
        item->m_moduleAccesser->getPostureModule().setPos(&pos);
    }
    item->m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    return false;
}

void itCBoxCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    soWorkManageModule& work = itWork(item);
    switch ((int)action) {
    case 0:
        work.onFlag(0x12000000);
        break;
    case 1:
        item->setPickUpAreaRequest(true);
        break;
    }
}

void itManaphyCustomizer::onDestruct(BaseItem* item) { }

// Manaphy's Heart Swap: once the use status (9) raises flag 0, swaps the hearts of the fighters around it, once (flag 1).
bool itManaphyCustomizer::onProcessFixPosition(BaseItem* item) {
    if (!soSlow::getInstance()->isAdjust()) {
        return true;
    }
    if (item->getEmbeddedModuleAccesser().getStatusModule().getStatusKind() != 9) {
        return true;
    }
    soWorkManageModule* work = &itWork(item);
    if (work->isFlag(BaseItem::Instance::Work::Flag_Value_2)) {
        return true;
    }
    if (work->isFlag(BaseItem::Instance::Work::Flag_Value_1)) {
        Vec3f itemPos = item->m_moduleAccesser->getPostureModule().getPos();
        Vec2f pos(itemPos.m_x, itemPos.m_y);
        ftManager* manager = g_ftManager;
        // HYPOTHESIS: setHeartSwap only reads x and y (the map names its parameter Vec3f*).
        manager->setHeartSwap(reinterpret_cast<Vec3f*>(&pos), item->getParamFloat(0x2710), item->getParamFloat(0x2711));
        work->onFlag(BaseItem::Instance::Work::Flag_Value_2);
    }
    return true;
}

// Keeps the item at or above the height of param 0x403.
bool itJeffCustomizer::onProcessFixPosition(BaseItem* item) {
    float minY = item->getParamFloat(0x403);
    if (minY > -5.0f) {
        soPostureModule* posture = &item->m_moduleAccesser->getPostureModule();
        Vec3f pos = posture->getPos();
        if (pos.m_z < minY) {
            pos.m_z = minY;
        }
        posture->setPos(&pos);
        item->updateNodeSRT();
    }
    return true;
}

bool itJeffPencilCustomizer::onReflect(BaseItem* item) { return false; }

void itUsagiHatCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (action == 0) {
        soWorkManageModule& work = itWork(item);
        work.onFlag(0x12000000);
        work.setInt(-1, 0x1000000b);
    }
}

void itBadgeCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (action == 0) {
        soWorkManageModule& work = itWork(item);
        work.onFlag(0x12000000);
        work.setInt(-1, 0x1000000b);
    }
}

void itDiddyPeanutsCustomizer::onAction(BaseItem* item, u32 action, float rate) {
    if (action == 0) {
        itWork(item).onFlag(0x12000000);
    }
}

// Each punch motion plays its own hit sound.
void itLittlemacCustomizer::onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId) {
    switch (item->m_moduleAccesser->getMotionModule().getKind()) {
    case 0:
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1E68), false, false, 0);
        break;
    case 1:
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1E69), false, false, 0);
        break;
    case 2:
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1E6A), false, false, 0);
        break;
    case 3:
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1E68), false, false, 0);
        break;
    case 4:
        item->m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1E69), false, false, 0);
        break;
    }
}

int itSlowCustomizer::onResult(BaseItem* item) { return itWork(item).getInt(0x10000000); }

// Status 0xB plays the 2D effect 0xCC0003.
void itShadowCustomizer::onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (statusKind == 0xB) {
        Vec3f pos;
        Vec3f rot;
        rot.m_x = 0.0f;
        rot.m_y = 0.0f;
        rot.m_z = 0.0f;
        pos.m_x = 0.0f;
        pos.m_y = 0.0f;
        pos.m_z = 0.0f;
        item->m_moduleAccesser->getEffectModule().req2D(static_cast<EfID>(0xCC0003), &pos, &rot, 1.0f, 6);
    }
}

// Anim cmd type 0x19 with two arguments slows everyone but the item's team (strength, frames).
bool itShadowCustomizer::onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    switch (acmd->getType()) {
    case 0x19:
        if (acmd->getArgNum() == 2) {
            itAnimCmdArgList args(moduleAccesser, acmd->getArgList());
            s32 strength = args.getInt(0);
            s32 frames = args.getInt(1);
            if (!args.m_errorOnValueFetch) {
                ftManager::getInstance()->setSlow(item->m_moduleAccesser->getTeamModule().getTeam()->getNo(), true, strength, frames);
                return true;
            }
        }
        break;
    }
    return false;
}

void itPhotoCallBack::photoExit(bool* show) {
    if (*show) {
        BaseItem* item = itManager::getInstance()->getItemFromKind(m_kind);
        if (item != NULL) {
            item->setVisibilityWhole(true);
        }
    }
}

void itPhotoCallBack::photoMoved() {
    BaseItem* item = itManager::getInstance()->getItemFromKind(m_kind);
    if (item != NULL) {
        item->setVisibilityWhole(false);
    }
}

bool itDiddyPeanutsCustomizer::isUseSpeedDamage(BaseItem* item) { return false; }

bool itUsagiHatCustomizer::isUsePhysics(BaseItem* item) { return true; }

bool itCBoxCustomizer::isUseScaleZ(BaseItem* item) { return false; }

itParam::KineticFlag itCBoxCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x300); }

bool itDoseisanCustomizer::isUseSpeedDamage(BaseItem* item) { return false; }

bool itGreenShellCustomizer::isUseShake(BaseItem* item) { return false; }

itParam::KineticFlag itPasaranCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x18); }

bool itWarpstarCustomizer::isConstraintHave(BaseItem* item) { return false; }

bool itWarpstarCustomizer::isReferenceControlerHave(BaseItem* item) { return true; }

itParam::KineticFlag itWarpstarCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x20); }

int itDragoonSightCustomizer::onGetLayerType(BaseItem* item) { return 0x7; }

bool itDragoonSetCustomizer::isReferenceControlerHave(BaseItem* item) { return true; }

bool itDragoonSetCustomizer::isConstraintHave(BaseItem* item) { return false; }

bool itDragoonSetCustomizer::isUseScaleZ(BaseItem* item) { return false; }

itParam::KineticFlag itDragoonSetCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x40); }

itParam::KineticFlag itRobotGyroCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x4); }

bool itMetroidCustomizer::isReferenceControlerHave(BaseItem* item) { return true; }

bool itSmokeScreenCustomizer::isReferenceControlerHave(BaseItem* item) { return true; }

bool itChewingCustomizer::isReferenceControlerHave(BaseItem* item) { return true; }

itParam::KineticFlag itWarioBikeCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x100); }

bool itNintendogsHiCustomizer::isSafe(BaseItem* item) { return false; }

bool itNintendogsHiCustomizer::isUseScaleZ(BaseItem* item) { return false; }

bool itSandbagCustomizer::isUseTurnDamage(BaseItem* item) { return true; }

itParam::KineticFlag itSandbagCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x2); }

bool itSonansCustomizer::isUseSpeedDamage(BaseItem* item) { return false; }

itParam::KineticFlag itSonansCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x18); }

itParam::KineticFlag itSmashBallCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x81); }

bool itSmashBallCustomizer::isUseSpeedDamage(BaseItem* item) { return false; }

itParam::KineticFlag itResetsanCustomizer::getKineticFlags(BaseItem* item) { return static_cast<itParam::KineticFlag>(0x18); }

itResetsanCustomizer::~itResetsanCustomizer() { }

itBananaCustomizer::~itBananaCustomizer() { }

itSmashBallCustomizer::~itSmashBallCustomizer() { }

itKatanaAnaCustomizer::~itKatanaAnaCustomizer() { }

itSonansCustomizer::~itSonansCustomizer() { }

itSandbagCustomizer::~itSandbagCustomizer() { }

itSuperScopeCustomizer::~itSuperScopeCustomizer() { }

itFireFlowerCustomizer::~itFireFlowerCustomizer() { }

itRayGunCustomizer::~itRayGunCustomizer() { }

itRayGunShotCustomizer::~itRayGunShotCustomizer() { }

itClackerCustomizer::~itClackerCustomizer() { }

itRipStickCustomizer::~itRipStickCustomizer() { }

itStarRodCustomizer::~itStarRodCustomizer() { }

itBeamSwordCustomizer::~itBeamSwordCustomizer() { }

itFigureCustomizer::~itFigureCustomizer() { }

itNintendogsHiCustomizer::~itNintendogsHiCustomizer() { }

itSpringCustomizer::~itSpringCustomizer() { }

itWarioBikeCustomizer::~itWarioBikeCustomizer() { }

itChewingCustomizer::~itChewingCustomizer() { }

itSmokeScreenCustomizer::~itSmokeScreenCustomizer() { }

itSmartBombCustomizer::~itSmartBombCustomizer() { }

itMetroidCustomizer::~itMetroidCustomizer() { }

itTuchCustomizer::~itTuchCustomizer() { }

itThunderCustomizer::~itThunderCustomizer() { }

itMetalBlockCustomizer::~itMetalBlockCustomizer() { }

itRobotGyroCustomizer::~itRobotGyroCustomizer() { }

itDragoonSetCustomizer::~itDragoonSetCustomizer() { }

itDragoonSightCustomizer::~itDragoonSightCustomizer() { }

itWarpstarCustomizer::~itWarpstarCustomizer() { }

itHarisenCustomizer::~itHarisenCustomizer() { }

itCurryShotCustomizer::~itCurryShotCustomizer() { }

itHammerCustomizer::~itHammerCustomizer() { }

itGoldenHammerCustomizer::~itGoldenHammerCustomizer() { }

itPasaranCustomizer::~itPasaranCustomizer() { }

itGreenShellCustomizer::~itGreenShellCustomizer() { }

itBombheiCustomizer::~itBombheiCustomizer() { }

itLinkBombCustomizer::~itLinkBombCustomizer() { }

itDevilCustomizer::~itDevilCustomizer() { }

itDoseisanCustomizer::~itDoseisanCustomizer() { }

itTeamHealingCustomizer::~itTeamHealingCustomizer() { }

itGokulinCustomizer::~itGokulinCustomizer() { }

itHeririnCustomizer::~itHeririnCustomizer() { }

itMoneyCustomizer::~itMoneyCustomizer() { }

itTingleCustomizer::~itTingleCustomizer() { }

itCBoxCustomizer::~itCBoxCustomizer() { }

itManaphyCustomizer::~itManaphyCustomizer() { }

itJeffCustomizer::~itJeffCustomizer() { }

itJeffPencilCustomizer::~itJeffPencilCustomizer() { }

itUsagiHatCustomizer::~itUsagiHatCustomizer() { }

itBadgeCustomizer::~itBadgeCustomizer() { }

itDiddyPeanutsCustomizer::~itDiddyPeanutsCustomizer() { }

itLittlemacCustomizer::~itLittlemacCustomizer() { }

itSlowCustomizer::~itSlowCustomizer() { }

itShadowCustomizer::~itShadowCustomizer() { }

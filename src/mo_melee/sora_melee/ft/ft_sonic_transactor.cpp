#include <so/work/so_work_manage_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/collision/so_collision_log.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/so_external_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>
#include <ft/sonic/ft_sonic_transactor.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/so_slow.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <so/so_module_accesser.h>
#include <wn/wn_weapon_builder.h>

struct wnSimpleData;

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};


// ftData::unk64 (declared only for the Kirby units) points at Kirby's table of simple-article data, 0x38-byte entries.
struct ftKirbySimpleDataEntry {
    u8 unk0[0x38];
};
static inline const ftKirbySimpleDataEntry* getKirbySimpleDataTable() {
    return **reinterpret_cast<ftKirbySimpleDataEntry** const*>(&g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk58[0xC]);
}

ftSonicTransactor::ftSonicTransactor() { }
ftSonicTransactor::~ftSonicTransactor() { }

// Kirby's copy curls up with simple article 0xd (entry 12 of Kirby's simple-article data).
bool ftSonicTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnSimple* ball = dynamic_cast<wnSimple*>(article);
        if (ball == NULL) {
            return false;
        }
        Vec3f zero(0.0f, 0.0f, 0.0f);
        int founderTaskId = acc->getStageObject().m_taskId;
        soResourceModule& resource = acc->getResourceModule();
        const ftKirbySimpleDataEntry* table = getKirbySimpleDataTable();
        u32 resId = dynamic_cast<ftResourceIdAccesserImpl&>(*resource.getResourceIdAccesser()).getKirbyResId(Fighter_Sonic);
        ball->activate(founderTaskId, resId, reinterpret_cast<const wnSimpleData*>(&table[12]), false, false, zero,
            0xffff, 0xffff, 0, false, false, -1, 0, true, 2, 0, false);
        return true;
    }
    return false;
}

// Kirby's copy: the effects follow his visibility again after the spin statuses (0x139-0x13b), not during them.
void ftSonicTransactor::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getStageObject().soGetSubKind() == Fighter_Kirby) {
        switch (prevStatusKind) {
        case 0x139:
        case 0x13a:
        case 0x13b:
            moduleAccesser->getEffectModule().setSyncVisibility(true);
            break;
        }
        switch (statusKind) {
        case 0x139:
        case 0x13a:
        case 0x13b:
            moduleAccesser->getEffectModule().setSyncVisibility(false);
            break;
        }
    }
}

// Once per adjusted frame in status 0x112: clear work flag 0x22000010.
void ftSonicTransactor::processCollision(soModuleAccesser* moduleAccesser) {
    if (soSlow::getInstance()->isAdjust()) {
        if (g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, moduleAccesser->getStatusModule().getStatusKind(), moduleAccesser, true) == 0x112) {
            moduleAccesser->getWorkManageModule().offFlag(0x22000010);
        }
    }
}

// Kirby's copy in status 0x112: remember the centre of the hurtbox hit (work floats 0x21000004/5, flag 0x22000010),
// keeping the one closer to the fighter when several are hit.
void ftSonicTransactor::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog == NULL) {
        return;
    }
    if (g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, moduleAccesser->getStatusModule().getStatusKind(), moduleAccesser, true) != 0x112) {
        return;
    }
    StageObject* target = dynamic_cast<StageObject*>(gfTaskScheduler::getInstance()->getTask(static_cast<u32>(collisionLog->m_taskId)));
    if (target == NULL) {
        return;
    }
    Vec3f center = soExternalValueAccesser::getCollisionHitModule(target)->getCenterPos(collisionLog->m_collsionIndex, collisionLog->_35);
    bool update = true;
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
        update = false;
        Vec2f last(moduleAccesser->getWorkManageModule().getFloat(0x21000004), moduleAccesser->getWorkManageModule().getFloat(0x21000005));
        float lastDist = (Vec2f(moduleAccesser->getPostureModule().getPos()) - last).length();
        if ((Vec2f(moduleAccesser->getPostureModule().getPos()) - Vec2f(center)).length() < lastDist) {
            update = true;
        }
    }
    if (update) {
        moduleAccesser->getWorkManageModule().setFloat(center.m_x, 0x21000004);
        moduleAccesser->getWorkManageModule().setFloat(center.m_y, 0x21000005);
    }
    moduleAccesser->getWorkManageModule().onFlag(0x22000010);
}

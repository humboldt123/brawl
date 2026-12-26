#define FT_KIRBY_ARTICLE_POOLS // ftData::unk64, the pool of Kirby's simple-article data
#include <StaticAssert.h>
#include <ft/fighter.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/gamewatch/ft_gamewatch_transactor.h>
#include <mt/mt_prng.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <so/team/so_team.h>
#include <wn/gamewatch/wn_game_watch_sausage.h>
#include <wn/wn_simple_info.h>

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};

ftGameWatchTransactor::ftGameWatchTransactor() { }
ftGameWatchTransactor::~ftGameWatchTransactor() { }

// The sausage is article 0xd; Kirby's copy also draws simple article 0xe with entry 3 of Kirby's simple-article data.
bool ftGameWatchTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    int founderTaskId;
    wnGameWatchSausage* weapon;
    switch (article->getArticleId()) {
    case 0xd: {
        weapon = dynamic_cast<wnGameWatchSausage*>(article);
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        return activeArticle(weapon, acc, resources.getKirbyResId(Fighter_GameWatch));
    }
    case 0xe: {
        wnSimpleData** pool = g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk64;
        Vec3f zero(0.0f, 0.0f, 0.0f);
        soResourceModule& resource = acc->getResourceModule();
        founderTaskId = acc->getStageObject().m_taskId;
        dynamic_cast<wnSimple&>(*article).activate(founderTaskId,
            dynamic_cast<ftResourceIdAccesserImpl&>(*resource.getResourceIdAccesser()).getKirbyResId(Fighter_GameWatch),
            &(*pool)[3], false, false, zero,
            0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, true);
        return true;
    }
    default:
        return false;
    }
}

// Throws one sausage: a random launch record that is neither of the last two (work ints 0x10000040 and 0x10000041) and a random
// variation of four that differs from the last one (0x10000042). HYPOTHESIS: the start node is the pan (Kirby's copy has its own
// node and offset); Game & Watch's color selects the frame of the sausage's texture animation.
bool ftGameWatchTransactor::activeArticle(wnGameWatchSausage* weapon, soModuleAccesser* acc, u32 mdlResId) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    int last = acc->getWorkManageModule().getInt(0x10000040);
    int secondLast = acc->getWorkManageModule().getInt(0x10000041);
    int* candidates = (int*)__alloca(weapon->m_param->m_speedNum * sizeof(int));
    int i;
    int num = 0;
    for (i = 0; i < weapon->m_param->m_speedNum; i++) {
        if (i != last && i != secondLast) {
            candidates[num++] = i;
        }
    }
    int speedIndex = candidates[randi(num)];
    acc->getWorkManageModule().setInt(speedIndex, 0x10000040);
    acc->getWorkManageModule().setInt(last, 0x10000041);

    int node;
    float frame = 0.0f;
    Vec3f offset(2.5f, 6.5f, 0.0f);
    if (fighter.soGetSubKind() == Fighter_GameWatch) {
        node = 0x1d;
        frame = fighter.getOwner()->getFighterColor();
    } else {
        node = 0x1b1;
        offset.set(-3.0f, 6.0f, 0.0f);
    }
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(node, &offset, false, false);

    // BYTES: the declaration order of these four sets their registers.
    soPostureModule* posture;
    int unk40;
    soTeamModule* team;
    int founderTaskId;
    int lastVariation = acc->getWorkManageModule().getInt(0x10000042);
    int variation = randi(4);
    if (lastVariation == variation) {
        variation++;
    }
    if (variation >= 4) {
        variation = 0;
    }
    acc->getWorkManageModule().setInt(variation, 0x10000042);

    const soModuleEnumeration* modules = acc->m_enumerationStart;
    posture = modules->m_postureModule;
    team = modules->m_teamModule;
    founderTaskId = acc->getStageObject().m_taskId;
    unk40 = modules->m_workManageModule->getInt(0x10000046);
    weapon->activate(founderTaskId, mdlResId, variation, team->getTeam()->getNo(), pos, speedIndex, unk40,
                     posture->getLr(), frame);
    return false;
}

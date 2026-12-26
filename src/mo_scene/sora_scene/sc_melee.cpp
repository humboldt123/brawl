#define SC_MELEE_FULL
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gm/gm_result_info.h>
#include <gm/gm_stage_data.h>
#include <ip/ip_padrec.h>
#include <ip/ip_switch.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_slow_manager.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_quake.h>
#include <mt/mt_prng.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <ph/ph_Interface.h>
#include <string.h>
#include <sc/sc_melee.h>
#include <sc/sc_melee_local.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <so/so_world.h>
#include <sr/sr_common.h>
#include <ec/ec_mgr.h>
#include <gf/gf_rumble.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_common.h>
#include <it/it_manager.h>
#include <st/loader/st_loader.h>
#include <st/loader/st_loader_stage_star_fox.h>
#include <st/loader/st_loader_manager.h>
#include <st/operator/st_operator.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_controller.h>
#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_network.h>
#include <st/operator/st_operator_uploader.h>
#include <st/st_event_rule.h>
#include <ad/ad_ft_event.h>
#include <ai/ai_mgr.h>
#include <cm/cm_controller_demo.h>
#include <gm/gm_global_corps.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <ml/ml_ft_event.h>
#include <nt/nt_etc_upload_eval.h>
#include <gf/gf_file_io_handle.h>
#include <st/loader/st_loader_info.h>
#include <st/loader/st_loader_sand_bag.h>
#include <st/operator/st_operator_adv_bgm.h>
#include <st/operator/st_operator_appearance_fighter_kumite.h>
#include <st/operator/st_operator_appearance_helper.h>
#include <st/operator/st_operator_debug_reset_fighter.h>
#include <st/operator/st_operator_debug_stage_pause.h>
#include <st/operator/st_operator_defeat_boss.h>
#include <st/operator/st_operator_drop_item_for_event.h>
#include <st/operator/st_operator_end_production.h>
#include <st/operator/st_operator_fighter_change.h>
#include <st/operator/st_operator_fighter_rebirth_adventure.h>
#include <st/operator/st_operator_info_adventure.h>
#include <st/operator/st_operator_info_melee.h>
#include <st/operator/st_operator_info_training.h>
#include <st/operator/st_operator_info_wifi_melee.h>
#include <st/operator/st_operator_info_wifi_practice.h>
#include <st/operator/st_operator_null_go.h>
#include <st/operator/st_operator_ready_go_homerun.h>
#include <st/operator/st_operator_rule_adventure.h>
#include <st/operator/st_operator_rule_homerun.h>
#include <st/operator/st_operator_rule_kumite.h>
#include <st/operator/st_operator_rule_targetbreak.h>
#include <st/operator/st_operator_sudden_death.h>
#include <st/st_event_rule_grow_up.h>
#include <st/stage.h>
#include <types.h>

// A static pair of the module that its initializer function fills in (the same shape as the one of scButton).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scMeleeEntry {
    int m_id;
    int m_shown;
    scMeleeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scMeleeEntry s_entryHidden(0xFF, 0);
static scMeleeEntry s_entryShown(0xFF, 1);

// The melee mode the scene keeps while it runs; the other melee scenes copy it from GameGlobal as well.
gmGlobalModeMelee lbl_1_bss_90;
// The notification the replay recorder sends when a sync command arrives; it remembers the command 6.
class NoContest_IKeyRecord_SyncCommandCallback : public ipKeyRecorder::CallBack {
public:
    virtual bool notify_SyncCommand(u8 command, u16 value);
    u8 m_unk4;
};

// The result of the sudden death; process merges it into the result of the match.
static gmResultInfo s_suddenDeathResult;

// HYPOTHESIS: one entry of the table of boot parameters (five words) that the current boot parameter is taken from.
struct scMeleeBootParam {
    union {
        int m_unk[5];
        struct {
            int m_unk0;
            int m_unk4;         // what the scene starts with
            u32 m_gameMode;     // the game mode a replay of the entry runs in
            int m_unkC;         // what a replay starts with
            u8 m_unk10_b7 : 1;  // an online match
            u8 m_unk10_b6 : 1;
            u8 m_unk10_b5 : 1;
            u8 m_unk10_b4 : 1;
            u8 m_unk10_b3 : 1;
            u32 m_unk10_b2 : 1;
            bool m_unk10_b1 : 1;
            u8 m_unk10_b0 : 1;
            bool m_unk11_b7 : 1;
            u8 m_unk11_b0 : 7;
        };
    };
    // Word by word, the way every copy of an entry is made.
    scMeleeBootParam& operator=(const scMeleeBootParam& other) {
        m_unk[0] = other.m_unk[0];
        m_unk[1] = other.m_unk[1];
        m_unk[2] = other.m_unk[2];
        m_unk[3] = other.m_unk[3];
        m_unk[4] = other.m_unk[4];
        return *this;
    }
};
static scMeleeBootParam s_bootParams[34] = {
    { { 0, 5, 0, 5, 0x02800000 } },
    { { 1, 1, 0, 0, 0x02800000 } },
    { { 2, 5, 2, 0, 0x00000000 } },
    { { 3, 4, 3, 0, 0x01000000 } },
    { { 4, 5, 4, 0, 0x00000000 } },
    { { 5, 5, 5, 0, 0x00000000 } },
    { { 6, 5, 6, 0, 0x08000000 } },
    { { 7, 5, 7, 0, 0x00000000 } },
    { { 8, 6, 8, 4, 0x01000000 } },
    { { 9, 6, 9, 4, 0x01000000 } },
    { { 10, 6, 10, 5, 0x11000000 } },
    { { 11, 5, 11, 0, 0x00000000 } },
    { { 12, 5, 12, 0, 0x00000000 } },
    { { 13, 0, 13, 0, 0x04000000 } },
    { { 14, 0, 0, 0, 0xC2800000 } },
    { { 15, 0, 15, 0, 0x20000000 } },
    { { 16, 0, 10, 0, 0xD1000000 } },
    { { 17, 0, 17, 0, 0x20000000 } },
    { { 18, 0, 9, 0, 0xC1000000 } },
    { { 19, 0, 19, 0, 0x20000000 } },
    { { 20, 0, 20, 0, 0xC0000000 } },
    { { 21, 0, 21, 0, 0xC0000000 } },
    { { 22, 0, 22, 0, 0x20000000 } },
    { { 23, 0, 23, 0, 0x02800000 } },
    { { 24, 0, 0, 0, 0x82800000 } },
    { { 25, 0, 25, 0, 0x20000000 } },
    { { 26, 0, 26, 0, 0x82800000 } },
    { { 27, 0, 27, 0, 0x20000000 } },
    { { 28, 0, 0, 0, 0x82800000 } },
    { { 29, 0, 29, 0, 0x20000000 } },
    { { 30, 0, 30, 0, 0x00800000 } },
    { { 31, 0, 31, 0, 0x00000000 } },
    { { 32, 0, 32, 0, 0x00000000 } },
    { { 33, 0, 33, 0, 0x00800000 } },
};
static scMeleeBootParam s_currentBootParam;
static NoContest_IKeyRecord_SyncCommandCallback s_noContest;

// HYPOTHESIS: the structure the boot parameter number comes from (the high six bits of its byte 8).
struct scMeleeBootInfo {
    u8 m_unk0[8];
    u8 m_index : 6;
    u8 : 2;
};

static inline scMeleeBootParam* getBootParam(int index) {
    if (index >= 0 && index <= 0x22) {
        return &s_bootParams[index];
    }
    return NULL;
}

// HYPOTHESIS: the event-wide tuning block of sora_melee (see st_event_rule.cpp); the scene resets the one instance.
struct GlobalEventRule {
    bool unk0_80 : 1;
    bool unk0_40 : 1;
    bool unk0_20 : 1;
    bool unk0_10 : 1;
    bool unk0_08 : 1;
    bool unk0_04 : 1;
    bool unk0_02 : 1;
    bool : 1;
    float m_rates[5];
    void init();
};
extern GlobalEventRule lbl_27_bss_5B58;

// What the scene touches of the file io manager.
struct scMeleeFileIOFlags {
    u8 m_unk0[0x98];
    u8 m_unk98_b7 : 1;
    u8 m_unk98_b6 : 1;
    u8 m_unk98_b5 : 1;
    u8 m_unk98_b4 : 1;
    u8 m_unk98_b3 : 4;
};
struct scMeleeItemSets {
    u8 m_unk0[0xC];
    gmStageData::ItemCollection m_sets[4];
};
// The camera shake (0x8009D2DC gives the one instance).
extern "C" cmQuake* fn_8009D2DC();
extern "C" void fn_8009C61C(CameraController* camera);
extern "C" void fn_8009C968(CameraController* camera, bool isReplay);
extern "C" void fn_8009CC28(CameraController* camera);
extern "C" void srand(unsigned int seed);
extern "C" void fn_800CCEC4(muWifiInterfaceTask* task, int);
extern "C" void fn_800D9558(muWifiInterfaceTask* task);

// sora_melee: the event work of the replays, helpers of the player loader, the rule and the debug operators.
extern "C" mlFtEvent* fn_27_27EB3C();
extern "C" void fn_27_23E34C(stLoaderPlayer* loader);
extern "C" void fn_27_24BFA4(gmResultInfo* result);
extern "C" void fn_27_24DD38(gmResultInfo* result);
extern "C" bool fn_27_2544C8(void* noContest);
extern "C" void fn_27_2544D0(void* noContest);
extern "C" void fn_27_2544DC(void* debugIntrusion);

// TODO: clean up - the constructors of these two operators still have their address names in sora_melee.
extern "C" stOperatorRuleMelee* fn_27_248C90(stOperatorRuleMelee* rule, u8 arg);
extern "C" stOperatorNetworkMelee* fn_27_254AC8(stOperatorNetworkMelee* network);

scMelee* scMelee::create() {
    return new (Heaps::GlobalMode) scMelee("scMelee");
}

scMelee::scMelee(const char* name) : gfScene(name) {
    m_screenHandle.unk0 = -1;
    m_slowId.m_id = 0xFF;
    m_speedSlowId.m_id = 0xFF;
    clearInstance();
}

scMelee::~scMelee() { }

void scMelee::clearInstance() {
    m_loaderStage = NULL;
    m_loaderStageStarFox = NULL;
    m_loaderInfo = NULL;
    m_loaderStageSe = NULL;
    m_loaderPokemonSe = NULL;
    m_loaderSandbag = NULL;
    m_loaderStageAdvCommon = NULL;
    m_operatorBgm = NULL;
    m_operatorAppearanceFighter = NULL;
    m_operatorReadyGo = NULL;
    m_operatorDropItem = NULL;
    m_operatorRuleGameMode = NULL;
    m_operatorRuleMelee = NULL;
    m_operatorReadyGoSuddenDeath = NULL;
    m_operatorNoContest = NULL;
    m_operatorNetwork = NULL;
    m_operatorController = NULL;
    m_operatorInfo = NULL;
    m_operatorFighterChange = NULL;
    m_operatorDefeatBoss = NULL;
    m_operatorEndProduction = NULL;
    m_operatorAppearanceHelper = NULL;
    m_operatorUploader = NULL;
    m_eventRule = NULL;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_loaderPlayers[i] = NULL;
        m_operatorFighterRebirths[i] = NULL;
    }
    m_operatorDebugIntrusions[0] = NULL;
    m_operatorDebugIntrusions[1] = NULL;
    m_operatorDebugFighterReset = NULL;
    m_operatorDebugStagePause = NULL;
    m_stageEvent = NULL;
    m_handle0 = scMeleeHandle();
    m_handle1 = scMeleeHandle();
    m_handle2 = scMeleeHandle();
    m_unkD0 = 0;
    m_unkD1 = 4;
    m_endNum = 0;
    memset(&lbl_1_bss_90, 0, 0x320);
    memset(&s_suddenDeathResult, 0, sizeof(s_suddenDeathResult));
    s_currentBootParam = s_bootParams[0];
    unkD8_b7 = 0;
    unkD8_b6 = 0;
    m_unkDC = 0;
    unkD8_b4 = 0;
    unkD8_b5 = 1;
    unkD8_b3 = 0;
    unkD8_b2 = 0;
    unkD8_b1 = 1;
    lbl_27_bss_5B58.init();
    gfSlowManager::reset();
    m_slowId.m_id = 0xFF;
    m_speedSlowId.m_id = 0xFF;
    m_unkFC = 1;
    m_padFlags = g_gfPadSystem->m_motorMask;
    g_efScreen->reset();
    m_screenHandle.unk0 = -1;
    gfApplication* app = g_gfApplication;
    app->m_frameRate = 60;
    app->unkFC = 60;
    fn_8009C61C(CameraController::getInstance());
    m_unkE8 = 0;
    s_noContest.m_unk4 = 0;
}

void scMelee::createManagers() {
    if (g_HeapInfos[0xD].m_name != NULL) {
        phInterface* physics = new (Heaps::Physics) phInterface();
        phInterface::s_instance = physics;
        static_cast<gfTask*>(physics)->init();
    }
    g_ftManager->setDefault();
    g_ftManager->start();
    scMeleeItemSets* sets = reinterpret_cast<scMeleeItemSets*>(g_GameGlobal->m_stageData);
    sets->m_sets[0].m_num = 0;
    sets->m_sets[1].m_num = 0;
    sets->m_sets[2].m_num = 0;
    sets->m_sets[3].m_num = 0;
    g_gfSceneRoot->unk465_5 = 0;
    reinterpret_cast<scMeleeFileIOFlags*>(g_gfFileIOManager)->m_unk98_b4 = 0;
}

extern "C" void fn_8011031C(gmPlayerInitData* player);
extern "C" void fn_80110368(gmPlayerInitData* player);
extern "C" void fn_80110410(gmGlobalModeMelee* melee);
extern int g_ftItemEnabled;
extern void gmGlobalCorpsConvertAllStarToCorps(gmGlobalCorps* corps);

// Makes the managers, the loaders and the operators the game mode of the match needs and connects them.
void scMelee::start() {
    clearInstance();
    startPatch();
    lbl_1_bss_90 = *g_GameGlobal->m_modeMelee;
    srand(lbl_1_bss_90.m_meleeInitData.m_0x4C);
    srandi(lbl_1_bss_90.m_meleeInitData.m_0x4C);
    m_randSeed = lbl_1_bss_90.m_meleeInitData.m_0x4C;
    OSReport("\x1b[35mmelee random seed: 0x%08x\x1b[0m\n", lbl_1_bss_90.m_meleeInitData.m_0x4C);
    m_operatorController = newOperatorController(Heaps::System);
    if (m_operatorController != NULL) {
        startController__20stOperatorControllerFv(m_operatorController, lbl_1_bss_90.m_meleeInitData.m_0x82_6);
    }
    if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
        ipSwitch::getInstance()->m_keyRecorder->addCallBack(&s_noContest);
        s_noContest.m_unk4 = 0;
    }
    bool isDropItem = true;
    if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 5 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x1F || lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x20) {
        isDropItem = false;
    }
    g_GameGlobal->initGameFrame();
    g_GameGlobal->initGameFrameForReplay();
    g_gfApplication->clearPause();
    stLoaderManager::create();
    createManagers();
    for (int i = 0; i < MAX_PLAYERS && i < 7; i++) {
        m_loaderPlayers[i] = g_stLoaderManager->m_loaderPlayers[i];
        if (m_loaderPlayers[i] != NULL) {
            m_loaderPlayers[i]->m_mode = stLoaderPlayer::Mode_Entry;
        }
        if (m_loaderPlayers[i] != NULL) {
            m_loaderPlayers[i]->m_58 = 0;
        }
        if (m_loaderPlayers[i] != NULL) {
            fn_27_23BB10(m_loaderPlayers[i]);
        }
        if (m_loaderPlayers[i] != NULL) {
            m_loaderPlayers[i]->m_5d_7 = false;
        }
        if (m_loaderPlayers[i] != NULL) {
            m_loaderPlayers[i]->m_5d_6 = true;
        }
    }
    m_loaderStage = static_cast<stLoaderStage*>(g_stLoaderManager->m_loaderStage);
    m_loaderStageStarFox = static_cast<stLoaderStageStarFox*>(g_stLoaderManager->m_loaderStageAlt);
    m_loaderStageSe = static_cast<stLoader*>(g_stLoaderManager->m_loaderStageSe);
    m_loaderPokemonSe = static_cast<stLoader*>(g_stLoaderManager->m_loaderPokemonSe);
    m_loaderInfo = static_cast<stLoaderInfo*>(g_stLoaderManager->m_loaderInfo);
    m_loaderSandbag = static_cast<stLoaderSandBag*>(g_stLoaderManager->m_loaderSandbag);
    m_loaderStageAdvCommon = static_cast<stLoader*>(g_stLoaderManager->m_loaderStageAdvCommon);
    if (fn_8009D2DC() != NULL) {
        float scale = lbl_1_bss_90.m_meleeInitData.m_cameraShakeScale;
        scale = (0.0f != scale) ? scale : 1.0f;
        fn_8009D2DC()->unkC = scale;
        cmQuake* quake = fn_8009D2DC();
        float value = quake->unkC;
        scale = 1.0f;
        quake->unk8 = value * scale;
    }
    if (!s_currentBootParam.m_unk10_b3) {
        g_ftManager->setMode(0);
        g_ftManager->m_gameRule = lbl_1_bss_90.m_meleeInitData.m_gameRule;
        g_ftManager->m_isStamina = (u8)lbl_1_bss_90.m_meleeInitData.m_isStamina ? true : false;
        bool isTeamAttack = false;
        if ((u8)lbl_1_bss_90.m_meleeInitData.m_isTeams == 1 && lbl_1_bss_90.m_meleeInitData.m_isTeamAttack) {
            isTeamAttack = true;
        }
        ftManager* manager = g_ftManager;
        manager->m_isTeams = (u8)lbl_1_bss_90.m_meleeInitData.m_isTeams == 1;
        manager->m_isTeamAttack = isTeamAttack;
        g_ftManager->m_isDiscretionFinal = s_currentBootParam.m_unk11_b7;
        g_ftManager->unk6e_10 = s_currentBootParam.m_unk11_b7;
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 9 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x12) {
            g_ftManager->m_noOnePatternOffsett = true;
        } else {
            g_ftManager->m_noOnePatternOffsett = s_currentBootParam.m_unk11_b7;
        }
        g_ftManager->m_isHomerun = false;
        aiMgr::setAdventureMd(0);
        CameraController::getInstance()->changeInput(lbl_1_bss_90.m_meleeInitData.m_0x5_3 == 1 ? CameraController::MeleeFixed : CameraController::AI);
        fn_8009C968(CameraController::getInstance(), unkD8_b3 && lbl_1_bss_90.m_meleeInitData.m_gameMode != 9 && lbl_1_bss_90.m_meleeInitData.m_gameMode != 8);
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode != 0x1F) {
            m_stageEvent = !s_currentBootParam.m_unk10_b2 ? mlFtEvent::create() : fn_27_27EB3C();
            m_operatorBgm = new (Heaps::System) stOperatorBgm();
            if (m_operatorBgm != NULL) {
                m_operatorBgm->unk58 = 0x5A;
            }
        }
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (m_loaderPlayers[i] != NULL) {
                m_operatorFighterRebirths[i] = new (Heaps::System) stOperatorFighterRebirth();
                if (m_operatorFighterRebirths[i] != NULL) {
                    m_operatorFighterRebirths[i]->unk50 = m_loaderPlayers[i];
                }
            }
        }
        if (lbl_1_bss_90.m_meleeInitData.m_stageKind == 0x18 || lbl_1_bss_90.m_meleeInitData.m_stageKind == 0x25) {
            g_soWorld->m_8 = 0.07f;
        }
        if (lbl_1_bss_90.m_meleeInitData.m_stageKind == 0x34) {
            g_ftManager->m_isHomerun = true;
        }
    }
    switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
    case 6: {
        g_ftManager->setMode(1);
        aiMgr::setAdventureMd(1);
        CameraController::getInstance()->changeInput(CameraController::Adventure);
        m_stageEvent = adFtEvent::create();
        m_operatorBgm = new (Heaps::System) stOperatorAdvBgm();
        m_operatorDefeatBoss = new (Heaps::System) stOperatorDefeatBoss();
        m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        m_operatorInfo = new (Heaps::System) stOperatorInfoAdventure();
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        bool isRunGo = true;
        if (g_GameGlobal->m_advData->m_flags.m_unk1) {
            isRunGo = false;
        }
        m_operatorReadyGo = new (Heaps::System) stOperatorNullGo(isRunGo);
        m_operatorReadyGoSuddenDeath = new (Heaps::System) stOperatorNullGo(isRunGo);
        m_operatorRuleGameMode = new (Heaps::System) stOperatorRuleAdventure();
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (m_loaderPlayers[i] != NULL) {
                if (m_loaderPlayers[i] != NULL) {
                    m_loaderPlayers[i]->m_mode = stLoaderPlayer::Mode_Appear;
                }
                m_operatorFighterRebirths[i] = new (Heaps::System) stOperatorFighterRebirthAdventure();
                if (m_operatorFighterRebirths[i] != NULL) {
                    m_operatorFighterRebirths[i]->unk50 = m_loaderPlayers[i];
                }
            }
        }
        Vec3f pos(0.0f, 20.0f, 200.0f);
        if (m_loaderPlayers[0] != NULL) {
            m_loaderPlayers[0]->m_5d_7 = true;
        }
        if (m_loaderPlayers[1] != NULL) {
            m_loaderPlayers[1]->m_5d_7 = true;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_loaderPlayers[1] != NULL) {
            m_loaderPlayers[1]->m_58 = 1;
        }
        m_operatorAppearanceHelper = new (Heaps::System) stOperatorAppearanceHelper();
        if (m_operatorAppearanceHelper != NULL) {
            m_operatorAppearanceHelper->m_loaderPlayer = m_loaderPlayers[1];
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(7, m_unkDC);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(false);
        }
        break;
    }
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 7:
    case 11:
    case 12:
    case 23:
    case 30:
    case 33:
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 4 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 5) {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(9, m_unkDC);
            }
        } else if (lbl_1_bss_90.m_meleeInitData.m_corpsKind == 4) {
            gmGlobalCorps* corps = g_GameGlobal->m_corps;
            gmGlobalCorpsConvertAllStarToCorps(corps);
            if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 2) {
                if (m_loaderInfo != NULL) {
                    m_loaderInfo->setResouceType(4, m_unkDC);
                }
            } else if (corps->m_flags_6) {
                if (m_loaderInfo != NULL) {
                    m_loaderInfo->setResouceType(3, m_unkDC);
                }
            } else {
                if (m_loaderInfo != NULL) {
                    m_loaderInfo->setResouceType(2, m_unkDC);
                }
            }
        } else if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 7) {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(8, m_unkDC);
            }
        } else {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(0, m_unkDC);
            }
        }
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x17) {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setOnline(true);
            }
            m_operatorInfo = new (Heaps::System) stOperatorInfoWifiMelee(false);
        } else {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setOnline(false);
            }
            m_operatorInfo = new (Heaps::System) stOperatorInfoMelee();
        }
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        if (lbl_1_bss_90.m_meleeInitData.m_0x2_5) {
            m_operatorReadyGo = new (Heaps::System) stOperatorNullGo(true);
            m_operatorReadyGoSuddenDeath = new (Heaps::System) stOperatorNullGo(true);
        } else {
            m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
            m_operatorReadyGoSuddenDeath = new (Heaps::System) stOperatorSuddenDeath();
        }
        m_operatorFighterChange = new (Heaps::System) stOperatorFighterChange();
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleGameMode = work;
        }
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleMelee = work;
        }
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 2 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 4) {
            m_operatorEndProduction = new (Heaps::System) stOperatorEndProduction();
        }
        switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
        case 2:
            if (m_operatorInfo != NULL) {
                m_operatorInfo->startEventCursor();
            }
            break;
        case 7:
            startEvent();
            if (m_operatorInfo != NULL) {
                m_operatorInfo->startEventCursor();
            }
            lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
            break;
        case 5:
        case 12:
            m_eventRule = new (Heaps::System) stEventRuleStageEnd();
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->unk54 = m_eventRule;
            }
            g_ftManager->unk6c_80 = false;
            break;
        case 33:
            lbl_1_bss_90.m_playersInitData[0].m_state = 0;
            lbl_1_bss_90.m_playersInitData[1].m_state = 0;
            lbl_1_bss_90.m_playersInitData[2].m_state = 0;
            lbl_1_bss_90.m_playersInitData[3].m_state = 0;
            CameraController::getInstance()->changeInput(CameraController::Demo);
            static_cast<cmDemoController*>(CameraController::getInstance()->m_demoController)->setTargetType(0);
            m_eventRule = new (Heaps::System) stEventRuleDemoCamera();
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->unk54 = m_eventRule;
            }
            g_gfPadSystem->maskMotor(0xFF);
            break;
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_resultInfo = &s_suddenDeathResult;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        if (m_operatorRuleGameMode != NULL) {
            m_operatorRuleGameMode->notifyEventSetupCorps();
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        if (lbl_1_bss_90.m_meleeInitData.m_corpsKind == 4) {
            gmGlobalCorps* corps = g_GameGlobal->m_corps;
            lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
            u8 num = corps->_1 < (u8)corps->m_numFightersInCurrentStage ? corps->_1 : (u8)corps->m_numFightersInCurrentStage;
            int end = corps->_0 + num < 7 ? corps->_0 + num : 7;
            for (int i = corps->_0; i < end; i++) {
                lbl_1_bss_90.m_playersInitData[i].m_state = 1;
            }
            lbl_1_bss_90.m_meleeInitData.m_numPlayers = end;
        }
        break;
    case 14:
    case 24:
    case 28:
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(0, m_unkDC);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(true);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoWifiMelee(true);
        {
            stOperatorNetworkMelee* work = static_cast<stOperatorNetworkMelee*>(operator new(sizeof(stOperatorNetworkMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_254AC8(work);
            }
            m_operatorNetwork = work;
        }
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
        m_operatorReadyGoSuddenDeath = new (Heaps::System) stOperatorSuddenDeath();
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 1);
            }
            m_operatorRuleGameMode = work;
        }
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 1);
            }
            m_operatorRuleMelee = work;
        }
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_resultInfo = &s_suddenDeathResult;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        break;
    case 15:
    case 17:
    case 19:
    case 25:
    case 29:
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(true);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoWifiPractice();
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        m_operatorReadyGo = new (Heaps::System) stOperatorNullGo(true);
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleGameMode = work;
        }
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleMelee = work;
        }
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_resultInfo = &s_suddenDeathResult;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        g_ftManager->unk6c_80 = false;
        g_ftManager->unk6e_04 = true;
        g_GameGlobal->m_modeMelee->m_playersInitData[0].m_0x9 = 1;
        break;
    case 10: {
        switch (lbl_1_bss_90.m_meleeInitData.m_corpsKind) {
        default:
            lbl_1_bss_90.m_meleeInitData.m_corpsKind = 5;
        case 5:
        case 6:
        case 7:
        case 8:
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(3, m_unkDC);
            }
            break;
        case 9:
        case 10:
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(4, m_unkDC);
            }
            break;
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(false);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoMelee();
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
        m_operatorFighterChange = new (Heaps::System) stOperatorFighterChange();
        m_operatorRuleGameMode = new (Heaps::System) stOperatorRuleKumite(0);
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        if (m_operatorRuleGameMode != NULL) {
            m_operatorRuleGameMode->notifyEventSetupCorps();
        }
        lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
        int end = lbl_1_bss_90.m_meleeInitData.m_numPlayers + 5 < 7 ? lbl_1_bss_90.m_meleeInitData.m_numPlayers + 5 : 7;
        for (int i = lbl_1_bss_90.m_meleeInitData.m_numPlayers; i < end; i++) {
            lbl_1_bss_90.m_playersInitData[i].m_state = 1;
        }
        lbl_1_bss_90.m_meleeInitData.m_numPlayers = end;
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        break;
    }
    case 16: {
        switch (lbl_1_bss_90.m_meleeInitData.m_corpsKind) {
        default:
            lbl_1_bss_90.m_meleeInitData.m_corpsKind = 5;
        case 5:
        case 6:
        case 7:
        case 8:
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(3, m_unkDC);
            }
            break;
        case 9:
        case 10:
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setResouceType(4, m_unkDC);
            }
            break;
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(true);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoWifiMelee(true);
        {
            stOperatorNetworkMelee* work = static_cast<stOperatorNetworkMelee*>(operator new(sizeof(stOperatorNetworkMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_254AC8(work);
            }
            m_operatorNetwork = work;
        }
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
        m_operatorFighterChange = new (Heaps::System) stOperatorFighterChange();
        m_operatorRuleGameMode = new (Heaps::System) stOperatorRuleKumite(1);
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        if (m_operatorRuleGameMode != NULL) {
            m_operatorRuleGameMode->notifyEventSetupCorps();
        }
        lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
        int end = lbl_1_bss_90.m_meleeInitData.m_numPlayers + 5 < 7 ? lbl_1_bss_90.m_meleeInitData.m_numPlayers + 5 : 7;
        for (int i = lbl_1_bss_90.m_meleeInitData.m_numPlayers; i < end; i++) {
            lbl_1_bss_90.m_playersInitData[i].m_state = 1;
        }
        lbl_1_bss_90.m_meleeInitData.m_numPlayers = end;
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        break;
    }
    case 8: {
        gmMeleeInitData* melee = &g_GameGlobal->m_modeMelee->m_meleeInitData;
        melee->m_level = melee->m_subStageKind;
    }
    case 3:
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(6, m_unkDC);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(false);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoMelee();
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 3) {
            m_operatorEndProduction = new (Heaps::System) stOperatorEndProduction();
        }
        m_operatorRuleGameMode = new (Heaps::System) stOperatorRuleTargetBreak();
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        break;
    case 13:
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(5, m_unkDC);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(false);
        }
        m_operatorInfo = new (Heaps::System) stOperatorInfoTraining();
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGo(s_currentBootParam.m_unk10_b1);
        m_operatorFighterChange = new (Heaps::System) stOperatorFighterChange();
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleGameMode = work;
        }
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleMelee = work;
        }
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_resultInfo = &s_suddenDeathResult;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
        lbl_1_bss_90.m_meleeInitData.m_numPlayers = 4;
        for (int i = 1; i < 4; i++) {
            lbl_1_bss_90.m_playersInitData[i].m_state = 1;
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        g_ftManager->unk6c_80 = false;
        break;
    case 31:
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(0, m_unkDC);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setOnline(false);
        }
        m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        m_operatorReadyGo = new (Heaps::System) stOperatorNullGo(false);
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleGameMode = work;
        }
        {
            stOperatorRuleMelee* work = static_cast<stOperatorRuleMelee*>(operator new(sizeof(stOperatorRuleMelee), Heaps::System));
            if (work != NULL) {
                work = fn_27_248C90(work, 0);
            }
            m_operatorRuleMelee = work;
        }
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_resultInfo = &s_suddenDeathResult;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleGameMode;
        }
        g_ftManager->unk6c_80 = false;
        break;
    case 9:
    case 18:
        if (m_loaderSandbag != NULL) {
            m_loaderSandbag->unk64 = true;
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setResouceType(1, m_unkDC);
        }
        if (s_currentBootParam.m_unk10_b7) {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setOnline(true);
            }
            m_operatorInfo = new (Heaps::System) stOperatorInfoWifiMelee(true);
            {
                stOperatorNetworkMelee* work = static_cast<stOperatorNetworkMelee*>(operator new(sizeof(stOperatorNetworkMelee), Heaps::System));
                if (work != NULL) {
                    work = fn_27_254AC8(work);
                }
                m_operatorNetwork = work;
            }
        } else {
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setOnline(false);
            }
            m_operatorInfo = new (Heaps::System) stOperatorInfoMelee();
            m_operatorNetwork = new (Heaps::System) stOperatorNetworkNull();
        }
        m_operatorReadyGo = new (Heaps::System) stOperatorReadyGoHomerun();
        m_operatorRuleGameMode = new (Heaps::System) stOperatorRuleTimeHomerun();
        if (s_currentBootParam.m_unk10_b1) {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighter();
        } else {
            m_operatorAppearanceFighter = new (Heaps::System) stOperatorAppearanceFighterKumite(1);
        }
        if (m_operatorRuleGameMode != NULL) {
            static_cast<stOperatorRuleTimeHomerun*>(m_operatorRuleGameMode)->m_loaderSandbag = m_loaderSandbag;
        }
        if (m_operatorRuleGameMode != NULL) {
            static_cast<stOperatorRuleTimeHomerun*>(m_operatorRuleGameMode)->m_loaderPlayers[0] = m_loaderPlayers[0];
        }
        if (m_operatorRuleGameMode != NULL) {
            static_cast<stOperatorRuleTimeHomerun*>(m_operatorRuleGameMode)->m_loaderPlayers[1] = m_loaderPlayers[1];
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_c0 = m_unkDC;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorInfo = m_operatorInfo;
        }
        lbl_1_bss_90.m_meleeInitData.m_isTeams = false;
        lbl_1_bss_90.m_playersInitData[2].m_state = 1;
        lbl_1_bss_90.m_meleeInitData.m_numPlayers = 3;
        for (int i = 0; i < 2; i++) {
            if (lbl_1_bss_90.m_playersInitData[i].m_stockCount == 0) {
                lbl_1_bss_90.m_playersInitData[i].m_state = 3;
            }
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        g_ftManager->unk6c_80 = false;
        g_sndSystem->m_hbmState = 1;
        break;
    }
    if (!s_currentBootParam.m_unk10_b1) {
        for (int i = 0; i < MAX_PLAYERS && i < 7; i++) {
            if (m_loaderPlayers[i] != NULL) {
                m_loaderPlayers[i]->m_mode = stLoaderPlayer::Mode_Appear;
            }
        }
    }
    if (!s_currentBootParam.m_unk10_b3 && isDropItem) {
        if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 7) {
            m_operatorDropItem = new (Heaps::System) stOperatorDropItemEvent();
        } else {
            m_operatorDropItem = new (Heaps::System) stOperatorDropItemMelee("stOperatorDropItemMelee");
        }
    }
    if (m_loaderStageStarFox != NULL) {
        if (lbl_1_bss_90.m_meleeInitData.m_stageKind == 0x13) {
            m_loaderStageStarFox->shuffuleTable(4);
        } else {
            m_loaderStageStarFox->shuffuleTable(3);
        }
    }
    mlFtEvent* event = m_stageEvent;
    if (event != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            event->m_operatorRebirths[i] = m_operatorFighterRebirths[i];
        }
    }
    stOperatorRule* rule = m_operatorRuleGameMode;
    if (rule != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            rule->m_operatorFighterRebirths[i] = m_operatorFighterRebirths[i];
        }
    }
    stOperatorInfo* info = m_operatorInfo;
    if (info != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            info->m_loaderPlayers[i] = m_loaderPlayers[i];
        }
    }
    if (m_operatorAppearanceFighter != NULL) {
        m_operatorAppearanceFighter->unk90 = m_operatorReadyGo;
    }
    stOperatorFighterChange* fighterChange = m_operatorFighterChange;
    if (fighterChange != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            fighterChange->m_loaderPlayers[i] = m_loaderPlayers[i];
        }
    }
    stOperatorAppearanceFighter* appearance = m_operatorAppearanceFighter;
    if (appearance != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            appearance->unk74[i] = m_loaderPlayers[i];
        }
    }
    stOperatorReadyGo* readyGo = m_operatorReadyGo;
    if (readyGo != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            readyGo->m_loaders[i] = m_loaderPlayers[i];
        }
    }
    if (m_operatorReadyGo != NULL) {
        m_operatorReadyGo->m_operatorBgm = m_operatorBgm;
    }
    stOperatorReadyGo* suddenDeath = m_operatorReadyGoSuddenDeath;
    if (suddenDeath != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            suddenDeath->m_loaders[i] = m_loaderPlayers[i];
        }
    }
    if (m_operatorReadyGoSuddenDeath != NULL) {
        m_operatorReadyGoSuddenDeath->m_operatorBgm = m_operatorBgm;
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->setOperatorBgm(m_operatorBgm);
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->setOperatorNetwork(m_operatorNetwork);
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->setOperatorController(m_operatorController);
    }
    if (m_operatorRuleMelee != NULL) {
        m_operatorRuleMelee->setOperatorBgm(m_operatorBgm);
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->unk75 = unkD8_b3;
    }
    if (m_operatorRuleMelee != NULL) {
        m_operatorRuleMelee->unk75 = unkD8_b3;
    }
    if (s_currentBootParam.m_unk10_b3) {
        if (m_operatorAppearanceFighter != NULL) {
            m_operatorAppearanceFighter->unk74[4] = m_loaderSandbag;
        }
        if (m_operatorReadyGo != NULL) {
            m_operatorReadyGo->m_loaders[4] = m_loaderSandbag;
        }
        if (m_operatorReadyGoSuddenDeath != NULL) {
            m_operatorReadyGoSuddenDeath->m_loaders[4] = m_loaderSandbag;
        }
    } else if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 9 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x12) {
        if (m_operatorAppearanceFighter != NULL) {
            m_operatorAppearanceFighter->unk74[2] = m_loaderSandbag;
        }
    }
    if (lbl_1_bss_90.m_meleeInitData.m_0x82_7) {
        fn_8009CC28(CameraController::getInstance());
    }
    m_unkF4 = 10000;
    m_unkF6 = false;
    m_unkF8 = 0;
    if (g_ftItemEnabled != 0) {
        itManager::getInstance()->m_unkFF5 = false;
        if (!s_currentBootParam.m_unk10_b3 && lbl_1_bss_90.m_meleeInitData.m_gameMode != 0x20 && lbl_1_bss_90.m_meleeInitData.m_stageKind != 0x37 && lbl_1_bss_90.m_meleeInitData.m_stageKind != 0x34 && g_HeapInfos[0x23].m_name != NULL) {
            unkD8_b2 = true;
        }
    }
    if (s_currentBootParam.m_unk10_b3 || s_currentBootParam.m_unk10_b7) {
        unkD8_b1 = false;
    }
}

void scMelee::startPatch() {
    bool isReplay = false;
    if (ipSwitch::getInstance() != NULL
        && ((ipSwitch::getInstance()->m_flags.unk7
             || ((ipSwitch::getInstance()->m_keyRecorder != NULL && ipSwitch::getInstance()->m_keyRecorder->m_mode == ipKeyRecorder::Playing) ? true : false)) ? true : false)) {
        isReplay = true;
    }
    unkD8_b3 = isReplay;
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    m_gameRule = static_cast<GameRule>(mode->m_meleeInitData.m_gameMode);
    setCurrentBootParam(mode);
    if (unkD8_b3 && m_gameRule != s_currentBootParam.m_gameMode) {
        mode->m_meleeInitData.m_gameMode = s_currentBootParam.m_gameMode;
        setCurrentBootParam(mode);
    }
    m_unkDC = unkD8_b3 ? s_currentBootParam.m_unkC | 0x80 : s_currentBootParam.m_unk4;
    if (!unkD8_b3) {
        if (s_currentBootParam.m_unk10_b3) {
            mode->m_meleeInitData.m_stageKind = 0x3D;
        }
        if (s_currentBootParam.m_unk10_b7) {
            mode->m_meleeInitData.m_0x50 = 0;
            mode->m_meleeInitData.m_0x4C = g_muWifiInterfaceTask->setGlobalRandSeed();
            mode->m_meleeInitData.m_0x5_2 = true;
            for (int i = 0; i < MAX_PLAYERS; i++) {
                mode->m_playersInitData[i].m_playerNo = mode->m_playersInitData[i].m_playerId;
            }
            gmPlayerInitData* player;
            muWifiInterfaceTask* const wifi = g_muWifiInterfaceTask;
            if (wifi != NULL) {
                player = mode->m_playersInitData;
                for (int i = 0; i < 4; i++, player++) {
                    if (player->m_state == 0) {
                        if (wifi->isMyPlayerArea(player->m_playerId)) {
                            player->m_padNo = wifi->m_playerAreas[player->m_playerId].unk2Data;
                            player->m_0x3E_7 = 1;
                            player->m_0x3E_6 = 0;
                            m_unkE8 |= 1 << i;
                        } else {
                            player->m_padNo = 0;
                            player->m_0x3E_7 = 0;
                            player->m_0x3E_6 = 1;
                        }
                    } else {
                        player->m_padNo = 0;
                        player->m_0x3E_7 = 1;
                        player->m_0x3E_6 = 0;
                    }
                }
            }
            fixSubcolor();
        } else {
            for (int i = 0; i < MAX_PLAYERS; i++) {
                mode->m_playersInitData[i].m_playerNo = i;
                mode->m_playersInitData[i].m_padNo = mode->m_playersInitData[i].m_controllerNo;
                mode->m_playersInitData[i].m_0x3E_7 = 1;
                mode->m_playersInitData[i].m_0x3E_6 = 0;
            }
            for (int i = 0; i < 4; i++) {
                if (mode->m_playersInitData[i].m_state == 0) {
                    m_unkE8 |= 1 << i;
                }
            }
            u8 gameMode = mode->m_meleeInitData.m_gameMode;
            if (gameMode == 1 || (mode->m_meleeInitData.m_isTeams == 1 && (gameMode == 0 || gameMode == 0x21))) {
                fixSubcolor();
            }
        }
        mode->m_meleeInitData.m_0x5_5 = s_currentBootParam.m_unk11_b7;
        for (int i = 0; i < 4; i++) {
            fn_8011031C(&mode->m_playersInitData[i]);
            fn_80110368(&mode->m_playersInitData[i]);
        }
        if (mode->m_meleeInitData.m_isStamina) {
            mode->m_meleeInitData.m_gameRule = 1;
            for (int i = 0; i < 4; i++) {
                if (mode->m_playersInitData[i].m_state != 3) {
                    mode->m_playersInitData[i].m_stockCount = 1;
                }
            }
        }
        if (mode->m_meleeInitData.m_0x50 == 1) {
            mode->m_meleeInitData.m_0x4C = randi(0x7FFFFFFF);
        }
    } else {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            mode->m_playersInitData[i].m_padNo = 0;
            mode->m_playersInitData[i].m_0x3E_7 = 1;
            mode->m_playersInitData[i].m_0x3E_6 = 0;
            mode->m_playersInitData[i].m_0x1B_6 = false;
        }
    }
    if (s_currentBootParam.m_unk10_b4) {
        m_unkD1 = 7;
        mode->m_meleeInitData.m_cameraShakeScale = 0.25f;
    }
    if (g_ftItemEnabled != 0) {
        bool isOnline = (u8)mode->m_meleeInitData.m_0x5_2 == 1;
        itManager::getInstance()->m_unkBD = isOnline;
    }
    fn_80110410(unkD8_b3 ? NULL : mode);
    u8 mask = m_unkE8;
    ipSwitch::getInstance()->unk26 = mask;
}

void scMelee::setupSuddenDeath() {
    int i;
    int stock;
    GameGlobal* const& global = GameGlobal::getInstance();
    lbl_1_bss_90 = *global->m_modeMelee;
    lbl_1_bss_90.m_meleeInitData.m_gameRule = 1;
    lbl_1_bss_90.m_meleeInitData.m_0x1_1 = false;
    lbl_1_bss_90.m_meleeInitData.m_0x2_7 = false;
    lbl_1_bss_90.m_meleeInitData.m_timeLimitFrames = 0;
    lbl_1_bss_90.m_meleeInitData.m_scoreDisplay = false;
    lbl_1_bss_90.m_meleeInitData.m_isStamina = false;
    lbl_1_bss_90.m_meleeInitData.m_0x3_2 = false;
    lbl_1_bss_90.m_meleeInitData.m_0x5_5 = false;
    gmResultInfo* result = global->m_resultInfo;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_90.m_playersInitData[i].m_state != 3) {
            int startStock;
            do {
                if (((u8*)result)[1] == 1) {
                    gmPlayerResultInfo* info = &result->m_playersResultInfo[lbl_1_bss_90.m_playersInitData[i].m_playerNo];
                    if (info->m_isStamina) {
                        stock = 1;
                        break;
                    }
                    if (info->m_rank == 0) {
                        stock = 1;
                        break;
                    }
                    startStock = info->m_startStockCount;
                    if (result->m_decisionKind == gmResultInfo::Decision_Timeup || *(u32*)&info->_248[0xC] < (u32)result->m_framesElapsed || startStock > 0) {
                        stock = startStock < 0 ? 1 : startStock;
                        break;
                    }
                }
                stock = 1;
            } while (0);
            bool isRemain;
            if (lbl_1_bss_90.m_meleeInitData.m_isTeams == false) {
                isRemain = result->m_playersResultInfo[lbl_1_bss_90.m_playersInitData[i].m_playerNo].m_rank == 0 && stock > 0;
            } else {
                isRemain = result->m_teamResultInfo[(u8)lbl_1_bss_90.m_playersInitData[i].m_teamNo].m_rank == 0 && stock > 0;
            }
            if (isRemain) {
                lbl_1_bss_90.m_playersInitData[i].m_stockCount = 1;
                lbl_1_bss_90.m_playersInitData[i].m_startDamage = 300;
                lbl_1_bss_90.m_playersInitData[i].m_isStamina = false;
            } else {
                lbl_1_bss_90.m_playersInitData[i].m_stockCount = 0;
            }
        }
    }
    g_ftManager->m_gameRule = 1;
    g_ftManager->m_isStamina = 0;
    unkD8_b7 = 0;
    unkD8_b6 = 0;
    unkD8_b4 = 0;
    unkD8_b5 = 1;
}

// Runs the match step by step; the first handle holds the step to go on with in the next frame.
s32 scMelee::process() {
    if (m_operatorController != NULL) {
        m_unkF4++;
        if (m_unkF6 && m_operatorController->isPlaying() && m_operatorController->getMeleeProcessCounter() <= m_unkF4) {
            if (s_currentBootParam.m_unk10_b3) {
                m_loaderStage->enablePause();
            }
            m_unkF8++;
        }
    }
    switch (m_handle0.m_val) {
    case 0:
        m_handle0 = scMeleeHandle(1, 0x689);
    case 0x689:
        if (m_loaderStageAdvCommon != NULL) {
            m_loaderStageAdvCommon->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x68E);
            goto wait;
        case 0x68E:
            if (!m_loaderStageAdvCommon->isEmpty()) {
                while (!m_loaderStageAdvCommon->isLoad()) {
                    m_handle0 = scMeleeHandle(1, 0x694);
                    goto wait;
                case 0x694:;
                }
            }
        }
        if (m_loaderStageSe != NULL) {
            m_loaderStageSe->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x69E);
            goto wait;
        case 0x69E:
            if (!m_loaderStageSe->isEmpty()) {
                while (!m_loaderStageSe->isLoad()) {
                    m_handle0 = scMeleeHandle(1, 0x6A4);
                    goto wait;
                case 0x6A4:;
                }
            }
        }
        if (m_loaderPokemonSe != NULL) {
            m_loaderPokemonSe->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x6AC);
            goto wait;
        case 0x6AC:
            if (!m_loaderPokemonSe->isEmpty()) {
                while (!m_loaderPokemonSe->isLoad()) {
                    m_handle0 = scMeleeHandle(1, 0x6B2);
                    goto wait;
                case 0x6B2:;
                }
            }
        }
        if (!s_currentBootParam.m_unk10_b3 && m_operatorBgm != NULL) {
            m_operatorBgm->requestPrepare();
            while (!m_operatorBgm->isReady()) {
                m_handle0 = scMeleeHandle(1, 0x6BE);
                goto wait;
            case 0x6BE:;
            }
        }
        if (m_loaderStage != NULL) {
            m_loaderStage->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x6C7);
            goto wait;
        case 0x6C7:
            while (!m_loaderStage->isLoad()) {
                m_handle0 = scMeleeHandle(1, 0x6CC);
                goto wait;
            case 0x6CC:;
            }
            if (m_loaderStageStarFox != NULL) {
                m_loaderStageStarFox->requestOnce();
                m_handle0 = scMeleeHandle(1, 0x6D2);
                goto wait;
            case 0x6D2:
                while (!m_loaderStageStarFox->isLoad()) {
                    m_handle0 = scMeleeHandle(1, 0x6D7);
                    goto wait;
                case 0x6D7:;
                }
            }
            if (s_currentBootParam.m_unk10_b3) {
                if (g_ftItemEnabled != 0) {
                    itManager::getInstance()->start(2);
                    while (!itManager::getInstance()->isCompFigureTexPreloadAll()) {
                        m_handle0 = scMeleeHandle(1, 0x6E1);
                        goto wait;
                    case 0x6E1:;
                    }
                }
                m_loaderStage->entryEntity();
                if (m_loaderStageStarFox != NULL) {
                    m_loaderStageStarFox->setStage(m_loaderStage->getStage());
                }
                if (m_operatorInfo != NULL) {
                    m_operatorInfo->startOperator();
                }
                if (m_operatorRuleGameMode != NULL) {
                    m_operatorRuleGameMode->notifyEventStartStage();
                }
            }
            m_unkF4 = 0;
            m_unkF6 = true;
            m_unkF8 = 0;
            if (s_currentBootParam.m_unk10_b3) {
                m_handle0 = scMeleeHandle(1, 0x6ED);
                goto wait;
            case 0x6ED:
                m_handle0 = scMeleeHandle(1, 0x6EE);
                goto wait;
            case 0x6EE:;
            }
        }
        if (s_currentBootParam.m_unk10_b3 == 1 && m_operatorBgm != NULL) {
            m_operatorBgm->requestPrepare();
            while (!m_operatorBgm->isReady()) {
                m_handle0 = scMeleeHandle(1, 0x6F9);
                goto wait;
            case 0x6F9:;
            }
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x703);
            goto wait;
        case 0x703:
            if (!m_loaderInfo->isEmpty()) {
                while (!m_loaderInfo->isLoad()) {
                    m_handle0 = scMeleeHandle(1, 0x70A);
                    goto wait;
                case 0x70A:;
                }
                m_loaderInfo->entryEntity();
                m_handle0 = scMeleeHandle(1, 0x70E);
                goto wait;
            case 0x70E:;
            }
        }
        for (m_unkD0 = 0; m_unkD0 < m_unkD1; m_unkD0++) {
            if (m_loaderPlayers[m_unkD0] != NULL) {
                if (!m_loaderPlayers[m_unkD0]->m_unk46) {
                    m_loaderPlayers[m_unkD0]->requestOnce();
                    m_handle0 = scMeleeHandle(1, 0x720);
                    goto wait;
                case 0x720:;
                }
                if (!m_loaderPlayers[m_unkD0]->isEmpty()) {
                    while (!m_loaderPlayers[m_unkD0]->isLoad()) {
                        m_handle0 = scMeleeHandle(1, 0x729);
                        goto wait;
                    case 0x729:;
                    }
                }
            }
        }
        if (m_loaderSandbag != NULL) {
            m_loaderSandbag->requestOnce();
            m_handle0 = scMeleeHandle(1, 0x733);
            goto wait;
        case 0x733:
            while (!m_loaderSandbag->isLoad()) {
                m_handle0 = scMeleeHandle(1, 0x737);
                goto wait;
            case 0x737:;
            }
        }
        if (!s_currentBootParam.m_unk10_b3 && m_operatorInfo != NULL) {
            m_operatorInfo->startOperator();
        }
        if (m_operatorNetwork != NULL && m_operatorNetwork->isOnline() == true) {
            // TODO: clean up - the fill color is built in a temporary first and then copied (see scButton::start).
            GXColor fillColor;
            fillColor.b = 0;
            fillColor.g = 0;
            fillColor.r = 0;
            fillColor.a = 0xFF;
            GXColor color = fillColor;
            m_screenHandle = g_efScreen->requestFill(0.0f, 7, 0x80, &color);
            m_operatorNetwork->setPrepareLoadStageComplete();
            m_handle0 = scMeleeHandle(1, 0x74B);
            goto wait;
        case 0x74B:
            do {
                if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                    goto error;
                }
                m_handle0 = scMeleeHandle(1, 0x759);
                goto wait;
            case 0x759:;
            } while (!m_operatorNetwork->isPreparedLoadStageEveryone());
            do {
                if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                    goto error;
                }
                m_handle0 = scMeleeHandle(1, 0x768);
                goto wait;
            case 0x768:;
            } while (!m_operatorNetwork->isSync());
            if (m_stageEvent != NULL) {
                m_stageEvent->unk34_40 = true;
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->m_c4 = 1;
            }
            m_operatorNetwork->startController();
            m_operatorNetwork->setNullPadForNetworkOut(true);
            m_handle0 = scMeleeHandle(1, 0x776);
            goto wait;
        case 0x776:
            m_handle0 = scMeleeHandle(1, 0x777);
            goto wait;
        case 0x777:
            m_handle0 = scMeleeHandle(1, 0x778);
            goto wait;
        case 0x778:
            m_handle0 = scMeleeHandle(1, 0x779);
            goto wait;
        case 0x779:;
        }
        if (m_operatorController != NULL) {
            if (m_operatorController->isPlaying()) {
                g_gfFileIOManager->setSyncMode(true);
            } else {
                m_operatorController->setMeleeProcessCounter(m_unkF4);
                if (nteUpdateEvaluator::getInstance() != NULL
                    && (lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x18 || lbl_1_bss_90.m_meleeInitData.m_gameMode == 0x1C)) {
                    nteUpdateEvaluator::getInstance()->reset();
                }
            }
            m_unkF6 = false;
            m_operatorController->setControllerSource();
        }
        g_GameGlobal->initGameFrame();
        gfSlowManager::reset();
        if (lbl_1_bss_90.m_meleeInitData.m_gameSpeed < 1.0f) {
            m_speedSlowId = gfSlowManager::requestSlow(2);
        } else if (1.0f < lbl_1_bss_90.m_meleeInitData.m_gameSpeed) {
            gfApplication* app = g_gfApplication;
            app->m_frameRate = 90;
            app->unkFC = 60;
        }
        if (!s_currentBootParam.m_unk10_b3 && g_ftItemEnabled != 0) {
            switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
            case 2:
            case 4:
            case 7:
                itManager::getInstance()->preStartSettingSmashBallDropFrame(lbl_1_bss_90.m_meleeInitData.m_globalOffenseRatio * 60, lbl_1_bss_90.m_meleeInitData.m_globalDefenseRatio * 60);
                itManager::getInstance()->start(1);
                break;
            case 5:
                itManager::getInstance()->start(3);
                break;
            case 0x1F:
            case 0x20:
                itManager::getInstance()->start(4);
                break;
            case 3:
            case 6:
            default:
                itManager::getInstance()->start(1);
                break;
            }
            if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 5) {
                while (!itManager::getInstance()->isCompFigureTexPreloadAll()) {
                    m_handle0 = scMeleeHandle(1, 0x7BB);
                    goto wait;
                case 0x7BB:;
                }
            }
        }
        if (s_currentBootParam.m_unk10_b3) {
            if (m_loaderStage != NULL) {
                m_loaderStage->disablePause();
            }
        } else {
            if (m_loaderStage != NULL) {
                m_loaderStage->entryEntity();
            }
            if (m_loaderStageStarFox != NULL) {
                m_loaderStageStarFox->setStage(m_loaderStage->getStage());
            }
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->notifyEventStartStage();
            }
        }
        m_handle0 = scMeleeHandle(1, 0x7CB);
        goto wait;
    case 0x7CB:
        if (unkD8_b1) {
            g_gfPadSystem->m_frameCounter = 0;
            g_gfApplication->unkED |= 4;
        }
        m_operatorAppearanceFighter->startAppearance();
        m_handle0 = scMeleeHandle(1, 0x7D8);
        goto wait;
    case 0x7D8:
        m_handle0 = scMeleeHandle(1, 0x7DF);
        goto wait;
    case 0x7DF:
        m_handle0 = scMeleeHandle(1, 0x7E0);
        goto wait;
    case 0x7E0:
        if (!s_currentBootParam.m_unk10_b3) {
            g_gfApplication->unkD0.endKeepScreen();
            if (m_screenHandle.isValid()) {
                efScreenHandle handle = m_screenHandle;
                g_efScreen->cancelFill(&handle, 0.0f);
            }
        }
        if (unkD8_b2) {
            itManager* manager = itManager::getInstance();
            manager->m_unkFF5 = true;
        }
        while (!m_operatorAppearanceFighter->isEnd()) {
            if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                m_operatorAppearanceFighter->requestPause(true);
                goto error;
            }
            m_handle0 = scMeleeHandle(1, 0x7FF);
            goto wait;
        case 0x7FF:;
        }
        if (s_currentBootParam.m_unk10_b3) {
            g_gfApplication->unkD0.endKeepScreen();
        }
        if (m_operatorNoContest != NULL) {
            fn_27_2544D0(m_operatorNoContest);
        }
        while (m_operatorReadyGo != NULL && !m_operatorReadyGo->unk54_b7) {
            if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                goto error;
            }
            if (g_Stage != NULL) {
                g_Stage->notifyEventInfoReady(m_operatorReadyGo->unk4C);
            }
            m_handle0 = scMeleeHandle(1, 0x81E);
            goto wait;
        case 0x81E:;
        }
        if (m_loaderStage != NULL) {
            m_loaderStage->disablePause();
        }
        if (m_operatorRuleGameMode != NULL) {
            m_operatorRuleGameMode->startOperator();
        }
        if (m_operatorDropItem != NULL) {
            m_operatorDropItem->startOperator();
        }
        if (m_operatorDefeatBoss != NULL) {
            m_operatorDefeatBoss->startOperator();
        }
        if (g_Stage != NULL) {
            g_Stage->notifyEventInfoGo();
        }
        if (m_operatorAppearanceHelper != NULL) {
            m_operatorAppearanceHelper->startOperator();
        }
        if (m_operatorDebugStagePause != NULL) {
            m_operatorDebugStagePause->startOperator();
        }
        if (m_operatorDebugIntrusions[0] != NULL) {
            fn_27_2544DC(m_operatorDebugIntrusions[0]);
        }
        if (m_operatorDebugIntrusions[1] != NULL) {
            fn_27_2544DC(m_operatorDebugIntrusions[1]);
        }
        if (m_operatorDebugFighterReset != NULL) {
            m_operatorDebugFighterReset->startOperator();
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bb = 1;
        }
        if (m_operatorFighterChange != NULL) {
            m_operatorFighterChange->requestStart();
        }
        if (m_operatorNetwork != NULL && m_operatorNetwork->isOnline() == true && m_operatorInfo != NULL) {
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (lbl_1_bss_90.m_playersInitData[i].m_state == 0 && !(m_unkE8 & (1 << i)) && m_loaderPlayers[i] != NULL) {
                    m_loaderPlayers[i]->m_5d_6 = false;
                }
            }
        }
        if (!s_currentBootParam.m_unk10_b3 && lbl_1_bss_90.m_meleeInitData.m_gameMode != 0x20) {
            for (int i = 0; i < MAX_PLAYERS && i < 7; i++) {
                if (m_loaderPlayers[i] != NULL) {
                    m_loaderPlayers[i]->m_mode = stLoaderPlayer::Mode_Appear;
                }
            }
        }
        if (m_operatorNetwork != NULL) {
            m_operatorNetwork->setNullPadForNetworkOut(false);
        }
        unkD8_b6 = true;
        while (unkD8_b5) {
            if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                goto error;
            }
            if (s_noContest.m_unk4) {
                if (m_operatorRuleGameMode != NULL) {
                    m_operatorRuleGameMode->requestExit();
                }
                break;
            }
            if (!unkD8_b7) {
                if (m_operatorNetwork != NULL) {
                    m_operatorNetwork->checkNoContest();
                }
                if (m_operatorNetwork != NULL && m_operatorNetwork->isNoContest() == true) {
                    if (m_operatorRuleGameMode != NULL) {
                        m_operatorRuleGameMode->requestExit();
                    }
                    if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                        ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(6, 0);
                        ipSwitch::getInstance()->m_keyRecorder->record();
                    }
                    break;
                }
            }
            if (m_operatorInfo != NULL && !m_operatorInfo->isEnableOperation()) {
                if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                    ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(6, 0);
                    ipSwitch::getInstance()->m_keyRecorder->record();
                }
                goto error;
            }
            if (m_operatorRuleGameMode != NULL && m_operatorRuleGameMode->isEnd() == true) {
                break;
            }
            if (m_operatorRuleGameMode != NULL && m_operatorRuleGameMode->isExit() == true) {
                break;
            }
            if (!unkD8_b7 && m_operatorRuleGameMode != NULL && m_operatorRuleGameMode->isGameSet() == true) {
                unkD8_b7 = true;
                if (!unkD8_b4) {
                    unkD8_b4 = true;
                    if (m_operatorInfo != NULL) {
                        m_operatorInfo->m_bb = 0;
                    }
                    if (m_operatorInfo != NULL) {
                        m_operatorInfo->m_bc = 0;
                    }
                    if (m_stageEvent != NULL) {
                        m_stageEvent->unk34_20 = false;
                    }
                    if (g_Stage != NULL) {
                        g_Stage->forceStopAppear();
                    }
                    g_ftManager->gameSet();
                }
                if (lbl_1_bss_90.m_meleeInitData.m_0x10 != 0) {
                    if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 5) {
                        for (int i = 0; i < MAX_PLAYERS; i++) {
                            if (m_loaderPlayers[i] != NULL) {
                                m_loaderPlayers[i]->lockEntity();
                            }
                        }
                    }
                    if (m_slowId.m_id == 0xFF) {
                        m_slowId = gfSlowManager::requestSlow(4);
                    }
                    if (unkD8_b1) {
                        g_gfPadSystem->m_frameCounter = 0;
                        g_gfApplication->unkED &= ~4;
                    }
                    if (m_operatorEndProduction != NULL) {
                        bool isEnd;
                        const gmResultInfo* result = g_GameGlobal->m_resultInfo;
                        switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
                        case 3:
                            isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                            break;
                        case 2:
                            isEnd = result->m_playersResultInfo[0].m_startStockCount != 0 && result->m_decisionKind != gmResultInfo::Decision_Timeup;
                            break;
                        case 4:
                            isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                            break;
                        default:
                            isEnd = false;
                            break;
                        }
                        if (isEnd) {
                            if (m_operatorEndProduction != NULL) {
                                m_operatorEndProduction->startOperator();
                            }
                            for (int i = 0; i < MAX_PLAYERS; i++) {
                                if (m_loaderPlayers[i] != NULL) {
                                    fn_27_23E34C(m_loaderPlayers[i]);
                                }
                            }
                            if (g_IfMngr != NULL) {
                                static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->removeCenterTime();
                            }
                        }
                    }
                }
            }
            m_handle0 = scMeleeHandle(1, 0x90D);
            goto wait;
        case 0x90D:;
        }
        stopGameFirst(true);
        if (unkD8_b7 == 1 && m_operatorEndProduction != NULL) {
            {
                bool isEnd;
                const gmResultInfo* result = g_GameGlobal->m_resultInfo;
                switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
                case 3:
                    isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                    break;
                case 2:
                    isEnd = result->m_playersResultInfo[0].m_startStockCount != 0 && result->m_decisionKind != gmResultInfo::Decision_Timeup;
                    break;
                case 4:
                    isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                    break;
                default:
                    isEnd = false;
                    break;
                }
                if (isEnd) {
                    while (!m_operatorEndProduction->unkA4) {
                        m_handle0 = scMeleeHandle(1, 0x92B);
                        goto wait;
                    case 0x92B:;
                    }
                }
            }
            if (lbl_1_bss_90.m_meleeInitData.m_gameMode == 3) {
                bool isEnd;
                const gmResultInfo* result = g_GameGlobal->m_resultInfo;
                switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
                case 3:
                    isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                    break;
                case 2:
                    isEnd = result->m_playersResultInfo[0].m_startStockCount != 0 && result->m_decisionKind != gmResultInfo::Decision_Timeup;
                    break;
                case 4:
                    isEnd = result->m_decisionKind == gmResultInfo::Decision_Complete;
                    break;
                default:
                    isEnd = false;
                    break;
                }
                if (!isEnd) {
                    for (int i = 0; i < MAX_PLAYERS; i++) {
                        if (m_loaderPlayers[i] != NULL) {
                            fn_27_23E34C(m_loaderPlayers[i]);
                        }
                    }
                    if (g_IfMngr != NULL) {
                        static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->removeCenterTime();
                    }
                }
                if (g_IfMngr != NULL) {
                    static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->removeAllCenterObj();
                    g_IfMngr->eraseCorps();
                }
                m_handle0 = scMeleeHandle(1, 0x938);
                goto wait;
            case 0x938:;
            }
        }
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        g_gfApplication->unkD0.startKeepScreen();
        m_handle2 = scMeleeHandle();
        while (m_handle2.m_id != 2) {
            stopGame(false);
            m_handle0 = scMeleeHandle(1, 0x945);
            goto wait;
        case 0x945:;
        }
        if (m_operatorNoContest != NULL && fn_27_2544C8(m_operatorNoContest) == true) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            goto end;
        }
        if (s_noContest.m_unk4) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            goto end;
        }
        if (m_operatorNetwork != NULL && m_operatorNetwork->isNoContest() == true) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
            goto end;
        }
        if (m_operatorRuleGameMode != NULL && !m_operatorRuleGameMode->isSuddenDeath()) {
            if (m_operatorRuleGameMode != NULL && m_operatorRuleGameMode->m_unkBD) {
                m_endNum = 2;
            } else if (m_operatorRuleGameMode != NULL && m_operatorRuleGameMode->m_unkBE) {
                m_endNum = 3;
            } else {
                m_endNum = 1;
            }
            goto end;
        }
        if (!unkD8_b5) {
            m_endNum = 3;
            goto end;
        }
        if (lbl_1_bss_90.m_meleeInitData.m_0x5a_5 && lbl_1_bss_90.m_meleeInitData.m_isStamina) {
            fn_27_24BFA4(g_GameGlobal->m_resultInfo);
            m_endNum = 1;
            goto end;
        }
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        srand(m_randSeed);
        srandi(m_randSeed);
        OSReport("\x1b[35msuddendeath random seed: 0x%08x\x1b[0m\n", m_randSeed);
        if (m_operatorNetwork != NULL) {
            m_operatorNetwork->setNullPadForNetworkOut(true);
        }
        fn_8009C61C(CameraController::getInstance());
        {
            CameraController::getInstance()->changeInput(lbl_1_bss_90.m_meleeInitData.m_0x5_3 == 1 ? CameraController::MeleeFixed : CameraController::AI);
        }
        fn_8009C968(CameraController::getInstance(), unkD8_b3);
        for (m_unkD0 = 0; m_unkD0 < m_unkD1; m_unkD0++) {
            if (m_loaderPlayers[m_unkD0] != NULL) {
                m_loaderPlayers[m_unkD0]->m_mode = 5;
                if (m_loaderPlayers[m_unkD0]->checkPokemonTrainer()) {
                    fn_27_23BB10(m_loaderPlayers[m_unkD0]);
                } else {
                    m_loaderPlayers[m_unkD0]->advanceLoadedState();
                }
                m_handle0 = scMeleeHandle(1, 0x9B0);
                goto wait;
            case 0x9B0:
                if (!m_loaderPlayers[m_unkD0]->isEmpty()) {
                    while (!m_loaderPlayers[m_unkD0]->isLoad()) {
                        m_handle0 = scMeleeHandle(1, 0x9B6);
                        goto wait;
                    case 0x9B6:;
                    }
                }
            }
        }
        setupSuddenDeath();
        if (m_operatorBgm != NULL) {
            m_operatorBgm->requestPrepareSuddenDeath();
            while (!m_operatorBgm->isReady()) {
                m_handle0 = scMeleeHandle(1, 0x9C9);
                goto wait;
            case 0x9C9:;
            }
        }
        if (m_operatorNetwork != NULL && m_operatorNetwork->isOnline() == true) {
            static gfFileIOHandle s_syncFile;
            s_syncFile.readRequest("/net/sync.dat", Heaps::StageInstance, 0, 0);
            do {
                m_handle0 = scMeleeHandle(1, 0x9D7);
                goto wait;
            case 0x9D7:;
            } while (!s_syncFile.isReady());
            gfHeapManager::free(s_syncFile.getBuffer());
            s_syncFile.release();
        }
        g_GameGlobal->initGameFrame();
        gfSlowManager::reset();
        if (lbl_1_bss_90.m_meleeInitData.m_gameSpeed < 1.0f) {
            m_speedSlowId = gfSlowManager::requestSlow(2);
        } else if (1.0f < lbl_1_bss_90.m_meleeInitData.m_gameSpeed) {
            gfApplication* app = g_gfApplication;
            app->m_frameRate = 90;
            app->unkFC = 60;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->setCondition(&lbl_1_bss_90);
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->m_operatorRule = m_operatorRuleMelee;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->unk34_80 = true;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->unk34_20 = true;
        }
        if (m_operatorFighterChange != NULL) {
            m_operatorFighterChange->setCondition(&lbl_1_bss_90);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->setCondition(&lbl_1_bss_90);
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->setCondition(&lbl_1_bss_90);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->m_unk76 = true;
        }
        itManager::getInstance()->startSuddenDeath();
        if (m_loaderInfo != NULL) {
            m_loaderInfo->setGlobalModeMelee(&lbl_1_bss_90);
        }
        if (m_loaderInfo != NULL) {
            m_loaderInfo->entryEntity();
        }
        if (m_loaderStage != NULL) {
            m_loaderStage->entryEntitySuddenDeath();
        }
        if (m_loaderStageStarFox != NULL) {
            m_loaderStageStarFox->setStage(m_loaderStage->getStage());
        }
        m_handle0 = scMeleeHandle(1, 0x9F5);
        goto wait;
    case 0x9F5:
        g_gfApplication->unkD0.endKeepScreen();
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->requestPause(false);
        }
        if (m_operatorDropItem != NULL) {
            m_operatorDropItem->requestPause(false);
        }
        if (m_operatorDropItem != NULL) {
            m_operatorDropItem->m_isSuddenDeath = true;
        }
        if (m_operatorFighterChange != NULL) {
            m_operatorFighterChange->requestPause(false);
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->requestPause(false);
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->clearPlayerCursor();
        }
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (m_loaderPlayers[i] != NULL) {
                m_loaderPlayers[i]->setGlobalModeMelee(&lbl_1_bss_90);
                m_loaderPlayers[i]->entryEntitySuddenDeath();
                m_loaderPlayers[i]->lockEntity();
            }
        }
        if (unkD8_b1) {
            g_gfPadSystem->m_frameCounter = 0;
            g_gfApplication->unkED |= 4;
        }
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        if (m_operatorReadyGoSuddenDeath != NULL) {
            m_operatorReadyGoSuddenDeath->startOperator();
        }
        if (m_operatorReadyGoSuddenDeath != NULL) {
            m_operatorReadyGoSuddenDeath->requestPause(false);
        }
        if (m_loaderStageStarFox != NULL) {
            m_loaderStageStarFox->requestOnce();
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->notifyEventStartStage();
        }
        if (m_operatorController->isPlaying()) {
            ipSwitch::getInstance()->resumePlay();
            g_gfFileIOManager->setSyncMode(true);
        } else {
            ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(4, 0);
        }
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        while (m_operatorReadyGoSuddenDeath != NULL && !m_operatorReadyGoSuddenDeath->unk54_b7) {
            if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                goto error;
            }
            if (g_Stage != NULL) {
                g_Stage->notifyEventInfoReady(m_operatorReadyGoSuddenDeath->unk4C);
            }
            m_handle0 = scMeleeHandle(1, 0xA42);
            goto wait;
        case 0xA42:;
        }
        if (m_loaderStage != NULL) {
            m_loaderStage->disablePause();
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bb = 1;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bc = 1;
        }
        if (m_operatorNetwork != NULL) {
            m_operatorNetwork->setNullPadForNetworkOut(false);
        }
        if (m_operatorRuleMelee != NULL) {
            m_operatorRuleMelee->startOperator();
        }
        if (g_Stage != NULL) {
            g_Stage->notifyEventInfoGo();
        }
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        unkD8_b6 = true;
        while (unkD8_b5) {
            if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
                goto error;
            }
            if (s_noContest.m_unk4) {
                m_operatorRuleMelee->requestExit();
                if (m_operatorBgm != NULL) {
                    m_operatorBgm->requestStop();
                }
                break;
            }
            if (!unkD8_b7) {
                if (m_operatorNetwork != NULL) {
                    m_operatorNetwork->checkNoContest();
                }
                if (m_operatorNetwork != NULL && m_operatorNetwork->isNoContest() == true) {
                    m_operatorRuleMelee->requestExit();
                    if (m_operatorBgm != NULL) {
                        m_operatorBgm->requestStop();
                    }
                    if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                        ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(6, 0);
                        ipSwitch::getInstance()->m_keyRecorder->record();
                    }
                    break;
                }
            }
            if (m_operatorInfo != NULL && !m_operatorInfo->isEnableOperation()) {
                if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                    ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(6, 0);
                    ipSwitch::getInstance()->m_keyRecorder->record();
                }
                g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
                goto error;
            }
            if (m_operatorRuleMelee != NULL && m_operatorRuleMelee->isEnd() == true) {
                break;
            }
            if (m_operatorRuleMelee != NULL && m_operatorRuleMelee->isExit() == true) {
                break;
            }
            if (!unkD8_b7 && m_operatorRuleMelee != NULL && m_operatorRuleMelee->isGameSet() == true) {
                unkD8_b7 = true;
                if (!unkD8_b4) {
                    unkD8_b4 = true;
                    if (m_operatorInfo != NULL) {
                        m_operatorInfo->m_bb = 0;
                    }
                    if (m_operatorInfo != NULL) {
                        m_operatorInfo->m_bc = 0;
                    }
                    if (m_stageEvent != NULL) {
                        m_stageEvent->unk34_20 = false;
                    }
                    if (g_Stage != NULL) {
                        g_Stage->forceStopAppear();
                    }
                    g_ftManager->gameSet();
                }
                if (lbl_1_bss_90.m_meleeInitData.m_0x10 != 0 && m_slowId.m_id == 0xFF) {
                    m_slowId = gfSlowManager::requestSlow(4);
                }
            }
            m_handle0 = scMeleeHandle(1, 0xABF);
            goto wait;
        case 0xABF:;
        }
        stopGameFirst(true);
        g_gfApplication->unkD0.startKeepScreen();
        m_handle2 = scMeleeHandle();
        while (m_handle2.m_id != 2) {
            stopGame(false);
            m_handle0 = scMeleeHandle(1, 0xAD2);
            goto wait;
        case 0xAD2:;
        }
        if (m_operatorNoContest != NULL && fn_27_2544C8(m_operatorNoContest) == true) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            goto end;
        }
        if (s_noContest.m_unk4) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            goto end;
        }
        if (m_operatorNetwork != NULL && m_operatorNetwork->isNoContest() == true) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
            goto end;
        }
        if (s_noContest.m_unk4) {
            if (m_operatorBgm != NULL) {
                m_operatorBgm->requestStop();
            }
            m_endNum = 1;
            g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
            goto end;
        }
        if (!unkD8_b5) {
            m_endNum = 3;
            goto end;
        }
        m_endNum = 1;
        stOperatorRuleMelee::margeResultInfo(g_GameGlobal->m_resultInfo, &s_suddenDeathResult);
        fn_27_24DD38(g_GameGlobal->m_resultInfo);
        if (m_operatorRuleGameMode != NULL) {
            m_operatorRuleGameMode->networkWriteRanking();
        }
        goto end;
    error:
        if (m_operatorInfo != NULL && m_operatorInfo->isError() == true) {
            g_gfApplication->setPause(1, 4);
            ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
            g_gfPadSystem->m_gfRumble->lbStopRumbleAll();
            g_gfPadSystem->m_gfRumble->HSD_PadRumblePauseAll();
            g_sndSystem->pause(true);
        }
        stopGameFirst(true);
        if (g_gfApplication->unkD0.isActive()) {
            g_gfApplication->unkD0.endKeepScreen();
        }
        if (m_operatorInfo != NULL) {
            do {
                m_handle0 = scMeleeHandle(1, 0xB2B);
                goto wait;
            case 0xB2B:;
            } while (m_operatorInfo != NULL && m_operatorInfo->isEnableOperation() == true);
            m_endNum = m_operatorInfo->getEndType();
        }
        if (m_endNum == 3 || m_endNum == 5) {
            if (m_operatorNetwork != NULL) {
                m_operatorNetwork->abortControllerAsync(1);
            }
            do {
                m_handle0 = scMeleeHandle(1, 0xB47);
                goto wait;
            case 0xB47:;
            } while (m_operatorNetwork != NULL && !m_operatorNetwork->isAbortControllerComplete());
            if (g_muWifiInterfaceTask != NULL) {
                fn_800CCEC4(g_muWifiInterfaceTask, 0);
            }
        }
        g_GameGlobal->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
        g_gfApplication->unkD0.startKeepScreen();
        m_handle2 = scMeleeHandle();
        while (m_handle2.m_id != 2) {
            stopGame(false);
            m_handle0 = scMeleeHandle(1, 0xB65);
            goto wait;
        case 0xB65:;
        }
    end:
        m_handle0 = scMeleeHandle(1, 0xB6C);
        goto wait;
    case 0xB6C:
        m_handle0 = scMeleeHandle(1, 0xB6D);
        goto wait;
    case 0xB6D:
        m_handle1 = scMeleeHandle();
        while (m_handle1.m_id != 2) {
            quitRemove(false);
            m_handle0 = scMeleeHandle(1, 0xB7C);
            goto wait;
        case 0xB7C:;
        }
        {
            int endNum = getEndNum();
            gfSceneManager* sceneManager = gfSceneManager::getInstance();
            sceneManager->unk1 = endNum;
            sceneManager->processStep = 2;
            switch (lbl_1_bss_90.m_meleeInitData.m_gameMode) {
            case 0xE:
            case 0x10:
            case 0x12:
            case 0x18:
            case 0x1C:
                if (g_muWifiInterfaceTask != NULL && endNum == 1) {
                    fn_800D9558(g_muWifiInterfaceTask);
                }
                break;
            }
            if (g_muWifiInterfaceTask != NULL && endNum >= 4) {
                g_muWifiInterfaceTask->clearAppError();
            }
        }
        m_handle0 = scMeleeHandle(2, 0xB9C);
        break;
    }
wait:
    return 0;
}

s32 scMelee::exit() {
    stopGameFirst(false);
    stopGame(true);
    quitRemove(true);
    return 0;
}

void scMelee::stopGameFirst(bool pause) {
    if (!unkD8_b4) {
        unkD8_b4 = true;
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bb = 0;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bc = 0;
        }
        if (m_stageEvent != NULL) {
            m_stageEvent->unk34_20 = false;
        }
        if (g_Stage != NULL) {
            g_Stage->forceStopAppear();
        }
        g_ftManager->gameSet();
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->requestPause(true);
    }
    if (m_operatorRuleMelee != NULL) {
        m_operatorRuleMelee->requestPause(true);
    }
    if (m_slowId.m_id != 0xFF) {
        const u8& request = m_slowId.m_id;
        u8 id = request;
        gfSlowManager::removeRequest(id);
        m_slowId.m_id = 0xFF;
    }
    if (pause) {
        g_gfApplication->setPause(1, 1);
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        m_randSeed = randseed();
        if (m_operatorController->isPlaying()) {
            ipSwitch::getInstance()->suspendPlay();
            g_gfFileIOManager->setSyncMode(false);
        } else {
            ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(4, 1);
        }
    }
}

extern "C" void fn_800790FC(sndBgmRateSystem* rateSystem, int unk);
// The cut-in manager of sora_melee (names from the map).
class soCutInManager {
public:
    bool isPlay();
    void requestEnd();
};
extern soCutInManager* lbl_27_bss_2CC8;
extern "C" void fn_80052704(u16 id, int num);
extern "C" void fn_80052AC0(u16 id, int num);
extern "C" void fn_80051440(u16 num);
u32 gmLotCD();

// Stops the game step by step: the state of the third handle is 2 once everything is removed, and its value is the
// step to go on with. With the flag set it does not return before that.
void scMelee::stopGame(bool unk) {
    if (m_handle2.m_id == 2) {
        return;
    }
    do {
        switch (m_handle2.m_val) {
        case 0:
            m_handle2 = scMeleeHandle(1, 0xBF3);
        case 0xBF3:
            if (unkD8_b1) {
                g_gfPadSystem->m_frameCounter = 0;
                g_gfApplication->unkED &= ~4;
                m_handle2 = scMeleeHandle(1, 0xBF9);
                break;
            }
        case 0xBF9:
            while (m_loaderStageStarFox != NULL && !m_loaderStageStarFox->isLoad()) {
                m_handle2 = scMeleeHandle(1, 0xC00);
                goto wait;
        case 0xC00:;
            }
            if (g_ftManager != NULL) {
                g_ftManager->stopGame();
            }
            if (lbl_27_bss_2CC8->isPlay()) {
                lbl_27_bss_2CC8->requestEnd();
            }
            g_gfApplication->clearPause();
            ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
            if (m_slowId.m_id != 0xFF) {
                const u8& request = m_slowId.m_id;
                u8 id = request;
                gfSlowManager::removeRequest(id);
                m_slowId.m_id = 0xFF;
            }
            g_gfPadSystem->m_gfRumble->HSD_PadRumbleActiveAll();
            g_gfPadSystem->m_gfRumble->HSD_PadRumbleRemoveAll();
            if (g_ftItemEnabled != 0) {
                itManager::getInstance()->removeItemAll();
                itManager::getInstance()->m_unkBC = 1;
                itManager::getInstance()->removeItemArchive(4);
                while (!itManager::getInstance()->isRemovedItemArchive(4)) {
                    m_handle2 = scMeleeHandle(1, 0xC43);
                    goto wait;
        case 0xC43:;
                }
            }
            if (m_stageEvent != NULL) {
                m_stageEvent->unk34_80 = false;
            }
            g_ecMgr->killEffectGroup(0, 0, true, true, 0);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_loaderPlayers[i] != NULL) {
                    m_loaderPlayers[i]->removeEntity();
                }
            }
            if (m_loaderStage != NULL) {
                m_loaderStage->removeEntity();
            }
            if (m_loaderSandbag != NULL) {
                m_loaderSandbag->removeEntity();
            }
            if (m_loaderInfo != NULL) {
                m_loaderInfo->removeEntity();
            }
            if (m_loaderStageAdvCommon != NULL) {
                m_loaderStageAdvCommon->removeEntity();
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_operatorFighterRebirths[i] != NULL) {
                    m_operatorFighterRebirths[i]->resetRebirth();
                }
            }
            if (m_operatorDropItem != NULL) {
                m_operatorDropItem->requestPause(true);
            }
            if (m_operatorFighterChange != NULL) {
                m_operatorFighterChange->requestPause(true);
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->requestPause(true);
            }
            if (m_loaderStageStarFox != NULL) {
                m_loaderStageStarFox->setStage(NULL);
            }
            if (m_operatorReadyGo != NULL) {
                m_operatorReadyGo->requestPause(true);
            }
            if (m_operatorReadyGoSuddenDeath != NULL) {
                m_operatorReadyGoSuddenDeath->requestPause(true);
            }
            gmMeleeInitData* initData = &g_GameGlobal->m_modeMelee->m_meleeInitData;
            if (!s_currentBootParam.m_unk10_b3 && !unkD8_b3 && initData->m_gameMode != 0x21 && !initData->m_0x5a_4) {
                u16 j;
                int i;
                scMeleeItemSets* sets = (scMeleeItemSets*)g_GameGlobal->m_stageData;
                // Steps one set further on each pass, so the current one is always its first.
                scMeleeItemSets* set = sets;
                for (i = 0; i < 4; i++, set = (scMeleeItemSets*)((u8*)set + sizeof(gmStageData::ItemCollection))) {
                    for (j = 0; j < set->m_sets[0].m_num; j++) {
                        switch (set->m_sets[0].m_kinds[j]) {
                        case 0x17:
                            fn_80052704(set->m_sets[0].m_variations[j], 1);
                            break;
                        case 0x33:
                            fn_80052AC0(set->m_sets[0].m_variations[j], 1);
                            break;
                        case 0xB:
                            gmSetBGMIDUseEnable(gmLotCD());
                            break;
                        case 0xF:
                            fn_80051440(set->m_sets[0].m_variations[j]);
                            break;
                        }
                    }
                }
                sets->m_sets[0].m_num = 0;
                sets->m_sets[1].m_num = 0;
                sets->m_sets[2].m_num = 0;
                sets->m_sets[3].m_num = 0;
            }
            m_handle2 = scMeleeHandle(2, 0xC67);
            break;
        }
    wait:
        if (unk) {
            gfTaskScheduler::getInstance()->updateStatus();
        }
    } while (unk && m_handle2.m_id != 2);
}

// Removes everything the game made step by step, the same way with the second handle.
void scMelee::quitRemove(bool unk) {
    gfApplication* app;
    if (m_handle1.m_id == 2) {
        return;
    }
    do {
        switch (m_handle1.m_val) {
        case 0:
            m_handle1 = scMeleeHandle(1, 0xC7C);
        case 0xC7C:
            if (m_loaderStageStarFox != NULL) {
                m_loaderStageStarFox->m_isLocked = 1;
            }
            if (m_operatorController != NULL) {
                m_operatorController->stopController();
            }
            if (m_operatorNetwork != NULL) {
                m_operatorNetwork->stopControllerAsync(1);
            }
        case 0xC8C:
            if (m_operatorNetwork != NULL && !m_operatorNetwork->isStopControllerComplete()) {
                m_handle1 = scMeleeHandle(1, 0xC8C);
                goto wait;
            }
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->adjustResultInfo();
            }
            gfSlowManager::reset();
            app = g_gfApplication;
            app->m_frameRate = 60;
            app->unkFC = 60;
            g_efScreen->reset();
            g_sndSystem->resumeClear();
            g_sndSystem->m_hbmState = 0;
            fn_8009C61C(CameraController::getInstance());
            g_soWorld->m_8 = 1.0f;
            g_gfPadSystem->maskMotor(m_padFlags);
            if (m_loaderInfo != NULL) {
                m_loaderInfo->setGlobalModeMelee(g_GameGlobal->m_modeMelee);
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_loaderPlayers[i] != NULL) {
                    m_loaderPlayers[i]->setGlobalModeMelee(g_GameGlobal->m_modeMelee);
                }
                if (m_operatorFighterRebirths[i] != NULL) {
                    m_operatorFighterRebirths[i]->requestExit();
                }
            }
            if (unk) {
                if (lbl_805A01D8 != NULL) {
                    fn_800790FC(lbl_805A01D8, 0);
                }
                if (m_operatorBgm != NULL) {
                    m_operatorBgm->requestStop();
                }
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->stopOperatorRequest();
            }
            if (m_operatorUploader != NULL) {
                m_operatorUploader->requestExit();
            }
            if (m_loaderStageSe != NULL) {
                m_loaderStageSe->removeEntity();
            }
            if (m_loaderPokemonSe != NULL) {
                m_loaderPokemonSe->removeEntity();
            }
            if (g_ftItemEnabled != 0) {
                itManager::getInstance()->finish();
                itManager::getInstance()->m_unkFF5 = false;
                while (itManager::getInstance()->m_unk4C != 2) {
                    m_handle1 = scMeleeHandle(1, 0xCD5);
                    goto wait;
        case 0xCD5:;
                }
            }
            if (g_ftManager != NULL) {
                g_ftManager->removeTechniqResourceAll();
                while (!g_ftManager->isResourceRemoveSync()) {
                    m_handle1 = scMeleeHandle(1, 0xCDB);
                    goto wait;
        case 0xCDB:;
                }
                g_ftManager->quitGame();
            }
        case 0xCE1:
        case 0xCE2:
            if (m_operatorInfo != NULL && m_operatorInfo->isEnableOperation() == true) {
                m_handle1 = scMeleeHandle(1, 0xCE1);
                goto wait;
            }
            if (m_operatorUploader != NULL && !m_operatorUploader->m_isDone) {
                m_handle1 = scMeleeHandle(1, 0xCE2);
                goto wait;
            }
            m_handle1 = scMeleeHandle(1, 0xCE5);
            goto wait;
        case 0xCE5:
            if (g_stLoaderManager == NULL) {
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (m_loaderPlayers[i] != NULL) {
                        m_loaderPlayers[i]->setLockRequested();
                    }
                }
                if (m_loaderStage != NULL) {
                    m_loaderStage->setLockRequested();
                }
                if (m_loaderSandbag != NULL) {
                    m_loaderSandbag->setLockRequested();
                }
                if (m_loaderInfo != NULL) {
                    m_loaderInfo->setLockRequested();
                }
                if (m_loaderStageSe != NULL) {
                    m_loaderStageSe->setLockRequested();
                }
                if (m_loaderPokemonSe != NULL) {
                    m_loaderPokemonSe->setLockRequested();
                }
                if (m_loaderStageStarFox != NULL) {
                    m_loaderStageStarFox->setLockRequested();
                }
                if (m_loaderStageAdvCommon != NULL) {
                    m_loaderStageAdvCommon->setLockRequested();
                }
        case 0xCF7:
        case 0xCF8:
        case 0xCF9:
        case 0xCFA:
        case 0xCFB:
        case 0xCFC:
        case 0xCFD:
        case 0xCFE:
        case 0xCFF:
        case 0xD00:
        case 0xD01:
        case 0xD02:
        case 0xD03:
        case 0xD04:
        case 0xD05:
                if (m_loaderPlayers[0] != NULL && !m_loaderPlayers[0]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCF7);
                    goto wait;
                }
                if (m_loaderPlayers[1] != NULL && !m_loaderPlayers[1]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCF8);
                    goto wait;
                }
                if (m_loaderPlayers[2] != NULL && !m_loaderPlayers[2]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCF9);
                    goto wait;
                }
                if (m_loaderPlayers[3] != NULL && !m_loaderPlayers[3]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFA);
                    goto wait;
                }
                if (m_loaderPlayers[4] != NULL && !m_loaderPlayers[4]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFB);
                    goto wait;
                }
                if (m_loaderPlayers[5] != NULL && !m_loaderPlayers[5]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFC);
                    goto wait;
                }
                if (m_loaderPlayers[6] != NULL && !m_loaderPlayers[6]->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFD);
                    goto wait;
                }
                if (m_loaderStage != NULL && !m_loaderStage->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFE);
                    goto wait;
                }
                if (m_loaderStage != NULL && !m_loaderStage->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xCFF);
                    goto wait;
                }
                if (m_loaderInfo != NULL && !m_loaderInfo->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD00);
                    goto wait;
                }
                if (m_loaderStageSe != NULL && !m_loaderStageSe->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD01);
                    goto wait;
                }
                if (m_loaderPokemonSe != NULL && !m_loaderPokemonSe->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD02);
                    goto wait;
                }
                if (m_loaderStageStarFox != NULL && !m_loaderStageStarFox->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD03);
                    goto wait;
                }
                if (m_loaderSandbag != NULL && !m_loaderSandbag->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD04);
                    goto wait;
                }
                if (m_loaderStageAdvCommon != NULL && !m_loaderStageAdvCommon->isFinish()) {
                    m_handle1 = scMeleeHandle(1, 0xD05);
                    goto wait;
                }
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (m_loaderPlayers[i] != NULL) {
                        m_loaderPlayers[i]->exit();
                        m_loaderPlayers[i] = NULL;
                    }
                }
                if (m_loaderStage != NULL) {
                    m_loaderStage->exit();
                    m_loaderStage = NULL;
                }
                if (m_loaderInfo != NULL) {
                    m_loaderInfo->exit();
                    m_loaderInfo = NULL;
                }
                if (m_loaderStageSe != NULL) {
                    m_loaderStageSe->exit();
                    m_loaderStageSe = NULL;
                }
                if (m_loaderPokemonSe != NULL) {
                    m_loaderPokemonSe->exit();
                    m_loaderPokemonSe = NULL;
                }
                if (m_loaderStageStarFox != NULL) {
                    m_loaderStageStarFox->exit();
                    m_loaderStageStarFox = NULL;
                }
                if (m_loaderSandbag != NULL) {
                    m_loaderSandbag->exit();
                    m_loaderSandbag = NULL;
                }
                if (m_loaderStageAdvCommon != NULL) {
                    m_loaderStageAdvCommon->exit();
                    m_loaderStageAdvCommon = NULL;
                }
            }
            if (m_stageEvent != NULL) {
                m_stageEvent->destroy();
            }
            if (g_HeapInfos[0xD].m_name != NULL) {
                phInterface::s_instance->removeHavokSystem();
                phInterface::s_instance->deleteInstance();
            }
            m_handle1 = scMeleeHandle(1, 0xD33);
            goto wait;
        case 0xD33:
            m_handle1 = scMeleeHandle(1, 0xD34);
            goto wait;
        case 0xD34:
            if (m_operatorBgm != NULL) {
                m_operatorBgm->exit();
                m_operatorBgm = NULL;
            }
            if (m_operatorAppearanceFighter != NULL) {
                m_operatorAppearanceFighter->exit();
                m_operatorAppearanceFighter = NULL;
            }
            if (m_operatorReadyGo != NULL) {
                m_operatorReadyGo->exit();
                m_operatorReadyGo = NULL;
            }
            if (m_operatorDropItem != NULL) {
                m_operatorDropItem->exit();
                m_operatorDropItem = NULL;
            }
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->exit();
                m_operatorRuleGameMode = NULL;
            }
            if (m_operatorRuleMelee != NULL) {
                m_operatorRuleMelee->exit();
                m_operatorRuleMelee = NULL;
            }
            if (m_operatorReadyGoSuddenDeath != NULL) {
                m_operatorReadyGoSuddenDeath->exit();
                m_operatorReadyGoSuddenDeath = NULL;
            }
            if (m_operatorFighterChange != NULL) {
                m_operatorFighterChange->exit();
                m_operatorFighterChange = NULL;
            }
            if (m_operatorDefeatBoss != NULL) {
                m_operatorDefeatBoss->exit();
                m_operatorDefeatBoss = NULL;
            }
            if (m_operatorAppearanceHelper != NULL) {
                m_operatorAppearanceHelper->exit();
                m_operatorAppearanceHelper = NULL;
            }
            if (m_operatorUploader != NULL) {
                m_operatorUploader->exit();
                m_operatorUploader = NULL;
            }
            if (m_operatorEndProduction != NULL) {
                m_operatorEndProduction->exit();
                m_operatorEndProduction = NULL;
            }
            if (m_eventRule != NULL) {
                delete m_eventRule;
                m_eventRule = NULL;
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_operatorFighterRebirths[i] != NULL) {
                    m_operatorFighterRebirths[i]->exit();
                    m_operatorFighterRebirths[i] = NULL;
                }
            }
            if (m_operatorDebugIntrusions[0] != NULL) {
                static_cast<gfTask*>(m_operatorDebugIntrusions[0])->exit();
                m_operatorDebugIntrusions[0] = NULL;
            }
            if (m_operatorDebugIntrusions[1] != NULL) {
                static_cast<gfTask*>(m_operatorDebugIntrusions[1])->exit();
                m_operatorDebugIntrusions[1] = NULL;
            }
            if (m_operatorDebugFighterReset != NULL) {
                m_operatorDebugFighterReset->exit();
                m_operatorDebugFighterReset = NULL;
            }
            if (m_operatorDebugStagePause != NULL) {
                m_operatorDebugStagePause->exit();
                m_operatorDebugStagePause = NULL;
            }
            if (m_operatorNoContest != NULL) {
                static_cast<gfTask*>(m_operatorNoContest)->exit();
                m_operatorNoContest = NULL;
            }
            if (m_operatorNetwork != NULL) {
                m_operatorNetwork->exit();
                m_operatorNetwork = NULL;
            }
            if (m_operatorController != NULL) {
                m_operatorController->exit();
                m_operatorController = NULL;
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->exit();
                m_operatorInfo = NULL;
            }
            m_handle1 = scMeleeHandle(1, 0xD56);
            goto wait;
        case 0xD56:
            m_handle1 = scMeleeHandle(1, 0xD57);
            goto wait;
        case 0xD57:
            m_handle1 = scMeleeHandle(1, 0xD58);
            goto wait;
        case 0xD58:
            m_handle1 = scMeleeHandle(1, 0xD59);
            goto wait;
        case 0xD59:
            s_currentBootParam = s_bootParams[0];
            if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                ipSwitch::getInstance()->m_keyRecorder->removeCallBack(&s_noContest);
            }
            if (fn_8009D2DC() != NULL) {
                float scale = 1.0f;
                fn_8009D2DC()->unkC = scale;
                cmQuake* quake = fn_8009D2DC();
                quake->unk8 = quake->unkC * scale;
            }
            ((scMeleeFileIOFlags*)g_gfFileIOManager)->m_unk98_b4 = 1;
            m_handle1 = scMeleeHandle(2, 0xD70);
            break;
        }
    wait:
        if (unk) {
            gfTaskScheduler::getInstance()->updateStatus();
        }
    } while (unk && m_handle1.m_id != 2);
}

void scMelee::fixSubcolor() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmPlayerInitData* player = mode->m_playersInitData;
    gmPlayerInitData* other;
    for (int i = 0; i < MAX_PLAYERS - 3; i++) {
        player->m_0xA = 0;
        if (player->m_state != 3) {
            int kind = stOperatorRule::exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(player->m_characterKind));
            if (kind != 0x23) {
                other = mode->m_playersInitData;
                for (int j = 0; j < i; j++) {
                    if (other->m_state != 3) {
                        if (kind == (int)stOperatorRule::exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(other->m_characterKind))) {
                            if ((u8)player->m_colorNo == (u8)other->m_colorNo) {
                                player->m_0xA++;
                            }
                        }
                    }
                    other++;
                }
            }
        }
        player++;
    }
}

void scMelee::setCurrentBootParam(void* param) {
    scMeleeBootParam* entry = getBootParam(static_cast<scMeleeBootInfo*>(param)->m_index);
    if (entry != NULL) {
        s_currentBootParam = *entry;
    } else {
        s_currentBootParam = s_bootParams[0];
    }
}

// HYPOTHESIS: the rate of the event 0x12 by its difficulty.
static float s_eventRates[3] = { 2.0f, 1.5f, 1.5f };

// Sets the rule and the tuning of the event that is played.
void scMelee::startEvent() {
    OSReport("[scMelee] startEvent EventID:0x%02X PlayeMode:%s\n", lbl_1_bss_90.m_meleeInitData.m_event, lbl_1_bss_90.m_meleeInitData.m_event & 0x80 ? "2P" : "1P");
    stOperatorRuleMelee* rule = static_cast<stOperatorRuleMelee*>(m_operatorRuleGameMode);
    int level = lbl_1_bss_90.m_meleeInitData.m_level;
    level = level < 0 ? 0 : level;
    level = level > 2 ? 2 : level;
    lbl_27_bss_5B58.unk0_02 = (u8)lbl_1_bss_90.m_meleeInitData.m_0x7_1;
    rule->unk22C = 1;
    switch (lbl_1_bss_90.m_meleeInitData.m_event) {
    case 0:
        rule->unk228 = 5;
        break;
    case 0x01:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unk228 = 5;
        break;
    case 0x03:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unkD8 = 1;
        rule->unk228 = 6;
        break;
    case 0x04:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x06:
        m_eventRule = new (Heaps::StageInstance) stEventRuleDeadReason(0);
        rule->unk228 = 5;
        break;
    case 0x08:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unk228 = 6;
        rule->unk22C = 2;
        break;
    case 0x09:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x0B:
        g_GameGlobal->m_corps->_1 = 3;
        rule->unkD8 = 1;
        rule->unk228 = 5;
        break;
    case 0x0C:
        rule->unkD8 = 1;
        m_eventRule = new (Heaps::StageInstance) stEventRuleCorpsOrder();
        rule->unk228 = 5;
        break;
    case 0x0D:
        rule->unk228 = 5;
        break;
    case 0x0E:
        g_GameGlobal->m_modeMelee->m_playersInitData[3].m_state = 3;
        m_eventRule = new (Heaps::StageInstance) stEventRuleDeepDungeon();
        rule->unk228 = 5;
        break;
    case 0x10:
        m_eventRule = new (Heaps::StageInstance) stEventRulePikminBloom();
        rule->unk228 = 7;
        break;
    case 0x12:
        m_eventRule = new (Heaps::StageInstance) stEventRuleYoshiEgg();
        lbl_27_bss_5B58.unk0_04 = true;
        lbl_27_bss_5B58.m_rates[4] = s_eventRates[level];
        rule->unk228 = 7;
        break;
    case 0x13:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x14:
        rule->unk228 = 5;
        break;
    case 0x15:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unk228 = 6;
        rule->unk22C = 2;
        break;
    case 0x16:
        m_eventRule = new (Heaps::StageInstance) stEventRuleFoxSetFinal();
        rule->unk228 = 1;
        rule->unk22C = 2;
        break;
    case 0x18:
        g_GameGlobal->m_modeMelee->m_playersInitData[1].m_0xA = 4;
        rule->unk228 = 5;
        break;
    case 0x19:
        m_eventRule = new (Heaps::StageInstance) stEventRulePoweredSuit();
        rule->unkD8 = 1;
        rule->unk228 = 7;
        break;
    case 0x1A:
        rule->unk228 = 5;
        break;
    case 0x1B:
        rule->unk228 = 5;
        break;
    case 0x1C:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unk228 = 7;
        rule->unk22C = 2;
        break;
    case 0x1F:
        m_eventRule = new (Heaps::StageInstance) stEventRuleDeadReason(1);
        rule->unk228 = 5;
        break;
    case 0x20:
        rule->unk228 = 5;
        break;
    case 0x21:
        rule->unk228 = 5;
        break;
    case 0x22:
        rule->unk228 = 5;
        break;
    case 0x23:
        rule->unk228 = 5;
        break;
    case 0x24:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unkD8 = 1;
        rule->unk228 = 6;
        break;
    case 0x25:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x26:
        m_eventRule = new (Heaps::StageInstance) stEventRuleGrowUp(0x26);
        rule->unkD9 = 1;
        rule->unk228 = 5;
        break;
    case 0x27:
        m_eventRule = new (Heaps::StageInstance) stEventRuleEvent40();
        rule->unk228 = 5;
        break;
    case 0x29:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x2A:
        rule->unk228 = 5;
        break;
    case 0x2B:
        rule->unk228 = 5;
        break;
    case 0x2C:
        g_GameGlobal->m_corps->_1 = 3;
        rule->unk228 = 5;
        break;
    case 0x2D:
        rule->unk228 = 5;
        break;
    case 0x2E: {
        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
        melee->m_playersInitData[1].m_0xA = 4;
        melee->m_playersInitData[2].m_0xA = 4;
        melee->m_playersInitData[3].m_0xA = 4;
        rule->unk228 = 5;
        break;
    }
    case 0x2F:
        rule->unk228 = 5;
        break;
    case 0x30:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x31:
        rule->unk228 = 5;
        break;
    case 0x32:
        rule->unk228 = 5;
        break;
    case 0x80:
        rule->unk228 = 5;
        break;
    case 0x84:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    case 0x87:
        lbl_27_bss_5B58.unk0_20 = true;
        rule->unk228 = 1;
        rule->unk22C = 2;
        break;
    case 0x8B:
        rule->unk228 = 5;
        break;
    case 0x8C:
        m_eventRule = new (Heaps::StageInstance) stEventRuleStageEnd();
        rule->unk228 = 5;
        break;
    case 0x95:
        rule->unk228 = 5;
        break;
    case 0x98: {
        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
        melee->m_playersInitData[2].m_0xA = 4;
        melee->m_playersInitData[3].m_0xA = 4;
        rule->unk228 = 5;
        break;
    }
    case 0x9A: {
        stEventRuleCoinGetter* coin = new (Heaps::StageInstance) stEventRuleCoinGetter();
        coin->m_players = g_GameGlobal->m_resultInfo;
        coin->m_teamMode = 1;
        coin->m_goal = 2000;
        m_eventRule = coin;
        lbl_27_bss_5B58.unk0_10 = true;
        for (int i = 0; i < 4; i++) {
            lbl_27_bss_5B58.m_rates[i] = 10.0f;
        }
        rule->unkD8 = 1;
        rule->unkDA = 1;
        rule->unk228 = 7;
        break;
    }
    case 0x9B:
        rule->unk228 = 5;
        break;
    case 0x9D:
        g_GameGlobal->m_corps->_1 = 1;
        rule->unk228 = 5;
        break;
    case 0x9E: {
        stEventRuleCoinGetter* coin = new (Heaps::StageInstance) stEventRuleCoinGetter();
        coin->m_players = g_GameGlobal->m_resultInfo;
        coin->m_teamMode = 0;
        coin->m_goal = 300;
        m_eventRule = coin;
        lbl_27_bss_5B58.m_rates[2] = 2.5f;
        lbl_27_bss_5B58.m_rates[3] = 0.25f;
        rule->unkD8 = 1;
        rule->unkDA = 1;
        rule->unk228 = 7;
        break;
    }
    case 0x9F:
        rule->unk228 = 5;
        break;
    case 0xA3:
        rule->unk228 = 5;
        break;
    case 0xA6:
        rule->unk228 = 5;
        break;
    case 0xA7: {
        stEventRuleCoinGetter* coin = new (Heaps::StageInstance) stEventRuleCoinGetter();
        coin->m_players = g_GameGlobal->m_resultInfo;
        coin->m_teamMode = 1;
        coin->m_goal = 500;
        m_eventRule = coin;
        for (int i = 0; i < 4; i++) {
            lbl_27_bss_5B58.m_rates[i] = 2.0f;
        }
        rule->unkD8 = 1;
        rule->unkDA = 1;
        rule->unk228 = 7;
        break;
    }
    case 0xA8:
        lbl_27_bss_5B58.unk0_08 = true;
        m_eventRule = new (Heaps::StageInstance) stEventRuleGrowUp(0x28);
        rule->unk228 = 5;
        break;
    case 0xAC:
        rule->unk228 = 5;
        break;
    case 0xAD:
        rule->unk228 = 5;
        break;
    case 0xAF:
        rule->unk228 = 5;
        break;
    case 0xB1:
        rule->unk228 = 5;
        break;
    case 0xB2:
        lbl_27_bss_5B58.unk0_40 = true;
        rule->unk228 = 5;
        break;
    }
    if (m_eventRule != NULL && m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->unk54 = m_eventRule;
    }
}

bool NoContest_IKeyRecord_SyncCommandCallback::notify_SyncCommand(u8 command, u16 value) {
    if (command != 6) {
        return false;
    }
    m_unk4 = 1;
    return true;
}

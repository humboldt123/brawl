#define ST_ADVENTURE2_IMPL // opt-in: the full stAdventure2 layout (see include/sora_adv_stage/st_adventure2.h)
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#include <ad/ad_autosave.h>
#include <ad/ad_keep_manager.h>
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_camera.h>
#include <gf/gf_resource_loader.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <if/if_adv_gauge.h>
#include <if/if_adv_mngr.h>
#include <if/if_player.h>
#include <memory.h>
#include <so/so_external_value_accesser.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure_menu_savepoint.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sq/sq_adventure.h>
#include <st/loader/st_loader_manager.h>
#include <st/stage.h>
#include <types.h>

extern stAdventure2* lbl_40_bss_15C;

extern "C" muAdvSavePoint* fn_40_47E50(void* param);

// HYPOTHESIS: a character kind to slot table (44 kinds; 0x23 for kinds outside it). The values group the
// transforming fighters (Zelda/Sheik, Samus/Zero Suit Samus, the Pokemon Trainer's Pokemon) under one slot.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

static inline int getCharKindSlot(int kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

// The steps that the menu can jump to: the answer of the menu, the step and the jump that leads to it.
static struct {
    int unk0;
    u32 unk4;
    u32 unk8;
} lbl_40_data_3750[] = {
    { 8, 0x2A000101, 0x420001A0 },
    { 9, 0x2A000102, 0x420001B4 },
    { 10, 0x2A000103, 0x420001C4 },
    { 11, 0x2A000104, 0x420001D4 },
};

stAdventureMenuSavepoint* stAdventureMenuSavepoint::create() {
    return new (Heaps::StageInstance) stAdventureMenuSavepoint("stAdventureMenuSavepoint");
}

stAdventureMenuSavepoint::stAdventureMenuSavepoint(const char* name) :
    gfTask(name, Category_None, 13, 6, true), m_unk40(0.0f), m_advData(NULL), m_task48(NULL), m_task4C(NULL), m_unk50(NULL),
    m_unkBC(0), m_unkC0(0), m_unkC1(0), m_unkC4(0.0f), m_unkC8(0), m_unkD0(0), m_unkD1(1), m_unkD2(1), m_unkDC(NULL), m_unkE0(NULL) {
    unk2C_b1 = false;
    m_advData = g_GameGlobal->m_advData;
}

stAdventureMenuSavepoint::~stAdventureMenuSavepoint() { }

// The frames that the fighters stay stopped after the menu.
static float lbl_40_data_379C = 2.0f;

// HYPOTHESIS: the parameters of the save point menu (muAdvSavePoint copies the seven words).
struct lbl_40_data_37A0_t {
    int unk0;
    int unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    int unkC;
    int unk10;
    int unk14;
    muAdvSelchrCResult* unk18;
};

static lbl_40_data_37A0_t lbl_40_data_37A0 = { 0, 0, 1, 1, 0, 0, 0, 0, 0, NULL };

void stAdventureMenuSavepoint::processEnd() {
    if (m_advData->m_saveRequest != 7) {
        m_timer = 0;
    } else if (m_unkC1 == 0) {
        if (g_gfApplication->m_pauseState != 0) {
            m_timer = 0;
        } else if (++m_timer >= 10u) {
            if (m_task48 == NULL) {
                for (int i = 0; i < 2; i++) {
                    int entryId = g_ftManager->getEntryId(i);
                    if (entryId != -1) {
                        ftOwner* owner = g_ftManager->getOwner(entryId);
                        owner->setStartDamage(0.0f);
                        owner->setDamage(0.0f, false);
                    }
                }
                m_unkD1 = 0;
                stockReset();
                int padNo = m_advData->unk606_7 ? m_advData->m_padInfo[1].m_padNo : -1;
                lbl_40_data_37A0_t param = lbl_40_data_37A0;
                param.unk4 = static_cast<s8>(m_advData->_5FB);
                param.unkA = 0;
                param.unkC = m_advData->m_padInfo[0].m_padNo;
                param.unk10 = padNo;
                param.unk18 = &m_unk54;
                m_task48 = fn_40_47E50(&param);
                adKeepManager::getInstance()->useSavePointTiming();
                sqAdventure::calculateClearPercent();
            } else {
                checkSavePointInfo();
            }
        }
    }
}

void stAdventureMenuSavepoint::processBegin() {
    if (m_unkD1 != m_unkD2) {
        if (lbl_40_data_379C > 0.0f && m_unkD1 == 1) {
            lbl_40_data_379C -= 1.0f;
        } else {
            g_ftManager->setFighterOperationStatusAll(m_unkD1);
            m_unkD2 = m_unkD1;
            lbl_40_data_379C = 2.0f;
        }
    }
    if (m_unkD0 != 0) {
        updateCharaSelPhase();
    }
    switch (m_unkC0) {
    case 1:
        {
            float delta = g_stGameFrame.m_frameDelta;
            m_unkC4 += delta;
        }
        if (m_unkC4 > 30.0f) {
            m_unkC0 = 2;
        }
        break;
    case 2:
        lbl_40_bss_15C->requestStepJump(m_unkC8);
        m_unkC0 = 3;
        break;
    }
    if (m_advData->m_saveRequest == 7 && g_gfApplication->m_pauseState == 0) {
        if (m_unkC1 == 0) {
            if (m_task48 != NULL && static_cast<int>(m_task48->unk4C) == 7) {
                m_unkD0 = 1;
            }
        } else {
            switch (m_unkC1) {
            case 1: {
                const char* path;
                u32 size;
                m_unkDC = new (Heaps::MenuResource) gfArchive;
                m_unkE0 = new (Heaps::MenuResource) gfResourceLoader;
                muAdvSealTask::getResourcePackData(&path, &size);
                m_unkE0->loadResourceMemSizeOrder(Heaps::MenuResource, path, m_unkDC, size);
                m_unkC1 = 2;
                break;
            }
            case 2:
                if (m_unkE0->isLoaded()) {
                    muAdvSealTaskParam param = { };
                    Vec2f cameraPos;
                    gmAdvData::PadInfo defaultInfo;
                    gmAdvData::PadInfo info;
                    gmAdvData::PadInfo padInfo;
                    gmAdvData* adv = g_GameGlobal->m_advData;
                    if (adv != NULL) {
                        info = adv->m_padInfo[0];
                    } else {
                        defaultInfo.m_flag.m_isSet = false;
                        defaultInfo.m_padNo = -1;
                        info = defaultInfo;
                    }
                    padInfo = info;
                    param.unk4 = padInfo.m_padNo;
                    m_task4C = muAdvSealTask::create(&param, m_unkDC);
                    m_advData->m_flags.m_unk4 = 0;
                    g_gfSceneRoot->setClearDepthBufferState(static_cast<gfSceneRoot::LayerType>(8), true);
                    m_unkC1 = 3;
                    g_IfAdvMngr->unk118 = 0;
                    Vec3f target;
                    target = gfCameraManager::getManager()->getCamera(0)->m_targetPos;
                    cameraPos.m_x = target.m_x;
                    cameraPos.m_y = target.m_y;
                    m_unkD4 = cameraPos;
                }
                break;
            case 3:
                if (m_task4C != NULL && m_task4C->unk40 != 0) {
                    m_task4C->exit();
                    m_task4C = NULL;
                    if (m_advData->m_flags.m_unk4) {
                        m_unkC1 = 4;
                        m_advData->m_flags.m_unk4 = 0;
                        m_unk50 = adAutoSave::create(false);
                    } else {
                        m_unkC1 = 5;
                    }
                    if (m_unkDC != NULL) {
                        delete m_unkDC;
                        m_unkDC = NULL;
                    }
                    if (m_unkE0 != NULL) {
                        delete m_unkE0;
                        m_unkE0 = NULL;
                    }
                    g_gfSceneRoot->setClearDepthBufferState(static_cast<gfSceneRoot::LayerType>(8), false);
                    g_IfAdvMngr->unk118 = 1;
                    g_gfApplication->unkD0.endKeepScreen();
                    stockReset();
                    int padNo = m_advData->unk606_7 ? m_advData->m_padInfo[1].m_padNo : -1;
                    lbl_40_data_37A0_t param = lbl_40_data_37A0;
                    param.unk4 = static_cast<s8>(m_advData->_5FB);
                    param.unkA = 1;
                    param.unkC = m_advData->m_padInfo[0].m_padNo;
                    param.unk10 = padNo;
                    param.unk18 = &m_unk54;
                    m_task48 = fn_40_47E50(&param);
                    adKeepManager::getInstance()->useSavePointTiming();
                    sqAdventure::calculateClearPercent();
                    lbl_40_bss_15C->appearanceFighterLocal();
                    lbl_40_bss_15C->setCameraCompulsorilyModed(&m_unkD4);
                }
                break;
            case 4:
                g_IfAdvMngr->setCameraResAnm();
                if (m_unk50 != NULL) {
                    if (!adAutoSave::isAlive()) {
                        m_unkC1 = 5;
                        m_unk50 = NULL;
                    }
                } else {
                    m_unkC1 = 5;
                }
                break;
            case 5:
                adKeepManager::getInstance()->useSealInfoPrepareStart();
                m_unkC1 = 6;
                break;
            case 6:
                if (adKeepManager::getInstance()->isLoadFinishSeal()) {
                    adKeepManager::getInstance()->getSealInfoFromGameGlobal();
                    m_unkC1 = 0;
                    g_IfAdvMngr->setCameraResAnm();
                }
                break;
            }
        }
    }
}

void stAdventureMenuSavepoint::checkSavePointInfo() {
    int state = m_task48->unk4C;
    switch (state) {
    case 1:
        exitSavepointMenu(true, false);
        break;
    case 2:
        exitSavepointMenu(false, false);
        m_advData->m_saveRequest = 8;
        m_advData->unk62C = 0;
        memset(m_advData->m_nextStartPosNodeName, 0, sizeof(m_advData->m_nextStartPosNodeName));
        m_advData->unk605 = 4;
        if (g_ftManager != NULL) {
            g_ftManager->standbyAllFighter();
        }
        break;
    case 7:
        if (m_unkBC == 3) {
            exitSavepointMenu(true, false);
            m_unkBC = 0;
        }
        break;
    case 6:
        exitSavepointMenu(false, true);
        m_unkC1 = 1;
        g_gfApplication->unkD0.startKeepScreen();
        break;
    case 8:
    case 9:
    case 10:
    case 11: {
        exitSavepointMenu(false, false);
        for (int i = 0; i < 4; i++) {
            if (state == lbl_40_data_3750[i].unk0) {
                u32 stepId = lbl_40_data_3750[i].unk4;
                if (stepId == lbl_40_bss_15C->m_stepId) {
                    m_unkD1 = 1;
                    return;
                }
                m_unkC8 = lbl_40_data_3750[i].unk8;
            }
        }
        GXColor color = { 0, 0, 0, 0xFF };
        g_efScreen->requestFill(30.0f, 7, 0, &color);
        if (g_Stage != NULL) {
            g_Stage->setStageOutEffectInit(1);
        }
        m_unkC0 = 1;
        break;
    }
    }
}

void stAdventureMenuSavepoint::updateCharaSelPhase() {
    stLoaderPlayer* loader0 = g_stLoaderManager->m_loaderPlayers[0];
    stLoaderPlayer* loader1 = g_stLoaderManager->m_loaderPlayers[1];
    gmPlayerInitData* player0 = loader0 != NULL ? loader0->getWatchPlayerInitData() : NULL;
    gmPlayerInitData* player1 = loader1 != NULL ? loader1->getWatchPlayerInitData() : NULL;
    bool isTwoPlayer = g_GameGlobal->m_advData->unk606_7;
    switch (m_unkBC) {
    case 0:
        setSelChar();
        m_unkBC = 1;
        break;
    case 1: {
        int kinds[2];
        kinds[0] = player0->m_characterKind;
        for (int i = 0; i < 2; i++) {
            int entryId = g_ftManager->getEntryId(i);
            if (entryId != -1) {
                kinds[i] = g_ftManager->getResultFighterGmKind(entryId);
            }
        }
        if (kinds[0] == m_unk54.m_gmKind[0] && (!isTwoPlayer || kinds[1] == m_unk54.m_gmKind2)) {
            m_unkBC = 3;
            m_unkD0 = 0;
        } else {
            if (kinds[0] != m_unk54.m_gmKind[0]) {
                g_stLoaderManager->m_loaderPlayers[0]->removeEntity();
                g_stLoaderManager->m_loaderPlayers[0]->_0x54[1] = 0;
                player0->m_characterKind = m_unk54.m_gmKind[0];
                player0->m_0x20 = 0;
                player0->m_startDamage = 0;
            }
            if (isTwoPlayer && kinds[1] != m_unk54.m_gmKind2) {
                g_stLoaderManager->m_loaderPlayers[1]->removeEntity();
                g_stLoaderManager->m_loaderPlayers[1]->_0x54[1] = 0;
                player1->m_characterKind = m_unk54.m_gmKind2;
                player1->m_0x20 = 0;
                player1->m_startDamage = 0;
            }
            m_unkBC = 2;
        }
        break;
    }
    case 2: {
        // MATCH-ONLY: the comma forms keep the loader in the register of the original.
        stLoaderPlayer* loader;
        int state;
        loader = (0, g_stLoaderManager->m_loaderPlayers[0]);
        if (loader == NULL) {
            state = 0;
        } else if (loader->isEmpty()) {
            state = 1;
        } else if (!loader->isLoad()) {
            state = 2;
        } else {
            state = loader->isEntity() ? 4 : 3;
        }
        if (static_cast<u8>(state) == 3) {
            g_stLoaderManager->m_loaderPlayers[0]->entryEntity();
        }
        if (isTwoPlayer) {
            loader = (0, g_stLoaderManager->m_loaderPlayers[1]);
            if (loader == NULL) {
                state = 0;
            } else if (loader->isEmpty()) {
                state = 1;
            } else if (!loader->isLoad()) {
                state = 2;
            } else {
                state = loader->isEntity() ? 4 : 3;
            }
            if (static_cast<u8>(state) == 3) {
                g_stLoaderManager->m_loaderPlayers[1]->entryEntity();
            }
        }
        loader = (0, g_stLoaderManager->m_loaderPlayers[0]);
        if (loader == NULL) {
            state = 0;
        } else if (loader->isEmpty()) {
            state = 1;
        } else if (!loader->isLoad()) {
            state = 2;
        } else {
            state = loader->isEntity() ? 4 : 3;
        }
        if (static_cast<u8>(state) == 4) {
            if (!isTwoPlayer || static_cast<u8>((loader = (0, g_stLoaderManager->m_loaderPlayers[1])) == NULL ? 0
                                                : loader->isEmpty()                                      ? 1
                                                : !loader->isLoad()                                      ? 2
                                                : loader->isEntity()                                     ? 4
                                                                                                         : 3) == 4) {
                m_unkBC = 3;
                m_unkD0 = 0;
            } else {
                g_ftManager->setFighterOperationStatusAll(0);
                m_unkD1 = 0;
            }
        }
        break;
    }
    }
}

// MATCH-ONLY: the one-element arrays, the comma forms and the enum constants give the locals of the blocks the
// registers of the inlined functions of the original (their names are unknown).
void stAdventureMenuSavepoint::setSelChar() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (m_unk54.m_count == 0) {
        return;
    }
    u8 count[1];
    count[0] = 0;
    for (int i = 0; i < static_cast<s8>(advData->unk5FA); i++) {
        if (advData->m_slots[i].m_id == 1) {
            count[0]++;
        }
    }
    u8 zombieNum = count[0];
    if (g_IfAdvMngr != NULL) {
        while (g_IfAdvMngr->removeStock(0, 0) != 0x3E) {
        }
    }
    {
        gmAdvData* advB = g_GameGlobal->m_advData;
        advB->unk606_6 = false;
        if (advB->unk606_7 == true) {
            advB->unk606_5 = false;
        } else {
            advB->unk606_5 = true;
        }
        advB->unk607_20 = true;
        advB->unk607_10 = true;
    }
    {
        gmAdvData::CharList* list = (0, &g_GameGlobal->m_advData->m_charList);
        list->m_num = 0;
        list->m_index = 0;
        list->_2[0] = -1;
        list->_2[1] = -1;
        list->_2[2] = -1;
        g_GameGlobal->m_advData->_4922[0] = -1;
        g_GameGlobal->m_advData->_4922[1] = -1;
        int i[1];
        for (i[0] = 0; i[0] < 0x27; i[0]++) {
            list->m_kinds[i[0]] = -1;
        }
    }
    g_GameGlobal->m_advData->unk5FA = 0;
    g_GameGlobal->m_advData->_5FB = 0;
    {
    const int& none = 0xFF;
    int i[1];
    for (i[0] = 0; i[0] < 99; i[0]++) {
        gmAdvData::Slot* slot = &g_GameGlobal->m_advData->m_slots[i[0]];
        slot->m_id = -1;
        slot->m_value = none;
    }
    }
    {
        int kind;
        if (m_unk54.m_kind[0] == muAdvSelchrCTask::CharKind_PokeTrainer) {
            kind = 0x1D;
        } else {
            kind = m_unk54.m_gmKind[0];
        }
        gmAdvData* adv[1];
        adv[0] = g_GameGlobal->m_advData;
        gmAdvData::CharList* list = (0, &adv[0]->m_charList);
        list->m_kinds[list->m_num++] = kind;
        adv[0]->m_slots[static_cast<s8>(adv[0]->unk5FA)].m_id = 0;
        adv[0]->m_slots[static_cast<s8>(adv[0]->unk5FA)].m_value = kind;
        adv[0]->unk5FA++;
        adv[0]->_5FB++;
    }
    if (m_unk54.m_kind2 != muAdvSelchrCTask::CharKind_None && m_unk54.m_kind[0] != m_unk54.m_kind2) {
        int kind;
        if (m_unk54.m_kind2 == muAdvSelchrCTask::CharKind_PokeTrainer) {
            kind = 0x1D;
        } else {
            kind = m_unk54.m_gmKind2;
        }
        gmAdvData* adv[1];
        adv[0] = g_GameGlobal->m_advData;
        gmAdvData::CharList* list = (0, &adv[0]->m_charList);
        list->m_kinds[list->m_num++] = kind;
        adv[0]->m_slots[static_cast<s8>(adv[0]->unk5FA)].m_id = 0;
        adv[0]->m_slots[static_cast<s8>(adv[0]->unk5FA)].m_value = kind;
        adv[0]->unk5FA++;
        adv[0]->_5FB++;
    }
    for (int i = 1; i < m_unk54.m_count; i++) {
        int kind = m_unk54.m_kind[i] == muAdvSelchrCTask::CharKind_PokeTrainer ? 0x1D : m_unk54.m_gmKind[i];
        gmAdvData* adv = g_GameGlobal->m_advData;
        gmAdvData::CharList* list = (0, &adv->m_charList);
        list->m_kinds[list->m_num++] = kind;
        adv->m_slots[static_cast<s8>(adv->unk5FA)].m_id = 0;
        adv->m_slots[static_cast<s8>(adv->unk5FA)].m_value = kind;
        adv->unk5FA++;
        adv->_5FB++;
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStock(kind, true);
        }
    }
    for (u8 i = 0; i < zombieNum; i++) {
        gmAdvData* adv = g_GameGlobal->m_advData;
        if (static_cast<s8>(adv->unk5FA) < 98) {
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_id = 1;
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_value = 0xFF;
            adv->unk5FA++;
        }
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStockSmb();
        }
    }
    {
        gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
        list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
        if (g_GameGlobal->m_advData->unk606_7) {
            int kind[1];
            kind[0] = list->m_kinds[static_cast<const u8&>(list->m_index)];
            gmCharacterKind none = static_cast<gmCharacterKind>(0x23);
            if (none == getCharKindSlot(kind[0])) {
                u8 next = list->m_index + 1;
                list->m_index = next >= list->m_num ? 0 : next;
            }
        }
        list->m_index++;
    }
    {
        gmAdvData* adv = (0, g_GameGlobal->m_advData);
        if (static_cast<s8>(adv->unk5FA) > 0) {
            int i[1];
            for (i[0] = 0; i[0] < static_cast<s8>(adv->unk5FA) - 1; i[0]++) {
                adv->m_slots[i[0]].m_id = adv->m_slots[i[0] + 1].m_id;
                adv->m_slots[i[0]].m_value = adv->m_slots[i[0] + 1].m_value;
            }
            gmAdvData::Slot* slot = &adv->m_slots[static_cast<s8>(adv->unk5FA) - 1];
            slot->m_id = -1;
            slot->m_value = 0xFF;
            adv->unk5FA--;
        }
    }
    if (advData->unk606_7) {
        {
            gmAdvData::CharList* list = (0, &g_GameGlobal->m_advData->m_charList);
            list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
            if (g_GameGlobal->m_advData->unk606_7) {
                int kind = list->m_kinds[static_cast<const u8&>(list->m_index)];
                gmCharacterKind none = static_cast<gmCharacterKind>(0x23);
                if (none == getCharKindSlot(kind)) {
                    u8 next = list->m_index + 1;
                    list->m_index = next >= list->m_num ? 0 : next;
                }
            }
            list->m_index++;
        }
        {
            gmAdvData* adv = (0, g_GameGlobal->m_advData);
            if (static_cast<s8>(adv->unk5FA) > 0) {
                int i[1];
                for (i[0] = 0; i[0] < static_cast<s8>(adv->unk5FA) - 1; i[0]++) {
                    adv->m_slots[i[0]].m_id = adv->m_slots[i[0] + 1].m_id;
                    adv->m_slots[i[0]].m_value = adv->m_slots[i[0] + 1].m_value;
                }
                gmAdvData::Slot* slot = &adv->m_slots[static_cast<s8>(adv->unk5FA) - 1];
                slot->m_id = -1;
                slot->m_value = 0xFF;
                adv->unk5FA--;
            }
        }
    } else {
        IfAdvMngr* mngr = g_IfAdvMngr;
        if (mngr != NULL) {
            mngr->unk48_40 = true;
            if (mngr->m_gauge != NULL) {
                if (mngr->unk48_40 == true) {
                    mngr->m_gauge->addPressStart(IfPlayer::getPlayerLocator());
                } else {
                    mngr->m_gauge->removePressStart(IfPlayer::getPlayerLocator());
                }
            }
        }
    }
}

void stAdventureMenuSavepoint::stockReset() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    u8 zombieNum = 0;
    for (int i = 0; i < static_cast<s8>(advData->unk5FA); i++) {
        if (advData->m_slots[i].m_id == 1) {
            zombieNum++;
        }
    }
    u8 stockNum = advData->_5FB - 1;
    if (advData->unk606_7 && !advData->unk606_5 && stockNum != 0) {
        stockNum--;
    }
    bool removed;
    do {
        gmAdvData* adv = g_GameGlobal->m_advData;
        if (static_cast<s8>(adv->unk5FA) > 0) {
            for (int i = 0; i < static_cast<s8>(adv->unk5FA) - 1; i++) {
                adv->m_slots[i].m_id = adv->m_slots[i + 1].m_id;
                adv->m_slots[i].m_value = adv->m_slots[i + 1].m_value;
            }
            int last = static_cast<s8>(adv->unk5FA) - 1;
            adv->m_slots[last].m_id = -1;
            adv->m_slots[last].m_value = 0xFF;
            adv->unk5FA--;
            removed = true;
        } else {
            removed = false;
        }
    } while (removed);
    if (g_IfAdvMngr != NULL) {
        while (g_IfAdvMngr->removeStock(0, 0) != 0x3E) {
        }
    }
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    int playerSlots[2];
    playerSlots[0] = getCharKindSlot(melee->m_playersInitData[0].m_characterKind);
    playerSlots[1] = 0x23;
    if (advData->unk606_7 && !advData->unk606_5) {
        playerSlots[1] = getCharKindSlot(melee->m_playersInitData[1].m_characterKind);
    }
    int listNum = advData->m_charList.m_num;
    if (advData->unk606_7 && advData->unk606_5) {
        int index = advData->m_charList.m_index;
        index--;
        if (index < 0) {
            index = listNum - 1;
        }
        advData->m_charList.m_index = index;
    }
    if (listNum > 8) {
        listNum = 8;
    }
    u8 kinds[8];
    int kindNum = 0;
    for (int i = 0; i < 2; i++) {
        if (playerSlots[i] != 0x23) {
            for (int j = 0; j < listNum; j++) {
                s8 kind = advData->m_charList.m_kinds[j];
                if (getCharKindSlot(kind) == playerSlots[i]) {
                    kinds[kindNum++] = kind;
                    break;
                } else if (j == listNum - 1) {
                    kinds[kindNum++] = 0;
                }
            }
        }
    }
    for (u8 i = 0; i < stockNum; i++) {
        u8 kind;
        {
            gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
            list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
            if (g_GameGlobal->m_advData->unk606_7) {
                const int& none = 0x23;
                if (none == getCharKindSlot(list->m_kinds[static_cast<const u8&>(list->m_index)])) {
                    u8 next = list->m_index + 1;
                    list->m_index = next >= list->m_num ? 0 : next;
                }
            }
            kind = list->m_kinds[list->m_index++];
        }
        for (int j = 0; j < 2; j++) {
            int slot = getCharKindSlot(kind);
            if (slot == playerSlots[0] || slot == playerSlots[1]) {
                gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
                list->m_index = list->m_index >= list->m_num ? 0 : list->m_index;
                if (g_GameGlobal->m_advData->unk606_7) {
                    const int& none = 0x23;
                    if (none == getCharKindSlot(list->m_kinds[static_cast<const u8&>(list->m_index)])) {
                        u8 next = list->m_index + 1;
                        list->m_index = next >= list->m_num ? 0 : next;
                    }
                }
                kind = list->m_kinds[list->m_index++];
            }
        }
        gmAdvData* adv = g_GameGlobal->m_advData;
        if (static_cast<s8>(adv->unk5FA) < 98) {
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_id = 0;
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_value = kind;
            adv->unk5FA++;
        }
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStock(kind, true);
            if (!advData->unk606_7) {
                IfAdvMngr* mngr = g_IfAdvMngr;
                mngr->unk48_40 = true;
                if (mngr->m_gauge != NULL) {
                    if (mngr->unk48_40 == true) {
                        mngr->m_gauge->addPressStart(IfPlayer::getPlayerLocator());
                    } else {
                        mngr->m_gauge->removePressStart(IfPlayer::getPlayerLocator());
                    }
                }
            }
        }
        kinds[kindNum++] = kind;
    }
    for (int i = 0; i < listNum; i++) {
        advData->m_charList.m_kinds[i] = kinds[i];
    }
    advData->m_charList.m_index = advData->unk606_7 + 1;
    if (advData->m_charList.m_index >= listNum) {
        advData->m_charList.m_index = 0;
    }
    if (advData->unk606_7 && advData->unk606_5) {
        advData->unk5FA--;
        for (int i = 0; i < static_cast<s8>(advData->unk5FA); i++) {
            advData->m_slots[i].m_id = advData->m_slots[i + 1].m_id;
            advData->m_slots[i].m_value = advData->m_slots[i + 1].m_value;
        }
    }
    for (u8 i = 0; i < zombieNum; i++) {
        gmAdvData* adv = g_GameGlobal->m_advData;
        if (static_cast<s8>(adv->unk5FA) < 98) {
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_id = 1;
            adv->m_slots[static_cast<s8>(adv->unk5FA)].m_value = 0xFF;
            adv->unk5FA++;
        }
        if (g_IfAdvMngr != NULL) {
            g_IfAdvMngr->addStockSmb();
        }
        if (!advData->unk606_7) {
            IfAdvMngr* mngr = g_IfAdvMngr;
            mngr->unk48_40 = true;
            if (mngr->m_gauge != NULL) {
                if (mngr->unk48_40 == true) {
                    mngr->m_gauge->addPressStart(IfPlayer::getPlayerLocator());
                } else {
                    mngr->m_gauge->removePressStart(IfPlayer::getPlayerLocator());
                }
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        if (adKeepManager::getInstance()->isNanaDeadFlag(i)) {
            int entryId = g_ftManager->getEntryId(i);
            if (entryId != -1) {
                Fighter* fighter = g_ftManager->getFighter(entryId, -1);
                if (fighter != NULL) {
                    Vec3f pos = soExternalValueAccesser::getPos(fighter);
                    g_ftManager->startSubFighter(entryId, 3.0f, &pos);
                    adKeepManager::getInstance()->setNanaDeadFlag(i, false);
                }
            }
        }
    }
}

void stAdventureMenuSavepoint::exitSavepointMenu(bool unk1, bool keepSaveRequest) {
    if (m_task48 != NULL) {
        m_task48->exit();
    }
    m_task48 = NULL;
    m_unkD1 = unk1;
    if (m_task4C != NULL) {
        m_task4C->exit();
    }
    m_task4C = NULL;
    m_unkBC = 0;
    m_unk40 = 0.0f;
    m_unkC0 = 0;
    m_unkC1 = 0;
    m_unkC4 = 0.0f;
    m_unkD0 = 0;
    if (!keepSaveRequest) {
        m_advData->m_saveRequest = 0;
    }
}

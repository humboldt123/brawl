// The score display flag of the melee rules is read as a plain unsigned bit (see gm_global_mode_melee.h).
#define GM_MELEE_SCORE_DISPLAY_U8
// The calls below pass arguments that the map names of these methods do not show.
#define FT_MANAGER_LOADER_ARGS
#define ST_STAGE_FIGHTER_ENTRY_ARGS
#include <st/loader/st_loader_player.h>
#include <ad/ad_keep_manager.h>
#include <ai/ai_mgr.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_memory_pool.h>
#include <gm/gm_global_record.h>
#include <st/stage.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <if/if_mngr.h>
#include <if/if_adv_mngr.h>
#include <if/if_player.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <st/loader/st_loader_sand_bag.h>
#include <gm/gm_result_info.h>
#include <gm/gm_stage_data.h>
#include <revolution/OS.h>
#include <types.h>
#include <math.h>

// stLoaderPlayer pieces from the middle text range of the original unit (sora_melee 0x23B5F0..0x23E614).

// TODO: clean up - placeholder fn_ names: the ftManager method at 0x10995C (takes the entry id) and the report format
// of the unit (its data is not split yet).
extern "C" const char lbl_27_data_4D330[];

// The map names these setStartPointIndex(u8) and startFighter(int, bool); the loader passes a signed index and a mode byte.
extern "C" void setStartPointIndex__7ftOwnerFUc(ftOwner* owner, s8 index);
extern "C" void startFighter__9ftManagerFib(ftManager* manager, int entryId, u8 mode);
extern "C" void fn_27_23E45C(stLoaderPlayer* loader);
extern "C" void fn_27_23BB10(stLoaderPlayer* loader);
extern "C" void fn_27_23E34C(stLoaderPlayer* loader);

// TODO: clean up - the flag byte at 0x1D of gmPlayerInitData is read through this overlay; name its bits in
// gm_global_mode_melee.h (left alone here because nearly every unit includes it).
struct gmPlayerInitDataFlags1D {
    bool m_0x1D_7 : 1;
    bool m_0x1D_6 : 1;
    bool m_0x1D_5 : 1;
    bool m_0x1D_4 : 1; // HYPOTHESIS: forces colour file 0xC
    bool m_0x1D_3 : 1; // HYPOTHESIS: forces colour file 0xD
    bool m_0x1D_2 : 1;
    bool m_0x1D_1 : 1;
    bool m_0x1D_0 : 1;
};

// HYPOTHESIS: the current boot parameter of the melee scene (s_currentBootParam of sc_melee.cpp, sora_scene
// bss 0x1738); bit 0x40 of its byte 0x10 marks a Wi-Fi match.
struct scMeleeCurrentBootParam {
    int m_unk0[4];
    u8 m_unk10_7 : 1;
    u8 m_isWifi : 1;
    u8 : 6;
};
extern scMeleeCurrentBootParam s_currentBootParam;

// HYPOTHESIS: an IfPlayer method that sets up the HUD entry before the fighter appears (main.dol 0x800E0DCC, unnamed
// in the map); it takes the same appear info as IfPlayer::appear (fn_800E08A0, see st_loader_sand_bag.cpp).

// HYPOTHESIS: IfPlayer::appear (main.dol 0x800E08A0); see st_loader_sand_bag.cpp.

// TODO: clean up - placeholder fn_ name: the facing at the start point (see st_loader_player_start_lr_23E890.cpp).
extern "C" float fn_27_23E890(gmGlobalModeMelee* melee, u32 idx);

// HYPOTHESIS: the argument block of the ftManager method at 0x109760, which makes the entry of a fighter.
struct fn_27_109760_Arg {
    u32 unk0;
    u32 unk4;
    int m_characterKind;
    int m_teamNo;
    int m_operationType;
    int m_cpuType;
    int m_slotId;
    int m_controllerNo;
    u8 m_colorFileNo;
    u8 unk21;
    u8 unk22;
    u8 m_mode;

    fn_27_109760_Arg(u32 p0, u32 p4, int controllerNo, u8 colorFileNo, u8 p21, int teamNo, int operationType,
                     int characterKind, int cpuType, u8 p22, u8 mode, int slotId) {
        unk0 = p0;
        unk4 = p4;
        m_controllerNo = controllerNo;
        m_colorFileNo = colorFileNo;
        unk21 = p21;
        m_teamNo = teamNo;
        m_operationType = operationType;
        m_cpuType = cpuType;
        m_characterKind = characterKind;
        unk22 = p22;
        m_mode = mode;
        m_slotId = slotId;
    }
};
extern "C" int fn_27_109760(ftManager* manager, fn_27_109760_Arg* arg);

// HYPOTHESIS: the event-wide tuning block (see st_event_rule.cpp), here with its flag bits split up.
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
};
extern GlobalEventRule lbl_27_bss_5B58;

// HYPOTHESIS: the sixteen-byte record adKeepManager::getFighterSealInfo hands out (see adSealInfoResult::unk4).
struct getFighterSealInfo_Record {
    u32 unk0;
    u32 unk4;
    float unk8;
    float unkC;
};

// The team of a player, or the player itself without teams (the same inline as st_loader_player_start_lr_23E890.cpp's).
static inline int getTeam(gmGlobalModeMelee* melee, int i) {
    gmPlayerInitData& player = melee->m_playersInitData[i];
    int team;
    if (melee->m_meleeInitData.m_corpsKind == 0) {
        if (!melee->m_meleeInitData.m_isTeams) {
            team = i;
        } else {
            team = (u8)player.m_teamNo;
        }
    } else {
        team = (u8)player.m_teamNo;
    }
    return team;
}

// The adventure modes in which the helper (2P) does not star-warp in (the same inline as stAdventure2's).
static inline bool isSpecialRestartMode() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (adv != NULL) {
        if (!(adv->m_mode != 1 && adv->m_mode != 2 && adv->m_mode != 3)) {
            return true;
        }
    }
    return false;
}

void stLoaderPlayer::processBegin() {
    if (m_isRequested && m_globalModeMelee != NULL) {
        u32 flag = ((u8)_0x5b[2] >> 5) & 1;
        if (flag != 1) {
            gmPlayerInitData* initData = getWatchPlayerInitData();
            switch (m_state) {
                case 1: {
                    if (m_isLockRequested == true) {
                        m_state = 5;
                        break;
                    }
                    if (initData->m_state == 3 || initData->m_characterKind == 0x3e) {
                        m_state = 0;
                        break;
                    }
                    if (m_playerId < 4) {
                        u32 heapId = m_playerId + 0x12;
                        if (g_HeapInfos[heapId].m_name == NULL) {
                            break;
                        }
                    }
                    m_56 = 0;
                    _0x54[1] = 0;
                    if ((((u8)_0x5b[2] >> 4) & 1) && initData->m_characterKind >= 0x2e && initData->m_characterKind <= 0x31) {
                        m_characterKind = initData->m_characterKind;
                        _0x5b[0] = 0;
                        m_slotId = -1;
                        m_state = 3;
                        break;
                    }
                    gmPlayerInitData* watchData = getWatchPlayerInitData();
                    int color = (u8)watchData->m_colorFileNo;
                    if (((u8)watchData->_0x1D[0] >> 4) & 1) {
                        color = 0xc;
                    } else if (((u8)watchData->_0x1D[0] >> 3) & 1) {
                        color = 0xd;
                    }
                    if (watchData->m_isSpycloak) {
                        color |= 0x80;
                    }
                    m_slotId = g_ftManager->addSlot(static_cast<gmCharacterKind>(initData->m_characterKind), (u8)color, m_56, m_playerId);
                    if (m_slotId != -1) {
                        m_characterKind = initData->m_characterKind;
                        watchData = getWatchPlayerInitData();
                        color = (u8)watchData->m_colorFileNo;
                        if (((u8)watchData->_0x1D[0] >> 4) & 1) {
                            color = 0xc;
                        } else if (((u8)watchData->_0x1D[0] >> 3) & 1) {
                            color = 0xd;
                        }
                        if (watchData->m_isSpycloak) {
                            color |= 0x80;
                        }
                        _0x5b[0] = color;
                        m_state = 7;
                    } else {
                        m_state = 0;
                    }
                    break;
                }
                case 7:
                    if (g_ftManager->isReadyRemoveSlot(m_slotId)) {
                        g_ftManager->addBootResource(m_slotId, m_56);
                        m_state = 8;
                    }
                    break;
                case 8:
                    if (m_mode != Mode_Result) {
                        g_ftManager->addItemResource(m_slotId, m_56);
                    }
                    if (m_mode == Mode_Entry) {
                        if (m_playerId < 4 && g_HeapInfos[0x1f].m_name != NULL && g_HeapInfos[0x1b].m_name != NULL &&
                            !g_ftManager->isUseCompressedMode()) {
                            g_ftManager->addEntryResource(m_slotId, m_56);
                        }
                    } else if (m_mode == Mode_Result) {
                        if (m_playerId < 4 && g_HeapInfos[0x1f].m_name != NULL && g_HeapInfos[0x1b].m_name != NULL &&
                            !g_ftManager->isUseCompressedMode()) {
                            g_ftManager->addResultResource(m_slotId, m_56);
                        }
                    }
                    m_state = 9;
                    break;
                case 9:
                    m_state = 2;
                    break;
                case 2:
                    if (!g_ftManager->isReadyRemoveSlot(m_slotId)) {
                        break;
                    }
                    m_state = 3;
                case 3: {
                    if (initData->m_state != 3 && initData->m_characterKind != m_characterKind &&
                        initData->m_characterKind >= 0x2e && initData->m_characterKind <= 0x31 && m_characterKind >= 0x2e &&
                        m_characterKind <= 0x31 && m_isLockRequested != true) {
                        removeEntity();
                        m_56 = 0;
                        _0x54[1] = 0;
                        m_characterKind = initData->m_characterKind;
                        break;
                    }
                    if (initData->m_state == 3 || initData->m_characterKind != m_characterKind) {
                        goto reload;
                    }
                    {
                        gmPlayerInitData* watchData = getWatchPlayerInitData();
                        int color = (u8)watchData->m_colorFileNo;
                        if (((u8)watchData->_0x1D[0] >> 4) & 1) {
                            color = 0xc;
                        } else if (((u8)watchData->_0x1D[0] >> 3) & 1) {
                            color = 0xd;
                        }
                        if (watchData->m_isSpycloak) {
                            color |= 0x80;
                        }
                        if ((u8)_0x5b[0] != (u8)color || (u8)_0x54[1] != m_56 || m_isLockRequested == true) {
                        reload:
                            removeEntity();
                            m_state = 5;
                        }
                    }
                    break;
                }
                case 5: {
                    const int& slotId = m_slotId;
                    if (slotId != -1 && !g_ftManager->isReadySlot(m_slotId)) {
                        break;
                    }
                    if (slotId != -1) {
                        g_ftManager->removeSlot(m_slotId);
                    }
                    m_slotId = -1;
                    if (m_isLockRequested == true) {
                        m_state = 6;
                        break;
                    }
                    m_state = 0;
                }
                case 0:
                    if (m_isLockRequested == true) {
                        m_state = 5;
                        break;
                    }
                    if (initData->m_state == 3 || initData->m_characterKind == 0x3e) {
                        return;
                    }
                    m_state = 1;
                    break;
            }
        }
    }
}

// TODO: clean up - placeholder fn_ name; checks whether the loaded fighter still fits the player init data (kind and
// colour file) and moves the loader state to 5 (reload) or 7.
extern "C" void fn_27_23BB10(stLoaderPlayer* loader) {
    u8 state = loader->m_state;
    if (state == 3 || (u8)(state + 0xf8) <= 1) {
        gmPlayerInitData* initData = loader->getWatchPlayerInitData();
        if (initData->m_state == 3 || initData->m_characterKind != loader->m_characterKind) {
            goto reload;
        }
        initData = loader->getWatchPlayerInitData();
        u8 color = initData->m_colorFileNo;
        if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_4) {
            color = 0xc;
        } else if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_3) {
            color = 0xd;
        }
        if (initData->m_isSpycloak) {
            color |= 0x80;
        }
        if ((u8)loader->_0x5b[0] != color || (u8)loader->_0x54[1] != loader->m_56 || loader->m_isLockRequested == true) {
        reload:
            loader->m_state = 5;
        } else {
            loader->m_state = 7;
        }
    }
}

// TODO: clean up - placeholder fn_ name; makes the ftManager entry of the player and sets up its owner from the init data.
static inline int getColor(gmPlayerInitData* watchData) {
    int color = (u8)watchData->m_colorFileNo;
    if (watchData->m_0x1D_4) {
        color = 0xc;
    } else if (watchData->m_0x1D_3) {
        color = 0xd;
    }
    if (watchData->m_isSpycloak) {
        color |= 0x80;
    }
    return color;
}
void stLoaderPlayer::fn_27_23BC0C() {
    float lr = 1.0f;
    int operationType = 2;
    gmPlayerInitData* initData = getWatchPlayerInitData();
    int team = getTeam(m_globalModeMelee, m_playerId);
    switch (initData->m_state) {
        case 0:
            operationType = 0;
            break;
        case 1:
            operationType = 1;
            break;
        case 2:
            operationType = 0;
            break;
        case 3:
            operationType = 2;
            break;
        case 4:
            operationType = 1;
            break;
    }
    int unk21 = initData->m_0xA - 1;
    int controllerNo;
    if ((u8)initData->m_controllerNo == 0) {
        controllerNo = -1;
    } else {
        controllerNo = initData->m_padNo - 1;
        if (controllerNo < 0) {
            controllerNo = m_playerId | 0x10;
        }
    }
    int color = getColor(getWatchPlayerInitData());
    _0x5b[1] = color;
    fn_27_109760_Arg arg(m_playerId, m_playerId, controllerNo, color, unk21, team, operationType, initData->m_characterKind,
                         initData->m_cpuType, m_56, m_mode, m_slotId);
    Vec3f pos(0.0f, 0.0f, 0.0f);
    if (g_Stage != NULL) {
        g_Stage->getFighterStartPos(&pos, initData->m_startPointIdx);
    }
    Vec3f trainerPos(0.0f, 0.0f, 0.0f);
    if (g_Stage != NULL) {
        g_Stage->getPokeTrainerStartPos(&trainerPos, m_playerId);
    }
    switch ((s8)initData->m_0x9) {
        case 0:
            lr = fn_27_23E890(m_globalModeMelee, m_playerId);
            break;
        case 1:
            lr = 1.0f;
            break;
        case -1:
            lr = -1.0f;
            break;
    }
    m_entryId = fn_27_109760(g_ftManager, &arg);
    ftOwner* owner = g_ftManager->getOwner(m_entryId);
    setStartPointIndex__7ftOwnerFUc(owner, initData->m_startPointIdx);
    owner->setStartPos(&pos);
    owner->setStartLr(lr);
    owner->setTrainerStartPos(&trainerPos);
    owner->setTrainerStartLr(lr);
    owner->setStartDamage((u16)initData->m_startDamage);
    owner->setStockCount(initData->m_stockCount);
    if (initData->m_isStamina) {
        owner->setHitPointMax((u16)initData->m_hitPointMax);
    }
    owner->setScale(initData->m_scale);
    owner->setVisibilityScale(initData->m_visibilityScale);
    owner->setRabbitCap(static_cast<u8>(initData->m_isRabbitCap));
    owner->setFlower(static_cast<u8>(initData->m_isFlower));
    owner->setMetal(static_cast<u8>(initData->m_isMetal));
    owner->setSpycloak(static_cast<u8>(initData->m_isSpycloak));
    owner->setCurry(static_cast<u8>(initData->m_isCurry));
    owner->setReflector(static_cast<u8>(initData->m_isReflector));
    owner->setGravity(initData->m_gravity);
    owner->setAdventureUnitKind((u8)_0x58[0]);
    owner->setRebirthXlu(static_cast<u8>(initData->m_isRebirthXlu));
    if (initData->m_isNoVoice == true) {
        owner->setNoVoice(true);
    }
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 6 && (u8)initData->_0x4C[0] == 4) {
        if ((int)initData->m_characterKind == 0x21) {
            owner->lostPokemon(1);
        } else {
            owner->lostPokemon(2);
        }
    } else {
        if ((u8)initData->_0x4C[0] & 1) {
            owner->lostPokemon(0);
        }
        if ((u8)initData->_0x4C[0] & 2) {
            owner->lostPokemon(1);
        }
        if ((u8)initData->_0x4C[0] & 4) {
            owner->lostPokemon(2);
        }
    }
    const float& attackRatio = initData->m_attackRatio;
    if (0.0f != attackRatio) {
        owner->getAttackRatio(initData->m_attackRatio);
    }
    const float& damageRatio = initData->m_damageRatio;
    if (0.0f != damageRatio) {
        owner->getDamageRatio(initData->m_damageRatio);
    }
    u16 glowAttack = initData->m_glowAttack;
    if (0.0f != glowAttack) {
        owner->setGlowAttack(glowAttack);
    }
    u16 glowDefense = initData->m_glowDefense;
    if (0.0f != glowDefense) {
        owner->setGlowDefense(glowDefense);
    }
    const float& attackReactionMul = initData->m_attackReactionMul;
    if (0.0f != attackReactionMul) {
        owner->getAttackReactionMul(initData->m_attackReactionMul);
    }
    const float& damageReactionMul = initData->m_damageReactionMul;
    if (0.0f != damageReactionMul) {
        owner->getDamageReactionMul(initData->m_damageReactionMul);
    }
    switch (m_globalModeMelee->m_meleeInitData.m_gameMode) {
        case 2:
            // TODO: clean up - the top bit of the byte at 0x1B has no name in gm_global_mode_melee.h.
            if (initData->m_state == 1 && (((u8*)initData)[0x1b] >> 7) & 1) {
                owner->setDeadUpCrushForce(true);
            }
            break;
        case 4:
            if (initData->m_state == 1) {
                owner->setDeadPokemonLost(true);
            }
            break;
        case 7:
            if (lbl_27_bss_5B58.unk0_80 && initData->m_state == 0) {
                owner->setPokemonChange(false);
            }
            owner->setDeadPokemonLost(lbl_27_bss_5B58.unk0_40);
            if (lbl_27_bss_5B58.unk0_20 && initData->m_state == 1) {
                owner->setRebirthXlu(false);
            }
            if (lbl_27_bss_5B58.unk0_10 && initData->m_state == 1) {
                owner->setDropOnlyBill(true);
                owner->setLostCoinDead(true);
            }
            if (m_playerId < 4) {
                owner->setCoinDropRate(lbl_27_bss_5B58.m_rates[m_playerId]);
            }
            if (lbl_27_bss_5B58.unk0_08) {
                switch (m_playerId) {
                    case 0:
                    case 1:
                        owner->setInfiniteScaling(Fighter::Scaling::Kind_Kinoko, Fighter::Scaling::Type_Small);
                        break;
                    case 2:
                    case 3:
                        owner->setInfiniteScaling(Fighter::Scaling::Kind_Thunder, Fighter::Scaling::Type_Big);
                        break;
                }
            }
            if (lbl_27_bss_5B58.unk0_04) {
                owner->setYoshiEggTimeMul(lbl_27_bss_5B58.m_rates[4]);
            }
            if (lbl_27_bss_5B58.unk0_02 && initData->m_state == 1) {
                owner->setDeadUpCrushForce(true);
            }
            break;
        case 8:
        case 9:
        case 0x12:
            owner->setSlipMul(0.0f);
            break;
        case 6: {
            u32 playerId = m_playerId;
            if (playerId <= 1 && (int)initData->m_characterKind == 0x10 &&
                adKeepManager::getInstance()->isNanaDeadFlag(playerId)) {
                owner->setSubFighterStartStandby(true);
            }
            owner->setDeadPokemonLost(false);
            if (m_playerId <= 1 && g_GameGlobal->m_advData->unk606_7 == 1 && !g_GameGlobal->m_advData->unk606_6 &&
                !g_GameGlobal->m_advData->unk606_5) {
                g_Stage->initializeFighterAttackRatio(m_playerId, 0.6f);
            }
            if (g_GameGlobal->m_advData->m_flags.m_unk0 == 1 && m_playerId <= 1) {
                owner->getDamageRatio(0.5f * owner->setAttackReactionMul());
                owner->getDamageReactionMul(0.88f * owner->getDamageReactionMulSeal());
            }
            if (m_playerId == 1 && !isSpecialRestartMode()) {
                _0x58[0] = 1;
            } else {
                _0x58[0] = 0;
            }
            owner->setAdventureUnitKind((u8)_0x58[0]);
            break;
        }
    }
    if (operationType == 1) {
        g_ftManager->setFighterOperationCpuType(m_entryId, initData->m_cpuType);
        g_aiMgr->setCpuRank(m_playerId, initData->m_cpuRank);
    }
    if (((u8)initData->_0x1D[0] >> 2) & 1) {
        g_ftManager->setFighterOperationType(m_entryId, 1);
        g_ftManager->setFighterOperationCpuType(m_entryId, initData->m_cpuType);
        g_aiMgr->setCpuRank(m_playerId, initData->m_cpuRank);
    }
    if (((u8)_0x5b[2] >> 7) & 1) {
        u32 sealInfo;
        u32 sealNum;
        int kind = g_ftManager->getFighterGmKind(m_entryId);
        adKeepManager::getInstance()->getFighterSealInfo(kind, &sealNum, &sealInfo);
        owner->clearSeal();
        // BYTES: a byte offset next to the index gives the original's registers (counter low, offset high; MWCC's
        // strength-reduced offset of an indexed loop swaps them), the loop form of so_collision_hit_group.cpp.
        for (int i = 0, n = 0; i < (int)sealNum; n += sizeof(getFighterSealInfo_Record), i++) {
            getFighterSealInfo_Record* seal = (getFighterSealInfo_Record*)(sealInfo + n);
            owner->addSeal(seal->unk0, seal->unk8, seal->unkC);
        }
    }
}

void stLoaderPlayer::entryInfoBefore() {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x1f) {
        return;
    }
    if (m_mode == Mode_Result) {
        return;
    }
    if (g_IfMngr == NULL) {
        return;
    }
    gmPlayerInitData* initData = getWatchPlayerInitData();
    stLoaderSandBagAppearInfo info;
    info.m_state = initData->m_state;
    info.unkC = m_playerId;
    info.m_teamNo = (u8)initData->m_teamNo;
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x21 && info.m_state == 1) {
        info.m_state = 0;
    }
    info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
    scMeleeCurrentBootParam* bootParam = &s_currentBootParam;
    if (bootParam != NULL && bootParam->m_isWifi && initData->m_state == 0) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 localPlayer;
        u8 area = wifi->getPlayerArea(initData->m_playerId, &localPlayer);
        wchar_t comments[4][0x15];
        for (int i = 0; i < 4; i++) {
            wifi->getShortComment(area, i, comments[i]);
            info.m_comments[i] = comments[i];
        }
    }
    gmMeleeInitData* meleeInitData = &m_globalModeMelee->m_meleeInitData;
    if (meleeInitData->m_0x5_2 &&
        (meleeInitData->m_gameMode != 0x12 || meleeInitData->m_isHomerunSingle || meleeInitData->m_isHomerunCombi)) {
        info.unk40 = 1;
    }
    g_IfMngr->m_ifPlayers[initData->m_playerId]->makeTexture(reinterpret_cast<IfPlayerAppearInfo*>(&info));
}

void stLoaderPlayer::entryInfo(bool useStock) {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x1f) {
        return;
    }
    if (m_mode == Mode_Result) {
        return;
    }
    if (g_IfMngr != NULL) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        stLoaderSandBagAppearInfo info;
        info.m_state = initData->m_state;
        info.m_characterKind = g_ftManager->getResultFighterGmKind(m_entryId);
        info.unkC = m_playerId;
        info.m_colorFileNo = initData->m_colorNo;
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x21 && info.m_state == 1) {
            info.m_state = 0;
        }
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0) {
            info.unk10 = 0;
        } else if (initData->m_0x1B_3) {
            info.unk10 = 2;
        } else if (initData->m_isMetal) {
            info.unk10 = 1;
        } else {
            info.unk10 = 0;
        }
        if (initData->m_isStamina) {
            info.m_damage = (u16)initData->m_hitPointMax;
            info.m_isStamina = true;
            info.unk3C = false;
        } else {
            info.m_damage = (u16)initData->m_startDamage;
            info.m_isStamina = false;
            info.unk3C = m_globalModeMelee->m_meleeInitData.m_gameRule == 1 &&
                         m_globalModeMelee->m_meleeInitData.m_scoreDisplay == 1;
        }
        if (useStock) {
            info.unk1C = initData->m_stockCount < 0 ? (s8)0 : initData->m_stockCount;
        } else {
            info.unk1C = 0;
        }
        info.m_teamNo = (u8)initData->m_teamNo;
        info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
        scMeleeCurrentBootParam* bootParam = &s_currentBootParam;
        if (bootParam != NULL && bootParam->m_isWifi && initData->m_state == 0) {
            muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
            u8 localPlayer;
            u8 area = wifi->getPlayerArea(initData->m_playerId, &localPlayer);
            wchar_t comments[4][0x15];
            for (int i = 0; i < 4; i++) {
                wifi->getShortComment(area, i, comments[i]);
                info.m_comments[i] = comments[i];
            }
        }
        if (initData->m_0x1C_5 && initData->m_state == 1 && (u8)initData->m_teamNo == 0) {
            info.unk25 = 1;
        }
        gmMeleeInitData* meleeInitData = &m_globalModeMelee->m_meleeInitData;
        if (meleeInitData->m_0x5_2 &&
            (meleeInitData->m_gameMode != 0x12 || meleeInitData->m_isHomerunSingle || meleeInitData->m_isHomerunCombi)) {
            info.unk40 = 1;
        }
        if (initData->m_state == 0) {
            meleeInitData = &m_globalModeMelee->m_meleeInitData;
            u32 gameMode = meleeInitData->m_gameMode;
            if ((gameMode == 0x12 || gameMode == 9) && !meleeInitData->m_isHomerunSingle &&
                !meleeInitData->m_isHomerunCombi) {
                info.unkE = 0;
            }
        }
        u32 gameMode = m_globalModeMelee->m_meleeInitData.m_gameMode;
        if (gameMode == 0 || gameMode == 1 || gameMode == 0x21) {
            info.unkE = 0;
            for (u32 i = 0; i < m_playerId; i++) {
                if (m_globalModeMelee->m_playersInitData[i].m_state != 3) {
                    info.unkE++;
                }
            }
        } else if (gameMode == 0xe || gameMode == 0x18 || gameMode == 0x1c) {
            info.unkE = 0;
            for (int i = 0; i < 4; i++) {
                if (m_globalModeMelee->m_playersInitData[i].m_state != 3 &&
                    m_globalModeMelee->m_playersInitData[i].m_playerId <
                        m_globalModeMelee->m_playersInitData[m_playerId].m_playerId) {
                    info.unkE++;
                }
            }
        }
        info.m_scoreDisplay = m_globalModeMelee->m_meleeInitData.m_scoreDisplay;
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 7 && initData->m_isSpycloak) {
            info.unk0 = 2;
        }
        g_IfMngr->m_ifPlayers[initData->m_playerId]->appear(reinterpret_cast<IfPlayerAppearInfo*>(&info), g_IfMngr->unkA8);
        if (m_globalModeMelee->m_meleeInitData.m_hideDamageGauge == 1) {
            g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->setDamageState(4);
        }
    }
    if (g_IfAdvMngr != NULL) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        stLoaderSandBagAppearInfo info;
        info.m_characterKind = initData->m_characterKind;
        info.m_state = initData->m_state;
        info.m_colorFileNo = initData->m_colorNo;
        if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_3) {
            info.unk10 = 3;
        } else if (initData->m_0x1B_3) {
            info.unk10 = 2;
        } else if (initData->m_isMetal) {
            info.unk10 = 1;
        } else {
            info.unk10 = 0;
        }
        if (initData->m_0x1C_5 && initData->m_state == 1 && (u8)initData->m_teamNo == 0) {
            info.unk25 = 1;
        }
        info.unkC = m_playerId;
        if (initData->m_isStamina) {
            info.m_damage = (u16)initData->m_hitPointMax;
            info.m_isStamina = true;
        } else {
            info.m_damage = (u16)initData->m_startDamage;
            info.m_isStamina = false;
        }
        info.unk1C = initData->m_stockCount < 0 ? (s8)0 : initData->m_stockCount;
        info.m_teamNo = (u8)initData->m_teamNo;
        info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
        g_IfAdvMngr->m_players[m_playerId]->appear(reinterpret_cast<IfPlayerAppearInfo*>(&info), 0);
    }
}

void stLoaderPlayer::removeInfo() {
    if (m_mode != Mode_Result) {
        if (g_IfMngr != NULL) {
            u8 id = getWatchPlayerInitData()->m_playerId;
            g_IfMngr->m_ifPlayers[id]->disappear();
        }
        if (g_IfAdvMngr != NULL) {
            u8 id = getWatchPlayerInitData()->m_playerId;
            g_IfAdvMngr->m_players[id]->disappear();
        }
    }
}

// HYPOTHESIS: picks the start point (the pose place) of a player on the result screen from the ranks and the teams.
#pragma opt_loop_invariants off
void stLoaderPlayer::entryEntityResult() {
    if (isLoad()) {
        if (m_entryId == -1) {
            fn_27_23BC0C();
        }
        ftOwner* owner = g_ftManager->getOwner(m_entryId);
        gmResultInfo* result = g_GameGlobal->m_resultInfo;
        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
        int point = 0;
        if (result->m_decisionKind == gmResultInfo::Decision_NoContest) {
            int points[4] = { 0, 1, 3, 6 };
            int num = 0;
            int index = 0;
            for (u32 i = 0; i < 7; i++) {
                if (melee->m_playersInitData[i].m_state != 3) {
                    if (m_playerId == i) {
                        index = num;
                    }
                    num++;
                }
            }
            point = index + *(points + num - 1);
        } else if (!result->m_isTeams) {
            int points[4] = { 0, 1, 4, 6 };
            int rank = result->m_playersResultInfo[melee->m_playersInitData[m_playerId].m_playerNo].m_rank;
            point = points[rank];
            for (u32 i = 0; i < 7; i++) {
                if (melee->m_playersInitData[i].m_state != 3 && m_playerId > i &&
                    rank == result->m_playersResultInfo[melee->m_playersInitData[i].m_playerNo].m_rank) {
                    point++;
                }
            }
        } else {
            int team = (u8)melee->m_playersInitData[m_playerId].m_teamNo;
            int num = 0;
            int numTeams = 0;
            int index = 0;
            int teamMembers[3] = { 0, 0, 0 };
            for (u32 i = 0; i < 7; i++) {
                if (melee->m_playersInitData[i].m_state != 3) {
                    num++;
                }
            }
            for (u32 i = 0; i < 7; i++) {
                if (melee->m_playersInitData[i].m_state != 3) {
                    if (teamMembers[(u8)melee->m_playersInitData[i].m_teamNo] == 0) {
                        numTeams++;
                    }
                    teamMembers[(u8)melee->m_playersInitData[i].m_teamNo]++;
                }
            }
            for (u32 i = 0; i < 7; i++) {
                if (melee->m_playersInitData[i].m_state != 3 && m_playerId > i &&
                    result->m_winningPlayer != melee->m_playersInitData[i].m_playerNo &&
                    team == (u8)melee->m_playersInitData[i].m_teamNo) {
                    index++;
                }
            }
            if (num == 2) {
                if (result->m_winningTeam == team) {
                    point = 1;
                } else {
                    point = 10;
                }
            } else if (num == 3) {
                if (numTeams == 2) {
                    if (result->m_winningTeam == team) {
                        if (result->m_winningPlayer == melee->m_playersInitData[m_playerId].m_playerNo) {
                            point = 1;
                        } else {
                            point = 0;
                        }
                    } else {
                        int points[2] = { 10, 8 };
                        point = points[index];
                    }
                } else {
                    if (result->m_winningTeam == team) {
                        point = 1;
                    } else {
                        int count = 0;
                        for (u32 i = 0; i < 7; i++) {
                            if (melee->m_playersInitData[i].m_state != 3 && m_playerId > i &&
                                team != (u8)melee->m_playersInitData[i].m_teamNo &&
                                result->m_teamResultInfo[(u8)melee->m_playersInitData[i].m_teamNo].m_rank == 1) {
                                count++;
                            }
                        }
                        if (count == 0) {
                            int points[2] = { 4, 10 };
                            point = points[result->m_teamResultInfo[team].m_rank - 1];
                        } else {
                            point = 6;
                        }
                    }
                }
            } else if (num == 4) {
                if (numTeams == 2) {
                    if (teamMembers[(u8)melee->m_playersInitData[m_playerId].m_teamNo] == 2) {
                        if (result->m_winningTeam == team) {
                            if (result->m_winningPlayer == melee->m_playersInitData[m_playerId].m_playerNo) {
                                point = 1;
                            } else {
                                point = 0;
                            }
                        } else {
                            int points[2] = { 10, 11 };
                            point = points[index];
                        }
                    } else {
                        if (result->m_winningTeam == team) {
                            if (result->m_winningPlayer == melee->m_playersInitData[m_playerId].m_playerNo) {
                                point = 1;
                            } else {
                                int points[2] = { 0, 2 };
                                point = points[index];
                            }
                        } else {
                            int points[3] = { 11, 8, 10 };
                            point = points[index];
                        }
                    }
                } else if (numTeams == 3) {
                    if (result->m_winningTeam == team) {
                        int second;
                        for (second = 0; second < 3; second++) {
                            if (result->m_teamResultInfo[second].m_rank == 1) {
                                break;
                            }
                        }
                        if (teamMembers[second] == 2) {
                            point = 2;
                        } else if (result->m_winningPlayer == melee->m_playersInitData[m_playerId].m_playerNo) {
                            point = 1;
                        } else {
                            point = 0;
                        }
                    } else if (result->m_teamResultInfo[team].m_rank == 1) {
                        int count = 0;
                        for (u32 i = 0; i < 3; i++) {
                            if (m_playerId > i && team != (u8)melee->m_playersInitData[i].m_teamNo &&
                                result->m_teamResultInfo[(u8)melee->m_playersInitData[i].m_teamNo].m_rank == 1) {
                                count++;
                            }
                        }
                        if (teamMembers[result->m_winningTeam] == 2) {
                            if (count == 0) {
                                point = 6;
                            } else {
                                point = 7;
                            }
                        } else if (count == 0) {
                            int points[2] = { 4, 5 };
                            point = points[index];
                        } else if (teamMembers[team] == 2) {
                            int points[2] = { 6, 7 };
                            point = points[index];
                        } else {
                            point = 7;
                        }
                    } else {
                        int points[2] = { 11, 10 };
                        point = points[index];
                    }
                }
            }
        }
        Vec3f pos(0.0f, 0.0f, 0.0f);
        if (g_Stage != NULL) {
            g_Stage->getFighterStartPos(&pos, point);
        }
        owner->setStartPos(&pos);
        g_ftManager->createFighter(m_entryId);
        startFighter__9ftManagerFib(g_ftManager, m_entryId, (u8)6);
        stLoader::entryEntity();
    }
}
#pragma opt_loop_invariants reset

void stLoaderPlayer::entryEntityRebirth() {
    gmPlayerInitData* initData = getWatchPlayerInitData();
    if (initData != NULL && initData->m_state != 3) {
        if (isLoad()) {
            if (isEntity()) {
                int entryId = g_ftManager->getRealRebirthEntryId(m_entryId);
                if (entryId != m_entryId) {
                    initData = &m_globalModeMelee->m_playersInitData[g_ftManager->getPlayerNo(entryId)];
                }
                ftOwner* owner = g_ftManager->getOwner(entryId);
                owner->setStartDamage((u16)initData->m_startDamage);
                Vec3f pos(0.0f, 0.0f, 0.0f);
                if (g_Stage != NULL) {
                    g_Stage->getFighterReStartPos(&pos, initData->m_startPointIdx);
                    if (g_Stage->isReStartSamePoint()) {
                        s8 count = 0;
                        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
                        for (u32 i = 0; i < 7; i++) {
                            if (melee->m_playersInitData[i].m_state != 3) {
                                int otherEntryId = g_ftManager->getEntryId(i);
                                if (g_ftManager->isValidEntryId(otherEntryId) && g_ftManager->getOwner(otherEntryId)->isOnRebirth()) {
                                    count++;
                                }
                            }
                        }
                        if (count != 0) {
                            float offsets[4] = { 0.0f, 1.0f, -1.0f, 2.0f };
                            pos.m_x += 16.0f * offsets[count];
                        }
                    }
                }
                owner->setStartPos(&pos);
                CameraController* camera = CameraController::getInstance();
                owner->setStartLr(pos.m_x <= 0.5f * (camera->m_stageCameraBounds.m_left + camera->m_stageCameraBounds.m_right) ? 1.0f : -1.0f);
                owner->setOnRebirth(true);
                startFighter__9ftManagerFib(g_ftManager, entryId, (u8)3);
                if (g_IfMngr != NULL && !m_globalModeMelee->m_meleeInitData.m_hideDamageGauge) {
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->updateDamageHP((u16)initData->m_startDamage, 0);
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->setDamageState(3);
                }
            }
        }
    }
}

void stLoaderPlayer::entryEntityRebirthAdventure(u8 mode) {
    gmPlayerInitData* initData = getWatchPlayerInitData();
    if (initData != NULL && initData->m_state != 3) {
        if (isLoad()) {
            Vec3f pos(0.0f, 0.0f, 0.0f);
            if (g_Stage != NULL) {
                g_Stage->getFighterReStartPos(&pos, initData->m_startPointIdx);
            }
            float lr = 1.0f;
            switch ((s8)initData->m_0x9) {
                case 0:
                    lr = fn_27_23E890(m_globalModeMelee, m_playerId);
                    break;
                case 1:
                    lr = 1.0f;
                    break;
                case -1:
                    lr = -1.0f;
                    break;
            }
            if (isEntity()) {
                ftOwner* owner = g_ftManager->getOwner(m_entryId);
                if (((u8)_0x5b[2] >> 7) & 1) {
                    u32 sealInfo;
                    u32 sealNum;
                    int kind = g_ftManager->getFighterGmKind(m_entryId);
                    adKeepManager::getInstance()->getFighterSealInfo(kind, &sealNum, &sealInfo);
                    owner->clearSeal();
                    // BYTES: a byte offset next to the index gives the original's registers (counter low, offset high; MWCC's
                    // strength-reduced offset of an indexed loop swaps them), the loop form of so_collision_hit_group.cpp.
                    for (int i = 0, n = 0; i < (int)sealNum; n += sizeof(getFighterSealInfo_Record), i++) {
                        getFighterSealInfo_Record* seal = (getFighterSealInfo_Record*)(sealInfo + n);
                        owner->addSeal(seal->unk0, seal->unk8, seal->unkC);
                    }
                }
                owner->setStartDamage((u16)initData->m_startDamage);
                owner->setStartPos(&pos);
                owner->setStartLr(lr);
                owner->setRebirthXlu(true);
                if ((int)initData->m_characterKind == 0x10) {
                    owner->setSubFighterStartStandby(false);
                }
                if (!g_GameGlobal->m_advData->m_flags.m_unk1) {
                    startFighter__9ftManagerFib(g_ftManager, m_entryId, (u8)4);
                } else {
                    startFighter__9ftManagerFib(g_ftManager, m_entryId, (u8)3);
                }
                if (g_Stage != NULL) {
                    g_Stage->startFighterEvent(m_playerId);
                }
                if (g_IfAdvMngr != NULL) {
                    g_IfAdvMngr->m_players[initData->m_playerId]->updateDamageHP((u16)initData->m_startDamage, 0);
                    g_IfAdvMngr->m_players[initData->m_playerId]->setDamageState(3);
                    g_IfAdvMngr->unk55 = m_playerId;
                    g_IfAdvMngr->removeStock(1, true);
                }
                if (g_IfMngr != NULL && g_GameGlobal->m_advData->m_flags.m_unk1) {
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->updateDamageHP((u16)initData->m_startDamage, 0);
                    g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->setDamageState(3);
                }
            } else {
                if (m_entryId == -1) {
                    fn_27_23BC0C();
                }
                int n;
                ftOwner* owner = g_ftManager->getOwner(m_entryId);
                if (((u8)_0x5b[2] >> 7) & 1) {
                    u32 sealInfo;
                    u32 sealNum;
                    adKeepManager::getInstance()->getFighterSealInfo(g_ftManager->getFighterGmKind(m_entryId), &sealNum, &sealInfo);
                    owner->clearSeal();
                    int i = 0;
                    n = 0;
                    // BYTES: a byte offset next to the index gives the original's registers (counter low, offset high; MWCC's
                    // strength-reduced offset of an indexed loop swaps them), the loop form of so_collision_hit_group.cpp.
                    for (; i < (int)sealNum; n += sizeof(getFighterSealInfo_Record), i++) {
                        getFighterSealInfo_Record* seal = (getFighterSealInfo_Record*)(sealInfo + n);
                        owner->addSeal(seal->unk0, seal->unk8, seal->unkC);
                    }
                }
                owner->setStartDamage((u16)initData->m_startDamage);
                owner->setStartPos(&pos);
                owner->setStartLr(lr);
                owner->setRebirthXlu(true);
                g_ftManager->createFighter(m_entryId);
                startFighter__9ftManagerFib(g_ftManager, m_entryId, mode);
                if (g_Stage != NULL) {
                    g_Stage->startFighterEvent(m_playerId);
                }
                entryInfoBefore();
                entryInfo(true);
                if (g_IfAdvMngr != NULL) {
                    g_IfAdvMngr->unk55 = m_playerId;
                    g_IfAdvMngr->removeStock(1, true);
                }
                stLoader::entryEntity();
            }
        }
    }
}

void stLoaderPlayer::entryEntity() {
    u32 flag = ((u8)_0x5b[2] >> 3) & 1;
    if (flag != 1) {
        if (isLoad() && !isEntity()) {
            gmPlayerInitData* initData = getWatchPlayerInitData();
            if (initData != NULL && initData->m_state != 3) {
                if (initData->m_stockCount == 0 && m_globalModeMelee->m_meleeInitData.m_gameRule == 1) {
                    return;
                }
                if (m_globalModeMelee->m_meleeInitData.m_gameMode == 6 && m_playerId == 1 && !g_GameGlobal->m_advData->unk606_7 &&
                    initData->m_state == 0) {
                    return;
                }
                if (m_entryId == -1) {
                    fn_27_23BC0C();
                }
                g_ftManager->createFighter(m_entryId);
                startFighter__9ftManagerFib(g_ftManager, m_entryId, m_mode);
                if (g_Stage != NULL) {
                    g_Stage->startFighterEvent(m_playerId);
                }
                entryInfo(true);
                stLoader::entryEntity();
            }
        }
    }
}

void stLoaderPlayer::entryEntitySuddenDeath() {
    if (isLoad() && !isEntity()) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        if (initData != NULL && initData->m_state != 3) {
            if (initData->m_stockCount == 0 && m_globalModeMelee->m_meleeInitData.m_gameRule == 1) {
                return;
            }
            if (m_entryId == -1) {
                fn_27_23BC0C();
            }
            g_ftManager->createFighter(m_entryId);
            float lr = -1.0f;
            ftOwner* owner = g_ftManager->getOwner(m_entryId);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            Vec3f trainerPos(0.0f, 0.0f, 0.0f);
            if (g_Stage != NULL) {
                g_Stage->getFighterStartPos(&pos, initData->m_startPointIdx);
                lr = fn_27_23E890(m_globalModeMelee, m_playerId);
                g_Stage->getPokeTrainerStartPos(&trainerPos, m_playerId);
            }
            owner->setStartPos(&pos);
            owner->setStartLr(lr);
            owner->setTrainerStartPos(&trainerPos);
            owner->setTrainerStartLr(lr);
            owner->setStartDamage((u16)initData->m_startDamage);
            owner->setStockCount(initData->m_stockCount);
            startFighter__9ftManagerFib(g_ftManager, m_entryId, m_mode);
            entryInfo(false);
            stLoader::entryEntity();
        }
    }
}

// TODO: clean up - placeholder fn_ name; removes the info when the entity is entered.
extern "C" void fn_27_23E34C(stLoaderPlayer* loader) {
    if (loader->isEntity()) {
        loader->removeInfo();
    }
}

void stLoaderPlayer::removeEntity() {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 6 && isEntity() && m_playerId < 2) {
        int value = g_ftManager->getOwner(m_entryId)->getLog().m_logDataAccesser.getInt(0x1f, 0);
        // TODO: clean up - raw offset into the adventure data (a per-player counter at 0x4918).
        *(int*)((char*)g_GameGlobal->m_advData + m_playerId * 4 + 0x4918) += value;
    }
    if (isEntity()) {
        removeInfo();
    }
    fn_27_23E45C(this);
}

// TODO: clean up - placeholder fn_ name; the entity removal: records the current fighter number, appends the items the
// fighter collected to the player's collection of the stage data (adventure only), writes back the result kind and
// releases the entry.
extern "C" void fn_27_23E45C(stLoaderPlayer* loader) {
    if (loader->isEntity()) {
        u8 fighterNo = g_ftManager->getCurrentFighterNo(loader->m_entryId);
        loader->m_56 = fighterNo;
        loader->_0x54[1] = fighterNo;
        u32 flag = ((u8)loader->_0x5b[2] >> 6) & 1;
        if (flag == 1 && loader->getWatchPlayerInitData()->m_state == 0) {
            ftOwner* owner = g_ftManager->getOwner(loader->m_entryId);
            for (u8 i = 0; i < owner->getCollectionItemNum(); i++) {
                gmStageData::ItemCollection* collection;
                u32 variation = owner->getCollectionItemVariation(i);
                u32 kind = owner->getCollectionItemKind(i);
                // TODO: clean up - one item collection per player follows the first one in gmStageData.
                collection = &g_GameGlobal->m_stageData->m_itemCollections[loader->m_playerId];
                if (collection->m_num < 0x100) {
                    collection->m_kinds[collection->m_num] = kind;
                    collection->m_variations[collection->m_num] = variation;
                    OSReport(lbl_27_data_4D330, collection->m_num, kind, variation);
                    collection->m_num++;
                }
            }
        }
        gmResultInfo* resultInfo = g_GameGlobal->m_resultInfo;
        gmPlayerResultInfo* playerResult = &resultInfo->m_playersResultInfo[loader->getWatchPlayerInitData()->m_playerNo];
        if (playerResult->m_characterKind != g_ftManager->getResultFighterGmKind(loader->m_entryId)) {
            playerResult->m_characterKind = g_ftManager->getResultFighterGmKind(loader->m_entryId);
        }
        g_ftManager->removeEntry(loader->m_entryId, 0);
        loader->m_entryId = -1;
    }
    loader->stLoader::removeEntity();
}

// TODO: clean up - the flag byte at 0x5D (_0x5b[2]) is tested by hand; name its bits in the header.
// HYPOTHESIS: lockEntity/unlockEntity hand the fighter's controller to or from the player (operation status 0 / 1).
void stLoaderPlayer::lockEntity() {
    if (isEntity()) {
        g_ftManager->setFighterOperationStatus(m_entryId, 0);
    }
}

void stLoaderPlayer::unlockEntity() {
    if (isEntity()) {
        g_ftManager->setFighterOperationStatus(m_entryId, 1);
    }
}

bool stLoaderPlayer::isEntry() {
    u32 flag = ((u8)_0x5b[2] >> 3) & 1;
    if (flag == 1) {
        return true;
    }
    gmPlayerInitData* initData = getWatchPlayerInitData();
    if (initData == NULL) {
        return false;
    }
    return initData->m_state != 3;
}

void stLoaderPlayer::setSuddenDeath() { }

void stLoaderPlayer::advanceLoadedState() {
    if (m_state == 3) {
        m_state = 2;
    }
}

bool stLoaderPlayer::checkPokemonTrainer() {
    gmPlayerInitData* initData = getWatchPlayerInitData();
    if (initData == NULL) {
        return false;
    }
    if (initData->m_characterKind == 0xC || initData->m_characterKind == 0x17) {
        _0x54[1] = 0;
        return true;
    }
    return false;
}

bool stLoaderPlayer::isLoading() {
    gmPlayerInitData* initData = getWatchPlayerInitData();
    if (initData == NULL) {
        return false;
    }
    u8 state = m_state;
    if (state == 0) {
        return false;
    }
    if (state == 3) {
        return false;
    }
    return state != 6;
}

bool stLoaderPlayer::isEmpty() {
    if (m_state == 0) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        if (initData->m_state == 3 || initData->m_characterKind == 0x3e) {
            return true;
        }
        if (m_isLockRequested == true) {
            return true;
        }
    }
    return false;
}

// The facing a stage loader gives a player at its start point: away from the nearest opponent start point (or by the
// opponent's own facing byte when they are close), else towards the camera centre. Called three times from the
// unmatched stLoaderPlayer code at 0x23B5F0.
// HYPOTHESIS: m_0x9 of the player init data is a start facing (1 / -1); m_gameRule 1 is the stock rule.

static inline float getCameraSide(const float& x) {
    CameraController* cam = CameraController::getInstance();
    if (x <= 0.5f * (cam->m_stageCameraBounds.m_left + cam->m_stageCameraBounds.m_right)) {
        return 1.0f;
    }
    return -1.0f;
}

// TODO: clean up - placeholder fn_ name; the real name (likely a stLoaderPlayer static or member) is unknown.
extern "C" float fn_27_23E890(gmGlobalModeMelee* melee, u32 idx) {
    float xs[4];
    if (g_Stage) {
        for (int i = 0; i < 4; i++) {
            Vec3f pos;
            g_Stage->getFighterStartPos(&pos, melee->m_playersInitData[i].m_startPointIdx);
            xs[i] = pos.m_x;
        }
    } else {
        xs[0] = 0.0f;
        xs[1] = 0.0f;
        xs[2] = 0.0f;
        xs[3] = 0.0f;
    }
    u32 i;
    int found = -1;
    float best = 999999.0f;
    for (i = 0; i < 4; i++) {
        if (i == idx || melee->m_playersInitData[i].m_state == 3 || melee->m_playersInitData[i].m_characterKind == 0x3e) {
            continue;
        }
        if (getTeam(melee, idx) == getTeam(melee, i)) {
            continue;
        }
        if (melee->m_playersInitData[i].m_stockCount == 0 && melee->m_meleeInitData.m_gameRule == 1) {
            continue;
        }
        float d = __fabsf(xs[idx] - xs[i]);
        if (best > d) {
            best = d;
            found = i;
        }
    }
    if (found == -1) {
        return getCameraSide(xs[idx]);
    }
    float diff = xs[found] - xs[idx];
    if (diff < -5.0f) {
        return -1.0f;
    }
    if (diff > 5.0f) {
        return 1.0f;
    }
    s8 lr = melee->m_playersInitData[found].m_0x9;
    if (1.0f == lr) {
        return -1.0f;
    }
    if (-1.0f == lr) {
        return 1.0f;
    }
    return getCameraSide(xs[idx]);
}

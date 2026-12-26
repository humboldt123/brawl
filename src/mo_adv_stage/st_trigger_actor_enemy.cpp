#define ST_ENEMY_ID_FULL_SIGNED
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#define ST_ADVENTURE2_IMPL
#define ST_TRIGGER_DATA_BYTE_VIEW
#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <ad/ad_keep_manager.h>
#include <em/em_external_value_accesser.h>
#include <em/em_manager.h>
#include <gf/gf_camera.h>
#include <math.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure_info_mediation.h>
#include <so/so_archive_db.h>
#include <ut/ut_relocate.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <mt/mt_prng.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sq/sq_adventure.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <st/st_enemy_id_manager.h>
#include <st/st_trigger.h>
#include <types.h>

extern "C" grGimmickMotionPath* lbl_40_bss_548;

stActTriggerEnemyPop::stActTriggerEnemyPop(stActTriggerEnemyPopData* data, stTrigger* trigger, gfArchive* archive,
                                           stDataContainerData** params)
    : stActTriggerSoundKind(9), m_slots(NULL), m_motionPath(NULL), unk9C(trigger), unkA8(0.0f), m_createdNum(0),
      unkB0(true), unkB1(false), unkB2(0), m_effectSlot(-1) {
    unkC = *data;
    m_data = &unkC;
    if (!m_slots) {
        m_slots = new (Heaps::StageInstance) stActTriggerEnemyPopSlot[m_data->m_slotNum];
        memset(m_slots, 0, sizeof(stActTriggerEnemyPopSlot) * m_data->m_slotNum);
    }
    for (u32 i = 0; i < m_data->m_slotNum; i++) {
        m_slots[i].m_enemyId = -1;
    }
    if (m_data->_0[6] != 0xFF) {
        m_motionPath = grGimmickMotionPath::create(m_data->_0[6], "path_locator", "grGimmickMotionPath");
        lbl_40_bss_548 = m_motionPath;
        m_motionPath->setGimmickData(m_data);
        m_motionPath->startup(archive, 0, (gfSceneRoot::LayerType)0);
        m_motionPath->m_alive = false;
    }
    memset(unkA0, 0, sizeof(unkA0));
    if (params) {
        unkA0[0] = params[0];
        unkA0[1] = params[1];
    }
    m_data->unk38.m_left -= m_data->unk28[0];
    m_data->unk38.m_right -= m_data->unk28[0];
    m_data->unk38.m_up -= m_data->unk28[1];
    m_data->unk38.m_down -= m_data->unk28[1];
    g_stTriggerMng->addEnemyCreatePointerList((stTriggerEnemyCreator*)this);
}

inline int stActTriggerEnemyPop::searchBlankSlot(stActTriggerEnemyPopData* data) {
    if (g_stEnemyIdManager != NULL && g_stEnemyIdManager->isFull()) {
        srReportLessRelease("createEnemy:  Enemy list is full.\n");
        return -1;
    }
    for (int i = 0; i < data->m_slotNum; i++) {
        if (m_slots[i].m_isUsed == 0) {
            return i;
        }
    }
    return -1;
}

void stActTriggerEnemyPop::updateEnd() {
    for (u32 i = 0; i < m_data->m_slotNum; i++) {
        stActTriggerEnemyPopSlot* slot = &m_slots[i];
        if (slot->m_state == 5) {
            if (emManager::getInstance()->isEnemyExist(slot->m_enemyId)) {
                emManager::getInstance()->removeEnemy(slot->m_enemyId);
                if (m_data->m_unk69 == 1) {
                    m_createdNum--;
                }
            }
            slot->m_state = 0;
        }
    }
    if (m_effectSlot >= 0) {
        setCreateEnemyEffect(&m_slots[m_effectSlot]);
        m_effectSlot = -1;
    }
}

bool stActTriggerEnemyPop::isEnemyCreate() {
    for (int i = 0; i < m_data->m_slotNum; i++) {
        if (m_slots[i].m_state == 3) {
            return true;
        }
    }
    return false;
}

bool stActTriggerEnemyPop::isEnemyCreateBlank(u16 id) {
    if (m_data->m_trigger.m_triggerId != id) {
        return false;
    }
    return searchBlankSlot(m_data) >= 0;
}

int stActTriggerEnemyPop::enemyCreateMessage(u16 id, int param) {
    if (m_data->m_trigger.m_triggerId != id) {
        return -1;
    }
    int slot = searchBlankSlot(m_data);
    if (slot >= 0) {
        return createEnemy(slot, param);
    }
    return -1;
}

stActTriggerEnemyPop::~stActTriggerEnemyPop() {
    if (m_motionPath != NULL) {
        m_motionPath->exit();
    }
    if (m_slots != NULL) {
        delete[] m_slots;
    }
    m_slots = NULL;
}

void stActTriggerEnemyPop::userProc() {
    stActTriggerEnemyPopData* data = m_data;
    if (randf() < data->m_probability) {
        gmAdvData* adv = g_GameGlobal->m_advData;
        int base = adv->m_difficultyLevel;
        int level = base - adv->unk4916;
        int floor = base - 5;
        if (level < floor) {
            level = floor;
        }
        if (level < 0) {
            level = 0;
        }
        if (level > 14) {
            level = 14;
        }
        if ((u8)level >= data->m_unk65 - 1) {
            if (unkB0) {
                int slot = searchBlankSlot(data);
                if (slot >= 0) {
                    m_slots[slot].m_isUsed = true;
                    m_slots[slot].m_state = 1;
                    unkB0 = false;
                    m_createdNum++;
                    unkA8 = 0.0f;
                }
            }
        }
    }
}

extern "C" stAdventure2* lbl_40_bss_15C;
extern "C" emManager* g_emManager;

void stActTriggerEnemyPop::updateBegin() {
    if (unkB1 == 1) {
        return;
    }
    for (u32 i = 0; i < m_data->m_slotNum; i++) {
        if (m_slots[i].m_isUsed) {
            stActTriggerEnemyPopSlot* slot = &m_slots[i];
            switch ((int)slot->m_state) {
            case 1: {
                gmAdvData* adv = g_GameGlobal->m_advData;
                int base = adv->m_difficultyLevel;
                int level = base - adv->unk4916;
                int floor = base - 5;
                if (level < floor) {
                    level = floor;
                }
                if (level < 0) {
                    level = 0;
                }
                if (level > 14) {
                    level = 14;
                }
                stActTriggerEnemyPopData* data = m_data;
                float delay = data->unk4C + data->unk50 * randf();
                slot->unk14 = delay + data->unk54 * (u8)level;
                slot->unk10 = 0.0f;
                slot->unk18 = 0.0f;
                slot->m_state = 2;
            }
            case 2:
                if (slot->unk10 > slot->unk14) {
                    slot->m_state = 3;
                }
                break;
            case 3:
                createEnemy(i, 0);
            case 4:
                if (g_emManager && emManager::getInstance()->isEnemyExist(slot->m_enemyId) && m_data->unk6A) {
                    deleteEnemyClipping(slot);
                }
                break;
            }
            slot->unk10 += g_GameGlobal->getGameFrameDelta();
        }
        if (m_slots[i].unk1 == 1) {
            Enemy* enemy = m_slots[i].unk4;
            Vec3f enemyPos = soExternalValueAccesser::getPos(enemy);
            Vec3f pos;
            pos = enemyPos;
            pos.m_y += 10.0f;
            if (m_data->unk6C != -1) {
                if (!emExternalValueAccesser::isCanGetRareItem(enemy)) {
                    if (m_data->unk6C != -1 && lbl_40_bss_15C) {
                        lbl_40_bss_15C->createItem((itGenId)m_data->unk6C, &pos);
                    }
                } else if (m_data->unk70 != -1 && lbl_40_bss_15C) {
                    lbl_40_bss_15C->createItem((itGenId)m_data->unk70, &pos);
                }
            }
            m_slots[i].unk1 = 0;
        }
    }
    if (!unkB0 && m_createdNum < m_data->m_slotNum && unkA8 > m_data->unk58) {
        if (randf() < m_data->unk5C) {
            unkB0 = true;
        } else {
            unkA8 = 0.0f;
        }
    }
    gmAdvData* adv = g_GameGlobal->m_advData;
    int base = adv->m_difficultyLevel;
    int level = base - adv->unk4916;
    int floor = base - 5;
    if (level < floor) {
        level = floor;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    if ((u8)level < m_data->m_unk65 - 1) {
        unkB1 = true;
        g_stTriggerMng->setTriggerFlag(&m_data->unk80);
    }
    if (m_createdNum == m_data->m_slotNum) {
        u32 i;
        for (i = 0; i < m_data->m_slotNum; i++) {
            if (m_slots[i].m_isUsed) {
                break;
            }
        }
        if (i == m_data->m_slotNum) {
            unkB1 = true;
            g_stTriggerMng->setTriggerFlag(&m_data->unk80);
        }
    }
    unkA8 += g_GameGlobal->getGameFrameDelta();
}

void stActTriggerEnemyPop::deleteEnemyClipping(stActTriggerEnemyPopSlot* slot) {
    if (!emExternalValueAccesser::isCanAutoRemove(slot->unk4)) {
        return;
    }
    Vec3f pos = soExternalValueAccesser::getPos(slot->unk4);
    Vec3f target;
    target = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
    stAdventure2* stage;
    bool ai = false;
    stage = lbl_40_bss_15C;
    if (CameraController::getInstance() && CameraController::getInstance()->m_currentControllerKind == CameraController::AI) {
        ai = true;
    }
    if (!ai && ((float)fabs(target.m_x - pos.m_x) > 200.0f || (float)fabs(target.m_y - pos.m_y) > 160.0f)) {
        slot->m_state = 5;
    }
    if (stage->isCameraLocked() && stage->m_stagePositions) {
        Rect2D range;
        stage->m_stagePositions->getDeadRange(&range);
        Vec3f center;
        center = g_Stage->m_cameraParam1->m_centerPos;
        if (range.m_left + center.m_x > pos.m_x || range.m_right + center.m_x < pos.m_x ||
            range.m_down + center.m_y > pos.m_y || range.m_up + center.m_y < pos.m_y) {
            slot->m_state = 5;
        }
        if (!emExternalValueAccesser::isClipIn(slot->unk4)) {
            slot->unk18 += g_GameGlobal->getGameFrameDelta();
        } else {
            slot->unk18 = 0.0f;
        }
        if (slot->unk18 > 360.0f) {
            slot->m_state = 5;
        }
    }
}

// HYPOTHESIS: stTriggerMng passes this optional description through enemyCreateMessage.
struct stTriggerEnemyCreateDesc {
    int unk0;
    Vec3f unk4;
    float unk10;
    u32 unk14;
    u8 unk18;
    int unk1C;
};

int stActTriggerEnemyPop::createEnemy(int slot, int param) {
    if (!g_emManager || !emManager::getInstance()->isCompArchiveAll()) {
        return -1;
    }

    emCreate create;
    create.m_teamNo = 10000;
    gmAdvData* adv = g_GameGlobal->m_advData;
    int base = adv->m_difficultyLevel;
    int level = base - adv->unk4916;
    int floor = base - 5;
    if (level < floor) {
        level = floor;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    create.m_difficulty = level;
    create.m_enemyKind = (EnemyKind)m_data->m_emKindId;
    create.m_startStatusKind = m_data->unk20;
    float* start = m_data->unk28;
    create.m_startPos.m_x = start[0];
    create.m_startPos.m_y = start[1];
    create.m_startPos.m_z = start[2];
    if (!m_data->unk67) {
        create.m_startLr = -1.0f;
    } else {
        create.m_startLr = 1.0f;
    }
    create.m_level = m_data->unk64;
    create.m_36 = m_data->unk34;
    create.m_territoryRange = m_data->unk38;
    create.m_connectedTriggerId = m_data->unkC;
    stTriggerEnemyCreateDesc* desc = (stTriggerEnemyCreateDesc*)param;
    if (desc) {
        create.m_teamNo = desc->unk0;
        create.m_startStatusKind = desc->unk14;
        create.m_startPos = desc->unk4;
        create.m_startLr = desc->unk10;
        create.m_level = desc->unk18;
        create.m_parentCreateId = desc->unk1C;
    }
    create.m_motionPath = m_motionPath;
    if (unkA0[0]) {
        utRelocate file((u8*)unkA0[0], unkA0[0]->m_MAGIC);
        create.m_epbm = *(void**)file.getPublicAddress("data");
    }
    if (unkA0[1]) {
        u8* data = (u8*)unkA0[1];
        u32 size = unkA0[1]->m_MAGIC;
        emArchive* archive = emManager::getInstance()->getPreloadArchivePtrFromKind(create.m_enemyKind);
        if (archive) {
            u32 common = archive->getEnmCommonResourceId();
            if (common != emArchive::InvalidResourceId) {
                soArchiveDb::getManager(1)->resolveReferenceExternalData(data, size, common, 0, 0);
            }
            u32 paramId = archive->getParamResourceId();
            if (paramId != emArchive::InvalidResourceId) {
                soArchiveDb::getManager(1)->resolveReferenceExternalData(data, size, paramId, 0, 0);
            }
        }
        utRelocate file(data, size);
        create.m_epsp = *(UnkParamAccesser**)file.getPublicAddress("data");
    }

    int id = -1;
    if (g_emManager) {
        id = emManager::getInstance()->createEnemy(&create);
        if (id < 0) {
            m_slots[slot].m_isUsed = false;
            if ((!m_data->unk74 || m_data->unk74 > unkB2) && m_data->unk68) {
                m_createdNum--;
                unkB2++;
            }
            return -1;
        }
        m_slots[slot].m_enemyId = id;
        m_slots[slot].unk4 = emManager::getInstance()->getEnemyPtrFromId(m_slots[slot].m_enemyId);
        m_slots[slot].m_isUsed = true;
        m_slots[slot].unk10 = 0.0f;
        m_slots[slot].m_state = 4;
        m_slots[slot].unk1 = 0;
        m_slots[slot].unk2 = 1;
        if (g_stEnemyIdManager) {
            g_stEnemyIdManager->addEnemyId(id);
        }
        stAdventureInfoMediation::getInstance()->getEmBoss()->init(m_slots[slot].m_enemyId);
        m_effectSlot = slot;
    }
    return id;
}

inline int stActTriggerEnemyPop::searchSlot(u32 createId) {
    for (int i = 0; i < m_data->m_slotNum; i++) {
        if (m_slots[i].m_isUsed && createId == m_slots[i].m_enemyId) {
            return i;
        }
    }
    return -1;
}

// HYPOTHESIS: the names of the messages, from what each does and prints.
enum {
    EnemyMessage_ZakoDead = 0,
    EnemyMessage_Dead = 1,
    EnemyMessage_CorpsDead = 3,
    EnemyMessage_EraseId = 4,
    EnemyMessage_BossFreezeStart = 5,
    EnemyMessage_Unk7 = 7,
    EnemyMessage_Unk8 = 8,
    EnemyMessage_BossStop = 9,
    EnemyMessage_BossPackunDeadLeft = 1000,
    EnemyMessage_BossPackunDeadRight = 1001
};

void stActTriggerEnemyPop::updateCallBack(u32 createId, u32 message) {
    int index = searchSlot(createId);
    if (index < 0) {
        return;
    }
    switch (static_cast<int>(message)) { // BYTES: signed compares here, the tests below are unsigned
    case EnemyMessage_ZakoDead:
        stAdventureInfoMediation::getInstance()->getEmZako()->notifyDead(createId);
        break;
    case EnemyMessage_CorpsDead:
        stAdventureInfoMediation::getInstance()->getEmCorps()->notifyDead();
        m_slots[index].m_isUsed = false;
        if ((!m_data->unk74 || m_data->unk74 > unkB2) && m_data->unk68) {
            m_createdNum--;
            unkB2++;
        }
        break;
    case EnemyMessage_EraseId:
        // MATCH-ONLY: the unsigned index keeps the compiler from sharing the slot offset with the store below.
        if (g_stEnemyIdManager && m_slots[static_cast<u32>(index)].unk2) {
            g_stEnemyIdManager->removeEnemyId(createId);
            m_slots[index].unk2 = 0;
        }
        break;
    case EnemyMessage_BossStop:
        if (!g_Stage->unk19D) {
            if (emManager::getInstance()->getEnemyPtrFromId(createId)->getEnemyKind() == Enemy_Boss_Taboo) {
                g_ecMgr->setEffect(ef_ptc_adv_cmn_slow_taboo);
            } else {
                g_ecMgr->setEffect(ef_ptc_adv_cmn_stop);
            }
            g_Stage->unk19D = true;
            g_Stage->setStageOutEffectInit(1);
        }
        break;
    case EnemyMessage_BossFreezeStart:
        srReportLessRelease("ENEMY_EVENT_BOSS_FREEZE_START\n");
        if (!emExternalValueAccesser::isFigure(emManager::getInstance()->getEnemyPtrFromId(createId)) && g_Stage) {
            g_Stage->unk19A = false;
            g_Stage->unk199 = true;
            g_stTriggerMng->setTriggerFlag(&m_data->unk80);
        }
        break;
    case EnemyMessage_BossPackunDeadLeft:
        srReportLessRelease("ENEMY_EVENT_BOSSPACKUN_DEAD_LEFT. Rescue Peach\n");
        g_GameGlobal->m_advData->unk607_8 = false;
        break;
    case EnemyMessage_BossPackunDeadRight:
        srReportLessRelease("ENEMY_EVENT_BOSSPACKUN_DEAD_RIGHT. Rescue Zelda\n");
        g_GameGlobal->m_advData->unk607_8 = true;
        break;
    case EnemyMessage_Unk7:
        if (g_Stage) {
            g_Stage->unk19B = true;
        }
        break;
    case EnemyMessage_Unk8:
        if (g_Stage) {
            g_Stage->unk19C = true;
        }
        break;
    }
    if (message == EnemyMessage_Dead || message == EnemyMessage_BossPackunDeadLeft || message == EnemyMessage_BossPackunDeadRight) {
        Enemy* enemy = emManager::getInstance()->getEnemyPtrFromId(createId);
        stAdventureInfoEmBoss* boss = stAdventureInfoMediation::getInstance()->getEmBoss();
        boss->notifyDead(createId);
        stAdventureInfoEmZako* zako = stAdventureInfoMediation::getInstance()->getEmZako();
        zako->notifyDead(createId);
        gmAdvData* adv = g_GameGlobal->m_advData;
        if (enemy) {
            bool isScored = boss->isBoss(createId) || (!boss->isBoss(createId) && zako->unk58);
            if (adKeepManager::getInstance()->getAdGotRareItemNum() <= 220 && !emExternalValueAccesser::isFigure(enemy) && isScored) {
                m_slots[index].unk1 = 1;
            }
            if (isScored) {
                adv->unk4910 += emExternalValueAccesser::getScore(enemy);
            }
            if (adv->unk4910 > 999999999) {
                adv->unk4910 = 999999999;
            }
        }
        if (adv->m_mode == 2 && emExternalValueAccesser::isFigure(enemy) && g_Stage) {
            g_Stage->unk19A = true;
            g_Stage->unk199 = true;
        }
    }
}

void stActTriggerEnemyPop::setCreateEnemyEffect(stActTriggerEnemyPopSlot* slot) {
    u32 kind = m_data->m_emKindId;
    if (kind >= 46 || kind == 21 || kind == 22 || kind == 26 || kind == 12 || kind == 20 ||
        kind == 36 || kind == 13 || kind == 43 || kind == 44 || kind == 14 || kind == 16) {
        return;
    }
    if (emManager::getInstance()->isEnemyExist(slot->m_enemyId)) {
        Vec3f pos, rot, scale;
        gfCamera::ClipSphere sphere;
        pos = emExternalValueAccesser::getCenterPos(slot->unk4);
        sphere.center.m_x = pos.m_x;
        sphere.center.m_y = pos.m_y;
        sphere.center.m_z = 0.0f;
        sphere.radius = 20.0f;
        if (gfCameraManager::getManager()->m_cameras[0].isClipIn(&sphere)) {
            float size;
            switch (kind) {
            case 16: size = 0.4f; break;
            case 10: size = 0.6f; break;
            case 11:
            case 42: size = 1.6f; break;
            case 8: size = 1.5f; break;
            case 18:
            case 24: size = 1.4f; break;
            case 6:
            case 15: size = 1.3f; break;
            default: size = 1.0f; break;
            }
            scale = Vec3f(size, size, size);
            rot = Vec3f(0.0f, 0.0f, 0.0f);
            g_ecMgr->setEffect(ef_ptc_adv_cmn_in_enem, &pos, &rot, &scale);
        }
    }
}

// IT_GEN_SHEET_KIND_INLINE_CTOR: processBegin builds the item sheet inline (no out-of-line constructor call).
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#include <ec/ec_mgr.h>
#include <gm/gm_global.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <st/operator/st_operator_drop_item.h>
#include <st/stage.h>
#include <types.h>

// HYPOTHESIS: the item manager instance pointer, tested for NULL before the item manager is used.
extern itManager* g_ftItemEnabled;

stOperatorDropItemMelee::stOperatorDropItemMelee(const char* name) : stOperatorDropItem(name) {
    m_framesElapsedItemDrop = 0.0f;
    m_framesRequiredItemDrop = 0.0f;
    m_framesElapsed = 0.0f;
    m_state = 0;
    s8 frequency = m_condition->m_meleeInitData.m_itemFrequency;
    if (frequency != 0) {
        m_frequency = (frequency - 1) & 3;
    }
    m_isSuddenDeath = false;
    m_posItemDrop.m_x = 0.0f;
    m_posItemDrop.m_y = 0.0f;
    m_posItemDrop.m_z = 0.0f;
    m_framesElapsedStartBombDrop = 0.0f;
    m_framesElapsedBombDrop = 0.0f;
}

// Picks the wait until the next item at random; the range depends on the item frequency.
inline void stOperatorDropItemMelee::resetItemDropTimer() {
    float frames[3][2] = {{1200.0f, 1500.0f}, {500.0f, 800.0f}, {300.0f, 500.0f}};
    m_framesElapsedItemDrop = 0.0f;
    m_framesRequiredItemDrop =
        frames[m_frequency][0] + (frames[m_frequency][1] - frames[m_frequency][0]) * randf();
}

stOperatorDropItemMelee::~stOperatorDropItemMelee() { }

void stOperatorDropItemMelee::processBegin() {
    if (m_isPause != true && m_isExit != true && m_state != 0) {
        m_framesElapsedItemDrop += g_GameGlobal->getGameFrameDelta();
        m_framesElapsed += g_GameGlobal->getGameFrameDelta();
        if (g_ftItemEnabled != NULL) {
            itManager::getInstance()->m_frameCount = m_framesElapsed;
        }
        if (!m_isSuddenDeath) {
            switch (m_state) {
                case 1:
                    if (m_condition->m_meleeInitData.m_itemFrequency != 0 && m_framesElapsedItemDrop >= m_framesRequiredItemDrop) {
                        m_state = 3;
                    }
                    break;
                case 3:
                    if (g_Stage != NULL && g_ftItemEnabled != NULL && g_Stage->getIteamDropStatus()) {
                        g_Stage->getRandItemPos(&m_posItemDrop);
                        itGenSheetKind sheet(static_cast<Stages::srStageKind>(m_condition->m_meleeInitData.m_stageKind), 0);
                        if (itManager::getInstance()->lotCreateItem(sheet, static_cast<itGenId>(10000), &m_posItemDrop, -1, -1,
                                                                    static_cast<itKind>(-1)) == 3) {
                            g_ecMgr->setEffect(static_cast<EfID>(0x37), &m_posItemDrop);
                        }
                        m_state = 1;
                        resetItemDropTimer();
                    }
                    break;
            }
        } else if (m_framesElapsedStartBombDrop >= FRAMES_REQUIRED_START_BOMB_DROP) {
            m_framesElapsedBombDrop += g_GameGlobal->getGameFrameDelta();
            if (m_framesElapsedBombDrop >= 30.0f) {
                Vec3f pos;
                g_Stage->getRandItemPos(&pos);
                itManager::getInstance()->createItem(&pos, 1.0f, Item_Bombhei, 1);
                g_ecMgr->setEffect(static_cast<EfID>(0x37), &pos);
                m_framesElapsedBombDrop = 0.0f;
            }
        } else {
            m_framesElapsedStartBombDrop += g_GameGlobal->getGameFrameDelta();
        }
    }
}

void stOperatorDropItemMelee::startOperator() {
    m_state = 1;
    resetItemDropTimer();
}

// HYPOTHESIS: two constructed pairs (kind, variant) used by the item drops.
struct DropPair {
    int m_kind;
    int m_variant;
    DropPair(int kind, int variant) : m_kind(kind), m_variant(variant) { }
};
static DropPair s_dropA(255, 0);
static DropPair s_dropB(255, 1);

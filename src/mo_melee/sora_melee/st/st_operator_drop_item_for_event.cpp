#include <ec/ec_mgr.h>
#include <ft/ft_manager.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <st/operator/st_operator_drop_item_for_event.h>
#include <st/stage.h>
#include <types.h>

// HYPOTHESIS: two (value, flag) pairs initialized in the static initializer (the owner of the pairs is not known).
struct stOperatorDropItemEventPair {
    u32 m_0;
    u32 m_4;
    stOperatorDropItemEventPair(u32 first, u32 second) : m_0(first), m_4(second) { }
};

static stOperatorDropItemEventPair g_stOperatorDropItemEventPairA(0xff, 0);
static stOperatorDropItemEventPair g_stOperatorDropItemEventPairB(0xff, 1);

stOperatorDropItemEvent::stOperatorDropItemEvent()
    : stOperatorDropItemMelee("StOperatorDropItemEvent") {
    unk74 = 0.0f;
    unk70 = 0.0f;
    unk78 = 0;
}

stOperatorDropItemEvent::~stOperatorDropItemEvent() { }

void stOperatorDropItemEvent::processBegin() {
    if (m_isPause != true && m_isExit != true && m_state != 0) {
        itManager* itemManager = itManager::getInstance();
        switch (m_condition->m_meleeInitData.m_event) {
        case 0xAF:
            if (!unk78 && itemManager->isCompItemKindArchive((itKind)0x86, 0, true)) {
                int ownerTaskId = -1;
                ftManager* fighterManager = g_ftManager;
                for (int i = 0; i < 7; i++) {
                    Fighter* fighter = fighterManager->getFighter(fighterManager->getEntryId(i), -1);
                    if (fighter && fighter->getFtKind() == (ftKind)0x2C) {
                        ownerTaskId = fighter->m_taskId;
                        break;
                    }
                }
                Vec3f pos;
                g_Stage->getRandItemPos(&pos);
                BaseItem* item = itemManager->createBaseItem(&pos, &pos, 1.0f, (itKind)0x86, 0, -1, ownerTaskId, NULL, 0, 0xFFFF, 0, 0xFFFF, 0x14);
                if (item) {
                    unk78 = 1;
                    item->setVanishMode(false);
                }
            }
            break;
        }
        if (unk70 > 0.0f && itemManager->isItemSwitch(0x37)) {
            unk70 -= 1.0f;
            if (unk70 <= 0.0f) {
                unk70 = unk74 * (0.5f + 0.5f * randf());
                if (!itemManager->isExclusiveSpecialItem(0x37, true) && (int)itemManager->getItemNum((itKind)0x37) <= 0) {
                    Vec3f pos;
                    g_Stage->getRandItemPos(&pos);
                    g_ecMgr->setEffect((EfID)0x37, &pos);
                    itemManager->createItem(&pos, 1.0f, (itKind)0x37, 0, -1, 0, 0, 0xFFFF, 0, 0xFFFF);
                }
            }
        }
        stOperatorDropItemMelee::processBegin();
    }
}

void stOperatorDropItemEvent::startOperator() {
    unk78 = 0;
    itManager* itemManager = itManager::getInstance();
    unk74 = 0.0f;
    unk70 = unk74 * (0.5f + 0.5f * randf());
    switch (m_condition->m_meleeInitData.m_event) {
    case 0x1F:
    case 0x19:
        unk74 = 1200.0f;
        unk70 = unk74 * (0.5f + 0.5f * randf());
        break;
    case 0x20:
        unk74 = 2400.0f;
        unk70 = unk74 * (0.5f + 0.5f * randf());
        break;
    case 0x6:
        itemManager->initializeDragoonFlags(1, false);
        break;
    case 0xAF:
        if (!itemManager->isCompItemKindArchive((itKind)0x86, 0, true)) {
            itemManager->preloadAssist((itKind)0x86);
        }
        break;
    }
    stOperatorDropItemMelee::startOperator();
}

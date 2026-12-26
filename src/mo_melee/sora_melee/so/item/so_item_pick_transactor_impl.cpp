#define SO_ITEM_PICK_TRANSACTOR_IMPL_UNIT
#define SO_ITEM_INFO_BYTE_ATTACH_GROUP
#include <it/it_manager.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/item/so_item_pick_transactor_impl.h>
#include <so/so_module_accesser.h>
#include <types.h>

// The common item pick transactor of the item manage module.

// BYTES: the item's values reach the info as call arguments (evaluated right to left: size, trait, kind).
static inline void setPickableItemInfo(soItemInfo* info, itKind kind, BaseItem* item, itParam::TraitFlag trait,
                                       itParam::SizeKind size) {
    info->m_kind = kind;
    info->m_item = item;
    info->m_trait = trait;
    info->m_size = size;
    info->m_isVisible = true;
    info->m_isHoldAnim = false;
    info->m_attachGroup = 0xfe;
}

// The item the search finds, when the ground does not block the way to it, is the pickable item.
bool soItemPickTransactorImpl::check(soItemSearch* search, soItemInfo* info, soModuleAccesser* moduleAccesser) {
    int result[2];
    if (search->search(result, -1, moduleAccesser) == true) {
        BaseItem* item = itManager::getInstance()->getItemFromAreaId(result[0]);
        if (item != NULL && !moduleAccesser->getGroundModule().rayCheckTarget(item, false)) {
            setPickableItemInfo(info, (itKind)item->soGetSubKind(), item,
                                (itParam::TraitFlag)item->getParam((itValueAccesser::ParamInt)0x5bce),
                                (itParam::SizeKind)result[1]);
            return true;
        }
    }
    return false;
}

// Picks up the item the search finds among the given size, when its trait is in the mask: an item with trait 0x20 is
// held or used depending on the pick mode, one with trait 0x40 is attached, any other is held.
// HYPOTHESIS: the meaning of the trait bits and of the pick modes 0..2.
bool soItemPickTransactorImpl::pickup(soItemSearch* search, soModuleAccesser* moduleAccesser, u8 sizeKind,
                                      itParam::TraitMask mask, u32 mode, u32 index) {
    int result[2];
    if (search->search(result, 1 << sizeKind, moduleAccesser) == true) {
        BaseItem* item = itManager::getInstance()->getItemFromAreaId(result[0]);
        if (item != NULL && !moduleAccesser->getGroundModule().rayCheckTarget(item, false)) {
            u32 trait = item->getParam((itValueAccesser::ParamInt)0x5bce);
            if (trait & mask) {
                if (trait & 0x20) {
                    switch ((s32)mode) {
                    case 0:
                        if (trait & 0x2000) {
                            return moduleAccesser->getItemManageModule().haveItem(item, index, false, true);
                        }
                        return moduleAccesser->getItemManageModule().useItem(item);
                    case 1:
                        return moduleAccesser->getItemManageModule().useItem(item);
                    case 2:
                        return moduleAccesser->getItemManageModule().haveItem(item, index, false, true);
                    }
                } else if (trait & 0x40) {
                    return moduleAccesser->getItemManageModule().attachItem(item, false);
                } else {
                    return moduleAccesser->getItemManageModule().haveItem(item, index, false, true);
                }
            }
        }
    }
    return false;
}

soItemPickTransactorImpl::~soItemPickTransactorImpl() { }

// HYPOTHESIS: the two item generation sheet kinds that other units define the same way (no user in this unit).
static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);
// The pick transactor the item manage module of every fighter is built with (ft_module_builders.h).
soItemPickTransactorImpl g_soItemManageNullB;

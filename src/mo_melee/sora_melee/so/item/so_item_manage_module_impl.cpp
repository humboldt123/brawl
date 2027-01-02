#define SO_COLLISION_HIT_PRESENTER_LOOKUP
#define SO_ITEM_MANAGE_MODULE_IMPL_CTOR
#define SO_ITEM_MANAGE_MODULE_INLINE_DTOR
#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#define SO_ITEM_INFO_BYTE_ATTACH_GROUP
#define SO_ITEM_INFO_NO_PADDING
#define IT_ITEM_VISIBILITY_CALLER_TYPES
#define SO_ITEM_MANAGE_MODULE_INT_PICKUP
#define SO_LINK_EVENT_ARGS_FLAG5
#include <it/it_manager.h>
#include <it/item.h>
#include <so/item/so_item_manage_module_impl.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_value_accesser.h>
#include <so/event/so_event_system.h>
#include <so/item/so_item_manage_event_presenter.h>
#include <so/item/so_item_pick_transactor_impl.h>
#include <so/link/so_link_module.h>
#include <types.h>

extern "C" void OSReport(const char* format, ...);

// Link event 0x38 carries the facing (see BaseItem::notifyEventLink).
struct UnkLinkEvent38 : public soLinkEventArgs {
    float unk8; // 0x8
    UnkLinkEvent38(float value) : soLinkEventArgs(0x38), unk8(value) { }
};

// HYPOTHESIS: the static pair several units of this module carry (see so_sinit_pair_2BC544.cpp); its real type is unresolved.
struct SinitPair {
    s32 m_a;
    s32 m_b;
    SinitPair(s32 a, s32 b) : m_a(a), m_b(b) { }
};

SinitPair lbl_27_bss_2B88(0xFF, 0);
SinitPair lbl_27_bss_2B90(0xFF, 1);

// MATCH-ONLY: the presenter's cached lookup of this unit goes through the local list of lookupObserverListSub (the body of
// soEventPresenter::lookupObserverList); the list then takes its register before the manager.
template <>
inline bool soEventPresenter<soItemManageEventObserver>::updateObserverList(bool useAccessor) {
    if (m_manageID <= -1 || !checkManageId(useAccessor))
        return false;
    if (soEventSystem::getInstance()->getManager(m_manageID)->getObserverCapacity(m_unitID) == 0) {
        m_obsrvrList = nullptr;
        return false;
    }
    soInstanceManagerFullProperty<soItemManageEventObserver*>* result;
    lookupObserverListSub(result);
    m_obsrvrList = result;
    return result;
}

soItemManageModuleImpl::soItemManageModuleImpl(soModuleAccesser* acc, soArray<soItemInfo>* items, soArray<soItemInfo>* items2, void* itemNodeData, void* null1, void* null2) :
    soLinkEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soEventPresenter<soItemManageEventObserver>(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), 0xc, soEventPresenterLocalStore),
    m_haveItemInfoArray(items),
    m_itemNodeData(static_cast<soItemNodeData*>(itemNodeData)),
    m_attachItemInfoArray(items2),
    m_itemSearch(static_cast<soItemSearch*>(null1)),
    m_itemPickTransactor(static_cast<soItemPickTransactor*>(null2)),
    m_isSuccessPickupItem(false) {
    _0x61 = 1;
    m_moduleAccesser = acc;
    for (int i = 0; i < m_haveItemInfoArray->size(); i++) {
        soItemInfo& info = m_haveItemInfoArray->at(i);
        info.m_item = nullptr;
        info.m_kind = (itKind)-1;
        info.m_trait = (itParam::TraitFlag)0;
        info.m_size = (itParam::SizeKind)2;
        info.m_isVisible = true;
        info.m_isHoldAnim = false;
        info.m_attachGroup = itParam::Attach_Group_None;
    }
    m_attachItemInfoArray->clear();
}

soItemManageModuleImpl::~soItemManageModuleImpl() { }

void soItemManageModuleImpl::activate() {
    removeAll();
    m_pickableItemInfo.m_item = nullptr;
    m_pickableItemInfo.m_kind = (itKind)-1;
    m_pickableItemInfo.m_trait = (itParam::TraitFlag)0;
    m_pickableItemInfo.m_size = (itParam::SizeKind)2;
    m_pickableItemInfo.m_isVisible = true;
    m_pickableItemInfo.m_isHoldAnim = false;
    m_pickableItemInfo.m_attachGroup = itParam::Attach_Group_None;
    m_isSuccessPickupItem = false;
    _0x61 = 1;
    for (int i = 0; i < sizeof(_0x62) / sizeof(_0x62[0]); i++) {
        _0x62[i] = true;
    }
    m_attachItemVisibility = 1;
}

void soItemManageModuleImpl::deactivate() {
    removeAll();
}

bool soItemManageModuleImpl::isHaveItem(u32 index) const {
    return m_haveItemInfoArray->at(index).m_item != nullptr;
}

itParam::SizeKind soItemManageModuleImpl::getHaveItemSize(u32 index) const {
    return m_haveItemInfoArray->at(index).m_size;
}

itKind soItemManageModuleImpl::getHaveItemKind(u32 index) const {
    return m_haveItemInfoArray->at(index).m_kind;
}

itParam::TraitFlag soItemManageModuleImpl::getHaveItemTrait(u32 index) const {
    return m_haveItemInfoArray->at(index).m_trait;
}

itParam::HaveKind soItemManageModuleImpl::getHaveItemHoldKind(u32 index) {
    if (isHaveItem(index) == true) {
        return (itParam::HaveKind)m_haveItemInfoArray->at(index).m_item->getParam(itValueAccesser::Specialized_Param_Int_Have_Kind);
    }
    return (itParam::HaveKind)0;
}

int soItemManageModuleImpl::getHaveItemParamInt(u32 param, u32 index) const {
    return m_haveItemInfoArray->at(index).m_item->getParam((itValueAccesser::ParamInt)param);
}

float soItemManageModuleImpl::getHaveItemParamFloat(u32 param, u32 index) const {
    return m_haveItemInfoArray->at(index).m_item->getParam((itValueAccesser::ParamFloat)param);
}

void soItemManageModuleImpl::getHaveItemInfo(soItemInfo* info, u32 index) const {
    *info = m_haveItemInfoArray->at(index);
}

void soItemManageModuleImpl::getPickableItemInfo(soItemInfo* info) const {
    *info = m_pickableItemInfo;
}

void soItemManageModuleImpl::begin() {
    m_pickableItemInfo.m_item = nullptr;
    m_pickableItemInfo.m_kind = (itKind)-1;
    m_pickableItemInfo.m_trait = (itParam::TraitFlag)0;
    m_pickableItemInfo.m_size = (itParam::SizeKind)2;
    m_pickableItemInfo.m_isVisible = true;
    m_pickableItemInfo.m_isHoldAnim = false;
    m_pickableItemInfo.m_attachGroup = itParam::Attach_Group_None;
    m_isSuccessPickupItem = false;
}

void soItemManageModuleImpl::check() {
    m_itemPickTransactor->check(m_itemSearch, &m_pickableItemInfo, m_moduleAccesser);
}

bool soItemManageModuleImpl::pickupItem(int a, u32 b, u32 c, u32 index) {
    if (a != 2) {
        if (m_itemPickTransactor->pickup(m_itemSearch, m_moduleAccesser, a, b, c, index) == true) {
            m_isSuccessPickupItem = true;
            return true;
        }
    }
    return false;
}

BaseItem* soItemManageModuleImpl::getItem(int instanceId) {
    return itManager::getInstance()->getItemFromInstanceId(instanceId);
}

bool soItemManageModuleImpl::removeItem(BaseItem* item) {
    itManager::getInstance()->removeItem(item);
    return true;
}

bool soItemManageModuleImpl::haveItem(itKind kind, u32 variation, u32 index, bool a) {
    if (isHaveItem(index) == true) {
        return false;
    }
    BaseItem* item = itManager::getInstance()->createItem(kind, variation, m_moduleAccesser->m_stageObject->m_taskId);
    if (item != nullptr) {
        if (haveItem(item, index, a, true) == true) {
            return true;
        }
        removeItem(item);
    }
    return false;
}

bool soItemManageModuleImpl::createThrowItem(itKind kind, u32 variation, u32 nodeIndex, float angle, float speed, float power) {
    float lr = m_moduleAccesser->getPostureModule().getLr();
    Vec3f pos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeIndex, false);
    BaseItem* item = itManager::getInstance()->createItem(&pos, lr, kind, variation, m_moduleAccesser->m_stageObject->m_taskId);
    if (item != nullptr) {
        u32 ownerId = m_moduleAccesser->getTeamModule().getTeamOwnerId();
        if (ownerId == -1) {
            ownerId = m_moduleAccesser->m_stageObject->m_taskId;
        }
        item->setTeamOwnerTaskId(ownerId);
        Vec2f dir(speed, 0.0f);
        dir.rot(0.017453292f * angle, &dir);
        float lr2 = m_moduleAccesser->getPostureModule().getLr();
        dir.m_x *= lr2;
        Vec3f velocity(dir, 0.0f);
        item->throwAttack(lr2, &velocity, power);
        return true;
    }
    return false;
}

bool soItemManageModuleImpl::haveItem(BaseItem* item, u32 index, bool a, bool b) {
    u32 nodeIndex;
    if (item->getParam((itValueAccesser::ParamInt)23401) == 0) {
        if ((item->getParam((itValueAccesser::ParamInt)23502) & 2) != 0) {
            nodeIndex = m_itemNodeData->m_haveNNodeIndex_;
        } else {
            nodeIndex = m_itemNodeData->m_haveNNodeIndex;
        }
    } else {
        nodeIndex = m_itemNodeData->m_throwNNodeIndex;
    }
    return haveItem(nodeIndex, item, index, a, b);
}

bool soItemManageModuleImpl::haveItem(u32 nodeIndex, BaseItem* item, u32 index, bool a, bool isNotify) {
    itParam::TraitFlag trait;
    trait = (itParam::TraitFlag)item->getParam((itValueAccesser::ParamInt)23502);
    itKind kind = (itKind)item->soGetSubKind();
    // HYPOTHESIS: the observers can replace the index; the shared declaration still says bool*.
    u32 haveIndex = index;
    bool isVisible;
    s32 num;
    itParam::SizeKind size;
    if (item->isHaved() == true && !item->isSteal()) {
        return false;
    }
    if (isNotify == true) {
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
        num = list->size();
        for (s32 i = 0; i < num; i++) {
            if (!list->atIndex(i)->notifyHaveItemPreCheck(item, reinterpret_cast<int*>(&haveIndex))) {
                return false;
            }
        }
    }
    if (isHaveItem(haveIndex) == true) {
        return false;
    }
    switch (item->getParam((itValueAccesser::ParamInt)23401)) {
    case 0:
        size = (itParam::SizeKind)0;
        break;
    case 1:
        size = (itParam::SizeKind)1;
        break;
    default:
        return false;
    }
    item->have(m_moduleAccesser->m_stageObject->m_taskId, nodeIndex, -1);
    if (!item->isHaved()) {
        return false;
    }
    item->setVisibilityWhole(_0x61);
    itParam::AttachGroup attachGroup = itParam::Attach_Group_None;
    if (kind == 0xC || kind == 0x38) {
        attachGroup = itParam::Attach_Group_Body;
    }
    isVisible = _0x61;
    soItemInfo& info = m_haveItemInfoArray->at(haveIndex);
    info.m_item = item;
    info.m_kind = kind;
    info.m_trait = trait;
    info.m_size = size;
    info.m_isVisible = isVisible;
    info.m_isHoldAnim = false;
    info.m_attachGroup = attachGroup;
    if (isNotify == true) {
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
        s32 count = list->size();
        for (s32 i = 0; i < count; i++) {
            itParam::SizeKind haveSize = m_haveItemInfoArray->at(index).m_size;
            list->atIndex(i)->notifyHaveItem(haveSize, item, nodeIndex, haveIndex, a);
        }
    }
    return true;
}

bool soItemManageModuleImpl::attachItem(itKind kind, u32 variation, bool a) {
    if (isAttachItem(kind) == true) {
        return false;
    }
    BaseItem* item = itManager::getInstance()->createItem(kind, variation, m_moduleAccesser->m_stageObject->m_taskId);
    if (item != nullptr) {
        if (attachItem(item, a) == true) {
            return true;
        }
        removeItem(item);
    }
    return false;
}

bool soItemManageModuleImpl::attachItem(BaseItem* item, bool a) {
    itParam::TraitFlag trait;
    trait = (itParam::TraitFlag)item->getParam((itValueAccesser::ParamInt)23502);
    itKind kind = (itKind)item->soGetSubKind();
    if (item->isHaved() == true) {
        return false;
    }
    u32 nodeIndex = 0;
    for (u32 i = 0; i < m_itemNodeData->m_numAttachNodes; i++) {
        if (kind == m_itemNodeData->m_attachNodesData[i].m_itKind) {
            nodeIndex = m_itemNodeData->m_attachNodesData[i].m_nodeIndex;
        }
    }
    if (isAttachItem(kind) == true) {
        if ((trait.m_mask & 0x40000) != 0) {
            for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
                if (kind == m_attachItemInfoArray->at(i).m_kind) {
                    ejectAttachItem(i, true, a);
                }
            }
        } else {
            soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
            s32 num = list->size();
            for (s32 i = 0; i < num; i++) {
                list->atIndex(i)->notifyAttachItem(item, m_itemNodeData->m_haveNNodeIndex, nodeIndex, true, a);
            }
            removeItem(item);
            return false;
        }
    }
    item->have(m_moduleAccesser->m_stageObject->m_taskId, nodeIndex, -1);
    if (!item->isHaved()) {
        return false;
    }
    itParam::AttachGroup attachGroup = itParam::Attach_Group_Badge;
    if (kind == 0x44 || kind == 0x2F) {
        attachGroup = itParam::Attach_Group_Hat;
    }
    item->setVisibilityWhole(_0x62[attachGroup]);
    bool isVisible = _0x62[attachGroup];
    soItemInfo info;
    info.m_item = item;
    info.m_kind = kind;
    info.m_trait = trait;
    info.m_size = (itParam::SizeKind)0;
    info.m_isVisible = isVisible;
    info.m_isHoldAnim = false;
    info.m_attachGroup = attachGroup;
    m_attachItemInfoArray->push(info);
    soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
    s32 num = list->size();
    for (s32 i = 0; i < num; i++) {
        list->atIndex(i)->notifyAttachItem(item, m_itemNodeData->m_haveNNodeIndex, nodeIndex, false, a);
    }
    return true;
}

u32 soItemManageModuleImpl::getAttachItemCount() {
    return m_attachItemInfoArray->size();
}

void soItemManageModuleImpl::getAttachItemInfo(soItemInfo* info, u32 index) const {
    *info = m_attachItemInfoArray->at(index);
}

bool soItemManageModuleImpl::isAttachItem(itKind kind) {
    s32 count = m_attachItemInfoArray->size();
    for (s32 i = 0; i < count; i++) {
        if (kind == m_attachItemInfoArray->at(i).m_kind) {
            return true;
        }
    }
    return false;
}

// The model node an item is held by: thrown kinds use the throw node, the others one of the two hand nodes.
static inline u32 getHoldNodeIndex(BaseItem* item, soItemNodeData* const& nodeData) {
    if (item->getParam((itValueAccesser::ParamInt)23401) == 0) {
        if ((item->getParam((itValueAccesser::ParamInt)23502) & 2) != 0) {
            return nodeData->m_haveNNodeIndex_;
        }
        return nodeData->m_haveNNodeIndex;
    }
    return nodeData->m_throwNNodeIndex;
}

void soItemManageModuleImpl::throwItem(float angle, float speed, float power, u32 index) {
    if (isHaveItem(index)) {
        BaseItem* item;
        BaseItem* thrownItem;
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList(true);
        s32 num = list->size();
        for (s32 i = 0; i < num; i++) {
            // HYPOTHESIS: the observers write this result as one byte; the shared declaration still says int*.
            bool isDrop = false;
            u32 nodeIndex = getHoldNodeIndex(m_haveItemInfoArray->at(index).m_item, m_itemNodeData);
            item = m_haveItemInfoArray->at(index).m_item;
            list->atIndex(i)->notifyThrowItem(item, nodeIndex, &isDrop);
            if (isDrop == true) {
                dropItem(angle, speed, index);
                return;
            }
        }
        thrownItem = m_haveItemInfoArray->at(index).m_item;
        ejectHaveItem(index, false, false);
        float lr = m_moduleAccesser->getPostureModule().getLr();
        Vec2f dir(speed, 0.0f);
        dir.rot(0.017453292f * angle, &dir);
        dir.m_x *= lr;
        thrownItem->setVisibilityWhole(1);
        Vec3f velocity(dir, 0.0f);
        thrownItem->throwAttack(lr, &velocity, power);
    }
}

// Throws the held item from an offset (in the owner's scaled, facing space) instead of from the hand.
void soItemManageModuleImpl::throwItem(float angle, float speed, float power, Vec3f* offset, u32 index) {
    if (isHaveItem(index)) {
        BaseItem* item;
        BaseItem* thrownItem;
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList(true);
        s32 num = list->size();
        for (s32 i = 0; i < num; i++) {
            // HYPOTHESIS: the observers write this result as one byte; the shared declaration still says int*.
            bool isDrop = false;
            u32 nodeIndex = getHoldNodeIndex(m_haveItemInfoArray->at(index).m_item, m_itemNodeData);
            item = m_haveItemInfoArray->at(index).m_item;
            list->atIndex(i)->notifyThrowItem(item, nodeIndex, &isDrop);
            if (isDrop == true) {
                dropItem(angle, speed, index);
                return;
            }
        }
        thrownItem = m_haveItemInfoArray->at(index).m_item;
        ejectHaveItem(index, false, false);
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        float lr = m_moduleAccesser->getPostureModule().getLr();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        float scale = posture.getScale() * m_moduleAccesser->getModelModule().getScale();
        Vec2f dir(speed, 0.0f);
        dir.rot(0.017453292f * angle, &dir);
        float dirX;
        float posY; // MATCH-ONLY: declared before posX (float register order)
        float offsetX = scale * (offset->m_x * lr);
        dirX = dir.m_x * lr;
        float posX = pos.m_x + offsetX;
        posY = pos.m_y + offset->m_y * scale;
        dir.m_x = dirX;
        pos.m_x = posX;
        pos.m_y = posY;
        thrownItem->setVisibilityWhole(1);
        Vec3f velocity(dir, 0.0f);
        thrownItem->throwAttack(&pos, lr, &velocity, power);
    }
}

void soItemManageModuleImpl::dropItem(float angle, float speed, u32 index) {
    if (isHaveItem(index)) {
        BaseItem* item;
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
        s32 num = list->size();
        for (s32 i = 0; i < num; i++) {
            item = m_haveItemInfoArray->at(index).m_item;
            list->atIndex(i)->notifyDropItem(item);
        }
        item = m_haveItemInfoArray->at(index).m_item;
        ejectHaveItem(index, false, false);
        float lr = m_moduleAccesser->getPostureModule().getLr();
        Vec2f dir(speed, 0.0f);
        dir.rot(0.017453292f * angle, &dir);
        dir.m_x *= lr;
        item->setVisibilityWhole(1);
        Vec3f velocity(dir, 0.0f);
        item->fall(&velocity, lr);
    }
}

void soItemManageModuleImpl::warpItem(Vec3f* pos, u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->warp(pos);
    }
}

void soItemManageModuleImpl::bornItem(u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->born();
    }
}

void soItemManageModuleImpl::useItem(u32 index) {
    if (isHaveItem(index)) {
        BaseItem* item = m_haveItemInfoArray->at(index).m_item;
        ejectHaveItem(index, false, false);
        if (useItem(item) == false) {
            if (item->isHaved() == true) {
                item->setVisibilityWhole(1);
                Vec3f velocity(0.0f, 0.0f, 0.0f);
                item->fall(&velocity, m_moduleAccesser->getPostureModule().getLr());
            }
        }
    }
}

void soItemManageModuleImpl::shootItemBullet(u32 count, float speed, u32 index) {
    if (isHaveItem(index)) {
        BaseItem* item;
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
        s32 num = list->size();
        for (s32 i = 0; i < num; i++) {
            item = m_haveItemInfoArray->at(index).m_item;
            list->atIndex(i)->notifyShootBulletItem(item);
        }
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        item = m_haveItemInfoArray->at(index).m_item;
        item->shoot(count, posture.getLr(), speed);
    }
}

void soItemManageModuleImpl::shootItemBulletBlanks(u32 count, u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->shootBlanks(count);
    }
}

u32 soItemManageModuleImpl::getShootItemBullet(u32 index) {
    if (isHaveItem(index) == false) {
        return 0;
    }
    return m_haveItemInfoArray->at(index).m_item->getBullet();
}

void soItemManageModuleImpl::updateHaveItemActionInfo(u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->updateLogAttackInfo();
    }
}

void soItemManageModuleImpl::setHaveItemScaleAnim(float scale, u32 frame, u32 index) {
    if (isHaveItem(index)) {
        int param;
        switch (m_haveItemInfoArray->at(index).m_kind) {
        case 4:
            param = m_haveItemInfoArray->at(index).m_item->getParam((itValueAccesser::ParamInt)24200);
            break;
        default:
            OSReport("not swing item \n");
            return;
        }
        m_haveItemInfoArray->at(index).m_item->setScaleAnimation(scale, -1.0f, param, frame);
    }
}

void soItemManageModuleImpl::setHaveItemAction(u32 action, float value, u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->action(action, value);
    }
}

// MATCH-ONLY: the info flags are read through u8 casts; reading them as plain bool bit-fields compiles differently here.
void soItemManageModuleImpl::setHaveItemVisibility(bool isVisible, int index) {
    bool isHoldAnim;
    BaseItem* item;
    if (index == -1) {
        s32 count = m_haveItemInfoArray->size();
        for (s32 i = 0; i < count; i++) {
            setHaveItemVisibility(isVisible, i);
        }
    } else {
        if (isHaveItem(index) == true && isVisible != (bool)(u8)m_haveItemInfoArray->at(index).m_isVisible) {
            m_haveItemInfoArray->at(index).m_isVisible = isVisible;
            m_haveItemInfoArray->at(index).m_item->setVisibilityWhole(isVisible);
            soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
            s32 num = list->size();
            for (s32 i = 0; i < num; i++) {
                isHoldAnim = (u8)m_haveItemInfoArray->at(index).m_isHoldAnim;
                item = m_haveItemInfoArray->at(index).m_item;
                list->atIndex(i)->notifyVisibilityItem(item, index, isHoldAnim, isVisible);
            }
        }
        if (index == 0) {
            _0x61 = isVisible;
        }
    }
}

void soItemManageModuleImpl::setHaveItemHoldAnim(bool holdAnim, u32 index) {
    if (isHaveItem(index) == true) {
        m_haveItemInfoArray->at(index).m_isHoldAnim = holdAnim;
    }
}

void soItemManageModuleImpl::setHaveItemConstraintNode(u32 node, u32 index) {
    if (isHaveItem(index) == true) {
        m_haveItemInfoArray->at(index).m_item->setConstraintTargetNode(node);
    }
}

void soItemManageModuleImpl::resetHaveItemConstraintNode(u32 index) {
    if (isHaveItem(index) == true) {
        int haveKind = m_haveItemInfoArray->at(index).m_item->getParam((itValueAccesser::ParamInt)23401);
        int flags = m_haveItemInfoArray->at(index).m_item->getParam((itValueAccesser::ParamInt)23502);
        u32 nodeIndex;
        if (haveKind == 0) {
            if ((flags & 2) != 0) {
                nodeIndex = m_itemNodeData->m_haveNNodeIndex_;
            } else {
                nodeIndex = m_itemNodeData->m_haveNNodeIndex;
            }
        } else {
            nodeIndex = m_itemNodeData->m_throwNNodeIndex;
        }
        m_haveItemInfoArray->at(index).m_item->setConstraintTargetNode(nodeIndex);
    }
}

void soItemManageModuleImpl::eject(int taskId) {
    s32 haveCount = m_haveItemInfoArray->size();
    for (s32 i = 0; i < haveCount; i++) {
        if (m_haveItemInfoArray->at(i).m_item != nullptr) {
            if (taskId == m_haveItemInfoArray->at(i).m_item->m_taskId) {
                ejectHaveItem(i, false, true);
            }
        }
    }
    for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
        if (taskId == m_attachItemInfoArray->at(i).m_item->m_taskId) {
            ejectAttachItem(i, false, true);
        }
    }
}

void soItemManageModuleImpl::ejectHaveItem(u32 index, bool isRemove, bool a) {
    if (isHaveItem(index)) {
        BaseItem* item = m_haveItemInfoArray->at(index).m_item;
        soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
        s32 num = list->size();
        for (s32 i = 0; i < num; i++) {
            list->atIndex(i)->notifyEjectItem(item, index, a);
        }
        soItemInfo& info = m_haveItemInfoArray->at(index);
        info.m_item = nullptr;
        info.m_kind = (itKind)-1;
        info.m_trait = (itParam::TraitFlag)0;
        info.m_size = (itParam::SizeKind)2;
        info.m_isVisible = true;
        info.m_isHoldAnim = false;
        info.m_attachGroup = itParam::Attach_Group_None;
        if (isRemove == true) {
            removeItem(item);
        }
    }
}

void soItemManageModuleImpl::setAttachItemVisibility(bool isVisible, itParam::AttachGroup group) {
    if (group == itParam::Attach_Group_All) {
        for (u32 i = 0; i < 3; i++) {
            setAttachItemVisibility(isVisible, (itParam::AttachGroup)i);
        }
    } else if (isVisible != _0x62[group]) {
        if (group == itParam::Attach_Group_Body) {
            soLinkEventArgs args(0x37);
            args.unk5 = isVisible;
            m_moduleAccesser->getLinkModule().sendEventNodes(-1, args, 0);
        } else {
            s32 num = m_attachItemInfoArray->size();
            for (s32 i = 0; i < num; i++) {
                soItemInfo& info = m_attachItemInfoArray->at(i);
                const soItemInfo& constInfo = info; // MATCH-ONLY: the flags are read again after the test.
                if (group == constInfo.m_attachGroup && isVisible != (bool)(u8)constInfo.m_isVisible) {
                    info.m_isVisible = isVisible;
                    info.m_item->setVisibilityWhole(isVisible);
                }
            }
        }
        _0x62[group] = isVisible;
    }
}

void soItemManageModuleImpl::ejectAttachItem(u32 index, bool isRemove, bool a) {
    BaseItem* item = m_attachItemInfoArray->at(index).m_item;
    soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
    s32 num = list->size();
    for (s32 i = 0; i < num; i++) {
        list->atIndex(i)->notifyEjectAttachItem(item, index, a);
    }
    m_attachItemInfoArray->erase(index);
    if (isRemove == true) {
        removeItem(item);
    }
}

void soItemManageModuleImpl::ejectAttach(itKind kind, bool a, bool b) {
    for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
        if (kind == m_attachItemInfoArray->at(i).m_kind) {
            ejectAttachItem(i, a, b);
        }
    }
}

void soItemManageModuleImpl::dropAttach(itKind kind, float angle, float speed) {
    BaseItem* item;
    for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
        if (kind == m_attachItemInfoArray->at(i).m_kind) {
            item = m_attachItemInfoArray->at(i).m_item;
            float lr = m_moduleAccesser->getPostureModule().getLr();
            Vec2f dir(speed, 0.0f);
            dir.rot(0.017453292f * angle, &dir);
            ejectAttachItem(i, false, false);
            Vec3f velocity(dir.m_x * lr, dir.m_y, 0.0f);
            item->fall(&velocity, lr);
        }
    }
}

void soItemManageModuleImpl::dropAttachGroup(itParam::AttachGroup group, float angle, float speed) {
    if (group == itParam::Attach_Group_All) {
        for (u32 i = 0; i < 3; i++) {
            dropAttachGroup((itParam::AttachGroup)i, angle, speed);
        }
    } else if (group == itParam::Attach_Group_Body) {
        UnkLinkEvent38 args(m_moduleAccesser->getPostureModule().getLr());
        m_moduleAccesser->getLinkModule().sendEventNodes(-1, args, 0);
        if (isHaveItem(0) == true && m_haveItemInfoArray->at(0).m_attachGroup == itParam::Attach_Group_Body) {
            dropItem(90.0f, 0.0f, 0);
        }
    } else {
        for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
            if (group == m_attachItemInfoArray->at(i).m_attachGroup) {
                BaseItem* item = m_attachItemInfoArray->at(i).m_item;
                float lr = m_moduleAccesser->getPostureModule().getLr();
                Vec2f dir(speed, 0.0f);
                dir.rot(0.017453292f * angle, &dir);
                ejectAttachItem(i, false, false);
                Vec3f velocity(dir.m_x * lr, dir.m_y, 0.0f);
                item->fall(&velocity, lr);
            }
        }
    }
}

void soItemManageModuleImpl::scaleAttach(itKind kind, float scale) {
    for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
        if (kind == m_attachItemInfoArray->at(i).m_kind) {
            scaleItem(m_attachItemInfoArray->at(i).m_item, scale);
        }
    }
}

void soItemManageModuleImpl::scaleItem(BaseItem* item, float scale) {
    item->setScaleAnimation(scale, scale, item->getParam((itValueAccesser::ParamInt)23500), 1);
}

void soItemManageModuleImpl::setHaveItemTeam(int team, u32 index) {
    if (isHaveItem(index)) {
        m_haveItemInfoArray->at(index).m_item->setTeam(team);
    }
}

void soItemManageModuleImpl::removeItem(u32 index) {
    ejectHaveItem(index, true, true);
}

void soItemManageModuleImpl::removeAll() {
    s32 haveCount = m_haveItemInfoArray->size();
    for (s32 i = 0; i < haveCount; i++) {
        ejectHaveItem(i, true, true);
    }
    for (s32 i = m_attachItemInfoArray->size() - 1; i >= 0; i--) {
        ejectAttachItem(i, true, true);
    }
    m_attachItemInfoArray->clear();
}

bool soItemManageModuleImpl::useItem(BaseItem* item) {
    bool isRemoved = false;
    soInstanceManagerFullProperty<soItemManageEventObserver*>* list = getObserverList();
    s32 num = list->size();
    for (s32 i = 0; i < num; i++) {
        if (!list->atIndex(i)->notifyUseItem(item, m_itemNodeData->m_haveNNodeIndex, &isRemoved)) {
            return false;
        }
    }
    if (!isRemoved) {
        removeItem(item);
    }
    return true;
}

void soItemManageModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    setHaveItemVisibility(true, -1);
    setAttachItemVisibility(true, itParam::Attach_Group_All);
}

void soItemManageModuleImpl::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    if (unk4 == 3) {
        if (stageObject->soGetKind() == StageObject_Item) {
            switch (eventInfo->m_eventKind) {
            case 60:
                eject(stageObject->m_taskId);
                break;
            }
        }
    }
}

bool soItemManageModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x12) {
        return false;
    }
    float value3;
    float value2;
    float value1;
    switch (acmd->getType()) {
    case 0: {
        acCmdArg kindArg;
        if (!acmd->getArg(&kindArg, 0)) {
            return true;
        }
        int argNum = acmd->getArgList().size();
        u32 index = 0;
        u32 unk = 0;
        int kind;
        u32 variation = -1;
        if (kindArg.getArgType() == 0) {
            kind = kindArg.getIntData();
        } else if (kindArg.getArgType() == 5) {
            kind = soValueAccesser::getValueInt(moduleAccesser, kindArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            index = arg.getIntData();
            if (argNum > 2) {
                acCmdArg arg;
                if (!acmd->getArg(&arg, 2)) {
                    return true;
                }
                if (arg.getArgType() == 0) {
                    variation = arg.getIntData();
                } else {
                    return true;
                }
                if (argNum > 3) {
                    acCmdArg arg;
                    if (!acmd->getArg(&arg, 3)) {
                        return true;
                    }
                    unk = arg.getIntData();
                }
            }
        }
        pickupItem(kind, variation, unk, index);
        return true;
    }
    case 1: {
        u32 index = 0;
        acCmdArg angleArg;
        if (!acmd->getArg(&angleArg, 0)) {
            return true;
        }
        if (angleArg.getArgType() == 1) {
            value1 = angleArg.getFloatData();
        } else if (angleArg.getArgType() == 5) {
            value1 = soValueAccesser::getValueFloat(moduleAccesser, angleArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acCmdArg speedArg;
        if (!acmd->getArg(&speedArg, 1)) {
            return true;
        }
        if (speedArg.getArgType() == 1) {
            value2 = speedArg.getFloatData();
        } else if (speedArg.getArgType() == 5) {
            value2 = soValueAccesser::getValueFloat(moduleAccesser, speedArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        value3 = 1.0f;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 2) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 2)) {
                return true;
            }
            if (arg.getArgType() == 1) {
                value3 = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value3 = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            argNum = acmd->getArgList().size();
            if (argNum > 3) {
                acCmdArg arg;
                if (!acmd->getArg(&arg, 3)) {
                    return true;
                }
                index = arg.getIntData();
            }
        }
        throwItem(value1, value2, value3, index);
        return true;
    }
    case 14: {
        Vec3f pos(0.0f, 0.0f, 0.0f);
        u32 index = 0;
        acCmdArg xArg;
        if (!acmd->getArg(&xArg, 0)) {
            return true;
        }
        if (xArg.getArgType() == 1) {
            pos.m_x = xArg.getFloatData();
        } else {
            return true;
        }
        acCmdArg yArg;
        if (!acmd->getArg(&yArg, 1)) {
            return true;
        }
        if (yArg.getArgType() == 1) {
            pos.m_y = yArg.getFloatData();
        } else {
            return true;
        }
        acCmdArg angleArg;
        if (!acmd->getArg(&angleArg, 2)) {
            return true;
        }
        if (angleArg.getArgType() == 1) {
            value2 = angleArg.getFloatData();
        } else if (angleArg.getArgType() == 5) {
            value2 = soValueAccesser::getValueFloat(moduleAccesser, angleArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acCmdArg speedArg;
        if (!acmd->getArg(&speedArg, 3)) {
            return true;
        }
        if (speedArg.getArgType() == 1) {
            value1 = speedArg.getFloatData();
        } else if (speedArg.getArgType() == 5) {
            value1 = soValueAccesser::getValueFloat(moduleAccesser, speedArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        value3 = 1.0f;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 4) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 4)) {
                return true;
            }
            if (arg.getArgType() == 1) {
                value3 = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value3 = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            argNum = acmd->getArgList().size();
            if (argNum > 5) {
                acCmdArg arg;
                if (!acmd->getArg(&arg, 5)) {
                    return true;
                }
                index = arg.getIntData();
            }
        }
        throwItem(value2, value1, value3, &pos, index);
        return true;
    }
    case 2: {
        float angle = 90.0f;
        float speed = 0.0f;
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 0) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) {
                return true;
            }
            if (arg.getArgType() == 1) {
                angle = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                angle = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            argNum = acmd->getArgList().size();
            if (argNum > 1) {
                acCmdArg arg;
                if (!acmd->getArg(&arg, 1)) {
                    return true;
                }
                if (arg.getArgType() == 1) {
                    speed = arg.getFloatData();
                } else if (arg.getArgType() == 5) {
                    speed = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
                } else {
                    return true;
                }
                argNum = acmd->getArgList().size();
                if (argNum > 2) {
                    acCmdArg arg;
                    if (!acmd->getArg(&arg, 2)) {
                        return true;
                    }
                    index = arg.getIntData();
                }
            }
        }
        dropItem(angle, speed, index);
        return true;
    }
    case 3: {
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 0) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) {
                return true;
            }
            index = arg.getIntData();
        }
        useItem(index);
        return true;
    }
    case 4: {
        acCmdArg nodeArg;
        if (!acmd->getArg(&nodeArg, 0)) {
            return true;
        }
        int unk;
        if (nodeArg.getArgType() == 0) {
            unk = nodeArg.getIntData();
        } else if (nodeArg.getArgType() == 5) {
            unk = soValueAccesser::getValueInt(moduleAccesser, nodeArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acCmdArg scaleArg;
        if (!acmd->getArg(&scaleArg, 1)) {
            return true;
        }
        if (scaleArg.getArgType() == 1) {
            value3 = scaleArg.getFloatData();
        } else if (scaleArg.getArgType() == 5) {
            value3 = soValueAccesser::getValueFloat(moduleAccesser, scaleArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 2) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 2)) {
                return true;
            }
            index = arg.getIntData();
        }
        setHaveItemScaleAnim(value3, unk, index);
        return true;
    }
    case 5: {
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 0) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) {
                return true;
            }
            index = arg.getIntData();
        }
        shootItemBullet(0, 0.0f, index);
        return true;
    }
    case 6: {
        int count;
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum < 1) {
            return true;
        }
        acCmdArg countArg;
        if (!acmd->getArg(&countArg, 0)) {
            return true;
        }
        if (countArg.getArgType() == 0) {
            count = countArg.getIntData();
        } else if (countArg.getArgType() == 5) {
            count = soValueAccesser::getValueInt(moduleAccesser, countArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        argNum = acmd->getArgList().size();
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            index = arg.getIntData();
        }
        shootItemBullet(count, 0.0f, index);
        return true;
    }
    case 7: {
        u32 index = 0;
        acCmdArg speedArg;
        if (!acmd->getArg(&speedArg, 0)) {
            return true;
        }
        if (speedArg.getArgType() == 1) {
            value3 = speedArg.getIntData();
        } else if (speedArg.getArgType() == 5) {
            value3 = soValueAccesser::getValueFloat(moduleAccesser, speedArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        s32 argNum = acmd->getArgList().size();
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            index = arg.getIntData();
        }
        shootItemBullet(0, value3, index);
        return true;
    }
    case 8: {
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        acCmdArg kindArg = acGetCmdArg(argList, 0);
        int kind;
        if (kindArg.getArgType() == 5) {
            kind = soValueAccesser::getValueInt(moduleAccesser, kindArg.getValueIndexData(), 0);
        } else {
            kind = kindArg.getIntData();
        }
        u32 variation = 0;
        if (static_cast<const soArrayFixed<const acCmdArgConv>&>(argList).size() >= 2) {
            acCmdArg variationArg = acGetCmdArg(argList, 1);
            if (variationArg.getArgType() == 5) {
                variation = soValueAccesser::getValueInt(moduleAccesser, variationArg.getValueIndexData(), 0);
            } else {
                variation = kindArg.getIntData();
            }
        }
        haveItem((itKind)kind, variation, 0, false);
        return true;
    }
    case 9: {
        acCmdArg visibilityArg;
        if (acmd->getArg(&visibilityArg, 0) == true) {
            if (visibilityArg.getArgType() != 3) {
                return true;
            }
        } else {
            return true;
        }
        int index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            index = arg.getIntData();
        }
        setHaveItemVisibility(visibilityArg.getBoolData(), index);
        return true;
    }
    case 15: {
        acCmdArg visibilityArg;
        if (acmd->getArg(&visibilityArg, 0) == true) {
            if (visibilityArg.getArgType() != 3) {
                return true;
            }
        } else {
            return true;
        }
        setAttachItemVisibility(visibilityArg.getBoolData(), itParam::Attach_Group_All);
        return true;
    }
    case 16: {
        acCmdArg visibilityArg;
        if (acmd->getArg(&visibilityArg, 0) == true) {
            if (visibilityArg.getArgType() != 3) {
                return true;
            }
        } else {
            return true;
        }
        acCmdArg groupArg;
        if (!acmd->getArg(&groupArg, 1)) {
            return true;
        }
        setAttachItemVisibility(visibilityArg.getBoolData(), (itParam::AttachGroup)(u8)groupArg.getIntData());
        return true;
    }
    case 17: {
        u8 group = 0xFF;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 0) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) {
                return true;
            }
            group = arg.getIntData();
        }
        dropAttachGroup((itParam::AttachGroup)group, 90.0f, 0.0f);
        return true;
    }
    case 10:
        removeAll();
        return true;
    case 11: {
        acCmdArg nodeArg;
        if (!acmd->getArg(&nodeArg, 0)) {
            return true;
        }
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            index = arg.getIntData();
        }
        setHaveItemConstraintNode(nodeArg.getIntData(), index);
        return true;
    }
    case 12: {
        acCmdArg actionArg;
        if (!acmd->getArg(&actionArg, 0)) {
            return true;
        }
        int action;
        if (actionArg.getArgType() == 0) {
            action = actionArg.getIntData();
        } else if (actionArg.getArgType() == 5) {
            action = soValueAccesser::getValueInt(moduleAccesser, actionArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        float value = 1.0f;
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 1) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 1)) {
                return true;
            }
            if (arg.getArgType() == 1) {
                value = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            argNum = acmd->getArgList().size();
            if (argNum > 2) {
                acCmdArg arg;
                if (!acmd->getArg(&arg, 2)) {
                    return true;
                }
                index = arg.getIntData();
            }
        }
        setHaveItemAction(action, value, index);
        return true;
    }
    case 13: {
        u32 index = 0;
        s32 argNum = acmd->getArgList().size();
        if (argNum > 0) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) {
                return true;
            }
            index = arg.getIntData();
        }
        bornItem(index);
        return true;
    }
    default:
        return false;
    }
}

bool soItemManageModuleImpl::isObserv(char kind) {
    return kind == 31;
}

bool soItemManageModuleImpl::getAttachItemVisibility() {
    return m_attachItemVisibility;
}

itParam::TraitFlag soItemManageModuleImpl::getPickableItemTrait() {
    return m_pickableItemInfo.m_trait;
}

itKind soItemManageModuleImpl::getPickableItemKind() {
    return m_pickableItemInfo.m_kind;
}

itParam::SizeKind soItemManageModuleImpl::getPickableItemSize() {
    return m_pickableItemInfo.m_size;
}

bool soItemManageModuleImpl::isSuccessPickupItem() {
    return m_isSuccessPickupItem;
}

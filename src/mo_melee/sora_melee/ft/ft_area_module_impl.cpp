#define SO_AREA_ENVIROMENT_ELEMENT_CHECKER_IMPL_CT
#include <types.h>
#include <ft/fighter.h>
#include <ft/ft_area_module_impl.h>
#include <ft/ft_area_gimmick_term.h>
#include <ft/ft_manager.h>
#include <em/em_manager.h>
#include <gf/gf_task_scheduler.h>
#include <it/it_manager.h>
#include <so/so_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_module_hyp.h>
#include <st/st_area_manager.h>
#include <st/st_trigger_observe.h>
#include <wn/weapon.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {

} // extern "C"

ftAreaModuleImpl::ftAreaModuleImpl(soModuleAccesser* acc, u8 category, void* instances,
                                   void* contactLogs, void* checker, void* winds,
                                   soEventObserverRegistrationDesc* regDesc, int unk8)
    : soAreaModuleImpl(acc, category, static_cast<soArray<soAreaInstance>*>(instances),
                       static_cast<soArray<soAreaContactLog>*>(contactLogs),
                       static_cast<soAreaEnviromentElementChecker*>(checker),
                       static_cast<soArray<soAreaWind>*>(winds), regDesc, unk8),
      m_envChecker() {
}

void ftAreaModuleImpl::activate(int ownerId) {
    soAreaModuleImpl::activate(ownerId);
    GXColor color;
    color.r = 0x40; color.g = 0x80; color.b = 0xC0; color.a = 0x80;
    setAreaDbgColor(1, color);
    setAreaDbgColor(2, color);
    color.r = 0xFF; color.g = 0x80; color.b = 0x00; color.a = 0x40;
    setAreaDbgColor(4, color);
    setAreaDbgColor(5, color);
    color.r = 0x40; color.g = 0xD0; color.b = 0x40; color.a = 0x10;
    setAreaDbgColor(6, color);
    setAreaDbgColor(7, color);
}

void ftAreaModuleImpl::update() {
    soAreaModuleImpl::update();
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000008);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000007);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000005);
}

void ftAreaModuleImpl::setAreaData(soSet<soAreaData>* areas) {
    if (areas->m_size != 0) {
        if (areas->m_size > 1) {
            float* values = static_cast<float*>(soValueAccesser::getConstantIndefinite(m_moduleAccesser, 0xA7FD, 0));
            soAreaData* area = &areas->m_elements[1];
            area->m_offsetPos.m_y = values[0];
            area->m_range.m_x = values[1];
            area->m_range.m_y = values[2];
            area = &areas->m_elements[2];
            area->m_range.m_x = values[3];
            area->m_range.m_y = values[4];
        }
        if (areas->m_size > 4) {
            float* values = static_cast<float*>(soValueAccesser::getConstantIndefinite(m_moduleAccesser, 0xA7FF, 0));
            soAreaData* area = &areas->m_elements[4];
            area->m_offsetPos.m_y = values[0];
            area->m_range.m_x = values[1];
            area->m_range.m_y = values[2];
        }
        if (areas->m_size > 6) {
            float* values = static_cast<float*>(soValueAccesser::getConstantIndefinite(m_moduleAccesser, 0xA7FE, 0));
            soAreaData* area = &areas->m_elements[6];
            area->m_offsetPos.m_x = values[0];
            area->m_offsetPos.m_y = values[1];
            area->m_range.m_x = values[2];
            area->m_range.m_y = values[3];
            area = &areas->m_elements[7];
            area->m_offsetPos.m_x = values[4];
            area->m_offsetPos.m_y = values[5];
            area->m_range.m_x = values[6];
            area->m_range.m_y = values[7];
        }
    }
}

// One gimmick the fighter touches, with the term (ftAreaGimmickTerm::getTerm) that handles it.
// HYPOTHESIS: field names (the type name comes from the map).
struct ftAreaModuleImpl::GimmickTermInfo {
    ftAreaGimmickTermParam m_param;
    ftAreaGimmickTermParam2 m_contact; // the soAreaContactLog
    bool m_isContinue; // the lower priorities are still tried after this term
    u16 m_term;
};

// Fills the gimmick description of an area (st_area_manager.cpp).
extern "C" void fn_27_22B4C8(stAreaManager* manager, u32 areaId, ftAreaGimmickTermParam* param);

// HYPOTHESIS: the abnormal module's slots after the ones of so_module_hyp.h; the two kinds are set by weapon 0x74.
struct ftAbnormalModuleSlots : public soHyp::soAbnormalModuleHyp {
    virtual void unk20();
    virtual void unk24();
    virtual bool isAbnormal(int kind);
    virtual void setAbnormal(int kind, int index, int unk, void* param);
    virtual void clearAbnormal(int kind, int unk);
};

// HYPOTHESIS: the abnormal states the contacts of this frame ask for.
struct ftAreaAbnormalParam {
    void* m_param;
    int m_index;
    ftAreaAbnormalParam() : m_param(NULL) { }
};

// Runs the first term that applies; true when the search ends there.
inline bool ftAreaModuleImpl::processGimmickTerm(soArrayFixed<GimmickTermInfo>& list) {
    int count = list.size();
    GimmickTermInfo* info;
    for (int i = 0; i < count; i++) {
        info = &list.at(i);
        ftAreaGimmickTerm* term = ftAreaGimmickTerm::getTerm(info->m_term);
        if (term->isTerm(m_moduleAccesser, &info->m_param, &info->m_contact) == true) {
            term->term(m_moduleAccesser, &info->m_param, &info->m_contact);
            if (info->m_isContinue == false) {
                return true;
            }
        }
    }
    return false;
}

// Sorts the contacts of this frame by the category of the other object, then handles the fighters, enemies, items,
// weapons and stage gimmicks the fighter touches.
void ftAreaModuleImpl::check() {
    int contactCount = getContactLogCount();
    if (contactCount > 0) {
        soArrayVector<GimmickTermInfo, 32> gimmicks[4];
        soArrayVector<s32, 32> contacts[5];
        ftAreaAbnormalParam abnormals[2];
        for (s32 i = 0; i < contactCount; i++) {
            soAreaContactLog* contact = getContactLog(i);
            contacts[contact->m_category].push(i);
        }

        int fighterCount = contacts[0].size();
        if (fighterCount > 0) {
            for (int i = 0; i < fighterCount; i++) {
                soAreaContactLog* contact = getContactLog(contacts[0].at(i));
                switch (contact->m_area) {
                case 1: {
                    int instanceIndex;
                    int entryId = g_ftManager->getEntryIdFromAreaId(contact->m_areaId, &instanceIndex);
                    if (entryId != -1) {
                        Fighter& self = dynamic_cast<Fighter&>(*m_moduleAccesser->m_stageObject);
                        Fighter* other = g_ftManager->getFighter(entryId, instanceIndex);
                        bool isOpponent = true;
                        if (self.m_entryId == other->m_entryId) {
                            isOpponent = false;
                        } else if (g_ftManager->m_mode != 0 || static_cast<bool>(g_ftManager->m_isTeams) == true) {
                            if (soExternalValueAccesser::getTeamNo(&self) == soExternalValueAccesser::getTeamNo(other)) {
                                isOpponent = false;
                            }
                        }
                        if (isOpponent == true) {
                            m_moduleAccesser->getWorkManageModule().setInt(other->m_taskId, 0x10000007);
                            m_moduleAccesser->getWorkManageModule().setInt(other->m_taskCategory, 0x10000008);
                            if (contact->unkD == 3) {
                                m_moduleAccesser->getWorkManageModule().onFlag(0x12000005);
                            }
                        }
                    }
                    break;
                }
                }
            }
        }

        int enemyCount = contacts[1].size();
        if (enemyCount > 0) {
            for (int i = 0; i < enemyCount; i++) {
                soAreaContactLog* contact = getContactLog(contacts[1].at(i));
                switch (contact->m_area) {
                case 1: {
                    int createId = emManager::getInstance()->getCreateIdFromAreaId(contact->m_areaId);
                    Enemy* enemy = emManager::getInstance()->getEnemyPtrFromId(createId);
                    m_moduleAccesser->getWorkManageModule().setInt(enemy->m_taskId, 0x10000007);
                    m_moduleAccesser->getWorkManageModule().setInt(enemy->m_taskCategory, 0x10000008);
                    m_moduleAccesser->getWorkManageModule().onFlag(0x12000005);
                    break;
                }
                }
            }
        }

        int itemCount = contacts[3].size();
        if (itemCount > 0) {
            for (int i = 0; i < itemCount; i++) {
                soAreaContactLog* contact = getContactLog(contacts[3].at(i));
                switch (contact->m_area) {
                case 1: {
                    BaseItem* item = itManager::getInstance()->getItemFromAreaId(contact->m_areaId);
                    if (item != NULL) {
                        switch (item->soGetSubKind()) {
                        case 0x39: {
                            GimmickTermInfo info;
                            info.m_isContinue = false;
                            info.m_contact = reinterpret_cast<const ftAreaGimmickTermParam2&>(*contact);
                            info.m_term = 7;
                            info.m_param.m_8 = item->getArticleEventManageId();
                            gimmicks[0].push(info);
                            break;
                        }
                        case 0x1c:
                        case 0x51:
                        case 0x52: {
                            m_moduleAccesser->getWorkManageModule().setInt(item->m_taskId, 0x10000007);
                            m_moduleAccesser->getWorkManageModule().setInt(item->m_taskCategory, 0x10000008);
                            m_moduleAccesser->getWorkManageModule().onFlag(0x12000005);
                            GimmickTermInfo info;
                            info.m_isContinue = false;
                            info.m_contact = reinterpret_cast<const ftAreaGimmickTermParam2&>(*contact);
                            info.m_term = 11;
                            gimmicks[0].push(info);
                            break;
                        }
                        }
                    }
                    break;
                }
                }
            }
        }

        int weaponCount = contacts[4].size();
        if (weaponCount > 0) {
            for (int i = 0; i < weaponCount; i++) {
                soAreaContactLog* contact = getContactLog(contacts[4].at(i));
                switch (contact->unkD) {
                case 0x1e: {
                    int teamNo = m_moduleAccesser->getTeamModule().getTeam()->getNo();
                    u32 taskId = contact->unk8;
                    if (taskId != 0xffffffff) {
                        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(0xc), taskId);
                        if (task != NULL) {
                            Weapon* weapon = dynamic_cast<Weapon*>(task);
                            if (teamNo != soExternalValueAccesser::getTeamNo(weapon)) {
                                switch (weapon->soGetSubKind()) {
                                case 0x74:
                                    abnormals[0].m_index = abnormals[1].m_index = 0;
                                    abnormals[0].m_param = soExternalValueAccesser::getConstantIndefinite(weapon, 0xabe0, 0);
                                    abnormals[1].m_param = soExternalValueAccesser::getConstantIndefinite(weapon, 0xabe1, 0);
                                    break;
                                }
                            }
                        }
                    }
                    break;
                }
                case 0x1f:
                    if (contact->m_area == 1) {
                        Weapon* weapon = dynamic_cast<Weapon*>(
                            gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(0xc), contact->unk8));
                        if (weapon != NULL) {
                            switch (weapon->soGetSubKind()) {
                            case 0x70: {
                                GimmickTermInfo info;
                                info.m_isContinue = false;
                                info.m_contact = reinterpret_cast<const ftAreaGimmickTermParam2&>(*contact);
                                info.m_term = 7;
                                info.m_param.m_8 = weapon->getArticleEventManageId();
                                gimmicks[0].push(info);
                                break;
                            }
                            }
                        }
                    }
                    break;
                }
            }
        }

        ftAbnormalModuleSlots* abnormalModule =
            static_cast<ftAbnormalModuleSlots*>(m_moduleAccesser->m_enumerationStart->m_abnormalModule);
        ftAreaAbnormalParam* abnormal = abnormals;
        for (int i = 0; i < 2; i++, abnormal++) {
            if (abnormal->m_param != NULL) {
                abnormalModule->setAbnormal(i, abnormal->m_index, 0, abnormal->m_param);
            } else if (abnormalModule->isAbnormal(i) == true) {
                abnormalModule->clearAbnormal(i, 0);
            }
        }

        int gimmickCount = contacts[2].size();
        if (gimmickCount > 0) {
            for (int i = 0; i < gimmickCount; i++) {
                soAreaContactLog* contact = getContactLog(contacts[2].at(i));
                GimmickTermInfo info;
                fn_27_22B4C8(stAreaManager::getInstance(), contact->m_areaId, &info.m_param);
                info.m_isContinue = false;
                info.m_term = 0;
                info.m_contact = reinterpret_cast<const ftAreaGimmickTermParam2&>(*contact);
                switch (info.m_param.m_gimmickClass) {
                case 0:
                    switch (info.m_param.m_2) {
                    case 0x14:
                        info.m_term = 2;
                        break;
                    }
                    break;
                case 1:
                    switch (info.m_param.m_2) {
                    case Gimmick::Area_HitPoint_Effect:
                        info.m_term = 12;
                        info.m_isContinue = true;
                        break;
                    case Gimmick::Area_Yuka:
                    case Gimmick::Area_Pow:
                        info.m_term = 13;
                        info.m_isContinue = true;
                        break;
                    case Gimmick::Area_Water:
                    default:
                        info.m_term = 14;
                        info.m_isContinue = true;
                        break;
                    }
                    break;
                case 2:
                    switch (info.m_param.m_2) {
                    case Gimmick::Area_Barrel_Natural:
                    case Gimmick::Area_Barrel_Path:
                    case Gimmick::Area_Barrel_Natural_Auto:
                    case Gimmick::Area_Barrel_Path_Auto:
                        info.m_term = 3;
                        break;
                    case Gimmick::Area_Catapult:
                        info.m_term = 4;
                        break;
                    case Gimmick::Area_Door:
                    case Gimmick::Area_Door_Air:
                    case Gimmick::Area_Door_Auto:
                        info.m_term = 1;
                        break;
                    case Gimmick::Area_Ladder:
                        if (contact->m_area == 4) {
                            info.m_term = 5;
                        } else {
                            info.m_term = 6;
                        }
                        break;
                    case Gimmick::Area_Spring:
                        info.m_term = 7;
                        break;
                    case Gimmick::Area_Truck:
                        info.m_term = 8;
                        break;
                    case Gimmick::Area_Elevator:
                        info.m_term = 9;
                        break;
                    case Gimmick::Area_Peripheral_Lock:
                        info.m_term = 10;
                        break;
                    }
                    break;
                case 3:
                    info.m_term = 15;
                    info.m_isContinue = true;
                    break;
                }
                if (info.m_term != 0) {
                    gimmicks[info.m_param.m_priority].push(info);
                }
            }
        }

        for (int i = 0; i < 4; i++) {
            if (gimmicks[i].size() > 0) {
                if (processGimmickTerm(gimmicks[i]) == true) {
                    break;
                }
            }
        }
    } else {
        ftAbnormalModuleSlots* abnormalModule =
            static_cast<ftAbnormalModuleSlots*>(m_moduleAccesser->m_enumerationStart->m_abnormalModule);
        for (int i = 0; i < 2; i++) {
            abnormalModule->clearAbnormal(i, 0);
        }
    }
    soAreaModuleImpl::check();
}

// TODO: clean up, give variables real names
namespace jj_14E050 {
extern "C" {
void* __dt__34soAreaEnviromentElementCheckerImplFv(void*, short);
void* __dt__16soAreaModuleImplFv(void*, short);
void __dl__FPv(void*);
}

extern "C" void* __dt__16ftAreaModuleImplFv(void* p, short memberDeleting) {
    if (p) {
        __dt__34soAreaEnviromentElementCheckerImplFv((char*)p + 0x4c, -1);
        __dt__16soAreaModuleImplFv(p, 0);
        if (memberDeleting > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_14F050 {
extern "C" u32 soGetSubKind__6WeaponFv(void* self) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xb8);
}
}


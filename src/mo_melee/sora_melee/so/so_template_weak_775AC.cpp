#define SO_TEMPLATE_WEAK_775AC
#define SO_NULLABLE_INTERFACE_BASE
#define SO_ANIM_CMD_MODULE_IMPL_UNIT
#define SO_ANIM_CMD_MODULE_IMPL_CARVED
#define SO_VALUE_ACCESSER_8B574
#define MT_VEC3F_LENGTH_SQ_PLAIN
#define MT_VEC3F_SUB_FRESH_REGS
#define SO_TARGET_SEARCH_MODULE_IMPL
#include <em/term/em_general_term_decide_module_impl.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <so/area/so_area_enviroment_element_checker_impl.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/capture/so_capture_module.h>
#include <so/catch/so_catch_module.h>
#include <so/controller/so_controller_impl.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/null/so_target_search_module_null.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/territory/so_territory_module_impl.h>
#include <so/transition/so_transition_module_impl.h>
#include <so/turn/so_turn_module.h>
#include <types.h>

int soTransitionTerm::checkEstablish(soModuleAccesser* accesserIn, u32* returnWord, void* generalTermCache) {
    soGeneralTermDecideModule* module =
        static_cast<soGeneralTermDecideModule*>(accesserIn->m_enumerationStart->m_generalTermDecideModule);
    s16 idx = m_generalTermIndex;
    while (idx >= 0) {
        u32 word = 0;
        if (!module->checkEstablish(&g_soGeneralTermManager.m_generalTerms[idx], accesserIn, &word,
                                    static_cast<soGeneralTermCache*>(generalTermCache))) {
            return 0;
        }
        *returnWord |= word;
        idx = g_soGeneralTermManager.m_indices[idx];
    }
    return 1;
}

// NEAR: r9/r10 are swapped and the target re-extends the new index; an inlined allocation member of soGeneralTermManager
// gives the target code, but its name is not in any map.
inline bool soGeneralTermManager::isValidIndex(s16 index) const {
    return index >= 0 && index < m_numGeneralTerms;
}

// Takes a free entry and appends it to the list that starts at listIndex (negative: a new list).
inline s16 soGeneralTermManager::allocate(s16 listIndex) {
    s16 index = m_freeIndex;
    if (index <= -1) {
        return -1;
    }
    s16* link = &m_indices[index];
    m_freeIndex = *link;
    *link = -2;
    if (listIndex >= 0) {
        while (true) {
            s16 next = m_indices[listIndex];
            if (next < 0) {
                m_indices[listIndex] = index;
                break;
            }
            listIndex = next;
        }
    }
    return index;
}

inline void soGeneralTermManager::release(s16 index) {
    if (isValidIndex(index)) {
        m_indices[index] = m_freeIndex;
        m_freeIndex = index;
    }
}

void soTransitionTerm::addGeneralTerm(soGeneralTerm* termIn) {
    s16 index = g_soGeneralTermManager.allocate(m_generalTermIndex);
    if (index < 0) {
        return;
    }
    g_soGeneralTermManager.m_generalTerms[index] = *termIn;
    if (m_generalTermIndex < 0) {
        m_generalTermIndex = index;
    }
}

// NEAR: only r7/r9 (the current index and the index table) are swapped.
void soTransitionTerm::clearGeneralTerm() {
    s16 index = m_generalTermIndex;
    if (index < 0) {
        return;
    }
    bool isValid = false;
    if (index >= 0 && index < g_soGeneralTermManager.m_numGeneralTerms) {
        isValid = true;
    }
    if (isValid) {
        while (index >= 0) {
            s16 current = index;
            index = g_soGeneralTermManager.m_indices[current];
            bool isCurrentValid = false;
            if (current >= 0 && current < g_soGeneralTermManager.m_numGeneralTerms) {
                isCurrentValid = true;
            }
            if (isCurrentValid) {
                g_soGeneralTermManager.m_indices[current] = g_soGeneralTermManager.m_freeIndex;
                g_soGeneralTermManager.m_freeIndex = current;
            }
        }
    }
    m_generalTermIndex = -1;
}

bool soArticle::isConstraint(bool) {
    return false;
}

soGeneralTermDisideModuleImpl::~soGeneralTermDisideModuleImpl() { }

inline float Vec3f::length() {
    float lengthSquared = lengthSq();
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// The argument types of acCmdArg::getArgType the terms accept.
static const s32 CmdArgType_Int = 0;
static const s32 CmdArgType_Float = 1;
static const s32 CmdArgType_ValueIndex = 5;

// Read an argument that is either a plain value or a variable (a value index the value accesser resolves).
#define READ_FLOAT_ARG(index, out)                                                                                     \
    if (term->getArg(index).getArgType() == CmdArgType_ValueIndex) {                                                   \
        out = soValueAccesser::getValueFloat(moduleAccesser, term->getArg(index).getValueIndexData(), 0);              \
    } else {                                                                                                           \
        out = term->getArg(index).getFloatData();                                                                      \
    }
#define READ_INT_ARG(index, out)                                                                                       \
    if (term->getArg(index).getArgType() == CmdArgType_ValueIndex) {                                                   \
        out = soValueAccesser::getValueInt(moduleAccesser, term->getArg(index).getValueIndexData(), 0);                \
    } else {                                                                                                           \
        out = term->getArg(index).getIntData();                                                                        \
    }
#define READ_BOOL_ARG(index, out)                                                                                      \
    if (term->getArg(index).getArgType() == CmdArgType_ValueIndex) {                                                   \
        out = soValueAccesser::getValueInt(moduleAccesser, term->getArg(index).getValueIndexData(), 0) != 0;           \
    } else {                                                                                                           \
        out = term->getArg(index).getBoolData();                                                                       \
    }
#define ARG_NUM() (term->m_animCmdTable.size() - 1)
#define MODULE(type, member) static_cast<type*>(moduleAccesser->m_enumerationStart->member)

bool soGeneralTermDisideModuleImpl::checkEstablishSub(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser,
                                                      u32* returnWord, soGeneralTermCache* cache) {
    static const u32 termReturnWords[77] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
                                             1, 1 };
    // MATCH-ONLY: the cache writes its result as a byte (isFlag__18soGeneralTermCacheFUlPUc) and takes it back as a bool
    // (setFlag__18soGeneralTermCacheFUlb). The three results are neighbouring bytes on the stack.
    struct {
        union { bool m_result; u8 m_byte; } isOn, isTrigger, isHave;
    } results;
    if (termId > -1 && termId < 77) {
        *returnWord |= termReturnWords[termId];
    }
    switch (termId) {
    case 1:
        return moduleAccesser->getMotionModule().isEnd();
    case 2:
        return moduleAccesser->getMotionModule().isLooped();
    case 3:
        return moduleAccesser->getSituationModule().getKind() == 0;
    case 4:
        return moduleAccesser->getSituationModule().getKind() == 2;
    case 5:
        return moduleAccesser->getSituationModule().getKind() == 1;
    case 6:
        if (moduleAccesser->getSituationModule().getKind() == 0) {
            return moduleAccesser->getGroundModule().isPassableGround(0);
        }
        return false;
    case 0x39:
        return moduleAccesser->getGroundModule().isStCliff(0);
    case 0x3A:
        return moduleAccesser->getGroundModule().isOttotto(1.5f, 0);
    case 0x3B:
        return moduleAccesser->getGroundModule().isMissStepR(0) || moduleAccesser->getGroundModule().isMissStepL(0);
    case 0x3E:
        return moduleAccesser->getGroundModule().isAttach(0);
    case 0: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() != CmdArgType_Int) {
            return true;
        }
        return moduleAccesser->getAnimCmdModule().isAnimCmdEnd(arg->getIntData());
    }
    case 7: {
        float left;
        float right;
        acCmdArg arg0Copy = term->getArg(0);
        acCmdArg* arg0 = &arg0Copy;
        if (arg0->getArgType() == CmdArgType_ValueIndex) {
            u32 index = arg0->getValueIndexData();
            left = soValueAccesser::getValueFloat(moduleAccesser, index, 0);
            if (soValueAccesser::isControllerValue(moduleAccesser, index, 0)) {
                *returnWord |= 1;
            }
        } else {
            left = arg0->getFloatData();
        }
        s32 op = term->getArg(1).getIntData();
        acCmdArg arg2Copy = term->getArg(2);
        acCmdArg* arg2 = &arg2Copy;
        if (arg2->getArgType() == CmdArgType_Float) {
            right = arg2->getFloatData();
        } else {
            u32 index = arg2->getValueIndexData();
            right = soValueAccesser::getValueFloat(moduleAccesser, index, 0);
            if (soValueAccesser::isControllerValue(moduleAccesser, index, 0)) {
                *returnWord |= 1;
            }
        }
        switch (op) {
        case 0:
            return left < right;
        case 1:
            return left <= right;
        case 2:
            return left == right;
        case 3:
            return left != right;
        case 4:
            return left >= right;
        case 5:
            return left > right;
        }
        break;
    }
    case 0x4A: {
        int left = 0;
        acCmdArg arg0Copy = term->getArg(0);
        acCmdArg* arg0 = &arg0Copy;
        if (arg0->getArgType() == CmdArgType_Int) {
            left = arg0->getIntData();
        } else if (arg0->getArgType() == CmdArgType_ValueIndex) {
            left = soValueAccesser::getValueInt(moduleAccesser, arg0->getValueIndexData(), 0);
            if (soValueAccesser::isControllerValue(moduleAccesser, arg0->getValueIndexData(), 0)) {
                *returnWord |= 1;
            }
        }
        s32 op = term->getArg(1).getIntData();
        int right = 0;
        acCmdArg arg2Copy = term->getArg(2);
        acCmdArg* arg2 = &arg2Copy;
        if (arg2->getArgType() == CmdArgType_Int) {
            right = arg2->getIntData();
        } else if (arg2->getArgType() == CmdArgType_ValueIndex) {
            right = soValueAccesser::getValueInt(moduleAccesser, arg2->getValueIndexData(), 0);
            if (soValueAccesser::isControllerValue(moduleAccesser, arg2->getValueIndexData(), 0)) {
                *returnWord |= 1;
            }
        }
        switch (op) {
        case 0:
            return left < right;
        case 1:
            return left <= right;
        case 2:
            return left == right;
        case 3:
            return left != right;
        case 4:
            return left >= right;
        case 5:
            return left > right;
        }
        break;
    }
    case 8: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        bool result = false;
        if (arg->getArgType() != CmdArgType_Int) {
            result = moduleAccesser->getWorkManageModule().isFlag(arg->getIntData());
        }
        return result;
    }
    case 9:
        return 1.0f == moduleAccesser->getPostureModule().getLr();
    case 0xA:
        return -1.0f == moduleAccesser->getPostureModule().getLr();
    case 0xB:
    case 0x3D: {
        int inflict;
        if (termId == 0xB) {
            inflict = moduleAccesser->getCollisionAttackModule().isInflict();
        } else {
            inflict = moduleAccesser->getCollisionAttackModule().isInflictStatus();
        }
        if (inflict != 0) {
            soArrayContractibleTable<acCmdArgConv> args = term->getArgList();
            int mask;
            if (static_cast<soArrayFixed<acCmdArgConv>&>(args).size() == 0) {
                mask = 0x7F;
            } else if (static_cast<soArrayFixed<acCmdArgConv>&>(args).size() == 1) {
                mask = acGetCmdArg(args, 0).getIntData();
            } else {
                return false;
            }
            return (inflict & mask) != 0;
        }
        return false;
    }
    case 0xC: {
        int argNum;
        int mask = 0xFF;
        int index = 0;
        argNum = ARG_NUM();
        if (argNum > 0) {
            mask = term->getArg(0).getIntData();
            if (argNum > 1) {
                index = term->getArg(1).getIntData();
            }
        }
        return moduleAccesser->getGroundModule().isTouch(mask, index);
    }
    case 0xD: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() != CmdArgType_Int) {
            return false;
        }
        return moduleAccesser->getLinkModule().isLink(arg->getIntData());
    }
    case 0xE: {
        int argNum = ARG_NUM();
        acCmdArg arg0Copy = term->getArg(0);
        acCmdArg* arg0 = &arg0Copy;
        acCmdArg arg1Copy = term->getArg(1);
        acCmdArg* arg1 = &arg1Copy;
        acCmdArg arg2Copy = term->getArg(2);
        acCmdArg* arg2 = &arg2Copy;
        s32 index = arg0->getIntData();
        Vec3f parentPos = moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(
            index, (u32)soValueAccesser::getValueInt(moduleAccesser, arg1->getValueIndexData(), 0), false);
        Vec3f diff = parentPos - moduleAccesser->getPostureModule().getPos();
        u32 distIndex = arg2->getValueIndexData();
        float dist = diff.length();
        if (dist <= soValueAccesser::getValueFloat(moduleAccesser, distIndex, 0)) {
            return true;
        }
        return false;
    }
    case 0xF:
        return true;
    case 0x10: {
        soTerritoryModule* module = MODULE(soTerritoryModule, m_territoryModule);
        return module->isTouch(term->getArg(0).getIntData());
    }
    case 0x11:
        return MODULE(soTerritoryModule, m_territoryModule)->isDoCreate();
    case 0x12: {
        acCmdArg arg0 = term->getArg(0);
        acCmdArg arg1 = term->getArg(1);
        int index = arg0.getIntData();
        int target;
        if (arg1.getArgType() == CmdArgType_ValueIndex) {
            target = (int)soValueAccesser::getValueFloat(moduleAccesser, arg1.getValueIndexData(), 0);
        } else {
            target = arg1.getIntData();
        }
        return MODULE(soTargetSearchModule, m_targetSearchModule)->isFoundTarget(index, target);
    }
    case 0x13: {
        acCmdArg arg0 = term->getArg(0);
        acCmdArg arg1 = term->getArg(1);
        int index = arg0.getIntData();
        int target;
        if (arg1.getArgType() == CmdArgType_ValueIndex) {
            target = (int)soValueAccesser::getValueFloat(moduleAccesser, arg1.getValueIndexData(), 0);
        } else {
            target = arg1.getIntData();
        }
        return MODULE(soTargetSearchModule, m_targetSearchModule)->isLostTarget(index, target);
    }
    case 0x14: {
        int argNum = ARG_NUM();
        return moduleAccesser->getStopModule().isStop();
    }
    case 0x15: {
        acCmdArg arg = term->getArg(0);
        if (arg.getArgType() != CmdArgType_Int) {
            return false;
        }
        return moduleAccesser->getGenerateArticleManageModule().isExist(arg.getIntData());
    }
    case 0x16: {
        int argNum = ARG_NUM();
        if (argNum == 0) {
            return moduleAccesser->getGroundModule().isCliffOver(2, 0) == true;
        }
        return moduleAccesser->getGroundModule().isCliffOver(term->getArg(0).getIntData(), 0) == true;
    }
    case 0x17: {
        int argNum = ARG_NUM();
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        soGroundModule& ground = moduleAccesser->getGroundModule();
        float dist;
        READ_FLOAT_ARG(0, dist);
        bool flag = true;
        if (argNum >= 2) {
            READ_BOOL_ARG(1, flag);
        }
        return !(ground.getDistanceFromUnderGrCol(dist, &pos, flag) < 0.0f);
    }
    case 0x18: {
        acCmdArg arg = term->getArg(0);
        if (arg.getArgType() != CmdArgType_Int) {
            return false;
        }
        int selector = 0;
        if (ARG_NUM() == 2) {
            selector = term->getArg(1).getIntData();
        }
        soArrayVector<soArticle*, 24> articles;
        moduleAccesser->getGenerateArticleManageModule().getArticleList(&articles, arg.getIntData(), selector);
        for (int i = 0; i < articles.size(); i++) {
            if (static_cast<soArray<soArticle*>&>(articles).at(i)->isConstraint(false) == true) {
                return true;
            }
        }
        return false;
    }
    case 0x19: {
        soArrayContractibleTable<acCmdArgConv> args = term->getArgList();
        Vec3f start = moduleAccesser->getModelModule().getNodeGlobalPosition(acGetCmdArg(args, 0).getIntData(), true);
        acShiftCmdArg(args);
        float x = acGetCmdArg(args, 0).getFloatData();
        float y = acGetCmdArg(args, 1).getFloatData();
        float z = acGetCmdArg(args, 2).getFloatData();
        Vec3f ray(x, y, z);
        acShiftCmdArg(args);
        acShiftCmdArg(args);
        acShiftCmdArg(args);
        if (moduleAccesser->getPostureModule().getLr() < 0.0f) {
            ray.m_x = -ray.m_x;
        }
        bool flag = true;
        if (!static_cast<soArrayFixed<acCmdArgConv>&>(args).isEmpty()) {
            flag = acGetCmdArg(args, 0).getBoolData();
        }
        return moduleAccesser->getGroundModule().rayCheck(&start, &ray, flag);
    }
    case 0x1A: {
        acCmdArg arg = term->getArg(0);
        int area;
        if (arg.getArgType() == CmdArgType_ValueIndex) {
            area = (int)soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            area = arg.getIntData();
        }
        return moduleAccesser->getAreaModule().getAreaContactCount(area) != 0;
    }
    case 0x1B:
        return moduleAccesser->getSituationModule().isSituationChanged();
    case 0x1C:
        return moduleAccesser->getGenerateArticleManageModule().isGeneratable(term->getArg(0).getIntData());
    case 0x1D: {
        int groupId = 0;
        if (ARG_NUM() >= 2) {
            groupId = term->getArg(1).getIntData();
        }
        soTransitionInfo* info =
            static_cast<soTransitionInfo*>(moduleAccesser->getStatusModule().getLastStatusTransitionInfo());
        int unitId = term->getArg(0).getIntData();
        return unitId == info->m_unitId && groupId == info->m_groupId;
    }
    case 0x36: {
        int groupId = 0;
        if (ARG_NUM() >= 2) {
            groupId = term->getArg(1).getIntData();
        }
        soTransitionInfo* info =
            static_cast<soTransitionInfo*>(moduleAccesser->getMotionModule().getLastMotionTransitionInfo());
        int unitId = term->getArg(0).getIntData();
        return unitId == info->m_unitId && groupId == info->m_groupId;
    }
    case 0x1E:
        return moduleAccesser->getStatusModule().isEnableTransitionTermGroup(term->getArg(0).getIntData());
    case 0x1F: {
        int index = 0;
        if (ARG_NUM() > 0) {
            index = term->getArg(1).getIntData();
        } else if (cache != NULL) {
        results.isHave.m_result = false;
            if (cache->isFlag(0, &results.isHave.m_byte) == true) {
                return results.isHave.m_result;
            }
            results.isHave.m_result = moduleAccesser->getItemManageModule().isHaveItem(0);
            cache->setFlag(0, results.isHave.m_result);
            return results.isHave.m_result;
        }
        return moduleAccesser->getItemManageModule().isHaveItem(index) == true;
    }
    case 0x20: {
        int index = 0;
        if (ARG_NUM() > 1) {
            index = term->getArg(1).getIntData();
        }
        if (moduleAccesser->getItemManageModule().isHaveItem(index) == true) {
            soItemInfo info;
            moduleAccesser->getItemManageModule().getHaveItemInfo(&info, 0);
            return (info.m_trait.m_mask & term->getArg(0).getIntData()) != 0;
        }
        return false;
    }
    case 0x21:
        return moduleAccesser->getItemManageModule().getPickableItemSize() == 0;
    case 0x22:
        return moduleAccesser->getItemManageModule().getPickableItemSize() == 1;
    case 0x23:
        if (moduleAccesser->getItemManageModule().getPickableItemSize() != 2) {
            soItemInfo info;
            moduleAccesser->getItemManageModule().getPickableItemInfo(&info);
            return (info.m_trait.m_mask & term->getArg(0).getIntData()) != 0;
        }
        return false;
    case 0x47:
        return moduleAccesser->getItemManageModule().isSuccessPickupItem();
    case 0x24:
        return MODULE(soTurnModule, m_turnModule)->isTurn();
    case 0x4C:
        return MODULE(soTurnModule, m_turnModule)->isExtern();
    case 0x25:
        return moduleAccesser->getMotionModule().isEndPartial(term->getArg(0).getIntData());
    case 0x26:
        return moduleAccesser->getMotionModule().isLoopedPartial(term->getArg(0).getIntData());
    case 0x27:
        return moduleAccesser->getMotionModule().isEndOtherAnim(term->getArg(0).getIntData());
    case 0x28:
        return moduleAccesser->getMotionModule().isLoopedOtherAnim(term->getArg(0).getIntData());
    case 0x29:
        return false;
    case 0x2A:
        return moduleAccesser->getAreaModule().getEnviromentElementChecker()->isWater();
    case 0x48: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        return moduleAccesser->getAreaModule().isExistAreaInstance(arg->getIntData());
    }
    case 0x2B: {
        int value;
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() == CmdArgType_ValueIndex) {
            value = soValueAccesser::getValueInt(moduleAccesser, arg->getValueIndexData(), 0);
        } else if (arg->getArgType() == CmdArgType_Int) {
            value = arg->getIntData();
        } else {
            return false;
        }
        return randi(value) == 0;
    }
    case 0x2C: {
        int value;
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() == CmdArgType_ValueIndex) {
            value = soValueAccesser::getValueInt(moduleAccesser, arg->getValueIndexData(), 0);
        } else if (arg->getArgType() == CmdArgType_Int) {
            value = arg->getIntData();
        } else {
            return false;
        }
        return moduleAccesser->getMotionModule().isAnimResFile(value);
    }
    case 0x2D: {
        float value;
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() == CmdArgType_ValueIndex) {
            value = soValueAccesser::getValueFloat(moduleAccesser, arg->getValueIndexData(), 0);
        } else if (arg->getArgType() == CmdArgType_Float) {
            value = arg->getFloatData();
        } else {
            return false;
        }
        return randf() < value;
    }
    case 0x2E: {
        int index = 0;
        if (ARG_NUM() > 0) {
            acCmdArg argCopy = term->getArg(0);
            acCmdArg* arg = &argCopy;
            index = arg->getIntData();
        }
        return moduleAccesser->getControllerModule().getClatterTime(index) <= 0.0f;
    }
    case 0x2F: {
        int argNum = ARG_NUM();
        bool isAll = false;
        if (argNum == 1) {
            isAll = term->getArg(0).getBoolData();
        }
        if (isAll == true) {
            return moduleAccesser->getCameraModule().isClipInAll(true);
        }
        return moduleAccesser->getCameraModule().isClipIn(true);
    }
    case 0x30: {
        int button = term->getArg(0).getIntData();
        results.isTrigger.m_result = false;
        if (cache != NULL && cache->isButtonTrigger(button, &results.isTrigger.m_byte) == true) {
            return results.isTrigger.m_result;
        }
        soControllerModule& controller = moduleAccesser->getControllerModule();
        results.isTrigger.m_result = (controller.getTrigger() & soController::getButtonMask(static_cast<soController::PadButton>(button))) != 0;
        if (cache != NULL) {
            cache->setButtonTrigger(button, results.isTrigger.m_result);
        }
        return results.isTrigger.m_result;
    }
    case 0x31: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        if (arg->getArgType() != CmdArgType_Int) {
            return true;
        }
        int button = arg->getIntData();
        soControllerModule& controller = moduleAccesser->getControllerModule();
        return (controller.getRelease() & soController::getButtonMask(static_cast<soController::PadButton>(button))) != 0;
    }
    case 0x32: {
        int button = term->getArg(0).getIntData();
        results.isOn.m_result = false;
        if (cache != NULL && cache->isButtonOn(button, &results.isOn.m_byte) == true) {
            return results.isOn.m_result;
        }
        soControllerModule& controller = moduleAccesser->getControllerModule();
        results.isOn.m_result = (controller.getButton() & soController::getButtonMask(static_cast<soController::PadButton>(button))) != 0;
        if (cache != NULL) {
            cache->setButtonOn(button, results.isOn.m_result);
        }
        return results.isOn.m_result;
    }
    case 0x33: {
        acCmdArg argCopy = term->getArg(0);
        acCmdArg* arg = &argCopy;
        int button = arg->getIntData();
        soControllerModule& controller = moduleAccesser->getControllerModule();
        return (controller.getButton() & soController::getButtonMask(static_cast<soController::PadButton>(button))) == 0;
    }
    case 0x34:
        return moduleAccesser->getControllerModule().isStickSide();
    case 0x35:
        return !moduleAccesser->getControllerModule().isStickSide();
    case 0x37:
        return MODULE(soCaptureModule, m_captureModule)->isCapture();
    case 0x3C: {
        int argNum = ARG_NUM();
        return MODULE(soCatchModule, m_catchModule)->isCatch();
    }
    case 0x38: {
        int argNum = ARG_NUM();
        return moduleAccesser->getLinkModule().isModelConstraint();
    }
    case 0x3F: {
        int argNum = ARG_NUM();
        return moduleAccesser->getGroundModule().isTraced();
    }
    case 0x40: {
        int argNum = ARG_NUM();
        float dist;
        READ_FLOAT_ARG(0, dist);
        bool flag;
        READ_BOOL_ARG(1, flag);
        int kind = 0;
        if (argNum >= 3) {
            READ_INT_ARG(2, kind);
        }
        int index = 0;
        if (argNum >= 4) {
            READ_INT_ARG(3, index);
        }
        return moduleAccesser->getGroundModule().canTraceStart(flag, kind, index, dist);
    }
    case 0x41: {
        int argNum = ARG_NUM();
        float dist;
        READ_FLOAT_ARG(0, dist);
        if (argNum >= 2) {
            int index;
            READ_INT_ARG(1, index);
        }
        return moduleAccesser->getGroundModule().isTraceArrived(0, dist);
    }
    case 0x42: {
        int argNum = ARG_NUM();
        float dist;
        READ_FLOAT_ARG(0, dist);
        bool flag;
        READ_BOOL_ARG(1, flag);
        int kind = 0;
        if (argNum >= 3) {
            READ_INT_ARG(2, kind);
        }
        int index = 0;
        if (argNum >= 4) {
            READ_INT_ARG(3, index);
        }
        return moduleAccesser->getGroundModule().canIntercept(flag, kind, index, dist);
    }
    case 0x43: {
        int argNum = ARG_NUM();
        int index = 0;
        if (argNum >= 1) {
            READ_INT_ARG(0, index);
        }
        return moduleAccesser->getGroundModule().isDiveDown(index);
    }
    case 0x44: {
        int argNum = ARG_NUM();
        int index = 0;
        if (argNum >= 1) {
            READ_INT_ARG(0, index);
        }
        return moduleAccesser->getGroundModule().isSameNormalTraceLineCurrentAndNext(index);
    }
    case 0x45: {
        int argNum = ARG_NUM();
        int index = 0;
        if (argNum >= 1) {
            READ_INT_ARG(0, index);
        }
        return moduleAccesser->getGroundModule().isOpenTraceLineCurrentAndNext(index);
    }
    case 0x46: {
        int argNum = ARG_NUM();
        int index = 0;
        if (argNum >= 1) {
            READ_INT_ARG(0, index);
        }
        return moduleAccesser->getGroundModule().isTouchTraceLine(index);
    }
    case 0x49: {
        int argNum = ARG_NUM();
        return moduleAccesser->getCameraModule().isLocked();
    }
    case 0x4B: {
        int argNum = ARG_NUM();
        return moduleAccesser->getReflectModule().isReflect();
    }
    }
    return true;
}

acCmdArgTermData acCmdArg::getTermData() const {
    if (m_isNull == 1)
        return acCmdArgTermData(-1);
    return acCmdArgTermData(m_dataPtr->data);
}

acCmdArg soGeneralTerm::getArg(int index) const {
    return acCmdArg(&m_animCmdTable.at(index + 1));
}

soArrayContractibleTable<acCmdArgConv> soGeneralTerm::getArgList() const {
    soArrayContractibleTable<acCmdArgConv> list(m_animCmdTable);
    acShiftCmdArg(list);
    return list;
}

acCmdArgTermData soGeneralTerm::getTermData() const {
    return acGetCmdArg(m_animCmdTable, 0).getTermData();
}

soGeneralTerm::soGeneralTerm(const soGeneralTerm& other) {
    if (acGetCmdArg(other.m_animCmdTable, 0).getArgType() != 6)
        return;
    *this = other;
}

bool soGeneralTermDisideModuleImpl::checkEstablish(soGeneralTerm* term, soModuleAccesser* moduleAccesser, u32* returnWord,
                                                   soGeneralTermCache* cache) {
    acCmdArgTermData data = term->getTermData();
    int termId = data.m_word & 0x7FFFFFFF;
    bool result;
    if (termId <= 9999)
        result = soGeneralTermDisideModuleImpl::checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
    else
        result = checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
    if (data.m_word & 0x80000000)
        return !result;
    return result;
}

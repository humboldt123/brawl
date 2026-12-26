#define SO_STATUS_MODULE_IMPL_DEFINE_CTOR
#include <gf/gf_task.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_module_accesser.h>
#include <so/so_module_hyp.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

static inline soLockable& getWorkLock(soModuleAccesser* moduleAccesser) {
    return static_cast<soLockable&>(static_cast<soWorkManageModuleImpl&>(moduleAccesser->getWorkManageModule()));
}

// MATCH-ONLY: explicit instantiations stand in for the vtable of the soArrayVector<s32, 8> member
// (emitted by the not yet decompiled constructor in the original).
template class soArrayVector<s32, 8>;
template class soArrayVectorAbstract<s32>;
template class soArray<s32>;
template class soArrayContractible<s32>;
template class soArrayFixed<s32>;

static inline s16 getStatusEventManageId(soModuleAccesser* moduleAccesser) {
    return static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId();
}

soStatusModuleImpl::soStatusModuleImpl(soModuleAccesser* moduleAccesser, soArrayContractibleTable<const soStatusData>* statusTable,
                                       soArray<soStatusUniqProcess*>* uniqProcs, soGeneralWorkAbstract* generalWork,
                                       soTransitionModule* transitionModule, void* changeRequestQueue, void* preCheckAnimCmds,
                                       int numStatusKinds, int unk) :
    soEventPresenter<soStatusEventObserver>(getStatusEventManageId(moduleAccesser), 4, soEventPresenterLocalStore),
    soAnimCmdEventObserver(getStatusEventManageId(moduleAccesser), (s8)-1),
    soCollisionAttackEventObserver(getStatusEventManageId(moduleAccesser), (s8)-1),
    m_transitionModule(transitionModule), m_statusUniqProcessArr(uniqProcs), m_statusKind(-1), m_nextStatusKind(-1),
    m_generalWork(generalWork), m_statusDataArr(statusTable), m_preCheckAnimCmdArr((void**)preCheckAnimCmds),
    m_preCheckAnimCmdNum(numStatusKinds) {
    // HYPOTHESIS: the parameter names are guesses; the stores mirror the original constructor.
    m_statusHistory = (soArray<s32>**)changeRequestQueue;
    m_unk7c = false;
    m_unk7d = (u8)unk;
    m_isChanged = true;
    m_isCollisionAttackOccer = false;
    moduleAccesser->getWorkManageModule().setWork(2, generalWork);
    m_collisionLog.m_taskId = -1;
}

int soStatusModuleImpl::getStatusKind() {
    return m_statusKind;
}

bool soStatusModuleImpl::isObserv(char unk1) {
    return unk1 == 2;
}

char* soStatusModuleImpl::getStatusName() {
    return "UNKNOWN";
}

char* soStatusModuleImpl::getStatusName(int status) {
    if (status == -1) {
        return "None";
    }
    if (status < 0 || status >= m_statusDataArr->size()) {
        return "Error!";
    }
    return "UNKNOWN";
}

u32 soStatusModuleImpl::getStatusGroundCorrect(int status) {
    if (status == -1) {
        status = m_statusKind;
    }
    if (status < 0 || status >= m_statusDataArr->size()) {
        return 0;
    }
    // HYPOTHESIS: soStatusData has a 4 bit ground-correct field in the top nibble-pair of the word at +0xC.
    const soStatusData& data = m_statusDataArr->at(status);
    return (*(const u32*)((const char*)&data + 0xC) >> 24) & 0xF;
}

void soStatusModuleImpl::addRangeUniqProc(soStatusUniqProcess** uniqProcs, u32 numUniqProcs) {
    if (uniqProcs == 0 || (s32)numUniqProcs <= 0) {
        return;
    }
    for (s32 i = 0; i < (s32)numUniqProcs; i++) {
        m_statusUniqProcessArr->push(uniqProcs[i]);
    }
}

void soStatusModuleImpl::begin() {
    m_unk7c = false;
}

int soStatusModuleImpl::getPrevStatusKind(u32 index) {
    if (index >= (*m_statusHistory)->size() || (*m_statusHistory)->size() <= 0) {
        return -1;
    }
    return (*m_statusHistory)->at(index);
}

void soStatusModuleImpl::setUniqProc(u32 index, soStatusUniqProcess* uniqProc) {
    m_statusUniqProcessArr->at(index) = uniqProc;
}

void soStatusModuleImpl::unableTransitionTerm(int a, int b) {
    m_transitionModule->unableTerm(a, b);
}

void* soStatusModuleImpl::getLastStatusTransitionInfo() {
    return m_transitionModule->getLastTransitionInfo();
}

void soStatusModuleImpl::clearTransitionTermAll(int groupID) {
    m_transitionModule->clearTransitionTermAll(groupID);
}

void soStatusModuleImpl::enableTransitionTermAll(int groupID) {
    m_transitionModule->enableTermAll(groupID);
}

bool soStatusModuleImpl::isEnableTransitionTermGroup(int groupID) {
    return m_transitionModule->isEnableTermGroup(groupID);
}

void soStatusModuleImpl::unableTransitionTermGroup(int groupID) {
    m_transitionModule->unableTermGroup(groupID);
}

void soStatusModuleImpl::enableTransitionTermGroup(int groupID) {
    m_transitionModule->enableTermGroup(groupID);
}

bool soStatusModuleImpl::isChanged() {
    return m_isChanged;
}

void soStatusModuleImpl::startWatchChange() {
    m_isChanged = false;
}

bool soStatusModuleImpl::isCollisionAttackOccer() {
    return m_isCollisionAttackOccer;
}

// MATCH-ONLY: inline gives the static cache and its guard symbols of their own instead of offsets into the unit's .bss.
inline bool soStatusModuleImpl::checkTransition(soModuleAccesser* moduleAccesser) {
    s32 target = -1;
    moduleAccesser->getControllerModule().setPrev(0);
    static soGeneralTermCache termCache;
    soGeneralTermCache& cache = termCache;
    cache.clearAll();
    soTransitionTerm::AttributeFlag attr(0);
    bool established = m_transitionModule->checkEstablish(moduleAccesser, (u32*)&target, -1, &attr.m_mask, &cache) == 1;
    if (established) {
        if (target <= -1) {
            return false;
        }
        if (!moduleAccesser->getStageObject().checkTransitionStatus(target)) {
            return false;
        }
        if (m_transitionModule->getLastTransitionInfo()->_unk08 & 1) {
            moduleAccesser->getControllerModule().clearLog();
        }
        changeStatusRequest(target, moduleAccesser);
        return true;
    }
    s32 status;
    s32 logNum = moduleAccesser->getControllerModule().getLogNum();
    if (logNum > 0) {
        target = -1;
        for (s32 i = logNum; i > 0; i--) {
            cache.clearController();
            moduleAccesser->getControllerModule().setPrev(i);
            soTransitionTerm::AttributeFlag attr(1);
            bool loopEstablished = m_transitionModule->checkEstablish(moduleAccesser, (u32*)&target, -1, &attr.m_mask, &cache) == 1;
            if (loopEstablished) {
                bool precede = true;
                if (target <= -1) {
                    return false;
                }
                status = m_statusKind;
                if (status >= 0 && status < m_statusUniqProcessArr->size()) {
                    soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);
                    if (proc != 0) {
                        precede = proc->checkTransitionPrecede(moduleAccesser, m_transitionModule->getLastTransitionInfo(), target);
                    }
                }
                if (precede == true) {
                    if (!moduleAccesser->getStageObject().checkTransitionStatus(target)) {
                        return false;
                    }
                    moduleAccesser->getControllerModule().clearLog();
                    changeStatusRequest(target, moduleAccesser);
                    return true;
                }
            }
        }
        moduleAccesser->getControllerModule().setPrev(0);
    }
    return false;
}

static inline acCmdArg makeCmdArg(const acCmdArgConv* conv) {
    acCmdArg arg;
    arg.setDataPtr(conv);
    arg.setNull(false);
    return arg;
}

bool soStatusModuleImpl::notifyEventAnimCmd(acAnimCmd* animCmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = animCmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (animCmd->getType() <= -1 || animCmd->getType() >= 0xf) {
        return false;
    }
    // HYPOTHESIS: maps the status anim cmd type to the transition module command kind.
    static const int kCommandKinds[15] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, -1, 13};
    switch (animCmd->getType()) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14: {
        u8 option = animCmd->getOption();
        return m_transitionModule->notifyEventAnimCmd(kCommandKinds[animCmd->getType()], animCmd->getArgList(), &option, moduleAccesser);
    }
    case 13: {
        acCmdArg arg2 = makeCmdArg(&static_cast<const soArrayFixed<const acCmdArgConv>&>(animCmd->getArgList()).at(0));
        m_nextStatusKind = arg2.getIntData();
        return true;
    }
    }
    return false;
}

// HYPOTHESIS: the presenter side of soStatusEventObserver::notifyEventChangeStatus, inlined into changeStatus.
static inline void notifyEventChangeStatus(soEventPresenter<soStatusEventObserver>& presenter, int statusKind, const s32& prevStatusKind,
                                           const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    soInstanceManagerFullProperty<soStatusEventObserver*>* list = presenter.getObserverList();
    s32 num = list->size();
    for (s32 i = 0; i < num; i++) {
        list->atIndex(i)->notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    }
}

void soStatusModuleImpl::changeStatus(int status, soModuleAccesser* moduleAccesser) {
    if (status > -1 && status < m_statusDataArr->size() && getStatusKind() > -1
        && moduleAccesser->getSituationModule().getKind() == Situation_Air
        && (*(s32*)((const char*)&m_statusDataArr->at(status) + 0xC) >> 28) == 0) {
        getDebugModule(moduleAccesser).notifyStatus(m_statusKind);
        getDebugModule(moduleAccesser).notifyStatus(status);
        return;
    }
    moduleAccesser->getSlowModule().resetSkip();
    const s32 prevStatus = m_statusKind;
    s32 prevStatusKind = m_statusKind;
    if (prevStatusKind >= 0 && prevStatusKind < m_statusUniqProcessArr->size()) {
        soStatusUniqProcess* proc = m_statusUniqProcessArr->at(prevStatusKind);
        if (proc != 0) {
            proc->exitStatus(moduleAccesser, status);
        }
    }
    // MATCH-ONLY: the reference makes the compiler colour the pointer before the named locals.
    soArray<s32>** const& history = static_cast<soArray<s32>**>(m_statusHistory);
    if ((*history)->isFull() == true) {
        (*history)->pop();
    }
    (*history)->unshift(prevStatus);
    m_statusKind = status;
    m_isChanged = true;
    m_transitionModule->clearTransitionTermAll(0);
    if (m_statusKind >= 0) {
        notifyEventChangeStatus(*this, m_statusKind, prevStatus, &m_statusDataArr->at(status), moduleAccesser);
        succeedStatusWork(&m_statusDataArr->at(status));
        s32 newKind = m_statusKind;
        if (newKind >= 0 && newKind < m_statusUniqProcessArr->size()) {
            soStatusUniqProcess* proc = m_statusUniqProcessArr->at(newKind);
            if (proc != 0) {
                proc->initStatus(moduleAccesser);
            }
        }
        m_isCollisionAttackOccer = false;
        moduleAccesser->getAnimCmdModule().interpretCmd(moduleAccesser, soAttributeFlag(5), 0.0f);
        checkTransition(moduleAccesser);
    } else {
        m_generalWork->clearWorkAll();
    }
}

soStatusModuleImpl::~soStatusModuleImpl() { }

// HYPOTHESIS: soStatusData starts with three masks selecting which flag/int/float work values survive a status change.
void soStatusModuleImpl::succeedStatusWork(const soStatusData* statusData) {
    const u32* masks = (const u32*)statusData;
    if (masks[0] == 0 && masks[1] == 0 && masks[2] == 0) {
        m_generalWork->clearWorkAll();
        return;
    }
    s32 intNum = m_generalWork->getIntWorkSize();
    if (intNum > 31) {
        intNum = 31;
    }
    for (s32 i = 0; i < intNum; i++) {
        if ((masks[1] & (1 << i)) == 0) {
            m_generalWork->setIntWork(0, i);
        }
    }
    intNum = m_generalWork->getFloatWorkSize();
    if (intNum > 31) {
        intNum = 31;
    }
    for (s32 i = 0; i < intNum; i++) {
        if ((masks[2] & (1 << i)) == 0) {
            m_generalWork->setFloatWork(0.0f, i);
        }
    }
    s32 flagNum = m_generalWork->getFlagWorkSize();
    if (flagNum > 0) {
        m_generalWork->offFlag(~masks[0], 0);
        for (s32 i = 1; i < flagNum; i++) {
            m_generalWork->clearFlag(i);
        }
    }
}

// HYPOTHESIS: m_unk7d is set once the module is active (guards the per-frame exec* callbacks).
#define SO_STATUS_EXEC(name, slot)     void soStatusModuleImpl::name(soModuleAccesser* moduleAccesser) {         if (m_unk7d == true) {             int status = m_statusKind;             if (status >= 0 && status < m_statusUniqProcessArr->size()) {                 soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);                 if (proc != 0) {                     proc->slot(moduleAccesser);                 }             }         }     }

SO_STATUS_EXEC(execStatus, execStatus)
SO_STATUS_EXEC(execStop, execStop)
SO_STATUS_EXEC(execMapCorrection, execMapCorrection)
SO_STATUS_EXEC(execFixPosCounter, execFixPosCounter)
SO_STATUS_EXEC(execFixPos, execFixPos)
SO_STATUS_EXEC(execFixCamera, execFixCamera)

bool soStatusModuleImpl::checkDamage(soModuleAccesser* moduleAccesser, void* arg) {
    int status = m_statusKind;
    if (status >= 0 && status < m_statusUniqProcessArr->size()) {
        soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);
        if (proc != 0) {
            if (proc->checkDamage(moduleAccesser, arg) == true) {
                return true;
            }
        }
    }
    return false;
}

void soStatusModuleImpl::checkAttack(soModuleAccesser* moduleAccesser, void* arg, float power) {
    int status = m_statusKind;
    if (status >= 0 && status < m_statusUniqProcessArr->size()) {
        soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);
        if (proc != 0) {
            proc->checkAttack(moduleAccesser, arg, power);
        }
    }
}

bool soStatusModuleImpl::onChangeLr(soModuleAccesser* moduleAccesser, float prevLr, float lr) {
    int status = m_statusKind;
    if (status >= 0 && status < m_statusUniqProcessArr->size()) {
        soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);
        if (proc != 0) {
            if (proc->onChangeLr(moduleAccesser, prevLr, lr) == true) {
                return true;
            }
        }
    }
    return false;
}

void soStatusModuleImpl::leaveStop(soModuleAccesser* moduleAccesser, int a, bool b) {
    int status = m_statusKind;
    if (status >= 0 && status < m_statusUniqProcessArr->size()) {
        soStatusUniqProcess* proc = m_statusUniqProcessArr->at(status);
        if (proc != 0) {
            proc->leaveStop(moduleAccesser, a, b);
        }
    }
}

void soStatusModuleImpl::activate(soModuleAccesser* moduleAccesser) {
    (*m_statusHistory)->clear();
    m_transitionModule->clearTransitionTermAll(0);
    changeStatusForce(-1, moduleAccesser);
    m_changeRequestQueue.clear();
}

void soStatusModuleImpl::deactivate(soModuleAccesser* moduleAccesser) {
    (*m_statusHistory)->clear();
    m_transitionModule->clearTransitionTermAll(0);
    changeStatusForce(-1, moduleAccesser);
}

void soStatusModuleImpl::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    m_isCollisionAttackOccer = true;
    m_collisionLog.m_taskId = -1;
    if (collisionLog != 0) {
        m_collisionLog = *(soStatusCollisionLogCopy*)collisionLog;
    }
}

bool soStatusModuleImpl::isCollisionAttackTarget(u32* collisionAttackCategory) const {
    if (!m_isCollisionAttackOccer || m_collisionLog.m_taskId == (u32)-1) {
        return false;
    }
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    if (scheduler == 0) {
        return false;
    }
    gfTask* task = scheduler->getTaskById((gfTask::Category)m_collisionLog.m_taskCategory, m_collisionLog.m_taskId);
    StageObject* stageObject = dynamic_cast<StageObject*>(task);
    if (stageObject == 0) {
        return false;
    }
    return (*collisionAttackCategory & (1 << stageObject->soGetKind())) != 0;
}

void soStatusModuleImpl::connectStatusDataList(void* list) {
    m_statusDataArr->connect((soArrayContractibleTable<const soStatusData>*)list);
}


// Common body of changeStatusRequest / changeStatusForce.
static inline void changeStatusSub(soStatusModuleImpl* self, int status, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getStageObject().checkTransitionStatus(status)) {
        getWorkLock(moduleAccesser).lock();
        self->m_nextStatusKind = status;
        if (self->m_preCheckAnimCmdArr != 0 && status > -1 && status < self->m_preCheckAnimCmdNum
            && self->m_preCheckAnimCmdArr[status] != 0) {
            moduleAccesser->getAnimCmdModule().resetInterpreter4(soAttributeFlag(1), self->m_preCheckAnimCmdArr[status], moduleAccesser, 1, 0);
        }
        self->changeStatus(self->m_nextStatusKind, moduleAccesser);
        getWorkLock(moduleAccesser).unlock();
    }
}

bool soStatusModuleImpl::changeStatusRequest(int status, soModuleAccesser* moduleAccesser) {
    // MATCH-ONLY: keeps the requested status memory-resident like the original.
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    if (scheduler != 0 && (scheduler->getProcessType() <= 1 || scheduler->getProcessType() >= 6)) {
        if (m_changeRequestQueue.isEmpty() != true) {
            while (m_changeRequestQueue.isEmpty() == false) {
                int next = m_changeRequestQueue.at(0);
                m_changeRequestQueue.shift();
                changeStatusSub(this, next, moduleAccesser);
            }
        }
        m_unk7c = true;
        changeStatusSub(this, (&status)[0], moduleAccesser);
        return true;
    }
    if (m_changeRequestQueue.isFull() != true) {
        m_changeRequestQueue.push((const s32&)(&status)[0]);
    }
    return false;
}

void soStatusModuleImpl::processFixPosition(soModuleAccesser* moduleAccesser, bool unk) {
    if (unk == true) {
        moduleAccesser->getAnimCmdModule().interpretCmd(moduleAccesser, soAttributeFlag(1), 0.0f);
        return;
    }
    bool processed;
    if (m_changeRequestQueue.isEmpty() == true) {
        processed = false;
    } else {
        while (m_changeRequestQueue.isEmpty() == false) {
            int next = m_changeRequestQueue.at(0);
            m_changeRequestQueue.shift();
            changeStatusSub(this, next, moduleAccesser);
        }
        processed = true;
    }
    if (processed == false && m_unk7c == false) {
        if (moduleAccesser->getStopModule().isStop() == false) {
            moduleAccesser->getAnimCmdModule().interpretCmd(moduleAccesser, soAttributeFlag(0x1d), 1.0f);
        } else {
            moduleAccesser->getAnimCmdModule().interpretCmd(moduleAccesser, soAttributeFlag(0x10), 1.0f);
        }
    }
}

void soStatusModuleImpl::changeStatusForce(int status, soModuleAccesser* moduleAccesser) {
    changeStatusSub(this, status, moduleAccesser);
}

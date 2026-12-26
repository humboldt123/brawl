#define SO_MODULE_PURE
#define SO_SHIELD_NATIVE
#define WN_ARTICLE_ANIMCMD_INT
#define SO_GLOW_MODULE_ATTACK_API
#define WN_EM_SIMPLE_GLOW_API
#define SO_GLOW_MODULE_POWER_API
#define SO_COLLISION_SHIELD_MODULE_IMPL_CTOR
#define SO_COLLISION_CTOR_DTOR
#include <gf/gf_camera.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_shield_module_impl.h>
#include <so/collision/so_collision_shield_part.h>
#include <so/so_module_accesser.h>
#include <ac/ac_anim_cmd_impl.h>
#include <gf/gf_task_scheduler.h>
#include <nw4r/ut/ut_list.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/so_external_value_accesser.h>
#include <so/stageobject.h>
#include <types.h>

soCollisionShieldModuleImpl::soCollisionShieldModuleImpl(soModuleAccesser* acc, int taskId, u8 category, soArray<soCollisionShieldPart>* parts,
                                                         soArray<soCollisionGroup>* groups, soArray<soCollisionShieldGroup>* shieldGroups,
                                                         void* presenter, int kind, bool b) :
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    m_moduleAccesser(acc),
    m_partArray(parts),
    _24(0),
    m_collision(taskId, (gfTask::Category)category, (int)acc->getTeamModule().getTeam(), kind, groups, false) {
    m_collisionShieldGroupArray = shieldGroups;
    _4C = static_cast<soCollisionShieldEventObserver*>(presenter);
    _50 = 0;
    m_collisionOccurred = 0;
    _52 = b;
}

soCollisionShieldModule::~soCollisionShieldModule() { }

soCollisionShieldModuleImpl::~soCollisionShieldModuleImpl() { }

void soCollisionShieldModuleImpl::clean() {
    for (int i = 0; i < m_collisionShieldGroupArray->size(); i++) {
        m_collisionShieldGroupArray->at(i).init();
    }
    _24 = 0;
    m_collision.clean();
}

void soCollisionShieldModuleImpl::activate(float posX, float scale, float lr, int collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).reset(&m_collision, m_partArray, posX, scale, lr);
    _50 = 0;
    m_collisionOccurred = 0;
}

void soCollisionShieldModuleImpl::activate(float posX, float scale, float lr, u32 taskId) {
    m_collision.m_taskId = taskId;
    for (int i = 0; i < (int)getGroupNum(); i++) {
        activate(posX, scale, lr, i);
    }
}

void soCollisionShieldModuleImpl::deactivate() {
    if (_52 == 0) {
        clean();
    } else {
        m_collision.initLogAll();
    }
    m_collision.m_taskId = -1;
}

void soCollisionShieldModuleImpl::begin() {
    _50 = 0;
}

void soCollisionShieldModuleImpl::add(soCollisionShieldGroupData* data, u32 collisionShieldGroupIndex) {
    _24 += m_collisionShieldGroupArray->at(collisionShieldGroupIndex).add(&m_collision, m_partArray, data, collisionShieldGroupIndex, _24);
}

void soCollisionShieldModuleImpl::add(soCollisionReflectorGroupData* data, u32 collisionShieldGroupIndex) {
    _24 += m_collisionShieldGroupArray->at(collisionShieldGroupIndex).add(&m_collision, m_partArray, data, collisionShieldGroupIndex, _24);
}

void soCollisionShieldModuleImpl::set(u32 index, soCollisionShieldData* data, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).set(m_partArray, index, data);
}

void soCollisionShieldModuleImpl::setReflectorData(soCollisionReflectorData* data, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).setReflectorData(data);
}

void soCollisionShieldModuleImpl::update(double posX, double scale, double lr, u32 collisionShieldGroupIndex) {
    soModelModule& model = m_moduleAccesser->getModelModule();
    soCollisionShieldGroup& group = m_collisionShieldGroupArray->at(collisionShieldGroupIndex);
    if (group.update(&m_collision, m_partArray, &model, posX, scale, lr) == true && _50 == 0) {
        m_collision.addCheckList();
        _50 = 1;
    }
}

void soCollisionShieldModuleImpl::update(double posX, double scale, double lr) {
    int num = getGroupNum();
    for (int i = 0; i < num; i++) {
        update(posX, scale, lr, i);
    }
}

bool soCollisionShieldModuleImpl::isShield(u32 index, u32 collisionShieldGroupIndex) {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).isShield(m_partArray, index);
}

void soCollisionShieldModuleImpl::setStatus(u32 index, u32 status, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).setStatus(m_partArray, index, status);
}

void soCollisionShieldModuleImpl::setStatusAll(u32 status, u32 collisionShieldGroupIndex) {
    for (int i = 0; i < getPartSize(collisionShieldGroupIndex); i++) {
        setStatus(i, status, collisionShieldGroupIndex);
    }
}

u8 soCollisionShieldModuleImpl::isTurn(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isTurn;
}

u8 soCollisionShieldModuleImpl::isFront(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isFront;
}

bool soCollisionShieldModuleImpl::isHop(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isHop;
}

float soCollisionShieldModuleImpl::getHopAngle(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_hopAngle;
}

bool soCollisionShieldModuleImpl::isNoHop(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isNoHop;
}

void soCollisionShieldModuleImpl::setTurn(bool isTurn, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isTurn = isTurn;
}

void soCollisionShieldModuleImpl::setFront(bool isFront, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isFront = isFront;
}

void soCollisionShieldModuleImpl::setHop(float hopAngle, bool isHop, u32 collisionShieldGroupIndex) {
    soCollisionShieldGroup& group = m_collisionShieldGroupArray->at(collisionShieldGroupIndex);
    group.m_isHop = isHop;
    group.m_hopAngle = hopAngle;
}

float soCollisionShieldModuleImpl::getAttackMul(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_attackMul;
}

float soCollisionShieldModuleImpl::getSpeedMul(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_speedMul;
}

float soCollisionShieldModuleImpl::getLifeMul(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_lifeMul;
}

float soCollisionShieldModuleImpl::getAttackLimit(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_attackLimit;
}

u8 soCollisionShieldModuleImpl::isNoMBall(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_isNoMBall;
}

int soCollisionShieldModuleImpl::getPartSize(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_partSize;
}

u32 soCollisionShieldModuleImpl::getTeam() const {
    return m_moduleAccesser->getTeamModule().getTeam()->getNo();
}

static inline soGlowModule* getGlowModule(soModuleAccesser* moduleAccesser) {
    return static_cast<soGlowModule*>(moduleAccesser->m_enumerationStart->m_glowModule);
}

static inline float getGroupLR(const soCollisionShieldGroup& group) {
    return group.m_Lr;
}

void soCollisionShieldModuleImpl::checkLog() {
    m_collisionOccurred = 0;
    int num = m_collisionShieldGroupArray->size();
    for (int i = 0; i < num; i++) {
        nw4r::ut::List* logList = static_cast<nw4r::ut::List*>(m_collision.getLogList(i));
        soCollisionLog* log = NULL;
        while ((log = static_cast<soCollisionLog*>(nw4r::ut::List_GetNext(logList, log))) != NULL) {
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(log->m_taskCategory), log->m_taskId);
            if (task != NULL) {
                StageObject* stageObject = dynamic_cast<StageObject*>(task);
                if (log->m_kind == 0) {
                    soCollisionAttackModule* attackModule = soExternalValueAccesser::getCollisionAttackModule(stageObject);
                    soGlowModule* glowModule = static_cast<soGlowModule*>(soExternalValueAccesser::getGlowModule(stageObject));
                    float power = attackModule->getPower(log->m_collsionIndex, log->m_isAbsolute);
                    if (getGlowModule(m_moduleAccesser)->isGlow() == true && glowModule->isGlow() == true) {
                        soGlowModule* ownGlowModule = getGlowModule(m_moduleAccesser);
                        power = ownGlowModule->modifyPower(power, attackModule->getData(log->m_collsionIndex, log->m_isAbsolute), glowModule);
                    }
                    _4C->notifyEventCollisionShield(attackModule, power, log, i, m_collision.getPosX(i), getGroupLR(m_collisionShieldGroupArray->at(i)), m_moduleAccesser);
                } else {
                    _4C->notifyEventCollisionShieldSearch(soExternalValueAccesser::getCollisionSearchModule(stageObject), log, i, m_moduleAccesser);
                }
                m_collisionOccurred = 1;
            }
        }
    }
}

bool soCollisionShieldModuleImpl::check() {
    if (m_collisionOccurred) {
        return _4C->notifyEventCollisionShieldCheck();
    }
    return false;
}

void soCollisionShieldModuleImpl::renderDebug() {
    nw4r::math::_MTX34 view = gfCameraManager::getManager()->getCamera(0)->m_viewMatrix;
    int num = m_collisionShieldGroupArray->size();
    for (int i = 0; i < num; i++) {
        m_collisionShieldGroupArray->at(i).renderDebug(&view, &m_collision, m_partArray);
    }
}

void soCollisionShieldModuleImpl::clearAll() {
    int num = m_collisionShieldGroupArray->size();
    for (int i = 0; i < num; i++) {
        m_collisionShieldGroupArray->at(i).clearAll(m_partArray);
    }
}

void soCollisionShieldModuleImpl::clearAll(u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).clearAll(m_partArray);
}

Vec3f soCollisionShieldModuleImpl::getCenterPos(u32 index, u32 collisionShieldGroupIndex) {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).getCenterPos(&m_collision, index);
}

float soCollisionShieldModuleImpl::getLR(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_Lr;
}

void soCollisionShieldModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    int num = m_partArray->size();
    for (int i = 0; i < num; i++) {
        if (m_partArray->at(i).m_isActive == 1) {
            m_partArray->at(i).m_isActive = 0;
        }
    }
}

// Shield anim cmds (group 6). The first argument names the collision kind the command is for; a command for another
// kind is not handled. The last argument, when present, is the shield group index.
bool soCollisionShieldModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x30) {
        return false;
    }
    soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
    if (argList.isEmpty() == true || acGetCmdArg(argList, 0).getArgType() != 0 ||
        acGetCmdArg(argList, 0).getIntData() != m_collision.getKind()) {
        return false;
    }
    acShiftCmdArg(argList);
    switch (acmd->getType()) {
    case 0x17:
    case 0x18: {
        u32 partIndex = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        u32 groupIndex = 0;
        if (!argList.isEmpty()) {
            groupIndex = acGetCmdArg(argList, 0).getIntData();
            acShiftCmdArg(argList);
        }
        // HYPOTHESIS: type 0x17 turns the part's status on, 0x18 off.
        bool isOn = true;
        if (acmd->getType() == 0x18) {
            isOn = false;
        }
        setStatus(partIndex, isOn, groupIndex);
        return true;
    }
    case 0x1c: {
        bool isFront = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        u32 groupIndex = 0;
        if (!argList.isEmpty()) {
            groupIndex = acGetCmdArg(argList, 0).getIntData();
            acShiftCmdArg(argList);
        }
        setFront(isFront, groupIndex);
        return true;
    }
    case 0x1d: {
        bool isHop = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        int hopAngle = 0;
        if (!argList.isEmpty()) {
            hopAngle = acGetCmdArg(argList, 0).getIntData();
            acShiftCmdArg(argList);
        }
        // HYPOTHESIS: the second argument is the hop angle in degrees; the command always targets group 0.
        setHop(hopAngle, isHop, 0);
        return true;
    }
    case 0x1e: {
        bool isTurn = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        u32 groupIndex = 0;
        if (!argList.isEmpty()) {
            groupIndex = acGetCmdArg(argList, 0).getIntData();
            acShiftCmdArg(argList);
        }
        setTurn(isTurn, groupIndex);
        return true;
    }
    case 0x1f:
        clearAll();
        return true;
    case 0x20:
    case 0x24: {
        soCollisionShieldData shieldData;
        soCollisionReflectorData reflectorData;
        reflectorData.m_header[0] = 0;
        reflectorData.m_header[1] = 0;
        reflectorData.m_attackMul = 0.0f;
        reflectorData.m_speedMul = 0.0f;
        reflectorData.m_attackLimit = 0.0f;
        reflectorData.m_lifeMul = 0.0f;
        reflectorData.m_isNoMBall = false;
        u32 partIndex = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        shieldData.m_nodeIndex = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        shieldData.m_size = acGetCmdArg(argList, 0).getFloatData();
        acShiftCmdArg(argList);
        shieldData.setOffset(0, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.setOffset(1, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.setOffset(2, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.setOffset(3, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.setOffset(4, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.setOffset(5, acGetCmdArg(argList, 0).getFloatData());
        acShiftCmdArg(argList);
        shieldData.m_shapeType = true;
        if (acmd->getType() == 0x24) {
            reflectorData.m_attackMul = acGetCmdArg(argList, 0).getFloatData();
            acShiftCmdArg(argList);
            reflectorData.m_speedMul = acGetCmdArg(argList, 0).getFloatData();
            acShiftCmdArg(argList);
            reflectorData.m_attackLimit = acGetCmdArg(argList, 0).getFloatData();
            acShiftCmdArg(argList);
            bool isNoMBall = acGetCmdArg(argList, 0).getBoolData();
            acShiftCmdArg(argList);
            if (isNoMBall == true) {
                reflectorData.m_isNoMBall = true;
            }
            reflectorData.m_lifeMul = acGetCmdArg(argList, 0).getFloatData();
            acShiftCmdArg(argList);
        }
        u32 groupIndex = 0;
        if (!argList.isEmpty()) {
            groupIndex = acGetCmdArg(argList, 0).getIntData();
            acShiftCmdArg(argList);
        }
        set(partIndex, &shieldData, groupIndex);
        if (acmd->getType() == 0x24) {
            setReflectorData(&reflectorData, groupIndex);
        }
        setStatus(partIndex, 1, groupIndex);
        return true;
    }
    default:
        return false;
    }
}

bool soCollisionShieldModuleImpl::isObserv(char unk1) {
    return unk1 == 6;
}

u32 soCollisionShieldModuleImpl::getGroupNum() {
    return m_collisionShieldGroupArray->size();
}

double soCollisionShieldModuleImpl::getPosX(u32 collisionShieldGroupIndex) const {
    return m_collisionShieldGroupArray->at(collisionShieldGroupIndex).m_posX;
}

void soCollisionShieldModuleImpl::setTargetProperty(u32 property, u32 collisionShieldGroupIndex) {
    m_collisionShieldGroupArray->at(collisionShieldGroupIndex).setTargetProperty(m_partArray, property);
}

#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#define SO_COLLISION_CTOR_DTOR
#define SO_GLOW_MODULE_ATTACK_API
#define WN_EM_SIMPLE_GLOW_API
#define SO_GLOW_MODULE_POWER_API
#define SO_COLLISION_ATTACK_DATA_SETOFF_BITS
#define SO_ABNORMAL_MODULE_SONULL_BASE
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <types.h>
#include <cl/cl_collision.h>
#include <so/model/so_model_module_simple.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <gf/gf_task_scheduler.h>
#include <nw4r/ut/ut_list.h>
#include <so/collision/so_collision_manager.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/null/so_abnormal_module_null.h>
#include <so/reflect/so_reflect_module.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/stageobject.h>

// The upper limit of the attack power.
extern float lbl_27_data_4B84;

// HYPOTHESIS: unnamed in the linker map; defined below.
void fn_27_41244(soGeneralFlag<bool> flag, acAnimCmd* command, soCollisionAttackData* attackData, u32* index, u32* groupIndex, soModuleAccesser* moduleAccesser);

void soCollisionSetLogLife(soCollision* collision, soCollisionLog* log, int life, u32 groupIndex);
void soCollisionResetLogTaskId(soCollision* collision, soCollisionLog* log, u32 groupIndex);

soCollisionAttackModuleImpl::soCollisionAttackModuleImpl(soModuleAccesser* moduleAccesser, int taskId, gfTask::Category taskCategory,
                                                         soArray<soCollisionAttackPart>* collisionAttackPart, soArray<soCollisionGroup>* collisionGroupArray,
                                                         soArray<soCollisionAttackAbsolute>* collisionAttackAbsoluteArray, soEventObserverRegistrationDesc* registrationDesc, bool unk8) :
    soStatusEventObserver(registrationDesc->checkStatus() == true ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, (s8)-1),
    soAnimCmdEventObserver(registrationDesc->checkAnimCmd() == true ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, (s8)-1),
    soEventPresenter<soCollisionAttackEventObserver>(registrationDesc->checkCollisionAttack() == true ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, 1, soEventPresenterLocalStore),
    m_moduleAccesser(moduleAccesser),
    m_indirectTeam(moduleAccesser->getTeamModule().getIndirectTeam()),
    m_collisionAttackPart(collisionAttackPart),
    m_collisionAttackAbsoluteArray(collisionAttackAbsoluteArray),
    m_powerMulStatus(1.0f),
    m_powerAdd(0.0f),
    m_powerSpeedStatus(0.0f),
    m_powerMul(1.0f),
    m_powerMul2nd(1.0f),
    m_reactionMul(1.0f),
    m_0x60(1.0f),
    m_collisionGroupArray(collisionGroupArray),
    m_collision(taskId, taskCategory, (int)m_indirectTeam, 0, collisionGroupArray, true) {
    m_indirectTaskId = -1;
    m_isSleep = false;
    unk9c_2 = true;
    m_isRestrict = true;
    unk9c_4 = false;
    unk9c_5 = unk8;
}

soCollisionAttackModule::~soCollisionAttackModule() { }

// TODO: clean up, give variables real names
namespace jj_39928 {
extern "C" void* fn_27_39928(void* p, s32 n) {
    if (p != nullptr && n > 0) {
        operator delete(p);
    }
    return p;
}
}

soCollisionAttackModuleImpl::~soCollisionAttackModuleImpl() { }

// MATCH-ONLY: __restrict, the original moves the reads of the parameter above the member stores; opt_lifetimes off keeps
// one register for the loop counter.
#pragma opt_lifetimes off
void soCollisionAttackModuleImpl::activate(float scale, float lr, int taskId, Vec2f* __restrict pos, u32 situation, bool isRestrict) {
    m_collision.m_taskId = taskId;
    m_pos = *pos;
    static_cast<void>(m_reactionMul == 1.0f); // MATCH-ONLY: no code; puts 1.0f before 0.0f in the literal pool
    m_speed.m_x = m_speed.m_y = 0.0f;
    m_powerMulStatus = 1.0f;
    m_powerAdd = 0.0f;
    m_powerSpeedStatus = 0.0f;
    m_powerMul = 1.0f;
    m_powerMul2nd = 1.0f;
    m_reactionMul = 1.0f;
    m_0x60 = scale;
    m_situation = soCollision::getSituation(situation);
    m_lr = lr;
    m_isInflict = 0;
    m_isInflictStatus = 0;
    m_isSleep = false;
    m_isRestrict = isRestrict;
    m_indirectTaskId = -1;
    int i;
    for (i = 0; i < m_collisionAttackPart->size(); i++) {
        m_collisionAttackPart->at(i).reset();
    }
    int num = m_collisionGroupArray->size();
    for (i = 0; i < num; i++) {
        m_collision.initAbsolute(i);
    }
    for (i = 0; i < m_collisionGroupArray->size(); i++) {
        m_collision.updateGroup(pos->m_x, lr, i);
    }
}
#pragma opt_lifetimes reset

void soCollisionAttackModuleImpl::deactivate() {
    if (!unk9c_5) {
        m_collision.clean();
    } else {
        m_collision.initLogAll();
        m_collision.initPastLogAll(0);
    }
    m_collision.m_taskId = -1;
}

void soCollisionAttackModuleImpl::begin() {
    int num = m_collisionGroupArray->size();
    for (int i = 0; i < num; i++) {
        m_collision.initAbsolute(i);
    }
    unk9c_2 = true;
    unk9c_4 = false;
}

void soCollisionAttackModuleImpl::clearAll() {
    for (int i = 0; i < m_collisionAttackPart->size(); i++) {
        clear(i);
    }
}

void soCollisionAttackModuleImpl::clear(u32 index) {
    if (m_collisionAttackPart->at(index).m_status != soCollisionAttackPart::Status_Inactive) {
        soCollisionAttackPart& part = m_collisionAttackPart->at(index);
        part.m_status = soCollisionAttackPart::Status_Inactive;
        u32 groupIndex = m_collisionAttackPart->at(index).m_groupIndex;
        if (m_collision.isRefLogGroup(groupIndex) == true) {
            m_collision.unUseLogGroup(groupIndex);
        }
    }
}

void soCollisionAttackModuleImpl::sleep(bool isSleep) {
    m_isSleep = isSleep;
    if (!m_isSleep) {
        for (int i = 0; i < m_collisionAttackPart->size(); i++) {
            if (m_collisionAttackPart->at(i).m_status != soCollisionAttackPart::Status_Inactive) {
                m_collisionAttackPart->at(i).resetStatus();
            }
        }
    } else {
        m_collision.initLogAll();
        m_collision.initPastLogAll(0);
    }
}

// TODO: clean up, give variables real names
namespace jj_39EF4 {
struct Data { int abcd[4]; float e; int fghi[4]; float j, k, l; unsigned int tail[4]; };
struct Elem { int active; Data data; };
class Object_vptr_0 { public: virtual void slot0(); virtual Elem* slot1(int); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8(); };
class Object_extra { public: virtual void slot0(); virtual Elem* slot1(int, void*); };
struct Inner { char pad[4]; void* value; };
struct Context { char pad[0xd8]; Inner* inner; };
class soCollisionAttackModuleImpl {
public:
 virtual ~soCollisionAttackModuleImpl(); virtual void fn_27_39AA4(); virtual void deactivate__27soCollisionAttackModuleImplFv(); virtual void begin__27soCollisionAttackModuleImplFv(); virtual void clearAll__27soCollisionAttackModuleImplFv(); virtual void clear__27soCollisionAttackModuleImplFUl(); virtual void sleep__27soCollisionAttackModuleImplFb(); virtual void fn_27_39EF4(); virtual void set__27soCollisionAttackModuleImplFUlUl(int, int);
 char pad04[0x24]; Context* context; char pad2c[4]; Object_vptr_0* array; char pad34[0x2c]; float value; char pad64[4]; char work[0x13]; unsigned char flag; char pad7c[0x20]; unsigned int flags;
};
extern "C" unsigned int allocateCollision__11soCollisionFUlbUl(void*, int, unsigned int, int);
extern "C" void* getCollision__11soCollisionCFUlUl(void*, int, int);
extern "C" void resetStatus__21soCollisionAttackPartFv(Elem*);
extern "C" void set__21soCollisionAttackPartFP12newCollision(Elem*, void*);
extern "C" void initPos__21soCollisionAttackPartFP13soModelModuleP12newCollisionf(Elem*, void*, void*, float);
extern "C" void fn_27_39EF4(soCollisionAttackModuleImpl* self, int index, int arg, Data* data) {
 void* result;
 if (allocateCollision__11soCollisionFUlbUl(self->work, index, data->tail[3] >> 31, arg) == 1) {
  if (self->array->slot1(index)->active != 0) resetStatus__21soCollisionAttackPartFv(self->array->slot1(index));
 }
 result = getCollision__11soCollisionCFUlUl(self->work, index, arg);
 Elem* dst = self->array->slot1(index);
 int a; int b = (a = data->abcd[0], data->abcd[1]);
 dst->data.abcd[0] = a; a = data->abcd[2]; dst->data.abcd[1] = b;
 b = data->abcd[3]; dst->data.abcd[2] = a;
 float f = data->e; dst->data.abcd[3] = b;
 b = data->fghi[0]; dst->data.e = f;
 a = data->fghi[1]; dst->data.fghi[0] = b;
 b = data->fghi[2]; dst->data.fghi[1] = a;
 a = data->fghi[3]; dst->data.fghi[2] = b;
 f = data->j; dst->data.fghi[3] = a;
 float g = data->k; dst->data.j = f;
 f = data->l; dst->data.k = g;
 b = data->tail[0]; dst->data.l = f;
 a = data->tail[1]; dst->data.tail[0] = b;
 b = data->tail[2]; dst->data.tail[1] = a;
 a = data->tail[3]; dst->data.tail[2] = b; dst->data.tail[3] = a;
 self->set__27soCollisionAttackModuleImplFUlUl(index, arg);
 set__21soCollisionAttackPartFP12newCollision(self->array->slot1(index), result);
 self->flag = (data->tail[2] >> 8) & 1;
 if (((self->flags >> 27) & 1) == 1) {
  Inner* inner = self->context->inner; void* value = inner->value;
  Elem* e2 = ((Object_extra*)self->array)->slot1(index, inner);
  initPos__21soCollisionAttackPartFP13soModelModuleP12newCollisionf(e2, value, result, self->value);
 }
}
}

void soCollisionAttackModuleImpl::set(u32 index, u32 groupIndex) {
    if (m_collisionAttackPart->at(index).m_status != soCollisionAttackPart::Status_Inactive &&
        (int)groupIndex == m_collisionAttackPart->at(index).m_groupIndex) {
        return;
    }
    m_collisionAttackPart->at(index).resetStatus();
    m_collisionAttackPart->at(index).m_groupIndex = groupIndex;
    m_collision.initLog(groupIndex);
    int i;
    int currentGroup = m_collisionAttackPart->at(index).m_groupIndex;
    if (m_collision.isRefLogGroup(currentGroup) != true || m_collision.isUseLogGroup(currentGroup) != true) {
        for (i = 0; i < m_collisionAttackPart->size(); ++i) {
            if (m_collisionAttackPart->at(i).m_status != soCollisionAttackPart::Status_Inactive &&
                i != (int)index && currentGroup == m_collisionAttackPart->at(i).m_groupIndex) {
                goto groupReady;
            }
        }
        m_collision.initPastLog(currentGroup, true);
    }
groupReady:
    if (m_collision.isRefLogGroup(groupIndex) == true) {
        m_collision.useLogGroup(groupIndex);
    }
}

// MATCH-ONLY: __restrict, the original interleaves the reads of the record with the stores.
void soCollisionAttackModuleImpl::setAbsolute(u32 index, u32 groupIndex, soCollisionAttackAbsoluteData* __restrict attackData) {
    m_collisionAttackAbsoluteArray->at(index).m_groupIndex = groupIndex;
    soCollisionAttackAbsolute& absolute = m_collisionAttackAbsoluteArray->at(index);
    absolute.m_attackData.m_power = attackData->m_power;
    absolute.m_attackData.m_offsetPos.m_x = absolute.m_attackData.m_offsetPos.m_y = absolute.m_attackData.m_offsetPos.m_z;
    absolute.m_attackData.m_size = 0.0f;
    absolute.m_attackData.m_vector = attackData->m_vector;
    absolute.m_attackData.m_reactionEffect = attackData->m_reactionEffect;
    absolute.m_attackData.m_reactionFix = attackData->m_reactionFix;
    absolute.m_attackData.m_reactionAdd = attackData->m_reactionAdd;
    absolute.m_attackData.m_slipChance = attackData->m_slipChance;
    absolute.m_attackData.m_hitStopFrame = attackData->m_hitStopFrame;
    absolute.m_attackData.m_hitStopDelay = attackData->m_hitStopDelay;
    absolute.m_attackData.m_nodeIndex = 0;
    absolute.m_attackData.m_targetCategory = 0;
    absolute.m_attackData.m_targetSituation = 0;
    absolute.m_attackData.m_targetLr = 0;
    absolute.m_attackData.m_targetPart = 0;
    absolute.m_attackData.m_attribute = attackData->m_attribute;
    absolute.m_attackData.m_soundLevel = attackData->m_soundLevel;
    absolute.m_attackData.m_soundAttribute = attackData->m_soundAttribute;
    absolute.m_attackData.m_setOffKind = 0;
    absolute.m_attackData.m_noScale = 0;
    absolute.m_attackData.m_isShieldable = 0;
    absolute.m_attackData.m_isReflectable = 0;
    absolute.m_attackData.m_isAbsorbable = 0;
    absolute.m_attackData.m_subShield = 0;
    absolute.m_attackData.m_serialHitFrame = 0;
    absolute.m_attackData.m_isDirect = 1;
    absolute.m_attackData.m_isInvalidInvincible = 0;
    absolute.m_attackData.m_isInvalidXlu = 0;
    absolute.m_attackData.m_lrCheck = attackData->m_lrCheck;
    absolute.m_attackData.m_shapeType = 1;
    absolute.m_attackData.m_isCatch = attackData->unk20_17; // HYPOTHESIS: the catch flag of the record
    absolute.m_attackData.m_noTeam = 0;
    absolute.m_attackData.m_noHitStop = attackData->m_noHitStop;
    absolute.m_attackData.m_noEffect = attackData->m_noEffect;
    absolute.m_attackData.m_noTransaction = 0;
    absolute.m_attackData.m_region = attackData->m_region;
    soCollisionAttackAbsolute& attack = m_collisionAttackAbsoluteArray->at(index);
    attack.m_isAttack = true;
}

void soCollisionAttackModuleImpl::setWhole(u32 index, bool isWhole) {
    m_collision.getCollision(index, m_collisionAttackPart->at(index).m_groupIndex)->m_isInfinite = isWhole;
}

bool soCollisionAttackModuleImpl::isAttack(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return m_collisionAttackAbsoluteArray->at(index).m_isAttack;
    } else {
        bool isAttack = false;
        if (m_collisionAttackPart->at(index).m_status != soCollisionAttackPart::Status_Inactive && !m_isSleep) {
            isAttack = true;
        }
        return isAttack;
    }
}

bool soCollisionAttackModuleImpl::isInvalidInvincible(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return true;
    }
    return m_collisionAttackPart->at(index).m_attackData.m_isInvalidInvincible;
}

bool soCollisionAttackModuleImpl::isInvalidXlu(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return true;
    }
    return m_collisionAttackPart->at(index).m_attackData.m_isInvalidXlu;
}

void soCollisionAttackModuleImpl::setPosX(u32 index, float posX) {
    m_collision.setPosX(posX, m_collisionAttackPart->at(index).m_groupIndex);
}

float soCollisionAttackModuleImpl::getPosX(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return m_pos.m_x;
    }
    return m_collision.getPosX(m_collisionAttackPart->at(index).m_groupIndex);
}

void soCollisionAttackModuleImpl::setPower(u32 index, int power, bool isAbsolute) {
    if (isAbsolute == true) {
        m_collisionAttackAbsoluteArray->at(index).m_attackData.m_power = power;
    } else {
        m_collisionAttackPart->at(index).m_attackData.m_power = power;
    }
}

void soCollisionAttackModuleImpl::setVector(u32 index, int vector) {
    m_collisionAttackPart->at(index).m_attackData.m_vector = vector;
}

float soCollisionAttackModuleImpl::getSize(u32 index) {
    return m_collisionAttackPart->at(index).m_attackData.m_size;
}

void soCollisionAttackModuleImpl::setSize(u32 index, float size) {
    m_collisionAttackPart->at(index).m_attackData.m_size = size;
}

void soCollisionAttackModuleImpl::setTargetCategory(u32 index, soCollision::CategoryMask categoryMask) {
    m_collisionAttackPart->at(index).setTargetCategory(categoryMask);
}

float soCollisionAttackModuleImpl::getBasePower(u32 index, bool isAbsolute) {
    soCollisionAttackData* attackData = getData(index, isAbsolute);
    float power = m_powerAdd + m_powerMulStatus * (m_powerMul2nd * (attackData->m_power * m_powerMul));
    if (0.0f != m_powerSpeedStatus) {
        power += m_powerSpeedStatus * m_speed.length();
    }
    power *= static_cast<soAbnormalModule*>(m_moduleAccesser->m_enumerationStart->m_abnormalModule)->getAttackPowerMul();
    power *= m_moduleAccesser->getParamCustomizeModule().getAttackPowerMul(attackData);
    float reflectMul = m_moduleAccesser->getReflectModule().getAttackMul();
    if (1.0f != reflectMul) {
        power *= reflectMul;
        if (!g_soCollisionManager) {
            g_soCollisionManager = new (Heaps::System) soCollisionManager;
        }
        if (power > lbl_27_data_4B84) {
            power = lbl_27_data_4B84;
        }
    }
    return power;
}

float soCollisionAttackModuleImpl::getPower(u32 index, bool isAbsolute) {
    float power = getBasePower(index, isAbsolute);
    if (power < 0.0f) {
        power = 0.0f;
    }
    return power;
}

// TODO: clean up, give variables real names
namespace jj_3A960 {
struct Result {
    char padding[0x88];
    unsigned int value;
};

struct Interface {
    virtual ~Interface();
    virtual Result* get() const = 0;
};

struct Object {
    char padding[0x30];
    Interface* interface;
};

extern "C" unsigned int fn_27_3A960(const Object* object) {
    return object->interface->get()->value;
}
}

int soCollisionAttackModuleImpl::getReactionEffect(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionEffect;
    }
    return m_collisionAttackPart->at(index).m_attackData.m_reactionEffect;
}

void soCollisionAttackModuleImpl::setReactionEffect(u32 index, int reactionEffect, bool isAbsolute) {
    if (isAbsolute == true) {
        m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionEffect = reactionEffect;
    } else {
        m_collisionAttackPart->at(index).m_attackData.m_reactionEffect = reactionEffect;
    }
}

int soCollisionAttackModuleImpl::getReactionFix(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionFix;
    }
    return m_collisionAttackPart->at(index).m_attackData.m_reactionFix;
}

void soCollisionAttackModuleImpl::setReactionFix(u32 index, int reactionFix, bool isAbsolute) {
    if (isAbsolute == true) {
        m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionFix = reactionFix;
    } else {
        m_collisionAttackPart->at(index).m_attackData.m_reactionFix = reactionFix;
    }
}

int soCollisionAttackModuleImpl::getReactionAdd(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionAdd;
    }
    return m_collisionAttackPart->at(index).m_attackData.m_reactionAdd;
}

void soCollisionAttackModuleImpl::setReactionAdd(u32 index, int reactionAdd, bool isAbsolute) {
    if (isAbsolute == true) {
        m_collisionAttackAbsoluteArray->at(index).m_attackData.m_reactionAdd = reactionAdd;
    } else {
        m_collisionAttackPart->at(index).m_attackData.m_reactionAdd = reactionAdd;
    }
}

// TODO: clean up, give variables real names
namespace jj_3ABC8 {
extern const float lbl_27_rodata_498;

class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual float slot13();
};

struct Modules {
    char padding[0xC4];
    Object_vptr_0* module;
};

struct Owner {
    char padding[0xD8];
    Modules* modules;
};

struct Object {
    char padding[0x28];
    Owner* owner;
    char padding2[0x30];
    float factor;
};

extern "C" float fn_27_3ABC8(const Object* self) {
    float scale = lbl_27_rodata_498;
    Object_vptr_0* module = self->owner->modules->module;
    scale *= module->slot13();
    return scale * self->factor;
}
}

// TODO: clean up, give variables real names
namespace jj_3AC30 {
struct Vec3 {
    float x, y, z;

    Vec3(const Vec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct ResultA {
    unsigned char pad[0x44];
    Vec3 value;
};

struct ResultB {
    unsigned char pad[0x88];
    unsigned int val;
};

struct IfaceA {
    virtual void vf0() = 0;
    virtual ResultA* vf1(unsigned int) = 0;
};

struct IfaceB {
    virtual void vf0() = 0;
    virtual ResultB* vf1(unsigned int) = 0;
};

struct ObjC {
    unsigned char pad[0x30];

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual Vec3 get() = 0;
};

struct Work {
    unsigned char pad[0x30];
    IfaceB* field30;
    IfaceA* field34;
    unsigned char pad2[0x30];
    unsigned int field68;
};

extern "C" ObjC* getCollision__11soCollisionCFUlUl(void*, unsigned int, unsigned int);

extern "C" Vec3 fn_27_3AC30(
    Work* arg1, unsigned int arg2, unsigned int arg3)
{
    if (arg3 == 1U) {
        ResultA* r = arg1->field34->vf1(arg2);
        return r->value;
    } else {
        ResultB* rb = arg1->field30->vf1(arg2);
        ObjC* obj = getCollision__11soCollisionCFUlUl(&arg1->field68, arg2, rb->val);
        return obj->get();
    }
}
}

soCollisionAttackData* soCollisionAttackModuleImpl::getData(u32 index, bool isAbsolute) {
    if (isAbsolute == true) {
        return &m_collisionAttackAbsoluteArray->at(index).m_attackData;
    }
    return &m_collisionAttackPart->at(index).m_attackData;
}

bool soCollisionAttackModuleImpl::setOffset(u32 index, Vec3f* offsetPos) {
    if (m_collisionAttackPart->at(index).m_status == soCollisionAttackPart::Status_Inactive) {
        return false;
    }
    m_collisionAttackPart->at(index).m_attackData.m_offsetPos = *offsetPos;
    return true;
}

bool soCollisionAttackModuleImpl::setOffsetFromNode(u32 index, int node) {
    if (m_collisionAttackPart->at(index).m_status == soCollisionAttackPart::Status_Inactive) {
        return false;
    }
    soCollisionAttackData attackData = m_collisionAttackPart->at(index).m_attackData;
    Matrix nodeMatrix(true);
    m_moduleAccesser->getModelModule().getNodeLocalMtxFromNode(attackData.m_nodeIndex, node, &nodeMatrix, false);
    float offsetZ = nodeMatrix.m[2][3];
    float offsetY = nodeMatrix.m[1][3];
    float offsetX = nodeMatrix.m[0][3];
    Vec3f offset(offsetX, offsetY, offsetZ);
    return setOffset(index, &offset);
}

void soCollisionAttackModuleImpl::setNode(u32 index, int node) {
    m_collisionAttackPart->at(index).m_attackData.m_nodeIndex = node;
}

// TODO: clean up, give variables real names
namespace jj_3AF7C {
struct Vec3 {
    float x, y, z;
};

struct Data {
    char pad0[0x40];
    int value;
    Vec3 position;
    char pad50[8];
    int enabled;
    short kind;
    unsigned char flags;
    unsigned char index;
    void* handle;
    unsigned char state;
};

struct Provider {
    virtual void v0();
    virtual Data* get(int);
};

struct ProviderNoArg {
    virtual void v0();
    virtual Data* get();
};

struct Object {
    char pad0[0x34];
    Provider* provider;
    char pad38[0x30];
    char target[4];
};

extern "C" void soCollisionAddAbsolute__FP11soCollisionUlPv(void*, void*, void*);

extern "C" void fn_27_3AF7C(
    Object* self,
    int index,
    const Vec3* position,
    int value,
    int kind,
    int flags
) {
    if (((ProviderNoArg*)self->provider)->get()->state == 1) {
        Data* data = self->provider->get(index);
        data->value = value;
        data->enabled = 1;
        data->kind = kind;
        data->flags = flags;
        data->index = index;
        data->position = *position;
        soCollisionAddAbsolute__FP11soCollisionUlPv(
            self->target,
            self->provider->get(index)->handle,
            &self->provider->get(index)->value
        );
    }
}
}

void soCollisionAttackModuleImpl::hitAbsolute(u32 index, int nodeId, int targetTaskId, int targetGroup, int targetNo) {
    int correctNodeId = m_moduleAccesser->getModelModule().getCorrectNodeId(nodeId);
    Vec3f nodeGlobalPos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(correctNodeId, false);
    hitAbsolute(index, &nodeGlobalPos, targetTaskId, targetGroup, targetNo);
}

void soCollisionAttackModuleImpl::hitAbsolute(u32 index, const char* nodeName, int targetTaskId, int targetGroup, int targetNo) {
    int nodeId = m_moduleAccesser->getModelModule().getNodeId(nodeName);
    hitAbsolute(index, nodeId, targetTaskId, targetGroup, targetNo);
}

// TODO: clean up, give variables real names
namespace jj_3B1A8 {
extern "C" {
extern void* g_soCollisionManager;
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__18soCollisionManagerFv(void*);
s32 getSituation__11soCollisionFi(s32);
void initCheck__11soCollisionFUl(void*, s32);
void updateGroup__11soCollisionFffUl(void*, s32, float, float);
void updatePastLog__11soCollisionFbUl(void*, s32, s32);
void* getCollision__11soCollisionCFUlUl(void*, s32, s32, void*);
void addCheckList__11soCollisionFv(void*);
}
class soCollisionAttackModuleImpl {
public:
    virtual ~soCollisionAttackModuleImpl();
    virtual void fn_27_39AA4();
    virtual void deactivate__27soCollisionAttackModuleImplFv();
    virtual void begin__27soCollisionAttackModuleImplFv();
    virtual void clearAll__27soCollisionAttackModuleImplFv();
    virtual void clear__27soCollisionAttackModuleImplFUl();
    virtual void sleep__27soCollisionAttackModuleImplFb();
    virtual void fn_27_39EF4();
    virtual void set__27soCollisionAttackModuleImplFUlUl();
    virtual s32 fn_27_3A270();
};
class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void* slot1(s32);
    virtual void slot2();
    virtual s32 slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
};
extern "C" void fn_27_3B1A8(void* self, void* vec1, s32 index, void* vec2, float f0, float f1) {
    unsigned char* base = (unsigned char*)self;
    u32 flags = *(u32*)(base + 0x9c);
    if (((flags >> 29) & 1) == 1) {
        float b;
        float a;
        a = *(float*)vec2;
        b = *(float*)((unsigned char*)vec2 + 4);
        *(float*)(base + 0x40) = a;
        *(float*)(base + 0x44) = b;
    }
    float d;
    float c;
    c = *(float*)vec1;
    d = *(float*)((unsigned char*)vec1 + 4);
    *(float*)(base + 0x38) = c;
    *(float*)(base + 0x3c) = d;
    *(float*)(base + 0x60) = f0;
    *(s32*)(base + 0x88) = getSituation__11soCollisionFi(index);
    *(float*)(base + 0x8c) = f1;
    flags = *(u32*)(base + 0x9c);
    if (((flags >> 30) & 1) != 1) {
        s32 i;
        s32 val;
        u32 flag;
        flag = 0;
        val = (*(soCollisionAttackModuleImpl**)((unsigned char*)(*(void**)((unsigned char*)(*(void**)(base + 0x28)) + 0xd8)) + 0x44))->fn_27_3A270();
        s32 cnt = (*(Object_vptr_0**)(base + 0x64))->slot3();
        i = 0;
        while (i < cnt) {
            initCheck__11soCollisionFUl(base + 0x68, i);
            updateGroup__11soCollisionFffUl(base + 0x68, i, *(float*)vec1, f1);
            updatePastLog__11soCollisionFbUl(base + 0x68, val, i);
            i++;
        }
        cnt = (*(Object_vptr_0**)(base + 0x30))->slot3();
        s32 val2;
        unsigned char* item;
        s32 j = 0;
        while (j < cnt) {
            item = (unsigned char*)(*(Object_vptr_0**)(base + 0x30))->slot1(j);
            if (*(s32*)item) {
                void* p2 = *(void**)((unsigned char*)(*(void**)(base + 0x28)) + 0xd8);
                val2 = *(s32*)((unsigned char*)p2 + 4);
                void* res = getCollision__11soCollisionCFUlUl(base + 0x68, j, *(s32*)(item + 0x88), p2);
                float amount = *(float*)(base + 0x60);
                u32 r = ((soCollisionAttackPart*)item)->update(amount, (soModelModule*)val2, (newCollision*)res,
                                                               *(s32*)(base + 0x88), 0, NULL, NULL);
                if (r == 1)
                    flag = 1;
            }
            j++;
        }
        if (flag == 1 || *(unsigned char*)(base + 0x7a) == 1) {
            if (!g_soCollisionManager) {
                void* mem = __nw__FUlQ25Heaps8HeapType(0x1508, 2);
                if (mem)
                    mem = __ct__18soCollisionManagerFv(mem);
                g_soCollisionManager = mem;
            }
            s32 bss_flag = *(s32*)((unsigned char*)g_soCollisionManager + 0xb4);
            if (!(bss_flag & 1) || !((*(s32*)(base + 0x9c) >> 28) & 1))
                addCheckList__11soCollisionFv(base + 0x68);
        }
    }
    *(u32*)(base + 0x9c) |= 0x08000000;
}
}

void soCollisionAttackModuleImpl::checkLog() {
    m_isInflict = 0;
    soInstanceManagerFullProperty<soCollisionAttackEventObserver*>* list = getObserverList();
    int num = m_collisionGroupArray->size();
    for (int i = 0; i < num; i++) {
        nw4r::ut::List* logList = static_cast<nw4r::ut::List*>(m_collision.getLogList(i));
        soCollisionLog* log = static_cast<soCollisionLog*>(nw4r::ut::List_GetNext(logList, NULL));
        while (log != NULL) {
            soCollisionLog* next = static_cast<soCollisionLog*>(nw4r::ut::List_GetNext(logList, log));
            if (log->m_kind != 5 && (log->m_kind != 1 || log->_41 != true)) {
                float power = getPower(log->m_damageIndex, log->m_isAbsolute);
                if (static_cast<soGlowModule*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->isGlow() == true) {
                    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(log->m_taskCategory), log->m_taskId);
                    if (task != NULL) {
                        soGlowModule* glowModule = static_cast<soGlowModule*>(soExternalValueAccesser::getGlowModule(&dynamic_cast<StageObject&>(*task)));
                        if (glowModule->isGlow() == true) {
                            power = glowModule->modifyPower(power, getData(log->m_damageIndex, log->m_isAbsolute), m_moduleAccesser->m_enumerationStart->m_glowModule);
                        }
                    }
                }
                for (int j = 0; j < (int)list->size(); j++) {
                    list->atIndex(j)->notifyEventCollisionAttack(power, log, m_moduleAccesser);
                }
                if (static_cast<u32>(log->m_taskId) != 0xFFFFFFFF) {
                    int life = 1;
                    if (log->m_kind != 3) {
                        life = m_collisionAttackPart->at(log->m_damageIndex).m_attackData.m_serialHitFrame;
                    }
                    soCollisionSetLogLife(&m_collision, log, life, i);
                    m_isInflict |= 1 << log->m_kind;
                } else {
                    m_collision.invalidLog(log, i);
                }
            } else {
                m_collision.invalidLog(log, i);
            }
            log = next;
        }
    }
    m_isInflictStatus |= m_isInflict;
}

bool soCollisionAttackModuleImpl::check() {
    if (m_isInflict == 0) {
        return false;
    }
    soInstanceManagerFullProperty<soCollisionAttackEventObserver*>* list = getObserverList();
    bool result = false;
    for (int i = 0; i < (int)list->size(); i++) {
        if (list->atIndex(i)->notifyEventCollisionAttackCheck(m_isInflict) == true) {
            result = true;
        }
    }
    return result;
}

// TODO: clean up, give variables real names
namespace jj_3BA38 {
extern "C" s32 notifyEventCollisionAttackCheck__30soCollisionAttackEventObserverFUl(void) {
    return 0x0;
}
}

void soCollisionAttackModuleImpl::refLogGroup(u32 groupIndex, u32 logGroupIndex) {
    m_collision.refLogGroup(groupIndex, logGroupIndex);
}

void soCollisionAttackModuleImpl::unRefLogGroup(u32 groupIndex) {
    m_collision.unRefLogGroup(groupIndex);
}

int soCollisionAttackModuleImpl::getIndirectTeamNo() {
    return m_indirectTeam->getIndirectNo();
}

void soCollisionAttackModuleImpl::setIndirectInfo(int indirectTaskId, int teamNo) {
    m_indirectTaskId = indirectTaskId;
    m_indirectTeam->setIndirectNo(teamNo);
}

void soCollisionAttackModuleImpl::addPastLog(void* module, u32 index, u32 groupIndex) {
    soCollision* collision = static_cast<soCollisionAttackModule*>(module)->getCollision();
    if (collision != 0) {
        m_collision.addPastLog(collision, index, groupIndex);
    }
}

void soCollisionAttackModuleImpl::invalidLog(soCollisionLog* collisionLog, u32 groupIndex) {
    soCollisionResetLogTaskId(&m_collision, collisionLog, groupIndex);
}

// TODO: clean up, give variables real names
namespace jj_3BAFC {
typedef unsigned char u8;
typedef unsigned int u32;

class Mode {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned int slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual float slot26(void* data, Mode* mode, float value);
};

class soCollisionAttackModuleImpl {
public:
    virtual ~soCollisionAttackModuleImpl();
    virtual void fn_27_39AA4();
    virtual void deactivate__27soCollisionAttackModuleImplFv();
    virtual void begin__27soCollisionAttackModuleImplFv();
    virtual void clearAll__27soCollisionAttackModuleImplFv();
    virtual void clear__27soCollisionAttackModuleImplFUl();
    virtual void sleep__27soCollisionAttackModuleImplFb();
    virtual void fn_27_39EF4();
    virtual void set__27soCollisionAttackModuleImplFUlUl();
    virtual void fn_27_3A270();
    virtual void fn_27_3AF7C();
    virtual void hitAbsolute__27soCollisionAttackModuleImplFUliiii();
    virtual void hitAbsolute__27soCollisionAttackModuleImplFUlPCciii();
    virtual void setWhole__27soCollisionAttackModuleImplFUlb();
    virtual void isAttack__27soCollisionAttackModuleImplFUlb();
    virtual void isInvalidInvincible__27soCollisionAttackModuleImplFUlb();
    virtual void isInvalidXlu__27soCollisionAttackModuleImplFUlb();
    virtual void setPower__27soCollisionAttackModuleImplFUlib();
    virtual void setVector__27soCollisionAttackModuleImplFUli();
    virtual void getSize__27soCollisionAttackModuleImplFUl();
    virtual void setSize__27soCollisionAttackModuleImplFUlf();
    virtual void setTargetCategory__27soCollisionAttackModuleImplFUlUl();
    virtual void setOffset__27soCollisionAttackModuleImplFUlP5Vec3f();
    virtual void setOffsetFromNode__27soCollisionAttackModuleImplFUli();
    virtual void setNode__27soCollisionAttackModuleImplFUli();
    virtual void fn_27_3A75C();
    virtual float getPower(u8 index, u8 unk);
    virtual void fn_27_3A960();
    virtual void getReactionEffect__27soCollisionAttackModuleImplFUlb();
    virtual void setReactionEffect__27soCollisionAttackModuleImplFUlib();
    virtual void getReactionFix__27soCollisionAttackModuleImplFUlb();
    virtual void setReactionFix__27soCollisionAttackModuleImplFUlib();
    virtual void getReactionAdd__27soCollisionAttackModuleImplFUlb();
    virtual void setReactionAdd__27soCollisionAttackModuleImplFUlib();
    virtual void fn_27_3ABC8();
    virtual void setPosX__27soCollisionAttackModuleImplFUlf();
    virtual void getPosX__27soCollisionAttackModuleImplFUlb();
    virtual float getPosX();
    virtual void fn_27_3AC30();
    virtual void getSpeedX__27soCollisionAttackModuleImplFv();
    virtual void getSpeed__27soCollisionAttackModuleImplFv();
    virtual void setSpeed__27soCollisionAttackModuleImplFP5Vec2f();
    virtual void* getData(u8 index, u8 unk);
    virtual void setPowerMulStatus__27soCollisionAttackModuleImplFf();
    virtual void getPowerMulStatus__27soCollisionAttackModuleImplFv();
    virtual void setPowerAddStatus__27soCollisionAttackModuleImplFf();
    virtual void getPowerSpeedStatus__27soCollisionAttackModuleImplFv();
    virtual void setPowerSpeedStatus__27soCollisionAttackModuleImplFf();
    virtual void setPowerMul__27soCollisionAttackModuleImplFf();
    virtual void getPowerMul__27soCollisionAttackModuleImplFv();
    virtual void setPowerMul2nd__27soCollisionAttackModuleImplFf();
    virtual void getPowerMul2nd__27soCollisionAttackModuleImplFv();
    virtual void setReactionMul__27soCollisionAttackModuleImplFf();
    virtual void getLr__27soCollisionAttackModuleImplFv();
    virtual void getPartSize__27soCollisionAttackModuleImplFv();
    virtual void fn_27_3B1A8();
    virtual void fn_27_3B3DC();
    virtual void check__27soCollisionAttackModuleImplFv();
    virtual void refLogGroup__27soCollisionAttackModuleImplFUlUl();
    virtual void unRefLogGroup__27soCollisionAttackModuleImplFUl();
    virtual void isInflict__27soCollisionAttackModuleImplFv();
    virtual void isInflictStatus__27soCollisionAttackModuleImplFv();
    virtual void setIndirectInfo__27soCollisionAttackModuleImplFii();
    virtual void getIndirectTaskId__27soCollisionAttackModuleImplFv();
    virtual void getIndirectTeamNo__27soCollisionAttackModuleImplFv();
    virtual void getCollision__27soCollisionAttackModuleImplFv();
    virtual void addPastLog__27soCollisionAttackModuleImplFPvUlUl();
    virtual void invalidLog(void* log, u32 groupIndex);
};

struct Modules {
    char pad[0xC8];
    Mode* mode;
};

struct Access {
    char pad[0xD8];
    Modules* modules;
};

struct Entry {
    char pad[0x24];
    unsigned char arg24;
    char pad25[2];
    unsigned char arg27;
};

extern "C" {
extern float lbl_27_rodata_498;
void* getCollisionAttackModule__23soExternalValueAccesserFP11StageObject(void*);
void* getGlowModule__23soExternalValueAccesserFP11StageObject(void*);
float getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(void* accesser, u32 id, u32 index);

int fn_27_3BAFC(soCollisionAttackModuleImpl* self, Access* accesser, void* task,
                Entry* entry, float* out1, float* out2, float value)
{
    soCollisionAttackModuleImpl* attack = (soCollisionAttackModuleImpl*)getCollisionAttackModule__23soExternalValueAccesserFP11StageObject(task);
    float power = attack->getPower(entry->arg24, entry->arg27);
    Mode* mode = (Mode*)getGlowModule__23soExternalValueAccesserFP11StageObject(task);
    if (mode->slot6() == 1) {
        if (((Mode*)accesser->modules->mode)->slot6() == 1) {
            power = ((Mode*)accesser->modules->mode)->slot26(
                attack->getData(entry->arg24, entry->arg27), mode, power);
        }
    }
    float limit = getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(accesser, 0x7f5, 0);
    if (value - limit < power) {
        if (power > value) {
            value = power;
        }
        if (value > *out1) {
            *out1 = value;
            float attackPos = attack->getPosX();
            float selfPos = self->getPosX();
            *out2 = (selfPos < attackPos) ? 1.0f : -1.0f;
        }
    } else {
        self->invalidLog(entry, 0);
        return 0;
    }
    return 1;
}
}
}

float soCollisionAttackModuleImpl::getPosX() {
    return m_pos.m_x;
}

// Attack anim cmds (group 6 of the scripts' collision commands).
// HYPOTHESIS: the local names; types 9, 25 and 26 carry a rate behind some of the values, which the last argument scales.
bool soCollisionAttackModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x30) {
        return false;
    }
    switch (acmd->getType()) {
    case 0:
    case 21: {
        soCollisionAttackData data;
        u32 index = -1;
        u32 groupIndex = -1;
        if (acmd->getType() == 21) {
            extractAnimCmd(acmd, &data, &index, &groupIndex, moduleAccesser);
        } else {
            fn_27_41244(soGeneralFlag<bool>(false), acmd, &data, &index, &groupIndex, moduleAccesser);
        }
        set(index, groupIndex, &data);
        return true;
    }
    case 43:
    case 44: {
        soCollisionAttackData data;
        u32 index = -1;
        u32 groupIndex = -1;
        if (acmd->getType() == 44) {
            extractAnimCmd(acmd, &data, &index, &groupIndex, moduleAccesser);
        } else {
            fn_27_41244(soGeneralFlag<bool>(false), acmd, &data, &index, &groupIndex, moduleAccesser);
        }
        set(index, groupIndex, &data);
        if (moduleAccesser->getLinkModule().isLink(0)) {
            // MATCH-ONLY: declared ahead of the parent, which gives the two registers of the original.
            int parentTaskId;
            StageObject* parent = moduleAccesser->getLinkModule().getParent(0);
            parentTaskId = parent->m_taskId;
            setIndirectInfo(parentTaskId, soExternalValueAccesser::getTeamNo(parent));
            addPastLog(soExternalValueAccesser::getCollisionAttackModule(parent), 0, groupIndex);
        } else {
            soDamageAttackerInfo* info = moduleAccesser->getDamageModule().getAttackerInfo();
            if (static_cast<u32>(info->m_indirectTaskId) != 0xFFFFFFFF) {
                gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(info->m_indirectTaskCategory), info->m_indirectTaskId);
                if (task != NULL) {
                    int attackerTaskId = info->m_indirectTaskId;
                    setIndirectInfo(attackerTaskId, soExternalValueAccesser::getTeamNo(&dynamic_cast<StageObject&>(*task)));
                    task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(info->m_directTaskCategory), info->m_directTaskId);
                    if (task != NULL) {
                        addPastLog(soExternalValueAccesser::getCollisionAttackModule(&dynamic_cast<StageObject&>(*task)), 0, groupIndex);
                    }
                }
            }
        }
        return true;
    }
    case 9: {
        bool isRate = acmd->getType() == 9;
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        soCollisionAttackData data;
        float powerRate;
        float reactionEffectRate;
        float reactionFixRate;
        float reactionAddRate;
        float sizeRate;
        acCmdArg arg = acGetCmdArg(args, 0);
        int index = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int groupIndex = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        s32 node = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_nodeIndex = moduleAccesser->getModelModule().getCorrectNodeId(node);
        if (arg.getArgType() == 0) {
            data.m_power = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_power = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (isRate == true) {
            powerRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        if (arg.getArgType() == 0) {
            data.m_vector = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_vector = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        data.m_reactionEffect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionEffectRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionFix = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionFixRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionAdd = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionAddRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_size = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            sizeRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_offsetPos.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_offsetPos.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_offsetPos.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_attribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_slipChance = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopFrame = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopDelay = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_setOffOn = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_setOffThru = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_subShield = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundLevel = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundAttribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_targetSituation = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isDirect = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_region = arg.getIntData();
        data.m_targetCategory = soCollision::CATEGORY_MASK_ALL;
        data.m_targetLr = 0;
        data.m_targetPart = soCollision::PART_MASK_ALL;
        data.m_noScale = 0;
        data.m_isShieldable = 1;
        data.m_isReflectable = 0;
        data.m_isAbsorbable = 0;
        data.m_serialHitFrame = 0;
        data.m_isInvalidInvincible = 0;
        data.m_isInvalidXlu = 0;
        data.m_lrCheck = 0;
        data.m_isCatch = 0;
        data.m_noTeam = 0;
        data.m_noHitStop = 0;
        data.m_noEffect = 0;
        data.m_noTransaction = 0;
        data.m_shapeType = 0;
        if (isRate == true) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float value;
            if (arg.getArgType() == 1) {
                value = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (powerRate != 0.0f) {
                data.m_power += powerRate * value;
            }
            if (reactionEffectRate != 0.0f) {
                data.m_reactionEffect += reactionEffectRate * value;
            }
            if (reactionFixRate != 0.0f) {
                data.m_reactionFix += reactionFixRate * value;
            }
            if (reactionAddRate != 0.0f) {
                data.m_reactionAdd += reactionAddRate * value;
            }
            if (sizeRate != 0.0f) {
                data.m_size += sizeRate * value;
            }
        }
        set(index, groupIndex, &data);
        return true;
    }
    case 25: {
        bool isRate = acmd->getType() == 25;
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        soCollisionAttackData data;
        float powerRate;
        float reactionEffectRate;
        float reactionFixRate;
        float reactionAddRate;
        float sizeRate;
        acCmdArg arg = acGetCmdArg(args, 0);
        int index = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int groupIndex = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        s32 node = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_nodeIndex = moduleAccesser->getModelModule().getCorrectNodeId(node);
        if (arg.getArgType() == 0) {
            data.m_power = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_power = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (isRate == true) {
            powerRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        if (arg.getArgType() == 0) {
            data.m_vector = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_vector = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        data.m_reactionEffect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionEffectRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionFix = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionFixRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionAdd = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionAddRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_size = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            sizeRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_offsetPos.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_offsetPos.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_offsetPos.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_attribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_slipChance = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopFrame = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopDelay = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_setOffOn = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_setOffThru = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_subShield = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundLevel = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundAttribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_targetSituation = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isDirect = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_region = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_targetCategory = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_targetLr = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_targetPart = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noScale = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isShieldable = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isReflectable = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isAbsorbable = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_serialHitFrame = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isInvalidInvincible = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isInvalidXlu = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_lrCheck = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_isCatch = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noTeam = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noHitStop = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noEffect = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noTransaction = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_shapeType = arg.getIntData();
        if (isRate == true) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float value;
            if (arg.getArgType() == 1) {
                value = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (powerRate != 0.0f) {
                data.m_power += powerRate * value;
            }
            if (reactionEffectRate != 0.0f) {
                data.m_reactionEffect += reactionEffectRate * value;
            }
            if (reactionFixRate != 0.0f) {
                data.m_reactionFix += reactionFixRate * value;
            }
            if (reactionAddRate != 0.0f) {
                data.m_reactionAdd += reactionAddRate * value;
            }
            if (sizeRate != 0.0f) {
                data.m_size += sizeRate * value;
            }
        }
        set(index, groupIndex, &data);
        return true;
    }
    case 14:
    case 26: {
        bool isRate = acmd->getType() == 26;
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        soCollisionAttackAbsoluteData data;
        data.m_slipChance = 1.0f;
        data.m_hitStopFrame = 1.0f;
        data.m_hitStopDelay = 1.0f;
        data.unk20_17 = 0;
        float powerRate;
        float reactionEffectRate;
        float reactionFixRate;
        float reactionAddRate;
        acCmdArg arg = acGetCmdArg(args, 0);
        int index = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int groupIndex = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (arg.getArgType() == 0) {
            data.m_power = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_power = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (isRate == true) {
            powerRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        if (arg.getArgType() == 0) {
            data.m_vector = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            data.m_vector = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        data.m_reactionEffect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionEffectRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionFix = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionFixRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_reactionAdd = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (isRate == true) {
            reactionAddRate = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        data.m_attribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_slipChance = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopFrame = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_hitStopDelay = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundLevel = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_soundAttribute = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_lrCheck = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noHitStop = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_noEffect = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        data.m_region = arg.getIntData();
        if (isRate == true) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float value;
            if (arg.getArgType() == 1) {
                value = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (powerRate != 0.0f) {
                data.m_power += powerRate * value;
            }
            if (reactionEffectRate != 0.0f) {
                data.m_reactionEffect += reactionEffectRate * value;
            }
            if (reactionFixRate != 0.0f) {
                data.m_reactionFix += reactionFixRate * value;
            }
            if (reactionAddRate != 0.0f) {
                data.m_reactionAdd += reactionAddRate * value;
            }
            acShiftCmdArg(args);
            if (!args.isEmpty()) {
                arg = acGetCmdArg(args, 0);
                data.m_isCatch = arg.getBoolData();
            } else {
                data.m_isCatch = 0;
            }
        }
        setAbsolute(index, groupIndex, &data);
        return true;
    }
    case 3: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        if (indexArg.getArgType() != 0) {
            return true;
        }
        clear(indexArg.getIntData());
        return true;
    }
    case 4:
        clearAll();
        return true;
    case 1: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        if (indexArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& powerArg = acGetCmdArg(args, 0);
        int power;
        if (powerArg.getArgType() == 0) {
            power = powerArg.getIntData();
        } else if (powerArg.getArgType() == 5) {
            power = soValueAccesser::getValueInt(moduleAccesser, powerArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setPower(indexArg.getIntData(), power, false);
        return true;
    }
    case 2: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        int index = args.getInt(0);
        setSize(index, args.getFloat(1));
        return true;
    }
    case 15: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        if (indexArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& nodeArg = acGetCmdArg(args, 0);
        if (nodeArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& taskArg = acGetCmdArg(args, 0);
        int taskId;
        if (taskArg.getArgType() == 0) {
            taskId = taskArg.getIntData();
        } else if (taskArg.getArgType() == 5) {
            taskId = soValueAccesser::getValueInt(moduleAccesser, taskArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& groupArg = acGetCmdArg(args, 0);
        int group;
        if (groupArg.getArgType() == 0) {
            group = groupArg.getIntData();
        } else if (groupArg.getArgType() == 5) {
            group = soValueAccesser::getValueInt(moduleAccesser, groupArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& noArg = acGetCmdArg(args, 0);
        int no;
        if (noArg.getArgType() == 0) {
            no = noArg.getIntData();
        } else if (noArg.getArgType() == 5) {
            no = soValueAccesser::getValueInt(moduleAccesser, noArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        hitAbsolute(indexArg.getIntData(), nodeArg.getIntData(), taskId, group, no);
        return true;
    }
    case 20: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        if (indexArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        int index = indexArg.getIntData();
        int power = m_collisionAttackPart->at(index).m_attackData.m_power;
        const acCmdArg& powerArg = acGetCmdArg(args, 0);
        if (powerArg.getArgType() == 0) {
            power += powerArg.getIntData();
        } else if (powerArg.getArgType() == 5) {
            power += soValueAccesser::getValueInt(moduleAccesser, powerArg.getValueIndexData(), 0);
        }
        setPower(index, power, false);
        return true;
    }
    case 22: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float powerMul = 1.0f;
        const acCmdArg& mulArg = acGetCmdArg(args, 0);
        if (mulArg.getArgType() == 1) {
            powerMul = mulArg.getFloatData();
        } else if (mulArg.getArgType() == 5) {
            powerMul = soValueAccesser::getValueFloat(moduleAccesser, mulArg.getValueIndexData(), 0);
        }
        setPowerMul(powerMul);
        return true;
    }
    case 27: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        int index = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        s32 node = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        u16 correctNode = moduleAccesser->getModelModule().getCorrectNodeId(node);
        Vec3f offset;
        offset.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset.m_z = arg.getFloatData();
        setNode(index, correctNode);
        setOffset(index, &offset);
        return true;
    }
    case 35: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        int index = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node = arg.getIntData();
        node = static_cast<u16>(moduleAccesser->getModelModule().getCorrectNodeId(node));
        setOffsetFromNode(index, node);
        return true;
    }
    case 34: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& sleepArg = acGetCmdArg(args, 0);
        if (sleepArg.getArgType() != 3) {
            return true;
        }
        sleep(sleepArg.getBoolData() != true);
        return true;
    }
    case 38: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        if (indexArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& wholeArg = acGetCmdArg(args, 0);
        if (wholeArg.getArgType() != 3) {
            return true;
        }
        setWhole(indexArg.getIntData(), wholeArg.getBoolData());
        return true;
    }
    case 45:
        m_isInflictStatus = 0;
        return true;
    case 47: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        setTargetCategory(args.getInt(0), static_cast<soCollision::CategoryMask>(args.getInt(1)));
        return true;
    }
    default:
        return false;
    }
}

bool soCollisionAttackModuleImpl::isObserv(char unk1) {
    return unk1 == 6;
}

void soCollisionAttackModuleImpl::setPowerMul(float powerMul) {
    m_powerMul = powerMul;
}

// TODO: clean up, give variables real names
namespace jj_40784 {
extern "C" void initAbsolute__11soCollisionFUl(void* p, u32 index);

struct Elem {
    unsigned char pad[0x64];
    u8 m_flag;
};

class ArrB {
public:
    virtual void v0();
    virtual Elem* get(int index);
    virtual void v2();
    virtual int size();
};

class A {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(int value);
};

class Mod {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();

    unsigned char pad0[0x28];
    A* m2C;
    unsigned char pad1[0x34 - 0x30];
    ArrB* m34;
    unsigned char pad2[0x48 - 0x38];
    float f48;
    float f4C;
    float f50;
    unsigned char pad3[0x64 - 0x54];
    ArrB* m64;
    unsigned char m68[0x94 - 0x68];
    int m94;
    int m98;
    u32 : 1;
    u32 m9C_bit : 1;
    u32 m9C_rest : 30;
};

struct Params {
    unsigned char pad[0xC];
    u32 flags;
};

extern "C" void fn_27_40784(Mod* self, int a1, int a2, Params* p) {
    self->m2C->v5(-1);
    u32 flags = p->flags;
    self->m98 = -1;
    self->f48 = 1.0f;
    self->f4C = 0.0f;
    self->f50 = 0.0f;
    self->m94 = 0;
    self->m9C_bit = 0;
    if (!((flags >> 11) & 1)) {
        self->v4();
    }
    if ((p->flags >> 10) & 1) {
        return;
    }
    u8 zero = 0;
    int i;
    for (i = 0; i < self->m34->size(); i++) {
        self->m34->get(i)->m_flag = zero;
    }
    int n = self->m64->size();
    for (i = 0; i < n; i++) {
        initAbsolute__11soCollisionFUl(&self->m68, i);
    }
}
}

void soCollisionAttackModuleImpl::extractAnimCmdArg(soGeneralFlag<bool> flag, soModuleAccesser* moduleAccesser, soArrayContractibleTable<const acCmdArgConv>* args, u32* index, u32* groupIndex, soCollisionAttackData* attackData) {
    int value = acGetCmdArg(*args, 0).getIntData();
    *index = value & 0xFF;
    *groupIndex = (value >> 8) & 0xFF;
    attackData->m_nodeIndex = moduleAccesser->getModelModule().getCorrectNodeId(static_cast<u32>(value) >> 16);
    acShiftCmdArg(*args);
    if (acGetCmdArg(*args, 0).getArgType() == 0) {
        attackData->m_power = acGetCmdArg(*args, 0).getIntData();
    } else {
        attackData->m_power = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(*args, 0).getValueIndexData(), 0);
    }
    acShiftCmdArg(*args);
    if (acGetCmdArg(*args, 0).getArgType() == 0) {
        attackData->m_vector = acGetCmdArg(*args, 0).getIntData();
    } else {
        attackData->m_vector = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(*args, 0).getValueIndexData(), 0);
    }
    acShiftCmdArg(*args);
    u32 reaction = acGetCmdArg(*args, 0).getIntData();
    attackData->m_reactionEffect = reaction & 0xFFFF;
    attackData->m_reactionFix = reaction >> 16;
    acShiftCmdArg(*args);
    u32 add = acGetCmdArg(*args, 0).getIntData();
    attackData->m_reactionAdd = add & 0xFFFF;
    attackData->m_subShield = ((add >> 31) ? 0xFFFF0000 : 0) | (add >> 16);
    acShiftCmdArg(*args);
    attackData->m_size = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_offsetPos.m_x = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_offsetPos.m_y = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_offsetPos.m_z = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_slipChance = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_hitStopFrame = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    attackData->m_hitStopDelay = acGetCmdArg(*args, 0).getFloatData();
    acShiftCmdArg(*args);
    u32 attribute = acGetCmdArg(*args, 0).getIntData();
    attackData->m_attribute = attribute;
    attackData->m_soundLevel = attribute >> 6;
    attackData->m_soundAttribute = attribute >> 9;
    attackData->m_targetSituation = attribute >> 16;
    attackData->m_region = attribute >> 22;
    attackData->m_setOffOn = attribute >> 27;
    attackData->m_setOffThru = attribute >> 28;
    attackData->m_isDirect = attribute >> 29;
    acShiftCmdArg(*args);
}

void soCollisionAttackModuleImpl::extractAnimCmdArg(soGeneralFlag<bool> flag, soModuleAccesser* moduleAccesser, soArrayContractibleTable<const acCmdArgConv>* args, soCollisionAttackData* attackData) {
    attackData->m_serialHitFrame = acGetCmdArg(*args, 0).getIntData();
    acShiftCmdArg(*args);
    u32 attribute = acGetCmdArg(*args, 0).getIntData();
    attackData->m_targetCategory = attribute >> 6;
    attackData->m_targetLr = attribute >> 20;
    attackData->m_targetPart = attribute >> 16;
    attackData->m_noScale = attribute >> 21;
    attackData->m_isShieldable = attribute >> 22;
    attackData->m_isReflectable = attribute >> 23;
    attackData->m_isAbsorbable = attribute >> 24;
    attackData->m_isInvalidInvincible = attribute >> 25;
    attackData->m_isInvalidXlu = attribute >> 26;
    attackData->m_lrCheck = attribute;
    attackData->m_isCatch = attribute >> 27;
    attackData->m_noTeam = attribute >> 28;
    attackData->m_noHitStop = attribute >> 29;
    attackData->m_noEffect = attribute >> 30;
    attackData->m_noTransaction = attribute >> 31;
    attackData->m_shapeType = attribute >> 4;
    acShiftCmdArg(*args);
}

// HYPOTHESIS: unnamed in the linker map; the attack command without the second argument group.
void fn_27_41244(soGeneralFlag<bool> flag, acAnimCmd* command, soCollisionAttackData* attackData, u32* index, u32* groupIndex, soModuleAccesser* moduleAccesser) {
    soArrayContractibleTable<const acCmdArgConv> args = command->getArgList();
    soCollisionAttackModuleImpl::extractAnimCmdArg(soGeneralFlag<bool>(false), moduleAccesser, &args, index, groupIndex, attackData);
    attackData->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attackData->m_targetLr = 0;
    attackData->m_targetPart = soCollision::PART_MASK_ALL;
    attackData->m_noScale = 0;
    attackData->m_isShieldable = 1;
    attackData->m_isReflectable = 0;
    attackData->m_isAbsorbable = 0;
    attackData->m_serialHitFrame = 0;
    attackData->m_isInvalidInvincible = 0;
    attackData->m_isInvalidXlu = 0;
    attackData->m_lrCheck = 0;
    attackData->m_isCatch = 0;
    attackData->m_noTeam = 0;
    attackData->m_noHitStop = 0;
    attackData->m_noEffect = 0;
    attackData->m_noTransaction = 0;
    attackData->m_shapeType = 0;
}

void soCollisionAttackModuleImpl::extractAnimCmd(acAnimCmd* command, soCollisionAttackData* attackData, u32* index, u32* groupIndex, soModuleAccesser* moduleAccesser) {
    soArrayContractibleTable<const acCmdArgConv> args = command->getArgList();
    extractAnimCmdArg(soGeneralFlag<bool>(false), moduleAccesser, &args, index, groupIndex, attackData);
    extractAnimCmdArg(soGeneralFlag<bool>(false), moduleAccesser, &args, attackData);
}

void soCollisionAttackModuleImpl::renderDebug() { }

void soCollisionAttackModuleImpl::setRestrict(bool isRestrict) {
    m_isRestrict = isRestrict;
}

soCollision* soCollisionAttackModuleImpl::getCollision() {
    return &m_collision;
}

int soCollisionAttackModuleImpl::getIndirectTaskId() {
    return m_indirectTaskId;
}

int soCollisionAttackModuleImpl::isInflictStatus() {
    return m_isInflictStatus;
}

int soCollisionAttackModuleImpl::isInflict() {
    return m_isInflict;
}

u32 soCollisionAttackModuleImpl::getPartSize() {
    return m_collisionAttackPart->size();
}

float soCollisionAttackModuleImpl::getLr() {
    return m_lr;
}

void soCollisionAttackModuleImpl::setReactionMul(float reactionMul) {
    m_reactionMul = reactionMul;
}

float soCollisionAttackModuleImpl::getPowerMul2nd() {
    return m_powerMul2nd;
}

void soCollisionAttackModuleImpl::setPowerMul2nd(float powerMul2nd) {
    m_powerMul2nd = powerMul2nd;
}

float soCollisionAttackModuleImpl::getPowerMul() {
    return m_powerMul;
}

void soCollisionAttackModuleImpl::setPowerSpeedStatus(float powerSpeedStatus) {
    m_powerSpeedStatus = powerSpeedStatus;
}

float soCollisionAttackModuleImpl::getPowerSpeedStatus() {
    return m_powerSpeedStatus;
}

void soCollisionAttackModuleImpl::setPowerAddStatus(float powerAddStatus) {
    m_powerAdd = powerAddStatus;
}

float soCollisionAttackModuleImpl::getPowerMulStatus() {
    return m_powerMulStatus;
}

void soCollisionAttackModuleImpl::setPowerMulStatus(float powerMulStatus) {
    m_powerMulStatus = powerMulStatus;
}

void soCollisionAttackModuleImpl::setSpeed(Vec2f* speed) {
    float speedY;
    float speedX = speed->m_x;
    speedY = speed->m_y;
    m_speed.m_x = speedX;
    m_speed.m_y = speedY;
    unk9c_2 = false;
}

Vec2f soCollisionAttackModuleImpl::getSpeed() {
    return m_speed;
}

float soCollisionAttackModuleImpl::getSpeedX() {
    return m_speed.m_x;
}

#define SO_COLLISION_GROUP_ALIGNED // BYTES: the hit builder places its collision groups 4-aligned (so_collision_group.h)
#define FT_MODULE_BUILDER
#define SO_DAMAGE_OBSERVER_GENERIC_BASE // BYTES: the article unit expands the observer base constructor and initialize
#define SO_DAMAGE_USER_DTOR // BYTES: the damage array is built with __construct_array (so/damage/so_damage.h)
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value (so_event_presenter.h)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk (@72@), as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/popo/wn_popo_ice_shot.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPopoIceShotModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

wnPopoIceShot::wnPopoIceShot(s32 articleId, const wnArticleBuildInfo& info, const wnPopoIceShotData* data) :
    wnWeaponBuilder<wnPopoIceShotModuleAccesserBuildConfig>(
        "PopoIceShot", articleId, info,
        wnModuleAccesserBuildData(0x6d, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    soDamageEventObserver(ftGetManageId(m_moduleAccesser), -1),
    soCollisionAttackEventObserver(ftGetManageId(m_moduleAccesser), -1), m_param(data->m_param), m_paramAccesser(data->m_param) {
    m_moduleAccesser->getCollisionHitModule().add(reinterpret_cast<soSet<soCollisionHitData>*>(const_cast<u8*>(data->unk38)), 0);
    Weapon::deactivate(false);
}

void wnPopoIceShot::activate(int founderTaskId, int resourceId, int team, const Vec3f* pos, float lr, int unk40) {
    // HYPOTHESIS: the throw and the Blizzard activation share the descriptor setup; the ice shot then sets its extra id
    // and the kind 2 again (the order of the last two stores).
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80,
                        0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.unk40 = unk40;
    desc.unk38 = 2;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000005);
    m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc1, 0), 0x10000006);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000003);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getLinkModule().setAttribute(3, soLinkConnection::Attribute(0xd), true);
}

void wnPopoIceShot::shoot() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(moduleAccesser, 0x5dc2, 0) +
                                                     soValueAccesser::getConstantInt(moduleAccesser, 0x5dc4, 0),
                                                 0x10000005);
    setGroundShapeSafePosWithAncestor();
    m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
    if (m_moduleAccesser->getCollisionAttackModule().isAttack(0, false) == true) {
        m_moduleAccesser->getWorkManageModule().setFloat(m_moduleAccesser->getCollisionAttackModule().getPower(0, false), 0x11000001);
    }
    m_moduleAccesser->getLinkModule().setAttribute(3, soLinkConnection::Attribute(0xd), false);
}

void wnPopoIceShot::processUpdate() {
    Weapon::processUpdate();
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 1) {
        if (m_moduleAccesser->getWorkManageModule().getInt(0x10000005) >= 0) {
            m_moduleAccesser->getWorkManageModule().decInt(0x10000005);
        }
        if (m_moduleAccesser->getWorkManageModule().getInt(0x10000005) < soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc4, 0)) {
            soPostureModule& posture = m_moduleAccesser->getPostureModule();
            posture.setScale(posture.getBaseScale() * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa5, 0));
            if (m_moduleAccesser->getCollisionAttackModule().isAttack(0, false) == true) {
                float power = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
                power = power * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa6, 0);
                m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000001);
                m_moduleAccesser->getCollisionAttackModule().setPower(0, power, false);
                soModuleAccesser* moduleAccesser = m_moduleAccesser;
                if (moduleAccesser->getWorkManageModule().getInt(0x10000005) <
                    soValueAccesser::getConstantInt(moduleAccesser, 0x5dc4, 0) - soValueAccesser::getConstantInt(moduleAccesser, 0x5dc3, 0)) {
                    m_moduleAccesser->getCollisionAttackModule().setReactionEffect(0, 0, false);
                    m_moduleAccesser->getCollisionAttackModule().setReactionFix(0, 0, false);
                    m_moduleAccesser->getCollisionAttackModule().setReactionAdd(0, 0, false);
                }
            }
        }
    }
}

bool wnPopoIceShot::notifyEventCollisionAttackCheck(u32 flags) {
    bool result = false;
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 1 &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x12000005) == false &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x12000006) == true) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(2, m_moduleAccesser);
        result = true;
    }
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000005);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000006);
    return result;
}

void wnPopoIceShot::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void wnPopoIceShot::updatePosture(bool update) {
    StageObject::updatePosture(update);
}

template class wnExtendParamAccesser<3999, 11, 23999, 7, 0, 0>;

// Registers the Popo ice shot article class (kind 109) in the class info table during static initialization.
wnClassInfoImpl<109, wnPopoIceShot, wnPopoIceShotData> g_wnPopoIceShotClassInfo;

#include <new>
#include <so/collision/so_collision_hit_module_impl.h>
#include <nw4r/math/math_types.h>
#include <so/so_enable.h>
// TODO: clean up, give variables real names
namespace jj_34BCA0 {
#pragma fp_contract off
class Object_vptr_0 {
public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual int slot4(unsigned);
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8(unsigned);
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual float slot12(unsigned);
virtual void slot13(unsigned, float);
virtual unsigned slot14(int,int);
virtual void slot15();
virtual int slot16();
virtual void slot17(int,int,int);
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual float slot21();
virtual void slot22();
virtual void slot23(float);
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29(int,int,int);
virtual void slot30();
virtual void slot31(int,int,int);
virtual void slot32();
virtual void slot33(int,int,int);
};
struct Modules {
char pad0[0xc]; Object_vptr_0* posture;
char pad10[0xc]; Object_vptr_0* motion;
char pad20[0x44]; Object_vptr_0* work;
char pad68[8]; Object_vptr_0* status;
};
struct Access { char pad[0xd8]; Modules* modules; };
struct Self { char pad[0x60]; Access* access; };
extern "C" void processUpdate__6WeaponFv(void*);
extern "C" void fn_27_34BCA0(Self* self) {
int max;
Object_vptr_0* work;
Object_vptr_0* work2;
Access* access2;
Object_vptr_0* posture;
processUpdate__6WeaponFv(self);
if (self->access->modules->status->slot16() == 1) {
if (self->access->modules->work->slot4(0x10000005) >= 0)
self->access->modules->work->slot8(0x10000005);
work = self->access->modules->work;
max = soValueAccesser::getConstantInt((soModuleAccesser*)self->access,0x5dc4,0);
if (work->slot4(0x10000005) < max) {
posture = self->access->modules->posture;
float scale = soValueAccesser::getConstantFloat((soModuleAccesser*)self->access,0xfa5,0);
float v = posture->slot21();
posture->slot23(v * scale);
if (self->access->modules->motion->slot14(0,0) == 1) {
float value = self->access->modules->work->slot12(0x11000001);
value *= soValueAccesser::getConstantFloat((soModuleAccesser*)self->access,0xfa6,0);
self->access->modules->work->slot13(0x11000001,value);
self->access->modules->motion->slot17(0,(int)value,0);
access2 = self->access;
work2 = access2->modules->work;
max = soValueAccesser::getConstantInt((soModuleAccesser*)access2,0x5dc4,0);
max -= soValueAccesser::getConstantInt((soModuleAccesser*)access2,0x5dc3,0);
if (work2->slot4(0x10000005) < max) {
self->access->modules->motion->slot29(0,0,0);
self->access->modules->motion->slot31(0,0,0);
self->access->modules->motion->slot33(0,0,0);
}
}
}
}
}
}

// TODO: clean up, give variables real names
namespace jj_34BF64 {
#pragma scheduling on
using namespace nw4r::math;
extern "C" float lbl_27_rodata_78DC;
class Object_vptr_0 {
public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3(int,void*);
virtual int slot4(int);
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10(int,int);
virtual void slot11();
virtual void slot12();
virtual _VEC2 slot13(short*);
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18(int,void*);
};
class Posture {
public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual VEC3 slot4();
};
struct Data {
char pad[0xc]; Posture* c;
char pad1[0x54]; Object_vptr_0* obj64;
char pad2[8]; Object_vptr_0* obj70;
char pad3[8]; Object_vptr_0* obj7C;
};
struct Mod { char pad[0xd8]; Data* data; };
struct Fighter { char pad[0x60]; Mod* mod; };
struct Input { char pad[4]; float y,z; char pad2[0x74]; VEC3 pos; };
inline void subtractPosition(const VEC3* pos,const VEC3* target,VEC3* out) { VEC3Sub(out,target,pos); }
inline float directionSign(float v) { return v < lbl_27_rodata_78DC ? -1 : 1; }
extern "C" void notifyEventOnDamage__13wnPopoIceShotFP8soDamagebP16soModuleAccesser(Fighter* self,Input in) {
int value=(int)in.y;
self->mod->data->obj64->slot10(value,0x10000006);
if(self->mod->data->obj64->slot4(0x10000006)<0) {
self->mod->data->obj70->slot3(2,self->mod);
return;
}
if(in.z>lbl_27_rodata_78DC) {
VEC3 diff;
VEC3 pos=self->mod->data->c->slot4();
short flag=-1;
subtractPosition(&pos,&in.pos,&diff);
VEC2 delta;
delta.x=diff.x; delta.y=diff.y;
_VEC2 vec=self->mod->data->obj7C->slot13(&flag);
float a=vec.x<lbl_27_rodata_78DC ? -1 : 1;
float b=directionSign(delta.x);
bool match=b==a;
if(match) self->mod->data->obj64->slot18(0x12000004,self->mod);
}
}
}

extern "C" float lbl_27_rodata_78DC;
inline float directionSign(float v) { return v < lbl_27_rodata_78DC ? -1 : 1; }
void wnPopoIceShot::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog != nullptr) {
        u8 kind = collisionLog->m_kind;
        if (kind == 2 || kind == 3) {
            if (kind == 3) {
                int team = m_moduleAccesser->getReflectModule().getTeam();
                if (team == m_moduleAccesser->getTeamModule().getTeam()->getNo()) {
                    return;
                }
                m_moduleAccesser->getTeamModule().setTeam(team, true);
                m_moduleAccesser->getTeamModule().setHitTeam(team);
                m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                m_moduleAccesser->getWorkManageModule().onFlag(0x12000004);
            } else {
                Vec3f diff;
                Vec3f target;
                Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
                short flag = -1;
                Vec2f delta;
                target = collisionLog->m_pos;
                Vec3fSub(&diff, &target, &pos);
                delta.m_x = diff.m_x;
                delta.m_y = diff.m_y;
                float a = m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(flag)).m_x < lbl_27_rodata_78DC ? -1 : 1;
                float b = directionSign(delta.m_x);
                bool match = b == a;
                if (match) {
                    m_moduleAccesser->getWorkManageModule().onFlag(0x12000004);
                }
            }
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000005);
        } else if (kind != 0) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x12000006);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_34CA68 {
extern "C" void fn_27_34CF20(void*, void*);
extern "C" void checkClearSpeed__23soKineticTransactHelperFP15soKineticEnergy(void*);

extern "C" void fn_27_34CA68(void* object, void* arg) {
    fn_27_34CF20(arg, static_cast<char*>(object) + 4);
    checkClearSpeed__23soKineticTransactHelperFP15soKineticEnergy(static_cast<char*>(object) + 0x14);
}
}

// TODO: clean up, give variables real names
namespace jj_34CAA4 {
struct Data {
    unsigned char pad[5];
    unsigned char active : 1;
    unsigned char rest : 7;
    unsigned char state;
};
extern "C" void fn_27_34D3FC(Data*, int);
extern "C" void fn_27_34CAA4(void* self, int arg) {
    Data* data = (Data*)((char*)self + 0x14);
    if ((bool)data->active == true && data->state == 0)
        fn_27_34D3FC(data, arg);
}
}

// TODO: clean up, give variables real names
namespace jj_34CB38 {

namespace {
class SoElement {
public:
    virtual void slot0();
    virtual void slot1(void*);
    virtual void slot2();
    virtual void slot3();
    unsigned char reserved;
    soEnable enabled;
    unsigned char suspension;
};

class SoContainer {
public:
    virtual void slot0();
    virtual SoElement*** slot1(int);
    virtual void slot2();
    virtual int slot3();
};
}

extern "C" void fn_27_34CB38(void*, SoContainer* container, void* arg) {
    for (int i = 0; i < container->slot3(); ++i) {
        SoElement* element = **container->slot1(i);
        unsigned int enabled = element->enabled.isEnable();
        unsigned int suspension;

        if (enabled && (suspension = element->suspension) != 1) {
            if (enabled == true && suspension == 0) {
                if (enabled == true && suspension == 0) {
                    element->slot1(arg);
                }
            }
        }
    }
}
}


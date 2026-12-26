#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_ZELDA_BUILDER_CTOR_WEAK // the module accesser builder constructor is a weak symbol of this unit
#define SO_COLLISION_GROUP_ALIGNED // BYTES: the attack builder of this unit places its group array 4-aligned
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_PIKACHU_THUNDER_JOLT2_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <math.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt2.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/collision/so_collision_log.h>
#include <so/ground/so_ground_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnPikachuThunderJolt2::wnPikachuThunderJolt2(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJolt2Data* data) :
    wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig>(
        "PikachuThunderJolt2", articleId, info,
        wnModuleAccesserBuildData(10, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_uniqRegular(data->m_param) {
    soStatusUniqProcess* uniqProcs[1];
    uniqProcs[0] = &m_uniqRegular;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 1);
    Weapon::deactivate(false);
}

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPikachuThunderJolt2ModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// Registers the Pikachu thunder jolt 2 article class (kind 10) in the class info table during static initialization.
wnClassInfoImpl<10, wnPikachuThunderJolt2, wnPikachuThunderJolt2Data> g_wnPikachuThunderJolt2ClassInfo;

void wnPikachuThunderJolt2::setPosition(Vec3f* position, const Vec2f* direction, bool resetFrame, float lr) {
    soModuleAccesser* accesser = m_moduleAccesser;
    accesser->getPostureModule().setPos(position);
    if (resetFrame) {
        accesser->getMotionModule().setFrame(0.0f);
    }
    if (lr == 0.0f) {
        lr = accesser->getPostureModule().getLr();
    }
    float angle = atan2f(direction->m_x, direction->m_y);
    Vec3f rotation(57.29578f * (lr * angle), 0.0f, 0.0f);
    accesser->getPostureModule().setRot(&rotation, 0);
}

// HYPOTHESIS: a hit of kind 3 puts the jolt on the hit point, at the ground's depth, facing forward.
void wnPikachuThunderJolt2::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog,
                                                               soModuleAccesser* moduleAccesser) {
    switch (collisionLog->m_kind) {
    case 3:
        Vec2f dir(1.0f, 0.0f);
        Vec3f pos;
        pos = collisionLog->m_pos;
        pos.m_z = moduleAccesser->getGroundModule().getZ();
        dir.m_x *= moduleAccesser->getPostureModule().getLr();
        setPosition(&pos, &dir, true, moduleAccesser->getPostureModule().getLr());
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_327E0C {
struct Vec3 { int x,y,z; };
struct Flags {
 unsigned char first:1, second:1, third:1, fourth:1, fifth:1, sixth:1, seventh:1, eighth:1;
 unsigned char ninth:1, tenth:1, reserved:6;
};
struct Param {
 int resource, team, teamOwner, teamAnother, index, owner;
 int reserved0, reserved1;
 Vec3 position;
 float facing;
 int parameter, variant, situation, status, reserved2, motion, reserved3;
 Flags flags;
};
struct Access;
class Object_vptr_0 {
public:
 virtual void slot0();
 virtual void slot1();
 virtual void slot2();
 virtual void slot3();
 virtual void slot4();
 virtual void slot5(int, int);
 virtual void slot6();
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
 virtual void slot26();
 virtual void slot27();
 virtual void slot28();
 virtual void slot29();
 virtual void slot30();
 virtual void slot31();
 virtual void slot32();
 virtual void slot33();
 virtual void slot34(int, Access*);
};
struct Modules { char pad[0x64]; Object_vptr_0* X; char pad2[8]; Object_vptr_0* Y; };
struct Access { char pad[0xd8]; Modules* modules; };
struct Object { char pad[0x60]; Access* access; char pad2[0x1f54]; int* P; };
extern "C" {
void activate__6WeaponFP14wnActivateDesc(void*, const Param*);
void activate__21wnPikachuThunderJolt2FiiPC5Vec3fif(Object* object, int resource, int team, Vec3 position, int parameter, float facing) {
 Param p;
 p.resource=resource;
 p.team=team;
 p.teamOwner=team;
 p.teamAnother=team;
 p.index=-1;
 p.owner=-1;
 p.reserved0=0;
 p.reserved1=0;
 p.position=position;
 p.facing=facing;
 p.parameter=parameter;
 p.variant=0;
 p.reserved2=0;
 p.motion=0x35f;
 p.reserved3=0;
 p.flags.first=1;
 p.flags.second=0;
 p.flags.third=0;
 p.flags.fourth=0;
 p.flags.fifth=1;
 p.flags.sixth=0;
 p.flags.seventh=0;
 p.flags.eighth=0;
 p.flags.ninth=0;
 p.flags.tenth=0;
 p.situation=3;
 p.status=0xff;
 activate__6WeaponFP14wnActivateDesc(object,&p);
 Access* access=object->access;
 Object_vptr_0* module=access->modules->X;
 module->slot5(*object->P,0x10000003);
 module->slot5(*object->P,0x10000004);
 access->modules->Y->slot34(0,access);
}
}
}


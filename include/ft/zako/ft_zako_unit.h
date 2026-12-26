#pragma once

// What the four Zako fighter units (Boy, Girl, Child, Ball) share: they only differ in the fighter kind.
// The units link byte-identical. MWCC emits weak functions, type information and vtables in an order that follows the class
// definitions and the first uses, so the include order (ft/builder/ft_class_order.h), the place of the globals and the
// FT_LINK_ORDER forms of the shared headers are all part of the match.
// The template sweep at the end of each unit visits the class templates last declared first.
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
#define FT_REL_LINK_EXTERN // BYTES: the fighter REL calls the sora_melee copies of the event-unit and instance-manager constructors (no weak copies here)
// BYTES: the shared vectors live in sora_melee: their constructors, destructors and members are called there, so this unit
// defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
// The kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names, weak copies):
// ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define FT_KINETIC_IMPL_DTOR_INLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/zako/ft_zako.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/zako/ft_zako_extend_param_accesser.h>
FT_ZAKO_UNIT_ACCESSER // the unit's own FT_ZAKO_EXTEND_PARAM_ACCESSER
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/zako/ft_zako_impl.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_value_accesser.h>
#include <so/so_module_hyp.h>
#include <so/so_slow.h>

inline soStatusModuleImpl::~soStatusModuleImpl() { }
// The team destructor is a weak copy of the unit (declared never_inline in ft/ft_team.h).
inline ftTeam::~ftTeam() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftZakoNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// The body of one unit; the global objects come first, as in the original .bss.
#define FT_ZAKO_UNIT_BODY(NAME)                                                \
    ftZako##NAME##ExtendParamAccesser g_ftZako##NAME##ExtendParamAccesser;     \
    ftClassInfoImpl<Fighter_Zako_##NAME, ftZako##NAME> g_ftClassInfoZako##NAME; \
    FT_ZAKO_IMPL(NAME)                                                         \
    FT_ZAKO_ON_ACTIVATE(NAME)

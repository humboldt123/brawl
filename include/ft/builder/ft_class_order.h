#pragma once

// The order in which the fighter units define the engine's classes.
// BYTES, link order: MWCC writes the type information, the vtables and the weak virtual functions of a unit in the reverse
// order of its class definitions, so the order of these includes is the order of the original .data (checked on Wolf).
// The object classes come before the module headers: they only name soModuleAccesser (SO_ACC_FWD) and, for StageObject,
// the event units (SO_EV_FWD). Include it first in a fighter main unit, before ft/builder/ft_dol_array_list.h.
#define SO_ACC_FWD
#include <gf/gf_task.h>
#include <so/so_null.h>
#define SO_EV_FWD
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/link/so_link_event_presenter.h>
#include <ip/input.h>
#include <so/stageobject.h>
#undef SO_EV_FWD
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_interpreter.h>
#include <so/resource/so_resource_id_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/damage/so_damage_event_presenter.h>
#include <ft/ft_entry.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/capture/so_capture_event_presenter.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/collision/so_collision_hit_event_presenter.h>
#include <so/collision/so_collision_shield_event_presenter_shield.h>
#include <so/collision/so_collision_shield_event_presenter_reflector.h>
#include <so/collision/so_collision_shield_event_presenter_absorber.h>
#include <so/collision/so_collision_search_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#define SO_ARTICLE_MEDIATOR_FORWARD_DECLS
#include <so/article/so_article_mediator.h>
#include <so/article/so_article.h>
#include <so/item/so_item_manage_event_presenter.h>
#include <ft/builder/ft_kinetic_mediator.h>
#include <so/motion/so_motion_event_presenter.h>
#include <so/so_enable.h>
#include <so/turn/so_turn_event_presenter.h>
#include <ft/fighter.h>
#include <so/work/so_general_work_simple.h>
#include <ft/builder/ft_instance_pool_root.h>
#include <so/status/so_status_uniq_process.h>
#include <ut/ut_list.h>
#include <so/so_suspend.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/so_value_accesser.h>
#include <wn/weapon.h>
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
#include <ft/ft_area_module_impl.h>
#include <ft/ft_status_uniq_process_gimmick.h>
#include <ft/ft_virtual_node_matrix_pool.h>
#undef SO_ACC_FWD

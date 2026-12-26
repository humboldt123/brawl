// The null objects of the stage objects: for every module, helper and array a stage object can hold, the shared instance that
// stands in when it has none. Their classes are in so/null and every member does nothing; soModuleEnumeration::NullObject and
// g_soModuleAccesserNull collect them. The include order is the original's: it decides the order of the type information.
#define SO_NULL_CONTROLLER_FULL
#define SO_PHYSICS_MODULE_IMPL_FULL
#define SO_TERRITORY_MODULE_IMPL_OUT_OF_LINE
#define SO_ARTICLE_DTOR_INLINE
#define IT_RESOURCE_ACCESSER_DTOR_INLINE
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_INLINE_VIRTUALS
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array members come out in this order
#define IT_GENERAL_FLAG_DEFAULT
#define IT_GENERAL_FLAG_DTOR
#define SO_COLOR_BLEND_MODULE_IMPL_UNIT
#define SO_SHIELD_NATIVE
#define SO_NULL_BASE_PRIVATE
#define SO_MODULE_PURE
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE // the null records leave their element unset
#define SO_ARRAY_ELEMENT_CTOR
#define SO_TARGET_SEARCH_RAY_CHECK_CACHE_REAL
#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
#define SO_SWITCH_DECIDE_MODULE_INLINE_DTOR
#define SO_GENERAL_TERM_DECIDE_MODULE_INLINE_DTOR
#define SO_CAPTURE_MODULE_IMPL_FULL
#define SO_NULL_UNIT // the return types the null bodies show, where the shared interfaces differ
// BYTES: the template members are emitted template by template, the last declared first.
template <class T> class soInstanceManagerFixed;
template <class T> class soArrayFixed;
template <class T> class soInstanceManagerFullProperty;
template <class T> class soInstanceUnitFullProperty;
template <class T> class soInstanceManagerFullPropertyNull;
template <class T> class soArrayNull;
template <class T> class soArrayFixedNull;
template <class T> class soArrayContractibleNull;
template <class T> class soArrayVectorAbstractNull;

// BYTES: instantiation order: the instances of a template are emitted in the reverse of it.
#include <so/so_array.h>
#include <mt/mt_vector.h>
#include <so/so_array_vector_abstract_null.h>
class efScreenHandle;
class clTarget;
class acAnimCmdConv;
struct soAnimCmdAddressPackConv;
class soEffectTime;
class soAreaWind;
class soTargetSearchRayCheckCache;
class soPhysicsIKHandle;
class soStatusUniqProcess;
class soShakeTerm;
class soCollisionAttackAbsolute;
class soModelVirtualNode;
class soDamage;
class soEffectContinual;
class soTransitionTermPack;
class soControllerImpl;
class soControllerClatter;
class soCameraSubject;
class soPartialAnim;
class soOtherAnim;
class soCollisionAttackEventObserver;
class soCollisionHitEventObserver;
class soCollisionCatchEventObserver;
class soDamageEventObserver;
class soArticleEventObserver;
class soLinkEventObserver;
class soAnimCmdEventObserver;
class soCaptureEventObserver;
class soCatchEventObserver;
class soStatusEventObserver;
class soCollisionShieldEventObserver;
class soCollisionReflectorEventObserver;
class soCollisionAbsorberEventObserver;
class soMotionEventObserver;
class soTeamEventObserver;
class soSituationEventObserver;
class soCollisionSearchEventObserver;
class soItemManageEventObserver;
class soModelEventObserver;
class soDisposeInstanceEventObserver;
class soGimmickEventObserver;
class soTurnEventObserver;
class soLogEventObserver;
template <class T> class soInterpolation;
template <class T> class soGeneralFlag;
typedef char soNullOrderAa[sizeof(soArray<efScreenHandle>)];
typedef char soNullOrderAb[sizeof(soArrayContractible<efScreenHandle>)];
typedef char soNullOrderAc[sizeof(soArrayFixed<efScreenHandle>)];
typedef char soNullOrderBa[sizeof(soArray<soEffectContinual>)];
typedef char soNullOrderBb[sizeof(soArrayContractible<soEffectContinual>)];
typedef char soNullOrderBc[sizeof(soArrayFixed<soEffectContinual>)];
typedef char soNullOrderCa[sizeof(soArray<soEffectTime>)];
typedef char soNullOrderCb[sizeof(soArrayContractible<soEffectTime>)];
typedef char soNullOrderCc[sizeof(soArrayFixed<soEffectTime>)];
typedef char soNullOrder0[sizeof(soArrayNull<efScreenHandle>)];
typedef char soNullOrder1[sizeof(soArrayNull<soEffectTime>)];
typedef char soNullOrder2[sizeof(soArrayNull<soAreaWind>)];
typedef char soNullOrder3[sizeof(soArrayNull<soTargetSearchRayCheckCache>)];
typedef char soNullOrder4[sizeof(soArrayNull<soPhysicsIKHandle>)];
typedef char soNullOrder5[sizeof(soArrayNull<soStatusUniqProcess*>)];
typedef char soNullOrder6[sizeof(soArrayNull<soShakeTerm>)];
typedef char soNullOrderD[sizeof(soArrayVectorAbstractNull<clTarget>)];
typedef char soNullOrder7[sizeof(soArrayNull<soCollisionAttackAbsolute>)];
typedef char soNullOrder8[sizeof(soArrayNull<soModelVirtualNode>)];
typedef char soNullOrder9[sizeof(soArrayNull<s32>)];
typedef char soNullOrder10[sizeof(soArrayNull<u32>)];
typedef char soNullOrder11[sizeof(soArrayNull<float>)];
typedef char soNullOrder12[sizeof(soArrayNull<const char*>)];
typedef char soNullOrder13[sizeof(soArrayNull<soGeneralFlag<s32> >)];
typedef char soNullOrder14[sizeof(soArrayNull<soDamage>)];
typedef char soNullOrder15[sizeof(soArrayNull<soEffectContinual>)];
typedef char soNullOrder16[sizeof(soArrayNull<soTransitionTermPack>)];
typedef char soNullOrder17[sizeof(soArrayNull<soControllerImpl>)];
typedef char soNullOrder18[sizeof(soArrayNull<soControllerClatter>)];
typedef char soNullOrder19[sizeof(soArrayNull<soCameraSubject>)];
typedef char soNullOrder20[sizeof(soArrayNull<soPartialAnim>)];
typedef char soNullOrder21[sizeof(soArrayNull<soOtherAnim>)];
typedef char soNullOrder22[sizeof(soArrayNull<soInterpolation<Vec3f> >)];
typedef char soNullOrder23[sizeof(soArrayNull<Vec3f>)];
#include <so/so_instance_manager.h>
typedef soInstanceManagerFullProperty<soArticleEventObserver*>* soNullOrderG;
typedef soInstanceManagerFullProperty<soCollisionAttackEventObserver*>* soNullOrder24;
typedef soInstanceManagerFullPropertyNull<soCollisionAttackEventObserver*>* soNullOrder24N;
typedef soInstanceManagerFullProperty<soCollisionHitEventObserver*>* soNullOrder25;
typedef soInstanceManagerFullPropertyNull<soCollisionHitEventObserver*>* soNullOrder25N;
typedef soInstanceManagerFullProperty<soCollisionCatchEventObserver*>* soNullOrder26;
typedef soInstanceManagerFullPropertyNull<soCollisionCatchEventObserver*>* soNullOrder26N;
typedef soInstanceManagerFullProperty<soDamageEventObserver*>* soNullOrder27;
typedef soInstanceManagerFullPropertyNull<soDamageEventObserver*>* soNullOrder27N;
typedef soInstanceManagerFullProperty<soArticleEventObserver*>* soNullOrder28;
typedef soInstanceManagerFullPropertyNull<soArticleEventObserver*>* soNullOrder28N;
typedef soInstanceManagerFullProperty<soLinkEventObserver*>* soNullOrder29;
typedef soInstanceManagerFullPropertyNull<soLinkEventObserver*>* soNullOrder29N;
typedef soInstanceManagerFullProperty<soAnimCmdEventObserver*>* soNullOrder30;
typedef soInstanceManagerFullPropertyNull<soAnimCmdEventObserver*>* soNullOrder30N;
typedef soInstanceManagerFullProperty<soCaptureEventObserver*>* soNullOrder31;
typedef soInstanceManagerFullPropertyNull<soCaptureEventObserver*>* soNullOrder31N;
typedef soInstanceManagerFullProperty<soCatchEventObserver*>* soNullOrder32;
typedef soInstanceManagerFullPropertyNull<soCatchEventObserver*>* soNullOrder32N;
typedef soInstanceManagerFullProperty<soStatusEventObserver*>* soNullOrder33;
typedef soInstanceManagerFullPropertyNull<soStatusEventObserver*>* soNullOrder33N;
typedef soInstanceManagerFullProperty<soCollisionShieldEventObserver*>* soNullOrder34;
typedef soInstanceManagerFullPropertyNull<soCollisionShieldEventObserver*>* soNullOrder34N;
typedef soInstanceManagerFullProperty<soCollisionReflectorEventObserver*>* soNullOrder35;
typedef soInstanceManagerFullPropertyNull<soCollisionReflectorEventObserver*>* soNullOrder35N;
typedef soInstanceManagerFullProperty<soCollisionAbsorberEventObserver*>* soNullOrder36;
typedef soInstanceManagerFullPropertyNull<soCollisionAbsorberEventObserver*>* soNullOrder36N;
typedef soInstanceManagerFullProperty<soMotionEventObserver*>* soNullOrder37;
typedef soInstanceManagerFullPropertyNull<soMotionEventObserver*>* soNullOrder37N;
typedef soInstanceManagerFullProperty<soTeamEventObserver*>* soNullOrder38;
typedef soInstanceManagerFullPropertyNull<soTeamEventObserver*>* soNullOrder38N;
typedef soInstanceManagerFullProperty<soSituationEventObserver*>* soNullOrder39;
typedef soInstanceManagerFullPropertyNull<soSituationEventObserver*>* soNullOrder39N;
typedef soInstanceManagerFullProperty<soCollisionSearchEventObserver*>* soNullOrder40;
typedef soInstanceManagerFullPropertyNull<soCollisionSearchEventObserver*>* soNullOrder40N;
typedef soInstanceManagerFullProperty<soItemManageEventObserver*>* soNullOrder41;
typedef soInstanceManagerFullPropertyNull<soItemManageEventObserver*>* soNullOrder41N;
typedef soInstanceManagerFullProperty<soModelEventObserver*>* soNullOrder42;
typedef soInstanceManagerFullPropertyNull<soModelEventObserver*>* soNullOrder42N;
typedef soInstanceManagerFullProperty<soDisposeInstanceEventObserver*>* soNullOrder43;
typedef soInstanceManagerFullPropertyNull<soDisposeInstanceEventObserver*>* soNullOrder43N;
typedef soInstanceManagerFullProperty<soGimmickEventObserver*>* soNullOrder44;
typedef soInstanceManagerFullPropertyNull<soGimmickEventObserver*>* soNullOrder44N;
typedef soInstanceManagerFullProperty<soTurnEventObserver*>* soNullOrder45;
typedef soInstanceManagerFullPropertyNull<soTurnEventObserver*>* soNullOrder45N;
typedef soInstanceManagerFullProperty<soLogEventObserver*>* soNullOrder46;
typedef soInstanceManagerFullPropertyNull<soLogEventObserver*>* soNullOrder46N;
// end of the instantiation order

#include <so/null/so_anim_cmd_module_null.h>
#include <so/null/so_status_module_null.h>
#include <so/null/so_general_term_decide_module_null.h>
#include <so/null/so_switch_decide_module_null.h>
#include <so/null/so_kinetic_module_null.h>
#include <so/null/so_turn_module_null.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/controller/so_controller_impl.h>
#include <so/null/so_article_null.h>
#include <so/null/so_link_module_null.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/null/so_event_system_null.h>
#include <so/null/so_event_manage_module_null.h>
#include <so/event/so_event_observer_registration_desc.h>
#include <so/null/so_event_observer_registration_desc_null.h>
#include <so/null/so_controller_module_null.h>
#include <so/null/so_camera_module_null.h>
#include <so/null/so_ground_module_null.h>
#include <so/null/so_ground_tracer_null.h>
#include <so/so_lock.h>
#include <so/null/so_posture_module_null.h>
#include <so/null/so_situation_module_null.h>
#include <so/null/so_collision_attack_module_null.h>
#include <so/null/so_collision_hit_module_null.h>
#include <so/null/so_collision_shield_module_null.h>
#include <so/null/so_collision_catch_module_null.h>
#include <so/null/so_collision_search_module_null.h>
#include <so/null/so_damage_module_null.h>
#include <so/null/so_catch_module_null.h>
#include <so/null/so_capture_module_null.h>
#include <so/null/so_stop_module_null.h>
#include <so/null/so_shake_module_null.h>
#include <so/shake/so_shake_module_impl.h>
#include <so/null/so_sound_module_null.h>
#include <so/null/so_visibility_module_null.h>
#include <so/null/so_motion_module_null.h>
#include <so/null/so_generate_article_manage_module_null.h>
#include <so/null/so_effect_module_null.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/null/so_work_manage_module_null.h>
#include <so/null/so_debug_module_null.h>
#include <so/null/so_combo_module_null.h>
#include <so/area/so_area_module_impl.h>
#include <so/area/so_area_enviroment_element_checker_impl.h>
#include <so/null/so_area_enviroment_element_checker_null.h>
#include <so/null/so_area_module_null.h>
#include <so/null/so_territory_module_null.h>
#include <so/null/so_target_search_module_null.h>
#include <so/null/so_physics_module_null.h>
#include <so/null/so_slope_module_null.h>
#include <so/shadow/so_shadow_module_impl.h>
#include <so/null/so_shadow_module_null.h>
#include <so/null/so_model_module_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/null/so_team_module_null.h>
#include <so/null/so_kinetic_mediator_null.h>
#include <so/null/so_item_manage_module_null.h>
#include <so/null/so_item_search_null.h>
#include <so/null/so_item_pick_transactor_null.h>
#include <so/null/so_color_blend_module_null.h>
#include <so/null/so_transition_module_null.h>
#include <so/null/so_jostle_module_null.h>
#include <so/null/so_abnormal_module_null.h>
#include <so/null/so_slow_module_null.h>
#include <so/null/so_status_uniq_process_null.h>
#include <so/null/so_reflect_module_null.h>
#include <so/so_heap_module.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/null/so_param_customize_module_null.h>
#include <so/null/so_glow_module_null.h>
#include <so/null/so_motion_anim_obj_cache_module_null.h>
#include <so/sound/so_sound_id_exchanger.h>
#include <so/null/so_sound_id_exchanger_null.h>
#include <so/so_module_accesser.h>
#include <ef/ef_screen_handle.h>
#include <so/area/so_area_module_impl.h>
#include <so/camera/so_camera_subject.h>
#include <so/collision/so_collision.h>
#include <so/collision/so_collision_attack_data.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/damage/so_damage.h>
#include <so/effect/so_effect_continual.h>
#include <so/effect/so_effect_time.h>
#include <so/model/so_model_virtual_node.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/so_array_vector_abstract_null.h>
#include <so/templates/so_array_value_soOtherAnim.h>
#include <so/templates/so_array_value_soPartialAnim.h>
#include <so/templates/so_array_value_soPhysicsIKHandle.h>
#include <so/templates/so_array_value_soTargetSearchRayCheckCache.h>
#include <so/templates/so_array_value_soTransitionTermPack.h>
#include <so/event/so_log_event_presenter.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <so/so_dispose_instance_manager.h>
#include <so/team/so_team_module_impl.h>

class soCatchEventObserver;

#include <so/so_singleton_concrete.h>

soEventUnitPureNull g_soEventUnitPureNull;
soKineticEnergyNull g_soKineticEnergyNull;
soArticleNull g_soArticleNull;
soArticleMediatorNull g_soArticleMediatorNull;
soTeamNull g_soTeamNull;
soResourceIdAccesserNull g_soResourceIdAccesserNull;
soParamAccesserNull g_soParamAccesserNull;
soAreaEnviromentElementCheckerNull g_soAreaEnviromentElementCheckerNull;
soItemSearchNull g_soItemSearchNull;
soItemPickTransactorNull g_soItemPickTransactorNull;
soGroundTracerNull g_soGroundTracerNull;
soGroundConditionCheckerNull g_soGroundConditionCheckerNull;
soDamageEffectorNull g_soDamageEffectorNull;
soSoundIdExchangerNull g_soSoundIdExchangerNull;
soResourceModuleNull g_soResourceModuleNull(true);
soModelModuleNull g_soModelModuleNull;
soMotionModuleNull g_soMotionModuleNull;
soPostureModuleNull g_soPostureModuleNull;
soGroundModuleNull g_soGroundModuleNull;
soSituationModuleNull g_soSituationModuleNull;
soTeamModuleNull g_soTeamModuleNull;
soCollisionAttackModuleNull g_soCollisionAttackModuleNull;
soCollisionHitModuleNull g_soCollisionHitModuleNull;
soCollisionShieldModuleNull g_soCollisionShieldModuleNull;
soCollisionCatchModuleNull g_soCollisionCatchModuleNull;
soCollisionSearchModuleNull g_soCollisionSearchModuleNull;
soDamageModuleNull g_soDamageModuleNull;
soCatchModuleNull g_soCatchModuleNull;
soCaptureModuleNull g_soCaptureModuleNull;
soStopModuleNull g_soStopModuleNull;
soTurnModuleNull g_soTurnModuleNull;
soShakeModuleNull g_soShakeModuleNull;
soSoundModuleNull g_soSoundModuleNull;
soLinkModuleNull g_soLinkModuleNull;
soVisibilityModuleNull g_soVisibilityModuleNull;
soControllerModuleNull g_soControllerModuleNull;
soCameraModuleNull g_soCameraModuleNull;
soWorkManageModuleNull g_soWorkManageModuleNull;
soDebugModuleNull g_soDebugModuleNull;
soAnimCmdModuleNull g_soAnimCmdModuleNull;
soStatusModuleNull g_soStatusModuleNull;
soGeneralTermDecideModuleNull g_soGeneralTermDecideModuleNull;
soSwitchDecideModuleNull g_soSwitchDecideModuleNull;
soKineticModuleNull g_soKineticModuleNull;
soEventManageModuleNull g_soEventManageModuleNull;
soGenerateArticleManageModuleNull g_soGenerateArticleManageModuleNull;
soEffectModuleNull g_soEffectModuleNull;
soComboModuleNull g_soComboModuleNull;
soAreaModuleNull g_soAreaModuleNull;
soTerritoryModuleNull g_soTerritoryModuleNull;
soTargetSearchModuleNull g_soTargetSearchModuleNull;
soPhysicsModuleNull g_soPhysicsModuleNull;
soSlopeModuleNull g_soSlopeModuleNull;
soShadowModuleNull g_soShadowModuleNull;
soItemManageModuleNull g_soItemManageModuleNull;
soColorBlendModuleNull g_soColorBlendModuleNull;
soJostleModuleNull g_soJostleModuleNull;
soAbnormalModuleNull g_soAbnormalModuleNull;
soSlowModuleNull g_soSlowModuleNull;
soReflectModuleNull g_soReflectModuleNull;
soHeapModuleNull g_soHeapModuleNull;
soParamCustomizeModuleNull g_soParamCustomizeModuleNull;
soGlowModuleNull g_soGlowModuleNull;

const soModuleEnumeration soModuleEnumeration::NullObject(&g_soResourceModuleNull, &g_soModelModuleNull, &g_soMotionModuleNull, &g_soPostureModuleNull, &g_soGroundModuleNull, &g_soSituationModuleNull, &g_soTeamModuleNull, &g_soCollisionAttackModuleNull, &g_soCollisionHitModuleNull, &g_soCollisionShieldModuleNull, &g_soCollisionShieldModuleNull, &g_soCollisionShieldModuleNull, &g_soCollisionCatchModuleNull, &g_soCollisionSearchModuleNull, &g_soDamageModuleNull, &g_soCatchModuleNull, &g_soCaptureModuleNull, &g_soStopModuleNull, &g_soTurnModuleNull, &g_soShakeModuleNull, &g_soSoundModuleNull, &g_soLinkModuleNull, &g_soVisibilityModuleNull, &g_soControllerModuleNull, &g_soCameraModuleNull, &g_soWorkManageModuleNull, &g_soDebugModuleNull, &g_soAnimCmdModuleNull, &g_soStatusModuleNull, &g_soGeneralTermDecideModuleNull, &g_soSwitchDecideModuleNull, &g_soKineticModuleNull, &g_soEventManageModuleNull, &g_soGenerateArticleManageModuleNull, &g_soEffectModuleNull, &g_soComboModuleNull, &g_soAreaModuleNull, &g_soTerritoryModuleNull, &g_soTargetSearchModuleNull, &g_soPhysicsModuleNull, &g_soSlopeModuleNull, &g_soShadowModuleNull, &g_soItemManageModuleNull, &g_soColorBlendModuleNull, &g_soJostleModuleNull, &g_soAbnormalModuleNull, &g_soSlowModuleNull, &g_soReflectModuleNull, &g_soHeapModuleNull, &g_soParamCustomizeModuleNull, &g_soGlowModuleNull);
soModuleAccesserNull g_soModuleAccesserNull;

template <> soArrayFixedNull<const acAnimCmdConv*> soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance;
template <> soArrayFixedNull<soAnimCmdAddressPackConv> soSingletonConcrete<soArrayFixedNull<soAnimCmdAddressPackConv> >::ms_instance;
template <> soArrayNull<soStatusUniqProcess*> soSingletonConcrete<soArrayNull<soStatusUniqProcess*> >::ms_instance;
template <> soArrayNull<soShakeTerm> soSingletonConcrete<soArrayNull<soShakeTerm> >::ms_instance;
template <> soArrayVectorAbstractNull<clTarget> soSingletonConcrete<soArrayVectorAbstractNull<clTarget> >::ms_instance;
template <> soArrayNull<soCollisionAttackAbsolute> soSingletonConcrete<soArrayNull<soCollisionAttackAbsolute> >::ms_instance;
template <> soArrayNull<soModelVirtualNode> soSingletonConcrete<soArrayNull<soModelVirtualNode> >::ms_instance;
template <> soArrayNull<s32> soSingletonConcrete<soArrayNull<s32> >::ms_instance;
template <> soArrayNull<u32> soSingletonConcrete<soArrayNull<u32> >::ms_instance;
template <> soArrayNull<float> soSingletonConcrete<soArrayNull<float> >::ms_instance;
template <> soArrayNull<const char*> soSingletonConcrete<soArrayNull<const char*> >::ms_instance;
template <> soArrayNull<soGeneralFlag<s32> > soSingletonConcrete<soArrayNull<soGeneralFlag<s32> > >::ms_instance;
template <> soArrayNull<soDamage> soSingletonConcrete<soArrayNull<soDamage> >::ms_instance;
template <> soArrayNull<soEffectContinual> soSingletonConcrete<soArrayNull<soEffectContinual> >::ms_instance;
template <> soArrayNull<soEffectTime> soSingletonConcrete<soArrayNull<soEffectTime> >::ms_instance;
template <> soArrayNull<efScreenHandle> soSingletonConcrete<soArrayNull<efScreenHandle> >::ms_instance;
template <> soArrayNull<soTransitionTermPack> soSingletonConcrete<soArrayNull<soTransitionTermPack> >::ms_instance;
soControllerNull g_soControllerNull;
template <> soArrayNull<soControllerImpl> soSingletonConcrete<soArrayNull<soControllerImpl> >::ms_instance;
template <> soArrayNull<soControllerClatter> soSingletonConcrete<soArrayNull<soControllerClatter> >::ms_instance;
template <> soArrayNull<soCameraSubject> soSingletonConcrete<soArrayNull<soCameraSubject> >::ms_instance;
template <> soArrayNull<soPartialAnim> soSingletonConcrete<soArrayNull<soPartialAnim> >::ms_instance;
template <> soArrayNull<soOtherAnim> soSingletonConcrete<soArrayNull<soOtherAnim> >::ms_instance;
soKineticMediatorNull g_soKineticMediatorNull;
soEventObserverRegistrationDescNull g_soEventObserverRegistrationDescNull;
template <> soArrayNull<soAreaWind> soSingletonConcrete<soArrayNull<soAreaWind> >::ms_instance;
template <> soArrayNull<soPhysicsIKHandle> soSingletonConcrete<soArrayNull<soPhysicsIKHandle> >::ms_instance;
template <> soInstanceManagerFullPropertyNull<soCollisionAttackEventObserver*> soEventPresenter<soCollisionAttackEventObserver>::g_nullObserverList;
template <> soArrayNull<soInterpolation<Vec3f> > soSingletonConcrete<soArrayNull<soInterpolation<Vec3f> > >::ms_instance;
template <> soArrayNull<Vec3f> soSingletonConcrete<soArrayNull<Vec3f> >::ms_instance;
template <> soInstanceManagerFullPropertyNull<soCollisionHitEventObserver*> soEventPresenter<soCollisionHitEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCollisionCatchEventObserver*> soEventPresenter<soCollisionCatchEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soDamageEventObserver*> soEventPresenter<soDamageEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soArticleEventObserver*> soEventPresenter<soArticleEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soLinkEventObserver*> soEventPresenter<soLinkEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soAnimCmdEventObserver*> soEventPresenter<soAnimCmdEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCaptureEventObserver*> soEventPresenter<soCaptureEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCatchEventObserver*> soEventPresenter<soCatchEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soStatusEventObserver*> soEventPresenter<soStatusEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCollisionShieldEventObserver*> soEventPresenter<soCollisionShieldEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCollisionReflectorEventObserver*> soEventPresenter<soCollisionReflectorEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCollisionAbsorberEventObserver*> soEventPresenter<soCollisionAbsorberEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soMotionEventObserver*> soEventPresenter<soMotionEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soTeamEventObserver*> soEventPresenter<soTeamEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soSituationEventObserver*> soEventPresenter<soSituationEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soCollisionSearchEventObserver*> soEventPresenter<soCollisionSearchEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soItemManageEventObserver*> soEventPresenter<soItemManageEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soModelEventObserver*> soEventPresenter<soModelEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soDisposeInstanceEventObserver*> soEventPresenter<soDisposeInstanceEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soGimmickEventObserver*> soEventPresenter<soGimmickEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soTurnEventObserver*> soEventPresenter<soTurnEventObserver>::g_nullObserverList;
template <> soInstanceManagerFullPropertyNull<soLogEventObserver*> soEventPresenter<soLogEventObserver>::g_nullObserverList;
template <> soTransitionModuleNull soSingletonConcrete<soTransitionModuleNull>::ms_instance;
template <> soArrayContractibleNull<const acAnimCmdConv*> soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance;
template <> soArrayNull<soTargetSearchRayCheckCache> soSingletonConcrete<soArrayNull<soTargetSearchRayCheckCache> >::ms_instance;
soStatusUniqProcessNull g_soStatusUniqProcessNull;
soMotionAnimObjCacheModuleNull g_soMotionAnimObjCacheModuleNull;



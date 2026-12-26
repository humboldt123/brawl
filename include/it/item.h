// Local shadow of BrawlHeaders: restore shield-collision argument order.
#pragma once

#include <StaticAssert.h>
#include <so/article/so_article.h>
#include <so/stageobject.h>
#include <types.h>
#include <ut/ut_uncopyable.h>
#include <it/it_value_accesser.h>
#include <it/it_gen_archive.h>
#include <it/it_create.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#ifdef IT_ITEM_OBSERVER_CTORS
// Opt-in (it_item.cpp only): BaseItem with its embedded modules as real members, for its constructor and destructor. The
// arrays are the sora_melee instances the unit calls (declared here, not instantiated).
class soMotionAnimObjCacheModule;
#include <so/physics/so_physics_module_impl.h>
#include <ft/builder/ft_dol_instances.h>
#include <ft/builder/ft_dol_types.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/area/so_area_enviroment_element_checker_impl.h>
#include <so/area/so_area_module_impl.h>
#include <so/collision/so_collision_catch_event_presenter.h>
#include <so/camera/so_camera_module_impl.h>
#include <so/camera/so_camera_subject.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/collision/so_collision_group.h>
#include <so/collision/so_collision_hit_group.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/collision/so_collision_hit_part.h>
#include <so/collision/so_collision_search_module_impl.h>
#include <so/collision/so_collision_shield_group.h>
#include <so/collision/so_collision_shield_module_impl.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <so/damage/so_damage_module_actor.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/event/so_event_system.h>
#include <ft/ft_event_unit_instance.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/ground/so_ground_shape_impl.h>
#include <so/ground/so_ground_tracer_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/model/so_model_virtual_node.h>
#include <so/motion/so_motion_anim_obj_cache_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/reflect/so_reflect_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/slow/so_slow_module_simple.h>
#include <so/so_array_queue_impl.h>
#include <so/so_heap_module_impl.h>
#include <so/so_instance_manager.h>
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
#include <so/sound/so_sound_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/team/so_team_impl.h>
#include <so/transition/so_transition_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/work/so_general_work.h>
#include <so/work/so_work_manage_module_impl.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_resource_module_impl.h>

FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 3);
FT_DOL_ARRAY_VECTOR(soOtherAnim, 3);
FT_DOL_ARRAY_VECTOR(soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes>, 4);
FT_DOL_ARRAY_VECTOR(soInterpolation<Vec3f>, 1);
FT_DOL_ARRAY_VECTOR(soGroundShapeImpl, 1);
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 5);
FT_DOL_ARRAY_VECTOR(soCollisionGroup, 5);
FT_DOL_ARRAY_VECTOR(soCollisionAttackAbsolute, 2);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 3);
FT_DOL_ARRAY_VECTOR(soCollisionGroup, 3);
FT_DOL_ARRAY_VECTOR(soCollisionHitGroup, 3);
FT_DOL_ARRAY_VECTOR(soCollisionSearchPart, 1);
FT_DOL_ARRAY_VECTOR(soCollisionShieldPart, 1);
FT_DOL_ARRAY_VECTOR(soCollisionShieldGroup, 1);
FT_DOL_ARRAY_VECTOR(soCollisionCatchPart, 1);
FT_DOL_ARRAY_VECTOR(soDamage, 3);
FT_DOL_ARRAY_VECTOR(soShakeTerm, 4);
FT_DOL_ARRAY_VECTOR(soLinkConnection, 8);
FT_DOL_ARRAY_VECTOR(soControllerClatter, 1);
FT_DOL_ARRAY_VECTOR(s32, 5);
FT_DOL_ARRAY_VECTOR(float, 6);
FT_DOL_ARRAY_VECTOR(soGeneralFlag<s32>, 7);
FT_DOL_ARRAY_VECTOR(float, 14);
FT_DOL_ARRAY_VECTOR(soGeneralFlag<s32>, 16);
FT_DOL_ARRAY_VECTOR(soEffectContinual, 1);
FT_DOL_ARRAY_VECTOR(u32, 1);
FT_DOL_ARRAY_VECTOR(efScreenHandle, 1);
FT_DOL_ARRAY_VECTOR(soAreaWind, 1);

// HYPOTHESIS: gfSlowHandle's constructor stores 0xFF in its first byte (an invalid slow-request id).
class gfSlowHandle {
public:
    u8 m_id;
    gfSlowHandle();
};
#endif

class itCustomizerInterface;
// BaseItem is complete before the Fighter in the original (the sora_enemy damage unit's type information order).
class Fighter;

class BaseItem : public StageObject, public soStatusEventObserver, public soSituationEventObserver, public soCollisionAttackEventObserver, public soCollisionShieldEventObserver, public soCollisionReflectorEventObserver, public soCollisionSearchEventObserver, public soGimmickEventObserver, public soArticle {
protected:
    soModuleAccesser moduleAccesser;
#ifdef IT_ITEM_OBSERVER_CTORS
    soInstanceManagerSimpleEntity<soEventUnit*, soArrayVector<soInstanceUnit<soEventUnit*>, 19> > m_eventUnits; // 0x1AC
    soEventManageModuleImpl m_eventManageModule;                                                     // 0x264
    soEventUnitWithWorkArea<soStatusEventObserver, 20> m_statusEventUnit;                            // 0x278
    soEventUnitWithWorkArea<soAnimCmdEventObserver, 30> m_animCmdEventUnit;                          // 0x394
    soEventUnitWithWorkArea<soDamageEventObserver, 1> m_damageEventUnit;                             // 0x528
    soEventUnitWithWorkArea<soLinkEventObserver, 2> m_linkEventUnit;                                 // 0x560
    soEventUnitWithWorkArea<soSituationEventObserver, 2> m_situationEventUnit;                       // 0x5A4
    soEventUnitWithWorkArea<soGimmickEventObserver, 9> m_gimmickEventUnit;                           // 0x5E8
    soEventUnitWithWorkArea<soCollisionHitEventObserver, 4> m_collisionHitEventUnit;                 // 0x680
    soEventUnitWithWorkArea<soCollisionAttackEventObserver, 4> m_collisionAttackEventUnit;           // 0x6DC
    soEventUnitWithWorkArea<soCollisionShieldEventObserver, 2> m_collisionShieldEventUnit;           // 0x738
    soEventUnitWithWorkArea<soCollisionReflectorEventObserver, 1> m_collisionReflectorEventUnit;     // 0x77C
    soEventUnitWithWorkArea<soCollisionSearchEventObserver, 2> m_collisionSearchEventUnit;           // 0x7B4
    soEventUnitWithWorkArea<soModelEventObserver, 2> m_modelEventUnit;                               // 0x7F8
    soEventUnitWithWorkArea<soArticleEventObserver, 1> m_articleEventUnit;                           // 0x83C
    soEventUnitWithWorkArea<soCollisionCatchEventObserver, 1> m_collisionCatchEventUnit;             // 0x874
    soGroundShapeData m_groundShapeData;                                                                      // 0x8AC
#else
    char _428[1808];
#endif

public:
    // The item's own module accesser (Enemy::getCommunicationItemSituationKind reads its modules directly).
    soModuleAccesser& getEmbeddedModuleAccesser() { return moduleAccesser; }
    void appear(Vec3f* position, int mode, float speed);
    struct Status {
        enum Kind {
            Standby = 0x0,
            Initialize = 0x1,
            Have = 0x2,
            Fall = 0x3,
            Landing = 0x4,
            Throw = 0x5,
            Lost = 0x6,
            Born = 0x7,
        };
        struct Work {
            enum Int {
                Int_Value_1 = 0x20000000,
                Int_Value_2 = 0x20000001,
                Int_Value_3 = 0x20000002,
                Int_Value_4 = 0x20000003,
                Int_Value_5 = 0x20000004,
            };
            enum Float {
                Float_Value_1 = 0x21000000,
                Float_Value_2 = 0x21000001,
                Float_Value_3 = 0x21000002,
                Float_Value_4 = 0x21000003,
                Float_Value_5 = 0x21000004,
                Float_Value_6 = 0x21000005,
            };
            enum Flag {
                Flag_Use_Speed_Power = 0x22000000,
                Flag_Damage = 0x22000001,
                Flag_Dead = 0x22000002,
                Flag_Hit = 0x22000003,
                Flag_Near_Target = 0x22000004,
                Flag_Found = 0x22000005,
                Flag_Lot_Create_Bomb = 0x22000006,
            };
        };
    };

    struct Motion {
        enum Kind {
            Appear = 0x0,
            Have = 0x1,
            Fall = 0x2,
            Throw = 0x3,
            Born = 0x4,
            Lost = 0x5,
        };
    };

    struct Area {
        enum Kind {
            Body = 0x0,
            Wind = 0x1,
            Pickup = 0x2,
        };
    };

    struct Kinetic {
        struct Energy {
            enum Id {
                Id_Rot = 0x0,
                Id_Outer = 0x1,
                Id_Gravity = 0x2,
                Id_Ground = 0x3,
                Id_AI_Move = 0x4,
                Id_AI_Rot = 0x5,
                Id_Motion = 0x6,
                Id_Stop = 0x7,
                Id_Jostle = 0x8,
                Id_Ground_Movement = 0x9,
                Id_Wind = 0xA,

                Id_Control = 0x4,
                Id_Control_Rot = 0x5,
            };
        };
    };

    struct Link : StageObject::Link {
        enum No {
            No_Have = 0x3,
            No_Target = 0x4,
            No_Touch = 0x5, // HYPOTHESIS: the link sendTouchMessage uses
            No_TeamOwner = 0x6,
            No_CreateOwner = 0x7,
        };
    };

    struct AnimCmd {
        enum Type {
            Type_Remove = 0x0,
            Type_Lot_Create = 0x1,

            Type_Set_Rot = 0x3,
            Type_Set_Life_Time = 0x4,
            Type_Set_Counter = 0x5,
            Type_Set_Scale_Anim = 0x6,
            Type_Search_Target = 0x7,
            Type_Set_Notify_Article_Event_Eject = 0x8,
            Type_Create_Item = 0x9,
            Type_Warp_Pos_Target = 0xA,
            Type_Subtract_Hp = 0xB,
            Type_Set_Scale = 0xC,
            Type_Create_Item_Angle = 0xD,
            Type_Get_Node_Global_Pos = 0xE,
            Type_Get_Dist_Vector = 0xF,
            Type_Shoot = 0x10,

            Type_Get_Target_Pos = 0x14,
            Type_Remove_Eatable_Target_Item = 0x15,

            Type_Get_Node_Global_Rot = 0x1A,
            Type_Request_Slow = 0x1B,
            Type_Remove_Slow = 0x1C,
            Type_Set_Team = 0x1D,
            Type_Enable_Area = 0x1E,
            Type_Disable_Area = 0x1F,
            Type_Disable_Eatable_Target_Item_Pickup = 0x20,
            Type_Set_Pos_Target = 0x21,
        };

        enum EventKind {
            Event_Damage = 0x0,
            Event_Info_Window = 0x1,
            Event_Counter = 0x2,
            Event_Bound = 0x3,
        };
    };

    struct Instance {
        struct Work {
            enum Int {
                Int_Value_1 = 0x10000000,
                Int_Value_2 = 0x10000001,
                Int_Value_3 = 0x10000002,
                Int_Value_4 = 0x10000003,
                Int_Bound_Flag = 0x10000004, // writes 0x10 in itKineticModuleImpl::characterBound, writes on soKineticModuleImpl::updateNormal/updateRolling depending on bounce type,  writes 0x1/0x2 depending on which counter is finished
                Int_Value_6 = 0x10000005,
                Int_Life_Time_Max = 0x10000006,
                Int_Have_Node_Index = 0x10000007,
                Int_Trait_Flag = 0x10000008,
                Int_Life_Time = 0x10000009,
                Int_No_Damage_Frame = 0x1000000A,
                Int_Counter = 0x1000000B,
                Int_Counter_2 = 0x1000000C,
                Int_Message = 0x1000000D,
                Int_Message_Enemy = 0x1000000E, // used in SmashPlate and getCommunicationItemPortData
                Int_Scale_Anim_Type = 0x1000000F,
                Int_Scale_Anim_Counter = 0x10000010,
                Int_Scale_Anim_Node_Index = 0x10000011,
                Int_Scale_Anim_Counter_Limit = 0x10000012,
                Int_Target_Task_Id = 0x10000013,
                Int_Child_Task_Id = 0x10000014,
                Int_Rotate_Node_Index = 0x10000015,
                Int_Hit_Kind = 0x10000016,
                Int_Bound_Count = 0x10000017,
                Int_SE_Bound_Id = 0x10000018,
                Int_SE_Water_Id = 0x10000019,
                Int_SE_Reflect_Id = 0x1000001A,
                Int_SE_Lost_Id = 0x1000001B,
                Int_Throw_Frame = 0x1000001C,
                Int_Attack_Serial_Id = 0x1000001d,
                Int_Attack_Kind = 0x1000001e,
            };
            enum Float {
                Float_Value_1 = 0x11000000,
                Float_Value_2 = 0x11000001,
                Float_Value_3 = 0x11000002,
                Float_Value_4 = 0x11000003,
                Float_Value_5 = 0x11000004,
                Float_Value_6 = 0x11000005,
                Float_Hp = 0x11000006,
                Float_Target_Pos_X = 0x11000007,
                Float_Target_Pos_Y = 0x11000008,
                Float_Scale_Anim_Min = 0x11000009,
                Float_Scale_Anim_Max = 0x1100000a,
                Float_Scale_Anim_Now = 0x1100000b,
                Float_Base_Scale = 0x1100000c,
                Float_Inhaled_Count = 0x1100000d,
            };
            enum Flag {
                Flag_Value_1 = 0x12000000,
                Flag_Value_2 = 0x12000001,
                Flag_Value_3 = 0x12000002,
                Flag_Value_4 = 0x12000003,
                Flag_Reaction = 0x12000004,
                Flag_Reflect_Ground = 0x12000005,
                Flag_Vanish = 0x12000006,
                Flag_Target_Found = 0x12000007,
                Flag_Disable_Jostle = 0x12000008,
                Flag_unk = 0x12000009,
                Flag_Auto_Play_Lost_Effect = 0x1200000A,
                Flag_Ground_Lost = 0x1200000c,
                Flag_Water = 0x1200000d,
                Flag_Apply_World_Move = 0x1200000E,
                Flag_Eatable = 0x1200000f,
            };
        };
    };

    struct Lot {
        enum State {
            State_Error = 0x0,
            State_Miss = 0x1,
            State_Bomb = 0x2,
            State_Hit = 0x3,
        };
    };

    struct Target {
        enum Type {
            Current_Target = 0x0,
            Myself = 0x1,
            Near_Fighter = 0x2,
            Random_Fighter = 0x3,
            Random_Out_Of_Camera = 0x4,
            Camera_Target = 0x5,
            Create_Owner = 0x6,
            Create_Owner_Target = 0x7,
            Target_Infield = 0x9,
            Many_Side = 0xA,
            Under_Ground = 0xB,
            Under_Ground_2 = 0xC, // TODO: Figure out difference
            Near_Food = 0xD,
            Random_Out_Of_Camera_Lr = 0xE,
            None = 0xF,
            Ike_Final = 0x10,
            Random_Item_Drop_Pos = 0x11,
            Near_Fighter_All = 0x12,
            Many_Side_Fix = 0x13,
        };
    };

    struct Scale {
        enum AnimType {
            Anim_None = -0x1,
            Anim_Normal = 0x0,
            Anim_Loop = 0x1,
            Anim_Small_To_Normal = 0x2,
            Anim_Interpolate = 0x3,
            Anim_Keep = 0x4,
        };
    };

    typedef itParam::BoundFlag BoundFlag;
    typedef itParam::BoundMask BoundMask;

    int m_instanceId;
#ifdef IT_ITEM_OBSERVER_CTORS // BaseItem copies the two halves one by one
    itKind m_kind;
    u32 m_variation;
#else
    union {
        struct {
            ItemKind m_itemKind;
        };
        struct {
            itKind m_kind;
            u32 m_variation;
        };
    };
#endif
    int m_createOwnerTaskId;
    itKind m_lotCreateKind;
    itCustomizerInterface* m_customizer;
    u8 m_2260;
    char _2261[7];
    itArchive* m_itArchive;
    float m_strongestAttackPower;
    int m_hitStopFrames;
#ifdef IT_ITEM_OBSERVER_CTORS
    soHeapModuleImpl m_heapModule;                                                    // 0x8E8
    itResourceIdAccesserImpl m_resourceIdAccesser;                                    // 0x900
    itResourceModuleImpl m_resourceModule;                                            // 0x920
    soArrayVector<soModelNodeSetUp, 3> m_modelNodeSetUps;                             // 0x95C
    soModelModuleImpl m_modelModule;                                                  // 0xA04
    soArrayContractibleTable<const soMotionData> m_motionTable;                       // 0xAD0
    soTransitionModuleEntity<2, 1> m_motionTransition;                                // 0xAE0
    soArrayVector<soOtherAnim, 3> m_otherAnims;                                       // 0xB44
    soArrayVector<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes>, 4> m_motionCaches; // 0xBD4
    soMotionAnimObjCacheModuleImpl m_motionCacheModule;                               // 0xC00
    soMotionModuleImpl m_motionModule;                                                // 0xC08
    soArrayVector<soInterpolation<Vec3f>, 1> m_postureInterpolations;                 // 0xD78
    soPostureModuleImpl m_postureModule;                                              // 0xDB4
    soArrayVector<soGroundShapeImpl, 1> m_groundShapes;                               // 0xE2C
    soGroundModuleImpl m_groundModule;                                                // 0xE7C
    soGroundTracerImpl m_groundTracer;                                                // 0xED4
    u8 m_unkEFC[8];                                                                   // 0xEFC
    soSituationModuleImpl m_situationModule;                                          // 0xF04
    soTeamImpl m_team;                                                                // 0xF40
    soTeamImpl m_hitTeam;                                                             // 0xF50
    soTeamModuleImpl m_teamModule;                                                    // 0xF60
    soArrayVector<soCollisionAttackPart, 5> m_attackParts;                            // 0xFA4
    soArrayVector<soCollisionGroup, 5> m_attackGroups;                                // 0x1280
    soArrayVector<soCollisionAttackAbsolute, 2> m_attackAbsolutes;                    // 0x14E4
    soCollisionAttackModuleImpl m_collisionAttackModule;                              // 0x15C0
    soArrayVector<soCollisionHitPart, 3> m_hitParts;                                  // 0x1660
    soArrayVector<soCollisionGroup, 3> m_hitGroups;                                   // 0x17A4
    soArrayVector<soCollisionHitGroup, 3> m_hitGroupInfos;                            // 0x1918
    soCollisionHitModuleImpl m_collisionHitModule;                                    // 0x19CC
    soArrayVector<soCollisionSearchPart, 1> m_searchParts;                            // 0x1A34
    soCollisionSearchModuleImpl m_collisionSearchModule;                              // 0x1AA0
    soArrayVector<soCollisionShieldPart, 1> m_shieldParts;                            // 0x1BA8
    soArrayVector<soCollisionShieldGroup, 1> m_shieldGroupInfos;                      // 0x1C14
    soArrayVector<soCollisionGroup, 1> m_shieldGroups;                                // 0x1CD8
    soCollisionShieldEventPresenterShield m_shieldPresenter;                          // 0x1D5C
    soCollisionShieldModuleImpl m_collisionShieldModule;                              // 0x1D6C
    soArrayVector<soCollisionShieldPart, 1> m_reflectorParts;                         // 0x1DC0
    soArrayVector<soCollisionShieldGroup, 1> m_reflectorGroupInfos;                   // 0x1E2C
    soArrayVector<soCollisionGroup, 1> m_reflectorGroups;                             // 0x1EF0
    soArrayVector<soCollisionCatchPart, 1> m_catchParts;                              // 0x1F74
    soCollisionCatchModuleImpl m_collisionCatchModule;                                // 0x1FDC
    soCollisionShieldEventPresenterReflector m_reflectorPresenter;                    // 0x20C0
    soCollisionShieldModuleImpl m_collisionReflectorModule;                           // 0x20D0
    int m_reflectCount;                                                               // 0x2124
    Vec2f m_shieldReflectDir;                                                         // 0x2128
    bool m_isShieldReflect;                                                           // 0x2130
    soArrayVector<soDamage, 3> m_damages;                                             // 0x2134
    soDamageModuleActor m_damageModule;                                               // 0x2320
    soCatchModuleImpl m_catchModule;                                                  // 0x2424
    soGlowModuleSimple m_glowModule;                                                  // 0x2488
    soStopModuleImpl m_stopModule;                                                    // 0x24A0
    soTurnModuleImpl m_turnModule;                                                    // 0x24C4
    soArrayVector<soShakeTerm, 4> m_shakeTerms;                                       // 0x24FC
    soShakeModuleImpl m_shakeModule;                                                  // 0x2578
    soSound3dGeneratorAccesserImpl m_sound3dGeneratorAccesser;                        // 0x2594
    soSoundModuleImpl m_soundModule;                                                  // 0x25A0
    soArrayVector<soLinkConnection, 8> m_linkConnections;                             // 0x25FC
    soLinkModuleImpl m_linkModule;                                                    // 0x27A8
    soVisibilityModuleSimple m_visibilityModule;                                      // 0x27FC
    soArrayVector<soControllerClatter, 1> m_controllerClatters;                       // 0x2810
    soControllerModuleLinkRef m_controllerModule;                                     // 0x2830
    soArrayVector<soCameraSubject, 1> m_cameraSubjects;                               // 0x284C
    soCameraRange m_cameraRange;                                                      // 0x289C
    soSet<soCameraRange> m_cameraRanges;                                              // 0x28B0
    soCameraClipSphere m_cameraClipSphere;                                            // 0x28B8
    soSet<soCameraClipSphere> m_cameraClipSpheres;                                    // 0x28CC
    soCameraModuleImpl m_cameraModule;                                                // 0x28D4
    soArrayVector<s32, 5> m_statusIntWorks;                                           // 0x28F8
    soArrayVector<float, 6> m_statusFloatWorks;                                       // 0x2918
    soArrayVector<soGeneralFlag<s32>, 7> m_statusFlagWorks;                           // 0x293C
    soGeneralWork m_statusWork;                                                       // 0x2964
    soArrayVector<s32, 31> m_intWorks;                                                // 0x297C
    soArrayVector<float, 14> m_floatWorks;                                            // 0x2A04
    soArrayVector<soGeneralFlag<s32>, 16> m_flagWorks;                                // 0x2A48
    soGeneralWork m_generalWork;                                                      // 0x2A94
    soWorkManageModuleImpl m_workManageModule;                                        // 0x2AAC
    soTransitionModuleEntity<12, 1> m_statusTransition;                               // 0x2AE0
    soArrayVector<soStatusUniqProcess*, 8> m_statusUniqProcesses;                     // 0x2BE4
    soArrayContractibleTable<const soStatusData> m_statusTable;                       // 0x2C10
    soArrayQueueImpl<soArrayVector<s32, 1> > m_statusChangeRequests;                  // 0x2C20
    soStatusModuleImpl m_statusModule;                                                // 0x2C34
    soAnimCmdInterpreter m_animCmdInterpreter1;                                       // 0x2CE0
    soAnimCmdInterpreter m_animCmdInterpreter2;                                       // 0x2D30
    soAnimCmdInterpreter m_animCmdInterpreter3;                                       // 0x2D80
    soAnimCmdInterpreter m_animCmdInterpreter0;                                       // 0x2DD0
    soAnimCmdInterpreter m_animCmdInterpreter4;                                       // 0x2E20
    soAnimCmdInterpreter m_animCmdInterpreter5;                                       // 0x2E70
    soArrayVector<acCmdInterpreterStackData, 8> m_animCmdStacks[6];                   // 0x2EC0
    // HYPOTHESIS: three anim command lists per motion, one per status and two shared ones.
    soArrayContractibleTable<const acAnimCmdConv*> m_motionCmdTable1;                 // 0x32C8
    soArrayContractibleTable<const acAnimCmdConv*> m_motionCmdTable2;                 // 0x32D8
    soArrayContractibleTable<const acAnimCmdConv*> m_motionCmdTable3;                 // 0x32E8
    soArrayContractibleTable<const acAnimCmdConv*> m_statusCmdTable;                  // 0x32F8
    soArrayContractibleTable<const acAnimCmdConv*> m_commonCmdTable1;                 // 0x3308
    soArrayContractibleTable<const acAnimCmdConv*> m_commonCmdTable2;                 // 0x3318
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack1;                          // 0x3328
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack2;                          // 0x3344
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack3;                          // 0x3360
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack0;                          // 0x337C
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack4;                          // 0x3398
    soAnimCmdAddressPackArraySeparate m_animCmdAddressPack5;                          // 0x33B4
    soAnimCmdModuleImpl m_animCmdModule;                                              // 0x33D0
    soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 6> m_animCmdControlUnits; // 0x33F4
    itKineticModuleImpl m_kineticModule;                                              // 0x3474
    soArrayVector<soEffectContinual, 1> m_effectContinuals;                           // 0x3878
    soArrayVector<u32, 1> m_effectHandles;                                            // 0x38B0
    soArrayVector<efScreenHandle, 1> m_effectScreens;                                 // 0x38C0
    soEffectModuleImpl m_effectModule;                                                // 0x38CC
    soPhysicsModuleImpl m_physicsModule;                                              // 0x3A04
    soAreaEnviromentElementCheckerImpl m_areaElementChecker;                          // 0x3A4C
    soAreaModuleImpl m_areaModule;                                                    // 0x3A68
    soArrayVector<soAreaInstance, 3> m_areaInstances;                                 // 0x3AB4
    soAreaData m_areaDatas[3];                                                        // 0x3B2C
    soArrayVector<soAreaContactLog, 8> m_areaContactLogs;                             // 0x3B8C
    soArrayVector<soAreaWind, 1> m_areaWinds;                                         // 0x3C58
    bool m_isPickUpArea;                                                              // 0x3C68
    soJostleModuleImpl m_jostleModule;                                                // 0x3C6C
    soSlowModuleSimple m_slowModule;                                                  // 0x3CB8
    soReflectModuleImpl m_reflectModule;                                              // 0x3CD0
    soParamCustomizeModuleImpl m_paramCustomizeModule;                                // 0x3D10
#else
    char _2280[13368];
#endif
    int m_articleId;
#ifdef IT_ITEM_OBSERVER_CTORS
    u8 m_unk3D24;
    u8 m_unk3D25;
    bool m_unk3D26;
    bool m_unk3D27;
    itGenId m_genId;
    int m_unk3D2C;
#else
    char _15652[4];
    itGenId m_genId;
    char _15660[4];
#endif
    int m_attackHitTaskId;
    int m_searchHitTaskId;
    int m_15672;
    int m_15676;
    u8 searchHitCollisionIndex;
    u8 m_15681;
    char _15682[2];
    Vec3f m_searchHitPos;
    Vec3f m_startInhaledPos;
#ifdef IT_ITEM_OBSERVER_CTORS
    gfSlowHandle m_slowHandle; // 0x3D5C
    bool m_isActivatedInSlow;  // 0x3D5D
#else
    char _15708[4];
#endif

    BaseItem(itCreate* create);
    // Wario Bike Item calls these four nonvirtual item controls (main map/REL relocations).
    void resetRotation(Vec3f* rotation);
    void resetDamage();
    void addSpeed(Vec3f* speed, bool);
    void setOwnerScale(float scale);
    // HYPOTHESIS: original formal ordering and pointer qualifiers. The native
    // entries take a velocity pointer and facing; throwAttack also takes power.
    void throwAttack(float lr, Vec3f* velocity, float powerMulStatus);
    // Map name, HYPOTHESIS: argument order. Also moves the item to pos and ends the model constraint.
    void throwAttack(Vec3f* pos, float lr, Vec3f* velocity, float powerMulStatus);
    void fall(Vec3f* velocity, float lr);
    virtual void processUpdate();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processHit();
    virtual void processFixCamera();
    virtual void processGameProc();
    virtual void renderPre();
    virtual void renderDebug();
    virtual ~BaseItem();

    virtual void updatePosture(bool);
    virtual soKind soGetKind();
    virtual int soGetSubKind();
    virtual void updateNodeSRT();
    virtual bool isTreadPassive();
    virtual bool isObserv(char unk1);
#if defined(FT_FIGHTER_ANIMCMD_LONG) || defined(YK_STAGE_FULL)
    // The override must follow the StageObject slot (long) so that it does not add a vtable slot in those units.
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
#else
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#endif
    virtual void notifyEventLink(soLinkEventArgs *eventInfo, soModuleAccesser* moduleAccesser, StageObject*, int unk4);

    // TODO: Verify parameters
    virtual void reset(Vec3f* pos, float lr, float);
    virtual void remove();
    virtual int getArticleId();
    virtual s16 getArticleEventManageId();
    virtual int getTaskId();
    virtual void linkOwner(int, int);
    virtual void unlinkOwner(int);
    virtual bool isActiveArticle();
    virtual void deactivateArticle();
    virtual void changeMotion(int motionKind, bool);
    virtual void changeStatus(int statusKind);
#ifdef IT_ITEM_VISIBILITY_CALLER_TYPES
    // BYTES: Captain Falcon's Final Smash routine passes a 0/1 compare result without narrowing it and tests the returned
    // word whole, so its original declaration had (bool) and an int-sized return here.
    // HYPOTHESIS: these are the real types; the other callers and it_item.cpp still build with the u8 forms.
    virtual void setVisibilityWhole(bool);
    virtual void setVisibilityWholeForce(bool);
    virtual int getVisibilityWhole();
#else
    virtual void setVisibilityWhole(bool);
    virtual void setVisibilityWholeForce(bool);
    virtual u8 getVisibilityWhole();
#endif
    virtual void setSituationKind(SituationKind);
    virtual bool isConstraint(bool);
    virtual void setConstraintTargetNode(int);
    virtual bool isSyncOwnerStatus();
    virtual void setSyncOwnerStatus(bool);
    virtual void setAttackPowerMulPattern(float);
    virtual void setArticleId(int articleId);
    virtual void setLogAttackInfo(soLogAttackInfo* logAttackInfo);
    virtual soLogAttackInfo getLogAttackInfo();
    virtual void updateLogAttackInfo();
    virtual void deactivate();
    virtual void have(int taskId, int, int);
    virtual void action(int, float);
    virtual void setGlowAttack(int glowAttack);
    virtual int getGlowAttack();
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionShieldCheck();
    virtual void notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionReflectorSearch(soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionReflectorCheck();
#ifdef IT_ITEM_COLLISION_SEARCH_LOG_CONST
    // Opt-in for the unit that defines it (it_item.cpp). BYTES: the log is const, like the attack handler's above.
    virtual void notifyEventCollisionSearch(const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
#else
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
#endif
    virtual bool notifyEventCollisionSearchCheck();
    virtual void notifyEventInfoWindow(int);
    virtual void notifyEventGimmick(soGimmickEventArgs* eventInfo, int* taskId);
    virtual void presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID);
    virtual void onDamage(int damageStatusKind, soDamageLog*);
    virtual bool isUseTurnDamage();
    virtual bool isUseSpeedDamage();
    virtual bool isUseShake();

    float getParam(itValueAccesser::ParamFloat param);
    int getParam(itValueAccesser::ParamInt param);
    float getParamFloat(u32 param);
    int getParamInt(u32 param);
    bool isHaved();
    int getTeamOwnerTaskId();
    void setTeamOwnerTaskId(int taskId);
    void setTeamOwnerTaskId(BaseItem* other);

    void setSafePos(Vec2f* pos);
    void warp(Vec3f* pos);
    void setVanishMode(bool);
    void setRenderPriority(u8 priority); // Added locally: sora_melee 0x28E7B4 (st_heal)
#ifdef IT_SEND_TOUCH_MESSAGE_U8
    // The touch result is a byte that callers switch on (it_customizer reads 1 and 2).
    u8 sendTouchMessage(int taskId, Vec3f* pos, float);
#else
    bool sendTouchMessage(int taskId, Vec3f* pos, float);
#endif

    // Members implemented in mo_melee/sora_melee/it/it_item.cpp.
    itKind getItKind();
    u32 getItVariation();
    itCustomizerInterface* getCustomizer();
    int getLotCreateItKind();
    void* getIndefinite(u32 id);
    bool isUseOuterRes();
    bool isVanishMode();
    float getInhaledCount();
    void setSmashPlateFigurelized(int figurelized);
    void requestLost();
    // HYPOTHESIS: parameters, read off the body (the name is the map's).
    void lotCreate(itGenId genId, const Vec2f* offset);
    void born();
    Vec3f getPos();
    Vec3f getRot();
    void onUpdateAiMove(Vec2f*, Vec2f*, Vec2f*);
    void onUpdateAiDir(Vec2f*, Vec2f*, Vec2f*, Vec2f*);
    void onUpdateKinetic();
    void onPreBound(Vec2f*, BoundMask);
    bool onPreDamageCheck(int damageStatusKind, soDamageLog*);
    bool isSafe();
    int getBullet();
    u32 shootBlanks(u32 count);
    u32 shoot(u32 count, float lr, float speed);
    static void removeModelConstraint(soModuleAccesser* accesser, int statusKind, bool adjustPosture);
    int getResult();
    void setHavedLog(int index, bool haved);
    int getTeamNo();
    bool isSmashPlateFigurelized();
    bool isInhaled();
    void move(Vec3f* pos);
    void resetLr(float lr);
    void standby(bool force);
    bool isPickUp();
    void setPickUpAreaRequest(bool request);
    bool isEatable();
    void setTeam(int team);
    bool isCanInhaled();
    Vec3f getStartInhaledPos();
    bool isSteal();
    void setModelScale(float scale);
    // HYPOTHESIS: names/signatures from the map and the call sites; the first two may be virtual in the original.
    int enumFighter(StageObject** out, u32 flags);
    void updateScaleAnim();
    // HYPOTHESIS: parameters read off the call sites in inhaled (a frame step and the position to suck the item to).
    bool inhaled(Vec3f* pos, float step);
    void reqLostEffect();
    // HYPOTHESIS: read off the call sites in appear; the speed argument is a plain 2D speed.
    void appear1(Vec3f* speed, float rate);
    void setupThrowAttack(float lr, float powerMulStatus, Vec3f* direction);
    bool onShield();
    bool onReflect();
    // HYPOTHESIS: parameter meaning read off the call to setModelConstraintPosOrt.
    void setTarget(int taskId);
    bool setModelConstraint(int taskId, int targetNode, int node);
    float getAttackPower(int index);
    int getTrait();
    BaseItem* getCreaterItem();
    float getLinkOwnerScale();
    Vec3f getHavedParentSafePos();
    void updateOwnerScale(BaseItem* owner);
    void setScaleAnimation(float scaleMax, float scaleMin, int nodeIndex, int counterLimit);
    void requestAnimEvent(u32 frame);
    void setScale(float scale);
    void updateLifeTime();
    // Map name (HYPOTHESIS: signature); fills in the task and the position of the target the type (Target::Type) asks for.
    bool searchTarget(int* taskId, Vec3f* pos, int type);
    using StageObject::activate;
    void activate(itCreate* create);
};
static_assert(sizeof(BaseItem) == 0x3d60, "Class is wrong size!");

class itCustomizerInterface : public utUnCopyable, public soNullable {
public:
    virtual ~itCustomizerInterface() {}
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual void onProcessUpdate(BaseItem* item);
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    // The default implementations return a value (true / false); the BrawlHeaders customizers still override them as void,
    // so only the item.cpp unit sees the real type.
    virtual bool onProcessFixPosition(BaseItem* item);
#else
    virtual void onProcessFixPosition(BaseItem* item);
#endif
    virtual void onProcessHit(BaseItem* item);
    virtual void onProcessFixCamera(BaseItem* item);
    virtual void onProcessGameProc(BaseItem* item);
    virtual void onRenderPre(BaseItem* item);
    virtual void onRenderDebug(BaseItem* item);
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#else
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#else
    virtual void onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#endif
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onNotifyEventCaptureStatus(BaseItem* item); // TODO
    virtual void onNotifyEventGimmick(BaseItem* item, soGimmickEventArgs* eventInfo, int* taskId);
    virtual void onUpdateKinetic(BaseItem* item);
    virtual void onUpdateAiDir(BaseItem* item, Vec2f*, Vec2f*, Vec2f*, Vec2f*);
    virtual void onUpdateAiMove(BaseItem* item, Vec2f*, Vec2f*, Vec2f*);
    virtual bool onSearchTarget(BaseItem* item, int* taskId, Vec3f* pos, int);
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
    virtual void onThrowAttack(BaseItem* item, float* lr, Vec3f* speed, Vec3f* spin, float* powerMulStatus, bool*);
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual int onResult(BaseItem* item);
    virtual bool onHave(BaseItem* item, int);
    virtual bool onPreDamageCheck(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool onDamage(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool onReflect(BaseItem* item);
    virtual void onPreBound(BaseItem* item, Vec2f*, BaseItem::BoundMask);
    virtual bool onRemoveModelConstraint(BaseItem* item, int);
    virtual bool onEnumFighter(BaseItem* item, Fighter* fighter);
    virtual int onGetLayerType(BaseItem* item);
    virtual bool isTreadPassive(BaseItem* item);
    virtual bool isUseTurnDamage(BaseItem* item);
    virtual bool isUseSpeedDamage(BaseItem* item);
    virtual bool isUseShake(BaseItem* item);
    virtual bool isUseScaleZ(BaseItem* item);
    virtual bool isUseThrowRotParam(BaseItem* item);
    virtual bool isSafe(BaseItem* item);
    virtual bool isConstraintHave(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
    virtual bool isUsePhysics(BaseItem* item);
};
static_assert(sizeof(itCustomizerInterface) == 12, "Class is wrong size!");

template <class T>
class itCustomizer : public itCustomizerInterface {
public:
    virtual ~itCustomizer() {}
    static T* getInstance();
};

class itNullCustomizer : public itCustomizer<itNullCustomizer> {
public:
    virtual ~itNullCustomizer();

    static itNullCustomizer* getInstance();
};
static_assert(sizeof(itNullCustomizer) == 12, "Class is wrong size!");

class itGroundConditionCheckerImpl : public soGroundConditionChecker {
public:
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser);
    static itGroundConditionCheckerImpl* getInstance();
};

#include <cm/cm_camera_controller.h>
#include <cm/cm_subject.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gr/gr_madein.h>
#include <gm/gm_lib.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/math/math_triangular.h>
#include <snd/snd_id.h>
#include <snd/snd_system.h>
#include <st_tengan/gr_tengan.h>
#include <st_tengan/gr_tengan_bg.h>
#include <st_tengan/gr_tengan_floor.h>
#include <st_tengan/gr_tengan_ashiba.h>
#include <st/stage.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <types.h>
#include <gf/gf_copyefb.h>
#include <gf/gf_slow_manager.h>

#include <st_tengan/st_tengan.h>
#include <st_tengan/st_tengan_data.h>


#include <gm/gm_global.h>
#include <ec/ec_mgr.h>
#include <OS/OSError.h>
#include <cm/cm_quake.h>
#include <ef/ef_screen.h>
#include <ai/ai_mgr.h>

stClassInfoImpl<Stages::Tengan, stTengan> stTengan::bss_loc_14;

// The clamp the link maps list as clampf in three fighter units, expanded in place here.
static inline float clampf(float value, float min, float max) {
    value = nw4r::math::FSelect(value - min, value, min);
    return nw4r::math::FSelect(value - max, max, value);
}

stTengan::stTengan() : stMelee("stTengan", Stages::Tengan) {
    m_slow = 0xff;
    unk1d8 = 0.0;
    m_substage = 0;
    unk1dc = 0.0;
    m_rollTargetDegrees = 0.0;
    m_rollDegrees = 0.0;
    m_rollDirection = 0.0;
    m_rollSpeed = 0.0;
    m_reverseTargetDegrees = 0.0;
    m_reverseDegrees = 0.0;
    m_reverseDirection = 0.0;
    m_reverseSpeed = 0.0;
    unk200 = 0.0;
    unk210 = -1;
    unk214 = 0;
    m_lastCresseliaEvent = -1;
    posDialga.m_x = 0.0;
    posDialga.m_y = 0.0;
    posDialga.m_z = 0.0;
    m_posLaser.m_x = 0.0;
    m_posLaser.m_y = 0.0;
    m_posLaser.m_z = 0.0;
    unke4c = 0;
    unke50 = 0;
    m_legendEventActive = 0;
    unke55 = 0;
    unke58 = 0.0;
    unke5c = 0.0;
    unke60 = 0;
    m_rebuildTimer = 0.0;
    m_stateFloor[0] = 0;
    m_stateFloor[1] = 0;
    m_stateFloor[2] = 0;
    unke6b = 0;
    memset(posAshibaWork, 0, sizeof(posAshibaWork));
    m_laserSoundHandle = -1;
    m_dropSoundHandle = -1;
    unkea4 = 0.0;
    unkea8 = 0;
    unkeac = 0;
    unkeb0 = -1;
    m_randomCallEffectHandle = 0;
    unkeb8 = 0;
    unkeb9 = 0;
    unkeba = 0;
    m_posSonic.m_x = 0.0;
    m_posSonic.m_y = 0.0;
    m_posSonic.m_z = 0.0;
    unkec8 = 0;
    m_rotSonic.m_x = 0.0;
    m_rotSonic.m_y = 0.0;
    m_rotSonic.m_z = 0.0;
    unked8 = 0.0;
    m_boomerangEffectHandle = 0;
    m_auraSoundHandle = -1;
    m_boomerangSoundHandle = -1;
    m_pendingLegendSound = snd_se_invalid;
    m_legendSoundDelayFrames = 0.0;
    m_boomerangMotion = 0;
    m_slow = 0xff;
}

stTengan* stTengan::create() {
    return new (Heaps::StageInstance) stTengan;
}

stTengan::~stTengan() {
    releaseArchive();
    {
        gfCopyEFBMgr* copyEFB = gfCopyEFBMgr::getInstance();
        copyEFB->m_104 = false;
    }
    {
        gfCopyEFBMgr* copyEFB = gfCopyEFBMgr::getInstance();
        copyEFB->m_108 = 0x80;
    }
    g_gfSceneRoot->m_transformFlag.m_mask &= 0xFFFFFF;
    if (m_slow != 0xff) {
        const u8& ref = m_slow;
        u8 copy = ref;
        gfSlowManager::removeRequest(copy);
    }
}

bool stTengan::loading() {
    return true;
}

void stTengan::createObj()
{
    testStageParamInit(m_fileData, 0xA);
    testStageDataInit(m_fileData, 0x14, 0x118);
    switch(g_GameGlobal->m_modeMelee->m_meleeInitData.m_subStageKind) {
        case 0:
        default:
            m_substage = 0;
            break;
        case 1:
            m_substage = 1;
            break;
        case 2:
            m_substage = 2;
            break;
    }

    createObjEnkei(0);
    createObjEnkei(1);
    createObjBg(2);
    grMadein* ground;
    if (m_substage == 0) {
        createObjDialga(3);
    } else {
        ground = grMadein::create(20, "dummy", "dummy",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();
    }
    createObjAshiba(4);
    createObjAshiba(5);
    createObjFloor(6);
    createObjFloor(7);
    createObjFloor(8);
    createObjFloor(9);
    createObjFloor(10);
    createObjSkyLaser(11);
    createObjSkyLaser(12);
    createObjSkyLaser(13);
    createObjSkyLaser(14);
    createObjDialga(15);
    createObjDialga(16);
    createObjDialga(17);

    if (m_substage == 1) {
        createObjDialga(18);
    } else {
        ground = grMadein::create(20, "dummy", "dummy",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();
    }

    if (m_substage == 2) {
        createObjDialga(19);
    } else {
        ground = grMadein::create(20, "dummy", "dummy",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();
    }

    Vec3f offset;
    soCollisionAttackData* attack;
    ground = grMadein::create(20, "LaserAttackPointShort", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 0.0f;
    offset.m_y = -100.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 100;
    attack->m_reactionFix = 70;
    attack->m_reactionAdd = 0;
    attack->m_power = 1;
    attack->m_vector = 160;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_M;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Pos;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "LaserAttackPointLong", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 0.0f;
    offset.m_y = -180.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 100;
    attack->m_reactionFix = 70;
    attack->m_reactionAdd = 0;
    attack->m_power = 1;
    attack->m_vector = 160;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_M;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Pos;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "LaserAttackPointSide", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 400.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 100;
    attack->m_reactionFix = 70;
    attack->m_reactionAdd = 0;
    attack->m_power = 1;
    attack->m_vector = 361;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_M;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "LaserAttackPointSide", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 0.0f;
    offset.m_y = -100.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 150;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 80;
    attack->m_power = 5;
    attack->m_vector = 361;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_L;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "LaserAttackPointSide", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 0.0f;
    offset.m_y = -180.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 150;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 80;
    attack->m_power = 5;
    attack->m_vector = 361;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_L;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "LaserAttackPointSide", "LaserAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 400.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    ground->setAttack(15.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 130;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 120;
    attack->m_power = 5;
    attack->m_vector = 30;
    attack->m_nodeIndex = 0;
    attack->m_size = 15.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_L;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 2;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Forward;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();

    ground = grMadein::create(20, "AuraAttackPoint", "AuraAttackPoint", Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    offset.m_x = 0.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    ground->setAttack(30.0f, &offset);
    ground->setAttackPreset(grMadein::Attack_Overwrite);
    attack = ground->getOverwriteAttackData();
    attack->m_reactionEffect = 50;
    attack->m_reactionFix = 0;
    attack->m_reactionAdd = 90;
    attack->m_power = 25;
    attack->m_vector = 70;
    attack->m_nodeIndex = 0;
    attack->m_size = 34.0f;
    attack->m_offsetPos.m_x = offset.m_x;
    attack->m_offsetPos.m_y = offset.m_y;
    attack->m_offsetPos.m_z = offset.m_z;
    attack->m_attribute = soCollisionAttackData::Attribute_Normal;
    attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
    attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
    attack->m_targetLr = false;
    attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
    attack->m_noScale = false;
    attack->m_soundLevel = soCollisionAttackData::Sound_Level_L;
    attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Elec;
    attack->m_isDirect = false;
    attack->m_targetPart = soCollision::PART_MASK_ALL;
    attack->m_isShieldable = true;
    attack->m_serialHitFrame = 0;
    attack->m_isReflectable = false;
    attack->m_isAbsorbable = false;
    attack->m_isInvalidInvincible = false;
    attack->m_isInvalidXlu = false;
    attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
    attack->m_isCatch = false;
    attack->m_noTeam = false;
    attack->m_noHitStop = false;
    attack->m_noEffect = false;
    attack->m_noTransaction = false;
    attack->m_shapeType = soCollision::Shape_Capsule;
    ground->initializeEntity();
    offset.m_x = 5.0f;
    offset.m_y = 20.0f;
    offset.m_z = 0.0f;
    ground->setPos(&offset);

    ground = grMadein::create(20, "Gake", "Collision",Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    ground->initializeEntity();
    createCollision(m_fileData, 3, ground);
    ground->setEnableCollisionStatus(false);

    ground = grMadein::create(21, "Laser", "A1Sign",Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    ground->initializeEntity();

    ground = grMadein::create(22, "Laser", "A2Sign",Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    ground->initializeEntity();

    ground = grMadein::create(23, "Laser", "BSign",Heaps::StageInstance);
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ground->setStageData(m_stageData);
    ground->initializeEntity();

    if (m_substage == 2) {
        Vec3f boomerangOffset;
        ground = grMadein::create(24, "Boomerang", "Boomerang",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground2);
        ground->setStageData(m_stageData);
        boomerangOffset.m_x = 0.0;
        boomerangOffset.m_y = 0.0;
        boomerangOffset.m_z = 0.0;
        ground->setAttack(1.0f, &boomerangOffset);
        ground->setAttackPreset(grMadein::Attack_Overwrite);
        attack = ground->getOverwriteAttackData();
        attack->m_reactionEffect = 80;
        attack->m_reactionFix = 0;
        attack->m_reactionAdd = 70;
        attack->m_power = 20;
        attack->m_vector = 361;
        attack->m_nodeIndex = 2;
        attack->m_size = 5.0f;
        attack->m_offsetPos.m_x = boomerangOffset.m_x;
        attack->m_offsetPos.m_y = boomerangOffset.m_y;
        attack->m_offsetPos.m_z = boomerangOffset.m_z;
        attack->m_attribute = soCollisionAttackData::Attribute_Cutup;
        attack->m_targetSituation = soCollision::SITUATION_MASK_ALL;
        attack->m_targetCategory = soCollision::CATEGORY_MASK_ALL;
        attack->m_targetLr = false;
        attack->m_setOffKind = soCollisionAttackData::SetOff_Off;
        attack->m_noScale = false;
        attack->m_soundLevel = soCollisionAttackData::Sound_Level_L;
        attack->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Cutup;
        attack->m_isDirect = false;
        attack->m_targetPart = soCollision::PART_MASK_ALL;
        attack->m_isShieldable = true;
        attack->m_serialHitFrame = 0;
        attack->m_isReflectable = false;
        attack->m_isAbsorbable = false;
        attack->m_isInvalidInvincible = false;
        attack->m_isInvalidXlu = false;
        attack->m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
        attack->m_isCatch = false;
        attack->m_noTeam = false;
        attack->m_noHitStop = false;
        attack->m_noEffect = false;
        attack->m_noTransaction = false;
        attack->m_shapeType = soCollision::Shape_Capsule;
        ground->initializeEntity();

        ground = grMadein::create(25, "RCall", "Rcall",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();

        ground = grMadein::create(26, "SonicWave", "SW",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();

        ground = grMadein::create(27, "SonicWaveCutter", "SWCut",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();

        ground = grMadein::create(28, "SonicWaveCutterPath", "SWCutPath",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->initializeEntity();

        ground = grMadein::create(20, "", "SWDmg",Heaps::StageInstance);
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setAttack(3.0,&boomerangOffset);
        boomerangOffset.m_x += 15.0f;
        ground->setAttackPreset(grMadein::Attack_Overwrite);
        attack = ground->getOverwriteAttackData();
        ground->setAttackGimmickDetails(attack, 10.0f, 1.0f, 1.0f, 1.0f,
            15, &boomerangOffset, 361, 80, 0, 70, 0,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Cutup, soCollisionAttackData::Sound_Level_Large,
            soCollisionAttackData::Sound_Attribute_Cutup,
            false, false, false, true, false, false, 0, 0,
            false, false, false, soCollisionAttackData::Lr_Check_Lr,
            false, false, false, false, false, soCollisionAttackData::Region_None, true);
        ground->initializeEntity();
    }

    createCollision(m_fileData, 2, NULL);
    initCameraParam();
    void* posData = m_fileData->getData(Data_Type_Model, 0x64, 0xfffe);
    if (posData != NULL) {
        nw4r::g3d::ResFile posFile(posData);
        createStagePositions(&posFile);
    } else {
        // if no stgPos model in pac, use defaults
        createStagePositions();
    }
    createWind2ndOnly();
    nw4r::g3d::ResFileData* scnData;
    if (m_substage == 1) {
        scnData = static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 1, 0xfffe));
        registScnAnim(scnData, 0);
    } else {
        scnData = static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xfffe));
        registScnAnim(scnData, 0);
    }
    stTenganParams* stagedata = (stTenganParams*)m_stageData;
    if (stagedata) {
        if (1.0f - randf() * 2.0f >= stagedata->guest_rate_guest) {
            float guestRate = stagedata->guest_rate_emlit + stagedata->guest_rate_uxi + stagedata->guest_rate_agnom;
            float guestChoice = nw4r::math::FAbs(guestRate - 2.0f * guestRate * randf());
            if (guestChoice < stagedata->guest_rate_emlit) {
                unk210 = 16;
                event15.set(stagedata->guest_frame_emlit_out_min, stagedata->guest_frame_emlit_out_max);
            } else {
                if (guestChoice < stagedata->guest_rate_emlit + stagedata->guest_rate_uxi) {
                    unk210 = 17;
                } else {
                    unk210 = 15;
                }
                event15.set(stagedata->guest_frame_uxiagnom_out_min, stagedata->guest_frame_uxiagnom_out_max);
            }
            event14.set(stagedata->legend_frame_disappear_min, stagedata->legend_frame_disappear_max);
            event14.start();
            if (nw4r::math::FAbs(1.0f - randf() * 2.0f) > 0.5f) {
                unk214 = 1;
            } else {
                unk214 = 0;
            }
        }
        event1.set(stagedata->unk38, stagedata->unk3C);
        event2.set(stagedata->unk38, stagedata->unk3C);
        eventLegendDisappear.set(stagedata->unk40, stagedata->unk44);
        eventDropStage.set(stagedata->event_frame_tobreak_min, stagedata->event_frame_tobreak_max);
        eventRebuildStage.set(stagedata->yuka_break_frame_rebuild_min, stagedata->yuka_break_frame_rebuild_max);
        eventQuake.set(stagedata->event_frame_quake, stagedata->event_frame_quake);
        eventLaser.set(100.0,100.0);
        eventCameraRoll.set(100.0,500.0);
        switch(m_substage) {
            case 0:
                eventSlow.set(stagedata->event_d_frame_slow_min+60.0f,stagedata->event_d_frame_slow_max+60.0f);
                eventAura.set(stagedata->event_d_frame_aura_min,stagedata->event_d_frame_aura_max);
                break;
            case 1:
                eventUpDownReverse.set(stagedata->event_p_frame_reversey_min+60.0f,stagedata->event_p_frame_reversey_max+60.0f);
                eventLeftRightReverse.set(stagedata->event_p_frame_reversex_min+60.0f,stagedata->event_p_frame_reversex_max+60.0f);
                eventGravityHalf.set(stagedata->event_p_frame_gravityhalf_min+60.0f,stagedata->event_p_frame_gravityhalf_max+60.0f);
                break;
            case 2:
                eventBoomerang.set(0.0,0.0);
                eventRandomCall.set(300.0,600.0);
                eventSonicWaveCall.set(300.0,600.0);
                break;
        }
        event1.start();
    }
    loadStageAttrParam(m_fileData, 0x1E);
    initPosPokeTrainer(2, 0);
    createObjPokeTrainer(m_fileData, 101, "PokeTrainer00", this->m_pokeTrainerPos, 0x0);
    createObjPokeTrainer(m_fileData, 102, "PokeTrainer01", this->m_pokeTrainerPos+2, 0x0);
}

void stTengan::createObjSkyLaser(int index) {
    grMadein *laser;
    switch(index) {
        case 11:
            laser = grMadein::create(11, "StgTenganLaserA1", "grTengan_LaserA1",Heaps::StageInstance);
            break;
        case 12:
            laser = grMadein::create(12, "StgTenganLaserA2", "grTengan_LaserA2",Heaps::StageInstance);
            break;
        case 13:
            laser = grMadein::create(13, "StgTenganLaserB", "grTengan_LaserB",Heaps::StageInstance);
            break;
        case 14:
            laser = grMadein::create(14, "StgTenganLaserCharge", "grTengan_LaserCharge",Heaps::StageInstance);
            break;
        default:
            laser = NULL;
    }
    if (laser) {
        addGround(laser);
        laser->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        laser->setStageData(m_stageData);
        laser->initializeEntity();
        laser->m_sceneModels[0]->SetPriorityDrawOpa(255);
        laser->m_sceneModels[0]->SetPriorityDrawXlu(255);
    }
}

void stTengan::createObjEnkei(int index) {
    grTengan *enkei;
    switch(index) {
        case 0:
            enkei = grTengan::create(4, "", "grTenganSky");
            break;
        case 1:
            enkei = grTengan::create(5, "", "grTenganStar");
            break;
        default:
            enkei = NULL;
    }
    if (enkei) {
        addGround(enkei);
        enkei->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        enkei->setStageData(m_stageData);
    }
}

void stTengan::createObjBg(int index) {
    grTenganBg *bg;
    switch(index) {
        case 2:
            bg = grTenganBg::create(0, "", "grTenganMainBg");
            break;
        default:
            bg = NULL;
    }
    if (bg) {
        addGround(bg);
        bg->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        bg->setStageData(m_stageData);
        bg->setPosDialgaWork(&posDialga);
        bg->setPosAshibaWork(posAshibaWork);
    }
}

void grTenganBg::setPosDialgaWork(Vec3f* pos) {
    posDialgaWork = pos;
}

void grTenganBg::setPosAshibaWork(Vec3f* pos) {
    posAshibaWork = pos;
}

void stTengan::createObjDialga(int index) {
    grMadein *legend;
    switch(index) {
        case 3:
            legend = grMadein::create(3, "dialga", "dialga",Heaps::StageInstance);
            break;
        case 18:
            legend = grMadein::create(15, "palkia", "palkia",Heaps::StageInstance);
            break;
        case 19:
            legend = grMadein::create(16, "crecelia", "crecelia",Heaps::StageInstance);
            break;
        case 15:
            legend = grMadein::create(17, "agnome", "agnome",Heaps::StageInstance);
            break;
        case 16:
            legend = grMadein::create(18, "emrit", "emrit",Heaps::StageInstance);
            break;
        case 17:
            legend = grMadein::create(19, "yuxie", "yuxie",Heaps::StageInstance);
            break;
        default:
            legend = NULL;
    }
    if (legend) {
        Vec3f rot;
        Vec3f pos;
        addGround(legend);
        legend->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        legend->setStageData(m_stageData);
        if ((u32)index == 3) {
            rot.m_x = 0.0f;
            rot.m_y = 0.0f;
            rot.m_z = 0.0f;
            // HYPOTHESIS: a place set up for this legend that nothing reads.
            pos.m_x = 0.0f;
            pos.m_y = 40.0f;
            pos.m_z = 0.0f;
        }
        if ((u32)index == 18) {
            rot.m_x = 0.0f;
            rot.m_y = 0.0f;
            rot.m_z = 0.0f;
        }
        if ((u32)index == 19) {
            rot.m_x = 0.0f;
            rot.m_y = 30.0f;
            rot.m_z = 0.0f;
        }
        // HYPOTHESIS: for 15 to 17 the rotation is not set yet here, as in the original; it is set again below.
        legend->setRot(&rot);
        legend->initializeEntity();
        if ((u8)(index + 241) <= 2) {
            Vec3f scale;
            float yawSpan = 90.0f * randf();
            rot.m_y = 45.0f - yawSpan;
            rot.m_x = 0.0f;
            rot.m_z = 0.0f;
            float posY = -30.0f + (10.0f - 20.0f * randf());
            float posX = 60.0f - 120.0f * randf();
            pos.m_x = posX;
            pos.m_y = 0.0f;
            pos.m_z = posY;
            legend->setMotion(0);
            legend->setPos(&pos);
            legend->setRot(&rot);
            scale.m_x = 3.0f;
            scale.m_y = 3.0f;
            scale.m_z = 3.0f;
            legend->setScale(&scale);
        }
    }
}

void stTengan::createObjAshiba(int index) {
    grTenganAshiba *ashiba;
    Vec3f* posLimitWork = NULL;
    switch(index) {
        case 4:
            ashiba = grTenganAshiba::create(1, "StgTenganAshibaA", "grTenganAshibaA");
            posLimitWork = &posAshibaWork[0];
            break;
        case 5:
            ashiba = grTenganAshiba::create(2, "StgTenganAshibaB", "grTenganAshibaB");
            posLimitWork = &posAshibaWork[2];
            break;
        default:
            ashiba = NULL;
    }
    if (ashiba) {
        addGround(ashiba);
        ashiba->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ashiba->setStageData(m_stageData);
        ashiba->setPosLimitWork(posLimitWork);
    }
}

void grTenganAshiba::setPosLimitWork(Vec3f* pos) {
    m_posLimitWork = pos;
}

void stTengan::createObjFloor(int index) {
    grTenganFloor *floor;
    u8* stateWork;
    u8 type;
    switch(index) {
        case 6:
            floor = grTenganFloor::create(6, "StgTenganBrkYukaL", "grTenganFloorL");
            stateWork = &m_stateFloor[0];
            type = 0;
            break;
        case 7:
            floor = grTenganFloor::create(8, "StgTenganBrkYukaC", "grTenganFloorC");
            stateWork = &m_stateFloor[1];
            type = 1;
            break;
        case 8:
            floor = grTenganFloor::create(7, "StgTenganBrkYukaR", "grTenganFloorR");
            stateWork = &m_stateFloor[2];
            type = 2;
            break;
        case 9:
            floor = grTenganFloor::create(9, "StgTenganBrkYukaCL", "grTenganFloorCL");
            stateWork = &m_stateFloor[0];
            type = 3;
            break;
        case 10:
            floor = grTenganFloor::create(10, "StgTenganBrkYukaCR", "grTenganFloorCR");
            stateWork = &m_stateFloor[0];
            type = 4;
            break;
        default:
            floor = NULL;
            stateWork = NULL;
    }
    if (floor) {
        addGround(floor);
        floor->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        floor->setStageData(m_stageData);
        floor->setFrameWork(&m_rebuildTimer);
        floor->setStateWork(stateWork);
        floor->setType(type);
    }
}

void grTenganFloor::setFrameWork(float* frameWork)
{
    this->m_frameWork = frameWork;
}

void grTenganFloor::setStateWork(u8* stateWork)
{
    this->m_stateWork = stateWork;
}

void grTenganFloor::setType(u8 type)
{
    this->m_type = type;
}

void stTengan::update(float deltaFrame) {
    updateEvent(deltaFrame);
}
bool stTengan::eventLaserUpdate(float deltaFrame) {
    stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
    if (params == NULL) {
        return true;
    }
    switch (eventLaser.getPhase()) {
    case 0: {
        u32 choice;
        int retry = 0;
        do {
            choice = randi(5);
            if (unkeb0 != choice) {
                break;
            }
            retry++;
        } while (retry < 4);
        unkeb0 = choice;
        if (choice >= 5) {
            choice = 4;
        }

        // HYPOTHESIS: the five node indices on ground 2 are laser origins.
        getGround(2)->getNodePosition(&m_posLaser, 0, choice + 8);
        static_cast<grMadein*>(getGround(14))->setPos(&m_posLaser);
        static_cast<grMadein*>(getGround(14))->setMotion(0);
        int chargeFrames;
        if (choice >= 3) {
            unke50 = choice - 3;
            unke4c = 13;
            chargeFrames = static_cast<int>(params->unk94 / 15.0f);
        } else {
            unke4c = 12;
            unke50 = 2;
            chargeFrames = static_cast<int>(params->unk90 / 15.0f);
        }
        if (unke50 != 2) {
            if (unke50 != 0) {
                unkea4 = -1.0f;
            } else {
                unkea4 = 1.0f;
            }
        } else {
            switch (unke50) {
            case 0:
                unkea4 = 0.5f;
                break;
            case 1:
                unkea4 = 0.0f;
                break;
            case 2:
                unkea4 = -0.5f;
                break;
            }
        }
        if (unke50 != 2) {
            playSeBasic(static_cast<SndID>(0x1C47), unkea4);
        } else {
            playSeBasic(static_cast<SndID>(0x1C45), unkea4);
        }
        static_cast<grMadein*>(getGround(14))->startEntityLoop(chargeFrames);

        switch (choice) {
        case 0:
        case 1:
        case 2: {
            if (unke4c == 11) {
                static_cast<grMadein*>(getGround(28))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(28))->startEntity();
            } else {
                static_cast<grMadein*>(getGround(29))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(29))->startEntity();
            }
            // HYPOTHESIS: these rectangle corners are the bounds passed to AI danger avoidance.
            Vec2f min(m_posLaser.m_x, m_posLaser.m_y);
            Vec2f max(m_posLaser.m_x, m_posLaser.m_y);
            min += Vec2f(-30.0f, 0.0f);
            max += Vec2f(30.0f, -180.0f);
            g_aiMgr->setDangerZone(&min, &max, -1, false, false);
            break;
        }
        case 3:
        case 4: {
            Vec3f rotation;
            rotation.m_x = 0.0f;
            rotation.m_y = 0.0f;
            rotation.m_z = 0.0f;
            switch (unke50) {
            case 0:
                rotation.m_z = 0.0f;
                break;
            case 1:
                rotation.m_z = 180.0f;
                break;
            case 2:
                rotation.m_z = 90.0f;
                break;
            }
            static_cast<grMadein*>(getGround(30))->setRot(&rotation);
            static_cast<grMadein*>(getGround(30))->setPos(&m_posLaser);
            static_cast<grMadein*>(getGround(30))->startEntity();
            Vec2f min(0.0f, m_posLaser.m_y);
            Vec2f max(0.0f, m_posLaser.m_y);
            min += Vec2f(-300.0f, -25.0f);
            max += Vec2f(300.0f, 15.0f);
            g_aiMgr->setDangerZone(&min, &max, -1, false, false);
            break;
        }
        }
        eventLaser.setPhase(1);
        zoomOutCamera(400.0f, 440.0f);
        break;
    }
    case 1:
        if (static_cast<grMadein*>(getGround(14))->isEndEntity() == true) {
            static_cast<grMadein*>(getGround(14))->endEntity();
            static_cast<grMadein*>(getGround(unke4c))->setMotion(0);
            if (unke50 != 2) {
                m_laserSoundHandle = playSeBasic(static_cast<SndID>(0x1C48), unkea4);
            } else {
                m_laserSoundHandle = playSeBasic(static_cast<SndID>(0x1C46), unkea4);
            }
            Vec3f rotation;
            rotation.m_x = 0.0f;
            rotation.m_y = 0.0f;
            rotation.m_z = 0.0f;
            switch (unke50) {
            case 0:
                rotation.m_z = 0.0f;
                break;
            case 1:
                rotation.m_z = 180.0f;
                break;
            case 2:
                rotation.m_z = 90.0f;
                break;
            }
            static_cast<grMadein*>(getGround(unke4c))->setRot(&rotation);
            static_cast<grMadein*>(getGround(unke4c))->setPos(&m_posLaser);
            static_cast<grMadein*>(getGround(unke4c))->startEntity();
            eventLaser.setPhase(2);
        }
        break;
    case 2:
        if (unke50 != 2) {
            if (unke50 != 0) {
                unkea4 += 0.1f;
                if (unkea4 >= 1.0f) {
                    unkea4 = 1.0f;
                }
            } else {
                unkea4 -= 0.1f;
                if (unkea4 <= -1.0f) {
                    unkea4 = -1.0f;
                }
            }
            setSePan(m_laserSoundHandle, unkea4);
        }
        if (static_cast<grMadein*>(getGround(unke4c))->isEndEntity() == true) {
            static_cast<grMadein*>(getGround(unke4c))->endEntity();
            static_cast<grMadein*>(getGround(unke4c))->setMotion(1);
            Vec3f rotation;
            rotation.m_x = 0.0f;
            rotation.m_y = 0.0f;
            rotation.m_z = 0.0f;
            switch (unke50) {
            case 0:
                rotation.m_z = 0.0f;
                break;
            case 1:
                rotation.m_z = 180.0f;
                break;
            case 2:
                rotation.m_z = 90.0f;
                break;
            }
            static_cast<grMadein*>(getGround(unke4c))->setRot(&rotation);
            static_cast<grMadein*>(getGround(unke4c))->startEntity();
            eventLaser.setPhase(3);
        }
        if (static_cast<grMadein*>(getGround(unke4c))->isFrameEndOffset(16.0f) == true) {
            switch (unke4c) {
            case 11:
                static_cast<grMadein*>(getGround(23))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(20))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(20))->startEntity();
                break;
            case 12:
                static_cast<grMadein*>(getGround(24))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(21))->setPos(&m_posLaser);
                static_cast<grMadein*>(getGround(21))->startEntity();
                break;
            case 13: {
                Vec3f impact = m_posLaser;
                impact.m_x = -200.0f;
                static_cast<grMadein*>(getGround(25))->setPos(&impact);
                static_cast<grMadein*>(getGround(22))->setPos(&impact);
                static_cast<grMadein*>(getGround(22))->startEntity();
                break;
            }
            }
        }
        break;
    case 3:
        if (static_cast<grMadein*>(getGround(unke4c))->isFrameEndOffset(34.0f) == true) {
            static_cast<grMadein*>(getGround(20))->endEntity();
            static_cast<grMadein*>(getGround(21))->endEntity();
            static_cast<grMadein*>(getGround(22))->endEntity();
            switch (unke4c) {
            case 11:
                static_cast<grMadein*>(getGround(23))->startEntity();
                break;
            case 12:
                static_cast<grMadein*>(getGround(24))->startEntity();
                break;
            case 13:
                switch (unke50) {
                case 0:
                    static_cast<grMadein*>(getGround(25))->getYakumono()->setLr(-1.0f);
                    break;
                case 1:
                    static_cast<grMadein*>(getGround(25))->getYakumono()->setLr(1.0f);
                    break;
                }
                static_cast<grMadein*>(getGround(25))->startEntity();
                break;
            }
            eventLaser.setPhase(4);
        }
        break;
    case 4:
        if (static_cast<grMadein*>(getGround(unke4c))->isEndEntity() == true) {
            static_cast<grMadein*>(getGround(unke4c))->endEntity();
            zoomInCamera();
            return true;
        }
        if (static_cast<grMadein*>(getGround(unke4c))->isFrameEndOffset(32.0f) == true) {
            static_cast<grMadein*>(getGround(23))->endEntity();
            static_cast<grMadein*>(getGround(24))->endEntity();
            static_cast<grMadein*>(getGround(25))->endEntity();
            static_cast<grMadein*>(getGround(28))->endEntity();
            static_cast<grMadein*>(getGround(29))->endEntity();
            static_cast<grMadein*>(getGround(30))->endEntity();
            g_aiMgr->clearDangerZone(0);
        }
        break;
    }
    return false;
}
bool stTengan::eventDropStageUpdate(float deltaFrame) {
    switch (eventDropStage.getPhase()) {
        case 0: {
            m_dropSoundHandle = playSeBasic(snd_se_stage_Tengan_06, 0.0f);
            u32 sound = randi(2);
            if (sound >= 1) {
                sound = 1;
            }
            playSeBasic(static_cast<SndID>(snd_se_stage_Tengan_01 + sound), 0.0f);
            eventDropStage.setPhase(1);
            break;
        }
        case 1:
            if (eventDropStage.isReadyEnd() == true) {
                float choice = randf();
                u32 floor;
                if (choice < 1.0f / 3.0f) {
                    floor = 0;
                } else if (choice < 2.0f / 3.0f) {
                    floor = 1;
                } else {
                    floor = 2;
                }
                // Do not drop an already broken floor or restart its rebuild event.
                if (m_stateFloor[floor] != 1 && eventRebuildStage.start() == true) {
                    m_stateFloor[floor] = 1;
                    m_rebuildTimer = eventRebuildStage.m_framesLeft;
                    if (floor == 1) {
                        static_cast<grMadein*>(getGround(27))->startEntity();
                        getGround(27)->setEnableCollisionStatus(true);
                    }
                    return true;
                }
            }
            break;
    }
    return false;
}


// HYPOTHESIS: grounds 33-36 are the Sonic Wave visual elements; their exact
// resource roles are not named by the native call sites.
bool stTengan::eventRebuildStageUpdate(float deltaFrame) {
    float fVar1 = eventRebuildStage.m_framesLeft;
    m_rebuildTimer = fVar1;
    if (fVar1 < 0.0f) {
        m_rebuildTimer = 0.0f;
    }
    switch (eventRebuildStage.getPhase()) {
        case 0:
            if (m_stateFloor[1] == 1) {
                if (static_cast<grTenganFloor*>(getGround(7))->m_state == 3) {
                    static_cast<grMadein*>(getGround(27))->endEntity();
                    static_cast<grMadein*>(getGround(27))->setEnableCollisionStatus(false);
                    eventRebuildStage.setPhase(1);
                }
            } else {
                eventRebuildStage.setPhase(1);
            }
            break;
        case 1:
            if (m_rebuildTimer == 0.0f and eventRebuildStage.isReadyEnd() == true) {
                return 1;
            }
            break;
    }
    return 0;
}
bool stTengan::eventCameraRollUpdate(float deltaFrame) {
    stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
    if (params == NULL) {
        return true;
    }
    switch (eventCameraRoll.getPhase()) {
        case 0: {
            m_rollTargetDegrees = params->event_angle_rot_screen_min +
                                  (params->event_angle_rot_screen_max - params->event_angle_rot_screen_min) * randf();
            m_rollDegrees = 0.0f;
            m_rollSpeed = 0.1f;
            eventCameraRoll.setPhase(1);
            if (randi(10) > 5) {
                m_rollDirection = 1.0f;
            } else {
                m_rollDirection = -1.0f;
            }
            playSeBasic(snd_se_stage_Tengan_09, 0.0f);
            break;
        }
        case 1: {
            gfCameraManager* cameras = gfCameraManager::getManager();
            if (cameras != NULL) {
                m_rollSpeed *= 1.1f;
                if (m_rollSpeed >= 8.0f) {
                    m_rollSpeed = 8.0f;
                }
                m_rollDegrees += m_rollSpeed * deltaFrame;
                if (m_rollDegrees >= m_rollTargetDegrees) {
                    m_rollDegrees = m_rollTargetDegrees;
                }
                cameras->m_cameras[0].m_rot.m_z =
                    (m_rollDegrees * m_rollDirection + m_reverseDegrees * m_reverseDirection) * 0.017453292f;
                cameras->m_cameras[0].unkFA.m_mask |= 0x40;
                if (m_rollDegrees == m_rollTargetDegrees) {
                    eventCameraRoll.setPhase(2);
                    m_rollSpeed = 0.1f;
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    playSeBasic(snd_se_stage_Tengan_roll_finish, 0.0f);
                }
            }
            break;
        }
        case 2:
            cmRemoveQuake(1);
            eventCameraRoll.setPhase(3);
            break;
        case 3: {
            gfCameraManager* cameras = gfCameraManager::getManager();
            if (cameras != NULL) {
                m_rollSpeed *= 1.1f;
                if (m_rollSpeed >= params->event_angle_rot_return) {
                    m_rollSpeed = params->event_angle_rot_return;
                }
                m_rollDegrees -= m_rollSpeed * deltaFrame;
                if (m_rollDegrees < 0.0f) {
                    m_rollDegrees = 0.0f;
                }
                cameras->m_cameras[0].m_rot.m_z =
                    (m_rollDegrees * m_rollDirection + m_reverseDegrees * m_reverseDirection) * 0.017453292f;
                cameras->m_cameras[0].unkFA.m_mask |= 0x40;
                if (m_rollDegrees == 0.0f) {
                    return true;
                }
            }
            break;
        }
    }
    return false;
}
bool stTengan::eventSlowUpdate(float deltaFrame) {
    switch (eventSlow.getPhase()) {
    case 0: {
        stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
        if (params == NULL) {
            return true;
        }

        // The copy-EFB amount rises and falls over the duration of the slow event.
        unk200 = 0.0f;
        gfCopyEFBMgr* copyEFB = gfCopyEFBMgr::getInstance();
        copyEFB->m_104 = 1;
        gfCopyEFBMgr::getInstance()->m_108 = static_cast<u32>(unk200);

        float weightScale = 100.0f;
        int event = 0;
        int choice = randi(static_cast<int>(params->event_d_rate_slow_1_2 * weightScale +
                                            params->event_d_rate_slow_1_3 * weightScale +
                                            params->event_d_rate_slow_1_4 * weightScale) + 1);
        int cumulative = 0;
        bool selected = false;
        do {
            switch (event) {
            case 0:
                cumulative += static_cast<int>(params->event_d_rate_slow_1_2 * weightScale);
                break;
            case 1:
                cumulative += static_cast<int>(params->event_d_rate_slow_1_3 * weightScale);
                break;
            case 2:
                cumulative += static_cast<int>(params->event_d_rate_slow_1_4 * weightScale);
                break;
            case 3:
                cumulative = choice;
                break;
            }
            if (cumulative >= choice) {
                selected = true;
            }
            if (cumulative < choice) {
                ++event;
            }
        } while (selected != true);

        switch (event) {
        case 0:
            m_slow = gfSlowManager::requestSlow(2).m_id;
            break;
        case 1:
            m_slow = gfSlowManager::requestSlow(2).m_id;
            break;
        case 2:
            m_slow = gfSlowManager::requestSlow(4).m_id;
            break;
        }

        eventSlow.setPhase(1);
        playSeBasic(snd_se_stage_Tengan_07, 0.0f);
        GXColor color = {255, 255, 255, 128};
        g_efScreen->requestFlash(20.0f, 0, 128, 2, &color);
        break;
    }
    case 1:
        if (eventSlow.isReadyEnd() == true) {
            if (unk200 == 200.0f) {
                playSeBasic(snd_se_stage_Tengan_08, 0.0f);
                GXColor color = {255, 255, 255, 128};
                g_efScreen->requestFlash(20.0f, 0, 128, 2, &color);
            }
            unk200 -= 10.0f;
            if (unk200 < 0.0f) {
                unk200 = 0.0f;
            }
            if (unk200 == 0.0f) {
                if (m_slow != 0xff) {
                    const u8& ref = m_slow;
                    u8 copy = ref;
                    gfSlowManager::removeRequest(copy);
                }
                gfCopyEFBMgr* copyEFB = gfCopyEFBMgr::getInstance();
                copyEFB->m_104 = 0;
                gfCopyEFBMgr::getInstance()->m_108 = static_cast<u32>(unk200);
                return true;
            }
        } else {
            unk200 += 10.0f;
            if (unk200 >= 200.0f) {
                unk200 = 200.0f;
            }
        }
        gfCopyEFBMgr::getInstance()->m_108 = static_cast<u32>(unk200);
        break;
    }
    return false;
}
bool stTengan::eventPokemonUpdate(float deltaFrame) {
    u32 groundIndex = 0;
    switch (m_substage) {
    case 0:
        groundIndex = 3;
        break;
    case 1:
        groundIndex = 18;
        break;
    case 2:
        groundIndex = 19;
        break;
    }

    switch (event1.getPhase()) {
    case 0:
        if (event1.isReadyEnd() == true) {
            Vec3f position;
            position = posDialga;
            g_ecMgr->setDrawPrio(1);
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_syutugen);
            g_ecMgr->setDrawPrio(-1);
            g_ecMgr->setPos(effect, &posDialga);
            playSeBasic(snd_se_stage_Tengan_Entry_01, 0.0f);
            event1.setPhase(1);
            event1.m_manualFramesLeft = 0.0f;
        }
        break;
    case 1:
        event1.m_manualFramesLeft += deltaFrame;
        if (event1.m_manualFramesLeft >= 70.0f) {
            playSeBasic(snd_se_stage_Tengan_Entry_02, 0.0f);
            event1.setPhase(2);
        }
        break;
    case 2:
        event1.m_manualFramesLeft += deltaFrame;
        if (event1.m_manualFramesLeft >= 140.0f) {
            u32 effect;
            static_cast<grMadein*>(getGround(groundIndex))->setMotion(3);
            static_cast<grMadein*>(getGround(groundIndex))->startEntity();
            static_cast<grMadein*>(getGround(groundIndex))->setPos(&posDialga);
            if (m_substage == 1) {
                g_ecMgr->setDrawPrio(1);
                effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_eyeglow);
                Ground* ground1 = getGround(groundIndex);
                g_ecMgr->setParent(effect, ground1->m_sceneModels[0],
                                   "StgTenganPalkia_LFlashEyeN", false);
                effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_eyeglow);
                Ground* ground2 = getGround(groundIndex);
                g_ecMgr->setParent(effect, ground2->m_sceneModels[0],
                                   "StgTenganPalkia_RFlashEyeN", false);
                g_ecMgr->setDrawPrio(-1);
            }
            if (m_substage == 0) {
                g_ecMgr->setDrawPrio(1);
                effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_eyeglow);
                Ground* ground3 = getGround(groundIndex);
                g_ecMgr->setParent(effect, ground3->m_sceneModels[0],
                                   "StgTenganDialga_LFlashEyeN", false);
                effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_eyeglow);
                Ground* ground4 = getGround(groundIndex);
                g_ecMgr->setParent(effect, ground4->m_sceneModels[0],
                                   "StgTenganDialga_RFlashEyeN", false);
                g_ecMgr->setDrawPrio(-1);
            }
            event1.setPhase(3);
            unkeac = 0;
        }
        break;
    case 3:
        if (groundIndex != 19) {
            switch (unkeac) {
            case 0:
                if (static_cast<grMadein*>(getGround(groundIndex))->isFrameEndOffset(180.0f) == true) {
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    unkeac++;
                    playSeBasic(snd_se_stage_Tengan_step_01, 0.0f);
                }
                break;
            case 1:
                if (static_cast<grMadein*>(getGround(groundIndex))->isFrameEndOffset(120.0f) == true) {
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    unkeac++;
                    playSeBasic(snd_se_stage_Tengan_step_02, 0.0f);
                }
                break;
            case 2:
                if (static_cast<grMadein*>(getGround(groundIndex))->isFrameEndOffset(60.0f) == true) {
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    unkeac++;
                    playSeBasic(snd_se_stage_Tengan_step_01, 0.0f);
                }
                break;
            }
        }
        if (static_cast<grMadein*>(getGround(groundIndex))->isEndEntity() == true) {
            static_cast<grMadein*>(getGround(groundIndex))->setMotion(0);
            static_cast<grMadein*>(getGround(groundIndex))->startEntityAutoLoop();
            event1.setPhase(10);
            eventLegendDisappear.end();
            eventLegendDisappear.start();
            event2.end();
            event2.start();
        }
        break;
    case 10:
        if (eventLegendDisappear.isReadyEnd() == true &&
            static_cast<grMadein*>(getGround(groundIndex))->isEndEntity() == true &&
            !eventAura.isEvent() && !eventRandomCall.isEvent() && !eventSonicWaveCall.isEvent()) {
            static_cast<grMadein*>(getGround(groundIndex))->setMotion(4);
            static_cast<grMadein*>(getGround(groundIndex))->startEntity();
            event1.setPhase(11);
            event2.end();
            m_legendEventActive = 0;
        }
        break;
    case 11:
        if (static_cast<grMadein*>(getGround(groundIndex))->isEndEntity() == true) {
            playSeBasic(snd_se_stage_Tengan_Leave_01, 0.0f);
            g_ecMgr->setDrawPrio(1);
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_syoushitu);
            g_ecMgr->setDrawPrio(-1);
            g_ecMgr->setPos(effect, &posDialga);
            event1.setPhase(12);
            event1.m_manualFramesLeft = 0.0f;
        }
        break;
    case 12:
        event1.m_manualFramesLeft += deltaFrame;
        if (event1.m_manualFramesLeft >= 90.0f) {
            playSeBasic(snd_se_stage_Tengan_Leave_02, 0.0f);
            static_cast<grMadein*>(getGround(groundIndex))->endEntity();
            event1.setPhase(13);
        }
        break;
    case 13:
        event2.end();
        eventLegendDisappear.end();
        event1.end();
        event1.start();
        break;
    }
    return false;
}
bool stTengan::eventUpDownReversUpdate(float deltaFrame) {
    if (m_stageData == NULL) {
        return true;
    }
    switch (eventUpDownReverse.getPhase()) {
        case 0:
            m_reverseTargetDegrees = 180.0f;
            m_reverseDegrees = 0.0f;
            m_reverseSpeed = 0.1f;
            eventUpDownReverse.setPhase(1);
            if (randi(10) > 5) {
                m_reverseDirection = 1.0f;
            } else {
                m_reverseDirection = -1.0f;
            }
            playSeBasic(snd_se_stage_Tengan_10, 0.0f);
            break;
        case 1: {
            gfCameraManager* cameras = gfCameraManager::getManager();
            if (cameras != NULL) {
                m_reverseSpeed *= 1.1f;
                if (m_reverseSpeed >= 8.0f) {
                    m_reverseSpeed = 8.0f;
                }
                m_reverseDegrees += m_reverseSpeed * deltaFrame;
                if (m_reverseDegrees >= m_reverseTargetDegrees) {
                    m_reverseDegrees = m_reverseTargetDegrees;
                }
                cameras->m_cameras[0].m_rot.m_z =
                    (m_rollDegrees * m_rollDirection + m_reverseDegrees * m_reverseDirection) * 0.017453292f;
                cameras->m_cameras[0].unkFA.m_mask |= 0x40;
                if (m_reverseDegrees == m_reverseTargetDegrees) {
                    eventUpDownReverse.setPhase(2);
                    m_reverseSpeed = 0.1f;
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    playSeBasic(snd_se_stage_Tengan_roll_finish, 0.0f);
                }
            }
            break;
        }
        case 2:
            cmRemoveQuake(1);
            eventUpDownReverse.setPhase(3);
            break;
        case 3:
            if (eventUpDownReverse.isReadyEnd() == true) {
                playSeBasic(snd_se_stage_Tengan_10, 0.0f);
                eventUpDownReverse.setPhase(4);
            }
            break;
        case 4: {
            gfCameraManager* cameras = gfCameraManager::getManager();
            if (cameras != NULL) {
                m_reverseSpeed *= 1.1f;
                if (m_reverseSpeed >= 8.0f) {
                    m_reverseSpeed = 8.0f;
                }
                m_reverseDegrees -= m_reverseSpeed * deltaFrame;
                if (m_reverseDegrees < 0.0f) {
                    m_reverseDegrees = 0.0f;
                }
                cameras->m_cameras[0].m_rot.m_z =
                    (m_rollDegrees * m_rollDirection + m_reverseDegrees * m_reverseDirection) * 0.017453292f;
                cameras->m_cameras[0].unkFA.m_mask |= 0x40;
                if (m_reverseDegrees == 0.0f) {
                    Vec3f offset;
                    offset.m_x = 0.0f;
                    offset.m_y = 0.0f;
                    offset.m_z = 0.0f;
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    eventUpDownReverse.setPhase(5);
                    playSeBasic(snd_se_stage_Tengan_roll_finish, 0.0f);
                }
            }
            break;
        }
        case 5:
            cmRemoveQuake(1);
            eventUpDownReverse.end();
            return true;
    }
    return false;
}
bool stTengan::eventAuraUpdate(float deltaFrame) {
    switch (eventAura.getPhase()) {
        case 0:
            if (static_cast<grMadein*>(getGround(3))->isEndEntity()) {
                static_cast<grMadein*>(getGround(3))->setMotion(5);
                static_cast<grMadein*>(getGround(3))->startEntity();
                eventAura.setPhase(1);
                m_auraSoundHandle = -1;
            }
            break;
        case 1:
            if (m_auraSoundHandle == -1) {
                if (getGround(3)->getMotionFrame(0) >= 48.0f) {
                    m_auraSoundHandle = playSeBasic(snd_se_stage_Tengan_Aura_01, 0.0f);
                }
            }
            if (static_cast<grMadein*>(getGround(3))->isEndEntity()) {
                g_ecMgr->setDrawPrio(1);
                u32 effect = g_ecMgr->setEffect(ef_ptc_stg_tengan_aura);
                g_ecMgr->setDrawPrio(-1);
                g_ecMgr->setParent(effect, getGround(3)->m_sceneModels[0],
                                   "StgTenganDialga_origin", false);
                static_cast<grMadein*>(getGround(3))->setMotion(6);
                static_cast<grMadein*>(getGround(3))->startEntityLoop(2);
                static_cast<grMadein*>(getGround(26))->startEntity();
                eventAura.setPhase(2);
                playSeBasic(snd_se_stage_Tengan_Aura_02, 0.0f);
            }
            break;
        case 2:
            if (static_cast<grMadein*>(getGround(3))->isEndEntity()) {
                static_cast<grMadein*>(getGround(3))->setMotion(7);
                static_cast<grMadein*>(getGround(3))->startEntity();
                static_cast<grMadein*>(getGround(26))->endEntity();
                eventAura.setPhase(3);
            }
            break;
        case 3:
            if (static_cast<grMadein*>(getGround(3))->isEndEntity()) {
                return true;
            }
            break;
    }
    return false;
}
bool stTengan::eventGravityHalfUpdate(float deltaFrame) {
    switch (eventGravityHalf.getPhase()) {
        case 0: {
            eventGravityHalf.setPhase(1);
            setGravityHalf();
            Vec3f quakeOffset;
            quakeOffset.m_x = 0.0f;
            quakeOffset.m_y = 0.0f;
            quakeOffset.m_z = 0.0f;
            cmReqQuake(cmQuake::Amplitude_S, &quakeOffset);
            playSeBasic(snd_se_stage_Tengan_gravity_01, 0.0f);
            GXColor color = {255, 255, 255, 128};
            g_efScreen->requestFlash(20.0f, 0, 128, 2, &color);
            break;
        }
        case 1:
            if (eventGravityHalf.isReadyEnd() == true) {
                GXColor color = {255, 255, 255, 128};
                g_efScreen->requestFlash(20.0f, 0, 128, 2, &color);
                cmRemoveQuake(1);
                setGravityNormal();
                eventGravityHalf.end();
                playSeBasic(snd_se_stage_Tengan_gravity_02, 0.0f);
            }
            break;
    }
    // The handler ends its own event; the caller never receives completion.
    return false;
}
bool stTengan::eventBoomerangUpdate(float deltaFrame) {
    switch (eventBoomerang.getPhase()) {
        case 0: {
            u32 motion = randi(3);
            if (motion >= 2) {
                motion = 2;
            }
            m_boomerangMotion = motion;
            static_cast<grMadein*>(getGround(31))->setMotion(m_boomerangMotion);
            static_cast<grMadein*>(getGround(31))->startEntity();
            zoomOutCamera(300.0f, 340.0f);
            m_boomerangSoundHandle = playSeBasic(snd_se_stage_Tengan_cres_boomerang, 0.0f);
            eventBoomerang.setPhase(1);
            m_boomerangEffectHandle = g_ecMgr->setEffect(ef_ptc_stg_tengan_crecelia_boomeran);
            g_ecMgr->setParent(m_boomerangEffectHandle, getGround(31)->m_sceneModels[0],
                               "StgTenganBoomerang1", false);
            break;
        }
        case 1:
            // Motion zero finishes its sound earlier than the other two paths.
            switch (m_boomerangMotion) {
                case 0:
                    if (getGround(31)->getMotionFrame(0) > 250.0f) {
                        stopSeBasic(m_boomerangSoundHandle, 1.0f);
                        m_boomerangSoundHandle = -1;
                        eventBoomerang.setPhase(2);
                    }
                    break;
                case 1:
                case 2:
                    if (getGround(31)->getMotionFrame(0) > 500.0f) {
                        stopSeBasic(m_boomerangSoundHandle, 1.0f);
                        m_boomerangSoundHandle = -1;
                        eventBoomerang.setPhase(2);
                    }
                    break;
            }
            break;
        case 2:
            if (static_cast<grMadein*>(getGround(31))->isEndEntity()) {
                static_cast<grMadein*>(getGround(31))->endEntity();
                g_ecMgr->endEffect(m_boomerangEffectHandle);
                eventBoomerang.end();
                zoomInCamera();
                if (m_boomerangSoundHandle != -1) {
                    stopSeBasic(m_boomerangSoundHandle, 1.0f);
                    m_boomerangSoundHandle = -1;
                }
            }
            break;
    }
    return false;
}
bool stTengan::eventRandomCallUpdate(float deltaFrame) {
    switch (eventRandomCall.getPhase()) {
        case 0:
            if (static_cast<grMadein*>(getGround(19))->isEndEntity()) {
                m_randomCallEffectHandle = g_ecMgr->setEffect(ef_ptc_stg_tengan_crecelia_kona);
                static_cast<grMadein*>(getGround(19))->setMotion(5);
                static_cast<grMadein*>(getGround(19))->startEntity();
                static_cast<grMadein*>(getGround(32))->setMotion(0);
                static_cast<grMadein*>(getGround(32))->startEntity();
                static_cast<grMadein*>(getGround(1))->endEntity();
                eventRandomCall.setPhase(eventRandomCall.getPhase() + 1);
                playSeBasic(snd_se_stage_Tengan_cres_up, 0.0f);
            }
            break;
        case 1:
            if (static_cast<grMadein*>(getGround(32))->isEndEntity()) {
                static_cast<grMadein*>(getGround(32))->setMotion(1);
                static_cast<grMadein*>(getGround(32))->startEntity();
                eventRandomCall.setPhase(eventRandomCall.getPhase() + 1);
            }
            break;
        case 2:
            if (static_cast<grMadein*>(getGround(32))->isEndEntity()) {
                static_cast<grMadein*>(getGround(32))->setMotion(2);
                static_cast<grMadein*>(getGround(32))->startEntity();
                eventRandomCall.setPhase(eventRandomCall.getPhase() + 1);
            }
            break;
        case 3:
            if (static_cast<grMadein*>(getGround(32))->isEndEntity()) {
                static_cast<grMadein*>(getGround(32))->endEntity();
                static_cast<grMadein*>(getGround(1))->startEntity();
                eventRandomCall.end();
                g_ecMgr->endEffect(m_randomCallEffectHandle);
                return true;
            }
            break;
    }
    return false;
}
bool stTengan::eventSonicWaveCallUpdate(float deltaFrame) {
    Vec3f shotPosition;
    switch (eventSonicWaveCall.getPhase()) {
    case 0: {
        unkeb8 = 0;
        unkeb9 = 0;
        unkeba = 0;
        eventSonicWaveCall.setPhase(eventSonicWaveCall.getPhase() + 1);
        m_posSonic = posDialga;
        m_posSonic.m_y += 50.0f;
        u32 choice = randi(8);
        if (choice >= 7) {
            choice = 7;
        }
        unkec8 = choice + 3;
        m_rotSonic.m_x = 0.0f;
        m_rotSonic.m_y = 0.0f;
        m_rotSonic.m_z = 0.0f;
        unked8 = 0.0f;
        break;
    }
    }
    unked8 += deltaFrame;
    float cycle = unked8 / 60.0f;
    if (cycle > 1.0f) {
        unked8 -= 60.0f;
        cycle -= 1.0f;
    }
    cycle = clampf(cycle, 0.0f, 1.0f);
    m_rotSonic.m_x = 20.0f + 5.0f * nw4r::math::SinIdx(static_cast<u16>(65535.0f * cycle));
    m_rotSonic.m_y = 40.0f * nw4r::math::CosFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32(static_cast<u16>(65535.0f * cycle))));
    m_rotSonic.m_z = 2.5f * nw4r::math::CosFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32(static_cast<u16>(65535.0f * cycle))));
    static_cast<grMadein*>(getGround(33))->setRot(&m_rotSonic);
    switch (unkeb9) {
    case 0:
        if (unkeb8 >= 2) {
            Vec3f scale;
            scale.m_x = 1.0f;
            scale.m_y = 1.0f;
            scale.m_z = 1.0f;
            static_cast<grMadein*>(getGround(33))->setPos(&m_posSonic);
            static_cast<grMadein*>(getGround(33))->setScale(&scale);
            static_cast<grMadein*>(getGround(33))->setMotion(0);
            static_cast<grMadein*>(getGround(33))->startEntity();
            unkeb9++;
        }
        break;
    case 1:
        if (static_cast<grMadein*>(getGround(33))->isEndEntity()) {
            static_cast<grMadein*>(getGround(33))->setMotion(1);
            static_cast<grMadein*>(getGround(33))->startEntityAutoLoop();
            unkeb9++;
        }
        break;
    case 2:
        if (unkeba == 2) {
            static_cast<grMadein*>(getGround(33))->setMotion(2);
            static_cast<grMadein*>(getGround(33))->startEntity();
            unkeb9++;
        }
        break;
    case 3:
        if (static_cast<grMadein*>(getGround(33))->isEndEntity()) {
            static_cast<grMadein*>(getGround(33))->endEntity();
            unkeb9++;
        }
        break;
    }
    switch (unkeba) {
    case 0:
        if (unkeb9 >= 2) {
            Vec3f scale;
            scale.m_x = 1.5f;
            scale.m_y = 1.5f;
            scale.m_z = 1.5f;
            m_rotSonic.m_y = -40.0f + 8.0f * (10.0f * randf());
            static_cast<grMadein*>(getGround(34))->setScale(&scale);
            static_cast<grMadein*>(getGround(34))->setRot(&m_rotSonic);
            static_cast<grMadein*>(getGround(34))->setPos(&m_posSonic);
            static_cast<grMadein*>(getGround(34))->setMotion(0);
            static_cast<grMadein*>(getGround(34))->startEntity();
            static_cast<grMadein*>(getGround(35))->setRot(&m_rotSonic);
            static_cast<grMadein*>(getGround(35))->setPos(&m_posSonic);
            static_cast<grMadein*>(getGround(35))->setMotion(0);
            static_cast<grMadein*>(getGround(35))->startEntity();
            static_cast<grMadein*>(getGround(36))->setRot(&m_rotSonic);
            playSeBasic(snd_se_stage_Tengan_cres_sonic, 0.0f);
            unkeba++;
        }
        break;
    case 1:
        getGround(35)->getNodePosition(&shotPosition, 0, "shotPosition");
        static_cast<grMadein*>(getGround(34))->setPos(&shotPosition);
        shotPosition.m_x -= 7.5f;
        shotPosition.m_y -= 5.0f;
        shotPosition.m_z += 5.0f;
        static_cast<grMadein*>(getGround(36))->setPos(&shotPosition);
        static_cast<grMadein*>(getGround(36))->startEntity();
        if (static_cast<grMadein*>(getGround(35))->isEndEntity()) {
            static_cast<grMadein*>(getGround(35))->endEntity();
            static_cast<grMadein*>(getGround(34))->endEntity();
            static_cast<grMadein*>(getGround(36))->endEntity();
            if (unkec8 == 0) {
                unkeba++;
            } else {
                unkec8--;
                unkeba = 0;
            }
        }
        break;
    }
    switch (unkeb8) {
    case 0:
        if (static_cast<grMadein*>(getGround(19))->isEndEntity()) {
            static_cast<grMadein*>(getGround(19))->setMotion(6);
            static_cast<grMadein*>(getGround(19))->startEntity();
            unkeb8++;
            playSeBasic(snd_se_stage_Tengan_cres_wing, 0.0f);
        }
        break;
    case 1:
        if (static_cast<grMadein*>(getGround(19))->isEndEntity()) {
            static_cast<grMadein*>(getGround(19))->setMotion(7);
            static_cast<grMadein*>(getGround(19))->startEntityAutoLoop();
            zoomOutCamera(300.0f, 340.0f);
            unkeb8++;
        }
        break;
    case 2:
        if (unkeba == 2 && unkeb9 == 4) {
            static_cast<grMadein*>(getGround(19))->setMotion(8);
            static_cast<grMadein*>(getGround(19))->startEntity();
            unkeb8++;
            zoomInCamera();
        }
        break;
    case 3:
        if (static_cast<grMadein*>(getGround(19))->isEndEntity()) {
            eventSonicWaveCall.end();
            return true;
        }
        break;
    }
    return false;
}
void stTengan::setEventDialga(float deltaFrame) {
    stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
    if (params == NULL) {
        return;
    }
    float weightScale = 100.0f;
    int event = 0;
    int choice = randi(static_cast<int>(params->event_d_rate_rot_screen * weightScale +
                                       params->event_d_rate_quake * weightScale +
                                       params->event_d_rate_laser_y * weightScale +
                                       params->event_d_rate_laser_x * weightScale +
                                       params->event_d_rate_slow * weightScale +
                                       params->event_d_rate_aura * weightScale) + 1);
    int cumulative = 0;
    bool selected = false;
    do {
        switch (event) {
            case 0:
                cumulative += static_cast<int>(params->event_d_rate_rot_screen * weightScale);
                break;
            case 1:
                cumulative += static_cast<int>(params->event_d_rate_quake * weightScale);
                break;
            case 2:
                cumulative += static_cast<int>(weightScale * (params->event_d_rate_laser_y +
                                                              params->event_d_rate_laser_x));
                break;
            case 3:
                cumulative += static_cast<int>(params->event_d_rate_slow * weightScale);
                break;
            case 4:
                cumulative += static_cast<int>(params->event_d_rate_aura * weightScale);
                break;
            case 5:
                cumulative = choice;
                break;
        }
        if (cumulative >= choice) {
            selected = true;
        }
        if (cumulative < choice) {
            ++event;
        }
    } while (selected != true);
    bool started = false;
    if (m_lastCresseliaEvent != event) {
        switch (event) {
            default:
                started = eventCameraRoll.start();
                break;
            case 1:
                if (!eventRebuildStage.isEvent() && !eventDropStage.isEvent()) {
                    unke6b = 0;
                    for (int i = 0; i < 3; i++) {
                        if (m_stateFloor[i] == 1) {
                            unke6b++;
                        }
                    }
                    // MATCH-ONLY: the int cast gives the signed compare (cmpwi) the original uses.
                    if (static_cast<int>(unke6b) != 3) {
                        started = eventQuake.start();
                        eventDropStage.start();
                    }
                }
                break;
            case 2:
                started = eventQuake.start();
                if (started == true) {
                    started = eventLaser.start();
                    if (!started) {
                        eventQuake.end();
                    } else {
                        unkea8 = 1;
                    }
                }
                break;
            case 3:
                started = eventSlow.start();
                break;
            case 4:
                if (!eventRebuildStage.isEvent() && !eventDropStage.isEvent()) {
                    unke6b = 0;
                    for (int i = 0; i < 3; i++) {
                        if (m_stateFloor[i] == 1) {
                            unke6b++;
                        }
                    }
                    // MATCH-ONLY: the int cast gives the signed compare (cmpwi) the original uses.
                    if (static_cast<int>(unke6b) != 3) {
                        started = eventAura.start();
                    }
                }
                break;
            case 5:
                started = false;
                break;
        }
    }
    if (started == true) {
        m_lastCresseliaEvent = event;
        m_legendEventActive = 1;
        static_cast<grMadein*>(getGround(3))->setMotion(1);
        static_cast<grMadein*>(getGround(3))->startEntity();
        event2.end();
        event2.start();
        m_pendingLegendSound = snd_se_stage_Tengan_03;
        m_legendSoundDelayFrames = 45.0f;
        u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x0104004C));
        g_ecMgr->setParent(effect, getGround(3)->m_sceneModels[0], "StgTenganDialga_jaw", false);
    }
}
void stTengan::setEventValkia(float deltaFrame) {
    stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
    if (params == NULL) {
        return;
    }
    float scale = 100.0f;
    int selected = 0;
    int choice = randi(static_cast<int>(params->event_p_rate_rot_screen * scale + params->event_p_rate_quake * scale +
                                        params->event_p_rate_laser_y * scale + params->event_p_rate_laser_x * scale +
                                        params->event_p_rate_gravity_half * scale +
                                        params->event_p_rate_reverse_y * scale +
                                        params->event_p_rate_reverse_x * scale) +
                       1);
    int cumulative = 0;
    bool result = false;
    do {
        switch (selected) {
        case 0:
            cumulative += static_cast<int>(params->event_p_rate_rot_screen * scale);
            break;
        case 1:
            cumulative += static_cast<int>(params->event_p_rate_quake * scale);
            break;
        case 2:
            cumulative += static_cast<int>(scale * (params->event_p_rate_laser_y + params->event_p_rate_laser_x));
            break;
        case 3:
            cumulative += static_cast<int>(params->event_p_rate_gravity_half * scale);
            break;
        case 4:
            cumulative += static_cast<int>(params->event_p_rate_reverse_y * scale);
            break;
        case 5:
            cumulative += static_cast<int>(params->event_p_rate_reverse_x * scale);
            break;
        case 6:
            cumulative = choice;
            break;
        }
        if (cumulative >= choice) {
            result = true;
        }
        if (cumulative < choice) {
            selected++;
        }
    } while (result != true);
    result = false;
    if (m_lastCresseliaEvent != selected) {
        switch (selected) {
        case 0:
        default:
            result = eventCameraRoll.start();
            break;
        case 1:
            if (!eventRebuildStage.isEvent() && !eventDropStage.isEvent()) {
                unke6b = 0;
                for (int i = 0; i < 3; i++) {
                    if (m_stateFloor[i] == 1) {
                        unke6b++;
                    }
                }
                // MATCH-ONLY: the original compares the count as a signed int (cmpwi)
                if (static_cast<s32>(unke6b) != 3) {
                    result = eventQuake.start();
                    if (result == true) {
                        eventDropStage.start();
                    } else {
                        eventQuake.end();
                    }
                }
            }
            break;
        case 2:
            result = eventQuake.start();
            if (result == true) {
                result = eventLaser.start();
                if (!result) {
                    eventQuake.end();
                } else {
                    unkea8 = 1;
                }
            }
            break;
        case 3:
            result = eventGravityHalf.start();
            break;
        case 4:
            result = eventUpDownReverse.start();
            break;
        case 5:
            result = eventLeftRightReverse.start();
            break;
        case 6:
            result = false;
            break;
        }
    }
    if (result == true) {
        m_lastCresseliaEvent = selected;
        m_legendEventActive = 1;
        static_cast<grMadein*>(getGround(18))->setMotion(1);
        static_cast<grMadein*>(getGround(18))->startEntity();
        event2.end();
        event2.start();
        m_pendingLegendSound = snd_se_stage_Tengan_05;
        m_legendSoundDelayFrames = 60.0f;
        u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x0104004C));
        g_ecMgr->setParent(effect, getGround(18)->m_sceneModels[0], "StgTenganPalkia_Jaw", false);
    }
}
void stTengan::setEventCrecelia(float deltaFrame) {
    stTenganParams* params = static_cast<stTenganParams*>(m_stageData);
    if (params == NULL) {
        return;
    }
    float weightScale = 100.0f;
    int event = 0;
    int choice = randi(static_cast<int>(params->event_c_rate_boomerang * weightScale +
                                       params->event_c_rate_sonicwave * weightScale) + 1);
    int cumulative = 0;
    bool selected = false;
    do {
        switch (event) {
            case 0:
                cumulative += static_cast<int>(params->event_c_rate_boomerang * weightScale);
                break;
            case 1:
                cumulative += static_cast<int>(params->event_c_rate_sonicwave * weightScale);
                break;
            case 2:
                cumulative = choice;
                break;
        }
        if (cumulative >= choice) {
            selected = true;
        }
        if (cumulative < choice) {
            ++event;
        }
    } while (selected != true);
    // A repeated choice does not start another event.
    bool started = false;
    if (m_lastCresseliaEvent != event) {
        if (event != 1) {
            started = eventBoomerang.start();
        } else {
            started = eventSonicWaveCall.start();
        }
    }
    if (started == true) {
        m_lastCresseliaEvent = event;
        m_legendEventActive = 1;
        static_cast<grMadein*>(getGround(19))->setMotion(1);
        static_cast<grMadein*>(getGround(19))->startEntity();
        event2.end();
        event2.start();
        m_pendingLegendSound = snd_se_stage_Tengan_cres_vc;
        m_legendSoundDelayFrames = 100.0f;
    }
}
void stTengan::updateEvent(float deltaFrame) {
    if (m_stageData == NULL) {
        return;
    }
    Vec3f soundPosition;
    Vec3f position;
    Vec3f rotation;
    Vec3f quakeOffsetB;
    Vec3f quakeOffsetA;
    Vec3f reverseOffset;
    if (event1.isReadyEnd() == true && event2.isReadyEnd() && m_legendEventActive == 0) {
        switch (m_substage) {
        case 0:
            setEventDialga(deltaFrame);
            break;
        case 1:
            setEventValkia(deltaFrame);
            break;
        case 2:
            setEventCrecelia(deltaFrame);
            break;
        }
    }
    if (m_pendingLegendSound != -1) {
        m_legendSoundDelayFrames -= deltaFrame;
        if (m_legendSoundDelayFrames < 0.0f) {
            s32 handle = snd_gen.prepareSE(m_pendingLegendSound, 0);
            if (handle != -1) {
                soundPosition.m_x = 0.0f;
                soundPosition.m_y = 40.0f;
                soundPosition.m_z = 0.0f;
                snd_gen.setPos(&soundPosition);
                snd_gen.startSE(handle, 0);
            }
            m_pendingLegendSound = static_cast<SndID>(-1);
        }
    }
    event1.update(deltaFrame);
    event2.update(deltaFrame);
    eventLegendDisappear.update(deltaFrame);
    event14.update(deltaFrame);
    event15.update(deltaFrame);
    eventLaser.update(deltaFrame);
    eventQuake.update(deltaFrame);
    eventCameraRoll.update(deltaFrame);
    eventSlow.update(deltaFrame);
    eventDropStage.update(deltaFrame);
    eventRebuildStage.update(deltaFrame);
    eventAura.update(deltaFrame);
    eventUpDownReverse.update(deltaFrame);
    eventLeftRightReverse.update(deltaFrame);
    eventGravityHalf.update(deltaFrame);
    eventBoomerang.update(deltaFrame);
    eventRandomCall.update(deltaFrame);
    eventSonicWaveCall.update(deltaFrame);

    if (eventLaser.isEvent() && eventLaser.m_framesElapsed >= 60.0f) {
        if (eventLaserUpdate(deltaFrame) == true) {
            eventLaser.end();
        }
    }
    if (eventQuake.isEvent() && eventQuake.m_framesElapsed >= 60.0f) {
        bool finished;
        if (eventQuake.isReadyEnd() == true) {
            cmRemoveQuake(1);
            // HYPOTHESIS: this shared sound handle is reused by the quake event.
            stopSeBasic(m_dropSoundHandle, 2.0f);
            unkea8 = 0;
            finished = true;
        } else {
            if (unkea8 == 0) {
                quakeOffsetA.m_x = 0.0f;
                quakeOffsetA.m_y = 0.0f;
                quakeOffsetA.m_z = 0.0f;
                cmReqQuake(cmQuake::Amplitude_M, &quakeOffsetA);
            } else {
                quakeOffsetB.m_x = 0.0f;
                quakeOffsetB.m_y = 0.0f;
                quakeOffsetB.m_z = 0.0f;
                cmReqQuake(cmQuake::Amplitude_M, &quakeOffsetB);
            }
            finished = false;
        }
        if (finished == true) {
            eventQuake.end();
        }
    }
    if (eventCameraRoll.isEvent() && eventCameraRoll.m_framesElapsed >= 60.0f) {
        if (eventCameraRollUpdate(deltaFrame) == true) {
            eventCameraRoll.end();
        }
    }
    if (eventSlow.isEvent() && eventSlow.m_framesElapsed >= 60.0f) {
        if (eventSlowUpdate(deltaFrame) == true) {
            eventSlow.end();
        }
    }
    if (eventDropStage.isEvent() && eventDropStage.m_framesElapsed >= 60.0f) {
        if (eventDropStageUpdate(deltaFrame) == true) {
            eventDropStage.end();
        }
    }
    if (eventRebuildStage.isEvent() && eventRebuildStage.m_framesElapsed >= 60.0f) {
        if (eventRebuildStageUpdate(deltaFrame) == true) {
            eventRebuildStage.end();
        }
    }
    if (eventAura.isEvent() && eventAura.m_framesElapsed >= 60.0f) {
        if (eventAuraUpdate(deltaFrame) == true) {
            eventAura.end();
        }
    }
    if (eventUpDownReverse.isEvent() && eventUpDownReverse.m_framesElapsed >= 60.0f) {
        if (eventUpDownReversUpdate(deltaFrame) == true) {
            eventUpDownReverse.end();
        }
    }
    if (eventLeftRightReverse.isEvent() && eventLeftRightReverse.m_framesElapsed >= 60.0f) {
        switch (eventLeftRightReverse.getPhase()) {
        case 0:
            cmRemoveQuake(1);
            eventLeftRightReverse.setPhase(1);
            g_gfSceneRoot->m_transformFlag.m_reverseDirection = 1;
            reverseOffset.m_x = 0.0f;
            reverseOffset.m_y = 0.0f;
            reverseOffset.m_z = 0.0f;
            cmReqQuake(cmQuake::Amplitude_S, &reverseOffset);
            playSeBasic(static_cast<SndID>(0x1C58), 0.0f);
            break;
        case 1:
            if (eventLeftRightReverse.isReadyEnd() == true) {
                cmRemoveQuake(1);
                g_gfSceneRoot->m_transformFlag.m_reverseDirection = 0;
                eventLeftRightReverse.end();
                playSeBasic(static_cast<SndID>(0x1C59), 0.0f);
            }
            break;
        }
    }
    if (eventGravityHalf.isEvent() && eventGravityHalf.m_framesElapsed >= 60.0f) {
        if (eventGravityHalfUpdate(deltaFrame) == true) {
            eventGravityHalf.end();
        }
    }
    if (event1.isEvent() && event1.m_framesElapsed >= 60.0f) {
        if (eventPokemonUpdate(deltaFrame) == true) {
            event1.end();
        }
    }
    if (eventBoomerang.isEvent() && eventBoomerang.m_framesElapsed >= 60.0f) {
        if (eventBoomerangUpdate(deltaFrame) == true) {
            eventBoomerang.end();
        }
    }
    if (eventRandomCall.isEvent() && eventRandomCall.m_framesElapsed >= 60.0f) {
        if (eventRandomCallUpdate(deltaFrame) == true) {
            eventRandomCall.end();
        }
    }
    if (eventSonicWaveCall.isEvent() && eventSonicWaveCall.m_framesElapsed >= 60.0f) {
        if (eventSonicWaveCallUpdate(deltaFrame) == true) {
            eventSonicWaveCall.end();
        }
    }
    if (m_legendEventActive == 1 && !eventRandomCall.isEvent() && !eventSonicWaveCall.isEvent() &&
        !eventAura.isEvent()) {
        int groundIndex = 0;
        switch (m_substage) {
        case 0:
            groundIndex = 3;
            break;
        case 1:
            groundIndex = 18;
            break;
        case 2:
            groundIndex = 19;
            break;
        }
        if (static_cast<grMadein*>(getGround(groundIndex))->isEndEntity() == true) {
            static_cast<grMadein*>(getGround(groundIndex))->setMotion(0);
            static_cast<grMadein*>(getGround(groundIndex))->startEntityAutoLoop();
            m_legendEventActive = 0;
        }
    }
    if (event14.isReadyEnd() && unk210 != -1) {
        static_cast<grMadein*>(getGround(unk210))->startEntityAutoLoop();
        event14.end();
        event15.start();
    }
    if (event15.isReadyEnd() && unk210 != -1) {
        position.m_x = 0.0f;
        position.m_y = 0.0f;
        position.m_z = 0.0f;
        rotation.m_x = 0.0f;
        rotation.m_y = 0.0f;
        rotation.m_z = 0.0f;
        switch (event15.getPhase()) {
        case 0:
            if (unk210 == 16) {
                if (unk214 == 0) {
                    static_cast<grMadein*>(getGround(unk210))->setMotion(2);
                } else {
                    static_cast<grMadein*>(getGround(unk210))->setMotion(3);
                }
                static_cast<grMadein*>(getGround(unk210))->startEntity();
                event15.setPhase(event15.getPhase() + 1);
            } else {
                event15.setPhase(3);
            }
            break;
        case 1:
            if (static_cast<grMadein*>(getGround(unk210))->isEndEntity() == true) {
                if (unk214 == 0) {
                    rotation.m_y = 180.0f;
                } else {
                    rotation.m_y = 0.0f;
                }
                static_cast<grMadein*>(getGround(unk210))->setRot(&rotation);
                static_cast<grMadein*>(getGround(unk210))->setMotion(1);
                static_cast<grMadein*>(getGround(unk210))->startEntityAutoLoop();
                event15.setPhase(event15.getPhase() + 1);
            }
            break;
        case 2:
            position = static_cast<grMadein*>(getGround(unk210))->getPos();
            if (unk214 == 0) {
                position.m_x -= 0.5f;
            } else {
                position.m_x += 0.5f;
            }
            static_cast<grMadein*>(getGround(unk210))->setPos(&position);
            if (static_cast<float>(__fabs(position.m_x)) > 400.0f) {
                event15.setPhase(event15.getPhase() + 1);
            }
            break;
        case 3:
            static_cast<grMadein*>(getGround(unk210))->endEntity();
            event15.end();
            break;
        }
    }
}
u32 stTengan::getZoneLightSetIndex(Vec3f *position) {
    if (position == NULL) {
        return 20;
    }
    float x = position->m_x;
    float y = position->m_y;
    if (x < -78.0f) {
        return 20;
    }
    if (x > 78.0f) {
        return 20;
    }
    if (y < -60.0f) {
        return 20;
    }
    if (y > -16.0f) {
        return 20;
    }
    return 21;
}

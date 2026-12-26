#define SO_DAMAGE_STAGE_CTOR_OUT_OF_LINE // BYTES: the damage constructor is not compiled with the unit's own functions
#define MT_VEC3F_ADD_CONST
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: register order of the vector sums, see mt_vector.h
#define GR_GROUND_GET_MODEL // Ground::getModel is in this object
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the stage RELs that also hold the damage module
#define SO_COLLISION_GROUP_ALIGNED // soArrayVector<soCollisionGroup, N> places its elements 4-aligned
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies it member by member

#include <it/it_gen_archive.h>
#include <ec/ec_mgr.h>
#include <gf/gf_camera.h>
#include <gf/gf_draw.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/collision/gr_collision_line.h>
#include <gr/gr_calc_world_callback.h>
#include <it/it_manager.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <revolution/GX.h>
#include <string.h>
#include <yk/yk_normal.h>

#include <st/stage.h>
#include <st_mariopast/gr_mariopast.h>

// Yakumono::getDamage (sora_melee, unnamed)
// Matrix::setTrans (main, unnamed)
// HYPOTHESIS: makes a texture object of a texture resource, and sets the wrap mode of it (main, unnamed)
extern "C" void fn_8001AA88(GXTexObj* texObj, nw4r::g3d::ResTex* tex);
extern "C" void Destroy__Q34nw4r3g3d6G3dObjFv(void* obj);
extern "C" void fn_801F2C58(GXTexObj* texObj, int wrapS, int wrapT);

grMarioPastBlockPosLite::grMarioPastBlockPosLite(const char* taskName) : grYakumono(taskName), m_mtx(true) {
    m_scnProc = NULL;
    m_stage = 0;
    m_group = 0;
    m_num = 0;
    m_blocks = NULL;
    m_joints = NULL;
    m_posGimmick = NULL;
    m_limit = NULL;
    m_mtx.setIdentity();
    m_hitSimple[0] = NULL;
    m_hitSimple[1] = NULL;
    m_simpleSets[0] = NULL;
    m_simpleSets[1] = NULL;
    m_dataGroups[0] = NULL;
    m_dataGroups[1] = NULL;
    m_data[0] = NULL;
    m_data[1] = NULL;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    m_snd.setPos(&zero);
    m_rowNum[0] = 0;
    m_rowNum[1] = 0;
    memset(m_rowHit[0], -1, sizeof(m_rowHit[0]));
    memset(m_rowHit[1], -1, sizeof(m_rowHit[1]));
}

grMarioPastBlockPosLite* grMarioPastBlockPosLite::create(int mdlIndex, const char* taskName) {
    grMarioPastBlockPosLite* ground = new (Heaps::StageInstance) grMarioPastBlockPosLite(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(1);
        ground->setupMelee();
    }
    return ground;
}

grMarioPastBlockPosLite::~grMarioPastBlockPosLite() {
    if (m_scnProc != NULL) {
        Destroy__Q34nw4r3g3d6G3dObjFv(m_scnProc);
    }
    m_scnProc = NULL;
    if (m_hitSimple[0] != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple[0]);
    }
    m_hitSimple[0] = NULL;
    if (m_hitSimple[1] != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple[1]);
    }
    m_hitSimple[1] = NULL;
    if (m_simpleSets[0] != NULL) {
        delete[] reinterpret_cast<u8*>(m_simpleSets[0]);
    }
    m_simpleSets[0] = NULL;
    if (m_simpleSets[1] != NULL) {
        delete[] reinterpret_cast<u8*>(m_simpleSets[1]);
    }
    m_simpleSets[1] = NULL;
    if (m_dataGroups[0] != NULL) {
        delete[] m_dataGroups[0];
    }
    m_dataGroups[0] = NULL;
    if (m_dataGroups[1] != NULL) {
        delete[] m_dataGroups[1];
    }
    m_dataGroups[1] = NULL;
    if (m_data[0] != NULL) {
        delete m_data[0];
    }
    m_data[0] = NULL;
    if (m_data[1] != NULL) {
        delete m_data[1];
    }
    m_data[1] = NULL;
}

// The blocks are drawn by the ground itself: a scene object whose draw function (drawProc) draws all the blocks.
void grMarioPastBlockPosLite::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_resFile = nw4r::g3d::ResFile(data->getData(Data_Type_Tex, 0, 0xFFFE));
    u32 size;
    m_scnProc = nw4r::g3d::ScnProc::Construct(gfHeapManager::getMEMAllocator(Heaps::StageInstance), &size, drawProc, false, true);
    if (m_scnProc != NULL) {
        m_scnProc->SetUserData(this);
        g_gfSceneRoot->add(static_cast<gfSceneRoot::LayerType>(0), reinterpret_cast<nw4r::g3d::ScnMdl*>(m_scnProc));
        grCalcWorldCallBack* callback = &m_calcWorldCallBack;
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            scnMdl->m_calcWorldCallBack = callback;
            scnMdl->EnableScnMdlCallbackTiming(1);
            scnMdl->m_nodeIndex = callback->m_nodeCallbackDatas[0].m_nodeIndex;
        }
    }
}

void grMarioPastBlockPosLite::drawProc(nw4r::g3d::ScnProc* proc, bool opa) {
    if (proc != NULL && opa != true) {
        gfCameraManager::getManager()->m_cameras[0].setGX();
        static_cast<grMarioPastBlockPosLite*>(proc->GetUserData())->drawProcBlocks();
    }
}

void grMarioPastBlockPosLite::processAnim() {
    if (m_posGimmick != NULL) {
        setPos(m_posGimmick);
        m_mtx.setTrans(m_posGimmick->m_x, m_posGimmick->m_y, m_posGimmick->m_z);
    }
    Ground::processAnim();
}

void grMarioPastBlockPosLite::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    updateBlocks(deltaFrame);
}

// Switches the collision of the blocks on (and makes the joints follow the matrix of the ground).
void grMarioPastBlockPosLite::initCollisionJoint() {
    u32 num = m_num;
    stMarioPastBlockDt* block = m_blocks;
    grCollisionJoint* joint = m_joints;
    if (num == 0 || block == NULL || joint == NULL) {
        return;
    }
    for (u32 i = 0; i < num; i++, joint++, block++) {
        joint->m_0x56_7 = true;
        joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
        joint->m_matrix = &m_mtx;
        joint->m_0x54_3 = true;
        joint->m_ground = this;
        if (block->m_kind == 3) {
            setHatenaHideBlockCollision(i, 1);
        }
    }
}

// Groups the blocks into rows of the same height (a row is a hit group of the Yakumono), gives every block a hit sphere
// and creates the Yakumono; its size depends on the number of blocks of the model.
void grMarioPastBlockPosLite::initYaku() {
    int num = m_num;
    stMarioPastBlockDt* block = m_blocks;
    if (num <= 0 || block == NULL) {
        return;
    }
    {
        int rowCount = 0;
        float rowY[10];
        memset(rowY, 0, sizeof(rowY));
        for (int i = 0; i != num; i++) {
            int row;
            for (row = 0; row != rowCount; row++) {
                if (rowY[row] - 0.1 < block->m_pos.m_y && 0.1 + rowY[row] > block->m_pos.m_y) {
                    break;
                }
            }
            if (row == rowCount) {
                rowCount++;
                rowY[row] = block->m_pos.m_y;
            }
            block->m_row = row;
            block++;
        }
        m_rowNum[m_group] = rowCount;
        // BYTES: raw storage (no element construction, no array cookie). grEarthPelletFlower and grGWChefEtc
        // array-construct the same types, so this unit's original allocated untyped bytes.
        soCollisionHitData::Simple* simple = reinterpret_cast<soCollisionHitData::Simple*>(new (Heaps::StageInstance) u8[num * sizeof(soCollisionHitData::Simple)]);
        m_hitSimple[m_group] = simple;
        soSet<soCollisionHitData::Simple>* sets = reinterpret_cast<soSet<soCollisionHitData::Simple>*>(new (Heaps::StageInstance) u8[rowCount * sizeof(soSet<soCollisionHitData::Simple>)]);
        m_simpleSets[m_group] = sets;
        ykDataGroup* dataGroups = new (Heaps::StageInstance) ykDataGroup[rowCount];
        m_dataGroups[m_group] = dataGroups;
        ykData* data = new (Heaps::StageInstance) ykData;
        m_data[m_group] = data;
        int row;
        int offset = 0;
        for (row = 0; row < rowCount; row++, dataGroups++) {
            block = m_blocks;
            int count = 0;
            sets->m_elements = NULL;
            for (int i = 0; i < num; i++, block++) {
                if (static_cast<int>(block->m_row) == row) {
                    if (sets->m_elements == NULL) {
                        sets->m_elements = simple;
                    }
                    simple->m_startOffsetPos = simple->m_endOffsetPos = block->m_posOrg;
                    simple->m_size = 5.0f;
                    simple->m_shapeType = soCollision::Shape_Capsule;
                    simple->m_height = soCollisionHitData::Height_Low;
                    simple->m_nodeIndex = 0;
                    simple++;
                    block->m_index = count;
                    count++;
                }
            }
            if (count == 0) {
                m_rowHit[m_group][row] = 1;
            } else {
                m_rowHit[m_group][row] = count;
            }
            sets->m_size = count;
            dataGroups->m_hitDataSimpleSet = sets;
            sets++;
            dataGroups->m_hitGroupIndex = row;
        }
        m_data[m_group]->m_dataGroupNum = rowCount;
        m_data[m_group]->m_dataGroups = m_dataGroups[m_group];

        ykInitInfo info = { 0, 0, 0x10, 0, 0 };
        info.m_ground = this;
        info.m_node = ykDynamicCastScnMdl(getModel(0));
        Vec3f pos = getPos();
        info.m_pos = &pos;
        info.m_work = m_data[m_group];
        Yakumono* yakumono;
        if (m_stage == 0) {
            if (m_group == 0) {
                typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                                 soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 19, 19, soCollisionHitModuleImpl, 0x3FF, true> >
                    Config;
                yakumono = new (Heaps::StageInstance) Config(&info);
            } else {
                typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                                 soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 25, 25, soCollisionHitModuleImpl, 0x3FF, true> >
                    Config;
                yakumono = new (Heaps::StageInstance) Config(&info);
            }
        } else if (m_group == 0) {
            typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                             soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 58, 58, soCollisionHitModuleImpl, 0x3FF, true> >
                Config;
            yakumono = new (Heaps::StageInstance) Config(&info);
        } else {
            typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                             soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 205, 205, soCollisionHitModuleImpl, 0x3FF, true> >
                Config;
            yakumono = new (Heaps::StageInstance) Config(&info);
        }
        yakumono->setCollisionHitSelfCatagory(soCollision::Category_Floor);
        setYakumono(yakumono);
        int r = 0;
        int rows = m_rowNum[m_group];
        for (; r != rows; r++) {
            int j = 0;
            int hits = m_rowHit[m_group][r];
            for (; j != hits; j++) {
                disableHit(j, r);
            }
        }
    }
}

// Moves the blocks with the scroll, keeps their zone relative to the camera area, plays the bump of a block that was hit
// (the block jumps up and a brick shakes) and switches the hit spheres on when a block comes into the camera area and off when
// it leaves it.
void grMarioPastBlockPosLite::updateBlocks(float deltaFrame) {
    u32 num = m_num;
    stMarioPastBlockDt* block = m_blocks;
    grCollisionJoint* joint = m_joints;
    if (num == 0 || block == NULL || joint == NULL) {
        return;
    }
    float left = 0.0f;
    float right = 0.0f;
    float bump = 0.0f;
    Vec3f base(0.0f, 0.0f, 0.0f);
    if (m_posGimmick != NULL) {
        base.m_x = m_posGimmick->m_x;
        base.m_y = m_posGimmick->m_y;
        base.m_z = m_posGimmick->m_z;
    }
    if (m_limit != NULL) {
        left = m_limit[0].m_x - 5.0f;
        right = 5.0f + m_limit[1].m_x;
    }
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        bump = data[3];
    }
    const Vec3f& origin = base;
    for (u32 i = 0; i < num; i++, block++, joint++) {
        Vec3f pos = origin + block->m_posOrg;
        float x = pos.m_x;
        if (block->m_pos.m_x < x) {
            block->m_state = 1;
            u8 count = 1;
            if (block->m_item == 6) {
                count = 3;
            }
            block->m_count = count;
            block->m_timer = 0.0f;
            bool hasBump = block->m_kind == 0 || block->m_kind == 1;
            block->m_bump = hasBump ? bump : 0.0f;
            block->m_bumpTime = 0.0f;
            if (block->m_kind == 3) {
                setHatenaHideBlockCollision(i, 1);
            }
        }
        bool inside = false;
        block->m_pos.m_x = pos.m_x;
        block->m_pos.m_y = pos.m_y;
        block->m_pos.m_z = pos.m_z;
        u8 oldZone = block->m_zone & 3;
        u8 zone;
        if (x < left) {
            zone = 2;
        } else if (x > right) {
            zone = 0;
        } else {
            zone = 1;
            inside = true;
        }
        if (zone != oldZone) {
            if (zone == 1) {
                zone |= 4;
            } else if (oldZone == 1) {
                zone |= 8;
            }
        }
        block->m_zone = zone;
        if (inside) {
            switch (block->m_state) {
            case 2:
            case 3: {
                float time = block->m_bumpTime - deltaFrame;
                if (time > 0.0f) {
                    block->m_bumpTime = time;
                    if (static_cast<u32>(time) % 3 == 0 && static_cast<u32>(time + deltaFrame) % 3 != 0) {
                        float cosine;
                        float sine;
                        mtSinCosf(6.2831855f * randf(), &sine, &cosine);
                        float length = 0.75f + 0.5f * randf();
                        block->m_speedX = length * cosine;
                        block->m_speedY = length * sine;
                    }
                } else {
                    block->m_bumpTime = 0.0f;
                    if (block->m_kind == 0) {
                        block->m_state = 1;
                        block->m_zone |= 0x10;
                    } else if (block->m_count != 0) {
                        block->m_state = 1;
                        block->m_zone |= 0x10;
                    } else {
                        block->m_state = 5;
                        block->m_zone |= 0x40;
                    }
                }
                break;
            }
            case 4: {
                float time = block->m_bumpTime - deltaFrame;
                if (time > 0.0f) {
                    block->m_bumpTime = time;
                    block->m_speedX = 0.0f;
                    float rate = 1.0f - 0.083333336f * time;
                    // The rate is brought into the range (the original has it as fsel).
                    float low = 0.0f;
                    float high = 1.0f;
                    float result = nw4r::math::FSelect(rate - low, rate, low);
                    float const& over = result - high; // MATCH-ONLY: the reference gives the register order
                    rate = nw4r::math::FSelect(over, high, result);
                    float sine = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(32768.0f * rate))));
                    block->m_speedY = 7.5f * sine;
                } else {
                    block->m_bumpTime = 0.0f;
                    if (block->m_kind == 0) {
                        block->m_state = 1;
                        block->m_zone |= 0x10;
                    } else if (block->m_count != 0) {
                        block->m_state = 1;
                        block->m_zone |= 0x10;
                    } else {
                        block->m_state = 5;
                        block->m_zone |= 0x40;
                    }
                }
                break;
            }
            }
            block->m_timer -= deltaFrame;
            if (block->m_timer < 0.0f) {
                block->m_timer = 0.0f;
            }
        }
        u8 events = block->m_zone & 0x5C;
        if (events != 0) {
            if (events & 0x10) {
                enableHit(block->m_index, block->m_row);
            }
            if (events & 4) {
                enableHit(block->m_index, block->m_row);
                joint->m_0x54_6 = joint->m_0x54_4 = true;
                switch (block->m_state) {
                case 1:
                case 2:
                case 3:
                    joint->m_0x55_4 = true;
                    break;
                default:
                    joint->m_0x55_4 = false;
                    break;
                }
            }
            if (events & 8) {
                disableHit(block->m_index, block->m_row);
                joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
            }
            if (events & 0x40) {
                joint->m_0x55_4 = false;
            }
        }
    }
}

// A block that was broken or bumped drops an item (if the match has items on): the kind of item depends on what the block
// holds (HYPOTHESIS: the numbers are the groups of the item lot of the stage).
void grMarioPastBlockPosLite::makeItem(stMarioPastBlockDt* block) {
    if (g_GameGlobal->m_modeMelee == NULL) {
        return;
    }
    if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_itemFrequency == 0) {
        return;
    }
    Vec3f pos = block->m_pos;
    pos.m_y += 10.0f;
    int lotId;
    switch (block->m_item) {
    case 4:
        lotId = 1;
        break;
    case 5:
        lotId = 2;
        break;
    case 6:
        lotId = 3;
        break;
    case 8:
        lotId = 4;
        break;
    case 7:
        lotId = 5;
        break;

    default:
        lotId = 5;
        break;
    }
    itManager::getInstance()->lotCreateItem(itGenSheetKind(g_Stage->m_stageKind, 0), static_cast<itGenId>(lotId), &pos, -1, -1, static_cast<itKind>(-1));


}

// A ? block that is hidden has no collision on the lines until it was hit; this switches the lines of the block on or off.
void grMarioPastBlockPosLite::setHatenaHideBlockCollision(u32 index, int on) {
    if (m_joints == NULL || index >= m_num) {
        return;
    }
    grCollisionJoint* joint = &m_joints[index];
    u16 lineLen = joint->m_lineLen;
    for (u32 i = 0; i < lineLen; i++) {
        grCollisionLine* line = joint->getLine(i);
        if (line != NULL) {
            if (on != 0) {
                // MATCH-ONLY: the const view keeps the second load of the flags
                if (!static_cast<const grCollisionLine*>(line)->m_isUpper) {
                    line->m_isTargetFighter = false;
                }
            } else {
                line->m_isTargetFighter = true;
            }
        }
    }
}

// A fighter hits a block from below (the damage record tells which hit sphere of the row it was).
void grMarioPastBlockPosLite::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (static_cast<u32>(index) >= m_num || m_blocks == NULL || m_joints == NULL) {
        return;
    }
    stMarioPastBlockDt* block = NULL;
    grCollisionJoint* joint = NULL;
    u32 i;
    for (i = 0; i != m_num; i++) {
        if (index == static_cast<int>(m_blocks[i].m_row) && damage->unk35 == static_cast<int>(m_blocks[i].m_index)) {
            block = &m_blocks[i];
            joint = &m_joints[i];
            break;
        }
    }
    if (block != NULL && joint != NULL) {
        switch (block->m_kind) {
        case 0: {
            float hp = block->m_bump - damage->unk4;
            if (hp > 0.0f) {
                block->m_bump = hp;
                block->m_state = 2;
                block->m_bumpTime = 7.0f + 5.0f * randf();
                block->m_speedX = 0.0f;
                block->m_speedY = 0.0f;
                m_snd.playSE(SndID(0x1B75), 0, 0, -1);
                disableHit(block->m_index, block->m_row);
            } else {
                block->m_bump = 0.0f;
                if (block->m_state != 6) {
                    block->m_state = 6;
                    block->m_count = 0;
                    disableHit(block->m_index, block->m_row);
                    joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
                    if (m_stage == 0) {
                        g_ecMgr->setEffect(static_cast<EfID>(0x360003), &block->m_pos);
                    } else {
                        g_ecMgr->setEffect(static_cast<EfID>(0x360004), &block->m_pos);
                    }
                    float r = randf();
                    if (r < 0.33333334f) {
                        m_snd.playSE(SndID(0x1B72), 0, 0, -1);
                    } else if (r < 0.6666667f) {
                        m_snd.playSE(SndID(0x1B73), 0, 0, -1);
                    } else {
                        m_snd.playSE(SndID(0x1B74), 0, 0, -1);
                    }
                }
            }
            break;
        }
        case 1:
        case 2:
        case 3:
            if (block->m_state != 1) {
                block->m_state = 2;
                block->m_bumpTime = 7.0f + 5.0f * randf();
                block->m_speedX = 0.0f;
                block->m_speedY = 0.0f;
                block->m_state = 3;
                m_snd.playSE(SndID(0x1B71), 0, 0, -1);
            } else {
                block->m_state = 4;
                block->m_bumpTime = 12.0f;
                block->m_speedX = 0.0f;
                block->m_speedY = 0.0f;
                m_snd.playSE(SndID(0x1B70), 0, 0, -1);
                disableHit(block->m_index, block->m_row);
                if (block->m_count != 0) {
                    block->m_count--;
                }
                makeItem(block);
                if (block->m_count == 0 && block->m_kind == 3) {
                    setHatenaHideBlockCollision(i, 0);
                }
            }
            break;
        }
    }
}

// A fighter hits a block from below with his head: the same as above, only found by the collision joint.
void grMarioPastBlockPosLite::receiveCollMsg_Heading(grCollStatus* collStatus, grCollisionJoint* joint, bool isStartCollision) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, reinterpret_cast<CollCategoryFlag*>(&sOwnerFlags)) && collStatus->m_unk9 == 2) {
        if (m_num == 0 || m_blocks == NULL || m_joints == NULL) {
            return;
        }
        u32 index = static_cast<u32>(reinterpret_cast<u8*>(joint) - reinterpret_cast<u8*>(m_joints)) / sizeof(grCollisionJoint);
        if (index < m_num) {
            stMarioPastBlockDt* block = &m_blocks[index];
            if (block->m_timer > 0.0f) {
                block->m_timer = 5.0f;
            } else {
                switch (block->m_state) {
                case 2:
                case 3:
                case 4:
                    return;
                default:
                    block->m_timer = 5.0f;
                    switch (block->m_kind) {
                    case 0:
                        if (block->m_state != 6) {
                            float hp = block->m_bump - 10.0f;
                            if (hp > 0.0f) {
                                block->m_bump = hp;
                                block->m_state = 2;
                                block->m_bumpTime = 7.0f + 5.0f * randf();
                                block->m_speedX = 0.0f;
                                block->m_speedY = 0.0f;
                                m_snd.playSE(SndID(0x1B75), 0, 0, -1);
                                disableHit(block->m_index, block->m_row);
                            } else {
                                block->m_state = 6;
                                block->m_count = 0;
                                disableHit(block->m_index, block->m_row);
                                joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
                                if (m_stage == 0) {
                                    g_ecMgr->setEffect(static_cast<EfID>(0x360003), &block->m_pos);
                                } else {
                                    g_ecMgr->setEffect(static_cast<EfID>(0x360004), &block->m_pos);
                                }
                                float r = randf();
                                if (r < 0.33333334f) {
                                    m_snd.playSE(SndID(0x1B72), 0, 0, -1);
                                } else if (r < 0.6666667f) {
                                    m_snd.playSE(SndID(0x1B73), 0, 0, -1);
                                } else {
                                    m_snd.playSE(SndID(0x1B74), 0, 0, -1);
                                }
                            }
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                        if (block->m_state == 5) {
                            m_snd.playSE(SndID(0x1B71), 0, 0, -1);
                        } else {
                            block->m_state = 4;
                            block->m_bumpTime = 12.0f;
                            block->m_speedX = 0.0f;
                            block->m_speedY = 0.0f;
                            m_snd.playSE(SndID(0x1B70), 0, 0, -1);
                            disableHit(block->m_index, block->m_row);
                            if (block->m_count != 0) {
                                block->m_count--;
                            }
                            makeItem(block);
                            if (block->m_count == 0 && block->m_kind == 3) {
                                setHatenaHideBlockCollision(index, 0);
                            }
                        }
                        break;
                    }
                    break;
                }
            }
        }
    }
}

// ---- drawing ----

// The faces of a block (a cube of 8.5 units) are drawn as quads with a texture of two halves; `dark` blocks (the ? blocks that
// are used up) use the lower half of the texture.
void stMarioPastBlockDt::drawBlocks(int count, stMarioPastBlockDt* blocks, u16* order, int dark) {
    u16* index = order; // MATCH-ONLY: a copy of the parameter gives the register order
    for (int i = 0; i < count; index++, i++) {
        u8 state;
        stMarioPastBlockDt* block = &blocks[*index];
        Vec3f pos = block->m_pos;
        state = block->m_state;
        if (state == 2 || state == 3 || state == 4) {
            pos.m_x += block->m_speedX;
            pos.m_y += block->m_speedY;
        }
        bool used = false;
        if (dark != 0) {
            u8 blockCount = block->m_count;
            switch (state) {
            case 2:
            case 3:
            case 4:
            case 5:
                if (blockCount == 0) {
                    used = true;
                    break;
                }
            default:
                used = false;
                break;
            }
        }
        float z;
        float y;
        float x;
        x = pos.m_x;
        y = pos.m_y;
        z = pos.m_z;
        float d = 4.25f;
        float v0;
        float v1;
        if (used) {
            v0 = 0.0f;
        } else {
            v0 = 0.5f;
        }
        if (used) {
            v1 = 0.5f;
        } else {
            v1 = 1.0f;
        }
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(x - d, y + d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(x + d, y + d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(x - d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, 0.5f);
        GXPosition3f32(x + d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, 0.5f);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(x - d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(x + d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(x - d, y - d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, 0.5f);
        GXPosition3f32(x + d, y - d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, 0.5f);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(x - d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v0);
        GXPosition3f32(x + d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v0);
        GXPosition3f32(x - d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v1);
        GXPosition3f32(x + d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v1);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(x - d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v1);
        GXPosition3f32(x - d, y - d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v1);
        GXPosition3f32(x - d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v0);
        GXPosition3f32(x - d, y + d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v0);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
        GXPosition3f32(x + d, y + d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v0);
        GXPosition3f32(x + d, y + d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v0);
        GXPosition3f32(x + d, y - d, z + d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(0.0f, v1);
        GXPosition3f32(x + d, y - d, z - d);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(1.0f, v1);
    }
}

// Sorts the blocks that are inside the camera area (and not gone) into the ones drawn with the normal half of the texture and
// the ones drawn with the other half; the order arrays get their indices.
void stMarioPastBlockDt::countDrawNum(int count, stMarioPastBlockDt* blocks, int* normal, int* dark, u16* normalOrder,
                                      u16* darkOrder) {
    int normalNum = 0;
    int darkNum = 0;
    s16 index = 0;
    for (; count > 0; count--, blocks++) {
        if ((blocks->m_zone & 3) == 1) {
            bool draw;
            u8 state = blocks->m_state;
            u8 kind = blocks->m_kind;
            u8 blockCount = blocks->m_count;
            if (state == 6) {
                draw = false;
            } else if (kind == 3) {
                switch (state) {
                case 4:
                case 5:
                    draw = true;
                    break;
                case 2:
                case 3:
                    if (blockCount == 0) {
                        draw = true;
                        break;
                    }
                default:
                    draw = false;
                    break;
                }
            } else {
                draw = true;
            }
            if (draw) {
                bool isNormal;
                switch (kind) {
                case 0:
                    isNormal = true;
                    break;
                case 1:
                    switch (state) {
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        if (blockCount == 0) {
                            isNormal = false;
                            break;
                        }
                    default:
                        isNormal = true;
                        break;
                    }
                    break;
                case 2:
                case 3:
                    isNormal = false;
                    break;
                default:
                    isNormal = true;
                    break;
                }
                if (isNormal) {
                    *normalOrder++ = index;
                    normalNum++;
                } else {
                    *darkOrder++ = index;
                    darkNum++;
                }
            }
        }
        index++;
    }
    *normal = normalNum;
    *dark = darkNum;
}

extern "C" void GXInitTexObjWrapMode(GXTexObj* obj, GXTexWrapMode wrapS, GXTexWrapMode wrapT);

// Draws the blocks of the model in two passes (the normal blocks and the other ones, each with its half of the texture).
void grMarioPastBlockPosLite::drawProcBlocks() {
    static const char* const sTexNames[2][2] = { { "MH_block_01_A", "MH_hatena_01_A" }, { "M2H_block_01_A", "M2H_hatena_01_A" } };
    // MATCH-ONLY: the original tests this before reading the members and before every texture setup
    if (this == NULL) {
        return;
    }
    const char* name;
    u8 stage = m_stage;
    stMarioPastBlockDt* blocks = m_blocks;
    if (m_num == 0 || blocks == NULL) {
        return;
    }
    int normalNum;
    int darkNum;
    u16 normalOrder[262];
    u16 darkOrder[14];
    stMarioPastBlockDt::countDrawNum(m_num, blocks, &normalNum, &darkNum, normalOrder, darkOrder);
    if (normalNum > 0) {
        name = stage >= 2 ? NULL : sTexNames[stage][0];
        if (this != NULL) {
            bool hasTex;
            if (m_resFile.ptr() != NULL && m_resFile.HasResTex()) {
                hasTex = true;
            } else {
                hasTex = false;
            }
            if (!hasTex) {
                gfDrawSetVtxPosColorPrimEnvironment();
            } else {
                gfDrawSetVtxPosColorTexPrimEnvironment();
                nw4r::g3d::ResTex tex = m_resFile.GetResTex(name);
                GXTexObj texObj;
                fn_8001AA88(&texObj, &tex);
                GXInitTexObjWrapMode(&texObj, GX_CLAMP, GX_CLAMP);
                GXLoadTexObj(&texObj, GX_TEXMAP0);
            }
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetZMode(1, GX_LEQUAL, 1);
        }
        stMarioPastBlockDt::drawBlocks(normalNum, blocks, normalOrder, 0);
    }
    if (darkNum > 0) {
        name = stage >= 2 ? NULL : sTexNames[stage][1];
        if (this != NULL) {
            bool hasTex;
            if (m_resFile.ptr() != NULL && m_resFile.HasResTex()) {
                hasTex = true;
            } else {
                hasTex = false;
            }
            if (!hasTex) {
                gfDrawSetVtxPosColorPrimEnvironment();
            } else {
                gfDrawSetVtxPosColorTexPrimEnvironment();
                nw4r::g3d::ResTex tex = m_resFile.GetResTex(name);
                GXTexObj texObj;
                fn_8001AA88(&texObj, &tex);
                GXInitTexObjWrapMode(&texObj, GX_CLAMP, GX_CLAMP);
                GXLoadTexObj(&texObj, GX_TEXMAP0);
            }
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetZMode(1, GX_LEQUAL, 1);
        }
        stMarioPastBlockDt::drawBlocks(darkNum, blocks, darkOrder, 1);
    }
}

// HYPOTHESIS: two unreferenced file-scope pairs set by the unit static initializer.
struct grMarioPastIdPair {
    int m_id;
    int m_kind;
    grMarioPastIdPair(int id, int kind) : m_id(id), m_kind(kind) {}
};
grMarioPastIdPair g_grMarioPastIdPairA(0xff, 0);
grMarioPastIdPair g_grMarioPastIdPairB(0xff, 1);

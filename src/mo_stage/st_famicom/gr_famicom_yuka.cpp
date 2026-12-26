#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the sums of the corners and their offsets take fresh registers
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS

#include <ft/fighter.h>
#include <ft/ft_manager.h>
#include <gf/gf_camera.h>
#include <gf/gf_draw.h>
#include <gf/gf_model.h>
#include <gf/gf_scene.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/collision/gr_collision_status.h>
#include <gr/gr_calc_world_callback.h>
#include <gm/gm_global.h>
#include <math.h>
#include <memory.h>
#include <nw4r/math/math_arithmetic.h>
#include <revolution/GX.h>
#include <snd/snd_system.h>
#include <string.h>
#include <types.h>

#include <st_famicom/gr_famicom.h>

// HYPOTHESIS: makes a texture object of a texture resource, and sets the wrap mode of it (main, unnamed)
extern "C" void fn_8001AA88(GXTexObj* texObj, nw4r::g3d::ResTex* tex);
extern "C" void GXInitTexObjWrapMode(GXTexObj* texObj, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
extern "C" void Destroy__Q34nw4r3g3d6G3dObjFv(void* obj);

// HYPOTHESIS: the clamp helper that the other stages use as well.
static inline float famicomClamp(float value, float lo, float hi) {
    value = nw4r::math::FSelect(value - lo, value, lo);
    return nw4r::math::FSelect(value - hi, hi, value);
}

// HYPOTHESIS: the texture coordinates are written to the write gather pipe in this order (x, y).
static inline void famicomTexCoord(float u, float v) {
    GXTexCoord2f32(u, v);
}

// BYTES: this unit expands the length of a vector in place.
inline float Vec3f::length() {
    float lenSq = m_z * m_z + (m_x * m_x + m_y * m_y);
    double absolute = __fabs(lenSq);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lenSq * rsqrtf(lenSq);
}

grFamicomYuka* grFamicomYuka::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grFamicomYuka* ground = new (Heaps::StageInstance) grFamicomYuka(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grFamicomYuka::grFamicomYuka(const char* taskName) : grFamicom(taskName), m_snd(), m_actors(), m_resFile(static_cast<nw4r::g3d::ResFileData*>(NULL)) {
    m_posWork = NULL;
    m_enemyDataWork = NULL;
    m_tossData = NULL;
    m_unk164 = 0;
    m_unk9bc = 0;
    m_unk9bd = 0;
    m_ctrl = 0;
    m_width = 6.0f;
    m_height = 4.8f;
    m_long = 20.0f;
    m_rotFlg = 0;
    strcpy(m_ctrlName, "");
    for (int i = 0; i < 62; i++) {
        m_vtx[i].m_pos.m_x = 0.0f;
        m_vtx[i].m_pos.m_y = 0.0f;
        m_vtx[i].m_pos.m_z = 0.0f;
        m_vtx[i].m_offset.m_x = 0.0f;
        m_vtx[i].m_offset.m_y = 0.0f;
        m_vtx[i].m_offset.m_z = 0.0f;
        m_vtx[i].m_active = 0;
        m_vtx[i].m_timer = 0.0f;
    }
    m_scnProc = NULL;
    memset(m_node, 0, sizeof(m_node));
    m_type = 7;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grFamicomYuka::~grFamicomYuka() {
    if (m_scnProc != NULL) {
        Destroy__Q34nw4r3g3d6G3dObjFv(m_scnProc);
    }
    clearActorAll(&m_actors);
}

// The nodes of the blocks have the name of the floor and the number of the block ("YukaBlockLocSideA01", ...).
bool grFamicomYuka::setNode() {
    bool result = grGimmick::setNode();
    switch (m_ctrl) {
    case 0x15:
        strcpy(m_ctrlName, "YukaBlockLoc");
        break;
    case 0x1B:
        if (m_rotFlg == 0) {
            strcpy(m_ctrlName, "YukaBlockLocSideA");
        } else {
            strcpy(m_ctrlName, "YukaBlockLocSideD");
        }
        break;
    case 0xF:
        if (m_rotFlg == 0) {
            strcpy(m_ctrlName, "YukaBlockLocSideB");
        } else {
            strcpy(m_ctrlName, "YukaBlockLocSideE");
        }
        break;
    case 0x1A:
        if (m_rotFlg == 0) {
            strcpy(m_ctrlName, "YukaBlockLocSideC");
        } else {
            strcpy(m_ctrlName, "YukaBlockLocSideF");
        }
        break;
    }
    u32 i;
    u8 ctrl = m_ctrl;
    for (i = 0; i != ctrl; i++) {
        char name[0x80];
        u32 no = i + 1;
        switch (m_ctrl) {
        case 0x15:
            sprintf(name, "%s%.02d", m_ctrlName, no);
            break;
        case 0xF:
        case 0x1A:
        case 0x1B:
            sprintf(name, "%s%d", m_ctrlName, no);


            break;
        default:
            strcpy(name, "");
            break;
        }
        getNodeIndex(&m_node[i], 0, name);
    }
    return result;
}

void grFamicomYuka::drawProc(nw4r::g3d::ScnProc* proc, bool opa) {
    if (proc != NULL && opa) {
        void* data = proc->GetUserData();
        grFamicomYuka* yuka = static_cast<grFamicomYuka*>(data);
        if (yuka != NULL) {
            gfCameraManager::getManager()->m_cameras[0].setGX();
            if (yuka->isValidResTex() == true) {
                gfDrawSetVtxPosColorTexPrimEnvironment();
                nw4r::g3d::ResTex tex = yuka->getResTex("yukaBlock");
                GXTexObj texObj;
                fn_8001AA88(&texObj, &tex);
                GXInitTexObjWrapMode(&texObj, GX_CLAMP, GX_CLAMP);
                GXLoadTexObj(&texObj, GX_TEXMAP0);
            } else {
                gfDrawSetVtxPosColorPrimEnvironment();
            }
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetZMode(1, GX_LEQUAL, 1);
            grFamicomYukaVtx* vtx = yuka->getYukaData(0);
            if (vtx != NULL) {
                float width = yuka->getLongBlock();
                float height = yuka->getHeightBlock();
                u32 i = 0;
                u32 count = yuka->getCtrl();
                for (; i != count; i++) {
                    Vec3f p0;
                    Vec3f p1;
                    grFamicomYukaVtx* corner = &vtx[i];
                    // MATCH-ONLY: the original tests the address of the vector before it writes the sum.
                    Vec3f* out = &p0;
                    if (out != NULL) {
                        Vec3f sum;
                        Vec3fAdd(&sum, &corner->m_pos, &corner->m_offset);
                        *out = sum;
                    }
                    Vec3f* out1 = &p1;
                    corner = &vtx[i + 1];
                    if (out1 != NULL) {
                        Vec3f sum;
                        Vec3fAdd(&sum, &corner->m_pos, &corner->m_offset);
                        *out1 = sum;
                    }
                    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
                    drawProcYuka(width, height, &p0, &p1, 0);
                    famicomTexCoord(0.998f, 0.755f);
                    drawProcYuka(width, height, &p0, &p1, 1);
                    famicomTexCoord(0.998f, 0.495f);
                    drawProcYuka(width, height, &p0, &p1, 2);
                    famicomTexCoord(0.004f, 0.755f);
                    drawProcYuka(width, height, &p0, &p1, 3);
                    famicomTexCoord(0.004f, 0.495f);
                    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
                    drawProcYuka(width, height, &p0, &p1, 6);
                    famicomTexCoord(0.004f, 0.755f);
                    drawProcYuka(width, height, &p0, &p1, 7);
                    famicomTexCoord(0.004f, 0.495f);
                    drawProcYuka(width, height, &p0, &p1, 4);
                    famicomTexCoord(0.998f, 0.755f);
                    drawProcYuka(width, height, &p0, &p1, 5);
                    famicomTexCoord(0.998f, 0.495f);
                    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 8);
                    drawProcYuka(width, height, &p0, &p1, 2);
                    famicomTexCoord(0.019f, 0.013999999f);
                    drawProcYuka(width, height, &p0, &p1, 3);
                    famicomTexCoord(0.534f, 0.013999999f);
                    drawProcYuka(width, height, &p0, &p1, 8);
                    famicomTexCoord(0.269f, 0.21499997f);
                    drawProcYuka(width, height, &p0, &p1, 2);
                    famicomTexCoord(0.019f, 0.013999999f);
                    drawProcYuka(width, height, &p0, &p1, 6);
                    famicomTexCoord(0.019f, 0.421f);
                    drawProcYuka(width, height, &p0, &p1, 8);
                    famicomTexCoord(0.269f, 0.21499997f);
                    drawProcYuka(width, height, &p0, &p1, 7);
                    famicomTexCoord(0.534f, 0.421f);
                    drawProcYuka(width, height, &p0, &p1, 3);
                    famicomTexCoord(0.534f, 0.013999999f);
                    if (i == 0) {
                        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
                        drawProcYuka(width, height, &p0, &p1, 6);
                        famicomTexCoord(0.0f, 0.996f);
                        drawProcYuka(width, height, &p0, &p1, 4);
                        famicomTexCoord(0.998f, 0.996f);
                        drawProcYuka(width, height, &p0, &p1, 2);
                        famicomTexCoord(0.0f, 0.752f);
                        drawProcYuka(width, height, &p0, &p1, 0);
                        famicomTexCoord(0.998f, 0.752f);
                    } else if (i == count - 1) {
                        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT1, 4);
                        drawProcYuka(width, height, &p0, &p1, 3);
                        famicomTexCoord(0.0f, 0.752f);
                        drawProcYuka(width, height, &p0, &p1, 1);
                        famicomTexCoord(0.998f, 0.752f);
                        drawProcYuka(width, height, &p0, &p1, 7);
                        famicomTexCoord(0.0f, 0.996f);
                        drawProcYuka(width, height, &p0, &p1, 5);
                        famicomTexCoord(0.998f, 0.996f);
                    }
                }
            }
        }
    }
}

bool grFamicomYuka::isValidResTex() {
    bool result;
    if (m_resFile.ptr() != NULL && m_resFile.HasResTex()) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

// Writes one vertex of a block: the corners 0 - 7 are the corners of the box of the block (the first four are at the top,
// the other four are lower by the height), the corner 8 is a point on the front of the block.
void grFamicomYuka::drawProcYuka(float width, float height, Vec3f* pos0, Vec3f* pos1, int corner) {
    switch (corner) {
    case 0:
        GXPosition3f32(pos0->m_x, pos0->m_y, pos0->m_z - width * 0.5f);
        break;
    case 1:
        GXPosition3f32(pos1->m_x, pos1->m_y, pos1->m_z - width * 0.5f);
        break;
    case 2:
        GXPosition3f32(pos0->m_x, pos0->m_y, pos0->m_z + width * 0.5f);
        break;
    case 3:
        GXPosition3f32(pos1->m_x, pos1->m_y, pos1->m_z + width * 0.5f);
        break;
    case 4:
        GXPosition3f32(pos0->m_x, pos0->m_y - height, pos0->m_z - width * 0.5f);
        break;
    case 5:
        GXPosition3f32(pos1->m_x, pos1->m_y - height, pos1->m_z - width * 0.5f);
        break;
    case 6:
        GXPosition3f32(pos0->m_x, pos0->m_y - height, pos0->m_z + width * 0.5f);
        break;
    case 7:
        GXPosition3f32(pos1->m_x, pos1->m_y - height, pos1->m_z + width * 0.5f);
        break;
    case 8: {
        Vec3f dir;
        dir = *pos1 - *pos0;
        float len = dir.length();
        float half = 0.5f * len;
        dir.normalize();
        dir.scale(half);
        dir = *pos0 + dir;
        dir.m_y = dir.m_y - height * 0.5f;
        dir.m_z = 0.0f;
        GXPosition3f32(dir.m_x, dir.m_y, dir.m_z + width * 0.525f);
        break;
    }
    }
    GXColor1u32(0xFFFFFFFF);
}

void grFamicomYuka::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateVtx(deltaFrame);
        updateYukaData(deltaFrame);
        updateColl(deltaFrame);
        updateActor(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The line of the collision follows the corners of the floor. The first and the last corner of the floor stick out
// (100 units to the side) depending on which floor it is.
void grFamicomYuka::updateColl(float deltaFrame) {
    if (m_collision != NULL) {
        grCollisionJoint* joint = m_collision->getJoint(0);
        if (joint != NULL) {
            grCollData::VtxData* vtx = joint->m_vtxDatas;
            if (vtx != NULL) {
                joint->m_0x49 = 3;
                grCollisionLine* line = joint->getLine(m_ctrl);
                if (line != NULL) {
                    line->m_noAttach = true;
                }
                line = joint->getLine(m_ctrl + 2);
                if (line != NULL) {
                    line->m_noAttach = true;
                }
                int count = m_ctrl + 3;
                for (int i = 0; i != count; i++) {
                    int index;
                    if (i == m_ctrl + 2) {
                        index = (m_ctrl + 1) * 2 - 1;
                    } else {
                        index = i;
                    }
                    Vec3f pos;
                    grFamicomYukaVtx* corner = &m_vtx[index];
                    // MATCH-ONLY: the original tests the address of the vector before it writes the sum.
                    Vec3f* out = &pos;
                    if (out != NULL) {
                        Vec3f sum;
                        Vec3fAdd(&sum, &corner->m_pos, &corner->m_offset);
                        *out = sum;
                    }
                    switch (m_type) {
                    case 1:
                    case 3:
                    case 5:
                        if (i == 0) {
                            pos.m_x -= 100.0f;
                        }
                        break;
                    case 2:
                    case 4:
                    case 6:
                        if (i == m_ctrl) {
                            pos.m_x += 100.0f;
                        }
                        break;
                    }
                    vtx->m_pos.m_x = pos.m_x;
                    vtx->m_pos.m_y = pos.m_y;
                    vtx++;
                }
            }
        }
    }
}

void grFamicomYuka::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            grNodeCallbackData* data;
            Vec3f* posWork = m_posWork;
            if (posWork != NULL) {
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = posWork->m_x;
                data->m_pos.m_y = posWork->m_y;
                data->m_pos.m_z = posWork->m_z;
            }
            m_snd.setPos(m_posWork);
        }
    }
}

// The corners of the blocks: the top row follows the nodes of the blocks, the bottom row is below it.
void grFamicomYuka::updateVtx(float deltaFrame) {
    int ctrl = m_ctrl;
    float half = 0.5f;
    int i = 0;
    int j = (ctrl + 1) * 2 - 1;
    for (; i != ctrl; i++) {
        Vec3f pos;
        getNodePosition(&pos, 0, m_node[i]);
        m_vtx[i].m_pos.set(pos.m_x - half * m_width, pos.m_y + half * m_height, pos.m_z);
        m_vtx[j].m_pos.set(pos.m_x - half * m_width, pos.m_y - half * m_height, pos.m_z);
        if (i == ctrl - 1) {
            m_vtx[i + 1].m_pos.set(pos.m_x + half * m_width, pos.m_y + half * m_height, pos.m_z);
            m_vtx[j - 1].m_pos.set(pos.m_x + half * m_width, pos.m_y - half * m_height, pos.m_z);
        }
        j--;
    }
}

// A corner that was bumped from below is pushed up (5 units) and comes back down in 15 frames.
void grFamicomYuka::updateYukaData(float deltaFrame) {
    u32 count = m_ctrl + 1;
    grFamicomYukaVtx* vtx = m_vtx;
    for (; count != 0; count--, vtx++) {
        vtx->m_timer = vtx->m_timer - deltaFrame;
        if (vtx->m_timer < 0.0f) {
            vtx->m_timer = 0.0f;
        }
        switch (vtx->m_active) {
        case 0:
            break;        case 1: {
            float rate = 1.0f - vtx->m_timer / 15.0f;
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (rate > 1.0f) {
                rate = 1.0f;
            }

            vtx->m_offset.m_y = 5.0f - rate * 5.0f;
            if (vtx->m_offset.m_y < 0.0f) {
                vtx->m_offset.m_y = 0.0f;
            }
            if (vtx->m_timer == 0.0f) {
                vtx->m_offset.m_y = 0.0f;
                vtx->m_active = 0;
            }
            break;
        }
        }
    }
}

// The fighters that stood on the floor are forgotten after a few frames.
void grFamicomYuka::updateActor(float deltaFrame) {
    u32 index = 0;
    u32 count = m_actors.GetSize();
    while (index != count) {
        grFamicomYukaActor* actor = getActor1(&m_actors, index);
        if (actor != NULL) {
            actor->m_life--;
            if (actor->m_life < 0) {

                actor->m_life = 0;
            }
            if (actor->m_life == 0) {
                clearActor(&m_actors, index);
                count = count - 1;
                if (count < index) {
                    count = index;
                }
                continue;
            }
        }
        index++;
    }
}

// The floor is drawn by the ground itself: a scene object whose draw function (drawProc) draws all the blocks.
void grFamicomYuka::startup(gfArchive* archive, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(archive, unk1, static_cast<gfSceneRoot::LayerType>(0));
    m_resFile = nw4r::g3d::ResFile(archive->getData(Data_Type_Tex, 0, 0xFFFE));
    u32 size;
    m_scnProc = nw4r::g3d::ScnProc::Construct(gfHeapManager::getMEMAllocator(Heaps::StageInstance), &size, drawProc, true, false);
    if (m_scnProc != NULL) {
        m_scnProc->SetUserData(this);
        g_gfSceneRoot->add(static_cast<gfSceneRoot::LayerType>(0), reinterpret_cast<nw4r::g3d::ScnMdl*>(m_scnProc));
    }
}

// A fighter bumps into the floor from below: the nearest corner is pushed up, the fighter is remembered, the stage gets
// told about it, and the enemies standing on that part of the floor are flipped (their hit direction is set).
void grFamicomYuka::receiveCollMsg_Heading(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, reinterpret_cast<CollCategoryFlag*>(&sOwnerFlags)) &&
        collStatus->m_unk9 == 2) {
        Vec3f hit;
        if (collStatus->m_currentCollShape->getType() == 2) {
            clRhombus2D shape;
            collStatus->getShape(&shape);
            hit.set(shape.m_upPos.m_x, shape.m_upPos.m_y, 0.0f);
        } else {
            Vec2f contact;
            collStatus->getPos(&contact);
            hit.set(contact.m_x, contact.m_y, 0.0f);
        }
        float nearestDistance;
        u8 i;
        u8 ctrl;
        u8 nearest;
        nearest = 0xFA;
        nearestDistance = 99999.0f;
        ctrl = m_ctrl;
        for (i = 0; i != ctrl; i++) {
            Vec3f nodePos;
            getNodePosition(&nodePos, 0, m_node[i]);
            Vec3f diff;
            diff = nodePos - hit;
            float distance = diff.length();
            if (nearestDistance > distance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        if (nearest != 0xFA) {
            grFamicomYukaActor* actor = getActor(&m_actors, collStatus);
            if (actor != NULL) {
                actor->m_life = 2;
            } else {
                m_vtx[nearest].m_offset.m_y = 5.0f;
                m_vtx[nearest].m_active = 1;
                m_vtx[nearest].m_timer = 15.0f;
                m_vtx[nearest + 1].m_offset.m_y = 5.0f;
                m_vtx[nearest + 1].m_active = 1;
                m_vtx[nearest + 1].m_timer = 15.0f;
                actor = new (Heaps::StageInstance) grFamicomYukaActor;
                if (actor != NULL) {
                    actor->m_status = collStatus;
                    actor->m_life = 2;
                    m_actors.PushBack(actor);
                    m_snd.playSE(static_cast<SndID>(0x1CE4), 0, 0, -1);
                    stFamicomYukaToss* toss = m_tossData;
                    toss->m_x = m_vtx[nearest].m_pos.m_x;
                    toss->m_y = m_vtx[nearest].m_pos.m_y;
                    toss->m_z = m_vtx[nearest].m_pos.m_z;
                    m_tossData->m_x += 3.0f;
                    m_tossData->m_value = collStatus->m_taskId;
                    m_tossData->m_state = 0;
                    stFamicomData* data = static_cast<stFamicomData*>(getStageData());
                    if (data != NULL) {
                        u8 i = 0;
                        u8 enemyMax = data->m_enemyMax;
                        for (; i != enemyMax; i++) {
                            stFamicomEnemyData* enemy = &m_enemyDataWork[i];
                            if (enemy->m_state != 0xD) {
                                if (enemy->m_pos.m_x > hit.m_x - 10.0f && enemy->m_pos.m_x < hit.m_x + 10.0f && enemy->m_pos.m_y > hit.m_y &&
                                    enemy->m_pos.m_y < hit.m_y + 20.0f && enemy->m_grounded == 1) {
                                    float rate = (enemy->m_pos.m_x - (hit.m_x - 10.0f)) / 20.0f;
                                    rate = famicomClamp(rate, 0.0f, 1.0f);
                                    enemy->m_hitDir = 1.0f - rate;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void grFamicomYuka::setCtrlName(const char* name) {
    if (name != NULL) {
        strcpy(m_ctrlName, "");
        strncpy(m_ctrlName, name, 0x7F);
    }
}

bool grFamicomYuka::isActorAlready(nw4r::ut::LinkList<grFamicomYukaActor, 0>* list, grCollStatus* status) {
    return getActor(list, status) != NULL;
}

void grFamicomYuka::clearActor(nw4r::ut::LinkList<grFamicomYukaActor, 0>* list, int index) {
    if (list != NULL) {
        grFamicomYukaActor* actor = getActor1(&m_actors, index);
        if (actor != NULL) {
            list->Erase(actor);
            delete actor;
        }
    }
}

void grFamicomYuka::clearActorAll(
nw4r::ut::LinkList<grFamicomYukaActor, 0>* list) {
    if (list != NULL) {
        u32 i;
        u32 count = list->GetSize();
        for (i = 0; i != count; i++) {
            grFamicomYukaActor* actor = &list->GetFront();
            list->Erase(list->GetBeginIter());
            delete actor;
        }
    }
}

grFamicomYukaActor* grFamicomYuka::getActor(nw4r::ut::LinkList<grFamicomYukaActor, 0>* list, grCollStatus* status) {
    if (list == NULL) {
        return NULL;
    }
    if (status == NULL) {
        return NULL;
    }
    u32 count = list->GetSize();
    grFamicomYukaActor* actor = &list->GetFront();
    for (u32 i = 0; i != count; i++) {
        if (actor->m_status == status) {
            return actor;
        }
        actor = static_cast<grFamicomYukaActor*>(actor->GetNext());
    }
    return NULL;
}

grFamicomYukaActor* grFamicomYuka::getActor1(nw4r::ut::LinkList<grFamicomYukaActor, 0>* list, int index) {
    if (list == NULL) {
        return NULL;
    }
    u32 count = list->GetSize();
    grFamicomYukaActor* actor = &list->GetFront();
    for (u32 i = 0; i != count; i++) {
        if (i == index) {

            return actor;
        }
        actor = static_cast<grFamicomYukaActor*>(actor->GetNext());
    }
    return NULL;

}

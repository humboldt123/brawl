#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS // BYTES: the paired-single subtract and sum of setCtrlPosSideRate take fresh registers
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER

#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <mt/mt_spline.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_triangular.h>
#include <nw4r/math/math_types.h>
#include <snd/snd_system.h>
#include <string.h>
#include <yk/yk_no_hit_normal.h>
#include <yk/yk_normal.h>

#include <st_kart/gr_kart.h>

void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl*, u32, const Matrix*);

// The distance between two points: the length of a - b (the difference is a local of the inline function).
static inline float grKartVecDistance(Vec3f& a, Vec3f& b) {
    Vec3f diff;
    Vec3fSub(&diff, &a, &b);
    return grKartVecLength(diff);
}

// The clamp of the original (two fsel, like clampf of the other modules), inline in this unit.
static inline float grKartClamp(float value, float low, float high) {
    value = nw4r::math::FSelect(value - low, value, low);
    return nw4r::math::FSelect(value - high, high, value);
}

// HYPOTHESIS: inline helpers of the original (a tolerance test of the components of a vector).
static inline bool grKartIsSmall(float value) {
    bool small = false;
    double absolute = fabs(value);
    float magnitude = absolute;
    if (magnitude < 0.00001f) {
        small = true;
    }
    return small;
}

static inline bool grKartIsZero(const Vec3f& v) {
    bool zero = false;
    if (grKartIsSmall(v.m_x) && grKartIsSmall(v.m_y) && grKartIsSmall(v.m_z)) {
        zero = true;
    }
    return zero;
}

// MATCH-ONLY: the members of grFixedPathCollection are private
struct grKartPathView {
    u32 m_count;
    grFixedPath* m_paths;
};

void grKartKartScnObjCallBack::SetCallBackCondition(nw4r::g3d::ScnObj* object) {
    ScnObj_EnableCallbackTiming(object, 1);
    ScnObj_EnableCallbackExecOp(object, 2);
}

// The matrix of the node (the kart) is moved to the origin, turned around X and Z (the rotation is in degrees), made a bit
// bigger and moved back.
void grKartKartScnObjCallBack::ExecCallback_CALC_WORLD(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* object, u32 param, void* info) {
    // MATCH-ONLY: puts the zero first in the literal pool of the unit (the original refers to it before any other constant).
    float unused = 0.0f;
    if (object != NULL) {
        switch (timing) {
        case 1: {
            break;
        }
        case 2: {
            nw4r::math::VEC3 trans;
            nw4r::math::VEC3 scale;
            scale.z = 1.1f;
            scale.y = 1.1f;
            scale.x = 1.1f;
            nw4r::math::MTX34 local;
            nw4r::math::MTX34 rot;
            nw4r::g3d::ScnMdl* mdl = static_cast<nw4r::g3d::ScnMdl*>(object);
            mdl->GetMtx(nw4r::g3d::ScnObj::MTX_WORLD, &local);
            trans.x = -m_pos.m_x;
            trans.y = -m_pos.m_y;
            trans.z = -m_pos.m_z;
            PSMTXTransApply(local, local, trans.x, trans.y, trans.z);
            nw4r::math::MTX34RotXYZDeg(&rot, m_rot.m_x, 0.0f, m_rot.m_z);
            PSMTXScaleApply(rot, rot, scale.x, scale.y, scale.z);
            PSMTXConcat(rot, local, local);
            trans.x = m_pos.m_x;
            trans.y = m_pos.m_y;
            trans.z = m_pos.m_z;
            PSMTXTransApply(local, local, trans.x, trans.y, trans.z);
            ScnMdl_SetNodeMtx(mdl, 1, reinterpret_cast<Matrix*>(&local));
            break;
        }
        case 4: {
            break;
        }
        }
    }
}

grKartKart* grKartKart::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grKartKart* ground = new (Heaps::StageInstance) grKartKart(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grKartKart::grKartKart(const char* taskName) : grKart(taskName) {
    memset(&unk174, 0, sizeof(unk174));
    m_path = NULL;
    unk180 = 0.0f;
    m_team = 0;
    memset(m_ctrl[0], 0, sizeof(m_ctrl[0]));
    memset(m_ctrl[1], 0, sizeof(m_ctrl[1]));
    memset(m_ctrl[2], 0, sizeof(m_ctrl[2]));
    memset(m_ctrl[3], 0, sizeof(m_ctrl[3]));
    m_limit = NULL;
    m_speed = 2.5f;
    m_kart = NULL;
    m_curveRatio = 0.0f;
    m_aiTimer = 0.0f;
    m_aiSideDist = randf() * 200.0f + 50.0f;
    m_aiSideRate = randf() * 0.45f + 0.15f;
    m_aiState = 0;
    m_seIdMain = -1;
    m_seIdJump = -1;
    m_seIdPass = -1;
    m_seIdDoppler = -1;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

// TODO: clean up: ScnObj::SetScnObjCallback is missing from the nw4r headers (the callback pointer is at 0xD4).
static inline void grKartSetScnObjCallback(nw4r::g3d::ScnObj* object, nw4r::g3d::IScnObjCallback* callback) {
    *reinterpret_cast<nw4r::g3d::IScnObjCallback**>(reinterpret_cast<u8*>(object) + 0xD4) = callback;
}

grKartKart::~grKartKart() {
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[m_unk1];
    if (scnMdl != NULL) {
        grKartSetScnObjCallback(scnMdl, NULL);
    }
}


void grKartKart::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    m_hasUpdatedG3dCalcWorld = false;
    if (m_isUpdate) {
        updateMove(deltaFrame);
        updateSE(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// Drives the kart along the curves of the path. It comes in when its state is 0, drives (1 = flat, 2 = up, 3 = down) and is
// thrown to the side when it is hit (5 / 6), until it leaves the picture and waits to come back (state 7 of the kart).
void grKartKart::updateMove(float deltaFrame) {
    u32 pointNum;
    stKartData* param = static_cast<stKartData*>(getStageData());
    if (param == NULL) {
        return;
    }
    stKartState* kart = &m_kart[m_team];
    grKartPathView* pathView = reinterpret_cast<grKartPathView*>(getPathHeader());
    if (pathView == NULL) {
        return;
    }
    if (pathView->m_paths == NULL) {
        return;
    }
    pointNum = pathView->m_paths[0].m_offsetToNextEntry;
    m_timer -= deltaFrame;
    if (m_timer < 0.0f) {
        m_timer = 0.0f;
    }

    switch (kart->m_state) {
    case 5:
        if (kart->m_seId == -1) {
            kart->m_seId = m_snd.playSE(snd_se_stage_Kart_spin, 0, 0, -1);
        }
        m_state = 3;
        break;
    case 6:
        if (kart->m_seId == -1) {
            kart->m_seId = m_snd.playSE(snd_se_stage_Kart_spin, 0, 0, -1);
        }
        m_state = 4;
        break;
    case 4:
        m_speed -= param->unk04;
        m_snd.playSE(snd_se_stage_Kart_damage, 0, 0, -1);
        break;
    }

    switch (m_state) {
    case 0:
        // starts: somewhere in the second half of the path
        kart->m_life = param->unk1C;
        kart->m_side = randf() * 0.6f + 0.2f;
        kart->m_rate = 0.0f;
        kart->m_point = (u32)((float)pointNum * 0.65f + randf() * 3.0f);
        kart->m_pathKind = 3;
        kart->m_seId = -1;
        if (!setCtrlPos(1, kart->m_point, m_ctrl[0])) {
            return;
        }
        if (!setCtrlPos(2, kart->m_point, m_ctrl[1])) {
            return;
        }
        if (!setCtrlPos(3, kart->m_point, m_ctrl[2])) {
            return;
        }
        if (kart->m_pathKind != 8 && !setCtrlPos(kart->m_pathKind, kart->m_point, m_ctrl[3])) {
            return;
        }
        m_state = 1;
    case 1:
        kart->m_state = 1;
        m_state = 2;
    case 2: {
        Vec3f dirs[2];
        Vec3f startPos;
        startPos = kart->m_pos;
        float traveled = 0.0f;
        updateMoveSpeed(deltaFrame);
        do {
            Vec3f prevPos;
            prevPos = kart->m_pos;
            Vec3f p0(0.0f, 0.0f, 0.0f);
            Vec3f p1(0.0f, 0.0f, 0.0f);
            Vec3f p2(0.0f, 0.0f, 0.0f);
            Vec3f p3(0.0f, 0.0f, 0.0f);
            mtBezierCurve(kart->m_rate, m_ctrl[0], &p0);
            mtBezierCurve(kart->m_rate, m_ctrl[1], &p1);
            mtBezierCurve(kart->m_rate, m_ctrl[2], &p2);
            if (kart->m_pathKind != 8) {
                mtBezierCurve(kart->m_rate, m_ctrl[3], &p3);
            }
            m_curveRatio = grKartVecDistance(p2, p0) / grKartVecDistance(p1, p0);
            Vec3f dir;
            dir = p1 - p0;
            float offset = kart->m_side * grKartVecLength(dir);
            dir.normalize();
            dir.m_x *= offset;
            dir.m_y *= offset;
            dir.m_z *= offset;
            kart->m_pos = p0 + dir;
            if (kart->m_pathKind != 8 && kart->m_point > 0x1E && kart->m_point < 0x37) {
                if (kart->m_pos.m_y < p3.m_y) {
                    kart->m_state = 2;
                } else if (kart->m_pos.m_y > p3.m_y) {
                    kart->m_state = 3;
                }
                kart->m_pos.m_y = p3.m_y;
            } else {
                kart->m_state = 1;
            }
            float length = 0.5f * (grKartVecDistance(m_ctrl[0][3], m_ctrl[0][0]) + grKartVecDistance(m_ctrl[1][3], m_ctrl[1][0]));
            float speed = 1.0f / length;
            kart->m_rate = kart->m_rate + speed * deltaFrame;
            if (kart->m_rate >= 1.0f) {
                kart->m_rate -= 1.0f;
                if (++kart->m_point > pointNum - 1) {
                    kart->m_point = 0;
                    if (randf() < 0.5f) {
                        selectJumpPath();
                    } else {
                        kart->m_pathKind = 8;
                    }
                    kart->m_lap++;
                }
                if (!setCtrlPos(1, kart->m_point, m_ctrl[0])) {
                    return;
                }
                if (!setCtrlPos(2, kart->m_point, m_ctrl[1])) {
                    return;
                }
                if (!setCtrlPos(3, kart->m_point, m_ctrl[2])) {
                    return;
                }
                if (kart->m_pathKind != 8 && !setCtrlPos(kart->m_pathKind, kart->m_point, m_ctrl[3])) {
                    return;
                }
                switch (kart->m_state) {
                case 2:
                case 3:
                    // the lanes follow the height of the slope
                    m_ctrl[1][0].m_y = m_ctrl[3][0].m_y;
                    m_ctrl[0][0].m_y = m_ctrl[3][0].m_y;
                    m_ctrl[1][1].m_y = m_ctrl[3][1].m_y;
                    m_ctrl[0][1].m_y = m_ctrl[3][1].m_y;
                    m_ctrl[1][2].m_y = m_ctrl[3][2].m_y;
                    m_ctrl[0][2].m_y = m_ctrl[3][2].m_y;
                    m_ctrl[1][3].m_y = m_ctrl[3][3].m_y;
                    m_ctrl[0][3].m_y = m_ctrl[3][3].m_y;
                    break;
                }
            }
            traveled += grKartVecDistance(kart->m_pos, prevPos);
            if (traveled >= m_speed * deltaFrame) {
                break;
            }
        } while (deltaFrame != 0.0f);

        if (deltaFrame != 0.0f) {
            bool moved = false;
            if (startPos.m_x != kart->m_pos.m_x || startPos.m_y != kart->m_pos.m_y || startPos.m_z != kart->m_pos.m_z) {
                moved = true;
            }
            if (moved) {
                dirs[0] = kart->m_pos - startPos;
                dirs[0].normalize();
                float z = dirs[0].m_z;
                kart->m_rotY = 1.40625f * nw4r::math::Atan2FIdx(dirs[0].m_x, z);
            }
            dirs[0] = m_ctrl[0][3] - kart->m_pos;
            dirs[1] = m_ctrl[1][3] - kart->m_pos;
            dirs[0].normalize();
            dirs[1].normalize();
            Vec3f up;
            up.m_x = dirs[0].m_y * dirs[1].m_z - dirs[0].m_z * dirs[1].m_y;
            up.m_y = dirs[0].m_z * dirs[1].m_x - dirs[0].m_x * dirs[1].m_z;
            up.m_z = dirs[0].m_x * dirs[1].m_y - dirs[0].m_y * dirs[1].m_x;
            kart->m_rotX = 1.40625f * nw4r::math::Atan2FIdx(up.m_z, up.m_y);
            float tilt = 1.40625f * nw4r::math::Atan2FIdx(up.m_y, up.m_x) - 90.0f;
            // MATCH-ONLY: the original evaluates the curve of the height once more and does not use the result
            Vec3f unused(0.0f, 0.0f, 0.0f);
            mtBezierCurve(kart->m_rate, m_ctrl[3], &unused);
            switch (kart->m_state) {
            case 1:
                kart->m_rotZ = tilt;
                break;
            case 2:
                kart->m_rotZ = kart->m_rotZ + deltaFrame * (0.125f * (tilt - kart->m_rotZ));
                break;
            case 3:
                kart->m_rotZ = kart->m_rotZ + deltaFrame * (0.05f * (tilt - kart->m_rotZ));
                break;
            }
            updateMoveSide(deltaFrame);
            updateAI(deltaFrame);
        }
        break;
    }
    case 3:
        // thrown to the left
        kart->m_pos.m_x -= 0.5f * param->unk08;
        kart->m_rotY += 15.0f;
        if (kart->m_rotY > 360.0f) {
            kart->m_rotY -= 360.0f;
        }
        if (kart->m_pos.m_x < m_limit[0].m_x) {
            setVisibility(0);
            kart->m_state = 7;
            if (m_seIdMain != -1) {
                m_snd.stopSE(m_seIdMain, 0);
            }
            m_seIdMain = -1;
            m_timer = param->unk20;
            m_state = 5;
        }
        break;
    case 4:
        // thrown to the right
        kart->m_pos.m_x += 0.5f * param->unk08;
        kart->m_rotY -= 15.0f;
        if (kart->m_rotY < -360.0f) {
            kart->m_rotY += 360.0f;
        }
        if (kart->m_pos.m_x > m_limit[1].m_x) {
            setVisibility(0);
            kart->m_state = 7;
            if (m_seIdMain != -1) {
                m_snd.stopSE(m_seIdMain, 0);
            }
            m_seIdMain = -1;
            m_timer = param->unk20;
            m_state = 5;
        }
        break;
    case 5:
        // out of the picture: waits and comes back behind the kart that is the furthest behind among the ones that drive
        if (m_timer == 0.0f) {
            u8 best = 0x80;
            u8 bestRank = 0;
            u8 i = 0;
            u8 num = param->m_kartNum;
            for (; i != num; i++) {
                if (i != m_team) {
                    stKartState* other = &m_kart[i];
                    if (other->m_state == 1 && other->m_rank > bestRank) {
                        bestRank = other->m_rank;
                        best = i;
                    }
                }
            }
            if (best == 0x80) {
                setVisibility(1);
                m_state = 0;
            } else {
                u32 point = m_kart[best].m_point;
                if (point > 0x1E && point < 0x37) {
                    m_timer = param->unk28;
                } else {
                    setVisibility(1);
                    kart->m_life = param->unk1C;
                    kart->m_lap = m_kart[best].m_lap;
                    kart->m_side = randf() * 0.6f + 0.2f;
                    kart->m_rate = 0.0f;
                    kart->m_point = m_kart[best].m_point;
                    kart->m_seId = -1;
                    if (setCtrlPos(1, kart->m_point, m_ctrl[0]) && setCtrlPos(2, kart->m_point, m_ctrl[1]) &&
                        setCtrlPos(3, kart->m_point, m_ctrl[2])) {
                        m_state = 1;
                    }
                }
            }
        }
        break;
    }
}

grFixedPathCollection* grKartKart::getPathHeader() {
    return m_path;
}

// Karts that are behind (by rank) are faster; one that was hit is slowed down.
void grKartKart::updateMoveSpeed(float deltaFrame) {
    stKartData* param = static_cast<stKartData*>(getStageData());
    if (param != NULL) {
        float accel = param->unk00 * deltaFrame;
        float maxSpeed = param->unk08;
        stKartState* kart = &m_kart[m_team];
        switch (kart->m_state) {
        case 1:
            if ((float)kart->m_rank > (float)param->m_kartNum * 0.85f) {
                accel = accel * param->unk14;
                maxSpeed = maxSpeed * param->unk14;
            }
            m_speed = m_speed + accel * deltaFrame;
            if (m_speed > maxSpeed) {
                m_speed = maxSpeed;
            }
            break;
        case 2:
        case 3:
            m_speed = m_speed + accel * deltaFrame;
            if (m_speed > maxSpeed) {
                m_speed = maxSpeed;
            }
            break;
        }
    }
}

// The kart moves between the left and the right edge of the road by itself (m_aiState says where it wants to be), keeps away
// from the other karts and is slowed down when it is close to one.
void grKartKart::updateMoveSide(float deltaFrame) {
    stKartState* kart = &m_kart[m_team];
    u32 point = getCtrlDistance(m_aiSideDist, 3, kart->m_point);
    Vec3f path[4];
    if (setCtrlPos(1, point, path)) {
        Vec3f toStart;
        toStart = path[0] - kart->m_pos;
        Vec3f toEnd;
        toEnd = path[3] - kart->m_pos;
        toStart.normalize();
        toEnd.normalize();
        float z = toStart.m_z;
        float angleStart = 1.40625f * nw4r::math::Atan2FIdx(toStart.m_x, z);
        if (angleStart < 0.0f) {
            angleStart += 360.0f;
        }
        z = toEnd.m_z;
        float angleEnd = 1.40625f * nw4r::math::Atan2FIdx(toEnd.m_x, z);
        if (angleEnd < 0.0f) {
            angleEnd += 360.0f;
        }
        if (angleStart > angleEnd) {
            switch (m_aiState) {
            case 1:
                kart->m_side = kart->m_side * (1.0f - 0.0035f * deltaFrame);
                break;
            case 2:
                kart->m_side = kart->m_side * (1.0f + 0.0035f * deltaFrame);
                break;
            }
        } else if (angleStart < angleEnd) {
            switch (m_aiState) {
            case 2:
                kart->m_side = kart->m_side * (1.0f - 0.0035f * deltaFrame);
                break;
            case 1:
                kart->m_side = kart->m_side * (1.0f + 0.0035f * deltaFrame);
                break;
            }
        }
        kart->m_side = kart->m_side + deltaFrame * (0.005f * m_aiSideRate * (m_curveRatio - kart->m_side));
        for (u8 i = 0; i != 8; i++) {
            if (i != m_team) {
                bool near = true;
                Vec3f diff;
                diff = m_kart[i].m_pos - kart->m_pos;
                if (!grKartIsZero(diff)) {
                    if (grKartVecLength(diff) > 10.0f) {
                        near = false;
                    }
                }
                if (near == true) {
                    float side = kart->m_side;
                    if (m_kart[i].m_side > side) {
                        if (0.85f == side) {
                            kart->m_side = side * (1.0f - 0.005f * deltaFrame);
                        } else if (0.15f == side) {
                            kart->m_side = side * (1.0f + 0.005f * deltaFrame);
                        } else {
                            kart->m_side = side * (1.0f - 0.005f * deltaFrame);
                        }
                    } else if (0.85f == side) {
                        kart->m_side = side * (1.0f - 0.005f * deltaFrame);
                    } else {
                        kart->m_side = side * (1.0f + 0.005f * deltaFrame);
                    }
                    m_speed = m_speed * (1.0f - 0.005f * deltaFrame);
                    break;
                }
            }
        }
        if (kart->m_side < 0.15f) {
            kart->m_side = 0.15f;
        }
        if (kart->m_side > 0.85f) {
            kart->m_side = 0.85f;
        }
    }
}

void grKartKart::updateSE(float deltaFrame) {
    stKartState* kart = &m_kart[m_team];
    m_snd.setPos(&kart->m_pos);
    if (m_seIdJump == -1) {
        if (kart->m_point == 0x28 && kart->m_pathKind != 8) {
            m_seIdJump = m_snd.playSE(snd_se_stage_Kart_jump_01, 0, 0, -1);
        }
    } else if (!g_sndSystem->isPlay(m_seIdJump)) {
        m_seIdJump = -1;
    }
    if (m_seIdPass == -1) {
        if (kart->m_point == 0x5A) {
            m_seIdPass = m_snd.playSE(randf() < 0.5f ? snd_se_stage_Kart_06 : snd_se_stage_Kart_07, 0, 0, -1);
        }
    } else if (!g_sndSystem->isPlay(m_seIdPass)) {
        m_seIdPass = -1;
    }
    if (m_seIdDoppler == -1) {
        if (kart->m_point == 0x62) {
            m_seIdDoppler = m_snd.playSE(randf() < 0.5f ? snd_se_stage_Kart_doppler_01 : snd_se_stage_Kart_doppler_02, 0, 0, -1);
        }
    } else if (!g_sndSystem->isPlay(m_seIdDoppler)) {
        m_seIdDoppler = -1;
    } else {
        // the pitch follows the distance of the kart (the doppler effect)
        float z = kart->m_pos.m_z;
        if (z > 0.0f) {
            float lo = 0.0f;
            float hi = 1.0f;
            float rate = z / 150.0f;
            float clamped = grKartClamp(rate, lo, hi);
            float cosine = nw4r::math::CosFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(clamped * 16384.0f))));
            g_sndSystem->setPitch(m_seIdDoppler, cosine * 0.5f + 0.5f);
        } else if (z > 300.0f) {
            m_snd.stopSE(m_seIdDoppler, 0);
            m_seIdDoppler = -1;
        }
    }
    if (m_seIdMain < 0) {
        m_seIdMain = m_snd.playSE(snd_se_stage_Kart_02, 0, 0, -1);
    }
}

// The AI of a kart: every now and then it picks where on the road it wants to be and how fast it gets there.
void grKartKart::updateAI(float deltaFrame) {
    stKartData* param = static_cast<stKartData*>(getStageData());
    if (param != NULL) {
        m_aiTimer = m_aiTimer - deltaFrame;
        if (m_aiTimer < 0.0f) {
            m_aiTimer = 0.0f;
        }
        if (m_aiTimer == 0.0f) {
            float chance = randf();
            switch (m_aiState) {
            case 0:
                if (chance < 0.5f) {
                    m_aiState = 1;
                } else {
                    m_aiState = 2;
                }
                break;
            case 1:
                if (chance < 0.3f) {
                    m_aiState = 2;
                } else {
                    m_aiState = 0;
                }
                break;
            case 2:
                if (chance < 0.3f) {
                    m_aiState = 1;
                } else {
                    m_aiState = 0;
                }
                break;
            default:
                if (chance < 0.35f) {
                    m_aiState = 1;
                } else if (chance < 0.7f) {
                    m_aiState = 2;
                } else {
                    m_aiState = 0;
                }
                break;
            }
            switch (m_aiState) {
            case 0:
                m_aiSideDist = randf() * 100.0f + 50.0f;
                m_aiSideRate = randf() * 0.6f;
                break;
            case 1:
                m_aiSideDist = randf() * 50.0f + 25.0f;
                m_aiSideRate = randf() * 0.5f + 0.2f;
                break;
            case 2:
                m_aiSideDist = randf() * 200.0f + 50.0f;
                m_aiSideRate = randf() * 0.3f + 0.1f;
                break;
            case 3:
                m_aiSideDist = randf() * 200.0f + 50.0f;
                m_aiSideRate = randf() * 0.4f + 0.3f;
                break;
            case 4:
                m_aiSideDist = randf() * 200.0f + 50.0f;
                m_aiSideRate = randf() * 0.1f + 0.1f;
                break;
            }
            m_aiTimer = param->unk2C;
        }
    }
}

// Puts the kart to its place with the callback of the model: the position and the rotation come from the state of the kart.
void grKartKart::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[m_unk1];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
                m_scnObjCallback.SetCallBackCondition(scnMdl);
                *reinterpret_cast<void**>(reinterpret_cast<u8*>(scnMdl) + 0xD4) = &m_scnObjCallback;
            }
            Matrix mtx;
            fn_8003F074(&mtx, m_kart[m_team].m_pos.m_x, m_kart[m_team].m_pos.m_y, m_kart[m_team].m_pos.m_z);
            float rot = m_kart[m_team].m_rotY;
            mtx.rotY(rot * (3.1415927f / 180.0f));


            calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = mtx;
            m_scnObjCallback.setPos(m_kart[m_team].m_pos.m_x, m_kart[m_team].m_pos.m_y, m_kart[m_team].m_pos.m_z);
            m_scnObjCallback.setRot(m_kart[m_team].m_rotX, 0.0f, m_kart[m_team].m_rotZ);
        }
    }
}

void grKartKartScnObjCallBack::setPos(float x, float y, float z) {
    m_pos.m_x = x;
    m_pos.m_y = y;
    m_pos.m_z = z;
}

void grKartKartScnObjCallBack::setRot(float x, float y, float z) {
    m_rot.m_x = x;
    m_rot.m_y = y;
    m_rot.m_z = z;
}

// The same lane as setCtrlPos, but at a distance (rate * length of the way between the lanes) from the first lane toward the
// second one.
bool grKartKart::setCtrlPosSideRate(float rate, u32 pathA, u32 pathB, u32 point, Vec3f* out) {
    Vec3f first[4];
    Vec3f second[4];
    if (!setCtrlPos(pathA, point, first)) {
        return false;
    }
    if (!setCtrlPos(pathB, point, second)) {
        return false;
    }
    for (u8 i = 0; i < 4; i++) {
        Vec3f diff;
        diff = second[i] - first[i];
        float distance = rate * grKartVecLength(diff);
        diff.normalize();
        diff.m_x *= distance;
        diff.m_y *= distance;
        diff.m_z *= distance;
        out[i] = first[i] + diff;
    }
    return true;
}

// Makes the four control points of a bezier curve from the points of the path (the curve from the point to the next one).
bool grKartKart::setCtrlPos(u32 pathNo, u32 point, Vec3f* out) {
    grKartPathView* pathView = reinterpret_cast<grKartPathView*>(getPathHeader());
    if (pathView == NULL) {
        return false;
    }
    if (pathNo >= pathView->m_count) {
        return false;
    }
    {
        grFixedPath* path = &pathView->m_paths[(u8)pathNo];
        if (path == NULL) {
            return false;
        }
        if (path->m_data == NULL) {
            return false;
        }
        u32 pointNum = path->m_offsetToNextEntry;
        int prev = static_cast<int>(point - 1) < 0 ? static_cast<int>(point - 1) + pointNum : static_cast<int>(point - 1);
        u32 cur = point;
        if (point > pointNum - 1) {
            cur = point - pointNum;
        }
        u32 next = point + 1;
        if (next > pointNum - 1) {
            next = next - pointNum;
        }
        u32 next2 = point + 2;
        if (next2 > pointNum - 1) {
            next2 = next2 - pointNum;
        }
        // MATCH-ONLY: a reference to the pointer in the path keeps this load apart from the one of the test above.
        Vec3f* const& points = reinterpret_cast<Vec3f* const&>(path->m_data);
        Vec3f p[4];
        p[0] = points[prev];
        p[1] = points[cur];
        p[2] = points[next];
        p[3] = points[next2];
        Vec3f dir;
        out[0] = p[1];
        dir = p[2] - p[0];
        float third = 0.33333334f * grKartVecDistance(p[2], p[1]);
        dir.normalize();
        dir.m_x *= third;
        dir.m_y *= third;
        dir.m_z *= third;
        out[1] = p[1] + dir;
        dir = p[1] - p[3];
        third = 0.33333334f * grKartVecDistance(p[1], p[2]);
        dir.normalize();
        dir.m_x *= third;
        dir.m_y *= third;
        dir.m_z *= third;
        out[2] = p[2] + dir;
        out[3] = p[2];
        return true;
    }
    return false;
}

// Walks along the path from the position of the kart until the given distance is covered and returns the point it ends in.
u32 grKartKart::getCtrlDistance(float distance, u32 pathNo, u32 point) {
    grKartPathView* pathView = reinterpret_cast<grKartPathView*>(getPathHeader());
    if (pathView == NULL) {
        return 0;
    }
    if (pathView->m_paths == NULL) {
        return 0;
    }
    u32 pointNum = pathView->m_paths[0].m_offsetToNextEntry;
    Vec3f ctrl[4];
    if (!setCtrlPos(pathNo, point, ctrl)) {
        return 0;
    }
    stKartState* kart = &m_kart[m_team];
    float traveled = 0.0f;
    float rate = kart->m_rate;
    Vec3f pos;
    pos = kart->m_pos;
    while (true) {
        Vec3f prev;
        prev = pos;
        pos.m_x = 0.0f;
        pos.m_y = 0.0f;
        pos.m_z = 0.0f;
        mtBezierCurve(rate, ctrl, &pos);
        traveled += grKartVecLength(pos - prev);
        if (traveled >= distance) {
            break;
        }
        rate += 1.0f / grKartVecLength(ctrl[3] - ctrl[0]);
        if (rate >= 1.0f) {
            rate -= 1.0f;
            if (++point > pointNum - 1) {
                point = 0;
            }
            if (!setCtrlPos(pathNo, point, ctrl)) {
                break;
            }
        }
    }
    return point;
}

void grKartKart::selectJumpPath() {
    m_kart[m_team].m_pathKind = 3;
}

grKartAttack* grKartAttack::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grKartAttack* ground = new (Heaps::StageInstance) grKartAttack(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grKartAttack::grKartAttack(const char* taskName) : grKart(taskName) {
    m_kart = NULL;
    m_hasYakumono = 0;
    m_attackEnabled = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grKartAttack::~grKartAttack() {
    if (m_hitData != NULL) {
        delete m_hitData;
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete m_hitSimple;
    }
    m_hitSimple = NULL;
    if (m_hitSet != NULL) {
        delete m_hitSet;
    }
    m_hitSet = NULL;
    if (m_dataGroup != NULL) {
        delete m_dataGroup;
    }
    m_dataGroup = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
}

void grKartAttack::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

void grKartAttack::updateYakumono(float deltaFrame) {
    if (m_hasYakumono == 1) {
        setAttack();
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_hasYakumono = 1;
        }
    }
}

// The hit area sits on the kart (a bit above and in front of it).
void grKartAttack::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[m_unk1];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            stKartState* kart = m_kart;
            if (kart != NULL) {
                Vec3f* nodePos = &calcWorldCallBack->m_nodeCallbackDatas[0].m_pos;
                nodePos->m_x = kart->m_pos.m_x;
                nodePos->m_y = kart->m_pos.m_y;
                nodePos->m_z = kart->m_pos.m_z;

                calcWorldCallBack->m_nodeCallbackDatas[0].m_pos.m_y += 6.5f;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_pos.m_z += 3.0f;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_rot.m_y = m_kart->m_rotY;
            }
        }
    }
}

// Builds the hit object of the kart: one hit sphere (size 15) and one attack part, both on the kart's node.
void grKartAttack::setHit() {
    // BYTES: raw storage (no element construction, no array cookie). grEarthPelletFlower and grGWChefEtc
    // array-construct the same types, so this unit's original allocated untyped bytes.
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 0.0f;
    m_hitData->m_startOffsetPos.m_y = 0.0f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 0.0f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 15.0f;
    m_hitData->m_shapeType = soCollision::Shape_Capsule;
    // MATCH-ONLY: the copy of a hit sphere to its simple form in blocks. The real form is `*simple = *hit` (the
    // implicit soCollisionHitSphere assignment, see so/collision/templates/so_collision_hit_part.h), which needs the
    // aggregate Vec3f copy (MT_VEC3F_IMPLICIT_ASSIGN), but the other Vec3f assignments of this unit are float-wise.
    soCollisionHitData::Simple* simple = m_hitSimple;
    soCollisionHitData* hit = m_hitData;
    u32* srcWords = reinterpret_cast<u32*>(hit);
    u32* dstWords = reinterpret_cast<u32*>(simple);
    struct F3 { float x, y, z; };
    struct F6 { F3 a, b; };
    *reinterpret_cast<F6*>(dstWords) = *reinterpret_cast<F6*>(srcWords);
    simple->m_size = hit->m_size;
    reinterpret_cast<u8*>(simple)[0x1C] = reinterpret_cast<u8*>(hit)[0x1C];
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = 0;
    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 1;
    m_dataGroup->m_hitDataSimpleSet = m_hitSet;
    m_dataGroup->m_hitGroupIndex = 0;
    m_data->m_dataGroupNum = 1;
    m_data->m_dataGroups = m_dataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// A kart hits the fighters while it drives on the flat road or on a slope; it does not at the places of the path where it
// is in the air (those it passes at points 2 - 94 outside the two stretches handled by setAttackSide and setAttackUpper).
void grKartAttack::setAttack() {
    switch (m_kart->m_state) {
    case 1:
    case 2:
    case 3: {
        u32 point = m_kart->m_point;
        if (point >= 0x1E && point <= 0x37) {
            setAttackSide();
        } else if (point >= 0x5F || point <= 1) {
            setAttackUpper();
        } else if (m_attackEnabled == 1) {
            disableHit(0, 0);
            disableAttack(0);
            m_attackEnabled = 0;
        }
        break;
    }
    default:
        if (m_attackEnabled == 1) {
            disableHit(0, 0);
            disableAttack(0);
            m_attackEnabled = 0;
        }
        break;
    }
}

// The hit that throws the fighters up.
void grKartAttack::setAttackUpper() {
    if (m_attackEnabled != 1) {
        enableHit(0, 0);
        soCollisionAttackData attack(1.0f);
        Vec3f offset(0.0f, 0.0f, 0.0f);
        setAttackGimmickDetails(&attack, 6.5f, 1.0f, 1.0f, 1.0f,
            15, &offset, 90, 55, 0, 80, 0,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Large,
            soCollisionAttackData::Sound_Attribute_Punch,
            false, false, false, true, false, false, 0, 60,
            false, false, false, soCollisionAttackData::Lr_Check_Pos,
            false, false, false, false, false, soCollisionAttackData::Region_None, false);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackEnabled = 1;
    }
}

// The hit that throws the fighters to the side.
void grKartAttack::setAttackSide() {
    if (m_attackEnabled != 1) {
        enableHit(0, 0);
        soCollisionAttackData attack(1.0f);
        Vec3f offset(0.0f, 0.0f, 0.0f);
        setAttackGimmickDetails(&attack, 6.5f, 1.0f, 1.0f, 1.0f,
            10, &offset, 75, 70, 0, 70, 0,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Large,
            soCollisionAttackData::Sound_Attribute_Punch,
            false, false, false, true, false, false, 0, 60,
            false, false, false, soCollisionAttackData::Lr_Check_Speed,
            false, false, true, false, false, soCollisionAttackData::Region_None, false);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackEnabled = 1;
    }
}

// A fighter hit the kart: it loses life, is hit (state 4) and, when the life is gone, is thrown away to the side the fighter
// came from (5 / 6).
void grKartAttack::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    float amount = damage->unk4;
    m_yakumono->getDamage();
    if (amount != 0.0f) {
        m_kart->m_life = m_kart->m_life - amount;
        if (m_kart->m_life < 0.0f) {
            m_kart->m_life = 0.0f;
        }
        if (m_kart->m_life == 0.0f) {
            disableHit(0, 0);
            disableAttack(0);
            float lr = damage->unk7c;
            m_attackEnabled = 0;
            if (lr > 0.0f) {
                m_kart->m_state = 5;
            } else {
                m_kart->m_state = 6;
            }
        } else if (getStageData() != NULL) {
            m_kart->m_state = 4;
        }
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off

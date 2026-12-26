#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the place on the way is summed in fresh registers
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST

#include <cm/cm_quake.h>
#include <gf/gf_model.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_triangular.h>
#include <snd/snd_system.h>
#include <types.h>

#include <st_ice/gr_ice.h>
#include <st_ice/gr_ice_anim.h>

// The bear lifts its foot: it moves down by a part of 35 units that grows over six frames.
#define ICE_BEAR_LIFT(before)                                                                   \
    m_pos.m_y += 35.0f * (1.0f - (m_motionTimer - (m_motionLength - (before))) / 6.0f);

// One step of the walk: the bear puts its foot down (it moves down by a part of 35 units following a sine) and shakes the
// camera when the foot is on the ground.
#define ICE_BEAR_STEP(before, SET_STATE)                                                        \
    {                                                                                           \
        float step = 1.0f - (m_motionTimer - (m_motionLength - (before))) / 10.0f;              \
        float sine = nw4r::math::SinIdx(static_cast<u16>(16384.0f * step));                     \
        if (sine < 0.0f) {                                                                      \
            sine = 0.0f;                                                                        \
        }                                                                                       \
        if (sine > 1.0f) {                                                                      \
            sine = 1.0f;                                                                        \
        }                                                                                       \
        m_pos.m_y += 35.0f - 35.0f * sine;                                                      \
        if (sine == 1.0f && m_quakeSet == 0) {                                                  \
            Vec3f quake(0.0f, 0.0f, 0.0f);                                                      \
            cmReqQuake(cmQuake::Amplitude_Large, &quake);                                       \
            SET_STATE                                                                           \
            m_quakeSet = 1;                                                                     \
        }                                                                                       \
    }

// The bear walks to the left or to the right along its way (the angle says where): the ratio goes up or down and the walk
// animation stops at the end.
#define ICE_BEAR_WALK                                                                           \
    if (m_rot.m_y == 0.0f) {                                                                    \
        m_ratio = m_ratio + deltaFrame * 0.005f;                                                \
    } else {                                                                                    \
        m_ratio = m_ratio - deltaFrame * 0.005f;                                                \
    }                                                                                           \
    if (m_ratio < 0.0f) {                                                                       \
        m_ratio = 0.0f;                                                                         \
    }                                                                                           \
    if (m_ratio > 1.0f) {                                                                       \
        m_ratio = 1.0f;                                                                         \
    }                                                                                           \
    if ((m_rot.m_y == 0.0f && m_ratio == 1.0f) || (m_rot.m_y == 180.0f && m_ratio == 0.0f)) {   \
        setMotion(2, false, true, &m_motionTimer);                                              \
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

grIceBear* grIceBear::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grIceBear* ground = new (Heaps::StageInstance) grIceBear(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grIceBear::grIceBear(const char* taskName) : grIce(taskName), m_snd() {
    m_posWork = NULL;
    m_limitWork = NULL;
    m_stateWork = NULL;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
    m_fallAccel = 0.0f;
    m_speedY = 0.0f;
    m_ratio = 0.0f;
    m_bounce = 0;
    m_quakeSet = 0;
    m_motion = 5;
    m_motionTimer = 0.0f;
    m_motionLength = 0.0f;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grIceBear::~grIceBear() {
}

void grIceBear::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateMove(deltaFrame);
        updateMotion(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The bear falls from above the mountain when the stage says so, bounces on the ground, walks along the places of the
// stage (the ratio is how far it is on the way), and leaves on the right side.
void grIceBear::updateMove(float deltaFrame) {
    stIceData* data = static_cast<stIceData*>(getStageData());
    if (data == NULL) {
        return;
    }
    m_timer -= deltaFrame;
    if (m_timer < 0.0f) {
        m_timer = 0.0f;
    }
    switch (m_state) {
        case 0:
            setMotion(5, false, true, NULL);
            setVisibility(0);
            m_bounce = 0;
            m_rot.m_x = 0.0f;
            m_rot.m_y = 0.0f;
            m_rot.m_z = 0.0f;
            m_pos.m_x = 0.0f;
            m_pos.m_y = 0.0f;
            m_pos.m_z = 0.0f;
            *m_stateWork = 0xE;
            m_state = 1;
            break;
        case 1:
            if (*m_stateWork == 5) {
                m_ratio = 0.0f;
                m_rot.m_y = 0.0f;
                calcPos(&m_pos);
                m_pos.m_y = 35.0f + m_limitWork[0].m_y;
                m_fallAccel = -0.1f;
                m_speedY = 0.0f;
                setMotion(3, true, true, &m_motionTimer);
                setVisibility(1);
                m_state = 8;
            }
            break;
        case 8:
            if (m_bounce >= 5) {
                m_timer = data->unk90 + (data->unk94 - data->unk90) * randf();
                m_state = 9;
            } else {
                m_speedY += m_fallAccel * deltaFrame;
                m_pos.m_y += m_speedY * deltaFrame;
                if (m_rot.m_y == 0.0f) {
                    m_ratio += (0.005f * 1.15f) * deltaFrame;
                } else {
                    m_ratio -= (0.005f * 1.15f) * deltaFrame;
                }
                if (m_ratio < 0.0f) {
                    m_ratio = 0.0f;
                }
                if (m_ratio > 1.0f) {
                    m_ratio = 1.0f;
                }
                Vec3f ground;
                calcPos(&ground);
                m_pos.m_x = ground.m_x;
                m_pos.m_z = ground.m_z;
                if (m_speedY < 0.0f && m_pos.m_y < ground.m_y) {
                    m_fallAccel *= 0.85f;
                    m_speedY *= -0.35f;
                    m_bounce++;
                } else if (m_motion != 4) {
                    setMotion(4, true, false, &m_motionTimer);
                    m_motionTimer *= 3.0f + 5.0f * randf();
                    m_bounce = 0;
                }
            }
            break;
        case 9:
            switch (*m_stateWork) {
                case 0:
                    switch (m_motion) {
                        case 4:
                            ICE_BEAR_WALK
                            break;
                    }
                    calcPos(&m_pos);
                    break;
                case 0xC:
                    setMotion(4, true, false, &m_motionTimer);
                    m_timer = 270.0f;
                    m_state = 10;
                    break;
                case 5:
                    if (m_timer == 0.0f) {
                        m_timer = data->unk90 + (data->unk94 - data->unk90) * randf();
                        m_timer += m_motionTimer;
                        // BYTES: the original compares with both motions; `== 4 || == 3` is joined into one range test.
                        if (!(m_motion != 4 && m_motion != 3)) {
                            if (randf() < data->unk98) {
                                setMotion(1, false, true, &m_motionTimer);
                                m_motionLength = m_motionTimer;
                            } else {
                                setMotion(0, false, true, &m_motionTimer);
                                m_motionLength = m_motionTimer;
                            }
                        }
                    } else {
                        switch (m_motion) {
                            case 4:
                                ICE_BEAR_WALK
                                calcPos(&m_pos);
                                break;
                            case 0:
                                calcPos(&m_pos);
                                if (m_motionTimer > m_motionLength - 44.0f) {
                                    m_quakeSet = 0;
                                } else if (m_motionTimer > m_motionLength - 50.0f) {
                                    ICE_BEAR_LIFT(50.0f)
                                } else if (m_motionTimer >= m_motionLength - 60.0f) {
                                    ICE_BEAR_STEP(60.0f, *m_stateWork = 6;)
                                }
                                break;
                            case 1:
                                calcPos(&m_pos);
                                if (m_motionTimer > m_motionLength - 44.0f) {
                                    m_quakeSet = 0;
                                } else if (m_motionTimer > m_motionLength - 50.0f) {
                                    ICE_BEAR_LIFT(50.0f)
                                } else if (m_motionTimer >= m_motionLength - 60.0f) {
                                    ICE_BEAR_STEP(60.0f, *m_stateWork = 7;)
                                } else if (m_motionTimer > m_motionLength - 74.0f) {
                                    m_quakeSet = 0;
                                } else if (m_motionTimer > m_motionLength - 80.0f) {
                                    ICE_BEAR_LIFT(80.0f)
                                } else if (m_motionTimer >= m_motionLength - 90.0f) {
                                    ICE_BEAR_STEP(90.0f, )
                                }
                                break;
                            default:
                                calcPos(&m_pos);
                                break;
                        }
                    }
                    break;
                case 6:
                case 7:
                    calcPos(&m_pos);
                    break;
            }
            break;
        case 10:
            if (m_timer != 0.0f) {
                m_rot.m_y = 180.0f;
                m_ratio -= 0.002f * deltaFrame;
                if (m_ratio < 0.0f) {
                    m_ratio = 0.0f;
                }
                if (m_ratio > 1.0f) {
                    m_ratio = 1.0f;
                }
                calcPos(&m_pos);
            } else {
                m_rot.m_z += 5.0f * deltaFrame;
                if (m_rot.m_z > 360.0f) {
                    m_rot.m_z -= 360.0f;
                }
                m_pos.m_x += 2.0f * deltaFrame;
                m_pos.m_y += 1.5f * deltaFrame;
            }
            if (m_pos.m_x > m_limitWork[1].m_x) {
                m_state = 0;
            }
            break;
    }
}

// The animation of the bear: it looks around, turns and sits down by timers (the numbers are the animations 0 - 4).
void grIceBear::updateMotion(float deltaFrame) {
    m_motionTimer -= deltaFrame;
    if (m_motionTimer < 0.0f) {
        m_motionTimer = 0.0f;
    }
    switch (m_state) {
        case 9:
            switch (m_motion) {
                case 0:
                    if (m_motionTimer == 0.0f) {
                        m_snd.playSE(static_cast<SndID>(0x1C87), 0, 0, -1);
                        setMotion(3, true, false, &m_motionTimer);
                        m_motionTimer *= 3.0f + 8.0f * randf();
                    }
                    break;
                case 1:
                    if (m_motionTimer == 0.0f) {
                        m_snd.playSE(static_cast<SndID>(0x1C87), 0, 0, -1);
                        setMotion(3, true, false, &m_motionTimer);
                        m_motionTimer *= 5.0f + 12.0f * randf();
                    }
                    break;
                case 2:
                    if (m_motionTimer == 0.0f) {
                        setMotion(4, true, false, &m_motionTimer);
                        m_motionTimer *= 3.0f + 5.0f * randf();
                        if (m_rot.m_y == 0.0f) {
                            m_rot.m_y = 180.0f;
                        } else {
                            m_rot.m_y = 0.0f;
                        }
                    }
                    break;
                case 3:
                    if (m_motionTimer == 0.0f) {
                        setMotion(4, true, false, &m_motionTimer);
                        m_motionTimer *= 3.0f + 5.0f * randf();
                    }
                    break;
                case 4:
                    if (m_motionTimer == 0.0f) {
                        setMotion(3, true, false, &m_motionTimer);
                        m_motionTimer *= 3.0f + 5.0f * randf();
                    }
                    break;
            }
            break;
    }
}

void grIceBear::updateCallBack(float deltaFrame) {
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
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_pos.m_x = m_pos.m_x;
            data->m_pos.m_y = m_pos.m_y;
            data->m_pos.m_z = m_pos.m_z;
            data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_rot.m_x = m_rot.m_x;
            data->m_rot.m_y = m_rot.m_y;
            data->m_rot.m_z = m_rot.m_z;
            m_snd.setPos(&m_pos);
        }
    }
}

// The place of the bear on its way: the ratio (0 - 1) is split in four parts, one for each pair of places.
void grIceBear::calcPos(Vec3f* pos) {
    if (pos == NULL) {
        return;
    }
    Vec3f start;
    Vec3f end;
    float part;
    if (m_ratio < 0.25f) {
        part = m_ratio / 0.25f;
        start = m_posWork[0];
        end = m_posWork[1];
    } else if (m_ratio < 0.5f) {
        part = (m_ratio - 0.25f) / 0.25f;
        start = m_posWork[1];
        end = m_posWork[2];
    } else if (m_ratio < 0.75f) {
        part = (m_ratio - 0.5f) / 0.25f;
        start = m_posWork[2];
        end = m_posWork[3];
    } else {
        part = (m_ratio - 0.75f) / 0.25f;
        start = m_posWork[3];
        end = m_posWork[4];
    }
    Vec3f dir;
    dir = end - start;
    float length = dir.length();
    dir.normalize();
    dir.scale(length * part);
    Vec3f sum;
    sum = start + dir;
    *pos = sum;
}

// The bear has all its animations (visibility, character, texture pattern, texture SRT and material colour) at the same index.
void grIceBear::setMotion(u32 animId, bool loop, bool force, float* frameCount) {
    if (m_motion == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
    if (modelAnim == NULL) {
        return;
    }

    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }

    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    m_motion = animId;

    if (animId < 5) {
        bool result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
        if (result) {
            grIceSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
        }

        result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
        if (result) {
            grIceSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
        }

        result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
        if (result) {
            grIceSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
        }

        result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
        if (result) {
            grIceSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
        }

        result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
        if (result) {
            grIceSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
        }

        gfModelAnimation::bind(sceneMdl, modelAnim);
        modelAnim->setFrame(0.0);
        modelAnim->setUpdateRate(1.0);
        modelAnim->setLoop(loop);

        if (frameCount != NULL) {
            *frameCount = modelAnim->getFrameCount();
        }
    }
}

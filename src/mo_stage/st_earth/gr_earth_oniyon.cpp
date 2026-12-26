#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: register order of the vector sums, see mt_vector.h
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates

#include <ec/ec_mgr.h>
#include <gf/gf_model.h>
#include <gr/gr_calc_world_callback.h>
#include <it/item.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_system.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_earth/gr_earth.h>
#include <st_earth/gr_earth_anim.h>
#include <st_earth/gr_earth_hit.h>

// HYPOTHESIS: two small constant objects (an 0xFF marker with an index) that the unit's headers instantiate.
struct grEarthOniyonMarker {
    int m_a;
    int m_b;
    grEarthOniyonMarker(int a, int b) : m_a(a), m_b(b) { }
};
static grEarthOniyonMarker sMarkerA(0xFF, 0);
static grEarthOniyonMarker sMarkerB(0xFF, 1);

grEarthOniyon::grEarthOniyon(const char* taskName) : grEarth(taskName), m_snd() {
    m_color = 3;
    m_itemStep = 0;
    m_itemTimer = 0.0f;
    m_itemKind = 0;
    m_landingLeaf = 0;
    m_fallSpeed = 0.0f;
    m_posOffset.m_x = 0.0f;
    m_posOffset.m_y = 0.0f;
    m_posOffset.m_z = 0.0f;
    m_posLeaf.m_x = 0.0f;
    m_posLeaf.m_y = 0.0f;
    m_posLeaf.m_z = 0.0f;
    m_posBase.m_x = 0.0f;
    m_posBase.m_y = 0.0f;
    m_posBase.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 90.0f;
    m_rot.m_z = 0.0f;
    m_hp = 0.0f;
    m_motion = 8;
    m_frameCount = 0.0f;
    m_started = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    m_seHandle = -1;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grEarthOniyon* grEarthOniyon::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grEarthOniyon* ground = new (Heaps::StageInstance) grEarthOniyon(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grEarthOniyon::~grEarthOniyon() {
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

void grEarthOniyon::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateMove(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The hit object is made once (when the ground has its model).
void grEarthOniyon::updateYakumono(float deltaFrame) {
    if (m_started != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_started = 1;
        }
    }
}

// The steps of the oniyon: 0 arrives, 1 waits for the stage, 0x10 - 0x12 land (the animation, then it falls onto the leaf),
// 0x13 stays on the leaf, 0x14 / 0x15 take off, 0x16 / 0x17 make the items.
void grEarthOniyon::updateMove(float deltaFrame) {
    stEarthData* data = static_cast<stEarthData*>(getStageData());
    if (data != NULL) {
        m_timer = m_timer - deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        if (m_yakumono != NULL) {
            m_yakumono->setHitStatus(0, 2, 0);
        }
        switch (m_state) {
        case 0:
            m_posOffset.m_x = 0.0f;
            m_posOffset.m_y = 500.0f;
            m_posOffset.m_z = 0.0f;
            m_state = 1;
            setVisibility(0);
            break;
        case 1:
            m_seHandle = -1;
            break;
        case 0x10:
            if (m_motion != 7) {
                setMotion(7, false, &m_frameCount);
            }
            m_posOffset.m_x = 0.0f;
            m_posOffset.m_y = 0.0f;
            m_posOffset.m_z = 0.0f;
            m_posBase.m_x = m_posLeaf.m_x;
            m_posBase.m_y = m_posLeaf.m_y;
            m_posBase.m_z = m_posLeaf.m_z;
            m_state = 0x11;
            setVisibility(1);
            break;
        case 0x11:
            if (getMotionFrame(0) >= m_frameCount) {
                if (m_motion != 0) {
                    setMotion(0, false, &m_frameCount);
                    Vec3f pos;
                    getNodePosition(&pos, m_unk1, 3);
                    m_snd.setPos(&pos);
                    m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCB), 0, 0, -1);
                } else {
                    m_state = 0x12;
                    m_fallSpeed = 0.0f;
                }
            } else if (getMotionFrame(0) >= m_frameCount - 250.0f && m_motion == 7 && m_seHandle < 0) {
                Vec3f pos;
                getNodePosition(&pos, m_unk1, 3);
                m_snd.setPos(&pos);
                m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCA), 0, 0, -1);
            }
            break;
        case 0x12: {
            float speed = m_fallSpeed - deltaFrame * 0.05f;
            float fall = m_posOffset.m_y + speed;
            m_fallSpeed = speed;
            m_posOffset.m_y = fall;
            if (m_posBase.m_y + fall <= m_posLeaf.m_y) {
                Vec3f pos;
                getNodePosition(&pos, m_unk1, 3);
                m_snd.setPos(&pos);
                m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCC), 0, 0, -1);
                m_posOffset.m_y = 0.0f;
                m_hp = data->unk64;
                m_state = 0x13;
            }
            break;
        }
        case 0x13:
            if (m_hp == 0.0f) {
                requestTakeOff();
            } else {
                if (m_yakumono != NULL) {
                    m_yakumono->setHitStatus(0, 0, 0);
                }
                if (getMotionFrame(0) >= m_frameCount) {
                    if (m_motion == 0) {
                        setMotion(1, false, &m_frameCount);
                    } else if (m_motion != 2) {
                        setMotion(2, true, &m_frameCount);
                    }
                }
            }
            break;
        case 0x16:
            setMotion(4, false, &m_frameCount);
            m_state = 0x17;
            // fall through
        case 0x17:
            if (m_hp == 0.0f) {
                requestTakeOff();
            } else {
                m_itemTimer = m_itemTimer - deltaFrame;
                if (m_itemTimer < 0.0f) {
                    m_itemTimer = 0.0f;
                }
                switch (m_itemStep) {
                case 0:
                    m_itemTimer = randf() * 2.0f + 3.0f;
                    m_itemStep = m_itemStep + 1;
                    break;
                case 1:
                    if (m_itemTimer > 0.0f) {
                        break;
                    }
                    makeItem();
                    m_itemTimer = randf() * 2.0f + 3.0f;
                    if (m_itemKind == 1) {
                        m_itemStep = 0xFF;
                    } else {
                        m_itemStep = m_itemStep + 1;
                    }
                    break;
                case 2:
                    if (m_itemTimer > 0.0f) {
                        break;
                    }
                    makeItem();
                    m_itemTimer = randf() * 2.0f + 3.0f;
                    if (m_itemKind == 2) {
                        m_itemStep = 0xFF;
                    } else {
                        m_itemStep = m_itemStep + 1;
                    }
                    break;
                case 3:
                    if (m_itemTimer > 0.0f) {
                        break;
                    }
                    makeItem();
                    m_itemTimer = randf() * 2.0f + 3.0f;
                    if (m_itemKind == 3) {
                        m_itemStep = 0xFF;
                    } else {
                        m_itemStep = m_itemStep + 1;
                    }
                    break;
                case 4:
                    if (m_itemTimer > 0.0f) {
                        break;
                    }
                    makeItem();
                    m_itemTimer = randf() * 2.0f + 3.0f;
                    if (m_itemKind == 4) {
                        m_itemStep = 0xFF;
                    } else {
                        m_itemStep = m_itemStep + 1;
                    }
                    break;
                }
                if (getMotionFrame(0) >= m_frameCount) {
                    setMotion(2, true, &m_frameCount);
                    m_state = 0x13;
                }
            }
            break;
        case 0x14: {
            if (m_hp == 0.0f) {
                setMotion(6, false, &m_frameCount);
            } else {
                setMotion(5, false, &m_frameCount);
            }
            Vec3f pos;
            getNodePosition(&pos, m_unk1, 3);
            m_snd.setPos(&pos);
            m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCD), 0, 0, -1);
            // MATCH-ONLY: the address of the temporary, the original copies the sum by floats.
            const Vec3f* base = &(m_posLeaf + m_posOffset);
            m_posBase.m_x = base->m_x;
            m_posBase.m_y = base->m_y;
            m_posBase.m_z = base->m_z;
            m_posOffset.m_x = 0.0f;
            m_posOffset.m_y = 0.0f;
            m_posOffset.m_z = 0.0f;
            m_state = 0x15;
            break;
        }
        case 0x15:
            if (getMotionFrame(0) >= m_frameCount) {
                m_state = 0;
            }
            break;
        }
        Vec3f pos;
        getNodePosition(&pos, m_unk1, 3);
        m_snd.setPos(&pos);
    }
}

void grEarthOniyon::updateCallBack(float deltaFrame) {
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
            Vec3f pos;
            switch (m_state) {
            case 0x13:
            case 0x17: {
                Vec3f sum = m_posLeaf + m_posOffset;
                pos.m_x = sum.m_x;
                pos.m_y = sum.m_y;
                pos.m_z = sum.m_z;
                break;
            }
            default: {
                Vec3f sum = m_posBase + m_posOffset;
                pos.m_x = sum.m_x;
                pos.m_y = sum.m_y;
                pos.m_z = sum.m_z;
            }
                break;
            }
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_pos.m_x = pos.m_x;
            data->m_pos.m_y = pos.m_y;
            data->m_pos.m_z = pos.m_z;
            data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_rot.m_x = m_rot.m_x;
            data->m_rot.m_y = m_rot.m_y;
            data->m_rot.m_z = m_rot.m_z;
            getNodePosition(&pos, m_unk1, 3);
            m_snd.setPos(&pos);
        }
    }
}

// The hit object of the oniyon: one hit sphere (size 6) and the damage module (it reports its damage to onDamage).
void grEarthOniyon::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    float sine;
    float cosine;
    float radius = 10.0f;
    mtSinCosf(-2.0943952f, &sine, &cosine);
    Vec3f offset;
    offset.m_x = radius * sine;
    offset.m_y = -4.0f;
    offset.m_z = radius * cosine;
    m_hitData->m_startOffsetPos.m_x = offset.m_x;
    m_hitData->m_startOffsetPos.m_y = offset.m_y;
    m_hitData->m_startOffsetPos.m_z = offset.m_z;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 0.0f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 6.0f;
    m_hitData->m_shapeType = soCollision::Shape_Sphere;
    *m_hitSimple = *m_hitData;
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = 3;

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

// The oniyon makes the item over the leaf: the item of the kind of the stage, from a lot (the item kind of the oniyon says
// which lot).
void grEarthOniyon::makeItem() {
    gmMeleeInitData* melee = &g_GameGlobal->m_modeMelee->m_meleeInitData;
    if (g_GameGlobal->m_modeMelee != NULL && melee->m_itemFrequency != 0) {
        itManager* items = itManager::getInstance();
        if (items != NULL) {
            Vec3f pos;
            getNodePosition(&pos, m_unk1, 3);
            int lot;
            switch (m_itemKind) {
            case 1:
                lot = 3;
                break;
            case 2:
                lot = 4;
                break;
            case 3:
                lot = 5;
                break;
            case 4:
                lot = 6;
                break;
            default:
                return;
            }
            grEarthLotCreateStageItem(items, static_cast<itGenId>(lot), &pos);
            m_snd.playSE(static_cast<SndID>(0x1CCE), 0, 0, -1);
        }
    }
}

// The animations of the oniyon are bound with all their parts: the one of the index is looked for in the file, in every kind
// of animation.
void grEarthOniyon::setMotion(u32 animId, bool loop, float* frameCount) {
    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl != NULL) {
        gfModelAnimation* modelAnim = *m_modelAnims;
        if (modelAnim != NULL) {
            nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
            if (model.IsValid()) {
                modelAnim->unbindNodeAnim(sceneMdl);
                modelAnim->unbindVisibleAnim(sceneMdl);
                modelAnim->unbindTexAnim(sceneMdl);
                modelAnim->unbindTexSrtAnim(sceneMdl);
                modelAnim->unbindMatColAnim(sceneMdl);
                m_motion = animId;
                if (animId < 8) {
                    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
                    if (result) {
                        grEarthSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
                    }
                    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
                    if (result) {
                        grEarthSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
                    }
                    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
                    if (result) {
                        grEarthSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
                    }
                    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
                    if (result) {
                        grEarthSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
                    }
                    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
                    if (result) {
                        grEarthSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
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
        }
    }
}

// The stage says that the oniyon lands on the leaf (0, 1 or 2) when it waits.
void grEarthOniyon::requestLanding(u8 leaf) {
    int state = m_state;
    if (state != 1) {
        return;
    }
    m_landingLeaf = leaf;
    m_state = 0x10;
}

void grEarthOniyon::requestTakeOff() {
    int state = m_state;
    if (state != 0x13) {
        return;
    }
    m_state = 0x14;
}

// The kind of the items that the oniyon makes depends on its color and on the kind of the pellet that hit it (0 - 8).
void grEarthOniyon::requestItem(int kind) {
    int state = m_state;
    if (state != 0x13) {
        return;
    }
    m_itemStep = 0;
    switch (m_color) {
    case 0:
        switch (kind) {
        case 0:
            m_itemKind = 2;
            break;
        case 1:
            m_itemKind = 1;
            break;
        case 2:
            m_itemKind = 1;
            break;
        case 3:
            m_itemKind = 3;
            break;
        case 4:
            m_itemKind = 2;
            break;
        case 5:
            m_itemKind = 2;
            break;
        case 6:
            m_itemKind = 4;
            break;
        case 7:
            m_itemKind = 3;
            break;
        case 8:
            m_itemKind = 3;
            break;
        }
        break;
    case 1:
        switch (kind) {
        case 0:
            m_itemKind = 1;
            break;
        case 1:
            m_itemKind = 2;
            break;
        case 2:
            m_itemKind = 1;
            break;
        case 3:
            m_itemKind = 2;
            break;
        case 4:
            m_itemKind = 3;
            break;
        case 5:
            m_itemKind = 2;
            break;
        case 6:
            m_itemKind = 3;
            break;
        case 7:
            m_itemKind = 4;
            break;
        case 8:
            m_itemKind = 3;
            break;
        }
        break;
    case 2:
        switch (kind) {
        case 0:
            m_itemKind = 1;
            break;
        case 1:
            m_itemKind = 1;
            break;
        case 2:
            m_itemKind = 2;
            break;
        case 3:
            m_itemKind = 2;
            break;
        case 4:
            m_itemKind = 2;
            break;
        case 5:
            m_itemKind = 3;
            break;
        case 6:
            m_itemKind = 3;
            break;
        case 7:
            m_itemKind = 3;
            break;
        case 8:
            m_itemKind = 4;
            break;
        }
        break;
    }
    if (m_itemKind == 0 || m_itemKind >= 5) {
        return;
    }
    m_state = 0x16;
}

bool grEarthOniyon::isPreLanding() {
    u32 state = m_state; // HYPOTHESIS: every step from 0x12 on counts (the original compares the unsigned value)
    return state >= 0x12;
}

bool grEarthOniyon::isLanding() {
    return m_state == 0x13;
}

bool grEarthOniyon::isTakeOff() {
    return m_state == 1;
}

// A pellet that hits the oniyon takes some of its life: the oniyon leaves when none is left, and an item (a pellet of the
// stage) that hits it makes the items.
// MATCH-ONLY: __restrict, the original loads the damage before it saves the registers.
void grEarthOniyon::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    float amount = damage->unk4;
    m_yakumono->getDamage();
    m_hp = m_hp - amount;
    if (m_hp < 0.0f) {
        m_hp = 0.0f;
    }
    if (m_hp == 0.0f) {
        m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCF), 0, 0, -1);
        return;
    }
    if (attackerInfo->m_directSoKind == StageObject_Item) {
        BaseItem* item = static_cast<BaseItem*>(gfTask::getTask(attackerInfo->m_directTaskId));
        if (item == NULL) {
            return;
        }
        if (item->m_kind == Item_Stage_Pellet) {
            requestItem(item->m_variation & 0xFF);
            item->requestLost();
            return;
        }
    }
    setMotion(3, false, &m_frameCount);
    m_seHandle = m_snd.playSE(static_cast<SndID>(0x1CCF), 0, 0, -1);
}

// The color of the oniyon is chosen by the weights of the stage (the one that was shown last is less likely) and the colors
// of the model are changed to it.
u8 grEarthOniyon::selectColor(int lastColor) {
    u8 color;
    stEarthData* data = static_cast<stEarthData*>(getStageData());
    if (data == NULL) {
        return 0;
    } else {
        float weight0 = data->unk54;
        float weight1 = data->unk58;
        float weight2 = data->unk5C;
        switch (lastColor) {
        case 0:
            weight0 = weight0 * data->unk60;
            break;
        case 1:
            weight1 = weight1 * data->unk60;
            break;
        case 2:
            weight2 = weight2 * data->unk60;
            break;
        }
        float value = (weight2 + (weight0 + weight1)) * randf();
        if (value < weight0) {
            color = 0;
        } else if (value < weight0 + weight1) {
            color = 1;
        } else {
            color = 2;
        }
        nw4r::g3d::ResMdl model;
        nw4r::g3d::ResMat mat;
        nw4r::g3d::ResMatTevColor tev;
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        GXColor tevColor0 = nw4r::ut::Color(0xFFFFFFFF);
        GXColor tevColor1 = nw4r::ut::Color(0xFFFFFFFF);
        if (scnMdl == NULL) {
            return color;
        }
        model = scnMdl->m_resMdl;
        if (!model.IsValid()) {
            return color;
        }
        mat = model.GetResMat("body");
        if (!mat.IsValid()) {
            return color;
        }
        nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, mat.ptr()->m_id);
        tev = access.GetResMatTevColor(false);
        if (!tev.IsValid()) {
            return color;
        }
        switch (color) {
        case 0:
            tevColor0.r = 0x80;
            tevColor0.g = 0x00;
            tevColor0.b = 0x00;
            tevColor0.a = 0xFF;
            tevColor1.r = 0x80;
            tevColor1.g = 0x00;
            tevColor1.b = 0x00;
            tevColor1.a = 0xFF;
            break;
        case 1:
            tevColor0.r = 0x00;
            tevColor0.g = 0x00;
            tevColor0.b = 0x80;
            tevColor0.a = 0xFF;
            tevColor1.r = 0x00;
            tevColor1.g = 0x00;
            tevColor1.b = 0x80;
            tevColor1.a = 0xFF;
            break;
        case 2:
            tevColor0.r = 0x80;
            tevColor0.g = 0x64;
            tevColor0.b = 0x00;
            tevColor0.a = 0xFF;
            tevColor1.r = 0x80;
            tevColor1.g = 0x64;
            tevColor1.b = 0x00;
            tevColor1.a = 0xFF;
            break;
        default:
            return color;
        }
        tev.GXSetTevColor(GX_TEVREG0, tevColor0);
        tev.GXSetTevColor(GX_TEVREG1, tevColor1);
        tev.DCStore(false);
        mat.DCStore(false);
        m_color = color;
    }
    return color;
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off

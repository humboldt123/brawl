#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member

#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <string.h>
#include <yk/yk_no_hit_normal.h>
#include <yk/yk_normal.h>

#include <st_plankton/gr_plankton.h>

grPlanktonAshibaLeft* grPlanktonAshibaLeft::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPlanktonAshibaLeft* ground = new (Heaps::StageInstance) grPlanktonAshibaLeft(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grPlanktonAshibaLeft::grPlanktonAshibaLeft(const char* taskName) : grPlankton(taskName) {
    setRot(0.0f, 0.0f, 0.0f);
    strcpy(m_tgtNodeTop, "");
    unk1D8 = 0;
    unk1D9 = 100;
    m_rotTimer = 0.0f;
    m_dir = 1;
    m_hasYakumono = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    m_nodeTop = 0;
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(0x20);
}

grPlanktonAshibaLeft::~grPlanktonAshibaLeft() {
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

void grPlanktonAshibaLeft::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        m_timer = m_timer - deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        updateYakumono(deltaFrame);
        updateRot(deltaFrame);
        updateCallback(0);
    }
}

// Makes the hit object of the leaf: one capsule from the node of the base to the node of the top, once.
void grPlanktonAshibaLeft::updateYakumono(float deltaFrame) {
    if (m_hasYakumono != 1) {
        m_hitData = new (Heaps::StageInstance) soCollisionHitData;
        m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
        m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
        m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
        m_data = new (Heaps::StageInstance) ykData;
        Vec3f topPos;
        Vec3f basePos;
        getNodePosition(&topPos, 0, m_nodeTop);
        getNodePosition(&basePos, 0, m_nodeIndex);
        Vec3f diff;
        diff = topPos - basePos;
        m_hitData->m_startOffsetPos.m_x = 0.0f;
        m_hitData->m_startOffsetPos.m_y = 0.0f;
        m_hitData->m_startOffsetPos.m_z = 0.0f;
        m_hitData->m_endOffsetPos.m_x = diff.m_x;
        m_hitData->m_endOffsetPos.m_y = diff.m_y;
        m_hitData->m_endOffsetPos.m_z = 0.0f;
        m_hitData->m_size = 1.5f;
        m_hitData->m_shapeType = soCollision::Shape_Capsule;
        // MATCH-ONLY: the copy of a hit sphere to its simple form in blocks. The real form is `*simple = *hit` (the
        // implicit soCollisionHitSphere assignment, see so/collision/templates/so_collision_hit_part.h), which needs
        // the aggregate Vec3f copy (MT_VEC3F_IMPLICIT_ASSIGN), but the other Vec3f assignments of this unit are float-
        // wise.
        soCollisionHitData::Simple* simple = m_hitSimple;
        soCollisionHitData* hit = m_hitData;
        struct F3 { float x, y, z; };
        struct F6 { F3 a, b; };
        *reinterpret_cast<F6*>(simple) = *reinterpret_cast<F6*>(hit);
        simple->m_size = hit->m_size;
        reinterpret_cast<u8*>(simple)[0x1C] = reinterpret_cast<u8*>(hit)[0x1C];
        m_hitSimple->m_height = soCollisionHitData::Height_Low;
        m_hitSimple->m_nodeIndex = 0;
        m_hitSet->m_elements = m_hitSimple;
        m_hitSet->m_size = 1;
        m_dataGroup->m_hitDataSimpleSet = m_hitSet;
        m_dataGroup->m_hitGroupIndex = 0;
        m_data->m_dataGroups = m_dataGroup;
        m_data->m_dataGroupNum = 1;

        ykInitInfo info = { 0, 0, 0x10, 0, 0 };
        info.m_ground = this;
        info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
        Vec3f pos = getPos();
        info.m_pos = &pos;
        info.m_work = m_data;
        typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                         soCollisionHitModuleBuildConfig<soCollision::Category_Wall, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
            Config;
        Config* yakumono = new (Heaps::StageInstance) Config(&info);
        setYakumono(yakumono);
        yakumono->setReactionFrame(0);
        yakumono->setCollisionHitOpponentCategory(0x108, 0);
        yakumono->setCollisionHitSelfCatagory(soCollision::Category_Floor);
        m_hasYakumono = 1;
    }
}

// The leaf goes back to its rest angle step by step, once it was not hit for a while; it stays inside its limits.
void grPlanktonAshibaLeft::updateRot(float deltaFrame) {
    stPlanktonData* data = static_cast<stPlanktonData*>(getStageData());
    if (data != NULL) {
        m_rotTimer = m_rotTimer - deltaFrame;
        if (m_rotTimer < 0.0f) {
            m_rotTimer = 0.0f;
        }
        Vec3f next;
        Vec3f rot = getRot();
        next = rot;
        float z = next.m_z;
        if (0.0f == m_rotTimer) {
            float target = data->leftLeafInitialAngle;
            if (z != target) {
                if (z > target) {
                    next.m_z = z - data->unk48;
                    if (next.m_z < target) {
                        next.m_z = target;
                    } else {
                        m_rotTimer = data->unk44;
                    }
                } else {
                    next.m_z = z + data->unk48;
                    if (next.m_z > target) {
                        next.m_z = target;
                    } else {
                        m_rotTimer = data->unk44;
                    }
                }
            }
        } else {
            if (z < data->unk40) {
                next.m_z = data->unk40;
            }
            if (next.m_z > data->unk3C) {
                next.m_z = data->unk3C;
            }
        }
        setRot(next.m_x, next.m_y, next.m_z);
    }
}

void grPlanktonAshibaLeft::updateCallback(u32 index) {
    if ((int)m_calcWorldCallBack.m_numNodeCallbackData > 0) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[index];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                m_calcWorldCallBack.m_index = 0;
                scnMdl->m_calcWorldCallBack = &m_calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = m_calcWorldCallBack.m_nodeCallbackDatas[0].m_nodeIndex;
            }
            Vec3f rot;
            rot = getRot();
            grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
            data->m_offsetRot.m_x = rot.m_x;
            data->m_offsetRot.m_y = rot.m_y;
            data->m_offsetRot.m_z = rot.m_z;
        }
    }
}

bool grPlanktonAshibaLeft::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_nodeTop, 0, getTgtNodeTop());
    return result;
}

// A hit turns the leaf (a hard hit twice as far); it changes the direction it turns at its limits.
void grPlanktonAshibaLeft::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    stPlanktonData* data = static_cast<stPlanktonData*>(getStageData());
    if (data != NULL) {
        float amount = damage->unk4;
        m_yakumono->getDamage();
        if (amount != 0.0f) {
            Vec3f next;
            next = getRot();
            next = next;
            float push = 0.0f;
            if (amount < data->unk30) {
                if (m_dir == 1) {
                    push += data->leftLeafDamageAngle;
                } else {
                    push -= data->leftLeafDamageAngle;
                }
            } else if (amount >= data->unk34) {
                push += data->leftLeafDamageAngle * 2.0f;
            }
            next.m_z = next.m_z + push;
            setRot(next.m_x, next.m_y, next.m_z);
            if (next.m_z < data->unk40) {
                m_dir = 1;
            }
            if (next.m_z > data->unk3C) {
                m_dir = 0;
            }
            m_rotTimer = data->unk44;
        }
    }
}

void grPlanktonAshibaLeft::setTgtNodeTop(const char* name) {
    if (name != NULL) {
        strcpy(m_tgtNodeTop, "");
        strncpy(m_tgtNodeTop, name, 0x7F);
    }
}

void grPlanktonAshibaLeft::initAshibaData() {
    stPlanktonData* data = static_cast<stPlanktonData*>(getStageData());
    if (data != NULL) {
        Vec3f next;
        Vec3f rot = getRot();
        next.m_x = rot.m_x;
        next.m_y = rot.m_y;
        next.m_z = data->leftLeafInitialAngle;
        setRot(next.m_x, next.m_y, next.m_z);
    }
}

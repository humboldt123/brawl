#define SO_EFFECT_NATIVE_PARAMS
// BYTES: the paired-single register orders of this unit's inline vector arithmetic (see mt/mt_vector.h).
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SCALE_Z_FIRST
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define SO_EFFECT_SCREEN_MEMBER
#define SO_ANIM_CMD_GET_FRAME_TAKES_INDEX
#define SO_EFFECT_ENUMERATOR_DTOR
#define SO_EFFECT_ENUMERATOR_OUT_OF_LINE
#define SO_ARRAY_LIST_DTOR_EXTERN
#define SO_EFFECT_ARRAY_DTOR_EXTERN
#define SO_EFFECT_LIST_UNIT_CTOR_EXTERN
#define SO_EVENT_OBSERVER_CHECK_ORDER
#define SO_EFFECT_OBSERVER_ADD_EXTERN
#define SO_EFFECT_COMMON_LIST
#include <ec/ec_mgr.h>
#include <so/effect/so_effect_continual.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/effect/so_effect_screen.h>
#include <so/effect/so_effect_time.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_linework.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <math.h>
#include <revolution/OS/OSError.h>
#include <so/collision/so_collision_search_part.h>
#include <so/so_world.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <types.h>

// The common-effect queue is an embedded soArrayList at this+0x78. Virtual calls stay virtual
// when the static type is the abstract array base.
static inline soArray<soEffectModuleImpl::soEffectCommonPreserver>& commonEffects(soEffectModuleImpl* module) {
    return *reinterpret_cast<soArray<soEffectModuleImpl::soEffectCommonPreserver>*>(reinterpret_cast<char*>(module) + 0x78);
}


// TODO: clean up, give variables real names
namespace jj_97D84 {
extern "C" const float lbl_27_rodata_C5C;
struct Entry { int id; float x,y,z; int extra; };
template <class T> struct List { T* data; unsigned count; };
struct Owner {
 char pad[0x44]; char* access;
 char pad48[8]; List<int>* ids; unsigned index;
 char pad58[8]; List<Entry>* entries; unsigned entryIndex;
};
extern "C" int fn_27_97D84(void* module, int id, Vec3f* out) {
 Owner* self = static_cast<Owner*>(module);
 out->m_x = out->m_y = out->m_z = lbl_27_rodata_C5C;
 switch(id) {
 case -1: {
 id = self->ids->data[self->index];
 if (++self->index >= self->ids->count) self->index = 0;
 return id;
 }
 case -2: {
 Entry* entry = &self->entries->data[self->entryIndex];
 int result = entry->id;
 out->m_x = entry->x; out->m_y = entry->y; out->m_z = entry->z;
 if (++self->entryIndex >= self->entries->count) self->entryIndex = 0;
 return result;
 }
 default:
 return (*(soModelModule***)(self->access + 0xd8))[1]->getCorrectNodeId(id);
 }
}
}

// The most effects one update places along a continual effect's path.
int lbl_27_data_14490 = 10;

// The effect-manager calls of the common modules that have no recovered name.
extern "C" bool fn_8005F194(ecMgr* self, u32 effectId);
extern "C" bool fn_8005F220(ecMgr* self, u32 effectId);
extern "C" bool fn_8005F2AC(ecMgr* self, u32 effectId);
extern "C" void fn_800610BC(ecMgr* self, u32 group, u32 mask, u32 rate);
extern "C" u32 fn_80061160(ecMgr* self, u16, int, nw4r::g3d::ScnMdl*, u16, u16, u8, u8, float);

// The group ids handed out so far, in steps of 0x100.
static u32 lbl_27_bss_2B70;

soEffectModuleImpl::soEffectModuleImpl(soModuleAccesser* acc, soArray<soEffectContinual>* continuals,
                                       void* nodeData, soArray<u32>* u32s, soArray<soEffectTime>* times, void* emitData,
                                       soEventObserverRegistrationDesc* regDesc, void* commonData, int n, void* screenData, soArray<efScreenHandle>* screens)
    : soEffectModule(false),
      soAnimCmdEventObserver(regDesc->checkAnimCmd() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), static_cast<s8>(-1)),
      soStatusEventObserver(regDesc->checkStatus() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), 3),
      soModelEventObserver(regDesc->checkModel() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      soCollisionAttackEventObserver(regDesc->checkCollisionAttack() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      soCollisionShieldEventObserver(regDesc->checkCollisionShield() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      m_moduleAccesser(acc),
      m_continuals(continuals),
      unk50(nodeData),
      unk54(0),
      unk58(u32s),
      m_times(times),
      unk60(emitData),
      unk64(0),
      m_shieldEffect(0x20),
      unk6C(commonData),
      unk70(n),
      unk120(screenData),
      m_screen(screens) {
    float scaleZ = g_soWorld->m_8;
    unk128 = scaleZ == 1.0f ? &soEffectModuleImpl::pushGroup : &soEffectModuleImpl::pushGroupScaleZ;
    unk134 = 1;
    unk135_0 = false;
    unk135_1 = false;
    unk135_2 = false;
    m_isWhole = true;
    m_isSyncVisibility = true;
    m_isSyncScale = false;
    lbl_27_bss_2B70 += 0x100;
    m_groupId = (lbl_27_bss_2B70 & 0xFFFF00) | 0x1000000;
}

void soEffectModuleImpl::update(bool active) {
    unk135_1 = true;
    if (active == true) {
        int num = m_continuals->size();
        soEffectContinual* continual;
        for (int i = 0; i < num; i++) {
            continual = &m_continuals->at(i);
            if (continual->m_isActive == true) {
                bool isFirst = continual->update(m_moduleAccesser);
                Vec3f pos(continual->m_pos);
                (this->*unk128)(m_groupId);
                if (isFirst == true) {
                    g_ecMgr->setEffect(continual->m_effectId, &pos, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(1.0f, 1.0f, 1.0f));
                } else {
                    Vec3f prevPos(continual->m_prevPos);
                    Vec3f diff = pos - prevPos;
                    float lengthSq = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                    float length;
                    double absolute = __fabs(lengthSq);
                    float magnitude = absolute;
                    if (magnitude <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = lengthSq * rsqrtf(lengthSq);
                    }
                    float step = continual->unk8;
                    float distance = step - continual->unkC;
                    if (length > 0.00001f) {
                        int count = lbl_27_data_14490;
                        EfID effectId = continual->m_effectId;
                        Vec3f dir = diff * (1.0f / length);
                        Vec3f rot(0.0f, 0.0f, 0.0f);
                        Vec3f scale(1.0f, 1.0f, 1.0f);
                        while (distance <= length) {
                            Vec3f effectPos;
                            Vec3fAdd(&effectPos, &prevPos, &(dir * distance));
                            g_ecMgr->setEffect(effectId, &effectPos, &rot, &scale);
                            distance += step;
                            if (--count < 0) {
                                OSReport("not enough continual effect.\n");
                                break;
                            }
                        }
                    }
                    continual->unkC = length - (distance - step);
                }
                g_ecMgr->popCurrentGroup();
            }
        }
        for (int i = m_times->size() - 1; i >= 0; i--) {
            if (m_times->at(i).m_frame > 0) {
                if (m_times->at(i).update(m_moduleAccesser) == true) {
                    m_times->erase(i);
                }
            }
        }
        num = static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size();
        for (int i = 0; i < num; i++) {
            static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(i).m_frame += 1.0f;
        }
        if (isEndCommon()) {
            unk74 = -1;
            while (isEndCommon() && static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size() != 0) {
                soEffectCommonPreserver preserver = static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(0);
                static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).shift();
                unk74 = -1;
                reqCommon(preserver.m_index, preserver.m_frame);
            }
        }
        u32 slow = static_cast<u8>(m_moduleAccesser->getSlowModule().getMag());
        if (unk134 != slow) {
            fn_800610BC(g_ecMgr, m_groupId, 0xFFFF00, slow);
            unk134 = slow;
        }
    }
}

u32 soEffectModuleImpl::req(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32 group, int anmIndex) {
    Vec3f effectScale(scale, scale, scale);
    float ownScale = m_moduleAccesser->getPostureModule().getScale();
    (this->*unk128)(m_groupId | group);
    if (anmIndex >= 0) {
        g_ecMgr->preSetAnmIdx(0, 0, 0, 0, anmIndex, 0);
    }
    if (m_isSyncScale == true && 1.0f != ownScale) {
        Vec3fScale(&effectScale, &effectScale, ownScale);
    }
    u32 handle = g_ecMgr->setEffect(effectID, pos, rot, &effectScale);
    if (handle != 0 && unk134 != 1) {
        g_ecMgr->setSlowRate(handle, unk134);
    }
    g_ecMgr->popCurrentGroup();
    g_ecMgr->preSetAnmIdx(0, 0, 0, 0, 0, 0);
    return handle;
}

u32 soEffectModuleImpl::req(EfID effectID, int nodeId, const int* lineId, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* posRange, const Vec3f* rotRange, bool follow, u32 group) {
    u32 handle = 0;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        Vec3f effectPos;
        Vec3f effectRot;
        Vec3f nodePos;
        Vec3f nodeOffset;
        Vec3f effectScale(scale, scale, scale);
        float ownScale = m_moduleAccesser->getPostureModule().getScale();
        effectPos = *pos;
        effectPos.m_x += posRange->m_x * randf() - 0.5f * posRange->m_x;
        effectPos.m_y += posRange->m_y * randf() - 0.5f * posRange->m_y;
        effectPos.m_z += posRange->m_z * randf() - 0.5f * posRange->m_z;
        effectRot = *rot;
        effectRot.m_x += rotRange->m_x * randf() - 0.5f * rotRange->m_x;
        effectRot.m_y += rotRange->m_y * randf() - 0.5f * rotRange->m_y;
        effectRot.m_z += rotRange->m_z * randf() - 0.5f * rotRange->m_z;
        Vec3fScale(&effectRot, &effectRot, 0.017453292f);
        nodeId = jj_97D84::fn_27_97D84(this, nodeId, &nodeOffset);
        Vec3fAdd(&effectPos, &effectPos, &nodeOffset);
        if (m_isSyncScale == true && 1.0f != ownScale) {
            Vec3fScale(&effectScale, &effectScale, ownScale);
        }
        if (follow) {
            Matrix localMtx(true);
            Matrix nodeMtx(true);
            Vec3f mtxScale(scale, scale, scale);
            localMtx.setSRT(mtxScale, effectRot, effectPos);
            m_moduleAccesser->getModelModule().getNodeGlobalMtx(nodeId, &nodeMtx, false);
            nodeMtx.mul(&localMtx, &nodeMtx);
            float z = nodeMtx.m[2][3];
            float y = nodeMtx.m[1][3];
            float x = nodeMtx.m[0][3];
            effectPos.m_x = x;
            effectPos.m_y = y;
            effectPos.m_z = z;
            nodeMtx.getRotate(&effectRot);
        } else {
            float lr = m_moduleAccesser->getPostureModule().getLr();
            effectPos.m_x *= lr;
            if (m_isSyncScale == true && 1.0f != ownScale) {
                Vec3fScale(&effectPos, &effectPos, ownScale);
            }
            soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
            if (static_cast<u32>(*lineId) == 0xFFFF && fn_8005F220(g_ecMgr, effectID) && groundModule.isTouch(fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF, 0)) {
                nodePos = groundModule.getCorrectPos(0);
            } else {
                nodePos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false);
            }
            Vec3fAdd(&effectPos, &effectPos, &nodePos);
            effectRot.m_y += 1.5707964f * lr;
        }
        (this->*unk128)(m_groupId | group);
        if (fn_8005F194(g_ecMgr, effectID)) {
            if (static_cast<u32>(*lineId) != 0xFFFF) {
                grCollisionLineWork lineWork;
                // MATCH-ONLY: the volatile read keeps the native second load of the line id.
                u32 line = *static_cast<const volatile int*>(lineId);
                bool isValid = false;
                if (grCollision::getLineWork(&line, &lineWork)) {
                    bool hasLine = (lineWork.m_collisionLine != NULL && lineWork.m_collisionJoint != NULL && lineWork.m_collision != NULL) ? true : false;
                    if (hasLine) {
                        isValid = true;
                    }
                }
                if (isValid) {
                    float lr = m_moduleAccesser->getPostureModule().getLr();
                    Vec2f normal = lineWork.getNormalVec();
                    normal.normalize();
                    float angle = atan2f(normal.m_x, normal.m_y);
                    if (static_cast<int>(rot->m_y) == 180) {
                        effectRot.m_x += angle * -lr;
                    } else {
                        effectRot.m_x += angle * lr;
                    }
                    if (!follow) {
                        Vec3f diff;
                        diff = effectPos - nodePos;
                        effectPos.m_x = diff.m_x * normal.m_y - diff.m_y * normal.m_x;
                        effectPos.m_y = diff.m_y * normal.m_y - diff.m_x * normal.m_x;
                        effectPos.m_z = diff.m_z;
                        Vec3fAdd(&effectPos, &effectPos, &nodePos);
                    }
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                    g_ecMgr->setGroundAttach(handle, &lineWork);
                } else {
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                }
            } else {
                soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
                int touchMask = fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF;
                if (groundModule.isTouch(touchMask, 0)) {
                    float lr = m_moduleAccesser->getPostureModule().getLr();
                    Vec2f normal = groundModule.getTouchNormal(touchMask, 0);
                    float angle = atan2f(normal.m_x, normal.m_y);
                    if (static_cast<int>(rot->m_y) == 180) {
                        effectRot.m_x += angle * -lr;
                    } else {
                        effectRot.m_x += angle * lr;
                    }
                    if (!follow) {
                        Vec3f diff;
                        diff = effectPos - nodePos;
                        effectPos.m_x = diff.m_x * normal.m_y - diff.m_y * normal.m_x;
                        effectPos.m_y = diff.m_y * normal.m_y - diff.m_x * normal.m_x;
                        effectPos.m_z = diff.m_z;
                        Vec3fAdd(&effectPos, &effectPos, &nodePos);
                    }
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                    g_ecMgr->setGroundAttach(handle, &groundModule);
                } else {
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                }
            }
        } else {
            handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
        }
        if (handle != 0 && unk134 != 1) {
            g_ecMgr->setSlowRate(handle, unk134);
        }
        g_ecMgr->popCurrentGroup();
    }
    return handle;
}

u32 soEffectModuleImpl::reqAttachGround(EfID effectID, const int* lineId, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* rotRange, u32 group) {
    Vec3f effectRot;
    Vec3f effectScale(scale, scale, scale);
    float ownScale = m_moduleAccesser->getPostureModule().getScale();
    effectRot = *rot;
    effectRot.m_x += rotRange->m_x * randf() - 0.5f * rotRange->m_x;
    effectRot.m_y += rotRange->m_y * randf() - 0.5f * rotRange->m_y;
    effectRot.m_z += rotRange->m_z * randf() - 0.5f * rotRange->m_z;
    Vec3fScale(&effectRot, &effectRot, 0.017453292f);
    if (m_isSyncScale == true && 1.0f != ownScale) {
        Vec3fScale(&effectScale, &effectScale, ownScale);
    }
    (this->*unk128)(m_groupId | group);
    grCollisionLineWork lineWork;
    u32 line = *lineId;
    grCollision::getLineWork(&line, &lineWork);
    u32 handle = g_ecMgr->setEffect(effectID, pos, &effectRot, &effectScale);
    g_ecMgr->setGroundAttach(handle, &lineWork);
    g_ecMgr->popCurrentGroup();
    return handle;
}

u32 soEffectModuleImpl::reqFollow(EfID effectID, int nodeId, const Vec3f* pos, const Vec3f* rot, float scale, bool isLr, u32 group, u32 effectIDAdd, int anmIndex) {
    u32 handle = 0;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        // MATCH-ONLY: a variable keeps the native run-time division, assigned here so pi stays first in the literal pool.
        float degrees;
        Vec3f effectRot = *rot * 3.1415927f * (1.0f / (degrees = 180.0f));
        Vec3f offset(*pos);
        Vec3f effectScale(scale, scale, scale);
        float ownScale = m_moduleAccesser->getPostureModule().getScale();
        effectID = static_cast<EfID>(effectID + effectIDAdd);
        if (isLr) {
            effectRot.m_y += 1.5707964f * m_moduleAccesser->getPostureModule().getLr();
            if (m_isSyncScale == true && 1.0f != ownScale) {
                Vec3fScale(&effectScale, &effectScale, ownScale);
            }
        }
        (this->*unk128)(m_groupId | (group | 4));
        Vec3f nodeOffset;
        nodeId = m_moduleAccesser->getModelModule().getRealNodeId(jj_97D84::fn_27_97D84(this, nodeId, &nodeOffset));
        Vec3fAdd(&nodeOffset, &nodeOffset, &offset);
        Matrix nodeMtx(true);
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(nodeId, &nodeMtx, false);
        if (fn_8005F194(g_ecMgr, effectID)) {
            soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
            int touchMask = fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF;
            if (groundModule.isTouch(touchMask, 0)) {
                float lr = m_moduleAccesser->getPostureModule().getLr();
                Vec2f normal = groundModule.getTouchNormal(touchMask, 0);
                float angle = atan2f(normal.m_x, normal.m_y);
                if (static_cast<int>(rot->m_y) == 180) {
                    effectRot.m_x += angle * -lr;
                } else {
                    effectRot.m_x += angle * lr;
                }
            }
        }
        if (anmIndex >= 0) {
            g_ecMgr->preSetAnmIdx(0, 0, 0, 0, anmIndex, 0);
        }
        handle = g_ecMgr->setEffect(effectID, &nodeOffset, &effectRot, &effectScale);
        if (handle != 0) {
            ecMgr* effectManager = g_ecMgr;
            effectManager->setParent(handle, m_moduleAccesser->getModelModule().getScnMdl(), static_cast<u16>(nodeId), isLr);
            if (unk134 != 1) {
                g_ecMgr->setSlowRate(handle, unk134);
            }
            if (!m_isWhole) {
                g_ecMgr->setVisible(handle, false);
            }
        }
        g_ecMgr->popCurrentGroup();
        g_ecMgr->preSetAnmIdx(0, 0, 0, 0, 0, 0);
    }
    return handle;
}

int soEffectModuleImpl::reqContinual(EfID effectID, float interval, int nodeId, u32 flags, u32 index) {
    int slot = index;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        if (slot == -1) {
            for (slot = 0; slot < m_continuals->size(); slot++) {
                if (!m_continuals->at(slot).m_isActive) {
                    break;
                }
            }
        }
        if (slot < 0 || slot >= m_continuals->size()) {
            return -1;
        }
        Vec3f rot;
        nodeId = jj_97D84::fn_27_97D84(this, nodeId, &rot);
        m_continuals->at(slot).active(effectID, nodeId, interval, (flags & 1) ? true : false);
        if (unk135_1 == true) {
            m_continuals->at(slot).update(m_moduleAccesser);
            Vec3f pos(m_continuals->at(slot).m_pos);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            u32 handle = g_ecMgr->setEffect(effectID, &pos, &rot, &scale);
            if (handle != 0 && unk134 != 1) {
                g_ecMgr->setSlowRate(handle, unk134);
            }
        }
    }
    return slot;
}

int soEffectModuleImpl::reqAfterImage(int nodeID1, int nodeID2, int p3, int p4, Vec3f* offset1, Vec3f* offset2, u32 group, EfID effectId, int nodeIndex, Vec3f* pos, Vec3f* rot, float scale, u8 p13, u8 p14, float p15) {
    nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
    Vec3f effectRot = *rot * 3.1415927f / 180.0f;
    (this->*unk128)(m_groupId | (group | 4));
    int node1 = m_moduleAccesser->getModelModule().getRealNodeId(nodeID1);
    int node2 = m_moduleAccesser->getModelModule().getRealNodeId(nodeID2);
    u32 handle = fn_80061160(g_ecMgr, p4, p3, scnMdl, node1, node2, p13, p14, p15);
    g_ecMgr->m_traceMgr.setOffset(handle, *offset1, *offset2);
    g_ecMgr->m_traceMgr.setAttachEffect(handle, effectId, scnMdl, static_cast<u16>(nodeIndex), pos, &effectRot, &Vec3f(scale, scale, scale));
    g_ecMgr->popCurrentGroup();
    return handle;
}

void soEffectModuleImpl::ignoreScaleZ(bool ignore) {
    if (ignore == true) {
        if (unk128 == &soEffectModuleImpl::pushGroupScaleZ) {
            unk128 = &soEffectModuleImpl::pushGroupIgnoreScaleZ;
        }
    } else {
        if (unk128 == &soEffectModuleImpl::pushGroupIgnoreScaleZ) {
            unk128 = &soEffectModuleImpl::pushGroupScaleZ;
        }
    }
}

void soEffectModuleImpl::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, const soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (!attackModule->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute)->m_noTransaction) {
        Vec3f pos;
        Vec3f rot(0.0f, 0.0f, 0.0f);
        pos = collisionLog->m_pos;
        req(static_cast<EfID>(m_shieldEffect), &pos, &rot, 1.0f, 0, -1);
    }
}

void soEffectModuleImpl::notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, const soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) {
    if (searchModule->getData(collisionLog->m_collsionIndex)->m_unk14f) {
        Vec3f pos;
        Vec3f rot(0.0f, 0.0f, 0.0f);
        pos = collisionLog->m_pos;
        req(static_cast<EfID>(m_shieldEffect), &pos, &rot, 1.0f, 0, -1);
    }
}

void soEffectModuleImpl::activate() {
    removeAllAfterImage(0, 0);
    removeAllContinual();
    removeAllTime();
    unk135_0 = false;
    unk54 = 0;
    unk135_2 = false;
    unk64 = 0;
    m_isSyncVisibility = true;
    unk74 = -1;
    unk134 = true;
}

void soEffectModuleImpl::pushGroup(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
}

void soEffectModuleImpl::reqTime(EfID effectID, int frame, Vec3f* pos, Vec3f* rot, float scale, u32 p6) {
    u32 handle = req(effectID, pos, rot, scale, p6, -1);
    if (handle != 0) {
        soEffectTime time;
        time.set(effectID, handle, frame);
        m_times->push(time);
    }
}

void soEffectModuleImpl::reqTimeFollow(EfID effectID, int nodeId, int frame, Vec3f* pos, Vec3f* rot, float scale, u32 p7) {
    u32 handle = reqFollow(effectID, nodeId, pos, rot, scale, false, p7, 0, -1);
    if (handle != 0) {
        soEffectTime time;
        time.set(effectID, handle, frame);
        m_times->push(time);
    }
}

void soEffectModuleImpl::removeContinual(u32 index) {
    soEffectContinual& continual = m_continuals->at(index);
    continual.m_isActive = false;
}

void soEffectModuleImpl::removeAllContinual() {
    int num = m_continuals->size();
    for (int i = 0; i < num; i++) {
        if (m_continuals->at(i).m_isActive == true) {
            m_continuals->at(i).m_isActive = false;
        }
    }
}

void soEffectModuleImpl::removeTime(int effectID) {
    for (int i = m_times->size() - 1; i >= 0; i--) {
        if (effectID == m_times->at(i).m_effectId) {
            m_times->at(i).end();
            m_times->erase(i);
        }
    }
}

void soEffectModuleImpl::removeAllTime() {
    int num = m_times->size();
    for (int i = 0; i < num; i++) {
        if (m_times->at(i).m_frame > 0) {
            m_times->at(i).end();
        }
    }
    m_times->clear();
}

void soEffectModuleImpl::remove(int handle) {
    g_ecMgr->endEffect(handle);
}

void soEffectModuleImpl::kill(int handle, bool p2, bool p3) {
    g_ecMgr->killEffect(handle, p2, p3);
}

void soEffectModuleImpl::setPos(int handle, Vec3f* pos) {
    g_ecMgr->setPos(handle, pos);
}

void soEffectModuleImpl::setRot(int handle, Vec3f* rot) {
    g_ecMgr->setRot(handle, rot);
}

void soEffectModuleImpl::setVisible(int handle, bool isVisible) {
    g_ecMgr->setVisible(handle, isVisible);
}

void soEffectModuleImpl::setScale(int handle, Vec3f* scale) {
    g_ecMgr->setScl(handle, scale);
}

bool soEffectModuleImpl::isExistEffect(int handle) {
    return g_ecMgr->isExistEffect(handle);
}

bool soEffectModuleImpl::isObserv(char unk1) {
    return unk1 == 0x11;
}

void soEffectModuleImpl::notifyEventDestructInstance(soModuleAccesser* moduleAccesser) {
    killAll(4, true, true);
}

void soEffectModuleImpl::setShieldEffect(int shieldEffect) {
    m_shieldEffect = shieldEffect;
}

bool soEffectModuleImpl::isSyncScale() {
    return m_isSyncScale;
}

void soEffectModuleImpl::setSyncScale(bool sync) {
    m_isSyncScale = sync;
}

bool soEffectModuleImpl::isSyncVisibility() {
    return m_isSyncVisibility;
}

void soEffectModuleImpl::setSyncVisibility(bool sync) {
    m_isSyncVisibility = sync;
}

u32 soEffectModuleImpl::req2D(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32 group) {
    g_ecMgr->preSet2dScene(true);
    u32 handle = req(effectID, pos, rot, scale, group, -1);
    g_ecMgr->preSet2dScene(false);
    return handle;
}

u32 soEffectModuleImpl::req(EfID effectID, int node, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool follow, u32 group) {
    int handle = 0xFFFF;
    return req(effectID, node, &handle, pos, rot, scale, posRange, rotRange, follow, group);
}

void soEffectModuleImpl::reqPause(bool pause) {
    if (pause) {
        if (!unk135_0) {
            g_ecMgr->pauseEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(true, m_groupId | 2, -1);
            unk135_0 = true;
        }
    } else if (!m_moduleAccesser->getStopModule().isStop() && unk135_0 == true) {
        g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
        ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
        unk135_0 = false;
    }
    unk135_2 = pause;
}

void soEffectModuleImpl::begin() {
    unk135_1 = false;
    if (m_moduleAccesser->getStopModule().isSpecialStop()) {
        if (!unk135_2 && unk135_0 == true) {
            g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
            unk135_0 = false;
        }
    } else if (m_moduleAccesser->getStopModule().isStop() || unk135_2 == true) {
        if (!unk135_0) {
            g_ecMgr->pauseEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(true, m_groupId | 2, -1);
            unk135_0 = true;
        }
    } else if (unk135_0 == true) {
        g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
        ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
        unk135_0 = false;
    }
}

void soEffectModuleImpl::removeAll(u32 flags) {
    g_ecMgr->endEffectGroup(m_groupId | flags, flags | 0xFFFF00);
}

void soEffectModuleImpl::killKind(int effectKind, bool p2, bool p3) {
    g_ecMgr->killEffectGroup(m_groupId, 0xFFFF00, p2, p3, effectKind);
}

void soEffectModuleImpl::killAll(u32 flags, bool p2, bool p3) {
    g_ecMgr->killEffectGroup(m_groupId | flags, flags | 0xFFFF00, p2, p3, 0);
}

bool soEffectModuleImpl::removeAfterImage(int id, int p2) {
    return g_ecMgr->m_traceMgr.end(id, p2, 0);
}

void soEffectModuleImpl::removeAllAfterImage(u32 flags, int p2) {
    g_ecMgr->m_traceMgr.endGroup(m_groupId | flags, flags | 0xFFFF00, p2);
}

void soEffectModuleImpl::pushGroupIgnoreScaleZ(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
    g_ecMgr->setFlatMode(false);
}

void soEffectModuleImpl::pushGroupScaleZ(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
    g_ecMgr->setFlatMode(true);
}

void soEffectModuleImpl::clearScreen(int index, u32 frames) {
    reinterpret_cast<soEffectScreen*>(reinterpret_cast<char*>(this) + 0x124)->clear(index, frames);
}

bool soEffectModuleImpl::isEndCommon() {
    if (unk70 >= 0) {
        return m_moduleAccesser->getAnimCmdModule().getAnimCmdFrame(unk70);
    }
    return false;
}

void soEffectModuleImpl::resetCommon() {
    if (unk70 >= 0) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter3(unk70, 0, m_moduleAccesser);
    }
    commonEffects(this).clear();
    unk74 = -1;
}

bool soEffectModuleImpl::isExistCommon(int index) {
    if (unk74 != -1) {
        if (unk74 == index) {
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size(); i++) {
        if (static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(i).m_index == index) {
            return true;
        }
    }
    return false;
}

bool soEffectModuleImpl::removeCommonPreserver(int index) {
    soArrayListEnumerator<soEffectCommonPreserver, s8> enumerator;
    enumerator = m_commonEffects.getEnumerator();
    do {
        if (enumerator.getCurrent().m_index == index) {
            m_commonEffects.erase(enumerator);
            return true;
        }
    } while (enumerator.next());
    return false;
}

void soEffectModuleImpl::removeCommon(int index) {
    if (index == unk74) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter3(unk70, 0, m_moduleAccesser);
        unk74 = -1;
    }
    while (removeCommonPreserver(index)) {
    }
}

template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::size() const;
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::capacity() const;
template bool soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::isFull() const;
template bool soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::isNull() const;
template soEffectModuleImpl::soEffectCommonPreserver& soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::at(s32);
template const soEffectModuleImpl::soEffectCommonPreserver& soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::at(s32) const;
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::shift();
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::pop();
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::clear();
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::unshift(soEffectModuleImpl::soEffectCommonPreserver const&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::push(soEffectModuleImpl::soEffectCommonPreserver const&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::insert(s32, soEffectModuleImpl::soEffectCommonPreserver const&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::erase(s32);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::set(s32, soEffectModuleImpl::soEffectCommonPreserver const&, s32);
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::shiftFreeArrayIndex(s32);
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::getArrayIndex(s32) const;
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::insertSub(s32, s32);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::eraseSub(s32);
template <typename T>
inline soArray<T>::~soArray() { }
template <typename T>
inline soArrayContractible<T>::~soArrayContractible() { }
template <typename T>
inline soArrayFixed<T>::~soArrayFixed() { }
template soArray<soEffectModuleImpl::soEffectCommonPreserver>::~soArray();
template soArrayContractible<soEffectModuleImpl::soEffectCommonPreserver>::~soArrayContractible();
template soArrayFixed<soEffectModuleImpl::soEffectCommonPreserver>::~soArrayFixed();
template <typename ElementTy, typename IndexTy>
soArrayListUnit<ElementTy, IndexTy>::soArrayListUnit() : m_inUse(false), m_prev(End), m_next(End) { }
template soArrayListUnit<soEffectModuleImpl::soEffectCommonPreserver, s8>::soArrayListUnit();
template <typename T>
void soEventObserver<T>::addObserver(s16, s8) { }
template void soEventObserver<soCollisionShieldEventObserver>::addObserver(s16, s8);
template <typename T, s32 C>
soArrayList<T, C>::~soArrayList() { }
template soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::~soArrayList();
template class soArrayListEnumerator<soEffectModuleImpl::soEffectCommonPreserver, s8>;

#include <so/model/so_model_module_simple.h>
#include <so/event/so_event_system.h>
#include <so/so_instance_manager.h>
// TODO: clean up, give variables real names
namespace jj_978AC {
extern "C" char lbl_27_data_14FE8[];
extern "C" void* getInstance__13soEventSystemFv();
extern "C" void* getManager__13soEventSystemFl(void*, long);
extern "C" void __dl__FPv(void* p);

struct Sys {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual u32 f6(s16);
};

struct Mgr {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s16, s16);
};

extern "C" void* fn_27_978AC(void* p, s32 flag) {
    if (p != nullptr) {
        if (p != nullptr) {
            s16 id = *(s16*)((char*)p + 4);
            *(void**)p = (void*)lbl_27_data_14FE8;
            Sys* sys = (Sys*)getInstance__13soEventSystemFv();
            u32 result = sys->f6(id);
            if (result == 1U) {
                Mgr* mgr = (Mgr*)getManager__13soEventSystemFl(getInstance__13soEventSystemFv(), *(s16*)((char*)p + 4));
                mgr->f3(*(s16*)((char*)p + 6), *(s16*)((char*)p + 8));
            }
            *(s16*)((char*)p + 8) = -1;
            *(s16*)((char*)p + 4) = -1;
        }
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_97CE0 {
class soNullable {
public:
    virtual void isNull();                 // 0x08
    virtual void __dt__18soEffectModuleImplFv();            // 0x0c
    virtual void activate__18soEffectModuleImplFv();            // 0x10
    virtual void fn_27_97CE0();            // 0x14
    virtual void begin__18soEffectModuleImplFv();            // 0x18
    virtual void fn_27_98194();            // 0x1c
    virtual void fn_27_986B0();            // 0x20
    virtual void req2D__18soEffectModuleImplF4EfIDP5Vec3fP5Vec3ffUl();            // 0x24
    virtual void req__18soEffectModuleImplF4EfIDiP5Vec3fP5Vec3ffP5Vec3fP5Vec3fbUl();            // 0x28
    virtual void fn_27_98924();            // 0x2c
    virtual void fn_27_991C4();            // 0x30
    virtual void fn_27_993AC();            // 0x34
    virtual void fn_27_997C4();            // 0x38
    virtual void removeContinual__18soEffectModuleImplFUl();            // 0x3c
    virtual void removeAllContinual__18soEffectModuleImplFv();            // 0x40
    virtual void reqTime__18soEffectModuleImplF4EfIDiP5Vec3fP5Vec3ffUl();            // 0x44
    virtual void reqTimeFollow__18soEffectModuleImplF4EfIDiiP5Vec3fP5Vec3ffUl();            // 0x48
    virtual void removeTime__18soEffectModuleImplFi();            // 0x4c
    virtual void removeAllTime__18soEffectModuleImplFv();            // 0x50
    virtual void fn_27_99D88();            // 0x54
    virtual void remove__18soEffectModuleImplFi();            // 0x58
    virtual void removeAll__18soEffectModuleImplFUl();            // 0x5c
    virtual void kill__18soEffectModuleImplFibb();            // 0x60
    virtual void killKind__18soEffectModuleImplFibb();            // 0x64
    virtual void killAll__18soEffectModuleImplFUlbb(s32, s32, s32); // 0x68
    virtual void fn_27_99F08();            // 0x6c
    virtual void removeAfterImage__18soEffectModuleImplFii();            // 0x70
    virtual void removeAllAfterImage__18soEffectModuleImplFUli(s32, s32);    // 0x74
    virtual void setPos__18soEffectModuleImplFiP5Vec3f();            // 0x78
    virtual void setRot__18soEffectModuleImplFiP5Vec3f();            // 0x7c
    virtual void setScale__18soEffectModuleImplFiP5Vec3f();            // 0x80
    virtual void isExistEffect__18soEffectModuleImplFi();            // 0x84
    virtual void setVisible__18soEffectModuleImplFib();            // 0x88
    virtual void fn_27_9A158();            // 0x8c
    virtual void reqPause__18soEffectModuleImplFb();            // 0x90
    virtual void fn_27_9A1A4();            // 0x94
    virtual void clearScreen__18soEffectModuleImplFiUl();            // 0x98
    virtual void fn_27_9A1F4();            // 0x9c
    virtual void fn_27_9A380();            // 0xa0
    virtual void removeCommon__18soEffectModuleImplFi();            // 0xa4
    virtual void resetCommon__18soEffectModuleImplFv();            // 0xa8
};

extern "C" void clearAll__14soEffectScreenFv(void* p);

extern "C" void fn_27_97CE0(soNullable* self) {
    self->removeAllAfterImage__18soEffectModuleImplFUli(0, 0);
    self->removeAllContinual__18soEffectModuleImplFv();
    self->removeAllTime__18soEffectModuleImplFv();
    self->killAll__18soEffectModuleImplFUlbb(4, 1, 1);
    clearAll__14soEffectScreenFv(reinterpret_cast<char*>(self) + 0x124);
    self->resetCommon__18soEffectModuleImplFv();
}
}

// TODO: clean up, give variables real names
namespace jj_99D88 {
typedef unsigned int u32;

struct Vec3 {
    float x, y, z;
};

struct Entry {
    int id;
    Vec3 position;
    float value;
};

struct Entries {
    Entry* data;
    u32 count;
};

class Object {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void apply(int, int, Vec3*, Vec3*, int, int, int, float, int);

    char pad[0x5c];
    Entries* entries;
};

extern "C" const float lbl_27_rodata_C5C;

extern "C" void fn_27_99D88(Object* self, int arg1, int arg2) {
    if (self->entries) {
        for (u32 i = 0; i < self->entries->count; ++i) {
            Vec3 position;
            Vec3 zero = {
                lbl_27_rodata_C5C,
                lbl_27_rodata_C5C,
                lbl_27_rodata_C5C
            };
            Entry* entry = &self->entries->data[i];
            position.x = entry->position.x;
            position.y = entry->position.y;
            position.z = entry->position.z;
            self->apply(arg1, self->entries->data[i].id,
                        &position, &zero, 0, arg2, 0,
                        self->entries->data[i].value, -1);
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_9A158 {
typedef unsigned char u8;
typedef unsigned long u32;

struct Object {
    u8 pad0[0x48];
    u32 group;
    u8 pad4C[0x135 - 0x4C];
    u8 unused : 3;
    u8 visible : 1;
    u8 rest : 4;
};

extern "C" void setVisibleGroup__5ecMgrFUlbUlUl(ecMgr*, bool, u32, u32);

extern "C" void fn_27_9A158(Object* obj, bool visible) {
    if (obj->visible == visible) return;
    obj->visible = visible;
    setVisibleGroup__5ecMgrFUlbUlUl(g_ecMgr, obj->visible, obj->group | 4, 0x00FFFF04);
}
}

// TODO: clean up, give variables real names
namespace jj_9A1A4 {
struct Color {
    unsigned char r, g, b, a;
};

extern "C" void fill__14soEffectScreenFiiRC8_GXColorii(void*, int, int, Color, int, int);

extern "C" void fn_27_9A1A4(
    void* self, int arg1, int arg2, const Color& color, int arg4, int arg5)
{
    fill__14soEffectScreenFiiRC8_GXColorii(static_cast<char*>(self) + 0x124,
                arg1, arg2, color, arg4, arg5);
}
}

// TODO: clean up, give variables real names
namespace jj_9A1F4 {
extern "C" int checkDeadArea__12soGroundUtilFP5Vec3fff(void* pos, float radius, float ratio);
extern "C" float checkDeadDivisionRate__12soGroundUtilFP5Vec3f(void* self);

extern "C" float fn_27_9A1F4(void* unused_this, void* arg1, unsigned char* out, float farg0) {
    int dead = checkDeadArea__12soGroundUtilFP5Vec3fff(arg1, 0.0f, 0.0f);
    float res = checkDeadDivisionRate__12soGroundUtilFP5Vec3f(arg1);
    float ret = 0.0f;
    switch (dead) {
        case 2:
            if (res > (1.0f - farg0)) {
                *out = 1;
                ret = 1.3f;
            } else if (res < farg0) {
                *out = 1;
                ret = 1.7f;
            } else {
                *out = 0;
                ret = 1.5f;
            }
            break;
        case 3:
            if (res > (1.0f - farg0)) {
                *out = 1;
                ret = 0.7f;
            } else if (res < farg0) {
                *out = 1;
                ret = 0.3f;
            } else {
                *out = 0;
                ret = 0.5f;
            }
            break;
        case 0:
            *out = 0;
            ret = 1.0f;
            break;
        case 1:
            if (res < farg0) {
                *out = 1;
                ret = 0.2f;
            } else if (res > (1.0f - farg0)) {
                *out = 1;
                ret = 1.8f;
            } else {
                *out = 0;
            }
            break;
    }
    return ret;
}
}

// TODO: clean up, give variables real names
namespace jj_9A380 {
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" const float lbl_27_rodata_C58;

struct Accesser;
struct Modules;

class Module6C {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, const Accesser*, const Modules*, float);
    virtual void v5();
    virtual void v6(void*, void*, s32, float);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual float v13(void*);
};

class ModuleAC {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(u16, u8);
};

class Object78 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void*);
};

struct Entry {
    s32 field0;
    u16 field4;
    u8 field6;
    u8 field7;
};

struct Modules {
    char pad[0x6C];
    Module6C* module6c;
    char pad2[0x3C];
    ModuleAC* moduleac;
};

struct Accesser {
    char pad[0xD8];
    Modules* modules;
};

class Self {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual s32 v42(s32);

    char pad0[0x40];
    Accesser* m_accesser;
    char pad1[0x24];
    Entry* m_entries;
    void* m_0x70;
    s32 m_index;
    Object78 m_obj78;
};

struct Pair {
    s32 first;
    float second;
};

extern "C" void fn_27_9A380(Self* self, s32 arg1, float farg) {
    if (self->m_index == -1 ||
        self->m_entries[self->m_index].field4 <=
            self->m_entries[arg1].field4) {
        if (self->m_index != -1 &&
            self->m_entries[self->m_index].field7 != 0 &&
            self->v42(arg1) == 0) {
            float result = self->m_accesser->modules->module6c->v13(
                self->m_0x70);
            Pair p;
            p.first = self->m_index;
            p.second = result;
            self->m_obj78.v9(&p);
        }

        self->m_accesser->modules->module6c->v6(
            self->m_0x70, self->m_accesser, arg1, farg);

        const Accesser* accesser = self->m_accesser;
        const Modules* const modules = accesser->modules;
        modules->module6c->v4(
            self->m_0x70, accesser, modules, lbl_27_rodata_C58);

        self->m_index = arg1;
        self->m_accesser->modules->moduleac->v9(0);
        self->m_accesser->modules->moduleac->v15(
            self->m_entries[self->m_index].field4,
            self->m_entries[self->m_index].field6);
    } else if (self->m_entries[arg1].field7 != 0 &&
               self->v42(arg1) == 0) {
        Pair p;
        p.first = arg1;
        p.second = farg;
        self->m_obj78.v9(&p);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_9A96C {
extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long size, int heap);
void* __ct__21soEffectScreenManagerFv(void* p);
void req__21soEffectScreenManagerFPC13acAnimCmdConviUl(void* self, void* conv, s32 frame, s32 val);
extern void* g_soEffectScreenManager;
}

extern "C" void fn_27_9A96C(void* self, u32 index) {
    if (g_soEffectScreenManager == 0) {
        void* p = __nw__FUlQ25Heaps8HeapType(0x140, 2);
        if (p != 0) {
            p = __ct__21soEffectScreenManagerFv(p);
        }
        g_soEffectScreenManager = p;
    }
    char* table = *(char**)((char*)self + 0x120);
    req__21soEffectScreenManagerFPC13acAnimCmdConviUl(g_soEffectScreenManager, *(void**)(table + (index << 3)), (s32)*(u16*)(table + (index << 3) + 4), (s32)self);
}
}

// TODO: clean up, give variables real names
namespace jj_9A9F4 {
extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long size, int heap);
void* __ct__21soEffectScreenManagerFv(void* p);
void remove__21soEffectScreenManagerFPC13acAnimCmdConvUl(void* a, void* b, void* c);
extern void* g_soEffectScreenManager;
}

extern "C" void fn_27_9A9F4(void* self, u32 index) {
    if (g_soEffectScreenManager == 0) {
        void* p = __nw__FUlQ25Heaps8HeapType(0x140, 2);
        if (p != 0) {
            p = __ct__21soEffectScreenManagerFv(p);
        }
        g_soEffectScreenManager = p;
    }
    char* table = *(char**)((char*)self + 0x120);
    remove__21soEffectScreenManagerFPC13acAnimCmdConvUl(g_soEffectScreenManager, *(void**)(table + (index << 3)), self);
}
}

// HYPOTHESIS: the attribute parameter set holds three request records (a flag that keeps the command's own effect and
// the effect of the touched ground); the anim commands 0x1a, 0x1b and 0x1c each read one of them.
struct soEffectCollisionAttrView {
    u8 _0[0xc];
    bool unk0C;
    EfID unk10;
    u8 _14[0x24 - 0x14];
    bool unk24;
    EfID unk28;
    u8 _2c[0x3c - 0x2c];
    bool unk3C;
    EfID unk40;
};

// HYPOTHESIS: the local names. MATCH-ONLY: the effect ids are s32 (the type getIntData returns) and the after-image
// command declares its locals ahead of the reads; the other forms move the callee-saved registers.
bool soEffectModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x21) {
        return false;
    }
    s32 type = acmd->getType();
    switch (type) {
    case 0:
    case 0x1a:
    case 0x1b:
    case 0x1c: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        float scale;
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f posRange;
        posRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rotRange;
        rotRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        bool isFollow = arg.getBoolData();
        if (type == 0x1a) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk10, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk0C) {
                    effect = 0;
                }
            }
        } else if (type == 0x1b) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk28, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk24) {
                    effect = 0;
                }
            }
        } else if (type == 0x1c) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk40, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk3C) {
                    effect = 0;
                }
            }
        }
        req(static_cast<EfID>(effect), node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
        return true;
    }
    case 8:
    case 0xe:
    case 0xf: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float randomScale = 0.0f;
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node;
        if (type == 8 || type == 0xf) {
            node = moduleAccesser->getModelModule().getNodeId(arg.getStringData());
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (type == 0xe || type == 0xf) {
            randomScale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f posRange;
        posRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rotRange;
        rotRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        bool isFollow = arg.getBoolData();
        if (type == 0xe || type == 0xf) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float random;
            if (arg.getArgType() == 1) {
                random = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                random = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (0.0f != randomScale) {
                scale += randomScale * random;
            }
        }
        req(static_cast<EfID>(effect), node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
        return true;
    }
    case 1:
    case 2:
    case 9:
    case 0xa:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x19: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float randomScale = 0.0f;
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node;
        if (type == 9 || type == 0xa || type == 0x12 || type == 0x13) {
            node = moduleAccesser->getModelModule().getNodeId(arg.getStringData());
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13) {
            randomScale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        bool isSyncVisibility = arg.getBoolData();
        if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float random;
            if (arg.getArgType() == 1) {
                random = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                random = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (0.0f != randomScale) {
                scale += randomScale * random;
            }
        }
        u32 idAdd = 0;
        int index = -1;
        acShiftCmdArg(args);
        if (!args.isEmpty()) {
            arg = acGetCmdArg(args, 0);
            if (arg.getArgType() == 0) {
                idAdd = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                idAdd = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
            acShiftCmdArg(args);
            if (!args.isEmpty()) {
                arg = acGetCmdArg(args, 0);
                if (arg.getArgType() == 0) {
                    index = arg.getIntData();
                } else if (arg.getArgType() == 5) {
                    index = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
                }
            }
        }
        u32 flags = (type == 0x19) ? 0 : 2;
        if (isSyncVisibility == true) {
            flags |= 1;
        }
        bool isLr = false;
        if (type == 2 || type == 0xa || type == 0x11 || type == 0x13) {
            isLr = true;
        }
        reqFollow(static_cast<EfID>(effect), node, &pos, &rot, scale, isLr, flags, idAdd, index);
        return true;
    }
    case 3:
    case 4: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int p3;
        int p4;
        int nodeID1;
        int nodeID2;
        bool isSync;
        s32 effect;
        int nodeIndex;
        u8 p13;
        u8 p14;
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float p15 = 1.0f;
        p13 = 0;
        p14 = 0;
        p3 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        p4 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeID1 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f offset1;
        offset1.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset1.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset1.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeID2 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f offset2;
        offset2.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset2.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset2.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        isSync = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeIndex = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f pos;
        pos.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        pos.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        pos.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        scale = arg.getFloatData();
        if (type == 4) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p13 = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p14 = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p15 = arg.getFloatData();
        }
        u32 flags = 2;
        if (isSync == true) {
            flags |= 1;
        }
        reqAfterImage(nodeID1, nodeID2, p3, p4, &offset1, &offset2, flags, static_cast<EfID>(effect), nodeIndex, &pos, &rot, scale, p13, p14, p15);
        return true;
    }
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeAllAfterImage(0, acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 6:
        soEffectModuleImpl::reqPause(true);
        return true;
    case 7:
        soEffectModuleImpl::reqPause(false);
        return true;
    case 0xb:
    case 0xc: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        EfID effect = (EfID)acGetCmdArg(args, 1).getIntData();
        int node;
        if (type == 0xc) {
            soModelModule& modelModule = moduleAccesser->getModelModule();
            node = modelModule.getNodeId(acGetCmdArg(args, 2).getStringData());
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = acGetCmdArg(args, 2).getIntData();
        }
        float interval = acGetCmdArg(args, 3).getFloatData();
        u32 flags = 2;
        if (acGetCmdArg(args, 4).getBoolData() == true) {
            flags |= 1;
        }
        reqContinual(effect, interval, node, flags, index);
        return true;
    }
    case 0xd: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        if (index == -1) {
            removeAllContinual();
        } else {
            removeContinual(index);
        }
        return true;
    }
    case 0x14: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int flags = acGetCmdArg(args, 0).getIntData();
        bool p2;
        if (acGetCmdArg(args, 1).getArgType() == 3) {
            p2 = acGetCmdArg(args, 1).getBoolData();
        } else {
            return true;
        }
        killAll(flags, p2, true);
        return true;
    }
    case 0x15: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int kind = acGetCmdArg(args, 0).getIntData();
        bool p2 = acGetCmdArg(args, 1).getBoolData();
        bool p3 = acGetCmdArg(args, 2).getBoolData();
        if (static_cast<const soArrayFixed<const acCmdArgConv>&>(args).size() == 4) {
            acCmdArg arg = acGetCmdArg(args, 3);
            if (arg.getArgType() == 0) {
                kind += arg.getIntData();
            } else if (arg.getArgType() == 5) {
                kind += soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        }
        g_ecMgr->killEffectGroup(m_groupId, 0xFFFF00, p2, p3, kind);
        return true;
    }
    case 0x16: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        int handle;
        if (arg.getArgType() == 5) {
            handle = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        remove(handle);
        return true;
    }
    case 0x1d: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeAll(acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 0x1e: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        float frame = 0.0f;
        if (acmd->getArgNum() > 1) {
            frame = acGetCmdArg(args, 1).getFloatData();
        }
        reqCommon(index, frame);
        return true;
    }
    case 0x1f: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeCommon(acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 0x20:
        resetCommon();
        return true;
    default:
        return m_screen.notifyEventAnimCmd(acmd, moduleAccesser) == 1;
    }
}

// TODO: clean up, give variables real names
namespace jj_9E700 {
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" const float lbl_27_rodata_C5C;

struct Rec {
    char pad[0x28];
    u8 f28;
    char pad2;
    u8 f2a;
};

class Sub {
public:
    virtual void v0();
    virtual Rec* at(int i);
    virtual void v2();
    virtual int count();
};

class Inner {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int a, void* b, int c, float d);
};

struct Ext {
    char pad[0x6c];
    Inner* p6c;
};

struct Mid {
    char pad[0xd8];
    Ext* ext;
};

struct Entry8 {
    char pad[6];
    u8 flag;
    char pad2;
};

struct Arg {
    char pad[0xc];
    u32 flags;
};

class Self {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24(int, int, int);
    virtual void s25();
    virtual void s26();
    virtual void s27(int, int);

    char pad0[0x44 - 4];
    Mid* f44;
    char pad1[0x4c - 0x48];
    Sub* f4c;
    char pad2[0x6c - 0x50];
    Entry8* f6c;
    int f70;
    int f74;
};

extern "C" void fn_27_9E700(Self* self, int a, int b, const Arg* arg) {
    if (!((arg->flags >> 5) & 1)) {
        self->s24(1, 0, 1);
        self->s27(1, 0);
        int n = self->f4c->count();
        for (int i = 0; i < n; i++) {
            if (self->f4c->at(i)->f28 == 1) {
                if (self->f4c->at(i)->f2a == 1) {
                    self->f4c->at(i)->f28 = 0;
                }
            }
        }
        int idx = self->f74;
        if (idx != -1 && self->f6c[idx].flag == 1) {
            Mid* m = self->f44;
            Inner* in = m->ext->p6c;
            in->v6(self->f70, m, -1, lbl_27_rodata_C5C);
            self->f74 = -1;
        }
    }
}
}

void soCollisionShieldEventObserver::addObserver(short param1, s8 param2) {
    addObserverSub(param1, this, param2);
}

void soEffectModuleImpl::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (collisionLog->m_kind) {
    case 0:
        if ((u8)collisionLog->_40 == 1) {
            // HYPOTHESIS: a plain hit kind of 1 spawns effect 0x20 at the hit position.
            Vec3f pos;
            Vec3f rot(0.0f, 0.0f, 0.0f);
            pos = collisionLog->m_pos;
            req(static_cast<EfID>(0x20), &pos, &rot, 1.0f, 0, -1);
        }
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_9FA14 {
extern "C" void isObserv__18soEffectModuleImplFc(void*);

extern "C" void fn_27_9FA14(void* self) {
    isObserv__18soEffectModuleImplFc(reinterpret_cast<u8*>(self) - 0x8);
}
}

// TODO: clean up, give variables real names
namespace jj_9FA1C {
extern "C" void fn_27_9E700(void*);

extern "C" void fn_27_9FA1C(void* self) {
    fn_27_9E700(reinterpret_cast<u8*>(self) - 0x14);
}
}

// TODO: clean up, give variables real names
namespace jj_9FA24 {
extern "C" void notifyEventDestructInstance__18soEffectModuleImplFP16soModuleAccesser(void*);

extern "C" void fn_27_9FA24(void* self) {
    notifyEventDestructInstance__18soEffectModuleImplFP16soModuleAccesser(reinterpret_cast<u8*>(self) - 0x20);
}
}

// TODO: clean up, give variables real names
namespace jj_9FA2C {
extern "C" void notifyEventCollisionAttack__18soEffectModuleImplFfPC14soCollisionLogP16soModuleAccesser(void*);

extern "C" void fn_27_9FA2C(void* self) {
    notifyEventCollisionAttack__18soEffectModuleImplFfPC14soCollisionLogP16soModuleAccesser(reinterpret_cast<u8*>(self) - 0x2c);
}
}

// TODO: clean up, give variables real names
namespace jj_9FA34 {
extern "C" void notifyEventCollisionShieldSearch__18soEffectModuleImplFP23soCollisionSearchModulePC14soCollisionLogUlP16soModuleAccesser(void*);

extern "C" void fn_27_9FA34(void* self) {
    notifyEventCollisionShieldSearch__18soEffectModuleImplFP23soCollisionSearchModulePC14soCollisionLogUlP16soModuleAccesser(reinterpret_cast<u8*>(self) - 0x38);
}
}

// TODO: clean up, give variables real names
namespace jj_9FA3C {
extern "C" void notifyEventCollisionShield__18soEffectModuleImplFP23soCollisionAttackModulefPC14soCollisionLogiffP16soModuleAccesser(void*);

extern "C" void fn_27_9FA3C(void* self) {
    notifyEventCollisionShield__18soEffectModuleImplFP23soCollisionAttackModulefPC14soCollisionLogiffP16soModuleAccesser(reinterpret_cast<u8*>(self) - 0x38);
}
}

soEffectModuleImpl::~soEffectModuleImpl() {
    deactivate();
}

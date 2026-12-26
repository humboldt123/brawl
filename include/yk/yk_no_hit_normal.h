#pragma once

// A stage gimmick's hit object: a Yakumono that owns one attack module built by a soCollisionAttackModuleBuilder (the
// "NoHit" in the original name means it has no hit module of its own, only the attack module). The attack and hit X
// positions are read from work arrays the gimmick provides.

#include <so/collision/so_collision_attack_module_impl.h>
#include <yk/yakumono.h>

// sora_melee's null module singletons the base constructor wants (names unknown).
extern u8 g_soCollisionHitModuleNull[];
extern u8 g_soDamageModuleNull[];
extern u8 g_soAreaModuleNull[];
extern u8 g_soSoundModuleNull[];
extern soEventObserverRegistrationDesc* lbl_27_data_54C60;

// HYPOTHESIS: the runtime type tag of nw4r's ScnMdl in main (sora_melee casts a G3dObj with it).
extern int TYPE_NAME__Q34nw4r3g3d6ScnMdl[];

// Stand-in for nw4r::g3d::G3dObj::DynamicCast<ScnMdl>(): the type tag is a one-word object passed by reference, so it
// lives in a stack slot of the caller. HYPOTHESIS: the names (nw4r calls the tag G3dObj::TypeObj).
struct ykTypeObj {
    int* m_typeInfo;
    ykTypeObj(int* typeInfo) : m_typeInfo(typeInfo) { }
};
static inline u32 ykIsDerivedFrom(nw4r::g3d::ScnMdl* obj, const ykTypeObj& type) {
    return obj->IsDerivedFrom((int*)&type);
}
static inline nw4r::g3d::ScnMdl* ykDynamicCastScnMdl(nw4r::g3d::ScnMdl* obj) {
    return (obj != NULL && ykIsDerivedFrom(obj, ykTypeObj(TYPE_NAME__Q34nw4r3g3d6ScnMdl))) ? obj : NULL;
}

// The task id and the observer registration table reach the module builders through inline getters.
// BYTES: the id getter returns int, the type of the builders' parameter. With gfTask::getTaskId() (s32 in BrawlHeaders,
// so a conversion follows the call) or a plain member read the four values the constructor keeps in saved registers
// are numbered differently. HYPOTHESIS: the names, and that the original's gfTask getter itself returned int.
static inline int ykGetTaskId(const gfTask* task) {
    return task->m_taskId;
}
static inline soEventObserverRegistrationDesc* ykGetObserverRegistrationDesc() {
    return lbl_27_data_54C60;
}

template <class TAttackConfig>
class ykNoHitNormal : public Yakumono {
    TAttackConfig m_buildConfig;
    float* m_attackPosXWork;
    float* m_hitPosXWork;
    int m_attackPosXCount;
    int m_hitPosXCount;

public:
    ykNoHitNormal(ykInitInfo* info)
        : Yakumono(info, "ykNoHitNormal", &m_buildConfig.m_attackModule, g_soCollisionHitModuleNull, g_soDamageModuleNull, g_soAreaModuleNull,
                   g_soSoundModuleNull),
          m_buildConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                        ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
        m_attackPosXWork = NULL;
        m_hitPosXWork = NULL;
        m_attackPosXCount = 0;
        m_hitPosXCount = 0;
    }
    virtual ~ykNoHitNormal() { }
    virtual void initAttackPosXWork(int work, int count) {
        m_attackPosXWork = (float*)work;
        m_attackPosXCount = count;
    }
    virtual void initHitPosXWork(int work, int count) {
        m_hitPosXWork = (float*)work;
        m_hitPosXCount = count;
    }
    virtual float getAttackPosX(int index) { return m_attackPosXWork[index]; }
    virtual float getHitPosX(int index) { return m_hitPosXWork[index]; }
};

// Havok translation unit hkGskfAgent.o (main.dol 0x802B2870-0x802B3694).
// Functions in address order:
//   0x802B2870    68  __ct
//   0x802B28B4   220  createGskfAgent
//   0x802B2990    84  cleanup
//   0x802B29E4    64  removePoint
//   0x802B2A24    68  commitPotential
//   0x802B2A68    60  createZombie
//   0x802B2AA4  2392  processCollisionNoTim
//   0x802B33FC   664  processCollision

#include <havok/hkGskfAgent.h>
#include <havok/hkGskManifoldUtil.h>

#pragma dont_inline on
hkGskfAgent::hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr)
    : hkGskBaseAgent(bodyA, bodyB, contactMgr) {
    unk30 = 0;
}
#pragma dont_inline reset

hkGskBaseAgent* hkGskfAgent::createGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                             hkContactMgr* contactMgr) {
    hkGskBaseAgent* agent;
    if (contactMgr != 0) {
        agent = new hkGskfAgent(bodyA, bodyB, contactMgr);
    } else {
        agent = new hkGskBaseAgent(bodyA, bodyB, contactMgr);
    }
    return agent;
}

void hkGskfAgent::cleanup() {
    hkGskManifoldUtil::hkGskManifold_cleanup((hkGskManifold*)&unk30, (hkContactMgr*)unk8);
    delete this;
}

void hkGskfAgent::removePoint(u16 key) {
    int count = pointCount();
    u8* p = (u8*)this;
    for (int i = 0; i < count; p += 8, i++) {
        if (key == *(u16*)(p + 0x36)) {
            hkGskManifoldUtil::hkGskManifold_removePoint((hkGskManifold*)&unk30, i);
            return;
        }
    }
}

void hkGskfAgent::commitPotential(u16 key) {
    int count = pointCount();
    u8* p = (u8*)this;
    for (int i = 0; i < count; p += 8, i++) {
        if (*(u16*)(p + 0x36) == 0xFFFF) {
            *(u16*)((u8*)this + i * 8 + 0x36) = key;
            return;
        }
    }
}

void hkGskfAgent::createZombie(u16 key) {
    int count = pointCount();
    hkGskfPoint* p = points();
    for (int i = 0; i < count; i++, p++) {
        if (p->key == key) {
            p->unk0 = 0;
            p->unk1 = 0;
            return;
        }
    }
}

#include <havok/hkCollisionInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>

// Time of impact shortcut: while the separating normal is from another step, the distance it keeps is reduced by the
// worst case motion of the pair; the full collision runs only once that distance is within the tolerance.
void hkGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                   void* output) {
    HK_TIMER_BEGIN_LIST("GskAgent", "Tim");
    hkVector4& separatingNormal = *(hkVector4*)&unk20;
    if (unk18 != input.m_stepInfo.m_startTime) {
        hkVector4 timInfo;
        hkSweptTransformUtil::calcTimInfo(*bodyA.getMotionState(), *bodyB.getMotionState(),
                                          input.m_stepInfo.m_deltaTime, timInfo);
        if (separatingNormal.w > input.getTolerance()) {
            separatingNormal.w -= timInfo.x * separatingNormal.x + timInfo.y * separatingNormal.y +
                                  timInfo.z * separatingNormal.z + timInfo.w;
            if (separatingNormal.w > input.getTolerance()) {
                goto END;
            }
        }
    }
    HK_TIMER_SPLIT_LIST("Gsk");
    unk18 = input.m_stepInfo.m_endTime;
    processCollisionNoTim(bodyA, bodyB, input, output);
END:
    HK_TIMER_END_LIST();
}

#define HK_GSK_MANIFOLD_TRANSFORM_FIRST
#include <havok/hkGskAgentUtil.h>

// The collision without the separating-normal shortcut: the agent3 GSK collision on the agent's own cache, separating
// normal and manifold (no agent entry, so no potential contacts).
void hkGskfAgent::processCollisionNoTim(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                        void* output) {
    hkAgent3ProcessInput in3;
    in3.m_bodyA = &bodyA;
    in3.m_bodyB = &bodyB;
    in3.m_contactMgr = (hkContactMgr*)unk8;
    in3.m_input = &input;
    in3.m_aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkGskAgentUtil_processCollisionNoTim(in3, NULL, NULL, m_cache, *(hkGskManifold*)&unk30,
                                               *(hkVector4*)&unk20,
                                               *(hkProcessCollisionOutput*)output);
}

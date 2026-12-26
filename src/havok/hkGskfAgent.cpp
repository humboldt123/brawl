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
#include <havok/hkCollisionInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>
#define HK_GSK_MANIFOLD_TRANSFORM_FIRST
#include <havok/hkGskAgentUtil.h>

hkGskfAgent::hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr)
    : hkGskBaseAgent(bodyA, bodyB, contactMgr) {
    m_manifold.clear();
}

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
    hkGskManifoldUtil::hkGskManifold_cleanup(&m_manifold, (hkContactMgr*)unk8);
    delete this;
}

void hkGskfAgent::removePoint(u16 key) {
    for (int i = 0; i < m_manifold.m_countC; i++) {
        if (key == m_manifold.m_points[i].key) {
            hkGskManifoldUtil::hkGskManifold_removePoint(&m_manifold, i);
            return;
        }
    }
}

void hkGskfAgent::commitPotential(u16 key) {
    for (int i = 0; i < m_manifold.m_countC; i++) {
        if (m_manifold.m_points[i].key == 0xFFFF) {
            m_manifold.m_points[i].key = key;
            return;
        }
    }
}

void hkGskfAgent::createZombie(u16 key) {
    int count = m_manifold.m_countC;
    hkGskManifoldEntry* point = m_manifold.m_points;
    for (int i = 0; i < count; i++, point++) {
        if (point->key == key) {
            point->unk0 = 0;
            point->unk1 = 0;
            return;
        }
    }
}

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
    hkGskAgentUtil_processCollisionNoTim(in3, NULL, NULL, m_cache, m_manifold, m_separatingNormal,
                                         *(hkProcessCollisionOutput*)output);
}

// Time of impact shortcut: while the separating normal is from another step, the distance it keeps is reduced by the
// worst case motion of the pair; the full collision runs only once that distance is within the tolerance.
void hkGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                   void* output) {
    HK_TIMER_BEGIN_LIST("GskAgent", "Tim");
    hkVector4& separatingNormal = m_separatingNormal;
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

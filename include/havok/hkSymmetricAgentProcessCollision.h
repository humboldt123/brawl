#pragma once

#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkBvAgent.h>

// Body of the symmetric agents' processCollision (map name hkSymmetricAgentLinearCast<T>::processCollision, one
// identical 412-byte copy per agent unit). Runs T's processCollision with the bodies swapped, then turns the new
// contact points back (each point moves along its normal by the distance to the other body's surface and the normal
// flips) and, when the agent recorded a time of impact, its contact normal and GSK cache.
template <class T>
inline void hkSymmetricAgent_processCollision(T* agent, const hkCdBody& a, const hkCdBody& b,
                                              hkProcessCollisionInput& c, void* d) {
    hkProcessCollisionOutput* output = (hkProcessCollisionOutput*)d;
    hkProcessCdPoint* cp = output->m_firstFreeContactPoint;
    hkReal toiTime = output->m_toi.m_time;
    agent->T::processCollision(b, a, c, d);
    for (; cp < output->m_firstFreeContactPoint; cp++) {
        cp->m_contact.flip();
    }
    if (toiTime != output->m_toi.m_time) {
        output->m_toi.m_contact.m_normal.setNeg3(output->m_toi.m_contact.m_normal);
        output->m_toi.m_gskCache.flip();
    }
}

template <class T>
void hkSymmetricAgentLinearCast<T>::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<T>(this, a, b, c, d);
}

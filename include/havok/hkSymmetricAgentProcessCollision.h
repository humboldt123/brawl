#pragma once

#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkBvAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>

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

// The other members of the symmetric agents: each reorders the pair (a, b) and forwards the target inside a flip
// collector (hkSymmetricAgentFlipCollectors.h).
// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
template <class T>
void hkSymmetricAgent<T>::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        T::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        T::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

template <class T>
void hkSymmetricAgentLinearCast<T>::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    T::getPenetrations(b, a, c, &wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, hkPenetrationTarget* target) {
    hkSymmetricAgentFlipBodyCollector wrapped(target);
    T::staticGetPenetrations(b, a, c, (hkPenetrationTarget*)&wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    T::getClosestPoints(b, a, c, &wrapped);
}

template <class T>
void hkSymmetricAgentLinearCast<T>::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, hkPenetrationTarget* target) {
    hkSymmetricAgentFlipCollector wrapped(target);
    T::staticGetClosestPoints(b, a, c, (hkPenetrationTarget*)&wrapped);
}

// The same for the static function.
template <class T>
void hkSymmetricAgentLinearCast<T>::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        T::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        T::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

template <class T>
void hkSymmetricAgentLinearCast<T>::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c) {
    T::updateShapeCollectionFilter(b, a, c);
}

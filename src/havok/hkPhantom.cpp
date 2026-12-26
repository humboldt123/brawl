// Havok translation unit hkPhantom.o (main.dol 0x802E841C-0x802E90B4).
// Functions in address order:
//   0x802E841C   124  firePhantomDeleted
//   0x802E8498   236  firePhantomRemoved
//   0x802E8584   236  firePhantomAdded
//   0x802E8670   872  updateBroadPhase
//   0x802E89D8   140  __dt
//   0x802E8A64   188  __dt
//   0x802E8B20   108  addPhantomOverlapListener
//   0x802E8B8C   120  removePhantomOverlapListener
//   0x802E8C04   392  __dt
//   0x802E8D8C   180  calcStatistics
//   0x802E8E40   192  deallocateInternalArrays
//   0x802E8F00   172  addCollisionPair
//   0x802E8FAC   172  removeCollisionPair
//   0x802E9058    92  __dt

#include <havok/hkPhantom.h>
#include <havok/hkCollidable.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkLocalArray.h>
#include <havok/hkTypedBroadPhaseDispatcher.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldOperationQueue.h>
#include <havok/hkCollisionFilter.h>

// Fires a callback on every listener, last to first.
void hkPhantom::firePhantomDeleted() {
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; i--) {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0) {
            listener->phantomDeleted(this);
        }
    }
}

// compacts a listener list by dropping its null entries (the same shape as hkWorldCallbackUtil's)
template <typename T>
static inline void removeNullListeners(hkArray<T*>& list) {
    for (int i = list.m_size - 1; i >= 0; i--) {
        if (list.begin()[i] == 0) {
            list.removeAtAndCopy(i);
        }
    }
}

void hkPhantom::firePhantomRemoved() {
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; i--) {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0) {
            listener->phantomRemoved(this);
        }
    }
    removeNullListeners(m_phantomListeners);
}

void hkPhantom::firePhantomAdded() {
    for (int i = m_phantomListeners.getSize() - 1; i >= 0; i--) {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0) {
            listener->phantomAdded(this);
        }
    }
    removeNullListeners(m_phantomListeners);
}

// Moves the phantom's broad-phase entry to a new aabb and hands the pairs that appeared or disappeared to the
// dispatcher. While the world is locked the update is queued instead.
// HYPOTHESIS: the parameter is the new hkAabb (the map gives void*).
// TODO: clean up (99.91: the delPairs capacity word and &m_collidable.m_broadPhaseHandle swap r0/r3).
void hkPhantom::updateBroadPhase(void* aabb) {
    if (m_world == 0) {
        return;
    }
    if (m_world->areCriticalOperationsLockedForPhantoms()) {
        hkWorldOperation::UpdatePhantomBP op;
        op.m_type = hkWorldOperation::PHANTOM_UPDATE_BROAD_PHASE;
        op.m_phantom = this;
        op.m_aabb = (hkAabb*)aabb;
        m_world->queueOperation(&op);
        return;
    }
    m_world->lockCriticalOperations();
    hkLocalArray<hkBroadPhaseHandlePair> newPairs(m_world->m_unk2E8);
    hkLocalArray<hkBroadPhaseHandlePair> delPairs(m_world->m_unk2E8);
    hkTypedBroadPhaseHandle* handle = &m_collidable.m_broadPhaseHandle;
    hkBroadPhaseHandle* thisObj = handle;
    if (m_world->m_broadPhase->m_criticalSection != 0) {
        m_world->m_broadPhase->lockImplementation();
    }
    m_world->m_broadPhase->updateAabbs(&thisObj, (const hkAabb*)aabb, 1, newPairs, delPairs);
    if (newPairs.getSize() != 0 || delPairs.getSize() != 0) {
        hkTypedBroadPhaseDispatcher::removeDuplicates(newPairs, delPairs);
        m_world->m_broadPhaseDispatcher->removePairs(delPairs.begin(), delPairs.getSize());
        m_world->m_broadPhaseDispatcher->addPairs(newPairs.begin(), newPairs.getSize(), m_world->m_collisionFilter);
        // listeners removed during the callbacks left null entries
        removeNullListeners(m_overlapListeners);
    }
    if (m_world->m_broadPhase->m_criticalSection != 0) {
        m_world->m_broadPhase->unlockImplementation();
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
}

void hkPhantom::addPhantomOverlapListener(hkPhantomOverlapListener* listener) {
    m_overlapListeners.pushBack(listener);
}

void hkPhantom::removePhantomOverlapListener(hkPhantomOverlapListener* listener) {
    int idx = m_overlapListeners.indexOf(listener);
    m_overlapListeners.removeAtAndCopy(idx);
}

hkPhantom::~hkPhantom() {
    firePhantomDeleted();
}

#include <havok/hkStatisticsCollector.h>

void hkPhantom::calcStatistics(hkStatisticsCollector* collector) const {
    hkWorldObject::calcStatistics(collector);
    collector->addArrayStorage("OvrlapLisPtr", 4, m_overlapListeners, sizeof(void*));
    collector->addArrayStorage("PhantmLisPtr", 4, m_phantomListeners, sizeof(void*));
}

void hkPhantom::deallocateInternalArrays() {
    if (m_overlapListeners.m_size == 0) {
        if (m_overlapListeners.mustDeallocate()) {
            hkThreadMemory::s_instance->deallocateChunk(m_overlapListeners.m_data,
                                                        (m_overlapListeners.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
        }
        m_overlapListeners.m_data = 0;
        m_overlapListeners.m_size = 0;
        m_overlapListeners.m_capacityAndFlags =
            (m_overlapListeners.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    }
    if (m_phantomListeners.m_size == 0) {
        if (m_phantomListeners.mustDeallocate()) {
            hkThreadMemory::s_instance->deallocateChunk(m_phantomListeners.m_data,
                                                        (m_phantomListeners.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
        }
        m_phantomListeners.m_data = 0;
        m_phantomListeners.m_size = 0;
        m_phantomListeners.m_capacityAndFlags =
            (m_phantomListeners.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    }
}

// Collidable that owns a broad-phase handle (the handle stores a signed offset back to its collidable).
static hkCollidable* collidableOfHandle(hkTypedBroadPhaseHandle* handle) {
    return (hkCollidable*)((char*)handle + handle->m_ownerOffset);
}

// Owner object of a collidable (the collidable stores a signed offset back to its owner).
static hkPhantom* ownerOfCollidable(hkCollidable* collidable) {
    return (hkPhantom*)((char*)collidable + collidable->m_ownerOffset);
}

// Handle type id of a phantom (HK_BROAD_PHASE_PHANTOM, see hkWorldObject::BroadPhaseType).
enum {
    HK_BROAD_PHASE_PHANTOM_ID = 2,
};

void hkPhantomBroadPhaseListener::addCollisionPair(hkBroadPhaseHandlePair* pair) {
    if (pair->m_a->m_type == HK_BROAD_PHASE_PHANTOM_ID) {
        hkCollidable* collidableA = collidableOfHandle(pair->m_a);
        hkCollidable* collidableB = collidableOfHandle(pair->m_b);
        ownerOfCollidable(collidableA)->addOverlappingCollidable(collidableB);
    }
    // TODO: clean up (match-only: the const view of the pair keeps the type test from sharing the m_b load
    // with the body, which reloads both handles as the target does)
    if (((const hkBroadPhaseHandlePair*)pair)->m_b->m_type == HK_BROAD_PHASE_PHANTOM_ID) {
        hkCollidable* collidableA = collidableOfHandle(pair->m_a);
        hkCollidable* collidableB = collidableOfHandle(pair->m_b);
        ownerOfCollidable(collidableB)->addOverlappingCollidable(collidableA);
    }
}

void hkPhantomBroadPhaseListener::removeCollisionPair(hkBroadPhaseHandlePair* pair) {
    if (pair->m_a->m_type == HK_BROAD_PHASE_PHANTOM_ID) {
        hkCollidable* collidableA = collidableOfHandle(pair->m_a);
        hkCollidable* collidableB = collidableOfHandle(pair->m_b);
        ownerOfCollidable(collidableA)->removeOverlappingCollidable(collidableB);
    }
    // TODO: clean up (match-only: the const view of the pair keeps the type test from sharing the m_b load
    // with the body, which reloads both handles as the target does)
    if (((const hkBroadPhaseHandlePair*)pair)->m_b->m_type == HK_BROAD_PHASE_PHANTOM_ID) {
        hkCollidable* collidableA = collidableOfHandle(pair->m_a);
        hkCollidable* collidableB = collidableOfHandle(pair->m_b);
        ownerOfCollidable(collidableB)->removeOverlappingCollidable(collidableA);
    }
}

// Havok translation unit hkEntity.o (main.dol 0x802E0E40-0x802E1FCC).
// Functions in address order:
//   0x802E0E40    52  finishLoadedObjecthkEntity
//   0x802E0E74    20  cleanupLoadedObjecthkEntity
//   0x802E0E88    72  getVtablehkEntity
//   0x802E0ED0   228  __ct
//   0x802E0FB4   284  __dt
//   0x802E10D0    80  __dt
//   0x802E1120   100  __dt
//   0x802E1184   440  __ct
//   0x802E133C    80  __dt
//   0x802E138C    80  __dt
//   0x802E13DC   380  calcStatistics
//   0x802E1558   700  __dt
//   0x802E1814   156  setDeactivator
//   0x802E18B0   192  addEntityListener
//   0x802E1970   192  addCollisionListener
//   0x802E1A30    36  isActive
//   0x802E1A54   128  activate
//   0x802E1AD4    60  deactivate
//   0x802E1B10   816  deallocateInternalArrays
//   0x802E1E40    16  getNumConstraints
//   0x802E1E50    48  getConstraint
//   0x802E1E80     8  getMotionState
//   0x802E1E88    80  __dt
//   0x802E1ED8    80  __dt
//   0x802E1F28    80  __dt
//   0x802E1F78    84  __sinit_\hkEntity_cpp

#include <new>
#include <havok/hkEntity.h>
#include <havok/hkRegistry.h>
#include <havok/hkWorldOperationUtil.h>
#include <havok/hkSphereMotion.h>
#include <havok/hkStabilizedSphereMotion.h>
#include <havok/hkBoxMotion.h>
#include <havok/hkStabilizedBoxMotion.h>
#include <havok/hkFixedRigidMotion.h>
#include <havok/hkThinBoxMotion.h>
#include <havok/hkEntityCallbackUtil.h>
#include <havok/hkEntityDeactivator.h>


void hkEntity::finishLoadedObjecthkEntity(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    new (p) hkEntity(flag);
}

void hkEntity::cleanupLoadedObjecthkEntity(void* p) {
    ((hkEntity*)p)->~hkEntity();
}

#pragma push
#pragma auto_inline off
const void* hkEntity::getVtablehkEntity() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    hkVector4 buf[31]; // 0x1F0 bytes of 16-byte-aligned storage for the placed object
    new (buf) hkEntity(flag);
    return *(const void**)buf;
}
#pragma pop

hkEntity::hkEntity(hkShape* shape) : hkWorldObject(shape, BROAD_PHASE_ENTITY) {
    m_storageIndex = 0xFFFF;
    m_simulationIsland = NULL;
    m_deactivator = NULL;
    m_uid = 0xFFFFFFFF;
    m_solverData = 0;
}

// The motion is loaded as raw bytes: rebuild the object of its type in place so it gets its vtable back.
// Dynamic (type 1) motions are not rebuilt.
hkEntity::hkEntity(hkFinishLoadedObjectFlag flag) : hkWorldObject(flag), m_material(flag), m_motion(flag) {
    if (flag.m_finishing) {
        switch (m_motion.m_type) {
        case hkMotion::MOTION_SPHERE_INERTIA:
            new (&m_motion) hkSphereMotion(flag);
            break;
        case hkMotion::MOTION_STABILIZED_SPHERE_INERTIA:
            new (&m_motion) hkStabilizedSphereMotion(flag);
            break;
        case hkMotion::MOTION_BOX_INERTIA:
            new (&m_motion) hkBoxMotion(flag);
            break;
        case hkMotion::MOTION_STABILIZED_BOX_INERTIA:
            new (&m_motion) hkStabilizedBoxMotion(flag);
            break;
        case hkMotion::MOTION_KEYFRAMED:
            new (&m_motion) hkKeyframedRigidMotion(flag);
            break;
        case hkMotion::MOTION_FIXED:
            new (&m_motion) hkFixedRigidMotion(flag);
            break;
        case hkMotion::MOTION_THIN_BOX_INERTIA:
            new (&m_motion) hkThinBoxMotion(flag);
            break;
        }
    }
}

#include <havok/hkStatisticsCollector.h>

// Reports the entity, its saved motion, its deactivator and the three listener arrays it owns.
void hkEntity::calcStatistics(hkStatisticsCollector* collector) const {
    collector->beginObject("Entity", 2, this);
    hkWorldObject::calcStatistics(collector);
    collector->addChildObject("SavedMotion", 4, reinterpret_cast<const hkKeyframedRigidMotion*>(&m_motion)->m_savedMotion);
    collector->addChildObject("Deactivator", 4, m_deactivator);
    collector->addArrayStorage("CollisionListnr", 4, m_collisionListeners, sizeof(hkCollisionListener*));
    collector->addArrayStorage("ActLstnrPtrs", 4, m_activationListeners, sizeof(hkEntityActivationListener*));
    collector->addArrayStorage("ListenerPtrs.", 4, m_entityListeners, sizeof(hkEntityListener*));
    collector->endObject();
}

hkEntity::~hkEntity() {
    hkEntityCallbackUtil::fireEntityDeleted(this);
    if (m_deactivator) {
        m_deactivator->removeReference();
    }
}

// Replaces the deactivator; reference counts are kept on both objects.
void hkEntity::setDeactivator(hkEntityDeactivator* deactivator) {
    if (deactivator != 0) {
        ((hkReferencedObject*)deactivator)->addReference();
    }
    if (m_deactivator != 0) {
        ((hkReferencedObject*)m_deactivator)->removeReference();
    }
    m_deactivator = deactivator;
}

// Appends the listener to the first empty slot, or to the end of the array.
void hkEntity::addEntityListener(hkEntityListener* listener) {
    // A free (null) slot left by a removal is reused before the array grows.
    int idx = m_entityListeners.indexOf(NULL);
    if (idx >= 0) {
        m_entityListeners[idx] = listener;
    } else {
        m_entityListeners.pushBack(listener);
    }
}

void hkEntity::addCollisionListener(hkCollisionListener* listener) {
    // A free (null) slot left by a removal is reused before the array grows.
    int idx = m_collisionListeners.indexOf(NULL);
    if (idx >= 0) {
        m_collisionListeners[idx] = listener;
    } else {
        m_collisionListeners.pushBack(listener);
    }
}

// HYPOTHESIS: the activity bits are returned as the hkBool (not normalised to 0/1).
hkBool hkEntity::isActive() const {
    hkBool active;
    active.m_bool = getActivationState();
    return active;
}

void hkEntity::activate() {
    s8 state = (s8)(u8)getActivationState();
    bool wantActivate = false;
    bool notFixed = false;
    if (state == 0) {
        if (!(bool)(getMotion()->m_type == hkMotion::MOTION_FIXED)) {
            notFixed = true;
        }
    }
    if (notFixed && m_world != 0) {
        wantActivate = true;
    }
    if (wantActivate) {
        hkWorldOperationUtil::markIslandActive(m_world, m_simulationIsland);
    }
}

void hkEntity::deactivate() {
    if ((s8)(u8)getActivationState() != 0) {
        hkWorldOperationUtil::markIslandInactive(m_world, m_simulationIsland);
    }
}

// True when an array of listener pointers holds no listener (removed listeners leave null slots).
template <typename T>
static inline int hkEntity_hasListener(const hkArray<T*>& listeners) {
    int found = 0;
    for (int i = 0; i < listeners.getSize(); i++) {
        if (listeners[i] != 0) {
            found = 1;
            break;
        }
    }
    return found;
}

// Frees the storage of the internal arrays that are empty (listener arrays count as empty when every slot is null).
void hkEntity::deallocateInternalArrays() {
    if (m_collidable.m_collisionEntries.getSize() == 0) {
        m_collidable.m_collisionEntries.clearAndDeallocate();
    }
    if (m_constraintsMaster.getSize() == 0) {
        m_constraintsMaster.clearAndDeallocate();
    }
    if (m_constraintsSlave.getSize() == 0) {
        m_constraintsSlave.clearAndDeallocate();
    }
    if (m_constraintRuntime.getSize() == 0) {
        m_constraintRuntime.clearAndDeallocate();
    }
    if (!hkEntity_hasListener(m_collisionListeners)) {
        m_collisionListeners.clearAndDeallocate();
    }
    if (!hkEntity_hasListener(m_activationListeners)) {
        m_activationListeners.clearAndDeallocate();
    }
    if (!hkEntity_hasListener(m_entityListeners)) {
        m_entityListeners.clearAndDeallocate();
    }
    if (m_actions.isEmpty()) {
        m_actions.clearAndDeallocate();
    }
}

int hkEntity::getNumConstraints() const {
    return m_constraintsMaster.m_size + m_constraintsSlave.m_size;
}

hkConstraintInstance* hkEntity::getConstraint(int index) const {
    int numMaster = m_constraintsMaster.m_size;
    if (index < numMaster) {
        return *(hkConstraintInstance**)((u8*)m_constraintsMaster.m_data + index * 0x24);
    }
    return ((hkConstraintInstance**)m_constraintsSlave.m_data)[index - numMaster];
}

hkMotionState* hkEntity::getMotionState() {
    return 0;
}

hkStaticTypeInfo hkEntityTypeInfo("hkEntity", hkEntity::finishLoadedObjecthkEntity, hkEntity::cleanupLoadedObjecthkEntity,
                                      hkEntity::getVtablehkEntity());


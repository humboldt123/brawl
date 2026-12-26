// Havok translation unit hkConstrainedSystemFilter.o (main.dol 0x8032BDE4-0x8032C35C).
// Functions in address order.
//   0x8032BDE4    72  finishLoadedObjecthkConstrainedSystemFilter
//   0x8032BE2C    20  cleanupLoadedObjecthkConstrainedSystemFilter
//   0x8032BE40   100  getVtablehkConstrainedSystemFilter
//   0x8032BEA4   100  __ct
//   0x8032BF08   228  __dt
//   0x8032BFEC   608  isCollisionEnabled (4)
//   0x8032C24C   100  constraintAddedCallback
//   0x8032C2B0     4  constraintRemovedCallback
//   0x8032C2B4    80  __sinit_\hkConstrainedSystemFilter_cpp

#include <havok/hkConstrainedSystemFilter.h>
#include <havok/hkRegistry.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkConstraintData.h>
#include <havok/hkEntity.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkWorldAgentUtil.h>

void hkConstrainedSystemFilter::finishLoadedObjecthkConstrainedSystemFilter(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkConstrainedSystemFilter(flag);
}

void hkConstrainedSystemFilter::cleanupLoadedObjecthkConstrainedSystemFilter(void* p) {
    ((hkConstrainedSystemFilter*)p)->~hkConstrainedSystemFilter();
}

#pragma auto_inline off
const void* hkConstrainedSystemFilter::getVtablehkConstrainedSystemFilter() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    hkVector4 buf[2]; // 16-byte-aligned storage for the placed object; only the vtable pointer is read back
    ::new (buf) hkConstrainedSystemFilter(flag);
    return *(const void**)buf;
}
#pragma auto_inline reset

hkConstrainedSystemFilter::hkConstrainedSystemFilter(hkCollisionFilter* childFilter) {
    m_childFilter = childFilter;
    if (childFilter != 0) {
        childFilter->addReference();
    }
}

hkConstrainedSystemFilter::~hkConstrainedSystemFilter() {
    if (m_childFilter != 0) {
        m_childFilter->removeReference();
    }
}

// The entity owning a collidable (broad-phase type 1), else null. HYPOTHESIS: the type name.
static inline hkEntity* hkConstrainedSystemFilter_getEntity(const hkCollidable& c) {
    if (c.m_broadPhaseHandle.m_type == 1) {
        return (hkEntity*)((char*)&c + c.m_ownerOffset);
    }
    return 0;
}

// Two entities joined by a constraint (other than a contact constraint, type 11) do not collide. The constraint
// list of the entity with fewer constraints is searched.
hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const {
    hkEntity* entityA = hkConstrainedSystemFilter_getEntity(a);
    hkEntity* entityB = hkConstrainedSystemFilter_getEntity(b);
    hkBool disabled = false;
    hkCollisionFilter* child = m_childFilter;
    if (child != 0) {
        if (child->isCollisionEnabled(a, b)) {
        } else {
            disabled = true;
        }
    }
    if (disabled) {
        return false;
    }
    if (entityA == 0 || entityB == 0) {
        return true;
    }
    hkEntity* searched;
    hkEntity* other;
    if (entityA->getNumConstraints() > entityB->getNumConstraints()) {
        searched = entityB;
        other = entityA;
    } else {
        searched = entityA;
        other = entityB;
    }
    int numConstraints = searched->getNumConstraints();
    for (int i = 0; i < numConstraints; i++) {
        hkConstraintInstance* constraint = searched->getConstraint(i);
        if (constraint != 0 && constraint->getData()->getType() != 11) {
            if (constraint->getEntityA() == other || constraint->getEntityB() == other) {
                return false;
            }
        }
    }
    return true;
}

hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& a,
                                                     const hkCdBody& b, const hkShapeCollection& bContainer,
                                                     u32 bKey) const {
    hkBool enabled = true;
    hkCollisionFilter* child = m_childFilter;
    if (child != 0) {
        if (child->isCollisionEnabled(input, a, b, bContainer, bKey)) {
        } else {
            enabled = false;
        }
    }
    return enabled;
}

hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkShapeRayCastInput& aInput,
                                                     const hkShapeCollection& bContainer, u32 bKey) const {
    hkBool enabled = true;
    hkCollisionFilter* child = m_childFilter;
    if (child != 0) {
        if (child->isCollisionEnabled(aInput, bContainer, bKey)) {
        } else {
            enabled = false;
        }
    }
    return enabled;
}

hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkWorldRayCastInput& a,
                                                     const hkCollidable& collidableB) const {
    hkBool enabled = true;
    hkCollisionFilter* child = m_childFilter;
    if (child != 0) {
        if (child->isCollisionEnabled(a, collidableB)) {
        } else {
            enabled = false;
        }
    }
    return enabled;
}

// A new non-contact constraint removes the agent between its two bodies (and the agent's TOI events).
void hkConstrainedSystemFilter::constraintAddedCallback(hkConstraintInstance* instance) {
    if (instance->getData()->getType() != 11) {
        hkAgentNnEntry* entry = hkAgentNnMachine_FindAgent(&instance->m_entities[0]->m_collidable,
                                                           &instance->m_entities[1]->m_collidable);
        if (entry != 0) {
            hkWorldAgentUtil::removeAgentAndItsToiEvents(entry);
        }
    }
}

void hkConstrainedSystemFilter::constraintRemovedCallback(hkConstraintInstance* constraint) {}

hkStaticTypeInfo hkConstrainedSystemFilterTypeInfo("hkConstrainedSystemFilter", hkConstrainedSystemFilter::finishLoadedObjecthkConstrainedSystemFilter,
                                                    hkConstrainedSystemFilter::cleanupLoadedObjecthkConstrainedSystemFilter,
                                                    hkConstrainedSystemFilter::getVtablehkConstrainedSystemFilter());

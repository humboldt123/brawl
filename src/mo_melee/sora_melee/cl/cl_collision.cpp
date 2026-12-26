// newCollision: the base of the stage collision primitives (the "cl" library).
// Unit boundary (sora_melee): .text 0x70-0x314 (after global_destructor_chain, before clUtil).

#include <cl/cl_collision.h>
#include <math.h>

template <class T> class soArrayVectorAbstractNull;
#include <so/so_singleton_concrete.h>

newCollision::newCollision() {
    m_targets = static_cast<soArray<clTarget>*>(static_cast<void*>(&soSingletonConcrete<soArrayVectorAbstractNull<clTarget> >::ms_instance));
    m_isActive = false;
    m_isInfinite = false;
}

// TODO: clean up, give variables real names
namespace jj_98 {
extern "C" {
extern void __dl__FPv(void*);

void* __dt__12utUnCopyableFv(void* p, int n) {
    if (p != 0 && n > 0) {
        __dl__FPv(p);
    }
    return p;
}
}
}

// Two primitives can only touch when both are active and, if the masks are used, every layer pair agrees: the first
// object has to be hit by what the second one is (and the other way round).
bool newCollision::checkTarget(newCollision* other, int useTargetMask) {
    if (m_isActive == 1 && other->m_isActive == 1) {
        if (useTargetMask == 0) {
            return true;
        }
        int count = m_targets->size();
        int otherCount = other->m_targets->size();
        if (count > otherCount) {
            count = otherCount;
        }
        for (int i = 0; i < count; i++) {
            clTarget* mine = &m_targets->at(i);
            clTarget* theirs = &other->m_targets->at(i);
            if ((mine->m_0 & theirs->m_4) == 0 || (mine->m_4 & theirs->m_0) == 0) {
                return false;
            }
        }
        return true;
    }
    return false;
}

// Infinite shapes always overlap: both objects report the center of the finite one as the hit position.
bool newCollision::checkSizeInfinity(newCollision* other) {
    if (m_isInfinite == 1 || other->m_isInfinite == 1) {
        if (m_isInfinite == 1) {
            m_hitPos = other->getCenterPos();
        } else {
            m_hitPos = getCenterPos();
        }
        other->m_hitPos = m_hitPos;
        m_distance = 3.4028235e+38f;
        other->m_distance = 3.4028235e+38f;
        return true;
    }
    return false;
}

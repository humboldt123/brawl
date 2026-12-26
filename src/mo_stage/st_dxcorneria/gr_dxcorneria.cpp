#include <OS/OSError.h>
#include <memory.h>
#include <so/collision/so_collision_log.h>
#include <st_dxcorneria/gr_dxcorneria.h>
#include <types.h>

grDxCorneria* grDxCorneria::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDxCorneria* ground = new (Heaps::StageInstance) grDxCorneria(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(7);
    }
    return ground;
}

grDxCorneria::~grDxCorneria() { }

grDxCorneriaBeam* grDxCorneriaBeam::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDxCorneriaBeam* ground = new (Heaps::StageInstance) grDxCorneriaBeam(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(7);
    }
    return ground;
}

grDxCorneriaBeam::~grDxCorneriaBeam() { }

void grDxCorneriaBeam::resetBeam() {
    if (m_yakumono != NULL) {
        m_yakumono->setTeam(16);
    }
    m_reflected = false;
    m_scale = 1.0f;
    m_hit = false;
}

// A fighter's hit changes the team of the beam: the beam is reflected back at the one who shot it.
void grDxCorneriaBeam::onInflict(const soCollisionLog* collisionLog, u32 flags, float power) {
    Yakumono* yakumono = m_yakumono;
    if (yakumono != NULL) {
        if (flags & 8) {
            int oldTeam = yakumono->getTeam();
            yakumono->setTeam(collisionLog->m_teamNo);
            m_reflected = true;
            float scale = m_scale;
            scale *= -1.0f;
            m_scale = scale;
            OSReport("change team no %d->%d forward:%1.1f\n", oldTeam, collisionLog->m_teamNo, scale);
        } else if (m_reflectable) {
            m_hit = true;
        }
    }
}

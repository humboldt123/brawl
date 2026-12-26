#define SO_MODULE_PURE
#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#define SO_CAPTURE_MODULE_IMPL_FULL
#include <so/capture/so_capture_module_impl.h>
#include <gf/gf_task.h>
#include <so/catch/so_catch_module.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/so_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

soCaptureModuleImpl::soCaptureModuleImpl(soModuleAccesser* moduleAccesser) :
    soEventPresenter<soCaptureEventObserver>(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), 13, soEventPresenterLocalStore),
    m_moduleAccesser(moduleAccesser),
    m_catchNode(-1),
    m_node1(-1),
    m_node2(-1),
    unk20(0.0f),
    m_updatePos(true),
    m_ignoreCatching(false) { }

soCaptureModuleImpl::~soCaptureModuleImpl() { }

void soCaptureModuleImpl::activate() {
    initInfo();
    m_sendCutEvent = true;
    m_constraint = true;
    m_isThrown = false;
    m_isDamageCut = false;
    m_isReaction = false;
    m_captureDamage = 0.0f;
}

void soCaptureModuleImpl::deactivate() { }

void soCaptureModuleImpl::setNodes(int node1, int node2, float unk) {
    m_node1 = node1;
    m_node2 = node2;
    unk20 = unk;
}

void soCaptureModuleImpl::initInfo() {
    m_isReaction = false;
}

bool soCaptureModuleImpl::isCapture() {
    if (static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->isCatch() == false) {
        if (m_moduleAccesser->getLinkModule().isLinked(0) == true) {
            return true;
        }
        if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
            return true;
        }
    }
    return false;
}

int soCaptureModuleImpl::getCatchTaskId() {
    if (static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->isCatch() == false) {
        if (m_moduleAccesser->getLinkModule().isLinked(0) == true) {
            return m_moduleAccesser->getLinkModule().getNodeTaskId(0);
        }
        if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
            return m_moduleAccesser->getLinkModule().getParentTaskId(0);
        }
    }
    return -1;
}

bool soCaptureModuleImpl::capture(int taskId, int status, bool constrain) {
    if (m_moduleAccesser->getLinkModule().link(0, taskId) == true) {
        soLinkEventCapture event(status);
        m_moduleAccesser->getLinkModule().sendEventParents(0, event);
        if (event._0x4 == true) {
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->offCatchFlag();
            StageObject* parent = dynamic_cast<StageObject*>(gfTask::getTask(taskId));
            m_constraint = event.m_constraint;
            if (m_constraint == true) {
                m_catchNode = event.m_catchNode;
            }
            m_motionOffset = event.m_motionOffset;
            if (status != -1) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(status, m_moduleAccesser);
            }
            m_sendCutEvent = true;
            m_isThrown = false;
            m_isDamageCut = false;
            m_updatePos = true;
            m_captureDamage = 0.0f;
            static_cast<soCatchModule*>(soExternalValueAccesser::getCatchModule(parent))->onCatchFlag();
            if (constrain == true && m_constraint == true) {
                soLinkModule* link = soExternalValueAccesser::getLinkModule(parent);
                m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(0, m_node1, m_catchNode, 3, true);
                if (link->isLink(2) == false) {
                    if (link->link(2, m_moduleAccesser->getStageObject().getTaskId()) == true) {
                        link->setAttribute(2, soLinkConnection::Attribute_Reference_Parent_Stop, true);
                    }
                }
            }
            return true;
        }
        m_moduleAccesser->getLinkModule().unlink(0);
    }
    return false;
}

Vec2f soCaptureModuleImpl::getNodeOffset(bool global) {
    Vec3f parent = m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(0, m_catchNode, global);
    Vec3f node = m_moduleAccesser->getModelModule().getNodeGlobalPosition(m_node1, global);
    Vec2f offset;
    offset.m_x = parent.m_x - node.m_x;
    offset.m_y = parent.m_y - node.m_y;
    return offset;
}

float soCaptureModuleImpl::getCatchPosY() {
    return m_moduleAccesser->getLinkModule().getParentModelNodeGlobalPosition(0, m_catchNode, true).m_y;
}

void soCaptureModuleImpl::captureCut(bool cut, bool constrained) {
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        if (m_sendCutEvent == true) {
            soLinkEventArgs event(9);
            m_moduleAccesser->getLinkModule().sendEventParents(0, event);
        }
        if (cut == true && m_constraint == true) {
            if (constrained == true) {
                Vec3f rot(0.0f, 0.0f, 0.0f);
                Vec3f pos(0.0f, 0.0f, 0.0f);
                m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&rot, &pos);
            }
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        }
        m_moduleAccesser->getLinkModule().unlink(0);
    }
    m_moduleAccesser->getLinkModule().unlinkNode(2);
}

bool soCaptureModuleImpl::checkDamage(int status) {
    m_captureDamage += m_moduleAccesser->getDamageModule().getCaptureDamage();
    if (m_captureDamage >= soValueAccesser::getConstantFloat(m_moduleAccesser, 0x7f2, 0)) {
        return false;
    }
    bool cut = false;
    if (m_moduleAccesser->getDamageModule().isCaptureCut() == false) {
        if (m_moduleAccesser->getLinkModule().isParentDamageReaction(0) == true) {
            if (m_moduleAccesser->getLinkModule().isParentDamageCatchCut(0) == false) {
                cut = true;
            }
        } else {
            cut = true;
        }
    }
    if (cut == true) {
        if (status != -1) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(status, m_moduleAccesser);
        }
        return true;
    }
    return false;
}

bool soCaptureModuleImpl::checkDamageThrown() {
    m_captureDamage += m_moduleAccesser->getDamageModule().getCaptureDamage();
    if (m_captureDamage >= soValueAccesser::getConstantFloat(m_moduleAccesser, 0x7f2, 0)) {
        return false;
    }
    bool cut;
    if (m_moduleAccesser->getDamageModule().isCaptureCut(&cut) == true) {
        if (cut == true) {
            m_isDamageCut = true;
        }
        return false;
    }
    return true;
}

void soCaptureModuleImpl::thrown() {
    if (m_constraint == true && m_moduleAccesser->getLinkModule().isModelConstraint() == false) {
        m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(0, m_node1, m_catchNode, 3, true);
        m_moduleAccesser->getLinkModule().setAttribute(0, soLinkConnection::Attribute_Reference_Parent_Visibility, false);
        soLinkModule* link = soExternalValueAccesser::getLinkModule(m_moduleAccesser->getLinkModule().getParent(0));
        if (link->isLink(2) == false) {
            if (link->link(2, m_moduleAccesser->getStageObject().getTaskId()) == true) {
                link->setAttribute(2, soLinkConnection::Attribute_Reference_Parent_Stop, true);
            }
        }
    }
    m_isThrown = true;
    m_isDamageCut = false;
    m_captureDamage = 0.0f;
}

bool soCaptureModuleImpl::isThrown() {
    return m_isThrown;
}

void soCaptureModuleImpl::updatePosThrown() {
    if (m_constraint == true && m_updatePos == true) {
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        Vec3f node = m_moduleAccesser->getModelModule().getNodeGlobalPosition(m_node2, false);
        pos.m_x = node.m_x;
        pos.m_y = node.m_y - unk20 * m_moduleAccesser->getPostureModule().getScale();
        m_moduleAccesser->getPostureModule().setPos(&pos);
    }
}

void soCaptureModuleImpl::updateLRThrown() {
    if (m_constraint == true) {
        Matrix matrix(true);
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(m_node2, &matrix, false);
        Vec3f direction(0.0f, 0.0f, 0.0f);
        Vec3f axis(0.0f, 0.0f, 1.0f);
        matrix.mulVec(&axis, &direction);
        Vec2f facing(direction.m_x, direction.m_y);
        Vec2f right(1.0f, 0.0f);
        float lr = -1.0f;
        if (right.m_x * facing.m_x + right.m_y * facing.m_y >= 0.00001f) {
            lr = 1.0f;
        }
        if (lr != m_moduleAccesser->getPostureModule().getLr()) {
            m_moduleAccesser->getPostureModule().reverseLr();
            m_moduleAccesser->getPostureModule().updateRotYLr();
        }
    }
}

// Sent to the catching object when a thrown object breaks free.
struct soLinkEventThrownCut : public soLinkEventArgs {
    bool m_isDamageCut; // 0x05: checkDamageThrown sets it when damage broke the throw
    soLinkEventThrownCut(bool isDamageCut) : soLinkEventArgs(14), m_isDamageCut(isDamageCut) { }
};

void soCaptureModuleImpl::thrownCut(bool constrained) {
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        soLinkEventThrownCut event(m_isDamageCut);
        m_moduleAccesser->getLinkModule().sendEventParents(0, event);
        if (m_constraint == true) {
            if (constrained == true) {
                Vec3f rot(0.0f, 0.0f, 0.0f);
                Vec3f pos(0.0f, 0.0f, 0.0f);
                m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&rot, &pos);
            }
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        }
        m_moduleAccesser->getLinkModule().unlink(0);
    }
    m_moduleAccesser->getLinkModule().unlinkNode(2);
}

bool soCaptureModuleImpl::check(StageObject* target, int a, int b) {
    if (isCapture() == false) {
        if (static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->isCatch() == false ||
            isIgnoreCatching() != false) {
            if (m_moduleAccesser->getGroundModule().rayCheckTarget(target, false) == false) {
                int taskId = target->getTaskId();
                soInstanceManagerFullProperty<soCaptureEventObserver*>* list = getObserverList();
                for (int i = 0; i < (s32)list->size(); i++) {
                    if (list->atIndex(i)->notifyEventCaptureStatus(m_moduleAccesser, taskId, a, b) == true) {
                        m_isReaction = true;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool soCaptureModuleImpl::isIgnoreCatching() {
    return m_ignoreCatching;
}

bool soCaptureEventObserver::notifyEventCaptureStatus(soModuleAccesser* moduleAccesser, int taskId, int, int) {
    return false;
}

void soCaptureModuleImpl::setIgnoreCatching(bool ignoreCatching) {
    m_ignoreCatching = ignoreCatching;
}

int soCaptureModuleImpl::getMotionOffset() {
    return m_motionOffset;
}

bool soCaptureModuleImpl::isReaction() {
    return m_isReaction;
}

void soCaptureModuleImpl::setUpdatePos(bool updatePos) {
    m_updatePos = updatePos;
}

void soCaptureModuleImpl::setCatchNode(int node) {
    m_catchNode = node;
}

void soCaptureModuleImpl::setSendCutEvent(bool sendCutEvent) {
    m_sendCutEvent = sendCutEvent;
}

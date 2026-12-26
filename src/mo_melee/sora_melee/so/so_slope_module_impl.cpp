#define WN_ARTICLE_ANIMCMD_INT
#define SO_ARRAY_VECTOR_NATIVE
#define SO_ARRAY_VECTOR_CTORS_FIRST
#define SO_SLOPE_CTOR
#define SO_MODULE_PURE
#define SO_PHYSICS_MODULE_IMPL_FULL
#include <so/ground/so_ground_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <mt/mt_vector.h>
#include <so/link/so_link_module_impl.h>
#include <so/physics/so_physics_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/slope/so_slope_module_impl.h>
#include <so/so_module_accesser.h>

// Slope module: tilts the fighter's top (and left/right/part) joints to the angle of the ground it stands on.

// BYTES: two external constants stand first in the unit's constant pool, ahead of the literals of the functions.
// HYPOTHESIS: names. A ground line shorter than the first takes the mean slope of its neighbors if that differs by more
// than the second angle.
extern const float g_slopeShortLineLength = 5.0f;
extern const float g_slopeNeighborAngleDiff = 10.0f;

// BYTES: the original expands the empty base destructor here; the out-of-line copy is in so_null.cpp.
inline soSlopeModule::~soSlopeModule() { }

soSlopeModuleImpl::soSlopeModuleImpl(soModuleAccesser* moduleAccesser, float topAngleLimit, int leftIkId, int rightIkId, bool useZAxis) :
    soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    m_moduleAccesser(moduleAccesser),
    m_leftIkId(leftIkId),
    m_rightIkId(rightIkId),
    m_status(soSlopeStatusParam::STATUS_MASK_NONE),
    m_groundLineId(0xFFFF),
    m_topAngleLimit(topAngleLimit),
    m_partNode(-1),
    m_invalidStatus(soSlopeStatusParam::STATUS_MASK_NONE),
    m_0x7C(useZAxis) { }

soSlopeModuleImpl::~soSlopeModuleImpl() { }

// Resets the module: no slope status, no queued change, flat ground.
void soSlopeModuleImpl::activate() {
    setStatus(0, 0, false);
    changeStatus();
    m_slopeAngle = 0.0f;
    m_interpolation[Interpolation_Top].m_frameNum = m_interpolation[Interpolation_Top].m_restFrame = 0;
    m_interpolation[Interpolation_Left].m_frameNum = m_interpolation[Interpolation_Left].m_restFrame = 0;
    m_interpolation[Interpolation_Right].m_frameNum = m_interpolation[Interpolation_Right].m_restFrame = 0;
    m_lineChangeFrameNum = 0;
    m_groundLineId = 0xFFFF;
    setTopAngleUnlimit(false);
    m_statusParamArrayVector.clear();
}

void soSlopeModuleImpl::setTopAngleUnlimit(bool isUnlimit) {
    m_isTopAngleUnlimit = isUnlimit;
}

// Queues a status change; it is applied by changeStatus(). Statuses the module was told to ignore are dropped.
void soSlopeModuleImpl::setStatus(u32 statusMask, int angle, bool isPart) {
    soSlopeStatusParam param(statusMask & ~m_invalidStatus.m_mask, angle, isPart);
    if (m_statusParamArrayVector.isEmpty() == false)
        m_statusParamArrayVector.clear();
    m_statusParamArrayVector.push(param);
}

// Applies the queued status: parts that become active start at the queued angle.
void soSlopeModuleImpl::changeStatus() {
    if (m_statusParamArrayVector.isEmpty() == false) {
        const soSlopeStatusParam& param = m_statusParamArrayVector.at(0);
        u32 prevStatus = m_status.m_mask;
        m_status.m_mask = param.m_status.m_mask;
        if (param.m_0x8 == true) {
            m_lineChangeFrameNum = param.m_0x4;
        } else {
            if ((m_status.m_mask & soSlopeStatusParam::STATUS_MASK_TOP) != (prevStatus & soSlopeStatusParam::STATUS_MASK_TOP))
                m_interpolation[Interpolation_Top].m_frameNum = m_interpolation[Interpolation_Top].m_restFrame = param.m_0x4;
            if ((m_status.m_mask & soSlopeStatusParam::STATUS_MASK_L) != (prevStatus & soSlopeStatusParam::STATUS_MASK_L))
                m_interpolation[Interpolation_Left].m_frameNum = m_interpolation[Interpolation_Left].m_restFrame = param.m_0x4;
            if ((m_status.m_mask & soSlopeStatusParam::STATUS_MASK_R) != (prevStatus & soSlopeStatusParam::STATUS_MASK_R))
                m_interpolation[Interpolation_Right].m_frameNum = m_interpolation[Interpolation_Right].m_restFrame = param.m_0x4;
            m_lineChangeFrameNum = 0;
        }
        m_statusParamArrayVector.clear();
    }
}

// Tilts the top (or part) node by the slope angle.
inline void soSlopeModuleImpl::rotateTopNode() {
    int node;
    if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_PART) {
        node = m_partNode;
    } else {
        node = 0;
    }
    Vec3f rotate = m_moduleAccesser->getModelModule().getNodeRotate(node);
    // HYPOTHESIS: byte 0x7c selects tilting around X (scaled by the model's facing) instead of around Z.
    if (m_0x7C == 0) {
        rotate.m_x = m_slopeAngle * m_moduleAccesser->getPostureModule().getRotYLr() / 90.0f;
    } else {
        rotate.m_z = -m_slopeAngle;
    }
    m_moduleAccesser->getModelModule().setNodeRotate(node, &rotate);
}

// Tilts the model's top (or part) node to the slope while the fighter stands on the ground.
void soSlopeModuleImpl::updateModelTopAngle() {
    if (m_moduleAccesser->getSituationModule().getKind() != 0)
        return;
    if (m_moduleAccesser->getGroundModule().isTouch(8, 0) != true)
        return;
    if (m_slopeAngle == 0.0f)
        return;
    rotateTopNode();
}

// The direction along the ground line, pointing to the side of the node.
static inline Vec3f getGroundTangent(const Vec3f& normal, bool isLeft) {
    Vec3f tangent;
    if (isLeft == true) {
        tangent.m_x = -normal.m_y;
        tangent.m_y = normal.m_x;
    } else {
        tangent.m_x = normal.m_y;
        tangent.m_y = -normal.m_x;
    }
    tangent.m_z = 0.0f;
    return tangent;
}

static inline soPhysicsModule& getPhysicsModule(soModuleAccesser* moduleAccesser) {
    return *static_cast<soPhysicsModule*>(moduleAccesser->m_enumerationStart->m_physicsModule);
}

// The position of a leg's heel (0) or toe (1).
inline Vec3f soSlopeModuleImpl::getIkEndNodePos(int ikId, int index) {
    const char* nodeName = getPhysicsModule(m_moduleAccesser).getIKEndNodeName(ikId, index);
    soModelModule& modelModule = m_moduleAccesser->getModelModule();
    return modelModule.getNodeGlobalPosition(modelModule.getNodeId(nodeName), false);
}

// Turns the top node to the slope of the ground and puts the feet on it with the leg IK.
void soSlopeModuleImpl::update(bool isStep) {
    // While linked, take the slope of the link parent.
    if (m_moduleAccesser->getLinkModule().chkAttribute(-1, static_cast<soLinkConnection::Attribute>(5))) {
        if (m_moduleAccesser->getLinkModule().getLinkSlopeStatus(-1).m_mask & soSlopeStatusParam::STATUS_MASK_TOP) {
            Vec3f rotate;
            if (m_moduleAccesser->getLinkModule().getLinkSlopeRotation(-1, &rotate) == true) {
                m_moduleAccesser->getModelModule().setNodeRotate(0, &rotate);
            }
            return;
        }
    }
    if (isStep == true) {
        changeStatus();
        for (int i = 0; i < 3; i++) {
            if (m_interpolation[i].m_restFrame > 0) {
                m_interpolation[i].m_restFrame--;
                if (m_interpolation[i].m_restFrame <= 0) {
                    m_interpolation[i].m_frameNum = 0;
                }
            }
        }
    }
    if (m_moduleAccesser->getSituationModule().getKind() == 0 && m_moduleAccesser->getGroundModule().isTouch(8, 0) == true) {
        float angle = 0.0f;
        if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_TOP) {
            Vec2f normal = m_moduleAccesser->getGroundModule().getTouchNormal(8, 0);
            u32 lineId = m_moduleAccesser->getGroundModule().getDownLineId(0);
            angle = 57.29578f * atan2f(normal.m_x, normal.m_y);
            // On a short line, take the mean slope of the two neighboring lines if it differs much.
            if (m_moduleAccesser->getGroundModule().getTouchLength(static_cast<grCollStatus::TouchMask>(8), 0) < g_slopeShortLineLength) {
                float neighborAngle = 0.0f;
                if (m_moduleAccesser->getGroundModule().getTouchNextNormal(true, &normal, static_cast<grCollStatus::TouchMask>(8), 0) == true) {
                    neighborAngle = 57.29578f * atan2f(normal.m_x, normal.m_y);
                }
                if (m_moduleAccesser->getGroundModule().getTouchNextNormal(false, &normal, static_cast<grCollStatus::TouchMask>(8), 0) == true) {
                    neighborAngle = 0.5f * (neighborAngle + 57.29578f * atan2f(normal.m_x, normal.m_y));
                }
                if ((float)__fabs(angle - neighborAngle) > g_slopeNeighborAngleDiff) {
                    angle = neighborAngle;
                }
            }
            if (!m_isTopAngleUnlimit) {
                if (angle > m_topAngleLimit) {
                    angle = m_topAngleLimit;
                } else if (angle < -m_topAngleLimit) {
                    angle = -m_topAngleLimit;
                }
            }
            bool isLineChange = m_lineChangeFrameNum > m_interpolation[Interpolation_Top].m_restFrame;
            if (isLineChange) {
                isLineChange = m_groundLineId != 0xffff;
            }
            if (isLineChange) {
                isLineChange = lineId != m_groundLineId;
            }
            if (isLineChange) {
                m_interpolation[Interpolation_Top].m_frameNum = m_interpolation[Interpolation_Top].m_restFrame = m_lineChangeFrameNum;
            }
            m_groundLineId = lineId;
        } else {
            m_groundLineId = 0xffff;
        }
        m_slopeAngle += (angle - m_slopeAngle) / (1.0f + m_interpolation[Interpolation_Top].m_restFrame);
    } else {
        m_slopeAngle = 0.0f;
        m_interpolation[Interpolation_Top].m_frameNum = m_interpolation[Interpolation_Top].m_restFrame = 0;
        m_interpolation[Interpolation_Left].m_frameNum = m_interpolation[Interpolation_Left].m_restFrame = 0;
        m_interpolation[Interpolation_Right].m_frameNum = m_interpolation[Interpolation_Right].m_restFrame = 0;
        getPhysicsModule(m_moduleAccesser).setIK(m_leftIkId, 0.0f);
        getPhysicsModule(m_moduleAccesser).setIK(m_rightIkId, 0.0f);
        m_groundLineId = 0xffff;
    }

    if (0.0f != m_slopeAngle) {
        rotateTopNode();
    }

    if (m_moduleAccesser->getSituationModule().getKind() == 0 && m_moduleAccesser->getGroundModule().isTouch(8, 0) == true) {
        if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_LR) {
            Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
            soModelModule& modelModule = m_moduleAccesser->getModelModule();
            Vec3f transNPos = modelModule.getNodeGlobalPosition(modelModule.getTransNNodeId(), false);
            Vec3f normal(m_moduleAccesser->getGroundModule().getTouchNormal(8, 0), 0.0f);
            Vec3f toePos;
            Vec3f toeGroundPos;
            Vec3f heelGroundPos;
            Vec3f heelPos;
            Vec3f tangent;
            Vec3f footNormal;
            if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_L) {
                toePos = getIkEndNodePos(m_leftIkId, 1);
                heelPos = getIkEndNodePos(m_leftIkId, 0);
                toeGroundPos.m_x = toePos.m_x;
                heelGroundPos.m_x = heelPos.m_x;
                if (!m_moduleAccesser->getGroundModule().getDownCorrectPos(&toeGroundPos, &footNormal, 0)) {
                    tangent = getGroundTangent(normal, toePos.m_x < pos.m_x);
                    footNormal = normal;
                    toeGroundPos.m_y = pos.m_y + tangent.m_y * ((toePos.m_x - pos.m_x) / tangent.m_x);
                    heelGroundPos.m_y = pos.m_y + tangent.m_y * ((heelPos.m_x - pos.m_x) / tangent.m_x);
                } else {
                    Vec3f heelNormal;
                    if (!m_moduleAccesser->getGroundModule().getDownCorrectPos(&heelGroundPos, &heelNormal, 0)) {
                        tangent = getGroundTangent(normal, heelPos.m_x < pos.m_x);
                        heelGroundPos.m_y = pos.m_y + tangent.m_y * ((heelPos.m_x - pos.m_x) / tangent.m_x);
                    }
                }
                toePos.m_y = toeGroundPos.m_y + (toePos.m_y - pos.m_y);
                heelPos.m_y = heelGroundPos.m_y + (heelPos.m_y - pos.m_y);
                getPhysicsModule(m_moduleAccesser).setIKTargetPos(m_leftIkId, &toePos, &heelPos, &transNPos);
                getPhysicsModule(m_moduleAccesser).setIKNormal(m_leftIkId, &footNormal);
            }
            if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_R) {
                toePos = getIkEndNodePos(m_rightIkId, 1);
                heelPos = getIkEndNodePos(m_rightIkId, 0);
                toeGroundPos.m_x = toePos.m_x;
                heelGroundPos.m_x = heelPos.m_x;
                if (!m_moduleAccesser->getGroundModule().getDownCorrectPos(&toeGroundPos, &footNormal, 0)) {
                    tangent = getGroundTangent(normal, toePos.m_x < pos.m_x);
                    footNormal = normal;
                    toeGroundPos.m_y = pos.m_y + tangent.m_y * ((toePos.m_x - pos.m_x) / tangent.m_x);
                    heelGroundPos.m_y = pos.m_y + tangent.m_y * ((heelPos.m_x - pos.m_x) / tangent.m_x);
                } else {
                    Vec3f heelNormal;
                    if (!m_moduleAccesser->getGroundModule().getDownCorrectPos(&heelGroundPos, &heelNormal, 0)) {
                        tangent = getGroundTangent(normal, heelPos.m_x < pos.m_x);
                        heelGroundPos.m_y = pos.m_y + tangent.m_y * ((heelPos.m_x - pos.m_x) / tangent.m_x);
                    }
                }
                toePos.m_y = toeGroundPos.m_y + (toePos.m_y - pos.m_y);
                heelPos.m_y = heelGroundPos.m_y + (heelPos.m_y - pos.m_y);
                getPhysicsModule(m_moduleAccesser).setIKTargetPos(m_rightIkId, &toePos, &heelPos, &transNPos);
                getPhysicsModule(m_moduleAccesser).setIKNormal(m_rightIkId, &footNormal);
            }
        }
        float rate = 0.0f;
        if (m_interpolation[Interpolation_Left].m_frameNum > 0) {
            rate = (float)m_interpolation[Interpolation_Left].m_restFrame / (float)m_interpolation[Interpolation_Left].m_frameNum;
        }
        if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_L) {
            rate = 1.0f - rate;
        }
        getPhysicsModule(m_moduleAccesser).setIK(m_leftIkId, rate);
        rate = 0.0f;
        if (m_interpolation[Interpolation_Right].m_frameNum > 0) {
            rate = (float)m_interpolation[Interpolation_Right].m_restFrame / (float)m_interpolation[Interpolation_Right].m_frameNum;
        }
        if (m_status.m_mask & soSlopeStatusParam::STATUS_MASK_R) {
            rate = 1.0f - rate;
        }
        getPhysicsModule(m_moduleAccesser).setIK(m_rightIkId, rate);
    }
}

// Animation commands of the slope group: set the status (now or over a number of frames), lift the angle limit, set the
// toe angle limit of the foot IK.
bool soSlopeModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 4) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        acCmdArg arg;
        acmd->getArg(&arg, 0);
        setStatus(arg.getIntData(), 0, false);
        return true;
    }
    case 1: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& statusArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& frameArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        bool isPart = false;
        if (args.isEmpty() == false) {
            isPart = true;
        }
        int status = statusArg.getIntData();
        setStatus(status, frameArg.getIntData(), isPart);
        return true;
    }
    case 2: {
        acCmdArg arg;
        acmd->getArg(&arg, 0);
        setTopAngleUnlimit(arg.getBoolData());
        return true;
    }
    case 3: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& statusArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& valueArg = acGetCmdArg(args, 0);
        int status = statusArg.getIntData();
        float value = valueArg.getFloatData();
        if (status & soSlopeStatusParam::STATUS_MASK_L) {
            static_cast<soPhysicsModule*>(m_moduleAccesser->m_enumerationStart->m_physicsModule)->setToeAngleLimit(m_leftIkId, value);
        }
        if (status & soSlopeStatusParam::STATUS_MASK_R) {
            static_cast<soPhysicsModule*>(m_moduleAccesser->m_enumerationStart->m_physicsModule)->setToeAngleLimit(m_rightIkId, value);
        }
        return true;
    }
    }
    return false;
}

bool soSlopeModuleImpl::isObserv(char kind) {
    return kind == 0x18;
}

// HYPOTHESIS: the status data's fourth word starts with flags; the third-from-last bit marks statuses that follow the
// ground slope. The SDK declares soStatusData as an empty struct, so this view stands in for the real fields.
struct soSlopeStatusDataView {
    u32 m_0;
    u32 m_4;
    u32 m_8;
    u32 : 29;
    u32 m_followsSlope : 1;
    u32 : 2;
};

// A status that does not use the slope clears the slope and the unlimited-top-angle flag.
void soSlopeModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (reinterpret_cast<const soSlopeStatusDataView*>(statusData)->m_followsSlope == 0) {
        setStatus(0, 0, false);
        m_lineChangeFrameNum = 0;
        setTopAngleUnlimit(false);
    }
}

void soSlopeModuleImpl::setInvalidStatus(u32 statusMask) {
    m_invalidStatus.m_mask = statusMask;
}

void soSlopeModuleImpl::setPartNode(int partNode) {
    m_partNode = partNode;
}

soSlopeStatusParam::StatusMask soSlopeModuleImpl::getStatus() {
    return m_status.m_mask;
}

#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
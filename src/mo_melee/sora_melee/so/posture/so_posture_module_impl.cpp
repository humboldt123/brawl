#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define SO_POSTURE_MODULE_CONST_GETTERS
#define SO_POSTURE_MODULE_INTERPOLATE_VOID
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: rewind's paired-single subtract register order
#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#include <ac/ac_anim_cmd_impl.h>
#include <mt/mt_matrix.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/controller/so_controller_module_impl.h>
#include <types.h>

// HYPOTHESIS: the null objects that are passed to the base class.
extern soArrayNull<soInterpolation<Vec3f> > lbl_27_bss_A9C;
extern soEventObserverRegistrationDescNull g_soTeamModuleNullArg;

// HYPOTHESIS: soPostureModuleSimple::interpolate, see so_posture_module_simple.cpp.
extern "C" void fn_27_254BC(soPostureModuleSimple* self, float scale);

soPostureModuleImpl::soPostureModuleImpl(soModuleAccesser* moduleAccesser, soArray<soInterpolation<Vec3f> >* interpolationArray,
                                         soEventObserverRegistrationDesc* registrationDesc) :
    soPostureModuleSimple(moduleAccesser, &lbl_27_bss_A9C, &g_soTeamModuleNullArg),
    soStatusEventObserver(registrationDesc->checkStatus() == true ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, (s8)1),
    soAnimCmdEventObserver(registrationDesc->checkAnimCmd() == true ? static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId() : (s16)-1, (s8)-1),
    m_interpolationArray(interpolationArray),
    m_rotYLr(0.0f),
    m_syncConstraintNode(-1),
    m_ownerScale(1.0f),
    m_prevRoughPos(0.0f, 0.0f, 0.0f) {
}

void soPostureModuleImpl::initRot() {
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        initRot(i);
    }
}

void soPostureModuleImpl::initRotYLr() {
    m_rotYLr = 0.0f;
    updateRotYLr();
}

void soPostureModuleImpl::updateRotYLr() {
    m_rotYLr = 90.0f * m_lr;
}

void soPostureModuleSimple::setLr(float lr) {
    m_lr = lr;
}

bool soPostureModuleImpl::setStickLR(float stickLR) {
    float stickX = m_moduleAccesser->getControllerModule().getStickX();
    float lr = getLr();
    if (stickX > stickLR) {
        setLr(1.0f);
    } else if (stickX < -stickLR) {
        setLr(-1.0f);
    }
    return lr != getLr();
}

float soPostureModuleSimple::getLr() {
    return m_lr;
}

void soPostureModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    updateRotYLr();
    m_syncConstraintNode = -1;
}

bool soPostureModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 14) {
        return false;
    }
    switch (acmd->getType()) {
    case 0:
        reverseLr();
        return true;
    case 1:
        setLr(-1.0f);
        return true;
    case 2:
        setLr(1.0f);
        return true;
    case 3: {
        float stickLR = 0.0f;
        if (acmd->getArgNum() > 0) {
            soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
            if (acGetCmdArg(args, 0).getArgType() == 5) {
                stickLR = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
            } else if (acGetCmdArg(args, 0).getArgType() == 1) {
                stickLR = acGetCmdArg(args, 0).getFloatData();
            } else {
                return true;
            }
        }
        setStickLR(stickLR);
        return true;
    }
    case 4:
        updateRotYLr();
        return true;
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float scale;
        if (acGetCmdArg(args, 0).getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 0).getArgType() == 1) {
            scale = acGetCmdArg(args, 0).getFloatData();
        } else {
            return true;
        }
        setScale(scale);
        return true;
    }
    case 9:
    case 10:
    case 11: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        Vec3f pos(0.0f, 0.0f, 0.0f);
        if (acGetCmdArg(args, 0).getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 0).getArgType() == 1) {
            pos.m_x = acGetCmdArg(args, 0).getFloatData();
        } else {
            return true;
        }
        if (acGetCmdArg(args, 1).getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 1).getArgType() == 1) {
            pos.m_y = acGetCmdArg(args, 1).getFloatData();
        } else {
            return true;
        }
        if (acGetCmdArg(args, 2).getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 2).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 2).getArgType() == 1) {
            pos.m_z = acGetCmdArg(args, 2).getFloatData();
        } else {
            return true;
        }
        if (acmd->getType() == 9) {
            initPos(&pos);
        } else if (acmd->getType() == 10) {
            setPos(&pos);
        } else if (acmd->getType() == 11) {
            setPos(&(getPos() + pos));
        } else {
            return true;
        }
        return true;
    }
    case 6: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        Vec3f rot;
        if (acGetCmdArg(args, 0).getArgType() == 5) {
            rot.m_x = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 0).getArgType() == 1) {
            rot.m_x = acGetCmdArg(args, 0).getFloatData();
        } else {
            return true;
        }
        if (acGetCmdArg(args, 1).getArgType() == 5) {
            rot.m_y = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 1).getArgType() == 1) {
            rot.m_y = acGetCmdArg(args, 1).getFloatData();
        } else {
            return true;
        }
        if (acGetCmdArg(args, 2).getArgType() == 5) {
            rot.m_z = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args, 2).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 2).getArgType() == 1) {
            rot.m_z = acGetCmdArg(args, 2).getFloatData();
        } else {
            return true;
        }
        if (acmd->getType() == 6) {
            setRot(&rot, 0);
        } else if (acmd->getType() == 7) {
            setRot(&(getRot(0) + rot), 0);
        } else {
            return true;
        }
        return true;
    }
    case 12:
        reverseRotYLr();
        return true;
    case 13: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int node;
        if (acGetCmdArg(args, 0).getArgType() == 5) {
            node = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 0).getValueIndexData(), 0);
        } else if (acGetCmdArg(args, 0).getArgType() == 0) {
            node = acGetCmdArg(args, 0).getIntData();
        } else {
            return true;
        }
        setSyncConstraintNode(node);
        return true;
    }
    }
    return false;
}

bool soPostureModuleImpl::isObserv(char unk1) {
    return unk1 == 5;
}

void soPostureModuleSimple::reverseLr() {
    setLr(-m_lr);
}

void soPostureModuleSimple::setScale(float scale) {
    m_baseScale = scale;
}

void soPostureModuleImpl::reverseRotYLr() {
    m_rotYLr = -m_rotYLr;
}

void soPostureModuleImpl::setSyncConstraintNode(int node) {
    m_syncConstraintNode = node;
}

void soPostureModuleSimple::initScale() {
    m_baseScale = 1.0f;
}

float soPostureModuleSimple::getBaseScale() {
    return m_baseScale;
}

Vec3f soPostureModuleSimple::getPrevPos() const {
    return m_prevPos;
}

void soPostureModuleImpl::setOwnerScale(float ownerScale) {
    m_ownerScale = ownerScale;
}

float soPostureModuleImpl::getOwnerScale() {
    return m_ownerScale;
}

float soPostureModuleImpl::getRotYLr() {
    return m_rotYLr;
}

bool soPostureModuleImpl::isRotYLrDifferentInnerLr() {
    return m_rotYLr != (1.0f == m_lr ? 90.0f : -90.0f);
}

void soPostureModuleImpl::init(Vec3f* pos, float lr) {
    soPostureModuleSimple::init(pos, lr);
    initRot();
    initRotYLr();
    // MATCH-ONLY: the original loads all three components before storing any.
    float z, y, x, scale;
    x = pos->m_x;
    scale = 1.0f;
    y = pos->m_y;
    z = pos->m_z;
    m_ownerScale = scale;
    m_prevRoughPos.m_x = x;
    m_prevRoughPos.m_y = y;
    m_prevRoughPos.m_z = z;
}

void soPostureModuleImpl::initPos(Vec3f* pos) {
    soPostureModuleSimple::initPos(pos);
    m_moduleAccesser->getGroundModule().relocate(reinterpret_cast<Vec2f*>(pos), 0);
}

Vec3f soPostureModuleImpl::getPrevRoughPos() const {
    return m_prevRoughPos;
}

void soPostureModuleImpl::setPrevRoughPos(Vec3f* roughPos) {
    // MATCH-ONLY: the original loads all three components before storing any.
    float z, y, x;
    x = roughPos->m_x;
    y = roughPos->m_y;
    z = roughPos->m_z;
    m_prevRoughPos.m_x = x;
    m_prevRoughPos.m_y = y;
    m_prevRoughPos.m_z = z;
}

float soPostureModuleImpl::getScale() const {
    float parentScale = m_moduleAccesser->getLinkModule().getLinkScale();
    if (1.0f != parentScale) {
        return m_baseScale * parentScale;
    }
    return m_baseScale * m_ownerScale;
}

void soPostureModuleImpl::begin() {
    soPostureModuleSimple::begin();
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        soInterpolation<Vec3f>& element = m_interpolationArray->at(i);
        element.m_elements[1] = element.m_elements[0];
    }
}

void soPostureModuleImpl::turnBack() {
    soPostureModuleSimple::turnBack();
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        soInterpolation<Vec3f>& element = m_interpolationArray->at(i);
        element.m_elements[0] = element.m_elements[2];
    }
}

// HYPOTHESIS: name and meaning (as soPostureModuleSimpleStep::step): moves the first vector by the fourth one, scaled.
static inline void step(soInterpolation<Vec3f>& element, float scale) {
    element.m_elements[0] += element.m_elements[3] * scale;
}

void soPostureModuleImpl::interpolate(float scale) {
    fn_27_254BC(this, scale);
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        step(m_interpolationArray->at(i), scale);
    }
}

soPostureModuleImpl::~soPostureModuleImpl() { }

void soPostureModuleImpl::rewind() {
    soPostureModuleSimple::rewind();
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        soInterpolation<Vec3f>& element = m_interpolationArray->at(i);
        element.m_elements[2] = element.m_elements[0];
        element.m_elements[0] = element.m_elements[1];
        element.m_elements[3] = element.m_elements[2] - element.m_elements[1];
    }
}

void soPostureModuleImpl::fixRot() {
    int count = m_interpolationArray->size();
    for (int i = 0; i < count; i++) {
        soInterpolation<Vec3f>& element = m_interpolationArray->at(i);
        element.m_elements[1] = element.m_elements[0];
    }
}

void soPostureModuleImpl::setLr(float lr) {
    m_lr = lr;
    soLinkEventArgs args(5);
    m_moduleAccesser->getLinkModule().sendEventNodes(-1, args, 0x200);
}

void soPostureModuleImpl::fixConstraintNodePosture(int node, void* mtx) {
    if (static_cast<u32>(node) == static_cast<u32>(m_syncConstraintNode)) {
        Matrix* matrix = static_cast<Matrix*>(mtx);
        float z = matrix->m[2][3];
        float y = matrix->m[1][3];
        float x = matrix->m[0][3];
        Vec3f pos;
        pos.m_y = y;
        pos.m_x = x;
        pos.m_z = z;
        setPos(&pos);
    }
}

void soPostureModuleSimple::setPos(Vec3f* pos) {
    float z, y, x;
    x = pos->m_x;
    y = pos->m_y;
    z = pos->m_z;
    m_pos.m_x = x;
    m_pos.m_y = y;
    m_pos.m_z = z;
}

Vec3f soPostureModuleSimple::getPos() const {
    return m_pos;
}

void soPostureModuleImpl::setRot(Vec3f* rot, u32 index) {
    Vec3f& element = m_interpolationArray->at(index).m_elements[0];
    float x = rot->m_x;
    float y = rot->m_y;
    element.m_x = x;
    float z = rot->m_z;
    element.m_y = y;
    element.m_z = z;
}

Vec3f soPostureModuleImpl::getRot(u32 index) {
    return m_interpolationArray->at(index).m_elements[0];
}

void soPostureModuleImpl::initRot(u32 index) {
    Vec3f zero(0.0f, 0.0f, 0.0f);
    soInterpolation<Vec3f>& first = m_interpolationArray->at(index);
    first.m_elements[0] = zero;
    first.m_elements[2] = first.m_elements[1] = zero;
    Vec3f last(0.0f, 0.0f, 0.0f);
    soInterpolation<Vec3f>& second = m_interpolationArray->at(index);
    second.m_elements[3] = last;
}

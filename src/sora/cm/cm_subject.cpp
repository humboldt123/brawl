#include <types.h>
#include <cm/cm_subject.h>
#include <nw4r/ut.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_camera.h>
#include <math.h>
#include <sr/sr_common.h>

cmSubjectList lbl_8049DEDC;

void cmSubjectList::update(float scale) {
    if (scale > 0.0f) {
        for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = lbl_8049DEDC.GetBeginIter();
             it != lbl_8049DEDC.GetEndIter(); ++it) {
            it->updateDispStatus();
            if (it->m_isLoupeTarget) {
                it->shiftRange(scale);
            }
        }
    }
}

cmSubject* cmSubjectList::getSubjectByPlayerNo(u32 playerNo) {
    cmSubject* found = NULL;
    for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = lbl_8049DEDC.GetBeginIter();
         it != lbl_8049DEDC.GetEndIter(); ++it) {
        u8 kind = it->m_stateB;
        if ((kind == 2 || kind == 3) && playerNo == it->m_playerNo) {
            found = &*it;
            break;
        }
    }
    return found;
}

// BYTES: a named 0.5 between the constants of update and of the constructor; cmDemoController::update reads it.
extern const float lbl_805A1E34 = 0.5f;

// Resets the subject to a range of one unit around the origin; flag 1 puts it into the list.
cmSubject::cmSubject(int kind, int flag) {
    m_state = kind;
    m_stateB = 0;
    m_advPri = 0;
    m_playerNo = 0;
    unk8Bit12 = 0;
    _8_bit13 = 0;
    m_isLoupeTarget = 0;
    m_isDamageFly = 0;
    _8_bit17 = 0;
    m_isRegist = 0;
    unkC = 0;
    m_damage = 0;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_facePos.m_x = 0.0f;
    m_facePos.m_y = 0.0f;
    m_facePos.m_z = 0.0f;
    m_facing = 0.0f;
    m_lastMove.m_x = 0.0f;
    m_lastMove.m_y = 0.0f;
    m_lastMove.m_z = 0.0f;
    m_range.m_left = -1.0f;
    m_range.m_right = 1.0f;
    m_range.m_up = 1.0f;
    m_range.m_down = -1.0f;
    m_76.m_left = 0.0f;
    m_76.m_right = 0.0f;
    m_76.m_up = 0.0f;
    m_76.m_down = 0.0f;
    m_60.m_left = -1.0f;
    m_60.m_right = 1.0f;
    m_60.m_up = 1.0f;
    m_60.m_down = -1.0f;
    unk5C = 0.0f;
    unk6C = 35.0f;
    unk70 = 0.5f;
    unk74.m_left = -20.0f;
    unk74.m_right = 20.0f;
    unk74.m_up = 10.0f;
    unk74.m_down = -10.0f;
    if (flag == 1u) {
        regist();
    }
}

cmSubject::~cmSubject() {
    if (m_isRegist == 1) {
        lbl_8049DEDC.Erase(this);
        m_isRegist = 0;
    }
}

void cmSubject::regist() {
    if (m_isRegist == 0) {
        lbl_8049DEDC.PushBack(this);
        m_isRegist = 1;
    }
}

void cmSubject::unRegist() {
    if (m_isRegist == 1) {
        lbl_8049DEDC.Erase(this);
        m_isRegist = 0;
    }
}

void cmSubject::setPos(Vec3f* pos) {
    float z, y, x;
    x = pos->m_x;
    y = pos->m_y;
    z = pos->m_z;
    m_pos.m_x = x;
    m_pos.m_y = y;
    m_pos.m_z = z;
}

void cmSubject::setRange(Rect2D* range) {
    float down, up, right, left;
    left = range->m_left;
    right = range->m_right;
    up = range->m_up;
    down = range->m_down;
    m_range.m_left = left;
    m_range.m_right = right;
    m_range.m_up = up;
    m_range.m_down = down;
}

void cmSubject::updateDispStatus() {
    if (m_state != 1 && !unk8Bit13) {
        if (m_state == 2) {
            if (unkC != 0) {
                --unkC;
                m_isLoupeTarget = 0;
                return;
            }
            CameraController* controller = CameraController::getInstance();
            float width = controller->m_stageCameraBounds.m_right - controller->m_stageCameraBounds.m_left;
            float height = controller->m_stageCameraBounds.m_up - controller->m_stageCameraBounds.m_down;
            if (width < 0.001f) {
                width = 0.001f;
            }
            if (height < 0.001f) {
                height = 0.001f;
            }
            float x = (m_pos.m_x - controller->m_stageCameraBounds.m_left) / width;
            float y = (m_pos.m_y - controller->m_stageCameraBounds.m_down) / height;
            if (x > 0.65f || x < 0.35f || y > 0.65f || y < 0.35f) {
                if (unk8Bit14) {
                    unk8Bit14 = 0;
                    unkC = 600;
                }
                m_isLoupeTarget = 0;
                return;
            }
            unkC = 0;
        }
        unk8Bit14 = 1;
        m_isLoupeTarget = 1;
    } else {
        m_isLoupeTarget = 0;
    }
}

// Moves the camera range a step towards the target range (m_60): each edge moves by its whole distance, or by
// 10% * scale of it when the distance is over 20% * scale; m_76 keeps the remaining distance.
void cmSubject::shiftRange(float scale) {
    float left = m_60.m_left - m_range.m_left;
    float limit = 0.2f * scale;
    float rate = 0.1f * scale;
    float right = m_60.m_right - m_range.m_right;
    // MATCH-ONLY: the one-element array keeps this size in its own register.
    float absLeft[1] = {(float)fabs(left)};
    float up = m_60.m_up - m_range.m_up;
    float down = m_60.m_down - m_range.m_down;
    if (absLeft[0] > limit) {
        left *= rate;
    }
    if ((float)fabs(right) > limit) {
        right *= rate;
    }
    if ((float)fabs(up) > limit) {
        up *= rate;
    }
    if ((float)fabs(down) > limit) {
        down *= rate;
    }
    m_range.m_left += left;
    m_range.m_right += right;
    m_range.m_up += up;
    m_range.m_down += down;
    m_76.m_left = m_60.m_left - m_range.m_left;
    m_76.m_right = m_60.m_right - m_range.m_right;
    m_76.m_up = m_60.m_up - m_range.m_up;
    m_76.m_down = m_60.m_down - m_range.m_down;
}

void cmSubject::clear() {
    unk8Bit12 = 0;
    _8_bit13 = 0;
    unkC = 0;
    m_pos.m_x = m_pos.m_y = m_pos.m_z = 0.0f;
    m_facePos.m_x = m_facePos.m_y = m_facePos.m_z = 0.0f;
    m_facing = 0.0f;
    m_range.m_left = -4.0f;
    m_range.m_right = 4.0f;
    m_range.m_up = 14.0f;
    m_range.m_down = -10.0f;
    m_60.m_left = -4.0f;
    m_60.m_right = 4.0f;
    m_60.m_up = 14.0f;
    m_60.m_down = -10.0f;
    m_76.m_left = -4.0f;
    m_76.m_right = 4.0f;
    m_76.m_up = 14.0f;
    m_76.m_down = -10.0f;
    unk5C = 0.0f;
}

// The debug outline of the subject: the scaled camera range, the range and the target range.
// The line calls are compiled out of the game; only the corners are left.
void cmSubject::draw(float scale) {
    Vec3f corners[5];
    gfCameraManager::getManager();
    gfCameraManager::getManager()->m_cameras[0].setGX();
    if ((float)fabs(scale - 1.0f) > 0.01f) {
        corners[0] = Vec3f(m_pos.m_x + m_range.m_left * scale, m_pos.m_y + m_range.m_up * scale, 0.0f);
        corners[1] = Vec3f(m_pos.m_x + m_range.m_left * scale, m_pos.m_y + m_range.m_down * scale, 0.0f);
        corners[2] = Vec3f(m_pos.m_x + m_range.m_right * scale, m_pos.m_y + m_range.m_down * scale, 0.0f);
        corners[3] = Vec3f(m_pos.m_x + m_range.m_right * scale, m_pos.m_y + m_range.m_up * scale, 0.0f);
        corners[4] = corners[0];
    }
    corners[0] = Vec3f(m_pos.m_x + m_range.m_left, m_pos.m_y + m_range.m_up, 0.0f);
    corners[1] = Vec3f(m_pos.m_x + m_range.m_left, m_pos.m_y + m_range.m_down, 0.0f);
    corners[2] = Vec3f(m_pos.m_x + m_range.m_right, m_pos.m_y + m_range.m_down, 0.0f);
    corners[3] = Vec3f(m_pos.m_x + m_range.m_right, m_pos.m_y + m_range.m_up, 0.0f);
    corners[4] = corners[0];
    corners[0] = Vec3f(m_pos.m_x + m_60.m_left, m_pos.m_y + m_60.m_up, 0.0f);
    corners[1] = Vec3f(m_pos.m_x + m_60.m_left, m_pos.m_y + m_60.m_down, 0.0f);
    corners[2] = Vec3f(m_pos.m_x + m_60.m_right, m_pos.m_y + m_60.m_down, 0.0f);
    corners[3] = Vec3f(m_pos.m_x + m_60.m_right, m_pos.m_y + m_60.m_up, 0.0f);
    corners[4] = corners[0];
}

cmSubject* cmSubjectGetStruct(HeapType heap, int kind, int flag) {
    return new (heap) cmSubject(kind, flag);
}

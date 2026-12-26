#include <cm/cm_camera_controller.h>
#include <cm/cm_subject.h>
#include <so/camera/so_camera_subject.h>
#include <so/so_module_accesser.h>

// main.dol cmSubject and CameraController helpers that are not named in symbols.txt yet (map names in comments).
extern "C" void fn_8009CD94(CameraController* controller, cmSubject* subject, u16 frame, Vec2f pos, float zoom); // startZoomIn

soCameraSubject::soCameraSubject() :
    m_cmSubject(0), m_rangeData(0), m_trainingRangeData(0), m_zoomParam(0), m_offset(0.0f, 0.0f, 0.0f), m_demoDistScaleMul(1.0f)
{
    m_isEnableUpdatePos = true;
    m_isEnableInterpolatePos = false;
    m_isResetRange = true;
}

soCameraSubject::~soCameraSubject() {
    if (m_cmSubject != 0) {
        delete m_cmSubject;
        m_cmSubject = 0;
    }
}

cmSubject* soCameraSubject::getInstance() {
    return m_cmSubject;
}

void soCameraSubject::construct(HeapType heap, soCameraRange* range, u32 activeState) {
    m_rangeData = range;
    m_cmSubject = cmSubjectGetStruct(heap, 1, 0);
    m_activeState = activeState;
}

void soCameraSubject::deactivate() {
    cmSubject* subject = m_cmSubject;
    CameraController::getInstance()->cancelZoomIn(subject);
    subject->m_state = 1;
    subject->updateDispStatus();
    subject->unRegist();
}

void soCameraSubject::reset() {
    m_cmSubject->clear();
    resetRange();
    m_isEnableUpdatePos = true;
    m_isResetRange = true;
    m_isEnableInterpolatePos = false;
}

void soCameraSubject::sleep() {
    cmSubject* subject = m_cmSubject;
    if (subject != 0) {
        subject->m_state = 1;
    }
}

void soCameraSubject::unRegist() {
    cmSubject* subject = m_cmSubject;
    if (subject->m_isRegist == 1) {
        subject->unRegist();
    }
}

void soCameraSubject::resetRange() {
    soCameraRange* rangeData = m_rangeData;
    m_range.unk0 = rangeData->unk0;
    m_range.m_range.m_left = rangeData->m_range.m_left;
    m_range.m_range.m_right = rangeData->m_range.m_right;
    m_range.m_range.m_up = rangeData->m_range.m_up;
    m_range.m_range.m_down = rangeData->m_range.m_down;
    m_offset = Vec3f(0.0f, 0.0f, 0.0f);
    m_demoDistScaleMul = 1.0f;
}

float soCameraSubject::getCenterY() {
    return m_rangeData->unk0;
}

void soCameraSubject::addOffset(Vec3f* offset) {
    Vec3fAdd(&m_offset, &m_offset, offset);
}

void soCameraSubject::addRect(Rect2D* rect) {
    float left = m_range.m_range.m_left + rect->m_right;
    float right = m_range.m_range.m_right + rect->m_left;
    float up = m_range.m_range.m_up + rect->m_up;
    float down = m_range.m_range.m_down + rect->m_down;
    m_range.m_range.m_left = left;
    m_range.m_range.m_right = right;
    m_range.m_range.m_up = up;
    m_range.m_range.m_down = down;
}

void soCameraSubject::addZoom(float zoom) { }

void soCameraSubject::setPri(u8 pri) {
    m_cmSubject->m_stateB = pri;
}

u8 soCameraSubject::getPri() {
    return m_cmSubject->m_stateB;
}

void soCameraSubject::setAdvPri(u8 pri) {
    m_cmSubject->m_advPri = pri;
}

u8 soCameraSubject::getAdvPri() {
    return m_cmSubject->m_advPri;
}

void soCameraSubject::zoomIn(int frame, Vec2f pos, float zoom) {
    fn_8009CD94(CameraController::getInstance(), m_cmSubject, frame, pos, zoom);
}

void soCameraSubject::zoomOut() {
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::Tech) {
        CameraController::getInstance()->cancelZoomIn(0);
    }
}

void soCameraSubject::setPlayerNo(u8 playerNo) {
    m_cmSubject->m_playerNo = playerNo;
}

u8 soCameraSubject::getPlayerNo() {
    return m_cmSubject->m_playerNo;
}

void soCameraSubject::getCameraRangeGlobalRect(Rect2D* outRange) {
    cmSubject* subject = m_cmSubject;
    Rect2D range;
    range.m_left = subject->m_60.m_left;
    range.m_right = subject->m_60.m_right;
    range.m_up = subject->m_60.m_up;
    range.m_down = subject->m_60.m_down;
    Vec3f pos = subject->m_pos;
    outRange->m_up = range.m_up + pos.m_y;
    outRange->m_down = range.m_down + pos.m_y;
    outRange->m_left = range.m_left + pos.m_x;
    outRange->m_right = range.m_right + pos.m_x;
}

// TODO: clean up, give variables real names
namespace jj_B1D18 {
extern "C" void fn_27_B1D18(float *p1, const float *p2)
{
    p1[6] += p2[1];
    p1[7] += p2[0];
    p1[8] += p2[2];
    p1[9] += p2[3];
}
}

// Sets the camera range from a global rectangle: the sides become distances from the owner's position (less the
// scaled range offset), in the owner's unscaled units; facing left mirrors the horizontal sides.
void soCameraSubject::setCameraRangeGlobalRect(Rect2D* range, soModuleAccesser* moduleAccesser) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    if (scale <= 0.0f) {
        return;
    }
    float offsetX = m_offset.m_x * scale;
    float offsetY = m_offset.m_y;
    float up = range->m_up;
    float down = range->m_down;
    float left = (range->m_right - pos.m_x - offsetX) / scale;
    m_range.m_range.m_left = left;
    float right = (range->m_left - pos.m_x - offsetX) / scale;
    m_range.m_range.m_right = right;
    m_range.m_range.m_up = (up - pos.m_y - scale * (offsetY + m_rangeData->unk0)) / scale;
    m_range.m_range.m_down = (down - pos.m_y - scale * (offsetY + m_rangeData->unk0)) / scale;
    if (lr < 0.0f) {
        m_range.m_range.m_right = -left;
        m_range.m_range.m_left = -right;
    }
}

// Moves the range offset so that the range is centred on the centre of a global rectangle.
void soCameraSubject::setOffsetGlobalRectCenter(Rect2D* range, soModuleAccesser* moduleAccesser) {
    Vec3f prevOffset = m_offset;
    float scale = moduleAccesser->getPostureModule().getScale();
    if (scale <= 0.0f) {
        return;
    }
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float centerX = (range->m_right + range->m_left) * 0.5f;
    float centerY = (range->m_up + range->m_down) * 0.5f;
    m_offset.m_x = (centerX - pos.m_x) / scale;
    m_offset.m_y = (centerY - pos.m_y - m_rangeData->unk0 * scale) / scale;
    // MATCH-ONLY: the original adds the previous offset to the new one with a paired-single add and stores the sum to a
    // stack slot nothing reads; without this line the function is 14 instructions shorter.
    Vec3f sum = m_offset + prevOffset;
}

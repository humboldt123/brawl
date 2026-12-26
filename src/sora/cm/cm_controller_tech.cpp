#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_FRESH_REGS
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_controller_tech.h>
#include <cm/cm_subject.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>

extern "C" void fn_8003ECA0(Matrix* mtx, float x, float y, float z); // Matrix::setRotate (map name)

cmTechController::cmTechController() : gfCameraController() {
    m_target = NULL;
    m_frame = 0;
    m_frameCount = 0;
    m_isFinished = false;
    m_isTargetVisible = false;
    m_viewDistance = 100.0f;
    m_time = 0.0f;
}

cmTechController::~cmTechController() { }

void cmTechController::resetTarget() {
    m_target = NULL;
}

// HYPOTHESIS: inline helpers (each block appears in both start functions and in update).

// The distance from which the range of the subject fills the view of the camera.
static inline float calcViewDistance(cmSubject* subject, gfCamera* camera) {
    float halfWidth = 0.5f * (subject->m_range.m_right - subject->m_range.m_left);
    float halfFov = 0.5f * camera->unkD0;
    float halfHeight = 0.5f * (subject->m_range.m_up - subject->m_range.m_down);
    float aspect;
    float tangent = tan(halfFov);
    aspect = camera->m_aspect;
    float widthDistance = halfWidth / (tangent * aspect);
    float heightDistance = halfHeight / (float)tan(halfFov);
    return psMax(widthDistance, heightDistance);
}

static inline float clampRotation(float value, float low, float high) {
    float distance = value - low;
    float result = nw4r::math::FSelect(distance, value, low);
    distance = result - high;
    return nw4r::math::FSelect(distance, high, result);
}

static inline void setRotate(Matrix* mtx, const Vec3f& angles) {
    fn_8003ECA0(mtx, angles.m_x, angles.m_y, angles.m_z);
}

static inline bool isInStageCameraBounds(const Vec3f& pos) {
    CameraController* controller = CameraController::getInstance();
    float offset = controller->unk18C;
    if (pos.m_x < controller->m_stageCameraBounds.m_left || pos.m_x > controller->m_stageCameraBounds.m_right ||
        pos.m_y > controller->m_stageCameraBounds.m_up || pos.m_y < controller->m_stageCameraBounds.m_down + offset) {
        return false;
    }
    return true;
}

void cmTechController::start(cmSubject* subject, u16 frame, const Vec2f& rotation, float zoom) {
    m_target = subject;
    gfCamera* camera = m_cameraManager->getCamera(0);
    m_isFinished = false;
    m_frame = 0;
    m_time = 0.0f;
    m_frameCount = frame;
    m_viewDistance = calcViewDistance(subject, camera);

    float rotX = rotation.m_x;
    float rotY = rotation.m_y;
    camera = m_cameraManager->getCamera(0);
    Vec3f eye;
    Vec3f at;
    at = camera->m_targetPos;
    eye = camera->m_centerPos;
    m_startAt = at;
    m_startEye = eye;
    m_endAt = m_target->m_pos;
    Vec3f direction(0.0f, 0.0f, 1.0f);
    CameraController* controller = CameraController::getInstance();
    if ((controller->unk44 >> 1) & 1) {
        float limit = controller->m_zoomRotLimit;
        rotX = clampRotation(rotX, -limit, limit);
        rotY = clampRotation(rotY, -limit, limit);
    }
    Matrix rotate(true);
    setRotate(&rotate, Vec3f(rotX, rotY, 0.0f));
    rotate.mulVec(&direction, &direction);
    m_eyeDirection = direction * zoom;
    m_endEye = m_endAt + m_eyeDirection * m_viewDistance;

    m_isTargetVisible = isInStageCameraBounds(m_endAt);
    if (!m_isTargetVisible && ((controller->unk44 >> 2) & 1)) {
        gfCamera::ClipSphere sphere;
        sphere.center = m_endAt;
        sphere.radius = 0.5f;
        if (camera->isClipIn(&sphere)) {
            m_isTargetVisible = true;
        }
    }
}

void cmTechController::start(cmSubject* subject, u16 frame, const Vec2f& rotation, const Vec2f& startRotation, float zoom,
                             float distance) {
    m_target = subject;
    gfCamera* camera = m_cameraManager->getCamera(0);
    m_isFinished = false;
    m_frame = 0;
    m_time = 0.0f;
    m_frameCount = frame;
    m_viewDistance = calcViewDistance(subject, camera);

    float startRotX = startRotation.m_x;
    float startRotY = startRotation.m_y;
    float rotX = rotation.m_x;
    float rotY = rotation.m_y;
    CameraController* controller = CameraController::getInstance();
    if ((controller->unk44 >> 1) & 1) {
        float limit = controller->m_zoomRotLimit;
        startRotX = clampRotation(startRotX, -limit, limit);
        startRotY = clampRotation(startRotY, -limit, limit);
        rotX = clampRotation(rotX, -limit, limit);
        rotY = clampRotation(rotY, -limit, limit);
    }
    Matrix rotate(true);
    Vec3f direction(0.0f, 0.0f, 1.0f);
    setRotate(&rotate, Vec3f(startRotX, startRotY, 0.0f));
    rotate.mulVec(&direction, &direction);
    m_startAt = m_target->m_pos;
    m_startEye = m_startAt + direction * distance;
    m_endAt = m_target->m_pos;

    direction.set(0.0f, 0.0f, 1.0f);
    rotate.setIdentity();
    setRotate(&rotate, Vec3f(rotX, rotY, 0.0f));
    rotate.mulVec(&direction, &direction);
    m_eyeDirection = direction * zoom;
    m_endEye = m_endAt + m_eyeDirection * m_viewDistance;

    m_isTargetVisible = isInStageCameraBounds(m_endAt);
    if (!m_isTargetVisible && ((controller->unk44 >> 2) & 1)) {
        gfCamera::ClipSphere sphere;
        sphere.center = m_endAt;
        sphere.radius = 0.5f;
        if (m_cameraManager->getCamera(0)->isClipIn(&sphere)) {
            m_isTargetVisible = true;
        }
    }
}

void cmTechController::update(float deltaFrame) {
    gfCamera* camera = m_cameraManager->getCamera(0);
    if (m_target != NULL) {
        if (m_isTargetVisible) {
            float rate;
            if (m_frameCount != 0) {
                rate = m_time / m_frameCount;
            } else {
                rate = 1.0f;
            }
            m_viewDistance = calcViewDistance(m_target, camera);
            m_viewDistance = psMax(m_viewDistance, 0.1f);
            m_endAt = m_target->m_pos;
            m_endEye = m_endAt + m_eyeDirection * m_viewDistance;

            bool isVisible = true;
            CameraController* controller = CameraController::getInstance();
            if (!((controller->unk44 >> 2) & 1)) {
                isVisible = isInStageCameraBounds(m_endAt);
            }
            if (!isVisible) {
                controller->cancelZoomIn(m_target);
                m_isFinished = true;
                m_frame = m_frameCount;
                m_time = m_frameCount;
            } else {
                Vec3f eye;
                Vec3f at;
                Vec3f offset;
                Vec3fBlend(&eye, &m_startEye, &m_endEye, rate);
                Vec3fBlend(&at, &m_startAt, &m_endAt, rate);
                Vec3f line = eye - at;
                if (line.m_x * line.m_x + line.m_y * line.m_y + line.m_z * line.m_z < 0.01f) {
                    eye.m_z += 0.1f;
                }
                camera->m_targetPos = at;
                camera->unkFA.m_mask |= 2;
                camera->m_centerPos = eye;
                offset.set(0.0f, 0.0f, 0.0f);
                if (rate < 1.0f) {
                    Vec3f rest = camera->m_0x9C * (1.0f - rate);
                    offset = rest;
                }
                camera->m_0x9C = offset;
                camera->m_transformFlag.m_mask = 0x43;
                camera->calc();
            }
        }
        m_time += deltaFrame;
        m_frame = m_time;
        if (m_frame >= m_frameCount) {
            m_isFinished = true;
            m_frame = m_frameCount;
            m_time = m_frameCount;
        }
    }
    g_cmAIController->updateInternal(deltaFrame);
}

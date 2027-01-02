#include <cm/cm_controller_menu_pad.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <types.h>

cmMenuPadController::cmMenuPadController() : gfCameraController() {
    unk8 = 0;
    unkC = 0.4f;
    unk14 = 68.0f;
    unk24 = 0.69813f;
    unk10 = false;
    unk18.m_x = 0.0f;
    unk18.m_y = 0.0f;
    unk18.m_z = 0.0f;
}

void cmMenuPadController::storeDefault() {
    unk14 = m_cameraManager->m_cameras[0].unkCC;
    unk18.m_x = m_cameraManager->m_cameras[0].m_targetPos.m_x;
    unk18.m_y = m_cameraManager->m_cameras[0].m_targetPos.m_y;
    unk18.m_z = m_cameraManager->m_cameras[0].m_targetPos.m_z;
    unk24 = m_cameraManager->m_cameras[0].unkD0;
    unk10 = true;
}

void cmMenuPadController::init() {
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    camera->unkCC = unk14;
    camera->unkFA.m_mask |= 0x80;
    camera->m_targetPos = unk18;
    camera->unkFA.m_mask |= 0x2;
    camera->unkD0 = unk24;
}

static inline void stickTilt(int v, float& tilt) {
    v = v > -77 ? v : -77;
    v = v < 77 ? v : 77;
    int absV = v < 0 ? -v : v;
    if (absV > 30) {
        tilt = (float)(absV - 30) / 47.0f;
        if (v < 0) {
            tilt = -tilt;
        }
    } else {
        tilt = 0.0f;
    }
}

// BYTES: the original keeps 15.0f and 1.0f in one register variable. Its first scheduling pass (before register
// colouring) issues the 1.0f load after both tilt multiplies, and both constants get f0; that only happens when the two
// assignments are one virtual register, and with opt_lifetimes on the compiler always splits them into two.
#pragma opt_lifetimes off
void cmMenuPadController::update(float) {
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    if (!unk10) {
        storeDefault();
    }
    gfPadStatus status;
    float scale;
    float degToRad;
    // The original reads pad 0 twice before the loop and never uses the two stick values.
    g_gfPadSystem->getSysPadStatus(0, &status);
    float tiltX = status.m_subStickX;
    g_gfPadSystem->getSysPadStatus(0, &status);
    float tiltY = status.m_subStickY;
    int i;
    char maxX, maxY, minX, minY;
    maxX = 0;
    minX = 0;
    maxY = 0;
    minY = 0;
    for (i = 0; i < 8; i++) {
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == 0) {
            if (maxX < status.m_subStickX) {
                maxX = status.m_subStickX;
            }
            if (minX > status.m_subStickX) {
                minX = status.m_subStickX;
            }
            if (maxY < status.m_subStickY) {
                maxY = status.m_subStickY;
            }
            if (minY > status.m_subStickY) {
                minY = status.m_subStickY;
            }
        }
    }
    stickTilt(maxX + minX, tiltX);
    stickTilt(maxY + minY, tiltY);
    scale = 15.0f;
    float degY = scale * tiltY;
    float degX = scale * tiltX;
    degToRad = 0.017453292f;
    degY = -degY;
    float rotX = degToRad * degY;
    float rotY = degToRad * degX;
    camera->m_rot = Vec2f(rotX, rotY);
    camera->m_transformFlag.m_mask = 0xe1;
    scale = 1.0f;
    camera->m_fovScale = scale;
    camera->calc();
}
#pragma opt_lifetimes reset

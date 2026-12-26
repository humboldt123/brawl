#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_demo.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <st/operator/st_operator_end_production.h>
#include <types.h>

stOperatorEndProduction::stOperatorEndProduction() :
    stOperator("stOperatorEndProduction"), unk9C(0.0f) {
    unk2C_b1 = false;
    m_state = 3;
    unk48 = 0;
    unk4C = 0;
    unk98 = 1.0f;
    unk9C = 0.0f;
    unkA0 = 0.0f;
    unkA4 = false;
    unk80 = 0.0f;
    unk84 = 0.0f;
    unk88 = 0.0f;
    unk8C = 0.0f;
    unk90 = 0.0f;
    unk94 = 0.0f;
}

stOperatorEndProduction::~stOperatorEndProduction() { }

void stOperatorEndProduction::processBegin() {
    if (!isPause()) {
        if (!isExit()) {
            if (m_isStart) {
                unk9C -= 1.0f;
                CameraController::getInstance()->m_currentController->update(unkA0);
                unkA0 *= 0.928f;
                if (unk9C < 0.001f) {
                    unk9C = 0.0f;
                }
                if (unk9C == 0.0f) {
                    unkA4 = true;
                }
            }
        }
    }
}

void stOperatorEndProduction::startOperator() {
    gmResultInfo* resultInfo;
    int i;
    u8 teamNo = 0;
    requestStart();
    m_state = 3;
    resultInfo = g_GameGlobal->m_resultInfo;

    for (i = 0; i < 4; i++) {
        if (m_condition->m_playersInitData[i].m_state != 3 &&
            resultInfo->m_playersResultInfo[m_condition->m_playersInitData[i].m_playerNo].m_unkF == 0)
        {
            unk4C = i;
            teamNo = m_condition->m_playersInitData[i].m_teamNo;
            break;
        }
    }
    int targetPlayerNo = -1;
    for (i = 0; i < 4; i++) {
        if (i != unk4C && m_condition->m_playersInitData[i].m_state != 3 &&
            teamNo == (u8)m_condition->m_playersInitData[i].m_teamNo)
        {
            targetPlayerNo = i;
            break;
        }
    }
    CameraController::getInstance()->changeInput(CameraController::Demo);
    static_cast<cmDemoController*>(CameraController::getInstance()->m_demoController)->setTargetType(9);
    float zoom = 2.0f;
    int rotX = randi(25) - 10;
    int rotY = (randi(30) + 25) * -1;
    unk9C = 120.0f;
    unkA0 = 7.0f;
    switch (m_condition->m_meleeInitData.m_stageKind) {
        case 0x18:
        case 0x25:
        case 0x38:
            rotY = 0;
            rotX = 0;
            break;
    }
    static_cast<cmDemoController*>(CameraController::getInstance()->m_demoController)
        ->setSingleResultParam(unk4C, targetPlayerNo, unk9C, 0.017453292f * rotX, 0.017453292f * rotY, zoom);
}

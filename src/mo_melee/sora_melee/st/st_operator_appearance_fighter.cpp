// BYTES: the sums of the shots load both halves of the left vector first.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#include <cm/cm_controller_ai.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_camera.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <mt/mt_spline.h>
#include <st/operator/st_operator_appearance_fighter.h>
#include <st/operator/st_operator_ready_go.h>
#include <st/stage.h>
#include <types.h>

// TODO: clean up - placeholder names of the facing direction of a player at the start of the match (sora_melee) and of the
// camera controller's method that computes the shot of all fighters (main).
extern "C" float fn_27_23E890(gmGlobalModeMelee* melee, u32 playerNo);
extern "C" void calcStageStartCamPosTarget__14cmAIControllerFP5Vec3fP5Vec3fPfUlPC5Vec3fPC6Rect2D(cmAIController* controller, Vec3f* pos, Vec3f* target, float* unk70, int num, Vec3f* rangePos,
                            float (*ranges)[4]);

// [0, max) random float
static inline float randf(float max) {
    return max * randf();
}

stOperatorAppearanceFighter::stOperatorAppearanceFighter() :
    stOperator("StOperatorAppearanceFighter"),
    unk48(0),
    unk4C(0.0f),
    unk68(0.0f),
    unk6C(0.0f),
    unk90(NULL),
    unk94(0),
    unk95(0),
    unk188(0.0f),
    unk198(1.0f),
    unk19C(1.0f),
    unk1A4(0),
    unk1A8(0.0f),
    unk1AC(0),
    unk1B0(0),
    unk1B4(0) {
    m_state = 0;
    unk190 = 0;
    unk50.set(0.0f, 10.0f, 430.0f);
    unk5C.set(0.0f, 10.0f, 430.0f);
    for (int i = 0; i < 7; i++) {
        unk74[i] = NULL;
    }
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    unk1A8 = 1.0f;
    switch (melee->m_meleeInitData.m_stageKind) {
    case 0x3B:
        unk5C.set(0.0f, 10.0f, 50.0f);
        break;
    default:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 200.0f);
        break;
    case 0x20:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 450.0f);
        break;
    case 0x21:
        unk50.set(0.0f, 10.0f, 230.0f);
        unk5C.set(0.0f, 10.0f, 350.0f);
        break;
    case 0xB:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 300.0f);
        break;
    case 2:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 170.0f);
        break;
    case 3:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 140.0f);
        break;
    case 4:
        unk50.set(0.0f, 10.0f, 140.0f);
        unk5C.set(0.0f, 10.0f, 150.0f);
        break;
    }
}

stOperatorAppearanceFighter::~stOperatorAppearanceFighter() { }

// Goes to the state of the next entered fighter; the states 2 to 5 are those of the players 1 to 4.
void stOperatorAppearanceFighter::setNextPhase() {
    bool isDone = false;
    u8 state = m_state;
    do {
        switch (state) {
        case 1:
            if (isEntryFighter(0) == true) {
                isDone = true;
            }
            state = 2;
            break;
        case 2:
            if (isEntryFighter(1) == true) {
                isDone = true;
            }
            state = 3;
            break;
        case 3:
            if (isEntryFighter(2) == true) {
                isDone = true;
            }
            state = 4;
            break;
        case 4:
            if (isEntryFighter(3) == true) {
                isDone = true;
            }
            state = 5;
            break;
        case 5:
            state = 6;
            isDone = true;
            break;
        case 6:
            state = 7;
            isDone = true;
            break;
        case 7:
            isDone = true;
            break;
        }
    } while (isDone != true);
    m_state = state;
}

bool stOperatorAppearanceFighter::isEntryFighter(int player) {
    stLoaderPlayer* loader = unk74[player];
    if (loader == NULL) {
        return false;
    }
    return loader->isEntry();
}

// The part of the camera work that passes in this frame.
inline float stOperatorAppearanceFighter::getCameraWorkRate() {
    float seconds = unk194 * g_GameGlobal->getGameFrameDelta();
    float rate = 0.0f;
    if (rate != seconds) {
        rate = 1.0f / (60.0f * (unk194 * g_GameGlobal->getGameFrameDelta()));
    }
    return rate;
}

// Moves the camera from one fighter to the next, and at last to the shot of all of them.
bool stOperatorAppearanceFighter::isAppearance() {
    if (unk190 == 1) {
        if (unk1AC == 1) {
            unk1A0 += g_GameGlobal->getGameFrameDelta();
            if (unk1A0 >= 55.0f) {
                unk188 += getCameraWorkRate();
            }
        } else {
            unk188 += getCameraWorkRate();
        }
    } else {
        u8 state = m_state;
        m_positionCurve[0] = unk164;
        m_targetCurve[0] = unk158;
        if (state != 6 && state != 1 && randf() < 0.2f) {
            unk1A4 = 1;
        }
        if (unk1A4 == 1) {
            state = 6;
            unk1AC = unk1B0 + 1;
        }
        switch (state) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (unk1AC >= unk1B0) {
                m_targetCurve[3].set(unk17C.m_x, unk17C.m_y, unk17C.m_z);
            } else {
                m_targetCurve[3] = m_startPos[unk1AC];
            }
            unk1AC++;
            break;
        }
        float offsetY = 10.0f;
        if (unk1AC <= unk1B0) {
            Vec3f pos = m_targetCurve[3] + unk50;
            m_positionCurve[1] = pos;
            m_positionCurve[2] = pos;
            m_positionCurve[3] = pos;
            m_targetCurve[1] = m_targetCurve[3];
            m_targetCurve[2] = m_targetCurve[3];
            unk19C = 1.0f;
            unk1A0 = 0.0f;
            unk194 = 0.083333336f;
        } else {
            m_positionCurve[1] = m_positionCurve[0];
            m_positionCurve[2] = unk5C;
            m_positionCurve[3] = unk5C;
            m_targetCurve[1] = m_targetCurve[0];
            m_targetCurve[2] = m_targetCurve[3];
            unk19C = unk1A8;
            if (state == 5) {
                unk1A0 = 0.0f;
                unk194 = 0.0f;
            } else {
                unk1A0 = 0.0f;
                unk194 = 0.5f;
            }
            offsetY = 0.0f;
        }
        unk188 = 0.0f;
        m_positionCurve[1].m_y += offsetY;
        m_positionCurve[2].m_y += offsetY;
        m_positionCurve[3].m_y += offsetY;
        m_progressCurve[0].set(unk198, 0.0f, 0.0f);
        m_progressCurve[3].set(unk19C, 0.0f, 0.0f);
        m_progressCurve[1].set(unk198, 0.0f, 0.0f);
        m_progressCurve[2].set(unk19C, 0.0f, 0.0f);
        unk190 = 1;
    }
    float rate = unk188;
    if (rate >= 1.0f) {
        unk1A0 += g_GameGlobal->getGameFrameDelta();
        // The frames a shot stays, by the number of fighters.
        const float frames[5] = {25.0f, 205.0f, 75.0f, 35.0f, 25.0f};
        if (unk1A0 >= frames[unk1B0]) {
            unk190 = 0;
            unk188 = 0.0f;
        }
        rate = 1.0f;
    }
    mtBezierCurve(rate, m_targetCurve, &unk158);
    mtBezierCurve(rate, m_positionCurve, &unk164);
    mtBezierCurve(rate, m_progressCurve, &unk170);
    unk198 = unk170.m_x;
    return false;
}

// The number of the entered fighters.
inline int stOperatorAppearanceFighter::getEntryFighterNum() {
    int i;
    int num = 0;
    for (i = 0; i < 4; i++) {
        if (isEntryFighter(i) == true) {
            num++;
        }
    }
    return num;
}

// Whether it is time for the fighter of this place to appear.
inline bool stOperatorAppearanceFighter::isAppearanceTime(int index) {
    // In seconds, by the number of fighters and the place; the last one ends the appearance.
    const float times[5][5] = {
        {2.0f, 0.0f, 0.0f, 0.0f, 3.5f},
        {2.0f, 0.0f, 0.0f, 0.0f, 3.5f},
        {1.5f, 3.0f, 0.0f, 0.0f, 3.5f},
        {0.75f, 1.5f, 2.25f, 0.0f, 3.5f},
        {0.5f, 1.0f, 1.5f, 2.0f, 3.5f},
    };
    if (index > 4) {
        return true;
    }
    return unk4C >= 60.0f * times[getEntryFighterNum()][index];
}

// Lets a fighter appear, in a frame of the game only.
inline void stOperatorAppearanceFighter::entryFighter(int player) {
    if (!unk74[player]->isEntity() && g_GameGlobal->isJustGameFrame()) {
        unk74[player]->entryEntity();
        unk74[player]->lockEntity();
    }
}

// Gives the current shot to the camera.
inline void stOperatorAppearanceFighter::setCamera() {
    gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    if (camera != NULL) {
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_centerPos = unk164;
        camera->m_targetPos = unk158;
        u16 flags = camera->unkFA.m_mask;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask = flags | 0x42;
        camera->m_fovScale = unk198;
        camera->unkD0 = unk70;
        camera->calc();
    }
}

void stOperatorAppearanceFighter::processBegin() {
    if (m_isPause) {
        return;
    }
    if (m_state == 0) {
        return;
    }
    if (m_state == 7) {
        return;
    }
    unk4C += g_GameGlobal->getGameFrameDelta();
    if (unk95 == 0 && m_state != 1 && unk90 != NULL && unk4C >= 30.0f) {
        unk95 = 1;
        static_cast<stOperatorReadyGo*>(unk90)->startOperator();
    }
    switch (m_state) {
    case 1: {
        bool isReady = true;
        for (int i = 0; i < 7; i++) {
            if (isEntryFighter(i) == true) {
                if (unk74[i]->isEmpty() == true) {
                    isReady = false;
                    break;
                }
                if (!unk74[i]->isLoad()) {
                    isReady = false;
                    break;
                }
            }
        }
        if (isReady == true) {
            unk4C = 0.0f;
            for (int i = 0; i < 4; i++) {
                if (!unk74[i]->isEntity() && g_GameGlobal->isJustGameFrame()) {
                    unk74[i]->entryInfoBefore();
                }
            }
            g_gfApplication->unkD0.render();
            setNextPhase();
        }
        break;
    }
    case 2:
        entryFighter(0);
        if (isAppearanceTime(unk94) == true) {
            setNextPhase();
            unk94++;
        }
        break;
    case 3:
        entryFighter(1);
        if (isAppearanceTime(unk94) == true) {
            setNextPhase();
            unk94++;
        }
        break;
    case 4:
        entryFighter(2);
        if (isAppearanceTime(unk94) == true) {
            setNextPhase();
            unk94++;
        }
        break;
    case 5:
        entryFighter(3);
        if (isAppearanceTime(unk94) == true) {
            setNextPhase();
            unk94++;
        }
        break;
    case 6:
        if (!unk1B4) {
            if (!isAppearanceTime(4)) {
                break;
            }
            // The loop only ever looks at the first fighter; the others follow one by one.
            for (int i = 0; i < 7; i++) {
                if (unk74[0]->isEmpty() == true || !unk74[0]->isLoad()) {
                    break;
                }
                entryFighter(0);
            }
            if (isEntryFighter(1)) {
                if (unk74[1]->isEmpty() == true || !unk74[1]->isLoad()) {
                    break;
                }
                entryFighter(1);
            }
            if (isEntryFighter(2)) {
                if (unk74[2]->isEmpty() == true || !unk74[2]->isLoad()) {
                    break;
                }
                entryFighter(2);
            }
            if (isEntryFighter(3)) {
                if (unk74[3]->isEmpty() == true || !unk74[3]->isLoad()) {
                    break;
                }
                entryFighter(3);
            }
            if (isEntryFighter(4)) {
                if (unk74[4]->isEmpty() == true || !unk74[4]->isLoad()) {
                    break;
                }
                entryFighter(4);
            }
            if (isEntryFighter(5)) {
                if (unk74[5]->isEmpty() == true || !unk74[5]->isLoad()) {
                    break;
                }
                entryFighter(5);
            }
            if (isEntryFighter(6)) {
                if (unk74[6]->isEmpty() == true || !unk74[6]->isLoad()) {
                    break;
                }
                entryFighter(6);
            }
        }
        setCamera();
        g_cmAIController->unk94_10 = 1;
        g_cmAIController->resetInternalCameraParam();
        setNextPhase();
        return;
    case 0:
    case 7:
        break;
    }
    if (m_state != 7) {
        isAppearance();
        setCamera();
    }
}

bool stOperatorAppearanceFighter::isEnd() {
    return m_state == 7;
}

// Collects the start positions of the entered fighters and prepares the shots of the camera.
void stOperatorAppearanceFighter::startAppearance() {
    float minY = 999999.0f;
    float maxY = -999999.0f;
    float minX = minY;
    float maxX = maxY;
    bool isFound = false;
    g_cmAIController->unk94_10 = 0;
    if (g_Stage != NULL) {
        unk70 = g_Stage->m_cameraParam1->m_48;
        gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
        unk1AC = 0;
        for (int i = 0; i < 4; i++) {
            if (isEntryFighter(i)) {
                g_Stage->getFighterStartPos(&m_startPos[unk1AC], melee->m_playersInitData[i].m_startPointIdx);
                m_startPos[unk1AC].m_y += 10.0f;
                minY = psMinInPlace(m_startPos[unk1AC].m_y, minY);
                maxY = psMaxInPlace(m_startPos[unk1AC].m_y, maxY);
                minX = psMinInPlace(m_startPos[unk1AC].m_x, minX);
                maxX = psMaxInPlace(m_startPos[unk1AC].m_x, maxX);
                if (!isFound) {
                    isFound = true;
                    unk158 = m_startPos[unk1AC];
                    unk164 = unk158 + unk50;
                    unk164.m_y += 10.0f;
                }
                unk1AC++;
            }
        }
    }
    if (isFound == true) {
        unk17C.set(minX + (maxX - minX) / 2.0f, minY + (maxY - minY) / 2.0f, 0.0f);
    } else {
        unk17C.set(0.0f, 0.0f, 0.0f);
        unk158.set(0.0f, 0.0f, 0.0f);
        unk164 = unk17C + unk50;
    }
    Vec3f rangePos[4];
    float ranges[4][4];
    int num = 0;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 4; i++) {
        if (isEntryFighter(i)) {
            gmPlayerInitData* player = &melee->m_playersInitData[i];
            Vec3f pos;
            g_Stage->getFighterStartPos(&pos, player->m_startPointIdx);
            float lr = fn_27_23E890(g_GameGlobal->m_modeMelee, i);
            g_ftManager->getCameraRange(player->m_characterKind, lr, player->m_scale, &pos, ranges[num], &rangePos[num]);
            num++;
        }
    }
    calcStageStartCamPosTarget__14cmAIControllerFP5Vec3fP5Vec3fPfUlPC5Vec3fPC6Rect2D(g_cmAIController, &unk5C, &unk17C, &unk70, unk1AC, rangePos, ranges);
    // Now and then the camera leaves a fighter out and shows another one longer.
    if (::randf(1.0f) < 0.3f) {
        if (unk1AC == 3) {
            if (::randf(1.0f) < 0.5f) {
                m_startPos[1] = m_startPos[0];
            } else {
                m_startPos[1] = m_startPos[2];
            }
        }
        if (unk1AC == 4) {
            m_startPos[1] = m_startPos[0];
            if (::randf(1.0f) < 0.5f) {
                m_startPos[3] = m_startPos[2];
            } else {
                m_startPos[2] = m_startPos[3];
            }
        }
    }
    unk1B0 = unk1AC;
    unk1AC = 0;
    unk188 = 0.0f;
    unk198 = 1.0f;
    m_state = unk1B4 ? 6 : 1;
    unk190 = 0;
    u16 stageKind = g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind;
    if (stageKind == 5 || stageKind == 8 || stageKind == 0xE) {
        g_GameGlobal->m_stageData->m_motionRatio = 0.1f;
    }
}

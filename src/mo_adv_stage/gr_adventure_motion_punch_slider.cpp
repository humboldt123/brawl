#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_motion_punch_slider.h>

grAdventureMotionPunchSlider* grAdventureMotionPunchSlider::create(s16 mdlIndex, const char* taskName) {
    grAdventureMotionPunchSlider* ground = new (Heaps::StageInstance) grAdventureMotionPunchSlider(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMotionPunchSlider::~grAdventureMotionPunchSlider() { }

void grAdventureMotionPunchSlider::setCulcCallback(gfArchive* archive) {
    m_polyGlowNodeIndex = getNodeIndex(0, "PolyGlowBlue");
    m_292 = 2;
    if (m_polyGlowNodeIndex != 0) {
        makeCalcuCallback(3, Heaps::StageInstance);
        m_calcWorldCallBack.m_nodeCallbackDatas[2].m_nodeIndex = m_polyGlowNodeIndex;
        m_calcWorldCallBack.m_nodeCallbackDatas[2].m_flags = 6;
    } else {
        makeCalcuCallback(2, Heaps::StageInstance);
    }
    setCalcuCallbackRoot(3);
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_nodeIndex = m_ballNodeIndex;
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_flags = 3;
    m_sliderData->m_motionPathData.m_motionRatio = m_sliderData->m_difficultyMotionRatios[advGetDifficultyLevel()];
    grGimmickMotionPathInfo motionPathInfo = { NULL, NULL, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = archive;
    motionPathInfo.m_motionPathData = reinterpret_cast<grGimmickMotionPathData*>(m_sliderData);
    createAttachMotionPath(&motionPathInfo, NULL, "path_locator");
}

void grAdventureMotionPunchSlider::updateMove(float deltaFrame) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    if (m_sliderMotionPath != NULL) {
        pos = m_sliderMotionPath->getPos();
        rot = m_sliderMotionPath->getRot();
    }
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_pos = pos;
    m_calcWorldCallBack.m_nodeCallbackDatas[1].m_rot = rot;
}

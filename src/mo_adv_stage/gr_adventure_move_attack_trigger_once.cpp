#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_move_attack_trigger_once.h>

grAdventureMoveAttackTriggerOnce* grAdventureMoveAttackTriggerOnce::create(s16 mdlIndex, const char* taskName) {
    grAdventureMoveAttackTriggerOnce* ground = new (Heaps::StageInstance) grAdventureMoveAttackTriggerOnce(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

void grAdventureMoveAttackTriggerOnce::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grAdventureMoveAttackGround::startup(data, unk1, layerType);
    grYakumono::disableAttack(0);
    grYakumono::setTeamYakumono(0x11, -1);
}

void grAdventureMoveAttackTriggerOnce::update(float deltaFrame) {
    if (m_gimmickMotionPath != NULL && (int)m_gimmickMotionPath->m_state == 1) {
        m_state = 1;
    }
    // HYPOTHESIS: the phase handlers in the order of m_state (standby, start, moving, stopped).
    typedef void (grAdventureMoveAttackTriggerOnce::*PhaseHandler)(float);
    const PhaseHandler handlers[4] = {
        &grAdventureMoveAttackTriggerOnce::frowStandby,
        &grAdventureMoveAttackTriggerOnce::frowStart,
        &grAdventureMoveAttackTriggerOnce::frowMoving,
        &grAdventureMoveAttackTriggerOnce::frowStopped,
    };
    (this->*handlers[m_state])(deltaFrame);
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureMoveAttackTriggerOnce::frowStandby(float deltaFrame) { }

void grAdventureMoveAttackTriggerOnce::frowStart(float deltaFrame) {
    grYakumono::setAttackGimmick(0, 0, 0, &static_cast<grGimmickMoveAttackTriggerOnceData*>(m_moveAttackData)->m_attackData, NULL);
    m_state = 2;
}

void grAdventureMoveAttackTriggerOnce::frowMoving(float deltaFrame) {
    if (m_gimmickMotionPath != NULL && m_gimmickMotionPath->isMoveEnd()) {
        m_state = 3;
    }
}

void grAdventureMoveAttackTriggerOnce::frowStopped(float deltaFrame) {
    grYakumono::disableAttack(0);
}

grAdventureMoveAttackTriggerOnce::~grAdventureMoveAttackTriggerOnce() { }

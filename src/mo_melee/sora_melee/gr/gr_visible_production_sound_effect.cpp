#include <gr/gr_visible_production.h>
#include <gr/gr_visible_production_sound_effect.h>
#include <mt/mt_vector.h>
#include <revolution/OS/OSError.h>
#include <snd/snd_3d_generator.h>
#include <types.h>

grVisibleProductionSoundEffect* grVisibleProductionSoundEffect::create(grGimmick* ground, const grGimmick::SimpleEffectData* data) {
    return new (Heaps::StageInstance) grVisibleProductionSoundEffect(ground, data);
}

void grVisibleProductionSoundEffect::initialize() { }

void grVisibleProductionSoundEffect::remove() { }

void grVisibleProductionSoundEffect::productFlowStandby() { }

void grVisibleProductionSoundEffect::productFlowStart() {
    m_frame = 0.0f;
    m_started = false;
    m_soundHandle = -1;
    setState(VisibleProduction_Executing);
}

// Asks for the sound at the start frame and lets it follow the "sound_effect_node" of the ground until it is over.
void grVisibleProductionSoundEffect::productFlowProducing(float deltaFrame) {
    if (!m_started) {
        if (m_frame >= m_startFrame) {
            m_soundHandle = m_generator.prepareSE(m_soundId, -1);
            if (m_soundHandle < 0) {
                // "The SE has an invalid ID assigned. ID = %d"
                OSReport("\x82\x72\x82\x64\x82\xc9\x96\xb3\x8c\xf8\x82\xcc\x82\x68\x82\x63\x82\xaa\x90\x55\x82\xe7\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81" "BID = %d\n", m_soundId);
                setState(VisibleProduction_Finished);
            }
            if (!m_ground->getNodePosition(&m_pos, 0, "sound_effect_node")) {
                m_ground->getNodePosition(&m_pos, 0, u32(0));
            }
            m_generator.setPos(&m_pos);
            if (m_soundHandle >= 0) {
                m_generator.startSE(m_soundHandle, 0);
            }
            m_visiblePermission = true;
            m_started = true;
        } else {
            m_frame += deltaFrame;
        }
    } else if (!m_generator.isPlay(m_soundHandle)) {
        setState(VisibleProduction_Finished);
    } else {
        if (!m_ground->getNodePosition(&m_pos, 0, "sound_effect_node")) {
            m_ground->getNodePosition(&m_pos, 0, u32(0));
        }
        m_generator.setPos(&m_pos);
    }
}

void grVisibleProductionSoundEffect::productFlowEnd() { }

void grVisibleProductionSoundEffect::setForcedEnding() { }

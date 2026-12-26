#include <mt/mt_matrix.h>
#include <revolution/GX/GXTypes.h>
#include <sora_adv_stage/gr_adventure_mine.h>
#include <snd/snd_system.h>

// BYTES: the zero lookup statics of the material functions are in .data (the original keeps them next to the strings).
#pragma explicit_zero_data on

// TODO(link): all 8 functions are exact but the test link is 0x10 bytes short in .data: the original unit also keeps a copy of
// "effect_locator" as the very last 0x10 bytes of its .data (after the RTTI blob at 0xC018), unreferenced. Ours has no such
// copy; a literal in startup lands in front of the statics instead and moves every .data object by 0x10.

grAdventureMine* grAdventureMine::create(s16 mdlIndex, const char* taskName) {
    grAdventureMine* mine = new (Heaps::StageInstance) grAdventureMine(taskName);
    if (mine != NULL) {
        mine->setMdlIndex(mdlIndex);
    }
    return mine;
}

void grAdventureMine::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmickBlock::startup(data, unk1 | 0x108, layerType);
    setCalcuCallbackRoot(8);
    setSoundEffect(0, 0x2279, Vec2f(0.0f, 0.0f));
    setBlockEffect(this, 0, 0x1030022);
    grGimmick::changeNodeAnim(0, 0);
}

void grAdventureMine::processUpdate() {
    if (m_isUpdate) {
        grGimmick::processUpdate();
    }
}

void grAdventureMine::update(float deltaFrame) {
    grGimmick::updateCallback(0);
    m_isUpdate = false;
}

void grAdventureMine::callWarning() {
    if (!m_isWarning) {
        GXColor bodyColor = {0xFF, 0x38, 0x7C, 0xFF};
        GXColor glowColor = {0xFF, 0x29, 0x5E, 0xFF};
        static u32 s_bodyId = 1;
        static u32 s_bodyModel = 0;
        setMaterialTevColor(&s_bodyId, "MineBody01", reinterpret_cast<u32*>(&bodyColor), &s_bodyModel);
        static u32 s_glowId = 0;
        static u32 s_glowModel = 0;
        setMaterialColor(&s_glowId, "MineGliw01", reinterpret_cast<u32*>(&glowColor), &s_glowModel);
        g_sndSystem->playSE(static_cast<SndID>(0x2278), -1, 0, 0, -1);
        m_isWarning = true;
    }
}

void grAdventureMine::callCancelWarning() {
    if (m_isWarning == 1) {
        GXColor bodyColor = {0xAC, 0xFF, 0x3B, 0xFF};
        GXColor glowColor = {0x7E, 0xFF, 0x28, 0xFF};
        static u32 s_bodyId = 1;
        static u32 s_bodyModel = 0;
        setMaterialTevColor(&s_bodyId, "MineBody01", reinterpret_cast<u32*>(&bodyColor), &s_bodyModel);
        static u32 s_glowId = 0;
        static u32 s_glowModel = 0;
        setMaterialColor(&s_glowId, "MineGliw01", reinterpret_cast<u32*>(&glowColor), &s_glowModel);
        m_isWarning = false;
    }
}

void grAdventureMine::callBreak() {
    Matrix matrix(true);
    getMatrix(&matrix);
    Vec3f pos = matrix.getTranslation();
    startGimmickSE(0);
    startGimmickEffect(0);
}

grAdventureMine::~grAdventureMine() { }

#include <gf/gf_pad_system.h>
#include <memory.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector.h>
#include <mu/selchar/mu_selchar.h>
#include <mu/selchar/mu_selchar_coin.h>
#include <mu/selchar/mu_selchar_hand.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <gf/gf_heap_manager.h>
#include <stdio.h>
#include <string.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>

extern "C" nw4r::g3d::ScnMdl* fn_801B0A28(u8*, MEMAllocator*, nw4r::g3d::ResMdl, nw4r::math::MTX34*, u32*, nw4r::math::MTX34*,
                                         nw4r::math::MTX33*, nw4r::math::MTX34*, int, int,
                                         nw4r::g3d::DrawResMdlReplacement*, u32*, int);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* mdl, u32 nodeId, const Matrix* mtx);

muSelCharHand* muSelCharHand::create(InitData* data) {
    muSelCharHand* hand = new (Heaps::MenuInstance) muSelCharHand();
    hand->m_scnGroup = data->m_scnGroup;
    hand->m_selCharPlayerArea = data->m_playerArea;
    hand->createHandMdlAnim(data->m_resFile, data->m_drawPrio);
    hand->setCharAnimID(1, false);
    float x = data->m_pos.m_x;
    float y = data->m_pos.m_y;
    hand->m_startPos.m_x = x;
    hand->m_startPos.m_y = y;
    hand->m_pos.m_x = x;
    hand->m_pos.m_y = y;
    hand->updateMtx();
    return hand;
}

muSelCharHand::muSelCharHand() : gfTask("muSelCharHandTask", Category_Menu, 0xF, 8, true) {
    m_scnGroup = nullptr;
    m_scnMdl = nullptr;
    m_texPatAnm = nullptr;
    m_clrAnm = nullptr;
    m_chrBlend = nullptr;
    m_charAnimId = 0;
    m_selCharPlayerArea = nullptr;
    m_selCharCoin = nullptr;
    m_mode = Mode_Normal;
    m_modeArg = 0;
    m_collKind = 0;
    m_collArg = 0;
    m_isStopped = false;
    m_bButtonCnt = 0;
    m_scale = 0.75f;
    m_inScene = false;
    m_unkD4 = 0;
    m_unkD8 = 0;
    m_banVisible = false;
    unk2C_b1 = false;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.16f;
    m_startPos.m_x = 0.0f;
    m_startPos.m_y = 0.0f;
    m_startPos.m_z = 0.16f;
    m_collRect[0] = 0.0f;
    m_collRect[1] = 0.0f;
    m_collRect[2] = 0.0f;
    m_collRect[3] = 0.0f;
    for (int i = 0; i < CharAnim_Num; i++) {
        m_chrAnms[i] = nullptr;
    }
}

muSelCharHand::~muSelCharHand() {
    if (m_scnMdl) {
        m_scnMdl->Destroy();
    }
    if (m_texPatAnm) {
        m_texPatAnm->Destroy();
    }
    if (m_clrAnm) {
        m_clrAnm->Destroy();
    }
    if (m_chrBlend) {
        m_chrBlend->Destroy();
    }
    for (int i = 0; i < CharAnim_Num; i++) {
        if (m_chrAnms[i]) {
            m_chrAnms[i]->Destroy();
        }
    }
}

// Builds the model of the hand, the animations of its number and of its color, and the blend of its poses.
void muSelCharHand::createHandMdlAnim(nw4r::g3d::ResFile* resFile, int drawPrio) {
    char mdlName[] = "MenSelchrCursorA_TopN";
    char animName[0x40];
    nw4r::g3d::AnmObjChrRes* anim;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    nw4r::g3d::ResMdl mdl = resFile->GetResMdl("MenSelchrCursorA_TopN");
    m_scnMdl = nw4r::g3d::ScnMdl::Construct(allocator, NULL, mdl, 0x10B, 1, fn_801B0A28);
    m_scnMdl->SetPriorityDrawOpa(drawPrio);
    m_scnMdl->SetPriorityDrawXlu(drawPrio);
    strcpy(animName, mdlName);
    strcat(animName, "__0");
    nw4r::g3d::ResAnmTexPat texPat = resFile->GetResAnmTexPat(animName);
    m_texPatAnm = nw4r::g3d::AnmObjTexPatRes::Construct(allocator, NULL, texPat, mdl, false);
    m_texPatAnm->Bind(mdl);
    m_scnMdl->SetAnmObj((nw4r::g3d::AnmObj*)m_texPatAnm, nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_NOT_SPECIFIED);
    m_texPatAnm->SetUpdateRate(0.0f);
    nw4r::g3d::ResAnmClr clr = resFile->GetResAnmClr(animName);
    m_clrAnm = nw4r::g3d::AnmObjMatClrRes::Construct(allocator, NULL, clr, mdl, false);
    m_clrAnm->Bind(mdl);
    m_scnMdl->SetAnmObj((nw4r::g3d::AnmObj*)m_clrAnm, nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_NOT_SPECIFIED);
    m_clrAnm->SetUpdateRate(0.0f);
    m_chrBlend = nw4r::g3d::AnmObjChrBlend::Construct(allocator, NULL, mdl, CharAnim_Num);
    for (int i = 0; i < CharAnim_Num; i++) {
        sprintf(animName, "%s__%02d", mdlName, i);
        nw4r::g3d::ResAnmChr chr = resFile->GetResAnmChr(animName);
        anim = nw4r::g3d::AnmObjChrRes::Construct(allocator, NULL, chr, mdl, false);
        anim->Bind(mdl);
        anim->SetUpdateRate(1.0f);
        m_chrBlend->Attach(i, anim);
        m_chrBlend->SetWeight(i, 0.0f);
        m_chrAnms[i] = anim;
    }
    m_scnMdl->SetAnmObj((nw4r::g3d::AnmObj*)m_chrBlend, nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_NOT_SPECIFIED);
}

inline bool muSelCharHand::isVisibleMode(int mode) {
    // BYTES: an unsigned compare of the mode (one cmplwi, no test for a negative mode)
    if ((u32)mode <= Mode_Put && m_selCharPlayerArea->m_controllerNo >= 0) {
        return true;
    }
    return false;
}

int muSelCharHand::getPlayerNo() {
    return m_selCharPlayerArea->m_areaIdx;
}

// The number of the player on the hand.
void muSelCharHand::updatePlayerNo() {
    m_texPatAnm->SetFrame(m_selCharPlayerArea->m_areaIdx + 1);
}

void muSelCharHand::updateColorNo() {
    m_clrAnm->SetFrame(m_selCharPlayerArea->getColorNo(true));
}

// The hand is hidden while its player has no controller.
void muSelCharHand::updateControllerNo() {
    bool visible;
    if (m_selCharPlayerArea->m_controllerNo >= 0) {
        visible = isVisibleMode(m_mode);
    } else {
        setForceNomalMode();
        visible = false;
    }
    setVisible(visible);
}

void muSelCharHand::setBanVisible(bool ban) {
    m_banVisible = ban;
    bool visible = m_inScene;
    setVisible(visible);
}

// Puts the model of the hand where the hand is.
void muSelCharHand::updateMtx() {
    Vec3f scale(m_scale, m_scale, 1.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    Matrix mtx;
    mtx.setSRT(scale, rot, m_pos);
    ScnMdl_SetNodeMtx(m_scnMdl, 0, &mtx);
}

// The poses that the hand blends to; it changes from and to the others at once.
static const bool sIsBlendAnim[muSelCharHand::CharAnim_Num] = {
    true, true, true, true, true, true, false, true, false, false, false,
};

void muSelCharHand::setCharAnimID(int id, bool force) {
    bool blend;
    if (force || !sIsBlendAnim[m_charAnimId] || !sIsBlendAnim[id]) {
        blend = false;
    } else {
        blend = true;
    }
    if (!blend) {
        for (int i = 0; i < CharAnim_Num; i++) {
            m_chrBlend->SetWeight(i, i == id ? 1.0f : 0.0f);
        }
    }
    nw4r::g3d::AnmObjChrRes* anim = m_chrAnms[id];
    if (anim->m_anmChrFile->m_loopMode == 0) {
        anim->SetFrame(0.0f);
    }
    m_charAnimId = id;
}

// The frame of the color animation of each team color.
static const u8 sTeamColorFrame[] = { 1, 2, 4 };

void muSelCharHand::updateMeleeKind() {
    float frame;
    if (m_selCharPlayerArea->isTeamBattle()) {
        frame = sTeamColorFrame[m_selCharPlayerArea->m_teamColor];
    } else {
        frame = m_selCharPlayerArea->m_areaIdx;
        frame = 1.0f + frame;
    }
    m_clrAnm->SetFrame(frame);
}

void muSelCharHand::updateTeamColor() {
    float frame;
    if (m_selCharPlayerArea->isTeamBattle()) {
        frame = sTeamColorFrame[m_selCharPlayerArea->m_teamColor];
    } else {
        frame = m_selCharPlayerArea->m_areaIdx;
        frame = 1.0f + frame;
    }
    m_clrAnm->SetFrame(frame);
}

// The hand blends to its pose: the weight of the pose grows and the weights of the others fall, a quarter a frame.
void muSelCharHand::processDefault() {
    for (int i = 0; i < CharAnim_Num; i++) {
        float weight = m_chrBlend->GetWeight(i);
        if (i == m_charAnimId) {
            if (weight < 1.0f) {
                weight += 0.25f;
                if (weight > 1.0f) {
                    weight = 1.0f;
                }
            }
        } else if (weight > 0.0f) {
            weight -= 0.25f;
            if (weight < 0.0f) {
                weight = 0.0f;
            }
        }
        m_chrBlend->SetWeight(i, weight);
    }
}

void muSelCharHand::setMode(int mode, int arg) {
    bool visible = isVisibleMode(mode);
    setVisible(visible);
    m_mode = mode;
    m_modeArg = arg;
}

// Whatever the hand does ends at once: it drops the coin or closes the window that it works on.
void muSelCharHand::setForceNomalMode() {
    int arg;
    int* argPtr = &arg;
    if (argPtr != nullptr) {
        *argPtr = m_modeArg;
    }
    switch (m_mode) {
    case Mode_Normal:
        break;
    case Mode_Catch:
    case Mode_Take:
        m_selCharCoin->setHand(nullptr);
        m_selCharCoin = nullptr;
        m_scale = 0.75f;
        updateMtx();
        break;
    case Mode_Put:
        break;
    case 5:
        m_selCharPlayerArea->m_selCharTask->m_selCharPlayerAreas[arg]->closeHandiList();
        break;
    case 6:
        m_selCharPlayerArea->m_selCharTask->m_selCharPlayerAreas[arg]->closeCpLevelList();
        break;
    case 7:
        m_selCharPlayerArea->m_selCharTask->m_selCharPlayerAreas[arg]->closeNameList();
        break;
    case 8:
        m_selCharPlayerArea->m_selCharTask->m_selCharPlayerAreas[arg]->closeNameEntry();
        break;
    case 4:
        m_selCharPlayerArea->m_selCharTask->setRuleNumHoldCursorVisible(false);
        break;
    }
    setMode(Mode_Normal, 0);
}

// The hand takes the coin from the picture of a character: it points at it from its side of the coin.
void muSelCharHand::catchCoin(muSelCharCoin* coin) {
    Vec2f coinPos = coin->getPos();
    Vec2f pos = getPos();
    setCharAnimID(coinPos.m_x > pos.m_x ? 9 : 10, false);
    setMode(Mode_Catch, 0);
    m_selCharCoin = coin;
    if (!coin) {
        m_scale = 0.75f;
        updateMtx();
    } else {
        m_scale = 1.0f;
        // MATCH-ONLY: updateMtx, written out for the places of its two vectors on the stack. The original inlines it
        // through a setter of the coin, whose name is not known.
        Vec3f rot;
        Vec3f scale(m_scale, m_scale, 1.0f);
        rot.m_x = 0.0f;
        rot.m_y = 0.0f;
        rot.m_z = 0.0f;
        Matrix mtx;
        mtx.setSRT(scale, rot, m_pos);
        ScnMdl_SetNodeMtx(m_scnMdl, 0, &mtx);
    }
}

void muSelCharHand::takeCoin(muSelCharCoin* coin) {
    setCharAnimID(2, false);
    setMode(Mode_Take, 0);
    m_selCharCoin = coin;
    if (!coin) {
        m_scale = 0.75f;
        updateMtx();
    } else {
        m_scale = 1.0f;
        // MATCH-ONLY: updateMtx, written out for the places of its two vectors on the stack. The original inlines it
        // through a setter of the coin, whose name is not known.
        Vec3f rot;
        Vec3f scale(m_scale, m_scale, 1.0f);
        rot.m_x = 0.0f;
        rot.m_y = 0.0f;
        rot.m_z = 0.0f;
        Matrix mtx;
        mtx.setSRT(scale, rot, m_pos);
        ScnMdl_SetNodeMtx(m_scnMdl, 0, &mtx);
    }
}

void muSelCharHand::putCoin() {
    setCharAnimID(8, false);
    setMode(Mode_Put, 0);
    m_selCharCoin = nullptr;
    m_scale = 0.75f;
    updateMtx();
}

void muSelCharHand::main() {
    if (m_selCharPlayerArea->_0 == 1) {
        return;
    }
    switch (m_mode) {
    case Mode_Normal:
        moveProc();
        break;
    case Mode_Catch:
        // The hand waits for the coin to reach it.
        if (m_selCharCoin->m_mode != muSelCharCoin::Mode_Jump) {
            setMode(Mode_Normal, 0);
        }
        break;
    case Mode_Take:
        coinTakeProc();
        break;
    case Mode_Put: {
        // The hand is normal again once the animation of putting the coin down has ended.
        nw4r::g3d::AnmObjChrRes* anim = m_chrAnms[8];
        int length = anim->m_anmChrFile->m_animLength;
        if (anim->GetFrame() >= length - 1.0f) {
            setMode(Mode_Normal, 0);
        }
        break;
    }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    bButtonHoldProc();
}

// Where the hand can move on the screen.
extern const Rect2D sMoveRect;

// The fighter modules name this clamp in their link maps.
static inline float clampf(float value, float lo, float hi) {
    value = nw4r::math::FSelect(value - lo, value, lo);
    return nw4r::math::FSelect(value - hi, hi, value);
}

// The link maps name this helper of the vectors.
static inline bool mtIsZero(float value) {
    bool result = false;
    float magnitude = __fabs(value);
    if (magnitude < 0.00001f) {
        result = true;
    }
    return result;
}

// The hand moves with the stick, and its pose follows what is under it.
void muSelCharHand::moveProc() {
    const Rect2D& rect = sMoveRect;
    int arg = 0;
    if (m_selCharPlayerArea->m_controllerNo < 0) {
        m_unkD4 = 0;
        m_unkD8 = 0;
        return;
    }
    Vec2f stick;
    Vec2f pos;
    Vec2f move;
    stick = getControllerStick(m_selCharPlayerArea->m_controllerNo);
    pos = getPos();
    move = stick * 0.83f;
    pos += move;
    pos.m_x = clampf(pos.m_x, rect.m_left, rect.m_right);
    pos.m_y = clampf(pos.m_y, rect.m_down, rect.m_up);
    m_pos.m_x = pos.m_x;
    m_pos.m_y = pos.m_y;
    // MATCH-ONLY: updateMtx, written out. The original inlines it through a setter of the hand, whose name is not known;
    // called directly, the two vectors swap their places on the stack.
    {
        Vec3f scale(m_scale, m_scale, 1.0f);
        Vec3f rot(0.0f, 0.0f, 0.0f);
        Matrix mtx;
        mtx.setSRT(scale, rot, m_pos);
        ScnMdl_SetNodeMtx(m_scnMdl, 0, &mtx);
    }
    bool still = false;
    if (mtIsZero(move.m_x) && mtIsZero(move.m_y)) {
        still = true;
    }
    m_isStopped = !still;
    int area = getScreenArea();
    setCharAnimByCondition(area, getCollKind(&arg, nullptr));
}

// BYTES: defined after its user, which reaches it by its own address instead of through the pool of the constants.
const Rect2D sMoveRect = { -32.0f, 32.0f, 21.5f, -21.5f };

// What moves the hand on each type of controller.
struct muSelCharHandPadUse {
    u8 m_dpad : 1;
    u8 m_stick : 1;
};
static const muSelCharHandPadUse sPadUse[] = { { 1, 1 }, { 1, 1 }, { 1, 0 }, { 1, 1 } };

// The stick of the controller of the player, or its direction buttons (they speed up while they are held).
Vec2f muSelCharHand::getControllerStick(int controllerNo) {
    Vec2f result(0.0f, 0.0f);
    Vec2f stick(0.0f, 0.0f);
    Vec2f dpad(0.0f, 0.0f);
    Vec2f scaled(0.0f, 0.0f);
    // HYPOTHESIS: a vector that the original clears and does not use
    Vec2f unused(0.0f, 0.0f);
    Vec2f dir(0.0f, 0.0f);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(controllerNo, &pad);
    if (pad.m_error != 0) {
        m_unkD4 = 0;
        m_unkD8 = 0;
        return result;
    }
    bool useDpad = sPadUse[pad.m_controllerType].m_dpad;
    bool useStick = sPadUse[pad.m_controllerType].m_stick;
    if (useDpad) {
        if (pad.m_buttonsCurrentFrame2.bits & 0x2) {
            if (m_unkD8 < 0) {
                m_unkD8 = 0;
            }
            m_unkD8++;
        } else if (pad.m_buttonsCurrentFrame2.bits & 0x1) {
            if (m_unkD8 > 0) {
                m_unkD8 = 0;
            }
            m_unkD8--;
        } else {
            m_unkD8 = 0;
        }
        if (pad.m_buttonsCurrentFrame2.bits & 0x8) {
            if (m_unkD4 < 0) {
                m_unkD4 = 0;
            }
            m_unkD4++;
        } else if (pad.m_buttonsCurrentFrame2.bits & 0x4) {
            if (m_unkD4 > 0) {
                m_unkD4 = 0;
            }
            m_unkD4--;
        } else {
            m_unkD4 = 0;
        }
        if (__abs(m_unkD8) >= 7) {
            dpad.m_x = m_unkD8 > 0 ? 1.0f : -1.0f;
        } else {
            dpad.m_x = m_unkD8 / 7.0f;
        }
        if (__abs(m_unkD4) >= 7) {
            dpad.m_y = m_unkD4 > 0 ? 1.0f : -1.0f;
        } else {
            dpad.m_y = m_unkD4 / 7.0f;
        }
    } else {
        m_unkD4 = 0;
        m_unkD8 = 0;
    }
    if (useStick) {
        int max = 0x50;
        int value = __abs(pad.m_stickX);
        if (value > 15.0f) {
            stick.m_x = ((float)(value < max ? value : max) - 15.0f) / ((float)max - 15.0f);
            if (pad.m_stickX < 0) {
                stick.m_x = -stick.m_x;
            }
        }
        value = __abs(pad.m_stickY);
        if (value > 15.0f) {
            stick.m_y = ((float)(value < max ? value : max) - 15.0f) / ((float)max - 15.0f);
            if (pad.m_stickY < 0) {
                stick.m_y = -stick.m_y;
            }
        }
        dir = stick;
        dir.normalize();
        float length = stick.length();
        if (length > 1.0f) {
            length = 1.0f;
        }
        scaled = dir * (length * length);
    }
    if (dpad.m_x != 0.0f || dpad.m_y != 0.0f) {
        result = dpad;
    } else {
        result = scaled;
    }
    return result;
}

// What is under the hand: the parts of the screen, then the coins and the areas of the players. `arg` receives the coin
// or the area for the kinds that have one, `rect` the rectangle of what was hit.
int muSelCharHand::getCollKind(int* arg, float* rect) {
    muSelCharTask* task = m_selCharPlayerArea->m_selCharTask;
    Vec2f pos = getPos();
    Vec2f handPos = pos;
    if (m_selCharPlayerArea->m_controllerNo < 0) {
        return 0;
    }
    int screenArea = getScreenArea();
    Rect2D hitRect;
    int collArg;
    int collKind = task->getCollKind(&hitRect, &handPos);
    if (collKind == 0) {
        if (screenArea == 1) {
            collArg = task->getCollCoin(&hitRect, &handPos, m_selCharPlayerArea->m_areaIdx);
            collKind = collArg >= 0;
        }
        if (screenArea == 2) {
            collKind = task->getCollKindPlayerArea(&hitRect, &collArg, &handPos, m_selCharPlayerArea->m_areaIdx);
        }
    }
    if (arg && ((collKind >= 0x1b && collKind < 0x27) || collKind == 1)) {
        *arg = collArg;
    }
    if (rect && collKind != 0) {
        rect[0] = hitRect.m_left;
        rect[1] = hitRect.m_right;
        rect[2] = hitRect.m_up;
        rect[3] = hitRect.m_down;
    }
    return collKind;
}

void muSelCharHand::saveCollKind() {
    m_collKind = getCollKind(&m_collArg, m_collRect);
}

int muSelCharHand::loadCollKind(int* arg, float* rect) {
    if (arg) {
        *arg = m_collArg;
    }
    if (rect) {
        rect[0] = m_collRect[0];
        rect[1] = m_collRect[1];
        rect[2] = m_collRect[2];
        rect[3] = m_collRect[3];
    }
    return m_collKind;
}

// The pose of the hand over the things that are not characters: what is under the hand, and the pose.
struct muSelCharHandCollAnim {
    u8 m_collKind;
    u8 m_animId;
};
static const muSelCharHandCollAnim sCollAnim[] = { { 2, 4 }, { 4, 4 }, { 0, 0 } };

// Picks the pose of the hand from where it is and what is under it.
void muSelCharHand::setCharAnimByCondition(int area, int collKind) {
    int id;
    if (collKind == 8) {
        id = 5;
    } else if (area == 1) {
        if (m_selCharCoin) {
            id = 7;
        } else if (collKind == 1) {
            id = 3;
        } else {
            id = 2;
        }
    } else {
        id = 1;
        for (int i = 0; i < 3; i++) {
            if (collKind == sCollAnim[i].m_collKind) {
                id = sCollAnim[i].m_animId;
                break;
            }
        }
    }
    if (id != m_charAnimId) {
        setCharAnimID(id, false);
    }
}

// The hand moves to its coin, a limited distance a frame, and is normal again once it is there.
void muSelCharHand::coinTakeProc() {
    Vec2f pos;
    Vec2f move;
    Vec2f coinPos = m_selCharCoin->getPos();
    pos = getPos();
    move = coinPos - pos;
    float length = move.length();
    bool arrived;
    if (length > 8.0f) {
        move *= 8.0f / length;
        arrived = false;
    } else {
        arrived = true;
    }
    pos += move;
    m_pos.m_x = pos.m_x;
    m_pos.m_y = pos.m_y;
    // MATCH-ONLY: updateMtx, written out. The original inlines it through a setter of the hand, whose name is not known;
    // called directly, the two vectors swap their places on the stack.
    {
        Vec3f scale(m_scale, m_scale, 1.0f);
        Vec3f rot(0.0f, 0.0f, 0.0f);
        Matrix mtx;
        mtx.setSRT(scale, rot, m_pos);
        ScnMdl_SetNodeMtx(m_scnMdl, 0, &mtx);
    }
    if (arrived) {
        setMode(Mode_Normal, 0);
    }
}

int muSelCharHand::getScreenArea() {
    return muSelCharTask::getScreenArea(getPos());
}

// Counts the frames that the B button is held (the hand goes back when it is held long enough).
void muSelCharHand::bButtonHoldProc() {
    if (m_selCharPlayerArea->m_controllerNo < 0) {
        m_bButtonCnt = 0;
        return;
    }
    // HYPOTHESIS: modes 4 to 8 are the lists and the name entry, where B closes the window instead.
    // BYTES: one unsigned compare of the mode minus 4.
    if ((u32)(m_mode - 4) <= 4) {
        m_bButtonCnt = 0;
        return;
    }
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_selCharPlayerArea->m_controllerNo, &pad);
    if (pad.m_buttonsCurrentFrame2.bits & gfPadButtons::B) {
        m_bButtonCnt++;
    } else {
        m_bButtonCnt = 0;
    }
}

void muSelCharHand::resetBButtonCnt() {
    m_bButtonCnt = 0;
}

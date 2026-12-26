// BYTES: the native unit addresses every constant through its own symbol, never through one pooled base register.
#pragma pool_data off
#define NW4R_G3D_RES_TLUT_OBJ_DATA
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gr/gr_madein.h>
#include <math.h>
#include <memory.h>
#include <ef/ef_screen_handle.h>
#include <mt/mt_prng.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <stdlib.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>
#include <snd/snd_system.h>
#include <sora/ms_message.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

#include <st_croll/st_croll.h>

#pragma dont_inline on
inline bool gfPadStatus::bitcheckEdgeOn(u32 mask) const {
    u32 bits = m_buttonsPressedThisFrame.bits & mask;
    return ((-bits) | bits) >> 31;
}

inline bool SoraCharacterRoll::TargetCursor::isShoot() const {
    return (m_flags >> 1) & 1;
}

inline const nw4r::math::VEC2& SoraCharacterRoll::TargetCursor::getScreenPosition() const {
    return m_screenPos;
}

inline int SoraCharacterRoll::ResultInfo::getGameCoinNum() const {
    return m_coinNum;
}

#pragma dont_inline reset


// ----- things of main.dol that have no name yet (the address is the one of main.dol) -----

// gfCamera::init(): the default values of a camera
// gfCamera::calc(): updates the camera from its settings
// gfCamera::getScreenPosition2WorldVector(): the vector from the camera through a place of the screen
// GameGlobal::getCharaAppFlag() / getAssistAppFlag(): bit sets of the fighters / assist trophies that appeared
// gmAddCoin(): adds coins to the coins of the player
extern "C" void fn_80051440(int coins);

// efScreen::cancelFill(frames, handle)
// TODO: clean up: the screen fill handles are kept as u8 here (efScreen::cancelFill takes an efScreenHandle*).
// ScnGroup::Construct(allocator, size, capacity)
extern "C" void* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);

namespace nw4r {
namespace math {
VEC2* VEC2Normalize(VEC2* pOut, const VEC2* pIn);
VEC2* VEC2Maximize(VEC2* pOut, const VEC2* pA, const VEC2* pB);
VEC2* VEC2Minimize(VEC2* pOut, const VEC2* pA, const VEC2* pB);
}  // namespace math
}  // namespace nw4r

// The sound that stops the music with a fade (sndBgmRateSystem): lbl_805A01D8 is a global of main.dol that has no name yet.
class sndBgmRateSystem {
public:
    void stopBGM(int frames);
};

extern sndBgmRateSystem* lbl_805A01D8;

// ----- the names that scroll by -----

#include <st_croll/st_croll_names.h>

// How the roll is arranged. Five lists, in the order of the roll: each one has its own number of entries, its names, and
// the layout of its rows.
struct CrollKindInfo {
    int m_count;                    // how many entries the list can have
    const char** m_names;           // the names (credits) of the entries
};

static CrollKindInfo sKindInfo[5] = {
    {47, sFighterNames}, {28, sAssistNames}, {32, sPokemonNames}, {4, sItemNames}, {630, sTrophyNames},
};

// Which fighter picture belongs to the slot of the roll for the player (the 46 slots of the select screen).
static u8 sRollFighterId[48] = {
    0x00, 0x01, 0x02, 0x03, 0x17, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
    0x0F, 0x0F, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1B,
    0x1D, 0x1B, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x24, 0x28, 0x2B, 0x2D, 0x2E, 0x0B, 0x14, 0x00, 0x00,
};

// The fighters that share one slot of the select screen (Pokemon Trainer's three, the Ice Climbers, Zero Suit Samus and
// Sheik...): when one of the family is chosen the whole family is listed in the roll.
static int sFamilyZelda[2] = {0x0D, 0x0E};

static int sFamilyPopo[2] = {0x03, 0x17};

static int sFamilyTrainer[4] = {0x1B, 0x1C, 0x1D, 0x1E};

// How many coins the shots are worth, by the difficulty (0 - 4).
static float sCoinRate[6] = {0.07f, 0.085f, 0.1f, 0.12f, 0.14f, 0.0f};

// The layout of the rows of each list: entries per row, the x of the first entry, the distance between entries, the
// distance between rows, and the scale of the picture / the name.
struct CrollRowLayout {
    int m_columns;
    float m_x;
    float m_dx;
    float m_dy;
    float m_scalePicture;
    float m_scaleText;
};

static CrollRowLayout sRowLayout[5] = {
    {2, -85.0f, 105.0f, 36.0f, 0.2f, 0.24000001f}, {2, -85.0f, 105.0f, 30.0f, 0.2f, 0.24000001f},
    {3, -90.0f, 65.0f, 24.0f, 0.2f, 0.2f},         {3, -95.0f, 70.0f, 24.0f, 0.2f, 0.2f},
    {3, -75.0f, 115.0f, 12.0f, 0.2f, 0.152f},
};

// The names of the materials of the result screen that show the digits (hits, entries, coins).
static const char* sDigitMaterials[10] = {
    "NumHitL1", "NumHitL2", "NumHitL3", "NumHitR1", "NumHitR2", "NumHitR3",
    "NumCoin1", "NumCoin2", "NumCoin3", "NumCoin4",
};

extern int sKindCount[5];
extern int sKindFirstBit[5];

// ----- the stage -----

stCharacterRoll* stCharacterRoll::create() {
    return new (Heaps::StageInstance) stCharacterRoll();
}

bool stCharacterRoll::isEnd() {
    return m_state == 4;
}

stCharacterRoll::stCharacterRoll() : stMelee("stCharacterRoll", Stages::CharacterRoll) {
    m_resFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_anmCamera = nw4r::g3d::ResAnmCamera();
    m_scnGroup = NULL;
    m_scnProc = NULL;
    m_grWorld = NULL;
    m_fillId = -1;
    m_state = 0;
    m_isSkip = 0;
    m_panelState = 0;
    m_cursor = NULL;
    m_pictures = NULL;
    m_texts = NULL;
    m_panels = NULL;
    m_result = NULL;
    m_numShown = 0;
    m_unk224 = 0;
    m_numPanels = 0;
}

// The fill of the screen that the result requested is taken back when it goes away.
inline SoraCharacterRoll::ResultInfo::~ResultInfo() {
    if ((m_flags & 2) != 0) {
        efScreenHandle id = m_fillHandle;
        g_efScreen->cancelFill(&id, 0.0f);
        m_flags &= ~2;
    }
}

// ----- the result of the minigame -----


// Shows the digits of the result (0 - 9, 10 = nothing, 11 = the empty slot) in the ten digit slots of the result screen: the
// hits (3), the entries that were on the roll (3) and the coins (4), without leading zeros. The last `numSpinning` digits
// still spin (they are random); all slots are empty when it is negative.
inline void SoraCharacterRoll::ResultInfo::setDigits(int numSpinning) {
    int digits[10];
    int numEntries = m_numEntries;
    int hits = m_hits;
    int coinNum = m_coinNum;
    if (numSpinning < 0) {
        for (int i = 0; i < 10; i++) {
            digits[i] = 11;
        }
    } else {
        digits[0] = (hits >= 100) ? (hits / 100) % 10 : 10;
        digits[1] = (hits >= 10) ? (hits / 10) % 10 : 10;
        digits[2] = (hits >= 0) ? hits % 10 : 10;
        digits[3] = (numEntries >= 100) ? (numEntries / 100) % 10 : 10;
        digits[4] = (numEntries >= 10) ? (numEntries / 10) % 10 : 10;
        digits[5] = (numEntries >= 0) ? numEntries % 10 : 10;
        digits[6] = (coinNum >= 1000) ? (coinNum / 1000) % 10 : 10;
        digits[7] = (coinNum >= 100) ? (coinNum / 100) % 10 : 10;
        digits[8] = (coinNum >= 10) ? (coinNum / 10) % 10 : 10;
        digits[9] = (coinNum >= 0) ? coinNum % 10 : 10;
        if (numSpinning > 10) {
            numSpinning = 10;
        }
        for (int i = 10 - numSpinning; i < 10; i++) {
            digits[i] = rand() % 10;
        }
    }
    for (int i = 0; i < 10; i++) {
        nw4r::g3d::ResTexObjData* tex = m_matTex[i].ptr();
        nw4r::g3d::ResTlutObjData* clr = m_matClr[i].ptr();
        if (tex != NULL && clr != NULL) {
            tex->m_texObjs[0] = m_digitTex[digits[i]];
            clr->m_tlutObjs[0] = m_digitTlut[digits[i]];
        }
    }
}

// Requests the fade to black of the result screen, once.
inline void SoraCharacterRoll::ResultInfo::fadeOut(float frames) {
    if ((m_flags & 2) == 0) {
        m_flags |= 2;
        GXColor color;
        color.r = color.g = color.b = 0;
        color.a = 0xFF;
        GXColor black = color;
        m_fillId = (u32)g_efScreen->requestFill(frames, 8, 0xF0, &black) >> 24;
    }
}

stCharacterRoll::~stCharacterRoll() {
    if (m_panels != NULL) {
        delete[] m_panels;
        m_panels = NULL;
    }
    if (m_pictures != NULL) {
        delete[] m_pictures;
        m_pictures = NULL;
    }
    if (m_texts != NULL) {
        delete[] m_texts;
        m_texts = NULL;
    }
    if (m_cursor != NULL) {
        delete m_cursor;
        m_cursor = NULL;
    }
    if (m_result != NULL) {
        delete m_result;
        m_result = NULL;
    }
    if (m_scnProc != NULL) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(m_scnProc)->Destroy();
        m_scnProc = NULL;
    }
    if (m_scnGroup != NULL) {
        m_scnGroup->Destroy();
        m_scnGroup = NULL;
    }
    releaseArchive();
    setSkipMode(false);
}

SoraCharacterRoll::CharacterPanel::~CharacterPanel() {
}

bool stCharacterRoll::loading() {
    return true;
}

static inline float crollScreenH(u8* cam) {
    return *reinterpret_cast<float*>(cam + 0x120);
}

// The size of the screen in the units of the cursor.
static inline float crollScreenW(u8* cam) {
    return *reinterpret_cast<float*>(cam + 0x11C);
}

// ----- small helpers -----

// The bytes of the camera / the menu record / the result data that the stage reads (the headers describe none of them).
static inline u8* crollCamera() {
    return reinterpret_cast<u8*>(gfCameraManager::getManager());
}

static inline Vec3f* crollCamPos(u8* cam) {
    return reinterpret_cast<Vec3f*>(cam + 0x6C);
}

static inline Vec3f* crollCamDir(u8* cam) {
    return reinterpret_cast<Vec3f*>(cam + 0x78);
}

static inline float crollCamDepth(u8* cam) {
    return *reinterpret_cast<float*>(cam + 0xCC);
}

static inline u8* crollMenuBytes() {
    return reinterpret_cast<u8*>(g_GameGlobal->getGlobalRecordMenuDatap());
}

static inline u8* crollResultBytes() {
    return reinterpret_cast<u8*>(g_GameGlobal->m_resultInfo);
}

// MATCH-ONLY: createObj reads its tables and names through one pooled .data base but every number through its own symbol.
extern const float lbl_90_rodata_0;  // 0.0f

extern const float lbl_90_rodata_8;  // 16.0f

extern const float lbl_90_rodata_C;  // 0.5f

extern const float lbl_90_rodata_10; // 1.0f

extern const float lbl_90_rodata_14; // 0.75f

extern const float lbl_90_rodata_18; // 0.00018248174f

extern const float lbl_90_rodata_1C; // 0.00390625f
// MATCH-ONLY: these names stand behind the vtables in the original and are not read through the pooled base.
extern const char lbl_90_data_2E40[]; // "coin40_120"
extern const char lbl_90_data_2E4C[]; // "coin40_120"
extern const char lbl_90_data_2E58[]; // "ResultNumD"
extern const char lbl_90_data_2E64[]; // "ResultNumN"
extern const char lbl_90_data_2E70[]; // "ResultNum%d"

// The matrix of a model that hangs in front of the camera: it looks the way the camera looks, is 1/256 as big and sits
// where the camera looks at, at a distance of the depth of the camera.
static inline void crollPlaceInFrontOfCamera(grMadein* const& model) {
    const gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    nw4r::math::VEC3 pos;
    pos.x = camera->m_centerPos.m_x;
    pos.y = camera->m_centerPos.m_y;
    pos.z = camera->m_centerPos.m_z;
    nw4r::math::VEC3 dir;
    dir.x = camera->m_direction.m_x;
    dir.y = camera->m_direction.m_y;
    dir.z = camera->m_direction.m_z;
    float depth = camera->unkCC;
    nw4r::math::VEC3 trans;
    trans = pos + dir * (lbl_90_rodata_1C * depth);
    nw4r::math::_MTX34 inverseView = camera->m_inverseViewMatrix;
    nw4r::math::VEC3 scale(lbl_90_rodata_1C, lbl_90_rodata_1C, lbl_90_rodata_1C);
    nw4r::math::MTX34 mtx;
    PSMTXScaleApply(inverseView.m, mtx, scale.x, scale.y, scale.z);
    mtx._03 = trans.x;
    mtx._13 = trans.y;
    mtx._23 = trans.z;
    model->setMatrix(reinterpret_cast<Matrix*>(&mtx), true);
}

// Plays a motion of the cursor model once (loop == false) or for ever (loop == true), unless it plays already.
inline void SoraCharacterRoll::TargetCursor::playMotion(int index, bool loop) {
    grMadein* cursor = m_cursor;
    if (cursor != NULL && (m_motion != index || (m_flags & Flag_Motion) == 0)) {
        m_motion = index;
        m_flags |= Flag_Motion;
        cursor->setMotion(index);
        if (loop) {
            cursor->startEntityAutoLoop();
        } else {
            cursor->startEntity();
        }
    }
}

// The cursor stays inside the screen with a margin of 16 and starts in the middle of it.
inline SoraCharacterRoll::TargetCursor::TargetCursor(grMadein* cursor, grMadein* beamL, grMadein* beamR)
    : m_cursor(cursor), m_charge(lbl_90_rodata_0), m_beamCount(0), m_motion(-1), m_flags(0) {
    m_beamL = beamL;
    m_beamR = beamR;
    const gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    float viewport[6] = { camera->m_viewportX, camera->m_viewportY, camera->m_viewportWidth, camera->m_viewportHeight,
                          camera->m_viewportNear, camera->m_viewportFar };
    nw4r::math::VEC2 screenMin(lbl_90_rodata_8, lbl_90_rodata_8);
    nw4r::math::VEC2 screenMax(viewport[2] - lbl_90_rodata_8, viewport[3] - lbl_90_rodata_8);
    nw4r::math::VEC2 half(lbl_90_rodata_C * screenMax.x, lbl_90_rodata_C * screenMax.y);
    nw4r::math::VEC2 center = half;
    m_screenMin = screenMin;
    m_screenMax = screenMax;
    m_screenPos = center;
    if (!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_speed = lbl_90_rodata_10;
    } else {
        m_speed = lbl_90_rodata_14;
    }
}

// ----- textures of the stage file -----

// Whether the texture uses a palette (color indexed format).
static inline bool crollIsCIFmt(const nw4r::g3d::ResTex& tex) {
    return (*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(tex.ptr()) + 0x18) & 1) != 0;
}

// Fills a texture object from a texture of the stage file.
static void crollInitTexObj(GXTexObj* obj, const nw4r::g3d::ResTex& tex) {
    GXBool mipmap;
    u16 width;
    u16 height;
    void* data;
    GXCITexFmt ciFormat;
    GXTexFmt format;
    float minLod;
    float maxLod;
    if (crollIsCIFmt(tex)) {
        tex.GetTexObjCIParam(&data, &width, &height, &ciFormat, &minLod, &maxLod, &mipmap);
        GXInitTexObjCI(obj, data, width, height, static_cast<GXTexFmt>(ciFormat), GX_CLAMP, GX_CLAMP, mipmap, 0);
    } else {
        tex.GetTexObjParam(&data, &width, &height, &format, &minLod, &maxLod, &mipmap);
        GXInitTexObj(obj, data, width, height, format, GX_CLAMP, GX_CLAMP, mipmap);
    }
    if (mipmap != 0) {
        GXInitTexObjLOD(obj, GX_LIN_MIP_NEAR, GX_LINEAR, minLod, maxLod, 0.0f, 0, 0, GX_ANISO_1);
    } else {
        GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, minLod, maxLod, 0.0f, 0, 0, GX_ANISO_1);
    }
}

// Fills a palette object from the palette of a texture.
static void crollInitTlutObj(GXTlutObj* obj, const nw4r::g3d::ResPltt& pltt) {
    const nw4r::g3d::ResPlttData& data = pltt.ref();
    u16 num = data.m_numEntries;
    GXTlutFmt format = static_cast<GXTlutFmt>(data.m_format);
    void* colors;
    if (data.m_dataOffset != 0) {
        colors = reinterpret_cast<u8*>(pltt.ptr()) + data.m_dataOffset;
    } else {
        colors = NULL;
    }
    GXInitTlutObj(obj, colors, format, num);
}

inline SoraCharacterRoll::ResultInfo::ResultInfo(grMadein* model, int numEntries)
    : m_model(model), m_flags(0), m_numEntries(numEntries), m_hits(0), m_score(0), m_coinNum(0), m_state(0), m_timer(lbl_90_rodata_0) {
    for (int i = 0; i < 16; i++) {
        m_coinPool.m_used[i] = 0;
    }
    m_coinPool.m_count = 0;
    m_fillId = -1;
    crollPlaceInFrontOfCamera(m_model);
    fadeOut(lbl_90_rodata_0);
}

#pragma pool_data on
// Builds the stage: the models (background, cursor, beams, result screen), the camera, the cursor, the panels and the draw
// object that draws the roll.
// MATCH-ONLY: the pool_data pragma around this function; its tables are read through one pooled base in the original.
void stCharacterRoll::createObj() {
    memset(&m_numTotal, 0, 0xFC);
    gmResultInfo* resultInfo = g_GameGlobal->m_resultInfo;
    int numPlayers = 0;
    for (int i = 0; i < 2; i++) {
        const gmPlayerResultInfo& player = resultInfo->m_playersResultInfo[i];
        if (numPlayers > 0 && player.m_state != 0) {
            continue;
        }
        int kind = player.m_characterKind;
        if ((kind < 0 || kind > 0x2D) && numPlayers > 0) {
            continue;
        }
        m_players[numPlayers] = kind;
        int controllerNo = player.m_controllerNo;
        m_fighterNo[numPlayers] = (controllerNo == 0) ? 0 : controllerNo - 1;
        numPlayers++;
    }
    m_numPlayers = numPlayers;
    testStageParamInit(m_fileData, 10);

    m_grWorld = grMadein::create(0, "", "grCharaRollWorldModel", Heaps::StageInstance);
    if (m_grWorld != NULL) {
        addGround(m_grWorld);
        m_grWorld->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        m_grWorld->initializeEntity();
        m_grWorld->startEntityAutoLoop();
    }
    m_grTarget = grMadein::create(1, "", "grCharaRollTargetModel", Heaps::StageInstance);
    if (m_grTarget != NULL) {
        addGround(m_grTarget);
        m_grTarget->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        m_grTarget->initializeEntity();
        m_grTarget->switchToMatrix();
    }
    m_grBeamL = grMadein::create(2, "", "grCharaRollBeamLModel", Heaps::StageInstance);
    if (m_grBeamL != NULL) {
        addGround(m_grBeamL);
        m_grBeamL->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        m_grBeamL->initializeEntity();
        m_grBeamL->switchToMatrix();
    }
    m_grBeamR = grMadein::create(3, "", "grCharaRollBeamRModel", Heaps::StageInstance);
    if (m_grBeamR != NULL) {
        addGround(m_grBeamR);
        m_grBeamR->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        m_grBeamR->initializeEntity();
        m_grBeamR->switchToMatrix();
    }
    m_grResult = grMadein::create(4, "", "grResultModel", Heaps::StageInstance);
    if (m_grResult != NULL) {
        addGround(m_grResult);
        m_grResult->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        m_grResult->initializeEntity();
        m_grResult->switchToMatrix();
    }

    m_resFile = nw4r::g3d::ResFile(m_fileData->getData(Data_Type_Tex, 0, 0xFFFE));
    initCameraParam();
    // the camera animation of the stage file (there is one for each of the two screen shapes)
    nw4r::g3d::ResFileData* sceneData =
        static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, static_cast<u16>(!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen), 0xFFFE));
    registScnAnim(sceneData, 0);
    g_cmAIController->unk94_10 = false;
    nw4r::g3d::ResFile sceneFile(sceneData);
    nw4r::g3d::ResAnmScn anmScn = sceneFile.GetResAnmScn(0);
    if (HasResAnmCamera__Q34nw4r3g3d9ResAnmScnCFv(&anmScn)) {
        m_anmCamera = GetResAnmCamera__Q34nw4r3g3d9ResAnmScnCFi(&anmScn, 0);
        setSceneCamera();
    }
    m_cameraInput = -1;

    m_cursor = new (Heaps::StageInstance) SoraCharacterRoll::TargetCursor(m_grTarget, m_grBeamL, m_grBeamR);

    // The panels: a picture and a name for every entry that is shown, and the five titles.
    int numShown = initResTexFlags();
    m_numShown = numShown;
    if (numShown > 0) {
        m_numPanels = numShown + 5;
        m_pictures = new (Heaps::StageInstance) SoraCharacterRoll::CharacterPanel[numShown];
        m_texts = new (Heaps::StageInstance) SoraCharacterRoll::NamePanel[m_numPanels];
        m_panels = new (Heaps::StageInstance) SoraCharacterRoll::MovePanel[m_numPanels];
        m_panelState = 1;
    }
    float scale = (m_scrollStart - m_scrollEnd) * lbl_90_rodata_18;
    scale = nw4r::math::FSelect(scale - lbl_90_rodata_C, scale, lbl_90_rodata_C);
    m_scrollScale = nw4r::math::FSelect(scale - lbl_90_rodata_10, lbl_90_rodata_10, scale);

    // The result screen: the digits are textures that are put into the materials of the model.
    SoraCharacterRoll::ResultInfo* info = new (Heaps::StageInstance) SoraCharacterRoll::ResultInfo(m_grResult, m_numShown);
    m_result = info;
    for (int i = 0; i < 12; i++) {
        char name[0x20];
        if (i < 10) {
            sprintf(name, lbl_90_data_2E70, i);
        } else if (i == 10) {
            sprintf(name, lbl_90_data_2E64);
        } else {
            sprintf(name, lbl_90_data_2E58);
        }
        nw4r::g3d::ResTex tex = m_resFile.GetResTex(name);
        nw4r::g3d::ResPltt pltt = m_resFile.GetResPltt(name);
        crollInitTexObj(&info->m_digitTex[i], tex);
        crollInitTlutObj(&info->m_digitTlut[i], pltt);
    }
    u8* modelObject = **reinterpret_cast<u8***>(reinterpret_cast<u8*>(info->m_model) + 0x44);
    nw4r::g3d::ResMdl resMdl(*reinterpret_cast<void**>(modelObject + 0xE8));
    for (int i = 0; i < 10; i++) {
        nw4r::g3d::ResMat mat = resMdl.GetResMat(sDigitMaterials[i]);
        info->m_matTex[i] = nw4r::g3d::ResCommon<nw4r::g3d::ResTexObjData>(reinterpret_cast<u8*>(mat.ptr()) + 0x3C);
        info->m_matClr[i] = nw4r::g3d::ResCommon<nw4r::g3d::ResTlutObjData>(reinterpret_cast<u8*>(mat.ptr()) + 0x140);
    }
    nw4r::g3d::ResTex coinTex = m_resFile.GetResTex(lbl_90_data_2E4C);
    nw4r::g3d::ResPltt coinPltt = m_resFile.GetResPltt(lbl_90_data_2E40);
    crollInitTexObj(&info->m_coinTex, coinTex);
    crollInitTlutObj(&info->m_coinTlut, coinPltt);

    // The draw object that draws the roll.
    m_scnGroup = static_cast<nw4r::g3d::G3dObj*>(fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::StageInstance), NULL, 1));
    g_gfSceneRoot->add(static_cast<gfSceneRoot::LayerType>(2), reinterpret_cast<nw4r::g3d::ScnMdl*>(m_scnGroup));
    m_scnProc = nw4r::g3d::ScnProc::Construct(gfHeapManager::getMEMAllocator(Heaps::StageInstance), NULL, scnProcCallback, false, true);
    m_scnProc->SetUserData(this);
    nw4r::g3d::ScnGroup* group = reinterpret_cast<nw4r::g3d::ScnGroup*>(m_scnGroup);
    group->Insert(group->Size(), m_scnProc);
}

#pragma pool_data off
SoraCharacterRoll::NamePanel::NamePanel() : m_name(NULL) {
}

// ----- the panels that move along with the roll -----

SoraCharacterRoll::MovePanel::MovePanel() {
    m_picture = NULL;
    m_text = NULL;
    m_flagsStart = 0;
    m_flags = 0;
    m_hitDistance = 3.4028235e+38f;
    m_isHit = false;
    m_flashTimer = 0.0f;
}

SoraCharacterRoll::NamePanel::~NamePanel() {
    if (m_tex.m_buffer != NULL) {
        m_tex.freeTexObj();
    }
}

void SoraCharacterRoll::TargetCursor::on() {
    if ((m_flags & Flag_On) == 0) {
        grMadein* cursor = m_cursor;
        if (cursor != NULL) {
            if (m_motion != 0 || (m_flags & Flag_Motion) == 0) {
                m_motion = 0;
                m_flags |= Flag_Motion;
                cursor->setMotion(0);
                cursor->startEntityAutoLoop();
            }
        }
        if (m_beamL != NULL && (m_flags & Flag_BeamL) != 0) {
            m_flags &= ~Flag_BeamL;
            m_beamL->endEntity();
        }
        if (m_beamR != NULL && (m_flags & Flag_BeamR) != 0) {
            m_flags &= ~Flag_BeamR;
            m_beamR->endEntity();
        }
        m_flags |= Flag_On;
    }
    m_charge = 100.0f;
}

void SoraCharacterRoll::ResultInfo::reset() {
    m_hits = 0;
    m_score = 0;
    m_coinNum = 0;
    m_timer = 0.0f;
    m_state = 0;
    setDigits(-1);
    for (int i = 0; i < 16; i++) {
        m_coinPool.m_used[i] = 0;
    }
    m_coinPool.m_count = 0;
    if ((m_flags & 1) != 0) {
        m_flags &= ~1;
        if (m_model != NULL) {
            m_model->endEntity();
        }
    }
    fadeOut(0.0f);
}

void SoraCharacterRoll::ResultInfo::start() {
    if ((m_flags & 2) != 0) {
        u8 id = m_fillId;
        g_efScreen->cancelFill(reinterpret_cast<efScreenHandle*>(&id), 30.0f);
        m_flags &= ~2;
    }
}

// Fast forward on / off: the roll scrolls four times as fast and the screen is darkened.
inline void stCharacterRoll::setSkipMode(bool isSkip) {
    // HYPOTHESIS: the flag is normalized to 1 before it is compared
    if (isSkip) {
        isSkip = true;
    }
    int skip = isSkip;
    if (m_isSkip != skip) {
        m_isSkip = skip;
        if (skip == 0) {
            u8 id = m_fillId;
            g_efScreen->cancelFill(reinterpret_cast<efScreenHandle*>(&id), 10.0f);
        } else {
            GXColor tmp;
            tmp.b = 0;
            tmp.g = 0;
            tmp.r = 0;

            tmp.a = 0x80;
            GXColor dark = tmp;

            m_fillId = (u32)g_efScreen->requestFill(10.0f, 4, 0x80, &dark) >> 24;
        }
    }
}

// Puts the camera of the stage where the camera animation of the stage file has it.
// MATCH-ONLY: the unit's literal pool is not reproduced in the source yet; these constants are read from the original's
// data labels.
extern const float lbl_90_rodata_28; // -1.3f

extern const float lbl_90_rodata_34; // 0.017453292f

void stCharacterRoll::setSceneCamera() {
    gfCameraManager* manager = gfCameraManager::getManager();
    u8* cam = reinterpret_cast<u8*>(manager);
    g_cmAIController->unk94_10 = false;
    if (manager != NULL) {
        if (m_anmCamera.IsValid()) {
            nw4r::g3d::CameraAnmResult result;
            m_anmCamera.GetAnmResult(&result, 0.0f);
            u16* flags = reinterpret_cast<u16*>(cam + 0xFA);
            if ((m_anmCamera.ref().m_flags & 1) == 0) {
                *reinterpret_cast<u16*>(cam + 0xF8) = 0x22;
                nw4r::math::VEC2 target;
                target.x = result.m_targetX;
                target.y = result.m_targetY;
                *(float*)(cam + 0xC0) = target.x;
                *(float*)(cam + 0xC4) = target.y;
            } else {
                *reinterpret_cast<u16*>(cam + 0xF8) = 0x43;
                *reinterpret_cast<float*>(cam + 0x60) = result.m_targetX;
                *reinterpret_cast<float*>(cam + 0x64) = result.m_targetY;
                *reinterpret_cast<float*>(cam + 0x68) = result.m_targetZ;
                u16 old = *flags;
                *flags = old | 2;
                *reinterpret_cast<float*>(cam + 0xC8) = -result.m_twist;
                *flags = old | 0x42;
            }
            *reinterpret_cast<float*>(cam + 0x6C) = result.m_posX;
            *reinterpret_cast<float*>(cam + 0x70) = result.m_posY;
            *reinterpret_cast<float*>(cam + 0x74) = result.m_posZ;
            *reinterpret_cast<float*>(cam + 0xDC) = result.m_near;
            *reinterpret_cast<float*>(cam + 0xE0) = result.m_far;
            *(float*)(cam + 0xD0) = lbl_90_rodata_34 * result.m_fovy;
            *reinterpret_cast<float*>(cam + 0xD4) = 1.0f;
            reinterpret_cast<gfCamera*>(cam)->calc();
        }
    }
}

// The speed of the roll at the start of each list (the roll gets faster as it goes).
static float sScrollSpeed[7] = {-1.3f, -1.3f, -1.4f, -1.5f, -1.6f, -1.7f, -3.0f};

#pragma dont_inline on
// The speed of the roll depends on where it is: it is faster in the later lists (the speed between two lists is blended).
void stCharacterRoll::ctrlScroll(float deltaFrame) {
    float pos = m_scroll.y;
    int list;
    for (list = 5; list > 1; list--) {
        if (pos <= m_scrollKey[list]) {
            break;
        }
    }

    float rate = (m_scroll.y - m_scrollKey[list]) / (m_scrollKey[list + 1] - m_scrollKey[list]);
    float speed = sScrollSpeed[list] + rate * (sScrollSpeed[list + 1] - sScrollSpeed[list]);

    m_scrollSpeed = speed;
    float step = deltaFrame * (speed * m_scrollScale);
    if (m_isSkip != 0) {
        step *= 4.0f;

    }
    m_scroll.y = m_scroll.y + step;
}

#pragma dont_inline reset
static int crollCameraInput(CameraController* controller);

#pragma dont_inline on
// The state machine of the roll: 0 = set up, 1 = start, 2 = the roll plays, 3 = the result, 4 = over.
void stCharacterRoll::update(float deltaFrame) {
    gfPadStatus pad;
    gfPadStatus::gfPadGetSysStatus(0xF0, &pad);
    int previous = m_cameraInput;
    int input = crollCameraInput(CameraController::getInstance());
    if (previous != input) {
        m_cameraInput = input;
        if (input == 2) {
            setSceneCamera();
        }
    }
    nw4r::math::QUAT quat;
    SoraCharacterRoll::TargetCursor::getScreenQuat(quat);
    nw4r::math::QUATToMTX34(&m_mtxCursor, &quat);

    switch (m_state) {
    case 0:
        m_scroll = nw4r::math::VEC3(0.0f, m_scrollStart + 60.0f, 0.0f);
        m_unk308 = 0;
        m_scrollSpeed = lbl_90_rodata_28;
        m_result->reset();
        if (m_panelState == 2) {
            m_state = 1;
        }
        break;
    case 1: {
        m_cursor->on();
        m_result->start();
        m_state = 2;
        nw4r::math::VEC3 scroll(m_scroll);
        ctrlScroll(0.0f);
        for (int i = 0; i < m_numPanels; i++) {
            m_panels[i].update(0.0f, scroll, m_mtxCursor, m_result);
        }
        break;
    }
    case 2:
        if (m_panelState == 2) {
            m_panelState = 3;
        }
        if (pad.bitcheckEdgeOn(0x181000)) {
            setSkipMode((m_isSkip + 1U) & 1);
        }
        ctrlScroll(deltaFrame);
        if (m_panelState == 3) {
            nw4r::math::VEC3 scroll(m_scroll);
            // the panel that the ray hits first is the target
            float nearest = 3.4028235e+38f;
            u32 target = 0xFFFFFFFF;
            for (int i = 0; i < m_numPanels; i++) {
                if (m_panels[i].m_isHit) {
                    float distance = m_panels[i].m_hitDistance;
                    if (distance < nearest) {
                        nearest = distance;
                        target = i;
                    }
                }
            }
            if (static_cast<int>(target) >= 0 && m_cursor->isShoot()) {
                m_panels[target].m_flags |= SoraCharacterRoll::MovePanel::Flag_Shot;
            }
            for (int i = 0; i < m_numPanels; i++) {
                m_panels[i].update(deltaFrame, scroll, m_mtxCursor, m_result);
            }
            m_cursor->onTarget(static_cast<int>(target) >= 0);
            m_cursor->update(deltaFrame, pad);
            m_result->updateCoin(deltaFrame);
        }
        if (m_scroll.y < m_scrollEnd - 240.0f) {
            setSkipMode(false);
            m_state = 3;
            m_result->on();
        }
        break;
    case 3:
        m_cursor->update(deltaFrame, pad);
        m_result->updateCoin(deltaFrame);
        if (m_result->update(deltaFrame, pad)) {
            fn_80051440(m_result->getGameCoinNum() * 10);
            m_state = 4;
        }
        break;
    case 4:
        break;
    }
}

// ----- small functions of the classes that the original calls instead of inlining -----

// MATCH-ONLY: the pragma keeps the compiler from inlining them.

// The pad of the system (a copy of what the pad system has read).
int gfPadStatus::gfPadGetSysStatus(int index, gfPadStatus* dest) {
    return g_gfPadSystem->getSysPadStatus(index, dest);
}

// The input of the camera controller (the kind of the camera that is on).
static int crollCameraInput(CameraController* controller) {
    return *reinterpret_cast<int*>(reinterpret_cast<u8*>(controller) + 0x40);
}

#pragma dont_inline reset
// The rotation that turns the vector `from` to the vector `to` (both are normalized here). HYPOTHESIS: this is
// nw4r::math::QUATMakeVectorRotation, which main.dol does not export under that name.
static inline void crollMakeVectorRotation(nw4r::math::QUAT* quat, const nw4r::math::VEC3& from, const nw4r::math::VEC3& to) {
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;
    nw4r::math::VEC3Normalize(&a, &from);
    nw4r::math::VEC3Normalize(&b, &to);
    float s = nw4r::math::VEC3Dot(&a, &b);
    s = 2.0f + 2.0f * s;
    if (s <= 0.0f) {
        // the vectors point in opposite directions: turn around any axis that is normal to them
        nw4r::math::VEC3 axis(1.0f, 0.0f, 0.0f);
        nw4r::math::VEC3Cross(&axis, &a, &axis);
        if (nw4r::math::VEC3LenSq(&axis) <= 0.0001f) {
            axis = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
            nw4r::math::VEC3Cross(&axis, &a, &axis);
        }
        quat->x = axis.x;
        quat->y = axis.y;
        quat->z = axis.z;
        quat->w = 0.0f;
    }
    float r = rsqrtf(s);
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3Cross(&cross, &a, &b);
    cross = cross * r;
    quat->x = cross.x;
    quat->y = cross.y;
    quat->z = cross.z;
    quat->w = 0.5f * (r * s);
}

// ----- the beam and the aim of the cursor -----

// The quaternion that turns the view of the camera (the camera looks down -z) to the direction it looks to.
void SoraCharacterRoll::TargetCursor::getScreenQuat(nw4r::math::QUAT& quat) {
    u8* cam = crollCamera();
    Vec3f* dir = crollCamDir(cam);
    nw4r::math::VEC3 to;
    to.x = dir->m_x;
    to.y = dir->m_y;
    to.z = dir->m_z;
    crollMakeVectorRotation(&quat, nw4r::math::VEC3(0.0f, 0.0f, -1.0f), to);
}

// Moves a panel along with the roll, places its picture and its name, and reacts to a shot.
void SoraCharacterRoll::MovePanel::update(float deltaFrame, const nw4r::math::VEC3& scroll, const nw4r::math::MTX34& cameraRot,
                                          ResultInfo* result) {
    if ((m_flags & (Flag_FlashPicture | Flag_FlashText)) != 0) {
        m_flashTimer += deltaFrame;
        if (m_flashTimer >= 15.0f) {
            m_flags &= ~(Flag_FlashPicture | Flag_FlashText);
        }
    }
    m_pos.x = m_x;
    m_pos.y = m_y;
    m_pos.z = 0.0f;
    m_pos -= scroll;

    // The trophies float down the roll in a wobble.
    if ((m_flags & Flag_FallStep) != 0) {
        m_floatPhase += m_floatSpeed * deltaFrame;
    }
    if ((m_flags & Flag_Fall) != 0) {
        float phaseX = m_floatPhase;
        float phaseZ = 0.7f * phaseX;
        phaseX -= floorf(phaseX);
        phaseZ -= floorf(phaseZ);
        m_pos.x += m_floatAmplitudeX * static_cast<float>(sin(6.2831855f * phaseX));
        m_pos.z += m_floatAmplitudeZ * static_cast<float>(cos(6.2831855f * phaseZ));
        if (m_pos.y >= -200.0f) {
            m_flags |= Flag_FallStep;
        }
    }

    // The matrices of the picture and the name: the rotation of the camera (so that they face it), the scale and the place.
    nw4r::math::VEC3 placePicture = m_pos + m_offsetPicture;
    nw4r::math::VEC3 placeText = m_pos + m_offsetText;
    nw4r::math::VEC3 scalePicture(m_scalePicture, m_scalePicture, m_scalePicture);
    PSMTXScaleApply(cameraRot, m_mtxPicture, scalePicture.x, scalePicture.y, scalePicture.z);
    PSMTXTransApply(m_mtxPicture, m_mtxPicture, placePicture.x, placePicture.y, placePicture.z);
    nw4r::math::VEC3 scaleText(m_scaleText * m_scaleTextWidth, m_scaleText, m_scaleText);
    PSMTXScaleApply(cameraRot, m_mtxText, scaleText.x, scaleText.y, scaleText.z);
    PSMTXTransApply(m_mtxText, m_mtxText, placeText.x, placeText.y, placeText.z);

    // The panel was shot.
    if ((m_flags & Flag_Shot) != 0) {
        Vec3f rot(0.3926991f * (randf() - 0.5f), 0.3926991f * (randf() - 0.5f), 0.0f);
        Vec3f effectScale;
        HitPlace hitPos = m_hitPos;
        Vec3f scaleHit;
        Vec3f scaleHitName;
        switch (m_flags & (Flag_Hit | Flag_HitName)) {
        case Flag_Hit: {
            // the picture was hit: it shakes and flashes, and the name dims
            m_flags &= ~(Flag_HitPicture | Flag_HitText);
            nw4r::math::VEC3 axis;
            nw4r::math::VEC3 forward;
            nw4r::math::VEC3 local;
            float speed = 0.2f;
            float hitY = m_hitLocal.y;
            float hitX = 1.2f * m_hitLocal.x;
            local.x = hitX;
            local.y = hitY;
            local.z = 0.0f;
            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = -1.0f;
            if (nw4r::math::VEC3LenSq(&local) < 0.000001f) {
                local.x = 1.0f;
            }
            PSVECCrossProduct(local, forward, axis);
            PSVECNormalize(axis, axis);
            m_shakeAxis = axis;
            m_shakeAngle = m_shakeAnglePrev = 0.0f;
            m_shakeSpeed = speed;
            m_flags |= Flag_Shake;
            m_text->m_color = 0x404040FF;
            m_flags |= Flag_FlashPicture;
            float scale = 1.2f * m_scaleText;
            scaleHit.m_x = scale;
            scaleHit.m_y = scale;
            scaleHit.m_z = scale;
            effectScale = scaleHit;
            ecMgr* manager = g_ecMgr;
            EfID effect = static_cast<EfID>(0x1330002);
            if (m_kind <= 1) {
                effect = static_cast<EfID>(0x1330001);
            }
            manager->setEffect(effect, &hitPos.m_vec, &rot, &effectScale);
            g_sndSystem->playSE(static_cast<SndID>(0x1F02), -1, 0, 0, -1);
            g_sndSystem->playSE(static_cast<SndID>(0x1FC5), -1, 0, 0, -1);
            result->m_hits += 1;
            result->m_score += 2;
            float coinScale = 1.2f * m_scaleText;
            int i = 0;
            ResultInfo::CoinPool* pool = &result->m_coinPool;
            // MATCH-ONLY: the spawn code is written out here and below; the original most likely has one inline for both.
            for (; i < 2; i++) {
                ResultInfo::Coin* coin = pool->allocCoin();
                if (coin == NULL) {
                    break;
                }
                coin->m_age = 0.0f;
                coin->m_life = 60.0f + 120.0f * randf();
                coin->m_pos = hitPos.m_pos + nw4r::math::VEC3(4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f));
                coin->m_angle = 3.1415927f * randf();
                coin->m_frame = randf();
                coin->m_vel.x = 6.4f * (randf() - 0.5f);
                coin->m_vel.y = 6.4f * (0.2f + randf());
                coin->m_vel.z = 6.4f * (randf() - 0.5f);
                coin->m_spin = 0.2f * (randf() - 0.5f);
                coin->m_frameSpeed = 0.033333335f + 0.13333334f * randf();
                coin->m_scale = coinScale;
            }
            break;
        }
        case Flag_HitName: {
            // the name was hit: it turns red and the picture dims
            m_flags &= ~(Flag_HitPicture | Flag_HitText);
            m_picture->m_color = 0x404040FF;
            m_text->m_color = 0xFF8080FF;
            float scale = m_scaleText;
            m_flags |= Flag_FlashText;
            scaleHitName.m_x = scale;
            scaleHitName.m_y = scale;
            scaleHitName.m_z = scale;
            effectScale = scaleHitName;
            ecMgr* manager = g_ecMgr;
            EfID effect = static_cast<EfID>(0x1330004);
            if (m_kind <= 1) {
                effect = static_cast<EfID>(0x1330003);
            }
            manager->setEffect(effect, &hitPos.m_vec, &rot, &effectScale);
            g_sndSystem->playSE(static_cast<SndID>(0x1F02), -1, 0, 0, -1);
            g_sndSystem->playSE(static_cast<SndID>(0x1FC5), -1, 0, 0, -1);
            result->m_hits += 1;
            result->m_score += 1;
            float coinScale = m_scaleText;
            int i = 0;
            ResultInfo::CoinPool* pool = &result->m_coinPool;
            // MATCH-ONLY: a loop that runs once (the count of the shared spawn code is 1 here)
            for (; i < 1; i++) {
                ResultInfo::Coin* coin = pool->allocCoin();
                if (coin == NULL) {
                    break;
                }
                coin->m_age = 0.0f;
                coin->m_life = 60.0f + 120.0f * randf();
                coin->m_pos = hitPos.m_pos + nw4r::math::VEC3(4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f));
                coin->m_angle = 3.1415927f * randf();
                coin->m_frame = randf();
                coin->m_vel.x = 6.4f * (randf() - 0.5f);
                coin->m_vel.y = 6.4f * (0.2f + randf());
                coin->m_vel.z = 6.4f * (randf() - 0.5f);
                coin->m_spin = 0.2f * (randf() - 0.5f);
                coin->m_frameSpeed = 0.033333335f + 0.13333334f * randf();
                coin->m_scale = coinScale;
            }
            break;
        }
        }
        m_flags &= ~Flag_Shot;
    }

    // The shake after a hit: the picture turns back and forth around the axis, slower and slower.
    if ((m_flags & Flag_Shake) != 0) {
        m_shakeAnglePrev = m_shakeAngle;
        m_shakeAngle += m_shakeSpeed * deltaFrame;
        if (m_shakeAngle >= 1.0f) {
            float whole = floor(m_shakeAngle);
            m_shakeAngle -= whole;
            m_shakeAnglePrev -= whole;
        }
        m_shakeSpeed -= 0.02f * m_shakeSpeed * deltaFrame;
        if (m_shakeSpeed < 0.01f) {
            m_shakeSpeed = 0.01f;
        }
        if (m_shakeSpeed <= 0.02f && m_shakeAngle >= 0.98f) {
            m_flags &= ~Flag_Shake;
        }
    }
}

void SoraCharacterRoll::TargetCursor::onTarget(bool isOnTarget) {
    if (isOnTarget) {
        m_flags |= Flag_OnTarget;
    } else {
        m_flags &= ~Flag_OnTarget;
    }
}

// The buttons that shoot: A, B, X, Y, Z, L, R of the pad (and the matching buttons of the other controllers).
#define CROLL_SHOOT_MASK 0x670F70

// Plays a motion of the cursor model once (loop == false) or for ever (loop == true), unless it plays already.
void SoraCharacterRoll::TargetCursor::update(float deltaFrame, gfPadStatus& pad) {
    if ((m_flags & Flag_On) == 0) {
        return;
    }

    // The stick moves the cursor; the D-pad does the same at a fixed speed.
    nw4r::math::VEC2 stick;
    stick.x = pad.m_stickX;
    stick.y = -static_cast<float>(pad.m_stickY);
    for (;;) {
        float len = nw4r::math::VEC2Len(&stick);
        if (len <= 20.0f) {
            stick.x = 0.0f;
            stick.y = 0.0f;
            bool isPressed = false;
            if ((pad.m_buttonsCurrentFrame2.bits & 0x1) != 0) {
                stick.x = -90.0f;
                isPressed = true;
            }
            if ((pad.m_buttonsCurrentFrame2.bits & 0x2) != 0) {
                stick.x = 90.0f;
                isPressed = true;
            }
            if ((pad.m_buttonsCurrentFrame2.bits & 0x8) != 0) {
                stick.y = -90.0f;
                isPressed = true;
            }
            if ((pad.m_buttonsCurrentFrame2.bits & 0x4) != 0) {
                stick.y = 90.0f;
                isPressed = true;
            }
            if (isPressed) {
                continue;
            }
            break;
        }
        nw4r::math::VEC2Normalize(&stick, &stick);
        float tilt = nw4r::math::FSelect(len - 90.0f, 90.0f, len);
        float speed = 12.5f * ((tilt - 20.0f) / 70.0f);
        stick.x *= speed;
        stick.y *= speed;
        break;
    }
    stick.x = stick.x * m_speed;
    m_screenPos.x += stick.x;
    m_screenPos.y += stick.y;
    nw4r::math::VEC2Maximize(&m_screenPos, &m_screenPos, &m_screenMin);
    nw4r::math::VEC2Minimize(&m_screenPos, &m_screenPos, &m_screenMax);
    gfCameraManager::getManager()->getCamera(0)->getScreenPosition2WorldVector(&m_dir, m_screenPos.x, m_screenPos.y);

    // Shooting: a button that is pressed shoots when the cursor has rested for a moment; a button that is held down shoots
    // again after a while.
    m_flags &= ~(Flag_Shoot | Flag_Charge);
    float charge = m_charge + deltaFrame;
    m_charge = nw4r::math::FSelect(100.0f - charge, charge, 100.0f);
    if (m_charge >= 3.0f && (pad.m_buttonsPressedThisFrame.bits & CROLL_SHOOT_MASK) != 0) {
        m_flags |= Flag_Shoot;
        m_charge = 0.0f;
    } else if (m_charge >= 8.0f && (pad.m_buttonsCurrentFrame2.bits & CROLL_SHOOT_MASK) != 0) {
        m_flags |= Flag_Shoot;
        m_charge = 0.0f;
    }
    if ((pad.m_buttonsCurrentFrame2.bits & CROLL_SHOOT_MASK) != 0) {
        m_flags |= Flag_Charge;
    }

    // The motion of the cursor: 0 = idle, 1 / 2 = on a target (aim, then loop), 3 / 4 = a button is held (close, then loop).
    if ((m_flags & Flag_Charge) != 0) {
        if (m_motion < 3) {
            playMotion(3, false);
        } else if (m_motion == 3 && m_cursor != NULL && m_cursor->isEndEntity()) {
            playMotion(4, true);
        }
    } else if ((m_flags & Flag_OnTarget) != 0) {
        if (m_motion < 1 || m_motion > 2) {
            playMotion(1, false);
        } else if (m_motion == 1 && m_cursor != NULL && m_cursor->isEndEntity()) {
            playMotion(2, true);
        }
    } else {
        playMotion(0, true);
    }

    // The cursor model hangs 100 units in front of the camera, along the ray through the cursor.
    if ((m_flags & Flag_Motion) != 0) {
        gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
        nw4r::math::VEC3 pos(camera->m_centerPos.m_x, camera->m_centerPos.m_y, camera->m_centerPos.m_z);
        nw4r::math::VEC3 offset;
        offset = m_direction * 100.0f;
        nw4r::math::VEC3 target = pos + offset;
        nw4r::math::QUAT quat;
        getScreenQuat(quat);
        Mtx rotation;
        PSMTXQuat(rotation, reinterpret_cast<const Quaternion*>(&quat));
        Mtx scale;
        nw4r::math::VEC3 size(0.5f, 0.5f, 0.5f);
        PSMTXIdentity(scale);
        PSMTXScaleApply(scale, scale, size.x, size.y, size.z);
        PSMTXConcat(rotation, scale, rotation);
        PSMTXTransApply(rotation, rotation, target.x, target.y, target.z);
        m_cursor->setMatrix(reinterpret_cast<Matrix*>(rotation), true);
    }

    // The two beams shoot one after the other.
    if ((m_flags & Flag_Shoot) != 0) {
        m_beamCount++;
        g_sndSystem->playSE(static_cast<SndID>(0x1F01), -1, 0, 0, -1);
        if ((m_beamCount & 1) != 0) {
            if (m_beamL != NULL && (m_flags & Flag_BeamL) == 0) {
                m_flags |= Flag_BeamL;
                m_beamL->startEntity();
            }
            if (m_beamR != NULL && (m_flags & Flag_BeamR) != 0) {
                m_flags &= ~Flag_BeamR;
                m_beamR->endEntity();
            }
        } else {
            if (m_beamL != NULL && (m_flags & Flag_BeamL) != 0) {
                m_flags &= ~Flag_BeamL;
                m_beamL->endEntity();
            }
            if (m_beamR != NULL && (m_flags & Flag_BeamR) == 0) {
                m_flags |= Flag_BeamR;
                m_beamR->startEntity();
            }
        }
    } else {
        if (m_beamL != NULL && (m_flags & Flag_BeamL) != 0) {
            m_flags &= ~Flag_BeamL;
            m_beamL->endEntity();
        }
        if (m_beamR != NULL && (m_flags & Flag_BeamR) != 0) {
            m_flags &= ~Flag_BeamR;
            m_beamR->endEntity();
        }
    }

    // A beam goes from a corner at the bottom of the screen to the place the cursor aims at.
    if ((m_flags & (Flag_BeamL | Flag_BeamR)) != 0) {
        Mtx beamScale;
        PSMTXIdentity(beamScale);
        nw4r::math::VEC3 size(0.2f, 0.2f, 16.0f);
        PSMTXScaleApply(beamScale, beamScale, size.x, size.y, size.z);
        gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
        nw4r::math::VEC3 pos(camera->m_centerPos.m_x, camera->m_centerPos.m_y, camera->m_centerPos.m_z);
        nw4r::math::VEC3 end = pos + m_direction * 200.0f;
        for (int i = 0; i < 2; i++) {
            if ((m_flags & (Flag_BeamL << i)) != 0) {
                float screenX;
                if (i == 0) {
                    screenX = m_screenMin.x - 50.0f;
                } else {
                    screenX = 50.0f + m_screenMax.x;
                }
                float screenY = 10.0f + m_screenMax.y;
                union {
                    Vec3f m_vec;
                    nw4r::math::VEC3 m_pos;
                } source;
                gfCameraManager::getManager()->getCamera(0)->getScreenPosition2WorldVector(&source.m_vec, screenX, screenY);
                source.m_pos = pos + source.m_pos * 2.0f;
                nw4r::math::VEC3 along = end - source.m_pos;
                nw4r::math::QUAT quat;
                crollMakeVectorRotation(&quat, nw4r::math::VEC3(0.0f, 0.0f, -1.0f), along);
                Mtx rotation;
                PSMTXQuat(rotation, reinterpret_cast<const Quaternion*>(&quat));
                PSMTXConcat(rotation, beamScale, rotation);
                PSMTXTransApply(rotation, rotation, source.m_pos.x, source.m_pos.y, source.m_pos.z);
                (&m_beamL)[i]->setMatrix(reinterpret_cast<Matrix*>(rotation), true);
            }
        }
    }
}

inline SoraCharacterRoll::ResultInfo::Coin* SoraCharacterRoll::ResultInfo::CoinPool::allocCoin() {
    if (m_count >= CoinMax) {
        return NULL;
    }
    int word;
    u32 unused;
    for (word = 0; word < 16; word++) {
        unused = ~m_used[word];
        if (unused != 0) {
            for (int bit = 0; bit < 32 && unused != 0; bit++, unused >>= 1) {
                if ((unused & 1) != 0) {
                    m_used[word] |= 1 << bit;
                    m_count++;
                    return &m_coins[word * 32] + bit;
                }
            }
        }
    }
    return NULL;
}

inline void SoraCharacterRoll::ResultInfo::freeCoin(int index) {
    if (index < CoinMax && m_coinPool.m_count > 0) {
        int word = index / 32;
        u32 bit = 1 << (index & 31);
        if ((m_coinPool.m_used[word] & bit) != 0) {
            m_coinPool.m_used[word] &= ~bit;
            m_coinPool.m_count--;
        }
    }
}

// Throws coins: they fly up in random directions from places near `base`, spin, and fade away.
inline void SoraCharacterRoll::ResultInfo::spawnCoin(const nw4r::math::VEC3& base, float scale, int count) {
    CoinPool* pool = &m_coinPool;
    int i = 0;
    for (; i < count; i++) {
        Coin* coin = pool->allocCoin();
        if (coin == NULL) {
            break;
        }
        coin->m_age = 0.0f;
        coin->m_life = 60.0f + 120.0f * randf();
        coin->m_pos = base + nw4r::math::VEC3(4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f), 4.0f * (randf() - 0.5f));
        coin->m_angle = 3.1415927f * randf();
        coin->m_frame = randf();
        coin->m_vel.x = 6.4f * (randf() - 0.5f);
        coin->m_vel.y = 6.4f * (0.2f + randf());
        coin->m_vel.z = 6.4f * (randf() - 0.5f);
        coin->m_spin = 0.2f * (randf() - 0.5f);
        coin->m_frameSpeed = 0.033333335f + 0.13333334f * randf();
        coin->m_scale = scale;
    }
}

// HYPOTHESIS: the pool moves its own coins
inline void SoraCharacterRoll::ResultInfo::CoinPool::update(float deltaFrame) {
    int remaining = m_count;
    if (remaining <= 0) {
        return;
    }
    float drag = 1.0f - 0.03f * deltaFrame;
    float gravity = -0.16333334f * deltaFrame;
    int base = 0;
    for (int word = 0; word < 16; word++, base += 32) {
        u32 used = m_used[word];
        if (used != 0) {
            for (int bit = 0; bit < 32 && used != 0; bit++, used >>= 1) {
                if ((used & 1) != 0) {
                    int index = base + bit;
                    Coin& coin = m_coins[index];
                    coin.m_age += deltaFrame;
                    if (coin.m_age >= coin.m_life) {
                        free(index);
                        if (--remaining <= 0) {
                            return;
                        }
                    } else {
                        coin.m_pos += coin.m_vel;
                        coin.m_angle += coin.m_spin;
                        coin.m_frame += coin.m_frameSpeed;
                        if (coin.m_angle > 6.2831855f) {
                            coin.m_angle -= 6.2831855f;
                        } else if (coin.m_angle < -6.2831855f) {
                            coin.m_angle += 6.2831855f;
                        }
                        coin.m_vel *= drag;
                        coin.m_vel.y += gravity;
                        if (--remaining <= 0) {
                            return;
                        }
                    }
                }
            }
        }
    }
}

inline void SoraCharacterRoll::ResultInfo::CoinPool::free(int index) {
    if ((u32)index < CoinMax && m_count > 0) {
        u32* used = &m_used[index / 32];
        u32 bit = 1 << (index & 31);
        if ((*used & bit) != 0) {
            *used &= ~bit;
            m_count--;
        }
    }
}

// Moves the coins: they fly with the speed they were thrown with, get slower and fall.
void SoraCharacterRoll::ResultInfo::updateCoin(float deltaFrame) {
    m_coinPool.update(deltaFrame);
}

void SoraCharacterRoll::ResultInfo::on() {
    if ((m_flags & 1) == 0) {
        m_flags |= 1;
        if (m_model != NULL) {
            m_model->startEntity();
        }
        m_timer = 0.0f;
    }
}

// The count of the result: first nothing, then the digits spin, then they stop one after another (the hits, the
// entries that were on the roll, and the coins), then the coins are thrown, and at the end the screen fades.
// Returns true when the result is over.
bool SoraCharacterRoll::ResultInfo::update(float deltaFrame, gfPadStatus& pad) {
    if ((m_flags & 1) == 0) {
        return false;
    }
    crollPlaceInFrontOfCamera(m_model);
    bool isOver = false;
    m_timer += deltaFrame;
    switch (m_state) {
    case 0:
        setDigits(-1);
        m_state++;
        break;
    case 1:
        if (m_timer >= 130.0f) {
            m_state++;
        }
        break;
    case 2:
        if (m_timer >= 144.0f) {
            m_state++;
            m_coinsThrown = 0;
            u32 level = 0;
            if (g_GameGlobal->m_modeMelee != NULL) {
                level = g_GameGlobal->m_modeMelee->m_meleeInitData.m_level;
                if (level >= 5) {
                    level = 0;
                }
            }
            m_coinNum = static_cast<int>(ceilf(m_score * sCoinRate[level]));
        }
        break;
    case 3: {
        float rate = 0.5f;
        // MATCH-ONLY: the references give the registers of inline parameters
        const float& timer = m_timer * rate;
        const float& delta = deltaFrame * rate;
        bool isTick = delta + (timer - floorf(timer)) >= 1.0f;
        if (isTick) {
            g_sndSystem->playSE(static_cast<SndID>(0x25), -1, 0, 0, -1);
        }
        setDigits(10);
        if (m_timer >= 156.0f) {
            m_state++;
        }
        break;
    }
    case 4: {
        float rate = 0.5f;
        // MATCH-ONLY: the references give the registers of inline parameters
        const float& timer = m_timer * rate;
        const float& delta = deltaFrame * rate;
        bool isTick = delta + (timer - floorf(timer)) >= 1.0f;
        if (isTick) {
            g_sndSystem->playSE(static_cast<SndID>(0x25), -1, 0, 0, -1);
        }
        int locked = static_cast<int>((1.0f - (m_timer - 156.0f) * 0.011904762f) * 10.0f);
        if (m_timer >= 240.0f) {
            locked = 0;
            m_state++;
            if (m_coinNum > 10) {
                if (m_coinNum <= 100) {
                    g_sndSystem->playSE(static_cast<SndID>(0x1F03), -1, 0, 0, -1);
                } else if (m_coinNum <= 299) {
                    g_sndSystem->playSE(static_cast<SndID>(0x1F04), -1, 0, 0, -1);
                } else {
                    g_sndSystem->playSE(static_cast<SndID>(0x1F05), -1, 0, 0, -1);
                }
            }
        }
        setDigits(locked);
        break;
    }
    case 5: {
        if (m_coinsThrown < m_coinNum) {
            nw4r::math::VEC3 spawn;
            spawn.x = 0.0f;
            spawn.y = -65.0f;
            spawn.z = -100.0f;
            if (m_coinNum <= 10) {
                float rate = 0.14285715f;
        // MATCH-ONLY: the references give the registers of inline parameters
        const float& timer = m_timer * rate;
        const float& delta = deltaFrame * rate;
        bool isTick = delta + (timer - floorf(timer)) >= 1.0f;
        if (isTick) {
                    m_coinsThrown++;
                    g_sndSystem->playSE(static_cast<SndID>(0x1FC5), -1, 0, 0, -1);
                    spawnCoin(spawn, 0.3f, 1);
                }
            } else {
                int left = m_coinNum - m_coinsThrown;
                int count = 5;
                if (left < 5) {
                    count = left;
                }
                m_coinsThrown += count;
                for (int i = 0; i < count; i++) {
                    spawn.x = 26.666666f * static_cast<float>(((i + 1) / 2) * ((i & 1) * 2 - 1));
                    spawnCoin(spawn, 0.3f, 1);
                }
            }
        } else if ((pad.m_buttonsPressedThisFrame.bits & 0x7F1F70) != 0) {
            m_timer = 540.0f;
            fadeOut(60.0f);
            if (lbl_805A01D8 != NULL) {
                lbl_805A01D8->stopBGM(60);
            }
            m_state++;
            break;
        }
        if (m_timer >= 540.0f) {
            fadeOut(60.0f);
            if (lbl_805A01D8 != NULL) {
                lbl_805A01D8->stopBGM(60);
            }
            m_state++;
        }
        break;
    }
    case 6:
        if (m_timer >= 600.0f) {
            isOver = true;
        }
        break;
    }
    return isOver;
}

void stCharacterRoll::renderOpa() {
    if (m_panelState == 1) {
        setupPanel(m_pictures, m_texts, m_panels);
        m_panelState = 2;
    }
}

void stCharacterRoll::scnProcCallback(nw4r::g3d::ScnProc* proc, bool opa) {
    stCharacterRoll* stage = static_cast<stCharacterRoll*>(proc->GetUserData());
    stage->scnProc(proc, opa);
}

#pragma dont_inline on
// Draws the roll (the pictures, the coins and the names) after the models of the stage.
void stCharacterRoll::scnProc(nw4r::g3d::ScnProc* proc, bool opa) {
    if (m_state != 2 && m_state != 3) {
        return;
    }
    {
        if (opa != true) {
            gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
            camera->setGX();
            SoraCharacterRoll::CharacterPanel::beforeRender();
            SoraCharacterRoll::HitCheckLine line(camera, m_cursor->getScreenPosition(), 3000.0f, 16.0f);
            if (m_state == 2 && m_panelState == 3) {
                for (int i = 0; i < m_numPanels; i++) {
                    m_panels[i].setGXPanel(line);
                }
            }
            m_result->drawCoin();
            if (m_state == 2 && m_panelState == 3) {
                SoraCharacterRoll::StRollTexObj::setupGX();
                GXSetZMode(1, GX_LEQUAL, 0);
                for (int i = 0; i < m_numPanels; i++) {
                    m_panels[i].setGXText(line);
                }
            }
        }
    }
}

#pragma dont_inline reset
// The state of the GX for the pictures (drawn with 16 bit positions and texture coordinates).
void SoraCharacterRoll::CharacterPanel::beforeRender() {
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetColorUpdate(1);
    GXColor color;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    GXSetFog(GX_FOG_NONE, color, 0.0f, 10000.0f, 1.0f, 10000.0f);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 14);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX_IDENT, 0, GX_DUALMTX_IDENT);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0xFF;
    GXSetChanMatColor(GX_COLOR0A0, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0xFF;
    GXSetChanAmbColor(GX_COLOR0A0, color);
}

// ----- the pieces of the panels -----

// The ray through the cursor: it starts at the camera and ends `length` away.
SoraCharacterRoll::HitCheckLine::HitCheckLine(const gfCamera* camera, const nw4r::math::VEC2& screenPos, float length, float radius) {
    nw4r::math::_MTX34 view = camera->m_viewMatrix;
    m_viewMtx = view;
    m_origin.x = camera->m_centerPos.m_x;
    m_origin.y = camera->m_centerPos.m_y;
    m_origin.z = camera->m_centerPos.m_z;
    const_cast<gfCamera*>(camera)->getScreenPosition2WorldVector(&m_dir, screenPos.x, screenPos.y);
    nw4r::math::VEC3Normalize(&m_direction, &m_direction);
    m_end = m_origin + m_direction * length;
    m_screenPos = screenPos;
    m_radius = radius;
    m_length = length;
}

// ----- the hit test and the drawing of the panels -----

// Casts the ray through the plane of a panel (the panel is a rectangle of `width` x `height` around its place). The panel
// is hit when the ray passes at most `radius` away from the rectangle. Gives the place along the ray (0 .. 1) and the
// place in the panel.
static inline bool crollHitPanel(const Mtx panelMtx, const SoraCharacterRoll::HitCheckLine& line, float width, float height, float* along,
                          nw4r::math::VEC2* local) {
    Mtx inverse;
    PSMTXInverse(panelMtx, inverse);
    nw4r::math::VEC3 to;
    nw4r::math::VEC3 from;
    PSMTXMultVec(inverse, line.m_origin, from);
    PSMTXMultVec(inverse, line.m_end, to);
    nw4r::math::VEC3 dir;
    dir = to - from;
    if (static_cast<float>(fabs(dir.z)) < 0.0001f) {
        return false;
    }
    float t = from.z / -dir.z;
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    nw4r::math::VEC3 hit = from + dir * t;
    float radius = line.m_radius;
    float outX = static_cast<float>(fabs(hit.x)) - 0.5f * width;
    float outY = static_cast<float>(fabs(hit.y)) - 0.5f * height;
    if (outX < 0.0f) {
        outX = 0.0f;
    }
    if (outY < 0.0f) {
        outY = 0.0f;
    }
    if (outX * outX + outY * outY > radius * radius) {
        return false;
    }
    *along = t;
    local->x = hit.x;
    local->y = hit.y;
    return true;
}

// Draws the picture of a panel as one quad (the trophies are pieces of a 16 x 16 sheet of pictures).
static inline void crollDrawPicture(const SoraCharacterRoll::CharacterPanel* picture, u32 color) {
    if (picture->m_kind == 4) {
        int width = picture->m_width;
        u16 height = picture->m_height;
        int cell = picture->m_index % 256;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        s16 halfW = width >> 1;
        s16 halfH = height >> 1;
        int row = cell / 16;
        int col = cell % 16;
        u16 s0 = col * 0x400;
        u16 s1 = col * 0x400 + 0x400;
        u16 t0 = row * 0x400;
        u16 t1 = row * 0x400 + 0x400;
        GXPosition3s16(-halfW, halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(s0, t0);
        GXPosition3s16(halfW, halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(s1, t0);
        GXPosition3s16(halfW, -halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(s1, t1);
        GXPosition3s16(-halfW, -halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(s0, t1);
    } else {
        int width = picture->m_width;
        u16 height = picture->m_height;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        s16 halfW = width >> 1;
        s16 halfH = height >> 1;
        GXPosition3s16(-halfW, halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(0, 0);
        GXPosition3s16(halfW, halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(0x4000, 0);
        GXPosition3s16(halfW, -halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(0x4000, 0x4000);
        GXPosition3s16(-halfW, -halfH, 0);
        GXColor1u32(color);
        GXTexCoord2u16(0, 0x4000);
    }
}

// Draws the name of a panel around `pos`: three layers, a dark shadow, a halo around it and the name in `color` (0 = its own
// color).
static inline void crollDrawText(SoraCharacterRoll::NamePanel* text, const nw4r::math::VEC3& pos, u32 color) {
    SoraCharacterRoll::StRollTexObj& tex = text->m_tex;
    if (tex.m_buffer != NULL) {
        if (tex.m_buffer != NULL) {
            GXLoadTexObj(&tex.m_texObj, GX_TEXMAP0);
        }
        if (color == 0) {
            color = text->m_color;
        }
        if (tex.m_buffer != NULL) {
            int width = tex.m_width;
            int height = tex.m_height;
            float bottom;
            float top;
            float right;
            float left;
            float z;
            int pass;
            u32 vertexColor;
            left = pos.x - static_cast<float>(width >> 1);
            right = left + static_cast<float>(width);
            top = pos.y + static_cast<float>(height >> 1);
            bottom = top - static_cast<float>(height);
            z = pos.z;
            vertexColor = 0xFFFFFFFF;
            for (pass = 0; pass < 3; pass++) {
                switch (pass) {
                case 0:
                    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
                    break;
                case 1:
                    left -= 1.0f;
                    right += 1.0f;
                    top += 1.0f;
                    bottom -= 1.0f;
                    break;
                case 2:
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
                    vertexColor = color;
                    break;
                }
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(left, top, z);
                GXColor1u32(vertexColor);
                GXTexCoord2u16(0, 0);
                GXPosition3f32(right, top, z);
                GXColor1u32(vertexColor);
                GXTexCoord2u16(0x8000, 0);
                GXPosition3f32(right, bottom, z);
                GXColor1u32(vertexColor);
                GXTexCoord2u16(0x8000, 0x8000);
                GXPosition3f32(left, bottom, z);
                GXColor1u32(vertexColor);
                GXTexCoord2u16(0, 0x8000);
                if (pass == 1) {
                    left += 1.0f;
                    right -= 1.0f;
                    top -= 1.0f;
                    bottom += 1.0f;
                }
            }
        }
    }
}

// Tests the ray of the cursor against the panel and draws the picture of the panel.
void SoraCharacterRoll::MovePanel::setGXPanel(HitCheckLine& line) {
    bool isHit;
    if ((m_flags & (Flag_HitPicture | Flag_HitText)) == 0) {
        isHit = false;
    } else {
        bool hasPicture = (m_flags & Flag_HitPicture) != 0;
        isHit = false;
        m_flags &= ~(Flag_Hit | Flag_HitName);
        float along;
        nw4r::math::VEC2 local;
        if (hasPicture) {
            if (crollHitPanel(m_mtxPicture, line, 8.0f + static_cast<float>(m_picture->m_width),
                              8.0f + static_cast<float>(m_picture->m_height), &along, &local)) {
                isHit = true;
                m_hitDistance = along;
                m_hitLocal.x = local.x;
                m_hitLocal.y = local.y;
                m_flags |= Flag_Hit;
                m_hitPos.m_pos = line.m_origin + (line.m_end - line.m_origin) * along;
            }
        }
        if ((m_flags & Flag_HitText) != 0) {
            if (crollHitPanel(m_mtxText, line, 8.0f + m_scaleTextWidth * static_cast<float>(m_text->m_width),
                              16.0f + static_cast<float>(m_text->m_height), &along, &local) &&
                (!isHit || m_hitDistance > along)) {
                isHit = true;
                m_hitDistance = along;
                m_hitLocal.x = local.x;
                m_hitLocal.y = local.y;
                m_flags = (m_flags & ~(Flag_Hit | Flag_HitName)) | Flag_HitName;
                m_hitPos.m_pos = line.m_origin + (line.m_end - line.m_origin) * along;
            }
        }
    }
    m_isHit = isHit;

    // Only the panels that are on the screen are drawn.
    if (m_picture != NULL) {
        if (m_pos.y > 120.0f || m_pos.y < -120.0f) {
            return;
        }
        bool isShaking = false;
        if ((m_flags & Flag_Shake) != 0 && m_shakeAngle != m_shakeAnglePrev) {
            isShaking = true;
        }
        Mtx world;
        PSMTXConcat(line.m_viewMtx.mtx, m_mtxPicture, world);
        if (!isShaking) {
            GXLoadPosMtxImm(world, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            CharacterPanel* picture = m_picture;
            if (picture->m_hasTex != 0) {
                if (picture->m_hasTlut != 0) {
                    GXLoadTlut(&picture->m_tlutObj, GX_TLUT0);
                }
                GXLoadTexObj(&picture->m_texObj, GX_TEXMAP0);
                crollDrawPicture(picture, picture->m_color);
            }
        } else {
            // A hit picture shakes: it is drawn 32 times between the last and the current angle, and flashes.
            float flash0 = 0.0f;
            float flashStep = 0.0f;
            bool isFlashing = false;
            if ((m_flags & Flag_FlashPicture) != 0) {
                flash0 = 0.06666667f * m_flashTimer;
                float flash1 = 0.06666667f * (m_flashTimer - 1.0f);
                if (flash0 >= 1.0f) {
                    flash0 = 1.0f;
                }
                if (flash1 >= 1.0f) {
                    flash1 = 1.0f;
                }
                isFlashing = true;
                flashStep = 0.0625f * (flash1 - flash0);
            }
            GXSetZMode(1, GX_LEQUAL, 0);
            float angle = m_shakeAngle;
            float angleStep = 0.0625f * (m_shakeAnglePrev - angle);
            for (int pass = 0; pass < 32; pass++) {
                if (pass == 31) {
                    GXSetZMode(1, GX_LEQUAL, 1);
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
                }
                nw4r::math::MTX34 spin;
                nw4r::math::MTX34RotAxisFIdx(&spin, &m_shakeAxis, 40.743664f * (6.2831855f * angle));
                if (isFlashing) {
                    float size = 1.0f + 0.5f * (1.0f - static_cast<float>(sin(1.5707964f * flash0)));
                    nw4r::math::VEC3 scale;
                    scale.x = scale.y = scale.z = size;
                    PSMTXScaleApply(spin, spin, scale.x, scale.y, scale.z);
                }
                PSMTXConcat(world, spin, spin);
                GXLoadPosMtxImm(spin, GX_PNMTX0);
                if (pass == 0) {
                    GXSetCurrentMtx(GX_PNMTX0);
                }
                CharacterPanel* picture = m_picture;
                if (picture->m_hasTex != 0) {
                    if (pass == 0) {
                        if (picture->m_hasTlut != 0) {
                            GXLoadTlut(&picture->m_tlutObj, GX_TLUT0);
                        }
                        GXLoadTexObj(&picture->m_texObj, GX_TEXMAP0);
                    }
                    crollDrawPicture(picture, (picture->m_color & 0xFFFFFF00) | 0x20);
                }
                angle += angleStep;
                flash0 += flashStep;
            }
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        }
    }
}

// Draws the coins as sprites that face the camera.
inline void SoraCharacterRoll::ResultInfo::CoinPool::drawCoin(GXTexObj* tex, GXTlutObj* tlut) {
    int remaining = m_count;
    if (remaining <= 0) {
        return;
    }
    nw4r::math::_MTX34 view;
    nw4r::math::MTX34 facing;
    // BYTES: the matrix of the camera is copied twice
    nw4r::math::_MTX34 viewCopy = gfCameraManager::getManager()->m_cameras[0].m_viewMatrix;
    view = viewCopy;
    nw4r::math::QUAT quat;
    TargetCursor::getScreenQuat(quat);
    PSMTXQuat(facing, reinterpret_cast<const Quaternion*>(&quat));
    GXLoadTlut(tlut, GX_TLUT0);
    GXLoadTexObj(tex, GX_TEXMAP0);
    nw4r::math::VEC3 axis(0.0f, 0.0f, 1.0f);
    int word = 0;
    int base = 0;
    for (; word < 16; word++, base += 32) {
        u32 used = m_used[word];
        if (used != 0) {
            for (int bit = 0; bit < 32 && used != 0; bit++, used >>= 1) {
                if ((used & 1) != 0) {
                    Coin* coin = &m_coins[base + bit];
                    // the coin starts to fade out in the middle of its life
                    float fade = 2.0f * (coin->m_age / coin->m_life) - 1.0f;
                    u32 color;
                    if (fade <= 0.0f) {
                        color = 0xFFFFFFFF;
                    } else {
                        if (fade > 1.0f) {
                            fade = 1.0f;
                        }
                        color = static_cast<u32>(255.0f * (1.0f - fade)) | 0xFFFFFF00;
                    }
                    nw4r::math::MTX34 spin;
                    nw4r::math::MTX34RotAxisFIdx(&spin, &axis, 40.743664f * coin->m_angle);
                    nw4r::math::VEC3 scale(coin->m_scale, coin->m_scale, coin->m_scale);
                    PSMTXScaleApply(spin, spin, scale.x, scale.y, scale.z);
                    PSMTXConcat(spin, facing, spin);
                    spin._03 = coin->m_pos.x;
                    spin._13 = coin->m_pos.y;
                    spin._23 = coin->m_pos.z;
                    PSMTXConcat(view.mtx, spin, spin);
                    GXLoadPosMtxImm(spin, GX_PNMTX0);
                    GXSetCurrentMtx(GX_PNMTX0);
                    // one of the 12 x 10 frames of the sprite sheet
                    float frame = coin->m_frame;
                    float whole = floor(frame);
                    int frameNo = static_cast<int>(120.0f * (frame - whole));
                    int bottom, t, right, s;
                    s = (frameNo % 12) * 0x500;
                    t = (frameNo / 12) * 0x500;
                    right = s + 0x500;
                    bottom = t + 0x500;
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3s16(-24, 24, 0);
                    GXColor1u32(color);
                    GXTexCoord2s16(s, t);
                    GXPosition3s16(24, 24, 0);
                    GXColor1u32(color);
                    GXTexCoord2s16(right, t);
                    GXPosition3s16(24, -24, 0);
                    GXColor1u32(color);
                    GXTexCoord2s16(right, bottom);
                    GXPosition3s16(-24, -24, 0);
                    GXColor1u32(color);
                    GXTexCoord2s16(s, bottom);
                    remaining--;
                    if (remaining <= 0) {
                        return;
                    }
                }
            }
        }
    }
}

void SoraCharacterRoll::ResultInfo::drawCoin() {
    m_coinPool.drawCoin(&m_coinTex, &m_coinTlut);
}

// The state of the GX for the names (drawn with float positions and 15 bit texture coordinates).
void SoraCharacterRoll::StRollTexObj::setupGX() {
    static nw4r::ut::Color sFogColor(0);
    GXColor fogColor = sFogColor;
    GXSetFog(GX_FOG_NONE, fogColor, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX_IDENT, 0, GX_DUALMTX_IDENT);
    GXSetNumIndStages(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

// Draws the name of the panel (a name that was hit flashes: it is drawn once more, bigger and fading).
void SoraCharacterRoll::MovePanel::setGXText(HitCheckLine& line) {
    if (m_text != NULL) {
        if (m_pos.y > 120.0f || m_pos.y < -120.0f) {
            return;
        }
        float flash = 0.0f;
        bool isFlashing = false;
        if ((m_flags & Flag_FlashText) != 0) {
            flash = 0.06666667f * m_flashTimer;
            if (flash >= 1.0f) {
                flash = 1.0f;
            }
            isFlashing = true;
        }
        Mtx world;
        PSMTXConcat(line.m_viewMtx.mtx, m_mtxText, world);
        GXLoadPosMtxImm(world, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        if (!isFlashing) {
            crollDrawText(m_text, pos, 0);
        } else {
            crollDrawText(m_text, pos, static_cast<u32>(240.0f * flash) + 15 | 0xFF808000);
            pos.z += 0.5f;
            Mtx bigger;
            PSMTXIdentity(bigger);
            float size = 1.0f + 0.79999995f * static_cast<float>(sin(1.5707964f * flash));
            nw4r::math::VEC3 scale;
            scale.x = scale.y = scale.z = size;
            PSMTXScaleApply(bigger, bigger, scale.x, scale.y, scale.z);
            PSMTXConcat(world, bigger, bigger);
            GXLoadPosMtxImm(bigger, GX_PNMTX0);
            crollDrawText(m_text, pos, static_cast<u32>(252.0f * (1.0f - flash)) + 3 | 0xFF808000);
        }
    }
}

// ----- the lists of the roll -----

static int getCRollFighterId(u32 index);

static int getCRollFighter_SelectNum(int fighterId, int** family);

static int check_same_id(int id, int count, int* ids);

// The names of the pictures of the lists.
static const char* sResTexFormat[5] = {
    "ChrRollFighter.%02d", "ChrRollAssist.%02d", "ChrRollPokemon.%02d", "ChrRollItem.%02d", "ChrRollFigure.%02d",
};

// The name of the picture of an entry of a list in the stage file; false when there is no such entry.
bool stCharacterRoll::getResTexName(char* dest, int kind, int index) {
    if (dest == NULL || static_cast<u32>(kind) >= 5 || static_cast<u32>(index) >= static_cast<u32>(sKindCount[kind])) {
        return false;
    }
    // the trophies are 256 to a picture
    sprintf(dest, sResTexFormat[kind], kind != 4 ? index + 1 : index / 256 + 1);

    return true;
}

// Sets up the bit set of the entries that are shown: an entry is shown when it has a picture and a name, and when the
// player has unlocked the fighter / assist trophy / trophy. Returns how many entries there are.
int stCharacterRoll::initResTexFlags() {
    int total = 0;
    int bit = 0;
    u32* charaFlags = g_GameGlobal->getCharaAppFlag();
    u32* assistFlags = g_GameGlobal->getAssistAppFlag();
    for (int kind = 0; kind < 5; kind++) {
        // the trophies share a picture with the next 255
        int shared = kind == 4 ? 255 : 0;
        int count = sKindCount[kind];
        int shown = 0;
        const char** names = sKindInfo[kind].m_names;
        for (int index = 0; index < count; index++, bit++) {
            char name[0x40];
            getResTexName(name, kind, index);
            bool hasTex = m_resFile.GetResTex(name).IsValid();
            if (hasTex) {
                bool enabled;
                if (names[index][0] == '\0') {
                    enabled = false;
                } else {
                    enabled = true;
                    switch (kind) {
                    case 0:
                        // the fighters that have to be unlocked
                        enabled = true;
                        switch (static_cast<u32>(index)) {
                        case 0xA:
                            enabled = (charaFlags[0] >> 1) & 1;
                            break;
                        case 0x10:
                            enabled = (charaFlags[0] >> 4) & 1;
                            break;
                        case 0x8:
                            enabled = (charaFlags[0] >> 7) & 1;
                            break;
                        case 0x12:
                            enabled = (charaFlags[0] >> 10) & 1;
                            break;
                        case 0x9:
                            enabled = (charaFlags[0] >> 13) & 1;
                            break;
                        case 0x20:
                            enabled = (charaFlags[0] >> 16) & 1;
                            break;
                        case 0x2D:
                            enabled = (charaFlags[0] >> 19) & 1;
                            break;
                        case 0x22:
                            enabled = (charaFlags[0] >> 22) & 1;
                            break;
                        case 0x13:
                            enabled = (charaFlags[0] >> 25) & 1;
                            break;
                        case 0x11:
                            enabled = (charaFlags[0] >> 28) & 1;
                            break;
                        case 0x2E:
                            enabled = charaFlags[0] >> 31;
                            break;
                        case 0x24:
                            enabled = (charaFlags[1] >> 2) & 1;
                            break;
                        case 0x28:
                            enabled = (charaFlags[1] >> 5) & 1;
                            break;
                        case 0x2B:
                            enabled = (charaFlags[1] >> 8) & 1;
                            break;
                        }
                        break;
                    case 1:
                        // the assist trophies the player has unlocked
                        if (static_cast<u32>(index) >= 0x1C) {
                            enabled = false;
                        } else {
                            enabled = true;
                            switch (static_cast<u32>(index)) {
                            case 0x17:
                                enabled = assistFlags[0] & 1;
                                break;
                            case 0x18:
                                enabled = (assistFlags[0] >> 1) & 1;
                                break;
                            case 0x12:
                                enabled = (assistFlags[0] >> 2) & 1;
                                break;
                            case 0x15:
                                enabled = (assistFlags[0] >> 3) & 1;
                                break;
                            case 0x16:
                                enabled = (assistFlags[0] >> 4) & 1;
                                break;
                            case 0x1B:
                                enabled = (assistFlags[0] >> 5) & 1;
                                break;
                            }
                        }
                        break;
                    case 4:
                        // the trophies the player owns
                        if (static_cast<u32>(index) >= 0x276) {
                            enabled = false;
                        } else {
                            enabled = gmCheckExistFigure((static_cast<u32>(index) + 1) & 0xFFFF);
                        }
                        break;
                    }
                }
                if (enabled) {
                    total++;
                    shown++;
                    m_shown[bit / 32] |= 1 << (bit & 31);
                }
            }
            if (shared > 0) {
                int j = 0;
                int nextIndex = index + 1;
                int nextBit = bit + 1;
                for (; j < shared && nextIndex < count; j++, nextIndex++, nextBit++) {
                    if (hasTex) {
                        bool enabled;
                        if (names[nextIndex][0] == '\0') {
                            enabled = false;
                        } else {
                            enabled = true;
                            switch (kind) {
                            case 0:
                                // the fighters that have to be unlocked
                                enabled = true;
                                switch (static_cast<u32>(nextIndex)) {
                                case 0xA:
                                    enabled = (charaFlags[0] >> 1) & 1;
                                    break;
                                case 0x10:
                                    enabled = (charaFlags[0] >> 4) & 1;
                                    break;
                                case 0x8:
                                    enabled = (charaFlags[0] >> 7) & 1;
                                    break;
                                case 0x12:
                                    enabled = (charaFlags[0] >> 10) & 1;
                                    break;
                                case 0x9:
                                    enabled = (charaFlags[0] >> 13) & 1;
                                    break;
                                case 0x20:
                                    enabled = (charaFlags[0] >> 16) & 1;
                                    break;
                                case 0x2D:
                                    enabled = (charaFlags[0] >> 19) & 1;
                                    break;
                                case 0x22:
                                    enabled = (charaFlags[0] >> 22) & 1;
                                    break;
                                case 0x13:
                                    enabled = (charaFlags[0] >> 25) & 1;
                                    break;
                                case 0x11:
                                    enabled = (charaFlags[0] >> 28) & 1;
                                    break;
                                case 0x2E:
                                    enabled = charaFlags[0] >> 31;
                                    break;
                                case 0x24:
                                    enabled = (charaFlags[1] >> 2) & 1;
                                    break;
                                case 0x28:
                                    enabled = (charaFlags[1] >> 5) & 1;
                                    break;
                                case 0x2B:
                                    enabled = (charaFlags[1] >> 8) & 1;
                                    break;
                                }
                                break;
                            case 1:
                                // the assist trophies the player has unlocked
                                if (static_cast<u32>(nextIndex) >= 0x1C) {
                                    enabled = false;
                                } else {
                                    enabled = true;
                                    switch (static_cast<u32>(nextIndex)) {
                                    case 0x17:
                                        enabled = assistFlags[0] & 1;
                                        break;
                                    case 0x18:
                                        enabled = (assistFlags[0] >> 1) & 1;
                                        break;
                                    case 0x12:
                                        enabled = (assistFlags[0] >> 2) & 1;
                                        break;
                                    case 0x15:
                                        enabled = (assistFlags[0] >> 3) & 1;
                                        break;
                                    case 0x16:
                                        enabled = (assistFlags[0] >> 4) & 1;
                                        break;
                                    case 0x1B:
                                        enabled = (assistFlags[0] >> 5) & 1;
                                        break;
                                    }
                                }
                                break;
                            case 4:
                                // the trophies the player owns
                                if (static_cast<u32>(nextIndex) >= 0x276) {
                                    enabled = false;
                                } else {
                                    enabled = gmCheckExistFigure((static_cast<u32>(nextIndex) + 1) & 0xFFFF);
                                }
                                break;
                            }
                        }
                        if (enabled) {
                            total++;
                            shown++;
                            m_shown[nextBit / 32] |= 1 << (nextBit & 31);
                        }
                    }
                }
                index += j;
                bit += j;
                if (index >= count) {
                    break;
                }
            }
        }
        m_numKind[kind] = shown;
    }
    m_numTotal = total;
    return total;
}

// How many entries every list of the roll has.

// Whether the entry of a list is shown (its bit is set in the bit set of initResTexFlags). HYPOTHESIS: the range check of
// the original compares the kind with the number of entries (not the index), which is always true.
bool stCharacterRoll::isResTexEnable(int kind, int index) {
    // HYPOTHESIS: the second test compares the kind (not the index) with the count, as the original does
    if (static_cast<u32>(kind) >= 5 || static_cast<u32>(kind) >= static_cast<u32>(sKindCount[kind])) {

        return false;
    }
    int bit = index + sKindFirstBit[kind];
    return (m_shown[bit / 32] & (1 << (bit & 31))) != 0;

}

// MATCH-ONLY: the original calls the small texture helpers here instead of inlining them.
// MATCH-ONLY: the literals are read from the original's data labels, so that only the tables use the pooled base.
extern const float lbl_90_rodata_24;  // 60.0f

extern const float lbl_90_rodata_30;  // 30.0f

extern const float lbl_90_rodata_94;  // 90.0f

extern const float lbl_90_rodata_C4;  // 130.0f

extern const float lbl_90_rodata_124; // 54.0f

#pragma dont_inline on
#pragma pool_data on
// Builds the panels of the roll: the fighters the players chose come first, then every list with its title; the pictures
// and the names are the ones that are shown, in the order of the lists.
void stCharacterRoll::setupPanel(SoraCharacterRoll::CharacterPanel* pictures, SoraCharacterRoll::NamePanel* texts,
                                 SoraCharacterRoll::MovePanel* panels) {
    SoraCharacterRoll::NamePanelGen gen;
    gen.setup();

    // The fighters of the players (and the fighters that share their slot) are listed first.
    int chosen[8];
    int numChosen = 0;
    int* next;
    int numPlayers = m_numPlayers;
    for (int p = 0; p < numPlayers; p++) {
        int id = getCRollFighterId(m_players[p]);
        int* family = NULL;
        int familyNum = getCRollFighter_SelectNum(id, &family);
        if (check_same_id(id, numChosen, chosen)) {
            chosen[numChosen++] = id;
        }
        if (familyNum > 1 && family != NULL) {
            next = &chosen[numChosen];
            for (int j = 0; j < familyNum; j++) {
                int member = family[j];
                if (member != id && check_same_id(member, numChosen, chosen)) {
                    *next++ = member;
                    numChosen++;
                }
            }
        }
    }

    float y = lbl_90_rodata_0;
    m_scrollStart = y;
    m_scrollKey[0] = lbl_90_rodata_24 + y;
    float chosenTop = y;
    int panelNo = 0;
    for (int kind = 0; kind < 5; kind++) {
        m_scrollKey[kind + 1] = y;
        y -= lbl_90_rodata_C4;
        if (kind == 0) {
            chosenTop = y;
            y = y - (lbl_90_rodata_24 + lbl_90_rodata_124 * static_cast<float>(numChosen));
        }
        int count = sKindCount[kind];
        int order = 0;
        int columns = sRowLayout[kind].m_columns;
        float dy = sRowLayout[kind].m_dy;
        for (int index = 0; index < count; index++) {
            if (isResTexEnable(kind, index)) {
                char name[0x40];
                getResTexName(name, kind, index);
                nw4r::g3d::ResTex tex = m_resFile.GetResTex(name);
                if (tex.IsValid()) {
                    nw4r::g3d::ResPltt pltt(NULL);
                    if (crollIsCIFmt(tex)) {
                        pltt = m_resFile.GetResPltt(name);
                    }
                    pictures->setup(kind, index, order, kind <= 2, tex, pltt);
                    texts[panelNo].setup(gen, sKindInfo[kind].m_names[index], kind, 0xFFFFFFFF);
                    int rowIndex = order;
                    float panelY = y;
                    if (kind == 0) {
                        // a fighter of the players sits in the block at the top; the others close the gap
                        int pos = 0;
                        int before = 0;
                        for (; pos < numChosen; pos++) {
                            if (index == chosen[pos]) {
                                break;
                            }
                            if (index > chosen[pos]) {
                                before++;
                            }
                        }
                        if (pos < numChosen) {
                            rowIndex = -1;
                            panelY = chosenTop - lbl_90_rodata_124 * static_cast<float>(pos);
                        } else {
                            rowIndex = order - before;
                        }
                    }
                    if (columns - 1 == rowIndex % columns ||
                        index == count - 1) {
                        y -= dy;
                    }
                    panels[panelNo].start(panelY, kind, rowIndex, pictures, &texts[panelNo]);
                    order++;
                    pictures++;
                    panelNo++;
                }
            }
        }
        if (order > 0) {
            // the title of the list
            float titleY = m_scrollKey[kind + 1] - lbl_90_rodata_94;
            texts[panelNo].setup(gen, sSectionTitles[kind], kind, 0xD00000FF);
            panels[panelNo].start(titleY, kind, -2, NULL, &texts[panelNo]);
            panelNo++;
        } else {
            y = m_scrollKey[kind + 1] - lbl_90_rodata_30;
        }
    }
    m_scrollEnd = y;
    m_scrollEnd2 = y;
    gen.clearBuffer();
}

#pragma dont_inline reset
#pragma pool_data off
// ----- the name texts -----

int sKindCount[5] = {47, 28, 32, 4, 630};
int sKindFirstBit[5] = {0, 47, 75, 107, 111};

SoraCharacterRoll::NamePanelGen::NamePanelGen() {
    m_writer = NULL;
    m_rect[0] = 0.0f;
    m_rect[1] = 0.0f;
    m_rect[2] = 0.0f;
    m_rect[3] = 0.0f;
}

SoraCharacterRoll::NamePanelGen::~NamePanelGen() {
    if (m_writer != NULL) {
        delete static_cast<Message*>(m_writer);
        m_writer = NULL;
    }
}

// Creates the writer that prints the names.
void SoraCharacterRoll::NamePanelGen::setup() {
    if (m_writer != NULL) {
        // HYPOTHESIS: a delete helper with its own null check (the target tests the pointer twice)
        Message* writer = static_cast<Message*>(m_writer);
        if (writer != NULL) {
            delete writer;
            m_writer = NULL;
        }
    }
    m_writer = new
 (Heaps::StageInstance) Message(0x400, Heaps::StageInstance);
    SetFontResource(static_cast<Message*>(m_writer), 1);
    static_cast<Message*>(m_writer)->changeMsgBuf(-1);
    static_cast<Message*>(m_writer)->clearMsgBuf();
    static_cast<Message*>(m_writer)->setFixedWidth(-1.0f);
    static_cast<Message*>(m_writer)->setCallProjection(0);

    m_count = 0;
    m_rect[0] = 0.0f;
    m_rect[1] = 0.0f;
    m_rect[2] = 0.0f;
    m_rect[3] = 0.0f;
}

#pragma dont_inline on
// MATCH-ONLY: the original calls these three instead of inlining them.
// Which fighter picture belongs to a character of the player's selection (0 for the characters outside the table).
static int getCRollFighterId(u32 index) {
    if (index >= 0x2E) {
        return 0;
    }
    return sRollFighterId[index];
}

#pragma pool_data on
// How many fighters share the entry of the roll with the given fighter (Ice Climbers, Zelda / Sheik, the three
// Pokemon of the trainer); `family` points at their numbers.
static int getCRollFighter_SelectNum(int fighterId, int** family) {
    switch (fighterId) {
    case 0xD:
    case 0xE:
        *family = sFamilyZelda;
        return 2;
    case 3:
    case 0x17:
        *family = sFamilyPopo;
        return 2;
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        *family = sFamilyTrainer;
        return 4;
    }
    return 1;

}

#pragma pool_data off

// 1 when the id is not in the list yet.
static int check_same_id(int id, int count, int* ids) {
    if (count <= 0 || ids == NULL) {
        return 1;
    }
    for (int i = 0; i < count; i++) {
        if (id == ids[i]) {
            return 0;
        }
    }
    return 1;
}

#pragma dont_inline reset
// Sets up the texture of a picture of the stage file (a texture, and its palette when it has one).
void SoraCharacterRoll::CharacterPanel::setup(int kind, int index, int order, bool isCharacter, const nw4r::g3d::ResTex& tex,
                                              const nw4r::g3d::ResPltt& pltt) {
    m_kind = kind;
    m_index = index;
    m_order = order;
    m_isCharacter = isCharacter;
    m_hasTex = tex.IsValid();
    m_color = 0xFFFFFFFF;
    if (m_hasTex) {
        crollInitTexObj(&m_texObj, tex);
        if (m_kind != 4) {
            m_width = GXGetTexObjWidth(&m_texObj);
            m_height = GXGetTexObjHeight(&m_texObj);
        } else {
            m_width = 0x40;
            m_height = 0x40;
        }
        m_hasTlut = crollIsCIFmt(tex);
        if (m_hasTlut) {
            crollInitTlutObj(&m_tlutObj, pltt);
        }
    } else {
        m_width = 0;
        m_height = 0;
        m_hasTlut = 0;
    }
}

// A 2D camera over the whole screen (640 x 480) that the names are printed with.
static void crollSetup2DCamera(gfCamera* camera) {
    camera->init();
    camera->m_projectionType = gfCamera::Projection_Orthogonal;
    camera->m_viewportX = 0.0f;
    camera->m_viewportY = 0.0f;
    camera->m_viewportWidth = 640.0f;
    camera->m_viewportHeight = 480.0f;
    camera->m_viewportNear = 0.0f;
    camera->m_viewportFar = 0.999999f;
    camera->m_scissorX = 0;
    camera->m_scissorY = 0;
    camera->m_scissorWidth = 640;
    camera->m_scissorHeight = 480;
    camera->setGX();
}

// Prints a name with the writer and copies it from the frame buffer into the texture of the panel.
void SoraCharacterRoll::NamePanel::setup(NamePanelGen& gen, const char* name, int kind, u32 color) {
    StRollTexObj& tex = m_tex;
    if (name != NULL && name[0] != '\0') {
        static_cast<Message*>(gen.m_writer)->clearMsgBuf();
        static_cast<Message*>(gen.m_writer)->setFixedWidth(-1.0f);
        static_cast<Message*>(gen.m_writer)->writeString(name);
        float rect[4];
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = 0.0f;
        rect[3] = 0.0f;
        static_cast<Message*>(gen.m_writer)->getPrintRect(rect, static_cast<Message*>(gen.m_writer)->m_cur->m_data);
        if (gen.m_count == 0) {
            gen.m_rect[0] = rect[0];
            gen.m_rect[1] = rect[1];
            gen.m_rect[2] = rect[2];
            gen.m_rect[3] = rect[3];
        } else {
            gen.m_rect[0] = psMin(rect[0], gen.m_rect[0]);
            gen.m_rect[1] = psMin(rect[1], gen.m_rect[1]);
            gen.m_rect[2] = psMax(rect[2], gen.m_rect[2]);
            gen.m_rect[3] = psMax(rect[3], gen.m_rect[3]);
        }
        gen.m_count++;
        gfCamera camera;
        crollSetup2DCamera(&camera);
        Message::drawBoxLine(0xFF, 0, 0, rect[0], rect[1], rect[2], rect[3], 0.0f);
        static_cast<Message*>(gen.m_writer)->changeMsgBuf(-1);
        static_cast<Message*>(gen.m_writer)->printMsgBuf(static_cast<FontData::FONT_RESOURCE>(9));
        tex.copyTexObjFromEFB(rect[0], rect[1], rect[2], rect[3], GX_TF_RGB5A3, Heaps::MenuResource, false);
    }
    m_kind = kind;
    m_width = m_tex.m_width;
    m_height = m_tex.m_height;
    m_color = color;
    m_name = name;
}

// Sets a panel up: where it starts on the roll and how big its picture and its name are. `category` is the list the entry
// belongs to, `index` its row-wise number within the list (-1 = the title of a list, -2 = the space at the end of one).
void SoraCharacterRoll::MovePanel::start(float y, int category, int index, CharacterPanel* picture, NamePanel* text) {
    m_kind = category;
    m_text = text;
    m_picture = picture;
    PSMTXIdentity(m_mtxPicture);
    PSMTXIdentity(m_mtxText);
    m_offsetPicture = m_offsetText = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    m_scaleTextWidth = 1.0f;
    m_scaleText = 1.0f;
    m_scalePicture = 1.0f;
    m_flags = 0;
    m_shakeAxis = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
    m_flashTimer = 0.0f;
    m_shakeAngle = 0.0f;
    m_shakeAnglePrev = 0.0f;
    // a name that is wider than the roll is squeezed
    if (text != NULL && (index == -1 || category == 0) && static_cast<float>(static_cast<int>(text->m_width)) > 295.0f) {
        m_scaleTextWidth = 295.0f / static_cast<float>(static_cast<int>(text->m_width));
    }
    if (index < 0) {
        switch (index) {
        case -2:
            m_scalePicture = 0.2f;
            m_scaleText = 0.3f;
            m_x = 0.0f;
            m_y = y;
            break;
        case -1:
            m_scalePicture = 0.3f;
            m_scaleText = 0.3f;
            m_x = 0.0f;
            m_y = y;
            break;
        }
    } else {
        const CrollRowLayout& layout = sRowLayout[category];
        m_scalePicture = layout.m_scalePicture;
        m_scaleText = layout.m_scaleText;
        m_x = layout.m_x + layout.m_dx * static_cast<float>(index % layout.m_columns);
        m_y = y;
    }
    if (index >= -1) {
        // the name sits to the right of the picture
        float half = 0.5f;
        m_offsetText.x += 2.0f + (m_scalePicture * (half * static_cast<float>(picture->m_width)) + (m_scaleText * m_scaleTextWidth) * (half * static_cast<float>(text->m_width)));
        m_flags |= Flag_HitPicture | Flag_HitText;
        if (category == 4) {
            // the trophies float
            m_flags |= Flag_Fall;
            m_floatPhase = 5.0f * randf();
            m_floatSpeed = 1.0f / (60.0f * (4.5f + 1.5f * randf()));
            m_floatAmplitudeX = 30.0f + 40.0f * (randf() - 0.5f);
            m_floatAmplitudeZ = 40.0f + 40.0f * (randf() - 0.5f);
            m_x += 60.0f * (randf() - 0.5f);
            float minX = -110.0f;
            float maxX = 45.0f;
            if (((crollMenuBytes()[0x28] >> 7) & 1) == 0) {
                minX *= 0.75f;
                maxX *= 0.75f;
            }
            if (m_x - m_floatAmplitudeX < minX) {
                m_x = minX + m_floatAmplitudeX;
            } else if (m_x + m_floatAmplitudeX > maxX) {
                m_x = maxX - m_floatAmplitudeX;
            }
        }
    }
    m_flagsStart = m_flags;
}

// Erases what the writer printed on the frame buffer.
void SoraCharacterRoll::NamePanelGen::clearBuffer() {
    static_cast<Message*>(m_writer)->clearMsgBuf();
    if (m_count > 0) {
        gfCamera camera;
        crollSetup2DCamera(&camera);
        Message::drawBoxLine(0xFF, 0, 0, m_rect[0], m_rect[1], m_rect[2], m_rect[3], 0.0f);
    }
}

stClassInfoImpl<Stages::CharacterRoll, stCharacterRoll> stCharacterRoll::bss_loc_14;

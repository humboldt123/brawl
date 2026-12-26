// MATCH-ONLY: the poke trainer start position uses the inline paired-single vector scale and fresh-register subtract.
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#include <ai/ai_mgr.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_archive.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gm/gm_global.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_gimmick_ladder.h>
#include <gr/gr_gimmick_spring.h>
#include <gr/gr_madein.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/ut/ut_Color.h>
#include <snd/snd_id.h>
#include <snd/snd_system.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <st/st_trigger.h>
#include <string.h>
#include <types.h>

#include <st_stageedit/st_stageedit.h>

// Unnamed helpers of other modules the stage calls directly.
extern "C" {
// grCollision members (main): updateLinkVirtual1, getLine1.
void fn_8011135C(grCollision* collision, grCollision* target);
grCollisionLine* fn_80111B60(grCollision* collision, u16 index);

// stAreaManager: the singleton, its constructor, initMng and eraseAll
extern stAreaManager* lbl_27_bss_5780;
}

static inline void stEditSetStartPos(Vec3f& dst, float x, float y) {
    dst.m_x = x;
    dst.m_y = y;
    dst.m_z = 0.0f;
}

// The views of fields of other classes that the stage reads directly.
// HYPOTHESIS: names
// HYPOTHESIS: the sides of a line as named bits (the original sets them in the low byte of a local).
union stEditSideMask {
    u16 m_value;
    struct {
        u16 m_unk0 : 12;
        u16 m_isRight : 1;
        u16 m_isLeft : 1;
        u16 m_isUpper : 1;
        u16 m_isUnder : 1;
    } m_bits;
};
struct stEditGroundView {
    char _0[0x170];
    float m_hitTime;  // 0x170
};
struct stEditLadderView {
    char _0[0x194];
    Vec3f m_offset;   // 0x194
};

stClassInfoImpl<Stages::Edit, stEdit> stEdit::bss_loc_14;

// The number of bits that are set in a word.
static inline u32 stEditPopCount(u32 v) {
    v = (v & 0x55555555) + ((v >> 1) & 0x55555555);
    v = (v & 0x33333333) + ((v >> 2) & 0x33333333);
    v = (v + (v >> 4)) & 0x0F0F0F0F;
    v = v + (v >> 8);
    return (v + (v >> 16)) & 0xFF;
}

// Looks a cell of a mask up: 0 empty, 1 set, 2 outside of the grid.
static inline u32 stEditCell(const u32* mask, u32 x, u32 y, u32 width, u32 height) {
    u32 state = 0;
    if (x >= width || y >= height) {
        state = 2;
    } else if ((1 << x & mask[y]) != 0) {
        state = 1;
    }
    return state;
}

// The sides (bit 0 top, 1 bottom, 2 left, 3 right) of a block that are solid enough to have the collision of the
// neighbour merged into. HYPOTHESIS: meaning
static inline u32 stEditSolidSides(u32 desc) {
    u32 sides = 0;
    // BYTES: the signed switch gives the original's cmpwi compare tree.
    switch ((int)((desc >> 10) & 3)) {
    case 0:
        switch ((int)((desc >> 6) & 0xF)) {
        case 4:
            sides = 2;
            break;
        case 5:
            sides = 0xF;
            break;
        case 6:
        case 7:
        case 9:
            if (((desc >> 5) & 1) == 0) {
                sides = 6;
            } else {
                sides = 10;
            }
            break;
        }
        break;
    case 3:
        switch ((int)((desc >> 6) & 0xF)) {
        case 5:
            sides = 0xF;
            break;
        }
        break;
    }
    return sides;
}

// The sides of a block that a fighter cannot hang from when it is not at the end of the block.
static inline u32 stEditHangSides(u32 desc, u32 x, u32 y) {
    u32 sides;
    if (((desc >> 10) & 3) != 0) {
        return 0;
    }
    u32 type = (desc >> 6) & 0xF;
    if (type == 3 || type == 1) {
        return 0xC;
    }
    if (type >= 3 && type < 6) {
        return 0;
    }
    u32 width = (desc >> 21) & 7;
    u32 row = stEditBlockRow(desc);
    u32 mirror = (desc >> 5) & 1;
    int dx = x - (stEditBlockCol(desc) - ((int)width >> 1));
    int dy = y - (row - ((int)((desc >> 18) & 7) >> 1));
    if (mirror != 0) {
        dx = (width - 1) - dx;
    }
    if (type == 7) {
        if (dy < dx) {
            return 0xF;
        }
        if (dx != dy) {
            return 0;
        }
        return 2 >> mirror;
    }
    if (type < 7) {
        if (type == 2) {
            sides = 0xF;
            if (dx == 0) {
                sides = ~(4 << mirror) & 0xF;
            }
            if (dx == (int)(width - 1)) {
                sides = sides & ~(2U >> mirror);
            }
            return sides;
        }
        if (type > 1 && type > 5) {
            if (dx == (int)(width - 1)) {
                return 2 >> mirror;
            }
        }
    } else if (type == 9) {
        if (dx == (int)(width - 1)) {
            return 2 >> mirror;
        }
    }
    return 0;
}

inline bool stEdit::getBlockAt(u32 x, u32 y, u32* desc) {
    if (x < m_width && y < m_height) {
        u32 index = m_cellBlock[x][y];
        if (index < m_blockCount) {
            *desc = m_blocks[index].m_desc;
            return true;
        }
    }
    return false;
}

inline void stEdit::releaseItemPos() {
    if (m_itemPos != NULL) {
        gfHeapManager::free(m_itemPos);
        m_itemPos = NULL;
        m_itemPosCount = 0;
    }
}

inline void stEdit::releaseFallBlocks() {
    if (m_fallBlocks != NULL) {
        gfHeapManager::free(m_fallBlocks);
        m_fallBlocks = NULL;
        m_fallBlockCount = 0;
    }
}

inline void stEdit::releaseLinkData() {
    if (m_linkCollA != NULL) {
        gfHeapManager::free(m_linkCollA);
        m_linkCollA = NULL;
    }
    if (m_linkCollB != NULL) {
        gfHeapManager::free(m_linkCollB);
        m_linkCollB = NULL;
    }
    if (m_linkMaskA != NULL) {
        gfHeapManager::free(m_linkMaskA);
        m_linkMaskA = NULL;
    }
    if (m_linkMaskB != NULL) {
        gfHeapManager::free(m_linkMaskB);
        m_linkMaskB = NULL;
    }
}

// MATCH-ONLY: stObsTriggerCB::setAreaSleep is private in the shared header, so the callback is viewed through a class
// with the same layout and table (the first four slots are userProc, ~, getAreaPointer and getAreaID).
class stEditCallbackView {
public:
    stEditCallbackView* m_next;
    virtual void userProc();
    virtual ~stEditCallbackView();
    virtual void getAreaPointer();
    virtual void getAreaID();
    virtual void setAreaSleep(bool sleep);
};

static inline void stEditSleepTrigger(stObsTriggerSquareBeltConveyorCB* callback, bool sleep) {
    reinterpret_cast<stEditCallbackView*>(callback)->setAreaSleep(sleep);
}

// The manager of the areas, created when it is needed.
static inline stAreaManager* stEditAreaManager() {
    if (lbl_27_bss_5780 == NULL) {
        lbl_27_bss_5780 = new (Heaps::System) stAreaManager();
    }
    return lbl_27_bss_5780;
}

stEdit* stEdit::create() {
    return new (Heaps::StageInstance) stEdit;
}

stEdit::stEdit() : stMelee("stEdit", Stages::Edit) {
    m_theme = 0;
    m_size = 0;
    m_bgmId = 0x2C;
    m_loaded = 0;
    m_itemPosCount = 0;
    m_fallBlockCount = 0;
    m_linkCollA = NULL;
    m_linkCollB = NULL;
    m_linkMaskA = NULL;
    m_linkMaskB = NULL;
    m_flags = 0;
    m_pokeTrainerBase = NULL;
    m_pokeTrainerBaseColl = NULL;
    m_itemPos = NULL;
    m_fallBlocks = NULL;
    m_seCount = 0;
    memset(m_startPos, 0, 0x1A28);
    stEditAreaManager()->initMng(0x20);
}

void stEdit::deleteStageBlocks() {
    u32 count = m_blockCount;
    stEditBlock* block;
    int i;
    if (count != 0) {
        releaseFallBlocks();
        releaseLinkData();
        block = m_blocks;
        for (i = 0; i < count; i++, block++) {
            deleteBlock(block);
        }
        m_blockCount = 0;
        m_triggerMng->crearTrigger();
        stEditAreaManager()->eraseAll();
    }
    for (i = 0; i < m_seCount; i++) {
        m_snd[i].stopSE(m_seHandle[i], 0);
    }
    m_seCount = 0;
}

// The block and sound cleanup of the destructor (an inline copy, so its locals get their own registers).
static inline void deleteEditBlocks(stEdit* st) {
    u32 count = st->m_blockCount;
    stEditBlock* block;
    int i;
    if (count != 0) {
        st->releaseFallBlocks();
        st->releaseLinkData();
        block = st->m_blocks;
        for (i = 0; i < count; i++, block++) {
            st->deleteBlock(block);
        }
        st->m_blockCount = 0;
        st->m_triggerMng->crearTrigger();
        stEditAreaManager()->eraseAll();
    }
    for (i = 0; i < st->m_seCount; i++) {
        st->m_snd[i].stopSE(st->m_seHandle[i], 0);
    }
}

stEdit::~stEdit() {
    deleteEditBlocks(this);
    m_seCount = 0;
    releaseItemPos();
    releaseFallBlocks();
    releaseLinkData();
    releaseArchive();
}

bool stEdit::loading() {
    return true;
}

void stEdit::createObj() {
    stEditSaveData* save = reinterpret_cast<stEditSaveData*>(g_GameGlobal->m_stageEditData);
    int size;
    int theme;
    theme = save->m_theme;
    size = save->m_size;
    m_theme = theme;
    m_size = size;
    m_bgmId = save->m_bgm;
    // The camera of the two bigger themes looks from a different angle.
    switch (theme) {
    case 0: {
        CameraController* camera = CameraController::getInstance();
        reinterpret_cast<u8*>(camera)[0x44] |= 2;
        *reinterpret_cast<float*>(reinterpret_cast<u8*>(camera) + 0x190) = 1.0471976f;
        break;
    }
    case 1: {
        CameraController* camera = CameraController::getInstance();
        reinterpret_cast<u8*>(camera)[0x44] |= 2;
        *reinterpret_cast<float*>(reinterpret_cast<u8*>(camera) + 0x190) = 1.2217306f;
        break;
    }
    }
    int base = theme * 1000;
    Ground* background = grMadein::create((short)(base + 1), "", "Bg", Heaps::StageInstance);
    addGround(background);
    background->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    background->setDontMoveGround();
    static_cast<grMadein*>(background)->initializeEntity();
    testStageParamInit(m_fileData, base + size + 900);
    initCameraParam();
    void* posData = m_fileData->getData(Data_Type_Model, base + size + 5, 0xFFFE);
    if (posData) {
        nw4r::g3d::ResFile posFile(posData);
        createStagePositions(&posFile);
    } else {
        createStagePositions();
    }
    createWind2ndOnly();
    registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, theme, 0xFFFE)), 0);
    loadStageAttrParam(m_fileData, base + 0x387);
    initPosPokeTrainer(4, 0);
    grGimmick* pokeBase = static_cast<grGimmick*>(grMadein::create((short)(base + 2), "", "PokeTrainerBase", Heaps::StageInstance));
    m_pokeTrainerBase = pokeBase;
    if (pokeBase != NULL) {
        addGround(pokeBase);
        pokeBase->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        pokeBase->setDontMoveGround();
        static_cast<grMadein*>(static_cast<Ground*>(pokeBase))->initializeEntity();
        grCollData* collData = new (Heaps::StageResource) grCollData;
        testCollDataInit(m_fileData, collData, 9999);
        grCollision* collision = grCollision::createHeap(this, collData, pokeBase, 1, Heaps::StageInstance);
        m_pokeTrainerBaseColl = collision;
        setCollision(collision);
        collision->setVLinkClearStatus(false);
        collision->setVLinkUpdateStatus(false);
        collision->removeLink();
        collision->setDisable();
        delete collData;
    }
    // Damage 15, vector 90, reaction 70 / 80 / 50, cut-up attribute, air and ground, 100 serial hit frames, medium
    // sound level, cut-up sound, power 15, index 1, any team.
    grGimmickDamageFloor damageFloor = {
        {15.0f, Vec3f(0.0f, 0.0f, 0.0f), 0.0f, 90, 70, 80, 50, {0, 0, 0, 0}, soCollisionAttackData::Attribute_Cutup,
         false, false, true, true, 0.0f, 0.0f, 0.0f, 100, soCollisionAttackData::Sound_Level_Medium,
         soCollisionAttackData::Sound_Attribute_Cutup, false, soCollision::Shape_Sphere, {0, 0}, {{0, 0}}, 0, 15},
        {0, 0, 0, 0},
        1,
        -1};
    setStageAttackData(&damageFloor, 0);
    loadStageEditData();
}

// (The level grid is made of cells of 20 units.)
static u16 sCategoryModelBase[4] = {0, 400, 700, 900};

// Width and height in cells of the three sizes of the grid.
static u8 sGridSize[4][2] = {{10, 8}, {14, 11}, {18, 14}, {0, 0}};

// HYPOTHESIS: an inline setter of a position (the original reloads the array once for each point).
static inline void stEditSetPos(Vec3f& point, float x, float y, float z) {
    point.m_x = x;
    point.m_y = y;
    point.m_z = z;
}

void stEdit::setPokeTrainerBasePos(Vec3f* pos) {
    if (m_pokeTrainerBase != NULL) {
        m_pokeTrainerBase->setPos(pos);
        m_pokeTrainerBase->updateG3dProcCalcWorldForce();
    }
    if (m_pokeTrainerPos != NULL) {
        float left = pos->m_x - 15.0f;
        float z = 10.0f + pos->m_z;
        float y = pos->m_y;
        float right = 15.0f + pos->m_x;
        stEditSetPos(m_pokeTrainerPos[0], left, y, z);
        stEditSetPos(m_pokeTrainerPos[1], right, y, z);
        z += -6.6666665f;
        stEditSetPos(m_pokeTrainerPos[2], left, y, z);
        stEditSetPos(m_pokeTrainerPos[3], right, y, z);
        z += -6.6666665f;
        stEditSetPos(m_pokeTrainerPos[4], left, y, z);
        stEditSetPos(m_pokeTrainerPos[5], right, y, z);
        z += -6.6666665f;
        stEditSetPos(m_pokeTrainerPos[6], left, y, z);
        stEditSetPos(m_pokeTrainerPos[7], right, y, z);
    }
}

// The properties of the model and the collision of a block of the given category (0 plain, 1 conveyor, 3 gimmick)
// and type. HYPOTHESIS: flag meanings (0xF kind: 0 normal, 1 conveyor, 2 ladder, 3 spring; 0x10 no collision; 0x20 the
// block moves; 0x80 may be hung from; 0x400 falls when stepped on; 0x800 sunk into the background; 0x1000 animated)
u32 stEdit::getModeFlag(u32 category, u32 type) {
    u32 flags;
    if (category == 1) {
        flags = 0x10;
    } else if (category == 3 && type == 9) {
        flags = 0x10;
    } else {
        flags = 0;
    }
    if (category == 0 && type == 5) {
        flags |= 0x80;
    }
    if (category == 1) {
        flags |= 0x800;
    }
    if (category == 3) {
        switch (type) {
        case 1:
        case 2:
            return flags | 0x1020;
        case 3:
            return flags | 0x20;
        case 4:
            return flags | 3;
        case 6:
            return flags | 0x420;
        case 7:
            return flags | 0x21;
        case 8:
            return flags | 0x40;
        case 9:
            flags |= 2;
            break;
        default:
            break;
        }
    }
    return flags;
}

// The offsets (dx, dy) of the cells next to the left edge of a block (the right edge mirrors them) and the sides of
// the neighbour that have to be solid for a ledge to hang from.
static const int sLedgeOffset[4][2] = {{0, -1}, {-1, -1}, {-1, 0}, {-1, 1}};
static const u32 sLedgeSides[8] = {4, 8, 0xA, 0xA, 8, 4, 5, 5};

u32 stEdit::getModeFlag_NoHang(u32 flags, u32* block, u32* mask, u32 width, u32 height) {
    u32 desc = *block;
    u32 blockWidth = (desc >> 21) & 7;
    u32 blockHeight = (desc >> 18) & 7;
    u32 top = stEditBlockRow(desc);
    int left = stEditBlockCol(desc) - (int)blockWidth / 2;
    top = top - (int)blockHeight / 2;
    u32 neighbour;
    for (int i = 0; i < 4; i++) {
        u32 x = left + sLedgeOffset[i][0];
        u32 y = top + sLedgeOffset[i][1];
        if (stEditCell(mask, x, y, width, height) == 1) {
            if (getBlockAt(x, y, &neighbour)) {
                if (sLedgeSides[i] == (sLedgeSides[i] & stEditHangSides(neighbour, x, y))) {
                    continue;
                }
            }
            flags |= 0x100;
            break;
        }
    }
    u32 right = left + blockWidth;
    for (int i = 0; i < 4; i++) {
        u32 x = (right - 1) - sLedgeOffset[i][0];
        u32 y = top + sLedgeOffset[i][1];
        if (stEditCell(mask, x, y, width, height) == 1) {
            if (getBlockAt(x, y, &neighbour)) {
                if (sLedgeSides[4 + i] == (sLedgeSides[4 + i] & stEditHangSides(neighbour, x, y))) {
                    continue;
                }
            }
            flags |= 0x200;
            break;
        }
    }
    if ((flags & 0x100) == 0) {
        if (stEditCell(m_ladderMask, left - 1, top, width, height) == 1) {
            flags |= 0x100;
        }
    }
    if ((flags & 0x200) == 0) {
        if (stEditCell(m_ladderMask, right, top, width, height) == 1) {
            flags |= 0x200;
        }
    }
    return flags;
}

// Gimmick blocks whose collision is never linked to the blocks next to them.
static inline bool stEditIsUnlinkedGimmick(u32 desc) {
    if (((desc >> 10) & 3) == 3) {
        switch ((int)((desc >> 6) & 0xF)) {
        case 1:
        case 2:
        case 3:
        case 6:
            return true;
        }
    }
    return false;
}

// BYTES: auto_inline off; makeBlockMasks calls getModeFlag_DisableLink (the compiler would otherwise inline it).
#pragma auto_inline off
u32 stEdit::getModeFlag_DisableLink(u32 flags, u32* block, u32* mask, u32 width, u32 height) {
    if (stEditIsUnlinkedGimmick(*block)) {
        return flags | 0x2000;
    }
    u32 desc = *block;
    u32 blockWidth = (desc >> 21) & 7;
    u32 blockHeight = (desc >> 18) & 7;
    u32 col = stEditBlockCol(desc);
    u32 row = stEditBlockRow(desc);
    int left = col - (int)blockWidth / 2;
    int top = row - (int)blockHeight / 2;
    if (stEditCell(mask, left - 1, top, width, height) == 1 ||
        stEditCell(mask, left + blockWidth, top, width, height) == 1) {
        flags |= 0x4000;
    }
    return flags;
}
#pragma auto_inline reset

u32 stEdit::getModeFlag_TypeLadder(u32 flags, u32 cell, u32* ladderMask, u32* ledgeMask, u32 width, u32 height) {
    u32 y = cell / 18;
    u32 x = cell % 18;
    u32 bit = 1 << x;
    u32 column = bit & ladderMask[y];
    if (y != 0) {
        column = column & ~ladderMask[y - 1];
    }
    u32 length;
    if (column == 0) {
        length = 0;
    } else {
        length = 1;
        for (int row = y + 1; row < (int)height; row++) {
            if ((column & ladderMask[row]) == 0) {
                break;
            }
            length++;
        }
    }
    if (length == 0) {
        return flags & 0xFFFFFFF0;
    }
    u32 packed = (length & 0x1F) << 16;
    u32 result = flags | packed;
    if (stEditCell(ledgeMask, x, y - 1, width, height) == 1) {
        result |= 0x200000;
        u32 above;
        if (getBlockAt(x, y - 1, &above)) {
            bool unsafe = false;
            int kind = 0;
            u32 category = (above >> 10) & 3;
            u32 type = (above >> 6) & 0xF;
            u32 variant = (above >> 3) & 3;
            if (category == 2) {
                if (m_theme == 0) {
                    switch (type) {
                    case 3:
                        if (variant > 1) {
                            kind = 2;
                        }
                        break;
                    case 4:
                        kind = 4;
                        break;
                    case 5:
                        if (variant != 0) {
                            kind = 2;
                        }
                        break;
                    case 8:
                        if (variant == 0) {
                            kind = 4;
                        } else {
                            kind = 3;
                        }
                        break;
                    case 9:
                        kind = 2;
                        break;
                    case 10:
                        if (variant == 1) {
                            kind = 5;
                        } else if (variant == 2) {
                            kind = 6;
                        }
                        break;
                    }
                } else if (m_theme == 1) {
                    if (type == 5) {
                        kind = 4;
                    } else if (type < 5 && type == 1 && variant > 1) {
                        kind = 3;
                    }
                }
            } else if (category < 2) {
                if (category == 0) {
                    if (type < 4) {
                        kind = 4;
                    }
                } else {
                    kind = 4;
                }
            } else if (category < 4 && type < 4) {
                kind = 4;
            }
            if (((above >> 5) & 1) == 1) {
                if (kind == 1) {
                    kind = 2;
                } else if (kind == 2) {
                    kind = 1;
                } else if (kind == 6) {
                    kind = 7;
                } else if (kind == 7) {
                    kind = 6;
                }
            }
            switch (kind) {
            case 1:
                if (stEditCell(ledgeMask, x + 1, y - 1, width, height) != 1) {
                    unsafe = true;
                }
                break;
            case 2:
                if (stEditCell(ledgeMask, x - 1, y - 1, width, height) != 1) {
                    unsafe = true;
                }
                break;
            case 3:
                if (stEditCell(ledgeMask, x + 1, y - 1, width, height) == 1) {
                    if (stEditCell(ledgeMask, x - 1, y - 1, width, height) == 1) {
                        break;
                    }
                }
                unsafe = true;
                break;
            case 4:
                unsafe = true;
                break;
            case 5:
                if (stEditCell(ledgeMask, x + 1, y - 1, width, height) == 1) {
                    if (stEditCell(ledgeMask, x - 1, y - 1, width, height) == 1) {
                        unsafe = true;
                    }
                }
                break;
            case 6:
                if (stEditCell(ledgeMask, x - 2, y - 1, width, height) == 1) {
                    if (stEditCell(ledgeMask, x - 1, y - 1, width, height) == 1) {
                        if (stEditCell(ledgeMask, x + 1, y - 1, width, height) == 1) {
                            break;
                        }
                    }
                }
                unsafe = true;
                break;
            case 7:
                if (stEditCell(ledgeMask, x - 1, y - 1, width, height) == 1) {
                    if (stEditCell(ledgeMask, x + 1, y - 1, width, height) == 1) {
                        if (stEditCell(ledgeMask, x + 2, y - 1, width, height) == 1) {
                            break;
                        }
                    }
                }
                unsafe = true;
                break;
            }
            if (unsafe) {
                result = (flags & 0xFFDFFFFF) | packed;
            }
        }
    }
    if (stEditCell(ledgeMask, x, y + length, width, height) == 1) {
        result |= 0x400000;
    }
    return result;
}

void stEdit::makeBlockMasks(u32 count, u32* blocks) {
    for (int i = 0; i < 14; i++) {
        m_fillMask[i] = 0;
    }
    for (int i = 0; i < 14; i++) {
        m_ledgeMask[i] = 0;
    }
    for (int i = 0; i < 14; i++) {
        m_ladderMask[i] = 0;
    }
    for (int i = 0; i < 14; i++) {
        m_edgeMask[i] = 0;
    }
    for (int i = 0; i < 14; i++) {
        m_linkMask[i] = 0;
    }
    int fallCount = 0;
    int count3 = 0;
    int count7 = 0;
    int linkA = 0;
    int linkB = 0;
    int minX = 0xFF;
    int minY = 0xFF;
    int maxX = 0;
    int maxY = 0;
    memset(m_cellBlock, 0xFF, 0xFC);
    for (u32 i = 0; i < count; i++) {
        u32 desc = blocks[i];
        u32 blockWidth = (desc >> 21) & 7;
        u32 blockHeight = (desc >> 18) & 7;
        u32 col = stEditBlockCol(desc);
        u32 row = stEditBlockRow(desc);
        int x0 = col - ((int)blockWidth >> 1);
        int y0 = row - ((int)blockHeight >> 1);
        int x1 = x0 + blockWidth - 1;
        int y1 = y0 + blockHeight - 1;
        if (x0 < minX) {
            minX = x0;
        }
        if (y0 < minY) {
            minY = y0;
        }
        if (maxX < x1) {
            maxX = x1;
        }
        if (maxY < y1) {
            maxY = y1;
        }
        m_blocks[i].m_desc = desc;
        for (int dx = 0; dx < (int)blockWidth; dx++) {
            for (int dy = 0; dy < (int)blockHeight; dy++) {
                if ((u32)(x0 + dx) < m_height || (u32)(y0 + dy) < m_width) {
                    m_cellBlock[x0 + dx][y0 + dy] = i;
                }
            }
        }
        u32 rowMask = ((1 << blockWidth) - 1) << x0;
        for (u32 r = 0; r < blockHeight; r++) {
            m_fillMask[y0 + r] |= rowMask;
        }
        u32 category = (desc >> 10) & 3;
        u32 type = (desc >> 6) & 0xF;
        bool solid;
        if (category == 2) {
            solid = true;
        } else if (category < 2) {
            solid = category == 0;
        } else if (category < 4 && type - 4 < 5) {
            solid = true;
        } else {
            solid = false;
        }
        if (solid) {
            m_edgeMask[y0] |= rowMask;
        }
        bool link;
        if (category == 3) {
            if (type != 6 && (type > 5 || type > 3 || type == 0)) {
                link = false;
            } else {
                link = true;
            }
        } else {
            link = false;
        }
        if (link) {
            int yoff;
            int extra;
            if (type == 2) {
                yoff = -1;
                extra = 1;
            } else if (type < 2) {
                if (type == 0) {
                    yoff = 0;
                    extra = 0;
                } else {
                    yoff = 0;
                    extra = 1;
                }
            } else if (type != 6) {
                yoff = 0;
                extra = 0;
            } else {
                yoff = -1;
                extra = 2;
            }
            u32 rows = blockHeight + extra;
            for (u32 r = 0; r < rows; r++) {
                m_linkMask[y0 + yoff + r] |= rowMask;
            }
            linkA++;
        }
        bool ledge;
        if (category == 2) {
            ledge = true;
        } else if (category < 2) {
            ledge = category == 0;
        } else if (category > 3 || (type != 1 && type != 2 && type != 3 && type != 9)) {
            ledge = true;
        } else {
            ledge = false;
        }
        if (ledge) {
            for (u32 r = 0; r < blockHeight; r++) {
                m_ledgeMask[y0 + r] |= rowMask;
            }
        }
        if (category == 3) {
            if (type == 7) {
                count7++;
            } else if (type < 7) {
                if (type == 3) {
                    count3++;
                } else if (type > 2 && type > 5) {
                    fallCount++;
                }
            } else if (type == 9) {
                m_ladderMask[row] |= 1 << col;
            }
        }
    }
    for (u32 i = 0; i < count; i++) {
        u32 desc = blocks[i];
        if ((getModeFlag_DisableLink(0, &desc, m_linkMask, m_width, m_height) & 0x4000) != 0) {
            linkB++;
        }
    }
    m_fallBlockTotal = fallCount;
    m_count3 = count3;
    m_count7 = count7;
    m_linkCountA = linkA;
    m_linkCountB = linkB;
    int spots = 0;
    u32 prev1 = 0;
    u32 prev2 = 0;
    for (int r = 0; r < (int)m_height; r++) {
        u32 prev = prev1;
        if (m_edgeMask[r] != 0) {
            u32 m = m_edgeMask[r] & ~(prev2 | prev);
            m_edgeMask[r] = m;
            if (m != 0) {
                spots += stEditPopCount(m ^ (m & (m << 1)));
            }
        }
        prev1 = m_ledgeMask[r];
        prev2 = prev;
    }
    m_emptyCount = spots;
    m_minX = minX;
    m_minY = minY;
    m_maxX = maxX;
    m_maxY = maxY;
}

grCollision* stEdit::createCollisionEdit(gfArchive* archive, u32 flags, u32 index, Ground* ground,
                                         u32 disabledSides) {
    grCollision* collision;
    if (archive == NULL) {
        return NULL;
    }
    grCollData* data = new (Heaps::StageResource) grCollData;
    if (data == NULL) {
        return NULL;
    }
    testCollDataInit(archive, data, index);
    collision = grCollision::createHeap(this, data, ground, 1, Heaps::StageInstance);
    setCollision(collision);
    delete data;
    if (collision != NULL && (flags & 0x380) != 0) {
        grCollisionJoint* joint = collision->getJoint(0);
        if (joint != NULL) {
            u16 hidden = 0;
            if ((flags & 0x100) != 0) {
                hidden = 0x2000;
            }
            if ((flags & 0x200) != 0) {
                hidden |= 0x4000;
            }
            if (hidden != 0) {
                joint->m_0x52 = hidden;
                u16 lines = joint->m_lineLen;
                for (u32 i = 0; i < lines; i++) {
                    grCollisionLine* line = joint->getLine(i);
                    if (line != NULL) {
                        if (((hidden & 0x2000) != 0 && line->m_isRight) || ((hidden & 0x4000) != 0 && line->m_isLeft)) {
                            line->m_noAttach = false;
                        }
                    }
                }
            }
        }
    }
    if (disabledSides != 0) {
        stEditSideMask mask;
        mask.m_value = 0;
        if ((disabledSides & 1) != 0) {
            mask.m_bits.m_isUnder = 1;
        }
        if ((disabledSides & 2) != 0) {
            mask.m_bits.m_isUpper = 1;
        }
        if ((disabledSides & 4) != 0) {
            mask.m_bits.m_isRight = 1;
        }
        if ((disabledSides & 8) != 0) {
            mask.m_bits.m_isLeft = 1;
        }
        u16 sides = mask.m_value;
        u16 lines = collision->m_lineLen;
        for (u32 i = 0; i < lines; i++) {
            grCollisionLine* line = fn_80111B60(collision, i);
            if ((line->m_unkE & sides) != 0) {
                line->m_unkE = 0;
            }
        }
    }
    if (collision != NULL && (flags & 0x400) != 0) {
        u16 lines = collision->m_lineLen;
        for (u32 i = 0; i < lines; i++) {
            grCollisionLine* line = fn_80111B60(collision, i);
            line->m_isEdit = true;
        }
    }
    return collision;
}

u32 stEdit::checkCollisionDisableLine(u32* block) {
    u32 desc = *block;
    u32 sides = stEditSolidSides(desc);
    if (sides == 0) {
        return 0;
    }
    desc = *block;
    u32 blockWidth = (desc >> 21) & 7;
    u32 blockHeight = (desc >> 18) & 7;
    u32 row = stEditBlockRow(desc);
    u32 left = stEditBlockCol(desc) - (int)blockWidth / 2;
    row = row - (int)blockHeight / 2;
    u32 result = 0;
    for (int side = 0; side < 4; side++) {
        u32 bit = 1 << side;
        if ((sides & bit) != 0) {
            u32 x;
            u32 y;
            int stepX;
            int stepY;
            u32 count;
            switch (side) {
            case 0:
                stepX = 1;
                stepY = 0;
                count = blockWidth;
                y = row - 1;
                x = left;
                break;
            case 1:
                stepX = 1;
                stepY = 0;
                count = blockWidth;
                y = row + blockHeight;
                x = left;
                break;
            case 2:
                x = left - 1;
                stepX = 0;
                stepY = 1;
                count = blockHeight;
                y = row;
                break;
            case 3:
                stepX = 0;
                stepY = 1;
                count = blockHeight;
                y = row;
                x = left + blockWidth;
                break;
            }
            u32 opposite = bit >> 1;
            if ((bit & 5) != 0) {
                opposite = bit << 1;
            }
            u32 matched = 0;
            for (u32 n = count; (int)n > 0; n--) {
                u32 neighbour;
                if (!getBlockAt(x, y, &neighbour)) {
                    break;
                }
                if ((stEditSolidSides(neighbour) & opposite) == 0) {
                    break;
                }
                x += stepX;
                y += stepY;
                matched++;
            }
            if (matched == count) {
                result |= bit;
            }
        }
    }
    return result;
}

// Positions of the items: one per free run of cells on the top of the blocks (two points, the ends of the run), and
// the place for the Pokemon Trainer's base and the restart point.
void stEdit::setItemPosition() {
    releaseItemPos();
    u32 spots = m_emptyCount;
    float originX = (float)sGridSize[m_size][0] * -10.0f;
    float originY = (float)sGridSize[m_size][1] * 10.0f;
    if (spots != 0) {
        releaseItemPos();
        if ((spots & 0xFF) != 0) {
            u32 bytes = (spots & 0xFF) * 0x18;
            m_itemPos = static_cast<Vec3f*>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
            m_itemPosCount = spots;
            memset(m_itemPos, 0, bytes);
        }
        int pointIndex = 0;
        int byteOffset = 0;
        for (int r = 0; r < (int)m_height; r++) {
            u32 bits = m_edgeMask[r];
            if (bits != 0) {
                int pos = 0;
                while (bits != 0) {
                    int start = pos;
                    int at = pos;
                    for (; at < 32 && bits != 0 && (bits & 1) == 0; bits >>= 1) {
                        start++;
                        at++;
                    }
                    int length = 0;
                    for (; at < 32 && bits != 0 && (bits & 1) != 0; bits >>= 1) {
                        at++;
                        length++;
                    }
                    Vec3f point;
                    Vec3f* spot = reinterpret_cast<Vec3f*>(reinterpret_cast<u8*>(m_itemPos) + byteOffset);
                    byteOffset += 0x18;
                    point.m_x = (originX - 5.0f) + (float)(start * 2 + 1) * 10.0f;
                    point.m_y = originY + (float)((r - 2) * 2 + 1) * -10.0f;
                    point.m_z = 0.0f;
                    spot[0] = point;
                    point.m_x = point.m_x + (float)(length * 2 - 1) * 10.0f;
                    m_itemPos[pointIndex * 2 + 1] = point;
                    pointIndex++;
                    pos = at;
                }
            }
        }
    }
    u32 free[14];
    u32 map[14];
    int freeCount;
    u32 minX = m_minX;
    u32 minY = m_minY;
    u32 maxX = m_maxX;
    u32 maxY = m_maxY;
    int centerX = (int)(minX + maxX) >> 1;
    int centerY = (int)(minY + maxY) >> 1;
    Vec3f basePos;
    basePos.m_x = originX + (float)(((minX + maxX) & 0xFFFFFFFE) + 1) * 10.0f;
    basePos.m_y = (originY - 10.0f) + (float)((int)(minY - 1) * 2 + 1) * -10.0f;
    u32 height = m_height;
    u32 width = m_width;
    for (u32 r = 0; r < height; r++) {
        u32 v = m_fillMask[r];
        free[r] = (v >> 2) | (v >> 1) | v | (v << 1) | (v << 2);
    }
    for (u32 r = 0; r < height; r++) {
        u32 v = 0;
        if (r < height) {
            v = free[r];
        }
        if (r + 1 < height) {
            v = v | free[r + 1];
        }
        map[r] = v;
    }
    u32 all = (1 << width) - 1;
    freeCount = 0;
    for (u32 r = 0; r < height; r++) {
        map[r] = ~map[r] & all;
        freeCount += stEditPopCount(map[r]);
    }
    if (freeCount == 0) {
        for (u32 r = 0; r < height; r++) {
            u32 v = m_fillMask[r];
            free[r] = (v >> 1) | v | (v << 1);
        }
        for (u32 r = 0; r < height; r++) {
            u32 v = 0;
            if (r < height) {
                v = free[r];
            }
            if (r + 1 < height) {
                v = v | free[r + 1];
            }
            map[r] = v;
        }
        freeCount = 0;
        for (u32 r = 0; r < height; r++) {
            map[r] = ~map[r] & all;
            freeCount += stEditPopCount(map[r]);
        }
    }
    if (freeCount > 0) {
        bool found = false;
        u32 foundX = 0;
        u32 foundY = 0;
        int span = width * 2 + 1;
        int reach = 1;
        for (int y = centerY; y >= 0 && !found; y--) {
            int n = reach;
            if (span < reach) {
                n = span;
            }
            for (int k = 0; k < n; k++) {
                int dx;
                if ((k & 1) == 0) {
                    dx = -(k / 2);
                } else {
                    dx = (k + 1) / 2;
                }
                u32 x = centerX + dx;
                if ((int)x >= 0 && (int)x < (int)width) {
                    if (stEditCell(map, x, y, width, height) == 1) {
                        found = true;
                        foundX = x;
                        foundY = y;
                        break;
                    }
                }
            }
            reach += 4;
        }
        if (!found) {
            u32 left = centerX - 1;
            if ((int)width <= (int)left) {
                left = width - 1;
            }
            int grow = 0;
            u32 right = centerX;
            for (; (right = right + 1, (int)right <= (int)(width - 1) && -1 < (int)left) && !found; left--) {
                int hi = centerY + grow / 2;
                u32 lo = centerY - grow / 2;
                for (; (int)lo <= hi; lo++) {
                    if (stEditCell(map, right, lo, width, height) == 1) {
                        found = true;
                        foundX = right;
                        foundY = lo;
                        break;
                    }
                    if (stEditCell(map, left, lo, width, height) == 1) {
                        found = true;
                        foundX = left;
                        foundY = lo;
                        break;
                    }
                }
                grow++;
            }
        }
        if (!found) {
            int reachDown = 1;
            for (u32 y = centerY + 1; (int)y <= (int)(height - 1) && !found; y++) {
                int n = reachDown;
                if (span < reachDown) {
                    n = span;
                }
                for (int k = 0; k < n; k++) {
                    int dx;
                    if ((k & 1) == 0) {
                        dx = -(k / 2);
                    } else {
                        dx = (k + 1) / 2;
                    }
                    u32 x = centerX + dx;
                    if ((int)x >= 0 && (int)x < (int)width) {
                        if (stEditCell(map, x, y, width, height) == 1) {
                            found = true;
                            foundX = x;
                            foundY = y;
                            break;
                        }
                    }
                }
                reachDown += 4;
            }
        }
        if (found) {
            basePos.m_x = originX + (float)(foundX * 2 + 1) * 10.0f;
            basePos.m_y = (originY - 10.0f) + (float)(foundY * 2 + 1) * -10.0f;
        }
    }
    basePos.m_z = -100.0f;
    m_pokeTrainerBasePos = basePos;
    setPokeTrainerBasePos(&basePos);
    int restartRow = (int)m_minY - 2;
    if (restartRow < -1) {
        restartRow = -1;
    }
    m_restartPos.m_z = 0.0f;
    m_restartPos.m_x = originX + (float)((((int)m_minX + (int)m_maxX) >> 1) * 2 + 1) * 10.0f;
    m_restartPos.m_y = originY + (float)(restartRow * 2 + 1) * -10.0f;
}

void stEdit::createStageBlocks(u32 count, u32* blocks) {
    if (count == 0 || blocks == NULL) {
        return;
    }
    if (m_blockCount != 0) {
        releaseFallBlocks();
        releaseLinkData();
        for (u32 i = 0; i < m_blockCount; i++) {
            deleteBlock(&m_blocks[i]);
        }
        m_blockCount = 0;
        m_triggerMng->crearTrigger();
        stEditAreaManager()->eraseAll();
    }
    for (int i = 0; i < m_seCount; i++) {
        m_snd[i].stopSE(m_seHandle[i], 0);
    }
    m_blockCount = count;
    m_seCount = 0;
    makeBlockMasks(count, blocks);
    u32 fallCount = m_fallBlockTotal;
    releaseFallBlocks();
    if ((fallCount & 0xFF) != 0) {
        u32 bytes = (fallCount & 0xFF) * 0x24;
        m_fallBlocks = static_cast<stEditFallBlock*>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
        m_fallBlockCount = fallCount;
        memset(m_fallBlocks, 0, bytes);
    }
    createMoveController(m_linkCountA & 0xFF, m_linkCountB & 0xFF);
    float originX = (float)sGridSize[m_size][0] * -10.0f;
    float originY = (float)sGridSize[m_size][1] * 10.0f;
    stEditBlock* record = m_blocks;
    stEditFallBlock* fall = m_fallBlocks;
    grCollision** collA = m_linkCollA;
    grCollision** collB = m_linkCollB;
    u32* maskA = m_linkMaskA;
    u32* maskB = m_linkMaskB;
    int theme = m_theme;
    for (u32 i = 0; i < count; i++) {
        u32 desc = *blocks;
        u32 flags = getModeFlag((desc >> 10) & 3, (desc >> 6) & 0xF);
        u32 copy = desc;
        flags = getModeFlag_DisableLink(flags, &copy, m_linkMask, m_width, m_height);
        if ((flags & 0x80) != 0) {
            u32 copy2 = desc;
            flags = getModeFlag_NoHang(flags, &copy2, m_ledgeMask, m_width, m_height);
        }
        if ((flags & 0xF) == 2) {
            flags = getModeFlag_TypeLadder(flags, desc >> 24, m_ladderMask, m_ledgeMask, m_width, m_height);
        }
        u32 row = (desc >> 24) / 18;
        if ((((desc & 7) == 2) || ((desc & 7) == 5)) && ((desc >> 18) & 1) == 0) {
            row++;
        }
        u32 category = (desc >> 10) & 3;
        u32 widthBits = (desc >> 18) & 7;
        u32 heightBits = (desc >> 12) & 7;
        Vec3f pos;
        Vec3f scale;
        pos.m_x = originX + 10.0f * (float)(int)(((desc >> 21) & 1) + ((desc >> 24) % 18) * 2);
        pos.m_y = originY + -10.0f * (float)(int)(((desc >> 18) & 1) + row * 2);
        scale.m_x = (float)((desc >> 21) & 7) / (float)((desc >> 15) & 7);
        pos.m_z = 0.0f;
        scale.m_z = 1.0f;
        scale.m_y = (float)widthBits / (float)heightBits;
        int themePart = theme;
        if (category == 3) {
            themePart = 0;
        }
        u16 base = sCategoryModelBase[category];
        u32 kind = flags & 0xF;
        record->m_flags = flags;
        int mdlIndex = ((desc >> 5) & 1) + ((desc >> 6) & 0xF) * 10 + themePart * 1000 + base;
        bool created;
        if (kind == 2) {
            created = createLadderBlock(record, flags, mdlIndex, &pos, &scale);
        } else if (kind < 2) {
            if (kind == 0) {
                created = createNormalBlock(record, flags, mdlIndex, &pos, &scale);
            } else {
                created = createBeltconvBlock(record, flags, mdlIndex, &pos, &scale);
            }
        } else if (kind < 4) {
            created = createSpringBlock(record, flags, mdlIndex, &pos, &scale);
        } else {
            created = false;
        }
        if (created) {
            if (fall != NULL && (flags & 0x400) != 0) {
                fall->m_ground = record->m_ground;
                fall->m_collision = record->m_collision;
                fall->m_state = 1;
                fall->m_origin = pos;
                fall++;
            }
            if ((flags & 0x2000) == 0) {
                if ((flags & 0x4000) != 0 && collB != NULL && maskB != NULL) {
                    u32 w = (desc >> 21) & 7;
                    u32 h = (desc >> 18) & 7;
                    *collB = record->m_collision;
                    collB++;
                    u32 r = stEditBlockRow(desc);
                    *maskB = (((1 << (w + 1)) - 1) << (stEditBlockCol(desc) - ((int)w >> 1)) & 0x3FFFF) |
                             (((1 << (h + 1)) - 1) << (r - ((int)h >> 1))) << 18;
                    maskB++;
                }
            } else if (collA != NULL && maskA != NULL) {
                u32 w = (desc >> 21) & 7;
                u32 h = (desc >> 18) & 7;
                *collA = record->m_collision;
                collA++;
                u32 r = stEditBlockRow(desc);
                *maskA = (((1 << (w + 1)) - 1) << (stEditBlockCol(desc) - ((int)w >> 1)) & 0x3FFFF) |
                         (((1 << (h + 1)) - 1) << (r - ((int)h >> 1))) << 18;
                maskA++;
            }
        }
        blocks++;
        record++;
    }
    m_linkDelay = 3;
}

void stEdit::deleteBlock(stEditBlock* block) {
    if (block->m_collision != NULL) {
        delete block->m_collision;
        block->m_collision = NULL;
    }
    Ground* ground = block->m_ground;
    if (ground != NULL) {
        grMadein* madein = dynamic_cast<grMadein*>(ground);
        if (madein != NULL) {
            madein->endEntity();
        }
        removeGround(ground);
        ground->preExit();
        ground->exit();
        block->m_ground = NULL;
    }
    if (block->m_trigger != NULL) {
        m_triggerMng->eraseObsTrigger(reinterpret_cast<stObsTriggerCB*>(block->m_trigger));
        block->m_trigger = NULL;
    }
    if (block->m_data != NULL) {
        gfHeapManager::free(block->m_data);
        block->m_data = NULL;
    }
    block->m_desc = 0;
}

bool stEdit::createNormalBlock(stEditBlock* block, u32 flags, int mdlIndex, Vec3f* pos, Vec3f* scale) {
    grMadein* ground = grMadein::create((short)mdlIndex, "", "stEdit_grMadein", Heaps::StageInstance);
    if (ground == NULL) {
        return false;
    }
    addGround(ground);
    ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    if ((flags & 0x20) == 0) {
        ground->setDontMoveGround();
    }
    ground->initializeEntity();
    ground->startEntityAutoLoop();
    if ((flags & 0x1000) != 0) {
        gfModelAnimation* animation = ground->m_modelAnims[0];
        if (animation != NULL) {
            u32 frames = animation->getFrameCount();
            if (frames >= 60) {
                // The blocks of a row start their loop one second apart.
                int cell = block->m_desc >> 24;
                int steps = frames / 60;
                animation->setFrame((cell % 18 + cell / 18) % steps * 60);
            }
        }
    }
    if ((flags & 0x800) != 0) {
        Vec3f behind = *pos;
        behind.m_z += -25.0f;
        ground->setPos(&behind);
    } else {
        ground->setPos(pos);
    }
    ground->setScale(scale);
    ground->updateG3dProcCalcWorldForce();
    grCollision* collision = NULL;
    if ((flags & 0x10) == 0) {
        u32 desc = block->m_desc;
        u32 sides = checkCollisionDisableLine(&desc);
        if (sides != 0xF) {
            collision = createCollisionEdit(m_fileData, flags, mdlIndex, ground, sides);
        }
    }
    block->m_ground = ground;
    block->m_collision = collision;
    return true;
}

bool stEdit::createBeltconvBlock(stEditBlock* block, u32 flags, int mdlIndex, Vec3f* pos, Vec3f* scale) {
    if (!createNormalBlock(block, flags, mdlIndex, pos, scale)) {
        return false;
    }
    grGimmickBeltConveyorData* data =
        static_cast<grGimmickBeltConveyorData*>(gfHeapManager::alloc(Heaps::StageResource, 0x40, 0x20));
    if (data != NULL) {
        block->m_data = data;
        memset(data, 0, 0x40);
        u32 desc = block->m_desc;
        u32 width = (desc >> 21) & 7;
        data->m_pos = *pos;
        data->m_speed = (float)width * 0.12f;
        data->m_isRight = (desc >> 5) & 1;
        data->m_areaData.m_offsetPos.m_x = 0.0f;
        data->m_areaData.m_offsetPos.m_y = 0.0f;
        data->m_areaData.m_range.m_x = (float)width * 20.0f;
        data->m_areaData.m_range.m_y = 10.0f;
        stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0xE, -1);
        stObsTriggerSquareBeltConveyorCB* callback = trigger->setBeltConveyorTrigger(data);
        block->m_trigger = callback;
        if ((m_flags & 4) == 0 && callback != NULL) {
            stEditSleepTrigger(callback, true);
        }
    }
    return true;
}

bool stEdit::createLadderBlock(stEditBlock* block, u32 flags, int mdlIndex, Vec3f* pos, Vec3f* scale) {
    grGimmickLadder* ladder = grGimmickLadder::create((short)mdlIndex, "stEdit_grGimmickLadder");
    if (ladder == NULL) {
        return false;
    }
    addGround(ladder);
    grGimmickLadderData* data =
        static_cast<grGimmickLadderData*>(gfHeapManager::alloc(Heaps::StageResource, 0x5C, 0x20));
    if (data != NULL) {
        memset(data, 0, 0x5C);
        float length = 20.0f * (float)((flags >> 16) & 0x1F);
        length -= 20.0f;
        data->m_mdlIndex = 0;
        data->m_49 = 0;
        data->m_restrictUpExit = (flags >> 21) & 1;
        data->m_51 = (flags >> 22) & 1;
        // MATCH-ONLY: the motion path model index is stored as an unsigned byte (0xFF, not -1)
        reinterpret_cast<u8*>(data)[6] = 0xFF;
        data->m_areaData.m_offsetPos.m_x = 0.0f;
        data->m_areaData.m_offsetPos.m_y = 0.5f * -length;
        data->m_areaData.m_range.m_x = 20.0f;
        data->m_areaData.m_range.m_y = length;
        strcpy(data->m_nodeName, "LadderBlock");
        stEditLadderView* view = reinterpret_cast<stEditLadderView*>(ladder);
        view->m_offset = Vec3f(0.0f, -length, 0.0f);
        ladder->setGimmickData(data);
    }
    ladder->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    ladder->setPos(pos);
    ladder->setScale(scale);
    ladder->updateG3dProcCalcWorldForce();
    block->m_ground = ladder;
    block->m_collision = NULL;
    block->m_data = data;
    return true;
}

bool stEdit::createSpringBlock(stEditBlock* block, u32 flags, int mdlIndex, Vec3f* pos, Vec3f* scale) {
    // MATCH-ONLY: name local and const spring pin the register assignment
    const char* name = "stEdit_grGimmickSpring";
    grGimmickEditSpring* const spring = new (Heaps::StageInstance) grGimmickEditSpring(name);
    if (spring != NULL) {
        spring->setMdlIndex((short)mdlIndex);
    }
    if (spring == NULL) {
        return false;
    }
    addGround(spring);
    grGimmickSpringData* data =
        static_cast<grGimmickSpringData*>(gfHeapManager::alloc(Heaps::StageResource, 0x50, 0x20));
    if (data != NULL) {
        memset(data, 0, 0x50);
        u32 desc = block->m_desc;
        u32 width = (desc >> 21) & 7;
        data->m_bounce = (float)((desc >> 3) & 3) * 0.6f + 3.5f;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(data) + 0x40) = 0xFFFFFFFF;
        *reinterpret_cast<int*>(reinterpret_cast<u8*>(data) + 0x44) = 0x1D9A;
        float scaleX;
        if (width != 0) {
            scaleX = 1.0f / (float)width;
        } else {
            scaleX = 1.0f;
        }
        data->m_mdlIndex = 2;
        // MATCH-ONLY: u8 store keeps the constant 0xFF instead of folding to -1
        *reinterpret_cast<u8*>(&data->m_motionPathData.m_mdlIndex) = 0xFF;
        data->m_areaData.m_offsetPos.m_x = 0.0f;
        data->m_areaData.m_offsetPos.m_y = (-3.0f + 2.0f * (1.0f / scaleX)) * scaleX;
        data->m_areaData.m_range.m_x = 14.0f;
        data->m_areaData.m_range.m_y = ((2.0f - 2.0f * (1.0f / scaleX)) + 11.0f) * scaleX;
        spring->setGimmickData(data);
    }
    spring->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
    spring->setCalcuCallbackRoot(5);
    spring->setPos(pos);
    spring->setScale(scale);
    spring->updateG3dProcCalcWorldForce();
    block->m_ground = spring;
    block->m_collision = createCollisionEdit(m_fileData, flags, mdlIndex, spring, 0);
    block->m_data = data;
    if ((m_flags & 4) == 0) {
        spring->disableArea();
    }
    return true;
}


extern u8 lbl_27_data_4B190[4][2];

void stEdit::setPlayerStartRestartPos(float (*pos)[2]) {
    u32 idx = 0;
    for (int i = 0; i < 4; i++) {
        float* p = pos[idx];
        idx = (idx + (3 - i)) & 3;
        Vec3f out;
        out.m_y = 20.0f * p[1] + -19.5f;
        out.m_x = 20.0f * p[0] + 10.0f;
        out.m_z = 0.0f;
        if (p[0] != p[0]) {
            out.m_x = 0.0f;
        }
        if (p[1] != p[1]) {
            out.m_y = 100.0f;
        }
        if ((u32)m_size == 1) {
            out.m_y += 10.0f;
        }
        m_startPos[i] = out;
    }
}

void stEdit::initStageBlocks() {
    memset(m_startPos, 0, 0x1A28);
    if (m_itemPos) {
        gfHeapManager::free(m_itemPos);
        m_itemPos = 0;
        m_itemPosCount = 0;
    }
    if (m_fallBlocks) {
        gfHeapManager::free(m_fallBlocks);
        m_fallBlocks = 0;
        m_fallBlockCount = 0;
    }
    if (m_linkCollA) {
        gfHeapManager::free(m_linkCollA);
        m_linkCollA = 0;
    }
    if (m_linkCollB) {
        gfHeapManager::free(m_linkCollB);
        m_linkCollB = 0;
    }
    if (m_linkMaskA) {
        gfHeapManager::free(m_linkMaskA);
        m_linkMaskA = 0;
    }
    if (m_linkMaskB) {
        gfHeapManager::free(m_linkMaskB);
        m_linkMaskB = 0;
    }
    m_width = lbl_27_data_4B190[m_size][0];
    m_height = lbl_27_data_4B190[m_size][1];
}

void stEdit::enableBg(bool enableTrainer) {
    if (!(m_flags & 1)) {
        static_cast<grMadein*>(getGround(0))->startEntityAutoLoop();
        m_flags |= 1;
    }
    if (enableTrainer && m_pokeTrainerBase && !(m_flags & 2)) {
        static_cast<grMadein*>(m_pokeTrainerBase)->startEntityAutoLoop();
        if (m_pokeTrainerBaseColl) {
            m_pokeTrainerBaseColl->setEnable();
        }
        m_flags |= 2;
    }
}

void stEdit::disableBg() {
    if (m_flags & 1) {
        static_cast<grMadein*>(getGround(0))->endEntity();
        m_flags &= ~1;
    }
    if (m_pokeTrainerBase && (m_flags & 2)) {
        static_cast<grMadein*>(m_pokeTrainerBase)->endEntity();
        m_flags &= ~2;
    }
}

void stEdit::setScene(int scene) {
    nw4r::g3d::ResFileData* data = static_cast<nw4r::g3d::ResFileData*>(
        m_fileData->getData(Data_Type_Scene, scene, 0xFFFE));
    registScnAnim(data, 0);
}

float stEdit::getCameraParamDistanceMax() {
    if (m_cameraParam1 == NULL) {
        return 0.0f;
    } else {
        return m_cameraParam1->m_horizontalRotationFactor;
    }
}

void stEdit::update(float deltaFrame) {
    u8 fallCount = m_fallBlockCount;
    if (fallCount != 0 && m_fallBlocks != NULL) {
        for (u32 i = 0; i < fallCount; i++) {
            ctrlFallBlock(deltaFrame, &m_fallBlocks[i]);
        }
    }
    if (m_linkDelay > 0) {
        m_linkDelay--;
        if (m_linkDelay == 0) {
            int count = m_blockCount;
            stEditBlock* block = m_blocks;
            grCollision* collision;
            int i;
            for (i = 0; i < count; i++, block++) {
                collision = block->m_collision;
                if (collision != NULL) {
                    collision->setVLinkClearStatus(false);
                    collision->setVLinkUpdateStatus(false);
                }
            }
        }
    } else {
        grCollision** firstColl;
        u32* pMask;
        grCollision** qColl;
        u32* qMask;
        u32 countA;
        u32 countB;
        grCollision** collA = m_linkCollA;
        countA = m_linkCountA;
        countB = m_linkCountB;
        grCollision** collB = m_linkCollB;
        u32* maskA = m_linkMaskA;
        u32* maskB = m_linkMaskB;
        if (collA == NULL || maskA == NULL) {
            countA = 0;
        }
        if (collB == NULL || maskB == NULL) {
            countB = 0;
        }
        if (countA != 0) {
            grCollision** pColl = collA;
            for (u32 i = 0; i < countA; i++) {
                if (*pColl != NULL) {
                    (*pColl)->setVLinkUpdateStatus(true);
                }
                pColl++;
            }
            firstColl = collA;
            pMask = maskA;
            for (u32 i = 0; i < countA; i++) {
                grCollision* first = *firstColl;
                if (first != NULL) {
                    u32 mask;
                    u32 j = i + 1;
                    mask = *pMask;
                    qColl = collA + j;
                    qMask = maskA + j;
                    for (; j < countA; j++) {
                        grCollision* second = *qColl;
                        if (second != NULL && first != second && (mask & *qMask & 0x3FFFF) != 0 &&
                            (mask & *qMask & 0xFFFC0000) != 0) {
                            first->removeLinkTarget(second);
                            second->removeLinkTarget(first);
                            fn_8011135C(first, second);
                            fn_8011135C(second, first);
                        }
                        qColl++;
                        qMask++;
                    }
                }
                firstColl++;
                pMask++;
            }
            for (u32 i = 0; i < countB; i++) {
                grCollision* first = *collB;
                if (first != NULL) {
                    first->setVLinkUpdateStatus(true);
                    u32 mask = *maskB;
                    qColl = collA;
                    qMask = maskA;
                    for (u32 j = 0; j < countA; j++) {
                        grCollision* second = *qColl;
                        if (second != NULL && (mask & *qMask & 0x3FFFF) != 0 && (mask & *qMask & 0xFFFC0000) != 0) {
                            first->removeLinkTarget(second);
                            second->removeLinkTarget(first);
                            fn_8011135C(first, second);
                            fn_8011135C(second, first);
                        }
                        qColl++;
                        qMask++;
                    }
                    first->setVLinkUpdateStatus(false);
                }
                collB++;
                maskB++;
            }
            for (u32 i = 0; i < countA; i++) {
                if (*collA != NULL) {
                    (*collA)->setVLinkUpdateStatus(false);
                }
                collA++;
            }
        }
    }
}

int stEdit::getBgmID() {
    return m_bgmId;
}

void stEdit::getFighterStartPos(Vec3f* startPos, int fighterIndex) {
    *startPos = m_startPos[fighterIndex];
}

void stEdit::getFighterReStartPos(Vec3f* startPos, int fighterIndex) {
    *startPos = m_restartPos;
}

void stEdit::getPokeTrainerStartPos(Vec3f* pos, u32 index) {
    Vec3f a = m_pokeTrainerPos[index * 2];
    Vec3f b = m_pokeTrainerPos[index * 2 + 1];
    float t = (float)index * 0.33333334f;
    *pos = (b - a) * t + a;
}

void stEdit::getRandItemPos(Vec3f* pos) {
    if (m_itemPosCount == 0) {
        pos->m_z = 0.0f;
        pos->m_y = 0.0f;
        pos->m_x = 0.0f;
    } else {
        float r = randf();
        int count = m_itemPosCount;
        Vec3f a;
        Vec3f b;
        getItemPos(&a, &b, (u8)(int)(count * r));
        float t = randf();
        Vec3fBlend(pos, &a, &b, t);
    }
}

void stEdit::getItemPos(Vec3f* pos, Vec3f* end, u32 index) {
    if (index >= m_itemPosCount) {
        return;
    }
    if (m_itemPos == NULL) {
        return;
    }
    Vec3f* spot = reinterpret_cast<Vec3f*>(reinterpret_cast<u8*>(m_itemPos) + index * 0x18);
    *pos = spot[0];
    *end = spot[1];
}

void stEdit::notifyEventInfoReady() {
    disableGimmickBlocks();
}

void stEdit::notifyEventInfoGo() {
    enableGimmickBlocks();
}

void stEdit::createMoveController(u32 countA, u32 countB) {
    if (m_linkCollA != NULL || m_linkCollB != NULL) {
        releaseLinkData();
    }
    if (countA != 0) {
        u32 bytes = (countA & 0xFF) << 2;
        m_linkCollA = static_cast<grCollision**>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
        if (m_linkCollA != NULL) {
            memset(m_linkCollA, 0, bytes);
        }
        m_linkMaskA = static_cast<u32*>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
        if (m_linkMaskA != NULL) {
            memset(m_linkMaskA, 0, bytes);
        }
    }
    if (countB != 0) {
        u32 bytes = (countB & 0xFF) << 2;
        m_linkCollB = static_cast<grCollision**>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
        if (m_linkCollB != NULL) {
            memset(m_linkCollB, 0, bytes);
        }
        m_linkMaskB = static_cast<u32*>(gfHeapManager::alloc(Heaps::StageInstance, bytes, 0x20));
        if (m_linkMaskB != NULL) {
            memset(m_linkMaskB, 0, bytes);
        }
    }
}

void stEdit::ctrlFallBlock(float deltaFrame, stEditFallBlock* block) {
    int state = block->m_state;
    if (state == 0) {
        return;
    }
    grGimmick* ground = block->m_ground;
    if (ground == NULL) {
        return;
    }
    u32 gimmicksOn = (m_flags >> 2) & 1;
    switch (state) {
    case 1:
        if (gimmicksOn != 0 && reinterpret_cast<stEditGroundView*>(ground)->m_hitTime >= 30.0f) {
            block->m_state = 2;
            block->m_timer = 60.0f;
        }
        break;
    case 2: {
        Vec3f pos = block->m_origin;
        float shake = 1.9f * randf();
        pos.m_y = pos.m_y + (0.95f - shake);
        ground->setPos(&pos);
        float timer = block->m_timer - deltaFrame;
        block->m_timer = timer;
        if (timer <= 0.0f) {
            block->m_timer = 0.0f;
            block->m_fallSpeed = 2.7777777f;
            block->m_fallen = 0.0f;
            block->m_state = 3;
            g_sndSystem->playSE(static_cast<SndID>(0x1D9C), 0, 0, 0, -1);
        }
        break;
    }
    case 3: {
        float speed = block->m_fallSpeed + 1.6333333f * deltaFrame;
        float max = 555.55554f;
        if (speed > max) {
            speed = max;
        }
        block->m_fallSpeed = speed;
        float fallen = block->m_fallen + 0.016666668f * block->m_fallSpeed * deltaFrame;
        block->m_fallen = fallen;
        Vec3f pos = block->m_origin;
        pos.m_y -= fallen;
        ground->setPos(&pos);
        if (fallen > 400.0f) {
            block->m_state = 4;
            block->m_timer = 480.0f;
            static_cast<grMadein*>(static_cast<Ground*>(ground))->endEntity();
            if (block->m_collision != NULL) {
                block->m_collision->setDisable();
            }
        }
        break;
    }
    case 4: {
        float timer = block->m_timer - deltaFrame;
        block->m_timer = timer;
        if (timer <= 0.0f) {
            block->m_state = 5;
            block->m_timer = 60.0f;
            ground->setPos(&block->m_origin);
            static_cast<grMadein*>(static_cast<Ground*>(ground))->startEntityAutoLoop();
            if (block->m_collision != NULL) {
                block->m_collision->setEnable();
            }
        }
        break;
    }
    case 5: {
        float timer = block->m_timer - deltaFrame;
        float scaled = timer * 0.1f;
        block->m_timer = timer;
        int whole = (int)scaled;
        ground->setVisibility(scaled - (float)whole > 0.3f);
        if (block->m_timer <= 0.0f) {
            ground->setVisibility(1);
            block->m_state = 1;
            block->m_timer = 0.0f;
        }
        break;
    }
    }
}

void stEdit::enableGimmickBlocks() {
    if ((m_flags & 4) == 0) {
        int count = m_blockCount;
        stEditBlock* block = m_blocks;
        for (int i = 0; i < count; i++, block++) {
            u32 kind = block->m_flags & 0xF;
            if (kind == 1) {
                if (block->m_trigger != NULL) {
                    stEditSleepTrigger(block->m_trigger, false);
                }
            } else if (kind == 3 && block->m_ground != NULL) {
                static_cast<grYakumono*>(block->m_ground)->enableArea();
            }
        }
        m_flags |= 4;
    }
}

void stEdit::disableGimmickBlocks() {
    if ((m_flags & 4) != 0) {
        int count = m_blockCount;
        stEditBlock* block = m_blocks;
        for (int i = 0; i < count; i++, block++) {
            u32 kind = block->m_flags & 0xF;
            if (kind == 1) {
                if (block->m_trigger != NULL) {
                    stEditSleepTrigger(block->m_trigger, true);
                }
            } else if (kind == 3 && block->m_ground != NULL) {
                static_cast<grYakumono*>(block->m_ground)->disableArea();
            }
        }
        m_flags &= ~4;
    }
}

// Stops the sounds of the gimmick blocks.
static inline void stEditStopGimmickSE(stEdit* stage) {
    for (int i = 0; i < stage->m_seCount; i++) {
        stage->m_snd[i].stopSE(stage->m_seHandle[i], 0);
    }
    stage->m_seCount = 0;
}

void stEdit::startGimmickSE() {
    if (m_seCount > 0) {
        stEditStopGimmickSE(this);
    }
    int springs = m_count7;
    int conveyors = m_count3;
    if (springs + conveyors > 8) {
        if (springs <= 4) {
            conveyors = 8 - springs;
        } else if (conveyors <= 4) {
            springs = 8 - conveyors;
        } else {
            springs = 4;
            conveyors = 4;
        }
    }
    int started = 0;
    int blockCount = m_blockCount;
    stEditBlock* block = m_blocks;
    for (int i = 0; i < blockCount; i++, block++) {
        if (((block->m_desc >> 10) & 3) == 3) {
            switch ((int)((block->m_desc >> 6) & 0xF)) {
            case 3:
                if (conveyors > 0) {
                    Vec3f pos;
                    pos = block->m_ground->getPos();

                    m_snd[started].setPos(&pos);
                    m_seHandle[started] = m_snd[started].playSE(static_cast<SndID>(0x1D9D), -1, 0, -1);
                    started++;
                    conveyors--;
                }
                break;
            case 7:
                if (springs > 0) {
                    Vec3f pos;
                    pos = block->m_ground->getPos();

                    m_snd[started].setPos(&pos);
                    m_seHandle[started] = m_snd[started].playSE(static_cast<SndID>(0x1D9B), -1, 0, -1);
                    started++;
                    springs--;
                }
                break;
            }
        }
    }
    m_seCount = started;
}

void stEdit::loadStageEditData() {
    stEditSaveData* save = reinterpret_cast<stEditSaveData*>(g_GameGlobal->m_stageEditData);
    if (save->m_valid != 0) {
        memset(m_startPos, 0, 0x1A28);
        releaseItemPos();
        releaseFallBlocks();
        releaseLinkData();
        m_width = sGridSize[m_size][0];
        m_height = sGridSize[m_size][1];
        createStageBlocks(save->m_blockCount, save->m_blocks);
        setItemPosition();
        for (int i = 0; i < 4; i++) {
            stEditSetStartPos(m_startPos[i], save->m_startPos[i][0], save->m_startPos[i][1]);
        }
        bool pokeTrainer = isPokemonTrainer();
        if ((m_flags & 1) == 0) {
            static_cast<grMadein*>(getGround(0))->startEntityAutoLoop();
            m_flags |= 1;
        }
        if (pokeTrainer) {
            if (m_pokeTrainerBase != NULL && (m_flags & 2) == 0) {
                static_cast<grMadein*>(static_cast<Ground*>(m_pokeTrainerBase))->startEntityAutoLoop();
                if (m_pokeTrainerBaseColl != NULL) {
                    m_pokeTrainerBaseColl->setEnable();
                }
                m_flags |= 2;
            }
        }
        startGimmickSE();
        m_loaded = 1;
    }
}

GXColor stEdit::getFinalTechniqColor() {
    switch (m_theme) {
    case 0:
        return nw4r::ut::Color(0x140004B8);
    case 1:
        return nw4r::ut::Color(0x14000496);
    case 2:
        return nw4r::ut::Color(0x1400047D);
    }
    return nw4r::ut::Color(0);
}

void grGimmickEditSpring::setMotionOff() {
    changeNodeAnim(0, 0);
    g_sndSystem->playSE(static_cast<SndID>(0x1D9A), -1, 0, 0, -1);
    m_state = 2;
    m_animFrame = 0.0f;
}

void grGimmickEditSpring::setMotionOn() {
    m_motionRatio = 1.0f;
    changeNodeAnim(1, 0);
    m_state = 1;
    m_animFrame = 0.0f;
}

grGimmickEditSpring::~grGimmickEditSpring() { }

void stEdit::setCameraParamDistance(float nearDistance, float farDistance) {
    cmStageParam* param = m_cameraParam1;
    if (param != NULL) {
        param->m_verticalRotationFactor = nearDistance;
        param->m_horizontalRotationFactor = farDistance;
    }
}

void stObsTriggerCB::setAreaSleep(bool isSleep) { }

#include <st/st_utility.h>
#include <nw4r/math/math_arithmetic.h>
// TODO: clean up, give variables real names
namespace jj_22FD24 {
extern "C" {
void free__13gfHeapManagerFPv(void*);
void deleteBlock__6stEditFP11stEditBlock(void*, void*);
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__13stAreaManagerFv(void*);
void eraseAll__13stAreaManagerFv(void*);
void stopSE__14snd3DGeneratorFll(void*, int, int);
extern void* lbl_27_bss_5780;
}

struct Entry { char data[0x18]; };
struct Sound { char data[8]; };
struct Object {
    char pad0[0xa0];
    void* a0;
    char padA4[0x142];
    unsigned char flag;
    char pad1E7[0xd];
    void* p1f4;
    void* p1f8;
    void* p1fc;
    void* p200;
    void* p204;
    int soundCount;
    int handles[8];
    Sound sounds[8];
    char pad26C[0x54];
    unsigned int count;
    char pad2C4[0x230];
    Entry entries[1];
};

extern "C" void fn_27_22FD24(Object* self) {
    unsigned int i;
    Entry* entry;
    unsigned int count = self->count;
    if (count) {
        if (self->p1f4) {
            free__13gfHeapManagerFPv(self->p1f4);
            self->p1f4 = 0;
            self->flag = 0;
        }
        if (self->p1f8) {
            free__13gfHeapManagerFPv(self->p1f8);
            self->p1f8 = 0;
        }
        if (self->p1fc) {
            free__13gfHeapManagerFPv(self->p1fc);
            self->p1fc = 0;
        }
        if (self->p200) {
            free__13gfHeapManagerFPv(self->p200);
            self->p200 = 0;
        }
        if (self->p204) {
            free__13gfHeapManagerFPv(self->p204);
            self->p204 = 0;
        }
        entry = self->entries;
        for (i = 0; i < count; ++i, ++entry)
            deleteBlock__6stEditFP11stEditBlock(self, entry);
        self->count = 0;
        static_cast<stTriggerMng*>(self->a0)->crearTrigger();
        if (!lbl_27_bss_5780) {
            void* p = __nw__FUlQ25Heaps8HeapType(0x54, 2);
            if (p)
                p = __ct__13stAreaManagerFv(p);
            lbl_27_bss_5780 = p;
        }
        eraseAll__13stAreaManagerFv(lbl_27_bss_5780);
    }
    Sound* sound = self->sounds;
    Object* cursor = self;
    int j = 0;
    for (; j < self->soundCount; ++j) {
        stopSE__14snd3DGeneratorFll(sound, cursor->handles[0], 0);
        cursor = (Object*)((char*)cursor + 4);
        sound++;
    }
    self->soundCount = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_23087C {
// Status: 99.0% match (6 lines differ). Remaining diff: the original has `frsp`
// after `fabs` on the |normal.y| test.

extern "C" {
extern const float lbl_27_rodata_3798[];
}

extern "C" void fn_27_23087C(void* arg0) {
    Vec3f dir;
    Vec3f hit;
    Vec3f normal;
    Vec3f hit2;

    dir.m_x = lbl_27_rodata_3798[27];
    dir.m_y = lbl_27_rodata_3798[69];
    dir.m_z = lbl_27_rodata_3798[27];

    char* p = (char*)arg0;
    u32 i = 0;
    do {
        Vec3f pos = *(Vec3f*)(p + 0x26C);
        pos.m_y += lbl_27_rodata_3798[28];
        if (stRayCheck(&pos, &dir, &hit, &normal, true, 0, false, 7)) {
            float ay = (float)(double)nw4r::math::FAbs(normal.m_y);
            if (ay < lbl_27_rodata_3798[70]) {
                if (normal.m_x > lbl_27_rodata_3798[27]) {
                    pos.m_x += lbl_27_rodata_3798[49];
                } else {
                    pos.m_x -= lbl_27_rodata_3798[49];
                }
                if (stRayCheck(&pos, &dir, &hit2, &normal, true, 0, false, 7)) {
                    hit = hit2;
                }
            }
            *(Vec3f*)(p + 0x26C) = hit;
        }
        i++;
        p += 12;
    } while (i < 4);
}
}

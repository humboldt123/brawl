#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_task.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <mu/mu_collection_viewer.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_object.h>
#include <mu/mu_scn_mdl_expand.h>
#include <nt/nt_etc_file.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <stddef.h>

// HYPOTHESIS: the Stage Builder part table looked up by id; names and the 0x44-byte record
// follow the lookup, and the rest of the layout is not modeled.
class stDataMultiContainer;
struct stDataContainerData;
struct sndBgmTitleData;

class muStageEditDataManager {
public:
    // A part of the editor, one record of the "SEPD" table.
    struct Data {
        u32 m_id;
        char m_name[0x20];   // 0x04 holds the theme and the category; the last letter tells the two variants apart
        u32 m_unlock;        // 0x24 HYPOTHESIS: 0 available from the start, else the unlock flag it needs
        u8 unk28;
        u8 m_height;         // 0x29 in grid cells, small size
        u8 m_width;          // 0x2A
        u8 unk2B;
        u8 unk2C[4];
        u32 m_pairId;        // 0x30 the id of the same part in the other variant
        u8 m_hasMedium;      // 0x34 HYPOTHESIS: 0 there is no medium size, 1 the model is scaled, 2 it has a model of its own
        u8 m_heightMedium;   // 0x35
        u8 m_widthMedium;    // 0x36
        u8 m_idMedium;       // 0x37 the id of the model of the medium size
        u8 m_hasLarge;       // 0x38
        u8 m_heightLarge;    // 0x39
        u8 m_widthLarge;     // 0x3A
        u8 m_idLarge;        // 0x3B
        u16 m_costSmall;     // 0x3C HYPOTHESIS: what the part adds to the capacity gauge
        u16 m_costMedium;    // 0x3E
        u16 m_costLarge;     // 0x40
        u16 m_category;      // 0x42

        // The cost of the part in one of the three sizes.
        u16 getCost(int size) const {
            u16 cost = 0;
            switch (size) {
            case 0: cost = m_costSmall; break;
            case 1: cost = m_costMedium; break;
            case 2: cost = m_costLarge; break;
            }
            return cost;
        }
    };

    enum Category {
        Category_Basic = 0,
        Category_Fix = 1,
        Category_Gimmick = 2,
        Category_All = 3,    // HYPOTHESIS: the palette page that lists the parts of every other category
        Category_Deco = 4,
        NumCategories
    };

    Data* m_data;           // 0x000
    u32 m_numData;          // 0x004
    u32 m_numParts[NumCategories];                 // 0x008
    u32 m_numUnits[NumCategories];                 // 0x01C the parts whose name ends in 'L'
    u32 m_partIndex[NumCategories][2][36];         // 0x030 indices into m_data
    int unk5D0;
    u8 unk5D4[4];
    u64 m_partUnlocked[NumCategories];             // 0x5D8 a bit for each part of the category
    bool m_loaded;          // 0x600
    gfFileIOHandle unk604;
    bool unk608;
    stDataMultiContainer* unk60C;

    // HYPOTHESIS: the first argument indexes the stage-size string table.
    muStageEditDataManager(int size, int load);
    ~muStageEditDataManager();

    Data* getData(int category, int variant, u32 index) {
        return &m_data[m_partIndex[category][variant][index]];
    }
    u32 getNumUnits(int category) const { return m_loaded ? m_numUnits[category] : 0; }
    bool isUnlocked(int category, u32 index) const {
        if (index >= m_numUnits[category]) return false;
        return (m_partUnlocked[category] >> index) & 1;
    }
    Data* getDataId(u32 id);
    bool isLoadFinish();
    void setData(stDataContainerData* data);
};

// Recovered behavior prefix, not a complete allocation layout. The constructor
// proves the gfTask base; only fields used by the grid/palette controls are named.
// HYPOTHESIS: descriptive field names inferred from these readers and writers.
class muNoticeWndTask;
class IfSnapSaveTask;

// What the editor is created with.
struct muStageEditUIParam {
    int m_stageSize;            // 0x00 small/medium/large
    int m_theme;                // 0x04 0 nature, 1 factory, 2 remains
    int unk08;
    int m_settingDataNum;       // 0x0C how many parts the stage has already
    const char* m_stageName;    // 0x10
    const char* m_stageComment; // 0x14
    u32 m_bgmId;                // 0x18 0: the usual music of the theme
};

class muStageEditUI : public gfTask {
public:
    // HYPOTHESIS: a part that was put on the grid.
    struct Unk7DA98 {
        u32 unk00;                  // the id of the part
        int unk04;                  // its size
        int unk08;                  // its variant
        int unk0C;                  // its place in the palette
        float m_column;             // of the center, from the middle of the grid
        float m_row;
        Vec2f m_cells;              // the width and the height
    };
    // One side of the last change of the grid, for undo and redo.
    struct PartAction {
        Vec3f m_pos;
        Unk7DA98 m_part;
    };
    // HYPOTHESIS: a part as the stage gets it (getSettingData).
    struct Unk110 {
        u32 unk00;
        int unk04;
        int unk08;
        u8 unk0C;
        u8 unk0D[3];
        float unk10;
        float unk14;
        float unk18;
        float unk1C;
        Vec3f unk20;
        Vec3f unk2C;
    };

    int m_state; // 40
    int m_exitRequest; // 0x44 HYPOTHESIS: nonzero when the editor wants to leave (scEditMenu::process)
    int m_exitWait;                  // 0x48 frames until the editor leaves
    muMenuController m_controller;   // 0x4C
    bool m_edited;               // F4 HYPOTHESIS: the stage was changed since it was saved
    muNoticeWndTask* m_noticeWnd; // F8 the window that asks whether to leave or to save
    nw4r::g3d::ScnGroup* m_noticeGroup; // FC
    int unk100;                  // HYPOTHESIS: how many placed parts are basic or fixed ones
    int m_theme;                 // 0x104 0 nature, 1 factory, 2 remains
    sndBgmTitleData* m_bgmTitle; // 0x108 the music of the stage
    int unk10C;                  // HYPOTHESIS: the sound group that the editor loaded
    Unk110 unk110[8000];
    Vec2f m_appearPos[4];        // 6D710 where the fighters appear in a test, from the middle of the grid
    u8 unk6D730[0x7D15C - 0x6D730];
    int m_controllerType;        // 7D15C HYPOTHESIS: the kind of controller whose buttons the models show
    int m_stageSize; // 7D160: small/medium/large
    int m_paletteCategory;
    int m_paletteVariant;    // 7D168 HYPOTHESIS: second index of the part table
    int m_partSize;          // 7D16C small/medium/large
    u32 m_paletteSelection;
    u32 m_paletteCount;
    Vec3f m_palettePositions[36]; // 7D178
    Vec3f m_paletteSizes[36];     // 7D328
    bool m_paletteEnabled[36];   // 7D4D8
    Vec3f m_paletteTranslation;  // 7D4FC
    Vec3f m_paletteAnchor;       // 7D508
    float m_paletteViewportWidth; // 7D514
    float m_paletteViewportHeight;
    float m_paletteScrollLimit;
    bool m_paletteScrolling;
    u8 unk7D521[3];
    float m_paletteScrollTarget;
    int m_hoverButton;
    bool m_gridScaling;
    bool m_gridPanning;
    u8 m_zoomLevel;
    u8 unk7D52F;
    Vec3f m_gridTranslation; // 7D530
    u32 m_gridCell;
    int m_scrollState[4];    // up/left/right/down
    int m_scrollArrow;           // 7D550 the arrow under the cursor (up/left/right/down)
    union {
        MuObject* unk7D554[74];  // every model of the editor; the ones with a known role are named below
        struct {
            MuObject* m_buttons;     // 7D554 HYPOTHESIS: the bar with the buttons
            MuObject* m_gridPartFrame; // 7D558 HYPOTHESIS: shown around the part under the cursor
            MuObject* m_grid;
            MuObject* m_gridPart;
            MuObject* m_gridCursor;
            MuObject* m_scrollArrows[4];
            MuObject* m_firstButton; // 7D578 HYPOTHESIS: the first button of the bar
            MuObject* m_scrollBar;       // 7D57C HYPOTHESIS
            MuObject* m_menuButtons; // 7D580 HYPOTHESIS
            MuObject* m_undoButton;  // 7D584 HYPOTHESIS: shows whether the last change can be undone or done again
            MuObject* m_zoomIn;
            MuObject* m_zoomOut;
            MuObject* m_flipButton;  // 7D590 HYPOTHESIS
            MuObject* m_sizeButton;      // 7D594 HYPOTHESIS: shows the size of the selected part
            MuObject* m_costBarAdd;      // 7D598 HYPOTHESIS: the share of the selected part in the capacity gauge
            MuObject* m_costBar;         // 7D59C HYPOTHESIS: the capacity gauge
            MuObject* m_categoryTab;     // 7D5A0
            MuObject* m_unk7D5A4;
            MuObject* m_paletteRoot;     // 7D5A8 the model that the parts of the palette move with
            MuObject* m_paletteCursor;
            MuObject* m_paletteIcons[36]; // 7D5B0
            MuObject* m_unk7D640[3];     // 7D640 HYPOTHESIS: models that differ only in the visibility frame
            MuObject* m_paletteCursorVisible;
            MuObject* m_testModel;       // 7D650 HYPOTHESIS: a model attached when a test of the stage ends
            MuObject* m_thumbnail;       // 7D654 HYPOTHESIS: the model with the "thumbnail_mat" material
            MuObject* m_saveInfo;        // 7D658 HYPOTHESIS: the author icon and the music line of the save window
            MuObject* m_nameWindow;      // 7D65C HYPOTHESIS: the window that a text is typed in
            MuObject* m_nameBase;        // 7D660 the models of the name entry
            MuObject* m_nameSets[5];
            MuObject* m_nameCursor;      // 7D678
        };
    };
    union {
        nw4r::g3d::ScnMdl* unk7D67C[5];
        struct {
            nw4r::g3d::ScnMdl* m_infoModel; // 7D67C HYPOTHESIS: a model attached to the info layer
            u8 unk7D680[4];
            nw4r::g3d::ScnMdlExpand* m_paletteGroup;
            nw4r::g3d::ScnMdlExpand* m_gridGroup;
            nw4r::g3d::ScnMdl* m_saveGroup; // 7D68C HYPOTHESIS: the group with the models of the save window
        };
    };
    nw4r::g3d::ResFile unk7D690; // the textures of the palette
    nw4r::g3d::ResFile unk7D694;
    nw4r::g3d::ResFile unk7D698;
    nw4r::g3d::ResFile m_cameraResFile; // 7D69C HYPOTHESIS: the file whose first scene animation drives the camera
    nw4r::g3d::ResFile unk7D6A0;
    nw4r::g3d::ResFile unk7D6A4;
    s16 m_gridParts[2][14][18];  // 7D6A8 the part in each cell of the grid (-1: none); HYPOTHESIS: the second half is a copy
    Unk7DA98 unk7DA98[8000];
    u8 unkBC298;
    u8 unkBC299[3];
    u32 m_curPartId;             // BC29C the part that is being placed
    int m_curPartVariant;        // BC2A0
    int m_curPartIndex;          // BC2A4
    MuObject* unkBC2A8[8000];    // the models of the parts of unk7DA98
    MuObject* unkC3FA8[14][18];
    s16 m_settingDataNum;        // C4398
    u8 unkC439A[2];
    u32 m_totalCost;             // C439C HYPOTHESIS: the capacity the placed parts use
    nw4r::g3d::ResFile m_partModels[2][36]; // C43A0 the models of the parts, one file for each variant and place
    nw4r::g3d::ResFile m_partTextures;      // C44C0
    float m_partColumn;
    float m_partRow;
    Vec2f m_partCells;           // C44CC the width and the height in cells
    int m_curPartSize;           // C44D4 small/medium/large
    float m_pickedColumn;        // C44D8 HYPOTHESIS: where a part was before it was picked up from the grid
    float m_pickedRow;
    Vec2f m_pickedCells;
    Vec3f m_pickedPos;           // C44E8
    int m_pickedSize;            // C44F4
    int m_pickedVariant;
    int m_previousState;
    int m_actionKind;            // C4500 HYPOTHESIS: 0 a part was changed, 1 put down, 2 removed
    PartAction m_newPart;        // C4504
    PartAction m_oldPart;        // C4530
    PartAction m_pickedPart;     // C455C HYPOTHESIS: the part that was picked up from the grid
    int m_undoState;             // C4588 0 nothing to do, 1 undo, 2 redo
    bool m_partDragging;
    u8 unkC458D[3];
    Vec3f m_partTargetPos;       // C4590 where the new part moves to
    Vec3f m_partTargetScale;     // C459C
    bool m_partMoving;           // C45A8
    bool m_partScaling;          // C45A9
    char m_stageName[0x41];      // C45AA
    char m_stageComment[0x51];   // C45EB
    u32 m_bgmSeries;             // C463C
    u32 m_bgmIndex;              // C4640 the place of the music in its series
    int m_saveIcon;              // C4644 HYPOTHESIS: the frame of the icon in the save window
    MuMsg* unkC4648;
    MuMsg* unkC464C;
    void* unkC4650;              // HYPOTHESIS: the message data of the titles of the music
    void* unkC4654;              // HYPOTHESIS: the message data of the games they are from
    void* unkC4658;
    int m_saveControllerType;    // C465C HYPOTHESIS: the kind of the controller that the save window is used with
    MuSelctChrNameEntry m_nameEntry; // C4660
    bool m_bgmPlaying;           // C46F4 HYPOTHESIS: the music of the stage was started from the save window
    char m_editText[0x51];       // C46F5 the name or the comment while it is typed
    u8 unkC4746[2];
    IfSnapSaveTask* m_snapSaveTask; // C4748
    nw4r::g3d::ScnMdl* unkC474C;
    nteFileDataStage* unkC4750;
    void* m_thumbnailData;       // C4754 HYPOTHESIS: the texture data of the stage thumbnail
    muStageEditDataManager* unkC4758;
    gfArchive* m_partArchive;    // C475C the models and textures of the parts
    bool m_loaded[3][3];         // C4760 the seven files, the menu archive and the part table
    u8 unkC4769[3];
    gfFileIOHandle unkC476C[7];
    gfArchive* unkC4788;

    muStageEditUI(gfArchive* partArchive, muStageEditUIParam* param, const Unk110* parts);
    virtual ~muStageEditUI();

    bool isPutOn(int count, Vec3f* position, int first);
    void setPalettCursorPos(int scrollIntoView);
    void setScroll2Palette();
    void setScaleGrid(int animate);
    void calcMoveGrid(int immediate);
    void setGridScroll(int direction, int clearOpposite);
    void setGridPartsCursor(int show);
    void ctrlSetup(gfPadStatus* output, int repeat);
    void setSaveProcess();
    void setPalette2Grid();
    int setTotalCostBar(int showPart, int cost);
    void setPartsModel(muStageEditDataManager::Data* data, int size);
    int setPartsPut(int column, int row);
    void setPaletteStartPos();
    int calcPartsPalette2Grid();
    virtual void processAnim();
    void processAnimSub();
    void initMdlData();
    void setMdlData();
    void calcPalScroll();
    void calcButton();
    void calcSaveInput();
    void calcPalette(int immediate);
    void calcGridFree();
    void calcButtonParts();
    void calcGridScrollBar();
    void calcSave();
    void calcPutSel();
    void calcDoAction(int redo);
    float setPaletteData(int category, u32 first, float y);
    void setGridCursor();
    void setSaveScreen();
    void setPartsGrid(muStageEditDataManager::Data* data);
    void changeSizeSelParts(u32 id, int adjust);
    void setDoAction();
    Vec2f* getCharaAppearPos();

    void updatePadIcons();
    void updatePaletteScroll();
    void resetPalette();
    void nextCategory();
    void closeNotice();
    void deletePartModel();
    bool areCellsFree();
    void updatePartCursor();
    u32 getSelectedPartIndex();
    void showBgmTitle();
    void selectPartCell(const Unk7DA98& part, int halfColumns, int halfRows);
    void playUndoButton(int redo);
    void flipPart();
    void fitGridPart(Vec3f& corner, Vec3f& position, float halfWidth, float halfHeight);
    void setTestEnd();
    Unk110* getSettingData();
#ifdef MU_STAGE_EDIT_UI_SETTING_NUM_U32
    u32 getSettingDataNum(); // HYPOTHESIS: the callers in sora_melee use the whole word
#else
    s16 getSettingDataNum();
#endif
    // HYPOTHESIS: the parameter type follows the material and texture calls it is passed to.
    void setStageThumbnail(_GXTexObj* texture);
};
static_assert(offsetof(muStageEditUI, m_stageSize) == 0x7D160, "Editor stage size offset");
static_assert(offsetof(muStageEditUI, m_gridTranslation) == 0x7D530, "Editor grid translation offset");
static_assert(offsetof(muStageEditUI, m_paletteGroup) == 0x7D684, "Editor attachment group offset");
static_assert(offsetof(muStageEditUI, m_partDragging) == 0xC458C, "Editor dragging flag offset");
static_assert(offsetof(muStageEditUI, m_thumbnail) == 0x7D654, "Editor thumbnail model offset");
static_assert(offsetof(muStageEditUI, m_settingDataNum) == 0xC4398, "Editor setting count offset");
static_assert(offsetof(muStageEditUI, m_cameraResFile) == 0x7D69C, "Editor scene file offset");
static_assert(offsetof(muStageEditUI, m_thumbnailData) == 0xC4754, "Editor thumbnail data offset");
static_assert(sizeof(muStageEditUI) == 0xC478C, "Editor size");

// HYPOTHESIS: a view of the muCollection words that the stage browser's pop-up check reads.
struct muStageEditCollection {
    u8 unk000[0x350];
    int unk350;
    int unk354;
};

// HYPOTHESIS: the Stage Builder stage-file browser; the overrides follow the muCollectionViewer
// vtable slots of its native vtable, and only the recovered ones are declared.
class muStageEditSelectTask : public muCollectionViewer {
public:
    class NewData {
    public:
        int unk0; // 0 to 2; HYPOTHESIS: scEditSelect::exit stores it as a byte of the new stage
        int unk4; // 0 to 2; HYPOTHESIS: scEditSelect::exit maps it through a table
        int m_bgmSeries; // the music: its series and the place in it
        int m_bgmIndex;

        // Sets everything to the first choice and picks some music.
        void init();
        sndBgmTitleData* getBgmData() const;
    };

    class Work : public muCollectionViewer::Work {
    public:
        Work();
        virtual ~Work();

        utility::AutoFile m_seriesMsg;  // 0x1D0C sound.msbin: the names of the games
        utility::AutoFile m_titleMsg;   // 0x1D24 snd_title.msbin: the titles of the music
        scCollectionScene* m_scene;     // 0x1D3C
        int m_exitMode;                 // 0x1D40 HYPOTHESIS: negative while browsing, 3 when cancelled
        int m_unk1D44;
        int m_unk1D48;
        int m_unk1D4C;                  // 0x1D4C HYPOTHESIS: cleared when a stage file is chosen
        int m_newDataSel;               // 0x1D50 HYPOTHESIS: the row of the new-stage settings the cursor is on
        int m_newDataBgm;               // 0x1D54 HYPOTHESIS: the music that is being tried out (negative: none)
        NewData m_newData;              // 0x1D58
        int m_pad;                      // 0x1D68 HYPOTHESIS: the controller the pad icon reads
    };

    muStageEditSelectTask(const char* name) : muCollectionViewer(name) { }
    static muStageEditSelectTask* create(class scEditSelect* scene);

    virtual ~muStageEditSelectTask();
    virtual bool preLoad();
    virtual void loadResource();
    virtual void createModel();
    void initMsg(u32 flags);
    virtual void getMineLabel(muCollectionMsgBuf* buf);
    virtual u32 getCurFileID() const;
    virtual muCollectionFileName getFileHandle(int index);
    virtual void addObjCore(void* obj);
    virtual void removeObjCore(void* obj);
    virtual int getNumPic(int media) const;
    virtual int getNumPanel(int media) const;
    virtual int dispThumbnail(MuObject* object, void* summary);
    virtual void dispPreviewCore(void* info);
    virtual void erasePreviewCore();
    virtual void* getScnRoot();
    virtual void setPanelStateCore(int state, int withCursor);
    virtual void cancelAndExit();
    virtual void controlExit();
    virtual void controlLoadFinish();
    virtual void onPreCheckFinished();
    virtual void onLoadFailed();
    virtual void controlBrowsing();
    virtual void controlBrowsingLoading();
    virtual void controlPopUpStart();
    virtual void controlPopUpCheckStart();
    virtual void controlPopUpChecking();
    virtual void controlNewDataStart();
    virtual void controlNewDataChecking();
    virtual void controlNewData();
    virtual void controlNewDataExit();
    virtual void setPadIcon();
    virtual void setNewDataCursor(int dx, int dy);
    virtual void controlPopUp();
    // HYPOTHESIS: nonzero when the no-free-block notice was shown.
    virtual int showNoFreeBlock();

    static void playBGM();
    // HYPOTHESIS: the message index is the label for a new stage, and the buffer is the one getMineLabel fills.
    void getNewLabel(muCollectionMsgBuf* buf);
    // HYPOTHESIS: stored as the pad the icon reads when the browser has no stage files.
    void onDecided(int pad);

    Work* getWork() const { return static_cast<Work*>(m_work); }
};
static_assert(offsetof(muStageEditSelectTask::Work, m_scene) == 0x1D3C, "Browser scene offset");
static_assert(offsetof(muStageEditSelectTask::Work, m_pad) == 0x1D68, "Browser pad offset");
static_assert(offsetof(muStageEditUI, m_testModel) == 0x7D650, "Editor test model offset");
static_assert(offsetof(muStageEditUI, m_infoModel) == 0x7D67C, "Editor info model offset");

#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_task.h>
#include <mu/mu_collection_viewer.h>
#include <mu/mu_object.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_scn_mdl_expand.h>
#include <mu/selchar/mu_select_character_name_entry.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <stddef.h>

// HYPOTHESIS: the Stage Builder part table looked up by id; names and the 0x44-byte record
// follow the lookup, and the rest of the layout is not modeled.
class scEditSelect;
class stDataMultiContainer;
struct stDataContainerData;
struct sndBgmTitleData;

class muStageEditDataManager {
public:
    struct Data {
        u32 m_id;
        char m_name[0x20];      // 0x04 the texture of the part has this name with "_S", "_M" or "_L"
        u32 unk24;              // 0x24 HYPOTHESIS: what unlocks the part (0: always there)
        u8 unk28;
        u8 m_height;            // 0x29 in cells
        u8 m_width;             // 0x2A
        u8 unk2B;               // 0x2B HYPOTHESIS: the kind of shape
        u8 unk2C[4];
        u32 unk30;              // 0x30 the id of the mirrored part
        u8 unk34;               // 0x34 HYPOTHESIS: the part has a second size
        u8 unk35;               // 0x35 its height and width
        u8 unk36;
        u8 unk37;
        u8 unk38;               // 0x38 HYPOTHESIS: the part has a third size
        u8 unk39;
        u8 unk3A;
        u8 unk3B;
        u16 m_cost[3];          // 0x3C for each size
        u16 unk42;              // 0x42 HYPOTHESIS: the category (setData)
    };
    static_assert(sizeof(Data) == 0x44, "Class is wrong size!");

    Data* m_data;           // 0x000
    u32 m_numData;          // 0x004
    union {
        u8 unk008[0x600 - 0x8];
        struct {
            u32 unk0008[5];         // 0x008
            u32 m_categoryNum[5];   // 0x01C the parts of each category
            u32 m_table[5][2][36];  // 0x030 [category][mirrored]: indices into m_data
            int unk5D0;
            u8 unk5D4[4];
            u64 unk5D8[5];          // 0x5D8 HYPOTHESIS: a bit for each part that can be used
        };
    };
    bool m_loaded;          // 0x600
    gfFileIOHandle unk604;
    bool unk608;
    stDataMultiContainer* unk60C;

    // HYPOTHESIS: the first argument indexes the stage-size string table.
    muStageEditDataManager(int size, int load);
    ~muStageEditDataManager();

    Data* getDataId(u32 id);
    bool isLoadFinish();
    void setData(stDataContainerData* data);
};

// Recovered behavior prefix, not a complete allocation layout. The constructor
// proves the gfTask base; only fields used by the grid/palette controls are named.
// HYPOTHESIS: descriptive field names inferred from these readers and writers.
class nteFileDataPhoto;
class nteFileDataStage;
class muNoticeWndTask;
class IfSnapSaveTask;

// HYPOTHESIS: what the editor is created with.
struct muStageEditUIParam {
    int unk00;              // the size of the stage
    int unk04;              // the look of the stage (nature, factory, remains)
    int unk08;
    int unk0C;              // the number of the parts that are on the stage
    const char* unk10;      // the name of the stage
    const char* unk14;      // its comment
    u32 unk18;              // the id of the music (0: none)
};

class muStageEditUI : public gfTask {
public:
    // HYPOTHESIS: a part that was put on the grid.
    struct Unk7DA98 {
        u32 unk00;                  // the id of the part
        int unk04;
        int unk08;
        int unk0C;
        Vec2f unk10;                // its middle and its size, like m_partCell and m_partSize
        Vec2f unk18;
    };
    // HYPOTHESIS: which way the parts face; an enumeration, because its copies are not folded away.
    enum MirrorState {
        Mirror_Off,
        Mirror_On
    };
    // HYPOTHESIS: the size that the parts are put with.
    enum PartsSize {
        Size_Small,
        Size_Middle,
        Size_Large
    };
    // HYPOTHESIS: what the undo button does; an enumeration, because its values are chosen without arithmetic.
    enum ActionState {
        Action_None,
        Action_Undo,
        Action_Redo
    };
    // HYPOTHESIS: a part and where its model is.
    struct Unk4504 {
        Vec3f unk00;
        Unk7DA98 unk0C;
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
    int unk48;
    muMenuController m_controller; // 0x4C
    bool unkF4;
    muNoticeWndTask* unkF8;      // 0xF8 HYPOTHESIS: the notice window that is open
    nw4r::g3d::ScnGroup* unkFC;    // 0xFC HYPOTHESIS: the group that the notice window is put in
    int unk100;
    int unk104;                  // 0x104 HYPOTHESIS: the look of the stage (nature, factory, remains)
    sndBgmTitleData* m_bgm;      // 0x108
    int unk10C;                  // HYPOTHESIS: the sound group that the editor loaded
    Unk110 unk110[8000];
    Vec2f unk6D710[4];           // 6D710 HYPOTHESIS: where the players appear (getCharaAppearPos)
    u8 unk6D730[0x7D15C - 0x6D730];
    int unk7D15C;
    int m_stageSize; // 7D160: small/medium/large
    int m_paletteCategory;
    MirrorState unk7D168;        // HYPOTHESIS: the mirrored parts are shown
    int unk7D16C;                // HYPOTHESIS: the size of the parts (0..2)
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
    int unk7D550;            // HYPOTHESIS: the arrow of the grid that is picked
    union {
        MuObject* unk7D554[74];  // every model of the editor; the ones with a known role are named below
        struct {
            u8 unk7D554_0[8];
            MuObject* m_grid;
            MuObject* m_gridPart;
            MuObject* m_gridCursor;
            MuObject* m_scrollArrows[4];
            u8 unk7D578[0x10];
            MuObject* m_zoomIn;
            MuObject* m_zoomOut;
            u8 unk7D590[0x1C];
            MuObject* m_paletteCursor;
            u8 unk7D5B0[0x9C];
            MuObject* m_paletteCursorVisible;
            MuObject* m_testModel;       // 7D650 HYPOTHESIS: a model attached when a test of the stage ends
            MuObject* m_thumbnail;       // 7D654 HYPOTHESIS: the model with the "thumbnail_mat" material
            u8 unk7D658[0x24];
        };
    };
    union {
        nw4r::g3d::ScnMdl* unk7D67C[5];
        struct {
            nw4r::g3d::ScnMdl* m_infoModel; // 7D67C HYPOTHESIS: a model attached to the info layer
            u8 unk7D680[4];
            nw4r::g3d::ScnMdlExpand* m_paletteGroup;
            nw4r::g3d::ScnMdlExpand* m_gridGroup;
            u8 unk7D68C[4];
        };
        nw4r::g3d::ScnMdlExpand* m_groups[5]; // the same five as groups
    };
    nw4r::g3d::ResFile unk7D690;    // the textures of the parts
    nw4r::g3d::ResFile unk7D694;
    nw4r::g3d::ResFile unk7D698;
    nw4r::g3d::ResFile m_cameraResFile; // 7D69C HYPOTHESIS: the file whose first scene animation drives the camera
    nw4r::g3d::ResFile unk7D6A0;
    nw4r::g3d::ResFile unk7D6A4;
    s16 unk7D6A8[14][18];        // 7D6A8 HYPOTHESIS: the part that is put on each cell (-1: none)
    s16 unk7D8A0[14][18];        // 7D8A0 HYPOTHESIS: the same with the shape of the part taken into account
    Unk7DA98 unk7DA98[8000];
    u8 unkBC298;
    u32 unkBC29C;                // the id of the part that is held
    int unkBC2A0;                // HYPOTHESIS: it is mirrored
    int unkBC2A4;                // its place in the category
    MuObject* unkBC2A8[8000];    // the models of the parts of unk7DA98
    MuObject* unkC3FA8[14][18];
    s16 m_settingDataNum;        // C4398
    int m_totalCost;             // C439C
    nw4r::g3d::ResFile unkC43A0[2][36]; // the models of the parts [mirrored]
    nw4r::g3d::ResFile unkC44C0;
    Vec2f m_partCell;            // C44C4 the middle of the held part, in cells from the middle of the grid
    Vec2f m_partSize;            // C44CC its width and height in cells
    int unkC44D4;                // HYPOTHESIS: the size of the part that is held (0..2)
    Vec2f unkC44D8;              // HYPOTHESIS: where the held part was before it was picked up (calcPutSel puts it back)
    Vec2f unkC44E0;              // its size in cells
    Vec3f unkC44E8;              // the place of its model
    int unkC44F4;                // its size (0..2)
    int unkC44F8;                // it was mirrored
    int m_previousState;
    int unkC4500;                // HYPOTHESIS: what can be saved (3: nothing to test)
    Unk4504 unkC4504[3];         // HYPOTHESIS: the last action, to undo it: after it, before it, and the part while it is held
    ActionState unkC4588;
    bool m_partDragging;
    Vec3f unkC4590;              // where the held part moves to
    Vec3f unkC459C;              // the scale that it moves to
    bool unkC45A8;               // it moves
    bool unkC45A9;               // it is scaled
    char m_name[0x41];           // C45AA the name of the stage
    char m_comment[0x51];        // C45EB
    u32 unkC463C;                // HYPOTHESIS: the series and the number of the music
    u32 unkC4640;
    int unkC4644;
    MuMsg* unkC4648;
    MuMsg* unkC464C;
    void* unkC4650;
    void* unkC4654;
    void* unkC4658;              // HYPOTHESIS: the messages of the save window
    int unkC465C;
    MuSelctChrNameEntry m_nameEntry; // C4660
    bool unkC46F4;
    char unkC46F5[0x53];         // the text that is typed
    IfSnapSaveTask* unkC4748;    // HYPOTHESIS: the window that saves the stage
    nw4r::g3d::ScnGroup* unkC474C;
    nteFileDataStage* unkC4750;
    void* m_thumbnailData;       // C4754 HYPOTHESIS: the texture data of the stage thumbnail
    muStageEditDataManager* unkC4758;
    gfArchive* unkC475C;
    bool unkC4760[9];            // which files are loaded
    u8 unkC4769[3];
    gfFileIOHandle unkC476C[7];
    gfArchive* unkC4788;

    muStageEditUI(gfArchive* archive, muStageEditUIParam* param, Unk110* parts);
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
    void setTestEnd();
    Unk110* getSettingData();
#ifdef MU_STAGE_EDIT_UI_SETTING_NUM_U32
    u32 getSettingDataNum(); // HYPOTHESIS: the callers in sora_melee use the whole word
#else
    s16 getSettingDataNum();
#endif
    // HYPOTHESIS: the parameter type follows the material and texture calls it is passed to.
    void setStageThumbnail(_GXTexObj* texture);

    // HYPOTHESIS: the parameters follow the registers that the callers set.
    void fn_5_924();             // asks for the files
    virtual void processAnim();
    void processAnimSub();
    void initMdlData();
    void setMdlData();
    float setPaletteData(int category, u32 first, float top);
    void calcPalette(int unused);
    void calcPalScroll();
    void setGridCursor();
    void calcGridFree();
    void calcButton();
    void calcButtonParts();
    void calcGridScrollBar();
    void setPalette2Grid();
    void setSaveScreen();
    void calcSave();
    void calcSaveInput();
    int setTotalCostBar(int withPart, int cost);
    void setPartsModel(muStageEditDataManager::Data* data, int size);
    void calcPutSel();
    void setPartsGrid(muStageEditDataManager::Data* data);
    int setPartsPut(int column, int row);
    void changeSizeSelParts(u32 id, int keepInside);
    int calcPartsPalette2Grid();
    void calcDoAction(int pushed);
    void setDoAction();
    Vec2f* getCharaAppearPos();
    int isStageFix();
    void setPaletteStartPos();
};
static_assert(offsetof(muStageEditUI, unk7D690) == 0x7D690, "Editor texture file offset");
static_assert(offsetof(muStageEditUI, unk6D710) == 0x6D710, "Editor position offset");
static_assert(offsetof(muStageEditUI, unkBC2A8) == 0xBC2A8, "Editor part model offset");
static_assert(offsetof(muStageEditUI, unkC43A0) == 0xC43A0, "Editor part file offset");
static_assert(offsetof(muStageEditUI, m_name) == 0xC45AA, "Editor name offset");
static_assert(offsetof(muStageEditUI, m_nameEntry) == 0xC4660, "Editor name entry offset");
static_assert(offsetof(muStageEditUI, unkC476C) == 0xC476C, "Editor file offset");
static_assert(offsetof(muStageEditUI, m_stageSize) == 0x7D160, "Editor stage size offset");
static_assert(offsetof(muStageEditUI, m_gridTranslation) == 0x7D530, "Editor grid translation offset");
static_assert(offsetof(muStageEditUI, m_paletteGroup) == 0x7D684, "Editor attachment group offset");
static_assert(offsetof(muStageEditUI, unkC4588) == 0xC4588, "Editor action offset");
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
        int unk0; // HYPOTHESIS: scEditSelect::exit stores it as a byte of the new stage
        int unk4; // HYPOTHESIS: an index (0..2) that scEditSelect::exit maps through a table
        int unk8;
        int unkC;

        sndBgmTitleData* getBgmData() const;
    };

    class Work : public muCollectionViewer::Work {
    public:
        Work(const char* name)
            : muCollectionViewer::Work(0x1F, 6, name), m_scene(NULL), m_exitMode(-1), m_unk1D4C(0), m_newDataSel(0), m_newDataBgm(-1) {
            m_newData.unk0 = 0;
            m_newData.unk4 = 0;
            m_newData.unk8 = 0;
            m_newData.unkC = 0;
            m_pad = 0;
            m_extraPanel = 1;
            m_unk1CF8 = 0x32;
        }
        virtual ~Work();

        utility::AutoFile m_soundMsg;   // 0x1D0C the texts of the music (loadResource)
        utility::AutoFile m_titleMsg;   // 0x1D24 the titles of the music
        scEditSelect* m_scene;          // 0x1D3C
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
    static muStageEditSelectTask* create(scEditSelect* scene);
    virtual ~muStageEditSelectTask();
    virtual bool preLoad();
    virtual void getMineLabel(muCollectionMsgBuf* buf);
    virtual muCollectionFileName getFileHandle(int index);
    virtual void addObjCore(void* obj);
    virtual void removeObjCore(void* obj);
    virtual int getNumPic(int media) const;
    virtual int getNumPanel(int media) const;
    virtual int dispThumbnail(MuObject* object, void* summary);
    virtual void erasePreviewCore();
    virtual void* getScnRoot();
    virtual void cancelAndExit();
    virtual void controlExit();
    virtual void controlLoadFinish();
    virtual void onPreCheckFinished();
    virtual void onLoadFailed();
    virtual void controlBrowsing();
    virtual void controlBrowsingLoading();
    virtual void controlPopUpCheckStart();
    virtual void controlPopUpChecking();
    virtual void controlNewDataChecking();
    virtual void controlNewData();
    virtual void controlNewDataExit();
    virtual void setPadIcon();
    virtual void setNewDataCursor(int dx, int dy);
    virtual void controlPopUp();
    virtual void loadResource();
    virtual void createModel();
    virtual void setPanelStateCore(int state, int unk);
    virtual void controlPopUpStart();
    virtual u32 getCurFileID() const;
    virtual void controlNewDataStart();
    virtual void dispPreviewCore(void* info);
    // HYPOTHESIS: nonzero when the no-free-block notice was shown.
    virtual int showNoFreeBlock();

    static void playBGM();
    // HYPOTHESIS: the message index is the label for a new stage, and the buffer is the one getMineLabel fills.
    void getNewLabel(muCollectionMsgBuf* buf);
    // HYPOTHESIS: overrides muCollectionViewer::initMsg, which is declared without the flags that it hands on.
    void initMsg(u32 flags);
    // HYPOTHESIS: stored as the pad the icon reads when the browser has no stage files.
    void onDecided(int pad);

    Work* getWork() const { return static_cast<Work*>(m_work); }
};
static_assert(offsetof(muStageEditSelectTask::Work, m_scene) == 0x1D3C, "Browser scene offset");
static_assert(offsetof(muStageEditSelectTask::Work, m_pad) == 0x1D68, "Browser pad offset");
static_assert(offsetof(muStageEditUI, m_testModel) == 0x7D650, "Editor test model offset");
static_assert(offsetof(muStageEditUI, m_infoModel) == 0x7D67C, "Editor info model offset");

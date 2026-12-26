#include <types.h>

// HYPOTHESIS: a pair that the figure menus keep two of in every unit (an id that is 0xFF while it is not used, and a
// state); the pairs are made when the unit starts.
struct muFigPair {
    int m_id;
    int m_state;

    muFigPair(int id, int state) : m_id(id), m_state(state) { }
};

static muFigPair s_pair0(0xFF, 0);
static muFigPair s_pair1(0xFF, 1);

#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_fig_disp1.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <mu/menu.h>
#include <mu/mu_file_io_handle.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <string.h>
#include <ty/ty_fig_listmng.h>

namespace nw4r {
namespace g3d {
// A group that draws its objects together when they have the same model (src/nw4r/g3d/g3d_scngroupex_unk.cpp).
class ScnGroupEx : public ScnGroup {
public:
    static ScnGroupEx* Construct(MEMAllocator* allocator, u32* size, u32 maxChildren, u32 maxScnObj, ResMdl mdl);
    void SetResMdl(ResMdl mdl);

private:
    void* m_gather; // 0xE8
};
}
}

// The models of the screen and the numbers of the objects that are made of them.
struct tyFigObjEntry {
    const char* m_name;
    u16 m_begin;        // the first object
    u16 m_end;          // the object after the last one (not larger than m_begin for a single object)
    u8 m_drawPriority;
    u8 m_isAnimated : 1; // HYPOTHESIS: made by MuObject::create (the stands are made without animation)
    u8 m_rest : 7;
};

// The scene that runs the task (sora_scene, sc_ty_fig_disp.cpp).
class scTyFigDisp {
public:
    void setScnAnmIn(void* anm);
    void setScnAnmOut(void* anm);
    void addObjIn(void* obj);
    void addObjOut(void* obj);
};

// The task that shows all figures of the player on a table (module sora_menu_main). Function names come from the map.
class tyFigDisp1Task : public gfTask {
public:
    enum { FigureMax = 0x28A };
    enum { ObjBg = 0, ObjPadHelp = 1, ObjPicture = 2, ObjFigure = ObjPicture + FigureMax, ObjTable = ObjFigure + FigureMax, ObjNum = 0x519 };
    enum { FileModel = 0x41, FileCameraOut = 0x42, FileCameraIn = 0x43, FileNum = 0x44 };
    enum State { State_Load = 0, State_Start = 1, State_Main = 2 };

    // The memory of the menu heap.
    struct Work {
        scTyFigDisp* m_scene;                // 0x0000
        nw4r::g3d::ResFile m_modelFile;      // 0x0004
        nw4r::g3d::ResFile m_texFiles[65];   // 0x0008
        nw4r::g3d::ResFile m_cameraOutFile;  // 0x010C
        nw4r::g3d::ResFile m_cameraInFile;   // 0x0110
        MuObject* m_objs[ObjNum];            // 0x0114 table, pad help, a picture and a stand for every figure, camera table
        nw4r::g3d::ScnGroupEx* m_groups[2];  // 0x1578 the stands and the pictures
        muMenuController m_controller;       // 0x1580
        bool m_unk1628;                      // 0x1628 HYPOTHESIS: set while no figures are listed
        u16 m_unk162A;                       // 0x162A
        tyFigListDataManager* m_list;        // 0x162C
        nw4r::g3d::G3dObj* m_unk1630;        // 0x1630
    };

    Work* m_work;                 // 0x040
    muFileIOHandle m_files[FileNum]; // 0x044
    gfArchive m_archive;          // 0x154 the pictures of the figures
    bool m_unk1D4;                // 0x1D4
    int m_state;                  // 0x1D8
    int m_listMode;               // 0x1DC how many figures makeFigList takes (all that the player has when 0)
    u16 m_figIds[FigureMax];      // 0x1E0
    int m_figNum;                 // 0x6F4
    int m_arrangement;            // 0x6F8 see makeAndPutFigure
    int m_pad;                    // 0x6FC
    bool m_isShown;               // 0x700
    s32 m_seHandle;               // 0x704 the sound of the camera, -1 while there is none
    u32 m_se;                     // 0x708

    tyFigDisp1Task(const char* name)
        : gfTask(name, Category_Menu, 15, 8, true), m_unk1D4(false), m_state(State_Load), m_listMode(0), m_arrangement(0),
          m_pad(0), m_isShown(false), m_seHandle(-1), m_se(0xFFFFFFFF) {
        m_work = NULL;
        unk2C_b1 = false;
    }
    virtual void processDefault();
    virtual ~tyFigDisp1Task();

    static tyFigDisp1Task* create(scTyFigDisp* scene, int arrangement, int pad, int listMode);
    void initWork();
    inline bool isLoadFinish();
    inline void loadCameras();
    inline void setObjOptions();
    inline void updateCameraSound();
    inline void createGroups();
    inline void loadTextures(tyFigListDataManager* list, int num);
};
static_assert(sizeof(tyFigDisp1Task) == 0x70C, "Class is wrong size!");
static_assert(sizeof(tyFigDisp1Task::Work) == 0x1634, "Class is wrong size!");

// HYPOTHESIS: the map gives most of these functions no parameters (Fv); they are the ones the code uses.
extern "C" {
void fn_2_668C(tyFigDisp1Task* self) __attribute__((never_inline)); // MATCH-ONLY: the original calls it from create
void fn_2_6DBC(tyFigDisp1Task* self);
void makeAndPutFigure__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int mode, float* outW, float* outH, u16* ids, int count);
void createObjResFile__14tyFigDisp1TaskFv(tyFigDisp1Task* self, const tyFigObjEntry* entries, int num, nw4r::g3d::ResFile* file);
void resurfaceFigTex__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* ids, int count) __attribute__((never_inline)); // MATCH-ONLY: makeAndPutFigure calls it
int makeFigList__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* out, int mode);
void putFig__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* ids, int index, float x, float y, float z);
void arrangeLineProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int staggered, u16* ids, int count, float* width, float* height);
void arrangeRawTriangleProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int reversed, u16* ids, int count, float* width, float* height);
void arrangeRawCircleProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int scattered, u16* ids, int count, float* width, float* height);
MuObject* createAlt__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(nw4r::g3d::ResFile* modelSource, const char* modelNode, u8 drawPriority, nw4r::g3d::ResFile* textureSource, HeapType type);
void changeMaterialTex__8MuObjectFUlPCcPQ34nw4r3g3d7ResFile(MuObject* obj, u32 material, const char* tex, nw4r::g3d::ResFile* file);
}

inline void tyFigDisp1Task::createGroups() {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(static_cast<HeapType>(0x2A));
    for (int i = 0; i < 2; i++) {
        m_work->m_groups[i] = nw4r::g3d::ScnGroupEx::Construct(allocator, NULL, FigureMax, FigureMax, nw4r::g3d::ResMdl(NULL));
    }
}

// Makes the task that shows the figures; it reads its files first.
tyFigDisp1Task* tyFigDisp1Task::create(scTyFigDisp* scene, int arrangement, int pad, int listMode) {
    tyFigDisp1Task* task = new (Heaps::System) tyFigDisp1Task("FigDisp");
    task->m_work = static_cast<Work*>(gfHeapManager::alloc(static_cast<HeapType>(0x2A), sizeof(Work)));
    task->initWork();
    task->m_work->m_scene = scene;
    task->m_listMode = listMode;
    task->m_arrangement = arrangement;
    task->m_pad = pad;
    task->createGroups();
    fn_2_668C(task);
    task->m_state = State_Load;
    return task;
}

tyFigDisp1Task::~tyFigDisp1Task() {
    if (m_seHandle >= 0) {
        g_sndSystem->stopSE(m_seHandle, 0);
    }
    if (m_work != NULL) {
        for (int i = 0; i < 2; ++i) {
            if (m_work->m_groups[i] != NULL) {
                m_work->m_groups[i]->Destroy();
            }
        }
        if (m_work->m_unk1630 != NULL) {
            m_work->m_unk1630->Destroy();
        }
        for (int i = 0; i < ObjNum; ++i) {
            if (m_work->m_objs[i] != NULL) {
                delete m_work->m_objs[i];
            }
        }
        if (m_work->m_modelFile.ptr() != NULL) {
            gfHeapManager::free(m_work->m_modelFile.ptr());
        }
        if (m_work->m_cameraOutFile.ptr() != NULL) {
            gfHeapManager::free(m_work->m_cameraOutFile.ptr());
        }
        if (m_work->m_cameraInFile.ptr() != NULL) {
            gfHeapManager::free(m_work->m_cameraInFile.ptr());
        }
        gfHeapManager::free(m_work);
        m_work = NULL;
        for (int i = 0; i < FileNum; ++i) {
            m_files[i].cancelRequest();
        }
    }
}

// Requests the files of the screen.
extern "C" void fn_2_668C(tyFigDisp1Task* self) {
    tyFigListDataManager* list = NULL;
    self->m_files[tyFigDisp1Task::FileModel].readRequest("/menu/collection/FigureDisp1.brres", Heaps::MenuResource, 0, 0);
    u8 isWide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    muFileIOHandle* file = &self->m_files[tyFigDisp1Task::FileCameraOut];
    file->readRequest(isWide ? "/menu/defaultcamera/FigureDisplay1Wide.brres" : "/menu/defaultcamera/FigureDisplay1.brres",
        Heaps::MenuResource, 0, 0);
    isWide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    file = &self->m_files[tyFigDisp1Task::FileCameraIn];
    file->readRequest(isWide ? "/menu/defaultcamera/CharacterSelectWide.brres" : "/menu/defaultcamera/CharacterSelect.brres",
        Heaps::MenuResource, 0, 0);
    self->m_archive.readFileRequest("/toy/figdisp/figdisp.pac", Heaps::MenuResource, 0, false, static_cast<HeapType>(0xFF));

    itFigureManager* figures = static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager);
    if (figures != NULL) {
        list = figures->m_figList;
    }
    self->m_work->m_list = list;
    muMenu::loadMenuSound();
}

inline bool tyFigDisp1Task::isLoadFinish() {
    const u8 files[3] = {FileModel, FileCameraOut, FileCameraIn};
    for (int i = 0; i < 3; i++) {
        if (!m_files[files[i]].isReady()) {
            return false;
        }
    }
    if (!m_work->m_list->isLoadFinish()) {
        return false;
    }
    bool isRead = m_archive.unk9;
    if (isRead == false) {
        return false;
    }
    return muMenu::isLoadFinishMenuSound();
}

extern "C" void makeAndPutFigure__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int mode, float* outW, float* outH, u16* ids, int count) {
    float w;
    float h;
    resurfaceFigTex__14tyFigDisp1TaskFv(self, list, ids, count);
    switch (mode) {
    case 0:
        arrangeRawCircleProc__14tyFigDisp1TaskFv(self, list, 1, ids, count, &w, &h);
        break;
    case 1:
        arrangeRawCircleProc__14tyFigDisp1TaskFv(self, list, 0, ids, count, &w, &h);
        break;
    case 2:
        arrangeLineProc__14tyFigDisp1TaskFv(self, list, 0, ids, count, &w, &h);
        break;
    case 3:
        arrangeLineProc__14tyFigDisp1TaskFv(self, list, 1, ids, count, &w, &h);
        break;
    case 4:
        arrangeRawTriangleProc__14tyFigDisp1TaskFv(self, list, 0, ids, count, &w, &h);
        break;
    case 5:
        arrangeRawTriangleProc__14tyFigDisp1TaskFv(self, list, 1, ids, count, &w, &h);
        break;
    }
    bool flip;
    int rows;
    int cols;
    cols = 1;
    rows = 1;
    flip = false;
    while (cols * rows < count) {
        if (!flip) {
            flip = true;
            cols++;
        } else {
            flip = false;
            rows++;
        }
    }
    w = 1.75f * (cols * 12.0f);
    h = 1.75f * (rows * 12.0f);
    *outW = w;
    *outH = h;
}

void tyFigDisp1Task::initWork() {
    m_work->m_scene = NULL;
    m_work->m_modelFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_work->m_cameraOutFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_work->m_cameraInFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    for (u32 i = 0; i < 65; ++i) {
        m_work->m_texFiles[i] = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    }
    for (u32 i = 0; i < ObjNum; ++i) {
        m_work->m_objs[i] = NULL;
    }
    m_work->m_groups[0] = NULL;
    m_work->m_groups[1] = NULL;
    fn_800B96E8(&m_work->m_controller, 0xF0);
    m_work->m_unk1628 = false;
    m_work->m_unk162A = 0;
    m_work->m_list = NULL;
    m_work->m_unk1630 = NULL;
}

static const tyFigObjEntry s_objEntries[5] = {
    {"MenDisplay1Bg_TopN", 0, 0, 0x10, 0x80},
    {"MenDisplay1Info_TopN", 1, 1, 0x14, 0x80},
    {"MenDisplay1Figure_TopN", tyFigDisp1Task::ObjPicture, tyFigDisp1Task::ObjFigure, 0x12, 0x80},
    {"MenDisplay1Stand_TopN", tyFigDisp1Task::ObjFigure, tyFigDisp1Task::ObjTable, 0x12, 0},
    {"MenDisplay1Table_TopN", tyFigDisp1Task::ObjTable, tyFigDisp1Task::ObjTable, 0x11, 0x80},
};

// Makes the objects of the models.
extern "C" void createObjResFile__14tyFigDisp1TaskFv(tyFigDisp1Task* self, const tyFigObjEntry* entries, int num, nw4r::g3d::ResFile* file) {
    char name[0x40];
    int i;
    const tyFigObjEntry* entry = entries;
    for (i = 0; i < num; i++, entry++) {
        int count = (entry->m_begin < entry->m_end) ? (entry->m_end - entry->m_begin) : 1;
        for (int j = 0; j < count; j++) {
            MuObject* obj;
            if (entry->m_isAnimated) {
                obj = MuObject::create(file, entry->m_name, entry->m_drawPriority, 0, static_cast<HeapType>(0x2A));
            } else {
                obj = createAlt__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                    file, entry->m_name, entry->m_drawPriority, 0, static_cast<HeapType>(0x2A));
            }
            self->m_work->m_objs[entry->m_begin + j] = obj;
            strcpy(name, entry->m_name);
            strcat(name, "__0");
            obj->changeAnimN(name);
            if (obj->m_modelAnim != NULL) {
                obj->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// Gives the pictures their textures.
static inline void setPictureTextures(tyFigDisp1Task* task, tyFigListDataManager* list, u16* figIds, u32 figNum) {
    char name[32];
    int num = 0;
    const char* material = "lambert12";
    u32 count = figNum;
    tyFigDisp1Task* self = task;
    u32 id;
    nw4r::g3d::ResFile* file;
    int i = 0;
    int offset = 0; // BYTES: indexing m_objs with i gives the offset another register
    u16* ids = figIds;
    for (; i < static_cast<int>(count); ++i) {
        id = *ids;
        u32 fileNo = list->getBilTexFileIdx(id);
        file = &self->m_work->m_texFiles[fileNo];
        if (file->ptr() != NULL) {
            list->getBilTexName(id, name);
            if (file->GetResTex(name).ptr() != NULL) {
                MuObject* picture = *reinterpret_cast<MuObject**>(reinterpret_cast<char*>(&self->m_work->m_objs[tyFigDisp1Task::ObjPicture]) + offset);
                changeMaterialTex__8MuObjectFUlPCcPQ34nw4r3g3d7ResFile(picture, picture->m_resMdl.GetResMat(material).ptr()->m_id,
                    name, file);
                ++num;
            }
        }
        ++ids;
        offset += 4;
    }
    OSReport("resurcfaced = %d\n", num);
}

extern "C" void resurfaceFigTex__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* ids, int count) {
    setPictureTextures(self, list, ids, count);
}

// Shows the help of the controller that the player holds.
static inline float getPadHelpFrame(const gfPadStatus& pad) {
    if (pad.m_error != gfPadError::NONE) {
        return -1.0f;
    }
    switch (pad.m_controllerType) {
        case 0:
            return 0.0f;
        case 1:
            return 3.0f;
        case 2:
            return 2.0f;
        case 3:
            return 1.0f;
        default:
            return 0.0f;
    }
}

static inline void setPadHelp(MuObject* obj, const gfPadStatus& pad) {
    float frame = getPadHelpFrame(pad);
    if (frame >= 0.0f) {
        obj->setFrameFlg(frame, 4);
    }
}

// Shows the screen: puts all figures on the table and fits the table and the camera to them.
extern "C" void fn_2_6DBC(tyFigDisp1Task* self) {
    self->m_work->m_scene->addObjIn(self->m_work->m_objs[tyFigDisp1Task::ObjTable]->m_sceneModel);
    self->m_work->m_scene->addObjIn(self->m_work->m_objs[tyFigDisp1Task::ObjBg]->m_sceneModel);
    self->m_work->m_objs[tyFigDisp1Task::ObjBg]->changeAnimN("MenDisplay1Bg_TopN");
    self->m_work->m_objs[tyFigDisp1Task::ObjBg]->m_modelAnim->setUpdateRate(1.0f);
    self->m_work->m_scene->addObjIn(self->m_work->m_groups[0]);
    self->m_work->m_scene->addObjIn(self->m_work->m_groups[1]);
    float width;
    float height;
    makeAndPutFigure__14tyFigDisp1TaskFv(self, self->m_work->m_list, self->m_arrangement, &width, &height, self->m_figIds, self->m_figNum);
    float tableSize = 26.0f;
    Vec3f scale((tableSize + width) / tableSize, 1.0f, (tableSize + height) / tableSize);
    OSReport("table scale = (%.2f, %.2f, %.2f)\n", scale.m_x, scale.m_y, scale.m_z, tableSize);
    self->m_work->m_objs[tyFigDisp1Task::ObjTable]->setObjScale(&scale);
    dynamic_cast<cmFigDisp1Controller*>(CameraController::getInstance()->m_currentController)->setCamParamByObjWidth(width);
    self->m_work->m_scene->addObjOut(self->m_work->m_objs[tyFigDisp1Task::ObjPadHelp]->m_sceneModel);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(self->m_pad, &pad);
    setPadHelp(self->m_work->m_objs[tyFigDisp1Task::ObjPadHelp], pad);
}

// Takes the buffer that a handle has read (null when the read failed).
static inline void* takeBuffer(gfFileIOHandle* handle) {
    void* buffer;
    if (handle->getReturnStatus() == 0x15) {
        buffer = NULL;
    } else {
        buffer = handle->getBuffer();
        handle->release();
    }
    return buffer;
}

// Takes the model file that a handle has read and prepares it for use.
static inline nw4r::g3d::ResFile loadResFile(gfFileIOHandle* handle) {
    nw4r::g3d::ResFile file(static_cast<void*>(NULL));
    void* buffer = takeBuffer(handle);
    if (buffer != NULL) {
        file = nw4r::g3d::ResFile(buffer);
        nw4r::g3d::ResFile::Init(&file);
    }
    return file;
}

// Gives the scene the camera animations that show and hide the screen.
inline void tyFigDisp1Task::loadCameras() {
    nw4r::g3d::ResAnmScn camera(NULL);
    m_work->m_cameraOutFile = loadResFile(&m_files[FileCameraOut]);
    camera = m_work->m_cameraOutFile.GetResAnmScn(0);
    camera.Bind();
    m_work->m_scene->setScnAnmOut(&camera);
    m_work->m_cameraInFile = loadResFile(&m_files[FileCameraIn]);
    camera = m_work->m_cameraInFile.GetResAnmScn(0);
    camera.Bind();
    m_work->m_scene->setScnAnmIn(&camera);
}

// Prepares the picture files that the listed figures use.
inline void tyFigDisp1Task::loadTextures(tyFigListDataManager* list, int num) {
    for (int i = 0; i < num; i++) {
        int fileNo = list->getBilTexFileIdx(m_figIds[i]);
        if (m_work->m_texFiles[fileNo].ptr() == NULL) {
            m_work->m_texFiles[fileNo] =
                nw4r::g3d::ResFile(m_archive.getData(Data_Type_Tex, fileNo, 0xFFFE));
            nw4r::g3d::ResFile::Init(&m_work->m_texFiles[fileNo]);
        }
    }
}

// The buttons of each controller type (GameCube, Wii Remote with Nunchuk, Wii Remote, Classic).
static const u32 s_cancelButtons[4] = {0x200, 0x200, 0x200, 0x200};
static const u32 s_decideButtons[4] = {0x100, 0x100, 0x100, 0x100};

// Whether any player pressed the button.
static inline bool isPressed(const u32* buttons) {
    for (int i = 0; i < 8; i++) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(i, &pad);
        if (pad.m_error == gfPadError::NONE && (pad.m_buttonsPressedThisFrame.bits & buttons[pad.m_controllerType])) {
            return true;
        }
    }
    return false;
}

// Ends the scene; the sequence picks the next one by the result.
static inline void exitScene(int result) {
    gfSceneManager* manager = gfSceneManager::getInstance();
    manager->unk1 = result;
    manager->processStep = 2;
}

// HYPOTHESIS: turns off the calculations that the still objects do not need once they were done.
inline void tyFigDisp1Task::setObjOptions() {
    MuObject* obj;
    for (int i = 0; i < ObjNum; i++) {
        if (i != ObjBg) {
            obj = m_work->m_objs[i];
            if (obj != NULL) {
                obj->m_sceneModel->SetScnObjOption(2, 1);
                obj->m_sceneModel->SetScnObjOption(3, 1);
                obj->m_sceneModel->SetScnObjOption(8, 1);
            }
        }
    }
}

// The sound of a camera move, none (-1) while the camera stands still.
static inline u32 getMoveSound(int move) {
    if (move != 0) {
        if (move == 1) {
            return 0x29;
        }
        return 0x2A;
    }
    return 0xFFFFFFFF;
}

// Plays the sound of the camera while it moves.
inline void tyFigDisp1Task::updateCameraSound() {
    cmFigDisp1Controller* controller =
        dynamic_cast<cmFigDisp1Controller*>(CameraController::getInstance()->m_currentController);
    u32 se = getMoveSound(controller->getMoveKind());
    if (se != m_se) {
        if (m_seHandle >= 0) {
            g_sndSystem->stopSE(m_seHandle, 0);
            m_seHandle = -1;
        }
        if (se != 0xFFFFFFFF) {
            m_seHandle = g_sndSystem->playSE(static_cast<SndID>(se), -1, 0, 0, -1);
        }
        m_se = se;
    }
}

void tyFigDisp1Task::processDefault() {
    switch (m_state) {
        case State_Load: {
            if (!isLoadFinish()) {
                break;
            }
            m_work->m_modelFile = loadResFile(&m_files[FileModel]);
            createObjResFile__14tyFigDisp1TaskFv(this, s_objEntries, 5, &m_work->m_modelFile);

            loadCameras();
            if (!m_work->m_unk1628) {
                m_figNum = makeFigList__14tyFigDisp1TaskFv(this, m_work->m_list, m_figIds, m_listMode);
            } else {
                m_figNum = 0;
            }
            loadTextures(m_work->m_list, m_figNum);
            m_state = State_Start;
            break;
        }
        case State_Start:
            g_gfApplication->unkD0.endKeepScreen();
            fn_2_6DBC(this);
            g_sndSystem->playBGM(0x270B, 0, true);
            lbl_805A01D8->m_category = 0x2D;
            m_state = State_Main;
            break;
        case State_Main: {
            gfPadStatus pad;
            g_gfPadSystem->getSysPadStatus(m_pad, &pad);
            setPadHelp(m_work->m_objs[ObjPadHelp], pad);
            if (!m_isShown) {
                setObjOptions();
                m_isShown = true;
            }
            if (isPressed(s_decideButtons)) {
                exitScene(1);
                g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
                break;
            }
            if (isPressed(s_cancelButtons)) {
                exitScene(0);
                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            }

            updateCameraSound();
            break;
        }
    }
}

// Lists the figures to show in a random order: all that the player has, or `mode` figures of the list.
extern "C" int makeFigList__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* out, int mode) {
    int j;
    u16* id;
    int num = 0;
    if (mode <= 0) {
        id = out;
        for (u32 i = 0; i < (list->m_isLoaded ? list->m_count : 0); i++) {
            if (static_cast<u16>(gmCheckCountFigure(static_cast<u16>(list->m_data[i].id)))) {
                *id = i;
                id++;
                num++;
            }
        }
    } else {
        id = out;
        for (u32 i = 0; i < static_cast<u32>(mode); i++) {
            u32 count = list->m_isLoaded ? list->m_count : 0;
            num++;
            *id = i % count;
            id++;
        }
    }
    id = out;
    for (j = 0; j < num; j++) {
        int other = randi(num);
        u16 swapped = *id;
        *id = out[other];
        id++;
        out[other] = swapped;
    }
    return num;
}

// Where the picture of a figure goes and how large it is.
// HYPOTHESIS: the last 0x10 bytes of tyFigListData; the shared header leaves them untyped because other units read them as bytes.
struct tyFigPictureLayout {
    Vec2f m_offset;
    Vec2f m_scale;
};

// Puts a figure at a place: its stand, and its picture a little above it in the size of the texture.
extern "C" void putFig__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, u16* ids, int index, float x, float y, float z) {
    char name[32];
    Vec3f scale;
    Vec3f base;
    Vec3f pos;
    Vec2f size(12.8f, 12.8f);
    MuObject* picture = self->m_work->m_objs[tyFigDisp1Task::ObjPicture + index];
    nw4r::g3d::ScnGroupEx* pictures = self->m_work->m_groups[1];
    pictures->Insert(pictures->Size(), picture->m_sceneModel);

    nw4r::g3d::ScnGroupEx* stands = self->m_work->m_groups[0];
    MuObject* stand = self->m_work->m_objs[tyFigDisp1Task::ObjFigure + index];
    nw4r::g3d::ScnMdl* standModel = stand->m_sceneModel;
    if (stands->Size() == 0) {
        stands->SetResMdl(standModel->m_resMdl);
    }
    stands->Insert(stands->Size(), standModel);
    pos.m_x = x;
    pos.m_y = y;
    pos.m_z = z;
    stand->setTrans(&pos);

    nw4r::g3d::ResFile* file;
    u32 id = ids[index];
    u32 fileNo = list->getBilTexFileIdx(id);
    file = &self->m_work->m_texFiles[fileNo];
    if (file->ptr() != NULL) {
        list->getBilTexName(id, name);
        nw4r::g3d::ResTex tex = file->GetResTex(name);
        if (tex.ptr() != NULL) {
            size.m_x = 0.1f * tex.ptr()->m_width;
            size.m_y = 0.1f * tex.ptr()->m_height;
        }
    }
    tyFigListData* data = &list->m_data[id];
    const tyFigPictureLayout* layout = reinterpret_cast<const tyFigPictureLayout*>(data->unk50);
    Vec2f pictureScale(layout->m_scale.m_x, layout->m_scale.m_y);
    scale.m_x = size.m_x * pictureScale.m_x;
    scale.m_y = size.m_y * pictureScale.m_y;
    scale.m_z = 1.0f;
    picture->setObjScale(&scale);
    base.m_x = 0.0f;
    base.m_y = 0.0f;
    base.m_z = 3.0f;
    Vec2f offset(layout->m_offset.m_x, layout->m_offset.m_y);
    pos.m_x = x + (offset.m_x + base.m_x);
    pos.m_y = y + (offset.m_y + base.m_y);
    pos.m_z = base.m_z + z;
    picture->setTrans(&pos);
}

// Figures are placed on a 12-unit grid; `staggered` shifts every other row by a quarter cell.
extern "C" void arrangeLineProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int staggered, u16* ids, int count, float* width, float* height) {
    int cols = 1;
    int rows = 1;
    bool flip = false;
    while (cols * rows < count) {
        if (!flip) {
            flip = true;
            cols++;
        } else {
            flip = false;
            rows++;
        }
    }
    int i;
    int row;
    int index;
    index = 0;
    for (row = rows - 1; row >= 0 && index < count; row--) {
        float x, z;
        z = 6.0f + (12.0f * row - 12.0f * rows / 2.0f);
        x = 6.0f + -(12.0f * cols) / 2.0f;
        if (staggered) {
            if (row & 1) {
                x -= 3.0f;
            } else {
                x += 3.0f;
            }
        }
        for (i = 0; i < cols && index < count; i++, index++) {
            putFig__14tyFigDisp1TaskFv(self, list, ids, index, x, 0.0f, z);
            x += 12.0f;
        }
    }
    *width = 12.0f * cols;
    *height = 12.0f * rows;
}

// A triangle of figures: row n holds n + 1 of them; `reversed` points it the other way.
extern "C" void arrangeRawTriangleProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int reversed, u16* ids, int count, float* width, float* height) {
    int total = 0;
    int rows = 0;
    do {
        total += ++rows;
    } while (total < count);
    int index;
    int i;
    int row;
    index = 0;
    for (row = 0; row < rows && index < count; row++) {
        float x, z;
        z = 6.0f + (12.0f * row - 12.0f * rows / 2.0f);
        if (reversed) {
            z = -z;
        }
        x = 12.0f * (0.5f * -row);
        for (i = 0; i < row + 1 && index < count; index++, i++) {
            putFig__14tyFigDisp1TaskFv(self, list, ids, index, x, 0.0f, z);
            x += 12.0f;
        }
    }
    *width = 12.0f * rows;
    *height = 12.0f * rows;
}

// Concentric rings around one figure; `scattered` adds a random radius offset that grows with each ring.
extern "C" void arrangeRawCircleProc__14tyFigDisp1TaskFv(tyFigDisp1Task* self, tyFigListDataManager* list, int scattered, u16* ids, int count, float* width, float* height) {
    float radius = 0.0f;
    float scatter = radius;
    int index = 0;
    while (index < count) {
        if (radius <= 0.0f) {
            putFig__14tyFigDisp1TaskFv(self, list, ids, index, 0.0f, 0.0f, 0.0f);
            index++;
        } else {
            float step = 2.0f * static_cast<float>(asin(6.0f / radius));
            float angle = 0.0f;
            while (angle + step <= 6.2831855f && index < count) {
                float r = scattered ? radius + scatter * randf() : radius;
                float x = r * static_cast<float>(cos(angle));
                putFig__14tyFigDisp1TaskFv(self, list, ids, index, x, 0.0f, r * static_cast<float>(sin(angle)));
                angle += step;
                index++;
            }
        }
        if (index >= count) {
            break;
        }
        if (scattered) {
            scatter += 2.0f;
        }
        radius += 12.0f + scatter / 2.0f;
    }
    if (scattered) {
        radius += 12.0f + scatter / 2.0f;
    }
    *width = *height = 2.0f * radius;
}

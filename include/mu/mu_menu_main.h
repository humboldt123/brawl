#pragma once

#include <StaticAssert.h>
#include <mu/menu.h>
#include <nw4r/g3d/g3d_resfile.h>
#ifdef MU_MENU_MAIN_FULL
#include <gf/gf_archive.h>
#include <mu/mu_main_panel_ctrl.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_object.h>
#include <revolution/GX.h>
#endif
#include <types.h>

class muProcMenu;
class MuObject;
class muRuleTask;
class gfArchive;
class gfTask;
class CameraController;
namespace nw4r { namespace g3d { class G3dObj; } }

// The scene of the menus: the part of it that the menu of the rules reads and writes.
// HYPOTHESIS: the class has many more fields (the size is not known).
class muMenuMain : public muMenu {
public:
#ifdef MU_MENU_MAIN_FULL
    // The whole layout (the source of the scene sees it; the other units only see the fields they read).
    u8 m_unk350[0xC];                   // 0x350
    muProcMenu* m_procs[0x1D];          // 0x35C the screens (m_proc is the one at 0x3AC)
    int m_unk3D0;
    int m_unk3D4;
    int m_padNo;                        // 0x3D8
    int m_unk3DC;
    MuObject* m_objects[0xD6];          // 0x3E0
    nw4r::g3d::G3dObj* m_models[0x1E];  // 0x738
    CameraController* m_camera;         // 0x7B0
    MenuRoot* m_taskA;                  // 0x7B4 the root of the scene the models are put in
    muObjProcessTask* m_taskB;          // 0x7B8 updates m_objects
    muMainPanelCtrlTask* m_taskC;       // 0x7BC the panel with the title and the help
    muRuleTask* m_ruleTask;             // 0x7C0
    // HYPOTHESIS: two arrays of files that the constructor clears; the last file of the second array is the one the
    // other units call m_resFileA8C.
    nw4r::g3d::ResFile m_resFiles7C4[0x12]; // 0x7C4
    nw4r::g3d::ResFile m_resFiles80C[0xA1]; // 0x80C
    nw4r::g3d::ResFile m_resFileA90;    // 0xA90
    nw4r::g3d::ResFile m_resFileA94;    // 0xA94
    nw4r::g3d::ResFile m_resFileA98;    // 0xA98
    nw4r::g3d::ResFile m_resFileA9C;    // 0xA9C
    int m_startCode;                    // 0xAA0
    gfArchive* m_archiveA4;             // 0xAA4
    gfArchive* m_archiveA8;             // 0xAA8
    u8 m_unkAAC;                        // 0xAAC HYPOTHESIS: the frames until the kept picture of the last scene goes away
    u8 m_unkAAD[3];
    int m_exitCode;                     // 0xAB0
    int m_exitState;                    // 0xAB4
    int m_padLock;                      // 0xAB8
    GXColor m_color;                    // 0xABC the clear color the scene had when it was left
    gfArchive* m_archiveAC0;            // 0xAC0 the archive that getBuffer reads
    int m_unkAC4;
    bool m_unkAC8;                      // 0xAC8 HYPOTHESIS: the files were loaded and the first screen has started
    u8 m_unkAC9[3];
#else
    u8 m_unk350[0x3AC - 0x350];
    muProcMenu* m_proc;             // 0x3AC the screen that is running (HYPOTHESIS: the menu runs one proc at a time)
    u8 m_unk3B0[0x3D8 - 0x3B0];
    int m_padNo;                    // 0x3D8 the pad the scene was started with
    u8 m_unk3DC[0xA8C - 0x3DC];
    // HYPOTHESIS: model files of the menu archive that the screens hand to the name menu and the windows they open
    // (muProcOptBtn passes 0xA98 to muNameTask::create1 as the keyboard models and 0xA8C/0xA9C as the Wii Remote and
    // window models; the Wi-Fi connection window, which asks for a name, takes 0xA94, 0xA98 and 0xA9C).
    nw4r::g3d::ResFile m_resFileA8C;    // 0xA8C
    nw4r::g3d::ResFile m_resFileA90;    // 0xA90
    nw4r::g3d::ResFile m_resFileA94;    // 0xA94
    nw4r::g3d::ResFile m_resFileA98;    // 0xA98 the keyboard of the name menu
    nw4r::g3d::ResFile m_resFileA9C;    // 0xA9C the windows
    int m_startCode;                // 0xAA0 how the scene was started (the code of the menu that opens)
    u8 m_unkAA4[0xAB0 - 0xAA4];
    int m_exitCode;                 // 0xAB0 the menu that opens when this one closes
    int m_exitState;                // 0xAB4
    int m_padLock;                  // 0xAB8 the menus do not read the pads while this is more than 0
    u8 m_unkABC[4];                 // 0xABC
    gfArchive* m_archiveAC0;        // 0xAC0 the archive that getBuffer reads
#endif

    muMenuMain();
    static muMenuMain* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    virtual void init();
    void exitScene(int code);

#ifdef MU_MENU_MAIN_FULL
    void createModel();
    void registResource();
    void loadCheck();
    void muMainExit(u8 unk);
    // A file of the menu archive by index.
    void* getBuffer(int index) { return m_archiveAC0->getData(0, Data_Type_Misc, index, 0xFFFE); }
    // Puts the models of the panel in the scene.
    void addCommonObject() {
        nw4r::g3d::ScnRoot* scene = m_taskA->scene;
        MuObject** objs = m_taskC->m_objs;
        for (int i = 0; i < 3; i++) {
            scene->Insert(scene->Size(), objs[i]->getSceneModel());
        }
    }
#else
    void* getBuffer(int index);     // (name from the sora_menu_main map) HYPOTHESIS: a file of the menu archive by index
    void addCommonObject();         // (name from the sora_menu_main map)
#endif
};

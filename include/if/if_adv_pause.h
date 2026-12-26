#pragma once

#include <mu/mu_menu_controller.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <types.h>

class IfSnapSaveTask;
class gfTask;
class MuObject;
namespace nw4r { namespace g3d { class ScnGroup; } }

// HYPOTHESIS: the state of a place that a photo can be saved to (compare IfSnapSaveMedia of the save window).
struct IfAdvPauseMedia {
    s32 m_status; // 0x00 0 when it can be used
    u32 m_free;   // 0x04 the free blocks
};

class IfAdvPause {
public:
    u8 unk0;
    s32 unk4;
    s32 unk8[3];
    s32 unk14;
    s32 unk18;
    u8 unk1C;
    muMenuController unk20;
    u8 unkC8;
    u8 unkC9[0x1F];
    MuObject* unkE8[7];
    nw4r::g3d::ResFile unk104;
    void* unk108;
    nw4r::g3d::ResFile unk10C;
    nw4r::g3d::ScnGroup* unk110;
    s32 unk114;
    IfAdvPauseMedia m_media[2]; // 0x118
    u8 unk128;
    IfSnapSaveTask* unk12C;
    s32 unk130;
    u8 unk134;
    gfTask* unk138;
    void* unk13C;
    s32 unk140;
    u8 unk144;
    bool unk145;
    u8 unk146;
    u8 unk147;

    // HYPOTHESIS: parameter types follow the manager's create call and register use.
    IfAdvPause(int arg1, int arg2);
    ~IfAdvPause();
    static IfAdvPause* create(int arg1, int arg2);
    void startPause();
    s32 main();
    void exitPause();
    void destroyModel();
    void drawCameraGuide(int visible);
    void createModel(nw4r::g3d::ResFile* resFile1, nw4r::g3d::ResFile* resFile2);
    void createObjResFile(const void* nodeInfo, s32 nodeCount, nw4r::g3d::ResFile* resFile);
    static void photoStepNoneInit(IfAdvPause* pause);
    static void photoStepCameraMoveInit(IfAdvPause* pause);
    static s32 photoStepCameraMoveMain(IfAdvPause* pause);
    int topMenuMain(int* out);
    static void photoStepSnapSaveInit(IfAdvPause* pause);
    static s32 photoStepSnapSaveMain(IfAdvPause* pause);

    // HYPOTHESIS: inline helpers of the unit; the names are not in the map.
    void updateSubMediaState();
    void updateMediaFreeState();
    int isMediaReady(int media);
    void openNotice(int msgId);
    void closeNotice();
    int selectNotice();
    void photoMain();
    bool isReset();
};

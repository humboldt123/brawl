#pragma once

// HYPOTHESIS: layout from the constructor, init, the destructor and the users of each field; names from the map
// (if_photo.o). IfPhoto is the photo (snapshot) mode of a match: pause camera, help display and the save task.

#include <StaticAssert.h>
#include <gf/gf_pad_status.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <if/if_snap_save.h>
#include <types.h>

class CameraController;
class IfSnapSaveTask;
class MuMsg;
class MuObject;
namespace nw4r { namespace g3d { class ScnGroup; } }

// HYPOTHESIS: a message window of the photo mode (read by initMsg): the object and the node of the model that the
// text is put on, and the kind of the text (1: white with an edge, 2: grey).
struct IfPhotoMsgSetting {
    u8 m_object;
    u8 m_node;
    u8 m_kind;
};

class IfPhoto {
public:
    nw4r::g3d::ScnGroup* m_scnGroup;    // 0x00
    MuObject* m_objects[11];            // 0x04
    MuMsg* m_msg;                       // 0x30
    s32 m_step;                         // 0x34
    IfSnapSaveMedia m_media[2];         // 0x38 the two places the photo can be saved to
    u8 m_padNo;                         // 0x48
    s32 m_playerNo;                     // 0x4C the player that paused (-1 for none)
    s32 m_cameraInput;                  // 0x50 HYPOTHESIS: the CameraController input kind restored by exitPause
    nw4r::g3d::ResFile m_resFile;       // 0x54
    void* m_msgData;                    // 0x58
    IfSnapSaveTask* m_snapSaveTask;     // 0x5C
    s32 m_inputWait;                    // 0x60 frames until the photo mode takes input
    bool m_isHelpShown;                 // 0x64
    nw4r::g3d::ResFile m_resFile2;      // 0x68
    u32 m_helpFlags;                    // 0x6C bit 0: snap, bit 1: retry, bit 2: reset
    s32 m_state;                        // 0x70 1: paused (IfMngr)

    IfPhoto();
    void init();
    void main();
    // HYPOTHESIS: parameter types follow resource copies and model table accesses.
    void createModel(nw4r::g3d::ResFile* modelFile, nw4r::g3d::ResFile* resFile,
                     void* msgData, nw4r::g3d::ResFile* resFile2, u32 helpFlags);
    void createModelByTbl(nw4r::g3d::ResFile* modelFile, const void* table, int count);
    void initMsg();
    void exitPause();
    void getMediaState(IfSnapSaveMedia* media, int kind);
    // HYPOTHESIS: parameter types (the map has none).
    void startMelee(nw4r::g3d::ScnGroup* scnGroup);
    static CameraController* getCameraController();
    gfPadStatus getPadStatus();
    void removeAllObj();
    bool haveSnapHelp();
    bool haveRetryHelp();
    bool haveResetHelp();
    bool getSaveEnable(IfSnapSaveMedia* media, u32 size);
    // HYPOTHESIS: names from the map (IfPhoto::isTriggerPushed, checkReset, checkRetry); the parameter is the trigger.
    // BYTES: never_inline keeps the native out-of-line calls of the camera step (the bodies are small enough to inline).
    bool isTriggerPushed(int trigger) __attribute__((never_inline));
    bool checkReset() __attribute__((never_inline));
    bool checkRetry() __attribute__((never_inline));
    static void photoStepCameraMoveInit(IfPhoto* photo);
    void photoStepSnapSaveInit();
    s32 photoStepSnapSaveMain();

    virtual ~IfPhoto();
};
static_assert(sizeof(IfPhoto) == 0x78, "Class is the wrong size!");

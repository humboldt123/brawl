#pragma once

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <types.h>

class MuObject;
struct muAdvSelchrCResult;

// The scene of the adventure mode that plays a movie and lets the player pick a character after it (module sora_scene).
// HYPOTHESIS: the member names.
class scAdvVisual : public gfScene {
public:
    // What the scene plays.
    struct Param {
        int m_movieId;     // 0x00
        int m_unk4;        // 0x04
        int m_pad1;        // 0x08 the pad of the first player
        int m_pad2;        // 0x0C the pad of the second player (-1: there is none)
        int m_unk10;       // 0x10
        int m_unk14;       // 0x14
        int m_unk18;       // 0x18
        bool m_isNextStep; // 0x1C a step of the stages follows
        bool m_unk1D;      // 0x1D
    };

    Param m_param;                  // 0x08
    int m_step;                     // 0x28
    u8 m_unk2C[4];
    muAdvSelchrCResult* m_result;   // 0x30
    gfTask* m_task34;               // 0x34
    gfTask* m_task38;               // 0x38
    gfTask* m_task3C;               // 0x3C
    gfFileIOHandle* m_handles;      // 0x40 three file handles
    int m_unk44;
    MuObject* m_object48;           // 0x48
    MuObject* m_object4C;           // 0x4C
    void* m_buffer;                 // 0x50
    gfArchive* m_archive;           // 0x54
    u8 m_unk58[8];
    u8 m_isLoaded;                  // 0x60
    u8 m_isEnd;                     // 0x61

    scAdvVisual();
    static scAdvVisual* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();

    void setParam(const Param& param) {
        m_param.m_movieId = param.m_movieId;
        m_param.m_unk4 = param.m_unk4;
        m_param.m_pad1 = param.m_pad1;
        m_param.m_pad2 = param.m_pad2;
        m_param.m_unk10 = param.m_unk10;
        m_param.m_unk14 = param.m_unk14;
        m_param.m_unk18 = param.m_unk18;
        m_param.m_isNextStep = param.m_isNextStep;
        m_param.m_unk1D = param.m_unk1D;
    }
};

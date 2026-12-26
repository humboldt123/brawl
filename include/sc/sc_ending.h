#pragma once

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_scene.h>
#include <mu/mu_simple_ending.h>
#include <types.h>

// The ending of the classic mode (module sora_scene): plays the movie of the character (or the boss battle picture
// when the scene is entered with a layout of 100 and more) of sora_menu_simple_ending.rel.
class scEnding : public gfScene {
public:
    enum Step {
        Step_Load = 0,
        Step_LoadWait = 1,
        Step_Setup = 2,
        Step_MovieStart = 3,
        Step_MovieWait = 4,
        Step_MovieEnd = 5,
        Step_PicStart = 6,
        Step_PicWait = 7,
        Step_PicEnd = 8,
        Step_End = 9
    };

    char m_paths[110][0x30];                    // 0x0008 the packs of the endings (classic 1 - 47, all-star 50 - 97, boss 100 - 104)
    gfArchive* m_archive;                       // 0x14A8
    muEndMovieTask* m_movie;                    // 0x14AC
    muEndPicTask* m_pic;                        // 0x14B0
    int m_step;                                 // 0x14B4
    u32 m_clearTime;                            // 0x14B8 the frames of the boss battles

    scEnding();
    static scEnding* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    bool isLoading() {
        if (!m_archive->unk9) {
            return true;
        }
        if (gfSceneManager::getInstance()->m_memoryLayout < 100 && m_movie->isLoading() == true) {
            return true;
        }
        return false;
    }
};
static_assert(sizeof(scEnding) == 0x14BC, "Class is wrong size!");

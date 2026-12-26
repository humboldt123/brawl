#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class muAdvComerTask;
class muAdvDifficultyTask;
class muAdvNameTask;
class muAdvSelchrCTask;
class muAdvSelmapTask;
struct muAdvSelchrCResult;
struct scAdvNameData;

// The stage select (map) scene of the adventure mode (module sora_scene).
// HYPOTHESIS: the member names.
class scAdvMap : public gfScene {
public:
    // What the map starts with.
    struct Param {
        int m_name1;        // 0x0 the name of the first player (number + 1, 0: none)
        int m_name2;        // 0x4 the same for the second player
        // BYTES: a union with its word, as in gmAdvData::PadInfo.
        union Flag {
            u8 m_is2P;      // both players are in the game
            u32 m_word;
        } m_flag;           // 0x8
        int m_startPlace;   // 0xC

        Param() {
            m_flag.m_word = 0;
            m_startPlace = 0;
        }
    };

    muAdvSelmapTask* m_selMap;          // 0x08
    muAdvDifficultyTask* m_difficulty;  // 0x0C
    muAdvNameTask* m_name;              // 0x10
    muAdvSelchrCTask* m_selChar;        // 0x14
    muAdvComerTask* m_comer;            // 0x18
    int m_step;                         // 0x1C
    int m_selected;                     // 0x20 the selected stage + 1
    muAdvSelchrCResult* m_charResult;   // 0x24
    int m_cursor1;                      // 0x28
    int m_cursor2;                      // 0x2C
    int m_scroll1;                      // 0x30
    int m_scroll2;                      // 0x34
    int m_comerKind;                    // 0x38
    Param m_param;                      // 0x3C
    scAdvNameData* m_nameData;          // 0x4C

    scAdvMap(const char* name);
    static scAdvMap* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();

    void setParam(Param param) {
        m_param.m_name1 = param.m_name1;
        m_param.m_name2 = param.m_name2;
        m_param.m_flag.m_is2P = param.m_flag.m_is2P;
        m_param.m_startPlace = param.m_startPlace;
    }
};
static_assert(sizeof(scAdvMap) == 0x50, "Class is the wrong size!");

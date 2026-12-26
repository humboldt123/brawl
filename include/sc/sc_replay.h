#pragma once

#include <StaticAssert.h>
#include <mu/menu.h>
#include <types.h>

class MenuRoot;
class MuObject;
class muObjProcessTask;
class muReplayTask;

// The scene of the replay browser (module sora_scene): a menu scene that runs the replay browser of sora_menu_replay.rel.
// It hands the medium and the name of the file that the player decided on to the replay.
class scReplay : public muMenu {
public:
    // What start makes.
    struct Work {
        MenuRoot* m_root;               // 0x00 the scene root of the menu
        muReplayTask* m_task;           // 0x04
        muObjProcessTask* m_objProcess; // 0x08 updates the objects of the menu
    };

    u8 m_unk350[0x35C - 0x350];
    Work* m_work;                       // 0x35C
    int m_cursor;                       // 0x360 the medium the replay is on
    char m_name[0x40];                  // 0x364 the name of the replay file (with the medium: muCollection::FileKey)

    scReplay(const char* name) : muMenu(name), m_work(NULL), m_cursor(0) { m_name[0] = 0; }
    static scReplay* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    // Gives the object process of the menu the objects it updates.
    void setMotionObj(MuObject** objs, int num);
};
static_assert(sizeof(scReplay) == 0x3A4, "Class is wrong size!");

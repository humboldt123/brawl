#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <memory.h>
#include <ph/ph_Interface.h>
#include <sr/sr_common.h>
#include <types.h>

// The coin shooter game of sora_minigame.rel (coinshooter.cpp). Only what the scene uses is declared.
class csCoinshooter : public gfTask {
public:
    u8 m_unk40[4];
    u8 m_isEnd;                         // 0x44 the minigame is over
    u8 m_unk45[0x500 - 0x45];

    csCoinshooter();
    void clr();
};
static_assert(sizeof(csCoinshooter) == 0x500, "Class is wrong size!");

// The module object of the game (cs_sample_module.cpp): makes the world and loads the files.
class csSampleModule {
public:
    csSampleModule();
    virtual ~csSampleModule();
    u8 m_unk04[0x28 - 0x04];
};

// The havok system of the game, the minigame (module sora_minigame) and the module object that the scene keeps.
extern phInterface* lbl_8049DEC8;
extern csCoinshooter* lbl_20_bss_8;
extern csSampleModule* lbl_1_bss_60;

// The scene of the coin shooter minigame (module sora_scene): starts the havok system and the minigame of sora_minigame.rel
// and goes back when the minigame is over.
class scCoinShooter : public gfScene {
public:
    int m_unk08;
    csCoinshooter* m_task;              // 0x0C

    scCoinShooter(const char* name) : gfScene(name), m_unk08(0), m_task(NULL) { }
    static scCoinShooter* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
};
static_assert(sizeof(scCoinShooter) == 0x10, "Class is wrong size!");

scCoinShooter* scCoinShooter::create() {
    return new (Heaps::GlobalMode) scCoinShooter("scCoinShooter");
}

void scCoinShooter::start() {
    if (lbl_8049DEC8 == NULL) {
        phInterface* physics = new (Heaps::Physics) phInterface();
        lbl_8049DEC8 = physics;
        static_cast<gfTask*>(physics)->init();
    }
    csCoinshooter* game = new (Heaps::Physics) csCoinshooter();
    lbl_20_bss_8 = game;
    m_task = game;
    lbl_1_bss_60 = new (Heaps::MenuInstance) csSampleModule();
}

void scCoinShooter::setModule() {
    setLoadModule("sora_minigame.rel", false);
}

s32 scCoinShooter::process() {
    if (m_task->m_isEnd != 0) {
        gfSceneManager* mgr = gfSceneManager::getInstance();
        mgr->unk1 = 0;
        mgr->processStep = 2;
    }
    return 0;
}

s32 scCoinShooter::exit() {
    if (lbl_1_bss_60 != NULL) {
        delete lbl_1_bss_60;
    }
    m_task->clr();
    m_task->exit();
    if (lbl_8049DEC8 != NULL) {
        lbl_8049DEC8->removeHavokSystem();
        lbl_8049DEC8->deleteInstance();
    }
    return 0;
}

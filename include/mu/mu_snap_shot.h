#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <memory.h>
#include <string.h>
#include <mu/mu_collection_viewer.h>
#include <mu/mu_object.h>
#include <mu/mu_recorder.h>
#include <sc/sc_snap_shot.h>
#include <types.h>

// The snapshot browser of the collection: shows the pictures that the player took in the snapshot mode, one at a time.
class muSnapShotTask : public muCollectionViewer {
public:
    // The data of the menu. HYPOTHESIS: the picture is the one that is decoded from the file for the screen.
    class Work : public muCollectionViewer::Work {
    public:
        Work(const char* name);
        virtual ~Work();

        scSnapShot* m_scene;                // 0x1D0C the scene the menu belongs to
        int m_slideResult;                  // 0x1D10 what the last slide of the picture gave
        muCollection::Summary::Decoded m_jpeg;  // 0x1D14
    };

    muSnapShotTask(const char* name) : muCollectionViewer(name) { }
    static muSnapShotTask* create(scSnapShot* scene);

    virtual ~muSnapShotTask();
    virtual void loadResource();
    virtual void createModel();
    virtual void getMineLabel(muCollectionMsgBuf* buf);
    virtual void addObjCore(void* obj);
    virtual void removeObjCore(void* obj);
    virtual void* getScnRoot() const;
    virtual void setPanelStateCore(int state, int unk);
    virtual void cancelAndExit();
    virtual void onDecided(int pad);
    virtual void controlExit();
    virtual void onPreCheckFinished();
    virtual void controlLoadFinish();
    virtual void controlBrowsing();
    virtual void controlBrowsingLoading();

    Work* getWork() const { return static_cast<Work*>(m_work); }
};
static_assert(sizeof(muSnapShotTask) == 0x1B0, "Class is wrong size!");

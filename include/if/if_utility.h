// Local BrawlHeaders shadow: utility function and class declarations.
#pragma once

#include <StaticAssert.h>
#include <ef/ef_screen_handle.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnobjcallback.h>
#include <ut/ut_list.h>

// What the name of a default camera file ends with. HYPOTHESIS: inline in the original (its strings are weak data).
inline const char* getCameraSuffix(u8 isWidescreen) {
    const char* suffix = ".brres"; // MATCH-ONLY: set up before the test; StandardTask::processDefault shows it.
    if (isWidescreen) {
        return "Wide.brres";
    }
    return suffix;
}

namespace utility {
class Loader;
class AutoFile;
}

// The list that every node of one kind is on (utility::AutoList<T>::s_list), and one more word.
struct utLoaderList : utList {
    u32 m_unkC;

    utLoaderList() { resetTailFirst(); }
};

namespace utility {

// HYPOTHESIS: maps a stick axis value (a signed byte) to a speed: no speed inside the dead zone, the full speed
// (negated for a negative axis) past the end of the ramp, a blend of the two speeds on the ramp.
float adjustStick(int stick, float low, float high);

// HYPOTHESIS: collects the menu keys of the pads that the controller listens to (bit 0..8 from the table of button
// combinations, bit 7 and 8 from the auto-repeating sub stick directions).
u32 getMenuKey(muMenuController* controller);

// A node of a list that knows the list it is on. The class names are from the RTTI of the menu module.
template <class T>
class List {
public:
    class Node : public utListNode {
    public:
        utList* m_list;             // 0x08 the list that the node is on

        Node() : m_list(NULL) {
            m_next = NULL;
            m_prev = NULL;
        }
        ~Node() {
            if (m_list != NULL) {
                m_list->removeExist(this);
                m_list = NULL;
            }
        }
    };
};

// A node that puts itself on the list of all the nodes of its kind when it is made.
template <class T>
class AutoList {
public:
    // Defined in if_utility.cpp only, so that no other unit instantiates it.
    static utLoaderList s_list;
    static utList& getList() { return s_list; }

    class Node : public List<T>::Node {
    public:
        Node() {
            getList().addTail(this);
            this->m_list = &getList();
        }
        ~Node() {
            getList().removeExist(this);
            this->m_list = NULL;
        }
        // Takes the node off the list again (an object that is loaded by an outer loader).
        // HYPOTHESIS: the name; AutoResFile does it to its file.
        void unlink() {
            getList().removeExist(this);
            this->m_list = NULL;
        }
    };
};

// Something that loads in the background: Loader::isLoadFinish asks every loader that exists if it is done.
class Loader : public AutoList<Loader>::Node {
public:
    virtual bool loading() = 0;
    // Not virtual: the vtable of AutoResFile (0x1C) has only the slot of loading for its Loader part.
    ~Loader() { }
    static bool isLoadFinish();
};

// A file that is read in the background.
class AutoFile : public Loader {
public:
    gfFileIOHandle m_handle;        // 0x10
    bool m_isRequested;             // 0x14 a read was started (clear has something to drop)

    AutoFile() : m_isRequested(false) { }
    // BYTES: declared inline, defined only in if_utility.cpp: the vtable copies in the menu modules call the one in main.dol.
    inline virtual bool loading();
    virtual ~AutoFile() {
        clear();
        m_handle.release();
    }
    // Drops the file (cancels the read or frees the buffer).
    // HYPOTHESIS: the names of clear and request; request is a real member call (the callers compute this first).
    void clear();
    // Starts to read a file.
    void request(const char* path, Heaps::HeapType heap, int unk);
};

// A resource file (brres) that is read in the background and set up once it is there.
class AutoResFile : public nw4r::g3d::ResFile, public Loader {
public:
    AutoFile m_file;                // 0x14
    bool m_isInit;                  // 0x2C the resource file was set up

    AutoResFile() : m_isInit(false) { m_file.unlink(); }
    virtual ~AutoResFile() {
        m_file.clear();
        static_cast<nw4r::g3d::ResFile&>(*this) = nw4r::g3d::ResFile();
        m_isInit = false;
    }
    virtual bool loading();
    // Drops the file and starts to read another one.
    void request(const char* path, Heaps::HeapType heap, int unk) {
        m_file.clear();
        static_cast<nw4r::g3d::ResFile&>(*this) = nw4r::g3d::ResFile();
        m_isInit = false;
        m_file.request(path, heap, unk);
    }
};

// HYPOTHESIS: a path of up to 0x80 characters that is copied by value (StandardTask::processDefault copies it).
struct Path {
    char m_str[0x81];
};

class StandardTask : public gfTask {
public:
    // HYPOTHESIS: the fields of StandardTask are known only from its constructor (inline in StandardMenu's).
    s32 m_unk40 : 16;               // the state, see processDefault
    u8 m_unk42_7 : 1;               // set by the constructor
    u8 m_unk42_6 : 1;
    u8 m_unk42_5 : 1;               // set by muVCTrialTask
    u8 m_unk42_3 : 2;               // cleared by the constructor
    u8 m_unk42_0 : 3;
    Heaps::HeapType m_resHeap;      // 0x44 the heap of the files of the menu
    AutoResFile m_cameraRes;        // 0x48 the default camera
    Path m_cameraPath;              // 0x7C

    StandardTask(const char* name, Heaps::HeapType resHeap);
    virtual void processDefault();
    virtual ~StandardTask();

#ifdef IF_STANDARD_TASK_PRELOAD_INLINE // Opt-in: inline in the original (mu_replay.cpp emits its copy); if_utility.cpp defines it out of line.
    virtual bool preLoad() { return true; }
#else
    virtual bool preLoad();
#endif
    virtual void loadResource() = 0;
#ifdef IF_STANDARD_TASK_CHECK_LOAD_INLINE // Opt-in: inline in the original (mu_adv_saveload.cpp emits its copy).
    virtual bool checkLoadFinish() const { return true; }
#else
    virtual bool checkLoadFinish() const;
#endif
    virtual void setupScene();
    virtual void createModel() = 0;
    virtual void update() = 0;
};

class StandardMenu : public StandardTask {
public:
    muMenuController m_controller;  // 0x100
    u32 m_input;                    // 0x1A8 the menu buttons of this frame (1: ?, 2: decide, 4: cancel, 8/0x10: page)

    // HYPOTHESIS: the parameters are the pad mask of the controller and the heap of the files.
    StandardMenu(const char* name, int pads, Heaps::HeapType resHeap);
    virtual void processDefault();
    virtual ~StandardMenu() { }
};

// The middle class of FadeOutTask's RTTI (bases gfTask and utility::WipeTask).
class WipeTask : public gfTask {
public:
    WipeTask(const char* name, Category category, int a, int b, bool c) : gfTask(name, category, a, b, c) { unk2C_b1 = false; }
    virtual bool isFinish() const = 0;
};

class DepthScaler : public nw4r::g3d::IScnObjCallback {
public:
    float unk4;
    float unk8;
    DepthScaler(MuObject& object, float first, float second);
    virtual void ExecCallback_DRAW_OPA(nw4r::g3d::ScnObj::Timing, nw4r::g3d::ScnObj*, u32, void*);
    virtual void ExecCallback_DRAW_XLU(nw4r::g3d::ScnObj::Timing, nw4r::g3d::ScnObj*, u32, void*);
    virtual void setZScaleOffset(nw4r::g3d::ScnObj::Timing) const;
};

// A task that fades the screen out; it is done when the fade is.
class FadeOutTask : public WipeTask {
public:
    int unk40;
    // The handle of the screen fill (a byte; efScreen::requestFill returns it in the top byte).
    efScreenHandle m_fillHandle;
    // HYPOTHESIS: the name of create.
    FadeOutTask();
    static FadeOutTask* create(Heaps::HeapType heap);
    virtual void processDefault();
    virtual ~FadeOutTask();
    virtual bool isFinish() const;
};

class DepthClearer {
public:
    gfSceneRoot::LayerType unk0;
    DepthClearer(gfSceneRoot::LayerType layer);
    ~DepthClearer();
};

}

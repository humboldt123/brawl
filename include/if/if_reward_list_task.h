#pragma once

#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_vc_trial.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <std/auto_ptr.h>
#include <stdio.h>
#include <string.h>

class MuMsg;
class tySealListDataManager;
class tyFigListDataManager;

class IfRewardListTask : public gfTask {
public:
    class Panel {
    public:
        Panel() { }
        ~Panel() { }

        std::auto_ptr<MuObject> unk0;
        std::auto_ptr<MuObject> unk4;
        std::auto_ptr<MuObject> unk8;
        std::auto_ptr<MuObject> unkC;
        std::auto_ptr<MuObject> unk10;
        muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk14;
    };

    // HYPOTHESIS: a name of a model or of an animation, built by copying and adding to it (a 0x41 byte structure).
    struct Name {
        char m_str[0x41];

        Name() { }
        Name(const char* str) {
            m_str[0] = '\0';
            strcat(m_str, str);
        }
        Name& operator+=(const char* str) {
            strcat(m_str, str);
            return *this;
        }
        Name& operator+=(int no) {
            char* end = m_str + strlen(m_str);
            sprintf(end, "%d", no);
            return *this;
        }
        Name separated() const {
            Name name = *this;
            strcat(name.m_str, "__");
            return name;
        }
        Name operator+(const char* str) const {
            Name name = *this;
            return name += str;
        }
        friend Name operator+(Name name, int no) {
            name += no;
            return name;
        }
    };

    // What the maker of the list gives to it (0x30 bytes, the callers build it on the stack). HYPOTHESIS: the names.
    struct Param {
        nw4r::g3d::ResFile m_menuRes;       // 0x00 the models of the list
        nw4r::g3d::ResFile m_sealRes;       // 0x04 the pictures of the stickers
        const char* m_name;                 // 0x08 the name the model names start with
        int m_priority;                     // 0x0C the draw priority of the first model
        tyFigListDataManager* m_figMgr;     // 0x10
        tySealListDataManager* m_sealMgr;   // 0x14
        void* m_dialogMsg;                  // 0x18 the message file of the dialog (or NULL)
        int m_dialogKind;                   // 0x1C used if there is a dialog message file
        u8 m_padMask;                       // 0x20 the pads that the list listens to
        void* m_figNames;                   // 0x24 message files that are loaded already (or NULL)
        void* m_sealNames;                  // 0x28
        void* m_bgmTitles;                  // 0x2C
    };

    // HYPOTHESIS: one entry of a list of the notice: an id and how many of it were got.
    struct Entry {
        u16 m_id;
        u16 m_num;

        Entry() : m_id(0), m_num(0) { }
    };

    IfRewardListTask(const Param* param, Heaps::HeapType msgHeap, Heaps::HeapType figHeap);
    virtual ~IfRewardListTask();
    void detachDialogMsg();
    inline void detachPanelMsg();
    virtual void processDefault();
    void createModel();
    void initMsg();
    void controllProc();
    BOOL procInput(); // HYPOTHESIS: the name (the map has none for 0x800F9A14)
    void dispFigure(u32 index, u32 id, bool disp); // HYPOTHESIS: the name (the map has none for 0x800F9D8C)
    void dispSeal(u32 index, u32 id, bool disp);
    void updateScroll();
    void show();
    void add(u32 id, int num, Entry* list, u32 max, u16* count, const char* title);
    // HYPOTHESIS: true once the message and the sticker and trophy lists are loaded (map name IfRewardListTask::isLoadFinish).
    bool isLoadFinish() const;

    Heaps::HeapType m_msgHeap;      // 0x40 the heap of the message files
    Heaps::HeapType m_figHeap;      // 0x44 the heap of the archive of the figure pictures
    muMenuController unk48;
    int unkF0;
    int unkF4;                      // 0xF4 HYPOTHESIS: the draw priority of the next model
    int unkF8;                      // 0xF8 HYPOTHESIS: the kind of the dialog (0: none)
    float unkFC;                    // 0xFC HYPOTHESIS: the scroll position
    u8 unk100 : 1;
    u8 unk100_6 : 1; // tested by IfCoinShooter::update / onUpdate / isQuit (bit 0x40)
    u8 unk100_0 : 6;
    bool unk101;
    Name unk102;                    // 0x102 HYPOTHESIS: the name the model names start with
    nw4r::g3d::ResFile unk144;      // 0x144 HYPOTHESIS: the models
    nw4r::g3d::ResFile unk148;
    nw4r::g3d::ResFile unk14C[0x40]; // 0x14C HYPOTHESIS: the files of the figure pictures
    utility::AutoFile unk24C;       // 0x24C HYPOTHESIS: the archive of the figure pictures
    muG3dObjHolder<nw4r::g3d::ScnGroup> unk264;
    std::auto_ptr<MuObject> unk268;
    std::auto_ptr<MuObject> unk26C;
    muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk270;
    Panel unk274[8];
    std::auto_ptr<MuMsg> unk334[3];     // 0x334 HYPOTHESIS: the texts of the panels
    std::auto_ptr<MuMsg> unk340;
    void* unk344;                   // 0x344 HYPOTHESIS: the message file of the dialog
    utility::AutoFile unk348;       // 0x348 HYPOTHESIS: the message files of the texts of the panels
    utility::AutoFile unk360;
    utility::AutoFile unk378;
    // Message files to use instead of the ones that are read.
    void* m_figNames;               // 0x390
    void* m_sealNames;              // 0x394
    void* m_bgmTitles;              // 0x398
    tyFigListDataManager* unk39C;
    tySealListDataManager* unk3A0;
    Entry unk3A4[0x400];            // 0x3A4 HYPOTHESIS: the figures
    u16 unk13A4;
    Entry unk13A6[0x400];           // 0x13A6 HYPOTHESIS: the seals
    u16 unk23A6;
    Entry unk23A8[0x100];           // 0x23A8
    u16 unk27A8;
    u16 unk27AA;                    // 0x27AA HYPOTHESIS: the number of lines of the list
};
static_assert(sizeof(IfRewardListTask) == 0x27AC, "Class is the wrong size!"); // operator new in fn_800F7CCC

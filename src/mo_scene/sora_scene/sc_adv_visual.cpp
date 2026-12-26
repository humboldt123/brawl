#define SQ_ADVENTURE_IMPL   // opt-in: the adventure data has the library's bit sets
#define ST_ADVENTURE2_IMPL  // opt-in: the adventure data has 64-bit times, and GameGlobal::getGlobalVsMeleeCondition
#include <types.h>

extern "C" int fprintf(void* file, const char* format, ...);
extern "C" void abort();
extern "C" char __files[];

// The library's bitset with the members this unit uses (the same copy as in sq_adventure.cpp).
namespace std {
    inline void __msl_error(const char* message) {
        fprintf(__files + 0xA0, message);
        abort();
    }

    template <size_t N>
    class __bitset_base {
    public:
        bool test(size_t pos) const {
            size_t i = pos / (sizeof(size_t) * 8);
            size_t mask = 1 << (pos % (sizeof(size_t) * 8));
            return data[i] & mask;
        }

    private:
        size_t data[N];
    };

    template <size_t N>
    class bitset : private __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> {
    public:
        typedef __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> base;

        class reference {
            friend class bitset;

        public:
            operator bool() const { return ptr->test(index); }

        private:
            reference(bitset* p, size_t i) : ptr(p), index(i) { }

            bitset* ptr;
            size_t index;
        };

        reference operator[](size_t pos) { return reference(this, pos); }

        bool test(size_t pos) const {
            if (pos >= N) {
                __msl_error("index out of range of bitset::test");
            }
            return base::test(pos);
        }
    };
}

#include <ad/ad_visual.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <mu/mu_adv_selchr_b.h>
#include <mu/mu_adv_selchr_c.h>
#include <mu/mu_adv_telop.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <string.h>

// The menu kind of a fighter, the fighter of a menu kind, and the colour file of one of its costumes.
class muMenu {
public:
    // BYTES: the symbols take three integers, the callers give one (as in sq_adventure.cpp).
    static int exchangeGmCharacterKind2MuSelchkind(int kind);
    static int exchangeMuSelchkind2GmCharacterKind(int selchKind);
    static int getFighterColorFileNo(int selchKind, int costume);
};

// The parameters of a movie (file 10 of movie/param/<jp or us>/<movie>.pac): its captions and its music.
// As in mu/mu_proc_movie_player.h, which this unit cannot include (it brings the class muMenu of mu/menu.h); only this
// unit uses m_unk64 and m_unk69.
struct muMovieTelopData {
    struct Telop {
        u32 m_start;                // 0x0 the frame of the movie the caption comes at
        int m_fadeIn;               // 0x4 half the frames of the fade in
        u32 m_length;               // 0x8 the frames from m_start to the start of the fade out
        int m_fadeOut;              // 0xC half the frames of the fade out
    };

    u8 m_unk0[0x18];
    Telop m_telops[4];              // 0x18
    u32 m_bgmId;                    // 0x58
    int m_bgmFrame;                 // 0x5C the frame of the movie the music starts at
    u32 m_bgmStart;                 // 0x60
    int m_unk64;                    // 0x64 the fade of the music at the end of the scene (sndSystem::stopBGM)
    bool m_hasBgm;                  // 0x68
    bool m_unk69;                   // 0x69 the music stops at the end of the scene
    u8 m_bgmVolume;                 // 0x6A in hundredths
    u8 m_movieVolume;               // 0x6B
};

// The movie scene of the adventure mode (module sora_scene): it plays a movie on a model with its captions and its music
// (START pauses it, A ends it in the pause). Then the players pick their characters, if the parameters ask for it.
// HYPOTHESIS: the names of the members follow muProcMoviePlayer, which plays the same movies, and the tasks they are for.
class scAdvVisual : public gfScene {
public:
    // The block that the sequence copies into the scene (in brackets: what the constructor sets).
    struct Param {
        int m_unk0;                 // 0x00 the movie (a GmMovieID) [5]
        int m_unk4;                 // 0x04 the character selection after the movie: 0 none, 1 type B, 2 type C [0]
        int m_unk8;                 // 0x08 the pad of the first player [0]
        int m_unkC;                 // 0x0C the pad of the second player [1]
        int m_unk10;                // 0x10 the mode of type B [0]
        int m_unk14;                // 0x14 the first word of the parameters of type C [0x3F]
        int m_unk18;                // 0x18 the second one [1]
        bool m_unk1C;               // 0x1C without a selection: type B shows the characters that were picked before
        bool m_unk1D;               // 0x1D the players get the first character of the list then
    };

    Param m_param;                  // 0x08
    int m_step;                     // 0x28 the step of process
    u32 m_totalFrame;               // 0x2C
    muAdvSelchrCResult* m_result;   // 0x30 where both types store what the players picked
    muAdvSelchrBTask* m_task34;     // 0x34
    muAdvSelchrCTask* m_task38;     // 0x38
    muAdvTelopTask* m_task3C;       // 0x3C the caption that is shown
    gfFileIOHandle* m_handles;      // 0x40 [0] the models, [1] the camera, [2] the parameters of the movie
    int m_unk44;                    // 0x44
    MuObject* m_object48;           // 0x48 the model the movie is drawn on
    MuObject* m_object4C;           // 0x4C the model that is shown in the pause
    void* m_buffer;                 // 0x50 the unpacked archive with the parameters of the movie
    gfArchive* m_archive;           // 0x54
    muMovieTelopData* m_telopData;  // 0x58
    int m_telopNo;                  // 0x5C the caption that comes next
    bool m_screenShown;             // 0x60 the model of the movie is in the scene
    bool m_bgmStarted;              // 0x61
    bool m_unk62;                   // 0x62 the characters are picked: step 6 waits until they are loaded

    scAdvVisual();
    static scAdvVisual* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    void setup();
    void load();
    void setCharaseleStep();
    bool isLoading();
};
static_assert(sizeof(scAdvVisual) == 0x64, "Class is wrong size!");

// scMemoryChange::isPreloadCharacter in the map; sc_memory_change.cpp defines it by its address.
extern "C" bool fn_1_385C(bool wait);

// The movie. HYPOTHESIS: a variable of this unit, no other one uses it (its .bss is not split).
extern adVisual* lbl_1_bss_1790;

// The picture of the pause model for each controller (gfPadType::PadType).
extern const u8 lbl_1_rodata_9C8[4];

scAdvVisual* scAdvVisual::create() {
    return new (Heaps::GlobalMode) scAdvVisual();
}

scAdvVisual::scAdvVisual()
    : gfScene("scAdvVisual"), m_step(0), m_result(NULL), m_task34(NULL), m_task38(NULL), m_task3C(NULL), m_handles(NULL),
      m_unk44(0), m_object48(NULL), m_object4C(NULL) {
    m_param.m_unk0 = 5;
    m_param.m_unk4 = 0;
    m_param.m_unk8 = 0;
    m_param.m_unkC = 1;
    m_param.m_unk10 = 0;
    m_param.m_unk14 = 0x3F;
    m_param.m_unk18 = 1;
}

void scAdvVisual::setModule() {
    setLoadModule("sora_adv_menu_visual.rel", false);
    setLoadModule("sora_adv_menu_telop.rel", false);
}

void scAdvVisual::start() {
    m_step = 0;
    m_screenShown = false;
    m_bgmStarted = false;
    g_sndSystem->stopBGM(0);
    load();
}

// Makes the model of the movie (scaled for the shape of the screen), the model of the pause and the camera, unpacks the
// parameters of the movie and prepares its music (as muProcMoviePlayer::setup).
void scAdvVisual::setup() {
    nw4r::g3d::ResFile chr(m_handles[0].getBuffer());
    nw4r::g3d::ResFile::Init(&chr);
    m_object48 = MuObject::create(&chr, "MenAdvChrCmn1000_TopN", 1, NULL, Heaps::MenuInstance);
    m_object4C = MuObject::create(&chr, "MenAdvChrCmn1001_TopN", 2, NULL, Heaps::MenuInstance);
    nw4r::g3d::ResNode node = m_object48->getNode("dammy");
    if (!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        ResNode_SetRotate(&node, 0.677116f, 0.6753247f, 1.0f);
    } else {
        ResNode_SetRotate(&node, 0.9028213f, 0.9004329f, 1.0f);
    }
    m_object4C->changeAnimN(0, 0x15, false, false);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_param.m_unk8, &pad);
    m_object4C->setFrameTex(lbl_1_rodata_9C8[pad.m_controllerType]);

    nw4r::g3d::ResFile camera(m_handles[1].getBuffer());
    nw4r::g3d::ResFile::Init(&camera);
    nw4r::g3d::ResAnmScn anmScn;
    anmScn = camera.GetResAnmScn(0);
    anmScn.Bind();
    g_gfSceneRoot->setInfoCamResAnm(&anmScn);

    void* packed = m_handles[2].getBuffer();
    m_handles[2].getSize();    // HYPOTHESIS: the packed size was read for a check that is gone; the call is in the original
    u32 size = CXGetUncompressedSize(packed);
    m_buffer = gfHeapManager::alloc(Heaps::MenuResource, size);
    CXUncompressLZ(packed, m_buffer);
    DCFlushRange(m_buffer, size);
    m_archive = new (Heaps::MenuInstance) gfArchive();
    m_archive->setFileImage(m_buffer, size, Heaps::MenuResource);
    m_telopData = static_cast<muMovieTelopData*>(m_archive->getData(Data_Type_Misc, 10, 0xFFFE));
    if (m_telopData != NULL && m_telopData->m_hasBgm) {
        g_sndSystem->prepareBGM(m_telopData->m_bgmId, 1);
    }
    g_gfApplication->unkD0.endKeepScreen();
}

// Starts to read the files (as muProcMoviePlayer::load).
void scAdvVisual::load() {
    char path[64] = "movie/param/";
    char ext[8] = ".pac";
    m_handles = new (Heaps::MenuInstance) gfFileIOHandle[3];
    m_handles[0].readRequest("menu/adventure/visual.brres", Heaps::MenuResource, 0, 0);
    if (!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_handles[1].readRequest("menu/defaultcamera/AdvMovie.brres", Heaps::MenuResource, 0, 0);
    } else {
        m_handles[1].readRequest("menu/defaultcamera/AdvMovieWide.brres", Heaps::MenuResource, 0, 0);
    }
    char name[32];
    gmGetMovieFileNameNoPath(name, static_cast<GmMovieID>(m_param.m_unk0));
    if (g_GameGlobal->getLanguage() == 0) {
        strcat(path, "jp/");
    } else {
        strcat(path, "us/");
    }
    strcat(path, name);
    strcat(path, ext);
    m_handles[2].readRequest(path, Heaps::MenuResource, 0, 0);
}

// The movie is over: starts the character selection (step 6), or ends the scene if there is none (step 7).
void scAdvVisual::setCharaseleStep() {
    if (m_task3C != NULL) {
        m_task3C->kill();
    }
    if (m_param.m_unk4 != 0) {
        lbl_1_bss_1790->setLastFrame();
        if (m_param.m_unk4 == 1) {
            muAdvSelchrBTaskParam param;
            param.m_mode = m_param.m_unk10;
            param.m_pad1 = m_param.m_unk8;
            param.m_pad2 = m_param.m_unkC;
            param.m_result = m_result;
            m_task34 = muAdvSelchrBTask::create(&param, Heaps::MenuInstance, Heaps::MenuResource);
        } else if (m_param.m_unk4 == 2) {
            // The words and flags that muAdvSelchrCTask::initProc reads.
            u32 param[7] = { 0, 0, 0, 0, 0, 0, 0 };
            param[0] = m_param.m_unk14;
            param[1] = m_param.m_unk18;
            param[3] = m_param.m_unk8;
            param[4] = m_param.m_unkC;
            *static_cast<muAdvSelchrCResult**>(static_cast<void*>(&param[6])) = m_result;
            if (gfSceneManager::getInstance()->m_memoryLayout == 2) {
                static_cast<bool*>(static_cast<void*>(&param[2]))[2] = true;
            }
            m_task38 = muAdvSelchrCTask::create(param, Heaps::MenuInstance, Heaps::MenuResource);
        }
        m_step = 6;
    } else if (m_param.m_unk1C) {
        if (m_param.m_unk1D) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            melee->m_playersInitData[0].m_characterKind = advData->m_charList.m_kinds[0];
            melee->m_playersInitData[0].m_state = 0;
            int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(melee->m_playersInitData[0].m_characterKind);
            melee->m_playersInitData[0].m_colorFileNo =
                selchKind == muAdvSelchrCTask::CharKind_None ? 0 : muMenu::getFighterColorFileNo(selchKind, 0);
            melee->m_playersInitData[0].m_colorNo = 0;
            if (advData->m_flags.m_unk2) {
                melee->m_playersInitData[1].m_characterKind = advData->m_charList.m_kinds[0];
                melee->m_playersInitData[1].m_state = 0;
                int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(melee->m_playersInitData[1].m_characterKind);
                melee->m_playersInitData[1].m_colorFileNo =
                    selchKind == muAdvSelchrCTask::CharKind_None ? 0 : muMenu::getFighterColorFileNo(selchKind, 1);
                melee->m_playersInitData[1].m_colorNo = 1;
            }
        }
        m_param.m_unk10 = 0xFFFF;
        muAdvSelchrBTaskParam param;
        param.m_mode = m_param.m_unk10;
        param.m_pad1 = m_param.m_unk8;
        param.m_pad2 = m_param.m_unkC;
        param.m_result = m_result;
        m_task34 = muAdvSelchrBTask::create(&param, Heaps::MenuInstance, Heaps::MenuResource);
        m_unk62 = true;
        m_step = 6;
    } else {
        m_step = 7;
    }
    if (m_telopData != NULL && m_telopData->m_hasBgm && !m_bgmStarted) {
        g_sndSystem->setBGMVol(false, 0.01f * m_telopData->m_bgmVolume);
        g_sndSystem->startBGM(m_telopData->m_bgmId, m_telopData->m_bgmStart);
        m_bgmStarted = true;
    }
}

// Whether a file is still being read (as muProcMoviePlayer::isLoading).
inline bool scAdvVisual::isLoading() {
    for (int i = 0; i < 3; i++) {
        if (m_handles[i].isReady()) {
            m_handles[i].getReturnStatus();
        } else {
            return true;
        }
    }
    return false;
}

// Adds the time since the last update to the play time of the adventure (as adAutoSave::init, and as the same helper of
// mu_adv_saveload.cpp).
static inline void updatePlayTime() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (!adv->m_flags.m_unk1 && !adv->m_flags.m_unk0) {
        // BYTES: declared in this order, for the registers.
        s64 totalElapsed, playElapsed, totalTicks, playTicks;
        playTicks = adv->m_playTicks;
        totalTicks = adv->m_totalTicks;
        s64 now = OSGetTime();
        playElapsed = now - g_GameGlobal->m_advData->m_playStamp;
        totalElapsed = now - g_GameGlobal->m_advData->m_totalStamp;
        playElapsed -= playElapsed % (OS_TIME_SPEED / 60);
        totalElapsed -= totalElapsed % (OS_TIME_SPEED / 60);
        if (!g_GameGlobal->m_advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        s64 limit = (s64)OS_TIME_SPEED * 3599999;
        if (playTicks > limit) {
            playTicks = limit;
        }
        if (totalTicks > limit) {
            totalTicks = limit;
        }
        g_GameGlobal->m_advData->m_playTicks = playTicks;
        g_GameGlobal->m_advData->m_totalTicks = totalTicks;
        g_GameGlobal->m_advData->m_playFrames += playElapsed / (OS_TIME_SPEED / 60);
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        gmAdvData* stamps = g_GameGlobal->m_advData;
        stamps->m_playStamp = OSGetTime();
        stamps = g_GameGlobal->m_advData;
        stamps->m_totalStamp = OSGetTime();
    }
}

s32 scAdvVisual::process() {
    gfPadStatus pad;
    int frame;
    g_gfPadSystem->getSysPadStatus(m_param.m_unk8, &pad);
    if (m_step >= 4 && lbl_1_bss_1790 != NULL) {
        frame = lbl_1_bss_1790->m_frame;
        if (frame >= 0 && !m_screenShown) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_object48->m_sceneModel);
            m_screenShown = true;
        }
    } else {
        frame = -1;
    }
    switch (m_step) {
    case 0:    // the files are read
        if (!isLoading()) {
            setup();
            m_step = 1;
        }
        break;
    case 1:    // the music of the movie is prepared, then the movie is opened
        if (m_telopData != NULL && m_telopData->m_hasBgm && !g_sndSystem->isPreparedBGM(m_telopData->m_bgmId)) {
            break;
        }
        {
            char path[32];
            gmGetMovieFileName(path, static_cast<GmMovieID>(m_param.m_unk0));
            lbl_1_bss_1790 = new (Heaps::MenuInstance) adVisual;
            lbl_1_bss_1790->setMovieFilename(path);
            lbl_1_bss_1790->setScnMdl(m_object48->m_sceneModel, 0);
            m_step = 2;
        }
        break;
    case 2:    // waits until the movie can play
        if (lbl_1_bss_1790->m_state == adVisual::State_Ready) {
            m_totalFrame = lbl_1_bss_1790->m_frameCount;
            m_step = 3;
        }
        break;
    case 3:    // starts the movie
        if (m_telopData != NULL) {
            lbl_1_bss_1790->setVolume(m_telopData->m_movieVolume);
        }
        if (lbl_1_bss_1790->playStart()) {
            m_step = 4;
            m_unk62 = false;
        }
        m_telopNo = 0;
        break;
    case 4:    // the movie plays
        if (frame >= 0 && frame >= m_totalFrame - 1) {
            setCharaseleStep();
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
            updatePlayTime();
            m_step = 5;
            lbl_1_bss_1790->setPause();
            if (m_task3C != NULL) {
                m_task3C->setPaused(true);
            }
            g_gfSceneRoot->remove(m_object4C->m_sceneModel);
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_object4C->m_sceneModel);
            m_object4C->setFrameNode(0.0f);
            m_object4C->setFrameMatCol(0.0f);
            m_object4C->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            m_object4C->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
        if (m_telopNo < 4 && m_telopData != NULL) {
            if (frame >= 0 && frame >= m_telopData->m_telops[m_telopNo].m_start) {
                if (m_task3C == NULL) {
                    muAdvTelopParam param;
                    param.m_texIndex = m_telopNo;
                    param.m_hold = m_telopData->m_telops[m_telopNo].m_start + m_telopData->m_telops[m_telopNo].m_length;
                    param.m_fadeIn = m_telopData->m_telops[m_telopNo].m_fadeIn * 2;
                    param.m_fadeOut = m_telopData->m_telops[m_telopNo].m_fadeOut * 2;
                    param.m_archive = m_archive;
                    m_task3C = muAdvTelopTask::create(&param);
                }
                m_telopNo++;
            }
            if (m_task3C != NULL) {
                m_task3C->m_frame = frame;
            }
        }
        if (m_telopData != NULL && frame >= m_telopData->m_bgmFrame) {
            // BYTES: the data is tested a second time.
            if (m_telopData != NULL && m_telopData->m_hasBgm && !m_bgmStarted) {
                g_sndSystem->setBGMVol(false, 0.01f * m_telopData->m_bgmVolume);
                g_sndSystem->startBGM(m_telopData->m_bgmId, m_telopData->m_bgmStart);
                m_bgmStarted = true;
            }
        }
        break;
    case 5: {  // the pause
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(m_param.m_unk8, &status);
        m_object4C->setFrameTex(lbl_1_rodata_9C8[status.m_controllerType]);
        g_gfSceneRoot->layerUpdateFrame(gfSceneRoot::Layer_Info);
        if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
            gmAdvData* stamps = g_GameGlobal->m_advData;
            stamps->m_playStamp = OSGetTime();
            stamps = g_GameGlobal->m_advData;
            stamps->m_totalStamp = OSGetTime();
            m_step = 4;
            if (m_task3C != NULL) {
                m_task3C->setPaused(false);
            }
            lbl_1_bss_1790->resetPause();
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::A) {
            g_gfSceneRoot->remove(m_object4C->m_sceneModel);
            gmAdvData* stamps = g_GameGlobal->m_advData;
            stamps->m_playStamp = OSGetTime();
            stamps = g_GameGlobal->m_advData;
            stamps->m_totalStamp = OSGetTime();
            setCharaseleStep();
        }
        if (m_step != 5) {
            g_gfSceneRoot->remove(m_object4C->m_sceneModel);
        }
        break;
    }
    case 6: {  // the players pick their characters
        bool selected = false;
        if (m_task34 != NULL) {
            if (m_task34->m_state == 0) {
                break;
            }
            if (m_unk62) {
                if (fn_1_385C(false)) {
                    m_step = 8;
                }
            } else if (m_task34->isSelected()) {
                m_unk62 = selected = true;
            }
        }
        if (m_task38 != NULL) {
            if (m_task38->m_state == 0) {
                break;
            }
            if (m_unk62) {
                if (fn_1_385C(false)) {
                    m_step = 8;
                }
            } else if (m_task38->isSelected()) {
                m_unk62 = selected = true;
            }
        }
        if (selected) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            gmGlobalModeMelee* melee = g_GameGlobal->getGlobalVsMeleeCondition();
            if (m_result->m_kind[0] != muAdvSelchrCTask::CharKind_None) {
                int kind;
                if (m_result->m_kind[0] == muAdvSelchrCTask::CharKind_PokeTrainer) {
                    kind = Character_PokeZenigame_Trainer;
                    if (advData->unk4898[Character_PokeLizardon_Trainer]) {
                        kind = Character_PokeLizardon_Trainer;
                    }
                } else {
                    kind = muMenu::exchangeMuSelchkind2GmCharacterKind(m_result->m_kind[0]);
                }
                melee->m_playersInitData[0].m_characterKind = kind;
                melee->m_playersInitData[0].m_state = 0;
                int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(melee->m_playersInitData[0].m_characterKind);
                melee->m_playersInitData[0].m_colorFileNo =
                    selchKind == muAdvSelchrCTask::CharKind_None ? 0 : muMenu::getFighterColorFileNo(selchKind, 0);
                melee->m_playersInitData[0].m_colorNo = 0;
            }
            if (m_result->m_kind2 != muAdvSelchrCTask::CharKind_None) {
                int kind;
                if (m_result->m_kind2 == muAdvSelchrCTask::CharKind_PokeTrainer) {
                    kind = Character_PokeZenigame_Trainer;
                    if (advData->unk4898[Character_PokeLizardon_Trainer]) {
                        kind = Character_PokeLizardon_Trainer;
                    }
                } else {
                    kind = muMenu::exchangeMuSelchkind2GmCharacterKind(m_result->m_kind2);
                }
                melee->m_playersInitData[1].m_characterKind = kind;
                melee->m_playersInitData[1].m_state = 0;
                if (melee->m_playersInitData[0].m_state != 3 &&
                    melee->m_playersInitData[0].m_characterKind == melee->m_playersInitData[1].m_characterKind) {
                    int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(melee->m_playersInitData[1].m_characterKind);
                    melee->m_playersInitData[1].m_colorFileNo =
                        selchKind == muAdvSelchrCTask::CharKind_None ? 0 : muMenu::getFighterColorFileNo(selchKind, 1);
                    melee->m_playersInitData[1].m_colorNo = 1;
                } else {
                    int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(melee->m_playersInitData[1].m_characterKind);
                    melee->m_playersInitData[1].m_colorFileNo =
                        selchKind == muAdvSelchrCTask::CharKind_None ? 0 : muMenu::getFighterColorFileNo(selchKind, 0);
                    melee->m_playersInitData[1].m_colorNo = 0;
                }
            }
        }
        if (m_step == 6 && !m_unk62) {
            // Z (HYPOTHESIS: 0x400000 is a button of the Wii Remote) plays the movie again.
            bool replay = false;
            if (pad.m_controllerType == gfPadType::WIIMOTE) {
                if (pad.m_buttonsPressedThisFrame.bits & 0x400000) {
                    replay = true;
                }
            } else {
                if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Z) {
                    replay = true;
                }
            }
            if (replay) {
                if (m_task34 != NULL) {
                    m_task34->exit();
                    m_task34 = NULL;
                }
                if (m_task38 != NULL) {
                    m_task38->exit();
                    m_task38 = NULL;
                }
                g_gfSceneRoot->remove(m_object48->m_sceneModel);
                m_screenShown = false;
                lbl_1_bss_1790->exit();
                lbl_1_bss_1790 = NULL;
                m_bgmStarted = false;
                m_telopNo = 0;
                g_sndSystem->stopBGM(0);
                if (m_telopData != NULL && m_telopData->m_hasBgm) {
                    g_sndSystem->prepareBGM(m_telopData->m_bgmId, 1);
                }
                m_step = 1;
            }
        }
        break;
    }
    case 7:
        m_step = 8;
        break;
    }
    if (m_task3C != NULL && !m_task3C->isAlive()) {
        m_task3C->exit();
        m_task3C = NULL;
    }
    if (m_step == 8) {
        if (m_telopData != NULL && m_telopData->m_unk69) {
            g_sndSystem->stopBGM(m_telopData->m_unk64);
        }
        gfSceneManager* manager = gfSceneManager::getInstance();
        manager->unk1 = 0;
        manager->processStep = 2;
    }
    return 0;
}

s32 scAdvVisual::exit() {
    if (lbl_1_bss_1790 != NULL) {
        lbl_1_bss_1790->exit();
        lbl_1_bss_1790 = NULL;
    }
    if (m_handles != NULL) {
        for (int i = 0; i < 3; i++) {
            gfHeapManager::free(m_handles[i].getBuffer());
            m_handles[i].release();
        }
        delete[] m_handles;
        m_handles = NULL;
    }
    if (m_object48 != NULL) {
        delete m_object48;
        m_object48 = NULL;
    }
    if (m_object4C != NULL) {
        delete m_object4C;
        m_object4C = NULL;
    }
    g_gfSceneRoot->removeInfoCamResAnm();
    if (m_task34 != NULL) {
        m_task34->exit();
        m_task34 = NULL;
    }
    if (m_task38 != NULL) {
        m_task38->exit();
        m_task38 = NULL;
    }
    if (m_task3C != NULL) {
        m_task3C->exit();
        m_task3C = NULL;
    }
    if (m_archive != NULL) {
        delete m_archive;
        m_archive = NULL;
    }
    if (m_buffer != NULL) {
        gfHeapManager::free(m_buffer);
        m_buffer = NULL;
    }
    g_gfApplication->unkD0.startKeepScreen();
    return 0;
}

// BYTES: the table comes after the constants of the functions.
const u8 lbl_1_rodata_9C8[4] = { 0, 2, 3, 1 };

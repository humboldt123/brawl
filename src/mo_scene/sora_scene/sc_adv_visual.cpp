#define SQ_ADVENTURE_IMPL
#define ST_ADVENTURE2_IMPL
#include <types.h>

#include <sq/sq_bitset.h>

#include <ad/ad_visual.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mu/mu_adv_selchr_b.h>
#include <mu/mu_adv_selchr_c.h>
#include <mu/mu_adv_telop.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <revolution/CX.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <sq/sq_setup.h>
#include <string.h>
#include <sq/sq_global.h>

// scMemoryChange::isPreloadCharacter
extern "C" bool fn_1_385C(bool wait);

// The settings of a movie (the first entry of its file in movie/param).
// HYPOTHESIS: the names follow how the scene uses the fields.
struct scAdvVisualMovieInfo {
    // A caption that is shown over the movie.
    struct Telop {
        u32 m_startFrame;       // 0x0
        int m_fadeIn;           // 0x4 in frames of the movie (half the frames of the menu)
        int m_hold;             // 0x8
        int m_fadeOut;          // 0xC
    };

    u8 m_unk00[0x18];
    Telop m_telops[4];          // 0x18
    int m_bgmId;                // 0x58
    int m_bgmStartFrame;        // 0x5C
    int m_bgmFade;              // 0x60
    int m_stopBgmFade;          // 0x64
    bool m_hasBgm;              // 0x68
    bool m_isStopBgm;           // 0x69 the music is stopped when the scene ends
    u8 m_bgmVolume;             // 0x6A in percent
    u8 m_volume;                // 0x6B of the movie
};

// What the scene gives to the character select menu of type C.
// HYPOTHESIS: the menu declares its parameter as seven words.
struct scAdvVisualSelchrCParam {
    int m_mask;                 // 0x00
    int m_kind;                 // 0x04
    u8 m_unk08[2];
    bool m_isDifferentLayout;   // 0x0A
    u8 m_unk0B;
    int m_pad1;                 // 0x0C
    int m_pad2;                 // 0x10
    int m_unk14;
    void* m_result;             // 0x18
};
static_assert(sizeof(scAdvVisualSelchrCParam) == 0x1C, "Class is wrong size!");

// The movie scene of the adventure mode (module sora_scene): it plays the cut scenes (sora_adv_menu_visual.rel) and the
// character select steps between them (sora_adv_menu_telop.rel).
// HYPOTHESIS: the member names follow how process uses them.
class scAdvVisual : public gfScene {
public:
    // Which menu follows the movie.
    enum SelcharType {
        Selchar_None = 0,
        Selchar_B = 1,
        Selchar_C = 2,
    };

    enum Step {
        Step_Load = 0,
        Step_Create = 1,
        Step_WaitMovie = 2,
        Step_Start = 3,
        Step_Play = 4,
        Step_Pause = 5,
        Step_Selchar = 6,
        Step_NoSelchar = 7,
        Step_End = 8,
    };

    // The movie parameters the constructor sets (0x8..0x20).
    struct Param {
        int m_movieId;          // 0x08 (5)
        int m_selcharType;      // 0x0C
        int m_pad1;             // 0x10 the pad of the first player
        int m_pad2;             // 0x14
        int m_modeB;            // 0x18 the mode of the menu of type B
        int m_maskC;            // 0x1C the first two parameters of the menu of type C (0x3F, 1)
        int m_kindC;            // 0x20
    };

    Param m_param;              // 0x08
    bool m_isShowMember;        // 0x24 the result of the picks is shown after a movie without a menu
    bool m_isSetPlayer;         // 0x25 the first fighter of the team becomes the fighter of the players
    u8 m_unk26[2];
    int m_step;                 // 0x28
    int m_frameCount;           // 0x2C how many frames the movie has
    muAdvSelchrBResult* m_result; // 0x30 the picks of the menu
    muAdvSelchrBTask* m_selcharB; // 0x34
    muAdvSelchrCTask* m_selcharC; // 0x38
    muAdvTelopTask* m_telop;    // 0x3C
    gfFileIOHandle* m_handles;  // 0x40 the models, the camera and the settings of the movie
    int m_unk44;
    MuObject* m_screen;         // 0x48 the model that shows the movie
    MuObject* m_pauseObject;    // 0x4C the model of the pause
    void* m_buffer;             // 0x50
    gfArchive* m_archive;       // 0x54
    scAdvVisualMovieInfo* m_movieInfo; // 0x58
    int m_telopIndex;           // 0x5C the caption that is next
    bool m_isShowScreen;        // 0x60
    bool m_isStartBgm;          // 0x61
    bool m_isSelected;          // 0x62 the players picked their characters

    scAdvVisual();
    static scAdvVisual* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
    void setup();
    void load();
    void setCharaseleStep();
};
static_assert(sizeof(scAdvVisual) == 0x64, "Class is wrong size!");

scAdvVisual* scAdvVisual::create() {
    return new (Heaps::GlobalMode) scAdvVisual();
}

scAdvVisual::scAdvVisual()
    : gfScene("scAdvVisual"), m_step(Step_Load), m_result(NULL), m_selcharB(NULL), m_selcharC(NULL), m_telop(NULL), m_handles(NULL),
      m_unk44(0), m_screen(NULL), m_pauseObject(NULL) {
    m_param.m_movieId = 5;
    m_param.m_selcharType = 0;
    m_param.m_pad1 = 0;
    m_param.m_pad2 = 1;
    m_param.m_modeB = 0;
    m_param.m_maskC = 0x3F;
    m_param.m_kindC = 1;
}

void scAdvVisual::setModule() {
    setLoadModule("sora_adv_menu_visual.rel", false);
    setLoadModule("sora_adv_menu_telop.rel", false);
}

void scAdvVisual::start() {
    m_step = Step_Load;
    m_isShowScreen = false;
    m_isStartBgm = false;
    g_sndSystem->stopBGM(0);
    load();
}

// The movie task of the module (sora_scene bss 0x1790).
extern adVisual* lbl_1_bss_1790;

// The frame of the pause model for each type of controller.
extern const u8 scAdvVisualPauseFrames[8];

// Creates the models and unpacks the settings of the movie once the files are loaded.
void scAdvVisual::setup() {
    nw4r::g3d::ResFile resFile(m_handles[0].getBuffer());
    nw4r::g3d::ResFile::Init(&resFile);
    m_screen = MuObject::create(&resFile, "MenAdvChrCmn1000_TopN", 1, NULL, Heaps::MenuInstance);
    m_pauseObject = MuObject::create(&resFile, "MenAdvChrCmn1001_TopN", 2, NULL, Heaps::MenuInstance);
    nw4r::g3d::ResNode node = m_screen->getNode("dammy");
    if (!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        ResNode_SetRotate(&node, 0.677116f, 0.6753247f, 1.0f);
    } else {
        ResNode_SetRotate(&node, 0.9028213f, 0.9004329f, 1.0f);
    }
    m_pauseObject->changeAnimN(0, 0x15, false, false);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_param.m_pad1, &pad);
    m_pauseObject->setFrameTex(scAdvVisualPauseFrames[pad.m_controllerType]);

    nw4r::g3d::ResFile cameraFile(m_handles[1].getBuffer());
    nw4r::g3d::ResFile::Init(&cameraFile);
    nw4r::g3d::ResAnmScn camera;
    camera = cameraFile.GetResAnmScn(0);
    camera.Bind(camera);
    g_gfSceneRoot->setInfoCamResAnm(&camera);

    const void* packed = m_handles[2].getBuffer();
    m_handles[2].getSize();
    u32 size = CXGetUncompressedSize(packed);
    m_buffer = gfHeapManager::alloc(Heaps::MenuResource, size);
    CXUncompressLZ(const_cast<void*>(packed), m_buffer);
    DCFlushRange(m_buffer, size);
    m_archive = new (Heaps::MenuInstance) gfArchive();
    m_archive->setFileImage(m_buffer, size, Heaps::MenuResource);
    m_movieInfo =
        static_cast<scAdvVisualMovieInfo*>(m_archive->getData(Data_Type_Misc, 10, 0xFFFE));
    if (m_movieInfo != NULL && m_movieInfo->m_hasBgm) {
        g_sndSystem->prepareBGM(m_movieInfo->m_bgmId, 1);
    }
    g_gfApplication->unkD0.endKeepScreen();
}

// Loads the models, the camera and the settings of the movie.
void scAdvVisual::load() {
    char paramPath[0x40] = "movie/param/";
    char movieName[0x20];
    char extension[8] = ".pac";
    m_handles = new (Heaps::MenuInstance) gfFileIOHandle[3];
    m_handles[0].readRequest("menu/adventure/visual.brres", Heaps::MenuResource, 0, 0);
    if (!g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_handles[1].readRequest("menu/defaultcamera/AdvMovie.brres", Heaps::MenuResource, 0, 0);
    } else {
        m_handles[1].readRequest("menu/defaultcamera/AdvMovieWide.brres", Heaps::MenuResource, 0, 0);
    }
    gmGetMovieFileNameNoPath(movieName, (GmMovieID)m_param.m_movieId);
    if (g_GameGlobal->getLanguage() == 0) {
        strcat(paramPath, "jp/");
    } else {
        strcat(paramPath, "us/");
    }
    strcat(paramPath, movieName);
    strcat(paramPath, extension);
    m_handles[2].readRequest(paramPath, Heaps::MenuResource, 0, 0);
}

static inline void scAdvVisualSetColor(gmPlayerInitData* player, int costume) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(player->m_characterKind);
    player->m_colorFileNo = selchKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind, costume);
    player->m_colorNo = costume;
}

// The movie is over: starts the menu where the players pick their characters, if there is one.
void scAdvVisual::setCharaseleStep() {
    if (m_telop != NULL) {
        m_telop->kill();
    }
    if (m_param.m_selcharType != Selchar_None) {
        lbl_1_bss_1790->setLastFrame();
        if (m_param.m_selcharType == Selchar_B) {
            muAdvSelchrBTaskParam param;
            param.m_mode = m_param.m_modeB;
            param.m_pad1 = m_param.m_pad1;
            param.m_pad2 = m_param.m_pad2;
            param.m_result = m_result;
            m_selcharB = muAdvSelchrBTask::create(&param, Heaps::MenuInstance, Heaps::MenuResource);
        } else if (m_param.m_selcharType == Selchar_C) {
            scAdvVisualSelchrCParam param = { 0 };
            param.m_mask = m_param.m_maskC;
            param.m_kind = m_param.m_kindC;
            param.m_pad1 = m_param.m_pad1;
            param.m_pad2 = m_param.m_pad2;
            param.m_result = m_result;
            if (gfSceneManager::getInstance()->m_memoryLayout == 2) {
                param.m_isDifferentLayout = true;
            }
            m_selcharC = muAdvSelchrCTask::create(reinterpret_cast<u32*>(&param), Heaps::MenuInstance, Heaps::MenuResource);
        }
        m_step = Step_Selchar;
    } else if (m_isShowMember) {
        if (m_isSetPlayer) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
            mode->m_playersInitData[0].m_characterKind = advData->m_charList.m_kinds[0];
            mode->m_playersInitData[0].m_state = 0;
            scAdvVisualSetColor(&mode->m_playersInitData[0], 0);
            if (advData->m_flags.m_unk2) {
                mode->m_playersInitData[1].m_characterKind = advData->m_charList.m_kinds[0];
                mode->m_playersInitData[1].m_state = 0;
                scAdvVisualSetColor(&mode->m_playersInitData[1], 1);
            }
        }
        m_param.m_modeB = 0xFFFF;
        muAdvSelchrBTaskParam param;
        param.m_mode = m_param.m_modeB;
        param.m_pad1 = m_param.m_pad1;
        param.m_pad2 = m_param.m_pad2;
        param.m_result = m_result;
        m_selcharB = muAdvSelchrBTask::create(&param, Heaps::MenuInstance, Heaps::MenuResource);
        m_isSelected = true;
        m_step = Step_Selchar;
    } else {
        m_step = Step_NoSelchar;
    }
    if (m_movieInfo != NULL && m_movieInfo->m_hasBgm && !m_isStartBgm) {
        g_sndSystem->setBGMVol(false, m_movieInfo->m_bgmVolume * 0.01f);
        g_sndSystem->startBGM(m_movieInfo->m_bgmId, m_movieInfo->m_bgmFade);
        m_isStartBgm = true;
    }
}

static inline bool scAdvVisualIsLoading(scAdvVisual* scene) {
    for (int i = 0; i < 3; i++) {
        if (scene->m_handles[i].isReady()) {
            scene->m_handles[i].getReturnStatus();
        } else {
            return true;
        }
    }
    return false;
}

// HYPOTHESIS: inlines of the adventure data; the names follow adAutoSave::init, which has the same code.
static inline void scAdvVisualResetPlayTime() {
    gmAdvData* playData = g_GameGlobal->m_advData;
    playData->m_playStamp = OSGetTime();
    gmAdvData* totalData = g_GameGlobal->m_advData;
    totalData->m_totalStamp = OSGetTime();
}

static inline void scAdvVisualUpdatePlayTime() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (!advData->m_flags.m_unk1 && !advData->m_flags.m_unk0) {
        s64 totalElapsed;
        s64 playElapsed;
        s64 totalTicks;
        s64 playTicks;
        playTicks = advData->m_playTicks;
        totalTicks = advData->m_totalTicks;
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
        if (playTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            playTicks = OS_SEC_TO_TICKS((s64)3599999);
        }
        if (totalTicks > OS_SEC_TO_TICKS((s64)3599999)) {
            totalTicks = OS_SEC_TO_TICKS((s64)3599999);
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
        scAdvVisualResetPlayTime();
    }
}

s32 scAdvVisual::process() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_param.m_pad1, &pad);
    int frame;
    if (m_step >= Step_Play && lbl_1_bss_1790 != NULL) {
        frame = lbl_1_bss_1790->m_frame;
        if (frame >= 0 && !m_isShowScreen) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_screen->m_sceneModel);
            m_isShowScreen = true;
        }
    } else {
        frame = -1;
    }
    switch (m_step) {
    case Step_Load:
        if (!scAdvVisualIsLoading(this)) {
            setup();
            m_step = Step_Create;
        }
        break;
    case Step_Create:
        if (m_movieInfo == NULL || !m_movieInfo->m_hasBgm || g_sndSystem->isPreparedBGM(m_movieInfo->m_bgmId)) {
            char movieName[0x20];
            gmGetMovieFileName(movieName, (GmMovieID)m_param.m_movieId);
            lbl_1_bss_1790 = new (Heaps::MenuInstance) adVisual();
            lbl_1_bss_1790->setMovieFilename(movieName);
            lbl_1_bss_1790->setScnMdl(m_screen->m_sceneModel, 0);
            m_step = Step_WaitMovie;
        }
        break;
    case Step_WaitMovie:
        if (lbl_1_bss_1790->m_state == adVisual::State_Ready) {
            m_frameCount = lbl_1_bss_1790->m_frameCount;
            m_step = Step_Start;
        }
        break;
    case Step_Start:
        if (m_movieInfo != NULL) {
            lbl_1_bss_1790->setVolume(m_movieInfo->m_volume);
        }
        if (lbl_1_bss_1790->playStart()) {
            m_step = Step_Play;
            m_isSelected = false;
        }
        m_telopIndex = 0;
        break;
    case Step_Play:
        if (frame >= 0 && (u32)frame >= (u32)(m_frameCount - 1)) {
            setCharaseleStep();
        } else if (pad.m_buttonsPressedThisFrame.bits & 0x1000) {
            scAdvVisualUpdatePlayTime();
            m_step = Step_Pause;
            lbl_1_bss_1790->setPause();
            if (m_telop != NULL) {
                m_telop->setPaused(true);
            }
            g_gfSceneRoot->remove(m_pauseObject->m_sceneModel);
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_pauseObject->m_sceneModel);
            m_pauseObject->setFrameNode(0.0f);
            m_pauseObject->setFrameMatCol(0.0f);
            m_pauseObject->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            m_pauseObject->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
        if (m_telopIndex < 4 && m_movieInfo != NULL) {
            if (frame >= 0 && (u32)frame >= m_movieInfo->m_telops[m_telopIndex].m_startFrame) {
                if (m_telop == NULL) {
                    muAdvTelopParam param;
                    param.m_texIndex = m_telopIndex;
                    param.m_hold = m_movieInfo->m_telops[m_telopIndex].m_startFrame + m_movieInfo->m_telops[m_telopIndex].m_hold;
                    param.m_fadeIn = m_movieInfo->m_telops[m_telopIndex].m_fadeIn * 2;
                    param.m_fadeOut = m_movieInfo->m_telops[m_telopIndex].m_fadeOut * 2;
                    param.m_archive = m_archive;
                    m_telop = muAdvTelopTask::create(&param);
                }
                m_telopIndex++;
            }
            if (m_telop != NULL) {
                m_telop->m_frame = frame;
            }
        }
        if (m_movieInfo != NULL && frame >= m_movieInfo->m_bgmStartFrame) {
            if (m_movieInfo != NULL && m_movieInfo->m_hasBgm && !m_isStartBgm) {
                g_sndSystem->setBGMVol(false, m_movieInfo->m_bgmVolume * 0.01f);
                g_sndSystem->startBGM(m_movieInfo->m_bgmId, m_movieInfo->m_bgmFade);
                m_isStartBgm = true;
            }
        }
        break;
    case Step_Pause: {
        gfPadStatus typePad;
        g_gfPadSystem->getSysPadStatus(m_param.m_pad1, &typePad);
        m_pauseObject->setFrameTex(scAdvVisualPauseFrames[typePad.m_controllerType]);
        g_gfSceneRoot->layerUpdateFrame(gfSceneRoot::Layer_Info);
        if (pad.m_buttonsPressedThisFrame.bits & 0x1000) {
            scAdvVisualResetPlayTime();
            m_step = Step_Play;
            if (m_telop != NULL) {
                m_telop->setPaused(false);
            }
            lbl_1_bss_1790->resetPause();
        } else if (pad.m_buttonsPressedThisFrame.bits & 0x100) {
            g_gfSceneRoot->remove(m_pauseObject->m_sceneModel);
            scAdvVisualResetPlayTime();
            setCharaseleStep();
        }
        if (m_step != Step_Pause) {
            g_gfSceneRoot->remove(m_pauseObject->m_sceneModel);
        }
        break;
    }
    case Step_Selchar: {
        bool isDecided = false;
        if (m_selcharB != NULL) {
            if (m_selcharB->m_state == 0) {
                break;
            }
            if (m_isSelected) {
                if (fn_1_385C(false)) {
                    m_step = Step_End;
                }
            } else if (m_selcharB->isSelected()) {
                isDecided = true;
                m_isSelected = true;
            }
        }
        if (m_selcharC != NULL) {
            if (m_selcharC->m_state == 0) {
                break;
            }
            if (m_isSelected) {
                if (fn_1_385C(false)) {
                    m_step = Step_End;
                }
            } else if (m_selcharC->isSelected()) {
                isDecided = true;
                m_isSelected = true;
            }
        }
        if (isDecided) {
            gmAdvData* advData = sqGetAdvData(g_GameGlobal);
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            if (m_result->m_kind[0] != 0x28) {
                int kind;
                if (m_result->m_kind[0] == 0x1B) {
                    kind = 0x1F;
                    if (advData->unk4898[0x1D]) {
                        kind = 0x1D;
                    }
                } else {
                    kind = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(m_result->m_kind[0]);
                }
                mode->m_playersInitData[0].m_characterKind = kind;
                mode->m_playersInitData[0].m_state = 0;
                scAdvVisualSetColor(&mode->m_playersInitData[0], 0);
            }
            if (m_result->m_unk54 != 0x28) {
                int kind;
                if (m_result->m_unk54 == 0x1B) {
                    kind = 0x1F;
                    if (advData->unk4898[0x1D]) {
                        kind = 0x1D;
                    }
                } else {
                    kind = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(m_result->m_unk54);
                }
                mode->m_playersInitData[1].m_characterKind = kind;
                mode->m_playersInitData[1].m_state = 0;
                if (mode->m_playersInitData[0].m_state != 3 &&
                    mode->m_playersInitData[0].m_characterKind == mode->m_playersInitData[1].m_characterKind) {
                    scAdvVisualSetColor(&mode->m_playersInitData[1], 1);
                } else {
                    scAdvVisualSetColor(&mode->m_playersInitData[1], 0);
                }
            }
        }
        if (m_step == Step_Selchar && !m_isSelected) {
            bool isReplay = false;
            if (pad.m_controllerType == gfPadType::WIIMOTE) {
                if (pad.m_buttonsPressedThisFrame.bits & 0x400000) {
                    isReplay = true;
                }
            } else if (pad.m_buttonsPressedThisFrame.bits & 0x10) {
                isReplay = true;
            }
            if (isReplay) {
                if (m_selcharB != NULL) {
                    m_selcharB->exit();
                    m_selcharB = NULL;
                }
                if (m_selcharC != NULL) {
                    m_selcharC->exit();
                    m_selcharC = NULL;
                }
                g_gfSceneRoot->remove(m_screen->m_sceneModel);
                m_isShowScreen = false;
                lbl_1_bss_1790->exit();
                lbl_1_bss_1790 = NULL;
                m_isStartBgm = false;
                m_telopIndex = 0;
                g_sndSystem->stopBGM(0);
                if (m_movieInfo != NULL && m_movieInfo->m_hasBgm) {
                    g_sndSystem->prepareBGM(m_movieInfo->m_bgmId, 1);
                }
                m_step = Step_Create;
            }
        }
        break;
    }
    case Step_NoSelchar:
        m_step = Step_End;
        break;
    }
    if (m_telop != NULL && !m_telop->isAlive()) {
        m_telop->exit();
        m_telop = NULL;
    }
    if (m_step == Step_End) {
        if (m_movieInfo != NULL && m_movieInfo->m_isStopBgm) {
            g_sndSystem->stopBGM(m_movieInfo->m_stopBgmFade);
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
    if (m_screen != NULL) {
        delete m_screen;
        m_screen = NULL;
    }
    if (m_pauseObject != NULL) {
        delete m_pauseObject;
        m_pauseObject = NULL;
    }
    g_gfSceneRoot->removeInfoCamResAnm();
    if (m_selcharB != NULL) {
        m_selcharB->exit();
        m_selcharB = NULL;
    }
    if (m_selcharC != NULL) {
        m_selcharC->exit();
        m_selcharC = NULL;
    }
    if (m_telop != NULL) {
        m_telop->exit();
        m_telop = NULL;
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

extern const u8 scAdvVisualPauseFrames[8] = { 0, 2, 3, 1, 0, 0, 0, 0 };

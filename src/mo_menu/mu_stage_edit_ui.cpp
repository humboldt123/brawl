// MATCH-ONLY: the editor inlines its native paired-single vector multiplication.
#define MT_VEC3F_MUL_INLINE
// MATCH-ONLY: the stage browser calls muMenuController::setAButtonPushedControllerData without an object.
#define MU_MENU_CONTROLLER_STATIC_A_BUTTON
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <math.h>
#include <ms/ms_message.h>
#include <mu/mu_stage_edit_ui.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <mu/mu_msg.h>
#include <mt/mt_prng.h>
#include <ut/ut_list.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_pad_status.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <st/st_data_container.h>
#include <if/if_snap_save.h>
#include <gf/gf_file_io.h>
#include <stdio.h>
#include <gf/gf_application.h>
#include <gm/gm_common.h>
#include <mu/mu_notice_wnd.h>
#include <revolution/OS.h>
#include <stdlib.h>
#include <string.h>

// HYPOTHESIS: the RVL SDK texture-object accessor, which the GX headers do not declare.
extern "C" void* GXGetTexObjData(const _GXTexObj* texture);
extern "C" int fn_800C39D8(void* collection);
extern "C" int fn_6_308C(muCollectionViewer* viewer, int* cursor);
// Message::halfToFull(dst, src)
extern "C" int halfToFull__7MessageFPcPCc(char* dst, const char* src);
extern "C" s32 fn_800F2894(IfSnapSaveTask* task);
extern "C" IfSnapSaveTask* fn_800F18C4(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* resFile2, void* msgData, nw4r::g3d::ScnMdl* scnMdl,
                                       int drawPriority, nteFileDataStage* data, void* thumbnail, Heaps::HeapType heap,
                                       Heaps::HeapType heap2, Heaps::HeapType dataHeap);
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);
extern int lbl_5_bss_8; // HYPOTHESIS: counts the frames in the menu buttons
extern gfKeepFrameBuffer* lbl_805A0008;

// HYPOTHESIS: descriptive table names inferred from the grid readers.
// Parameter tables indexed by stage size, then zoom level.
u32 g_stageEditColumns[3] = {10, 14, 18};
u32 g_stageEditRows[3] = {8, 11, 14};
float g_stageEditBaseScale[3] = {1.0f, 0.714f, 0.5555f};
float g_stageEditZoomScale[3][3] = {{1.0f, 1.5f, 3.0f}, {1.0f, 1.5f, 3.0f}, {1.0f, 1.3f, 1.95f}};
u8 g_stageEditMaxZoom[3] = {0, 1, 2};
extern "C" void fn_5_924(char* self);

muStageEditUI::muStageEditUI(gfArchive* partArchive, muStageEditUIParam* param, const Unk110* parts)
    : gfTask("muStageEditUI", static_cast<gfTask::Category>(0x12), 0xE, 6, true),
      m_state(0),
      m_exitRequest(1),
      m_exitWait(0),
      m_edited(false),
      unk100(0),
      m_theme(param->m_theme),
      m_controllerType(param->unk08),
      m_stageSize(param->m_stageSize),
      m_paletteCategory(3),
      m_paletteVariant(0),
      m_partSize(0),
      m_paletteSelection(0),
      m_paletteScrolling(false),
      m_gridScaling(false),
      m_gridPanning(false),
      m_zoomLevel(0),
      m_totalCost(0),
      m_undoState(0),
      m_partDragging(false),
      m_saveIcon(4),
      m_bgmPlaying(false),
      m_snapSaveTask(NULL),
      unkC4750(NULL),
      m_partArchive(partArchive) {
    unk2C_b1 = false;
    for (u32 i = 0; i < 4; i++) m_scrollState[i] = 0;
    for (u32 i = 0; i < 74; i++) unk7D554[i] = NULL;
    for (u32 i = 0; i < 5; i++) unk7D67C[i] = NULL;
    unk7D690 = nw4r::g3d::ResFile();
    unk7D694 = nw4r::g3d::ResFile();
    m_cameraResFile = nw4r::g3d::ResFile();
    unk7D6A0 = nw4r::g3d::ResFile();
    unk7D6A4 = nw4r::g3d::ResFile();
    unk7D698 = nw4r::g3d::ResFile();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 3; j++) m_loaded[i][j] = false;
    }
    unkC4758 = new (Heaps::MenuInstance) muStageEditDataManager(param->m_theme, 1);
    unkC4788 = new (Heaps::MenuResource) gfArchive;
    fn_5_924(reinterpret_cast<char*>(this));
    fn_800B96E8(&m_controller, 0xF0);
    for (int row = 0; row < 14; row++) {
        for (int column = 0; column < 18; column++) {
            m_gridParts[0][row][column] = -1;
            m_gridParts[1][row][column] = -1;
            unkC3FA8[row][column] = NULL;
        }
    }
    for (int i = 0; i < 8000; i++) unkBC2A8[i] = NULL;
    memset(m_stageName, 0, sizeof(m_stageName));
    if (param->m_stageName != NULL) memcpy(m_stageName, param->m_stageName, sizeof(m_stageName));
    memset(m_stageComment, 0, sizeof(m_stageComment));
    if (param->m_stageComment != NULL) memcpy(m_stageComment, param->m_stageComment, sizeof(m_stageComment));
    if (param->m_bgmId == 0) {
        int series[3] = {2, 2, 2};
        int titles[3] = {0, 0, 0};
        m_bgmSeries = series[param->m_theme];
        m_bgmIndex = titles[param->m_theme];
        m_bgmTitle = lbl_805A01D8->getSeriesTitleData(m_bgmSeries, m_bgmIndex);
    } else {
        sndBgmRateSystem* bgm = lbl_805A01D8;
        m_bgmTitle = bgm->getBgmTitleDataPlayId(param->m_bgmId);
        if (!bgm->getSeriesAndId(param->m_bgmId, &m_bgmSeries, &m_bgmIndex)) {
            m_bgmSeries = bgm->getSeriesId(m_bgmTitle->m_series);
            m_bgmIndex = bgm->getSeriesTitleCount(m_bgmSeries);
        }
    }
    m_settingDataNum = param->m_settingDataNum;
    memcpy(unk110, parts, m_settingDataNum * sizeof(Unk110));
    m_gridTranslation.m_x = m_gridTranslation.m_y = m_gridTranslation.m_z = 0.0f;
    m_gridCell = (g_stageEditColumns[m_stageSize] >> 1) + (g_stageEditRows[m_stageSize] >> 1) * g_stageEditColumns[m_stageSize];
    m_actionKind = 3;
    unkC4750 = new (Heaps::MenuInstance) nteFileDataStage(Heaps::MenuResource);
}

// TODO: clean up, give variables real names
namespace jj_924 {
extern "C" {
extern void* g_GameGlobal;
extern void* g_sndSystem;
extern char g_stageEditColumns[];
void* getGlobalRecordMenuDatap__10GameGlobalFv(void*);
void readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(void*, const char*, int, int, int);
void readFileRequest__9gfArchiveFPCcQ25Heaps8HeapTypeibQ25Heaps8HeapType(void*, const char*, int, int, int, int);
int loadSoundGroup__9sndSystemF10SndGroupIDib(void*, int, int, int);

void fn_5_924(char* self) {
    char* d = g_stageEditColumns;
    char* s = self;
    switch (*(int*)(s + 0x104)) {
    case 0:
        if ((*(unsigned char*)((char*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal) + 0x28) >> 7) & 1)
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0x5c, 0x2b, 0, 0);
        else
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0x90, 0x2b, 0, 0);
        break;
    case 1:
        if ((*(unsigned char*)((char*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal) + 0x28) >> 7) & 1)
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0xc0, 0x2b, 0, 0);
        else
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0xf4, 0x2b, 0, 0);
        break;
    case 2:
        if ((*(unsigned char*)((char*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal) + 0x28) >> 7) & 1)
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0x124, 0x2b, 0, 0);
        else
            readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC476C, d + 0x158, 0x2b, 0, 0);
        break;
    }
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC4770, d + 0x188, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC477C, d + 0x1b0, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC4774, d + 0x1d0, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC4778, d + 0x1e8, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC4780, d + 0x204, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(s + 0xC4784, d + 0x21c, 0x2b, 0, 0);
    readFileRequest__9gfArchiveFPCcQ25Heaps8HeapTypeibQ25Heaps8HeapType(*(void**)(s + 0xC4788), d + 0x238, 0x2b, 0, 0, 0xff);
    *(int*)(s + 0x10c) = loadSoundGroup__9sndSystemF10SndGroupIDib(g_sndSystem, 0x69, 1, 1);
}
}
}

// Takes the model of the part that is being placed off the grid.
inline void muStageEditUI::deletePartModel() {
    m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl));
    delete unkBC2A8[m_settingDataNum];
    unkBC2A8[m_settingDataNum] = NULL;
}

// The frame of the pad icons for a controller; negative when no controller answers.
static inline float getPadIconFrame(const gfPadStatus& pad) {
    if (pad.m_error != gfPadError::NONE) return -1.0f;
    switch (pad.m_controllerType) {
    case gfPadType::GCC: return 0.0f;
    case gfPadType::WII_CLASSIC: return 4.0f;
    case gfPadType::WIIMOTE: return 2.0f;
    case gfPadType::NUNCHUK: return 1.0f;
    }
    return 0.0f;
}

// One frame of the editor: the pad icons, the zoom and flip buttons, and then the state.
void muStageEditUI::processAnim() {
    gfPadStatus status;
    int state = m_state;
    if (state != 0 && state != 25) {
        updatePadIcons();
    }
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    fn_800B9984(&m_controller);
    ctrlSetup(&status, 0);
    int handled = 0;
    if (m_state != 0 && m_state < 13) {
        if (m_state != 3) {
            if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::R) {
                if (m_zoomLevel < g_stageEditMaxZoom[m_stageSize]) {
                    g_sndSystem->playSE(static_cast<SndID>(0x1D94), -1, 0, 0, -1);
                    m_zoomLevel++;
                    setScaleGrid(1);
                    handled = 1;
                }
            } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::L) {
                if (m_zoomLevel != 0) {
                    g_sndSystem->playSE(static_cast<SndID>(0x1D95), -1, 0, 0, -1);
                    m_zoomLevel--;
                    setScaleGrid(1);
                    handled = 1;
                }
            }
        }
        if (m_gridScaling || m_gridPanning) {
            calcMoveGrid(0);
            handled = 0;
            if (m_state != 6 && m_state != 7) handled = 1;
        }
        if (m_state != 3 && ((m_controller.m_subRepeat & 1) || (m_controller.m_subRepeat & 2))) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D97), -1, 0, 0, -1);
            if (m_state == 6 || m_state == 7 || m_state == 11 || m_state == 12) {
                flipPart();
            } else {
                int inPalette = m_state == 1;
                m_paletteSelection = 0;
                m_paletteVariant = !m_paletteVariant;
                m_paletteGroup->Clear();
                setMdlData();
                setPalettCursorPos(1);
                if (inPalette) {
                    m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
                    setGridPartsCursor(0);
                }
            }
            handled = 1;
        }
    }
    if (!handled) processAnimSub();
    if (m_state == 19 || m_state == 20) {
        if (state == 5) state = 4;
        m_previousState = state;
    }
    gfSceneRoot* root = g_gfSceneRoot;
    root->layerUpdateFrame(2);
    root->layerUpdateFrame(8);
}

// Moves the palette a step to where it scrolls to, and puts the ends of the scroll bar where the visible rows are.
inline void muStageEditUI::updatePaletteScroll() {
    if (m_paletteScrolling) {
        float next = m_paletteTranslation.m_y + (m_paletteScrollTarget - m_paletteTranslation.m_y) / 4.0f;
        if ((float)__fabs(m_paletteScrollTarget - next) < 0.05f) {
            m_paletteTranslation.m_y = m_paletteScrollTarget;
            m_paletteScrolling = false;
        } else {
            m_paletteTranslation.m_y = next;
        }
        m_paletteRoot->setTrans(&m_paletteTranslation);
        Vec3f position;
        position.m_x = 0.0f;
        position.m_y = -(36.5f * m_paletteViewportHeight / m_paletteScrollLimit);
        position.m_z = 0.0f;
        m_paletteCursorVisible->setPos(&position, "downN");
        position.m_x = 0.0f;
        position.m_y = -(36.5f * m_paletteTranslation.m_y / m_paletteScrollLimit);
        position.m_z = 0.0f;
        m_paletteCursorVisible->setPos(&position, "upN");
    }
}

// Shows the parts of the category from the start.
inline void muStageEditUI::resetPalette() {
    m_paletteSelection = 0;
    m_paletteGroup->Clear();
    setMdlData();
    setPalettCursorPos(1);
}

// Goes on to the next category of the palette.
inline void muStageEditUI::nextCategory() {
    m_paletteCategory = (m_paletteCategory + 1) % 4;
    m_categoryTab->changeAnimN(m_paletteCategory, 0x13, true, false);
    resetPalette();
}

// Closes the notice window and takes its group out of the scene.
inline void muStageEditUI::closeNotice() {
    g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4->Remove(m_noticeGroup);
    m_noticeGroup->Destroy();
    m_noticeGroup = NULL;
    m_noticeWnd->exit();
    m_noticeWnd = NULL;
}

// Runs the state of the editor for one frame.
void muStageEditUI::processAnimSub() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    switch (m_state) {
    case 0: {
        for (u32 i = 0; i < 7; i++) {
            if (!m_loaded[0][i] && unkC476C[i].m_request != NULL) {
                if (!unkC476C[i].isReady()) return;
                m_loaded[0][i] = true;
            }
        }
        if (!m_loaded[2][1]) {
            if (!unkC4788->unk9) return;
            m_loaded[2][1] = true;
        }
        if (!m_loaded[2][2]) {
            if (!unkC4758->isLoadFinish()) return;
            m_loaded[2][2] = true;
        }
        if (!g_sndSystem->isFinishLoad1(0x69)) return;
        unk7D690 = nw4r::g3d::ResFile(unkC4788->getData(Data_Type_Model, 0, 0xFFFE));
        nw4r::g3d::ResFile::Init(&unk7D690);
        unk7D694 = nw4r::g3d::ResFile(unkC4788->getData(Data_Type_Model, 1, 0xFFFE));
        nw4r::g3d::ResFile::Init(&unk7D694);
        m_cameraResFile = nw4r::g3d::ResFile(unkC476C[0].getBuffer());
        nw4r::g3d::ResFile::Init(&m_cameraResFile);
        unkC476C[0].release();
        unk7D6A0 = nw4r::g3d::ResFile(unkC476C[1].getBuffer());
        nw4r::g3d::ResFile::Init(&unk7D6A0);
        unkC476C[1].release();
        unk7D6A4 = nw4r::g3d::ResFile(unkC476C[4].getBuffer());
        nw4r::g3d::ResFile::Init(&unk7D6A4);
        unkC476C[4].release();
        unk7D698 = nw4r::g3d::ResFile(unkC476C[2].getBuffer());
        nw4r::g3d::ResFile::Init(&unk7D698);
        unkC476C[2].release();
        u32 numParts = unkC4758->getNumUnits(muStageEditDataManager::Category_All);
        for (u32 i = 0; i < numParts; i++) {
            m_partModels[0][i] = nw4r::g3d::ResFile(m_partArchive->getData(Data_Type_Model,
                unkC4758->getData(muStageEditDataManager::Category_All, 0, i)->m_id, 0xFFFE));
            nw4r::g3d::ResFile::Init(&m_partModels[0][i]);
            m_partModels[1][i] = nw4r::g3d::ResFile(m_partArchive->getData(Data_Type_Model,
                unkC4758->getData(muStageEditDataManager::Category_All, 1, i)->m_id, 0xFFFE));
            nw4r::g3d::ResFile::Init(&m_partModels[1][i]);
        }
        m_partTextures = nw4r::g3d::ResFile(m_partArchive->getData(Data_Type_Tex, m_theme, 0xFFFE));
        nw4r::g3d::ResFile::Init(&m_partTextures);
        unkC4650 = unkC476C[5].getBuffer();
        unkC4654 = unkC476C[6].getBuffer();
        unkC4658 = unkC476C[3].getBuffer();
        initMdlData();
        setScaleGrid(0);
        setTotalCostBar(1, 0);
        g_gfApplication->unkD0.endKeepScreen();
        m_state = 1;
        m_exitRequest = 0;
        break;
    }
    case 1:
        calcPalette(0);
        updatePaletteScroll();
        break;
    case 2:
        calcPalScroll();
        updatePaletteScroll();
        break;
    case 3:
        if (calcPartsPalette2Grid()) m_state = 6;
        break;
    case 4:
        calcGridFree();
        break;
    case 5:
        calcGridScrollBar();
        break;
    case 6:
    case 7:
        calcPutSel();
        break;
    case 8:
        if ((pad.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::B)) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            if (m_edited) {
                m_state = 21;
                char text[0x40];
                memset(text, 0, sizeof(text));
                int length;
                const char* message = unkC4648->getMsgData(0, &length);
                memcpy(text, message, length);
                u32 size;
                m_noticeGroup = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuResource), &size, 1);
                g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_noticeGroup));
                m_noticeWnd = fn_800BF048(1, text, length + 1, &unk7D6A0, m_noticeGroup, 0x1A, 0, Heaps::MenuInstance,
                                          Heaps::MenuResource, 0, 0, 0xF0);
                m_noticeWnd->setYesButtonLabel(unkC4648->getBinary(), 1);
                m_noticeWnd->setNoButtonLabel(unkC4648->getBinary(), 2);
            } else {
                m_state = 23;
            }
        } else if (pad.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_scrollBar->changeAnimN(0, 0x11, false, false);
            m_state = 9;
            m_categoryTab->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
        } else if (pad.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            setGridCursor();
            for (u32 i = 0; i < 4; i++) setGridScroll(i, 0);
            m_state = 4;
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Y) {
            if (m_actionKind != 3) m_state = 19;
            else g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Z) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D98), -1, 0, 0, -1);
            nextCategory();
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
            m_scrollBar->changeAnimN(0, 0x11, false, false);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            m_state = 10;
            m_menuButtons->changeAnimN(1, 0x11, true, false);
            m_hoverButton = 1;
        }
        break;
    case 21:
        if (m_noticeWnd->m_step == 2) {
            if (m_noticeWnd->m_selected != 0) {
                m_exitRequest = 5;
                m_state = 25;
                g_gfApplication->unkD0.startKeepScreen();
                closeNotice();
            }
        } else if (m_noticeWnd->m_step == 3) {
            m_state = 8;
            closeNotice();
        }
        break;
    case 22:
        if (m_noticeWnd->m_step == 3) {
            m_state = 10;
            closeNotice();
        }
        break;
    case 9:
        if (m_categoryTab->isNodeAnimFinished()) {
            m_categoryTab->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
        }
        if ((pad.m_buttonsPressedThisFrame.bits & gfPadButtons::A) || (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Z)) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D98), -1, 0, 0, -1);
            nextCategory();
        } else if ((pad.m_buttonsPressedThisFrame.bits & gfPadButtons::B) ||
                   (pad.m_buttonsPressedThisFrame2.bits & gfPadButtons::DLeft)) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_categoryTab->changeAnimN(m_paletteCategory, 0x13, false, false);
            m_categoryTab->setFrameFlg(9.0f, 0x13);
            m_scrollBar->changeAnimN(1, 0x11, true, false);
            m_state = 8;
        } else if (pad.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_categoryTab->changeAnimN(m_paletteCategory, 0x13, false, false);
            m_categoryTab->setFrameFlg(9.0f, 0x13);
            m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
            setPaletteStartPos();
            setGridPartsCursor(1);
            m_state = 1;
        } else if (pad.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            setGridCursor();
            setGridScroll(0, 0);
            m_state = 4;
        } else if (pad.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
            m_categoryTab->changeAnimN(m_paletteCategory, 0x13, false, false);
            m_categoryTab->setFrameFlg(9.0f, 0x13);
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            m_state = 10;
            m_menuButtons->changeAnimN(1, 0x11, true, false);
            m_hoverButton = 1;
        }
        updatePaletteScroll();
        break;
    case 10:
        calcButton();
        updatePaletteScroll();
        lbl_5_bss_8++;
        break;
    case 11:
    case 12:
        calcButtonParts();
        break;
    case 13:
        calcSave();
        break;
    case 14:
    case 15:
        calcSaveInput();
        break;
    case 16: {
        int result = fn_800F2894(m_snapSaveTask);
        if (result == 1 || result == 2) {
            g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(unkC474C));
            m_snapSaveTask->exit();
            m_snapSaveTask = NULL;
            int next = 13;
            if (result == 1) next = 17;
            m_state = next;
        }
        break;
    }
    case 17:
        m_edited = false;
        m_noticeWnd = fn_800BEEB8(1, unkC4648->getBinary(), 5, &unk7D6A0, g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4,
                                  0x1A, 0, Heaps::MenuInstance, Heaps::MenuResource, 0, 0, 0xF0);
        m_noticeWnd->m_unk120 = 1;
        m_state = 18;
        break;
    case 18:
        if (m_noticeWnd->m_step == 3) {
            u8 selected = m_noticeWnd->m_selected;
            m_noticeWnd->exit();
            m_noticeWnd = NULL;
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            if (selected != 0) {
                m_state = 13;
            } else {
                m_state = 23;
                if (m_bgmPlaying) {
                    g_sndSystem->stopBGM(0);
                    m_bgmPlaying = false;
                }
            }
        }
        break;
    case 19:
    case 20:
        calcDoAction(m_state == 20);
        setDoAction();
        m_state = m_previousState;
        break;
    case 23:
        m_exitWait = 30;
        m_state = 24;
        break;
    case 24:
        if (--m_exitWait == 0) {
            m_exitRequest = 5;
            m_state = 25;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    }
}

static inline void drainNode(nw4r::g3d::ScnGroup* p) {
    int c;
    while ((c = p->sceneItemsCount) != 0) {
        if (c != 0) p->Remove((u32)(c - 1));
    }
}

// The scene layers are emptied and everything that the editor made or loaded is given back.
muStageEditUI::~muStageEditUI() {
    drainNode(g_gfSceneRoot->unk38C[8].unk4);
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, false);
    drainNode(g_gfSceneRoot->unk38C[2].unk4);
    g_gfSceneRoot->setUseCameraAnim(false);
    g_gfSceneRoot->removeResAnmScn();
    g_gfSceneRoot->removeInfoCamResAnm();
    u32 i;
    for (i = 0; i < 5; i++) {
        if (unk7D67C[i] != NULL) {
            unk7D67C[i]->Destroy();
            unk7D67C[i] = NULL;
        }
    }
    for (i = 0; i < 74; i++) {
        if (unk7D554[i] != NULL) {
            delete unk7D554[i];
            unk7D554[i] = NULL;
        }
    }
    for (i = 0; i < 8000; i++) {
        if (unkBC2A8[i] != NULL) {
            delete unkBC2A8[i];
            unkBC2A8[i] = NULL;
        }
    }
    for (i = 0; i < 14; i++) {
        for (u32 j = 0; j < 18; j++) {
            if (unkC3FA8[i][j] != NULL) {
                delete unkC3FA8[i][j];
                unkC3FA8[i][j] = NULL;
            }
        }
    }
    unkC474C->Destroy();
    unkC474C = NULL;
    delete unkC4788;
    gfHeapManager::free(m_cameraResFile.ptr());
    gfHeapManager::free(unk7D6A0.ptr());
    gfHeapManager::free(unk7D6A4.ptr());
    gfHeapManager::free(unk7D698.ptr());
    gfHeapManager::free(unkC476C[3].getBuffer());
    unkC476C[3].release();
    gfHeapManager::free(unkC476C[5].getBuffer());
    unkC476C[5].release();
    gfHeapManager::free(unkC476C[6].getBuffer());
    unkC476C[6].release();
    unk7D690 = nw4r::g3d::ResFile();
    m_cameraResFile = nw4r::g3d::ResFile();
    unk7D6A0 = nw4r::g3d::ResFile();
    unk7D6A4 = nw4r::g3d::ResFile();
    unk7D698 = nw4r::g3d::ResFile();
    g_sndSystem->freeGroup(unk10C, 1);
    delete unkC4648;
    delete unkC464C;
    delete unkC4758;
    delete unkC4750;
}

// HYPOTHESIS: the frame of the button textures for a kind of controller.
static inline float getControllerTexFrame(int controllerType) {
    switch (controllerType) {
    case 0: return 0.0f;
    case 1: return 3.0f;
    case 2: return 2.0f;
    case 3: return 1.0f;
    }
    return 0.0f;
}

// Creates every model of the editor, attaches them to their groups and puts the parts of the stage on the grid.
void muStageEditUI::initMdlData() {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    const char* names[3] = {"syou", "chu", "dai"};
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    u32 modelIds[23] = {0, 12, 30, 33, 34, 40, 41, 42, 43, 10, 11, 26, 13, 14, 15, 16, 17, 19, 18, 20, 21, 24, 34};
    int priorities[23] = {18, 22, 17, 22, 22, 23, 23, 23, 23, 21, 26, 21, 21, 21, 21, 21, 19, 24, 25, 19, 20, 19, 26};
    char modelName[0x40];
    for (u32 i = 0; i < 23; i++) {
        // Models 30 to 32 are the grid of each stage size.
        if (modelIds[i] == 30) modelIds[i] += m_stageSize;
        sprintf(modelName, "MenStgedit%04d_TopN", modelIds[i]);
        unk7D554[i] = MuObject::create(&unk7D690, modelName, priorities[i], NULL, Heaps::MenuInstance);
    }
    for (u32 i = 0; i < 36; i++) {
        m_paletteIcons[i] = MuObject::create(&unk7D690, "MenStgedit0022_TopN", 0x15, NULL, Heaps::MenuInstance);
    }
    for (u32 i = 0; i < 3; i++) {
        m_unk7D640[i] = MuObject::create(&unk7D690, "MenStgedit0025_TopN", 0x15, NULL, Heaps::MenuInstance);
    }
    m_paletteCursorVisible = MuObject::create(&unk7D690, "MenStgedit0023_TopN", 0x15, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
        for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
            unkC3FA8[i][j] = MuObject::create(&unk7D690, "MenStgedit0035_TopN", 0x12, NULL, Heaps::MenuInstance);
        }
    }
    switch (m_theme) {
    case 0:
        m_testModel = MuObject::create(&unk7D690, "NATURE_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance);
        break;
    case 1:
        m_testModel = MuObject::create(&unk7D690, "FACTORY_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance);
        break;
    case 2:
        m_testModel = MuObject::create(&unk7D690, "REMAINS_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance);
        break;
    }
    m_thumbnail = MuObject::create(&unk7D694, "MenStgeditSave0000_TopN", 0x12, NULL, Heaps::MenuInstance);
    m_saveInfo = MuObject::create(&unk7D694, "MenStgeditSave0001_TopN", 0x1A, NULL, Heaps::MenuInstance);
    m_nameWindow = MuObject::create(&unk7D694, "MenStgeditSave0002_TopN", 0x1A, NULL, Heaps::MenuInstance);
    m_nameWindow->changeAnimN(0, 0x10, true, false);
    m_nameWindow->changeAnimN(1, 1, false, false);
    m_nameBase = MuObject::create(&unk7D6A4, "MenSelchrWbase", 0x1B, NULL, Heaps::MenuInstance);
    m_nameSets[0] = MuObject::create(&unk7D6A4, "MenSelchrWhiragana", 0x1C, NULL, Heaps::MenuInstance);
    m_nameSets[1] = MuObject::create(&unk7D6A4, "MenSelchrWkatakana", 0x1C, NULL, Heaps::MenuInstance);
    m_nameSets[2] = MuObject::create(&unk7D6A4, "MenSelchrWalphabet", 0x1C, NULL, Heaps::MenuInstance);
    m_nameSets[4] = MuObject::create(&unk7D6A4, "MenSelchrWeurope", 0x1C, NULL, Heaps::MenuInstance);
    m_nameSets[3] = MuObject::create(&unk7D6A4, "MenSelchrWnumber", 0x1C, NULL, Heaps::MenuInstance);
    m_nameCursor = MuObject::create(&unk7D6A4, "MenSelchrWcursor", 0x1D, NULL, Heaps::MenuInstance);
    // The name entry: its base and the five sets of characters.
    for (u32 i = 67; i < 73; i++) unk7D554[i]->setUpdateRateFlg(0.0f, 0x12);
    m_nameCursor->setUpdateRateFlg(0.0f, 3);
    m_nameBase->setFrameVisible(1.0f);
    m_nameCursor->setFrameVisible(1.0f);
    u32 size;
    nw4r::g3d::ResAnmScn anm;
    anm = m_cameraResFile.GetResAnmScn(0);
    anm.Bind(anm);
    g_gfSceneRoot->setUseCameraAnim(true);
    g_gfSceneRoot->setResAnmScn(&anm, 0x2a);
    g_gfSceneRoot->setInfoCamResAnm(&anm);
    int capacities[5] = {16, 1, 39, 0, 10};
    capacities[3] = g_stageEditRows[m_stageSize] * g_stageEditColumns[m_stageSize] + 8001;
    int groupModels[5] = {0, 19, 21, 2, 64};
    for (u32 i = 0; i < 5; i++) {
        unk7D67C[i] = reinterpret_cast<nw4r::g3d::ScnMdl*>(nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, capacities[i], unk7D554[groupModels[i]]->m_scnMdl));
    }
    unkC474C = reinterpret_cast<nw4r::g3d::ScnMdl*>(fn_801AB6CC(allocator, &size, 8));
    int infoModels[11] = {1, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    int infoNodes[11] = {2, 0, 1, 0, 9, 3, 3, 4, 4, 5, 5};
    char nodeName[0x20];
    for (u32 i = 0; i < 11; i++) {
        sprintf(nodeName, "pos%02d", infoNodes[i]);
        reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unk7D554[infoModels[i]]->m_scnMdl), nodeName);
    }
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unk7D67C[1]), "pos06");
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_unk7D5A4->m_scnMdl), "pos06");
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteGroup), "pos06");
    Vec3f position;
    for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
        for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
            m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkC3FA8[i][j]->m_scnMdl), names[m_stageSize]);
            unkC3FA8[i][j]->changeAnimN(0, 2, false, false);
            position.m_x = 4.0f * (float)(int)(j - halfColumns) + 2.0f;
            position.m_y = 4.0f * (float)(int)(halfRows - i) - 2.0f;
            position.m_z = 0.0f;
            unkC3FA8[i][j]->setTrans(&position);
        }
    }
    position.m_x = -2.0f;
    position.m_y = 2.0f;
    position.m_z = 0.0f;
    unkC3FA8[0][0]->setPos(&position, "pos00");
    position.m_x = 2.0f;
    position.m_y = 2.0f;
    position.m_z = 0.0f;
    unkC3FA8[0][0]->setPos(&position, "pos01");
    position.m_x = -2.0f;
    position.m_y = -2.0f;
    position.m_z = 0.0f;
    unkC3FA8[0][0]->setPos(&position, "pos02");
    position.m_x = 2.0f;
    position.m_y = -2.0f;
    position.m_z = 0.0f;
    unkC3FA8[0][0]->setPos(&position, "pos03");
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_saveGroup)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_saveInfo->m_scnMdl), "pos00");
    gfSceneRoot* root = g_gfSceneRoot;
    root->add(gfSceneRoot::Layer_Chara, m_testModel->m_scnMdl);
    root->add(gfSceneRoot::Layer_Chara, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_gridGroup));
    root->add(gfSceneRoot::Layer_Info, m_infoModel);
    for (u32 i = 0; i < 4; i++) root->add(gfSceneRoot::Layer_Info, m_scrollArrows[i]->m_scnMdl);
    root->setClearDepthBufferState(gfSceneRoot::Layer_Info, true);
    m_buttons->changeAnimN(0, 0x11, true, false);
    m_gridPartFrame->changeAnimN(0, 0x16, false, false);
    m_gridPartFrame->setFrameTex(getControllerTexFrame(m_controllerType));
    m_gridPart->changeAnimN(3, 0x12, true, false);
    unkBC298 = 3;
    m_gridCursor->changeAnimN(0, 0x11, true, false);
    for (u32 i = 0; i < 36; i++) m_paletteIcons[i]->changeAnimN(0, 2, false, false);
    for (u32 i = 0; i < 4; i++) m_scrollArrows[i]->changeAnimN(0, 0x13, false, false);
    m_firstButton->changeAnimN(2, 4, false, false);
    m_scrollBar->changeAnimN(2, 4, false, false);
    m_scrollBar->setFrameTex(getControllerTexFrame(m_controllerType));
    m_undoButton->changeAnimN(4, 4, false, false);
    m_undoButton->setFrameTex(getControllerTexFrame(m_controllerType));
    m_undoButton->changeAnimN(0, 0x11, false, false);
    m_zoomIn->changeAnimN(4, 4, false, false);
    m_zoomIn->setFrameTex(getControllerTexFrame(m_controllerType));
    m_zoomIn->changeAnimN(0, 0x11, false, false);
    m_zoomOut->changeAnimN(4, 4, false, false);
    m_zoomOut->setFrameTex(getControllerTexFrame(m_controllerType));
    m_zoomOut->changeAnimN(3, 0x11, false, false);
    m_flipButton->changeAnimN(4, 4, false, false);
    m_flipButton->setFrameTex(getControllerTexFrame(m_controllerType));
    m_sizeButton->changeAnimN(4, 2, false, false);
    m_menuButtons->changeAnimN(2, 4, false, false);
    m_menuButtons->setFrameTex(getControllerTexFrame(m_controllerType));
    m_costBarAdd->changeAnimN(0, 0x10, true, false);
    m_costBar->changeAnimN(0, 0x10, true, false);
    m_costBar->changeAnimN(0, 2, false, false);
    m_categoryTab->changeAnimN(0, 4, false, false);
    m_categoryTab->setFrameTex(getControllerTexFrame(m_controllerType));
    m_categoryTab->changeAnimN(m_paletteCategory, 0x13, false, false);
    m_categoryTab->setFrameFlg(9.0f, 0x13);
    m_paletteCursor->changeAnimN(0, 0x11, true, false);
    m_paletteCursorVisible->changeAnimN(0, 2, false, false);
    m_paletteCursorVisible->changeAnimN(0, 0x10, true, false);
    for (u32 i = 0; i < 3; i++) {
        m_unk7D640[i]->changeAnimN(0, 2, false, false);
        m_unk7D640[i]->setFrameVisible(i);
    }
    m_paletteTranslation.m_x = m_paletteTranslation.m_y = m_paletteTranslation.m_z = 0.0f;
    Vec3f left;
    Vec3f right;
    m_paletteRoot->getPos(&left, "colL");
    m_paletteRoot->getPos(&right, "colR");
    m_paletteViewportWidth = (22.0f + left.m_x) / 2.0f;
    m_paletteViewportHeight = right.m_y - left.m_y;
    unkC4648 = MuMsg::create(5, Heaps::MenuInstance, 0x2B);
    unkC4648->allocMsgBuf(0x100, 3);
    unkC4648->setMsgData(unkC4788->getData(Data_Type_Misc, 0, 0xFFFE));
    for (int i = 0; i < 3; i++) {
        unkC4648->attachScnMdlSimple(i, m_thumbnail->m_sceneModel, i + 2, 0.0625f);
        unkC4648->setFontWidthModeAuto(i);
        unkC4648->setEdgeEnable(i, false);
    }
    unkC4648->setFontColor(0, 0, 0, 0, 0xFF);
    unkC4648->setAlignMode(0, MuMsg::Align_Left);
    unkC4648->setFontColor(1, 0, 0, 0, 0xFF);
    unkC4648->setAlignMode(1, MuMsg::Align_Left);
    unkC4648->setFontColor(2, 0xFF, 0xFF, 0xFF, 0xFF);
    unkC4648->setAlignMode(2, MuMsg::Align_Center);
    unkC464C = MuMsg::create(2, Heaps::MenuInstance, 0x2B);
    unkC464C->allocMsgBuf(0x80, 2);
    for (int i = 0; i < 2; i++) {
        unkC464C->attachScnMdlSimple(i, m_thumbnail->m_sceneModel, i, 0.0625f);
        unkC464C->setFontType(i, 1);
        unkC464C->setFontWidthModeFixed(i, 31.0f);
        unkC464C->setEdgeEnable(i, false);
        unkC464C->setFontColor(i, 0, 0, 0, 0xFF);
        unkC464C->setAlignMode(i, MuMsg::Align_Left);
    }
    setMdlData();
    m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
    setGridPartsCursor(1);
    for (u32 i = 0; i < m_settingDataNum; i++) {
        unk7DA98[i].unk00 = unk110[i].unk00;
        unk7DA98[i].unk04 = unk110[i].unk04;
        unk7DA98[i].unk08 = unk110[i].unk08;
        unk7DA98[i].m_column = unk110[i].unk10 - (float)halfColumns;
        unk7DA98[i].m_row = (float)halfRows - unk110[i].unk14;
        unk7DA98[i].m_cells.m_x = unk110[i].unk18;
        unk7DA98[i].m_cells.m_y = unk110[i].unk1C;
        muStageEditDataManager::Data* data;
        u32 count = unkC4758->getNumUnits(muStageEditDataManager::Category_All);
        for (u32 j = 0; j < count; j++) {
            data = unkC4758->getData(muStageEditDataManager::Category_All, unk7DA98[i].unk08, j);
            if (data->m_id == unk7DA98[i].unk00) {
                unk7DA98[i].unk0C = j;
                break;
            }
        }
        m_totalCost += data->getCost(unk7DA98[i].unk04);
        unkBC2A8[i] = MuObject::create(&m_partModels[unk7DA98[i].unk08][unk7DA98[i].unk0C], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
        const char* names[3] = {"syou", "chu", "dai"};
        m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[i]->m_scnMdl), names[m_stageSize]);
        unkBC2A8[i]->setTrans(&unk110[i].unk20);
        Vec3f scale;
        Vec3fScale(&scale, &unk110[i].unk2C, 0.2f);
        unkBC2A8[i]->setObjScale(&scale);
        u32 left = (float)halfColumns + unk7DA98[i].m_column - (float)(int)(unk7DA98[i].m_cells.m_x / 2.0f);
        u32 top = (float)halfRows - (unk7DA98[i].m_row + (float)(int)(unk7DA98[i].m_cells.m_y / 2.0f));
        int width = unk7DA98[i].m_cells.m_x;
        int height = unk7DA98[i].m_cells.m_y;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) m_gridParts[0][top + y][left + x] = i;
        }
        // The second layer holds only the solid cells, without the margin of the part.
        Vec2f cells = unk7DA98[i].m_cells;
        switch (data->unk2B) {
        case 1:
            cells.m_x -= 2.0f;
            cells.m_y -= 2.0f;
            top++;
            left++;
            break;
        case 2:
            cells.m_x -= 2.0f;
            cells.m_y -= 1.0f;
            top++;
            left++;
            break;
        case 3:
            cells.m_y -= 2.0f;
            top++;
            break;
        case 4:
            cells.m_x -= 2.0f;
            left++;
            break;
        case 5:
            cells.m_y -= 1.0f;
            top++;
            break;
        }
        width = cells.m_x;
        height = cells.m_y;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) m_gridParts[1][top + y][left + x] = i;
        }
    }
    setTotalCostBar(1, 0);
}

// TODO: clean up, give variables real names
namespace jj_4080 {

extern "C" {
void Pushback__Q34nw4r3g3d6ScnMdlFPvPvPc(void*, void*, char*);
f32 setPaletteData__13muStageEditUIFiUlf(void*, u32, s32, f32);
void setPalettCursorPos__13muStageEditUIFi(void*, s32);
void setTrans__8MuObjectFP5Vec3f(void*, f32*);
void getPos__8MuObjectFP5Vec3fPCc(void*, f32*, char*);
void setPos__8MuObjectFP5Vec3fPCc(void*, f32*, char*, f32, f32);
extern const f32 lbl_5_rodata_0[];
extern char g_stageEditColumns[];

inline f32 multiply(f32 a, f32 b) { return a * b; }

inline s32 getCount(char* p, u32 index) {
    if (*(u8*)(p + 0x600) != 0)
        return *(s32*)(p + index * 4 + 0x1c);
    return 0;
}

void setMdlData__13muStageEditUIFv(void* arg0) {
    char* d = g_stageEditColumns;
    const f32* c = lbl_5_rodata_0;
    char* self = (char*)arg0;
    s32 r28;
    char* far;
    char* hi;
    char* p5 = *(char**)(self + 0xC4758);
    s32 r0;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28 = c[3];
    f32 buf[3];
    f32 v[3];
    f32 scale[3];

    r0 = getCount(p5, *(s32*)(self + 0x7D164));
    hi = self + 0x80000;
    *(s32*)(hi - 0x2e8c) = r0;

    if (*(s32*)(hi - 0x2e9c) == 3) {
        f29 = c[6];
        f30 = c[3];
        f31 = c[7];
        char* r25 = self;
        s32 r24 = 0;
        u32 r23 = 0;
        r28 = 0;
        far = self + 0xc0000;
        do {
            Pushback__Q34nw4r3g3d6ScnMdlFPvPvPc(
                *(void**)(hi + 0x7D684 - 0x80000),
                *(void**)(*(char**)(r25 + 0x7D640) + 0xC),
                d + 0x258);
            buf[0] = f29;
            buf[1] = f28;
            buf[2] = f30;
            setTrans__8MuObjectFP5Vec3f(*(void**)(r25 + 0x7D640), buf);
            f28 -= f31;
            f28 = setPaletteData__13muStageEditUIFiUlf(self, r23, r24, f28) - f31;
            p5 = *(char**)(far + 0x4758);
            if (*(u8*)(p5 + 0x600) != 0) {
                r0 = *(s32*)(p5 + r28 + 0x1c);
            } else {
                r0 = 0;
            }
            r23 += 1;
            r24 += r0;
            r25 += 4;
            r28 += 4;
        } while (r23 < 3);
    } else {
        f28 = setPaletteData__13muStageEditUIFiUlf(self, *(s32*)(self + 0x7D164), 0, c[3]);
    }

    setPalettCursorPos__13muStageEditUIFi(self, 0);
    *(f32*)(self + 0x7D51C) = -f28;
    getPos__8MuObjectFP5Vec3fPCc(*(void**)(self + 0x7D5AC), v, d + 0x498);
    f32 t = *(f32*)(self + 0x7D51C) - v[1];
    *(f32*)(self + 0x7D51C) = t;

    if (t > *(f32*)(self + 0x7D518)) {
        Pushback__Q34nw4r3g3d6ScnMdlFPvPvPc(
            *(void**)(self + 0x7D680),
            *(void**)(*(char**)(self + 0x7D64C) + 0xC),
            d + 0x258);
        f32 a = c[11] * *(f32*)(self + 0x7D518);
        f32 q = a / *(f32*)(self + 0x7D51C);
        scale[0] = c[3];
        scale[1] = -q;
        scale[2] = c[3];
        setPos__8MuObjectFP5Vec3fPCc(*(void**)(self + 0x7D64C), scale, d + 0x260, q, a);
        f32 b = multiply(c[11], *(f32*)(self + 0x7D500));
        f32 q2 = b / *(f32*)(self + 0x7D51C);
        scale[0] = c[3];
        scale[1] = -q2;
        scale[2] = c[3];
        setPos__8MuObjectFP5Vec3fPCc(*(void**)(self + 0x7D64C), scale, d + 0x268, q2, b);
        return;
    }
    nw4r::g3d::ScnGroup* obj = *(nw4r::g3d::ScnGroup**)(self + 0x7D680);
    nw4r::g3d::ScnObj* arg = *(nw4r::g3d::ScnObj**)(*(char**)(self + 0x7D64C) + 0xC);
    obj->Remove(arg);
}
}
}

// Lays the parts of a category out in rows, top down from y: a row that is full is centered, and a part goes down
// until it covers no other one. Returns where the next category starts.
float muStageEditUI::setPaletteData(int category, u32 first, float y) {
    const char* suffixes[3] = {"_S", "_M", "_L"};
    float x = 0.0f;
    float bottom = 0.0f;
    float top = 0.0f;
    u32 rowStart = first;
    u32 i;
    u32 end = first + unkC4758->getNumUnits(category);
    for (i = first; i < end; i++) {
        u32 index = i - first;
        m_paletteEnabled[i] = false;
        if (!unkC4758->isUnlocked(category, index)) continue;
        muStageEditDataManager::Data* data = unkC4758->getData(category, m_paletteVariant, index);
        if (m_partSize == 1 && !data->m_hasMedium) continue;
        if (m_partSize == 2 && !data->m_hasLarge) continue;
        char name[0x20];
        sprintf(name, "%s%s", data->m_name, suffixes[m_partSize]);
        MuObject* icon = m_paletteIcons[i];
        icon->changeMaterialTex(icon->m_resMdl.GetResMat("parts_mat").ptr()->m_id, name, NULL);
        icon = m_paletteIcons[i];
        icon->changeMaterialTex(icon->m_resMdl.GetResMat("parts_mat_1").ptr()->m_id, name, NULL);
        m_paletteEnabled[i] = true;
        nw4r::g3d::ResTexData* texture = unk7D690.GetResTex(name).ptr();
        float height = (float)texture->m_height / 10.0f;
        float width = (float)texture->m_width / 10.0f;
        m_paletteSizes[i].m_x = width;
        m_paletteSizes[i].m_y = height;
        m_paletteSizes[i].m_z = 1.0f;
        m_paletteIcons[i]->setObjScale(&m_paletteSizes[i]);
        m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteIcons[i]->m_scnMdl), "pos00");
        if (x + width > m_paletteViewportWidth) {
            if (m_paletteViewportWidth > x) {
                float margin = (m_paletteViewportWidth - x) * 0.5f;
                for (; rowStart < i; rowStart++) {
                    if (m_paletteEnabled[rowStart]) m_palettePositions[rowStart].m_x += margin;
                }
            }
            top = bottom;
            x = 0.0f;
            rowStart = i;
        }
        Vec3f position(x, top, 0.0f);
        if (i != 0) {
            Vec3f next(x, top - 1.0f, 0.0f);
            while (!isPutOn(i, &next, first)) {
                position = next;
                next.m_y -= 1.0f;
            }
        }
        m_palettePositions[i] = position;
        if (bottom > top - height) bottom = top - height - 1.0f;
        x += 1.0f + width;
    }
    if (m_paletteViewportWidth > x) {
        float margin = (m_paletteViewportWidth - x) * 0.5f;
        for (; rowStart < i; rowStart++) {
            if (m_paletteEnabled[rowStart]) m_palettePositions[rowStart].m_x += margin;
        }
    }
    for (; first < end; first++) {
        if (m_paletteEnabled[first]) {
            m_palettePositions[first].m_x += m_paletteSizes[first].m_x * 0.5f;
            m_palettePositions[first].m_y -= m_paletteSizes[first].m_y * 0.5f - y;
            m_paletteIcons[first]->setTrans(&m_palettePositions[first]);
        }
    }
    return y + bottom + 1.0f;
}

// Palette layout's rectangle test. The test skips entry zero and
// visits enabled entries preceding the candidate within the supplied group.
bool muStageEditUI::isPutOn(int count, Vec3f* position, int first) {
    if (position->m_y < 0.0f) return true;
    Vec3f otherPosition;
    Vec3f size;
    size = m_paletteSizes[count + first];
    int entry = count - 1;
    for (int remaining = entry; remaining != 0; --remaining, --entry) {
        if (m_paletteEnabled[entry]) {
            Vec3f otherSize;
            otherPosition = m_palettePositions[first + entry];
            otherSize = m_paletteSizes[first + entry];
            if (position->m_x <= otherPosition.m_x + otherSize.m_x &&
                otherPosition.m_x <= position->m_x + size.m_x &&
                position->m_y >= otherPosition.m_y + otherSize.m_y &&
                otherPosition.m_y >= position->m_y + size.m_y) return true;
        }
    }
    return false;
}

void muStageEditUI::setPalettCursorPos(int scrollIntoView) {
    Vec3f position = m_palettePositions[m_paletteSelection];
    position.m_x += m_paletteSizes[m_paletteSelection].m_x / 2.0f;
    position.m_y -= m_paletteSizes[m_paletteSelection].m_y / 2.0f;
    m_paletteCursor->setTrans(&position);
    if (scrollIntoView) {
        float top = -m_palettePositions[m_paletteSelection].m_y - m_paletteSizes[m_paletteSelection].m_y / 2.0f;
        if (m_paletteCategory == 3 && -top >= -3.0f) top = 0.0f;
        m_paletteCursor->getPos(&position, "underN");
        float bottom = (-m_palettePositions[m_paletteSelection].m_y + m_paletteSizes[m_paletteSelection].m_y / 2.0f) - position.m_y * 2.0f;
        if (bottom > m_paletteScrollLimit) bottom = m_paletteScrollLimit;
        if (top < m_paletteTranslation.m_y) {
            m_paletteScrollTarget = top;
            m_paletteScrolling = true;
        } else if (bottom > m_paletteTranslation.m_y + m_paletteViewportHeight) {
            m_paletteScrolling = true;
            m_paletteScrollTarget = bottom - m_paletteViewportHeight;
        }
    }
}

// Leaving a test play: the editor camera animation is bound again and the editor models
// go back into the scene layers.
void muStageEditUI::setTestEnd() {
    m_state = 10;
    m_exitRequest = 0;
    nw4r::g3d::ResFile* sceneRes = &m_cameraResFile;
    nw4r::g3d::ResAnmScn anm;
    gfSceneRoot* root = g_gfSceneRoot;
    anm = sceneRes->GetResAnmScn(0);
    anm.Bind(anm);
    root->setUseCameraAnim(true);
    root->setResAnmScn(&anm, 0x2a);
    root->setInfoCamResAnm(&anm);
    root->add(gfSceneRoot::Layer_Chara, m_testModel->m_scnMdl);
    root->add(gfSceneRoot::Layer_Chara, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_gridGroup));
    root->add(gfSceneRoot::Layer_Info, m_infoModel);
    for (u32 i = 0; i < 4; ++i) {
        root->add(gfSceneRoot::Layer_Info, m_scrollArrows[i]->m_scnMdl);
    }
}

void muStageEditUI::setSaveProcess() {
    // HYPOTHESIS: word 0x44 is a sub-state, and the scene animation lives in the resource file at 0x7D69C.
    int state = 13;
    m_state = state;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x44) = 0;
    nw4r::g3d::ResFile* sceneRes = reinterpret_cast<nw4r::g3d::ResFile*>(reinterpret_cast<char*>(this) + 0x7D69C);
    gfSceneRoot* root = g_gfSceneRoot;
    nw4r::g3d::ResAnmScn anm;
    anm = sceneRes->GetResAnmScn(0);
    anm.Bind(anm);
    root->setUseCameraAnim(true);
    root->setResAnmScn(&anm, 0x2A);
    root->setInfoCamResAnm(&anm);
    setSaveScreen();
    lbl_805A0008->endKeepScreen();
}

static inline void divide(Vec3f& v, float divisor) {
    Vec3fScale(&v, &v, 1.0f / divisor);
}

// Whether no part is on the cells under the part that is being placed.
inline bool muStageEditUI::areCellsFree() {
    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
    u32 column = (u32)((float)halfColumns + m_partColumn - (float)(int)(m_partCells.m_x / 2.0f));
    u32 row = (u32)((float)halfRows - (m_partRow + (float)(int)(m_partCells.m_y / 2.0f)));
    for (u32 y = 0; (float)y < m_partCells.m_y; y++) {
        for (u32 x = 0; (float)x < m_partCells.m_x; x++) {
            if (m_gridParts[0][row + y][column + x] != -1) return false;
        }
    }
    return true;
}

// Colors the cursor by whether the part can be put down: the cells are free and the stage has room for its cost.
inline void muStageEditUI::updatePartCursor() {
    if (areCellsFree() && m_costBar->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
        if (unkBC298 != 1) {
            m_gridPart->changeAnimN(1, 0x12, true, false);
            unkBC298 = 1;
            m_gridPartFrame->setFrameMatCol(0.0f);
        }
    } else if (unkBC298 != 2) {
        m_gridPart->changeAnimN(2, 0x12, true, false);
        unkBC298 = 2;
        m_gridPartFrame->setFrameMatCol(1.0f);
    }
}

// The place of the selected part among the parts of every category.
inline u32 muStageEditUI::getSelectedPartIndex() {
    u32 first = 0;
    if (m_paletteCategory == muStageEditDataManager::Category_All) return m_paletteSelection;
    for (u32 i = 0; i < m_paletteCategory; i++) first += unkC4758->getNumUnits(i);
    return first + m_paletteSelection;
}

// The palette: a direction goes to the closest part on that side, or out of the palette when there is none; A takes
// the part.
void muStageEditUI::calcPalette(int immediate) {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    u32 next = m_paletteSelection;
    bool found = false;
    float best;
    u32 i;
    Vec2f direction;
    Vec2f difference;
    Vec2f origin(m_palettePositions[m_paletteSelection].m_x, m_palettePositions[m_paletteSelection].m_y);
    if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        direction.m_x = 0.0f;
        direction.m_y = 1.0f;
        origin.m_x = m_palettePositions[m_paletteSelection].m_x;
        origin.m_y = m_palettePositions[m_paletteSelection].m_y + m_paletteSizes[m_paletteSelection].m_y / 2.0f;
        for (i = 0; i < m_paletteSelection; i++) {
            if (!m_paletteEnabled[i]) continue;
            muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, i);
            if (m_partSize == 1 && !data->m_hasMedium) continue;
            if (m_partSize == 2 && !data->m_hasLarge) continue;
            float x = m_palettePositions[i].m_x - origin.m_x;
            float y = m_palettePositions[i].m_y - origin.m_y;
            difference.m_x = x;
            difference.m_y = y;
            float distance = difference.length() / 2.0f;
            difference.normalize();
            if (!found) {
                best = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (best >= 0.0705f) {
                    next = i;
                    found = true;
                }
            } else {
                float score = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (score > best) {
                    next = i;
                    best = score;
                }
            }
        }
        if (!found) {
            for (u32 i = m_paletteCount - 1; i > 0; i--) {
                if (!m_paletteEnabled[i]) continue;
                muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, i);
                if (m_partSize == 1 && !data->m_hasMedium) continue;
                if (m_partSize == 2 && !data->m_hasLarge) continue;
                next = i;
                found = true;
                break;
            }
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        direction.m_x = 0.0f;
        direction.m_y = -1.0f;
        origin.m_x = m_palettePositions[m_paletteSelection].m_x;
        origin.m_y = m_palettePositions[m_paletteSelection].m_y - m_paletteSizes[m_paletteSelection].m_y / 2.0f;
        for (i = m_paletteSelection + 1; i < m_paletteCount; i++) {
            if (!m_paletteEnabled[i]) continue;
            muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, i);
            if (m_partSize == 1 && !data->m_hasMedium) continue;
            if (m_partSize == 2 && !data->m_hasLarge) continue;
            float x = m_palettePositions[i].m_x - origin.m_x;
            float y = m_palettePositions[i].m_y - origin.m_y;
            difference.m_x = x;
            difference.m_y = y;
            float distance = difference.length() / 2.0f;
            difference.normalize();
            if (!found) {
                best = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (best >= 0.0705f) {
                    next = i;
                    found = true;
                }
            } else {
                float score = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (score > best) {
                    next = i;
                    best = score;
                }
            }
        }
        if (!found) {
            next = 0;
            found = true;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        direction.m_x = -1.0f;
        direction.m_y = 0.0f;
        origin.m_x = m_palettePositions[m_paletteSelection].m_x - m_paletteSizes[m_paletteSelection].m_x / 2.0f;
        origin.m_y = m_palettePositions[m_paletteSelection].m_y;
        for (i = 0; i < m_paletteCount; i++) {
            if (!m_paletteEnabled[i]) continue;
            muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, i);
            if (m_partSize == 1 && !data->m_hasMedium) continue;
            if (m_partSize == 2 && !data->m_hasLarge) continue;
            if (i == m_paletteSelection) continue;
            float x = m_palettePositions[i].m_x - origin.m_x;
            float y = m_palettePositions[i].m_y - origin.m_y;
            difference.m_x = x;
            difference.m_y = y;
            float distance = difference.length() / 2.0f;
            difference.normalize();
            if (!found) {
                best = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (best >= 0.0705f) {
                    next = i;
                    found = true;
                }
            } else {
                float score = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (score > best) {
                    next = i;
                    best = score;
                }
            }
        }
        if (!found) {
            Vec3f position;
            position = m_paletteCursor->m_trans;
            Vec3fAdd(&position, &position, &m_paletteTranslation);
            if (position.m_y >= -3.6f) {
                m_paletteGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl));
                m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
                setTotalCostBar(0, 0);
                m_state = 9;
                m_categoryTab->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
            } else {
                setGridCursor();
                for (u32 i = 0; i < 4; i++) {
                    if (m_scrollState[i] != 3) setGridScroll(i, 0);
                }
                m_state = 4;
                if (m_gridParts[0][m_gridCell / g_stageEditColumns[m_stageSize]][m_gridCell % g_stageEditColumns[m_stageSize]] != -1) {
                    m_gridPart->changeAnimN(0, 0x12, true, false);
                    unkBC298 = 0;
                }
            }
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        direction.m_x = 1.0f;
        direction.m_y = 0.0f;
        origin.m_x = m_palettePositions[m_paletteSelection].m_x + m_paletteSizes[m_paletteSelection].m_x / 2.0f;
        origin.m_y = m_palettePositions[m_paletteSelection].m_y;
        for (i = 0; i < m_paletteCount; i++) {
            if (!m_paletteEnabled[i]) continue;
            muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, i);
            if (m_partSize == 1 && !data->m_hasMedium) continue;
            if (m_partSize == 2 && !data->m_hasLarge) continue;
            if (i == m_paletteSelection) continue;
            float x = m_palettePositions[i].m_x - origin.m_x;
            float y = m_palettePositions[i].m_y - origin.m_y;
            difference.m_x = x;
            difference.m_y = y;
            float distance = difference.length() / 2.0f;
            difference.normalize();
            if (!found) {
                best = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (best >= 0.0705f) {
                    next = i;
                    found = true;
                }
            } else {
                float score = (difference.m_x * direction.m_x + difference.m_y * direction.m_y) / distance;
                if (score > best) {
                    next = i;
                    best = score;
                }
            }
        }
        if (!found && m_paletteScrollLimit > m_paletteViewportHeight) {
            m_state = 2;
            m_paletteGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl));
            m_paletteAnchor = m_paletteCursor->m_trans;
            Vec3fAdd(&m_paletteAnchor, &m_paletteAnchor, &m_paletteTranslation);
            m_paletteCursorVisible->setFrameVisible(1.0f);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        m_paletteGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl));
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
        setTotalCostBar(0, 0);
        m_scrollBar->changeAnimN(1, 0x11, true, false);
        m_state = 8;
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Z) {
        g_sndSystem->playSE(static_cast<SndID>(0x1D98), -1, 0, 0, -1);
        nextCategory();
        m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
        next = 0;
        found = true;
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Y) {
        if (m_actionKind != 3) {
            m_state = 19;
            found = true;
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) {
        if (setTotalCostBar(1, 0)) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D92), -1, 0, 0, -1);
            m_curPartIndex = getSelectedPartIndex();
            m_curPartVariant = m_paletteVariant;
            m_curPartId = unkC4758->getData(m_paletteCategory, m_paletteVariant, m_paletteSelection)->m_id;
            m_curPartSize = m_partSize;
            unkBC2A8[m_settingDataNum] = MuObject::create(&m_partModels[m_paletteVariant][getSelectedPartIndex()], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
            const char* names[3] = {"syou", "chu", "dai"};
            m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl), names[m_stageSize]);
            setPartsModel(NULL, 3);
            m_partTargetScale = unkBC2A8[m_settingDataNum]->getObjScale();
            m_partTargetPos = unkBC2A8[m_settingDataNum]->m_trans;
            m_partMoving = true;
            m_partScaling = true;
            Vec3f scale(1.0f, 1.0f, 1.0f);
            divide(scale, 5.0f);
            Vec3fScale(&scale, &scale, g_stageEditBaseScale[2] / g_stageEditBaseScale[m_stageSize] / g_stageEditZoomScale[m_stageSize][m_zoomLevel] * 0.5f);
            unkBC2A8[m_settingDataNum]->setObjScale(&scale);
            Vec3f position;
            position = m_paletteCursor->m_trans;
            Vec3fAdd(&position, &position, &m_paletteTranslation);
            position.m_x = 20.0f;
            position.m_y += 19.6f;
            unkBC2A8[m_settingDataNum]->setTrans(&position);
            m_state = 3;
            m_buttons->changeAnimN(1, 0x11, true, false);
            updatePartCursor();
            m_gridPartFrame->setFrameVisible(2.0f);
            for (u32 row = 0; row < g_stageEditRows[m_stageSize]; row++) {
                for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; column++) {
                    if (m_gridParts[0][row][column] != -1) unkC3FA8[row][column]->setFrameVisible(1.0f);
                    else unkC3FA8[row][column]->setFrameVisible(0.0f);
                }
            }
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) {
        m_paletteGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl));
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
        setTotalCostBar(0, 0);
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        m_state = 10;
        m_menuButtons->changeAnimN(1, 0x11, true, false);
        m_hoverButton = 1;
    }
    if (found) {
        m_paletteSelection = next;
        setTotalCostBar(1, 0);
        setPalettCursorPos(1);
        setGridPartsCursor(0);
    }
}

// TODO: clean up, give variables real names
namespace jj_61E4 {
typedef unsigned int u32;

struct PadSt {
    u32 w[3];
    u32 w3;
    u32 w4;
    u32 w5;
    char pad[0x33 - 0x18];
    unsigned char stickY;
    char rest[0x40 - 0x34];
};

struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(int);
};

struct Ptr0C {
    char pad[0xC];
    int v;
};

struct Menu {
    char p0[0x40];
    int state;
    char p1[0x7D500 - 0x44];
    float cur;
    char p2[0x7D518 - 0x7D504];
    float step;
    float maxv;
    bool flag;
    float newv;
    int done;
    char p3[0x7D560 - 0x7D52C];
    Ptr0C* sel;
    char p4[0x7D580 - 0x7D564];
    int obj580;
    char p5[0x7D64C - 0x7D584];
    void* muObj;
    char p6[0x7D688 - 0x7D650];
    VObj* vobj;
    char p7[0xC4500 - 0x7D68C];
    int mode;
};

extern "C" {
extern void* g_gfPadSystem;
extern void* g_sndSystem;
extern const float lbl_5_rodata_C;
extern const float lbl_5_rodata_1E4;

void getSysPadStatus__11gfPadSystemFiP11gfPadStatus(void*, int, PadSt*);
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
void setFrameVisible__8MuObjectFf(void*, float);
void ctrlSetup__13muStageEditUIFP11gfPadStatusi(Menu*, PadSt*, int);
void setScroll2Palette__13muStageEditUIFv(Menu*);
void setTotalCostBar__13muStageEditUIFii(Menu*, int, int);
void changeAnimN__8MuObjectFiUlbb(int, int, int, int, int);

void calcPalScroll__13muStageEditUIFv(Menu* self) {
    PadSt st;
    float v = self->cur;
    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &st);
    ctrlSetup__13muStageEditUIFP11gfPadStatusi(self, &st, 0);
    float old = self->newv;
    if (st.w5 & 8) {
        v -= self->step;
        if (v < lbl_5_rodata_C) v = lbl_5_rodata_C;
        self->newv = v;
        self->flag = true;
    } else if (st.w5 & 4) {
        v += self->step;
        if (v + self->step > self->maxv) v = self->maxv - self->step;
        self->newv = v;
        self->flag = true;
    } else if (st.w5 & 1) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
        self->state = 1;
        setScroll2Palette__13muStageEditUIFv(self);
    } else if (st.w3 & 0x800) {
        if (self->mode != 3) {
            self->state = 0x13;
        } else {
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 3, -1, 0, 0, -1);
        }
    }
    int y = (signed char)st.stickY;
    if (y < -0x1E) {
        v -= (float)(y - 0x1E) / lbl_5_rodata_1E4;
        if (v + self->step > self->maxv) v = self->maxv - self->step;
        self->newv = v;
        self->flag = true;
    } else if (y > 0x1E) {
        v -= (float)(y + 0x1E) / lbl_5_rodata_1E4;
        if (v < lbl_5_rodata_C) v = lbl_5_rodata_C;
        self->newv = v;
        self->flag = true;
    } else if (st.w3 & 0x1000) {
        setFrameVisible__8MuObjectFf(self->muObj, lbl_5_rodata_C);
        self->vobj->v13(self->sel->v);
        setTotalCostBar__13muStageEditUIFii(self, 0, 0);
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);
        self->state = 10;
        changeAnimN__8MuObjectFiUlbb(self->obj580, 1, 0x11, 1, 0);
        self->done = 1;
    }
    if (old != self->newv) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 7, -1, 0, 0, -1);
    }
}
}
}

// Returning from the grid selects the closest enabled palette entry to the
// previous anchor, rather than resetting selection to the first part.
void muStageEditUI::setScroll2Palette() {
    m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
    m_paletteCursorVisible->setFrameVisible(0.0f);
    float bestDistance = 3.402823466e+38f;
    u32 closest = 0;
    Vec3fSub(&m_paletteAnchor, &m_paletteAnchor, &m_paletteTranslation);
    for (u32 i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {
            Vec3f delta;
            Vec3fSub(&delta, &m_palettePositions[i], &m_paletteAnchor);
            float square = delta.m_z * delta.m_z + (delta.m_x * delta.m_x + delta.m_y * delta.m_y);
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) distance = 0.0f;
            else distance = square * rsqrtf(square);
            if (bestDistance > distance) {
                closest = i;
                bestDistance = distance;
            }
        }
    }
    m_paletteSelection = closest;
    setPalettCursorPos(1);
    setGridPartsCursor(0);
}

// Keep the selected cell/part in the 40 x 32 viewport when changing zoom,
// then clamp the grid edges so panning does not expose empty space.
void muStageEditUI::setScaleGrid(int animate) {
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (m_state != 6 && m_state != 7 && m_state != 11 && m_state != 12 &&
        m_state != 4 && m_state != 19 && m_state != 20) {
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
    }
    float left;
    float top;
    float width;
    float height;
    if (m_state == 6 || m_state == 7 || m_state == 1 || m_state == 2 ||
        m_state == 11 || m_state == 12 || m_partDragging) {
        top = 4.0f * (m_partRow + (float)(int)(m_partCells.m_y / 2.0f)) + 1.5f;
        left = 4.0f * (m_partColumn - (float)(int)(m_partCells.m_x / 2.0f)) - 1.5f;
        width = 4.0f * m_partCells.m_x * scale + 3.0f;
        height = 4.0f * m_partCells.m_y * scale + 3.0f;
    } else {
        width = height = 4.0f * scale;
        left = 4.0f * ((float)(m_gridCell % g_stageEditColumns[m_stageSize]) - (float)halfColumns);
        top = 4.0f * ((float)halfRows - (float)(m_gridCell / g_stageEditColumns[m_stageSize]));
    }
    Vec3f corner(left, top, 0.0f);
    Vec3fScale(&corner, &corner, scale);
    Vec3fAdd(&corner, &corner, &m_gridTranslation);
    // The grid moves so that the part under the cursor is in the window.
    if (corner.m_x < -20.0f) m_gridTranslation.m_x += -20.0f - corner.m_x;
    else if (corner.m_x + width > 20.0f) m_gridTranslation.m_x -= corner.m_x + width - 20.0f;
    if (corner.m_y > 16.0f) m_gridTranslation.m_y -= corner.m_y - 16.0f;
    else if (corner.m_y - height < -16.0f) m_gridTranslation.m_y += -16.0f - (corner.m_y - height);
    // Then the grid fills the window when it is large enough for that.
    Vec3f upperLeft;
    upperLeft.m_x = 4.0f * (float)-halfColumns;
    upperLeft.m_y = 4.0f * (float)halfRows;
    upperLeft.m_z = 0.0f;
    Vec3fScale(&upperLeft, &upperLeft, scale);
    Vec3fAdd(&upperLeft, &upperLeft, &m_gridTranslation);
    Vec3f lowerRight;
    lowerRight.m_x = 4.0f * (float)halfColumns;
    lowerRight.m_y = 4.0f * (float)-halfRows;
    lowerRight.m_z = 0.0f;
    if (m_stageSize == 1) lowerRight.m_y -= 4.0f;
    Vec3fScale(&lowerRight, &lowerRight, scale);
    Vec3fAdd(&lowerRight, &lowerRight, &m_gridTranslation);
    if (upperLeft.m_x > -20.0f) {
        if (lowerRight.m_x > 20.0f) m_gridTranslation.m_x -= 20.0f + upperLeft.m_x;
    } else if (lowerRight.m_x < 20.0f && upperLeft.m_x < -20.0f) {
        m_gridTranslation.m_x += 20.0f - lowerRight.m_x;
    }
    if (upperLeft.m_y < 16.0f) {
        if (lowerRight.m_y < -16.0f) m_gridTranslation.m_y += 16.0f - upperLeft.m_y;
    } else if (lowerRight.m_y > -16.0f && upperLeft.m_y > 16.0f) {
        m_gridTranslation.m_y -= 16.0f + lowerRight.m_y;
    }
    if (animate == 0) calcMoveGrid(1);
    else { m_gridScaling = true; m_gridPanning = true; }
    int state = (m_state == 19 || m_state == 20) ? m_previousState : m_state;
    bool active = (u32)(state - 10) <= 2;
    if (m_zoomLevel == 0) {
        if (active && m_hoverButton == 3) m_zoomOut->changeAnimN(2, 0x11, true, false);
        else m_zoomOut->changeAnimN(3, 0x11, false, false);
    } else if (active && m_hoverButton == 3) m_zoomOut->changeAnimN(1, 0x11, true, false);
    else m_zoomOut->changeAnimN(0, 0x11, false, false);
    if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) {
        if (active && m_hoverButton == 4) m_zoomIn->changeAnimN(2, 0x11, true, false);
        else m_zoomIn->changeAnimN(3, 0x11, false, false);
    } else if (active && m_hoverButton == 4) m_zoomIn->changeAnimN(1, 0x11, true, false);
    else m_zoomIn->changeAnimN(0, 0x11, false, false);
    for (u32 i = 0; i < 4; ++i) {
        if (m_scrollState[i] != 3) setGridScroll(i, 0);
    }
}

void muStageEditUI::calcMoveGrid(int immediate) {
    const char* names[3] = {"syou", "chu", "dai"};
    float target = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    Vec3f scale;
    bool panReady = false;
    bool scaleReady = false;
    if (immediate) {
        if ((u32)m_state <= 3) setGridPartsCursor(1);
        scale.m_x = scale.m_y = target;
        scale.m_z = 1.0f;
        // The scale of the grid is an animation of its node, which setRotate writes and getAnimScale reads back.
        m_grid->setRotate(names[m_stageSize], &scale);
        m_grid->setTrans(&m_gridTranslation);
        m_gridScaling = false;
        m_gridPanning = false;
    } else {
        Vec3f translation;
        if (m_gridScaling) {
            m_grid->getAnimScale(&scale, names[m_stageSize]);
            float step = (target - scale.m_x) / 8.0f;
            float next = scale.m_x + step;
            if ((float)__fabs(target - next) < 0.001f) {
                scale.m_x = target;
                scaleReady = true;
                scale.m_y = target;
                m_gridScaling = false;
            } else {
                scale.m_x = next;
                scale.m_y += step;
                if ((float)__fabs(target - (next + step)) < 0.1f) scaleReady = true;
            }
            m_grid->setRotate(names[m_stageSize], &scale);
        } else {
            scaleReady = true;
        }
        if (m_gridPanning) {
            bool xReady = false;
            translation = m_grid->m_trans;
            float next = translation.m_x + (m_gridTranslation.m_x - translation.m_x) / 8.0f;
            if ((float)__fabs(m_gridTranslation.m_x - next) < 0.05f) {
                translation.m_x = m_gridTranslation.m_x;
                xReady = true;
            } else {
                translation.m_x = next;
            }
            next = translation.m_y + (m_gridTranslation.m_y - translation.m_y) / 8.0f;
            if ((float)__fabs(m_gridTranslation.m_y - next) < 0.05f) {
                translation.m_y = m_gridTranslation.m_y;
                if (xReady) {
                    panReady = true;
                    m_gridPanning = false;
                }
            } else {
                translation.m_y = next;
            }
            m_grid->setTrans(&translation);
        } else {
            panReady = true;
        }
        if (panReady && scaleReady) {
            if ((u32)(m_state - 1) <= 2) setGridPartsCursor(1);
        }
        int row = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
        int column = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
        Vec3f position;
        m_grid->getAnimScale(&scale, names[m_stageSize]);
        position.m_x = 4.0f * (float)(column + 1);
        position.m_y = 4.0f * (float)(row - 1);
        position.m_z = 0.0f;
        Vec3fScale(&position, &position, scale.m_x);
        translation = m_grid->m_trans;
        Vec3fAdd(&position, &position, &translation);
        m_gridCursor->setTrans(&position);
    }
}

static inline float getLength(const Vec3f& v) {
    float square = v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
    if ((float)__fabs(square) <= 1.17549435e-38f) return 0.0f;
    return square * rsqrtf(square);
}

// Puts the cursor on the visible grid cell closest to where it was: a part of the palette, a button or an arrow.
void muStageEditUI::setGridCursor() {
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    bool found = false;
    Vec3f cursor;
    Vec3f position;
    switch (m_state) {
    case 1:
        m_paletteGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl));
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
        setTotalCostBar(0, 0);
        cursor = m_paletteCursor->m_trans;
        Vec3fAdd(&cursor, &cursor, &m_paletteTranslation);
        cursor.m_y += 19.6f;
        cursor.m_x = 20.0f;
        break;
    case 8:
        m_scrollBar->changeAnimN(0, 0x11, false, false);
        cursor.m_x = -20.0f;
        cursor.m_y = 16.0f;
        cursor.m_z = 0.0f;
        break;
    case 9:
        m_categoryTab->changeAnimN(m_paletteCategory, 0x13, false, false);
        m_categoryTab->setFrameFlg(9.0f, 0x13);
        cursor.m_x = 20.0f;
        cursor.m_y = 16.0f;
        cursor.m_z = 0.0f;
        break;
    case 10:
        cursor.m_y = -16.0f;
        cursor.m_z = 0.0f;
        if (m_hoverButton == 0) {
            cursor.m_x = -20.0f;
        } else {
            char name[8];
            sprintf(name, "pos%02d", m_hoverButton + 1);
            m_buttons->getPos(&position, name);
            cursor.m_x = position.m_x + 6.5f + 4.0f * scale;
        }
        break;
    }
    float best = 0.0f;
    int row, column;
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int lastRow = -halfRows;
    if (m_stageSize == 1) lastRow = -halfRows - 1;
    for (int i = halfRows; i > lastRow; i--) {
        for (int j = -halfColumns; j < halfColumns; j++) {
            position.m_x = 4.0f + 4.0f * (float)j;
            position.m_y = 4.0f * (float)i - 4.0f;
            position.m_z = 0.0f;
            Vec3fScale(&position, &position, scale);
            Vec3fAdd(&position, &position, &m_gridTranslation);
            Vec3fSub(&position, &position, &cursor);
            float distance = getLength(position);
            if (!found || best > distance) {
                best = distance;
                row = i;
                column = j;
                found = true;
            }
        }
    }
    float cellSize = 4.0f * scale;
    Vec2f limit;
    limit.m_x = 20.0f - 0.75f * cellSize;
    limit.m_y = 16.0f - 0.75f * cellSize;
    // HYPOTHESIS: both branches do the same; the medium stage has an odd number of rows.
    if (m_stageSize == 1) {
        while (m_gridTranslation.m_y + (float)(row - 1) * cellSize > limit.m_y) row--;
    } else {
        while (m_gridTranslation.m_y + (float)(row - 1) * cellSize > limit.m_y) row--;
    }
    while (m_gridTranslation.m_y + (float)row * cellSize < -limit.m_y) row++;
    while (m_gridTranslation.m_x + (float)(column + 1) * cellSize < -limit.m_x) column++;
    while (m_gridTranslation.m_x + (float)column * cellSize > limit.m_x) column--;
    position.m_x = 4.0f * (float)(column + 1);
    position.m_y = 4.0f * (float)(row - 1);
    position.m_z = 0.0f;
    Vec3fScale(&position, &position, scale);
    Vec3fAdd(&position, &position, &m_gridTranslation);
    m_gridCursor->setTrans(&position);
    m_gridCell = (halfRows - row) * g_stageEditColumns[m_stageSize] + (column + halfColumns);
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl), "pos07");
    setPartsPut(m_gridCell % g_stageEditColumns[m_stageSize], m_gridCell / g_stageEditColumns[m_stageSize]);
    for (u32 i = 0; i < 4; i++) setGridScroll(i, 0);
}

// The cursor on the grid: a direction moves it by a cell, or on to a scroll arrow, the buttons or the palette. A picks up
// the part under it, X removes the part.
void muStageEditUI::calcGridFree() {
    Vec3f points[6];
    gfPadStatus pad;
    Vec3f position;
    Vec3f offset;
    char name[8];
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    bool leaving = false;
    int column = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
    int row = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
    int direction = 4;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (m_scrollState[0] == 2) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_state = 5;
            m_scrollArrows[0]->changeAnimN(2, 0x13, true, false);
            m_scrollArrow = 0;
            leaving = true;
        } else if (row < halfRows) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            direction = 0;
            row++;
        } else {
            m_gridPartFrame->setFrameVisible(0.0f);
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            position = m_gridCursor->m_trans;
            m_buttons->getPos(&points[0], "col8");
            m_buttons->getPos(&points[1], "col9");
            m_buttons->getPos(&offset, "pos07");
            Vec3fAdd(&position, &position, &offset);
            if (position.m_x <= points[0].m_x) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                leaving = true;
                m_scrollBar->changeAnimN(1, 0x11, true, false);
                m_state = 8;
            } else if (position.m_x >= points[1].m_x) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                m_state = 9;
                leaving = true;
                m_categoryTab->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
            }
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        if (m_scrollState[3] == 2) {
            m_state = 5;
            m_scrollArrows[3]->changeAnimN(2, 0x13, true, false);
            m_scrollArrow = 3;
            leaving = true;
        } else if ((m_stageSize == 1 && row > -halfRows) || (m_stageSize != 1 && row > 1 - halfRows)) {
            direction = 3;
            row--;
        } else {
            m_gridPartFrame->setFrameVisible(0.0f);
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            position = m_gridCursor->m_trans;
            m_buttons->getPos(&offset, "pos07");
            Vec3fAdd(&position, &position, &offset);
            for (u32 i = 2; i < 8; i++) {
                sprintf(name, "col%d", i);
                m_buttons->getPos(&points[i - 2], name);
            }
            if (position.m_x <= points[0].m_x) {
                m_state = 10;
                m_firstButton->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 0;
                leaving = true;
            } else if (position.m_x <= points[1].m_x) {
                m_state = 10;
                m_menuButtons->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 1;
                leaving = true;
            } else if (position.m_x <= points[2].m_x) {
                m_state = 10;
                if (m_undoState != 2) m_undoButton->changeAnimN(1, 0x11, true, false);
                else m_undoButton->changeAnimN(3, 0x11, true, false);
                m_hoverButton = 2;
                leaving = true;
            } else if (position.m_x <= points[3].m_x) {
                m_state = 10;
                if (m_zoomLevel == 0) m_zoomOut->changeAnimN(2, 0x11, true, false);
                else m_zoomOut->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 3;
                leaving = true;
            } else if (position.m_x <= points[4].m_x) {
                m_state = 10;
                if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) m_zoomIn->changeAnimN(2, 0x11, true, false);
                else m_zoomIn->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 4;
                leaving = true;
            } else if (position.m_x <= points[5].m_x) {
                m_state = 10;
                m_flipButton->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 5;
                leaving = true;
            } else {
                m_state = 10;
                m_sizeButton->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 6;
                leaving = true;
                m_sizeButton->setFrameVisible((float)m_partSize);
            }
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        if (m_scrollState[1] == 2) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_state = 5;
            m_scrollArrows[1]->changeAnimN(2, 0x13, true, false);
            m_scrollArrow = 1;
            leaving = true;
        } else if (column > -halfColumns) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            direction = 1;
            column--;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        if (m_scrollState[2] == 2) {
            m_state = 5;
            m_scrollArrows[2]->changeAnimN(2, 0x13, true, false);
            m_scrollArrow = 2;
            leaving = true;
        } else if (column < halfColumns - 1) {
            direction = 2;
            column++;
        } else {
            setPalette2Grid();
            m_state = 1;
            m_gridPartFrame->setFrameVisible(0.0f);
            m_gridPart->changeAnimN(3, 0x12, true, false);
            unkBC298 = 3;
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) {
        if (m_gridParts[0][halfRows - row][column + halfColumns] != -1) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D92), -1, 0, 0, -1);
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl));
            int part = m_gridParts[0][halfRows - row][column + halfColumns];
            m_curPartId = unk7DA98[part].unk00;
            m_partCells.m_x = unk7DA98[part].m_cells.m_x;
            m_partCells.m_y = unk7DA98[part].m_cells.m_y;
            m_partColumn = unk7DA98[part].m_column;
            m_partRow = unk7DA98[part].m_row;
            m_curPartIndex = unk7DA98[part].unk0C;
            m_curPartVariant = unk7DA98[part].unk08;
            m_curPartSize = unk7DA98[part].unk04;
            m_pickedColumn = m_partColumn;
            m_pickedRow = m_partRow;
            m_pickedCells.m_x = m_partCells.m_x;
            m_pickedCells.m_y = m_partCells.m_y;
            m_pickedSize = m_curPartSize;
            m_pickedVariant = m_curPartVariant;
            MuObject* object = unkBC2A8[part];
            muStageEditDataManager::Data* data = unkC4758->getDataId(m_curPartId);
            m_pickedPos = object->m_trans;
            m_settingDataNum--;
            if (data->m_category <= muStageEditDataManager::Category_Fix) unk100--;
            for (int i = part; i < m_settingDataNum; i++) {
                unkBC2A8[i] = unkBC2A8[i + 1];
                memcpy(&unk7DA98[i], &unk7DA98[i + 1], sizeof(Unk7DA98));
            }
            unkBC2A8[m_settingDataNum] = object;
            for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
                    if (part == m_gridParts[0][i][j]) m_gridParts[0][i][j] = -1;
                    else if (m_gridParts[0][i][j] > part) m_gridParts[0][i][j]--;
                    if (part == m_gridParts[1][i][j]) m_gridParts[1][i][j] = -1;
                    else if (m_gridParts[1][i][j] > part) m_gridParts[1][i][j]--;
                }
            }
            m_state = 7;
            m_pickedPart.m_pos = unkBC2A8[m_settingDataNum]->m_trans;
            m_pickedPart.m_part.unk00 = data->m_id;
            m_pickedPart.m_part.unk04 = m_curPartSize;
            m_pickedPart.m_part.unk08 = m_curPartVariant;
            m_pickedPart.m_part.unk0C = m_curPartIndex;
            m_pickedPart.m_part.m_column = m_partColumn;
            m_pickedPart.m_part.m_row = m_partRow;
            m_pickedPart.m_part.m_cells.m_x = m_partCells.m_x;
            m_pickedPart.m_part.m_cells.m_y = m_partCells.m_y;
            setPartsModel(data, m_curPartSize);
            m_buttons->changeAnimN(1, 0x11, true, false);
            updatePartCursor();
            setScaleGrid(1);
            m_gridPartFrame->setFrameVisible(3.0f);
            for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
                    if (m_gridParts[0][i][j] != -1) unkC3FA8[i][j]->setFrameVisible(1.0f);
                    else unkC3FA8[i][j]->setFrameVisible(0.0f);
                }
            }
            int cost = data->getCost(m_curPartSize);
            m_totalCost -= cost;
            setTotalCostBar(1, cost);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Y) {
        if (m_actionKind != 3) {
            m_state = 19;
            row = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
            column = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_X) {
        if (m_gridParts[0][halfRows - row][column + halfColumns] != -1) {
            g_sndSystem->playSE(static_cast<SndID>(0x1DA0), -1, 0, 0, -1);
            m_edited = true;
            int part = m_gridParts[0][halfRows - row][column + halfColumns];
            m_newPart.m_pos = unkBC2A8[part]->m_trans;
            delete unkBC2A8[part];
            unkBC2A8[part] = NULL;
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            m_gridPartFrame->setFrameVisible(0.0f);
            int cost = unkC4758->getDataId(unk7DA98[part].unk00)->getCost(unk7DA98[part].unk04);
            m_totalCost -= cost;
            setTotalCostBar(0, cost);
            m_settingDataNum--;
            if (m_settingDataNum >= 0) {
                m_undoState = 1;
                unkC4758->getDataId(part);
                memcpy(&m_newPart.m_part, &unk7DA98[part], sizeof(Unk7DA98));
                m_actionKind = 2;
                m_undoButton->changeAnimN(0, 0x11, true, false);
            } else {
                m_undoState = 0;
            }
            if (unkC4758->getDataId(unk7DA98[part].unk00)->m_category <= muStageEditDataManager::Category_Fix) unk100--;
            for (int i = part; i < m_settingDataNum; i++) {
                unkBC2A8[i] = unkBC2A8[i + 1];
                memcpy(&unk7DA98[i], &unk7DA98[i + 1], sizeof(Unk7DA98));
            }
            unkBC2A8[m_settingDataNum] = NULL;
            for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
                    if (part == m_gridParts[0][i][j]) m_gridParts[0][i][j] = -1;
                    else if (m_gridParts[0][i][j] > part) m_gridParts[0][i][j]--;
                    if (part == m_gridParts[1][i][j]) m_gridParts[1][i][j] = -1;
                    else if (m_gridParts[1][i][j] > part) m_gridParts[1][i][j]--;
                }
            }
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        leaving = true;
        m_scrollBar->changeAnimN(1, 0x11, true, false);
        m_state = 8;
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Z) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        setPalette2Grid();
        setPaletteStartPos();
        m_state = 1;
        m_gridPartFrame->setFrameVisible(0.0f);
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) {
        leaving = true;
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        m_state = 10;
        m_menuButtons->changeAnimN(1, 0x11, true, false);
        m_hoverButton = 1;
    }
    if (leaving) {
        reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl));
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
        m_gridPartFrame->setFrameVisible(0.0f);
    }
    if (m_state != 1) {
        const char* names[3] = {"syou", "chu", "dai"};
        Vec3f scale;
        m_grid->getAnimScale(&scale, names[m_stageSize]);
        position.m_x = 4.0f * (float)(column + 1);
        position.m_y = 4.0f * (float)(row - 1);
        position.m_z = 0.0f;
        Vec3fScale(&position, &position, scale.m_x);
        Vec3f translation = m_grid->m_trans;
        Vec3fAdd(&position, &position, &translation);
        m_gridCursor->setTrans(&position);
        m_gridCell = (halfRows - row) * g_stageEditColumns[m_stageSize] + (column + halfColumns);
    }
    if (direction != 4) {
        setGridScroll(direction, 1);
        if (setPartsPut(column + halfColumns, halfRows - row)) {
            if (unkBC298 != 0) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            m_gridPartFrame->setFrameVisible(0.0f);
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_8D44 {

struct Self {
    char pad0[0x40];
    int state;
    int result;
    char pad48[0xF8-0x48];
    void* window;
    void* scn;
    char pad100[0x7D160-0x100];
    int index;
    int sort;
    int toggle;
    int mode;
    int reset;
    char pad7D174[0x7D528-0x7D174];
    int selection;
    char pad7D52C[2];
    u8 level;
    char pad7D52F[0x7D554-0x7D52F];
    MuObject* objects[20];
    char pad7D5A4[0x7D684-0x7D5A4];
    nw4r::g3d::ScnGroup* group;
    char pad7D688[0x7D6A0-0x7D688];
    char res[0xC4500-0x7D6A0];
    int error;
    char padC4504[0xC4588-0xC4504];
    int condition;
    char padC458C[0xC4644-0xC458C];
    int stateFlag;
    void* msg;
};
struct Tbl { int v[7]; };
extern "C" {
extern gfKeepFrameBuffer* lbl_805A0008;
extern const unsigned char g_stageEditMaxZoom[];
extern const Tbl lbl_5_rodata_228;
void ctrlSetup__13muStageEditUIFP11gfPadStatusi(void*, gfPadStatus*, int);
void changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
void setMdlData__13muStageEditUIFv(void*);
void setPalettCursorPos__13muStageEditUIFi(void*, int);
void setScaleGrid__13muStageEditUIFi(void*, int, int);
void setGridCursor__13muStageEditUIFv(void*);
void setGridScroll__13muStageEditUIFii(void*, int, int);
int fn_5_11624(void*);
void setUseCameraAnim__11gfSceneRootFb(void*, int);
void removeInfoCamResAnm__11gfSceneRootFv(void*);
void setAButtonPushedControllerData__16muMenuControllerFv();
void* fn_801AB6CC(void*, unsigned int*, int);
void* getMsgData__5MuMsgFUlPPv(void*, unsigned long, u32*);
void* fn_800BF048(int, void*, unsigned long, void*, void*, int, int, int, int, int, int, int);
}
template<class T> static inline T& at(void* p, unsigned long off) { return *(T*)((char*)p + off); }
static inline void se(int id) { g_sndSystem->playSE((SndID)id, -1, 0, 0, -1); }
extern "C" void calcButton__13muStageEditUIFv(Self* self) {
    int var31 = 0;
    int var30 = 0;
    int var29;
    int var28 = 0;
    unsigned int heapTmp;
    u32 msgSize;
    Tbl tbl = lbl_5_rodata_228;
    gfPadStatus status;
    char buf[0x100];
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup__13muStageEditUIFP11gfPadStatusi(self, &status, 0);
    u32 pb = status.m_buttonsPressedThisFrame.bits;
    if (pb & 0x200) {
        se(0);
        changeAnimN__8MuObjectFiUlbb(self->objects[10], 1, 0x11, 1, 0);
        self->state = 8;
        var31 = 1;
    } else if (pb & 0x10) {
        se(0x1D98);
        int nc = (self->sort + 1) % 4;
        self->sort = nc;
        changeAnimN__8MuObjectFiUlbb(self->objects[19], nc, 0x13, 1, 0);
        self->reset = 0;
        drainNode(self->group);
        setMdlData__13muStageEditUIFv(self);
        setPalettCursorPos__13muStageEditUIFi(self, 1);
    } else {
        u32 pb2 = status.m_buttonsPressedThisFrame2.bits;
        if (pb2 & 8) {
            se(0);
            setGridCursor__13muStageEditUIFv(self);
            setGridScroll__13muStageEditUIFii(self, 3, 0);
            self->state = 4;
            var31 = 1;
        } else if (pb2 & 1) {
            if (self->selection != 0) {
                se(0);
                var30 = 1;
                var29 = self->selection - 1;
            }
        } else if (pb2 & 2) {
            if (self->selection != 6) {
                se(0);
                var30 = 1;
                var29 = self->selection + 1;
            }
        } else if (pb & 0x800) {
            if (self->error != 3) {
                int state = 0x13;
                if (self->selection == 2) state = 0x14;
                self->state = state;
            } else se(3);
        } else if (pb & 0x100) {
            switch (self->selection) {
            case 0: case 1:
                se(1); var28 = 1; break;
            case 2:
                if (self->error != 3) self->state = 0x14;
                else se(3);
                break;
            case 3:
                if (self->level != 0) {
                    se(0x1D95);
                    unsigned char old = self->level;
                    self->level = old - 1;
                    setScaleGrid__13muStageEditUIFi(self, 1, old);
                }
                break;
            case 4:
                if (self->level < g_stageEditMaxZoom[self->index]) {
                    se(0x1D94);
                    unsigned char old = self->level;
                    self->level = old + 1;
                    setScaleGrid__13muStageEditUIFi(self, 1, old);
                }
                break;
            case 5:
                se(0x1D97);
                self->toggle = (self->toggle == 0);
                self->reset = 0;
                drainNode(self->group);
                setMdlData__13muStageEditUIFv(self);
                setPalettCursorPos__13muStageEditUIFi(self, 1);
                break;
            case 6:
                if (self->mode == 2) {
                    se(0x1DA1);
                    self->mode = 0;
                } else {
                    se(0x1D96);
                    self->mode = self->mode + 1;
                }
                self->objects[16]->setFrameVisible((float)self->mode);
                self->reset = 0;
                drainNode(self->group);
                setMdlData__13muStageEditUIFv(self);
                setPalettCursorPos__13muStageEditUIFi(self, 1);
                setPalettCursorPos__13muStageEditUIFi(self, 1);
                break;
            }
        } else if (pb & 0x1000) {
            se(1);
            if (self->selection == 1) var28 = 1;
            else { var29 = 1; var30 = 1; }
        }
    }
    if (var28 != 0) {
        if (fn_5_11624(self) == 0) {
            self->state = 0x16;
            memset(buf, 0, 0x100);
            void* msgData = getMsgData__5MuMsgFUlPPv(self->msg, 4, &msgSize);
            memcpy(buf, msgData, msgSize);
            void* heap = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2A);
            void* scn = fn_801AB6CC(heap, &heapTmp, 1);
            self->scn = scn;
            g_gfSceneRoot->add((gfSceneRoot::LayerType)8, (nw4r::g3d::ScnMdl*)scn);
            self->window = fn_800BF048(0, buf, msgSize + 1, self->res,
                self->scn, 0x1A, 0, 0x2A, 0x2B, 0, 0, 0xF0);
        } else {
            if (self->selection == 0) se(1);
            else se(0x1D99);
            setAButtonPushedControllerData__16muMenuControllerFv();
            drainNode(at<nw4r::g3d::ScnGroup*>(g_gfSceneRoot, 0x450));
            drainNode(at<nw4r::g3d::ScnGroup*>(g_gfSceneRoot, 0x3C0));
            if (self->selection == 0) {
                self->stateFlag = 4;
                self->result = 3;
                self->state = 0x19;
                lbl_805A0008->startKeepScreen();
                setUseCameraAnim__11gfSceneRootFb(g_gfSceneRoot, 0);
                g_gfSceneRoot->removeResAnmScn();
                removeInfoCamResAnm__11gfSceneRootFv(g_gfSceneRoot);
            } else {
                self->result = 2;
                self->state = 0x19;
                setUseCameraAnim__11gfSceneRootFb(g_gfSceneRoot, 0);
                g_gfSceneRoot->removeResAnmScn();
                removeInfoCamResAnm__11gfSceneRootFv(g_gfSceneRoot);
            }
        }
    }
    if (var31 != 0 || var30 != 0) {
        int m = self->selection;
        int r4;
        if (m == 2) r4 = (self->condition == 2) ? 2 : 0;
        else if ((m == 3 && self->level == 0) ||
                 (m == 4 && self->level == g_stageEditMaxZoom[self->index])) r4 = 3;
        else r4 = 0;
        changeAnimN__8MuObjectFiUlbb(self->objects[tbl.v[m]], r4, 0x11, 0, 0);
    }
    if (var30 != 0) {
        self->selection = var29;
        if (var29 == 6)
            self->objects[16]->setFrameVisible((float)self->mode);
        int m = self->selection;
        int r4;
        if (m == 2) r4 = (self->condition == 2) ? 3 : 1;
        else if ((m == 3 && self->level == 0) ||
                 (m == 4 && self->level == g_stageEditMaxZoom[self->index])) r4 = 2;
        else r4 = 1;
        changeAnimN__8MuObjectFiUlbb(self->objects[tbl.v[m]], r4, 0x11, 1, 0);
    }
}
}

// The buttons for the part that is being placed: zoom out, zoom in, flip, size.
void muStageEditUI::calcButtonParts() {
    int buttons[7] = {9, 11, 12, 14, 13, 15, 16};
    bool closed = false;
    bool moved = false;
    int next;
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) || (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP)) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        if (m_state == 12) m_state = 7;
        else m_state = 6;
        closed = true;
        if (unkBC298 == 1) m_gridPart->changeAnimN(1, 0x12, true, false);
        else if (unkBC298 == 2) m_gridPart->changeAnimN(2, 0x12, true, false);
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        if (m_hoverButton != 3) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            moved = true;
            next = m_hoverButton - 1;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        if (m_hoverButton != 6) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            moved = true;
            next = m_hoverButton + 1;
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) {
        switch (m_hoverButton) {
        case 3:
            if (m_zoomLevel != 0) {
                g_sndSystem->playSE(static_cast<SndID>(0x1D95), -1, 0, 0, -1);
                m_zoomLevel--;
                setScaleGrid(1);
            }
            break;
        case 4:
            if (m_zoomLevel < g_stageEditMaxZoom[m_stageSize]) {
                g_sndSystem->playSE(static_cast<SndID>(0x1D94), -1, 0, 0, -1);
                m_zoomLevel++;
                setScaleGrid(1);
            }
            break;
        case 5:
            g_sndSystem->playSE(static_cast<SndID>(0x1D97), -1, 0, 0, -1);
            flipPart();
            break;
        case 6:
            if (m_curPartSize == 2) g_sndSystem->playSE(static_cast<SndID>(0x1DA1), -1, 0, 0, -1);
            else g_sndSystem->playSE(static_cast<SndID>(0x1D96), -1, 0, 0, -1);
            changeSizeSelParts(m_curPartId, 1);
            updatePartCursor();
            break;
        }
    }
    if (closed || moved) {
        int anim = 0;
        if ((m_hoverButton == 3 && m_zoomLevel == 0) ||
            (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) anim = 3;
        unk7D554[buttons[m_hoverButton]]->changeAnimN(anim, 0x11, false, false);
    }
    if (moved) {
        m_hoverButton = next;
        if (next == 6) m_sizeButton->setFrameVisible((float)m_curPartSize);
        int anim = 1;
        if ((m_hoverButton == 3 && m_zoomLevel == 0) ||
            (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) anim = 2;
        unk7D554[buttons[m_hoverButton]]->changeAnimN(anim, 0x11, true, false);
    }
}

// Arrow states: 0 unavailable, 1 can scroll, 2 selected cell requests scrolling;
// state 3 is reserved by the surrounding input handler.
void muStageEditUI::setGridScroll(int direction, int clearOpposite) {
    Vec2f limit;
    Vec2f cell;
    Vec2f translation;
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int x = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
    int y = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    float cellSize = 4.0f * scale;
    float width = (float)halfColumns * cellSize;
    float height = (float)halfRows * cellSize;
    limit.m_x = 20.0f - 0.75f * cellSize;
    limit.m_y = 16.0f - 0.75f * cellSize;
    translation.m_x = m_gridTranslation.m_x;
    translation.m_y = m_gridTranslation.m_y;
    cell.m_x = 4.0f * (float)x * scale + translation.m_x;
    cell.m_y = 4.0f * (float)y * scale + translation.m_y;
    u32 rows = g_stageEditRows[m_stageSize];
    int state = 0;
    switch (direction) {
    case 0:
        if (height + m_gridTranslation.m_y > 16.0f) {
            if (m_scrollState[0] != 1) m_scrollArrows[0]->changeAnimN(1, 0x13, true, false);
            if (y == halfRows || cell.m_y > limit.m_y) state = 2;
            else state = 1;
        } else {
            m_scrollArrows[0]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[3] = 0;
        break;
    case 1:
        if (-width + m_gridTranslation.m_x < -20.0f) {
            if (m_scrollState[1] != 1) m_scrollArrows[1]->changeAnimN(1, 0x13, true, false);
            if (x == -halfColumns || cell.m_x < -limit.m_x) state = 2;
            else state = 1;
        } else {
            m_scrollArrows[1]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[2] = 0;
        break;
    case 2:
        if (width + m_gridTranslation.m_x > 20.0f) {
            if (m_scrollState[2] != 1) m_scrollArrows[2]->changeAnimN(1, 0x13, true, false);
            cell.m_x += cellSize;
            if (x == halfColumns - 1 || cell.m_x > limit.m_x) state = 2;
            else state = 1;
        } else {
            m_scrollArrows[2]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[1] = 0;
        break;
    case 3: {
        float bottom = -height + m_gridTranslation.m_y;
        if (rows % 2 == 1) bottom -= cellSize;
        if (bottom < -16.0f) {
            if (m_scrollState[3] != 1) m_scrollArrows[3]->changeAnimN(1, 0x13, true, false);
            cell.m_y -= cellSize;
            if (y == 1 - halfRows || cell.m_y < -limit.m_y) state = 2;
            else state = 1;
        } else {
            m_scrollArrows[3]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[0] = 0;
        break;
    }
    }
    m_scrollState[direction] = state;
}

// The scroll arrows of the grid: A scrolls while it is held, a direction goes back to the grid or on to the palette,
// the tab or the buttons.
void muStageEditUI::calcGridScrollBar() {
    int previousState = m_state;
    bool closed = false;
    bool moved = false;
    int anim;
    int halfRows, halfColumns;
    int column, row;
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    halfRows = g_stageEditRows[m_stageSize] >> 1;
    halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    float cellSize = 4.0f * scale;
    row = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
    column = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
    float halfWidth = (float)halfColumns * cellSize;
    float halfHeight = (float)halfRows * cellSize;
    Vec3f points[6];
    gfPadStatus pad;
    Vec3f position;
    Vec3f offset;
    char name[8];
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    Vec2f limit;
    limit.m_x = 20.0f - 0.75f * cellSize;
    limit.m_y = 16.0f - 0.75f * cellSize;
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Y) {
        if (m_actionKind != 3 && m_undoState != 0) {
            m_state = 19;
            moved = true;
            anim = 1;
            row = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
            column = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) {
        m_paletteCursorVisible->setFrameVisible(0.0f);
        setTotalCostBar(0, 0);
        closed = true;
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        m_state = 10;
        m_menuButtons->changeAnimN(1, 0x11, true, false);
        m_hoverButton = 1;
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Z) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        setPalette2Grid();
        closed = true;
        m_state = 1;
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        closed = true;
        m_scrollBar->changeAnimN(1, 0x11, true, false);
        m_state = 8;
    } else {
        switch (m_scrollArrow) {
        case 0:
            if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
                position = m_gridCursor->m_trans;
                m_buttons->getPos(&points[0], "col8");
                m_buttons->getPos(&points[1], "col9");
                m_buttons->getPos(&offset, "pos07");
                Vec3fAdd(&position, &position, &offset);
                if (position.m_x <= points[0].m_x) {
                    g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                    closed = true;
                    m_scrollBar->changeAnimN(1, 0x11, true, false);
                    m_state = 8;
                } else if (position.m_x >= points[1].m_x) {
                    g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                    m_state = 9;
                    closed = true;
                    m_categoryTab->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
                }
            } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                moved = true;
                anim = 1;
            } else if (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) {
                if (m_gridTranslation.m_y + halfHeight - 0.3f > 16.0f) {
                    float rest = limit.m_y - m_gridTranslation.m_y;
                    while (rest - cellSize > 0.0f) rest -= cellSize;
                    if (0.3f + rest > cellSize) m_gridCell -= g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y -= 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    row = halfRows;
                    m_gridTranslation.m_y = 16.0f - halfHeight;
                    moved = true;
                    anim = 0;
                }
            }
            break;
        case 1:
            if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                moved = true;
                anim = 1;
            } else if (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) {
                if (0.3f + (m_gridTranslation.m_x - halfWidth) < -20.0f) {
                    float rest = limit.m_x + m_gridTranslation.m_x;
                    while (rest - cellSize > 0.0f) rest -= cellSize;
                    if (0.3f + rest >= cellSize) m_gridCell--;
                    m_gridTranslation.m_x += 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    column = -halfColumns;
                    m_gridTranslation.m_x = halfWidth - 20.0f;
                    moved = true;
                    anim = 0;
                }
            }
            break;
        case 2:
            if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                moved = true;
                anim = 1;
            } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                setPalette2Grid();
                closed = true;
                m_state = 1;
            } else if (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) {
                if (m_gridTranslation.m_x + halfWidth - 0.3f > 20.0f) {
                    float rest = limit.m_x - m_gridTranslation.m_x;
                    while (rest - cellSize > 0.0f) rest -= cellSize;
                    if (0.3f + rest >= cellSize) m_gridCell++;
                    m_gridTranslation.m_x -= 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    column = halfColumns - 1;
                    m_gridTranslation.m_x = 20.0f - halfWidth;
                    moved = true;
                    anim = 0;
                }
            }
            break;
        case 3:
            if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                position = m_gridCursor->m_trans;
                m_buttons->getPos(&offset, "pos07");
                Vec3fAdd(&position, &position, &offset);
                for (u32 i = 2; i < 8; i++) {
                    sprintf(name, "col%d", i);
                    m_buttons->getPos(&points[i - 2], name);
                }
                if (position.m_x <= points[0].m_x) {
                    m_state = 10;
                    m_firstButton->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 0;
                    closed = true;
                } else if (position.m_x <= points[1].m_x) {
                    m_state = 10;
                    m_menuButtons->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 1;
                    closed = true;
                } else if (position.m_x <= points[2].m_x) {
                    m_state = 10;
                    if (m_undoState != 2) m_undoButton->changeAnimN(1, 0x11, true, false);
                    else m_undoButton->changeAnimN(3, 0x11, true, false);
                    m_hoverButton = 2;
                    closed = true;
                } else if (position.m_x <= points[3].m_x) {
                    m_state = 10;
                    if (m_zoomLevel == 0) m_zoomOut->changeAnimN(2, 0x11, true, false);
                    else m_zoomOut->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 3;
                    closed = true;
                } else if (position.m_x <= points[4].m_x) {
                    m_state = 10;
                    if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) m_zoomIn->changeAnimN(2, 0x11, true, false);
                    else m_zoomIn->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 4;
                    closed = true;
                } else if (position.m_x <= points[5].m_x) {
                    m_state = 10;
                    m_flipButton->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 5;
                    closed = true;
                } else {
                    m_state = 10;
                    m_sizeButton->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 6;
                    closed = true;
                    m_sizeButton->setFrameVisible((float)m_partSize);
                }
            } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                moved = true;
                anim = 1;
            } else if (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) {
                float bottom = -halfHeight + m_gridTranslation.m_y;
                if (g_stageEditRows[m_stageSize] % 2 == 1) bottom -= cellSize;
                if (0.3f + bottom < -16.0f) {
                    float rest = limit.m_y + m_gridTranslation.m_y;
                    while (rest - cellSize > 0.0f) rest -= cellSize;
                    if (0.3f + rest >= cellSize) m_gridCell += g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y += 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    if (row != -((g_stageEditRows[m_stageSize] - 1) >> 1)) m_gridCell += g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y = halfHeight - 16.0f;
                    if (g_stageEditRows[m_stageSize] % 2 == 1) m_gridTranslation.m_y += cellSize;
                    row = -(halfRows - 1);
                    if (g_stageEditRows[m_stageSize] % 2 == 1) row = -halfRows;
                    moved = true;
                    anim = 0;
                }
            }
            break;
        }
    }
    if (closed) {
        for (u32 i = 0; i < 4; i++) setGridScroll(i, 0);
    }
    if (moved) {
        m_gridCell = (halfRows - row) * g_stageEditColumns[m_stageSize] + (halfColumns + column);
        position.m_x = 4.0f + 4.0f * (float)column;
        position.m_y = 4.0f * (float)row - 4.0f;
        position.m_z = 0.0f;
        Vec3fScale(&position, &position, scale);
        Vec3fAdd(&position, &position, &m_gridTranslation);
        m_gridCursor->setTrans(&position);
        if (m_state != 19) {
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl), "pos07");
        }
        if (setPartsPut(halfColumns + column, halfRows - row)) {
            if (unkBC298 != 0) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            m_gridPartFrame->setFrameVisible(0.0f);
        }
        unk7D554[m_scrollArrow + 5]->changeAnimN(anim, 0x13, true, false);
        if (m_state == previousState) m_state = 4;
        for (u32 i = 0; i < 4; i++) {
            if (m_scrollState[i] != 3) setGridScroll(i, 0);
        }
    }
}

// The cursor goes from the grid back to the palette: the closest enabled part is selected, and the grid cell
// goes back to the middle.
void muStageEditUI::setPalette2Grid() {
    reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl));
    m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
    Vec3f cursor;
    cursor = m_gridCursor->m_trans;
    cursor.m_x = 0.0f;
    cursor.m_y -= 19.6f;
    float bestDistance = 3.402823466e+38f;
    u32 closest = 0;
    for (u32 i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {
            Vec3f delta;
            delta = m_palettePositions[i] + m_paletteTranslation - cursor;
            float distance = getLength(delta);
            if (bestDistance > distance) {
                closest = i;
                bestDistance = distance;
            }
        }
    }
    m_paletteSelection = closest;
    setPalettCursorPos(1);
    setGridPartsCursor(1);
    m_gridPart->changeAnimN(3, 0x12, true, false);
    unkBC298 = 3;
    m_gridCell = g_stageEditColumns[m_stageSize] / 2 + g_stageEditRows[m_stageSize] / 2 * g_stageEditColumns[m_stageSize];
    setTotalCostBar(1, 0);
}

// The save window: the name (the date when there is none yet), the comment, the icon and the music of the stage.
void muStageEditUI::setSaveScreen() {
    unkC4648->printIndex(2, 3, NULL);
    if (strlen(m_stageName) == 0) {
        OSCalendarTime date;
        OSTicksToCalendarTime(OSGetTime(), &date);
        char text[0x20];
        sprintf(text, "ST%04d%02d%02d%02d%02d%02d", date.year, date.month + 1, date.mday, date.hour, date.min, date.sec);
        halfToFull__7MessageFPcPCc(m_stageName, text);
    }
    unkC464C->printData(0, m_stageName, strlen(m_stageName));
    if (strlen(m_stageComment) != 0) {
        unkC464C->printData(1, m_stageComment, strlen(m_stageComment));
    }
    m_thumbnail->changeAnimN(0, 0x11, true, false);
    m_thumbnail->changeAnimN(0, 2, false, false);
    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_thumbnail->setFrameVisible(1.0f);
    } else {
        m_thumbnail->setFrameVisible(0.0f);
    }
    m_saveInfo->changeAnimN(0, 0x10, true, false);
    m_saveInfo->changeAnimN(1, 7, false, false);
    m_saveInfo->setFrameNode(1.0f + (float)m_saveIcon);
    m_saveInfo->setFrameTex(getControllerTexFrame(m_saveControllerType));
    unkC4648->printIndex(0, m_bgmTitle->m_series, unkC4650);
    unkC4648->printIndex(1, m_bgmTitle->m_msgIndex, unkC4654);
    u32 playing = g_sndSystem->getBGMId();
    if (playing == m_bgmTitle->m_playId) {
        m_saveInfo->setFrameVisible(1.0f);
    } else {
        m_saveInfo->setFrameVisible(0.0f);
    }
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_saveGroup);
}

// Prints the music of the stage in the save window; its icon shows whether it is playing.
inline void muStageEditUI::showBgmTitle() {
    m_bgmTitle = lbl_805A01D8->getSeriesTitleData(m_bgmSeries, m_bgmIndex);
    unkC4648->printIndex(0, m_bgmTitle->m_series, unkC4650);
    unkC4648->printIndex(1, m_bgmTitle->m_msgIndex, unkC4654);
    u32 playing = g_sndSystem->getBGMId();
    if (playing == m_bgmTitle->m_playId) {
        m_saveInfo->setFrameVisible(1.0f);
    } else {
        m_saveInfo->setFrameVisible(0.0f);
    }
}

// The save window: the name, the comment, the series and the title of the music, and the save itself.
void muStageEditUI::calcSave() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(gmGetMenuDecisionPad(), &pad);
    MuObject* icon = m_saveInfo;
    float frame = getPadIconFrame(pad);
    if (frame >= 0.0f) icon->setFrameFlg(frame, 4);
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 1);
    if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        m_saveIcon = (m_saveIcon + 1) % 5;
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        m_saveInfo->setFrameNode(1.0f + (float)m_saveIcon);
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (m_saveIcon == 0) m_saveIcon = 4;
        else m_saveIcon--;
        m_saveInfo->setFrameNode(1.0f + (float)m_saveIcon);
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        switch (m_saveIcon) {
        case 2:
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            do {
                if (m_bgmSeries == 0) m_bgmSeries = 20;
                else m_bgmSeries--;
            } while (lbl_805A01D8->getSeriesTitleCount(m_bgmSeries) == 0);
            m_bgmIndex = 0;
            showBgmTitle();
            break;
        case 3:
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            if (m_bgmIndex == 0) {
                do {
                    if (m_bgmSeries == 0) m_bgmSeries = 21;
                    else m_bgmSeries--;
                } while (lbl_805A01D8->getSeriesTitleCount(m_bgmSeries) == 0);
                m_bgmIndex = lbl_805A01D8->getSeriesTitleCount(m_bgmSeries) - 1;
            } else {
                m_bgmIndex--;
            }
            showBgmTitle();
            break;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        switch (m_saveIcon) {
        case 2:
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            do {
                m_bgmSeries = (m_bgmSeries + 1) % 21;
            } while (lbl_805A01D8->getSeriesTitleCount(m_bgmSeries) == 0);
            m_bgmIndex = 0;
            showBgmTitle();
            break;
        case 3: {
            u32 count = lbl_805A01D8->getSeriesTitleCount(m_bgmSeries);
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_bgmIndex++;
            if (m_bgmIndex >= count) {
                do {
                    m_bgmSeries = (m_bgmSeries + 1) % 21;
                } while (lbl_805A01D8->getSeriesTitleCount(m_bgmSeries) == 0);
                m_bgmIndex = 0;
            }
            showBgmTitle();
            break;
        }
        }
    } else if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) && m_saveIcon < 4) {
        m_saveIcon = 4;
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        m_saveInfo->setFrameNode(1.0f + (float)m_saveIcon);
    } else if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A)) {
        g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        switch (m_saveIcon) {
        case 0:
            m_state = 14;
            memcpy(m_editText, m_stageName, sizeof(m_stageName));
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_saveGroup)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_nameWindow->m_scnMdl), "pos01");
            m_thumbnail->changeAnimN(1, 0x11, true, false);
            unkC4648->setFontColor(2, 0x40, 0x40, 0x40, 0xFF);
            unkC4648->printIndex(2, 3, NULL);
            m_nameEntry.init(NULL, m_saveGroup, m_nameBase, m_nameSets, m_nameCursor, NULL, 0, NULL, 0, false);
            m_nameEntry.m_padNo = gmGetMenuDecisionPad();
            m_nameBase->setFrameVisible(2.0f);
            m_nameEntry.open(m_stageName, m_editText, 0x10);
            break;
        case 1:
            m_state = 15;
            memcpy(m_editText, m_stageComment, sizeof(m_stageComment));
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_saveGroup)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_nameWindow->m_scnMdl), "pos02");
            m_thumbnail->changeAnimN(3, 0x11, true, false);
            unkC4648->setFontColor(2, 0x40, 0x40, 0x40, 0xFF);
            unkC4648->printIndex(2, 3, NULL);
            m_nameEntry.init(NULL, m_saveGroup, m_nameBase, m_nameSets, m_nameCursor, NULL, 0, NULL, 0, true);
            m_nameBase->setFrameVisible(1.0f);
            m_nameEntry.open(m_stageComment, m_editText, 0x14);
            break;
        case 2:
            m_saveIcon = 3;
            m_saveInfo->setFrameNode(1.0f + (float)m_saveIcon);
            break;
        case 3: {
            u32 bgm = m_bgmTitle->m_playId;
            if (m_bgmPlaying) {
                u32 current = g_sndSystem->getBGMId();
                g_sndSystem->stopBGM(0);
                g_sndSystem->playBGM(9999, 0, true);
                if (current == bgm) {
                    m_bgmPlaying = false;
                    m_saveInfo->setFrameVisible(0.0f);
                } else {
                    g_sndSystem->stopBGM(0);
                    g_sndSystem->playBGM(bgm, 0, true);
                    m_saveInfo->setFrameVisible(1.0f);
                }
            } else {
                g_sndSystem->stopBGM(0);
                g_sndSystem->playBGM(bgm, 0, true);
                m_bgmPlaying = true;
                m_saveInfo->setFrameVisible(1.0f);
            }
            break;
        }
        case 4: {
            m_state = 16;
            gmStageEditData* data = g_GameGlobal->m_stageEditData;
            data->m_unk18 = m_bgmTitle->m_playId;
            Message::utf8to16(reinterpret_cast<wchar_t*>(&data->m_unk1A[2]), m_stageName);
            Message::utf8to16(reinterpret_cast<wchar_t*>(data->m_unk2470), m_stageComment);
            memcpy(unkC4750->unkC + 0xA, data->m_unk2470, 0x28);
            unkC4750->setData(data, 0x2470);
            m_snapSaveTask = fn_800F18C4(&unk7D698, &unk7D6A0, unkC4658, unkC474C, 0x1E, unkC4750, m_thumbnailData, Heaps::MenuInstance,
                                         Heaps::MenuResource, static_cast<Heaps::HeapType>(0xFF));
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unkC474C);
            break;
        }
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        m_state = 10;
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        if (m_bgmPlaying) {
            g_sndSystem->stopBGM(0);
            g_sndSystem->playBGM(9999, 0, true);
            m_bgmPlaying = false;
        }
        gfSceneRoot* root = g_gfSceneRoot;
        root->unk38C[gfSceneRoot::Layer_Info].unk4->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_saveGroup));
        root->add(static_cast<gfSceneRoot::LayerType>(2), m_testModel->m_scnMdl);
        root->add(static_cast<gfSceneRoot::LayerType>(2), reinterpret_cast<nw4r::g3d::ScnMdl*>(m_gridGroup));
        root->add(gfSceneRoot::Layer_Info, m_infoModel);
        root->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_paletteGroup));
        for (u32 i = 0; i < 4; i++) root->add(gfSceneRoot::Layer_Info, m_scrollArrows[i]->m_scnMdl);
        g_GameGlobal->m_stageEditData->m_unk18 = m_bgmTitle->m_playId;
    }
}

// TODO: clean up, give variables real names
namespace jj_C4E0 {

extern "C" {
extern void* g_gfPadSystem;

void getSysPadStatus__11gfPadSystemFiP11gfPadStatus(void*, int, gfPadStatus*);
void ctrlSetup__13muStageEditUIFP11gfPadStatusi(void*, gfPadStatus*, int);
int main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(void*, gfPadStatus*, char*, int, int);
void* memcpy(void*, const void*, unsigned long);
unsigned long strlen(const char*);
void printData__5MuMsgFUlPCvi(void*, unsigned long, char*, unsigned long);
int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
void setFontColor__5MuMsgFUlUcUcUcUc(void*, unsigned long, unsigned char, unsigned char, unsigned char, unsigned char);
void printIndex__5MuMsgFUlUlPv(void*, unsigned long, unsigned long, void*);
void close__19MuSelctChrNameEntryFv(void*);
void setFrameNode__8MuObjectFf(void*, float);
}

struct MsgObj {
    virtual void n00();
    virtual void n01();
    virtual void n02();
    virtual void n03();
    virtual void n04();
    virtual void n05();
    virtual void n06();
    virtual void n07();
    virtual void n08();
    virtual void n09();
    virtual void n10();
    virtual void n11();
    virtual void n12();
    virtual void n13(void*);
};

extern "C" void calcSaveInput__13muStageEditUIFv(void* input) {
    char* self = (char*)input;
    gfPadStatus status;
    char* str;
    int index, size, mode;

    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);
    ctrlSetup__13muStageEditUIFP11gfPadStatusi(self, &status, 1);

    if (*(int*)(self + 0x40) == 14) {
        str = self + 0xC45AA;
        index = 0;
        size = 0x41;
        mode = 2;
    } else {
        str = self + 0xC45EB;
        index = 1;
        size = 0x51;
        mode = 4;
    }

    switch (main__19MuSelctChrNameEntryFP11gfPadStatusPcbb(self + 0xC4660, &status, self + 0xC46F5, 1, 1)) {
    case 0:
        memcpy(str, self + 0xC46F5, size);
    case 1:
        if (strlen(str) != 0)
            printData__5MuMsgFUlPCvi(*(void**)(self + 0xC464C), index, str, strlen(str));
        ((MsgObj*)*(void**)(self + 0x7D68C))
            ->n13(*(void**)((char*)*(void**)(self + 0x7D65C) + 0xC));
        changeAnimN__8MuObjectFiUlbb(*(void**)(self + 0x7D654), mode, 0x11, 1, 0);
        setFontColor__5MuMsgFUlUcUcUcUc(*(void**)(self + 0xC4648), 2, 0xFF, 0xFF, 0xFF, 0xFF);
        printIndex__5MuMsgFUlUlPv(*(void**)(self + 0xC4648), 2, 3, 0);
        *(int*)(self + 0x40) = 13;
        close__19MuSelctChrNameEntryFv(self + 0xC4660);
        break;
    case 2:
        strlen(self + 0xC46F5);
        printData__5MuMsgFUlPCvi(*(void**)(self + 0xC464C), index, self + 0xC46F5, strlen(self + 0xC46F5));
        setFrameNode__8MuObjectFf(*(void**)(self + 0x7D65C), (float)*(s32*)(self + 0xC46E4));
        break;
    }
}
}

// Stretches the frame of the grid part to a size and centers it: a part with an odd number of cells is off by half a cell.
inline void muStageEditUI::fitGridPart(Vec3f& corner, Vec3f& position, float halfWidth, float halfHeight) {
    corner.m_x = -halfWidth;
    corner.m_y = halfHeight;
    m_gridPart->setPos(&corner, "pos00");
    corner.m_x = halfWidth;
    corner.m_y = halfHeight;
    m_gridPart->setPos(&corner, "pos01");
    corner.m_x = -halfWidth;
    corner.m_y = -halfHeight;
    m_gridPart->setPos(&corner, "pos02");
    corner.m_x = halfWidth;
    corner.m_y = -halfHeight;
    m_gridPart->setPos(&corner, "pos03");
    if ((int)halfWidth % 4 != 0) position.m_x = 2.0f;
    if ((int)halfHeight % 4 != 0) position.m_y = -2.0f;
}

// Fits the frame of the grid part to the selected part, and works out which cell it stands on from how far the grid
// is scrolled.
void muStageEditUI::setGridPartsCursor(int show) {
    Vec3f corner;
    Vec3f position;
    corner.m_x = corner.m_y = corner.m_z = 0.0f;
    position.m_x = position.m_y = position.m_z = 0.0f;
    if (show) {
        const char* names[3] = {"syou", "chu", "dai"};
        m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl), names[m_stageSize]);
    }
    muStageEditDataManager::Data* data = unkC4758->getData(m_paletteCategory, m_paletteVariant, m_paletteSelection);
    float width, height;
    switch (m_partSize) {
    case 0:
        width = (float)data->m_width;
        height = (float)data->m_height;
        break;
    case 1:
        width = (float)data->m_widthMedium;
        height = (float)data->m_heightMedium;
        break;
    case 2:
        width = (float)data->m_widthLarge;
        height = (float)data->m_heightLarge;
        break;
    }
    switch (data->unk2B) {
    case 1:
        width += 2.0f;
        height += 2.0f;
        break;
    case 2:
        width += 2.0f;
        height += 1.0f;
        break;
    case 3:
        height += 2.0f;
        break;
    case 4:
        width += 2.0f;
        break;
    case 5:
        height += 1.0f;
        break;
    }
    m_partCells.m_x = width;
    width *= 2.0f;
    m_partCells.m_y = height;
    height *= 2.0f;
    fitGridPart(corner, position, width, height);
    float cellSize = 4.0f * g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    int cells = 0;
    float rest = __fabs(m_gridTranslation.m_x);
    while (rest > cellSize) {
        rest -= cellSize;
        cells++;
    }
    if (rest > cellSize * 0.5f) cells++;
    if (m_gridTranslation.m_x < 0.0f) {
        position.m_x += 4.0f * (float)cells;
        m_partColumn = (float)cells;
    } else {
        position.m_x -= 4.0f * (float)cells;
        m_partColumn = (float)-cells;
    }
    cells = 0;
    rest = __fabs(m_gridTranslation.m_y);
    while (rest > cellSize) {
        rest -= cellSize;
        cells++;
    }
    if (rest > cellSize * 0.5f) cells++;
    if (m_gridTranslation.m_y < 0.0f) {
        position.m_y += 4.0f * (float)cells;
        m_partRow = (float)cells;
    } else {
        position.m_y -= 4.0f * (float)cells;
        m_partRow = (float)-cells;
    }
    m_gridPart->setTrans(&position);
}

// Draws the capacity gauge: the cost of the placed parts, and on top of it the cost of one more part.
// Returns 0 when that part no longer fits.
int muStageEditUI::setTotalCostBar(int showPart, int cost) {
    float maxCost[3] = {8000.0f, 8000.0f, 8000.0f};
    int fits = 1;
    Vec3f position;
    m_costBar->getPos(&position, "pos00");
    position.m_x = 18.0f * (float)m_totalCost / maxCost[m_stageSize];
    m_costBar->setPos(&position, "pos00");
    m_costBarAdd->getPos(&position, "pos00");
    if (showPart) {
        if (cost == 0) {
            cost = unkC4758->getData(m_paletteCategory, m_paletteVariant, m_paletteSelection)->getCost(m_partSize);
        }
        position.m_x = 18.0f * (float)(m_totalCost + (u16)cost) / maxCost[m_stageSize];
        if ((float)(m_totalCost + (u16)cost) > maxCost[m_stageSize]) {
            m_costBar->setFrameVisible(1.0f);
            fits = 0;
        } else {
            m_costBar->setFrameVisible(0.0f);
        }
    } else {
        position.m_x = 0.0f;
        if ((float)m_totalCost > maxCost[m_stageSize]) {
            m_costBar->setFrameVisible(1.0f);
            fits = 0;
        } else {
            m_costBar->setFrameVisible(0.0f);
        }
    }
    m_costBarAdd->setPos(&position, "pos00");
    return fits;
}

// Gives the model of the part that is being placed the scale of its size and the position of the grid part.
void muStageEditUI::setPartsModel(muStageEditDataManager::Data* data, int size) {
    Vec3f scale(1.0f, 1.0f, 1.0f);
    divide(scale, 5.0f);
    float x, y;
    if (data == NULL) data = unkC4758->getData(m_paletteCategory, m_paletteVariant, m_paletteSelection);
    if (size == 3) size = m_partSize;
    switch (size) {
    case 0:
        x = 1.0f;
        y = 1.0f;
        break;
    case 1:
        x = (float)data->m_widthMedium / (float)data->m_width;
        y = (float)data->m_heightMedium / (float)data->m_height;
        break;
    case 2:
        x = (float)data->m_widthLarge / (float)data->m_width;
        y = (float)data->m_heightLarge / (float)data->m_height;
        break;
    }
    scale.m_x *= x;
    scale.m_y *= y;
    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
    Vec3f position;
    position = m_gridPart->m_trans;
    if (data->unk2B == 2 || data->unk2B == 5) position.m_y -= 2.0f;
    unkBC2A8[m_settingDataNum]->setTrans(&position);
}

// The part that is being placed: a direction moves it by a cell, or on to the buttons. A puts it down and Z does so and
// goes on with another one. B gives it up, and X removes a part that was picked up from the grid.
void muStageEditUI::calcPutSel() {
    gfPadStatus pad;
    Vec3f points[5];
    Vec3f delta;
    Vec3f position;
    Vec3f offset;
    Vec2f cell;
    char name[8];
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    bool moved = false;
    bool done = false;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad, 0);
    delta.m_x = delta.m_y = delta.m_z = 0.0f;
    int left, right, top, bottom;
    top = bottom = (int)(m_partCells.m_y / 2.0f);
    left = right = (int)(m_partCells.m_x / 2.0f);
    if ((int)m_partCells.m_y % 2 == 1) bottom++;
    if ((int)m_partCells.m_x % 2 == 1) right++;
    if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (m_partRow + (float)top < (float)halfRows) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_partRow += 1.0f;
            delta.m_y = 4.0f;
            moved = true;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        if ((m_stageSize == 1 && m_partRow - (float)bottom > (float)(-1 - halfRows)) ||
            (m_stageSize != 1 && m_partRow - (float)bottom > (float)-halfRows)) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_partRow -= 1.0f;
            delta.m_y = -4.0f;
            moved = true;
        } else {
            position = m_gridPart->m_trans;
            Vec3fScale(&position, &position, g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel]);
            m_buttons->getPos(&offset, "pos07");
            Vec3fAdd(&position, &position, &m_gridTranslation);
            Vec3fAdd(&position, &position, &offset);
            for (u32 i = 3; i < 8; i++) {
                sprintf(name, "col%d", i);
                m_buttons->getPos(&points[i - 3], name);
            }
            if (position.m_x > points[1].m_x) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
                if (position.m_x <= points[2].m_x) {
                    if (m_zoomLevel == 0) m_zoomOut->changeAnimN(2, 0x11, true, false);
                    else m_zoomOut->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 3;
                } else if (position.m_x <= points[3].m_x) {
                    if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) m_zoomIn->changeAnimN(2, 0x11, true, false);
                    else m_zoomIn->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 4;
                } else if (position.m_x <= points[4].m_x) {
                    m_flipButton->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 5;
                } else {
                    m_sizeButton->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 6;
                    m_sizeButton->setFrameVisible(m_curPartSize);
                }
                if (m_state == 6) m_state = 11;
                else m_state = 12;
                m_gridPart->changeAnimN(3, 0x12, true, false);
            }
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        if (m_partColumn - (float)left > (float)-halfColumns) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_partColumn -= 1.0f;
            delta.m_x = -4.0f;
            moved = true;
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        if (m_partColumn + (float)right < (float)halfColumns) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            m_partColumn += 1.0f;
            delta.m_x = 4.0f;
            moved = true;
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        if (m_state == 6) {
            deletePartModel();
            done = true;
            m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
            setTotalCostBar(1, 0);
            setGridPartsCursor(0);
        } else {
            // The part goes back to where it was picked up.
            done = true;
            m_state = 4;
            cell.m_x = m_pickedColumn;
            cell.m_y = m_pickedRow;
            if (m_pickedVariant != m_curPartVariant) flipPart();
            while (m_pickedSize != m_curPartSize) changeSizeSelParts(m_curPartId, 1);
            m_partColumn = m_pickedColumn;
            m_partRow = m_pickedRow;
            muStageEditDataManager::Data* data = unkC4758->getDataId(m_curPartId);
            setPartsGrid(data);
            m_undoState = 0;
            m_settingDataNum++;
            m_undoButton->changeAnimN(0, 0x11, true, false);
            if (data->m_category <= muStageEditDataManager::Category_Fix) unk100++;
            setPartsPut((int)cell.m_x + halfColumns, halfRows - (int)cell.m_y);
            if (unkBC2A8[m_settingDataNum - 1] != NULL) unkBC2A8[m_settingDataNum - 1]->setTrans(&m_pickedPos);
            m_state = 7;
            setScaleGrid(1);
            m_state = 4;
            m_gridPart->changeAnimN(0, 0x12, true, false);
            unkBC298 = 0;
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_X) {
        if (m_state == 7) {
            g_sndSystem->playSE(static_cast<SndID>(0x1DA0), -1, 0, 0, -1);
            m_edited = true;
            done = true;
            cell.m_x = m_partColumn;
            cell.m_y = m_partRow;
            unkC4758->getDataId(m_curPartId);
            m_undoState = 1;
            m_actionKind = 2;
            m_newPart = m_pickedPart;
            deletePartModel();
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            m_gridPartFrame->setFrameVisible(0.0f);
            setTotalCostBar(0, 0);
            if (setPartsPut((int)cell.m_x + halfColumns, halfRows - (int)cell.m_y)) {
                if (unkBC298 != 0) {
                    m_gridPart->changeAnimN(0, 0x12, true, false);
                    unkBC298 = 0;
                }
            } else {
                m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
                m_gridPartFrame->setFrameVisible(0.0f);
            }
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_Z) {
        if (unkBC298 == 1 && m_state == 6) {
            g_sndSystem->playSE(static_cast<SndID>(0x1D93), -1, 0, 0, -1);
            m_edited = true;
            muStageEditDataManager::Data* data = unkC4758->getDataId(m_curPartId);
            setPartsGrid(data);
            m_undoState = 1;
            m_actionKind = 1;
            m_newPart.m_pos = unkBC2A8[m_settingDataNum]->m_trans;
            m_newPart.m_part.unk00 = data->m_id;
            m_newPart.m_part.unk04 = m_curPartSize;
            m_newPart.m_part.unk08 = m_curPartVariant;
            m_newPart.m_part.unk0C = m_curPartIndex;
            m_newPart.m_part.m_column = m_partColumn;
            m_newPart.m_part.m_row = m_partRow;
            m_newPart.m_part.m_cells.m_x = m_partCells.m_x;
            m_newPart.m_part.m_cells.m_y = m_partCells.m_y;
            m_undoButton->changeAnimN(0, 0x11, true, false);
            m_settingDataNum++;
            if (data->m_category <= muStageEditDataManager::Category_Fix) unk100++;
            setTotalCostBar(1, data->getCost(m_curPartSize));
            // Another one of the same part.
            unkBC2A8[m_settingDataNum] = MuObject::create(&m_partModels[m_curPartVariant][m_curPartIndex], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
            const char* const names[3] = {"syou", "chu", "dai"};
            m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl), names[m_stageSize]);
            setPartsModel(data, m_curPartSize);
            updatePartCursor();
            setScaleGrid(1);
            for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) {
                    if (m_gridParts[0][i][j] != -1) unkC3FA8[i][j]->setFrameVisible(1.0f);
                    else unkC3FA8[i][j]->setFrameVisible(0.0f);
                }
            }
        } else if (m_state == 6) {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) {
        if (unkBC298 == 1) {
            m_edited = true;
            done = true;
            cell.m_x = m_partColumn;
            cell.m_y = m_partRow;
            g_sndSystem->playSE(static_cast<SndID>(0x1D93), -1, 0, 0, -1);
            muStageEditDataManager::Data* data = unkC4758->getDataId(m_curPartId);
            setPartsGrid(data);
            m_undoState = 1;
            m_newPart.m_pos = unkBC2A8[m_settingDataNum]->m_trans;
            m_newPart.m_part.unk00 = data->m_id;
            m_newPart.m_part.unk04 = m_curPartSize;
            m_newPart.m_part.unk08 = m_curPartVariant;
            m_newPart.m_part.unk0C = m_curPartIndex;
            m_newPart.m_part.m_column = m_partColumn;
            m_newPart.m_part.m_row = m_partRow;
            m_newPart.m_part.m_cells.m_x = m_partCells.m_x;
            m_newPart.m_part.m_cells.m_y = m_partCells.m_y;
            if (m_state == 6) {
                m_actionKind = 1;
            } else {
                m_actionKind = 0;
                m_oldPart.m_pos = m_pickedPos;
                m_oldPart.m_part.unk00 = data->m_id;
                m_oldPart.m_part.unk04 = m_pickedSize;
                m_oldPart.m_part.unk08 = m_pickedVariant;
                m_oldPart.m_part.unk0C = m_curPartIndex;
                m_oldPart.m_part.m_column = m_pickedColumn;
                m_oldPart.m_part.m_row = m_pickedRow;
                m_oldPart.m_part.m_cells.m_x = m_pickedCells.m_x;
                m_oldPart.m_part.m_cells.m_y = m_pickedCells.m_y;
            }
            m_undoButton->changeAnimN(0, 0x11, true, false);
            m_undoState = 1;
            m_settingDataNum++;
            m_undoButton->changeAnimN(0, 0x11, true, false);
            if (data->m_category <= muStageEditDataManager::Category_Fix) unk100++;
            if (m_state != 6) {
                m_gridPartFrame->setFrameVisible(1.0f);
                setTotalCostBar(0, 0);
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
    }
    if (moved) {
        position = m_gridPart->m_trans;
        Vec3fAdd(&position, &position, &delta);
        m_gridPart->setTrans(&position);
        if (unkBC2A8[m_settingDataNum] != NULL) {
            position = unkBC2A8[m_settingDataNum]->m_trans;
            Vec3fAdd(&position, &position, &delta);
            unkBC2A8[m_settingDataNum]->setTrans(&position);
        }
        setScaleGrid(1);
        updatePartCursor();
    }
    if (done) {
        m_buttons->changeAnimN(2, 0x11, true, false);
        calcMoveGrid(0);
        for (u32 i = 0; i < g_stageEditRows[m_stageSize]; i++) {
            for (u32 j = 0; j < g_stageEditColumns[m_stageSize]; j++) unkC3FA8[i][j]->setFrameVisible(0.0f);
        }
        if (m_state == 6) {
            m_state = 1;
            m_paletteGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_paletteCursor->m_scnMdl), "pos00");
            setTotalCostBar(1, 0);
            setGridPartsCursor(0);
            m_gridPart->changeAnimN(3, 0x12, true, false);
            unkBC298 = 3;
        } else {
            m_state = 4;
            position.m_z = 0.0f;
            position.m_y = 4.0f * cell.m_y - 4.0f;
            position.m_x = 4.0f + 4.0f * cell.m_x;
            Vec3fScale(&position, &position, g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel]);
            Vec3fAdd(&position, &position, &m_gridTranslation);
            m_gridCursor->setTrans(&position);
            m_gridCell = (u32)((float)halfRows - cell.m_y) * g_stageEditColumns[m_stageSize] + (u32)(cell.m_x + (float)halfColumns);
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridCursor->m_scnMdl), "pos07");
            for (u32 i = 0; i < 4; i++) setGridScroll(i, 0);
        }
    }
}

// Records the part that was put down: its entry in the list, the cells it covers, and its cost.
void muStageEditUI::setPartsGrid(muStageEditDataManager::Data* data) {
    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (data == NULL) data = unkC4758->getData(m_paletteCategory, m_paletteVariant, m_paletteSelection);
    unk7DA98[m_settingDataNum].unk00 = data->m_id;
    unk7DA98[m_settingDataNum].unk04 = m_curPartSize;
    unk7DA98[m_settingDataNum].m_column = m_partColumn;
    unk7DA98[m_settingDataNum].m_row = m_partRow;
    unk7DA98[m_settingDataNum].m_cells.m_x = m_partCells.m_x;
    unk7DA98[m_settingDataNum].m_cells.m_y = m_partCells.m_y;
    unk7DA98[m_settingDataNum].unk0C = m_curPartIndex;
    unk7DA98[m_settingDataNum].unk08 = m_curPartVariant;
    u32 column = (float)halfColumns + m_partColumn - (float)(int)(m_partCells.m_x * 0.5f);
    u32 row = (float)halfRows - (m_partRow + (float)(int)(m_partCells.m_y * 0.5f));
    for (u32 i = 0; (float)i < m_partCells.m_y; i++) {
        for (u32 j = 0; (float)j < m_partCells.m_x; j++) {
            m_gridParts[0][row + i][column + j] = m_settingDataNum;
        }
    }
    // The second layer holds only the solid cells, without the margin of the part.
    Vec2f cells = m_partCells;
    switch (data->unk2B) {
    case 1:
        cells.m_x -= 2.0f;
        cells.m_y -= 2.0f;
        row++;
        column++;
        break;
    case 2:
        cells.m_x -= 2.0f;
        cells.m_y -= 1.0f;
        row++;
        column++;
        break;
    case 3:
        cells.m_y -= 2.0f;
        row++;
        break;
    case 4:
        cells.m_x -= 2.0f;
        column++;
        break;
    case 5:
        cells.m_y -= 1.0f;
        row++;
        break;
    }
    for (u32 i = 0; (float)i < cells.m_y; i++) {
        for (u32 j = 0; (float)j < cells.m_x; j++) {
            m_gridParts[1][row + i][column + j] = m_settingDataNum;
        }
    }
    switch (m_curPartSize) {
    case 0: m_totalCost += data->m_costSmall; break;
    case 1: m_totalCost += data->m_costMedium; break;
    case 2: m_totalCost += data->m_costLarge; break;
    }
    setTotalCostBar(0, 0);
}

// Puts the frame around the part that covers a cell. Returns 0 when the cell is empty.
int muStageEditUI::setPartsPut(int column, int row) {
    int part = m_gridParts[0][row][column];
    if (part != -1) {
        Vec3f corner;
        Vec3f position;
        corner.m_x = corner.m_y = corner.m_z = 0.0f;
        position.m_x = position.m_y = position.m_z = 0.0f;
        float halfWidth = 2.0f * unk7DA98[part].m_cells.m_x;
        float halfHeight = 2.0f * unk7DA98[part].m_cells.m_y;
        corner.m_x = -halfWidth;
        corner.m_y = halfHeight;
        m_gridPart->setPos(&corner, "pos00");
        corner.m_x = halfWidth;
        corner.m_y = halfHeight;
        m_gridPart->setPos(&corner, "pos01");
        corner.m_x = -halfWidth;
        corner.m_y = -halfHeight;
        m_gridPart->setPos(&corner, "pos02");
        corner.m_x = halfWidth;
        corner.m_y = -halfHeight;
        m_gridPart->setPos(&corner, "pos03");
        if ((int)halfWidth % 4 != 0) position.m_x = 2.0f;
        if ((int)halfHeight % 4 != 0) position.m_y = -2.0f;
        position.m_x += 4.0f * unk7DA98[part].m_column;
        position.m_y += 4.0f * unk7DA98[part].m_row;
        m_gridPart->setTrans(&position);
        const char* names[3] = {"syou", "chu", "dai"};
        m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl), names[m_stageSize]);
        m_gridPartFrame->setFrameVisible(1.0f);
        return 1;
    }
    return 0;
}

// Swaps the part that is being placed for the same part of the other variant.
inline void muStageEditUI::flipPart() {
    Vec3f position;
    position = unkBC2A8[m_settingDataNum]->m_trans;
    Vec3f scale;
    scale = unkBC2A8[m_settingDataNum]->getObjScale();
    deletePartModel();
    m_curPartId = unkC4758->getDataId(m_curPartId)->m_pairId;
    m_curPartVariant = !m_curPartVariant;
    unkBC2A8[m_settingDataNum] = MuObject::create(&m_partModels[m_curPartVariant][m_curPartIndex], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
    const char* names[3] = {"syou", "chu", "dai"};
    m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl), names[m_stageSize]);
    unkBC2A8[m_settingDataNum]->setTrans(&position);
    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
}

// Goes on to the next size of a part. With adjust the frame is moved as well, so that the part stays on the grid.
void muStageEditUI::changeSizeSelParts(u32 id, int adjust) {
    muStageEditDataManager::Data* data = unkC4758->getDataId(id);
    int size = (m_curPartSize + 1) % 3;
    int kind;
    float width, height;
    switch (m_curPartSize) {
    case 0:
        size = 1;
        width = (float)data->m_widthMedium;
        height = (float)data->m_heightMedium;
        kind = data->m_hasMedium;
        break;
    case 1:
        size = 2;
        width = (float)data->m_widthLarge;
        height = (float)data->m_heightLarge;
        kind = data->m_hasLarge;
        break;
    case 2:
        size = 0;
        width = (float)data->m_width;
        height = (float)data->m_height;
        kind = 1;
        break;
    }
    switch (data->unk2B) {
    case 1:
        width += 2.0f;
        height += 2.0f;
        break;
    case 2:
        width += 2.0f;
        height += 1.0f;
        break;
    case 3:
        height += 2.0f;
        break;
    case 4:
        width += 2.0f;
        break;
    case 5:
        height += 1.0f;
        break;
    }
    switch (kind) {
    case 0:
        return;
    case 1:
        m_sizeButton->setFrameVisible((float)size);
        m_curPartSize = size;
        break;
    case 2: {
        m_sizeButton->setFrameVisible((float)size);
        m_curPartSize = size;
        Vec3f position;
        position = unkBC2A8[m_settingDataNum]->m_trans;
        Vec3f scale;
        scale = unkBC2A8[m_settingDataNum]->getObjScale();
        deletePartModel();
        if (size == 1) m_curPartId = data->m_idMedium;
        else m_curPartId = data->m_idLarge;
        unkBC2A8[m_settingDataNum] = MuObject::create(&m_partModels[m_curPartVariant][m_curPartIndex], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
        const char* names[3] = {"syou", "chu", "dai"};
        m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl), names[m_stageSize]);
        unkBC2A8[m_settingDataNum]->setTrans(&position);
        unkBC2A8[m_settingDataNum]->setObjScale(&scale);
        break;
    }
    }
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (adjust) {
        int left = (int)(width * 0.5f);
        int right = left;
        if ((int)width % 2 == 1) right++;
        int grown = (int)(width - m_partCells.m_x);
        int shift = abs(grown) / 2;
        if ((int)(float)__fabs(width) % 2 == 1 && grown > 0) shift++;
        if (grown < 0) {
            m_partColumn += (float)shift;
            if (m_partColumn + (float)right > (float)halfColumns) {
                m_partColumn -= m_partColumn + (float)right - (float)halfColumns;
            }
        } else {
            m_partColumn -= (float)shift;
            if (m_partColumn - (float)left < (float)-halfColumns) {
                m_partColumn += (float)-halfColumns - (m_partColumn - (float)left);
            }
        }
        int below = (int)(height * 0.5f);
        if ((int)height % 2 == 1) below++;
        grown = (int)(height - m_partCells.m_y);
        if (grown == -1) shift = 1;
        else shift = abs(grown) / 2;
        if ((int)(float)__fabs(height) % 2 == 1 && grown > 0) shift--;
        if (grown < 0) m_partRow -= (float)shift;
        else m_partRow += (float)shift;
        if (m_partRow - (float)below < (float)-halfRows) {
            m_partRow += (float)-halfRows - (m_partRow - (float)below);
        }
    }
    Vec3f corner;
    Vec3f position;
    corner.m_x = corner.m_y = corner.m_z = 0.0f;
    position.m_x = position.m_y = position.m_z = 0.0f;
    m_partCells.m_x = width;
    width *= 2.0f;
    m_partCells.m_y = height;
    height *= 2.0f;
    fitGridPart(corner, position, width, height);
    position.m_x += 4.0f * m_partColumn;
    position.m_y += 4.0f * m_partRow;
    m_gridPart->setTrans(&position);
    setPartsModel(data, m_curPartSize);
    setTotalCostBar(1, data->getCost(m_curPartSize));
    setScaleGrid(1);
}

// HYPOTHESIS: the parts of the grid as the stage reads them: the grid origin moves to a corner and the category
// is folded into the id.
muStageEditUI::Unk110* muStageEditUI::getSettingData() {
    MuObject* object;
    u32 halfRows = g_stageEditRows[m_stageSize] / 2;
    u32 halfColumns = g_stageEditColumns[m_stageSize] / 2;
    for (u32 i = 0; i < m_settingDataNum; i++) {
        unk110[i].unk00 = unk7DA98[i].unk00;
        unk110[i].unk04 = unk7DA98[i].unk04;
        unk110[i].unk08 = unk7DA98[i].unk08;
        unk110[i].unk10 = (float)halfColumns + unk7DA98[i].m_column;
        unk110[i].unk14 = (float)halfRows - unk7DA98[i].m_row;
        unk110[i].unk18 = unk7DA98[i].m_cells.m_x;
        unk110[i].unk1C = unk7DA98[i].m_cells.m_y;
        unk110[i].unk0C = unkC4758->getDataId(unk7DA98[i].unk00)->unk2B;
        object = unkBC2A8[i];
        unk110[i].unk20 = object->m_trans;
        unk110[i].unk2C = unkBC2A8[i]->getObjScale() * 5.0f;
        unk110[i].unk00 = unk7DA98[i].unk08 + unk7DA98[i].unk00 / 10 * 10;
    }
    for (u32 i = m_settingDataNum; i < 8000; i++) {
        memset(&unk110[i], 0, sizeof(Unk110));
    }
    return unk110;
}

s16 muStageEditUI::getSettingDataNum() {
    return m_settingDataNum;
}

void muStageEditUI::setStageThumbnail(_GXTexObj* texture) {
    m_thumbnail->changeMaterialTex("thumbnail_mat", texture);
    m_thumbnailData = GXGetTexObjData(texture);
}

// HYPOTHESIS: a model that shows a button of the controller, and the animations with a frame for each controller.
struct muStageEditPadIcon {
    int m_model;
    u8 m_flags;
};

// Shows the buttons of the controller that answers on the models that have them.
inline void muStageEditUI::updatePadIcons() {
    muStageEditPadIcon icons[8] = {{10, 4}, {1, 4}, {12, 4}, {13, 4}, {14, 4}, {15, 4}, {11, 4}, {19, 4}};
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(gmGetMenuDecisionPad(), &pad);
    for (u32 i = 0; i < 8; i++) {
        MuObject* icon = unk7D554[icons[i].m_model];
        if (icon == NULL) break;
        u8 flags = icons[i].m_flags;
        float frame = getPadIconFrame(pad);
        if (frame >= 0.0f) icon->setFrameFlg(frame, flags);
    }
}

// Moves the new part a step from the palette to its place on the grid. Returns 1 when it has arrived.
int muStageEditUI::calcPartsPalette2Grid() {
    if (m_partScaling) {
        bool arrived = false;
        Vec3f scale;
        scale = unkBC2A8[m_settingDataNum]->getObjScale();
        float next = scale.m_x + (m_partTargetScale.m_x - scale.m_x) / 4.0f;
        if ((float)__fabs(m_partTargetScale.m_x - next) < 0.001f) {
            scale.m_x = m_partTargetScale.m_x;
            arrived = true;
        } else {
            scale.m_x = next;
        }
        next = scale.m_y + (m_partTargetScale.m_y - scale.m_y) / 4.0f;
        if ((float)__fabs(m_partTargetScale.m_y - next) < 0.001f) {
            scale.m_y = m_partTargetScale.m_y;
        } else {
            scale.m_y = next;
            arrived = false;
        }
        next = scale.m_z + (m_partTargetScale.m_z - scale.m_z) / 4.0f;
        if ((float)__fabs(m_partTargetScale.m_z - next) < 0.001f) {
            scale.m_z = m_partTargetScale.m_z;
            if (arrived) m_partScaling = false;
        } else {
            scale.m_z = next;
        }
        unkBC2A8[m_settingDataNum]->setObjScale(&scale);
    }
    if (m_partMoving) {
        bool arrived = false;
        Vec3f position;
        position = unkBC2A8[m_settingDataNum]->m_trans;
        float next = position.m_x + (m_partTargetPos.m_x - position.m_x) / 4.0f;
        if ((float)__fabs(m_partTargetPos.m_x - next) < 0.05f) {
            position.m_x = m_partTargetPos.m_x;
            arrived = true;
        } else {
            position.m_x = next;
        }
        next = position.m_y + (m_partTargetPos.m_y - position.m_y) / 4.0f;
        if ((float)__fabs(m_partTargetPos.m_y - next) < 0.05f) {
            position.m_y = m_partTargetPos.m_y;
            if (arrived) m_partMoving = false;
        } else {
            position.m_y = next;
        }
        unkBC2A8[m_settingDataNum]->setTrans(&position);
    }
    if (!m_partScaling && !m_partMoving) return 1;
    return 0;
}

// Moves the cursor to the cell in the middle of a part.
inline void muStageEditUI::selectPartCell(const Unk7DA98& part, int halfColumns, int halfRows) {
    m_gridCell = (halfRows - (int)part.m_row) * g_stageEditColumns[m_stageSize] + ((int)part.m_column + halfColumns);
}

// Shows on the button whether the change can be undone or done again.
inline void muStageEditUI::playUndoButton(int redo) {
    if (m_undoState != 1) {
        if (redo) m_undoButton->changeAnimN(1, 0x11, true, false);
        else m_undoButton->changeAnimN(0, 0x11, true, false);
    } else {
        if (redo) m_undoButton->changeAnimN(3, 0x11, true, false);
        else m_undoButton->changeAnimN(2, 0x11, true, false);
    }
}

// Undoes the last change of the grid, or does it again.
void muStageEditUI::calcDoAction(int redo) {
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    u32 i, j;
    int column, row;
    if (m_undoState == 0) {
        g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        return;
    }
    if (m_undoState == 1) g_sndSystem->playSE(static_cast<SndID>(0x1D9E), -1, 0, 0, -1);
    else g_sndSystem->playSE(static_cast<SndID>(0x1D9F), -1, 0, 0, -1);
    m_partDragging = true;
    if (m_actionKind == 0) {
        m_settingDataNum--;
        if (m_undoState == 1) {
            for (i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (row = 0; row < g_stageEditColumns[m_stageSize]; row++) {
                    if (m_gridParts[0][i][row] == m_settingDataNum) m_gridParts[0][i][row] = -1;
                    if (m_gridParts[1][i][row] == m_settingDataNum) m_gridParts[1][i][row] = -1;
                }
            }
            u32 left = (float)halfColumns + m_oldPart.m_part.m_column - (float)(int)(m_oldPart.m_part.m_cells.m_x / 2.0f);
            u32 top = (float)halfRows - (m_oldPart.m_part.m_row + (float)(int)(m_oldPart.m_part.m_cells.m_y / 2.0f));
            for (i = 0; (float)i < m_oldPart.m_part.m_cells.m_y; i++) {
                for (j = 0; (float)j < m_oldPart.m_part.m_cells.m_x; j++) {
                    m_gridParts[0][top + i][left + j] = m_settingDataNum;
                }
            }
            // The second layer holds only the solid cells, without the margin of the part.
            Vec2f cells = m_oldPart.m_part.m_cells;
            switch (unkC4758->getDataId(m_oldPart.m_part.unk00)->unk2B) {
            case 1:
                cells.m_x -= 2.0f;
                cells.m_y -= 2.0f;
                top++;
                left++;
                break;
            case 2:
                cells.m_x -= 2.0f;
                cells.m_y -= 1.0f;
                top++;
                left++;
                break;
            case 3:
                cells.m_y -= 2.0f;
                top++;
                break;
            case 4:
                cells.m_x -= 2.0f;
                left++;
                break;
            case 5:
                cells.m_y -= 1.0f;
                top++;
                break;
            }
            for (i = 0; (float)i < cells.m_y; i++) {
                for (j = 0; (float)j < cells.m_x; j++) {
                    m_gridParts[1][top + i][left + j] = m_settingDataNum;
                }
            }
            m_partColumn = m_oldPart.m_part.m_column;
            m_partRow = m_oldPart.m_part.m_row;
            m_partCells.m_x = m_oldPart.m_part.m_cells.m_x;
            m_partCells.m_y = m_oldPart.m_part.m_cells.m_y;
            memcpy(&unk7DA98[m_settingDataNum], &m_oldPart.m_part, sizeof(m_oldPart.m_part));
            selectPartCell(m_oldPart.m_part, halfColumns, halfRows);
        } else {
            for (i = 0; i < g_stageEditRows[m_stageSize]; i++) {
                for (row = 0; row < g_stageEditColumns[m_stageSize]; row++) {
                    if (m_gridParts[0][i][row] == m_settingDataNum) m_gridParts[0][i][row] = -1;
                    if (m_gridParts[1][i][row] == m_settingDataNum) m_gridParts[1][i][row] = -1;
                }
            }
            u32 left = (float)halfColumns + m_newPart.m_part.m_column - (float)(int)(m_newPart.m_part.m_cells.m_x / 2.0f);
            u32 top = (float)halfRows - (m_newPart.m_part.m_row + (float)(int)(m_newPart.m_part.m_cells.m_y / 2.0f));
            for (i = 0; (float)i < m_newPart.m_part.m_cells.m_y; i++) {
                for (j = 0; (float)j < m_newPart.m_part.m_cells.m_x; j++) {
                    m_gridParts[0][top + i][left + j] = m_settingDataNum;
                }
            }
            // The second layer holds only the solid cells, without the margin of the part.
            Vec2f cells = m_newPart.m_part.m_cells;
            switch (unkC4758->getDataId(m_newPart.m_part.unk00)->unk2B) {
            case 1:
                cells.m_x -= 2.0f;
                cells.m_y -= 2.0f;
                top++;
                left++;
                break;
            case 2:
                cells.m_x -= 2.0f;
                cells.m_y -= 1.0f;
                top++;
                left++;
                break;
            case 3:
                cells.m_y -= 2.0f;
                top++;
                break;
            case 4:
                cells.m_x -= 2.0f;
                left++;
                break;
            case 5:
                cells.m_y -= 1.0f;
                top++;
                break;
            }
            for (i = 0; (float)i < cells.m_y; i++) {
                for (j = 0; (float)j < cells.m_x; j++) {
                    m_gridParts[1][top + i][left + j] = m_settingDataNum;
                }
            }
            m_partColumn = m_newPart.m_part.m_column;
            m_partRow = m_newPart.m_part.m_row;
            m_partCells.m_x = m_newPart.m_part.m_cells.m_x;
            m_partCells.m_y = m_newPart.m_part.m_cells.m_y;
            memcpy(&unk7DA98[m_settingDataNum], &m_newPart.m_part, sizeof(m_newPart.m_part));
            selectPartCell(m_newPart.m_part, halfColumns, halfRows);
        }
        m_settingDataNum++;
        playUndoButton(redo);
    } else if ((m_undoState == 1 && m_actionKind == 1) || (m_undoState == 2 && m_actionKind == 2)) {
        for (i = 0; i < g_stageEditRows[m_stageSize]; i++) {
            for (row = 0; row < g_stageEditColumns[m_stageSize]; row++) {
                if (m_gridParts[0][i][row] == m_settingDataNum - 1) m_gridParts[0][i][row] = -1;
                if (m_gridParts[1][i][row] == m_settingDataNum - 1) m_gridParts[1][i][row] = -1;
            }
        }
        m_partColumn = m_newPart.m_part.m_column;
        m_partRow = m_newPart.m_part.m_row;
        m_partCells.m_x = m_newPart.m_part.m_cells.m_x;
        m_partCells.m_y = m_newPart.m_part.m_cells.m_y;
        playUndoButton(redo);
        selectPartCell(m_newPart.m_part, halfColumns, halfRows);
    } else {
        m_curPartSize = m_newPart.m_part.unk04;
        m_partColumn = m_newPart.m_part.m_column;
        m_partRow = m_newPart.m_part.m_row;
        m_partCells.m_x = m_newPart.m_part.m_cells.m_x;
        m_partCells.m_y = m_newPart.m_part.m_cells.m_y;
        m_curPartIndex = m_newPart.m_part.unk0C;
        m_curPartVariant = m_newPart.m_part.unk08;
        setPartsGrid(unkC4758->getDataId(m_newPart.m_part.unk00));
        selectPartCell(m_newPart.m_part, halfColumns, halfRows);
        playUndoButton(redo);
    }
    column = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
    row = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
    setScaleGrid(1);
    if (m_previousState == 4) {
        const char* names[3] = {"syou", "chu", "dai"};
        Vec3f scale;
        m_grid->getAnimScale(&scale, names[m_stageSize]);
        Vec3f translation;
        Vec3f position;
        position.m_x = 4.0f * (float)((int)column + 1);
        position.m_y = 4.0f * (float)((int)row - 1);
        position.m_z = 0.0f;
        Vec3fScale(&position, &position, scale.m_x);
        translation = m_grid->m_trans;
        Vec3fAdd(&position, &position, &translation);
        MuObject* cursor = m_gridCursor;
        cursor->setTrans(&position);
        if (cursor->m_scnMdl->m_parent == NULL) {
            reinterpret_cast<nw4r::g3d::ScnMdlExpand*>(m_infoModel)->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(cursor->m_scnMdl), "pos07");
        }
        if (setPartsPut(column + halfColumns, halfRows - row)) {
            if (unkBC298 != 0) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
            m_gridPartFrame->setFrameVisible(0.0f);
        }
    }
}

// Undoes or redoes the last change of the grid.
void muStageEditUI::setDoAction() {
    if (m_undoState == 0) return;
    m_partDragging = false;
    if (m_actionKind == 0) {
        m_settingDataNum--;
        if (m_newPart.m_part.unk08 != m_oldPart.m_part.unk08) flipPart();
        Unk7DA98* from = &m_newPart.m_part;
        Unk7DA98* to = &m_oldPart.m_part;
        if (m_undoState != 1) {
            Unk7DA98* temp = to;
            to = from;
            from = temp;
        }
        m_curPartSize = from->unk04;
        while (m_curPartSize != to->unk04) changeSizeSelParts(to->unk00, 0);
        muStageEditDataManager::Data* toData = unkC4758->getDataId(to->unk00);
        muStageEditDataManager::Data* fromData = unkC4758->getDataId(from->unk00);
        m_totalCost += toData->getCost(to->unk04) - fromData->getCost(from->unk04);
        setTotalCostBar(0, 0);
        Vec3f position = m_undoState == 1 ? m_oldPart.m_pos : m_newPart.m_pos;
        int next = 1;
        if (m_undoState == 1) next = 2;
        m_undoState = next;
        unkBC2A8[m_settingDataNum]->setTrans(&position);
        m_settingDataNum++;
    } else if ((m_undoState == 1 && m_actionKind == 1) || (m_undoState == 2 && m_actionKind == 2)) {
        m_settingDataNum--;
        muStageEditDataManager::Data* data = unkC4758->getDataId(m_newPart.m_part.unk00);
        if (data->m_category <= muStageEditDataManager::Category_Fix) unk100--;
        deletePartModel();
        int next = 1;
        if (m_undoState == 1) next = 2;
        m_undoState = next;
        m_totalCost -= data->getCost(m_newPart.m_part.unk04);
    } else {
        unkBC2A8[m_settingDataNum] = MuObject::create(&m_partModels[m_newPart.m_part.unk08][m_newPart.m_part.unk0C], 0x11, &m_partTextures, 0, Heaps::MenuInstance);
        const char* names[3] = {"syou", "chu", "dai"};
        m_gridGroup->PushBack(reinterpret_cast<nw4r::g3d::ScnObj*>(unkBC2A8[m_settingDataNum]->m_scnMdl), names[m_stageSize]);
        setPartsModel(unkC4758->getDataId(m_newPart.m_part.unk00), m_newPart.m_part.unk04);
        unkBC2A8[m_settingDataNum]->setTrans(&m_newPart.m_pos);
        int next = 1;
        if (m_undoState == 1) next = 2;
        m_undoState = next;
        m_settingDataNum++;
        if (unkC4758->getDataId(m_newPart.m_part.unk00)->m_category <= muStageEditDataManager::Category_Fix) unk100++;
    }
    if (m_previousState == 1) setTotalCostBar(1, 0);
    else setTotalCostBar(0, 0);
}

// Finds a place to stand for each of the four fighters of a test: the highest floor with a free cell above it, in the
// column closest to the usual one.
Vec2f* muStageEditUI::getCharaAppearPos() {
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int wanted[4] = {-4, -1, 2, 5};
    for (u32 i = 0; i < 4; i++) wanted[i] += halfColumns;
    int floors[18];
    for (u32 i = 0; i < 18; i++) floors[i] = -2;
    for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; column++) {
        int lastFree = -1;
        for (int row = 0; row < g_stageEditRows[m_stageSize]; row++) {
            s16 part = m_gridParts[1][row][column];
            if (part != -1) {
                muStageEditDataManager::Data* data = unkC4758->getDataId(unk7DA98[part].unk00);
                u32 category = data->m_category;
                u32 kind = data->m_id / 10;
                if (kind == 91 || kind == 92 || kind == 93 || kind == 99) category = muStageEditDataManager::Category_Deco;
                else if (kind == 95 || kind == 96 || kind == 97) category = muStageEditDataManager::Category_Basic;
                if (category <= muStageEditDataManager::Category_Fix) {
                    if (row - 1 == lastFree) {
                        floors[column] = row - 1;
                        break;
                    }
                } else if (category == muStageEditDataManager::Category_Deco) {
                    lastFree = row;
                }
            } else {
                lastFree = row;
            }
        }
    }
    Vec2f places[4];
    for (int i = 0; i < 4; i++) {
        bool found = false;
        int distance;
        for (int column = 0; column < halfColumns * 2; column++) {
            if (floors[column] != -2) {
                if (!found) {
                    places[i].m_x = (float)column;
                    places[i].m_y = (float)floors[column];
                    distance = abs(wanted[i] - column);
                    found = true;
                } else if (distance > abs(wanted[i] - column)) {
                    places[i].m_x = (float)column;
                    places[i].m_y = (float)floors[column];
                    distance = abs(wanted[i] - column);
                }
            }
        }
        floors[(int)places[i].m_x] = -2;
    }
    for (int i = 0; i < 4; i++) {
        m_appearPos[i].m_x = places[i].m_x - (float)halfColumns;
        m_appearPos[i].m_y = (float)halfRows - places[i].m_y;
    }
    return m_appearPos;
}

// TODO: clean up, give variables real names
namespace jj_11624 {
extern "C" {
void* getDataId__22muStageEditDataManagerFUl(void* t, u32 key);
extern s32 g_stageEditColumns[];
extern s32 g_stageEditRows[];

s32 fn_5_11624(u8* self) {
    s32 r30;
    u8* base;
    u32 r28;
    u32 r27;
    s32 r26;
    s32 r25;
    r26 = 0;
    r28 = 0;
    r30 = 0;
    while (r28 < (u32)g_stageEditColumns[*(s32*)(self + 0x7D160)]) {
        base = self + r30;
        r25 = -1;
        r27 = 0;
        while (r27 < (u32)g_stageEditRows[*(s32*)(self + 0x7D160)]) {
            s16 s = *(s16*)(base + 0x7D8A0);
            if (s != -1) {
                u32 key = reinterpret_cast<u32*>(self)[(s << 3) + 0x1F6A6];
                void* e = getDataId__22muStageEditDataManagerFUl(*(void**)(self + 0xC4758), key);
                u32 id = *(u32*)e;
                u16 v = *(u16*)((u8*)e + 0x42);
                u32 q = id / 10;
                if (q == 0x5B || q == 0x5C || q == 0x5D || q == 0x63) {
                    v = 4;
                } else if (q - 0x5F <= 2) {
                    v = 0;
                }
                if (v <= 1) {
                    if ((s32)(r27 - 1) == r25) {
                        r26++;
                        if (r26 >= 4) return 1;
                        break;
                    }
                } else if (v == 4) {
                    r25 = (s32)r27;
                }
            } else {
                r25 = (s32)r27;
            }
            base += 0x24;
            r27++;
        }
        r30 += 2;
        r28++;
    }
    return 0;
}
}
}

// The first selection when a stage is opened: the enabled part closest to the top of the palette.
void muStageEditUI::setPaletteStartPos() {
    Vec3f start(0.0f, -1.6f, 0.0f);
    float bestDistance = 3.402823466e+38f;
    u32 closest = 0;
    for (u32 i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {
            Vec3f delta;
            delta = m_palettePositions[i] + m_paletteTranslation;
            Vec3fSub(&delta, &delta, &start);
            float distance = getLength(delta);
            if (bestDistance > distance) {
                closest = i;
                bestDistance = distance;
            }
        }
    }
    m_paletteSelection = closest;
    setPalettCursorPos(1);
    setGridPartsCursor(1);
    setTotalCostBar(1, 0);
}

void muStageEditUI::ctrlSetup(gfPadStatus* output, int repeat) {
    u32 buttons = 0;
    for (int i = 0; i < 8; ++i) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error < 0) continue;
        switch (status.m_controllerType) {
        case gfPadType::WIIMOTE:
            buttons |= status.m_buttonsPressedThisFrame2.bits | m_controller.m_stickRepeat;
            if (status.m_buttonsPressedThisFrame.bits & 0x200000) {
                output->m_buttonsPressedThisFrame.bits |= 0x400;
            } else if (status.m_buttonsPressedThisFrame.bits & 0x400000) {
                output->m_buttonsPressedThisFrame.bits |= 0x10;
                output->m_buttonsPressedThisFrame.bits &= ~0x40;
            } else if (status.m_buttonsCurrentFrame2.bits & 0x80000) {
                buttons = 0;
                if (status.m_buttonsPressedThisFrame.bits & 4) {
                    output->m_buttonsPressedThisFrame.bits |= 0x20;
                } else if (status.m_buttonsPressedThisFrame.bits & 8) {
                    output->m_buttonsPressedThisFrame.bits |= 0x40;
                }
            }
            break;
        case gfPadType::NUNCHUK:
            buttons |= m_controller.m_stickRepeat;
            if (repeat) buttons |= status.m_buttonsPressedThisFrame2.bits;
            if (status.m_buttonsPressedThisFrame.bits & 0x80000) {
                output->m_buttonsPressedThisFrame.bits |= 0x400;
            } else if (status.m_buttonsPressedThisFrame.bits & 0x20000) {
                output->m_buttonsPressedThisFrame.bits |= 0x800;
            } else if (status.m_buttonsPressedThisFrame.bits & 4) {
                output->m_buttonsPressedThisFrame.bits |= 0x20;
            } else if (status.m_buttonsPressedThisFrame.bits & 8) {
                output->m_buttonsPressedThisFrame.bits |= 0x40;
            } else if (status.m_buttonsPressedThisFrame2.bits & 0x40000) {
                m_controller.m_subRepeat = 1;
                buttons = 0;
                output->m_subStickY = output->m_stickY;
                output->m_buttonsPressedThisFrame.bits &= ~0x400;
            }
            break;
        default:
            buttons |= status.m_buttonsPressedThisFrame2.bits | m_controller.m_stickRepeat;
            break;
        }
    }
    output->m_buttonsPressedThisFrame2.bits = buttons;
}

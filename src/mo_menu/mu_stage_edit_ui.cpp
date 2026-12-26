// MATCH-ONLY: the editor inlines its native paired-single vector multiplication.
#define MT_VEC3F_MUL_INLINE
// MATCH-ONLY: the vector sums, differences and scalings colour their registers in operand order.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_SCALE_FRESH_REGS
// MATCH-ONLY: the stage browser calls muMenuController::setAButtonPushedControllerData without an object.
#define MU_MENU_CONTROLLER_STATIC_A_BUTTON
#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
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
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <st/st_data_container.h>
#include <if/if_snap_save.h>
#include <gf/gf_file_io.h>
#include <stdio.h>
#include <string.h>
#include <gm/gm_common.h>
#include <mt/mt_prng.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <nt/nt_etc_file.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <sc/sc_edit_select.h>
#include <revolution/OS/OSTime.h>
#include <stdlib.h>

// HYPOTHESIS: nw4r::g3d::ScnGroup::Construct; the menus declare it like this.
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);
// HYPOTHESIS: the RVL SDK texture-object accessor, which the GX headers do not declare.
extern "C" void* GXGetTexObjData(const _GXTexObj* texture);
extern gfKeepFrameBuffer* lbl_805A0008;

// HYPOTHESIS: descriptive table names inferred from the grid readers.
// Tables indexed by stage size, then zoom level.
u32 g_stageEditColumns[3] = { 10, 14, 18 };
u32 g_stageEditRows[3] = { 8, 11, 14 };
float g_stageEditBaseScale[3] = { 1.0f, 0.714f, 0.5555f };
float g_stageEditZoomScale[3][3] = { { 1.0f, 1.5f, 3.0f }, { 1.0f, 1.5f, 3.0f }, { 1.0f, 1.3f, 1.95f } };
u8 g_stageEditMaxZoom[3] = { 0, 1, 2 };

// HYPOTHESIS: tables that several functions copy; the original reaches them through inline functions whose names are not known.
struct Unk508 {
    const char* unk0[3];
};
extern Unk508 lbl_5_data_508;
struct Unk528 {
    struct {
        int m_index;
        u8 m_type;
    } unk0[8];
};
extern Unk528 lbl_5_data_528;

// Makes the editor for a stage: the part tables, the files, the name, the music and the parts that are on it.
muStageEditUI::muStageEditUI(gfArchive* archive, muStageEditUIParam* param, Unk110* parts)
    : gfTask("muStageEditUI", Category_Info, 0xE, 6, true), m_state(0), m_exitRequest(1), unk48(0), unkF4(false), unk100(0),
      unk104(param->unk04), unk7D15C(param->unk08), m_stageSize(param->unk00), m_paletteCategory(3), unk7D168(Mirror_Off),
      unk7D16C(0), m_paletteSelection(0), m_paletteScrolling(false), m_gridScaling(false), m_gridPanning(false),
      m_zoomLevel(0), m_totalCost(0), unkC4588(Action_None), m_partDragging(false), unkC4644(4), unkC46F4(false),
      unkC4748(NULL), unkC4750(NULL), unkC475C(archive) {
    unk2C_b1 = false;
    u32 i;
    for (i = 0; i < 4; ++i) m_scrollState[i] = 0;
    for (i = 0; i < 74; ++i) unk7D554[i] = NULL;
    for (i = 0; i < 5; ++i) unk7D67C[i] = NULL;
    unk7D690 = nw4r::g3d::ResFile();
    unk7D694 = nw4r::g3d::ResFile();
    m_cameraResFile = nw4r::g3d::ResFile();
    unk7D6A0 = nw4r::g3d::ResFile();
    unk7D6A4 = nw4r::g3d::ResFile();
    unk7D698 = nw4r::g3d::ResFile();
    for (i = 0; i < 9; ++i) unkC4760[i] = false;
    unkC4758 = new (Heaps::MenuInstance) muStageEditDataManager(param->unk04, 1);
    unkC4788 = new (static_cast<Heaps::HeapType>(0x2B)) gfArchive;
    fn_5_924();
    fn_800B96E8(&m_controller, 0xF0);
    for (int row = 0; row < 14; ++row) {
        for (int column = 0; column < 18; ++column) {
            unk7D6A8[row][column] = -1;
            unk7D8A0[row][column] = -1;
            unkC3FA8[row][column] = NULL;
        }
    }
    for (i = 0; i < 8000; ++i) unkBC2A8[i] = NULL;
    memset(m_name, 0, sizeof(m_name));
    if (param->unk10 != NULL) memcpy(m_name, param->unk10, sizeof(m_name));
    memset(m_comment, 0, sizeof(m_comment));
    if (param->unk14 != NULL) memcpy(m_comment, param->unk14, sizeof(m_comment));
    if (param->unk18 == 0) {
        u32 series[3] = { 2, 2, 2 };
        u32 titles[3] = { 0, 0, 0 };
        unkC463C = series[param->unk04];
        unkC4640 = titles[param->unk04];
        m_bgm = lbl_805A01D8->getSeriesTitleData(unkC463C, unkC4640);
    } else {
        sndBgmRateSystem* rates = lbl_805A01D8;
        m_bgm = rates->getBgmTitleDataPlayId(param->unk18);
        if (!rates->getSeriesAndId(param->unk18, &unkC463C, &unkC4640)) {
            unkC463C = rates->getSeriesId(m_bgm->m_series);
            unkC4640 = rates->getSeriesTitleCount(unkC463C);
        }
    }
    m_settingDataNum = param->unk0C;
    memcpy(unk110, parts, m_settingDataNum * sizeof(Unk110));
    m_gridTranslation.m_x = m_gridTranslation.m_y = m_gridTranslation.m_z = 0.0f;
    m_gridCell = (g_stageEditRows[m_stageSize] >> 1) * g_stageEditColumns[m_stageSize] + (g_stageEditColumns[m_stageSize] >> 1);
    unkC4500 = 3;
    unkC4750 = new (Heaps::MenuInstance) nteFileDataStage(static_cast<Heaps::HeapType>(0x2B));
}

// Asks for the files of the editor: the look of the stage and the shape of the screen pick the background.
void muStageEditUI::fn_5_924() {
    switch (unk104) {
    case 0:
        if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_NatureWide.brres", static_cast<HeapType>(0x2B), 0, 0);
        } else {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_Nature.brres", static_cast<HeapType>(0x2B), 0, 0);
        }
        break;
    case 1:
        if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_FactoryWide.brres", static_cast<HeapType>(0x2B), 0, 0);
        } else {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_Factory.brres", static_cast<HeapType>(0x2B), 0, 0);
        }
        break;
    case 2:
        if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_RemainsWide.brres", static_cast<HeapType>(0x2B), 0, 0);
        } else {
            unkC476C[0].readRequest("/menu/defaultcamera/StgStageEdit_Remains.brres", static_cast<HeapType>(0x2B), 0, 0);
        }
        break;
    }
    unkC476C[1].readRequest("/menu/cmnwindow/wifi_notice_wnd.brres", static_cast<HeapType>(0x2B), 0, 0);
    unkC476C[4].readRequest("/menu/common/name_entry.brres", static_cast<HeapType>(0x2B), 0, 0);
    unkC476C[2].readRequest("/info/snap_save.brres", static_cast<HeapType>(0x2B), 0, 0);
    unkC476C[3].readRequest("/menu/msg/wifi_common.msbin", static_cast<HeapType>(0x2B), 0, 0);
    unkC476C[5].readRequest("/menu/msg/sound.msbin", static_cast<HeapType>(0x2B), 0, 0);
    unkC476C[6].readRequest("/menu/msg/snd_title.msbin", static_cast<HeapType>(0x2B), 0, 0);
    unkC4788->readFileRequest("/menu/collection/StageEdit.pac", static_cast<HeapType>(0x2B), 0, false, static_cast<HeapType>(0xFF));
    unk10C = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0x69), 1, true);
}

void muStageEditUI::processAnim() {
    float limit = 80.0f; // MATCH-ONLY: nothing reads it; the original keeps the constant between those of the constructor and of this function
    int state = m_state;
    gfPadStatus status;
    if (state != 0 && state != 0x19) {
        gfPadStatus menuStatus;
        Unk528 models = lbl_5_data_528;
        g_gfPadSystem->getSysPadStatus(gmGetMenuDecisionPad(), &menuStatus);
        for (u32 i = 0; i < 8; ++i) {
            MuObject* object = unk7D554[models.unk0[i].m_index];
            if (object == NULL) break;
            u8 type = models.unk0[i].m_type;
            float frame;
            if (menuStatus.m_error) {
                frame = -1.0f;
            } else {
                switch (menuStatus.m_controllerType) {
                case gfPadType::GCC: frame = 0.0f; break;
                case gfPadType::WII_CLASSIC: frame = 4.0f; break;
                case gfPadType::WIIMOTE: frame = 2.0f; break;
                case gfPadType::NUNCHUK: frame = 1.0f; break;
                default: frame = 0.0f; break;
                }
            }
            if (frame >= 0.0f) object->setFrameFlg(frame, type);
        }
    }
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    fn_800B9984(&m_controller);
    ctrlSetup(&status, 0);
    int done = 0;
    if (m_state != 0 && m_state < 13) {
        if (m_state != 3) {
            u32 pressed = status.m_buttonsPressedThisFrame.bits;
            if (pressed & gfPadButtons::R) {
                if (m_zoomLevel < g_stageEditMaxZoom[m_stageSize]) {
                    g_sndSystem->playSE((SndID)0x1D94, -1, 0, 0, -1);
                    m_zoomLevel++;
                    setScaleGrid(1);
                    done = 1;
                }
            } else if (pressed & gfPadButtons::L) {
                if (m_zoomLevel != 0) {
                    g_sndSystem->playSE((SndID)0x1D95, -1, 0, 0, -1);
                    m_zoomLevel--;
                    setScaleGrid(1);
                    done = 1;
                }
            }
        }
        if (m_gridScaling || m_gridPanning) {
            calcMoveGrid(0);
            done = 0;
            if (m_state != 6 && m_state != 7) done = 1;
        }
        if (m_state != 3 && ((m_controller.m_subRepeat & 1) || (m_controller.m_subRepeat & 2))) {
            g_sndSystem->playSE((SndID)0x1D97, -1, 0, 0, -1);
            if (m_state == 6 || m_state == 7 || m_state == 11 || m_state == 12) {
                {
                    Vec3f position;
                    Vec3f scale;
                    position = unkBC2A8[m_settingDataNum]->m_trans;
                    scale = unkBC2A8[m_settingDataNum]->getObjScale();
                    m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                    delete unkBC2A8[m_settingDataNum];
                    unkBC2A8[m_settingDataNum] = NULL;
                    unkBC29C = unkC4758->getDataId(unkBC29C)->unk30;
                    unkBC2A0 = !unkBC2A0;
                    unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                    Unk508 names = lbl_5_data_508;
                    m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names.unk0[m_stageSize]);
                    unkBC2A8[m_settingDataNum]->setTrans(&position);
                    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
                }
            } else {
                unk7D168 = static_cast<MirrorState>(unk7D168 == Mirror_Off);
                bool picking = m_state == 1;
                m_paletteSelection = 0;
                m_paletteGroup->Clear();
                setMdlData();
                setPalettCursorPos(1);
                if (picking) {
                    m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
                    setGridPartsCursor(0);
                }
            }
            done = 1;
        }
    }
    if (!done) processAnimSub();
    if (m_state == 0x13 || m_state == 0x14) {
        if (state == 5) state = 4;
        m_previousState = state;
    }
    gfSceneRoot* root = g_gfSceneRoot;
    root->layerUpdateFrame(gfSceneRoot::Layer_Chara);
    root->layerUpdateFrame(gfSceneRoot::Layer_Info);
}


// Counts the frames in which the buttons over the grid are used.
static int s_buttonFrames;

// One step of the editor (m_state).
void muStageEditUI::processAnimSub() {
    gfPadStatus status;
    char message[0x40];
    u32 allocated;
    int length;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    switch (m_state) {
    case 0:
        for (u32 i = 0; i < 7; ++i) {
            if (!unkC4760[i] && unkC476C[i].m_request != NULL) {
                if (!unkC476C[i].isReady()) return;
                unkC4760[i] = true;
            }
        }
        if (!unkC4760[7]) {
            if (!unkC4788->unk9) return;
            unkC4760[7] = true;
        }
        if (!unkC4760[8]) {
            if (!unkC4758->isLoadFinish()) return;
            unkC4760[8] = true;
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
        {
            u32 count = unkC4758->m_loaded ? unkC4758->m_categoryNum[3] : 0;
            for (u32 i = 0; i < count; ++i) {
                unkC43A0[0][i] = nw4r::g3d::ResFile(unkC475C->getData(Data_Type_Model, unkC4758->m_data[unkC4758->m_table[3][0][i]].m_id, 0xFFFE));
                nw4r::g3d::ResFile::Init(&unkC43A0[0][i]);
                unkC43A0[1][i] = nw4r::g3d::ResFile(unkC475C->getData(Data_Type_Model, unkC4758->m_data[unkC4758->m_table[3][1][i]].m_id, 0xFFFE));
                nw4r::g3d::ResFile::Init(&unkC43A0[1][i]);
            }
        }
        unkC44C0 = nw4r::g3d::ResFile(unkC475C->getData(Data_Type_Tex, unk104, 0xFFFE));
        nw4r::g3d::ResFile::Init(&unkC44C0);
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
    case 1:
        calcPalette(0);
        if (m_paletteScrolling) {
            float next = (m_paletteScrollTarget - m_paletteTranslation.m_y) / 4.0f;
            next = m_paletteTranslation.m_y + next;
            float distance = m_paletteScrollTarget - next;
            distance = __fabs(distance);
            if (distance < 0.05f) {
                m_paletteTranslation.m_y = m_paletteScrollTarget;
                m_paletteScrolling = false;
            } else {
                m_paletteTranslation.m_y = next;
            }
            unk7D554[21]->setTrans(&m_paletteTranslation);
            Vec3f bar;
            bar.m_y = -(36.5f * m_paletteViewportHeight / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "downN");
            float y = m_paletteTranslation.m_y;
            bar.m_y = -(36.5f * y / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "upN");
        }
        break;
    case 2:
        calcPalScroll();
        if (m_paletteScrolling) {
            float next = (m_paletteScrollTarget - m_paletteTranslation.m_y) / 4.0f;
            next = m_paletteTranslation.m_y + next;
            float distance = m_paletteScrollTarget - next;
            distance = __fabs(distance);
            if (distance < 0.05f) {
                m_paletteTranslation.m_y = m_paletteScrollTarget;
                m_paletteScrolling = false;
            } else {
                m_paletteTranslation.m_y = next;
            }
            unk7D554[21]->setTrans(&m_paletteTranslation);
            Vec3f bar;
            bar.m_y = -(36.5f * m_paletteViewportHeight / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "downN");
            float y = m_paletteTranslation.m_y;
            bar.m_y = -(36.5f * y / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "upN");
        }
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
    case 8: {
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        if ((pressed & gfPadButtons::A) || (pressed & gfPadButtons::B)) {
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            if (unkF4) {
                m_state = 21;
                memset(message, 0, sizeof(message));
                const char* text = unkC4648->getMsgData(0, &length);
                memcpy(message, text, length);
                unkFC = fn_801AB6CC(gfHeapManager::getMEMAllocator(static_cast<HeapType>(0x2B)), &allocated, 1);
                g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(unkFC));
                unkF8 = fn_800BF048(1, message, length + 1, &unk7D6A0, unkFC, 0x1A, 0, 0x2A, 0x2B, 0, 0, 0xF0);
                unkF8->setYesButtonLabel(unkC4648->getBinary(), 1);
                unkF8->setNoButtonLabel(unkC4648->getBinary(), 2);
            } else {
                m_state = 23;
            }
        } else {
            u32 repeated = status.m_buttonsPressedThisFrame2.bits;
            if (repeated & gfPadButtons::DDown) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                unk7D554[10]->changeAnimN(0, 0x11, false, false);
                m_state = 9;
                unk7D554[19]->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
            } else if (repeated & gfPadButtons::DRight) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                setGridCursor();
                for (u32 i = 0; i < 4; ++i) setGridScroll(i, 0);
                m_state = 4;
            } else if (pressed & gfPadButtons::Y) {
                if (unkC4500 != 3) {
                    m_state = 19;
                } else {
                    g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
                }
            } else if (pressed & gfPadButtons::Z) {
                g_sndSystem->playSE((SndID)0x1D98, -1, 0, 0, -1);
                m_paletteCategory = (m_paletteCategory + 1) % 4;
                unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, true, false);
                m_paletteSelection = 0;
                m_paletteGroup->Clear();
                setMdlData();
                setPalettCursorPos(1);
            } else if (pressed & gfPadButtons::Start) {
                unk7D554[10]->changeAnimN(0, 0x11, false, false);
                g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
                m_state = 10;
                unk7D554[11]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 1;
            }
        }
        break;
    }
    case 21:
        if (unkF8->m_step == 2) {
            if (unkF8->m_selected) {
                m_exitRequest = 5;
                m_state = 25;
                g_gfApplication->unkD0.startKeepScreen();
                {
                    g_gfSceneRoot->unk38C[8].unk4->Remove(unkFC);
                    unkFC->Destroy();
                    unkFC = NULL;
                    unkF8->exit();
                    unkF8 = NULL;
                }
            }
        } else if (unkF8->m_step == 3) {
            m_state = 8;
            {
                g_gfSceneRoot->unk38C[8].unk4->Remove(unkFC);
                unkFC->Destroy();
                unkFC = NULL;
                unkF8->exit();
                unkF8 = NULL;
            }
        }
        break;
    case 22:
        if (unkF8->m_step == 3) {
            m_state = 10;
            {
                g_gfSceneRoot->unk38C[8].unk4->Remove(unkFC);
                unkFC->Destroy();
                unkFC = NULL;
                unkF8->exit();
                unkF8 = NULL;
            }
        }
        break;
    case 9: {
        if (unk7D554[19]->isNodeAnimFinished()) {
            unk7D554[19]->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
        }
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        u32 repeated;
        if ((pressed & gfPadButtons::A) || (pressed & gfPadButtons::Z)) {
            g_sndSystem->playSE((SndID)0x1D98, -1, 0, 0, -1);
            m_paletteCategory = (m_paletteCategory + 1) % 4;
            unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, true, false);
            m_paletteSelection = 0;
            m_paletteGroup->Clear();
            setMdlData();
            setPalettCursorPos(1);
        } else if ((pressed & gfPadButtons::B) || ((repeated = status.m_buttonsPressedThisFrame2.bits) & gfPadButtons::DLeft)) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, false, false);
            unk7D554[19]->setFrameFlg(9.0f, 0x13);
            unk7D554[10]->changeAnimN(1, 0x11, true, false);
            m_state = 8;
        } else if (repeated & gfPadButtons::DDown) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, false, false);
            unk7D554[19]->setFrameFlg(9.0f, 0x13);
            m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
            setPaletteStartPos();
            setGridPartsCursor(1);
            m_state = 1;
        } else if (repeated & gfPadButtons::DRight) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            setGridCursor();
            setGridScroll(0, 0);
            m_state = 4;
        } else if (pressed & gfPadButtons::Start) {
            unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, false, false);
            unk7D554[19]->setFrameFlg(9.0f, 0x13);
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            m_state = 10;
            unk7D554[11]->changeAnimN(1, 0x11, true, false);
            m_hoverButton = 1;
        }
        if (m_paletteScrolling) {
            float next = (m_paletteScrollTarget - m_paletteTranslation.m_y) / 4.0f;
            next = m_paletteTranslation.m_y + next;
            float distance = m_paletteScrollTarget - next;
            distance = __fabs(distance);
            if (distance < 0.05f) {
                m_paletteTranslation.m_y = m_paletteScrollTarget;
                m_paletteScrolling = false;
            } else {
                m_paletteTranslation.m_y = next;
            }
            unk7D554[21]->setTrans(&m_paletteTranslation);
            Vec3f bar;
            bar.m_y = -(36.5f * m_paletteViewportHeight / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "downN");
            float y = m_paletteTranslation.m_y;
            bar.m_y = -(36.5f * y / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "upN");
        }
        break;
    }
    case 10:
        calcButton();
        if (m_paletteScrolling) {
            float next = (m_paletteScrollTarget - m_paletteTranslation.m_y) / 4.0f;
            next = m_paletteTranslation.m_y + next;
            float distance = m_paletteScrollTarget - next;
            distance = __fabs(distance);
            if (distance < 0.05f) {
                m_paletteTranslation.m_y = m_paletteScrollTarget;
                m_paletteScrolling = false;
            } else {
                m_paletteTranslation.m_y = next;
            }
            unk7D554[21]->setTrans(&m_paletteTranslation);
            Vec3f bar;
            bar.m_y = -(36.5f * m_paletteViewportHeight / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "downN");
            float y = m_paletteTranslation.m_y;
            bar.m_y = -(36.5f * y / m_paletteScrollLimit);
            bar.m_x = 0.0f;
            bar.m_z = 0.0f;
            m_paletteCursorVisible->setPos(&bar, "upN");
        }
        s_buttonFrames++;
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
        int result = unkC4748->getState();
        if (result != 1 && result != 2) break;
{
            g_gfSceneRoot->unk38C[8].unk4->Remove(unkC474C);
            unkC4748->exit();
            unkC4748 = NULL;
            m_state = result == 1 ? 17 : 13;
        }
        break;
    }
    case 17:
        unkF4 = false;
        unkF8 = fn_800BEEB8(1, unkC4648->getBinary(), 5, &unk7D6A0, g_gfSceneRoot->unk38C[8].unk4, 0x1A, 0, 0x2A, 0x2B, 0, 0, 0xF0);
        unkF8->m_unk120 = 1;
        m_state = 18;
        break;
    case 18:
        if (unkF8->m_step == 3) {
            u8 selected = unkF8->m_selected;
            unkF8->exit();
            unkF8 = NULL;
            g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
            if (selected) {
                m_state = 13;
            } else {
                m_state = 23;
                if (unkC46F4) {
                    g_sndSystem->stopBGM(0);
                    unkC46F4 = false;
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
        unk48 = 30;
        m_state = 24;
        break;
    case 24:
        unk48--;
        if (unk48 == 0) {
            m_exitRequest = 5;
            m_state = 25;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    case 25:
        break;
    }
}

// The scene layers are emptied and everything that the editor made or loaded is given back.
muStageEditUI::~muStageEditUI() {
    g_gfSceneRoot->unk38C[8].unk4->Clear();
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, false);
    g_gfSceneRoot->unk38C[2].unk4->Clear();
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

// Makes the models of the editor, puts them into their groups and lays the parts of the stage on the grid.
void muStageEditUI::initMdlData() {
    float frame;
    u32 i;
    u32 row;
    u32 column;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    const char* names[3] = { "syou", "chu", "dai" };
    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    u32 ids[23] = { 0, 12, 30, 33, 34, 40, 41, 42, 43, 10, 11, 26, 13, 14, 15, 16, 17, 19, 18, 20, 21, 24, 34 };
    int priorities[23] = { 18, 22, 17, 22, 22, 23, 23, 23, 23, 21, 26, 21, 21, 21, 21, 21, 19, 24, 25, 19, 20, 19, 26 };
    char name[0x40];
    for (i = 0; i < 23; ++i) {
        if (ids[i] == 30) ids[i] += m_stageSize;
        sprintf(name, "MenStgedit%04d_TopN", ids[i]);
        unk7D554[i] = MuObject::create(&unk7D690, name, priorities[i], NULL, Heaps::MenuInstance);
    }
    for (i = 0; i < 36; ++i) unk7D554[23 + i] = MuObject::create(&unk7D690, "MenStgedit0022_TopN", 0x15, NULL, Heaps::MenuInstance);
    for (i = 0; i < 3; ++i) unk7D554[59 + i] = MuObject::create(&unk7D690, "MenStgedit0025_TopN", 0x15, NULL, Heaps::MenuInstance);
    m_paletteCursorVisible = MuObject::create(&unk7D690, "MenStgedit0023_TopN", 0x15, NULL, Heaps::MenuInstance);
    for (row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
        for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
            unkC3FA8[row][column] = MuObject::create(&unk7D690, "MenStgedit0035_TopN", 0x12, NULL, Heaps::MenuInstance);
        }
    }
    switch (unk104) {
    case 0: m_testModel = MuObject::create(&unk7D690, "NATURE_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance); break;
    case 1: m_testModel = MuObject::create(&unk7D690, "FACTORY_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance); break;
    case 2: m_testModel = MuObject::create(&unk7D690, "REMAINS_BACKGROUND_UI", 0x10, NULL, Heaps::MenuInstance); break;
    }
    unk7D554[64] = MuObject::create(&unk7D694, "MenStgeditSave0000_TopN", 0x12, NULL, Heaps::MenuInstance);
    unk7D554[65] = MuObject::create(&unk7D694, "MenStgeditSave0001_TopN", 0x1A, NULL, Heaps::MenuInstance);
    unk7D554[66] = MuObject::create(&unk7D694, "MenStgeditSave0002_TopN", 0x1A, NULL, Heaps::MenuInstance);
    unk7D554[66]->changeAnimN(0, 0x10, true, false);
    unk7D554[66]->changeAnimN(1, 1, false, false);
    unk7D554[67] = MuObject::create(&unk7D6A4, "MenSelchrWbase", 0x1b, NULL, Heaps::MenuInstance);
    unk7D554[68] = MuObject::create(&unk7D6A4, "MenSelchrWhiragana", 0x1c, NULL, Heaps::MenuInstance);
    unk7D554[69] = MuObject::create(&unk7D6A4, "MenSelchrWkatakana", 0x1c, NULL, Heaps::MenuInstance);
    unk7D554[70] = MuObject::create(&unk7D6A4, "MenSelchrWalphabet", 0x1c, NULL, Heaps::MenuInstance);
    unk7D554[72] = MuObject::create(&unk7D6A4, "MenSelchrWeurope", 0x1c, NULL, Heaps::MenuInstance);
    unk7D554[71] = MuObject::create(&unk7D6A4, "MenSelchrWnumber", 0x1c, NULL, Heaps::MenuInstance);
    unk7D554[73] = MuObject::create(&unk7D6A4, "MenSelchrWcursor", 0x1d, NULL, Heaps::MenuInstance);
    for (i = 67; i < 73; ++i) unk7D554[i]->setUpdateRateFlg(0.0f, 0x12);
    unk7D554[73]->setUpdateRateFlg(0.0f, 3);
    unk7D554[67]->setFrameVisible(1.0f);
    unk7D554[73]->setFrameVisible(1.0f);
    u32 size;
    nw4r::g3d::ResAnmScn anm;
    anm = m_cameraResFile.GetResAnmScn(0);
    anm.Bind(anm);
    g_gfSceneRoot->setUseCameraAnim(true);
    g_gfSceneRoot->setResAnmScn(&anm, 0x2A);
    g_gfSceneRoot->setInfoCamResAnm(&anm);
    int sizes[5] = { 16, 1, 39, 0, 10 };
    sizes[3] = g_stageEditRows[m_stageSize] * g_stageEditColumns[m_stageSize] + 8001;
    int bases[5] = { 0, 19, 21, 2, 64 };
    for (i = 0; i < 5; ++i) m_groups[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, sizes[i], unk7D554[bases[i]]->m_scnMdl);
    unkC474C = fn_801AB6CC(allocator, &size, 8);
    int objects[11] = { 1, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 };
    int places[11] = { 2, 0, 1, 0, 9, 3, 3, 4, 4, 5, 5 };
    char place[0x20];
    for (i = 0; i < 11; ++i) {
        sprintf(place, "pos%02d", places[i]);
        m_groups[0]->PushBack(unk7D554[objects[i]]->m_scnMdl, place);
    }
    m_groups[0]->PushBack(m_groups[1], "pos06");
    m_groups[0]->PushBack(unk7D554[20]->m_scnMdl, "pos06");
    m_groups[0]->PushBack(m_paletteGroup, "pos06");
    Vec3f position;
    for (row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
        for (column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
            m_gridGroup->PushBack(unkC3FA8[row][column]->m_scnMdl, names[m_stageSize]);
            unkC3FA8[row][column]->changeAnimN(0, 2, false, false);
            position.m_x = 2.0f + 4.0f * (int)(column - halfColumns);
            position.m_y = 4.0f * (int)(halfRows - row) - 2.0f;
            position.m_z = 0.0f;
            unkC3FA8[row][column]->setTrans(&position);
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
    m_groups[4]->PushBack(unk7D554[65]->m_scnMdl, "pos00");
    gfSceneRoot* root = g_gfSceneRoot;
    root->add(gfSceneRoot::Layer_Chara, m_testModel->m_scnMdl);
    root->add(gfSceneRoot::Layer_Chara, unk7D67C[3]);
    root->add((gfSceneRoot::LayerType)8, unk7D67C[0]);
    for (i = 0; i < 4; ++i) root->add((gfSceneRoot::LayerType)8, unk7D554[5 + i]->m_scnMdl);
    root->setClearDepthBufferState((gfSceneRoot::LayerType)8, true);
    unk7D554[0]->changeAnimN(0, 0x11, true, false);
    unk7D554[1]->changeAnimN(0, 0x16, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[1]->setFrameTex(frame);
    unk7D554[3]->changeAnimN(3, 0x12, true, false);
    unkBC298 = 3;
    unk7D554[4]->changeAnimN(0, 0x11, true, false);
    for (i = 0; i < 36; ++i) unk7D554[23 + i]->changeAnimN(0, 2, false, false);
    for (i = 0; i < 4; ++i) unk7D554[5 + i]->changeAnimN(0, 0x13, false, false);
    unk7D554[9]->changeAnimN(2, 4, false, false);
    unk7D554[10]->changeAnimN(2, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[10]->setFrameTex(frame);
    unk7D554[12]->changeAnimN(4, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[12]->setFrameTex(frame);
    unk7D554[12]->changeAnimN(0, 0x11, false, false);
    unk7D554[13]->changeAnimN(4, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[13]->setFrameTex(frame);
    unk7D554[13]->changeAnimN(0, 0x11, false, false);
    unk7D554[14]->changeAnimN(4, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[14]->setFrameTex(frame);
    unk7D554[14]->changeAnimN(3, 0x11, false, false);
    unk7D554[15]->changeAnimN(4, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[15]->setFrameTex(frame);
    unk7D554[16]->changeAnimN(4, 2, false, false);
    unk7D554[11]->changeAnimN(2, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[11]->setFrameTex(frame);
    unk7D554[17]->changeAnimN(0, 0x10, true, false);
    unk7D554[18]->changeAnimN(0, 0x10, true, false);
    unk7D554[18]->changeAnimN(0, 2, false, false);
    unk7D554[19]->changeAnimN(0, 4, false, false);
    switch (unk7D15C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[19]->setFrameTex(frame);
    unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, false, false);
    unk7D554[19]->setFrameFlg(9.0f, 0x13);
    unk7D554[22]->changeAnimN(0, 0x11, true, false);
    unk7D554[62]->changeAnimN(0, 2, false, false);
    unk7D554[62]->changeAnimN(0, 0x10, true, false);
    for (i = 0; i < 3; ++i) {
        unk7D554[59 + i]->changeAnimN(0, 2, false, false);
        unk7D554[59 + i]->setFrameVisible(i);
    }
    m_paletteTranslation.m_x = m_paletteTranslation.m_y = m_paletteTranslation.m_z = 0.0f;
    Vec3f left;
    Vec3f right;
    unk7D554[21]->getPos(&left, "colL");
    unk7D554[21]->getPos(&right, "colR");
    m_paletteViewportWidth = (22.0f + left.m_x) / 2.0f;
    m_paletteViewportHeight = right.m_y - left.m_y;
    unkC4648 = MuMsg::create(5, Heaps::MenuInstance, 0x2B);
    unkC4648->allocMsgBuf(0x100, 3);
    unkC4648->setMsgData(unkC4788->getData(Data_Type_Misc, 0, 0xFFFE));
    for (int i = 0; i < 3; ++i) {
        unkC4648->attachScnMdlSimple(i, m_thumbnail->m_sceneModel, i + 2, 0.0625f);
        unkC4648->setFontWidthModeAuto(i);
        unkC4648->setEdgeEnable(i, false);
    }
    unkC4648->setFontColor(0, 0, 0, 0, 0xFF);
    unkC4648->setAlignMode(0, (MuMsg::AlignMode)1);
    unkC4648->setFontColor(1, 0, 0, 0, 0xFF);
    unkC4648->setAlignMode(1, (MuMsg::AlignMode)1);
    unkC4648->setFontColor(2, 0xFF, 0xFF, 0xFF, 0xFF);
    unkC4648->setAlignMode(2, (MuMsg::AlignMode)0);
    unkC464C = MuMsg::create(2, Heaps::MenuInstance, 0x2B);
    unkC464C->allocMsgBuf(0x80, 2);
    for (int i = 0; i < 2; ++i) {
        unkC464C->attachScnMdlSimple(i, m_thumbnail->m_sceneModel, i, 0.0625f);
        unkC464C->setFontType(i, 1);
        unkC464C->setFontWidthModeFixed(i, 31.0f);
        unkC464C->setEdgeEnable(i, false);
        unkC464C->setFontColor(i, 0, 0, 0, 0xFF);
        unkC464C->setAlignMode(i, (MuMsg::AlignMode)1);
    }
    setMdlData();
    m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
    setGridPartsCursor(1);
    muStageEditDataManager::Data* data;
    for (i = 0; i < m_settingDataNum; ++i) {
        unk7DA98[i].unk00 = unk110[i].unk00;
        unk7DA98[i].unk04 = unk110[i].unk04;
        unk7DA98[i].unk08 = unk110[i].unk08;
        unk7DA98[i].unk10.m_x = unk110[i].unk10 - (int)halfColumns;
        unk7DA98[i].unk10.m_y = (int)halfRows - unk110[i].unk14;
        unk7DA98[i].unk18.m_x = unk110[i].unk18;
        unk7DA98[i].unk18.m_y = unk110[i].unk1C;
        u32 count = unkC4758->m_loaded ? unkC4758->m_categoryNum[3] : 0;
        for (u32 j = 0; j < count; ++j) {
            data = &unkC4758->m_data[unkC4758->m_table[3][unk7DA98[i].unk08][j]];
            if (data->m_id == unk7DA98[i].unk00) {
                unk7DA98[i].unk0C = j;
                break;
            }
        }
        u16 cost = 0;
        switch (unk7DA98[i].unk04) {
        case 0: cost = data->m_cost[0]; break;
        case 1: cost = data->m_cost[1]; break;
        case 2: cost = data->m_cost[2]; break;
        }
        m_totalCost += cost;
        unkBC2A8[i] = MuObject::create(&unkC43A0[unk7DA98[i].unk08][unk7DA98[i].unk0C], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
        const char* sizeNames[3] = { "syou", "chu", "dai" };
        m_gridGroup->PushBack(unkBC2A8[i]->m_scnMdl, sizeNames[m_stageSize]);
        unkBC2A8[i]->setTrans(&unk110[i].unk20);
        Vec3f scale = unk110[i].unk2C * 0.2f;
        unkBC2A8[i]->setObjScale(&scale);
        u32 first = (float)(int)halfColumns + unk7DA98[i].unk10.m_x - (float)(int)(unk7DA98[i].unk18.m_x / 2.0f);
        u32 top = (float)(int)halfRows - (unk7DA98[i].unk10.m_y + (float)(int)(unk7DA98[i].unk18.m_y / 2.0f));
        int width = unk7DA98[i].unk18.m_x;
        int height = unk7DA98[i].unk18.m_y;
        for (int row = 0; row < height; ++row) {
            for (int column = 0; column < width; ++column) {
                unk7D6A8[top + row][first + column] = i;
            }
        }
        Vec2f cells(unk7DA98[i].unk18);
        switch (data->unk2B) {
        case 1:
            top++;
            first++;
            cells.m_x -= 2.0f;
            cells.m_y -= 2.0f;
            break;
        case 2:
            top++;
            first++;
            cells.m_x -= 2.0f;
            cells.m_y -= 1.0f;
            break;
        case 3:
            top++;
            cells.m_y -= 2.0f;
            break;
        case 4:
            first++;
            cells.m_x -= 2.0f;
            break;
        case 5:
            top++;
            cells.m_y -= 1.0f;
            break;
        }
        width = cells.m_x;
        height = cells.m_y;
        for (int row = 0; row < height; ++row) {
            for (int column = 0; column < width; ++column) {
                unk7D8A0[top + row][first + column] = i;
            }
        }
    }
    setTotalCostBar(1, 0);
}

// Puts the parts of the chosen category into the palette and sizes the scroll bar.
void muStageEditUI::setMdlData() {
    float top = 0.0f;
    int category = m_paletteCategory;
    m_paletteCount = unkC4758->m_loaded ? unkC4758->m_categoryNum[category] : 0;
    if (m_paletteCategory == 3) {
        int first = 0;
        for (u32 i = 0; i < 3; ++i) {
            m_paletteGroup->PushBack(unk7D554[59 + i]->m_scnMdl, "pos00");
            Vec3f title(4.0f, top, 0.0f);
            unk7D554[59 + i]->setTrans(&title);
            top -= 2.0f;
            top = setPaletteData(i, first, top) - 2.0f;
            int number = i;
            first += unkC4758->m_loaded ? unkC4758->m_categoryNum[number] : 0;
        }
    } else {
        top = setPaletteData(m_paletteCategory, 0, 0.0f);
    }
    setPalettCursorPos(0);
    m_paletteScrollLimit = -top;
    Vec3f position;
    m_paletteCursor->getPos(&position, "underN");
    m_paletteScrollLimit = m_paletteScrollLimit - position.m_y;
    if (m_paletteScrollLimit > m_paletteViewportHeight) {
        m_groups[1]->PushBack(m_paletteCursorVisible->m_scnMdl, "pos00");
        Vec3f bar;
        float length = 36.5f * m_paletteViewportHeight;
        length = length / m_paletteScrollLimit;
        bar.m_x = 0.0f;
        bar.m_y = -length;
        bar.m_z = 0.0f;
        m_paletteCursorVisible->setPos(&bar, "downN");
        float scrolled = m_paletteTranslation.m_y;
        length = 36.5f * scrolled;
        length = length / m_paletteScrollLimit;
        bar.m_x = 0.0f;
        bar.m_y = -length;
        bar.m_z = 0.0f;
        m_paletteCursorVisible->setPos(&bar, "upN");
    } else {
        m_groups[1]->Remove(m_paletteCursorVisible->m_scnMdl);
    }
}

// Puts the parts of a category into the palette, in centred lines, from the height top; returns the height of the end.
float muStageEditUI::setPaletteData(int category, u32 first, float top) {
    Vec3f position;
    Vec3f next;
    const char* sizes[3] = { "_S", "_M", "_L" };
    float x = 0.0f;
    float bottom = x;
    float y = x;
    u32 end;
    u32 i;
    u32 line;
    end = first + (unkC4758->m_loaded ? unkC4758->m_categoryNum[category] : 0);
    line = first;
    for (i = first; i < end; ++i) {
        m_paletteEnabled[i] = false;
        bool available;
        if (i - first >= unkC4758->m_categoryNum[category]) available = false;
        else available = ((unkC4758->unk5D8[category] >> (i - first)) & 1) != 0;
        if (available) {
            muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[category][unk7D168][i - first]];
            if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38)) {
                char name[0x20];
                sprintf(name, "%s%s", data->m_name, sizes[unk7D16C]);
                MuObject* object = unk7D554[23 + i];
                object->changeMaterialTex(object->m_resMdl.GetResMat("parts_mat").ptr()->m_id, name, NULL);
                object = unk7D554[23 + i];
                object->changeMaterialTex(object->m_resMdl.GetResMat("parts_mat_1").ptr()->m_id, name, NULL);
                m_paletteEnabled[i] = true;
                nw4r::g3d::ResTex texture = unk7D690.GetResTex(name);
                float width = texture.ptr()->m_width / 10.0f;
                float height = texture.ptr()->m_height / 10.0f;
                m_paletteSizes[i].m_x = width;
                m_paletteSizes[i].m_y = height;
                m_paletteSizes[i].m_z = 1.0f;
                unk7D554[23 + i]->setObjScale(&m_paletteSizes[i]);
                m_paletteGroup->PushBack(unk7D554[23 + i]->m_scnMdl, "pos00");
                if (x + width > m_paletteViewportWidth) {
                    if (m_paletteViewportWidth > x) {
                        float half = (m_paletteViewportWidth - x) / 2.0f;
                        for (; line < i; ++line) {
                            if (m_paletteEnabled[line]) m_palettePositions[line].m_x += half;
                        }
                    }
                    y = bottom;
                    x = 0.0f;
                    line = i;
                }
                position.m_x = x;
                position.m_y = y;
                position.m_z = 0.0f;
                if (i != 0) {
                    next.m_x = position.m_x;
                    next.m_y = position.m_y - 1.0f;
                    next.m_z = position.m_z;
                    while (!isPutOn(i, &next, first)) {
                        position = next;
                        next.m_y -= 1.0f;
                    }
                }
                m_palettePositions[i] = position;
                if (bottom > y - height) bottom = y - height - 1.0f;
                x += 1.0f + width;
            }
        }
    }
    if (m_paletteViewportWidth > x) {
        float half = (m_paletteViewportWidth - x) / 2.0f;
        for (; line < i; ++line) {
            if (m_paletteEnabled[line]) m_palettePositions[line].m_x += half;
        }
    }
    for (; first < end; ++first) {
        if (m_paletteEnabled[first]) {
            m_palettePositions[first].m_x += m_paletteSizes[first].m_x / 2.0f;
            m_palettePositions[first].m_y -= m_paletteSizes[first].m_y / 2.0f - top;
            unk7D554[23 + first]->setTrans(&m_palettePositions[first]);
        }
    }
    return 1.0f + (top + bottom);
}

// Palette layout's rectangle test. The native scan skips entry zero and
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
    m_state = 13;
    m_exitRequest = 0;
    nw4r::g3d::ResFile* sceneRes = &m_cameraResFile;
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

// The cursor is on the palette: the pad moves it to the nearest part in that direction, or picks a part up.
void muStageEditUI::calcPalette(int unused) {
    u32 nearest;
    int found = 0;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    nearest = m_paletteSelection;
    float best;
    Vec2f direction;
    Vec2f delta;
    Vec2f position;
    position.m_y = m_palettePositions[m_paletteSelection].m_y;
    position.m_x = m_palettePositions[m_paletteSelection].m_x;
    u32 repeated = status.m_buttonsPressedThisFrame2.bits;
    if (repeated & gfPadButtons::DUp) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        direction.m_x = 0.0f;
        direction.m_y = 1.0f;
        position.m_x = m_palettePositions[m_paletteSelection].m_x;
        position.m_y = m_palettePositions[m_paletteSelection].m_y + m_paletteSizes[m_paletteSelection].m_y / 2.0f;
            for (u32 i = 0; i < m_paletteSelection; ++i) {
                if (m_paletteEnabled[i]) {
                    MirrorState mirror = unk7D168;
                    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][i]];
                    if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38)) {
float dx = m_palettePositions[i].m_x - position.m_x; float dy = m_palettePositions[i].m_y - position.m_y; delta.m_x = dx; delta.m_y = dy;
                        float distance = delta.length() / 2.0f;
                        delta.normalize();
                        if (!found) {
                            best = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (best >= 0.0705f) {
                                nearest = i;
                                found = 1;
                            }
                        } else {
                            float value = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (value > best) {
                                nearest = i;
                                best = value;
                            }
                        }
                    }
                }
            }
        if (!found) {
            for (u32 i = m_paletteCount - 1; i != 0; --i) {
                if (m_paletteEnabled[i]) {
                    MirrorState mirror = unk7D168;
                    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][i]];
                    if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38)) {
                        nearest = i;
                        found = 1;
                        break;
                    }
                }
            }
        }
    } else if (repeated & gfPadButtons::DRight) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        direction.m_x = 0.0f;
        direction.m_y = -1.0f;
        position.m_x = m_palettePositions[m_paletteSelection].m_x;
        position.m_y = m_palettePositions[m_paletteSelection].m_y - m_paletteSizes[m_paletteSelection].m_y / 2.0f;
            for (u32 i = m_paletteSelection + 1; i < m_paletteCount; ++i) {
                if (m_paletteEnabled[i]) {
                    MirrorState mirror = unk7D168;
                    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][i]];
                    if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38)) {
float dx = m_palettePositions[i].m_x - position.m_x; float dy = m_palettePositions[i].m_y - position.m_y; delta.m_x = dx; delta.m_y = dy;
                        float distance = delta.length() / 2.0f;
                        delta.normalize();
                        if (!found) {
                            best = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (best >= 0.0705f) {
                                nearest = i;
                                found = 1;
                            }
                        } else {
                            float value = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (value > best) {
                                nearest = i;
                                best = value;
                            }
                        }
                    }
                }
            }
        if (!found) {
            nearest = 0;
            found = 1;
        }
    } else if (repeated & gfPadButtons::DLeft) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        direction.m_x = -1.0f;
        direction.m_y = 0.0f;
        position.m_y = m_palettePositions[m_paletteSelection].m_y;
        position.m_x = m_palettePositions[m_paletteSelection].m_x - m_paletteSizes[m_paletteSelection].m_x / 2.0f;
            for (u32 i = 0; i < m_paletteCount; ++i) {
                if (m_paletteEnabled[i]) {
                    MirrorState mirror = unk7D168;
                    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][i]];
                    if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38) && i != m_paletteSelection) {
float dx = m_palettePositions[i].m_x - position.m_x; float dy = m_palettePositions[i].m_y - position.m_y; delta.m_x = dx; delta.m_y = dy;
                        float distance = delta.length() / 2.0f;
                        delta.normalize();
                        if (!found) {
                            best = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (best >= 0.0705f) {
                                nearest = i;
                                found = 1;
                            }
                        } else {
                            float value = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (value > best) {
                                nearest = i;
                                best = value;
                            }
                        }
                    }
                }
            }
        if (!found) {
            MuObject* cursor = m_paletteCursor;
            Vec3f place;
            place = cursor->m_trans;
            place += m_paletteTranslation;
            if (place.m_y >= -3.6f) {
                m_paletteGroup->Remove(cursor->m_scnMdl);
                m_gridGroup->Remove(m_gridPart->m_scnMdl);
                setTotalCostBar(0, 0);
                m_state = 9;
                unk7D554[19]->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
            } else {
                setGridCursor();
                for (u32 i = 0; i < 4; ++i) {
                    if (m_scrollState[i] != 3) setGridScroll(i, 0);
                }
                m_state = 4;
                if (unk7D6A8[m_gridCell / g_stageEditColumns[m_stageSize]][m_gridCell % g_stageEditColumns[m_stageSize]] != -1) {
                    m_gridPart->changeAnimN(0, 0x12, true, false);
                    unkBC298 = 0;
                }
            }
        }
    } else if (repeated & gfPadButtons::DDown) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        direction.m_x = 1.0f;
        direction.m_y = 0.0f;
        position.m_y = m_palettePositions[m_paletteSelection].m_y;
        position.m_x = m_palettePositions[m_paletteSelection].m_x + m_paletteSizes[m_paletteSelection].m_x / 2.0f;
            for (u32 i = 0; i < m_paletteCount; ++i) {
                if (m_paletteEnabled[i]) {
                    MirrorState mirror = unk7D168;
                    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][i]];
                    if ((unk7D16C != 1 || data->unk34) && (unk7D16C != 2 || data->unk38) && i != m_paletteSelection) {
float dx = m_palettePositions[i].m_x - position.m_x; float dy = m_palettePositions[i].m_y - position.m_y; delta.m_x = dx; delta.m_y = dy;
                        float distance = delta.length() / 2.0f;
                        delta.normalize();
                        if (!found) {
                            best = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (best >= 0.0705f) {
                                nearest = i;
                                found = 1;
                            }
                        } else {
                            float value = (delta.m_x * direction.m_x + delta.m_y * direction.m_y) / distance;
                            if (value > best) {
                                nearest = i;
                                best = value;
                            }
                        }
                    }
                }
            }
        if (!found && m_paletteScrollLimit > m_paletteViewportHeight) {
            m_state = 2;
            m_paletteGroup->Remove(m_paletteCursor->m_scnMdl);
            MuObject* cursor = m_paletteCursor;
            m_paletteAnchor = cursor->m_trans;
            m_paletteAnchor += m_paletteTranslation;
            m_paletteCursorVisible->setFrameVisible(1.0f);
        }
    } else {
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        if (pressed & gfPadButtons::B) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            m_paletteGroup->Remove(m_paletteCursor->m_scnMdl);
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            setTotalCostBar(0, 0);
            unk7D554[10]->changeAnimN(1, 0x11, true, false);
            m_state = 8;
        } else if (pressed & gfPadButtons::Z) {
            g_sndSystem->playSE((SndID)0x1D98, -1, 0, 0, -1);
            m_paletteCategory = (m_paletteCategory + 1) % 4;
            unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, true, false);
            m_paletteSelection = 0;
            m_paletteGroup->Clear();
            setMdlData();
            setPalettCursorPos(1);
            m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
            nearest = 0;
            found = 1;
        } else if (pressed & gfPadButtons::Y) {
            if (unkC4500 != 3) {
                m_state = 0x13;
                found = 1;
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (pressed & gfPadButtons::A) {
            if (setTotalCostBar(1, 0)) {
                g_sndSystem->playSE((SndID)0x1D92, -1, 0, 0, -1);
                const muStageEditUI* self = this; // MATCH-ONLY: the const view keeps the manager load out of the counting loops
                u32 number = 0;
                if (m_paletteCategory == 3) {
                    number = m_paletteSelection;
                } else {
                    for (u32 i = 0; i < self->m_paletteCategory; ++i) number += self->unkC4758->m_loaded ? self->unkC4758->m_categoryNum[i] : 0;
                    number += m_paletteSelection;
                }
                unkBC2A4 = number;
                unkBC2A0 = unk7D168;
                unkBC29C = unkC4758->m_data[unkC4758->m_table[m_paletteCategory][unk7D168][m_paletteSelection]].m_id;
                unkC44D4 = unk7D16C;
                u32 file = 0;
                if (m_paletteCategory == 3) {
                    file = m_paletteSelection;
                } else {
                    for (u32 i = 0; i < self->m_paletteCategory; ++i) file += self->unkC4758->m_loaded ? self->unkC4758->m_categoryNum[i] : 0;
                    file += m_paletteSelection;
                }
                unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unk7D168][file], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                const char* names[3] = { "syou", "chu", "dai" };
                m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names[m_stageSize]);
                setPartsModel(NULL, 3);
                unkC459C = unkBC2A8[m_settingDataNum]->getObjScale();
                unkC4590 = unkBC2A8[m_settingDataNum]->m_trans;
                unkC45A8 = true;
                unkC45A9 = true;
                Vec3f scale(1.0f, 1.0f, 1.0f);
                scale /= 5.0f;
                scale *= g_stageEditBaseScale[2] / g_stageEditBaseScale[m_stageSize] / g_stageEditZoomScale[m_stageSize][m_zoomLevel] * 0.5f;
                unkBC2A8[m_settingDataNum]->setObjScale(&scale);
                MuObject* cursor = m_paletteCursor;
                Vec3f place;
                place = cursor->m_trans;
                place += m_paletteTranslation;
                place.m_y += 19.6f;
                place.m_x = 20.0f;
                unkBC2A8[m_settingDataNum]->setTrans(&place);
                m_state = 3;
                unk7D554[0]->changeAnimN(1, 0x11, true, false);
                int isFree;
                {
                    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
                    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
                    u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
                    u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
                    u32 column;
                    u32 row;
                    for (row = 0; row < m_partSize.m_y; ++row) {
                        for (column = 0; column < m_partSize.m_x; ++column) {
                            if (unk7D6A8[top + row][left + column] != -1) {
                                isFree = 0;
                                goto checked1;
                            }
                        }
                    }
                    isFree = 1;
                }
checked1:
                if (isFree && unk7D554[18]->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
                    if (unkBC298 != 1) {
                        m_gridPart->changeAnimN(1, 0x12, true, false);
                        unkBC298 = 1;
                        unk7D554[1]->setFrameMatCol(0.0f);
                    }
                } else if (unkBC298 != 2) {
                    m_gridPart->changeAnimN(2, 0x12, true, false);
                    unkBC298 = 2;
                    unk7D554[1]->setFrameMatCol(1.0f);
                }
                unk7D554[1]->setFrameVisible(2.0f);
                {
                    for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                        for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                            if (unk7D6A8[row][column] != -1) unkC3FA8[row][column]->setFrameVisible(1.0f);
                            else unkC3FA8[row][column]->setFrameVisible(0.0f);
                        }
                    }
                }
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (pressed & gfPadButtons::Start) {
            m_paletteGroup->Remove(m_paletteCursor->m_scnMdl);
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            setTotalCostBar(0, 0);
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            m_state = 10;
            unk7D554[11]->changeAnimN(1, 0x11, true, false);
            m_hoverButton = 1;
        }
    }
    if (found) {
        m_paletteSelection = nearest;
        setTotalCostBar(1, 0);
        setPalettCursorPos(1);
        setGridPartsCursor(0);
    }
}

// The scroll bar of the palette is held: the buttons and the stick move the list.
void muStageEditUI::calcPalScroll() {
    gfPadStatus status;
    float position = m_paletteTranslation.m_y;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    float old = m_paletteScrollTarget;
    if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DUp) {
        position -= m_paletteViewportHeight;
        if (position < 0.0f) position = 0.0f;
        m_paletteScrollTarget = position;
        m_paletteScrolling = true;
    } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) {
        position += m_paletteViewportHeight;
        if (position + m_paletteViewportHeight > m_paletteScrollLimit) position = m_paletteScrollLimit - m_paletteViewportHeight;
        m_paletteScrollTarget = position;
        m_paletteScrolling = true;
    } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DLeft) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        m_state = 1;
        setScroll2Palette();
    } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Y) {
        if (unkC4500 != 3) {
            m_state = 0x13;
        } else {
            g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
        }
    }
    int stick = (s8)(u8)status.m_subStickY;
    if (stick < -30) {
        position -= (stick - 30) / 20.0f;
        if (position + m_paletteViewportHeight > m_paletteScrollLimit) position = m_paletteScrollLimit - m_paletteViewportHeight;
        m_paletteScrollTarget = position;
        m_paletteScrolling = true;
    } else if (stick > 30) {
        position -= (stick + 30) / 20.0f;
        if (position < 0.0f) position = 0.0f;
        m_paletteScrollTarget = position;
        m_paletteScrolling = true;
    } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
        m_paletteCursorVisible->setFrameVisible(0.0f);
        m_gridGroup->Remove(m_gridPart->m_scnMdl);
        setTotalCostBar(0, 0);
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        m_state = 10;
        unk7D554[11]->changeAnimN(1, 0x11, true, false);
        m_hoverButton = 1;
    }
    if (old != m_paletteScrollTarget) {
        g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
    }
}

void muStageEditUI::setScroll2Palette() {
    m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
    m_paletteCursorVisible->setFrameVisible(0.0f);
    u32 i;
    u32 closest = 0;
    float best = 3.402823466e+38f;
    m_paletteAnchor -= m_paletteTranslation;
    for (i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {
            Vec3f delta;
            delta = m_palettePositions[i] - m_paletteAnchor;
            float square = delta.m_x * delta.m_x + delta.m_y * delta.m_y + delta.m_z * delta.m_z;
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) distance = 0.0f;
            else distance = square * rsqrtf(square);
            if (best > distance) {
                closest = i;
                best = distance;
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
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    if (m_state != 6 && m_state != 7 && m_state != 11 && m_state != 12 &&
        m_state != 4 && m_state != 19 && m_state != 20) {
        m_gridGroup->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_gridPart->m_scnMdl));
    }
    Vec3f position;
    float width;
    float height;
    float left;
    float top;
    if (m_state == 6 || m_state == 7 || m_state == 1 || m_state == 2 ||
        m_state == 11 || m_state == 12 || m_partDragging) {
        int halfHeight = m_partSize.m_y / 2.0f;
        int halfWidth = m_partSize.m_x / 2.0f;
        left = 4.0f * (m_partCell.m_x - halfWidth) - 1.5f;
        top = 1.5f + 4.0f * (m_partCell.m_y + halfHeight);
        width = 3.0f + 4.0f * m_partSize.m_x * scale;
        height = 3.0f + 4.0f * m_partSize.m_y * scale;
    } else {
        left = 4.0f * ((float)(m_gridCell % g_stageEditColumns[m_stageSize]) - (float)halfColumns);
        top = 4.0f * ((float)halfRows - (float)(m_gridCell / g_stageEditColumns[m_stageSize]));
        width = 4.0f * scale;
        height = width;
    }
    position.m_x = left;
    position.m_y = top;
    position.m_z = 0.0f;
    position *= scale;
    position += m_gridTranslation;
    if (position.m_x < -20.0f) {
        m_gridTranslation.m_x += -20.0f - position.m_x;
    } else if (position.m_x + width > 20.0f) {
        m_gridTranslation.m_x -= position.m_x + width - 20.0f;
    }
    if (position.m_y > 16.0f) {
        m_gridTranslation.m_y -= position.m_y - 16.0f;
    } else if (position.m_y - height < -16.0f) {
        m_gridTranslation.m_y += -16.0f - (position.m_y - height);
    }

    Vec3f upper;
    Vec3f lower;
    upper.m_x = 4.0f * -halfColumns;
    upper.m_y = 4.0f * halfRows;
    upper.m_z = 0.0f;
    upper *= scale;
    upper += m_gridTranslation;
    lower.m_x = 4.0f * halfColumns;
    lower.m_y = 4.0f * -halfRows;
    lower.m_z = 0.0f;
    if (m_stageSize == 1) lower.m_y -= 4.0f;
    lower *= scale;
    lower += m_gridTranslation;
    if (upper.m_x > -20.0f) {
        if (lower.m_x > 20.0f) m_gridTranslation.m_x -= 20.0f + upper.m_x;
    } else if (lower.m_x < 20.0f && upper.m_x < -20.0f) {
        m_gridTranslation.m_x += 20.0f - lower.m_x;
    }
    if (upper.m_y < 16.0f) {
        if (lower.m_y < -16.0f) m_gridTranslation.m_y += 16.0f - upper.m_y;
    } else if (lower.m_y > -16.0f && upper.m_y > 16.0f) {
        m_gridTranslation.m_y -= 16.0f + lower.m_y;
    }

    if (animate == 0) calcMoveGrid(1);
    else { m_gridScaling = true; m_gridPanning = true; }
    const int& now = m_state;
    bool saving = now == 19 || now == 20;
    int state = saving ? m_previousState : m_state;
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

// Moves the grid a step towards its new place and size, or puts it there at once, and puts the cursor on its cell.
void muStageEditUI::calcMoveGrid(int immediate) {
    const char* names[3] = { "syou", "chu", "dai" };
    float target = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    bool panReady = false;
    bool scaleReady = false;
    Vec3f scale;
    Vec3f position;
    Vec3f cursor;
    if (immediate) {
        if (m_state == 0 || m_state == 1 || m_state == 2 || m_state == 3) setGridPartsCursor(1);
        scale.m_x = target;
        scale.m_y = target;
        scale.m_z = 1.0f;
        // The native API writes the node rotation, even though the feedback
        // comes from getAnimScale. Preserve this asset-dependent behavior.
        m_grid->setRotate(names[m_stageSize], &scale);
        m_grid->setTrans(&m_gridTranslation);
        m_gridScaling = false;
        m_gridPanning = false;
    } else {
        if (m_gridScaling) {
            m_grid->getAnimScale(&scale, names[m_stageSize]);
            float step = (target - scale.m_x) / 8.0f;
            float size = scale.m_x + step;
            if ((float)__fabs(target - size) < 0.001f) {
                scale.m_x = target;
                scale.m_y = target;
                scaleReady = true;
                m_gridScaling = false;
            } else {
                scale.m_x = size;
                scale.m_y += step;
                if ((float)__fabs(target - (size + step)) < 0.1f) scaleReady = true;
            }
            m_grid->setRotate(names[m_stageSize], &scale);
        } else {
            scaleReady = true;
        }
        if (m_gridPanning) {
            bool there = false;
            MuObject* grid = m_grid;
            position = grid->m_trans;
            float x = position.m_x + (m_gridTranslation.m_x - position.m_x) / 8.0f;
            if ((float)__fabs(m_gridTranslation.m_x - x) < 0.05f) {
                position.m_x = m_gridTranslation.m_x;
                there = true;
            } else {
                position.m_x = x;
            }
            float y = position.m_y + (m_gridTranslation.m_y - position.m_y) / 8.0f;
            if ((float)__fabs(m_gridTranslation.m_y - y) < 0.05f) {
                position.m_y = m_gridTranslation.m_y;
                if (there) {
                    panReady = true;
                    m_gridPanning = false;
                }
            } else {
                position.m_y = y;
            }
            m_grid->setTrans(&position);
        } else {
            panReady = true;
        }
        if (panReady && scaleReady && (m_state == 1 || m_state == 2 || m_state == 3)) setGridPartsCursor(1);
        u32 cell;
        u32 row;
        u32 columns = g_stageEditColumns[m_stageSize];
        cell = m_gridCell;
        row = (g_stageEditRows[m_stageSize] >> 1) - cell / columns;
        m_grid->getAnimScale(&scale, names[m_stageSize]);
        cursor.m_x = 4.0f * (int)(cell % columns - (columns >> 1) + 1);
        cursor.m_y = 4.0f * (int)(row - 1);
        cursor.m_z = 0.0f;
        cursor *= scale.m_x;
        MuObject* grid = m_grid;
        position = grid->m_trans;
        cursor += position;
        m_gridCursor->setTrans(&cursor);
    }
}

// Puts the grid cursor on the cell that is nearest to where the player comes from.
void muStageEditUI::setGridCursor() {
    int found = 0;
    int bestColumn;
    int bestRow;
    Vec3f from;
    Vec3f position;
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    switch (m_state) {
    case 1: {
        m_paletteGroup->Remove(m_paletteCursor->m_scnMdl);
        m_gridGroup->Remove(m_gridPart->m_scnMdl);
        setTotalCostBar(0, 0);
        MuObject* cursor = m_paletteCursor;
        from = cursor->m_trans;
        from += m_paletteTranslation;
        from.m_y += 19.6f;
        from.m_x = 20.0f;
        break;
    }
    case 8:
        unk7D554[10]->changeAnimN(0, 0x11, false, false);
        from.m_x = -20.0f;
        from.m_y = 16.0f;
        from.m_z = 0.0f;
        break;
    case 9:
        unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, false, false);
        unk7D554[19]->setFrameFlg(9.0f, 0x13);
        from.m_x = 20.0f;
        from.m_y = 16.0f;
        from.m_z = 0.0f;
        break;
    case 10:
        from.m_y = -16.0f;
        from.m_z = 0.0f;
        if (m_hoverButton == 0) {
            from.m_x = -20.0f;
        } else {
            char name[8];
            sprintf(name, "col%d", m_hoverButton + 1);
            unk7D554[0]->getPos(&position, name);
            from.m_x = 6.5f + position.m_x + 4.0f * scale;
        }
        break;
    }
    float best = 0.0f;
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int last = m_stageSize == 1 ? -halfRows - 1 : -halfRows;
    for (int row = halfRows; row > last; --row) {
        for (int column = -halfColumns; column < halfColumns; ++column) {
            position.m_x = 4.0f + 4.0f * column;
            position.m_y = 4.0f * row - 4.0f;
            position.m_z = 0.0f;
            position *= scale;
            position += m_gridTranslation;
            position -= from;
            float square = position.m_z * position.m_z + (position.m_x * position.m_x + position.m_y * position.m_y);
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) distance = 0.0f;
            else distance = square * rsqrtf(square);
            if (!found || best > distance) {
                best = distance;
                bestRow = row;
                bestColumn = column;
                found = 1;
            }
        }
    }
    float cell = 4.0f * scale;
    Vec2f limit;
    limit.m_x = 20.0f - 0.75f * cell;
    limit.m_y = 16.0f - 0.75f * cell;
    if (m_stageSize == 1) {
        while (m_gridTranslation.m_y + (bestRow - 1) * cell > limit.m_y) bestRow--;
    } else {
        while (m_gridTranslation.m_y + (bestRow - 1) * cell > limit.m_y) bestRow--;
    }
    while (m_gridTranslation.m_y + bestRow * cell < -limit.m_y) bestRow++;
    while (m_gridTranslation.m_x + (bestColumn + 1) * cell < -limit.m_x) bestColumn++;
    while (m_gridTranslation.m_x + bestColumn * cell > limit.m_x) bestColumn--;
    position.m_x = 4.0f * (bestColumn + 1);
    position.m_y = 4.0f * (bestRow - 1);
    position.m_z = 0.0f;
    position *= scale;
    position += m_gridTranslation;
    m_gridCursor->setTrans(&position);
    m_gridCell = (halfRows - bestRow) * g_stageEditColumns[m_stageSize] + (bestColumn + halfColumns);
    m_groups[0]->PushBack(m_gridCursor->m_scnMdl, "pos07");
    setPartsPut(m_gridCell % g_stageEditColumns[m_stageSize], m_gridCell / g_stageEditColumns[m_stageSize]);
    for (u32 i = 0; i < 4; ++i) setGridScroll(i, 0);
}

// The cursor is on the grid: it moves over the cells, picks a part up, removes one or leaves the grid.
void muStageEditUI::calcGridFree() {
    int halfRows;
    int halfColumns;
    int leave;
    int x;
    int y;
    int move;
    halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    halfRows = g_stageEditRows[m_stageSize] >> 1;
    y = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
    x = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
    leave = 0;
    move = 4;
    Vec3f points[6];
    gfPadStatus status;
    Vec3f position;
    Vec3f offset;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    u32 repeated = status.m_buttonsPressedThisFrame2.bits;
    if (repeated & gfPadButtons::DUp) {
        if (m_scrollState[0] == 2) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            m_state = 5;
            unk7D554[5]->changeAnimN(2, 0x13, true, false);
            unk7D550 = 0;
            leave = 1;
        } else if (y < halfRows) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            move = 0;
            y++;
        } else {
            unk7D554[1]->setFrameVisible(0.0f);
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            MuObject* cursor = m_gridCursor;
            position = cursor->m_trans;
            unk7D554[0]->getPos(&points[0], "col8");
            unk7D554[0]->getPos(&points[1], "col9");
            unk7D554[0]->getPos(&offset, "pos07");
            position += offset;
            if (position.m_x <= points[0].m_x) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                leave = 1;
                unk7D554[10]->changeAnimN(1, 0x11, true, false);
                m_state = 8;
            } else if (position.m_x >= points[1].m_x) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                leave = 1;
                m_state = 9;
                unk7D554[19]->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
            }
        }
    } else if (repeated & gfPadButtons::DRight) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        if (m_scrollState[3] == 2) {
            m_state = 5;
            unk7D554[8]->changeAnimN(2, 0x13, true, false);
            unk7D550 = 3;
            leave = 1;
        } else if ((m_stageSize == 1 && y > -halfRows) || (m_stageSize != 1 && y > 1 - halfRows)) {
            move = 3;
            y--;
        } else {
            unk7D554[1]->setFrameVisible(0.0f);
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            MuObject* cursor = m_gridCursor;
            position = cursor->m_trans;
            unk7D554[0]->getPos(&offset, "pos07");
            position += offset;
            for (u32 i = 2; i < 8; ++i) {
                char name[8];
                sprintf(name, "col%d", i);
                unk7D554[0]->getPos(&points[i - 2], name);
            }
            if (position.m_x <= points[0].m_x) {
                m_state = 10;
                unk7D554[9]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 0;
                leave = 1;
            } else if (position.m_x <= points[1].m_x) {
                m_state = 10;
                unk7D554[11]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 1;
                leave = 1;
            } else if (position.m_x <= points[2].m_x) {
                m_state = 10;
                if (unkC4588 != Action_Redo) unk7D554[12]->changeAnimN(1, 0x11, true, false);
                else unk7D554[12]->changeAnimN(3, 0x11, true, false);
                m_hoverButton = 2;
                leave = 1;
            } else if (position.m_x <= points[3].m_x) {
                m_state = 10;
                if (m_zoomLevel == 0) unk7D554[14]->changeAnimN(2, 0x11, true, false);
                else unk7D554[14]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 3;
                leave = 1;
            } else if (position.m_x <= points[4].m_x) {
                m_state = 10;
                if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) unk7D554[13]->changeAnimN(2, 0x11, true, false);
                else unk7D554[13]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 4;
                leave = 1;
            } else if (position.m_x <= points[5].m_x) {
                m_state = 10;
                unk7D554[15]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 5;
                leave = 1;
            } else {
                m_state = 10;
                unk7D554[16]->changeAnimN(1, 0x11, true, false);
                m_hoverButton = 6;
                leave = 1;
                unk7D554[16]->setFrameVisible(unk7D16C);
            }
        }
    } else if (repeated & gfPadButtons::DLeft) {
        if (m_scrollState[1] == 2) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            m_state = 5;
            unk7D554[6]->changeAnimN(2, 0x13, true, false);
            leave = 1;
            unk7D550 = 1;
        } else if (x > -halfColumns) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            move = 1;
            x--;
        }
    } else if (repeated & gfPadButtons::DDown) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        if (m_scrollState[2] == 2) {
            m_state = 5;
            unk7D554[7]->changeAnimN(2, 0x13, true, false);
            unk7D550 = 2;
            leave = 1;
        } else if (x < halfColumns - 1) {
            move = 2;
            x++;
        } else {
            setPalette2Grid();
            m_state = 1;
            unk7D554[1]->setFrameVisible(0.0f);
            m_gridPart->changeAnimN(3, 0x12, true, false);
            unkBC298 = 3;
        }
    } else {
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        if (pressed & gfPadButtons::A) {
            if (unk7D6A8[halfRows - y][x + halfColumns] != -1) {
                g_sndSystem->playSE((SndID)0x1D92, -1, 0, 0, -1);
                m_groups[0]->Remove(m_gridCursor->m_scnMdl);
                int index = unk7D6A8[halfRows - y][x + halfColumns];
                unkBC29C = unk7DA98[index].unk00;
                m_partSize = unk7DA98[index].unk18;
                m_partCell = unk7DA98[index].unk10;
                unkBC2A4 = unk7DA98[index].unk0C;
                unkBC2A0 = unk7DA98[index].unk08;
                unkC44D4 = unk7DA98[index].unk04;
                unkC44D8 = m_partCell;
                unkC44E0 = m_partSize;
                unkC44F4 = unkC44D4;
                unkC44F8 = unkBC2A0;
                MuObject* part = unkBC2A8[index];
                muStageEditDataManager::Data* data = unkC4758->getDataId(unkBC29C);
                unkC44E8 = part->m_trans;
                m_settingDataNum--;
                if (data->unk42 <= 1) unk100--;
                for (int i = index; i < m_settingDataNum; ++i) {
                    unkBC2A8[i] = unkBC2A8[i + 1];
                    memcpy(&unk7DA98[i], &unk7DA98[i + 1], sizeof(Unk7DA98));
                }
                unkBC2A8[m_settingDataNum] = part;
                for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                    for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                        if (index == unk7D6A8[row][column]) unk7D6A8[row][column] = -1;
                        else if (unk7D6A8[row][column] > index) unk7D6A8[row][column]--;
                        if (index == unk7D8A0[row][column]) unk7D8A0[row][column] = -1;
                        else if (unk7D8A0[row][column] > index) unk7D8A0[row][column]--;
                    }
                }
                m_state = 7;
                unkC4504[2].unk00 = unkBC2A8[m_settingDataNum]->m_trans;
                unkC4504[2].unk0C.unk00 = data->m_id;
                unkC4504[2].unk0C.unk04 = unkC44D4;
                unkC4504[2].unk0C.unk08 = unkBC2A0;
                unkC4504[2].unk0C.unk0C = unkBC2A4;
                unkC4504[2].unk0C.unk10 = m_partCell;
                unkC4504[2].unk0C.unk18 = m_partSize;
                setPartsModel(data, unkC44D4);
                unk7D554[0]->changeAnimN(1, 0x11, true, false);
                int isFree;
                {
                    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
                    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
                    u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
                    u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
                    u32 column;
                    u32 row;
                    for (row = 0; row < m_partSize.m_y; ++row) {
                        for (column = 0; column < m_partSize.m_x; ++column) {
                            if (unk7D6A8[top + row][left + column] != -1) {
                                isFree = 0;
                                goto checked2;
                            }
                        }
                    }
                    isFree = 1;
                }
checked2:
                if (isFree && unk7D554[18]->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
                    if (unkBC298 != 1) {
                        m_gridPart->changeAnimN(1, 0x12, true, false);
                        unkBC298 = 1;
                        unk7D554[1]->setFrameMatCol(0.0f);
                    }
                } else if (unkBC298 != 2) {
                    m_gridPart->changeAnimN(2, 0x12, true, false);
                    unkBC298 = 2;
                    unk7D554[1]->setFrameMatCol(1.0f);
                }
                setScaleGrid(1);
                unk7D554[1]->setFrameVisible(3.0f);
                {
                    for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                        for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                            if (unk7D6A8[row][column] != -1) unkC3FA8[row][column]->setFrameVisible(1.0f);
                            else unkC3FA8[row][column]->setFrameVisible(0.0f);
                        }
                    }
                }
                u16 cost = 0;
                switch (unkC44D4) {
                case 0: cost = data->m_cost[0]; break;
                case 1: cost = data->m_cost[1]; break;
                case 2: cost = data->m_cost[2]; break;
                }
                m_totalCost -= cost;
                setTotalCostBar(1, cost);
            }
        } else if (pressed & gfPadButtons::Y) {
            if (unkC4500 != 3) {
                m_state = 0x13;
                x = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
                y = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (pressed & gfPadButtons::X) {
            if (unk7D6A8[halfRows - y][x + halfColumns] != -1) {
                g_sndSystem->playSE((SndID)0x1DA0, -1, 0, 0, -1);
                unkF4 = true;
                int index = unk7D6A8[halfRows - y][x + halfColumns];
                MuObject* model = unkBC2A8[index];
                unkC4504[0].unk00 = model->m_trans;

                delete unkBC2A8[index];
                unkBC2A8[index] = NULL;
                m_gridGroup->Remove(m_gridPart->m_scnMdl);
                unk7D554[1]->setFrameVisible(0.0f);
                Unk7DA98* part = &unk7DA98[index];
                muStageEditDataManager::Data* data = unkC4758->getDataId(part->unk00);

                u16 cost = 0;
                switch (unk7DA98[index].unk04) {
                case 0: cost = data->m_cost[0]; break;
                case 1: cost = data->m_cost[1]; break;
                case 2: cost = data->m_cost[2]; break;
                }
                m_totalCost -= cost;
                setTotalCostBar(0, cost);
                if (--m_settingDataNum >= 0) {
                    unkC4588 = Action_Undo;
                    unkC4758->getDataId(index);
                    memcpy(&unkC4504[0].unk0C, part, sizeof(Unk7DA98));
                    unkC4500 = 2;
                    unk7D554[12]->changeAnimN(0, 0x11, true, false);
                } else {
                    unkC4588 = Action_None;
                }
                if (unkC4758->getDataId(part->unk00)->unk42 <= 1) unk100--;
                for (int i = index; i < m_settingDataNum; ++i) {
                    unkBC2A8[i] = unkBC2A8[i + 1];
                    memcpy(&unk7DA98[i], &unk7DA98[i + 1], sizeof(Unk7DA98));
                }
                unkBC2A8[m_settingDataNum] = NULL;
                for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                    for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                        if (index == unk7D6A8[row][column]) unk7D6A8[row][column] = -1;
                        else if (unk7D6A8[row][column] > index) unk7D6A8[row][column]--;
                        if (index == unk7D8A0[row][column]) unk7D8A0[row][column] = -1;
                        else if (unk7D8A0[row][column] > index) unk7D8A0[row][column]--;
                    }
                }
            }
        } else if (pressed & gfPadButtons::B) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            leave = 1;
            unk7D554[10]->changeAnimN(1, 0x11, true, false);
            m_state = 8;
        } else if (pressed & gfPadButtons::Z) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            setPalette2Grid();
            setPaletteStartPos();
            m_state = 1;
            unk7D554[1]->setFrameVisible(0.0f);
        } else if (pressed & gfPadButtons::Start) {
            leave = 1;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            m_state = 10;
            unk7D554[11]->changeAnimN(1, 0x11, true, false);
            m_hoverButton = 1;
        }
    }
    if (leave) {
        m_groups[0]->Remove(m_gridCursor->m_scnMdl);
        m_gridGroup->Remove(m_gridPart->m_scnMdl);
        unk7D554[1]->setFrameVisible(0.0f);
    }
    if (m_state != 1) {
        const char* names[3] = { "syou", "chu", "dai" };
        Vec3f scale;
        m_grid->getAnimScale(&scale, names[m_stageSize]);
position.m_x = 4.0f * (x + 1);
position.m_y = 4.0f * (y - 1);
position.m_z = 0.0f;
        position *= scale.m_x;
        Vec3f trans;
        MuObject* grid = m_grid;
        trans = grid->m_trans;
        position += trans;
        m_gridCursor->setTrans(&position);
        m_gridCell = (halfRows - y) * g_stageEditColumns[m_stageSize] + (x + halfColumns);
    }
    if (move != 4) {
        setGridScroll(move, 1);
        if (setPartsPut(x + halfColumns, halfRows - y)) {
            if (unkBC298) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            unk7D554[1]->setFrameVisible(0.0f);
        }
    }
}

// The row of buttons over the grid (m_hoverButton): leave, test, save, the zoom, and the direction and the size of the parts.
void muStageEditUI::calcButton() {
    int leave = 0;
    int moved = 0;
    int next;
    int finish = 0;
    MEMAllocator* allocator;
    u32 allocated;
    int length;
    int models[7] = { 9, 11, 12, 14, 13, 15, 16 };
    gfPadStatus status;
    char message[0x100];
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & gfPadButtons::B) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        unk7D554[10]->changeAnimN(1, 0x11, true, false);
        m_state = 8;
        leave = 1;
    } else if (pressed & gfPadButtons::Z) {
        g_sndSystem->playSE((SndID)0x1D98, -1, 0, 0, -1);
        m_paletteCategory = (m_paletteCategory + 1) % 4;
        unk7D554[19]->changeAnimN(m_paletteCategory, 0x13, true, false);
        m_paletteSelection = 0;
        m_paletteGroup->Clear();
        setMdlData();
        setPalettCursorPos(1);
    } else {
        u32 repeated = status.m_buttonsPressedThisFrame2.bits;
        if (repeated & gfPadButtons::DUp) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            setGridCursor();
            setGridScroll(3, 0);
            m_state = 4;
            leave = 1;
        } else if (repeated & gfPadButtons::DLeft) {
            if (m_hoverButton != 0) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                next = m_hoverButton - 1;
            }
        } else if (repeated & gfPadButtons::DDown) {
            if (m_hoverButton != 6) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                next = m_hoverButton + 1;
            }
        } else if (pressed & gfPadButtons::Y) {
            if (unkC4500 != 3) {
                int state = 0x13;
                if (m_hoverButton == 2) state = 0x14;
                m_state = state;
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (pressed & gfPadButtons::A) {
            switch (m_hoverButton) {
            case 0:
            case 1:
                g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
                finish = 1;
                break;
            case 2:
                if (unkC4500 != 3) {
                    m_state = 0x14;
                } else {
                    g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
                }
                break;
            case 3:
                if (m_zoomLevel != 0) {
                    g_sndSystem->playSE((SndID)0x1D95, -1, 0, 0, -1);
                    m_zoomLevel--;
                    setScaleGrid(1);
                }
                break;
            case 4:
                if (m_zoomLevel < g_stageEditMaxZoom[m_stageSize]) {
                    g_sndSystem->playSE((SndID)0x1D94, -1, 0, 0, -1);
                    m_zoomLevel++;
                    setScaleGrid(1);
                }
                break;
            case 5:
                g_sndSystem->playSE((SndID)0x1D97, -1, 0, 0, -1);
                unk7D168 = static_cast<MirrorState>(unk7D168 == Mirror_Off);
                m_paletteSelection = 0;
                m_paletteGroup->Clear();
                setMdlData();
                setPalettCursorPos(1);
                break;
            case 6:
                if (unk7D16C == 2) {
                    g_sndSystem->playSE((SndID)0x1DA1, -1, 0, 0, -1);
                    unk7D16C = 0;
                } else {
                    g_sndSystem->playSE((SndID)0x1D96, -1, 0, 0, -1);
                    unk7D16C++;
                }
                unk7D554[16]->setFrameVisible(unk7D16C);
                m_paletteSelection = 0;
                m_paletteGroup->Clear();
                setMdlData();
                setPalettCursorPos(1);
                setPalettCursorPos(1);
                break;
            }
        } else if (pressed & gfPadButtons::Start) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            if (m_hoverButton == 1) {
                finish = 1;
            } else {
                next = 1;
                moved = 1;
            }
        }
    }
    if (finish) {
        if (!isStageFix()) {
            m_state = 0x16;
            memset(message, 0, sizeof(message));
            const char* text = unkC4648->getMsgData(4, &length);
            memcpy(message, text, length);
            unkFC = fn_801AB6CC(gfHeapManager::getMEMAllocator(static_cast<HeapType>(0x2A)), &allocated, 1);
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(unkFC));
            unkF8 = fn_800BF048(0, message, length + 1, &unk7D6A0, unkFC, 0x1A, 0, 0x2A, 0x2B, 0, 0, 0xF0);
        } else {
            if (m_hoverButton == 0) {
                g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE((SndID)0x1D99, -1, 0, 0, -1);
            }
            muMenuController::setAButtonPushedControllerData();
            g_gfSceneRoot->unk38C[8].unk4->Clear();
            g_gfSceneRoot->unk38C[2].unk4->Clear();
            if (m_hoverButton == 0) {
                unkC4644 = 4;
                m_exitRequest = 3;
                m_state = 0x19;
                lbl_805A0008->startKeepScreen();
                g_gfSceneRoot->setUseCameraAnim(false);
                g_gfSceneRoot->removeResAnmScn();
                g_gfSceneRoot->removeInfoCamResAnm();
            } else {
                m_exitRequest = 2;
                m_state = 0x19;
                g_gfSceneRoot->setUseCameraAnim(false);
                g_gfSceneRoot->removeResAnmScn();
                g_gfSceneRoot->removeInfoCamResAnm();
            }
        }
    }
    if (leave || moved) {
        int anim;
        if (m_hoverButton == 2) {
            anim = unkC4588 == 2 ? 2 : 0;
        } else if ((m_hoverButton == 3 && m_zoomLevel == 0) || (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) {
            anim = 3;
        } else {
            anim = 0;
        }
        unk7D554[models[m_hoverButton]]->changeAnimN(anim, 0x11, false, false);
    }
    if (moved) {
        m_hoverButton = next;
        if (m_hoverButton == 6) {
            unk7D554[16]->setFrameVisible(unk7D16C);
        }
        int anim;
        if (m_hoverButton == 2) {
            anim = unkC4588 == 2 ? 3 : 1;
        } else if ((m_hoverButton == 3 && m_zoomLevel == 0) || (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) {
            anim = 2;
        } else {
            anim = 1;
        }
        unk7D554[models[m_hoverButton]]->changeAnimN(anim, 0x11, true, false);
    }
}

// The row of buttons while a part is held: zoom, direction and size.
void muStageEditUI::calcButtonParts() {
    int leave = 0;
    int moved = 0;
    int next;
    int models[7] = { 9, 11, 12, 14, 13, 15, 16 };
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    if ((status.m_buttonsPressedThisFrame.bits & gfPadButtons::B) || (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DUp)) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        if (m_state == 0xC) m_state = 7;
        else m_state = 6;
        leave = 1;
        if (unkBC298 == 1) {
            m_gridPart->changeAnimN(1, 0x12, true, false);
        } else if (unkBC298 == 2) {
            m_gridPart->changeAnimN(2, 0x12, true, false);
        }
    } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DLeft) {
        if (m_hoverButton != 3) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            next = m_hoverButton - 1;
        }
    } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) {
        if (m_hoverButton != 6) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            next = m_hoverButton + 1;
        }
    } else if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::A) {
        switch (m_hoverButton) {
        case 3:
            if (m_zoomLevel != 0) {
                g_sndSystem->playSE((SndID)0x1D95, -1, 0, 0, -1);
                m_zoomLevel--;
                setScaleGrid(1);
            }
            break;
        case 4:
            if (m_zoomLevel < g_stageEditMaxZoom[m_stageSize]) {
                g_sndSystem->playSE((SndID)0x1D94, -1, 0, 0, -1);
                m_zoomLevel++;
                setScaleGrid(1);
            }
            break;
        case 5:
            g_sndSystem->playSE((SndID)0x1D97, -1, 0, 0, -1);
            {
                Vec3f position;
                Vec3f scale;
                position = unkBC2A8[m_settingDataNum]->m_trans;
                scale = unkBC2A8[m_settingDataNum]->getObjScale();
                m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                delete unkBC2A8[m_settingDataNum];
                unkBC2A8[m_settingDataNum] = NULL;
                unkBC29C = unkC4758->getDataId(unkBC29C)->unk30;
                unkBC2A0 = !unkBC2A0;
                unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                Unk508 names = lbl_5_data_508;
                m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names.unk0[m_stageSize]);
                unkBC2A8[m_settingDataNum]->setTrans(&position);
                unkBC2A8[m_settingDataNum]->setObjScale(&scale);
            }
            break;
        case 6:
            if (unkC44D4 == 2) {
                g_sndSystem->playSE((SndID)0x1DA1, -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE((SndID)0x1D96, -1, 0, 0, -1);
            }
            changeSizeSelParts(unkBC29C, 1);
            int isFree;
            {
                u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
                u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
                u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
                u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
                u32 column;
                u32 row;
                for (row = 0; row < m_partSize.m_y; ++row) {
                    for (column = 0; column < m_partSize.m_x; ++column) {
                        if (unk7D6A8[top + row][left + column] != -1) {
                            isFree = 0;
                            goto checked3;
                        }
                    }
                }
                isFree = 1;
            }
checked3:
            if (isFree && unk7D554[18]->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
                if (unkBC298 != 1) {
                    m_gridPart->changeAnimN(1, 0x12, true, false);
                    unkBC298 = 1;
                    unk7D554[1]->setFrameMatCol(0.0f);
                }
            } else if (unkBC298 != 2) {
                m_gridPart->changeAnimN(2, 0x12, true, false);
                unkBC298 = 2;
                unk7D554[1]->setFrameMatCol(1.0f);
            }
            break;
        }
    }
    if (leave || moved) {
        int anim = 0;
        if ((m_hoverButton == 3 && m_zoomLevel == 0) || (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) {
            anim = 3;
        }
        unk7D554[models[m_hoverButton]]->changeAnimN(anim, 0x11, false, false);
    }
    if (moved) {
        m_hoverButton = next;
        if (m_hoverButton == 6) unk7D554[16]->setFrameVisible(unkC44D4);
        int anim = 1;
        if ((m_hoverButton == 3 && m_zoomLevel == 0) || (m_hoverButton == 4 && m_zoomLevel == g_stageEditMaxZoom[m_stageSize])) {
            anim = 2;
        }
        unk7D554[models[m_hoverButton]]->changeAnimN(anim, 0x11, true, false);
    }
}

// Shows whether the grid can be moved in a direction: 0 when its edge is on the screen, 2 when the cursor asks for it.
void muStageEditUI::setGridScroll(int direction, int clearOpposite) {
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int x = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
    int y = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
    float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    float cellSize = 4.0f * scale;
    float width = halfColumns * cellSize;
    float height = halfRows * cellSize;
    Vec2f limit(20.0f - 0.75f * cellSize, 16.0f - 0.75f * cellSize);
    Vec2f cell(4.0f * x * scale, 4.0f * y * scale);
    Vec2f translation(m_gridTranslation);
    cell += translation;
    int state = 0;
    switch (direction) {
    case 0:
        if (height + m_gridTranslation.m_y > 16.0f) {
            if (m_scrollState[0] != 1) m_scrollArrows[0]->changeAnimN(1, 0x13, true, false);
            if (y == halfRows || cell.m_y > limit.m_y) {
                state = 2;
            } else {
                state = 1;
            }
        } else {
            m_scrollArrows[0]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[3] = 0;
        break;
    case 1:
        if (-width + m_gridTranslation.m_x < -20.0f) {
            if (m_scrollState[1] != 1) m_scrollArrows[1]->changeAnimN(1, 0x13, true, false);
            if (x == -halfColumns || cell.m_x < -limit.m_x) {
                state = 2;
            } else {
                state = 1;
            }
        } else {
            m_scrollArrows[1]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[2] = 0;
        break;
    case 2:
        if (width + m_gridTranslation.m_x > 20.0f) {
            if (m_scrollState[2] != 1) m_scrollArrows[2]->changeAnimN(1, 0x13, true, false);
            cell.m_x += cellSize;
            if (x == halfColumns - 1 || cell.m_x > limit.m_x) {
                state = 2;
            } else {
                state = 1;
            }
        } else {
            m_scrollArrows[2]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[1] = 0;
        break;
    case 3: {
        float bottom = -height + m_gridTranslation.m_y;
        if (g_stageEditRows[m_stageSize] % 2 == 1) bottom -= cellSize;
        if (bottom < -16.0f) {
            if (m_scrollState[3] != 1) m_scrollArrows[3]->changeAnimN(1, 0x13, true, false);
            cell.m_y -= cellSize;
            if (y == 1 - halfRows || cell.m_y < -limit.m_y) {
                state = 2;
            } else {
                state = 1;
            }
        } else {
            m_scrollArrows[3]->changeAnimN(0, 0x13, false, false);
        }
        if (clearOpposite) m_scrollState[0] = 0;
        break;
    }
    }
    m_scrollState[direction] = state;
}

// An arrow at the edge of the grid is picked (unk7D550): holding the button moves the grid under the cursor.
void muStageEditUI::calcGridScrollBar() {
    int state;
    int leave;
    int moved;
    int anim;
    int halfRows;
    int halfColumns;
    int x;
    int y;

halfRows = g_stageEditRows[m_stageSize] >> 1;
halfColumns = g_stageEditColumns[m_stageSize] >> 1;
float scale = g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
y = halfRows - m_gridCell / g_stageEditColumns[m_stageSize];
x = m_gridCell % g_stageEditColumns[m_stageSize] - halfColumns;
float cell = 4.0f * scale;
float width = halfColumns * cell;
float height = halfRows * cell;
leave = 0;
moved = 0;
state = m_state;
    Vec3f points[6];
    gfPadStatus status;
    Vec3f position;
    Vec3f offset;
    char name[8];
    Vec2f limit;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    limit.m_x = 20.0f - 0.75f * cell;
    limit.m_y = 16.0f - 0.75f * cell;
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & gfPadButtons::Y) {
        if (unkC4500 != 3 && unkC4588 != Action_None) {
            moved = 1;
            m_state = 0x13;
            anim = 1;
            x = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
            y = (g_stageEditRows[m_stageSize] >> 1) - m_gridCell / g_stageEditColumns[m_stageSize];
        } else {
            g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
        }
    } else if (pressed & gfPadButtons::Start) {
        m_paletteCursorVisible->setFrameVisible(0.0f);
        setTotalCostBar(0, 0);
        leave = 1;
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        m_state = 10;
        unk7D554[11]->changeAnimN(1, 0x11, true, false);
        m_hoverButton = 1;
    } else if (pressed & gfPadButtons::Z) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        setPalette2Grid();
        m_state = 1;
        leave = 1;
    } else if (pressed & gfPadButtons::B) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        leave = 1;
        unk7D554[10]->changeAnimN(1, 0x11, true, false);
        m_state = 8;
    } else {
        switch (unk7D550) {
        case 0:
            if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DUp) {
                position = m_gridCursor->m_trans;
                unk7D554[0]->getPos(&points[0], "col8");
                unk7D554[0]->getPos(&points[1], "col9");
                unk7D554[0]->getPos(&offset, "pos07");
                position += offset;
if (position.m_x <= points[0].m_x) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                    leave = 1;
                    unk7D554[10]->changeAnimN(1, 0x11, true, false);
                    m_state = 8;
                } else if (position.m_x >= points[1].m_x) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                    leave = 1;
                    m_state = 9;
                    unk7D554[19]->changeAnimN((m_paletteCategory + 1) % 4 + 5, 0x13, true, false);
                }
            } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                anim = 1;
            } else if (status.m_buttonsCurrentFrame2.bits & gfPadButtons::A) {
                if (m_gridTranslation.m_y + height - 0.3f > 16.0f) {
                    float rest = limit.m_y - m_gridTranslation.m_y;
                    while (rest - cell > 0.0f) rest -= cell;
                    if (0.3f + rest > cell) m_gridCell -= g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y -= 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    m_gridTranslation.m_y = 16.0f - height;
                    y = halfRows;
                    moved = 1;
                    anim = 0;
                }
            }
            break;
        case 1:
            if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                anim = 1;
            } else if (status.m_buttonsCurrentFrame2.bits & gfPadButtons::A) {
                if (0.3f + (m_gridTranslation.m_x - width) < -20.0f) {
                    float rest = limit.m_x + m_gridTranslation.m_x;
                    while (rest - cell > 0.0f) rest -= cell;
                    if (0.3f + rest >= cell) m_gridCell--;
                    m_gridTranslation.m_x += 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    m_gridTranslation.m_x = width - 20.0f;
                    x = -halfColumns;
                    moved = 1;
                    anim = 0;
                }
            }
            break;
        case 2:
            if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DLeft) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                anim = 1;
            } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DDown) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                setPalette2Grid();
                m_state = 1;
                leave = 1;
            } else if (status.m_buttonsCurrentFrame2.bits & gfPadButtons::A) {
                if (m_gridTranslation.m_x + width - 0.3f > 20.0f) {
                    float rest = limit.m_x - m_gridTranslation.m_x;
                    while (rest - cell > 0.0f) rest -= cell;
                    if (0.3f + rest >= cell) m_gridCell++;
                    m_gridTranslation.m_x -= 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    m_gridTranslation.m_x = 20.0f - width;
                    x = halfColumns - 1;
                    moved = 1;
                    anim = 0;
                }
            }
            break;
        case 3:
            if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DRight) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                MuObject* cursor = m_gridCursor; position = cursor->m_trans;
                unk7D554[0]->getPos(&offset, "pos07");
                position += offset;
                for (u32 i = 2; i < 8; ++i) {
                    sprintf(name, "col%d", i);
                    unk7D554[0]->getPos(&points[i - 2], name);
                }
                if (position.m_x <= points[0].m_x) {
                    m_state = 10;
                    unk7D554[9]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 0;
                    leave = 1;
                } else if (position.m_x <= points[1].m_x) {
                    m_state = 10;
                    unk7D554[11]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 1;
                    leave = 1;
                } else if (position.m_x <= points[2].m_x) {
                    m_state = 10;
                    if (unkC4588 != Action_Redo) unk7D554[12]->changeAnimN(1, 0x11, true, false);
                    else unk7D554[12]->changeAnimN(3, 0x11, true, false);
                    m_hoverButton = 2;
                    leave = 1;
                } else if (position.m_x <= points[3].m_x) {
                    m_state = 10;
                    if (m_zoomLevel == 0) unk7D554[14]->changeAnimN(2, 0x11, true, false);
                    else unk7D554[14]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 3;
                    leave = 1;
                } else if (position.m_x <= points[4].m_x) {
                    m_state = 10;
                    if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) unk7D554[13]->changeAnimN(2, 0x11, true, false);
                    else unk7D554[13]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 4;
                    leave = 1;
                } else if (position.m_x <= points[5].m_x) {
                    m_state = 10;
                    unk7D554[15]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 5;
                    leave = 1;
                } else {
                    m_state = 10;
                    unk7D554[16]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 6;
                    leave = 1;
                    unk7D554[16]->setFrameVisible(unk7D16C);
                }
            } else if (status.m_buttonsPressedThisFrame2.bits & gfPadButtons::DUp) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                moved = 1;
                anim = 1;
            } else if (status.m_buttonsCurrentFrame2.bits & gfPadButtons::A) {
                float bottom = -height + m_gridTranslation.m_y;
                if ((g_stageEditRows[m_stageSize] & 1) == 1) bottom -= cell;
                if (0.3f + bottom < -16.0f) {
                    float rest = limit.m_y + m_gridTranslation.m_y;
                    while (rest - cell > 0.0f) rest -= cell;
                    if (0.3f + rest >= cell) m_gridCell += g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y += 0.3f;
                    m_grid->setTrans(&m_gridTranslation);
                } else {
                    if (y != -((g_stageEditRows[m_stageSize] - 1) >> 1)) m_gridCell += g_stageEditColumns[m_stageSize];
                    m_gridTranslation.m_y = height - 16.0f;
                    if ((g_stageEditRows[m_stageSize] & 1) == 1) m_gridTranslation.m_y += cell;
                    if ((g_stageEditRows[m_stageSize] & 1) == 1) y = -halfRows;
                    else y = -(halfRows - 1);

                    moved = 1;
                    anim = 0;
                }
            }
            break;
        }
    }
    if (leave) {
        for (u32 i = 0; i < 4; ++i) setGridScroll(i, 0);
    }
    if (moved) {
m_gridCell = (halfColumns + x) + g_stageEditColumns[m_stageSize] * (halfRows - y);
position.m_x = 4.0f + 4.0f * x;
position.m_y = 4.0f * y - 4.0f;
position.m_z = 0.0f;
        position *= scale;
        position += m_gridTranslation;
        m_gridCursor->setTrans(&position);
        if (m_state != 0x13) m_groups[0]->PushBack(m_gridCursor->m_scnMdl, "pos07");
if (setPartsPut(halfColumns + x, halfRows - y)) {
            if (unkBC298) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            unk7D554[1]->setFrameVisible(0.0f);
        }
        unk7D554[unk7D550 + 5]->changeAnimN(anim, 0x13, true, false);
        if (m_state == state) m_state = 4;
        for (u32 i = 0; i < 4; ++i) {
            if (m_scrollState[i] != 3) setGridScroll(i, 0);
        }
    }
}

void muStageEditUI::setPalette2Grid() {
    m_groups[0]->Remove(m_gridCursor->m_scnMdl);
    m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
    u32 i;
    u32 closest = 0;
    Vec3f delta; Vec3f position;
    position = m_gridCursor->m_trans;
    position.m_x = 0.0f;
    position.m_y -= 19.6f;
    float best = 3.402823466e+38f;
    for (i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {

            delta = m_palettePositions[i] + m_paletteTranslation - position;
            float square = delta.m_z * delta.m_z + (delta.m_x * delta.m_x + delta.m_y * delta.m_y);
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) distance = 0.0f;
            else distance = square * rsqrtf(square);
            if (best > distance) {
                closest = i;
                best = distance;
            }
        }
    }
    m_paletteSelection = closest;
    setPalettCursorPos(1);
    setGridPartsCursor(1);
    m_gridPart->changeAnimN(3, 0x12, true, false);
    unkBC298 = 3;
    m_gridCell = (g_stageEditRows[m_stageSize] >> 1) * g_stageEditColumns[m_stageSize] + (g_stageEditColumns[m_stageSize] >> 1);
    setTotalCostBar(1, 0);
}

// The window that saves the stage: name, comment, picture and music.
void muStageEditUI::setSaveScreen() {
    unkC4648->printIndex(2, 3, NULL);
    if (strlen(m_name) == 0) {
        OSCalendarTime time;
        char name[0x20];
        OSTicksToCalendarTime(OSGetTime(), &time);
        sprintf(name, "ST%04d%02d%02d%02d%02d%02d", time.year, time.month + 1, time.mday, time.hour, time.min, time.sec);
        Message::halfToFull(m_name, name);
    }
    unkC464C->printData(0, m_name, strlen(m_name));
    if (strlen(m_comment) != 0) {
        unkC464C->printData(1, m_comment, strlen(m_comment));
    }
    m_thumbnail->changeAnimN(0, 0x11, true, false);
    m_thumbnail->changeAnimN(0, 2, false, false);
    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        m_thumbnail->setFrameVisible(1.0f);
    } else {
        m_thumbnail->setFrameVisible(0.0f);
    }
    unk7D554[65]->changeAnimN(0, 0x10, true, false);
    unk7D554[65]->changeAnimN(1, 7, false, false);
    unk7D554[65]->setFrameNode(1.0f + unkC4644);
    float frame;
    switch (unkC465C) {
    case 0: frame = 0.0f; break;
    case 1: frame = 3.0f; break;
    case 2: frame = 2.0f; break;
    case 3: frame = 1.0f; break;
    default: frame = 0.0f; break;
    }
    unk7D554[65]->setFrameTex(frame);
    unkC4648->printIndex(0, m_bgm->m_series, unkC4650);
    unkC4648->printIndex(1, m_bgm->m_msgIndex, unkC4654);
    int playing = g_sndSystem->getBGMId();
    if (playing == m_bgm->m_playId) {
        unk7D554[65]->setFrameVisible(1.0f);
    } else {
        unk7D554[65]->setFrameVisible(0.0f);
    }
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk7D67C[4]);
}

// The window that saves the stage: name, comment, music and the button to save.
void muStageEditUI::calcSave() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(gmGetMenuDecisionPad(), &status);
    MuObject* window = unk7D554[65];
    float frame;
    if (status.m_error) {
        frame = -1.0f;
    } else {
        switch (status.m_controllerType) {
        case 0: frame = 0.0f; break;
        case 1: frame = 2.0f; break;
        case 2: frame = 3.0f; break;
        case 3: frame = 1.0f; break;
        default: frame = 4.0f; break;
        }
    }
    if (frame >= 0.0f) window->setFrameFlg(frame, 4);
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 1);
    u32 repeated = status.m_buttonsPressedThisFrame2.bits;
    if (repeated & 4) {
        unkC4644 = (unkC4644 + 1) % 5;
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        unk7D554[65]->setFrameNode(1.0f + unkC4644);
    } else if (repeated & 8) {
        int line = unkC4644;
        if (line == 0) unkC4644 = 4;
        else unkC4644 = line - 1;
        unk7D554[65]->setFrameNode(1.0f + unkC4644);
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
    } else if (repeated & 1) {
        switch (unkC4644) {
        case 2: {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            do {
                if (unkC463C == 0) unkC463C = 20;
                else unkC463C--;
            } while (lbl_805A01D8->getSeriesTitleCount(unkC463C) == 0);
            unkC4640 = 0;
            m_bgm = lbl_805A01D8->getSeriesTitleData(unkC463C, unkC4640);
            unkC4648->printIndex(0, m_bgm->m_series, unkC4650);
            unkC4648->printIndex(1, m_bgm->m_msgIndex, unkC4654);
            int playing = g_sndSystem->getBGMId();
            if (playing == m_bgm->m_playId) unk7D554[65]->setFrameVisible(1.0f);
            else unk7D554[65]->setFrameVisible(0.0f);
            break;
        }
        case 3: {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            if (unkC4640 == 0) {
                do {
                    if (unkC463C == 0) unkC463C = 21;
                    else unkC463C--;
                } while (lbl_805A01D8->getSeriesTitleCount(unkC463C) == 0);
                unkC4640 = lbl_805A01D8->getSeriesTitleCount(unkC463C) - 1;
            } else {
                unkC4640--;
            }
            m_bgm = lbl_805A01D8->getSeriesTitleData(unkC463C, unkC4640);
            unkC4648->printIndex(0, m_bgm->m_series, unkC4650);
            unkC4648->printIndex(1, m_bgm->m_msgIndex, unkC4654);
            int playing = g_sndSystem->getBGMId();
            if (playing == m_bgm->m_playId) unk7D554[65]->setFrameVisible(1.0f);
            else unk7D554[65]->setFrameVisible(0.0f);
            break;
        }
        }
    } else if (repeated & 2) {
        switch (unkC4644) {
        case 2: {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            do {
                unkC463C = (unkC463C + 1) % 21;
            } while (lbl_805A01D8->getSeriesTitleCount(unkC463C) == 0);
            unkC4640 = 0;
            m_bgm = lbl_805A01D8->getSeriesTitleData(unkC463C, unkC4640);
            unkC4648->printIndex(0, m_bgm->m_series, unkC4650);
            unkC4648->printIndex(1, m_bgm->m_msgIndex, unkC4654);
            int playing = g_sndSystem->getBGMId();
            if (playing == m_bgm->m_playId) unk7D554[65]->setFrameVisible(1.0f);
            else unk7D554[65]->setFrameVisible(0.0f);
            break;
        }
        case 3: {
            u32 count = lbl_805A01D8->getSeriesTitleCount(unkC463C);
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unkC4640++;
            if (unkC4640 >= count) {
                do {
                    unkC463C = (unkC463C + 1) % 21;
                } while (lbl_805A01D8->getSeriesTitleCount(unkC463C) == 0);
                unkC4640 = 0;
            }
            m_bgm = lbl_805A01D8->getSeriesTitleData(unkC463C, unkC4640);
            unkC4648->printIndex(0, m_bgm->m_series, unkC4650);
            unkC4648->printIndex(1, m_bgm->m_msgIndex, unkC4654);
            int playing = g_sndSystem->getBGMId();
            if (playing == m_bgm->m_playId) unk7D554[65]->setFrameVisible(1.0f);
            else unk7D554[65]->setFrameVisible(0.0f);
            break;
        }
        }
    } else {
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        int start = pressed & gfPadButtons::Start;
        if (start && unkC4644 < 4) {
            unkC4644 = 4;
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk7D554[65]->setFrameNode(1.0f + unkC4644);
        } else if (start || (pressed & gfPadButtons::A)) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            gmStageEditData* data;
            switch (unkC4644) {
            case 0:
                m_state = 14;
                memcpy(unkC46F5, m_name, sizeof(m_name));
                m_groups[4]->PushBack(unk7D554[66]->m_scnMdl, "pos01");
                m_thumbnail->changeAnimN(1, 0x11, true, false);
                unkC4648->setFontColor(2, 0x40, 0x40, 0x40, 0xFF);
                unkC4648->printIndex(2, 3, NULL);
                m_nameEntry.init(NULL, unk7D67C[4], unk7D554[67], &unk7D554[68], unk7D554[73], NULL, 0, NULL, 0, false);
                m_nameEntry.m_padNo = gmGetMenuDecisionPad();
                unk7D554[67]->setFrameVisible(2.0f);
                m_nameEntry.open(m_name, unkC46F5, 0x10);
                break;
            case 1:
                m_state = 15;
                memcpy(unkC46F5, m_comment, sizeof(m_comment));
                m_groups[4]->PushBack(unk7D554[66]->m_scnMdl, "pos02");
                m_thumbnail->changeAnimN(3, 0x11, true, false);
                unkC4648->setFontColor(2, 0x40, 0x40, 0x40, 0xFF);
                unkC4648->printIndex(2, 3, NULL);
                m_nameEntry.init(NULL, unk7D67C[4], unk7D554[67], &unk7D554[68], unk7D554[73], NULL, 0, NULL, 0, true);
                unk7D554[67]->setFrameVisible(1.0f);
                m_nameEntry.open(m_comment, unkC46F5, 0x14);
                break;
            case 2:
                unkC4644 = 3;
                unk7D554[65]->setFrameNode(1.0f + unkC4644);
                break;
            case 3: {
                u32 id = m_bgm->m_playId;
                if (unkC46F4) {
                    u32 playing = g_sndSystem->getBGMId();
                    g_sndSystem->stopBGM(0);
                    g_sndSystem->playBGM(9999, 0, true);
                    if (playing == id) {
                        unkC46F4 = false;
                        unk7D554[65]->setFrameVisible(0.0f);
                    } else {
                        g_sndSystem->stopBGM(0);
                        g_sndSystem->playBGM(id, 0, true);
                        unk7D554[65]->setFrameVisible(1.0f);
                    }
                } else {
                    g_sndSystem->stopBGM(0);
                    g_sndSystem->playBGM(id, 0, true);
                    unkC46F4 = true;
                    unk7D554[65]->setFrameVisible(1.0f);
                }
                break;
            }
            case 4:
                m_state = 16;
                data = g_GameGlobal->m_stageEditData;
                data->m_unk18 = m_bgm->m_playId;
                Message::utf8to16((wchar_t*)&data->m_unk1A[2], m_name);
                Message::utf8to16((wchar_t*)data->m_unk2470, m_comment);
                memcpy(unkC4750->m_data + 0xA, data->m_unk2470, 0x28);
                unkC4750->setData(data, 0x2470);
                unkC4748 = IfSnapSaveTask::create(&unk7D698, &unk7D6A0, unkC4658, unkC474C, 0x1E, unkC4750, m_thumbnailData, Heaps::HeapType(0x2A),
                                                  Heaps::HeapType(0x2B), Heaps::HeapType(0xFF));
                g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(unkC474C));
                break;
            }
        } else if (pressed & gfPadButtons::B) {
            m_state = 10;
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            if (unkC46F4) {
                g_sndSystem->stopBGM(0);
                g_sndSystem->playBGM(9999, 0, true);
                unkC46F4 = false;
            }
            gfSceneRoot* root = g_gfSceneRoot;
            root->unk38C[8].unk4->Remove(unk7D67C[4]);
            root->add((gfSceneRoot::LayerType)2, m_testModel->m_scnMdl);
            root->add((gfSceneRoot::LayerType)2, unk7D67C[3]);
            root->add(gfSceneRoot::Layer_Info, unk7D67C[0]);
            root->add(gfSceneRoot::Layer_Info, unk7D67C[2]);
            for (u32 i = 0; i < 4; ++i) {
                root->add(gfSceneRoot::Layer_Info, m_scrollArrows[i]->m_scnMdl);
            }
            g_GameGlobal->m_stageEditData->m_unk18 = m_bgm->m_playId;
        }
    }
}

// The keyboard for the name (state 14) or the comment of the stage.
void muStageEditUI::calcSaveInput() {
    gfPadStatus status;
    char* text;
    int line;
    int size;
    int anim;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 1);
    if (m_state == 14) {
        text = m_name;
        line = 0;
        size = sizeof(m_name);
        anim = 2;
    } else {
        text = m_comment;
        line = 1;
        size = sizeof(m_comment);
        anim = 4;
    }
    switch (m_nameEntry.main(&status, unkC46F5, true, true)) {
    case 0:
        memcpy(text, unkC46F5, size);
    case 1:
        if (strlen(text) != 0) {
            unkC464C->printData(line, text, strlen(text));
        }
        m_groups[4]->Remove(unk7D554[66]->m_scnMdl);
        m_thumbnail->changeAnimN(anim, 0x11, true, false);
        unkC4648->setFontColor(2, 0xFF, 0xFF, 0xFF, 0xFF);
        unkC4648->printIndex(2, 3, NULL);
        m_state = 13;
        m_nameEntry.close();
        break;
    case 2:
        strlen(unkC46F5);
        unkC464C->printData(line, unkC46F5, strlen(unkC46F5));
        unk7D554[66]->setFrameNode(m_nameEntry.m_caret);
        break;
    }
}

// Puts the frame of the grid cursor around the part that is picked, in the middle of the screen.
void muStageEditUI::setGridPartsCursor(int show) {
    Vec3f corner;
    Vec3f center;
    corner.m_x = corner.m_y = corner.m_z = 0.0f;
    center.m_x = center.m_y = center.m_z = 0.0f;
    if (show) {
        const char* names[3] = { "syou", "chu", "dai" };
        m_gridGroup->PushBack(m_gridPart->m_scnMdl, names[m_stageSize]);
    }
    float width;
    float height;
    MirrorState mirror = unk7D168;
    muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][m_paletteSelection]];
    switch (unk7D16C) {
    case 0:
        width = data->m_width;
        height = data->m_height;
        break;
    case 1:
        width = data->unk36;
        height = data->unk35;
        break;
    case 2:
        width = data->unk3A;
        height = data->unk39;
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
    m_partSize.m_x = width;
    m_partSize.m_y = height;
    width *= 2.0f;
    height *= 2.0f;
    corner.m_x = -width;
    corner.m_y = height;
    m_gridPart->setPos(&corner, "pos00");
    corner.m_x = width;
    corner.m_y = height;
    m_gridPart->setPos(&corner, "pos01");
    corner.m_x = -width;
    corner.m_y = -height;
    m_gridPart->setPos(&corner, "pos02");
    corner.m_x = width;
    corner.m_y = -height;
    m_gridPart->setPos(&corner, "pos03");
    if ((int)width % 4) center.m_x = 2.0f;
    if ((int)height % 4) center.m_y = -2.0f;
    float cell = 4.0f * g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
    int count = 0;
    double absoluteX = __fabs(m_gridTranslation.m_x);
    const float& roundedX = absoluteX; // MATCH-ONLY: the reference keeps the double in a register of its own.
    float distance = roundedX;
    while (distance > cell) {
        distance -= cell;
        count++;
    }
    if (distance > cell / 2.0f) count++;
    if (m_gridTranslation.m_x < 0.0f) {
        center.m_x += 4.0f * count;
        m_partCell.m_x = count;
    } else {
        center.m_x -= 4.0f * count;
        m_partCell.m_x = -count;
    }
    count = 0;
    double absoluteY = __fabs(m_gridTranslation.m_y);
    distance = absoluteY;
    while (distance > cell) {
        distance -= cell;
        count++;
    }
    if (distance > cell / 2.0f) count++;
    if (m_gridTranslation.m_y < 0.0f) {
        center.m_y += 4.0f * count;
        m_partCell.m_y = count;
    } else {
        center.m_y -= 4.0f * count;
        m_partCell.m_y = -count;
    }
    m_gridPart->setTrans(&center);
}

// The bar with the cost of the whole stage; withPart: the part that is held (or picked in the palette) is added to it.
int muStageEditUI::setTotalCostBar(int withPart, int cost) {
    float limits[3] = { 8000.0f, 8000.0f, 8000.0f };
    Vec3f position;
    int result = 1;
    unk7D554[18]->getPos(&position, "pos00");
    position.m_x = 18.0f * (u32)m_totalCost / limits[m_stageSize];
    unk7D554[18]->setPos(&position, "pos00");
    unk7D554[17]->getPos(&position, "pos00");
    if (withPart) {
        if (cost == 0) {
            MirrorState mirror = unk7D168;
            muStageEditDataManager::Data* data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][m_paletteSelection]];
            cost = 0;
            PartsSize size = static_cast<PartsSize>(unk7D16C);
            switch (size) {
            case 0: cost = data->m_cost[0]; break;
            case 1: cost = data->m_cost[1]; break;
            case 2: cost = data->m_cost[2]; break;
            }
        }
        position.m_x = 18.0f * (u32)(m_totalCost + (u16)cost) / limits[m_stageSize];
        if ((u32)(m_totalCost + (u16)cost) > limits[m_stageSize]) {
            unk7D554[18]->setFrameVisible(1.0f);
            result = 0;
        } else {
            unk7D554[18]->setFrameVisible(0.0f);
        }
    } else {
        position.m_x = 0.0f;
        if ((u32)m_totalCost > limits[m_stageSize]) {
            unk7D554[18]->setFrameVisible(1.0f);
            result = 0;
        } else {
            unk7D554[18]->setFrameVisible(0.0f);
        }
    }
    unk7D554[17]->setPos(&position, "pos00");
    return result;
}

// Puts the model of the held part on the cursor (no data: the part that is picked in the palette).
void muStageEditUI::setPartsModel(muStageEditDataManager::Data* data, int size) {
    Vec3f scale(1.0f, 1.0f, 1.0f);
    float x;
    float y;
    scale /= 5.0f;
    if (data == NULL) {
        MirrorState mirror = unk7D168;
        data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][m_paletteSelection]];
    }
    if (size == 3) {
        size = unk7D16C;
    }
    switch (size) {
    case 0:
        x = 1.0f;
        y = x;
        break;
    case 1:
        x = (float)data->unk36 / (float)data->m_width;
        y = (float)data->unk35 / (float)data->m_height;
        break;
    case 2:
        x = (float)data->unk3A / (float)data->m_width;
        y = (float)data->unk39 / (float)data->m_height;
        break;
    }
    scale.m_x *= x;
    scale.m_y *= y;
    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
    Vec3f position;
    position = m_gridPart->m_trans;
    if (data->unk2B == 2 || data->unk2B == 5) {
        position.m_y -= 2.0f;
    }
    unkBC2A8[m_settingDataNum]->setTrans(&position);
}

// A part is held: it moves over the grid, gets another size, is put down, copied, thrown away or put back.
void muStageEditUI::calcPutSel() {
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    int moved = 0;
    int leave = 0;
    gfPadStatus status;
    Vec3f points[5];
    Vec3f move;
    Vec3f position;
    Vec3f offset;
    Vec2f start;
    char name[8];
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status, 0);
    move.m_x = move.m_y = move.m_z = 0.0f;
    int left;
    int right;
    int top;
    int bottom;
    bottom = m_partSize.m_y / 2.0f;
    top = bottom;
    right = m_partSize.m_x / 2.0f;
    left = right;
    if ((int)m_partSize.m_y % 2 == 1) bottom++;
    if ((int)m_partSize.m_x % 2 == 1) right++;
    u32 repeated = status.m_buttonsPressedThisFrame2.bits;
    if (repeated & gfPadButtons::DUp) {
        if (m_partCell.m_y + top < halfRows) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            m_partCell.m_y += 1.0f;
            move.m_y = 4.0f;
        }
    } else if (repeated & gfPadButtons::DRight) {
        if ((m_stageSize == 1 && m_partCell.m_y - bottom > -halfRows - 1) || (m_stageSize != 1 && m_partCell.m_y - bottom > -halfRows)) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            m_partCell.m_y -= 1.0f;
            move.m_y = -4.0f;
        } else {
            position = m_gridPart->m_trans;
            position *= g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
            unk7D554[0]->getPos(&offset, "pos07");
            position += m_gridTranslation;
            position += offset;
            for (u32 i = 3; i < 8; ++i) {
                sprintf(name, "col%d", i);
                unk7D554[0]->getPos(&points[i - 3], name);
            }
            if (position.m_x > points[1].m_x) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                if (position.m_x <= points[2].m_x) {
                    if (m_zoomLevel == 0) unk7D554[14]->changeAnimN(2, 0x11, true, false);
                    else unk7D554[14]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 3;
                } else if (position.m_x <= points[3].m_x) {
                    if (m_zoomLevel == g_stageEditMaxZoom[m_stageSize]) unk7D554[13]->changeAnimN(2, 0x11, true, false);
                    else unk7D554[13]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 4;
                } else if (position.m_x <= points[4].m_x) {
                    unk7D554[15]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 5;
                } else {
                    unk7D554[16]->changeAnimN(1, 0x11, true, false);
                    m_hoverButton = 6;
                    unk7D554[16]->setFrameVisible(unkC44D4);
                }
                if (m_state == 6) m_state = 11;
                else m_state = 12;
                m_gridPart->changeAnimN(3, 0x12, true, false);
            }
        }
    } else if (repeated & gfPadButtons::DLeft) {
        if (m_partCell.m_x - left > -halfColumns) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            m_partCell.m_x -= 1.0f;
            move.m_x = -4.0f;
        }
    } else if (repeated & gfPadButtons::DDown) {
        if (m_partCell.m_x + right < halfColumns) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            moved = 1;
            m_partCell.m_x += 1.0f;
            move.m_x = 4.0f;
        }
    } else {
        u32 pressed = status.m_buttonsPressedThisFrame.bits;
        if (pressed & gfPadButtons::B) {
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            if (m_state == 6) {
                m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                delete unkBC2A8[m_settingDataNum];
                unkBC2A8[m_settingDataNum] = NULL;
                leave = 1;
                m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
                setTotalCostBar(1, 0);
                setGridPartsCursor(0);
            } else {
                m_state = 4;
                leave = 1;
                start = unkC44D8;
                if (unkC44F8 != unkBC2A0) {
                    Vec3f position;
                    Vec3f scale;
                    position = unkBC2A8[m_settingDataNum]->m_trans;
                    scale = unkBC2A8[m_settingDataNum]->getObjScale();
                    m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                    delete unkBC2A8[m_settingDataNum];
                    unkBC2A8[m_settingDataNum] = NULL;
                    unkBC29C = unkC4758->getDataId(unkBC29C)->unk30;
                    unkBC2A0 = !unkBC2A0;
                    unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                    Unk508 names = lbl_5_data_508;
                    m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names.unk0[m_stageSize]);
                    unkBC2A8[m_settingDataNum]->setTrans(&position);
                    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
                }
                while (unkC44F4 != unkC44D4) changeSizeSelParts(unkBC29C, 1);
                m_partCell = unkC44D8;
                muStageEditDataManager::Data* data = unkC4758->getDataId(unkBC29C);
                setPartsGrid(data);
                m_settingDataNum++;
                unkC4588 = Action_None;
                unk7D554[12]->changeAnimN(0, 0x11, true, false);
                if (data->unk42 <= 1) unk100++;
                setPartsPut((int)start.m_x + halfColumns, halfRows - (int)start.m_y);
                if (unkBC2A8[m_settingDataNum - 1] != NULL) unkBC2A8[m_settingDataNum - 1]->setTrans(&unkC44E8);
                m_state = 7;
                setScaleGrid(1);
                m_state = 4;
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else if (pressed & gfPadButtons::X) {
            if (m_state == 7) {
                g_sndSystem->playSE((SndID)0x1DA0, -1, 0, 0, -1);
                unkF4 = true;
                leave = 1;
                start = m_partCell;
                unkC4758->getDataId(unkBC29C);
                unkC4588 = Action_Undo;
                unkC4500 = 2;
                // MATCH-ONLY: the original copies the vector as floats and the rest of the record as words.
                unkC4504[0].unk00 = unkC4504[2].unk00;
                __memcpy(&unkC4504[0].unk0C, &unkC4504[2].unk0C, sizeof(Unk7DA98));
                m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                delete unkBC2A8[m_settingDataNum];
                unkBC2A8[m_settingDataNum] = NULL;
                m_gridGroup->Remove(m_gridPart->m_scnMdl);
                unk7D554[1]->setFrameVisible(0.0f);
                setTotalCostBar(0, 0);
                if (setPartsPut((int)start.m_x + halfColumns, halfRows - (int)start.m_y)) {
                    if (unkBC298) {
                        m_gridPart->changeAnimN(0, 0x12, true, false);
                        unkBC298 = 0;
                    }
                } else {
                    m_gridGroup->Remove(m_gridPart->m_scnMdl);
                    unk7D554[1]->setFrameVisible(0.0f);
                }
            }
        } else if (pressed & gfPadButtons::Z) {
            if (unkBC298 == 1 && m_state == 6) {
                g_sndSystem->playSE((SndID)0x1D93, -1, 0, 0, -1);
                unkF4 = true;
                muStageEditDataManager::Data* data = unkC4758->getDataId(unkBC29C);
                setPartsGrid(data);
                unkC4588 = Action_Undo;
                unkC4500 = 1;
                unkC4504[0].unk00 = unkBC2A8[m_settingDataNum]->m_trans;
                unkC4504[0].unk0C.unk00 = data->m_id;
                unkC4504[0].unk0C.unk04 = unkC44D4;
                unkC4504[0].unk0C.unk08 = unkBC2A0;
                unkC4504[0].unk0C.unk0C = unkBC2A4;
                unkC4504[0].unk0C.unk10 = m_partCell;
                unkC4504[0].unk0C.unk18 = m_partSize;
                unk7D554[12]->changeAnimN(0, 0x11, true, false);
                m_settingDataNum++;
                if (data->unk42 <= 1) unk100++;
                int cost = 0;
                switch (unkC44D4) {
                case 0: cost = data->m_cost[0]; break;
                case 1: cost = data->m_cost[1]; break;
                case 2: cost = data->m_cost[2]; break;
                }
                setTotalCostBar(1, cost);
                unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                const char* names[3] = { "syou", "chu", "dai" };
                m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names[m_stageSize]);
                setPartsModel(data, unkC44D4);
                int isFree;
                {
                    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
                    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
                    u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
                    u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
                    u32 column;
                    u32 row;
                    for (row = 0; row < m_partSize.m_y; ++row) {
                        for (column = 0; column < m_partSize.m_x; ++column) {
                            if (unk7D6A8[top + row][left + column] != -1) {
                                isFree = 0;
                                goto checked4;
                            }
                        }
                    }
                    isFree = 1;
                }
checked4:
                if (isFree && unk7D554[18]->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
                    if (unkBC298 != 1) {
                        m_gridPart->changeAnimN(1, 0x12, true, false);
                        unkBC298 = 1;
                        unk7D554[1]->setFrameMatCol(0.0f);
                    }
                } else if (unkBC298 != 2) {
                    m_gridPart->changeAnimN(2, 0x12, true, false);
                    unkBC298 = 2;
                    unk7D554[1]->setFrameMatCol(1.0f);
                }
                setScaleGrid(1);
                {
                    for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                        for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                            if (unk7D6A8[row][column] != -1) unkC3FA8[row][column]->setFrameVisible(1.0f);
                            else unkC3FA8[row][column]->setFrameVisible(0.0f);
                        }
                    }
                }
            } else if (m_state == 6) {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (pressed & gfPadButtons::A) {
            if (unkBC298 == 1) {
                unkF4 = true;
                leave = 1;
                start = m_partCell;
                g_sndSystem->playSE((SndID)0x1D93, -1, 0, 0, -1);
                muStageEditDataManager::Data* data = unkC4758->getDataId(unkBC29C);
                setPartsGrid(data);
                unkC4588 = Action_Undo;
                unkC4504[0].unk00 = unkBC2A8[m_settingDataNum]->m_trans;
                unkC4504[0].unk0C.unk00 = data->m_id;
                unkC4504[0].unk0C.unk0C = unkBC2A4;
                unkC4504[0].unk0C.unk04 = unkC44D4;
                unkC4504[0].unk0C.unk08 = unkBC2A0;
                unkC4504[0].unk0C.unk10 = m_partCell;
                unkC4504[0].unk0C.unk18 = m_partSize;
                if (m_state == 6) {
                    unkC4500 = 1;
                } else {
                    unkC4500 = 0;
                    unkC4504[1].unk00 = unkC44E8;
                    unkC4504[1].unk0C.unk00 = data->m_id;
                    unkC4504[1].unk0C.unk0C = unkBC2A4;
                    unkC4504[1].unk0C.unk04 = unkC44F4;
                    unkC4504[1].unk0C.unk08 = unkC44F8;
                    unkC4504[1].unk0C.unk10 = unkC44D8;
                    unkC4504[1].unk0C.unk18 = unkC44E0;
                }
                unk7D554[12]->changeAnimN(0, 0x11, true, false);
                unkC4588 = Action_Undo;
                m_settingDataNum++;
                unk7D554[12]->changeAnimN(0, 0x11, true, false);
                if (data->unk42 <= 1) unk100++;
                if (m_state != 6) {
                    unk7D554[1]->setFrameVisible(1.0f);
                    setTotalCostBar(0, 0);
                    m_gridPart->changeAnimN(0, 0x12, true, false);
                    unkBC298 = 0;
                }
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        }
    }
    if (moved) {
        MuObject* object = m_gridPart;
        position = object->m_trans;
        position += move;
        m_gridPart->setTrans(&position);
        if (unkBC2A8[m_settingDataNum] != NULL) {
            position = unkBC2A8[m_settingDataNum]->m_trans;
            position += move;
            unkBC2A8[m_settingDataNum]->setTrans(&position);
        }
        setScaleGrid(1);
        int isFree;
        {
            u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
            u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
            u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
            u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
            u32 column;
            u32 row;
            for (row = 0; row < m_partSize.m_y; ++row) {
                for (column = 0; column < m_partSize.m_x; ++column) {
                    if (unk7D6A8[top + row][left + column] != -1) {
                        isFree = 0;
                        goto checked5;
                    }
                }
            }
            isFree = 1;
        }
checked5:
        if (isFree && unk7D554[18]->m_modelAnim->m_anmObjVisRes->GetFrame() != 1.0f) {
            if (unkBC298 != 1) {
                m_gridPart->changeAnimN(1, 0x12, true, false);
                unkBC298 = 1;
                unk7D554[1]->setFrameMatCol(0.0f);
            }
        } else if (unkBC298 != 2) {
            m_gridPart->changeAnimN(2, 0x12, true, false);
            unkBC298 = 2;
            unk7D554[1]->setFrameMatCol(1.0f);
        }
    }
    if (leave) {
        unk7D554[0]->changeAnimN(2, 0x11, true, false);
        calcMoveGrid(0);
        {
            for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                    unkC3FA8[row][column]->setFrameVisible(0.0f);
                }
            }
        }
        if (m_state == 6) {
            m_state = 1;
            m_paletteGroup->PushBack(m_paletteCursor->m_scnMdl, "pos00");
            setTotalCostBar(1, 0);
            setGridPartsCursor(0);
            m_gridPart->changeAnimN(3, 0x12, true, false);
            unkBC298 = 3;
        } else {
            m_state = 4;
            position.m_y = 4.0f * start.m_y - 4.0f;
            position.m_x = 4.0f + 4.0f * start.m_x;
            position.m_z = 0.0f;
            position *= g_stageEditBaseScale[m_stageSize] * g_stageEditZoomScale[m_stageSize][m_zoomLevel];
            position += m_gridTranslation;
            m_gridCursor->setTrans(&position);
            m_gridCell = (u32)(halfRows - start.m_y) * g_stageEditColumns[m_stageSize] + (u32)(start.m_x + halfColumns);
            m_groups[0]->PushBack(m_gridCursor->m_scnMdl, "pos07");
            for (u32 i = 0; i < 4; ++i) setGridScroll(i, 0);
        }
    }
}

// Puts the held part on the grid (no data: the part that is picked in the palette).
void muStageEditUI::setPartsGrid(muStageEditDataManager::Data* data) {
    MirrorState mirror;
    u32 halfRows = g_stageEditRows[m_stageSize] >> 1;
    u32 halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (data == NULL) {
        mirror = unk7D168;
        data = &unkC4758->m_data[unkC4758->m_table[m_paletteCategory][mirror][m_paletteSelection]];
    }
    unk7DA98[m_settingDataNum].unk00 = data->m_id;
    unk7DA98[m_settingDataNum].unk04 = unkC44D4;
    unk7DA98[m_settingDataNum].unk10 = m_partCell;
    unk7DA98[m_settingDataNum].unk18 = m_partSize;
    unk7DA98[m_settingDataNum].unk0C = unkBC2A4;
    unk7DA98[m_settingDataNum].unk08 = unkBC2A0;
    u32 left = (float)halfColumns + m_partCell.m_x - (float)(int)(m_partSize.m_x / 2.0f);
    u32 top = (float)halfRows - (m_partCell.m_y + (float)(int)(m_partSize.m_y / 2.0f));
    for (u32 row = 0; row < m_partSize.m_y; ++row) {
        for (u32 column = 0; column < m_partSize.m_x; ++column) {
            unk7D6A8[top + row][left + column] = m_settingDataNum;
        }
    }
    Vec2f size(m_partSize);
    switch (data->unk2B) {
    case 1:
        size.m_x -= 2.0f;
        size.m_y -= 2.0f;
        top++;
        left++;
        break;
    case 2:
        size.m_x -= 2.0f;
        size.m_y -= 1.0f;
        top++;
        left++;
        break;
    case 3:
        size.m_y -= 2.0f;
        top++;
        break;
    case 4:
        size.m_x -= 2.0f;
        left++;
        break;
    case 5:
        size.m_y -= 1.0f;
        top++;
        break;
    }
    for (u32 row = 0; row < size.m_y; ++row) {
        for (u32 column = 0; column < size.m_x; ++column) {
            unk7D8A0[top + row][left + column] = m_settingDataNum;
        }
    }
    switch (unkC44D4) {
    case 0: m_totalCost += data->m_cost[0]; break;
    case 1: m_totalCost += data->m_cost[1]; break;
    case 2: m_totalCost += data->m_cost[2]; break;
    }
    setTotalCostBar(0, 0);
}

// Moves the frame of the part cursor around the part that is put on the cell; 0 when the cell is empty.
int muStageEditUI::setPartsPut(int column, int row) {
    s16 index = unk7D6A8[row][column];
    if (index != -1) {
        Vec3f corner;
        Vec3f center;
        corner.m_x = corner.m_y = corner.m_z = 0.0f;
        center.m_x = center.m_y = center.m_z = 0.0f;
        float width = 2.0f * unk7DA98[index].unk18.m_x;
        float height = 2.0f * unk7DA98[index].unk18.m_y;
        corner.m_x = -width;
        corner.m_y = height;
        m_gridPart->setPos(&corner, "pos00");
        corner.m_x = width;
        corner.m_y = height;
        m_gridPart->setPos(&corner, "pos01");
        corner.m_x = -width;
        corner.m_y = -height;
        m_gridPart->setPos(&corner, "pos02");
        corner.m_x = width;
        corner.m_y = -height;
        m_gridPart->setPos(&corner, "pos03");
        if ((int)width % 4) center.m_x = 2.0f;
        if ((int)height % 4) center.m_y = -2.0f;
        center.m_x += 4.0f * unk7DA98[index].unk10.m_x;
        center.m_y += 4.0f * unk7DA98[index].unk10.m_y;
        m_gridPart->setTrans(&center);
        const char* names[3] = { "syou", "chu", "dai" };
        m_gridGroup->PushBack(m_gridPart->m_scnMdl, names[m_stageSize]);
        unk7D554[1]->setFrameVisible(1.0f);
        return 1;
    }
    return 0;
}

// Gives the held part its next size; keepInside: moves it so that it does not leave the grid.
void muStageEditUI::changeSizeSelParts(u32 id, int keepInside) {
    muStageEditDataManager::Data* data = unkC4758->getDataId(id);
    Vec3f corner;
    Vec3f center;
    u8 kind;
    float width;
    float height;
    int size = (unkC44D4 + 1) % 3;
    switch (unkC44D4) {
    case 0:
        size = 1;
        width = data->unk36;
        height = data->unk35;
        kind = data->unk34;
        break;
    case 1:
        size = 2;
        width = data->unk3A;
        height = data->unk39;
        kind = data->unk38;
        break;
    case 2:
        size = 0;
        kind = 1;
        width = data->m_width;
        height = data->m_height;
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
        unk7D554[16]->setFrameVisible(size);
        unkC44D4 = size;
        break;
    case 2: {
        unk7D554[16]->setFrameVisible(size);
        unkC44D4 = size;
        Vec3f scale;
        corner = unkBC2A8[m_settingDataNum]->m_trans;
        scale = unkBC2A8[m_settingDataNum]->getObjScale();
        m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
        delete unkBC2A8[m_settingDataNum];
        unkBC2A8[m_settingDataNum] = NULL;
        if (size == 1) unkBC29C = data->unk37;
        else unkBC29C = data->unk3B;
        unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
        const char* names[3] = { "syou", "chu", "dai" };
        m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names[m_stageSize]);
        unkBC2A8[m_settingDataNum]->setTrans(&corner);
        unkBC2A8[m_settingDataNum]->setObjScale(&scale);
        break;
    }
    }
    int left;
    int right;
    int bottom;
    int halfRows;
    int halfColumns;
    halfRows = g_stageEditRows[m_stageSize] >> 1;
    halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (keepInside) {
        right = width / 2.0f;
        left = right;
        if ((int)width % 2 == 1) right++;
        int change = width - m_partSize.m_x;
        int step = abs(change) / 2;
        if ((int)(float)__fabs(width) % 2 == 1 && change > 0) step++;
        if (change < 0) {
            m_partCell.m_x += step;
            if (m_partCell.m_x + right > halfColumns) {
                m_partCell.m_x -= m_partCell.m_x + right - halfColumns;
            }
        } else {
            m_partCell.m_x -= step;
            if (m_partCell.m_x - left < -halfColumns) {
                m_partCell.m_x += -halfColumns - (m_partCell.m_x - left);
            }
        }
        bottom = height / 2.0f;
        if ((int)height % 2 == 1) bottom++;
        change = height - m_partSize.m_y;
         if (change == -1) step = 1;
        else step = abs(change) / 2;
        if ((int)(float)__fabs(height) % 2 == 1 && change > 0) step--;
        if (change < 0) m_partCell.m_y -= step;
        else m_partCell.m_y += step;
        if (m_partCell.m_y - bottom < -halfRows) {
            m_partCell.m_y += -halfRows - (m_partCell.m_y - bottom);
        }
    }
    corner.m_x = corner.m_y = corner.m_z = 0.0f;
    center.m_x = center.m_y = center.m_z = 0.0f;
    m_partSize.m_x = width;
    m_partSize.m_y = height;
    width *= 2.0f;
    height *= 2.0f;
    corner.m_x = -width;
    corner.m_y = height;
    m_gridPart->setPos(&corner, "pos00");
    corner.m_x = width;
    corner.m_y = height;
    m_gridPart->setPos(&corner, "pos01");
    corner.m_x = -width;
    corner.m_y = -height;
    m_gridPart->setPos(&corner, "pos02");
    corner.m_x = width;
    corner.m_y = -height;
    m_gridPart->setPos(&corner, "pos03");
    if ((int)width % 4) center.m_x = 2.0f;
    if ((int)height % 4) center.m_y = -2.0f;
    center.m_x += 4.0f * m_partCell.m_x;
    center.m_y += 4.0f * m_partCell.m_y;
    m_gridPart->setTrans(&center);
    setPartsModel(data, unkC44D4);
    u16 cost = 0;
    switch (unkC44D4) {
    case 0: cost = data->m_cost[0]; break;
    case 1: cost = data->m_cost[1]; break;
    case 2: cost = data->m_cost[2]; break;
    }
    setTotalCostBar(1, cost);
    setScaleGrid(1);
}

// The names of the grid for each size of the stage.
Unk508 lbl_5_data_508 = { { "syou", "chu", "dai" } };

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
        unk110[i].unk10 = (float)halfColumns + unk7DA98[i].unk10.m_x;
        unk110[i].unk14 = (float)halfRows - unk7DA98[i].unk10.m_y;
        unk110[i].unk18 = unk7DA98[i].unk18.m_x;
        unk110[i].unk1C = unk7DA98[i].unk18.m_y;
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

// The models that show a button of the controller, and the animation of each.
Unk528 lbl_5_data_528 = { { { 10, 4 }, { 1, 4 }, { 12, 4 }, { 13, 4 }, { 14, 4 }, { 15, 4 }, { 11, 4 }, { 19, 4 } } };

// The held part flies from the palette to the grid; nonzero when it is there.
int muStageEditUI::calcPartsPalette2Grid() {
    if (unkC45A9) {
        int done = 0;
        Vec3f scale;
        scale = unkBC2A8[m_settingDataNum]->getObjScale();
        float next = (unkC459C.m_x - scale.m_x) / 4.0f;
        next = scale.m_x + next;
        float distance = unkC459C.m_x - next;
        distance = __fabs(distance);
        if (distance < 0.001f) {
            scale.m_x = unkC459C.m_x;
            done = 1;
        } else {
            scale.m_x = next;
        }
        next = (unkC459C.m_y - scale.m_y) / 4.0f;
        next = scale.m_y + next;
        distance = unkC459C.m_y - next;
        distance = __fabs(distance);
        if (distance < 0.001f) {
            scale.m_y = unkC459C.m_y;
        } else {
            scale.m_y = next;
            done = 0;
        }
        next = (unkC459C.m_z - scale.m_z) / 4.0f;
        next = scale.m_z + next;
        distance = unkC459C.m_z - next;
        distance = __fabs(distance);
        if (distance < 0.001f) {
            scale.m_z = unkC459C.m_z;
            if (done) unkC45A9 = false;
        } else {
            scale.m_z = next;
        }
        unkBC2A8[m_settingDataNum]->setObjScale(&scale);
    }
    if (unkC45A8) {
        int done = 0;
        Vec3f position;
        position = unkBC2A8[m_settingDataNum]->m_trans;
        float next = (unkC4590.m_x - position.m_x) / 4.0f;
        next = position.m_x + next;
        float distance = unkC4590.m_x - next;
        distance = __fabs(distance);
        if (distance < 0.05f) {
            position.m_x = unkC4590.m_x;
            done = 1;
        } else {
            position.m_x = next;
        }
        next = (unkC4590.m_y - position.m_y) / 4.0f;
        next = position.m_y + next;
        distance = unkC4590.m_y - next;
        distance = __fabs(distance);
        if (distance < 0.05f) {
            position.m_y = unkC4590.m_y;
            if (done) unkC45A8 = false;
        } else {
            position.m_y = next;
        }
        unkBC2A8[m_settingDataNum]->setTrans(&position);
    }
    if (!unkC45A9 && !unkC45A8) return 1;
    return 0;
}

// Undoes or repeats the last action on the grid; setDoAction does it for the models.
void muStageEditUI::calcDoAction(int pushed) {
    u32 left;
    u32 top;
    int halfRows = g_stageEditRows[m_stageSize] >> 1;
    int halfColumns = g_stageEditColumns[m_stageSize] >> 1;
    if (unkC4588 == Action_None) {
        g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
        return;
    }
    if (unkC4588 == Action_Undo) g_sndSystem->playSE((SndID)0x1D9E, -1, 0, 0, -1);
    else g_sndSystem->playSE((SndID)0x1D9F, -1, 0, 0, -1);
    m_partDragging = true;
    if (unkC4500 == 0) {
        m_settingDataNum--;
        if (unkC4588 == Action_Undo) {
            for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                    if (m_settingDataNum == unk7D6A8[row][column]) unk7D6A8[row][column] = -1;
                    if (m_settingDataNum == unk7D8A0[row][column]) unk7D8A0[row][column] = -1;
                }
            }
            left = (float)halfColumns + unkC4504[1].unk0C.unk10.m_x - (float)(int)(unkC4504[1].unk0C.unk18.m_x / 2.0f);
            top = (float)halfRows - (unkC4504[1].unk0C.unk10.m_y + (float)(int)(unkC4504[1].unk0C.unk18.m_y / 2.0f));
            for (u32 row = 0; row < unkC4504[1].unk0C.unk18.m_y; ++row) {
                for (u32 column = 0; column < unkC4504[1].unk0C.unk18.m_x; ++column) {
                    unk7D6A8[top + row][left + column] = m_settingDataNum;
                }
            }
            Vec2f size(unkC4504[1].unk0C.unk18);
            switch (unkC4758->getDataId(unkC4504[1].unk0C.unk00)->unk2B) {
                case 1:
                size.m_x -= 2.0f;
                size.m_y -= 2.0f;
                left++;
                top++;
                break;
                case 2:
                size.m_x -= 2.0f;
                size.m_y -= 1.0f;
                left++;
                top++;
                break;
                case 3:
                size.m_y -= 2.0f;
                top++;
                break;
                case 4:
                size.m_x -= 2.0f;
                left++;
                break;
                case 5:
                size.m_y -= 1.0f;
                top++;
                break;
            }
            for (u32 row = 0; row < size.m_y; ++row) {
                for (u32 column = 0; column < size.m_x; ++column) {
                    unk7D8A0[top + row][left + column] = m_settingDataNum;
                }
            }
            m_partCell = unkC4504[1].unk0C.unk10;
            m_partSize = unkC4504[1].unk0C.unk18;
            memcpy(&unk7DA98[m_settingDataNum], &unkC4504[1].unk0C, sizeof(Unk7DA98));
            m_gridCell = (halfRows - (int)unkC4504[1].unk0C.unk10.m_y) * g_stageEditColumns[m_stageSize] + ((int)unkC4504[1].unk0C.unk10.m_x + halfColumns);
        } else {
            for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
                for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                    if (m_settingDataNum == unk7D6A8[row][column]) unk7D6A8[row][column] = -1;
                    if (m_settingDataNum == unk7D8A0[row][column]) unk7D8A0[row][column] = -1;
                }
            }
            left = (float)halfColumns + unkC4504[0].unk0C.unk10.m_x - (float)(int)(unkC4504[0].unk0C.unk18.m_x / 2.0f);
            top = (float)halfRows - (unkC4504[0].unk0C.unk10.m_y + (float)(int)(unkC4504[0].unk0C.unk18.m_y / 2.0f));
            for (u32 row = 0; row < unkC4504[0].unk0C.unk18.m_y; ++row) {
                for (u32 column = 0; column < unkC4504[0].unk0C.unk18.m_x; ++column) {
                    unk7D6A8[top + row][left + column] = m_settingDataNum;
                }
            }
            Vec2f size(unkC4504[0].unk0C.unk18);
            switch (unkC4758->getDataId(unkC4504[0].unk0C.unk00)->unk2B) {
                case 1:
                size.m_x -= 2.0f;
                size.m_y -= 2.0f;
                left++;
                top++;
                break;
                case 2:
                size.m_x -= 2.0f;
                size.m_y -= 1.0f;
                left++;
                top++;
                break;
                case 3:
                size.m_y -= 2.0f;
                top++;
                break;
                case 4:
                size.m_x -= 2.0f;
                left++;
                break;
                case 5:
                size.m_y -= 1.0f;
                top++;
                break;
            }
            for (u32 row = 0; row < size.m_y; ++row) {
                for (u32 column = 0; column < size.m_x; ++column) {
                    unk7D8A0[top + row][left + column] = m_settingDataNum;
                }
            }
            m_partCell = unkC4504[0].unk0C.unk10;
            m_partSize = unkC4504[0].unk0C.unk18;
            memcpy(&unk7DA98[m_settingDataNum], &unkC4504[0].unk0C, sizeof(Unk7DA98));
            m_gridCell = (halfRows - (int)unkC4504[0].unk0C.unk10.m_y) * g_stageEditColumns[m_stageSize] + ((int)unkC4504[0].unk0C.unk10.m_x + halfColumns);
        }
        m_settingDataNum++;
        if (unkC4588 != Action_Undo) {
            if (pushed) unk7D554[12]->changeAnimN(1, 0x11, true, false);
            else unk7D554[12]->changeAnimN(0, 0x11, true, false);
        } else {
            if (pushed) unk7D554[12]->changeAnimN(3, 0x11, true, false);
            else unk7D554[12]->changeAnimN(2, 0x11, true, false);
        }
    } else if ((unkC4588 == Action_Undo && unkC4500 == 1) || (unkC4588 == Action_Redo && unkC4500 == 2)) {
        for (u32 row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
            for (u32 column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
                if (m_settingDataNum - 1 == unk7D6A8[row][column]) unk7D6A8[row][column] = -1;
                if (m_settingDataNum - 1 == unk7D8A0[row][column]) unk7D8A0[row][column] = -1;
            }
        }
        m_partCell = unkC4504[0].unk0C.unk10;
        m_partSize = unkC4504[0].unk0C.unk18;
        if (unkC4588 != Action_Undo) {
            if (pushed) unk7D554[12]->changeAnimN(1, 0x11, true, false);
            else unk7D554[12]->changeAnimN(0, 0x11, true, false);
        } else {
            if (pushed) unk7D554[12]->changeAnimN(3, 0x11, true, false);
            else unk7D554[12]->changeAnimN(2, 0x11, true, false);
        }
        m_gridCell = (halfRows - (int)unkC4504[0].unk0C.unk10.m_y) * g_stageEditColumns[m_stageSize] + ((int)unkC4504[0].unk0C.unk10.m_x + halfColumns);
    } else {
        unkC44D4 = unkC4504[0].unk0C.unk04;
        m_partCell = unkC4504[0].unk0C.unk10;
        m_partSize = unkC4504[0].unk0C.unk18;
        unkBC2A4 = unkC4504[0].unk0C.unk0C;
        unkBC2A0 = unkC4504[0].unk0C.unk08;
        setPartsGrid(unkC4758->getDataId(unkC4504[0].unk0C.unk00));
        m_gridCell = (halfRows - (int)unkC4504[0].unk0C.unk10.m_y) * g_stageEditColumns[m_stageSize] + ((int)unkC4504[0].unk0C.unk10.m_x + halfColumns);
        if (unkC4588 != Action_Undo) {
            if (pushed) unk7D554[12]->changeAnimN(1, 0x11, true, false);
            else unk7D554[12]->changeAnimN(0, 0x11, true, false);
        } else {
            if (pushed) unk7D554[12]->changeAnimN(3, 0x11, true, false);
            else unk7D554[12]->changeAnimN(2, 0x11, true, false);
        }
    }
    u32 rows = m_gridCell / g_stageEditColumns[m_stageSize];
    int x = m_gridCell % g_stageEditColumns[m_stageSize] - (g_stageEditColumns[m_stageSize] >> 1);
    int y = (g_stageEditRows[m_stageSize] >> 1) - rows;
    setScaleGrid(1);
    if (m_previousState == 4) {
        const char* names[3] = { "syou", "chu", "dai" };
        Vec3f scale;
        unk7D554[2]->getAnimScale(&scale, names[m_stageSize]);
        Vec3f grid;
        Vec3f position;
        position.m_x = 4.0f * (x + 1);
        position.m_y = 4.0f * (y - 1);
        position.m_z = 0.0f;
        position *= scale.m_x;
        MuObject* object = m_grid;
        grid = object->m_trans;
        position += grid;
        MuObject* cursor = m_gridCursor;
        cursor->setTrans(&position);
        if (cursor->m_scnMdl->m_parent == NULL) m_groups[0]->PushBack(cursor->m_scnMdl, "pos07");
        if (setPartsPut(x + halfColumns, halfRows - y)) {
            if (unkBC298) {
                m_gridPart->changeAnimN(0, 0x12, true, false);
                unkBC298 = 0;
            }
        } else {
            m_gridGroup->Remove(m_gridPart->m_scnMdl);
            unk7D554[1]->setFrameVisible(0.0f);
        }
    }
}

// Undoes the last action, or does it again.
void muStageEditUI::setDoAction() {
    if (unkC4588 != Action_None) {
        m_partDragging = false;
        if (unkC4500 == 0) {
            m_settingDataNum--;
            if (unkC4504[0].unk0C.unk08 != unkC4504[1].unk0C.unk08) {
                {
                    Vec3f position;
                    Vec3f scale;
                    position = unkBC2A8[m_settingDataNum]->m_trans;
                    scale = unkBC2A8[m_settingDataNum]->getObjScale();
                    m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
                    delete unkBC2A8[m_settingDataNum];
                    unkBC2A8[m_settingDataNum] = NULL;
                    unkBC29C = unkC4758->getDataId(unkBC29C)->unk30;
                    unkBC2A0 = !unkBC2A0;
                    unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkBC2A0][unkBC2A4], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
                    Unk508 names = lbl_5_data_508;
                    m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names.unk0[m_stageSize]);
                    unkBC2A8[m_settingDataNum]->setTrans(&position);
                    unkBC2A8[m_settingDataNum]->setObjScale(&scale);
                }
            }
            Unk7DA98* to = &unkC4504[0].unk0C;
            Unk7DA98* from = &unkC4504[1].unk0C;
            if (unkC4588 != Action_Undo) {
                Unk7DA98* swapped = from;
                from = to;
                to = swapped;
            }
            unkC44D4 = to->unk04;
            while (unkC44D4 != from->unk04) {
                changeSizeSelParts(from->unk00, 0);
            }
            muStageEditDataManager::Data* fromData = unkC4758->getDataId(from->unk00);
            muStageEditDataManager::Data* toData = unkC4758->getDataId(to->unk00);
            u16 fromCost = 0;
            switch (from->unk04) {
            case 0: fromCost = fromData->m_cost[0]; break;
            case 1: fromCost = fromData->m_cost[1]; break;
            case 2: fromCost = fromData->m_cost[2]; break;
            }
            u16 toCost = 0;
            switch (to->unk04) {
            case 0: toCost = toData->m_cost[0]; break;
            case 1: toCost = toData->m_cost[1]; break;
            case 2: toCost = toData->m_cost[2]; break;
            }
            m_totalCost += fromCost - toCost;
            setTotalCostBar(0, 0);
            Vec3f position = unkC4588 == Action_Undo ? unkC4504[1].unk00 : unkC4504[0].unk00;
            unkC4588 = unkC4588 == Action_Undo ? Action_Redo : Action_Undo;
            unkBC2A8[m_settingDataNum]->setTrans(&position);
            m_settingDataNum++;
        } else if ((unkC4588 == Action_Undo && unkC4500 == 1) || (unkC4588 == Action_Redo && unkC4500 == 2)) {
            m_settingDataNum--;
            muStageEditDataManager::Data* data = unkC4758->getDataId(unkC4504[0].unk0C.unk00);
            if (data->unk42 <= 1) unk100--;
            m_gridGroup->Remove(unkBC2A8[m_settingDataNum]->m_scnMdl);
            delete unkBC2A8[m_settingDataNum];
            unkBC2A8[m_settingDataNum] = NULL;
            unkC4588 = unkC4588 == Action_Undo ? Action_Redo : Action_Undo;
            u16 cost = 0;
            switch (unkC4504[0].unk0C.unk04) {
            case 0: cost = data->m_cost[0]; break;
            case 1: cost = data->m_cost[1]; break;
            case 2: cost = data->m_cost[2]; break;
            }
            m_totalCost -= cost;
        } else {
            unkBC2A8[m_settingDataNum] = MuObject::create(&unkC43A0[unkC4504[0].unk0C.unk08][unkC4504[0].unk0C.unk0C], 0x11, &unkC44C0, 0, Heaps::MenuInstance);
            const char* names[3] = { "syou", "chu", "dai" };
            m_gridGroup->PushBack(unkBC2A8[m_settingDataNum]->m_scnMdl, names[m_stageSize]);
            setPartsModel(unkC4758->getDataId(unkC4504[0].unk0C.unk00), unkC4504[0].unk0C.unk04);
            unkBC2A8[m_settingDataNum]->setTrans(&unkC4504[0].unk00);
            unkC4588 = unkC4588 == Action_Undo ? Action_Redo : Action_Undo;
            m_settingDataNum++;
            if (unkC4758->getDataId(unkC4504[0].unk0C.unk00)->unk42 <= 1) unk100++;
        }
        if (m_previousState == 1) setTotalCostBar(1, 0);
        else setTotalCostBar(0, 0);
    }
}

// Where the four players appear: the columns with free space above a part that are the closest to the wanted ones.
Vec2f* muStageEditUI::getCharaAppearPos() {
    const u32& columns = g_stageEditColumns[m_stageSize];
    const u32& rowCount = g_stageEditRows[m_stageSize];
    int wanted[4] = { -4, -1, 2, 5 };
    const int& halfColumns = columns >> 1;
    const int& halfRows = rowCount >> 1;
    int rows[18];
    Vec2f positions[4];
    u32 column; int x; u32 row; int freeRow; int found; int i; int distance;
    for (i = 0; i < 18; ++i) rows[i] = -2;
    for (i = 0; i < 4; ++i) wanted[i] += halfColumns;
    for (column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
        freeRow = -1;
        for (row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
            s16 index = unk7D8A0[row][column];
            if (index != -1) {
                muStageEditDataManager::Data* data = unkC4758->getDataId(unk7DA98[index].unk00);
                u16 category = data->unk42;
                u32 kind = data->m_id / 10;
                if (kind == 91 || kind == 92 || kind == 93 || kind == 99) {
                    category = 4;
                } else if (kind - 95 <= 2) {
                    category = 0;
                }
                if (category <= 1) {
                    if ((int)(row - 1) == freeRow) {
                        rows[column] = row - 1;
                        break;
                    }
                } else if (category == 4) {
                    freeRow = row;
                }
            } else {
                freeRow = row;
            }
        }
    }
    for (i = 0; i < 4; ++i) {
        found = 0;
        for (x = 0; x < halfColumns * 2; ++x) {
            if (rows[x] != -2) {
                if (!found) {
                    float y = rows[x];
                    positions[i].m_x = x;
                    positions[i].m_y = y;
                    distance = abs(wanted[i] - x);
                    found = 1;
                } else if (distance > abs(wanted[i] - x)) {
                    const int* cell = &rows[x];
                    float y = *cell;
                    positions[i].m_x = x;
                    positions[i].m_y = y;
                    distance = abs(wanted[i] - x);
                }
            }
        }
        rows[(int)positions[i].m_x] = -2;
    }
    for (i = 0; i < 4; ++i) {
        unk6D710[i].m_x = positions[i].m_x - (float)halfColumns;
        unk6D710[i].m_y = (float)halfRows - positions[i].m_y;
    }
    return unk6D710;
}

// HYPOTHESIS: nonzero when at least four columns have a solid part with free space above it.
int muStageEditUI::isStageFix() {
    u32 column;
    u32 row;
    int count = 0;
    int freeRow;
    for (column = 0; column < g_stageEditColumns[m_stageSize]; ++column) {
        freeRow = -1;
        for (row = 0; row < g_stageEditRows[m_stageSize]; ++row) {
            s16 index = unk7D8A0[row][column];
            if (index != -1) {
                muStageEditDataManager::Data* data = unkC4758->getDataId(unk7DA98[index].unk00);
                u16 category = data->unk42;
                u32 kind = data->m_id / 10;
                if (kind == 91 || kind == 92 || kind == 93 || kind == 99) {
                    category = 4;
                } else if (kind - 95 <= 2) {
                    category = 0;
                }
                if (category <= 1) {
                    if ((int)(row - 1) == freeRow) {
                        count++;
                        if (count >= 4) return 1;
                        break;
                    }
                } else if (category == 4) {
                    freeRow = row;
                }
            } else {
                freeRow = row;
            }
        }
    }
    return 0;
}

void muStageEditUI::setPaletteStartPos() {
    Vec3f position(0.0f, -1.6f, 0.0f);
    Vec3f delta;
    u32 i;
    u32 closest = 0;
    float best = 3.402823466e+38f;
    for (i = 0; i < m_paletteCount; ++i) {
        if (m_paletteEnabled[i]) {

            delta = m_palettePositions[i] + m_paletteTranslation;
            delta -= position;
            float square = delta.m_x * delta.m_x + delta.m_y * delta.m_y + delta.m_z * delta.m_z;
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) distance = 0.0f;
            else distance = square * rsqrtf(square);
            if (best > distance) {
                closest = i;
                best = distance;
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

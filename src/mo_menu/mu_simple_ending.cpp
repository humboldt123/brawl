#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mv/mv_movie_player.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

#include <mu/mu_simple_ending.h>

// main.dol functions with names that the shared headers do not declare.
// Creates the camera task that draws the menu models of the name (the task keeps the scene group at +0x48)
extern "C" muEndCameraTask* fn_800AFBFC(const char* name, int heap, gfArchive* archive, int unk);
// MuObject::getNode(name) and ResNode::SetRotate(x, y, z)
extern "C" void* getNode__8MuObjectFPCc(MuObject* object, const char* name);
// MuObject::changeMaterialTex(material name, texture number, texture file)
extern "C" void changeMaterialTex__8MuObjectFPCciPQ34nw4r3g3d7ResFile(MuObject* object, const char* material, int texture,
                                                                     nw4r::g3d::ResFile* resFile);
// nw4r::g3d::ResFile::Release(), GetResAnmScn(index) and ResAnmScn::Bind(animation)
extern "C" void Release__Q34nw4r3g3d7ResFileFv(nw4r::g3d::ResFile* resFile);
extern "C" void* GetResAnmScn__Q34nw4r3g3d7ResFileCFi(const nw4r::g3d::ResFile* resFile, int index);
// gfSceneRoot::setInfoCamResAnm(animation), gfSceneRoot::removeInfoCamResAnm() and gfSceneRoot::remove(layer, model)

// The flag of the menu data (of the record of the game) that says that the screen is wide.
// HYPOTHESIS: the name; the flag is the high bit of the byte at 0x28.
struct muSimpleEndingMenuBits {
    u8 m_unk00[0x28];
    u8 m_isWide : 1;
};

static inline u32 isWideScreen() {
    return reinterpret_cast<muSimpleEndingMenuBits*>(g_GameGlobal->getGlobalRecordMenuDatap())->m_isWide;
}

muEndPicTask* muEndPicTask::create() {
    return new (Heaps::MenuInstance) muEndPicTask("EndPic");
}

muEndPicTask::~muEndPicTask() { }

// The steps: the picture is shown with a sound, a button takes it away.
void muEndPicTask::processDefault() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    switch (m_step) {
    case Step_Create:
        m_step = Step_Appear;
        break;
    case Step_Appear: {
        // HYPOTHESIS: the top three bits of the byte at 0x2E of the record that the game global points to at 0x10 say
        // which ending it is (4: the one with the other sound)
        struct EndingByte {
            unsigned char m_kind : 3;
            unsigned char m_rest : 5;
        };
        if (reinterpret_cast<EndingByte*>(&reinterpret_cast<u8*>(*reinterpret_cast<void**>(reinterpret_cast<u8*>(g_GameGlobal) + 0x10))[0x2E])->m_kind == 4) {
            g_sndSystem->playSE(static_cast<SndID>(0x1FD4), -1, 0, 0, -1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0x1FD3), -1, 0, 0, -1);
        }
        nw4r::g3d::ScnGroup* root = m_cameraTask->m_scnRoot;
        root->Insert(root->sceneItemsCount, reinterpret_cast<nw4r::g3d::ScnObj*>(m_object->m_scnMdl));
        m_step = Step_WaitButton;
        m_frame = 0;
        break;
    }
    case Step_WaitButton: {
        // A, B, Start (or the button that is bit 20 of the status) takes the picture away
        u32 pressed = pad.m_buttonsPressedThisFrame.bits;
        bool isPressed;
        if ((pressed & 0x100) != 0) {
            isPressed = true;
        } else if ((pressed & 0x200) != 0) {
            isPressed = true;
        } else if ((pressed & 0x1000) != 0) {
            isPressed = true;
        } else {
            isPressed = (pressed >> 20) & 1;
        }
        if (isPressed == true) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
            m_step = Step_Pressed;
        }
        break;
    }
    case Step_Pressed:
        m_step = Step_Leave;
        break;
    case Step_Leave:
        m_object->changeClrAnimN("MenEndpictures0000_TopN__0");
        m_object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        m_step = Step_LeaveWait;
        break;
    case Step_LeaveWait:
        if (m_object->isClrAnimFinished() == 1u) {
            m_step = Step_Remove;
        }
        break;
    case Step_Remove: {
        nw4r::g3d::ScnGroup* root = m_cameraTask->m_scnRoot;
        root->Remove(reinterpret_cast<nw4r::g3d::ScnObj*>(m_object->m_scnMdl));
        m_step = Step_Done;
        break;
    }
    case 8:
    case 9:
        break;
    }
    m_frame++;
}

void muEndPicTask::initialize() {
    unk2C_b1 = false;
}

void muEndPicTask::release() {
    m_msg->detachMuObject(m_object);
    delete m_msg;
    m_msg = NULL;
    m_cameraTask->exit();
    m_cameraTask = NULL;
    delete m_object;
    m_object = NULL;
    Release__Q34nw4r3g3d7ResFileFv(&m_resFile);
    Release__Q34nw4r3g3d7ResFileFv(&m_resFileTex);
}

// Creates the camera, the picture, the textures and the text with the clear time.
void muEndPicTask::createData(gfArchive* archive) {
    m_cameraTask = fn_800AFBFC("EndPicTask", 0x10, archive, 0);
    m_resFile = nw4r::g3d::ResFile(archive->getData(Data_Type_Model, 3, 0xFFFE));
    m_resFileTex = nw4r::g3d::ResFile(archive->getData(Data_Type_Model, 4, 0xFFFE));
    nw4r::g3d::ResFile::Init(&m_resFile);
    nw4r::g3d::ResFile::Init(&m_resFileTex);
    m_object = MuObject::create(&m_resFile, "MenEndpictures0000_TopN", 1, NULL, Heaps::MenuInstance);
    changeMaterialTex__8MuObjectFPCciPQ34nw4r3g3d7ResFile(m_object, "lambert37", 0, &m_resFileTex);
    m_msg = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    m_msg->allocMsgBuf(0x200, 1);
    m_msg->attachScnMdlSimple(0, m_object->m_sceneModel, 0, 0.0625f);
    m_msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    m_msg->setEdgeEnable(0, true);
    m_msg->setEdge(0, 0, 0, 0, 3.0f);
    m_msg->printf(0, "");
    if (isWideScreen() == 1) {
        void* node = getNode__8MuObjectFPCc(m_object, "dammy");
        SetScale__Q34nw4r3g3d7ResNodeFfff(&node, 1.2f, 1.2f, 1.0f);
    }
}

// Writes the clear time of a boss battle (minutes, seconds and hundredths) into the text; the longest time is 99:59 99.
void muEndPicTask::setBossBattleClearTime(u32 frames) {
    u32 framesPerSecond = g_gfApplication->m_frameRate;
    u32 minutes;
    u32 seconds;
    int hundredths;
    if (frames >= framesPerSecond * 6000) {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    } else {
        u32 framesPerMinute = framesPerSecond * 60;
        minutes = frames / framesPerMinute;
        frames = frames - minutes * framesPerMinute;
        seconds = frames / framesPerSecond;
        frames = frames - seconds * framesPerSecond;
        hundredths = static_cast<int>(static_cast<float>(frames) * 100.0f / static_cast<float>(framesPerSecond));
    }
    m_msg->printf(0, "%02d:%02d %02d", minutes, seconds, hundredths);
}

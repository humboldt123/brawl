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
// MuObject::getNode(name) and ResNode::SetRotate(x, y, z)
extern "C" void* getNode__8MuObjectFPCc(MuObject* object, const char* name);
// MuObject::changeMaterialTex(material name, texture number, texture file)
extern "C" void changeMaterialTex__8MuObjectFPCciPQ34nw4r3g3d7ResFile(MuObject* object, const char* material, int texture,
                                                                     nw4r::g3d::ResFile* resFile);
// nw4r::g3d::ResFile::Release(), GetResAnmScn(index) and ResAnmScn::Bind(animation)
extern "C" void Release__Q34nw4r3g3d7ResFileFv(nw4r::g3d::ResFile* resFile);
extern "C" void* GetResAnmScn__Q34nw4r3g3d7ResFileCFi(const nw4r::g3d::ResFile* resFile, int index);
extern "C" void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(void* self, void* anm);
// gfSceneRoot::setInfoCamResAnm(animation), gfSceneRoot::removeInfoCamResAnm() and gfSceneRoot::remove(layer, model)

muEndMovieTask* muEndMovieTask::create() {
    return new (Heaps::MenuInstance) muEndMovieTask();
}

muEndMovieTask::muEndMovieTask() : gfTask("EndingMovie", Category_Menu, 0xF, 8, true) {
    m_resFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_resFileModel = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    int i = 0;
    memset(m_paths, 0, sizeof(m_paths));
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_Mario.thp");
    sprintf(m_paths[i++], "/movie/End_Donky.thp");
    sprintf(m_paths[i++], "/movie/End_Link.thp");
    sprintf(m_paths[i++], "/movie/End_Samus.thp");
    sprintf(m_paths[i++], "/movie/End_Yoshi.thp");
    sprintf(m_paths[i++], "/movie/End_Kirby.thp");
    sprintf(m_paths[i++], "/movie/End_Fox.thp");
    sprintf(m_paths[i++], "/movie/End_Pikachu.thp");
    sprintf(m_paths[i++], "/movie/End_Luigi.thp");
    sprintf(m_paths[i++], "/movie/End_Captain.thp");
    sprintf(m_paths[i++], "/movie/End_Ness.thp");
    sprintf(m_paths[i++], "/movie/End_Koopa.thp");
    sprintf(m_paths[i++], "/movie/End_Peach.thp");
    sprintf(m_paths[i++], "/movie/End_Zelda.thp");
    sprintf(m_paths[i++], "/movie/End_Zelda.thp");
    sprintf(m_paths[i++], "/movie/End_Iceclimber.thp");
    sprintf(m_paths[i++], "/movie/End_Marth.thp");
    sprintf(m_paths[i++], "/movie/End_GameWatch.thp");
    sprintf(m_paths[i++], "/movie/End_Falco.thp");
    sprintf(m_paths[i++], "/movie/End_Ganon.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_Metaknight.thp");
    sprintf(m_paths[i++], "/movie/End_Pit.thp");
    sprintf(m_paths[i++], "/movie/End_SZerosuit.thp");
    sprintf(m_paths[i++], "/movie/End_Pikmin.thp");
    sprintf(m_paths[i++], "/movie/End_Lucas.thp");
    sprintf(m_paths[i++], "/movie/End_Diddy.thp");
    sprintf(m_paths[i++], "/movie/End_Poke.thp");
    sprintf(m_paths[i++], "/movie/End_Poke.thp");
    sprintf(m_paths[i++], "/movie/End_Poke.thp");
    sprintf(m_paths[i++], "/movie/End_Poke.thp");
    sprintf(m_paths[i++], "/movie/End_Dedede.thp");
    sprintf(m_paths[i++], "/movie/End_Lucario.thp");
    sprintf(m_paths[i++], "/movie/End_Ike.thp");
    sprintf(m_paths[i++], "/movie/End_Robot.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_Purin.thp");
    sprintf(m_paths[i++], "/movie/End_Wario.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_ToonLink.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_Wolf.thp");
    sprintf(m_paths[i++], "/movie/----------.thp");
    sprintf(m_paths[i++], "/movie/End_Snake.thp");
    sprintf(m_paths[i++], "/movie/End_Sonic.thp");
    m_object = NULL;
    m_player = NULL;
    m_step = 0;
    m_frame = 0;
}

muEndMovieTask::~muEndMovieTask() { }

// The steps: put the movie on the screen, play it until the end or until a button is pressed, take it away.
void muEndMovieTask::processDefault() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    switch (m_step) {
    case Step_Create:
        m_step = Step_Show;
        break;
    case Step_Show:
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, m_object->m_sceneModel);
        m_step = Step_Play;
        break;
    case Step_Play: {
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
            m_step = Step_Hide;
        }
        if (m_frameNum <= m_frameNo + 1) {
            m_step = Step_Hide;
        }
        break;
    }
    case Step_Hide:
        g_gfSceneRoot->remove((gfSceneRoot::LayerType)8, (nw4r::g3d::ScnMdl*)m_object->m_sceneModel);
        m_step = Step_Done;
        break;
    case Step_Done:
    case 6:
        break;
    }
    m_frame++;
}

void muEndMovieTask::renderOpa() {
    switch (m_step) {
    case Step_Play:
        m_frameNo = m_player->drawFrame(0, 0, -1, -1);
        break;
    }
}

void muEndMovieTask::initialize() {
    unk2C_b1 = false;
    m_player = new (Heaps::MenuInstance) mvMoviePlayer;
    m_frameNum = 0;
    m_frameNo = 0;
}

void muEndMovieTask::release() {
    g_gfSceneRoot->removeInfoCamResAnm();
    Release__Q34nw4r3g3d7ResFileFv(&m_resFile);
    Release__Q34nw4r3g3d7ResFileFv(&m_resFileModel);
    delete m_object;
    m_object = NULL;
    delete m_player;
    m_player = NULL;
}

// Starts to load the movie of a character.
void muEndMovieTask::load(int index) {
    m_player->openMovie(m_paths[index], 0, 0, 0);
}

// Whether the movie is still loading; when it is not the number of its frames is known.
bool muEndMovieTask::isLoading() {
    int state = m_player->getVideoState();
    if (state != 1) {
        return true;
    }
    m_frameNum = m_player->getTotalFrame();
    return false;
}

// Binds the camera, creates the model for the movie (scaled for the screen) and starts the movie.
void muEndMovieTask::createData(gfArchive* archive) {
    void* anm;
    void* node;
    void* anm2;
    int wide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen != 0;
    m_resFile = nw4r::g3d::ResFile(archive->getData(Data_Type_Model, wide, 0xFFFE));
    m_resFileModel = nw4r::g3d::ResFile(archive->getData(Data_Type_Model, 2, 0xFFFE));
    nw4r::g3d::ResFile::Init(&m_resFile);
    nw4r::g3d::ResFile::Init(&m_resFileModel);
    anm = NULL;
    anm = GetResAnmScn__Q34nw4r3g3d7ResFileCFi(&m_resFile, 0);
    anm2 = anm;
    Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&anm, &anm2);
    g_gfSceneRoot->setInfoCamResAnm(reinterpret_cast<nw4r::g3d::ResAnmScn*>(&anm));
    m_object = MuObject::create(&m_resFileModel, "MenAdvChrCmn1000_TopN", 1, NULL, Heaps::MenuInstance);
    node = getNode__8MuObjectFPCc(m_object, "dammy");
    if (wide == 0) {
        SetScale__Q34nw4r3g3d7ResNodeFfff(&node, 0.65853655f, 0.6724138f, 1.0f);
    } else {
        SetScale__Q34nw4r3g3d7ResNodeFfff(&node, 0.8780488f, 0.8965517f, 1.0f);
    }
    m_player->setScnMdl(m_object->m_sceneModel, 0);
    m_player->play();
    m_player->drawFrame(0, 0, -1, -1);
}

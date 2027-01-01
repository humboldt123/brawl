#include <gr/ground.h>
#include <st/stage.h>
#include <types.h>

#include <ec/ec_mgr.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_stage_data.h>
#include <gr/collision/gr_collision_joint.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <mu/mu_mat_color.h>
#include <nw4r/g3d/g3d_resnode.h>

// HYPOTHESIS: stShadow::removeGroundInfo (unnamed in st_shadow.cpp).
extern "C" void fn_27_228FD8(stShadow* shadow, Ground* ground);

// HYPOTHESIS: MSL's std::type_info (no <typeinfo> in this tree); typeid() needs it, == compares the names with strcmp.
namespace std {
class type_info {
public:
    const char* tname;
    int tid;
    bool operator==(const type_info& other) const { return strcmp(tname, other.tname) == 0; }
};
}  // namespace std

#include <revolution/OS.h>
#include <string.h>
#include <ut/ut_nw.h>

extern "C" int strncmp(const char*, const char*, size_t);
// HYPOTHESIS: grCollision::getJoint(ground, mdlIndex, nodeIndex) (main.dol, unnamed); setNodeCollision flips its bits.
// HYPOTHESIS: stShadow::addGroundInfo (unnamed in st_shadow.cpp), the counterpart of fn_27_228FD8.
extern "C" void fn_27_228C74(stShadow* shadow, Ground* ground);

stGameFrame g_stGameFrame = { 1.0f };
bool g_stIsJustGameFrame = true;

Ground::Ground(const char* taskName) : gfTask(taskName, Category_Ground, 3, 2, true),
    m_resFile(),
    m_sceneModels(NULL),
    m_modelAnims(NULL),
    m_collision(NULL),
    m_nextGround(NULL),
    unk14(NULL),
    m_modelAnimNum(0),
    m_mdlIndex(-1),
    m_stageData(NULL),
    m_motionRatio(1.0f),
    unk68(0.0f),
    m_isVisible(true),
    m_isVisibleByClipping(true),
    m_isEnableCollisionStatus(true),
    m_isEnableCollisionStatusByClipping(true),
    m_isEnableCalcCollision(true),
    m_isCopyVisibility(false),
    m_isValid(true),
    m_noUpdateAnim(false),
    m_isPauseAnim(false),
    m_isUpdateG3dCalcWorld(true),
    m_isGr2(false),
    m_isEnableBlendColor(false),
    m_isSetup(false),
    m_heapType(Heaps::StageInstance) {
    m_hasBindedData = false;
    m_hasUpdatedG3dCalcWorld = false;
    m_isUseMdlNameForStartAnim = false;
    for (int i = 0; i < 8; i++) {
        m_scnObjOptions[i] = 1;
    }
    m_scnObjOptions[8] = 0;
}

Ground::~Ground() {
    unloadData();
}

static inline bool bindResFile(nw4r::g3d::ResFile& mdlFile, nw4r::g3d::ResFile& texFile, Ground* ground) {
    bool bound = mdlFile.Bind(mdlFile);
    if (!bound && texFile.ptr() != NULL) {
        if (!ground->m_hasBindedData) {
            nw4r::g3d::ResFile::Init(&texFile);
            ground->m_hasBindedData = true;
        }
        bound = mdlFile.Bind(texFile);
    }
    return bound;
}

void Ground::bindData(gfArchive* data) {
    if (m_mdlIndex == -1) {
        return;
    }
    nw4r::g3d::ResFile mdlFile(data->getData(Data_Type_Model, m_mdlIndex, 0xFFFE));
    nw4r::g3d::ResFile texFile(data->getData(Data_Type_Tex, 0, 0xFFFE));
    if (mdlFile.ptr() == NULL) {
        OSReport("TaskName = %s; mdlindex = %d\n", m_taskName, m_mdlIndex);
        return;
    }
    nw4r::g3d::ResFile::Init(&mdlFile);
    if (!bindResFile(mdlFile, texFile, this)) {
        OSReport("TaskName = %s\n", m_taskName);
    }
}

// HYPOTHESIS: name. The animation kinds the file has, as ScnMdl buffer option bits.
static inline u32 getAnmFlags(nw4r::g3d::ResFile& f) {
    u32 anmFlags = 0;
    if (f.HasResAnmChr()) {
        anmFlags |= 0x40;
    }
    if (f.HasResAnmTexPat()) {
        anmFlags |= 0x3;
    }
    if (f.HasResAnmTexSrt()) {
        anmFlags |= 0x204;
    }
    if (f.HasResAnmShp()) {
        anmFlags |= 0x7000;
    }
    return anmFlags;
}

static inline const char* getMdlName(const nw4r::g3d::ResMdlData* mdl) {
    return mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL;
}

void Ground::loadGroundData(nw4r::g3d::ResFile resFile, u32 flags, gfSceneRoot::LayerType lt) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(m_heapType);
    nw4r::g3d::ScnMdl* scnMdl;
    u32 i;
    u32 numModels;
    u32 size;
    // MATCH-ONLY: the original receives the archive data pointer itself as the argument (see GroundLoadShim).
    reinterpret_cast<void*&>(m_resFile) = &resFile;
    nw4r::g3d::ResFile file = m_resFile;
    u32 anmFlags = getAnmFlags(file);
    flags = (flags | anmFlags) | 0x108;
    if (m_isSetup == true) {
        flags |= 0x30;
    }
    u32 num = m_resFile.GetResMdlNumEntries();
    m_modelAnimNum = num;
    m_sceneModels = new (m_heapType) nw4r::g3d::ScnMdl*[num];
    m_isCopyVisibility = true;
    m_modelAnims = new (m_heapType) gfModelAnimation*[num];
    numModels = m_modelAnimNum;
    for (i = 0; i != numModels; i++) {
        nw4r::g3d::ResMdl resMdl = m_resFile.GetResMdl(i);
        scnMdl = nw4r::g3d::ScnMdl::Construct(allocator, &size, resMdl, flags, 1, nw4r::g3d::ScnMdl::NewScnMdl);
        gfModelAnimation* modelAnim;
        if (m_isUseMdlNameForStartAnim == true) {
            nw4r::g3d::ResMdl namedMdl = m_resFile.GetResMdl(i);
            const char* mdlName = getMdlName(namedMdl.ptr());
            modelAnim = new (m_heapType) gfModelAnimation(&nw4r::g3d::ResFile(m_resFile), &nw4r::g3d::ResMdl(m_resFile.GetResMdl(i)), true, mdlName, m_heapType);
        } else {
            modelAnim = new (m_heapType) gfModelAnimation(&nw4r::g3d::ResFile(m_resFile), &nw4r::g3d::ResMdl(m_resFile.GetResMdl(i)), true, static_cast<u32>(0), m_heapType);
        }
        modelAnim->_spacer[0] = 0; // the byte after the resource: the animation does not own the file (as in st_village/gr_village.h)
        gfModelAnimation::bind(scnMdl, modelAnim);
        m_sceneModels[i] = scnMdl;
        m_modelAnims[i] = modelAnim;
        modelAnim->setFrame(0.0f);
        addSceneRoot(scnMdl, lt);
    }
}

// MATCH-ONLY (stripped by the linker): the original pools ".brres" before the model name prefixes.
const char* groundResFileExtension() {
    return ".brres";
}

// Adds a scene model to the layer, or when none is given, to the layer its model name prefix selects.
void Ground::addSceneRoot(nw4r::g3d::ScnMdl* scnMdl, int lt) {
    nw4r::g3d::ResMdlData* mdl = scnMdl->GetResMdl().ptr();
    if (mdl == NULL) {
        return;
    }
    if (lt == 0) {
        if (strncmp(getMdlName(mdl), "gr2_", 4) == 0) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Ground2, scnMdl);
            m_isGr2 = true;
        } else if (strncmp(getMdlName(mdl), "grf_", 4) == 0) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Special_Stage_Object, scnMdl);
            scnMdl->SetPriorityDrawOpa(0xFF);
            scnMdl->SetPriorityDrawXlu(0xFF);
        } else if (strncmp(getMdlName(mdl), "grpf_", 5) == 0) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Effect, scnMdl);
            scnMdl->SetPriorityDrawOpa(0xFF);
            scnMdl->SetPriorityDrawXlu(0xFF);
        } else {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Ground, scnMdl);
        }
    } else {
        g_gfSceneRoot->add(static_cast<gfSceneRoot::LayerType>(lt), scnMdl);
    }
}

// HYPOTHESIS: name; inline (the object pointer keeps the register of an inlined parameter).
static inline void releaseModelAnim(gfModelAnimation* modelAnim) {
    if (modelAnim->m_anmObjChrRes != NULL) {
        modelAnim->m_anmObjChrRes->Destroy();
    }
    if (modelAnim->m_anmObjVisRes != NULL) {
        modelAnim->m_anmObjVisRes->Destroy();
    }
    if (modelAnim->m_anmObjTexPatRes != NULL) {
        modelAnim->m_anmObjTexPatRes->Destroy();
    }
    if (modelAnim->m_anmObjTexSrtRes != NULL) {
        modelAnim->m_anmObjTexSrtRes->Destroy();
    }
    if (modelAnim->m_anmObjMatClrRes != NULL) {
        modelAnim->m_anmObjMatClrRes->Destroy();
    }
    if (modelAnim->m_anmObjShpRes != NULL) {
        modelAnim->m_anmObjShpRes->Destroy();
    }
    if (modelAnim->m_resFile.ptr() != NULL && (u8)modelAnim->_spacer[0] != 0) {
        gfHeapManager::free(modelAnim->m_resFile.ptr());
        modelAnim->m_resFile = nw4r::g3d::ResFile();
    }
    modelAnim->m_anmObjChrRes = NULL;
    modelAnim->m_anmObjVisRes = NULL;
    modelAnim->m_anmObjTexPatRes = NULL;
    modelAnim->m_anmObjTexSrtRes = NULL;
    modelAnim->m_anmObjMatClrRes = NULL;
    modelAnim->m_anmObjShpRes = NULL;
}

void Ground::unloadData() {
    if (m_sceneModels != NULL) {
        u32 numModels = m_modelAnimNum;
        for (u32 i = 0; i != numModels; i++) {
            m_sceneModels[i]->m_calcWorldCallBack = NULL;
            g_gfSceneRoot->remove(m_sceneModels[i]);
            m_sceneModels[i]->Destroy();
            m_sceneModels[i] = NULL;
        }
        delete[] m_sceneModels;
        m_sceneModels = NULL;
    }
    if (m_modelAnims != NULL) {
        u32 numAnims = m_modelAnimNum;
        for (u32 i = 0; i != numAnims; i++) {
            releaseModelAnim(m_modelAnims[i]);
            gfHeapManager::free(m_modelAnims[i]);
            m_modelAnims[i] = NULL;
        }
        delete[] m_modelAnims;
        m_modelAnims = NULL;
    }
}

void Ground::setupMelee() {
    m_isUseMdlNameForStartAnim = false;
    m_isSetup = true;
}

void Ground::processAnim() {
    if (m_resFile.ptr() == NULL) {
        return;
    }
    u32 i = 0;
    float rate = g_stGameFrame.m_frameDelta * m_motionRatio;
    rate *= g_GameGlobal->m_stageData->m_motionRatio;
    rate *= g_GameGlobal->m_stageData->m_motionSubRatio;
    u32 numModels = m_modelAnimNum;
    if (m_isPauseAnim == true) {
        rate = 0.0f;
    }
    for (; i != numModels; i++) {
        m_modelAnims[i]->setUpdateRate(rate);
        if (m_noUpdateAnim == true) {
            m_sceneModels[i]->G3dProc(8, 0, 0);
        } else {
            m_sceneModels[i]->UpdateFrame();
        }
    }
    updateG3dProcCalcWorld();
    m_hasUpdatedG3dCalcWorld = false;
}

void Ground::setMotionFrame(float frame, u32 animIndex) {
    gfModelAnimation* anim = m_modelAnims[animIndex];
    if (anim) {
        anim->setFrame(frame);
    }
}

float Ground::getMotionFrame(u32 animIndex) {
    gfModelAnimation* anim = m_modelAnims[animIndex];
    if (anim == NULL) {
        return 0.0f;
    } else {
        return anim->getFrame();
    }
}

void Ground::setMotionLoop(bool shouldLoop, u32 animIndex) {
    gfModelAnimation* anim = m_modelAnims[animIndex];
    if (anim) {
        anim->setLoop(shouldLoop);
    }
}

extern "C" nw4r::g3d::ResMatChan GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(nw4r::g3d::ScnMdl::CopiedMatAccess* access, bool sync);

void Ground::setMatAlphaMul(u32 mul, u32 sceneModelIndex) {
    nw4r::g3d::ResMdl resMdl;
    GXColor color;
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl != NULL) {
        u32 i = 0;
        resMdl = scnMdl->m_resMdl;
        u32 numMats = resMdl.GetResMatNumEntries();
        for (; i != numMats; i++) {
            nw4r::g3d::ResMatChan resMatChan;
            if (typeid(nw4r::g3d::ScnMdl*) == typeid(nw4r::g3d::ScnMdlSimple*)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, i);
                resMatChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, true);
            } else {
                nw4r::g3d::ResMat resMat = resMdl.GetResMat(i);
                *reinterpret_cast<char**>(&resMatChan) = reinterpret_cast<char*>(resMat.ptr()) + 0x3ec;
            }
            resMatChan.GXGetChanMatColor(GX_ALPHA0, &color);
            color.a = (float)color.a * (float)mul / 255.0f;
            resMatChan.GXSetChanMatColor(GX_ALPHA0, color);
        }
    }
}

void Ground::setMatAlpha(u32 alpha, u32 sceneModelIndex) {
    nw4r::g3d::ResMdl resMdl;
    GXColor color = {0, 0, 0, 0};
    color.a = alpha;
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl != NULL) {
        u32 i = 0;
        resMdl = scnMdl->m_resMdl;
        u32 numMats = resMdl.GetResMatNumEntries();
        for (; i != numMats; i++) {
            nw4r::g3d::ResMatChan resMatChan;
            if (typeid(nw4r::g3d::ScnMdl*) == typeid(nw4r::g3d::ScnMdlSimple*)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, i);
                resMatChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, true);
            } else {
                nw4r::g3d::ResMat resMat = resMdl.GetResMat(i);
                // HYPOTHESIS: the material's channel block sits 0x3EC bytes in (ResMat::GetResMatChan).
                *reinterpret_cast<char**>(&resMatChan) = reinterpret_cast<char*>(resMat.ptr()) + 0x3ec;
            }
            resMatChan.GXSetChanMatColor(GX_ALPHA0, color);
        }
    }
}

void Ground::updateG3dProcCalcWorld() {
    if (m_isUpdateG3dCalcWorld == true && !m_hasUpdatedG3dCalcWorld) {
        u32 i = 0;
        u32 numModels = m_modelAnimNum;
        for (; i != numModels; i++) {
            nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[i];
            scnMdl->SetScnObjOption(2, 0);
            scnMdl->G3dProc(1, 0, 0);
            scnMdl->SetScnObjOption(2, 1);
        }
    }
    m_hasUpdatedG3dCalcWorld = true;
}

void Ground::updateG3dProcCalcWorldForce() {
    u32 numModels = m_modelAnimNum;
    for (u32 i = 0; i < numModels; i++) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[i];
        scnMdl->SetScnObjOption(2, 0);
        scnMdl->G3dProc(1, 0, 0);
        scnMdl->SetScnObjOption(2, 1);
    }
    m_hasUpdatedG3dCalcWorld = true;
}

void Ground::processUpdate() {
    g_ecMgr->pushsetCurrentGroup(0x2000000);
    if (!m_isPauseAnim) {
        float delta = g_stGameFrame.m_frameDelta;
        float ratio = delta * g_GameGlobal->m_stageData->m_motionRatio;
        update(ratio * g_GameGlobal->m_stageData->m_motionSubRatio);
    }
    g_ecMgr->popCurrentGroup();
    if (g_Stage->unkAC) {
        invalidatedByCameraClipping();
    }
}

void Ground::invalidatedByCameraClipping() { }

void Ground::update(float deltaFrame) { }

// HYPOTHESIS: names; the two halves of setVisibility, inline (the model keeps the register of an inlined parameter).
static inline void restoreScnObjOptions(nw4r::g3d::ScnMdl* scnMdl, const u32* options) {
        if (scnMdl != NULL) {
            scnMdl->SetScnObjOption(1, options[0]);
            scnMdl->SetScnObjOption(2, options[1]);
            scnMdl->SetScnObjOption(3, options[2]);
            scnMdl->SetScnObjOption(4, options[3]);
            scnMdl->SetScnObjOption(5, options[4]);
            scnMdl->SetScnObjOption(6, options[5]);
            scnMdl->SetScnObjOption(7, options[6]);
            scnMdl->SetScnObjOption(8, options[7]);
            scnMdl->SetScnObjOption(9, options[8]);
            nwSMSetVisibility(scnMdl, true);
        }
}

static inline void hideScnObj(nw4r::g3d::ScnMdl* scnMdl) {
        if (scnMdl != NULL) {
            nwSMSetVisibility(scnMdl, false);
            scnMdl->SetScnObjOption(1, 1);
            scnMdl->SetScnObjOption(2, 1);
            scnMdl->SetScnObjOption(3, 1);
            scnMdl->SetScnObjOption(4, 1);
            scnMdl->SetScnObjOption(5, 1);
            scnMdl->SetScnObjOption(6, 1);
            scnMdl->SetScnObjOption(7, 1);
            scnMdl->SetScnObjOption(8, 1);
            scnMdl->SetScnObjOption(9, 0);
        }
}

void Ground::setVisibility(u32 visibility) {
    if (m_resFile.ptr() == NULL) {
        return;
    }
    m_isVisible = visibility;
    u32 numModels = m_modelAnimNum;
    if (m_isVisible) {
        for (u32 i = 0; i < numModels; i++) {
            m_sceneModels[i]->SetScnObjOption(0x10001, 0);
        }
        restoreScnObjOptions(m_sceneModels[0], m_scnObjOptions);
    } else {
        for (u32 i = 0; i < numModels; i++) {
            m_sceneModels[i]->SetScnObjOption(0x10001, 1);
        }
        hideScnObj(m_sceneModels[0]);
    }
}

void Ground::setVisibilityByClipping(u32 visibility) {
    u32 numModels = m_modelAnimNum;
    for (u32 i = 0; i < numModels; i++) {
        if (visibility && !m_isVisibleByClipping) {
            addSceneRoot(m_sceneModels[i], 0);
            setVisibility(m_isVisible);
        } else if (!visibility && m_isVisibleByClipping) {
            g_gfSceneRoot->remove(m_sceneModels[i]);
        }
    }
    m_isVisibleByClipping = visibility;
}

void Ground::setVisibilityByClipping(int visibility, u32 sceneModelIndex) {
    if (visibility && !m_isVisibleByClipping) {
        addSceneRoot(m_sceneModels[sceneModelIndex], 0);
        setVisibility(m_isVisible);
    } else if (!visibility && m_isVisibleByClipping) {
        g_gfSceneRoot->remove(m_sceneModels[sceneModelIndex]);
    }
}

void Ground::setVisibilityAttachedEffect(u32 visibility) {
    for (u32 i = 0; i < getModelCount(); i++) {
        if (visibility == 1) {
            addSceneRoot(m_sceneModels[i], 0);
        } else {
            g_gfSceneRoot->remove(m_sceneModels[i]);
        }
    }
    setVisibility(visibility);
}

bool Ground::searchNode(const char* mdlName, const char* nodeName, int* mdlIndex, u16* nodeIndex) {
    u32 numModels = getModelCount();
    bool found = false;
    for (u32 i = 0; i < numModels; i++) {
        nw4r::g3d::ResMdl resMdl = m_sceneModels[i]->m_resMdl;
        const char* name = resMdl.ptr()->m_toName != 0 ? reinterpret_cast<const char*>(resMdl.ptr()) + resMdl.ptr()->m_toName : NULL;
        if (strcmp(name, mdlName) == 0) {
            nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
            if (node.ptr() != NULL) {
                *mdlIndex = i;
                *nodeIndex = node.IsValid() ? node->m_nodeIndex : 0;
                found = true;
                break;
            }
        }
    }
    return found;
}

void Ground::processGameProc() { }

void Ground::receiveCollMsg(int direction, grCollStatus* collStatus, grCollisionJoint* collisionJoint) {
    bool isFirstContact;
    switch (direction) {
        case 1:
            receiveCollMsg_Landing(collStatus, collisionJoint, true);
            break;
        case 0:
            receiveCollMsg_Landing(collStatus, collisionJoint, false);
            break;
        case 2:
            // The original passes no third argument here (an unset local leaves r6 as it is).
            receiveCollMsg_Heading(collStatus, collisionJoint, isFirstContact);
            break;
        case 3:
            receiveCollMsg_Wall(collStatus, collisionJoint, true);
            break;
        case 4:
            receiveCollMsg_Wall(collStatus, collisionJoint, false);
            break;
        case 5:
            receiveCollMsg_Attack(collStatus, collisionJoint);
            break;
    }
}

void Ground::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) { }

void Ground::receiveCollMsg_Heading(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) { }

void Ground::receiveCollMsg_Wall(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) { }

void Ground::receiveCollMsg_Attack(grCollStatus* collStatus, grCollisionJoint* collisionJoint) { }

void Ground::renderDebug() { }

// MATCH-ONLY: lets startup pass the archive pointer straight to loadGroundData without a ResFile temporary on the stack.
struct GroundLoadShim {
    char m_pad[0x3C];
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void loadGroundData(void* resFile, u32 flags, gfSceneRoot::LayerType lt);
};

void Ground::startup(gfArchive* data, u32 flags, gfSceneRoot::LayerType lt) {
    if (m_mdlIndex >= 0) {
        bindData(data);
        reinterpret_cast<GroundLoadShim*>(this)->loadGroundData(data->getData(Data_Type_Model, m_mdlIndex, 0xFFFE), flags, lt);
        fn_27_228C74(g_Stage->m_shadow, this);
    }
    setNode();
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
    if (scnMdl != NULL) {
        scnMdl->GetScnObjOption(1, &m_scnObjOptions[0]);
        scnMdl->GetScnObjOption(2, &m_scnObjOptions[1]);
        scnMdl->GetScnObjOption(3, &m_scnObjOptions[2]);
        scnMdl->GetScnObjOption(4, &m_scnObjOptions[3]);
        scnMdl->GetScnObjOption(5, &m_scnObjOptions[4]);
        scnMdl->GetScnObjOption(6, &m_scnObjOptions[5]);
        scnMdl->GetScnObjOption(7, &m_scnObjOptions[6]);
        scnMdl->GetScnObjOption(8, &m_scnObjOptions[7]);
        scnMdl->GetScnObjOption(9, &m_scnObjOptions[8]);
    }
    m_hasUpdatedG3dCalcWorld = false;
    updateG3dProcCalcWorld();
    m_hasUpdatedG3dCalcWorld = false;
    if (m_isSetup == true) {
        setBlendColorDisable();
    }
}

bool Ground::setNode() {
    return false;
}

u32 Ground::getNodeIndex(u32 sceneModelIndex, const char* nodeName) {
    if (nodeName == NULL) {
        return 0;
    }
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return 0;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return 0;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
    if (node.ptr() == NULL) {
        return 0;
    }
    return node.IsValid() ? node->m_nodeIndex : 0;
}

bool Ground::getNodeIndex(u32* nodeIndex, u32 sceneModelIndex, const char* nodeName) {
    if (nodeName == NULL) {
        return false;
    }
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
    if (node.ptr() == NULL) {
        return false;
    }
    *nodeIndex = node.IsValid() ? node->m_nodeIndex : 0;
    return true;
}

bool Ground::getNodePosition(Vec3f* nodePos, u32 sceneModelIndex, u32 nodeIndex) {
    if (nodePos == NULL) {
        return false;
    }
    nodePos->m_x = 0.0f;
    nodePos->m_y = 0.0f;
    nodePos->m_z = 0.0f;
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    if (resMdl.GetResNodeNumEntries() <= nodeIndex) {
        return false;
    }
    nw4r::math::MTX34 mtx;
    if (!scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, nodeIndex)) {
        return false;
    }
    nodePos->set(mtx._03, mtx._13, mtx._23);
    return true;
}

bool Ground::getNodePosition(Vec3f* nodePos, u32 sceneModelIndex, const char* nodeName) {
    u32 nodeIndex;
    if (!getNodeIndex(&nodeIndex, sceneModelIndex, nodeName)) {
        return false;
    }
    nw4r::math::MTX34 mtx;
    if (!m_sceneModels[sceneModelIndex]->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, nodeIndex)) {
        return false;
    }
    nodePos->set(mtx._03, mtx._13, mtx._23);
    return true;
}

bool Ground::getNodeMatrix(Matrix* nodeMtx, u32 sceneModelIndex, u32 nodeIndex) {
    if (nodeMtx == NULL) {
        return false;
    }
    nodeMtx->setIdentity();
    bool result = false;
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    if (resMdl.GetResNodeNumEntries() <= nodeIndex) {
        return result;
    }
    return scnMdl->GetScnMtxPos(nodeMtx, nw4r::g3d::ScnObj::MTX_WORLD, nodeIndex);
}

bool Ground::getNodeMatrix(Matrix* nodeMtx, u32 sceneModelIndex, const char* nodeName) {
    u32 nodeIndex;
    if (getNodeIndex(&nodeIndex, sceneModelIndex, nodeName) == false) {
        return false;
    }
    return m_sceneModels[sceneModelIndex]->GetScnMtxPos(nodeMtx, nw4r::g3d::ScnObj::MTX_WORLD, nodeIndex);
}

bool Ground::setNodeVisibility(bool setVisibility, u32 sceneModelIndex, u32 nodeIndex, bool recursive, bool recursive_) {
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeIndex);
    if (node.ptr() == NULL) {
        return false;
    }
    if (recursive == true) {
        nw4r::g3d::ResNode child = node.GetChildNode();
        if (child.ptr() != NULL) {
            this->setNodeVisibility(setVisibility, sceneModelIndex, child.GetID(), recursive, true);
        }
    }
    if (recursive_ == true) {
        nw4r::g3d::ResNode next = node.GetNextSibling();
        if (next.ptr() != NULL) {
            this->setNodeVisibility(setVisibility, sceneModelIndex, next.GetID(), recursive, recursive_);
        }
    }
    if (m_isCopyVisibility) {
        nw4r::g3d::ScnMdl::CopiedVisAccess visAccess(scnMdl, nodeIndex);
        visAccess.SetVisibility(setVisibility);
    }
    if (node.ptr() != NULL) {
        if (setVisibility) {
            node->m_flags |= 0x100;
        } else {
            node->m_flags &= ~0x100;
        }
    }
    return true;
}

bool Ground::setNodeVisibility(bool setVisibility, u32 sceneModelIndex, const char* nodeName, bool recursive, bool recursive_) {
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
    if (node.ptr() == NULL) {
        return false;
    }
    return this->setNodeVisibility(setVisibility, sceneModelIndex, node.IsValid() ? node->m_nodeIndex : 0, recursive, recursive_);
}

bool Ground::setNodeVisibilityAll(bool setVisibility, u32 sceneModelIndex) {
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    u32 i = 0;
    u32 numNodes = resMdl.GetResNodeNumEntries();
    for (; i != numNodes; i++) {
        nw4r::g3d::ResNode node = resMdl.GetResNode(i);
        if (node.ptr() == NULL) {
            break;
        }
        if (m_isCopyVisibility) {
            nw4r::g3d::ScnMdl::CopiedVisAccess visAccess(scnMdl, i);
            visAccess.SetVisibility(setVisibility);
        }
        if (node.ptr() != NULL) {
            if (setVisibility) {
                node->m_flags |= 0x100;
            } else {
                node->m_flags &= ~0x100;
            }
        }
    }
    return true;
}

bool Ground::isNodeVisible(u32 sceneModelIndex, u32 nodeIndex) {
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeIndex);
    if (node.ptr() == NULL) {
        return false;
    }
    if (node.IsValid()) {
        return node->m_isVisible;
    }
    return false;
}

bool Ground::setNodeCollision(bool setCollision, u32 sceneModelIndex, u32 nodeIndex, bool recursive) {
    if (recursive) {
        nw4r::g3d::ResMdl resMdl(NULL);
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[static_cast<u16>(sceneModelIndex)];
        if (scnMdl == NULL) {
            return false;
        }
        resMdl = scnMdl->m_resMdl;
        if (resMdl.ptr() == NULL) {
            return false;
        }
        nw4r::g3d::ResNode node = resMdl.GetResNode(static_cast<int>(nodeIndex));
        if (node.ptr() == NULL) {
            return false;
        }
        nw4r::g3d::ResNode child = node.GetChildNode();
        if (child.ptr() != NULL) {
            this->setNodeCollision(setCollision, sceneModelIndex, static_cast<u16>(child.GetID()), recursive);
        }
        nw4r::g3d::ResNode next = node.GetNextSibling();
        if (next.ptr() != NULL) {
            this->setNodeCollision(setCollision, sceneModelIndex, static_cast<u16>(next.GetID()), recursive);
        }
    }
    grCollision* collision = m_collision;
    if (collision != NULL) {
        grCollisionJoint* joint = collision->searchJoint(this, sceneModelIndex, nodeIndex);
        if (joint != NULL) {
            joint->m_0x56_7 = true;
            if (setCollision) {
                joint->m_0x54_6 = joint->m_0x54_4 = true;
            } else {
                joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
            }
            return true;
        }
    }
    return false;
}

bool Ground::setNodeCollision(bool setCollision, u32 sceneModelIndex, const char* nodeName, bool recursive) {
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[static_cast<u16>(sceneModelIndex)];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
    if (node.ptr() == NULL) {
        return false;
    }
    if (recursive) {
        nw4r::g3d::ResNode child = node.GetChildNode();
        if (child.ptr() != NULL) {
            this->setNodeCollision(setCollision, sceneModelIndex, static_cast<u16>(child.GetID()), recursive);
        }
    }
    return this->setNodeCollision(setCollision, sceneModelIndex, static_cast<u16>(node.IsValid() ? node->m_nodeIndex : 0), false);
}

bool Ground::getNodeScale(Vec3f* nodeScale, u32 sceneModelIndex, u32 nodeIndex) {
    if (nodeScale == NULL) {
        return false;
    }
    nodeScale->m_x = 1.0f;
    nodeScale->m_y = 1.0f;
    nodeScale->m_z = 1.0f;
    nw4r::g3d::ResMdl resMdl(NULL);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[sceneModelIndex];
    if (scnMdl == NULL) {
        return false;
    }
    resMdl = scnMdl->m_resMdl;
    if (resMdl.ptr() == NULL) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeIndex);
    if (node.ptr() == NULL) {
        return false;
    }
    nodeScale->m_x = node->m_scale.m_x;
    nodeScale->m_y = node->m_scale.m_y;
    nodeScale->m_z = node->m_scale.m_z;
    return true;
}

bool Ground::getNodeScale(Vec3f* nodeScale, u32 sceneModelIndex, const char* nodeName) {
    u32 nodeIndex;
    if (getNodeIndex(&nodeIndex, sceneModelIndex, nodeName) == false) {
        return false;
    }
    return getNodeScale(nodeScale, sceneModelIndex, nodeIndex);
}

void Ground::setEnableCollisionStatus(bool enableColl) {
    m_isEnableCollisionStatus = enableColl;
    grCollision* collision = m_collision;
    if (collision) {
        if (m_isEnableCollisionStatus && m_isEnableCollisionStatusByClipping) {
            collision->setJointStatus(true, this);
        } else {
            collision->setJointStatus(false, this);
        }
    }
}

void Ground::setEnableCollisionStatusByClipping(bool enableColl) {
    m_isEnableCollisionStatusByClipping = enableColl;
    grCollision* collision = m_collision;
    if (collision) {
        if (m_isEnableCollisionStatusByClipping && m_isEnableCollisionStatus) {
            collision->setJointStatus(true, this);
        } else {
            collision->setJointStatus(false, this);
        }
    }
}

// Both setValid variants repeat setEnableCollisionStatus's body with the u32 argument (no bool conversion).
void Ground::setValid(u32 valid) {
    if (m_isValid != valid) {
        m_isValid = valid;
        setVisibility(valid);
        grCollision* collision = m_collision;
        m_isEnableCollisionStatus = valid & 1; // the low bit goes straight into the field
        if (collision) {
            if (m_isEnableCollisionStatus && m_isEnableCollisionStatusByClipping) {
                collision->setJointStatus(true, this);
            } else {
                collision->setJointStatus(false, this);
            }
        }
    }
}

void Ground::setValidAttachedEffect(u32 valid) {
    if (m_isValid != valid) {
        m_isValid = valid;
        setVisibilityAttachedEffect(valid);
        grCollision* collision = m_collision;
        m_isEnableCollisionStatus = valid & 1; // the low bit goes straight into the field
        if (collision) {
            if (m_isEnableCollisionStatus && m_isEnableCollisionStatusByClipping) {
                collision->setJointStatus(true, this);
            } else {
                collision->setJointStatus(false, this);
            }
        }
    }
}

bool Ground::isCollisionStatusOwnerTask(grCollStatus* collStatus, int* categoryMask) {
    gfTask* task = gfTask::getTask(collStatus->m_taskId);
    if (task != NULL) {
        if ((*categoryMask & 1) && task->m_taskCategory == 0xA) {
            return true;
        }
        if ((*categoryMask & 2) && task->m_taskCategory == 0x2) {
            return true;
        }
        if ((*categoryMask & 4) && task->m_taskCategory == 0xB) {
            return true;
        }
    }
    return false;
}

void Ground::preExit() {
    fn_27_228FD8(g_Stage->m_shadow, this);
}

void Ground::setDontMoveGround() {
    if (m_resFile.HasResAnmChr() != true) {
        m_isUpdateG3dCalcWorld = false;
    }
}

// HYPOTHESIS: the material's TEV block (ResTev, byte 0xC is the stage count) and the copied material's gen mode, which the
// shared g3d headers lack; declared by their symbols. Each wraps one data pointer.
struct GroundResTevData {
    char _0[0xC];
    u8 m_numStages;
};
struct GroundResTev : public nw4r::g3d::ResCommon<GroundResTevData> {};
struct GroundResGenMode {
    nw4r::g3d::GenModeData* m_data;
};
extern "C" GroundResTev GetResTev__Q34nw4r3g3d6ResMatFv(nw4r::g3d::ResMat* mat);
extern "C" GroundResGenMode GetResGenMode__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(nw4r::g3d::ScnMdl::CopiedMatAccess* access, bool markDirty);
extern "C" void GXSetNumTevStages__Q34nw4r3g3d10ResGenModeFUc(GroundResGenMode* mode, u8 num);

// HYPOTHESIS: name; inline.
static inline int getNumTevStages(const nw4r::g3d::ResMdl& resMdl, u32 matId) {
    nw4r::g3d::ResMat resMat = resMdl.GetResMat(matId);
    return GetResTev__Q34nw4r3g3d6ResMatFv(&resMat).ref().m_numStages;
}

// HYPOTHESIS: name; inline (the stage count passes through a byte).
static inline int getNumTevStagesByte(const nw4r::g3d::ResMdl& resMdl, u32 matId) {
    u8 numStages = getNumTevStages(resMdl, matId);
    return numStages;
}

void Ground::setBlendColorEnable() {
    if (m_isGr2) {
        m_isEnableBlendColor = true;
        if (m_sceneModels != NULL) {
            u32 numModels = m_modelAnimNum;
            for (u32 i = 0; i != numModels; i++) {
                nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[i];
                nw4r::g3d::ResMdl resMdl = scnMdl->m_resMdl;
                GroundResGenMode genMode;
                u32 numMats = resMdl.GetResMatNumEntries();
                for (u32 j = 0; j < numMats; j++) {
                    int numStages = getNumTevStagesByte(resMdl, j);
                    nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, j);
                    genMode = GetResGenMode__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
                    GXSetNumTevStages__Q34nw4r3g3d10ResGenModeFUc(&genMode, numStages);
                }
            }
        }
    }
}

void Ground::setBlendColorDisable() {
    if (m_isGr2) {
        m_isEnableBlendColor = false;
        if (m_sceneModels != NULL) {
            u32 numModels = m_modelAnimNum;
            for (u32 i = 0; i != numModels; i++) {
                nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[i];
                nw4r::g3d::ResMdl resMdl = scnMdl->m_resMdl;
                GroundResGenMode genMode;
                u32 numMats = resMdl.GetResMatNumEntries();
                for (u32 j = 0; j < numMats; j++) {
                    nw4r::g3d::ResMat resMat = resMdl.GetResMat(j);
                    int numStages = GetResTev__Q34nw4r3g3d6ResMatFv(&resMat).ref().m_numStages;
                    nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, j);
                    genMode = GetResGenMode__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
                    if (numStages > 1) {
                        GXSetNumTevStages__Q34nw4r3g3d10ResGenModeFUc(&genMode, numStages - 1);
                    }
                }
            }
        }
    }
}

extern "C" void GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(nw4r::g3d::ResMatTevColor* tevColor, GXTevKColorID id, GXColor color);

void Ground::renderPre() {
    if (m_isGr2 && m_isEnableBlendColor && m_sceneModels != NULL) {
        GXColor color;
        GXColor ratio;
        color.r = m_blendColor.r;
        color.g = m_blendColor.g;
        color.b = m_blendColor.b;
        color.a = m_blendColor.a;
        ratio.r = ratio.g = ratio.b = ratio.a = color.a;
        u32 numModels = m_modelAnimNum;
        for (u32 i = 0; i != numModels; i++) {
            nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[i];
            nw4r::g3d::ResMdl resMdl = scnMdl->m_resMdl;
            u32 numMats = resMdl.GetResMatNumEntries();
            for (u32 j = 0; j < numMats; j++) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, j);
                nw4r::g3d::ResMatTevColor tevColor = access.GetResMatTevColor(false);
                tevColor.GXSetTevColor(GX_TEVREG2, color);
                GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(&tevColor, GX_KCOLOR0, ratio);
                tevColor.DCStore(false);
            }
        }
    }
}

void Ground::setTransparencyFlag(char flag) { }

void Ground::setMotionRatio(float ratio) {
    m_motionRatio = ratio;
}

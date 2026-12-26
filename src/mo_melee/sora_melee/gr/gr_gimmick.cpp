// BYTES: the paired-single operators setPRSGimmickEffect inlines (register orders as in mt_vector.h).
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define GR_GIMMICK_EFFECT_INFO_CTOR
#define ST_TRIGGER_CB_VIRTUAL_UPDATES // the callback vtables this unit emits hold the three update functions
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8
#define NW4R_G3D_RES_MAT_CULL_MODE
#include <gr/gr_gimmick.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_visible_production_effect.h>
#include <gr/gr_visible_production_fade.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_camera.h>
#include <st/st_trigger_actor_common.h>
#include <gf/gf_model.h>
#include <ec/ec_mgr.h>
#include <memory.h>
#include <st/stage.h>
#include <string.h>
#include <types.h>
#include <mu/mu_mat_color.h>
#include <yk/yk_no_hit_normal.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/OS.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <snd/snd_3d_generator.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h> // the unit's static initializer builds the two id tables

void getScalingFactor(Matrix* matrix, Vec3f* scale);

extern "C" nw4r::g3d::ResMatChan GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(nw4r::g3d::ScnMdl::CopiedMatAccess* access, bool sync);

// BYTES: grVisibleProduction's flow members are inline in the original: each is emitted as a weak function after its
// first caller here and the class has no key function, so this unit emits no vtable for it.
// BYTES: the flow steps are called through a constant table of member functions indexed by the state; every step gets
// the frame, only productFlowProducing takes it.
inline void grVisibleProduction::updateProduct(float deltaFrame) {
    union {
        struct {
            void (grVisibleProduction::*standby)();
            void (grVisibleProduction::*start)();
            void (grVisibleProduction::*producing)(float);
            void (grVisibleProduction::*end)();
        } steps;
        void (grVisibleProduction::*table[4])(float);
    } flows = {{
        &grVisibleProduction::productFlowStandby,
        &grVisibleProduction::productFlowStart,
        &grVisibleProduction::productFlowProducing,
        &grVisibleProduction::productFlowEnd,
    }};
    (this->*flows.table[m_0x4])(deltaFrame);
}

inline bool grVisibleProduction::isFinished() {
    return m_0x4 == VisibleProduction_Finished;
}

inline bool grVisibleProduction::isStandby() {
    return m_0x4 == VisibleProduction_Standby;
}

inline void grVisibleProduction::setStart() {
    setEnable(true);
    setState(1);
}

inline void grVisibleProduction::setEnable(const bool& enable) {
    m_enabled = enable;
}

grGimmick::grGimmick(const char* taskName) :
    Ground(taskName), m_soundGeneratorNum(0), m_soundGenerators(NULL), m_soundEffectNum(0), m_soundEffects(NULL), m_effectNum(0),
    m_effects(NULL), unkB4(0.0f), m_tgtNode(NULL), m_gimmickMotionPath(NULL),
    m_motionPathFlags(0), m_transparencyFlag(true), m_transparencySettings(0x1F), m_clipSphereCenter(Vec3f(0.0f, 0.0f, 0.0f)) {
    unkF8 = 80.0f;
    m_gimmickData = NULL;
    m_unk1 = -1;
    m_nodeIndex = -1;
    m_isUpdate = false;
    m_isUseMdlNameForStartAnim = true;
    for (int i = 0; i < 10; i++) {
        m_visibleProductions[i] = NULL;
        m_visibleProductions[i + 10] = NULL;
    }
}

grGimmick::~grGimmick() {
    if (m_soundGenerators != NULL) {
        delete[] m_soundGenerators;
        m_soundGenerators = NULL;
    }
    if (m_soundEffects != NULL) {
        delete[] m_soundEffects;
        m_soundEffects = NULL;
    }
    if (m_effects != NULL) {
        delete[] m_effects;
        m_effects = NULL;
    }
    for (int i = 0; i < 10; i++) {
        if (m_visibleProductions[i] != NULL) {
            delete m_visibleProductions[i];
            m_visibleProductions[i] = NULL;
        }
        if (m_visibleProductions[i + 10] != NULL) {
            delete m_visibleProductions[i + 10];
            m_visibleProductions[i + 10] = NULL;
        }
    }
    if (m_tgtNode != NULL) {
        delete m_tgtNode;
    }
}

void grGimmick::startup(gfArchive* archive, u32 unk1, gfSceneRoot::LayerType layerType) {
    Ground::startup(archive, unk1, layerType);
}

void grGimmick::createFadeVisibleProduction(float length) {
    if (!(length <= 0.0f)) {
        m_visibleProductions[8] = grVisibleProductionFade::create(m_sceneModels[0], grVisibleProductionFade::Kind_FadeIn, length);
        m_visibleProductions[18] = grVisibleProductionFade::create(m_sceneModels[0], grVisibleProductionFade::Kind_FadeOut, length);
    }
}

// TODO: clean up, give variables real names
namespace jj_26A664 {

struct SimpleSoundData {
    u32 id;
    u16 repeatFrame;
};

extern "C" grVisibleProduction* create__30grVisibleProductionSoundEffectFP9grGimmickPQ29grGimmick16SimpleEffectData(grGimmick* owner, const SimpleSoundData* data);

extern "C" void createSoundEffectVisibleProductionForExcel__9grGimmickFUlUlUl(
    grGimmick* owner, const SimpleSoundData* data, const u32* index, grVisibleProduction** outputs) {
    if (data->id != 0xFFFFFFFFUL) {
        outputs[*index] = create__30grVisibleProductionSoundEffectFP9grGimmickPQ29grGimmick16SimpleEffectData(owner, data);
    }
}
}

void grGimmick::createEffectVisibleProductionForExcel(SimpleEffectData* simpleEffectData, u32* visProdIndexPtr, grVisibleProduction* visProds[]) {
    if (simpleEffectData->m_id != 0) {
        visProds[*visProdIndexPtr] = grVisibleProductionEffect::create(this, simpleEffectData);
    }
}

void grGimmick::setSimpleEffectVisibleProduction() {
    static u32 visibleProductionIndex = 4;
    SimpleEffectData simpleEffectData;
    createSimpleEffectData(&simpleEffectData, 0x1030006, "effect_locator");
    createEffectVisibleProductionForExcel(&simpleEffectData, &visibleProductionIndex, m_visibleProductions);
}

void grGimmick::processUpdate() {
    Ground::processUpdate();
    if (m_resFile.ptr() != NULL) {
        Ground::updateG3dProcCalcWorld();
    } else {
        m_hasUpdatedG3dCalcWorld = true;
    }
    float ratio = m_motionRatio;
    float frame = g_stGameFrame.m_frameDelta;
    fixedPosition(frame * ratio);
}

void grGimmick::update(float deltaFrame) {
    if (m_gimmickMotionPath != NULL) {
        if (m_motionPathFlags & 1) {
            setPos(&m_gimmickMotionPath->getPos());
        }
        if (m_motionPathFlags & 2) {
            setRot(&m_gimmickMotionPath->getRot());
        }
    }
    if (m_isSetup != true) {
        updateProduction(deltaFrame);
    }
}

// Moves the 3D generator of a playing sound to the gimmick, or to the node the sound is bound to.
static inline void updateSoundPos(grGimmick* self, u32 index) {
    if ((u32)self->m_soundEffects[index].m_id != 0xFFFFFFFF) {
        u32 nodeIndex = (u16)self->m_soundEffects[index].m_nodeIndex;
        if (nodeIndex == 0) {
            Vec3f pos = self->getPos();
            self->m_soundGenerators[(u16)self->m_soundEffects[index].m_generatorIndex].setPos(&pos);
        } else {
            Matrix matrix(true);
            self->getNodeMatrix(&matrix, 0, nodeIndex);
            Vec3f pos = matrix.getTranslation();
            self->m_soundGenerators[(u16)self->m_soundEffects[index].m_generatorIndex].setPos(&pos);
        }
    }
}

void grGimmick::updataGimmickSE(float deltaFrame) {
    if (g_stIsJustGameFrame) {
        for (u32 i = 0; i < m_soundEffectNum; i++) {
            if ((u32)m_soundEffects[i].m_id != 0xFFFFFFFF) {
                if (m_soundEffects[i].m_state == Effect_Info::State_Start &&
                    (float)(int)m_soundEffects[i].m_repeatFrame <= m_soundEffects[i].m_framesActive) {
                    m_soundGenerators[(u16)m_soundEffects[i].m_generatorIndex].startSE(m_soundEffects[i].m_handleId, 0);
                    m_soundEffects[i].m_state = Effect_Info::State_Active;
                    m_soundEffects[i].m_framesActive = 0.0f;
                }
                if (m_soundEffects[i].m_handleId >= 0 && m_soundEffects[i].m_state == Effect_Info::State_Active) {
                    updateSoundPos(this, i);
                    if (!m_soundGenerators[(u16)m_soundEffects[i].m_generatorIndex].isPlay(m_soundEffects[i].m_handleId)) {
                        stopGimmickSE(i);
                    }
                    if (m_soundEffects[i].m_endFrame != 0 &&
                        (float)(int)m_soundEffects[i].m_endFrame <= m_soundEffects[i].m_framesActive) {
                        stopGimmickSE(i);
                    }
                }
                m_soundEffects[i].m_framesActive += deltaFrame;
            }
        }
    }
}

void grGimmick::updataGimmickEffect(float deltaFrame) {
    if (g_stIsJustGameFrame) {
        for (u32 i = 0; i < m_effectNum; i++) {
            if (m_effects[i].m_id != 0) {
                if (m_effects[i].m_state == Effect_Info::State_Start &&
                    (float)(int)m_effects[i].m_repeatFrame <= m_effects[i].m_framesActive) {
                    m_effects[i].m_handleId = g_ecMgr->setEffect((EfID)m_effects[i].m_id);
                    if (m_effects[i].m_handleId == 0) {
                        OSReport("\x83\x47\x83\x74\x83\x46\x83\x4E\x83\x67\x82\xC9\x96\xB3\x8C\xF8\x82\xCC\x82\x68\x82\x63\x82\xAA\x90\x55\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42[%s] id = %d\n", m_taskName, m_effects[i].m_id);
                    }
                    m_effects[i].m_state = Effect_Info::State_Active;
                    m_effects[i].m_framesActive = 0.0f;
                }
                if (m_effects[i].m_handleId >= 0 && m_effects[i].m_state == Effect_Info::State_Active) {
                    setPRSGimmickEffect(i);
                    if (!g_ecMgr->isExistEffect(m_effects[i].m_handleId)) {
                        stopGimmickEffect(i);
                    }
                    if (m_effects[i].m_endFrame != 0 &&
                        (float)(int)m_effects[i].m_endFrame <= m_effects[i].m_framesActive) {
                        stopGimmickEffect(i);
                    }
                }
                m_effects[i].m_framesActive += deltaFrame;
            }
        }
    }
}

void grGimmick::updateProduction(float deltaFrame) {
    bool isExecuting = false;
    bool isAllFinished = true;
    for (int i = 0; i < 10; i++) {
        if (m_visibleProductions[i] != NULL) {
            m_visibleProductions[i]->updateProduct(deltaFrame);
            if (m_visibleProductions[i]->isFinished()) {
                m_visibleProductions[i]->setState(VisibleProduction_Standby);
            }
        }
        if (m_visibleProductions[i + 10] != NULL) {
            isExecuting = true;
            m_visibleProductions[i + 10]->updateProduct(deltaFrame);
            if (m_visibleProductions[i + 10]->isFinished()) {
                m_visibleProductions[i + 10]->setState(VisibleProduction_Standby);
            } else {
                isAllFinished = false;
            }
        }
    }
    if (isExecuting && isAllFinished) {
        Ground::setVisibilityAttachedEffect(0);
    }
}

void grGimmick::updateCallback(u32 index) {
    if ((int)m_calcWorldCallBack.m_numNodeCallbackData > 0) {
        nw4r::g3d::ScnMdl* model = m_sceneModels[index];
        if (model->m_calcWorldCallBack == NULL && model != NULL) {
            m_calcWorldCallBack.m_index = 0;
            model->m_calcWorldCallBack = &m_calcWorldCallBack;
            model->EnableScnMdlCallbackTiming(1);
            model->m_nodeIndex = m_calcWorldCallBack.m_nodeCallbackDatas[0].m_nodeIndex;
        }
    }
}

void grGimmick::fixedPosition(float deltaFrame) {
    updataGimmickSE(deltaFrame);
    updataGimmickEffect(deltaFrame);
}

void grGimmick::setTgtNode(const char* name) {
    if (name != NULL) {
        u32 len = strlen(name);
        if (len != 0) {
            // HYPOTHESIS: the original tests the name again before freeing the old copy.
            if (name != NULL) {
                delete m_tgtNode;
            }
            m_tgtNode = new (Heaps::StageInstance) char[len + 1];
            memset(m_tgtNode, 0, len + 1);
            strncpy(m_tgtNode, name, len);
        }
    }
}

char* grGimmick::getTgtNode() {
    return m_tgtNode;
}

// TODO: clean up, give variables real names
namespace jj_26B25C {
typedef unsigned char u8;
struct GimmickBase { char pad[0x3c]; };
class grGimmick : public GimmickBase {
public:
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual const char* getTgtNode();
    char pad40[4];
    void** models;
    char pad48[0x78];
    int nodeIndex;
    int targetNodeIndex;
    u8 nodeSet;
};
extern "C" u8 setNode__9grGimmickFv(grGimmick* self) {
    if (self->nodeSet == 1) return 1;
    int valid = 0;
    int nodeId = valid;
    nw4r::g3d::ResMdl resource;
    void* model = *self->models;
    if (model == 0) return 0;
    resource = nw4r::g3d::ResMdl(*(void**)((char*)model + 0xe8));
    if (!resource.IsValid()) return 0;
    self->nodeIndex = nodeId;
    nw4r::g3d::ResNode node = resource.GetResNode(self->getTgtNode());
    if (node.IsValid()) {
        nodeId = node.IsValid() ? node.ptr()->m_nodeIndex : nodeId;
        self->targetNodeIndex = nodeId;
    }
    if (self->nodeIndex != 0xffffffff && self->targetNodeIndex != 0xffffffff) valid = 1;
    else valid = 0;
    if (valid != 0) self->nodeSet = 1;
    return self->nodeSet;
}
}

// HYPOTHESIS: the inline helpers that fill one sound/effect slot; the names are those of the same helpers in
// gr_adventure_motion_ground.cpp.
// BYTES: the offset (and the scale) are default arguments: that decides where the offset copies of the repeated calls go.
inline void setSoundEffectInfo(grGimmick* gimmick, u32 index, grGimmick::SimpleEffectData* data, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (data->m_id > 0) {
        gimmick->m_soundEffects[index].m_id = data->m_id;
        gimmick->m_soundEffects[index].m_repeatFrame = (u16)data->m_repeatFrame;
        gimmick->m_soundEffects[index].m_nodeIndex = (u16)data->m_nodeIndex;
        gimmick->m_soundEffects[index].m_endFrame = (u16)data->m_endFrame;
        gimmick->m_soundEffects[index].m_generatorIndex = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

inline void setEffectInfo(grGimmick* gimmick, u32 index, grGimmick::SimpleEffectData* data, Vec2f offset = Vec2f(0.0f, 0.0f), float scale = 1.0f) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = (u16)data->m_repeatFrame;
        u32 nodeIndex = (u16)data->m_nodeIndex;
        if (nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        } else {
            gimmick->m_effects[index].m_nodeIndex = nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = (u16)data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

void grGimmick::createAttachMotionPath(grGimmickMotionPathInfo* motionPathInfo, stTriggerData* triggerData, const char* nodeName) {
    if (motionPathInfo->m_motionPathData->m_mdlIndex <= 9 || motionPathInfo->m_motionPathData->m_mdlIndex == 0xFF) {
        return;
    }
    m_motionRatio = motionPathInfo->m_motionPathData->m_motionRatio;
    m_gimmickMotionPath = grGimmickMotionPath::create(motionPathInfo->m_motionPathData->m_mdlIndex, nodeName, "grGimmickMotionPath");
    if (motionPathInfo->m_0xc != NULL || motionPathInfo->m_0x10 != NULL || motionPathInfo->m_0x14 != NULL) {
        m_gimmickMotionPath->createMotionPathSoundWork();
    }
    if (motionPathInfo->m_0x18 != NULL || motionPathInfo->m_0x1c != NULL || motionPathInfo->m_0x20 != NULL) {
        m_gimmickMotionPath->createMotionPathEffectWork();
    }
    m_motionPathFlags = motionPathInfo->m_motionPathFlags;
    m_gimmickMotionPath->setGimmickData(motionPathInfo->m_motionPathData);
    gfTask* child = m_gimmickMotionPath;
    child->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = child;
    } else {
        gfTask* task = m_attachedTask;
        while (task->m_nextTask != NULL) {
            task = task->m_nextTask;
        }
        task->m_nextTask = child;
    }
    m_gimmickMotionPath->startup(motionPathInfo->m_archive, 0, gfSceneRoot::Layer_Ground);
    for (u32 i = 0; i < 3; i++) {
        if (motionPathInfo->m_0xc != NULL && motionPathInfo->m_0xc[i].m_id > 0) {
            setSoundEffectInfo(m_gimmickMotionPath, i, &motionPathInfo->m_0xc[i]);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (motionPathInfo->m_0x10 != NULL && motionPathInfo->m_0x10[i].m_id > 0) {
            setSoundEffectInfo(m_gimmickMotionPath, i + 3, &motionPathInfo->m_0x10[i]);
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (motionPathInfo->m_0x14 != NULL && motionPathInfo->m_0x14[i].m_id > 0) {
            setSoundEffectInfo(m_gimmickMotionPath, i + 8, &motionPathInfo->m_0x14[i]);
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (motionPathInfo->m_0x18 != NULL && motionPathInfo->m_0x18[i].m_id > 0) {
            setEffectInfo(m_gimmickMotionPath, i, &motionPathInfo->m_0x18[i]);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (motionPathInfo->m_0x1c != NULL && motionPathInfo->m_0x1c[i].m_id > 0) {
            setEffectInfo(m_gimmickMotionPath, i + 3, &motionPathInfo->m_0x1c[i]);
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (motionPathInfo->m_0x20 != NULL && motionPathInfo->m_0x20[i].m_id > 0) {
            setEffectInfo(m_gimmickMotionPath, i + 8, &motionPathInfo->m_0x20[i]);
        }
    }
    m_gimmickMotionPath->playDefaultSE();
    if (triggerData != NULL) {
        if (triggerData->m_triggerId != 0) {
            stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0x32, triggerData);
            stActTriggerMotionPathMoveStart* start = new (Heaps::StageInstance) stActTriggerMotionPathMoveStart(m_gimmickMotionPath, motionPathInfo->m_motionPathData->m_motionRatio);
            stActTriggerMotionPathMoveStop* stop = new (Heaps::StageInstance) stActTriggerMotionPathMoveStop(m_gimmickMotionPath);
            if (triggerData->m_isValid) {
                trigger->setValidEdgeCallback(start);
                trigger->setUnValidEdgeCallback(stop);
            } else {
                trigger->setValidEdgeCallback(stop);
                trigger->setUnValidEdgeCallback(start);
                m_gimmickMotionPath->startMove();
            }
        } else {
            m_gimmickMotionPath->startMove();
        }
    } else {
        m_gimmickMotionPath->startMove();
    }
}

// TODO: clean up, give variables real names
namespace jj_26BB1C {
extern "C" void __dla__FPv(void*);
extern "C" void* __nwa__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void __ct__18grNodeCallbackDataFv();
extern "C" void* __construct_new_array(
    void*, void (*)(), void*, unsigned long, int);
extern "C" void setIdentity__6MatrixFv(void*);

extern const float lbl_27_rodata_4388;
extern const float lbl_27_rodata_4398;

struct Data {
    float a, b, c, d, e, f, g, h, i;
    float j, k, l, m, n, o, p, q, r;

    Data()
        : a(lbl_27_rodata_4388),
          b(lbl_27_rodata_4388),
          c(lbl_27_rodata_4388),
          d(lbl_27_rodata_4388),
          e(lbl_27_rodata_4388),
          f(lbl_27_rodata_4388),
          g(lbl_27_rodata_4398),
          h(lbl_27_rodata_4398),
          i(lbl_27_rodata_4398),
          j(lbl_27_rodata_4388),
          k(lbl_27_rodata_4388),
          l(lbl_27_rodata_4388),
          m(lbl_27_rodata_4388),
          n(lbl_27_rodata_4388),
          o(lbl_27_rodata_4388),
          p(lbl_27_rodata_4398),
          q(lbl_27_rodata_4398),
          r(lbl_27_rodata_4398) {}
};

struct Callback {
    int a, b;
    Data data;
    char matrix[48];
};

struct Gimmick {
    char pad[0xD4];
    Callback* callbacks;
    unsigned long count;
    int used;
};

extern "C" void makeCalcuCallback__9grGimmickFUlQ25Heaps8HeapType(
    Gimmick* self, unsigned long count, int heap)
{
    if (self->callbacks) {
        if (self->callbacks)
            __dla__FPv((char*)self->callbacks - 16);
    }

    self->callbacks = 0;
    self->count = count;
    self->used = 0;
    self->callbacks = (Callback*)__construct_new_array(
        __nwa__FUlQ25Heaps8HeapType(count * 128 + 16, heap),
        __ct__18grNodeCallbackDataFv, 0, 128, count);

    for (int i = 0; i < (int)count; i++) {
        Callback* cb = &self->callbacks[i];
        cb->a = 0;
        cb->b = 0;
        cb->data = Data();
        setIdentity__6MatrixFv(cb->matrix);
    }
}
}

void grGimmick::setCalcuCallbackRoot(u32 index) {
    if ((int)m_calcWorldCallBack.m_numNodeCallbackData > 0) {
        m_calcWorldCallBack.m_nodeCallbackDatas->m_nodeIndex = 0;
        m_calcWorldCallBack.m_nodeCallbackDatas->m_flags = index;
    }
}

static inline void loadChrRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmChrNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmChr anim = modelAnim->m_resFile.GetResAnmChr(index);
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
        if (anim.IsValid()) {
            nw4r::g3d::AnmObjChrRes* anmObj = nw4r::g3d::AnmObjChrRes::Construct(allocator, &instanceSize, anim, resMdl, false);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjChrRes != NULL) {
                    modelAnim->m_anmObjChrRes->Destroy();
                }
                modelAnim->m_anmObjChrRes = anmObj;
            }
        }
    }
}

static inline void loadChr(gfModelAnimation* modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadChrRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeNodeAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        loadChr(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindNodeAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
    }
}

static inline void loadVisRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmVisNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmVis anim = modelAnim->m_resFile.GetResAnmVis(index);
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
        if (anim.IsValid()) {
            nw4r::g3d::AnmObjVisRes* anmObj = nw4r::g3d::AnmObjVisRes::Construct(allocator, &instanceSize, anim, resMdl);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjVisRes != NULL) {
                    modelAnim->m_anmObjVisRes->Destroy();
                }
                modelAnim->m_anmObjVisRes = anmObj;
            }
        }
    }
}

static inline void loadVis(gfModelAnimation* modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadVisRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeVisibleAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        loadVis(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindVisibleAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
    }
}

static inline void loadTexPatRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmTexPatNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmTexPat anim = modelAnim->m_resFile.GetResAnmTexPat(index);
        if (anim.IsValid()) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
            nw4r::g3d::AnmObjTexPatRes* anmObj = nw4r::g3d::AnmObjTexPatRes::Construct(allocator, &instanceSize, anim, resMdl, false);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjTexPatRes != NULL) {
                    modelAnim->m_anmObjTexPatRes->Destroy();
                }
                modelAnim->m_anmObjTexPatRes = anmObj;
            }
        }
    }
}

static inline void loadTexPat(gfModelAnimation* modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadTexPatRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeTexAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        loadTexPat(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindTexAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
    }
}

static inline void loadTexSrtRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmTexSrtNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmTexSrt anim = modelAnim->m_resFile.GetResAnmTexSrt(index);
        if (anim.IsValid()) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
            nw4r::g3d::AnmObjTexSrtRes* anmObj = nw4r::g3d::AnmObjTexSrtRes::Construct(allocator, &instanceSize, anim, resMdl, false);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjTexSrtRes != NULL) {
                    modelAnim->m_anmObjTexSrtRes->Destroy();
                }
                modelAnim->m_anmObjTexSrtRes = anmObj;
            }
        }
    }
}

static inline void loadTexSrt(gfModelAnimation* modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadTexSrtRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeTexSrtAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        loadTexSrt(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindTexSrtAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
    }
}

static inline void loadClrRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmClrNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmClr anim = modelAnim->m_resFile.GetResAnmClr(index);
        if (anim.IsValid()) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
            nw4r::g3d::AnmObjMatClrRes* anmObj = nw4r::g3d::AnmObjMatClrRes::Construct(allocator, &instanceSize, anim, resMdl, false);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjMatClrRes != NULL) {
                    modelAnim->m_anmObjMatClrRes->Destroy();
                }
                modelAnim->m_anmObjMatClrRes = anmObj;
            }
        }
    }
}

static inline void loadClr(gfModelAnimation* modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadClrRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeMatColAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        loadClr(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindMatColAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
    }
}

static inline void loadShpRes(gfModelAnimation* modelAnim, nw4r::g3d::ResMdl resMdl, u32 index) {
    if (index < modelAnim->m_resFile.GetResAnmShpNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmShp anim = modelAnim->m_resFile.GetResAnmShp(index);
        if (anim.IsValid()) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
            nw4r::g3d::AnmObjShpRes* anmObj = nw4r::g3d::AnmObjShpRes::Construct(allocator, &instanceSize, anim, resMdl, false);
            if (anmObj != NULL) {
                anmObj->Bind(resMdl);
                if (modelAnim->m_anmObjShpRes != NULL) {
                    anmObj->Destroy();
                }
                modelAnim->m_anmObjShpRes = anmObj;
            }
        }
    }
}

// BYTES: the model animation is passed by reference here (its load is ordered after the scene model's).
static inline void loadShp(gfModelAnimation* const& modelAnim, nw4r::g3d::ScnMdl* sceneModel, u32 index) {
    loadShpRes(modelAnim, static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl, index);
}

void grGimmick::changeShapeAnim(u32 index, u32 modelAnimIndex) {
    if (m_modelAnims != NULL) {
        m_modelAnims[modelAnimIndex]->unbindShapeAnim(m_sceneModels[0]);
        loadShp(m_modelAnims[modelAnimIndex], m_sceneModels[modelAnimIndex], index);
        m_modelAnims[modelAnimIndex]->bindShapeAnim(m_sceneModels[modelAnimIndex]);
        m_modelAnims[modelAnimIndex]->setFrame(0.0f);
        m_modelAnims[modelAnimIndex]->m_anmObjShpRes->SetUpdateRate(1.0f);
    }
}

void grGimmick::setMotionRatio(float ratio) {
    m_motionRatio = ratio;
    if (m_gimmickMotionPath != NULL) {
        m_gimmickMotionPath->setFrameUpdate(ratio);
    }
}

void grGimmick::setMaterialAlpha(const char* name, u32 alpha) {
    nw4r::g3d::ResMdl resMdl;
    nw4r::g3d::ResMat resMat;
    nw4r::g3d::ResMatChan resMatChan;
    GXColor color = nw4r::ut::Color(0xFFFFFFFF);
    nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
    if (scnMdl != NULL) {
        resMdl = scnMdl->m_resMdl;
        if (resMdl.IsValid()) {
            resMat = resMdl.GetResMat(name);
            if (resMat.IsValid()) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, resMat.ref().m_id);
                resMatChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
                if (resMatChan.IsValid()) {
                    resMatChan.GXGetChanMatColor(GX_ALPHA0, &color);
                    color.a = alpha;
                    resMatChan.GXSetChanMatColor(GX_ALPHA0, color);
                    resMat.DCStore(false);
                }
            }
        }
    }
}

// BYTES: ykDynamicCastScnMdl with the check's result in a flag of its own (the flag gets the lower register).
static inline nw4r::g3d::ScnMdl* grDynamicCastScnMdl(nw4r::g3d::ScnMdl* obj) {
    bool isScnMdl = false;
    if (obj != NULL && ykIsDerivedFrom(obj, ykTypeObj(TYPE_NAME__Q34nw4r3g3d6ScnMdl))) {
        isScnMdl = true;
    }
    if (isScnMdl) {
        return obj;
    }
    return NULL;
}

// The base colour of a channel of a material of one scene model.

static inline bool grFindResMat(nw4r::g3d::ScnMdl* scnMdl, const char* name, nw4r::g3d::ResMat* out) {
    bool found;
    if (scnMdl != NULL) {
        nw4r::g3d::ResMdl resMdl = scnMdl->m_resMdl;
        *out = resMdl.GetResMat(name);
        found = true;
    } else {
        found = false;
    }
    return found;
}

// MATCH-ONLY: __restrict lets the model index load before the stack stores, as the original does.
u32 grGimmick::getMaterialColor(int* __restrict channel, const char* name, u32* __restrict sceneModelIndex) {
    GXColor color = {0, 0, 0, 0};
    nw4r::g3d::ScnMdl* scnMdl = grDynamicCastScnMdl(m_sceneModels[*sceneModelIndex]);
    nw4r::g3d::ResMat resMat;
    if (scnMdl != NULL) {
        {
            if (grFindResMat(scnMdl, name, &resMat)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, resMat.ref().m_id);
                nw4r::g3d::ResMatChan resMatChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
                resMatChan.GXGetChanMatColor((GXChannelID)*channel, &color);
                resMat.DCStore(false);
                return *reinterpret_cast<u32*>(&color);
            }
        }
    }
    return *reinterpret_cast<u32*>(&color);
}

// MATCH-ONLY: __restrict lets the model index load before the stack stores, as the original does.
u32 grGimmick::getMaterialTevColor(int* __restrict reg, const char* name, u32* __restrict sceneModelIndex) {
    GXColor color = {0, 0, 0, 0};
    nw4r::g3d::ScnMdl* scnMdl = grDynamicCastScnMdl(m_sceneModels[*sceneModelIndex]);
    nw4r::g3d::ResMat resMat;
    if (scnMdl != NULL) {
        {
            if (grFindResMat(scnMdl, name, &resMat)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, resMat.ref().m_id);
                nw4r::g3d::ResMatTevColor tevColor = access.GetResMatTevColor(false);
                tevColor.GXGetTevColor((GXTevRegID)*reg, &color);
                tevColor.DCStore(false);
                resMat.DCStore(false);
                return *reinterpret_cast<u32*>(&color);
            }
        }
    }
    return *reinterpret_cast<u32*>(&color);
}

// MATCH-ONLY: __restrict lets the color load before the stack stores, as the original does.
void grGimmick::setMaterialColor(u32* __restrict channel, const char* name, u32* __restrict color, u32* sceneModelIndex) {
    nw4r::g3d::ScnMdl* scnMdl = grDynamicCastScnMdl(m_sceneModels[*sceneModelIndex]);
    nw4r::g3d::ResMat resMat;
    if (scnMdl != NULL) {
        {
            if (grFindResMat(scnMdl, name, &resMat)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, resMat.ref().m_id);
                nw4r::g3d::ResMatChan resMatChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
                resMatChan.GXSetChanMatColor((GXChannelID)*channel, *reinterpret_cast<GXColor*>(color));
                resMat.DCStore(false);
            }
        }
    }
}

// MATCH-ONLY: __restrict lets the color load before the stack stores, as the original does.
void grGimmick::setMaterialTevColor(u32* __restrict reg, const char* name, u32* __restrict color, u32* sceneModelIndex) {
    nw4r::g3d::ScnMdl* scnMdl = grDynamicCastScnMdl(m_sceneModels[*sceneModelIndex]);
    nw4r::g3d::ResMat resMat;
    if (scnMdl != NULL) {
        {
            if (grFindResMat(scnMdl, name, &resMat)) {
                nw4r::g3d::ScnMdl::CopiedMatAccess access(scnMdl, resMat.ref().m_id);
                nw4r::g3d::ResMatTevColor tevColor = access.GetResMatTevColor(false);
                tevColor.GXSetTevColor((GXTevRegID)*reg, *reinterpret_cast<GXColor*>(color));
                tevColor.DCStore(false);
                resMat.DCStore(false);
            }
        }
    }
}

void grGimmick::bindData(gfArchive* data) {
    if (m_mdlIndex == -1) {
        return;
    }
    nw4r::g3d::ResFile mdlFile(data->getData(Data_Type_Model, m_mdlIndex, 0xFFFE));
    if (!mdlFile.IsValid()) {
        OSReport("TaskName = %s; mdlindex = %d\n", m_taskName, m_mdlIndex);
        return;
    }
    nw4r::g3d::ResFile::Init(&mdlFile);
    bool isBound = mdlFile.Bind();
    if (!isBound) {
        for (u32 i = 0; i < 0x100; i++) {
            nw4r::g3d::ResFile texFile(data->getData(Data_Type_Tex, i, 0xFFFE));
            if (texFile.IsValid()) {
                if (!m_hasBindedData) {
                    nw4r::g3d::ResFile::Init(&texFile);
                    m_hasBindedData = true;
                }
                isBound = mdlFile.Bind(texFile);
            }
            if (isBound == true) {
                break;
            }
        }
    }
    if (!isBound) {
        OSReport("================================================================ \n");
        OSReport("= \n");
        // "= the texture binding of the model failed, so the details are listed"
        OSReport("= モデルのテクスチャ関連付けに失敗したので詳細を記述します \n");
        OSReport("= \n");
        OSReport("================================================================ \n");
        OSReport("タスク[%s]の \n", m_taskName);
        for (u32 i = 0; i < mdlFile.GetResMdlNumEntries(); i++) {
            nw4r::g3d::ResMdlData* mdl = mdlFile.GetResMdl(i).ptr();
            OSReport("\tモデル[%s]が探しているテクスチャは \n", mdl->m_toName != 0 ? (const char*)mdl + mdl->m_toName : NULL);
            for (u32 j = 0; j < mdlFile.GetResMdl(i).GetResMatNumEntries(); j++) {
                nw4r::g3d::ResMatData* mat = mdlFile.GetResMdl(i).GetResMat(j).ptr();
                OSReport("\t\tマテリアル[%s]の、", mat->m_name != 0 ? (const char*)mat + mat->m_name : NULL);
                for (u32 k = 0; k < mdlFile.GetResMdl(i).GetResMat(j)->m_numTextures; k++) {
                    nw4r::g3d::ResMatData* texMat = mdlFile.GetResMdl(i).GetResMat(j).ptr();
                    // HYPOTHESIS: the 0x34-byte texture references of the material; the first word is the name's offset.
                    s32* ref = (s32*)(texMat->m_offToMatRefs != 0 ? (char*)texMat + texMat->m_offToMatRefs : NULL) + k * 13;
                    OSReport("\t\t\tテクスチャ名[%s]です \n", *ref != 0 ? (const char*)ref + *ref : NULL);
                }
            }
        }
    }
}

void grGimmick::createIsValidTrigger(stTriggerData* triggerData) {
    if (triggerData->m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, triggerData);
        gfCallBack* validCB = new (Heaps::StageInstance) stActTriggerGroundValid(true, this);
        stActTriggerGroundValid* invalidCB = new (Heaps::StageInstance) stActTriggerGroundValid(false, this);
        if (triggerData->m_isValid) {
            trigger->setValidEdgeCallback(validCB);
            trigger->setUnValidEdgeCallback(invalidCB);
        } else {
            trigger->setValidEdgeCallback(invalidCB);
            trigger->setUnValidEdgeCallback(validCB);
        }
    }
}

void grGimmick::createSoundWork(u32 unk1, u32 unk2) {
    if (m_soundGenerators != NULL) {
        delete[] m_soundGenerators;
        m_soundGenerators = NULL;
    }
    if (m_soundEffects != NULL) {
        delete[] m_soundEffects;
        m_soundEffects = NULL;
    }
    m_soundGeneratorNum = unk2;
    m_soundGenerators = new (Heaps::StageInstance) snd3DGenerator[unk2];
    m_soundEffectNum = unk1;
    m_soundEffects = new (Heaps::StageInstance) Effect_Info[unk1];
    for (u32 i = 0; i < m_soundEffectNum; i++) {
        Effect_Info* info = &m_soundEffects[i];
        info->m_state = Effect_Info::State_Inactive;
        info->m_framesActive = 0.0f;
        info->m_handleId = -1;
        info->m_generatorIndex = 0;
        info->m_offsetPos = Vec2f(0.0f, 0.0f);
        m_soundEffects[i].m_repeatFrame = 0;
        m_soundEffects[i].m_id = -1;
        m_soundEffects[i].m_scale = 1.0f;
    }
}

// BYTES: the direct accesses index with a signed value, the inlined helpers with the unsigned parameter.
void grGimmick::startGimmickSE(u32 index) {
    if ((u32)m_soundEffects[(int)index].m_id != 0xFFFFFFFF) {
        if (m_soundEffects[(int)index].m_handleId != -1 &&
            m_soundGenerators[(u16)m_soundEffects[(int)index].m_generatorIndex].isPlay(m_soundEffects[(int)index].m_handleId)) {
            stopGimmickSE(index);
        }
        m_soundEffects[(int)index].m_state = Effect_Info::State_Start;
        m_soundEffects[(int)index].m_framesActive = 0.0f;
        m_soundEffects[(int)index].m_handleId = m_soundGenerators[(u16)m_soundEffects[(int)index].m_generatorIndex].prepareSE((SndID)m_soundEffects[(int)index].m_id, -1);
        if (m_soundEffects[(int)index].m_handleId == -1) {
            m_soundEffects[(int)index].m_state = Effect_Info::State_Inactive;
            OSReport("\x82\x72\x82\x64\x82\xC9\x96\xB3\x8C\xF8\x82\xCC\x82\x68\x82\x63\x82\xAA\x90\x55\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42\x49\x44 = %d [%s]\n", m_soundEffects[(int)index].m_id, m_taskName);
            return;
        }
        updateSoundPos(this, index);
    }
}

void grGimmick::stopGimmickSE(u32 index) {
    if (m_soundEffects[index].m_handleId >= 0) {
        m_soundGenerators[(u16)m_soundEffects[index].m_generatorIndex].stopSE(m_soundEffects[index].m_handleId, 0);
        Effect_Info* info = &m_soundEffects[index];
        info->m_state = Effect_Info::State_Inactive;
        info->m_framesActive = 0.0f;
        info->m_handleId = -1;
        info->m_generatorIndex = 0;
        info->m_offsetPos = Vec2f(0.0f, 0.0f);
    }
}

void grGimmick::createEffectWork(int numEffects) {
    if (m_effects != NULL) {
        delete[] m_effects;
        m_effects = NULL;
    }
    m_effectNum = numEffects;
    m_effects = new (Heaps::StageInstance) Effect_Info[numEffects];
    for (u32 i = 0; i < m_effectNum; i++) {
        Effect_Info* info = &m_effects[i];
        info->m_state = Effect_Info::State_Inactive;
        info->m_framesActive = 0.0f;
        info->m_handleId = -1;
        info->m_generatorIndex = 0;
        info->m_offsetPos = Vec2f(0.0f, 0.0f);
        m_effects[i].m_repeatFrame = 0;
        m_effects[i].m_id = 0;
        m_effects[i].m_scale = 1.0f;
    }
}

void grGimmick::startGimmickEffect(u32 index) {
    if (m_effects[index].m_id != 0) {
        m_effects[index].m_state = Effect_Info::State_Start;
        m_effects[index].m_framesActive = 0.0f;
    }
}

void grGimmick::stopGimmickEffect(u32 index) {
    if (m_effects[index].m_handleId >= 0) {
        g_ecMgr->endEffect(m_effects[index].m_handleId);
        Effect_Info* info = &m_effects[index];
        info->m_state = Effect_Info::State_Inactive;
        info->m_framesActive = 0.0f;
        info->m_handleId = -1;
        info->m_generatorIndex = 0;
        info->m_offsetPos = Vec2f(0.0f, 0.0f);
    }
}

// MATCH-ONLY: __restrict lets the copy of the position load before the stack stores, as the original does.
void grGimmick::setPosGimmickEffect(u32 index, Vec3f* __restrict pos) {
    if (m_effects[index].m_id != 0) {
        g_ecMgr->setPos(m_effects[index].m_handleId, &Vec3f(*pos));
    }
}

// HYPOTHESIS: the rotation and scale counterparts of setPosGimmickEffect, inline in the original (each call's copy of the
// vector sits with the locals of the inlined functions); named after the ecMgr functions they call.
static inline void setRot(grGimmick* gimmick, u32 index, Vec3f* rot) {
    if (gimmick->m_effects[index].m_id != 0) {
        g_ecMgr->setRot(gimmick->m_effects[index].m_handleId, &Vec3f(*rot));
    }
}

static inline void setScl(grGimmick* gimmick, u32 index, Vec3f* scale) {
    if (gimmick->m_effects[index].m_id != 0) {
        g_ecMgr->setScl(gimmick->m_effects[index].m_handleId, &Vec3f(*scale));
    }
}

void grGimmick::setPRSGimmickEffect(u32 index) {
    u32 nodeIndex = (u16)m_effects[index].m_nodeIndex;
    Matrix matrix(true);
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    if (nodeIndex == 0) {
        scale = getScale() * m_effects[index].m_scale;
        Vec3f baseRot = getRot() * 3.1415927f / 180.0f;
        setPosGimmickEffect(index, &(getPos() + Vec3f(m_effects[index].m_offsetPos, 0.0f)));
        ::setRot(this, index, &baseRot);
        ::setScl(this, index, &scale);
    } else {
        getNodeMatrix(&matrix, 0, nodeIndex);
        float z = matrix.m[2][3];
        float y = matrix.m[1][3];
        float x = matrix.m[0][3];
        pos.m_x = x;
        pos.m_y = y;
        pos.m_z = z;
        matrix.getRotate(&rot);
        getScalingFactor(&matrix, &scale);
        Vec3fAdd(&pos, &pos, &Vec3f(m_effects[index].m_offsetPos, 0.0f));
        Vec3fScale(&scale, &scale, m_effects[index].m_scale);
        setPosGimmickEffect(index, &pos);
        ::setRot(this, index, &rot);
        ::setScl(this, index, &scale);
    }
}

void grGimmick::setVisibilityAttachedEffect(u32 visibility) {
    bool isNotExecuted = true;
    if (visibility != 0) {
        for (int i = 0; i < 10; i++) {
            if (m_visibleProductions[i] != NULL) {
                if (m_visibleProductions[i]->isStandby()) {
                    if (m_visibleProductions[i + 10] != NULL) {
                        m_visibleProductions[i + 10]->setState(VisibleProduction_Standby);
                    }
                    m_visibleProductions[i]->setStart();
                }
            }
        }
        Ground::setVisibilityAttachedEffect(1);
    } else if (visibility == 0) {
        for (int i = 0; i < 10; i++) {
            if (m_visibleProductions[i + 10] != NULL) {
                if (m_visibleProductions[i + 10]->isStandby()) {
                    if (m_visibleProductions[i] != NULL) {
                        m_visibleProductions[i]->setState(VisibleProduction_Standby);
                    }
                    m_visibleProductions[i + 10]->setStart();
                    isNotExecuted = false;
                }
            }
        }
        if (isNotExecuted) {
            Ground::setVisibilityAttachedEffect(0);
        }
    }
}

void grGimmick::setTransparencyFlag(char flag) {
    reinterpret_cast<char&>(m_transparencyFlag) = flag; // BYTES: the raw byte is stored, not a normalized bool
}

void grGimmick::invalidatedByCameraClipping() {
    if (m_transparencySettings != 0) {
        gfCamera* camera = CameraController::getInstance()->getCameraInternal();
        if (camera != NULL) {
            gfCamera::ClipSphere sphere;
            Vec3f center = getPos();
            float radius = unkF8;
            m_clipSphereCenter.m_x = center.m_x;
            m_clipSphereCenter.m_y = center.m_y;
            m_clipSphereCenter.m_z = center.m_z;
            sphere.center.m_x = center.m_x;
            sphere.center.m_y = center.m_y;
            sphere.center.m_z = center.m_z;
            sphere.radius = radius;
            if (!camera->isClipIn(&sphere)) {
                if (m_transparencyFlag) {
                    setTransparency(0, m_transparencySettings);
                }
            } else if (!m_transparencyFlag) {
                setTransparency(1, m_transparencySettings);
            }
        }
    }
}

void grGimmick::setAttachPathdataFrame(float frame) {
    if (m_gimmickMotionPath != NULL) {
        m_gimmickMotionPath->setFrame(frame);
    }
}

void grGimmick::createSimpleEffectData(SimpleEffectData* simpleEffectData, int effectId, const char* nodeName) {
    u32 nodeIndex = getNodeIndex(0, nodeName);
    simpleEffectData->m_id = effectId;
    simpleEffectData->m_repeatFrame = 0;
    simpleEffectData->m_nodeIndex = nodeIndex;
    simpleEffectData->m_endFrame = 0;
    simpleEffectData->m_0xc = 0;
}

void grGimmick::dbDispInvalidatedByCameraClippingSphere() { }

void grGimmick::setTransparency(u32 flag, u32 settings) {
    if (settings & 0x10) {
        setVisibilityByClipping(flag);
    }
    if (settings & 1) {
        setEnableCollisionStatusByClipping(flag);
    }
    reinterpret_cast<char&>(m_transparencyFlag) = flag; // BYTES: the raw byte is stored, not a normalized bool
}

void grGimmick::setPos(Matrix* matrix) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        float x = matrix->m[0][3];
        float y = matrix->m[1][3];
        data->m_pos.m_x = x;
        float z = matrix->m[2][3];
        data->m_pos.m_y = y;
        data->m_pos.m_z = z;
    }
}

void grGimmick::setPos(Vec3f* pos) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        float x = pos->m_x;
        float y = pos->m_y;
        data->m_pos.m_x = x;
        float z = pos->m_z;
        data->m_pos.m_y = y;
        data->m_pos.m_z = z;
    }
}

void grGimmick::setPos(float x, float y, float z) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        data->m_pos.m_x = x;
        data->m_pos.m_y = y;
        data->m_pos.m_z = z;
    }
}

Vec3f grGimmick::getPos() {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        if (data->m_flags & 8) {
            float z = data->m_matrix.m[2][3];
            float y = data->m_matrix.m[1][3];
            float x = data->m_matrix.m[0][3];
            data->m_pos.m_x = x;
            data->m_pos.m_y = y;
            data->m_pos.m_z = z;
        }
        return m_calcWorldCallBack.m_nodeCallbackDatas->m_pos;
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

void grGimmick::setRot(Vec3f* rot) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        float x = rot->m_x;
        float y = rot->m_y;
        data->m_rot.m_x = x;
        float z = rot->m_z;
        data->m_rot.m_y = y;
        data->m_rot.m_z = z;
    }
}

void grGimmick::setRot(float x, float y, float z) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        data->m_rot.m_x = x;
        data->m_rot.m_y = y;
        data->m_rot.m_z = z;
    }
}

Vec3f grGimmick::getRot() {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        return data->m_rot;
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

void grGimmick::setScale(Vec3f* scale) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        float x = scale->m_x;
        float y = scale->m_y;
        data->m_scale.m_x = x;
        float z = scale->m_z;
        data->m_scale.m_y = y;
        data->m_scale.m_z = z;
    }
}

void grGimmick::setScale(float x, float y, float z) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        data->m_scale.m_x = x;
        data->m_scale.m_y = y;
        data->m_scale.m_z = z;
    }
}

Vec3f grGimmick::getScale() {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        return data->m_scale;
    }
    return Vec3f(1.0f, 1.0f, 1.0f);
}

void grGimmick::setMatrix(Matrix* matrix) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        data->m_matrix = *matrix;
    }
}

void grGimmick::getMatrix(Matrix* matrix) {
    grNodeCallbackData* data = m_calcWorldCallBack.m_nodeCallbackDatas;
    if (data != NULL) {
        *matrix = data->m_matrix;
    } else {
        matrix->setIdentity();
    }
}

void grGimmick::renderDebug() {
    gfCameraManager::getManager()->m_cameras[0].setGX();
}

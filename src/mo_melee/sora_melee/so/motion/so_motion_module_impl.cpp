#define SO_MOTION_MODULE_IMPL_UNIT
#define SO_MOTION_MODULE_IMPL_PART3_UNIT // the out-of-line constructor and destructor of soAnimCmdAddressPack
#define SO_MOTION_NODE_ANIM_DECLS
#define SO_MOTION_DATA_FLAGS
#define SO_LINK_MOTION_MODULE_ARGS
#define NW4R_G3D_RESFILE_GETRESANMCHR_INT
#define SO_ANIM_CMD_MODULE_IMPL_UNIT
#define SO_ATTRIBUTE_FLAG_TRIVIAL_DTOR
#define MT_VEC3F_DIV_SCALE
#define MT_VEC3F_DIV_CONST
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS
#define MT_VEC3F_SUB_FRESH_REGS
#define NW4R_G3D_CHR_ANM_RESULT_FIELDS
#define SO_MOTION_ADD_OTHER_ANIM_RES_FILE
#define AC_CMD_ARG_LIST_NONCONST
#define SO_GROUND_MODULE_IMPL_CTOR // the copied argument list tests its own pointer
#define SO_ANIM_CMD_ARG_LIST_FLOAT
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_calcworld.h>
#include <nw4r/g3d/g3d_resdict.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <so/anim/so_anim_cmd_arg_list.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/so_common_data_accesser.h>
#include <so/so_heap_module.h>
#include <so/slow/so_slow_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/model/so_model_module_simple.h>
#include <so/posture/so_posture_module_simple.h>

namespace nw4r {
namespace g3d {
// The name dictionary of a resource (the lookup is defined in src/nw4r/g3d/res/g3d_resdict.cpp).
class ResDic : public ResCommon<ResDicData> {
public:
    ResDic(void* data) : ResCommon(data) { }
    s32 GetIndex(const char* name) const;
};
} // namespace g3d
} // namespace nw4r

namespace {

class soMotionAnimObjCacheModuleIface {
public:
    virtual bool isNull();
    virtual nw4r::g3d::AnmObjChrRes* unk0C(s32 kind); // HYPOTHESIS: the cached animation of the motion, or NULL
    virtual bool setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, u32 cacheSize);
    virtual bool isCached(s32 kind);
    virtual void destroyAnimChrAll();
};

class AnmObjChrResView {
public:
    virtual void v08();
    virtual void v0c();
    virtual ~AnmObjChrResView();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual const nw4r::g3d::ChrAnmResult* GetResult(nw4r::g3d::ChrAnmResult* result, u32 idx); // 0x38
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual int Bind(nw4r::g3d::ResMdl mdl, u32 target, int option);              // 0x50
    virtual void Release(nw4r::g3d::ResMdl mdl, u32 target, int option);          // 0x54
};

inline AnmObjChrResView* anmChrView(nw4r::g3d::AnmObjChrRes* p) {
    return reinterpret_cast<AnmObjChrResView*>(p);
}

// One animated node whose partial cancel offset is added on top of the motion's own translation.
struct PartialCancelNode {
    u32 nodeId; // -1: unused
    Vec3f offset;
};

struct PartialCancelNodeData {
    int num;
    PartialCancelNode* nodes;
};

struct MotionExt {
    void* termPacks;                                // 0x140
    PartialCancelNodeData* partialCancelNodeData;   // 0x144
    soMotionAnimObjCacheModuleIface* animObjCache;  // 0x148
    float shareAdjustNodeVal;                       // 0x14c
    int shareAdjustNodeId;                          // 0x150
    soArray<u32>* shareCancelNodes;                 // 0x154
};

struct MotionFlags {
    u8 transMove : 1;               // 0x164 bit 0 (0x80)
    u8 transMoveSpeedNoScale : 1;   // 0x164 bit 1 (0x40)
    u8 shareCancelNode : 1;         // 0x164 bit 2 (0x20)
    u8 shareAdjustNode : 1;         // 0x164 bit 3 (0x10)
    u8 processFixPositionDone : 1;  // 0x164 bit 4 (0x08)
    u8 secondaryTransMove : 1;      // 0x164 bit 5 (0x04)
    u8 onlyChr : 1;                 // 0x164 bit 6 (0x02)
    u8 enablePartialCancelNode : 1; // 0x164 bit 7 (0x01)

    u8 noComp : 1;                         // 0x165 bit 0 (0x80)
    u8 unk357_1 : 1;                       // 0x165 bit 1 (0x40)
    u8 postModeMain : 2;                   // 0x165 bits 2..3 (0x30)
    u8 postModePartial : 2;                // 0x165 bits 4..5 (0x0c)
    u8 forceImmediatelyStatusInterpret : 1;// 0x165 bit 6 (0x02)
    u8 unk357_7 : 1;                       // 0x165 bit 7 (0x01)
};

inline MotionExt* motionExt(soMotionModuleImpl* self) {
    return reinterpret_cast<MotionExt*>(self->unk320);
}

inline MotionFlags* motionFlags(soMotionModuleImpl* self) {
    return reinterpret_cast<MotionFlags*>(&self->m_shareAnimObjPartialSlot + 1);
}

} // namespace

inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) {}
inline soMotionChangeParam::~soMotionChangeParam() {}

soPartialAnim::soPartialAnim() : m_kind(-1), m_secondaryKind(-1) {}
soPartialAnim::~soPartialAnim() {}
soOtherAnim::soOtherAnim() : m_kind(-1) {}
soOtherAnim::~soOtherAnim() {}
soMotionModuleImpl::soMotionModuleImpl(soModuleAccesser* acc, soArrayFixed<const soMotionData>* motionData, soTransitionModule* transition, soArray<soPartialAnim>* partialAnims, soArray<soOtherAnim>* otherAnims, soArray<soTransitionTermPack>* termPacks, soArray<u32>* shareCancelNodes, s16 unitId, bool singleResFile, soMotionAnimObjCacheModule* animObjCache) :
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), -1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), static_cast<s8>(-1)),
    soModelEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), -1),
    soEventPresenter<soMotionEventObserver>(unitId, 0xa, soEventPresenterLocalStoreTag()),
    m_dataAccesser(motionData),
    m_kind(-1),
    m_weight(1.0f),
    m_prevWeight(1.0f),
    m_saveWeight(1.0f),
    m_weightRate(0.0f),
    m_secondaryKind(-1),
    m_partialAnims(partialAnims),
    m_otherAnims(otherAnims),
    m_anmObjChrBlend(NULL),
    m_transNTranslate(0.0f, 0.0f, 0.0f),
    m_transMoveSpeed(0.0f, 0.0f, 0.0f),
    m_secondaryTransNTranslate(0.0f, 0.0f, 0.0f),
    m_secondaryTransMoveSpeed(0.0f, 0.0f, 0.0f),
    m_transitionModule(transition) {
    motionExt(this)->termPacks = termPacks;
    motionExt(this)->partialCancelNodeData = NULL;
    motionExt(this)->animObjCache = reinterpret_cast<soMotionAnimObjCacheModuleIface*>(animObjCache);
    motionExt(this)->shareAdjustNodeVal = 1.0f;
    motionExt(this)->shareAdjustNodeId = -1;
    motionExt(this)->shareCancelNodes = shareCancelNodes;
    m_shareAnimObjKind = -1;
    m_shareAnimObjPartialKind = -1;
    m_shareAnimObjPartialSlot = -1;
    motionFlags(this)->transMove = false;
    motionFlags(this)->transMoveSpeedNoScale = false;
    motionFlags(this)->shareCancelNode = 0;
    motionFlags(this)->shareAdjustNode = 0;
    motionFlags(this)->processFixPositionDone = false;
    motionFlags(this)->secondaryTransMove = false;
    motionFlags(this)->onlyChr = false;
    motionFlags(this)->enablePartialCancelNode = false;
    motionFlags(this)->noComp = false;
    motionFlags(this)->unk357_1 = false;
    motionFlags(this)->postModeMain = 0;
    motionFlags(this)->postModePartial = 0;
    motionFlags(this)->forceImmediatelyStatusInterpret = false;
    motionFlags(this)->unk357_7 = false;
    m_moduleAccesser = acc;
    unk16C = singleResFile;
}

soMotionModule::~soMotionModule() {}

soMotionModuleImpl::~soMotionModuleImpl() {
    clearAnim();
    if (m_anmObjChrBlend != NULL) {
        m_anmObjChrBlend->Destroy();
        m_anmObjChrBlend = NULL;
    }
    nw4r::g3d::ResFile resFile(getResFileData(0, 0));
    if (resFile.IsValid()) {
        resFile.Release();
    }
}

void soMotionModuleImpl::setData(void* data) {
    m_dataAccesser.setData(static_cast<soSet<const soMotionData>*>(data));
}
void soMotionModuleImpl::updateFrame(float rate) {
    rate *= m_moduleAccesser->getSlowModule().getRate();
    m_mainAnim.updateFrame(rate);
    if (m_anmObjChrBlend != NULL) {
        int size = m_partialAnims->size();
        soPartialAnim* partial;
        for (int i = 0; i < size; i++) {
            partial = &m_partialAnims->at(i);
            if (partial->m_kind != -1) partial->m_anim.updateFrame(rate);
            if (partial->m_secondaryKind != -1) partial->m_secondaryAnim.updateFrame(rate);
        }
        if (m_secondaryKind != -1) {
            float weight = m_weight;
            m_secondaryAnim.updateFrame(rate);
            if (motionFlags(this)->unk357_1 == 1) {
                weight += m_weightRate;
            } else {
                weight += m_weightRate * rate;
            }
            if (weight > 1.0f) {
                weight = 1.0f;
            } else if (weight < 0.0f) {
                weight = 0.0f;
            }
            setWeight(weight);
        }
    }
    int size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        soOtherAnim& other = m_otherAnims->at(i);
        if (other.m_kind != -1) other.m_anim.updateFrame(rate);
    }
    if (m_mainAnim.m_anmChrRes) m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_otherAnim.setFrame(m_mainAnim.m_animFrame);
    unk356_4 = false;
    motionFlags(this)->postModeMain = 0;
    motionFlags(this)->postModePartial = 0;
}
int soMotionModuleImpl::getKind() { return m_kind; }
float soMotionModuleImpl::getRate() { return m_mainAnim.m_rate; }
void soMotionModuleImpl::setRate(float rate) { m_mainAnim.m_rate = rate; }
void soMotionModuleImpl::setLoopFlag(bool loop) { m_mainAnim.m_loopFlag = loop; }
bool soMotionModuleImpl::isLoopFlag() { return m_mainAnim.m_loopFlag; }
float soMotionModuleImpl::getFrame() { return m_mainAnim.m_animFrame; }
bool soMotionModuleImpl::isEnd() { return m_mainAnim.isEnd(); }
bool soMotionModuleImpl::isLooped() { return m_mainAnim.isLooped(); }
void soMotionModuleImpl::setWeightRate(float rate) { m_weightRate = rate; }
void soMotionModuleImpl::disableNode(int node) { m_mainAnim.disableNode(node); }
float soMotionModuleImpl::getEndFrame() { return m_mainAnim.getEndFrame(m_mainAnim.m_anmChrRes); }
void soMotionEventObserver::notifyEventChangeMotion(int, int, void*, soModuleAccesser*) {}
void soMotionModuleImpl::setShareAnimObjPartialInfo(int kind, int slot) {
    m_shareAnimObjPartialKind = kind;
    m_shareAnimObjPartialSlot = slot;
}
void soMotionModuleImpl::set2ndRate(float rate) { m_secondaryAnim.m_rate = rate; }
float soMotionModuleImpl::get2ndFrame() { return m_secondaryAnim.m_animFrame; }
bool soMotionModuleImpl::is2ndEnd() { return m_secondaryAnim.isEnd(); }
void soMotionModuleImpl::setPartialRate(float rate, int part) { m_partialAnims->at(part).m_anim.m_rate = rate; }
int soMotionModuleImpl::getOtherAnimSize() { return m_otherAnims->size(); }
float soMotionModuleImpl::getPartialRate(int part) const { return m_partialAnims->at(part).m_anim.m_rate; }
float soMotionModuleImpl::getPartialFrame(int part) const { return m_partialAnims->at(part).m_anim.m_animFrame; }
float soMotionModuleImpl::getPartialEndFrame(int part) const {
    const soAnimChr& anim = m_partialAnims->at(part).m_anim;
    return anim.getEndFrame(anim.m_anmChrRes);
}
int soMotionModuleImpl::getOtherAnimKind(int part) const { return m_otherAnims->at(part).m_kind; }
Vec3f soMotionModuleImpl::getTransMoveSpeed() const {
    if (!unk356_1) {
        return m_transMoveSpeed;
    }
    return m_transMoveSpeed / m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
}
Vec3f soMotionModuleImpl::getTransNTranslate() const {
    if (m_mainAnim.m_anmChrRes != NULL) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        u32 nodeId = model->getRealNodeId(model->getTransNNodeId());
        if (nodeId != -1) {
            nw4r::g3d::ChrAnmResult tmp;
            const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, nodeId);
            if (res != &tmp) {
                tmp = *res;
                res = &tmp;
            }
            Vec3f trans;
            res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
            float modelScale = m_moduleAccesser->m_enumerationStart->m_modelModule->getScale();
            float postureScale = m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
            trans = trans * modelScale * postureScale;
            return trans;
        }
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}
Vec3f soMotionModuleImpl::get2ndTransNTranslate() const {
    if (m_secondaryAnim.m_anmChrRes != NULL) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        u32 nodeId = model->getRealNodeId(model->getTransNNodeId());
        if (nodeId != -1) {
            nw4r::g3d::ChrAnmResult tmp;
            const nw4r::g3d::ChrAnmResult* res = anmChrView(m_secondaryAnim.m_anmChrRes)->GetResult(&tmp, nodeId);
            if (res != &tmp) {
                tmp = *res;
                res = &tmp;
            }
            Vec3f trans;
            res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
            model = m_moduleAccesser->m_enumerationStart->m_modelModule;
            soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
            trans = trans * (model->getScale() * posture->getScale());
            return trans;
        }
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}
Vec3f soMotionModuleImpl::get2ndTransMoveSpeed() const {
    if (!unk356_1) {
        return m_secondaryTransMoveSpeed;
    }
    return m_secondaryTransMoveSpeed / m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
}
Vec3f soMotionModuleImpl::getBlendTransMoveSpeed() const {
    Vec3f mainSpeed(0.0f, 0.0f, 0.0f);
    Vec3f secondarySpeed(0.0f, 0.0f, 0.0f);
    float secondaryWeight = 1.0f - m_weight;
    // The trans move flags are read through the non-const virtual accessors.
    soMotionModuleImpl* self = const_cast<soMotionModuleImpl*>(this);
    if (self->isTransMove() == true) {
        mainSpeed = getTransMoveSpeed() * m_weight;
    }
    if (self->is2ndTransMove() == true) {
        secondarySpeed = get2ndTransMoveSpeed() * secondaryWeight;
    }
    return mainSpeed + secondarySpeed;
}
bool soMotionModuleImpl::isTransMove() { return m_transMove; }
Vec3f soMotionModuleImpl::getNodeRotate(int nodeId) const {
    nw4r::g3d::ChrAnmResult tmp;
    const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, m_moduleAccesser->m_enumerationStart->m_modelModule->getRealNodeId(nodeId));
    if (res != &tmp) {
        tmp = *res;
        res = &tmp;
    }
    Vec3f rot;
    res->GetRotateDeg(reinterpret_cast<nw4r::math::VEC3*>(&rot));
    return rot;
}
Vec3f soMotionModuleImpl::getNodeTranslate(int nodeId, bool scaled) const {
    nw4r::g3d::ChrAnmResult tmp;
    const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, m_moduleAccesser->m_enumerationStart->m_modelModule->getRealNodeId(nodeId));
    if (res != &tmp) {
        tmp = *res;
        res = &tmp;
    }
    Vec3f trans;
    res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
    if (scaled == true) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
        Vec3fScale(&trans, &trans, model->getScale() * posture->getScale());
    }
    return trans;
}
bool soMotionModuleImpl::is2ndTransMove() { return m_secondaryTransMove; }
bool soMotionModuleImpl::isObserv(char event) { return event == 4; }

char* soMotionModuleImpl::getName(int kind, bool useOffset) {
    return m_dataAccesser.get(kind, useOffset).m_name;
}
void soMotionModuleImpl::removeOtherAnim(int part) {
    soOtherAnim& anim = m_otherAnims->at(part);
    anim.m_anim.reset();
    anim.m_kind = -1;
}

void soMotionModuleImpl::setOtherAnimRate(int part, float rate) {
    if (!m_otherAnims->at(part).m_anim.m_emptyFlag)
        m_otherAnims->at(part).m_anim.m_rate = rate;
}
void soMotionModuleImpl::setOtherAnimFrame(float frame, int part) {
    if (!m_otherAnims->at(part).m_anim.m_emptyFlag)
        m_otherAnims->at(part).m_anim.setFrame(frame);
}

void soMotionModuleImpl::setFrame(float frame) {
    m_mainAnim.setFrame(frame);
    if (m_mainAnim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_otherAnim.setFrame(frame);
}
void soMotionModuleImpl::setPartialFrame(float frame, int part) {
    m_partialAnims->at(part).m_anim.setFrame(frame);
    if (m_partialAnims->at(part).m_anim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}


void soMotionModuleImpl::setShareAnimObjKind(int kind) {
    if (kind == -1 && unk357_7 == 1) {
        removePartialAnimChr(m_shareAnimObjPartialSlot);
        unk357_7 = false;
    }
    m_shareAnimObjKind = kind;
}
void soMotionModuleImpl::begin() {
    m_mainAnim.m_startFrame = m_mainAnim.m_animFrame;
    if (m_secondaryKind != -1) {
        m_secondaryAnim.m_startFrame = m_secondaryAnim.m_animFrame;
        m_prevWeight = m_weight;
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        soPartialAnim& anim = m_partialAnims->at(i);
        if (anim.m_kind != -1) anim.m_anim.m_startFrame = anim.m_anim.m_animFrame;
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        soOtherAnim& anim = m_otherAnims->at(i);
        if (anim.m_kind != -1) anim.m_anim.m_startFrame = anim.m_anim.m_animFrame;
    }
    unk356_4 = false;
    unk357_6 = false;
}
void soMotionModuleImpl::rewind() {
    m_mainAnim.rewind();
    if (m_secondaryKind != -1) {
        m_secondaryAnim.rewind();
        m_saveWeight = m_weight;
        setWeight(m_prevWeight);
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_kind != -1) m_partialAnims->at(i).m_anim.rewind();
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_otherAnims->at(i).m_kind != -1) m_otherAnims->at(i).m_anim.rewind();
    }
}
void soMotionModuleImpl::turnBack() {
    m_mainAnim.turnBack();
    if (m_secondaryKind != -1) {
        m_secondaryAnim.turnBack();
        setWeight(m_saveWeight);
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_kind != -1) m_partialAnims->at(i).m_anim.turnBack();
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_otherAnims->at(i).m_kind != -1) m_otherAnims->at(i).m_anim.turnBack();
    }
    if (m_mainAnim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}
void soMotionModuleImpl::setWeight(float weight) {
    m_weight = weight;
    float secondaryWeight = 1.0f - weight;
    m_anmObjChrBlend->SetWeight(0, weight);
    m_anmObjChrBlend->SetWeight(1, secondaryWeight);
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_secondaryKind != -1) {
            if (m_partialAnims->at(i).unk44 == 1)
                m_anmObjChrBlend->SetWeight(i + 2, 1.0f);
            else
                m_anmObjChrBlend->SetWeight(i + 2, secondaryWeight);
        }
    }
    m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}

bool soMotionModuleImpl::isAnimCmd(int kind) {
    soAttributeFlag flag(2);
    return m_moduleAccesser->getAnimCmdModule().isInterpreterAnimCmd(flag, kind);
}

void soMotionModuleImpl::activate() {
    clearAnim();
    m_transitionModule->clearTransitionTermAll(-1);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(&m_dataAccesser) + 4) = 0;
    unk356_1 = false;
}

void soMotionModuleImpl::deactivate() {
    clearAnim();
    m_transitionModule->clearTransitionTermAll(-1);
    motionExt(this)->animObjCache->destroyAnimChrAll();
    m_motionChangeParamArray.clear();
}

// HYPOTHESIS: the motion's resource file (the link parent's for the flagged motions), bound again unless unk16C is set. An inline
// of its own: the original repeats this sequence in every function that opens a motion.
inline nw4r::g3d::ResFile soMotionModuleImpl::openResFile(int kind, bool useOffset) const {
    u8 flags = const_cast<soMotionDataAccesser&>(m_dataAccesser).get(kind, useOffset).unk1;
    int fileIndex = !unk16C ? kind : 0;
    void* data;
    if ((flags & 8) && m_moduleAccesser->getLinkModule().getParent(0) != NULL) {
        data = m_moduleAccesser->getLinkModule().getParentAnmFile(0, fileIndex);
    } else {
        data = const_cast<soMotionModuleImpl*>(this)->getResFileData(fileIndex, kind);
    }
    nw4r::g3d::ResFile resFile(data);
    if (!unk16C) {
        const_cast<soMotionModuleImpl*>(this)->bindResFile(&resFile);
    }
    return resFile;
}
inline nw4r::g3d::ResAnmChr soMotionModuleImpl::getResAnmChr(const nw4r::g3d::ResFile& resFile, int kind, bool useOffset) const {
    return !unk16C ? resFile.GetResAnmChr(0) : resFile.GetResAnmChr(const_cast<soMotionModuleImpl*>(this)->getName(kind, useOffset));
}

bool soMotionModuleImpl::isAnimResFile(int kind) const {
    nw4r::g3d::ResFile resFile = openResFile(kind, true);
    return !unk16C ? resFile.IsValid() : resFile.GetResAnmChr(const_cast<soMotionModuleImpl*>(this)->getName(kind, true)).IsValid();
}

float soMotionModuleImpl::getEndFrame(int kind) const {
    nw4r::g3d::ResFile resFile = openResFile(kind, true);
    return static_cast<int>(getResAnmChr(resFile, kind, true)->m_animLength) - 1.0f;
}

nw4r::g3d::AnmObjChrRes* soMotionModuleImpl::createNodeAnim(int kind, int nodeId, bool bind, u32* size, bool useOffset) {
    nw4r::g3d::ResMdl resMdl = m_moduleAccesser->getModelModule().getScnMdl()->GetResMdl();
    nw4r::g3d::AnmObjChrRes* animObj = NULL;
    if (nodeId == 0xFFFFFFFF) {
        animObj = motionExt(this)->animObjCache->unk0C(kind);
    }
    if (animObj == NULL) {
        nw4r::g3d::ResFile resFile = openResFile(kind, useOffset);
        if (resFile.IsValid() && resFile.HasResAnmChr() == true) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(m_moduleAccesser->getHeapModule().getNWMotionInstanceHeap());
            nw4r::g3d::ResAnmChr anim = getResAnmChr(resFile, kind, useOffset);
            animObj = nw4r::g3d::AnmObjChrRes::Construct(allocator, static_cast<int*>(static_cast<void*>(size)), anim, resMdl, false);
            if (animObj == NULL) {
                return NULL;
            }
            if (bind == true) {
                if (nodeId == 0xFFFFFFFF) {
                    animObj->Bind(resMdl);
                } else {
                    anmChrView(animObj)->Bind(resMdl, nodeId, 1);
                }
            }
        }
    }
    return animObj;
}

// Adds v to dst in place.
// BYTES: a paired-single add of its own: the module's in-place sums colour their registers differently from the
// operator+ of getBlendTransMoveSpeed (the text is Vec3fAdd's MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST form).
static inline void Vec3fAddInPlace(register Vec3f* dst, register const Vec3f* v) {
    register f32 sumZ, sumXY, addZ, addXY, dstZ, dstXY;
    // clang-format off
    asm {
        psq_l  dstXY, Vec3f.m_x(dst), 0, 0
        psq_l  addXY, Vec3f.m_x(v), 0, 0
        psq_l  dstZ, Vec3f.m_z(dst), 1, 0
        psq_l  addZ, Vec3f.m_z(v), 1, 0
        ps_add sumXY, dstXY, addXY
        ps_add sumZ, dstZ, addZ
        psq_st sumXY, Vec3f.m_x(dst), 0, 0
        psq_st sumZ, Vec3f.m_z(dst), 1, 0
    }
    // clang-format on
}

// Copies the animation result of a node out of the cache of the animation object and returns the copy.
static inline const nw4r::g3d::ChrAnmResult* getAnmResult(nw4r::g3d::AnmObjChrRes* animObj, nw4r::g3d::ChrAnmResult* tmp, const u32& nodeId) {
    const nw4r::g3d::ChrAnmResult* res = anmChrView(animObj)->GetResult(tmp, nodeId);
    if (res != tmp) {
        *tmp = *res;
        res = tmp;
    }
    return res;
}

// Looks a node up in the dictionary of the nodes a character animation moves (its offset is the fifth word of the resource).
static inline s32 getChrDataIndex(const nw4r::g3d::ResAnmChr& anim, const char* nodeName) {
    s32 index;
    s32 offset = reinterpret_cast<const s32*>(anim.ptr())[4];
    nw4r::g3d::ResDic dic(offset != 0 ? reinterpret_cast<u8*>(anim.ptr()) + offset : NULL);
    index = dic.GetIndex(nodeName);
    return index;
}

// Hands the animation of one player over to another one.
inline void soMotionModuleImpl::moveAnimChr(soAnimChr& to, soAnimChr& from) {
    to.m_anmChrRes = from.m_anmChrRes;
    to.m_animFrame = from.m_animFrame;
    to.m_startFrame = from.m_startFrame;
    to.m_saveFrame = from.m_saveFrame;
    to.m_rate = from.m_rate;
    to.m_loopFlag = from.m_loopFlag;
    to.m_reverseFlag = from.m_reverseFlag;
    from.m_anmChrRes = NULL;
}

// Restarts the main animation commands of a motion.
inline void soMotionModuleImpl::syncMainAnimCmd(int kind, bool runNow, float frame) {
    syncAnimCmdInterpreterMain(kind, runNow, soAttributeFlag(0x2), false, frame);
}

// Starts a motion. With a blend object the old motion goes on as the secondary one and fades out over the number of frames
// in the motion data; the partial animations are attached again afterwards.
void soMotionModuleImpl::change(float frame, float rate, int kind, bool isKeepLoop, bool loop, bool isKeepAnimCmd, bool reverse) {
    bool isAnimSet = false;
    u8 flags = m_dataAccesser.get(kind, true).unk1;
    int partialNum = m_partialAnims->size();
    int prevKind = m_kind;
    if (!isKeepLoop && !loop) {
        loop = (flags & 2) != 0;
    }
    if (m_anmObjChrBlend != NULL) {
        remove2ndAnimChr();
        if (motionFlags(this)->unk357_7 == true) {
            removePartialAnimChr(m_shareAnimObjPartialSlot);
            motionFlags(this)->unk357_7 = false;
        }
        for (int i = 0; i < partialNum; i++) {
            if (m_partialAnims->at(i).m_secondaryKind != -1) {
                if (m_partialAnims->at(i).m_secondaryAnim.m_anmChrRes != NULL) {
                    removePartialAnimChr(i);
                }
            } else if (m_partialAnims->at(i).m_kind != -1) {
                detachPartialAnimChr(i, false);
            }
        }
        nw4r::g3d::AnmObjChrRes* animObj = kind != -1 ? createNodeAnim(kind, -1, true, NULL, true) : NULL;
        if (animObj != NULL) {
            float weight = 1.0f;
            if (m_mainAnim.m_anmChrRes != NULL) {
                m_anmObjChrBlend->Detach(0);
                if (!motionFlags(this)->noComp && m_dataAccesser.get(kind, true).unk0 != 0 && !(m_dataAccesser.get(m_kind, true).unk1 & 1)) {
                    weight = 0.0f;
                    setWeightRate(1.0f / m_dataAccesser.get(kind, true).unk0);
                    moveAnimChr(m_secondaryAnim, m_mainAnim);
                    m_anmObjChrBlend->Attach(1, m_secondaryAnim.m_anmChrRes);
                    m_secondaryKind = m_kind;
                    for (int i = 0; i < partialNum; i++) {
                        if (m_partialAnims->at(i).m_secondaryKind != -1 && m_partialAnims->at(i).m_secondaryAnim.m_anmChrRes == NULL) {
                            soAnimChr& from = m_partialAnims->at(i).m_anim;
                            moveAnimChr(m_partialAnims->at(i).m_secondaryAnim, from);
                            attachPartialAnimChr(i);
                        }
                    }
                    if (m_dataAccesser.get(m_kind, true).unk1 & 0x40) {
                        m_secondaryAnim.setFrame(0.0f);
                        m_secondaryAnim.m_rate = 0.0f;
                    }
                    if (motionFlags(this)->transMove == true) {
                        soModelModule& model = m_moduleAccesser->getModelModule();
                        u32 nodeId = model.getRealNodeId(model.getTransNNodeId());
                        if (nodeId != 0xffffffff) {
                            m_secondaryAnim.disableNode(nodeId);
                        }
                    }
                } else {
                    for (int i = 0; i < partialNum; i++) {
                        if (m_partialAnims->at(i).m_secondaryKind != -1) {
                            removePartialAnimChr(i);
                        }
                    }
                    removeAnimChr(false);
                    setWeightRate(0.0f);
                }
                m_moduleAccesser->getModelModule().removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
            }
            m_mainAnim.setAnimObj(frame, rate, animObj, loop, reverse);
            m_anmObjChrBlend->Attach(0, m_mainAnim.m_anmChrRes);
            setWeight(weight);
            m_prevWeight = weight;
            m_moduleAccesser->getModelModule().setAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmObjChrBlend));
            isAnimSet = true;
            for (int i = 0; i < partialNum; i++) {
                if (m_partialAnims->at(i).m_kind != -1) {
                    attachPartialAnimChr(i);
                }
            }
        } else {
            m_moduleAccesser->getModelModule().removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
            removeAnimChr(false);
            m_mainAnim.setAnimObj(frame, rate, NULL, loop, reverse);
        }
    } else {
        if (m_mainAnim.m_anmChrRes != NULL) {
            m_moduleAccesser->getModelModule().removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
        }
        removeAnimChr(false);
        nw4r::g3d::AnmObjChrRes* animObj = kind != -1 ? createNodeAnim(kind, -1, true, NULL, true) : NULL;
        if (animObj != NULL) {
            m_moduleAccesser->getModelModule().setAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(animObj));
            isAnimSet = true;
        }
        m_mainAnim.setAnimObj(frame, rate, animObj, loop, reverse);
    }

    bool prevShareCancelNode = motionFlags(this)->shareCancelNode;
    bool prevShareAdjustNode = motionFlags(this)->shareAdjustNode;
    bool prevTransMove = motionFlags(this)->transMove;
    motionFlags(this)->shareCancelNode = (flags & 0x10) != 0;
    motionFlags(this)->shareAdjustNode = (flags & 0x20) != 0;
    m_moduleAccesser->getModelModule().setOption(0x20001, motionFlags(this)->shareCancelNode == true || motionFlags(this)->shareAdjustNode == true);

    // The material, texture and visibility animations of the motion (or of the motion that shares its animations).
    m_otherAnim.remove();
    m_otherAnim.destroy();
    int animKind = kind;
    if ((motionFlags(this)->shareCancelNode == true || motionFlags(this)->shareAdjustNode == true) && m_shareAnimObjKind != -1) {
        animKind = m_shareAnimObjKind;
    }
    if (animKind != -1 && !motionFlags(this)->onlyChr) {
        nw4r::g3d::ResFile resFile = openResFile(animKind, false);
        if (resFile.IsValid()) {
            if (m_shareAnimObjKind != -1 && resFile.HasResAnmChr() == true && !motionFlags(this)->unk357_7 &&
                static_cast<u32>(m_shareAnimObjPartialKind) != 0xffffffff) {
                addPartialAnimChr(m_shareAnimObjPartialSlot, animKind, m_shareAnimObjPartialKind, false, 0.0f, 1.0f, false);
                motionFlags(this)->unk357_7 = true;
            }
            const char* name = !unk16C ? NULL : getName(animKind, false);
            m_otherAnim.create(nw4r::g3d::ResFile(resFile), m_moduleAccesser->getModelModule().getScnMdl()->GetResMdl(), m_moduleAccesser->getHeapModule().getNWMotionInstanceHeap(), name);
            m_otherAnim.set(m_moduleAccesser->getModelModule().getScnMdl());
        }
    }
    if (isAnimSet == true) {
        m_moduleAccesser->getModelModule().clearSetUpMtx();
    }

    m_transitionModule->clearTransitionTermAll(-1);
    applyDefaultTransitionTerm();
    syncMainAnimCmd(kind, !isKeepAnimCmd, frame);
    if (!isKeepAnimCmd) {
        syncAnimCmdInterpreterMain(kind, false, soAttributeFlag(0x40), false, frame);
        motionFlags(this)->postModeMain = 1;
    } else {
        soAttributeFlag postFlag(0x40);
        syncAnimCmdInterpreterMain(kind, false, postFlag, true, frame);
        motionFlags(this)->postModeMain = 2;
    }

    soInstanceManagerFullProperty<soMotionEventObserver*>* observers = getObserverList();
    int observerNum = observers->size();
    for (int i = 0; i < observerNum; i++) {
        soMotionEventObserver*& observer = observers->atIndex(i);
        observer->notifyEventChangeMotion(kind, prevKind, const_cast<soMotionData*>(&m_dataAccesser.get(kind, true)), m_moduleAccesser);
    }
    m_kind = kind;

    // Give the nodes that the last motion moved back to the model.
    if (motionFlags(this)->transMove == true) {
        u32 nodeId = m_moduleAccesser->getModelModule().getTransNNodeId();
        if (nodeId != 0xffffffff) {
            m_moduleAccesser->getModelModule().clearNodeSRT(nodeId);
        }
    }
    motionFlags(this)->transMove = (flags & 4) != 0;
    if (motionFlags(this)->transMove == true) {
        m_transMoveSpeed.m_x = m_transMoveSpeed.m_y = m_transMoveSpeed.m_z = 0.0f;
        if (frame > 0.0f) {
            m_transNTranslate = getTransNTranslate();
        } else {
            m_transNTranslate.m_x = m_transNTranslate.m_y = m_transNTranslate.m_z = 0.0f;
        }
    }
    if (!motionFlags(this)->shareCancelNode && prevShareCancelNode == true) {
        for (int i = 0; i < motionExt(this)->shareCancelNodes->size(); i++) {
            u32 nodeId = motionExt(this)->shareCancelNodes->at(i);
            m_moduleAccesser->getModelModule().clearNodeSRT(nodeId);
        }
    }
    if (!motionFlags(this)->shareAdjustNode && prevShareAdjustNode == true) {
        m_moduleAccesser->getModelModule().clearNodeSRT(motionExt(this)->shareAdjustNodeId);
    }
    if (!motionFlags(this)->transMove && prevTransMove == true) {
        soModelModule& model = m_moduleAccesser->getModelModule();
        model.clearNodeSRT(model.getTransNNodeId());
    }
    updateNode();
}

void soMotionModuleImpl::updateNode() {
    int i;
    nw4r::g3d::AnmObjChrRes* animObj = m_mainAnim.m_anmChrRes;
    if (animObj != NULL && m_kind != -1) {
        if (motionFlags(this)->shareCancelNode == 1) {
            nw4r::g3d::ChrAnmResult result;
            for (i = 0; i < motionExt(this)->shareCancelNodes->size(); i++) {
                Vec3f trans;
                getAnmResult(animObj, &result, motionExt(this)->shareCancelNodes->at(i))->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
                u32 nodeId = motionExt(this)->shareCancelNodes->at(i);
                m_moduleAccesser->getModelModule().setNodeTranslate(nodeId, &trans);
            }
        }
        if (motionFlags(this)->transMove == 1) {
            u32 nodeId = m_moduleAccesser->getModelModule().getTransNNodeId();
            if (nodeId != -1) {
                Vec3f trans;
                trans.m_x = trans.m_y = trans.m_z = 0.0f;
                m_moduleAccesser->getModelModule().setNodeTranslate(nodeId, &trans);
            }
        }
        if (motionFlags(this)->shareAdjustNode == 1) {
            u32 nodeId = m_moduleAccesser->getModelModule().getRealNodeId(motionExt(this)->shareAdjustNodeId);
            nw4r::g3d::ChrAnmResult result;
            Vec3f trans;
            getAnmResult(m_mainAnim.m_anmChrRes, &result, nodeId)->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
            trans = trans * motionExt(this)->shareAdjustNodeVal;
            m_moduleAccesser->getModelModule().setNodeTranslate(nodeId, &trans);
        }
        if (motionFlags(this)->enablePartialCancelNode == 1 && !(m_dataAccesser.get(m_kind, true).unk1 & 8)) {
            int num = motionExt(this)->partialCancelNodeData->num;
            for (int i = 0; i < num; i++) {
                u32 nodeId = motionExt(this)->partialCancelNodeData->nodes[i].nodeId;
                if (nodeId != -1) {
                    nw4r::g3d::ResFile resFile = openResFile(getKind(), true);
                    nw4r::g3d::ResAnmChr anim = getResAnmChr(resFile, getKind(), true);
                    const char* nodeName = m_moduleAccesser->getModelModule().getNodeName(nodeId);
                    s32 index = getChrDataIndex(anim, nodeName);
                    if (index != -1) {
                        nw4r::g3d::ChrAnmResult result;
                        anim.GetAnmResult(&result, index, getFrame());
                        Vec3f trans;
                        result.GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
                        Vec3fAddInPlace(&trans, &motionExt(this)->partialCancelNodeData->nodes[i].offset);
                        m_moduleAccesser->getModelModule().setNodeTranslate(nodeId, &trans);
                        Vec3f rot;
                        result.GetRotateDeg(reinterpret_cast<nw4r::math::VEC3*>(&rot));
                        m_moduleAccesser->getModelModule().setNodeRotate(nodeId, &rot);
                    }
                }
            }
        }
    }
}

void soMotionModuleImpl::add2ndAnimChr(int kind, bool loop, float frame, float rate) {
    u8 flags = m_dataAccesser.get(kind, true).unk1;
    if (!loop) {
        loop = (flags & 2) != 0;
    }
    nw4r::g3d::AnmObjChrRes* animObj = createNodeAnim(kind, -1, true, NULL, true);
    m_secondaryAnim.setAnimObj(frame, rate, animObj, loop, false);
    m_anmObjChrBlend->Attach(1, animObj);
    m_secondaryKind = kind;
    m_moduleAccesser->getModelModule().clearSetUpMtx();
    m_secondaryTransMove = (flags & 4) != 0;
    m_secondaryTransMoveSpeed = m_transMoveSpeed;
    m_secondaryTransNTranslate = m_transNTranslate;
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        soPartialAnim& partial = m_partialAnims->at(i);
        if (partial.m_kind != -1) {
            nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
            anmChrView(animObj)->Release(scnMdl->GetResMdl(), partial.unk40, 1);
        }
    }
}

void soMotionModuleImpl::addPartialAnimChr(int part, int kind, int nodeId, bool loop, float frame, float rate, bool sync) {
    int partialKind;
    soPartialAnim* partial;
    soModelModule& model = m_moduleAccesser->getModelModule();
    int realNodeId = model.getRealNodeId(model.getCorrectNodeId(nodeId));
    partial = &m_partialAnims->at(part);
    removePartialAnimChr(part);
    if (!loop) {
        loop = (m_dataAccesser.get(kind, true).unk1 & 2) != 0;
    }
    partial->m_anim.setAnimObj(frame, rate, createNodeAnim(kind, realNodeId, true, NULL, false), loop, false);
    partial->m_kind = kind;
    partial->unk40 = realNodeId;
    partial->unk44 = sync;
    attachPartialAnimChr(part);
    m_moduleAccesser->getModelModule().clearSetUpMtx();
    partialKind = partial->m_kind;
    syncPartialAnimCmdInterpreterMain(part, partialKind, true, soAttributeFlag(0x20), false, frame);
    soAttributeFlag postFlag(0x80);
    syncPartialAnimCmdInterpreterMain(part, partialKind, false, postFlag, false, frame);
    motionFlags(this)->postModePartial = 1;
}

void soMotionModuleImpl::addOtherAnim(int part, u32 kind, bool loop, float frame, float rate) {
    if (m_moduleAccesser->getModelModule().getScnMdl() == NULL) {
        return;
    }
    soOtherAnim& other = m_otherAnims->at(part);
    if (other.m_kind != -1) {
        removeOtherAnim(part);
    }
    if (!loop) {
        loop = (m_dataAccesser.get(kind, true).unk1 & 2) != 0;
    }
    other.m_anim.setAnimObj(frame, rate, openResFile(kind, true), m_moduleAccesser->getModelModule().getScnMdl()->GetResMdl(), m_moduleAccesser->getHeapModule().getNWMotionInstanceHeap(), loop, false, !unk16C ? NULL : getName(kind, true));
    other.m_anim.set(m_moduleAccesser->getModelModule().getScnMdl());
    other.m_kind = kind;
}

void soMotionModuleImpl::addOtherAnim(nw4r::g3d::ResFileData* resFile, int part, int kind, bool loop, float frame, float rate) {
    nw4r::g3d::ResFile res(resFile);
    soOtherAnim& other = (0, m_otherAnims->at(part)); // MATCH-ONLY: comma expression
    if (other.m_kind != -1) {
        removeOtherAnim(part);
    }
    other.m_anim.setAnimObj(frame, rate, res, m_moduleAccesser->getModelModule().getScnMdl()->GetResMdl(), m_moduleAccesser->getHeapModule().getNWMotionInstanceHeap(), loop, false, NULL);
    other.m_anim.set(m_moduleAccesser->getModelModule().getScnMdl());
    other.m_kind = kind;
}

Vec3f soMotionModuleImpl::getTransNTranslateEndFrame(int kind) const {
    nw4r::g3d::ResFile resFile = openResFile(kind, true);
    nw4r::g3d::ResAnmChr anim = getResAnmChr(resFile, kind, true);
    const char* nodeName = m_moduleAccesser->getModelModule().getTransNNodeName();
    s32 index = getChrDataIndex(anim, nodeName);
    if (index != -1) {
        nw4r::g3d::ChrAnmResult result;
        anim.GetAnmResult(&result, index, getEndFrame(kind));
        Vec3f trans;
        result.GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
        Vec3fScale(&trans, &trans, model->getScale() * posture->getScale());
        return trans;
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

// The motion wrapped around: the speed is the rest of the last cycle plus the start of the new one.
inline void soMotionModuleImpl::updateLoopedTransMoveSpeed() {
    float frame = m_mainAnim.m_animFrame;
    m_mainAnim.setFrame(m_mainAnim.getEndFrame(m_mainAnim.m_anmChrRes));
    Vec3f trans = getTransNTranslate();
    Vec3f speed = trans - m_transNTranslate;
    m_mainAnim.setFrame(frame);
    trans = getTransNTranslate();
    Vec3fAddInPlace(&speed, &trans);
    m_transNTranslate = trans;
    m_transMoveSpeed = speed;
}

void soMotionModuleImpl::updateTransMoveSpeed() {
    float slowFrame;
    if (m_moduleAccesser->getSlowModule().isSlow() == true) {
        slowFrame = m_mainAnim.m_animFrame;
        m_mainAnim.setFrame(m_mainAnim.m_frameAhead);
    }
    if (m_mainAnim.isLooped() == true) {
        updateLoopedTransMoveSpeed();
    } else {
        Vec3f trans = getTransNTranslate();
        Vec3f speed = trans - m_transNTranslate;
        m_transNTranslate = trans;
        m_transMoveSpeed = speed;
    }
    if (m_moduleAccesser->getSlowModule().isSlow() == true) {
        m_mainAnim.setFrame(slowFrame);
    }
}

// The motion wrapped around: the speed is the rest of the last cycle plus the start of the new one.
inline void soMotionModuleImpl::update2ndLoopedTransMoveSpeed() {
    float frame = m_secondaryAnim.m_animFrame;
    m_secondaryAnim.setFrame(m_secondaryAnim.getEndFrame(m_secondaryAnim.m_anmChrRes));
    Vec3f trans = get2ndTransNTranslate();
    Vec3f speed = trans - m_secondaryTransNTranslate;
    m_secondaryAnim.setFrame(frame);
    trans = get2ndTransNTranslate();
    Vec3fAddInPlace(&speed, &trans);
    m_secondaryTransNTranslate = trans;
    m_secondaryTransMoveSpeed = speed;
}

void soMotionModuleImpl::update2ndTransMoveSpeed() {
    float slowFrame;
    if (m_moduleAccesser->getSlowModule().isSlow() == true) {
        slowFrame = m_secondaryAnim.m_animFrame;
        m_secondaryAnim.setFrame(m_secondaryAnim.m_frameAhead);
    }
    if (m_secondaryAnim.isLooped() == true) {
        update2ndLoopedTransMoveSpeed();
    } else {
        Vec3f trans = get2ndTransNTranslate();
        Vec3f speed = trans - m_secondaryTransNTranslate;
        m_secondaryTransNTranslate = trans;
        m_secondaryTransMoveSpeed = speed;
    }
    if (m_moduleAccesser->getSlowModule().isSlow() == true) {
        m_secondaryAnim.setFrame(slowFrame);
    }
}

Vec3f soMotionModuleImpl::getNodeTranslate(float frame, int kind, int nodeId, bool scaled) const {
    nw4r::g3d::ResFile resFile = openResFile(kind, true);
    nw4r::g3d::ResAnmChr anim = getResAnmChr(resFile, kind, true);
    nw4r::g3d::ChrAnmResult result;
    anim.GetAnmResult(&result, m_moduleAccesser->getModelModule().getRealNodeId(nodeId), frame);
    Vec3f trans;
    result.GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
    if (scaled == true) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
        Vec3fScale(&trans, &trans, model->getScale() * posture->getScale());
    }
    return trans;
}

Vec3f soMotionModuleImpl::calcNode(int kind, int nodeId) {
    u32 id = nodeId;
    soArrayVector<u32, 1> nodeIds;
    soArrayVector<Vec3f, 1> outPos;
    nodeIds.push(id);
    outPos.push(Vec3f(0.0f, 0.0f, 0.0f));
    calcNode(kind, &nodeIds, &outPos);
    return outPos.at(0);
}

void soMotionModuleImpl::calcNode(int kind, void* nodeIds, void* outPos) {
    nw4r::g3d::AnmObjChrRes* animObj = createNodeAnim(kind, -1, true, NULL, true);
    if (animObj != NULL) {
        if (m_anmObjChrBlend != NULL) {
            m_anmObjChrBlend->Attach(0, animObj);
            m_anmObjChrBlend->SetWeight(0, 1.0f);
            m_anmObjChrBlend->SetWeight(1, 0.0f);
            m_moduleAccesser->getModelModule().setAnmObj(static_cast<nw4r::g3d::AnmObj*>(static_cast<void*>(m_anmObjChrBlend)));
        } else {
            m_moduleAccesser->getModelModule().setAnmObj(static_cast<nw4r::g3d::AnmObj*>(static_cast<void*>(animObj)));
        }
        m_moduleAccesser->getModelModule().clearSetUpMtx();
        soArray<int>* ids = static_cast<soArray<int>*>(nodeIds);
        soArray<Vec3f>* positions = static_cast<soArray<Vec3f>*>(outPos);
        int size = ids->size();
        for (int i = 0; i < size; i++) {
            const int& nodeId = ids->at(i);
            Vec3f pos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false);
            positions->at(i) = pos;
        }
        animObj->Destroy();
        m_moduleAccesser->getModelModule().removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
    }
}

void soMotionModuleImpl::detachPartialAnimChr(u32 part, bool rebind) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        if (m_anmObjChrBlend != NULL) {
            m_anmObjChrBlend->Detach(part + 2);
        }
        if (rebind == true && m_mainAnim.m_anmChrRes != NULL) {
            nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
            anmChrView(m_mainAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim.unk40, 1);
            if (m_secondaryAnim.m_anmChrRes != NULL) {
                anmChrView(m_secondaryAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim.unk40, 1);
            }
        }
    }
}

void soMotionModuleImpl::attachPartialAnimChr(u32 part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        if (m_mainAnim.m_anmChrRes != NULL) {
            nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
            anmChrView(m_mainAnim.m_anmChrRes)->Release(scnMdl->GetResMdl(), anim.unk40, 1);
            if (m_secondaryAnim.m_anmChrRes != NULL) {
                anmChrView(m_secondaryAnim.m_anmChrRes)->Release(scnMdl->GetResMdl(), anim.unk40, 1);
            }
        }
        if (anim.m_kind != -1) {
            m_anmObjChrBlend->Attach(part + 2, anim.m_anim.m_anmChrRes);
        } else {
            m_anmObjChrBlend->Attach(part + 2, anim.m_secondaryAnim.m_anmChrRes);
        }
        m_anmObjChrBlend->SetWeight(part + 2, 1.0f);
    }
}

void soMotionModuleImpl::removeAnimChr(bool resetFlag) {
    if (!motionExt(this)->animObjCache->isCached(m_kind)) {
        if (resetFlag == true) {
            m_mainAnim.reset();
        } else {
            m_mainAnim.destroyAnimObj();
        }
    } else {
        int size = m_partialAnims->size();
        for (int i = 0; i < size; i++) {
            soPartialAnim& anim = m_partialAnims->at(i);
            bool active = false;
            if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
                active = true;
            }
            if (active && m_mainAnim.m_anmChrRes != NULL) {
                soPartialAnim& anim2 = m_partialAnims->at(i);
                nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
                anmChrView(m_mainAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim2.unk40, 1);
            }
        }
        m_mainAnim.relinquishAnimObj();
    }
    m_kind = -1;
}



bool soMotionModuleImpl::isEndPartial(int part) {
    if (m_partialAnims->at(part).m_anim.m_anmChrRes == NULL)
        return false;
    return m_partialAnims->at(part).m_anim.isEnd();
}
bool soMotionModuleImpl::isLoopedPartial(int part) {
    if (m_partialAnims->at(part).m_anim.m_anmChrRes == NULL)
        return false;
    return m_partialAnims->at(part).m_anim.isLooped();
}


float soMotionModuleImpl::getOtherAnimRate(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.m_rate : 1.0f;
}
float soMotionModuleImpl::getOtherAnimFrame(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.m_animFrame : 0.0f;
}
float soMotionModuleImpl::getOtherAnimEndFrame(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.getEndFrame() : 0.0f;
}
bool soMotionModuleImpl::isEndOtherAnim(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.isEnd() : false;
}
bool soMotionModuleImpl::isLoopedOtherAnim(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.isLooped() : false;
}


void soMotionModuleImpl::clearAnim() {
    removeAnimChr(true);
    m_weight = 1.0f;
    m_prevWeight = 1.0f;
    m_weightRate = 0.0f;
    motionFlags(this)->transMove = false;
    motionFlags(this)->shareCancelNode = 0;
    motionFlags(this)->shareAdjustNode = 0;
    motionFlags(this)->enablePartialCancelNode = false;
    motionFlags(this)->unk357_1 = false;
    motionFlags(this)->unk357_7 = false;
    m_shareAnimObjKind = -1;
    m_otherAnim.remove();
    m_otherAnim.destroy();
    if (m_anmObjChrBlend != NULL) {
        m_anmObjChrBlend->Detach(0);
        remove2ndAnimChr();
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++)
        removePartialAnimChr(i);
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++)
        removeOtherAnim(i);
    m_moduleAccesser->m_enumerationStart->m_modelModule->removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
}


void soMotionModuleImpl::setFrameSyncAnimCmd(float frame) {
    setFrame(frame);
    int kind = m_kind;
    syncAnimCmdInterpreterMain(kind, 1, soAttributeFlag(0x2), false, frame);
    soAttributeFlag postFlag(0x40);
    syncAnimCmdInterpreterMain(kind, 0, postFlag, false, frame);
    motionFlags(this)->postModeMain = 1;
}

void soMotionModuleImpl::setPartialFrameSyncAnimCmd(float frame, int part) {
    setPartialFrame(frame, part);
    int kind = m_partialAnims->at(part).m_kind;
    syncPartialAnimCmdInterpreterMain(part, kind, true, soAttributeFlag(0x20), false, frame);
    soAttributeFlag postFlag(0x80);
    syncPartialAnimCmdInterpreterMain(part, kind, false, postFlag, false, frame);
    motionFlags(this)->postModePartial = 1;
}

void soMotionModuleImpl::compRemovePartialAnimChr(int part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    int kind = anim.m_kind;
    if (kind != -1) {
        if (anim.m_secondaryKind == -1) {
            anim.m_secondaryKind = kind;
            anim.m_kind = -1;
            syncPartialAnimCmdInterpreterMain(part, -1, true, soAttributeFlag(0x20), false, 0.0f);
            soAttributeFlag postFlag(0x80);
            syncPartialAnimCmdInterpreterMain(part, -1, false, postFlag, false, 0.0f);
            motionFlags(this)->postModePartial = 1;
        } else {
            removePartialAnimChr(part);
        }
    }
}

void soMotionModuleImpl::removePartialAnimChr(int part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        detachPartialAnimChr(part, true);
        anim.m_anim.reset();
        anim.m_kind = -1;
        anim.m_secondaryAnim.reset();
        anim.m_secondaryKind = -1;
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
        syncPartialAnimCmdInterpreterMain(part, -1, true, soAttributeFlag(0x20), false, 0.0f);
        soAttributeFlag postFlag(0x80);
        syncPartialAnimCmdInterpreterMain(part, -1, false, postFlag, false, 0.0f);
        motionFlags(this)->postModePartial = 1;
    }
}

void soMotionModuleImpl::remove2ndAnimChr() {
    if (m_anmObjChrBlend != NULL)
        m_anmObjChrBlend->Detach(1);
    if (!motionExt(this)->animObjCache->isCached(m_secondaryKind)) {
        m_secondaryAnim.reset();
    } else {
        int size = m_partialAnims->size();
        for (int i = 0; i < size; i++) {
            soPartialAnim& anim = m_partialAnims->at(i);
            bool active = false;
            if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
                active = true;
            }
            if (active && m_secondaryAnim.m_anmChrRes != NULL) {
                soPartialAnim& anim2 = m_partialAnims->at(i);
                nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
                anmChrView(m_secondaryAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim2.unk40, 1);
            }
        }
        m_secondaryAnim.relinquishAnimObj();
    }
    m_secondaryKind = -1;
    m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_secondaryTransMove = false;
    m_secondaryTransMoveSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_secondaryTransNTranslate = Vec3f(0.0f, 0.0f, 0.0f);
}

bool soMotionModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    s8 type = acmd->getType();
    s32 argNum = acmd->getArgNum();
    if (type <= -1 || type >= 0x1b) {
        return false;
    }
    switch (type) {
    case 0:
    case 12: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        int kind;
        if (arg.getArgType() == 0) {
            kind = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            kind = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        float frame = 0.0f;
        float rate = 1.0f;
        bool isKeepFrame = false;
        if (argNum > 1) {
            acCmdArg keepArg;
            if (acmd->getArg(&keepArg, 1) == true && keepArg.getArgType() == 3 && keepArg.getBoolData() == true) {
                frame = getFrame();
                isKeepFrame = true;
            }
            if (argNum > 2) {
                acCmdArg rateArg;
                if (!acmd->getArg(&rateArg, 2)) {
                    return true;
                }
                if (rateArg.getArgType() == 1) {
                    rate = rateArg.getFloatData();
                } else if (rateArg.getArgType() == 5) {
                    rate = soValueAccesser::getValueFloat(moduleAccesser, rateArg.getValueIndexData(), 0);
                }
            }
        }
        changeMotionRequest(&soMotionChangeParam(kind, frame, rate, false, false, isKeepFrame, type == 12));
        return true;
    }
    case 1:
    case 2: {
        int unitId = -1;
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        if (type == 1) {
            const acCmdArg& arg = acGetCmdArg(args, 0);
            if (arg.getArgType() != 0) {
                return true;
            }
            unitId = arg.getIntData();
            acShiftCmdArg(args);
        }
        // MATCH-ONLY: the original builds the term in a temporary, ahead of the option.
        soTransitionTerm* term = &soTransitionTerm();
        soAttributeFlag option(-1);
        m_transitionModule->addTerm(0, term, unitId, -1, static_cast<u16*>(static_cast<void*>(&option.m_mask)));
        // A general term is nothing but its command table, so the list is handed over as one.
        m_transitionModule->addGeneralTermLastTerm(0, static_cast<soGeneralTerm*>(static_cast<void*>(&args)));
        return true;
    }
    case 3: {
        u8 option;
        m_transitionModule->notifyEventAnimCmd(4, acmd->getArgList(), &(option = acmd->getOption()), moduleAccesser);
        return true;
    }
    case 4: {
        u8 option;
        m_transitionModule->notifyEventAnimCmd(6, acmd->getArgList(), &(option = acmd->getOption()), moduleAccesser);
        return true;
    }
    case 5: {
        u8 option;
        m_transitionModule->notifyEventAnimCmd(8, acmd->getArgList(), &(option = acmd->getOption()), moduleAccesser);
        return true;
    }
    case 6:
    case 20: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        float frame = args.getFloat(0);
        if (args.m_errorOnValueFetch) {
            return true;
        }
        if (type == 20) {
            setFrameSyncAnimCmd(frame);
        } else {
            setFrame(frame);
        }
        return true;
    }
    case 7: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        float rate = 1.0f;
        if (acGetCmdArg(args.m_argList.argList, 0).getArgType() == 1) {
            rate = acGetCmdArg(args.m_argList.argList, 0).getFloatData();
        } else if (acGetCmdArg(args.m_argList.argList, 0).getArgType() == 5) {
            rate = soValueAccesser::getValueFloat(moduleAccesser, acGetCmdArg(args.m_argList.argList, 0).getValueIndexData(), 0);
        }
        if (args.m_errorOnValueFetch) {
            return true;
        }
        setRate(rate);
        return true;
    }
    case 8: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& kindArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& nodeArg = acGetCmdArg(args, 0);
        addPartialAnimChr(partArg.getIntData(), kindArg.getIntData(), nodeArg.getIntData(), false, 0.0f, 1.0f, false);
        return true;
    }
    case 13: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        removePartialAnimChr(partArg.getIntData());
        return true;
    }
    case 14:
    case 21: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& frameArg = acGetCmdArg(args, 0);
        if (type == 21) {
            int part = partArg.getIntData();
            setPartialFrameSyncAnimCmd(frameArg.getFloatData(), part);
        } else {
            int part = partArg.getIntData();
            setPartialFrame(frameArg.getFloatData(), part);
        }
        return true;
    }
    case 15: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& rateArg = acGetCmdArg(args, 0);
        int part = partArg.getIntData();
        setPartialRate(rateArg.getFloatData(), part);
        return true;
    }
    case 9: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        bool isKeepFrame = false;
        acCmdArg kindArg = acGetCmdArg(args, 0);
        int kind;
        int kindArgType = kindArg.getArgType();
        if (kindArgType == 0) {
            kind = kindArg.getIntData();
        } else if (kindArgType == 5) {
            kind = soValueAccesser::getValueInt(moduleAccesser, kindArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        int prevKind = getKind();
        float frame = 0.0f;
        if (prevKind == kind && !isEnd()) {
            return true;
        }
        // The frame is kept when both motions play the same animation.
        if (prevKind != -1 && kind != -1 && prevKind != kind) {
            nw4r::g3d::ResFile prevResFile = openResFile(prevKind, true);
            nw4r::g3d::ResFile resFile = openResFile(kind, true);
            if (resFile.IsValid() && prevResFile.IsValid() && resFile.HasResAnmChr() == true && prevResFile.HasResAnmChr() == true) {
                if (getResAnmChr(resFile, kind, true).GetResName() == getResAnmChr(prevResFile, prevKind, true).GetResName()) {
                    frame = getFrame();
                    isKeepFrame = true;
                }
            }
        }
        if (argNum == 2) {
            acCmdArg frameArg = acGetCmdArg(args, 1);
            s32 frameArgType = frameArg.getArgType();
            if (frameArgType == 1) {
                frame = frameArg.getFloatData();
            } else if (frameArgType == 5) {
                frame = soValueAccesser::getValueFloat(moduleAccesser, frameArg.getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        changeMotionRequest(&soMotionChangeParam(kind, frame, 1.0f, false, false, isKeepFrame, false));
        return true;
    }
    case 10: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        int kind;
        if (arg.getArgType() == 0) {
            kind = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            kind = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        add2ndAnimChr(kind, false, 0.0f, 1.0f);
        return true;
    }
    case 11: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        set2ndRate(args.getFloat(0));
        return true;
    }
    case 22: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        const acCmdArg& arg = acGetCmdArg(args.m_argList.argList, 0);
        float weightRate;
        if (arg.getArgType() == 1) {
            weightRate = arg.getFloatData();
        } else if (arg.getArgType() == 5) {
            weightRate = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setWeightRate(weightRate);
        return true;
    }
    case 23: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        const acCmdArg& arg = acGetCmdArg(args.m_argList.argList, 0);
        float weight;
        if (arg.getArgType() == 1) {
            weight = arg.getFloatData();
        } else if (arg.getArgType() == 5) {
            weight = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setWeight(weight);
        return true;
    }
    case 16: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& kindArg = acGetCmdArg(args, 0);
        addOtherAnim(partArg.getIntData(), kindArg.getIntData(), false, 0.0f, 1.0f);
        return true;
    }
    case 17: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        removeOtherAnim(partArg.getIntData());
        return true;
    }
    case 18: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& frameArg = acGetCmdArg(args, 0);
        float frame;
        if (frameArg.getArgType() == 1) {
            frame = frameArg.getFloatData();
        } else if (frameArg.getArgType() == 5) {
            frame = soValueAccesser::getValueFloat(moduleAccesser, frameArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setOtherAnimFrame(frame, partArg.getIntData());
        return true;
    }
    case 19: {
        soArrayContractibleTable<acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& rateArg = acGetCmdArg(args, 0);
        float rate;
        if (rateArg.getArgType() == 1) {
            rate = rateArg.getFloatData();
        } else if (rateArg.getArgType() == 5) {
            rate = soValueAccesser::getValueFloat(moduleAccesser, rateArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setOtherAnimRate(partArg.getIntData(), rate);
        return true;
    }
    case 24: {
        soAnimCmdArgList args(moduleAccesser, acmd->getArgList());
        const acCmdArg& arg = acGetCmdArg(args.m_argList.argList, 0);
        int kindOffset;
        if (arg.getArgType() == 0) {
            kindOffset = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            kindOffset = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        setKindOffset(kindOffset);
        return true;
    }
    case 25:
        motionFlags(this)->unk357_1 = true;
        return true;
    case 26: {
        acCmdArg arg;
        acmd->getArg(&arg, 0);
        setShareAnimObjKind(arg.getIntData());
        return true;
    }
    }
    return false;
}

void soMotionModuleImpl::syncAnimCmdInterpreterMain(int kind, bool runNow, const soAttributeFlag& attr, bool addAhead, float frame) {
    u8 flags = m_dataAccesser.get(kind, true).unk1;
    if (kind == -1) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter(attr, m_moduleAccesser, -1, false, 0.0f);
    } else {
        if ((flags & 8) && m_moduleAccesser->getLinkModule().isLink(0) == true) {
            m_moduleAccesser->getLinkModule().getParentTaskId(0);
            soArrayVector<soAnimCmdAddressPack, 20> packs;
            m_moduleAccesser->getLinkModule().getCmdAddressPackParents(0, &packs, kind, &attr.m_mask);
            packs.isEmpty();
            m_moduleAccesser->getAnimCmdModule().resetInterpreter(static_cast<const soArray<soAnimCmdAddressPackConv>*>(static_cast<const void*>(&packs)), m_moduleAccesser, attr);
        } else {
            if (addAhead == true && m_mainAnim.m_anmChrRes != NULL) {
                frame = m_mainAnim.m_animFrame;
                frame -= getRate() * m_moduleAccesser->getSlowModule().getRate();
            }
            m_moduleAccesser->getAnimCmdModule().resetInterpreter(attr, m_moduleAccesser, kind, false, frame);
        }
        if (runNow == true) {
            soAttributeFlag flag(attr.m_mask);
            m_moduleAccesser->getAnimCmdModule().interpretCmd(m_moduleAccesser, flag, 0.0f);
            checkTransition(m_moduleAccesser);
        }
    }
}

template class soEventPresenter<soMotionEventObserver>;

namespace {
class soResourceModuleTexView {
    u32 pad[2];
public:
    virtual ~soResourceModuleTexView();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void* getTexFile(int fileIndex, u32 texResId); // 0x24
};
} // namespace

void soMotionModuleImpl::bindResFile(nw4r::g3d::ResFile* resFile) {
    if (resFile->IsValid()) {
        resFile->Release();
        nw4r::g3d::ResFile::Init(resFile);
        resFile->Bind();
        if (!motionFlags(this)->onlyChr && resFile->HasResAnmTexPat() == 1) {
            void* data = reinterpret_cast<soResourceModuleTexView*>(&m_moduleAccesser->getResourceModule())->getTexFile(0, 0xFFFF);
            if (data) {
                nw4r::g3d::ResFile texFile(data);
                nw4r::g3d::ResFile::Init(&texFile);
                resFile->Bind(texFile);
            }
        }
    }
}

// BYTES: the vtable of the build data belongs to this unit, with the heap, team and item node queries and the destructor as
// inline members that come out behind the out-of-line ones.
#define WN_BUILD_DATA_INLINE_DTOR
#define WN_BUILD_DATA_INLINE_QUERIES
#include <so/so_module_accesser.h>
#include <types.h>
#include <wn/wn_module_accesser_build_data.h>

// The static data block of an article, as far as the build data reads it.
// HYPOTHESIS: field names from the queries that return them.
struct wnArticleStaticData {
    u8 unk0[0xC];
    soStatusData* m_statusData;           // 0x0C
    soMotionData* m_motionData;           // 0x10
    void* m_animCmdData[4];               // 0x14
    soVisibilityData* m_visibilityData;   // 0x24
};

static inline const wnArticleStaticData* getArticleData(const void* data) {
    return static_cast<const wnArticleStaticData*>(data);
}

// The checker the articles share: an article does not stop at a cliff while it moves.
class wnGroundConditionCheckerImpl : public soGroundConditionChecker {
public:
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser);
    virtual ~wnGroundConditionCheckerImpl() { }
};

static wnGroundConditionCheckerImpl g_wnGroundConditionChecker;

wnModuleAccesserBuildData::wnModuleAccesserBuildData(s32 kind, const void* data, Heaps::HeapType instHeap,
                                                     Heaps::HeapType nwModelInstHeap, Heaps::HeapType nwMotionInstHeap,
                                                     u8 resGroupNo, s32 unk10, soParamAccesser* paramAccesser, s32 unk18,
                                                     s32 unk1C, s32 unk2C, s32 unk30, s32 unk34, s32 unk38, s32 unk3C)
{
    m_kind = kind;
    m_data = data;
    m_resGroupNo = resGroupNo;
    this->unk10 = unk10;
    m_paramAccesser = paramAccesser;
    this->unk18 = unk18;
    this->unk1C = unk1C;
    m_instanceHeap = instHeap;
    m_nwModelInstanceHeap = nwModelInstHeap;
    m_nwMotionInstanceHeap = nwMotionInstHeap;
    this->unk2C = unk2C;
    this->unk30 = unk30;
    this->unk34 = unk34;
    this->unk38 = unk38;
    this->unk3C = unk3C;
}

void* wnModuleAccesserBuildData::getAnimCmdData(u32 eventThread, s32 p2) const {
    if (p2 == 0) {
        switch (eventThread) {
        case 0:
            return getArticleData(m_data)->m_animCmdData[0];
        case 1:
            return getArticleData(m_data)->m_animCmdData[1];
        case 2:
            return getArticleData(m_data)->m_animCmdData[2];
        case 3:
            return getArticleData(m_data)->m_animCmdData[3];
        case 5:
            return reinterpret_cast<void*>(unk38);
        }
    }
    return NULL;
}

u32 wnModuleAccesserBuildData::getMdlResId() const {
    return 0xFFFF;
}

u32 wnModuleAccesserBuildData::getAnmResId() const {
    return 0xFFFF;
}

u8 wnModuleAccesserBuildData::getResGroupNo() const {
    return m_resGroupNo;
}

soMotionData* wnModuleAccesserBuildData::getMotionData() const {
    return getArticleData(m_data)->m_motionData;
}

soStatusData* wnModuleAccesserBuildData::getStatusData() const {
    return getArticleData(m_data)->m_statusData;
}

soVisibilityData* wnModuleAccesserBuildData::getVisibilityData() const {
    return getArticleData(m_data)->m_visibilityData;
}

soParamAccesser* wnModuleAccesserBuildData::getParamAccesser() const {
    return m_paramAccesser;
}

s32 wnModuleAccesserBuildData::getAreaCategory() const {
    return 4;
}

void* wnModuleAccesserBuildData::getCameraRangeSet() const {
    void* rangeSet = reinterpret_cast<void*>(unk18);
    if (rangeSet != NULL) {
        return rangeSet;
    }
    return NULL;
}

void* wnModuleAccesserBuildData::getCameraClipSphereSet() const {
    return reinterpret_cast<void*>(unk1C);
}

soShakeData* wnModuleAccesserBuildData::getShakeData() const {
    return reinterpret_cast<soShakeData*>(unk2C);
}

void* wnModuleAccesserBuildData::getEffectEmitData() const {
    return reinterpret_cast<void*>(unk30);
}

soGroundConditionChecker* wnModuleAccesserBuildData::getGroundConditionChecker() const {
    return &g_wnGroundConditionChecker;
}

soJostleData* wnModuleAccesserBuildData::getJostleData() const {
    return reinterpret_cast<soJostleData*>(unk34);
}

soEffectCommonData* wnModuleAccesserBuildData::getEffectCommonData() const {
    return reinterpret_cast<soEffectCommonData*>(unk3C);
}

bool wnGroundConditionCheckerImpl::isConditionNoCliffStop(soModuleAccesser* moduleAccesser) {
    Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2));
    return speed.lengthSq() > 0.1f * 0.1f;
}

#define SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN // the table assignment is declared; this unit expands the definition below
#define FT_MODULE_BUILDER
#define WN_SIMPLE_INLINE_TEAM
#define SO_NULLABLE_INLINE_CTOR
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_EFFECT_TIME_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_EVENT_OBSERVER_DTOR_INLINE
#define WN_SIMPLE_UNIT
#define SO_ANIM_CMD_UNK44_ARGS // activate hands its address packs to slot 0x44
#define WN_TRANSITION_CTOR_INLINE // BYTES: the motion builder expands the transition setup in its own constructor.
#define WN_TRANSITION_INFO_BARE // BYTES: the expanded target constructor stores transition-info fields directly.
#define WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl>
#include <ft/ft_fighter_builder.h>
#include <wn/wn_simple.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_module_hyp.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_heap_module.h>
#include <so/so_value_accesser.h>
#include <wn/wn_activate_desc.h>
#include <so/so_singleton_concrete.h>

// HYPOTHESIS: field names (the two tables go to the motion and the animation command modules).
struct wnSimpleData {
    u32 m_resGroupNo;                    // 0x00: only its low byte is used
    char _0x04[0xC];
    void* m_motionTable;                 // 0x10
    char _0x14[0x8];
    const acAnimCmdConv** m_animCmdTable; // 0x1C
    char _0x20[0x14];
    s32 m_motionNum;                     // 0x34: the entries of both tables
};

// HYPOTHESIS: the pair soMotionModule::setData reads.
struct wnSimpleMotionData {
    void* m_table;
    s32 m_num;
};

static int s_invalidPhysicsId = -1;

// BYTES: this unit expands these constructors, which other units call out of line (as in wn_fox_land_master.cpp).
typedef const acAnimCmdConv* acAnimCmdConvPtr;
inline __attribute__((always_inline))
soArrayContractibleTable<acAnimCmdConvPtr>::soArrayContractibleTable() : m_elements(nullptr), m_size(0) { }
inline __attribute__((always_inline))
soArrayContractibleTable<acAnimCmdConvPtr>::soArrayContractibleTable(acAnimCmdConvPtr* elements, s32 size)
    : m_elements(elements), m_size(size) {
    if (!elements) {
        m_size = 0;
    }
}
template <>
inline soArrayContractibleTable<acAnimCmdConvPtr>::~soArrayContractibleTable() { }
inline soArrayContractibleTable<acAnimCmdConvPtr>&
soArrayContractibleTable<acAnimCmdConvPtr>::operator=(const soArrayContractibleTable<acAnimCmdConvPtr>& other) {
    if (this == &other) {
        return *this;
    }
    soConnectable<soArrayContractibleTable<acAnimCmdConvPtr> >::operator=(other);
    m_elements = other.m_elements;
    m_size = other.m_size;
    if (m_elements == nullptr) {
        m_size = 0;
    }
    return *this;
}
inline __attribute__((always_inline)) soArrayVector<acCmdInterpreterStackData, 8>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// Starts the article with its data's resource group, motions and animation commands.
// HYPOTHESIS: the meaning of the parameters that keep an unk name.
void wnSimple::activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1, const Vec3f& position,
                        s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8, bool unk9, s32 unk10, s32 unk11,
                        bool unk12) {
    m_data = data;
    wnActivateDesc desc(founderTaskId, resourceId, static_cast<u32>(unk3) == 0xFFFF ? resourceId : unk3,
                        static_cast<u32>(unk2) == 0xFFFF ? resourceId : unk2, static_cast<u8>(data->m_resGroupNo),
                        static_cast<u8>(data->m_resGroupNo), unk8, 0, position, 0.0f, -1, 0, unk10, unk11, 0, 0x35F, unk4);
    desc.unk14 = unk7;
    desc.flagsHighPair = 3;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.flagBit2 = unk6;
    desc.flagBit1 = unk0;
    desc.flagBit0 = unk9;
    desc.unk4DHigh = 0;
    desc.flag4DBit6 = unk12;
    Weapon::activate(&desc);
    wnSimpleMotionData motionData = {data->m_motionTable, data->m_motionNum};
    m_moduleAccesser->getMotionModule().setData(&motionData);
    if (data->m_animCmdTable != nullptr) {
        m_table = soArrayContractibleTable<const acAnimCmdConv*>(data->m_animCmdTable, data->m_motionNum);
        m_moduleAccesser->getAnimCmdModule().unk44(2, &m_pack);
    }
    if (unk1 == true) {
        m_moduleAccesser->getLinkModule().setModelConstraintFlag(8);
    }
    getPhysicsModule(m_moduleAccesser).unk18(resourceId, 0, reinterpret_cast<void*>(s_invalidPhysicsId), 0, s_invalidPhysicsId, 0, 0, -1);
    getPhysicsModule(m_moduleAccesser).unk4C(1);
    if (m_moduleAccesser->getLinkModule().isLink(3) == true && !unk5) {
        m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(7), false);
    }
}

// HYPOTHESIS: physics slot 0x1C stops the secondary motion; +169A marks an article that deletes itself on deactivation.
void wnSimple::deactivate(bool unk) {
    getPhysicsModule(m_moduleAccesser).unk1C();
    Weapon::deactivate(unk);
    if (unk169A == true) {
        delete this;
    }
}

template <>
void wnClassInfoImpl<133, wnSimple, wnSimpleData>::createArray(s32 count, s32 heapType, s32 articleId,
                                                               const wnArticleBuildInfo& info,
                                                               wnArticleList* list) const {
    bool found = false;
    wnSimpleData* data = g_ftCommonDataAccesser.getSimpleData((ftKind)info.kindInfo->subKind, &found);
    for (s32 i = 0; i < count; i++) {
        // HYPOTHESIS: wnSimpleConstructionInfo is this build info under the constructor's recovered spelling.
        wnSimple* article = new ((Heaps::HeapType)heapType)
            wnSimple(articleId, reinterpret_cast<const wnSimpleConstructionInfo&>(info), data, false);
        if (article == nullptr) {
            OSReport("wnClassInfoImpl::createArray allocation fail\n");
        } else {
            soArticle* entry = static_cast<soArticle*>(article);
            list->insert(entry);
        }
    }
}

wnClassInfoImpl<133, wnSimple, wnSimpleData> g_wnSimpleClassInfo;

soTeamModuleBuilder<wnSimpleTeamBuildConfig>::soTeamModuleBuilder(s32 no, soModuleAccesser* acc) :
    m_primary(no), m_secondary(no), m_module(&m_primary, &m_secondary, &m_primary, acc, &g_soEventObserverRegistrationDescNull) { }

soPostureModuleBuilder<soPostureModuleBuildConfig<0, soPostureModuleSimple> >::soPostureModuleBuilder(
    soModuleAccesser* accesser, soEventObserverRegistrationDesc* desc) :
    m_module(accesser, get(), desc) {
    m_module.initRot();
}

#pragma push
#pragma inline_depth(8)
#pragma inline_max_size(1000)
#pragma inline_max_auto_size(1000)
#pragma inline_max_total_size(4000)
// The null array has to be this function: its guard is what the shake constructor inlines.
template<>
inline soArray<soShakeTerm>& getNullArray<soShakeTerm>() __attribute__((always_inline)) {
    static soArrayNull<soShakeTerm> NullObj;
    return NullObj;
}
template<>
inline soArray<soPhysicsIKHandle>& getNullArray<soPhysicsIKHandle>() __attribute__((always_inline)) {
    static soArrayNull<soPhysicsIKHandle> NullObj;
    return NullObj;
}
soShakeModuleBuilder<soShakeModuleBuildConfig<0, soShakeModuleSimple> >::soShakeModuleBuilder(soModuleAccesser* accesser, void* data) :
    m_module(accesser, get(), data) { }
#pragma pop

#pragma auto_inline off
wnSimple::wnSimple(s32 articleId, const wnSimpleConstructionInfo& info, wnSimpleData* data, bool unk) :
    wnWeaponBuilder<wnSimpleModuleAccesserBuildConfig>(
        "wnSimple", 0x85, data, articleId, &info, 1,
        wnModuleAccesserBuildData(0x85, data,
            reinterpret_cast<soHeapModule*>(info.heapModule)->getInstanceHeap(),
            reinterpret_cast<soHeapModule*>(info.heapModule)->getNWModelInstanceHeap(),
            reinterpret_cast<soHeapModule*>(info.heapModule)->getNWMotionInstanceHeap(),
            0, -1, &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0),
        unk),
    m_pack(reinterpret_cast<soArrayFixed<const acAnimCmdConv*>*>(&m_table),
           reinterpret_cast<soArrayFixed<const acAnimCmdConv*>*>(&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance),
           reinterpret_cast<soArrayFixed<const acAnimCmdConv*>*>(&soSingletonConcrete<soArrayContractibleNull<const acAnimCmdConv*> >::ms_instance)) {
    Weapon::initialize();
    Weapon::deactivate(false);
}
#pragma auto_inline on

// TODO: clean up, give variables real names
namespace jj_1E1E84 {
extern "C" void fn_27_1E1E84(void) {}
}


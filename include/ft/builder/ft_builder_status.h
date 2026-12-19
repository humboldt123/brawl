#pragma once

// soStatusModuleBuilder<soStatusModuleBuildConfig<StatusKinds, GeneralWork, 274, 71, Transition>> (0xEB8 bytes):
// ftMarth fn_106_6224 (ctor) / fn_106_3394 (dtor); the soStatusModuleImpl is at +0xE08.
//   soStatusModuleBuilder(soModuleAccesser*, fbd.getStatusData(), fbd.getPreCheckAnimCmdData())

#include <ft/builder/ft_dol_holders.h>
#include <ft/builder/ft_builder_general_work.h>
#include <ft/builder/ft_builder_transition.h>
#include <ft/builder/ft_dol_types.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

// HYPOTHESIS: unk274 is the status data count, unk71 is unknown.
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, s32 Unk71, typename TransitionConfig>
class soStatusModuleBuildConfig {
public:
    enum { StatusKindCap = StatusKinds, DataCount = StatusDataCount, Unk = Unk71 };
    typedef GeneralWorkConfig GeneralWorkBuildConfig;
    typedef TransitionConfig TransitionBuildConfig;
};

template <typename V>
class soArrayQueueImpl {
    V* m_array;
    V m_vector;
public:
    soArrayQueueImpl(const s32& initial) : m_array(&m_vector), m_vector(1, initial, 0) {
        soArray<s32>* array = &m_vector;
        array->capacity();
    }
    // The default-built queue (Falco's trail of positions).
    soArrayQueueImpl() : m_array(&m_vector), m_vector(0) {
        soArray<typename V::value_type>* array = &m_vector;
        array->capacity();
    }
    // The queue of a given capacity filled with copies of one element (Fox's trail of positions).
    template <class E>
    soArrayQueueImpl(s32 size, const E& initial) : m_array(&m_vector), m_vector(size, initial, 0) {
        soArray<E>* array = &m_vector;
        array->capacity();
    }
    V* getArray() { return m_array; }
};

// The null array of a status builder's uniq process holder.
// SO_STATUS_SINGLETON_NULL_ARRAY: a unit whose fighter builder also uses the singleton type (Snake, by the map names).
template <typename BC>
struct soStatusUniqProcNullArray {
#if (defined(WN_ARTICLE_NATIVE_BUILDERS) || defined(SO_STATUS_SINGLETON_NULL_ARRAY)) && !defined(WN_STATUS_PLAIN_NULL_ARRAY)
    typedef soSingletonHolder<soArrayNull<soStatusUniqProcess*> > Type;
#else
    typedef soArrayNull<soStatusUniqProcess*> Type;
#endif
};
#ifdef FT_STATUS_WN_SINGLETON_NULL_ARRAY
// The articles' status builders use the singleton type while the fighter's keeps the plain one (Zelda, by the map names).
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class wnStatusModuleBuildConfig;
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
struct soStatusUniqProcNullArray<wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> > {
    typedef soSingletonHolder<soArrayNull<soStatusUniqProcess*> > Type;
};
#endif

template <typename BC>
class soStatusModuleBuilder {
    soArrayContractibleTable<const soStatusData> m_statusTable;                                           // +0x0
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;                       // +0x10
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;                    // +0xF0
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, BC::StatusKindCap>, typename soStatusUniqProcNullArray<BC>::Type> m_uniqProcs; // +0x964
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;                                            // +0xDF4
    soStatusModuleImpl m_module;                                                                          // +0xE08
#if !defined(WN_STATUS_NO_TAIL) && !defined(SO_STATUS_KINETIC_SLOT) // an article whose next module is the empty null builder has no tail word
    u32 unkEB4;
#endif
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData,
#ifdef WN_STATUS_MODULE_KIND_COUNT_ZERO
                 // BYTES: Samus's articles hand the module a status kind count of 0 whatever the capacity of the uniq
                 // process array is. HYPOTHESIS: one more value of the original build configuration.
                 0,
#else
                 BC::StatusKindCap,
#endif
                 1) { }
#ifdef FT_STATUS_BUILDER_DTOR_NOINLINE
    // The unit that defines this macro calls the teardown of the status builder out of line.
    ~soStatusModuleBuilder() __attribute__((never_inline)) { }
#endif
    soStatusModule* getModule() { return &m_module; }
};

#ifdef FT_STATUS_NO_TAIL_FOR_WN
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class wnStatusModuleBuildConfig;

template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class soStatusModuleBuilder<wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> > {
    typedef wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, BC::StatusKindCap>, soArrayNull<soStatusUniqProcess*> > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, BC::StatusKindCap, 1) { }
    soStatusModule* getModule() { return &m_module; }
};
#endif

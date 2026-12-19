// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_DONKEY_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/donkey/ft_donkey.h>
#include <ft/donkey/ft_donkey_extend_param_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDonkeyBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the repeated ones are the null placeholders of the
// unused status ranges.
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalEnd;
extern "C" {
extern soStatusUniqProcess lbl_92_bss_1C4;
extern soStatusUniqProcess lbl_92_bss_1D4;
extern soStatusUniqProcess lbl_92_bss_244;
extern soStatusUniqProcess lbl_92_bss_254;
extern soStatusUniqProcess lbl_92_bss_274;
extern soStatusUniqProcess lbl_92_bss_264;
extern soStatusUniqProcess lbl_92_bss_284;
extern soStatusUniqProcess lbl_92_bss_294;
extern soStatusUniqProcess lbl_27_bss_73BC;
extern soStatusUniqProcess lbl_92_bss_1E4;
extern soStatusUniqProcess lbl_92_bss_204;
extern soStatusUniqProcess lbl_92_bss_224;
extern soStatusUniqProcess lbl_92_bss_234;
}

ftDonkeyExtendParamAccesser g_ftDonkeyExtendParamAccesser;

ftClassInfoImpl<Fighter_Donkey, ftDonkey> g_ftClassInfoDonkey;

ftDonkey::ftDonkey(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDonkeyBuildConfig>(entryId,
                                         Fighter_Donkey,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Donkey)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[35] = {0};
    processes[1] = &lbl_92_bss_1C4;
    processes[2] = &lbl_92_bss_1D4;
    processes[4] = &g_ftDonkeyStatusUniqProcessFinal;
    processes[5] = &lbl_92_bss_244;
    processes[6] = &lbl_92_bss_254;
    processes[7] = &lbl_92_bss_244;
    processes[8] = &lbl_92_bss_244;
    processes[9] = &lbl_92_bss_244;
    processes[10] = &lbl_92_bss_244;
    processes[11] = &lbl_92_bss_244;
    processes[12] = &lbl_92_bss_244;
    processes[13] = &lbl_92_bss_244;
    processes[14] = &lbl_92_bss_274;
    processes[15] = &lbl_92_bss_264;
    processes[16] = &lbl_92_bss_284;
    processes[17] = &lbl_92_bss_264;
    processes[18] = &lbl_92_bss_264;
    processes[19] = &lbl_92_bss_264;
    processes[20] = &lbl_92_bss_264;
    processes[21] = &lbl_92_bss_264;
    processes[22] = &lbl_92_bss_264;
    processes[23] = &lbl_92_bss_264;
    processes[24] = &lbl_92_bss_294;
    processes[25] = &lbl_92_bss_294;
    processes[26] = &lbl_92_bss_294;
    processes[27] = &lbl_92_bss_294;
    processes[30] = &lbl_27_bss_73BC;
    processes[31] = &lbl_92_bss_1E4;
    processes[33] = &lbl_92_bss_204;
    processes[34] = &g_ftDonkeyStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 35);
    m_moduleAccesser->getStatusModule().setUniqProc(0x97, &lbl_92_bss_224);
    m_moduleAccesser->getStatusModule().setUniqProc(0x39, &lbl_92_bss_234);
    m_moduleAccesser->getStatusModule().setUniqProc(0x3A, &lbl_92_bss_234);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// HYPOTHESIS: the works 0x10000040 / 0x10000041 / 0x10000042 hold the state of the barrel conga (the effect of the drum and
// the pending-change flag 0x1200003d); the common effect 0x1a is the drum.
void ftDonkey::onStart(int startKind) {
    if (startKind == 8) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003d)) {
            int effectHandle = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
            m_moduleAccesser->getEffectModule().remove(effectHandle);
        }
    }
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000042);
    Fighter::onStart(startKind);
}

// While the fighter is held by an opponent in the statuses 0x120..0x129 the grab is released.
bool ftDonkey::notifyEventCaptureStatus(soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) {
    int status = moduleAccesser->getStatusModule().getStatusKind();
    if (status >= 0x120 && status <= 0x129) {
        moduleAccesser->getStatusModule().changeStatusRequest(-1, moduleAccesser);
    }
    return Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3);
}

// The conga barrel of the Final Smash starts at the stage object of the fighter with its team.
bool ftDonkey::activeArticle(wnDonkeyBarrelConga* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam());
    return true;
}

// The drum sound article starts at the node 5 of the fighter, shaped by the four float works 0x21000005..8.
bool ftDonkey::activeArticle1(wnDonkeySoundEffect* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    soWorkManageModule* work;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(5, false);
    pos.m_z = 0.0f;
    work = acc->m_enumerationStart->m_workManageModule;
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), &pos, work->getFloat(0x21000005), work->getFloat(0x21000006), work->getFloat(0x21000007), work->getFloat(0x21000008), work->isFlag(0x22000011));
    return false;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Donkey, copied into the
// descriptor), the heap module and the data block of the fighter kind.
// HYPOTHESIS: the original builds these in the holder constructor itself.
struct ftDonkeyArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    ftDonkeyArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
};

struct ftDonkeyArticleKind : wnArticleKindInfo {
    ftDonkeyArticleKind() {
        kind = 0;
        subKind = Fighter_Donkey;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind through a call)
};

// The descriptor keeps the address of the kind temporary of the caller.
struct ftDonkeyArticleBuildInfo : wnArticleBuildInfo {
    ftDonkeyArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};


template <class W> struct ftDonkeyArticleTraits;
#define FT_DONKEY_TRAITS(W, DATA, ID) \
    template <> struct ftDonkeyArticleTraits<W> { \
        enum { ArticleId = ID }; \
        typedef DATA Data; \
    };

FT_DONKEY_TRAITS(wnDonkeyBarrelConga, wnDonkeyBarrelCongaData, 0)
FT_DONKEY_TRAITS(wnDonkeySoundEffect, wnDonkeySoundEffectData, 1)

// Every article of the fighter is built by this constructor from the data of the fighter kind; the data lookup is called
// in the argument list after the descriptor, with a second kind temporary.
template <class W>
wnArticleHolder<W>::wnArticleHolder(soModuleAccesser* acc) : soInstancePoolRoot(acc),
    m_instance(ftDonkeyArticleTraits<W>::ArticleId, ftDonkeyArticleBuildInfo(ftDonkeyArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), g_ftCommonDataAccesser.getWeaponData<typename ftDonkeyArticleTraits<W>::Data>(ftDonkeyArticleKind().getSubKind(), &ftDonkeyArticleDataTag().m_resourceGroup)) { }

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnDonkeyBarrelConga>::~wnArticleHolder();
template wnArticleHolder<wnDonkeySoundEffect>::~wnArticleHolder();
template wnArticleHolder<wnDonkeySoundEffect>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftDonkeyArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftDonkeyArticleMediator, 5>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftDonkeyArticleMediator, 5>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftDonkeyArticleMediator::~ftDonkeyArticleMediator() { }
#pragma dont_inline off

s32 ftDonkeyArticleMediator::getMediateNum() { return 2; }
void ftDonkeyArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 BarrelConga, 1 SoundEffect (the rest are unused).

#define FT_DONKEY_POOL_BARRELCONGA_BASE static_cast<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>&>(m_pools)
#define FT_DONKEY_POOL_BARRELCONGA FT_DONKEY_POOL_BARRELCONGA_BASE.getSub()
#define FT_DONKEY_POOL_SOUNDEFFECT_BASE static_cast<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>&>(m_pools)
#define FT_DONKEY_POOL_SOUNDEFFECT FT_DONKEY_POOL_SOUNDEFFECT_BASE.getSub()

#define FT_DONKEY_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

void ftDonkeyArticleMediator::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnDonkeyBarrelConga* weapon = FT_DONKEY_POOL_BARRELCONGA.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        wnDonkeySoundEffect* weapon = FT_DONKEY_POOL_SOUNDEFFECT.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftDonkeyArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftDonkeyActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftDonkeyArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>, ftDonkeyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>, ftDonkeyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftDonkeyArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftDonkeyArticleActivator;
template <> struct ftDonkeyArticleActivator<wnDonkeyBarrelConga> {
    static bool activate(wnDonkeyBarrelConga* weapon, soModuleAccesser* acc) { return ftDonkey::activeArticle(weapon, acc); }
};
template <> struct ftDonkeyArticleActivator<wnDonkeySoundEffect> {
    static bool activate(wnDonkeySoundEffect* weapon, soModuleAccesser* acc) { return ftDonkey::activeArticle1(weapon, acc); }
};

soArticle* ftDonkeyArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeyBarrelConga> >(static_cast<wnArticlePool<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeySoundEffect> >(static_cast<wnArticlePool<wnDonkeySoundEffect, 4, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

bool ftDonkeyArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnDonkeyBarrelConga>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotShoot<wnDonkeySoundEffect>(article, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(true)
    default: return false;
    }
}


// FIXME: Test code present only to emit the shared builder functions; delete once ftDonkey is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftDonkeyInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {


}

// Second placeholder batch: field accessors, flag/array helpers, delete-if-flag destructors and virtual tail calls.
extern "C" {

struct ftDonkeyFlagByte {
    u8 flag : 1;
    u8 rest : 7;
};
struct ftDonkeyVirtualSlots {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
};

// Delete-if-flag virtual destructors.

// Subobject getters (this + constant).

// Bit flags in the u32 array at +0x1C.

// Float array at +0x14.

// Int array at +0x0C.

// Byte flags and small copies.

// Virtual tail calls.










}

// Stage-object thunks: this adjusted by a constant, then a tail call to the Fighter notify method of that base.
extern "C" {


}

// Fighter event thunks: adjust `this` back to the Fighter base, then tail-call the Fighter method.
extern "C" {
} // extern "C"

// TODO: clean up, give variables real names
namespace jj_3AA4 {
extern "C" void* __dt__19soReflectModuleImplFv(void*, short);
extern "C" void __dl__FPv(void*);

extern "C" void* fn_92_3AA4(void* object, short flag) {
    if (object != 0) {
        __dt__19soReflectModuleImplFv(object, -1);
        if (flag > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}

// TODO: clean up, give variables real names
namespace jj_8E5C {
struct Blob {
    void* vptr;
};

struct Dispatch {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};

extern "C" {
extern signed char lbl_92_bss_1AC;
extern Blob lbl_92_bss_1B0;
extern char lbl_92_bss_198[];
void processUpdate__7FighterFv(void*);
void __ct__18ftDonkeyTransactorFv(void*);
void* __dt__18ftDonkeyTransactorFv(void*, int);
void* __register_global_object(void* object, void* destructor, void* chain);
}

extern "C" void fn_92_8E5C(void* obj) {
    processUpdate__7FighterFv(obj);
    if (lbl_92_bss_1AC == 0) {
        __ct__18ftDonkeyTransactorFv(&lbl_92_bss_1B0);
        __register_global_object(&lbl_92_bss_1B0, (void*)__dt__18ftDonkeyTransactorFv, &lbl_92_bss_198);
        lbl_92_bss_1AC = 1;
    }
    reinterpret_cast<Dispatch*>(&lbl_92_bss_1B0)
        ->v3(*reinterpret_cast<void**>(reinterpret_cast<char*>(obj) + 0x60));
}
}

// TODO: clean up, give variables real names
namespace jj_8EE4 {
struct DonkeyAccesser;

struct DonkeyEventHandler {
    unsigned char padding[0x60];
    DonkeyAccesser* accesser;
};

class DonkeyStatusModule {
public:
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual bool changeStatusRequest(int, DonkeyAccesser*);
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual int getStatusKind();
};

class DonkeyModule {
public:
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void set(int);
};

struct DonkeyModules {
    unsigned char padding00[0x3C];
    DonkeyModule* module;
    unsigned char padding40[0x30];
    DonkeyStatusModule* status;
};

struct DonkeyAccesser {
    unsigned char padding[0xD8];
    DonkeyModules* modules;
};

extern "C" void notifyEventLink__7FighterFP15soLinkEventArgsP16soModuleAccesserP11StageObjecti(
    DonkeyEventHandler*, int*, DonkeyAccesser*, void*, int);

extern "C" void fn_92_8EE4(
    DonkeyEventHandler* self,
    int* event,
    DonkeyAccesser* accesser,
    void* object,
    int eventType)
{
    DonkeyStatusModule* status = accesser->modules->status;
    int kind = status->getStatusKind();

    switch (*event) {
    case 0x453:
        if (kind >= 0x120 && kind <= 0x129) {
            status->changeStatusRequest(0x3B, self->accesser);
            return;
        }
        break;

    case 9:
        if (kind >= 0x120 && kind <= 0x129) {
            accesser->modules->module->set(0);
            status->changeStatusRequest(0x3B, self->accesser);
            return;
        }
        break;
    }

    notifyEventLink__7FighterFP15soLinkEventArgsP16soModuleAccesserP11StageObjecti(self, event, accesser, object, eventType);
}
}

// TODO: clean up, give variables real names
namespace jj_9E50 {
extern "C" s32 g_soValueVariation;

extern "C" s32 getValueVariation__15soValueAccesserFv() {
    return g_soValueVariation;
}
}

// TODO: clean up, give variables real names
namespace jj_AFF0 {
extern "C" void* __dt__15soKineticEnergyFv(void*, short);
extern "C" void __dl__FPv(void*);

extern "C" void* __dt__25ftKineticEnergyControllerFv(void* object, short deleting) {
    if (object != 0) {
        if (object != 0) {
            short baseDeleting = 0;
            __dt__15soKineticEnergyFv(object, baseDeleting);
        }
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}

// TODO: clean up, give variables real names
namespace jj_CAB4 {
extern "C" void fn_92_8EE4(void*);

extern "C" void fn_92_CAB4(void* self) {
    fn_92_8EE4(reinterpret_cast<u8*>(self) - 0x54);
}
}

void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_42E4 {

extern "C" void* __dt__17soSoundModuleImplFv(void*, short);

extern "C" void* fn_92_42E4(void* object, short deleting) {
    if (object != 0) {
        __dt__17soSoundModuleImplFv(static_cast<unsigned char*>(object) + 0xC, -1);
        if (deleting > 0) {
            operator delete(object);
        }
    }
    return object;
}
}

#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
#pragma dont_inline off
#pragma dont_inline on
soParamAccesser::~soParamAccesser() { }
#pragma dont_inline off
#pragma dont_inline on
soTeam::~soTeam() { }
#pragma dont_inline off
soArticleMediator::~soArticleMediator() { }

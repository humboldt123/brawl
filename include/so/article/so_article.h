#pragma once

#include <StaticAssert.h>
#include <so/event/so_event_presenter.h>
#include <so/so_null.h>
#ifndef SO_NULL_UNIT // BYTES: there each interface is defined with its null object, not all of them here
#include <so/so_module_accesser.h>
#else
#include <so/situation/so_situation_event_presenter.h>
#endif
#include <types.h>

class soModuleAccesser;
class soArticleEventObserver : public soEventObserver<soArticleEventObserver> {
public:
    virtual void addObserver(short param1, s8 param2);
    char _spacer1[2];
#ifdef SO_ARTICLE_EVENT_OBSERVER_FULL
    // BYTES: opt-in (the Toad unit wn_peach_kinopio.cpp): the full class. Its arrays are built by __construct_array with
    // the out-of-line default constructor and destructor (sora_melee 0xCDCC4 / 0xCDA70) and a 16 byte stride.
    soArticleEventObserver();
    ~soArticleEventObserver();
#ifdef SO_ARTICLE_EVENT_OBSERVER_ACCESSER // opt-in: the sora_melee generate-article module stores its accesser here
    soModuleAccesser* m_moduleAccesser; // HYPOTHESIS: name; stored by soGenerateArticleManageModuleImpl
#else
    u32 unkC;
#endif
#endif
};
#ifdef SO_ARTICLE_EVENT_OBSERVER_FULL
static_assert(sizeof(soArticleEventObserver) == 16, "Class is wrong size!");
#else
static_assert(sizeof(soArticleEventObserver) == 12, "Class is wrong size!");
#endif

// Local copy of BrawlHeaders' so/article/so_article.h that shadows it (-I include comes first): the original
// declares soLogAttackInfo as a bare aggregate, but the REL has an out-of-line default constructor for it
// (ftLogPatternModule builds arrays of these through __construct_array).
struct soLogAttackInfo {
    int _0;
    int _4;
    int _8;
    soLogAttackInfo(); // defined out of line in ft_log_pattern_module.cpp
    soLogAttackInfo(int a, int b) : _0(a), _4(b), _8(0) { } // value of the article work variables (Weapon::getLogAttackInfo)
    // The history is ordered by the first word (the attack serial ftLogAttackInfoModule::getAttackInfo searches for).
    // HYPOTHESIS: the operators soArrayUtility::Compare uses; only the first word takes part.
    bool operator==(const soLogAttackInfo& other) const { return _0 == other._0; }
    bool operator<(const soLogAttackInfo& other) const { return _0 < other._0; }
#ifdef SO_ARTICLE_LOG_UNIT
    ~soLogAttackInfo();
#else
    ~soLogAttackInfo() { } // non-trivial: makes array construction go through __construct_array
#endif
};

class soArticle : public soNullable, public soEventPresenter<soArticleEventObserver> {
public:
    // (manageId, unitId) constructor of the presenter used by the generic article base (Weapon).
#ifdef SO_ARTICLE_CTOR_LOCAL_STORE
    // MATCH-ONLY (opt-in, wn_weapon.cpp): the presenter's lookup fills a local that is stored once.
    soArticle(s16 manageId, s16 unitId) :
        soNullable(false), soEventPresenter<soArticleEventObserver>(manageId, unitId, soEventPresenterLocalStoreTag()) { }
#else
    soArticle(s16 manageId, s16 unitId) : soNullable(false), soEventPresenter<soArticleEventObserver>(manageId, unitId) { }
#endif
    soArticle() { }
#ifdef SO_NULL_UNIT
    // The constructor it_item.cpp defines, inline here.
    soArticle(bool isNull) : soNullable(isNull), soEventPresenter<soArticleEventObserver>(-1, 11, soEventPresenterLocalStoreTag()) { }
#endif
#ifdef IT_ITEM_OBSERVER_CTORS
    soArticle(bool isNull);
#endif
    bool setDeactivateDescendant();
    // Non-virtual helpers of the generic article code (sora_melee).
    void setNotifyArticleEventRemove(soModuleAccesser* moduleAccesser);
    void setNotifyArticleEventEject(int unk, soModuleAccesser* moduleAccesser);
#ifndef SO_ARTICLE_LOG_HELPER_LATE
    void updateLogAttackInfo(u32 teamOwnerId);
#endif
#if !defined(WN_WEAPON_BUILDER) && !defined(SO_NULL_UNIT) // MATCH-ONLY: ahead of the virtual overload it changes the order of the weak copies in the article RELs
    void intrudeLogAttackInfo(u32 teamOwnerId, int attackKind);
#endif
    // TODO
#ifdef SO_ARTICLE_DTOR_INLINE
    virtual ~soArticle() { } // MATCH-ONLY: inline in the generic article base (Weapon)
#else
    virtual ~soArticle();
#endif
    virtual void remove() = 0;
    virtual int getArticleId() = 0;
    virtual s16 getArticleEventManageId() = 0;
    virtual int getTaskId() = 0;
    virtual void changeMotion(int motionKind, bool);
    virtual void setFrame(float frame);
    virtual void setRate(float rate);
    virtual void changeStatus(int statusKind);
    virtual void setVisibilityWhole(bool);
    virtual void setVisibility(int, int);
    virtual void set2nd(u8);
#ifdef WN_WEAPON_BUILDER // inline in the article RELs (weak copies)
    virtual void action(int, float) { }
#else
    virtual void action(int, float);
#endif
    virtual void setSituationKind(SituationKind);
    virtual bool isConstraint(bool);
    virtual void deactivateDescendantForce();
#ifdef FT_KIRBY_ARTICLE_POOLS
    static bool checkActivate(soArticle& article) { return article.isActiveArticle(); }
#endif
    virtual bool isActiveArticle() = 0;
    virtual void deactivateArticle() = 0;
    virtual int getOwnerDeactiveTreatType();
    virtual u32 getFounderTaskId();
    virtual void have(int, int, int) = 0;
    virtual void linkOwner(int, int) = 0;
    virtual void unlinkOwner(int) = 0;
    virtual bool isSyncOwnerStatus() = 0;
    virtual void setSyncOwnerStatus(bool) = 0;
    virtual void setLogAttackInfo(soLogAttackInfo* logAttackInfo);
    virtual soLogAttackInfo getLogAttackInfo();
    virtual void updateLogAttackInfo();
#ifdef SO_ARTICLE_LOG_HELPER_LATE
    // HYPOTHESIS: opt-in (ft_peach wn_peach_kassar.cpp): the helper overload is declared after the virtual one; the first
    // declaration of the name sets where the Weapon thunk of updateLogAttackInfo is emitted.
    void updateLogAttackInfo(u32 teamOwnerId);
#endif
#ifdef WN_WEAPON_BUILDER // inline in the article RELs (weak copies)
    virtual void intrudeLogAttackInfo() { }
#else
    virtual void intrudeLogAttackInfo();
#endif
    // HYPOTHESIS: parameters. The map's name for sora_melee 0x8D5C8: the article takes over the attack log of the fighter
    // with this task id. BYTES: declared after the virtual overload, because the first declaration of a name sets the
    // place of its virtuals in the vtable.
    virtual float getActiveGlobalFrame();
    virtual void setAttackPowerMulPattern(float);
};
static_assert(sizeof(soArticle) == 20, "Class is wrong size!");

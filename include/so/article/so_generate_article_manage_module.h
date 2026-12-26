#pragma once
#include <types.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/link/so_link_event_presenter.h>
#include <StaticAssert.h>
class soArticle;
// The whole-visibility flag: map names carry no parameter types, so u8 is a guess. Units whose callers pass a bool
// argument through unchanged (no clrlwi before the virtual call) opt in to bool.
#ifndef SO_VISIBILITY_WHOLE_ARG
#ifdef SO_VISIBILITY_WHOLE_BOOL
#define SO_VISIBILITY_WHOLE_ARG bool
#else
#define SO_VISIBILITY_WHOLE_ARG u8
#endif
#endif
class soModuleAccesser;
class soArticleMediator;
class soArticleEventObserver;
struct soLogAttackInfo;
template<class T> class soArray;
// Primary interface order verified against the concrete implementation vtable.
// HYPOTHESIS: unused selector source types are represented as int until their
// original enum declarations are recovered; argument counts and ABI are verified.
class soGenerateArticleManageModule {
public:
#ifdef SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE // MATCH-ONLY: the implementation unit destroys this base without a call
    virtual ~soGenerateArticleManageModule() { }
#else
    virtual ~soGenerateArticleManageModule();
#endif
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate(bool treatAsRemoved) SO_INTERFACE_PURE; // HYPOTHESIS: the flag says the owner counts as removed (seen in StageObject::deactivate)
    // HYPOTHESIS: the second argument is a pointer (the log attack info, null by default) and the third a flag: with that
    // typing the callers get the native register copies (the flag reuses the article id zero, never the pointer zero).
    virtual soArticle* generate(int articleId, void* logAttackInfo, bool) SO_INTERFACE_PURE;
    virtual void have(int articleId, int, int selector, int taskId) SO_INTERFACE_PURE;
    virtual void shoot(int articleId, int selector, bool) SO_INTERFACE_PURE;
    virtual void changeMotion(int articleId, int motionKind, bool) SO_INTERFACE_PURE;
    virtual void setFrame(int articleId, float) SO_INTERFACE_PURE;
    virtual void setRate(int articleId, float) SO_INTERFACE_PURE;
    virtual void changeStatus(int articleId, int statusKind, int selector) SO_INTERFACE_PURE;
    virtual void setVisibilityWhole(int articleId, SO_VISIBILITY_WHOLE_ARG, int selector) SO_INTERFACE_PURE;
    virtual void set2nd(int articleId, u8, int selector) SO_INTERFACE_PURE;
    virtual void setSituationKind(int articleId, SituationKind) SO_INTERFACE_PURE;
    virtual void entry(soArticle*) SO_INTERFACE_PURE;
    virtual void eject(int taskId) SO_INTERFACE_PURE;
    virtual void remove(int articleId, int selector) SO_INTERFACE_PURE;
    virtual void removeExist(int articleId, int selector) SO_INTERFACE_PURE;
    virtual void removeExistTaskId(int taskId) SO_INTERFACE_PURE;
    virtual bool isExist(int articleId) SO_INTERFACE_PURE;
    virtual int getNum(int articleId) SO_INTERFACE_PURE;
    virtual bool isGeneratable(int articleId) SO_INTERFACE_PURE;
    virtual int getActiveNum(int articleId) SO_INTERFACE_PURE;
    virtual int getGenerateMaxNum(int articleId) SO_INTERFACE_PURE;
    virtual int getGenerateRestNum(int articleId) SO_INTERFACE_PURE;
    virtual soArticle* getArticle(int articleId) SO_INTERFACE_PURE;
    virtual soArticle* getArticleFromNo(int articleId, int number) SO_INTERFACE_PURE;
    virtual void getArticleList(soArray<soArticle*>*, int articleId, int selector) SO_INTERFACE_PURE;
    virtual void setDynamicArticleMediator(soArticleMediator*) SO_INTERFACE_PURE;
    virtual void setAutoRecycle(bool) SO_INTERFACE_PURE;
};
// The null module of sora_melee: an enemy without articles has it in its module accesser (Enemy::shoot / addParts test
// for it with a dynamic_cast).
class soGenerateArticleManageModuleNull : public soGenerateArticleManageModule {
public:
    virtual ~soGenerateArticleManageModuleNull();
    static soGenerateArticleManageModuleNull* getNullInstance();
};

static_assert(sizeof(soGenerateArticleManageModule) == 4, "Article interface layout is wrong!");
// Primary base verified by implementation RTTI at offset zero; the observer bases and fields follow the constructor.
class soGenerateArticleManageModuleImpl : public soGenerateArticleManageModule, public soStatusEventObserver,
                                          public soAnimCmdEventObserver, public soLinkEventObserver {
public:
    soModuleAccesser* m_moduleAccesser;
    soArray<soArticle*>* m_articles;
    soArticleMediator* m_mediator;
    soArray<soArticleEventObserver>* m_observers;
    soArticleMediator* m_dynamicMediator;

    soGenerateArticleManageModuleImpl(soModuleAccesser*, soArray<soArticle*>*,
        soArticleMediator*, soArray<soArticleEventObserver>*);
    virtual ~soGenerateArticleManageModuleImpl();
    virtual void getArticleList(soArray<soArticle*>*, int articleId, int selector);
    virtual void shoot(int articleId, int selector, bool);
    virtual void remove(int articleId, int selector);
    virtual void changeStatus(int articleId, int statusKind, int selector);
    virtual soArticle* generate(int articleId, void* logAttackInfo, bool);
    virtual void setVisibilityWhole(int articleId, SO_VISIBILITY_WHOLE_ARG, int selector);
    virtual void set2nd(int articleId, u8, int selector);
    virtual void removeExistTaskId(int taskId);
    virtual void eject(int taskId);
    virtual void have(int articleId, int, int selector, int taskId);
#ifndef SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
    virtual void activate();
    virtual void changeMotion(int articleId, int motionKind, bool);
    virtual void setFrame(int articleId, float);
    virtual void setRate(int articleId, float);
    virtual void setSituationKind(int articleId, SituationKind);
    virtual void removeExist(int articleId, int selector);
    virtual bool isExist(int articleId);
    virtual int getNum(int articleId);
    virtual bool isGeneratable(int articleId);
    virtual int getActiveNum(int articleId);
    virtual int getGenerateMaxNum(int articleId);
    virtual int getGenerateRestNum(int articleId);
    virtual soArticle* getArticle(int articleId);
    virtual soArticle* getArticleFromNo(int articleId, int number);
    virtual void setDynamicArticleMediator(soArticleMediator* mediator);
    virtual void setAutoRecycle(bool);
    virtual bool isObserv(char unk1);
#if defined(SO_ANIM_CMD_EVENT_OBSERVER_PURE) || defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE)
    // The observer's slots are pure in such a unit (so/anim/so_anim_cmd_event_presenter.h): the override.
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
#endif
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4);
#ifdef SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE // the table of the implementation unit has this one last
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soGenerateArticleManageModuleImpl) == 0x3c, "Article module layout is wrong!");

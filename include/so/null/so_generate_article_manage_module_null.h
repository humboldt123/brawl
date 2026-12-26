#pragma once

#include <so/null/so_article_null.h>
#define soGenerateArticleManageModuleNull soGenerateArticleManageModuleNull_header_decl
#include <so/article/so_generate_article_manage_module.h>
#undef soGenerateArticleManageModuleNull

inline soGenerateArticleManageModule::~soGenerateArticleManageModule() { }

class soGenerateArticleManageModuleNull : public soGenerateArticleManageModule {
public:
    soGenerateArticleManageModuleNull() { }
    static soGenerateArticleManageModuleNull* getNullInstance();
    virtual ~soGenerateArticleManageModuleNull() { }
    virtual void activate() { }
    virtual void deactivate(bool treatAsRemoved) { }
    virtual soArticle* generate(int articleId, void* logAttackInfo, bool) { return &g_soArticleNull; }
    virtual void have(int articleId, int, int selector, int taskId) { }
    virtual void shoot(int articleId, int selector, bool) { }
    virtual void changeMotion(int articleId, int motionKind, bool) { }
    virtual void setFrame(int articleId, float) { }
    virtual void setRate(int articleId, float) { }
    virtual void changeStatus(int articleId, int statusKind, int selector) { }
    virtual void setVisibilityWhole(int articleId, u8, int selector) { }
    virtual void set2nd(int articleId, u8, int selector) { }
    virtual void setSituationKind(int articleId, SituationKind) { }
    virtual void entry(soArticle*) { }
    virtual void eject(int taskId) { }
    virtual void remove(int articleId, int selector) { }
    virtual void removeExist(int articleId, int selector) { }
    virtual void removeExistTaskId(int taskId) { }
    virtual bool isExist(int articleId) { return false; }
    virtual int getNum(int articleId) { return 0; }
    virtual bool isGeneratable(int articleId) { return false; }
    virtual int getActiveNum(int articleId) { return 0; }
    virtual int getGenerateMaxNum(int articleId) { return 0; }
    virtual int getGenerateRestNum(int articleId) { return 0; }
    virtual void setAutoRecycle(bool) { }
    virtual soArticle* getArticle(int articleId) { return NULL; }
    virtual soArticle* getArticleFromNo(int articleId, int number) { return NULL; }
    virtual void getArticleList(soArray<soArticle*>*, int articleId, int selector) { }
    virtual void setDynamicArticleMediator(soArticleMediator*) { }
};

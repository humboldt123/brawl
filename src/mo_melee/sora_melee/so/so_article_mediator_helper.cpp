#include <so/article/so_article_mediator.h>
#include <it/it_manager.h>

// HYPOTHESIS: two unused eight-byte tag objects, (0xff, 0) and (0xff, 1), built by this unit's static initializer.
struct soArticleHelperTag {
    int unk0;
    int unk4;
    soArticleHelperTag(int a, int b) : unk0(a), unk4(b) { }
};
static soArticleHelperTag s_helperTag0(0xff, 0);
static soArticleHelperTag s_helperTag1(0xff, 1);

// Declarations shared by the fighter article pools.
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};

BaseItem* soArticleMediatorHelper::createItem(int itemKind, int articleId, int ownerTaskId) {
    BaseItem* item = itManager::getInstance()->createItem(static_cast<itKind>(itemKind), 0, ownerTaskId, NULL, 0, 0xffff, 0, 0xffff);
    if (!item)
        return NULL;
    item->setArticleId(articleId);
    return item;
}

void BaseItem::setArticleId(int articleId) { m_articleId = articleId; }

soArticle* soArticleMediatorHelper::castArticle(BaseItem* item) {
    return &static_cast<soArticle&>(*item);
}

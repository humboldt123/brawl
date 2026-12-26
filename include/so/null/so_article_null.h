#pragma once

#include <so/article/so_article.h>

inline void soArticle::setFrame(float) { }
inline void soArticle::setRate(float) { }
inline void soArticle::changeStatus(int) { }
inline void soArticle::setVisibilityWhole(bool) { }
inline void soArticle::setVisibility(int, int) { }
inline void soArticle::set2nd(u8) { }
inline void soArticle::action(int, float) { }
inline void soArticle::setSituationKind(SituationKind) { }
inline void soArticle::deactivateDescendantForce() { }
inline int soArticle::getOwnerDeactiveTreatType() { return 0; }
inline u32 soArticle::getFounderTaskId() { return -1; }
inline void soArticle::setLogAttackInfo(soLogAttackInfo*) { }
inline soLogAttackInfo soArticle::getLogAttackInfo() { return soLogAttackInfo(0, 0); }
inline void soArticle::intrudeLogAttackInfo() { }
inline float soArticle::getActiveGlobalFrame() { return -1.0f; }
inline void soArticle::setAttackPowerMulPattern(float) { }

class soArticleNull : public soArticle {
public:
#ifdef SO_NULL_UNIT
    soArticleNull() : soArticle(true) { }
#else
    soArticleNull() : soArticle(-1, 0xb) { m_isNull = true; }
#endif
    virtual void remove() { }
    virtual void changeMotion(int motionKind, bool) { }
    virtual int getArticleId() { return -1; }
    virtual s16 getArticleEventManageId() { return -1; }
    virtual int getTaskId() { return -1; }
    virtual bool isActiveArticle() { return false; }
    virtual void deactivateArticle() { }
    virtual void have(int, int, int) { }
    virtual void linkOwner(int, int) { }
    virtual void unlinkOwner(int) { }
    virtual bool isSyncOwnerStatus() { return false; }
    virtual void setSyncOwnerStatus(bool) { }
    virtual void updateLogAttackInfo() { }
    virtual ~soArticleNull() { }
};

extern soArticleNull g_soArticleNull;

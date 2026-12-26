#pragma once

#include <so/status/so_status_uniq_process.h>
#include <types.h>

class soModuleAccesser;

// HYPOTHESIS: the victory pose process; a fighter's result model can come with an extra article (the cape / wings / pack
// that stays on the winner), which is generated on entry and removed again on exit.
class ftStatusUniqProcessWin : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessWin() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind);
    virtual void execStatus(soModuleAccesser* moduleAccesser);

    void generateArticleWin(soModuleAccesser* moduleAccesser, int articleId, int index);
    void removeArticleWin(soModuleAccesser* moduleAccesser, int articleId);
};

extern ftStatusUniqProcessWin g_ftStatusUniqProcessWin;

#pragma once

#include <so/situation/so_situation_module_impl.h>

inline soSituationModule::~soSituationModule() { }

class soSituationModuleNull : public soSituationModule {
public:
    soSituationModuleNull() { }
    virtual ~soSituationModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual SituationKind getKind() { return Situation_Outfield; }
    virtual SituationKind getPrevKind() { return Situation_Outfield; }
    virtual bool isSituationChanged() { return false; }
    virtual void setKind(SituationKind kind, bool) { }
    virtual void setKeepAir(bool) { }
    virtual void update() { }
};

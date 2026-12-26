#pragma once

#include <so/team/so_team_module.h>
#include <so/team/so_team.h>

class soTeamNull : public soTeam {
public:
    soTeamNull() : soTeam(true) { }
    virtual ~soTeamNull() { }
    virtual int getNo() const { return -1; }
    virtual void setNo(int) { }
    virtual int getIndirectNo() const { return -1; }
    virtual void setIndirectNo(int) { }
    virtual int get2nd() const { return -1; }
    virtual void set2nd(int) { }
    virtual void reset() { }
};
extern soTeamNull g_soTeamNull;

inline soTeamModule::~soTeamModule() { }

class soTeamModuleNull : public soTeamModule {
public:
    soTeamModuleNull() : soTeamModule(true) { }
    virtual ~soTeamModuleNull() { }
    virtual soTeam* getTeam() { return &g_soTeamNull; }
    virtual void setTeam(s32 team, bool notify) { }
    virtual soTeam* getHitTeam() { return &g_soTeamNull; }
    virtual soTeam* getIndirectTeam() { return &g_soTeamNull; }
    virtual void setHitTeam(s32 team) { }
    virtual void setTeamOwnerId(s32 taskId) { }
    virtual s32 getTeamOwnerId() { return -1; }
    virtual void set2nd(s32) { }
    virtual void setHit2nd(s32) { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void reset() { }
    virtual void setEnableOwnerEvent(bool) { }
};

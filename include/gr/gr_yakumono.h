#pragma once

// Local shadow: adds grYakumono::setYakumono (sora_melee fn_27_264D9C), which stores the gimmick's Yakumono.

#include <StaticAssert.h>
#include <gr/gr_gimmick.h>
#ifdef GR_UNIT_CLASS_FIRST
// BYTES: only the attack record types, the array templates and their interfaces come after the stage class (opt-in)
#include <so/collision/so_collision_attack_data.h>
#include <so/collision/so_collision_log.h>
#include <so/damage/so_damage_attacker_info.h>
class soDamage;
template <class T>
class soSet;
#else
#include <so/collision/so_collision_attack_part.h>
#include <so/collision/so_collision_log.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_attacker_info.h>
#endif
#ifdef GR_UNIT_CLASS_FIRST
class Yakumono;
struct soGimmickEventArgs;
struct ykAreaData;
struct soAreaData;
#else
#include <yk/yakumono.h>
#endif

class grYakumono : public grGimmick {

protected:
    Yakumono* m_yakumono;

public:
    grYakumono(const char* taskName);
    virtual void processUpdate();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void setValid(u32 unk1);
    virtual void setValidAttachedEffect(u32 unk1);
    virtual void preExit();
    virtual void setTransparency(u32 unk1, u32 unk2);
    virtual ~grYakumono();

    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    virtual void onInflict(const soCollisionLog* collisionLog, u32 unk2, float power);
    virtual void onInflictEach(soCollisionLog* collisionLog, float power);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    virtual bool enableYakumono(u32 unk1);
    virtual bool disableYakumono(u32 unk1, u32 unk2);
    virtual bool enableHit(u32 unk1, u32 unk2);
    virtual bool disableHit(u32 unk1, u32 unk2);
    virtual bool disableAttack(u32 unk1);
    virtual bool enableArea();
    virtual bool disableArea();
    virtual bool setSleepArea(bool unk1);
    virtual bool setTeamYakumonoOwnerId(u32 teamOwnerId);
    virtual bool setTeamYakumono(u32 teamId, u32 teamOwnerId);
    virtual bool getTeamYakumono(int* team);
#ifdef GR_YAKUMONO_UNIT
    virtual void setOffsetAttack(Vec3f* offsetPos, int index);
#else
    virtual bool setOffsetAttack(Vec3f* offsetPos, int index);
#endif
    virtual void setAreaGimmick(soAreaData* areaData, soSet<soAreaData>* areaInit, ykAreaData* data, bool unk4);
    virtual void setAttackGimmick(int index, int groupIndex, u32 nodeIndex, AttackData* grAttackData,
                                  AttackDetails* grAttackDetails);
    virtual void setSoCollisionAttackData(soCollisionAttackData* attackData, AttackData* grAttackData,
                                          AttackDetails* grAttackDetails);
    virtual void setAttackGimmickDetails(soCollisionAttackData* attackData, float size, float tripRate,
                                         float hitstopMultiplier, float sdiMultiplier, int power, Vec3f* offsetPos,
                                         int vector, int reactionEffect, int reactionFix, int reactionAdd,
                                         u32 nodeIndex, soCollision::CategoryMask collisionCategoryMask, soCollision::SituationMask collisionSituationMask,
                                         bool unk1, soCollision::PartMask collisionPartMask, soCollisionAttackData::Attribute attribute,
                                         soCollisionAttackData::SoundLevel soundLevel, soCollisionAttackData::SoundAttribute soundAttr,
                                         bool isClankable, bool unk2, bool unk3, bool isShieldable, bool isReflectable,
                                         bool isAbsorbable, u32 addedShieldDamage, u32 detectionRate, bool unk5, bool ignoreInvincibility,
                                         bool ignoreIntangibility, soCollisionAttackData::LrCheck lrCheck,
                                         bool unk6, bool unk7, bool disableHitstop, bool disableHitGfx,
                                         bool disableFlinch, soCollisionAttackData::Region region, bool isShapeCapsule);
    virtual bool isEnableAttackPersonAttacked(u32 unk1, u32 unk2, u32 unk3);
    virtual bool isEnableAttackAttribute(u32 unk1, u32 unk2);

    void clearAttackerInfo();
    s8 getPlayerNumber(int* unk1); // returns the sign-extended player number (-1 when the task is no fighter)
    int getPlayerNumber(grCollStatus* collStatus);
    bool isSubFighter(int* unk1);
    void setAreaShape(int unk1, float* unk2, float* unk3);
    void setAttackSize(int index, float size);
    void setAttackTargetCategory(int index, soCollision::CategoryMask categoryMask);
    void setSleepAttack(bool isSleep);
    void setSleepHit(bool isSleep);
    void setSituationODD();
    void setYakumono(Yakumono* yakumono);
    Yakumono* getYakumono() const { return m_yakumono; }
};
static_assert(sizeof(grYakumono) == 0x150, "Class is wrong size!");
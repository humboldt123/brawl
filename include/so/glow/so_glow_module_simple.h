#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
struct soCollisionAttackData;

// The initial slots are verified against the Simple vtable and its callers.
// The remaining glow API is intentionally undeclared until its argument types
// are recovered; this declaration is used for construction and base teardown.
class soGlowModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soGlowModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soGlowModule() { }
#ifdef SO_NULL_UNIT
    // The whole interface, from the vtable of soGlowModuleNull.
    virtual void activate() = 0;                                         // 0x10
    virtual void setup() = 0;                                            // 0x14
    virtual s32 getGlowAttack() = 0;                                     // 0x18
    virtual void setGlowAttack(s32 attack) = 0;                          // 0x1C
    virtual bool isGlow() = 0;                                           // 0x20
    virtual s32 getGlowDefense() = 0;                                    // 0x24
    virtual void setGlowDefense(s32 defense) = 0;                        // 0x28
    virtual void setGlowPower(float, float, float) = 0;                  // 0x2C
    virtual float getGlowPowerEff() = 0;                                 // 0x30
    virtual float getGlowPowerMin() = 0;                                 // 0x34
    virtual float getGlowPowerMax() = 0;                                 // 0x38
    virtual void setGlowAttackMax(int) = 0;                              // 0x3C
    virtual int getGlowAttackMax() = 0;                                  // 0x40
    virtual void setGlowAttackAttr(int) = 0;                             // 0x44
    virtual void setGlowAttackRegion(int) = 0;                           // 0x48
    virtual void clearGlowAttackStatus() = 0;                            // 0x4C
    virtual void setGlowAttackStatus(int) = 0;                           // 0x50
    virtual void addGlowAttackStatus(int) = 0;                           // 0x54
    virtual int getGlowAttackAdd(soCollisionAttackData*) = 0;            // 0x58
    virtual s32 getGlowAttack(soCollisionAttackData*) = 0;               // 0x5C
    virtual void setWeaponGlowAttack(int) = 0;                           // 0x60
    virtual int getWeaponGlowAttack() = 0;                               // 0x64
    virtual void setWeaponGlowAttackStatus(int) = 0;                     // 0x68
    virtual s32 getGlowDefense(int) = 0;                                 // 0x6C
    virtual float getPower(float power, soCollisionAttackData*, int) = 0; // 0x70
    virtual void setGlowDefenseAttr(int) = 0;                            // 0x74
    virtual float getPower(float power, soCollisionAttackData*, soGlowModule*) = 0; // 0x78
    virtual void setRefLinkNo(s32) = 0;                                  // 0x7C
    virtual void dbgReport() = 0;                                        // 0x80
#elif defined(SO_GLOW_MODULE_ATTACK_API)
    // Slots from the soGlowModuleSimple vtable (sora_melee lbl_27_data_17C58).
    virtual void clear();               // 0x10: refLinkNo = -1, glowAttack = 0, isGlow = false (HYPOTHESIS name)
    virtual void update();              // 0x14: empty in the simple module (HYPOTHESIS name)
    virtual s32 getGlowAttack();        // 0x18: returns the glow attack (HYPOTHESIS name)
    virtual void setGlowAttack(s32 attack); // 0x1C: stores the attack and sets the glow flag
    virtual bool isGlow();              // 0x20: the local glow flag, or the linked parent's (HYPOTHESIS name)
#ifdef WN_EM_SIMPLE_GLOW_API
    // Opt-in (the enemy weapon unit): the rest of the glow slots, in vtable order. HYPOTHESIS: names; the weapon's
    // setupGlowModule prints them as def and eff,min,max.
    virtual s32 getGlowDefense();                        // 0x24
    virtual void setGlowDefense(s32 defense);            // 0x28
    virtual void setGlowEffect(float eff, float min, float max); // 0x2C
#endif
#ifdef SO_GLOW_MODULE_POWER_API
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3c();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4c();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5c();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6c();
    virtual float modifyPower(float power, soCollisionAttackData* attackData, void* attackerGlowModule); // 0x70
#endif
#endif
};

class soGlowModuleSimple : public soGlowModule {
    soModuleAccesser* m_moduleAccesser; // +0x8
    // HYPOTHESIS: original field spelling. The reference selects a parent link;
    // -1 uses the local attack value and glow flag instead of forwarding them.
    s32 m_refLinkNo;                   // +0xC
    s32 m_glowAttack;                  // +0x10: reset to 12
    bool m_isGlow;                     // +0x14: set by setGlowAttack
#if !defined(WN_MARIO_FIREBALL_UNIT) && !defined(YK_YAKUMONO_PARTS) && !defined(IT_ITEM_OBSERVER_CTORS)
    u32 unk18;                        // preserved extent of the article module
#endif
public:
    soGlowModuleSimple(soModuleAccesser* acc);
    virtual ~soGlowModuleSimple();
};
static_assert(sizeof(soGlowModule) == 0x8, "Glow module base size");
#if defined(WN_MARIO_FIREBALL_UNIT) || defined(YK_YAKUMONO_PARTS) || defined(IT_ITEM_OBSERVER_CTORS)
static_assert(sizeof(soGlowModuleSimple) == 0x18, "Simple glow module size");
#else
static_assert(sizeof(soGlowModuleSimple) == 0x1C, "Simple glow module size");
#endif

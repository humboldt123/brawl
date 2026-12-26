#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#include <types.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <if/if_minigame_coin_shooter.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <snd/snd_system.h>
#include <havok/hkBase.h>
#include <havok/hkMemory.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkEntity.h>
#include <ph/ph_world.h>
#include <ph/ph_actor.h>

class csElementInterface {
public:
    virtual ~csElementInterface() { }
};

class csElement : public csElementInterface {
public:
    u8 m_isActive; // 0x04

    csElement();
    csElement(int group);
    virtual ~csElement();
    virtual void beginOperation() = 0;
    virtual void afterOperation() = 0;
    virtual void debugDraw() = 0;
};

struct phShape {
    hkEntity* m_entity; // 0x00
};

class csArticle : public csElement, public phActor {
public:
    virtual ~csArticle();
};

class csEnemy {
public:
    u8 m_unk00[0x44];
    s32 m_state; // 0x44
    u8 m_unk48[0x8];
    s32 m_kind;  // 0x50
};

// HYPOTHESIS: what the members are for follows from their use in this file and in cs_figure.cpp.
class csCoinshooter {
public:
    u8 m_unk00[0x46];
    u8 m_isSoundReady;          // 0x46 the sound group is loaded
    u8 m_unk47[0x60 - 0x47];
    s32 m_padNo;                // 0x60
    u8 m_unk64[4];
    u32 m_coinCount;            // 0x68
    u8 m_unk6C[0x124 - 0x6C];
    s32 m_bonusPoint;           // 0x124
    u8 m_unk128[0x13C - 0x128];
    s32 m_groupBonusKind1;      // 0x13C the points for a group of enemies of each kind
    s32 m_groupBonusKind0;      // 0x140
    s32 m_groupBonusKind2;      // 0x144
    s32 m_groupBonusKind3;      // 0x148
    u8 m_unk14C[0x17C - 0x14C];
    u8 m_nothingRate;           // 0x17C the chances of the prizes for a group
    u8 m_sealRate;              // 0x17D
    u8 m_coin10Rate;            // 0x17E
    u8 m_coin20Rate;            // 0x17F
    u8 m_coin50Rate;            // 0x180
    u8 m_figureChanceRate;      // 0x181
    u8 m_figureChance;          // 0x182
    u8 m_unk183[0x188 - 0x183];
    float m_newFigureChance;    // 0x188 percent (setNewFigure of csFigure reads it)
    u8 m_unk18C[0x364 - 0x18C];
    Vec3f m_lastEnemyPos;       // 0x364 where the last enemy of the group died
    u8 m_unk370[0x4DC - 0x370];
    hkArray<csEnemy*> m_enemies; // 0x4DC
};

class csPathArticle {
public:
    static void checkBonusFire(const Vec3f* pos, bool hit);
};

// gmLotSeal and gmAddSeal of the main module.
extern "C" u16 fn_80051844(int kind);
extern "C" void fn_80052AC0(u16 id, int num);

extern csCoinshooter* lbl_20_bss_8;

class csWorld : public csElement, public phWorld {
public:
    u32 m_unk10; // 0x10
    u32 m_unk14; // 0x14
    u8 m_unk18;  // 0x18
    u32 m_unk1C; // 0x1C
    u32 m_unk20; // 0x20
    s32 m_sealTimer; // 0x24 HYPOTHESIS: frames until the seal of the bonus is counted
    s32 m_coinTimer; // 0x28 HYPOTHESIS: frames until the coins of the bonus are counted
    u32 m_bonusCoins; // 0x2C

    virtual ~csWorld();
    void createPhysicsWorld(const hkWorldCinfo& cinfo);
    void addArticle(csArticle* article);
    virtual void beginOperation();
    virtual void afterOperation();
    void enemyGroupBonus();
    static int getEnemyKillCount();
    virtual void debugDraw();
};

csWorld::~csWorld() {
    m_hkWorld->removeReference();
    m_hkWorld = NULL;
}

struct csHkWorld : hkWorld {
    csHkWorld(const hkWorldCinfo& cinfo, unsigned int version = 0x00009C40);
};

void csWorld::createPhysicsWorld(const hkWorldCinfo& cinfo) {
    m_hkWorld = new csHkWorld(cinfo);
}

void csWorld::addArticle(csArticle* article) {
    for (int i = 0; i < article->m_count; i++) {
        m_hkWorld->addEntity(article->m_entries[i].m_shape->m_entity, 1);
    }
}

void csWorld::afterOperation() {
}

// The whole group of enemies is gone: adds its bonus points and draws a prize (nothing, a seal, coins or a better chance
// of a new trophy).
void csWorld::enemyGroupBonus() {
    csCoinshooter* shooter = lbl_20_bss_8;
    Vec3f pos = shooter->m_lastEnemyPos;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    switch (enemies[0]->m_kind) {
        case 0:
            shooter->m_bonusPoint += shooter->m_groupBonusKind0;
            break;
        case 1:
            shooter->m_bonusPoint += shooter->m_groupBonusKind1;
            break;
        case 2:
            shooter->m_bonusPoint += shooter->m_groupBonusKind2;
            break;
        case 3:
            shooter->m_bonusPoint += shooter->m_groupBonusKind3;
            break;
    }
    csPathArticle::checkBonusFire(&Vec3f(pos), false);
    int r = randi(shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate
        + shooter->m_coin50Rate + shooter->m_figureChanceRate);
    if (r >= shooter->m_nothingRate) {
        if (r < shooter->m_nothingRate + shooter->m_sealRate) {
            if (shooter->m_isSoundReady != 0) {
                g_sndSystem->playSE((SndID)0x1EC8, -1, 0, 0, -1);
            }
            int pad = shooter->m_padNo;
            if (g_GameGlobal->getRumbleSetting(pad)) {
                g_gfPadSystem->startMotor(pad, 5);
            }
            m_sealTimer = 30;
            IfCoinShooterLabel label;
            u32 seal = fn_80051844(2);
            label.create(IfCoinShooterLabel::Type_5, 1, seal);
            label.setPos(&pos);
            fn_80052AC0(seal, 1);
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate) {
            int coins = 10;
            if (shooter->m_coinCount + 10 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate) {
            int coins = 20;
            if (shooter->m_coinCount + 20 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate
                + shooter->m_coin50Rate) {
            int coins = 50;
            if (shooter->m_coinCount + 50 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else {
            shooter->m_newFigureChance = shooter->m_figureChance;
        }
    }
}

// How many enemies of the group are dying (state 3) now.
int csWorld::getEnemyKillCount() {
    csCoinshooter* shooter = lbl_20_bss_8;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    int num = shooter->m_enemies.getSize();
    int count = 0;
    if (num != 0) {
        for (int i = 0; i < num; i++) {
            if (enemies[i]->m_state != 4 && enemies[i]->m_state == 3) {
                count++;
            }
        }
    }
    return count;
}

void csWorld::debugDraw() {
}

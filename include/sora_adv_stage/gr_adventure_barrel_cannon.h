#pragma once

#include <StaticAssert.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_yakumono.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <types.h>

// HYPOTHESIS: one rider slot of the barrel cannon (four of them from 0x174, indexed by onGimmickEvent).
struct grAdventureBarrelCannonRider {
    u8 m_isActive; // 0x0
    u8 m_state;    // 0x1
    s8 m_player;   // 0x2
    int m_sendID;  // 0x4
    float m_frame; // 0x8
};

// HYPOTHESIS: the records behind the pointers at 0x154 and 0x158, only the fields processFixPosition uses.
struct grAdventureBarrelCannonShootParam {
    u8 _0[0x140];
    float m_shootSpeed;       // 0x140
    float m_shootTimerSpeed;  // 0x144
    float m_shootAngleOffset; // 0x148
    float m_shootFallSpeed;   // 0x14C
};

struct grAdventureBarrelCannonPathParam {
    u8 _0[0x140];
    float m_pathSpeed; // 0x140
};

// HYPOTHESIS: the adventure barrel cannon (sora_adv_stage gr_adventure_barrel_cannon.o); only the members its constructor sets
// are listed.
class grAdventureBarrelCannon : public grYakumono {
protected:
    union {
        u8 unk150[0xC];  // 0x150
        struct {
            u8 unk0[0x38];
            float unk38;
            float unk3C;
            u8 unk40[0x78];
            u32 unkB8;
            float unkBC;
            float unkC0;
            float unkC4;
            u8 _C8[2];
            u8 unkCA;
            u8 unkCB;
            u8 _CC[2];
            u16 unkCE;
            u8 _D0[8];
            stTriggerData unkD8;
            stTriggerData unkDC;
            stTriggerData unkE0;
        }* unk150Data;
        struct {
            void* _150;
            grAdventureBarrelCannonShootParam* m_shootParam; // 0x154
            grAdventureBarrelCannonPathParam* m_pathParam;   // 0x158
        };
    };
    union {
        u32 unk15C;      // 0x15C
        grGimmickMotionPath* m_barrelMotionPath;
    };
    u32 unk160;      // 0x160
    union {
        struct {
            u8 unk164;       // 0x164, HYPOTHESIS: the cannon kind that create stores
            u8 unk165[7];    // 0x165
        };
        struct {
            u8 unk164Pad[4];
            float unk168;
        };
    };
    u8 unk16C;       // 0x16C
    u8 unk16D;       // 0x16D
    u8 unk16E;       // 0x16E
    float unk170;    // 0x170
    union {
        struct {
            u8 unk174;       // 0x174
            u8 unk175;       // 0x175
            int unk178;      // 0x178
            float unk17C;    // 0x17C
            u8 unk180;       // 0x180
            u8 unk181;       // 0x181
            int unk184;      // 0x184
            float unk188;    // 0x188
            u8 unk18C;       // 0x18C
            u8 unk18D;       // 0x18D
            int unk190;      // 0x190
            float unk194;    // 0x194
            u8 unk198;       // 0x198
            u8 unk199;       // 0x199
            int unk19C;      // 0x19C
            float unk1A0;    // 0x1A0
        };
        grAdventureBarrelCannonRider m_riders[4]; // 0x174
    };
    u8 unk1A4;       // 0x1A4
    float unk1A8;    // 0x1A8
    int unk1AC;      // 0x1AC
    int unk1B0;      // 0x1B0
    union {
        u8 unk1B4[0x2C]; // 0x1B4
        float unk1B4Float;
    };
    u32 unk1E0;      // 0x1E0
    u32 unk1E4;      // 0x1E4
    u32 unk1E8;      // 0x1E8

public:
    grAdventureBarrelCannon(const char* taskName);
    virtual ~grAdventureBarrelCannon();
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    virtual void updateMove(float deltaFrame);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    void eraseSendID(int sendID, int player);
    static grAdventureBarrelCannon* create(s16 mdlIndex, u8 kind, const char* taskName);
};
static_assert(sizeof(grAdventureBarrelCannon) == 0x1EC, "Class is wrong size!");

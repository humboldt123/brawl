#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator_info.h>
#include <types.h>

// The info operator of the Wi-Fi practice room (the class of st_operator_info_wifi_practice.cpp, for the scenes that make one).
class stOperatorInfoWifiPractice : public stOperatorInfo {
public:
    char _11b;
    s32 m_11c[4];             // 0x11C HYPOTHESIS: four words cleared by the constructor
    struct Entry {
        u32 m_a;
        u32 m_b;
    } m_12c[4];               // 0x12C HYPOTHESIS: four (id, value) pairs, the id read from lbl_27_data_536E8
    bool m_isError;           // 0x14C
    bool m_isEnd;             // 0x14D HYPOTHESIS: getEndType answers 3 when set
    u8 m_endType;             // 0x14E
    bool m_isEnableOperation; // 0x14F
    bool m_isStopRequest;     // 0x150
    u8 m_151;                 // 0x151
    u32 m_errorLevel;         // 0x154
    u32 m_158;                // 0x158
    u32 m_15c;                // 0x15C HYPOTHESIS: set from the game mode
    bool m_160;               // 0x160
    bool m_161;               // 0x161
    bool m_162;               // 0x162
    u32 m_164;                // 0x164
    s32 m_playerAreaNum;      // 0x168 HYPOTHESIS: the number of player areas walked by startOperator
    s32 m_16c;                // 0x16C
    s32 m_170;                // 0x170
    s32 m_174;                // 0x174
    s32 m_178;                // 0x178
    char _17c[8];

    stOperatorInfoWifiPractice();

    virtual void processBegin();
    virtual ~stOperatorInfoWifiPractice();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual bool isError();
};
static_assert(sizeof(stOperatorInfoWifiPractice) == 0x184, "Class is wrong size!");

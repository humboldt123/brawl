#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator_info.h>
#include <types.h>

// The Wi-Fi melee info operator (the class of st_operator_info_wifi_melee.cpp, for the scenes that make one).
class stOperatorInfoWifiMelee : public stOperatorInfo {
public:
    bool m_isEnableOperation; // 0x11B
    bool m_isStopRequest;     // 0x11C
    bool m_isError;           // 0x11D
    bool m_isEnd;             // 0x11E HYPOTHESIS: getEndType answers 3 when set
    u8 m_endType;             // 0x11F
    u32 m_errorLevel;         // 0x120
    bool m_124;               // 0x124
    bool m_125;               // 0x125 HYPOTHESIS: set for the modes where the machine announces it is ready
    bool m_126;               // 0x126 HYPOTHESIS: set when the match has no time limit
    u32 m_128;                // 0x128 HYPOTHESIS: processBegin's outer step state (a data word and a step number)
    u32 m_12c;                // 0x12C
    u32 m_130;                // 0x130 HYPOTHESIS: processBegin's inner step state
    u32 m_134;                // 0x134

    stOperatorInfoWifiMelee(bool m125);
    virtual void processBegin();
    virtual ~stOperatorInfoWifiMelee();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual bool isError();

    bool checkNetworkError();
};
static_assert(sizeof(stOperatorInfoWifiMelee) == 0x138, "Class is wrong size!");

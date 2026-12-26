#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator_info.h>
#include <types.h>

// The training mode info operator (the class of st_operator_info_training.cpp, for the scenes that make one).
class stOperatorInfoTraining : public stOperatorInfo {
public:
    bool m_isEnableOperation; // 0x11B
    bool m_isStopRequest;     // 0x11C
    bool m_isEnd;             // 0x11D HYPOTHESIS: getEndType answers 3 when set
    char _11e[0xA];
    bool m_128;               // 0x128
    char _129[0xF];
    s32 m_138;                // 0x138
    u8 m_13c;                 // 0x13C
    u32 m_140;                // 0x140
    u32 m_144;                // 0x144

    stOperatorInfoTraining();
    virtual void processBegin();
    virtual ~stOperatorInfoTraining();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
};
static_assert(sizeof(stOperatorInfoTraining) == 0x148, "Class is wrong size!");

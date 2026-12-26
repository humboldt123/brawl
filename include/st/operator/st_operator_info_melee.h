#pragma once

#include <st/operator/st_operator_info.h>
#include <types.h>

// The state of a coroutine of processBegin (see stNewporkSeq in st_newpork.h): m_line is the number of the source line to
// resume at, m_tag is a marker that is stored with it (0 start, 1 running, 2 finished).
struct stOperatorInfoMeleeSeq {
    int m_tag;
    int m_line;

    stOperatorInfoMeleeSeq(const int& tag = 0, int line = 0) : m_tag(tag), m_line(line) { }
};

class stOperatorInfoMelee : public stOperatorInfo {
public:
    bool m_isEnableOperation : 1;
    bool m_isStopRequest : 1;
    bool m_11b_5 : 1;
    bool m_11b_4 : 1;
    bool m_11b_3 : 1;
    bool m_11b_2 : 1;
    bool m_11b_1 : 1;
    bool m_11b_0 : 1;
    bool m_11c_7 : 1;
    int m_120; // 0x120, HYPOTHESIS: the pause trigger (first output of fn_80110310)
    int m_124; // 0x124, HYPOTHESIS: the player who paused (second output of fn_80110310); -1 nobody, -2 not allowed
    int m_128; // 0x128
    int m_12c; // 0x12C, a frame countdown
    char _130[8];
    s8 m_138; // 0x138, HYPOTHESIS: the handle of the screen fill (-1: none)
    stOperatorInfoMeleeSeq m_seq;       // 0x13C: the match
    stOperatorInfoMeleeSeq m_seqPaused; // 0x144: while the game is paused
    stOperatorInfoMeleeSeq m_seqMelee;  // 0x14C: while the game is running

    stOperatorInfoMelee();
    virtual void processBegin();
    virtual ~stOperatorInfoMelee();
    virtual void startOperator();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual void stopOperatorRequest();
};

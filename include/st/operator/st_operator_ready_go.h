#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator.h>
#include <mt/mt_vector.h>
#include <st/loader/st_loader_player.h>
#include <st/se_util.h>
#include <types.h>

class stOperatorBgm;

class stOperatorReadyGo : public stOperator {
public:
    float unk48;
    float unk4C;
    float unk50;
    u8 unk54_b7 : 1;
    bool unk54_b6 : 1;
    u8 unk54_b5 : 1;
    u8 unk54_b4 : 1;
    u8 : 4;
    stLoaderPlayer* m_loaders[7]; // 0x58
#ifdef SC_MELEE_FULL
    stOperatorBgm* m_operatorBgm; // 0x74
#else
    u32 unk74;
#endif
    StSeUtil::SeSeqInstance<2, 5> m_seSeq;

    stOperatorReadyGo(bool flag);
    virtual void processBegin();
    virtual ~stOperatorReadyGo();
    virtual bool isEnd();
    virtual void startOperator();
};
static_assert(sizeof(stOperatorReadyGo) == 0x100, "Class is wrong size!");

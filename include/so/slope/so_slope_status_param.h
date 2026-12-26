#pragma once

#include <StaticAssert.h>
#include <types.h>

class soSlopeStatusParam {
public:
    typedef u32 StatusMask;
    static const StatusMask STATUS_MASK_NONE = 0;
    static const StatusMask STATUS_MASK_TOP = 1 << 0;
    static const StatusMask STATUS_MASK_L = 1 << 1;
    static const StatusMask STATUS_MASK_R = 1 << 2;
    static const StatusMask STATUS_MASK_PART = 1 << 3;
    static const StatusMask STATUS_MASK_LR = STATUS_MASK_L | STATUS_MASK_R;
    static const StatusMask STATUS_MASK_TPART = STATUS_MASK_TOP | STATUS_MASK_PART;

    union Status {
        u32 m_mask;
        struct {
            u32 : 28;
            bool m_part : 1;
            bool m_r : 1;
            bool m_l : 1;
            bool m_top : 1;
        };
        inline Status() {}
        inline Status(StatusMask mask) : m_mask(mask) {}
    } m_status;
    int m_0x4;
    bool m_0x8;
#ifdef SO_SLOPE_CTOR
    soSlopeStatusParam() { }
    soSlopeStatusParam(StatusMask mask, int frameNum, bool isLineChange) : m_status(mask), m_0x4(frameNum), m_0x8(isLineChange) { }
#endif
    ~soSlopeStatusParam() { }
};
static_assert(0xC == sizeof(soSlopeStatusParam), "Class is wrong size!");

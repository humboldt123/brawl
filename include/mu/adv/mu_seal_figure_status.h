#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#ifdef MU_ADV_SEAL_IMPL
#include <mu/adv/mu_adv_seal_tex_mgr.h>
#endif
#include <types.h>

// The stickers pasted on a trophy stand and the strongest bonus they give per bonus kind.
class muSealFigureStatus {
public:
    // HYPOTHESIS: the sticker parameter record; only the bonus kind and value are read here.
    struct Seal {
#ifdef MU_ADV_SEAL_IMPL
        // The sticker menu reads more of the record (0x64 bytes each in the sticker list data).
        union {
            u32 m_id;                    // 0x0
            muAdvSealTexMgr::Key m_key;  // 0x0
        };
        u32 m_nameLine;     // 0xC the line of the name in the message data
        char _10[0x28 - 0x10];
        u8 m_isReusable;       // 0x28 HYPOTHESIS: not 0 for a sticker that can be taken off a stand of the save data again
        char _29[3];
        int m_effKind;      // 0x2C the line of the bonus text in the message data
        float m_effValue;   // 0x30
        float m_effMin;     // 0x34 HYPOTHESIS: the bonus has no number below 0.5
        char _38[0x50 - 0x38];
        s16 m_centerX;      // 0x50 HYPOTHESIS: the distance from the left side to the middle, in tenths
        s16 m_centerY;      // 0x52 HYPOTHESIS: the distance from the bottom to the middle
        s16 m_width;        // 0x54 in tenths
        s16 m_height;       // 0x56
        char _58[0x5C - 0x58];
        int m_numPoints;    // 0x5C the outline of the sticker, for the overlap test
        Vec2f* m_points;    // 0x60
#else
        u32 m_id;           // 0x0 HYPOTHESIS
        char _4[0x2C - 0x4];
        int m_effKind;      // 0x2C
        float m_effValue;   // 0x30
#endif
    };
    struct Entry {
        Vec2f m_pos;        // 0x0
        Seal* m_seal;       // 0x8
    };

    s32 m_num;              // 0x0
    Entry m_entries[64];    // 0x4
    float m_eff[96];        // 0x304

    void clearEff() {
        for (int i = 0; i < 96; i++) {
            m_eff[i] = 0.0f;
        }
    }
    Entry* getNth(int n) {
        if (m_num > 0) {
            int i = 0;
            Entry* entry = m_entries;
            for (; i < 64; i++, entry++) {
                if (entry->m_seal != NULL) {
                    if (n <= 0) {
                        return entry;
                    }
                    n--;
                }
            }
        }
        return NULL;
    }
    void applyEffInline(const Seal* seal) {
        if (m_eff[seal->m_effKind] < seal->m_effValue) {
            m_eff[seal->m_effKind] = seal->m_effValue;
        }
    }

    void init();
    int add(Seal* seal, const Vec2f& pos);
    Seal* del(int index);
    Entry* enumSeal(int n);
    virtual void calcEff();
    void applyEff(const Seal* seal);
};
static_assert(sizeof(muSealFigureStatus) == 0x488, "Class is wrong size!");

// The figure stand being edited: the stickers plus a per-slot state byte.
class muSealFigureWork : public muSealFigureStatus {
public:
    u8 m_slotFlags[64];     // 0x488 0x80: the sticker is lifted and gives no bonus
#ifdef MU_ADV_SEAL_IMPL
    // The sticker menu keeps an array of whole stands (0x70C bytes each).
    float m_savedEff[96];   // 0x4C8 the bonuses when the menu was opened
    s8 m_orderX[64];        // 0x648 the slots from left to right
    s8 m_orderY[64];        // 0x688 the slots from top to bottom
    s8 m_drawOrder[64];     // 0x6C8 the slots from back to front, -1 none
    int m_chara;            // 0x708 fighter kind + 1

    void make_order();      // sorts the slots (m_orderX, m_orderY)
#endif

    // BYTES: fn_27_2CFE48 calls it, the automatic inlining would expand it there.
    virtual void calcEff() __attribute__((never_inline));
};
#ifdef MU_ADV_SEAL_IMPL
static_assert(sizeof(muSealFigureWork) == 0x70C, "Class is wrong size!");
#else
static_assert(sizeof(muSealFigureWork) == 0x4C8, "Class is wrong size!");
#endif

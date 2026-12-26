#define SQ_ADVENTURE_IMPL
#include <types.h>

extern "C" int fprintf(void* file, const char* format, ...);
extern "C" void abort();
extern "C" char __files[];

// The library's bitset, as in include/sibling/MSL_C++/include/bitset (that copy needs headers this unit cannot reach).
namespace std {
    template <class OutputIt, class Size, class T>
    inline OutputIt fill_n(OutputIt first, Size count, const T& value) {
        for (; count > 0; count--, first++) {
            *first = value;
        }
        return first;
    }

    inline void __msl_error(const char* message) {
        fprintf(__files + 0xA0, message);
        abort();
    }

    template <size_t N>
    class __bitset_base {
    public:
        void set(size_t pos, bool val) {
            size_t i = pos / (sizeof(size_t) * 8);
            size_t mask = 1 << (pos % (sizeof(size_t) * 8));
            if (val) {
                data[i] |= mask;
            } else {
                data[i] &= ~mask;
            }
        }
        void reset() { fill_n(data, N, 0); }
        void reset(size_t pos) {
            size_t i = pos / (sizeof(size_t) * 8);
            data[i] &= ~(1 << ((int)pos & (sizeof(size_t) * 8 - 1)));
        }
        bool test(size_t pos) const {
            size_t i = pos / (sizeof(size_t) * 8);
            size_t mask = 1 << (pos % (sizeof(size_t) * 8));
            return data[i] & mask;
        }
        bool any() const {
            for (int i = 0; i < N; i++) {
                if (data[i] != 0) {
                    return true;
                }
            }
            return false;
        }

    private:
        size_t data[N];
    };

    template <>
    class __bitset_base<1> {
    public:
        void set(size_t pos, bool val) {
            size_t mask = 1UL << pos;
            if (val) {
                data |= mask;
            } else {
                data &= ~mask;
            }
        }
        void reset() { data = 0; }
        void reset(size_t pos) { data &= ~(1UL << pos); }
        bool test(size_t pos) const { return data & (1UL << pos); }
        bool any() const { return data != 0; }

    private:
        size_t data;
    };

    template <size_t N>
    class bitset : private __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> {
    public:
        typedef __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> base;

        class reference {
            friend class bitset;

        public:
            reference& operator=(bool val) {
                ptr->set(index, val);
                return *this;
            }
            operator bool() const { return ptr->test(index); }

        private:
            reference(bitset* p, size_t i) : ptr(p), index(i) { }

            bitset* ptr;
            size_t index;
        };

        reference operator[](size_t pos) { return reference(this, pos); }

        bitset<N>& set(size_t pos, bool val = true) {
            if (pos >= N) {
                __msl_error("index out of range of bitset::set");
            }
            base::set(pos, val);
            return *this;
        }
        bitset<N>& reset() {
            base::reset();
            return *this;
        }
        bitset<N>& reset(size_t pos) {
            if (pos >= N) {
                __msl_error("index out of range of bitset::reset");
            }
            base::reset(pos);
            return *this;
        }
        bool test(size_t pos) const {
            if (pos >= N) {
                __msl_error("index out of range of bitset::test");
            }
            return base::test(pos);
        }
        bool any() const { return base::any(); }
        size_t size() const { return N; }
    };
}

#include <ad/ad_keep_manager.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <mu/mu_adv_selchr_c.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_bgm.h>
#include <sr/sr_common.h>
// The run-time type information follows the order of the classes (last one first).
#include <sc/sc_adv_visual.h>
#include <sq/sq_adventure.h>
#include <sc/sc_adv_map.h>
#include <sc/sc_adv_name.h>
#include <sc/sc_adv_result.h>
#include <sc/sc_adv_gameover.h>

sqAdventure* sqAdventure::create() {
    return new (Heaps::GlobalMode) sqAdventure("sqAdventure");
}

void srReportLessRelease(const char* format, ...) {
}

void srReportLessMastar(const char* format, ...) {
}

// HYPOTHESIS: the figure of each fighter (0x23 for one that has none).
static const u8 lbl_1_rodata_D70[] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0D,
    0x0E, 0x0E, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x19, 0x19,
    0x19, 0x19, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,
};

// HYPOTHESIS: a movie of the adventure and the figures of its visual scene.
static const struct {
    u8 m_movieId;
    u8 unk1;
    u16 unk2;
    u16 unk4;
    s8 unk6;
} lbl_1_rodata_DA0 = { 0x05, 1, 0, 0, 0 },
  lbl_1_rodata_DA8 = { 0x06, 0, 0, 0, 0 },
  lbl_1_rodata_DB0 = { 0x07, 0, 0, 0, 0 },
  lbl_1_rodata_DB8 = { 0x08, 0, 0, 0, 0 },
  lbl_1_rodata_DC0 = { 0x09, 1, 1, 0, 0 },
  lbl_1_rodata_DC8 = { 0x0A, 0, 0, 0, 0 },
  lbl_1_rodata_DD0 = { 0x0B, 0, 0, 0, 0 },
  lbl_1_rodata_DD8 = { 0x0C, 0, 0, 0, 0 },
  lbl_1_rodata_DE0 = { 0x0D, 0, 0, 0, 0 },
  lbl_1_rodata_DE8 = { 0x0E, 0, 0, 0, 0 },
  lbl_1_rodata_DF0 = { 0x0F, 1, 2, 0, 0 },
  lbl_1_rodata_DF8 = { 0x10, 0, 0, 0, 0 },
  lbl_1_rodata_E00 = { 0x11, 1, 3, 0, 0 },
  lbl_1_rodata_E08 = { 0x12, 1, 4, 0, 0 },
  lbl_1_rodata_E10 = { 0x13, 1, 5, 0, 0 },
  lbl_1_rodata_E18 = { 0x14, 1, 6, 0, 0 },
  lbl_1_rodata_E20 = { 0x15, 1, 7, 0, 0 },
  lbl_1_rodata_E28 = { 0x16, 0, 0, 0, 0 },
  lbl_1_rodata_E30 = { 0x17, 0, 0, 0, 0 },
  lbl_1_rodata_E38 = { 0x18, 1, 8, 0, 0 },
  lbl_1_rodata_E40 = { 0x19, 1, 9, 0, 0 },
  lbl_1_rodata_E48 = { 0x1A, 0, 0, 0, 0 },
  lbl_1_rodata_E50 = { 0x1B, 0, 0, 0, 0 },
  lbl_1_rodata_E58 = { 0x1C, 1, 10, 0, 0 },
  lbl_1_rodata_E60 = { 0x1D, 1, 11, 0, 0 },
  lbl_1_rodata_E68 = { 0x1E, 0, 0, 0, 0 },
  lbl_1_rodata_E70 = { 0x1F, 0, 0, 0, 0 },
  lbl_1_rodata_E78 = { 0x20, 1, 12, 0, 0 },
  lbl_1_rodata_E80 = { 0x21, 1, 13, 0, 0 },
  lbl_1_rodata_E88 = { 0x22, 0, 0, 0, 0 },
  lbl_1_rodata_E90 = { 0x23, 0, 0, 0, 0 },
  lbl_1_rodata_E98 = { 0x24, 0, 0, 0, 0 },
  lbl_1_rodata_EA0 = { 0x25, 0, 0, 0, 0 },
  lbl_1_rodata_EA8 = { 0x26, 1, 14, 0, 0 },
  lbl_1_rodata_EB0 = { 0x27, 0, 0, 0, 0 },
  lbl_1_rodata_EB8 = { 0x28, 0, 0, 0, 0 },
  lbl_1_rodata_EC0 = { 0x29, 0, 0, 0, 0 },
  lbl_1_rodata_EC8 = { 0x2A, 1, 15, 0, 0 },
  lbl_1_rodata_ED0 = { 0x2B, 0, 0, 0, 0 },
  lbl_1_rodata_ED8 = { 0x2C, 0, 0, 0, 0 },
  lbl_1_rodata_EE0 = { 0x2D, 0, 0, 0, 0 },
  lbl_1_rodata_EE8 = { 0x2E, 1, 16, 0, 0 },
  lbl_1_rodata_EF0 = { 0x2F, 1, 17, 0, 0 },
  lbl_1_rodata_EF8 = { 0x30, 1, 274, 0, 0 },
  lbl_1_rodata_F00 = { 0x31, 1, 275, 0, 0 },
  lbl_1_rodata_F08 = { 0x32, 1, 20, 0, 0 },
  lbl_1_rodata_F10 = { 0x33, 1, 21, 0, 0 },
  lbl_1_rodata_F18 = { 0x34, 1, 22, 0, 0 },
  lbl_1_rodata_F20 = { 0x35, 0, 0, 0, 0 },
  lbl_1_rodata_F28 = { 0x36, 0, 0, 0, 0 },
  lbl_1_rodata_F30 = { 0x37, 1, 23, 0, 0 },
  lbl_1_rodata_F38 = { 0x38, 1, 24, 0, 0 },
  lbl_1_rodata_F40 = { 0x39, 0, 0, 0, 0 },
  lbl_1_rodata_F48 = { 0x3A, 0, 0, 0, 0 },
  lbl_1_rodata_F50 = { 0x3B, 0, 0, 0, 0 },
  lbl_1_rodata_F58 = { 0x3C, 1, 25, 0, 0 },
  lbl_1_rodata_F60 = { 0x3D, 0, 0, 0, 0 },
  lbl_1_rodata_F68 = { 0x3E, 0, 0, 0, 0 },
  lbl_1_rodata_F70 = { 0x3F, 0, 0, 0, 0 },
  lbl_1_rodata_F78 = { 0x40, 0, 0, 0, 0 },
  lbl_1_rodata_F80 = { 0x41, 0, 0, 0, 0 },
  lbl_1_rodata_F88 = { 0x42, 0, 0, 0, 0 },
  lbl_1_rodata_F90 = { 0x43, 0, 0, 0, 0 },
  lbl_1_rodata_F98 = { 0x44, 1, 26, 0, 0 },
  lbl_1_rodata_FA0 = { 0x45, 1, 27, 0, 0 },
  lbl_1_rodata_FA8 = { 0x46, 0, 0, 0, 0 },
  lbl_1_rodata_FB0 = { 0x47, 1, 28, 0, 0 },
  lbl_1_rodata_FB8 = { 0x48, 0, 0, 0, 0 },
  lbl_1_rodata_FC0 = { 0x49, 1, 29, 0, 0 },
  lbl_1_rodata_FC8 = { 0x4A, 0, 0, 0, 0 },
  lbl_1_rodata_FD0 = { 0x4B, 1, 30, 0, 0 },
  lbl_1_rodata_FD8 = { 0x4C, 1, 31, 0, 0 },
  lbl_1_rodata_FE0 = { 0x4D, 0, 0, 0, 0 },
  lbl_1_rodata_FE8 = { 0x4E, 1, 32, 0, 0 },
  lbl_1_rodata_FF0 = { 0x4F, 1, 33, 0, 0 },
  lbl_1_rodata_FF8 = { 0x50, 1, 34, 0, 0 },
  lbl_1_rodata_1000 = { 0x51, 0, 0, 0, 0 },
  lbl_1_rodata_1008 = { 0x52, 1, 35, 0, 0 },
  lbl_1_rodata_1010 = { 0x53, 1, 36, 0, 0 },
  lbl_1_rodata_1018 = { 0x54, 0, 0, 0, 0 },
  lbl_1_rodata_1020 = { 0x55, 1, 37, 0, 0 },
  lbl_1_rodata_1028 = { 0x56, 1, 38, 0, 0 },
  lbl_1_rodata_1030 = { 0x57, 0, 0, 0, 0 },
  lbl_1_rodata_1038 = { 0x58, 0, 0, 0, 0 },
  lbl_1_rodata_1040 = { 0x59, 0, 0, 0, 0 },
  lbl_1_rodata_1048 = { 0x5A, 1, 39, 0, 0 },
  lbl_1_rodata_1050 = { 0x5B, 0, 0, 0, 0 },
  lbl_1_rodata_1058 = { 0x5C, 1, 40, 0, 0 },
  lbl_1_rodata_1060 = { 0x5D, 1, 41, 0, 0 },
  lbl_1_rodata_1068 = { 0x5E, 0, 0, 0, 0 },
  lbl_1_rodata_1070 = { 0x5F, 1, 42, 0, 0 },
  lbl_1_rodata_1078 = { 0x60, 0, 0, 0, 0 },
  lbl_1_rodata_1080 = { 0x61, 1, 43, 0, 0 },
  lbl_1_rodata_1088 = { 0x62, 0, 0, 0, 0 },
  lbl_1_rodata_1090 = { 0x63, 1, 44, 0, 0 },
  lbl_1_rodata_1098 = { 0x64, 0, 0, 0, 0 },
  lbl_1_rodata_10A0 = { 0x65, 1, 45, 0, 0 },
  lbl_1_rodata_10A8 = { 0x66, 1, 46, 0, 0 },
  lbl_1_rodata_10B0 = { 0x67, 2, 1, 1092, 4 },
  lbl_1_rodata_10B8 = { 0x68, 0, 0, 0, 0 },
  lbl_1_rodata_10C0 = { 0x69, 0, 0, 0, 0 },
  lbl_1_rodata_10C8 = { 0x6A, 0, 0, 0, 0 },
  lbl_1_rodata_10D0 = { 0x6B, 2, 1, 0, 4 },
  lbl_1_rodata_10D8 = { 0x6C, 0, 0, 0, 0 },
  lbl_1_rodata_10E0 = { 0x6D, 1, 47, 0, 0 },
  lbl_1_rodata_10E8 = { 0x6E, 0, 0, 0, 0 },
  lbl_1_rodata_10F0 = { 0x6F, 0, 0, 0, 0 },
  lbl_1_rodata_10F8 = { 0x70, 0, 0, 0, 0 },
  lbl_1_rodata_1100 = { 0x71, 0, 0, 0, 0 },
  lbl_1_rodata_1108 = { 0x72, 0, 0, 0, 0 },
  lbl_1_rodata_1110 = { 0x73, 0, 0, 0, 0 },
  lbl_1_rodata_1118 = { 0x74, 2, 1, 0, 6 },
  lbl_1_rodata_1120 = { 0x75, 0, 0, 0, 0 },
  lbl_1_rodata_1128 = { 0x76, 0, 0, 0, 0 },
  lbl_1_rodata_1130 = { 0x77, 0, 0, 0, 0 },
  lbl_1_rodata_1138 = { 0x78, 0, 0, 0, 0 };
// HYPOTHESIS: a stage step of the adventure: its id, and how many extra stocks the fighters get when the place is
// played again or on the easy levels.
static const struct {
    u32 m_id;
    u8 unk4;
    u8 unk5;
} lbl_1_rodata_1140 = { 0x01000100, 2, 0 },
  lbl_1_rodata_1148 = { 0x03000100, 0, 0 },
  lbl_1_rodata_1150 = { 0x03010100, 2, 0 },
  lbl_1_rodata_1158 = { 0x04000100, 1, 0 },
  lbl_1_rodata_1160 = { 0x04010100, 2, 0 },
  lbl_1_rodata_1168 = { 0x04020100, 2, 0 },
  lbl_1_rodata_1170 = { 0x05000100, 0, 0 },
  lbl_1_rodata_1178 = { 0x05010200, 2, 0 },
  lbl_1_rodata_1180 = { 0x06000100, 2, 0 },
  lbl_1_rodata_1188 = { 0x07000100, 2, 0 },
  lbl_1_rodata_1190 = { 0x08000100, 2, 0 },
  lbl_1_rodata_1198 = { 0x08010100, 2, 0 },
  lbl_1_rodata_11A0 = { 0x08020100, 2, 0 },
  lbl_1_rodata_11A8 = { 0x08030100, 2, 0 },
  lbl_1_rodata_11B0 = { 0x09000100, 2, 0 },
  lbl_1_rodata_11B8 = { 0x09010100, 2, 0 },
  lbl_1_rodata_11C0 = { 0x09020100, 2, 0 },
  lbl_1_rodata_11C8 = { 0x0A000100, 3, 0 },
  lbl_1_rodata_11D0 = { 0x0A010100, 2, 0 },
  lbl_1_rodata_11D8 = { 0x0A020100, 2, 0 },
  lbl_1_rodata_11E0 = { 0x0A020500, 1, 0 },
  lbl_1_rodata_11E8 = { 0x0C000100, 2, 0 },
  lbl_1_rodata_11F0 = { 0x0E000100, 2, 0 },
  lbl_1_rodata_11F8 = { 0x0E010100, 2, 0 },
  lbl_1_rodata_1200 = { 0x10000100, 0, 0 },
  lbl_1_rodata_1208 = { 0x10010100, 0, 0 },
  lbl_1_rodata_1210 = { 0x10000200, 0, 0 },
  lbl_1_rodata_1218 = { 0x10010200, 0, 0 },
  lbl_1_rodata_1220 = { 0x10020100, 0, 0 },
  lbl_1_rodata_1228 = { 0x10030100, 0, 0 },
  lbl_1_rodata_1230 = { 0x12000100, 2, 0 },
  lbl_1_rodata_1238 = { 0x12010100, 2, 0 },
  lbl_1_rodata_1240 = { 0x14000100, 0, 0 },
  lbl_1_rodata_1248 = { 0x16000100, 2, 0 },
  lbl_1_rodata_1250 = { 0x16000300, 2, 0 },
  lbl_1_rodata_1258 = { 0x16010100, 2, 0 },
  lbl_1_rodata_1260 = { 0x18000100, 1, 0 },
  lbl_1_rodata_1268 = { 0x18010100, 1, 0 },
  lbl_1_rodata_1270 = { 0x19000100, 2, 0 },
  lbl_1_rodata_1278 = { 0x1A000100, 0, 0 },
  lbl_1_rodata_1280 = { 0x1B000100, 2, 0 },
  lbl_1_rodata_1288 = { 0x1B010100, 1, 0 },
  lbl_1_rodata_1290 = { 0x1B020100, 1, 0 },
  lbl_1_rodata_1298 = { 0x1C000200, 2, 0 },
  lbl_1_rodata_12A0 = { 0x1C010100, 2, 0 },
  lbl_1_rodata_12A8 = { 0x1C020100, 2, 0 },
  lbl_1_rodata_12B0 = { 0x1C030100, 2, 0 },
  lbl_1_rodata_12B8 = { 0x1D000100, 2, 0 },
  lbl_1_rodata_12C0 = { 0x1E000100, 0, 0 },
  lbl_1_rodata_12C8 = { 0x1F000100, 2, 0 },
  lbl_1_rodata_12D0 = { 0x1F010100, 2, 0 },
  lbl_1_rodata_12D8 = { 0x20000100, 0, 0 },
  lbl_1_rodata_12E0 = { 0x21000100, 2, 0 },
  lbl_1_rodata_12E8 = { 0x21010100, 1, 0 },
  lbl_1_rodata_12F0 = { 0x21020100, 1, 0 },
  lbl_1_rodata_12F8 = { 0x22000100, 2, 0 },
  lbl_1_rodata_1300 = { 0x23000100, 0, 0 },
  lbl_1_rodata_1308 = { 0x24000100, 2, 0 },
  lbl_1_rodata_1310 = { 0x25000100, 0, 0 },
  lbl_1_rodata_1318 = { 0x25010100, 0, 0 },
  lbl_1_rodata_1320 = { 0x25020100, 0, 0 },
  lbl_1_rodata_1328 = { 0x25030100, 0, 0 },
  lbl_1_rodata_1330 = { 0x27000100, 0, 0 },
  lbl_1_rodata_1338 = { 0x28000100, 1, 0 },
  lbl_1_rodata_1340 = { 0x28010100, 2, 0 },
  lbl_1_rodata_1348 = { 0x29000100, 3, 0 },
  lbl_1_rodata_1350 = { 0x2A000101, 0, 0 },
  lbl_1_rodata_1358 = { 0x2A000102, 0, 0 },
  lbl_1_rodata_1360 = { 0x2A000103, 0, 0 },
  lbl_1_rodata_1368 = { 0x2A000104, 0, 0 },
  lbl_1_rodata_1370 = { 0x2A010100, 0, 0 };

// HYPOTHESIS: the script of the adventure: a command and either an integer or a record.
static const struct {
    s32 unk0;
    union {
        const void* unk4p;
        s32 unk4;
        const __typeof__(lbl_1_rodata_1140)* m_step;
        const __typeof__(lbl_1_rodata_DA0)* m_movie;
    };
} lbl_1_rodata_1378[] = {
    { 22, (const void*)0x1 }, { 5, &lbl_1_rodata_DA0 }, { 25, NULL }, { 1, &lbl_1_rodata_1140 },
    { 5, &lbl_1_rodata_DB8 }, { 12, (const void*)0x3 }, { 5, &lbl_1_rodata_DB0 }, { 21, (const void*)0x2 },
    { 5, &lbl_1_rodata_DA8 }, { 5, &lbl_1_rodata_DC0 }, { 4, &lbl_1_rodata_1148 }, { 10, (const void*)0x6 },
    { 5, &lbl_1_rodata_DC8 }, { 3, &lbl_1_rodata_1150 }, { 24, NULL }, { 14, (const void*)0x3 },
    { 5, &lbl_1_rodata_DD0 }, { 21, (const void*)0x2 }, { 5, &lbl_1_rodata_DD8 }, { 23, NULL },
    { 29, (const void*)0x1 }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x2 }, { 10, (const void*)0x19 },
    { 5, &lbl_1_rodata_DE0 }, { 0, &lbl_1_rodata_1158 }, { 10, (const void*)0x19 }, { 5, &lbl_1_rodata_DE8 },
    { 0, &lbl_1_rodata_1160 }, { 5, &lbl_1_rodata_DF0 }, { 0, &lbl_1_rodata_1168 }, { 5, &lbl_1_rodata_DF8 },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x3 }, { 14, (const void*)0x5 },
    { 5, &lbl_1_rodata_E00 }, { 0, &lbl_1_rodata_1170 }, { 5, &lbl_1_rodata_E10 }, { 21, (const void*)0x4 },
    { 5, &lbl_1_rodata_E08 }, { 0, &lbl_1_rodata_1170 }, { 5, &lbl_1_rodata_E18 }, { 0, &lbl_1_rodata_1178 },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x4 }, { 5, &lbl_1_rodata_E20 },
    { 0, &lbl_1_rodata_1180 }, { 5, &lbl_1_rodata_E28 }, { 23, NULL }, { 8, NULL }, { 7, NULL },
    { 22, (const void*)0x5 }, { 0, &lbl_1_rodata_1188 }, { 5, &lbl_1_rodata_E30 }, { 23, NULL }, { 8, NULL },
    { 7, NULL }, { 22, (const void*)0x6 }, { 5, &lbl_1_rodata_E38 }, { 3, &lbl_1_rodata_1190 },
    { 5, &lbl_1_rodata_E40 }, { 0, &lbl_1_rodata_1198 }, { 0, &lbl_1_rodata_11A0 }, { 1, &lbl_1_rodata_11A8 },
    { 5, &lbl_1_rodata_E48 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x7 },
    { 10, (const void*)0x1B }, { 5, &lbl_1_rodata_E50 }, { 0, &lbl_1_rodata_11B0 }, { 5, &lbl_1_rodata_E58 },
    { 3, &lbl_1_rodata_11B8 }, { 5, &lbl_1_rodata_E60 }, { 0, &lbl_1_rodata_11C0 }, { 5, &lbl_1_rodata_E68 },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x8 }, { 10, (const void*)0x13 },
    { 5, &lbl_1_rodata_E70 }, { 0, &lbl_1_rodata_11C8 }, { 5, &lbl_1_rodata_E78 }, { 4, &lbl_1_rodata_11D0 },
    { 0, &lbl_1_rodata_11D8 }, { 5, &lbl_1_rodata_E80 }, { 0, &lbl_1_rodata_11E0 }, { 5, &lbl_1_rodata_E88 },
    { 8, NULL }, { 14, (const void*)0x3 }, { 5, &lbl_1_rodata_E98 }, { 21, (const void*)0x2 },
    { 5, &lbl_1_rodata_E90 }, { 23, NULL }, { 7, NULL }, { 22, (const void*)0x9 }, { 5, &lbl_1_rodata_EA0 },
    { 5, &lbl_1_rodata_EA8 }, { 0, &lbl_1_rodata_11E8 }, { 16, (const void*)0x2 }, { 21, (const void*)0x5 },
    { 6, &lbl_1_rodata_1128 }, { 2, NULL }, { 8, NULL }, { 7, NULL }, { 5, &lbl_1_rodata_EB0 }, { 8, NULL },
    { 5, &lbl_1_rodata_EB8 }, { 23, NULL }, { 7, NULL }, { 22, (const void*)0xA }, { 10, (const void*)0x4 },
    { 5, &lbl_1_rodata_EC0 }, { 0, &lbl_1_rodata_11F0 }, { 5, &lbl_1_rodata_EC8 }, { 0, &lbl_1_rodata_11F8 },
    { 5, &lbl_1_rodata_ED0 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0xB },
    { 14, (const void*)0x8 }, { 5, &lbl_1_rodata_ED8 }, { 5, &lbl_1_rodata_EE8 }, { 1, &lbl_1_rodata_1200 },
    { 5, &lbl_1_rodata_EF8 }, { 1, &lbl_1_rodata_1208 }, { 5, &lbl_1_rodata_F10 }, { 21, (const void*)0x7 },
    { 5, &lbl_1_rodata_EE0 }, { 5, &lbl_1_rodata_EF0 }, { 1, &lbl_1_rodata_1210 }, { 5, &lbl_1_rodata_F00 },
    { 1, &lbl_1_rodata_1218 }, { 5, &lbl_1_rodata_F08 }, { 0, &lbl_1_rodata_1220 }, { 5, &lbl_1_rodata_F18 },
    { 0, &lbl_1_rodata_1228 }, { 5, &lbl_1_rodata_F20 }, { 8, NULL }, { 5, &lbl_1_rodata_F28 }, { 23, NULL },
    { 7, NULL }, { 22, (const void*)0xC }, { 5, &lbl_1_rodata_F30 }, { 0, &lbl_1_rodata_1230 },
    { 5, &lbl_1_rodata_F38 }, { 1, &lbl_1_rodata_1238 }, { 5, &lbl_1_rodata_F40 }, { 8, NULL },
    { 14, (const void*)0x3 }, { 5, &lbl_1_rodata_F50 }, { 21, (const void*)0x2 }, { 5, &lbl_1_rodata_F48 },
    { 23, NULL }, { 7, NULL }, { 22, (const void*)0xD }, { 5, &lbl_1_rodata_F58 }, { 0, &lbl_1_rodata_1240 },
    { 14, (const void*)0x3 }, { 5, &lbl_1_rodata_F68 }, { 21, (const void*)0x2 }, { 5, &lbl_1_rodata_F60 },
    { 8, NULL }, { 5, &lbl_1_rodata_F70 }, { 5, &lbl_1_rodata_F78 }, { 23, NULL }, { 7, NULL },
    { 22, (const void*)0xE }, { 0, &lbl_1_rodata_1248 }, { 18, (const void*)0x7 }, { 5, &lbl_1_rodata_F80 },
    { 0, &lbl_1_rodata_1250 }, { 1, &lbl_1_rodata_1258 }, { 5, &lbl_1_rodata_F88 }, { 5, &lbl_1_rodata_F90 },
    { 21, (const void*)0x5 }, { 6, &lbl_1_rodata_1138 }, { 2, (const void*)0x2 }, { 8, NULL }, { 7, NULL },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0xF }, { 5, &lbl_1_rodata_F98 },
    { 0, &lbl_1_rodata_1260 }, { 13, (const void*)0x4 }, { 5, &lbl_1_rodata_FA0 }, { 3, &lbl_1_rodata_1268 },
    { 5, &lbl_1_rodata_FA8 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x10 },
    { 5, &lbl_1_rodata_FB0 }, { 3, &lbl_1_rodata_1270 }, { 5, &lbl_1_rodata_FB8 }, { 23, NULL },
    { 29, (const void*)0xE }, { 29, (const void*)0x10 }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x11 },
    { 5, &lbl_1_rodata_FC0 }, { 0, &lbl_1_rodata_1278 }, { 5, &lbl_1_rodata_FC8 }, { 23, NULL }, { 8, NULL },
    { 7, NULL }, { 22, (const void*)0x12 }, { 0, &lbl_1_rodata_1280 }, { 5, &lbl_1_rodata_FD0 },
    { 1, &lbl_1_rodata_1288 }, { 5, &lbl_1_rodata_FD8 }, { 0, &lbl_1_rodata_1290 }, { 17, (const void*)0x3 },
    { 5, &lbl_1_rodata_FE0 }, { 21, (const void*)0x5 }, { 6, &lbl_1_rodata_1130 }, { 2, (const void*)0x1 },
    { 8, NULL }, { 7, NULL }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x13 },
    { 0, &lbl_1_rodata_1298 }, { 5, &lbl_1_rodata_FE8 }, { 1, &lbl_1_rodata_12A0 }, { 5, &lbl_1_rodata_FF0 },
    { 0, &lbl_1_rodata_12A8 }, { 5, &lbl_1_rodata_FF8 }, { 3, &lbl_1_rodata_12B0 }, { 5, &lbl_1_rodata_1000 },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x14 }, { 5, &lbl_1_rodata_1008 },
    { 0, &lbl_1_rodata_12B8 }, { 5, &lbl_1_rodata_1010 }, { 4, &lbl_1_rodata_12C0 }, { 5, &lbl_1_rodata_1018 },
    { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x15 }, { 5, &lbl_1_rodata_1020 },
    { 0, &lbl_1_rodata_12C8 }, { 5, &lbl_1_rodata_1028 }, { 26, NULL }, { 1, &lbl_1_rodata_12D0 },
    { 15, (const void*)0x3 }, { 5, &lbl_1_rodata_1038 }, { 21, (const void*)0x2 }, { 5, &lbl_1_rodata_1030 },
    { 8, NULL }, { 5, &lbl_1_rodata_1040 }, { 23, NULL }, { 7, NULL }, { 22, (const void*)0x16 },
    { 5, &lbl_1_rodata_1048 }, { 4, &lbl_1_rodata_12D8 }, { 23, NULL }, { 8, NULL }, { 7, NULL },
    { 22, (const void*)0x17 }, { 10, (const void*)0x2A }, { 5, &lbl_1_rodata_1050 }, { 0, &lbl_1_rodata_12E0 },
    { 5, &lbl_1_rodata_1058 }, { 0, &lbl_1_rodata_12E8 }, { 5, &lbl_1_rodata_1060 }, { 1, &lbl_1_rodata_12F0 },
    { 5, &lbl_1_rodata_1068 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x18 },
    { 5, &lbl_1_rodata_1070 }, { 0, &lbl_1_rodata_12F8 }, { 5, &lbl_1_rodata_1078 }, { 23, NULL }, { 8, NULL },
    { 7, NULL }, { 22, (const void*)0x19 }, { 5, &lbl_1_rodata_1080 }, { 3, &lbl_1_rodata_1300 },
    { 5, &lbl_1_rodata_1088 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x1A },
    { 5, &lbl_1_rodata_1090 }, { 0, &lbl_1_rodata_1308 }, { 5, &lbl_1_rodata_1098 }, { 23, NULL }, { 8, NULL },
    { 7, NULL }, { 22, (const void*)0x1B }, { 0, &lbl_1_rodata_1310 }, { 5, &lbl_1_rodata_10A0 },
    { 4, &lbl_1_rodata_1318 }, { 5, &lbl_1_rodata_10A8 }, { 0, &lbl_1_rodata_1320 }, { 5, &lbl_1_rodata_10B0 },
    { 3, &lbl_1_rodata_1328 }, { 5, &lbl_1_rodata_10B8 }, { 5, &lbl_1_rodata_10C0 }, { 23, NULL },
    { 29, (const void*)0xA }, { 29, (const void*)0x13 }, { 29, (const void*)0x14 }, { 29, (const void*)0x1A },
    { 29, (const void*)0x1B }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x1C }, { 5, &lbl_1_rodata_10C8 },
    { 5, &lbl_1_rodata_10D0 }, { 0, &lbl_1_rodata_1330 }, { 5, &lbl_1_rodata_10D8 }, { 23, NULL },
    { 29, (const void*)0x17 }, { 29, (const void*)0x18 }, { 29, (const void*)0x19 }, { 29, (const void*)0x1C },
    { 29, (const void*)0x2 }, { 29, (const void*)0x3 }, { 29, (const void*)0x4 }, { 29, (const void*)0x5 },
    { 29, (const void*)0x6 }, { 29, (const void*)0x7 }, { 29, (const void*)0x8 }, { 29, (const void*)0x9 },
    { 29, (const void*)0xB }, { 29, (const void*)0xC }, { 29, (const void*)0xD }, { 29, (const void*)0xF },
    { 29, (const void*)0x11 }, { 29, (const void*)0x12 }, { 29, (const void*)0x15 }, { 29, (const void*)0x16 },
    { 8, NULL }, { 7, NULL }, { 22, (const void*)0x1D }, { 5, &lbl_1_rodata_10E0 }, { 0, &lbl_1_rodata_1338 },
    { 10, (const void*)0x23 }, { 5, &lbl_1_rodata_10E8 }, { 1, &lbl_1_rodata_1340 }, { 5, &lbl_1_rodata_10F0 },
    { 23, NULL }, { 30, (const void*)0x2 }, { 30, (const void*)0x3 }, { 30, (const void*)0x4 },
    { 30, (const void*)0x5 }, { 30, (const void*)0x6 }, { 30, (const void*)0x7 }, { 30, (const void*)0x8 },
    { 30, (const void*)0x9 }, { 30, (const void*)0xB }, { 30, (const void*)0xC }, { 30, (const void*)0xD },
    { 30, (const void*)0xF }, { 30, (const void*)0x11 }, { 30, (const void*)0x12 }, { 30, (const void*)0x15 },
    { 30, (const void*)0x16 }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x1E }, { 10, (const void*)0x6 },
    { 5, &lbl_1_rodata_10F8 }, { 0, &lbl_1_rodata_1348 }, { 5, &lbl_1_rodata_1100 }, { 19, (const void*)0x2 },
    { 21, (const void*)0x2 }, { 6, &lbl_1_rodata_1108 }, { 20, (const void*)0x2 }, { 21, (const void*)0x2 },
    { 6, &lbl_1_rodata_1110 }, { 23, NULL }, { 8, NULL }, { 7, NULL }, { 22, (const void*)0x1F },
    { 27, &lbl_1_rodata_1350 }, { 21, (const void*)0x9 }, { 22, (const void*)0x20 }, { 27, &lbl_1_rodata_1358 },
    { 21, (const void*)0x6 }, { 22, (const void*)0x21 }, { 27, &lbl_1_rodata_1360 }, { 21, (const void*)0x3 },
    { 22, (const void*)0x22 }, { 27, &lbl_1_rodata_1368 }, { 22, (const void*)0x63 }, { 5, &lbl_1_rodata_1118 },
    { 3, &lbl_1_rodata_1370 }, { 8, NULL }, { 5, &lbl_1_rodata_1120 }, { 28, NULL }, { 7, NULL },
};

// HYPOTHESIS: the parts of the map that are shown at each place.
static const u16 lbl_1_rodata_2050[] = {
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x60, 0x64, 0x64, 0x64,
    0x64, 0xE4, 0xE4, 0xE4, 0x1E4, 0x3E4, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3EA, 0x3EA,
    0x3EA, 0x3EA, 0x3EA, 0x3F2, 0x3F0, 0x3F0, 0x3F0, 0x3F0, 0x3F0, 0x3F0, 0x1E, 0x0,
};

// HYPOTHESIS: the teams of the mode: a member is the fighter (low byte) and its team (high byte); 0x8000 takes the
// fighter out, 0x4000 clears every team and 0xFFFF ends a step.
static const u16 lbl_1_rodata_2098[] = {
    0x0006, 0x000E, 0x000F, 0x000D, 0xFFFF, 0x0100, 0x0119, 0xFFFF, 0xFFFF, 0x021C, 0xFFFF, 0xFFFF,
    0x0207, 0xFFFF, 0x031B, 0x031F, 0xFFFF, 0x0413, 0x0418, 0x0425, 0xFFFF, 0x0502, 0x0505, 0xFFFF,
    0x0604, 0x0608, 0xFFFF, 0x800D, 0x800E, 0x800F, 0x0000, 0x0019, 0x0002, 0x0005, 0xFFFF, 0x031F,
    0xFFFF, 0xFFFF, 0x0321, 0x031D, 0xFFFF, 0xFFFF, 0x0313, 0x0318, 0x0325, 0xFFFF, 0xFFFF, 0x0215,
    0xFFFF, 0x0603, 0xFFFF, 0x8007, 0x8015, 0x0201, 0x021A, 0x020A, 0xFFFF, 0x0718, 0x0724, 0x0310,
    0xFFFF, 0x001B, 0x001F, 0x0021, 0x001D, 0x0013, 0x0025, 0x0010, 0xFFFF, 0x0818, 0x0824, 0x082A,
    0xFFFF, 0x090D, 0x090E, 0x0907, 0x090F, 0xFFFF, 0x080D, 0x080E, 0x0807, 0x0815, 0x080F, 0x0814,
    0xFFFF, 0xFFFF, 0x000D, 0x000E, 0x0001, 0x001C, 0x0007, 0x0018, 0x0003, 0x0004, 0x0008, 0x0015,
    0x001A, 0x000A, 0x0024, 0x002A, 0x000F, 0x0014, 0x0026, 0xFFFF, 0x4000, 0xFFFF, 0x000B, 0x0023,
    0x000C, 0x0009, 0xFFFF, 0x0006, 0xFFFF,
};

static int lbl_1_bss_1A48;
// HYPOTHESIS: the place of the map the adventure is at.
static int lbl_1_bss_1A4C;
// HYPOTHESIS: which of the three hidden challengers appears.
static int lbl_1_bss_1A50;
static u32 lbl_1_bss_1A54;
static int lbl_1_bss_1A58;
static u8 lbl_1_bss_1A5C;

s32 sqAdventure::getStartStepId(s32 index) {
    if (index < 0 || index > 33) {
        return 0;
    }
    bool found = false;
    for (s32 i = 0; ; ++i) {
        if (found) {
            if (lbl_1_rodata_1378[i].unk0 == 0 ||
                lbl_1_rodata_1378[i].unk0 == 1 ||
                lbl_1_rodata_1378[i].unk0 == 3 ||
                lbl_1_rodata_1378[i].unk0 == 4 ||
                lbl_1_rodata_1378[i].unk0 == 27) {
                return lbl_1_rodata_1378[i].m_step->m_id;
            }
        } else if (lbl_1_rodata_1378[i].unk0 == 22) {
            if (index == lbl_1_rodata_1378[i].unk4 - 1) {
                found = true;
            }
        }
    }
}

extern u32 lbl_1_data_7F20;

// The character number of the character selection for a fighter, and the colour file of one of its costumes.
class muMenu {
public:
    static int exchangeGmCharacterKind2MuSelchkind(int kind);
    static int exchangeMuSelchkind2GmCharacterKind(int selchKind);
    static int getFighterColorFileNo(int selchKind, int costume);
};

// The same getter as in mu_adv_selmap.cpp.
inline gmAdvData* getAdvData() {
    return g_GameGlobal->m_advData;
}

void sqAdventure::start() {
    int i;
    u32 j;
    gmAdvData* advData = g_GameGlobal->m_advData;
    gmAdvData* figureData;
    advData->unk60C = 0;
    for (i = 0; i < 35; i++) {
        for (int j = 0; j < 40; j++) {
            advData->unk6F8[i][j].unk0 = 0;
        }
    }
    for (i = 0; i < 0x20; i++) {
        advData->m_globalFlags[i] = 0;
    }
    for (i = 0; i < 0x28; i++) {
        advData->_6D0[i] = 0;
    }
    adKeepManager::getInstance()->resetGlobalFlag();
    advData->_618 = 0;
    advData->unk4916 = 0;
    {
        gmAdvData* advData = g_GameGlobal->m_advData;
        advData->m_charList.m_num = 0;
        advData->m_charList.m_index = 0;
        for (i = 0; i < 3; i++) {
            advData->m_charList._2[i] = -1;
        }
        for (i = 0; i < 2; i++) {
            g_GameGlobal->m_advData->_4922[i] = -1;
        }
        for (i = 0; i < 0x27; i++) {
            ((s8*)advData->m_charList.m_kinds)[i] = -1;
        }
        g_GameGlobal->m_advData->unk5FA = 0;
        g_GameGlobal->m_advData->_5FB = 0;
        for (i = 0; i < 99; i++) {
            gmAdvData* advData = getAdvData();
            gmAdvData::Slot* slot = &advData->m_slots[i];
            slot->m_id = -1;
            slot->m_value = 0xFF;
        }
        advData->unk606_6 = 0;
        advData->unk606_5 = 1;
        advData->_607[0] |= 0x30;
    }
    unk8 = 0;
    unkC = 0;
    advData->m_saveRequest = 0;
    advData->unk624 = -1;
    unk21 = 5;
    unk22 = 0xFF;
    advData->m_mapFlags = 0x20;
    advData->m_flags.m_unk2 = 0;
    advData->unk606_7 = 0;
    int pad = gmGetMenuDecisionPad();
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[0].m_padNo = pad;
    }
    if (g_GameGlobal->m_advData != NULL) {
        g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
        g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
    }
    lbl_1_bss_1A4C = 0;
    unk18 = -1;
    unk10 = 0;
    lbl_1_bss_1A54 = -1;
    lbl_1_bss_1A58 = -1;
    for (i = 0; i < 34; i++) {
        advData->m_levels[i].m_hidden = 0;
        advData->m_levels[i].m_kind = 0;
        advData->m_levels[i].m_value = -1;
    }
    advData->m_levels[0].m_kind = 1;
    advData->_607[3] = 0;
    advData->_607[2] = 0;
    advData->_607[1] = 0;
    setTeamMember(0);
    figureData = g_GameGlobal->m_advData;
    std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
    for (j = 0; j < figureData->unk4898.size(); j++) {
        if (figureData->unk4898[j]) {
            int kind = j;
            int figure;
            if (kind < 0 || kind > 0x2B) {
                figure = 0x23;
            } else {
                figure = lbl_1_rodata_D70[kind];
            }
            figureData->unk48A0[figure] = true;
        }
    }
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    for (i = 0; i < 4; i++) {
        mode->m_playersInitData[i].m_state = 3;
    }
    g_GameGlobal->m_advData->m_globalFlags[9] |= 0x4000;
    g_GameGlobal->m_advData->m_globalFlags[9] |= 0x8000;
    g_GameGlobal->m_advData->m_globalFlags[31] &= ~0x200;
}

// HYPOTHESIS: unnamed function: adKeepManager's item record (as in st_adventure2.cpp).
extern "C" void fn_8015A434(void* keepManager, adKeepRareItem* entry);

// Goes to the next scene of the adventure mode.
void sqAdventure::setNext() {
    gfSceneManager* manager = gfSceneManager::getInstance();
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = getAdvData();
    bool isTimeCounted = true;
    int isLoop = true;
    while (isLoop) {
        isLoop = false;
        switch (unk8) {
        case 0:
        case 0x1E:
            unkC = 1;
            unk8 = 0x2B;
            isLoop = true;
            mode->m_meleeInitData.m_gameMode = 6;
            advData->m_saveRequest = 0;
            advData->unk624 = -1;
            unk21 = 5;
            break;
        case 1: {
            manager->setNextScene("scAdvName", 0);
            unk8 = 2;
            unk28 = new (Heaps::GlobalMode) scAdvNameData;
            unk28->m_pad1 = gmGetMenuDecisionPad();
            unk28->m_pad2 = -1;
            scAdvName* scene = dynamic_cast<scAdvName*>(manager->searchScene("scAdvName"));
            scene->m_data = unk28;
            break;
        }
        case 2:
            advData->m_flags.m_unk7 = 0;
            advData->m_nameIndex = 0x78;
            advData->unk601 = 0x78;
            if (unk28->m_name1 > 0) {
                advData->m_nameIndex = unk28->m_name1 - 1;
            }
            if (g_GameGlobal->m_advData != NULL) {
                g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
                g_GameGlobal->m_advData->m_padInfo[0].m_padNo = unk28->m_pad1;
            }
            if (unk28->m_is2P) {
                if (unk28->m_name2 > 0) {
                    advData->unk601 = unk28->m_name2 - 1;
                }
                if (g_GameGlobal->m_advData != NULL) {
                    g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
                    g_GameGlobal->m_advData->m_padInfo[1].m_padNo = unk28->m_pad2;
                }
                advData->m_flags.m_unk2 = 1;
            } else {
                advData->m_flags.m_unk2 = 0;
            }
            advData->unk5FC = unk28->m_difficulty;
            delete unk28;
            unk28 = NULL;
            unk8 = 0x2B;
            switch (manager->unk1) {
            case 0:
                unk8 = 0x2E;
                isTimeCounted = false;
                break;
            case 1:
                unk1C = 0;
                unkC = 5;
                if (g_GameGlobal->m_advData != NULL && g_GameGlobal->m_advData->_618 < 99999999) {
                    g_GameGlobal->m_advData->_618 = g_GameGlobal->m_advData->_618 + 1;
                }
                srandi(OSGetTick());
                advData->m_playFrames = g_GameGlobal->m_record->m_advTimeCount;
                advData->m_playFramesTotal = g_GameGlobal->m_record->m_advTimeTotal;
                g_GameGlobal->m_advData->m_playTicks = 0;
                g_GameGlobal->m_advData->m_totalTicks = 0;
                g_GameGlobal->m_advData->m_flags.m_unk3 = 0;
                g_GameGlobal->m_advData->m_playStamp = OSGetTime();
                break;
            case 2:
                unkC = 3;
                break;
            }
            isLoop = true;
            break;
        case 3:
            manager->setNextScene("scAdvLoad", 0);
            unk8 = 4;
            break;
        case 4:
            switch (manager->unk1) {
            case 0:
                unk8 = 1;
                break;
            case 1:
                unk8 = 0x2B;
                unkC = 6;
                unk21 = 5;
                if (g_GameGlobal->m_advData != NULL) {
                    g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
                    g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
                }
                advData->unk601 = 0x78;
                advData->m_flags.m_unk2 = 0;
                advData->unk606_7 = 0;
                unk18 = -1;
                unk1C = 0;
                if (g_GameGlobal->m_advData != NULL && g_GameGlobal->m_advData->_618 < 99999999) {
                    g_GameGlobal->m_advData->_618 = g_GameGlobal->m_advData->_618 + 1;
                }
                srandi(OSGetTick());
                advData->m_playFrames = g_GameGlobal->m_record->m_advTimeCount;
                advData->m_playFramesTotal = g_GameGlobal->m_record->m_advTimeTotal;
                g_GameGlobal->m_advData->m_playStamp = OSGetTime();
                break;
            }
            isLoop = true;
            break;
        case 5:
            advData->m_flags.m_unk7 = 1;
            advData->unk4916 = 0;
            advData->unk4910 = 0;
            advData->m_difficultyLevel = advData->unk5FC * 3 + 2;
            g_GameGlobal->m_advData->m_globalFlags[1001 / 32] &= ~(1 << (1001 % 32));
            lbl_1_bss_1A5C = 0;
            {
                int step = 0;
                while (true) {
                    if (lbl_1_rodata_1378[step].unk0 == 22 && lbl_1_rodata_1378[step].unk4 - 1 == 0) {
                        break;
                    }
                    step++;
                }
                unk10 = step;
            }
            isLoop = true;
            unk8 = 8;
            break;
        case 6: {
            advData->m_flags.m_unk7 = 0;
            manager->setNextScene("scAdvMap", unk1C);
            unk1C = 0;
            unk8 = 7;
            unk24 = new (Heaps::GlobalMode) muAdvSelchrCResult;
            unk24->m_count = 0;
            unk28 = new (Heaps::GlobalMode) scAdvNameData;
            {
                gmAdvData::PadInfo none;
                gmAdvData::PadInfo info;
                if (g_GameGlobal->m_advData) {
                    info = g_GameGlobal->m_advData->m_padInfo[0];
                } else {
                    none.m_flag.m_isSet = false;
                    none.m_padNo = -1;
                    info = none;
                }
                gmAdvData::PadInfo pad = info;
                unk28->m_pad1 = pad.m_padNo;
            }
            {
                gmAdvData::PadInfo none;
                gmAdvData::PadInfo info;
                if (g_GameGlobal->m_advData) {
                    info = g_GameGlobal->m_advData->m_padInfo[1];
                } else {
                    none.m_flag.m_isSet = false;
                    none.m_padNo = -1;
                    info = none;
                }
                gmAdvData::PadInfo pad = info;
                unk28->m_pad2 = pad.m_padNo;
            }
            adKeepManager::getInstance()->useWorldMapTiming();
            calculateClearPercent();
            scAdvMap* scene = dynamic_cast<scAdvMap*>(manager->searchScene("scAdvMap"));
            int place = -1;
            if (unk18 < 0) {
                for (int i = 0; i < 34; i++) {
                    if (advData->m_levels[i].m_kind == 1) {
                        place = i;
                        break;
                    }
                }
                if (place < 0) {
                    place = 0;
                }
            } else {
                place = unk18;
            }
            while (advData->m_levels[place].m_hidden == 1) {
                place++;
                if (place >= 34) {
                    place = 0;
                    break;
                }
            }
            if ((g_GameGlobal->m_advData->m_globalFlags[992 / 32] >> (992 % 32)) & 1) {
                advData->m_mapFlags = 0x1E;
                for (int i = 0; i < 34; i++) {
                    advData->m_levels[i].m_hidden = 0;
                }
            }
            scAdvMap::Param param;
            {
                u8 nameIndex = advData->m_nameIndex;
                u8 number = nameIndex + 1;
                param.m_name1 = nameIndex == 0x78 ? 0 : number;
            }
            {
                u8 nameIndex = advData->unk601;
                u8 number = nameIndex + 1;
                param.m_name2 = nameIndex == 0x78 ? 0 : number;
            }
            param.m_flag.m_is2P = advData->m_flags.m_unk2;
            param.m_startPlace = place;
            scene->setParam(param);
            scene->m_nameData = unk28;
            scene->m_charResult = unk24;
            break;
        }
        case 7:
            advData->m_nameIndex = 0x78;
            advData->unk601 = 0x78;
            if (unk28->m_name1 > 0) {
                advData->m_nameIndex = unk28->m_name1 - 1;
            }
            if (g_GameGlobal->m_advData != NULL) {
                g_GameGlobal->m_advData->m_padInfo[0].m_flag.m_isSet = false;
                g_GameGlobal->m_advData->m_padInfo[0].m_padNo = unk28->m_pad1;
            }
            if (unk28->m_is2P) {
                if (unk28->m_name2 > 0) {
                    advData->unk601 = unk28->m_name2 - 1;
                }
                if (g_GameGlobal->m_advData != NULL) {
                    g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
                    g_GameGlobal->m_advData->m_padInfo[1].m_padNo = unk28->m_pad2;
                }
                advData->m_flags.m_unk2 = 1;
            } else {
                advData->m_flags.m_unk2 = 0;
                if (g_GameGlobal->m_advData != NULL) {
                    g_GameGlobal->m_advData->m_padInfo[1].m_flag.m_isSet = false;
                    g_GameGlobal->m_advData->m_padInfo[1].m_padNo = -1;
                }
            }
            advData->m_difficultyLevel = unk28->m_difficulty;
            delete unk28;
            unk28 = NULL;
            if (unk24->m_count > 0) {
                setSelChar();
            }
            unk14 = 0;
            delete unk24;
            unk24 = NULL;
            switch (manager->unk1) {
            case 0:
                advData->m_flags.m_unk7 = 1;
                isLoop = true;
                unk8 = 0x2D;
                break;
            case 1: {
                unk23 = 1;
                int place = static_cast<scAdvMap*>(manager->m_prevScene)->m_selected - 1;
                unk18 = place;
                {
                    int levelPlace = place;
                    if (levelPlace == -1) {
                        levelPlace = lbl_1_bss_1A4C;
                    }
                    if (levelPlace > 0x21) {
                        levelPlace = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[levelPlace].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (isCleared || advData->m_levels[place].m_kind == 2) {
                        advData->m_difficultyLevel = advData->m_difficultyLevel * 3 + 2;
                    } else {
                        advData->m_difficultyLevel = advData->unk5FC * 3 + 2;
                        if (advData->m_levels[place].m_kind == 1) {
                            advData->m_levels[place].m_kind = 2;
                        }
                    }
                }
                {
                    int levelPlace = place;
                    if (levelPlace == -1) {
                        levelPlace = lbl_1_bss_1A4C;
                    }
                    if (levelPlace > 0x21) {
                        levelPlace = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[levelPlace].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (isCleared) {
                        g_GameGlobal->m_advData->m_globalFlags[1001 / 32] |= 1 << (1001 % 32);
                        lbl_1_bss_1A5C = 1;
                    } else {
                        g_GameGlobal->m_advData->m_globalFlags[1001 / 32] &= ~(1 << (1001 % 32));
                        lbl_1_bss_1A5C = 0;
                    }
                }
                adKeepManager::getInstance()->useStageSelectTiming();
                if ((g_GameGlobal->m_advData->m_globalFlags[992 / 32] >> (992 % 32)) & 1) {
                    advData->unk2B0 = place;
                } else if (advData->unk2B0 < place) {
                    advData->unk2B0 = place;
                }
                {
                    int step = 0;
                    while (true) {
                        if (lbl_1_rodata_1378[step].unk0 == 22 && lbl_1_rodata_1378[step].unk4 - 1 == place) {
                            break;
                        }
                        step++;
                    }
                    unk10 = step;
                }
                isLoop = true;
                unk8 = 8;
                break;
            }
            case 2:
                isLoop = true;
                unk18 = static_cast<scAdvMap*>(manager->m_prevScene)->m_selected - 1;
                unk1C = 1;
                unk8 = 0x20;
                break;
            case 3:
                isLoop = true;
                unk18 = static_cast<scAdvMap*>(manager->m_prevScene)->m_selected - 1;
                unk1C = 2;
                unk8 = 0x22;
                break;
            }
            break;
        case 8:
            unk8 = 0x2B;
            switch (lbl_1_rodata_1378[unk10].unk0) {
            case 11:
                unkC = 6;
                unk21 = 5;
                break;
            case 10:
                unkC = 0x1F;
                unk21 = 5;
                break;
            case 9:
                unk8 = 8;
                unk10++;
                unk21 = 5;
                break;
            case 0:
                unkC = 0xB;
                unk21 = 1;
                advData->m_mode = 0;
                setAdventureCondition();
                break;
            case 27:
                unkC = 0x19;
                unk21 = 7;
                advData->m_mode = 4;
                setAdventureCondition();
                break;
            case 1:
                unkC = 0xE;
                unk21 = 4;
                advData->m_mode = 3;
                setAdventureCondition();
                break;
            case 3:
                unkC = 0x13;
                unk21 = 1;
                advData->m_mode = 2;
                setAdventureCondition();
                break;
            case 4:
                unkC = 0x16;
                unk21 = 1;
                advData->m_mode = 1;
                setAdventureCondition();
                break;
            case 2:
                lbl_1_bss_1A50 = lbl_1_rodata_1378[unk10].unk4;
                unkC = 0x11;
                unk21 = 0;
                setAdventureMeleeCondition();
                break;
            case 7:
                unkC = 0x26;
                unk21 = 5;
                unk1C = 2;
                break;
            case 5:
                if (lbl_1_bss_1A5C) {
                    unk8 = 8;
                    unk10++;
                    unk21 = 5;
                } else {
                    unkC = 9;
                    unk21 = 5;
                }
                break;
            case 6:
                unkC = 9;
                unk21 = 5;
                break;
            case 8:
                advData->m_flags.m_unk7 = 0;
                if (lbl_1_bss_1A4C != 0x62) {
                    {
                        int place = lbl_1_bss_1A4C;
                        if (place > 0x21) {
                            place = 0x21;
                        }
                        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                        bool isCleared;
                        if (levelKind == 3 || levelKind == 4) {
                            isCleared = true;
                        } else {
                            isCleared = false;
                        }
                        if (!isCleared) {
                            advData->m_levels[lbl_1_bss_1A4C].m_kind = 3;
                            if (lbl_1_bss_1A4C + 1 < 34) {
                                advData->m_mapFlags = lbl_1_rodata_2050[lbl_1_bss_1A4C + 1];
                            }
                        }
                    }
                }
                if (lbl_1_bss_1A4C != 0x62) {
                    if (advData->m_levels[lbl_1_bss_1A4C].m_value < (advData->m_difficultyLevel - 2) / 3) {
                        advData->m_levels[lbl_1_bss_1A4C].m_value = (advData->m_difficultyLevel - 2) / 3;
                    }
                } else {
                    if (g_GameGlobal->m_advData->m_levels[30].m_kind != 3 && g_GameGlobal->m_advData->m_levels[30].m_kind != 4) {
                        advData->m_levels[30].m_kind = 3;
                    }
                    if (g_GameGlobal->m_advData->m_levels[31].m_kind != 3 && g_GameGlobal->m_advData->m_levels[31].m_kind != 4) {
                        advData->m_levels[31].m_kind = 3;
                    }
                    if (g_GameGlobal->m_advData->m_levels[32].m_kind != 3 && g_GameGlobal->m_advData->m_levels[32].m_kind != 4) {
                        advData->m_levels[32].m_kind = 3;
                    }
                    if (g_GameGlobal->m_advData->m_levels[33].m_kind != 3 && g_GameGlobal->m_advData->m_levels[33].m_kind != 4) {
                        advData->m_levels[33].m_kind = 3;
                    }
                    if (advData->m_levels[30].m_value < (advData->m_difficultyLevel - 2) / 3) {
                        for (int i = 30; i < 34; i++) {
                            advData->m_levels[i].m_value = (advData->m_difficultyLevel - 2) / 3;
                        }
                    }
                }
                if (lbl_1_bss_1A4C + 1 < 34) {
                    if (advData->m_levels[lbl_1_bss_1A4C + 1].m_kind == 0) {
                        advData->m_levels[lbl_1_bss_1A4C + 1].m_kind = 1;
                    }
                    unk18 = -1;
                }
                unkC = 0x1C;
                unk21 = 5;
                break;
            case 28:
                for (int i = 0; i < 4; i++) {
                    mode->m_playersInitData[i].m_state = 3;
                }
                advData->m_saveRequest = 0;
                advData->m_itemGenKind = 0;
                advData->unk624 = -1;
                unkC = 0x29;
                unk21 = 2;
                break;
            case 12: {
                unk8 = 8;
                u32 param = lbl_1_rodata_1378[unk10].unk4;
                if (lbl_1_bss_1A48 == (int)((param >> 8) & 0xFF)) {
                    unk10 += param & 0xFF;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            }
            case 13:
                unk8 = 8;
                {
                    int place = lbl_1_bss_1A4C;
                    if (place > 0x21) {
                        place = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (isCleared) {
                        unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                    } else {
                        unk10++;
                    }
                }
                unk21 = 5;
                break;
            case 14:
                unk8 = 8;
                if (advData->unk607_1) {
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 15:
                unk8 = 8;
                if (advData->unk607_0) {
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 16:
                unk8 = 8;
                if (adKeepManager::getInstance()->getGlobalFlag(993)) {
                    adKeepManager::getInstance()->setGlobalFlag(993, false);
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 17:
                unk8 = 8;
                if (adKeepManager::getInstance()->getGlobalFlag(995)) {
                    adKeepManager::getInstance()->setGlobalFlag(995, false);
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 18:
                unk8 = 8;
                if (adKeepManager::getInstance()->getGlobalFlag(997)) {
                    adKeepManager::getInstance()->setGlobalFlag(997, false);
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 19:
                unk8 = 8;
                if ((((g_GameGlobal->m_advData->m_globalFlags[19 / 32] >> (19 % 32)) & 1) || adKeepManager::getInstance()->getGlobalFlag(19)) &&
                    (((g_GameGlobal->m_advData->m_globalFlags[17 / 32] >> (17 % 32)) & 1) || adKeepManager::getInstance()->getGlobalFlag(17)) && !((g_GameGlobal->m_advData->m_globalFlags[940 / 32] >> (940 % 32)) & 1)) {
                    g_GameGlobal->m_advData->m_globalFlags[940 / 32] |= 1 << (940 % 32);
                    setFigureTeamMember();
                    {
                        gmAdvData* figureData = g_GameGlobal->m_advData;
                        std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                        for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                            if (figureData->unk4898[i]) {
                                int kind = i;
                                int figure;
                                if (kind < 0 || kind > 0x2B) {
                                    figure = 0x23;
                                } else {
                                    figure = lbl_1_rodata_D70[kind];
                                }
                                figureData->unk48A0[figure] = true;
                            }
                        }
                    }
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 20:
                unk8 = 8;
                if ((((g_GameGlobal->m_advData->m_globalFlags[25 / 32] >> (25 % 32)) & 1) || adKeepManager::getInstance()->getGlobalFlag(25)) && !((g_GameGlobal->m_advData->m_globalFlags[977 / 32] >> (977 % 32)) & 1)) {
                    g_GameGlobal->m_advData->m_globalFlags[977 / 32] |= 1 << (977 % 32);
                    unk10 += (u8)lbl_1_rodata_1378[unk10].unk4;
                } else {
                    unk10++;
                }
                unk21 = 5;
                break;
            case 21:
                unk8 = 8;
                unk10 += lbl_1_rodata_1378[unk10].unk4;
                unk21 = 5;
                break;
            case 22:
                unk8 = 8;
                lbl_1_bss_1A4C = lbl_1_rodata_1378[unk10].unk4 - 1;
                unk10++;
                unk21 = 5;
                break;
            case 29:
                unk8 = 8;
                if (!((g_GameGlobal->m_advData->m_globalFlags[992 / 32] >> (992 % 32)) & 1)) {
                    advData->m_levels[lbl_1_rodata_1378[unk10].unk4 - 1].m_hidden = 1;
                }
                unk10++;
                unk21 = 5;
                break;
            case 30:
                unk8 = 8;
                if (!((g_GameGlobal->m_advData->m_globalFlags[992 / 32] >> (992 % 32)) & 1)) {
                    advData->m_levels[lbl_1_rodata_1378[unk10].unk4 - 1].m_hidden = 0;
                }
                unk10++;
                unk21 = 5;
                break;
            case 23:
                unk8 = 8;
                if (!lbl_1_bss_1A5C) {
                    setTeamMember(lbl_1_bss_1A4C + 1);
                    {
                        gmAdvData* figureData = g_GameGlobal->m_advData;
                        std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                        for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                            if (figureData->unk4898[i]) {
                                int kind = i;
                                int figure;
                                if (kind < 0 || kind > 0x2B) {
                                    figure = 0x23;
                                } else {
                                    figure = lbl_1_rodata_D70[kind];
                                }
                                figureData->unk48A0[figure] = true;
                            }
                        }
                    }
                } else {
                    setFigureTeamMember();
                    {
                        gmAdvData* figureData = g_GameGlobal->m_advData;
                        std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                        for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                            if (figureData->unk4898[i]) {
                                int kind = i;
                                int figure;
                                if (kind < 0 || kind > 0x2B) {
                                    figure = 0x23;
                                } else {
                                    figure = lbl_1_rodata_D70[kind];
                                }
                                figureData->unk48A0[figure] = true;
                            }
                        }
                    }
                }
                releaseHideElement();
                unk10++;
                unk21 = 5;
                break;
            case 24:
                unk8 = 8;
                {
                    int place = lbl_1_bss_1A4C;
                    if (place > 0x21) {
                        place = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (!isCleared || ((g_GameGlobal->m_advData->m_globalFlags[992 / 32] >> (992 % 32)) & 1)) {
                        if (advData->unk607_3) {
                            advData->unk607_1 = 1;
                        } else {
                            advData->unk607_1 = 0;
                        }
                    }
                }
                unk10++;
                unk21 = 5;
                break;
            case 25:
                unk8 = 8;
                {
                    int place = lbl_1_bss_1A4C;
                    if (place > 0x21) {
                        place = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (!isCleared) {
                        if (unk14 == 0) {
                            advData->unk607_2 = 1;
                        } else {
                            advData->unk607_2 = 0;
                        }
                    }
                }
                unk10++;
                unk21 = 5;
                break;
            case 26:
                unk8 = 8;
                {
                    int place = lbl_1_bss_1A4C;
                    if (place > 0x21) {
                        place = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (!isCleared) {
                        if (unk14 == 0x18) {
                            advData->unk607_0 = 1;
                        } else {
                            advData->unk607_0 = 0;
                        }
                    }
                }
                unk10++;
                unk21 = 5;
                break;
            }
            isLoop = true;
            break;
        case 9: {
            manager->setNextScene("scAdvVisual", 0);
            unk24 = new (Heaps::GlobalMode) muAdvSelchrCResult;
            unk24->m_count = 0;
            if (lbl_1_rodata_1378[unk10].m_movie->m_movieId == 0x67) {
                advData->unk48A8[6].set(0x26);
            }
            if (lbl_1_rodata_1378[unk10].m_movie->m_movieId == 0x74) {
                advData->unk48A8[0].set(0x2B);
                advData->unk4898.set(0x2B);
            }
            int movieId = gmRetHideMovieID((GmMovieID)lbl_1_rodata_1378[unk10].m_movie->m_movieId);
            ((u32*)g_GameGlobal->getMovieAppFlag())[movieId / 32] |= 1 << (movieId % 32);
            scAdvVisual* scene = dynamic_cast<scAdvVisual*>(manager->searchScene("scAdvVisual"));
            scAdvVisual::Param param;
            param.m_movieId = lbl_1_rodata_1378[unk10].m_movie->m_movieId;
            param.m_unk4 = lbl_1_rodata_1378[unk10].m_movie->unk1;
            param.m_unk10 = lbl_1_rodata_1378[unk10].m_movie->unk2;
            param.m_unk14 = lbl_1_rodata_1378[unk10].m_movie->unk4;
            param.m_unk18 = lbl_1_rodata_1378[unk10].m_movie->unk6;
            {
                gmAdvData::PadInfo none;
                gmAdvData::PadInfo info;
                if (g_GameGlobal->m_advData) {
                    info = g_GameGlobal->m_advData->m_padInfo[0];
                } else {
                    none.m_flag.m_isSet = false;
                    none.m_padNo = -1;
                    info = none;
                }
                gmAdvData::PadInfo pad = info;
                param.m_pad1 = pad.m_padNo;
            }
            if (advData->m_flags.m_unk2) {
                {
                    gmAdvData::PadInfo none;
                    gmAdvData::PadInfo info;
                    if (g_GameGlobal->m_advData) {
                        info = g_GameGlobal->m_advData->m_padInfo[1];
                    } else {
                        none.m_flag.m_isSet = false;
                        none.m_padNo = -1;
                        info = none;
                    }
                    gmAdvData::PadInfo pad = info;
                    param.m_pad2 = pad.m_padNo;
                }
            } else {
                param.m_pad2 = -1;
            }
            if (lbl_1_rodata_1378[unk10 + 1].unk0 == 0 || lbl_1_rodata_1378[unk10 + 1].unk0 == 1 ||
                lbl_1_rodata_1378[unk10 + 1].unk0 == 3 || lbl_1_rodata_1378[unk10 + 1].unk0 == 4) {
                param.m_isNextStep = true;
            } else {
                param.m_isNextStep = false;
            }
            if (lbl_1_rodata_1378[unk10 - 1].unk0 == 10) {
                param.m_unk1D = true;
            } else {
                param.m_unk1D = false;
            }
            scene->m_param = param;
            scene->m_result = unk24;
            unk8 = 0xA;
            break;
        }
        case 0xB:
            advData->m_saveRequest = 6;
            manager->setNextScene("scMelee", 0);
            unk8 = 0xD;
            break;
        case 0xE:
            advData->m_saveRequest = 6;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x10;
            break;
        case 0x11:
            manager->setNextScene("scMelee", 0);
            unk8 = 0x12;
            break;
        case 0x13:
            advData->m_saveRequest = 6;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x15;
            break;
        case 0x16:
            advData->m_saveRequest = 6;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x18;
            break;
        case 0x19:
            advData->m_saveRequest = 6;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x1B;
            break;
        case 0xC:
            advData->m_saveRequest = 3;
            advData->m_mode = 0;
            manager->setNextScene("scMelee", 0);
            unk8 = 0xD;
            break;
        case 0xF:
            advData->m_saveRequest = 3;
            advData->m_mode = 3;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x10;
            break;
        case 0x14:
            advData->m_saveRequest = 3;
            advData->m_mode = 2;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x15;
            break;
        case 0x17:
            advData->m_saveRequest = 3;
            advData->m_mode = 1;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x18;
            break;
        case 0x1A:
            advData->m_saveRequest = 3;
            advData->m_mode = 4;
            manager->setNextScene("scMelee", 0);
            unk8 = 0x1B;
            break;
        case 0x1C: {
            int layout = 0;
            if (lbl_1_bss_1A4C == 0x62) {
                layout = 1;
            }
            manager->setNextScene("scAdvResult", layout);
            unk8 = 0x1D;
            resultInit(dynamic_cast<scAdvResult*>(manager->searchScene("scAdvResult")));
            break;
        }
        case 0xA:
            if (unk24->m_count > 0) {
                unk14 = unk24->m_kind[0];
                unk23 = 1;
                advData->unk606_7 = advData->m_flags.m_unk2;
            }
            if (lbl_1_rodata_1378[unk10].m_movie->m_movieId == 0x67) {
                advData->unk48A8[6].reset(0x26);
            }
            if (lbl_1_rodata_1378[unk10].m_movie->m_movieId == 0x74) {
                advData->unk48A8[0].reset(0x2B);
                advData->unk4898.reset(0x2B);
            }
            if (unk14 >= 0 && unk14 < 51) {
                if (unk24->m_count > 0) {
                    int selchKind = unk14;
                    int charKind;
                    if (selchKind == 0x1B) {
                        gmAdvData* advData = g_GameGlobal->m_advData;
                        if (advData->unk4898[0x1D]) {
                            charKind = 0x1D;
                        } else if (advData->unk4898[0x21]) {
                            charKind = 0x21;
                        } else {
                            charKind = 0x1F;
                        }
                    } else {
                        charKind = muMenu::exchangeMuSelchkind2GmCharacterKind(selchKind);
                    }
                    unk14 = charKind;
                }
                lbl_1_bss_1A48 = unk14;
                setSelChar();
            }
            delete unk24;
            isLoop = true;
            unk24 = NULL;
            unk10++;
            unk8 = 8;
            break;
        case 0xD:
        case 0x10:
        case 0x15:
        case 0x18:
        case 0x1B:
            unk8 = 0x2B;
            if (advData->m_saveRequest == 2) {
                unk21 = 1;
                unkC = 0xC;
                advData->m_saveRequest = 0;
                advData->m_flags.m_unk5 = 1;
                advData->m_flags.m_unk6 = 0;
                mode->m_playersInitData[2].m_state = 3;
                mode->m_playersInitData[3].m_state = 3;
                s8 kinds[] = { -1, -1 };
                {
                    int listKind = advData->m_charList.m_kinds[0x25];
                    int listFigure;
                    if (listKind < 0 || listKind > 0x2B) {
                        listFigure = 0x23;
                    } else {
                        listFigure = lbl_1_rodata_D70[listKind];
                    }
                    int playerKind = mode->m_playersInitData[0].m_characterKind;
                    int playerFigure;
                    if (playerKind < 0 || playerKind > 0x2B) {
                        playerFigure = 0x23;
                    } else {
                        playerFigure = lbl_1_rodata_D70[playerKind];
                    }
                    if (listFigure == playerFigure && advData->m_charList.m_kinds[0x25] != mode->m_playersInitData[0].m_characterKind) {
                        kinds[0] = advData->m_charList.m_kinds[0x25];
                    }
                }
                {
                    int listKind = advData->m_charList.m_kinds[0x26];
                    int listFigure;
                    if (listKind < 0 || listKind > 0x2B) {
                        listFigure = 0x23;
                    } else {
                        listFigure = lbl_1_rodata_D70[listKind];
                    }
                    int playerKind = mode->m_playersInitData[1].m_characterKind;
                    int playerFigure;
                    if (playerKind < 0 || playerKind > 0x2B) {
                        playerFigure = 0x23;
                    } else {
                        playerFigure = lbl_1_rodata_D70[playerKind];
                    }
                    if (listFigure == playerFigure && advData->m_charList.m_kinds[0x26] != mode->m_playersInitData[1].m_characterKind) {
                        kinds[1] = advData->m_charList.m_kinds[0x26];
                    }
                }
                if (kinds[0] >= 0) {
                    mode->m_playersInitData[0].m_characterKind = kinds[0];
                }
                if (advData->unk606_7) {
                    if (kinds[1] >= 0) {
                        mode->m_playersInitData[1].m_characterKind = kinds[1];
                    }
                    advData->unk606_5 = 0;
                }
                if ((advData->unk62C & 0xFFFF0000) == 0x2A000000) {
                    u32 area = (advData->unk62C >> 8) & 0xFF;
                    if (area == 1 || area == 2) {
                        unk8 = 0x2B;
                        unkC = 0x1A;
                        unk21 = 7;
                        if (area == 1) {
                            u32 index = advData->unk62C & 0xFF;
                            if (index == 2 || index == 3 || index == 4) {
                                if (advData->m_levels[index + 29].m_kind == 0) {
                                    advData->m_levels[index + 29].m_kind = 2;
                                }
                            }
                        }
                    } else if (area >= 0x28 && area < 0x32) {
                        unkC = 0x14;
                    } else if (area >= 0x32 && area < 0x5A) {
                        unk8 = 0x2B;
                        unkC = 0xF;
                        unk21 = 4;
                    }
                }
                srReportLessRelease("SQ_ADVENTURE_STEP_JUMP. NextStep %08x StartStep %08x \n", advData->unk62C,
                    advData->m_itemGenKind);
                isLoop = true;
                break;
            }
            if (!unk20 && advData->m_flags.m_unk2) {
                advData->unk601 = 0x78;
            }
            if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x16000300 ||
                lbl_1_rodata_1378[unk10].m_step->m_id == 0x16010100) {
                {
                    int place = lbl_1_bss_1A4C;
                    if (place > 0x21) {
                        place = 0x21;
                    }
                    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                    bool isCleared;
                    if (levelKind == 3 || levelKind == 4) {
                        isCleared = true;
                    } else {
                        isCleared = false;
                    }
                    if (!isCleared) {
                        advData->unk4898.reset(0x21);
                    }
                }
            }
            advData->unk624 = -1;
            switch (advData->unk605) {
            case 5:
                adKeepManager::getInstance()->useQuitAdventureTiming();
                setFigureTeamMember();
                {
                    gmAdvData* figureData = g_GameGlobal->m_advData;
                    std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                    for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                        if (figureData->unk4898[i]) {
                            int kind = i;
                            int figure;
                            if (kind < 0 || kind > 0x2B) {
                                figure = 0x23;
                            } else {
                                figure = lbl_1_rodata_D70[kind];
                            }
                            figureData->unk48A0[figure] = true;
                        }
                    }
                }
                unk8 = 0x2D;
                isLoop = true;
                break;
            case 1:
                isLoop = true;
                unk8 = 8;
                unk10++;
                break;
            case 3:
                unkC = 0x27;
                isLoop = true;
                unk21 = 5;
                break;
            case 4:
                unkC = 0x26;
                isLoop = true;
                unk21 = 5;
                adKeepManager::getInstance()->useReturnMapTiming();
                setFigureTeamMember();
                {
                    gmAdvData* figureData = g_GameGlobal->m_advData;
                    std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                    for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                        if (figureData->unk4898[i]) {
                            int kind = i;
                            int figure;
                            if (kind < 0 || kind > 0x2B) {
                                figure = 0x23;
                            } else {
                                figure = lbl_1_rodata_D70[kind];
                            }
                            figureData->unk48A0[figure] = true;
                        }
                    }
                }
                break;
            case 8:
                unkC = 0x26;
                isLoop = true;
                unk21 = 5;
                break;
            case 9:
                unkC = 0x20;
                isLoop = true;
                unk21 = 5;
                break;
            case 6:
                adKeepManager::getInstance()->useQuitAdventureTiming();
                setFigureTeamMember();
                {
                    gmAdvData* figureData = g_GameGlobal->m_advData;
                    std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                    for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                        if (figureData->unk4898[i]) {
                            int kind = i;
                            int figure;
                            if (kind < 0 || kind > 0x2B) {
                                figure = 0x23;
                            } else {
                                figure = lbl_1_rodata_D70[kind];
                            }
                            figureData->unk48A0[figure] = true;
                        }
                    }
                }
                unkC = 0x24;
                isLoop = true;
                unk21 = 5;
                break;
            case 0:
            case 7:
                isLoop = true;
                unk8 = 8;
                unk10++;
                break;
            case 2:
                break;
            }
            break;
        case 0x12: {
            bool isWin = false;
            if (g_GameGlobal->m_resultInfo->m_decisionKind == 2 && !g_GameGlobal->m_resultInfo->m_unk1D) {
                isWin = true;
                switch (lbl_1_bss_1A50) {
                case 0:
                    g_GameGlobal->m_advData->m_globalFlags[994 / 32] |= 1 << (994 % 32);
                    break;
                case 1:
                    g_GameGlobal->m_advData->m_globalFlags[996 / 32] |= 1 << (996 % 32);
                    break;
                case 2:
                    g_GameGlobal->m_advData->m_globalFlags[998 / 32] |= 1 << (998 % 32);
                    break;
                }
            } else if (lbl_1_bss_1A50 >= 0 && lbl_1_bss_1A50 <= 2) {
                u8* count = &advData->unk608[lbl_1_bss_1A50];
                (*count)++;
                if (*count > 4) {
                    *count = 4;
                }
            }
            setHideTeamMember();
            {
                gmAdvData* figureData = g_GameGlobal->m_advData;
                std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                    if (figureData->unk4898[i]) {
                        int kind = i;
                        int figure;
                        if (kind < 0 || kind > 0x2B) {
                            figure = 0x23;
                        } else {
                            figure = lbl_1_rodata_D70[kind];
                        }
                        figureData->unk48A0[figure] = true;
                    }
                }
            }
            releaseHideElement();
            int num = 1;
            if (isWin) {
                num = 2;
            }
            for (int i = 0; i < num; i++) {
                gmStageData::ItemCollection* items = &(&g_GameGlobal->m_stageData->m_itemCollection)[i];
                int itemNum = items->m_num;
                for (int j = 0; j < itemNum; j++) {
                    adKeepRareItem entry;
                    entry.unk0 = items->m_kinds[j];
                    entry.unk4 = (u16)items->m_variations[j];
                    entry.unk8 = true;
                    entry.unk9 = false;
                    fn_8015A434(adKeepManager::getInstance(), &entry);
                }
            }
            isLoop = true;
            gmStageData* stageData = g_GameGlobal->m_stageData;
            for (int i = 0; i < 4; i++) {
                (&stageData->m_itemCollection)[i].m_num = 0;
            }
            g_GameGlobal->m_modeMelee->m_meleeInitData.m_0x5a_4 = false;
            unk8 = 8;
            unk10++;
            break;
        }
        case 0x1D:
            isLoop = true;
            unk8 = 8;
            unk10++;
            adKeepManager::getInstance()->useStageClearOutTiming();
            setFigureTeamMember();
            {
                gmAdvData* figureData = g_GameGlobal->m_advData;
                std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                    if (figureData->unk4898[i]) {
                        int kind = i;
                        int figure;
                        if (kind < 0 || kind > 0x2B) {
                            figure = 0x23;
                        } else {
                            figure = lbl_1_rodata_D70[kind];
                        }
                        figureData->unk48A0[figure] = true;
                    }
                }
            }
            releaseHideElement();
            break;
        case 0x1F:
            {
                int place = lbl_1_bss_1A4C;
                if (place > 0x21) {
                    place = 0x21;
                }
                int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                bool isCleared;
                if (levelKind == 3 || levelKind == 4) {
                    isCleared = true;
                } else {
                    isCleared = false;
                }
                if (!isCleared) {
                    {
                        gmAdvData* advData = g_GameGlobal->m_advData;
                        advData->m_charList.m_num = 0;
                        advData->m_charList.m_index = 0;
                        for (int i = 0; i < 3; i++) {
                            advData->m_charList._2[i] = -1;
                        }
                        for (int i = 0; i < 2; i++) {
                            g_GameGlobal->m_advData->_4922[i] = -1;
                        }
                        for (int i = 0; i < 0x27; i++) {
                            ((s8*)advData->m_charList.m_kinds)[i] = -1;
                        }
                        g_GameGlobal->m_advData->unk5FA = 0;
                        g_GameGlobal->m_advData->_5FB = 0;
                        for (int i = 0; i < 99; i++) {
                            gmAdvData* advData = getAdvData();
                            gmAdvData::Slot* slot = &advData->m_slots[i];
                            slot->m_id = -1;
                            slot->m_value = 0xFF;
                        }
                        advData->unk606_6 = 0;
                        advData->unk606_5 = 1;
                        advData->_607[0] |= 0x30;
                    }
                    unk14 = lbl_1_rodata_1378[unk10].unk4;
                    {
                        int kind;
                        gmAdvData::CharList* charList;
                        gmAdvData* listData;
                        kind = unk14;
                        listData = g_GameGlobal->m_advData;
                        charList = &listData->m_charList;
                        charList->m_kinds[charList->m_num++] = kind;
                        listData->m_slots[(s8)listData->unk5FA].m_id = 0;
                        listData->m_slots[(s8)listData->unk5FA].m_value = kind;
                        listData->unk5FA++;
                        listData->_5FB++;
                    }
                    gmAdvData* advData = g_GameGlobal->m_advData;
                    if (advData->m_flags.m_unk2) {
                        advData->m_charList.m_kinds[1] = unk14;
                    }
                    unk23 = 1;
                    advData->unk606_7 = advData->m_flags.m_unk2;
                }
            }
            isLoop = true;
            unk8 = 8;
            unk10++;
            break;
        case 0x20:
            {
                gmAdvData* figureData = g_GameGlobal->m_advData;
                std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                    if (figureData->unk4898[i]) {
                        int kind = i;
                        int figure;
                        if (kind < 0 || kind > 0x2B) {
                            figure = 0x23;
                        } else {
                            figure = lbl_1_rodata_D70[kind];
                        }
                        figureData->unk48A0[figure] = true;
                    }
                }
            }
            advData->m_flags.m_unk4 = 0;
            manager->setNextScene("scAdvSeal", 0);
            unk8 = 0x21;
            break;
        case 0x21:
            unk8 = 0x2B;
            if (advData->m_flags.m_unk4) {
                unkC = 0x26;
            } else {
                unkC = 6;
            }
            isLoop = true;
            advData->m_flags.m_unk4 = 0;
            unk21 = 5;
            break;
        case 0x22:
            calculateClearPercent();
            manager->setNextScene("scAdvSave", 0);
            unk8 = 0x23;
            break;
        case 0x23:
            unk8 = 0x2B;
            isLoop = true;
            unkC = 6;
            unk21 = 5;
            break;
        case 0x29:
            adKeepManager::getInstance()->useGameEndingTiming();
            advData->unk4898.set(0x2B);
            manager->setNextScene("scAdvEnding", 0);
            unk8 = 0x2A;
            break;
        case 0x2A:
            g_GameGlobal->m_advData->m_globalFlags[992 / 32] |= 1 << (992 % 32);
            setTeamMember(30);
            releaseHideElement();
            unk8 = 0x2B;
            isLoop = true;
            unkC = 0x24;
            unk21 = 5;
            break;
        case 0x24:
            calculateClearPercent();
            manager->setNextScene("scAdvSave", 0);
            unk8 = 0x25;
            break;
        case 0x25:
            unk8 = 0x2D;
            isLoop = true;
            break;
        case 0x26:
            calculateClearPercent();
            if (advData->m_flags.m_unk7) {
                manager->setNextScene("scAdvSave", 2);
            } else {
                manager->setNextScene("scAdvSave", 1);
            }
            unk8 = 6;
            break;
        case 0x27: {
            manager->setNextScene("scAdvGameover", 0);
            unk8 = 0x28;
            adKeepManager::getInstance()->useGameOverInTiming();
            scAdvGameover* scene = dynamic_cast<scAdvGameover*>(manager->searchScene("scAdvGameover"));
            bool isFirst = false;
            if (lbl_1_bss_1A4C == 0) {
                int place = lbl_1_bss_1A4C;
                if (place > 0x21) {
                    place = 0x21;
                }
                int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
                bool isCleared;
                if (levelKind == 3 || levelKind == 4) {
                    isCleared = true;
                } else {
                    isCleared = false;
                }
                if (!isCleared) {
                    isFirst = true;
                }
            }
            if (isFirst) {
                scene->unkC = false;
            } else {
                scene->unkC = true;
            }
            for (u32 i = 0; i < adKeepManager::getInstance()->getAdGotRareItemNum(); i++) {
                adKeepRareItem* item = adKeepManager::getInstance()->getAdGotRareItem(i);
                if (item->unk0 == 0x17) {
                    u32 num = item->unk8;
                    u32 kind = item->unk4;
                    for (u32 j = 0; j < num; j++) {
                        scene->unk10.pushBack(kind);
                    }
                }
                if (item->unk0 == 0x33) {
                    u32 num = item->unk8;
                    u32 kind = item->unk4;
                    for (u32 j = 0; j < num; j++) {
                        scene->unk24.pushBack(kind);
                    }
                }
                if (item->unk0 == 0xB) {
                    u32 num = item->unk8;
                    u32 kind = item->unk4;
                    for (u32 j = 0; j < num; j++) {
                        scene->unk38.pushBack(kind);
                    }
                }
            }
            for (u32 i = 0; i < adKeepManager::getInstance()->getAdLostRareItemNum(); i++) {
                adKeepRareItem* item = adKeepManager::getInstance()->getAdLostRareItem(i);
                if (item->unk0 == 0x17) {
                    for (int j = 0; j < item->unk8; j++) {
                        scene->unk4C.pushBack(item->unk4);
                    }
                }
                if (item->unk0 == 0x33) {
                    for (int j = 0; j < item->unk8; j++) {
                        scene->unk60.pushBack(item->unk4);
                    }
                }
            }
            for (int i = 0; i < 3; i++) {
                u8 kind = advData->_4925[i];
                if (kind != 0x3E) {
                    u16 figure;
                    if (kind == 4) {
                        figure = 0x2F;
                    } else {
                        figure = gmGetFigureIDfromChKind(kind);
                    }
                    scene->unk74.pushBack(figure);
                }
            }
            break;
        }
        case 0x28:
            switch (manager->unk1) {
            case 0:
                advData->unk606_6 = 0;
                advData->unk606_5 = 1;
                advData->_607[0] |= 0x30;
                unk21 = 1;
                unk23 = 1;
                advData->unk606_7 = advData->m_flags.m_unk2;
                setAdventureCondition();
                if (advData->unk628 == -1) {
                    switch (advData->m_mode) {
                    case 0:
                        unkC = 0xB;
                        break;
                    case 1:
                        unkC = 0x16;
                        break;
                    case 2:
                        unkC = 0x13;
                        break;
                    case 3:
                        unkC = 0xE;
                        unk21 = 4;
                        break;
                    case 4:
                        unkC = 0x19;
                        break;
                    }
                } else {
                    switch (advData->m_mode) {
                    case 0:
                        unkC = 0xC;
                        break;
                    case 1:
                        unkC = 0x17;
                        break;
                    case 2:
                        unkC = 0x14;
                        break;
                    case 3:
                        unkC = 0xF;
                        unk21 = 4;
                        break;
                    case 4:
                        unkC = 0x1A;
                        break;
                    }
                }
                unk8 = 0x2B;
                isLoop = true;
                break;
            case 1:
                unk8 = 0x2B;
                isLoop = true;
                unkC = 0x26;
                unk21 = 5;
                break;
            case 2:
                unk8 = 0x2B;
                isLoop = true;
                unkC = 0x24;
                unk21 = 5;
                break;
            case 3:
                unk8 = 0x2D;
                isLoop = true;
                break;
            }
            if (manager->unk1 == 0) {
                adKeepManager::getInstance()->useGameOverOutTimingContinue();
            } else {
                adKeepManager::getInstance()->useGameOverOutTiming();
                setFigureTeamMember();
                {
                    gmAdvData* figureData = g_GameGlobal->m_advData;
                    std::fill_n((u32*)&figureData->unk48A0, 2, lbl_1_data_7F20);
                    for (u32 i = 0; i < figureData->unk4898.size(); i++) {
                        if (figureData->unk4898[i]) {
                            int kind = i;
                            int figure;
                            if (kind < 0 || kind > 0x2B) {
                                figure = 0x23;
                            } else {
                                figure = lbl_1_rodata_D70[kind];
                            }
                            figureData->unk48A0[figure] = true;
                        }
                    }
                }
            }
            break;
        case 0x2B:
            if (unk21 != unk22 || unk21 == 0 || unk21 == 1 || unk21 == 4 || unk21 == 6 || unk21 == 7) {
                if (unk21 == 5) {
                    u8 kind = mode->m_playersInitData[0].m_characterKind;
                    if (kind == 0xE || kind == 0xF || kind == 3 || kind == 4 || kind == 0x1F || kind == 0x21 ||
                        kind == 0x1D) {
                        mode->m_playersInitData[0].m_state = 3;
                    }
                    kind = mode->m_playersInitData[1].m_characterKind;
                    if (kind == 0xE || kind == 0xF || kind == 3 || kind == 4 || kind == 0x1F || kind == 0x21 ||
                        kind == 0x1D) {
                        mode->m_playersInitData[1].m_state = 3;
                    }
                }
                if (lbl_1_bss_1A54 != -1 && unk21 == 1 && unk22 == 4) {
                    advData->m_itemGenKind = lbl_1_bss_1A58;
                    lbl_1_bss_1A58 = -1;
                } else {
                    lbl_1_bss_1A54 = -1;
                    lbl_1_bss_1A58 = -1;
                }
                manager->setNextScene("scMemoryChange", unk21);
                unk22 = unk21;
            } else {
                isLoop = true;
            }
            unk8 = 0x2C;
            break;
        case 0x2C:
            unk8 = unkC;
            if (lbl_1_bss_1A54 != -1) {
                advData->m_itemGenKind = lbl_1_bss_1A54;
                lbl_1_bss_1A54 = -1;
            }
            isLoop = true;
            break;
        case 0x2D:
            releaseHideElement();
            calculateClearPercent();
            if (advData->m_flags.m_unk7) {
                manager->setNextScene("scAdvSave", 2);
            } else {
                manager->setNextScene("scAdvSave", 1);
            }
            unk8 = 0x2E;
            break;
        case 0x2E:
            releaseHideElement();
            for (int i = 0; i < 4; i++) {
                mode->m_playersInitData[i].m_state = 3;
            }
            manager->setNextSequence("sqPrizeCheck", 8);
            advData->unk624 = -1;
            lbl_805A01D8->m_category = 45;
            if (isTimeCounted) {
                // The play time in whole frames, as in adAutoSave::init.
                gmAdvData* timeData = g_GameGlobal->m_advData;
                if (!timeData->m_flags.m_unk1 && !timeData->m_flags.m_unk0) {
                    s64 playTicks = timeData->m_playTicks;
                    s64 totalTicks = timeData->m_totalTicks;
                    s64 now = OSGetTime();
                    gmAdvData* stampData = g_GameGlobal->m_advData;
                    s64 playElapsed = now - stampData->m_playStamp;
                    s64 totalElapsed = now - stampData->m_totalStamp;
                    playElapsed -= playElapsed % (OS_TIME_SPEED / 60);
                    totalElapsed -= totalElapsed % (OS_TIME_SPEED / 60);
                    if (!stampData->m_flags.m_unk3) {
                        totalElapsed = 0;
                    }
                    totalElapsed += playElapsed;
                    playTicks += playElapsed;
                    totalTicks += totalElapsed;
                    s64 limit = (s64)OS_TIME_SPEED * 3599999;
                    if (playTicks > limit) {
                        playTicks = limit;
                    }
                    if (totalTicks > limit) {
                        totalTicks = limit;
                    }
                    stampData->m_playTicks = playTicks;
                    g_GameGlobal->m_advData->m_totalTicks = totalTicks;
                    g_GameGlobal->m_advData->m_playFrames += playElapsed / (OS_TIME_SPEED / 60);
                    g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
                    if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
                        g_GameGlobal->m_advData->m_playFrames = 2159996400U;
                    }
                    if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
                        g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
                    }
                    g_GameGlobal->m_advData->m_playStamp = OSGetTime();
                    g_GameGlobal->m_advData->m_totalStamp = OSGetTime();
                }
                g_GameGlobal->m_record->m_advTimeCount = advData->m_playFrames;
                g_GameGlobal->m_record->m_advTimeTotal = advData->m_playFramesTotal;
            }
            unk8 = 0;
            break;
        }
    }
}

void sqAdventure::exit() {
    if (unk24 != NULL) {
        delete unk24;
        unk24 = NULL;
    }
    if (unk28 != NULL) {
        delete unk28;
        unk28 = NULL;
    }
    g_GameGlobal->m_modeMelee->m_meleeInitData.m_0x5a_4 = false;
}

void gmInitMeleeDataDefault(gmMeleeInitData* melee);
extern "C" void fn_800515E8();
extern "C" void fn_80051680();
extern "C" gmItSwitch* fn_80056064(u32 challenger);
extern "C" void* memset(void*, int, size_t);
extern "C" void fn_8010F960(u16 stageKind, u8* subStageKind, u32* stageData, u32 stageParam);

// Sets up what only some of the steps need: the fighters and the computer level of the shadow bug fights, the second
// fighter of others and the team of the last ones.
void sqAdventure::setAdventureConditionSpecial() {
    int level;
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmAdvData* advData = g_GameGlobal->m_advData;
    advData->m_charList._2[0] = -1;
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010100 || lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010200) {
        if (!advData->m_flags.m_unk2) {
            int place;
            s8 kind = advData->m_charList.m_kinds[1];
            place = lbl_1_bss_1A4C;
            if (place > 0x21) {
                place = 0x21;
            }
            int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
            bool isCleared;
            if (levelKind == 3 || levelKind == 4) {
                isCleared = true;
            } else {
                isCleared = false;
            }
            if (!isCleared) {
                if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010100) {
                    if (mode->m_playersInitData[0].m_characterKind == 2) {
                        kind = 5;
                    } else {
                        kind = 2;
                    }
                } else if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010200) {
                    kind = mode->m_playersInitData[0].m_characterKind == 0 ? 0x19 : 0;
                }
                gmAdvData* advData = g_GameGlobal->m_advData;
                if ((s8)advData->unk5FA < 0x62) {
                    advData->m_slots[(s8)advData->unk5FA].m_id = 1;
                    advData->m_slots[(s8)advData->unk5FA].m_value = 0xFF;
                    advData->unk5FA++;
                }
            } else {
                if (advData->m_charList.m_num <= 1) {
                    kind = advData->m_charList.m_kinds[0];
                }
            }
            advData->m_charList._2[0] = kind;
            u8 cpuRanks[] = { 0x5A, 0x5A, 0x5A, 0x50, 0x50, 0x50, 0x46, 0x46, 0x46, 0x3C, 0x3C, 0x3C, 0x32, 0x32, 0x32 };
            u16 attacks[] = { 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12 };
            u16 defenses[] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
            float attackReactions[] = { 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f };
            float damageReactions[] = { 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f };
            int min = g_GameGlobal->m_advData->m_difficultyLevel - 5;
            level = g_GameGlobal->m_advData->m_difficultyLevel - g_GameGlobal->m_advData->unk4916;
            if (level < min) {
                level = min;
            }
            if (level < 0) {
                level = 0;
            }
            if (level > 0xE) {
                level = 0xE;
            }
            u8 index = level;
            mode->m_playersInitData[1].m_cpuType = 0;
            mode->m_playersInitData[1].m_cpuRank = cpuRanks[index];
            mode->m_playersInitData[1].m_glowAttack = attacks[index];
            mode->m_playersInitData[1].m_glowDefense = defenses[index];
            mode->m_playersInitData[1].m_attackReactionMul = attackReactions[index];
            mode->m_playersInitData[1].m_damageReactionMul = damageReactions[index];
        }
    }
    advData->m_charList._2[1] = -1;
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x01000100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (!isCleared) {
            if (mode->m_playersInitData[0].m_characterKind == 0) {
                advData->m_charList._2[1] = 6;
            } else {
                advData->m_charList._2[1] = 0;
            }
        } else if (advData->unk607_2) {
            advData->m_charList._2[1] = 6;
        } else {
            advData->m_charList._2[1] = 0;
        }
    }
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x1F010100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (!isCleared) {
            if (mode->m_playersInitData[0].m_characterKind == 0x24) {
                advData->m_charList._2[1] = 0x18;
            } else {
                advData->m_charList._2[1] = 0x24;
            }
        } else if (advData->unk607_0) {
            advData->m_charList._2[1] = 0x24;
        } else {
            advData->m_charList._2[1] = 0x18;
        }
    }
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x16000300 || lbl_1_rodata_1378[unk10].m_step->m_id == 0x16010100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (!isCleared) {
            advData->unk4898.set(0x21);
        }
    }
    advData->_4922[0] = -1;
    advData->_4922[1] = -1;
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x16010100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (isCleared) {
            for (int i = 0; i < advData->m_charList.m_num; i++) {
                if (advData->m_charList.m_kinds[i] == 0x1F || advData->m_charList.m_kinds[i] == 0x21 || advData->m_charList.m_kinds[i] == 0x1D) {
                    advData->_4922[0] = 2;
                }
            }
        }
    }
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x1C010100) {
        advData->_4922[0] = 3;
        advData->_4922[1] = 3;
    }
}

// Sets up the next fight of the script: the players from the list of fighters, and the stage step.
void sqAdventure::setAdventureCondition() {
    gmGlobalModeMelee* mode = g_GameGlobal->getGlobalVsMeleeCondition();
    gmAdvData* advData = getAdvData();
    int command = lbl_1_rodata_1378[unk10].unk0;
    mode->m_meleeInitData.m_gameMode = 6;
    mode->m_meleeInitData.m_gameRule = 0;
    mode->m_meleeInitData.m_numPlayers = 1;
    mode->m_meleeInitData.m_0x1_0 = false;
    mode->m_meleeInitData.m_0x2_7 = false;
    mode->m_meleeInitData.m_0x2_1 = false;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = true;
    mode->m_meleeInitData.m_0x7C_5 = 0;
    mode->m_meleeInitData.m_0x7E = 0;
    mode->m_meleeInitData.m_0x80 = 0;
    mode->m_meleeInitData.m_0x81 = 0;
    lbl_1_bss_1A54 = -1;
    lbl_1_bss_1A58 = -1;
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010100 || lbl_1_rodata_1378[unk10].m_step->m_id == 0x10010200 ||
        lbl_1_rodata_1378[unk10].m_step->m_id == 0x10020100) {
        unk23 = 1;
        advData->unk606_7 = advData->m_flags.m_unk2;
    }
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x16000300 || lbl_1_rodata_1378[unk10].m_step->m_id == 0x16010100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (!isCleared) {
            if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x16000300 || unk23) {
                if (advData->m_charList.m_kinds[0] == 0x1F) {
                    advData->m_charList.m_kinds[0] = 0x21;
                }
                if (advData->m_charList.m_kinds[1] == 0x1F) {
                    advData->m_charList.m_kinds[1] = 0x21;
                }
                if (advData->m_charList.m_kinds[0x25] == 0x1F) {
                    advData->m_charList.m_kinds[0x25] = 0x21;
                }
                if (advData->m_charList.m_kinds[0x26] == 0x1F) {
                    advData->m_charList.m_kinds[0x26] = 0x21;
                }
                if (advData->m_slots[0].m_id == 0 && advData->m_slots[0].m_value == 0x1F) {
                    advData->m_slots[0].m_value = 0x21;
                }
                if (advData->m_slots[1].m_id == 0 && advData->m_slots[1].m_value == 0x1F) {
                    advData->m_slots[1].m_value = 0x21;
                }
            }
        }
    }
    s8 kinds[] = { -1, -1 };
    if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x08030100 || lbl_1_rodata_1378[unk10].m_step->m_id == 0x16010100) {
        int place = lbl_1_bss_1A4C;
        if (place > 0x21) {
            place = 0x21;
        }
        int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
        bool isCleared;
        if (levelKind == 3 || levelKind == 4) {
            isCleared = true;
        } else {
            isCleared = false;
        }
        if (!isCleared) {
            if (!unk23) {
                if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x08030100) {
                    s8 kind = advData->m_charList.m_kinds[0];
                    if (advData->m_charList.m_kinds[0x25] != kind) {
                        advData->m_charList.m_kinds[0] = advData->m_charList.m_kinds[1];
                        advData->m_charList.m_kinds[1] = kind;
                        unk14 = advData->m_charList.m_kinds[0];
                    }
                } else {
                    s8 kind = advData->m_charList.m_kinds[0];
                    bool isSwap = false;
                    if (kind == 0x1F || kind == 0x21) {
                        if (advData->m_charList.m_kinds[0x25] != 0x1F && advData->m_charList.m_kinds[0x25] != 0x21) {
                            isSwap = true;
                        }
                    } else {
                        if (advData->m_charList.m_kinds[0x25] != 0x1B) {
                            isSwap = true;
                        }
                    }
                    if (isSwap) {
                        advData->m_charList.m_kinds[0] = advData->m_charList.m_kinds[1];
                        advData->m_charList.m_kinds[1] = kind;
                        unk14 = advData->m_charList.m_kinds[0];
                    }
                    kinds[0] = advData->m_charList.m_kinds[0x25];
                    if (advData->unk606_7) {
                        kinds[1] = advData->m_charList.m_kinds[0x26];
                        if (advData->m_charList.m_kinds[1] == 0x21) {
                            advData->m_charList.m_kinds[1] = 0x1F;
                        }
                    }
                }
            }
            unk23 = 1;
            advData->unk606_7 = advData->m_flags.m_unk2;
        }
    }
    unk20 = advData->m_flags.m_unk2;
    if (advData->unk606_7) {
        mode->m_meleeInitData.m_numPlayers = 2;
    }
    bool isNew = false;
    if (unk23) {
        isNew = true;
    }
    unk23 = 0;
    if (isNew) {
        gmPlayerInitData* players = mode->m_playersInitData;
        for (int i = 0; i < 7; i++) {
            gmInitPlayerDataDefault(&players[i], i);
            mode->m_playersInitData[i].m_characterKind = 0;
            mode->m_playersInitData[i].m_state = 3;
            mode->m_playersInitData[i].m_teamNo = 0;
            mode->m_playersInitData[i].m_colorFileNo = 0;
            mode->m_playersInitData[i].m_colorNo = 0;
            mode->m_playersInitData[i].m_0x1B_3 = false;
            mode->m_playersInitData[i].m_isStamina = false;
            mode->m_playersInitData[i].m_0x20 = 0;
            mode->m_playersInitData[i].m_startDamage = 0;
            mode->m_playersInitData[i].m_0x9 = 0;
            mode->m_playersInitData[i].m_startPointIdx = i;
            mode->m_playersInitData[i].m_glowAttack = 12;
            mode->m_playersInitData[i].m_glowDefense = 8;
            mode->m_playersInitData[i].m_scale = 1.0f;
            mode->m_playersInitData[i].m_isRebirthXlu = false;
            mode->m_playersInitData[i].m_playerId = i;
        }
        restartStcok();
        {
            gmAdvData* stockData = g_GameGlobal->m_advData;
            if ((s8)stockData->unk5FA > 0) {
                for (int i = 0; i < (s8)stockData->unk5FA - 1; i++) {
                    stockData->m_slots[i].m_id = stockData->m_slots[i + 1].m_id;
                    stockData->m_slots[i].m_value = stockData->m_slots[i + 1].m_value;
                }
                gmAdvData::Slot* slot = &stockData->m_slots[(s8)stockData->unk5FA - 1];
                slot->m_id = -1;
                slot->m_value = 0xFF;
                stockData->unk5FA--;
            }
        }
        {
            gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
            u8 index = list->m_index;
            list->m_index = index >= list->m_num ? 0 : index;
            if (g_GameGlobal->m_advData->unk606_7) {
                const int& figure = 0x23;
                int nextKind = list->m_kinds[list->m_index];
                int nextFigure;
                if (nextKind < 0 || nextKind > 0x2B) {
                    nextFigure = 0x23;
                } else {
                    nextFigure = lbl_1_rodata_D70[nextKind];
                }
                if (figure == nextFigure) {
                    const u8& last = list->m_index;
                    u8 nextIndex = last + 1;
                    list->m_index = nextIndex >= list->m_num ? 0 : nextIndex;
                }
            }
            s8 next = list->m_kinds[list->m_index++];
            players->m_characterKind = next;
        }
        if (unk14 > 0) {
            players->m_characterKind = unk14;
        }
        if (kinds[0] >= 0) {
            players->m_characterKind = kinds[0];
        }
        mode->m_playersInitData[0].m_state = 0;
        mode->m_playersInitData[0].m_nameIndex = advData->m_nameIndex;
        if (mode->m_playersInitData[0].m_nameIndex != 0x78) {
            g_GameGlobal->getNameUTF16(mode->m_playersInitData[0].m_nameIndex, mode->m_playersInitData[0].m_name);
        }
        gmAdvData::PadInfo pad;
        gmAdvData::PadInfo none;
        gmAdvData::PadInfo info;
        if (g_GameGlobal->m_advData) {
            info = g_GameGlobal->m_advData->m_padInfo[0];
        } else {
            none.m_flag.m_isSet = false;
            none.m_padNo = -1;
            info = none;
        }
        pad = info;
        mode->m_playersInitData[0].m_controllerNo = pad.m_padNo + 1;
    }
    setAdventureConditionSpecial();
    if (isNew) {
        if (advData->m_charList._2[0] != -1) {
            bool isTaken;
            gmAdvData* stockData = g_GameGlobal->m_advData;
            if ((s8)stockData->unk5FA > 0) {
                for (int i = 0; i < (s8)stockData->unk5FA - 1; i++) {
                    stockData->m_slots[i].m_id = stockData->m_slots[i + 1].m_id;
                    stockData->m_slots[i].m_value = stockData->m_slots[i + 1].m_value;
                }
                gmAdvData::Slot* slot = &stockData->m_slots[(s8)stockData->unk5FA - 1];
                slot->m_id = -1;
                slot->m_value = 0xFF;
                stockData->unk5FA--;
                isTaken = true;
            } else {
                isTaken = false;
            }
            if (isTaken == true) {
                mode->m_playersInitData[1].m_characterKind = advData->m_charList._2[0];
                if (advData->unk606_7) {
                    mode->m_playersInitData[1].m_state = 0;
                } else {
                    mode->m_playersInitData[1].m_0x1C_5 = true;
                    mode->m_playersInitData[1].m_state = 1;
                }
                gmAdvData::PadInfo pad;
                gmAdvData::PadInfo none;
                gmAdvData::PadInfo info;
                if (g_GameGlobal->m_advData) {
                    info = g_GameGlobal->m_advData->m_padInfo[1];
                } else {
                    none.m_flag.m_isSet = false;
                    none.m_padNo = -1;
                    info = none;
                }
                pad = info;
                mode->m_playersInitData[1].m_controllerNo = pad.m_padNo + 1;
            }
        } else if (advData->unk606_7) {
            bool isTaken;
            gmAdvData* stockData = g_GameGlobal->m_advData;
            if ((s8)stockData->unk5FA > 0) {
                for (int i = 0; i < (s8)stockData->unk5FA - 1; i++) {
                    stockData->m_slots[i].m_id = stockData->m_slots[i + 1].m_id;
                    stockData->m_slots[i].m_value = stockData->m_slots[i + 1].m_value;
                }
                gmAdvData::Slot* slot = &stockData->m_slots[(s8)stockData->unk5FA - 1];
                slot->m_id = -1;
                slot->m_value = 0xFF;
                stockData->unk5FA--;
                isTaken = true;
            } else {
                isTaken = false;
            }
            if (isTaken == true) {
                {
                    gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
                    u8 index = list->m_index;
                    list->m_index = index >= list->m_num ? 0 : index;
                    if (g_GameGlobal->m_advData->unk606_7) {
                        const int& figure = 0x23;
                int nextKind = list->m_kinds[list->m_index];
                        int nextFigure;
                        if (nextKind < 0 || nextKind > 0x2B) {
                            nextFigure = 0x23;
                        } else {
                            nextFigure = lbl_1_rodata_D70[nextKind];
                        }
                        if (figure == nextFigure) {
                            const u8& last = list->m_index;
                    u8 nextIndex = last + 1;
                            list->m_index = nextIndex >= list->m_num ? 0 : nextIndex;
                        }
                    }
                    s8 next = list->m_kinds[list->m_index++];
                    mode->m_playersInitData[1].m_characterKind = next;
                }
                if (kinds[1] >= 0) {
                    mode->m_playersInitData[1].m_characterKind = kinds[1];
                }
                mode->m_playersInitData[1].m_state = 0;
                mode->m_playersInitData[1].m_nameIndex = advData->unk601;
                if (mode->m_playersInitData[1].m_nameIndex != 0x78) {
                    g_GameGlobal->getNameUTF16(mode->m_playersInitData[1].m_nameIndex, mode->m_playersInitData[1].m_name);
                }
                gmAdvData::PadInfo pad;
                gmAdvData::PadInfo none;
                gmAdvData::PadInfo info;
                if (g_GameGlobal->m_advData) {
                    info = g_GameGlobal->m_advData->m_padInfo[1];
                } else {
                    none.m_flag.m_isSet = false;
                    none.m_padNo = -1;
                    info = none;
                }
                pad = info;
                mode->m_playersInitData[1].m_controllerNo = pad.m_padNo + 1;
            }
        }
        int num = advData->m_charList.m_num;
        if (num > 3) {
            num = 3;
        }
        for (int i = 0; i < 3; i++) {
            advData->_4925[i] = 0x3E;
        }
        for (int i = 0; i < num; i++) {
            advData->_4925[i] = advData->m_charList.m_kinds[i];
        }
    } else {
        mode->m_playersInitData[0].m_state = 0;
        if (advData->unk606_7) {
            mode->m_playersInitData[1].m_state = 0;
        } else {
            mode->m_playersInitData[1].m_state = 3;
        }
        mode->m_playersInitData[0].m_0x9 = 0;
        mode->m_playersInitData[1].m_0x9 = 0;
        for (int i = 2; i < 7; i++) {
            gmInitPlayerDataDefault(&mode->m_playersInitData[i], i);
            mode->m_playersInitData[i].m_characterKind = 0;
            mode->m_playersInitData[i].m_state = 3;
        }
        {
            s8 listKind = advData->m_charList.m_kinds[0x25];
            int listFigure;
            if (listKind < 0 || listKind > 0x2B) {
                listFigure = 0x23;
            } else {
                listFigure = lbl_1_rodata_D70[listKind];
            }
            int playerKind = mode->m_playersInitData[0].m_characterKind;
            int playerFigure;
            if (playerKind < 0 || playerKind > 0x2B) {
                playerFigure = 0x23;
            } else {
                playerFigure = lbl_1_rodata_D70[playerKind];
            }
            if (listFigure == playerFigure && advData->m_charList.m_kinds[0x25] != mode->m_playersInitData[0].m_characterKind) {
                kinds[0] = advData->m_charList.m_kinds[0x25];
            }
        }
        {
            s8 listKind = advData->m_charList.m_kinds[0x26];
            int listFigure;
            if (listKind < 0 || listKind > 0x2B) {
                listFigure = 0x23;
            } else {
                listFigure = lbl_1_rodata_D70[listKind];
            }
            int playerKind = mode->m_playersInitData[1].m_characterKind;
            int playerFigure;
            if (playerKind < 0 || playerKind > 0x2B) {
                playerFigure = 0x23;
            } else {
                playerFigure = lbl_1_rodata_D70[playerKind];
            }
            if (listFigure == playerFigure && advData->m_charList.m_kinds[0x26] != mode->m_playersInitData[1].m_characterKind) {
                kinds[1] = advData->m_charList.m_kinds[0x26];
            }
        }
        if (kinds[0] >= 0) {
            mode->m_playersInitData[0].m_characterKind = kinds[0];
        }
        if (advData->unk606_7 && kinds[1] >= 0) {
            mode->m_playersInitData[1].m_characterKind = kinds[1];
        }
    }
    u8 flags = 0;
    if (!advData->unk4898[0x21]) {
        flags |= 2;
    }
    if (!advData->unk4898[0x1D]) {
        flags |= 4;
    }
    mode->m_playersInitData[0]._0x4C[0] = flags;
    mode->m_playersInitData[1]._0x4C[0] = flags;
    mode->m_meleeInitData.m_stageKind = 0x3D;
    advData->unk5F8 = 0x3D;
    if (command == 1 || command == 3) {
        mode->m_meleeInitData.m_timeLimitFrames = 0x1C20;
        advData->unk61C = 0x1C20;
    }
    lbl_1_bss_1A58 = advData->m_itemGenKind;
    advData->m_itemGenKind = lbl_1_rodata_1378[unk10].m_step->m_id;
    srReportLessMastar("index:%d startStepId:0x%08x jumpId:0x%08x \n", unk10, lbl_1_rodata_1378[unk10].m_step->m_id, advData->unk628);
    advData->unk624 = advData->m_itemGenKind;
    lbl_1_bss_1A54 = advData->m_itemGenKind;
    advData->unk62C = 0;
    advData->unk607_3 = 0;
    advData->m_flags.m_unk0 = 0;
    advData->m_flags.m_unk1 = 0;
    advData->m_flags.m_unk5 = 1;
    advData->m_flags.m_unk6 = 0;
    memset(advData->m_nextStartPosNodeName, 0, 0x20);
    if (advData->unk606_7 || advData->m_charList._2[0] != -1) {
        if (mode->m_playersInitData[0].m_characterKind == mode->m_playersInitData[1].m_characterKind &&
            (u8)mode->m_playersInitData[0].m_colorNo == 0) {
            int selchKind = muMenu::exchangeGmCharacterKind2MuSelchkind(mode->m_playersInitData[1].m_characterKind);
            mode->m_playersInitData[1].m_colorFileNo = selchKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind, 1);
            mode->m_playersInitData[1].m_colorNo = 1;
        }
        advData->unk606_5 = 0;
    } else {
        advData->unk606_5 = 1;
    }
    fn_800515E8();
    fn_80051680();
}


// Sets up the fight against one of the three hidden challengers, which take turns: the first player against the
// challenger as a CPU on its stage.
void sqAdventure::setAdventureMeleeCondition() {
    gmGlobalModeMelee* mode = g_GameGlobal->getGlobalVsMeleeCondition();
    gmAdvData* advData = getAdvData();
    int chara = mode->m_playersInitData[0].m_characterKind;
    gmInitMeleeDataDefault(&mode->m_meleeInitData);
    mode->m_meleeInitData.m_gameMode = 0;
    mode->m_meleeInitData.m_gameRule = 1;
    mode->m_meleeInitData.m_0x1_1 = false;
    mode->m_meleeInitData.m_0x1_0 = false;
    mode->m_meleeInitData.m_0x2_7 = false;
    mode->m_meleeInitData.m_0x2_1 = false;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_0x5a_4 = true;
    mode->m_meleeInitData.m_0x3_2 = false;
    mode->m_meleeInitData.m_scoreDisplay = true;
    mode->m_meleeInitData.m_0x10 = 0x78;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    mode->m_meleeInitData.m_suicideScoreMultiplier = -1;
    mode->m_meleeInitData.m_gameSpeed = 1.0f;
    mode->m_meleeInitData.m_numPlayers = 2;
    for (int i = 0; i < 7; i++) {
        gmInitPlayerDataDefault(&mode->m_playersInitData[i], i);
        mode->m_playersInitData[i].m_characterKind = 0;
        mode->m_playersInitData[i].m_state = 3;
        mode->m_playersInitData[i].m_teamNo = 0;
        mode->m_playersInitData[i].m_colorFileNo = 0;
        mode->m_playersInitData[i].m_colorNo = 0;
        mode->m_playersInitData[i].m_0x9 = 0;
        mode->m_playersInitData[i].m_startPointIdx = i;
        mode->m_playersInitData[i].m_playerId = i;
        mode->m_playersInitData[i].m_stockCount = 1;
    }
    mode->m_playersInitData[0].m_characterKind = chara;
    mode->m_playersInitData[0].m_state = 0;
    gmPlayerInitData* player0 = &mode->m_playersInitData[0];
    int costume0 = static_cast<u8>(player0->m_colorFileNo);
    int selchKind0 = muMenu::exchangeGmCharacterKind2MuSelchkind(player0->m_characterKind);
    int color0 = selchKind0 == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind0, costume0);
    player0->m_colorFileNo = color0;
    player0->m_colorNo = color0;
    mode->m_playersInitData[0].m_nameIndex = advData->m_nameIndex;
    if (mode->m_playersInitData[0].m_nameIndex != 0x78) {
        g_GameGlobal->getNameUTF16(mode->m_playersInitData[0].m_nameIndex, mode->m_playersInitData[0].m_name);
    }
    gmAdvData::PadInfo pad;
    gmAdvData::PadInfo none;
    gmAdvData::PadInfo info;
    if (g_GameGlobal->m_advData) {
        info = g_GameGlobal->m_advData->m_padInfo[0];
    } else {
        none.m_flag.m_isSet = false;
        none.m_padNo = -1;
        info = none;
    }
    pad = info;
    mode->m_playersInitData[0].m_controllerNo = pad.m_padNo + 1;
    u32 stageParam = 0;
    gmItSwitch* itSwitch = NULL;
    switch (lbl_1_bss_1A50) {
    case 0:
        mode->m_meleeInitData.m_stageKind = 0x9;
        stageParam = 0x2741;
        mode->m_playersInitData[1].m_characterKind = 0x28;
        itSwitch = fn_80056064(0xC);
        break;
    case 1:
        mode->m_meleeInitData.m_stageKind = 0x14;
        stageParam = 0x276F;
        mode->m_playersInitData[1].m_characterKind = 0x27;
        itSwitch = fn_80056064(0xB);
        break;
    case 2:
        mode->m_meleeInitData.m_stageKind = 0x13;
        stageParam = 0x2767;
        mode->m_playersInitData[1].m_characterKind = 0x29;
        itSwitch = fn_80056064(0xD);
        break;
    }
    mode->m_playersInitData[1].m_state = 1;
    int costume1 = static_cast<u8>(mode->m_playersInitData[1].m_colorFileNo);
    int selchKind1 = muMenu::exchangeGmCharacterKind2MuSelchkind(mode->m_playersInitData[1].m_characterKind);
    int color1 = selchKind1 == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind1, costume1);
    mode->m_playersInitData[1].m_colorFileNo = color1;
    mode->m_playersInitData[1].m_colorNo = color1;
    mode->m_playersInitData[1].m_nameIndex = 0x78;
    mode->m_playersInitData[1].m_controllerNo = 0;
    u8 cpuRanks[] = { 0x5A, 0x55, 0x4E, 0x46, 0x41 };
    u8 lost = (u8)(&advData->_607[1])[lbl_1_bss_1A50 % 3] % 5;
    mode->m_playersInitData[1].m_cpuType = 0;
    mode->m_playersInitData[1].m_cpuRank = cpuRanks[lost];
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = itSwitch->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = itSwitch->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = itSwitch->m_assist.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 2;
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, stageParam);
    fn_800515E8();
    fn_80051680();
}

// Takes the fighters over from the character selection into the list the adventure takes turns with.
void sqAdventure::setSelChar() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (unk24->m_count == 0) {
        return;
    }
    {
        gmAdvData* advData = g_GameGlobal->m_advData;
        advData->m_charList.m_num = 0;
        advData->m_charList.m_index = 0;
        for (int i = 0; i < 3; i++) {
            advData->m_charList._2[i] = -1;
        }
        for (int i = 0; i < 2; i++) {
            g_GameGlobal->m_advData->_4922[i] = -1;
        }
        for (int i = 0; i < 0x27; i++) {
            ((s8*)advData->m_charList.m_kinds)[i] = -1;
        }
        g_GameGlobal->m_advData->unk5FA = 0;
        g_GameGlobal->m_advData->_5FB = 0;
        for (int i = 0; i < 99; i++) {
            gmAdvData* advData = getAdvData();
            gmAdvData::Slot* slot = &advData->m_slots[i];
            slot->m_id = -1;
            slot->m_value = 0xFF;
        }
        advData->unk606_6 = 0;
        advData->unk606_5 = 1;
        advData->_607[0] |= 0x30;
    }
    {
        int selchKind = unk24->m_kind[0];
        int kind;
        if (selchKind == 0x1B) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            if (advData->unk4898[0x1D]) {
                kind = 0x1D;
            } else if (advData->unk4898[0x21]) {
                kind = 0x21;
            } else {
                kind = 0x1F;
            }
        } else {
            kind = muMenu::exchangeMuSelchkind2GmCharacterKind(selchKind);
        }
        gmAdvData::CharList* charList;
        gmAdvData* advData = g_GameGlobal->m_advData;
        charList = &advData->m_charList;
        charList->m_kinds[charList->m_num++] = kind;
        advData->m_slots[(s8)advData->unk5FA].m_id = 0;
        advData->m_slots[(s8)advData->unk5FA].m_value = kind;
        advData->unk5FA++;
        advData->_5FB++;
    }
    if (unk24->m_kind2 != 0x28) {
        int selchKind = unk24->m_kind2;
        int kind;
        if (selchKind == 0x1B) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            if (advData->unk4898[0x1D]) {
                kind = 0x1D;
            } else if (advData->unk4898[0x21]) {
                kind = 0x21;
            } else {
                kind = 0x1F;
            }
        } else {
            kind = muMenu::exchangeMuSelchkind2GmCharacterKind(selchKind);
        }
        if (unk24->m_kind[0] != unk24->m_kind2) {
            gmAdvData::CharList* charList;
            gmAdvData* advData = g_GameGlobal->m_advData;
            charList = &advData->m_charList;
            charList->m_kinds[charList->m_num++] = kind;
            advData->m_slots[(s8)advData->unk5FA].m_id = 0;
            advData->m_slots[(s8)advData->unk5FA].m_value = kind;
            advData->unk5FA++;
            advData->_5FB++;
        }
        advData->unk606_7 = 1;
    } else {
        advData->unk606_7 = 0;
    }
    for (int i = 1; i < unk24->m_count; i++) {
        int selchKind = unk24->m_kind[i];
        int kind;
        if (selchKind == 0x1B) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            if (advData->unk4898[0x1D]) {
                kind = 0x1D;
            } else if (advData->unk4898[0x21]) {
                kind = 0x21;
            } else {
                kind = 0x1F;
            }
        } else {
            kind = muMenu::exchangeMuSelchkind2GmCharacterKind(selchKind);
        }
        gmAdvData::CharList* charList;
        gmAdvData* advData = g_GameGlobal->m_advData;
        charList = &advData->m_charList;
        charList->m_kinds[charList->m_num++] = kind;
        advData->m_slots[(s8)advData->unk5FA].m_id = 0;
        advData->m_slots[(s8)advData->unk5FA].m_value = kind;
        advData->unk5FA++;
        advData->_5FB++;
    }
}

// Gives the fighters of the list one stock each again, and extra stocks by the step and the difficulty.
void sqAdventure::restartStcok() {
    int num;
    gmAdvData::CharList* list = &g_GameGlobal->m_advData->m_charList;
    list->m_index = 0;
    g_GameGlobal->m_advData->unk5FA = 0;
    g_GameGlobal->m_advData->_5FB = 0;
    for (int i = 0; i < 99; i++) {
        gmAdvData* advData = getAdvData();
        gmAdvData::Slot* slot = &advData->m_slots[i];
        slot->m_id = -1;
        slot->m_value = 0xFF;
    }
    num = list->m_num;
    list->m_num = 0;
    for (int i = 0; i < num; i++) {
        int kind;
        gmAdvData::CharList* charList;
        gmAdvData* advData;
        kind = list->m_kinds[i];
        advData = g_GameGlobal->m_advData;
        charList = &advData->m_charList;
        charList->m_kinds[charList->m_num++] = kind;
        advData->m_slots[(s8)advData->unk5FA].m_id = 0;
        advData->m_slots[(s8)advData->unk5FA].m_value = kind;
        advData->unk5FA++;
        advData->_5FB++;
    }
    int place = lbl_1_bss_1A4C;
    if (place > 0x21) {
        place = 0x21;
    }
    int levelKind = g_GameGlobal->m_advData->m_levels[place].m_kind;
    bool isCleared;
    if (levelKind == 3 || levelKind == 4) {
        isCleared = true;
    } else {
        isCleared = false;
    }
    if (!isCleared) {
        int stockNum = lbl_1_rodata_1378[unk10].m_step->unk4;
        for (int i = 0; i < stockNum; i++) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            if ((s8)advData->unk5FA < 0x62) {
                advData->m_slots[(s8)advData->unk5FA].m_id = 1;
                advData->m_slots[(s8)advData->unk5FA].m_value = 0xFF;
                advData->unk5FA++;
            }
        }
        int min = g_GameGlobal->m_advData->m_difficultyLevel - 5;
        int level = g_GameGlobal->m_advData->m_difficultyLevel - g_GameGlobal->m_advData->unk4916;
        if (level < min) {
            level = min;
        }
        if (level < 0) {
            level = 0;
        }
        if (level > 0xE) {
            level = 0xE;
        }
        if ((u8)level <= 8) {
            int stockNum = lbl_1_rodata_1378[unk10].m_step->unk5;
            for (int i = 0; i < stockNum; i++) {
                gmAdvData* advData = g_GameGlobal->m_advData;
                if ((s8)advData->unk5FA < 0x62) {
                    advData->m_slots[(s8)advData->unk5FA].m_id = 1;
                    advData->m_slots[(s8)advData->unk5FA].m_value = 0xFF;
                    advData->unk5FA++;
                }
            }
        }
    } else {
        int stockNum = 4;
        if (lbl_1_bss_1A4C + 1 == 0xB) {
            stockNum = 2;
        }
        if (lbl_1_rodata_1378[unk10].m_step->m_id == 0x10020100) {
            stockNum = 4;
        }
        stockNum -= list->m_num;
        for (int i = 0; i < stockNum; i++) {
            gmAdvData* advData = g_GameGlobal->m_advData;
            if ((s8)advData->unk5FA < 0x62) {
                advData->m_slots[(s8)advData->unk5FA].m_id = 1;
                advData->m_slots[(s8)advData->unk5FA].m_value = 0xFF;
                advData->unk5FA++;
            }
        }
    }
}

void sqAdventure::setTeamMember(int step) {
    if (step >= 31) {
        step = 30;
    }
    gmAdvData* advData = g_GameGlobal->m_advData;
    advData->unk4898.reset();
    advData->unk48F8.reset();
    for (int team = 0; team < 10; team++) {
        advData->unk48A8[team].reset();
    }
    if (step != 0) {
        const u16* member = lbl_1_rodata_2098;
        int count = 0;
        while (count < step) {
            u16 id = *member;
            if (id == 0xFFFF) {
                count++;
                if (count == 1) {
                    for (int i = 0; i < 2; i++) {
                        int out = i == 0 ? 0x800E : 0x800F;
                        if ((advData->_607[0] >> 1) & 1) {
                            out = 0x800D;
                        }
                        u8 chara = out;
                        for (u32 team = 0; team < 10; team++) {
                            advData->unk48A8[team].reset(chara);
                            if (!advData->unk48A8[team].any()) {
                                advData->unk48F8.reset(team);
                            }
                        }
                        advData->unk4898.reset(chara);
                    }
                }
            } else if (id == 0x4000) {
                for (int team = 0; team < 10; team++) {
                    advData->unk48A8[team].reset();
                }
                advData->unk48F8.reset();
                advData->unk4898.reset();
            } else if (id & 0x8000) {
                u8 chara = id;
                for (u32 team = 0; team < 10; team++) {
                    advData->unk48A8[team].reset(chara);
                    if (!advData->unk48A8[team].any()) {
                        advData->unk48F8.reset(team);
                    }
                }
                advData->unk4898.reset(chara);
            } else {
                u8 chara = id;
                for (int i = 0; i < 10; i++) {
                    advData->unk48A8[i].reset(chara);
                }
                advData->unk48A8[(u8)(id >> 8)].set(chara);
                advData->unk4898.set(chara);
                advData->unk48F8.set((u8)(id >> 8));
            }
            member++;
        }
    }
    setFigureTeamMember();
    setHideTeamMember();
}

void sqAdventure::setFigureTeamMember() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    u8 charas[] = { 0x2B, 0x03, 0x04, 0x1B, 0x19, 0x15, 0x25, 0x01, 0x13, 0x1F, 0x21, 0x1D, 0x08, 0x1A, 0x07, 0x14, 0x1C, 0x0A, 0x00, 0x0D, 0x0E, 0x0F, 0x18, 0x02, 0x05, 0x24, 0x26, 0x10, 0x2A, 0x17, 0x16 };
    u16 flags[] = { 0x3E0, 0x1, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x8, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x3D1, 0x3AC };
    int num = 1;
    if (advData->m_levels[28].m_kind >= 3) {
        num = 19;
    }
    if (advData->m_levels[29].m_kind >= 3) {
        num = 31;
    }
    for (int i = 0; i < num; i++) {
        if ((g_GameGlobal->m_advData->m_globalFlags[flags[i] / 32u] >> (flags[i] % 32u)) & 1) {
            const u16& member = charas[i];
            u8 chara = member;
            for (int j = 0; j < 10; j++) {
                advData->unk48A8[j].reset(chara);
            }
            u16 id = member;
            advData->unk48A8[(u8)(id >> 8)].set(chara);
            advData->unk4898.set(chara);
            advData->unk48F8.set((u8)(id >> 8));
        }
    }
}

void sqAdventure::setHideTeamMember() {
    gmAdvData* advData = g_GameGlobal->m_advData;
    u8 charas[] = { 0x28, 0x27, 0x29 };
    u16 flags[] = { 0x3E2, 0x3E4, 0x3E6 };
    for (int i = 0; i < 3; i++) {
        if ((g_GameGlobal->m_advData->m_globalFlags[flags[i] / 32u] >> (flags[i] % 32u)) & 1) {
            const u16& member = charas[i];
            u8 chara = member;
            for (int j = 0; j < 10; j++) {
                advData->unk48A8[j].reset(chara);
            }
            u16 id = member;
            advData->unk48A8[(u8)(id >> 8)].set(chara);
            advData->unk4898.set(chara);
            advData->unk48F8.set((u8)(id >> 8));
        }
    }
}

void sqAdventure::calculateClearPercent() {
    float percent = 0.0f;
    s32 clearNum;
    s32 totalNum;
    s32 stepId;
    u32 i = 0;
    for (; i < 34; ++i) {
        stepId = getStartStepId(i);
        percent += adKeepManager::getInstance()->setMapPointClearPercent(i, stepId, &clearNum, &totalNum);
    }
    gmAdvData* advData = g_GameGlobal->m_advData;
    if (g_GameGlobal->m_advData->m_globalFlags[31] & 1) {
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 2) & 1)) {
            if (advData->m_levels[8].m_kind == 4) {
                advData->m_levels[8].m_kind = 3;
            }
        }
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 6) & 1)) {
            if (advData->m_levels[13].m_kind == 4) {
                advData->m_levels[13].m_kind = 3;
            }
        }
        if (!((g_GameGlobal->m_advData->m_globalFlags[31] >> 4) & 1)) {
            if (advData->m_levels[17].m_kind == 4) {
                advData->m_levels[17].m_kind = 3;
            }
        }
    }
    advData = g_GameGlobal->m_advData;
    if ((advData->m_globalFlags[29] >> 12) & 1) {
        percent += 1.0f;
    }
    u32 flags = advData->m_globalFlags[31];
    if ((flags >> 2) & 1) {
        percent += 1.0f;
    }
    if ((flags >> 4) & 1) {
        percent += 1.0f;
    }
    if ((flags >> 6) & 1) {
        percent += 1.0f;
    }
    advData->m_unk2A8 = percent;
}

// TODO: clean up, give variables real names
namespace jj_305DC {
// The result scene as this function fills it (scAdvResult; its members are private).
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void call(s32);
};
struct Self {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c[4];
    Obj o20;
    u8 pad24[0x10];
    Obj o34;
    u8 pad38[0x10];
    Obj o48;
};
// resultInit of the map: hands the items, the coins and the scores of the stage to the result scene.
}

void sqAdventure::resultInit(scAdvResult* scene) {
    jj_305DC::Self* self = (jj_305DC::Self*)scene;
    gmAdvData* advData = g_GameGlobal->m_advData;
    adKeepManager::getInstance()->useStageClearInTiming();
    for (u32 idx = 0; idx < adKeepManager::getInstance()->getAdGotRareItemNum(); idx++) {
        u32 j;
        u8 n;
        s32 d;
        adKeepRareItem* e = adKeepManager::getInstance()->getAdGotRareItem(idx);
        if (e->unk0 == 0x17) {
            j = 0;
            n = e->unk8;
            d = e->unk4;
            for (; j < n; j++) {
                self->o20.call(d);
            }
        }
        if (e->unk0 == 0x33) {
            j = 0;
            n = e->unk8;
            d = e->unk4;
            for (; j < n; j++) {
                self->o34.call(d);
            }
        }
        if (e->unk0 == 0xB) {
            j = 0;
            n = e->unk8;
            s32 d2 = e->unk4;
            for (; j < n; j++) {
                self->o48.call(d2);
            }
        }
    }
    self->f10 = advData->m_stageCoin;
    self->f14 = advData->unk4910;
    self->f18 = advData->unk60C;
}

// TODO: clean up, give variables real names
namespace jj_326E0 {

extern "C" {
unsigned int* getInfoAppFlag__10GameGlobalFv(void*);
unsigned int* getStageAppFlag__10GameGlobalFv(void*);
unsigned int* getMovieAppFlag__10GameGlobalFv(void*);
void gmSetChKindUseEnable__F15gmCharacterKind(int);
void gmSetBGMIDUseEnable__FUl(int);
void gmSetRecSealRareBit__FUc(int);
void setClearGetterOpen__Fi(int);
int fprintf(void*, const char*, ...);
void abort();
extern char __files[];
}

extern char lbl_1_data_62D0[];

struct BitPosition {
    unsigned int* bits;
    unsigned int index;
};

static inline bool testBitValue(BitPosition pos)
{
    if (pos.index >= 0x33) {
        fprintf(__files + 0xA0, lbl_1_data_62D0);
        abort();
    }
    return (pos.bits[pos.index / 32] & (1U << (pos.index % 32))) != 0;
}

static inline bool testBit(unsigned int* bits, unsigned int index)
{
    BitPosition pos = { bits, index };
    return testBitValue(pos);
}

}

void sqAdventure::releaseHideElement() {
    using namespace jj_326E0;
    char* adventure = (char*)g_GameGlobal->m_advData;
    unsigned int* menu = getInfoAppFlag__10GameGlobalFv(g_GameGlobal);
    char* record = (char*)g_GameGlobal->m_record;
    unsigned int* flags = (unsigned int*)(record + 0x7F4);
    unsigned int* other = getStageAppFlag__10GameGlobalFv(g_GameGlobal);

    for (unsigned int i = 0; i < 0x33; ++i) {
        if (testBit((unsigned int*)(adventure + 0x4898), i)) {
            flags[2 + i / 32] |= 1U << (i % 32);
        }
    }

    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1)
        flags[4] |= 0x80000000;

    bool complete = true;
    for (int i = 0; i < 34; ++i) {
        if (*(int*)(adventure + 8) != 4) {
            complete = false;
            break;
        }
        adventure += 0x14;
    }
    if (complete)
        flags[4] |= 0x40000000;

    unsigned char ids[] = { 0x0B, 0x13, 0x09, 0x15, 0x0A, 0x24, 0x2A, 0x26, 0x16, 0x14, 0x2B, 0x27, 0x28, 0x29 };

    for (int i = 0; i < 14; ++i) {
        int id = ids[i];
        unsigned int* bits = (unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC);
        if (bits[(unsigned int)id / 32] & (1 << (id % 32)))
            gmSetChKindUseEnable__F15gmCharacterKind(id);
    }

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 31)
        setClearGetterOpen__Fi(0x42);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC) & 0x400)
        setClearGetterOpen__Fi(0x75);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x7FC) & 0x800)
        setClearGetterOpen__Fi(0x35);
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x20)
        setClearGetterOpen__Fi(0x39);

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 31)
        menu[4] |= 0x04000000;
    if ((*(unsigned int*)((char*)g_GameGlobal->m_record + 0x804) >> 30) & 1)
        menu[5] |= 0x00400000;

    bool all = true;
    for (int i = 0; i <= 0x73; ++i) {
        unsigned int* bits = getMovieAppFlag__10GameGlobalFv(g_GameGlobal);
        if (!(bits[i / 32] & (1 << (i % 32)))) {
            all = false;
            break;
        }
    }
    if (all)
        menu[6] |= 0x100;

    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x100)
        *other |= 4;
    if (*(unsigned int*)((char*)g_GameGlobal->m_record + 0x800) & 0x800)
        *other |= 0x40;

    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1) {
        gmSetBGMIDUseEnable__FUl(0x2713);
        gmSetBGMIDUseEnable__FUl(0x2822);
        gmSetBGMIDUseEnable__FUl(0x2825);
        gmSetBGMIDUseEnable__FUl(0x282C);
        gmSetBGMIDUseEnable__FUl(0x282D);
    }

    if ((unsigned int)(*(int*)((char*)g_GameGlobal->m_advData + 0xF4) - 3) <= 1)
        gmSetRecSealRareBit__FUc(8);
    if ((unsigned int)(*(int*)((char*)g_GameGlobal->m_advData + 0x248) - 3) <= 1)
        gmSetRecSealRareBit__FUc(0x10);
    if (*(unsigned int*)((char*)g_GameGlobal->m_advData + 0x6CC) & 1)
        gmSetRecSealRareBit__FUc(0x20);
}


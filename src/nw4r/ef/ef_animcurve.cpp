// nw4r ef_animcurve.cpp (main.dol 0x80166EFC-0x8016B680).
#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

// HYPOTHESIS: all key records start with a frame, a value selector and
// interpolation flags for up to eight components.
typedef struct {
    u16 frame;
    u8 flag;
    u8 unk03;
    u8 interpolation[8];
} KeyPrefix;

// HYPOTHESIS: the random seed is mixed one byte at a time, starting from its
// low byte.
typedef union {
    u32 word;
    u8 bytes[4];
} CurveSeed;

// Child command record (0xA bytes): an inherit setting followed by the index of
// the child resource in the name table.
struct AnimCurveChild {
    EmitterInheritSetting mInherit; // at 0x0
    u16 mNameIndex;                 // at 0x8
};

// HYPOTHESIS: a key holds either its value or the index of a range record.
typedef struct {
    KeyPrefix key;
    union {
        AnimCurveChild child;
        u16 index;
    };
} ChildKey;

// HYPOTHESIS: texture values pack the wrap modes, the reverse flags and the
// index of the texture in the name table.
typedef struct {
    u8 wrap;
    u8 reverse;
    u16 name;
} TextureValue;

// HYPOTHESIS: a texture key holds either its value or the index of a range record.
typedef struct {
    KeyPrefix key;
    union {
        TextureValue texture;
        u16 index;
    };
} TextureKey;

// HYPOTHESIS: a random texture range also selects how the reverse flags are
// drawn.
typedef struct {
    TextureValue texture;
    u8 mode;
    u8 unk05[3];
} TextureRange;

// HYPOTHESIS: rotation ranges hold a base and an amplitude for each axis.
typedef struct {
    f32 ranges[3][2];
    u8 randomSign;
} RotationRange;

void AnimCurveExecuteU8(u8* pCmdList, u8* target, u32 tick, u16 seed, u32 life) {
    AnimCurveHeader* header = (AnimCurveHeader*)pCmdList;
    u8 enabled = header->kindEnable;
    int components = 8;
    u8 mask = 0x80;
    for (; mask; mask >>= 1, --components) {
        if (enabled & mask) {
            break;
        }
    }
    if (!components) {
        return;
    }
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
    int stride = (sizeof(KeyPrefix) + components + 1) & ~1;
    int rangeSize = components * 2;
    u32 loop = 0;
    u16 frame;
    f32 position;
    if (header->frameLength <= 1) {
        position = 0.0f;
        loop = tick;
        frame = 0;
    } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && header->loopCount <= 1) {
        int span = header->frameLength - 1;
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            frame = tick;
            if (tick >= span) {
                frame = span;
            }
            position = frame;
        } else {
            position = tick * ((f32)span / (life - 1));
            if (position > span) {
                position = span;
            }
            frame = (u16)position;
        }
    } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        int span = header->frameLength - 1;
        loop = tick / span;
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
                frame = span;
                loop = (u8)(header->loopCount - 1);
            } else {
                frame = tick - loop * span;
            }
        } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
            if (header->loopCount % 2 == 0) {
                frame = 0;
            } else {
                frame = (u16)span;
            }
            loop = (u8)(header->loopCount - 1);
        } else if (loop % 2 == 0) {
            frame = tick - loop * span;
        } else {
            frame = span * (loop + 1) - tick;
        }
        position = frame;
    } else if (tick >= life - 1) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || header->loopCount % 2 != 0) {
            frame = (u8)(header->frameLength - 1);
        } else {
            frame = 0;
        }
        loop = (u8)(header->loopCount - 1);
        position = frame;
    } else {
        int span = header->frameLength - 1;
        f32 scale = header->loopCount * ((f32)span / (life - 1));
        loop = (u32)(tick * scale / span);
        position = tick * scale - loop * span;
        if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) && (loop & 1)) {
            position = span - position;
        }
        frame = (u16)position;
    }

    int lo = 0;
    int hi = keys->count - 1;
    int mid = (lo + hi) / 2;
    u8* data = keys->datas;
    u16 start = ((KeyPrefix*)data)->frame;
    u16 end;
    bool direct = (f32)__fabs((f32)frame - position) < 1.1920928955078125e-7f;
    if ((int)frame < start) {
        hi = 0;
        direct = true;
    } else if ((int)frame == start) {
        if (hi == 0) {
            direct = true;
        }
        hi = 0;
        if (!direct) {
            end = ((KeyPrefix*)(data + stride))->frame;
        }
    } else {
        end = ((KeyPrefix*)(data + hi * stride))->frame;
        if ((int)end <= frame) {
            direct = true;
        } else {
            u16 current = ((KeyPrefix*)(data + mid * stride))->frame;
            while (lo < mid) {
                if ((int)frame == current) {
                    hi = mid;
                    if (!direct) {
                        start = current;
                        end = ((KeyPrefix*)(data + (mid + 1) * stride))->frame;
                    }
                    goto found;
                }
                if ((int)current < frame) {
                    lo = mid;
                    start = current;
                } else {
                    hi = mid;
                    end = current;
                }
                mid = (lo + hi) / 2;
                current = ((KeyPrefix*)(data + mid * stride))->frame;
            }
            hi = lo;
            direct = false;
        }
    }

found:
    KeyPrefix* leftKey = (KeyPrefix*)(data + hi * stride);
    if (direct) {
        if (leftKey->flag == 0) {
            u8* values = (u8*)(leftKey + 1);
            for (; mask; mask >>= 1) {
                if (enabled & mask) {
                    *target = *values++;
                }
                ++target;
            }
            return;
        }
        u16 leftIndex = *(u16*)(leftKey + 1);
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        u8* leftData;
        if (!(leftKey->flag & 2)) {
            leftData = ranges->datas + leftIndex * rangeSize;
        } else {
            leftData = random->datas + rangeSize * ((leftSeed >> 16) % random->count);
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        u8* left = (u8*)leftData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                int aValue = left[0] + left[1] * (s16)(leftSeed >> 16) / 32768;
                left += 2;
                if (aValue < 0) {
                    aValue = 0;
                }
                if (aValue > 255) {
                    aValue = 255;
                }
                u8 a = (u8)aValue;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                *target = a;
            }
            ++target;
        }
        return;
    }

    u32 nextLoop = loop;
    if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) &&
        ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || header->loopCount > 1)) {
        if (!(loop & 1) && hi + 1 >= keys->count - 1 &&
            ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || loop < header->loopCount - 1)) {
            nextLoop = loop + 1;
        }
        if ((loop & 1) && hi == 0 && loop != 0) {
            ++loop;
        }
    }

    u32 weight = (u32)(65536.0f * (position - start)) / (end - start);
    KeyPrefix* rightKey = (KeyPrefix*)(data + (hi + 1) * stride);
    u8* mode = leftKey->interpolation;
    bool randomLeft = leftKey->flag != 0;
    bool randomRight = rightKey->flag != 0;
    if (!randomLeft && !randomRight) {
        u8* left = (u8*)(leftKey + 1);
        u8* right = (u8*)(rightKey + 1);
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                u8 a = *left++;
                u8 b = *right++;
                if (a != b) {
                    switch (*mode & 3) {
                    case 0:
                        a += (weight * (b - a)) >> 16;
                        break;
                    case 1: {
                        f32 t = weight / 65536.0f;
                        if (*mode == 1) {
                            a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                            f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                            f32 value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                            if (value < 0.0f) {
                                a = 0;
                            } else if (value > 255.0f) {
                                a = 255;
                            } else {
                                a = (u8)value;
                            }
                        }
                        break;
                    }
                    case 2:
                        break;
                    default:
                        a = 0;
                        break;
                    }
                }
                *target = a;
            }
            ++mode;
            ++target;
        }
    } else if (randomLeft && !randomRight) {
        u16 leftIndex = *(u16*)(leftKey + 1);
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        u8* leftData;
        if (!(leftKey->flag & 2)) {
            leftData = ranges->datas + leftIndex * rangeSize;
        } else {
            leftData = random->datas + rangeSize * ((leftSeed >> 16) % random->count);
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        u8* left = (u8*)leftData;
        u8* right = (u8*)(rightKey + 1);
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                int aValue = left[0] + left[1] * (s16)(leftSeed >> 16) / 32768;
                left += 2;
                if (aValue < 0) {
                    aValue = 0;
                }
                if (aValue > 255) {
                    aValue = 255;
                }
                u8 a = (u8)aValue;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                u8 b = *right++;
                switch (*mode & 3) {
                case 0:
                    a += (weight * (b - a)) >> 16;
                    break;
                case 1: {
                    f32 t = weight / 65536.0f;
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        f32 value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                        if (value < 0.0f) {
                            a = 0;
                        } else if (value > 255.0f) {
                            a = 255;
                        } else {
                            a = (u8)value;
                        }
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0;
                    break;
                }
                *target = a;
            }
            ++mode;
            ++target;
        }
    } else if (!randomLeft && randomRight) {
        u8* left = (u8*)(leftKey + 1);
        u16 rightIndex = *(u16*)(rightKey + 1);
        CurveSeed rightHash;
        rightHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (nextLoop * 0x7B929 + rightIndex * 0x371097E7) + 0x4BF53;
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        u8* rightData;
        if (!(rightKey->flag & 2)) {
            rightData = ranges->datas + rightIndex * rangeSize;
        } else {
            rightData = random->datas + rangeSize * ((rightSeed >> 16) % random->count);
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        u8* right = (u8*)rightData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                u8 a = *left++;
                int bValue = right[0] + right[1] * (s16)(rightSeed >> 16) / 32768;
                right += 2;
                if (bValue < 0) {
                    bValue = 0;
                }
                if (bValue > 255) {
                    bValue = 255;
                }
                u8 b = (u8)bValue;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                switch (*mode & 3) {
                case 0:
                    a += (weight * (b - a)) >> 16;
                    break;
                case 1: {
                    f32 t = weight / 65536.0f;
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        f32 value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                        if (value < 0.0f) {
                            a = 0;
                        } else if (value > 255.0f) {
                            a = 255;
                        } else {
                            a = (u8)value;
                        }
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0;
                    break;
                }
                *target = a;
            }
            ++mode;
            ++target;
        }
    } else {
        u16 leftIndex = *(u16*)(leftKey + 1);
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        u8* leftData;
        if (!(leftKey->flag & 2)) {
            leftData = ranges->datas + leftIndex * rangeSize;
        } else {
            leftData = random->datas + rangeSize * ((leftSeed >> 16) % random->count);
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        u8* left = (u8*)leftData;
        u16 rightIndex = *(u16*)(rightKey + 1);
        CurveSeed rightHash;
        rightHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (nextLoop * 0x7B929 + rightIndex * 0x371097E7) + 0x4BF53;
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        u8* rightData;
        if (!(rightKey->flag & 2)) {
            rightData = ranges->datas + rightIndex * rangeSize;
        } else {
            rightData = random->datas + rangeSize * ((rightSeed >> 16) % random->count);
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        u8* right = (u8*)rightData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                int aValue = left[0] + left[1] * (s16)(leftSeed >> 16) / 32768;
                left += 2;
                if (aValue < 0) {
                    aValue = 0;
                }
                if (aValue > 255) {
                    aValue = 255;
                }
                u8 a = (u8)aValue;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                int bValue = right[0] + right[1] * (s16)(rightSeed >> 16) / 32768;
                right += 2;
                if (bValue < 0) {
                    bValue = 0;
                }
                if (bValue > 255) {
                    bValue = 255;
                }
                u8 b = (u8)bValue;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                switch (*mode & 3) {
                case 0:
                    a += (weight * (b - a)) >> 16;
                    break;
                case 1: {
                    f32 t = weight / 65536.0f;
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        f32 value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                        if (value < 0.0f) {
                            a = 0;
                        } else if (value > 255.0f) {
                            a = 255;
                        } else {
                            a = (u8)value;
                        }
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0;
                    break;
                }
                *target = a;
            }
            ++mode;
            ++target;
        }
    }
}

void AnimCurveExecuteF32(u8* pCmdList, f32* target, u32 tick, u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    u8 enabled = header->kindEnable;
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
    u8 mask;
    int rangeSize;
    int stride;
    u16 frame;
    u8* data;
    u32 loop = 0;
    int index;
    u32 nextLoop;
    int hi;
    f32* leftValue;
    KeyPrefix* rightKey;
    u16 start;
    f32* rightValue;
    u16 current;
    u8* mode;
    int now;
    bool randomRight;
    int mid;
    KeyPrefix* leftKey;
    bool direct;
    bool randomLeft;
    int components;
    u16 end;
    int lo;
    f32 position;
    {
        // MATCH-ONLY: the const view keeps the header reads of this block separate.
        const AnimCurveHeader* curve = header;
        if (curve->frameLength <= 1) {
            position = 0.0f;
            loop = tick;
            frame = 0;
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                frame = tick;
                if (tick >= curve->frameLength - 1) {
                    frame = curve->frameLength - 1;
                }
                position = frame;
            } else {
                position = tick * ((f32)(curve->frameLength - 1) / (life - 1));
                if (position > curve->frameLength - 1) {
                    position = curve->frameLength - 1;
                }
                frame = (u16)position;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            int span = curve->frameLength - 1;
            loop = tick / span;
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = span;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * span;
                }
            } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    frame = 0;
                } else {
                    frame = (u16)span;
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = tick - loop * span;
            } else {
                frame = span * (loop + 1) - tick;
            }
            position = frame;
        } else if (tick >= life - 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = (u8)(curve->frameLength - 1);
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
            position = frame;
        } else {
            int span = curve->frameLength - 1;
            f32 scale = curve->loopCount * ((f32)span / (life - 1));
            u32 count = (u32)(tick * scale / span);
            loop = count;
            f32 value = tick * scale - count * span;
            do {
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                    position = value;
                    break;
                }
                if ((count & 1) == 0) {
                    position = value;
                    break;
                }
                position = span - value;
            } while (0);
            frame = (u16)position;
        }
    }

    components = 8;
    mask = 0x80;
    for (; mask; mask >>= 1, --components) {
        if (enabled & mask) {
            break;
        }
    }
    if (!components) {
        return;
    }
    stride = sizeof(KeyPrefix) + components * sizeof(f32);
    rangeSize = components * 2 * sizeof(f32);
    now = frame;
    lo = 0;
    hi = keys->count - 1;
    mid = (lo + hi) / 2;
    data = keys->datas;
    direct = (f32)__fabs((f32)now - position) < 1.1920928955078125e-7f;
    start = ((KeyPrefix*)data)->frame;
    {
        if (now < start) {
            index = 0;
            direct = true;
            goto found;
        }
        if (now == start) {
            index = 0;
            if (hi == 0) {
                direct = true;
            } else if (!direct) {
                end = ((KeyPrefix*)(data + stride))->frame;
            }
            goto found;
        }
        end = ((KeyPrefix*)(data + hi * stride))->frame;
        if ((int)end <= now) {
            index = hi;
            direct = true;
            goto found;
        }
        current = ((KeyPrefix*)(data + mid * stride))->frame;
        while (lo < mid) {
            if (now == current) {
                index = mid;
                if (!direct) {
                    start = current;
                    end = ((KeyPrefix*)(data + (mid + 1) * stride))->frame;
                }
                goto found;
            }
            if ((int)current < now) {
                lo = mid;
                start = current;
            } else {
                hi = mid;
                end = current;
            }
            mid = (lo + hi) / 2;
            current = ((KeyPrefix*)(data + mid * stride))->frame;
        }
        index = lo;
        direct = false;
    }
found:
    if (direct) {
        KeyPrefix* leftKey = (KeyPrefix*)(data + index * stride);
        f32* values = (f32*)(leftKey + 1);
        if (leftKey->flag == 0) {
            u8 bit = mask;
            for (; bit; bit >>= 1, ++values, ++target) {
                if (enabled & bit) {
                    *target = *values;
                }
            }
            return;
        }
        f32* left;
        u16 leftIndex = *(u16*)values;
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        if (!(leftKey->flag & 2)) {
            left = (f32*)(ranges->datas + leftIndex * rangeSize);
        } else {
            left = (f32*)(random->datas + rangeSize * ((leftSeed >> 16) % random->count));
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        u8 bit = mask;
        for (; bit; bit >>= 1, ++target) {
            if (enabled & bit) {
                f32 high = left[1];
                f32 low = left[0];
                f32 a = low + high * (f32)(leftSeed >> 16);
                left += 2;
                *target = a;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
            }
        }
        return;
    }

    nextLoop = loop;
    // MATCH-ONLY: the const view of the keys reads the count a second time.
    if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) &&
        ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || header->loopCount > 1)) {
        if (!(loop & 1) && index + 1 >= ((const AnimCurveKey*)keys)->count - 1 &&
            ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || loop < header->loopCount - 1)) {
            nextLoop = loop + 1;
        }
        if ((loop & 1) && index == 0 && loop != 0) {
            ++loop;
        }
    }

    leftKey = (KeyPrefix*)(data + index * stride);
    leftValue = (f32*)(leftKey + 1);
    // MATCH-ONLY: the reference makes the interpolation factor a temporary.
    const f32& t = (position - start) / (end - start);
    randomLeft = leftKey->flag != 0;
    rightKey = (KeyPrefix*)(data + (index + 1) * stride);
    rightValue = (f32*)(rightKey + 1);
    mode = leftKey->interpolation;
    randomRight = rightKey->flag != 0;
    if (!randomLeft && !randomRight) {
        u8 bit = mask;
        for (; bit; bit >>= 1, ++mode, ++target) {
            if (enabled & bit) {
                f32 a = *leftValue;
                f32 b = *rightValue;
                f32 value;
                do {
                    if (a == b) {
                        value = a;
                        break;
                    }
                    switch (*mode & 3) {
                    case 0:
                        value = a + t * (b - a);
                        break;
                    case 1:
                        if (*mode == 1) {
                            value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                            f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                            value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                        }
                        break;
                    case 2:
                        value = a;
                        break;
                    default:
                        value = 0.0f;
                        break;
                    }
                } while (0);
                *target = value;
                ++leftValue;
                ++rightValue;
            }
        }
    } else if (randomLeft && !randomRight) {
        f32* left;
        u16 leftIndex = *(u16*)leftValue;
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        if (!(leftKey->flag & 2)) {
            left = (f32*)(ranges->datas + leftIndex * rangeSize);
        } else {
            left = (f32*)(random->datas + rangeSize * ((leftSeed >> 16) % random->count));
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        u8 bit = mask;
        for (; bit; bit >>= 1, ++mode, ++target) {
            if (enabled & bit) {
                f32 aHigh = left[1];
                f32 aLow = left[0];
                f32 a = aLow + aHigh * (f32)(leftSeed >> 16);
                left += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                f32 b = *rightValue;
                f32 value;
                do {
                    switch (*mode & 3) {
                    case 0:
                        value = a + t * (b - a);
                        break;
                    case 1:
                        if (*mode == 1) {
                            value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                            f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                            value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                        }
                        break;
                    case 2:
                        value = a;
                        break;
                    default:
                        value = 0.0f;
                        break;
                    }
                } while (0);
                *target = value;
                ++rightValue;
            }
        }
    } else if (!randomLeft && randomRight) {
        u16 rightIndex = *(u16*)rightValue;
        CurveSeed rightHash;
        rightHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (nextLoop * 0x7B929 + rightIndex * 0x371097E7) + 0x4BF53;
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        if (!(rightKey->flag & 2)) {
            rightValue = (f32*)(ranges->datas + rightIndex * rangeSize);
        } else {
            rightValue = (f32*)(random->datas + rangeSize * ((rightSeed >> 16) % random->count));
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        u8 bit = mask;
        for (; bit; bit >>= 1, ++mode, ++target) {
            if (enabled & bit) {
                f32 bHigh = rightValue[1];
                f32 bLow = rightValue[0];
                f32 b = bLow + bHigh * (f32)(rightSeed >> 16);
                rightValue += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                f32 a = *leftValue;
                f32 value;
                do {
                    switch (*mode & 3) {
                    case 0:
                        value = a + t * (b - a);
                        break;
                    case 1:
                        if (*mode == 1) {
                            value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope;
                            f32 outSlope;
                            if (((*mode >> 2) & 1) == 0) {
                                inSlope = 0.0f;
                            } else {
                                inSlope = 1.5f;
                            }
                            if (((*mode >> 3) & 1) == 0) {
                                outSlope = 0.0f;
                            } else {
                                outSlope = 1.5f;
                            }
                            value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                        }
                        break;
                    case 2:
                        value = a;
                        break;
                    default:
                        value = 0.0f;
                        break;
                    }
                } while (0);
                *target = value;
                ++leftValue;
            }
        }
    } else {
        // MATCH-ONLY: the shared part of both seeds is named once.
        u32 base = seed * 0x3F81F635 + header->randomSeed * 0x30A74193;
        u16 rightIndex;
        f32* left;
        f32* right;
        u16 leftIndex = *(u16*)leftValue;
        CurveSeed leftHash;
        leftHash.word = loop * 0x7B929 + (base + (leftIndex * 0x371097E7 + 0x4BF53));
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        if (!(leftKey->flag & 2)) {
            left = (f32*)(ranges->datas + leftIndex * rangeSize);
        } else {
            left = (f32*)(random->datas + rangeSize * ((leftSeed >> 16) % random->count));
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        rightIndex = *(u16*)rightValue;
        CurveSeed rightHash;
        rightHash.word = nextLoop * 0x7B929 + (base + (rightIndex * 0x371097E7 + 0x4BF53));
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        if (!(rightKey->flag & 2)) {
            right = (f32*)(ranges->datas + rightIndex * rangeSize);
        } else {
            right = (f32*)(random->datas + rangeSize * ((rightSeed >> 16) % random->count));
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        u8 bit = mask;
        for (; bit; bit >>= 1, ++mode, ++target) {
            if (enabled & bit) {
                f32 aHigh = left[1];
                f32 aLow = left[0];
                f32 a = aLow + aHigh * (f32)(leftSeed >> 16);
                left += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                f32 bHigh = right[1];
                f32 bLow = right[0];
                f32 b = bLow + bHigh * (f32)(rightSeed >> 16);
                right += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                f32 value;
                do {
                    switch (*mode & 3) {
                    case 0:
                        value = a + t * (b - a);
                        break;
                    case 1:
                        if (*mode == 1) {
                            value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                            f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                            value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                        }
                        break;
                    case 2:
                        value = a;
                        break;
                    default:
                        value = 0.0f;
                        break;
                    }
                } while (0);
                *target = value;
            }
        }
    }
}

void AnimCurveExecuteRotate(u8* pCmdList, f32* target, u32 tick, u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
    u32 loop = 0;
    u16 frame;
    f32 position;
    u8* data;
    u32 nextLoop;
    int hi;
    u16 current;
    int now;
    int mid;
    int lo;
    bool direct;
    f32* leftValue;
    f32* rightValue;
    u8* mode;
    {
        // MATCH-ONLY: the const view keeps the header reads of this block separate.
        const AnimCurveHeader* curve = header;
        if (curve->frameLength <= 1) {
            position = 0.0f;
            loop = tick;
            frame = 0;
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                frame = tick;
                if (tick >= curve->frameLength - 1) {
                    frame = curve->frameLength - 1;
                }
                position = frame;
            } else {
                position = tick * ((f32)(curve->frameLength - 1) / (life - 1));
                if (position > curve->frameLength - 1) {
                    position = curve->frameLength - 1;
                }
                frame = (u16)position;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            int span = curve->frameLength - 1;
            loop = tick / span;
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = span;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * span;
                }
            } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    frame = 0;
                } else {
                    frame = (u16)span;
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = tick - loop * span;
            } else {
                frame = span * (loop + 1) - tick;
            }
            position = frame;
        } else if (tick >= life - 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = (u8)(curve->frameLength - 1);
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
            position = frame;
        } else {
            int span = curve->frameLength - 1;
            f32 scale = curve->loopCount * ((f32)span / (life - 1));
            u32 count = (u32)(tick * scale / span);
            loop = count;
            f32 value = tick * scale - count * span;
            do {
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                    position = value;
                    break;
                }
                if ((count & 1) == 0) {
                    position = value;
                    break;
                }
                position = span - value;
            } while (0);
            frame = (u16)position;
        }
    }

    int stride = sizeof(KeyPrefix) + 3 * sizeof(f32);
    int rangeSize = sizeof(RotationRange);
    now = frame;
    lo = 0;
    hi = keys->count - 1;
    mid = (lo + hi) / 2;
    int index;
    data = keys->datas;
    direct = (f32)__fabs((f32)now - position) < 1.1920928955078125e-7f;
    u16 start = ((KeyPrefix*)data)->frame;
    u16 end;
    {
        if (now < start) {
            index = 0;
            direct = true;
            goto found;
        }
        if (now == start) {
            index = 0;
            if (hi == 0) {
                direct = true;
            } else if (!direct) {
                end = ((KeyPrefix*)(data + stride))->frame;
            }
            goto found;
        }
        end = ((KeyPrefix*)(data + hi * stride))->frame;
        if ((int)end <= now) {
            index = hi;
            direct = true;
            goto found;
        }
        current = ((KeyPrefix*)(data + mid * stride))->frame;
        while (lo < mid) {
            if (now == current) {
                index = mid;
                if (!direct) {
                    start = current;
                    end = ((KeyPrefix*)(data + (mid + 1) * stride))->frame;
                }
                goto found;
            }
            if ((int)current < now) {
                lo = mid;
                start = current;
            } else {
                hi = mid;
                end = current;
            }
            mid = (lo + hi) / 2;
            current = ((KeyPrefix*)(data + mid * stride))->frame;
        }
        index = lo;
        direct = false;
    }
found:
    if (direct) {
        KeyPrefix* leftKey = (KeyPrefix*)(data + index * stride);
        if (leftKey->flag == 0) {
            f32* values = (f32*)(leftKey + 1);
            target[0] = values[0];
            target[1] = values[1];
            target[2] = values[2];
            return;
        }
        u16 leftIndex = *(u16*)(leftKey + 1);
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        u8* leftData;
        if (!(leftKey->flag & 2)) {
            leftData = ranges->datas + leftIndex * rangeSize;
        } else {
            leftData = random->datas + rangeSize * ((leftSeed >> 16) % random->count);
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        bool leftNegative = false;
        if (((RotationRange*)leftData)->randomSign) {
            if (!(leftSeed & 0x10000)) {
                leftNegative = true;
            }
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        f32* left = (f32*)leftData;
        {
            f32 high = left[1];
            f32 low = left[0];
            f32 a = low + high * (f32)(leftSeed >> 16);
            if (leftNegative) {
                a = -a;
            }
            target[0] = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
        }
        {
            f32 high = left[3];
            f32 low = left[2];
            f32 a = low + high * (f32)(leftSeed >> 16);
            if (leftNegative) {
                a = -a;
            }
            target[1] = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
        }
        {
            f32 high = left[5];
            f32 low = left[4];
            f32 a = low + high * (f32)(leftSeed >> 16);
            if (leftNegative) {
                a = -a;
            }
            target[2] = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
        }
        return;
    }

    nextLoop = loop;
    // MATCH-ONLY: the const view of the keys reads the count a second time.
    if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) &&
        ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || header->loopCount > 1)) {
        if (!(loop & 1) && index + 1 >= ((const AnimCurveKey*)keys)->count - 1 &&
            ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) || loop < header->loopCount - 1)) {
            nextLoop = loop + 1;
        }
        if ((loop & 1) && index == 0 && loop != 0) {
            ++loop;
        }
    }

    KeyPrefix* leftKey = (KeyPrefix*)(data + index * stride);
    leftValue = (f32*)(leftKey + 1);
    // MATCH-ONLY: the reference makes the interpolation factor a temporary.
    const f32& t = (position - start) / (end - start);
    bool randomLeft = leftKey->flag != 0;
    KeyPrefix* rightKey = (KeyPrefix*)(data + (index + 1) * stride);
    rightValue = (f32*)(rightKey + 1);
    mode = leftKey->interpolation;
    bool randomRight = rightKey->flag != 0;
    if (!randomLeft && !randomRight) {
        for (int i = 0; i < 3; ++i) {
            f32 a = *leftValue;
            f32 b = *rightValue;
            f32 value;
            do {
                if (a == b) {
                    value = a;
                    break;
                }
                switch (*mode & 3) {
                case 0:
                    value = a + t * (b - a);
                    break;
                case 1:
                    if (*mode == 1) {
                        value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                case 2:
                    value = a;
                    break;
                default:
                    value = 0.0f;
                    break;
                }
            } while (0);
            *target = value;
            ++target;
            ++leftValue;
            ++rightValue;
            ++mode;
        }
    } else if (randomLeft && !randomRight) {
        u16 leftIndex = *(u16*)leftValue;
        CurveSeed leftHash;
        leftHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (loop * 0x7B929 + leftIndex * 0x371097E7) + 0x4BF53;
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        f32* left;
        if (!(leftKey->flag & 2)) {
            left = (f32*)(ranges->datas + leftIndex * rangeSize);
        } else {
            left = (f32*)(random->datas + rangeSize * ((leftSeed >> 16) % random->count));
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        bool leftNegative = false;
        if (((RotationRange*)left)->randomSign) {
            if (!(leftSeed & 0x10000)) {
                leftNegative = true;
            }
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        for (int i = 0; i < 3; ++i) {
            f32 aHigh = left[1];
            f32 aLow = left[0];
            f32 a = aLow + aHigh * (f32)(leftSeed >> 16);
            left += 2;
            if (leftNegative) {
                a = -a;
            }
            f32 b = *rightValue;
            f32 value;
            do {
                switch (*mode & 3) {
                case 0:
                    value = a + t * (b - a);
                    break;
                case 1:
                    if (*mode == 1) {
                        value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                case 2:
                    value = a;
                    break;
                default:
                    value = 0.0f;
                    break;
                }
            } while (0);
            *target = value;
            ++target;
            ++mode;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
            ++rightValue;
        }
    } else if (!randomLeft && randomRight) {
        u16 rightIndex = *(u16*)rightValue;
        CurveSeed rightHash;
        rightHash.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
            (nextLoop * 0x7B929 + rightIndex * 0x371097E7) + 0x4BF53;
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        if (!(rightKey->flag & 2)) {
            rightValue = (f32*)(ranges->datas + rightIndex * rangeSize);
        } else {
            rightValue = (f32*)(random->datas + rangeSize * ((rightSeed >> 16) % random->count));
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        bool rightNegative = false;
        if (((RotationRange*)rightValue)->randomSign) {
            if (!(rightSeed & 0x10000)) {
                rightNegative = true;
            }
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        for (int i = 0; i < 3; ++i) {
            f32 bHigh = rightValue[1];
            f32 bLow = rightValue[0];
            f32 b = bLow + bHigh * (f32)(rightSeed >> 16);
            rightValue += 2;
            if (rightNegative) {
                b = -b;
            }
            f32 a = *leftValue;
            f32 value;
            do {
                switch (*mode & 3) {
                case 0:
                    value = a + t * (b - a);
                    break;
                case 1:
                    if (*mode == 1) {
                        value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope;
                        f32 outSlope;
                        if (((*mode >> 2) & 1) == 0) {
                            inSlope = 0.0f;
                        } else {
                            inSlope = 1.5f;
                        }
                        if (((*mode >> 3) & 1) == 0) {
                            outSlope = 0.0f;
                        } else {
                            outSlope = 1.5f;
                        }
                        value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                case 2:
                    value = a;
                    break;
                default:
                    value = 0.0f;
                    break;
                }
            } while (0);
            *target = value;
            ++target;
            ++mode;
            ++leftValue;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                rightSeed = rightSeed * 0x343FD + 0x269EC3;
            }
        }
    } else {
        // MATCH-ONLY: the shared part of both seeds is named once.
        u32 base = seed * 0x3F81F635 + header->randomSeed * 0x30A74193;
        u16 rightIndex;
        u16 leftIndex = *(u16*)leftValue;
        CurveSeed leftHash;
        leftHash.word = loop * 0x7B929 + (base + (leftIndex * 0x371097E7 + 0x4BF53));
        leftHash.bytes[2] ^= leftHash.bytes[3];
        leftHash.bytes[1] ^= leftHash.bytes[2];
        leftHash.bytes[0] ^= leftHash.bytes[1];
        u32 leftSeed = leftHash.word;
        u8* leftData;
        if (!(leftKey->flag & 2)) {
            leftData = ranges->datas + leftIndex * rangeSize;
        } else {
            leftData = random->datas + rangeSize * ((leftSeed >> 16) % random->count);
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        rightIndex = *(u16*)rightValue;
        CurveSeed rightHash;
        rightHash.word = nextLoop * 0x7B929 + (base + (rightIndex * 0x371097E7 + 0x4BF53));
        rightHash.bytes[2] ^= rightHash.bytes[3];
        rightHash.bytes[1] ^= rightHash.bytes[2];
        rightHash.bytes[0] ^= rightHash.bytes[1];
        u32 rightSeed = rightHash.word;
        u8* rightData;
        if (!(rightKey->flag & 2)) {
            rightData = ranges->datas + rightIndex * rangeSize;
        } else {
            rightData = random->datas + rangeSize * ((rightSeed >> 16) % random->count);
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        bool leftNegative = false;
        if (((RotationRange*)leftData)->randomSign) {
            if (!(leftSeed & 0x10000)) {
                leftNegative = true;
            }
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        bool rightNegative = false;
        if (((RotationRange*)rightData)->randomSign) {
            if (!(rightSeed & 0x10000)) {
                rightNegative = true;
            }
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        f32* left = (f32*)leftData;
        f32* right = (f32*)rightData;
        for (int i = 0; i < 3; ++i) {
            f32 aHigh = left[1];
            f32 aLow = left[0];
            f32 a = aLow + aHigh * (f32)(leftSeed >> 16);
            left += 2;
            if (leftNegative) {
                a = -a;
            }
            f32 bHigh = right[1];
            f32 bLow = right[0];
            f32 b = bLow + bHigh * (f32)(rightSeed >> 16);
            right += 2;
            if (rightNegative) {
                b = -b;
            }
            f32 value;
            do {
                switch (*mode & 3) {
                case 0:
                    value = a + t * (b - a);
                    break;
                case 1:
                    if (*mode == 1) {
                        value = a + t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        value = a + t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                case 2:
                    value = a;
                    break;
                default:
                    value = 0.0f;
                    break;
                }
            } while (0);
            *target = value;
            ++target;
            ++mode;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
                rightSeed = rightSeed * 0x343FD + 0x269EC3;
            }
        }
    }
}

void AnimCurveExecuteTexture(u8* pCmdList, Particle* pParticle, u32 tick,
                             u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
    AnimCurveNameTable* names = (AnimCurveNameTable*)((u8*)random + header->randomTable);
    u32 loop = 0;
    u16 frame;
    int lo;
    int hi;
    int mid;
    u16 current;
    {
        // MATCH-ONLY: the const view keeps this block apart from the later header reads.
        const AnimCurveHeader* curve = header;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if (tick >= curve->frameLength) {
                    frame = curve->frameLength;
                } else {
                    frame = tick;
                }
            } else {
                frame = curve->frameLength * tick / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                loop = tick / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = curve->frameLength;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * curve->frameLength;
                }
            } else {
                int span = curve->frameLength - 1;
                loop = tick / span;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        frame = 0;
                    } else {
                        frame = (u8)span;
                    }
                    loop = (u8)(curve->loopCount - 1);
                } else if (loop % 2 == 0) {
                    frame = tick - loop * span;
                } else {
                    frame = span * (loop + 1) - tick;
                }
            }
        } else if (tick >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = curve->frameLength;
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            // MATCH-ONLY: a separate count fixes the float registers.
            u32 count = (u32)(tick * scale / curve->frameLength);
            loop = count;
            frame = (u16)(tick * scale - count * curve->frameLength);
        } else {
            f32 scale = (1.0f + (f32)(curve->frameLength - 1) * curve->loopCount) / life;
            u32 fitted = (u32)(tick * scale);
            loop = fitted / (curve->frameLength - 1);
            if (loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    frame = 0;
                } else {
                    frame = (u8)(curve->frameLength - 1);
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = fitted - loop * (curve->frameLength - 1);
            } else {
                frame = (curve->frameLength - 1) * (loop + 1) - fitted;
            }
        }

    }
    TextureData** target;
    int layer;
    switch (header->kindType) {
    case 14:
        target = &pParticle->mParameter.mTexture[0];
        layer = 0;
        break;
    case 15:
        target = &pParticle->mParameter.mTexture[1];
        layer = 1;
        break;
    case 16:
        target = &pParticle->mParameter.mTexture[2];
        layer = 2;
        break;
    default:
        return;
    }

    TextureKey* records = (TextureKey*)keys->datas;
    lo = 0;
    hi = keys->count - 1;
    mid = (lo + hi) / 2;
    int index;
    // MATCH-ONLY: the original search takes this as a constant argument.
    bool first = false;
    do {
        if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
            index = 0;
            break;
        }
        if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
            index = hi;
            break;
        }
        current = records[mid].key.frame;
        while (lo < mid) {
            if ((int)frame == current) {
                lo = mid;
            } else {
                if ((int)current < frame) {
                    lo = mid;
                }
                if ((int)current >= frame) {
                    hi = mid;
                }
            }
            mid = (lo + hi) / 2;
            current = records[mid].key.frame;
        }
        index = lo;
    } while (0);
    TextureKey* record = &records[index];
    u16 name;
    u8 wrap;
    u8 reverse;
    if (record->key.flag == 0) {
        name = record->texture.name;
        wrap = record->texture.wrap;
        reverse = record->texture.reverse;
    } else {
        u16 index = record->index;
        CurveSeed h;
        h.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (loop * 0x7B929 + index * 0x371097E7) + 0x4BF53;
        h.bytes[2] ^= h.bytes[3];
        h.bytes[1] ^= h.bytes[2];
        h.bytes[0] ^= h.bytes[1];
        if (!(record->key.flag & 2)) {
            TextureRange* range = &((TextureRange*)ranges->datas)[index];
            name = range->texture.name;
            wrap = range->texture.wrap;
            reverse = range->texture.reverse;
            switch (range->mode) {
            case 1:
                reverse = (reverse & 2) | ((h.word >> 16) & 1);
                break;
            case 2:
                reverse = (reverse & 1) | ((h.word >> 16) & 2);
                break;
            case 3:
                reverse = (h.word >> 16) & 3;
                break;
            }
        } else {
            TextureValue* value = &((TextureValue*)random->datas)[(h.word >> 16) % random->count];
            name = value->name;
            wrap = value->wrap;
            reverse = value->reverse;
        }
    }
    *target = (TextureData*)names->datas[name].work;
    pParticle->mParameter.mTextureWrap &= ~(15 << (layer * 4));
    pParticle->mParameter.mTextureWrap |= (wrap & 15) << (layer * 4);
    pParticle->mParameter.mTextureReverse &= ~(3 << (layer * 2));
    pParticle->mParameter.mTextureReverse |= (reverse & 3) << (layer * 2);
}

void createChild(u8* pCmdList, u16 seed, AnimCurveHeader* header,
                 AnimCurveNameTable* names, AnimCurveRandomTable* random,
                 Particle* pParticle, u32 loop) {
    ChildKey* record = (ChildKey*)pCmdList;
    AnimCurveChild* child;
    if (record->key.flag == 0) {
        child = &record->child;
    } else {
        u16 index = record->index;
        CurveSeed h;
        h.word = 0x4BF53 + ((loop * 0x7B929 + index * 0x371097E7) +
                           (seed * 0x3F81F635 + header->randomSeed * 0x30A74193));
        h.bytes[2] ^= h.bytes[3];
        h.bytes[1] ^= h.bytes[2];
        h.bytes[0] ^= h.bytes[1];
        // HYPOTHESIS: child curves only support direct or random records.
        if (record->key.flag & 2) {
            if (!random->count) {
                return;
            }
            child = &((AnimCurveChild*)random->datas)[(h.word >> 16) % random->count];
        }
    }
    EmitterResource* resource = (EmitterResource*)names->datas[child->mNameIndex].work;
    if (resource) {
        if (child->mInherit.type == 0) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(
                    &child->mInherit, pParticle, resource, pParticle->mCalcRemain);
        } else {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(
                    &child->mInherit, pParticle, resource, pParticle->mCalcRemain);
        }
    }
}

void AnimCurveExecuteChild(u8* pCmdList, Particle* pParticle, u32 tick,
                           u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)keys + header->keyTable + header->rangeTable);
    AnimCurveNameTable* names = (AnimCurveNameTable*)((u8*)random + header->randomTable);
    u16 frame;
    u32 loop;
    u16 nextFrame;
    u32 nextLoop;
    int i;
    ChildKey* key;
    int index;
    loop = 0;
    bool lastTurn = false;
    int lo, hi, mid;
    {
        // MATCH-ONLY: the const view keeps this block apart from the later header reads.
        const AnimCurveHeader* curve = header;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if (tick >= curve->frameLength) {
                    frame = curve->frameLength;
                } else {
                    frame = tick;
                }
            } else {
                frame = curve->frameLength * tick / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                loop = tick / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = curve->frameLength;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * curve->frameLength;
                }
            } else {
                loop = tick / (curve->frameLength - 1);
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        if (loop == curve->loopCount && tick % (curve->frameLength - 1) == 0) {
                            lastTurn = true;
                        }
                        frame = 0;
                    } else {
                        frame = (u8)(curve->frameLength - 1);
                    }
                    loop = (u8)(curve->loopCount - 1);
                } else if (loop % 2 == 0) {
                    frame = tick - loop * (curve->frameLength - 1);
                } else {
                    frame = (curve->frameLength - 1) * (loop + 1) - tick;
                }
            }
        } else if (tick >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = curve->frameLength;
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            // MATCH-ONLY: a separate count fixes the float registers.
            u32 count = (u32)(tick * scale / curve->frameLength);
            loop = count;
            frame = (u16)(tick * scale - count * curve->frameLength);
        } else {
            f32 scale = (1.0f + (f32)(curve->frameLength - 1) * curve->loopCount) / life;
            u32 fitted = (u32)(tick * scale);
            loop = fitted / (curve->frameLength - 1);
            if (loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    if (tick == life - 1) {
                        lastTurn = true;
                    }
                    frame = 0;
                } else {
                    frame = (u8)(curve->frameLength - 1);
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = fitted - loop * (curve->frameLength - 1);
            } else {
                frame = (curve->frameLength - 1) * (loop + 1) - fitted;
            }
        }
    }

    nextLoop = 0;
    {
        const AnimCurveHeader* curve = header;
        f32 position;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if ((tick + 1) >= curve->frameLength) {
                    nextFrame = curve->frameLength;
                    // MATCH-ONLY: this unused value keeps the stack slots in order.
                    position = nextFrame;
                } else {
                    nextFrame = (tick + 1);
                }
            } else {
                nextFrame = curve->frameLength * (tick + 1) / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                nextLoop = (tick + 1) / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= curve->loopCount) {
                    nextFrame = curve->frameLength;
                    nextLoop = (u8)(curve->loopCount - 1);
                } else {
                    nextFrame = (tick + 1) - nextLoop * curve->frameLength;
                }
            } else {
                nextLoop = (tick + 1) / (curve->frameLength - 1);
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        nextFrame = 0;
                    } else {
                        nextFrame = (u8)(curve->frameLength - 1);
                    }
                    nextLoop = (u8)(curve->loopCount - 1);
                } else if (nextLoop % 2 == 0) {
                    nextFrame = (tick + 1) - nextLoop * (curve->frameLength - 1);
                } else {
                    nextFrame = (curve->frameLength - 1) * (nextLoop + 1) - 1 - tick;
                }
            }
        } else if ((tick + 1) >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                nextFrame = curve->frameLength;
            } else {
                nextFrame = 0;
            }
            nextLoop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            nextLoop = (u32)((tick + 1) * scale / curve->frameLength);
            position = (tick + 1) * scale - nextLoop * curve->frameLength;
            nextFrame = (u16)position;
        } else {
            f32 scale = (1.0f + (f32)(curve->frameLength - 1) * curve->loopCount) / life;
            u32 fitted = (u32)((tick + 1) * scale);
            nextLoop = fitted / (curve->frameLength - 1);
            if (nextLoop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    nextFrame = 0;
                } else {
                    nextFrame = (u8)(curve->frameLength - 1);
                }
                nextLoop = (u8)(curve->loopCount - 1);
            } else if (nextLoop % 2 == 0) {
                nextFrame = fitted - nextLoop * (curve->frameLength - 1);
            } else {
                nextFrame = (curve->frameLength - 1) * (nextLoop + 1) - fitted;
            }
        }
    }

    // MATCH-ONLY: widened once, before the loop counts are compared.
    u32 end = nextFrame;
    ChildKey* records = (ChildKey*)keys->datas;
    if (loop == nextLoop) {
        if (frame == end) {
            if (!lastTurn) {
                return;
            }
            nextFrame = 1;
        }
        if (frame < nextFrame) {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            // MATCH-ONLY: the original search takes this as a constant argument.
            bool first = true;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        hi = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (record->key.frame < frame) {
                    continue;
                }
                if (nextFrame <= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = false;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        lo = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i >= 0; --i) {
                ChildKey* record = &records[i];
                if (frame < record->key.frame) {
                    continue;
                }
                if (record->key.frame <= nextFrame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
    } else if (header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) {
        // The endpoint belongs to the return pass.
        if (!(loop & 1)) {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = true;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        hi = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (record->key.frame < frame) {
                    continue;
                }
                if (record->key.frame == header->frameLength - 1) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = false;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        lo = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i >= 0; --i) {
                ChildKey* record = &records[i];
                if (frame < record->key.frame) {
                    continue;
                }
                if (record->key.frame == 0) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
        for (u32 pass = loop + 1; pass < nextLoop; ++pass) {
            if (!(loop & 1)) {
                i = 0;
                key = records;
                for (; i < keys->count; ++key, ++i) {
                    ChildKey* record = key;
                    if (record->key.frame == header->frameLength - 1) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            } else {
                i = keys->count - 1;
                ChildKey* record = &records[i];
                for (; i >= 0; --record, --i) {
                    if (record->key.frame == 0) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            }
        }
        if (!(nextLoop & 1)) {
            for (i = 0; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (nextFrame <= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            i = keys->count - 1;
            ChildKey* record = &records[i];
            for (; i >= 0; --record, --i) {
                if (nextFrame >= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
    } else {
        lo = 0;
        hi = keys->count - 1;
        mid = (lo + hi) / 2;
        bool first = true;
        do {
            if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                index = 0;
                break;
            }
            if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                index = hi;
                break;
            }
            u16 current = records[mid].key.frame;
            while (lo < mid) {
                if ((int)frame == current) {
                    hi = mid;
                } else {
                    if ((int)current < frame) {
                        lo = mid;
                    }
                    if ((int)current >= frame) {
                        hi = mid;
                    }
                }
                mid = (lo + hi) / 2;
                current = records[mid].key.frame;
            }
            index = lo;
        } while (0);
        for (i = index; i < keys->count; ++i) {
            ChildKey* record = &records[i];
            if (record->key.frame < frame) {
                continue;
            }
            createChild((u8*)record, seed, header, names, random, pParticle, loop);
        }
        for (u32 pass = loop + 1; pass < nextLoop; ++pass) {
            i = 0;
            key = records;
            for (; i < keys->count; ++key, ++i) {
                ChildKey* record = key;
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
        for (i = 0; i < keys->count; ++i) {
            ChildKey* record = &records[i];
            if (nextFrame <= record->key.frame) {
                break;
            }
            createChild((u8*)record, seed, header, names, random, pParticle, loop);
        }
    }
}

} // namespace ef
} // namespace nw4r

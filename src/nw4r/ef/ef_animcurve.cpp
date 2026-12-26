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
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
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
    int stride = sizeof(KeyPrefix) + components * sizeof(f32);
    int rangeSize = components * 2 * sizeof(f32);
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
            f32* values = (f32*)(leftKey + 1);
            for (; mask; mask >>= 1) {
                if (enabled & mask) {
                    *target = *values;
                }
                ++values;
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
        f32* left = (f32*)leftData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
                left += 2;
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

    f32 t = (position - start) / (end - start);
    KeyPrefix* rightKey = (KeyPrefix*)(data + (hi + 1) * stride);
    u8* mode = leftKey->interpolation;
    bool randomLeft = leftKey->flag != 0;
    bool randomRight = rightKey->flag != 0;
    if (!randomLeft && !randomRight) {
        f32* left = (f32*)(leftKey + 1);
        f32* right = (f32*)(rightKey + 1);
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                f32 a = *left++;
                f32 b = *right++;
                if (a != b) {
                    switch (*mode & 3) {
                    case 0:
                        a += t * (b - a);
                        break;
                    case 1: {
                        if (*mode == 1) {
                            a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                        } else {
                            f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                            f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                            a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                                t * (3.0f + (-2.0f * outSlope - inSlope))));
                        }
                        break;
                    }
                    case 2:
                        break;
                    default:
                        a = 0.0f;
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
        f32* left = (f32*)leftData;
        f32* right = (f32*)(rightKey + 1);
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
                left += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                f32 b = *right++;
                switch (*mode & 3) {
                case 0:
                    a += t * (b - a);
                    break;
                case 1: {
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0.0f;
                    break;
                }
                *target = a;
            }
            ++mode;
            ++target;
        }
    } else if (!randomLeft && randomRight) {
        f32* left = (f32*)(leftKey + 1);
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
        f32* right = (f32*)rightData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                f32 a = *left++;
                f32 b = right[0] + right[1] * (f32)(rightSeed >> 16);
                right += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                switch (*mode & 3) {
                case 0:
                    a += t * (b - a);
                    break;
                case 1: {
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0.0f;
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
        f32* left = (f32*)leftData;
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
        f32* right = (f32*)rightData;
        for (; mask; mask >>= 1) {
            if (enabled & mask) {
                f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
                left += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    leftSeed = leftSeed * 0x343FD + 0x269EC3;
                }
                f32 b = right[0] + right[1] * (f32)(rightSeed >> 16);
                right += 2;
                if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rightSeed = rightSeed * 0x343FD + 0x269EC3;
                }
                switch (*mode & 3) {
                case 0:
                    a += t * (b - a);
                    break;
                case 1: {
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0.0f;
                    break;
                }
                *target = a;
            }
            ++mode;
            ++target;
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

    int stride = sizeof(KeyPrefix) + 3 * sizeof(f32);
    int rangeSize = sizeof(RotationRange);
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
        for (int i = 0; i < 3; ++i) {
            f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
            left += 2;
            if (leftNegative) {
                a = -a;
            }
            *target = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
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

    f32 t = (position - start) / (end - start);
    KeyPrefix* rightKey = (KeyPrefix*)(data + (hi + 1) * stride);
    u8* mode = leftKey->interpolation;
    bool randomLeft = leftKey->flag != 0;
    bool randomRight = rightKey->flag != 0;
    if (!randomLeft && !randomRight) {
        f32* left = (f32*)(leftKey + 1);
        f32* right = (f32*)(rightKey + 1);
        for (int i = 0; i < 3; ++i) {
            f32 a = *left++;
            f32 b = *right++;
            if (a != b) {
                switch (*mode & 3) {
                case 0:
                    a += t * (b - a);
                    break;
                case 1: {
                    if (*mode == 1) {
                        a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                    } else {
                        f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                        f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                        a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                            t * (3.0f + (-2.0f * outSlope - inSlope))));
                    }
                    break;
                }
                case 2:
                    break;
                default:
                    a = 0.0f;
                    break;
                }
            }
            *target = a;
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
        bool leftNegative = false;
        if (((RotationRange*)leftData)->randomSign) {
            if (!(leftSeed & 0x10000)) {
                leftNegative = true;
            }
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        f32* left = (f32*)leftData;
        f32* right = (f32*)(rightKey + 1);
        for (int i = 0; i < 3; ++i) {
            f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
            left += 2;
            if (leftNegative) {
                a = -a;
            }
            f32 b = *right++;
            switch (*mode & 3) {
            case 0:
                a += t * (b - a);
                break;
            case 1: {
                if (*mode == 1) {
                    a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                } else {
                    f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                    f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                    a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                        t * (3.0f + (-2.0f * outSlope - inSlope))));
                }
                break;
            }
            case 2:
                break;
            default:
                a = 0.0f;
                break;
            }
            *target = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
            ++mode;
            ++target;
        }
    } else if (!randomLeft && randomRight) {
        f32* left = (f32*)(leftKey + 1);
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
        bool rightNegative = false;
        if (((RotationRange*)rightData)->randomSign) {
            if (!(rightSeed & 0x10000)) {
                rightNegative = true;
            }
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        f32* right = (f32*)rightData;
        for (int i = 0; i < 3; ++i) {
            f32 a = *left++;
            f32 b = right[0] + right[1] * (f32)(rightSeed >> 16);
            right += 2;
            if (rightNegative) {
                b = -b;
            }
            switch (*mode & 3) {
            case 0:
                a += t * (b - a);
                break;
            case 1: {
                if (*mode == 1) {
                    a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                } else {
                    f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                    f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                    a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                        t * (3.0f + (-2.0f * outSlope - inSlope))));
                }
                break;
            }
            case 2:
                break;
            default:
                a = 0.0f;
                break;
            }
            *target = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                rightSeed = rightSeed * 0x343FD + 0x269EC3;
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
        bool leftNegative = false;
        if (((RotationRange*)leftData)->randomSign) {
            if (!(leftSeed & 0x10000)) {
                leftNegative = true;
            }
            leftSeed = leftSeed * 0x343FD + 0x269EC3;
        }
        f32* left = (f32*)leftData;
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
        bool rightNegative = false;
        if (((RotationRange*)rightData)->randomSign) {
            if (!(rightSeed & 0x10000)) {
                rightNegative = true;
            }
            rightSeed = rightSeed * 0x343FD + 0x269EC3;
        }
        f32* right = (f32*)rightData;
        for (int i = 0; i < 3; ++i) {
            f32 a = left[0] + left[1] * (f32)(leftSeed >> 16);
            left += 2;
            if (leftNegative) {
                a = -a;
            }
            f32 b = right[0] + right[1] * (f32)(rightSeed >> 16);
            right += 2;
            if (rightNegative) {
                b = -b;
            }
            switch (*mode & 3) {
            case 0:
                a += t * (b - a);
                break;
            case 1: {
                if (*mode == 1) {
                    a += t * (t * ((3.0f - 2.0f * t) * (b - a)));
                } else {
                    f32 inSlope = ((*mode >> 2) & 1) == 0 ? 0.0f : 1.5f;
                    f32 outSlope = ((*mode >> 3) & 1) == 0 ? 0.0f : 1.5f;
                    a += t * (b - a) * (outSlope + (t * (t * ((outSlope + inSlope) - 2.0f)) +
                        t * (3.0f + (-2.0f * outSlope - inSlope))));
                }
                break;
            }
            case 2:
                break;
            default:
                a = 0.0f;
                break;
            }
            *target = a;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                leftSeed = leftSeed * 0x343FD + 0x269EC3;
            }
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                rightSeed = rightSeed * 0x343FD + 0x269EC3;
            }
            ++mode;
            ++target;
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
    if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && header->loopCount <= 1) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (tick >= header->frameLength) {
                frame = header->frameLength;
            } else {
                frame = tick;
            }
        } else {
            frame = header->frameLength * tick / life;
        }
    } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            loop = tick / header->frameLength;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
                frame = header->frameLength;
                loop = (u8)(header->loopCount - 1);
            } else {
                frame = tick - loop * header->frameLength;
            }
        } else {
            int span = header->frameLength - 1;
            loop = tick / span;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
                if (header->loopCount % 2 == 0) {
                frame = 0;
            } else {
                frame = (u8)span;
            }
                loop = (u8)(header->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = tick - loop * span;
            } else {
                frame = span * (loop + 1) - tick;
            }
        }
    } else if (tick >= life) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || header->loopCount % 2 != 0) {
            frame = header->frameLength;
        } else {
            frame = 0;
        }
        loop = (u8)(header->loopCount - 1);
    } else if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 scale = header->loopCount * ((f32)header->frameLength / life);
        loop = (u32)(tick * scale / header->frameLength);
        frame = (u16)(tick * scale - loop * header->frameLength);
    } else {
        int span = header->frameLength - 1;
        f32 scale = (1.0f + (f32)span * header->loopCount) / life;
        u32 fitted = (u32)(tick * scale);
        loop = fitted / span;
        if (loop >= header->loopCount) {
            if (header->loopCount % 2 == 0) {
                frame = 0;
            } else {
                frame = (u8)span;
            }
            loop = (u8)(header->loopCount - 1);
        } else if (loop % 2 == 0) {
            frame = fitted - loop * span;
        } else {
            frame = span * (loop + 1) - fitted;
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
    int lo = 0;
    int hi = keys->count - 1;
    int mid = (lo + hi) / 2;
    if ((int)frame < records[0].key.frame) {
        hi = 0;
    } else if (records[hi].key.frame >= (int)frame && (int)frame != records[hi].key.frame) {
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
        hi = lo;
    }

    TextureKey* record = &records[hi];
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
    u32 loop = 0;
    bool lastTurn = false;
    u16 frame;
    if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && header->loopCount <= 1) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (tick >= header->frameLength) {
                frame = header->frameLength;
            } else {
                frame = tick;
            }
        } else {
            frame = header->frameLength * tick / life;
        }
    } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            loop = tick / header->frameLength;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
                frame = header->frameLength;
                loop = (u8)(header->loopCount - 1);
            } else {
                frame = tick - loop * header->frameLength;
            }
        } else {
            int span = header->frameLength - 1;
            loop = tick / span;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= header->loopCount) {
                if (header->loopCount % 2 == 0) {
                    if (loop == header->loopCount && tick % span == 0) {
                        lastTurn = true;
                    }
                    frame = 0;
                } else {
                    frame = (u8)span;
                }
                loop = (u8)(header->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = tick - loop * span;
            } else {
                frame = span * (loop + 1) - tick;
            }
        }
    } else if (tick >= life) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || header->loopCount % 2 != 0) {
            frame = header->frameLength;
        } else {
            frame = 0;
        }
        loop = (u8)(header->loopCount - 1);
    } else if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 scale = header->loopCount * ((f32)header->frameLength / life);
        loop = (u32)(tick * scale / header->frameLength);
        frame = (u16)(tick * scale - loop * header->frameLength);
    } else {
        int span = header->frameLength - 1;
        f32 scale = (1.0f + (f32)span * header->loopCount) / life;
        u32 fitted = (u32)(tick * scale);
        loop = fitted / span;
        if (loop >= header->loopCount) {
            if (header->loopCount % 2 == 0) {
                if (tick == life - 1) {
                    lastTurn = true;
                }
                frame = 0;
            } else {
                frame = (u8)span;
            }
            loop = (u8)(header->loopCount - 1);
        } else if (loop % 2 == 0) {
            frame = fitted - loop * span;
        } else {
            frame = span * (loop + 1) - fitted;
        }
    }

    u32 nextLoop = 0;
    u16 nextFrame;
    if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && header->loopCount <= 1) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if ((tick + 1) >= header->frameLength) {
                nextFrame = header->frameLength;
            } else {
                nextFrame = (tick + 1);
            }
        } else {
            nextFrame = header->frameLength * (tick + 1) / life;
        }
    } else if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            nextLoop = (tick + 1) / header->frameLength;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= header->loopCount) {
                nextFrame = header->frameLength;
                nextLoop = (u8)(header->loopCount - 1);
            } else {
                nextFrame = (tick + 1) - nextLoop * header->frameLength;
            }
        } else {
            int span = header->frameLength - 1;
            nextLoop = (tick + 1) / span;
            if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= header->loopCount) {
                if (header->loopCount % 2 == 0) {
                    nextFrame = 0;
                } else {
                    nextFrame = (u8)span;
                }
                nextLoop = (u8)(header->loopCount - 1);
            } else if (nextLoop % 2 == 0) {
                nextFrame = (tick + 1) - nextLoop * span;
            } else {
                nextFrame = span * (nextLoop + 1) - 1 - tick;
            }
        }
    } else if ((tick + 1) >= life) {
        if (!(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || header->loopCount % 2 != 0) {
            nextFrame = header->frameLength;
        } else {
            nextFrame = 0;
        }
        nextLoop = (u8)(header->loopCount - 1);
    } else if (header->frameLength <= 1 || !(header->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 scale = header->loopCount * ((f32)header->frameLength / life);
        nextLoop = (u32)((tick + 1) * scale / header->frameLength);
        nextFrame = (u16)((tick + 1) * scale - nextLoop * header->frameLength);
    } else {
        int span = header->frameLength - 1;
        f32 scale = (1.0f + (f32)span * header->loopCount) / life;
        u32 fitted = (u32)((tick + 1) * scale);
        nextLoop = fitted / span;
        if (nextLoop >= header->loopCount) {
            if (header->loopCount % 2 == 0) {
                nextFrame = 0;
            } else {
                nextFrame = (u8)span;
            }
            nextLoop = (u8)(header->loopCount - 1);
        } else if (nextLoop % 2 == 0) {
            nextFrame = fitted - nextLoop * span;
        } else {
            nextFrame = span * (nextLoop + 1) - fitted;
        }
    }

    ChildKey* records = (ChildKey*)keys->datas;
    if (loop == nextLoop) {
        if (frame == nextFrame) {
            if (!lastTurn) {
                return;
            }
            nextFrame = 1;
        }
        if (frame < nextFrame) {
            int lo = 0;
            int hi = keys->count - 1;
            int mid = (lo + hi) / 2;
            if ((int)frame < records[0].key.frame || frame == records[0].key.frame) {
                hi = 0;
            } else if (records[hi].key.frame >= frame) {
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
                hi = lo;
            }
            for (int i = hi; i < keys->count; ++i) {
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
            int lo = 0;
            int hi = keys->count - 1;
            int mid = (lo + hi) / 2;
            if ((int)frame < records[0].key.frame) {
                hi = 0;
            } else if (records[hi].key.frame >= (int)frame && (int)frame != records[hi].key.frame) {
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
                hi = lo;
            }
            for (int i = hi; i >= 0; --i) {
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
            int lo = 0;
            int hi = keys->count - 1;
            int mid = (lo + hi) / 2;
            if ((int)frame < records[0].key.frame || frame == records[0].key.frame) {
                hi = 0;
            } else if (records[hi].key.frame >= frame) {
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
                hi = lo;
            }
            for (int i = hi; i < keys->count; ++i) {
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
            int lo = 0;
            int hi = keys->count - 1;
            int mid = (lo + hi) / 2;
            if ((int)frame < records[0].key.frame) {
                hi = 0;
            } else if (records[hi].key.frame >= (int)frame && (int)frame != records[hi].key.frame) {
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
                hi = lo;
            }
            for (int i = hi; i >= 0; --i) {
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
                for (int i = 0; i < keys->count; ++i) {
                    ChildKey* record = &records[i];
                    if (record->key.frame == header->frameLength - 1) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            } else {
                for (int i = keys->count - 1; i >= 0; --i) {
                    ChildKey* record = &records[i];
                    if (record->key.frame == 0) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            }
        }
        if (!(nextLoop & 1)) {
            for (int i = 0; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (nextFrame <= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            for (int i = keys->count - 1; i >= 0; --i) {
                ChildKey* record = &records[i];
                if (record->key.frame <= nextFrame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
    } else {
        int lo = 0;
        int hi = keys->count - 1;
        int mid = (lo + hi) / 2;
        if ((int)frame < records[0].key.frame || frame == records[0].key.frame) {
            hi = 0;
        } else if (records[hi].key.frame >= frame) {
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
            hi = lo;
        }
        for (int i = hi; i < keys->count; ++i) {
            ChildKey* record = &records[i];
            if (record->key.frame < frame) {
                continue;
            }
            createChild((u8*)record, seed, header, names, random, pParticle, loop);
        }
        for (u32 pass = loop + 1; pass < nextLoop; ++pass) {
            for (int i = 0; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
        for (int i = 0; i < keys->count; ++i) {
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

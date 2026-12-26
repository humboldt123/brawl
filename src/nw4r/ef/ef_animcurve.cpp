// nw4r ef_animcurve.cpp (main.dol 0x80166EFC-0x8016B680). The U8, F32, rotation and child
// executors are not written yet.
#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

// Child command record (0xA bytes): an inherit setting followed by the index of
// the child resource in the name table.
struct AnimCurveChild {
    EmitterInheritSetting mInherit; // at 0x0
    u16 mNameIndex;                 // at 0x8
};

// Child curves of random type select one record from the random table.
// Random-table records follow the 16-bit count and start at 0x4.
static AnimCurveChild* GetRandomChild(AnimCurveRandomTable* pTable, u32 index) {
    return reinterpret_cast<AnimCurveChild*>(pTable->datas + index * sizeof(AnimCurveChild));
}

// Mixes a particle's seed, the curve's seed, a loop number and a key value into one random word.
static inline u32 CalcCurveRandom(u16 seed, u16 curveSeed, u32 loop, u16 key) {
    union {
        u32 w;
        u8 b[4];
    } random;

    random.w = (loop * 0x7B929 + key * 0x371097E7) + (seed * 0x3F81F635 + curveSeed * 0x30A74193) + 0x4BF53;
    random.b[2] ^= random.b[3];
    random.b[1] ^= random.b[2];
    random.b[0] ^= random.b[1];
    return random.w;
}

void createChild(u8* pCmdList, u16 seed, AnimCurveHeader* pHeader,
                 AnimCurveNameTable* pNameTable,
                 AnimCurveRandomTable* pRandomTable, Particle* pParticle,
                 u32 life) {
    AnimCurveChild* pChild;

    if (pCmdList[2] == 0) {
        pChild = reinterpret_cast<AnimCurveChild*>(pCmdList + 0xC);
    } else {
        u32 random = CalcCurveRandom(seed, pHeader->randomSeed, life, *reinterpret_cast<u16*>(pCmdList + 0xC));

        // HYPOTHESIS: without the random-table flag the record stays unset, as in the original.
        if (pCmdList[2] & 2) {
            if (pRandomTable->count == 0) {
                return;
            }
            pChild = GetRandomChild(pRandomTable, (random >> 16) % pRandomTable->count);
        }
    }

    u32 resource = pNameTable->datas[pChild->mNameIndex].work;
    if (resource != 0) {
        if (pChild->mInherit.type == 0) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(
                    &pChild->mInherit, pParticle,
                    reinterpret_cast<EmitterResource*>(resource),
                    pParticle->mCalcRemain);
        } else {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(
                    &pChild->mInherit, pParticle,
                    reinterpret_cast<EmitterResource*>(resource),
                    pParticle->mCalcRemain);
        }
    }
}

// A texture reference as the curve data stores it
struct AnimCurveTexture {
    u8 wrap;       // at 0x0
    u8 reverse;    // at 0x1, bit 0: S, bit 1: T
    u16 nameIndex; // at 0x2
};

struct AnimCurveTextureKey {
    enum { TYPE_FIXED = 0, TYPE_RANDOM_TABLE = (1 << 1) };

    u16 frame;    // at 0x0
    u8 valueType; // at 0x2
    u8 unk3[9];   // at 0x3
    union {
        AnimCurveTexture texture; // at 0xC
        u16 rangeIndex;           // at 0xC
    };
};

struct AnimCurveTextureRange {
    enum { REVERSE_FIXED, REVERSE_RANDOM_S, REVERSE_RANDOM_T, REVERSE_RANDOM_ST };

    AnimCurveTexture texture; // at 0x0
    u8 reverseMode;           // at 0x4
};

// Finds the frame of the curve for a particle's age, and how many loops have passed.
static inline void CalcCurveFrame(const AnimCurveHeader* pHeader, u32 tick, u32 life, u16* pFrame, u32* pLoop) {
    u8 flag = pHeader->processFlag;
    *pLoop = 0;

    if (!(flag & AnimCurveHeader::PROC_FLAG_INFLOOP) && pHeader->loopCount <= 1) {
        if (!(flag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (tick >= pHeader->frameLength) {
                *pFrame = pHeader->frameLength;
            } else {
                *pFrame = tick;
            }
        } else {
            *pFrame = pHeader->frameLength * tick / life;
        }
    } else if (!(flag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (pHeader->frameLength <= 1 || !(flag & AnimCurveHeader::PROC_FLAG_TURN)) {
            *pLoop = tick / pHeader->frameLength;
            if (!(flag & AnimCurveHeader::PROC_FLAG_INFLOOP) && *pLoop >= pHeader->loopCount) {
                *pLoop = static_cast<u8>(pHeader->loopCount - 1);
                *pFrame = pHeader->frameLength;
            } else {
                *pFrame = tick - *pLoop * pHeader->frameLength;
            }
        } else {
            int length = pHeader->frameLength - 1;
            *pLoop = tick / length;
            if (!(flag & AnimCurveHeader::PROC_FLAG_INFLOOP) && *pLoop >= pHeader->loopCount) {
                *pLoop = static_cast<u8>(pHeader->loopCount - 1);
                *pFrame = static_cast<u8>(pHeader->loopCount % 2 == 0 ? 0 : length);
            } else if (*pLoop % 2 == 0) {
                *pFrame = tick - *pLoop * length;
            } else {
                *pFrame = length * (*pLoop + 1) - tick;
            }
        }
    } else if (tick >= life) {
        if (!(flag & AnimCurveHeader::PROC_FLAG_TURN) || pHeader->loopCount % 2 != 0) {
            *pFrame = pHeader->frameLength;
        } else {
            *pFrame = 0;
        }
        *pLoop = static_cast<u8>(pHeader->loopCount - 1);
    } else if (pHeader->frameLength <= 1 || !(flag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 speed = static_cast<f32>(pHeader->loopCount) *
                    (static_cast<f32>(pHeader->frameLength) / static_cast<f32>(life));
        *pLoop = static_cast<u32>(static_cast<f32>(tick) * speed / static_cast<f32>(pHeader->frameLength));
        *pFrame = static_cast<f32>(tick) * speed - static_cast<f32>(*pLoop * pHeader->frameLength);
    } else {
        int length = pHeader->frameLength - 1;
        f32 speed = (1.0f + static_cast<f32>(length) * static_cast<f32>(pHeader->loopCount)) / static_cast<f32>(life);
        u32 time = static_cast<u32>(static_cast<f32>(tick) * speed);
        *pLoop = time / length;
        if (*pLoop >= pHeader->loopCount) {
            *pLoop = static_cast<u8>(pHeader->loopCount - 1);
            *pFrame = static_cast<u8>(pHeader->loopCount % 2 == 0 ? 0 : length);
        } else if (*pLoop % 2 == 0) {
            *pFrame = time - *pLoop * length;
        } else {
            *pFrame = length * (*pLoop + 1) - time;
        }
    }
}

// Finds the index of the last key at or before a frame.
template <typename TKey> static inline int FindCurveKey(const TKey* pKeys, int last, int frame) {
    int high = last;
    int low = 0;
    int middle = high / 2;

    if (frame < pKeys[0].frame) {
        return 0;
    }
    if (pKeys[high].frame < frame) {
        return high;
    }
    if (frame == pKeys[high].frame) {
        return high;
    }

    int middleFrame = pKeys[middle].frame;
    while (low < middle) {
        if (frame == middleFrame) {
            low = middle;
        } else {
            if (middleFrame < frame) {
                low = middle;
            }
            if (middleFrame >= frame) {
                high = middle;
            }
        }
        middle = (low + high) / 2;
        middleFrame = pKeys[middle].frame;
    }
    return low;
}

void AnimCurveExecuteTexture(u8* pCmdList, Particle* pParticle, u32 tick, u16 seed, u32 life) {
    const AnimCurveHeader* pHeader = reinterpret_cast<const AnimCurveHeader*>(pCmdList);
    const AnimCurveKey* pKeyTable = reinterpret_cast<const AnimCurveKey*>(pCmdList + sizeof(AnimCurveHeader));
    const AnimCurveRandom* pRangeTable =
        reinterpret_cast<const AnimCurveRandom*>(reinterpret_cast<const u8*>(pKeyTable) + pHeader->keyTable);
    const AnimCurveRandomTable* pRandomTable =
        reinterpret_cast<const AnimCurveRandomTable*>(reinterpret_cast<const u8*>(pRangeTable) + pHeader->rangeTable);
    const AnimCurveNameTable* pNameTable =
        reinterpret_cast<const AnimCurveNameTable*>(reinterpret_cast<const u8*>(pRandomTable) + pHeader->randomTable);

    u16 frame;
    u32 loop;
    CalcCurveFrame(pHeader, tick, life, &frame, &loop);

    TextureData** ppTexture;
    int layer;
    switch (pHeader->kindType) {
    case 14: {
        ppTexture = &pParticle->mParameter.mTexture[0];
        layer = 0;
        break;
    }
    case 15: {
        ppTexture = &pParticle->mParameter.mTexture[1];
        layer = 1;
        break;
    }
    case 16: {
        ppTexture = &pParticle->mParameter.mTexture[2];
        layer = 2;
        break;
    }
    default: {
        return;
    }
    }

    const AnimCurveTextureKey* pKeys = reinterpret_cast<const AnimCurveTextureKey*>(pKeyTable->datas);
    const AnimCurveTextureKey* pKey = &pKeys[FindCurveKey(pKeys, pKeyTable->count - 1, frame)];
    u8 wrap;
    u8 reverse;
    u16 nameIndex;

    if (pKey->valueType == AnimCurveTextureKey::TYPE_FIXED) {
        nameIndex = pKey->texture.nameIndex;
        wrap = pKey->texture.wrap;
        reverse = pKey->texture.reverse;
    } else {
        u16 rangeIndex = pKey->rangeIndex;
        u32 random = CalcCurveRandom(seed, pHeader->randomSeed, loop, rangeIndex);

        if (!(pKey->valueType & AnimCurveTextureKey::TYPE_RANDOM_TABLE)) {
            const AnimCurveTextureRange* pRange =
                reinterpret_cast<const AnimCurveTextureRange*>(pRangeTable->datas + rangeIndex * 8);
            nameIndex = pRange->texture.nameIndex;
            wrap = pRange->texture.wrap;
            reverse = pRange->texture.reverse;

            switch (pRange->reverseMode) {
            case AnimCurveTextureRange::REVERSE_RANDOM_S: {
                reverse = (reverse & 2) | ((random >> 16) & 1);
                break;
            }
            case AnimCurveTextureRange::REVERSE_RANDOM_T: {
                reverse = (reverse & 1) | ((random >> 16) & 2);
                break;
            }
            case AnimCurveTextureRange::REVERSE_RANDOM_ST: {
                reverse = (random >> 16) & 3;
                break;
            }
            }
        } else {
            const AnimCurveTexture* pTexture = &reinterpret_cast<const AnimCurveTexture*>(
                pRandomTable->datas)[(random >> 16) % pRandomTable->count];
            nameIndex = pTexture->nameIndex;
            wrap = pTexture->wrap;
            reverse = pTexture->reverse;
        }
    }

    *ppTexture = reinterpret_cast<TextureData*>(pNameTable->datas[nameIndex].work);
    pParticle->mParameter.mTextureWrap &= ~(0xF << (layer * 4));
    pParticle->mParameter.mTextureWrap |= (wrap & 0xF) << (layer * 4);
    pParticle->mParameter.mTextureReverse &= ~(3 << (layer * 2));
    pParticle->mParameter.mTextureReverse |= (reverse & 3) << (layer * 2);
}

} // namespace ef
} // namespace nw4r

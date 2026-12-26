#pragma once

#include <gf/gf_file_io_handle.h>
#include <types.h>

#ifdef MU_ADV_SEAL_IMPL
#include <mu/adv/mu_seal_figure_status.h>
#endif

class Vec2f;

class tySealListDataManager {
public:
#ifdef MU_ADV_SEAL_IMPL
    muSealFigureStatus::Seal* unk0; // the sticker menu reads the records as this type
#else
    // HYPOTHESIS: anonymous record layout from the 0x64-byte stride and member loads.
    struct {
        u32 unk0;
        u8 unk4[8];
        u32 unkC; // HYPOTHESIS: the line of the sticker's text in the message data
        u8 unk10[0xC];
        u32 unk1C;
        u32 unk20;
        u8 unk24[5];
        u8 unk29; // HYPOTHESIS: distribution mask
        u8 unk2A[0x32];
        u32 unk5C; // HYPOTHESIS: vertex count
        u32* unk60; // HYPOTHESIS: vertex data
    }* unk0;
#endif
    u32* unk4; // HYPOTHESIS: "tySealVertData"
    u32* unk8; // HYPOTHESIS: "tySealVertList"
    u32 unkC;
    u32 unk10;
    u16 unk14[1000];
    u32 unk7E4[1000];
    u32 unk1784[1000];
    bool unk2724[1000];
    u8 unk2B0C[1000];
    u32 unk2EF4;
    u32 unk2EF8; // HYPOTHESIS
    u32 unk2EFC; // HYPOTHESIS
    u32 unk2F00; // HYPOTHESIS: distribution mask
    u32 unk2F04;
    u32 unk2F08[1000];
    bool unk3EA8;
    gfFileIOHandle unk3EAC;
    bool unk3EB0;

    tySealListDataManager(bool load);
    bool isLoadFinish();
    ~tySealListDataManager();
    void setData(u8* data, u32 size);
#ifdef TY_SEAL_LIST_TASK_IMPL
    // HYPOTHESIS: signature from the sortNew call and the sort selector in tySealListTask.
    void sortData(u32 mode, int skip);
#endif
    void sortNew();
    void clearNarrow();
    u32 getSealList(u32 count, u32 start, void** output);
    // HYPOTHESIS: the record's original type name is unknown.
    void* getSealDataId(u32 id);
    bool isPutChara(int chara, u32 id);
    u32 getPutCharaNum(u32 id);
    u32 getPutCharaNo(u32 id, u32 index);
};

// HYPOTHESIS: polygon arguments are arrays of two-float vertices and unsigned counts.
bool isPut(Vec2f* first, u32 firstCount, Vec2f* second, u32 secondCount);
bool isCross(Vec2f* first, u32 firstCount, Vec2f* second, u32 secondCount);
bool isPuttingOn(Vec2f* first, u32 firstCount, Vec2f* second, u32 secondCount, bool both);

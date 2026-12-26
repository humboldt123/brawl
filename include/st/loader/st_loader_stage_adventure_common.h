#pragma once

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gm/gm_global.h>
#include <st/loader/st_loader_stage.h>
#include <types.h>

// One entry of the Subspace Emissary jump table (the "ADSJ" file of ADVENTURE_COMMON.ARC): a jump id leads to a step
// and the start position the fighters appear at there.
// HYPOTHESIS: names; m_isEntrance marks the entry used to enter its step from the outside.
struct stAdvJumpData {
    u32 m_jumpId;                  // 0x00
    u8 m_isEntrance;               // 0x04
    u8 unk5;
    u8 m_isFacingRight;            // 0x06 HYPOTHESIS: the start direction of the first two players (1, else 0xFF)
    u8 unk7;
    u32 m_stepId;                  // 0x08
    char m_startPosNodeName[0x20]; // 0x0C
};
static_assert(sizeof(stAdvJumpData) == 0x2C, "Class is wrong size!");

// The header of the jump table file.
struct stAdvJumpTableHeader {
    u32 m_tag;    // 0x00 'ADSJ'
    u32 m_count;  // 0x04
    u32 unk8;
    u32 unkC;
    u32 m_offset; // 0x10 of the entries, from the header
};

// The loader of the Subspace Emissary common archive (/STAGE/ADVENTURE/ADVENTURE_COMMON.ARC): it keeps the archive with
// the jump table and the radar resources, and resolves the step jumps the adventure asks for.
class stLoaderStageAdventureCommon : public stLoaderStage {
public:
    gfArchive* m_commonArchive;   // 0xCC
    gmAdvData* m_advData;         // 0xD0
    stAdvJumpData* m_jumpTable;   // 0xD4
    u32 m_jumpCount;              // 0xD8
    gfFileIOHandle m_fileHandle;  // 0xDC
    u32 unkE0;

    stLoaderStageAdventureCommon();

    virtual void processBegin();
    virtual ~stLoaderStageAdventureCommon();
    virtual bool isLoad();
    virtual void buildFileName();

    void updateStepId();
    void loadJumpTable();
    void getAdvRadarRes(void** radarData, int* radarSize, void** radarModel, int* radarModelSize);
};
static_assert(sizeof(stLoaderStageAdventureCommon) == 0xE4, "Class is wrong size!");

#pragma once

#include <types.h>

class soModuleAccesser;

// Translates between the ability id Kirby currently wears and the id of the fighter it was copied from; fighters that
// Kirby can copy ask it which of their moves they are playing.
class ftKirbyCopyAbilityIdConverter {
public:
    // HYPOTHESIS: the id spaces, from the callers (status requests, getConstantIntKirby, the Peach shield, initShoot_Common).
    enum ConvertKind {
        Convert_Status = 0,
        Convert_Param = 1,
        Convert_Article = 2,
        Convert_Motion = 3,
        Convert_Num = 4,
    };
    struct IdPair {
        int m_origId; // 0 ends a list
        int m_correctId;
    };
    static const IdPair* s_tables[Convert_Num][55]; // the list for each copied fighter kind

    ftKirbyCopyAbilityIdConverter();
    ~ftKirbyCopyAbilityIdConverter();
    // HYPOTHESIS: argument meanings.
    int convOrigToCorrectId(int unk, int statusKind, soModuleAccesser* moduleAccesser, bool unk2);
    int convCorrectToOrigId(int unk, int statusKind, soModuleAccesser* moduleAccesser, bool unk2);
    int convertId(int index, int statusKind, int value, bool toOrig, bool unk2);
};
extern ftKirbyCopyAbilityIdConverter g_ftKirbyCopyAbilityIdConverter;

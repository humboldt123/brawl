#include <types.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <ft/ft_entry.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>

ftKirbyCopyAbilityIdConverter g_ftKirbyCopyAbilityIdConverter;
const ftKirbyCopyAbilityIdConverter::IdPair* ftKirbyCopyAbilityIdConverter::s_tables[ftKirbyCopyAbilityIdConverter::Convert_Num][55];

// The ids of a copied fighter and the ids Kirby has for the same move. HYPOTHESIS: the lists of Purin, Diddy and Dedede
// have no terminator in the image; the search runs on into the next list.
namespace {
const ftKirbyCopyAbilityIdConverter::IdPair s_metaKnightParamIds[] = {
    { 0xfa0, 0xfd0 }, { 0xfa1, 0xfd1 }, { 0xfa2, 0xfd2 }, { 0xfa3, 0xfd3 }, { 0xfa4, 0xfd4 }, { 0xfa5, 0xfd5 },
    { 0xfa6, 0xfd6 }, { 0xfa7, 0xfd7 }, { 0xfa8, 0xfd8 }, { 0xfa9, 0xfd9 }, { 0xfaa, 0xfda }, { 0x5dc0, 0x5dd6 },
    { 0xfab, 0xfdb }, { 0xfac, 0xfdc }, { 0xfad, 0xfdd }, { 0xfae, 0xfde }, { 0x5dc1, 0x5dd7 }, { 0xfaf, 0xfdf },
    { 0xfb0, 0xfe0 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_sonicParamIds[] = {
    { 0xfa0, 0xfe8 }, { 0xfa1, 0xfe9 }, { 0xfa2, 0xfea }, { 0x5dc0, 0x5ddb }, { 0x5dc1, 0x5ddc }, { 0xfa3, 0xfeb },
    { 0xfa4, 0xfec }, { 0xfa5, 0xfed }, { 0xfa6, 0xfee }, { 0xfa7, 0xfef }, { 0xfa8, 0xff0 }, { 0x5dc2, 0x5ddd },
    { 0xfa9, 0xff1 }, { 0xfaa, 0xff2 }, { 0xfab, 0xff3 }, { 0xfac, 0xff4 }, { 0xfad, 0xff5 }, { 0xfae, 0xff6 },
    { 0x5dc3, 0x5dde }, { 0xfaf, 0xff7 }, { 0xfb0, 0xff8 }, { 0x5dc4, 0x5ddf }, { 0xfb1, 0xff9 }, { 0x5dc5, 0x5de0 },
    { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_sonicStatusIds[] = {
    { 0x112, 0x139 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_foxParamIds[] = {
    { 0xfa0, 0xffa }, { 0xfa1, 0xffb }, { 0xfa2, 0xffc }, { 0xfa3, 0xffd }, { 0xfa4, 0xffe }, { 0xfa5, 0xfff },
    { 0x5dc0, 0x5de1 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_foxStatusIds[] = {
    { 0x112, 0x141 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_falcoParamIds[] = {
    { 0xfa0, 0x1000 }, { 0xfa1, 0x1001 }, { 0xfa2, 0x1002 }, { 0xfa3, 0x1003 }, { 0xfa4, 0x1004 }, { 0xfa5, 0x1005 },
    { 0x5dc0, 0x5de2 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_falcoStatusIds[] = {
    { 0x112, 0x142 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_wolfParamIds[] = {
    { 0xfa0, 0x1006 }, { 0xfa1, 0x1007 }, { 0xfa2, 0x1008 }, { 0xfa3, 0x1009 }, { 0xfa4, 0x100a }, { 0xfa5, 0x100b },
    { 0x5dc0, 0x5de3 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_wolfStatusIds[] = {
    { 0x112, 0x143 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeLizardonParamIds[] = {
    { 0xfa0, 0x100c }, { 0xfa1, 0x100d }, { 0xfa2, 0x100e }, { 0xfa3, 0x100f }, { 0xfa4, 0x1010 }, { 0xfa5, 0x1011 },
    { 0x5dc0, 0x5de4 }, { 0xfa6, 0x1012 }, { 0xfa7, 0x1013 }, { 0xfa8, 0x1014 }, { 0xfa9, 0x1015 }, { 0xfaa, 0x1016 },
    { 0xfab, 0x1017 }, { 0xfac, 0x1018 }, { 0xfad, 0x1019 }, { 0x5dc1, 0x5de5 }, { 0x5dc2, 0x5de6 },
    { 0xfae, 0x101a }, { 0xfaf, 0x101b }, { 0xfb0, 0x101c }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeLizardonStatusIds[] = {
    { 0x112, 0x144 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeFushigisouParamIds[] = {
    { 0x5dc0, 0x5de7 }, { 0xfa0, 0x101d }, { 0xfa1, 0x101e }, { 0x5dc1, 0x5de8 }, { 0x5dc2, 0x5de9 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeFushigisouStatusIds[] = {
    { 0x112, 0x145 }, { 0x117, 0x146 }, { 0x118, 0x147 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeZenigameParamIds[] = {
    { 0x5dc0, 0x5dea }, { 0xfa0, 0x101f }, { 0xfa1, 0x1020 }, { 0xfa2, 0x1021 }, { 0xfa3, 0x1022 }, { 0xfa4, 0x1023 },
    { 0xfa5, 0x1024 }, { 0x5dc1, 0x5deb }, { 0xfa6, 0x1025 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pokeZenigameStatusIds[] = {
    { 0x112, 0x148 }, { 0x117, 0x149 }, { 0x118, 0x14a }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_peachParamIds[] = {
    { 0xfa0, 0x1026 }, { 0xfa1, 0x1027 }, { 0xfa2, 0x1028 }, { 0xfa3, 0x1029 }, { 0xfa4, 0x102a }, { 0x5dc0, 0x5dec },
    { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_peachStatusIds[] = {
    { 0x112, 0x156 }, { 0x11d, 0x157 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_peachArticleIds[] = {
    { 0x1, 0x1 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_popoParamIds[] = {
    { 0xfa0, 0x102b }, { 0xfa1, 0x102c }, { 0xfa2, 0x102d }, { 0xfa3, 0x102e }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_snakeParamIds[] = {
    { 0xfa0, 0x102f }, { 0xfa1, 0x1030 }, { 0xfa2, 0x1031 }, { 0xfa3, 0x1032 }, { 0xfa4, 0x1033 }, { 0xfa5, 0x1034 },
    { 0xfa6, 0x1035 }, { 0xfa7, 0x1036 }, { 0xfa8, 0x1037 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_snakeStatusIds[] = {
    { 0x122, 0x15d }, { 0x123, 0x15e }, { 0x125, 0x160 }, { 0x124, 0x15f }, { 0x126, 0x161 }, { 0x127, 0x162 },
    { 0x128, 0x163 }, { 0x12b, 0x166 }, { 0x12a, 0x165 }, { 0x129, 0x164 }, { 0x12c, 0x167 }, { 0x12d, 0x168 },
    { 0x12e, 0x169 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_snakeMotionIds[] = {
    { 0x1de, 0x261 }, { 0x1e4, 0x267 }, { 0x1df, 0x262 }, { 0x1e5, 0x268 }, { 0x1dc, 0x25f }, { 0x1e2, 0x265 },
    { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_yoshiStatusIds[] = {
    { 0x112, 0x159 }, { 0x117, 0x15a }, { 0x118, 0x15b }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_zeldaParamIds[] = {
    { 0xfa0, 0x1038 }, { 0x5dc0, 0x5ded }, { 0xfa1, 0x1039 }, { 0xfa2, 0x103a }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_sheikStatusIds[] = {
    { 0x112, 0x16b }, { 0x117, 0x16c }, { 0x118, 0x16d }, { 0x119, 0x16e }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_sheikParamIds[] = {
    { 0xfa0, 0x103b }, { 0xfa1, 0x103c }, { 0xfa2, 0x103d }, { 0xfa3, 0x103e }, { 0xfa4, 0x103f }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_lucasStatusIds[] = {
    { 0x112, 0x16f }, { 0x117, 0x170 }, { 0x118, 0x171 }, { 0x119, 0x172 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_lucasParamIds[] = {
    { 0x5dc0, 0x5dee }, { 0x5dc1, 0x5def }, { 0x5dc2, 0x5df0 }, { 0xfa0, 0x1040 }, { 0xfa1, 0x1041 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_nessStatusIds[] = {
    { 0x112, 0x173 }, { 0x117, 0x174 }, { 0x118, 0x175 }, { 0x119, 0x176 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_nessParamIds[] = {
    { 0x5dc0, 0x5df1 }, { 0x5dc1, 0x5df2 }, { 0x5dc2, 0x5df3 }, { 0xfa0, 0x1042 }, { 0xfa1, 0x1043 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_donkeyParamIds[] = {
    { 0x5dc0, 0x5df4 }, { 0x5dc1, 0x5df5 }, { 0xfa0, 0x1044 }, { 0xfa1, 0x1045 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_ikeParamIds[] = {
    { 0x5dc0, 0x5df6 }, { 0x5dc1, 0x5df7 }, { 0x5dc2, 0x5df8 }, { 0xfa0, 0x1046 }, { 0xfa1, 0x1047 },
    { 0xfa2, 0x1048 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_ikeStatusIds[] = {
    { 0x112, 0x17c }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_marthParamIds[] = {
    { 0x5dc0, 0x5df9 }, { 0x5dc1, 0x5dfa }, { 0x5dc2, 0x5dfb }, { 0xfa0, 0x1049 }, { 0xfa1, 0x104a }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_marthStatusIds[] = {
    { 0x112, 0x180 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_purinParamIds[] = {
    { 0x5dc0, 0x5dfc }, { 0x5dc1, 0x5dfd }, { 0xfa0, 0x104b }, { 0xfa1, 0x104c }, { 0xfa2, 0x104d },
    { 0xfa3, 0x104e }, { 0xfa4, 0x104f }, { 0xfa5, 0x1050 }, { 0xfa6, 0x1051 }, { 0xfa7, 0x1052 }, { 0xfa8, 0x1053 },
    { 0xfa9, 0x1054 }, { 0xfaa, 0x1055 }, { 0xfab, 0x1056 }, { 0xfac, 0x1057 }, { 0x5dc2, 0x5dfe }, { 0xfad, 0x1058 },
    { 0xfae, 0x1059 }, { 0xfaf, 0x105a }, { 0xfb0, 0x105b }, { 0xfb1, 0x105c }, { 0xfb2, 0x105d }, { 0xfb3, 0x105e },
    { 0xfb4, 0x105f }, { 0xfb5, 0x1060 }, { 0xfb6, 0x1061 }, { 0x5dc3, 0x5dff }, { 0xfb7, 0x1062 }, { 0xfb8, 0x1063 },
    { 0xfb9, 0x1064 }, { 0xfba, 0x1065 }, { 0xfbb, 0x1066 }, { 0xfbc, 0x1067 }, { 0xfbd, 0x1068 }, { 0xfbe, 0x1069 },
    { 0xfbf, 0x106a }, { 0xfc0, 0x106b }, { 0xfc1, 0x106c }, { 0xfc2, 0x106d }, { 0xfc3, 0x106e }, { 0xfc4, 0x106f },
    { 0xfc5, 0x1070 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_purinStatusIds[] = {
    { 0x112, 0x184 }, { 0x117, 0x185 }, { 0x118, 0x186 }, { 0x119, 0x187 }, { 0x11a, 0x188 }, { 0x11b, 0x189 },
    { 0x11c, 0x18a }, { 0x11d, 0x18b },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_diddyParamIds[] = {
    { 0xfa0, 0x1071 }, { 0xfa1, 0x1072 }, { 0xfa2, 0x1073 }, { 0xfa3, 0x1074 }, { 0xfa4, 0x1075 }, { 0xfa5, 0x1076 },
    { 0xfa6, 0x1077 }, { 0x5dc0, 0x5e00 }, { 0xfa7, 0x1078 }, { 0xfa8, 0x1079 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_diddyStatusIds[] = {
    { 0x112, 0x18c }, { 0x117, 0x18d }, { 0x118, 0x18e }, { 0x119, 0x18f }, { 0x11a, 0x190 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_robotParamIds[] = {
    { 0xfa0, 0x107a }, { 0xfa1, 0x107b }, { 0xfa2, 0x107c }, { 0xfa3, 0x107d }, { 0xfa4, 0x107e }, { 0xfa5, 0x107f },
    { 0xfa6, 0x1080 }, { 0xfa7, 0x1081 }, { 0xfa8, 0x1082 }, { 0xfa9, 0x1083 }, { 0xfaa, 0x1084 }, { 0x5dc0, 0x5e01 },
    { 0x5dc1, 0x5e02 }, { 0xfab, 0x1085 }, { 0xfac, 0x1086 }, { 0xfad, 0x1087 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_robotStatusIds[] = {
    { 0x112, 0x191 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_dededeParamIds[] = {
    { 0x5dc0, 0x5e03 }, { 0xfa0, 0x1088 }, { 0xfa1, 0x1089 }, { 0xfa2, 0x108a }, { 0xfa3, 0x108b }, { 0xfa4, 0x108c },
    { 0xfa5, 0x108d }, { 0xfa6, 0x108e }, { 0x5dc1, 0x5e04 }, { 0xfa7, 0x108f }, { 0xfa8, 0x1090 }, { 0xfa9, 0x1091 },
    { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_dededeStatusIds[] = {
    { 0x112, 0x192 }, { 0x117, 0x193 }, { 0x118, 0x194 }, { 0x119, 0x195 }, { 0x11a, 0x196 }, { 0x11b, 0x197 },
    { 0x11c, 0x198 }, { 0x11d, 0x199 }, { 0x11e, 0x19a }, { 0x11f, 0x19b }, { 0x120, 0x19c }, { 0x121, 0x19d },
    { 0x122, 0x19e }, { 0x123, 0x19f }, { 0x124, 0x1a0 }, { 0x125, 0x1a1 }, { 0x126, 0x1a2 }, { 0x127, 0x1a3 },
    { 0x128, 0x1a4 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_gameWatchParamIds[] = {
    { 0xfa0, 0x10c0 }, { 0x5dc0, 0x5e0d }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_sZeroSuitParamIds[] = {
    { 0xfa0, 0x10c1 }, { 0xfa1, 0x10c2 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pitParamIds[] = {
    { 0xfa0, 0x10bd }, { 0x5dc0, 0x5e0c }, { 0xfa1, 0x10be }, { 0xfa2, 0x10bf }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_pikachuParamIds[] = {
    { 0xfa0, 0xfcc }, { 0xfa1, 0xfcd }, { 0xfa2, 0xfce }, { 0xfa3, 0xfcf }, { 0x5dc0, 0x5dd5 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_captainParamIds[] = {
    { 0xfa0, 0xfc7 }, { 0xfa1, 0xfc8 }, { 0xfa2, 0xfc9 }, { 0xfa3, 0xfca }, { 0xfa4, 0xfcb }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_ganonParamIds[] = {
    { 0xfa0, 0x1096 }, { 0xfa1, 0x1097 }, { 0xfa2, 0x1098 }, { 0xfa3, 0x1099 }, { 0xfa4, 0x109a }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_linkParamIds[] = {
    { 0xfa0, 0x109b }, { 0xfa1, 0x109c }, { 0xfa2, 0x109d }, { 0xfa3, 0x109e }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_toonLinkParamIds[] = {
    { 0xfa0, 0x109f }, { 0xfa1, 0x10a0 }, { 0xfa2, 0x10a1 }, { 0xfa3, 0x10a2 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_lucarioParamIds[] = {
    { 0x5dc0, 0x5e06 }, { 0xfa0, 0x10a3 }, { 0xfa1, 0x10a4 }, { 0xfa2, 0x10a5 }, { 0x5dc1, 0x5e07 },
    { 0xfa3, 0x10a6 }, { 0xfa4, 0x10a7 }, { 0xfa5, 0x10a8 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_lucarioStatusIds[] = {
    { 0x112, 0x1aa }, { 0x117, 0x1ab }, { 0x118, 0x1ac }, { 0x119, 0x1ad }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_samusParamIds[] = {
    { 0x5dc0, 0x5e08 }, { 0xfa0, 0x10a9 }, { 0xfa1, 0x10aa }, { 0xfa2, 0x10ab }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_samusStatusIds[] = {
    { 0x112, 0x1ae }, { 0x117, 0x1af }, { 0x118, 0x1b0 }, { 0x119, 0x1b1 }, { 0x11a, 0x1b2 }, { 0x11b, 0x1b3 },
    { 0x11c, 0x1b4 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_koopaParamIds[] = {
    { 0xfa0, 0x10ac }, { 0xfa1, 0x10ad }, { 0xfa2, 0x10ae }, { 0xfa3, 0x10af }, { 0xfa4, 0x10b0 }, { 0xfa5, 0x10b1 },
    { 0x5dc0, 0x5e09 }, { 0xfa6, 0x10b2 }, { 0xfa7, 0x10b3 }, { 0xfa8, 0x10b4 }, { 0xfa9, 0x10b5 }, { 0xfaa, 0x10b6 },
    { 0xfab, 0x10b7 }, { 0xfac, 0x10b8 }, { 0xfad, 0x10b9 }, { 0x5dc1, 0x5e0a }, { 0x5dc2, 0x5e0b },
    { 0xfae, 0x10ba }, { 0xfaf, 0x10bb }, { 0xfb0, 0x10bc }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_koopaStatusIds[] = {
    { 0x112, 0x1b5 }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_warioParamIds[] = {
    { 0x5dc0, 0x5dd8 }, { 0x5dc1, 0x5dd9 }, { 0xfa0, 0xfe1 }, { 0xfa1, 0xfe2 }, { 0xfa2, 0xfe3 }, { 0xfa3, 0xfe4 },
    { 0xfa4, 0xfe5 }, { 0xfa5, 0xfe6 }, { 0xfa6, 0xfe7 }, { 0x5dc2, 0x5dda }, { 0, 0 },
};
const ftKirbyCopyAbilityIdConverter::IdPair s_warioStatusIds[] = {
    { 0x112, 0x14b }, { 0x117, 0x14c }, { 0x118, 0x14d }, { 0x119, 0x14e }, { 0x11a, 0x14f }, { 0x11b, 0x150 },
    { 0x11c, 0x151 }, { 0x11d, 0x152 }, { 0x11e, 0x153 }, { 0x11f, 0x154 }, { 0x120, 0x155 }, { 0, 0 },
};
}

ftKirbyCopyAbilityIdConverter::ftKirbyCopyAbilityIdConverter() {
    s_tables[Convert_Param][Fighter_MetaKnight] = s_metaKnightParamIds;
    s_tables[Convert_Param][Fighter_Captain] = s_captainParamIds;
    s_tables[Convert_Param][Fighter_Pikachu] = s_pikachuParamIds;
    s_tables[Convert_Param][Fighter_Sonic] = s_sonicParamIds;
    s_tables[Convert_Status][Fighter_Sonic] = s_sonicStatusIds;
    s_tables[Convert_Param][Fighter_Peach] = s_peachParamIds;
    s_tables[Convert_Status][Fighter_Peach] = s_peachStatusIds;
    s_tables[Convert_Article][Fighter_Peach] = s_peachArticleIds;
    s_tables[Convert_Param][Fighter_Popo] = s_popoParamIds;
    s_tables[Convert_Param][Fighter_Snake] = s_snakeParamIds;
    s_tables[Convert_Status][Fighter_Snake] = s_snakeStatusIds;
    s_tables[Convert_Motion][Fighter_Snake] = s_snakeMotionIds;
    s_tables[Convert_Param][Fighter_Fox] = s_foxParamIds;
    s_tables[Convert_Status][Fighter_Fox] = s_foxStatusIds;
    s_tables[Convert_Param][Fighter_Falco] = s_falcoParamIds;
    s_tables[Convert_Status][Fighter_Falco] = s_falcoStatusIds;
    s_tables[Convert_Param][Fighter_Wolf] = s_wolfParamIds;
    s_tables[Convert_Status][Fighter_Wolf] = s_wolfStatusIds;
    s_tables[Convert_Param][Fighter_PokeLizardon] = s_pokeLizardonParamIds;
    s_tables[Convert_Status][Fighter_PokeLizardon] = s_pokeLizardonStatusIds;
    s_tables[Convert_Param][Fighter_PokeFushigisou] = s_pokeFushigisouParamIds;
    s_tables[Convert_Status][Fighter_PokeFushigisou] = s_pokeFushigisouStatusIds;
    s_tables[Convert_Param][Fighter_PokeZenigame] = s_pokeZenigameParamIds;
    s_tables[Convert_Status][Fighter_PokeZenigame] = s_pokeZenigameStatusIds;
    s_tables[Convert_Param][Fighter_Link] = s_linkParamIds;
    s_tables[Convert_Param][Fighter_Wario] = s_warioParamIds;
    s_tables[Convert_Status][Fighter_Wario] = s_warioStatusIds;
    s_tables[Convert_Param][Fighter_WarioMan] = s_warioParamIds;
    s_tables[Convert_Status][Fighter_WarioMan] = s_warioStatusIds;
    s_tables[Convert_Status][Fighter_Yoshi] = s_yoshiStatusIds;
    s_tables[Convert_Param][Fighter_Zelda] = s_zeldaParamIds;
    s_tables[Convert_Status][Fighter_Sheik] = s_sheikStatusIds;
    s_tables[Convert_Param][Fighter_Sheik] = s_sheikParamIds;
    s_tables[Convert_Status][Fighter_Lucas] = s_lucasStatusIds;
    s_tables[Convert_Param][Fighter_Lucas] = s_lucasParamIds;
    s_tables[Convert_Status][Fighter_Ness] = s_nessStatusIds;
    s_tables[Convert_Param][Fighter_Ness] = s_nessParamIds;
    s_tables[Convert_Param][Fighter_Donkey] = s_donkeyParamIds;
    s_tables[Convert_Param][Fighter_Ike] = s_ikeParamIds;
    s_tables[Convert_Status][Fighter_Ike] = s_ikeStatusIds;
    s_tables[Convert_Param][Fighter_Marth] = s_marthParamIds;
    s_tables[Convert_Status][Fighter_Marth] = s_marthStatusIds;
    s_tables[Convert_Param][Fighter_Purin] = s_purinParamIds;
    s_tables[Convert_Status][Fighter_Purin] = s_purinStatusIds;
    s_tables[Convert_Param][Fighter_Diddy] = s_diddyParamIds;
    s_tables[Convert_Status][Fighter_Diddy] = s_diddyStatusIds;
    s_tables[Convert_Param][Fighter_Robot] = s_robotParamIds;
    s_tables[Convert_Status][Fighter_Robot] = s_robotStatusIds;
    s_tables[Convert_Param][Fighter_Dedede] = s_dededeParamIds;
    s_tables[Convert_Status][Fighter_Dedede] = s_dededeStatusIds;
    s_tables[Convert_Param][Fighter_Ganon] = s_ganonParamIds;
    s_tables[Convert_Param][Fighter_Lucario] = s_lucarioParamIds;
    s_tables[Convert_Param][Fighter_ToonLink] = s_toonLinkParamIds;
    s_tables[Convert_Status][Fighter_Lucario] = s_lucarioStatusIds;
    s_tables[Convert_Param][Fighter_Samus] = s_samusParamIds;
    s_tables[Convert_Status][Fighter_Samus] = s_samusStatusIds;
    s_tables[Convert_Param][Fighter_Koopa] = s_koopaParamIds;
    s_tables[Convert_Status][Fighter_Koopa] = s_koopaStatusIds;
    s_tables[Convert_Param][Fighter_GameWatch] = s_gameWatchParamIds;
    s_tables[Convert_Param][Fighter_SZeroSuit] = s_sZeroSuitParamIds;
    s_tables[Convert_Param][Fighter_Pit] = s_pitParamIds;
}

int ftKirbyCopyAbilityIdConverter::convertId(int index, int statusKind, int value, bool toOrig, bool unk2)
{
    const IdPair* entry;
    if (index <= -1 || index >= 4) {
        entry = 0;
    } else if (value <= -1 || value >= 55) {
        entry = 0;
    } else {
        entry = s_tables[index][value];
    }
    if (entry == 0) {
        return statusKind;
    }
    for (; entry->m_origId != 0; entry++) {
        if (!toOrig) {
            if (entry->m_origId == statusKind) {
                return entry->m_correctId;
            }
        } else if (entry->m_correctId == statusKind) {
            return entry->m_origId;
        }
    }
    return statusKind;
}

int ftKirbyCopyAbilityIdConverter::convOrigToCorrectId(int unk, int statusKind, soModuleAccesser* moduleAccesser, bool unk2)
{
    if (moduleAccesser->getStageObject().soGetSubKind() == 5) {
        int value = moduleAccesser->getWorkManageModule().getInt(0x10000048);
        return convertId(unk, statusKind, value, false, unk2);
    }
    return statusKind;
}

int ftKirbyCopyAbilityIdConverter::convCorrectToOrigId(int unk, int statusKind, soModuleAccesser* moduleAccesser, bool unk2)
{
    if (moduleAccesser->getStageObject().soGetSubKind() == 5) {
        int value = moduleAccesser->getWorkManageModule().getInt(0x10000048);
        return convertId(unk, statusKind, value, true, unk2);
    }
    return statusKind;
}

ftKirbyCopyAbilityIdConverter::~ftKirbyCopyAbilityIdConverter() { }

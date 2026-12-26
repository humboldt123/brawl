// The weak copies of the base class: the order of its overrides.
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#include <ft/ft_param_customize_module_impl.h>
#include <ft/ft_util.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/stageobject.h>
#include <types.h>
#include <ft/ft_common_data_accesser.h>

ftParamCustomizeModuleImpl::ftParamCustomizeModuleImpl(soModuleAccesser* accsr) :
    m_moduleAccsr(accsr), m_customizeBits(0), m_walkSpeedMul(1.0f) {
    reconstruct();
}

ftParamCustomizeModuleImpl::~ftParamCustomizeModuleImpl() { }

void ftParamCustomizeModuleImpl::activate() {
    soParamCustomizeModuleImpl::activate();
}

// HYPOTHESIS: word views of a fighter's parameter file and of its extra parameter block; the fields are named by offset.
struct ftParamWords {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    int unk28;
    float unk2C;
    int unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    int unk60;
    float unk64;
    float unk68;
    float unk6C;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    int unk8C;
    float unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    float unkB0;
    float unkB4;
    float unkB8;
    float unkBC;
    float unkC0;
    float unkC4;
    float unkC8;
    float unkCC;
    float unkD0;
    float unkD4;
    float unkD8;
    float unkDC;
    float unkE0;
    float unkE4;
    int unkE8;
    int unkEC;
    float unkF0;
    float unkF4;
    float unkF8;
    float unkFC;
    float unk100;
    float unk104;
    float unk108;
    float unk10C;
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    float unk120;
    float unk124;
    float unk128;
    float unk12C;
    float unk130;
    float unk134;
    float unk138;
    float unk13C;
    float unk140;
    float unk144;
    float unk148;
    float unk14C;
    float unk150;
    int unk154;
    int unk158;
    float unk15C;
    float unk160;
    float unk164;
    float unk168;
    float unk16C;
    float unk170;
    int unk174;
    float unk178;
    float unk17C;
    int unk180;
    int unk184;
    float unk188;
    float unk18C;
    float unk190;
    float unk194;
    float unk198;
    float unk19C;
    float unk1A0;
    float unk1A4;
    int unk1A8;
    float unk1AC;
    float unk1B0;
    float unk1B4;
    float unk1B8;
    float unk1BC;
    float unk1C0;
    float unk1C4;
    float unk1C8;
    int unk1CC;
    float unk1D0;
    float unk1D4;
    float unk1D8;
    float unk1DC;
    int unk1E0;
    float unk1E4;
    float unk1E8;
    float unk1EC;
    float unk1F0;
    float unk1F4;
    float unk1F8;
    float unk1FC;
    float unk200;
    float unk204;
    float unk208;
    float unk20C;
    float unk210;
    float unk214;
    float unk218;
    float unk21C;
    float unk220;
    float unk224;
    float unk228;
    float unk22C;
    float unk230;
    float unk234;
    float unk238;
    float unk23C;
    float unk240;
    float unk244;
    float unk248;
    float unk24C;
    float unk250;
    float unk254;
    float unk258;
    float unk25C;
    float unk260;
    float unk264;
    float unk268;
    float unk26C;
    float unk270;
    float unk274;
    float unk278;
    float unk27C;
    float unk280;
    float unk284;
    float unk288;
    int unk28C;
    int unk290;
    int unk294;
    float unk298;
    int unk29C;
    float unk2A0;
    float unk2A4;
    float unk2A8;
    float unk2AC;
    float unk2B0;
    float unk2B4;
    float unk2B8;
    float unk2BC;
    int unk2C0;
    int unk2C4;
    int unk2C8;
    int unk2CC;
    int unk2D0;
    int unk2D4;
    int unk2D8;
    int unk2DC;
    int unk2E0;
};
struct ftParamEtcWords {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    void* unk2C;
    void* unk30;
    void* unk34;
    void* unk38;
    void* unk3C;
    void* unk40;
    void* unk44;
    void* unk48;
};

void ftParamCustomizeModuleImpl::reconstruct() {
    int kind = m_moduleAccsr->getStageObject().soGetSubKind();
    ftParamEtcWords* etc = reinterpret_cast<ftParamEtcWords*>(g_ftCommonDataAccesser.getParamEtc(static_cast<ftKind>(kind)));
    for (int variation = 0; variation < 2; variation++) {
        ftParamWords* param = reinterpret_cast<ftParamWords*>(g_ftCommonDataAccesser.getParam(static_cast<ftKind>(kind), variation));
        m_paramFloat[variation][0] = param->unk0;
        m_paramFloat[variation][1] = param->unk4;
        m_paramFloat[variation][2] = param->unk8;
        m_paramFloat[variation][3] = param->unkC;
        m_paramFloat[variation][4] = param->unk10;
        m_paramFloat[variation][5] = param->unk14;
        m_paramFloat[variation][6] = param->unk18;
        m_paramFloat[variation][7] = param->unk1C;
        m_paramFloat[variation][8] = param->unk20;
        m_paramFloat[variation][9] = param->unk24;
        m_paramFloat[variation][10] = param->unk2C;
        m_paramFloat[variation][11] = param->unk34;
        m_paramFloat[variation][12] = param->unk38;
        m_paramFloat[variation][13] = param->unk3C;
        m_paramFloat[variation][14] = param->unk40;
        m_paramFloat[variation][15] = param->unk44;
        m_paramFloat[variation][16] = param->unk48;
        m_paramFloat[variation][17] = param->unk4C;
        m_paramFloat[variation][18] = param->unk50;
        m_paramFloat[variation][19] = param->unk54;
        m_paramFloat[variation][20] = param->unk58;
        m_paramFloat[variation][21] = param->unk5C;
        m_paramFloat[variation][22] = param->unk64;
        m_paramFloat[variation][23] = param->unk68;
        m_paramFloat[variation][24] = param->unk6C;
        m_paramFloat[variation][25] = param->unk70;
        m_paramFloat[variation][26] = param->unk74;
        m_paramFloat[variation][27] = param->unk78;
        m_paramFloat[variation][28] = param->unk7C;
        m_paramFloat[variation][29] = param->unk80;
        m_paramFloat[variation][30] = param->unk84;
        m_paramFloat[variation][31] = param->unk88;
        m_paramFloat[variation][32] = param->unk90;
        m_paramFloat[variation][33] = param->unk94;
        m_paramFloat[variation][34] = param->unk98;
        m_paramFloat[variation][35] = param->unk9C;
        m_paramFloat[variation][36] = param->unkA0;
        m_paramFloat[variation][37] = param->unkA4;
        m_paramFloat[variation][38] = param->unkA8;
        m_paramFloat[variation][39] = param->unkAC;
        m_paramFloat[variation][40] = param->unkB0;
        m_paramFloat[variation][41] = param->unkB4;
        m_paramFloat[variation][42] = param->unkB8;
        m_paramFloat[variation][43] = param->unkBC;
        m_paramFloat[variation][44] = param->unkC0;
        m_paramFloat[variation][45] = param->unkC4;
        m_paramFloat[variation][46] = param->unkC8;
        m_paramFloat[variation][47] = param->unkCC;
        m_paramFloat[variation][48] = param->unkD0;
        m_paramFloat[variation][49] = param->unkD4;
        m_paramFloat[variation][50] = param->unkD8;
        m_paramFloat[variation][51] = param->unkDC;
        m_paramFloat[variation][52] = param->unkE0;
        m_paramFloat[variation][53] = param->unkE4;
        m_paramFloat[variation][54] = param->unkF0;
        m_paramFloat[variation][55] = param->unkF4;
        m_paramFloat[variation][56] = param->unkF8;
        m_paramFloat[variation][57] = param->unkFC;
        m_paramFloat[variation][58] = param->unk100;
        m_paramFloat[variation][59] = param->unk104;
        m_paramFloat[variation][60] = param->unk108;
        m_paramFloat[variation][61] = param->unk10C;
        m_paramFloat[variation][62] = param->unk110;
        m_paramFloat[variation][63] = param->unk114;
        m_paramFloat[variation][64] = param->unk118;
        m_paramFloat[variation][65] = param->unk11C;
        m_paramFloat[variation][66] = param->unk120;
        m_paramFloat[variation][67] = param->unk124;
        m_paramFloat[variation][68] = param->unk128;
        m_paramFloat[variation][69] = param->unk12C;
        m_paramFloat[variation][70] = param->unk130;
        m_paramFloat[variation][71] = param->unk134;
        m_paramFloat[variation][72] = param->unk138;
        m_paramFloat[variation][73] = param->unk13C;
        m_paramFloat[variation][74] = param->unk140;
        m_paramFloat[variation][75] = param->unk144;
        m_paramFloat[variation][76] = param->unk148;
        m_paramFloat[variation][77] = param->unk14C;
        m_paramFloat[variation][78] = param->unk150;
        m_paramFloat[variation][79] = param->unk15C;
        m_paramFloat[variation][80] = param->unk160;
        m_paramFloat[variation][81] = param->unk164;
        m_paramFloat[variation][82] = param->unk168;
        m_paramFloat[variation][83] = param->unk16C;
        m_paramFloat[variation][84] = param->unk170;
        m_paramFloat[variation][85] = param->unk178;
        m_paramFloat[variation][86] = param->unk17C;
        m_paramFloat[variation][87] = param->unk188;
        m_paramFloat[variation][88] = param->unk18C;
        m_paramFloat[variation][89] = param->unk190;
        m_paramFloat[variation][90] = param->unk194;
        m_paramFloat[variation][91] = param->unk198;
        m_paramFloat[variation][92] = param->unk19C;
        m_paramFloat[variation][93] = param->unk1A0;
        m_paramFloat[variation][94] = param->unk1A4;
        m_paramFloat[variation][95] = param->unk1AC;
        m_paramFloat[variation][96] = param->unk1B0;
        m_paramFloat[variation][97] = param->unk1B4;
        m_paramFloat[variation][98] = param->unk1B8;
        m_paramFloat[variation][99] = param->unk1BC;
        m_paramFloat[variation][100] = param->unk1C0;
        m_paramFloat[variation][101] = param->unk1C4;
        m_paramFloat[variation][102] = param->unk1C8;
        m_paramFloat[variation][103] = param->unk1D0;
        m_paramFloat[variation][104] = param->unk1D4;
        m_paramFloat[variation][105] = param->unk1D8;
        m_paramFloat[variation][106] = param->unk1DC;
        m_paramFloat[variation][107] = param->unk1E4;
        m_paramFloat[variation][108] = param->unk1E8;
        m_paramFloat[variation][109] = param->unk1EC;
        m_paramFloat[variation][110] = param->unk1F0;
        m_paramFloat[variation][111] = param->unk1F4;
        m_paramFloat[variation][112] = param->unk288;
        m_paramFloat[variation][113] = param->unk298;
        m_paramInt[variation][0] = param->unk28;
        m_paramInt[variation][1] = param->unk30;
        m_paramInt[variation][2] = param->unk60;
        m_paramInt[variation][3] = param->unk8C;
        m_paramInt[variation][4] = param->unkE8;
        m_paramInt[variation][5] = param->unkEC;
        m_paramInt[variation][6] = param->unk154;
        m_paramInt[variation][7] = param->unk158;
        m_paramInt[variation][8] = param->unk174;
        m_paramInt[variation][9] = param->unk180;
        m_paramInt[variation][10] = param->unk184;
        m_paramInt[variation][11] = param->unk1A8;
        m_paramInt[variation][12] = param->unk1CC;
        m_paramInt[variation][13] = param->unk1E0;
        m_paramInt[variation][14] = param->unk28C;
        m_paramInt[variation][15] = param->unk290;
        m_paramInt[variation][16] = param->unk294;
        m_paramInt[variation][17] = param->unk29C;
        m_paramInt[variation][18] = param->unk2C0;
        m_paramInt[variation][19] = param->unk2C4;
        m_paramInt[variation][20] = param->unk2C8;
        m_paramInt[variation][21] = param->unk2CC;
        m_paramInt[variation][22] = param->unk2D0;
        m_paramInt[variation][23] = param->unk2D4;
        m_paramInt[variation][24] = param->unk2D8;
        m_paramInt[variation][25] = param->unk2DC;
        m_paramInt[variation][26] = param->unk2E0;
        m_paramIndefinite[variation][0] = &param->unk1F8;
        m_paramIndefinite[variation][1] = &param->unk20C;
        m_paramIndefinite[variation][2] = &param->unk220;
        m_paramIndefinite[variation][3] = &param->unk234;
        m_paramIndefinite[variation][4] = &param->unk248;
        m_paramIndefinite[variation][5] = &param->unk25C;
        m_paramIndefinite[variation][6] = &param->unk27C;
        m_paramIndefinite[variation][7] = &param->unk2A0;
        m_paramIndefinite[variation][8] = etc->unk0;
        m_paramIndefinite[variation][9] = &etc->unk4;
        m_paramIndefinite[variation][10] = &etc->unkC;
        m_paramIndefinite[variation][11] = &etc->unk14;
        m_paramIndefinite[variation][12] = &etc->unk1C;
        m_paramIndefinite[variation][13] = etc->unk24;
        m_paramIndefinite[variation][14] = etc->unk28;
        m_paramIndefinite[variation][15] = etc->unk2C;
        m_paramIndefinite[variation][16] = etc->unk30;
        m_paramIndefinite[variation][17] = etc->unk34;
        m_paramIndefinite[variation][18] = etc->unk38;
        m_paramIndefinite[variation][19] = etc->unk3C;
        m_paramIndefinite[variation][20] = etc->unk40;
        m_paramIndefinite[variation][21] = etc->unk44;
        m_paramIndefinite[variation][22] = etc->unk48;
    }
    setAttackPowerMulScale(1.0f);
    m_walkSpeedMul = 1.0f;
}

void ftParamCustomizeModuleImpl::applyKinoko(float factor) {
    float* scale = g_ftCommonData.dataCommon->sizeCustomizeScale[0];
    for (int variation = 0; variation < 2; variation++) {
        {
            float& parameter = m_paramFloat[variation][4];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[4]);
        }
        {
            float& parameter = m_paramFloat[variation][7];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[5]);
        }
        {
            s32& parameter = m_paramInt[variation][1];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[6]);
        }
        {
            float& parameter = m_paramFloat[variation][12];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[7]);
        }
        {
            float& parameter = m_paramFloat[variation][15];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[8]);
        }
        {
            float& parameter = m_paramFloat[variation][22];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[9]);
        }
        {
            float& parameter = m_paramFloat[variation][23];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[10]);
        }
        {
            float& parameter = m_paramFloat[variation][26];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[11]);
        }
        {
            float& parameter = m_paramFloat[variation][27];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[12]);
        }
        {
            float& parameter = m_paramFloat[variation][28];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[13]);
        }
        {
            float& parameter = m_paramFloat[variation][30];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[14]);
        }
        {
            float& parameter = m_paramFloat[variation][40];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[15]);
        }
        {
            float& parameter = m_paramFloat[variation][46];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[16]);
        }
        {
            float& parameter = m_paramFloat[variation][56];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[17]);
        }
        {
            float& parameter = m_paramFloat[variation][57];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[18]);
        }
        {
            float& parameter = m_paramFloat[variation][64];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[19]);
        }
        {
            float& parameter = m_paramFloat[variation][65];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[20]);
        }
        {
            float& parameter = m_paramFloat[variation][94];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[21]);
        }
        {
            s32& parameter = m_paramInt[variation][11];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[22]);
        }
        {
            float& parameter = m_paramFloat[variation][72];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[23]);
        }
        {
            float& parameter = m_paramFloat[variation][73];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[24]);
        }
        {
            float& parameter = m_paramFloat[variation][74];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[25]);
        }
        {
            float& parameter = m_paramFloat[variation][75];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[26]);
        }
        {
            float& parameter = m_paramFloat[variation][76];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[27]);
        }
        {
            float& parameter = m_paramFloat[variation][77];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[28]);
        }
        {
            float& parameter = m_paramFloat[variation][78];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[29]);
        }
        {
            float& parameter = m_paramFloat[variation][110];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[30]);
        }
        {
            float& parameter = m_paramFloat[variation][111];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[31]);
        }
    }
    setAttackPowerMulScale(ftUtil::calcScalingParam(1.0f, factor, scale[1]));
    float walkSpeedScale = ftUtil::calcScalingParam(1.0f, factor, scale[3]);
    float walkSpeed = getWalkSpeedMul();
    m_walkSpeedMul = walkSpeed * walkSpeedScale;
}

void ftParamCustomizeModuleImpl::applyThunder(float factor) {
    float* scale = g_ftCommonData.dataCommon->sizeCustomizeScale[1];
    for (int variation = 0; variation < 2; variation++) {
        {
            float& parameter = m_paramFloat[variation][4];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[4]);
        }
        {
            float& parameter = m_paramFloat[variation][7];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[5]);
        }
        {
            s32& parameter = m_paramInt[variation][1];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[6]);
        }
        {
            float& parameter = m_paramFloat[variation][12];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[7]);
        }
        {
            float& parameter = m_paramFloat[variation][15];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[8]);
        }
        {
            float& parameter = m_paramFloat[variation][22];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[9]);
        }
        {
            float& parameter = m_paramFloat[variation][23];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[10]);
        }
        {
            float& parameter = m_paramFloat[variation][26];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[11]);
        }
        {
            float& parameter = m_paramFloat[variation][27];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[12]);
        }
        {
            float& parameter = m_paramFloat[variation][28];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[13]);
        }
        {
            float& parameter = m_paramFloat[variation][30];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[14]);
        }
        {
            float& parameter = m_paramFloat[variation][40];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[15]);
        }
        {
            float& parameter = m_paramFloat[variation][46];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[16]);
        }
        {
            float& parameter = m_paramFloat[variation][56];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[17]);
        }
        {
            float& parameter = m_paramFloat[variation][57];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[18]);
        }
        {
            float& parameter = m_paramFloat[variation][64];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[19]);
        }
        {
            float& parameter = m_paramFloat[variation][65];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[20]);
        }
        {
            float& parameter = m_paramFloat[variation][94];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[21]);
        }
        {
            s32& parameter = m_paramInt[variation][11];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[22]);
        }
        {
            float& parameter = m_paramFloat[variation][72];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[23]);
        }
        {
            float& parameter = m_paramFloat[variation][73];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[24]);
        }
        {
            float& parameter = m_paramFloat[variation][74];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[25]);
        }
        {
            float& parameter = m_paramFloat[variation][75];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[26]);
        }
        {
            float& parameter = m_paramFloat[variation][76];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[27]);
        }
        {
            float& parameter = m_paramFloat[variation][77];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[28]);
        }
        {
            float& parameter = m_paramFloat[variation][78];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[29]);
        }
        {
            float& parameter = m_paramFloat[variation][110];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[30]);
        }
        {
            float& parameter = m_paramFloat[variation][111];
            parameter = ftUtil::calcScalingParam(parameter, factor, scale[31]);
        }
    }
    setAttackPowerMulScale(ftUtil::calcScalingParam(1.0f, factor, scale[1]));
}

void ftParamCustomizeModuleImpl::applyRabbitCap() {
    float* scale = g_ftCommonData.dataCommon->rabbitCapScale;
    for (int i = 0; i < 2; i++) {
        m_paramFloat[i][4] *= scale[1];
        m_paramFloat[i][5] *= scale[2];
        m_paramFloat[i][6] *= scale[3];
        m_paramFloat[i][7] *= scale[4];
        m_paramFloat[i][11] *= scale[5];
        m_paramFloat[i][12] *= scale[6];
        m_paramFloat[i][15] *= scale[7];
        m_paramFloat[i][14] *= scale[8];
        m_paramFloat[i][22] *= scale[9];
        m_paramFloat[i][23] *= scale[10];
        m_paramFloat[i][30] *= scale[11];
        m_paramFloat[i][56] *= scale[12];
        m_paramFloat[i][57] *= scale[13];
        m_paramFloat[i][81] *= scale[14];
        m_paramFloat[i][82] *= scale[15];
    }
    m_walkSpeedMul = scale[0] * getWalkSpeedMul();
}

void ftParamCustomizeModuleImpl::applyMetal() {
    float* scale = g_ftCommonData.dataCommon->metalScale;
    for (int i = 0; i < 2; i++) {
        m_paramFloat[i][12] *= scale[1];
        m_paramFloat[i][15] *= scale[2];
        m_paramFloat[i][22] *= scale[3];
        m_paramFloat[i][23] *= scale[4];
        m_paramFloat[i][30] *= scale[5];
        m_paramFloat[i][40] *= scale[6];
        m_paramFloat[i][57] *= scale[7];
        m_paramFloat[i][82] *= scale[8];
    }
    m_walkSpeedMul = scale[0] * getWalkSpeedMul();
}

float ftParamCustomizeModuleImpl::getAttackPowerMul(void* p1) {
    return soParamCustomizeModuleImpl::getAttackPowerMul(p1) * ftUtil::getAttackPowerMul(m_moduleAccsr);
}

float ftParamCustomizeModuleImpl::getAttackPowerMulArticle() {
    return soValueAccesser::getConstantFloat(m_moduleAccsr, 0xDAE, 0);
}

float ftParamCustomizeModuleImpl::getAttackReactionMul() {
    return ftUtil::getAttackReactionMul(m_moduleAccsr);
}

void ftParamCustomizeModuleImpl::setDefault() {
    reconstruct();
    m_customizeBits = 0;
    float scale = m_moduleAccsr->getPostureModule().getBaseScale();
    if (1.0f != scale) {
        applyKinoko(scale);
        m_customizeBits |= 1;
    }
}

void ftParamCustomizeModuleImpl::addCustomize(u8 kind) {
    m_customizeBits |= 1 << kind;
    calc();
}

void ftParamCustomizeModuleImpl::removeCustomize(u8 kind) {
    u32 bit = 1 << kind;
    if (m_customizeBits & bit) {
        m_customizeBits &= ~bit;
        calc();
    }
}

void ftParamCustomizeModuleImpl::calc() {
    reconstruct();
    float scale = m_moduleAccsr->getPostureModule().getBaseScale();
    if (m_customizeBits & 1) {
        applyKinoko(scale);
    } else if (m_customizeBits & 2) {
        applyThunder(scale);
    } else if (1.0f != scale) {
        applyKinoko(scale);
        m_customizeBits |= 1;
    }
    if (m_customizeBits & 4) {
        applyRabbitCap();
    }
    if (m_customizeBits & 8) {
        applyMetal();
    }
    m_moduleAccsr->getLinkModule().setNodeScalePowerMul(getAttackPowerMulScale());
}

int ftParamCustomizeModuleImpl::getParamInt(u32 variation, u32 id) {
    return m_paramInt[variation][id - 23001];
}

float ftParamCustomizeModuleImpl::getParamFloat(u32 variation, u32 id) {
    return m_paramFloat[variation][id - 3001];
}

void* ftParamCustomizeModuleImpl::getParamIndefinite(u32 variation, u32 id) {
    return m_paramIndefinite[variation][id - 43001];
}

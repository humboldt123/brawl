#define MT_VEC3F_IMPLICIT_ASSIGN
#define MT_VEC3F_MUL_INLINE
#define SO_ANIM_CMD_GET_FRAME_TAKES_INDEX
#define SO_STATUS_DATA_FIELDS
#define SO_COLOR_BLEND_MODULE_IMPL_UNIT
#define WN_ARTICLE_ANIMCMD_INT

#include <gf/gf_3d_scene.h>
#include <so/color/so_color_blend_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <math.h>
#include <nw4r/ut/ut_Color.h>
#include <types.h>

static inline soColorFlashValue makeFlashValue(GXColor color) {
    soColorFlashValue val;
    val.m_r = color.r;
    val.m_g = color.g;
    val.m_b = color.b;
    val.m_a = color.a;
    return val;
}

soColorBlendModuleImpl::soColorBlendModuleImpl(soModuleAccesser* moduleAccesser, int stopAnimCmdGroup, int useLight) :
    soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), -1),
    soAnimCmdEventObserver(5, static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId()),
    soModelEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), -1),
    m_moduleAccesser(moduleAccesser),
    m_colorBlend1(),
    m_colorBlend2() {
    m_stopAnimCmdGroup = stopAnimCmdGroup;
    unk144 = 0;
    m_lightHandle.m_index = 0xFF;
    m_lightHandle.m_unk1 = 0x14;
    unk14E = true;
    m_useSubColor = false;
    unk150 = false;
    unk151 = useLight;
}

soColorBlendModuleImpl::~soColorBlendModuleImpl() { }

void soColorBlendModuleImpl::activate() {
    m_colorBlend1.reset();
    m_colorBlend2.reset();
    unk14E = true;
    unk144 = 0;
    unk150 = false;
}

void soColorBlendModuleImpl::deactivate() {
    if (m_lightHandle.m_index != 0xFF) {
        g_gfSceneRoot->releaseLightHandle(&m_lightHandle);
    }
}

soColorBlend* soColorBlendModuleImpl::getColorBlend() {
    bool useSecond = false;
    if (m_colorBlend2.isEnable() == true) {
        if (m_colorBlend1.isEnable() == true) {
            if (m_colorBlend2.m_priority > m_colorBlend1.m_priority) {
                useSecond = true;
            }
        } else {
            useSecond = true;
        }
    }
    if (useSecond == true) {
        return &m_colorBlend2;
    }
    return &m_colorBlend1;
}

u8 soColorBlendModuleImpl::getLightSet() {
    if (m_lightHandle.m_index != 0xFF) {
        return m_lightHandle.m_unk1;
    }
    return 0xFF;
}

void soColorBlendModuleImpl::offAll(bool isSub) {
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.stop();
}

void soColorBlendModuleImpl::setFlash(const GXColor& color, bool isSub) {
    soColorFlashValue val = makeFlashValue(color);
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_flash.set(val);
}

void soColorBlendModuleImpl::setFlashColorFrame(const GXColor& color, float frames, bool isSub) {
    soColorFlashValue val = makeFlashValue(color);
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_flash.setTarget(val, frames);
}

void soColorBlendModuleImpl::offFlash(bool isSub) {
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_flash.stop();
}

void soColorBlendModuleImpl::setLight(float light0, float light1, const GXColor& color, bool isLight, bool isSub) {
    soColorFlashValue val = makeFlashValue(color);
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_light.set(val);
    soColorBlend& blend2 = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend2.m_light.m_light0 = light0;
    blend2.m_light.m_light1 = light1;
    blend2.m_light.m_isLight = isLight;
}

void soColorBlendModuleImpl::setLightColor(const GXColor& color, bool isSub) {
    soColorFlashValue val = makeFlashValue(color);
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_light.set(val);
}

void soColorBlendModuleImpl::setLightColorFrame(const GXColor& color, float frames, bool isSub) {
    soColorFlashValue val = makeFlashValue(color);
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_light.setTarget(val, frames);
}

void soColorBlendModuleImpl::setLightDir(float light0, float light1, bool isSub) {
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_light.m_light0 = light0;
    blend.m_light.m_light1 = light1;
}

void soColorBlendModuleImpl::offLight(bool isSub) {
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_light.stop();
}

void soColorBlendModuleImpl::setPri(u32 pri, bool isSub) {
    soColorBlend& blend = (isSub == true) ? m_colorBlend2 : m_colorBlend1;
    blend.m_priority = pri;
}

bool soColorBlendModuleImpl::isObserv(char group) {
    return group == 0x21;
}

GXColor soColorBlendModuleImpl::getSubColor() {
    return m_subColor;
}

u8 soColorBlendModuleImpl::isEnableSubColor() {
    return m_useSubColor;
}

void soColorBlendModuleImpl::setSubColor(GXColor color, char enabled) {
    m_subColor = color;
    m_useSubColor = enabled;
}

void soColorBlendModuleImpl::update() {
    const s32& group = m_stopAnimCmdGroup;
    if (m_stopAnimCmdGroup != -1 && m_moduleAccesser->getAnimCmdModule().getAnimCmdFrame(group) == true) {
        m_colorBlend1.stop();
    }
    if (!m_moduleAccesser->getStopModule().isStop()) {
        m_colorBlend1.update();
        m_colorBlend2.update();
    }
}

void soColorBlendModuleImpl::notifyEventChangeStatus(int, int, const soStatusData* statusData, soModuleAccesser*) {
    if (!((statusData->unkC_rest >> 3) & 1)) {
        m_colorBlend2.stop();
        m_colorBlend2.m_priority = 50;
    }
}

template <typename T>
static inline void SetLightSetIdx(nw4r::g3d::ScnMdl* scnMdl, T lightSet) {
    nw4r::g3d::ResMdl resMdl = scnMdl->m_resMdl;
    for (u32 i = 0; i < resMdl.GetResMatNumEntries(); ++i) {
        nw4r::g3d::ScnMdl::CopiedMatAccess mat(scnMdl, i);
        mat.GetResMatMisc(false).SetLightSetIdx((u8)lightSet);
    }
}

void soColorBlendModuleImpl::notifyEventConstructInstance(bool, soModuleAccesser* moduleAccesser) {
    if (unk151 == 1) {
        nw4r::g3d::ScnMdl* scnMdl = moduleAccesser->getModelModule().getScnMdl();
        if (m_lightHandle.m_index == 0xFF) {
            // BYTES: allocLightHandle receives the model pointer in this slot.
            gfSceneRoot* root = g_gfSceneRoot;
            m_lightHandle = root->allocLightHandle((nw4r::g3d::LightObj*)moduleAccesser->getModelModule().getScnMdl());
        }
        SetLightSetIdx(scnMdl, getLightSet());
        unk150 = false;
    }
}

bool soColorBlendModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser*, int groupId) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 13) {
        return false;
    }
    bool isSub = true;
    if (groupId == m_stopAnimCmdGroup) {
        isSub = false;
    }
    switch (acmd->getType()) {
    case 0:
        offAll(isSub);
        return true;
    case 1: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        GXColor color;
        color.r = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.g = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.b = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.a = acGetCmdArg(args, 0).getIntData();
        setFlash(color, isSub);
        return true;
    }
    case 2: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int frames = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        GXColor color;
        color.r = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.g = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.b = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.a = acGetCmdArg(args, 0).getIntData();
        setFlashColorFrame(color, frames, isSub);
        return true;
    }
    case 3:
        offFlash(isSub);
        return true;
    case 4:
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        GXColor color;
        color.r = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.g = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.b = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.a = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        float light1 = acGetCmdArg(args, 0).getFloatData();
        acShiftCmdArg(args);
        float light0 = acGetCmdArg(args, 0).getFloatData();
        setLight(light0, light1, color, acmd->getType() == 5, isSub);
        return true;
    }
    case 6: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        GXColor color;
        color.r = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.g = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.b = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.a = acGetCmdArg(args, 0).getIntData();
        setLightColor(color, isSub);
        return true;
    }
    case 7: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int frames = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        GXColor color;
        color.r = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.g = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.b = acGetCmdArg(args, 0).getIntData();
        acShiftCmdArg(args);
        color.a = acGetCmdArg(args, 0).getIntData();
        setLightColorFrame(color, frames, isSub);
        return true;
    }
    case 8: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        float light1 = acGetCmdArg(args, 0).getFloatData();
        acShiftCmdArg(args);
        float light0 = acGetCmdArg(args, 0).getFloatData();
        setLightDir(light0, light1, false);
        return true;
    }
    case 9:
        offLight(isSub);
        return true;
    case 10: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        setPri(acGetCmdArg(args, 0).getIntData(), isSub);
        return true;
    }
    case 11: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        u8 lightSet;
        if (arg.getArgType() == 5) {
            lightSet = soValueAccesser::getValueInt(m_moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            lightSet = arg.getIntData();
        }
        SetLightSetIdx(m_moduleAccesser->getModelModule().getScnMdl(), lightSet);
        return true;
    }
    case 12: {
        u8 lightSet = getLightSet();
        SetLightSetIdx(m_moduleAccesser->getModelModule().getScnMdl(), lightSet);
        return true;
    }
    }
    return false;
}

// The flash stage uses K0 as the interpolation factor.
static inline bool isEnable(nw4r::g3d::ResMdl& resMdl, u32 i, int stage) {
    if (stage > 0) {
        GXTevColorArg a, b, c, d;
        resMdl.GetResMat(i).GetResTev().GXGetTevColorIn((GXTevStageID)stage, &a, &b, &c, &d);
        if (c == GX_CC_KONST) {
            GXTevKColorSel sel;
            resMdl.GetResMat(i).GetResTev().GXGetTevKColorSel((GXTevStageID)stage, &sel);
            if (sel == GX_TEV_KCSEL_K0) {
                return true;
            }
        }
    }
    return false;
}

static inline GXColor getColor(const soColorFlash& flash) {
    return flash.m_color;
}

template <bool linked>
static inline void setLight(nw4r::g3d::ScnMdl* scnMdl, u32 count, const soColorLight& light,
                            nw4r::ut::Color* lightColor, int& unusedStages) {
    using namespace nw4r::g3d;
    GXColor color = light.m_color;
    if (light.m_isLight == true) {
        if (!linked) {
            lightColor->Set(0, 0, 0, color.a);
        }
        for (u32 i = 0; i < count; ++i) {
            ScnMdl::CopiedMatAccess mat(scnMdl, i);
            ResMatTevColor tev = mat.GetResMatTevColor(false);
            tev.GXSetTevKColor(GX_KCOLOR1, color);
            tev.DCStore(false);
        }
        unusedStages = 1;
    } else if (!linked) {
        lightColor->Set(color.r, color.g, color.b, 0);
    }
}

void soColorBlendModuleImpl::updateMaterial() {
    using namespace nw4r::g3d;
    soColorBlend* blend;
    ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
    if (scnMdl == NULL) {
        return;
    }
    ResMdl resMdl = scnMdl->m_resMdl;
    int unusedStages = 2;
    u32 count = resMdl.GetResMatNumEntries();
    m_moduleAccesser->getModelModule().getLayerType();
    bool linked = false;
    blend = getColorBlend();
    if (!blend->isEnable()) {
        soColorBlend* parent = m_moduleAccesser->getLinkModule().getLinkColorBlend();
        if (parent != NULL) {
            blend = parent;
            linked = true;
        }
    }
    if (linked == true) {
        if (blend->m_light.m_isEnable == true) {
            ::setLight<true>(scnMdl, count, blend->m_light, NULL, unusedStages);
        }
        if (!unk150) {
            s8 lightSet = m_moduleAccesser->getLinkModule().getLinkLightSet();
            if ((u8)lightSet != 0xFF) {
                SetLightSetIdx(scnMdl, lightSet);
            }
            unk150 = true;
        }
    } else {
        if (blend->m_light.m_isEnable == true) {
            nw4r::ut::Color lightColor;
            ::setLight<false>(scnMdl, count, blend->m_light, &lightColor, unusedStages);
            float yaw;
            float angle0 = blend->m_light.m_light0;
            float pitch = 0.017453292f * angle0;
            float angle1 = blend->m_light.m_light1;
            yaw = 0.017453292f * angle1 * m_moduleAccesser->getPostureModule().getRotYLr();
            Vec3f dir;
            dir.m_y = sinf(-pitch);
            dir.m_z = -cosf(-pitch);
            dir.m_x = dir.m_z * sinf(yaw);
            dir.m_z *= cosf(yaw);
            Vec3f pos;
            pos = dir * 1.0e10f;
            LightObj* light = m_lightResHandle.getCharacterLight();
            light->InitLightColor(lightColor);
            light->InitLightPos(pos.m_x, pos.m_y, pos.m_z);
            light->Enable();
        } else if (m_lightHandle.m_index != 0xFF) {
            m_lightResHandle.getCharacterLight()->Disable();
            Vec3f position = m_moduleAccesser->getPostureModule().getPos();
            Vec2f pos;
            pos.m_y = position.m_y;
            pos.m_x = position.m_x;
            int zone = g_Stage->getZoneLightSetIndex(&pos);
            m_lightResHandle.setZoneLightSet(zone);
        }
        if (unk150 == true) {
            if (m_lightHandle.m_index != 0xFF) {
                SetLightSetIdx(scnMdl, getLightSet());
            } else {
                SetLightSetIdx(scnMdl, g_Stage->getDefaultLightSetIndex());
            }
            unk150 = false;
        }
    }
    if (blend->m_flash.m_isEnable == true || m_useSubColor == 1) {
        GXColor color;
        if (!m_useSubColor) {
            color = getColor(blend->m_flash);
        } else if (!blend->m_flash.m_isEnable) {
            color = m_subColor;
        } else {
            GXColor flash = blend->m_flash.m_color;
            if (m_subColor.a == 0) {
                color = flash;
            } else if (flash.a == 0) {
                color = m_subColor;
            } else {
                int r = m_subColor.r + flash.a * (flash.r - m_subColor.r) / 255;
                color.r = r > 255 ? 255 : (u8)r;
                int g = m_subColor.g + flash.a * (flash.g - m_subColor.g) / 255;
                color.g = g > 255 ? 255 : (u8)g;
                int b = m_subColor.b + flash.a * (flash.b - m_subColor.b) / 255;
                color.b = b > 255 ? 255 : (u8)b;
                color.a = 255 - (255 - m_subColor.a) * (255 - flash.a) / 255;
            }
        }
        GXColor alpha;
        alpha.r = alpha.g = alpha.b = alpha.a = color.a;
        for (u32 i = 0; i < count; ++i) {
            ScnMdl::CopiedMatAccess mat(scnMdl, i);
            ResMatTevColor tev = mat.GetResMatTevColor(false);
            tev.GXSetTevColor(GX_TEVREG2, color);
            tev.GXSetTevKColor(GX_KCOLOR0, alpha);
            tev.DCStore(false);
        }
        unusedStages = 0;
    }

    if (unusedStages != (int)unk144) {
        for (u32 i = 0; i < count; ++i) {
            int stages = resMdl.GetResMat(i).GetResTev().GetNumTevStages();
            if (isEnable(resMdl, i, stages - 1) == true) {
                ScnMdl::CopiedMatAccess mat(scnMdl, i);
                ResGenMode mode = mat.GetResGenMode(false);
                mode.GXSetNumTevStages(stages - unusedStages);
            }
        }
        unk144 = unusedStages;
    }
}

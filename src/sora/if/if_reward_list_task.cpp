#define MT_VEC3F_MUL_INLINE
#include <gf/gf_archive.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <ut/ut_list.h>
#include <gf/gf_pad_status.h>
#include <mu/mu_object.h>
#include <snd/snd_system.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>
#include <if/if_reward_list_task.h>
#include <if/if_utility.h>
#include <mu/mu_msg.h>
#include <ty/ty_seal_listmng.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <snd/snd_bgm.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>

// Function bodies below are taken from https://github.com/jj-link/brawl.

// HYPOTHESIS: the inline maker of the list (the callers use this function by its address name).
extern "C" IfRewardListTask* fn_800F7CCC(const IfRewardListTask::Param* param, Heaps::HeapType msgHeap, Heaps::HeapType figHeap) {
    return new (Heaps::MenuInstance) IfRewardListTask(param, msgHeap, figHeap);
}

IfRewardListTask::IfRewardListTask(const Param* param, Heaps::HeapType msgHeap, Heaps::HeapType figHeap)
    : gfTask("IfRewardListTask", Category_Info, 0x10, 9, true), m_msgHeap(msgHeap), m_figHeap(figHeap), unkF0(0),
      unkF4(param->m_priority), unkF8(0), unkFC(0.0f), unk100(false), unk100_6(false), unk101(false), unk102(param->m_name),
      unk144(param->m_menuRes), unk148(param->m_sealRes), unk14C(), unk344(param->m_dialogMsg), m_figNames(param->m_figNames),
      m_sealNames(param->m_sealNames), m_bgmTitles(param->m_bgmTitles), unk39C(param->m_figMgr), unk3A0(param->m_sealMgr),
      unk3A4(), unk13A4(0), unk13A6(), unk23A6(0), unk23A8(), unk27A8(0), unk27AA(0) {
    if (unk344 != NULL) {
        unkF8 = param->m_dialogKind;
    }
    unk2C_b1 = false;
    unk48.init(param->m_padMask);
    unk24C.request("/toy/figdisp/figdisp.pac", m_figHeap, 0);
    if (m_figNames != NULL) {
        unk348.unlink();
    } else {
        unk348.request("/toy/fig/ty_fig_name_list.msbin", m_msgHeap, 0);
    }
    if (m_sealNames != NULL) {
        unk360.unlink();
    } else {
        unk360.request("/toy/seal/ty_seal_name_list.msbin", m_msgHeap, 0);
    }
    if (m_bgmTitles != NULL) {
        unk378.unlink();
    } else {
        unk378.request("/menu/msg/snd_title.msbin", m_msgHeap, 0);
    }
}

IfRewardListTask::Panel::Panel() {
}

IfRewardListTask::Panel::~Panel() {
}

void IfRewardListTask::detachDialogMsg() {
    if (unk340.get() != NULL) {
        for (int message = 0; message < 2; ++message) {
            unk340->detachMuObject(unk268.get());
        }
    }
}

// nw4r::g3d::ScnGroup::Construct (no name in the symbols yet).
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);
// muMenuController::main (the map name); include/mu/mu_menu_controller.h calls it by this stand-in name.
extern "C" void fn_800B9984(muMenuController* controller);

void IfRewardListTask::processDefault() {
    if (!unk101) {
        if (!utility::Loader::isLoadFinish()) {
            return;
        }
        createModel();
        initMsg();
        unk101 = true;
    }
    fn_800B9984(&unk48);
    controllProc();
    if (unk100) {
        updateScroll();
    }
}

char lbl_8059E468[6] = "pos00";
char lbl_8059E470[8] = "";
extern const float lbl_805A26A0;

// HYPOTHESIS: an inline function in the original (the registers of the loops show it).
inline void IfRewardListTask::detachPanelMsg() {
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 8; j++) {
            unk334[i]->detachMuObject(unk274[j].unk0.get());
        }
    }
}

IfRewardListTask::~IfRewardListTask() {
    detachPanelMsg();
}

// HYPOTHESIS: inline helper, the name of the model of an object.
static inline const char* getMdlName(MuObject* object) {
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    return data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
}

// HYPOTHESIS: inline helper, a group of objects on the nodes of a model.
static inline nw4r::g3d::ScnMdlExpand* createExpand(MuObject* object, int maxChildren) {
    nw4r::g3d::ScnMdl* model = object->m_sceneModel;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    return nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, maxChildren, model);
}

// HYPOTHESIS: inline helpers, start the animation that is named after the model and the number of the animation.
static inline bool changeClrAnim(MuObject* object, int no) {
    return object->changeClrAnimNIf((IfRewardListTask::Name(getMdlName(object)).separated() + no).m_str);
}

static inline bool changeVisAnim(MuObject* object, int no) {
    return object->changeVisAnimNIf((IfRewardListTask::Name(getMdlName(object)).separated() + no).m_str);
}

void IfRewardListTask::createModel() {
    {
        gfArchive archive;
        archive.setFileImage(unk24C.m_handle.getBuffer(), unk24C.m_handle.getSize(), Heaps::MenuInstance);
        for (u32 i = 0; i < 0x40; i++) {
            unk14C[i] = nw4r::g3d::ResFile(archive.getData(Data_Type_Tex, i, 0xFFFE));
        }
    }
    unk264.reset(fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 0x20));

    unk268.reset(MuObject::create(&unk144, (unk102 + "0020_TopN").m_str, unkF4++, NULL, Heaps::MenuInstance));
    if (changeClrAnim(unk268.get(), 0)) {
        unk268->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    }
    unk270.reset(createExpand(unk268.get(), 10));
    unk264->Insert(unk264->Size(), unk270.get());

    unk26C.reset(MuObject::create(&unk144, (unk102 + "0021_TopN").m_str, unkF4++, NULL, Heaps::MenuInstance));
    unk270->PushBack(unk26C->m_sceneModel, lbl_8059E468);
    changeVisAnim(unk26C.get(), 0);
    unk26C->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);

    for (u32 i = 0; i < 8; i++) {
        Panel& panel = unk274[i];
        panel.unk0.reset(MuObject::create(&unk144, (unk102 + "0022_TopN").m_str, unkF4, NULL, Heaps::MenuInstance));
        panel.unk14.reset(createExpand(panel.unk0.get(), 2));
        unk270->PushBack(panel.unk14.get(), lbl_8059E468);
        panel.unk4.reset(MuObject::create(&unk144, (unk102 + "0025_TopN").m_str, unkF4 + 1, NULL, Heaps::MenuInstance));
        int priority = i + unkF4 + 2;
        panel.unk8.reset(MuObject::create(&unk144, (unk102 + "0026_TopN").m_str, priority, NULL, Heaps::MenuInstance));
        panel.unkC.reset(MuObject::create(&unk144, (unk102 + "0023_TopN").m_str, priority, NULL, Heaps::MenuInstance));
        panel.unk10.reset(MuObject::create(&unk144, (unk102 + "0024_TopN").m_str, priority, NULL, Heaps::MenuInstance));
    }
}

void IfRewardListTask::initMsg() {
    GXColor colors[3] = {
        {0x00, 0x74, 0x62, 0x00},
        {0x99, 0x18, 0x00, 0x00},
        {0x29, 0x24, 0x87, 0x00},
    };
    for (int i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
        std::auto_ptr<MuMsg>& msg = unk334[i];
        msg.reset(MuMsg::create(5, Heaps::MenuInstance, Heaps::MenuResource));
        msg->allocMsgBuf(0x100, 8);
        switch (i) {
        case 0:
            msg->setMsgData(m_figNames != NULL ? m_figNames : unk348.m_handle.getBuffer());
            break;
        case 1:
            msg->setMsgData(m_sealNames != NULL ? m_sealNames : unk360.m_handle.getBuffer());
            break;
        case 2:
            msg->setMsgData(m_bgmTitles != NULL ? m_bgmTitles : unk378.m_handle.getBuffer());
            break;
        }
        for (u32 j = 0; j < 8; j++) {
            msg->attachScnMdlSimple(j, unk274[j].unk0->m_sceneModel, 0, 0.0625f);
            msg->setFontColor(j, colors[i].r, colors[i].g, colors[i].b, 0xFF);
            msg->setAlignMode(j, MuMsg::Align_Left);
        }
    }
    if (unkF8 != 0) {
        unk340.reset(MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource));
        unk340->allocMsgBuf(0x100, 8);
        unk340->setMsgData(unk344);
        int msgs[3][2] = {{0, 0}, {0, 1}, {3, 0}};
        int nums[3] = {0, 2, 1};
        for (int i = 0; i < nums[unkF8]; i++) {
            unk340->attachScnMdlSimple(i, unk268->m_sceneModel, i, 0.0625f);
            unk340->setFontColor(i, 0, 0, 0, 0xFF);
            unk340->setAlignMode(i, MuMsg::Align_Center);
            unk340->printIndex(i, msgs[unkF8][i], NULL);
        }
    }
}

// Reads the input of a menu controller (no name in the symbols yet).
extern "C" gfPadStatus fn_800B9F90(void* controller, int flag);

namespace jj_800F9A14 {

extern const f32 lbl_805A2678;
extern const f32 lbl_805A2680;
extern const f32 lbl_805A2684;
extern const f32 lbl_805A2688;
extern const f32 lbl_805A268C;
extern const f32 lbl_805A2690;

struct Self {
    char _0x0[0x48];
    char m_input[0x8];
    int m_50;
    char _0x54[0x4];
    int m_58;
    char _0x5c[0x9c];
    int m_state;
    f32 m_fc;
    u8 m_flags;
    char _0x101[0x167];
    MuObject* m_mu;
    char _0x26c[0x1138];
    u16 m_13a4;
    char _0x13a6[0x1404];
    u16 m_27aa;
};

static inline f32 lowerClamp(f32 value, f32 lo) {
    return nw4r::math::FSelect(value - lo, value, lo);
}

// TODO: clean up, give variables real names
extern "C" int fn_800F9A14(Self* self) {
    gfPadStatus in = fn_800B9F90(self->m_input, 0);

    if (self->m_state != 0) {
        if (in.m_buttonsPressedThisFrame.bits & 0x100) {
            g_sndSystem->playSE((SndID)(((self->m_flags >> 6) & 1) ? 0x13 : 1), -1, 0, 0, -1);
            return 1;
        }
        if (in.m_buttonsPressedThisFrame.bits & 0x200) {
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
            switch (self->m_state) {
            case 0:
                break;
            case 1:
                if ((self->m_flags >> 6) & 1) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                }
                /* fallthrough */
            case 2:
                self->m_flags = (u8)(self->m_flags & ~0x40);
                self->m_mu->setFrameMatCol(lbl_805A2680);
                break;
            }
            return 1;
        }
    }

    if (self->m_58 & 1) {
        switch (self->m_state) {
        case 0:
            break;
        case 1:
            if (((u32)((self->m_flags >> 6) & 1)) != 1) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
            /* fallthrough */
        case 2:
            self->m_flags = (u8)(self->m_flags | 0x40);
            self->m_mu->setFrameMatCol(lbl_805A2678);
            break;
        }
    } else if (self->m_58 & 2) {
        switch (self->m_state) {
        case 0:
            break;
        case 1:
            if ((self->m_flags >> 6) & 1) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
            /* fallthrough */
        case 2:
            self->m_flags = (u8)(self->m_flags & ~0x40);
            self->m_mu->setFrameMatCol(lbl_805A2680);
            break;
        }
    } else if (!(self->m_50 & 3)) {
        f32 speed;
        if (in.m_buttonsCurrentFrame2.bits & 8) {
            speed = lbl_805A2684;
        } else if (in.m_buttonsCurrentFrame2.bits & 4) {
            speed = lbl_805A2688;
        } else {
            speed = utility::adjustStick(in.m_stickY, lbl_805A2678, lbl_805A2680);
        }
        f32 old = self->m_fc;
        f32 next = old + lbl_805A268C * speed;
        f32 limit = (f32)self->m_27aa - lbl_805A2690;
        self->m_fc = nw4r::math::FSelect(next - limit, limit, next);

        f32 lo = (self->m_13a4 != 0) ? lbl_805A2684 : lbl_805A2678;
        self->m_fc = lowerClamp(self->m_fc, lo);
        if ((s32)old != (s32)self->m_fc) {
            g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
        }
    }
    return 0;
}
}

#include <gf/gf_3d_scene.h>
#include <stdio.h>
// HYPOTHESIS: inline helper, see changeClrAnim.
static inline void changeNodeAnim(MuObject* object, int no) {
    IfRewardListTask::Name name(getMdlName(object));
    IfRewardListTask::Name separated = name;
    separated += "__";
    IfRewardListTask::Name numbered = separated;
    numbered += no;
    IfRewardListTask::Name anim = numbered;
    object->changeNodeAnimNIf(anim.m_str);
}

// Shows the list, waits until the player closes it and takes it off the screen again.
void IfRewardListTask::controllProc() {
    gfPadStatus input = fn_800B9F90(&unk48, 0);
    switch (unkF0) {
    case 0:
        unkF0 = 302;
        /* fallthrough */
    case 302:
        unkF0 = 303;
        break;
    case 303:
        if (unk100) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk264.get()));
            changeNodeAnim(unk268.get(), 0);
            switch (unkF8) {
            case 0:
                break;
            case 1:
                if (unk100_6) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                }
                /* fallthrough */
            case 2:
                unk100_6 = false;
                unk268->setFrameMatCol(0.0f);
                break;
            }
            unkF0 = 311;
        }
        break;
    case 311:
        if (unk268->isNodeAnimFinished()) {
            unkF0 = 317;
        }
        break;
    case 317:
        if (jj_800F9A14::fn_800F9A14(reinterpret_cast<jj_800F9A14::Self*>(this))) {
            changeNodeAnim(unk268.get(), 1);
            unkF0 = 324;
        }
        break;
    case 324:
        if (unk268->isNodeAnimFinished()) {
            unk100 = false;
            g_gfSceneRoot->remove(reinterpret_cast<nw4r::g3d::ScnMdl*>(unk264.get()));
            unkF0 = 303;
        }
        break;
    }
}

#include <ty/ty_fig_listmng.h>

char lbl_8045BF8C[21] = "MenCollDisply01.%03d";
char lbl_8045BFA4[17] = "Figure_Dammy_Mat";
char lbl_8045BFB8[15] = "Seal_Sammy_Mat";

// Shows the picture and the name of a figure on a panel of the list (or takes them off it).
void IfRewardListTask::dispFigure(u32 index, u32 id, bool disp) {
    Panel& panel = unk274[index];
    if (disp) {
        tyFigListData* data = unk39C->getFigDataId(id);
        unk334[0]->printIndex(index, data->unk14, NULL);
        int texIdx = data->bilTexIdx;
        u32 file = texIdx / 10;
        if (file < 0x40) {
            nw4r::g3d::ResFile res = unk14C[file];
            if (res.ptr() != NULL) {
                char name[0x40];
                sprintf(name, lbl_8045BF8C, texIdx);
                const nw4r::g3d::ResTexData* tex = res.GetResTex(name).ptr();
                if (tex != NULL) {
                    Vec3f scale = Vec3f(tex->m_width, tex->m_height, 10.0f) * 0.1f;
                    panel.unk8->setObjScale(&scale);
                    MuObject* obj = panel.unk8.get();
                    obj->changeMaterialTex(obj->m_resMdl.GetResMat(lbl_8045BFA4)->m_id, name, &res);
                    panel.unk14->PushBack(panel.unk8->m_sceneModel, lbl_8059E468);
                    panel.unk14->PushBack(panel.unk4->m_sceneModel, lbl_8059E468);
                }
            }
        }
    } else {
        panel.unk8->m_sceneModel->DetachFromParent();
        panel.unk4->m_sceneModel->DetachFromParent();
        unk334[0]->printf(index, lbl_8059E470);
    }
}

// Shows the picture and the name of a seal on a panel of the list (or takes them off it).
void IfRewardListTask::dispSeal(u32 index, u32 id, bool disp) {
    Panel& panel = unk274[index];
    if (disp) {
        if (id <= unk3A0->unk2EF4) {
            char* data = static_cast<char*>(unk3A0->getSealDataId(id));
            if (data != NULL) {
                char name[0x40];
                strcpy(name, *reinterpret_cast<const char**>(data + 8));
                name[strlen(name) - 6] = '\0';
                const nw4r::g3d::ResTexData* tex = unk148.GetResTex(name).ptr();
                if (tex != NULL) {
                    Vec3f scale = Vec3f(tex->m_width, tex->m_height, 10.0f) * 0.1f;
                    panel.unkC->setObjScale(&scale);
                    MuObject* obj = panel.unkC.get();
                    obj->changeMaterialTex(obj->m_resMdl.GetResMat(lbl_8045BFB8)->m_id, name, &unk148);
                    panel.unk14->PushBack(panel.unkC->m_sceneModel, lbl_8059E468);
                    unk334[1]->printIndex(index, *reinterpret_cast<u32*>(data + 0xC), NULL);
                }
            }
        }
    } else {
        panel.unkC->m_sceneModel->DetachFromParent();
        unk334[1]->printf(index, lbl_8059E470);
    }
}

// HYPOTHESIS: the scroll position does not go below the first line of the list.
static inline f32 clampLower(f32 value, f32 lo) {
    return nw4r::math::FSelect(value - lo, value, lo);
}

// Opens the list at its top.
void IfRewardListTask::show() {
    if (!unk100) {
        unk100 = true;
        f32 limit = (f32)unk27AA - 6.0f;
        f32 scroll = 0.0f;
        unkFC = nw4r::math::FSelect(scroll - limit, limit, scroll);
        f32 lo = 0.0f;
        if (unk13A4 != 0) {
            lo = 0.5f;
        }
        unkFC = clampLower(unkFC, lo);
    }
}

// HYPOTHESIS: how many things a list holds.
bool IfRewardListTask::isLoadFinish() {
    bool sealLoaded = false;
    if (unk101 && unk3A0->isLoadFinish()) {
        sealLoaded = true;
    }
    bool figureLoaded = false;
    if (sealLoaded && unk39C->isLoadFinish()) {
        figureLoaded = true;
    }
    return figureLoaded;
}

static inline int getNum(const IfRewardListTask::Entry* list, const u16* count) {
    int num = 0;
    for (u32 i = 0; i < *count; i++) {
        num += list[i].m_num;
    }
    return num;
}

// Adds what was got to one of the lists and counts the lines of the list again.
void IfRewardListTask::add(u32 id, int num, Entry* list, u32 max, u16* count, const char* title) {
    if (max == *count) {
        return;
    }
    u32 i;
    for (i = 0; i < *count; i++) {
        if (id == list[i].m_id) {
            break;
        }
    }
    if (i >= *count) {
        list[*count].m_id = id;
        list[*count].m_num = 0;
        (*count)++;
    }
    list[i].m_num += num;

    unk27AA = 0;
    if (unk13A4 != 0) {
        unk27AA = 1;
        unk27AA += getNum(unk3A4, &unk13A4);
    }
    if (unk23A6 != 0) {
        if (unk27AA != 0) {
            unk27AA++;
        }
        unk27AA += getNum(unk13A6, &unk23A6);
    }
    if (unk27A8 != 0) {
        if (unk27AA != 0) {
            unk27AA++;
        }
        unk27AA += getNum(unk23A8, &unk27A8);
    }
}

// Shows the title of a song on a panel of the list.
// HYPOTHESIS: an inline of the original (the index and the id are evaluated before the panel is used).
static inline void dispBgm(IfRewardListTask* task, u32 index, u32 id) {
    IfRewardListTask::Panel& panel = task->unk274[index];
    panel.unk14->PushBack(panel.unk10->m_sceneModel, "pos00");
    sndBgmTitleData* data = lbl_805A01D8->getBgmTitleDataPlayId(id);
    if (data != NULL) {
        task->unk334[2]->printIndex(index, data->m_msgIndex, NULL);
    }
}

// Puts the lines of the list that the scroll position shows on the panels.
void IfRewardListTask::updateScroll() {
    f64 top;
    f32 frac = modf(unkFC, &top);
    int line = (f32)top;
    u32 row;
    int arrows = 0;
    f32 lo = (unk13A4 != 0) ? 0.5f : 0.0f;
    if (unkFC > lo) {
        arrows |= 2;
    }
    f32 limit = (f32)unk27AA - 6.0f;
    if (unkFC < limit) {
        arrows |= 1;
    }
    unk26C->setFrameVisible(arrows);

    for (int i = 0; i < sizeof(unk274) / sizeof(unk274[0]); i++) {
        f32 y = 4.0f * frac;
        Vec3f pos(0.0f, y - 4.0f * i, 0.0f);
        unk274[i].unk0->setTrans(&pos);
    }
    for (int i = 0; i < sizeof(unk274) / sizeof(unk274[0]); i++) {
        dispFigure(i, 0, false);
        dispSeal(i, 0, false);
        unk274[i].unk10->m_sceneModel->DetachFromParent();
        unk334[2]->printf(i, "");
    }

    row = 0;
    if (getNum(unk3A4, &unk13A4) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk13A4; i++) {
        for (line -= unk3A4[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispFigure(row++, unk3A4[i].m_id, true);
        }
    }
    if (getNum(unk3A4, &unk13A4) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk23A6; i++) {
        for (line -= unk13A6[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispSeal(row++, unk13A6[i].m_id, true);
        }
    }
    if (getNum(unk13A6, &unk23A6) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk27A8; i++) {
        for (line -= unk23A8[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispBgm(this, row++, unk23A8[i].m_id);
        }
    }
}

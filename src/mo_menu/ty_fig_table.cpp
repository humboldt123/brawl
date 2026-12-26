#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <if/if_utility.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <ty/ty_fig_listmng.h>
#include <ty/ty_fig_table.h>
#include <types.h>

extern "C" {
int isMove__14tyFigTableTaskFv(tyFigTableTask* self, int direction, int execute);
int isMovePageNext__14tyFigTableTaskFv(tyFigTableTask* self, int execute, int isFirst);
int isMovePageBack__14tyFigTableTaskFv(tyFigTableTask* self, int execute, int isFirst);
int isChangeCategory__14tyFigTableTaskFv(tyFigTableTask* self, int isBack, int execute);
void setFigureData__14tyFigTableTaskFv(tyFigTableTask* self, u32 id, s32 sort);
}

// Two wide signs (UTF-8): the wave dash and the sign before the count of a trophy.
// HYPOTHESIS: this table and the one of the wide digits after it (.data 0x838 to 0x8A8 of the module) are the data of
// another file: the code does not address them through the base of the data of this file.
extern const char* lbl_2_data_840[2];

// HYPOTHESIS: the animations of the models of the table.
static MuAnimNameData lbl_2_data_8C0[2] = {
    { 0.0f, 9.0f, 0, "MenFigurePos_TopN__0", 1 },
    { 10.0f, 19.0f, 0, "MenFigurePos_TopN__0", 1 },
};
static MuAnimNameData lbl_2_data_8E8 = { 0.0f, 0.0f, 0, "MenFigureList_TopN__0", 0x13 };
static MuAnimNameData lbl_2_data_918[2] = {
    { 0.0f, 0.0f, 0, "MenFigureCursor_TopN__0", 0x11 },
    { 0.0f, 29.0f, 1, "MenFigureCursor_TopN__0", 0x10 },
};
static MuAnimNameData lbl_2_data_958 = { 0.0f, 0.0f, 0, "MenFigureDisplay_TopN__0", 2 };
static MuAnimNameData lbl_2_data_988[2] = {
    { 0.0f, 0.0f, 0, "MenFigureNew_TopN__0", 0x12 },
    { 0.0f, 29.0f, 1, "MenFigureNew_TopN__0", 0x10 },
};
static MuAnimNameData lbl_2_data_9C8[2] = {
    { 0.0f, 0.0f, 0, "MenFigureArrow_TopN__0", 0x12 },
    { 0.0f, 29.0f, 1, "MenFigureArrow_TopN__0", 0x10 },
};

tyFigTableTask::tyFigTableTask(nw4r::g3d::ResFile* resFile, void* msgData, void* buffer, tyFigListDataManager* list)
    : gfTask("tyFigTableTask", (gfTask::Category)0x12, 14, 6, true), m_step(0), unk44(0), unk48(0), unk128(2), unk12C(0), unk130(0), unk134(0),
      unk138(0), unk140(0), unk144(resFile), unk208(buffer) {
    unk2C_b1 = false;
    memset(unk50, 0, sizeof(unk50));
    memset(unk20C, 0, sizeof(unk20C));
    muObjProcessTask* task = muObjProcessTask::create(Heaps::MenuInstance);
    unk200 = task;
    task->m_objs = unk148;
    task->m_count = 31;
    for (u32 i = 0; i < 31; i++) {
        unk148[i] = NULL;
    }
    for (u32 i = 0; i < 15; i++) {
        unk1C4[i] = NULL;
    }
    unk148[0] = MuObject::create(resFile, "MenFigurePos_TopN", 0x12, NULL, Heaps::MenuInstance);
    unk148[1] = MuObject::create(resFile, "MenFigureList_TopN", 0x12, NULL, Heaps::MenuInstance);
    unk148[2] = MuObject::create(resFile, "MenFigureCursor_TopN", 0x14, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < 12; i++) {
        unk148[i + 3] = MuObject::create(resFile, "MenFigureDisplay_TopN", 0x13, NULL, Heaps::MenuInstance);
        unk148[i + 15] = MuObject::create(resFile, "MenFigureNew_TopN", 0x14, NULL, Heaps::MenuInstance);
    }
    for (u32 i = 0; i < 4; i++) {
        unk148[i + 27] = MuObject::create(resFile, "MenFigureArrow_TopN", 0x14, NULL, Heaps::MenuInstance);
    }
    u32 size;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    unk1C4[0] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 2, unk148[0]->m_scnMdl);
    unk1C4[1] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 12, unk148[1]->m_scnMdl);
    unk1C4[2] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 4, unk148[2]->m_scnMdl);
    for (u32 i = 0; i < 12; i++) {
        unk1C4[i + 3] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, 1, unk148[i + 3]->m_scnMdl);
    }
    unk1C4[0]->PushBack(unk1C4[1], "pos00");
    unk1C4[0]->PushBack(unk1C4[2], "pos00");
    char name[0x20];
    for (u32 i = 0; i < 12; i++) {
        sprintf(name, "pos%02d", i);
        unk1C4[1]->PushBack(unk1C4[i + 3], name);
        unk1C4[i + 3]->PushBack(unk148[i + 15]->m_scnMdl, "pos00");
    }
    for (u32 i = 0; i < 4; i++) {
        sprintf(name, "pos%02d", i);
        unk1C4[2]->PushBack(unk148[i + 27]->m_scnMdl, name);
    }
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, (nw4r::g3d::ScnMdl*)unk1C4[0]);
    unk148[0]->setAnimName(&lbl_2_data_8C0[0], false);
    unk148[1]->setAnimName(&lbl_2_data_8E8, false);
    unk148[1]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    unk148[1]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    unk148[1]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    unk148[1]->setFrameMatCol(2.0f);
    unk148[2]->setAnimName(&lbl_2_data_918[0], false);
    unk148[2]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    unk148[2]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    unk148[2]->setAnimName(&lbl_2_data_918[1], false);
    for (int i = 0; i < 12; i++) {
        unk148[i + 3]->setAnimName(&lbl_2_data_958, false);
        unk148[i + 3]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        unk148[i + 3]->setFrameVisible(1.0f);
        unk148[i + 15]->setAnimName(&lbl_2_data_988[0], false);
        unk148[i + 15]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        unk148[i + 15]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        unk148[i + 15]->setAnimName(&lbl_2_data_988[1], false);
    }
    for (int i = 0; i < 4; i++) {
        unk148[i + 27]->setAnimName(&lbl_2_data_9C8[0], false);
        unk148[i + 27]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        unk148[i + 27]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        unk148[i + 27]->setAnimName(&lbl_2_data_9C8[1], false);
    }
    unk204 = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    unk204->allocMsgBuf(0x100, 28);
    unk204->setMsgData(msgData);
    float fontSizes[4] = { 0.0625f, 1.0f / 18.0f, 1.0f / 14.0f, 0.0625f };
    int line;
    for (line = 0; line <= 3; line++) {
        float size = fontSizes[line];
        unk204->attachScnMdlSimple(line, unk148[1]->m_sceneModel, line, size);
        unk204->setAlignMode(line, MuMsg::Align_Center);
        unk204->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        unk204->setFontWidthModeAuto(line);
        unk204->getMessage()->setBufField34(line, 7);
    }
    for (int i = 0; line < 16; i++, line++) {
        unk204->attachScnMdlSimple(line, unk148[i + 3]->m_sceneModel, 0, 0.0625f);
        unk204->setAlignMode(line, MuMsg::Align_Center);
        unk204->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        unk204->setFontWidthModeAuto(line);
        unk204->getMessage()->setBufField34(line, 7);
    }
    for (int i = 0; line < 28; i++, line++) {
        unk204->attachScnMdlSimple(line, unk148[i + 3]->m_sceneModel, 1, 1.0f / 24.0f);
        unk204->setAlignMode(line, MuMsg::Align_Right);
        unk204->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        unk204->setFontWidthModeAuto(line);
        unk204->getMessage()->setBufField34(line, 7);
    }
    unk4C = list;
    for (u32 i = 0; i < (unk4C->m_isLoaded ? unk4C->m_count : 0); i++) {
        unk20C[i] = gmCheckCountFigure((u16)unk4C->m_data[i].id);
    }
    for (int i = 0; i < 22; i++) {
        unk134 = unk4C->getPageNumSeries(i);
        if (unk134 != 0) {
            unk130 = i;
            unk138 = 0;
            unk13C = unk4C->getFigListSeries(i, 0, unk50);
            break;
        }
    }
    drawListPage();
    fn_800B96E8(&unk80, 0xF0);
}

void tyFigTableTask::processAnim() {
    int changed = 0;
    switch (m_step) {
    case 0:
        if (9.0f == unk148[0]->m_modelAnim->getFrame())
            m_step = 1;
        break;
    case 1: {
        u32 flags = calcSelectPad();
        switch (unk128) {
        case 0:
            if (unk12C == 0 && (flags & 0x22)) {
                unk12C = 1;
                unk140 = 0;
                unk138 = 0;
                unk130 = 0;
                for (int i = 0x17; i < 0x21; i++) {
                    unk134 = unk4C->getPageNumKind(i);
                    if (unk134 != 0) {
                        unk130 = i - 0x17;
                        break;
                    }
                }
                changed = 1;
                g_sndSystem->playSE((SndID)0x23, -1, 0, 0, -1);
            } else if (unk12C == 1 && (flags & 0x41)) {
                unk12C = 0;
                unk140 = 0;
                unk138 = 0;
                unk130 = 0;
                for (int i = 0; i < 0x16; i++) {
                    unk134 = unk4C->getPageNumSeries(i);
                    if (unk134 != 0) {
                        unk130 = i;
                        break;
                    }
                }
                changed = 1;
                g_sndSystem->playSE((SndID)0x23, -1, 0, 0, -1);
            } else if (flags & 4) {
                changed = 1;
                unk128++;
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
            break;
        case 1:
            if (flags & 0x41) {
                changed = isChangeCategory__14tyFigTableTaskFv(this, 1, 1);
                if (changed) g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            } else if (flags & 0x22) {
                changed = isChangeCategory__14tyFigTableTaskFv(this, 0, 1);
                if (changed) g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            } else if (flags & 4) {
                changed = 1;
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                unk128++;
            } else if (flags & 8) {
                changed = 1;
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                unk128--;
            }
            break;
        case 2:
            if (flags & 1) changed = isMove__14tyFigTableTaskFv(this, 2, 1);
            else if (flags & 2) changed = isMove__14tyFigTableTaskFv(this, 3, 1);
            else if (flags & 4) changed = isMove__14tyFigTableTaskFv(this, 1, 1);
            else if (flags & 8) {
                changed = isMove__14tyFigTableTaskFv(this, 0, 1);
                if (!changed) {
                    changed = 1;
                    unk128--;
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                }
            } else if (flags & 0x40) changed = isMovePageBack__14tyFigTableTaskFv(this, 1, 1);
            else if (flags & 0x20) changed = isMovePageNext__14tyFigTableTaskFv(this, 1, 1);
            break;
        }
        if (changed) {
            if (unk12C == 0)
                unk13C = unk4C->getFigListSeries(unk130, unk138, unk50);
            else
                unk13C = unk4C->getFigListKind(unk130 + 0x17, unk138, unk50);
            drawListPage();
        } else if ((flags & 0x100) && (u32)unk128 == 2) {
            if (unk20C[unk50[unk140]]) {
                unk148[0]->setAnimName(&lbl_2_data_8C0[1], false);
                m_step = 2;
                unk44 = 1;
                g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        } else if (flags & 0x200) {
            unk148[0]->setAnimName(&lbl_2_data_8C0[1], false);
            m_step = 2;
            unk44 = 2;
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        }
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(gmGetMenuDecisionPad(), &status);
        if (status.m_error == 0) {
            float frame;
            switch (status.m_controllerType) {
            case 0: frame = 0.0f; break;
            case 1: frame = 1.0f; break;
            case 2: frame = 2.0f; break;
            case 3: frame = 3.0f; break;
            default: frame = 4.0f; break;
            }
            unk148[1]->setFrameVisible(frame);
        }
        break;
    }
    case 2:
        if (19.0f == unk148[0]->m_modelAnim->getFrame()) {
            m_step = 3;
            unk44 = 3;
        }
        break;
    }
}

u32 tyFigTableTask::calcSelectPad() {
    u32 result = 0;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    status.clamp();
    fn_800B9984(&unk80);

    status.m_buttonsPressedThisFrame2.bits |= unk80.m_trigger;
    u32 buttons2 = unk80.m_subRepeat;

    u32 buttons = status.m_buttonsPressedThisFrame2.bits;
    if (buttons & 0x8)
        result |= 0x8;
    if (buttons & 0x4)
        result |= 0x4;
    if (buttons & 0x1)
        result |= 0x1;
    if (buttons & 0x2)
        result |= 0x2;

    if (buttons2 & 0x1)
        result |= 0x40;
    if (buttons2 & 0x2)
        result |= 0x20;

    int ret = utility::getMenuKey(&unk80);
    if (ret & 0x1)
        result |= 0x1000;
    if (ret & 0x2)
        result |= 0x100;
    if (ret & 0x4)
        result |= 0x200;
    if (ret & 0x8)
        result |= 0x40;
    if (ret & 0x10)
        result |= 0x20;

    return result;
}

void tyFigTableTask::drawListPage() {
    unk148[1]->setFrameNode(unk12C);
    int isBack = 0;
    int isNext = 0;
    switch (unk128) {
    case 0:
        unk148[2]->setFrameNode(unk12C);
        unk148[27]->setFrameVisible(0.0f);
        unk148[28]->setFrameVisible(1.0f);
        isBack = unk12C == 1;
        isNext = unk12C == 0;
        unk148[29]->setFrameVisible(isBack ? 1.0f : 0.0f);
        unk148[30]->setFrameVisible(isNext ? 1.0f : 0.0f);
        break;
    case 1:
        unk148[2]->setFrameNode(2.0f);
        unk148[27]->setFrameVisible(1.0f);
        unk148[28]->setFrameVisible(1.0f);
        isBack = isChangeCategory__14tyFigTableTaskFv(this, 1, 0);
        isNext = isChangeCategory__14tyFigTableTaskFv(this, 0, 0);
        unk148[29]->setFrameVisible(isBack ? 1.0f : 0.0f);
        unk148[30]->setFrameVisible(isNext ? 1.0f : 0.0f);
        break;
    case 2: {
        unk148[2]->setFrameNode(3.0f + unk140);
        unk148[27]->setFrameVisible(1.0f);
        float down = isMove__14tyFigTableTaskFv(this, 1, 0) ? 1.0f : 0.0f;
        unk148[28]->setFrameVisible(down);
        float left = isMove__14tyFigTableTaskFv(this, 2, 0) ? 1.0f : 0.0f;
        unk148[29]->setFrameVisible(left);
        float right = isMove__14tyFigTableTaskFv(this, 3, 0) ? 1.0f : 0.0f;
        unk148[30]->setFrameVisible(right);
        isBack = isMovePageBack__14tyFigTableTaskFv(this, 0, 0);
        isNext = isMovePageNext__14tyFigTableTaskFv(this, 0, 0);
        break;
    }
    }
    unk148[1]->setFrameMatCol((isBack ? 1.0f : 0.0f) + (isNext ? 2.0f : 0.0f));
    if (unk12C == 0) {
        unk204->printIndex(0, unk130, unk208);
        unk204->setFontColor(1, 0x96, 0xCD, 0x8F, 0xFF);
        unk204->printIndex(1, unk130, unk208);
        unk204->setFontColor(2, 0x3D, 0xA4, 0x30, 0xFF);
    } else {
        unk204->printIndex(0, unk130 + 0x17, unk208);
        unk204->setFontColor(1, 0x8F, 0xC2, 0xF6, 0xFF);
        unk204->printIndex(1, unk130 + 0x17, unk208);
        unk204->setFontColor(2, 0x3E, 0x77, 0xAF, 0xFF);
    }
    char text[0x40];
    sprintf(text, "(%d/%d)", unk138 + 1, unk134);
    unk204->printf(2, text);
    sprintf(text, "(%d)", gmGetKindCountFigureExist());
    unk204->printf(3, text);
    for (int i = 0; i < 12; i++) {
        if (i < unk13C) {
            tyFigListData* data = &unk4C->m_data[unk50[i]];
            unk148[i + 3]->setFrameVisible(1.0f);
            bool isNew = gmCheckReferFigure((u16)unk4C->m_data[unk50[i]].id) == 0;
            if (isNew) {
                unk148[i + 15]->setFrameVisible(1.0f);
            } else {
                unk148[i + 15]->setFrameVisible(0.0f);
            }
            unk204->printIndex(i + 4, data->unk14, NULL);
            sprintf(text, "%s%d", lbl_2_data_840[1], unk20C[unk50[i]]);
            unk204->printf(i + 16, text);
            char texName[0x20];
            MuObject* object;
            sprintf(texName, "MenCollDisply01.%03d", data->bilTexIdx);
            if (unk144->GetResTex(texName).IsValid()) {
                object = unk148[i + 3];
                object->changeMaterialTex(object->m_resMdl.GetResMat("Figure_Icon_Tex")->m_id, texName, NULL);
            } else {
                object = unk148[i + 3];
                // MATCH-ONLY: the comma expression; it makes the compiler load the address of the name in front of the loop.
                object->changeMaterialTex(object->m_resMdl.GetResMat("Figure_Icon_Tex")->m_id, (0, "MenCollDisply01.000"), NULL);
            }
        } else {
            unk148[i + 3]->setFrameVisible(0.0f);
            unk148[i + 15]->setFrameVisible(0.0f);
            unk204->printf(i + 4, "");
            unk204->printf(i + 16, "");
        }
    }
}

extern "C" int isMove__14tyFigTableTaskFv(tyFigTableTask* self, int direction, int execute) {
    unsigned int current = self->unk140;
    unsigned int next = current;
    switch (direction) {
    case 0:
        if (current >= 3) next = current - 3;
        break;
    case 1:
        if (self->unk13C - 1 - current >= 3) next = current + 3;
        break;
    case 2:
        if (current % 3 != 0) next = current - 1;
        else return isMovePageBack__14tyFigTableTaskFv(self, execute, 0);
        break;
    case 3:
        if (current % 3 != 2 && current != self->unk13C - 1) next = current + 1;
        else return isMovePageNext__14tyFigTableTaskFv(self, execute, 0);
        break;
    }
    if (next != current) {
        if (execute) {
            self->unk140 = next;
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
        return 1;
    }
    return 0;
}

extern "C" int isMovePageNext__14tyFigTableTaskFv(tyFigTableTask* self, int execute, int isFirst) {
    u32 newCount = (u32)self->unk138 + 1;
    if ((u32)self->unk134 > newCount) {
        if (execute != 0) {
            u32 n;
            u32 k;
            self->unk138 = (s32)newCount;
            if (self->unk12C == 0) {
                self->unk13C = self->unk4C->getFigListSeries(self->unk130, newCount, self->unk50);
            } else {
                self->unk13C = self->unk4C->getFigListKind(self->unk130 + 0x17, newCount, self->unk50);
            }
            k = (u32)self->unk140 / 3;
            if ((u32)self->unk13C % 3 == 0) {
                n = (u32)self->unk13C / 3 - 1;
            } else {
                n = (u32)self->unk13C / 3;
            }
            self->unk140 = 0;
            if (isFirst == 0) {
                u32 i = 0;
                while (i < n && i < k) {
                    i++;
                    self->unk140 = self->unk140 + 3;
                }
            }
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
        return 1;
    }
    if (self->unk12C == 0) {
        s32 page = self->unk130;
        while (page < 0x15) {
            s32 found = self->unk4C->getPageNumSeries(page + 1);
            if (found != 0) {
                if (execute != 0) {
                    u32 r;
                    u32 n;
                    u32 k;
                    self->unk134 = found;
                    self->unk130 = page + 1;
                    self->unk138 = 0;
                    r = self->unk4C->getFigListSeries(page + 1, 0, self->unk50);
                    self->unk13C = (s32)r;
                    k = (u32)self->unk140 / 3;
                    if (r % 3 == 0) {
                        n = r / 3 - 1;
                    } else {
                        n = r / 3;
                    }
                    self->unk140 = 0;
                    if (isFirst == 0) {
                        u32 i = 0;
                        while (i < n && i < k) {
                            i++;
                            self->unk140 = self->unk140 + 3;
                        }
                    }
                    g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
                }
                return 1;
            }
            page++;
        }
    } else {
        s32 page = self->unk130;
        while (page < 9) {
            s32 found = self->unk4C->getPageNumKind(page + 0x18);
            if (found != 0) {
                if (execute != 0) {
                    u32 r;
                    u32 n;
                    u32 k;
                    s32 np = page + 1;
                    self->unk134 = found;
                    self->unk130 = np;
                    self->unk138 = 0;
                    r = self->unk4C->getFigListKind(np + 0x17, 0, self->unk50);
                    self->unk13C = (s32)r;
                    k = (u32)self->unk140 / 3;
                    if (r % 3 == 0) {
                        n = r / 3 - 1;
                    } else {
                        n = r / 3;
                    }
                    self->unk140 = 0;
                    if (isFirst == 0) {
                        u32 i = 0;
                        while (i < n && i < k) {
                            i++;
                            self->unk140 = self->unk140 + 3;
                        }
                    }
                    g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
                }
                return 1;
            }
            page++;
        }
    }
    return 0;
}

extern "C" int isMovePageBack__14tyFigTableTaskFv(tyFigTableTask* self, int execute, int isFirst) {
    s32 count = self->unk138;
    if (count != 0) {
        if (execute != 0) {
            s32 flag = self->unk12C;
            s32 newCount = count - 1;
            self->unk138 = newCount;
            if (flag == 0) {
                self->unk13C = self->unk4C->getFigListSeries(self->unk130, (u32)newCount, self->unk50);
            } else {
                self->unk13C = self->unk4C->getFigListKind(self->unk130 + 0x17, (u32)newCount, self->unk50);
            }
            if (isFirst != 0) {
                self->unk140 = 0;
            } else {
                self->unk140 = self->unk140 + 2;
            }
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
        return 1;
    }
    s32 page;
    s32 result;
    u32 R;
    u32 C;
    if (self->unk12C == 0) {
        page = self->unk130;
        while (page > 0) {
            result = self->unk4C->getPageNumSeries(page - 1);
            if (result != 0) {
                if (execute != 0) {
                    s32 newPage = page - 1;
                    s32 newCount = result - 1;
                    self->unk134 = result;
                    self->unk130 = newPage;
                    self->unk138 = newCount;
                    R = self->unk4C->getFigListSeries(newPage, (u32)newCount, self->unk50);
                    self->unk13C = R;
                    if (isFirst != 0) {
                        self->unk140 = 0;
                    } else {
                        C = (u32)self->unk140;
                        for (;;) {
                            if (R > C + 2) {
                                self->unk140 = C + 2;
                                break;
                            }
                            if (R > C) {
                                self->unk140 = C + (R % 3) - 1;
                                break;
                            }
                            C -= 3;
                        }
                    }
                    g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
                }
                return 1;
            }
            page--;
        }
    } else {
        page = self->unk130;
        while (page > 0) {
            result = self->unk4C->getPageNumKind(page + 0x16);
            if (result != 0) {
                if (execute != 0) {
                    s32 newPage = page - 1;
                    s32 newCount = result - 1;
                    self->unk134 = result;
                    self->unk130 = newPage;
                    self->unk138 = newCount;
                    R = self->unk4C->getFigListKind(newPage + 0x17, (u32)newCount, self->unk50);
                    self->unk13C = R;
                    if (isFirst != 0) {
                        self->unk140 = 0;
                    } else {
                        C = (u32)self->unk140;
                        for (;;) {
                            if (R > C + 2) {
                                self->unk140 = C + 2;
                                break;
                            }
                            if (R > C) {
                                self->unk140 = C + (R % 3) - 1;
                                break;
                            }
                            C -= 3;
                        }
                    }
                    g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
                }
                return 1;
            }
            page--;
        }
    }
    return 0;
}

extern "C" int isChangeCategory__14tyFigTableTaskFv(tyFigTableTask* self, int isBack, int execute) {
    long i;
    long n;
    s32 page;

    if (self->unk12C == 0) {
        if (isBack != 0) {
            for (i = self->unk130; i > 0; i--) {
                page = self->unk4C->getPageNumSeries(i - 1);
                if (page != 0) {
                    if (execute != 0) {
                        self->unk134 = page;
                        self->unk130 = i - 1;
                        self->unk138 = 0;
                        self->unk140 = 0;
                        self->unk13C = self->unk4C->getFigListSeries(i - 1, 0, self->unk50);
                    }
                    return 1;
                }
            }
        } else {
            for (i = self->unk130; i < 0x15; i++) {
                page = self->unk4C->getPageNumSeries(i + 1);
                if (page != 0) {
                    if (execute != 0) {
                        self->unk134 = page;
                        self->unk130 = i + 1;
                        self->unk138 = 0;
                        self->unk140 = 0;
                        self->unk13C = self->unk4C->getFigListSeries(i + 1, 0, self->unk50);
                    }
                    return 1;
                }
            }
        }
    } else {
        if (isBack != 0) {
            for (i = self->unk130; i > 0; i--) {
                page = self->unk4C->getPageNumKind(i + 0x16);
                if (page != 0) {
                    if (execute != 0) {
                        n = i - 1;
                        self->unk134 = page;
                        self->unk130 = n;
                        self->unk138 = 0;
                        self->unk140 = 0;
                        self->unk13C = self->unk4C->getFigListKind(n + 0x17, 0, self->unk50);
                    }
                    return 1;
                }
            }
        } else {
            for (i = self->unk130; i < 9; i++) {
                page = self->unk4C->getPageNumKind(i + 0x18);
                if (page != 0) {
                    if (execute != 0) {
                        n = i + 1;
                        self->unk134 = page;
                        self->unk130 = n;
                        self->unk138 = 0;
                        self->unk140 = 0;
                        self->unk13C = self->unk4C->getFigListKind(n + 0x17, 0, self->unk50);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" void setFigureData__14tyFigTableTaskFv(tyFigTableTask* self, u32 id, s32 sort) {
    tyFigListData* data = &self->unk4C->m_data[id];
    self->unk128 = 2;
    self->unk12C = (u32)sort;

    if (sort == 0) {
        self->unk130 = data->series;
        self->unk134 = (int)self->unk4C->getPageNumSeries(data->series);
        u32 i = 0;
        while (i < (u32)self->unk134) {
            u32 count = self->unk4C->getFigListSeries(data->series, i, self->unk50);
            for (u32 j = 0; j < count; j++) {
                if (self->unk50[j] == id) {
                    self->unk13C = count;
                    self->unk138 = i;
                    self->unk140 = j;
                    self->drawListPage();
                    return;
                }
            }
            i++;
        }
        setFigureData__14tyFigTableTaskFv(self, self->unk4C->nextIdSeries(id), sort);
    } else {
        self->unk130 = data->kind - 0x17;
        self->unk134 = (int)self->unk4C->getPageNumKind(data->kind);
        u32 i = 0;
        while (i < (u32)self->unk134) {
            u32 count = self->unk4C->getFigListKind(data->kind, i, self->unk50);
            for (u32 j = 0; j < count; j++) {
                if (self->unk50[j] == id) {
                    self->unk13C = count;
                    self->unk138 = i;
                    self->unk140 = j;
                    self->drawListPage();
                    return;
                }
            }
            i++;
        }
        setFigureData__14tyFigTableTaskFv(self, self->unk4C->nextIdKind(id), sort);
    }
}

tyFigTableTask::~tyFigTableTask() {
    g_gfSceneRoot->remove((nw4r::g3d::ScnMdl*)unk1C4[0]);
    for (u32 i = 0; i < 15; i++) {
        if (unk1C4[i] != NULL) {
            unk1C4[i]->Destroy();
            unk1C4[i] = NULL;
        }
    }
    for (u32 i = 0; i < 31; i++) {
        if (unk148[i] != NULL) {
            delete unk148[i];
            unk148[i] = NULL;
        }
    }
    delete unk204;
    unk200->exit();
    unk200 = NULL;
}

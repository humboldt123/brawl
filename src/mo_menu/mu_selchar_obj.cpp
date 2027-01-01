#define MU_SELCHAR_UNIT_DECLS
#include <gf/gf_archive.h>
#include <gm/gm_global.h>
#include <gm/gm_set_rule.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mt/mt_vector.h>
#include <mu/mu_msg.h>
#include <mu/menu.h>
#include <mu/mu_object.h>
#include <mu/mu_rule.h>
#include <mu/selchar/mu_selchar.h>
#include <mu/selchar/mu_selchar_coin.h>
#include <mu/selchar/mu_selchar_hand.h>
#include <mu/selchar/mu_selchar_panel_ctrl.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <types.h>
#include <snd/snd_system.h>
#include <string.h>
#include <gf/gf_pad_system.h>
#include <stdio.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <mu/mu_notice_wnd.h>
#include <nt/network.h>

// The menu helpers take three integers; this unit passes only the first one (see TIPS.md).
extern "C" int exchangeMuSelchkindToMuCharKind__6muMenuFiii(int selchKind);
extern "C" int isCharUsable__6muMenuFiii(int charKind);
extern "C" int isCharRefered__6muMenuFiii(int charKind);
extern "C" void setCharRefered__6muMenuFiii(int charKind);
extern "C" int exchangeMuCharKindToMuSelchkind__6muMenuFiii(int charKind);

// HYPOTHESIS: tells the other machines whether the battle is a team battle.
extern "C" void fn_800D846C(muWifiInterfaceTask* self, int isTeamBattle);

void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);

// BYTES: the original inlines these two here although mu_selchar.cpp has their only copies: they are inline functions of
// the headers, and the linker kept the copies of the first object.
inline int muSelCharTask::getSelCharType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

inline int muSelCharHand::getMode(int* arg) {
    if (arg) {
        *arg = m_modeArg;
    }
    return m_mode;
}

// HYPOTHESIS: byte flag, then each character as a word and its color as a byte.
struct muSelCharScorePair {
    u8 m_valid;
    char _pad1[3];
    int m_charKind0;
    u8 m_color0;
    char _pad2[3];
    int m_charKind1;
    u8 m_color1;
};

extern "C" int getTeamColor__19muWifiInterfaceTaskFi(muWifiInterfaceTask* self, int index);

// Creates the models that every kind of the screen has, and the groups that hold the pictures of the characters.
void muSelCharTask::createCommonModel(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* textureFile) {
    // HYPOTHESIS: the name of the model, its first place in m_objs, the end of its places (no more than the first: one
    // model), the priority it is drawn with.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_end;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrBg_TopN", 0, 0, 1 },
        { "MenSelchrPanel_TopN", 1, 1, 2 },
        { "MenSelchrBack_TopN", 2, 2, 3 },
        { "MenSelchrBack2_TopN", 3, 3, 4 },
        { "MenSelchrRfont_TopN", 4, 4, 5 },
        { "MenSelchrRule_TopN", 5, 5, 5 },
        { "MenSelchrRallow_TopN", 6, 6, 6 },
        { "MenSelchrRnum1_TopN", 7, 7, 7 },
        { "MenSelchrRnum2_TopN", 8, 8, 7 },
        { "MenSelchrRunit_TopN", 9, 9, 7 },
        { "MenSelchrRhold_TopN", 10, 10, 8 },
        { "MenSelchrPos_TopN", 11, 11, 23 },
        { "MenSelchrShadow_TopN", 62, 112, 22 },
        { "MenSelchrNew_TopN", 112, 162, 78 },
        { "MenSelchrReady_TopN", 162, 162, 104 },
        { "MenSelchrRulebase_TopN", 163, 163, 105 },
    };
    static const char* sFaceNames[] = {
        "MenSelchrFaceA_TopN", "MenSelchrFaceB_TopN", "MenSelchrFaceC_TopN",
        "MenSelchrFaceD_TopN", "MenSelchrFaceE_TopN", "MenSelchrFaceF_TopN",
        "MenSelchrFaceG_TopN", "MenSelchrFaceH_TopN", "MenSelchrFaceI_TopN",
    };
    struct {
        const char* m_name;
        u8 m_first;
        u8 m_end;
        u8 m_priority;
    } face = { NULL, Obj_FaceBase, 62, 23 };
    // HYPOTHESIS: the first model, the first place in m_allExpands, the end of its places, the number of its children.
    static const u8 sExpands[][4] = {
        { 1, 0, 0, 1 },
        { 11, 1, 1, 200 },
        { 12, 2, 52, 4 },
    };
    static const u8 sBgMotions[] = { 0, 2, 4, 0 };

    const u8 (*entry)[4];
    MEMAllocator* allocator;
    int count;
    int j;
    int i;
    createObjResFile(sModels, 16, resFile, NULL, false);
    face.m_name = sFaceNames[getFaceSize()];
    createObjResFile(&face, 1, resFile, textureFile, true);

    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    entry = sExpands;
    for (i = 0; i < 3; i++, entry++) {
        count = (*entry)[2] - (*entry)[1];
        if (count <= 0) {
            count = 1;
        }
        for (j = 0; j < count; j++) {
            m_allExpands[(*entry)[1] + j] = nw4r::g3d::ScnMdlExpand::Construct(
                allocator, NULL, (*entry)[3], m_objs[(*entry)[0] + j]->m_sceneModel);
        }
    }
    m_objs[1]->changeAnimN(sBgMotions[getSelCharTypeGroup(getSelCharType())], 0x18, false, false);
    m_objs[2]->changeAnimN(1, 1, false, false);
}

// Creates the models of the single-player kinds and the groups of the difficulty, the stocks and the high score.
void muSelCharTask::createSingleModel(nw4r::g3d::ResFile* resFile) {
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_end;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrStock0000_TopN", 168, 173, 10 },
        { "MenSelchrOption0000_TopN", 164, 164, 9 },
        { "MenSelchrOption0001_TopN", 167, 167, 9 },
        { "MenSelchrOption0002_TopN", 165, 165, 10 },
        { "MenSelchrOption0002_TopN", 166, 166, 10 },
        { "MenSelchrOption0002_TopN", 174, 174, 10 },
        { "MenSelchrOption0002_TopN", 175, 175, 10 },
        { "MenSelchrHiscore0000_TopN", 176, 176, 9 },
        { "MenSelchrHiscore0001_TopN", 177, 177, 10 },
        { "MenSelchrStock0000_TopN", 178, 178, 11 },
        { "MenSelchrStock0000_TopN", 179, 179, 11 },
        { "MenSelchrTitleS_TopN", 180, 180, 5 },
        { "MenSelchrHrselect_TopN", 181, 181, 5 },
        { "MenSelchrKmselect_TopN", 182, 182, 5 },
    };
    // HYPOTHESIS: the first model, the first place in m_allExpands, the end of its places, the number of its children.
    static const u8 sExpands[][4] = {
        { 164, 53, 53, 3 },
        { 167, 54, 54, 7 },
        { 176, 55, 55, 5 },
    };

    const u8 (*entry)[4];
    MEMAllocator* allocator;
    int count;
    int j;
    int i;
    createObjResFile(sModels, 14, resFile, NULL, false);
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    entry = sExpands;
    for (i = 0; i < 3; i++, entry++) {
        count = (*entry)[2] - (*entry)[1];
        if (count <= 0) {
            count = 1;
        }
        for (j = 0; j < count; j++) {
            m_allExpands[(*entry)[1] + j] = nw4r::g3d::ScnMdlExpand::Construct(
                allocator, NULL, (*entry)[3], m_objs[(*entry)[0] + j]->m_sceneModel);
        }
    }
}

void muSelCharTask::createWifiModel(nw4r::g3d::ResFile* resFile) {
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_end;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrTitleW_TopN", 183, 183, 5 },
        { "MenSelchrState0003_TopN", 184, 184, 79 },
        { "MenSelchrState0005_TopN", 185, 185, 10 },
        { "MenSelchrState0006_TopN", 186, 186, 10 },
        { "MenSelchrState0007_TopN", 187, 187, 103 },
    };
    createObjResFile(sModels, 5, resFile, nullptr, false);
}

// TODO: clean up, give variables real names
namespace jj_C154 {
struct MuObject {
    char pad[0x14];
    void* animation;
};

struct Entry {
    const char* name;
    unsigned char first, last, argument, pad;
};

struct Menu {
    char pad[0x13C];
    MuObject* objects[1];
};

extern "C" {

void* create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
    void*, const char*, int, void*, int);
void changeAnimN__8MuObjectFPCc(void*, const char*);
void setUpdateRate__16gfModelAnimationFf(void*, float);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
}

extern "C" void createObjResFile__13muSelCharTaskFPCviPQ34nw4r3g3d7ResFilePQ34nw4r3g3d7ResFileb(Menu* self, Entry* entries, int count,
                           void* resourceFile, void* otherResource, int flag) {
    int num;
    int i = 0;
    int j;
    Entry* entry = entries;
    MuObject* object;
    const char* name;
    char animationName[0x40];

    while (i < count) {
        num = 1;
        if (entry->first < entry->last)
            num = entry->last - entry->first;

        j = 0;
        while (j < num) {
            object = (MuObject*)create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                resourceFile, entry->name,
                flag ? entry->argument + j : entry->argument,
                otherResource, 0x2A);
            name = entry->name;
            self->objects[entry->first + j] = object;
            strcpy(animationName, name);
            strcat(animationName, "__0");
            changeAnimN__8MuObjectFPCc(object, animationName);
            if (object->animation)
                setUpdateRate__16gfModelAnimationFf(object->animation, 0.0f);
            ++j;
        }
        ++i;
        ++entry;
    }
}
}

// The models whose world matrices the screen waits for before it reads a rectangle from them (one per m_calcWorldCBs).
static const u8 sCalcWorldObjs[] = { 162, 2, 4, 5, 6, 164, 165, 166, 167, 174, 175, 181, 182, 185, 186 };

// Puts the world-matrix callback in front of the callback on each listed model.
void muSelCharTask::bindCalcWorldFlag() {
    nw4r::g3d::ScnMdl* model;
    for (int index = 0; index < 15; ++index) {
        int obj;
        if (index >= 0 && index < 15) {
            obj = sCalcWorldObjs[index];
        } else {
            obj = Obj_Num;
        }
        MuObject* object = m_objs[obj];
        if (object) {
            model = object->getSceneModel();
            m_calcWorldCBs[index].m_next = model->m_callback;
            model->m_callback = &m_calcWorldCBs[index];
            ScnObj_EnableCallbackExecOp(model, 4);
            ScnObj_EnableCallbackTiming(model, 1);
        }
    }
}

// Whether a character is shown on the screen: 0 not at all, 1 as a picture that cannot be picked yet, 2 normally.
// HYPOTHESIS: the meaning of the values and of the flag (it skips the test of the unlocked characters).
int muSelCharTask::getCharApparState(int selchKind, bool refer) {
    int charKind = exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind);
    if (!refer && !isCharUsable__6muMenuFiii(charKind)) {
        return 0;
    }
    if (!isCharRefered__6muMenuFiii(charKind)) {
        return 1;
    }
    return 2;
}

int muSelCharTask::getFaceSize() {
    static const int sNums[] = { 10, 12, 18, 21, 24, 32, 36, 40, 50 };
    const int* tbl = sNums;
    int num = m_charListNum;
    int i;
    for (i = 0; i < 9; i++) {
        if (tbl[i] >= num) {
            break;
        }
    }
    return i;
}

void muSelCharTask::addObj(int obj) {
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[obj]->m_sceneModel);
}

void muSelCharTask::removeObj(int obj) {
    m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
}

static const muSelCharTypeData sSelCharTypeData[] = {
    { 0x0004, 1, 1, 0x10, 0, 0x0000, -1 },
    { 0x0004, 5, 5, 0x10, 0, 0x0000, 8262 },
    { 0x0004, 3, 3, 0x10, 0, 0x0000, 8262 },
    { 0x0004, 1, 1, 0x10, 0, 0x0000, -1 },
    { 0x00B4, 1, 1, 0x40, 1, 0x0000, 8240 },
    { 0x00B4, 2, 14, 0x40, 2, 0x0000, 8241 },
    { 0x00B4, 12, 13, 0x40, 3, 0x0000, 8243 },
    { 0x00B4, 6, 7, 0x40, 4, 0x0000, 8245 },
    { 0x00B4, 8, 9, 0x40, 5, 0x0000, 8246 },
    { 0x00B4, 10, 11, 0x40, 6, 0x0000, 8262 },
    { 0x00B4, 5, 5, 0x40, 12, 0x0000, 8244 },
    { 0x00B4, 3, 4, 0x40, 0, 0x0000, 8262 },
    { 0x0004, 1, 1, 0x30, 0, 0x0000, -1 },
    { 0x00B7, 6, 6, 0x40, 6, 0x0000, 8262 },
    { 0x00B7, 7, 7, 0x40, 5, 0x0000, 8246 },
    { 0x00B7, 5, 5, 0x40, 3, 0x0000, 8243 },
    { 0x00B7, 1, 1, 0x20, 0, 0x0000, 8247 },
    { 0x00B7, 2, 2, 0x20, 0, 0x0000, 8248 },
    { 0x00B7, 3, 3, 0x00, 0, 0x0000, 8262 },
};

const muSelCharTypeData* muSelCharTask::getSelCharTypeData(int selCharType) {
    return &sSelCharTypeData[selCharType];
}

// The high score of a kind of the select screen; the Multi-Man Brawl (kinds 9 and 13) has one for each of its kinds.
int muSelCharTask::getSelCharTypeHighScoreKind(int selCharType) {
    static const u8 sKumiteHighScoreKind[] = { 6, 7, 8, 9, 10, 11 };
    if (selCharType == 9 || selCharType == 13) {
        return sKumiteHighScoreKind[m_kumiteType];
    }
    return getSelCharTypeData(selCharType)->m_highScoreKind;
}

// Sets whether the battle is a team battle and shows the title of the screen for it.
void muSelCharTask::setMeleeKind(bool isTeamBattle) {
    bool isUpdate = false;
    m_scnGroup->Remove(m_objs[4]->m_sceneModel);
    if (m_objs[180]) {
        m_scnGroup->Remove(m_objs[180]->m_sceneModel);
    }
    if (m_objs[183]) {
        m_scnGroup->Remove(m_objs[183]->m_sceneModel);
    }
    int obj;
    float frame;
    int selCharType = getSelCharType();
    if (selCharType != 1) {
        const muSelCharTypeData* data = getSelCharTypeData(selCharType);
        obj = data->m_flags;
        if (m_isEntried2P) {
            frame = data->m_unk3;
        } else {
            frame = data->m_unk2;
        }
        if ((data->m_unk4 >> 4) & 1) {
            if (isTeamBattle) {
                obj = 4;
                frame = 2.0f;
            }
            isUpdate = true;
        }
    } else {
        obj = 4;
        frame = m_queueMeleeDropRule == 0 ? 5.0f : 4.0f;
    }
    MuObject* object = m_objs[obj];
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
    object->setFrameTex(frame);
    if (obj == 4) {
        object->setFrameVisible(frame);
    }
    m_isTeamBattle = isTeamBattle;
    if (isTeamBattle) {
        m_teamBattleTouch = 1;
    }
    if (isUpdate) {
        for (int i = 0; i < m_numPlayerAreas; i++) {
            m_selCharPlayerAreas[i]->updateMeleeKind();
        }
    }
    if (getSelCharTypeGroup(getSelCharType()) == 2) {
        fn_800D846C(g_muWifiInterfaceTask, isTeamBattle != 0);
    }
}

int muSelCharTask::getRuleDispType() {
    int dispType = (getSelCharTypeData(getSelCharType())->m_unk4 >> 5) & 7;
    if (m_unk5D0) {
        dispType = 3;
    }
    if (getSelCharType() == 12 && isWifiGameMaster()) {
        dispType = 0;
    }
    return dispType;
}

// Shows the rule of the battle (the time or the stocks) and the buttons that the kind of the screen has.
void muSelCharTask::dispRule() {
    // HYPOTHESIS: the lines of the text of the rule, one per kind of the rule; the end is that of the Multi-Man Brawl.
    static const int sRuleMsgs[] = { 4, 5, 6, 0, 9, 10, 11, 12, 13, 14 };
    m_scnGroup->Remove(m_objs[5]->m_sceneModel);
    m_scnGroup->Remove(m_objs[6]->m_sceneModel);
    m_scnGroup->Remove(m_objs[9]->m_sceneModel);
    if (isSelCharTypeOnline(getSelCharType())) {
        m_scnGroup->Remove(m_objs[185]->m_sceneModel);
        m_scnGroup->Remove(m_objs[186]->m_sceneModel);
    }
    int dispType = getRuleDispType();
    if (dispType != 2) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[5]->m_sceneModel);
        switch (dispType) {
        case 0:
        case 1: {
            if (dispType == 0) {
                m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[6]->m_sceneModel);
            }
            MuObject* object;
            int rule;
            int num;
            if ((rule = unk5D4) == 1) {
                num = m_ruleNumStock;
            } else {
                num = unk5D8;
            }
            dispRuleNum(num);
            object = m_objs[9];
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
            object->setFrameTex(rule == 1 ? 2.0f : 1.0f);
            break;
        }
        case 2:
            break;
        case 3:
            m_objs[5]->setFrameNode(1.0f);
            break;
        }
        u32 message;
        MuMsg::AlignMode align;
        switch (dispType) {
        case 0:
        case 1:
            if (getSelCharType() == 0x12) {
                message = 8;
            } else {
                message = sRuleMsgs[unk5D4];
            }
            align = MuMsg::Align_Left;
            break;
        case 2:
            break;
        case 3:
            message = 7;
            align = MuMsg::Align_Center;
            break;
        }
        m_highScoreMsg->setAlignMode(0, align);
        m_highScoreMsg->printIndex(0, message, NULL);
        int type = getSelCharType();
        bool enabled;
        if (isSelCharTypeOnline(type) &&
            ((type == 12 && !isWifiGameMaster()) || getSelCharType() == 0x10 || getSelCharType() == 0x11)) {
            enabled = true;
        } else {
            enabled = false;
        }
        if (enabled) {
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[185]->m_sceneModel);
        }
        type = getSelCharType();
        if (isSelCharTypeOnline(type) &&
            ((type == 12 && !isWifiGameMaster()) || getSelCharType() == 0x10 || getSelCharType() == 0x11)) {
            enabled = g_GameGlobal->checkHideMenuRandomStageSW();
        } else {
            enabled = false;
        }
        if (enabled) {
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[186]->m_sceneModel);
        }
    }
}

// Shows the two digits of the number of the rule (0: the picture of no limit).
void muSelCharTask::dispRuleNum(int num) {
    m_scnGroup->Remove(m_objs[7]->m_sceneModel);
    m_scnGroup->Remove(m_objs[8]->m_sceneModel);
    float ones;
    float tens;
    float visible;
    if (num == 0) {
        ones = tens = 10.0f;
        visible = 1.0f;
    } else {
        ones = num % 10;
        tens = num / 10;
        visible = num >= 10 ? 1.0f : 0.0f;
    }
    MuObject* object = m_objs[7];
    object->setFrameTex(ones);
    object->setFrameVisible(visible);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
    object = m_objs[8];
    object->setFrameTex(tens);
    object->setFrameVisible(visible);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
}

// The longest time of a battle in minutes (the shortest is 1 minute for kinds 1 and 0x12, 0 for no limit otherwise).
int muSelCharTask::getRuleTimeMax() {
    int max = 99;
    if (getSelCharType() == 0x12) {
        max = 60;
    }
    return max;
}

int muSelCharTask::getRuleTimeMin() {
    switch (getSelCharType()) {
    case 1:
    case 0x12:
        return 1;
    }
    return 0;
}

// TODO: clean up, give variables real names
namespace jj_D0D8 {

struct SelCharState {
    char pad000[0x5d4];
    s32 m_5d4;
    s32 m_5d8;
    s32 m_5dc;
};

extern "C" {
int isWifiGameMaster__13muSelCharTaskFv(void* self);
void sendWifiGameRule__13muSelCharTaskFbb(SelCharState* self, s32 a, u32 b);
void dispRuleNum__13muSelCharTaskFi(SelCharState* self, s32 v);
}

extern "C" void incRuleNum__13muSelCharTaskFv(SelCharState* self) {
    s32 idx;

    if (self->m_5d4 == 1) {
        int state;
        int result;
        s32 v;
        v = self->m_5dc + 1;
        if (v > 0x63) {
            v = 1;
        }
        self->m_5dc = v;
        idx = v;

        state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state >= 0 && state < 4) result = 1; else result = 0;
        if (result != 0) {
            result = 0;
        } else {
            if (state >= 4 && state < 0xc) result = 1; else result = 0;
            if (result != 0) {
                result = 1;
            } else {
                int r0_4;
                if (state >= 0xc && state < 0x10) r0_4 = 1; else r0_4 = 0;
                result = 3;
                if (r0_4 != 0) result = 2;
            }
        }
        if (result == 2) {
            if (isWifiGameMaster__13muSelCharTaskFv(self) != 0) {
                sendWifiGameRule__13muSelCharTaskFbb(self, 0, 1);
            }
        }
    } else {
        int state;
        int result;
        int limit;
        int st;
        s32 v;
        limit = 0x63;
        st = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (st == 0x12) limit = 0x3c;
        v = self->m_5d8 + 1;
        if (v > limit) {
            switch (st) {
            case 1:
            case 0x12:
                v = 1;
                break;
            default:
                v = 0;
                break;
            }
        }
        self->m_5d8 = v;
        idx = v;

        state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state >= 0 && state < 4) result = 1; else result = 0;
        if (result != 0) {
            result = 0;
        } else {
            if (state >= 4 && state < 0xc) result = 1; else result = 0;
            if (result != 0) {
                result = 1;
            } else {
                int r0_5;
                if (state >= 0xc && state < 0x10) r0_5 = 1; else r0_5 = 0;
                result = 3;
                if (r0_5 != 0) result = 2;
            }
        }
        if (result == 2) {
            if (isWifiGameMaster__13muSelCharTaskFv(self) != 0) {
                sendWifiGameRule__13muSelCharTaskFbb(self, 0, 1);
            }
        }
    }
    dispRuleNum__13muSelCharTaskFi(self, idx);
}
}

// TODO: clean up, give variables real names
namespace jj_D30C {

struct SelCharState {
    char pad[0x5d4];
    s32 m_5d4;
    s32 m_5d8;
    s32 m_5dc;
};

extern "C" {
int isWifiGameMaster__13muSelCharTaskFv(void*);
void sendWifiGameRule__13muSelCharTaskFbb(SelCharState*, s32, u32);
void dispRuleNum__13muSelCharTaskFi(SelCharState*, s32);
}

static inline void updateIndex(s32 index, SelCharState* self) {
    dispRuleNum__13muSelCharTaskFi(self, index);
}

extern "C" void decRuleNum__13muSelCharTaskFv(SelCharState* arg) {
        int state2;
    s32 idx;
    SelCharState* self = arg;

    if (self->m_5d4 == 1) {
        int state;
        int result;
        s32 v;

        v = self->m_5dc - 1;
        if (v < 1)
            v = 0x63;
        idx = v;
        self->m_5dc = idx;

        state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state >= 0 && state < 4)
            result = 1;
        else
            result = 0;

        if (result != 0) {
            result = 0;
        } else {
            if (state >= 4 && state < 0xc)
                result = 1;
            else
                result = 0;

            if (result != 0) {
                result = 1;
            } else {
                int r0_4;
                if (state >= 0xc && state < 0x10)
                    r0_4 = 1;
                else
                    r0_4 = 0;
                result = 3;
                if (r0_4 != 0)
                    result = 2;
            }
        }

        if (result == 2) {
            if (isWifiGameMaster__13muSelCharTaskFv(self) != 0)
                sendWifiGameRule__13muSelCharTaskFbb(self, 0, 1);
        }
    } else {
        int flag;
        int state1 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        s32 v;

        switch (state1) {
        case 1:
        case 0x12:
            flag = 1;
            break;
        default:
            flag = 0;
            break;
        }

        v = self->m_5d8 - 1;
        if (v < flag) {
            v = 0x63;
            if (state1 == 0x12)
                v = 0x3c;
        }
        idx = v;
        self->m_5d8 = idx;

        state2 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        int result;
        if (state2 >= 0 && state2 < 4)
            result = 1;
        else
            result = 0;

        if (result != 0) {
            result = 0;
        } else {
            if (state2 >= 4 && state2 < 0xc)
                result = 1;
            else
                result = 0;

            if (result != 0) {
                result = 1;
            } else {
                int r0_4;
                if (state2 >= 0xc && state2 < 0x10)
                    r0_4 = 1;
                else
                    r0_4 = 0;
                result = 3;
                if (r0_4 != 0)
                    result = 2;
            }
        }

        if (result == 2) {
            if (isWifiGameMaster__13muSelCharTaskFv(self) != 0)
                sendWifiGameRule__13muSelCharTaskFbb(self, 0, 1);
        }
    }

    updateIndex(idx, self);
}
}

void muSelCharTask::setFaceIconMotion(int faceIdx, int motion) {
    static MuAnimNameData sMotions[] = {
        { 10.0f, 10.0f, 0, NULL, 0x11 },
        { 0.0f, 9.0f, 0, NULL, 1 },
        { 10.0f, 30.0f, 0, NULL, 0x10 },
        { 10.0f, 20.0f, 0, NULL, 1 },
    };
    MuObject* obj = m_objs[Obj_FaceBase + faceIdx];
    char animName[64];
    const nw4r::g3d::ResMdlData* mdl = obj->m_resMdl.ptr();
    strcpy(animName, mdl->m_toName != 0 ? reinterpret_cast<const char*>(mdl) + mdl->m_toName : NULL);
    strcat(animName, "__0");
    sMotions[motion].m_name = animName;
    obj->setAnimName(&sMotions[motion], false);
    obj->m_scnMdl->SetPriorityDrawOpa(0x49);
    obj->m_scnMdl->SetPriorityDrawXlu(0x49);
}

void muSelCharTask::faceIconMain() {
    // BYTES: a cursor stepped by one pointer keeps the picture in r31 and the cursor in r30.
    MuObject* icon;
    muSelCharTask* cursor = this;
    int i = 0;
    while (i < m_charListNum) {
        icon = cursor->m_objs[Obj_FaceBase];
        if (icon->m_modelAnim->m_anmObjChrRes->GetUpdateRate() <= 0.0f) {
            icon->m_scnMdl->SetPriorityDrawOpa(i + 0x17);
            icon->m_scnMdl->SetPriorityDrawXlu(i + 0x17);
        }
        cursor = reinterpret_cast<muSelCharTask*>(reinterpret_cast<char*>(cursor) + 4);
        i++;
    }
}

// Puts the pictures of the characters of the list on their places.
static inline int getReferState(int selchKind) {
    int referred = isCharRefered__6muMenuFiii(exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind));
    int state = 1;
    if (referred != 0) {
        state = 2;
    }
    return state;
}

// The node frame and the visibility frame are the same.
static inline void setFrame(MuObject* object, float frame) {
    object->setFrameNode(frame);
    object->setFrameVisible(frame);
}

// One picture of the list: its texture, its name and the mark when the character is not referred yet.
static inline void addIcon(muSelCharTask* task, nw4r::g3d::ScnMdlExpand* expand, int kind, int i, float size) {
    float frame;
    switch (kind) {
    case 14:
        frame = 411.0f;
        break;
    case 0x29:
        frame = 501.0f;
        break;
    default:
        frame = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(kind)) * 10 + 1;
        break;
    }
    task->m_objs[muSelCharTask::Obj_FaceBase + i]->setFrameTex(frame);
    char node[8];
    sprintf(node, "pos%d", i + 1);
    expand->PushBack(task->m_expands[muSelCharTask::Expand_FaceBase + i], node);
    MuObject* object = task->m_objs[62 + i];
    object->setFrameNode(size);
    expand->PushBack(object->m_sceneModel, node);
    if (kind != 0x29) {
        int state = getReferState(kind);
        if (state != 2) {
            object = task->m_objs[112 + i];
            object->setFrameNode(size);
            object->setFrameVisible(1.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
            expand->PushBack(object->m_sceneModel, node);
        }
    }
}

void muSelCharTask::dispFaceIcon() {
    int num = m_charListNum;
    setFrame(m_objs[11], num);
    nw4r::g3d::ScnMdlExpand* expand = m_expands[1];
    nw4r::g3d::ScnGroup* group = m_scnGroup;
    group->Insert(group->sceneItemsCount, expand);
    float size = getFaceSize() + 1;
    for (int i = 0; i < num; i++) {
        addIcon(this, expand, m_charList[i], i, size);
        setFaceIconMotion(i, 1);
    }
}

// Marks a character as seen and takes the "not seen" picture off its icon.
void muSelCharTask::setReferFlag(int selchKind) {
    int referred = isCharRefered__6muMenuFiii(exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind));
    int state = 1;
    if (referred != 0) {
        state = 2;
    }
    if (state != 2) {
        setCharRefered__6muMenuFiii(exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind));
        int idx = getCharListIdx(selchKind);
        // HYPOTHESIS: 0x70 is the first "not seen" picture; expand 1 holds those pictures.
        m_expands[1]->Remove(m_objs[idx + 0x70]->m_sceneModel);
    }
}

// The place of a character in the list of the screen (-1: not on the screen). The characters that share a picture (the two
// forms of a character, the Pokemon Trainer and his Pokemon) are found by the first of them.
int muSelCharTask::getCharListIdx(int charKind) {
    int i;
    int idx = -1;
    for (i = 0; i < m_charListNum; i++) {
        int kind = m_charList[i];
        switch (charKind) {
        case 3:
        case 4:
            if (kind == 3) {
                idx = i;
            }
            break;
        case 14:
        case 15:
            if (kind == 14) {
                idx = i;
            }
            break;
        case 27:
        case 28:
        case 29:
        case 30:
            if (kind == 27) {
                idx = i;
            }
            break;
        default:
            if (kind == charKind) {
                idx = i;
            }
            break;
        }
        if (idx >= 0) {
            break;
        }
    }
    return idx;
}

// The center of the picture of a character.
bool muSelCharTask::getFacePos(Vec2f* pos, int charKind) {
    Rect2D rect;
    if (!getFaceRect(&rect, charKind)) {
        return false;
    }
    pos->m_x = (rect.m_right + rect.m_left) / 2.0f;
    pos->m_y = (rect.m_down + rect.m_up) / 2.0f;
    return true;
}

// The corners of the picture of a character.
bool muSelCharTask::getFaceRect(Rect2D* rect, int charKind) {
    int idx = getCharListIdx(charKind);
    if (idx < 0) {
        return false;
    }
    m_objs[Obj_FaceBase + idx]->getRect3D(rect, "colL", "colR");
    return true;
}

// Which part of the screen a height is in.
int muSelCharTask::getScreenArea(Vec2f pos) {
    if (pos.m_y >= 16.0f) {
        return 0;
    }
    if (pos.m_y < -5.4f) {
        return 2;
    }
    return 1;
}

// What of the screen a point is on (0: nothing), and its rectangle.
int muSelCharTask::getCollKind(Rect2D* rect, Vec2f* pos) {
    // HYPOTHESIS: the result, the model, the number of the rectangle of the model (0: it has only one), the condition.
    // MATCH-ONLY: a table of bytes and not of structures, so that a pointer can go through it.
    static const u8 sColls[][4] = {
        { 2, 2, 0, 0 }, { 3, 4, 0, 3 }, { 4, 5, 0, 2 }, { 5, 6, 2, 1 }, { 6, 6, 0, 1 }, { 7, 6, 3, 1 },
        { 9, 164, 0, 6 }, { 10, 164, 2, 6 }, { 11, 164, 3, 6 }, { 12, 164, 4, 6 }, { 13, 164, 5, 6 }, { 14, 165, 0, 7 },
        { 15, 166, 0, 7 }, { 16, 167, 0, 8 }, { 17, 167, 2, 8 }, { 18, 167, 3, 8 }, { 19, 167, 4, 8 }, { 20, 167, 5, 8 },
        { 21, 174, 0, 8 }, { 22, 175, 0, 8 }, { 23, 181, 0, 9 }, { 24, 182, 0, 10 }, { 25, 185, 0, 4 }, { 26, 186, 0, 5 },
    };
    MuObject* object;
    const u8 (*coll)[4];
    int n;
    int enabled;
    int objNo;
    Rect2D objRect;
    if (m_readyState == 2) {
        // 2: the screen does not watch this model.
        int calcWorldDone;
        int i;
        const u8* calcObjs = sCalcWorldObjs;
        for (i = 0; i < 15; calcObjs++, i++) {
            int calcObj;
            if (i >= 0 && i < 15) {
                calcObj = *calcObjs;
            } else {
                calcObj = Obj_Num;
            }
            if (Obj_ReadyButton == calcObj) {
                break;
            }
        }
        if (i == 15) {
            calcWorldDone = 2;
        } else {
            calcWorldDone = m_calcWorldCBs[i].m_calcWorldDone != 0;
        }
        if (calcWorldDone == 1) {
            m_objs[Obj_ReadyButton]->getRect3D(&objRect, "colL", "colR");
            if (objRect.m_left <= pos->m_x && objRect.m_right >= pos->m_x &&
                objRect.m_down <= pos->m_y && objRect.m_up >= pos->m_y) {
                *rect = objRect;
                return 8;
            }
        }
    }
    for (n = 0, coll = sColls; n < 24; n++, coll++) {
        objNo = (*coll)[1];
        object = m_objs[objNo];
        if (object) {
            switch ((*coll)[3]) {
            case 1:
                if (getRuleDispType() == 0) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                break;
            case 2:
                if ((getRuleDispType() == 0 || getRuleDispType() == 3) && getSelCharType() != 0x12) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                break;
            case 3:
                enabled = canTeamBattle();
                break;
            case 4: {
                int type = getSelCharType();
                bool online;
                if (isSelCharTypeOnline(type) &&
                    ((type == 12 && !isWifiGameMaster()) || getSelCharType() == 0x10 || getSelCharType() == 0x11)) {
                    online = true;
                } else {
                    online = false;
                }
                if (online) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                break;
            }
            case 5: {
                int type = getSelCharType();
                bool online;
                if (isSelCharTypeOnline(type) &&
                    ((type == 12 && !isWifiGameMaster()) || getSelCharType() == 0x10 || getSelCharType() == 0x11)) {
                    online = g_GameGlobal->checkHideMenuRandomStageSW();
                } else {
                    online = false;
                }
                if (online) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                break;
            }
            case 6: {
                int type = getSelCharType();
                bool hasLevel;
                if (type == 4 || type == 5 || type == 6 || type == 7 || type == 15) {
                    hasLevel = true;
                } else {
                    hasLevel = false;
                }
                if (hasLevel && (*coll)[2] <= m_maxDiff) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                if (type == 15 && !isWifiGameMaster()) {
                    enabled = 0;
                }
                if (m_maxDiff <= 1) {
                    enabled = 0;
                }
                break;
            }
            case 9: {
                int type = getSelCharType();
                bool isHomerun;
                if (type == 8 || type == 14) {
                    isHomerun = true;
                } else {
                    isHomerun = false;
                }
                if (isHomerun) {
                    if (isSelCharTypeOnline(type)) {
                        enabled = isWifiGameMaster();
                    } else {
                        enabled = m_isEntried2P;
                    }
                } else {
                    enabled = 0;
                }
                break;
            }
            case 10: {
                int type = getSelCharType();
                bool isKumite;
                if (type == 9 || type == 13) {
                    isKumite = true;
                } else {
                    isKumite = false;
                }
                if (isKumite) {
                    if (isSelCharTypeOnline(type)) {
                        enabled = isWifiGameMaster();
                    } else {
                        enabled = 1;
                    }
                } else {
                    enabled = 0;
                }
                break;
            }
            case 7: {
                int type = getSelCharType();
                if (type == 4 || type == 5 || type == 6 || type == 7 || type == 15) {
                    enabled = 1;
                } else {
                    enabled = 0;
                }
                if (type == 15 && !isWifiGameMaster()) {
                    enabled = 0;
                }
                if (m_maxDiff <= 1) {
                    enabled = 0;
                }
                break;
            }
            case 8:
                enabled = getSelCharType() == 4;
                break;
            default:
                enabled = 1;
                break;
            }
            if (enabled) {
                char nodeL[8];
                char nodeR[8];
                const char* left;
                const char* right;
                int index = (*coll)[2];
                if (index > 0) {
                    sprintf(nodeL, "colL%d", index);
                    left = nodeL;
                    sprintf(nodeR, "colR%d", index);
                    right = nodeR;
                } else {
                    left = "colL";
                    right = "colR";
                }
                // 2: the screen does not watch this model.
                int calcWorldDone;
                int i;
                const u8* calcObjs = sCalcWorldObjs;
                for (i = 0; i < 15; calcObjs++, i++) {
                    int calcObj;
                    if (i >= 0 && i < 15) {
                        calcObj = *calcObjs;
                    } else {
                        calcObj = Obj_Num;
                    }
                    if (objNo == calcObj) {
                        break;
                    }
                }
                if (i == 15) {
                    calcWorldDone = 2;
                } else {
                    calcWorldDone = m_calcWorldCBs[i].m_calcWorldDone != 0;
                }
                if (calcWorldDone == 1) {
                    object->getRect3D(&objRect, left, right);
                    if (objRect.m_left <= pos->m_x && objRect.m_right >= pos->m_x &&
                        objRect.m_down <= pos->m_y && objRect.m_up >= pos->m_y) {
                        *rect = objRect;
                        return sColls[n][0];
                    }
                }
            }
        }
    }
    return 0;
}

bool muSelCharTask::canTeamBattle() {
    int selCharType = getSelCharType();
    if (!((getSelCharTypeData(selCharType)->m_unk4 >> 4) & 1)) {
        return false;
    }
    if (getSelCharTypeGroup(selCharType) == 2) {
        if (!isWifiGameMaster()) {
            return false;
        }
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        for (int i = 0; i < m_numPlayerAreas; i++) {
            int state = wifi->getMeleeMenuSeq(i);
            if ((state == 2 || state == 3) && getTeamColor__19muWifiInterfaceTaskFi(wifi, i) == 3) {
                return false;
            }
        }
    }
    return true;
}

int muSelCharTask::getCollKindPlayerArea(Rect2D* rect, int* areaIdx, Vec2f* pos, int handAreaIdx) {
    for (int i = 0; i < m_numPlayerAreas; i++) {
        int collKind = m_selCharPlayerAreas[i]->getCollKind(rect, pos, handAreaIdx);
        if (collKind) {
            *areaIdx = i;
            return collKind;
        }
    }
    return 0;
}

int muSelCharTask::getCollCharKind(Vec2f* pos) {
    for (int faceIdx = 0; faceIdx < m_charListNum; faceIdx++) {
        Rect2D rect;
        m_objs[Obj_FaceBase + faceIdx]->getRect3D(&rect, "colL", "colR");
        if (rect.m_left <= pos->m_x && rect.m_right >= pos->m_x &&
            rect.m_down <= pos->m_y && rect.m_up >= pos->m_y) {
            return m_charList[faceIdx];
        }
    }
    return 0x28;
}

// The area of the coin that lies under a point (-1: none). The own coin of the hand comes first, then the nearest one.
int muSelCharTask::getCollCoin(Rect2D* rect, Vec2f* pos, int handAreaIdx) {
    bool hits[num_player_areas];
    for (int i = 0; i < num_player_areas; i++) {
        hits[i] = false;
    }
    float distances[num_player_areas];
    Rect2D rects[num_player_areas];
    int areaIdx = -1;
    float nearest = 10000.0f;
    float distance;
    for (int i = 0; i < m_numPlayerAreas; i++) {
        muSelCharCoin* coin = getCoin(i);
        if (coin->getPlayerKind() != 0 && !coin->m_hand &&
            (coin->getPlayerKind() != 1 || handAreaIdx == coin->m_playerArea->m_areaIdx)) {
            Vec2f coinPos;
            coinPos = coin->getPos();
            float radius = coin->getRadius();
            coinPos.m_y += radius / 2.0f;
            distance = coinPos.distance(pos);
            if (distance <= radius) {
                hits[i] = true;
                distances[i] = distance;
                rects[i].m_left = coinPos.m_x - radius;
                rects[i].m_right = coinPos.m_x + radius;
                rects[i].m_down = coinPos.m_y - radius;
                rects[i].m_up = coinPos.m_y + radius;
            }
        }
    }
    if (hits[handAreaIdx]) {
        *rect = rects[handAreaIdx];
        return handAreaIdx;
    }
    for (int i = 0; i < m_numPlayerAreas; i++) {
        if (hits[i] && distances[i] < nearest) {
            // BUG: the original keeps the last distance of the first loop here, not that of this coin.
            nearest = distance;
            areaIdx = i;
            *rect = rects[i];
        }
    }
    return areaIdx;
}

void muSelCharTask::setRuleNumHoldCursorVisible(bool visible) {
    MuObject* obj = m_objs[Obj_RuleNumHold];
    m_scnGroup->Remove(obj->m_sceneModel);
    if (visible) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
        obj->setFrameMatCol(0.0f);
        obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
}

// Puts the cursor (the number of a player on a coin) on the picture of a character.
void muSelCharTask::setCursor(int charKind, MuObject* cursor) {
    cursor->m_sceneModel->DetachFromParent();
    int idx = getCharListIdx(charKind);
    if (idx >= 0) {
        m_expands[Expand_FaceBase + idx]->PushBack(cursor->m_sceneModel, "rotN");
    }
}

void muSelCharTask::removeCursor(MuObject* cursor) {
    cursor->m_sceneModel->DetachFromParent();
}

// The motions of the background, one line per group of kinds of the screen: not ready, ready.
static const u8 sReadyBgMotions[4][2] = { { 0, 1 }, { 2, 3 }, { 4, 5 }, { 4, 5 } };

void muSelCharTask::setReadyState(int state) {
    MuObject* object = m_objs[Obj_ReadyButton];
    m_scnGroup->Remove(object->m_sceneModel);
    if (state != 0) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
        object->changeAnimN(state != 1, 0x11, true, false);
    }
    static const u8 sMotions[] = { 0, 1, 2 };
    u32 motion = sMotions[state];
    object = m_objs[1];
    int type = getSelCharType();
    int group;
    if (isSelCharTypeIn(type, 0, 4)) group = 0;
    else if (isSelCharTypeIn(type, 4, 12)) group = 1;
    else {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (inGroup) group = 2;
    }
    int animation;
    bool play;
    if (motion <= 1) {
        animation = sReadyBgMotions[group][0];
        play = motion == 1;
    } else {
        animation = sReadyBgMotions[group][1];
        play = true;
    }
    object->changeAnimN(animation, 0x18, play, false);
    m_readyState = state;
}

void muSelCharTask::dispCanceled() {
    MuObject* obj = m_objs[2];
    obj->setFrameMatCol(15.0f);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
}

void muSelCharTask::readyStateMain() {
    if (m_readyState == 1) {
        MuObject* object = m_objs[Obj_ReadyButton];
        if (object->isNodeAnimFinished()) {
            m_readyState = 2;
            object->changeAnimN(m_readyButtonPointed ? 2 : 1, 0x11, true, false);
            object = m_objs[1];
            int selCharType = getSelCharType();
            int group;
            if (isSelCharTypeIn(selCharType, 0, 4)) {
                group = 0;
            } else if (isSelCharTypeIn(selCharType, 4, 12)) {
                group = 1;
            } else {
                bool inGroup = isSelCharTypeIn(selCharType, 12, 16);
                group = 3;
                if (inGroup) {
                    group = 2;
                }
            }
            object->changeAnimN(sReadyBgMotions[group][1], 0x18, true, false);
        }
    }
}

void muSelCharTask::setReadyButtonPointed(u8 pointed) {
    if (m_readyButtonPointed != pointed) {
        if (m_readyState == 2) {
            m_objs[Obj_ReadyButton]->changeAnimN(pointed ? 2 : 1, 0x11, true, false);
        }
        m_readyButtonPointed = pointed;
    }
}

void muSelCharTask::setReadyButtonDecided() {
    m_objs[Obj_ReadyButton]->changeAnimN(3, 0x11, true, false);
}

// The motions of the rule button of the Home-Run Contest: the button can be touched, it cannot.
static const u8 sHomerunMotions[2][2] = { { 0, 1 }, { 4, 5 } };

void muSelCharTask::appearHomerunRule() {
    int rule = m_homerunRule;
    int disabled = 0;
    int type = getSelCharType();
    int group;
    if (isSelCharTypeIn(type, 0, 4)) group = 0;
    else if (isSelCharTypeIn(type, 4, 12)) group = 1;
    else {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (inGroup) group = 2;
    }
    if (group == 2 && !isWifiGameMaster()) disabled = 1;
    int motion;
    if (rule == 0) motion = sHomerunMotions[disabled][0];
    else motion = sHomerunMotions[disabled][1];
    m_objs[Obj_HomerunRule]->changeAnimN(motion, 0x10, false, false);
    MuObject* object = m_objs[Obj_HomerunRule];
    object->changeAnimN(2, 1, true, false);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
}

void muSelCharTask::clickHomerunRule() {
    m_objs[Obj_HomerunRule]->changeAnimN(3, 1, true, false);
}

void muSelCharTask::dispHomerunRule(int rule) {
    int mode = 0;
    int selCharType = getSelCharType();
    int group;
    if (isSelCharTypeIn(selCharType, 0, 4)) {
        group = 0;
    } else if (isSelCharTypeIn(selCharType, 4, 12)) {
        group = 1;
    } else {
        bool inGroup = isSelCharTypeIn(selCharType, 12, 16);
        group = 3;
        if (inGroup) {
            group = 2;
        }
    }
    if (group == 2 && !isWifiGameMaster()) {
        mode = 1;
    }
    m_objs[Obj_HomerunRule]->changeAnimN(rule == 0 ? sHomerunMotions[mode][0] : sHomerunMotions[mode][1], 0x10, false, false);
}

// The lines of the text of the kinds of the Multi-Man Brawl.
static const int sKumiteMsgs[] = { 9, 10, 11, 12, 13, 14 };

// The rule button of the Multi-Man Brawl and the name of its kind. It cannot be touched on a Wi-Fi machine that does not
// choose the rules.
#pragma push
#pragma opt_dead_assignments off
void muSelCharTask::appearKumiteRule() {
    int type = m_kumiteType;
    int motion = 0;
    m_highScoreMsg->printIndex(1, sKumiteMsgs[type], NULL);
    if (getSelCharTypeGroup(getSelCharType()) == 2 && !isWifiGameMaster()) {
        motion = 4;
    }
    m_objs[Obj_KumiteRule]->changeAnimN(motion, 0x10, false, false);
    MuObject* object = m_objs[Obj_KumiteRule];
    object->changeAnimN(2, 1, true, false);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
}
#pragma pop

void muSelCharTask::clickKumiteRule() {
    m_objs[Obj_KumiteRule]->changeAnimN(3, 1, true, false);
}

void muSelCharTask::dispKumiteRule(int type) {
    int motion = 0;
    m_highScoreMsg->printIndex(1, sKumiteMsgs[type], NULL);
    int selCharType = getSelCharType();
    int group;
    if (isSelCharTypeIn(selCharType, 0, 4)) {
        group = 0;
    } else if (isSelCharTypeIn(selCharType, 4, 12)) {
        group = 1;
    } else {
        bool inGroup = isSelCharTypeIn(selCharType, 12, 16);
        group = 3;
        if (inGroup) {
            group = 2;
        }
    }
    if (group == 2 && !isWifiGameMaster()) {
        motion = 4;
    }
    m_objs[Obj_KumiteRule]->changeAnimN(motion, 0x10, false, false);
}

// The animations of the numbers 1 to 5: the number as it is, the number that cannot be touched.
static MuAnimIdxData sLevelAnims[5][2] = {
    { { 1.0f, 5.0f, 0, 0, 3 }, { 5.0f, 5.0f, 0, 0, 3 } },
    { { 6.0f, 10.0f, 0, 0, 3 }, { 10.0f, 10.0f, 0, 0, 3 } },
    { { 11.0f, 15.0f, 0, 0, 3 }, { 15.0f, 15.0f, 0, 0, 3 } },
    { { 16.0f, 20.0f, 0, 0, 3 }, { 20.0f, 20.0f, 0, 0, 3 } },
    { { 21.0f, 25.0f, 0, 0, 3 }, { 25.0f, 25.0f, 0, 0, 3 } },
};

// The level of the computers: the arrows only when there is more than one level.
void muSelCharTask::initDiffObj() {
    nw4r::g3d::ScnMdlExpand* expand = m_diffExpand;
    if (m_maxDiff > 1) {
        expand->PushBack(m_objs[Obj_DiffUp]->m_sceneModel, "pos00");
        expand->PushBack(m_objs[Obj_DiffDown]->m_sceneModel, "pos01");
    }
    m_objs[Obj_DiffLevel]->setFrameVisible(m_maxDiff);
    if (getSelCharType() == 7) {
        m_objs[Obj_DiffLevel]->setFrameTex(1.0f);
    }
}

void muSelCharTask::setVisibleDiff(bool visible) {
    m_scnGroup->Remove(m_diffExpand);
    if (visible) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_diffExpand);
    }
}

void muSelCharTask::dispDiffLevel(int level, bool enabled) {
    sLevelAnims[level][!enabled].m_flags = 1;
    m_objs[Obj_DiffLevel]->setAnimIdx(&sLevelAnims[level][!enabled], false);
}


void muSelCharTask::initStockObj() {
    nw4r::g3d::ScnMdlExpand* expand = m_stockExpand;
    expand->PushBack(m_objs[Obj_StockUp]->m_sceneModel, "pos00");
    expand->PushBack(m_objs[Obj_StockDown]->m_sceneModel, "pos01");
}

void muSelCharTask::setVisibleStock(bool visible) {
    m_scnGroup->Remove(m_stockExpand);
    if (visible) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_stockExpand);
    }
}

void muSelCharTask::dispNumStock(int count, bool enabled) {
    int index;
    nw4r::g3d::ScnMdlExpand* expand = m_stockExpand;
    sLevelAnims[count - 1][!enabled].m_flags = 3;
    m_objs[167]->setAnimIdx(&sLevelAnims[count - 1][!enabled], false);
    for (index = 0; index < 5; index++) {
        expand->Remove(m_objs[168 + index]->m_sceneModel);
    }
    char node[8];
    for (index = 0; index < count; index++) {
        sprintf(node, "pos%02d", index + 2);
        expand->PushBack(m_objs[168 + index]->m_sceneModel, node);
    }
}

// MATCH-ONLY: a named text, so that it comes before the name of the material as in the original data.
static char sStockTexFormat[] = "InfStc.%03d";

// The pictures of the stocks of the character (none for the random character and for no character).
void muSelCharTask::setStockCharKind(int charKind, int color) {
    float frame;
    int i;
    if (charKind == 0x28 || charKind == 0x29) {
        frame = 1.0f;
    } else {
        for (i = 0; i < 5; i++) {
            char texName[16];
            float texNo =
                muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1;
            sprintf(texName, sStockTexFormat, color + (int)texNo);
            // MATCH-ONLY: references to the converted values change only the order in which the registers are given out.
            nw4r::g3d::ResFile* const& texResFile = static_cast<nw4r::g3d::ResFile*>(m_texResFile);
            const char* const& matName = static_cast<const char*>("dammyMat");
            m_objs[168 + i]->changeMaterialTex(matName, texName, texResFile);
        }
        frame = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        m_objs[168 + i]->setFrameVisible(frame);
    }
}

void muSelCharTask::setHighScoreStyle(int style) {
    MuObject* object;
    nw4r::g3d::ScnMdlExpand* expand = m_highScoreExpand;
    object = m_objs[176];
    m_scnGroup->Remove(expand);
    if (style != 0) {
        float frame = (float)style - 1.0f;
        object->setFrameVisible(frame);
        object->setFrameNode(frame);
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, expand);
    }
}

int muSelCharTask::strcatHighScoreUnit(char* text, int capacity, int kind) {
    int message = -1;
    switch (kind) {
    case 2:
        if (g_GameGlobal->getLanguage() == 1) message = 26;
        else message = 25;
        break;
    case 3: message = 27; break;
    case 5: message = 28; break;
    case 6: message = 29; break;
    case 4: message = 30; break;
    }
    int length = strlen(text);
    if (message >= 0) {
        int size;
        const char* unit = m_highScoreMsg->getMsgData(message, &size);
        memcpy(text + length, unit, size);
        length += size;
        text[length] = 0;
        length++;
    }
    return length;
}

// TODO: clean up, give variables real names
namespace jj_FEDC {


extern "C" {
unsigned int getCharHighScore__13muSelCharTaskFiiPiPi(void*, int, int, int, int);
unsigned int strcatHighScoreUnit__13muSelCharTaskFPcii(void*, char*, unsigned int, int);
void printData__5MuMsgFUlPCvi(void*, unsigned long, char*, unsigned long);


void dispHighScore__13muSelCharTaskFiii(
    void* self, int index, unsigned int score, int type
) {
    char buf[64];
    int len = 0;
    int i;
    int a = 0, b = 0, c = 0, d = 0;

    if (index == 3 && type == 1) {
        for (i = 0; i < 35; i++) {
            unsigned int v = getCharHighScore__13muSelCharTaskFiiPiPi(
                self, i, *(int*)((char*)self + 0x5e0), 0, 0
            );
            unsigned int h, m, s, f;

            if (v < 21600000U) {
                h = v / 216000;
                v %= 216000;
                m = v / 3600;
                v %= 3600;
                s = v / 60;
                v %= 60;
                f = v * 100 / 60;
            } else {
                h = 99;
                m = 59;
                s = 59;
                f = 99;
            }

            a += h;
            b += m;
            c += s;
            d += f;
        }

        c += d / 100;
        d %= 100;
        b += c / 60;
        c %= 60;
        a += b / 60;
        b %= 60;

        if (a >= 100) {
            a = 99;
            b = 59;
            c = 59;
            d = 99;
        }

        if (a > 0)
            len = sprintf(buf, "%2d:", a);

        if (a > 0)
            len += sprintf(buf + len, "%02d:", b);
        else
            len += sprintf(buf + len, "%2d:", b);

        sprintf(buf + len, "%02d %02d", c, d);
    } else {
        switch (type) {
        case 1: {
            int m, s, f, h;
            if (score < 21600000U) {
                unsigned int v = score;
                h = v / 216000;
                v %= 216000;
                m = v / 3600;
                v %= 3600;
                s = v / 60;
                v %= 60;
                f = v * 100 / 60;
            } else {
                h = 99;
                m = 59;
                s = 59;
                f = 99;
            }

            if (h > 0)
                len = sprintf(buf, "%2d:", h);

            if (h > 0)
                len += sprintf(buf + len, "%02d:", m);
            else
                len += sprintf(buf + len, "%2d:", m);

            sprintf(buf + len, "%02d %02d", s, f);
            break;
        }

        case 2: {
            float v = (float)score / 10.0f;
            if (v > 999999.9f)
                v = 999999.9f;
            sprintf(buf, "%.1f", v);
            break;
        }

        case 4:
            if (score > 999)
                score = 999;
            sprintf(buf, "%d", score);
            break;

        default:
            if (score > 999999999U)
                score = 999999999U;
            sprintf(buf, "%d", score);
            break;
        }
    }

    printData__5MuMsgFUlPCvi(
        *(void**)((char*)self + 0x5c4),
        index,
        buf,
        strcatHighScoreUnit__13muSelCharTaskFPcii(self, buf, 64, type)
    );
}
}
}

// Clears the five lines of the high score.
void muSelCharTask::eraseAllHighScore() {
    for (int i = 0; i < 5; i++) {
        m_highScoreMsg->printf(i + 2, "");
    }
}

void muSelCharTask::eraseHighScore(u32 msgIndex) {
    m_highScoreMsg->printf(msgIndex, "");
}

void muSelCharTask::dispHighScoreDiffLevel(int level) {
    MuObject* obj = m_objs[177];
    nw4r::g3d::ScnMdlExpand* expand;
    const char* node;
    if (getSelCharType() == 7) {
        expand = m_highScoreExpand;
        node = "pos04";
    } else {
        expand = m_diffExpand;
        node = "pos02";
    }
    expand->Remove(obj->m_sceneModel);
    if (level >= 0) {
        obj->setFrameVisible(level + 1);
        expand->PushBack(obj->m_sceneModel, node);
    }
}

// The models of the two characters of a pair high score.
static const int sPairCharObj[] = { 178, 179 };

// Puts the picture of one of the two characters of a pair on the high score.
void muSelCharTask::dispHighScorePairChar(int pairIdx, int charKind, int color) {
    nw4r::g3d::ScnMdlExpand* expand = m_highScoreExpand;
    MuObject* object = m_objs[sPairCharObj[pairIdx]];
    expand->Remove(object->m_sceneModel);
    int selchKind = exchangeMuCharKindToMuSelchkind__6muMenuFiii(charKind);
    char texName[16];
    float texNo =
        muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(selchKind)) * 10 + 1;
    sprintf(texName, sStockTexFormat, color + (int)texNo);
    nw4r::g3d::ResFile* texResFile = m_texResFile;
    MuObject* charObject = m_objs[sPairCharObj[pairIdx]];
    // MATCH-ONLY: changeMaterialTex with the name of the material, written out for the order of the registers.
    nw4r::g3d::ResMat mat = charObject->m_resMdl.GetResMat("dammyMat");
    charObject->changeMaterialTex(mat.ptr()->m_id, texName, texResFile);
    object->setFrameVisible(0.0f);
    char node[8];
    sprintf(node, "pos%02d", pairIdx);
    expand->PushBack(object->m_sceneModel, node);
}

// Takes the picture of one of the two characters of a pair off the high score.
void muSelCharTask::eraseHighScorePairChar(int pairIdx) {
    m_highScoreExpand->Remove(m_objs[sPairCharObj[pairIdx]]->m_sceneModel);
}

// TODO: clean up, give variables real names
namespace jj_105D8 {
extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__22muSelcharPanelCtrlTaskFP8MuObjectPv(void*, void*, void*);
void* __ct__10muRuleTaskFPQ34nw4r3g3d8ScnGroupP9gfArchiveP15muPanelCtrlTaskii(void*, void*, void*, void*, unsigned int, int);
void changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
void setRuleNumToGlobal__13muSelCharTaskFv(void*);
void setCtrlFlg__10muRuleTaskFUc(void*, unsigned char);
void* getHand__13muSelCharTaskFi(void*, int);
void* getCoin__13muSelCharTaskFi(void*, int);
void setBanVisible__13muSelCharHandFb(void*, int);
void setBanVisible__13muSelCharCoinFb(void*, int);
}

struct Resource {
    char pad[0x10];
    void* data;
};

struct Manager {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void call(void*, void*);

    char pad[0xe0];
    void* data;
};

struct gfTask_base {
    char pad[0x3c];
};

class gfTask : public gfTask_base {
public:
    virtual void slot0();
    virtual void processBegin();
    virtual void slot2();
    virtual void processUpdate();
    virtual void processPreMapCorrection();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void processCollision();
    virtual void processCatch();
    virtual void processHit();
    virtual void processCamera();
    virtual void processFixCamera();
    virtual void processEffect();
    virtual void processGameProc();
    virtual void processEnd();
    virtual void renderPre();
    virtual void renderOpa();
    virtual void renderXlu();
    virtual void processDebug();
    virtual void renderDebug();
    virtual void init();
};

struct Self {
    char pad0[0x6c];
    Manager* manager;
    char pad1[0x358];
    Resource* resource;
    char pad2[0x258];
    void* other;
    gfTask* first;
    gfTask* second;
    int state;
    unsigned char flag;
    char pad3[0x13];
    int count;
};

extern "C" void changeToRule__13muSelCharTaskFi(Self* self, int index) {
    Manager* c;
    void* b;
    gfTask* a;
    Resource* res;
    gfTask* first;
    gfTask* second;
    int i;
    unsigned int value;

    res = self->resource;
    self->manager->call(self->manager->data, res->data);
    changeAnimN__8MuObjectFiUlbb(res, 0, 0x11, 1, 0);

    first = (gfTask*)__nw__FUlQ25Heaps8HeapType(0x54, 0x2a);
    if (first)
        first = (gfTask*)__ct__22muSelcharPanelCtrlTaskFP8MuObjectPv(first, res, 0);
    first->init();
    self->first = first;
    setRuleNumToGlobal__13muSelCharTaskFv(self);

    static const unsigned char sModes[] = { 0, 3, 5, 6, 2, 1 };
    value = sModes[index];
    a = self->first;
    b = self->other;
    c = self->manager;

    second = (gfTask*)__nw__FUlQ25Heaps8HeapType(0x29c, 0x2a);
    if (second)
        second = (gfTask*)__ct__10muRuleTaskFPQ34nw4r3g3d8ScnGroupP9gfArchiveP15muPanelCtrlTaskii(second, c, b, a, value, 0x6a);
    second->init();
    self->second = second;
    self->state = 1;
    setCtrlFlg__10muRuleTaskFUc(second, (unsigned char)(-(self->flag != 0)));

    for (i = 0; i < self->count; i++) {
        setBanVisible__13muSelCharHandFb(getHand__13muSelCharTaskFi(self, i), 1);
        setBanVisible__13muSelCharCoinFb(getCoin__13muSelCharTaskFi(self, i), 1);
    }
}
}

// Takes over the kind of the handicap of the rules and shows or hides the handicaps of the areas.
// MATCH-ONLY: a helper, with "visible" in the caller, so that the new kind is given its register after the counter of the areas.
static inline void updateHandi(muSelCharTask* task, bool& visible) {
    int oldHandi = task->m_handiMode;
    int handi;
    // MATCH-ONLY: both names are set in one expression; the one that is stored at the end stays a variable of its own.
    int newHandi = handi = task->getGlobalHandiType();
    if (newHandi != oldHandi) {
        visible = newHandi == 2;
        task->setVisibleAllPlayersHandi(visible);
        task->m_handiMode = handi;
    }
}

// Waits for the rules screen that opened over the select screen, takes its rules and closes it.
void muSelCharTask::mainRule() {
    switch (m_ruleTaskState) {
    case 0:
        break;
    case 1:
        if (m_ruleTask->m_end) {
            m_objs[163]->changeAnimN(1, 0x11, true, false);
            m_ruleTaskState = 2;
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            for (int i = 0; i < m_numPlayerAreas; i++) {
                getHand(i)->setBanVisible(false);
                getCoin(i)->setBanVisible(false);
            }
            getDefaultRuleFromGlobal();
            dispRule();
            if (!m_unk5D0 && !unk5D1) {
                int mode = m_ruleTask->m_mode;
                if (mode != 3 && mode != 4 && mode != 5) {
                    bool visible;
                    updateHandi(this, visible);
                }
            }
            if (getSelCharTypeGroup(getSelCharType()) == 2 && getRuleDispType() == 0) {
                sendWifiGameRule(false, true);
            }
            if (getSelCharTypeData(getSelCharType())->m_msgNo == 0xFFFFFFFF) {
                ruleCall();
            }
        }
        break;
    case 2:
        if (m_ruleTask->isProcessEnd()) {
            m_ruleTask->exit();
            m_ruleTask = nullptr;
            m_panelCtrl->exit();
            m_panelCtrl = nullptr;
            m_scnGroup->Remove(m_objs[163]->m_sceneModel);
            m_ruleTaskState = 0;
        }
        break;
    }
}

// Lets the rules screen take the controls (or not).
void muSelCharTask::setRuleControlEnable(u8 enable) {
    m_ruleControlEnable = enable;
    if (m_ruleTask) {
        m_ruleTask->setCtrlFlg(enable ? 0xFF : 0);
    }
}

void muSelCharTask::setVisibleAllPlayersHandi(bool visible) {
    int i;
    for (i = 0; i < m_numPlayerAreas; i++) {
        m_selCharPlayerAreas[i]->setHandiVisible(visible);
    }
    if (!visible) {
        int arg;
        // MATCH-ONLY: an array of one, so that the address is given its register before the counter.
        int* modeArgs[1];
        modeArgs[0] = &arg;
        for (i = 0; i < m_numPlayerAreas; i++) {
            // HYPOTHESIS: mode 5 is the one that opens the handicap list.
            if (getHand(i)->getMode(modeArgs[0]) == 5) {
                getHand(i)->setMode(0, 0);
                m_selCharPlayerAreas[arg]->closeHandiList();
            }
        }
    }
}

void muSelCharTask::dispWifiPrompt(u32 message) {
    MuObject* obj = m_objs[187];
    m_highScoreMsg->printIndex(7, message, NULL);
    m_scnGroup->Remove(obj->m_sceneModel);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    obj->setFrameNode(0.0f);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    g_sndSystem->playSE((SndID)0x1EF3, -1, 0, 0, -1);
}

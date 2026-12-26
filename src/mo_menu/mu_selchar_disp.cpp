// The second half of muSelCharTask: the models of the character select screen, what they show, and what a point is on.
// HYPOTHESIS: the name of the file. That it is a file of its own is known: its constants (0.0, 1.0, the conversions of
// integers to floats) are stored a second time after the ones of mu_selchar.cpp.
#define MU_SELCHAR_UNIT_DECLS
#include <gf/gf_archive.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <gm/gm_set_rule.h>
#include <memory.h>
#include <mt/mt_vector.h>
#include <mu/menu.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <mu/mu_rule.h>
#include <mu/selchar/mu_selchar.h>
#include <mu/selchar/mu_selchar_coin.h>
#include <mu/selchar/mu_selchar_hand.h>
#include <mu/selchar/mu_selchar_panel_ctrl.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// The menu helpers take three integers; this unit passes only the first one (see TIPS.md).
extern "C" int exchangeMuSelchkindToMuCharKind__6muMenuFiii(int selchKind);
extern "C" int exchangeMuCharKindToMuSelchkind__6muMenuFiii(int charKind);
extern "C" int isCharUsable__6muMenuFiii(int charKind);
extern "C" int isCharRefered__6muMenuFiii(int charKind);
extern "C" void setCharRefered__6muMenuFiii(int charKind);
extern "C" void fn_800D846C(muWifiInterfaceTask* wifi, int isTeam);
extern "C" int fn_800C9F14(muWifiInterfaceTask* self, int index);
extern "C" int getTeamColor__19muWifiInterfaceTaskFi(muWifiInterfaceTask* self, int index);
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);

// The kind of the select screen (versus, a solo mode ...), from the global select data.
inline int muSelCharTask::getSelCharType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

inline int muSelCharHand::getMode(int* arg) {
    if (arg) {
        *arg = m_modeArg;
    }
    return m_mode;
}

// A model for createObjResFile: its name, the range of m_objs that it fills and the draw priority.
struct muSelCharModelInfo {
    const char* m_name;
    u8 m_begin;
    u8 m_end;
    u8 m_drawPriority;
};

// Models with nodes to put other models on: the objects from m_objBegin on get the expands from m_begin to m_end.
struct muSelCharExpandInfo {
    u8 m_objBegin;
    u8 m_begin;
    u8 m_end;
    u8 m_capacity;
};

// An object that a point can be on, and when it can be used.
struct muSelCharCollInfo {
    enum Condition {
        Cond_Always = 0,
        Cond_RuleFixed = 1,     // the rule has no arrow
        Cond_RuleArrow = 2,
        Cond_Team = 3,
        Cond_WifiGuest = 4,
        Cond_RandomStage = 5,
        Cond_DiffLevel = 6,
        Cond_DiffArrow = 7,
        Cond_Stock = 8,
        Cond_Homerun = 9,
        Cond_Kumite = 10,
    };
    u8 m_kind;
    u8 m_obj;
    u8 m_nodeNo;    // the pair of nodes colL%d, colR%d (0: colL, colR); for the levels, the level
    u8 m_condition;
};

// Whether the player of the machine chooses nothing of the rules of a Wi-Fi battle.
inline bool isWifiGuest(muSelCharTask* task) {
    if (muSelCharTask::isSelCharTypeOnline(muSelCharTask::getSelCharType())) {
        if ((muSelCharTask::getSelCharType() == 12 && !task->isWifiGameMaster()) ||
            muSelCharTask::getSelCharType() == 16 || muSelCharTask::getSelCharType() == 17) {
            return true;
        }
    }
    return false;
}

inline bool isRandomStageShown(muSelCharTask* task) {
    if (muSelCharTask::isSelCharTypeOnline(muSelCharTask::getSelCharType())) {
        if ((muSelCharTask::getSelCharType() == 12 && !task->isWifiGameMaster()) ||
            muSelCharTask::getSelCharType() == 16 || muSelCharTask::getSelCharType() == 17) {
            return g_GameGlobal->checkHideMenuRandomStageSW();
        }
    }
    return false;
}

// The kinds of the select screen with a level of the computers.
inline bool isDiffLevelType(int type) {
    bool result;
    if (type == 4 || type == 5 || type == 6 || type == 7 || type == 15) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

inline bool isHomerunType(int type) {
    bool result;
    if (type == 8 || type == 14) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

inline bool isKumiteType(int type) {
    bool result;
    if (type == 9 || type == 13) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

// The models that all kinds of the select screen have; the pictures of the characters come in nine sizes.
void muSelCharTask::createCommonModel(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* faceResFile) {
    static const muSelCharModelInfo sModels[] = {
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
    muSelCharModelInfo faceModel = { NULL, 12, 62, 23 };
    static const muSelCharExpandInfo sExpands[] = {
        { 1, 0, 0, 1 },
        { 11, 1, 1, 200 },
        { 12, 2, 52, 4 },
    };
    static const u8 sAnims[] = { 0, 2, 4, 0 };
    createObjResFile(sModels, 16, resFile, NULL, false);
    faceModel.m_name = sFaceNames[getFaceSize()];
    createObjResFile(&faceModel, 1, resFile, faceResFile, true);
    const muSelCharExpandInfo* info;
    MEMAllocator* allocator;
    int num;
    int j;
    int i;
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    info = sExpands;
    for (i = 0; i < 3; i++, info++) {
        num = info->m_end - info->m_begin;
        if (num <= 0) {
            num = 1;
        }
        for (j = 0; j < num; j++) {
            m_expands[info->m_begin + j] =
                nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, info->m_capacity, m_objs[info->m_objBegin + j]->m_sceneModel);
        }
    }
    m_objs[1]->changeAnimN(sAnims[getSelCharTypeGroup(getSelCharType())], 0x18, false, false);
    m_objs[2]->changeAnimN(1, 1, false, false);
}

// The models of the solo modes.
void muSelCharTask::createSingleModel(nw4r::g3d::ResFile* resFile) {
    static const muSelCharModelInfo sModels[] = {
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
    static const muSelCharExpandInfo sExpands[] = {
        { 164, 53, 53, 3 },
        { 167, 54, 54, 7 },
        { 176, 55, 55, 5 },
    };
    createObjResFile(sModels, 14, resFile, NULL, false);
    const muSelCharExpandInfo* info;
    MEMAllocator* allocator;
    int num;
    int j;
    int i;
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    info = sExpands;
    for (i = 0; i < 3; i++, info++) {
        num = info->m_end - info->m_begin;
        if (num <= 0) {
            num = 1;
        }
        for (j = 0; j < num; j++) {
            m_allExpands[info->m_begin + j] =
                nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, info->m_capacity, m_objs[info->m_objBegin + j]->m_sceneModel);
        }
    }
}

// The models of the Wi-Fi modes.
void muSelCharTask::createWifiModel(nw4r::g3d::ResFile* resFile) {
    static const muSelCharModelInfo sModels[] = {
        { "MenSelchrTitleW_TopN", 183, 183, 5 },
        { "MenSelchrState0003_TopN", 184, 184, 79 },
        { "MenSelchrState0005_TopN", 185, 185, 10 },
        { "MenSelchrState0006_TopN", 186, 186, 10 },
        { "MenSelchrState0007_TopN", 187, 187, 103 },
    };
    createObjResFile(sModels, 5, resFile, NULL, false);
}

// Creates the objects of a list of models and stops them on the first frame.
void muSelCharTask::createObjResFile(const void* models, int count, nw4r::g3d::ResFile* resFile,
                                     nw4r::g3d::ResFile* textureFile, bool varyPriority) {
    int num;
    int i = 0;
    int j;
    const muSelCharModelInfo* info = static_cast<const muSelCharModelInfo*>(models);
    MuObject* object;
    const char* name;
    char animName[64];
    while (i < count) {
        num = 1;
        if (info->m_begin < info->m_end) {
            num = info->m_end - info->m_begin;
        }
        j = 0;
        while (j < num) {
            object = MuObject::create(resFile, info->m_name, varyPriority ? info->m_drawPriority + j : info->m_drawPriority,
                                      textureFile, Heaps::MenuInstance);
            name = info->m_name;
            m_objs[info->m_begin + j] = object;
            strcpy(animName, name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
            ++j;
        }
        ++i;
        ++info;
    }
}

// The objects whose world matrices are waited for before a point is compared with them.
static const u8 sCalcWorldObjs[] = { 162, 2, 4, 5, 6, 164, 165, 166, 167, 174, 175, 181, 182, 185, 186 };

inline int getCalcWorldObj(int index) {
    if (index >= 0 && index < 15) {
        return sCalcWorldObjs[index];
    }
    return muSelCharTask::Obj_Num;
}

// Whether the world matrices of an object were computed (2: they are not waited for).
inline int getCalcWorldState(muSelCharTask* task, int obj) {
    int i;
    for (i = 0; i < 15; i++) {
        if (getCalcWorldObj(i) == obj) {
            break;
        }
    }
    if (i == 15) {
        return 2;
    }
    return task->m_calcWorldCBs[i].m_calcWorldDone != 0;
}

// Puts the callback that notes when the world matrices are computed in front of the callback of each listed model.
void muSelCharTask::bindCalcWorldFlag() {
    nw4r::g3d::ScnMdl* model;
    for (int index = 0; index < 15; ++index) {
        MuObject* object = m_objs[getCalcWorldObj(index)];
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
    static const int sFaceNums[] = { 10, 12, 18, 21, 24, 32, 36, 40, 50 };
    const int* tbl = sFaceNums;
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

// Shows the title of a normal or of a team battle.
void muSelCharTask::setMeleeKind(bool isTeam) {
    bool isTeamChanged = false;
    int obj;
    float frame;
    m_scnGroup->Remove(m_objs[Obj_Title]->m_sceneModel);
    if (m_objs[180] != NULL) {
        m_scnGroup->Remove(m_objs[180]->m_sceneModel);
    }
    if (m_objs[183] != NULL) {
        m_scnGroup->Remove(m_objs[183]->m_sceneModel);
    }
    int type = getSelCharType();
    if (type != 1) {
        const muSelCharTypeData* data = getSelCharTypeData(type);
        obj = data->m_flags;
        if (m_isEntried2P) {
            frame = data->m_unk3;
        } else {
            frame = data->m_unk2;
        }
        if ((data->m_unk4 >> 4) & 1) {
            if (isTeam) {
                obj = Obj_Title;
                frame = 2.0f;
            }
            isTeamChanged = true;
        }
    } else {
        obj = Obj_Title;
        if (m_queueMeleeDropRule == 0) {
            frame = 5.0f;
        } else {
            frame = 4.0f;
        }
    }
    MuObject* title = m_objs[obj];
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, title->m_sceneModel);
    title->setFrameTex(frame);
    if (obj == Obj_Title) {
        title->setFrameVisible(frame);
    }
    m_isTeamBattle = isTeam;
    if (isTeam) {
        m_teamBattleTouch = 1;
    }
    if (isTeamChanged) {
        for (int i = 0; i < m_numPlayerAreas; i++) {
            m_selCharPlayerAreas[i]->updateMeleeKind();
        }
    }
    if (getSelCharTypeGroup(getSelCharType()) == 2) {
        fn_800D846C(g_muWifiInterfaceTask, isTeam != 0);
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

// Shows the rule of the screen: the time or the stocks with its number, or a text.
void muSelCharTask::dispRule() {
    m_scnGroup->Remove(m_objs[Obj_Rule]->m_sceneModel);
    m_scnGroup->Remove(m_objs[Obj_RuleArrow]->m_sceneModel);
    m_scnGroup->Remove(m_objs[Obj_RuleUnit]->m_sceneModel);
    if (isSelCharTypeOnline(getSelCharType())) {
        m_scnGroup->Remove(m_objs[185]->m_sceneModel);
        m_scnGroup->Remove(m_objs[186]->m_sceneModel);
    }
    int dispType = getRuleDispType();
    if (dispType == 2) {
        return;
    }
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[Obj_Rule]->m_sceneModel);
    switch (dispType) {
    case 0:
    case 1: {
        if (dispType == 0) {
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[Obj_RuleArrow]->m_sceneModel);
        }
        MuObject* unit;
        int rule = unk5D4;
        dispRuleNum(rule == 1 ? m_ruleNumStock : unk5D8);
        unit = m_objs[Obj_RuleUnit];
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, unit->m_sceneModel);
        unit->setFrameTex(rule == 1 ? 2.0f : 1.0f);
        break;
    }
    case 3:
        m_objs[Obj_Rule]->setFrameNode(1.0f);
        break;
    }
    // The names of the kinds of the Multi-Man Brawl follow the ones of the rules in the constants; nothing reads them here.
    static const int sRuleMsgNo[] = { 4, 5, 6 };
    static const u32 sUnusedKumiteMsgNo[] = { 9, 10, 11, 12, 13, 14 };
    int msgNo;
    MuMsg::AlignMode align;
    switch (dispType) {
    case 0:
    case 1:
        if (getSelCharType() == 18) {
            msgNo = 8;
        } else {
            msgNo = sRuleMsgNo[unk5D4];
        }
        align = MuMsg::Align_Left;
        break;
    case 3:
        msgNo = 7;
        align = MuMsg::Align_Center;
        break;
    }
    m_highScoreMsg->setAlignMode(0, align);
    m_highScoreMsg->printIndex(0, msgNo, NULL);
    if (isWifiGuest(this)) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[185]->m_sceneModel);
    }
    if (isRandomStageShown(this)) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[186]->m_sceneModel);
    }
}

// Shows the minutes or the stocks of the rule in two digits (0: the sign for no limit).
void muSelCharTask::dispRuleNum(int num) {
    float ones;
    float tens;
    float digits;
    m_scnGroup->Remove(m_objs[Obj_RuleNumOnes]->m_sceneModel);
    m_scnGroup->Remove(m_objs[Obj_RuleNumTens]->m_sceneModel);
    if (num == 0) {
        tens = 10.0f;
        digits = 1.0f;
        ones = tens;
    } else {
        ones = num % 10;
        tens = num / 10;
        if (num >= 10) {
            digits = 1.0f;
        } else {
            digits = 0.0f;
        }
    }
    MuObject* obj = m_objs[Obj_RuleNumOnes];
    obj->setFrameTex(ones);
    obj->setFrameVisible(digits);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    obj = m_objs[Obj_RuleNumTens];
    obj->setFrameTex(tens);
    obj->setFrameVisible(digits);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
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

// One more stock or minute (after the most it starts again).
void muSelCharTask::incRuleNum() {
    int num;
    if (unk5D4 == 1) {
        num = m_ruleNumStock + 1;
        if (num > 99) {
            num = 1;
        }
        m_ruleNumStock = num;
        if (getSelCharTypeGroup(getSelCharType()) == 2) {
            if (isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
        }
    } else {
        int max = getRuleTimeMax();
        num = unk5D8 + 1;
        if (num > max) {
            num = getRuleTimeMin();
        }
        unk5D8 = num;
        if (getSelCharTypeGroup(getSelCharType()) == 2) {
            if (isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
        }
    }
    dispRuleNum(num);
}

// One stock or minute less (after the least it starts again from the most).
void muSelCharTask::decRuleNum() {
    int num;
    if (unk5D4 == 1) {
        num = m_ruleNumStock - 1;
        if (num < 1) {
            num = 99;
        }
        m_ruleNumStock = num;
        if (getSelCharTypeGroup(getSelCharType()) == 2) {
            if (isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
        }
    } else {
        int min = getRuleTimeMin();
        num = unk5D8 - 1;
        if (num < min) {
            num = getRuleTimeMax();
        }
        unk5D8 = num;
        if (getSelCharTypeGroup(getSelCharType()) == 2) {
            if (isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
        }
    }
    dispRuleNum(num);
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

// Whether an unlocked character was seen before: 1 not yet, 2 yes (the values of getCharApparState).
inline int getCharReferState(int selchKind) {
    int referred = isCharRefered__6muMenuFiii(exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind));
    int state = 1;
    if (referred != 0) {
        state = 2;
    }
    return state;
}

// Puts the pictures of the characters of the screen on their places.
void muSelCharTask::dispFaceIcon() {
    int num = m_charListNum;
    MuObject* base = m_objs[11];
    base->setFrameNode(num);
    base->setFrameVisible(num);
    nw4r::g3d::ScnMdlExpand* expand = m_expands[1];
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, expand);
    float size = getFaceSize() + 1;
    for (int i = 0; i < num; i++) {
        int kind = m_charList[i];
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
        char node[8];
        m_objs[Obj_FaceBase + i]->setFrameTex(frame);
        sprintf(node, "pos%d", i + 1);
        expand->PushBack(m_expands[Expand_FaceBase + i], node);
        MuObject* shadow = m_objs[Obj_FaceShadowBase + i];
        shadow->setFrameNode(size);
        expand->PushBack(shadow->m_sceneModel, node);
        if (kind != 0x29 && getCharReferState(kind) != 2) {
            MuObject* newMark = m_objs[Obj_FaceNewBase + i];
            newMark->setFrameNode(size);
            newMark->setFrameVisible(1.0f);
            newMark->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
            expand->PushBack(newMark->m_sceneModel, node);
        }
        setFaceIconMotion(i, 1);
    }
}

// Marks a character as seen and takes the "not seen" picture off its icon.
void muSelCharTask::setReferFlag(int selchKind) {
    if (getCharReferState(selchKind) != 2) {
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
    static const muSelCharCollInfo sColls[] = {
        { 2, 2, 0, muSelCharCollInfo::Cond_Always },
        { 3, 4, 0, muSelCharCollInfo::Cond_Team },
        { 4, 5, 0, muSelCharCollInfo::Cond_RuleArrow },
        { 5, 6, 2, muSelCharCollInfo::Cond_RuleFixed },
        { 6, 6, 0, muSelCharCollInfo::Cond_RuleFixed },
        { 7, 6, 3, muSelCharCollInfo::Cond_RuleFixed },
        { 9, 164, 0, muSelCharCollInfo::Cond_DiffLevel },
        { 10, 164, 2, muSelCharCollInfo::Cond_DiffLevel },
        { 11, 164, 3, muSelCharCollInfo::Cond_DiffLevel },
        { 12, 164, 4, muSelCharCollInfo::Cond_DiffLevel },
        { 13, 164, 5, muSelCharCollInfo::Cond_DiffLevel },
        { 14, 165, 0, muSelCharCollInfo::Cond_DiffArrow },
        { 15, 166, 0, muSelCharCollInfo::Cond_DiffArrow },
        { 16, 167, 0, muSelCharCollInfo::Cond_Stock },
        { 17, 167, 2, muSelCharCollInfo::Cond_Stock },
        { 18, 167, 3, muSelCharCollInfo::Cond_Stock },
        { 19, 167, 4, muSelCharCollInfo::Cond_Stock },
        { 20, 167, 5, muSelCharCollInfo::Cond_Stock },
        { 21, 174, 0, muSelCharCollInfo::Cond_Stock },
        { 22, 175, 0, muSelCharCollInfo::Cond_Stock },
        { 23, 181, 0, muSelCharCollInfo::Cond_Homerun },
        { 24, 182, 0, muSelCharCollInfo::Cond_Kumite },
        { 25, 185, 0, muSelCharCollInfo::Cond_WifiGuest },
        { 26, 186, 0, muSelCharCollInfo::Cond_RandomStage },
    };
    Rect2D area;
    char nodeL[8];
    char nodeR[8];
    if (m_readyState == 2 && getCalcWorldState(this, Obj_ReadyButton) == 1) {
        m_objs[Obj_ReadyButton]->getRect3D(&area, "colL", "colR");
        if (area.m_left <= pos->m_x && area.m_right >= pos->m_x && area.m_down <= pos->m_y && area.m_up >= pos->m_y) {
            *rect = area;
            return 8;
        }
    }
    MuObject* object;
    const muSelCharCollInfo* info;
    int i;
    int enabled;
    int obj;
    info = sColls;
    for (i = 0; i < 24; i++, info++) {
        obj = info->m_obj;
        object = m_objs[obj];
        if (object == NULL) {
            continue;
        }
        switch (info->m_condition) {
        case muSelCharCollInfo::Cond_RuleFixed:
            if (getRuleDispType() == 0) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_RuleArrow:
            if ((getRuleDispType() == 0 || getRuleDispType() == 3) && getSelCharType() != 18) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_Team:
            enabled = canTeamBattle();
            break;
        case muSelCharCollInfo::Cond_WifiGuest:
            if (isWifiGuest(this)) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_RandomStage:
            if (isRandomStageShown(this)) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_DiffLevel: {
            int type = getSelCharType();
            if (isDiffLevelType(type) && info->m_nodeNo <= m_maxDiff) {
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
        case muSelCharCollInfo::Cond_Homerun:
            if (isHomerunType(getSelCharType())) {
                if (isSelCharTypeOnline(getSelCharType())) {
                    enabled = isWifiGameMaster();
                } else {
                    enabled = m_isEntried2P;
                }
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_Kumite:
            if (isKumiteType(getSelCharType())) {
                if (isSelCharTypeOnline(getSelCharType())) {
                    enabled = isWifiGameMaster();
                } else {
                    enabled = 1;
                }
            } else {
                enabled = 0;
            }
            break;
        case muSelCharCollInfo::Cond_DiffArrow: {
            int type = getSelCharType();
            enabled = isDiffLevelType(type);
            if (type == 15 && !isWifiGameMaster()) {
                enabled = 0;
            }
            if (m_maxDiff <= 1) {
                enabled = 0;
            }
            break;
        }
        case muSelCharCollInfo::Cond_Stock:
            enabled = getSelCharType() == 4;
            break;
        default:
            enabled = 1;
            break;
        }
        if (!enabled) {
            continue;
        }
        const char* left;
        const char* right;
        int nodeNo = info->m_nodeNo;
        if (nodeNo > 0) {
            sprintf(nodeL, "colL%d", nodeNo);
            left = nodeL;
            sprintf(nodeR, "colR%d", nodeNo);
            right = nodeR;
        } else {
            left = "colL";
            right = "colR";
        }
        if (getCalcWorldState(this, obj) == 1) {
            object->getRect3D(&area, left, right);
            if (area.m_left <= pos->m_x && area.m_right >= pos->m_x && area.m_down <= pos->m_y && area.m_up >= pos->m_y) {
                *rect = area;
                return sColls[i].m_kind;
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
            int state = fn_800C9F14(wifi, i);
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

// The area of the coin that lies under a point (-1: none), for the hand of an area. Its own coin comes first.
int muSelCharTask::getCollCoin(Rect2D* rect, Vec2f* pos, int handAreaIdx) {
    bool hits[4];
    float distances[4];
    Rect2D rects[4];
    int areaIdx = -1;
    float min = 10000.0f;
    float distance;
    for (int i = 0; i < 4; i++) {
        hits[i] = false;
    }
    for (int i = 0; i < m_numPlayerAreas; i++) {
        muSelCharCoin* coin = getCoin(i);
        if (coin->getPlayerKind() == 0 || coin->m_hand != NULL) {
            continue;
        }
        if (coin->getPlayerKind() == 1 && handAreaIdx != coin->m_playerArea->m_areaIdx) {
            continue;
        }
        Vec2f center;
        center = coin->getPos();
        float radius = coin->getRadius();
        center.m_y += radius / 2.0f;
        Vec2f diff;
        center.sub(pos, &diff);
        distance = diff.length();
        if (distance <= radius) {
            hits[i] = true;
            distances[i] = distance;
            rects[i].m_left = center.m_x - radius;
            rects[i].m_right = center.m_x + radius;
            rects[i].m_down = center.m_y - radius;
            rects[i].m_up = center.m_y + radius;
        }
    }
    if (hits[handAreaIdx]) {
        *rect = rects[handAreaIdx];
        return handAreaIdx;
    }
    for (int i = 0; i < m_numPlayerAreas; i++) {
        if (hits[i] && distances[i] < min) {
            // BUG: the distance of the last coin is kept, not the one of this coin (distances[i] matches worse).
            min = distance;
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

// The animations of the background for the four groups of screens: still, and while it changes.
static const u8 sReadyBackMotions[] = { 0, 1, 2 };
static const u8 sBackAnims[][2] = { { 0, 1 }, { 2, 3 }, { 4, 5 }, { 4, 5 } };

void muSelCharTask::setReadyState(int state) {
    MuObject* object = m_objs[Obj_ReadyButton];
    m_scnGroup->Remove(object->m_sceneModel);
    if (state != 0) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
        object->changeAnimN(state != 1, 0x11, true, false);
    }
    u32 motion = sReadyBackMotions[state];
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
        animation = sBackAnims[group][0];
        play = motion == 1;
    } else {
        animation = sBackAnims[group][1];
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
            object->changeAnimN(sBackAnims[group][1], 0x18, true, false);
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

static const u8 sHomerunRuleAnims[][2] = { { 0, 1 }, { 4, 5 } };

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
    if (rule == 0) motion = sHomerunRuleAnims[disabled][0];
    else motion = sHomerunRuleAnims[disabled][1];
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
    m_objs[Obj_HomerunRule]->changeAnimN(rule == 0 ? sHomerunRuleAnims[mode][0] : sHomerunRuleAnims[mode][1], 0x10, false, false);
}

static const u32 sKumiteMsgNo[] = { 9, 10, 11, 12, 13, 14 };

// The rule button of the Multi-Man Brawl and the name of its kind. It cannot be touched on a Wi-Fi machine that does not
// choose the rules.
void muSelCharTask::appearKumiteRule() {
    int type = m_kumiteType;
    int motion = 0;
    m_highScoreMsg->printIndex(1, sKumiteMsgNo[type], NULL);
    if (getSelCharTypeGroup(getSelCharType()) == 2 && !isWifiGameMaster()) {
        motion = 4;
    }
    m_objs[Obj_KumiteRule]->changeAnimN(motion, 0x10, false, false);
    MuObject* object = m_objs[Obj_KumiteRule];
    object->changeAnimN(2, 1, true, false);
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
}

void muSelCharTask::clickKumiteRule() {
    m_objs[Obj_KumiteRule]->changeAnimN(3, 1, true, false);
}

void muSelCharTask::dispKumiteRule(int type) {
    int motion = 0;
    m_highScoreMsg->printIndex(1, sKumiteMsgNo[type], NULL);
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

// The animations of a number from 1 to 5: when it changes, and the last frame of that.
static MuAnimIdxData sNumberAnims[5][2] = {
    { { 1.0f, 5.0f, 0, 0, 3 }, { 5.0f, 5.0f, 0, 0, 3 } },
    { { 6.0f, 10.0f, 0, 0, 3 }, { 10.0f, 10.0f, 0, 0, 3 } },
    { { 11.0f, 15.0f, 0, 0, 3 }, { 15.0f, 15.0f, 0, 0, 3 } },
    { { 16.0f, 20.0f, 0, 0, 3 }, { 20.0f, 20.0f, 0, 0, 3 } },
    { { 21.0f, 25.0f, 0, 0, 3 }, { 25.0f, 25.0f, 0, 0, 3 } },
};

void muSelCharTask::dispDiffLevel(int level, bool enabled) {
    sNumberAnims[level][!enabled].m_flags = 1;
    m_objs[Obj_DiffLevel]->setAnimIdx(&sNumberAnims[level][!enabled], false);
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
    sNumberAnims[count - 1][!enabled].m_flags = 3;
    m_objs[167]->setAnimIdx(&sNumberAnims[count - 1][!enabled], false);
    for (index = 0; index < 5; index++) {
        expand->Remove(m_objs[168 + index]->m_sceneModel);
    }
    char node[8];
    for (index = 0; index < count; index++) {
        sprintf(node, "pos%02d", index + 2);
        expand->PushBack(m_objs[168 + index]->m_sceneModel, node);
    }
}

// Changes the texture of the material with a name.
static inline void changeTexByName(MuObject* obj, const char* matName, const char* texName, nw4r::g3d::ResFile* texFile) {
    nw4r::g3d::ResMat mat = obj->m_resMdl.GetResMat(matName);
    obj->changeMaterialTex(mat.ptr()->m_id, texName, texFile);
}

// The pictures of the stocks of the character (none for the random character and for no character).
void muSelCharTask::setStockCharKind(int charKind, int color) {
    float frame;
    int i;
    if (charKind == 0x28 || charKind == 0x29) {
        frame = 1.0f;
    } else {
        for (i = 0; i < 5; i++) {
            char texName[16];
            float texNo = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1;
            sprintf(texName, "InfStc.%03d", color + (int)texNo);
            changeTexByName(m_objs[168 + i], "dammyMat", texName, m_texResFile);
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

// Shows a high score on a line of the text: a time (kind 1), a distance (2), a number of up to three digits (4) or a number.
// On line 3 a time is the sum of the times of all characters.
void muSelCharTask::dispHighScore(int line, int score, int kind) {
    char text[64];
    int length = 0;
    int i;
    int hours = 0;
    int minutes = 0;
    int seconds = 0;
    int hundredths = 0;
    if (line == 3 && kind == 1) {
        for (i = 0; i < 35; i++) {
            u32 time = getCharHighScore(i, m_difficulty, NULL, NULL);
            u32 h, m, s, f;
            if (time < 21600000) {
                h = time / 216000;
                time %= 216000;
                m = time / 3600;
                time %= 3600;
                s = time / 60;
                time %= 60;
                f = time * 100 / 60;
            } else {
                h = 99;
                m = 59;
                s = 59;
                f = 99;
            }
            hours += h;
            minutes += m;
            seconds += s;
            hundredths += f;
        }
        seconds += hundredths / 100;
        hundredths %= 100;
        minutes += seconds / 60;
        seconds %= 60;
        hours += minutes / 60;
        minutes %= 60;
        if (hours >= 100) {
            hours = 99;
            minutes = 59;
            seconds = 59;
            hundredths = 99;
        }
        if (hours > 0) {
            length = sprintf(text, "%2d:", hours);
        }
        if (hours > 0) {
            length += sprintf(text + length, "%02d:", minutes);
        } else {
            length += sprintf(text + length, "%2d:", minutes);
        }
        sprintf(text + length, "%02d %02d", seconds, hundredths);
    } else {
        u32 value = score;
        switch (kind) {
        case 1: {
            int m, s, f, h;
            if (value < 21600000) {
                u32 time = value;
                h = time / 216000;
                time %= 216000;
                m = time / 3600;
                time %= 3600;
                s = time / 60;
                time %= 60;
                f = time * 100 / 60;
            } else {
                h = 99;
                m = 59;
                s = 59;
                f = 99;
            }
            if (h > 0) {
                length = sprintf(text, "%2d:", h);
            }
            if (h > 0) {
                length += sprintf(text + length, "%02d:", m);
            } else {
                length += sprintf(text + length, "%2d:", m);
            }
            sprintf(text + length, "%02d %02d", s, f);
            break;
        }
        case 2: {
            float distance = (float)value / 10.0f;
            if (distance > 999999.9f) {
                distance = 999999.9f;
            }
            sprintf(text, "%.1f", distance);
            break;
        }
        case 4:
            if (value > 999) {
                value = 999;
            }
            sprintf(text, "%d", value);
            break;
        default:
            if (value > 999999999) {
                value = 999999999;
            }
            sprintf(text, "%d", value);
            break;
        }
    }
    m_highScoreMsg->printData(line, text, strcatHighScoreUnit(text, 64, kind));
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

// The objects of the pictures of the two characters of a pair next to the high score.
static const int sPairCharObj[] = { 178, 179 };

// Shows the picture of one of the two characters of a pair next to the high score.
void muSelCharTask::dispHighScorePairChar(int pairIdx, int charKind, int color) {
    nw4r::g3d::ScnMdlExpand* expand = m_highScoreExpand;
    MuObject* obj = m_objs[sPairCharObj[pairIdx]];
    expand->Remove(obj->m_sceneModel);
    int selchKind = exchangeMuCharKindToMuSelchkind__6muMenuFiii(charKind);
    char texName[16];
    float texNo = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(selchKind)) * 10 + 1;
    sprintf(texName, "InfStc.%03d", color + (int)texNo);
    nw4r::g3d::ResFile* texFile = m_texResFile;
    MuObject* pic = m_objs[sPairCharObj[pairIdx]];
    nw4r::g3d::ResMat mat = pic->m_resMdl.GetResMat("dammyMat");
    pic->changeMaterialTex(mat.ptr()->m_id, texName, texFile);
    obj->setFrameVisible(0.0f);
    char node[8];
    sprintf(node, "pos%02d", pairIdx);
    expand->PushBack(obj->m_sceneModel, node);
}

// Takes the picture of one of the two characters of a pair off the high score.
void muSelCharTask::eraseHighScorePairChar(int pairIdx) {
    m_highScoreExpand->Remove(m_objs[sPairCharObj[pairIdx]]->m_sceneModel);
}

// TODO: changeToRule of muSelCharTask in C++ with the real classes (two new tasks) is 99.5%: two registers.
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

static const u8 sRuleModes[] = { 0, 3, 5, 6, 2, 1 };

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

    value = sRuleModes[index];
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

// The menu of the rules: when it closes, the screen takes the rules over.
void muSelCharTask::mainRule() {
    switch (m_ruleTaskState) {
    case 0:
        break;
    case 1:
        if (m_ruleTask->m_end) {
            m_objs[Obj_RuleBase]->changeAnimN(1, 0x11, true, false);
            m_ruleTaskState = 2;
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            for (int i = 0; i < m_numPlayerAreas; i++) {
                getHand(i)->setBanVisible(false);
                getCoin(i)->setBanVisible(false);
            }
            getDefaultRuleFromGlobal();
            dispRule();
            if (!m_unk5D0 && !unk5D1 && m_ruleTask->m_mode != 3 && m_ruleTask->m_mode != 4 && m_ruleTask->m_mode != 5) {
                int oldMode = m_handiMode;
                int handiMode = getGlobalHandiType();
                if (handiMode != oldMode) {
                    bool visible = handiMode == 2;
                    setVisibleAllPlayersHandi(visible);
                    m_handiMode = handiMode;
                }
            }
            if (getSelCharTypeGroup(getSelCharType()) == 2 && getRuleDispType() == 0) {
                sendWifiGameRule(false, true);
            }
            if (getSelCharTypeData(getSelCharType())->m_msgNo == -1) {
                ruleCall();
            }
        }
        break;
    case 2:
        if (m_ruleTask->isProcessEnd()) {
            m_ruleTask->exit();
            m_ruleTask = NULL;
            m_panelCtrl->exit();
            m_panelCtrl = NULL;
            m_scnGroup->Remove(m_objs[Obj_RuleBase]->m_sceneModel);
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
    for (int i = 0; i < m_numPlayerAreas; i++) {
        m_selCharPlayerAreas[i]->setHandiVisible(visible);
    }
    if (!visible) {
        int i;
        int arg;
        int* modeArg = &arg;
        for (i = 0; i < m_numPlayerAreas; i++) {
            // HYPOTHESIS: mode 5 is the one that opens the handicap list.
            if (getHand(i)->getMode(modeArg) == 5) {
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

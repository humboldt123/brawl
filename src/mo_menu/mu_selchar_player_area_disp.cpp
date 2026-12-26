#include <memory.h>
#include <gm/gm_global.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <types.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <mu/mu_msg.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <stdio.h>
#include <string.h>
#include <gf/gf_archive.h>
#include <if/if_wifipr_player.h>
#include <snd/snd_system.h>

// The second half of muSelCharPlayerArea: what the area shows and its buttons.
// HYPOTHESIS: the name of the file. The original has two object files: 0.0, 1.0 and the constant of the integer to float
// conversion are stored a second time from .rodata 0x5C0 on, and the functions from .text 0x141A0 on use this second set.

// The menu helpers take three integers; this caller passes only the first one (see TIPS.md).
extern "C" int findCharTeamColorNo__6muMenuFiii(int charKind, int teamColor, int first);
extern "C" int fn_800AF6F0(int stock);
extern "C" int fn_800C9F14(muWifiInterfaceTask* self, int index);
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);

// The models of the area that createObjResFile creates.
struct muSelCharAreaModelInfo {
    const char* m_name;
    u8 m_begin;         // the first object
    u8 m_end;           // the object after the last one (the same number for a single object)
    u8 m_priority;
};

// A part of the area that a hand can be on.
// HYPOTHESIS: the names of the conditions, from what getCollKind tests.
struct muSelCharAreaCollInfo {
    enum Condition {
        Cond_Always = 0,
        Cond_PlayerKind = 1,
        Cond_Base = 2,
        Cond_Handi = 3,
        Cond_Human = 4,
        Cond_CpLevel = 5,
        Cond_NameEntry = 6,
        Cond_Zelda = 7,
        Cond_Sheik = 8,
        Cond_PokeTrainer = 9,
        Cond_PokeLizardon = 10,
        Cond_PokeZenigame = 11,
        Cond_PokeFushigisou = 12,
        Cond_WifiFriend = 13,
    };

    u8 m_kind;          // what getCollKind returns
    u8 m_obj;
    u8 m_nodeNo;        // the number of the pair of nodes of the rectangle (0: nodes without a number)
    u8 m_condition;
};

// The models that every mode has, the ones of a player, and the handicap or hit point button of the rules.
// HYPOTHESIS: the meaning of the two priorities.
void muSelCharPlayerArea::createCommonModel(nw4r::g3d::ResFile* resFile, int priority, int coinPriority) {
    static const muSelCharAreaModelInfo sModels[] = {
        { "MenSelchrCbase4_TopN", 0, 0, 0 },
        { "MenSelchrCplynm4_TopN", 1, 1, 1 },
        { "MenSelchrCmark4_TopN", 2, 2, 1 },
        { "MenSelchrCfrag4_TopN", 3, 3, 2 },
        { "MenSelchrCchar4_TopN", 4, 4, 3 },
        { "MenSelchrCchareff4_TopN", 5, 5, 9 },
        { "MenSelchrCname4_TopN", 6, 6, 4 },
        { "MenSelchrCentry4_TopN", 7, 7, 4 },
        { "MenSelchrChuman4_TopN", 8, 8, 5 },
        { "MenSelchrCcplevel4_TopN", 10, 10, 4 },
        { "MenSelchrStar4_TopN", 11, 11, 6 },
        { "MenSelchrStar4Nm0_TopN", 13, 13, 6 },
        { "MenSelchrStar4Nm1_TopN", 12, 12, 6 },
        { "MenSelchrNocon_TopN", 14, 14, 10 },
    };
    static const muSelCharAreaModelInfo sListModels[] = {
        { "MenSelchrWselbase_TopN", 15, 15, 11 },
        { "MenSelchrWselname_TopN", 16, 25, 12 },
        { "MenSelchrWselentry_TopN", 25, 27, 12 },
    };
    static muSelCharAreaModelInfo sHandiModel = { NULL, 9, 9, 5 };
    createObjResFile(sModels, 14, resFile, priority);
    createObjResFile(sListModels, 3, resFile, coinPriority);
    sHandiModel.m_name = getHandiDispMode() == 2 ? "MenSelchrChp4_TopN" : "MenSelchrChandicap4_TopN";
    createObjResFile(&sHandiModel, 1, resFile, priority);
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    m_baseMdlGroup = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 15, m_objs[Obj_Backplate]->m_sceneModel);
    unk408Group = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 10, m_objs[Obj_ListBase]->m_sceneModel);
}

void muSelCharPlayerArea::createNameModel(nw4r::g3d::ResFile* resFile, int priority) {
    static const muSelCharAreaModelInfo sModels[] = {
        { "MenSelchrWbase", 27, 27, 11 },
        { "MenSelchrWhiragana", 28, 28, 12 },
        { "MenSelchrWkatakana", 29, 29, 12 },
        { "MenSelchrWalphabet", 30, 30, 12 },
        { "MenSelchrWnumber", 31, 31, 12 },
        { "MenSelchrWeurope", 32, 32, 12 },
        { "MenSelchrWcursor", 33, 33, 13 },
        { "MenSelchrWline", 34, 34, 14 },
    };
    createObjResFile(sModels, 8, resFile, priority);
}

void muSelCharPlayerArea::createSingleModel(nw4r::g3d::ResFile* resFile, int priority) {
    static const muSelCharAreaModelInfo sModels[] = {
        { "MenSelchrEntry_TopN", 35, 35, 0 },
    };
    createObjResFile(sModels, 1, resFile, priority);
}

void muSelCharPlayerArea::createWifiModel(nw4r::g3d::ResFile* resFile, int priority) {
    static const muSelCharAreaModelInfo sModels[] = {
        { "MenSelchrState0001_TopN", 37, 37, 7 },
        { "MenSelchrState0002_TopN", 38, 38, 8 },
        { "MenSelchrState0004_TopN", 39, 39, 8 },
    };
    createObjResFile(sModels, 3, resFile, priority);
    int playerNo = m_areaIdx;
    unk41C = new (Heaps::MenuInstance) IfWifiprPlayer(playerNo, 1);
    unk41C->createModel(resFile, priority);
}

void muSelCharPlayerArea::createObjResFile(const void* descriptors, int count, nw4r::g3d::ResFile* resFile, int priority) {
    int num;
    int index;
    int instance;
    const muSelCharAreaModelInfo* model = static_cast<const muSelCharAreaModelInfo*>(descriptors);
    for (index = 0; index < count; index++, model++) {
        num = 1;
        if (model->m_begin < model->m_end) {
            num = model->m_end - model->m_begin;
        }
        for (instance = 0; instance < num; instance++) {
            MuObject* object = MuObject::create(resFile, model->m_name, model->m_priority + priority, NULL, Heaps::MenuInstance);
            m_objs[model->m_begin + instance] = object;
            char animName[0x40];
            strcpy(animName, model->m_name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// The models whose world matrices are waited for.
static const u8 sCalcWorldObjs[] = { 9, 4, 8, 7, 10, 0, 38 };

static inline int getCalcWorldObj(int index) {
    if (index >= 0 && index < 7) {
        return sCalcWorldObjs[index];
    }
    return muSelCharPlayerArea::Obj_Num;
}

void muSelCharPlayerArea::bindCalcWorldFlag() {
    nw4r::g3d::ScnMdl* model;
    for (int index = 0; index < 7; ++index) {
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

void muSelCharPlayerArea::addObj(int obj) {
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[obj]->m_sceneModel);
}

void muSelCharPlayerArea::removeObj(int obj) {
    m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
}

gfPadType::PadType muSelCharPlayerArea::getControllerKind() {
    return m_controllerKind;
}

// The color of each team, as a number of an area.
static const u8 sTeamColorAnim[] = { 0, 1, 3 };

// The number of the color of the coin and of the hand (see the header).
int muSelCharPlayerArea::getColorNo(bool asKind1) {
    int kind = asKind1 ? 1 : m_playerKind;
    switch (kind) {
    case 0:
        return 6;
    case 2:
        return 5;
    }
    if (m_selCharTask->m_isTeamBattle) {
        return sTeamColorAnim[m_teamColor] + 1;
    }
    return m_areaIdx + 1;
}

// The frame of the color of an area (or of the area that a team takes its color from).
// The original has the constants of these four functions at this place of its pool, and no code: they are inlined at every
// call and the linker strips them.
float muSelCharPlayerArea::getColorFrame(int colorNo) {
    return 1.0f + colorNo;
}

// The flag of the team: the three colors, and the same with the move of the hand over it.
void muSelCharPlayerArea::setFragAnim(int anim) {
    const char* name = "MenSelchrCfrag4_TopN__0";
    static MuAnimNameData sAnims[] = {
        { 0.0f, 0.0f, 0, name, 0x10 },
        { 30.0f, 30.0f, 0, name, 0x10 },
        { 60.0f, 60.0f, 0, name, 0x10 },
        { 0.0f, 29.0f, 1, name, 0x10 },
        { 30.0f, 59.0f, 1, name, 0x10 },
        { 60.0f, 89.0f, 1, name, 0x10 },
    };
    m_objs[Obj_Frag]->setAnimName(&sAnims[anim], false);
}

// HYPOTHESIS: a stripped function that nothing calls. Only its table is left in the original (.rodata 0x6C8, the same as the
// one of colorChangePointed); the code is a guess.
void muSelCharPlayerArea::dispFragPointed(bool pointed) {
    static const u8 sPointedAnims[][2] = { { 0, 3 }, { 1, 4 }, { 2, 5 } };
    setFragAnim(sPointedAnims[m_teamColor][pointed]);
}

// The number of the first texture of a character in the pictures, plus one.
float muSelCharPlayerArea::getFaceTexNo(int charKind) {
    return muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1;
}

float muSelCharPlayerArea::getNameTexNo(int charKind) {
    if (charKind == Selch_Random) {
        return 501.0f;
    }
    return getFaceTexNo(charKind);
}

// Shows the picture of a character with the form that the area has chosen.
void muSelCharPlayerArea::dispCharPic(int charKind, int playerKind, int color, bool isTeamBattle, int teamColor, int teamSet) {
    int kind = exchangeCharKindDetail(static_cast<MuSelchkind>(charKind));
    setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
}

// Whether another area with a player on it already uses this color of this character.
static inline int isCharColorUsed(muSelCharPlayerArea* self, muSelCharTask* task, int charKind, int color) {
    muSelCharPlayerArea* other;
    for (int i = 0; i < task->m_numPlayerAreas; i++) {
        if (i == self->m_areaIdx) {
            continue;
        }
        other = task->m_selCharPlayerAreas[i];
        if (other->m_playerKind != 0 && charKind == other->m_charKind && color == other->m_charColorNo) {
            return 1;
        }
    }
    return 0;
}

// The character that is picked: the form of Zelda or Samus, or the Pokemon, that the area has chosen.
// Puts a new character on the area: the first color of it that no other area uses, its mark and its picture.
void muSelCharPlayerArea::setCharKind(MuSelchkind charKind) {
    if (charKind != 0x28 && charKind != 0x29) {
        int color;
        int teamSet;
        int teamColor;
        int playerKind;
        bool isTeamBattle;
        for (color = 0; color < getNumCharColor(charKind); color++) {
            if (!isCharColorUsed(this, m_selCharTask, charKind, color)) {
                break;
            }
        }
        isTeamBattle = m_selCharTask->m_isTeamBattle;
        if (!isTeamBattle) {
            teamSet = m_teamSet;
            teamColor = m_teamColor;
            playerKind = m_playerKind;
            int kind = exchangeCharKindDetail(m_charKind);
            setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
        }
        m_charColorNo = color;
    }
    MuSelchkind kind = exchangeCharKindDetail(charKind);
    dispMarkKind(kind);
    setCharPic(kind, m_playerKind, m_charColorNo, m_selCharTask->m_isTeamBattle, m_teamColor, m_teamSet);
    m_charKind = charKind;
}

// The mark of the character on the base of the area: the two special marks, or the number of the stock kind.
void muSelCharPlayerArea::dispMarkKind(MuSelchkind charKind) {
    float frame;
    switch (charKind) {
    case 0x28:
        frame = 0.0f;
        break;
    case 0x29:
        frame = 30.0f;
        break;
    default:
        frame = (float)(fn_800AF6F0(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) + 1);
        break;
    }
    m_objs[Obj_FranchiseIcon]->setFrameTex(frame);
}

void muSelCharPlayerArea::setControllerNo(int controller) {
    m_controllerNo = controller;
    if ((controller >= 0) & (controller < 8)) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(controller, &status);
        m_controllerKind = status.m_controllerType;
    } else {
        m_controllerKind = static_cast<gfPadType::PadType>(4);
    }
    dispControllerKind(m_playerKind, m_controllerKind, m_controllerNo);
    if (controller < 0) forceCloseList();
    if (controller >= 0) m_menuController.setControllerID(static_cast<u8>(controller));
    m_selCharHand->updateControllerNo();
}

static int readHandMode(muSelCharHand* hand, int* arg) {
    if (arg) {
        *arg = hand->m_modeArg;
    }
    return hand->m_mode;
}

// Closes a list the hand of this area still has open, then puts that hand back to moving.
void muSelCharPlayerArea::forceCloseList() {
    int modeArg;
    int* pArg = &modeArg;
    muSelCharHand* hand;
    int index;
    int closed = 0;
    for (index = 0; index < m_selCharTask->m_numPlayerAreas; ++index) {
        hand = m_selCharTask->getHand(index);
        int mode = readHandMode(hand, pArg);
        switch (mode) {
        case 5:
            if (modeArg == m_areaIdx) {
                m_chrList.close();
                closed = 1;
            }
            break;
        case 6:
            if (modeArg == m_areaIdx) {
                m_chrList.close();
                closed = 1;
            }
            break;
        case 7:
            if (modeArg == m_areaIdx) {
                m_chrList.clearDisableName();
                m_chrList.close();
                closed = 1;
            }
            break;
        case 8:
            if (modeArg == m_areaIdx) {
                m_nameEntry.close();
                closed = 1;
            }
            break;
        }
        if (closed) {
            hand->setMode(0, 0);
            break;
        }
    }
}

// Puts a texture on the material of an object that has a name.
static inline void changeTexByName(MuObject* obj, const char* matName, const char* texName, nw4r::g3d::ResFile* texFile) {
    nw4r::g3d::ResMat mat = obj->m_resMdl.GetResMat(matName);
    obj->changeMaterialTex(mat.ptr()->m_id, texName, texFile);
}

// Shows the picture and the name of a character, in the color of the player or of the team.
void muSelCharPlayerArea::setCharPic(int charKind, int playerKind, int curCostume, bool isTeamBattle, int teamColor, int teamSet) {
    static const u8 sTeamRandomColor[] = { 0, 1, 3 };
    if (charKind == Selch_SelectNone) {
        removeFromBaseMdl(Obj_CharPic);
        m_objs[Obj_CharName]->setFrameTex(0.0f);
        return;
    }
    addToBaseMdl(Obj_CharPic);
    if (isTeamBattle) {
        if (charKind == Selch_Random) {
            curCostume = sTeamRandomColor[teamColor];
        } else if (charKind == Selch_Wario && teamSet) {
            curCostume = findCharTeamColorNo__6muMenuFiii(Selch_Wario, teamColor, 6);
        } else {
            curCostume = findCharTeamColorNo__6muMenuFiii(charKind, teamColor, 0);
        }
    } else if (charKind == Selch_Random) {
        curCostume = playerKind == 2 ? 4 : m_areaIdx;
    }
    MuObject* pic = m_objs[Obj_CharPic];
    nw4r::g3d::ResFile* texFile;
    int texNo;
    if (charKind == Selch_Random) {
        texFile = &pic->m_resFile;
        texNo = 501;
    } else {
        texNo = getFaceTexNo(charKind);
        texFile = getCharPicTexResFile(charKind);
    }
    char texName[64];
    sprintf(texName, "MenSelchrFaceB.%03d", texNo + curCostume);
    changeTexByName(pic, "Card06", texName, texFile);
    changeTexByName(pic, "Card006_sdw", texName, texFile);
    float frame;
    if (charKind == Selch_Random) {
        frame = 501.0f;
    } else {
        frame = getNameTexNo(charKind);
    }
    m_objs[Obj_CharName]->setFrameTex(frame);
}

// The handicap on its button.
void muSelCharPlayerArea::dispHandi(int handi) {
    MuObject* obj = m_objs[Obj_Handicap];
    obj->setFrameTex(handi);
    obj->setFrameNode(handi);
    obj->setFrameMatCol(handi);
}

void muSelCharPlayerArea::setHandiVisible(bool visible) {
    removeFromBaseMdl(Obj_Handicap);
    if (visible) {
        addToBaseMdl(Obj_Handicap);
    }
}

// The level of the computer on its button.
void muSelCharPlayerArea::dispCpLevel(int level) {
    m_objs[Obj_ComputerLvl]->setFrameTex(1.0f + level);
}

// The number of stars of the player on the base: the digits of the number, or up to five stars.
// HYPOTHESIS: what the number counts and the parameter names.
void muSelCharPlayerArea::dispNumStar(int num, int playerKind) {
    static const int sStarObjs[] = { 11, 12, 13 };
    for (int i = 0; i < 3; i++) {
        // MATCH-ONLY: adding to zero keeps the load of the object ahead of the load of the group.
        int obj = 0;
        obj = obj + sStarObjs[i];
        m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
    }
    int digit;
    int stars;
    int count;
    if (playerKind == 1) {
        stars = 999;
        int low = num > 0 ? num : 0;
        if (low < stars) stars = low;
        if (stars > 0) {
            float frame;
            if (stars <= 5) {
                count = 1;
                frame = stars;
            } else {
                frame = 6.0f;
                int rest = stars;
                for (count = 0; count < 3 && rest > 0; count++) {
                    rest /= 10;
                }
                for (digit = count - 1; digit >= 0 && stars > 0; digit--) {
                    m_objs[sStarObjs[digit]]->setFrameTex(stars % 10);
                    stars /= 10;
                }
            }
            m_objs[11]->setFrameVisible(frame);
        } else {
            count = 0;
        }
        for (int i = 0; i < count; i++) {
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[sStarObjs[i]]->m_sceneModel);
        }
    }
}

// How the handicap of the area is shown: 0 not at all (the solo modes), 1 or 2 (the setting of the rules).
// HYPOTHESIS: the groups of the kinds of the select screen and the meaning of the values.
int muSelCharPlayerArea::getHandiDispMode() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 1) {
        return 0;
    }
    if (m_selCharTask->m_unk5D0) {
        return 2;
    }
    return m_selCharTask->m_handiMode == 2;
}

bool muSelCharPlayerArea::isTeamBattle() {
    return m_selCharTask->m_isTeamBattle;
}

// The kind of the select screen.
static inline int getSelectType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

// Whether the hand of an area can press the buttons of this area: its own, or the ones of a computer.
static inline int canPressButtons(muSelCharPlayerArea* area, int handAreaIdx) {
    int canPress = 0;
    if (area->_0 == 0) {
        if (handAreaIdx == area->m_areaIdx) {
            if (area->m_playerKind != 0) {
                canPress = 1;
            }
        } else if (area->m_playerKind == 2) {
            canPress = 1;
        }
    }
    return canPress;
}

// Whether the hand of an area can change the kind of the player of this area.
static inline int canPressPlayerKind(muSelCharPlayerArea* area, int handAreaIdx) {
    int canPress = 0;
    if (area->_0 == 0) {
        int type = g_GameGlobal->m_selCharData->m_selCharType;
        if (muSelCharTask::getSelCharTypeGroup(type) == 0) {
            if (type != 1) {
                canPress = 1;
            }
        } else if (type == 12) {
            if ((area->m_areaIdx != 0 && handAreaIdx == area->m_areaIdx) || area->m_playerKind == 2) {
                canPress = 1;
            }
        }
    }
    return canPress;
}

// Whether the world matrices of an object were computed (2: they are not waited for).
static inline int getCalcWorldState(muSelCharPlayerArea* area, int obj) {
    int i;
    for (i = 0; i < 7; i++) {
        if (getCalcWorldObj(i) == obj) {
            break;
        }
    }
    if (i == 7) {
        return 2;
    }
    return area->m_calcWorldCBs[i].m_calcWorldDone != 0;
}

// What of the area a point is on for the hand of an area (0: nothing), and its rectangle.
int muSelCharPlayerArea::getCollKind(Rect2D* rect, Vec2f* pos, int handAreaIdx) {
    static const muSelCharAreaCollInfo sColls[] = {
        { 30, 9, 0, muSelCharAreaCollInfo::Cond_Handi },
        { 32, 4, 0, muSelCharAreaCollInfo::Cond_Sheik },
        { 33, 4, 1, muSelCharAreaCollInfo::Cond_Zelda },
        { 34, 4, 2, muSelCharAreaCollInfo::Cond_PokeTrainer },
        { 35, 4, 3, muSelCharAreaCollInfo::Cond_PokeLizardon },
        { 36, 4, 4, muSelCharAreaCollInfo::Cond_PokeZenigame },
        { 37, 4, 5, muSelCharAreaCollInfo::Cond_PokeFushigisou },
        { 29, 8, 0, muSelCharAreaCollInfo::Cond_PlayerKind },
        { 28, 7, 0, muSelCharAreaCollInfo::Cond_NameEntry },
        { 31, 10, 0, muSelCharAreaCollInfo::Cond_CpLevel },
        { 27, 0, 0, muSelCharAreaCollInfo::Cond_Base },
        { 38, 38, 0, muSelCharAreaCollInfo::Cond_WifiFriend },
    };
    if (m_chrList.m_isOpen || m_nameEntry.m_isOpen) {
        return 0;
    }
    MuObject* object;
    const muSelCharAreaCollInfo* info;
    int i;
    int enabled;
    int obj;
    info = sColls;
    for (i = 0; i < 12; i++, info++) {
        obj = info->m_obj;
        object = m_objs[obj];
        if (object == NULL) {
            continue;
        }
        enabled = 1;
        switch (info->m_condition) {
        case muSelCharAreaCollInfo::Cond_Always:
            break;
        case muSelCharAreaCollInfo::Cond_PlayerKind:
            enabled = 0;
            if (canPressPlayerKind(this, handAreaIdx)) {
                if (m_controllerNo < 0) {
                    enabled = 1;
                }
                muSelCharHand* hand = m_selCharCoin->m_hand;
                if (hand == NULL) {
                    enabled = 1;
                } else {
                    int areaIdx = m_areaIdx;
                    int playerNo = hand->getPlayerNo();
                    if (playerNo == areaIdx) {
                        enabled = 1;
                    }
                }
            }
            break;
        case muSelCharAreaCollInfo::Cond_Base:
            if (getSelectType() == 17) {
                enabled = 0;
            } else {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_Handi:
            if (_0 != 0 || getHandiDispMode() == 0 || m_playerKind == 0) {
                enabled = 0;
            }
            if (m_playerKind == 1 && handAreaIdx != m_areaIdx) {
                enabled = 0;
            }
            break;
        case muSelCharAreaCollInfo::Cond_Human:
            if (_0 != 0 || m_playerKind != 1) {
                enabled = 0;
            }
            break;
        case muSelCharAreaCollInfo::Cond_NameEntry:
            if (getSelectType() == 1) {
                enabled = 0;
            }
            if (_0 != 0 || m_playerKind != 1) {
                enabled = 0;
            }
            if (handAreaIdx != m_areaIdx) {
                enabled = 0;
            }
            break;
        case muSelCharAreaCollInfo::Cond_CpLevel:
            if (_0 != 0 || m_playerKind != 2) {
                enabled = 0;
            }
            break;
        case muSelCharAreaCollInfo::Cond_Zelda:
            if (_0 != 0 || exchangeCharKindDetail(m_charKind) != Selch_Zelda) {
                enabled = 0;
            } else {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_Sheik:
            if (_0 != 0 || exchangeCharKindDetail(m_charKind) != Selch_Sheik) {
                enabled = 0;
            } else {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_PokeTrainer:
            enabled = 0;
            if (_0 == 0 && m_charKind == Selch_PokeTrainer && exchangeCharKindDetail(m_charKind) != Selch_PokeTrainer) {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_PokeLizardon:
            enabled = 0;
            if (_0 == 0 && m_charKind == Selch_PokeTrainer && exchangeCharKindDetail(m_charKind) != Selch_PokeLizardon) {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_PokeZenigame:
            enabled = 0;
            if (_0 == 0 && m_charKind == Selch_PokeTrainer && exchangeCharKindDetail(m_charKind) != Selch_PokeZenigame) {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_PokeFushigisou:
            enabled = 0;
            if (_0 == 0 && m_charKind == Selch_PokeTrainer && exchangeCharKindDetail(m_charKind) != Selch_PokeFushigisou) {
                enabled = canPressButtons(this, handAreaIdx);
            }
            break;
        case muSelCharAreaCollInfo::Cond_WifiFriend:
            enabled = 0;
            if (getSelectType() == 12 && _0 == 1 && !m_selCharTask->unk640) {
                int state = getWifiStateByWifiCond();
                if (state == 3 || state == 7 || (state == 0 && m_selCharTask->isWifiGameMaster())) {
                    enabled = 1;
                }
            }
            break;
        }
        if (!enabled) {
            continue;
        }
        char leftName[8];
        char rightName[8];
        const char* left;
        const char* right;
        int nodeNo = info->m_nodeNo;
        if (nodeNo > 0) {
            sprintf(leftName, "colL%d", nodeNo);
            left = leftName;
            sprintf(rightName, "colR%d", nodeNo);
            right = rightName;
        } else {
            left = "colL";
            right = "colR";
        }
        if (getCalcWorldState(this, obj) == 1) {
            Rect2D area;
            object->getRect3D(&area, left, right);
            if (area.m_left <= pos->m_x && area.m_right >= pos->m_x && area.m_down <= pos->m_y && area.m_up >= pos->m_y) {
                *rect = area;
                return sColls[i].m_kind;
            }
        }
    }
    return 0;
}

// Puts a player of a kind (0: none, 1: a person, 2: a computer) on the area.
void muSelCharPlayerArea::setPlayerKind(int playerKind) {
    if (playerKind != 0 && m_playerKind == 0 && !m_selCharTask->m_isTeamBattle) {
        int charKind = m_charKind;
        if (charKind != Selch_SelectNone && charKind != Selch_Random && isCharColorUsed(this, m_selCharTask, charKind, m_charColorNo)) {
            incCharColorNo();
        }
    }
    dispBaseMdlColor(playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    int anim;
    if (playerKind != 0) {
        if (m_playerKind == 0) {
            anim = 1;
        } else {
            anim = 2;
        }
    } else {
        anim = 0;
    }
    dispBaseMdlAnim(anim);
    dispPlayerNum(playerKind);
    dispMarkColor(playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispCharPic(m_charKind, playerKind, m_charColorNo, m_selCharTask->m_isTeamBattle, m_teamColor, m_teamSet);
    dispNameEntryButtonVisible(playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, m_teamColor);
    dispPlayerKindButtonStyle(playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    dispPlayerKindButtonColor(playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispControllerKind(playerKind, m_controllerKind, m_controllerNo);
    dispName(m_nameId, playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispCpLevelVisible(playerKind);
    dispNumStar(unk1D8, playerKind);
    m_playerKind = playerKind;
    m_selCharCoin->updatePlayerKind();
}

// Whether the select screen is one of the online modes.
// HYPOTHESIS: the groups of the kinds of the select screen.
static inline bool isWifiSelect() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 0 || muSelCharTask::getSelCharTypeGroup(type) == 1) {
        return false;
    }
    return true;
}

// Shows the area again after a change between a free-for-all and a team battle.
void muSelCharPlayerArea::updateMeleeKind() {
    if (m_selCharTask->m_isTeamBattle) {
        addToBaseMdl(Obj_Frag);
        setFragAnim(m_teamColor);
        MuObject* frag = m_objs[Obj_Frag];
        frag->setFrameNode(0.0f);
        frag->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
        frag->setFrameVisible(1.0f);
    } else {
        removeFromBaseMdl(Obj_Frag);
    }
    if (m_selCharTask->m_isTeamBattle && m_charKind == Selch_Wario) {
        setTeamColor(m_teamColor, m_charColorNo >= 6);
    }
    dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispCharPic(m_charKind, m_playerKind, m_charColorNo, m_selCharTask->m_isTeamBattle, m_teamColor, m_teamSet);
    dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, m_teamColor);
    if (isWifiSelect()) {
        unk41C->setWifiStatePlayerColor(m_areaIdx);
    }
    m_selCharHand->updateMeleeKind();
    m_selCharCoin->updateMeleeKind();
}

// The color of the base of the area: none, the color of the team or of the player, or the color of the computers.
void muSelCharPlayerArea::dispBaseMdlColor(int playerKind, bool isTeamBattle, int teamColor) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        if (isTeamBattle) {
            frame = getColorFrame(sTeamColorAnim[teamColor]);
        } else {
            frame = getColorFrame(m_areaIdx);
        }
        break;
    }
    m_objs[Obj_Backplate]->setFrameMatCol(frame);
}

// The animation of the base of the area for the kind of its player.
void muSelCharPlayerArea::dispBaseMdlAnim(int playerKind) {
    float frame;
    float rate;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        rate = 0.0f;
        break;
    case 1:
        frame = 0.0f;
        rate = 1.0f;
        break;
    case 2:
        frame = 15.0f;
        rate = 0.0f;
        break;
    }
    MuObject* base = m_objs[Obj_Backplate];
    base->setFrameNode(frame);
    base->m_modelAnim->m_anmObjChrRes->SetUpdateRate(rate);
    base->setFrameVisible(frame);
    base->m_modelAnim->m_anmObjVisRes->SetUpdateRate(rate);
}

// The number of the player on the base of the area: none, the number of the area or the mark of the computer.
void muSelCharPlayerArea::dispPlayerNum(int playerKind) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        frame = 1.0f + m_areaIdx;
        break;
    }
    m_objs[Obj_PlayerNum]->setFrameTex(frame);
}

// The color of the mark of the series of the character.
void muSelCharPlayerArea::dispMarkColor(int playerKind, bool isTeamBattle, int teamColor) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        if (isTeamBattle) {
            frame = getColorFrame(sTeamColorAnim[teamColor]);
        } else {
            frame = getColorFrame(m_areaIdx);
        }
        break;
    }
    m_objs[Obj_FranchiseIcon]->setFrameMatCol(frame);
}

// The button of the name is only on the area of a player.
void muSelCharPlayerArea::dispNameEntryButtonVisible(int playerKind, int unk) {
    if (playerKind == 1 && unk != 1) {
        addToBaseMdl(Obj_TagBtn);
    } else {
        removeFromBaseMdl(Obj_TagBtn);
    }
}

// The color of the button of the name: the color of the team or of the player.
void muSelCharPlayerArea::dispNameEntryButtonColor(bool isTeamBattle, int teamColor) {
    m_objs[Obj_TagBtn]->changeAnimN(isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx, 0x10, false, false);
}

// The number on the button of the player kind: none, the number of the area or the mark of the computer.
void muSelCharPlayerArea::dispPlayerKindButtonStyle(int playerKind, int selCharType) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        if (selCharType != 1) {
            frame = 1.0f + m_areaIdx;
        } else {
            frame = 0.0f;
        }
        break;
    }
    m_objs[Obj_Nameplate]->setFrameNode(frame);
}

void muSelCharPlayerArea::dispPlayerKindButtonColor(int playerKind, bool isTeamBattle, int teamColor) {
    int anim;
    switch (playerKind) {
    case 0:
        anim = 5;
        break;
    case 2:
        anim = 4;
        break;
    case 1:
        anim = isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx;
        break;
    }
    m_objs[Obj_Nameplate]->changeAnimN(anim, 0x10, false, false);
}

// The kind of the controller of the player (and its number, for a Wii Remote) on the button of the player kind.
void muSelCharPlayerArea::dispControllerKind(int playerKind, int controllerKind, int controllerNo) {
    // The frame of the button of each kind of controller.
    static const u8 sControllerKindFrame[] = { 2, 1, 3, 4, 0 };
    MuObject* obj = m_objs[Obj_Nameplate];
    int number = 0;
    if (controllerKind != 4) {
        number = controllerNo % 4;
    }
    obj->setFrameTex(number);
    float frame = sControllerKindFrame[controllerKind];
    if (playerKind == 2) {
        frame += 5.0f;
    }
    obj->setFrameVisible(frame);
}

// The button of the level of the computer is only on the area of a computer.
void muSelCharPlayerArea::dispCpLevelVisible(int playerKind) {
    if (playerKind == 2) {
        addToBaseMdl(Obj_ComputerLvl);
        m_objs[Obj_ComputerLvl]->setFrameVisible(1.0f);
    } else {
        removeFromBaseMdl(Obj_ComputerLvl);
    }
}

void muSelCharPlayerArea::addToBaseMdl(int obj) {
    m_baseMdlGroup->Remove(m_objs[obj]->m_sceneModel);
    m_baseMdlGroup->PushBack(m_objs[obj]->m_sceneModel, "pos00");
}

void muSelCharPlayerArea::removeFromBaseMdl(int obj) {
    m_baseMdlGroup->Remove(m_objs[obj]->m_sceneModel);
}

// Steps to the next team. Wario has two outfits: he changes the outfit when the teams start over.
void muSelCharPlayerArea::incTeamColor() {
    int teamColor = m_teamColor;
    int teamSet = m_teamSet;
    if (++teamColor >= 3) {
        if (m_charKind == Selch_Wario) {
            teamSet = !teamSet;
        }
        teamColor = 0;
    }
    setTeamColor(teamColor, teamSet);
}

// Steps to the previous team. Wario has two outfits: he changes the outfit when the teams start over.
void muSelCharPlayerArea::decTeamColor() {
    int teamColor = m_teamColor;
    int teamSet = m_teamSet;
    if (--teamColor < 0) {
        if (m_charKind == Selch_Wario) {
            teamSet = !teamSet;
        }
        teamColor = 2;
    }
    setTeamColor(teamColor, teamSet);
}

// Puts the area in a team: its colors, the picture of the character, the coin and the hand.
void muSelCharPlayerArea::setTeamColor(int teamColor, int teamSet) {
    if (m_selCharTask->m_isTeamBattle) {
        setFragAnim(teamColor);
        dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispCharPic(m_charKind, m_playerKind, m_charColorNo, m_selCharTask->m_isTeamBattle, teamColor, teamSet);
        dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, teamColor);
        dispName(m_nameId, m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
    }
    m_teamColor = teamColor;
    m_teamSet = teamSet;
    m_selCharCoin->updateTeamColor();
    m_selCharHand->updateTeamColor();
}

// Steps to the next color of the character that no other area already uses.
void muSelCharPlayerArea::incCharColorNo() {
    int charKind = m_charKind;
    if (charKind == Selch_SelectNone || charKind == Selch_Random) {
        return;
    }
    int teamSet;
    int teamColor;
    int playerKind;
    bool isTeamBattle;
    int color;
    int numColor = getNumCharColor(charKind);
    muSelCharTask* task = m_selCharTask;
    color = m_charColorNo;
    do {
        color++;
        if (color >= numColor) {
            color = 0;
        }
    } while (isCharColorUsed(this, task, charKind, color));
    isTeamBattle = task->m_isTeamBattle;
    if (!isTeamBattle) {
        teamSet = m_teamSet;
        teamColor = m_teamColor;
        playerKind = m_playerKind;
        int kind = exchangeCharKindDetail(m_charKind);
        setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
    }
    m_charColorNo = color;
}

// Steps to the previous color of the character that no other area already uses.
void muSelCharPlayerArea::decCharColorNo() {
    int charKind = m_charKind;
    if (charKind == Selch_SelectNone || charKind == Selch_Random) {
        return;
    }
    int teamSet;
    int teamColor;
    int playerKind;
    bool isTeamBattle;
    int color;
    int numColor = getNumCharColor(charKind);
    muSelCharTask* task = m_selCharTask;
    color = m_charColorNo;
    do {
        color--;
        if (color < 0) {
            color = numColor - 1;
        }
    } while (isCharColorUsed(this, task, charKind, color));
    isTeamBattle = task->m_isTeamBattle;
    if (!isTeamBattle) {
        teamSet = m_teamSet;
        teamColor = m_teamColor;
        playerKind = m_playerKind;
        int kind = exchangeCharKindDetail(m_charKind);
        setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
    }
    m_charColorNo = color;
}

// Lights up the picture of the character (unless it keeps its color).
void muSelCharPlayerArea::setCharPicInter(bool inter) {
    MuObject* charPic = m_objs[Obj_CharPic];
    if (!m_unk1F9) {
        charPic->changeAnimN(0, 0x10, false, false);
        float frame = inter ? 1.0f : 0.0f;
        charPic->setFrameMatCol(frame);
    }
    m_charPicInter = inter;
}

void muSelCharPlayerArea::dispCharPicEffect() {
    m_objs[Obj_CharPic]->changeAnimN(1, 0x10, true, false);
    m_objs[Obj_Unk5]->setFrameMatCol(1.0f);
    m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_unk1F9 = true;
}

// Finishes the flash of the character picture once its color animation has played out.
void muSelCharPlayerArea::charPicEffectMain() {
    MuObject* charPic = m_objs[Obj_CharPic];
    if (!m_unk1F9) {
        return;
    }
    float frame = m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->GetFrame();
    if (frame >= 20.0f) {
        charPic->changeAnimN(0, 0x10, false, false);
        float col = m_charPicInter ? 1.0f : 0.0f;
        charPic->setFrameMatCol(col);
        m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        m_unk1F9 = false;
    }
}

// The flag of the team moves while a hand is over it.
void muSelCharPlayerArea::colorChangePointed(int pointed) {
    static const u8 sPointedAnims[][2] = { { 0, 3 }, { 1, 4 }, { 2, 5 } };
    if (!m_selCharTask->m_isTeamBattle) {
        return;
    }
    int teamColor = m_teamColor;
    setFragAnim(pointed >= 0 ? sPointedAnims[teamColor][1] : sPointedAnims[teamColor][0]);
}

void muSelCharPlayerArea::nameEntryButtonPointed(int pointed) {
    MuObject* object = m_objs[Obj_TagBtn];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (pointed >= 0) {
        if (0.0f == rate) object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::playerKindButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_Nameplate];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::handiButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_Handicap];
    if (object) {
        float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
        if (hand >= 0) {
            if (0.0f == rate) {
                object->changeAnimN(1, 0x10, true, false);
            }
        } else {
            if (0.0f != rate) {
                object->changeAnimN(0, 0x10, false, false);
                object->setFrameMatCol(m_handi);
            }
        }
    }
}

void muSelCharPlayerArea::cpLevelButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_ComputerLvl];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::wifiFriendCommandButtonPointed(int hand) {
    MuObject* object = m_objs[38];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::openHandiList() {
    int kind;
    int handi;
    switch (getHandiDispMode()) {
    case 1:
        kind = MuSelctChrList::Kind_Handi;
        handi = m_handi;
        break;
    case 2:
        kind = MuSelctChrList::Kind_Hp;
        handi = m_handi;
        break;
    }
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    m_chrList.open(kind, handi, &pos);
}

static inline void copyPad(gfPadStatus& d, const gfPadStatus& s) {
    d.m_buttonsCurrentFrame = s.m_buttonsCurrentFrame;
    d.m_buttonsCurrentFrame2 = s.m_buttonsCurrentFrame2;
    d.m_buttonsHeld = s.m_buttonsHeld;
    d.m_buttonsPressedThisFrame = s.m_buttonsPressedThisFrame;
    d.m_buttonsReleasedThisFrame = s.m_buttonsReleasedThisFrame;
    d.m_buttonsPressedThisFrame2 = s.m_buttonsPressedThisFrame2;
    d._0x18 = s._0x18; d._0x1c = s._0x1c; d._0x20 = s._0x20;
    d._0x24 = s._0x24; d._0x28 = s._0x28; d._0x2c = s._0x2c;
    d.m_stickX = s.m_stickX; d.m_stickY = s.m_stickY;
    d.m_subStickX = s.m_subStickX; d.m_subStickY = s.m_subStickY;
    d.m_lTriggerAnalog = s.m_lTriggerAnalog; d.m_rTriggerAnalog = s.m_rTriggerAnalog;
    d._0x36 = s._0x36; d._0x37 = s._0x37; d.m_error = s.m_error;
    d.m_controllerType = s.m_controllerType;
}

int muSelCharPlayerArea::handiListMain(const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    int handi;
    switch (m_chrList.main(&status, &handi)) {
    case 0:
    case 1:
        break;
    case 2: {
        if (getHandiDispMode() == 1) {
            int selectedHandi = handi;
            dispHandi(selectedHandi);
            m_handi = selectedHandi;
        } else {
            int selectedHandi = handi;
            m_handi = selectedHandi;
            dispHandi(selectedHandi);
        }
        closed = 1;
        break;
    }
    }
    if (closed) {
        closeHandiList();
    }
    return closed;
}

void muSelCharPlayerArea::closeHandiList() {
    m_chrList.close();
}

void muSelCharPlayerArea::openCpLevelList() {
    int level = m_cpLevel;
    MuSelctChrList* list = &m_chrList;
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    list->open(MuSelctChrList::Kind_CpLevel, level, &pos);
}

int muSelCharPlayerArea::cpLevelListMain(const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    int level;
    switch (m_chrList.main(&status, &level)) {
    case 0:
    case 1:
        break;
    case 2: {
        int selectedLevel = level;
        dispCpLevel(selectedLevel);
        m_cpLevel = selectedLevel;
        closed = 1;
        break;
    }
    }
    if (closed) {
        closeCpLevelList();
    }
    return closed;
}

void muSelCharPlayerArea::closeCpLevelList() {
    m_chrList.close();
}

// Whether the select screen is one of the online modes.
static inline bool isOnlineSelect() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    return muSelCharTask::getSelCharTypeGroup(type) == 2;
}

void muSelCharPlayerArea::setNameNo(int name) {
    dispName(name, m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    m_nameId = name;
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (wifi) {
        wchar_t text[6];
        if (name >= 0 && muSelCharTask::getSelCharTypeGroup(getSelectType()) == 2) {
            g_GameGlobal->getNameUTF16(name, text);
        } else {
            text[0] = 0;
        }
        wifi->setLocalPlayersOnamae(m_areaIdx, text, name < 0 ? 120 : static_cast<u8>(name));
    }
}

// The colors of the names: the four areas, the computers and no player.
static const GXColor sNameColors[] = {
    { 0xED, 0xCE, 0xD0, 0xFF }, { 0xD5, 0xD2, 0xF7, 0xFF }, { 0xFD, 0xFF, 0xE6, 0xFF },
    { 0xC6, 0xDB, 0xBA, 0xFF }, { 0xEE, 0xEE, 0xEE, 0xFF }, { 0xC2, 0xC2, 0xC2, 0xFF },
};

// The name of the player on the area: the name tag, the default name, or what the area is without a person.
void muSelCharPlayerArea::dispName(int name, int playerKind, bool isTeamBattle, int teamColor) {
    int colorIdx;
    char text[28];
    int msgNo = -1;
    int found = 0;
    switch (playerKind) {
    case 0:
        colorIdx = 5;
        break;
    case 2:
        colorIdx = 4;
        break;
    case 1:
        colorIdx = isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx;
        break;
    }
    GXColor color = sNameColors[colorIdx];
    unk40C->setFontColor(0, color.r, color.g, color.b, 255);
    switch (playerKind) {
    case 1:
        if (name >= 0 && g_GameGlobal->getName(name, text)) {
            found = 1;
        }
        if (!found) {
            getDefName(text);
        }
        break;
    case 2:
        msgNo = 2;
        break;
    case 0:
        msgNo = 3;
        break;
    }
    if (msgNo >= 0) {
        unk40C->printIndex(0, msgNo, NULL);
    } else {
        unk40C->printf(0, text);
    }
}

void muSelCharPlayerArea::openNameList() {
    int name = m_nameId;
    MuSelctChrList* list = &m_chrList;
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    list->open(MuSelctChrList::Kind_Name, name, &pos);
}

// Steps the list of the names. Returns 0 while it is open, 1 when it closed and 2 when a new name is wanted.
int muSelCharPlayerArea::nameListMain(const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    int name;
    int result;
    switch (m_chrList.main(&status, &name)) {
    case 2:
        if (name != m_nameId) {
            setNameNo(name);
            unk1D8 = 0;
            dispNumStar(0, m_playerKind);
        }
        result = 1;
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = 2;
        break;
    case 5:
        name = -1;
        if (m_nameId != name) {
            setNameNo(name);
            unk1D8 = 0;
            dispNumStar(0, m_playerKind);
        }
        result = 1;
        break;
    case 1:
        result = 0;
        break;
    }
    if (result != 0) {
        m_chrList.close();
    }
    return result;
}

void muSelCharPlayerArea::closeNameList() {
    m_chrList.clearDisableName();
    m_chrList.close();
}

void muSelCharPlayerArea::addDisableNameList(int name) {
    m_chrList.addDisableName(name);
}

void muSelCharPlayerArea::delDisableNameList(int name) {
    m_chrList.delDisableName(name);
}

void muSelCharPlayerArea::clearDisableNameList() {
    m_chrList.clearDisableName();
}

// Opens the keyboard to type a new name, with the pad of the player.
void muSelCharPlayerArea::openNameEntry() {
    m_nameEntry.m_padNo = m_controllerNo;
    m_nameEntry.open(nullptr, nullptr, 5);
}

// Adds a name to the name tags. Returns its number, or -1 when it is not valid, there is no room or it exists already.
static inline int addName(const char* name, int player) {
    GameGlobal* global = g_GameGlobal;
    if (!MuSelctChrNameEntry::isNameValid(name)) {
        return -1;
    }
    int index = global->getNumName();
    if (index >= 120) {
        return -1;
    }
    if (global->getNameNum(name) >= 0) {
        return -1;
    }
    wchar_t text[6];
    Message::utf8to16(text, name);
    global->setName(index, text, player);
    return index;
}

// Steps the keyboard of a new name. Returns whether it closed.
int muSelCharPlayerArea::nameEntryMain(int player, const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    char name[24];
    m_nameEntry.m_padNo = m_controllerNo;
    switch (m_nameEntry.main(&status, name, false, true)) {
    case MuSelctChrNameEntry::Result_Editing:
        break;
    case MuSelctChrNameEntry::Result_Decided: {
        int index = addName(name, player);
        if (index >= 0) {
            setNameNo(index);
            unk1D8 = 0;
            dispNumStar(0, m_playerKind);
            closed = 1;
        } else {
            g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
        }
        break;
    }
    case MuSelctChrNameEntry::Result_Cancelled:
        closed = 1;
        break;
    }
    if (closed) {
        closeNameEntry();
    }
    return closed;
}

void muSelCharPlayerArea::closeNameEntry() {
    m_nameEntry.close();
}

void muSelCharPlayerArea::dispWifiFriendProfileName(const wchar_t* name) {
    char nameUtf8[0x20];
    Message::utf16to8(nameUtf8, name);
    unk40C->printf(0x1D, nameUtf8);
}

void muSelCharPlayerArea::dispWifiFriendName(const wchar_t* name, bool isTeamBattle, int teamColor) {
    GXColor color = sNameColors[isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx];
    unk40C->setFontColor(0x1E, color.r, color.g, color.b, 255);
    char nameUtf8[0x14];
    Message::utf16to8(nameUtf8, name);
    unk40C->printf(0x1E, nameUtf8);
}

void muSelCharPlayerArea::dispWifiFriendProfileNameBaseColor() {
    m_objs[37]->setFrameMatCol(m_areaIdx);
}

void muSelCharPlayerArea::setWifiFriendProfileNameVisible(bool visible) {
    m_objs[37]->setFrameVisible(visible ? 1.0f : 0.0f);
    if (!visible) {
        unk40C->printf(0x1D, "");
        unk40C->printf(0x1E, "");
    }
}

bool muSelCharPlayerArea::getWifiFriendProfileNameVisible() {
    return 0.0f != m_objs[37]->m_modelAnim->m_anmObjVisRes->GetFrame();
}

// Shows a state of the online conditions on the area. HYPOTHESIS: what the three numbers of a state are.
void muSelCharPlayerArea::dispWifiDispState(int state) {
    static const u8 sStates[][3] = {
        { 1, 0, 0 }, { 0, 3, 0 }, { 0, 0, 1 }, { 0, 0, 2 }, { 1, 1, 0 },
        { 1, 5, 0 }, { 1, 6, 0 }, { 1, 2, 0 }, { 1, 4, 0 },
    };
    bool hidden;
    MuObject* mark;
    const u8* info;
    u8 anim;
    info = sStates[state];
    hidden = info[0] == 0;
    if (hidden != unk424) {
        if (hidden) {
            unk41C->setWifiDispState(0);
        } else {
            unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
            unk434 = getWifiAID(&unk435);
            dispWifiMenuSeq(unk420Value, unk434, 1);
        }
        unk424 = hidden;
        if (hidden) {
            m_objs[37]->setFrameVisible(0.0f);
            unk40C->printf(0x1D, "");
            unk40C->printf(0x1E, "");
        }
    }
    m_objs[38]->setFrameVisible((int)info[1]);
    mark = m_objs[39];
    anim = info[2];
    m_scnGroup->Remove(mark->m_sceneModel);
    if (anim != 0) {
        mark->changeAnimN(anim != 1, 0x12, true, false);
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, mark->m_sceneModel);
    }
    unk430Value = state;
}

// HYPOTHESIS: an inline accessor returns the area controller status by value.

inline gfPadStatus muSelCharPlayerArea::getPadStatus() {
    gfPadStatus pad;
    if (m_controllerNo >= 0) {
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
    } else {
        memset(&pad, 0, sizeof(pad));
    }
    return pad;
}

bool muSelCharPlayerArea::isColorIncButtonPushed() {
    static const u32 sButtons[] = { 0x400, 0x400, 0x200000, 0x20000 };
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & sButtons[pad.m_controllerType]) != 0;
}

bool muSelCharPlayerArea::isColorDecButtonPushed() {
    static const u32 sButtons[] = { 0x800, 0x800, 0x400000, 0x10000 };
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & sButtons[pad.m_controllerType]) != 0;
}

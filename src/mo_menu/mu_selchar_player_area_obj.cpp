#define MU_SELCHAR_UNIT_DECLS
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
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <snd/snd_system.h>

// The menu helpers take three integers; this caller passes only the first one (see TIPS.md).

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

// Same test as isCharColorUsed for the area's own color; the local copy fixes the register order.
static inline int isOwnColorUsed(muSelCharPlayerArea* self, muSelCharTask* task, int charKind) {
    muSelCharPlayerArea* other;
    int color = self->m_charColorNo;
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

static inline bool isSelCharTypeIn(int type, int first, int end) {
    bool in;
    if (type >= first && type < end) {
        in = true;
    } else {
        in = false;
    }
    return in;
}

extern "C" int fn_800AF6F0(int stock);
extern void* lbl_10_bss_8[2];
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);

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

// The hand stores the mode through a pointer. Defined after the caller so the check stays.
static int readHandMode(muSelCharHand* hand, int* arg);

static int readHandMode(muSelCharHand* hand, int* arg) {
    if (arg) {
        *arg = hand->m_modeArg;
    }
    return hand->m_mode;
}

void muSelCharPlayerArea::createCommonModel(nw4r::g3d::ResFile* resFile, int priority, int listPriority) {
    // HYPOTHESIS: a file of a model: its name, the first and the last object it is used for, and the priority of its drawing.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sModels[] = {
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
    // HYPOTHESIS: the names of the constants of this file that stay at the end of .rodata (0x1E8-0x20C).
    const int modelCount = 14;
    createObjResFile(sModels, modelCount, resFile, priority);
    // HYPOTHESIS: a file of a model: its name, the first and the last object it is used for, and the priority of its drawing.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sListModels[] = {
        { "MenSelchrWselbase_TopN", 15, 15, 11 },
        { "MenSelchrWselname_TopN", 16, 25, 12 },
        { "MenSelchrWselentry_TopN", 25, 27, 12 },
    };
    const int listModelCount = 3;
    createObjResFile(sListModels, listModelCount, resFile, listPriority);

    // HYPOTHESIS: the button shows the hit points in the modes with stamina, otherwise the handicap.
    static struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sHandiModel[] = { { 0, 9, 9, 5 } };
    sHandiModel[0].m_name = getHandiDispMode() == 2 ? "MenSelchrChp4_TopN" : "MenSelchrChandicap4_TopN";
    createObjResFile(sHandiModel, 1, resFile, priority);

    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    m_baseMdlGroup = nw4r::g3d::ScnMdlExpand::Construct(allocator, nullptr, 15, m_objs[Obj_Backplate]->m_sceneModel);
    unk408Group = nw4r::g3d::ScnMdlExpand::Construct(allocator, nullptr, 10, m_objs[15]->m_sceneModel);
}

void muSelCharPlayerArea::createNameModel(nw4r::g3d::ResFile* resFile, int priority) {
    // HYPOTHESIS: a file of a model: its name, the first and the last object it is used for, and the priority of its drawing.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrWbase", 27, 27, 11 },
        { "MenSelchrWhiragana", 28, 28, 12 },
        { "MenSelchrWkatakana", 29, 29, 12 },
        { "MenSelchrWalphabet", 30, 30, 12 },
        { "MenSelchrWnumber", 31, 31, 12 },
        { "MenSelchrWeurope", 32, 32, 12 },
        { "MenSelchrWcursor", 33, 33, 13 },
        { "MenSelchrWline", 34, 34, 14 },
    };
    const int modelCount = 8;
    createObjResFile(sModels, modelCount, resFile, priority);
}

void muSelCharPlayerArea::createSingleModel(nw4r::g3d::ResFile* resFile, int priority) {
    // HYPOTHESIS: a file of a model: its name, the first and the last object it is used for, and the priority of its drawing.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrEntry_TopN", 35, 35, 0 },
    };
    const int modelCount = 1;
    createObjResFile(sModels, modelCount, resFile, priority);
}

void muSelCharPlayerArea::createWifiModel(nw4r::g3d::ResFile* resFile, int priority) {
    // HYPOTHESIS: a file of a model: its name, the first and the last object it is used for, and the priority of its drawing.
    static const struct {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_priority;
    } sModels[] = {
        { "MenSelchrState0001_TopN", 37, 37, 7 },
        { "MenSelchrState0002_TopN", 38, 38, 8 },
        { "MenSelchrState0004_TopN", 39, 39, 8 },
    };
    const int modelCount = 3;
    createObjResFile(sModels, modelCount, resFile, priority);
    int playerNo = m_areaIdx;
    unk41C = new (Heaps::MenuInstance) IfWifiprPlayer(playerNo, 1);
    unk41C->createModel(resFile, priority);
}

void muSelCharPlayerArea::createObjResFile(const void* descriptors, int count, nw4r::g3d::ResFile* resFile, int priority) {
    int num;
    int index;
    int instance;
    // HYPOTHESIS: eight-byte descriptors contain a model name, index range and priority.
    const struct {
        const char* unk0;
        u8 unk4;
        u8 unk5;
        u8 unk6;
        u8 unk7;
    }* model = static_cast<const __typeof__(*model)*>(descriptors);
    for (index = 0; index < count; index++, model++) {
        num = 1;
        if (model->unk4 < model->unk5) {
            num = model->unk5 - model->unk4;
        }
        for (instance = 0; instance < num; instance++) {
            MuObject* object = MuObject::create(resFile, model->unk0, model->unk6 + priority, NULL, Heaps::MenuInstance);
            m_objs[model->unk4 + instance] = object;
            const int nameSize = 0x40;
            char animName[nameSize];
            strcpy(animName, model->unk0);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// BYTES: the original inlines it here although mu_selchar.cpp has its only copy: it is an inline function of the header,
// and the linker kept the copy of the first object.
inline int muSelCharTask::getSelCharType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

// The models that tell when their matrices are calculated.
static const u8 sCalcWorldObjs[] = { 9, 4, 8, 7, 10, 0, 38 };

void muSelCharPlayerArea::bindCalcWorldFlag() {
    nw4r::g3d::ScnMdl* model;
    for (int index = 0; index < 7; ++index) {
        int obj;
        if (index >= 0 && index < 7) obj = sCalcWorldObjs[index];
        else obj = Obj_Num;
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

void muSelCharPlayerArea::addObj(int obj) {
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[obj]->m_sceneModel);
}

void muSelCharPlayerArea::removeObj(int obj) {
    m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
}

gfPadType::PadType muSelCharPlayerArea::getControllerKind() {
    return m_controllerKind;
}

// The animation of the colors of each team color.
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

// Widens an index and adds one. Both branches of the color switches share this conversion.
// HYPOTHESIS: a global function in the original whose unused out-of-line copy the linker dropped: its constants come
// before those of setCharKind in the original pool.
float onePlusIndex(int index) {
    return 1.0f + index;
}

// The animation of the mark of a team: still for each of the three colors, then moving when it is pointed at.
// BYTES: in the original this is a static table inside an inlined function whose name is not known. The code that the
// compiler makes to fill in the name the first time is written out where the table is used.
static MuAnimNameData sFragAnims[] = {
    { 0.0f, 0.0f, 0, NULL, 0x10 },
    { 30.0f, 30.0f, 0, NULL, 0x10 },
    { 60.0f, 60.0f, 0, NULL, 0x10 },
    { 0.0f, 29.0f, 1, NULL, 0x10 },
    { 30.0f, 59.0f, 1, NULL, 0x10 },
    { 60.0f, 89.0f, 1, NULL, 0x10 },
};
static s8 sFragAnimsInit;
static char sFragAnimName[] = "MenSelchrCfrag4_TopN__0";

// BYTES: the original has this table and the number of the random picture before the numbers of setCharKind. Nothing
// reads this copy of the table.
extern const u8 lbl_10_rodata_6C8[][2] = { { 0, 3 }, { 1, 4 }, { 2, 5 } };
extern const float lbl_10_rodata_6D0[] = { 501.0f };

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

// Shows the picture and the name of a character on the area, in the color of the player or of the team.
// HYPOTHESIS: the last argument picks the second set of the colors that the teams have.
void muSelCharPlayerArea::setCharPic(int charKind, int playerKind, int curCostume, bool isTeamBattle, int teamColor, int teamSet) {
    static const u8 sTeamColorRandom[] = { 0, 1, 3 };
    if (charKind == 0x28) {
        m_baseMdlGroup->Remove(m_objs[Obj_CharPic]->m_sceneModel);
        m_objs[Obj_CharName]->setFrameTex(0.0f);
        return;
    }
    addToBaseMdl(Obj_CharPic);
    if (isTeamBattle) {
        if (charKind == 0x29) {
            curCostume = sTeamColorRandom[teamColor];
        } else if (charKind == 0x15 && teamSet) {
            curCostume = muMenu::findCharTeamColorNo(0x15, teamColor, 6);
        } else {
            curCostume = muMenu::findCharTeamColorNo(charKind, teamColor, 0);
        }
    } else if (charKind == 0x29) {
        if (playerKind == 2) {
            curCostume = 4;
        } else {
            curCostume = m_areaIdx;
        }
    }
    MuObject* charPic = m_objs[Obj_CharPic];
    nw4r::g3d::ResFile* texResFile;
    int picNo;
    if (charKind == 0x29) {
        texResFile = &charPic->m_resFile;
        picNo = 501;
    } else {
        // BYTES: the number goes through a float.
        picNo = static_cast<float>(
            muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1);
        texResFile = getCharPicTexResFile(charKind);
    }
    char texName[64];
    sprintf(texName, "MenSelchrFaceB.%03d", picNo + curCostume);
    charPic->changeMaterialTex("Card06", texName, texResFile);
    charPic->changeMaterialTex("Card006_sdw", texName, texResFile);
    float frame;
    if (charKind == 0x29) {
        frame = lbl_10_rodata_6D0[0];
    } else if (charKind == 0x29) { // BYTES: the original tests it twice.
        frame = lbl_10_rodata_6D0[0];
    } else {
        frame = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1;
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
    const int starCount = 3;
    for (int i = 0; i < starCount; i++) {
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
                for (count = 0; count < starCount && rest > 0; count++) {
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
    int group = muSelCharTask::getSelCharTypeGroup(type);
    if (group == 1) {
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

// What of the area a point is on (0: nothing), and its rectangle. The last argument is the area of the hand.
int muSelCharPlayerArea::getCollKind(Rect2D* rect, Vec2f* pos, int handAreaIdx) {
    // HYPOTHESIS: the result, the model, the number of the rectangle of the model (0: it has only one), the condition.
    // MATCH-ONLY: a table of bytes and not of structures, so that a pointer can go through it.
    static const u8 sColls[][4] = {
        { 30, 9, 0, 3 }, { 32, 4, 0, 8 }, { 33, 4, 1, 7 }, { 34, 4, 2, 9 }, { 35, 4, 3, 10 }, { 36, 4, 4, 11 },
        { 37, 4, 5, 12 }, { 29, 8, 0, 1 }, { 28, 7, 0, 6 }, { 31, 10, 0, 5 }, { 27, 0, 0, 2 }, { 38, 38, 0, 13 },
    };
    MuObject* object;
    const u8 (*coll)[4];
    int n;
    int enabled;
    int objNo;
    const int collCount = 12;
    if (m_chrList.m_isOpen || m_nameEntry.m_isOpen) {
        return 0;
    }
    for (n = 0, coll = sColls; n < collCount; n++, coll++) {
        objNo = (*coll)[1];
        object = m_objs[objNo];
        if (object) {
            enabled = 1;
            switch ((*coll)[3]) {
            case 1:
                enabled = 0;
                bool canChange = false;
                if (_0 == 0) {
                    int type = m_selCharTask->getSelCharType();
                    if (muSelCharTask::getSelCharTypeGroup(type) == 0) {
                        if (type != 1) {
                            canChange = true;
                        }
                    } else if (type == 0xC) {
                        if ((m_areaIdx != 0 && handAreaIdx == m_areaIdx) || m_playerKind == 2) {
                            canChange = true;
                        }
                    }
                }
                if (canChange) {
                    if (m_controllerNo < 0) {
                        enabled = 1;
                    }
                    if (!m_selCharCoin->m_hand) {
                        enabled = 1;
                    } else {
                        int areaIdx = m_areaIdx;
                        int playerNo = m_selCharCoin->m_hand->getPlayerNo();
                        if (playerNo == areaIdx) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 2:
                if (m_selCharTask->getSelCharType() == 0x11) {
                    enabled = 0;
                } else {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 3:
                if (_0 != 0 || !getHandiDispMode() || m_playerKind == 0) {
                    enabled = 0;
                }
                if (m_playerKind == 1 && handAreaIdx != m_areaIdx) {
                    enabled = 0;
                }
                break;
            case 4:
                if (_0 != 0 || m_playerKind != 1) {
                    enabled = 0;
                }
                break;
            case 6:
                if (m_selCharTask->getSelCharType() == 1) {
                    enabled = 0;
                }
                if (_0 != 0 || m_playerKind != 1) {
                    enabled = 0;
                }
                if (handAreaIdx != m_areaIdx) {
                    enabled = 0;
                }
                break;
            case 5:
                if (_0 != 0 || m_playerKind != 2) {
                    enabled = 0;
                }
                break;
            case 7:
                if (_0 != 0 || exchangeCharKindDetail(m_charKind) != 0xE) {
                    enabled = 0;
                } else {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 8:
                if (_0 != 0 || exchangeCharKindDetail(m_charKind) != 0xF) {
                    enabled = 0;
                } else {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 9:
                enabled = 0;
                if (_0 == 0 && m_charKind == 0x1B && exchangeCharKindDetail(m_charKind) != 0x1B) {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 10:
                enabled = 0;
                if (_0 == 0 && m_charKind == 0x1B && exchangeCharKindDetail(m_charKind) != 0x1C) {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 11:
                enabled = 0;
                if (_0 == 0 && m_charKind == 0x1B && exchangeCharKindDetail(m_charKind) != 0x1D) {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 12:
                enabled = 0;
                if (_0 == 0 && m_charKind == 0x1B && exchangeCharKindDetail(m_charKind) != 0x1E) {
                    enabled = 0;
                    if (_0 == 0) {
                        if (handAreaIdx == m_areaIdx) {
                            if (m_playerKind != 0) {
                                enabled = 1;
                            }
                        } else if (m_playerKind == 2) {
                            enabled = 1;
                        }
                    }
                }
                break;
            case 13:
                enabled = 0;
                if (m_selCharTask->getSelCharType() == 0xC && _0 == 1 && !m_selCharTask->unk640) {
                    int state = getWifiStateByWifiCond();
                    if (state == 3 || state == 7 || (state == 0 && m_selCharTask->isWifiGameMaster())) {
                        enabled = 1;
                    }
                }
                break;
            }
            if (enabled) {
                int index = (*coll)[2];
                char left[8];
                char right[8];
                const char* leftName;
                const char* rightName;
                if (index > 0) {
                    sprintf(left, "colL%d", index);
                    leftName = left;
                    sprintf(right, "colR%d", index);
                    rightName = right;
                } else {
                    leftName = "colL";
                    rightName = "colR";
                }
                // 2: the area does not watch this model.
                int calcWorldDone;
                int i;
                const u8* calcObjs = sCalcWorldObjs;
                for (i = 0; i < 7; calcObjs++, i++) {
                    int calcObj;
                    if (i >= 0 && i < 7) {
                        calcObj = *calcObjs;
                    } else {
                        calcObj = Obj_Num;
                    }
                    if (objNo == calcObj) {
                        break;
                    }
                }
                if (i == 7) {
                    calcWorldDone = 2;
                } else {
                    calcWorldDone = m_calcWorldCBs[i].m_calcWorldDone != 0;
                }
                if (calcWorldDone == 1) {
                    Rect2D objRect;
                    object->getRect3D(&objRect, leftName, rightName);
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

extern const u8 sControllerKindFrame[];

// Changes who plays on the area (0: nobody, 1: a player, 2: a computer) and shows it on all the models of the area.
void muSelCharPlayerArea::setPlayerKind(int playerKind) {
    // MATCH-ONLY: the locals of all blocks are declared here, in the order that gives them their registers.
    int color;
    int controllerKind;
    bool isTeamBattle;
    int teamColor;
    int teamSet;
    MuObject* obj;
    int oldPlayerKind;
    int oldTeamColor;
    int oldTeamSet;
    if (playerKind != 0 && m_playerKind == 0) {
        int charKind = m_charKind;
        if (!m_selCharTask->m_isTeamBattle && charKind != 0x28 && charKind != 0x29) {
            if (isOwnColorUsed(this, m_selCharTask, charKind)) {
                if (charKind != 0x28 && charKind != 0x29) {
                    int numColor = getNumCharColor(charKind);
                    muSelCharTask* task = m_selCharTask;
                    color = m_charColorNo;
                    do {
                        color++;
                        if (color >= numColor) {
                            color = 0;
                        }
                    } while (isCharColorUsed(this, task, charKind, color));
                    bool oldIsTeamBattle = m_selCharTask->m_isTeamBattle;
                    if (!oldIsTeamBattle) {
                        oldTeamSet = m_teamSet;
                        oldTeamColor = m_teamColor;
                        oldPlayerKind = m_playerKind;
                        int kind = exchangeCharKindDetail(m_charKind);
                        setCharPic(kind, oldPlayerKind, color, oldIsTeamBattle, oldTeamColor, oldTeamSet);
                    }
                    m_charColorNo = color;
                }
            }
        }
    }
    bool baseIsTeamBattle = m_selCharTask->m_isTeamBattle;
    dispBaseMdlColor(playerKind, baseIsTeamBattle, m_teamColor);
    int baseAnim;
    if (playerKind != 0) {
        if (m_playerKind == 0) {
            baseAnim = 1;
        } else {
            baseAnim = 2;
        }
    } else {
        baseAnim = 0;
    }
    dispBaseMdlAnim(baseAnim);
    dispPlayerNum(playerKind);
    bool markIsTeamBattle = m_selCharTask->m_isTeamBattle;
    dispMarkColor(playerKind, markIsTeamBattle, m_teamColor);
    teamSet = m_teamSet;
    isTeamBattle = m_selCharTask->m_isTeamBattle;
    teamColor = m_teamColor;
    color = m_charColorNo;
    int charKind = exchangeCharKindDetail(m_charKind);
    setCharPic(charKind, playerKind, color, isTeamBattle, teamColor, teamSet);
    dispNameEntryButtonVisible(playerKind, m_selCharTask->getSelCharType());
    dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, m_teamColor);
    dispPlayerKindButtonStyle(playerKind, m_selCharTask->getSelCharType());
    bool buttonIsTeamBattle = m_selCharTask->m_isTeamBattle;
    dispPlayerKindButtonColor(playerKind, buttonIsTeamBattle, m_teamColor);

    // The same steps as dispControllerKind.
    controllerKind = m_controllerKind;
    int controllerNo = m_controllerNo;
    obj = m_objs[Obj_Nameplate];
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

    dispName(m_nameId, playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispCpLevelVisible(playerKind);
    dispNumStar(unk1D8, playerKind);
    m_playerKind = playerKind;
    m_selCharCoin->updatePlayerKind();
}

// Shows the area again after the kind of the match has changed (with or without teams).
void muSelCharPlayerArea::updateMeleeKind() {
    if (m_selCharTask->m_isTeamBattle) {
        addToBaseMdl(Obj_Frag);
        int teamColor = m_teamColor;
        const char* name = sFragAnimName;
        if (!sFragAnimsInit) {
            sFragAnims[0].m_name = name;
            sFragAnims[1].m_name = name;
            sFragAnims[2].m_name = name;
            sFragAnims[3].m_name = name;
            sFragAnims[4].m_name = name;
            sFragAnims[5].m_name = name;
            sFragAnimsInit = true;
        }
        m_objs[Obj_Frag]->setAnimName(&sFragAnims[teamColor], false);
        // MATCH-ONLY: the reference to the converted value changes only the order in which the registers are given out.
        MuObject* const& mark = static_cast<MuObject*>(m_objs[Obj_Frag]);
        mark->setFrameNode(0.0f);
        mark->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
        mark->setFrameVisible(1.0f);
    } else {
        removeFromBaseMdl(Obj_Frag);
    }
    if (m_selCharTask->m_isTeamBattle && m_charKind == 0x15) {
        int newTeamColor = m_teamColor;
        int newTeamSet = m_charColorNo >= 6;
        if (m_selCharTask->m_isTeamBattle) {
            const char* name = sFragAnimName;
            if (!sFragAnimsInit) {
                sFragAnims[0].m_name = name;
                sFragAnims[1].m_name = name;
                sFragAnims[2].m_name = name;
                sFragAnims[3].m_name = name;
                sFragAnims[4].m_name = name;
                sFragAnims[5].m_name = name;
                sFragAnimsInit = true;
            }
            m_objs[Obj_Frag]->setAnimName(&sFragAnims[newTeamColor], false);
            dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, newTeamColor);
            dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, newTeamColor);
            bool isTeamBattle;
            int color;
            int playerKind;
            color = m_charColorNo;
            isTeamBattle = m_selCharTask->m_isTeamBattle;
            playerKind = m_playerKind;
            int charKind = exchangeCharKindDetail(m_charKind);
            setCharPic(charKind, playerKind, color, isTeamBattle, newTeamColor, newTeamSet);
            dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, newTeamColor);
            dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, newTeamColor);
            dispName(m_nameId, m_playerKind, m_selCharTask->m_isTeamBattle, newTeamColor);
        }
        m_teamColor = newTeamColor;
        m_teamSet = newTeamSet;
        m_selCharCoin->updateTeamColor();
        m_selCharHand->updateTeamColor();
    }
    dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    int teamSet;
    int teamColor;
    bool isTeamBattle;
    int color;
    int playerKind;
    teamSet = m_teamSet;
    isTeamBattle = m_selCharTask->m_isTeamBattle;
    teamColor = m_teamColor;
    color = m_charColorNo;
    playerKind = m_playerKind;
    int charKind = exchangeCharKindDetail(m_charKind);
    setCharPic(charKind, playerKind, color, isTeamBattle, teamColor, teamSet);
    dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, m_teamColor);
    int type = m_selCharTask->getSelCharType();
    bool isWifi;
    if (muSelCharTask::getSelCharTypeGroup(type) == 0 || muSelCharTask::getSelCharTypeGroup(type) == 1) {
        isWifi = false;
    } else {
        isWifi = true;
    }
    if (isWifi) {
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
            frame = onePlusIndex(sTeamColorAnim[teamColor]);
        } else {
            frame = onePlusIndex(m_areaIdx);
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
            frame = onePlusIndex(sTeamColorAnim[teamColor]);
        } else {
            frame = onePlusIndex(m_areaIdx);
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

// The animation of the button of the kind of the player: none, the number of the area or the mark of the computer.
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
            frame = onePlusIndex(m_areaIdx);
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

// The frame of the button of each kind of controller.
extern const u8 sControllerKindFrame[] = { 2, 1, 3, 4, 0 };

// The kind of the controller of the player (and its number, for a Wii Remote) on the button of the player kind.
void muSelCharPlayerArea::dispControllerKind(int playerKind, int controllerKind, int controllerNo) {
    MuObject* obj = m_objs[Obj_Nameplate];
    int number = 0;
    if (controllerKind != 4) {
        number = controllerNo % 4;
    }
    obj->setFrameTex(number);
    float frame = 0.0f; // MATCH-ONLY: the unused zero makes the compiler address all the constants from one base.
    frame = sControllerKindFrame[controllerKind];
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

// The next color of the team. The character with two sets of team colors goes through the second set as well.
void muSelCharPlayerArea::incTeamColor() {
    int teamColor = m_teamColor;
    int teamSet = m_teamSet;
    teamColor++;
    if (teamColor >= 3) {
        if (m_charKind == 0x15) {
            teamSet = m_teamSet == 0;
        }
        teamColor = 0;
    }
    if (m_selCharTask->m_isTeamBattle) {
        const char* name = sFragAnimName;
        if (!sFragAnimsInit) {
            sFragAnims[0].m_name = name;
            sFragAnims[1].m_name = name;
            sFragAnims[2].m_name = name;
            sFragAnims[3].m_name = name;
            sFragAnims[4].m_name = name;
            sFragAnims[5].m_name = name;
            sFragAnimsInit = true;
        }
        m_objs[Obj_Frag]->setAnimName(&sFragAnims[teamColor], false);
        dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        bool isTeamBattle;
        int color;
        int playerKind;
        color = m_charColorNo;
        isTeamBattle = m_selCharTask->m_isTeamBattle;
        playerKind = m_playerKind;
        int charKind = exchangeCharKindDetail(m_charKind);
        setCharPic(charKind, playerKind, color, isTeamBattle, teamColor, teamSet);
        dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, teamColor);
        dispName(m_nameId, m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
    }
    m_teamColor = teamColor;
    m_teamSet = teamSet;
    m_selCharCoin->updateTeamColor();
    m_selCharHand->updateTeamColor();
}

void muSelCharPlayerArea::decTeamColor() {
    int teamColor = m_teamColor;
    int teamSet = m_teamSet;
    teamColor--;
    if (teamColor < 0) {
        if (m_charKind == 0x15) {
            teamSet = m_teamSet == 0;
        }
        teamColor = 2;
    }
    if (m_selCharTask->m_isTeamBattle) {
        const char* name = sFragAnimName;
        if (!sFragAnimsInit) {
            sFragAnims[0].m_name = name;
            sFragAnims[1].m_name = name;
            sFragAnims[2].m_name = name;
            sFragAnims[3].m_name = name;
            sFragAnims[4].m_name = name;
            sFragAnims[5].m_name = name;
            sFragAnimsInit = true;
        }
        m_objs[Obj_Frag]->setAnimName(&sFragAnims[teamColor], false);
        dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        bool isTeamBattle;
        int color;
        int playerKind;
        color = m_charColorNo;
        isTeamBattle = m_selCharTask->m_isTeamBattle;
        playerKind = m_playerKind;
        int charKind = exchangeCharKindDetail(m_charKind);
        setCharPic(charKind, playerKind, color, isTeamBattle, teamColor, teamSet);
        dispPlayerKindButtonColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispNameEntryButtonColor(m_selCharTask->m_isTeamBattle, teamColor);
        dispName(m_nameId, m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
    }
    m_teamColor = teamColor;
    m_teamSet = teamSet;
    m_selCharCoin->updateTeamColor();
    m_selCharHand->updateTeamColor();
}

// Puts the area in a team: everything that shows the color of the team changes in a team battle.
void muSelCharPlayerArea::setTeamColor(int teamColor, int teamSet) {
    if (m_selCharTask->m_isTeamBattle) {
        const char* name = sFragAnimName;
        if (!sFragAnimsInit) {
            sFragAnims[0].m_name = name;
            sFragAnims[1].m_name = name;
            sFragAnims[2].m_name = name;
            sFragAnims[3].m_name = name;
            sFragAnims[4].m_name = name;
            sFragAnims[5].m_name = name;
            sFragAnimsInit = true;
        }
        m_objs[Obj_Frag]->setAnimName(&sFragAnims[teamColor], false);
        dispBaseMdlColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        dispMarkColor(m_playerKind, m_selCharTask->m_isTeamBattle, teamColor);
        bool isTeamBattle;
        int color;
        int playerKind;
        color = m_charColorNo;
        isTeamBattle = m_selCharTask->m_isTeamBattle;
        playerKind = m_playerKind;
        int charKind = exchangeCharKindDetail(m_charKind);
        setCharPic(charKind, playerKind, color, isTeamBattle, teamColor, teamSet);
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
    if ((unsigned int)(charKind - 0x28) > 1) {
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
}

// Steps to the previous color of the character that no other area already uses.
void muSelCharPlayerArea::decCharColorNo() {
    int charKind = m_charKind;
    if ((unsigned int)(charKind - 0x28) > 1) {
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

void muSelCharPlayerArea::colorChangePointed(int pointed) {
    static const u8 sAnims[][2] = { { 0, 3 }, { 1, 4 }, { 2, 5 } };
    if (!m_selCharTask->m_isTeamBattle) return;
    int teamColor = m_teamColor;
    int anim;
    if (pointed >= 0) {
        anim = sAnims[teamColor][1];
    } else {
        anim = sAnims[teamColor][0];
    }
    const char* name = sFragAnimName;
    if (!sFragAnimsInit) {
        sFragAnims[0].m_name = name;
        sFragAnims[1].m_name = name;
        sFragAnims[2].m_name = name;
        sFragAnims[3].m_name = name;
        sFragAnims[4].m_name = name;
        sFragAnims[5].m_name = name;
        sFragAnimsInit = true;
    }
    m_objs[Obj_Frag]->setAnimName(&sFragAnims[anim], false);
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
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    int group = muSelCharTask::getSelCharTypeGroup(type);
    int mode;
    if (group == 1) mode = 0;
    else if (m_selCharTask->m_unk5D0) mode = 2;
    else mode = m_selCharTask->m_handiMode == 2;
    switch (mode) {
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

int muSelCharPlayerArea::handiListMain(const gfPadStatus* pad, const muMenuController* controller) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2.bits = controller->m_held;
    status.m_buttonsPressedThisFrame.bits = controller->m_pressed;
    status.m_buttonsPressedThisFrame2.bits = controller->m_trigger;
    int handi;
    switch (m_chrList.main(&status, &handi)) {
    case 0:
    case 1:
        break;
    case 2: {
        int type = g_GameGlobal->m_selCharData->m_selCharType;
        int group = muSelCharTask::getSelCharTypeGroup(type);
        int mode;
        if (group == 1) mode = 0;
        else if (m_selCharTask->m_unk5D0) mode = 2;
        else mode = m_selCharTask->m_handiMode == 2;
        if (mode == 1) {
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

int muSelCharPlayerArea::cpLevelListMain(const gfPadStatus* pad, const muMenuController* controller) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2.bits = controller->m_held;
    status.m_buttonsPressedThisFrame.bits = controller->m_pressed;
    status.m_buttonsPressedThisFrame2.bits = controller->m_trigger;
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

void muSelCharPlayerArea::setNameNo(int name) {
    dispName(name, m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    m_nameId = name;
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (wifi) {
        const int nameLength = 6;
        wchar_t text[nameLength];
        if (name >= 0 && muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2) {
            g_GameGlobal->getNameUTF16(name, text);
        } else {
            text[0] = 0;
        }
        wifi->setLocalPlayersOnamae(m_areaIdx, text, name < 0 ? 120 : static_cast<u8>(name));
    }
}


// The colors of the names: the players or teams, the computers and nobody.
static const GXColor sNameColors[] = {
    { 0xED, 0xCE, 0xD0, 0xFF },
    { 0xD5, 0xD2, 0xF7, 0xFF },
    { 0xFD, 0xFF, 0xE6, 0xFF },
    { 0xC6, 0xDB, 0xBA, 0xFF },
    { 0xEE, 0xEE, 0xEE, 0xFF },
    { 0xC2, 0xC2, 0xC2, 0xFF },
};

namespace jj_18908 {
extern "C" {
struct FontTextBuf {
    GXColor color;
    char text[28];
};

extern void* g_GameGlobal;

void setFontColor__5MuMsgFUlUcUcUcUc(void* msg, unsigned long index, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void printIndex__5MuMsgFUlUlPv(void* msg, unsigned long index, unsigned long value, void* extra);
void printf__5MuMsgFUlPCce(void* msg, unsigned long index, const char* fmt, ...);
int getName__10GameGlobalFiPc(void* global, int index, char* out);
void getDefName__19muSelCharPlayerAreaFPc(void* self, char* buf);

void dispName__19muSelCharPlayerAreaFiibi(void* self, int index, int mode, int flag, int tableIdx) {
    int colorIdx;
    FontTextBuf tb;
    int printMode = -1;
    int found = 0;

    switch (mode) {
    case 0:
        colorIdx = 5;
        break;
    case 2:
        colorIdx = 4;
        break;
    case 1:
        if (flag) {
            colorIdx = sTeamColorAnim[tableIdx];
        } else {
            colorIdx = *(int*)((char*)self + 0x1B0);
        }
        break;
    }

    void* msg = *(void**)((char*)self + 0x40C);
    const GXColor* col = &sNameColors[colorIdx];
    tb.color = *col;
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 0, col->r, col->g, col->b, 0xff);

    switch (mode) {
    case 1:
        if (index >= 0) {
            if (getName__10GameGlobalFiPc(g_GameGlobal, index, tb.text)) {
                found = 1;
            }
        }
        if (!found) {
            getDefName__19muSelCharPlayerAreaFPc(self, tb.text);
        }
        break;
    case 2:
        printMode = 2;
        break;
    case 0:
        printMode = 3;
        break;
    }

    if (printMode >= 0) {
        printIndex__5MuMsgFUlUlPv(*(void**)((char*)self + 0x40C), 0, printMode, 0);
    } else {
        printf__5MuMsgFUlPCce(*(void**)((char*)self + 0x40C), 0, tb.text);
    }
}
}
}

void muSelCharPlayerArea::openNameList() {
    int name = m_nameId;
    MuSelctChrList* list = &m_chrList;
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    list->open(MuSelctChrList::Kind_Name, name, &pos);
}

// TODO: clean up, give variables real names
namespace jj_18AC0 {
extern "C" {
struct TargetData { char pad[0x5c8]; unsigned char f5c8; };
struct SelCharSelf { char pad[0x1b0]; int f1b0; int f1b4; char p1b8[8]; int f1c0; char p1c4[4]; int f1c8; char p1cc[12]; int f1d8; char p1dc[0x18]; TargetData* f1f4; char p1f8[4]; char list[0x160]; };
void dispName__19muSelCharPlayerAreaFiibi(void*, int, int, int, int);
void getNameUTF16__10GameGlobalFiPw(void*, int, short*);
void setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(void*, int, short*, int);
void dispNumStar__19muSelCharPlayerAreaFii(void*, int, int);
int main__14MuSelctChrListFP11gfPadStatusPi(void*, gfPadStatus*, int*);
void close__14MuSelctChrListFv(void*);
extern void* g_muWifiInterfaceTask;
}
extern "C" int nameListMain__19muSelCharPlayerAreaFPC11gfPadStatusPC16muMenuController(void* arg0, const gfPadStatus* arg1, const muMenuController* arg2) {
 SelCharSelf* self = (SelCharSelf*)arg0;
 gfPadStatus status;
 copyPad(status, *arg1);
 status.m_buttonsCurrentFrame2.bits = arg2->m_held;
 status.m_buttonsPressedThisFrame.bits = arg2->m_pressed;
 status.m_buttonsPressedThisFrame2.bits = arg2->m_trigger;
 int name;
 int result;
 int index;
 switch (main__14MuSelctChrListFP11gfPadStatusPi(&self->list, &status, &name)) {
 case 2:
 {
  if (name != self->f1c8) {
   index = name;
   dispName__19muSelCharPlayerAreaFiibi(self, index, self->f1b4, self->f1f4[0].f5c8, self->f1c0);
   self->f1c8 = index;
   void* task = g_muWifiInterfaceTask;
   if (task != 0) {
    short text[6];
    int r;
    int kind = 0;
    if (index < 0) goto clear;
    {
     int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
     if (state >= 0 && state < 4) kind = 1; else kind = 0;
     if (kind != 0) kind = 0;
     else {
      if (state >= 4 && state < 0xc) kind = 1; else kind = 0;
      if (kind != 0) kind = 1;
      else {
       if (state >= 0xc && state < 0x10) r = 1; else r = 0;
       kind = 3;
       if (r != 0) kind = 2;
      }
     }
    }
    if (kind == 2) getNameUTF16__10GameGlobalFiPw(g_GameGlobal, index, text);
    else goto clear;
    goto done;
clear:
    text[0] = 0;
done:
    int slot = self->f1b0;
    setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(task, slot, text, index >= 0 ? index & 0xff : 0x78);
   }
   self->f1d8 = 0;
   dispNumStar__19muSelCharPlayerAreaFii(arg0, 0, self->f1b4);
  }
  result = 1;
  break;
 }
 case 3: result = 1; break;
 case 4: result = 2; break;
 case 5:
  name = -1;
  if (self->f1c8 != -1) {
   dispName__19muSelCharPlayerAreaFiibi(arg0, -1, self->f1b4, self->f1f4->f5c8, self->f1c0);
   self->f1c8 = -1;
   void* task = g_muWifiInterfaceTask;
   if (task != 0) {
    short text[6];
    text[0] = 0;
    setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(task, self->f1b0, text, 0x78);
   }
   self->f1d8 = 0;
   dispNumStar__19muSelCharPlayerAreaFii(arg0, 0, self->f1b4);
  }
  result = 1; break;
 case 1: result = 0; break;
 }
 if (result != 0) close__14MuSelctChrListFv(&self->list);
 return result;
}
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

// One frame of the keyboard: a new name goes on the area.
// Adds the name to the list of names. Returns its index, -1 when it can not be added.
static inline int addName(const char* name, int controllerNo) {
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
    global->setName(index, text, controllerNo);
    return index;
}

int muSelCharPlayerArea::nameEntryMain(int controllerNo, const gfPadStatus* pad, const muMenuController* controller) {
    int closed = 0;
    gfPadStatus status;
    copyPad(status, *pad);
    status.m_buttonsCurrentFrame2.bits = controller->m_held;
    status.m_buttonsPressedThisFrame.bits = controller->m_pressed;
    status.m_buttonsPressedThisFrame2.bits = controller->m_trigger;
    char name[0x18];
    m_nameEntry.m_padNo = m_controllerNo;
    switch (m_nameEntry.main(&status, name, false, true)) {
    case MuSelctChrNameEntry::Result_Editing:
        break;
    case MuSelctChrNameEntry::Result_Decided: {
        int index = addName(name, controllerNo);
        if (index >= 0) {
            setNameNo(index);
            unk1D8 = 0;
            dispNumStar(0, m_playerKind);
            closed = 1;
        } else {
            g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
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

// Shows the player of a wifi area for one of the states below: whether the area is hidden, the frame of the mark and the
// animation of the sign (0: none).
void muSelCharPlayerArea::dispWifiDispState(int state) {
    static const u8 sStates[][3] = {
        { 1, 0, 0 },
        { 0, 3, 0 },
        { 0, 0, 1 },
        { 0, 0, 2 },
        { 1, 1, 0 },
        { 1, 5, 0 },
        { 1, 6, 0 },
        { 1, 2, 0 },
        { 1, 4, 0 },
    };
    MuObject* sign;
    const u8* entry = sStates[state];
    u32 isHidden = entry[0] == 0;
    if (isHidden != unk424) {
        if (isHidden) {
            unk41C->setWifiDispState(0);
        } else {
            unk420Value = g_muWifiInterfaceTask->getMeleeMenuSeq(m_areaIdx);
            unk434 = getWifiAID(&unk435);
            dispWifiMenuSeq(unk420Value, unk434, 1);
        }
        unk424 = isHidden;
        if (isHidden) {
            m_objs[0x25]->setFrameVisible(0.0f);
            unk40CPad->printf(0x1D, "");
            unk40CPad->printf(0x1E, "");
        }
    }
    m_objs[0x26]->setFrameVisible(static_cast<int>(entry[1]));
    sign = m_objs[0x27];
    u8 anim = entry[2];
    m_scnGroup->Remove(sign->m_sceneModel);
    if (anim != 0) {
        sign->changeAnimN(anim != 1, 0x12, true, false);
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, sign->m_sceneModel);
    }
    unk430Value = state;
}


bool muSelCharPlayerArea::isColorIncButtonPushed() {
    // The button of each kind of controller: X, the plus button of the Wii Remotes.
    static const u32 sButtons[] = { 0x400, 0x400, 0x200000, 0x20000 };
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & sButtons[pad.m_controllerType]) != 0;
}

bool muSelCharPlayerArea::isColorDecButtonPushed() {
    static const u32 sButtons[] = { 0x800, 0x800, 0x400000, 0x10000 };
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & sButtons[pad.m_controllerType]) != 0;
}

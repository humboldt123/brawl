#define MU_SELCHAR_UNIT_DECLS
#include <memory.h>
#include <gm/gm_global.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <mu/selchar/mu_selchar_coin.h>
#include <types.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <mu/mu_msg.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <stdio.h>
#include <string.h>
#include <gf/gf_archive.h>
#include <if/if_wifipr_player.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <sc/sc_memory_change.h>
#include <snd/snd_system.h>

// The menu helpers take three integers; this caller passes only the first one (see TIPS.md).
extern "C" int getNumCharColor__6muMenuFiii(int charKind);
extern "C" void startRumbleController__6muMenuFiii(int controller, int strength, int nameId);
extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFi(int);
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
extern "C" int getFighterColorFileNo__6muMenuFii(int, int);
extern "C" int getCharColorNo__6muMenuFiii(int, int);
extern "C" int fn_800C9F14(muWifiInterfaceTask* self, int index);
extern "C" void fn_800CA498(void*, int, int, int);
// HYPOTHESIS: takes the computer off an area.
extern "C" int fn_800D7C0C(muWifiInterfaceTask* self, int slot, int flag);
// HYPOTHESIS: puts the panel of the area in the group of the select screen.
extern "C" void fn_800FD648(IfWifiprPlayer* self, nw4r::g3d::ScnGroup* group);
extern "C" void fn_800FD8E0(IfWifiprPlayer* self);

// The file of the pictures of the characters, shared by all the areas.
void* lbl_10_bss_8[2];

// BYTES: the original inlines it here although mu_selchar.cpp has its only copy: it is an inline function of the header,
// and the linker kept the copy of the first object.
inline int muSelCharTask::getSelCharType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

muSelCharPlayerArea* muSelCharPlayerArea::create(void* data) {
    muSelCharPlayerArea* area = new (Heaps::MenuInstance) muSelCharPlayerArea;
    area->initProc(static_cast<const InitData*>(data));
    return area;
}

muSelCharPlayerArea::muSelCharPlayerArea()
    : _0(0), m_scnGroup(NULL), m_objProcTask(NULL), m_selCharHand(NULL), m_selCharCoin(NULL),
      m_areaIdx(0), m_playerKind(0), m_charKind(static_cast<MuSelchkind>(0)), m_charColorNo(0),
      m_teamColor(0), m_teamSet(0), m_nameId(-1), unk1CC(0), m_handi(0), m_cpLevel(0), unk1D8(0),
      m_controllerKind(static_cast<gfPadType::PadType>(4)), unk1E4(0), m_selectedZelda(0),
      m_selectedSamus(0), m_selectedPoke(0), m_selCharTask(NULL), m_charPicInter(false), m_unk1F9(false),
      unk40CPad(NULL), unk410Value(0), unk414(0), unk418(1), unk41CPad(NULL), unk420Value(0),
      unk424(false), unk425Pad(0), unk426Pad(0), unk428(0), unk42CPad(0), unk430Value(0),
      unk434(0xFF), unk435(0xFF), m_charPicData(NULL), m_charPicRes(), unk440(0),
      unk444(0xFF), unk445(0xFF), unk446(0xFF), unk447(0xFF) {
    m_baseMdlGroup = NULL;
    unk408Group = NULL;
    for (int index = 0; index < Obj_Num; ++index) m_objs[index] = NULL;
    fn_800B96E8(&m_menuController, 0);
}

muSelCharPlayerArea::~muSelCharPlayerArea() {
    if (m_selCharCoin) {
        delete m_selCharCoin;
    }
    if (m_selCharHand) {
        m_selCharHand->exit();
    }
    if (m_objProcTask) {
        static_cast<gfTask*>(m_objProcTask)->exit();
        m_objProcTask = NULL;
    }
    for (int index = 0; index < 2; ++index) {
        nw4r::g3d::ScnMdlExpand* group = (&m_baseMdlGroup)[index];
        if (group) {
            group->Destroy();
        }
    }
    for (int index = 0; index < Obj_Num; ++index) {
        if (m_objs[index]) {
            delete m_objs[index];
        }
    }
    if (unk41C) {
        delete unk41C;
    }
    if (unk40C) {
        delete unk40C;
    }
    if (m_charPicData) {
        gfHeapManager::free(m_charPicData);
        m_charPicData = NULL;
    }
}

void muSelCharPlayerArea::clearCharPicTexResArchive() {
    lbl_10_bss_8[0] = nullptr;
}

void muSelCharPlayerArea::setCharPicTexResArchive(void* archive) {
    lbl_10_bss_8[0] = archive;
}

nw4r::g3d::ResFile* muSelCharPlayerArea::getCharPicTexResFile(int charKind) {
    int stockKind = muMenu::exchangeMuSelchkind2MuStockchkind(charKind);
    int fileIndex = muMenu::exchangeGmCharacterKind2Something(stockKind);
    void* compressed = static_cast<gfArchive*>(lbl_10_bss_8[0])->getData(Data_Type_Misc, fileIndex, 0xFFFE);
    CXUncompressLZ(compressed, m_charPicData);
    DCFlushRange(m_charPicData, 0x40000);
    m_charPicRes = nw4r::g3d::ResFile(m_charPicData);
    nw4r::g3d::ResFile::Init(&m_charPicRes);
    return &m_charPicRes;
}

int muSelCharPlayerArea::getNumCharColor(int charKind) {
    return getNumCharColor__6muMenuFiii(charKind);
}

void muSelCharPlayerArea::initProc(const InitData* init) {
    _0 = init->m_state;
    m_scnGroup = init->m_scnGroup;
    m_selCharTask = init->m_selCharTask;
    m_areaIdx = init->m_areaIdx;
    m_playerKind = init->m_playerKind;
    initCharKind(init->m_charKind);
    m_charColorNo = init->m_charColorNo;
    unk410Value = init->unk34;
    unk414 = init->unk38;
    unk418 = init->unk3C;
    m_teamColor = init->m_teamColor;
    m_teamSet = init->m_teamSet;
    m_nameId = init->m_nameId;
    unk1CC = init->unk4C;
    m_handi = init->m_handi;
    m_cpLevel = init->m_cpLevel;
    unk1D8 = init->unk58;
    m_controllerNo = init->m_controllerNo;
    if (m_controllerNo >= 0) {
        fn_800B96E8(&m_menuController, (u8)m_controllerNo);
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
        m_controllerKind = pad.m_controllerType;
    }
    createCommonModel(init->m_commonResFile, init->m_priority, init->m_listPriority);
    createNameModel(init->m_nameResFile, init->m_listPriority);
    if (init->m_singleResFile) {
        createSingleModel(init->m_singleResFile, init->m_priority);
    }
    if (init->m_wifiResFile) {
        createWifiModel(init->m_wifiResFile, init->m_priority);
    }
    initMsg(init->m_msgData);
    bindCalcWorldFlag();
    m_charPicData = static_cast<nw4r::g3d::ResFileData*>(gfHeapManager::alloc(Heaps::MenuResource, 0x40000, 0x20));

    char defName[32];
    getDefName(defName);
    m_chrList.init(m_scnGroup, unk408Group, m_objs[15], &m_objs[16], &m_objs[25], 1, unk40C, defName);
    int first = m_selCharTask->m_numPlayerAreas == 2 ? 4 : 0;
    m_nameEntry.init(m_scnGroup, static_cast<nw4r::g3d::ScnMdl*>(init->m_nameEntryMdl), m_objs[27], &m_objs[28],
                     m_objs[33], m_objs[34], 0x1C, unk40C, first + m_areaIdx, false);

    muSelCharCoin::InitData coinInit;
    coinInit.m_resFile = init->m_commonResFile;
    coinInit.m_scnGroup = init->m_handScnGroup;
    coinInit.m_pos.m_x = 0.0f;
    coinInit.m_pos.m_y = 0.0f;
    coinInit.m_nodeFrame = init->m_coinNodeFrame;
    coinInit.m_hand = nullptr;
    coinInit.m_playerArea = this;
    coinInit.m_cursorDrawPrio = init->m_coinCursorDrawPrio;
    coinInit.m_coinDrawPrio = init->m_coinDrawPrio;
    coinInit.m_effDrawPrio = init->m_coinEffDrawPrio;
    m_selCharCoin = muSelCharCoin::create(&coinInit);

    muSelCharHand::InitData handInit;
    handInit.m_resFile = init->m_commonResFile;
    handInit.m_scnGroup = init->m_handScnGroup;
    handInit.m_drawPrio = init->m_handDrawPrio;
    handInit.m_pos.m_x = 0.0f;
    handInit.m_pos.m_y = 0.0f;
    handInit.m_playerArea = this;
    m_selCharHand = muSelCharHand::create(&handInit);

    muObjProcessTask* task = muObjProcessTask::create(Heaps::MenuInstance);
    m_objProcTask = task;
    task->m_objs = m_objs;
    task->m_count = Obj_Num;
}

void muSelCharPlayerArea::initCharKind(MuSelchkind charKind) {
    switch (charKind) {
    case Selch_Samus: m_selectedSamus = 0; charKind = Selch_Samus; break;
    case Selch_SZeroSuit: m_selectedSamus = 0; charKind = Selch_Samus; break;
    case Selch_Zelda: m_selectedZelda = 0; charKind = Selch_Zelda; break;
    case Selch_Sheik: m_selectedZelda = 1; charKind = Selch_Zelda; break;
    case Selch_PokeTrainer: m_selectedPoke = 0; charKind = Selch_PokeTrainer; break;
    case Selch_PokeLizardon: m_selectedPoke = 1; charKind = Selch_PokeTrainer; break;
    case Selch_PokeZenigame: m_selectedPoke = 2; charKind = Selch_PokeTrainer; break;
    case Selch_PokeFushigisou: m_selectedPoke = 3; charKind = Selch_PokeTrainer; break;
    }
    m_charKind = charKind;
}

// Makes the texts of the area: the name on its button, the lines of the lists, the name that is typed and the names of
// the friend.
void muSelCharPlayerArea::initMsg(void* msgData) {
    u32 lineIndex;
    int i;
    MuMsg* msg = MuMsg::create(3, Heaps::MenuInstance, Heaps::MenuResource);
    unk40C = msg;
    msg->allocMsgBuf(0x100, 0x1F);
    msg->setMsgData(msgData);
    msg->attachScnMdlSimple(0, m_objs[Obj_Nameplate]->m_sceneModel, 0, 0.0625f);
    msg->setFontType(0, 1);
    for (i = 0; i < 9; i++) {
        lineIndex = i + 1;
        msg->attachScnMdlSimple(lineIndex, m_objs[16 + i]->m_sceneModel, 0, 0.0625f);
        msg->setFontType(lineIndex, 1);
    }
    for (i = 0; i < 9; i++) {
        u32 msgIndex = i + 10;
        msg->attachScnMdlSimple(msgIndex, m_objs[16 + i]->m_sceneModel, 1, 0.0625f);
        msg->setFontType(msgIndex, 1);
    }
    for (i = 0; i < 9; i++) {
        u32 msgIndex = i + 19;
        msg->attachScnMdlSimple(msgIndex, m_objs[16 + i]->m_sceneModel, 2, 0.0625f);
        msg->setFontType(msgIndex, 1);
    }
    msg->attachScnMdlSimple(0x1C, m_objs[27]->m_sceneModel, 0, 0.0625f);
    msg->setFontType(0x1C, 1);
    msg->setAlignMode(0x1C, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(0x1C, 28.0f);
    // MATCH-ONLY: the reference to the converted value changes only the order in which the registers are given out.
    MuObject* const& wifiObj = static_cast<MuObject*>(m_objs[37]);
    if (wifiObj) {
        msg->attachScnMdlSimple(0x1D, wifiObj->m_sceneModel, 0, 0.0625f);
        msg->setFontType(0x1D, 1);
        msg->attachScnMdlSimple(0x1E, wifiObj->m_sceneModel, 1, 0.0625f);
        msg->setFontType(0x1E, 1);
    }
}

void muSelCharPlayerArea::getDefName(char* name) {
    int nameNumber = unk1CC;
    int length;
    const char* message = unk40C->getMsgData(nameNumber > 0, &length);
    memcpy(name, message, length);
    char number[8];
    if (nameNumber > 0) sprintf(number, "%02d", nameNumber);
    else sprintf(number, "%2d", m_areaIdx + 1);
    strcpy(name + length, number);
}

// What dispWifiDispState shows for each state of the wifi conditions.
extern const int sWifiDispStates[8];

// Shows the area for the first time.
void muSelCharPlayerArea::initDisp() {
    int type = m_selCharTask->getSelCharType();
    bool isWifi;
    if (muSelCharTask::getSelCharTypeGroup(type) == 0 || muSelCharTask::getSelCharTypeGroup(type) == 1) {
        isWifi = false;
    } else {
        isWifi = true;
    }
    if (isWifi) {
        fn_800FD648(unk41C, m_scnGroup);
    }
    switch (_0) {
    case 0:
        initDispSelect();
        break;
    case 1:
        fn_800FD648(unk41C, m_scnGroup);
        unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
        unk434 = getWifiAID(&unk435);
        dispWifiMenuSeq(unk420Value, unk434, 1);
        {
            int seq = unk420Value;
            muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
            if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && !m_selCharTask->unk640 &&
                seq != 0) {
                wchar_t name[6];
                wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
                dispWifiFriendName(name, isTeamBattle(), m_teamColor);
            }
        }
        unk424 = false;
        if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && !m_selCharTask->unk640) {
            addObj(0x25);
            addObj(0x26);
            m_objs[0x26]->changeAnimN(1, 0x10, true, false);
            int state = sWifiDispStates[getWifiStateByWifiCond()];
            if (state == 0) {
                int selType = g_GameGlobal->m_selCharData->m_selCharType;
                if (static_cast<u32>(selType - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                    state = 1;
                }
            }
            dispWifiDispState(state);
        }
        break;
    case 2: {
        MuObject* entry = m_objs[35];
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, entry->m_sceneModel);
        entry->changeAnimN(0, 0x11, true, false);
        break;
    }
    }
}

// Shows the models of an area that a player can use, with what the area has picked.
void muSelCharPlayerArea::initDispSelect() {
    static const u8 sObjs[] = { 1, 2, 5, 6 };
    int kind1;
    int kind2;
    int kind3;
    int nameKind;
    int nameNo;
    int controlKind;
    const u8* obj;
    nw4r::g3d::ScnMdlExpand* group;
    obj = sObjs;
    int i = 0;
    group = m_baseMdlGroup;
    do {
        addToBaseMdl(*obj);
        i++;
        obj++;
    } while (i < 4);
    m_objs[Obj_Handicap]->setFrameVisible(1.0f);
    getHandiDispMode();
    dispHandi(m_handi);
    if (getHandiDispMode() == 1 || getHandiDispMode() == 2) {
        setHandiVisible(true);
    }
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, group);
    addObj(Obj_Nameplate);
    kind1 = m_playerKind;
    dispBaseMdlColor(kind1, isTeamBattle(), m_teamColor);
    dispBaseMdlAnim(m_playerKind != 0);
    dispPlayerNum(m_playerKind);
    dispMarkKind(m_charKind);
    kind2 = m_playerKind;
    dispMarkColor(kind2, isTeamBattle(), m_teamColor);
    dispNameEntryButtonVisible(m_playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    dispNameEntryButtonColor(isTeamBattle(), m_teamColor);
    dispPlayerKindButtonStyle(m_playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    kind3 = m_playerKind;
    dispPlayerKindButtonColor(kind3, isTeamBattle(), m_teamColor);
    nameKind = m_playerKind;
    nameNo = m_nameId;
    dispName(nameNo, nameKind, isTeamBattle(), m_teamColor);
    dispCpLevelVisible(m_playerKind);
    dispCpLevel(m_cpLevel);
    updateMeleeKind();
    controlKind = m_playerKind;
    dispControllerKind(controlKind, getControllerKind(), m_controllerNo);
    dispNumStar(unk1D8, m_playerKind);
    m_selCharCoin->updatePlayerKind();
    m_selCharHand->updatePlayerNo();
    m_selCharHand->updateColorNo();
    m_selCharHand->updateControllerNo();
}

u8 muSelCharPlayerArea::getWifiAID(u8* localPlayer) {
    u8 player;
    u8 aid = g_muWifiInterfaceTask->getPlayerArea(m_areaIdx, &player);
    if (aid == 0xFF) {
        player = 0xFF;
    }
    *localPlayer = player;
    return aid;
}

// Takes away what initDispSelect shows: nobody uses the area any more.
void muSelCharPlayerArea::removeSelect() {
    static const u8 sObjs[] = { 1, 2, 5, 6 };
    setPlayerKind(0);
    forceCloseList();
    nw4r::g3d::ScnMdlExpand* group = m_baseMdlGroup;
    const u8* obj = sObjs;
    for (int i = 0; i < 4; i++) {
        removeFromBaseMdl(*obj);
        obj++;
    }
    setHandiVisible(false);
    m_scnGroup->Remove(group);
    removeObj(Obj_Nameplate);
    dispNameEntryButtonVisible(0, g_GameGlobal->m_selCharData->m_selCharType);
    dispCpLevelVisible(0);
    updateMeleeKind();
    m_selCharCoin->updatePlayerKind();
    m_selCharHand->updatePlayerNo();
    m_selCharHand->updateColorNo();
    m_selCharHand->updateControllerNo();
}

// The two forms of Zelda and of Samus, and the Pokemon Trainer with his three Pokemon.
static const u8 sZeldaKinds[] = { 0x0E, 0x0F };
static const u8 sSamusKinds[] = { 0x03, 0x04 };
static const u8 sPokeKinds[] = { 0x1B, 0x1C, 0x1D, 0x1E };

int muSelCharPlayerArea::exchangePoke3ToGmCharKind(int poke) {
    return sPokeKinds[poke];
}

MuSelchkind muSelCharPlayerArea::exchangeCharKindDetail(MuSelchkind charKind) {
    switch (charKind) {
    case 14:
        charKind = static_cast<MuSelchkind>(sZeldaKinds[m_selectedZelda]);
        break;
    case 3:
        charKind = static_cast<MuSelchkind>(sSamusKinds[m_selectedSamus]);
        break;
    case 27:
        charKind = static_cast<MuSelchkind>(sPokeKinds[m_selectedPoke]);
        break;
    }
    return charKind;
}

// Picks the form of Zelda (Zelda or Sheik): the picture changes when the area has Zelda.
void muSelCharPlayerArea::setZeldas(int zelda) {
    int color;
    int playerKind;
    int charKind = m_charKind;
    m_selectedZelda = zelda;
    if (charKind == 14) {
        charKind = exchangeCharKindDetail(static_cast<MuSelchkind>(charKind));
        color = m_charColorNo;
        playerKind = m_playerKind;
        setCharPic(charKind, playerKind, color, isTeamBattle(), m_teamColor, m_teamSet);
    }
}

// Picks the Pokemon of the Pokemon Trainer (or the trainer himself).
void muSelCharPlayerArea::setPoke3(int poke) {
    int color;
    int playerKind;
    int charKind = m_charKind;
    m_selectedPoke = poke;
    if (charKind == 27) {
        charKind = exchangeCharKindDetail(static_cast<MuSelchkind>(charKind));
        color = m_charColorNo;
        playerKind = m_playerKind;
        setCharPic(charKind, playerKind, color, isTeamBattle(), m_teamColor, m_teamSet);
    }
}

// MATCH-ONLY: the limit lets the compiler inline changeNormalModeToWifiMode into its callers as in the original.
#pragma push
#pragma inline_max_auto_size(400)
void muSelCharPlayerArea::main() {
    u8 kind;
    u8 colorNo;
    switch (_0) {
    case 2:
        break;
    case 0:
        updateController();
        fn_800B9984(&m_menuController);
        charPicEffectMain();
        if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && m_playerKind == 2 &&
            fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx) != 0) {
            fn_800D7C0C(g_muWifiInterfaceTask, m_areaIdx, 0);
            changeNormalModeToWifiMode();
        }
        break;
    case 1:
        if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2) {
            wifiFriendMain();
        }
        if (!unk424) {
            int seq = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
            u8 localPlayer;
            u8 aid = getWifiAID(&localPlayer);
            if (unk420Value != seq || unk434 != aid || unk435 != localPlayer) {
                dispWifiMenuSeq(seq, aid, 0);
                unk420Value = seq;
                unk434 = aid;
                unk435 = localPlayer;
            }
            {
                muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
                if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && !m_selCharTask->unk640 &&
                seq != 0) {
                    wchar_t name[6];
                    wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
                    dispWifiFriendName(name, isTeamBattle(), m_teamColor);
                }
            }
        }
        fn_800FD8E0(unk41C);
        break;
    }
    if (--unk440 <= 0 && _0 == 0) {
        kind = unk444;
        if (kind != 0xFF) {
            colorNo = unk445;
            if (colorNo != 0xFF && (kind != unk446 || colorNo != unk447)) {
                scMemoryChange::requestPreloadCharacter(m_areaIdx, kind, colorNo);
                unk446 = kind;
                unk447 = colorNo;
                unk440 = 180;
            }
        }
    }
}
#pragma pop

const int sWifiDispStates[8] = { 0, 2, 3, 4, 5, 6, 7, 8 };

#pragma dont_inline on
// Reads the pad again and, after a short wait, shows the controller that is actually plugged in.
void muSelCharPlayerArea::updateController() {
    int read = 0;
    int nextKind = 4;
    int updated = 0;
    if (m_controllerNo >= 0) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
        if (pad.m_error == gfPadError::NONE) {
            nextKind = pad.m_controllerType;
            read = 1;
        }
    }
    if (getControllerKind() != 4) {
        if (read == 0) {
            if (--unk1E4 <= 0) {
                m_controllerKind = static_cast<gfPadType::PadType>(4);
                // The pad-read flag is finished, so the player kind stays in that register across the call.
                read = *(volatile int*)&m_playerKind;
                dispControllerKind(read, getControllerKind(), m_controllerNo);
            }
            updated = 1;
        }
    }
    if (updated == 0) {
        if (m_controllerKind != nextKind) {
            m_controllerKind = static_cast<gfPadType::PadType>(nextKind);
            read = *(volatile int*)&m_playerKind;
            dispControllerKind(read, getControllerKind(), m_controllerNo);
        }
        unk1E4 = 0xF;
    }
}
#pragma dont_inline reset

void muSelCharPlayerArea::wifiFriendMain() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (unk428 > 0 && --unk428 > 0) {
        return;
    }
    if (unk426Flag) {
        int permitted = wifi->isPermittedEntry(m_areaIdx);
        if (permitted == 1 || permitted == 2) {
            if (permitted == 1) {
                int entry = unk42C;
                unk41C->setWifiDispState(0);
                unk420Value = 0;
                removeObj(0x25);
                removeObj(0x26);
                removeObj(0x27);
                m_controllerNo = entry;
                if (entry >= 0) {
                    m_menuController.setControllerID(static_cast<u8>(entry));
                }
                initDispSelect();
                if (entry >= 0) {
                    muSelCharHand* hand = m_selCharHand;
                    hand->m_pos = hand->m_startPos;
                }
                _0 = 0;
                setPlayerKind(1);
                unk1D8 = 0;
                dispNumStar(0, m_playerKind);
                g_sndSystem->playSE(static_cast<SndID>(0x26), -1, 0, 0, -1);
            } else {
                dispWifiDispState(3);
                unk428 = 0x78;
                wifi->exitNodePlayer(m_areaIdx);
            }
            unk426Flag = false;
        }
    } else {
        int state = sWifiDispStates[getWifiStateByWifiCond()];
        if (state == 0) {
            int type = g_GameGlobal->m_selCharData->m_selCharType;
            if (static_cast<u32>(type - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                state = 1;
            }
        }
        if (state != unk430Value) {
            dispWifiDispState(state);
            if (state == 1) {
                g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
            }
        }
    }
}

// Shows the step of the Wi-Fi menu of the area on its panel, with the name of the friend in a friend battle.
// HYPOTHESIS: the parameter names (the last one is 1 at every call).
void muSelCharPlayerArea::dispWifiMenuSeq(int seq, u8 aid, int noSound) {
    int type;
    IfWifiprPlayer* player;
    muWifiInterfaceTask* wifi;
    player = unk41C;
    wifi = g_muWifiInterfaceTask;
    type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640) {
        bool visible = seq != 0;
        if (visible != getWifiFriendProfileNameVisible()) {
            setWifiFriendProfileNameVisible(visible);
        }
        if (visible) {
            wchar_t name[11];
            wifi->getAIDName(aid, name);
            dispWifiFriendProfileName(name);
            dispWifiFriendProfileNameBaseColor();
        }
    }
    switch (seq) {
    case 0:
        if (noSound) {
            player->setWifiDispState(1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
            player->setWifiDispState(5);
        }
        break;
    case 1:
        g_sndSystem->playSE(static_cast<SndID>(0x2051), -1, 0, 0, -1);
        player->setWifiDispState(2);
        break;
    case 2:
        player->setWifiDispState(3);
        break;
    case 3:
        player->setWifiDispState(4);
        break;
    case 4:
        player->setWifiDispState(6);
        break;
    }
}

// HYPOTHESIS: only the count of the friends held by the matching manager is used here.
struct SelCharMatchingHyp {
    char _pad[0x3408];
    int m_friendCount;
};
extern SelCharMatchingHyp* lbl_805A0434;

// The state that the wifi conditions give to the area (0 when the select screen is not the wifi one).
// HYPOTHESIS: the values are the states that dispWifiDispState shows.
int muSelCharPlayerArea::getWifiStateByWifiCond() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    int group = muSelCharTask::getSelCharTypeGroup(type);
    if (group != 2) {
        return 0;
    }
    if (unk428 > 0) {
        return 2;
    }
    if (unk426Flag) {
        return 1;
    }
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (!fn_800C9F14(wifi, m_areaIdx)) {
        return 0;
    }
    if (wifi->isExchangingFriendKey(m_areaIdx)) {
        return 5;
    }
    if (wifi->getFriendAIDIndex(m_areaIdx) >= 0) {
        return 5;
    }
    if (unk425) {
        return 4;
    }
    if (wifi->isRequestedExchangeFriendKey(m_areaIdx)) {
        return 7;
    }
    if (!wifi->isEnoughRoomForFriendList(m_areaIdx) || lbl_805A0434->m_friendCount >= 0x40) {
        return 6;
    }
    return 3;
}

void muSelCharPlayerArea::submitFriendApply() {
    g_muWifiInterfaceTask->requestExchangeFriendKey(m_areaIdx);
    unk425 = true;
}

void muSelCharPlayerArea::submitFriendCertify() {
    g_muWifiInterfaceTask->requestExchangeFriendKey(m_areaIdx);
}

// Leaves the entry mode: the area gets the pad that pressed, and the hand goes back to where it started.
void muSelCharPlayerArea::changeEntryModeToNormalMode(int controllerNo) {
    removeObj(0x23);
    setControllerNo(controllerNo);
    m_menuController.setControllerID((u8)controllerNo);
    initDispSelect();
    muSelCharHand* hand = m_selCharHand;
    hand->m_pos.m_x = hand->m_startPos.m_x;
    hand->m_pos.m_y = hand->m_startPos.m_y;
    hand->m_pos.m_z = hand->m_startPos.m_z;
    _0 = 0;
}

// Leaves the area of a player that is not online: the area shows the wifi panel.
// MATCH-ONLY: the limit lets the compiler inline changeNormalModeToWifiMode into its callers as in the original.
#pragma push
#pragma inline_max_auto_size(400)
void muSelCharPlayerArea::changeNormalModeToWifiMode() {
    muSelCharHand* hand = m_selCharCoin->m_hand;
    if (hand) {
        int areaIdx = m_areaIdx;
        if (hand->getPlayerNo() != areaIdx) {
            hand->m_selCharCoin = nullptr;
            hand->m_scale = 0.75f;
            hand->updateMtx();
            muSelCharHand* newHand = m_selCharHand;
            muSelCharCoin* coin = m_selCharCoin;
            newHand->m_selCharCoin = coin;
            if (!coin) {
                newHand->m_scale = 0.75f;
                newHand->updateMtx();
            } else {
                newHand->m_scale = 1.0f;
                newHand->updateMtx();
            }
            m_selCharCoin->setHand(m_selCharHand);
        }
    }
    removeSelect();
    m_controllerNo = -1;
    m_selCharHand->updateControllerNo();
    m_selCharCoin->getCursorObj()->m_sceneModel->DetachFromParent();
    unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
    unk434 = getWifiAID(&unk435);
    dispWifiMenuSeq(unk420Value, unk434, 1);
    {
        int seq = unk420Value;
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && !m_selCharTask->unk640 && seq != 0) {
            wchar_t name[6];
            wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
            dispWifiFriendName(name, isTeamBattle(), m_teamColor);
        }
    }
    unk424 = false;
    if (muSelCharTask::getSelCharTypeGroup(m_selCharTask->getSelCharType()) == 2 && !m_selCharTask->unk640) {
        addObj(0x25);
        addObj(0x26);
        m_objs[0x26]->changeAnimN(1, 0x10, true, false);
        int state = sWifiDispStates[getWifiStateByWifiCond()];
        if (state == 0) {
            int selType = g_GameGlobal->m_selCharData->m_selCharType;
            if (static_cast<u32>(selType - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                state = 1;
            }
        }
        dispWifiDispState(state);
    }
    setPlayerKind(0);
    _0 = 1;
}
#pragma pop

void muSelCharPlayerArea::wifiRequestPlayerEntry(int entry) {
    if (g_muWifiInterfaceTask->requestApproval(m_areaIdx)) {
        dispWifiDispState(2);
        unk42C = entry;
        unk426Flag = true;
    }
}

// A player leaves the area over wifi: the hand takes the coin back and the area closes. In a friend battle the
// panel then shows the friend again.
// MATCH-ONLY: the limit lets the compiler inline changeNormalModeToWifiMode into its callers as in the original.
#pragma push
#pragma inline_max_auto_size(400)
void muSelCharPlayerArea::wifiExitPlayer() {
    g_muWifiInterfaceTask->exitNodePlayer(m_areaIdx);
    changeNormalModeToWifiMode();
}
#pragma pop

// A computer takes the area over wifi: the entry models go away and the area becomes a computer.
void muSelCharPlayerArea::wifiCPUPlayerEntry() {
    g_muWifiInterfaceTask->setCpuPlayerArea(m_areaIdx, 1);
    unk41C->setWifiDispState(0);
    unk420Value = 0;
    removeObj(0x25);
    removeObj(0x26);
    removeObj(0x27);
    m_controllerNo = -1;
    initDispSelect();
    _0 = 0;
    setPlayerKind(2);
}

// The computer of the area leaves over wifi, the same way as a player.
// MATCH-ONLY: the limit lets the compiler inline changeNormalModeToWifiMode into its callers as in the original.
#pragma push
#pragma inline_max_auto_size(400)
void muSelCharPlayerArea::wifiExitCpuPlayer() {
    g_muWifiInterfaceTask->setCpuPlayerArea(m_areaIdx, 0);
    changeNormalModeToWifiMode();
}
#pragma pop

// Rumbles the controller of a player (with the rumble setting of the name of the player).
void muSelCharPlayerArea::rumbleController() {
    if (m_controllerNo < 0) {
        return;
    }
    if (m_playerKind != 1) {
        return;
    }
    startRumbleController__6muMenuFiii(m_controllerNo, 10, m_nameId);
}

// Sends the kind and the color of the character of the area, with its form, to the other players over wifi and keeps
// them for the preload.
void muSelCharPlayerArea::sendSystemCharKind() {
    int kind = m_charKind;
    switch (kind) {
    case 14:
        kind = sZeldaKinds[m_selectedZelda];
        break;
    case 3:
        kind = sSamusKinds[m_selectedSamus];
        break;
    case 27:
        kind = sPokeKinds[m_selectedPoke];
        break;
    }
    if (kind == 0x28) {
        return;
    }
    int color = m_charColorNo;
    if (kind == 0x29) {
        kind = unk410Value;
        color = unk414;
    }
    if (isTeamBattle()) {
        // The color of the characters for each color of the team.
        static const u8 sTeamCharColors[] = { 0, 1, 3 };
        color = getCharColorNo__6muMenuFiii(kind, sTeamCharColors[m_teamColor]);
    }
    if (kind == 0x1B) {
        kind = sPokeKinds[unk418];
    }
    if (_0 != 0) {
        return;
    }
    int gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(kind);
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::isSelCharTypeOnline(type) && gm != 0x3E) {
        fn_800CA498(g_muWifiInterfaceTask, m_areaIdx, gm, color);
    }
    if (gm == 0x3E) {
        return;
    }
    int fileNo = 0;
    int selKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(gm);
    int num = (selKind == 0x28) ? 1 : getNumCharColor__6muMenuFiii(selKind);
    if (color < num) {
        int selKind2 = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(gm);
        fileNo = (selKind2 == 0x28) ? 0 : getFighterColorFileNo__6muMenuFii(selKind2, color);
    }
    unk444 = gm;
    unk445 = fileNo;
}

// Sends the kind and the color of the character of the area to the system (and, online, to the other players),
// without the special forms that sendSystemCharKind resolves first.
// HYPOTHESIS: the parameter names; the last one asks for the scene of the system to be told as well.
void muSelCharPlayerArea::sendSystemCharKindDirect(int charKind, int color, int toScene) {
    u8 kind;
    u8 colorNo;
    int fileNo;
    int gm;
    if (_0 != 0) {
        return;
    }
    gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(charKind);
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::isSelCharTypeOnline(type) && gm != 0x3e) {
        fn_800CA498(g_muWifiInterfaceTask, m_areaIdx, gm, color);
    }
    if (gm == 0x3e) {
        return;
    }
    fileNo = 0;
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(gm);
    int num = (m == 0x28) ? 1 : getNumCharColor__6muMenuFiii(m);
    if (color < num) {
        int m2 = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(gm);
        fileNo = (m2 == 0x28) ? 0 : getFighterColorFileNo__6muMenuFii(m2, color);
    }
    unk444 = gm;
    unk445 = fileNo;
    if (toScene) {
        colorNo = fileNo;
        kind = gm;
        scMemoryChange::requestPreloadCharacter(m_areaIdx, kind, colorNo);
        unk446 = kind;
        unk447 = colorNo;
    }
}

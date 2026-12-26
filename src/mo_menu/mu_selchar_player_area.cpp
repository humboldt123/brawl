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

// The menu helpers take three integers; the callers pass only the first ones (see TIPS.md).
extern "C" int getNumCharColor__6muMenuFiii(int charKind);
extern "C" void startRumbleController__6muMenuFiii(int controller, int strength, int nameId);
extern "C" int getCharColorNo__6muMenuFiii(int charKind, int teamColor);
extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(int charKind);
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int charKind);
extern "C" int getFighterColorFileNo__6muMenuFii(int charKind, int color);

// Functions of the main.dol and of the scene module that have no header yet, with their names in the maps.
// Creates the texts of the area.
extern "C" void fn_10_114FC(muSelCharPlayerArea* self, void* msgData);
extern "C" int fn_800C9F14(muWifiInterfaceTask* self, int index);                               // getMeleeMenuSeq
extern "C" void fn_800CA498(muWifiInterfaceTask* self, int areaIdx, int charKind, int color);   // setCharKind
extern "C" void fn_800FD648(IfWifiprPlayer* self, nw4r::g3d::ScnGroup* scnGroup);               // startSelChar
extern "C" void fn_800FD8E0(IfWifiprPlayer* self);                                              // main

class scMemoryChange {
public:
    static void requestPreloadCharacter(int areaIdx, unsigned long charKind, unsigned long color);
};

// HYPOTHESIS: only the count of the friends held by the matching manager is used here.
struct SelCharMatchingHyp {
    char _pad[0x3408];
    int m_friendCount;
};
extern SelCharMatchingHyp* lbl_805A0434;

// The archive of the pictures of the characters.
static void* sCharPicArchive[2];

// Gives a coin to a hand (or takes it away): the hand is smaller without a coin.
static inline void setHandCoin(muSelCharHand* hand, muSelCharCoin* coin) {
    hand->m_selCharCoin = coin;
    if (coin == nullptr) {
        hand->m_scale = 0.75f;
        hand->updateMtx();
    } else {
        hand->m_scale = 1.0f;
        hand->updateMtx();
    }
}

// The kind of the select screen.
static inline int getSelectType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

// Whether the select screen is the one of a friend battle.
// HYPOTHESIS: group 2 of the kinds of the select screen.
static inline bool isFriendSelect() {
    return muSelCharTask::getSelCharTypeGroup(getSelectType()) == 2;
}

muSelCharPlayerArea* muSelCharPlayerArea::create(const InitData* data) {
    muSelCharPlayerArea* area = new (Heaps::MenuInstance) muSelCharPlayerArea;
    area->initProc(data);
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
    sCharPicArchive[0] = nullptr;
}

void muSelCharPlayerArea::setCharPicTexResArchive(void* archive) {
    sCharPicArchive[0] = archive;
}

nw4r::g3d::ResFile* muSelCharPlayerArea::getCharPicTexResFile(int charKind) {
    int stockKind = muMenu::exchangeMuSelchkind2MuStockchkind(charKind);
    int fileIndex = muMenu::exchangeGmCharacterKind2Something(stockKind);
    void* compressed = static_cast<gfArchive*>(sCharPicArchive[0])->getData(Data_Type_Misc, fileIndex, 0xFFFE);
    CXUncompressLZ(compressed, m_charPicData);
    DCFlushRange(m_charPicData, 0x40000);
    m_charPicRes = nw4r::g3d::ResFile(m_charPicData);
    nw4r::g3d::ResFile::Init(&m_charPicRes);
    return &m_charPicRes;
}

int muSelCharPlayerArea::getNumCharColor(int charKind) {
    return getNumCharColor__6muMenuFiii(charKind);
}

// Creates what the area shows, its coin and its hand.
void muSelCharPlayerArea::initProc(const InitData* data) {
    _0 = data->m_state;
    m_scnGroup = data->m_scnGroup;
    m_selCharTask = data->m_selCharTask;
    m_areaIdx = data->m_areaIdx;
    m_playerKind = data->m_playerKind;
    initCharKind(data->m_charKind);
    m_charColorNo = data->m_charColorNo;
    unk410Value = data->m_randomCharKind;
    unk414 = data->m_randomColorNo;
    unk418 = data->m_randomPoke;
    m_teamColor = data->m_teamColor;
    m_teamSet = data->m_teamSet;
    m_nameId = data->m_nameId;
    unk1CC = data->m_defNameNo;
    m_handi = data->m_handi;
    m_cpLevel = data->m_cpLevel;
    unk1D8 = data->m_numStar;
    m_controllerNo = data->m_controllerNo;
    if (m_controllerNo >= 0) {
        fn_800B96E8(&m_menuController, static_cast<u8>(m_controllerNo));
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
        m_controllerKind = static_cast<gfPadType::PadType>(pad.m_controllerType);
    }

    createCommonModel(data->m_commonRes, data->m_commonDrawPrio, data->m_nameDrawPrio);
    createNameModel(data->m_nameRes, data->m_nameDrawPrio);
    if (data->m_singleRes != nullptr) {
        createSingleModel(data->m_singleRes, data->m_commonDrawPrio);
    }
    if (data->m_wifiRes != nullptr) {
        createWifiModel(data->m_wifiRes, data->m_commonDrawPrio);
    }
    fn_10_114FC(this, data->m_msgData);
    bindCalcWorldFlag();
    m_charPicData = static_cast<nw4r::g3d::ResFileData*>(gfHeapManager::alloc(Heaps::MenuResource, 0x40000, 0x20));

    char name[0x20];
    getDefName(name);
    m_chrList.init(m_scnGroup, unk408Group, m_objs[Obj_ListBase], &m_objs[Obj_ListItems], &m_objs[Obj_ListEnds], 1, unk40C, name);
    int posNo = m_selCharTask->m_numPlayerAreas == 2 ? 4 : 0;
    m_nameEntry.init(m_scnGroup, data->m_nameEntryMdl, m_objs[Obj_EntryBase], &m_objs[Obj_EntrySets], m_objs[Obj_EntryCursor],
                     m_objs[Obj_EntryLine], 28, unk40C, posNo + m_areaIdx, false);

    muSelCharCoin::InitData coin;
    coin.m_resFile = data->m_commonRes;
    coin.m_scnGroup = data->m_handScnGroup;
    coin.m_pos.m_x = 0.0f;
    coin.m_pos.m_y = 0.0f;
    coin.m_nodeFrame = data->m_coinNodeFrame;
    coin.m_hand = nullptr;
    coin.m_playerArea = this;
    coin.m_cursorDrawPrio = data->m_cursorDrawPrio;
    coin.m_coinDrawPrio = data->m_coinDrawPrio;
    coin.m_effDrawPrio = data->m_effDrawPrio;
    m_selCharCoin = muSelCharCoin::create(&coin);

    muSelCharHand::InitData hand;
    hand.m_resFile = data->m_commonRes;
    hand.m_scnGroup = data->m_handScnGroup;
    hand.m_drawPrio = data->m_handDrawPrio;
    hand.m_pos.m_x = 0.0f;
    hand.m_pos.m_y = 0.0f;
    hand.m_playerArea = this;
    m_selCharHand = muSelCharHand::create(&hand);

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

// Creates the texts of the area: the name of the character, the three columns of the lines of the list, the name entry and the
// name of the friend.
static inline void attachFriendName(MuMsg* msg, MuObject* friendName) {
    if (friendName != nullptr) {
        msg->attachScnMdlSimple(29, friendName->m_sceneModel, 0, 0.0625f);
        msg->setFontType(29, 1);
        msg->attachScnMdlSimple(30, friendName->m_sceneModel, 1, 0.0625f);
        msg->setFontType(30, 1);
    }
}

extern "C" void fn_10_114FC(muSelCharPlayerArea* self, void* msgData) {
    int i;
    u32 index;
    MuMsg* msg = MuMsg::create(3, Heaps::MenuInstance, Heaps::MenuResource);
    self->unk40C = msg;
    msg->allocMsgBuf(0x100, 31);
    msg->setMsgData(msgData);
    msg->attachScnMdlSimple(0, self->m_objs[muSelCharPlayerArea::Obj_Nameplate]->m_sceneModel, 0, 0.0625f);
    msg->setFontType(0, 1);
    for (i = 0; i < 9; i++) {
        index = i + 1;
        msg->attachScnMdlSimple(index, self->m_objs[muSelCharPlayerArea::Obj_ListItems + i]->m_sceneModel, 0, 0.0625f);
        msg->setFontType(index, 1);
    }
    for (i = 0; i < 9; i++) {
        index = i + 10;
        msg->attachScnMdlSimple(index, self->m_objs[muSelCharPlayerArea::Obj_ListItems + i]->m_sceneModel, 1, 0.0625f);
        msg->setFontType(index, 1);
    }
    for (i = 0; i < 9; i++) {
        index = i + 19;
        msg->attachScnMdlSimple(index, self->m_objs[muSelCharPlayerArea::Obj_ListItems + i]->m_sceneModel, 2, 0.0625f);
        msg->setFontType(index, 1);
    }
    msg->attachScnMdlSimple(28, self->m_objs[muSelCharPlayerArea::Obj_EntryBase]->m_sceneModel, 0, 0.0625f);
    msg->setFontType(28, 1);
    msg->setAlignMode(28, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(28, 28.0f);
    attachFriendName(msg, self->m_objs[muSelCharPlayerArea::Obj_FriendName]);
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

// Shows the area for its state at the start of the screen.
void muSelCharPlayerArea::initDisp() {
    if (muSelCharTask::isSelCharTypeOnline(getSelectType())) {
        fn_800FD648(unk41C, m_scnGroup);
    }
    switch (_0) {
    case State_Normal:
        initDispSelect();
        break;
    case State_Wifi:
        fn_800FD648(unk41C, m_scnGroup);
        initDispWifi();
        break;
    case State_Entry: {
        MuObject* entry = m_objs[Obj_Entry];
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, entry->m_sceneModel);
        entry->changeAnimN(0, 0x11, true, false);
        break;
    }
    }
}

// Shows everything that an area with the select screen has.
void muSelCharPlayerArea::initDispSelect() {
    nw4r::g3d::ScnMdlExpand* base;
    int playerKind;
    const u8* obj;
    int lastKind;
    int nameId;
    int i;
    static const u8 sBaseObjs[] = { 1, 2, 5, 6 };
    base = m_baseMdlGroup;
    obj = sBaseObjs;
    for (i = 0; i < 4; i++) {
        addToBaseMdl(*obj);
        obj++;
    }
    m_objs[Obj_Handicap]->setFrameVisible(1.0f);
    getHandiDispMode();
    dispHandi(m_handi);
    if (getHandiDispMode() == 1 || getHandiDispMode() == 2) {
        setHandiVisible(true);
    }
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, base);
    addObj(Obj_Nameplate);
    playerKind = m_playerKind;
    dispBaseMdlColor(playerKind, isTeamBattle(), m_teamColor);
    dispBaseMdlAnim(m_playerKind != 0);
    dispPlayerNum(m_playerKind);
    dispMarkKind(m_charKind);
    playerKind = m_playerKind;
    dispMarkColor(playerKind, isTeamBattle(), m_teamColor);
    dispNameEntryButtonVisible(m_playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    dispNameEntryButtonColor(isTeamBattle(), m_teamColor);
    dispPlayerKindButtonStyle(m_playerKind, g_GameGlobal->m_selCharData->m_selCharType);
    playerKind = m_playerKind;
    dispPlayerKindButtonColor(playerKind, isTeamBattle(), m_teamColor);
    playerKind = m_playerKind;
    nameId = m_nameId;
    dispName(nameId, playerKind, isTeamBattle(), m_teamColor);
    dispCpLevelVisible(m_playerKind);
    dispCpLevel(m_cpLevel);
    updateMeleeKind();
    lastKind = m_playerKind;
    dispControllerKind(lastKind, getControllerKind(), m_controllerNo);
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

// Takes away everything that initDispSelect shows.
void muSelCharPlayerArea::removeSelect() {
    static const u8 sBaseObjs[] = { 1, 2, 5, 6 };
    setPlayerKind(0);
    forceCloseList();
    nw4r::g3d::ScnMdlExpand* base = m_baseMdlGroup;
    const u8* obj = sBaseObjs;
    for (int i = 0; i < 4; i++) {
        removeFromBaseMdl(*obj);
        obj++;
    }
    setHandiVisible(false);
    m_scnGroup->Remove(base);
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
static const u8 sZeldaKinds[] = { Selch_Zelda, Selch_Sheik };
static const u8 sSamusKinds[] = { Selch_Samus, Selch_SZeroSuit };
static const u8 sPokeKinds[] = { Selch_PokeTrainer, Selch_PokeLizardon, Selch_PokeZenigame, Selch_PokeFushigisou };

u8 muSelCharPlayerArea::exchangePoke3ToGmCharKind(int poke) {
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

void muSelCharPlayerArea::main() {
    u8 kind;
    u8 color;
    switch (_0) {
    case State_Normal:
        updateController();
        fn_800B9984(&m_menuController);
        charPicEffectMain();
        if (isFriendSelect() && m_playerKind == 2 && fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx)) {
            // A player over wifi takes the place of the computer.
            wifiExitCpuPlayer();
        }
        break;
    case State_Wifi:
        if (isFriendSelect()) {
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
            dispWifiFriend(seq);
        }
        fn_800FD8E0(unk41C);
        break;
    case State_Entry:
        break;
    }

    // The character that is picked is loaded ahead, at most every three seconds.
    if (--unk440 <= 0 && _0 == State_Normal) {
        kind = unk444;
        if (kind != 0xFF) {
            color = unk445;
            if (color != 0xFF && (kind != unk446 || color != unk447)) {
                scMemoryChange::requestPreloadCharacter(m_areaIdx, kind, color);
                unk446 = kind;
                unk447 = color;
                unk440 = 180;
            }
        }
    }
}

// The dispWifiDispState state for each state of the wifi conditions.
static const int sWifiDispStates[] = { 0, 2, 3, 4, 5, 6, 7, 8 };

// Shows the name of the friend on the area when a player of the friend battle is there.
inline void muSelCharPlayerArea::dispWifiFriend(int seq) {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (isFriendSelect() && !m_selCharTask->unk640 && seq) {
        wchar_t name[6];
        wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
        dispWifiFriendName(name, isTeamBattle(), m_teamColor);
    }
}

// The dispWifiDispState state of the wifi conditions. The master of the game can let a player into an empty area.
inline int muSelCharPlayerArea::getWifiDispState() {
    int state = sWifiDispStates[getWifiStateByWifiCond()];
    if (state == 0) {
        int type = g_GameGlobal->m_selCharData->m_selCharType;
        if (static_cast<u32>(type - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
            state = 1;
        }
    }
    return state;
}

// Shows an area that waits for a player over wifi: the panel of the menu, the name of the friend and the buttons.
inline void muSelCharPlayerArea::initDispWifi() {
    unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
    unk434 = getWifiAID(&unk435);
    dispWifiMenuSeq(unk420Value, unk434, 1);
    dispWifiFriend(unk420Value);
    unk424 = false;
    if (isFriendSelect() && !m_selCharTask->unk640) {
        addObj(Obj_FriendName);
        addObj(Obj_WifiCommand);
        m_objs[Obj_WifiCommand]->changeAnimN(1, 0x10, true, false);
        dispWifiDispState(getWifiDispState());
    }
}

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
                // MATCH-ONLY: the flag is used again for the player kind (100; 99.85 with a variable of its own).
                read = m_playerKind;
                dispControllerKind(read, getControllerKind(), m_controllerNo);
            }
            updated = 1;
        }
    }
    if (updated == 0) {
        if (m_controllerKind != nextKind) {
            m_controllerKind = static_cast<gfPadType::PadType>(nextKind);
            // MATCH-ONLY: the same.
            read = m_playerKind;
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
        int state = getWifiDispState();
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

// The state that the wifi conditions give to the area (0 when the select screen is not the wifi one).
// HYPOTHESIS: the values are the states that dispWifiDispState shows.
int muSelCharPlayerArea::getWifiStateByWifiCond() {
    if (!isFriendSelect()) {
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

inline void muSelCharPlayerArea::returnCoin() {
    muSelCharHand* hand = m_selCharCoin->m_hand;
    if (hand != nullptr) {
        int areaIdx = m_areaIdx;
        int playerNo = hand->getPlayerNo();
        if (playerNo != areaIdx) {
            setHandCoin(hand, nullptr);
            setHandCoin(m_selCharHand, m_selCharCoin);
            m_selCharCoin->setHand(m_selCharHand);
        }
    }
}

// The area waits for a player over wifi: the coin goes back to the hand of the area and the select screen of the area closes.
// In a friend battle the panel then shows the friend again.
void muSelCharPlayerArea::changeNormalModeToWifiMode() {
    returnCoin();
    removeSelect();
    m_controllerNo = -1;
    m_selCharHand->updateControllerNo();
    m_selCharCoin->getCursorObj()->m_sceneModel->DetachFromParent();
    initDispWifi();
    setPlayerKind(0);
    _0 = State_Wifi;
}

void muSelCharPlayerArea::wifiRequestPlayerEntry(int entry) {
    if (g_muWifiInterfaceTask->requestApproval(m_areaIdx)) {
        dispWifiDispState(2);
        unk42C = entry;
        unk426Flag = true;
    }
}

// A player leaves the area over wifi.
void muSelCharPlayerArea::wifiExitPlayer() {
    g_muWifiInterfaceTask->exitNodePlayer(m_areaIdx);
    changeNormalModeToWifiMode();
}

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

// The computer of the area leaves over wifi.
void muSelCharPlayerArea::wifiExitCpuPlayer() {
    g_muWifiInterfaceTask->setCpuPlayerArea(m_areaIdx, 0);
    changeNormalModeToWifiMode();
}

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

// The file of the color of a character (0 for a color that the character does not have).
static inline int getColorFileNo(int gmCharKind, int color) {
    int fileNo = 0;
    int charKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gmCharKind);
    int numColor = charKind == Selch_SelectNone ? 1 : getNumCharColor__6muMenuFiii(charKind);
    if (color < numColor) {
        int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gmCharKind);
        fileNo = kind == Selch_SelectNone ? 0 : getFighterColorFileNo__6muMenuFii(kind, color);
    }
    return fileNo;
}

// Sends the kind and the color of an area with the select screen to the system (and, online, to the other players).
inline void muSelCharPlayerArea::setSystemCharKind(int charKind, int color) {
    if (_0 != State_Normal) {
        return;
    }
    int gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(charKind);
    if (muSelCharTask::isSelCharTypeOnline(getSelectType()) && gm != 0x3e) {
        fn_800CA498(g_muWifiInterfaceTask, m_areaIdx, gm, color);
    }
    if (gm != 0x3e) {
        int fileNo = getColorFileNo(gm, color);
        unk444 = gm;
        unk445 = fileNo;
    }
}

// Sends the character of the area to the system (and, online, to the other players), with the form of Zelda, Samus or the
// Pokemon and the color of the team.
void muSelCharPlayerArea::sendSystemCharKind() {
    static const u8 sTeamColors[] = { 0, 1, 3 };
    int charKind = exchangeCharKindDetail(m_charKind);
    if (charKind == Selch_SelectNone) {
        return;
    }
    int color = m_charColorNo;
    if (charKind == Selch_Random) {
        charKind = unk410Value;
        color = unk414;
    }
    if (isTeamBattle()) {
        color = getCharColorNo__6muMenuFiii(charKind, sTeamColors[m_teamColor]);
    }
    if (charKind == Selch_PokeTrainer) {
        charKind = exchangePoke3ToGmCharKind(unk418);
    }
    setSystemCharKind(charKind, color);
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
    gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(charKind);
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::isSelCharTypeOnline(type) && gm != 0x3e) {
        fn_800CA498(g_muWifiInterfaceTask, m_areaIdx, gm, color);
    }
    if (gm == 0x3e) {
        return;
    }
    fileNo = 0;
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
    int num = (m == 0x28) ? 1 : getNumCharColor__6muMenuFiii(m);
    if (color < num) {
        m = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
        fileNo = (m == 0x28) ? 0 : getFighterColorFileNo__6muMenuFii(m, color);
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

#define MU_SELCHAR_UNIT_DECLS
#include <gf/gf_archive.h>
#include <gm/gm_global.h>
#include <gm/gm_set_rule.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mt/mt_prng.h>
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
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <string.h>
#include <gf/gf_pad_system.h>
#include <stdio.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <mu/mu_notice_wnd.h>
#include <nt/network.h>
#include <nw4r/g3d/g3d_scnroot.h>

// The menu helpers take three integers; this unit passes only the first one (see TIPS.md).
extern "C" int exchangeMuSelchkindToMuCharKind__6muMenuFiii(int selchKind);
extern "C" void setCharRefered__6muMenuFiii(int charKind);
extern "C" int getNumCharColor__6muMenuFiii(int charKind);

muSelCharCBCalcWorld::muSelCharCBCalcWorld() {
    m_calcWorldDone = false;
    m_next = nullptr;
}

int muSelCharTask::getSelCharType() {
    return g_GameGlobal->m_selCharData->m_selCharType;
}

// The handicap setting of the rules.
int muSelCharTask::getGlobalHandiType() {
    return g_GameGlobal->m_setRule->m_handicap;
}

void muSelCharTask::setHomerunRule(int rule) {
    m_homerunRule = rule;
}

void muSelCharTask::setKumiteType(int type) {
    m_kumiteType = type;
}

void muSelCharTask::setQueueMeleeDropRule(int rule) {
    m_queueMeleeDropRule = rule;
}

bool muSelCharTask::isTeamBattle() {
    return m_isTeamBattle;
}

muSelCharPlayerArea* muSelCharTask::getPlayerArea(int areaIdx) {
    return m_selCharPlayerAreas[areaIdx];
}

int muSelCharTask::getRuleNumStock() {
    return m_ruleNumStock;
}

int muSelCharTask::getHomerunRule() {
    return m_homerunRule;
}

int muSelCharTask::getKumiteType() {
    return m_kumiteType;
}

int muSelCharTask::getQueueMeleeDropRule() {
    return m_queueMeleeDropRule;
}

int muSelCharTask::getDifficulty() {
    return m_difficulty;
}

// The rules that the screen starts with: the ones of the Wi-Fi rules master, or the ones of the global rules.
void muSelCharTask::getDefaultRuleFromGlobal() {
    gmSelCharData* selCharData = g_GameGlobal->m_selCharData;
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    m_unk5D0 = false;
    if (getSelCharType() == 2) {
        switch (g_GameGlobal->m_setRule->m_spMeleeSetting1) {
        case 2:
            m_unk5D0 = true;
            break;
        case 1:
            unk5D1 = true;
            break;
        }
    }
    if (getSelCharTypeGroup(getSelCharType()) == 2) {
        u8 aid;
        int timeMax;
        muWifiInterfaceTask& wifi = *g_muWifiInterfaceTask;
        int master = wifi.unkFCA_b5;
        if (!master) {
            aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            u8 masterAid = wifi.getRuleMasterAID();
            master = masterAid == aid;
        }
        if (!master && selCharData->unk6 == 0) {
            // HYPOTHESIS: the four bytes of the Wi-Fi rules (rule, unused, time, stocks).
            u8 rule[4];
            g_muWifiInterfaceTask->getSelCharGameRule(rule, true);
            if (getSelCharType() == 0x12) {
                unk5D4 = 0;
            } else {
                unk5D4 = (rule[0] >> 6) & 3;
            }
            timeMax = getRuleTimeMax();
            int timeMin = getRuleTimeMin();
            int time = rule[2];
            time = time > timeMin ? time : timeMin;
            unk5D8 = time < timeMax ? time : timeMax;
            m_ruleNumStock = rule[3];
            return;
        }
    }
    unk5D4 = setRule->m_ruleByte;
    unk5D8 = setRule->m_timeMinutes;
    if (getSelCharType() == 4) {
        m_ruleNumStock = selCharData->unk2E_b4;
    } else {
        m_ruleNumStock = setRule->m_stockCount;
    }
}

void muSelCharTask::ruleCall() {
    SndID sound = (SndID)0x202B;
    switch (unk5D4) {
    case 0:
        sound = (SndID)0x202B;
        break;
    case 1:
        sound = (SndID)0x202D;
        break;
    case 2:
        sound = (SndID)0x202C;
        break;
    }
    g_sndSystem->playSEwithFixEffect(sound, 1.0f, 1.0f);
}

void muSelCharTask::sendWifiGameRule(bool force, bool send) {
    __typeof__(unk637) rule;
    memset(&rule, 0, sizeof(rule));
    rule.unk0_6 = unk5D4;
    rule.unk0_4 = m_handiMode;
    rule.unk0_2 = m_isTeamBattle != 0;
    rule.unk2 = unk5D8;
    rule.unk3 = m_ruleNumStock;
    rule.unk1_5 = m_kumiteType;
    rule.unk1_4 = m_homerunRule;
    if (force || memcmp(&rule, &unk637, sizeof(rule)) != 0) {
        g_muWifiInterfaceTask->setSelCharGameRule(&rule, send);
        unk637 = rule;
    }
}

extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFi(int charKind);

// Leaves the choices of the players and the rules of the screen for the battle and for the next visit.
void muSelCharTask::setToGlobal() {
    static const u32 sRandomMask[] = { 0x60, 0x60, 0x80000, 0x10 };
    gmSelCharData* selCharData = g_GameGlobal->m_selCharData;
    selCharData->unk33 = m_isTeamBattle != 0;
    wchar_t name[6];
    int charKinds[4];
    int colors[4];
    int state;
    int i;
    int charKind;
    int color;
    u16 unk2;
    int j;
    muSelCharPlayerArea* area;
    for (i = 0; i < m_numPlayerAreas; i++) {
        area = getPlayerArea(i);
        charKinds[i] = 0x28;
        colors[i] = -1;
        if (area->_0 == 2) {
            selCharData->m_playersInitData[i].m_state = 3;
            continue;
        }
        charKind = area->exchangeCharKindDetail(area->m_charKind);
        color = area->m_charColorNo;
        bool isRandom = false;
        if (area->m_selCharCoin->m_hand != nullptr) {
            isRandom = true;
            charKind = 0x29;
        } else {
            switch (charKind) {
            case 3:
                if (area->m_playerKind != 0 && area->m_controllerNo >= 0) {
                    gfPadStatus pad;
                    g_gfPadSystem->getSysPadStatus(area->m_controllerNo, &pad);
                    bool isHeld;
                    if (pad.m_error == 0 && (pad.m_buttonsCurrentFrame2.bits & sRandomMask[pad.m_controllerType])) {
                        isHeld = true;
                    } else {
                        isHeld = false;
                    }
                    if (isHeld) {
                        charKind = 4;
                    }
                }
                break;
            case 0x29:
                isRandom = true;
                break;
            }
        }
        selCharData->m_areas[i].m_charKind = charKind;
        if (isRandom) {
            charKind = area->unk410Value;
            color = area->unk414;
            bool used;
            for (j = 0; j < i; j++) {
                if (isSameChar(charKind, charKinds[j]) && color == colors[j]) {
                    used = true;
                    goto check;
                }
            }
            used = false;
        check:
            if (used) {
                for (color = 0; color < getNumCharColor__6muMenuFiii(charKind); color++) {
                    bool usedColor;
                    for (j = 0; j < i; j++) {
                        if (isSameChar(charKind, charKinds[j]) && color == colors[j]) {
                            usedColor = true;
                            goto checkColor;
                        }
                    }
                    usedColor = false;
                checkColor:
                    if (!usedColor) {
                        break;
                    }
                }
                if (color >= getNumCharColor__6muMenuFiii(charKind)) {
                    color = 0;
                }
            }
            setCharRefered__6muMenuFiii(exchangeMuSelchkindToMuCharKind__6muMenuFiii(charKind));
        }
        charKinds[i] = charKind;
        colors[i] = color;
        if (charKind == 0x1B) {
            charKind = muSelCharPlayerArea::exchangePoke3ToGmCharKind(area->unk418);
        }
        selCharData->m_playersInitData[i].m_characterKind = exchangeMuSelchkind2GmCharacterKind__6muMenuFi(charKind);
        if (m_isTeamBattle) {
            int teamColorNo;
            if (charKind == 0x15 && area->m_teamSet) {
                teamColorNo = muMenu::findCharTeamColorNo(0x15, area->m_teamColor, 6);
            } else {
                teamColorNo = muMenu::findCharTeamColorNo(charKind, area->m_teamColor, 0);
            }
            color = teamColorNo;
        }
        selCharData->m_playersInitData[i].m_colorFileNo = color;
        if (area->m_playerKind != 0) {
            area->sendSystemCharKindDirect(charKind, color, 1);
        }
        switch (area->m_playerKind) {
        case 0:
            state = 3;
            unk2 = 0;
            break;
        case 2:
            state = 1;
            unk2 = 0;
            break;
        case 1:
            state = 0;
            unk2 = area->unk1D8;
            break;
        }
        selCharData->m_playersInitData[i].m_state = state;
        selCharData->m_areas[i].m_unk2 = unk2;
        switch (area->getHandiDispMode()) {
        case 1:
            selCharData->m_playersInitData[i].m_handicap = area->m_handi * 10;
            break;
        case 2:
            if (area->m_handi == 0) {
                selCharData->m_playersInitData[i].m_hitPointMax = 1;
            } else {
                selCharData->m_playersInitData[i].m_hitPointMax = area->m_handi * 10;
            }
            break;
        }
        selCharData->m_playersInitData[i].m_teamNo = area->m_teamColor;
        selCharData->m_playersInitData[i].m_cpuRank = area->m_cpLevel;
        selCharData->m_playersInitData[i].m_stockCount = m_ruleNumStock;
        int nameIdx = area->m_nameId;
        if (nameIdx < 0) {
            nameIdx = 0x78;
        }
        selCharData->m_playersInitData[i].m_nameIndex = nameIdx;
        memset(name, 0, sizeof(name));
        if (area->m_nameId >= 0) {
            g_GameGlobal->getNameUTF16(area->m_nameId, name);
        } else {
            int number = area->unk1CC;
            if (number > 0) {
                char text[28];
                int size;
                memcpy(text, m_highScoreMsg->getMsgData(1, &size), size);
                sprintf(text + size, "%02d", number);
                Message::utf8to16(name, text);
            }
        }
        memcpy(selCharData->m_playersInitData[i].m_name, name, sizeof(name));
        selCharData->m_playersInitData[i].m_controllerNo = area->m_controllerNo + 1;
        bool rumble;
        if (area->m_nameId >= 0) {
            rumble = g_GameGlobal->getNameRumbleSwitch(area->m_nameId);
        } else if (area->m_controllerNo >= 0) {
            rumble = g_GameGlobal->getRumbleSetting(area->m_controllerNo);
        } else {
            rumble = false;
        }
        selCharData->m_playersInitData[i].m_0x1B_6 = rumble;
    }
    for (; i < 7; i++) {
        selCharData->m_playersInitData[i].m_state = 3;
    }
    gmSelCharData* data = g_GameGlobal->m_selCharData;
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    if ((int)data->m_selCharType == 4) {
        data->unk2E_b4 = m_ruleNumStock;
    } else if ((int)setRule->m_ruleByte == 1) {
        setRule->m_stockCount = m_ruleNumStock;
    } else {
        setRule->m_timeMinutes = unk5D8;
    }
    int type = getSelCharType();
    bool isHomerun;
    if (type == 8 || type == 14) {
        isHomerun = true;
    } else {
        isHomerun = false;
    }
    if (isHomerun) {
        selCharData->m_homerunRule = m_homerunRule;
    }
    type = getSelCharType();
    bool isKumite;
    if (type == 9 || type == 13) {
        isKumite = true;
    } else {
        isKumite = false;
    }
    if (isKumite) {
        selCharData->m_kumiteType = m_kumiteType;
    }
    if (getSelCharType() == 1) {
        selCharData->m_queueMeleeDropRule = m_queueMeleeDropRule;
    }
    type = getSelCharType();
    bool hasLevel;
    if (type == 4 || type == 5 || type == 6 || type == 7 || type == 15) {
        hasLevel = true;
    } else {
        hasLevel = false;
    }
    if (hasLevel) {
        selCharData->unk2E_b7 = m_difficulty;
    }
    selCharData->m_isDecided = true;
}

// A player that took the character and the color of a player of an area before its own gets the next color.
void muSelCharTask::changeDuplicateCharColor() {
    for (int i = m_numPlayerAreas - 1; i > 0; i--) {
        int kinds[4];
        int colors[4];
        int num;
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        if (area->_0 == 0 && area->m_playerKind != 0) {
            int charKind = area->m_charKind;
            if (charKind != 0x28 && charKind != 0x29) {
                num = 0;
                for (int j = i - 1; j >= 0; j--) {
                    if (i != j) {
                        if (m_selCharPlayerAreas[j]->_0 == 0 && m_selCharPlayerAreas[j]->m_playerKind != 0 &&
                            m_selCharPlayerAreas[j]->m_charKind != 0x28 && m_selCharPlayerAreas[j]->m_charKind != 0x29) {
                            kinds[num] = m_selCharPlayerAreas[j]->m_charKind;
                            colors[num] = m_selCharPlayerAreas[j]->m_charColorNo;
                            num++;
                        }
                    }
                }
                int color = area->m_charColorNo;
                bool same;
                for (int k = 0; k < num; k++) {
                    if (isSameChar(charKind, kinds[k]) && color == colors[k]) {
                        same = true;
                        goto check;
                    }
                }
                same = false;
            check:
                if (same) {
                    area->incCharColorNo();
                }
            }
        }
    }
}

// The characters that share one picture (the Pokemon of the trainer, the two Ice Climbers ...) count as one.
bool muSelCharTask::isSameChar(int charKind1, int charKind2) {
    int trainerKinds[4] = { 0x1B, 0x1C, 0x1D, 0x1E };
    int kinds14[2] = { 0xE, 0xF };
    int kinds3[2] = { 3, 4 };
    int kinds[2] = { charKind1, charKind2 };
    for (int i = 0; i < 2; i++) {
        int j;
        bool found = false;
        for (j = 0; j < 4 && !found; j++) {
            if (kinds[i] == trainerKinds[j]) {
                kinds[i] = 0x1B;
                found = true;
            }
        }
        for (j = 0; j < 2 && !found; j++) {
            if (kinds[i] == kinds14[j]) {
                kinds[i] = 0xE;
                found = true;
            }
        }
        for (j = 0; j < 2 && !found; j++) {
            if (kinds[i] == kinds3[j]) {
                kinds[i] = 3;
                found = true;
            }
        }
    }
    return kinds[0] == kinds[1];
}

int muSelCharTask::isEntried2P() {
    return m_isEntried2P;
}

muSelCharCoin* muSelCharTask::getCoin(int areaIdx) {
    return m_selCharPlayerAreas[areaIdx]->m_selCharCoin;
}

muSelCharHand* muSelCharTask::getHand(int areaIdx) {
    return m_selCharPlayerAreas[areaIdx]->m_selCharHand;
}

int muSelCharTask::getRuleTaskState() {
    return m_ruleTaskState;
}

void muSelCharTask::setDifficulty(int difficulty) {
    m_difficulty = difficulty;
}

int muSelCharTask::isTeamBattleTouch() {
    return m_teamBattleTouch;
}

int muSelCharTask::getMaxDiff() {
    return m_maxDiff;
}

void muSelCharCBCalcWorld::ExecCallback_DRAW_XLU(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    if (m_next) {
        m_next->ExecCallback_DRAW_XLU(timing, obj, param, info);
    }
}

void muSelCharCBCalcWorld::ExecCallback_DRAW_OPA(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    if (m_next) {
        // BUG: the opaque draw is passed on as the translucent draw of the next callback (the call to DRAW_OPA does not match).
        m_next->ExecCallback_DRAW_XLU(timing, obj, param, info);
    }
}

void muSelCharCBCalcWorld::ExecCallback_CALC_VIEW(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    if (m_next) {
        m_next->ExecCallback_CALC_VIEW(timing, obj, param, info);
    }
}

void muSelCharCBCalcWorld::ExecCallback_CALC_MAT(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    if (m_next) {
        m_next->ExecCallback_CALC_MAT(timing, obj, param, info);
    }
}

void muSelCharCBCalcWorld::ExecCallback_CALC_WORLD(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    if (m_next) {
        m_next->ExecCallback_CALC_WORLD(timing, obj, param, info);
    }
    if (timing == nw4r::g3d::ScnObj::CALLBACK_TIMING_C) {
        m_calcWorldDone = true;
    }
}

// The area of the player whose hand holds the number of a rule (-1: none).
int muSelCharTask::findRuleNumHoldPlayer() {
    for (int i = 0; i < m_numPlayerAreas; i++) {
        if (m_selCharPlayerAreas[i]->m_selCharHand->m_mode == 4) {
            return i;
        }
    }
    return -1;
}

// HYPOTHESIS: the priorities of the coins are read and not used (the order is not changed any more).
void muSelCharTask::arrangeCoinPrio(int areaIdx) {
    for (int i = 0; i < m_numPlayerAreas; i++) {
        if (m_selCharPlayerAreas[i]->m_playerKind != 0) {
            m_selCharPlayerAreas[i]->m_selCharCoin->getCoinDrawPrio();
        }
    }
}

extern "C" const muSelCharTypeData* getSelCharTypeData__13muSelCharTaskFi(int);

int muSelCharHand::getMode(int* arg) {
    if (arg) {
        *arg = m_modeArg;
    }
    return m_mode;
}

muSelCharTask::muSelCharTask() :
    gfTask("muSelCharTask", Category_Menu, 0xF, 8, true), unk40(0), m_texResFile(nullptr), unk68(nullptr),
    m_scnGroup(nullptr), m_charListNum(0) {
    unk5C0 = 0;
    m_highScoreMsg = nullptr;
    m_isTeamBattle = false;
    m_teamBattleTouch = 0;
    m_handiMode = 0;
    m_unk5D0 = false;
    unk5D1 = false;
    unk5D4 = 0;
    unk5D8 = 0;
    m_ruleNumStock = 0;
    m_difficulty = 0;
    m_maxDiff = 5;
    m_readyState = 0;
    m_readyButtonPointed = 0;
    unk5F0 = 0;
    unk5F4 = 0;
    unk5F8 = 0;
    m_isEntried2P = 0;
    m_homerunRule = 0;
    m_kumiteType = 0;
    unk60C = nullptr;
    unk614 = nullptr;
    unk618 = 0;
    unk61C = 0;
    m_queueMeleeDropRule = 0;
    m_ruleArchive = nullptr;
    m_panelCtrl = nullptr;
    m_ruleTask = nullptr;
    m_ruleTaskState = 0;
    m_ruleControlEnable = 1;
    unk635Byte = 0;
    unk636Byte = 0;
    unk63C = 0xB4;
    unk640 = false;
    unk644 = 0;
    unk64C = 0;
    unk650 = 0;
    unk2C_b1 = false;
    for (int i = 0; i < num_player_areas; i++) {
        m_selCharPlayerAreas[i] = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        unk54[i] = nullptr;
    }
    for (int i = 0; i < 50; i++) {
        m_charList[i] = 0;
    }
    for (int i = 0; i < 56; i++) {
        m_allExpands[i] = nullptr;
    }
    for (int i = 0; i < Obj_Num; i++) {
        m_objs[i] = nullptr;
    }
    memset(&unk637, 0, sizeof(unk637));
}

muSelCharTask* muSelCharTask::create(void* data) {
    muSelCharTask* task = new ((HeapType)0x2A) muSelCharTask;
    task->initProc(static_cast<const scSelCharParam*>(data));
    return task;
}

extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int maxChildren);
extern mtRand lbl_805A0420;

// Makes the area of a player with what the player had chosen when the screen was left.
void muSelCharTask::initPlayerArea(int areaIdx, const scSelCharParam* data, int controllerNo) {
    gmSelCharData* selCharData = g_GameGlobal->m_selCharData;
    muSelCharPlayerArea::InitData init;
    nw4r::g3d::ScnGroup* group = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), nullptr, 0x28);
    init.m_commonResFile = data->m_data0;
    init.m_nameResFile = static_cast<nw4r::g3d::ResFile*>(data->m_data2);
    init.m_singleResFile = data->m_data4;
    init.m_wifiResFile = data->m_data6;
    init.m_scnGroup = group;
    init.m_handScnGroup = m_scnGroup;
    init.m_areaIdx = areaIdx;
    init.m_priority = 0xC;
    init.m_listPriority = 0x50;
    init.m_selCharTask = this;
    init.m_coinNodeFrame = getFaceSize();
    init.m_coinDrawPrio = 0x5A;
    init.m_coinCursorDrawPrio = areaIdx + 0x4A;
    init.m_coinEffDrawPrio = 0x62;
    init.m_handDrawPrio = areaIdx + 0x63;
    init.m_msgData = data->m_data9;
    init.m_nameEntryMdl = m_allExpands[1];
    // What a random character turns into.
    int max = m_charListNum - 1;
    init.unk34 = m_charList[static_cast<int>(max * lbl_805A0420.mtRand::randf())];
    if (getSelCharType() == 0x11) {
        init.unk38 = 0;
    } else {
        int numColor = getNumCharColor__6muMenuFiii(init.unk34);
        init.unk38 = static_cast<int>(numColor * lbl_805A0420.mtRand::randf());
    }
    init.unk3C = static_cast<int>(3.0f * lbl_805A0420.mtRand::randf()) + 1;
    if (areaIdx == 1 && getSelCharType() == 10) {
        init.m_controllerNo = -1;
    } else {
        init.m_controllerNo = controllerNo;
    }

    gmPlayerInitData* player = &selCharData->m_playersInitData[areaIdx];
    int type = getSelCharType();
    int playerKind;
    if (isSelCharTypeOnline(type)) {
        if (areaIdx == 0) {
            playerKind = 1;
        } else if (player->m_state == 0) {
            playerKind = 1;
        } else {
            playerKind = 0;
        }
    } else if (getSelCharTypeGroup(type) == 1) {
        if (areaIdx == 1 && type == 10) {
            playerKind = 2;
        } else {
            playerKind = 1;
        }
    } else {
        switch (player->m_state) {
        case 0:
            playerKind = 1;
            break;
        case 1:
            playerKind = 2;
            break;
        default:
            playerKind = 0;
            break;
        }
    }
    init.m_playerKind = playerKind;

    int charKind = selCharData->m_areas[areaIdx].m_charKind;
    if (areaIdx == 1 && getSelCharType() == 10 && charKind == 0x28) {
        int max = m_charListNum - 1;
        init.m_charKind = static_cast<MuSelchkind>(m_charList[static_cast<int>(max * lbl_805A0420.mtRand::randf())]);
        int numColor = getNumCharColor__6muMenuFiii(init.m_charKind);
        init.m_charColorNo = static_cast<int>(numColor * lbl_805A0420.mtRand::randf());
    } else {
        init.m_charKind = static_cast<MuSelchkind>(charKind);
        init.m_charColorNo = static_cast<u8>(player->m_colorFileNo);
    }
    init.m_teamColor = static_cast<u8>(player->m_teamNo);
    init.m_teamSet = 0;
    if (init.m_charKind == 0x15 && init.m_charColorNo >= 6) {
        init.m_teamSet = 1;
    }
    if (player->m_nameIndex == 0x78) {
        init.m_nameId = -1;
    } else {
        init.m_nameId = player->m_nameIndex;
    }
    init.unk4C = static_cast<u8>(player->_0x17);
    if (m_unk5D0) {
        init.m_handi = static_cast<u16>(player->m_hitPointMax) / 10;
    } else {
        init.m_handi = player->m_handicap / 10;
    }
    init.m_cpLevel = player->m_cpuRank;
    init.unk58 = selCharData->m_areas[areaIdx].m_unk2;

    type = getSelCharType();
    switch (getSelCharTypeGroup(type)) {
    case 2:
    case 3:
        if (areaIdx == 0) {
            init.m_state = 0;
        } else if (init.m_playerKind == 1) {
            init.m_state = 0;
        } else {
            init.m_state = 1;
        }
        break;
    case 1:
        if (areaIdx == 1) {
            if (type == 10) {
                init.m_state = 0;
            } else if (!m_isEntried2P) {
                init.m_state = 2;
            } else {
                init.m_state = 0;
            }
        }
        break;
    case 0:
        init.m_state = 0;
        break;
    }

    m_selCharPlayerAreas[areaIdx] = muSelCharPlayerArea::create(&init);
    char nodeName[8];
    sprintf(nodeName, "cpos%d", m_numPlayerAreas == 2 ? areaIdx + 5 : areaIdx + 1);
    m_expands[1]->PushBack(group, m_objs[11]->getNodeID(nodeName));
    unk54[areaIdx] = group;
    if (init.m_playerKind) {
        m_selCharPlayerAreas[areaIdx]->sendSystemCharKind();
    }
}

void muSelCharTask::initMsg(void* data) {
    MuMsg* msg = m_highScoreMsg = MuMsg::create(3, Heaps::MenuInstance, 0x2B);
    msg->allocMsgBuf(0x100, 8);
    msg->setMsgData(data);
    u32 boneIndex;
    switch (getRuleDispType()) {
    case 0:
        boneIndex = 0;
        break;
    case 1:
        boneIndex = 2;
        break;
    case 3:
        boneIndex = 1;
        break;
    case 2:
    default:
        boneIndex = 0;
        break;
    }
    msg->attachScnMdlSimple(0, m_objs[5]->m_sceneModel, boneIndex, 0.0625f);
    int type = getSelCharType();
    // The solo modes, also those of the online screens.
    do {
        if (getSelCharTypeGroup(type) != 1) {
            bool isBossBattle;
            if (type == 6 || type == 15) {
                isBossBattle = true;
            } else {
                isBossBattle = false;
            }
            if (!isBossBattle) {
                bool isKumite;
                if (type == 9 || type == 13) {
                    isKumite = true;
                } else {
                    isKumite = false;
                }
                if (!isKumite) {
                    bool isHomerun;
                    if (type == 8 || type == 14) {
                        isHomerun = true;
                    } else {
                        isHomerun = false;
                    }
                    if (!isHomerun) {
                        break;
                    }
                }
            }
        }
        MuObject* obj = m_objs[176];
        float scale = 0.041666668f;
        u32 line;
        int i;
        for (i = 0; i < 5; i++) {
            line = i + 2;
            msg->attachScnMdlSimple(line, obj->m_sceneModel, i, scale);
            msg->setFontColor(line, 0x6A, 0x6A, 0x6A, 0xFF);
            msg->setAlignMode(line, MuMsg::Align_Right);
            msg->setFontWidthModeFixed(line, 22.0f);
            msg->setHSpace(line, 2.0f);
            msg->setFontType(line, 0);
        }
        type = getSelCharType();
        bool isKumite;
        if (type == 9 || type == 13) {
            isKumite = true;
        } else {
            isKumite = false;
        }
        if (isKumite) {
            msg->attachScnMdlSimple(1, m_objs[182]->m_sceneModel, 0, 0.0625f);
        }
    } while (0);
    if (isSelCharTypeOnline(getSelCharType())) {
        msg->attachScnMdlSimple(7, m_objs[187]->m_sceneModel, 0, 0.0625f);
    }
}

extern "C" int MuSelCharTblAcces_GetCharKind(int line);
extern "C" int MuSelCharTblAcces_GetTableLen();
extern "C" void fn_800CE3F4(muWifiInterfaceTask* self);
// BYTES: the screen leaves the argument unset.
extern "C" bool startMatchingAnybody__19muWifiInterfaceTaskFi(muWifiInterfaceTask* self);
extern sndBgmRateSystem* lbl_805A01D8;

void muSelCharTask::initProc(const scSelCharParam* data) {
    int charKind;
    int charNum;
    int i;
    if (isSelCharTypeOnline(getSelCharType())) {
        if (data->m_unk48) {
            muWifiInterfaceTask& wifi = *g_muWifiInterfaceTask;
            if (wifi.getNetcond() == 2) {
                fn_800CE3F4(&wifi);
            } else {
                startMatchingAnybody__19muWifiInterfaceTaskFi(&wifi);
            }
        } else {
            muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
            u8 aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            int state = wifi->m_aidInfos[aid].unk55;
            if (state < 4) {
                startMatchingAnybody__19muWifiInterfaceTaskFi(wifi);
            } else {
                fn_800CE3F4(wifi);
            }
        }
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        wifi->m_aidInfos[aid].unk55 = 1;
        wifi->sendAIDInfo(false, 0xFE);
    }
    getDefaultFromGlobal();
    m_scnGroup = data->m_group;
    unk5F0 = data->m_unk3C;
    unk5F4 = data->m_unk40;
    m_texResFile = data->m_data5;
    m_ruleArchive = data->m_data3;
    charNum = 0;
    for (i = 0; i < MuSelCharTblAcces_GetTableLen() && charNum < 49; i++) {
        charKind = MuSelCharTblAcces_GetCharKind(i);
        if (getCharApparState(charKind, false)) {
            m_charList[charNum++] = charKind;
        }
    }
    m_charList[charNum++] = 0x29;
    m_charListNum = charNum;
    createCommonModel(data->m_data0, data->m_data1);
    int type = getSelCharType();
    // The solo modes, also those of the online screens.
    do {
        if (getSelCharTypeGroup(type) != 1) {
            bool isKumite;
            if (type == 9 || type == 13) {
                isKumite = true;
            } else {
                isKumite = false;
            }
            if (!isKumite) {
                bool isHomerun;
                if (type == 8 || type == 14) {
                    isHomerun = true;
                } else {
                    isHomerun = false;
                }
                if (!isHomerun) {
                    bool isBossBattle;
                    if (type == 6 || type == 15) {
                        isBossBattle = true;
                    } else {
                        isBossBattle = false;
                    }
                    if (!isBossBattle) {
                        break;
                    }
                }
            }
        }
        createSingleModel(data->m_data4);
    } while (0);
    if (isSelCharTypeOnline(getSelCharType())) {
        createWifiModel(data->m_data6);
        unk608 = data->m_data7;
        unk610 = data->m_data10;
        unk618 = data->m_unk44;
        if (unk618 > 0) {
            unk61C = 1;
        }
    }
    initMsg(data->m_data9);
    bindCalcWorldFlag();
    type = getSelCharType();
    int areas;
    if (type == 4 || type == 0x12) {
        areas = 1;
    } else {
        areas = 2;
        bool isHomerun;
        if (type == 8 || type == 14) {
            isHomerun = true;
        } else {
            isHomerun = false;
        }
        if (!isHomerun) {
            bool isKumite;
            if (type == 9 || type == 13) {
                isKumite = true;
            } else {
                isKumite = false;
            }
            if (!isKumite) {
                bool isBossBattle;
                if (type == 6 || type == 15) {
                    isBossBattle = true;
                } else {
                    isBossBattle = false;
                }
                if (!isBossBattle && type != 7 && type != 11 && type != 5 && type != 10) {
                    areas = 4;
                }
            }
        }
    }
    m_numPlayerAreas = areas;
    int controllers[4];
    initControllerAssign(controllers);
    type = getSelCharType();
    if (getSelCharTypeGroup(type) == 1) {
        if (type == 11) {
            if (controllers[1] < 0) {
                m_numPlayerAreas = 1;
            } else {
                m_isEntried2P = 1;
            }
        } else if (controllers[1] >= 0) {
            m_isEntried2P = 1;
        }
    }
    if (getSelCharType() == 13 || getSelCharType() == 14 || getSelCharType() == 15) {
        m_isEntried2P = 1;
    }
    muSelCharPlayerArea::setCharPicTexResArchive(data->m_archive2);
    for (i = 0; i < m_numPlayerAreas; i++) {
        initPlayerArea(i, data, controllers[i]);
    }
    muObjProcessTask* objTask = muObjProcessTask::create(Heaps::MenuInstance);
    unk68 = objTask;
    objTask->m_objs = m_objs;
    objTask->m_count = Obj_Num;
    changeDuplicateCharColor();
    if (getSelCharTypeGroup(getSelCharType()) == 2) {
        bool send;
        if ((!getRuleDispType() || isWifiGameMaster()) && g_GameGlobal->m_selCharData->m_isDecided == 0) {
            send = true;
        } else {
            send = false;
        }
        sendWifiGameRule(true, send);
    }
    if (getSelCharType() == 7) {
        static const int sClearFlags[] = { 0, 8, 9, 10, 11 };
        const u32* flags = (const u32*)g_GameGlobal->getHideEtcAppFlag();
        int maxDiff = 0;
        for (int i = 1; i < 5; i++) {
            int bit = sClearFlags[i] * 2;
            if (flags[bit / 32] & (1 << (bit % 32))) {
                maxDiff = i;
            }
        }
        m_maxDiff = maxDiff + 1;
        if (m_maxDiff <= 0) {
            m_maxDiff = 1;
        }
    }
    unk64C = 10;
    initDisp(data);
    if ((u32)g_sndSystem->getBGMId() != 0x2701) {
        lbl_805A01D8->playBGM(0x2A, 0, 0);
    }
    if (g_GameGlobal->m_selCharData->m_isDecided == 0) {
        int msgNo = getSelCharTypeData(getSelCharType())->m_msgNo;
        switch (msgNo) {
        case -1:
            ruleCall();
            break;
        default:
            g_sndSystem->playSEwithFixEffect((SndID)msgNo, 1.0f, 1.0f);
            break;
        }
    }
}

extern "C" gfTask* fn_800DA15C(int kind, void* resFile, nw4r::g3d::G3dObj* expand, const char* node, int priority,
                               HeapType heap1, HeapType heap2);

// Shows the screen as it starts: the background, the rules, and the hands and the coins of the areas in their places.
void muSelCharTask::initDisp(const scSelCharParam* data) {
    muSelCharPlayerArea* area;
    muSelCharCoin* coin;
    int i;
    muSelCharHand* hand2;
    int charKind;

    {
        MuObject* obj = m_objs[0];
        obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_expands[0]);
    }
    {
        MuObject* obj = m_objs[1];
        setReadyState(0);
        obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    }
    {
        MuObject* obj = m_objs[2];
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, obj->m_sceneModel);
        obj->changeAnimN(1, 2, false, false);
        float frame = isSelCharTypeOnline(getSelCharType()) ? 1.0f : 0.0f;
        obj->setFrameVisible(frame);
        obj->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        obj->changeAnimN(1, 1, false, false);
        obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    }
    dispRule();
    int type = getSelCharType();
    bool isHomerun;
    if (type == 8 || type == 14) {
        isHomerun = true;
    } else {
        isHomerun = false;
    }
    if (isHomerun) {
        if (m_isEntried2P || isSelCharTypeOnline(type)) {
            appearHomerunRule();
            dispHomerunRule(m_homerunRule);
        }
    }
    type = getSelCharType();
    bool isKumite;
    if (type == 9 || type == 13) {
        isKumite = true;
    } else {
        isKumite = false;
    }
    if (isKumite) {
        appearKumiteRule();
        dispKumiteRule(m_kumiteType);
    }
    type = getSelCharType();
    bool hasDiff;
    if (type == 4 || type == 5 || type == 6 || type == 7 || type == 15) {
        hasDiff = true;
    } else {
        hasDiff = false;
    }
    if (hasDiff) {
        initDiffObj();
        setVisibleDiff(true);
        dispDiffLevel(m_difficulty, false);
    }
    if (getSelCharType() == 4) {
        initStockObj();
        setVisibleStock(true);
        {
            muSelCharPlayerArea* area = m_selCharPlayerAreas[0];
            int color = area->m_charColorNo;
            int charKind = area->exchangeCharKindDetail(area->m_charKind);
            setStockCharKind(charKind, color);
        }
        dispNumStock(m_ruleNumStock, false);
    }
    dispFaceIcon();
    for (i = 0; i < m_numPlayerAreas; i++) {
        m_selCharPlayerAreas[i]->initDisp();
    }
    initDispHighScore();
    static_cast<nw4r::g3d::ScnRoot*>(m_scnGroup)->CalcWorld();
    Vec2f pos;
    Vec2f facePos;
    char node[8];
    for (i = 0; i < m_numPlayerAreas; i++) {
        sprintf(node, "cpos%d", m_numPlayerAreas == 2 ? i + 5 : i + 1);
        Vec3f nodePos = m_objs[11]->getGlobalPosition(m_objs[11]->getNodeID(node));
        pos.m_x = nodePos.m_x;
        pos.m_y = nodePos.m_y - 6.5f;
        muSelCharHand* hand = m_selCharPlayerAreas[i]->m_selCharHand;
        hand->m_startPos.m_x = pos.m_x;
        hand->m_startPos.m_y = pos.m_y;
        hand = m_selCharPlayerAreas[i]->m_selCharHand;
        hand->m_pos.m_x = pos.m_x;
        hand->m_pos.m_y = pos.m_y;
        hand->updateMtx();
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        area = m_selCharPlayerAreas[i];
        coin = getCoin(i);

        if (coin->getPlayerKind() == 0 || (charKind = area->m_charKind) == 0x28) {
            hand2 = m_selCharPlayerAreas[i]->m_selCharHand;
        } else {
            hand2 = nullptr;
            getFacePos(&facePos, charKind);
            coin->setPos(facePos);
            setCursor(charKind, coin->getCursorObj());
        }
        coin->setHand(hand2);
        if (hand2 != nullptr) {
            hand2->m_selCharCoin = coin;
            if (!coin) {
                hand2->m_scale = 0.75f;
                hand2->updateMtx();
            } else {
                hand2->m_scale = 1.0f;
                hand2->updateMtx();
            }
        }
    }
    if (isSelCharTypeOnline(getSelCharType())) {
        unk614 = fn_800DA15C(2, data->m_data8, m_expands[0], "pos00", 0x7E, Heaps::MenuInstance, Heaps::MenuInstance);
        m_objs[184]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        if (getSelCharTypeGroup(getSelCharType()) == 2 && isWifiGameMaster()) {
            dispWifiPrompt(0x1F);
        }
    }
    setMeleeKind(m_isTeamBattle);
}

void muSelCharTask::sendSystemAllCharKind() {
    for (int area = 0; area < m_numPlayerAreas; area++) {
        m_selCharPlayerAreas[area]->sendSystemCharKind();
    }
}

int muSelCharTask::findFreeWiiControllerNo() {
    gfPadStatus status;
    for (int controller = 4; controller < 8; controller++) {
        g_gfPadSystem->getSysPadStatus(controller, &status);
        if (status.m_error == 0 && status.m_controllerType != 0) {
            int area;
            for (area = 0; area < m_numPlayerAreas; area++) {
                if (m_selCharPlayerAreas[area]->m_controllerNo == controller) {
                    break;
                }
            }
            if (area >= m_numPlayerAreas) {
                return controller;
            }
        }
    }
    return -1;
}

// Changes the state of the screen, with what the new state shows or keeps.
void muSelCharTask::setState(int state, int argument, int extra) {
    unk40 = state;
    switch (state) {
    case 1: {
        int stop = 0;
        unk5F8 = 2;
        switch (unk650) {
        case 0:
            stop = 0;
            break;
        case 1:
            stop = 1;
            break;
        case 2: {
            int stageChoice = g_GameGlobal->m_setRule->m_stageChoice;
            if (stageChoice == 1 || stageChoice == 3) {
                stop = 1;
            } else {
                stop = 0;
            }
            break;
        }
        }
        if (stop) {
            g_sndSystem->stopBGM(0);
        }
        break;
    }
    case 6: {
        u32 length;
        char* text;
        Message::getPrintIndexData(unk610, 0x1A, &text, &length);
        // MATCH-ONLY: references to the converted values change only the order in which the registers are given out.
        u32 const& textLength = static_cast<u32>(length);
        char* const& textData = static_cast<char*>(text);
        closeWifiDlg();
        setRuleControlEnable(0);
        unk60C = fn_800BF048(1, textData, textLength, unk608, m_scnGroup, 0x74, 0x1E, Heaps::MenuInstance,
                             Heaps::MenuInstance, 0, 0, 0xF0);
        for (int i = 0; i < m_numPlayerAreas; i++) {
            getHand(i)->setBanVisible(true);
            getCoin(i)->setBanVisible(true);
        }
        for (int i = 0; i < m_numPlayerAreas; i++) {
            getHand(i)->resetBButtonCnt();
        }
        break;
    }
    case 8:
        openWifiEntryConfirmDlg((const wchar_t*)extra);
        break;
    }

    if (state == 3 || state == 4) {
        gmSelCharData* selCharData = g_GameGlobal->m_selCharData;
        gmSetRule* setRule = g_GameGlobal->m_setRule;
        int type = selCharData->m_selCharType;
        if (type == 4) {
            selCharData->unk2E_b4 = m_ruleNumStock;
        } else {
            int rule = setRule->m_ruleByte;
            if (rule == 1) {
                setRule->m_stockCount = m_ruleNumStock;
            } else {
                setRule->m_timeMinutes = unk5D8;
            }
        }
    }
    if (state == 1 || state == 3 || state == 4) {
        g_GameGlobal->m_selCharData->unk5 = argument;
    }
}

// Asks whether the player of the name joins the Wi-Fi battle.
void muSelCharTask::openWifiEntryConfirmDlg(const wchar_t* name) {
    char text[136];
    char nameText[24];
    char* data;
    u32 size;
    int pos = Message::writeTagClear(text);
    Message::getPrintIndexData(unk610, 0x1F, &data, &size);
    memcpy(text + pos, data, size);
    pos += size;
    Message::utf16to8(nameText, name);
    size = strlen(nameText);
    memcpy(text + pos, nameText, size);
    pos += size;
    Message::getPrintIndexData(unk610, 0x20, &data, &size);
    memcpy(text + pos, data, size);
    pos += size;
    text[pos++] = 0;
    closeWifiDlg();
    setRuleControlEnable(0);
    unk60C = fn_800BF048(1, text, pos, unk608, m_scnGroup, 0x74, 0x3C, Heaps::MenuInstance, Heaps::MenuInstance, 0, 0,
                         0xF0);
    unk60C->m_unk120 = 1;
    unk60C->unk128 = 0x2055;
    int area[1]; // MATCH-ONLY: the one-element array only fixes the registers of the loop.
    for (area[0] = 0; area[0] < m_numPlayerAreas; area[0]++) {
        getHand(area[0])->setBanVisible(true);
        getCoin(area[0])->setBanVisible(true);
    }
    unk60C->setYesButtonLabel(unk610, 0x21);
    unk60C->setNoButtonLabel(unk610, 0x22);
}

// The area of a player of another Wi-Fi machine: the hands let go of it and it shows the player of the other machine.
void muSelCharTask::wifiProc(int areaIdx) {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    muSelCharPlayerArea* area = m_selCharPlayerAreas[areaIdx];
    if (getSelCharTypeGroup(getSelCharType()) != 2) {
        return;
    }
    if (area->_0 == 0 && area->m_playerKind == 2) {
        u8 localPlayer;
        u8 aid = wifi->getPlayerArea(areaIdx, &localPlayer);
        if (aid != 0xFF) {
            u8 myAid = Network::getMyAID();
            if (myAid == 0xFF) {
                myAid = 4;
            }
            if (aid != myAid) {
                int arg;
                // MATCH-ONLY: the references (also that of the mode) change only the order of the registers.
                int* const& modeArg = static_cast<int*>(&arg);
                for (int i = 0; i < m_numPlayerAreas; i++) {
                    muSelCharHand* hand = m_selCharPlayerAreas[i]->m_selCharHand;
                    bool force = false;
                    int listArea;
                    bool isList;
                    int const& mode = static_cast<int>(hand->getMode(modeArg));
                    if (static_cast<u32>(mode - 5) <= 3) {
                        listArea = *modeArg;
                        isList = true;
                    } else {
                        isList = false;
                    }
                    if (isList && listArea == areaIdx) {
                        force = true;
                    }
                    if (hand->m_selCharCoin != nullptr && areaIdx == hand->m_selCharCoin->m_playerArea->m_areaIdx) {
                        force = true;
                    }
                    if (force) {
                        hand->setForceNomalMode();
                    }
                }
                area->changeNormalModeToWifiMode();
            }
        }
    }
    if (m_isTeamBattle && area->_0 == 1) {
        int color = wifi->getTeamColor(areaIdx);
        if (color != 3 && color != area->m_teamColor) {
            area->setTeamColor(color, area->m_teamSet);
        }
    }
}

int muSelCharTask::isWifiGameMaster() {
    u8 aid;
    muWifiInterfaceTask& wifi = *g_muWifiInterfaceTask;
    int master = wifi.unkFCA_b5;
    if (!master) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8 masterAid = wifi.getRuleMasterAID();
        master = masterAid == aid;
    }
    return master;
}

int muSelCharTask::isPushedUnusedControllerStartButton() {
    bool used[8];
    memset(used, 0, sizeof(used));
    muSelCharPlayerArea* player;
    for (int area = 0; area < m_numPlayerAreas; area++) {
        player = getPlayerArea(area);
        int controller = player->m_controllerNo;
        if (controller >= 0) {
            used[controller] = true;
        }
        controller = player->unk426Flag ? player->unk42C : -1;
        if (controller >= 0) {
            used[controller] = true;
        }
    }
    for (int controller = 0; controller < 8; controller++) {
        if (!used[controller]) {
            gfPadStatus status;
            g_gfPadSystem->getSysPadStatus(controller, &status);
            if (status.m_error == 0 && (status.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
                return controller;
            }
        }
    }
    return -1;
}

bool muSelCharTask::canWifiEntry() {
    int area;
    bool canEntry = false;
    int players = 0;
    int available = 0;
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (getSelCharType() == 12) {
        for (area = 0; area < m_numPlayerAreas; area++) {
            muSelCharPlayerArea* player = m_selCharPlayerAreas[area];
            switch (player->_0) {
            case 0:
                if (player->m_playerKind != 2) {
                    players++;
                } else {
                    available++;
                }
                break;
            case 1:
                int state = player->getWifiStateByWifiCond();
                if (state == 0 && wifi->testRequestApproval(area)) {
                    available++;
                }
                if (state == 1 || state == 2) {
                    players++;
                }
                break;
            case 2:
            default:
                break;
            }
        }
        if (available > 0 && players < 3) {
            canEntry = true;
        }
    }
    return canEntry;
}

void muSelCharTask::wifiEntryPlayer() {
    muSelCharPlayerArea* player;
    int controller;
    int area;
    int entryArea = -1;
    bool replaceCpu = false;
    if (canWifiEntry()) {
        controller = isPushedUnusedControllerStartButton();
        if (controller >= 0) {
            for (area = 0; area < m_numPlayerAreas; area++) {
                player = getPlayerArea(area);
                if (player->_0 == 1 && player->getWifiStateByWifiCond() == 0) {
                    entryArea = area;
                    break;
                }
            }
            if (entryArea < 0) {
                for (area = 0; area < m_numPlayerAreas; area++) {
                    player = getPlayerArea(area);
                    if (player->_0 == 0 && player->m_playerKind == 2) {
                        entryArea = area;
                        replaceCpu = true;
                        break;
                    }
                }
            }
            if (entryArea >= 0) {
                player = m_selCharPlayerAreas[entryArea];
                if (replaceCpu) {
                    player->wifiExitCpuPlayer();
                }
                player->wifiRequestPlayerEntry(controller);
            }
        }
    }
}

void muSelCharTask::processDefault() {
    u8 selected;
    int i;
    unk64C--;
    if (isSelCharTypeOnline(getSelCharType())) wifiMain();
    int ruleState = m_ruleTaskState;
    if (ruleState != 0) mainRule();
    faceIconMain();
    for (i = 0; i < m_numPlayerAreas; i++) m_selCharPlayerAreas[i]->main();
    switch (unk40) {
    case 0:
        if (ruleState == 0) selectingMain();
        break;
    case 1:
        if (--unk5F8 <= 0) {
            setToGlobal();
            if (isSelCharTypeOnline(getSelCharType())) g_muWifiInterfaceTask->noticeEndOfCharSelect();
            setState(2, 0, 0);
        }
        break;
    case 3:
        unk40 = 4;
        break;
    case 6: {
        int result;
        if (unk60C->m_step != 3) result = 0;
        else {
            selected = unk60C->m_selected;
            closeWifiDlg();
            result = 2;
            if (selected) result = 1;
        }
        switch (result) {
        case 1: setState(4, 0, 0); break;
        case 2: setState(0, 0, 0); break;
        }
        break;
    }
    case 7: {
        int result;
        if (unk60C->m_step != 3) result = 0;
        else {
            selected = unk60C->m_selected;
            closeWifiDlg();
            result = 2;
            if (selected) result = 1;
        }
        if (result != 0) {
            if (unk644 == 3) setState(4, 0, 0);
            else setState(5, 0, 0);
        }
        break;
    }
    case 8: {
        u8 aid;
        int player;
        if (g_muWifiInterfaceTask->isCancelApprovalCalled(&aid, &player) && aid == unk635Byte && player == unk636Byte) {
            closeWifiDlg();
            setState(0, 0, 0);
        } else {
            int result;
            if (unk60C->m_step != 3) result = 0;
            else {
                selected = unk60C->m_selected;
                closeWifiDlg();
                result = 2;
                if (selected) result = 1;
            }
            if (result != 0) {
                g_muWifiInterfaceTask->answerRequestedEntry(result == 1, unk635Byte, unk636Byte);
                setState(0, 0, 0);
            }
        }
        break;
    }
    }
}

void muSelCharTask::setRuleNumStock(int count) {
    u8 aid;
    m_ruleNumStock = count;
    int type = getSelCharType();
    int group;
    if (isSelCharTypeIn(type, 0, 4)) group = 0;
    else if (isSelCharTypeIn(type, 4, 12)) group = 1;
    else {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (inGroup) group = 2;
    }
    if (group == 2) {
        muWifiInterfaceTask& wifi = *g_muWifiInterfaceTask;
        int master = wifi.unkFCA_b5;
        if (!master) {
            aid = Network::getMyAID();
            if (aid == 0xFF) aid = 4;
            u8 masterAid = wifi.getRuleMasterAID();
            master = masterAid == aid;
        }
        if (master) sendWifiGameRule(false, true);
    }
}

void muSelCharTask::assignTeam() {
    int count = 0;
    for (int area = 0; area < m_numPlayerAreas; area++) {
        if (m_selCharPlayerAreas[area]->m_playerKind != 0) {
            count++;
        }
    }
    int* assignment;
    int countAssigned;
    int team;
    int teamSize;
    for (teamSize = count - 1; teamSize > 0; teamSize--) {
        if (count % teamSize == 0) {
            break;
        }
    }
    if (teamSize <= 0) {
        teamSize = 1;
    }
    int teams[4];
    assignment = teams;
    countAssigned = 0;
    for (team = 0; team < 3 && countAssigned < 4; team++) {
        for (int member = 0; member < teamSize && countAssigned < 4;) {
            *assignment = team;
            member++;
            assignment++;
            countAssigned++;
        }
    }
    int* assignedTeam = teams;
    for (int area = 0; area < m_numPlayerAreas; area++) {
        muSelCharPlayerArea* player = m_selCharPlayerAreas[area];
        if (player->m_playerKind != 0) {
            player->setTeamColor(*assignedTeam, player->m_teamSet);
            assignedTeam++;
        }
    }
}

bool muSelCharTask::isWifiMode() {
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
    if (group == 0) goto offline;
    selCharType = getSelCharType();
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
    if (group != 1) goto online;
offline:
    return false;
online:
    return true;
}

// HYPOTHESIS: kind 4 keeps the stock in the three bits of the select data. Otherwise rule byte 2
// chooses the stock count (1) or the time in minutes.
void muSelCharTask::setRuleNumToGlobal() {
    gmSelCharData* sel = g_GameGlobal->m_selCharData;
    gmSetRule* rule = g_GameGlobal->m_setRule;
    int type = sel->m_selCharType;
    if (type == 4) {
        sel->unk2E_b4 = m_ruleNumStock;
        return;
    }
    int ruleKind = reinterpret_cast<u8*>(rule)[2];
    if (ruleKind == 1) {
        rule->m_stockCount = m_ruleNumStock;
    } else {
        rule->m_timeMinutes = unk5D8;
    }
}

int muSelCharTask::dispTargetTotalHighScore() {
    int style = 1;
    int index = 0;
    int allClear = 0;
    do {
        if (isCharHighScoreCleared(index) == 0) {
            break;
        }
        index++;
    } while (index < 0x23);
    if (index >= 0x23) {
        allClear = 1;
    }
    if (allClear != 0) {
        style = 2;
    }
    setHighScoreStyle(style);
    if (allClear != 0) {
        int sum = 0;
        for (int c = 0; c < 0x23; c++) {
            sum += getCharHighScore(c, m_difficulty, 0, 0);
        }
        dispHighScore(3, sum, 1);
    } else {
        eraseHighScore(3);
    }
    return allClear;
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

void muSelCharTask::dispOnlinePairHighScore() {
    setHighScoreStyle(3);
    muSelCharScorePair chars;
    int style;
    int level;
    int score = getOnlinePairHighScore(&style, &level, &chars);
    dispHighScore(4, score, style);
    dispHighScoreDiffLevel(level);
    int valid = chars.m_valid;
    if (valid != 0) {
        dispHighScorePairChar(0, chars.m_charKind0, chars.m_color0);
        dispHighScorePairChar(1, chars.m_charKind1, chars.m_color1);
    } else {
        eraseHighScorePairChar(0);
        eraseHighScorePairChar(1);
    }
}

void muSelCharTask::dispPairHighScore() {
    setHighScoreStyle(3);
    muSelCharScorePair chars;
    int style;
    int level;
    int score = getPairHighScore(m_difficulty, &style, &level, &chars);
    dispHighScore(4, score, style);
    int valid = chars.m_valid;
    if (valid != 0) {
        dispHighScorePairChar(0, chars.m_charKind0, chars.m_color0);
        dispHighScorePairChar(1, chars.m_charKind1, chars.m_color1);
    } else {
        eraseHighScorePairChar(0);
        eraseHighScorePairChar(1);
    }
    if (getSelCharType() != 7) {
        dispHighScoreDiffLevel(level);
    }
}

bool muSelCharTask::closeWifiDlg() {
    if (unk60C != nullptr) {
        unk60C->exit();
        unk60C = nullptr;
        setRuleControlEnable(1);
        if (m_ruleTaskState == 0) {
            for (int i = 0; i < m_numPlayerAreas; i++) {
                getHand(i)->setBanVisible(false);
            }
            for (int i = 0; i < m_numPlayerAreas; i++) {
                getCoin(i)->setBanVisible(false);
            }
        }
        return true;
    }
    return false;
}

sndSystem* sndSystem::getInstance() {
    return g_sndSystem;
}

MuSelchkind muSelCharPlayerArea::getCharKind() {
    return m_charKind;
}

int muSelCharPlayerArea::getDirRepeat() {
    return m_menuController.m_trigger;
}

int gfPadStatus::isButtonAOn() {
    return (m_buttonsCurrentFrame2.bits >> 8) & 1;
}

int gfPadStatus::isButtonAOnEdge() {
    return (m_buttonsPressedThisFrame.bits >> 8) & 1;
}

int gfPadStatus::isButtonAOnRepeat() {
    return (m_buttonsPressedThisFrame2.bits >> 8) & 1;
}

extern "C" int exchangeSelchkind2SelCharNarrationSndID__6muMenuFiii(int kind);
extern "C" int exchangeMuSelchkind2MuStockchkind__6muMenuFiii(int kind);

// The original passes the area index along; the function itself takes nothing.

void muSelCharTask::decideCharKind(int areaIdx, int charKind) {
    muSelCharCoin* coin;
    muSelCharPlayerArea* area = m_selCharPlayerAreas[areaIdx];
    coin = area->m_selCharCoin;
    area->dispCharPicEffect();
    setFaceIconMotion(getCharListIdx(charKind), 2);
    coin->dispEffect();
    if (charKind != 0x29) {
        g_sndSystem->playSE((SndID)exchangeSelchkind2SelCharNarrationSndID__6muMenuFiii(
                                area->exchangeCharKindDetail(area->m_charKind)), -1, 0, 0, -1);
    }
    if (area->m_playerKind == 1 && charKind != 0x29) {
        int controllerNo = area->m_controllerNo;
        if (controllerNo >= 0) {
            gfPadType::PadType kind = area->getControllerKind();
            if (kind != 0 && kind != 4) {
                unsigned int stock = exchangeMuSelchkind2MuStockchkind__6muMenuFiii(area->exchangeCharKindDetail(area->m_charKind));
                if (stock != -1) {
                    g_sndSystem->playSERem(controllerNo - 4, (SndID)stock, -1, 0);
                }
            }
        }
    }
    arrangeCoinPrio(areaIdx);
    area->sendSystemCharKind();
}

extern "C" int getTeamColor__19muWifiInterfaceTaskFi(muWifiInterfaceTask* self, int index);

muSelCharTask::~muSelCharTask() {
    if (unk60C != nullptr) {
        unk60C->exit();
    }
    if (unk614 != nullptr) {
        unk614->exit();
    }
    if (unk68 != nullptr) {
        unk68->exit();
    }
    if (m_ruleTask != nullptr) {
        m_ruleTask->exit();
    }
    if (m_panelCtrl != nullptr) {
        m_panelCtrl->detachMsg();
        m_panelCtrl->exit();
    }
    for (int i = 0; i < num_player_areas; i++) {
        if (m_selCharPlayerAreas[i] != nullptr) {
            delete m_selCharPlayerAreas[i];
        }
    }
    muSelCharPlayerArea::clearCharPicTexResArchive();
    for (int i = 0; i < 4; i++) {
        if (unk54[i] != nullptr) {
            unk54[i]->Destroy();
        }
    }
    for (int i = 0; i < 56; i++) {
        if (m_allExpands[i] != nullptr) {
            m_allExpands[i]->Destroy();
        }
    }
    for (int i = 0; i < Obj_Num; i++) {
        if (m_objs[i] != nullptr) {
            delete m_objs[i];
        }
    }
    if (m_highScoreMsg != nullptr) {
        delete m_highScoreMsg;
    }
}

// Whether the character cleared the mode of the screen (the modes without a clear count as cleared).
int muSelCharTask::isCharHighScoreCleared(int charKind) {
    u8 selCharType = getSelCharType();
    gmGlobalRecord::CharaNumData::SelCharView* const& view =
        static_cast<gmGlobalRecord::CharaNumData::SelCharView*>(&g_GameGlobal->m_record->m_charaNumData[charKind].m_selCharView);
    bool cleared = true;
    switch (selCharType) {
    case 4:
        if (view->unk9C_b10 == 0) {
            cleared = false;
        }
        break;
    case 5:
        if (view->unk9C_7 == 0) {
            cleared = false;
        }
        break;
    case 6:
    case 15:
        if (view->unk9C_4 == 0) {
            cleared = false;
        }
        break;
    case 7:
        if (view->unkCC[m_difficulty].unk0_30 == 0) {
            cleared = false;
        }
        break;
    case 9:
    case 13:
        switch (m_kumiteType) {
        case 0:
            if (view->unk9C_14 == 0) {
                cleared = false;
            }
            break;
        case 1:
            if (view->unk9C_13 == 0) {
                cleared = false;
            }
            break;
        case 2:
            if (view->unk9C_12 == 0) {
                cleared = false;
            }
            break;
        case 3:
            if (view->unk9C_11 == 0) {
                cleared = false;
            }
            break;
        }
        break;
    case 8:
    case 10:
    case 11:
    case 12:
    case 14:
        break;
    }
    return cleared;
}

extern "C" int isReady__13muSelCharTaskFv(muSelCharTask* task);

extern "C" void fn_800CA5F8(muWifiInterfaceTask* self, int slot, int color);

// One frame of the choice of the characters.
void muSelCharTask::selectingMain() {
    if (readyProc()) {
        return;
    }
    int i;
    int type = getSelCharType();
    bool canChange;
    if (getSelCharTypeGroup(type) == 1 || isSelCharTypeOnline(type) || type == 1) {
        canChange = false;
    } else {
        canChange = true;
    }
    if (canChange) {
        for (i = 0; i < m_numPlayerAreas; i++) {
            controllerConnectProc(i);
        }
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        m_selCharPlayerAreas[i]->m_selCharHand->main();
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        moveCoin(i);
    }
    if (getSelCharType() == 12) {
        wifiEntryPlayer();
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        buttonProc(i);
    }
    if (isSelCharTypeOnline(getSelCharType())) {
        for (i = 0; i < m_numPlayerAreas; i++) {
            wifiProc(i);
        }
    }
    for (int i = 0; i < m_numPlayerAreas; i++) {
        m_selCharPlayerAreas[i]->m_selCharHand->saveCollKind();
    }
    pointedProc();
    nururiCoin();
    nururiHand();
    readyStateMain();
    int player = bButtonHoldProc();
    if (player >= 0) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        if (isSelCharTypeOnline(getSelCharType())) {
            setState(6, 0, 0);
        } else {
            setState(3, player, 0);
            dispCanceled();
        }
    }
}

// The lists that the hand of an area works on.
void muSelCharTask::handModeProc(int areaIdx) {
    muSelCharPlayerArea* handArea = m_selCharPlayerAreas[areaIdx];
    int controllerNo = handArea->m_controllerNo;
    muSelCharHand* hand = handArea->m_selCharHand;
    if (controllerNo >= 0) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(controllerNo, &pad);
        const muMenuController* controller = &handArea->m_menuController;
        int arg;
        int* argPtr = &arg;
        if (argPtr != nullptr) {
            *argPtr = hand->m_modeArg;
        }
        switch (hand->m_mode) {
        case 5:
            if (m_selCharPlayerAreas[arg]->handiListMain(&pad, controller)) {
                hand->setMode(0, 0);
            }
            break;
        case 6:
            if (m_selCharPlayerAreas[arg]->cpLevelListMain(&pad, controller)) {
                hand->setMode(0, 0);
            }
            break;
        case 7: {
            muSelCharPlayerArea* area = m_selCharPlayerAreas[arg];
            int name = area->m_nameId;
            int result = area->nameListMain(&pad, controller);
            if (result == 1) {
                hand->setMode(0, 0);
                if (isSelCharTypeIn(getSelCharType(), 0, 4)) {
                    int newName = area->m_nameId;
                    if (name != newName) {
                        for (int i = 0; i < m_numPlayerAreas; i++) {
                            if (i != areaIdx) {
                                muSelCharPlayerArea* other = m_selCharPlayerAreas[i];
                                bool isNameList;
                                if (other->m_chrList.m_isOpen != 0 && other->m_chrList.m_kind == 0) {
                                    isNameList = true;
                                } else {
                                    isNameList = false;
                                }
                                if (isNameList) {
                                    if (name >= 0) {
                                        other->delDisableNameList(name);
                                    }
                                    if (newName >= 0) {
                                        other->addDisableNameList(newName);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (result == 2) {
                m_selCharPlayerAreas[arg]->openNameEntry();
                hand->setMode(8, arg);
                g_sndSystem->playSE((SndID)5, -1, 0, 0, -1);
            }
            break;
        }
        case 8: {
            muSelCharPlayerArea* area = m_selCharPlayerAreas[arg];
            int name = area->m_nameId;
            if (area->nameEntryMain(controllerNo, &pad, controller)) {
                g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
                hand->setMode(0, 0);
                if (isSelCharTypeIn(getSelCharType(), 0, 4)) {
                    int newName = area->m_nameId;
                    if (name != newName) {
                        for (int i = 0; i < m_numPlayerAreas; i++) {
                            if (i != areaIdx) {
                                muSelCharPlayerArea* other = m_selCharPlayerAreas[i];
                                bool isNameList;
                                if (other->m_chrList.m_isOpen != 0 && other->m_chrList.m_kind == 0) {
                                    isNameList = true;
                                } else {
                                    isNameList = false;
                                }
                                if (isNameList) {
                                    if (name >= 0) {
                                        other->delDisableNameList(name);
                                    }
                                    if (newName >= 0) {
                                        other->addDisableNameList(newName);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        }
    }
}

// What the A button does on the buttons of the whole screen.
// MATCH-ONLY: the original calls every small function of this unit here. The references to the character kinds only
// change the order of the registers.
#pragma push
#pragma dont_inline on
void muSelCharTask::buttonProcInAllArea(int areaIdx, gfPadStatus* pad) {
    muSelCharHand* hand = getHand(areaIdx);
    muSelCharPlayerArea* area = getPlayerArea(areaIdx);
    int holdPlayer;
    int kind = hand->getCollKind(0, 0);
    if (pad->isButtonAOnEdge()) {
        if (kind == 2) {
            sndSystem::getInstance()->playSE((SndID)2, -1, 0, 0, -1);
            if (isWifiMode()) {
                setState(6, 0, 0);
            } else {
                setState(3, areaIdx, 0);
            }
            dispCanceled();
            return;
        }
        if (kind == 3) {
            int type = getSelCharType();
            if (type == 1) {
                setQueueMeleeDropRule(getQueueMeleeDropRule() == 0);
                setMeleeKind(false);
            } else if ((getSelCharTypeData(type)->m_unk4 >> 4) & 1) {
                if (!isTeamBattleTouch()) {
                    assignTeam();
                }
                setMeleeKind(isTeamBattle() == 0);
                if (isWifiMode() && isWifiGameMaster()) {
                    sendWifiGameRule(false, true);
                }
                sendSystemAllCharKind();
            }
            sndSystem::getInstance()->playSE((SndID)0x23, -1, 0, 0, -1);
            return;
        }
        if (kind == 4 && getRuleTaskState() == 0) {
            int mode;
            if (!isWifiMode()) {
                switch (getSelCharType()) {
                case 2:
                    mode = 3;
                    break;
                case 1:
                case 3:
                    mode = 5;
                    break;
                default:
                    mode = 0;
                    break;
                }
            } else {
                mode = 4;
            }
            changeToRule(mode);
            sndSystem::getInstance()->playSE((SndID)1, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x19 && getRuleTaskState() == 0) {
            changeToRule(1);
            sndSystem::getInstance()->playSE((SndID)1, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x1A && getRuleTaskState() == 0) {
            changeToRule(2);
            sndSystem::getInstance()->playSE((SndID)1, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x17) {
            int rule = getHomerunRule() == 0;
            setHomerunRule(rule);
            dispHomerunRule(rule);
            clickHomerunRule();
            if (isWifiMode() && isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
            eraseAllHighScore();
            if (rule == 1) {
                eraseHighScorePairChar(0);
                eraseHighScorePairChar(1);
                if (!isWifiMode()) {
                    dispVersusHighScore();
                    int charKind = getPlayerArea(0)->getCharKind();
                    updateCharHighScore(0, charKind, getDifficulty());
                    int const& charKind2 = static_cast<int>(getPlayerArea(1)->getCharKind());
                    updateCharHighScore(1, charKind2, getDifficulty());
                } else {
                    initDispHighScore();
                }
            } else if (!isWifiMode()) {
                dispPairHighScore();
            } else {
                dispOnlinePairHighScore();
            }
            sndSystem::getInstance()->playSE((SndID)0x23, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x18) {
            int type = getKumiteType() + 1;
            if (type >= 6) {
                type = 0;
            }
            setKumiteType(type);
            dispKumiteRule(type);
            clickKumiteRule();
            if (isWifiMode() && isWifiGameMaster()) {
                sendWifiGameRule(false, true);
            }
            eraseAllHighScore();
            if (isWifiMode()) {
                dispOnlinePairHighScore();
            } else if (isEntried2P()) {
                dispPairHighScore();
            } else {
                initDispHighScore();
                int const& charKind3 = static_cast<int>(getPlayerArea(0)->getCharKind());
                updateCharHighScore(0, charKind3, getDifficulty());
            }
            sndSystem::getInstance()->playSE((SndID)0x23, -1, 0, 0, -1);
            return;
        }
        if ((kind >= 9 && kind < 14) || kind == 14 || kind == 15) {
            int level;
            if (kind >= 9 && kind < 14) {
                level = kind - 9;
            } else {
                int difficulty = getDifficulty();
                if (kind == 14) {
                    int maxDiff = getMaxDiff();
                    level = difficulty + 1;
                    if (level >= maxDiff) {
                        level = 0;
                    }
                } else {
                    level = difficulty - 1;
                    if (level < 0) {
                        level = getMaxDiff() - 1;
                    }
                }
            }
            if (level != getDifficulty()) {
                sndSystem::getInstance()->playSE((SndID)0x25, -1, 0, 0, -1);
                dispDiffLevel(level, true);
                setDifficulty(level);
                if (getSelCharType() == 7) {
                    if (isEntried2P()) {
                        dispPairHighScore();
                    } else {
                        updateCharHighScore(0, getPlayerArea(0)->getCharKind(), getDifficulty());
                        dispTargetTotalHighScore();
                    }
                    dispHighScoreDiffLevel(level);
                }
            }
            return;
        }
        if ((kind >= 16 && kind < 21) || kind == 21 || kind == 22) {
            int count;
            if (kind >= 16 && kind < 21) {
                count = kind - 15;
            } else {
                int stock = getRuleNumStock();
                if (kind == 21) {
                    count = stock + 1;
                    if (count > 5) {
                        count = 1;
                    }
                } else {
                    count = stock - 1;
                    if (count <= 0) {
                        count = 5;
                    }
                }
            }
            if (count != getRuleNumStock()) {
                dispNumStock(count, true);
                setRuleNumStock(count);
                sndSystem::getInstance()->playSE((SndID)0x25, -1, 0, 0, -1);
            }
            return;
        }
    }
    if (pad->isButtonAOn()) {
        if (kind == 7 || hand->getMode(0) == 4) {
            holdPlayer = findRuleNumHoldPlayer();
            if (holdPlayer < 0) {
                hand->setMode(4, 0);
                holdPlayer = areaIdx;
                setRuleNumHoldCursorVisible(true);
                sndSystem::getInstance()->playSE((SndID)0, -1, 0, 0, -1);
            }
            if (holdPlayer == areaIdx) {
                int repeat = area->getDirRepeat();
                if (repeat & 2) {
                    incRuleNum();
                    sndSystem::getInstance()->playSE((SndID)0, -1, 0, 0, -1);
                }
                if (repeat & 1) {
                    decRuleNum();
                    sndSystem::getInstance()->playSE((SndID)0, -1, 0, 0, -1);
                }
            }
        }
    } else if (hand->getMode(0) == 4) {
        hand->setMode(0, 0);
        setRuleNumHoldCursorVisible(false);
    }
    if (pad->isButtonAOnRepeat() && findRuleNumHoldPlayer() < 0) {
        if (kind == 5) {
            incRuleNum();
            sndSystem::getInstance()->playSE((SndID)0, -1, 0, 0, -1);
        } else if (kind == 6) {
            decRuleNum();
            sndSystem::getInstance()->playSE((SndID)0, -1, 0, 0, -1);
        }
    }
}
#pragma pop

// What the A button does on the area of a player: it changes the color, the player, the lists ...
void muSelCharTask::buttonProcInPlayerArea(int areaIdx, gfPadStatus* pad) {
    int oldKind;
    muSelCharPlayerArea* area;
    muSelCharHand* hand;
    hand = m_selCharPlayerAreas[areaIdx]->m_selCharHand;
    int arg;
    int kind = hand->getCollKind(&arg, nullptr);
    if (kind < 0x1B || kind >= 0x27) {
        return;
    }
    const int pointedIdx = arg;
    area = m_selCharPlayerAreas[pointedIdx];
    if (pad->m_buttonsPressedThisFrame.bits & 0x100) {
        Vec2f pos;
        if (kind == 0x1B) {
            if (m_isTeamBattle) {
                area->incTeamColor();
                if (isSelCharTypeOnline(getSelCharType())) {
                    fn_800CA5F8(g_muWifiInterfaceTask, pointedIdx, area->m_teamColor);
                }
                area->sendSystemCharKind();
            } else {
                int charKind = area->exchangeCharKindDetail(area->m_charKind);
                if (charKind != 0x28 && charKind != 0x29) {
                    muSelCharPlayerArea* pointed = m_selCharPlayerAreas[arg];
                    pointed->incCharColorNo();
                    pointed->sendSystemCharKind();
                }
            }
            if (area->m_areaIdx == 0 && getSelCharType() == 4) {
                int color = area->m_charColorNo;
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x20) {
            area->setZeldas(0);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x21) {
            area->setZeldas(1);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x22) {
            area->setPoke3(0);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x23) {
            area->setPoke3(1);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x24) {
            area->setPoke3(2);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x25) {
            area->setPoke3(3);
            area->dispCharPicEffect();
            area->sendSystemCharKind();
            if (getSelCharType() == 4) {
                muSelCharPlayerArea* first = m_selCharPlayerAreas[0];
                int color = first->m_charColorNo;
                int charKind = first->exchangeCharKindDetail(first->m_charKind);
                setStockCharKind(charKind, color);
            }
            return;
        }
        if (kind == 0x1D) {
            int screenArea = area->m_selCharHand->getScreenArea();
            oldKind = area->m_playerKind;
            int newKind = oldKind;
            do {
                newKind++;
                if (newKind >= 3) {
                    newKind = 0;
                }
            } while ((newKind == 0 && m_selCharPlayerAreas[arg]->m_selCharHand->m_inScene && screenArea == 1) ||
                     (newKind == 1 && area->m_controllerNo < 0) ||
                     (newKind == 2 && isSelCharTypeOnline(getSelCharType())));
            setPlayerKind(arg, newKind);
            g_sndSystem->playSE((SndID)0x23, -1, 0, 0, -1);
            switch (newKind) {
            case 2:
                if (areaIdx != area->m_areaIdx) {
                    muSelCharCoin* coin = area->m_selCharCoin;
                    if (coin->m_hand) {
                        muSelCharHand* oldHand = coin->m_hand;
                        oldHand->m_selCharCoin = nullptr;
                        oldHand->m_scale = 0.75f;
                        oldHand->updateMtx();
                        coin->setHand(nullptr);
                    }
                    if (area->m_charKind == 0x28) {
                        area->setCharKind((MuSelchkind)0x29);
                        getFacePos(&pos, 0x29);
                        coin->setPos(pos);
                        decideCharKind(area->m_areaIdx, 0x29);
                    }
                }
                break;
            case 1: {
                muSelCharCoin* coin = area->m_selCharCoin;
                muSelCharHand* areaHand = area->m_selCharHand;
                if (area->m_charKind == 0x28 && !coin->m_hand && !areaHand->m_selCharCoin) {
                    coin->setHand(areaHand);
                    areaHand->m_selCharCoin = coin;
                    if (!coin) {
                        areaHand->m_scale = 0.75f;
                        areaHand->updateMtx();
                    } else {
                        areaHand->m_scale = 1.0f;
                        areaHand->updateMtx();
                    }
                }
                break;
            }
            case 0: {
                muSelCharCoin* coin = area->m_selCharCoin;
                muSelCharHand* coinHand = coin->m_hand;
                if (coinHand && arg != coinHand->getPlayerNo()) {
                    coin->setHand(nullptr);
                    coinHand->m_selCharCoin = nullptr;
                    coinHand->m_scale = 0.75f;
                    coinHand->updateMtx();
                    area->setCharKind((MuSelchkind)0x28);
                    coin->setHand(m_selCharPlayerAreas[arg]->m_selCharHand);
                    muSelCharHand* newHand = m_selCharPlayerAreas[arg]->m_selCharHand;
                    newHand->m_selCharCoin = coin;
                    if (!coin) {
                        newHand->m_scale = 0.75f;
                        newHand->updateMtx();
                    } else {
                        newHand->m_scale = 1.0f;
                        newHand->updateMtx();
                    }
                }
                muSelCharCoin* handCoin = m_selCharPlayerAreas[arg]->m_selCharHand->m_selCharCoin;
                if (handCoin && arg != handCoin->getCoinNo()) {
                    handCoin->setHand(nullptr);
                    muSelCharHand* oldHand = m_selCharPlayerAreas[arg]->m_selCharHand;
                    oldHand->m_selCharCoin = nullptr;
                    oldHand->m_scale = 0.75f;
                    oldHand->updateMtx();
                    int charKind = handCoin->m_playerArea->m_charKind;
                    if (charKind == 0x28) {
                        charKind = 0x29;
                        getFacePos(&pos, 0x29);
                        handCoin->setPos(pos);
                    }
                    decideCharKind(handCoin->getCoinNo(), charKind);
                }
                break;
            }
            }
            MuObject* cursor = m_selCharPlayerAreas[arg]->m_selCharCoin->getCursorObj();
            if (newKind == 0) {
                removeCursor(cursor);
            } else {
                setCursor(area->m_charKind, cursor);
            }
            if (getSelCharTypeGroup(getSelCharType()) == 2 && newKind == 0) {
                area->setNameNo(-1);
                area->setCharKind((MuSelchkind)0x28);
                muSelCharCoin* coin = m_selCharPlayerAreas[arg]->m_selCharCoin;
                coin->setHand(m_selCharPlayerAreas[arg]->m_selCharHand);
                muSelCharHand* newHand = m_selCharPlayerAreas[arg]->m_selCharHand;
                newHand->m_selCharCoin = coin;
                if (!coin) {
                    newHand->m_scale = 0.75f;
                    newHand->updateMtx();
                } else {
                    newHand->m_scale = 1.0f;
                    newHand->updateMtx();
                }
                if (oldKind == 2) {
                    area->wifiExitCpuPlayer();
                } else {
                    area->wifiExitPlayer();
                }
            }
            return;
        }
        if (kind == 0x26) {
            if (area->getWifiStateByWifiCond() == 3) {
                area->submitFriendApply();
                return;
            }
            if (area->getWifiStateByWifiCond() == 7) {
                area->submitFriendCertify();
                return;
            }
            if (isWifiGameMaster() && area->getWifiStateByWifiCond() == 0) {
                g_sndSystem->playSE((SndID)9, -1, 0, 0, -1);
                area->wifiCPUPlayerEntry();
                area->setCharKind((MuSelchkind)0x29);
                muSelCharCoin* coin = area->m_selCharCoin;
                if (coin->m_hand) {
                    muSelCharHand* oldHand = coin->m_hand;
                    oldHand->m_selCharCoin = nullptr;
                    oldHand->m_scale = 0.75f;
                    oldHand->updateMtx();
                    coin->setHand(nullptr);
                }
                getFacePos(&pos, 0x29);
                coin->setPos(pos);
                decideCharKind(area->m_areaIdx, 0x29);
                int charKind = area->m_charKind;
                setCursor(charKind, m_selCharPlayerAreas[arg]->m_selCharCoin->getCursorObj());
                return;
            }
        }
        if (kind == 0x1E) {
            hand->setMode(5, arg);
            area->openHandiList();
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x1F) {
            hand->setMode(6, arg);
            area->openCpLevelList();
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            return;
        }
        if (kind == 0x1C) {
            hand->setMode(7, arg);
            area->openNameList();
            if (isSelCharTypeIn(getSelCharType(), 0, 4)) {
                area->clearDisableNameList();
                for (int i = 0; i < m_numPlayerAreas; i++) {
                    if (arg != i) {
                        muSelCharPlayerArea* other = m_selCharPlayerAreas[i];
                        if (other->m_playerKind == 1 && other->m_nameId >= 0) {
                            area->addDisableNameList(other->m_nameId);
                        }
                    }
                }
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
    }
}

void muSelCharTask::pointedProc() {
    static const u8 sRuleNumKinds[] = { 5, 6, 7, 0 };
    static const u8 sDiffKinds[] = { 9, 10, 11, 12, 13, 0 };
    static const u8 sStockKinds[] = { 16, 17, 18, 19, 20, 0 };
    // HYPOTHESIS: a button of the screen with the things (getCollKind) that light it up: one, or a list that ends with 0.
    static const struct {
        u8 m_obj;
        u8 m_kind;
        const u8* m_kinds;
    } sButtons[] = {
        { 2, 2, 0 },
        { 4, 3, 0 },
        { 5, 4, 0 },
        { 6, 0, sRuleNumKinds },
        { Obj_DiffLevel, 0, sDiffKinds },
        { Obj_DiffDown, 14, 0 },
        { Obj_DiffUp, 15, 0 },
        { 167, 0, sStockKinds },
        { Obj_StockDown, 21, 0 },
        { Obj_StockUp, 22, 0 },
        { Obj_HomerunRule, 23, 0 },
        { Obj_KumiteRule, 24, 0 },
        { 185, 25, 0 },
        { 186, 26, 0 },
    };
    if (m_readyState != 0) {
        int player = -1;
        for (int j = 0; j < m_numPlayerAreas; j++) {
            int arg;
            int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
            if (collKind == 8) {
                if (collKind >= 0x1B && collKind < 0x27) {
                    if (arg == 0) {
                        player = j;
                        break;
                    }
                } else {
                    player = j;
                    break;
                }
            }
        }
        if (player >= 0) {
            setReadyButtonPointed(true);
        } else {
            setReadyButtonPointed(false);
        }
    }
    for (int i = 0; i < 14; i++) {
        MuObject* obj = m_objs[sButtons[i].m_obj];
        if (obj) {
            const u8* kinds = sButtons[i].m_kinds;
            u8 single[2];
            if (!kinds) {
                single[0] = sButtons[i].m_kind;
                single[1] = 0;
                kinds = single;
            }
            bool isPointed = false;
            for (int k = 0; kinds[k] != 0; k++) {
                int kind = kinds[k];
                int player = -1;
                for (int j = 0; j < m_numPlayerAreas; j++) {
                    int arg;
                    int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                    if (collKind == kind) {
                        if (collKind >= 0x1B && collKind < 0x27) {
                            if (arg == 0) {
                                player = j;
                                break;
                            }
                        } else {
                            player = j;
                            break;
                        }
                    }
                }
                if (player >= 0) {
                    isPointed = true;
                    break;
                }
            }
            if (isPointed) {
                if (0.0f == obj->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate()) {
                    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
                }
            } else {
                if (obj->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate() > 0.0f) {
                    obj->setFrameMatCol(0.0f);
                    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                }
            }
        }
    }
    for (int i = 0; i < m_numPlayerAreas; i++) {
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x1B) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->colorChangePointed(player);
        }
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x1C) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->nameEntryButtonPointed(player);
        }
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x1D) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->playerKindButtonPointed(player);
        }
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x1E) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->handiButtonPointed(player);
        }
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x1F) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->cpLevelButtonPointed(player);
        }
        {
            int player = -1;
            for (int j = 0; j < m_numPlayerAreas; j++) {
                int arg;
                int collKind = m_selCharPlayerAreas[j]->m_selCharHand->loadCollKind(&arg, nullptr);
                if (collKind == 0x26) {
                    if (collKind >= 0x1B && collKind < 0x27) {
                        if (arg == i) {
                            player = j;
                            break;
                        }
                    } else {
                        player = j;
                        break;
                    }
                }
            }
            area->wifiFriendCommandButtonPointed(player);
        }
    }
}

// Keeps the coins that lie on the screen apart: each one moves away from the ones that it overlaps.
void muSelCharTask::nururiCoin() {
    Vec2f moves[num_player_areas];
    int i;
    Vec2f disp;
    Vec2f pos;
    for (i = 0; i < m_numPlayerAreas; i++) {
        moves[i].m_x = moves[i].m_y = 0.0f;
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        if (area->_0 != 1 && area->m_playerKind != 0) {
            muSelCharCoin* coin = area->m_selCharCoin;
            if (!coin->m_hand && coin->m_mode == muSelCharCoin::Mode_Free) {
                const Vec2f& pos = coin->getPos();
                float radius = coin->getScaleRadius();
                for (int j = 0; j < m_numPlayerAreas; j++) {
                    if (i != j) {
                        muSelCharPlayerArea* otherArea = m_selCharPlayerAreas[j];
                        if (otherArea->_0 != 1 && otherArea->m_playerKind != 0) {
                            muSelCharCoin* other = otherArea->m_selCharCoin;
                            if (!other->m_hand && other->m_mode == muSelCharCoin::Mode_Free) {
                                const Vec2f& otherPos = other->getPos();
                                float otherRadius = other->getScaleRadius();
                                disp = pos - otherPos;
                                float distance = disp.length();
                                if (distance < radius + otherRadius) {
                                    if (distance <= 0.0f) {
                                        float angle = 0.7853982f + 3.1415927f * i / 2.0f;
                                        disp.m_x = 0.03f * (float)cos(angle);
                                        angle = 0.7853982f + 3.1415927f * i / 2.0f;
                                        disp.m_y = 0.03f * (float)sin(angle);
                                        distance = 0.03f;
                                    }
                                    float move = (radius + otherRadius - distance) / 2.0f;
                                    if (move > 0.03f) {
                                        move = 0.03f;
                                    }
                                    disp *= move;
                                    float inv = 1.0f / distance;
                                    moves[i] += disp * inv;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        if (area->_0 != 1 && area->m_playerKind != 0) {
            muSelCharCoin* coin = area->m_selCharCoin;
            if (!coin->m_hand && coin->m_mode == muSelCharCoin::Mode_Free) {
                pos = coin->getPos();
                pos += moves[i];
                int charKind = coin->m_playerArea->m_charKind;
                if (charKind != 0x28) {
                    Rect2D rect;
                    getFaceRect(&rect, charKind);
                    float radius = coin->getScaleRadius();
                    float edge = rect.m_left + radius;
                    if (edge > pos.m_x) {
                        pos.m_x = edge;
                    }
                    edge = rect.m_right - radius;
                    if (edge < pos.m_x) {
                        pos.m_x = edge;
                    }
                    edge = rect.m_down + radius;
                    if (edge > pos.m_y) {
                        pos.m_y = edge;
                    }
                    edge = rect.m_up - radius;
                    if (edge < pos.m_y) {
                        pos.m_y = edge;
                    }
                }
                coin->setPos(pos);
            }
        }
    }
}

// The same for the hands that stand still on the screen.
void muSelCharTask::nururiHand() {
    Vec2f moves[num_player_areas];
    int i;
    Vec2f disp;
    Vec2f pos;
    for (i = 0; i < m_numPlayerAreas; i++) {
        moves[i].m_x = moves[i].m_y = 0.0f;
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        muSelCharHand* hand = getHand(i);
        if (area->_0 != 1 && hand->m_inScene && hand->m_mode == muSelCharHand::Mode_Normal && !hand->m_isStopped) {
            const Vec2f& pos = hand->getPos();
            for (int j = 0; j < m_numPlayerAreas; j++) {
                if (i != j) {
                    muSelCharPlayerArea* otherArea = m_selCharPlayerAreas[j];
                    muSelCharHand* other = getHand(j);
                    if (otherArea->_0 != 1 && other->m_inScene && other->m_mode == muSelCharHand::Mode_Normal &&
                        !other->m_isStopped) {
                        const Vec2f& otherPos = other->getPos();
                        disp = pos - otherPos;
                        float radius = 1.8f;
                        float distance = disp.length();
                        if (distance < radius + radius) {
                            if (distance <= 0.0f) {
                                float angle = 0.7853982f + 3.1415927f * i / 2.0f;
                                disp.m_x = 0.03f * (float)cos(angle);
                                angle = 0.7853982f + 3.1415927f * i / 2.0f;
                                disp.m_y = 0.03f * (float)sin(angle);
                                distance = 0.03f;
                            }
                            float move = (radius + radius - distance) / 2.0f;
                            if (move > 0.03f) {
                                move = 0.03f;
                            }
                            disp *= move / distance;
                            moves[i] += disp;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < m_numPlayerAreas; i++) {
        muSelCharPlayerArea* area = m_selCharPlayerAreas[i];
        muSelCharHand* hand = getHand(i);
        if (area->_0 != 1 && hand->m_inScene && !hand->m_isStopped && hand->m_mode == muSelCharHand::Mode_Normal) {
            pos = hand->getPos();
            pos += moves[i];
            float rect[4];
            if (hand->loadCollKind(nullptr, rect)) {
                if (rect[0] > pos.m_x) {
                    pos.m_x = rect[0];
                }
                if (rect[1] < pos.m_x) {
                    pos.m_x = rect[1];
                }
                if (rect[3] > pos.m_y) {
                    pos.m_y = rect[3];
                }
                if (rect[2] < pos.m_y) {
                    pos.m_y = rect[2];
                }
            }
            hand->m_pos.m_x = pos.m_x;
            hand->m_pos.m_y = pos.m_y;
            hand->updateMtx();
        }
    }
}

int muSelCharTask::bButtonHoldProc() {
    static const u8 sFrames[] = { 2, 1, 3, 4, 0 };
    float frame = 0.0f;
    int player = -1;
    int count = 0;
    for (int area = 0; area < m_numPlayerAreas; area++) {
        int held = m_selCharPlayerAreas[area]->m_selCharHand->m_bButtonCnt;
        if (held > count) {
            count = held;
            player = area;
        }
    }
    if (player >= 0) {
        int controller = m_selCharPlayerAreas[player]->getControllerKind();
        if (controller < 4) frame = sFrames[controller];
    }
    MuObject* object = m_objs[3];
    m_scnGroup->Remove(object->m_sceneModel);
    if (count > 0) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, object->m_sceneModel);
        object->setFrameVisible(frame);
        object->setFrameNode(count);
    }
    if (count >= 30) return player;
    return -1;
}

// How each kind of high score is written: the style of the number and of its unit, and which of its parts are used.
// HYPOTHESIS: the meaning of the columns.
static const u8 sHighScoreStyles[][6] = {
    { 0, 0, 0, 0, 0, 0 },
    { 0, 7, 1, 1, 0, 0 },
    { 0, 7, 1, 1, 1, 0 },
    { 6, 1, 1, 1, 1, 1 },
    { 3, 1, 1, 1, 1, 0 },
    { 2, 7, 0, 1, 1, 1 },
    { 5, 1, 0, 1, 1, 1 },
    { 5, 1, 0, 1, 1, 1 },
    { 5, 7, 0, 1, 1, 1 },
    { 5, 7, 0, 1, 1, 1 },
    { 5, 7, 0, 1, 1, 1 },
    { 5, 7, 0, 1, 1, 1 },
    { 4, 7, 0, 0, 0, 0 },
};

void muSelCharTask::dispVersusHighScore() {
    const u8* styles;
    int offset = getSelCharTypeHighScoreKind(getSelCharType()) * 6;
    styles = sHighScoreStyles[0];
    setHighScoreStyle(6);
    int c;
    int sum = 0;
    for (c = 0; c < 0x23; c++) {
        sum += getCharHighScore(c, m_difficulty, 0, 0);
    }
    dispHighScore(3, sum, offset[styles]);
}

int muSelCharTask::getCharHighScore(int charKind, int difficulty, int* style, int* level) {
    u8 selCharType = getSelCharType();
    gmGlobalRecord::CharaNumData::SelCharView* view = &g_GameGlobal->m_record->m_charaNumData[charKind].m_selCharView;
    int offset = getSelCharTypeHighScoreKind(selCharType) * 6;
    const u8* styles = sHighScoreStyles[0] + offset;
    bool flag = false;
    int lv = -1;
    int score;
    switch (selCharType) {
    case 4:
        lv = view->unk9C_b10 - 1;
        score = view->unk4;
        break;
    case 5:
        lv = view->unk9C_7 - 1;
        score = view->unk8;
        break;
    case 6:
    case 15:
        lv = view->unk9C_4 - 1;
        score = view->unkC;
        break;
    case 7:
        score = view->unkCC[difficulty].unk0_low;
        if (view->unkCC[difficulty].unk0_30 == 1) {
            flag = true;
        }
        break;
    case 8:
    case 14:
        score = view->unk10;
        break;
    case 9:
    case 13:
        switch (m_kumiteType) {
        case 0:
            score = view->unk14;
            if (view->unk9C_14) {
                flag = true;
            }
            break;
        case 1:
            score = view->unk18;
            if (view->unk9C_13) {
                flag = true;
            }
            break;
        case 2:
            score = view->unk1C;
            if (view->unk9C_12) {
                flag = true;
            }
            break;
        case 3:
            score = view->unk20;
            if (view->unk9C_11) {
                flag = true;
            }
            break;
        case 4:
            score = view->unk24;
            break;
        case 5:
            score = view->unk28;
            break;
        }
        break;
    case 10:
        score = view->unk2C;
        break;
    case 11:
    case 12:
        break;
    }
    if (style != nullptr) {
        int s0 = styles[0];
        if (styles[1] != 7 && (lv >= 0 || flag)) {
            s0 = styles[1];
        }
        *style = s0;
    }
    if (level != nullptr) {
        *level = lv;
    }
    return score;
}

int muSelCharTask::readyProc() {
    int decided = 0;
    int ready = isReady__13muSelCharTaskFv(this);
    if (ready != 0) {
        if (m_readyState == 0) {
            setReadyState(1);
            g_sndSystem->playSE((SndID)0x1EEC, -1, 0, 0, -1);
        }
    } else {
        if (m_readyState != 0) {
            setReadyState(0);
        }
    }
    if (ready != 0 && unk64C < 0) {
        int i;
        for (i = 0; i < m_numPlayerAreas; i++) {
            int ctrlNo = m_selCharPlayerAreas[i]->m_controllerNo;
            if (ctrlNo >= 0) {
                gfPadStatus pad;
                g_gfPadSystem->getSysPadStatus(ctrlNo, &pad);
                if (pad.m_error == 0) {
                    decided = 0;
                    if (pad.m_buttonsPressedThisFrame.bits & 0x1000) {
                        decided = 1;
                    } else if (pad.m_buttonsPressedThisFrame.bits & 0x100) {
                        if (m_selCharPlayerAreas[i]->m_selCharHand->getCollKind(nullptr, nullptr) == 8) {
                            decided = 1;
                        }
                    }
                    if (decided != 0) {
                        setReadyButtonDecided();
                        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
                        g_sndSystem->playSE((SndID)0x16, -1, 0, 0, -1);
                        break;
                    }
                }
            }
        }
        if (i < m_numPlayerAreas) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            for (int j = 0; j < m_numPlayerAreas; j++) {
                m_selCharPlayerAreas[j]->rumbleController();
            }
            setState(1, i, 0);
        }
    }
    return decided;
}

#include <gf/gf_heap_manager.h>
#include <new>
#include <gf/gf_pad_status.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <cstdio>
// TODO: clean up, give variables real names
namespace jj_1290 {

struct SelCharSelf {
    char pad000[0x5C8];
    u8 m5C8;
    char pad5C9[0x5CC - 0x5C9];
    s32 m5CC;
    char pad5D0[0x5D1 - 0x5D0];
    u8 m5D1;
    char pad5D2[0x5E0 - 0x5D2];
    s32 m5E0;
    char pad5E4[0x600 - 0x5E4];
    s32 m600;
    s32 m604;
    char pad608[0x620 - 0x608];
    s32 m620;
    char pad624[0x640 - 0x624];
    u8 m640;
    char pad641[0x650 - 0x641];
    s32 m650;
};

extern "C" {
extern void* g_muWifiInterfaceTask;
u8 getMyAID__7NetworkFv(void);
u8 getRuleMasterAID__19muWifiInterfaceTaskFv(void* task);
void getSelCharGameRule__19muWifiInterfaceTaskFPvb(void* task, u8* buf, int n);
s32 getSelCharMeleeKind__19muWifiInterfaceTaskFv(void* task);
}

extern "C" void getDefaultFromGlobal__13muSelCharTaskFv(SelCharSelf* self) {
    u8 buf[2];
    unsigned char* sel;
    int state;
    int result;
    int w;
    int r0_4;
    int r0_5;
    int cond;
    int flag;

    sel = (unsigned char*)g_GameGlobal->m_selCharData;
    if (g_muWifiInterfaceTask != 0) {
        getSelCharGameRule__19muWifiInterfaceTaskFPvb(g_muWifiInterfaceTask, buf, 1);
    }

    state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (state >= 0 && state < 4) result = 1; else result = 0;
    if (result != 0) {
        result = 0;
    } else {
        if (state >= 4 && state < 0xc) result = 1; else result = 0;
        if (result != 0) {
            result = 1;
        } else {
            if (state >= 0xc && state < 0x10) r0_4 = 1; else r0_4 = 0;
            result = 3;
            if (r0_4 != 0) result = 2;
        }
    }
    if (result == 2) {
        u8 v2;
        u8 cur2;
        unsigned char* task2 = (unsigned char*)g_muWifiInterfaceTask;
        int bit2 = (task2[0xFCA] >> 5) & 1;
        if (!bit2) {
            v2 = getMyAID__7NetworkFv();
            if (v2 == 0xFF) v2 = 4;
            cur2 = getRuleMasterAID__19muWifiInterfaceTaskFv(task2);
            bit2 = (cur2 == v2);
        }
        if (bit2 == 0) {
            if (getSelCharMeleeKind__19muWifiInterfaceTaskFv(g_muWifiInterfaceTask) == 1) self->m5C8 = 1; else self->m5C8 = 0;
            goto L1414;
        }
    }
    if (sel[0x33] == 1) self->m5C8 = 1; else self->m5C8 = 0;
L1414:

    {
        int state3 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state3 >= 0 && state3 < 4) result = 1; else result = 0;
        if (result != 0) {
            result = 0;
        } else {
            if (state3 >= 4 && state3 < 0xc) result = 1; else result = 0;
            if (result != 0) {
                result = 1;
            } else {
                if (state3 >= 0xc && state3 < 0x10) r0_4 = 1; else r0_4 = 0;
                result = 3;
                if (r0_4 != 0) result = 2;
            }
        }
        if (result == 0) goto c3f;
        if (state3 >= 0 && state3 < 4) w = 1; else w = 0;
        if (w != 0) {
            w = 0;
        } else {
            if (state3 >= 4 && state3 < 0xc) w = 1; else w = 0;
            if (w != 0) {
                w = 1;
            } else {
                if (state3 >= 0xc && state3 < 0x10) r0_5 = 1; else r0_5 = 0;
                w = 3;
                if (r0_5 != 0) w = 2;
            }
        }
        if (w != 1) goto c3g;
c3f:
        cond = 0;
        goto c3e;
c3g:
        cond = 1;
c3e:;
        if (cond != 0) {
            unsigned char* task3 = (unsigned char*)g_muWifiInterfaceTask;
            int bit3 = (task3[0xFCA] >> 5) & 1;
            if (!bit3) {
                u8 v3 = getMyAID__7NetworkFv();
                if (v3 == 0xFF) v3 = 4;
                u8 cur3 = getRuleMasterAID__19muWifiInterfaceTaskFv(task3);
                bit3 = (cur3 == v3);
            }
            if (bit3 == 0) {
                self->m5CC = (buf[0] >> 4) & 3;
                goto L15C4;
            }
        }
        self->m5CC = ((unsigned char*)g_GameGlobal->m_setRule)[5];
L15C4:;
    }
    ((muSelCharTask*)self)->getDefaultRuleFromGlobal();

    {
        int state4 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state4 >= 0 && state4 < 4) result = 1; else result = 0;
        if (result != 0) {
            result = 0;
        } else {
            if (state4 >= 4 && state4 < 0xc) result = 1; else result = 0;
            if (result != 0) {
                result = 1;
            } else {
                if (state4 >= 0xc && state4 < 0x10) r0_4 = 1; else r0_4 = 0;
                result = 3;
                if (r0_4 != 0) result = 2;
            }
        }
        if (result == 0) goto c4f;
        if (state4 >= 0 && state4 < 4) w = 1; else w = 0;
        if (w != 0) {
            w = 0;
        } else {
            if (state4 >= 4 && state4 < 0xc) w = 1; else w = 0;
            if (w != 0) {
                w = 1;
            } else {
                if (state4 >= 0xc && state4 < 0x10) r0_5 = 1; else r0_5 = 0;
                w = 3;
                if (r0_5 != 0) w = 2;
            }
        }
        if (w != 1) goto c4g;
c4f:
        cond = 0;
        goto c4e;
c4g:
        cond = 1;
c4e:;
        if (cond == 0 && self->m5D1 != 0) self->m5CC = 0;
    }

    {
        int state5 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state5 == 8 || state5 == 0xe) flag = 1; else flag = 0;
        if (flag != 0) {
            if (state5 >= 0 && state5 < 4) result = 1; else result = 0;
            if (result != 0) {
                result = 0;
            } else {
                if (state5 >= 4 && state5 < 0xc) result = 1; else result = 0;
                if (result != 0) {
                    result = 1;
                } else {
                    if (state5 >= 0xc && state5 < 0x10) r0_4 = 1; else r0_4 = 0;
                    result = 3;
                    if (r0_4 != 0) result = 2;
                }
            }
            if (result == 0) goto c5f;
            if (state5 >= 0 && state5 < 4) w = 1; else w = 0;
            if (w != 0) {
                w = 0;
            } else {
                if (state5 >= 4 && state5 < 0xc) w = 1; else w = 0;
                if (w != 0) {
                    w = 1;
                } else {
                    if (state5 >= 0xc && state5 < 0x10) r0_5 = 1; else r0_5 = 0;
                    w = 3;
                    if (r0_5 != 0) w = 2;
                }
            }
            if (w != 1) goto c5g;
c5f:
            cond = 0;
            goto c5e;
c5g:
            cond = 1;
c5e:;
            if (cond != 0) {
                unsigned char* task5 = (unsigned char*)g_muWifiInterfaceTask;
                int bit5 = (task5[0xFCA] >> 5) & 1;
                if (!bit5) {
                    u8 v5 = getMyAID__7NetworkFv();
                    if (v5 == 0xFF) v5 = 4;
                    u8 cur5 = getRuleMasterAID__19muWifiInterfaceTaskFv(task5);
                    bit5 = (cur5 == v5);
                }
                if (bit5 == 0) {
                    self->m600 = (buf[1] >> 4) & 1;
                    goto L18E4;
                }
            }
            self->m600 = sel[1];
        }
L18E4:;
    }

    {
        int state6 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        if (state6 == 9 || state6 == 0xd) flag = 1; else flag = 0;
        if (flag != 0) {
            if (state6 >= 0 && state6 < 4) result = 1; else result = 0;
            if (result != 0) {
                result = 0;
            } else {
                if (state6 >= 4 && state6 < 0xc) result = 1; else result = 0;
                if (result != 0) {
                    result = 1;
                } else {
                    if (state6 >= 0xc && state6 < 0x10) r0_4 = 1; else r0_4 = 0;
                    result = 3;
                    if (r0_4 != 0) result = 2;
                }
            }
            if (result == 0) goto c6f;
            if (state6 >= 0 && state6 < 4) w = 1; else w = 0;
            if (w != 0) {
                w = 0;
            } else {
                if (state6 >= 4 && state6 < 0xc) w = 1; else w = 0;
                if (w != 0) {
                    w = 1;
                } else {
                    if (state6 >= 0xc && state6 < 0x10) r0_5 = 1; else r0_5 = 0;
                    w = 3;
                    if (r0_5 != 0) w = 2;
                }
            }
            if (w != 1) goto c6g;
c6f:
            cond = 0;
            goto c6e;
c6g:
            cond = 1;
c6e:;
            if (cond != 0) {
                unsigned char* task6 = (unsigned char*)g_muWifiInterfaceTask;
                int bit6 = (task6[0xFCA] >> 5) & 1;
                if (!bit6) {
                    u8 v6 = getMyAID__7NetworkFv();
                    if (v6 == 0xFF) v6 = 4;
                    u8 cur6 = getRuleMasterAID__19muWifiInterfaceTaskFv(task6);
                    bit6 = (cur6 == v6);
                }
                if (bit6 == 0) {
                    self->m604 = (buf[1] >> 5) & 7;
                    goto L1AAC;
                }
            }
            self->m604 = sel[2];
        }
L1AAC:;
    }

    state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (state == 1) self->m620 = sel[3];

    state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (state == 0xf) {
        unsigned char* task8 = (unsigned char*)g_muWifiInterfaceTask;
        int bit8 = (task8[0xFCA] >> 5) & 1;
        if (!bit8) {
            u8 v8 = getMyAID__7NetworkFv();
            if (v8 == 0xFF) v8 = 4;
            u8 cur8 = getRuleMasterAID__19muWifiInterfaceTaskFv(task8);
            bit8 = (cur8 == v8);
        }
        if (bit8 == 0) {
            self->m5E0 = (buf[1] >> 1) & 7;
            goto L1B50;
        }
    }
    self->m5E0 = (sel[0x2e] >> 5) & 7;
L1B50:

    state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (state == 0xc) {
        if (sel[6] != 0) self->m640 = 1;
    }
    self->m650 = sel[8];
}
}

// TODO: clean up, give variables real names
namespace jj_2834 {

static inline int mode(int state) {
    int result;
    if (state >= 0 && state < 4) result = 1; else result = 0;
    if (result != 0) {
        result = 0;
    } else {
        if (state >= 4 && state < 0xc) result = 1; else result = 0;
        if (result != 0) {
            result = 1;
        } else {
            int r;
            if (state >= 0xc && state < 0x10) r = 1; else r = 0;
            result = 3;
            if (r != 0) result = 2;
        }
    }
    return result;
}

static inline int special(int state) {
    if (mode(state) == 0) goto no;
    if (mode(state) != 1) goto yes;
no:
    return 0;
yes:
    return 1;
}

static inline int allow(int state) {
    if (mode(state) == 1 || special(state) || state == 1)
        return 0;
    return 1;
}

extern "C" void initControllerAssign__13muSelCharTaskFPi(void* arg0, int* arg1) {
    unsigned char* sel = (unsigned char*)g_GameGlobal->m_selCharData;
    arg1[0] = -1;
    arg1[1] = -1;
    arg1[2] = -1;
    arg1[3] = -1;
    int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (mode(state) == 1) {
        if (sel[0] != 0)
            arg1[0] = sel[0] - 1;
        else
            arg1[0] = 0;
        arg1[1] = sel[0x11b] - 1;
        return;
    }

    unsigned char* entry = sel;
    int* out = arg1;
    for (int i = 0; i < *(int*)((char*)arg0 + 0x648); ++i) {
        if (i == 0) {
            int st = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
            if (special(st)) {
                arg1[0] = sel[0] - 1;
                goto next;
            }
        }
        *out = entry[0xbf] - 1;
next:
        entry += 0x5c;
        ++out;
    }

    state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (allow(state)) {
        gfPadStatus status;
        int* p = arg1;
        int j;
        for (j = 0; j < 4 && j < *(int*)((char*)arg0 + 0x648); ++p, ++j) {
            g_gfPadSystem->getSysPadStatus(j, &status);
            if (status.m_error == 0)
                *p = j;
        }

        int target;
        int i;
        int k = 0;
        p = arg1;
        for (i = 0; i < *(int*)((char*)arg0 + 0x648) && k < 4; ++p, ++i) {
            if (*p < 0) {
                int found = 0;
                while (k < 4 && !found) {
                    int cnt = *(int*)((char*)arg0 + 0x648);
                    target = k + 4;
                    int n;
                    for (n = 0; n < cnt; ++n) {
                        if (arg1[n] == target)
                            break;
                    }
                    if (n >= cnt) {
                        g_gfPadSystem->getSysPadStatus(target, &status);
                        if (status.m_error == 0) {
                            *p = target;
                            found = 1;
                        }
                    }
                    ++k;
                }
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_4374 {


extern "C" {
int getSelCharTypeHighScoreKind__13muSelCharTaskFi(void*, int);
void setHighScoreStyle__13muSelCharTaskFi(void*, int);
int getCharHighScore__13muSelCharTaskFiiPiPi(void*, int, int, int, int);
void dispHighScoreDiffLevel__13muSelCharTaskFi(void*, int);
void dispHighScorePairChar__13muSelCharTaskFiii(void*, int, int, unsigned char);
void eraseHighScorePairChar__13muSelCharTaskFi(void*, int);
void updateCharHighScore__13muSelCharTaskFiii(void*, int, int, int);
}

struct BoolWrap {
    bool b;
    BoolWrap(int n) { b = n != 0; }
};

extern "C" void initDispHighScore__13muSelCharTaskFv(muSelCharTask* self) {
    int b, a, d, c;
    muSelCharScorePair out1, out2;
    int idx = getSelCharTypeHighScoreKind__13muSelCharTaskFi(self, ((unsigned char*)g_GameGlobal->m_selCharData)[4]);
    unsigned char storage[sizeof(BoolWrap)];
    BoolWrap* valid = new (storage) BoolWrap(idx);
    const unsigned char* entry = sHighScoreStyles[0] + idx * 6;
    int totalFlag = 0;
    unsigned char scoreType;
    int usePlayers = 1;
    int useScore = 1;

    if (valid->b) {
        int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
        int category;

        if (state >= 0 && state < 4)
            category = 1;
        else
            category = 0;

        if (category != 0) {
            category = 0;
        } else {
            if (state >= 4 && state < 12)
                category = 1;
            else
                category = 0;

            if (category != 0) {
                category = 1;
            } else {
                int result;
                if (state >= 12 && state < 16)
                    result = 1;
                else
                    result = 0;
                category = 3;
                if (result != 0)
                    category = 2;
            }
        }

        switch (category) {
        case 1:
            if (entry[4] && *((unsigned char*)self + 0x5fc)) {
                int special;
                if (state == 8 || state == 14)
                    special = 1;
                else
                    special = 0;

                if (special && *(int*)((char*)self + 0x600) == 1) {
                    const unsigned char* table;
                    int index = getSelCharTypeHighScoreKind__13muSelCharTaskFi(self, state) * 6;
                    table = sHighScoreStyles[0];
                    setHighScoreStyle__13muSelCharTaskFi(self, 6);
                    int total = 0;
                    int i = 0;
                    do {
                        total += getCharHighScore__13muSelCharTaskFiiPiPi(
                            self, i, *(int*)((char*)self + 0x5e0), 0, 0);
                        i++;
                    } while (i < 0x23);
                    self->dispHighScore(3, total, table[index]);
                } else {
                    setHighScoreStyle__13muSelCharTaskFi(self, 3);
                    int result = self->getPairHighScore(*(int*)((char*)self + 0x5e0), &a, &b, &out1);
                    self->dispHighScore(4, result, a);
                    if (out1.m_valid) {
                        dispHighScorePairChar__13muSelCharTaskFiii(self, 0, out1.m_charKind0, out1.m_color0);
                        dispHighScorePairChar__13muSelCharTaskFiii(self, 1, out1.m_charKind1, out1.m_color1);
                    } else {
                        eraseHighScorePairChar__13muSelCharTaskFi(self, 0);
                        eraseHighScorePairChar__13muSelCharTaskFi(self, 1);
                    }
                    if ((int)((unsigned char*)g_GameGlobal->m_selCharData)[4] != 7)
                        dispHighScoreDiffLevel__13muSelCharTaskFi(self, b);
                    usePlayers = 0;
                }
                useScore = 0;
            }
            break;

        case 2:
        case 3:
            if (entry[5] &&
                (state != 14 || *(int*)((char*)self + 0x600) != 1)) {
                setHighScoreStyle__13muSelCharTaskFi(self, 3);
                int result = self->getOnlinePairHighScore(&c, &d, &out2);
                self->dispHighScore(4, result, c);
                dispHighScoreDiffLevel__13muSelCharTaskFi(self, d);
                if (out2.m_valid) {
                    dispHighScorePairChar__13muSelCharTaskFiii(self, 0, out2.m_charKind0, out2.m_color0);
                    dispHighScorePairChar__13muSelCharTaskFiii(self, 1, out2.m_charKind1, out2.m_color1);
                } else {
                    eraseHighScorePairChar__13muSelCharTaskFi(self, 0);
                    eraseHighScorePairChar__13muSelCharTaskFi(self, 1);
                }
                usePlayers = 0;
                useScore = 0;
            }
            break;
        }

        if ((int)((unsigned char*)g_GameGlobal->m_selCharData)[4] == 7)
            dispHighScoreDiffLevel__13muSelCharTaskFi(self, *(int*)((char*)self + 0x5e0));

        if (usePlayers) {
            updateCharHighScore__13muSelCharTaskFiii(
                self, 0,
                *(int*)((char*)self->m_selCharPlayerAreas[0] + 0x1b8),
                *(int*)((char*)self + 0x5e0));

            if ((int)((unsigned char*)g_GameGlobal->m_selCharData)[4] == 8 &&
                *(int*)((char*)self + 0x600) == 1) {
                updateCharHighScore__13muSelCharTaskFiii(
                    self, 1,
                    *(int*)((char*)self->m_selCharPlayerAreas[1] + 0x1b8),
                    *(int*)((char*)self + 0x5e0));
            }

            if (useScore) {
                if (entry[3]) {
                    if (entry[1] == 7) {
                        scoreType = entry[0];
                        totalFlag = 1;
                    } else {
                        int i = 0;
                        do {
                            if (self->isCharHighScoreCleared(i) == 0)
                                break;
                            i++;
                        } while (i < 0x23);
                        if (i >= 0x23)
                            totalFlag = 1;
                        scoreType = entry[1];
                    }
                } else {
                    totalFlag = 0;
                }

                int mode;
                if ((int)((unsigned char*)g_GameGlobal->m_selCharData)[4] == 10) {
                    mode = 4;
                } else {
                    mode = 1;
                    if (totalFlag)
                        mode = 2;
                }
                setHighScoreStyle__13muSelCharTaskFi(self, mode);

                if (totalFlag) {
                    int i;
                    int total;
                    total = 0;
                    i = 0;
                    do {
                        total += getCharHighScore__13muSelCharTaskFiiPiPi(
                            self, i, *(int*)((char*)self + 0x5e0), 0, 0);
                        i++;
                    } while (i < 0x23);
                    self->dispHighScore(3, total, scoreType);
                }
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_5368 {


struct WifiTask {
    char pad[0xFCA];
    u8 flags;
};

struct SelCharTaskState {
    char pad000[0x40];
    s32 value40;
    void* areas;
    char pad048[0x24];
    s32 value6C;
    char pad070[0x558];
    u8 value5C8;
    char pad5C9[3];
    s32 value5CC;
    char pad5D0[4];
    s32 value5D4;
    s32 value5D8;
    s32 value5DC;
    s32 value5E0;
    char pad5E4[0x1C];
    s32 value600;
    s32 value604;
    s32 value608;
    void* value60C;
    Message* message;
    s32 value614;
    s32 timer;
    u8 value61C;
    char pad61D[0x19];
    s8 value636;
    u8 value637[4];
    char pad63B;
    s32 value63C;
    u8 value640;
    char pad641[3];
    s32 value644;
    s32 value648;
};

struct SelCharBits {
    u8 a : 2;
    u8 b : 2;
    u8 c : 2;
    u8 pad0 : 2;
    u8 d : 3;
    u8 e : 1;
    u8 pad1 : 4;
};

extern "C" {
extern WifiTask* g_muWifiInterfaceTask;

int fn_800CBCB0(void*, s32*);
void closeWifiDlg__13muSelCharTaskFv(void*);
void* getErrorMsgID__19muWifiInterfaceTaskFi(s32);
int haveErrorCode__19muWifiInterfaceTaskFi(s32);
void setRuleControlEnable__13muSelCharTaskFUc(void*, u8);
void* fn_800BF048(int, void*, int, void*, void*, int, int, int, int, int, int, int);
void setBanVisible__13muSelCharHandFb(void*, u8);
void setBanVisible__13muSelCharCoinFb(void*, u8);
void dispSubMsg__15muNoticeWndTaskFPCc(void*, void*);
int fn_800CCA9C(void*, s32*, s32*);
int isPermittedEntry__19muWifiInterfaceTaskFi(void*, int);
void setState__13muSelCharTaskFiii(void*, int, int, void*);
u8 getMyAID__7NetworkFv();
u8 getRuleMasterAID__19muWifiInterfaceTaskFv(void*);
void setCounter__16muWifiCntWndTaskFii(s32, u32, int);
void removeObj__13muSelCharTaskFi(void*, int);
int canWifiEntry__13muSelCharTaskFv(void*);
void addObj__13muSelCharTaskFi(void*, int);
int fn_800D4EF0(void*, s32*, u8*, s32*);
void dispRule__13muSelCharTaskFv(void*);
int getSelCharGameRule__19muWifiInterfaceTaskFPvb(void*, u8*, int);
void dispKumiteRule__13muSelCharTaskFi(void*, int);
void eraseAllHighScore__13muSelCharTaskFv(void*);
void setHighScoreStyle__13muSelCharTaskFi(void*, int);
void dispHighScoreDiffLevel__13muSelCharTaskFi(void*, int);
void dispHighScorePairChar__13muSelCharTaskFiii(void*, int, s32, u8);
void eraseHighScorePairChar__13muSelCharTaskFi(void*, int);
void dispHomerunRule__13muSelCharTaskFi(void*, int);
void initDispHighScore__13muSelCharTaskFv(void*);
void dispDiffLevel__13muSelCharTaskFib(void*, int, int);
void setMeleeKind__13muSelCharTaskFb(void*, int);
int memcmp(const void*, const void*, unsigned long);
void setSelCharGameRule__19muWifiInterfaceTaskFPCvb(void*, void*, u32);
void setVisibleAllPlayersHandi__13muSelCharTaskFb(void*, int);
void dispWifiPrompt__13muSelCharTaskFUl(void*, int);
}

static inline void openWifiMessage(SelCharTaskState* self, char* const& textData, const u32& lengthData) {
    char* text;
    u32 length;
    length = lengthData;
    text = textData;
    closeWifiDlg__13muSelCharTaskFv(self);
    setRuleControlEnable__13muSelCharTaskFUc(self, 0);
    self->value60C = fn_800BF048(
        0, text, length, (void*)self->value608,
        (void*)self->value6C, 0x74, 0x1E, 0x2A, 0x2A, 0, 0, 0xF0);
}

static inline void setAreasBusy(SelCharTaskState* self) {
    void** area = (void**)self;
    for (int i = 0; i < self->value648; ++i) {
        setBanVisible__13muSelCharHandFb(*(void**)((char*)area[0x11] + 0x1A8), 1);
        setBanVisible__13muSelCharCoinFb(*(void**)((char*)area[0x11] + 0x1AC), 1);
        ++area;
    }
}

static inline bool hasMatchingPlayerCount() {
    WifiTask* task = g_muWifiInterfaceTask;
    bool indicator = (task->flags >> 5) & 1;
    if (!indicator) {
        u8 local = getMyAID__7NetworkFv();
        if (local == 0xFF)
            local = 4;
        u8 current = getRuleMasterAID__19muWifiInterfaceTaskFv(task);
        indicator = (current == local);
    }
    return indicator;
}

#define CLASSIFY_STATE() \
    state = ((u8*)g_GameGlobal->m_selCharData)[4]; \
    if (state >= 0 && state < 4) result = 1; else result = 0; \
    if (result != 0) { \
        result = 0; \
    } else { \
        if (state >= 4 && state < 0xC) result = 1; else result = 0; \
        if (result != 0) { \
            result = 1; \
        } else { \
            int inRange; \
            if (state >= 0xC && state < 0x10) inRange = 1; else inRange = 0; \
            result = 3; \
            if (inRange != 0) result = 2; \
        } \
    }

#define SYNC_PACKET() \
    CLASSIFY_STATE(); \
    if (result == 2) { \
        if (hasMatchingPlayerCount()) { \
            union { SelCharBits bits; u8 bytes[4]; } data; \
            memset(&data, 0, 4); \
            data.bits.a = self->value5D4; \
            data.bits.b = self->value5CC; \
            data.bits.c = (self->value5C8 != 0); \
            data.bytes[2] = self->value5D8; \
            data.bytes[3] = self->value5DC; \
            data.bits.d = self->value604; \
            data.bits.e = self->value600; \
            if (memcmp(&data, self->value637, 4) != 0) { \
                setSelCharGameRule__19muWifiInterfaceTaskFPCvb(g_muWifiInterfaceTask, &data, 1); \
                self->value637[0] = data.bytes[0]; \
                self->value637[1] = data.bytes[1]; \
                self->value637[2] = data.bytes[2]; \
                self->value637[3] = data.bytes[3]; \
            } \
        } \
    }

extern "C" void wifiMain__13muSelCharTaskFv(SelCharTaskState* self) {
    s32 value58[3];
    s32 value54;
    u32 value50;
    char* value4C;
    s32 value48;
    s32 value44;
    s32 value40;
    s32 value3C;
    u32 textLength;
    char* text;
    u32 value30;
    char* value2C;
    int value28;
    int value24;
    char buffer[0x80];
    int state;
    WifiTask* wifi;
    int result;
    muSelCharScorePair args;
    char* savedText;
    u32 savedLength;

    wifi = g_muWifiInterfaceTask;
    if (self->value40 != 7) {
        result = fn_800CBCB0(wifi, &value54);
        if (result != 0) {
            closeWifiDlg__13muSelCharTaskFv(self);
            Message::getPrintIndexData(
                self->message, (u32)getErrorMsgID__19muWifiInterfaceTaskFi(result), &text, &textLength);

            savedLength = textLength;
            savedText = text;

            closeWifiDlg__13muSelCharTaskFv(self);
            setRuleControlEnable__13muSelCharTaskFUc(self, 0);
            self->value60C = fn_800BF048(
                0, savedText, savedLength, (void*)self->value608,
                (void*)self->value6C, 0x74, 0x1E, 0x2A, 0x2A, 0, 0, 0xF0);

            setAreasBusy(self);

            if (haveErrorCode__19muWifiInterfaceTaskFi(result) != 0) {
                Message::getPrintIndexData(self->message, 0x13, &value4C, &value50);
                memcpy(buffer, value4C, value50);
                value50 += sprintf(buffer + value50, "%05d", value54);
                dispSubMsg__15muNoticeWndTaskFPCc(self->value60C, buffer);
            }

            setState__13muSelCharTaskFiii(self, 7, 0, 0);
            return;
        }

        if (self->value640 != 0 && self->value644 != 2) {
            int selection = -1;
            if (self->value644 == 0) {
                switch (fn_800CCA9C(wifi, &value40, &value3C)) {
                case 1:
                    break;
                case 2:
                    self->value644 = 1;
                    break;
                case 6:
                    selection = 0x1B;
                    break;
                case 7:
                    selection = 0x1C;
                    break;
                }
            } else {
                switch (isPermittedEntry__19muWifiInterfaceTaskFi(wifi, 0)) {
                case 0:
                    break;
                case 1:
                    self->value644 = 2;
                    break;
                case 2:
                    selection = 0x1B;
                    break;
                }
            }

            if (selection >= 0) {
                closeWifiDlg__13muSelCharTaskFv(self);
                Message::getPrintIndexData(
                    self->message, selection, &value2C, &value30);

                openWifiMessage(self, value2C, value30);

                setAreasBusy(self);

                setState__13muSelCharTaskFiii(self, 7, 0, 0);
                self->value644 = 3;
                return;
            }
        }
    }

    if (self->value40 == 7 || self->value40 == 1)
        return;

    if (self->value61C != 0 && self->value40 != 1 && self->timer > 0) {
        --self->timer;
        if (self->timer <= 0x12C && self->timer % 60 == 0)
            g_sndSystem->playSE((SndID)0xA, -1, 0, 0, -1);

        setCounter__16muWifiCntWndTaskFii(self->value614, (self->timer + 0x3B) / 60, 0);
        if (self->timer <= 0) {
            setState__13muSelCharTaskFiii(self, 1, 0, 0);
            return;
        }
    }

    CLASSIFY_STATE();
    if (result != 2)
        return;

    if (self->value40 != 8) {
        if (fn_800D4EF0(wifi, value58, (u8*)self + 0x635, &value48) != 0) {
            closeWifiDlg__13muSelCharTaskFv(self);
            self->value636 = (u8)value48;
            setState__13muSelCharTaskFiii(self, 8, 0, value58);
        }
    }

    removeObj__13muSelCharTaskFi(self, 0xB8);
    if (canWifiEntry__13muSelCharTaskFv(self) != 0)
        addObj__13muSelCharTaskFi(self, 0xB8);

    if (hasMatchingPlayerCount())
        return;

    if (--self->value63C > 0)
        return;
    self->value63C = 0;

    if (getSelCharGameRule__19muWifiInterfaceTaskFPvb(wifi, (u8*)&value44, 0) == 0)
        return;

    state = ((u8*)g_GameGlobal->m_selCharData)[4];
    switch (state) {
    case 0xD:
        self->value604 = (((u8*)&value44)[1] >> 5) & 7;
        dispKumiteRule__13muSelCharTaskFi(self, self->value604);
        eraseAllHighScore__13muSelCharTaskFv(self);
        setHighScoreStyle__13muSelCharTaskFi(self, 3);
        result = ((muSelCharTask*)self)->getOnlinePairHighScore(&value24, &value28, &args);
        ((muSelCharTask*)self)->dispHighScore(4, result, value24);
        dispHighScoreDiffLevel__13muSelCharTaskFi(self, value28);

        if (args.m_valid != 0) {
            dispHighScorePairChar__13muSelCharTaskFiii(self, 0, args.m_charKind0, args.m_color0);
            dispHighScorePairChar__13muSelCharTaskFiii(self, 1, args.m_charKind1, args.m_color1);
        } else {
            eraseHighScorePairChar__13muSelCharTaskFi(self, 0);
            eraseHighScorePairChar__13muSelCharTaskFi(self, 1);
        }
        break;

    case 0xE:
        self->value600 = (((u8*)&value44)[1] >> 4) & 1;
        dispHomerunRule__13muSelCharTaskFi(self, self->value600);
        eraseHighScorePairChar__13muSelCharTaskFi(self, 0);
        eraseHighScorePairChar__13muSelCharTaskFi(self, 1);
        eraseAllHighScore__13muSelCharTaskFv(self);
        initDispHighScore__13muSelCharTaskFv(self);
        break;

    case 0xF:
        self->value5E0 = (((u8*)&value44)[1] >> 1) & 7;
        dispDiffLevel__13muSelCharTaskFib(self, self->value5E0, 1);
        break;

    default:
        result = (((u8*)&value44)[0] >> 2) & 3;
        if ((result != 0) != self->value5C8)
            setMeleeKind__13muSelCharTaskFb(self, result != 0);

        self->value5D4 = (((u8*)&value44)[0] >> 6) & 3;
        SYNC_PACKET();

        self->value5D8 = ((u8*)&value44)[2];
        SYNC_PACKET();

        self->value5DC = ((u8*)&value44)[3];
        SYNC_PACKET();

        dispRule__13muSelCharTaskFv(self);
        result = (((u8*)&value44)[0] >> 4) & 3;
        if (result != self->value5CC) {
            setVisibleAllPlayersHandi__13muSelCharTaskFb(self, result == 2);
            self->value5CC = (((u8*)&value44)[0] >> 4) & 3;
        }
        break;
    }

    dispWifiPrompt__13muSelCharTaskFUl(self, 0x20);
    self->value63C = 0xB4;
}
}

// TODO: clean up, give variables real names
namespace jj_6914 {

struct Cursor;
struct TokenData { char pad[0x1b8]; int kind; };
struct Token { char pad[0x10]; Cursor* cursor; TokenData* data; };
struct Cursor {
    char pad[0x84];
    float x, y, z;
    float oldX, oldY, oldZ;
    char pad9c[4];
    Token* token;
    char pada4[0x28];
    float scale;
};
struct Player {
    char pad[0x1a8];
    Cursor* cursor;
    Token* token;
    int index;
    int state;
    char pad1b8[0x24];
    int controller;
};
struct Menu { char pad[0x44]; Player* players[1]; };

extern "C" int getControllerKind__19muSelCharPlayerAreaFv(void*);
extern "C" void setControllerNo__19muSelCharPlayerAreaFi(void*, int);
extern "C" int findFreeWiiControllerNo__13muSelCharTaskFv(void*);
extern "C" int getCoinNo__13muSelCharCoinFv(void*);
extern "C" void updateMtx__13muSelCharHandFv(void*);
extern "C" void setHand__13muSelCharCoinFP13muSelCharHand(void*, void*);
extern "C" void getFacePos__13muSelCharTaskFP5Vec2fi(void*, float*, int);
extern "C" void setPos__13muSelCharCoinFRC5Vec2f(void*, float*);
extern "C" void decideCharKind__13muSelCharTaskFii(void*, int, int);
extern "C" void setPlayerKind__13muSelCharTaskFii(void*, int, int);
extern "C" int getPlayerNo__13muSelCharHandFv(void*);
extern "C" int getCursorObj__13muSelCharCoinFv(void*);
extern "C" void removeCursor__13muSelCharTaskFP8MuObject(void*, int);

extern "C" void controllerConnectProc__13muSelCharTaskFi(Menu* self, int port) {
    Player** slot = &self->players[port];
    Cursor* cursor;
    Player* player = *slot;
    cursor = player->cursor;
    gfPadStatus status;
    float pos[2];
    if (player->controller >= 0) {
        if (getControllerKind__19muSelCharPlayerAreaFv(player) == 4) {
            int available = findFreeWiiControllerNo__13muSelCharTaskFv(self);
            if (available >= 0) {
                setControllerNo__19muSelCharPlayerAreaFi(player, available);
                return;
            }
            setControllerNo__19muSelCharPlayerAreaFi(player, -1);
            if (player->state != 0) {
                Token* token = cursor->token;
                if (token) {
                    int kind;
                    int owner = getCoinNo__13muSelCharCoinFv(token);
                    if (port != owner || player->state == 2) {
                        cursor->token = 0;
                        cursor->scale = 0.75f;
                        updateMtx__13muSelCharHandFv(cursor);
                        setHand__13muSelCharCoinFP13muSelCharHand(token, 0);
                        kind = token->data->kind;
                        if (kind == 0x28) {
                            kind = 0x29;
                            getFacePos__13muSelCharTaskFP5Vec2fi(self, pos, 0x29);
                            setPos__13muSelCharCoinFRC5Vec2f(token, pos);
                        }
                        decideCharKind__13muSelCharTaskFii(self, owner, kind);
                    }
                }
                if (player->state == 1) {
                    setPlayerKind__13muSelCharTaskFii(self, port, 0);
                    slot = (Player**)self->players[player->index]->token;
                    player = (Player*)((Token*)slot)->cursor;
                    if (player && port != getPlayerNo__13muSelCharHandFv(player)) {
                        ((Cursor*)player)->token = 0;
                        ((Cursor*)player)->scale = 0.75f;
                        updateMtx__13muSelCharHandFv(player);
                        setHand__13muSelCharCoinFP13muSelCharHand(slot, 0);
                    }
                    cursor->token = (Token*)slot;
                    if (slot == 0) {
                        cursor->scale = 0.75f;
                        updateMtx__13muSelCharHandFv(cursor);
                    } else {
                        cursor->scale = 1.0f;
                        updateMtx__13muSelCharHandFv(cursor);
                    }
                    setHand__13muSelCharCoinFP13muSelCharHand(slot, cursor);
                    removeCursor__13muSelCharTaskFP8MuObject(self, getCursorObj__13muSelCharCoinFv(slot));
                }
            }
            return;
        } else if (getControllerKind__19muSelCharPlayerAreaFv(player) != 0) {
            g_gfPadSystem->getSysPadStatus(port, &status);
            if (status.m_error == 0) {
                setControllerNo__19muSelCharPlayerAreaFi(player, port);
                return;
            }
        }
    }
    if (player->controller < 0) {
        g_gfPadSystem->getSysPadStatus(port, &status);
        if (status.m_error == 0) {
            setControllerNo__19muSelCharPlayerAreaFi(player, port);
            Cursor* c = (*slot)->cursor;
            c->oldX = c->x;
            c->oldY = c->y;
            c->oldZ = c->z;
        } else {
            int available = findFreeWiiControllerNo__13muSelCharTaskFv(self);
            if (available >= 0)
                setControllerNo__19muSelCharPlayerAreaFi(player, available);
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_6C84 {


struct Vec2 {
    float x;
    float y;
};

extern "C" {
void main__13muSelCharCoinFv(void*);
Vec2 getPos__13muSelCharCoinFv(void*);
int getScreenArea__13muSelCharCoinFv(void*);
int getCollCharKind__13muSelCharTaskFP5Vec2f(void*, Vec2*);
void setCharKind__19muSelCharPlayerAreaF11MuSelchkind(void*, int);
int getCharListIdx__13muSelCharTaskFi(void*, int);
void setFaceIconMotion__13muSelCharTaskFii(void*, int, int);
void setCursor__13muSelCharTaskFiP8MuObject(void*, int, int);
void setReferFlag__13muSelCharTaskFi(void*, int);
int exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(void*, int);
int getSelCharTypeHighScoreKind__13muSelCharTaskFi(void*, int);
void updateCharHighScore__13muSelCharTaskFiii(void*, int, int, int);
int getCursorObj__13muSelCharCoinFv(void*);
}

extern "C" void moveCoin__13muSelCharTaskFi(void* self, int idx) {
    void* sub;
    void* area = *(void**)((u8*)self + idx * 4 + 0x44);
    sub = *(void**)((u8*)area + 0x1AC);
    main__13muSelCharCoinFv(sub);
    if (*(int*)((u8*)area + 0x1B4) != 0 &&
        *(int*)area == 0 &&
        *(int*)((u8*)sub + 0x18) != 1) {
        Vec2 pos;
        pos = getPos__13muSelCharCoinFv(sub);
        int n;
        if (getScreenArea__13muSelCharCoinFv(sub) == 1) {
            n = getCollCharKind__13muSelCharTaskFP5Vec2f(self, &pos);
        } else {
            n = 0x28;
        }
        if (n != *(int*)((u8*)area + 0x1B8)) {
            setCharKind__19muSelCharPlayerAreaF11MuSelchkind(area, n);
            if (n != 0x28) {
                setFaceIconMotion__13muSelCharTaskFii(self, getCharListIdx__13muSelCharTaskFi(self, n), 3);
            }
            setCursor__13muSelCharTaskFiP8MuObject(self, n, getCursorObj__13muSelCharCoinFv(sub));
            if (n != 0x29 && n != 0x28) {
                setReferFlag__13muSelCharTaskFi(self, n);
            }
            if (idx == 0 && (s32)((unsigned char*)g_GameGlobal->m_selCharData)[4] == 4) {
                void* first = *(void**)((u8*)self + 0x44);
                sub = *(void**)((u8*)area + 0x1BC);
                int result = exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(first, *(int*)((u8*)first + 0x1B8));
                ((muSelCharTask*)self)->setStockCharKind(result, (int)sub);
            }
            u8 flag;
            int r = getSelCharTypeHighScoreKind__13muSelCharTaskFi(self, (s32)((unsigned char*)g_GameGlobal->m_selCharData)[4]);
            if (&flag != NULL) {
                flag = r != 0;
            }
            int var;
            if (flag == 0) {
                var = 0;
            } else if (*(u8*)((u8*)self + 0x5FC) != 0) {
                s32 k = (s32)((unsigned char*)g_GameGlobal->m_selCharData)[4];
                int ok;
                if (k == 8 || k == 0xE) {
                    ok = 1;
                } else {
                    ok = 0;
                }
                if (ok != 0 && (u32)idx <= 1 && *(int*)((u8*)self + 0x600) == 1) {
                    var = 1;
                } else {
                    var = 0;
                }
            } else {
                var = (s32)(idx <= 0);
            }
            if (var != 0) {
                updateCharHighScore__13muSelCharTaskFiii(self, idx, n, *(int*)((u8*)self + 0x5E0));
            }
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_6FFC {

extern "C" {
s32 isPushedUnusedControllerStartButton__13muSelCharTaskFv(void);
void changeEntryModeToNormalMode__19muSelCharPlayerAreaFi(void* a, s32 b);
void setMeleeKind__13muSelCharTaskFb(void* self, u8 v);
void appearHomerunRule__13muSelCharTaskFv(void* self);
void eraseAllHighScore__13muSelCharTaskFv(void* self);
void setHighScoreStyle__13muSelCharTaskFi(void* self, s32 v);
void dispHighScorePairChar__13muSelCharTaskFiii(void* self, s32 idx, s32 a, u8 b);
void eraseHighScorePairChar__13muSelCharTaskFi(void* self, s32 idx);
void dispHighScoreDiffLevel__13muSelCharTaskFi(void* self, s32 v);
void setPlayerKind__13muSelCharTaskFii(void* self, s32 slot, s32 v);
s32 exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(void* a, s32 b);
s32 isColorIncButtonPushed__19muSelCharPlayerAreaFv(void* a);
s32 isColorDecButtonPushed__19muSelCharPlayerAreaFv(void* a);
s32 getCoinNo__13muSelCharCoinFv(void* a);
s32 getScreenArea__13muSelCharHandFv(void* a);
void incTeamColor__19muSelCharPlayerAreaFv(void* a);
void decTeamColor__19muSelCharPlayerAreaFv(void* a);
void incCharColorNo__19muSelCharPlayerAreaFv(void* a);
void decCharColorNo__19muSelCharPlayerAreaFv(void* a);
void sendSystemCharKind__19muSelCharPlayerAreaFv(void* a);
void setMode__13muSelCharCoinFiP13muSelCharHand(void* a, s32 b, void* c);
void catchCoin__13muSelCharHandFP13muSelCharCoin(void* a, void* b);
void takeCoin__13muSelCharHandFP13muSelCharCoin(void* a, void* b);
void buttonProcInPlayerArea__13muSelCharTaskFiP11gfPadStatus(void* self, s32 slot, gfPadStatus* p);
void playSE__9sndSystemF5SndIDiiii(void* self, s32 id, s32 a, s32 b, s32 c, s32 d);
void getSysPadStatus__11gfPadSystemFiP11gfPadStatus(void* self, s32 idx, gfPadStatus* p);
}

struct SelVec2 {
    f32 x;
    f32 y;
};

struct SelF {
    f32 v;
    f32 w;
};

static inline SelVec2 selGetPos(u8* h) {
    SelVec2 r;
    r.y = *(f32*)(h + 0x94);
    r.x = *(f32*)(h + 0x90);
    return r;
}

extern "C" void buttonProc__13muSelCharTaskFi(muSelCharTask* self, s32 slot) {
    gfPadStatus sp48;
    muSelCharScorePair out;
    int spC;
    int sp8;
    u8* hand;
    s32 bit;
    s32 n;
    s32 r27;
    u8* a2;
    u8* other;
    u8* area;
    u8* var3;
    s32 r3v;
    s32 idx;
    s32 state;
    s32 cls;
    s32 flag;

    area = (u8*)self->m_selCharPlayerAreas[slot];
    hand = *(u8**)(area + 0x1A8);
    if (*(s32*)area == 2) {
        s32 t = isPushedUnusedControllerStartButton__13muSelCharTaskFv();
        if (t >= 0) {
            changeEntryModeToNormalMode__19muSelCharPlayerAreaFi(area, t);
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0x1EEF, -1, 0, 0, -1);
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0x26, -1, 0, 0, -1);
            *((u8*)self + 0x5FC) = 1;
            setMeleeKind__13muSelCharTaskFb(self, *((u8*)self + 0x5C8));
            s32 s0 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
            s32 f0;
            if (s0 == 8 || s0 == 0xE) {
                f0 = 1;
            } else {
                f0 = 0;
            }
            if (f0 != 0) {
                appearHomerunRule__13muSelCharTaskFv(self);
            }
            eraseAllHighScore__13muSelCharTaskFv(self);
            setHighScoreStyle__13muSelCharTaskFi(self, 3);
            s32 r = self->getPairHighScore(*(s32*)((u8*)self + 0x5E0), &sp8, &spC, &out);
            self->dispHighScore(4, r, sp8);
            if (out.m_valid != 0) {
                dispHighScorePairChar__13muSelCharTaskFiii(self, 0, out.m_charKind0, out.m_color0);
                dispHighScorePairChar__13muSelCharTaskFiii(self, 1, out.m_charKind1, out.m_color1);
            } else {
                eraseHighScorePairChar__13muSelCharTaskFi(self, 0);
                eraseHighScorePairChar__13muSelCharTaskFi(self, 1);
            }
            s32 s1 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
            if (s1 != 7) {
                dispHighScoreDiffLevel__13muSelCharTaskFi(self, spC);
            }
            s32 s2 = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
            if (s2 == 7) {
                dispHighScoreDiffLevel__13muSelCharTaskFi(self, *(s32*)((u8*)self + 0x5E0));
            }
        }
    }
    idx = *(s32*)(area + 0x1DC);
    if (idx >= 0) {
        getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, idx, &sp48);
        s32 hs = *(s32*)(hand + 0xA4);
        if (hs != 0 && hs != 4) {
            self->handModeProc(slot);
            return;
        }
        SelF fx;
        SelVec2 vb;
        SelVec2 va;
        SelF fy;
        f32 ty = *(f32*)(hand + 0x94);
        f32 tx = *(f32*)(hand + 0x90);
        va.x = tx;
        va.y = ty;
        ((u32*)&vb)[0] = ((u32*)&va)[0];
        ((u32*)&vb)[1] = ((u32*)&va)[1];
        f32 by = vb.y;
        f32 bx = vb.x;
        fx.v = bx;
        fy.w = by;
        if (getScreenArea__13muSelCharHandFv(hand) != 2 && *(s32*)(area + 0x1B4) == 0 && *(u8**)(hand + 0xA0) != 0 && slot == getCoinNo__13muSelCharCoinFv(*(u8**)(hand + 0xA0))) {
            setPlayerKind__13muSelCharTaskFii(self, slot, 1);
        }
        bit = (((u32*)&sp48)[3] >> 9) & 1;
        r27 = isColorIncButtonPushed__19muSelCharPlayerAreaFv(area);
        r3v = isColorDecButtonPushed__19muSelCharPlayerAreaFv(area);
        if ((r27 != 0 || r3v != 0) && (s32)((unsigned char*)g_GameGlobal->m_selCharData)[4] != 0x11) {
            if (*(u8**)(hand + 0xA0) != 0) {
                var3 = (u8*)self->m_selCharPlayerAreas[getCoinNo__13muSelCharCoinFv(*(u8**)(hand + 0xA0))];
            } else {
                var3 = area;
            }
            if (*((u8*)self + 0x5C8) != 0) {
                n = *(s32*)(var3 + 0x1B0);
                a2 = (u8*)self->m_selCharPlayerAreas[n];
                if (r27 != 0) {
                    incTeamColor__19muSelCharPlayerAreaFv(a2);
                } else {
                    decTeamColor__19muSelCharPlayerAreaFv(a2);
                }
                state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
                if (state >= 0 && state < 4) {
                    cls = 1;
                } else {
                    cls = 0;
                }
                if (cls != 0) {
                    cls = 0;
                } else {
                    if (state >= 4 && state < 0xC) {
                        cls = 1;
                    } else {
                        cls = 0;
                    }
                    if (cls != 0) {
                        cls = 1;
                    } else {
                        if (state >= 0xC && state < 0x10) {
                            flag = 1;
                        } else {
                            flag = 0;
                        }
                        cls = 3;
                        if (flag != 0) {
                            cls = 2;
                        }
                    }
                }
                if (cls == 0) {
                    goto zero_lbl;
                }
                {
                    if (state >= 0 && state < 4) {
                        flag = 1;
                    } else {
                        flag = 0;
                    }
                    if (flag != 0) {
                        cls = 0;
                    } else {
                        if (state >= 4 && state < 0xC) {
                            flag = 1;
                        } else {
                            flag = 0;
                        }
                        if (flag != 0) {
                            cls = 1;
                        } else {
                            if (state >= 0xC && state < 0x10) {
                                flag = 1;
                            } else {
                                flag = 0;
                            }
                            cls = 3;
                            if (flag != 0) {
                                cls = 2;
                            }
                        }
                    }
                    if (cls != 1) {
                        goto one_lbl;
                    }
                }
zero_lbl:
                cls = 0;
                goto end_lbl;
one_lbl:
                cls = 1;
end_lbl:
                if (cls != 0) {
                    fn_800CA5F8(g_muWifiInterfaceTask, n, *(s32*)(a2 + 0x1C0));
                }
                sendSystemCharKind__19muSelCharPlayerAreaFv(a2);
            } else {
                a2 = (u8*)self->m_selCharPlayerAreas[*(s32*)(var3 + 0x1B0)];
                if (r27 != 0) {
                    incCharColorNo__19muSelCharPlayerAreaFv(a2);
                } else {
                    decCharColorNo__19muSelCharPlayerAreaFv(a2);
                }
                sendSystemCharKind__19muSelCharPlayerAreaFv(a2);
            }
            if (slot == 0 && (s32)((unsigned char*)g_GameGlobal->m_selCharData)[4] == 4) {
                s32 v1 = *(s32*)(area + 0x1BC);
                s32 v2 = exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(area, *(s32*)(area + 0x1B8));
                self->setStockCharKind(v2, v1);
            }
            playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
        }
        if (bit != 0) {
            other = *(u8**)((u8*)self->m_selCharPlayerAreas[slot] + 0x1AC);
            if (*(s32*)(area + 0x1B4) != 0) {
                if (*(s32*)(hand + 0xA0) == 0 && *(s32*)(other + 0x10) == 0 && *(s32*)(hand + 0xA4) == 0) {
                    if (getScreenArea__13muSelCharHandFv(hand) == 1) {
                        setMode__13muSelCharCoinFiP13muSelCharHand(other, 1, hand);
                        catchCoin__13muSelCharHandFP13muSelCharCoin(hand, other);
                    } else {
                        takeCoin__13muSelCharHandFP13muSelCharCoin(hand, other);
                        setMode__13muSelCharCoinFiP13muSelCharHand(other, 2, hand);
                    }
                    playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
                }
                return;
            }
        }
        if (getScreenArea__13muSelCharHandFv(hand) == 1) {
            self->buttonProcInFaceArea(slot, &sp48);
            return;
        }
        self->buttonProcInAllArea(slot, &sp48);
        buttonProcInPlayerArea__13muSelCharTaskFiP11gfPadStatus(self, slot, &sp48);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_95B8 {


extern "C" void setPlayerKind__19muSelCharPlayerAreaFi(void*, int);
extern "C" void setNameNo__19muSelCharPlayerAreaFi(void*, int);
extern "C" void addDisableNameList__19muSelCharPlayerAreaFi(void*, int);
extern "C" void delDisableNameList__19muSelCharPlayerAreaFi(void*, int);

extern "C" void setPlayerKind__13muSelCharTaskFii(void* self, int index, int value, int selected) {
    char* item = *(char**)((char*)self + 0x44 + index * 4);
    setPlayerKind__19muSelCharPlayerAreaFi(item, value);

    int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    int valid;
    if (state >= 0 && state < 4)
        valid = 1;
    else
        valid = 0;

    if (valid) {
        selected = *(int*)(item + 0x1c8);
        if (selected >= 0) {
            if (value == 1) {
                if (selected >= 0) {
                    char* other;
                    char* cursor = (char*)self;
                    int i = 0;
                    int count = *(int*)((char*)self + 0x648);

                    for (; i < count; cursor += 4, i++) {
                        if (index != i) {
                            other = *(char**)(cursor + 0x44);
                            if (*(int*)(other + 0x1b4) == 1 &&
                                *(int*)(other + 0x1c8) >= 0 &&
                                selected == *(int*)(other + 0x1c8)) {
                                setNameNo__19muSelCharPlayerAreaFi(item, -1);
                                selected = -1;
                                break;
                            }
                        }
                    }

                    if (selected >= 0) {
                        char* cursor = (char*)self;
                        int i = 0;
                        while (i < *(int*)((char*)self + 0x648)) {
                            if (i != index) {
                                char* other = *(char**)(cursor + 0x44);
                                int active;
                                if (*(int*)(other + 0x200) != 0 &&
                                    *(int*)(other + 0x1fc) == 0)
                                    active = 1;
                                else
                                    active = 0;
                                if (active)
                                    addDisableNameList__19muSelCharPlayerAreaFi(other, selected);
                            }
                            cursor += 4;
                            i++;
                        }
                    }
                }
            } else if (selected >= 0) {
                int i = 0;
                char* cursor = (char*)self;
                while (i < *(int*)((char*)self + 0x648)) {
                    if (i != index) {
                        char* other = *(char**)(cursor + 0x44);
                        int active;
                        if (*(int*)(other + 0x200) != 0 &&
                            *(int*)(other + 0x1fc) == 0)
                            active = 1;
                        else
                            active = 0;
                        if (active)
                            delDisableNameList__19muSelCharPlayerAreaFi(other, selected);
                    }
                    cursor += 4;
                    i++;
                }
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_AA74 {

extern "C" {
int getTeamColor__19muWifiInterfaceTaskFi(void*, int);

static inline int mode(int s) {
    int r;
    if (s >= 0 && s < 4) r = 1; else r = 0;
    if (r != 0) return 0;
    if (s >= 4 && s < 0xc) r = 1; else r = 0;
    if (r != 0) return 1;
    int q;
    if (s >= 0xc && s < 0x10) q = 1; else q = 0;
    r = 3;
    if (q != 0) r = 2;
    return r;
}

int isReady__13muSelCharTaskFv(void* self) {
    char* base = (char*)self;
    int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    if (mode(state) == 0) {
        int n = *(int*)(base + 0x648);
        int c = 0;
        for (int i = 0; i < n; i++) {
            char* p = ((char**)base)[i + 0x11];
            if (*(int*)(p + 0x1b4) != 0) c++;
        }
        if (c < 2) return 0;
    } else {
        if (*(int*)(*(char**)(base + 0x44) + 0x1b4) == 0) return 0;
    }
    char* c1 = base;
    char* p1;
    int n = *(int*)(base + 0x648);
    for (int i = 0; i < n; i++, c1 += 4) {
        p1 = *(char**)(c1 + 0x44);
        if (*(int*)(p1 + 0x1dc) >= 0) {
            int v = *(int*)(*(char**)(p1 + 0x1a8) + 0xa4);
            if (v != 0 && v != 3) return 0;
        }
    }
    {
        char* c = base;
        char* p;
        for (int i = 0; i < n; i++, c += 4) {
            p = *(char**)(c + 0x44);
            if (*(int*)(p + 0x1ac) != 0 && *(int*)(p + 0x1b4) != 0 && *(int*)p != 2 && *(int*)(*(char**)(p + 0x1a8) + 0xa0) != 0) return 0;
        }
    }
    {
        char* p;
        char* c = base;
        for (int i = 0; i < n; i++, c += 4) {
            p = *(char**)(c + 0x44);
            if (*(int*)p == 0 && *(int*)(p + 0x1b4) != 0 && *(int*)(p + 0x1b8) == 0x28) return 0;
        }
    }
    if (*(unsigned char*)(base + 0x5c8) != 0) {
        int f;
        if (mode(state) == 0 || mode(state) == 1)
            f = 0;
        else
            f = 1;
        if (f == 0) {
            int cnt[3] = {0, 0, 0};
            char* cursor = base;
            for (int i = 0; i < *(int*)(base + 0x648); cursor += 4, i++) {
                char* p = *(char**)(cursor + 0x44);
                if (*(int*)p == 1) {
                    int t = getTeamColor__19muWifiInterfaceTaskFi(g_muWifiInterfaceTask, i);
                    if (t >= 0 && t < 3) cnt[t]++;
                } else if (*(int*)(p + 0x1b4) != 0) {
                    cnt[*(int*)(p + 0x1c0)]++;
                }
            }
            int k = 0;
            if (cnt[0] > 0) k = 1;
            if (cnt[1] > 0) k++;
            if (cnt[2] > 0) k++;
            if (k <= 1) return 0;
        }
    }
    return 1;
}
}
}

// The A button over the pictures of the characters: the hand puts its coin down, or takes the coin under it.
void muSelCharTask::buttonProcInFaceArea(int areaIdx, gfPadStatus* pad) {
    muSelCharHand* hand = m_selCharPlayerAreas[areaIdx]->m_selCharHand;
    if (pad->m_buttonsPressedThisFrame.bits & 0x100) {
        muSelCharCoin* coin = hand->m_selCharCoin;
        muSelCharPlayerArea* area;
        muSelCharCoin* takenCoin;
        int charKind;
        if (coin != nullptr) {
            area = m_selCharPlayerAreas[coin->getCoinNo()];
            charKind = area->m_charKind;
            if (charKind != 0x28) {
                coin->setHand(nullptr);
                hand->putCoin();
                g_sndSystem->playSE((SndID)9, -1, 0, 0, -1);
                decideCharKind(area->m_areaIdx, charKind);
            }
        } else {
            int arg;
            if (hand->getCollKind(&arg, nullptr) == 1) {
                takenCoin = m_selCharPlayerAreas[arg]->m_selCharCoin;
                hand->m_selCharCoin = takenCoin;
                if (!takenCoin) {
                    hand->m_scale = 0.75f;
                    hand->updateMtx();
                } else {
                    hand->m_scale = 1.0f;
                    hand->updateMtx();
                }
                takenCoin->setHand(hand);
                g_sndSystem->playSE((SndID)8, -1, 0, 0, -1);
                hand->setCharAnimID(6, false);
                Vec2f pos;
                pos = takenCoin->getPos();
                hand->m_pos.m_x = pos.m_x;
                hand->m_pos.m_y = pos.m_y;
                hand->updateMtx();
                arrangeCoinPrio(arg);
            }
        }
    }
}

// The high score of two players together, with the characters and the colors that made it.
int muSelCharTask::getPairHighScore(int difficulty, int* style, int* level, muSelCharScorePair* pair) {
    u8 selCharType = getSelCharType();
    int offset = getSelCharTypeHighScoreKind(selCharType) * 6;
    const u8* styles = sHighScoreStyles[0] + offset;
    gmGlobalRecord::PairRecord* record = &g_GameGlobal->m_record->m_pairRecord;
    int lv = -1;
    gmGlobalRecord::PairRecord::Chars* chars = nullptr;
    bool flag = false;
    int score;
    switch (selCharType) {
    case 5:
        lv = record->unk0_8 - 1;
        score = record->scores[0];
        if (record->unk0_1) {
            chars = &record->pairs[0];
        }
        break;
    case 6:
        lv = record->unk0_5 - 1;
        score = record->scores[1];
        if (record->unk0_0) {
            chars = &record->pairs[1];
        }
        break;
    case 7:
        score = record->targets[difficulty].score;
        if (record->targets[difficulty].hasChars) {
            chars = &record->targets[difficulty].chars;
        }
        if (record->targets[difficulty].cleared) {
            flag = true;
        }
        break;
    case 8:
        score = record->scores[2];
        if (record->unk2_15) {
            chars = &record->pairs[2];
        }
        break;
    case 9:
        switch (m_kumiteType) {
        case 0:
            score = record->scores[3];
            if (record->unk2_14) {
                chars = &record->pairs[3];
            }
            if (record->unk0_14) {
                flag = true;
            }
            break;
        case 1:
            score = record->scores[4];
            if (record->unk2_13) {
                chars = &record->pairs[4];
            }
            if (record->unk0_13) {
                flag = true;
            }
            break;
        case 2:
            score = record->scores[5];
            if (record->unk2_12) {
                chars = &record->pairs[5];
            }
            if (record->unk0_12) {
                flag = true;
            }
            break;
        case 3:
            score = record->scores[6];
            if (record->unk2_11) {
                chars = &record->pairs[6];
            }
            if (record->unk0_11) {
                flag = true;
            }
            break;
        case 4:
            score = record->scores[7];
            if (record->unk2_10) {
                chars = &record->pairs[7];
            }
            break;
        case 5:
            score = record->scores[8];
            if (record->unk2_9) {
                chars = &record->pairs[8];
            }
            break;
        }
        break;
    }
    if (chars != nullptr) {
        pair->m_valid = true;
        pair->m_charKind0 = chars->char0;
        pair->m_color0 = chars->color0;
        pair->m_charKind1 = chars->char1;
        pair->m_color1 = chars->color1;
    } else {
        pair->m_valid = false;
    }
    if (style != nullptr) {
        int s0 = styles[0];
        if (styles[1] != 7 && (lv >= 0 || flag)) {
            s0 = styles[1];
        }
        *style = s0;
    }
    if (level != nullptr) {
        *level = lv;
    }
    return score;
}

// The same for the modes that are played online.
int muSelCharTask::getOnlinePairHighScore(int* style, int* level, muSelCharScorePair* pair) {
    u8 selCharType = getSelCharType();
    int offset = getSelCharTypeHighScoreKind(selCharType) * 6;
    const u8* styles = sHighScoreStyles[0] + offset;
    gmGlobalRecord::OnlinePairRecord* record = &g_GameGlobal->m_record->m_onlinePairRecord;
    int lv = -1;
    gmGlobalRecord::OnlinePairRecord::Chars* chars = nullptr;
    bool flag = false;
    int score;
    switch (selCharType) {
    case 15:
        lv = record->flags.unk0_8 - 1;
        score = record->scores[0];
        if (record->flags.unk0_7) {
            chars = &record->pairs[0];
        }
        break;
    case 14:
        score = record->scores[1];
        if (record->flags.unk0_6) {
            chars = &record->pairs[1];
        }
        break;
    case 13:
        switch (m_kumiteType) {
        case 0:
            score = record->scores[2];
            if (record->flags.unk0_5) {
                chars = &record->pairs[2];
            }
            if (record->flags.unk0_14) {
                flag = true;
            }
            break;
        case 1:
            score = record->scores[3];
            if (record->flags.unk0_4) {
                chars = &record->pairs[3];
            }
            if (record->flags.unk0_13) {
                flag = true;
            }
            break;
        case 2:
            score = record->scores[4];
            if (record->flags.unk0_3) {
                chars = &record->pairs[4];
            }
            if (record->flags.unk0_12) {
                flag = true;
            }
            break;
        case 3:
            score = record->scores[5];
            if (record->flags.unk0_2) {
                chars = &record->pairs[5];
            }
            if (record->flags.unk0_11) {
                flag = true;
            }
            break;
        case 4:
            score = record->scores[6];
            if (record->flags.unk0_1) {
                chars = &record->pairs[6];
            }
            break;
        case 5:
            score = record->scores[7];
            if (record->flags.unk0_0) {
                chars = &record->pairs[7];
            }
            break;
        }
        break;
    }
    if (chars != nullptr) {
        pair->m_valid = true;
        pair->m_charKind0 = chars->char0;
        pair->m_color0 = chars->color0;
        pair->m_charKind1 = chars->char1;
        pair->m_color1 = chars->color1;
    } else {
        pair->m_valid = false;
    }
    if (style != nullptr) {
        int s0 = styles[0];
        if (styles[1] != 7 && (lv >= 0 || flag)) {
            s0 = styles[1];
        }
        *style = s0;
    }
    if (level != nullptr) {
        *level = lv;
    }
    return score;
}

void muSelCharTask::updateCharHighScore(int line, int selchKind, int difficulty) {
    int type = getSelCharType();
    getSelCharTypeData__13muSelCharTaskFi(type);
    static const int sMsgIdx[] = { 2, 6, 2 };
    int msgIdx;
    if (type == 10) {
        msgIdx = 5;
    } else {
        msgIdx = sMsgIdx[line];
    }
    int style;
    int level;
    if (selchKind >= 0 && selchKind < 0x28) {
        int charKind = exchangeMuSelchkindToMuCharKind__6muMenuFiii(selchKind);
        int score = getCharHighScore(charKind, difficulty, &style, &level);
        dispHighScore(msgIdx, score, style);
    } else {
        eraseHighScore(msgIdx);
        level = -1;
    }
    if (getSelCharType() != 7) {
        dispHighScoreDiffLevel(level);
    }
}

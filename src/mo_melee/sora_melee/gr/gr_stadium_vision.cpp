#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <gr/gr_stadium_vision.h>
#include <ms/ms_message.h>
#include <mu/menu.h>
#include <st/stage.h>

// The big screen of the Pokemon Stadium stages: a stadium model with five text buffers drawn on its screen node.

grStadiumVision* grStadiumVision::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grStadiumVision* ground = new (Heaps::StageInstance) grStadiumVision(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    ground->setupMelee();
    return ground;
}

grStadiumVision::grStadiumVision(const char* taskName) : grStadium(taskName) {
    m_unk19E = 0;
    m_isDisplay = true;
    m_flag6 = false;
    m_flag5 = false;
    m_flag4 = false;
    m_unk16C = 60.0f;
    m_screenKind = 0;
    m_unk19E = 0;
    m_message = NULL;
    m_miscData = NULL;
    m_unk174 = 0.9f;
    m_unk178 = 0.9f;
    m_unk17C = 38.0f;
    m_unk180 = 32.0f * m_unk174;
    m_unk184 = 0.6f;
    m_unk190 = -190;
    m_unk194 = -120;
    m_unk192 = 190;
    m_unk196 = 90;
    m_unk198 = -11;
    m_unk19A = -22;
    m_unk19C = -1;
    m_screenMode = 0;
    m_unk188 = 4.5f * m_unk180;
    m_unk18C = 1.6f * m_unk174;
}

void grStadiumVision::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_message = new (Heaps::StageInstance) Message(10, Heaps::StageInstance);
    m_message->allocMsgBuf(0x100, 5, Heaps::StageInstance);
    for (int i = 0; i < 5; i++) {
        m_message->attachMsgBuf(i, m_sceneModels[0], "AuroraVisionFont", 0, 3, 0.0625f);
    }
}

grStadiumVision::~grStadiumVision() {
    if (m_message != NULL) {
        delete m_message;
        m_message = NULL;
    }
}

// The text of the screen: a line for every picture, or the state of the fight (the players, the time and who leads).
void grStadiumVision::update(float deltaFrame) {
    // MATCH-ONLY: the comma expression gives the pointer the register it has in the original.
    gmGlobalModeMelee* melee = (0, g_GameGlobal->m_modeMelee);
    int place;
    if (!m_isDisplay) {
        return;
    }
    m_message->changeMsgBuf(0);
    m_message->clearMsgBuf();
    m_message->setFace(4);
    m_message->setFixedWidth(-1.0f);
    m_message->setWindow(m_unk190, m_unk194, m_unk192, m_unk196);
    m_message->setDrawFlag(1, 3);
    m_message->setColor(0xFFFFFFFF);
    switch (m_screenMode) {
        case 1:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x13);
            m_message->writeString("\n");
            break;
        case 7:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x14);
            m_message->writeString("\n");
            break;
        case 2:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0xE);
            m_message->writeString("\n");
            break;
        case 3:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0xF);
            m_message->writeString("\n");
            break;
        case 4:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x10);
            m_message->writeString("\n");
            break;
        case 5:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x11);
            m_message->writeString("\n");
            break;
        case 6:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x12);
            m_message->writeString("\n");
            break;
        case 8:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x15);
            m_message->writeString("\n");
            break;
        case 9:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x16);
            m_message->writeString("\n");
            break;
        case 12:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x17);
            m_message->writeString("\n");
            break;
        case 10:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x19);
            m_message->writeString("\n");
            break;
        case 11:
            m_message->setScale(m_unk18C, m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x18);
            m_message->writeString("\n");
            break;
        case 15:
            m_message->setScale(0.5f * m_unk18C, 0.5f * m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x1A);
            m_message->writeString("\n");
            break;
        case 16:
            m_message->setScale(0.5f * m_unk18C, 0.5f * m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x1B);
            m_message->writeString("\n");
            break;
        case 17:
            m_message->setScale(0.5f * m_unk18C, 0.5f * m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x1C);
            m_message->writeString("\n");
            break;
        case 18:
            m_message->setScale(0.5f * m_unk18C, 0.5f * m_unk18C);
            m_message->setCursorY(m_unk188);
            m_message->writeIndexData(m_miscData, 0x1D);
            m_message->writeString("\n");
            break;
        case 14: {
            m_message->setScale(m_unk174, m_unk178);
            m_message->setCursorY(m_unk17C);
            m_message->writeIndexData(m_miscData, 0);
            m_message->writeString("\n");
            m_message->setCursorY(m_unk17C + m_unk180);
            m_message->setColor(0xE0E0FFFF);
            m_message->writeIndexData(m_miscData, m_screenKind + 1);
            m_message->writeString("\n");
            m_message->setCursorY(m_unk17C + 2.0f * m_unk180);
            m_message->setColor(0xFFFFFFFF);
            m_message->writeIndexData(m_miscData, 6);
            m_message->writeString("\n");
            int playerNum = 0;
            if (melee->m_playersInitData[0].m_state != 3) {
                playerNum++;
            }
            if (melee->m_playersInitData[1].m_state != 3) {
                playerNum++;
            }
            if (melee->m_playersInitData[2].m_state != 3) {
                playerNum++;
            }
            if (melee->m_playersInitData[3].m_state != 3) {
                playerNum++;
            }
            if (playerNum != 0) {
                u32 twoRows = 0;
                if (playerNum >= 3) {
                    twoRows = 1;
                }
                place = 0;
                for (int i = 0; i < 4; i++) {
                    m_message->changeMsgBuf(i + 1);
                    m_message->clearMsgBuf();
                    if (melee->m_playersInitData[i].m_state != 3) {
                        int entryId = g_ftManager->getEntryId(i);
                        if (entryId != -1) {
                            int kind = muMenu::exchangeGmCharacterKind2MuStockchkind(g_ftManager->getResultFighterGmKind(entryId));
                            switch (kind) {
                                case 0x17:
                                    kind = 3;
                                    break;
                            }
                            if (twoRows == 1) {
                                switch (place) {
                                    case 0:
                                        m_message->setWindow(m_unk190 / 2 - (m_unk192 / 2 - 3), m_unk19A, m_unk190 / 2 + (m_unk192 / 2 - 3), m_unk19A);
                                        break;
                                    case 1:
                                        m_message->setWindow(m_unk190 / 2 - (m_unk192 / 2 - 3), m_unk19C, m_unk190 / 2 + (m_unk192 / 2 - 3), m_unk19C);
                                        break;
                                    case 2:
                                        m_message->setWindow(m_unk192 / 2 - (m_unk192 / 2 - 3), m_unk19A, m_unk192 / 2 + (m_unk192 / 2 - 3), m_unk19A);
                                        break;
                                    case 3:
                                        m_message->setWindow(m_unk192 / 2 - (m_unk192 / 2 - 3), m_unk19C, m_unk192 / 2 + (m_unk192 / 2 - 3), m_unk19C);
                                        break;
                                }
                            } else if (place == 0 || place == 2) {
                                m_message->setWindow(m_unk190 / 2 - (m_unk192 / 2 - 3), m_unk198, m_unk190 / 2 + (m_unk192 / 2 - 3), m_unk198);
                            } else {
                                m_message->setWindow(m_unk192 / 2 - (m_unk192 / 2 - 3), m_unk198, m_unk192 / 2 + (m_unk192 / 2 - 3), m_unk198);
                            }
                            m_message->setDrawFlag(1, 3);
                            m_message->setFixedWidth(-1.0f);
                            m_message->setWidthModeAuto(1);
                            m_message->setFace(4);
                            m_message->setScale(m_unk174 * m_unk184, m_unk178 * m_unk184);
                            m_message->setCursorY(19.0f);
                            m_message->setColor(0xE0E0FFFF);
                            m_message->printf(muMenu::exchangeMuStockchkind2MuCharName(kind));
                            m_message->setColor(0xFFFFFFFF);
                            place++;
                        }
                    }
                }
            }
            if (melee->m_meleeInitData.m_gameRule != Game_Rule_Time) {
                return;
            }
            m_message->changeMsgBuf(0);
            m_message->setScale(m_unk174, m_unk178);
            m_message->setCursorY(m_unk17C + 4.5f * m_unk180);
            m_message->setColor(0xFFFFFFFF);
            m_message->writeIndexData(m_miscData, 7);
            m_message->writeString("\n");
            m_message->setCursorY(m_unk17C + 5.5f * m_unk180);
            m_message->setColor(0xE0E0FFFF);
            u32 frames = g_Stage->getFrameRuleTime();
            if (frames >= 21600000) {
                m_message->printf("%02d:%02d %02d", 99, 59, 99);
            } else {
                int hours = frames / 216000;
                frames %= 216000;
                int minutes = frames / 3600;
                frames %= 3600;
                int seconds = frames / 60;
                frames %= 60;
                u32 second = 60; // MATCH-ONLY: the original converts this number at run time
                int hundredths = 100.0f * frames / second;
                minutes += hours * 60;
                if (minutes >= 99) {
                    minutes = 99;
                }
                if (seconds >= 59) {
                    seconds = 59;
                }
                if (minutes != 0 || minutes != 0 || hundredths != 0) {
                    m_message->printf("%02d:%02d %02d", minutes, seconds, hundredths);
                }
            }
            break;
        }
        case 13: {
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            int line = 0;
            m_message->setScale(m_unk174, m_unk178);
            m_message->setCursorY(m_unk17C);
            m_message->writeIndexData(m_miscData, 8);
            m_message->writeString("\n");
            for (int rank = 0; rank < 1; rank++) {
                for (int i = 0; i < 4; i++) {
                    if (melee->m_playersInitData[i].m_state != 3) {
                        if (rank == result->m_playersResultInfo[melee->m_playersInitData[i].m_playerNo].m_unkF) {
                            int entryId = g_ftManager->getEntryId(i);
                            if (entryId != -1) {
                                int kind = muMenu::exchangeGmCharacterKind2MuStockchkind(g_ftManager->getResultFighterGmKind(entryId));
                                switch (kind) {
                                    case 0x17:
                                        kind = 3;
                                        break;
                                }
                                m_message->setCursorY(m_unk17C + m_unk180 * (line + 2));
                                if (line == 0) {
                                    m_message->setColor(0xFF0000FF);
                                } else {
                                    m_message->setColor(0xFFFFFFFF);
                                }
                                m_message->printf(muMenu::exchangeMuStockchkind2MuCharName(kind));
                                m_message->writeString("\n");
                                line++;
                            }
                        }
                    }
                }
            }
            break;
        }
    }
    grStadium::update(deltaFrame);
}

void grStadiumVision::setDisplay(bool display) {
    m_isDisplay = display;
    if (!m_isDisplay) {
        for (int i = 0; i < 5; i++) {
            m_message->changeMsgBuf(i);
            m_message->clearMsgBuf();
        }
    }
}

#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <math.h>
#include <ms/ms_message.h>
#include <ms/ms_tag_processor.h>
#include <mu/mu_wifi_friend_list.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nw4r/math/math_arithmetic.h>
#include <nt/nt_match.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// The friend list of the Wi-Fi menu: the steps of the profile of the player (the icon, the name, the four short comments
// and the comment that the friends see) and the window with the icons.

static void playSE(int id) {
    g_sndSystem->playSE((SndID)id, -1, 0, 0, -1);
}

// ScnGroup::PushBack: adds an object at the end of the group.
static void pushBack(nw4r::g3d::ScnGroup* group, nw4r::g3d::ScnObj* obj) {
    group->Insert(group->sceneItemsCount, obj);
}

// Shows one of the short comments; a long one is split into two rows of ten letters.
static void printApeal(muWifiFriendListTask* task, int index, const char* text) {
    char buf[0x54];
    if (msTagProcessor::strlenUtf8(text, 0x7FFF) > 10) {
        buf[0] = '\0';
        Message::appendSubstr(buf, text, 0, 10);
        int len = strlen(buf);
        char* end = buf + len;
        *end = '\n';
        strcpy(end + 1, text + len);
    } else {
        strcpy(buf, text);
    }
    task->m_msg->printf(index + 0x26, buf);
}

// Puts the line under the letter that is typed; the short comments use the second half of the animation.
void muWifiFriendListTask::setNameLineFrame(int caret, bool isApeal) {
    float frame = (float)caret;
    if (isApeal) {
        frame += 20.0f;
    }
    m_objs[Obj_NameLine]->setFrameNode(frame);
}

// Moves the list of the icons to m_iconScrollTop.
void muWifiFriendListTask::iconListWndScrollMain() {
    float distance = (float)m_iconScrollTop - m_iconScrollPos;
    if (0.0f != distance) {
        if (nw4r::math::FAbs(distance) >= 0.01f) {
            m_iconScrollPos += distance / 5.0f;
        } else {
            m_iconScrollPos = (float)m_iconScrollTop;
        }
        dispIconList(m_iconScrollPos);
        dispIconListCursor(m_iconColumn, m_iconRow);
    }
}

// Shows the icons with the row of the number pos (it can be between two rows) at the top, and moves the scroll bar.
void muWifiFriendListTask::dispIconList(float pos) {
    int numIcons = m_numIcons;
    nw4r::g3d::ScnMdlExpand* icons = m_groups[Group_Icons];
    Vec3f nodePos;
    for (int i = 0; i < NumIconObjs; i++) {
        icons->Remove(m_objs[Obj_Icon + i]->m_sceneModel);
    }

    int numRows = NumVisibleIconRows;
    float offset = fmod(pos, 1.0);
    if (0.0f != offset) {
        numRows = NumVisibleIconRows + 1;
    }
    MuObject* posObj = m_objs[Obj_IconPos];
    int objNo = 0;
    int iconNo = (int)pos * IconColumns;
    for (int row = 0; row < numRows && iconNo < numIcons; row++) {
        for (int column = 0; column < IconColumns; column++, iconNo++, objNo++) {
            char node[8];
            sprintf(node, "pos%02d", objNo);
            if (iconNo < numIcons) {
                int obj = Obj_Icon + objNo;
                pasteIconListTex(obj, &m_iconList[iconNo]);
                icons->PushBack(m_objs[obj]->m_sceneModel, node);
            }
            posObj->getPos(&nodePos, node);
            nodePos.m_y = 2.6f + 6.4f * ((float)-row + offset);
            posObj->setPos(&nodePos, node);
        }
    }

    int numAllRows = getNumIconRows();
    if (numAllRows > NumVisibleIconRows) {
        // the length for the rows that are seen, then the position
        const float barHeight = -32.0f;
        MuObject* bar = m_objs[Obj_IconScrollBar];
        bar->getPos(&nodePos, "downN");
        float ratio = 6.0f / (float)numAllRows;
        nodePos.m_y = -2.0f + barHeight * ratio;
        bar->setPos(&nodePos, "downN");
        bar->getPos(&nodePos, "upN");
        float height = nw4r::math::FAbs(barHeight);
        float barLength = height * ratio;
        nodePos.m_y = pos / (float)(numAllRows - NumVisibleIconRows) * -(height - barLength);
        bar->setPos(&nodePos, "upN");
    }
}

// Shows the cursor on an icon, if the icon is visible.
void muWifiFriendListTask::dispIconListCursor(int column, int row) {
    nw4r::g3d::ScnMdlExpand* icons = m_groups[Group_Icons];
    MuObject* cursor = m_objs[Obj_IconCursor];
    icons->Remove(cursor->m_sceneModel);
    if (!m_isOnIconScrollBar) {
        float pos = m_iconScrollPos;
        int top = (int)pos;
        int numRows = NumVisibleIconRows;
        if ((float)fmod(pos, 1.0) != 0.0f) {
            numRows = NumVisibleIconRows + 1;
        }
        if (row >= top && row < top + numRows) {
            char node[8];
            sprintf(node, "pos%02d", column + (row - top) * IconColumns);
            icons->PushBack(cursor->m_sceneModel, node);
        }
        m_objs[Obj_IconScrollBar]->setFrameVisible(0.0f);
    } else {
        m_objs[Obj_IconScrollBar]->setFrameVisible(1.0f);
    }
}

void muWifiFriendListTask::initToProfile(muWifiFriendListTask* task) {
    task->setBaseState(2);
    MuObject* profile = task->m_objs[Obj_Profile];
    pushBack(task->m_parent, profile->m_sceneModel);
    profile->changeAnimN(0, 3, true, false);
    for (int i = 0; i < 4; i++) {
        char text[0x54];
        task->getMyApeal(text, i);
        printApeal(task, i, text);
    }
    task->setVisibleApealPanelHelp(1);
    pushBack(task->m_parent, task->m_groups[Group_Profile]);
    task->m_objs[Obj_ProfileCursor]->changeAnimN(8, 0x10, true, false);
    task->m_objs[Obj_MyPanel]->changeAnimN(0, 3, true, false);
    task->m_profileCate = 0;
    task->m_profileColumn = 0;
    task->m_profileApeal = 0;
    task->setProfileCursorPos(getProfileCursorPosByCate(0, 0, 0));
    task->dispCursor(Cursor_None);
}

int muWifiFriendListTask::mainToProfile(muWifiFriendListTask* task) {
    if (task->m_baseState != 2) {
        return Step_Profile;
    }
    return task->m_step;
}

void muWifiFriendListTask::initProfile(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainProfile(muWifiFriendListTask* task) {
    u32 repeat = task->m_controller.m_trigger;
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    int cate = task->m_profileCate;
    int column = task->m_profileColumn;
    int apeal = task->m_profileApeal;

    switch (cate) {
    case 0:
        if ((repeat & 2) && column <= 0) {
            column = 1;
        }
        if ((repeat & 1) && column > 0) {
            column = 0;
        }
        if (repeat & 4) {
            cate = 1;
        }
        break;
    case 1:
        // the short comments are in two rows of two
        if ((repeat & 2) && (apeal == 0 || apeal == 2)) {
            apeal++;
        }
        if ((repeat & 1) && (apeal == 1 || apeal == 3)) {
            apeal--;
        }
        if (repeat & 8) {
            if (apeal <= 1) {
                cate = 0;
            }
            if (apeal > 1) {
                apeal -= 2;
            }
        }
        if (repeat & 4) {
            if (apeal >= 2) {
                cate = 2;
            } else {
                apeal += 2;
            }
        }
        break;
    case 2:
        if (repeat & 8) {
            cate = 1;
        }
        break;
    }
    if (task->m_profileCate != cate || task->m_profileColumn != column || task->m_profileApeal != apeal) {
        playSE(0);
    }
    task->setProfileCursorPos(getProfileCursorPosByCate(cate, column, apeal));
    task->m_profileCate = cate;
    task->m_profileColumn = column;
    task->m_profileApeal = apeal;

    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        playSE(1);
        if (cate == 0 && column == 0) {
            return Step_AppearIconWnd;
        }
        return Step_ToProfileName;
    }
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        playSE(2);
        return Step_FromProfile;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFromProfile(muWifiFriendListTask* task) {
    task->setBaseState(4);
    task->m_objs[Obj_MyPanel]->changeAnimN(1, 3, true, false);
    task->m_objs[Obj_Profile]->changeAnimN(1, 3, true, false);
    task->m_parent->Remove(task->m_groups[Group_Profile]);
    if (!task->m_isOffline) {
        task->flushMyProfile();
        muWifiInterfaceTask* wifi = getWifiIf();
        wifi->unkFCA_b4 = false;
        NtMatching::thSaveUserDataNow();
    }
}

int muWifiFriendListTask::mainFromProfile(muWifiFriendListTask* task) {
    int isSaved;
    if (!task->m_isOffline) {
        getWifiIf();
        isSaved = lbl_805A0434->isSaveFriendInfoDone();
    } else {
        isSaved = true;
    }
    if (task->m_objs[Obj_Base]->m_modelAnim->m_anmObjChrRes->GetFrame() >= 2.0f) {
        for (int i = 0; i < 4; i++) {
            printApeal(task, i, "");
        }
        task->setVisibleApealPanelHelp(0);
    }
    if (isSaved && task->m_baseState != 4) {
        task->removeObj(task->m_objs[Obj_Profile]);
        task->dispCursor(Cursor_MyProfile);
        return Step_TopMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initToProfileName(muWifiFriendListTask* task) {
    // the kind of the name entry for each place of the cursor
    static const u8 kinds[] = {0, 1, 2, 3, 4, 5, 6};
    char text[0x54];
    char* buf;
    int maxLen;
    task->initNameEntry(kinds[getProfileCursorPosByCate(task->m_profileCate, task->m_profileColumn, task->m_profileApeal)]);
    switch (task->m_profileCate) {
    case 0:
        task->getMyName(text);
        buf = NULL;
        maxLen = 0;
        break;
    case 1:
        task->getMyApeal(text, task->m_profileApeal);
        buf = task->m_entryText;
        maxLen = 20;
        break;
    case 2:
        task->getMyComment(text);
        buf = task->m_entryText;
        maxLen = 20;
        break;
    }
    task->m_nameEntry.open(text, buf, maxLen);
    if (task->m_profileCate != 0) {
        task->setNameLineFrame(task->m_nameEntry.m_caret, task->m_profileCate == 1 ? true : false);
    }
    MuObject* cursor = task->m_objs[Obj_ProfileCursor];
    cursor->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    cursor->changeAnimN(7, 0x10, true, false);
}

int muWifiFriendListTask::mainToProfileName(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_ProfileCursor]->isNodeAnimFinished()) {
        return Step_ProfileName;
    }
    return task->m_step;
}

void muWifiFriendListTask::initProfileName(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainProfileName(muWifiFriendListTask* task) {
    int step = task->m_step;
    bool isDecided = false;
    char text[0x54];
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    switch (task->editName(&pad, text)) {
    case MuSelctChrNameEntry::Result_Closed:
        break;
    case MuSelctChrNameEntry::Result_Decided:
        isDecided = true;
        step = Step_Profile;
        break;
    case MuSelctChrNameEntry::Result_Cancelled:
        step = Step_Profile;
        break;
    case MuSelctChrNameEntry::Result_Editing:
        if (task->m_profileCate != 0) {
            task->setNameLineFrame(task->m_nameEntry.m_caret, task->m_profileCate == 1 ? true : false);
        }
        if (task->m_profileCate == 1) {
            printApeal(task, task->m_profileApeal, task->m_entryText);
        }
        break;
    }
    if (step != task->m_step) {
        if (isDecided) {
            switch (task->m_profileCate) {
            case 0:
                task->setMyName(text);
                break;
            case 1:
                task->setMyApeal(text, task->m_profileApeal);
                break;
            case 2:
                task->setMyComment(text);
                break;
            }
        }
        switch (task->m_profileCate) {
        case 0:
        case 2:
            task->dispMyPanel();
            break;
        case 1: {
            char apeal[0x54];
            task->getMyApeal(apeal, task->m_profileApeal);
            printApeal(task, task->m_profileApeal, apeal);
            break;
        }
        }
        task->m_nameEntry.close();
        task->m_msg->printf(0x2B, "");
        MuObject* cursor = task->m_objs[Obj_ProfileCursor];
        cursor->setFrameNode(0.0f);
        cursor->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        cursor->changeAnimN(8, 0x10, true, false);
        task->m_groups[Group_NameText]->Remove(task->m_objs[Obj_NameLine]->m_sceneModel);
    }
    return step;
}

void muWifiFriendListTask::initAppearIconWnd(muWifiFriendListTask* task) {
    pushBack(task->m_parent, task->m_groups[Group_IconWnd]);
    task->setIconScrollTopDirect(task->m_iconScrollTop);
    task->dispIconListCursor(task->m_iconColumn, task->m_iconRow);
    task->m_objs[Obj_IconWnd]->changeAnimN(0, 1, true, false);
    task->m_objs[Obj_ProfileCursor]->changeAnimN(7, 0x10, true, false);
}

int muWifiFriendListTask::mainAppearIconWnd(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_IconWnd]->isNodeAnimFinished()) {
        return Step_SelectIcon;
    }
    return task->m_step;
}

void muWifiFriendListTask::initSelectIcon(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainSelectIcon(muWifiFriendListTask* task) {
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    int numIcons = task->m_numIcons;
    int numRows = (numIcons + IconColumns - 1) / IconColumns;
    u32 repeat = task->m_controller.m_trigger;
    u32 pressed = task->m_controller.m_pressed;
    u32 subRepeat = task->m_controller.m_subRepeat;
    int column = task->m_iconColumn;
    int row = task->m_iconRow;
    int top = task->m_iconScrollTop;
    int lastColumns = numIcons % IconColumns; // the icons in the last row
    if (lastColumns <= 0) {
        lastColumns = IconColumns;
    }
    bool hasScrollBar = numRows > NumVisibleIconRows;

    if (hasScrollBar) {
        if (subRepeat & 8) {
            top -= NumVisibleIconRows;
            if (top < 0) {
                top = 0;
            }
            if (task->m_iconScrollTop != top) {
                playSE(7);
            }
        }
        if (subRepeat & 4) {
            int oldTop = top;
            top += NumVisibleIconRows;
            if (top > numRows - NumVisibleIconRows) {
                top = numRows - NumVisibleIconRows;
            }
            if (oldTop != top) {
                playSE(7);
            }
        }
        int move = top - task->m_iconScrollTop;
        if (move != 0) {
            row += move;
            if (row >= numRows - 1 && column >= lastColumns) {
                column = lastColumns - 1;
            }
        }
    }

    if (task->m_isOnIconScrollBar) {
        int oldTop = top;
        if (top > 0) {
            if (repeat & 8) {
                top -= NumVisibleIconRows;
                if (top < 0) {
                    top = 0;
                }
            }
        } else if (pressed & 8) {
            top = numRows - NumVisibleIconRows;
        }
        if (top < numRows - NumVisibleIconRows) {
            if (repeat & 4) {
                top += NumVisibleIconRows;
                if (top >= numRows - NumVisibleIconRows) {
                    top = numRows - NumVisibleIconRows;
                }
            }
        } else if (pressed & 4) {
            top = 0;
        }
        if (oldTop != top) {
            playSE(7);
        }
        int move = top - oldTop;
        if (move != 0) {
            row += move;
            if (row >= numRows - 1 && column >= lastColumns) {
                column = lastColumns - 1;
            }
        }
        if (repeat & 2) {
            column = 0;
            task->m_isOnIconScrollBar = false;
            playSE(0);
        }
        if (repeat & 1) {
            int numColumns = row >= numRows - 1 ? lastColumns : IconColumns;
            column = numColumns - 1;
            task->m_isOnIconScrollBar = false;
            playSE(0);
        }
    } else {
        if (repeat & 8) {
            row--;
            if (row < 0) {
                row = numRows - 1;
            }
            if (row <= 0) {
                task->m_controller.initRepeatCounter(8);
            }
            if (row >= numRows - 1 && column >= lastColumns) {
                column = lastColumns - 1;
            }
            playSE(0);
        }
        if (repeat & 4) {
            row++;
            if (row >= numRows) {
                row = 0;
            }
            if (row >= numRows - 1) {
                task->m_controller.initRepeatCounter(4);
                if (column >= lastColumns) {
                    column = lastColumns - 1;
                }
            }
            playSE(0);
        }
        if (row < top) {
            top = row;
        } else if (row >= top + NumVisibleIconRows) {
            top = row - (NumVisibleIconRows - 1);
        }
        if (repeat & 2) {
            int numColumns = row >= numRows - 1 ? lastColumns : IconColumns;
            column++;
            if (column >= numColumns) {
                if (hasScrollBar) {
                    task->m_isOnIconScrollBar = true;
                } else {
                    column = 0;
                }
            }
            playSE(0);
            if (column >= numColumns - 1) {
                task->m_controller.initRepeatCounter(2);
            }
        }
        if (repeat & 1) {
            column--;
            if (column < 0) {
                if (hasScrollBar) {
                    task->m_isOnIconScrollBar = true;
                } else {
                    int numColumns = IconColumns;
                    if (row >= numRows - 1) {
                        numColumns = lastColumns;
                    }
                    column = numColumns - 1;
                }
            }
            playSE(0);
            if (column <= 0) {
                task->m_controller.initRepeatCounter(1);
            }
        }
    }

    if (top != task->m_iconScrollTop) {
        task->m_iconScrollTop = top;
    }
    if (column != task->m_iconColumn || row != task->m_iconRow) {
        task->dispIconListCursor(column, row);
        task->m_iconColumn = column;
        task->m_iconRow = row;
    }

    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        if (!task->m_isOnIconScrollBar) {
            playSE(1);
            task->setMyIconList(&task->m_iconList[column + row * IconColumns]);
            task->dispMyPanel();
            return Step_LeaveIconWnd;
        }
    }
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        playSE(2);
        return Step_LeaveIconWnd;
    }
    return task->m_step;
}

void muWifiFriendListTask::initLeaveIconWnd(muWifiFriendListTask* task) {
    task->m_objs[Obj_IconWnd]->changeAnimN(1, 1, true, false);
}

int muWifiFriendListTask::mainLeaveIconWnd(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_IconWnd]->isNodeAnimFinished()) {
        task->m_parent->Remove(task->m_groups[Group_IconWnd]);
        task->m_objs[Obj_ProfileCursor]->changeAnimN(8, 0x10, true, false);
        return Step_Profile;
    }
    return task->m_step;
}

#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <mu/mu_wifi_friend_list.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_match.h>
#include <snd/snd_system.h>
#include <string.h>
#include <types.h>

// The friend list of the Wi-Fi menu: the steps in which the player adds a friend (types the friend code and a name).

// Checks a friend code: 0 when it is wrong. The two flags are set when the friend is in the list already and when the
// code is the one of the player.
extern "C" int fn_800D1F04(muWifiInterfaceTask* task, u64 code, u8* isKnown, u8* isOwn);

static inline void playSE(int id) {
    g_sndSystem->playSE((SndID)id, -1, 0, 0, -1);
}

void muWifiFriendListTask::initToFriendCode(muWifiFriendListTask* task) {
    task->setBaseState(5);
    task->prepareFriendCodeTextBox(0);
    task->m_objs[Obj_FriendCode]->changeAnimN(0, 1, true, false);
    task->m_parent->Insert(task->m_parent->sceneItemsCount, task->m_groups[Group_FriendCode]);
    task->m_msg->printIndex(0x17, 0x13, NULL);
    task->m_code[0] = '\0';
    task->dispCode();
    task->setFriendCodeTextColor(1);
    task->m_msg->printf(0x1B, "");
    task->setFriendCodeNumCursorPos(0);
}

int muWifiFriendListTask::mainToFriendCode(muWifiFriendListTask* task) {
    if (task->m_baseState != 5) {
        return Step_FriendCode;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendCode(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainFriendCode(muWifiFriendListTask* task) {
    u32 repeat = task->m_controller.m_trigger;
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    int digit = task->m_codeDigit;
    int cate = task->m_codeCursorCate;

    switch (cate) {
    case 0:
        if (repeat & 2) {
            if (++digit >= 10) {
                digit = 0;
            }
            if (digit == 9) {
                task->m_controller.initRepeatCounter(2);
            }
            playSE(0);
            task->setFriendCodeNumCursorPos(digit);
        }
        if (repeat & 1) {
            if (--digit < 0) {
                digit = 9;
            }
            if (digit == 0) {
                task->m_controller.initRepeatCounter(1);
            }
            playSE(0);
            task->setFriendCodeNumCursorPos(digit);
        }
        if ((repeat & 4) && cate != 1) {
            playSE(0);
            cate = 1;
            task->setFriendCodeCursorCate(1);
        }
        if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
            playSE(1);
            u32 pos = strlen(task->m_code);
            pos = pos < 11 ? pos : 11;
            task->m_code[pos] = digit + '0';
            task->m_code[pos + 1] = '\0';
            task->dispCode();
            if (pos >= 11) {
                cate = 2;
                task->setFriendCodeCursorCate(2);
            }
        }
        break;
    case 1:
        if ((repeat & 8) && cate != 0) {
            playSE(0);
            cate = 0;
            task->setFriendCodeCursorCate(0);
        }
        if ((repeat & 4) && strlen(task->m_code) >= 12) {
            playSE(0);
            cate = 2;
            task->setFriendCodeCursorCate(2);
        }
        break;
    case 2:
        if (repeat & 8) {
            playSE(0);
            cate = 1;
            task->setFriendCodeCursorCate(1);
        }
        if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
            u8 isKnown;
            u8 isOwn;
            int isValid;
            if (!task->m_isOffline) {
                isValid = fn_800D1F04(getWifiIf(), task->getTypedCode(), &isKnown, &isOwn);
            } else {
                isValid = true;
                isKnown = false;
                isOwn = false;
            }
            if (!isValid || isKnown || isOwn) {
                if (!isValid) {
                    task->m_codeError = 0;
                } else if (isKnown) {
                    task->m_codeError = 1;
                } else {
                    task->m_codeError = 2;
                }
                playSE(3);
                return Step_FriendCodeError;
            }
            playSE(1);
            return Step_FriendCodeToFriendName;
        }
        break;
    }

    bool isErased = false;
    if (((pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_START)) &&
        cate == 1) {
        isErased = true;
    }
    if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_B) {
        isErased = true;
    }
    if (isErased) {
        playSE(2);
        int len = strlen(task->m_code);
        if (len == 0) {
            return Step_FromFriendCode;
        }
        *(task->m_code + len - 1) = '\0';
        task->dispCode();
        if (cate == 2) {
            cate = 1;
        }
        task->setFriendCodeCursorCate(cate);
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendCodeError(muWifiFriendListTask* task) {
    static const int msgIds[3] = {0x1E, 0x1F, 0x20};
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), msgIds[task->m_codeError], task->m_resFile, task->m_scnRoot, 0x1F, 0,
                              0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainFriendCodeError(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        return Step_FriendCode;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFromFriendCode(muWifiFriendListTask* task) {
    task->setBaseState(7);
    task->m_objs[Obj_FriendCode]->changeAnimN(3, 1, true, false);
    task->dispNumFriend();
    if (task->m_numFriends >= NumFriends) {
        task->setGlobalCursorPos(0);
    }
}

int muWifiFriendListTask::mainFromFriendCode(muWifiFriendListTask* task) {
    int isSaved;
    if (!task->m_isOffline) {
        getWifiIf();
        isSaved = lbl_805A0434->isSaveFriendInfoDone();
    } else {
        isSaved = true;
    }
    if (isSaved && task->m_baseState != 7) {
        task->m_parent->Remove(task->m_groups[Group_FriendCode]);
        if (task->m_nameEntry.m_isOpen) {
            task->m_nameEntry.close();
        }
        task->m_groups[Group_NameText]->Clear();
        return Step_TopMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendCodeToFriendName(muWifiFriendListTask* task) {
    task->prepareFriendCodeTextBox(1);
    task->m_objs[Obj_FriendCode]->changeAnimN(1, 1, true, false);
    task->initNameEntry(0);
    task->m_nameEntry.open(NULL, NULL, 5);
    task->setFriendCodeTextColor(0);
    task->dispCode();
    task->m_msg->printIndex(0x17, 0x14, NULL);
}

int muWifiFriendListTask::mainFriendCodeToFriendName(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_FriendCode]->isNodeAnimFinished()) {
        return Step_FriendName;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendName(muWifiFriendListTask* task) {
    MuObject* line = task->m_objs[Obj_NameLine];
    line->setFrameVisible(1.0f);
    line->setFrameNode((float)task->m_nameEntry.m_caret);
}

int muWifiFriendListTask::mainFriendName(muWifiFriendListTask* task) {
    int step = task->m_step;
    char comment = '\0';
    char name[0x1C];
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    switch (task->editName(&pad, name)) {
    case MuSelctChrNameEntry::Result_Closed:
        break;
    case MuSelctChrNameEntry::Result_Decided: {
        task->addFriendList(task->getTypedCode(), name, 0, 0, 0, &comment, 0);
        task->sortFriendList();
        int top = task->m_numFriends - NumVisibleFriends;
        if (top < 0) {
            top = 0;
        }
        task->m_scrollTop = top;
        task->setFriendListScrollPosDirect((float)top);
        task->setFriendListCursorPos(task->m_numFriends - top - 1);
        task->redrawFriendList();
        step = Step_FromFriendCode;
        break;
    }
    case MuSelctChrNameEntry::Result_Cancelled:
        step = Step_FriendNameToFriendCode;
        break;
    case MuSelctChrNameEntry::Result_Editing:
        task->m_objs[Obj_NameLine]->setFrameNode((float)task->m_nameEntry.m_caret);
        break;
    }
    if (step != task->m_step) {
        task->m_objs[Obj_NameLine]->setFrameVisible(0.0f);
        task->m_groups[Group_NameText]->Clear();
    }
    return step;
}

void muWifiFriendListTask::initFriendNameToFriendCode(muWifiFriendListTask* task) {
    task->m_objs[Obj_FriendCode]->changeAnimN(2, 1, true, false);
    task->setFriendCodeTextColor(1);
    task->dispCode();
}

int muWifiFriendListTask::mainFriendNameToFriendCode(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_FriendCode]->isNodeAnimFinished()) {
        if (task->m_nameEntry.m_isOpen) {
            task->m_nameEntry.close();
        }
        task->m_groups[Group_NameText]->Clear();
        task->prepareFriendCodeTextBox(0);
        task->m_msg->printIndex(0x17, 0x13, NULL);
        task->m_objs[Obj_FriendCode]->changeAnimN(1, 1, false, false);
        return Step_FriendCode;
    }
    return task->m_step;
}

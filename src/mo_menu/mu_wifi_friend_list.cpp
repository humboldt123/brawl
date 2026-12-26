#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <math.h>
#include <memory.h>
#include <ms/ms_message.h>
#include <mu/mu_wifi_friend_list.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_match.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>
#include <ut/ut_relocate.h>

// The friend list of the Wi-Fi menu: the list itself, the menu of a friend and the games that are joined or opened. The
// steps for the friend codes and for the profile are in mu_wifi_friend_code.cpp and mu_wifi_friend_profile.cpp.

extern NtMatching* lbl_805A0434;

// main.dol functions that have no names yet. The names in the comments are guesses from the map and from the bodies.
extern "C" {
void fn_8014792C(NtMatching* matching);                                         // updates the order of the friends
int fn_80147784(NtMatching* matching, u64 code, int flag);                      // adds a friend, returns its number
void fn_800D353C(muWifiInterfaceTask* task);                                    // saves the friend list
void fn_800D26D0(muWifiInterfaceTask* task, int friendNo, const wchar_t* name); // sets the name of a friend
u64 fn_800D2120(muWifiInterfaceTask* task, int friendNo);                       // the friend code of a friend
void* fn_800D2088(muWifiInterfaceTask* task, u8 friendNo, void* storeData);     // the Mii of a friend
int fn_800CBCB0(muWifiInterfaceTask* task, int* errorCode);                     // _getNetworkError
int fn_800CCA9C(muWifiInterfaceTask* task, int* errorIndex, int* errorCode);    // the state of the matching
void fn_800CCEC4(muWifiInterfaceTask* task, int unk);                           // ends the matching
void fn_800D24CC(muWifiInterfaceTask* task, int icon);                          // sets the icon of the player
void fn_800D2520(muWifiInterfaceTask* task, const RFLStoreData* storeData);     // sets the Mii of the player
void fn_800D2AD0(muWifiInterfaceTask* task, const wchar_t* text, int index);    // sets a short comment of the player
void fn_800D2428(muWifiInterfaceTask* task, const wchar_t* text);               // sets the comment of the player
nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 maxChildren); // ScnGroup::Construct
int fn_800AF6F0(int stockCharKind);
int exchangeMuCharKindToMuStockchkind__6muMenuFiii(int charKind);
int isCharUsable__6muMenuFiii(int charKind);
}

static inline void playSE(int id) {
    g_sndSystem->playSE((SndID)id, -1, 0, 0, -1);
}

// ScnGroup::PushBack: adds an object at the end of the group.
static inline void pushBack(nw4r::g3d::ScnGroup* group, nw4r::g3d::ScnObj* obj) {
    group->Insert(group->sceneItemsCount, obj);
}

// The texture of a material by the name of the material.
static inline void changeMaterialTexByName(MuObject* obj, const char* material, const char* texture) {
    obj->changeMaterialTex(obj->m_resMdl.GetResMat(material)->m_id, texture, NULL);
}

// Shows a picture of the icons on a model.
static inline void setIconTex(MuObject** objs, int objNo, int texNo) {
    char name[0x20];
    sprintf(name, "MenWifiListIcn.%03d", texNo);
    changeMaterialTexByName(objs[objNo], "lambert117", name);
}

static inline u8 getIconTexNo(const muWifiFriendListTask* task, u8 icon) {
    if (icon < 0x80) {
        return task->m_iconTexNo[icon];
    }
    return 0;
}

static inline bool getMyMiiTexture(muWifiFriendListTask* task, u16 miiNo, GXTexObj* texture) {
    if (task->m_mii == NULL) {
        return false;
    }
    return task->m_mii->getMyMiiCandidateTexture(miiNo, texture);
}

static inline bool getFriendMiiTexture(muWifiFriendListTask* task, u8 friendNo, GXTexObj* texture) {
    if (task->m_mii == NULL) {
        return false;
    }
    return task->m_mii->getFriendMiiTexture(friendNo, texture);
}

// Shows one of the Miis of the player on a material (the picture 999 while the Mii is not ready).
static inline void setMyMiiTex(muWifiFriendListTask* task, MuObject* obj, const char* material, u16 miiNo) {
    GXTexObj texture;
    if (getMyMiiTexture(task, miiNo, &texture)) {
        obj->changeMaterialTex(material, &texture);
    } else {
        changeMaterialTexByName(obj, material, "MenWifiListIcn.999");
    }
}

// The same for the Mii of a friend.
static inline void setFriendMiiTex(muWifiFriendListTask* task, MuObject* obj, const char* material, u8 friendNo) {
    GXTexObj texture;
    if (getFriendMiiTexture(task, friendNo, &texture)) {
        obj->changeMaterialTex(material, &texture);
    } else {
        changeMaterialTexByName(obj, material, "MenWifiListIcn.999");
    }
}

// Shows the icon of a friend on a model: a picture or the Mii.
static inline void setFriendIcon(muWifiFriendListTask* task, int objNo, const muWifiFriendListTask::Friend& data) {
    if (data.m_icon != muWifiFriendListTask::IconMii) {
        setIconTex(task->m_objs, objNo, getIconTexNo(task, data.m_icon));
    } else {
        GXTexObj texture;
        MuObject* obj = task->m_objs[objNo];
        const char* material = "lambert117";
        if (getFriendMiiTexture(task, data.m_no, &texture)) {
            obj->changeMaterialTex(material, &texture);
        } else {
            changeMaterialTexByName(obj, material, "MenWifiListIcn.999");
        }
    }
}

static inline void setMyIcon(muWifiFriendListTask* task) {
    u8 icon = task->m_profile.m_icon;
    if (icon != muWifiFriendListTask::IconMii) {
        char name[0x20];
        sprintf(name, "MenWifiListIcn.%03d", getIconTexNo(task, icon));
        changeMaterialTexByName(task->m_objs[muWifiFriendListTask::Obj_MyIcon], "lambert117", name);
    } else {
        GXTexObj texture;
        u64 miiId = task->m_profile.m_miiId;
        MuObject* obj = task->m_objs[muWifiFriendListTask::Obj_MyIcon];
        bool isSet = false;
        const char* material = "lambert117";
        if (task->m_mii != NULL && task->m_mii->getMyMiiCandidateTextureByCreateID(miiId, &texture)) {
            obj->changeMaterialTex(material, &texture);
            isSet = true;
        }
        if (!isSet) {
            changeMaterialTexByName(obj, material, "MenWifiListIcn.999");
        }
    }
}

// The number of this console in the matching (0xFF: none). In the map: Network::getMyAID.
extern "C" u8 lbl_8059E742;
// BYTES: the original calls it out of line.
extern "C" u8 fn_14_6538() __attribute__((never_inline));

void netReport(const char* format, ...);

// Shows a friend code in three groups of four digits.
static inline void printFriendCode(MuMsg* msg, u32 msgNo, u64 code) {
    u64 upper = code / 10000;
    u16 low = code % 10000;
    u16 middle = upper % 10000;
    u16 high = upper / 10000 % 10000;
    msg->printf(msgNo, "%04d-%04d-%04d", high, middle, low);
}

// Shows the text of a status.
static inline void printStatus(muWifiFriendListTask* task, u32 msgNo, int status) {
    task->m_msg->printIndex(msgNo, task->getStatusInfo(status).m_msgNo, NULL);
}

// Shows how many players a friend has in the game of a status (nothing when the status has no game).
static inline void printEntryPlayers(muWifiFriendListTask* task, u32 msgNo, u8 index, int status) {
    int maxPlayers = task->getStatusInfo(status).m_maxPlayers;
    if (maxPlayers > 0) {
        task->m_msg->printf(msgNo, "%d/%d", task->m_friends[index].m_entryPlayers, maxPlayers);
    } else {
        task->m_msg->printf(msgNo, "");
    }
}

// Starts the color animation 1 of a model.
static inline void startColorAnim(MuObject* obj, u32 flags) {
    obj->changeAnimN(1, flags, false, false);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
}

muWifiFriendListTask* muWifiFriendListTask::create(void* param) {
    muWifiFriendListTask* task = new (Heaps::MenuInstance) muWifiFriendListTask();
    task->initProc(static_cast<muWifiFriendListParam*>(param));
    return task;
}

muWifiFriendListTask::muWifiFriendListTask()
    : gfTask("WifiFriendList", (gfTask::Category)8, 0xF, 8, true),
      m_isOffline(false),
      m_result(0),
      m_parent(NULL),
      m_baseState(0),
      m_numFriends(0),
      m_step(0),
      m_scrollPos(0.0f),
      m_msg(NULL),
      m_errorMsgData(NULL),
      m_globalCursorPos(0),
      m_friendListCursor(0),
      m_friendMenuCursor(0),
      m_isFriendListActive(0),
      m_scrollTop(0),
      m_isOnScrollBar(false),
      m_wnd(NULL),
      m_resFile(NULL),
      m_unk24F4(0),
      m_codeCursorCate(0),
      m_codeDigit(0),
      m_profileCate(0),
      m_profileColumn(0),
      m_profileApeal(0),
      m_numIcons(0),
      m_iconScrollPos(0.0f),
      m_iconScrollTop(0),
      m_iconColumn(0),
      m_iconRow(0),
      m_isOnIconScrollBar(false),
      m_scnRoot(NULL),
      m_joinStatus(0),
      m_isNetworkError(false),
      m_mode(0),
      m_mii(NULL),
      m_msgId(0),
      m_isErrorMsg(false),
      m_unk2ABC(0),
      m_padNo(0),
      m_codeError(0) {
    unk2C_b1 = false;
    for (int i = 0; i < NumObjs; i++) {
        m_objs[i] = NULL;
    }
    for (int i = 0; i < NumGroups; i++) {
        m_groups[i] = NULL;
    }
    memset(m_friends, 0, sizeof(m_friends));
    memset(m_friendOrder, 0, sizeof(m_friendOrder));
    memset(m_code, 0, sizeof(m_code));
    memset(&m_profile, 0, sizeof(m_profile));
    memset(m_iconList, 0, sizeof(m_iconList));
    memset(m_iconTexNo, 0, sizeof(m_iconTexNo));
}

void muWifiFriendListTask::destroy() {
    if (m_wnd != NULL) {
        m_wnd->exit();
    }
    if (m_mii != NULL) {
        gfMii::drop();
    }
    exit();
}

muWifiFriendListTask::~muWifiFriendListTask() {
    if (m_scnRoot != NULL) {
        m_scnRoot->Destroy();
    }
    for (int i = 0; i < NumGroups; i++) {
        if (m_groups[i] != NULL) {
            m_groups[i]->Destroy();
        }
    }
    for (int i = 0; i < NumObjs; i++) {
        if (m_objs[i] != NULL) {
            delete m_objs[i];
        }
    }
    if (m_msg != NULL) {
        delete m_msg;
    }
}

muWifiInterfaceTask* muWifiFriendListTask::getWifiIf() {
    return g_muWifiInterfaceTask;
}

void muWifiFriendListTask::initProc(muWifiFriendListParam* param) {
    m_isOffline = false;
    m_mode = param->m_mode;
    m_parent = param->m_parent;
    m_resFile = param->m_noticeResFile;
    m_isBossBattleOpen = g_GameGlobal->checkHideMenuBossBattle();
    m_padNo = param->m_padNo;

    m_mii = gfMii::create((Heaps::HeapType)0x2B, 2);
    m_mii->initialize();
    if (!m_mii->initialize2(param->m_miiData)) {
        gfMii::drop();
        m_mii = NULL;
    }
    if (m_mii != NULL) {
        m_mii->initFriendMii(NumFriends);
    }

    if (!m_isOffline) {
        makeFriendList();
    }
    if (!m_isOffline) {
        wchar_t name[6];
        wchar_t apeal[22];
        wchar_t comment[22];
        muWifiInterfaceTask* wifi = getWifiIf();
        m_profile.m_userId = wifi->getUserID();
        m_profile.m_icon = wifi->getMyFriendStatusIcon();
        m_profile.m_miiId = wifi->getMyRFLID();
        wifi->getMyFriendStatusName(name);
        Message::utf16to8(m_profile.m_name, name);
        for (int i = 0; i < 4; i++) {
            wifi->getMyShortComment(i, apeal);
            Message::utf16to8(m_profile.m_apeal[i], apeal);
        }
        wifi->getMyFriendStatusComment(comment);
        Message::utf16to8(m_profile.m_comment, comment);
    }
    if (m_mii != NULL) {
        requestCreateMiiTex();
    }
    m_numIcons = makeIconList(m_iconList, 0x100, param->m_iconData, param->m_iconDataSize);
    sortFriendList();
    fn_800B96E8(&m_controller, 0xF0);
    if (m_isOffline) {
        m_controller.setControllerFlag(0xF7);
    }

    nw4r::g3d::ResFile* resFile = param->m_resFile;
    gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    createObjResFile(sObjs, 33, resFile, 0);
    sBaseObj.m_name = m_mode != Mode_FriendList ? "MenWifiList0100_TopN" : "MenWifiList0001_TopN";
    createObjResFile(&sBaseObj, 1, resFile, 0);

    const GroupEntry* entry = sGroups;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    for (int i = 0; i < 15; i++, entry++) {
        int count = entry->m_end - entry->m_first;
        if (count <= 0) {
            count = 1;
        }
        for (int j = 0; j < count; j++) {
            m_groups[entry->m_first + j] =
                nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, entry->m_maxChildren, m_objs[entry->m_objNo + j]->m_sceneModel);
        }
    }

    createObjResFile(&sWaitObj, 1, param->m_waitResFile, 0);
    m_objs[Obj_Wait]->changeNodeAnimN("InfCmnWait_TopN");
    createObjResFile(sNameObjs, 8, param->m_nameResFile, 0x11);
    initMsg(param->m_msgData);
    m_errorMsgData = param->m_errorMsgData;
    initDisp();
}

// Fills the friend list with the friends of the user data.
void muWifiFriendListTask::makeFriendList() {
    muWifiInterfaceTask* wifi = getWifiIf();
    fn_8014792C(lbl_805A0434);
    m_numFriends = lbl_805A0434->unk3408;
    for (int i = 0; i < m_numFriends; i++) {
        wchar_t wideName[6];
        char name[0x15];
        wchar_t wideComment[22];
        char comment[0x51];
        u64 code;
        u8 no = lbl_805A0434->unk52[i] - 1;
        wifi->getFriendStatusName(no, wideName);
        Message::utf16to8(name, wideName);
        wifi->getFriendStatusComment(no, wideComment);
        Message::utf16to8(comment, wideComment);
        int status = wifi->getFriendStatusWiFiStatus(no);
        if (status == 0) {
            code = fn_800D2120(wifi, no);
        } else {
            code = 0;
        }
        int entryPlayers = wifi->getFriendStatusEntryPlayers(no);
        u8 roundTripTime = wifi->getFriendStatusRoundTripTime(no);
        u8 icon = wifi->getFriendStatusIcon(no);
        setFriend(i, no, code, name, status, icon, roundTripTime, comment, entryPlayers);
    }
}

void muWifiFriendListTask::addFriendList(u64 code, const char* name, int status, u8 icon, u8 roundTripTime,
                                         const char* comment, int entryPlayers) {
    u8 no;
    if (!m_isOffline) {
        wchar_t wideName[6];
        muWifiInterfaceTask* wifi = getWifiIf();
        int friendNo = fn_80147784(lbl_805A0434, code, 0);
        fn_800D353C(wifi);
        no = friendNo;
        Message::utf8to16(wideName, name);
        fn_800D26D0(wifi, friendNo, wideName);
    } else {
        no = m_numFriends;
    }
    setFriend(m_numFriends, no, code, name, status, icon, roundTripTime, comment, entryPlayers);
    m_numFriends++;
}

// HYPOTHESIS: this stands for a member of muWifiFriendListTask. BYTES: the version written with the members is about 99%
// (two registers swapped), so the raw exact one stays until that is solved.
namespace jj_964 {
extern "C" {
void createMyMiiCandidate__5gfMiiFv(void*);
void setFriendMiiData__5gfMiiFUsPC12RFLStoreData(void*, unsigned char, void*);
void createFriendMii__5gfMiiFv(void*);
void fn_800D2088(int, unsigned char, void*);
void* memset(void*, int, unsigned long);
extern int g_muWifiInterfaceTask;
}

extern "C" void requestCreateMiiTex__20muWifiFriendListTaskFv(unsigned char* self)
{
    unsigned char buf[12];
    unsigned char out[0x4C];
    unsigned char id;
    unsigned char* p;
    int i;
    unsigned char* ptr;

    createMyMiiCandidate__5gfMiiFv(*(void**)(self + 0x2A2C));
    memset(buf, 0, 12);
    p = self;
    i = 0;
    while (i < *(int*)(self + 0x24C0)) {
        if (p[0x2B9] == 0xFF) {
            id = p[0x2B8];
            if (self[0x40] == 0) {
                fn_800D2088(g_muWifiInterfaceTask, id, out);
                ptr = out;
            }
            setFriendMiiData__5gfMiiFUsPC12RFLStoreData(*(void**)(self + 0x2A2C), id, ptr);
        }
        p += 0x80;
        i++;
    }
    createFriendMii__5gfMiiFv(*(void**)(self + 0x2A2C));
}
}

// Writes the profile of the player to the user data.
void muWifiFriendListTask::flushMyProfile() {
    wchar_t name[6];
    wchar_t comment[22];
    int i;
    u32 icon;
    u64 miiId;
    const char* text;
    muWifiInterfaceTask* wifi = getWifiIf();
    Message::utf8to16(name, m_profile.m_name);
    wifi->putMyFriendStatusName(name);
    icon = m_profile.m_icon;
    fn_800D24CC(wifi, icon);
    if (icon == IconMii) {
        RFLStoreData storeData;
        miiId = m_profile.m_miiId;
        wifi->setMyRFLID(miiId);
        m_mii->getMyMiiStoreDataByCreateID(miiId, &storeData);
        fn_800D2520(wifi, &storeData);
    }
    text = m_profile.m_apeal[0];
    for (i = 0; i < 4; i++, text += sizeof(m_profile.m_apeal[0])) {
        wchar_t apeal[22];
        Message::utf8to16(apeal, text);
        fn_800D2AD0(wifi, apeal, i);
    }
    Message::utf8to16(comment, m_profile.m_comment);
    fn_800D2428(wifi, comment);
}

// Whether a character that has one of the stock icons can be used.
static inline bool isStockCharUsable(int stockCharKind) {
    for (int i = 0; i < 0x23; ++i) {
        if (fn_800AF6F0(exchangeMuCharKindToMuStockchkind__6muMenuFiii(i)) == stockCharKind && isCharUsable__6muMenuFiii(i)) {
            return true;
        }
    }
    return false;
}

// Makes the list of the icons that the player can choose: the pictures of the table that are open, then the Miis.
int muWifiFriendListTask::makeIconList(IconEntry* list, int max, u8* data, u32 dataSize) {
    int count = 0;
    gmGlobalRecord* record = g_GameGlobal->getGlobalRecordGameDatap();
    utRelocate file(data, dataSize);
    u8* table = (u8*)file.getPublicAddress("muFriendIconTbl");
    int i = 0;
    u8* entry = table;
    for (; *entry != 0xFF && i < 0x80; entry += 3) {
        m_iconTexNo[i++] = *entry;
    }
    for (; i < 0x80; ++i) {
        m_iconTexNo[i] = 0;
    }
    int icon = 0;
    int miiNo = 0;
    for (entry = table; *entry != 0xFF && count < max; entry += 3, ++icon) {
        int isOpen = 0;
        switch (entry[1]) {
        case 1:
            if (isStockCharUsable(entry[2])) isOpen = 1;
            break;
        case 2:
            if (isCharUsable__6muMenuFiii(entry[2])) isOpen = 1;
            break;
        case 3:
            if (record->m_unk804_31) isOpen = 1;
            break;
        case 0:
        default:
            isOpen = 1;
            break;
        }
        if (isOpen) {
            list->m_icon = icon;
            ++count;
            list->m_miiNo = miiNo;
            list++;
        }
    }
    u16 numMiis;
    if (m_mii == NULL) {
        numMiis = 0;
    } else {
        numMiis = m_mii->getMyMiiCandidateSize();
    }
    for (u16 j = 0; j < numMiis && count < max; ++j) {
        list->m_icon = (u8)IconMii;
        ++count;
        list->m_miiNo = j;
        list++;
    }
    return count;
}

// Shows an icon of the list on a model.
void muWifiFriendListTask::pasteIconListTex(int objNo, const IconEntry* icon) {
    if (icon->m_icon == IconMii) {
        GXTexObj texture;
        u16 miiNo = icon->m_miiNo;
        const char* material = "lambert117";
        MuObject* obj = m_objs[objNo];
        if (getMyMiiTexture(this, miiNo, &texture)) {
            obj->changeMaterialTex(material, &texture);
        } else {
            changeMaterialTexByName(obj, material, "MenWifiListIcn.999");
        }
    } else {
        char name[0x20];
        sprintf(name, "MenWifiListIcn.%03d", getIconTexNo(this, icon->m_icon));
        MuObject* obj = m_objs[objNo];
        changeMaterialTexByName(obj, "lambert117", name);
    }
}

void muWifiFriendListTask::setMyIconList(const IconEntry* icon) {
    if (icon->m_icon != IconMii) {
        m_profile.m_icon = icon->m_icon;
    } else {
        m_profile.m_icon = IconMii;
        m_profile.m_miiId = m_mii->getMyMiiID(icon->m_miiNo);
    }
}

void muWifiFriendListTask::getMyName(char* dst) {
    strcpy(dst, m_profile.m_name);
}

void muWifiFriendListTask::setMyName(const char* src) {
    strcpy(m_profile.m_name, src);
}

void muWifiFriendListTask::getMyApeal(char* dst, int index) {
    strcpy(dst, m_profile.m_apeal[index]);
}

void muWifiFriendListTask::setMyApeal(const char* src, int index) {
    strcpy(m_profile.m_apeal[index], src);
}

void muWifiFriendListTask::getMyComment(char* dst) {
    strcpy(dst, m_profile.m_comment);
}

void muWifiFriendListTask::setMyComment(const char* src) {
    strcpy(m_profile.m_comment, src);
}

// Reads what the friends do now.
void muWifiFriendListTask::updateFriendList() {
    if (!m_isOffline) {
        muWifiInterfaceTask* wifi = getWifiIf();
        for (u8 i = 0; i < m_numFriends; i++) {
            wchar_t wideName[6];
            char name[0x15];
            wchar_t wideComment[22];
            char comment[0x51];
            u64 code;
            const Friend& entry = m_friends[i];
            u8 no = entry.m_no;
            wifi->getFriendStatusName(no, wideName);
            Message::utf16to8(name, wideName);
            wifi->getFriendStatusComment(no, wideComment);
            Message::utf16to8(comment, wideComment);
            u8 icon = entry.m_icon;
            if (entry.m_status == 0) {
                code = fn_800D2120(wifi, no);
            } else {
                code = entry.m_code;
            }
            int entryPlayers = wifi->getFriendStatusEntryPlayers(no);
            u8 roundTripTime = wifi->getFriendStatusRoundTripTime(no);
            int status = wifi->getFriendStatusWiFiStatus(no);
            setFriend((int)i, no, code, name, status, icon, roundTripTime, comment, entryPlayers);
        }
    }
}

// The statuses that come first in the list, for each mode, as bits.
static const u32 sFirstStatuses[][4] = {
    {0, 0, 0, 0},
    {0x00080000, 0x00800000, 0x02008008, 0},
    {0x00100000, 0x04010010, 0, 0},
    {0x00200000, 0x01000000, 0x08020020, 0},
    {0x00400000, 0x10040040, 0, 0},
};

// Puts the friends that wait for this mode first and the ones that are offline last.
void muWifiFriendListTask::sortFriendList() {
    if (m_mode == Mode_FriendList) {
        sortFriendListFriendListMode();
        return;
    }
    u32 statuses;
    const u32* first = sFirstStatuses[m_mode];
    u32 rest = 0xFFFFFFFF;
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        statuses = first[i];
        if (statuses == 0) {
            break;
        }
        for (u8 j = 0; j < m_numFriends; j++) {
            if (statuses & (1 << m_friends[j].m_status)) {
                m_friendOrder[count++] = j;
            }
        }
        rest &= statuses ^ 0xFFFFFFFF;
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        if (isOnline(m_friends[i].m_status) && (rest & (1 << m_friends[i].m_status))) {
            m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        if (!isOnline(m_friends[i].m_status)) {
            m_friendOrder[count++] = i;
        }
    }
}

void muWifiFriendListTask::sortFriendListFriendListMode() {
    int count = 0;
    for (u8 i = 0; i < m_numFriends; i++) {
        if (isWaitingForPlayers(m_friends[i].m_status)) {
            m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        int status = m_friends[i].m_status;
        if (!isWaitingForPlayers(status) && status != 0 && status != 2) {
            m_friendOrder[count++] = i;
        }
    }
    for (u8 i = 0; i < m_numFriends; i++) {
        if (!isOnline(m_friends[i].m_status)) {
            m_friendOrder[count++] = i;
        }
    }
}

void muWifiFriendListTask::deleteFriend(u8 index) {
    u8 no = m_friends[index].m_no;
    int numAfter = m_numFriends - index - 1;
    if (numAfter > 0) {
        memmove(&m_friends[index], &m_friends[index + 1], numAfter * sizeof(Friend));
    }
    int i;
    for (i = 0; i < m_numFriends; i++) {
        if (index == m_friendOrder[i]) {
            break;
        }
    }
    numAfter = m_numFriends - i - 1;
    if (numAfter > 0) {
        memmove(&m_friendOrder[i], &m_friendOrder[i + 1], numAfter);
    }
    m_numFriends--;
    for (int j = 0; j < m_numFriends; j++) {
        if (m_friendOrder[j] >= index) {
            m_friendOrder[j]--;
        }
    }
    if (!m_isOffline) {
        muWifiInterfaceTask* wifi = getWifiIf();
        lbl_805A0434->deleteFriend(no);
        fn_800D353C(wifi);
    }
}

const muWifiFriendListTask::ObjEntry muWifiFriendListTask::sObjs[] = {
    {"MenWifiList0000_TopN", Obj_Root, 0, 1},
    {"MenWifiList0002_TopN", Obj_List, 2, 2},
    {"MenWifiList0003_TopN", Obj_Panel, 7, 11},
    {"MenWifiList0003_TopN", Obj_MyPanel, 17, 3},
    {"MenWifiList0004_TopN", Obj_NumFriend, 25, 5},
    {"MenWifiList0005_TopN", Obj_PanelIcon, 11, 12},
    {"MenWifiList0005_TopN", Obj_MyIcon, 18, 4},
    {"MenWifiList0006_TopN", Obj_PanelSignal, 15, 12},
    {"MenWifiList0007_TopN", Obj_Cursor, 19, 16},
    {"MenWifiList0026_TopN", Obj_NamePad, 80, 10},
    {"MenWifiList0024_TopN", Obj_ScrollBarBack, 15, 11},
    {"MenWifiList0025_TopN", Obj_ScrollBar, 16, 12},
    {"MenWifiList0031_TopN", 0x5B, 0x5B, 1},
    {"MenWifiList0032_TopN", 0x5C, 0x5C, 1},
    {"MenWifiList0007_TopN", Obj_FriendMenuCursor, 20, 15},
    {"MenWifiList0013_TopN", Obj_FriendMenuPanel, 22, 13},
    {"MenWifiList0008_TopN", Obj_FriendMenu, 21, 14},
    {"MenWifiList0009_TopN", Obj_Card, 23, 33},
    {"MenWifiList0005_TopN", Obj_CardIcon, 24, 34},
    {"MenWifiList0010_TopN", Obj_FriendCode, 26, 6},
    {"MenWifiList0030_TopN", Obj_NameLine, 27, 8},
    {"MenWifiList0011_TopN", Obj_CodeKeys, 28, 6},
    {"MenWifiList0012_TopN", Obj_CodeDone, 29, 6},
    {"MenWifiList0020_TopN", Obj_ProfileCursor, 30, 9},
    {"MenWifiList0021_TopN", Obj_Profile, 31, 7},
    {"MenWifiList0022_TopN", Obj_IconWnd, 32, 17},
    {"MenWifiList0023_TopN", Obj_IconList, 33, 17},
    {"MenWifiList0024_TopN", 34, 34, 18},
    {"MenWifiList0029_TopN", Obj_IconScrollBar, 35, 19},
    {"MenWifiList0005_TopN", Obj_Icon, 78, 21},
    {"MenWifiList0027_TopN", Obj_IconListBack, 81, 20},
    {"MenWifiList0014_TopN", Obj_IconCursor, 78, 22},
    {"MenWifiList0028_TopN", Obj_IconPos, 79, 17},
};

const muWifiFriendListTask::GroupEntry muWifiFriendListTask::sGroups[] = {
    {Group_Base, 0, Obj_Base, 5},
    {Group_List, 1, Obj_List, 6},
    {Group_Panel, 6, Obj_Panel, 2},
    {Group_ScrollBar, 6, Obj_ScrollBarBack, 1},
    {Group_MyPanel, 7, Obj_MyPanel, 1},
    {Group_FriendMenu, 8, Obj_FriendMenu, 1},
    {Group_Card, 9, Obj_Card, 2},
    {Group_FriendCode, 10, Obj_FriendCode, 6},
    {Group_Profile, 11, Obj_ProfileCursor, 4},
    {Group_IconWnd, 12, Obj_IconWnd, 3},
    {Group_IconList, 13, Obj_IconList, 1},
    {Group_Icons, 14, Obj_IconPos, 43},
    {Group_IconScrollBar, 15, 34, 1},
    {Group_NameText, 16, 0x5B, 1},
    {Group_Notice, 17, 0x5C, 1},
};

// The panel that all the others are attached to; its model depends on the mode (initProc).
muWifiFriendListTask::ObjEntry muWifiFriendListTask::sBaseObj = {NULL, Obj_Base, 1, 2};

const muWifiFriendListTask::ObjEntry muWifiFriendListTask::sWaitObj = {"InfCmnWait_TopN", Obj_Wait, 82, 32};

const muWifiFriendListTask::ObjEntry muWifiFriendListTask::sNameObjs[] = {
    {"MenSelchrWbase", Obj_NameBase, 83, 0},
    {"MenSelchrWhiragana", Obj_NameKeys, 84, 1},
    {"MenSelchrWkatakana", 85, 85, 1},
    {"MenSelchrWalphabet", 86, 86, 1},
    {"MenSelchrWnumber", 87, 87, 1},
    {"MenSelchrWeurope", 88, 88, 1},
    {"MenSelchrWcursor", Obj_NameCursor, 89, 2},
    {"MenSelchrWline", Obj_NameCaret, 90, 3},
};

void muWifiFriendListTask::createObjResFile(const ObjEntry* entries, int count, nw4r::g3d::ResFile* resFile, int priority) {
    int num;
    int i;
    int j;
    const ObjEntry* entry = entries;
    for (i = 0; i < count; i++, entry++) {
        num = 1;
        if (entry->m_first < entry->m_end) {
            num = entry->m_end - entry->m_first;
        }
        for (j = 0; j < num; j++) {
            char animName[0x48];
            MuObject* obj = MuObject::create(resFile, entry->m_name, entry->m_priority + priority, NULL, Heaps::MenuInstance);
            const char* name = entry->m_name;
            m_objs[entry->m_first + j] = obj;
            strcpy(animName, name);
            strcat(animName, "__0");
            obj->changeAnimN(animName);
            if (obj->m_modelAnim != NULL) {
                obj->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

void muWifiFriendListTask::removeObj(MuObject* obj) {
    m_parent->Remove(obj->m_sceneModel);
}

// Attaches the lines of the text to the models.
void muWifiFriendListTask::initMsg(void* msgData) {
    MuMsg* msg = MuMsg::create(3, Heaps::MenuInstance, 0x2B);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 0x2C);
    msg->setMsgData(msgData);

    MuObject* obj = m_objs[Obj_MyPanel];
    msg->attachScnMdlSimple(0, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0, MuMsg::Align_Left);
    msg->setEdgeEnable(0, true);
    msg->setEdge(0, 0x4F, 0x3A, 0x3E, 3.0f);
    msg->setFontType(0, 1);
    msg->attachScnMdlSimple(1, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(1, 0xAC, 0x6D, 0x6D, 0xFF);
    msg->setAlignMode(1, MuMsg::Align_Left);
    msg->setFontType(1, 1);
    msg->attachScnMdlSimple(2, obj->m_sceneModel, 3, 0.0625f);
    msg->setFontColor(2, 0xAC, 0x6D, 0x6D, 0xFF);
    msg->setAlignMode(2, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(2, 30.0f);
    msg->setFontType(2, 1);

    for (int i = 0; i < NumPanels; i++) {
        MuObject* panel = m_objs[Obj_Panel + i];
        int line = i + 3;
        msg->attachScnMdlSimple(line, panel->m_sceneModel, 0, 0.0625f);
        msg->setFontColor(line, 0xFF, 0xFF, 0xFF, 0xFF);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setEdgeEnable(line, true);
        msg->setEdge(line, 0x3F, 0x3A, 0x4F, 3.0f);
        msg->setFontType(line, 1);
        line = i + 7;
        msg->attachScnMdlSimple(line, panel->m_sceneModel, 2, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        line = i + 0xB;
        msg->attachScnMdlSimple(line, panel->m_sceneModel, 3, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        line = i + 0xF;
        msg->attachScnMdlSimple(line, panel->m_sceneModel, 4, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Right);
        msg->setFontColor(line, 0x21, 0x60, 0xE0, 0xFF);
        msg->setFontType(line, 1);
    }

    msg->attachScnMdlSimple(0x13, m_objs[Obj_NumFriend]->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x13, 0xE7, 0xE4, 0xE7, 0xFF);
    msg->setFontType(0x13, 1);

    obj = m_objs[Obj_Card];
    msg->attachScnMdlSimple(0x14, obj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x14, 0, 0, 0, 0xFF);
    msg->setFontType(0x14, 1);
    msg->attachScnMdlSimple(0x15, obj->m_sceneModel, 1, 0.0625f);
    msg->setFontColor(0x15, 0, 0, 0, 0xFF);
    msg->attachScnMdlSimple(0x16, obj->m_sceneModel, 2, 0.0625f);
    msg->setFontColor(0x16, 0x21, 0x60, 0xE0, 0xFF);
    msg->setFontType(0x16, 1);

    MuObject* codeObj = m_objs[Obj_FriendCode];
    msg->attachScnMdlSimple(0x17, codeObj->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0x17, 0xF2, 0x4D, 0x4D, 0xFF);
    msg->setFontType(0x17, 1);
    for (int i = 0; i < 3; i++) {
        int line = i + 0x18;
        msg->attachScnMdlSimple(line, codeObj->m_sceneModel, i + 1, 0.0625f);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        msg->setFontWidthModeFixed(line, 43.0f);
    }
    setFriendCodeTextColor(1);
    msg->attachScnMdlSimple(0x1B, codeObj->m_sceneModel, 4, 0.0625f);
    msg->setFontColor(0x1B, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0x1B, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(0x1B, 43.0f);
    msg->setFontType(0x1B, 1);

    MuObject* keys = m_objs[Obj_CodeKeys];
    for (int i = 0; i < 10; i++) {
        int line = i + 0x1C;
        msg->attachScnMdlSimple(line, keys->m_sceneModel, i, 0.0625f);
        msg->setFontColor(line, 0x57, 0x57, 0x57, 0xFF);
        msg->setFontType(line, 1);
    }

    MuObject* profile = m_objs[Obj_Profile];
    for (int i = 0; i < 4; i++) {
        int line = i + 0x26;
        msg->attachScnMdlSimple(line, profile->m_sceneModel, i, 0.0625f);
        msg->setFontColor(line, 0x4F, 0x3A, 0x3E, 0xFF);
        msg->setAlignMode(line, MuMsg::Align_Left);
        msg->setFontType(line, 1);
        msg->setFontWidthModeFixed(line, 30.2f);
    }
    msg->attachScnMdlSimple(0x2A, profile->m_sceneModel, 4, 0.0625f);

    msg->attachScnMdlSimple(0x2B, m_objs[Obj_NameBase]->m_sceneModel, 0, 0.0625f);
    msg->setFontType(0x2B, 1);
    msg->setAlignMode(0x2B, MuMsg::Align_Left);
    msg->setFontWidthModeFixed(0x2B, 28.0f);
}

void muWifiFriendListTask::setFriendCodeTextColor(int isActive) {
    int color = 0xC6;
    if (isActive != 0) {
        color = 0xFF;
    }
    for (int i = 0; i < 3; i++) {
        m_msg->setFontColor(0x18 + i, color, color, color, 0xFF);
    }
}

void muWifiFriendListTask::initDisp() {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);

    MuObject* root = m_objs[Obj_Root];
    pushBack(m_parent, root->m_sceneModel);
    root->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    pushBack(m_parent, m_groups[Group_Base]);

    nw4r::g3d::ScnMdlExpand* base = m_groups[Group_Base];
    base->PushBack(m_groups[Group_List], "pos02");
    if (m_mode == Mode_FriendList) {
        base->PushBack(m_groups[Group_MyPanel], "pos00");
        base->PushBack(m_objs[Obj_NumFriend]->m_sceneModel, "pos01");
    } else {
        float frame;
        switch (m_mode) {
        case Mode_FriendList:
            break;
        case Mode_Melee:
            frame = 0.0f;
            break;
        case Mode_Battle100:
            frame = 1.0f;
            break;
        case Mode_Homerun:
            frame = 2.0f;
            break;
        case Mode_BossBattle:
            frame = 3.0f;
            break;
        }
        m_objs[Obj_Base]->setFrameVisible(frame);
    }

    m_objs[Obj_MyPanel]->setFrameMatCol(0.0f);
    m_groups[Group_MyPanel]->PushBack(m_objs[Obj_MyIcon]->m_sceneModel, "pos00");
    dispMyPanel();

    for (int i = 0; i < NumPanels; i++) {
        m_objs[Obj_Panel + i]->setFrameMatCol(1.0f);
        nw4r::g3d::ScnMdlExpand* panel = m_groups[Group_Panel + i];
        panel->PushBack(m_objs[Obj_PanelIcon + i]->m_sceneModel, "pos00");
        panel->PushBack(m_objs[Obj_PanelSignal + i]->m_sceneModel, "pos01");
    }

    m_objs[Obj_ScrollBarBack]->setFrameVisible(1.0f);
    m_groups[Group_ScrollBar]->PushBack(m_objs[Obj_ScrollBar]->m_sceneModel, "pos00");
    startColorAnim(m_objs[Obj_ScrollBar], 2);
    pushBack(m_parent, m_objs[Obj_NamePad]->m_sceneModel);
    dispNumFriend();
    setFriendListScrollPosDirect(0.0f);

    for (int i = 0; i < 10; i++) {
        m_msg->printf(i + 0x1C, "%d", i);
    }
    startColorAnim(m_objs[Obj_CodeKeys], 3);
    startColorAnim(m_objs[Obj_CodeDone], 3);
    startColorAnim(m_objs[Obj_NameLine], 3);
    pushBack(m_parent, m_groups[Group_NameText]);
    m_groups[Group_Card]->PushBack(m_objs[Obj_CardIcon]->m_sceneModel, "pos00");
    startColorAnim(m_objs[Obj_Cursor], 1);
    setGlobalCursorPos(0);
    startColorAnim(m_objs[Obj_FriendMenuCursor], 1);
    m_groups[Group_FriendMenu]->PushBack(m_objs[Obj_FriendMenuCursor]->m_sceneModel, "pos00");

    m_scnRoot = fn_801AB6CC(allocator, NULL, 0x10);
    nw4r::g3d::ScnMdlExpand* notice = m_groups[Group_Notice];
    notice->PushBack(m_scnRoot, "pos00");
    pushBack(m_parent, notice);
    setGlobalCursorPos(0);
    initIconListWnd();

    setStep(Step_Appear);
}

void muWifiFriendListTask::setVisibleApealPanelHelp(int visible) {
    if (visible) {
        m_msg->printIndex(0x2A, 0x12, NULL);
    } else {
        m_msg->printf(0x2A, "");
    }
}

void muWifiFriendListTask::initIconListWnd() {
    int numRows = (m_numIcons + 5) / 6;
    nw4r::g3d::ScnMdlExpand* list = m_groups[Group_IconList];
    if (numRows > NumVisibleIconRows) {
        nw4r::g3d::ScnMdlExpand* scrollBar = m_groups[Group_IconScrollBar];
        scrollBar->PushBack(m_objs[Obj_IconScrollBar]->m_sceneModel, "pos00");
        list->PushBack(scrollBar, "pos00");
        numRows = NumVisibleIconRows;
    }
    m_objs[Obj_IconList]->setFrameNode((float)numRows - 1.0f);
    nw4r::g3d::ScnMdlExpand* wnd = m_groups[Group_IconWnd];
    wnd->PushBack(list, "pos00");
    wnd->PushBack(m_objs[Obj_IconListBack]->m_sceneModel, "pos00");
    m_groups[Group_IconWnd]->PushBack(m_groups[Group_Icons], "pos00");
    m_objs[Obj_IconCursor]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_objs[Obj_IconScrollBar]->changeAnimN(1, 2, false, false);
    m_objs[Obj_IconScrollBar]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
}

void muWifiFriendListTask::dispMyPanel() {
    char text[0x54];
    setMyIcon(this);
    strcpy(text, m_profile.m_name);
    m_msg->printf(0, text);
    printFriendCode(m_msg, 1, m_profile.m_userId);
    strcpy(text, m_profile.m_comment);
    m_msg->printf(2, text);
}

void muWifiFriendListTask::dispFriendPanel(int panel, u8 index) {
    char text[0x54];
    setFriendIcon(this, panel + Obj_PanelIcon, m_friends[index]);
    strcpy(text, m_friends[index].m_name);
    m_msg->printf(panel + 3, text);

    int status = m_friends[index].m_status;
    u8 r, g, b;
    u8 commentR, commentG, commentB;
    if (isOnline(status)) {
        bool isJoinable = false;
        switch (m_mode) {
        case Mode_Melee:
            if (status == 0x13 || status == 0x17) isJoinable = true;
            break;
        case Mode_Battle100:
            if (status == 0x14) isJoinable = true;
            break;
        case Mode_Homerun:
            if (status == 0x15 || status == 0x18) isJoinable = true;
            break;
        case Mode_BossBattle:
            if (status == 0x16) isJoinable = true;
            break;
        default:
            if (status >= 0x13 && status < 0x19) isJoinable = true;
            break;
        }
        if (isJoinable) {
            r = 0xC8;
            g = 0;
            b = 0;
        } else {
            r = 0x6E;
            g = 0x8E;
            b = 0xBE;
        }
        commentR = 0x6E;
        commentG = 0x8E;
        commentB = 0xBE;
    } else {
        r = 0x96;
        g = 0x96;
        b = 0x96;
        commentR = 0x96;
        commentG = 0x96;
        commentB = 0x96;
    }
    int line = panel + 7;
    m_msg->setFontColor(line, r, g, b, 0xFF);
    printStatus(this, line, status);

    line = panel + 0xB;
    m_msg->setFontColor(line, commentR, commentG, commentB, 0xFF);
    if (status != 0) {
        strcpy(text, m_friends[index].m_comment);
        m_msg->printf(line, text);
    } else {
        u64 code = m_friends[index].m_code;
        if (code != 0) {
            printFriendCode(m_msg, line, code);
        } else {
            m_msg->printf(line, "");
        }
    }

    float frame = 5.0f - (float)(int)m_friends[index].m_roundTripTime;
    MuObject* signal = m_objs[Obj_PanelSignal + panel];
    signal->setFrameMatCol(frame);
    signal->setFrameVisible(frame);

    line = panel + 0xF;
    printEntryPlayers(this, line, index, status);
}

// What the menu shows for each status of a friend.
const muWifiFriendListTask::StatusInfo muWifiFriendListTask::sStatusInfo[] = {
    {0x0, 0, 6}, // 0x00
    {0x1, 0, 6}, // 0x01
    {0x2, 0, 6}, // 0x02
    {0x3, 0, 6}, // 0x03
    {0x4, 0, 6}, // 0x04
    {0x5, 0, 6}, // 0x05
    {0x6, 0, 6}, // 0x06
    {0x7, 0, 6}, // 0x07
    {0x8, 0, 6}, // 0x08
    {0x9, 0, 6}, // 0x09
    {0xA, 0, 6}, // 0x0A
    {0x7, 0, 6}, // 0x0B
    {0x8, 0, 6}, // 0x0C
    {0x9, 0, 6}, // 0x0D
    {0xA, 0, 6}, // 0x0E
    {0x3, 0, 6}, // 0x0F
    {0x4, 0, 6}, // 0x10
    {0x5, 0, 6}, // 0x11
    {0x6, 0, 6}, // 0x12
    {0xB, 4, 0}, // 0x13
    {0xC, 2, 1}, // 0x14
    {0xD, 2, 2}, // 0x15
    {0xE, 2, 3}, // 0x16
    {0xF, 4, 4}, // 0x17
    {0x10, 2, 5}, // 0x18
    {0x3, 0, 6}, // 0x19
    {0x4, 0, 6}, // 0x1A
    {0x5, 0, 6}, // 0x1B
    {0x6, 0, 6}, // 0x1C
};

void muWifiFriendListTask::dispNumFriend() {
    m_msg->printf(0x13, "%d/%d", m_numFriends, NumFriends);
    m_objs[Obj_NumFriend]->setFrameMatCol(getNumFree() <= 0 ? 1.0f : 0.0f);
    nw4r::g3d::ScnMdlExpand* base = m_groups[Group_Base];
    nw4r::g3d::ScnMdlExpand* scrollBar = m_groups[Group_ScrollBar];
    base->Remove(scrollBar);
    if (m_numFriends > NumVisibleFriends) {
        base->PushBack(scrollBar, "pos03");
    }
}

void muWifiFriendListTask::redrawFriendList() {
    setFriendListScrollPosDirect(m_scrollPos);
}

// Shows the list with the friend of the number pos (it can be between two friends) at the top, and moves the scroll bar.
void muWifiFriendListTask::setFriendListScrollPosDirect(float pos) {
    nw4r::g3d::ScnMdlExpand* list = m_groups[Group_List];
    MuObject* listObj = m_objs[Obj_List];
    Vec3f nodePos;
    for (int i = 0; i < NumPanels; i++) {
        list->Remove(m_groups[Group_Panel + i]);
    }

    int numPanels = NumVisibleFriends;
    float offset = fmod(pos, 1.0);
    if (0.0f != offset) {
        numPanels = NumPanels;
    }
    int friendNo = (int)pos;
    for (int i = 0; i < numPanels && friendNo < m_numFriends; i++, friendNo++) {
        char node[8];
        dispFriendPanel(i, m_friendOrder[friendNo]);
        sprintf(node, "pos%02d", i + 1);
        list->PushBack(m_groups[Group_Panel + i], node);
        listObj->getPos(&nodePos, node);
        nodePos.m_y = 7.9f * ((float)-i + offset);
        listObj->setPos(&nodePos, node);
    }

    if (m_numFriends > NumVisibleFriends) {
        const float barLength = -17.0f;
        MuObject* bar = m_objs[Obj_ScrollBar];
        bar->getPos(&nodePos, "downN");
        float ratio = 3.0f / (float)m_numFriends;
        nodePos.m_y = -2.0f + barLength * ratio;
        bar->setPos(&nodePos, "downN");
        bar->getPos(&nodePos, "upN");
        float length = __fabsf(barLength);
        nodePos.m_y = pos / (float)(m_numFriends - NumVisibleFriends) * -(length - length * ratio);
        bar->setPos(&nodePos, "upN");
    }
    m_scrollPos = pos;
}

// Shows the notice of an error of the network in place of the window that is open.
void muWifiFriendListTask::dispNetworkError(int error, int errorCode) {
    if (m_wnd != NULL) {
        m_wnd->deleteWnd();
        m_wnd->exit();
        m_wnd = NULL;
    }
    m_scnRoot->Remove(m_groups[Group_Card]);
    m_scnRoot->Remove(m_objs[Obj_Wait]->m_sceneModel);
    m_wnd = fn_800BEEB8(0, m_errorMsgData, muWifiInterfaceTask::getErrorMsgID(error), m_resFile, m_scnRoot, 0x1F, 0, 0x2A, 0x2B,
                        0, 0, 0xF0);
    if (muWifiInterfaceTask::haveErrorCode(error)) {
        char text[0x80];
        char* data;
        u32 size;
        Message::getPrintIndexData(m_errorMsgData, 0x13, &data, &size);
        memcpy(text, data, size);
        size += sprintf(text + size, "%05d", errorCode);
        m_wnd->dispSubMsg(text);
    }
}

// The frame of the pad mark of the base panel for each kind of controller.
static const u8 sPadFrames[] = {0, 1, 2, 3};

void muWifiFriendListTask::processDefault() {
    if (!m_isNetworkError) {
        int error;
        int errorCode;
        if (m_isOffline) {
            gfPadStatus pad;
            error = 0;
            g_gfPadSystem->getSysPadStatus(3, &pad);
            if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
                m_isNetworkError = true;
                error = 1;
                errorCode = 12345;
            }
        } else {
            error = fn_800CBCB0(g_muWifiInterfaceTask, &errorCode);
        }
        if (error != 0) {
            dispNetworkError(error, errorCode);
            m_isNetworkError = true;
        }
    }
    if (m_isNetworkError) {
        if (m_wnd != NULL && m_wnd->m_step == 3) {
            if (!m_isOffline) {
                lbl_805A0434->freeDisplayOrder();
            }
            m_step = Step_End;
            m_result = 8;
        }
        return;
    }

    updateFriendList();
    if (m_step == Step_TopMenu) {
        sortFriendList();
    }
    fn_800B9984(&m_controller);
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(m_padNo, &pad);
    m_objs[Obj_Base]->setFrameTex((float)sPadFrames[pad.m_controllerType]);

    int step = m_step;
    if (sSteps[step].m_main != NULL) {
        int next = sSteps[step].m_main(this);
        if (next != step) {
            if (next == Step_End && !m_isOffline) {
                lbl_805A0434->freeDisplayOrder();
            }
            setStep(next);
        }
    }
    baseMain();
    setMyIcon(this);
    friendListScrollMain();
    iconListWndScrollMain();
}

// The animations of the base panel for each state (m_baseState).
static const muWifiFriendListTask::BaseStateEntry sBaseStates[] = {
    {{0, 0}, 6, false},
    {{0, 0}, 0, true},
    {{1, 0xFF}, 0, true},
    {{1, 0xFF}, 6, false},
    {{2, 0xFF}, 0, true},
    {{3, 0xFF}, 0, true},
    {{3, 0xFF}, 6, false},
    {{4, 0xFF}, 0, true},
    {{5, 3}, 0, true},
    {{5, 3}, 6, false},
    {{6, 4}, 0, true},
    {{7, 1}, 0, true},
    {{7, 1}, 6, false},
    {{8, 2}, 0, true},
    {{9, 5}, 0, true},
    {{9, 5}, 6, false},
    {{10, 6}, 0, true},
};

void muWifiFriendListTask::setBaseState(int state) {
    const BaseStateEntry* entry = &sBaseStates[state];
    MuObject* base = m_objs[Obj_Base];
    int anim;
    if (m_mode != Mode_FriendList) {
        anim = entry->m_anim[1];
    } else {
        anim = entry->m_anim[0];
    }
    base->changeAnimN(anim, 1, entry->m_isPlayed, false);
    base->setFrameNode((float)entry->m_frame);
    float frame;
    if (m_numFriends <= 0) {
        frame = 0.0f;
    } else if (state >= 0xB && state <= 0x10) {
        frame = 2.0f;
    } else {
        frame = 1.0f;
    }
    base->setFrameMatCol(frame);
    m_baseState = state;
}

// Goes on to the state that follows when the animation of the base panel has ended.
void muWifiFriendListTask::baseMain() {
    u32 state = m_baseState;
    if (sBaseStates[state].m_isPlayed && m_objs[Obj_Base]->isNodeAnimFinished()) {
        switch (state) {
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            setBaseState(0);
            break;
        case 2:
            setBaseState(3);
            break;
        case 5:
            setBaseState(6);
            break;
        case 8:
            setBaseState(9);
            break;
        case 11:
            setBaseState(12);
            break;
        case 14:
            setBaseState(15);
            break;
        case 16:
            setBaseState(12);
            break;
        }
    }
}

// Moves the list to m_scrollTop and shows the cursor on the panel that is selected.
void muWifiFriendListTask::friendListScrollMain() {
    float pos = m_scrollPos;
    float distance = (float)m_scrollTop - pos;
    if (0.0f != distance) {
        if (__fabsf(distance) >= 0.01f) {
            pos += distance / 5.0f;
        } else {
            pos = (float)m_scrollTop;
        }
    }
    setFriendListScrollPosDirect(pos);
    if (m_isFriendListActive == 1) {
        int cursor;
        if (m_friendListCursor >= 0 && m_friendListCursor < NumVisibleFriends && !m_isOnScrollBar) {
            cursor = m_friendListCursor + Cursor_FirstFriend;
            if ((float)m_scrollTop > pos) {
                cursor++;
            }
            m_objs[Obj_ScrollBar]->setFrameVisible(0.0f);
        } else {
            cursor = Cursor_None;
        }
        dispCursor(cursor);
        if (m_isOnScrollBar) {
            m_objs[Obj_ScrollBar]->setFrameVisible(1.0f);
        }
    }
}

const muWifiFriendListTask::StepFuncs muWifiFriendListTask::sSteps[] = {
    {initStepAppear, mainStepAppear},
    {initStepInitialError, mainStepInitialError},
    {initStepTopMenu, mainStepTopMenu},
    {initStepToFriendList, mainStepToFriendList},
    {initFriendList, mainFriendList},
    {initFromFriendList, mainFromFriendList},
    {initToFriendMenu, mainToFriendMenu},
    {initFriendMenu, mainFriendMenu},
    {initFromFriendMenu, mainFromFriendMenu},
    {initJoinGameConfirm, mainJoinGameConfirm},
    {initJoinGameClosed, mainJoinGameClosed},
    {initJoinGameMatching, mainJoinGameMatching},
    {initWaitJoinGamePermitted, mainWaitJoinGamePermitted},
    {initJoinGameError, mainJoinGameError},
    {initDeleteFriendConfirm, mainDeleteFriendConfirm},
    {initDeleteFriendConfirm, mainDeleteFriendConfirm},
    {initDeleteFriendDone, mainDeleteFriendDone},
    {initToFriendCode, mainToFriendCode},
    {initFriendCode, mainFriendCode},
    {initFriendCodeError, mainFriendCodeError},
    {initFromFriendCode, mainFromFriendCode},
    {initFriendCodeToFriendName, mainFriendCodeToFriendName},
    {initFriendName, mainFriendName},
    {initFriendNameToFriendCode, mainFriendNameToFriendCode},
    {initToProfile, mainToProfile},
    {initProfile, mainProfile},
    {initFromProfile, mainFromProfile},
    {initToProfileName, mainToProfileName},
    {initProfileName, mainProfileName},
    {initAppearIconWnd, mainAppearIconWnd},
    {initSelectIcon, mainSelectIcon},
    {initLeaveIconWnd, mainLeaveIconWnd},
    {initCreateGame, mainCreateGame},
    {NULL, NULL},
};

const muWifiFriendListTask::CursorEntry muWifiFriendListTask::sCursorPos[] = {
    {Group_Base, "pos00", 0},
    {Group_Base, "pos01", 1},
    {Group_List, "pos01", 2},
    {Group_List, "pos02", 3},
    {Group_List, "pos03", 4},
    {Group_List, "pos04", 4},
    {Group_List, "pos00", 5},
    {0, NULL, 0},
};

// Attaches the cursor to one of its places (Cursor_None: hides it).
void muWifiFriendListTask::dispCursor(int pos) {
    int i;
    MuObject* cursor = m_objs[Obj_Cursor];
    for (i = 0; i < NumCursorPos; i++) {
        m_groups[sCursorPos[i].m_groupNo]->Remove(cursor->m_sceneModel);
    }
    if (pos != Cursor_None) {
        m_groups[sCursorPos[pos].m_groupNo]->PushBack(cursor->m_sceneModel, sCursorPos[pos].m_node);
        cursor->setFrameNode((float)sCursorPos[pos].m_frame);
    }
}

// Selects the profile of the player (0), "add a friend" (1) or the friend list (2).
void muWifiFriendListTask::setGlobalCursorPos(int pos) {
    CursorPos cursor;
    switch (pos) {
    case 0:
        cursor = Cursor_MyProfile;
        break;
    case 1:
        cursor = Cursor_AddFriend;
        break;
    case 2:
        cursor = Cursor_FriendList;
        break;
    }
    dispCursor(cursor);
    m_globalCursorPos = pos;
}

void muWifiFriendListTask::setFriendListCursorPos(int pos) {
    m_friendListCursor = pos;
}

void muWifiFriendListTask::setFriendMenuCursorPos(int pos) {
    m_objs[Obj_FriendMenuCursor]->setFrameNode(6.0f + (float)pos);
    m_friendMenuCursor = pos;
}

// Shows the keys of the friend code (0) or only the text (1).
void muWifiFriendListTask::prepareFriendCodeTextBox(int mode) {
    nw4r::g3d::ScnMdlExpand* group = m_groups[Group_FriendCode];
    group->Clear();
    float frame;
    if (mode == 0) {
        group->PushBack(m_objs[Obj_CodeKeys]->m_sceneModel, "pos00");
        group->PushBack(m_objs[Obj_CodeDone]->m_sceneModel, "pos00");
        frame = 0.0f;
    } else {
        frame = 1.0f;
    }
    m_objs[Obj_FriendCode]->setFrameVisible(frame);
}

void muWifiFriendListTask::setFriendCodeNumCursorPos(int digit) {
    float frame = digit;
    MuObject* keys = m_objs[Obj_CodeKeys];
    keys->setFrameNode(frame);
    keys->setFrameVisible(frame);
    m_objs[Obj_CodeDone]->setFrameVisible(strlen(m_code) >= 12 ? 1.0f : 0.0f);
    m_codeDigit = digit;
    m_codeCursorCate = 0;
}

void muWifiFriendListTask::setFriendCodeCursorCate(int cate) {
    MuObject* keys = m_objs[Obj_CodeKeys];
    float frame;
    switch (cate) {
    case 0:
        frame = (float)m_codeDigit;
        break;
    case 1:
        frame = 10.0f;
        break;
    case 2:
        frame = 11.0f;
        break;
    }
    keys->setFrameNode(frame);
    keys->setFrameVisible(frame);
    if (cate == 2) {
        frame = 2.0f;
    } else if (strlen(m_code) >= 12) {
        frame = 1.0f;
    } else {
        frame = 0.0f;
    }
    m_objs[Obj_CodeDone]->setFrameVisible(frame);
    m_objs[Obj_CodeDone]->setFrameNode(frame);
    m_codeCursorCate = cate;
}

// Shows the friend code that is typed in three groups of four digits.
void muWifiFriendListTask::dispCode() {
    int i;
    u32 pos = 0;
    u32 len = strlen(m_code);
    for (i = 0; i < 3 && pos < len; i++) {
        char text[5];
        int j = 0;
        while (j < 4 && pos < len) {
            text[j] = m_code[pos];
            j++;
            pos++;
        }
        text[j] = 0;
        m_msg->printf(i + 0x18, text);
    }
    for (; i < 3; i++) {
        m_msg->printf(i + 0x18, "");
    }
}

int muWifiFriendListTask::getProfileCursorPosByCate(int cate, int column, int apeal) {
    int pos = cate;
    switch (cate) {
    case 0:
        if (column == 0) {
            pos = 0;
        } else {
            pos = 1;
        }
        break;
    case 1:
        pos = apeal + 2;
        break;
    case 2:
        pos = 6;
        break;
    }
    return pos;
}

void muWifiFriendListTask::setProfileCursorPos(int pos) {
    m_objs[Obj_ProfileCursor]->changeAnimN(pos, 1, false, false);
}

// The name of a friend, the name of the player, the four short comments and the comment.
const muWifiFriendListTask::NameEntrySetting muWifiFriendListTask::sNameEntries[] = {
    {Group_FriendCode, false, 0xFF, 6, true, 0x1B},
    {Group_Profile, false, Obj_NameCaret, 0, true, 0x2B},
    {Group_Profile, true, 0xFF, 1, false, 0},
    {Group_Profile, true, 0xFF, 2, false, 0},
    {Group_Profile, true, 0xFF, 3, false, 0},
    {Group_Profile, true, 0xFF, 4, false, 0},
    {Group_Profile, true, 0xFF, 5, true, 2},
};

void muWifiFriendListTask::initNameEntry(int kind) {
    nw4r::g3d::ScnMdlExpand* group = m_groups[sNameEntries[kind].m_groupNo];
    bool allowEmpty = sNameEntries[kind].m_allowEmpty;
    u8 lineObjNo = sNameEntries[kind].m_lineObjNo;
    MuObject* line;
    float frame;
    if (lineObjNo != 0xFF) {
        line = m_objs[lineObjNo];
        frame = 0.0f;
    } else {
        line = NULL;
        frame = allowEmpty ? 1.0f : 2.0f;
    }
    m_objs[Obj_NameBase]->setFrameVisible(frame);
    m_objs[Obj_NameCursor]->setFrameVisible(frame);
    m_nameEntry.init(m_parent, reinterpret_cast<nw4r::g3d::ScnMdl*>(group), m_objs[Obj_NameBase], &m_objs[Obj_NameKeys],
                     m_objs[Obj_NameCursor], line, sNameEntries[kind].m_msgNo, sNameEntries[kind].m_isMsgUsed ? m_msg : NULL, 0, allowEmpty);
    if (!allowEmpty) {
        m_nameEntry.m_padNo = m_padNo;
    }
    if (lineObjNo == 0xFF) {
        char node[8];
        sprintf(node, "pos%02d", sNameEntries[kind].m_lineNode);
        m_groups[Group_NameText]->PushBack(m_objs[Obj_NameLine]->m_sceneModel, node);
    }
}

void muWifiFriendListTask::initStepAppear(muWifiFriendListTask* task) {
    task->setBaseState(1);
}

int muWifiFriendListTask::mainStepAppear(muWifiFriendListTask* task) {
    int step = task->m_step;
    if (task->m_baseState != 1) {
        int error = 0;
        if (task->m_mii != NULL) {
            if (task->m_profile.m_icon == IconMii) {
                RFLStoreData storeData;
                if (!task->m_mii->getMyMiiStoreDataByCreateID(task->m_profile.m_miiId, &storeData)) {
                    error = 2;
                }
            }
        } else {
            error = 1;
        }
        if (error == 0) {
            step = Step_TopMenu;
        } else {
            if (error == 1) {
                task->m_msgId = 0x15;
            } else {
                task->m_msgId = 0x16;
            }
            step = Step_InitialError;
            task->m_profile.m_icon = 0;
        }
        if (!task->m_isOffline) {
            task->flushMyProfile();
        }
    }
    return step;
}

void muWifiFriendListTask::initStepInitialError(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), task->m_msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0x1E, 0x2A,
                              0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainStepInitialError(muWifiFriendListTask* task) {
    if (task->m_wnd->m_step == 3) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return Step_TopMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initStepTopMenu(muWifiFriendListTask* task) {
    task->setGlobalCursorPos(task->m_globalCursorPos);
    task->m_isFriendListActive = 0;
    task->dispNumFriend();
}

// HYPOTHESIS: this stands for a member of muWifiFriendListTask. BYTES: the version written with the members is about 99%
// (two registers swapped), so the raw exact one stays until that is solved.
namespace jj_4238 {


struct RawPadStatus {
    u32 words[16];
};

struct Vec2 {
    float x;
    float y;
    Vec2() {}
    Vec2(const Vec2& other) {
        x = other.x;
        y = other.y;
    }
};

struct PadStatus {
    u32 words[6];
    Vec2 vectors[3];
    unsigned char bytes[9];
    int last;
};

struct Scene {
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
    virtual void v11();
    virtual void v12();
    virtual void remove(void*);
};

struct Object {
    char pad[0x10];
    void* model;
};

struct Entry {
    unsigned char scene;
    char pad[3];
    char* node;
    unsigned char frame;
    char tail[3];
};

extern "C" {
extern gfPadSystem* g_gfPadSystem;
extern const Entry sCursorPos__WFL[];

void getSysPadStatus__11gfPadSystemFiP11gfPadStatus(void*, int, RawPadStatus*);
void Pushback__Q34nw4r3g3d6ScnMdlFPvPvPc(void*, void*, char*);
void setFrameNode__8MuObjectFf(void*, float);
void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
}

inline RawPadStatus getRawPadStatus() {
    RawPadStatus status;
    getSysPadStatus__11gfPadSystemFiP11gfPadStatus(g_gfPadSystem, 0xF0, &status);
    return status;
}

struct Input {
    PadStatus status;

    Input(const PadStatus& source) : status(source) {}
};

inline void updateSelection(char* self, int choice) {
    Object* object;
    int selected;

    switch (choice) {
    case 0:
        selected = 0;
        break;
    case 1:
        selected = 1;
        break;
    case 2:
        selected = 6;
        break;
    }

    object = *(Object**)(self + 0x94);
    for (int i = 0; i < 8; i++) {
        Scene* scene =
            *(Scene**)(self + 0x1BC + sCursorPos__WFL[i].scene * 4);
        scene->remove(object->model);
    }

    if (selected != 7) {
        Pushback__Q34nw4r3g3d6ScnMdlFPvPvPc(
            *(void**)(self + 0x1BC +
                      sCursorPos__WFL[selected].scene * 4),
            object->model,
            sCursorPos__WFL[selected].node);

        setFrameNode__8MuObjectFf(
            object, (float)sCursorPos__WFL[selected].frame);
    }
}

extern "C" int mainStepTopMenu__20muWifiFriendListTaskFP20muWifiFriendListTask(char* self) {
    int choice;
    int state = *(int*)(self + 0x24C4);

    choice = *(int*)(self + 0x24D4);

    Input input(*(PadStatus*)&getRawPadStatus());
    u32 buttons = *(u32*)(self + 0x218);

    if (buttons & 8) {
        if (--choice < 0)
            choice = 0;

        if (choice == 1) {
            if (*(int*)(self + 0x2A28) != 0 ||
                64 - *(int*)(self + 0x24C0) <= 0)
                --choice;
        }
    }

    if (buttons & 4) {
        if (++choice >= 3)
            choice = 2;

        if (choice == 1) {
            if (*(int*)(self + 0x2A28) != 0 ||
                64 - *(int*)(self + 0x24C0) <= 0) {
                choice = *(int*)(self + 0x24C0) <= 0 ? 0 : choice + 1;
            }
        }

        if (*(int*)(self + 0x24C0) <= 0 && choice == 2)
            choice = 1;
    }

    if (choice != *(int*)(self + 0x24D4)) {
        updateSelection(self, choice);
        *(int*)(self + 0x24D4) = choice;
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 0, -1, 0, 0, -1);
    }

    if (input.status.words[3] & 0x200) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 2, -1, 0, 0, -1);
        *(int*)(self + 0x44) = 7;
        state = 0x21;
    }

    if ((input.status.words[3] & 0x100) ||
        (input.status.words[3] & 0x1000)) {
        playSE__9sndSystemF5SndIDiiii(g_sndSystem, 1, -1, 0, 0, -1);

        switch (*(int*)(self + 0x24D4)) {
        case 0:
            if (*(int*)(self + 0x2A28) == 0)
                state = 0x18;
            else
                state = 0x20;
            break;
        case 1:
            state = 0x11;
            break;
        case 2:
            state = 3;
            break;
        }
    }

    if (choice == 2 && *(int*)(self + 0x24C0) <= 3) {
        *(int*)(self + 0x24E0) = 1;
        state = 4;
        *(int*)(self + 0x24D8) = 0;
    }

    return state;
}
}

void muWifiFriendListTask::initStepToFriendList(muWifiFriendListTask* task) {
    task->setBaseState(0xB);
    task->m_objs[Obj_NumFriend]->setFrameMatCol(2.0f);
    task->m_isFriendListActive = 1;
}

int muWifiFriendListTask::mainStepToFriendList(muWifiFriendListTask* task) {
    if (task->m_baseState != 0xB) {
        return Step_FriendList;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendList(muWifiFriendListTask* task) { }

int muWifiFriendListTask::mainFriendList(muWifiFriendListTask* task) {
    int step = task->m_step;
    bool isToTopMenu = false;
    u32 repeat = task->m_controller.m_trigger;
    u32 pressed = task->m_controller.m_pressed;
    u32 subRepeat = task->m_controller.m_subRepeat;
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    int cursor = task->m_friendListCursor;
    int top = task->m_scrollTop;

    if (task->m_numFriends > NumVisibleFriends) {
        if (subRepeat & 8) {
            top -= NumVisibleFriends;
            if (top < 0) {
                top = 0;
            }
        }
        if (subRepeat & 4) {
            top += NumVisibleFriends;
            if (top > task->m_numFriends - NumVisibleFriends) {
                top = task->m_numFriends - NumVisibleFriends;
            }
        }
        if (task->m_friendListCursor != cursor || task->m_scrollTop != top) {
            playSE(7);
        }
    }

    if (!task->m_isOnScrollBar) {
        if (repeat & 8) {
            int oldCursor = cursor;
            int oldTop = top;
            cursor--;
            if (cursor < 0) {
                if (task->m_numFriends > NumVisibleFriends) {
                    top--;
                    if (top < 0) {
                        top = task->m_numFriends - NumVisibleFriends;
                        cursor = NumVisibleFriends - 1;
                    } else {
                        cursor = 0;
                    }
                } else {
                    cursor = 0;
                    isToTopMenu = true;
                }
            }
            if (cursor <= 0 && top <= 0) {
                task->m_controller.initRepeatCounter(8);
            }
            if (oldCursor != cursor || oldTop != top) {
                playSE(0);
            }
        }
        if (repeat & 4) {
            int oldCursor = cursor;
            int oldTop = top;
            cursor++;
            // BYTES: the original tests the number of friends twice.
            if (task->m_numFriends > NumVisibleFriends) {
                if (cursor >= NumVisibleFriends && task->m_numFriends > NumVisibleFriends) {
                    top++;
                    if (top > task->m_numFriends - NumVisibleFriends) {
                        top = 0;
                        cursor = 0;
                    } else {
                        cursor = NumVisibleFriends - 1;
                    }
                }
            } else if (cursor >= task->m_numFriends) {
                cursor = task->m_numFriends - 1;
            }
            if (cursor >= NumVisibleFriends - 1 && top >= task->m_numFriends - NumVisibleFriends) {
                task->m_controller.initRepeatCounter(4);
            }
            if (oldCursor != cursor || oldTop != top) {
                playSE(0);
            }
        }
        if (task->m_numFriends > NumVisibleFriends && (repeat & 2)) {
            task->m_isOnScrollBar = true;
            playSE(0);
        }
    } else {
        int oldTop = top;
        if (top > 0) {
            if (repeat & 8) {
                top -= NumVisibleFriends;
                if (top < 0) {
                    top = 0;
                }
            }
        } else if (pressed & 8) {
            top = task->m_numFriends - NumVisibleFriends;
        }
        if (top < task->m_numFriends - NumVisibleFriends) {
            if (repeat & 4) {
                top += NumVisibleFriends;
                if (top > task->m_numFriends - NumVisibleFriends) {
                    top = task->m_numFriends - NumVisibleFriends;
                }
            }
        } else if (pressed & 4) {
            top = 0;
        }
        if (oldTop != top) {
            playSE(7);
        }
        if (repeat & 1) {
            playSE(0);
            task->m_isOnScrollBar = false;
        }
    }

    if (cursor != task->m_friendListCursor) {
        task->setFriendListCursorPos(cursor);
    }
    if (top != task->m_scrollTop) {
        task->m_scrollTop = top;
    }
    if (isToTopMenu) {
        if (task->m_mode == Mode_FriendList) {
            task->setGlobalCursorPos(1);
        } else {
            task->setGlobalCursorPos(0);
        }
        playSE(0);
        step = Step_TopMenu;
    }
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        playSE(2);
        if (task->m_numFriends <= NumVisibleFriends) {
            task->m_result = 7;
            step = Step_End;
        } else {
            task->m_objs[Obj_ScrollBar]->setFrameVisible(0.0f);
            step = Step_FromFriendList;
            task->m_isOnScrollBar = false;
        }
    }
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        if (!task->m_isOnScrollBar) {
            playSE(1);
            step = Step_ToFriendMenu;
        }
    }
    return step;
}

void muWifiFriendListTask::initFromFriendList(muWifiFriendListTask* task) {
    task->setBaseState(0xD);
    task->m_objs[Obj_MyPanel]->setFrameMatCol(0.0f);
}

int muWifiFriendListTask::mainFromFriendList(muWifiFriendListTask* task) {
    if (task->m_baseState != 0xD) {
        return Step_TopMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initToFriendMenu(muWifiFriendListTask* task) {
    task->setBaseState(task->m_numFriends <= NumVisibleFriends ? 8 : 0xE);
    MuObject* menu = task->m_objs[Obj_FriendMenu];
    pushBack(task->m_parent, task->m_groups[Group_FriendMenu]);
    menu->changeAnimN(0, 1, true, false);
    menu->setFrameVisible(task->isWaitingForPlayers(task->getSelectedFriend().m_status) ? 0.0f : 1.0f);
    menu->setFrameMatCol(task->m_mode != Mode_FriendList ? 1.0f : 0.0f);

    MuObject* panel = task->m_objs[Obj_FriendMenuPanel];
    panel->changeAnimN(0, 0x10, true, false);
    panel->setFrameVisible((float)task->m_friendListCursor);
    pushBack(task->m_parent, panel->m_sceneModel);
    task->setFriendMenuCursorPos(0);
}

int muWifiFriendListTask::mainToFriendMenu(muWifiFriendListTask* task) {
    if (task->m_objs[Obj_FriendMenu]->isNodeAnimFinished()) {
        return Step_FriendMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initFriendMenu(muWifiFriendListTask* task) {
    task->setGlobalCursorPos(task->m_globalCursorPos);
    task->m_isFriendListActive = 0;
    task->dispCursor(Cursor_None);
}

int muWifiFriendListTask::mainFriendMenu(muWifiFriendListTask* task) {
    int step = task->m_step;
    u32 repeat = task->m_controller.m_trigger;
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    int isJoinable = task->isWaitingForPlayers(task->getSelectedFriend().m_status);
    task->m_objs[Obj_FriendMenu]->setFrameVisible(isJoinable ? 0.0f : 1.0f);

    // back, join the game, delete the friend
    int items[3];
    int count = 0;
    items[count++] = 0;
    if (isJoinable) {
        items[count++] = 1;
    }
    if (task->m_mode == Mode_FriendList) {
        items[count++] = 2;
    }
    int i;
    for (i = 0; i < count; i++) {
        if (task->m_friendMenuCursor == items[i]) {
            break;
        }
    }
    if (i >= count) {
        i = 0;
    }
    if (repeat & 8) {
        i--;
        if (i < 0) {
            i = 0;
        }
    }
    if (repeat & 4) {
        i++;
        if (i >= count) {
            i = count - 1;
        }
    }
    int item = items[i];
    if (item != task->m_friendMenuCursor) {
        playSE(0);
        task->setFriendMenuCursorPos(item);
    }

    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        playSE(2);
        step = Step_FromFriendMenu;
    }
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        playSE(1);
        switch (item) {
        case 0:
            step = Step_FromFriendMenu;
            break;
        case 1:
            step = Step_JoinGameConfirm;
            break;
        case 2:
            step = Step_DeleteFriendConfirm;
            break;
        }
    }
    return step;
}

void muWifiFriendListTask::initFromFriendMenu(muWifiFriendListTask* task) {
    task->setBaseState(task->m_numFriends <= NumVisibleFriends ? 0xA : 0x10);
    task->m_objs[Obj_FriendMenu]->changeAnimN(1, 1, true, false);
    task->m_objs[Obj_FriendMenuPanel]->changeAnimN(1, 0x10, true, false);
}

int muWifiFriendListTask::mainFromFriendMenu(muWifiFriendListTask* task) {
    if (task->isFriendSaveDone() && task->m_objs[Obj_FriendMenu]->isNodeAnimFinished()) {
        task->m_parent->Remove(task->m_groups[Group_FriendMenu]);
        task->m_parent->Remove(task->m_objs[Obj_FriendMenuPanel]->m_sceneModel);
        if (task->m_numFriends <= 0) {
            task->setGlobalCursorPos(1);
            task->setGlobalCursorPos(task->m_globalCursorPos);
            task->m_isFriendListActive = 0;
            return Step_TopMenu;
        }
        task->m_isFriendListActive = 1;
        return Step_FriendList;
    }
    return task->m_step;
}

// Shows the friend that is selected on the card of the confirmations.
void muWifiFriendListTask::dispCard() {
    char name[0x15];
    u8 index = getSelectedFriendNo();
    if (m_friends[index].m_icon != IconMii) {
        setIconTex(m_objs, Obj_CardIcon, getIconTexNo(this, m_friends[index].m_icon));
    } else {
        setFriendMiiTex(this, m_objs[Obj_CardIcon], "lambert117", m_friends[index].m_no);
    }
    strcpy(name, m_friends[index].m_name);
    m_msg->printf(0x14, name);
    int status = m_friends[index].m_status;
    printStatus(this, 0x15, status);
    printEntryPlayers(this, 0x16, index, status);
}

void muWifiFriendListTask::initJoinGameConfirm(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), 0x17, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
    task->dispCard();
    pushBack(task->m_scnRoot, task->m_groups[Group_Card]);
    task->m_joinStatus = task->getSelectedFriend().m_status;
}

int muWifiFriendListTask::mainJoinGameConfirm(muWifiFriendListTask* task) {
    task->dispCard();
    if (task->m_joinStatus != task->getSelectedFriend().m_status) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return Step_JoinGameClosed;
    }
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        task->m_unk2ABC = wnd->unk124;
        wnd->exit();
        task->m_wnd = NULL;
        if (!selected) {
            task->m_scnRoot->Remove(task->m_groups[Group_Card]);
            return Step_FriendMenu;
        }
        StatusInfo info = task->getStatusInfo(task->m_joinStatus);
        if (info.m_gameKind == 4 || info.m_gameKind == 5) {
            if (!task->m_isOffline) {
                muWifiInterfaceTask* wifi = getWifiIf();
                u8 no = task->getSelectedFriend().m_no;
                if (info.m_gameKind == 4) {
                    wifi->connectMatchingDaiRantou(no);
                } else {
                    wifi->connectMatchingHomerun(no);
                }
            }
            int result = 6;
            if (info.m_gameKind == 4) {
                result = 5;
            }
            task->m_result = result;
            return Step_End;
        }
        return Step_JoinGameMatching;
    }
    return task->m_step;
}

void muWifiFriendListTask::initJoinGameClosed(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), 0x1A, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainJoinGameClosed(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        task->m_scnRoot->Remove(task->m_groups[Group_Card]);
        return Step_FriendMenu;
    }
    return task->m_step;
}

void muWifiFriendListTask::initJoinGameMatching(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(2, task->m_msg->getBinary(), 0x18, task->m_resFile, task->m_scnRoot, 0x1F, 0x1E, 0x2A, 0x2B, 0, 0, 0xF0);
    task->m_wnd->setDoneButtonLabel(task->m_msg->getBinary(), 0x25);
    MuObject* wait = task->m_objs[Obj_Wait];
    task->m_groups[Group_Card]->PushBack(wait->m_sceneModel, "pos01");
    wait->setFrame(0.0f);
    wait->m_modelAnim->setUpdateRate(1.0f);
    if (!task->m_isOffline) {
        muWifiInterfaceTask* wifi = getWifiIf();
        u8 no = task->getSelectedFriend().m_no;
        StatusInfo info = task->getStatusInfo(task->m_joinStatus);
        switch (info.m_gameKind) {
        case 0:
        case 4:
            wifi->connectMatchingDaiRantou(no);
            break;
        case 1:
            wifi->connectMatchingBattle100(no);
            break;
        case 2:
        case 5:
            wifi->connectMatchingHomerun(no);
            break;
        case 3:
            wifi->connectMatchingBossBattle(no);
            break;
        }
    }
    task->m_unk24F4 = 0;
}

int muWifiFriendListTask::mainJoinGameMatching(muWifiFriendListTask* task) {
    // 1 joined, 2 refused, 3 failed, 4 given up by the player, 5 the friend has closed the game
    int result = 0;
    task->dispCard();
    if (!task->m_isOffline) {
        int errorIndex;
        int errorCode;
        switch (fn_800CCA9C(g_muWifiInterfaceTask, &errorIndex, &errorCode)) {
        case 1:
            result = 0;
            break;
        case 2:
            result = 1;
            break;
        case 6:
            result = 2;
            break;
        case 7:
            result = 3;
            break;
        default:
            result = 0;
            break;
        }
    }
    if (result == 0) {
        u8 index = task->getSelectedFriendNo();
        muWifiInterfaceTask* wifi = getWifiIf();
        u8 aid = fn_14_6538();
        if (aid == 0xFF) {
            aid = 4;
        }
        if (aid == 4) {
            int status = task->m_friends[index].m_status;
            if (task->m_joinStatus != status) {
                netReport("Friend state changed!! %d -> %d\n", task->m_joinStatus, status);
                if (!task->m_isOffline) {
                    fn_800CCEC4(wifi, 0);
                }
                result = 5;
            }
        }
    }
    if (result == 0 && task->m_wnd->m_step == 3) {
        if (!task->m_isOffline) {
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
        }
        result = 4;
    }
    if (result == 2 || result == 3 || result == 4 || result == 5) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        task->m_groups[Group_Card]->Remove(task->m_objs[Obj_Wait]->m_sceneModel);
        task->m_scnRoot->Remove(task->m_groups[Group_Card]);
        switch (result) {
        case 2:
            task->m_msgId = 0x1B;
            task->m_isErrorMsg = true;
            break;
        case 4:
            task->m_isErrorMsg = false;
            task->m_msgId = 0x19;
            break;
        case 3:
            task->m_msgId = 0x1C;
            task->m_isErrorMsg = true;
            break;
        case 5:
            task->m_isErrorMsg = false;
            task->m_msgId = 0x1A;
            break;
        }
        return Step_JoinGameError;
    }
    if (result == 1) {
        return Step_WaitJoinGamePermitted;
    }
    return task->m_step;
}

u8 fn_14_6538() {
    return lbl_8059E742;
}

// A report of the Wi-Fi code that the release does not print.
void netReport(const char* format, ...) { }

void muWifiFriendListTask::initWaitJoinGamePermitted(muWifiFriendListTask* task) {
    task->m_unk24F4 = 0;
}

int muWifiFriendListTask::mainWaitJoinGamePermitted(muWifiFriendListTask* task) {
    int result;
    if (!task->m_isOffline) {
        switch (g_muWifiInterfaceTask->isPermittedEntry(0)) {
        case 0:
            result = 0;
            break;
        case 1:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        }
    }
    if (task->m_wnd->m_step == 3) {
        if (!task->m_isOffline) {
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
        }
        result = 4;
    }
    if (result == 1) {
        // what the menu does with a game of each kind (StatusInfo::m_gameKind)
        static const u8 results[] = {1, 2, 3, 4, 5, 6, 0};
        StatusInfo info = task->getStatusInfo(task->m_joinStatus);
        task->m_result = results[info.m_gameKind];
        return Step_End;
    }
    if (result == 2 || result == 4) {
        task->m_wnd->deleteWnd();
        task->m_wnd->exit();
        task->m_wnd = NULL;
        task->m_groups[Group_Card]->Remove(task->m_objs[Obj_Wait]->m_sceneModel);
        task->m_scnRoot->Remove(task->m_groups[Group_Card]);
        if (result == 2) {
            task->m_msgId = 0x1B;
            task->m_isErrorMsg = true;
        } else {
            task->m_isErrorMsg = false;
            task->m_msgId = 0x19;
        }
        return Step_JoinGameError;
    }
    return task->m_step;
}

void muWifiFriendListTask::initJoinGameError(muWifiFriendListTask* task) {
    void* msgData;
    if (task->m_isErrorMsg) {
        msgData = task->m_errorMsgData;
    } else {
        msgData = task->m_msg->getBinary();
    }
    fn_800CCEC4(g_muWifiInterfaceTask, 0x64);
    task->m_wnd = fn_800BEEB8(0, msgData, task->m_msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainJoinGameError(muWifiFriendListTask* task) {
    int isEnded;
    task->dispCard();
    if (!task->m_isOffline) {
        isEnded = g_muWifiInterfaceTask->isEndMatchingEnd();
    }
    if (isEnded && task->m_wnd->m_step == 3) {
        task->m_scnRoot->Remove(task->m_groups[Group_Card]);
        task->m_wnd->exit();
        task->m_wnd = NULL;
        return Step_FriendMenu;
    }
    return task->m_step;
}

// Asks twice before a friend is deleted.
void muWifiFriendListTask::initDeleteFriendConfirm(muWifiFriendListTask* task) {
    int msgId;
    if (task->m_step == Step_DeleteFriendConfirm) {
        msgId = 0x1B;
        task->dispCard();
        pushBack(task->m_parent, task->m_groups[Group_Card]);
    } else {
        msgId = 0x1C;
    }
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainDeleteFriendConfirm(muWifiFriendListTask* task) {
    task->dispCard();
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        task->m_wnd = NULL;
        if (!selected) {
            playSE(6);
            task->m_parent->Remove(task->m_groups[Group_Card]);
            return Step_FriendMenu;
        }
        if (task->m_step == Step_DeleteFriendConfirm) {
            return Step_DeleteFriendConfirm2;
        }
        task->m_parent->Remove(task->m_groups[Group_Card]);
        task->deleteFriend(task->getSelectedFriendNo());
        task->dispNumFriend();
        int lastTop = task->m_numFriends - NumVisibleFriends;
        if (lastTop >= 0 && lastTop < task->m_scrollTop) {
            task->m_scrollTop = lastTop;
        } else {
            task->redrawFriendList();
        }
        if (task->m_scrollTop + task->m_friendListCursor >= task->m_numFriends) {
            int cursor = task->m_numFriends - task->m_scrollTop - 1;
            task->setFriendListCursorPos(cursor);
            task->m_objs[Obj_FriendMenuPanel]->setFrameVisible((float)cursor);
        }
        return Step_DeleteFriendDone;
    }
    return task->m_step;
}

void muWifiFriendListTask::initDeleteFriendDone(muWifiFriendListTask* task) {
    task->m_wnd = fn_800BEEB8(0, task->m_msg->getBinary(), 0x1D, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainDeleteFriendDone(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        wnd->exit();
        task->m_wnd = NULL;
        return Step_FromFriendMenu;
    }
    return task->m_step;
}

// Asks before a game is opened that the friends can join.
void muWifiFriendListTask::initCreateGame(muWifiFriendListTask* task) {
    int msgId;
    switch (task->m_mode) {
    case Mode_FriendList:
        break;
    case Mode_Melee:
        msgId = 0x21;
        break;
    case Mode_Battle100:
        msgId = 0x22;
        break;
    case Mode_Homerun:
        msgId = 0x23;
        break;
    case Mode_BossBattle:
        msgId = 0x24;
        break;
    }
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), msgId, task->m_resFile, task->m_scnRoot, 0x1F, 0, 0x2A, 0x2B, 0, 0, 0xF0);
}

int muWifiFriendListTask::mainCreateGame(muWifiFriendListTask* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd != NULL) {
        if (wnd->m_step == 3) {
            u8 selected = wnd->m_selected;
            task->m_unk2ABC = wnd->unk124;
            wnd->exit();
            task->m_wnd = NULL;
            if (!selected) {
                playSE(6);
                return Step_TopMenu;
            }
        }
        return task->m_step;
    }
    if (!task->m_isOffline) {
        muWifiInterfaceTask* wifi = getWifiIf();
        switch (task->m_mode) {
        case Mode_FriendList:
            break;
        case Mode_Melee:
            wifi->startMatchingDaiRantou(4);
            break;
        case Mode_Battle100:
            wifi->startMatchingBattle100(2);
            break;
        case Mode_Homerun:
            wifi->startMatchingHomerun(2);
            break;
        case Mode_BossBattle:
            wifi->startMatchingBossBattle(2);
            break;
        }
    }
    int result;
    switch (task->m_mode) {
    case Mode_FriendList:
        break;
    case Mode_Melee:
        result = 1;
        break;
    case Mode_Battle100:
        result = 2;
        break;
    case Mode_Homerun:
        result = 3;
        break;
    case Mode_BossBattle:
        result = 4;
        break;
    }
    task->m_result = result;
    return Step_End;
}

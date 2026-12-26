#define MU_ADV_SEAL_IMPL
#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_status.h>
#include <mt/mt_vector.h>
#include <mu/adv/mu_adv_seal_win_notice.h>
#include <mu/adv/mu_seal_figure_status.h>
#include <mu/menu.h>
#include <mu/mu_msg.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <snd/snd_system.h>
#include <mu/adv/mu_adv_seal.h>
#include <mu/adv/mu_adv_seal_tex_mgr.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// ecMgr::getMdl / getMdlAnim (main, unnamed): the scene model and the animation of an effect model
extern "C" nw4r::g3d::ScnMdlSimple* fn_800607C8(ecMgr* mgr, u32 handle);
extern "C" gfModelAnimation* fn_80060858(ecMgr* mgr, u32 handle);
// ecMgr (main, unnamed): replace a material texture of an effect model with a loaded one / one read from an archive
extern "C" void fn_80060A18(ecMgr* mgr, u32 handle, const char* matName, int unk, void** tex, int unk2);
// muMenu: the symbols take three integers, the menu gives one.
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int kind);
extern "C" bool isCharUsable__6muMenuFiii(int kind);
extern "C" void fn_8006097C(ecMgr* mgr, u32 handle, const char* matName, const char* texName, void** arc, int unk);

namespace {

extern "C" void fn_27_2CEF48(muAdvSealWinMount* mount, int cur, int unk, bool flag);

inline void setScnObjHidden(nw4r::g3d::ScnMdlSimple* obj, u32 hidden) {
    obj->SetScnObjOption(1, hidden);
    obj->SetScnObjOption(6, hidden);
    obj->SetScnObjOption(7, hidden);
}

inline void setMuObjHidden(MuObject* muObj, u32 hidden) {
    nw4r::g3d::ScnMdlSimple* obj = muObj->m_scnMdl;
    if (obj != NULL) {
        setScnObjHidden(obj, hidden);
    }
}

} // namespace

void muAdvSealTask::getResourcePackData(const char** ppath, u32* psize) {
    *ppath = "/menu2/sc_adv_seal.pac";
    *psize = 0x344000;
}

namespace {

// The buttons of the menu actions for the current controller (written by set_pad_type).
u32 s_padButtons[4] = { 0x400, 0x10, 0x40, 0x20 };

} // namespace

static u8 s_isPadSideways;

void muAdvSealTask::set_pad_type(const gfPadStatus* pad) {
    u32* buttons = s_padButtons;
    if (pad->m_error != 0) {
        return;
    }
    s_isPadSideways = false;
    buttons[0] = 0x400;
    buttons[1] = 0x10;
    buttons[2] = 0x40;
    buttons[3] = 0x20;
    switch (pad->m_controllerType) {
    case 2:
        buttons[0] = 0x200000;
        buttons[1] = 0x40;
        buttons[2] = 0x200000;
        buttons[3] = 0x80000;
        break;
    case 3:
        buttons[0] = 0x80000;
        buttons[2] = 0x10000;
        buttons[3] = 0x20000;
        if (m_padKind != 1) {
            s_isPadSideways = true;
        }
        break;
    }
}

namespace {

// HYPOTHESIS: the part of a sticker record that selects its frame colour.
struct SealFrameInfo {
    char _0[0x38];
    s8 m_noFrame;   // 0x38
    char _39[3];
    int m_rank;     // 0x3C
};

} // namespace

extern "C" void fn_27_2CAAA4(muAdvSealTask* task, const SealFrameInfo* info) {
    if (info->m_noFrame != 0) {
        return;
    }
    ecMgr* ec = g_ecMgr;
    u32 frame = 4;
    switch (info->m_rank) {
    case 0:
        frame = 0;
        break;
    case 3:
        frame = 1;
        break;
    case 2:
        frame = 2;
        break;
    case 1:
        frame = 3;
        break;
    }
    ec->setMdlFrame(task->m_winList.m_effect3CD4, frame, 2);
    ec->setMdlTexpat(task->m_winMount.m_effect16940, frame);
    ec->setMdlTexpat(task->m_winMount.m_effect16944, frame);
    ec->setMdlTexpat(task->m_effect1AFE8, frame);
    ec->setMdlTexpat(task->m_winMount.m_effect16948, frame);
    ec->setMdlTexpat(task->m_effect1AF9C, frame);
}

void muAdvSealWinList::list_sort(int kind, int order) {
    switch (kind) {
    case 0:
        m_sortKind = 6;
        break;
    case 1:
        m_sortKind = 1;
        break;
    case 2:
        m_sortKind = 0;
        break;
    case 3:
        m_sortKind = 5;
        break;
    }
    switch (order) {
    case 0:
        m_sortOrder = 4;
        break;
    case 1:
        m_sortOrder = 0;
        break;
    case 2:
        m_sortOrder = 1;
        break;
    case 3:
        m_sortOrder = 2;
        break;
    case 4:
        m_sortOrder = 3;
        break;
    }
    list_sort_kind(m_sortKind, m_sortOrder);
}

bool muAdvSealWinList::add_seal_num(u32 id, int num) {
    if (num != 0) {
        int i;
        for (i = 0; i < m_numItems; i++) {
            if (id == *m_items[i].m_data) {
                break;
            }
        }
        if (i < m_numItems) {
            int count = num + m_items[i].m_count;
            if (count >= 0) {
                m_items[i].m_count = count;
                m_flags |= 0xC;
                return true;
            }
        }
    }
    return false;
}

muAdvSealTexMgr::muAdvSealTexMgr() {
    for (int i = 0; i < 65; i++) {
        m_entries[i].m_index = i;
        m_entries[i].m_refCount = 0;
        m_entries[i].m_key = NULL;
        m_entries[i].m_prev = &m_entries[i] - 1;
        m_entries[i].m_next = &m_entries[i] + 1;
        m_entries[i].m_tex = NULL;
    }
    m_entries[0].m_prev = NULL;
    m_entries[64].m_next = NULL;
    m_head = &m_entries[0];
    m_tail = &m_entries[64];
    m_loading = NULL;
}

bool muAdvSealTexMgr::update(bool cancel) {
    if (!cancel && m_fileHandle.m_request == NULL && m_loading == NULL) {
        int i = 0;
        Entry* entry = m_entries;
        for (; i < 65; i++, entry++) {
            if (entry->m_key != NULL && entry->m_refCount != 0 && entry->m_tex == NULL) {
                m_loading = entry;
                break;
            }
        }
        if (m_loading == NULL) {
            entry = m_entries;
            for (int i = 0; i < 65; i++, entry++) {
                if (entry->m_key != NULL && entry->m_tex == NULL) {
                    m_loading = entry;
                    break;
                }
            }
        }
        if (m_loading != NULL) {
            char path[0x80];
            sprintf(path, "/toy/seal/%s", m_loading->m_key->m_name);
            m_fileHandle.readRequest(path, static_cast<Heaps::HeapType>(0x2B), 0, 0);
        }
    }
    if (m_fileHandle.m_request != NULL) {
        if (m_fileHandle.isReady()) {
            if (m_loading == NULL || cancel) {
                gfHeapManager::free(m_fileHandle.getBuffer());
            } else {
                m_loading->m_tex = m_fileHandle.getBuffer();
                nw4r::g3d::ResFile::Init(reinterpret_cast<nw4r::g3d::ResFile*>(&m_loading->m_tex));
                m_loading = NULL;
            }
            m_fileHandle.release();
        } else {
            return false;
        }
    }
    return true;
}

int muAdvSealTexMgr::regist(const Key* key) {
    if (key != NULL) {
        u32 i;
        Entry* entry = m_entries;
        for (i = 0; i < 65; i++, entry++) {
            if (entry->m_key != NULL && entry->m_key->m_id == key->m_id) {
                break;
            }
        }
        if (i < 65) {
            if (entry->m_refCount == 0) {
                if (entry->m_prev == NULL) {
                    m_head = entry->m_next;
                } else {
                    entry->m_prev->m_next = entry->m_next;
                }
                if (entry->m_next == NULL) {
                    m_tail = entry->m_prev;
                } else {
                    entry->m_next->m_prev = entry->m_prev;
                }
            }
            entry->m_refCount++;
            return i;
        }
        Entry* free = m_head;
        if (free != NULL) {
            m_head = free->m_next;
            if (m_head == NULL) {
                m_tail = NULL;
            } else {
                m_head->m_prev = NULL;
            }
            if (m_loading != NULL && m_loading == free) {
                m_loading = NULL;
            }
            if (free->m_tex != NULL) {
                gfHeapManager::free(free->m_tex);
                free->m_tex = NULL;
            }
            free->m_refCount = 1;
            free->m_key = key;
            return free->m_index;
        }
    }
    return -1;
}

void muAdvSealTexMgr::un_regist(int* handle) {
    if (*handle < 0) {
        return;
    }
    Entry* entry = &m_entries[*handle];
    if (entry->m_refCount == 0) {
        for (Entry* e = m_head; e != NULL; e = e->m_next) { }
    }
    entry->m_refCount--;
    if (entry->m_refCount == 0) {
        if (m_head == NULL) {
            m_tail = entry;
            m_head = entry;
            entry->m_next = NULL;
            entry->m_prev = NULL;
        } else {
            m_tail->m_next = entry;
            entry->m_prev = m_tail;
            entry->m_next = NULL;
            m_tail = entry;
        }
        if (m_loading != NULL && m_loading == entry) {
            m_loading = NULL;
        }
    }
    *handle = -1;
}

void muSealFigureWork::calcEff() {
    clearEff();
    Entry* entry = m_entries;
    for (int i = 0; i < 64; i++, entry++) {
        if (!(m_slotFlags[i] & 0x80) && entry->m_seal != NULL) {
            applyEff(entry->m_seal);
        }
    }
}

void muAdvSealWinNotice::init(int priority, MuMsg* msg, u32 msgBase) {
    ecMgr* ec = g_ecMgr;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    m_effect = ec->setEffect(static_cast<EfID>(0x1360001), &pos);
    ec->setMdlPriority(m_effect, priority);
    ec->setMdlEnableUpdate(m_effect, false, 0x12);
    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect);
    if (obj != NULL) {
        setScnObjHidden(obj, 1);
    }
    m_msg = msg;
    m_msgBase = msgBase;
    nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(ec, m_effect);
    m_msg->attachScnMdlSimple(m_msgBase, mdl, 1, 0.0625f);
    m_msg->attachScnMdlSimple(m_msgBase + 1, mdl, 2, 0.0625f);
    m_msg->attachScnMdlSimple(m_msgBase + 2, mdl, 3, 0.0625f);
    m_msg->setAlignMode(m_msgBase, static_cast<MuMsg::AlignMode>(0));
    m_msg->setAlignMode(m_msgBase + 1, static_cast<MuMsg::AlignMode>(0));
    m_msg->setAlignMode(m_msgBase + 2, static_cast<MuMsg::AlignMode>(0));
    m_msg->attachScnMdlSimple(m_msgBase + 3, mdl, 0, 0.0625f);
    m_msg->setAlignMode(m_msgBase + 3, static_cast<MuMsg::AlignMode>(0));
    m_state = 0;
    m_select = 0;
    m_timer = 0;
    m_cancelMask = 0x100;
}

void muAdvSealWinNotice::start(int line0, int line1, int line2, int select, u32 cancelMask) {
    ecMgr* ec = g_ecMgr;
    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_effect);
    if (obj != NULL) {
        setScnObjHidden(obj, 0);
    }
    ec->setMdlFrame(m_effect, line1 >= 0 ? 1.0f : 0.0f, 2);
    ec->setMdlFrame(m_effect, select == 1 ? 0.0f : 1.0f, 0x10);
    ec->setMdlAnmIdx(m_effect, 0, 1);
    m_lines[0] = line0;
    m_lines[1] = line1;
    m_lines[2] = line2;
    if (line1 >= 0) {
        m_msg->setFontColor(m_msgBase, 0, 0, 0, 0xFF);
        m_msg->printIndex(m_msgBase, m_lines[0], NULL);
        m_msg->printf(m_msgBase + 3, "");
    } else {
        m_msg->setFontColor(m_msgBase + 3, 0, 0, 0, 0xFF);
        m_msg->printIndex(m_msgBase + 3, m_lines[0], NULL);
        m_msg->printf(m_msgBase, "");
    }
    for (int i = 1; i < 3; i++) {
        m_msg->setFontColor(m_msgBase + i, 0, 0, 0, 0xFF);
        if (m_lines[i] < 0) {
            m_msg->printf(m_msgBase + i, "");
        } else {
            m_msg->printIndex(m_msgBase + i, m_lines[i], NULL);
        }
    }
    m_state = 1;
    m_select = select;
    m_timer = 0;
    m_cancelMask = cancelMask | 0x100;
    g_sndSystem->playSE(static_cast<SndID>(5), -1, 0, 0, -1);
}

void muAdvSealWinNotice::end() {
    g_ecMgr->setMdlAnmIdx(m_effect, 1, 1);
    m_state = 2;
    m_timer = 0;
}

void muAdvSealWinNotice::update() {
    ecMgr* ec = g_ecMgr;
    nw4r::g3d::ScnMdlSimple* obj;
    switch (m_state) {
    case 1:
        if (m_lines[1] >= 0) {
            int first;
            int second;
            if (m_select == 1) {
                first = 1;
                second = 2;
            } else {
                first = 2;
                second = 1;
            }
            m_msg->printIndex(first + m_msgBase, m_lines[first], NULL);
            m_msg->printIndex(second + m_msgBase, m_lines[second], NULL);
        }
        m_timer++;
        break;
    case 2:
        if (++m_timer < 60) {
            gfModelAnimation* anim = fn_80060858(ec, m_effect);
            if (anim != NULL) {
                float frame = anim->getFrame();
                if (anim->getFrame() < frame) {
                    break;
                }
            }
        }
        obj = fn_800607C8(ec, m_effect);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        m_state = 0;
        g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
        break;
    }
}

int muAdvSealWinNotice::input(u32 held, u32 trigger) {
    ecMgr* ec = g_ecMgr;
    if (m_state != 1) {
        return -3;
    }
    if (trigger & m_cancelMask) {
        end();
        if (m_lines[1] >= 0) {
            return m_select;
        }
        return -2;
    }
    if (trigger & 0x200) {
        end();
        return -2;
    }
    if (m_lines[1] >= 0) {
        if (trigger & 1) {
            if (m_select != 1) {
                m_select = 1;
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            ec->setMdlFrame(m_effect, 0.0f, 0x10);
        } else if (trigger & 2) {
            if (m_select != -1) {
                m_select = -1;
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            ec->setMdlFrame(m_effect, 1.0f, 0x10);
        }
    }
    return 0;
}

namespace {

static muAdvSealTask* s_sealTask;

} // namespace

void muAdvSealTask::set_info_anm(int idx) {
    ecMgr* ec = g_ecMgr;
    int state;
    if (idx >= 0) {
        ec->setMdlFrame(s_sealTask->m_effect1AF9C, static_cast<float>(idx), 2);
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AF9C);
        if (obj != NULL) {
            setScnObjHidden(obj, 0);
        }
        state = (idx <= 2) ? 1 : 2;
    } else {
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, s_sealTask->m_effect1AF9C);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        state = 2;
    }
    switch (state) {
    case 1:
    case 3:
        if (s_sealTask->m_infoAnmState != state) {
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, state, 1);
        }
        break;
    default:
        if (s_sealTask->m_infoAnmState == 1 || s_sealTask->m_infoAnmState == 3) {
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, state, 1);
        }
        break;
    }
    s_sealTask->m_infoAnmState = state;
}

void muAdvSealTask::end_result() {
    ecMgr* ec = g_ecMgr;
    switch (m_resultState) {
    case 3: {
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_winMount.m_effect16940);
        if (obj != NULL) {
            setScnObjHidden(obj, 0);
        }
        break;
    }
    default:
        switch (m_resultState) {
        case 2:
            m_infoAnmState = 4;
            ec->setMdlAnmIdx(s_sealTask->m_effect1AF94, 4, 1);
            ec->setMdlAnmIdx(m_effect1AFA4, 1, 1);
            m_winList.list_sort_kind(m_savedSortKind, m_savedSortOrder);
            break;
        case 1:
            ec->setMdlAnmIdx(m_effect1AFDC, 1, 1);
            break;
        }
        m_winList.unk3CC4 = 0;
        m_winList.m_flags |= 0xC;
        if (unk6A6 != 0 && !m_winMount.m_isFinish) {
            fn_27_2CEF48(&m_winMount, m_winMount.m_curIdx, 0, true);
        }
        break;
    }
    m_resultState = 0;
    m_resultTimer = 20;
}

void muAdvSealWinNoticeSeal::start(int line0, int line1, int line2, int select, u32 cancelMask) {
    muAdvSealWinNotice::start(line0, line1, line2, select, cancelMask);
    muAdvSealTask* task = s_sealTask;
    if (task->unk6A6 != 0) {
        setMuObjHidden(*task->m_modelPtr1, 1);
        for (int i = 0; i < 8; i++) {
            setMuObjHidden(task->m_modelPtr0[i], 1);
        }
    }
}

#include <nw4r/g3d/g3d_obj.h>
#include <gf/gf_task.h>
#include <gf/gf_file_io_handle.h>
#include <mt/mt_prng.h>
#include <nw4r/ut/ut_algorithm.h>
#include <mt/mt_matrix.h>
// TODO: clean up, give variables real names
namespace jj_2C3FE4 {
typedef unsigned char u8;
typedef unsigned int u32;

struct gfArchive;

struct muAdvSealTaskParam {
    u8 mode;
};

struct muAdvSealTask {
    u8 pad0[0x44];
    u8 mode;
    u8 pad45[0xF];
    u32 state;
    u8 pad58[0x1AF24 - 0x58];
    void* scene;
    u8 tail[0x1B018 - 0x1AF28];
};

struct GameData {
    u8 pad0[0x24];
    u32 value;
};

struct GameGlobal {
    u8 pad0[0x1C];
    GameData* data;
};

extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
muAdvSealTask* __ct__13muAdvSealTaskFP9gfArchive(muAdvSealTask*, gfArchive*);
void fn_800B96E8(void*, int);
void* getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(int);
void* fn_801AB6CC(void*, void*, int);
void setBGMVol__9sndSystemFbf(void*, bool, float);

extern muAdvSealTask* lbl_27_bss_7328;
extern GameGlobal* g_GameGlobal;
extern void* g_sndSystem;
extern float lbl_27_rodata_61C4;
}

extern "C" muAdvSealTask* create__13muAdvSealTaskFPC18muAdvSealTaskParamP9gfArchive(
    const muAdvSealTaskParam* param, gfArchive* archive)
{
    muAdvSealTask* task =
        (muAdvSealTask*)__nw__FUlQ25Heaps8HeapType(0x1B018, 0x2A);

    if (task)
        task = __ct__13muAdvSealTaskFP9gfArchive(task, archive);

    lbl_27_bss_7328 = task;
    task->mode = param->mode;

    if (param->mode == 1)
        fn_800B96E8((u8*)task + 0x58, 0xF0);
    else
        fn_800B96E8((u8*)task + 0x58, (u8)g_GameGlobal->data->value);

    switch (task->mode) {
    case 1:
        task->state = 0x135;
        task->scene = fn_801AB6CC(
            getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(0x2A),
            0, 6);
        break;

    default:
        setBGMVol__9sndSystemFbf(g_sndSystem, true, lbl_27_rodata_61C4);
        task->state = 0x134;
        break;
    }

    return task;
}
}

// main, unnamed: frees an effect resource / ~tySealListDataManager
extern "C" void fn_8005EB68(ecMgr* mgr, int resourceId);
extern "C" void fn_800AD87C(tySealListDataManager* manager, int isDelete);

muAdvSealTask::~muAdvSealTask() {
    if (m_padKind != 1) {
        g_sndSystem->setBGMVol(true, 1.0f);
    }
    g_ecMgr->killEffectGroup(0x04000000, 0xFF000000, true, true, 0);
    fn_8005EB68(g_ecMgr, m_effectResourceId);
    fn_8005EB68(g_ecMgr, 0x136);
    if (unk66C != 0) {
        unk66C = 0;
    }
    if (m_faceTex.ptr() != NULL) {
        m_faceTex = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    }
    if (m_unk674 != NULL) {
        m_unk674 = NULL;
    }
    if (m_unk678 != NULL) {
        m_unk678 = NULL;
    }
    if (m_unk67C != NULL) {
        m_unk67C = NULL;
    }
    u32 i;
    gfSceneRoot* root = g_gfSceneRoot;
    for (i = 0; i < 11; i++) {
        if (m_models[i] != NULL) {
            root->remove(m_models[i]->m_scnMdl);
            if (m_models[i] != NULL) {
                delete m_models[i];
                m_models[i] = NULL;
            }
        }
    }
    m_objProcess->exit();
    m_objProcess = NULL;
    m_group->Destroy();
    m_group = NULL;
    if (unk668 != 0) {
        g_gfSceneRoot->removeInfoCamResAnm();
    }
    if (m_nameMsg != NULL) {
        delete m_nameMsg;
        m_nameMsg = NULL;
    }
    if (m_effMsg != NULL) {
        delete m_effMsg;
        m_effMsg = NULL;
    }
    if (m_countMsg != NULL) {
        delete m_countMsg;
        m_countMsg = NULL;
    }
    if (m_helpMsg != NULL) {
        delete m_helpMsg;
        m_helpMsg = NULL;
    }
    if (unk1AF18 != NULL) {
        unk1AF18->exit();
    }
    if (unk1AF24 != NULL) {
        unk1AF24->Destroy();
    }
    if (m_sealList != NULL) {
        fn_800AD87C(m_sealList, 1);
        m_sealList = NULL;
    }
}

// TODO: clean up, give variables real names
namespace jj_2C4750 {
struct muMenu {
    char pad0[0x44];
    u8 unk44;
    u8 unk45;
    char pad46[6];
    void* unk4C;
    void* unk50;
    s32 unk54;
    char pad58[0x610];
    void* unk668;
    void* unk66C;
    void* unk670;
    void* unk674;
    void* unk678;
    void* unk67C;
    char pad680[4];
    void* unk684;
    void* unk688;
    char pad68C[4];
    void* unk690;
    void* unk694;
    void* unk698;
    void* unk69C;
    void* unk6A0;
    char pad6A4[0x1A878];
    void* unk1AF1C;
    void* unk1AF20;
    char pad1AF24[0xF0];
    void* unk1B014;
};

extern "C" {
void loadMenuSound__6muMenuFv(void);
int isLoadFinishMenuSound__6muMenuFv(void);
void* isLoadFinish__21tySealListDataManagerFv(void*);
void* getData__9gfArchiveFi11ARCNodeTypeiPiUs(void*, s32, s32, s32, s32*, u16);
void* getData__9gfArchiveFi11ARCNodeTypeiUs(void*, s32, s32, s32, u16);
void registResource__5ecMgrFPcPvii(void*, void*, void*, s32, s32);
void* fn_800B03F0(void*, s32);
void* getGlobalRecordMenuDatap__10GameGlobalFv(void*);
void setMsgData__5MuMsgFPv(void*, void*);
extern void* g_GameGlobal;
extern void* g_ecMgr;
extern char lbl_27_data_7B298[];
}

extern "C" s32 fn_27_2C4750(muMenu* arg0) {
    char* base = lbl_27_data_7B298;
    s32 sp8;
    s32 var_r6;
    void* var_r29;
    void* temp;
    void* temp_r3;

    while (arg0->unk45 != 0) {
        switch (arg0->unk45) {
        case 1:
            temp = isLoadFinish__21tySealListDataManagerFv(arg0->unk6A0);
            if (temp != NULL) {
                if (arg0->unk44 == 1) {
                    loadMenuSound__6muMenuFv();
                    arg0->unk45 += 1;
                } else {
                    arg0->unk45 += 2;
                }
            } else {
                return 0;
            }
            break;
        case 2:
            if (isLoadFinishMenuSound__6muMenuFv() != 0) {
                arg0->unk45 += 1;
            } else {
                return 0;
            }
            break;
        case 3:
            temp = getData__9gfArchiveFi11ARCNodeTypeiPiUs(arg0->unk1B014, 0, 1, 0x28, &sp8, 0xFFFE);
            arg0->unk50 = temp;
            registResource__5ecMgrFPcPvii(g_ecMgr, base + 0xB8, temp, sp8, 0x2B);
            if (arg0->unk54 == 0x134) {
                var_r29 = base + 0xC8;
                var_r6 = 0x14;
            } else {
                var_r6 = 0x46;
                var_r29 = base + 0xD0;
            }
            temp = getData__9gfArchiveFi11ARCNodeTypeiPiUs(arg0->unk1B014, 0, 1, var_r6, &sp8, 0xFFFE);
            arg0->unk4C = temp;
            registResource__5ecMgrFPcPvii(g_ecMgr, var_r29, temp, sp8, 0x2B);
            arg0->unk668 = fn_800B03F0(arg0->unk1B014, -((!((((u8*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal))[0x28] >> 7) & 1)) & 1) + 0xB);
            arg0->unk66C = fn_800B03F0(arg0->unk1B014, 0x3C);
            arg0->unk670 = fn_800B03F0(arg0->unk1B014, 0x1E);
            arg0->unk674 = fn_800B03F0(arg0->unk1B014, 0x32);
            arg0->unk678 = fn_800B03F0(arg0->unk1B014, 0x64);
            arg0->unk67C = fn_800B03F0(arg0->unk1B014, 0x8C);
            arg0->unk1AF1C = fn_800B03F0(arg0->unk1B014, 0x82);
            arg0->unk1AF20 = getData__9gfArchiveFi11ARCNodeTypeiUs(arg0->unk1B014, 0, 1, 0x5A, 0xFFFE);
            temp_r3 = getData__9gfArchiveFi11ARCNodeTypeiUs(arg0->unk1B014, 0, 1, 0x78, 0xFFFE);
            arg0->unk694 = temp_r3;
            setMsgData__5MuMsgFPv(arg0->unk684, temp_r3);
            temp_r3 = getData__9gfArchiveFi11ARCNodeTypeiUs(arg0->unk1B014, 0, 1, 0x6E, 0xFFFE);
            arg0->unk698 = temp_r3;
            setMsgData__5MuMsgFPv(arg0->unk688, temp_r3);
            temp_r3 = getData__9gfArchiveFi11ARCNodeTypeiUs(arg0->unk1B014, 0, 1, 0x50, 0xFFFE);
            arg0->unk69C = temp_r3;
            setMsgData__5MuMsgFPv(arg0->unk690, temp_r3);
            arg0->unk45 += 1;
            /* fallthrough */
        default:
            arg0->unk45 = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_2CA964 {
extern const float lbl_27_rodata_6078[];

extern "C" void fn_27_2CA964(void* arg0, float* arg1, float* arg2, int arg3) {
    unsigned char* p = (unsigned char*)arg0;
    const float* data = lbl_27_rodata_6078;
    switch (arg3) {
    case 1:
        if (p[0x44] == 0) {
            *arg1 = data[0x1E0 / 4];
            *arg2 = data[0x1E4 / 4];
            return;
        }
        *arg1 = data[0x1E8 / 4];
        *arg2 = data[0x1E4 / 4];
        return;
    case 0:
        *arg1 = data[0x1EC / 4];
        *arg2 = data[0x1F0 / 4];
        return;
    default:
        *arg1 = data[0x1F4 / 4];
        *arg2 = data[0x1F8 / 4];
        if (*(int*)(p + 0x43A4) == 0) {
            float value = *(float*)(p + 0x4328);
            *arg2 = data[0x1F8 / 4] - (data[0x1FC / 4] * value);
        }
        return;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_2CBB7C {
struct S {
    char pad0[0xc];
    s32 divisor;
    s32 unk3c6c;
    char pad1[0x20];
    s32 rem;
    s32 quot;
};

struct Obj {
    char pad0[0x10];
    s32 unk3c18;
    char pad1[0x3c3c - 0x3c1c];
    s32 unk3c3c;
    s32 unk3c40;
    char pad2[0x54 - 0x3c];
};

struct Self {
    char pad0[0x3c08];
    Obj obj;
    S s;
    char pad1[0x3cb0 - 0x3c98];
    s32 unk3cb0;
    s32 unk3cb4;
    char pad2[0x3cc0 - 0x3cb8];
    s32 unk3cc0;
    s32 unk3cc4;
    char pad3[0x3ccc - 0x3cc8];
    s32 unk3ccc;
    s32 unk3cd0;
};

extern "C" {
void init__13muAdvSealListFiiib(void*, int, int, int, int);
void fn_27_2C9714(int, int);
void flush__13muAdvSealListFv(void*);
void setCurIdx__13muAdvSealListFi(S*, int);
void setBarMode__13muAdvSealListFbb(void*, int, int);
}
extern void* lbl_27_bss_7328;

extern "C" void fn_27_2CBB7C(Self* self, int arg1) {
    self->unk3ccc = arg1;
    self->unk3cc4 = 0;
    self->unk3cc0 = 0;
    flush__13muAdvSealListFv(&self->obj);
    setBarMode__13muAdvSealListFbb(&self->obj, 0, 0);
    switch (arg1) {
    case 0: {
        int idx = self->obj.unk3c3c * self->obj.unk3c18 + self->obj.unk3c40;
        char* task = (char*)lbl_27_bss_7328;
        if (idx < *(int*)(task + 0x42dc)) {
            char* record = *(char**)(task + 0x2edc + idx * 4);
            fn_27_2C9714(*(int*)record, *(short*)(record + 4));
        } else {
            fn_27_2C9714(0, -1);
        }
        break;
    }
    case 1: {
        init__13muAdvSealListFiiib(&self->s, 3, 3, 1, 1);
        switch (self->unk3cb0) {
        case 1:
            setCurIdx__13muAdvSealListFi(&self->s, 1);
            break;
        case 0:
            setCurIdx__13muAdvSealListFi(&self->s, 2);
            break;
        case 5:
            setCurIdx__13muAdvSealListFi(&self->s, 3);
            break;
        default:
            setCurIdx__13muAdvSealListFi(&self->s, 0);
            break;
        }
        flush__13muAdvSealListFv(&self->s);
        int idx = self->s.quot + self->s.rem * self->s.unk3c6c;
        if (idx == 3) {
            fn_27_2C9714(0, 0x21);
        } else {
            fn_27_2C9714(0, idx + 0x18);
        }
        break;
    }
    case 2: {
        char* task = (char*)lbl_27_bss_7328;
        if (*(unsigned char*)(task + 0x44) == 0) {
            init__13muAdvSealListFiiib(&self->s, 4, 4, 1, 1);
            switch (self->unk3cb4) {
            case 0:
                setCurIdx__13muAdvSealListFi(&self->s, 1);
                break;
            case 1:
                setCurIdx__13muAdvSealListFi(&self->s, 2);
                break;
            case 2:
                setCurIdx__13muAdvSealListFi(&self->s, 3);
                break;
            case 3:
                setCurIdx__13muAdvSealListFi(&self->s, 4);
                break;
            default:
                setCurIdx__13muAdvSealListFi(&self->s, 0);
                break;
            }
            flush__13muAdvSealListFv(&self->s);
            fn_27_2C9714(0, self->s.quot + self->s.rem * self->s.unk3c6c + 0x1D);
        } else {
            init__13muAdvSealListFiiib(&self->s, 0xA, 0xA, 2, 1);
            setCurIdx__13muAdvSealListFi(&self->s, self->unk3cd0);
            flush__13muAdvSealListFv(&self->s);
            fn_27_2C9714(0, 0x23);
        }
        break;
    }
    case 3:
        fn_27_2C9714(0, 0x22);
        break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_2CBEF0 {

extern "C" {
void fn_800ADD1C(void*, int, int);
void clearNarrow__21tySealListDataManagerFv(void*);
void fn_800AE200(void*, int, int);
int isPutChara__21tySealListDataManagerFiUl(void*, int, int);
void init__13muAdvSealListFiiib(void*, int, int, int, int);
void fn_27_2C9714(int, short);
void fn_27_2CBB7C(void*, int);
extern muAdvSealTask* lbl_27_bss_7328;
}

extern "C" void list_sort_kind__16muAdvSealWinListFii(u32* arg0, int arg1, int arg2) {
    char* writePtr;
    char* task;
    int bound;
    int i;
    int stored;
    int headMinusOne;
    unsigned int* scanPtr;
    char* self;
    int offset;
    int* target;
    int index;
    char* manager;
    int value;
    int entryCount;
    int scanCount;
    int k;
    char* record;

    self = (char*)arg0;
    task = (char*)lbl_27_bss_7328;

    *(int*)(self + 0x3cb4) = arg2;
    *(int*)(self + 0x3cb0) = arg1;
    fn_800ADD1C(*(void**)(task + 0x6a0), arg1, 0);

    if (*(int*)(self + 0x3cb4) == 4) {
        clearNarrow__21tySealListDataManagerFv(*(void**)(task + 0x6a0));
    } else {
        fn_800AE200(*(void**)(task + 0x6a0), *(int*)(self + 0x3cb4), 0);
    }

    stored = 0;
    headMinusOne = -1;
    if (*(unsigned char*)(task + 0x44) == 0) {
        entryCount = *(int*)(task + 0x448c);
        if (entryCount >= 0) {
            headMinusOne = *(int*)(task + entryCount * 0x70c + 0x4b9c) - 1;
        }
    }

    if (*(int*)(self + 0x3cb4) == 4) {
        bound = *(int*)(*(int*)(task + 0x6a0) + 0x2ef8);
    } else {
        bound = *(int*)(*(int*)(task + 0x6a0) + 0xc);
    }

    writePtr = self;
    i = 0;
    offset = 0;

    while (i < bound) {
        scanPtr = (unsigned int*)self;
        if (*(int*)(self + 0x3cb4) == 4) {
            index = i;
        } else {
            index = *(int*)((char*)*(void**)(task + 0x6a0) + 0x1784 + offset);
        }

        manager = *(char**)(task + 0x6a0);
        value = *(int*)(manager + index * 4 + 0x7e4);
        target = (int*)(*(int*)manager + value * 0x64);

        if (headMinusOne < 0 || isPutChara__21tySealListDataManagerFiUl(manager, headMinusOne, *target) != 0) {
            scanCount = *(int*)(self + 0x2800);
            k = 0;
            while (k < scanCount) {
                if (*scanPtr == (unsigned int)target) {
                    break;
                }
                ++k;
                scanPtr += 2;
            }

            if (k < scanCount) {
                *(int*)(writePtr + 0x2804) = (int)scanPtr;
                writePtr += 4;
                ++stored;
            }
        }

        ++i;
        offset += 4;
    }

    *(int*)(self + 0x3c04) = stored;
    init__13muAdvSealListFiiib(self + 0x3c08, stored, 9, 1, 1);

    if (*(int*)(self + 0x3ccc) == 0) {
        value = *(int*)(self + 0x3c40) +
                *(int*)(self + 0x3c3c) * *(int*)(self + 0x3c18);
        if (value < *(int*)((char*)lbl_27_bss_7328 + 0x42dc)) {
            record = *(char**)((char*)lbl_27_bss_7328 + value * 4 + 0x2edc);
            fn_27_2C9714(*(int*)record, *(short*)(record + 4));
        } else {
            fn_27_2C9714(0, -1);
        }
    }

    if (*(int*)(self + 0x3ccc) == 0) {
        fn_27_2CBB7C(self, 0);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_2D0C84 {
extern "C" {
extern const float lbl_27_rodata_62C4;
extern const float lbl_27_rodata_62C8;
}
struct Record { char pad0[0x18]; int count; char pad1[0x6C4]; signed char indices[44]; };
struct Object { char pad0[0x10]; int current; char pad1[0x168E4]; signed char values[64]; int count; bool ready; };
extern "C" void fn_27_2D0C84(Object* self) {
    self->count = 0;
    for (int i = 0; i < 64;) {
        self->values[i++] = 0;
    }
    for (int j = 0; j < ((Record*)self)[self->current].count; j++) {
        if (((Record*)self)[self->current].indices[j] >= 0) {
            self->values[((Record*)self)[self->current].indices[j]] =
                (signed char)(lbl_27_rodata_62C4 - ((float)j + lbl_27_rodata_62C8 * randf()));
            self->count++;
        }
    }
    self->ready = true;
}
}

// TODO: clean up, give variables real names
namespace jj_2D5104 {


struct Point {
    float x, y;
};
struct Obj {
    char pad[0x52];
    short h;
};
struct Entry {
    Point pos;
    Obj* obj;
};
struct Mgr {
    int unk0;
    Entry entries[64];
    char pad[0x648 - 0x304];
    s8 orderX[64];
    s8 orderY[64];
};

extern "C" {
extern const float lbl_27_rodata_61E0;
extern const float lbl_27_rodata_626C;

void fn_27_2D5104(Mgr* self) {
    int j;
    int pos;
    int pos2;
    int i;
    Entry* e = self->entries;
    int count = 0;
    for (i = 0; i < 64; i++, e++) {
        if (e->obj != 0) {
            pos = 0;
            Point coords = { e->pos.x, e->pos.y };
            coords.y += (float)e->obj->h / lbl_27_rodata_626C;

            while (pos < count) {
                Point prev = self->entries[self->orderX[pos]].pos;
                prev.y += (float)self->entries[self->orderX[pos]].obj->h / lbl_27_rodata_626C;

                if (nw4r::ut::Abs(coords.x - prev.x) < lbl_27_rodata_61E0) {
                    if (coords.y > prev.y)
                        break;
                } else if (coords.x < prev.x) {
                    break;
                }
                pos++;
            }

            for (j = count; j > pos; j--) {
                self->orderX[j] = self->orderX[j - 1];
            }
            self->orderX[pos] = i;

            pos2 = 0;
            while (pos2 < count) {
                Point prev = self->entries[self->orderY[pos2]].pos;
                prev.y += (float)self->entries[self->orderY[pos2]].obj->h / lbl_27_rodata_626C;

                if (nw4r::ut::Abs(coords.y - prev.y) < lbl_27_rodata_61E0) {
                    if (coords.x < prev.x)
                        break;
                } else if (coords.y > prev.y) {
                    break;
                }
                pos2++;
            }

            for (j = count; j > pos2; j--) {
                self->orderY[j] = self->orderY[j - 1];
            }
            count++;
            self->orderY[pos2] = i;
        }
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_2D56B4 {

extern char lbl_27_data_7B3F0[];
extern const float lbl_27_rodata_61C8;
extern const float lbl_27_rodata_61E8;
extern "C" void fn_800613B8(Matrix*, nw4r::g3d::ScnMdlSimple*, unsigned short, const Vec3f*, const Vec3f*, const Vec3f*);
extern "C" void ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(void*, int, Matrix*);

extern "C" void fn_27_2D56B4(nw4r::g3d::ScnMdlSimple* self, void* arg1) {
    Matrix matrix(true);
    Vec3f scale;
    Vec3f rotation;
    Vec3f position;
    unsigned short index = 0;
    nw4r::g3d::ResMdl model = self->m_resMdl;
    nw4r::g3d::ResNode node = model.GetResNode(lbl_27_data_7B3F0);
    if (node.IsValid()) {
        unsigned int value;
        if (node.IsValid()) value = node.ptr()->m_nodeIndex;
        else value = 0;
        index = (unsigned short)value;
    }
    position.m_x = lbl_27_rodata_61E8;
    position.m_y = lbl_27_rodata_61E8;
    position.m_z = lbl_27_rodata_61E8;
    rotation.m_x = lbl_27_rodata_61E8;
    rotation.m_y = lbl_27_rodata_61E8;
    rotation.m_z = lbl_27_rodata_61E8;
    scale.m_x = lbl_27_rodata_61C8;
    scale.m_y = lbl_27_rodata_61C8;
    scale.m_z = lbl_27_rodata_61C8;
    fn_800613B8(&matrix, self, index, &scale, &rotation, &position);
    ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(arg1, 0, &matrix);
}
}

// TODO: clean up, give variables real names
namespace jj_2D5D3C {

extern "C" {
extern muAdvSealTask* lbl_27_bss_7328;
}

struct FnObj27 {
    s32 m_0;
    s32 m_4;
    u32 m_8;
    u32 m_c;
};

class SealObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6(int, int);
};

struct SealMgr {
    char pad[0xc];
    SealObj* obj;
};

extern "C" void end__22muAdvSealWinNoticeSealFv(FnObj27* self) {
    SealObj* o;
    SealObj* o2;
    unsigned int off;

    g_ecMgr->setMdlAnmIdx(self->m_c, 1, 1);
    self->m_0 = 2;
    self->m_4 = 0;
    char* task;
    task = (char*)lbl_27_bss_7328;
    if (*(u8*)(task + 0x6a6) != 0 && *(s32*)(task + 0x4488) >= 2) {
        o = (**(SealMgr***)(task + 0x1AF10))->obj;
        if (o != NULL) {
            o->s6(1, 0);
            o->s6(6, 0);
            o->s6(7, 0);
        }
    int i;
        i = 0;
        off = 0;
        do {
            o2 = (*(SealMgr**)(*(char**)(task + 0x1AF0C) + off))->obj;
            if (o2 != NULL) {
                o2->s6(1, 0);
                o2->s6(6, 0);
                o2->s6(7, 0);
            }
            i += (1);
            off = off + (4);
        } while (i < 8);
    }
}
}


void muAdvSealWinMount::fn_27_2D09F4() {
    extern muAdvSealTask* lbl_27_bss_7328;
    u32 i;
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = lbl_27_bss_7328;
    if (!m_isFinish) {
        int priority = 0x60;
        for (i = 0; i < 64; i++) {
            if (m_peelTimer[i] == 0) {
                continue;
            }
            m_peelTimer[i]++;
            ec->setMdlPriority(m_sealEffect[i], priority);
            priority--;
            if (m_peelTimer[i] < 0x78) {
                gfModelAnimation* anim = fn_80060858(ec, m_sealEffect[i]);
                if (anim != NULL) {
                    u16 animLength = anim->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
                    if (anim->m_anmObjChrRes->GetFrame() < animLength) {
                        continue;
                    }
                }
            }
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[i]);
            if (obj != NULL) {
                setScnObjHidden(obj, 1);
            }
            task->m_texMgr.un_regist(&m_texHandle[i]);
            m_texState[i] = 0;
            m_peelTimer[i] = 0;
            m_peelCount--;
        }
    } else {
        for (i = 0; i < 64; i++) {
            if (m_peelTimer[i] == 0) {
                continue;
            }
            m_peelTimer[i]++;
            if (m_peelTimer[i] <= 0xB4) {
                if (m_peelTimer[i] == 0xB4) {
                    ec->setMdlAnmIdx(m_sealEffect[i], 4, 1);
                }
            } else {
                if (m_peelTimer[i] < 0xF0) {
                    gfModelAnimation* anim = fn_80060858(ec, m_sealEffect[i]);
                    if (anim != NULL) {
                        u16 animLength = anim->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
                        if (anim->m_anmObjChrRes->GetFrame() < animLength) {
                            continue;
                        }
                    }
                }
                m_peelTimer[i] = 0;
                m_peelCount--;
            }
        }
    }
}

// Shows the texture of the archive that is named like the texture file (without its extension) on the preview.
inline void muAdvSealWinMount::set_preview(u32 effect, const muAdvSealRecord* rec, void** arc) {
    extern char lbl_27_data_7B470[0xE];
    extern char lbl_27_data_7B480[0xE];
    char name[0x80];
    strcpy(name, rec->m_key.m_name);
    name[strlen(name) - 6] = '\0';
    fn_8006097C(g_ecMgr, effect, lbl_27_data_7B470, name, arc, 1);
    fn_8006097C(g_ecMgr, effect, lbl_27_data_7B480, name, arc, 1);
}

void muAdvSealWinMount::fn_27_2D1E44(const muAdvSealRecord* rec) {
    extern char lbl_27_data_7B470[0xE];
    extern char lbl_27_data_7B480[0xE];
    extern muAdvSealTask* lbl_27_bss_7328;
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = lbl_27_bss_7328;
    if (rec != NULL) {
        if (m_previewKey != rec) {
            m_previewKey = rec;
            task->m_texMgr.un_regist(&m_texHandle[64]);
            m_texHandle[64] = task->m_texMgr.regist(&rec->m_key);
            m_texState[64] = 1;
            // MATCH-ONLY: the original gets the manager and the task again here
            {
                ecMgr* texEc = g_ecMgr;
                muAdvSealTask* texTask = lbl_27_bss_7328;
                if (texTask->m_texMgr.isLoaded(m_texHandle[64])) {
                    fn_80060A18(texEc, m_sealEffect[64], lbl_27_data_7B470, 0, texTask->m_texMgr.getTex(m_texHandle[64]), 0);
                    fn_80060A18(texEc, m_sealEffect[64], lbl_27_data_7B480, 0, texTask->m_texMgr.getTex(m_texHandle[64]), 0);
                    m_texState[64] = 0;
                } else if (rec != NULL) {
                    set_preview(m_sealEffect[64], rec, &texTask->m_unk678);
                    m_texState[64] = 2;
                }
            }
            Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
            ec->setScl(m_sealEffect[64], &scale);
            nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[64]);
            if (obj != NULL) {
                setScnObjHidden(obj, 0);
            }
            ec->setMdlAnmIdx(m_sealEffect[64], 0, 1);
        }
    } else {
        task->m_texMgr.un_regist(&m_texHandle[64]);
        m_texState[64] = 0;
        nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, m_sealEffect[64]);
        if (obj != NULL) {
            setScnObjHidden(obj, 1);
        }
        m_previewKey = NULL;
    }
}

// TODO: clean up - placeholder names. The data of the stickers (main) and the functions of the menu.
extern "C" void fn_8004EFA8(GameGlobal* global, void* data);           // writes the adventure save data back
extern "C" void fn_800ADD1C(tySealListDataManager* list, u32 mode, int skip); // tySealListDataManager::sortData
extern "C" void fn_800AEC70(tySealListDataManager* list);
extern "C" void fn_800613B8(Matrix* out, nw4r::g3d::ScnMdlSimple* mdl, u16 node, const Vec3f* scale, const Vec3f* rot,
                            const Vec3f* trans); // the matrix of a node of an effect model
extern "C" void fn_27_2CA964(muAdvSealTask* task, float* x, float* y, int button); // the position of a button
extern "C" void fn_27_2CBB7C(muAdvSealWinList* list, int menu);
extern "C" void fn_27_2D5104(muAdvSealFigure* figure); // sorts the stickers of a figure

// The slot of the fighters in the save data (0x23: none), as in stAdventure2.
static const u8 s_charKindSlotTable[0x2C] = {
    0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14, 14, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 25, 25, 25, 25, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
};

static inline int getCharKindSlot(int kind) {
    if (kind < 0 || kind > 0x2B) {
        return 0x23;
    }
    return s_charKindSlotTable[kind];
}

static inline void setEffectHidden(ecMgr* ec, u32 effect, u32 hidden) {
    nw4r::g3d::ScnMdlSimple* obj = fn_800607C8(ec, effect);
    if (obj != NULL) {
        setScnObjHidden(obj, hidden);
    }
}

// HYPOTHESIS: the stickers of a fighter in the save data.
struct muAdvSealSave {
    u32 m_id;
    float m_x;
    float m_y;
};

// Writes the stickers of all the figures to the adventure save data and the counts of the list to the sticker data.
extern "C" void fn_27_2C9320(muAdvSealTask* task) {
    int* save = static_cast<int*>(gfHeapManager::calloc(static_cast<Heaps::HeapType>(0xC), GameGlobal::getAdventureSaveDataSize()));
    if (save != NULL) {
        g_GameGlobal->getAdventureSaveData(save);
        u8* data = reinterpret_cast<u8*>(save) + save[1];
        muAdvSealFigure* figure = task->m_winMount.m_figures;
        for (int i = 0; i < task->m_winMount.m_numFigures; i++, figure++) {
            muAdvSealSave* out = reinterpret_cast<muAdvSealSave*>(data + getCharKindSlot(figure->m_chara - 1) * 0x1E0 + 0x6F8);
            int n;
            for (n = 0; n < 40; n++, out++) {
                muSealFigureStatus::Entry* entry = figure->m_status.enumSeal(n);
                if (entry == NULL) {
                    break;
                }
                out->m_id = entry->m_seal->m_id;
                out->m_x = entry->m_pos.m_x;
                out->m_y = entry->m_pos.m_y;
            }
            for (; n < 40; n++, out++) {
                out->m_id = 0;
                out->m_x = out->m_y = 0.0f;
            }
        }
        fn_8004EFA8(g_GameGlobal, save);
        if (save != NULL) {
            gfHeapManager::free(save);
        }
    }
    muAdvSealWinList::Item* item = task->m_winList.m_items;
    fn_800ADD1C(task->m_sealList, 0, 1);
    for (int i = 0; i < task->m_winList.m_numItems; i++, item++) {
        if (item->m_count != item->m_savedCount) {
            if (item->m_count > item->m_savedCount) {
                for (int num = item->m_count - item->m_savedCount; num > 0; num--) {
                    task->m_sealList->unk14[task->m_sealList->unk7E4[i]]++;
                }
            } else {
                for (int num = item->m_savedCount - item->m_count; num > 0; num--) {
                    if (task->m_sealList->unk14[task->m_sealList->unk7E4[i]] != 0) {
                        task->m_sealList->unk14[task->m_sealList->unk7E4[i]]--;
                    }
                }
            }
        }
    }
    fn_800AEC70(task->m_sealList);
}

// Puts the stock icon of a fighter on an effect model.
static inline void setCharaIcon(u32 effect, int chara, void** arc) {
    char name[0x40];
    u32 icon;
    if (chara == 0x1D) {
        icon = 0x10F;
    } else {
        icon = static_cast<float>(
            muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(chara)) * 10 + 1);
    }
    sprintf(name, "InfStc.%03d", icon);
    fn_8006097C(g_ecMgr, effect, "face_mat", name, arc, 0);
}

// Shows the texts of a sticker in the status window; without a sticker the help text (num < 0: none).
extern "C" void fn_27_2C9714(const muAdvSealRecord* rec, int num) {
    ecMgr* ec = g_ecMgr;
    if (rec != NULL) {
        if (s_sealTask->m_winMount.unk16780 >= 0) {
            num++;
        }
        s_sealTask->m_nameMsg->printIndex(0, rec->m_nameLine, NULL);
        if (rec->unk34 < 0.5f) {
            s_sealTask->m_effMsg->printIndex(0, rec->m_effKind, NULL);
        } else {
            char text[0x400];
            char value[0x20];
            int length;
            const char* msg = s_sealTask->m_effMsg->getMsgData(rec->m_effKind, &length);
            if (static_cast<u32>(length) > 0x3FF) {
                length = 0x3FF;
            }
            memcpy(text, msg, length);
            int textLength = length;
            sprintf(value, "%d", static_cast<int>(rec->m_effValue));
            length = strlen(value);
            if (static_cast<u32>(textLength + length) > 0x3FF) {
                length = 0x3FF - textLength;
            }
            memcpy(text + textLength, value, length);
            s_sealTask->m_effMsg->printData(0, text, textLength + length);
        }
        if (rec->unk28 == 0) {
            s_sealTask->m_countMsg->printf(0, "%d", num);
        } else {
            s_sealTask->m_countMsg->printf(0, "");
        }
        ec->setMdlTexpat(s_sealTask->m_effect1AF94, 0);
        s_sealTask->m_helpMsg->printf(0x2F, "");
        int shown;
        int count = s_sealTask->m_sealList->getPutCharaNum(rec->m_key.m_id);
        int i;
        shown = 0;
        if (count > 5) {
            count = 0;
        }
        for (i = 0; i < count; i++) {
            int chara = s_sealTask->m_sealList->getPutCharaNo(rec->m_key.m_id, i);
            if (isCharUsable__6muMenuFiii(exchangeGmCharacterKindToMuCharKind__6muMenuFiii(chara))) {
                setEffectHidden(ec, s_sealTask->m_charaEffect[shown], 0);
                setCharaIcon(s_sealTask->m_charaEffect[shown], chara, &s_sealTask->m_unk67C);
                shown++;
            }
        }
        for (; shown < 5; shown++) {
            setEffectHidden(ec, s_sealTask->m_charaEffect[shown], 1);
        }
    } else {
        s_sealTask->m_nameMsg->printf(0, "");
        s_sealTask->m_effMsg->printf(0, "");
        s_sealTask->m_countMsg->printf(0, "");
        ec->setMdlTexpat(s_sealTask->m_effect1AF94, 1);
        if (num < 0) {
            s_sealTask->m_helpMsg->printf(0x2F, "");
        } else {
            s_sealTask->m_helpMsg->printIndex(0x2F, num, NULL);
        }
        for (int i = 0; i < 5; i++) {
            setEffectHidden(ec, s_sealTask->m_charaEffect[i], 1);
        }
    }
    bool isMarked = false;
    if (rec != NULL && rec->unk28 != 0) {
        isMarked = true;
    }
    setEffectHidden(ec, s_sealTask->m_effect1AF98, !isMarked);
}

// The matrix of a node of an effect model.
static inline void getNodeMtx(Matrix* out, nw4r::g3d::ScnMdlSimple* mdl, const char* name, const Vec3f* scale, const Vec3f* rot,
                              const Vec3f* trans) {
    nw4r::g3d::ResMdl model = mdl->m_resMdl;
    nw4r::g3d::ResNode node = model.GetResNode(name);
    u32 index;
    if (node.IsValid()) {
        index = node.ptr()->m_nodeIndex;
    } else {
        index = 0;
    }
    fn_800613B8(out, mdl, index, scale, rot, trans);
}

static inline void getNodeMtx(Matrix* out, u32 effect, const char* name) {
    nw4r::g3d::ScnMdlSimple* mdl = fn_800607C8(g_ecMgr, effect);
    getNodeMtx(out, mdl, name, &Vec3f(1.0f, 1.0f, 1.0f), &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
}

// Moves the pointer of the figure window to the cursor of the list window and leaves the preview.
extern "C" void fn_27_2CB6D4(muAdvSealWinList* list) {
    muAdvSealTask* task = s_sealTask;
    Vec3f cursor;
    switch (list->m_menu) {
    case 0: {
        Matrix matrix(true);
        getNodeMtx(&matrix, list->m_effect3CD8, "pos00");
        cursor.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
        cursor.m_x -= 10.0f;
        cursor.m_y -= 3.0f * list->unk3C50;
        break;
    }
    case 3: {
        Matrix matrix(true);
        getNodeMtx(&matrix, list->m_effect3CD8, "pos00");
        cursor.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
        cursor.m_x -= 10.0f;
        cursor.m_y -= 7.5f;
        break;
    }
    default: {
        Matrix matrix(true);
        getNodeMtx(&matrix, list->m_effect3D4C, "pos00");
        cursor.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
        cursor.m_x -= 10.0f;
        cursor.m_y -= 5.6f * list->unk3CA4;
        break;
    }
    }
    muAdvSealWinMount* mount = &s_sealTask->m_winMount;
    Vec3f origin;
    if (s_sealTask->m_padKind == 0) {
        Matrix matrix(true);
        getNodeMtx(&matrix, s_sealTask->m_effect1AF94, "standN");
        origin.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
    } else {
        Matrix matrix(true);
        getNodeMtx(&matrix, s_sealTask->m_effect1AFA0, "bgseat");
        origin.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
    }
    origin.m_z += 4.0f;
    origin -= cursor;
    mount->m_pointer.m_x = -origin.m_x;
    mount->m_pointer.m_y = -origin.m_y;
    if (list->m_menu != 0 || list->unk3CC0 == 0) {
        fn_27_2CBB7C(list, 0);
    }
    task->m_winMount.fn_27_2D1E44(NULL);
}

// HYPOTHESIS: an inline of muSealFigureStatus.
static inline muSealFigureStatus::Entry* getSeal(muAdvSealFigure* figure, int slot) {
    return slot < 0 ? NULL : &figure->m_status.m_entries[slot];
}

static inline const muAdvSealRecord* getSealRecord(const muSealFigureStatus::Entry* entry) {
    return reinterpret_cast<const muAdvSealRecord*>(entry->m_seal);
}

static inline int getSortedSlot(muAdvSealFigure* figure, int n) {
    return figure->m_orderY[n];
}

inline muSealFigureStatus::Entry* muAdvSealWinMount::getSortedSeal(int n) {
    muAdvSealFigure* figure = &m_figures[m_curFigure];
    return getSeal(figure, figure->m_orderY[n]);
}

// The cursor index of the sticker next to the pointer.
inline int muAdvSealWinMount::getNearestSeal() {
    int nearest = -1;
    float nearestDist = 99999.9f * 99999.9f;
    muAdvSealFigure* figure = &m_figures[m_curFigure];
    int i = figure->m_status.m_num - 1;
    if (i >= 0) {
        for (; i >= 0; i--) {
            muSealFigureStatus::Entry* entry = getSeal(figure, figure->m_orderY[i]);
            Vec2f pos = entry->m_pos + Vec2f(0.0f, getSealRecord(entry)->unk52 / 10.0f);
            Vec2f diff(m_pointer.m_x - pos.m_x, m_pointer.m_y - pos.m_y);
            float dist = diff.m_x * diff.m_x + diff.m_y * diff.m_y;
            if (nearestDist > dist) {
                nearestDist = dist;
                nearest = i;
            }
        }
    }
    return nearest + 2;
}

// Starts the animation of a sticker that is peeled off.
inline bool muAdvSealWinMount::startPeel(int slot) {
    if (slot < 0 || static_cast<u32>(slot) >= 64 || m_peelTimer[slot] != 0) {
        return false;
    }
    g_ecMgr->setMdlAnmIdx(m_sealEffect[slot], 6, 0x11);
    m_peelTimer[slot] = 1;
    m_peelCount++;
    return true;
}

static inline void removeFigureSeal(muAdvSealFigure* figure, int slot) {
    if (slot >= 0) {
        int i;
        for (i = 0; i < figure->m_status.m_num; i++) {
            if (slot == figure->m_pasteOrder[i]) {
                break;
            }
        }
        if (i < figure->m_status.m_num) {
            int last = figure->m_status.m_num - 1;
            for (; i < last; i++) {
                figure->m_pasteOrder[i] = figure->m_pasteOrder[i + 1];
            }
            figure->m_pasteOrder[i] = slot;
        }
        figure->m_pasteOrder[figure->m_status.m_num] = -1;
        figure->m_status.del(slot);
        fn_27_2D5104(figure);
    }
}

inline void muAdvSealWinMount::removeSeal(int slot) {
    removeFigureSeal(&m_figures[m_curFigure], slot);
    fn_27_2D5104(&m_figures[m_curFigure]);
}

// Takes a sticker off the figure; one that was only just pasted goes back to the list. Returns the next cursor index.
extern "C" int fn_27_2D0530(muAdvSealWinMount* mount, int slot, bool isPeeled, int sound) {
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
    int cur = getSortedSlot(figure, mount->m_curIdx - 2);
    if (!(figure->m_status.m_slotFlags[cur] & 0xF)) {
        task->m_winList.add_seal_num(getSeal(figure, cur)->m_seal->m_id, 1);
        isPeeled = false;
    }
    mount->removeSeal(slot);
    if (!isPeeled || !mount->startPeel(slot)) {
        setEffectHidden(ec, mount->m_sealEffect[slot], 1);
        task->m_texMgr.un_regist(&mount->m_texHandle[slot]);
        mount->m_texState[slot] = 0;
    }
    switch (sound) {
    case 0:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        break;
    case 1:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
        break;
    case 2:
        g_sndSystem->playSE(static_cast<SndID>(0x1EEA), -1, 0, 0, -1);
        break;
    }
    return mount->getNearestSeal();
}

extern "C" void fn_27_2D1944(muAdvSealWinMount* mount);

// Changes to another figure: its face and name, its list of stickers and their textures. Returns the cursor index.
extern "C" int fn_27_2D0E48(muAdvSealWinMount* mount, int dir) {
    muAdvSealTask* task = s_sealTask;
    ecMgr* ec = g_ecMgr;
    if (task->m_padKind == 0) {
        mount->m_curFigure += dir;
        if (mount->m_curFigure < 0) {
            mount->m_curFigure = mount->m_numFigures - 1;
        } else if (mount->m_curFigure >= mount->m_numFigures) {
            mount->m_curFigure = 0;
        }
        char faceName[0x80];
        char charaName[0x80];
        switch (mount->m_figures[mount->m_curFigure].m_chara - 1) {
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
            sprintf(faceName, "MenSelchrChrFace.028");
            sprintf(charaName, "MenSelchrChrNmS.028");
            break;
        default:
            sprintf(faceName, "MenSelchrChrFace.%03d",
                    muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(
                        mount->m_figures[mount->m_curFigure].m_chara - 1)) + 1);
            sprintf(charaName, "MenSelchrChrNmS.%03d",
                    muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(
                        mount->m_figures[mount->m_curFigure].m_chara - 1)) + 1);
            break;
        }
        if (task->m_faceTex.GetResTex(faceName).IsValid()) {
            MuObject* face = task->m_modelPtr2[0];
            face->changeMaterialTex(face->m_resMdl.GetResMat("Face02").ptr()->m_id, faceName, &task->m_faceTex);
            face = task->m_modelPtr2[1];
            face->changeMaterialTex(face->m_resMdl.GetResMat("Face02").ptr()->m_id, faceName, &task->m_faceTex);
        }
        if (task->m_faceTex.GetResTex(charaName).IsValid()) {
            MuObject* face = task->m_modelPtr2[0];
            face->changeMaterialTex(face->m_resMdl.GetResMat("Face03").ptr()->m_id, charaName, &task->m_faceTex);
            face = task->m_modelPtr2[1];
            face->changeMaterialTex(face->m_resMdl.GetResMat("Face03").ptr()->m_id, charaName, &task->m_faceTex);
        }
        ec->setMdlFrame(mount->m_effect16948, 0.0f, 0x11);
        ec->setMdlFrame(task->m_effect1AFE8, 0.0f, 0x11);
    }
    task->m_winList.list_sort(-1, -1);
    for (int i = 0; i < 64; i++) {
        task->m_texMgr.un_regist(&mount->m_texHandle[i]);
    }
    // The textures that are still loaded first, so that they are not thrown away.
    for (int i = 0; i < 64; i++) {
        if (task->m_texMgr.isRegist(&getSealRecord(getSeal(&mount->m_figures[mount->m_curFigure], i))->m_key)) {
            mount->m_texHandle[i] =
                task->m_texMgr.regist(&getSealRecord(getSeal(&mount->m_figures[mount->m_curFigure], i))->m_key);
            mount->m_texState[i] = 1;
        } else {
            mount->m_texState[i] = 0;
        }
    }
    for (int i = 0; i < 64; i++) {
        if (mount->m_texState[i] == 0) {
            const muAdvSealRecord* rec = getSealRecord(getSeal(&mount->m_figures[mount->m_curFigure], i));
            if (rec != NULL) {
                mount->m_texHandle[i] = task->m_texMgr.regist(&rec->m_key);
                mount->m_texState[i] = 1;
            }
        }
    }
    fn_27_2D1944(mount);
    if (mount->m_curIdx >= 2) {
        return mount->getNearestSeal();
    }
    return mount->m_curIdx;
}

// Moves the cursor to the next sticker or button in a direction (1 left, 2 right, 4 up, 8 down).
// Returns false when the cursor leaves the window.
extern "C" bool fn_27_2D13D4(muAdvSealWinMount* mount, int* cursor, u32 dirs) {
    muAdvSealTask* task = s_sealTask;
    int best = -1;
    float bestDist = 99999.9f * 99999.9f;
    Vec2f curPos;
    if (*cursor >= 2) {
        muSealFigureStatus::Entry* entry = mount->getSortedSeal(*cursor - 2);
        curPos = entry->m_pos + Vec2f(0.0f, getSealRecord(entry)->unk52 / 10.0f);
    } else {
        if ((dirs & 1) || (*cursor == 0 && (dirs & 4)) || (*cursor == 1 && (dirs & 8))) {
            return *cursor != -1;
        }
        if (dirs & 2) {
            if (*cursor == 0 && task->m_padKind == 1) {
                return *cursor != -1;
            }
            if (mount->m_figures[mount->m_curFigure].m_status.m_num == 0) {
                *cursor = -1;
                return false;
            }
        }
        fn_27_2CA964(task, &curPos.m_x, &curPos.m_y, *cursor);
    }
    for (int i = mount->m_figures[mount->m_curFigure].m_status.m_num + 1; i >= 0; i--) {
        if (i == *cursor) {
            continue;
        }
        if (i < 2 && best >= 2 && *cursor < 2) {
            continue;
        }
        Vec2f pos;
        if (static_cast<u32>(i) <= 1) {
            fn_27_2CA964(task, &pos.m_x, &pos.m_y, i);
        } else if (i >= 2) {
            muSealFigureStatus::Entry* entry = mount->getSortedSeal(i - 2);
            pos = entry->m_pos + Vec2f(0.0f, getSealRecord(entry)->unk52 / 10.0f);
        } else {
            continue;
        }
        pos.m_x -= curPos.m_x;
        pos.m_y -= curPos.m_y;
        if (dirs & 0xC) {
            if (*cursor >= 2 && nw4r::ut::Abs(pos.m_x) > nw4r::ut::Abs(pos.m_y)) {
                continue;
            }
            if ((dirs & 4) && pos.m_y > 0.0f) {
                continue;
            }
            if ((dirs & 8) && pos.m_y < 0.0f) {
                continue;
            }
        }
        if (dirs & 3) {
            if (*cursor >= 2 && nw4r::ut::Abs(pos.m_x) < nw4r::ut::Abs(pos.m_y)) {
                continue;
            }
            if ((dirs & 1) && pos.m_x > 0.0f) {
                continue;
            }
            if ((dirs & 2) && pos.m_x < 0.0f) {
                continue;
            }
        }
        float dist = pos.m_x * pos.m_x + pos.m_y * pos.m_y;
        if (dist <= 0.01f) {
            if (((best == -1 || i > best) && i < *cursor && ((dirs & 1) || (dirs & 8))) ||
                ((best == -1 || i < best) && i > *cursor && ((dirs & 2) || (dirs & 4)))) {
                bestDist = dist;
                best = i;
            }
        } else if (nw4r::ut::Abs(bestDist - dist) < 0.01f) {
            if (((best == -1 || i > best) && ((dirs & 1) || (dirs & 8))) ||
                ((best == -1 || i < best) && ((dirs & 2) || (dirs & 4)))) {
                bestDist = dist;
                best = i;
            }
        } else if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
    }
    if (best == -1) {
        if (dirs & 2) {
            *cursor = -1;
        } else if (*cursor >= 2) {
            if (dirs & 4) {
                *cursor = 0;
            } else if (dirs & 8) {
                *cursor = 1;
            } else if (dirs & 1) {
                if (curPos.m_y >= 0.0f) {
                    *cursor = 0;
                } else {
                    *cursor = 1;
                }
            }
        }
    } else {
        *cursor = best;
    }
    return *cursor != -1;
}

// Gives a sticker its texture, or the small one of the archive while that is loading.
inline void muAdvSealWinMount::setSealTex(int slot, const muAdvSealRecord* rec) {
    extern char lbl_27_data_7B470[0xE];
    extern char lbl_27_data_7B480[0xE];
    ecMgr* ec = g_ecMgr;
    muAdvSealTask* task = s_sealTask;
    if (m_texState[slot] != 0) {
        if (task->m_texMgr.isLoaded(m_texHandle[slot])) {
            fn_80060A18(ec, m_sealEffect[slot], lbl_27_data_7B470, 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
            fn_80060A18(ec, m_sealEffect[slot], lbl_27_data_7B480, 0, task->m_texMgr.getTex(m_texHandle[slot]), 0);
            m_texState[slot] = 0;
        } else if (m_texState[slot] != 2 && rec != NULL) {
            set_preview(m_sealEffect[slot], rec, &task->m_unk678);
            m_texState[slot] = 2;
        }
    }
}

// Shows the pasted stickers of the current figure.
extern "C" void fn_27_2D1944(muAdvSealWinMount* mount) {
    ecMgr* ec = g_ecMgr;
    int i;
    for (i = 0; i < 64; i++) {
        setEffectHidden(ec, mount->m_sealEffect[i], 1);
    }
    for (i = 0; i < mount->m_figures[mount->m_curFigure].m_status.m_num; i++) {
        int slot = mount->m_figures[mount->m_curFigure].m_orderY[i];
        muSealFigureStatus::Entry* entry = getSeal(&mount->m_figures[mount->m_curFigure], slot);
        const muAdvSealRecord* rec = getSealRecord(entry);
        if (rec != NULL) {
            mount->setSealTex(slot, rec);
            Vec3f pos(entry->m_pos.m_x, entry->m_pos.m_y, 4.0f);
            ec->setPos(mount->m_sealEffect[slot], &pos);
            Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
            ec->setScl(mount->m_sealEffect[slot], &scale);
            muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
            ec->setMdlAnmIdx(mount->m_sealEffect[slot], (figure->m_status.m_slotFlags[figure->m_orderY[i]] & 0xF) == 0 ? 0 : 2, 0x10);
            setEffectHidden(ec, mount->m_sealEffect[slot], 0);
            ec->setMdlAnmIdx(mount->m_sealEffect[slot], 0, 1);
        } else {
            setEffectHidden(ec, mount->m_sealEffect[slot], 1);
        }
    }
}

struct muAdvSealSides {
    float m_offset[4][2];
};
static muAdvSealSides s_sealSides = { { { 0.0f, 0.05f }, { -0.05f, 0.0f }, { 0.0f, -0.05f }, { 0.05f, 0.0f } } };

// The place of a sticker slot in the cursor order, -1 when it is not there.
static inline int findSortedSlot(const muAdvSealFigure* figure, int slot) {
    for (int i = 0; i < figure->m_status.m_num; i++) {
        if (slot == figure->getSortedSlot(i)) {
            return i;
        }
    }
    return -1;
}

static inline void setMuObjVisible(MuObject* muObj, u8 visible) {
    nw4r::g3d::ScnMdlSimple* obj = muObj->m_scnMdl;
    if (obj != NULL) {
        u32 hidden = visible == 0;
        setScnObjHidden(obj, hidden);
    }
}

// The cursor position of the n-th sticker from the left.
static inline int findSlotX(const muAdvSealFigure* figure, int n) {
    for (u32 i = 0; i < 64; i++) {
        if (figure->m_orderX[n] == figure->getSortedSlot(i)) {
            return i;
        }
    }
    return 0;
}

// Puts the marks at the four sides of the sticker with the cursor index n.
static inline void setFrame(muAdvSealWinMount* mount, int n) {
    if (n >= 2) {
        ecMgr* ec = g_ecMgr;
        muSealFigureStatus::Entry* entry = mount->getSortedSeal(n - 2);
        const muAdvSealRecord* rec = getSealRecord(entry);
        muAdvSealSides sides = s_sealSides;
        for (u32 i = 0; i < 4; i++) {
            Vec3f pos(entry->m_pos.m_x + rec->m_width * sides.m_offset[i][0],
                      entry->m_pos.m_y + rec->m_height * sides.m_offset[i][1], 4.0f);
            ec->setPos(mount->m_frameEffect[i], &pos);
            setEffectHidden(ec, mount->m_frameEffect[i], 0);
        }
    }
}

// Takes the sticker under the cursor off its place, to be moved (n = its cursor index).
static inline void holdSeal(muAdvSealWinMount* mount, int n) {
    muAdvSealTask* task = s_sealTask;
    if (mount->unk16780 < 0) {
        muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
        muAdvSealTask::set_info_anm((figure->m_status.m_slotFlags[figure->getSortedSlot(n - 2)] & 0xF) == 0 ? 1 : 2);
    }
    ecMgr* ec = g_ecMgr;
    int slot = mount->m_figures[mount->m_curFigure].getSortedSlot(n - 2);
    mount->unk168F2 = 0xFF;
    ec->setMdlAnmIdx(mount->m_sealEffect[slot], 0, 1);
    muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
    slot = figure->getSortedSlot(n - 2);
    figure->m_status.m_slotFlags[slot] |= 0x80;
    s_sealTask->m_heldPos = figure->m_status.m_entries[slot].m_pos;
    figure->m_status.calcEff();
    mount->m_state = 1;
    mount->m_stateFrame = 40;
    mount->unk16788 = 0;
    task->unk6A6 = 0;
    setMuObjVisible(*task->m_modelPtr1, task->unk6A6);
}

// Enters the figure window: on the button or on the rightmost sticker, or with the sticker that is held.
extern "C" void fn_27_2CE9A4(muAdvSealWinMount* mount) {
    if (mount->unk16780 < 0) {
        int cur = mount->m_curIdx;
        mount->unk16788 = 0;
        mount->unk1678C = 0.0f;
        mount->unk167A0 = Vec2f(0.0f, 0.0f);
        mount->m_curIdx = -1;
        if (cur == 0) {
            fn_27_2CEF48(mount, 0, 0, false);
        } else if (cur == 1) {
            fn_27_2CEF48(mount, 1, 0, false);
        } else {
            muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
            if (figure->m_status.m_num == 0) {
                fn_27_2CEF48(mount, 1, 0, false);
            } else {
                fn_27_2CEF48(mount, findSlotX(figure, figure->m_status.m_num - 1) + 2, 0, false);
            }
        }
        return;
    }
    mount->unk16788 = 2;
    mount->unk1678C = 1.0f;
    fn_27_2CEF48(mount, findSortedSlot(&mount->m_figures[mount->m_curFigure], mount->unk16780) + 2, 0, true);
    holdSeal(mount, mount->m_curIdx);
    setFrame(mount, mount->m_curIdx);
}

// The sticker data of an id, NULL when the list does not have it.
static inline const u32* findSealData(muAdvSealTask* task, u32 id) {
    for (u32 i = 0; i < task->m_winList.m_numItems; i++) {
        const u32* data = task->m_winList.m_items[i].m_data;
        if (*data == id) {
            return data;
        }
    }
    return NULL;
}

// Adds a sticker to the figure and returns its slot, -1 when it has no room for it.
static inline int addFigureSeal(muAdvSealFigure* figure, const u32* data, const Vec2f& pos) {
    int slot = figure->m_status.add(reinterpret_cast<muSealFigureStatus::Seal*>(const_cast<u32*>(data)), pos);
    if (slot >= 0) {
        figure->m_status.m_slotFlags[slot] = 0;
        fn_27_2D5104(figure);
        figure->m_pasteOrder[figure->m_status.m_num - 1] = slot;
        figure->m_status.muSealFigureWork::calcEff();
    }
    return slot;
}

// Pastes the sticker `id` on the figure, in the middle or (isRandom) near another one, and holds it. Fails when the figure
// has no room for it or the list has none left.
extern "C" bool fn_27_2CFE48(muAdvSealWinMount* mount, u32 id, int isRandom) {
    Vec2f place;
    if (isRandom != 0) {
        int num = mount->m_figures[mount->m_curFigure].m_status.m_num;
        if (num <= 0) {
            float angle = 6.2831855f * randf();
            place.m_x = sin(angle);
            place.m_y = cos(angle);
            place.m_x *= 2.0f;
            place.m_y *= 2.0f;
        } else {
            int n = num * randf();
            muAdvSealFigure* figure = &mount->m_figures[mount->m_curFigure];
            if (n >= figure->m_status.m_num) {
                n = 0;
            }
            place = getSeal(figure, figure->m_orderY[n])->m_pos;
        }
    } else {
        place = Vec2f(0.0f, 0.0f);
    }
    muAdvSealFigure* target = &mount->m_figures[mount->m_curFigure];
    int slot = addFigureSeal(target, findSealData(s_sealTask, id), place);
    if (slot >= 0) {
        muSealFigureStatus::Entry* entry = getSeal(&mount->m_figures[mount->m_curFigure], slot);
        const muAdvSealRecord* rec = getSealRecord(entry);
        muAdvSealTask* task = s_sealTask;
        if (rec != NULL) {
            if (task->m_winList.add_seal_num(id, -1)) {
                ecMgr* ec = g_ecMgr;
                task->m_texMgr.un_regist(&mount->m_texHandle[slot]);
                mount->m_texHandle[slot] = task->m_texMgr.regist(&rec->m_key);
                mount->m_texState[slot] = 1;
                mount->setSealTex(slot, rec);
                Vec3f pos(entry->m_pos.m_x, entry->m_pos.m_y, 4.0f);
                ec->setPos(mount->m_sealEffect[slot], &pos);
                Vec3f scale(rec->m_width / 10.0f, rec->m_height / 10.0f, 1.0f);
                ec->setScl(mount->m_sealEffect[slot], &scale);
                mount->unk168F2 = 3;
                ec->setMdlAnmIdx(mount->m_sealEffect[slot], 3, 0x10);
                ec->setMdlAnmIdx(mount->m_sealEffect[slot], 0, 1);
                setEffectHidden(ec, mount->m_sealEffect[slot], 0);
                mount->unk16780 = slot;
                mount->m_heldTimer = isRandom != 0 ? 120 : 0;
                return true;
            }
            if (isRandom == 0) {
                g_sndSystem->playSE(static_cast<SndID>(3), -1, 0, 0, -1);
            }
        }
        removeFigureSeal(&mount->m_figures[mount->m_curFigure], slot);
    }
    return false;
}

// main, unnamed: ScnGroup::Construct
extern "C" nw4r::g3d::G3dObj* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);

static u8 s_unk732C; // HYPOTHESIS: a flag of the menu that is cleared with it

muAdvSealTask::muAdvSealTask(gfArchive* arc)
    : gfTask("muAdvSeal", gfTask::Category_Menu, 15, 8, true),
      unk40(0),
      unk668(0),
      unk66C(0),
      m_faceTex(static_cast<void*>(NULL)),
      m_unk674(NULL),
      m_unk678(NULL),
      m_unk67C(NULL) {
    unk1AF1C = 0;
    m_archive = arc;
    unk1AF18 = NULL;
    unk6A4 = 0;
    s_unk732C = 0;
    unk6A5 = 0;
    m_resultState = 0;
    m_resultTimer = 0;
    unk45 = 1;
    m_camera = CameraController::getInstance();
    unk668 = 0;
    m_group = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 0x100);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, static_cast<nw4r::g3d::ScnMdl*>(m_group));
    muObjProcessTask* objProcess = muObjProcessTask::create(Heaps::MenuInstance);
    m_objProcess = objProcess;
    objProcess->m_objs = m_models;
    objProcess->m_count = 11;
    // BYTES: counted down; a plain loop up to 11 is unrolled.
    int num = 11;
    for (int i = 0; num-- != 0; i++) {
        m_models[i] = NULL;
    }
    m_modelPtr0 = &m_models[0];
    m_modelPtr1 = &m_models[8];
    m_modelPtr2 = &m_models[9];
    m_sealList = new (Heaps::MenuInstance) tySealListDataManager(true);
    unk50 = 0;
    unk4C = 0;
    unk1AF1C = 0;
    unk1AF20 = 0;
    unk1AF24 = NULL;
    m_nameMsg = MuMsg::create(1, Heaps::MenuInstance, 0x2B);
    m_nameMsg->allocMsgBuf(0x100, 1);
    m_effMsg = MuMsg::create(1, Heaps::MenuInstance, 0x2B);
    m_effMsg->allocMsgBuf(0x100, 13);
    m_countMsg = MuMsg::create(1, Heaps::MenuInstance, 0x2B);
    m_countMsg->allocMsgBuf(0x100, 1);
    m_helpMsg = MuMsg::create(3, Heaps::MenuInstance, 0x2B);
    m_helpMsg->allocMsgBuf(0x100, 48);
    unk69C = 0;
    unk698 = 0;
    unk694 = 0;
}

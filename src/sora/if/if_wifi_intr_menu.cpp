#include <snd/snd_system.h>
#include <gf/gf_pad_system.h>
#include <if/if_wifi_intr_menu.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>

// muMenuController::init (the map name); mu_menu_lifecycle.cpp calls it by this stand-in name.
extern "C" void fn_800B96E8(muMenuController* controller, int pad);

// HYPOTHESIS: the one pause model this menu builds. start and end select the object slots.
struct IfWifiIntrModel {
    const char* m_name;
    u8 m_start;
    u8 m_end;
    u8 m_priority;
};

extern const IfWifiIntrModel g_wifiIntrModels[1] = {{"InfPause0020_TopN", 0, 0, 0xC0}};

// HYPOTHESIS: visibility frame for each controller type (GameCube, classic, remote, nunchuk).
extern const u8 g_wifiIntrControllerFrame[4];

// HYPOTHESIS: the buttons that quit the match when all are held, for each controller type.
extern const u32 g_wifiIntrQuitButtons[4] = {0x1160, 0x1160, 0x1340, 0x11210};

IfWifiIntrMenu::IfWifiIntrMenu() {
    m_group = NULL;
    m_object = NULL;
    m_msg = NULL;
    m_mode = 0;
    m_cursor = 0;
    m_padNo = 0;
    m_active = 0;
    m_timer = 0;
}

IfWifiIntrMenu::~IfWifiIntrMenu() {
    m_msg->detachMuObject(m_object);
    for (u32 i = 0; i < 1; i++) {
        if (m_object) {
            delete m_object;
            m_object = NULL;
        }
    }
    if (m_msg) {
        delete m_msg;
        m_msg = NULL;
    }
}

#include <string.h>
extern "C" {
MuMsg* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, HeapType, u32);
void setFontType__5MuMsgFUlUl(void*, u32, u32);
void setBufField34__7MessageFii(void*, u32, u32);
}

void IfWifiIntrMenu::createModel(nw4r::g3d::ResFile* res, void* msgData) {
    int count;
    int i;
    int j;
    const IfWifiIntrModel* model = g_wifiIntrModels;
    m_group = NULL;
    m_object = NULL;
    m_msg = NULL;
    m_mode = 0;
    m_cursor = 0;
    m_padNo = 0;
    m_active = 0;
    m_timer = 0;
    for (i = 0; i < 1; i++, model++) {
        count = 1;
        if (model->m_start < model->m_end) {
            count = model->m_end - model->m_start;
        }
        for (j = 0; j < count; j++) {
            (&m_object)[model->m_start + j] = MuObject::create(res, model->m_name, model->m_priority, 0, (HeapType)0x2a);
            char animName[64];
            strcpy(animName, model->m_name);
            strcat(animName, "__0");
            (&m_object)[model->m_start + j]->changeAnimN(animName);
            (&m_object)[model->m_start + j]->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    MuMsg* msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(8, (HeapType)0x2a, 0x2a);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 2);
    m_msg->setMsgData(msgData);
    msg->attachScnMdlSimple(0, (nw4r::g3d::ScnMdlSimple*)m_object->m_sceneModel, 0, 0.0625f);
    setFontType__5MuMsgFUlUl(msg, 0, 4);
    setBufField34__7MessageFii(*(void**)((char*)msg + 8), 0, 7);
    msg->attachScnMdlSimple(1, (nw4r::g3d::ScnMdlSimple*)m_object->m_sceneModel, 1, 0.0625f);
    setFontType__5MuMsgFUlUl(msg, 1, 4);
    setBufField34__7MessageFii(*(void**)((char*)msg + 8), 1, 7);
}

// TODO: clean up, give variables real names
namespace jj_800FBDEC {
extern "C" void startMelee__14IfWifiIntrMenuFPQ34nw4r3g3d8ScnGroup(void* self, u32 value) {
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x0) = value;
}
}

void IfWifiIntrMenu::startMenu(int padNo, int kind) {
    MuObject* object = m_object;
    float frame = object->m_modelAnim->m_anmObjVisRes->GetFrame();
    object->changeAnimN(kind != 0, 2, false, false);
    object->setFrameVisible(frame);
    m_mode = (kind != 0) + 1;
    m_msg->printIndex(0, 0x1D, NULL);
    if (kind != 0) {
        m_msg->printIndex(1, 0x1E, NULL);
    } else {
        m_msg->printf(1, "");
    }
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(padNo, &status);
    m_object->setFrameVisible(g_wifiIntrControllerFrame[status.m_controllerType]);
    m_cursor = 0;
    m_object->changeAnimN(0, 0x10, true, false);
    m_group->Insert(m_group->sceneItemsCount, m_object->m_sceneModel);
    m_padNo = padNo;
    m_active = 1;
    m_timer = 0xF;
    fn_800B96E8(&m_controller, padNo & 0xFF);
}

void IfWifiIntrMenu::endMenu() {
    m_group->Remove(m_object->m_sceneModel);
    m_active = 0;
}

// TODO: clean up, give variables real names
namespace jj_800FBFDC {
class Object_vptr_0 {
public:
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
 virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
 virtual void slot12(); virtual void slot13(void*);
};
struct State {
 Object_vptr_0* scene; MuObject* object; void* msg; int count; int unk10;
 int selection; int port; bool enabled; char pad[3]; int timer; char sub[12]; int directions;
};
extern "C" void fn_800B9984(void*);
extern "C" int fn_800BA3D8(void*);
extern "C" void changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);

// TODO: clean up, give variables real names
static inline bool checkMask(gfPadStatus& s) {
 u32 mask = g_wifiIntrQuitButtons[s.m_controllerType];
 if (mask == (mask & s.m_buttonsCurrentFrame2.bits) && (s.m_buttonsPressedThisFrame.bits & mask)) return true;
 return false;
}
// TODO: clean up, give variables real names
static inline bool checkOne(gfPadStatus& s, u32 b) {
 u32 pressed = s.m_buttonsPressedThisFrame.bits;
 int mask = *(int*)((char*)g_wifiIntrQuitButtons + (s.m_controllerType << 2));
 if (pressed & b) {
  if (!(mask & b)) return true;
  if (!(s.m_buttonsCurrentFrame2.bits & mask & ~b)) return true;
 }
 return false;
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
static inline bool checkTwo(gfPadStatus& s, u32 b, u32 c) {
 u32 pressed = s.m_buttonsPressedThisFrame.bits;
 u32 mask = *(u32*)((char*)g_wifiIntrQuitButtons + ((u32)s.m_controllerType << 2));
 if (pressed & b) {
  if (!(mask & b)) return true;
  if (!(s.m_buttonsCurrentFrame2.bits & mask & ~b)) return true;
 }
 if (pressed & c) {
  if (!(mask & c)) return true;
  if (!(s.m_buttonsCurrentFrame2.bits & mask & ~c)) return true;
 }
 return false;
}
// TODO: clean up, give variables real names
extern "C" int fn_800FBFDC(State* self) {
 int result = 1;
 gfPadStatus status2;
 gfPadStatus status;
 fn_800B9984(self->sub);
 if (!self->enabled) return 0;
 g_gfPadSystem->getSysPadStatus(fn_800BA3D8(self->sub), &status);
 self->object->setFrameVisible((float)g_wifiIntrControllerFrame[status.m_controllerType]);
 g_gfPadSystem->getSysPadStatus(self->port, &status2);
 int flags = self->directions;
 if (self->count > 1) {
  int old = self->selection;
  int next = old;
  if (old <= 0) {
   if (flags & 4) next = old + 1;
  } else if (flags & 8) next = old - 1;
  if (next != old) {
   self->selection = next;
   changeAnimN__8MuObjectFiUlbb(self->object, next, 16, 1, 0);
   g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
  }
 }
 if (--self->timer < 0) {
  if (checkMask(status2)) {
   result = 4;
  } else {
   if (checkOne(status2, 0x100)) {
    result = 3;
    if (self->selection == 0) result = 2;
   }
   if (checkTwo(status2, 0x200, 0x1000)) result = 2;
  }
  if (result != 1) {
   self->scene->slot13(self->object->m_sceneModel);
   self->enabled = false;
  }
 }
 return result;
}
}

extern const u8 g_wifiIntrControllerFrame[4] = {0, 3, 2, 1};

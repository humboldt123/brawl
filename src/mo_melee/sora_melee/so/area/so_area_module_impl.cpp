#define SO_AREA_MODULE_IMPL_FULL
#define SO_SITUATION_OBSERVER_CTOR_INLINE
#include <so/area/so_area_module_impl.h>
#include <so/area/so_area_instance.h>
#include <ac/ac_anim_cmd_impl.h>
#include <math.h>
#include <mt/mt_vector.h>
#include <nw4r/math/math_arithmetic.h>
#include <revolution/OS/OSError.h>
#include <so/so_heap_module.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/stageobject.h>
#include <types.h>


soAreaModuleImpl::soAreaModuleImpl(
    soModuleAccesser* acc,
    u8 category,
    soArray<soAreaInstance>* instances,
    soArray<soAreaContactLog>* contactLogs,
    soAreaEnviromentElementChecker* checker,
    soArray<soAreaWind>* winds,
    soEventObserverRegistrationDesc* regDesc,
    int unk8)
    : soAnimCmdEventObserver(
          regDesc->checkAnimCmd() == true
              ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId()
              : (s16)-1,
          (s8)-1),
      soStatusEventObserver(
          regDesc->checkStatus() == true
              ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId()
              : (s16)-1,
          (s8)-1),
      soSituationEventObserver(
          regDesc->checkSituation() == true
              ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId()
              : (s16)-1,
          (s8)-1),
      m_areaInstanceArray(instances),
      m_areaContactLogArray(contactLogs),
      m_enviromentElementChecker(checker),
      m_areaWindArray(winds),
      m_0x40(unk8),
      m_category(static_cast<soAreaData::Category>(category)),
      m_logOverThrough(false),
      m_isWhole(true),
      m_moduleAccesser(acc) {
}

soAreaModuleImpl::~soAreaModuleImpl() {
    clean();
}

void soAreaModuleImpl::setup(soSet<soAreaData>* dataSet) {
    int i;
    int num = dataSet->size();
    Vec3f posture = m_moduleAccesser->getPostureModule().getPos();
    Vec2f pos(posture.m_x, posture.m_y);
    for (i = 0; i < num; i++) {
        soHeapModule* const& heapModule = &m_moduleAccesser->getHeapModule();
        soAreaInstance* const& inst = &m_areaInstanceArray->at(i);
        HeapType heap = heapModule->getInstanceHeap();
        inst->init(pos, m_category, &dataSet->elements()[i], heap, *this);
    }
    if (num > 1) {
        u32 teamId = m_areaInstanceArray->at(0).getTeamId();
        for (int i = 1; i < num; i++) {
            m_areaInstanceArray->at(i).setTeamId(teamId);
        }
    }
    int windNum = m_areaWindArray->size();
    for (int j = 0; j < windNum; j++) {
        m_areaWindArray->at(j).m_areaIndex = -1;
    }
}

// Gives every area the team id of the first one.
template <class A> static inline void soAreaSetTeam(A& arr) {
    u32 const& teamId = arr->at(0).getTeamId();
    for (int i = 1; i < arr->size(); i++) {
        arr->at(i).setTeamId(teamId);
    }
}
void soAreaModuleImpl::addArea(soSet<soAreaData>* dataSet) {
    Vec3f posture = m_moduleAccesser->getPostureModule().getPos();
    for (int i = 0; i < dataSet->size(); i++) {
        m_areaInstanceArray->push(soAreaInstance());
        soHeapModule* const& heapModule = &m_moduleAccesser->getHeapModule();
        Vec2f pos(posture.m_x, posture.m_y);
        int index = m_areaInstanceArray->size() - 1;
        soAreaInstance* const& inst = &m_areaInstanceArray->at(index);
        HeapType heap = heapModule->getInstanceHeap();
        inst->init(pos, m_category, &dataSet->elements()[i], heap, *this);
    }
    if (m_areaInstanceArray->size() > 1) {
        soAreaSetTeam(m_areaInstanceArray);
    }
    int windNum = m_areaWindArray->size();
    for (int j = 0; j < windNum; j++) {
        m_areaWindArray->at(j).m_areaIndex = -1;
    }
}

void soAreaModuleImpl::enableArea(int index, bool enable, int frame) {
    if (index == -1) {
        int num = m_areaInstanceArray->size();
        for (int i = 0; i < num; i++) {
            if (m_areaInstanceArray->at(i).m_isCreated) {
                enableArea(i, enable, frame);
            }
        }
    } else {
        m_areaInstanceArray->at(index).enable(enable, frame);
        if (!enable) {
            if (m_enviromentElementChecker->isEnable() == true &&
                m_enviromentElementChecker->isWaterAreaIndex(index) == true) {
                m_enviromentElementChecker->clearWaterInfo();
            }
        }
    }
}

void soAreaModuleImpl::resetArea(int index) {
    if (index == -1) {
        int num = m_areaInstanceArray->size();
        for (int i = 0; i < num; i++) {
            if (m_areaInstanceArray->at(i).m_isCreated) {
                m_areaInstanceArray->at(i).reset(m_moduleAccesser);
            }
        }
    } else {
        m_areaInstanceArray->at(index).reset(m_moduleAccesser);
    }
}

void soAreaModuleImpl::setAreaShape(u32 index, Vec2f* pos, Vec2f* range) {
    m_areaInstanceArray->at(index).setShape(*pos, *range);
}

void soAreaModuleImpl::setAreaShape(u32 index, Vec2f* pos, float radius) {
    m_areaInstanceArray->at(index).setShape(*pos, radius);
}

void soAreaModuleImpl::setCenterX0(u32 index, bool centerX0) {
    m_areaInstanceArray->at(index).m_isCenterX0 = centerX0;
}

void soAreaModuleImpl::createWind(u32 windIndex, u32 areaIndex, stMovementData* data) {
    soAreaInstance& inst = m_areaInstanceArray->at(areaIndex);
    if (inst.getGroup() == gfArea::Stage_Group_Space_Wind) {
        inst.unsetWind();
        inst.setWind(*data);
        enableArea(areaIndex, true, -1);
        m_areaWindArray->at(windIndex).m_areaIndex = areaIndex;
    }
}

void soAreaModuleImpl::deactivate() {
    setWhole(false);
    int num = m_areaInstanceArray->size();
    for (int i = 0; i < num; i++) {
        if (m_areaInstanceArray->at(i).m_isCreated) {
            m_areaInstanceArray->at(i).deactivate();
        }
    }
}

void soAreaModuleImpl::setWhole(bool isWhole) {
    if (m_isWhole != isWhole) {
        int num = m_areaInstanceArray->size();
        for (int i = 0; i < num; i++) {
            if (m_areaInstanceArray->at(i).m_isCreated) {
                m_areaInstanceArray->at(i).setWhole(isWhole);
            }
        }
        m_isWhole = isWhole;
        m_areaContactLogArray->clear();
        m_enviromentElementChecker->clear();
    }
}

void soAreaModuleImpl::clearLog() {
    m_areaContactLogArray->clear();
}

void soAreaModuleImpl::check() {
    if (m_enviromentElementChecker->isEnable() == true) {
        m_enviromentElementChecker->clear();
        m_enviromentElementChecker->check(m_moduleAccesser);
    }
}

bool soAreaModuleImpl::isEnableArea(int index) {
    if (index < 0 || index >= m_areaInstanceArray->size()) {
        return false;
    }
    return m_areaInstanceArray->at(index).m_isEnable;
}

void soAreaModuleImpl::setAreaTargetGroupMask(u32 index, u32 mask) {
    m_areaInstanceArray->at(index).setCheckTargetGroup(mask);
}

void soAreaModuleImpl::setAreaTargetLocalGroupMask(u32 index, u32 mask) {
    m_areaInstanceArray->at(index).setCheckTargetLocalGroup(mask);
}

void soAreaModuleImpl::setAreaShapeType(u32 index, soAreaInstance::ShapeType shapeType) {
    m_areaInstanceArray->at(index).setShapeType(shapeType);
}

void soAreaModuleImpl::setAreaDbgColor(u32 index, GXColor color) {}

int soAreaModuleImpl::getAreaId(u32 index) const {
    return m_areaInstanceArray->at(index).getId();
}

bool soAreaModuleImpl::isExistAreaInstance(int index) {
    if (index < 0 || index >= m_areaInstanceArray->size()) {
        return false;
    }
    return m_areaInstanceArray->at(index).m_area != NULL;
}

gfArea* soAreaModuleImpl::getAreaInstance(u32 index) const {
    return m_areaInstanceArray->at(index).m_area;
}

int soAreaModuleImpl::getAreaIndexFromId(int id) {
    int num = m_areaInstanceArray->size();
    for (int i = 0; i < num; i++) {
        if (id == m_areaInstanceArray->at(i).getId()) {
            return i;
        }
    }
    return -1;
}

s32 soAreaModuleImpl::getContactLogCount() {
    return m_areaContactLogArray->size();
}

soAreaContactLog* soAreaModuleImpl::getContactLog(s32 index) {
    return &m_areaContactLogArray->at(index);
}

u32 soAreaModuleImpl::getAreaContactCount(int areaId) {
    if (areaId == -1) {
        return m_areaContactLogArray->size();
    }
    u32 count = 0;
    int num = m_areaContactLogArray->size();
    for (int i = 0; i < num; i++) {
        if (areaId == m_areaContactLogArray->at(i).m_area) {
            count++;
        }
    }
    return count;
}

soAreaContactLog* soAreaModuleImpl::getAreaContactLog(int areaId, int index) {
    if (areaId == -1) {
        return &m_areaContactLogArray->at(index);
    }
    int count = 0;
    int num = m_areaContactLogArray->size();
    for (int i = 0; i < num; i++) {
        if (areaId == m_areaContactLogArray->at(i).m_area) {
            if (count == index) {
                return &m_areaContactLogArray->at(i);
            }
            count++;
        }
    }
    return NULL;
}

bool soAreaModuleImpl::isObserv(char unk1) {
    return unk1 == 0x14;
}

void soAreaModuleImpl::setLogOverThrough(bool logOverThrough) {
    m_logOverThrough = logOverThrough;
}

soAreaEnviromentElementChecker* soAreaModuleImpl::getEnviromentElementChecker() {
    return m_enviromentElementChecker;
}

// TODO: clean up, give variables real names
namespace jj_A38D8 {
typedef unsigned char u8;

struct Arr {
    virtual void isNull() const;
    virtual int* at(int i);
    virtual int* atC(int i) const;
    virtual int size() const;
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void clear();
};

struct Self {
    char pad[0x30];
    Arr* a;
    Arr* b;
    void* unk38;
    Arr* c;
    char pad40[5];
    u8 flag80 : 1;
    u8 flag40 : 1;
    u8 flags : 6;
};

extern "C" void destroy__14soAreaInstanceFv(int*);

extern "C" void clean__16soAreaModuleImplFv(Self* self) {
    int n = self->a->size();
    for (int i = 0; i < n; ++i)
        destroy__14soAreaInstanceFv(self->a->at(i));

    self->a->clear();
    self->b->clear();

    n = self->c->size();
    for (int j = 0; j < n; ++j)
        *self->c->at(j) = -1;

    self->flag40 = 1;
    self->flag80 = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_A3D5C {
struct FtOuter {
    u8 pad[0x1D];
    u8 flags;
};

struct Arr {
    virtual void isNull();
    virtual FtOuter* at(s32 i);
    virtual FtOuter* atC(s32 i) const;
    virtual s32 size() const;
};

struct Notify {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void update();
};

struct Other {
    u8 pad[8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void update();
};

class Self {
public:
    virtual void isNull();
    virtual void vA3704();
    virtual void vA3D5C();
    virtual void vA3E88();
    virtual void vA403C();
    virtual void vA40F4();
    virtual void vA42D0();
    virtual void vA38D8();
    virtual void vA39E4();
    virtual void vA3B6C();
    virtual void setWhole__16soAreaModuleImplFb(bool flag);
    virtual void vA4340();
    virtual void vA4374();
    virtual void vA44A4();
    virtual void vA4530();
    virtual void vA4600();
    virtual void vA4644();
    virtual void vA4688();
    virtual void vA46DC();
    virtual void vA4730();
    virtual void vA4774();
    virtual void vA47BC();
    virtual void vA47C0();
    virtual void vA47F4();
    virtual void vA487C();
    virtual void vA48B0();
    virtual void vA4978();
    virtual void vA4A28();
    virtual void vA6918();
    virtual void vA6908();
    virtual void eraseWind__16soAreaModuleImplFi(s32 v);
    u8 pad4[0x2C];
    Arr* m_arr;
    Notify* m_notify;
    Other* m_other;
    u8 pad3C[0x0C];
    s32 m_field48;
};

extern "C" void setOwnerId__14soAreaInstanceFi(void* a, s32 b);
extern "C" void reset__14soAreaInstanceFP16soModuleAccesser(void* a, s32 b);

extern "C" void activate__16soAreaModuleImplFi(Self* self, s32 arg) {
    s32 count = self->m_arr->size();
    for (s32 i = 0; i < count; i++) {
        if ((self->m_arr->at(i)->flags >> 6) & 1U) {
            setOwnerId__14soAreaInstanceFi(self->m_arr->at(i), arg);
            reset__14soAreaInstanceFP16soModuleAccesser(self->m_arr->at(i), self->m_field48);
        }
    }
    self->m_notify->update();
    self->m_other->update();
    self->setWhole__16soAreaModuleImplFb(true);
    self->eraseWind__16soAreaModuleImplFi(-1);
}
}

// TODO: clean up, give variables real names
namespace jj_A403C {
extern "C" void update__14soAreaInstanceFP16soModuleAccesserb(int, int, int);

class Item {
public:
    u8 pad[0x1D];
    u8 unk1D;
};

class Obj {
public:
    virtual void v_c();
    virtual Item* v3(int index);
    virtual void v_d();
    virtual int v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
};

class Owner {
public:
    u8 pad[0x30];
    Obj* unk30;
    Obj* unk34;
    u8 pad2[0x45 - 0x38];
    u8 unk45;
    u8 pad3[2];
    int unk48;
};

extern "C" void update__16soAreaModuleImplFv(Owner* self) {
    int count = self->unk30->v5();
    for (int i = 0; i < count; i++) {
        Item* item = self->unk30->v3(i);
        if (((u8)item->unk1D >> 6) & 1) {
            int v = ((u8)self->unk45 >> 6) & 1;
            int n = -v | v;
            update__14soAreaInstanceFP16soModuleAccesserb((int)item, self->unk48, (int)((unsigned)n >> 31));
        }
    }
    self->unk34->v10();
}
}

// TODO: clean up, give variables real names
namespace jj_A4340 {
class IBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

class Holder {
public:
    u8 m_pad[0x30];
    IBase* m_obj;
};

extern "C" void getGroup__14soAreaInstanceFv();

extern "C" void getGroup__16soAreaModuleImplFUl(Holder* p) {
    p->m_obj->v1();
    getGroup__14soAreaInstanceFv();
}
}


void soAreaModuleImpl::eraseWind(int windIndex) {
    if (windIndex < 0) {
        int num = m_areaWindArray->size();
        for (int i = 0; i < num; i++) {
            int areaIndex = m_areaWindArray->at(i).m_areaIndex;
            if (areaIndex != -1) {
                m_areaInstanceArray->at(areaIndex).unsetWind();
                enableArea(areaIndex, false, -1);
                m_areaWindArray->at(i).m_areaIndex = -1;
            }
        }
    } else {
        int areaIndex = m_areaWindArray->at(windIndex).m_areaIndex;
        if (areaIndex != -1) {
            m_areaInstanceArray->at(areaIndex).unsetWind();
            enableArea(areaIndex, false, -1);
            soAreaWind& w = m_areaWindArray->at(windIndex);
            w.m_areaIndex = -1;
        }
    }
}

void soAreaModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    soAreaInstance* inst;
    int num = m_areaInstanceArray->size();
    for (int i = 0; i < num; i++) {
        inst = &m_areaInstanceArray->at(i);
        if (inst->m_isCreated && inst->isFlags(soAreaData::SHAPE_MASK_STATUS_DISABLE)) {
            enableArea(i, false, -1);
        } else if (inst->m_isCreated && inst->isFlags(soAreaData::SHAPE_MASK_STATUS_ENABLE)) {
            enableArea(i, true, -1);
        }
        inst->m_isCenterX0 = false;
    }
    eraseWind(-1);
    setWhole(true);
}

void soAreaModuleImpl::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    soAreaInstance* inst;
    int num = m_areaInstanceArray->size();
    for (int i = 0; i < num; i++) {
        inst = &m_areaInstanceArray->at(i);
        if (inst->m_isCreated) {
            if (inst->isFlags(soAreaData::SHAPE_MASK_ENABLE_SITUATION_GROUND)) {
                enableArea(i, kind == 0, -1);
            }
            if (inst->isFlags(soAreaData::SHAPE_MASK_ENABLE_SITUATION_AIR)) {
                enableArea(i, kind == 2, -1);
            }
        }
    }
}

// HYPOTHESIS: clamp helper inlined into reciveEvent; name invented.
static inline float clampHeight(float v, float lo, float hi) {
    float diff = v - lo;
    v = nw4r::math::FSelect(diff, v, lo);
    diff = v - hi;
    return nw4r::math::FSelect(diff, hi, v);
}

// HYPOTHESIS: small setter for the offset between the two areas, inlined into reciveEvent; name invented.
static inline void setContactOffset(soAreaContactLog& log, float x, float y) {
    log.unk10 = x;
    log.unk14 = y;
}

// MATCH-ONLY: opt_lifetimes off keeps the order of the additions (as in 1c37b97df0).
#pragma push
#pragma opt_lifetimes off
void soAreaModuleImpl::reciveEvent(const gfArea* area, const gfArea* other) {
    int capacity = m_areaContactLogArray->capacity();
    int size = m_areaContactLogArray->size();
    if (size < capacity) {
        int index = getAreaIndexFromId(area->m_id);
        if (bool(m_areaInstanceArray->at(index).m_isEnable) == true) {
            float otherY = other->m_aabBox.m_unk2;
            float areaY = area->m_aabBox.m_unk2;
            soAreaContactLog log = { 0 };
            log.m_area = index;
            log.m_areaId = other->m_id;
            log.unk8 = other->m_ownerId;
            log.m_category = other->m_category;
            log.unkD = other->m_group;
            setContactOffset(log,
                0.5f * ((other->m_aabBox.m_unk1 + other->m_aabBox.m_unk3) - (area->m_aabBox.m_unk1 + area->m_aabBox.m_unk3)),
                0.5f * ((otherY + other->m_aabBox.m_unk4) - (areaY + area->m_aabBox.m_unk4)));
            log.unkE = clampHeight(otherY - areaY, -128.0f, 127.0f);
            m_areaContactLogArray->push(log);
        }
    } else if (!m_logOverThrough) {
        OSReport("Area Log Capacity Over [%s], size=%d, capacity=%d\n", m_moduleAccesser->m_stageObject->m_taskName, size, capacity);
    }
}
#pragma pop

bool soAreaModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 9) {
        return false;
    }
    int type = acmd->getType();
    switch (type) {
    case 0:
    case 1: {
        int areaIndex;
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        if (arg.getArgType() == 0) {
            areaIndex = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            areaIndex = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        if (type == 0) {
            int frame = -1;
            acCmdArg frameArg;
            if (acmd->getArg(&frameArg, 1) == true && frameArg.getArgType() == 0) {
                frame = frameArg.getIntData();
            }
            enableArea(areaIndex, true, frame);
        } else {
            enableArea(areaIndex, false, -1);
        }
        return true;
    }
    case 2:
    case 3:
    case 7:
    case 8: {
        int windIndex;
        int areaIndex;
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        acCmdArg windArg = acGetCmdArg(argList, 0);
        if (windArg.getArgType() == 0) {
            windIndex = windArg.getIntData();
        } else if (windArg.getArgType() == 5) {
            windIndex = soValueAccesser::getValueInt(moduleAccesser, windArg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acShiftCmdArg(argList);
        acCmdArg arg = acGetCmdArg(argList, 0);
        if (type == 2 || type == 3) {
            if (arg.getArgType() == 0) {
                areaIndex = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                areaIndex = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            arg = acGetCmdArg(argList, 0);
        } else {
            areaIndex = windIndex + m_0x40;
        }
        int unk = 0;
        u16 gimmickKind = 0xC;
        float speedAdd;
        float unkCAdd;
        float unk10Add;
        float speed = 0.0f;
        float vector = 0.0f;
        float unkC = 0.0f;
        float unk10 = 0.0f;
        float unk14 = 0.0f;
        float lr = moduleAccesser->getPostureModule().getLr();
        if (type == 2 || type == 7 || type == 8) {
            if (arg.getArgType() == 1) {
                speed = arg.getFloatData();
            } else {
                speed = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            }
            acShiftCmdArg(argList);
            acCmdArg vectorArg = acGetCmdArg(argList, 0);
            if (type == 8) {
                if (vectorArg.getArgType() == 1) {
                    unk14 = vectorArg.getFloatData();
                } else {
                    unk14 = soValueAccesser::getValueFloat(moduleAccesser, vectorArg.getValueIndexData(), 0);
                }
                vector = 361.0f;
            } else {
                if (vectorArg.getArgType() == 1) {
                    vector = vectorArg.getFloatData();
                } else {
                    vector = soValueAccesser::getValueFloat(moduleAccesser, vectorArg.getValueIndexData(), 0);
                }
            }
            acShiftCmdArg(argList);
            acCmdArg unkCArg = acGetCmdArg(argList, 0);
            if (unkCArg.getArgType() == 1) {
                unkC = unkCArg.getFloatData();
            } else {
                unkC = soValueAccesser::getValueFloat(moduleAccesser, unkCArg.getValueIndexData(), 0);
            }
            acShiftCmdArg(argList);
            acCmdArg unk10Arg = acGetCmdArg(argList, 0);
            if (unk10Arg.getArgType() == 1) {
                unk10 = unk10Arg.getFloatData();
            } else {
                unk10 = soValueAccesser::getValueFloat(moduleAccesser, unk10Arg.getValueIndexData(), 0);
            }
            acShiftCmdArg(argList);
            acCmdArg shapeArg = acGetCmdArg(argList, 0);
            if (type == 7 || type == 8) {
                gimmickKind = 0xD;
                Vec2f center;
                switch (m_areaInstanceArray->at(areaIndex).m_shapeType) {
                case 0: {
                    Vec2f size;
                    center.m_x = shapeArg.getFloatData();
                    acShiftCmdArg(argList);
                    acCmdArg centerYArg = acGetCmdArg(argList, 0);
                    center.m_y = centerYArg.getFloatData();
                    acShiftCmdArg(argList);
                    acCmdArg sizeXArg = acGetCmdArg(argList, 0);
                    size.m_x = sizeXArg.getFloatData();
                    acShiftCmdArg(argList);
                    acCmdArg sizeYArg = acGetCmdArg(argList, 0);
                    size.m_y = sizeYArg.getFloatData();
                    acShiftCmdArg(argList);
                    if (!argList.isEmpty()) {
                        acCmdArg unkArg = acGetCmdArg(argList, 0);
                        unk = unkArg.getIntData();
                    }
                    center.m_x *= lr;
                    size.m_x *= lr;
                    m_areaInstanceArray->at(areaIndex).setShape(center, size);
                    break;
                }
                case 1: {
                    float radius;
                    center.m_x = shapeArg.getFloatData();
                    acShiftCmdArg(argList);
                    acCmdArg centerYArg = acGetCmdArg(argList, 0);
                    center.m_y = centerYArg.getFloatData();
                    acShiftCmdArg(argList);
                    acCmdArg radiusArg = acGetCmdArg(argList, 0);
                    radius = radiusArg.getFloatData();
                    acShiftCmdArg(argList);
                    if (!argList.isEmpty()) {
                        acCmdArg unkArg = acGetCmdArg(argList, 0);
                        unk = unkArg.getIntData();
                    }
                    center.m_x *= lr;
                    m_areaInstanceArray->at(areaIndex).setShape(center, radius);
                    break;
                }
                }
            }
        } else if (type == 3) {
            soArrayContractibleTable<const acCmdArgConv> unusedArgList = acmd->getArgList();
            float rate;
            if (arg.getArgType() == 1) {
                speed = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                speed = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg speedAddArg = acGetCmdArg(argList, 0);
            if (speedAddArg.getArgType() == 1) {
                speedAdd = speedAddArg.getFloatData();
            } else if (speedAddArg.getArgType() == 5) {
                speedAdd = soValueAccesser::getValueFloat(moduleAccesser, speedAddArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg vectorArg = acGetCmdArg(argList, 0);
            if (vectorArg.getArgType() == 1) {
                vector = vectorArg.getFloatData();
            } else if (vectorArg.getArgType() == 5) {
                vector = soValueAccesser::getValueFloat(moduleAccesser, vectorArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg unkCArg = acGetCmdArg(argList, 0);
            if (unkCArg.getArgType() == 1) {
                unkC = unkCArg.getFloatData();
            } else if (unkCArg.getArgType() == 5) {
                unkC = soValueAccesser::getValueFloat(moduleAccesser, unkCArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg unkCAddArg = acGetCmdArg(argList, 0);
            if (unkCAddArg.getArgType() == 1) {
                unkCAdd = unkCAddArg.getFloatData();
            } else if (unkCAddArg.getArgType() == 5) {
                unkCAdd = soValueAccesser::getValueFloat(moduleAccesser, unkCAddArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg unk10Arg = acGetCmdArg(argList, 0);
            if (unk10Arg.getArgType() == 1) {
                unk10 = unk10Arg.getFloatData();
            } else if (unk10Arg.getArgType() == 5) {
                unk10 = soValueAccesser::getValueFloat(moduleAccesser, unk10Arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg unk10AddArg = acGetCmdArg(argList, 0);
            if (unk10AddArg.getArgType() == 1) {
                unk10Add = unk10AddArg.getFloatData();
            } else if (unk10AddArg.getArgType() == 5) {
                unk10Add = soValueAccesser::getValueFloat(moduleAccesser, unk10AddArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            acShiftCmdArg(argList);
            acCmdArg rateArg = acGetCmdArg(argList, 0);
            if (rateArg.getArgType() == 1) {
                rate = rateArg.getFloatData();
            } else if (rateArg.getArgType() == 5) {
                rate = soValueAccesser::getValueInt(moduleAccesser, rateArg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (0.0f != speedAdd) {
                speed += speedAdd * rate;
            }
            if (speed <= 0.0f) {
                return true;
            }
            if (0.0f != unkCAdd) {
                unkC += unkCAdd * rate;
            }
            if (unkC <= 0.0f) {
                return true;
            }
            if (0.0f != unk10Add) {
                unk10 += unk10Add * rate;
            }
            if (unk10 <= 0.0f) {
                return true;
            }
        }
        stMovementData data;
        data.m_gimmickKind = gimmickKind;
        data.m_speed = speed;
        data.m_vector = vector;
        data._0xC = unkC;
        data._0x10 = unk10;
        data._0x14 = unk14;
        data._0x1c = unk;
        Vec2f velocity(speed, 0.0f);
        velocity.rot(0.017453292f * data.m_vector, &velocity);
        velocity.m_x *= (-1.0f == lr) ? -1.0f : 1.0f;
        data.m_vector = 57.29578f * (float)atan2(velocity.m_y, velocity.m_x);
        createWind(windIndex, areaIndex, &data);
        return true;
    }
    case 4: {
        int windIndex;
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        if (acGetCmdArg(argList, 0).getArgType() == 0) {
            windIndex = acGetCmdArg(argList, 0).getIntData();
        } else if (acGetCmdArg(argList, 0).getArgType() == 5) {
            windIndex = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(argList, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        eraseWind(windIndex);
        return true;
    }
    case 5: {
        acCmdArg arg;
        acmd->getArg(&arg, 0);
        if (arg.getArgType() != 3) {
            return true;
        }
        setWhole(arg.getBoolData());
        return true;
    }
    case 6: {
        int areaIndex;
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        if (arg.getArgType() == 0) {
            areaIndex = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            areaIndex = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        acCmdArg flagArg;
        acmd->getArg(&flagArg, 1);
        setCenterX0(areaIndex, flagArg.getBoolData());
        return true;
    }
    default:
        return false;
    }
}

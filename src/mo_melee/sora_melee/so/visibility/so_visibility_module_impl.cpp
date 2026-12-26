// BYTES: the setWhole slot of the vtable is the bool overload that so_visibility_module_simple.cpp defines.
#define SO_VISIBILITY_WHOLE_BOOL
#include <ac/ac_anim_cmd_impl.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/model/so_model_module_simple.h>
#include <so/so_heap_module.h>
#include <so/so_module_accesser.h>
#include <so/so_module_hyp.h>
#include <so/visibility/so_visibility_module_impl.h>
#include <types.h>

// HYPOTHESIS: status metadata words followed by transition preservation flags; soStatusData itself stays empty because
// the enemy's emStatusData derives from it.
struct soVisibilityStatusData : public soStatusData {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
};

soVisibilityModuleImpl::soVisibilityModuleImpl(soModuleAccesser* acc, soVisibilityData* data, int numSets)
    : soVisibilityModuleSimple(acc, NULL, -1),
      soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), -1),
      m_data(data), m_setData(NULL), m_numSets(numSets), unk2C(true) {
    m_setData = new (acc->getHeapModule().getInstanceHeap()) s8[m_data->unk4 * 3];
    for (int i = 0; i < m_data->unk4; i++) {
        m_setData[i * 3 + 1] = -2;
        m_setData[i * 3] = -1;
        m_setData[i * 3 + 2] = 0;
    }
}

soVisibilityModuleImpl::~soVisibilityModuleImpl() {
    delete[] m_setData;
}

void soVisibilityModuleImpl::setStatusDefault(u32 index, int value, bool apply) {
    m_setData[index * 3] = value;
    unk2C = true;
    if (apply == true) {
        set(index, m_setData[index * 3]);
    }
}

void soVisibilityModuleImpl::activate() {
    int count = m_data->unkC;
    for (int i = 0; i < count; ++i) {
        setStatusDefault(m_data->unk8[i].unk0, m_data->unk8[i].unk4, false);
    }
    setDefaultAll();
    soVisibilityModuleSimple::activate();
}

void soVisibilityModuleImpl::set(u32 index, int value) {
    s8* setData = &m_setData[index * 3];
    if (value != setData[1]) {
        setData[1] = value;
        unk2C = true;
    }
}

void soVisibilityModuleImpl::setDefaultAll() {
    if (unk2C == true) {
        for (int i = 0; i < m_data->unk4; ++i) {
            set(i, m_setData[i * 3]);
        }
        unk2C = false;
    }
}

void soVisibilityModuleImpl::hideAll() {
    for (int i = 0; i < m_data->unk4; ++i) {
        set(i, -1);
    }
}

// The nodes that one visibility state of a set shows.
struct soVisibilityNodeList {
    const u32* m_nodeIds;
    s32 m_numNodes;
};

// The states of one visibility set.
struct soVisibilitySet {
    soVisibilityNodeList* m_states;
    int m_numStates;
};

// HYPOTHESIS: the last argument of the model module's visibility setters is the index of the model to change. The shared
// header declares it (and getScnMdl's, which takes the same value) as a bool, which would turn the index passed below
// into 0 or 1, so the two setters are declared here with an int.
// TODO: give soModelModule's setters and getScnMdl their int argument and drop this declaration.
class soModelVisibility : private soNull, public soNullable {
public:
    virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
    virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
    virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64();
    virtual void setVisibility(bool visible, int model);
    virtual void slot66(); virtual void slot67(); virtual void slot68();
    virtual void setNodeVisibility(s32 numIds, const u32* nodeIds, bool visible, int model);
};

static inline soModelVisibility& getModelVisibility(soModuleAccesser* acc) {
    return reinterpret_cast<soModelVisibility&>(acc->getModelModule());
}

void soVisibilityModuleImpl::update() {
    soVisibilityModuleSimple::update();

    bool visible = false;
    if (getDebugModule(m_moduleAccesser).unk1C()) {
        visible = isVisible();
    }
    for (int model = 1; model < (int)m_numSets; model++) {
        getModelVisibility(m_moduleAccesser).setVisibility(visible, model);
    }

    for (int model = 0; model < (int)m_numSets; model++) {
        soVisibilitySet* sets = static_cast<soVisibilitySet**>(m_data->unk0)[model];
        if (sets != NULL) {
            for (int i = 0; i < m_data->unk4; i++) {
                s8* setData = &m_setData[i * 3];
                soVisibilitySet* set = &sets[i];
                int shown = setData[1] + static_cast<u8>(setData[2]);
                if (set->m_numStates > 0) {
                    for (int state = 0; state < set->m_numStates; state++) {
                        if (state != shown) {
                            soVisibilityNodeList* list = &set->m_states[state];
                            getModelVisibility(m_moduleAccesser).setNodeVisibility(list->m_numNodes, list->m_nodeIds, false, model);
                        }
                    }
                    if (shown != -1) {
                        soVisibilityNodeList* list = &set->m_states[shown];
                        getModelVisibility(m_moduleAccesser).setNodeVisibility(list->m_numNodes, list->m_nodeIds, true, model);
                    }
                }
            }
        }
    }
}

bool soVisibilityModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 4) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& index = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& value = acGetCmdArg(args, 0);
        set(index.getIntData(), value.getIntData());
        return true;
    }
    case 1: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& index = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& value = acGetCmdArg(args, 0);
        setStatusDefault(index.getIntData(), value.getIntData(), true);
        return true;
    }
    case 3: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& index = acGetCmdArg(args, 0);
        u32 setIndex = index.getIntData();
        set(setIndex, m_setData[setIndex * 3]);
        return true;
    }
    }
    return soVisibilityModuleSimple::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void soVisibilityModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (!((static_cast<const soVisibilityStatusData*>(statusData)->unkC >> 6) & 1)) {
        setDefaultAll();
    }
}

int soVisibilityModuleImpl::get(u32 index) {
    return m_setData[index * 3 + 1];
}

void soVisibilityModuleImpl::setData(soVisibilityData* data) {
    m_data = data;
}

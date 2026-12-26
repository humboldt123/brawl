#include <types.h>
// Brawl physics wrapper translation unit ph_Interface.o (main.dol 0x8009A104-0x8009BA40).
// Not yet decompiled. Functions in address order with their map names:
//   0x8009A104   220  __ct
//   0x8009A1E0   200  __dt
//   0x8009A2A8   228  deleteInstance
//   0x8009A38C   352  init
//   0x8009A4EC    16  sysAlloc
//   0x8009A4FC     4  gfMemFree
//   0x8009A500    64  __dt
//   0x8009A540   540  removeHavokSystem
//   0x8009A75C   248  get2ndaryController
//   0x8009A854   152  get2ndary2Controller
//   0x8009A8EC   948  copy2ndaryMatrix
//   0x8009ACA0  1432  copy2ndaryMatrix2
//   0x8009B238   236  getIKController
//   0x8009B324     8  getArray2ndaryController
//   0x8009B32C     8  getArrayIKController
//   0x8009B334   632  initialize
//   0x8009B5AC   756  processDefault
//   0x8009B8A0    92  create2ndaryWorld
//   0x8009B8FC    84  delete2ndaryWorld
//   0x8009B950   116  delete2ndaryController
//   0x8009B9C4   100  renderDebug
//   0x8009BA28     4  notifiAllEndCalcWorldTimingC
//   0x8009BA2C    20  errorReport

#include <ph/ph2ndaryWorld.h>
#include <ph/ph_Interface.h>
#include <ph/ph_2ndary_constraint.h>
#include <gf/gf_heap_manager.h>
#include <revolution/OS/OSError.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkWorld.h>
#include <havok/hkBaseSystem.h>
#include <havok/hkPoolMemory.h>
#include <havok/hkCapsuleCapsuleAgent.h>
#include <havok/hkCapsuleTriangleAgent.h>
#include <havok/hkConstrainedSystemFilter.h>
#include <havok/hkGroupFilter.h>
#include <havok/hkWorldCinfo.h>

// hkWorldCinfo::hkWorldCinfo(), called directly: the world info lives in a raw buffer and is never destroyed.
extern "C" void __ct__12hkWorldCinfoFv(void* info);

// hkWorld::setCollisionFilter.
extern "C" void fn_802EFD3C(hkWorld* world, hkCollisionFilter* filter, hkBool runUpdate, int updateMode, int collectionMode);

extern phInterface* lbl_8049DEC8[];
extern int lbl_8059DC18;
extern u8 lbl_805A0270;

phInterface* phInterface::s_instance = nullptr;

phInterface::phInterface() : gfTask("PhysicsSystem", Category_Physics, 0xe, 0xd, true) {
    m_flags40[0] = 1;
    m_flags40[1] = 0;
    m_flags40[2] = 1;
    m_flags40[3] = 1;
    m_flags40[4] = 1;
    m_flags40[5] = 1;
    m_flags40[6] = 0;
    m_flags40[7] = 0;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    m_2ndaryWorld = nullptr;
    m_worldFlag = 0;
    m_2ndaryControllers.m_data = nullptr;
    m_2ndaryControllers.m_size = 0;
    m_2ndaryControllers.m_capacityAndFlags = hkArrayBase::DONT_DEALLOCATE_FLAG;
    m_ikControllers.m_data = nullptr;
    m_ikControllers.m_size = 0;
    m_ikControllers.m_capacityAndFlags = hkArrayBase::DONT_DEALLOCATE_FLAG;
    unk78 = 0;
    unk84[0] = 0;
    unk84[1] = 0;
    unk84[2] = 0;
    unk84[3] = 0;
    unk84[4] = 0;
    unk84[5] = 0;
    unk84[6] = 0;
    unk84[7] = 0;
    unk84[8] = 0;
    unk84[9] = 0;
}

phInterface::~phInterface() {
    reinterpret_cast<hkArray<phIKController*>*>(&m_ikControllers)->~hkArray();
    reinterpret_cast<hkArray<ph2ndaryController*>*>(&m_2ndaryControllers)->~hkArray();
    if (m_flags40) {
        s_instance = nullptr;
    }
}

void phInterface::deleteInstance() {
    if (lbl_8049DEC8[0] != nullptr) {
        if (m_2ndaryControllers.m_size != 0) {
            if (m_2ndaryControllers.mustDeallocate()) {
                hkThreadMemory::s_instance->deallocateChunk(m_2ndaryControllers.m_data,
                                                            m_2ndaryControllers.m_capacityAndFlags << 2, 0x15);
            }
            m_2ndaryControllers.m_data = nullptr;
            m_2ndaryControllers.m_size = 0;
            m_2ndaryControllers.m_capacityAndFlags =
                (m_2ndaryControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                hkArrayBase::DONT_DEALLOCATE_FLAG;
        }
        if (m_ikControllers.m_size != 0) {
            if (m_ikControllers.mustDeallocate()) {
                hkThreadMemory::s_instance->deallocateChunk(m_ikControllers.m_data,
                                                            m_ikControllers.m_capacityAndFlags << 2, 0x15);
            }
            m_ikControllers.m_data = nullptr;
            m_ikControllers.m_size = 0;
            m_ikControllers.m_capacityAndFlags =
                (m_ikControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                hkArrayBase::DONT_DEALLOCATE_FLAG;
        }
        lbl_8049DEC8[0]->exit();
        lbl_8049DEC8[0] = nullptr;
    }
}

// Starts the Havok base system with this game's heap behind it. HYPOTHESIS: the names of the two globals (the size of the
// stack area and a copy of a physics flag).
void phInterface::init() {
    if (!m_flags40[7]) {
        m_flags40[7] = 1;
        g_hkMalloc = reinterpret_cast<void* (*)(int, int)>(sysAlloc);
        g_hkFree = gfMemFree;
        hkMemory* memory = new (Heaps::Physics) hkPoolMemory();
        unk48 = new (Heaps::Physics) hkThreadMemory(memory, 0x10);
        hkBaseSystem::init(memory, unk48, reinterpret_cast<void (*)(const char*, void*)>(errorReport), NULL);
        memory->removeReference();
        unk4C = hkMemory::s_instance->allocate(lbl_8059DC18, 1);
        unk48->setStackArea(unk4C, lbl_8059DC18);
        hkBaseSystem::initThread(unk48);
    }
    if (m_flags40[7]) {
        lbl_805A0270 = lbl_8049DEC8[0]->m_flags40[0] ? lbl_8049DEC8[0]->m_flags40[1] : 0;
    }
}

void* phInterface::sysAlloc(size_t a, size_t b) {
    return gfHeapManager::alloc((Heaps::HeapType)0xd, a + b);
}

void phInterface::gfMemFree(void* p) {
    gfHeapManager::free(p);
}

ph2ndaryController* phInterface::get2ndaryController(void* owner, int a, int b) {
    ph2ndaryController* controller = nullptr;
    if (lbl_8049DEC8[0] != nullptr) {
        u8 enabled = lbl_8049DEC8[0]->m_flags40[0] ? lbl_8049DEC8[0]->m_flags40[3] : 0;
        if (enabled && owner != nullptr) {
            controller = new (Heaps::Physics) ph2ndaryController(owner, a, b);
            static_cast<hkArray<ph2ndaryController*>*>(&lbl_8049DEC8[0]->m_2ndaryControllers)->pushBack(controller);
        }
    }
    return controller;
}

ph2ndary2Controller* phInterface::get2ndary2Controller(void* a, void* b) {
    ph2ndary2Controller* controller = nullptr;
    if (lbl_8049DEC8[0] != nullptr) {
        u8 enabled = lbl_8049DEC8[0]->m_flags40[0] ? lbl_8049DEC8[0]->m_flags40[3] : 0;
        if (enabled && a != nullptr) {
            controller = new (Heaps::Physics) ph2ndary2Controller(a, b);
        }
    }
    return controller;
}

extern u8 lbl_8059DC1C;

void phInterface::copy2ndaryMatrix(ph2ndaryController* from, ph2ndaryController* to) {
    // HYPOTHESIS: two scratch matrices that the shipped code initialises and never reads.
    nw4r::math::MTX34 zero;
    nw4r::math::MTX34Zero(&zero);
    nw4r::math::MTX34 identity;
    PSMTXIdentity(identity);
    nw4r::math::VEC3 zeroVec(0.0f, 0.0f, 0.0f);
    int count = from->m_lines.getSize();
    u8 fromCopied = from->unk55;
    u8 toCopied = to->unk55;
    for (int i = 0; i < count; i++) {
        int j = count - 1 - i;
        nw4r::math::MTX34 mtx = from->m_lines[i]->unkDC;
        to->m_lines[j]->unkDC = mtx;
        nw4r::math::VEC3 root = from->m_lines[i]->unk40;
        nw4r::math::VEC3 tip = from->m_lines[i]->unk34;
        to->m_lines[j]->unk34 = root;
        to->m_lines[j]->unk40 = tip;
        to->m_lines[j]->unk4C = root;
        to->m_lines[j]->unk58 = tip;
        to->m_lines[j]->unk28 = tip;
        to->m_lines[j]->unk1D8 = zeroVec;
        to->m_lines[j]->unk1C8 = zeroVec;
    }
    if (!fromCopied && !toCopied) {
        to->unk55 = 1;
    }
    to->m_lines[0]->unkB0 = 0.0f;
    to->unk42 = from->unk43;
    to->unk43 = from->unk43;
    from->unk57 = 5;
    if (!to->unk20 && lbl_8059DC1C) {
        to->unk0E = 1;
    }
    to->unk20 = lbl_8059DC1C;
    to->unk0E = 0;
    to->m_active = 1;
    to->unk57 = 6;
}

extern u8 lbl_8059DC1D;

// HYPOTHESIS: by-value matrix accessors of the line (the copies they leave behind show in copy2ndaryMatrix2).
static inline nw4r::math::MTX34 getLineMatrix(const ph2ndaryLine* line) {
    return line->unkDC;
}
static inline void setLineMatrix(ph2ndaryLine* line, nw4r::math::MTX34 mtx) {
    line->unkDC = mtx;
}
static inline nw4r::math::MTX34 getLineLocalMatrix(const ph2ndaryLine* line) {
    return line->unk16C;
}
static inline void setLineLocalMatrix(ph2ndaryLine* line, nw4r::math::MTX34 mtx) {
    line->unk16C = mtx;
}

// Like copy2ndaryMatrix, for lines that keep their relative matrices (unk16C): copies the posture of from's lines in
// reverse order into to, swapping each line's tip and root.
void phInterface::copy2ndaryMatrix2(ph2ndaryController* from, ph2ndaryController* to) {
    // HYPOTHESIS: a scratch matrix that the shipped code initialises and never reads.
    nw4r::math::MTX34 zero;
    nw4r::math::MTX34Zero(&zero);
    nw4r::math::MTX34 identity;
    PSMTXIdentity(identity);
    int count = from->m_lines.getSize();
    u8 fromCopied = from->unk55;
    u8 toCopied = to->unk55;
    for (int i = 0; i < count; i++) {
        int j = count - 1 - i;
        setLineMatrix(to->m_lines[j], getLineMatrix(from->m_lines[i]));
        if (i == 0) {
            setLineLocalMatrix(to->m_lines[0], identity);
        } else if (i == count - 1) {
            setLineMatrix(to->m_lines[1], getLineMatrix(to->m_lines[0]));
        } else {
            setLineLocalMatrix(to->m_lines[count - i], getLineLocalMatrix(from->m_lines[i]));
        }
        nw4r::math::VEC3 root = from->m_lines[i]->unk40;
        nw4r::math::VEC3 tip = from->m_lines[i]->unk34;
        to->m_lines[j]->unk34 = root;
        to->m_lines[j]->unk40 = tip;
        to->m_lines[j]->unk28 = tip;
    }
    if (!fromCopied && !toCopied) {
        to->unk55 = 1;
    }
    to->m_lines[0]->unkB0 = 0.0f;
    from->unk57 = 5;
    u8 limit = from->unk43;
    if (!to->unk20 && lbl_8059DC1D) {
        to->unk0E = 1;
    }
    to->unk20 = lbl_8059DC1D;
    to->unk0E = 0;
    to->m_active = 1;
    to->unk42 = limit;
    to->unk43 = limit;
    to->unk57 = 6;
}

hkArray<ph2ndaryController*>* phInterface::getArray2ndaryController() {
    return static_cast<hkArray<ph2ndaryController*>*>(&m_2ndaryControllers);
}

hkArray<phIKController*>* phInterface::getArrayIKController() {
    return static_cast<hkArray<phIKController*>*>(&m_ikControllers);
}

void phInterface::delete2ndaryController() {
    hkArray<ph2ndaryController*>* controllers = static_cast<hkArray<ph2ndaryController*>*>(&m_2ndaryControllers);
    if (controllers->getSize() == 0) {
        if (controllers->mustDeallocate()) {
            hkThreadMemory::s_instance->deallocateChunk(controllers->m_data,
                                                        (controllers->m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
        }
        controllers->m_data = nullptr;
        controllers->m_size = 0;
        controllers->m_capacityAndFlags =
            (controllers->m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) | hkArrayBase::DONT_DEALLOCATE_FLAG;
    }
}

void phInterface::renderDebug() {
    for (int i = 0; i < m_2ndaryControllers.m_size; i++) {
        ((ph2ndaryController**)m_2ndaryControllers.m_data)[i]->draw();
    }
}

void phInterface::notifiAllEndCalcWorldTimingC() {
}

void phInterface::errorReport(const char* msg) {
    OSReport("[physics]:%s", msg);
}

ph2ndaryWorld* phInterface::create2ndaryWorld() {
    if (m_worldFlag && m_2ndaryWorld == nullptr) {
        m_2ndaryWorld = new (Heaps::Physics) ph2ndaryWorld();
    }
}

void phInterface::delete2ndaryWorld() {
    if (m_2ndaryWorld != nullptr && m_2ndaryControllers.m_size == 0) {
        delete m_2ndaryWorld;
        m_2ndaryWorld = nullptr;
    }
}

void phInterface::removeHavokSystem() {
    if (m_worldFlag) {
        unk78 = 1;
        if (m_2ndaryControllers.m_size == 0) {
            if (m_2ndaryControllers.mustDeallocate()) {
                hkThreadMemory::s_instance->deallocateChunk(m_2ndaryControllers.m_data,
                    m_2ndaryControllers.m_capacityAndFlags << 2, 0x15);
            }
            m_2ndaryControllers.m_data = nullptr;
            m_2ndaryControllers.m_size = 0;
            m_2ndaryControllers.m_capacityAndFlags =
                (m_2ndaryControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                hkArrayBase::DONT_DEALLOCATE_FLAG;
        }
        if (m_ikControllers.m_size == 0) {
            if (m_ikControllers.mustDeallocate()) {
                hkThreadMemory::s_instance->deallocateChunk(m_ikControllers.m_data,
                    m_ikControllers.m_capacityAndFlags << 2, 0x15);
            }
            m_ikControllers.m_data = nullptr;
            m_ikControllers.m_size = 0;
            m_ikControllers.m_capacityAndFlags =
                (m_ikControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                hkArrayBase::DONT_DEALLOCATE_FLAG;
        }
        delete2ndaryWorld();
    } else if (unk78) {
        if (unk54 != nullptr) {
            unk54->removeReference();
            unk54 = nullptr;
        }
        delete2ndaryWorld();
        unk78 = 0;
    }
    if (unk54 != nullptr) {
        unk54->removeReference();
        unk54 = nullptr;
    }
    unk48->setStackArea(nullptr, 0);
    hkMemory::s_instance->deallocate(unk4C);
    unk48->removeReference();
    hkBaseSystem::quit();
    m_flags40[7] = 0;
}

// TODO: clean up: the world info is built in a raw buffer through the ctor symbol because the target never runs
// ~hkWorldCinfo (the original's dtor is presumably inline and empty; ours is declared out of line in hkWorldCinfo.h).
// Creates the Havok world on the first frame the physics is enabled: gravity -98 along y, a 2000 broad phase,
// border objects left alone, the capsule agents and a constrained-system filter over a group filter.
void phInterface::initialize() {
    if (m_worldFlag) {
        for (int i = 0; i < m_2ndaryControllers.m_size; i++) {
            ((ph2ndaryController**)m_2ndaryControllers.m_data)[i]->processDefault();
        }
        if (m_worldFlag && unk54 == NULL) {
            char buffer[sizeof(hkWorldCinfo)] __attribute__((aligned(16)));
            __ct__12hkWorldCinfoFv(buffer);
            ((hkWorldCinfo*)buffer)->setupSolverInfo(hkWorldCinfo::SOLVER_TYPE_4ITERS_MEDIUM);
            hkVector4 gravity;
            gravity.set(0.0f, -98.0f, 0.0f, 0.0f);
            ((hkWorldCinfo*)buffer)->m_gravity = gravity;
            ((hkWorldCinfo*)buffer)->setBroadPhaseWorldSize(2000.0f);
            ((hkWorldCinfo*)buffer)->m_broadPhaseBorderBehaviour = hkWorldCinfo::BROADPHASE_BORDER_DO_NOTHING;
            ((hkWorldCinfo*)buffer)->m_collisionTolerance = 1.0f;
            unk54 = new hkWorld(*(hkWorldCinfo*)buffer, 40000);
            hkCapsuleTriangleAgent::registerAgent(unk54->m_collisionDispatcher);
            hkCapsuleCapsuleAgent::registerAgent(unk54->m_collisionDispatcher);
            hkConstrainedSystemFilter* systemFilter = new hkConstrainedSystemFilter(nullptr);
            fn_802EFD3C(unk54, systemFilter, true, 0, 1);
            systemFilter->removeReference();
            hkGroupFilter* groupFilter = new hkGroupFilter();
            fn_802EFD3C(unk54, groupFilter, true, 0, 1);
            groupFilter->removeReference();
        }
    }
}

void phInterface::processDefault() {
    if (m_worldFlag) {
        if (m_worldFlag) {
            unk78 = 1;
            if (m_2ndaryControllers.m_size == 0) {
                if (m_2ndaryControllers.mustDeallocate()) {
                    hkThreadMemory::s_instance->deallocateChunk(m_2ndaryControllers.m_data,
                        m_2ndaryControllers.m_capacityAndFlags << 2, 0x15);
                }
                m_2ndaryControllers.m_data = nullptr;
                m_2ndaryControllers.m_size = 0;
                m_2ndaryControllers.m_capacityAndFlags =
                    (m_2ndaryControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                    hkArrayBase::DONT_DEALLOCATE_FLAG;
            }
            if (m_ikControllers.m_size == 0) {
                if (m_ikControllers.mustDeallocate()) {
                    hkThreadMemory::s_instance->deallocateChunk(m_ikControllers.m_data,
                        m_ikControllers.m_capacityAndFlags << 2, 0x15);
                }
                m_ikControllers.m_data = nullptr;
                m_ikControllers.m_size = 0;
                m_ikControllers.m_capacityAndFlags =
                    (m_ikControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                    hkArrayBase::DONT_DEALLOCATE_FLAG;
            }
            delete2ndaryWorld();
        } else if (unk78) {
            if (unk54 != nullptr) {
                unk54->removeReference();
                unk54 = nullptr;
            }
            delete2ndaryWorld();
            unk78 = 0;
        }
        initialize();
        if (m_worldFlag) {
            unk78 = 1;
            if (m_2ndaryControllers.m_size == 0) {
                if (m_2ndaryControllers.mustDeallocate()) {
                    hkThreadMemory::s_instance->deallocateChunk(m_2ndaryControllers.m_data,
                        m_2ndaryControllers.m_capacityAndFlags << 2, 0x15);
                }
                m_2ndaryControllers.m_data = nullptr;
                m_2ndaryControllers.m_size = 0;
                m_2ndaryControllers.m_capacityAndFlags =
                    (m_2ndaryControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                    hkArrayBase::DONT_DEALLOCATE_FLAG;
            }
            if (m_ikControllers.m_size == 0) {
                if (m_ikControllers.mustDeallocate()) {
                    hkThreadMemory::s_instance->deallocateChunk(m_ikControllers.m_data,
                        m_ikControllers.m_capacityAndFlags << 2, 0x15);
                }
                m_ikControllers.m_data = nullptr;
                m_ikControllers.m_size = 0;
                m_ikControllers.m_capacityAndFlags =
                    (m_ikControllers.m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG) |
                    hkArrayBase::DONT_DEALLOCATE_FLAG;
            }
            delete2ndaryWorld();
        } else if (unk78) {
            if (unk54 != nullptr) {
                unk54->removeReference();
                unk54 = nullptr;
            }
            delete2ndaryWorld();
            unk78 = 0;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_8009A1E0 {
extern "C" void deallocateChunk__14hkThreadMemoryFPvii(void*, void*, unsigned int, int);
extern "C" void __dt__6gfTaskFv(void*, int);
extern "C" void __dl__FPv(void*);

extern void* lbl_805A0EC8;
extern void* lbl_8049DEC8[3];

struct Array {
    void* data;
    int size;
    unsigned int raw;

    unsigned int rawValue() const {
        return raw;
    }
};

struct Object {
    char pad[0x60];
    Array a;
    Array b;
};

// TODO: clean up, give variables real names
extern "C" Object* fn_8009A1E0(Object* self, int flag) {
    if (self) {
        if ((unsigned int)self + 0x6c != 0 && !(self->b.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(lbl_805A0EC8, self->b.data, self->b.rawValue() << 2, 0x15);
        }
        if ((unsigned int)self + 0x60 != 0 && !(self->a.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(lbl_805A0EC8, self->a.data, self->a.rawValue() << 2, 0x15);
        }
        if ((unsigned int)self + 0x40 != 0) {
            lbl_8049DEC8[0] = 0;
        }
        __dt__6gfTaskFv(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_8009B238 {
struct Vec {
    void** data;
    int size;
    unsigned int capacity;
    void push(void* value);
};
struct Manager {
    unsigned char pad[0x40];
    unsigned char active;
    unsigned char pad41[3];
    unsigned char enabled;
    unsigned char pad45[0x27];
    Vec objects;
};
extern "C" Manager* lbl_8049DEC8[];
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* fn_800966EC(void*, void*);
extern "C" void _reserveMore__11hkArrayUtilFP11hkArrayBasei(Vec*, int);
// TODO: clean up, give variables real names
inline void Vec::push(void* value) {
    if (size == (int)(capacity & 0x3FFFFFFF))
        _reserveMore__11hkArrayUtilFP11hkArrayBasei(this, 4);
    data[size++] = value;
}
// TODO: clean up, give variables real names
extern "C" void* fn_8009B238(void* arg) {
    if (lbl_8049DEC8[0]) {
        unsigned char enabled = lbl_8049DEC8[0]->active ? lbl_8049DEC8[0]->enabled : 0;
        if (enabled && lbl_8049DEC8[0] && arg) {
            void* obj = __nw__FUlQ25Heaps8HeapType(0x20, 0xD);
            if (obj)
                obj = fn_800966EC(obj, arg);
            if (obj) {
                lbl_8049DEC8[0]->objects.push(obj);
                return obj;
            }
        }
    }
    return 0;
}
}


// Havok translation unit hkAgent1nMachine.o (main.dol 0x802FC6AC-0x802FEDA0): the stream of child agents behind the 1-n
// agents (list, convex list and MOPP stream agent). Functions in address order:
//   0x802FC6AC   376  hkAgent1nMachine_Destroy
//   0x802FC824   356  hkAgent1nMachine_InvalidateTim
//   0x802FC988   396  hkAgent1nMachine_WarpTime
//   0x802FCB14   152  hkAgent1nMachine_Create
//   0x802FCBAC   232  hkAgent1nMachine_initInputAtTime
//   0x802FCC94    92  hkAgent1nMachine_flipInput
//   0x802FCCF0  4120  hkAgent1nMachine_Process
//   0x802FDD08  2232  hkAgent1nMachine_Weld
//   0x802FE5C0   956  hkAgent1nMachine_VisitAllAgents
//   0x802FE97C   216  hkAgent1nMachine_UpdateShapeCollectionFilterVisitor
//   0x802FEA54    12  hkAgent1nMachine_UpdateShapeCollectionFilter
//   0x802FEA60   232  calc1nStatistics              (hkAgentMachineUtil.o, see below)
//   0x802FEB48   392  calcNnStatistics              (hkAgentMachineUtil.o)
//   0x802FECD0   208  calcNnStatisticsContactMgrsOnly (hkAgentMachineUtil.o)

// BYTES: expandAt moves the tail with the const-count helper (the loop reuses the start index register).
#define HK_ARRAY_EXPAND_AT_COPY_BACKWARDS
// BYTES: the lane form of the contact flips (hkVector4::setNeg3).
#define HK_SYMMETRIC_FLIP_BY_LANES
// The callers' prototype of hkAgent1nMachine_Process takes the output as void*; it is defined here with its real type.
#define HK_AGENT1N_MACHINE_DEFINES_PROCESS
#include <havok/hkAgent1nTrack.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkCdBody.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkConvexShape.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkShapeCollection.h>
#include <havok/hkShapeType.h>
#include <havok/hkStatisticsCollector.h>
#include <havok/hkString.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkThreadMemory.h>

// One agent sector of an hkAgent1nTrack (0x200 bytes, class 0x1D): used byte count, then the agent entries.
struct hkAgent1nSector {
    int m_bytesAllocated; // 0x00
    int m_pad[3];         // 0x04
    u8 m_data[0x1F0];     // 0x10

    hkAgent1nSector() : m_bytesAllocated(0) {}
    static void* operator new(unsigned long) { return hkThreadMemory::s_instance->allocateChunk(0x200, 0x1D); }
    hkAgentEntry* getBegin() { return (hkAgentEntry*)m_data; }
    hkAgentEntry* getEnd() { return (hkAgentEntry*)(m_data + m_bytesAllocated); }
};

// Stream commands of the agent entries (the same values as hkAgentNnStreamCommand; a FLIP command runs its agent with
// the two bodies swapped, a TIM command keeps a separating plane between the entry's header and its agent data).
// HYPOTHESIS: the names.
enum hkAgent1nStreamCommand {
    HK_AGENT1N_STREAM_NULL = 0,
    HK_AGENT1N_STREAM_END = 1,
    HK_AGENT1N_STREAM_CALL = 2,
    HK_AGENT1N_STREAM_CALL_FLIPPED = 3,
    HK_AGENT1N_STREAM_CALL_WITH_TIM = 4,
    HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED = 5,
    HK_AGENT1N_STREAM_CALL_AGENT = 6,
};

// Agent entries of a 1n track: the common header and the child's shape key; with time-of-impact information also the
// separating plane. The agent data follows the entry. HYPOTHESIS: the names.
struct hkAgent1nMachineEntry : hkAgentEntry {
    u32 m_shapeKey; // 0x08
    u32 unkC;       // 0x0C not identified
};
struct hkAgent1nMachineTimEntry : hkAgentEntry {
    u32 m_shapeKey;                  // 0x08
    hkReal m_timeOfSeparatingNormal; // 0x0C
    hkVector4 m_separatingNormal;    // 0x10
};

// The agent3 functions of the dispatcher's table as this machine calls them. HYPOTHESIS: the parameter names.
typedef hkAgentEntry* (*hkAgent3CreateFunc)(const hkAgent3Input& input, hkAgentEntry* entry, void* agentData);
typedef void (*hkAgent3DestroyFunc)(hkAgentEntry* entry, void* agentData, hkContactMgr* mgr);
typedef hkAgentEntry* (*hkAgent3CleanupFunc)(hkAgentEntry* entry, void* agentData, hkContactMgr* mgr);
typedef void (*hkAgent3RemovePointFunc)(hkAgentEntry* entry, void* agentData, u16 contactPointId);
typedef void (*hkAgent3CommitPotentialFunc)(hkAgentEntry* entry, void* agentData, u16 contactPointId);
typedef void (*hkAgent3CreateZombieFunc)(hkAgentEntry* entry, void* agentData, u16 contactPointId);
typedef void (*hkAgent3InvalidateTimFunc)(hkAgentEntry* entry, void* agentData, hkCollisionInput& input);
typedef void (*hkAgent3WarpTimeFunc)(hkAgentEntry* entry, void* agentData, hkCollisionInput& input, hkReal oldTime,
                                     hkReal newTime);
typedef void (*hkAgent3SepNormalFunc)(const hkAgent3Input& input, void* agentData, hkVector4& separatingNormalOut);
typedef hkAgentEntry* (*hkAgent3ProcessFunc)(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData,
                                             hkVector4* separatingNormal, hkProcessCollisionOutput& output);

// hkAgent1nMachine_Destroy (map name): destroys every agent of the track, frees each sector after its last entry and
// finally the sector directory.
extern "C" void fn_802FC6AC(hkAgent1nTrack& track, hkCollisionDispatcher* dispatcher, hkContactMgr* mgr) {
    hkAgent1nSector* sector = (hkAgent1nSector*)track.m_sectors[0].m_sector;
    int i = 1;
    hkAgentEntry* entry = sector->getBegin();
    hkAgentEntry* end = sector->getEnd();
    for (;;) {
        hkAgentEntry* e = entry;
        void* agentData;
        switch (e->unk0) {
        case HK_AGENT1N_STREAM_CALL:
        case HK_AGENT1N_STREAM_CALL_FLIPPED:
        case HK_AGENT1N_STREAM_CALL_AGENT:
            agentData = hkAddByteOffset((void*)entry, 0x10);
            entry = hkAddByteOffset(entry, entry->unk3);
            ((hkAgent3DestroyFunc)dispatcher->m_agent3Func[e->unk1].m_destroyFunc)(e, agentData, mgr);
            break;
        case HK_AGENT1N_STREAM_CALL_WITH_TIM:
        case HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED:
            agentData = hkAddByteOffset((void*)entry, 0x20);
            entry = hkAddByteOffset(entry, entry->unk3);
            ((hkAgent3DestroyFunc)dispatcher->m_agent3Func[e->unk1].m_destroyFunc)(e, agentData, mgr);
            break;
        case HK_AGENT1N_STREAM_END:
            goto done;
        case HK_AGENT1N_STREAM_NULL:
            entry = hkAddByteOffset(entry, entry->unk3);
            break;
        }
        if (entry >= end) {
            hkThreadMemory::s_instance->deallocateChunk(sector, 0x200, 0x1D);
            sector = (hkAgent1nSector*)track.m_sectors[i++].m_sector;
            entry = sector->getBegin();
            end = sector->getEnd();
        }
    }
done:
    hkThreadMemory::s_instance->deallocateChunk(sector, 0x200, 0x1D);
    track.m_sectors.clearAndDeallocate();
}

// hkAgent1nMachine_InvalidateTim (map name): walks the track; the agents with time-of-impact information get their
// separating plane reset before the agent's invalidateTim function runs.
extern "C" void fn_802FC824(hkAgent1nTrack& track, hkCollisionInput& input) {
    hkAgent1nSector* sector = (hkAgent1nSector*)track.m_sectors[0].m_sector;
    hkAgentEntry* entry = sector->getBegin();
    hkAgentEntry* end = sector->getEnd();
    int i = 1;
    for (;;) {
        hkAgentEntry* e = entry;
        void* agentData;
        switch (e->unk0) {
        case HK_AGENT1N_STREAM_CALL:
        case HK_AGENT1N_STREAM_CALL_FLIPPED:
        case HK_AGENT1N_STREAM_CALL_AGENT: {
            agentData = hkAddByteOffset((void*)entry, 0x10);
            entry = hkAddByteOffset(entry, entry->unk3);
            hkCollisionDispatcher* dispatcher = input.m_dispatcher;
            hkAgent3InvalidateTimFunc invalidateTim =
                (hkAgent3InvalidateTimFunc)dispatcher->m_agent3Func[e->unk1].m_invalidateTimFunc;
            if (invalidateTim != 0) {
                invalidateTim(e, agentData, input);
            }
            break;
        }
        case HK_AGENT1N_STREAM_CALL_WITH_TIM:
        case HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED: {
            hkAgent1nMachineTimEntry* tim = (hkAgent1nMachineTimEntry*)e;
            // BYTES: an hkSimdReal; a value of that type turns copy propagation off for the function, as in the target.
            hkSimdReal invalidTime = -1.0f;
            tim->m_timeOfSeparatingNormal = invalidTime;
            agentData = hkAddByteOffset((void*)entry, 0x20);
            tim->m_separatingNormal.setZero4();
            entry = hkAddByteOffset(entry, entry->unk3);
            hkCollisionDispatcher* dispatcher = input.m_dispatcher;
            hkAgent3InvalidateTimFunc invalidateTim =
                (hkAgent3InvalidateTimFunc)dispatcher->m_agent3Func[e->unk1].m_invalidateTimFunc;
            if (invalidateTim != 0) {
                invalidateTim(e, agentData, input);
            }
            break;
        }
        case HK_AGENT1N_STREAM_END:
            goto done;
        case HK_AGENT1N_STREAM_NULL:
            entry = hkAddByteOffset(entry, entry->unk3);
            break;
        }
        if (entry >= end) {
            sector = (hkAgent1nSector*)track.m_sectors[i].m_sector;
            i++;
            entry = sector->getBegin();
            end = sector->getEnd();
        }
    }
done:
    return;
}

// hkAgent1nMachine_WarpTime (map name): moves the agents from oldTime to newTime; a separating plane that was not valid
// at oldTime is invalidated.
extern "C" void fn_802FC988(hkAgent1nTrack& track, hkReal oldTime, hkReal newTime, hkCollisionInput& input) {
    hkAgent1nSector* sector = (hkAgent1nSector*)track.m_sectors[0].m_sector;
    hkAgentEntry* entry = sector->getBegin();
    hkAgentEntry* end = sector->getEnd();
    int i = 1;
    for (;;) {
        hkAgentEntry* e = entry;
        void* agentData;
        switch (e->unk0) {
        case HK_AGENT1N_STREAM_CALL:
        case HK_AGENT1N_STREAM_CALL_FLIPPED:
        case HK_AGENT1N_STREAM_CALL_AGENT: {
            agentData = hkAddByteOffset((void*)entry, 0x10);
            entry = hkAddByteOffset(entry, entry->unk3);
            hkAgent3WarpTimeFunc warpTime =
                (hkAgent3WarpTimeFunc)input.m_dispatcher->m_agent3Func[e->unk1].m_warpTimeFunc;
            if (warpTime != 0) {
                warpTime(e, agentData, input, oldTime, newTime);
            }
            break;
        }
        case HK_AGENT1N_STREAM_CALL_WITH_TIM:
        case HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED: {
            hkAgent1nMachineTimEntry* tim = (hkAgent1nMachineTimEntry*)e;
            agentData = hkAddByteOffset((void*)entry, 0x20);
            if (tim->m_timeOfSeparatingNormal == oldTime) {
                tim->m_timeOfSeparatingNormal = newTime;
            } else {
                tim->m_timeOfSeparatingNormal = -1.0f;
            }
            entry = hkAddByteOffset(entry, entry->unk3);
            hkAgent3WarpTimeFunc warpTime =
                (hkAgent3WarpTimeFunc)input.m_dispatcher->m_agent3Func[e->unk1].m_warpTimeFunc;
            if (warpTime != 0) {
                warpTime(e, agentData, input, oldTime, newTime);
            }
            break;
        }
        case HK_AGENT1N_STREAM_END:
            goto done;
        case HK_AGENT1N_STREAM_NULL:
            entry = hkAddByteOffset(entry, entry->unk3);
            break;
        }
        if (entry >= end) {
            sector = (hkAgent1nSector*)track.m_sectors[i].m_sector;
            i++;
            entry = sector->getBegin();
            end = sector->getEnd();
        }
    }
done:
    return;
}

// hkAgent1nMachine_Create (map name): sets up an empty track: one sector that holds only the end entry, which has the
// invalid key.
extern "C" void fn_802FCB14(hkAgent1nTrack& track) {
    track.m_sectors.clear();
    track.m_sectors.expandOne();
    hkAgent1nSector* sector = new hkAgent1nSector;
    track.m_sectors[0].m_sector = sector;
    hkAgent1nMachineEntry* entry = (hkAgent1nMachineEntry*)sector->getBegin();
    entry->unk3 = 0x10;
    entry->unk0 = HK_AGENT1N_STREAM_END;
    entry->m_shapeKey = 0xFFFFFFFF;
    sector->m_bytesAllocated = 0x10;
}

// Bodies and transforms of the pair at the input's time (0xA0 bytes, on the caller's stack). HYPOTHESIS: the name.
struct hkAgent1nMachineTimTemp {
    hkCdBody m_bodyA;          // 0x00
    hkCdBody m_bodyB;          // 0x10
    hkTransform m_transformA;  // 0x20
    hkTransform m_transformB;  // 0x60
};

// BYTES: hkAgent1nMachine_Process calls these two out of line.
extern "C" void fn_802FCBAC(hkAgent3ProcessInput& in, hkAgent1nMachineTimTemp& temp, hkAgent3Input& out)
    __attribute__((never_inline));
extern "C" void fn_802FCC94(hkAgent3ProcessInput& in, hkAgent3ProcessInput& out) __attribute__((never_inline));

// hkAgent1nMachine_initInputAtTime (map name): a copy of the process input whose bodies use the transforms
// interpolated at the step's start time. BYTES: the input is not const: CodeWarrior assumes nothing writes through
// other pointers into a const-qualified object, so a const input lets it keep in.m_bodyA etc. in registers across
// the stores into temp/out, which the target does not do.
// TODO: clean up (key/shape locals give the target's two loads before the two stores)
extern "C" void fn_802FCBAC(hkAgent3ProcessInput& in, hkAgent1nMachineTimTemp& temp, hkAgent3Input& out) {
    hkSweptTransformUtil::lerp2(in.m_bodyA->getMotionState()->m_sweptTransform, in.m_input->m_stepInfo.m_startTime,
                                temp.m_transformA);
    hkSweptTransformUtil::lerp2(in.m_bodyB->getMotionState()->m_sweptTransform, in.m_input->m_stepInfo.m_startTime,
                                temp.m_transformB);
    out.m_bodyA = &temp.m_bodyA;
    out.m_bodyB = &temp.m_bodyB;
    out.m_contactMgr = in.m_contactMgr;
    out.m_input = in.m_input;
    u32 key = in.m_bodyA->m_shapeKey;
    hkShape* shape = in.m_bodyA->m_shape;
    temp.m_bodyA.m_shape = shape;
    temp.m_bodyA.m_shapeKey = key;
    new (&temp.m_bodyA) hkCdBody(in.m_bodyA, &temp.m_transformA);
    new (&temp.m_bodyB) hkCdBody(in.m_bodyB, &temp.m_transformB);
    out.m_aTb.setMulInverseMul(temp.m_transformA, temp.m_transformB);
}

// hkAgent1nMachine_flipInput (map name): the process input with the two bodies swapped.
extern "C" void fn_802FCC94(hkAgent3ProcessInput& in, hkAgent3ProcessInput& out) {
    out.m_bodyA = in.m_bodyB;
    out.m_bodyB = in.m_bodyA;
    out.m_input = in.m_input;
    out.m_contactMgr = in.m_contactMgr;
    out.m_linearTimInfo(0) = -in.m_linearTimInfo(0);
    out.m_linearTimInfo(1) = -in.m_linearTimInfo(1);
    out.m_linearTimInfo(2) = -in.m_linearTimInfo(2);
    out.m_linearTimInfo(3) = in.m_linearTimInfo(3);
    out.m_aTb.setInverse(in.m_aTb);
}

// Monitor value command (8 bytes: the "Mi" name and the value), as in hkAgentNnMachine. HYPOTHESIS: the Havok macro name.
struct hkAgent1nMonitorValueCommand {
    const char* m_name; // 0x00
    hkReal m_value;     // 0x04
};
#define HK_MONITOR_ADD_VALUE(NAME, VALUE)                                                    \
    {                                                                                        \
        hkMonitorStream& mStream = hkMonitorStream::getInstance();                           \
        char* limit = mStream.unkC;                                                          \
        if (hkBool(mStream.unk4 < limit)) {                                                  \
            hkAgent1nMonitorValueCommand* h = (hkAgent1nMonitorValueCommand*)mStream.unk4;   \
            h->m_name = "Mi" NAME;                                                           \
            h->m_value = VALUE;                                                              \
            mStream.unk4 = (char*)(h + 1);                                                   \
        }                                                                                    \
    }

// MATCH-ONLY: hkGskCache::flip() with the id declared first, for the register order of hkAgent1nMachine_Process (the
// symmetric processCollision wrappers match with the member).
static inline void flipCache(hkGskCache& c) {
    u16 id;
    s8 t = c.unkA;
    c.unkA = c.unkB;
    c.unkB = t;
    t = c.m_dimA;
    c.m_dimA = c.m_dimB;
    c.m_dimB = t;
    int last = c.m_dimA + c.m_dimB - 1;
    id = c.m_vertices[0];
    c.m_vertices[0] = c.m_vertices[last];
    c.m_vertices[last] = id;
    if ((c.m_dimA & c.m_dimB) == 2) {
        id = c.m_vertices[1];
        c.m_vertices[1] = c.m_vertices[2];
        c.m_vertices[2] = id;
    }
}

// The agent type registered for the shape types of the pair; the predictive table when the input asks for it.
static inline int getAgent3Type(hkCollisionDispatcher* dispatcher, int typeA, int typeB, hkBool createPredictive) {
    if (createPredictive) {
        return ((u8(*)[32])dispatcher->m_lookup1294)[typeA][typeB];
    }
    return ((u8(*)[32])dispatcher->m_lookupE94)[typeA][typeB];
}

// hkAgent1nMachine_Weld, below.
extern "C" void fn_802FDD08(hkAgent3ProcessInput& input, const hkShapeCollection& collection,
                            hkProcessCollisionOutput& output);

// hkAgent1nMachine_Process (map name): streams the track's agents from the old sectors into new ones. Without a hit list
// every agent runs; with one (sorted child keys) agents whose key is gone are destroyed and new keys get an agent.
// Agents with time-of-impact information are skipped while the plane kept from the last step still separates the
// bodies. Unless the collection disables welding, the agents report their new contact points as potential contacts in a
// local buffer and hkAgent1nMachine_Weld decides which of them become contact points.
extern "C" void fn_802FCCF0(hkAgent1nTrack& track, hkAgent3ProcessInput& input, const hkShapeCollection& collection,
                            const u32* hitList, int numHits, hkProcessCollisionOutput& output) {
    hkProcessCollisionOutput::PotentialInfo potentialContacts;
    hkProcessCollisionOutput::PotentialInfo* oldPotentialContacts = output.m_potentialContacts;
    if (!oldPotentialContacts && !(bool)collection.m_disableWelding) {
        potentialContacts.m_firstFreePotentialContact = &potentialContacts.m_potentialContacts[0];
        potentialContacts.m_firstFreeRepresentativeContact = &potentialContacts.m_representativeContacts[0];
        output.m_potentialContacts = &potentialContacts;
    } else {
        output.m_potentialContacts = 0;
    }

    hkShapeContainer::ShapeBuffer shapeBuffer;
    hkCollisionDispatcher* dispatcher = input.m_input->m_dispatcher;
    hkCdBody bodyB(input.m_bodyB);
    input.m_bodyB = &bodyB;
    int numTim = 0;

    hkAgent1nSector* readSector = (hkAgent1nSector*)track.m_sectors[0].m_sector;
    hkAgent1nMachineTimEntry* readEntry = (hkAgent1nMachineTimEntry*)readSector->getBegin();
    hkAgent1nMachineTimEntry* readEnd = (hkAgent1nMachineTimEntry*)readSector->getEnd();
    int nextReadSectorIndex = 1;
    int numWrittenSectors = 0;
    hkAgent1nSector* writeSector = new hkAgent1nSector;
    hkAgent1nMachineTimEntry* writeEntry = (hkAgent1nMachineTimEntry*)writeSector->getBegin();

    hkAgent1nMachineTimTemp timTemp;
    hkAgent1nMachineTimTemp timTempFlipped;
    hkAgent3Input inputAtT0;
    hkAgent3Input inputAtT0Flipped;
    bool isTimInitialized = false;
    bool isTimFlippedInitialized = false;

    for (;;) {
        u32 key;
        if (hitList == 0) {
            hkString::memCpy16(writeEntry, readEntry, readEntry->unk3 >> 4);
            key = readEntry->m_shapeKey;
            readEntry = hkAddByteOffset(readEntry, readEntry->unk3);
        } else {
            key = *hitList;
            if (readEntry->m_shapeKey == key) {
                hkString::memCpy16(writeEntry, readEntry, readEntry->unk3 >> 4);
                hitList++;
                readEntry = hkAddByteOffset(readEntry, readEntry->unk3);
            } else if (readEntry->m_shapeKey < key) {
                // The key is no longer in the hit list.
                // MATCH-ONLY: the block ends before the goto; a jump out of a scope with locals changes the register
                // allocation of the whole function.
                {
                    void* agentData;
                    if ((readEntry->unk0 & 0xE) == 4) {
                        agentData = hkAddByteOffset((void*)readEntry, 0x20);
                    } else {
                        agentData = hkAddByteOffset((void*)readEntry, 0x10);
                    }
                    hkAgent1nMachineTimEntry* next = hkAddByteOffset(readEntry, readEntry->unk3);
                    ((hkAgent3DestroyFunc)dispatcher->m_agent3Func[readEntry->unk1].m_destroyFunc)(readEntry, agentData,
                                                                                                   input.m_contactMgr);
                    readEntry = next;
                }
                goto CHECK_SECTORS;
            } else {
                // A new key: an entry with the agent of the two shape types, or a null entry when the filter refuses it.
                const hkCdBody* parent = input.m_bodyB->m_parent;
                if (input.m_input->m_filter->isCollisionEnabled(*input.m_input, *input.m_bodyA, *parent, collection, key)) {
                    const hkShape* shape = collection.getChildShape(key, shapeBuffer);
                    bodyB.m_shape = (hkShape*)shape;
                    bodyB.m_shapeKey = key;
                    writeEntry->m_shapeKey = key;
                    int agentType = getAgent3Type(dispatcher, input.m_bodyA->m_shape->getType(), shape->getType(),
                                                  input.m_input->m_createPredictiveAgents);
                    writeEntry->unk1 = agentType;
                    writeEntry->m_numContactPoints = 0;
                    hkAgent3ProcessInput flippedInput;
                    hkAgent3ProcessInput* createInput = &input;
                    int flip = 0;
                    if ((int)dispatcher->m_agent3Func[agentType].unk30 == 2) {
                        createInput = &flippedInput;
                        flip = 1;
                        fn_802FCC94(input, *createInput);
                    }
                    if (dispatcher->m_agent3Func[writeEntry->unk1].m_sepNormalFunc) {
                        writeEntry->unk0 = flip + HK_AGENT1N_STREAM_CALL_WITH_TIM;
                        writeEntry->m_timeOfSeparatingNormal = -1.0f;
                        writeEntry->m_separatingNormal.setZero4();
                        hkAgentEntry* end = ((hkAgent3CreateFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_createFunc)(
                            *createInput, writeEntry, hkAddByteOffset((void*)writeEntry, 0x20));
                        writeEntry->unk3 = (char*)end - (char*)writeEntry;
                    } else {
                        writeEntry->unk0 = flip + HK_AGENT1N_STREAM_CALL;
                        hkAgentEntry* end = ((hkAgent3CreateFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_createFunc)(
                            *createInput, writeEntry, hkAddByteOffset((void*)writeEntry, 0x10));
                        writeEntry->unk3 = (char*)end - (char*)writeEntry;
                    }
                } else {
                    writeEntry->m_shapeKey = key;
                    writeEntry->unk1 = 0;
                    writeEntry->m_numContactPoints = 0;
                    writeEntry->unk0 = HK_AGENT1N_STREAM_NULL;
                    writeEntry->unk3 = 0x10;
                }
                hitList++;
            }
        }

        switch (writeEntry->unk0) {
        case HK_AGENT1N_STREAM_CALL_AGENT: {
            const hkShape* shape = collection.getChildShape(key, shapeBuffer);
            bodyB.m_shape = (hkShape*)shape;
            bodyB.m_shapeKey = key;
            hkCollisionAgent* agent = (hkCollisionAgent*)writeEntry->unk4;
            agent->processCollision(*input.m_bodyA, bodyB, *(hkProcessCollisionInput*)input.m_input, &output);
            writeEntry = hkAddByteOffset(writeEntry, 0x10);
            break;
        }
        case HK_AGENT1N_STREAM_CALL: {
            hkAgentEntry* entry = writeEntry;
            const hkShape* shape = collection.getChildShape(key, shapeBuffer);
            bodyB.m_shape = (hkShape*)shape;
            bodyB.m_shapeKey = key;
            writeEntry =
                (hkAgent1nMachineTimEntry*)((hkAgent3ProcessFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_processFunc)(
                input, writeEntry, hkAddByteOffset((void*)writeEntry, 0x10), 0, output);
            entry->unk3 = (char*)writeEntry - (char*)entry;
            break;
        }
        case HK_AGENT1N_STREAM_CALL_FLIPPED: {
            hkAgent3ProcessInput flippedInput;
            fn_802FCC94(input, flippedInput);
            hkAgentEntry* entry = writeEntry;
            const hkShape* shape = collection.getChildShape(key, shapeBuffer);
            bodyB.m_shape = (hkShape*)shape;
            bodyB.m_shapeKey = key;
            hkReal oldToi = output.m_toi.m_time;
            hkProcessCdPoint* point = output.m_firstFreeContactPoint;
            writeEntry =
                (hkAgent1nMachineTimEntry*)((hkAgent3ProcessFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_processFunc)(
                flippedInput, writeEntry, hkAddByteOffset((void*)writeEntry, 0x10), 0, output);
            entry->unk3 = (char*)writeEntry - (char*)entry;
            for (; point < output.m_firstFreeContactPoint; point++) {
                point->m_contact.flip();
            }
            if (oldToi != output.m_toi.m_time) {
                output.m_toi.m_contact.m_normal.setNeg3(output.m_toi.m_contact.m_normal);
                flipCache(output.m_toi.m_gskCache);
            }
            break;
        }
        case HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED: {
            hkAgent3ProcessInput flippedInput;
            fn_802FCC94(input, flippedInput);
            hkAgentEntry* entry = writeEntry;
            hkReal distAtT1;
            if (writeEntry->m_timeOfSeparatingNormal != flippedInput.m_input->m_stepInfo.m_startTime) {
                hkCollisionQualityInfo* quality = flippedInput.m_input->m_collisionQualityInfo;
                if (!(bool)quality->unk10) {
                    writeEntry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                    distAtT1 = 0.5f * quality->unk14[0]; // BYTES: 0.5 here, 0.1 in the unflipped case
                    writeEntry->m_separatingNormal.z = 0.0f;
                    writeEntry->m_separatingNormal.y = 0.0f;
                    writeEntry->m_separatingNormal.x = 0.0f;
                    writeEntry->m_separatingNormal.w = distAtT1;
                    goto PROCESS_FLIPPED;
                }
                HK_TIMER_BEGIN_DECL("recalcT0");
                if (!isTimFlippedInitialized) {
                    isTimFlippedInitialized = true;
                    fn_802FCBAC(flippedInput, timTempFlipped, inputAtT0Flipped);
                }
                const hkShape* shape = collection.getChildShape(key, shapeBuffer);
                timTempFlipped.m_bodyA.m_shape = (hkShape*)shape;
                timTempFlipped.m_bodyA.m_shapeKey = key;
                ((hkAgent3SepNormalFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_sepNormalFunc)(
                    inputAtT0Flipped, hkAddByteOffset((void*)writeEntry, 0x20), writeEntry->m_separatingNormal);
                HK_TIMER_END();
            }
            writeEntry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
            distAtT1 = writeEntry->m_separatingNormal.w -
                       (flippedInput.m_linearTimInfo.x * writeEntry->m_separatingNormal.x +
                        flippedInput.m_linearTimInfo.y * writeEntry->m_separatingNormal.y +
                        flippedInput.m_linearTimInfo.z * writeEntry->m_separatingNormal.z + flippedInput.m_linearTimInfo.w);
            if (distAtT1 >= flippedInput.m_input->getTolerance()) {
                writeEntry->m_separatingNormal.w = distAtT1;
                if (writeEntry->m_numContactPoints == 0) {
                    writeEntry = hkAddByteOffset(writeEntry, writeEntry->unk3);
                } else {
                    writeEntry = (hkAgent1nMachineTimEntry*)(
                        (hkAgent3CleanupFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_cleanupFunc)(
                        entry, hkAddByteOffset((void*)writeEntry, 0x20), flippedInput.m_contactMgr);
                    entry->unk3 = (char*)writeEntry - (char*)entry;
                }
                numTim++;
                break;
            }
        PROCESS_FLIPPED:
            flippedInput.m_distAtT1 = distAtT1;
            {
                const hkShape* shape = collection.getChildShape(key, shapeBuffer);
                bodyB.m_shape = (hkShape*)shape;
                bodyB.m_shapeKey = key;
                hkProcessCdPoint* point = output.m_firstFreeContactPoint;
                hkReal oldToi = output.m_toi.m_time;
                writeEntry =
                (hkAgent1nMachineTimEntry*)((hkAgent3ProcessFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_processFunc)(
                    flippedInput, entry, hkAddByteOffset((void*)writeEntry, 0x20), &writeEntry->m_separatingNormal, output);
                entry->unk3 = (char*)writeEntry - (char*)entry;
                for (; point < output.m_firstFreeContactPoint; point++) {
                    point->m_contact.flip();
                }
                if (oldToi != output.m_toi.m_time) {
                    output.m_toi.m_contact.m_normal.setNeg3(output.m_toi.m_contact.m_normal);
                    flipCache(output.m_toi.m_gskCache);
                }
            }
            break;
        }
        case HK_AGENT1N_STREAM_CALL_WITH_TIM: {
            hkAgentEntry* entry = writeEntry;
            hkReal distAtT1;
            if (writeEntry->m_timeOfSeparatingNormal != input.m_input->m_stepInfo.m_startTime) {
                hkCollisionQualityInfo* quality = input.m_input->m_collisionQualityInfo;
                if (!(bool)quality->unk10) {
                    writeEntry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                    distAtT1 = 0.1f * quality->unk14[0];
                    writeEntry->m_separatingNormal.z = 0.0f;
                    writeEntry->m_separatingNormal.y = 0.0f;
                    writeEntry->m_separatingNormal.x = 0.0f;
                    writeEntry->m_separatingNormal.w = distAtT1;
                    goto PROCESS;
                }
                HK_TIMER_BEGIN_DECL("recalcT0");
                if (!isTimInitialized) {
                    isTimInitialized = true;
                    fn_802FCBAC(input, timTemp, inputAtT0);
                }
                const hkShape* shape = collection.getChildShape(key, shapeBuffer);
                timTemp.m_bodyB.m_shape = (hkShape*)shape;
                timTemp.m_bodyB.m_shapeKey = key;
                ((hkAgent3SepNormalFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_sepNormalFunc)(
                    inputAtT0, hkAddByteOffset((void*)writeEntry, 0x20), writeEntry->m_separatingNormal);
                HK_TIMER_END();
            }
            writeEntry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
            distAtT1 = writeEntry->m_separatingNormal.w -
                       (input.m_linearTimInfo.x * writeEntry->m_separatingNormal.x +
                        input.m_linearTimInfo.y * writeEntry->m_separatingNormal.y +
                        input.m_linearTimInfo.z * writeEntry->m_separatingNormal.z + input.m_linearTimInfo.w);
            if (distAtT1 >= input.m_input->getTolerance()) {
                writeEntry->m_separatingNormal.w = distAtT1;
                if (writeEntry->m_numContactPoints == 0) {
                    writeEntry = hkAddByteOffset(writeEntry, writeEntry->unk3);
                } else {
                    writeEntry = (hkAgent1nMachineTimEntry*)(
                        (hkAgent3CleanupFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_cleanupFunc)(
                        entry, hkAddByteOffset((void*)writeEntry, 0x20), input.m_contactMgr);
                    entry->unk3 = (char*)writeEntry - (char*)entry;
                }
                numTim++;
                break;
            }
        PROCESS:
            input.m_distAtT1 = distAtT1;
            {
                const hkShape* shape = collection.getChildShape(key, shapeBuffer);
                bodyB.m_shape = (hkShape*)shape;
                bodyB.m_shapeKey = key;
                writeEntry =
                (hkAgent1nMachineTimEntry*)((hkAgent3ProcessFunc)dispatcher->m_agent3Func[writeEntry->unk1].m_processFunc)(
                    input, entry, hkAddByteOffset((void*)writeEntry, 0x20), &writeEntry->m_separatingNormal, output);
                entry->unk3 = (char*)writeEntry - (char*)entry;
            }
            break;
        }
        case HK_AGENT1N_STREAM_NULL:
            writeEntry = hkAddByteOffset(writeEntry, 0x10);
            break;
        case HK_AGENT1N_STREAM_END:
            writeEntry = hkAddByteOffset(writeEntry, 0x10);
            break;
        }

    CHECK_SECTORS:
        if (readEntry == readEnd) {
            hkThreadMemory::s_instance->deallocateChunk(readSector, 0x200, 0x1D);
            if (nextReadSectorIndex >= track.m_sectors.getSize()) {
                break;
            }
            readSector = (hkAgent1nSector*)track.m_sectors[nextReadSectorIndex++].m_sector;
            readEntry = (hkAgent1nMachineTimEntry*)readSector->getBegin();
            readEnd = (hkAgent1nMachineTimEntry*)readSector->getEnd();
        }
        // Start a new sector when the next entry might not fit (an agent can grow by up to 0x50 bytes when it runs).
        int bytesUsed = (char*)writeEntry - (char*)writeSector->getBegin();
        int entrySize = readEntry->unk3;
        if (entrySize + bytesUsed > 0x1A0) {
            writeSector->m_bytesAllocated = bytesUsed;
            if (numWrittenSectors >= nextReadSectorIndex) {
                track.m_sectors.expandAt(nextReadSectorIndex, 1);
                nextReadSectorIndex++;
            }
            track.m_sectors[numWrittenSectors].m_sector = writeSector;
            numWrittenSectors++;
            writeSector = new hkAgent1nSector;
            writeEntry = (hkAgent1nMachineTimEntry*)writeSector->getBegin();
        }
    }

    writeSector->m_bytesAllocated = (char*)writeEntry - (char*)writeSector->getBegin();
    track.m_sectors.setSize(numWrittenSectors + 1);
    track.m_sectors[numWrittenSectors].m_sector = writeSector;
    HK_MONITOR_ADD_VALUE("numTim", (hkReal)numTim);
    input.m_bodyB = bodyB.m_parent;
    if (output.m_potentialContacts &&
        output.m_potentialContacts->m_firstFreePotentialContact > &output.m_potentialContacts->m_potentialContacts[0]) {
        HK_TIMER_BEGIN("Welding");
        fn_802FDD08(input, collection, output);
        HK_TIMER_END();
    }
    output.m_potentialContacts = oldPotentialContacts;
}

// What a representative contact means for a potential contact. HYPOTHESIS: the names.
enum hkAgent1nWeldResult {
    HK_AGENT1N_WELD_KEEP = 0,     // no reason to drop the contact
    HK_AGENT1N_WELD_DROP = 1,     // the contact lies behind the representative's surface: it hits an inner edge
    HK_AGENT1N_WELD_CONFLICT = 2, // both are deep at the same spot with different normals
};

// Compares a potential contact with a representative one (the best point of another child, or an existing contact
// point when its id is set). HYPOTHESIS: the names and the reading of the tests.
// MATCH-ONLY: the shape of the locals: radiusB creates the 0.0 constant first, the three products are evaluated in
// lane order, the two heights are summed in place, and the distances are declared before the values they are used with.
static inline int checkPotentialContact(const hkProcessCdPoint& contact, const hkProcessCdPoint& representative,
                                        const hkConvexShape* shapeA, const hkCollisionQualityInfo& quality) {
    hkReal radiusB = 0.0f;
    hkVector4 diff;
    diff.setSub4(representative.m_contact.m_position, contact.m_contact.m_position);
    hkVector4 dots;
    const hkVector4& normal = contact.m_contact.m_normal;
    const hkVector4& representativeNormal = representative.m_contact.m_normal;
    hkReal dotContact = normal.dot3(diff);
    hkReal dotRepresentative = representativeNormal.dot3(diff);
    hkReal dotNormals = normal.dot3(representativeNormal);
    dots.set(dotContact, dotRepresentative, dotNormals, 0.0f);

    // Heights of each point over the other one's plane, measured on A's surface (radius * (cos - 1)).
    hkReal cosAngle = dots.z;
    hkReal contactHeight = -dots.y;
    hkReal representativeHeight = dots.x;
    contactHeight += shapeA->m_radius * (dots.z - 1.0f);
    representativeHeight += shapeA->m_radius * (dots.z - 1.0f);
    hkReal radius = shapeA->m_radius + radiusB;
    if (contactHeight > radius) {
        return HK_AGENT1N_WELD_KEEP;
    }
    // Two new points with the same normal do not disturb each other.
    if (cosAngle > 0.9999f && representative.m_contactPointId == 0xFFFF) {
        return HK_AGENT1N_WELD_KEEP;
    }
    {
        hkReal representativeDistance;
        hkReal distance;
        distance = contact.m_contact.m_normal.w;
        representativeDistance = representative.m_contact.m_normal.w;
        if (representative.m_contactPointId == 0xFFFF && cosAngle < 0.8f && contactHeight + representativeHeight < 0.1f &&
            distance + representativeDistance < 2.0f * -radius) {
            return HK_AGENT1N_WELD_CONFLICT;
        }
    }
    // A point that is deeper than the representative stays; an existing contact point needs a clear difference.
    hkReal distance, representativeDistance, tolerance;
    tolerance = 0.0f;
    if (representative.m_contactPointId != 0xFFFF) {
        tolerance = 0.05f * quality.unk0[0];
    }
    distance = contact.m_contact.m_normal.w;
    representativeDistance = representative.m_contact.m_normal.w;
    if (distance <= representativeDistance - tolerance) {
        return HK_AGENT1N_WELD_KEEP;
    }
    return HK_AGENT1N_WELD_DROP;
}

// hkGskCache.cpp (map name calculatePenetrationDepths).
extern "C" int fn_8031ED68(const hkTransform& transform, const hkConvexShape* shapeA, const hkConvexShape** shapesB,
                           int numShapes, const hkTransform& aTb, hkContactPoint** outs);

// hkAgent1nMachine_Weld (map name): turns the potential contacts of the step into contact points, without the ones that
// hit an inner edge of the collection. Points in conflict (deep at the same spot with different normals) are paired by
// the most opposite normals and their depths are computed again against both children together. In the end every
// potential contact is either committed with its contact point id or removed from its agent and from the output.
extern "C" void fn_802FDD08(hkAgent3ProcessInput& input, const hkShapeCollection& collection,
                            hkProcessCollisionOutput& output) {
    typedef hkProcessCollisionOutput::ContactRef ContactRef;
    hkShapeContainer::ShapeBuffer shapeBuffer;
    u16 contactPointIds[256];
    u16 conflicts[256];
    hkShapeContainer::ShapeBuffer shapeBuffer2;
    int numConflicts = 0;
    hkProcessCollisionOutput::PotentialInfo* info = output.m_potentialContacts;
    {
        const hkConvexShape* shapeA = (const hkConvexShape*)input.m_bodyA->m_shape;
        ContactRef* ref = &info->m_potentialContacts[0];
        int index = 0;
        for (; ref < info->m_firstFreePotentialContact; index++, ref++) {
            contactPointIds[index] = 0xFFFF;
            hkBool isConflict = false;
            hkProcessCdPoint* contact = ref->m_contactPoint;
            for (hkProcessCdPoint** rep = &info->m_representativeContacts[0]; rep < info->m_firstFreeRepresentativeContact;
                 rep++) {
                hkProcessCdPoint* representative = *rep;
                if (contact == representative) {
                    continue;
                }
                int result = checkPotentialContact(*contact, *representative, shapeA,
                                                   *input.m_input->m_collisionQualityInfo);
                if (result == HK_AGENT1N_WELD_KEEP) {
                    continue;
                }
                if (result == HK_AGENT1N_WELD_DROP) {
                    goto NEXT_CONTACT;
                }
                isConflict = true;
            }
            if (isConflict) {
                conflicts[numConflicts++] = index;
            }
            {
                ContactRef& potential = info->m_potentialContacts[index];
                hkAgent1nMachineEntry* entry = (hkAgent1nMachineEntry*)potential.m_agentEntry;
                const hkShape* shape = collection.getChildShape(entry->m_shapeKey, shapeBuffer);
                hkCdBody bodyB(input.m_bodyB);
                u32 key = entry->m_shapeKey;
                bodyB.m_shape = (hkShape*)shape;
                bodyB.m_shapeKey = key;
                u16 id = input.m_contactMgr->addContactPoint(*input.m_bodyA, bodyB, *input.m_input, output, 0,
                                                             potential.m_contactPoint->m_contact);
                contactPointIds[index] = id;
                if (id != 0xFFFF) {
                    input.m_contactMgr->reserveContactPoints(-1);
                }
            }
        NEXT_CONTACT:;
        }
    }

    {
        hkCollisionDispatcher* dispatcher = input.m_input->m_dispatcher;
        for (int i = 0; i < numConflicts; i++) {
            ContactRef& potential = info->m_potentialContacts[conflicts[i]];
            ((hkAgent3CreateZombieFunc)dispatcher->m_agent3Func[potential.m_agentEntry->unk1].m_createZombieFunc)(
                potential.m_agentEntry, potential.m_agentData, 0xFFFF);
        }
    }

    while (numConflicts >= 2) {
        HK_TIMER_BEGIN("Conflicts");
        int bestI = 0;
        int bestJ = 1;
        hkReal minDot = 2.0f;
        for (int i = 0; i < numConflicts; i++) {
            const hkVector4& normalI = info->m_potentialContacts[conflicts[i]].m_contactPoint->m_contact.m_normal;
            for (int j = i + 1; j < numConflicts; j++) {
                const hkProcessCdPoint* contactJ = info->m_potentialContacts[conflicts[j]].m_contactPoint;
                hkReal dot = normalI.dot3(contactJ->m_contact.m_normal);
                if (dot < minDot) {
                    minDot = dot;
                    bestI = i;
                    bestJ = j;
                }
            }
        }
        {
            const hkCdBody* bodyA = input.m_bodyA;
            ContactRef& refI = info->m_potentialContacts[conflicts[bestI]];
            ContactRef& refJ = info->m_potentialContacts[conflicts[bestJ]];
            hkAgent1nMachineEntry* entryI = (hkAgent1nMachineEntry*)refI.m_agentEntry;
            hkAgent1nMachineEntry* entryJ = (hkAgent1nMachineEntry*)refJ.m_agentEntry;
            const hkConvexShape* shapeA = (const hkConvexShape*)bodyA->m_shape;
            if (!(bool)input.m_input->m_dispatcher->hasAlternateType(shapeA->getType(), HK_SHAPE_CONVEX)) {
                break;
            }
            const hkConvexShape* shapeI = (const hkConvexShape*)collection.getChildShape(entryI->m_shapeKey, shapeBuffer);
            if (!(bool)input.m_input->m_dispatcher->hasAlternateType(shapeI->getType(), HK_SHAPE_CONVEX)) {
                break;
            }
            const hkConvexShape* shapeJ = (const hkConvexShape*)collection.getChildShape(entryJ->m_shapeKey, shapeBuffer2);
            if (!(bool)input.m_input->m_dispatcher->hasAlternateType(shapeJ->getType(), HK_SHAPE_CONVEX)) {
                break;
            }
            const hkConvexShape* shapes[2];
            hkContactPoint* contactPoints[2];
            shapes[0] = shapeI;
            shapes[1] = shapeJ;
            contactPoints[0] = &refI.m_contactPoint->m_contact;
            contactPoints[1] = &refJ.m_contactPoint->m_contact;
            fn_8031ED68(input.m_bodyA->getTransform(), shapeA, shapes, 2, input.m_aTb, contactPoints);
        }
        // MATCH-ONLY: one local for both moves (the timer's locals get their registers from it).
        u16 last = conflicts[--numConflicts];
        conflicts[bestJ] = last;
        last = conflicts[--numConflicts];
        conflicts[bestI] = last;
        HK_TIMER_END_DECL();
    }

    // An odd conflict without a partner is dropped.
    if (numConflicts != 0) {
        if (contactPointIds[conflicts[0]] != 0xFFFF) {
            input.m_contactMgr->removeContactPoint(contactPointIds[conflicts[0]]);
            contactPointIds[conflicts[0]] = 0xFFFF;
            input.m_contactMgr->reserveContactPoints(1);
        }
    }

    {
        hkCollisionDispatcher* dispatcher = input.m_input->m_dispatcher;
        ContactRef* ref = info->m_firstFreePotentialContact;
        for (int i = ref - &info->m_potentialContacts[0] - 1; i >= 0; i--) {
            ref--;
            u16 id = contactPointIds[i];
            if (id != 0xFFFF) {
                ((hkAgent3CommitPotentialFunc)dispatcher->m_agent3Func[ref->m_agentEntry->unk1].m_commitPotentialFunc)(
                    ref->m_agentEntry, ref->m_agentData, id);
                ref->m_contactPoint->m_contactPointId = id;
            } else {
                input.m_contactMgr->reserveContactPoints(-1);
                ((hkAgent3RemovePointFunc)dispatcher->m_agent3Func[ref->m_agentEntry->unk1].m_removePointFunc)(
                    ref->m_agentEntry, ref->m_agentData, id);
                output.m_firstFreeContactPoint--;
                *ref->m_contactPoint = *output.m_firstFreeContactPoint;
            }
        }
    }
}

// Input of the track visitors (0x18 bytes, copied for every visit), filled by the agents' updateShapeCollectionFilter.
// HYPOTHESIS: the names.
struct hkAgent1nVisitorInput {
    const hkCdBody* m_bodyA;               // 0x00
    const hkCdBody* m_bodyB;               // 0x04
    const hkShapeCollection* m_collection; // 0x08
    const hkCollisionInput* m_input;       // 0x0C
    hkContactMgr* m_contactMgr;            // 0x10
    void* unk14;                           // 0x14 not set by the callers
};
typedef hkAgentEntry* (*hkAgent1nVisitor)(hkAgent1nVisitorInput& vin, hkAgentEntry* entry, void* agentData);

// hkAgent1nMachine_VisitAllAgents (map name): copies every agent of the track into fresh sectors (reusing the
// emptied read sectors), lets the visitor process or drop it there, and rebuilds the sector directory.
extern "C" void fn_802FE5C0(hkAgent1nTrack& track, hkAgent1nVisitorInput& vin, hkAgent1nVisitor visitor) {
    hkArray<hkAgent1nTrack::SectorDirEntry>& sectors = track.m_sectors;
    hkAgent1nSector* readSector = (hkAgent1nSector*)sectors[0].m_sector;
    hkAgentEntry* readEntry = readSector->getBegin();
    hkAgentEntry* readEnd = readSector->getEnd();
    int nextReadSectorIndex = 1;
    int numWrittenSectors = 0;
    hkAgent1nSector* sectorToFree = 0;
    hkAgent1nSector* writeSector = new hkAgent1nSector;
    hkAgentEntry* writeEntry = writeSector->getBegin();

    for (;;) {
        hkString::memCpy16(writeEntry, readEntry, readEntry->unk3 >> 4);
        readEntry = hkAddByteOffset(readEntry, readEntry->unk3);
        int dataOffset = 0x10;
        hkAgent1nVisitorInput input = vin;
        switch (writeEntry->unk0) {
        case HK_AGENT1N_STREAM_CALL_WITH_TIM:
        case HK_AGENT1N_STREAM_CALL_WITH_TIM_FLIPPED:
            dataOffset = 0x20;
        case HK_AGENT1N_STREAM_CALL:
        case HK_AGENT1N_STREAM_CALL_FLIPPED:
        case HK_AGENT1N_STREAM_CALL_AGENT:
            writeEntry = visitor(input, writeEntry, hkAddByteOffset(writeEntry, dataOffset));
            break;
        case HK_AGENT1N_STREAM_END:
            writeEntry = hkAddByteOffset(writeEntry, 0x10);
            break;
        }
        if (readEntry == readEnd) {
            if (sectorToFree) {
                hkThreadMemory::s_instance->deallocateChunk(sectorToFree, 0x200, 0x1D);
            }
            sectorToFree = readSector;
            if (nextReadSectorIndex >= sectors.getSize()) {
                break;
            }
            readSector = (hkAgent1nSector*)sectors[nextReadSectorIndex++].m_sector;
            readEntry = readSector->getBegin();
            readEnd = readSector->getEnd();
        }
        int bytesUsed = (char*)writeEntry - (char*)writeSector->getBegin();
        if (readEntry->unk3 + bytesUsed > 0x1A0) {
            writeSector->m_bytesAllocated = bytesUsed;
            if (numWrittenSectors >= nextReadSectorIndex) {
                sectors.expandAt(nextReadSectorIndex, 1);
                nextReadSectorIndex++;
            }
            sectors[numWrittenSectors].m_sector = writeSector;
            numWrittenSectors++;
            if (sectorToFree) {
                writeSector = sectorToFree;
                sectorToFree = 0;
            } else {
                writeSector = new hkAgent1nSector;
            }
            writeEntry = writeSector->getBegin();
        }
    }
    writeSector->m_bytesAllocated = (char*)writeEntry - (char*)writeSector->getBegin();
    sectors.setSize(numWrittenSectors + 1);
    sectors[numWrittenSectors].m_sector = writeSector;
    if (sectorToFree) {
        hkThreadMemory::s_instance->deallocateChunk(sectorToFree, 0x200, 0x1D);
    }
}

// hkAgent1nMachine_UpdateShapeCollectionFilterVisitor (map name): destroys the agent of a child that no longer passes the
// collection filter; returns where the next entry goes.
extern "C" hkAgentEntry* fn_802FE97C(hkAgent1nVisitorInput& vin, hkAgentEntry* entry, void* agentData) {
    hkBool isEnabled = vin.m_input->m_filter->isCollisionEnabled(*vin.m_input, *vin.m_bodyA, *vin.m_bodyB, *vin.m_collection,
                                                                ((hkAgent1nMachineEntry*)entry)->m_shapeKey);
    if (isEnabled && entry->unk0 != HK_AGENT1N_STREAM_NULL) {
        return hkAddByteOffset(entry, entry->unk3);
    }
    if (entry->unk0 == HK_AGENT1N_STREAM_NULL) {
        return hkAddByteOffset(entry, entry->unk3);
    }
    ((hkAgent3DestroyFunc)vin.m_input->m_dispatcher->m_agent3Func[entry->unk1].m_destroyFunc)(entry, agentData,
                                                                                              vin.m_contactMgr);
    return entry;
}

// hkAgent1nMachine_UpdateShapeCollectionFilter (map name)
extern "C" void fn_802FEA54(hkAgent1nTrack& track, hkAgent1nVisitorInput& vin) {
    fn_802FE5C0(track, vin, &fn_802FE97C);
}

// hkAgentMachineUtil.o (0x802FEA60-0x802FEDA0, carved into this unit): memory statistics of the agent tracks.
// MATCH-ONLY: that object has a string pool of its own (lbl_80414180: "Agent" at 0, "Sector" at 6, "ContactMgr" at 0xD),
// while literals here would join this unit's pool (lbl_80414150). Write the literals once the unit is split.
extern "C" const char lbl_80414180[];

// fn_802FEA60: body from https://github.com/jj-link/brawl src/havok/fn_802FEA60.cpp (namespaced; labels as in our symbols).
namespace jj_fn_802FEA60 {
#pragma use_lmw_stmw on
class Object_vptr_0 {
public:
 virtual void slot0();
 virtual void slot1();
 virtual void slot2(const char*, s32, void*, s32, s32, void*);
 virtual void slot3(const char*, s32, void*);
};
// TODO: cleanup (shape from jj-link/brawl fn_802FEA60)
extern "C" void fn_802FEA60(void* arg0, Object_vptr_0* arg1) {
 u8* entry;
 u8* end;
 s32 offset = 0;
 u8* cursor;
 s32 size;
 goto setup;
scan:
 switch (*cursor) {
 case 1: goto finish;
 case 6:
  arg1->slot3(lbl_80414180, 8, *(void**)(cursor + 4));
  cursor += cursor[3];
  break;
 case 0: case 2: case 3: case 4: case 5:
  cursor += cursor[3];
  break;
 }
 if (cursor < end) goto scan;
setup:
 entry = *(u8**)(*(u8**)arg0 + offset);
 size = *(s32*)entry;
 cursor = entry + 0x10;
 end = entry + size + 0x10;
 arg1->slot2(lbl_80414180 + 6, 8, entry, size + 0x10, 0x200, entry + size);
 offset += 4;
 goto scan;
finish:;
}
} // namespace jj_fn_802FEA60



// Only the null command is listed among the non-agent commands: that keeps the jump table.
// The sectors of an Nn track, then each agent entry's agent (CALL_AGENT entries) and contact manager.
extern "C" void fn_802FEB48(const hkAgentNnTrack& track, hkStatisticsCollector* collector) {
    int i;
    for (i = 0; i < track.m_sectors.m_size - 1; i++) {
        collector->addArray(lbl_80414180 + 6, 8, track.m_sectors[i], track.m_sectorSize, track.m_sectorSize);
    }
    if (i < track.m_sectors.m_size) {
        collector->addArray(lbl_80414180 + 6, 8, track.m_sectors[i], track.m_bytesUsedInLastSector,
                            track.m_sectorSize);
    }
    for (int s = 0; s < track.m_sectors.m_size;) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)track.m_sectors[s];
        s++;
        hkAgentNnEntry* end = (s == track.m_sectors.m_size)
                                  ? (hkAgentNnEntry*)((u8*)entry + track.m_bytesUsedInLastSector)
                                  : (hkAgentNnEntry*)((u8*)entry + track.m_sectorSize);
        while (entry < end) {
            switch (entry->m_streamCommand) {
            case HK_AGENT_STREAM_CALL_AGENT:
                // TODO: clean up: CALL_AGENT entries keep the agent pointer at 0x04; name it in hkAgentNnEntry.
                collector->addChildObject(lbl_80414180, 8, *(void**)entry->unk4);
            case HK_AGENT_STREAM_CALL:
            case HK_AGENT_STREAM_CALL_WITH_TIM:
                collector->addChildObject(lbl_80414180 + 0xD, 8, entry->m_contactMgr);
                break;
            case HK_AGENT_STREAM_NULL:
                break;
            }
            entry = (hkAgentNnEntry*)((u8*)entry + entry->m_size);
        }
    }
}

// Only the contact managers of an Nn track.
extern "C" void fn_802FECD0(const hkAgentNnTrack& track, hkStatisticsCollector* collector) {
    for (int s = 0; s < track.m_sectors.m_size;) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)track.m_sectors[s];
        s++;
        hkAgentNnEntry* end = (s == track.m_sectors.m_size)
                                  ? (hkAgentNnEntry*)((u8*)entry + track.m_bytesUsedInLastSector)
                                  : (hkAgentNnEntry*)((u8*)entry + track.m_sectorSize);
        while (entry < end) {
            switch (entry->m_streamCommand) {
            case HK_AGENT_STREAM_CALL:
            case HK_AGENT_STREAM_CALL_WITH_TIM:
            case HK_AGENT_STREAM_CALL_AGENT:
                collector->addChildObject(lbl_80414180 + 0xD, 8, entry->m_contactMgr);
                break;
            case HK_AGENT_STREAM_NULL:
                break;
            }
            entry = (hkAgentNnEntry*)((u8*)entry + entry->m_size);
        }
    }
}

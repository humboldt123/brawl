// Havok translation unit hkAgentNnMachine.o (main.dol 0x802FEDA0-0x80300794): the agent track machine of the
// collidable pairs (names from the DebugMode map). Functions in address order:
//   0x802FEDA0   284  hkAgentNnMachine_GetAgentType
//   0x802FEEBC   604  hkAgentNnMachine_CreateAgent
//   0x802FF118   352  hkAgentNnMachine_DestroyAgent
//   0x802FF278   284  hkAgentNnMachine_InternalDeallocateEntry
//   0x802FF394   104  hkAgentNnMachine_UpdateShapeCollectionFilter
//   0x802FF3FC   160  hkAgentNnMachine_InvalidateTimInAgent
//   0x802FF49C   160  hkAgentNnMachine_WarpTimeInAgent
//   0x802FF53C   328  hkAgentNnMachine_AppendTrack
//   0x802FF684   256  hkAgentNnMachine_CopyAndRelinkAgentEntry
//   0x802FF784  1440  hkAgentNnMachine_ProcessAgent
//   0x802FFD24  1892  hkAgentNnMachine_ProcessTrack
//   0x80300488   108  hkAgentNnMachine_FindAgent
//   0x803004F4   672  hkArray<hkAgentNnSector*>::insertAt (weak)

#include <havok/hkAgentNnMachine.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkLinkedCollidable.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkString.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkCdPoint.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkMemory.h>

typedef void (*hkAgent3UpdateFilterFunc)(hkAgentNnEntry* entry, void* agentData, hkLinkedCollidable* collA,
                                         hkLinkedCollidable* collB, const hkCollisionInput& input);
typedef void (*hkAgent3InvalidateTimFunc)(hkAgentNnEntry* entry, void* agentData, const hkCollisionInput& input);
typedef void (*hkAgent3WarpTimeFunc)(hkAgentNnEntry* entry, void* agentData, hkReal oldTime, hkReal newTime,
                                     const hkCollisionInput& input);

// Offsets of the agent data behind an entry without and with time-of-impact information.
enum {
    HK_AGENT_DATA_OFFSET = 0x20,
    HK_AGENT_DATA_OFFSET_WITH_TIM = 0x30,
};

// Time of separating normal of an entry whose time-of-impact information is invalid.
static const hkReal HK_INVALID_TIM_TIME = -1.0f;

// The agent3 type for the pair (the predictive table when the input asks for predictive agents) and whether the
// pair has to be swapped for it: an agent registered for the reverse pair only, or a 2-agent bridge whose
// registration is symmetric.
void hkAgentNnMachine_GetAgentType(hkLinkedCollidable* collA, hkLinkedCollidable* collB,
                                   hkProcessCollisionInput& inputIn, int* agentTypeOut, int* isFlippedOut) {
    hkCollisionInput& input = inputIn;
    hkCollisionDispatcher* dis = input.m_dispatcher;
    int typeA = collA->getShape()->getType();
    int typeB = collB->getShape()->getType();
    int agentType;
    if (input.m_createPredictiveAgents) {
        agentType = ((u8(*)[32])dis->m_lookup1294)[typeA][typeB];
    } else {
        agentType = ((u8(*)[32])dis->m_lookupE94)[typeA][typeB];
    }
    int isFlipped = dis->m_agent3Func[agentType].unk30 == 2;
    if (agentType == 1) {
        isFlipped = dis->m_agentFuncs[((u8(*)[32])dis->m_lookup190)[typeA][typeB]].symmetricA;
    }
    *isFlippedOut = isFlipped;
    if (isFlipped) {
        if (input.m_createPredictiveAgents) {
            agentType = ((u8(*)[32])dis->m_lookup1294)[typeB][typeA];
        } else {
            agentType = ((u8(*)[32])dis->m_lookupE94)[typeB][typeA];
        }
    }
    *agentTypeOut = agentType;
}

extern "C" void fn_802FF278(hkAgentNnTrack& track, hkAgentNnEntry* entry);

// BYTES: three arguments (the caller leaves r6 holding the function table entry).
typedef void (*hkAgent3DestroyFunc)(hkAgentNnEntry* entry, void* agentData, hkContactMgr* mgr);

typedef void* (*hkAgent3CreateFunc)(const hkAgent3Input& input, hkAgentNnEntry* entry, void* agentData);

// Appends a new entry for the pair to the track (opening a sector when the last one is full), links it into both
// collidables, picks the pair's collision quality and lets the agent3 registration build its agent data.
hkAgentNnEntry* hkAgentNnMachine_CreateAgent(hkAgentNnTrack& track, hkLinkedCollidable* collA,
                                             hkLinkedCollidable* collB, int agentType,
                                             hkProcessCollisionInput& input, hkContactMgr* mgr) {
    // MATCH-ONLY: the aligned local turns copy propagation off for the function (the target reloads
    // input.m_dispatcher and keeps its loads in source order).
    hkCollisionDispatcher* dis __attribute__((aligned(16))) = input.m_dispatcher;
    if ((u32)track.m_bytesUsedInLastSector == track.m_sectorSize) {
        hkAgentNnSector* sector = (hkAgentNnSector*)hkThreadMemory::s_instance->allocateChunk(track.m_sectorSize, 0x25);
        track.m_sectors.pushBack(sector);
        track.m_bytesUsedInLastSector = 0;
    }
    hkAgentNnEntry* entry =
        hkAddByteOffset((hkAgentNnEntry*)track.getSector(track.getNumSectors() - 1), track.m_bytesUsedInLastSector);
    track.m_bytesUsedInLastSector += track.m_agentSize;

    entry->m_contactMgr = mgr;
    entry->m_collidable[0] = collA;
    entry->m_collidable[1] = collB;
    entry->m_agentIndexOnCollidable[0] = collA->m_collisionEntries.m_size;
    entry->m_agentIndexOnCollidable[1] = collB->m_collisionEntries.m_size;
    hkLinkedCollidable::CollisionEntry& entryA = collA->m_collisionEntries.expandOne();
    hkLinkedCollidable::CollisionEntry& entryB = collB->m_collisionEntries.expandOne();
    entryA.m_agentEntry = entry;
    entryB.m_agentEntry = entry;
    entryA.m_partner = collB;
    entryB.m_partner = collA;

    hkAgent3Input in3;
    in3.m_bodyA = collA;
    in3.m_bodyB = collB;
    in3.m_contactMgr = entry->m_contactMgr;
    in3.m_input = &input;
    const hkTransform& transA = collA->getTransform();
    in3.m_aTb.setMulInverseMul(transA, collB->getTransform());

    int qualityA = collA->m_broadPhaseHandle.m_objectQualityType;
    int qualityB = collB->m_broadPhaseHandle.m_objectQualityType;
    s8 qualityIndex = input.m_dispatcher->m_collisionQualityIndex[qualityA][qualityB];
    entry->m_collisionQualityIndex = qualityIndex;
    input.m_collisionQualityInfo =
        input.m_dispatcher->getCollisionQualityInfo(qualityIndex);
    entry->m_agentType = agentType;

    void* agentData;
    if (dis->m_agent3Func[agentType].m_sepNormalFunc != NULL) {
        entry->m_streamCommand = HK_AGENT_STREAM_CALL_WITH_TIM;
        hkAgentNnTimEntry* timEntry = (hkAgentNnTimEntry*)entry;
        timEntry->m_timeOfSeparatingNormal = HK_INVALID_TIM_TIME;
        timEntry->m_separatingNormal.setZero4();
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
    } else {
        entry->m_streamCommand = HK_AGENT_STREAM_CALL;
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET);
    }
    ((hkAgent3CreateFunc)dis->m_agent3Func[entry->m_agentType].m_createFunc)(in3, entry, agentData);
    entry->m_size = track.m_agentSize;
    return entry;
}

// Calls the agent's destroy function, unlinks the entry from both collidables (the last collision entry takes its
// place) and frees it. Not matched yet: the target dispatches the stream command through a jump table.
void hkAgentNnMachine_DestroyAgent(hkAgentNnTrack& track, hkAgentNnEntry* entry, hkCollisionDispatcher* dispatcher) {
    switch (entry->m_streamCommand) {
    case HK_AGENT_STREAM_CALL:
    case HK_AGENT_STREAM_CALL_AGENT:
        ((hkAgent3DestroyFunc)dispatcher->m_agent3Func[entry->m_agentType].m_destroyFunc)(
            entry, hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET), entry->m_contactMgr);
        break;
    case HK_AGENT_STREAM_CALL_WITH_TIM:
        ((hkAgent3DestroyFunc)dispatcher->m_agent3Func[entry->m_agentType].m_destroyFunc)(
            entry, hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM), entry->m_contactMgr);
        break;
    // The other stream commands carry no agent (only the null command is listed: it keeps the jump table).
    case HK_AGENT_STREAM_NULL:
        break;
    }
    for (int i = 0; i < 2; i++) {
        hkLinkedCollidable* collidable = entry->m_collidable[i];
        int index = entry->m_agentIndexOnCollidable[i];
        collidable->m_collisionEntries.removeAt(index);
        if (index < collidable->m_collisionEntries.m_size) {
            hkAgentNnEntry* moved = collidable->m_collisionEntries[index].m_agentEntry;
            moved->m_agentIndexOnCollidable[moved->m_collidable[0] != collidable] = index;
        }
        if ((collidable->m_collisionEntries.m_size + 4) * 2 <= collidable->m_collisionEntries.getCapacity()) {
            hkArrayUtil::_reduce(&collidable->m_collisionEntries, sizeof(hkLinkedCollidable::CollisionEntry), 0, 0);
        }
    }
    fn_802FF278(track, entry);
}


// Points both collidables' collision entries at the entry (after it moved).
static inline void relinkEntry(hkAgentNnEntry* entry) {
    int indexA = entry->m_agentIndexOnCollidable[0];
    int indexB = entry->m_agentIndexOnCollidable[1];
    entry->m_collidable[0]->m_collisionEntries[indexA].m_agentEntry = entry;
    entry->m_collidable[1]->m_collisionEntries[indexB].m_agentEntry = entry;
}

// Frees the entry: the last entry of the track moves into its place and the last sector is released once empty
// (map name hkAgentNnMachine_InternalDeallocateEntry; keeps its label for hkWorldOperationUtil's callers).
extern "C" void fn_802FF278(hkAgentNnTrack& track, hkAgentNnEntry* entry) {
    hkAgentNnEntry* lastEntry = (hkAgentNnEntry*)((char*)track.getSector(track.getNumSectors() - 1) +
                                                  (track.m_bytesUsedInLastSector - track.m_agentSize));
    if (entry != lastEntry) {
        hkString::memCpy(entry, lastEntry, track.m_agentSize);
        relinkEntry(entry);
    }
    track.m_bytesUsedInLastSector -= track.m_agentSize;
    if (track.m_bytesUsedInLastSector == 0) {
        hkAgentNnSector* sector = track.getSector(track.m_sectors.m_size - 1);
        track.m_sectors.m_size = track.m_sectors.m_size - 1;
        if (!(track.m_sectors.m_capacityAndFlags & hkArrayBase::DONT_DEALLOCATE_FLAG)) {
            int n = track.m_sectors.m_size + 1;
            if (n < 1 || n * 2 < track.m_sectors.getCapacity()) {
                hkArrayUtil::_reduce(&track.m_sectors, sizeof(hkAgentNnSector*), track.m_sectors.m_storage, 1);
            }
        }
        hkThreadMemory::s_instance->deallocateChunk(sector, track.m_sectorSize, 0x25);
        track.m_bytesUsedInLastSector = track.m_sectorSize;
    }
}



// Each helper switches on a copy of the stream command (a jump table over all seven commands); only the agent
// commands reach the registration.
void hkAgentNnMachine_UpdateShapeCollectionFilter(hkAgentNnEntry* entry, const hkCollisionInput& input) {
    void* agentData;
    u8 command = entry->m_streamCommand;
    switch (command) {
    case HK_AGENT_STREAM_CALL:
    case HK_AGENT_STREAM_CALL_AGENT:
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET);
        // TODO: clean up: the goto gives the target's shared call block (the null case keeps the jump table).
        goto call;
    case HK_AGENT_STREAM_CALL_WITH_TIM:
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
    call:
        {
            hkAgent3UpdateFilterFunc func =
                (hkAgent3UpdateFilterFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_updateFilterFunc;
            if (func != NULL) {
                func(entry, agentData, entry->m_collidable[0], entry->m_collidable[1], input);
            }
        }
        break;
    case HK_AGENT_STREAM_NULL:
        return;
    }
}

void hkAgentNnMachine_InvalidateTimInAgent(hkAgentNnEntry* entry, const hkProcessCollisionInput& input) {
    void* agentData;
    switch (entry->m_streamCommand) {
    case HK_AGENT_STREAM_CALL:
    case HK_AGENT_STREAM_CALL_AGENT:
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET);
        {
            hkAgent3InvalidateTimFunc func =
                (hkAgent3InvalidateTimFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_invalidateTimFunc;
            if (func != NULL) {
                func(entry, agentData, input);
            }
        }
        break;
    case HK_AGENT_STREAM_CALL_WITH_TIM: {
        hkAgentNnTimEntry* timEntry = (hkAgentNnTimEntry*)entry;
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
        timEntry->m_timeOfSeparatingNormal = HK_INVALID_TIM_TIME;
        timEntry->m_separatingNormal.setZero4();
        {
            hkAgent3InvalidateTimFunc func =
                (hkAgent3InvalidateTimFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_invalidateTimFunc;
            if (func != NULL) {
                func(entry, agentData, input);
            }
        }
        break;
    }
    // The other stream commands carry no agent (only the null command is listed: it keeps the jump table).
    case HK_AGENT_STREAM_NULL:
        return;
    }
}

// An entry whose separating plane was computed at the old time keeps it for the new time; any other is invalidated.
void hkAgentNnMachine_WarpTimeInAgent(hkAgentNnEntry* entry, float oldTime, float newTime,
                                      const hkProcessCollisionInput& input) {
    void* agentData;
    switch (entry->m_streamCommand) {
    case HK_AGENT_STREAM_CALL:
    case HK_AGENT_STREAM_CALL_AGENT:
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET);
        {
            hkAgent3WarpTimeFunc func =
                (hkAgent3WarpTimeFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_warpTimeFunc;
            if (func != NULL) {
                func(entry, agentData, oldTime, newTime, input);
            }
        }
        break;
    case HK_AGENT_STREAM_CALL_WITH_TIM: {
        hkAgentNnTimEntry* timEntry = (hkAgentNnTimEntry*)entry;
        agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
        if (timEntry->m_timeOfSeparatingNormal == oldTime) {
            timEntry->m_timeOfSeparatingNormal = newTime;
        } else {
            timEntry->m_timeOfSeparatingNormal = HK_INVALID_TIM_TIME;
        }
        {
            hkAgent3WarpTimeFunc func =
                (hkAgent3WarpTimeFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_warpTimeFunc;
            if (func != NULL) {
                func(entry, agentData, oldTime, newTime, input);
            }
        }
        break;
    }
    case HK_AGENT_STREAM_NULL:
        return;
    }
}

extern "C" hkAgentNnEntry* fn_802FF684(hkAgentNnTrack& track, hkAgentNnEntry* entry);

// Moves every agent entry of appendee to the end of track: entries are copied one by one until the last sector
// of track is full, then the remaining sectors are taken over whole.
void hkAgentNnMachine_AppendTrack(hkAgentNnTrack& track, hkAgentNnTrack& appendee) {
    while ((u32)track.m_bytesUsedInLastSector != track.m_sectorSize && appendee.m_sectors.m_size != 0) {
        hkAgentNnEntry* last = (hkAgentNnEntry*)((char*)appendee.getSector(appendee.getNumSectors() - 1) +
                                                 (appendee.m_bytesUsedInLastSector - appendee.m_agentSize));
        fn_802FF684(track, last);
        appendee.m_bytesUsedInLastSector -= appendee.m_agentSize;
        if (appendee.m_bytesUsedInLastSector == 0) {
            hkAgentNnSector* sector = appendee.getSector(appendee.m_sectors.m_size - 1);
            appendee.m_sectors.m_size = appendee.m_sectors.m_size - 1;
            if (!(appendee.m_sectors.m_capacityAndFlags & hkArrayBase::DONT_DEALLOCATE_FLAG)) {
                int n = appendee.m_sectors.m_size + 1;
                if (n < 1 || n * 2 < appendee.m_sectors.getCapacity()) {
                    hkArrayUtil::_reduce(&appendee.m_sectors, sizeof(hkAgentNnSector*), appendee.m_sectors.m_storage, 1);
                }
            }
            hkThreadMemory::s_instance->deallocateChunk(sector, appendee.m_sectorSize, 0x25);
            appendee.m_bytesUsedInLastSector = appendee.m_sectorSize;
        }
    }
    if (appendee.m_sectors.m_size != 0) {
        track.m_sectors.insertAt(track.m_sectors.m_size, appendee.m_sectors);
        track.m_bytesUsedInLastSector = appendee.m_bytesUsedInLastSector;
        appendee.m_sectors.m_size = 0;
        appendee.m_bytesUsedInLastSector = track.m_sectorSize;
    }
}
// Copies the entry to the end of the track and relinks it (map name hkAgentNnMachine_CopyAndRelinkAgentEntry; keeps
// its label for hkWorldOperationUtil's callers).
#pragma push
#pragma auto_inline off
extern "C" hkAgentNnEntry* fn_802FF684(hkAgentNnTrack& track, hkAgentNnEntry* entry) {
    if ((u32)track.m_bytesUsedInLastSector == track.m_sectorSize) {
        hkAgentNnSector* sector = (hkAgentNnSector*)hkThreadMemory::s_instance->allocateChunk(track.m_sectorSize, 0x25);
        track.m_sectors.pushBack(sector);
        track.m_bytesUsedInLastSector = 0;
    }
    hkAgentNnEntry* newEntry =
        (hkAgentNnEntry*)((char*)track.getSector(track.getNumSectors() - 1) + track.m_bytesUsedInLastSector);
    track.m_bytesUsedInLastSector += track.m_agentSize;
    hkString::memCpy(newEntry, entry, track.m_agentSize);
    relinkEntry(newEntry);
    return newEntry;
}
#pragma pop

// Monitor value command (8 bytes: the "Mi" name and the value). HYPOTHESIS: the Havok macro name.
struct hkAgentNnMonitorValueCommand {
    const char* m_name; // 0x00
    hkReal m_value;     // 0x04
};
#define HK_MONITOR_ADD_VALUE(NAME, VALUE)                                                    \
    {                                                                                        \
        hkMonitorStream& mStream = hkMonitorStream::getInstance();                           \
        char* limit = mStream.unkC;                                                          \
        if (hkBool(mStream.unk4 < limit)) {                                                  \
            hkAgentNnMonitorValueCommand* h = (hkAgentNnMonitorValueCommand*)mStream.unk4;   \
            h->m_name = "Mi" NAME;                                                           \
            h->m_value = VALUE;                                                              \
            mStream.unk4 = (char*)(h + 1);                                                   \
        }                                                                                    \
    }

typedef void* (*hkAgent3ProcessFunc)(const hkAgent3ProcessInput& input, hkAgentNnEntry* entry, void* agentData,
                                     hkVector4* separatingNormal, hkProcessCollisionOutput& output);
typedef void (*hkAgent3SepNormalFunc)(const hkAgent3Input& input, void* agentData, hkVector4& separatingNormalOut);
typedef void* (*hkAgent3CleanupFunc)(hkAgentNnEntry* entry, void* agentData, hkContactMgr* mgr);

// Runs the agent of one entry: a 2-agent through its processCollision; an agent3 with the pair's relative transform
// and linear time-of-impact info, after checking (for an entry with time-of-impact information) whether the
// separating plane, advanced over the step, still keeps the pair apart by the tolerance. The body is an inline
// (hkAgentNnMachine_ProcessTrack runs the same switch for every entry of a sector).
// NONMATCHING (draft, 78%): the image keeps the stack objects in declaration order (both process inputs, the t0
// input, the t0 bodies, the t0 transforms) and needs one saved float register fewer.
static inline void hkAgentNnMachine_processAgentImpl(hkAgentNnEntry* entry, const hkProcessCollisionInput& input,
                                   hkProcessCollisionOutput& output) {
    switch (entry->m_streamCommand) {
    case HK_AGENT_STREAM_CALL_AGENT: {
        hkCollisionAgent* agent = entry->m_agent;
        agent->processCollision(*entry->m_collidable[0], *entry->m_collidable[1], (hkProcessCollisionInput&)input,
                                &output);
        break;
    }
    case HK_AGENT_STREAM_CALL: {
        hkAgent3ProcessInput in3;
        in3.m_bodyA = entry->m_collidable[0];
        in3.m_bodyB = entry->m_collidable[1];
        in3.m_contactMgr = entry->m_contactMgr;
        in3.m_input = &input;
        const hkMotionState* msA = in3.m_bodyA->getMotionState();
        const hkMotionState* msB = in3.m_bodyB->getMotionState();
        hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
        in3.m_aTb.setMulInverseMul(msA->m_transform, msB->m_transform);
        hkAgent3ProcessFunc func = (hkAgent3ProcessFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_processFunc;
        func(in3, entry, hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET), NULL, output);
        break;
    }
    case HK_AGENT_STREAM_CALL_WITH_TIM: {
        hkAgentNnTimEntry* timEntry = (hkAgentNnTimEntry*)entry;
        void* agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
        hkAgent3ProcessInput in3;
        in3.m_bodyA = entry->m_collidable[0];
        in3.m_bodyB = entry->m_collidable[1];
        in3.m_contactMgr = entry->m_contactMgr;
        in3.m_input = &input;
        const hkMotionState* msA = in3.m_bodyA->getMotionState();
        const hkMotionState* msB = in3.m_bodyB->getMotionState();
        hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
        hkReal distAtT1;
        if (timEntry->m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime) {
            if (!input.m_collisionQualityInfo->unk10) {
                timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                distAtT1 = -HK_REAL_MAX;
                timEntry->m_separatingNormal.z = 0.0f;
                timEntry->m_separatingNormal.y = 0.0f;
                timEntry->m_separatingNormal.x = 0.0f;
                timEntry->m_separatingNormal.w = distAtT1;
                goto PROCESS_AT_T1;
            }
            HK_TIMER_BEGIN("recalcT0");
            {
                hkAgent3Input in3t0;
                hkCdBody bodyA;
                hkCdBody bodyB;
                hkTransform tA;
                hkTransform tB;
                hkSweptTransformUtil::lerp2(in3.m_bodyA->getMotionState()->m_sweptTransform, in3.m_input->m_stepInfo.m_startTime, tA);
                hkSweptTransformUtil::lerp2(in3.m_bodyB->getMotionState()->m_sweptTransform, in3.m_input->m_stepInfo.m_startTime, tB);
                in3t0.m_bodyA = &bodyA;
                in3t0.m_bodyB = &bodyB;
                in3t0.m_input = in3.m_input;
                in3t0.m_contactMgr = in3.m_contactMgr;
                bodyA.m_shape = in3.m_bodyA->m_shape;
                bodyA.m_shapeKey = in3.m_bodyA->m_shapeKey;
                new (&bodyA) hkCdBody(in3.m_bodyA, &tA);
                bodyB.m_shape = in3.m_bodyB->m_shape;
                bodyB.m_shapeKey = in3.m_bodyB->m_shapeKey;
                new (&bodyB) hkCdBody(in3.m_bodyB, &tB);
                in3t0.m_aTb.setMulInverseMul(tA, tB);
                hkAgent3SepNormalFunc func =
                    (hkAgent3SepNormalFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_sepNormalFunc;
                func(in3t0, agentData, timEntry->m_separatingNormal);
            }
            HK_TIMER_END();
        }
        timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
        distAtT1 = timEntry->m_separatingNormal.w -
                   (in3.m_linearTimInfo.x * timEntry->m_separatingNormal.x +
                    in3.m_linearTimInfo.y * timEntry->m_separatingNormal.y +
                    in3.m_linearTimInfo.z * timEntry->m_separatingNormal.z + in3.m_linearTimInfo.w);
        if (distAtT1 >= input.getTolerance()) {
            timEntry->m_separatingNormal.w = distAtT1;
            if (entry->m_numContactPoints) {
                hkAgent3CleanupFunc func =
                    (hkAgent3CleanupFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_cleanupFunc;
                func(entry, agentData, entry->m_contactMgr);
            }
            break;
        }
    PROCESS_AT_T1:
        in3.m_distAtT1 = distAtT1;
        in3.m_aTb.setMulInverseMul(msA->m_transform, msB->m_transform);
        hkAgent3ProcessFunc func = (hkAgent3ProcessFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_processFunc;
        func(in3, entry, agentData, &timEntry->m_separatingNormal, output);
        break;
    }
    // TODO: clean up (the no-op statements keep the empty cases apart, which gets the jump table)
    case HK_AGENT_STREAM_NULL:
        entry = entry;
        break;
    case HK_AGENT_STREAM_END:
        entry = entry;
        break;
    case HK_AGENT_STREAM_CALL_FLIP:
        entry = entry;
        break;
    case HK_AGENT_STREAM_CALL_WITH_TIM_FLIP:
        entry = entry;
        break;
    default:
        break;
    }
}

void hkAgentNnMachine_ProcessAgent(hkAgentNnEntry* entry, const hkProcessCollisionInput& input,
                                   hkProcessCollisionOutput& output) {
    hkAgentNnMachine_processAgentImpl(entry, input, output);
}


// Runs every agent entry of the track (the switch of ProcessAgent, written out again) and hands the new contact points
// of each entry to its contact manager. Stops when the step ran the heap dry; otherwise reports the number of
// entries whose separating plane kept the pair apart.
// NONMATCHING (draft): the image constructs the output inline (an empty loop over its contact points).
void hkAgentNnMachine_ProcessTrack(hkSimulationIsland* island, hkAgentNnTrack& track,
                                   const hkProcessCollisionInput& input) {
    hkProcessCollisionOutput output;
    int numTim = 0;
    int sectorOffset = 0;
    int sectorIndex = 0;
    while (sectorIndex < track.m_sectors.m_size) {
        hkAgentNnEntry* entry = *(hkAgentNnEntry**)((char*)track.m_sectors.m_data + sectorOffset);
        sectorIndex++;
        sectorOffset += sizeof(hkAgentNnSector*);
        hkAgentNnEntry* end;
        if (sectorIndex == track.m_sectors.m_size) {
            end = (hkAgentNnEntry*)hkAddByteOffset((void*)entry, track.m_bytesUsedInLastSector);
        } else {
            end = (hkAgentNnEntry*)hkAddByteOffset((void*)entry, track.m_sectorSize);
        }
        for (; entry < end; entry = (hkAgentNnEntry*)hkAddByteOffset((void*)entry, entry->m_size)) {
            hkLinkedCollidable* collA = entry->m_collidable[0];
            hkLinkedCollidable* collB = entry->m_collidable[1];
            output.reset();
            switch (entry->m_streamCommand) {
            case HK_AGENT_STREAM_CALL_AGENT: {
                hkCollisionAgent* agent = entry->m_agent;
                agent->processCollision(*entry->m_collidable[0], *entry->m_collidable[1], (hkProcessCollisionInput&)input,
                                        &output);
                break;
            }
            case HK_AGENT_STREAM_CALL: {
                hkAgent3ProcessInput in3;
                in3.m_bodyA = entry->m_collidable[0];
                in3.m_bodyB = entry->m_collidable[1];
                in3.m_contactMgr = entry->m_contactMgr;
                in3.m_input = &input;
                const hkMotionState* msA = in3.m_bodyA->getMotionState();
                const hkMotionState* msB = in3.m_bodyB->getMotionState();
                hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
                in3.m_aTb.setMulInverseMul(msA->m_transform, msB->m_transform);
                hkAgent3ProcessFunc func = (hkAgent3ProcessFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_processFunc;
                func(in3, entry, hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET), NULL, output);
                break;
            }
            case HK_AGENT_STREAM_CALL_WITH_TIM: {
                hkAgentNnTimEntry* timEntry = (hkAgentNnTimEntry*)entry;
                void* agentData = hkAddByteOffset((void*)entry, HK_AGENT_DATA_OFFSET_WITH_TIM);
                hkAgent3ProcessInput in3;
                in3.m_bodyA = entry->m_collidable[0];
                in3.m_bodyB = entry->m_collidable[1];
                in3.m_contactMgr = entry->m_contactMgr;
                in3.m_input = &input;
                const hkMotionState* msA = in3.m_bodyA->getMotionState();
                const hkMotionState* msB = in3.m_bodyB->getMotionState();
                hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
                hkReal distAtT1;
                if (timEntry->m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime) {
                    if (!input.m_collisionQualityInfo->unk10) {
                        timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                        distAtT1 = -HK_REAL_MAX;
                        timEntry->m_separatingNormal.z = 0.0f;
                        timEntry->m_separatingNormal.y = 0.0f;
                        timEntry->m_separatingNormal.x = 0.0f;
                        timEntry->m_separatingNormal.w = distAtT1;
                        goto PROCESS_AT_T1;
                    }
                    HK_TIMER_BEGIN("recalcT0");
                    {
                        hkAgent3Input in3t0;
                        hkCdBody bodyA;
                        hkCdBody bodyB;
                        hkTransform tA;
                        hkTransform tB;
                        hkSweptTransformUtil::lerp2(in3.m_bodyA->getMotionState()->m_sweptTransform, in3.m_input->m_stepInfo.m_startTime, tA);
                        hkSweptTransformUtil::lerp2(in3.m_bodyB->getMotionState()->m_sweptTransform, in3.m_input->m_stepInfo.m_startTime, tB);
                        in3t0.m_bodyA = &bodyA;
                        in3t0.m_bodyB = &bodyB;
                        in3t0.m_input = in3.m_input;
                        in3t0.m_contactMgr = in3.m_contactMgr;
                        bodyA.m_shape = in3.m_bodyA->m_shape;
                        bodyA.m_shapeKey = in3.m_bodyA->m_shapeKey;
                        new (&bodyA) hkCdBody(in3.m_bodyA, &tA);
                        bodyB.m_shape = in3.m_bodyB->m_shape;
                        bodyB.m_shapeKey = in3.m_bodyB->m_shapeKey;
                        new (&bodyB) hkCdBody(in3.m_bodyB, &tB);
                        in3t0.m_aTb.setMulInverseMul(tA, tB);
                        hkAgent3SepNormalFunc func =
                            (hkAgent3SepNormalFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_sepNormalFunc;
                        func(in3t0, agentData, timEntry->m_separatingNormal);
                    }
                    HK_TIMER_END();
                }
                timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                distAtT1 = timEntry->m_separatingNormal.w -
                           (in3.m_linearTimInfo.x * timEntry->m_separatingNormal.x +
                            in3.m_linearTimInfo.y * timEntry->m_separatingNormal.y +
                            in3.m_linearTimInfo.z * timEntry->m_separatingNormal.z + in3.m_linearTimInfo.w);
                if (distAtT1 >= input.getTolerance()) {
                    timEntry->m_separatingNormal.w = distAtT1;
                    if (entry->m_numContactPoints) {
                        hkAgent3CleanupFunc func =
                            (hkAgent3CleanupFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_cleanupFunc;
                        func(entry, agentData, entry->m_contactMgr);
                    }
                    numTim++;
                    break;
                }
            PROCESS_AT_T1:
                in3.m_distAtT1 = distAtT1;
                in3.m_aTb.setMulInverseMul(msA->m_transform, msB->m_transform);
                hkAgent3ProcessFunc func = (hkAgent3ProcessFunc)input.m_dispatcher->m_agent3Func[entry->m_agentType].m_processFunc;
                func(in3, entry, agentData, &timEntry->m_separatingNormal, output);
                break;
            }
            // TODO: clean up (the no-op statements keep the empty cases apart, which gets the jump table)
            case HK_AGENT_STREAM_NULL:
                entry = entry;
                break;
            case HK_AGENT_STREAM_END:
                entry = entry;
                break;
            case HK_AGENT_STREAM_CALL_FLIP:
                entry = entry;
                break;
            case HK_AGENT_STREAM_CALL_WITH_TIM_FLIP:
                entry = entry;
                break;
            default:
                break;
            }
            if (hkMemory::getAvailableMemory() == 0) {
                hkMemory::getInstance().unk4 = 1;
            }
            if (hkMemory::getInstance().unk4 == 1) {
                return;
            }
            if (output.isEmpty() == false) {
                entry->m_contactMgr->processContact(*collA, *collB, input, output);
            }
        }
    }
    HK_MONITOR_ADD_VALUE("numTim", (hkReal)numTim);
}

// The agent entry of the pair, found in the collision entries of whichever collidable has fewer.
hkAgentNnEntry* hkAgentNnMachine_FindAgent(const hkLinkedCollidable* collA, const hkLinkedCollidable* collB) {
    const hkLinkedCollidable* scanned;
    const hkLinkedCollidable* partner;
    if (collA->m_collisionEntries.getSize() <= collB->m_collisionEntries.getSize()) {
        scanned = collA;
        partner = collB;
    } else {
        scanned = collB;
        partner = collA;
    }
    const hkArray<hkLinkedCollidable::CollisionEntry>& entries = scanned->m_collisionEntries;
    for (int i = 0; i < entries.getSize(); i++) {
        if (entries[i].m_partner == partner) {
            return entries[i].m_agentEntry;
        }
    }
    return NULL;
}

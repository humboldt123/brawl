// Brawl physics wrapper translation unit ph_container.o (main.dol 0x800800D8-0x80080B40).
// Not yet decompiled. Functions in address order with their map names:
//   0x800800D8    64  __ct
//   0x80080118  1780  applyData
//   0x8008080C    92  __dt
//   0x80080868   212  __dt
//   0x8008093C   296  relAll
//   0x80080A64     4  calcStatistics
//   0x80080A68    20  isOk
//   0x80080A7C   104  read
//   0x80080AE4    92  __dt
#include <ph/ph_container.h>

#include <havok/hkBinaryPackfileReader.h>
#include <havok/hkClass.h>
#include <havok/hkError.h>
#include <havok/hkIostream.h>
#include <havok/hkMemory.h>
#include <havok/hkPhysicsSystem.h>
#include <havok/hkRegistry.h>
#include <havok/hkVersion.h>
#include <havok/hkString.h>
#include <havok/hkThreadMemory.h>

phContainer::phContainer() {
    m_arrayA.m_data = NULL;
    m_arrayA.m_size = 0;
    m_arrayA.m_capacityAndFlags = 0x80000000;
    m_arrayB.m_data = NULL;
    m_arrayB.m_size = 0;
    m_arrayB.m_capacityAndFlags = 0x80000000;
    m_arrayC.m_data = NULL;
    m_arrayC.m_size = 0;
    m_arrayC.m_capacityAndFlags = 0x80000000;
    m_skeleton = NULL;
    m_skeletonMapper = NULL;
    m_skeletonMapper2 = NULL;
    m_ragdollInstance = NULL;
}

extern const hkClass hkRootLevelContainerClass;
extern const hkClass hkPhysicsDataClass;
extern const hkClass hkAnimationContainerClass;
extern const hkClass hkSkeletonMapperClass;
extern const hkClass hkRagdollInstanceClass;

void phContainer::applyData(const void* data) {
    hkBinaryPackfileReader* reader = new hkBinaryPackfileReader();
    phStreamReader* streamReader = new phStreamReader(data);
    hkIstream stream(streamReader);
    reader->loadEntireFile(stream.m_streamReader);
    if (hkVersionUtil::updateToCurrentVersion(*reader, hkVersionRegistry::getInstance()) != HK_SUCCESS) {
        char buf[0x200];
        hkOstream os(buf, 0x200, hkBool(true));
        os << "Couldn't update version, skipping.\n";
        hkError::getInstance().message(1, 0, buf, "ph_container.cpp", 47);
    }
    unk4 = reader->getPackfileData();
    unk4->addReference();
    hkRootLevelContainer* root = (hkRootLevelContainer*)reader->getContents(hkRootLevelContainerClass.getName());
    m_physicsData = (phPhysicsData*)root->findObjectByType(hkPhysicsDataClass.getName());
    delete reader;
    phPhysicsData* physicsData = m_physicsData;
    if (physicsData != NULL) {
        m_arrayA.copy(physicsData->m_systems);
        // HYPOTHESIS: meant to collect every system; each pass overwrites the arrays, so the last system's are kept.
        for (int i = 0; i < m_arrayA.m_size; i++) {
            m_arrayB.copy(((hkPhysicsSystem**)m_arrayA.m_data)[i]->m_rigidBodies);
            m_arrayC.copy(((hkPhysicsSystem**)m_arrayA.m_data)[i]->m_constraints);
        }
    }
    m_animationContainer = (phAnimationContainer*)root->findObjectByType(hkAnimationContainerClass.getName());
    if (m_animationContainer != NULL) {
        m_skeleton = m_animationContainer->m_skeletons[0];
    }
    void* mapper = root->findObjectByType(hkSkeletonMapperClass.getName());
    if (mapper != NULL) {
        m_skeletonMapper = mapper;
        m_skeletonMapper2 = root->findObjectByType(hkSkeletonMapperClass.getName(), mapper);
    }
    m_ragdollInstance = root->findObjectByType(hkRagdollInstanceClass.getName());
    streamReader->removeReference();
}

// Deleting destructor of a Havok object with a trivial destructor: the chunk goes back to the Havok memory system
// (size from the object's m_memSizeAndFlags, class 0x13).
// TODO: clean up: the class is not identified.
extern "C" void* dtor_8008080C(void* p, s32 flags) {
    if (p != NULL && flags > 0) {
        hkMemory::s_instance->deallocateChunk(p, *(u16*)((char*)p + 4), 0x13);
    }
    return p;
}

phContainer::~phContainer() {
}

void phContainer::relAll() {
    if (m_arrayA.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayA.m_data, (m_arrayA.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayA.m_data = NULL;
    m_arrayA.m_size = 0;
    m_arrayA.m_capacityAndFlags = (m_arrayA.m_capacityAndFlags & 0x40000000) | 0x80000000;
    if (m_arrayB.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayB.m_data, (m_arrayB.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayB.m_data = NULL;
    m_arrayB.m_size = 0;
    m_arrayB.m_capacityAndFlags = (m_arrayB.m_capacityAndFlags & 0x40000000) | 0x80000000;
    if (m_arrayC.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayC.m_data, (m_arrayC.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayC.m_data = NULL;
    m_arrayC.m_size = 0;
    m_arrayC.m_capacityAndFlags = (m_arrayC.m_capacityAndFlags & 0x40000000) | 0x80000000;
    unk4->removeReference();
}

// TODO: clean up, give variables real names
namespace jj_80080A64 {
extern "C" void calcStatistics__18hkReferencedObjectCFP21hkStatisticsCollector(void) {}
}

hkBool phStreamReader::isOk() const {
    hkBool ok;
    ok.m_bool = (m_pos >> 31) ^ 1;
    return ok;
}

int phStreamReader::read(void* buf, int nbytes) {
    if (nbytes > 0) {
        hkString::memCpy(buf, m_buffer + m_pos, nbytes);
        m_pos += nbytes;
        return nbytes;
    }
    return 0;
}

phStreamReader::~phStreamReader() {
}

inline phContainerArray::~phContainerArray() {
    if (mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_data, (m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
}

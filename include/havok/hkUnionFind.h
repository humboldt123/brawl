#pragma once

#include <havok/hkArray.h>
#include <havok/hkThreadMemory.h>

// Stack allocated scratch buffer (allocated from the thread memory stack area).
template <typename T>
struct hkLocalBuffer {
    T* m_data;  // 0x00
    int m_size; // 0x04 (only written in debug builds)

    static void* operator new(unsigned long nbytes) {
        return hkMemory::getInstance().allocateChunk(nbytes, 0x15);
    }
    static void operator delete(void* p) {
        hkMemory::getInstance().deallocateChunk(p, sizeof(hkLocalBuffer<T>), 0x15);
    }

    hkLocalBuffer(int size) {
        // hkThreadMemory::allocateStack written out.
        // MATCH-ONLY: a call of it colours the size and the new top the other way round in hk3AxisSweep's castRay and
        // castAabb; the declaration order here is the target's.
        void* data;
        char* p;
        char* next;
        int nbytes __attribute__((aligned(4)));
        hkThreadMemory* memory = hkThreadMemory::s_instance;
        nbytes = (size * sizeof(T) + 0x10) & ~0xF;
        p = memory->m_stackTop;
        next = p + nbytes;
        if (next <= memory->m_stackEnd) {
            memory->m_stackTop = next;
            data = p;
        } else {
            data = memory->onStackOverflow(nbytes);
        }
        m_data = (T*)data;
    }
    ~hkLocalBuffer() {
        hkThreadMemory::s_instance->deallocateStack(m_data);
    }
    T& operator[](int i) {
        return m_data[i];
    }
};

// Disjoint set forest stored in an external int array (negative entries are roots holding -size).
struct hkUnionFind {
    hkArrayBase* m_parents; // 0x00

    hkUnionFind(hkArrayBase& parents, int numElements);
    void addEdge(int a, int b);
    void collapseTree();
    void assignGroups(hkArrayBase& groupSizes);
    // a single group is a root holding minus the element count
    hkBool isOneGroup() const {
        return ((int*)m_parents->m_data)[0] == -m_parents->m_size;
    }
};

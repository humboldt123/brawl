#pragma once

#include <types.h>

// Havok 4.0 base object hierarchy (from the asm).
// No RTTI: vtable slot 0/1 are unused, slot 2 is the virtual destructor.

// Small-struct bool: passed/returned as an aggregate (copied to the stack for by-value args).
struct hkBool {
    char m_bool;
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    operator bool() const {
        return m_bool != 0;
    }
    hkBool operator!() const {
        return hkBool(m_bool == 0);
    }
};

typedef int hkResult;
enum { HK_SUCCESS = 0, HK_FAILURE = 1 };

// An enum stored in a smaller integer (Havok's hkEnum). The conversion has an out-of-line copy in
// hkRigidMotionUtil.o (map name hkEnum<hkMotion::MotionType, u8>::operator hkMotion::MotionType).
template <class ENUM, class STORAGE>
struct hkEnum {
    STORAGE m_storage;

    operator ENUM() const { return (ENUM)m_storage; }
    void operator=(ENUM e) { m_storage = (STORAGE)e; }
    hkBool operator==(ENUM e) const { return m_storage == (STORAGE)e; }
    hkBool operator!=(ENUM e) const { return m_storage != (STORAGE)e; }
};

// Passed to the load-time ("finish loaded object") constructors; read and written as a 32-bit word.
struct hkFinishLoadedObjectFlag {
    int m_finishing; // 0x00
};

struct hkStatisticsCollector;

struct hkBaseObject {
    virtual ~hkBaseObject() {}
};

struct hkReferencedObject : hkBaseObject {
    u16 m_memSizeAndFlags; // 0x04
    // BYTES: mutable, as in Havok (addReference/removeReference are const there). A mutable member also stops
    // CodeWarrior from assuming that the object of a const member function is not written by other stores: without
    // it, const members of every derived class move member loads above stores to their outputs (or keep them in
    // registers across those stores), which the image never does.
    mutable s16 m_referenceCount; // 0x06

    // An object without an allocator of its own goes back to the memory system as class 0x13 (defined in hkMemory.h).
    static void operator delete(void* p);

    hkReferencedObject() : m_referenceCount(1) {}
    virtual ~hkReferencedObject() {}
    virtual void calcStatistics(hkStatisticsCollector* collector) const;

    void addReference() {
        if (m_memSizeAndFlags != 0) {
            m_referenceCount++;
        }
    }

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            if (--m_referenceCount == 0) {
                delete this;
            }
        }
    }
};

// Singleton registration node: filled by a static constructor in each singleton's TU.
struct hkSingletonInitNode {
    void* (*m_create)();           // 0x00
    hkSingletonInitNode* m_next;   // 0x04
    void** m_instance;             // 0x08

    static hkSingletonInitNode* s_head;

    hkSingletonInitNode(void* (*create)(), void** instance)
    {
        m_create = create;
        m_instance = instance;
        m_next = s_head;
        s_head = this;
    }
};

#include <havok/hkMemory.h>

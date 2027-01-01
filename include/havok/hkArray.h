#pragma once

#include <havok/hkBase.h>
#include <havok/hkThreadMemory.h>

// Untyped part of hkArray<T>: data pointer, element count, and capacity with flag bits.
struct hkArrayBase {
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        FORCE_SIGN_FLAG = 0x40000000,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    void* m_data;            // 0x00
    int m_size;              // 0x04
    int m_capacityAndFlags;  // 0x08

    int getSize() const {
        return m_size;
    }
    bool mustDeallocate() const {
        return (m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0;
    }
};

struct hkArrayUtil {
    static void _reserve(hkArrayBase* array, int newCapacity, int elemSize);
    static void _reserveMore(hkArrayBase* array, int elemSize);
    static void _reduce(hkArrayBase* array, int elemSize, void* buffer, int bufferCapacity);
};

// Element-wise copy from the last element down (insertAt moves the tail up with it). HYPOTHESIS: a helper (Havok's
// hkArrayUtil::_copyBackwards or similar); as a helper insertAt scores higher than with the loops written out.
// BYTES: the const count lets the unrolled loop's overflow check reuse the start index register (insertAt).
template <typename T>
static inline void hkArray_copyBackwards(T* dst, const T* src, const int n) {
    for (int i = n - 1; i >= 0; i--) {
        dst[i] = src[i];
    }
}

// Element-wise copy (hkArrayUtil::copy in Havok); arguments are evaluated right to left.
template <typename T>
static inline void hkArray_copy(T* dst, const T* src, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

// Typed dynamic array on top of hkArrayBase (storage comes from the thread memory).
template <typename T>
struct hkArray : hkArrayBase {
    static void* operator new(unsigned long nbytes) {
        return hkMemory::getInstance().allocateChunk(nbytes, 0x15);
    }
    // Sized: the deleting destructor of an hkInplaceArray passes its own size (hkShapeCollectionAgent.o).
    static void operator delete(void* p, unsigned long nbytes) {
        hkMemory::getInstance().deallocateChunk(p, nbytes, 0x15);
    }

    hkArray() {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    // Allocates the storage for n elements at once (csCoinshooter makes its lists with a count of 0). HYPOTHESIS: the
    // elements are not initialised.
    explicit hkArray(int n) {
        m_data = hkThreadMemory::s_instance->allocateChunk(n * sizeof(T), 0x15);
        m_size = n;
        m_capacityAndFlags = n;
    }
    // Wraps caller-owned storage (never deallocated).
    hkArray(T* ptr, int size, int capacity) {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    }
    // Load-time constructor: the members already hold the packfile data, nothing is written.
    hkArray(hkFinishLoadedObjectFlag) {}
#ifdef HK_BV_TREE_STREAM_AGENT_DEFER_INLINES
    T* begin() const;
#else
    T* begin() const {
        return (T*)m_data;
    }
    // HYPOTHESIS: a non-const end() (BYTES: a const one lets the size load be shared with getSize()).
    T* end() {
        return begin() + m_size;
    }
#endif
    // Same as hkArrayBase::getSize; a member of each hkArray<T> (its out-of-line copies carry the element type,
    // e.g. hk_array_q218hk_linked_collidable14_collision_entry.o).
#if defined(HK_BV_TREE_STREAM_AGENT_DEFER_INLINES) || defined(HK_SIMULATION_DEFER_ARRAY_ACCESS)
    int getSize() const;
#else
    int getSize() const {
        return m_size;
    }
#endif
    // The flag test lives in its own inline function: this keeps the capacity load from being
    // shared with the size computation, as in the original code (hkVersionUtil, hkVersionRegistry).
    bool mustDeallocate() const {
        return (m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0;
    }
    // The flag is tested in place and the size taken through getCapacity(), which reloads the word (hkBvTreeAgent's
    // static queries, where copy propagation is off, keep the test as one clrrwi.).
    ~hkArray() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkThreadMemory::s_instance->deallocateChunk(m_data, getCapacity() * sizeof(T), 0x15);
        }
    }

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }
#ifdef HK_ARRAY_ASSIGN_TEST_IN_PLACE
    // The same assignment with the ownership flag tested in place and the element copy written out: units that copy arrays
    // next to 16-byte aligned locals keep the copy loop's registers this way.
    hkArray<T>& operator=(const hkArray<T>& other) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < other.m_size) {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
                hkThreadMemory::s_instance->deallocateChunk(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T), 0x15);
            }
            m_data = hkThreadMemory::s_instance->allocateChunk(other.m_size * sizeof(T), 0x15);
            m_capacityAndFlags = other.m_size | (m_capacityAndFlags & FORCE_SIGN_FLAG);
        }
        m_size = other.m_size;
        int n = m_size;
        int i;
        const T* src = (const T*)other.m_data;
        T* dst = (T*)m_data;
        for (i = 0; i < n; i++) {
            dst[i] = src[i];
        }
        return *this;
    }
#else
#ifdef HK_ARRAY_ASSIGN_TEST_FLAG_IN_PLACE // BYTES: opt-in; only the flag test differs, read through an accessor (hkBvTreeAgent)
    int getCapacityAndFlags() const {
        return m_capacityAndFlags;
    }
#endif
    hkArray<T>& operator=(const hkArray<T>& other) {
        if ((m_capacityAndFlags & CAPACITY_MASK) < other.m_size) {
#ifdef HK_ARRAY_ASSIGN_TEST_FLAG_IN_PLACE
            if ((getCapacityAndFlags() & DONT_DEALLOCATE_FLAG) == 0) {
#else
            if (mustDeallocate()) {
#endif
                hkThreadMemory::s_instance->deallocateChunk(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T), 0x15);
            }
            m_data = hkThreadMemory::s_instance->allocateChunk(other.m_size * sizeof(T), 0x15);
            m_capacityAndFlags = other.m_size | (m_capacityAndFlags & FORCE_SIGN_FLAG);
        }
        m_size = other.m_size;
        hkArray_copy<T>((T*)m_data, (const T*)other.m_data, m_size);
        return *this;
    }
#endif
    void reserve(int n) {
        if (n > getCapacity()) {
            reserveSmart(n);
        }
    }
    void reserveSmart(int n) {
        int capacity = getCapacity();
        if (capacity < n) {
            int c = capacity * 2;
            hkArrayUtil::_reserve(this, n < c ? c : n, sizeof(T));
        }
    }
    // Grows the size by n and returns the first new element (contents are not initialised).
    T* expandBy(int n) {
        int oldSize = m_size;
        int newSize = oldSize + n;
        if (getCapacity() < newSize) {
            int c = getCapacity() * 2;
            hkArrayUtil::_reserve(this, newSize < c ? c : newSize, sizeof(T));
        }
        m_size = newSize;
        return (T*)m_data + oldSize;
    }
    // HYPOTHESIS: the name. Returned as an hkBool (hkEntity::deallocateInternalArrays tests the byte).
    hkBool isEmpty() const {
        return m_size == 0;
    }
    // Drops the elements and frees the storage (unless it is not owned); keeps the FORCE_SIGN flag.
    void clearAndDeallocate() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkThreadMemory::s_instance->deallocateChunk(m_data, getCapacity() * sizeof(T), 0x15);
        }
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG | (m_capacityAndFlags & FORCE_SIGN_FLAG);
    }
    // Drops the elements, keeping the storage.
    void clear() {
        m_size = 0;
    }
    // Sets the element count, growing the storage first when needed (new elements are not initialised).
    void setSize(int n) {
        reserveSmart(n);
        m_size = n;
    }
    // Grows with copies of fill (shrinking just drops the size).
    void setSize(int n, const T& fill) {
        if (n > m_size) {
            int oldSize = m_size;
            reserveSmart(n);
            for (int i = oldSize; i < n; i++) {
                ((T*)m_data)[i] = fill;
            }
        }
        m_size = n;
    }
    // Opens a gap of numToInsert elements at index (the later elements move up) and returns its first element
    // (contents are not initialised).
    T* expandAt(int index, int numToInsert) {
        int newSize = m_size + numToInsert;
        int numToMove = m_size - index;
        reserve(newSize);
        T* dst = (T*)m_data + index + numToInsert;
        T* src = (T*)m_data + index;
#ifdef HK_ARRAY_EXPAND_AT_COPY_BACKWARDS // BYTES: opt-in; the helper's const count reuses the start index register
        hkArray_copyBackwards<T>((T*)m_data + index + numToInsert, (T*)m_data + index, numToMove);
#else
        for (int k = numToMove - 1; k >= 0; k--) {
            dst[k] = src[k];
        }
#endif
        m_size = newSize;
        return (T*)m_data + index;
    }
    // Same without the capacity check (the caller reserved the room).
    T* expandByUnchecked(int n) {
        int oldSize = m_size;
        m_size = oldSize + n;
        return (T*)m_data + oldSize;
    }
    void swap(hkArray<T>& other);
    // Both are called out of line everywhere in the target (hkWorldConstraintUtil::addConstraint, hkStructureLayout,
    // hkAgentNnMachine_AppendTrack, hkWorldOperationQueue::executeAllPending).
    void insertAt(int i, const T& t) __attribute__((never_inline));
    void insertAt(int i, const hkArray<T>& other) __attribute__((never_inline));

#ifdef HK_SIMULATION_DEFER_ARRAY_ACCESS
    const T& operator[](int i) const;
#else
    const T& operator[](int i) const {
        return ((const T*)m_data)[i];
    }
#endif
    // Appends an uninitialised element and returns it.
    T& expandOne() {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(this, sizeof(T));
        }
        return ((T*)m_data)[m_size++];
    }

    // Appends without checking the capacity (the caller has reserved it).
#ifdef HK_BV_TREE_STREAM_AGENT_DEFER_INLINES
    void pushBackUnchecked(const T& t);
#else
    void pushBackUnchecked(const T& t) {
        ((T*)m_data)[m_size++] = t;
    }
#endif
    void pushBack(const T& t) {
#ifdef HK_ARRAY_PUSH_BACK_CAPACITY_IN_LOCAL // MATCH-ONLY: opt-in; the aligned local only makes hkArray<hkMassElement>::pushBack compile with copy propagation off
        int capacity __attribute__((aligned(4))) = getCapacity();
        if (m_size == capacity) {
#else
        if (m_size == getCapacity()) {
#endif
            hkArrayUtil::_reserveMore(this, sizeof(T));
        }
        ((T*)m_data)[m_size++] = t;
    }
    T& operator[](int i) {
        return ((T*)m_data)[i];
    }
    int indexOf(const T& t) const {
        for (int i = 0; i < m_size; i++) {
            if (((const T*)m_data)[i] == t) {
                return i;
            }
        }
        return -1;
    }
    // Removes the element at index; the last element takes its place (order not kept).
    void removeAt(int index) {
        m_size--;
        ((T*)m_data)[index] = ((T*)m_data)[m_size];
    }
    void popBack() {
        m_size--;
    }
    // Removes the element at index, moving the later elements down one place (order kept).
    void removeAtAndCopy(int index) {
        m_size--;
        for (int i = index; i < m_size; i++) {
            ((T*)m_data)[i] = ((T*)m_data)[i + 1];
        }
    }
};

// Out-of-line template members (not inline: they are instantiated as separate functions).
template <typename T>
void hkArray<T>::insertAt(int i, const T& t) {
    hkArray<T> one((T*)&t, 1, 1);
    insertAt(i, one);
}

template <typename T>
void hkArray<T>::insertAt(int i, const hkArray<T>& other) {
    int n = other.m_size;
    int newSize = n + m_size;
    int numToMove = m_size - i;
    reserve(newSize);
    hkArray_copyBackwards<T>((T*)m_data + i + n, (T*)m_data + i, numToMove);
    hkArray_copyBackwards<T>((T*)m_data + i, (const T*)other.m_data, n);
    m_size = newSize;
}

template <typename T>
void hkArray<T>::swap(hkArray<T>& other) {
    void* d = m_data;
    m_data = other.m_data;
    other.m_data = d;
    int sz = m_size;
    m_size = other.m_size;
    other.m_size = sz;
    int cap = m_capacityAndFlags;
    m_capacityAndFlags = other.m_capacityAndFlags;
    other.m_capacityAndFlags = cap;
}

// Array with inline storage for N elements.
template <typename T, int N>
struct hkInplaceArray : hkArray<T> {
    T m_storage[N];

#ifdef HK_BV_TREE_STREAM_AGENT_DEFER_INLINES
    hkInplaceArray(int size = 0);
#else
    hkInplaceArray(int size = 0) : hkArray<T>(m_storage, size, N) {}
#endif
};

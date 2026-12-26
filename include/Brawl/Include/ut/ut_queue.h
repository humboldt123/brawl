#pragma once

#include <StaticAssert.h>
#include <types.h>

template <typename T, u32 C>
class utQueue {
    u16 m_size;
    u16 m_count; // number of queued elements
#ifdef GF_FILE_IO_MANAGER_THREAD
    friend class gfFileIOThread;
#endif
public:
    T m_elements[C];

    utQueue() {
        m_size = C;
        m_count = 0;
        T* p = m_elements;
        do {
            *p = 0;
            p++;
        } while (p < m_elements + C);
    }

    u32 size() const { return C; }
    // HYPOTHESIS: name; empties the queue (gfFileIOManager::setSyncMode).
    void clear() { m_count = 0; }
    u16 getCount() const { return m_count; }
    T get(u32 i) const { return m_elements[i]; }
    void push(T value) {
        u16 idx = m_count;
        m_count = idx + 1;
        m_elements[idx] = value;
    }
    // HYPOTHESIS: name; drops the front element, shifting the rest down (gfFileIOThread::run).
    void pop() {
        if (--m_count != 0) {
            for (u16 i = 0; i < m_count; i++) {
                m_elements[i] = m_elements[i + 1];
            }
        } else {
            m_elements[0] = 0;
        }
    }
    // HYPOTHESIS: removes the first queued element equal to value, shifting the rest down.
    bool remove(T value) {
        bool removed = false;
        for (u32 i = 0; i < m_count; i++) {
            if (m_elements[i] == value) {
                for (i++; i < m_count; i++) {
                    m_elements[i - 1] = m_elements[i];
                }
                // BYTES: the index is a value of its own; m_elements[m_count - 1] is folded into another address form.
                u32 last = m_count - 1;
                m_elements[last] = 0;
                m_count--;
                removed = true;
                break;
            }
        }
        return removed;
    }
};

#pragma once
// The library's bitset as code of the RELs uses it. The text is the one of sq_adventure.cpp, after
// include/sibling/MSL_C++/include/bitset (that copy needs headers that game units cannot reach).
// <bitset> (include/OpenRVL/include/stl/bitset) uses it in place of its declarations when MU_ADV_SEAL_IMPL is defined.

#include <types.h>

extern "C" int fprintf(void* file, const char* format, ...);
extern "C" void abort();
extern "C" char __files[];

namespace std {
    template <class OutputIt, class Size, class T>
    inline OutputIt fill_n(OutputIt first, Size count, const T& value) {
        for (; count > 0; count--, first++) {
            *first = value;
        }
        return first;
    }

    inline void __msl_error(const char* message) {
        fprintf(__files + 0xA0, message);
        abort();
    }

    template <size_t N>
    class __bitset_base {
    public:
        void set(size_t pos, bool val) {
            size_t i = pos / (sizeof(size_t) * 8);
            size_t mask = 1 << (pos % (sizeof(size_t) * 8));
            if (val) {
                data[i] |= mask;
            } else {
                data[i] &= ~mask;
            }
        }
        void reset() { fill_n(data, N, 0); }
        void reset(size_t pos) {
            size_t i = pos / (sizeof(size_t) * 8);
            data[i] &= ~(1 << ((int)pos & (sizeof(size_t) * 8 - 1)));
        }
        bool test(size_t pos) const {
            size_t i = pos / (sizeof(size_t) * 8);
            size_t mask = 1 << (pos % (sizeof(size_t) * 8));
            return data[i] & mask;
        }
        bool any() const {
            for (int i = 0; i < N; i++) {
                if (data[i] != 0) {
                    return true;
                }
            }
            return false;
        }

    private:
        size_t data[N];
    };

    template <>
    class __bitset_base<1> {
    public:
        void set(size_t pos, bool val) {
            size_t mask = 1UL << pos;
            if (val) {
                data |= mask;
            } else {
                data &= ~mask;
            }
        }
        void reset() { data = 0; }
        void reset(size_t pos) { data &= ~(1UL << pos); }
        bool test(size_t pos) const { return data & (1UL << pos); }
        bool any() const { return data != 0; }

    private:
        size_t data;
    };

    template <size_t N>
    class bitset : private __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> {
    public:
        typedef __bitset_base<(N - 1) / (sizeof(size_t) * 8) + 1> base;

        class reference {
            friend class bitset;

        public:
            reference& operator=(bool val) {
                ptr->set(index, val);
                return *this;
            }
            operator bool() const { return ptr->test(index); }

        private:
            reference(bitset* p, size_t i) : ptr(p), index(i) { }

            bitset* ptr;
            size_t index;
        };

        reference operator[](size_t pos) { return reference(this, pos); }

        bitset<N>& set(size_t pos, bool val = true) {
            if (pos >= N) {
                __msl_error("index out of range of bitset::set");
            }
            base::set(pos, val);
            return *this;
        }
        bitset<N>& reset() {
            base::reset();
            return *this;
        }
        bitset<N>& reset(size_t pos) {
            if (pos >= N) {
                __msl_error("index out of range of bitset::reset");
            }
            base::reset(pos);
            return *this;
        }
        bool test(size_t pos) const {
            if (pos >= N) {
                __msl_error("index out of range of bitset::test");
            }
            return base::test(pos);
        }
        bool any() const { return base::any(); }
    };
}

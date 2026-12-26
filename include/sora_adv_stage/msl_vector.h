#pragma once

#include <algorithm>
#include <new>
#include <types.h>

// HYPOTHESIS: the MSL vector the adventure stage units use. The map gives std::vector, std::allocator and the comparator vecYsoat, and
// an iterator template on the vector whose own name it cuts off: __unkn_iterator is a placeholder (the map only shows that
// the name starts with "__" and has 15 characters, 73 with its arguments). The growth policy and the two messages are those
// of the MSL vector (stderr and abort, the units have no exceptions), as in gf_3d_scene.cpp.
// The C library (no header in the include path declares these); stderr is the third stream (+0xA0).
extern "C" int fprintf(void* file, const char* format, ...);
extern "C" void abort();
extern u8 __files[];

namespace std {

template <class T>
class allocator { };

template <class Container, class Pointer>
class __unkn_iterator {
    Pointer ptr_;

public:
    explicit __unkn_iterator(Pointer ptr) : ptr_(ptr) { }
    typename Container::value_type& operator*() const { return *ptr_; }
    __unkn_iterator& operator++() {
        ++ptr_;
        return *this;
    }
    __unkn_iterator operator++(int) {
        __unkn_iterator it(*this);
        ++ptr_;
        return it;
    }
    __unkn_iterator& operator--() {
        --ptr_;
        return *this;
    }
    __unkn_iterator operator--(int) {
        __unkn_iterator it(*this);
        --ptr_;
        return it;
    }
    __unkn_iterator& operator+=(long n) {
        ptr_ += n;
        return *this;
    }
    __unkn_iterator operator+(long n) const {
        __unkn_iterator it(*this);
        it += n;
        return it;
    }
    __unkn_iterator operator-(long n) const { return __unkn_iterator(ptr_ - n); }
    long operator-(const __unkn_iterator& it) const { return ptr_ - it.ptr_; }
    bool operator==(const __unkn_iterator& it) const { return ptr_ == it.ptr_; }
    bool operator!=(const __unkn_iterator& it) const { return ptr_ != it.ptr_; }
    bool operator<(const __unkn_iterator& it) const { return ptr_ < it.ptr_; }
    bool operator>=(const __unkn_iterator& it) const { return !(*this < it); }
};

inline void __msl_error(const char* message) {
    fprintf(__files + 0xA0, message);
    abort();
}

#ifdef MSL_VECTOR_LENGTH_ERROR_TEXT
// BYTES: st_adventure2 has the text as local data between its gimmick names, so the unit passes its own string.
static inline void __vector_length_error() {
    fprintf(__files + 0xA0, MSL_VECTOR_LENGTH_ERROR_TEXT);
    abort();
}
#else
inline void __vector_length_error() { __msl_error("vector length error"); }
#endif

inline void __vector_alloc_error() {
    fprintf(__files + 0xA0, "Memory allocation failure");
    abort();
}

template <class T, class Allocator>
class __vec_deleter {
protected:
    T* data_;
    u32 size_;
    u32 capacity_;

    __vec_deleter() : data_(NULL), size_(0), capacity_(0) { }
    ~__vec_deleter() {
        if (data_ != NULL) {
            clear();
            operator delete(data_);
        }
    }

public:
    void clear() { erase(size_); }
    void erase(u32 count) {
        u32& size = size_;
        size -= count;
    }
    u32 size() const { return size_; }
    const u32& capacity() const { return capacity_; }
    u32 max_size() const { return 0xFFFFFFFF / sizeof(T); }
};

// HYPOTHESIS: the buffer push_back builds with free room at the front before it swaps it into the vector (the names of
// this class, of the class between vector and __vec_deleter and of the growth helper are unknown; the destructor of the
// vector shows that there is one more class between the two).
template <class T>
struct __vec_split_buffer {
    T* data_;
    u32 size_;
    u32 capacity_;
    u32& vectorCapacity_;
    u32 front_;

    __vec_split_buffer(u32& capacity) : data_(NULL), size_(0), capacity_(0), vectorCapacity_(capacity), front_(0) { }
    ~__vec_split_buffer() {
        if (data_ != NULL) {
            size_ = 0;
            operator delete(data_);
        }
    }
    void allocate(u32 capacity, const u32& front) {
        if (capacity > 0xFFFFFFFF / sizeof(T)) {
            __vector_length_error();
        }
        T* data = static_cast<T*>(operator new(capacity * sizeof(T)));
        if (data == NULL) {
            __vector_alloc_error();
        }
        data_ = data;
        capacity_ = capacity;
        front_ = front;
    }
    void push_back(const T& value) {
        *(data_ + front_ + size_) = value;
        ++size_;
    }
};

template <class T, class Allocator>
class __vec_storage : public __vec_deleter<T, Allocator> {
protected:
    // 60 percent more room up to a third of the maximum, 50 percent up to two thirds, else the maximum.
    u32 grownCapacity(u32 needed) const {
        u32 capacity = this->capacity_;
        if (needed > this->max_size() - capacity) {
            __vector_length_error();
        }
        if (capacity < this->max_size() / 3) {
            return capacity + max<u32>((capacity + 1) * 3 / 5, needed);
        }
        if (capacity < this->max_size() / 3 * 2) {
            return capacity + max<u32>((capacity + 1) / 2, needed);
        }
        return this->max_size();
    }

public:
    void push_back(const T& value) {
        if (this->size_ < this->capacity()) {
            this->size_ = this->size_ + 1;
            this->data_[this->size_ - 1] = value;
        } else {
            if (this->max_size() - this->capacity_ < 1) {
                __vector_length_error();
            }
            __vec_split_buffer<T> buffer(this->capacity_);
            buffer.allocate(grownCapacity(this->size_ + 1 - this->capacity_), this->size_);
            buffer.push_back(value);
            T* first = this->data_;
            T* src = first + this->size_;
            T* dst = buffer.data_ + buffer.front_;
            while (src > first) {
                --src;
                --dst;
                new (dst) T(*src);
                --buffer.front_;
                ++buffer.size_;
            }
            this->size_ = 0;
            swap(this->capacity_, buffer.capacity_);
            swap(this->data_, buffer.data_);
            swap(this->size_, buffer.size_);
        }
    }
};

template <class T, class Allocator = allocator<T> >
class vector : public __vec_storage<T, Allocator> {
public:
    typedef T value_type;
    typedef __unkn_iterator<vector, T*> iterator;

    vector() { }
    ~vector() { }
    iterator begin() { return iterator(this->data_); }
    iterator end() { return iterator(this->data_ + this->size_); }
    T& operator[](u32 index) { return this->data_[index]; }
    void push_back(const T& value) { __vec_storage<T, Allocator>::push_back(value); }
};

} // namespace std

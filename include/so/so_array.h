#pragma once

#include <StaticAssert.h>
#include <so/so_connectable.h>
#include <so/so_general_flag.h>
#include <so/so_null.h>
#include <types.h>
#include <so/so_array_vector_calculator.h>
#include <bitset>

#include <so/so_set.h>

template <class T>
class soArrayFixed : public soNullableInterface {
public:

#ifndef SO_ARRAY_FIXED_PURE_IS_NULL
    virtual bool isNull() const { return false; }
#endif
    virtual T& at(s32 index) = 0;
    virtual const T& at(s32 index) const = 0;
    virtual s32 size() const = 0;
#ifdef SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
    virtual bool isEmpty() const;
#else
    virtual bool isEmpty() const { return this->size() == 0; }
#endif
#ifdef SO_EFFECT_ARRAY_DTOR_EXTERN
    // BYTES: soEffectModuleImpl emits this destructor out of line and still inlines it into the list destructor.
    virtual ~soArrayFixed();
#else
    virtual ~soArrayFixed() { };
#endif
};

#ifdef SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
template <class T>
bool soArrayFixed<T>::isEmpty() const { return this->size() == 0; }
#endif

template<typename T>
#if defined(IT_ITEM_OBSERVER_CTORS) || defined(SO_NULL_UNIT)
class soArrayFixedNull : public soArrayFixed<T> {
#else
class soArrayFixedNull : soArrayFixed<T> {
#endif
public:
#ifndef SO_NULL_UNIT
    virtual bool isNull() const { return true; }
#endif
    virtual T& at(s32 index) {
        static T m_nullElement;
        return m_nullElement;
    };
    virtual const T& at(s32 index) const {
        static T m_nullElement;
        return m_nullElement;
    };
    virtual s32 size() const { return 0; }
#ifdef SO_NULL_UNIT // BYTES: the original declaration order
    virtual bool isNull() const { return true; }
#endif
    virtual ~soArrayFixedNull() { }
};

template <class T>
class soArrayContractible : public soArrayFixed<T> {
public:
#ifdef SO_EFFECT_ARRAY_DTOR_EXTERN
    // BYTES: soEffectModuleImpl emits this destructor out of line and still inlines it into the list destructor.
    virtual ~soArrayContractible();
#elif defined(SO_ARRAY_CONTRACTIBLE_TABLE_OUT_OF_CLASS)
    // Defined after the class, as the table's constructor and destructor are: the compiler then instantiates them with
    // the other pending template members at the end of the unit (see soArrayContractibleTable).
    // BYTES: never_inline keeps the native call from the table's destructor.
    virtual ~soArrayContractible() __attribute__((never_inline));
#elif defined(SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE)
    // BYTES: preserve the native out-of-line teardown chain in the owning unit.
    virtual ~soArrayContractible() __attribute__((never_inline)) { }
#else
    virtual ~soArrayContractible() { }
#endif
    virtual void shift() = 0;
    virtual void pop() = 0;
    virtual void clear() = 0;
};

template<typename T>
class soArrayContractibleTable : public soArrayContractible<T>,
                                 public soConnectable<soArrayContractibleTable<T> > {
    T* m_elements;
    s32 m_size;
public:
    soArrayContractibleTable() : m_elements(nullptr), m_size(0) { }
    // HYPOTHESIS: explicit copy constructor (with the same null-elements -> size 0 fixup as the
    // (T*, s32) constructor); seen inlined at the start of soTransitionModuleImpl::notifyEventAnimCmd
    // and in soGeneralTerm::getArgList.
#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_COPY_EXTERN
    // A unit whose original calls sora_melee's copy constructor (the sora_enemy link module's anim cmd argument list).
    soArrayContractibleTable(const soArrayContractibleTable& other);
#else
    soArrayContractibleTable(const soArrayContractibleTable& other)
        : soConnectable<soArrayContractibleTable<T> >(other), m_elements(other.m_elements), m_size(other.m_size) {
#if defined(IT_KINETIC_MODULE_IMPL_FULL) || defined(IT_CUSTOMIZER_BOOL_HOOKS) || defined(SO_ABNORMAL_MODULE_SONULL_BASE) \
    || defined(SO_GROUND_MODULE_IMPL_CTOR)
        // MATCH-ONLY: the item kinetic module and the attack and ground modules' anim cmd handlers test the copied pointer.
        if (!m_elements) {
#else
        if (!other.m_elements) {
#endif
            m_size = 0;
        }
    }
#endif
#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_OUT_OF_CLASS
    // A unit that builds a table in an out-of-line constructor of its own (the Pikmin article's parameter accesser):
    // the native unit emits the table's destructors after its owner's destructor and the table's virtual functions
    // after every other template's, which is the order of members defined outside the class (the table's vtable is
    // first stored when this constructor is instantiated, at the end of the unit).
    soArrayContractibleTable(T* elmnts, s32 size);
#elif defined(SO_ARRAY_CONTRACTIBLE_TABLE_DEFERRED)
    // A unit that casts to a table and assigns a new one (soMotionDataAccesser::setData): the constructor, destructor and
    // clear() are defined after the class, so their instances and the table's vtable come at the end of the unit.
    soArrayContractibleTable(T* elmnts, s32 size);
#else
    soArrayContractibleTable(T* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
        if (!elmnts) {
            this->m_size = 0;
        }
    }
#endif

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_OUT_OF_CLASS
    // BYTES: never_inline keeps the native call from the owner's destructor.
    virtual ~soArrayContractibleTable() __attribute__((never_inline));
#elif defined(SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE)
    // BYTES: preserve the native out-of-line teardown chain in the owning unit.
    virtual ~soArrayContractibleTable() __attribute__((never_inline)) { }
#elif defined(SO_ARRAY_CONTRACTIBLE_TABLE_DTOR_EXTERN)
    // A unit whose original calls sora_melee's copies and emits none of its own.
    virtual ~soArrayContractibleTable();
#elif defined(SO_ARRAY_CONTRACTIBLE_TABLE_DEFERRED)
    virtual ~soArrayContractibleTable();
#else
    virtual ~soArrayContractibleTable() { }
#endif

    soArrayContractibleTable& operator=(const soArrayContractibleTable& other) {
        if (this == &other)
            return *this;
        soConnectable<soArrayContractibleTable<T> >::operator=(other);
#if defined(SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_PLAIN) || defined(IT_CUSTOMIZER_BOOL_HOOKS)
        // Opt-in (wn_kirby_pikmin.cpp and BaseItem::activate): the test reads the copied pointer.
        m_elements = other.m_elements;
        m_size = other.m_size;
        if (!m_elements)
            m_size = 0;
#else
        const bool noElements = (other.m_elements == nullptr);
        m_elements = other.m_elements;
        m_size = other.m_size;
        if (noElements)
            m_size = 0;
#endif
        return *this;
    }

    virtual T& at(s32 index) { return atSub(index); }
    virtual const T& at(s32 index) const { return atSub(index); }

    virtual void shift() {
        if (!this->isEmpty()) {
            if (m_size > 0) {
                if (--m_size <= 0) {
                    m_elements = nullptr;
                } else {
                    m_elements++;
                }
            } else if (this->m_link) {
                this->m_link->shift();
            }
        }
    }

    virtual void pop() {
        if (this->m_link && !this->m_link->isEmpty()) {
            this->m_link->pop();
        } else if (m_size > 0) {
            m_size--;
        }
    }

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_DEFERRED
    virtual void clear();
#else
    virtual void clear() {
        if (this->m_link) {
            this->m_link->clear();
        }
        m_elements = nullptr;
        m_size = 0;
    }
#endif

    virtual s32 size() const {
        s32 res = m_size;
        if (!m_elements) {
            res = 0;
        }
        if (this->m_link) {
            return res + this->m_link->size();
        }
        return res;
    }

    bool isNull() const { return false; }

    virtual T& atSub(s32 index) const {
        if (index >= m_size && this->m_link) {
            return this->m_link->at(index - m_size);
        }
        return m_elements[index];
    }
};

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_DEFERRED
template <typename T>
soArrayContractibleTable<T>::soArrayContractibleTable(T* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        this->m_size = 0;
    }
}

template <typename T>
soArrayContractibleTable<T>::~soArrayContractibleTable() { }

template <typename T>
void soArrayContractibleTable<T>::clear() {
    if (this->m_link) {
        this->m_link->clear();
    }
    m_elements = nullptr;
    m_size = 0;
}
#endif

template<typename T>
class soArrayContractibleNull : public soArrayContractible<T> {

public:
#ifndef SO_NULL_UNIT
    bool isNull() const { return true; }
#endif
    virtual T& at(s32 index) {
        static T nullObject;
        return nullObject;
    }
    virtual const T& at(s32 index) const {
        static T nullObject;
        return nullObject;
    }
    virtual s32 size() const {
        return 0;
    }
#ifdef SO_NULL_UNIT
    soArrayContractibleNull();
    virtual ~soArrayContractibleNull();
#else
    virtual ~soArrayContractibleNull() { }
#endif
    virtual void shift() { }
    virtual void pop() { }
    virtual void clear() { }
#ifdef SO_NULL_UNIT // BYTES: the original declaration order
    bool isNull() const { return true; }
#endif
};
#ifdef SO_NULL_UNIT // BYTES: outside the class, as soArrayNull's
template <class T>
soArrayContractibleNull<T>::soArrayContractibleNull() { }
template <class T>
soArrayContractibleNull<T>::~soArrayContractibleNull() { }
#endif

template <class T>
class soArray : public soArrayContractible<T> {
public:
#ifdef SO_EFFECT_ARRAY_DTOR_EXTERN
    // BYTES: soEffectModuleImpl emits this destructor out of line and still inlines it into the list destructor.
    virtual ~soArray();
#else
    virtual ~soArray() {};
#endif

    virtual void unshift(const T&) = 0;
    virtual void push(const T&) = 0;
    virtual void insert(s32, const T&) = 0;
    virtual void erase(s32) = 0;
    virtual s32 capacity() const = 0;
    virtual bool isFull() const = 0;
    virtual void set(s32 startingIndex, const T& element, s32 numIndicesToSet) = 0;
};

#ifndef SO_ARRAY_NULL_IN_CLASS
template <class T>
class soArrayNull : public soArray<T> {

public:
    virtual bool isNull() const;
    virtual T& at(s32 index);
    virtual const T& at(s32 index) const;
    virtual s32 size() const;
#if defined(WN_WEAPON_BUILDER) && !defined(WN_MARIO_FIREBALL_UNIT) // BYTES: the article RELs call the sora_melee instances
    virtual ~soArrayNull();
#else
    virtual ~soArrayNull() { }
#endif
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual void unshift(const T&);
    virtual void push(const T&);
    virtual void insert(s32, const T&);
    virtual void erase(s32);
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual void set(s32 startingIndex, const T& element, s32 numIndicesToSet);

#if defined(WN_WEAPON_BUILDER) && !defined(WN_MARIO_FIREBALL_UNIT) && !defined(FT_POKETRAINER_ARRAY_NULL_INLINE)
    soArrayNull();
#else
    soArrayNull() { }
#endif
    soArrayNull(s32 size, s32 = 0) { }
#ifdef WN_MARIO_FIREBALL_UNIT
    soArrayNull(s32 size, const T& element, s32 = 0) { }
#else
    soArrayNull(s32 size, const T& element, s32) { }
#endif
#ifdef SO_ARRAY_NULL_TWO_ARG_CTOR
    soArrayNull(s32 size, const T& element) { }
#endif
};

// Out-of-class definitions so individual members can be instantiated (and linked) on their own.
template <class T>
bool soArrayNull<T>::isNull() const { return true; }
template <class T>
T& soArrayNull<T>::at(s32 index) {
    static T m_nullElement;
    return m_nullElement;
}
template <class T>
const T& soArrayNull<T>::at(s32 index) const {
    static T m_nullElement;
    return m_nullElement;
}
template <class T>
s32 soArrayNull<T>::size() const { return 0; }
template <class T>
void soArrayNull<T>::shift() { return; }
template <class T>
void soArrayNull<T>::pop() { return; }
template <class T>
void soArrayNull<T>::clear() { return; }
template <class T>
void soArrayNull<T>::unshift(const T&) { return; }
template <class T>
void soArrayNull<T>::push(const T&) { return; }
template <class T>
void soArrayNull<T>::insert(s32, const T&) { return; }
template <class T>
void soArrayNull<T>::erase(s32) { return; }
template <class T>
s32 soArrayNull<T>::capacity() const { return 0; }
template <class T>
bool soArrayNull<T>::isFull() const { return true; }
template <class T>
void soArrayNull<T>::set(s32 startingIndex, const T& element, s32 numIndicesToSet) { }
#endif

template <typename ElementTy, typename IndexTy>
struct soArrayListUnit {
    u8 m_inUse : 1;
    ElementTy m_element;
    IndexTy m_prev;
    IndexTy m_next;

    static const s32 End = -1;

#ifdef SO_EFFECT_LIST_UNIT_CTOR_EXTERN
    // BYTES: soEffectModuleImpl emits the list-unit constructor out of line.
    soArrayListUnit();
#else
    soArrayListUnit() : m_inUse(false), m_prev(End), m_next(End) { }
#endif
    ~soArrayListUnit() { }

    void setNext(IndexTy n) { m_next = n; }
};

template <typename T>
class soEnumerator : public soNullable {
public:
    virtual bool next() = 0;
    virtual bool hasNext() const = 0;
    virtual bool isEnd() const = 0;
    virtual T& getCurrent() const = 0;
#ifdef SO_EFFECT_ENUMERATOR_DTOR
    // BYTES: soEffectModuleImpl emits an empty enumerator destructor and inlines it into the derived one.
    virtual ~soEnumerator() { }
#elif defined(SO_ARRAY_LIST_CTOR_FLAG)
    // BYTES: the Pikmin troops manager unit emits the enumerator base destructor and calls it out of line.
    virtual ~soEnumerator() __attribute__((never_inline)) = 0;
#else
    virtual ~soEnumerator() = 0;
#endif
};

template <typename ElementTy, typename IndexTy>
struct soArrayListEnumerator : public soEnumerator<ElementTy> {
    soArrayListUnit<ElementTy, IndexTy>* m_units;
    s32 m_next;

    static const s32 End = -1;
public:
    soArrayListEnumerator() : m_units(nullptr), m_next(End) { }
    soArrayListEnumerator(soArrayListUnit<ElementTy, IndexTy>* units, s32 next) :
        m_units(units), m_next(next) { }
    s32 getNext() const { return m_next; }

    // TODO: verify whether ft_pikmin code triggers the generation
    // of an implicitly-defined copy-assign and copy-ctor

    virtual bool next() {
        if (!hasNext()) {
            m_next = End;
            return false;
        }
        m_next = m_units[m_next].m_next;
        return true;
    }

    virtual bool hasNext() const {
        return m_units[m_next].m_next >= 0;
    }

    virtual bool isEnd() const {
        return m_next < 0;
    }

#ifdef SO_ARRAY_LIST_CTOR_FLAG
    // BYTES: the Pikmin troops manager unit keeps the enumerator's current-element accessor out of line.
    virtual ElementTy& getCurrent() const __attribute__((never_inline)) {
        return m_units[m_next].m_element;
    }
#else
    virtual ElementTy& getCurrent() const {
        return m_units[m_next].m_element;
    }
#endif

    virtual ~soArrayListEnumerator() { }
};

// A dynamic array of soArrayListUnits, but with a fixed maximum capacity.
// Each unit has a logical "position" corresponding to an actual "index"
// in the internal array. This distinction is implemented via an intrusive
// doubly-linked list connecting the units; see getArrayIndex for details.
// MATCH-ONLY: The capacity-64 figure-archive helper reuses its extracted index.
// Other observed specializations load the bitfield again.
class itFigureArchive;
template <typename T, s32 C>
struct soArrayListUsesCachedFreeIndex { enum { value = false }; };
template <>
struct soArrayListUsesCachedFreeIndex<itFigureArchive*, 64> { enum { value = true }; };

// Node-link loads/stores are bytes at smaller observed capacities,
// and signed halfwords in the capacity-128 archive list.
template <s32 C>
struct soArrayListIndexType { typedef s8 type; };
template <>
struct soArrayListIndexType<128> { typedef s16 type; };

template <typename T, s32 C>
class soArrayList : public soArray<T> {
    typedef typename soArrayListIndexType<C>::type IndexTy;
    // The index of the next available free unit in the list
    s32 m_freeIndex : sizeof(bit_width<C>) + 1;
    // The index of logical position 0
    s32 m_topIndex : sizeof(bit_width<C>) + 1;
    // The index of logical position size() - 1
    s32 m_lastIndex : sizeof(bit_width<C>) + 1;
    // The current number of allocated units
    s32 m_size : sizeof(bit_width<C>) + 1;

    soArrayListUnit<T, IndexTy> m_units[C];

    // Allocate an soArrayListUnit from the internal list,
    // incrementing the size and returning the index of the
    // allocated unit. If idx is negative, get the next available
    // free unit. In practice, idx is always negative
    s32 shiftFreeArrayIndex(s32 idx);
    // Get the index of the element at position pos
    s32 getArrayIndex(s32 pos) const;
    // Make space in the list such that a new element may be assigned
    // to the returned index, if space is available. The index returned
    // corresponds to the logical position prevPos+1
    s32 insertSub(s32 prevPos, s32 where = End);
    // Make all necessary updates to the internal linked list of units
    // to erase the element at idx
    void eraseSub(s32 idx);

    s32 getFreeIndex() const { return m_freeIndex; }

    // Mark the element at idx as deleted, and set idx to m_freeIndex
    void clearElement(s32 idx) {
        if (idx >= 0) {
            m_units[idx].m_next = m_freeIndex;
            m_units[idx].m_prev = End;
            m_units[idx].m_inUse = false;
            if (m_freeIndex > 0)
                m_units[idx].m_prev = idx;
            m_freeIndex = idx;
            m_size--;
        }
    }

    static const s32 End = -1;
public:
    // Note that the call to clear() immediately overwrites a 0 to m_freeIndex, so
    // allocations begin at the start of the fixed internal array.
    soArrayList() : m_freeIndex(End), m_topIndex(End), m_lastIndex(End) {
        clear();
    }
#ifdef SO_ARRAY_LIST_CTOR_FLAG
    // MATCH-ONLY: the Pikmin troops manager calls the list constructor from sora_melee with a zero second argument.
    soArrayList(s32 flag);
#endif

#ifdef SO_ARRAY_LIST_CTOR_FLAG_DEFINE
    // MATCH-ONLY: sora_melee's out-of-line list constructor taking an ignored argument.
    soArrayList(s32 flag) : m_freeIndex(End), m_topIndex(End), m_lastIndex(End) {
        clear();
    }
#endif

    virtual bool isNull() const;

    virtual T& at(s32 i);

    virtual const T& at(s32 i) const;

    virtual s32 size() const;

#ifdef SO_ARRAY_LIST_DTOR_EXTERN
    // BYTES: the Enemy unit calls the list destructor of sora_melee (no weak copy).
    virtual ~soArrayList();
#else
    virtual ~soArrayList() { }
#endif

    // Erase the element in the first position
    virtual void shift();

    // Erase the element in the last position
    virtual void pop();

    // Erase all elements of the list, resetting the bitfields and linked list
    virtual void clear();

    // Prepend elm to the list, if space is available
    virtual void unshift(const T& elm);

    // Append elm to the list, if space is available
    virtual void push(const T& elm);

    // Insert elm at position i of the list, if i is in range and space is
    // available
    virtual void insert(s32 pos, const T& elm);

    // Erase the element at position pos
    virtual void erase(s32 pos);

    virtual s32 capacity() const;

    virtual bool isFull() const;

    // Starting at position pos, assign elm to consecutive elements, stopping
    // when either count or the end of the list has been reached
    virtual void set(s32 pos, const T& elm, s32 count);

    // TODO: check implicit generation by <wnPikminPikmin*, 10> for these two
#ifdef SO_EFFECT_ENUMERATOR_OUT_OF_LINE
    // BYTES: soEffectModuleImpl calls this out of line (removeCommonPreserver).
    soArrayListEnumerator<T, IndexTy> getEnumerator() __attribute__((never_inline)) {
        return soArrayListEnumerator<T, IndexTy>(m_units, m_topIndex);
    }
#else
    soArrayListEnumerator<T, IndexTy> getEnumerator() {
        return soArrayListEnumerator<T, IndexTy>(m_units, m_topIndex);
    }
#endif

    // Erase the element at position enm.getNext()
#ifdef SO_ARRAY_LIST_CTOR_FLAG
    // BYTES: the Pikmin troops manager calls the enumerator erase from sora_melee out of line.
    void erase(const soArrayListEnumerator<T, IndexTy>& enm);
#elif defined(SO_EFFECT_ENUMERATOR_OUT_OF_LINE)
    // BYTES: soEffectModuleImpl::removeCommonPreserver loads the index again for the erase, so it is read through a
    // non-const enumerator.
    void erase(soArrayListEnumerator<T, IndexTy>& enm) {
        eraseSub(enm.m_next);
    }
#else
    void erase(const soArrayListEnumerator<T, IndexTy>& enm) {
        eraseSub(enm.getNext());
    }
#endif

    soArrayListUnit<T, IndexTy>* getUnits() { return m_units; }
#ifdef SO_ARRAY_LIST_UNIQ_HELPERS
    T& atArrayIndex(s32 idx) {
        if (this->isEmpty() != true && idx >= 0)
            static_cast<void>(capacity());
        return m_units[idx].m_element;
    }
    const T& atArrayIndex(s32 idx) const {
        if (this->isEmpty() != true && idx >= 0)
            static_cast<void>(capacity());
        return m_units[idx].m_element;
    }
    s32 getTopIndex() const { return m_topIndex; }
    bool isInUse(s32 idx) const {
        if (idx < 0 || idx >= capacity())
            return false;
        return m_units[idx].m_inUse != 0;
    }
    s32 insertSubPublic(s32 prevPos, s32 where = End) { return insertSub(prevPos, where); }
    void eraseSubPublic(s32 idx) { eraseSub(idx); }
#endif
};

// Individual definitions permit explicit list member instantiations.
// BYTES: split-unit weak-copy ownership: range units omit definitions owned by other reconstructed ranges.
template <typename T, s32 C>
bool soArrayList<T, C>::isNull() const {
        return false;
    }

template <typename T, s32 C>
T& soArrayList<T, C>::at(s32 i) {
        s32 idx = getArrayIndex(i);
        if (this->isEmpty() != true && idx >= 0)
            static_cast<void>(capacity());
        return m_units[idx].m_element;
    }

template <typename T, s32 C>
const T& soArrayList<T, C>::at(s32 i) const {
        s32 idx = getArrayIndex(i);
        if (this->isEmpty() != true && idx >= 0)
            static_cast<void>(capacity());
        return m_units[idx].m_element;
    }

#ifndef SO_ARRAY_LIST_EXTERNAL_QUERY_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_size
template <typename T, s32 C>
s32 soArrayList<T, C>::size() const {
        return m_size;
    }
#endif
#endif

template <typename T, s32 C>
void soArrayList<T, C>::shift() {
        eraseSub(getArrayIndex(0));
    }

template <typename T, s32 C>
void soArrayList<T, C>::pop() {
        eraseSub(getArrayIndex(size() - 1));
    }

template <typename T, s32 C>
void soArrayList<T, C>::clear() {
        m_freeIndex = 0;
        m_topIndex = End;
        m_lastIndex = End;
        m_size = 0;

        if (capacity() == 1) {
            m_units[0].m_prev = End;
            m_units[0].m_next = End;
            m_units[0].m_inUse = false;
        } else {
            for (s32 i = 0; i < capacity(); i++) {
                m_units[i].m_prev = i - 1;
                m_units[i].m_next = i + 1;
                m_units[i].m_inUse = false;
            }
            m_units[capacity() - 1].setNext(End);
        }
    }

template <typename T, s32 C>
void soArrayList<T, C>::unshift(const T& elm) {
        s32 idx = insertSub(-1);
        if (idx >= 0)
            m_units[idx].m_element = elm;
    }

template <typename T, s32 C>
void soArrayList<T, C>::push(const T& elm) {
        s32 idx = insertSub(size() - 1);
        if (idx >= 0)
            m_units[idx].m_element = elm;
    }

template <typename T, s32 C>
void soArrayList<T, C>::insert(s32 pos, const T& elm) {
        s32 idx = insertSub(pos - 1);
        if (idx >= 0)
            m_units[idx].m_element = elm;
    }

template <typename T, s32 C>
void soArrayList<T, C>::erase(s32 pos) {
        eraseSub(getArrayIndex(pos));
    }

#ifndef SO_ARRAY_LIST_EXTERNAL_QUERY_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_capacity
template <typename T, s32 C>
s32 soArrayList<T, C>::capacity() const {
        return C;
    }
#endif
#endif

#ifndef SO_ARRAY_LIST_EXTERNAL_QUERY_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_isFull
template <typename T, s32 C>
bool soArrayList<T, C>::isFull() const {
        return m_freeIndex < 0;
    }
#endif
#endif

template <typename T, s32 C>
void soArrayList<T, C>::set(s32 pos, const T& elm, s32 count) {
        if (count) {
            if (count + pos >= size())
                count = size() - pos;
            s32 curr = m_topIndex;
            while (count > 0) {
                if (pos > 0)
                    pos--;
                else {
                    m_units[curr].m_element = elm;
                    count--;
                }
                if ((curr = m_units[curr].m_next) < 0)
                    break;
            }
        }
    }

#ifndef SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_shiftFreeArrayIndex
template <typename T, s32 C>
s32 soArrayList<T, C>::shiftFreeArrayIndex(s32 idx) {
    if (isFull() == true)
        return End;
    if (idx < 0) {
        s32 freeIndex = soArrayListUsesCachedFreeIndex<T, C>::value ? m_freeIndex : getFreeIndex();
        m_freeIndex = m_units[soArrayListUsesCachedFreeIndex<T, C>::value ? freeIndex : m_freeIndex].m_next;
        if (m_freeIndex > 0)
            m_units[m_freeIndex].m_prev = End;
        m_size++;
        return freeIndex;
    }

    // Note: the remainder of this function is unused, since
    // all callers pass -1 for idx. It apparently removes the
    // soArrayListUnit at position idx from the doubly-linked list.
    if (idx >= capacity())
        return End;
    const soArrayListUnit<T, IndexTy>& curr = m_units[idx];
    if (static_cast<bool>(curr.m_inUse) == true)
        return End;
    s32 next = curr.m_next;
    s32 prev = curr.m_prev;
    if (prev < 0 && next < 0)
        m_freeIndex = End;
    else if (prev < 0) {
        m_units[next].m_prev = End;
        m_freeIndex = curr.m_next;
    } else if (next < 0)
        m_units[prev].m_next = End;
    else {
        m_units[prev].m_next = next;
        m_units[next].m_prev = prev;
    }
    m_size++;
    return idx;
}
#endif
#endif

#ifndef SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_getArrayIndex
template <typename T, s32 C>
s32 soArrayList<T, C>::getArrayIndex(s32 pos) const {
    if (pos < 0 || pos >= size())
        return End;
    if (pos == 0)
        return m_topIndex;
    if (pos == size() - 1)
        return m_lastIndex;
    s32 count = pos;
    s32 curr = m_topIndex;
    if (pos > size() / 2) {
        // Step from the back of the list instead
        count = size() - pos - 1;
        curr = m_lastIndex;
    }
    for (s32 i = 0; i < size(); i++) {
        if (i == count)
            return curr;
        if (pos > size() / 2)
            curr = m_units[curr].m_prev;
        else
            curr = m_units[curr].m_next;
        if (curr < 0)
            break;
    }
    return End;
}
#endif
#endif

#ifndef SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_insertSub
template <typename T, s32 C>
s32 soArrayList<T, C>::insertSub(s32 prevPos, s32 where) {
    s32 prevIdx = End;
    if (prevPos >= 0) {
        prevIdx = getArrayIndex(prevPos);
        if (prevIdx < 0)
            return End;
    }
    s32 freeIdx = shiftFreeArrayIndex(where);
    if (freeIdx < 0)
        return End;

    s32 newNext = End;
    if (prevIdx < 0)
        newNext = m_topIndex;
    else if (m_units[prevIdx].m_next >= 0)
        newNext = m_units[prevIdx].m_next;

    if (prevIdx >= 0)
        m_units[prevIdx].m_next = freeIdx;
    else
        m_topIndex = freeIdx;

    m_units[freeIdx].m_prev = prevIdx;
    if (newNext >= 0)
        m_units[newNext].m_prev = freeIdx;
    else
        m_lastIndex = freeIdx;
    m_units[freeIdx].m_next = newNext;
    m_units[freeIdx].m_inUse = true;
    return freeIdx;
}
#endif
#endif

#ifndef SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#ifndef SO_ARRAY_LIST_EXTERNAL_eraseSub
template <typename T, s32 C>
void soArrayList<T, C>::eraseSub(s32 idx) {
    if (idx < 0 || idx >= capacity())
        return;
    if (size() == 1) {
        m_topIndex = End;
        m_lastIndex = End;
        clearElement(idx);
    } else {
        s32 next = getUnits()[idx].m_next;
        s32 prev = getUnits()[idx].m_prev;

        // Remove from list
        if (prev < 0) {
            m_units[next].m_prev = End;
            m_topIndex = next;
        } else if (next < 0) {
            m_units[prev].m_next = End;
            m_lastIndex = prev;
        } else {
            m_units[prev].m_next = next;
            m_units[next].m_prev = prev;
        }
        clearElement(idx);
    }
}
#endif
#endif

class soArrayVectorCalcInterface {
public:
#ifdef SO_ARRAY_VECTOR_NATIVE
    // BYTES: with a constructor written in the class the interface's vtable and RTTI are requested while the header
    // is parsed, so they come out in the first data batch, before the classes defined ahead of this header.
    soArrayVectorCalcInterface() { }
#endif
    virtual void substitution(s32, s32) = 0;
    virtual void onFull() = 0;
    virtual void offFull() = 0;
    virtual void setTopIndex(s32) = 0;
    virtual void setLastIndex(s32) = 0;
    virtual ~soArrayVectorCalcInterface() { }
};

template <class T>
class soArrayVectorAbstract : public soArray<T>, public soArrayVectorCalcInterface {
public:
#ifdef SO_ARRAY_VECTOR_NATIVE
    // BYTES: the order the original declares the overriders in; a unit that owns the weak copies of an instance
    // emits them in this order (the vtable layout comes from the bases and does not change).
    virtual T& at(s32 index);
    virtual const T& at(s32 index) const;
    virtual void unshift(const T& newElement);
    virtual void shift();
    virtual void push(const T& newElement);
    virtual ~soArrayVectorAbstract();
    virtual void pop();
    virtual void insert(s32 index, const T& newElement);
    virtual void erase(s32 index);
    virtual void set(s32 start, const T& elm, s32 count);
    virtual void clear();
    virtual bool isNull() const;
    virtual s32 capacity() const = 0;
#else
    virtual bool isNull() const;
    virtual T& at(s32 index);
    virtual const T& at(s32 index) const;
    virtual ~soArrayVectorAbstract();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual void unshift(const T& newElement);
    virtual void push(const T& newElement);
    virtual void insert(s32 index, const T& newElement);
    virtual void erase(s32 index);
    virtual s32 capacity() const = 0;

    virtual void set(s32 start, const T& elm, s32 count);
#endif

    virtual T& atFastAbstractSub(s32 index) const = 0;
    virtual void substitution(s32 subIndex, s32 targetIndex);
    virtual T& getArrayValueConst(s32) = 0;
    virtual s32 getTopIndex() const = 0;
    virtual s32 getLastIndex() const = 0;
    virtual void setSize(s32) = 0;
};

// Out-of-line definitions let MWCC emit members for explicit abstract-template instantiations.
template <class T>
bool soArrayVectorAbstract<T>::isNull() const {
    return false;
}

// BYTES: split-unit weak-copy ownership: Allow isolated callers to retain the existing helper owner.
#ifndef SO_ARRAY_EXTERNAL_ABSTRACT_AT
template <class T>
T& soArrayVectorAbstract<T>::at(s32 index) {
    return this->atFastAbstractSub(index);
}
#endif

// BYTES: split-unit weak-copy ownership: Keep the const helper in its existing source range.
#ifndef SO_ARRAY_EXTERNAL_ABSTRACT_CONST_AT
template <class T>
const T& soArrayVectorAbstract<T>::at(s32 index) const {
    return this->atFastAbstractSub(index);
}
#endif

template <class T>
soArrayVectorAbstract<T>::~soArrayVectorAbstract() { }

template <class T>
void soArrayVectorAbstract<T>::shift() {
    soArrayVectorCalculator::shift(*this, this->isEmpty(), this->capacity(), this->getTopIndex());
    this->setSize(this->size() - 1);
}

#ifndef SO_ARRAY_VECTOR_PRIMARY_EXTERN
template <class T>
void soArrayVectorAbstract<T>::pop() {
    soArrayVectorCalculator::pop(*this, this->isEmpty(), this->capacity(), this->getLastIndex());
    this->setSize(this->size() - 1);
}
#endif

// BYTES: split-unit weak-copy ownership: Preserve the separately owned array helper.
#ifndef SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
template <class T>
void soArrayVectorAbstract<T>::clear() {
    soArrayVectorCalculator::clear(*this);
    this->setSize(0);
}
#endif

#ifndef SO_ARRAY_VECTOR_PRIMARY_EXTERN
template <class T>
void soArrayVectorAbstract<T>::unshift(const T& newElement) {
    s32 topIndex = soArrayVectorCalculator::unshift(*this, this->isFull(), this->capacity(), this->getTopIndex(), this->getLastIndex());
    T& element = this->getArrayValueConst(topIndex);
    element = newElement;
    this->setSize(this->size() + 1);
}
#endif

template <class T>
void soArrayVectorAbstract<T>::push(const T& newElement) {
    s32 lastIndex = soArrayVectorCalculator::push(*this, this->isFull(), this->capacity(), this->getTopIndex(), this->getLastIndex());
    T& element = this->getArrayValueConst(lastIndex);
    element = newElement;
    this->setSize(this->size() + 1);
}

// BYTES: split-unit weak-copy ownership: Preserve the separately owned array insertion helper.
#ifndef SO_ARRAY_EXTERNAL_ABSTRACT_INSERT
template <class T>
void soArrayVectorAbstract<T>::insert(s32 index, const T& newElement) {
    s32 lastIndex = soArrayVectorCalculator::insert(*this, index, this->isFull(), this->size(), this->capacity(), this->getTopIndex(), this->getLastIndex());
    T& element = this->getArrayValueConst(lastIndex);
    element = newElement;
    this->setSize(this->size() + 1);
}

#endif

// BYTES: split-unit weak-copy ownership: Preserve the separately owned array helper.
#ifndef SO_ARRAY_EXTERNAL_ABSTRACT_ERASE
template <class T>
void soArrayVectorAbstract<T>::erase(s32 index) {
    soArrayVectorCalculator::erase(*this, index, this->size(), this->capacity(), this->getTopIndex(), this->getLastIndex());
    this->setSize(this->size() - 1);
}
#endif

template <class T>
void soArrayVectorAbstract<T>::set(s32 start, const T& elm, s32 count) {
    int c = count;
    if (c + start >= this->size())
        c = this->size() - start;
    for (s32 i = 0; i < c; i++)
        this->at(start+i) = elm;
}

template <class T>
void soArrayVectorAbstract<T>::substitution(s32 subIndex, s32 targetIndex) {
    T& subElement = this->getArrayValueConst(subIndex);
    T& targetElement = this->getArrayValueConst(targetIndex);
    targetElement = subElement;
}

template <class T, s32 C>
class soArrayVector : public soArrayVectorAbstract<T> {
public:
    typedef T value_type;
private:
    s32 m_topIndex : sizeof(bit_width<C>) + 1;
    s32 m_lastIndex : sizeof(bit_width<C>) + 1;
    s32 m_size : sizeof(bit_width<C>) + 1;
    u32 m_isFull : 1;

    T m_elements[C];

public:
#ifdef SO_ARRAY_VECTOR_NATIVE
    // BYTES: native declaration order (see soArrayVectorAbstract), and the default constructor defined below the
    // class like the other members: the instance's vtable is then requested when the pending template functions
    // are generated, after the first data batch.
#if !defined(SO_ARRAY_VECTOR_IMPLICIT_DTOR) && !defined(SO_ARRAY_VECTOR_CTORS_FIRST)
    virtual ~soArrayVector();
#endif
#ifdef SO_ARRAY_VECTOR_CTORS_FIRST
#elif defined(SO_ARRAY_VECTOR_STAGE_ORDER)
    // BYTES: the stage RELs emit the weak copies of the hit-object arrays in this order (accessors the destructor path
    // needs first, then the rest), which differs from the order of the other native units. Opt-in with
    // SO_ARRAY_VECTOR_NATIVE; the vtable layout comes from the bases and is the same.
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual bool isFull() const;
    virtual s32 capacity() const;
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual T& getArrayValueConst(s32 index);
    virtual void onFull();
    virtual void offFull();
    virtual s32 size() const;
    virtual T& atFastAbstractSub(s32 index) const;
    virtual void setSize(s32 size);
#else
    virtual s32 getTopIndex() const;
    virtual void setTopIndex(s32 topIndex);
    virtual s32 getLastIndex() const;
    virtual void setLastIndex(s32 lastIndex);
    virtual T& getArrayValueConst(s32 index);
    virtual void onFull();
    virtual void offFull();
    virtual bool isFull() const;
    virtual s32 capacity() const;
    virtual s32 size() const;
    virtual T& atFastAbstractSub(s32 index) const;
    virtual void setSize(s32 size);
#endif

    soArrayVector();
#else
    virtual s32 size() const;
    virtual ~soArrayVector();
    virtual s32 capacity() const;
    virtual bool isFull() const;

    virtual T& atFastAbstractSub(s32 index) const;
    virtual T& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();

    soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
#endif
#if defined(SO_ARRAY_LIST_CTOR_FLAG) && !defined(SO_ARRAY_SPLIT_VECTOR_CTOR) // the split form below declares the size constructor itself
    // MATCH-ONLY: the Pikmin troops manager unit calls the sora_melee constructor with a zero argument.
    soArrayVector(int flag);
#endif

    // NOTE: shadows the BrawlHeaders copy; the bitfields are set by the mem-initializer list
    // (before m_elements is constructed), as seen in soCollisionShieldPart's constructor.
#ifdef SO_ARRAY_SPLIT_VECTOR_CTOR
    soArrayVector(s32 size);
    soArrayVector(s32 size, s32);
#else
    soArrayVector(s32 size, s32 = 0)
#ifdef WN_SIMPLE_UNIT
        __attribute__((always_inline))
#endif
        : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
        soArrayVectorCalculator::postInitialize(*this, size, C);
    }
#endif
// SO_ARRAY_VECTOR_PRIMARY_EXTERN (opt-in, the Fox/Falco/Wolf main units): every vector instance of the unit lives in
// sora_melee (the other capacities are FT_DOL_ARRAY_VECTOR specializations), so the primary template's constructors,
// destructor, pop and unshift are only declared; defining them makes MWCC emit the trail's weak copies.
#if defined(WN_PIKACHU_THUNDER_ARRAY_CTOR) || defined(SO_ARRAY_VECTOR_PRIMARY_EXTERN)
    // MATCH-ONLY: the element constructor lives in sora_melee; this unit only calls it.
    soArrayVector(s32 size, const T& element, s32);
#else
#if defined(YK_STAGE_INLINE) || defined(WN_MARIO_FIREBALL_UNIT)
    soArrayVector(s32 size, const T& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
#else
    soArrayVector(s32 size, const T& element, s32) {
        m_topIndex = 0;
        m_lastIndex = 0;
        m_size = 0;
        m_isFull = false;
#endif
#ifdef SO_ARRAY_VECTOR_ELEM_CTOR_DIRECT
        // BYTES: direct calls (opt-in, stage RELs): the accessors, push and isEmpty are requested with the constructor.
        size = soArrayVectorCalculator::resize(*this, size, soArrayFixed<T>::isEmpty(), soArrayVector::isFull(), soArrayVector::capacity(),
                                               soArrayVector::getTopIndex(), soArrayVector::getLastIndex());
#else
        size = soArrayVectorCalculator::resize(*this, size, this->isEmpty(), this->isFull(), this->capacity(), this->getTopIndex(), this->getLastIndex());
#endif
#if defined(YK_STAGE_INLINE) || defined(WN_MARIO_FIREBALL_UNIT) || defined(SO_ARRAY_VECTOR_ELEMENT_CTOR_SIGNED_LOOP)
        for (s32 i = 0; i < size; i++) {
#else
        for (u32 i = 0; i < size; i++) {
#endif
            this->push(element);
        }
    }
#endif
#ifdef SO_ARRAY_VECTOR_CTORS_FIRST
    // BYTES: declared after the constructors (opt-in, stage RELs): the pending members of a vector instance are
    // generated in declaration order, so the element constructors come out before the destructor.
    virtual ~soArrayVector();
    virtual s32 getTopIndex() const;
    virtual void setTopIndex(s32 topIndex);
    virtual s32 getLastIndex() const;
    virtual void setLastIndex(s32 lastIndex);
    virtual T& getArrayValueConst(s32 index);
    virtual void onFull();
    virtual void offFull();
    virtual bool isFull() const;
    virtual s32 capacity() const;
    virtual s32 size() const;
    virtual T& atFastAbstractSub(s32 index) const;
    virtual void setSize(s32 size);
#endif
    T& atFast(s32 idx) const {
        s32 i = m_topIndex + idx;
        if (i >= C)
            i -= C;
        return const_cast<T&>(m_elements[i]);
    }
};

#if defined(SO_ARRAY_SPLIT_VECTOR_CTOR) && !defined(SO_ARRAY_VECTOR_PRIMARY_EXTERN)
// MATCH-ONLY: defined out of the class so that a capacity whose constructor lives in sora_melee can declare an
// explicit specialization of just this constructor (see ft/builder/ft_dol_array_list.h).
template <class T, s32 C>
inline soArrayVector<T, C>::soArrayVector(s32 size) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, C);
}

template <class T, s32 C>
inline soArrayVector<T, C>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(*this, size, C);
}
#endif

#ifdef SO_ARRAY_VECTOR_NATIVE
template <class T, s32 C>
soArrayVector<T, C>::soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
#endif

// Individual member definitions permit explicit accessor instantiations.
// BYTES: split-unit weak-copy ownership: Allow isolated callers to retain the existing helper owner.
#ifndef SO_ARRAY_EXTERNAL_VECTOR_SIZE
template <class T, s32 C>
s32 soArrayVector<T, C>::size() const {
    return m_size;
}
#endif

// BYTES: split-unit weak-copy ownership: Allow isolated callers to retain the existing helper owner.
#ifndef SO_ARRAY_EXTERNAL_VECTOR_CAPACITY
template <class T, s32 C>
s32 soArrayVector<T, C>::capacity() const {
    return C;
}
#endif

// BYTES: split-unit weak-copy ownership: Preserve the separately owned capacity check.
#ifndef SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
template <class T, s32 C>
bool soArrayVector<T, C>::isFull() const {
    return m_isFull;
}
#endif

template <class T, s32 C>
T& soArrayVector<T, C>::atFastAbstractSub(s32 index) const {
    return atFast(index);
}

template <class T, s32 C>
T& soArrayVector<T, C>::getArrayValueConst(s32 index) {
    return this->m_elements[index];
}

template <class T, s32 C>
s32 soArrayVector<T, C>::getTopIndex() const {
    return m_topIndex;
}

template <class T, s32 C>
s32 soArrayVector<T, C>::getLastIndex() const {
    return m_lastIndex;
}

template <class T, s32 C>
void soArrayVector<T, C>::setSize(s32 size) {
    m_size = size;
}

template <class T, s32 C>
void soArrayVector<T, C>::setTopIndex(s32 topIndex) {
    m_topIndex = topIndex;
}

template <class T, s32 C>
void soArrayVector<T, C>::setLastIndex(s32 lastIndex) {
    m_lastIndex = lastIndex;
}

template <class T, s32 C>
void soArrayVector<T, C>::onFull() {
    m_isFull = true;
}

template <class T, s32 C>
void soArrayVector<T, C>::offFull() {
    m_isFull = false;
}

#ifdef SO_ARRAY_NULL_IN_CLASS
// BYTES: opt-in (stage RELs): soArrayNull defined after the vector templates, with its members in the class and isNull
// declared last. MWCC generates the pending template members class template by class template, in reverse order of
// the template definitions (and per instance in declaration order), so the null array's members come out before the
// vectors' and in this order, as in the REL. The destructor is defined below the class (generated with its owner's).
template <class T>
class soArrayNull : public soArray<T> {

public:
#ifdef SO_NULL_UNIT
    soArrayNull();
#else
    soArrayNull() { }
#endif
    soArrayNull(s32 size, s32 = 0) { }
    soArrayNull(s32 size, const T& element, s32) { }
    virtual T& at(s32 index) {
        static T m_nullElement;
        return m_nullElement;
    }
    virtual const T& at(s32 index) const {
        static T m_nullElement;
        return m_nullElement;
    }
    virtual s32 size() const { return 0; }
    virtual ~soArrayNull();
    virtual void shift() { return; }
    virtual void pop() { return; }
    virtual void clear() { return; }
    virtual void unshift(const T&) { return; }
    virtual void push(const T&) { return; }
    virtual void insert(s32, const T&) { return; }
    virtual void erase(s32) { return; }
    virtual s32 capacity() const { return 0; }
    virtual bool isFull() const { return true; }
    virtual void set(s32 startingIndex, const T& element, s32 numIndicesToSet) { }
    virtual bool isNull() const { return true; }
};
template <class T>
soArrayNull<T>::~soArrayNull() { }
#ifdef SO_NULL_UNIT
// BYTES: with the constructor outside the class too, the destructors of all instances come out before their other members.
template <class T>
soArrayNull<T>::soArrayNull() { }
#endif
#endif

template <class T>
class soArrayVector<T, 0> : public soArrayNull<T> {
public:
    inline soArrayVector() : soArrayNull<T>() { }
    inline soArrayVector(s32 size, s32 unk) : soArrayNull<T>(size, unk) { }
    inline soArrayVector(s32 size, const T& element, s32 unk) : soArrayNull<T>(size, element, unk) { }
};

template<typename T>
soArray<T>& getNullArray() {
    static soArrayNull<T> NullObj;
    return NullObj;
}


#if !defined(SO_ARRAY_VECTOR_PRIMARY_EXTERN) && !defined(SO_ARRAY_VECTOR_IMPLICIT_DTOR)
template<class T, s32 C>
#ifdef SO_ARRAY_VECTOR_INLINE_DTOR
inline
#endif
soArrayVector<T,C>::~soArrayVector() { }
#endif

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_OUT_OF_CLASS
template <class T>
soArrayContractible<T>::~soArrayContractible() { }

template <typename T>
soArrayContractibleTable<T>::soArrayContractibleTable(T* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        this->m_size = 0;
    }
}

template <typename T>
soArrayContractibleTable<T>::~soArrayContractibleTable() { }
#endif

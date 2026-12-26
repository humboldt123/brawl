// Shadows BrawlHeaders (a submodule): identical except for the MATCH-ONLY switch in soInstanceManagerSimpleEntity.
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/so_array.h>
#include <so/so_instance_unit.h>

template <class T>
class soInstanceManagerFixed : public soNullable {
public:
#ifdef WN_EM_SIMPLE_PROPERTY_COPY
    soInstanceManagerFixed(bool isNull) : soNullable(isNull) { }
#endif
#ifdef EM_ENEMY_BUILDER
    // The Enemy constructor expands the managers it builds; their base calls soNullable(false) of sora_melee.
    soInstanceManagerFixed() : soNullable(false) { }
#endif
#ifdef SO_INSTANCE_MANAGER_FIXED_DTOR_OUT_OF_LINE
    // Opt-in per unit (the Enemy): soInstanceManagerFullProperty's destructor calls this one (a 0x40-byte weak copy).
    // BYTES: never_inline reproduces the original's out-of-line call.
    ~soInstanceManagerFixed() __attribute__((never_inline)) { }
#endif
    virtual T& at(s32 index) = 0;
    virtual T& atIndex(s32 index) = 0;
    virtual s32 getId(s32 index) = 0;
    virtual u32 size() const = 0;
    virtual bool isEmpty() const { return size() == 0; }
    virtual bool isContain(s32) const = 0;
};

template <class T>
class soInstanceManager : public soInstanceManagerFixed<T> {
public:
#ifdef WN_EM_SIMPLE_PROPERTY_COPY
    soInstanceManager() : soInstanceManagerFixed<T>(false) { }
#endif
    virtual s32 add(T&, s32) = 0;
    virtual void erase(s32) = 0;
    virtual void clear() = 0;
    virtual void set(const T&, s32 index) = 0;
};

#if defined(SO_TEMPLATE_WEAK_510C4) || defined(SO_TEMPLATE_WEAK_8FA24) || defined(SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN)
// Gated: the simple manager owns the fixed view of its array (the original is a two-argument template), so the
// fixed view sits at +8 of every simple manager and the simple members reach the array through it.
template <class T, class U, class V>
class soInstanceManagerFixedSimple : public soInstanceManagerFixed<T> {
public:
    virtual T& at(s32 index);
    virtual T& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isEmpty() const;
    virtual bool isContain(s32) const;

    V* m_array;

    soInstanceManagerFixedSimple(V* arrPtr) : m_array(arrPtr) { }
    s32 searchIndexSub(s32 id, s32 start, s32 end) const;
    // HYPOTHESIS: the lookup the contain test, at and erase share (an inline in the original).
    s32 searchIndex(s32 id) const {
        if (isEmpty() == true)
            return -1;
        return searchIndexSub(id, 0, m_array->size() - 1);
    }
};

template <class T, class U = soInstanceUnit<T> >
class soInstanceManagerSimple : public soInstanceManager<T> {
public:
    soInstanceManagerFixedSimple<T, U, soArray<U> > m_fixedSimple;

    soInstanceManagerSimple(soArray<U>* arrPtr) : m_fixedSimple(arrPtr) { }
    virtual T& at(s32 index);
    virtual T& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isContain(s32) const;
    virtual s32 add(T&, s32);
    virtual void erase(s32);
    virtual void clear();
    virtual void set(const T&, s32 index);
    s32 searchInsertIndexSub(s32 id, s32 start, s32 end);
    s32 searchInsertIndex(s32 id);
    template <class X>
    struct castUnitType {
        static U cast(X& elm, s32 id) __attribute__((never_inline));
    };
};

template <class T, class U>
class soInstanceManagerSimpleEntity : public soInstanceManagerSimple<T, soInstanceUnit<T> > {
public:
    U m_arrayVector;

    soInstanceManagerSimpleEntity() : soInstanceManagerSimple<T, soInstanceUnit<T> >(&m_arrayVector) { }
    ~soInstanceManagerSimpleEntity();
};
#else
template <class T>
class soInstanceManagerSimple : public soInstanceManager<T> {
public:
    virtual T& at(s32 index);
    virtual T& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isContain(s32) const;
    virtual s32 add(T&, s32);
    virtual void erase(s32);
    virtual void clear();
    virtual void set(const T&, s32 index);
};

template <class T, class U, class V>
class soInstanceManagerFixedSimple : public soInstanceManagerFixed<T> {
public:
    virtual T& at(s32 index);
    virtual T& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isEmpty() const;
    virtual bool isContain(s32) const;

    V* m_array;

    soInstanceManagerFixedSimple(V* arrPtr) : m_array(arrPtr) { }
};


template <class T, class U>
class soInstanceManagerSimpleEntity : public soInstanceManagerSimple<T>{
public:
    soInstanceManagerFixedSimple<T, soInstanceUnit<T>, soArray<soInstanceUnit<T> > > m_fixedSimple;
    U m_arrayVector;

// BYTES: fighter RELs call the sora_melee constructor (FT_REL_LINK_EXTERN: no weak copy).
#if defined(FT_REL_LINK_EXTERN) && !defined(WN_POKE_FUSHIGISOU_SEED_UNIT) // the Pokemon seed unit expands the constructor
    soInstanceManagerSimpleEntity();
#else
    soInstanceManagerSimpleEntity() : m_fixedSimple(&m_arrayVector) { }
#endif
#ifdef WN_EVENT_UNIT_DTOR_INLINE
    ~soInstanceManagerSimpleEntity() { }
#else
    ~soInstanceManagerSimpleEntity();
#endif
};

#endif

template <class T>
class soInstanceManagerPriorityPolicy {
public:
    virtual void getPriorityArray(soArray<T*>& arr) = 0;
};

template <class T>
class soInstanceManagerAttributePolicy {
public:
    virtual void getAttributeArray(soAttributeFlag mask, soArray<T*>& arr) = 0;
    virtual soAttributeFlag getAttribute(s32) const = 0;
};

template <class T>
class soInstanceManagerFullProperty : public soInstanceManager<T>,
                                      public soInstanceManagerPriorityPolicy<T>,
                                      public soInstanceManagerAttributePolicy<T> {
public:
    // UBFIX: There should have been a virtual dtor in the base class
#ifdef SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
    // Opt-in per unit: most fighter modules tear this base down with a call from the
    // soInstanceManagerFullPropertyVector destructors (0x70 bytes) and carry the 0x40-byte copy; a few (Marth, Purin,
    // Ike, Dedede, Diddy, R.O.B., zako) inline it (0x60 bytes), so the default stays inline.
    // BYTES: never_inline reproduces the original's out-of-line call; an out-of-class definition or
    // #pragma dont_inline around the caller does not keep it out of line.
    ~soInstanceManagerFullProperty() __attribute__((never_inline)) { }
#else
    ~soInstanceManagerFullProperty() { }
#endif
    virtual s32 add(T& p1, s32 p2) {
        return add(p1, p2, soAttributeFlag(), -1);
    }

    virtual s32 add(T&, s32, soAttributeFlag, s16) = 0;
    virtual u32 capacity() = 0;
    virtual T& atIndexFast(s32 index) { return this->at(index); }
    virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 index) = 0;
    virtual s32 getIndex(s32 index) const = 0;
};

template <typename T>
class soInstanceManagerFullPropertyNull : public soInstanceManagerFullProperty<T> {
public:
#ifdef SO_NULL_UNIT
    // BYTES: the original order; the weak copies come out in declaration order.
    // TODO: make this the only order.
    virtual s32 add(T&, s32, soAttributeFlag, s16) { return -1; }
    virtual void erase(s32) { }
    virtual void clear() { }
    virtual T& at(s32 index) {
        static T NullElement;
        return NullElement;
    }
    virtual T& atIndex(s32 index) {
        static T NullElement;
        return NullElement;
    }
    virtual void set(const T&, s32 index) { }
    virtual u32 size() const { return 0; }
    virtual bool isContain(s32) const { return false; }
    virtual void getPriorityArray(soArray<T*>& arr) { }
    virtual void getAttributeArray(soAttributeFlag mask, soArray<T*>& arr) { }
    virtual soAttributeFlag getAttribute(s32) const { return soAttributeFlag(); }
    virtual s32 getId(s32 index) { return -1; }
    virtual u32 capacity() { return 0; }
    virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 index) {
        static soInstanceUnitFullProperty<T> NullElement;
        return NullElement;
    }
    virtual s32 getIndex(s32 index) const { return -1; }
#else
    virtual s32 getIndex(s32 index) const { return -1; }
    virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 index) {
        static soInstanceUnitFullProperty<T> NullElement;
        return NullElement;
    }
    virtual u32 capacity() { return 0; }
    virtual s32 getId(s32 index) { return -1; }
    virtual soAttributeFlag getAttribute(s32) const { return soAttributeFlag(); }
    virtual void getAttributeArray(soAttributeFlag mask, soArray<T*>& arr) { }
    virtual void getPriorityArray(soArray<T*>& arr) { }
    virtual bool isContain(s32) const { return false; }
    virtual u32 size() const { return 0; }
    virtual void set(const T&, s32 index) { }
    virtual T& atIndex(s32 index) {
        static T NullElement;
        return NullElement;
    }
    virtual T& at(s32 index) {
        static T NullElement;
        return NullElement;
    }
    virtual void clear() { }
    virtual void erase(s32) { }
    virtual s32 add(T&, s32, soAttributeFlag, s16) { return -1; }
#endif

    // UBFIX: There should have been a virtual dtor in the base class
    ~soInstanceManagerFullPropertyNull() { }
};

template <class T, u32 C>
class soInstanceManagerFullPropertyUniqImpl : public soInstanceManagerFullProperty<T> {
    soArrayList<soInstanceUnitFullProperty<T*>, 11> m_arrayList;
public:
    virtual T& at(s32 index);
    virtual T& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isContain(s32) const;
    virtual void erase(s32);
    virtual void clear();
    virtual void set(const T&, s32 index);

    virtual s32 add(T&, s32, soAttributeFlag, s16);
    virtual u32 capacity();
    virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 index);
    virtual s32 getIndex(s32 index) const;

    virtual void getAttributeArray(soAttributeFlag mask, soArray<T*>& arr);
    virtual soAttributeFlag getAttribute(s32) const;
    virtual void getPriorityArray(soArray<T*>& arr);

};

template <class T, u32 C>
class soInstanceManagerFullPropertyVector : public soInstanceManagerFullProperty<T> {
    soArrayVector<soInstanceUnitFullProperty<T>, C> m_arrayVector; // 0x10
    bool m_unk1;

    s32 unkFindIndex(s32 p4) const {
        s32 sz = size();
        for (s32 i = 0; i < sz; i++) {
            s32 r0 = m_arrayVector.at(i).m_10;
            if (r0 <= -1)
                return i;
            if (r0 > p4)
                return i;
        }
        return sz;
    }

    s32 searchIndex(s32 id) const {
        if (id <= -1)
            return -1;
        s32 sz = size();
        for (s32 i = 0; i < sz; i++)
            if (id == m_arrayVector.at(i).m_id)
                return i;
        return -1;
    }
public:
#ifdef SO_INSTANCE_MANAGER_VECTOR_OWNER
    soInstanceManagerFullPropertyVector();
    soInstanceManagerFullPropertyVector(bool p1);
#else
    soInstanceManagerFullPropertyVector() : m_unk1(false) { }
#ifdef IT_ITEM_OBSERVER_CTORS // it_item.cpp calls the copy of sora_melee
    soInstanceManagerFullPropertyVector(bool p1);
#else
    soInstanceManagerFullPropertyVector(bool p1) : m_unk1(p1) { }
#endif
#endif
    ~soInstanceManagerFullPropertyVector() { }

    virtual s32 add(T& elm, s32 id, soAttributeFlag attr, s16 p4) {
        if (m_arrayVector.isFull() == true)
            return -1;
        if ((!m_unk1 || id > -1) && isContain(id) == true)
            return -1;
        if (!m_unk1 && id <= -1) {
            id = getFreeId();
            if (id <= -1)
                return -1;
        }
        s32 idx = (p4 <= -1) ? size() : unkFindIndex(p4);
        if (idx < 0)
            return -1;
#if defined(WN_EM_SIMPLE_PROPERTY_COPY) || defined(SO_INSTANCE_MANAGER_VECTOR_OWNER)
        m_arrayVector.insert(idx, soInstanceUnitFullProperty<T>(elm, id, soAttributeFlag(attr.m_mask), p4));
#else
        m_arrayVector.insert(idx,
            soInstanceUnitFullPropertyWrapper<T>(attr, elm, id, p4).m_prop);
#endif
        return id;
    }

    virtual void erase(s32 id) {
        s32 idx = searchIndex(id);
        if (idx >= 0)
            m_arrayVector.erase(idx);
    }

    virtual void clear() {
        m_arrayVector.clear();
    }

    virtual T& at(s32 id) {
        if (id <= -1)
            return m_arrayVector.at(0).m_element;
        s32 i = searchIndex(id);
        return (i < 0) ? m_arrayVector.at(0).m_element : m_arrayVector.at(i).m_element;
    }

    virtual T& atIndex(s32 idx) {
        return m_arrayVector.at(idx).m_element;
    }

    virtual void set(const T& elm, s32 id) {
        T& ref = at(id);
        ref = elm;
    }

    virtual u32 size() const {
        return m_arrayVector.size();
    }

    virtual bool isContain(s32 id) const {
        return searchIndex(id) >= 0;
    }

    virtual void getAttributeArray(soAttributeFlag targetAttr, soArray<T*>& arr) {
        s32 sz = m_arrayVector.size();
        for (s32 i = 0; i < sz; i++) {
            soAttributeFlag attrFlag = m_arrayVector.at(i).getAttribute();
#ifdef WN_EM_SIMPLE_PROPERTY_COPY
            s32 mask = targetAttr.m_mask;
            if (bool(attrFlag.m_mask & mask) == true) {
#else
            if (attrFlag.m_mask & targetAttr.m_mask) {
#endif
                arr.push(&m_arrayVector.at(i).m_element);
            }
        }
    }

    virtual soAttributeFlag getAttribute(s32 id) const {
        s32 idx = searchIndex(id);
        if (idx < 0)
            return soAttributeFlag();
        return m_arrayVector.at(idx).getAttribute();
    }

    virtual void getPriorityArray(soArray<T*>& arr) {
        s32 sz = m_arrayVector.size();
        for (s32 i = 0; i < sz; i++)
            arr.push(&m_arrayVector.at(i).m_element);
    }

    virtual s32 getId(s32 idx) {
        return m_arrayVector.at(idx).m_id;
    }

    virtual u32 capacity() {
        return m_arrayVector.capacity();
    }

    virtual T& atIndexFast(s32 idx) {
        return m_arrayVector.atFast(idx).m_element;
    }

    virtual soInstanceUnitFullProperty<T>& atUnitIndexFast(s32 idx) {
        return m_arrayVector.atFast(idx);
    }

    virtual s32 getIndex(s32 id) const { return searchIndex(id); }

private:
    s32 getFreeId() const __attribute__((never_inline)) {
        if (m_arrayVector.isFull() == true)
            return 0x7FFF;
        if (this->isEmpty() == true)
            return 0;
        s32 end = m_arrayVector.size() - 1;
        if (m_arrayVector.at(end).m_id < 0x7FFF) {
            end = m_arrayVector.size() - 1;
            return m_arrayVector.at(end).m_id + 1;
        }
        for (s32 i = m_arrayVector.size() - 1; i >= 0; i--) {
            if (i == 0) {
                if (m_arrayVector.at(i).m_id == 0)
                    return -1;
                return m_arrayVector.at(i).m_id - 1;
            }
            if (m_arrayVector.at(i).m_id - 1 > m_arrayVector.at(i - 1).m_id)
                return m_arrayVector.at(i).m_id - 1;
        }
        return -1;
    }
};

#ifdef SO_INSTANCE_MANAGER_VECTOR_OWNER
// BYTES: the instance's vtable is then requested when the pending template functions are generated.
template <class T, u32 C>
soInstanceManagerFullPropertyVector<T, C>::soInstanceManagerFullPropertyVector() : m_unk1(false) { }
template <class T, u32 C>
soInstanceManagerFullPropertyVector<T, C>::soInstanceManagerFullPropertyVector(bool p1) : m_unk1(p1) { }
#endif

template <class T>
class soInstanceManagerFullPropertyEccentric : public soInstanceManagerPriorityPolicy<T>, public soInstanceManagerAttributePolicy<T> {
public:
    // Starts at 0x8, because there are 2 vtables.
    soArray<soInstanceUnitFullProperty<T> >* m_array;

    virtual void getPriorityArray(soArray<T*>& arr);
    virtual void getAttributeArray(soAttributeFlag mask, soArray<T*>& arr);
    virtual soAttributeFlag getAttribute(s32) const;
#ifdef SO_TRANSITION_TERM_GROUP_UNIT
    // Out-of-line in the term group unit (fn_27_AB900): the term group adds its terms through it.
    s32 add(T& elm, s32 id, soAttributeFlag attr, s16 p4);
    s32 unkFindIndex(s32 priority);
#endif
};

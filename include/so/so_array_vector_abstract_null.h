#pragma once

#include <so/so_array.h>

// The null object of a soArrayVectorAbstract: every query answers "empty" and every mutator does nothing.
template <class T>
class soArrayVectorAbstractNull : public soArrayVectorAbstract<T> {
public:
    virtual s32 getTopIndex() const { return 0; }
    virtual s32 getLastIndex() const { return 0; }
    virtual T& getArrayValueConst(s32) {
        static T m_nullElement;
        return m_nullElement;
    }
    virtual bool isFull() const { return true; }
    virtual s32 capacity() const { return 0; }
    virtual s32 size() const { return 0; }
    virtual T& atFastAbstractSub(s32) const {
        static T m_nullElement;
        return m_nullElement;
    }
    virtual void onFull() { }
    virtual void offFull() { }
    virtual void setTopIndex(s32) { }
    virtual void setLastIndex(s32) { }
    virtual void setSize(s32) { }
#ifdef SO_NULL_UNIT
    soArrayVectorAbstractNull();
    virtual ~soArrayVectorAbstractNull();
#else
    virtual ~soArrayVectorAbstractNull() { }
#endif
};
#ifdef SO_NULL_UNIT // BYTES: outside the class, as soArrayNull's
template <class T>
soArrayVectorAbstractNull<T>::soArrayVectorAbstractNull() { }
template <class T>
soArrayVectorAbstractNull<T>::~soArrayVectorAbstractNull() { }
#endif

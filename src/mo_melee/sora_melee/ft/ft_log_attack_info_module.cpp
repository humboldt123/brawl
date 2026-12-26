#pragma force_active on

#include <ft/ft_log.h>

namespace soArrayUtility {
// Three-way order of two elements through their own operators.
template <class T>
class Compare {
public:
    int operator()(const T& a, const T& b) const {
        if (a == b) {
            return 0;
        }
        return a < b ? -1 : 1;
    }
};

// Index of the element equal to the key, or -(insertion index + 1) when the array does not have it
// (as in so/motion/so_motion_anim_obj_cache_module_impl.cpp).
template <class T, class C>
s32 binarySearchSub(const T& key, const soArrayFixed<T>& array, C compare, s32 first, s32 last) {
    s32 middle = first + (last - first) / 2;
    int order = compare(key, array.at(middle));
    if (order == 0) {
        return middle;
    }
    if (first == last) {
        return -(first + 1);
    }
    if (order > 0) {
        return binarySearchSub(key, array, compare, middle + 1, last);
    }
    return binarySearchSub(key, array, compare, first, middle);
}

template <class T, class C>
inline s32 binarySearch(const T& key, const soArrayFixed<T>& array, C compare) {
    if (array.isEmpty() == true) {
        return -1;
    }
    return binarySearchSub(key, array, compare, 0, array.size() - 1);
}
}

// History of the attacks a fighter has been hit by or has performed.
ftLogAttackInfoModule::ftLogAttackInfoModule() { }

ftLogAttackInfoModule::~ftLogAttackInfoModule() { }

// Appends the attack, dropping the oldest entry when the history is full.
void ftLogAttackInfoModule::addAttackInfo(const soLogAttackInfo& info) {
    if (m_logAttackInfoArrayVector.isFull() == true)
        m_logAttackInfoArrayVector.shift();
    m_logAttackInfoArrayVector.push(info);
}

// The entry of the attack with the given serial, or the latest one for serial 0; NULL when the history has none.
soLogAttackInfo* ftLogAttackInfoModule::getAttackInfo(u32 serial) {
    // BYTES: the serial is tested signed (cmpwi), while RSBE01.lst gives the parameter as unsigned long.
    if ((s32)serial <= 0) {
        if (m_logAttackInfoArrayVector.isEmpty() == true) {
            return NULL;
        }
        s32 last = m_logAttackInfoArrayVector.size() - 1;
        return &m_logAttackInfoArrayVector.at(last);
    }
    soLogAttackInfo key(serial, 0);
    s32 index = soArrayUtility::binarySearch(key, m_logAttackInfoArrayVector, soArrayUtility::Compare<soLogAttackInfo>());
    if (index < 0 || index >= m_logAttackInfoArrayVector.size()) {
        return NULL;
    }
    return &m_logAttackInfoArrayVector.at(index);
}

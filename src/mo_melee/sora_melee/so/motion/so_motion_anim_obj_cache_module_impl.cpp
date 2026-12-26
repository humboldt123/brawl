#include <nw4r/g3d/g3d_anmchr.h>
#include <so/motion/so_motion_anim_obj_cache_module_impl.h>
#include <so/so_array.h>

typedef soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> soMotionAnimChrCacheUnit;

// Orders the cached animations by motion kind.
// TODO: clean up: the map has it as soMotionAnimObjCacheUnit::compare; ft/builder/ft_dol_types.h declares the class.
extern "C" int fn_27_23334(const soMotionAnimChrCacheUnit& unit, const soMotionAnimChrCacheUnit& other);

namespace soArrayUtility {
// Index of the element equal to the key, or -(insertion index + 1) when the array does not have it.
template <class T, class Compare>
s32 binarySearchSub(const T& key, const soArrayFixed<T>& array, Compare compare, s32 first, s32 last) {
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

template <class T, class Compare>
inline s32 binarySearch(const T& key, const soArrayFixed<T>& array, Compare compare) {
    if (array.isEmpty() == true) {
        return -1;
    }
    s32 last = array.size() - 1;
    return binarySearchSub(key, array, compare, 0, last);
}
}

nw4r::g3d::AnmObjChrRes* soMotionAnimObjCacheModuleImpl::getCacheAnimChr(s32 kind) {
    if (m_units->isEmpty() == true) {
        return NULL;
    }
    soMotionAnimChrCacheUnit key;
    key.m_animObj = NULL;
    key.m_kind = kind;
    key.m_size = 0;
    s32 index = soArrayUtility::binarySearch(key, *m_units, fn_27_23334);
    if (index < 0) {
        return NULL;
    }
    return m_units->at(index).m_animObj;
}

bool soMotionAnimObjCacheModuleImpl::setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, s32 cacheSize) {
    if (m_units->isFull() == true) {
        return false;
    }
    s32 index = findCacheIndex(kind);
    if (index < 0) {
        return false;
    }
    soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> unit;
    unit.m_animObj = animObj;
    unit.m_kind = kind;
    unit.m_size = cacheSize;
    m_units->insert(index, unit);
    return true;
}

bool soMotionAnimObjCacheModuleImpl::isContainAnimChr(s32 kind) {
    soMotionAnimChrCacheUnit key;
    key.m_animObj = NULL;
    key.m_kind = kind;
    key.m_size = 0;
    return soArrayUtility::binarySearch(key, *m_units, fn_27_23334) >= 0;
}

s32 soMotionAnimObjCacheModuleImpl::getCacheSize() {
    s32 total = 0;
    for (s32 index = m_units->size() - 1; index >= 0; index--) {
        total += m_units->at(index).m_size;
    }
    return total;
}

void soMotionAnimObjCacheModuleImpl::destroyAnimChrAll() {
    for (s32 index = m_units->size() - 1; index >= 0; index--) {
        nw4r::g3d::AnmObjChrRes* animObj = m_units->at(index).m_animObj;
        if (animObj != NULL) {
            animObj->Destroy();
        }
    }
    m_units->clear();
}

soMotionAnimObjCacheModuleImpl::soMotionAnimObjCacheModuleImpl(
    soArray<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> >* units) {
    m_units = units;
}

// TODO: clean up, give variables real names
namespace jj_22A38 {
extern "C" unsigned char lbl_27_data_24C0[];
extern "C" void __dl__FPv(void*);

class Object {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

extern "C" Object* __dt__30soMotionAnimObjCacheModuleImplFv(Object* self, int flag) {
    if (self) {
        *(void**)self = lbl_27_data_24C0;
        self->v4();
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_22AA0 {
extern "C" s32 fn_27_22AA0(void) {
    return 0x0;
}
}

extern "C" int fn_27_23334(const soMotionAnimChrCacheUnit& unit, const soMotionAnimChrCacheUnit& other) {
    s32 kind = unit.m_kind;
    s32 otherKind = other.m_kind;
    if (kind == otherKind) {
        return 0;
    }
    return kind > otherKind ? 1 : -1;
}

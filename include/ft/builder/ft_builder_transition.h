#pragma once

// soTransitionModuleBuilder<soTransitionModuleBuildConfig<TypeList>>: the transition term groups of a status/motion module.
// Layout (status builder, 20 groups): soArrayVector<soTransitionTermGroup, N> (+0), the soJagArray of term arrays
// (a linear hierarchy with one soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, K> per type list entry,
// the last entry of the list comes first in memory) and the soTransitionModuleImpl.

#include <ft/builder/ft_dol_array_list.h>
#include <so/transition/so_transition_module_impl.h>
#include <types.h>

#include <so/so_type_list.h>

template <class T>
class soArrayPoolRoot {
public:
    typedef T ElementType;
    enum { Depth = 0 };
    soArray<T>* getArray(int index, int total) { return 0; }
};

template <class N, class Base>
class soArrayPool : public Base {
    soArrayVector<typename Base::ElementType, N::value> m_array;
public:
    enum { Depth = Base::Depth + 1 };
#if defined(WN_MARIO_FIREBALL_UNIT) || defined(FT_POKETRAINER_MOTION) // the trainer default-constructs the term arrays as well
    soArrayPool() : m_array() { }
#else
    soArrayPool() : m_array(0) { }
#endif
    soArray<typename Base::ElementType>* getArray(int index, int total) {
        if (index == total - Depth) {
            return &m_array;
        }
        return Base::getArray(index, total);
    }
};

// SO_ARRAY_LINE_HIERARCHY_RENAMED (opt-in): the unit also holds instance pools, whose RTTI names the five-argument
// soLineHierarchy<type list, soInstancePool, soInstancePoolRoot, kind info, index> (wn/wn_article_pool.h); one C++ name
// cannot carry both argument lists, so this array chain (non-polymorphic, no RTTI) takes another name there.
// HYPOTHESIS: the array chain's original spelling is not known (no RTTI); soLineHierarchy is the project's guess.
#ifdef SO_ARRAY_LINE_HIERARCHY_RENAMED
#define SO_ARRAY_LINE_HIERARCHY soArrayLineHierarchy
#else
#define SO_ARRAY_LINE_HIERARCHY soLineHierarchy
#endif
template <class TL, template <class, class> class Unit, class Root>
class SO_ARRAY_LINE_HIERARCHY;

template <class H, class T, template <class, class> class Unit, class Root>
class SO_ARRAY_LINE_HIERARCHY<soTypeList<H, T>, Unit, Root> : public Unit<H, SO_ARRAY_LINE_HIERARCHY<T, Unit, Root> > {
public:
    ~SO_ARRAY_LINE_HIERARCHY() { }
};

template <class H, template <class, class> class Unit, class Root>
class SO_ARRAY_LINE_HIERARCHY<soTypeList<H, soTypeListNullType>, Unit, Root> : public Unit<H, Root> {
public:
    ~SO_ARRAY_LINE_HIERARCHY() { }
};

template <class T, class TL>
class soJagArray : public SO_ARRAY_LINE_HIERARCHY<TL, soArrayPool, soArrayPoolRoot<T> > {
public:
    enum { Length = soTypeListLength<TL>::value };
    soArray<T>* getArrayAt(int index) {
        return this->getArray(index, (int)Length);
    }
};

#ifdef WN_PIKMIN_STATUS_JAG_DTOR
// The sixteen-term vector is a sora_melee instance (declared only).
FT_DOL_ARRAY_VECTOR(soInstanceUnitFullProperty<soTransitionTerm>, 16);
// MATCH-ONLY: this article's status-term array destructor is its own function and calls the
// line-hierarchy destructor. Both stay out of line so the call targets match the original.
template <>
class soLineHierarchy<soTypeList<soIntToType<16>, soTypeListNullType>, soArrayPool,
                      soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> > > :
    public soArrayPool<soIntToType<16>, soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> > > {
public:
    ~soLineHierarchy() __attribute__((never_inline)) { }
};

template <>
class soJagArray<soInstanceUnitFullProperty<soTransitionTerm>, soTypeList<soIntToType<16>, soTypeListNullType> > :
    public soLineHierarchy<soTypeList<soIntToType<16>, soTypeListNullType>, soArrayPool,
                           soArrayPoolRoot<soInstanceUnitFullProperty<soTransitionTerm> > > {
public:
    enum { Length = 1 };
    soArray<soInstanceUnitFullProperty<soTransitionTerm> >* getArrayAt(int index) {
        return this->getArray(index, (int)Length);
    }
    ~soJagArray() __attribute__((never_inline)) { }
};
#endif

template <class TL>
class soTransitionModuleBuildConfig {
public:
    typedef TL TypeList;
    enum { GroupCount = soTypeListLength<TL>::value };
};

template <class BC>
class soTransitionModuleBuilder {
    soArrayVector<soTransitionTermGroup, BC::GroupCount> m_groups;
    soJagArray<soInstanceUnitFullProperty<soTransitionTerm>, typename BC::TypeList> m_termArrays;
    soTransitionModuleImpl m_module;
public:
#if defined(WN_MARIO_FIREBALL_UNIT) || defined(FT_POKETRAINER_MOTION)
    soTransitionModuleBuilder() : m_groups(), m_termArrays(), m_module(&m_groups) {
#else
    soTransitionModuleBuilder() : m_groups(0), m_termArrays(), m_module(&m_groups) {
#endif
        for (int i = 0; i < BC::GroupCount; i++) {
            soTransitionTermGroup group(m_termArrays.getArrayAt(i));
            soArray<soTransitionTermGroup>* groups = &m_groups;
            groups->push(group);
        }
    }
#ifdef FT_PIKMIN_FULL_ARTICLES
    ~soTransitionModuleBuilder(); // the Pikmin fighter unit defines it: most instantiations stay out of line
#endif
    soTransitionModule* getModule() { return &m_module; }
};

// The type list of the status module of every fighter (term counts of the 20 groups, in group order).
typedef soTypeList<soIntToType<25>, soTypeList<soIntToType<6>, soTypeList<soIntToType<2>, soTypeList<soIntToType<1>,
        soTypeList<soIntToType<17>, soTypeList<soIntToType<3>, soTypeList<soIntToType<1>, soTypeList<soIntToType<2>,
        soTypeList<soIntToType<8>, soTypeList<soIntToType<2>, soTypeList<soIntToType<1>, soTypeList<soIntToType<6>,
        soTypeList<soIntToType<3>, soTypeList<soIntToType<1>, soTypeList<soIntToType<1>, soTypeList<soIntToType<2>,
        soTypeList<soIntToType<3>, soTypeList<soIntToType<2>, soTypeList<soIntToType<6>, soTypeList<soIntToType<1>,
        soTypeListNullType> > > > > > > > > > > > > > > > > > > > ftStatusTransitionTypeList;

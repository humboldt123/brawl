#pragma once

#ifdef SO_ACC_FWD // included on its own (ft/builder/ft_class_order.h)
class soModuleAccesser;
#endif

class soInstancePoolRoot {
public:
    soInstancePoolRoot(soModuleAccesser* acc) { }
#if defined(FT_KIRBY_ARTICLE_POOLS)
    // Kirby's map keeps this empty destructor. Not virtual: the first pool owns the vptr.
    ~soInstancePoolRoot();
#elif !defined(FT_MARTH_RUNTIME_HELPERS) && !defined(FT_POOL_ROOT_NONPOLYMORPHIC)
    virtual ~soInstancePoolRoot() { }
#endif
    template <typename Helper>
    int forEachHolderModuleAccesser(const Helper&, soModuleAccesser*) { return 0; }
#if defined(WN_KINETIC_GENERIC_IN_FIGHTER_TU) || defined(FT_LINK_ORDER)
    void clearSpeed() { }
    template <typename T> void updateEnergy(soModuleAccesser*) { }
    template <typename Helper> void updateEnergy1(const Helper&, soModuleAccesser*) { }
#endif
#ifdef FT_LINK_ORDER
    void deactivate() { } // the article pools' walk ends here
#endif
};

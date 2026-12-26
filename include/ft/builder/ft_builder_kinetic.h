#pragma once

// soKineticModuleBuilder<soKineticModuleBuildConfig<soKineticModuleGenericImpl, ...>> (0x308 bytes):
// ftMarth fn_106_66DC (ctor, 0x3D0 bytes) / fn_106_3248 (dtor).
//   soKineticModuleBuilder(soModuleAccesser*)
// Layout: soKineticModuleGenericImpl (+0x0, 0x30), soInstanceManagerFullPropertyVector<soKineticEnergy*, 12> (+0x30),
// soKineticMediatorImpl<type list> (+0xE0, 0x228) whose instance pools hold the eight energies of a fighter
// (Motion, Gravity, Controller, Stop, Damage, WindNormal, GroundMovement, Jostle).

#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_transition.h>
#include <ft/builder/ft_dol_types.h>
// WN_KINETIC_NO_FIGHTER_ENERGIES (opt-in): an article unit whose mediator only holds the plain normal energy does not
// see the fighter energies. BYTES: link order, their inline destructors would claim the normal energy destructor in
// the weak vtable pass, ahead of the mediator constructor chain where the original emits it (Super Sonic).
#ifdef WN_KINETIC_NO_FIGHTER_ENERGIES
#include <so/so_kinetic_energy_normal.h>
#else
#include <ft/ft_kinetic_energy.h>
#endif
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_event_presenter.h>
#include <types.h>

// ---- sora_melee side -----------------------------------------------------------------------------------

typedef soInstanceManagerFullPropertyVector<soKineticEnergy*, 12> ftKineticEnergyManager;

// The module implementation lives in sora_melee (constructor), HYPOTHESIS: 0x10 bytes more than soKineticModuleImpl.
class soKineticModuleGenericImpl : public soKineticModuleImpl, public soStatusEventObserver {
public:
    soKineticModuleGenericImpl(soModuleAccesser* acc, ftKineticEnergyManager* manager, void* mediator);
    // The overrides forward to the mediator first (so_kinetic_module_generic_impl.cpp).
    virtual void eraseEnergy(int index);
    virtual void eraseEnergyAll();
    virtual void updateEnergy(soModuleAccesser* moduleAccesser, soKineticEnergy::AttributeFlag flag);
    virtual void changeKinetic(int kineticType, soModuleAccesser* moduleAccesser);
    virtual void addSpeed(Vec3f* speed, soModuleAccesser* moduleAccesser);
    virtual void addSpeedOutside(soKineticEnergy::OutsideType type, Vec3f* speed);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                         soModuleAccesser* moduleAccesser);
    soKineticMediator* m_mediator; // +0x2c
};

// sora_melee: the fighter specific part of the mediator work. HYPOTHESIS: parameter types.
class ftKineticTransactor {
public:
    static void changeKinetic(soModuleAccesser* acc, void* pools);
    // Native generic dispatcher: mode in r3, pool in r4, accesser in r5.
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    // The generic mode switch: runs the numbered setup for `mode` with the pools, the pre-change speed and the accesser.
    static void changeKineticImpl(int mode, void* pools, Vec2f* speed, soModuleAccesser* acc);
    // HYPOTHESIS: the modes a fighter reserves without an energy change of its own go through an empty hook selected
    // by a soIntToType<mode> tag; the value-initialized tag temporary is the zero byte each such case stores.
    template <int Mode>
    static void changeKineticHook(const soIntToType<Mode>&, void*, soModuleAccesser*) { }
    // HYPOTHESIS: the numbered setups behind changeKineticImpl's mode switch (names follow the map).
    static void changeKineticSub(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub1(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub2(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub3(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub4(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub5(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub6(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub7(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub8(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub9(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub10(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub11(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub12(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub13(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub14(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub15(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub16(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub17(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub18(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub19(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub20(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub21(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub22(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub23(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub24(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub25(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub26(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub27(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub28(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub29(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub30(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub31(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub32(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub33(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub34(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub35(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub36(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub37(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub38(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub39(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub40(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub41(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub42(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub43(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub44(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub45(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub46(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub47(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub48(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub49(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub50(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub51(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub52(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub53(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub54(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub55(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub56(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub57(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub58(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub59(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub60(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub61(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub62(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub63(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub64(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub65(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub66(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub67(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub68(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub69(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub70(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub71(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub72(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub73(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub74(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub75(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub76(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub77(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub78(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub79(bool*, void*, Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub80(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void changeKineticSub81(bool*, void*, const Vec2f* speed, soModuleAccesser* moduleAccesser);
    static void addSpeed(void* speed, void* pools, soModuleAccesser* acc);
    static void addSpeedOutside(int type, void* speed, void* pools, soModuleAccesser* acc);
    // The accesser enumeration at +0xD8 drives outside-energy flags.
    static void enableOutsideEnergy(soModuleAccesser* acc);
    static void notifyEventChangeStatus(void* a, void* b, const void* c, void* d);
    template <typename E>
    static void updateEnergy(E* energy, soModuleAccesser* acc) {
#ifdef FT_KINETIC_MEDIATOR_TRANSACTOR
        // Fighter-local overloads implement movement specific to the selected transactor.
#ifdef FT_KINETIC_MEDIATOR_DIRECT_UPDATES
        if (energy->isEnable() == true && energy->isSuspend() == false) {
            return FT_KINETIC_MEDIATOR_TRANSACTOR::updateEnergy(energy, acc);
        }
#else
        return FT_KINETIC_MEDIATOR_TRANSACTOR::updateEnergy(energy, acc);
#endif
#else
        if (energy->isEnable() != true) {
            return;
        }
        if (energy->isSuspend()) {
            return;
        }
        return energy->updateEnergy(acc);
#endif
    }
};

// HYPOTHESIS: the mode subs of a transactor take an empty tag object by reference (name is ours). The callers build a
// one-byte temporary, zero it and pass its address; the subs never read it. With a `bool` local instead, the zeroing
// store disappears wherever the sub is inlined, and the original keeps it there (Squirtle mode 0x64, Pikmin's sub).
struct ftKineticModeTag { };

// The helper returns the two speed components before the kinetic mode changes.
class ftKineticTransactHelper {
public:
    // Both flags are bools: every fighter passes `true, true` and the callers copy the second from the first
    // (li r4, 1; mr r5, r4), which two int arguments do not produce.
    static Vec2f preHelpProcess(soModuleAccesser* acc, bool clearKind, bool clearSpeed);
};

class soKineticTransactHelper {
public:
    static void checkClearSpeed(soKineticEnergy* energy);
};

#include <ft/builder/ft_kinetic_mediator.h>

// ---- instance pool machinery ---------------------------------------------------------------------------
// soLineInvertHierarchy<TypeList, soInstancePool, soInstancePoolRoot, Next, Index>: one soInstancePool per type list
// entry, the first entry innermost. Each pool owns a soInstancePoolSub with the holder of its instance. The template
// arguments follow the RTTI type strings of the modules.

template <int Index, int Attribute>
struct soKineticEnergyInitInfo {
    enum { EnergyIndex = Index, EnergyAttribute = Attribute };
};

template <typename E, typename Next, typename InitInfo>
class soKineticEnergyHolder {
public:
    enum { Attribute = InitInfo::EnergyAttribute };
    virtual ~soKineticEnergyHolder() { }
private:
    E m_energy;
public:
    soKineticEnergyHolder(soModuleAccesser* acc) : m_energy() {
        acc->getKineticModule().addEnergy(&m_energy, InitInfo::EnergyIndex, soKineticEnergy::AttributeFlag(InitInfo::EnergyAttribute), -1);
        m_energy.disable();
    }
    E* getEnergy() { return &m_energy; }
};

template <typename E, int N, template <typename, typename, typename> class Holder, typename Init>
struct soInstancePoolInfo {
    typedef E Type;
    enum { Count = N };
    // HYPOTHESIS: how a sub pool names the pool of the first N - 1 instances and the holder of an instance.
    typedef soInstancePoolInfo<E, N - 1, Holder, Init> PrevInfo;
    template <typename Next>
    struct HolderOf {
        typedef Holder<E, Next, Init> Type;
    };
};

template <typename List, int N> struct wnKineticListAt;
template <typename H, typename T> struct wnKineticListAt<soTypeList<H, T>, 0> { typedef H Type; };
template <typename H, typename T, int N>
struct wnKineticListAt<soTypeList<H, T>, N> { typedef typename wnKineticListAt<T, N - 1>::Type Type; };
template <typename List, int N> struct wnKineticListPrefix;
template <typename H, typename T> struct wnKineticListPrefix<soTypeList<H, T>, 1> {
    typedef soTypeList<H, soTypeListNullType> Type;
};
template <typename H, typename T, int N> struct wnKineticListPrefix<soTypeList<H, T>, N> {
    typedef soTypeList<H, typename wnKineticListPrefix<T, N - 1>::Type> Type;
};

template <typename List, template <typename, typename, typename, int> class Unit,
          typename Root, typename Next = soTypeListNullType,
          int Index = soTypeListLength<List>::value - 1>
class soLineInvertHierarchy : public Unit<typename wnKineticListAt<List, Index>::Type,
    soLineInvertHierarchy<typename wnKineticListPrefix<List, Index>::Type, Unit, Root, Next, Index - 1>, Next, Index> {
    typedef Unit<typename wnKineticListAt<List, Index>::Type,
        soLineInvertHierarchy<typename wnKineticListPrefix<List, Index>::Type, Unit, Root, Next, Index - 1>, Next, Index> Base;
public:
    soLineInvertHierarchy(soModuleAccesser* acc) : Base(acc) { }
#ifndef SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
    ~soLineInvertHierarchy() { }
#endif
    // SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR (opt-in): the upper levels have no destructor of their own. BYTES: the
    // owner's destructor then calls the top level's implicit one, which MWCC emits after the pool destructors, and the
    // levels in between leave no weak copy (Pit's Ikarus).
#ifdef SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
    // BYTES, link order: with the level's own clearSpeed the mediator reaches every pool through one more inline level,
    // so the energy lookup of the top pool is instantiated with the other pools' ones, not ahead of them.
    void clearSpeed() { Base::clearSpeed(); }
#endif
};

template <typename H, template <typename, typename, typename, int> class Unit, typename Root, typename Next>
class soLineInvertHierarchy<soTypeList<H, soTypeListNullType>, Unit, Root, Next, 0> : public Unit<H, Root, Next, 0> {
    typedef Unit<H, Root, Next, 0> Base;
public:
    soLineInvertHierarchy(soModuleAccesser* acc) : Base(acc) { }
#ifdef FT_POOL_ROOT_NONPOLYMORPHIC
    // With the non-polymorphic root the second level calls this out of line on its own (Mario: no hack needed).
    ~soLineInvertHierarchy() { }
#elif defined(FT_POKETRAINER_KINETIC_ENERGY_DTOR_INLINE)
    // BYTES: the sora_melee Pokemon Trainer pool destructors inline the first-level teardown.
    ~soLineInvertHierarchy() { }
#else
    // BYTES: the second level calls the first-level teardown out of line.
    ~soLineInvertHierarchy() __attribute__((never_inline)) { }
#endif
};

// WN_KINETIC_GENERIC_IN_FIGHTER_TU (opt-in, with WN_KINETIC_GENERIC_BUILDER): a fighter unit that also owns article
// generic kinetic modules (Pit's Ikarus) keeps one pool template family; the article members are added below.
#if defined(WN_KINETIC_GENERIC_BUILDER) && !defined(WN_KINETIC_GENERIC_IN_FIGHTER_TU)
class ftKineticMediatorImpl;
#include <wn/wn_kinetic_mediator_impl.h>
#else

class soArticle;
template <typename E>
class soInstancePoolSubNull {
public:
    // The newest-first search of the article pools ends here.
    template <typename Predicate>
    E* find(Predicate&) { return 0; }
    template <typename Helper>
    int forEachHolderModuleAccesser(Helper helper, soModuleAccesser* acc) {
        return 0;
    }
};

// A sub pool of N instances owns the sub pool of the first N - 1 instances followed by the holder of the last one.
template <typename Info, typename Next>
class soInstancePoolSub {
public:
    virtual ~soInstancePoolSub() { }
private:
    soInstancePoolSub<typename Info::PrevInfo, Next> m_next;
    typename Info::template HolderOf<Next>::Type m_holder;
public:
    soInstancePoolSub(soModuleAccesser* acc) : m_next(acc), m_holder(acc) { }
    typename Info::Type* getInstanceAt(int index) {
        if (index == Info::Count - 1) {
            return m_holder.getEnergy();
        }
        return m_next.getInstanceAt(index);
    }
    // HYPOTHESIS: source name of the native newest-first predicate traversal (articles only).
    template <typename Predicate>
    typename Info::Type* find(Predicate& predicate) {
        if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {
            return m_holder.getEnergy();
        }
        return m_next.find(predicate);
    }
};

template <typename E, template <typename, typename, typename> class H, typename Init, typename Next>
class soInstancePoolSub<soInstancePoolInfo<E, 1, H, Init>, Next> {
    typedef H<E, Next, Init> Holder;
public:
#ifdef FT_MARTH_RUNTIME_HELPERS
    // MATCH-ONLY: Marth retains the subpool teardown as a separate call.
    virtual ~soInstancePoolSub() __attribute__((never_inline)) { }
#else
    virtual ~soInstancePoolSub() { }
#endif
private:
    soInstancePoolSubNull<E> m_next;
    Holder m_holder;
public:
    soInstancePoolSub(soModuleAccesser* acc) : m_holder(acc) { }
#ifdef WN_KINETIC_GENERIC_IN_FIGHTER_TU
    E* getEnergy() { return m_holder.getEnergy(); }
#endif
#ifdef FT_LINK_ORDER
    // BYTES, link order: the update loop over one pool's energies is a member of the sub pool, as in
    // wn_kinetic_mediator_impl.h (WN_KINETIC_POOL_SUB_LOOPS): updateEnergy<E>, getInstanceAt and
    // forEachHolderModuleAccesser then come out per energy.
    template <typename T> void updateEnergy(soModuleAccesser* acc) {
        for (int i = 0; i < 1; i++) {
            E* energy = getInstanceAt(i);
            if (energy->isEnable() == true && !energy->isSuspend())
                T::updateEnergy(energy, acc);
        }
    }
#endif
    E* getInstanceAt(int index) {
        if (index == 0) {
            return m_holder.getEnergy();
        }
        return 0;
    }
    template <typename Predicate>
    E* find(Predicate& predicate) {
        if (predicate(&static_cast<soArticle&>(*m_holder.getEnergy())) == true) {
            return m_holder.getEnergy();
        }
        return 0;
    }
    template <typename Helper>
    int forEachHolderModuleAccesser(Helper helper, soModuleAccesser* acc) {
        E* energy = m_holder.getEnergy();
        if ((helper.m_flag.m_mask & Holder::Attribute) && energy->isEnable() == true && !energy->isSuspend()) {
            Helper::TransactorType::updateEnergy(energy, acc);
        }
        return m_next.forEachHolderModuleAccesser(helper, acc);
    }
};

// FT_POOL_ROOT_NONPOLYMORPHIC (opt-in per unit, Marth's model implies it): the empty root has no virtual destructor and
// no vptr; the first soInstancePool level introduces the vptr. Evidence: the fighter modules carry
// __RTTI__18soInstancePoolRoot but no __vt__18soInstancePoolRoot, while the first pool level has its own vtable
// (__vt__163soInstancePool<..., 18soInstancePoolRoot, 18soTypeListNullType, 0>) and the second level destroys the first
// level's sub pool directly (addi r3, r3, 4 before the sub pool destructor). With the root polymorphic MWCC keeps the first
// level's teardown out of line in the second level instead. Opt-in only: switching every fighter at once lost exact
// functions elsewhere (TIPS.md), so each unit is checked on its own.
#include <ft/builder/ft_instance_pool_root.h>

template <typename Info, typename Parent, typename Next, int Index>
class soInstancePool : public Parent {
#if defined(FT_MARTH_RUNTIME_HELPERS) || defined(FT_POOL_ROOT_NONPOLYMORPHIC)
public:
    // The empty root is non-polymorphic (see soInstancePoolRoot); this pool owns its vptr.
    // Declare this before m_sub so MWCC reserves the pool's vptr first.
    virtual ~soInstancePool() { }
private:
#endif
    soInstancePoolSub<Info, Next> m_sub;
public:
    soInstancePool(soModuleAccesser* acc) : Parent(acc), m_sub(acc) { }
#if !defined(FT_MARTH_RUNTIME_HELPERS) && !defined(FT_POOL_ROOT_NONPOLYMORPHIC)
    ~soInstancePool() { }
#endif
    soInstancePoolSub<Info, Next>& getSub() { return m_sub; }
    // HYPOTHESIS: the mediators search one pool level with an empty soIntToType tag (as wnArticlePool::find).
    template <typename Predicate, int N>
    typename Info::Type* find(Predicate& predicate, const soIntToType<N>&) { return m_sub.find(predicate); }
    template <typename Helper>
    int forEachHolderModuleAccesser(const Helper& helper, soModuleAccesser* acc) {
        m_sub.forEachHolderModuleAccesser(helper, acc);
        return Parent::forEachHolderModuleAccesser(helper, acc);
    }
#ifdef WN_KINETIC_GENERIC_IN_FIGHTER_TU
    // The article generic mediator (wn_kinetic_mediator_impl.h) walks the same pools.
    typename Info::Type* getEnergy(const soIntToType<Index>&) { return m_sub.getEnergy(); }
#endif
#if defined(WN_KINETIC_GENERIC_IN_FIGHTER_TU) || defined(FT_LINK_ORDER)
    void clearSpeed() {
        for (int i = 0; i < Info::Count; i++)
            soKineticTransactHelper::checkClearSpeed(m_sub.getInstanceAt(i));
        Parent::clearSpeed();
    }
    template <typename T> void updateEnergy(soModuleAccesser* acc) {
#ifdef FT_LINK_ORDER
        m_sub.template updateEnergy<T>(acc);
#else
        for (int i = 0; i < Info::Count; i++) {
            typename Info::Type* energy = m_sub.getInstanceAt(i);
            if (energy->isEnable() == true && !energy->isSuspend())
                T::updateEnergy(energy, acc);
        }
#endif
        Parent::template updateEnergy<T>(acc);
    }
    template <typename Helper> void updateEnergy1(const Helper& helper, soModuleAccesser* acc) {
        m_sub.forEachHolderModuleAccesser(helper, acc);
        Parent::updateEnergy1(helper, acc);
    }
#endif
};

#if defined(FT_KIRBY_ARTICLE_POOLS)
// A user-declared ~soInstancePoolRoot stops MWCC from flattening the hierarchy teardowns.
// This level keeps that template argument and the vptr-then-sub layout without inheriting it.
template <typename Info, typename Next, int Index>
class soInstancePool<Info, soInstancePoolRoot, Next, Index> {
public:
    virtual ~soInstancePool() { }
private:
    soInstancePoolSub<Info, Next> m_sub;
public:
    soInstancePool(soModuleAccesser* acc) : m_sub(acc) { }
    soInstancePoolSub<Info, Next>& getSub() { return m_sub; }
    template <typename Helper>
    int forEachHolderModuleAccesser(const Helper& helper, soModuleAccesser* acc) {
        m_sub.forEachHolderModuleAccesser(helper, acc);
        return 0;
    }
};
#endif

// ---- the energies of a fighter (index, attribute: the ids passed to soKineticModule::addEnergy) ---------------

#define FT_KINETIC_INFO(Name, Energy, Index, Attr) \
    typedef soInstancePoolInfo<Energy, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<Index, Attr> > Name##Info

FT_KINETIC_INFO(ftKineticPoolMotion, ftKineticEnergyMotion, 0, 1);
FT_KINETIC_INFO(ftKineticPoolGravity, ftKineticEnergyGravity, 1, 1);
FT_KINETIC_INFO(ftKineticPoolController, ftKineticEnergyController, 2, 1);
FT_KINETIC_INFO(ftKineticPoolStop, ftKineticEnergyStop, 3, 1);
FT_KINETIC_INFO(ftKineticPoolDamage, ftKineticEnergyDamage, 4, 2);
FT_KINETIC_INFO(ftKineticPoolWind, soKineticEnergyWindNormal, 5, 4);
FT_KINETIC_INFO(ftKineticPoolGround, soKineticEnergyGroundMovement, 6, 8);
FT_KINETIC_INFO(ftKineticPoolJostle, soKineticEnergyJostle, 7, 4);

typedef soTypeList<ftKineticPoolMotionInfo, soTypeList<ftKineticPoolGravityInfo, soTypeList<ftKineticPoolControllerInfo,
    soTypeList<ftKineticPoolStopInfo, soTypeList<ftKineticPoolDamageInfo, soTypeList<ftKineticPoolWindInfo,
    soTypeList<ftKineticPoolGroundInfo, soTypeList<ftKineticPoolJostleInfo, soTypeListNullType> > > > > > > > ftKineticEnergyList;

// Level Index of the hierarchy (Name) and the pool it derives from (Name##Pool).
#define FT_KINETIC_POOL(Name, Index, Parent) \
    typedef soInstancePool<Name##Info, Parent, soTypeListNullType, Index> Name##Pool; \
    typedef soLineInvertHierarchy<wnKineticListPrefix<ftKineticEnergyList, Index + 1>::Type, soInstancePool, \
                                  soInstancePoolRoot> Name

typedef soInstancePoolRoot ftKineticPoolRoot;

FT_KINETIC_POOL(ftKineticPoolMotion, 0, ftKineticPoolRoot);
FT_KINETIC_POOL(ftKineticPoolGravity, 1, ftKineticPoolMotion);
FT_KINETIC_POOL(ftKineticPoolController, 2, ftKineticPoolGravity);
FT_KINETIC_POOL(ftKineticPoolStop, 3, ftKineticPoolController);
FT_KINETIC_POOL(ftKineticPoolDamage, 4, ftKineticPoolStop);
FT_KINETIC_POOL(ftKineticPoolWind, 5, ftKineticPoolDamage);
FT_KINETIC_POOL(ftKineticPoolGround, 6, ftKineticPoolWind);
FT_KINETIC_POOL(ftKineticPoolJostle, 7, ftKineticPoolGround);

#define FT_KINETIC_EACH_POOL(M) M(Jostle) M(Ground) M(Wind) M(Damage) M(Stop) M(Controller) M(Gravity) M(Motion)
#define FT_KINETIC_SUB(L) static_cast<ftKineticPool##L##Pool&>(m_pools).getSub()


// FT_KINETIC_MEDIATOR_TEMPLATE_NAME (opt-in): the fighter mediator under the original's name (RTTI of Fox, Falco and
// Wolf): soKineticMediatorImpl over the eight energies with ftKineticTransactor for the changes, the updates and the
// speeds (the class template of the articles' mediator, wn/wn_kinetic_mediator.h; this is its fighter specialization).
#ifdef FT_KINETIC_MEDIATOR_TEMPLATE_NAME
template <typename List, typename Transactors>
class soKineticMediatorImpl;
template <typename Change, typename Update, typename Speed, typename Helper>
struct soKineticTransactorInfo;
typedef soKineticTransactorInfo<ftKineticTransactor, ftKineticTransactor, ftKineticTransactor, ftKineticTransactHelper>
    ftKineticTransactorInfo;
typedef soKineticMediatorImpl<ftKineticEnergyList, ftKineticTransactorInfo> ftKineticMediatorImpl;
#endif
#if defined(FT_KINETIC_MEDIATOR_TEMPLATE_NAME) && defined(FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME)
// The mediator is the class template below (FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME) over ftKineticTransactor.
#else
#ifdef FT_KINETIC_MEDIATOR_TEMPLATE_NAME
template <>
class soKineticMediatorImpl<ftKineticEnergyList, ftKineticTransactorInfo> : public soKineticMediator {
#define FT_KINETIC_MEDIATOR_CLASS soKineticMediatorImpl
#else
class ftKineticMediatorImpl : public soKineticMediator {
#define FT_KINETIC_MEDIATOR_CLASS ftKineticMediatorImpl
#endif
    ftKineticPoolJostle m_pools; // +0x4
public:
    FT_KINETIC_MEDIATOR_CLASS(soModuleAccesser* acc) : m_pools(acc) { }
    ~FT_KINETIC_MEDIATOR_CLASS() { }
#undef FT_KINETIC_MEDIATOR_CLASS

#define FT_KINETIC_CLEAR(L)                                                                                               for (int i = 0; i < 1; i++) {                                                                                             soKineticTransactHelper::checkClearSpeed(FT_KINETIC_SUB(L).getInstanceAt(i));                                      }
    virtual void changeKinetic(int mode, soModuleAccesser* acc) {
        // The generic mediator has a fighter-local dispatcher in Luigi.
#ifdef FT_KINETIC_MEDIATOR_TRANSACTOR
        FT_KINETIC_MEDIATOR_TRANSACTOR::changeKinetic(mode, &m_pools, acc);
#else
        ftKineticTransactor::changeKinetic(mode, &m_pools, acc);
#endif
        FT_KINETIC_EACH_POOL(FT_KINETIC_CLEAR)
    }

#ifdef FT_KINETIC_MEDIATOR_DIRECT_UPDATES
#define FT_KINETIC_UPDATE(L)                                                                                              for (int i = 0; i < 1; i++) {                                                                                             ftKineticPool##L##Info::Type* energy = FT_KINETIC_SUB(L).getInstanceAt(i);                                             if (energy->isEnable() == true && !energy->isSuspend()) {                                                                  FT_KINETIC_MEDIATOR_TRANSACTOR::updateEnergy(energy, acc);                                                                    }                                                                                                                  }
#else
#define FT_KINETIC_UPDATE(L)                                                                                              for (int i = 0; i < 1; i++) {                                                                                             ftKineticPool##L##Info::Type* energy = FT_KINETIC_SUB(L).getInstanceAt(i);                                             if (energy->isEnable() == true && !energy->isSuspend()) {                                                                  ftKineticTransactor::updateEnergy(energy, acc);                                                                    }                                                                                                                  }
#endif
    virtual void updateEnergy(soModuleAccesser* acc) {
        FT_KINETIC_EACH_POOL(FT_KINETIC_UPDATE)
    }

    virtual void updateEnergy1(soModuleAccesser* acc, soKineticAttributeMask flag) {
#ifdef FT_KINETIC_MEDIATOR_DIRECT_UPDATES
        soKineticUpdateEnergyHolderHelper<FT_KINETIC_MEDIATOR_TRANSACTOR> helper(flag);
#else
        soKineticUpdateEnergyHolderHelper<ftKineticTransactor> helper(flag);
#endif
        m_pools.forEachHolderModuleAccesser(helper, acc);
    }

#ifdef FT_KINETIC_MEDIATOR_DIRECT_UPDATES
    virtual void updateEnergy2(soArray<soKineticEnergy**>* energies, soModuleAccesser* acc) {
        for (int i = 0; i < energies->size(); i++) {
            soKineticEnergy* energy = *energies->at(i);
            if (energy->isEnable() != false && energy->isSuspend() != true) {
                ftKineticTransactor::updateEnergy(energy, acc);
            }
        }
    }
#else
    virtual void updateEnergy2(soArray<soKineticEnergy**>* energies, soModuleAccesser* acc) {
        for (int i = 0; i < energies->size(); i++) {
            soKineticEnergy* energy = **&energies->at(i);
            if (energy->isEnable() != false && energy->isSuspend() != true) {
                if (energy->isEnable() == true && energy->isSuspend() == false) {
                    if (energy->isEnable() == true && energy->isSuspend() == false) {
                        energy->updateEnergy(acc);
                    }
                }
            }
        }
    }
#endif

#ifdef FT_KINETIC_MEDIATOR_POST_UPDATE
    virtual void postUpdateEnergy(soModuleAccesser*) { }
#else
    virtual void postUpdateEnergy() { }
#endif
    virtual void addSpeed(void* speed, soModuleAccesser* acc) { ftKineticTransactor::addSpeed(speed, &m_pools, acc); }
    virtual void addSpeedOutside(int type, void* speed, soModuleAccesser* acc) { ftKineticTransactor::addSpeedOutside(type, speed, &m_pools, acc); }
    virtual void notifyEventChangeStatus(void* a, void* b, const void* c, void* d) { ftKineticTransactor::notifyEventChangeStatus(a, b, c, d); }
    virtual int getMediateNum() { return 8; }
};

#endif

// ftXxxKineticTransactor of a fighter (changeKinetic is in the fighter REL, the rest is the ftKineticTransactor in sora_melee).
#define FT_KINETIC_TRANSACTOR(Name)                                                                                       class Name : public ftKineticTransactor {                                                                                 public:                                                                                                                       static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);                                                         template <typename E>                                                                                                   static void updateEnergy(E* energy, soModuleAccesser* acc) {                                                                if (energy->isEnable() != true) {                                                                                           return;                                                                                                             }                                                                                                                       if (energy->isSuspend()) {                                                                                                  return;                                                                                                             }                                                                                                                       return energy->updateEnergy(acc);                                                                                   }                                                                                                                   }

// The mediator of the fighters with their own ftXxxKineticTransactor (derived from ftKineticTransactor, with its own
// changeKinetic and updateEnergy<E> instances). Same code as ftKineticMediatorImpl.
// FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME (opt-in, Wario-Man): the original's name of this mediator (RTTI string),
// soKineticMediatorImpl<the eight energies, soKineticTransactorInfo<Change, Update, Speed, soKineticTransactHelper> >;
// ftKineticMediatorImplT<Change, Update> is spelled FT_KINETIC_MEDIATOR_T(Change, Update) then.
#ifdef FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
template <typename List, typename Transactors>
class soKineticMediatorImpl;
template <typename Change, typename Update, typename Speed, typename Helper>
struct soKineticTransactorInfo;
#define FT_KINETIC_MEDIATOR_T(Change, Update)                                                                                 soKineticMediatorImpl<ftKineticEnergyList, soKineticTransactorInfo<Change, Update, Update, soKineticTransactHelper> >
// The same with the transactor for the outside speeds and the helper spelled out, as in the RTTI strings (Peach, Captain).
#define FT_KINETIC_MEDIATOR_SPEED_T(Change, Update, Speed, Helper) \
    soKineticMediatorImpl<ftKineticEnergyList, soKineticTransactorInfo<Change, Update, Speed, Helper> >
#define FT_KINETIC_MEDIATOR_T_NAME soKineticMediatorImpl
// FT_LINK_ORDER: the mediator of any list that starts with the fighters' motion energy.
// BYTES, link order: the pools depend on the list, so they are instantiated with the mediator, after the article classes.
#ifdef FT_LINK_ORDER
#define FT_KINETIC_MEDIATOR_T_PARAMS typename Rest, typename Transactor, typename UpdateTransactor, typename SpeedTransactor, typename Helper
#define FT_KINETIC_MEDIATOR_T_LIST soTypeList<ftKineticPoolMotionInfo, Rest>
#else
#define FT_KINETIC_MEDIATOR_T_PARAMS typename Transactor, typename UpdateTransactor, typename SpeedTransactor, typename Helper
#define FT_KINETIC_MEDIATOR_T_LIST ftKineticEnergyList
#endif
template <FT_KINETIC_MEDIATOR_T_PARAMS>
class soKineticMediatorImpl<FT_KINETIC_MEDIATOR_T_LIST, soKineticTransactorInfo<Transactor, UpdateTransactor, SpeedTransactor, Helper> >
    : public soKineticMediator {
#ifdef FT_LINK_ORDER
    typedef soLineInvertHierarchy<FT_KINETIC_MEDIATOR_T_LIST, soInstancePool, soInstancePoolRoot> Pools;
    Pools m_pools; // +0x4
#else
    ftKineticPoolJostle m_pools; // +0x4
#endif
#else
#define FT_KINETIC_MEDIATOR_T(Change, Update) ftKineticMediatorImplT<Change, Update>
#define FT_KINETIC_MEDIATOR_SPEED_T(Change, Update, Speed, Helper) ftKineticMediatorImplT<Change, Update>
#define FT_KINETIC_MEDIATOR_T_NAME ftKineticMediatorImplT
template <typename Transactor, typename UpdateTransactor = Transactor>
class ftKineticMediatorImplT : public soKineticMediator {
    ftKineticPoolJostle m_pools; // +0x4
#endif
public:
#ifdef FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
    // Constructor and destructor are late template instances in ft_wario_man (after the null classes' weak
    // virtuals); the vtable and the virtuals follow at the end of the template sweep.
    FT_KINETIC_MEDIATOR_T_NAME(soModuleAccesser* acc);
    ~FT_KINETIC_MEDIATOR_T_NAME();
#else
    FT_KINETIC_MEDIATOR_T_NAME(soModuleAccesser* acc) : m_pools(acc) { }
    ~FT_KINETIC_MEDIATOR_T_NAME() { }
#endif

#undef FT_KINETIC_CLEAR
#define FT_KINETIC_CLEAR(L)                                                                                               for (int i = 0; i < 1; i++) {                                                                                             soKineticTransactHelper::checkClearSpeed(FT_KINETIC_SUB(L).getInstanceAt(i));                                      }
    virtual void changeKinetic(int mode, soModuleAccesser* acc) {
        Transactor::changeKinetic(mode, &m_pools, acc);
#ifdef FT_LINK_ORDER
        // BYTES, link order: every pool level handles its own energy and hands on to the level below it, so the weak
        // copies come out energy by energy (opt-in).
        m_pools.clearSpeed();
#else
        FT_KINETIC_EACH_POOL(FT_KINETIC_CLEAR)
#endif
    }

#undef FT_KINETIC_UPDATE
#define FT_KINETIC_UPDATE(L)                                                                                              for (int i = 0; i < 1; i++) {                                                                                             ftKineticPool##L##Info::Type* energy = FT_KINETIC_SUB(L).getInstanceAt(i);                                             if (energy->isEnable() == true && !energy->isSuspend()) {                                                                  UpdateTransactor::updateEnergy(energy, acc);                                                                    }                                                                                                                  }
    virtual void updateEnergy(soModuleAccesser* acc) {
#ifdef FT_LINK_ORDER
        m_pools.template updateEnergy<UpdateTransactor>(acc);
#else
        FT_KINETIC_EACH_POOL(FT_KINETIC_UPDATE)
#endif
    }

    virtual void updateEnergy1(soModuleAccesser* acc, soKineticAttributeMask flag) {
        soKineticUpdateEnergyHolderHelper<UpdateTransactor> helper(flag);
#ifdef FT_LINK_ORDER
        m_pools.updateEnergy1(helper, acc);
#else
        m_pools.forEachHolderModuleAccesser(helper, acc);
#endif
    }

    template <typename E>
    static void updateEnergyIfActive(E* energy, soModuleAccesser* acc) {
        if (energy->isEnable() == true && energy->isSuspend() == false) {
            UpdateTransactor::updateEnergy(energy, acc);
        }
    }

    virtual void updateEnergy2(soArray<soKineticEnergy**>* energies, soModuleAccesser* acc) {
        for (int i = 0; i < energies->size(); i++) {
            soKineticEnergy* energy = **&energies->at(i);
            if (energy->isEnable() != false && energy->isSuspend() != true) {
                updateEnergyIfActive(energy, acc);
            }
        }
    }

#ifdef FT_KINETIC_MEDIATOR_POST_UPDATE
    virtual void postUpdateEnergy(soModuleAccesser* acc) { Transactor::postUpdateEnergy(&m_pools, acc); }
#else
    virtual void postUpdateEnergy() { }
#endif
    virtual void addSpeed(void* speed, soModuleAccesser* acc) { UpdateTransactor::addSpeed(speed, &m_pools, acc); }
    virtual void addSpeedOutside(int type, void* speed, soModuleAccesser* acc) { UpdateTransactor::addSpeedOutside(type, speed, &m_pools, acc); }
    virtual void notifyEventChangeStatus(void* a, void* b, const void* c, void* d) { UpdateTransactor::notifyEventChangeStatus(a, b, c, d); }
    virtual int getMediateNum() { return 8; }
};

#ifdef FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#ifdef FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
template <FT_KINETIC_MEDIATOR_T_PARAMS>
soKineticMediatorImpl<FT_KINETIC_MEDIATOR_T_LIST, soKineticTransactorInfo<Transactor, UpdateTransactor, SpeedTransactor, Helper> >::
    soKineticMediatorImpl(soModuleAccesser* acc) : m_pools(acc) { }
template <FT_KINETIC_MEDIATOR_T_PARAMS>
soKineticMediatorImpl<FT_KINETIC_MEDIATOR_T_LIST, soKineticTransactorInfo<Transactor, UpdateTransactor, SpeedTransactor, Helper> >::
    ~soKineticMediatorImpl() { }
#else
template <typename Transactor, typename UpdateTransactor>
ftKineticMediatorImplT<Transactor, UpdateTransactor>::ftKineticMediatorImplT(soModuleAccesser* acc) : m_pools(acc) { }
template <typename Transactor, typename UpdateTransactor>
ftKineticMediatorImplT<Transactor, UpdateTransactor>::~ftKineticMediatorImplT() { }
#endif
#endif

#ifdef WN_KINETIC_GENERIC_IN_FIGHTER_TU
#include <wn/wn_kinetic_mediator_impl.h>
#endif
#endif

#ifdef WN_KINETIC_GENERIC_BUILDER
// The article map names include the mediator argument. Other units retain the
// established one-argument spelling and emitted template names.
template <typename T, typename M = ftKineticMediatorImpl>
class soKineticModuleBuildConfig {
public:
    typedef T ModuleType;
    typedef M MediatorType;
};
#else
template <typename T>
class soKineticModuleBuildConfig {
public:
    typedef T ModuleType;
    typedef ftKineticMediatorImpl MediatorType;
};
#endif

// Same with a fighter specific mediator (ftKineticMediatorImplT<ftXxxKineticTransactor>).
template <typename T, typename M>
class soKineticModuleBuildConfigMediator {
public:
    typedef T ModuleType;
    typedef M MediatorType;
};

template <typename BC>
class soKineticModuleBuilder {
    typename BC::ModuleType m_module;     // +0x0
    ftKineticEnergyManager m_manager;     // +0x30
    typename BC::MediatorType m_mediator; // +0xE0
public:
    soKineticModuleBuilder(soModuleAccesser* acc) :
        m_module(acc, &m_manager, &m_mediator), m_manager(false), m_mediator(acc) { }
    soKineticModule* getModule() { return &m_module; }
};

// SHADOW of BrawlHeaders/so/so_null.h: soNullable(bool) is out of line in the fighter RELs (FT_MODULE_BUILDER).
#pragma once

#include <StaticAssert.h>
#include <types.h>

// Note: The name of this class is hypothesized and does not appear in the
// compiled code files. Its existence is inferred from the use of multiple
// inheritance in its derived classes.
class soNull {
// fix for bug in Clang fork not producing empty vtable.
// This is technically incorrect as it will make soNull
// always 4 bytes when the bug only affects multiple
// inheritance, however soNull is never used on it's own
// so this shouldn't be an issue (for now?)
#ifndef __MWERKS__
    int pad;
#endif
};

// SO_NULL_BASE_PRIVATE (opt-in, the units that emit a module interface's type information): soNull never appears in an
// original base list, and MWCC leaves private bases out of it. The class layout is the same either way.
#ifdef SO_NULL_BASE_PRIVATE
#define SO_NULL_BASE_ACCESS private
#else
#define SO_NULL_BASE_ACCESS public
#endif

// SO_MODULE_PURE (opt-in, the units that define an interface's destructor and with it emit its vtable): the
// other slots of the original interface vtables are 0.
#ifdef SO_MODULE_PURE
#define SO_INTERFACE_PURE = 0
#else
#define SO_INTERFACE_PURE
#endif

#ifdef SO_NULLABLE_INTERFACE_TWO_LEVELS
// HYPOTHESIS: soNullableInterface has an interface of its own above it (name not evidenced; a private base does not show in the type
// records). The article constructors that hold a parameter accesser and an energy are cut into scheduling blocks by their
// instruction count before the dead stores of the base vtables go, and the cut of the original fits two levels above soNullable.
class soNullInterface {
public:
    virtual bool isNull() const = 0;
};
class soNullableInterface : private soNullInterface {
#else
class soNullableInterface {
#endif
public:
    virtual bool isNull() const = 0;
#ifdef SO_NULL_UNIT
    ~soNullableInterface() { } // BYTES: the null article's construction shows this level of the hierarchy
#endif
};

// MATCH-ONLY: upstream derives soNullable from soNullableInterface; units that need its RTTI define SO_NULLABLE_INTERFACE_BASE.
#if defined(SO_NULLABLE_INTERFACE_BASE) || defined(SO_NULLABLE_INTERFACE_TWO_LEVELS) || defined(SO_NULL_UNIT)
class soNullable : private soNullableInterface {
#else
class soNullable {
#endif
public:
    soNullable() { m_isNull = false; }
#if defined(SO_BUILDER_HELPERS_WEAK) || defined(FT_BUILDER_HELPERS_WEAK) || defined(SO_NULLABLE_CTOR_WEAK)
    // BYTES: the Enemy unit calls its own weak copy of this constructor (never_inline keeps the call).
    // (SO_NULLABLE_CTOR_WEAK: the enemy weapon unit, for this constructor alone.)
    soNullable(bool isNull) __attribute__((never_inline)) { m_isNull = isNull; }
#elif defined(FT_MODULE_BUILDER) && !defined(SO_NULLABLE_INLINE_CTOR)
    // BYTES: the fighter RELs call this constructor out of line (defined in ft_builder_noinline.h).
    // (A unit whose original inlines it defines SO_NULLABLE_INLINE_CTOR to take the inline body.)
    soNullable(bool isNull);
#else
    soNullable(bool isNull) { m_isNull = isNull; }
#endif
#ifdef SO_NULLABLE_EXTERN_ISNULL
    // MATCH-ONLY: the body and soNullable's table belong to another object.
    virtual bool isNull() const;
#else
    virtual bool isNull() const { return m_isNull; }
#endif
    void setNull(bool is_null) { m_isNull = is_null; }

    bool m_isNull;
};
static_assert(sizeof(soNullable) == 8, "Class is wrong size!");

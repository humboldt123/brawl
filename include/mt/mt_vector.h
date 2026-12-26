// Local BrawlHeaders shadow: allow the original Marth collision constructor call.
#pragma once

#include <StaticAssert.h>
#include <math.h>
#include <mt/mt_common.h>
#include <types.h>

class Vec3f;

// HYPOTHESIS: the coordinates live in a plain C struct that Vec2f derives from (as nw4r's VEC2 derives from _VEC2):
// copy construction then goes through the base's aggregate word copy (lwz/stw), which most units show, while the
// user assignment below copies the two floats.
#ifdef MT_VEC2F_PIKMIN_HELPERS
// The link maps of ft_pikmin, and two more fighter modules, name this weak helper right after Vec2f::isZero, its caller.
// BYTES: never_inline keeps the call.
inline bool mtIsZero(float value) __attribute__((never_inline)) {
    bool result = false;
    double magnitude = __fabs(value);
    value = magnitude;
    if (value < 0.00001f) result = true;
    return result;
}
#endif

struct Vec2fPlainBase {
    float m_x;
    float m_y;
};
#ifdef MT_VEC2F_MEMBER_COPY
// MATCH-ONLY: a unit whose functions still score better with float-wise copy construction; some vector copy in it
// is spelled wrong (in the original it is an assignment or a constructor from the components), not yet found.
class Vec2f {
public:
    float m_x;
    float m_y;
#else
class Vec2f : public Vec2fPlainBase {
public:
#endif

#ifdef IT_VEC2F_DEFAULT_OUT_OF_LINE
    Vec2f();
#else
    Vec2f() { }
#endif
    // The map names it Vec2f::set; the one unit that uses it (wnem_proc_common.cpp) calls the weak copy out of line.
    void set(float x, float y)
#ifndef MT_VEC2F_SET_INLINE // Opt-in: grCollStatus and mt_coll2d.cpp expand it in place.
        __attribute__((never_inline))
#endif
    {
        m_x = x;
        m_y = y;
    }
    inline Vec2f(const Vec3f& xyz)
#ifdef MT_VEC2F_FROM_VEC3_CTOR_NOINLINE
        __attribute__((never_inline)) // BYTES: retain the native constructor call.
#endif
        ;
    Vec2f(float x, float y)
#ifdef MT_VEC2F_CTOR_NOINLINE
        __attribute__((never_inline)) // BYTES: retain a proved out-of-line constructor call.
#endif
#ifdef MT_VEC2F_CTOR_OUT_OF_LINE
        ; // MATCH-ONLY: an owning unit supplies the weak constructor in native order.
#elif defined(MT_VEC2F_MEMBER_COPY)
        : m_x(x), m_y(y) { }
#else
    { m_x = x; m_y = y; }
#endif

#ifndef MT_VEC2F_IMPLICIT_ASSIGN // MATCH-ONLY: some units copy with the implicit (word-wise) assignment and elide copy temporaries.
    Vec2f& operator=(const Vec2f& source)
#ifdef MT_VEC2F_ASSIGN_NOINLINE
        __attribute__((never_inline)) // BYTES: preserve evidenced out-of-line assignments.
#endif
    {
        // MATCH-ONLY: retain the original assignment's scalar float copies.
        m_x = source.m_x;
        m_y = source.m_y;
        return *this;
    }
#endif

    friend Vec2f operator+(const Vec2f& lhs, const Vec2f& rhs) {
        Vec2f res;
        res.m_x = lhs.m_x + rhs.m_x;
        res.m_y = lhs.m_y + rhs.m_y;
        return res;
    }

#ifdef MT_VEC2F_SUB_MEMBER
    // The link maps name the subtraction Vec2f::__mi (class scope), so it is a member. A temporary on the left is then
    // read through the pointer its constructor call returns (Dolfin kinetic transactor); units opt in until all are checked.
    Vec2f operator-(const Vec2f& rhs) const {
        Vec2f res;
        res.m_x = m_x - rhs.m_x;
        res.m_y = m_y - rhs.m_y;
        return res;
    }
#else
    friend Vec2f operator-(const Vec2f& lhs, const Vec2f& rhs)
#ifdef MT_VEC2F_SUB_NOINLINE
        __attribute__((never_inline)) // BYTES: retain an evidenced out-of-line subtraction call.
#endif
    {
        Vec2f res;
        res.m_x = lhs.m_x - rhs.m_x;
        res.m_y = lhs.m_y - rhs.m_y;
        return res;
    }
#endif

#ifdef MT_VEC2F_MUL_SCALE
    // HYPOTHESIS: the weapon articles' vector product scales through the out-of-line scale helper into a local.
    Vec2f operator*(float c) {
        Vec2f res;
        scale(c, &res);
        return res;
    }
#else
    friend Vec2f operator*(const Vec2f& lhs, const float c)
#ifdef MT_VEC2F_MUL_NOINLINE
        __attribute__((never_inline)) // BYTES: the unit owns the weak copy and calls it (Wario bike kinetic transactor).
#endif
#ifdef MT_VEC2F_MUL_OUT_OF_LINE
        ; // BYTES: the owning unit calls the weak copy another unit of the REL carries.
#else
    {
        Vec2f res;
        res.m_x = lhs.m_x * c;
        res.m_y = lhs.m_y * c;
        return res;
    }
#endif

    friend Vec2f operator/(const Vec2f& lhs, float c) {
        return lhs * (1 / c);
    }
#endif

    Vec2f& operator+=(const Vec2f& v) {
        m_x = m_x + v.m_x;
        m_y = m_y + v.m_y;
        return *this;
    }

    Vec2f& operator-=(const Vec2f& v) {
        *this = *this - v;
        return *this;
    }

    Vec2f& operator*=(const float c) {
        m_x = m_x * c;
        m_y = m_y * c;
        return *this;
    }

    // HYPOTHESIS: native calls pass vector addresses; original reference qualifiers are unresolved.
    float mtVecAngle(Vec2f& other);
    void add(Vec2f* other, Vec2f* out);

    // MATCH-ONLY: const only for mt_vector.cpp, whose const members call it; the other units were matched against the
    // non-const declaration, and the const one changes their float register allocation (clCircle2D::checkIntersect,
    // soGroundModuleImpl::getTouchNormal).
    float lengthSq()
#ifdef MT_VEC2F_LENGTH_SQ_CONST
        const
#endif
#ifdef MT_VEC2F_LENGTH_SQ_OUT_OF_LINE
        __attribute__((never_inline)); // BYTES: retain the owning Vanish unit's helper calls.
#elif !defined(MT_VEC2F_LENGTH_SQ_SPLIT)
    {
        return m_x * m_x + m_y * m_y;
    }
#else
    { // MATCH-ONLY: opt-in for a unit whose function still allocates better with named squares.
        float xSq = m_x * m_x;
        float ySq = m_y * m_y;
        return xSq + ySq;
    }
#endif

    float length()
#ifdef MT_VEC2F_LENGTH_CONST
        const
#endif
#ifdef MT_VEC2F_LENGTH_NOINLINE
        __attribute__((never_inline)) // BYTES: the unit owns the weak copy and calls it (Wario bike kinetic transactor).
#endif
#ifdef MT_VEC2F_LENGTH_OUT_OF_LINE
        ; // BYTES: the owning unit calls the weak copy another unit of the REL carries.
#else
    {
#ifdef MT_VEC2F_LENGTH_INLINE_SQ
        // BYTES: this unit's length expands the squares in place; lengthSq stays a call for the other users.
        float lengthSquared = m_x * m_x + m_y * m_y;
#else
        float lengthSquared = this->lengthSq();
#endif
        // MATCH-ONLY: retain the original fabs double temporary and frsp at
        // conversion. The ordered <= comparison also preserves NaN behavior.
        double absolute = __fabs(lengthSquared);
        float magnitude = absolute;
        if (magnitude <= 1.17549435e-38f) return 0.0f;
        return lengthSquared * rsqrtf(lengthSquared);
    }
#endif

    // Writes this - v to out.
    void sub(const Vec2f* v, Vec2f* out)
#ifdef MT_VEC2F_DISTANCE_NOINLINE
        __attribute__((never_inline))
#endif
    {
        out->m_x = m_x - v->m_x;
        out->m_y = m_y - v->m_y;
    }

#ifdef MT_VEC2F_DISTANCE_NOINLINE
    // BYTES: the Enemy unit calls its weak out-of-line copy, which subtracts through sub.
    float distance(Vec2f* v) __attribute__((never_inline)) {
        Vec2f disp;
        sub(v, &disp);
        return disp.length();
    }
#elif defined(MU_SELCHAR_UNIT_DECLS) || defined(SO_GROUND_MODULE_IMPL_CTOR)
    // BYTES: the character select screen and the ground module (getTouchLineRate) subtract through sub too, but inline the
    // whole function.
    float distance(Vec2f* v) {
        Vec2f disp;
        sub(v, &disp);
        return disp.length();
    }
#elif defined(GR_COLL_STATUS_NATIVE_LAYOUT)
    // Opt-in: grCollStatus measures its touched lines with this and keeps the difference unnamed.
    float distance(Vec2f* v) { return (*this - *v).length(); }
#else
    float distance(Vec2f* v) {
        Vec2f disp = *this - *v;
        return disp.length();
    }
#endif

    void normalize();
    void normalize(const Vec2f* input);

    // The angle comes first: the callers set up the output pointer after it (the callee itself cannot tell the order).
    void rot(float rot, Vec2f* out) const;
    float angle(const Vec2f* v) const;

#ifdef MT_VEC2F_PIKMIN_HELPERS
    // The Pikmin article's link map names these three as Vec2f members (Vec2f::isZero, Vec2f::operator-, Vec2f::scale);
    // its kinetic transactor calls the weak out-of-line copies. BYTES: never_inline keeps them calls.
    bool isZero() __attribute__((never_inline)) {
        bool result = false;
        if (mtIsZero(m_x) && mtIsZero(m_y)) result = true;
        return result;
    }
    Vec2f operator-() __attribute__((never_inline)) {
        Vec2f result;
        result.m_x = -m_x;
        result.m_y = -m_y;
        return result;
    }
    void scale(float c) __attribute__((never_inline)) {
        m_x = m_x * c;
        m_y = m_y * c;
    }
#endif

    // Writes this vector scaled by c to out (the weapon articles call the out-of-line copy: opt in with MT_VEC2F_SCALE_NOINLINE).
    void scale(float c, Vec2f* out)
#ifdef MT_VEC2F_SCALE_NOINLINE
        __attribute__((never_inline)) // BYTES: retain the out-of-line weak helper.
#endif
    {
        out->m_x = m_x * c;
        out->m_y = m_y * c;
    }

    static void copy(Vec2f& dest, const Vec2f& src) {
#if defined(MATCHING) && !defined(MT_VEC2F_COPY_MEMBERWISE)
        __memcpy(&dest, &src, sizeof(Vec2f));
#else
        dest.m_x = src.m_x;
        dest.m_y = src.m_y;
#endif
    }
};
static_assert(sizeof(Vec2f) == 8, "Class is wrong size!");

class Vec3f {
public:
    static void IfCommon_exchangeStageObjPosToInfoPosFastCursor(const Vec3f* position, Vec3f* out);
    static Vec3f IfCommon_exchangeStageObjPosToInfoPosFastLoupe(const Vec3f* position);
    static Vec3f IfCommon_exchangeStageObjPosToInfoPos(const Vec3f* position, int unk1);
    union {
        struct {
            float m_x;
            float m_y;
            float m_z;
        };
        struct {
            float m_roll;
            float m_pitch;
            float m_yaw;
        };
    };

#ifdef MT_VEC3F_CTOR_IN_UNIT
    Vec3f(); // BYTES: the unit defines it inline after its functions, so that new Vec3f[n] passes its weak copy.
#else
    Vec3f() { }
#endif
    Vec3f(float x, float y, float z)
#if defined(FT_MARTH_COLLISION_VEC3F_NOINLINE) || defined(MT_VEC3F_CTOR_NOINLINE)
        __attribute__((never_inline)) // BYTES: retain the original out-of-line constructor.
#endif
        : m_x(x), m_y(y), m_z(z) { }

    // Native spring callers construct XYZ from an XY vector and a separate Z.
    // HYPOTHESIS: the original XY parameter's const qualifier is unresolved.
    Vec3f(const Vec2f& xy, float z)
#ifdef MT_VEC3F_FROM_VEC2_CTOR_NOINLINE
        __attribute__((never_inline)) // BYTES: retain the native constructor call.
#endif
        : m_x(xy.m_x), m_y(xy.m_y), m_z(z) { }

    // MT_VEC3F_IMPLICIT_ASSIGN: units whose Vec3f copies are aggregate word moves (lwz/stw: the article activations
    // that copy the position into wnActivateDesc) see the implicit copy assignment instead of this float one.
    // HYPOTHESIS: the original Vec3f has no user-declared assignment there; units that also call an out-of-line
    // __as__5Vec3f (the boomerangs, the aura ball, the Pit arrow) keep this one.
#ifndef MT_VEC3F_IMPLICIT_ASSIGN
    Vec3f& operator=(const Vec3f& orig)
#ifdef MT_VEC3F_ASSIGN_NOINLINE
        __attribute__((never_inline)) // BYTES: verified R.O.B. article assignment calls.
#endif
    {
        m_x = orig.m_x;
        m_y = orig.m_y;
        m_z = orig.m_z;
        return *this;
    }
#endif

    void set(float x, float y, float z)
#ifdef MT_VEC3F_SET_NOINLINE
        __attribute__((never_inline)) // BYTES: retain the out-of-line copy of Pikachu's Quick Attack.
#endif
    {
        m_x = x;
        m_y = y;
        m_z = z;
    }

    Vec2f* xy() const {
        return (Vec2f*)this;
    }

    // True when all three components are finite numbers (the map's name); defined by the unit that uses it
    // (wnem_proc_common.cpp), which calls it out of line.
#ifdef FT_FIGHTER_FIELDS
    bool testNormal(); // Fighter's unit expands it in place.
#else
    bool testNormal() __attribute__((never_inline));
#endif

    Vec3f operator+(const Vec3f& v)
#ifdef MT_VEC3F_ADD_CONST
        const // Opt-in: the sum of two const vectors (gfSceneRoot::initShadow adds the corners of its const box).
#endif
#ifdef MT_VEC3F_ADD_NOINLINE
        __attribute__((never_inline)) // BYTES: the Kirby Final unit calls its weak out-of-line sum.
#endif
        ;
    Vec3f operator-(const Vec3f& v)
#ifdef MT_VEC3F_OPERATORS_NOINLINE
        __attribute__((never_inline)) // BYTES: the Enemy unit calls its weak out-of-line copy.
#endif
        ;
#ifdef MT_VEC3F_UNARY_MINUS
    // Opt-in: the negated vector. Snake's Nikita launcher calls this weak paired-single copy (__mi__5Vec3fCFv).
    friend void Vec3fNegate(register Vec3f* pOut, register const Vec3f* v) {
        register f32 xy, z;

        // clang-format off
        asm {
            psq_l  xy, Vec3f.m_x(v), 0, 0
            psq_l  z, Vec3f.m_z(v), 1, 0
            ps_neg xy, xy
            ps_neg z, z
            psq_st xy, Vec3f.m_x(pOut), 0, 0
            psq_st z, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
    }
    Vec3f operator-() const __attribute__((never_inline)) {
        Vec3f result;
        Vec3fNegate(&result, this);
        return result;
    }
#endif

#ifdef MATCHING
    // BYTES: use paired-single operations for the verified inline vector add.
    friend void Vec3fAdd(register Vec3f* pOut, register const Vec3f* lhs,
                     register const Vec3f* rhs) {
#ifdef MT_VEC3F_ADD_FRESH_REGS
        // BYTES: separate loaded halves and sums retain the native paired-single lifetimes.
#if defined(MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST)
        // BYTES: the same text with the sums declared first and the halves in reverse (the effect module: its two node
        // offset adds sum in place, and the ground attach add reuses the left half's register for the right z).
        register f32 resultZ, resultXY, rightZ, rightXY, leftZ, leftXY;
#elif defined(MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER)
        // BYTES: the same text with the halves declared in operand order (the Big Blue course loop's callback position).
        register f32 leftXY, rightXY, leftZ, rightZ, resultXY, resultZ;
#elif defined(MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST)
        // BYTES: the same text with both left halves declared first (the Halberd turrets: `m_rot = rot + diff` in updateRot;
        // of the orders of the four halves only left-first gives the native f0/f2/f1 colouring).
        register f32 leftXY, leftZ, rightXY, rightZ, resultXY, resultZ;
#elif MT_VEC3F_ADD_FRESH_REGS + 0 == 2
        // BYTES: the two sums first and the loads in reverse, the order of MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
        // (ph_2ndary_controller defines MT_VEC3F_ADD_FRESH_REGS as 2).
        register f32 resultZ, resultXY, rightZ, leftZ, rightXY, leftXY;
#elif MT_VEC3F_ADD_FRESH_REGS + 0 == 3
        // MATCH-ONLY: the halves before the sums, the right operand first (mu_adv_seal defines MT_VEC3F_ADD_FRESH_REGS as 3;
        // of the orders tried only this one fits the three direct adds of muAdvSealWinMount::change_cur).
        register f32 rightZ, rightXY, leftZ, leftXY, resultZ, resultXY;
#else
        register f32 leftXY, rightZ, rightXY, leftZ, resultXY, resultZ;
#endif
        // clang-format off
        asm {
            psq_l leftXY, Vec3f.m_x(lhs), 0, 0
            psq_l rightXY, Vec3f.m_x(rhs), 0, 0
            psq_l leftZ, Vec3f.m_z(lhs), 1, 0
            psq_l rightZ, Vec3f.m_z(rhs), 1, 0
            ps_add resultXY, leftXY, rightXY
            ps_add resultZ, leftZ, rightZ
            psq_st resultXY, Vec3f.m_x(pOut), 0, 0
            psq_st resultZ, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
#else
#ifdef MT_VEC3F_ADD_Z_FRESH
        // BYTES: every load and both sums in their own register variable, declared in this order (the Popo transactor's
        // ice shot muzzle position: the standalone copy sums XY in place and Z fresh, the copy inlined into the article
        // dispatcher sums XY fresh and Z in place; of the 720 orders only this family gives both).
#ifdef MT_VEC3F_ADD_Z_FRESH_RIGHT_Z_FIRST
        // BYTES: setLineMdl keeps the right Z in f3 and uses f1 for the right XY and final Z.
        register f32 resultZ, resultXY, rightZ, rightXY, leftZ, leftXY;
#else
        register f32 resultZ, resultXY, rightXY, rightZ, leftZ, leftXY;
#endif

        // clang-format off
        asm {
            psq_l  leftXY, Vec3f.m_x(lhs), 0, 0
            psq_l  rightXY, Vec3f.m_x(rhs), 0, 0
            psq_l  leftZ, Vec3f.m_z(lhs), 1, 0
            psq_l  rightZ, Vec3f.m_z(rhs), 1, 0
            ps_add resultXY, leftXY, rightXY
            ps_add resultZ, leftZ, rightZ
            psq_st resultXY, Vec3f.m_x(pOut), 0, 0
            psq_st resultZ, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
#else
#ifdef MT_VEC3F_ADD_RHS_RESULT_XY_FIRST
        // MATCH-ONLY: retain the native independent XY/Z input lifetimes.
        register f32 fr2, fr3, fr1, fr0;
#elif defined(MT_VEC3F_ADD_NATIVE_ORDER_Z_FIRST)
        // BYTES: the native-order text with the Z halves declared first (left Z, right Z, left XY, right XY); Ike's
        // Final approach step adds the scaled direction into the position this way.
        register f32 fr2, fr0, fr3, fr1;
#elif defined(MT_VEC3F_ADD_OPERAND_ORDER_REGS)
        // BYTES: register variables declared in operand order (left XY, left Z, right XY, right Z); the Lucario aura
        // ball unit colours the sum of its two hand positions this way.
        register f32 fr0, fr1, fr2, fr3;
#else
        register f32 fr3, fr2, fr1, fr0;
#endif

        // clang-format off
        asm {
#if defined(MT_VEC3F_BIKE_UTILITY_OPERATORS) || defined(MT_VEC3F_ADD_NATIVE_ORDER) || defined(MT_VEC3F_ADD_RHS_RESULT_XY_FIRST) || \
    defined(MT_VEC3F_ADD_NATIVE_ORDER_Z_FIRST)
            // MATCH-ONLY: these native callers reuse the right operand registers for the result.
            psq_l  fr3, Vec3f.m_x(lhs), 0, 0
            psq_l  fr1, Vec3f.m_x(rhs), 0, 0
            psq_l  fr2, Vec3f.m_z(lhs), 1, 0
            psq_l  fr0, Vec3f.m_z(rhs), 1, 0
            ps_add fr1, fr3, fr1
            ps_add fr0, fr2, fr0
            psq_st fr1, Vec3f.m_x(pOut), 0, 0
            psq_st fr0, Vec3f.m_z(pOut), 1, 0
#else
            psq_l  fr0, Vec3f.m_x(lhs),   0, 0
            psq_l  fr2, Vec3f.m_x(rhs),   0, 0
            psq_l  fr1, Vec3f.m_z(lhs),   1, 0
            psq_l  fr3, Vec3f.m_z(rhs),   1, 0
            ps_add fr0, fr0, fr2
            ps_add fr1, fr1, fr3
            psq_st fr0, Vec3f.m_x(pOut), 0, 0
            psq_st fr1, Vec3f.m_z(pOut), 1, 0
#endif
        }
        // clang-format on
#endif
#endif
    }

    friend void Vec3fSub(register Vec3f* pOut, register const Vec3f* lhs,
                     register const Vec3f* rhs) {
#if defined(MT_VEC3F_SUB_COMPACT) && defined(MT_VEC3F_SUB_COMPACT_ASCENDING)
        // BYTES: the compact subtract with its variables declared in register order (the kart's distances along
        // the paths load the left operand into f0 and the right one into f1).
        register f32 fr0, fr1, fr2;
#elif defined(MT_VEC3F_SUB_COMPACT)
        register f32 fr1, fr0, fr2;
#elif defined(MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST)
        // BYTES: the fresh-register subtract with the two differences declared first and the loads in reverse. With
        // every value in its own register variable the scheduler keeps both z loads ahead of the first ps_sub, so all
        // four loads conflict and take f0-f3 in load order (the lasso reach status: `dir = target - start` through a
        // direct call, in both initStatus and execFixPos; a reused variable let the right z load share f1).
        register f32 frZ, frXY, frRhsZ, frLhsZ, frRhsXY, frLhsXY;
#elif defined(MT_VEC3F_SUB_FRESH_REGS) && defined(MT_VEC3F_SUB_FRESH_REGS_RIGHT_Z_SECOND)
        // MATCH-ONLY: declaration order found by search: left XY, right Z, right XY, left Z, then the Z and XY differences
        // (ftUtil: isBodyUp's `offset -= base` and calcAdventureMulValue's `target - pos`; this order
        // is one of the few found that give both functions the native colouring; the default order misses isBodyUp).
        register f32 frLhsXY, frRhsZ, frRhsXY, frLhsZ, frZ, frXY;
#elif defined(MT_VEC3F_SUB_FRESH_REGS)
        register f32 frLhsXY, frRhsXY, frLhsZ, frRhsZ, frXY, frZ;
#elif defined(MT_VEC3F_SUB_ASCENDING)
        // MATCH-ONLY: Finale's sweep uses the existing four-register subtract
        // with ascending register allocation; arithmetic and default are unchanged.
        register f32 fr0, fr1, fr2, fr3;
#elif defined(MT_VEC3F_ADD_OPERAND_ORDER_REGS)
        // BYTES: register variables declared in operand order (left XY, left Z, right XY, right Z); the Lucario aura
        // ball unit colours the sum of its two hand positions this way.
        register f32 fr0, fr1, fr2, fr3;
#else
        register f32 fr3, fr2, fr1, fr0;
#endif

        // clang-format off
        asm {
#if defined(MT_VEC3F_SUB_COMPACT)
            // MATCH-ONLY: the AI target-distance loop reuses the xy load
            // register for rhs.z, keeping the subtraction within three FPRs.
            psq_l  fr0, Vec3f.m_x(lhs), 0, 0
            psq_l  fr1, Vec3f.m_x(rhs), 0, 0
            psq_l  fr2, Vec3f.m_z(lhs), 1, 0
            ps_sub fr1, fr0, fr1
            psq_l  fr0, Vec3f.m_z(rhs), 1, 0
            ps_sub fr2, fr2, fr0
            psq_st fr1, Vec3f.m_x(pOut), 0, 0
            psq_st fr2, Vec3f.m_z(pOut), 1, 0
#elif defined(MT_VEC3F_SUB_FRESH_REGS) || defined(MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST)
            // MATCH-ONLY: each load and each difference in its own register variable, declared in this order (the
            // order selects the physical registers); the units that define MT_VEC3F_SUB_FRESH_REGS are built this way.
            psq_l  frLhsXY, Vec3f.m_x(lhs), 0, 0
            psq_l  frRhsXY, Vec3f.m_x(rhs), 0, 0
            psq_l  frLhsZ, Vec3f.m_z(lhs), 1, 0
            psq_l  frRhsZ, Vec3f.m_z(rhs), 1, 0
            ps_sub frXY, frLhsXY, frRhsXY
            ps_sub frZ, frLhsZ, frRhsZ
            psq_st frXY, Vec3f.m_x(pOut), 0, 0
            psq_st frZ, Vec3f.m_z(pOut), 1, 0
#elif defined(MT_VEC3F_BIKE_UTILITY_OPERATORS) || defined(MT_VEC3F_SUB_NATIVE_ORDER)
            // MATCH-ONLY: retain the same native register order for subtraction.
            psq_l  fr3, Vec3f.m_x(lhs), 0, 0
            psq_l  fr1, Vec3f.m_x(rhs), 0, 0
            psq_l  fr2, Vec3f.m_z(lhs), 1, 0
            psq_l  fr0, Vec3f.m_z(rhs), 1, 0
            ps_sub fr1, fr3, fr1
            ps_sub fr0, fr2, fr0
            psq_st fr1, Vec3f.m_x(pOut), 0, 0
            psq_st fr0, Vec3f.m_z(pOut), 1, 0
#else
            psq_l  fr0, Vec3f.m_x(lhs),   0, 0
            psq_l  fr1, Vec3f.m_x(rhs),   0, 0
            psq_l  fr2, Vec3f.m_z(lhs),   1, 0
            psq_l  fr3, Vec3f.m_z(rhs),   1, 0
            ps_sub fr0, fr0, fr1
            ps_sub fr1, fr2, fr3
            psq_st fr0, Vec3f.m_x(pOut), 0, 0
            psq_st fr1, Vec3f.m_z(pOut), 1, 0
#endif
        }
        // clang-format on
    }
#ifdef MT_VEC3F_OPERATOR_SUB_FRESH_REGS
    // BYTES: operator-'s own paired-single subtract, for a unit whose operator- and direct Vec3fSub calls colour their
    // registers differently (the lasso reach status: the distance `from - to` wants this declaration order while the
    // direct call wants MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST; no single order of the six variables gives both, all
    // 720 were compiled). The text is the MT_VEC3F_SUB_FRESH_REGS form.
    friend void Vec3fSubOperator(register Vec3f* pOut, register const Vec3f* lhs, register const Vec3f* rhs) {
        register f32 frLhsXY, frRhsXY, frLhsZ, frRhsZ, frXY, frZ;
        // clang-format off
        asm {
            psq_l  frLhsXY, Vec3f.m_x(lhs), 0, 0
            psq_l  frRhsXY, Vec3f.m_x(rhs), 0, 0
            psq_l  frLhsZ, Vec3f.m_z(lhs), 1, 0
            psq_l  frRhsZ, Vec3f.m_z(rhs), 1, 0
            ps_sub frXY, frLhsXY, frRhsXY
            ps_sub frZ, frLhsZ, frRhsZ
            psq_st frXY, Vec3f.m_x(pOut), 0, 0
            psq_st frZ, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
    }
#endif
    // out = from * (1 - t) + to * t in paired singles (the blend of Lucario's Final Smash entry).
    // HYPOTHESIS: the name and parameter order; the instruction sequence is the native one.
    friend void Vec3fBlend(register Vec3f* pOut, register const Vec3f* from, register const Vec3f* to, register float t) {
        register f32 outZ, outXY, toZ, toXY, fromZ, fromXY;
        register f32 rest = 1.0f - t;
        // clang-format off
        asm {
            psq_l     fromXY, Vec3f.m_x(from), 0, 0
            psq_l     fromZ, Vec3f.m_z(from), 1, 0
            psq_l     toXY, Vec3f.m_x(to), 0, 0
            psq_l     toZ, Vec3f.m_z(to), 1, 0
            ps_muls0  fromXY, fromXY, rest
            ps_muls0  fromZ, fromZ, rest
            ps_madds0 outXY, toXY, t, fromXY
            ps_madds0 outZ, toZ, t, fromZ
            psq_st    outXY, Vec3f.m_x(pOut), 0, 0
            psq_st    outZ, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
    }
    // MATCH-ONLY: paired-single scale used by the generic article code (opt in with MT_VEC3F_MUL_INLINE).
    // Two register forms reproduce the callers: by default the products overwrite the loaded halves; a unit
    // that defines MT_VEC3F_SCALE_FRESH_REGS gives each load and each product its own register variable and
    // lets the allocator place them (the stages, the item/weapon/model posture code, the camera).
    // MT_VEC3F_SCALE_XY_IN_PLACE scales x/y in place and gives only the z product a fresh register
    // (Link's kinetic transactor).
#ifdef MT_VEC3F_OPERATOR_MUL_FRESH_REGS
    // BYTES: operator*'s own paired-single scale, for a unit whose operator* and direct in-place Vec3fScale calls
    // colour their registers differently (soKineticEnergy3f: reflectSpeed / reflectAccel scale through operator* into
    // fresh registers, updateEnergy scales accel and brake in place; all 24 orders of one four-variable form were
    // compiled, each order gives one of the two and never both). The text is the MT_VEC3F_SCALE_FRESH_REGS form.
    friend void Vec3fScaleOperator(register Vec3f* pOut, register const Vec3f* v, register float c) {
        register f32 frXY, frZ, frA, frB;

        // clang-format off
        asm {
            psq_l    frXY, Vec3f.m_x(v), 0, 0
            psq_l    frZ, Vec3f.m_z(v), 1, 0
            ps_muls0 frA, frXY, c
            ps_muls0 frB, frZ, c
            psq_st   frA, Vec3f.m_x(pOut), 0, 0
            psq_st   frB, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
    }
#endif
    friend void Vec3fScale(register Vec3f* pOut, register const Vec3f* v, register float c) {
#ifdef MT_VEC3F_SCALE_FRESH_REGS
#if defined(FT_KIRBY_ARTICLE_POOLS) || defined(MT_VEC3F_SCALE_FRESH_REGS_Z_FIRST) || defined(MT_VEC3F_SCALE_Z_FIRST)
        // BYTES: ft_kirby FinalCutter, the thrown curry of the item customizers, catch-part and effect-module scales allocate frZ, frXY, frB, frA in this order.
        register f32 frZ, frXY, frB, frA;
#elif MT_VEC3F_SCALE_FRESH_REGS + 0 == 2
        // BYTES: ph_2ndary_controller allocates the products before the loads (defines MT_VEC3F_SCALE_FRESH_REGS as 2).
        register f32 frB, frA, frZ, frXY;
#else
        register f32 frXY, frZ, frA, frB;
#endif

        // clang-format off
        asm {
            psq_l    frXY, Vec3f.m_x(v), 0, 0
            psq_l    frZ, Vec3f.m_z(v), 1, 0
            ps_muls0 frA, frXY, c
            ps_muls0 frB, frZ, c
            psq_st   frA, Vec3f.m_x(pOut), 0, 0
            psq_st   frB, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
#elif defined(MT_VEC3F_SCALE_XY_IN_PLACE)
        register f32 frZ, frB, frXY;

        // clang-format off
        asm {
            psq_l    frXY, Vec3f.m_x(v), 0, 0
            psq_l    frZ, Vec3f.m_z(v), 1, 0
            ps_muls0 frXY, frXY, c
            ps_muls0 frB, frZ, c
            psq_st   frXY, Vec3f.m_x(pOut), 0, 0
            psq_st   frB, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
#else
        register f32 fr1, fr0;

        // clang-format off
        asm {
            psq_l    fr1, Vec3f.m_x(v), 0, 0
            psq_l    fr0, Vec3f.m_z(v), 1, 0
            ps_muls0 fr1, fr1, c
            ps_muls0 fr0, fr0, c
            psq_st   fr1, Vec3f.m_x(pOut), 0, 0
            psq_st   fr0, Vec3f.m_z(pOut), 1, 0
        }
        // clang-format on
#endif
    }

#else
    friend void Vec3fAdd(Vec3f* out, const Vec3f* lhs, const Vec3f* rhs) {
        out->m_x = lhs->m_x + rhs->m_x;
        out->m_y = lhs->m_y + rhs->m_y;
        out->m_z = lhs->m_z + rhs->m_z;
    }
    friend void Vec3fSub(Vec3f* pOut, const Vec3f* lhs, const Vec3f* rhs) {
        pOut->m_x = lhs->m_x - rhs->m_x;
        pOut->m_y = lhs->m_y - rhs->m_y;
        pOut->m_z = lhs->m_z - rhs->m_z;
    }
#endif

    Vec3f operator*(const float c) const;

    Vec3f operator/(const float c) {
#ifdef MT_VEC3F_DIV_SCALE
        // mt_vector.cpp's slerp scales straight into the result.
        Vec3f res;
        Vec3fScale(&res, this, 1 / c);
        return res;
#else
        return *this * (1 / c);
#endif
    }
#if defined(MT_VEC3F_DIV_SCALE) && defined(MT_VEC3F_DIV_CONST)
    // The same scale for a const vector (the motion module's const getters).
    Vec3f operator/(const float c) const {
        Vec3f res;
        Vec3fScale(&res, this, 1 / c);
        return res;
    }
#endif

    Vec3f& operator+=(const Vec3f& v)
#ifdef MT_VEC3F_OPERATORS_NOINLINE
        __attribute__((never_inline)) // BYTES: the Enemy unit calls its weak out-of-line copy, which adds in place.
    {
        Vec3fAdd(this, this, &v);
        return *this;
    }
#elif defined(MT_VEC3F_ADD_ASSIGN_IN_PLACE)
    // BYTES: add in place, expanded inline (no temporary on the stack).
    {
        Vec3fAdd(this, this, &v);
        return *this;
    }
#else
    {
#ifdef MU_MENU_CONTROLLER_STATIC_A_BUTTON
        Vec3fAdd(this, this, &v); // BYTES: the stage editor adds, subtracts and scales in place (opt-in with its unit macro).
#else
        *this = *this + v;
#endif
        return *this;
    }
#endif

    Vec3f& operator-=(const Vec3f& v) {
#ifdef MU_MENU_CONTROLLER_STATIC_A_BUTTON
        Vec3fSub(this, this, &v); // BYTES: see operator+= above.
#else
        *this = *this - v;
#endif
        return *this;
    }

    Vec3f& operator*=(const float c) {
#ifdef MU_MENU_CONTROLLER_STATIC_A_BUTTON
        Vec3fScale(this, this, c); // BYTES: see operator+= above.
#else
        *this = *this * c;
#endif
        return *this;
    }
#ifdef MU_MENU_CONTROLLER_STATIC_A_BUTTON
    Vec3f& operator/=(const float c) {
        Vec3fScale(this, this, 1 / c);
        return *this;
    }
#endif

    // Scales this vector by c in place.
    void scale(float c)
#ifdef MT_VEC3F_SCALE_NOINLINE
        __attribute__((never_inline)) // BYTES: the Enemy unit calls its weak out-of-line copy.
#endif
    {
        m_x = m_x * c;
        m_y = m_y * c;
        m_z = m_z * c;
    }

    float lengthSq() const
#ifdef MT_VEC3F_LENGTH_SQ_INLINE
    { // MATCH-ONLY: this unit expands the verified Z + (X + Y) grouping inline.
        float xSq = m_x * m_x;
        float ySq = m_y * m_y;
        float zSq = m_z * m_z;
        return zSq + (xSq + ySq);
    }
#elif defined(MT_VEC3F_LENGTH_SQ_NOINLINE)
    __attribute__((never_inline)) { // BYTES: this unit keeps its own weak out-of-line copy (plain grouping).
        return m_x * m_x + m_y * m_y + m_z * m_z;
    }
#elif defined(MT_VEC3F_LENGTH_SQ_PLAIN)
    { // BYTES: matches the plain left-to-right grouping mt_vector.cpp's own normalize/angle use.
        return m_x * m_x + m_y * m_y + m_z * m_z;
    }
#else
    ;
#endif
    void sub(const Vec3f* other, Vec3f* out);
    float length();
    float distance(Vec3f* v) {
        Vec3f disp = *this - *v;
        return disp.length();
    }
    // HYPOTHESIS: source argument order is unresolved; axis/angle/output roles are verified.
    void rot(const Vec3f* axis, float rot, Vec3f* out) const;
    void normalize();
    void normalize(const Vec3f* input);
    float angle(const Vec3f* v) const;
    void slerp(const Vec3f* v, Vec3f* out, float t) const;
};
static_assert(sizeof(Vec3f) == 12, "Class is wrong size!");

// Native Wario Utility callers identify these member operators and hidden returns.
// HYPOTHESIS: source const qualifiers retain the established declarations.
inline Vec3f Vec3f::operator+(const Vec3f& v)
#ifdef MT_VEC3F_ADD_CONST
    const
#endif
{
    Vec3f result;
    Vec3fAdd(&result, this, &v);
    return result;
}
#ifdef MT_VEC2F_MEMBER_COPY
inline Vec2f::Vec2f(const Vec3f& xyz) : m_x(xyz.m_x), m_y(xyz.m_y) { }
#else
inline Vec2f::Vec2f(const Vec3f& xyz) { m_x = xyz.m_x; m_y = xyz.m_y; }
#endif
#if defined(MATCHING) && defined(MT_VEC3F_MUL_INLINE)
inline Vec3f Vec3f::operator*(const float c) const {
    Vec3f result;
#ifdef MT_VEC3F_OPERATOR_MUL_FRESH_REGS
    Vec3fScaleOperator(&result, this, c);
#else
    Vec3fScale(&result, this, c);
#endif
    return result;
}
#endif

inline Vec3f Vec3f::operator-(const Vec3f& v)
#ifdef MT_VEC3F_SUB_NOINLINE
    __attribute__((never_inline)) // BYTES: retain the module's shared out-of-line subtraction.
#endif
{
    Vec3f result;
#if defined(MATCHING) && defined(MT_VEC3F_OPERATOR_SUB_FRESH_REGS)
    Vec3fSubOperator(&result, this, &v);
#else
    Vec3fSub(&result, this, &v);
#endif
    return result;
}


class Rect2D {
public:
    float m_left;
    float m_right;
    float m_up;
    float m_down;
};

Vec3f operator*(const float c, const Vec3f& v);

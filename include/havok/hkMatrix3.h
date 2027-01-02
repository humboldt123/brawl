#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector4.h>
#include <StaticAssert.h>

struct hkRotation;
struct hkQuaternion;

// 3x3 matrix stored as three column vectors (column-major): entry (row r, column c) is m_col<c>[r].
// The fourth lanes are retained by scalar/add operations and cleared by matrix products and setTranspose.
// Column members (not a float array): main.dol has an out-of-line weak hkMatrix3::__as that copies the 12 floats
// through hkVector4's float-wise operator=, and hkRotation (which is an hkMatrix3) is read by column everywhere.
// 16-byte alignment: main.dol's hkClassMember::TYPE_PROPERTIES gives hkMatrix3 alignment 16.
struct hkMatrix3 {
    hkVector4 m_col0; // 0x00
    hkVector4 m_col1; // 0x10
    hkVector4 m_col2; // 0x20

    // One zero vector copied to the three columns (inlined in hkKeyframedRigidMotion and hkMassProperties' ctor).
    void setZero() {
        hkVector4 zero;
        zero.setZero4();
        m_col0 = zero;
        m_col1 = zero;
        m_col2 = zero;
    }

    // this = lhs * rhs. HYPOTHESIS: the name; the inline form is evidenced by setMulInverse, which carries the product
    // inlined after its setTranspose call, while setMul and hkMatrix3_setMulMat3Mat3 are out-of-line copies of it.
    // lhs is copied to aligned locals first, so the product stays correct when this aliases lhs. BYTES: storing
    // through the element accessor is what hkSimpleConstraintUtil_InitInfo needs.
    void _setMul(const hkMatrix3& lhs, const hkMatrix3& rhs) {
        hkVector4 columns[3];
        columns[0] = lhs.m_col0;
        columns[1] = lhs.m_col1;
        columns[2] = lhs.m_col2;

        for (int i = 0; i < 3; i++) {
#ifdef HK_MATRIX3_MUL_BY_COLUMN
            // MATCH-ONLY: InitInfo reads each right-hand column in x, y, z order.
            const hkVector4& column = rhs.getColumn(i);
            const hkReal v0 = column.x;
            const hkReal v1 = column.y;
            const hkReal v2 = column.z;
#else
            const float* b = &rhs.getColumn(i).x;
            const float v2 = b[2];
            const float v1 = b[1];
            const float v0 = b[0];
#endif
            (*this)(0, i) = v0 * columns[0].x + v1 * columns[1].x + v2 * columns[2].x;
            (*this)(1, i) = v0 * columns[0].y + v1 * columns[1].y + v2 * columns[2].y;
            (*this)(2, i) = v0 * columns[0].z + v1 * columns[1].z + v2 * columns[2].z;
            (*this)(3, i) = 0.0f;
        }
    }

    // Zero matrix with ones on the diagonal (inlined into hkTransform::setIdentity; out-of-line copy at 0x8032BD74).
    void setIdentity() {
        setZero();
        hkReal one = 1.0f;
        m_col0.x = one;
        m_col1.y = one;
        m_col2.z = one;
    }
    // Zero matrix with the three given diagonal entries (hkBoxMotion's inertia getters: the dead stores of the zero
    // temporary stay on the stack). BYTES: writing through the element accessor is what hkMathUtil needs.
    void setDiagonal(hkReal m00, hkReal m11, hkReal m22) {
        setZero();
        (*this)(0, 0) = m00;
        (*this)(1, 1) = m11;
        (*this)(2, 2) = m22;
    }
    // Element (row, column) (out-of-line copy at 0x80291270).
#ifdef HK_MATRIX3_OUTLINE_ELEMENT
    // BYTES: the LU decomposition calls the column-based out-of-line copy.
    hkReal& operator()(int row, int column) __attribute__((never_inline));
#else
    hkReal& operator()(int row, int column) { return (&m_col0.x)[column * 4 + row]; }
#endif
    // Column i (out-of-line copies: non-const in hkPoweredChainData.o, const in hkBoxBoxCollisionDetection.o).
    hkVector4& getColumn(int i) { return (&m_col0)[i]; }
    const hkVector4& getColumn(int i) const { return (&m_col0)[i]; }
    // Row `row` of the matrix, w = 0 (out-of-line copy in hkCollideCapsuleUtil.o).
    void getRow(int row, hkVector4& r) const {
        r.set(getColumn(0)(row), getColumn(1)(row), getColumn(2)(row), 0.0f);
    }

    void transpose();
    void setTranspose(const hkMatrix3& other);
    void setMul(const hkMatrix3& lhs, const hkMatrix3& rhs);
    void setMul(float scalar, const hkMatrix3& other);
    void setMulInverse(const hkMatrix3& lhs, const hkMatrix3& rhs);
    hkBool isApproximatelyEqual(float epsilon, const hkMatrix3& other) const;
    hkResult invert(float epsilon);
    void invertSymmetric();
    void add(const hkMatrix3& other);
    void mul(float scalar);
    // HYPOTHESIS: callers establish the basis storage, but not the source type name.
    void changeBasis(const hkRotation& basis);
} __attribute__((aligned(16)));

static_assert(sizeof(hkMatrix3) == 0x30, "hkMatrix3 size");

void hkMatrix3_setMulMat3Mat3(hkMatrix3* dst, const hkMatrix3* lhs, const hkMatrix3* rhs);
void hkMatrix3_invertSymmetric(hkMatrix3* matrix);

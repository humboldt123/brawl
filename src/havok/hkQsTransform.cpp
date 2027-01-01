// hkQsTransform.o (main.dol 0x80284DB0-0x8028564C)
// translation + rotation (quaternion) + scale. setMul is standard qs-transform math checked against the asm
//   0x80284DB0   380  get4x4ColumnMajor
//   0x80284F2C   192  set4x4ColumnMajor
//   0x80284FEC   640  setInverse
//   0x8028526C   900  setMul
//   0x802855F0    92  setMulInverseMul
#define HK_VECTOR4_CROSS_BY_INDEX // MATCH-ONLY: setInverse, setMul
#define HK_QUATERNION_SETMUL_REAL_REFS // setMul
#include <havok/hkMathUtil.h>
#include <havok/hkQsTransform.h>
#include <havok/hkTransform.h>


// Build the 4x4 as (rotation * scale, translation) via an hkTransform, then let it write the floats
void hkQsTransform::get4x4ColumnMajor(hkReal* m) const {
    hkRotation rotMatrix;
    rotMatrix.set(m_rotation);

    hkRotation scaMatrix;
    // HYPOTHESIS: the redundant setZero (the target zeroes two dead temporaries before the diagonal)
    hkMatrix3* s = &scaMatrix; // TODO: clean up (the pointer computes the setMul argument first, as in the target)
    s->setZero();
    s->setDiagonal(m_scale.x, m_scale.y, m_scale.z);

    hkRotation rotSca;
    rotSca.setMul(rotMatrix, scaMatrix);

    hkTransform temp;
    temp.m_rotation = rotSca;
    temp.m_translation = m_translation;
    temp.get4x4ColumnMajor(m);
}

// the bool it returns is "no skew", so false means the matrix couldn't be represented exactly
hkBool hkQsTransform::set4x4ColumnMajor(const hkReal* p) {
    int dummy __attribute__((aligned(16))) = 0; // TODO: clean up (propagation off, keeps the bool test unfolded)
    hkMathUtil::Decomposition decomposition;
    hkMathUtil::decompose4x4ColTransform(p, decomposition);

    m_translation = decomposition.m_translation;
    m_rotation = decomposition.m_rotation;
    m_scale = decomposition.m_scale;

    return !(bool)decomposition.m_hasSkew;
}

void hkQsTransform::setInverse(const hkQsTransform& t) {
    m_translation._setRotatedInverseDir(t.m_rotation, t.m_translation);
    hkReal minusOne = -1.0f;
    m_translation.mul4(minusOne);

    m_rotation.m_vec.x = -t.m_rotation.m_vec.x;
    m_rotation.m_vec.y = -t.m_rotation.m_vec.y;
    m_rotation.m_vec.z = -t.m_rotation.m_vec.z;
    m_rotation.m_vec.w = t.m_rotation.m_vec.w;

    // scale just flips to 1/scale, w gets cleared
    hkVector4 invScale;
    invScale._setReciprocal4(t.m_scale);
    m_scale.setXYZ0(invScale);
}

// this = a * b: b's translation gets scaled and rotated by a and then moved by a's translation,
// rotations multiply, scales multiply per axis
void hkQsTransform::setMul(const hkQsTransform& a, const hkQsTransform& b) {
    const hkQuaternion& rotation = a.m_rotation; // MATCH-ONLY: one reference for both products (f82975db37)
    hkVector4 rotated;
    rotated._setRotatedDir(rotation, b.m_translation);
    m_translation.setAdd4(a.m_translation, rotated);
    m_rotation.setMul(rotation, b.m_rotation);
    m_scale.setMul4(a.m_scale, b.m_scale);
}

// this = inverse(a) * b
// HYPOTHESIS: the original calls setInverse/setMul here instead of inlining them. i couldn't get that without
// wrecking the other two (dont_inline turns off the quat helper inlining too), so this one is left as is
void hkQsTransform::setMulInverseMul(const hkQsTransform& a, const hkQsTransform& b) {
    hkQsTransform inv;
    inv.setInverse(a);
    setMul(inv, b);
}

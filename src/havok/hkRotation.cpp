// Havok translation unit hkRotation.o (main.dol 0x80285A6C-0x80285CCC).
// Not yet decompiled. Functions in address order:
//   0x80285A6C   196  set
//   0x80285B30   412  isOrthonormal
#include <havok/hkRotation.h>
#include <math.h>

void hkRotation::set(const hkQuaternion& q) {
    hkReal x2 = q.m_vec.x + q.m_vec.x;
    hkReal y2 = q.m_vec.y + q.m_vec.y;
    hkReal z2 = q.m_vec.z + q.m_vec.z;
    hkReal xx = x2 * q.m_vec.x;
    hkReal xy = y2 * q.m_vec.x;
    hkReal xz = z2 * q.m_vec.x;
    hkReal yy = y2 * q.m_vec.y;
    hkReal yz = z2 * q.m_vec.y;
    hkReal zz = z2 * q.m_vec.z;
    hkReal xw = x2 * q.m_vec.w;
    hkReal yw = y2 * q.m_vec.w;
    hkReal zw = z2 * q.m_vec.w;

    m_col0.x = 1.0f - (yy + zz);
    m_col0.y = xy + zw;
    m_col0.z = xz - yw;
    m_col0.w = 0.0f;
    m_col1.x = xy - zw;
    m_col1.y = 1.0f - (xx + zz);
    m_col1.z = yz + xw;
    m_col1.w = 0.0f;
    m_col2.x = xz + yw;
    m_col2.y = yz - xw;
    m_col2.z = 1.0f - (xx + yy);
    m_col2.w = 0.0f;
}

// TODO: clean up (hkVector4::equals3 with the absolute values in hoisted locals; declaration order w, x, y, z picks
// the float registers. Same shape as hkMatrix3_equals3 with another order.)
static inline hkBool hkRotation_equals3(const hkVector4& a, const hkVector4& v, hkReal epsilon) {
    hkVector4 diff;
    hkReal aw;
    hkReal ax;
    hkReal ay;
    hkReal az;
    diff.setSub4(a, v);
    ax = (hkReal)fabs(diff.x);
    ay = (hkReal)fabs(diff.y);
    az = (hkReal)fabs(diff.z);
    aw = (hkReal)fabs(diff.w);
    diff.set(ax, ay, az, aw);
    hkVector4 eps;
    eps.setAll(epsilon);
    return (eps.compareLessThan4(diff) & 0xE) == 0;
}

hkBool hkRotation::isOrthonormal(hkReal epsilon) const {
    if ((hkReal)fabs(m_col0.lengthSquared3() - 1.0f) > epsilon) {
        return false;
    }
    if ((hkReal)fabs(m_col1.lengthSquared3() - 1.0f) > epsilon) {
        return false;
    }
    if ((hkReal)fabs(m_col2.lengthSquared3() - 1.0f) > epsilon) {
        return false;
    }
    hkVector4 cross;
    cross.setCross(m_col0, m_col1);
    return hkRotation_equals3(cross, m_col2, epsilon);
}

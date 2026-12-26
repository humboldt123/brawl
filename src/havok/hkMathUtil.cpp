// hkMathUtil.o (main.dol 0x802821DC-0x802829C4)
// only decompose4x4ColTransform is in this build: splits a 4x4 matrix into translation, rotation, scale and skew.
// the calls follow the asm one for one
//   0x802821DC  2024  decompose4x4ColTransform
#include <havok/hkMathUtil.h>
#include <havok/hkTransform.h>

// the identity transform sitting in .data (hkTransform::getIdentity), used for the skew check at the end
extern hkMatrix3 lbl_804864F0;


void hkMathUtil::decompose4x4ColTransform(const hkReal* matrixIn, Decomposition& out) {
    // this is an iteration so give up after 30 rounds
    const int maxNumIterations = 30;
    const hkReal tolerance = 1.1920929e-07f;

    hkTransform t;
    t.set4x4ColumnMajor(matrixIn);

    out.m_translation = t.m_translation;

    // basis: keep averaging the matrix with its inverse transpose until it stops changing, that converges
    // on the closest pure rotation (polar decomposition)
    {
        hkRotation qCur, qNext, qInvT;

        hkRotation& rCur = qCur;

        // TODO: clean up (the references keep both addresses in saved registers across the loop, as the target does)
        hkRotation& rNext = qNext;
        int numIterations = 0;
        rNext = t.m_rotation;
        do {
            rCur = rNext;

            qInvT = rCur;
            qInvT.invert(tolerance);
            qInvT.transpose();

            hkMatrix3 temp;
            temp = rCur;
            temp.add(qInvT);
            rNext.setMul(0.5f, temp);

            numIterations++;
        } while (numIterations < maxNumIterations && !(bool)rNext.isApproximatelyEqual(tolerance, rCur));

        out.m_basis = qNext;
    }

    // rotation quaternion + whether the basis mirrors things
    {
        hkMatrix3& basis = out.m_basis;
        hkVector4 c1 = basis.m_col0;
        c1.normalize3();
        hkVector4 c2 = basis.m_col1;
        c2.normalize3();
        hkVector4 c3 = basis.m_col2;
        c3.normalize3();

        hkVector4 r0;
        r0.setCross(c2, c3);
        hkReal determinant = c1.dot3(r0);

        if (determinant < 0.0f) {
            // handedness got flipped, so flip one column back. the scale will undo it
            c1.mul4(-1.0f);
        }

        out.m_flips = (determinant < 0.0f);

        {
            hkRotation rot;
            rot.m_col0 = c1;
            rot.m_col1 = c2;
            rot.m_col2 = c3;
            hkQuaternion q;
            q.set(rot);
            out.m_rotation = q;
            hkReal lenSq = out.m_rotation.m_vec.lengthSquared4();
            hkReal inv = 0.0f;
            if (lenSq != inv) {
                inv = hkVector4_sqrtInverse(lenSq);
            }
            out.m_rotation.m_vec.mul4(inv);
        }
    }

    // scale and skew: undo the rotation and what's left over is both
    {
        hkQuaternion rotInvQ;
        rotInvQ.m_vec.x = -out.m_rotation.m_vec.x;
        rotInvQ.m_vec.y = -out.m_rotation.m_vec.y;
        rotInvQ.m_vec.z = -out.m_rotation.m_vec.z;
        rotInvQ.m_vec.w = out.m_rotation.m_vec.w;
        hkRotation rotInvM;
        rotInvM.set(rotInvQ);

        out.m_scaleAndSkew.setMul(rotInvM, t.m_rotation);
    }

    // scale is just the diagonal
    {
        hkMatrix3& ss = out.m_scaleAndSkew;
        out.m_scale.set(ss.m_col0.x, ss.m_col1.y, ss.m_col2.z, 0.0f);

        // HYPOTHESIS: 0.001 is the tolerance for "is the scale 1"
        hkVector4 one;
        one.setAll(1.0f);
        // TODO: clean up (equals3 spelled out as in hkMatrix3_equals3; 93.8 vs 93.1)
        hkVector4 diff;
        hkReal ax;
        hkReal ay;
        hkReal az;
        hkReal aw;
        diff.setSub4(out.m_scale, one);
        ax = (hkReal)fabs(diff.x);
        ay = (hkReal)fabs(diff.y);
        az = (hkReal)fabs(diff.z);
        aw = (hkReal)fabs(diff.w);
        diff.set(ax, ay, az, aw);
        hkVector4 eps;
        eps.setAll(0.001f);
        out.m_hasScale = !((eps.compareLessThan4(diff) & 0xE) == 0);
    }

    // skew: scaleAndSkew = scale * skew, so skew = inverse(scale) * scaleAndSkew. if that isn't the identity there's skew
    {
        hkMatrix3 scaleInv;
        scaleInv.setDiagonal(1.0f / out.m_scale.x, 1.0f / out.m_scale.y, 1.0f / out.m_scale.z);
        out.m_skew.setMul(scaleInv, out.m_scaleAndSkew);

        out.m_hasSkew = !out.m_skew.isApproximatelyEqual(0.001f, lbl_804864F0);
    }
}

// Havok translation unit hkChainBuildJacobian.o (main.dol 0x8028FBC8-0x80290594).
// Functions in address order:
//   0x8028FBC8  2508  hkBallSocketChainBuildJacobian
#include <types.h>
#include <havok/hkVector4.h>
#include <havok/hkMatrix3.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkConstraintQueryIn.h>

// One Jacobian row of a chain link (one per constrained axis, three per link). HYPOTHESIS: names.
struct hkChainJacobianRow {
    hkVector4 m_linear;   // 0x00
    hkVector4 m_angularA; // 0x10
    hkVector4 m_angularB; // 0x20
};

// The chain's schema (tag 0x17, 0x07, then its size), followed by the accumulator offsets of the chained bodies.
struct hkBallSocketChainSchema {
    u32 m_tag;                   // 0x00
    int m_numConstraints;        // 0x04
    hkReal m_tau;                // 0x08
    hkReal m_damping;            // 0x0c
    int m_accumulatorOffsets[1]; // 0x10

    // HYPOTHESIS: accessor named in the PC SDK library.
    const int* getAccumulatorOffsetsBase() const { return m_accumulatorOffsets; }
    // HYPOTHESIS: the PC SDK library has an initBallSocketChainSchema member taking these arguments.
    void init(int numConstraints, const int* accumulatorOffsets, hkReal tau, hkReal damping) {
        m_numConstraints = numConstraints;
        m_tau = tau;
        m_damping = damping;
        int numOffsets = numConstraints + 1;
        m_tag = 0x17070000 | (numOffsets * 4 + 0x10);
        int* dst = m_accumulatorOffsets;
        while (numOffsets-- > 0) {
            *dst++ = *accumulatorOffsets++;
        }
    }
};

// Per link: the transposed off-diagonal block of the previous link, the inverted (Schur complement) diagonal block
// and that inverse times this link's off-diagonal block (the block tridiagonal LU factors). HYPOTHESIS: names.
struct hkBallSocketChainMatrices {
    hkMatrix3 m_offDiagonalT;       // 0x00
    hkMatrix3 m_inverseDiagonal;    // 0x30
    hkMatrix3 m_scaledOffDiagonal;  // 0x60
};

static inline void hkChain_mul4(hkVector4& v, const hkVector4& a) {
    v(0) *= a(0);
    v(1) *= a(1);
    v(2) *= a(2);
    v(3) *= a(3);
}

static inline hkSimdReal hkChain_horizontalAdd3(const hkVector4& v) {
    return v.z + (v.x + v.y);
}

// HYPOTHESIS: the lane-wise products with every element reached through operator()(int), like hkVector4ByIndex.h.
static inline void hkChain_setMul4(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    out(0) = a(0) * b(0);
    out(1) = a(1) * b(1);
    out(2) = a(2) * b(2);
    out(3) = a(3) * b(3);
}

static inline hkReal hkChain_max2(hkReal a, hkReal b) {
    return a > b ? a : b;
}

// HYPOTHESIS: accessors of the two angular parts of a row.
static inline const hkVector4& hkRowAngA(const hkChainJacobianRow& r) { return r.m_angularA; }
static inline const hkVector4& hkRowAngB(const hkChainJacobianRow& r) { return r.m_angularB; }

// HYPOTHESIS: J M^-1 J^T of two rows of the same link: both bodies contribute.
static inline hkReal hkChain_getDiagonalEntry(const hkChainJacobianRow& ra, const hkChainJacobianRow& rb, const hkVelocityAccumulator* accA,
    const hkVelocityAccumulator* accB) {
    hkVector4 lin;
    hkChain_setMul4(lin, ra.m_linear, rb.m_linear);
    hkVector4 angA;
    hkChain_setMul4(angA, ra.m_angularA, rb.m_angularA);
    hkVector4 angB;
    hkChain_setMul4(angB, ra.m_angularB, rb.m_angularB);
    hkVector4 invMassA;
    invMassA.setAll(accA->unk30.w);
    hkVector4 invMassB;
    invMassB.setAll(accB->unk30.w);
    hkVector4 linA;
    linA.setMul4(invMassA, lin);
    hkVector4 linB;
    linB.setMul4(invMassB, lin);
    hkChain_mul4(angA, accA->unk30);
    hkChain_mul4(angB, accB->unk30);
    linA.add4(linB);
    angA.add4(angB);
    angA.add4(linA);
    return hkChain_horizontalAdd3(angA);
}

// HYPOTHESIS: one entry of the symmetric diagonal block, written to both of its places.
static inline void hkChain_setDiagonalEntry(hkMatrix3& diagonal, int a, int b, const hkChainJacobianRow& ra,
                                            const hkChainJacobianRow& rb, const hkVelocityAccumulator* accA,
                                            const hkVelocityAccumulator* accB) {
    hkReal v = hkChain_getDiagonalEntry(ra, rb, accA, accB);
    diagonal.getColumn(b)(a) = v;
    diagonal.getColumn(a)(b) = v;
}

// HYPOTHESIS: J M^-1 J^T of a row of one link and a row of the next one, through the body they share. The sum is stored
// straight into the block: returning it adds a local that the image does not have.
static inline void hkChain_setCouplingEntry(hkMatrix3& offDiagonal, int a, int b, const hkChainJacobianRow& ra,
                                            const hkChainJacobianRow& rb, const hkVelocityAccumulator* acc) {
    hkVector4 lin;
    lin.setMul4(ra.m_linear, rb.m_linear);
    hkVector4 ang;
    ang.setMul4(hkRowAngB(ra), hkRowAngA(rb));
    hkVector4 invMass;
    invMass.setAll(acc->unk30.w);
    hkVector4 linW;
    linW.setMul4(invMass, lin);
    hkChain_mul4(ang, acc->unk30);
    ang.sub4(linW);
    offDiagonal.getColumn(b)(a) = ang.z + (ang.x + ang.y);
}

// hkBallSocketChainBuildJacobian (map name): writes the chain schema, then for every link the 3x3 blocks of the
// chain's effective mass matrix (J M^-1 J^T: the diagonal block with cfm added, the block coupling it to the next
// link) and their block LU factors into the Jacobian buffer.
// TODO: clean up: raw float views of the blocks.
// HYPOTHESIS: the PC SDK library has the factorization as a function of its own; here it is inlined.
static inline void hkChain_buildLuDecomposition(int numConstraints, hkReal cfm, const hkChainJacobianRow* rows, const int* offsets,
                                               const char* accumulators, hkBallSocketChainMatrices* matrices) {
    hkMatrix3 prevOffDiagonal;
    hkMatrix3 prevScaled;
    prevOffDiagonal.setZero();
    prevScaled.setZero();

    for (int i = 0; i < numConstraints; i++) {
        int numRows = 3; // per link
        hkMatrix3 diagonal;
        const int next = i + 1;
        // HYPOTHESIS: both bodies declared outside the loops.
        const hkVelocityAccumulator* accA;
        const hkVelocityAccumulator* accB;
        int row = i * numRows; // the first row of link i
        for (int a = 0; a < 3; a++) {
            for (int b = a; b < 3; b++) {
                // MATCH-ONLY: bound here, read after the rows.
                const int& offsetB = offsets[next];
                accA = (const hkVelocityAccumulator*)(accumulators + offsets[i]);
                const hkChainJacobianRow& ra = rows[row + a];
                const hkChainJacobianRow& rb = rows[row + b];
                accB = (const hkVelocityAccumulator*)(accumulators + offsetB);
                hkChain_setDiagonalEntry(diagonal, a, b, ra, rb, accA, accB);
            }
            diagonal.getColumn(a)(a) += cfm;
        }

        hkMatrix3 offDiagonal;
        offDiagonal.setZero();
        if (i < numConstraints - 1) {
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 3; b++) {
                    const int offset = offsets[i + 1];
                    const hkVelocityAccumulator* acc = (const hkVelocityAccumulator*)(accumulators + offset);
                    const hkChainJacobianRow& ra = rows[row + a];
                    const hkChainJacobianRow& rb = rows[b + row + 3];
                    hkChain_setCouplingEntry(offDiagonal, a, b, ra, rb, acc);
                }
            }
        } else {
            offDiagonal.m_col0.setZero4();
            offDiagonal.m_col1.setZero4();
            offDiagonal.m_col2.setZero4();
        }

        {
            // The transpose of the previous link's coupling block (fourth lanes cleared).
            hkReal* d = &matrices[i].m_offDiagonalT.m_col0.x;
            const hkReal* s = &prevOffDiagonal.m_col0.x;
            d[0] = s[0];
            d[5] = s[5];
            d[10] = s[10];
            d[3] = 0.0f;
            d[7] = 0.0f;
            d[11] = 0.0f;
            d[1] = s[4];
            d[4] = s[1];
            d[2] = s[8];
            d[8] = s[2];
            d[6] = s[9];
            d[9] = s[6];
        }
        hkMatrix3 correction;
        hkMatrix3_setMulMat3Mat3(&correction, &matrices[i].m_offDiagonalT, &prevScaled);
        matrices[i].m_inverseDiagonal = diagonal;
        matrices[i].m_inverseDiagonal.m_col0.sub4(correction.m_col0);
        matrices[i].m_inverseDiagonal.m_col1.sub4(correction.m_col1);
        matrices[i].m_inverseDiagonal.m_col2.sub4(correction.m_col2);
        for (int d = 0; d < 3; d++) {
            hkVector4& column = matrices[i].m_inverseDiagonal.getColumn(d);
            column(d) = hkChain_max2(column(d), 1.1920929e-07f);
        }
        hkMatrix3_invertSymmetric(&matrices[i].m_inverseDiagonal);
        hkMatrix3_setMulMat3Mat3(&matrices[i].m_scaledOffDiagonal, &matrices[i].m_inverseDiagonal, &offDiagonal);
        prevOffDiagonal = offDiagonal;
        prevScaled = matrices[i].m_scaledOffDiagonal;
    }
}

extern "C" void fn_8028FBC8(int numConstraints, const int* accumulatorOffsets, const char* accumulators,
                            const hkChainJacobianRow* rows, const hkConstraintQueryIn& in, hkConstraintQueryOut& out,
                            hkReal tau, hkReal damping, hkReal cfm) {
    hkBallSocketChainSchema* schema = (hkBallSocketChainSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->init(numConstraints, accumulatorOffsets, tau, damping);
    const int* offsets = schema->getAccumulatorOffsetsBase();
    hkBallSocketChainMatrices* matrices = (hkBallSocketChainMatrices*)(hkJacobianElement*)out.m_jacobians;
    const int matricesSize = numConstraints * sizeof(hkBallSocketChainMatrices);
    hkChain_buildLuDecomposition(numConstraints, cfm, rows, offsets, accumulators, matrices);
    char* jacobiansEnd = (char*)(hkJacobianElement*)out.m_jacobians + matricesSize;
    out.m_jacobians = (hkJacobianElement*)(jacobiansEnd + (numConstraints + 1) * 16);
    out.m_jacobianSchemas =
        (hkJacobianSchema*)((char*)(hkJacobianSchema*)out.m_jacobianSchemas + (schema->m_tag & 0xffff));
}

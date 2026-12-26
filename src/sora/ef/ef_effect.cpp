#include <ef/ef_effect.h>
#include <ef/ef_manager.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <string.h>
#include <types.h>

float lbl_805A0100;

efEffect::efEffect(const char* name, u8 group) {
    m_state = 1;
    m_name = name;
    m_group = group;
    m_slowDivisor = 1;
    m_frame = 0.0f;
    m_nextFrame = 0.0f;
    m_rate = 1.0f;
    m_parent = NULL;
    m_nodeIndex = 0;
    m_pauseRequest = false;
    unkD_b6 = true;
    unkD_b5 = false;
    unk20 = 0;
    m_trans.m_x = m_trans.m_y = m_trans.m_z = 0.0f;
    m_rot.m_x = m_rot.m_y = m_rot.m_z = 0.0f;
    m_scale.m_z = m_scale.m_y = m_scale.m_x = 1.0f;
    efManager::getInstance()->addEffect(this);
}

efEffect::~efEffect() {
    efManager::getInstance()->removeEffect(this);
}

void efEffect::processEffect() {
    if (getState() == 2 || getState() == 1) {
        m_nextFrame = m_frame + lbl_805A0100 * (1.0f / m_slowDivisor);
        if (m_nextFrame >= m_frame) {
            update(m_nextFrame - m_frame);
        }
        m_frame = m_nextFrame;
        if (getState() == 1) {
            m_state = 2;
        }
    }
    if (m_pauseRequest == true) {
        m_state = 4;
        m_pauseRequest = false;
    }
}

void efEffect::render() { }

void efEffect::pause() {
    m_pauseRequest = true;
}

void efEffect::end() {
    m_state = 3;
    endCallback();
}

void efEffect::endCallback() { }

void efEffect::endForce() {
    if (getState() != 6) {
        m_state = 3;
        m_state = 6;
        delete this;
    }
}

void efEffect::getWorldMatrix(Matrix* out) {
    out->setSRT(m_scale, m_rot, m_trans);
    if (m_parent != NULL) {
        Matrix parent(true);
        getParentWorldMatrix(&parent);
        parent.mul(out, out);
    }
    if (unkD_b5) {
        (*out)(2, 3) *= 0.07f;
    }
}

extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];
extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand[0x18];
// nw4r::g3d::ScnObj::GetMtx (the map name; no declaration in the local headers)
extern "C" bool GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(const nw4r::g3d::ScnObj* self, int type, Matrix* out);

// BYTES: the release build keeps the evaluation of these checks although their results are not used.
static inline int isFinite(float f) {
    int res = 1;
    u32 i;
    __memcpy(&i, &f, 4);
    if ((i >> 23 & 0xFF) == 0xFF)
        res = 0;
    return res;
}

static inline void checkMatrixFinite(Matrix* m) {
    float* row = &(*m)(0, 0);
    for (int i = 0; i < 9; i += 3, row += 4) {
        for (int col = 0; col < 4; col++) {
            float f = row[col];
            if ((float)__fabs(f) > 100000000.0f || !isFinite(f)) {
                return;
            }
        }
    }
}

// The world matrix of the parent the effect hangs on: the identity without a parent, else the matrix of the model
// node the effect is attached to (or the parent's own world matrix).
void efEffect::getParentWorldMatrix(Matrix* out) {
    bool valid = false;
    nw4r::g3d::ScnObj* parent = m_parent;
    if (parent == NULL) {
        out->setIdentity();
    } else {
        bool isSimple = false;
        if (parent != NULL) {
            int* typeObj = (int*)TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
            if (parent->IsDerivedFrom((int*)&typeObj)) {
                isSimple = true;
            }
        }
        nw4r::g3d::ScnMdlSimple* simple = isSimple ? (nw4r::g3d::ScnMdlSimple*)parent : NULL;
        if (simple != NULL) {
            valid = simple->GetScnMtxPos(out, nw4r::g3d::ScnObj::MTX_WORLD, m_nodeIndex);
        } else {
            bool isModel = false;
            parent = m_parent;
            if (parent != NULL) {
                int* typeObj = (int*)TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand;
                if (parent->IsDerivedFrom((int*)&typeObj)) {
                    isModel = true;
                }
            }
            nw4r::g3d::ScnObj* model = isModel ? parent : NULL;
            if (model != NULL) {
                nw4r::g3d::ScnMdlSimple* inner = *reinterpret_cast<nw4r::g3d::ScnMdlSimple**>(reinterpret_cast<u8*>(model) + 0xE8);
                valid = inner->GetScnMtxPos(out, nw4r::g3d::ScnObj::MTX_WORLD, m_nodeIndex);
            } else {
                valid = GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(m_parent, nw4r::g3d::ScnObj::MTX_WORLD, out);
            }
        }
    }
    if (valid) {
        checkMatrixFinite(out);
    }
}

// TODO: clean up, give variables real names
namespace jj_8005ACE8 {
extern "C" char lbl_8040AA68[];

// HYPOTHESIS: the weak nw4r::g3d::G3dObj::IsDerivedFrom copy this unit emits (map name, vtable slot); still a C stand-in.
extern "C" int IsDerivedFrom__Q34nw4r3g3d6G3dObjCFQ44nw4r3g3d6G3dObj7TypeObj(void* unused, int* arg1)
{
    return *arg1 == (int)lbl_8040AA68;
}
}


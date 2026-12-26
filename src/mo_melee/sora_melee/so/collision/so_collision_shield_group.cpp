// The log's out-of-line destructor is defined here; the collision manager's view of the class declares it.
#define SO_COLLISION_MANAGER_IMPL
#include <so/collision/so_collision_log.h>
#undef SO_COLLISION_MANAGER_IMPL

#include <cl/cl_collision.h>
#include <so/collision/so_collision_shield_group.h>
#include <so/collision/so_collision_shield_part.h>
#include <types.h>

soCollisionShieldGroup::soCollisionShieldGroup() {
    unk0 = -1;
    m_partStart = 0;
    m_partSize = 0;
    m_scaleX = 1.0f;
    m_scaleY = 1.0f;
    m_scaleZ = 1.0f;
    m_flags = 0;
    m_hopAngle = 0.0f;
    m_attackMul = 1.0f;
    m_speedMul = 1.0f;
    m_lifeMul = 0.0f;
    m_isFront = false;
    m_isHop = false;
    m_isTurn = false;
    m_isNoMBall = false;
    m_isNoHop = false;
    unkC = 0.0f;
    unk8 = 0.0f;
}

soCollisionLog::~soCollisionLog() { }

soCollisionShieldGroup::~soCollisionShieldGroup() { }

void soCollisionShieldGroup::init() {
    m_partStart = -1;
    m_partSize = 0;
    unk0 = 0;
    m_hopAngle = 0.0f;
    m_attackMul = 1.0f;
    m_speedMul = 1.0f;
    m_lifeMul = 0.0f;
    m_isFront = false;
    m_isHop = false;
    m_isTurn = false;
    m_isNoMBall = false;
    m_isNoHop = false;
    unkC = 0.0f;
    unk8 = 0.0f;
}

void soCollisionShieldGroup::reset(soCollision* collision, soArray<soCollisionShieldPart>* parts, float posX, float scale, float lr) {
    m_posX = posX;
    _94 = scale;
    m_Lr = lr;
    if (unk0 != -1) {
        soCollisionShieldPart* part;
        for (int i = 0; i < m_partSize; i++) {
            part = &parts->at(m_partStart + i);
            part->reset(collision->getCollision(i, unk0));
        }
    }
}

// BYTES: the group data as add reads it. The header's four-bit flag field is four one-bit group flags (front, hop, turn,
// no hop from the top bit down) that the original extracts from one loaded word, so the view keeps the word whole. A
// reflector group carries its reflector values inline right after the shield set (the header's pointer member is not read).
struct soCollisionShieldGroupDataFlags {
    soSet<soCollisionShieldData> m_shieldDataSet;
    u32 m_flagsWord;
};

// TODO(wave10): 92%/88%. One mr/lwz scheduling swap remains in each add.
int soCollisionShieldGroup::add(soCollision* collision, soArray<soCollisionShieldPart>* parts, soCollisionShieldGroupData* data, u32 groupIndex, u32 partStart) {
    soCollisionShieldGroupDataFlags* group = reinterpret_cast<soCollisionShieldGroupDataFlags*>(data);
    int shieldNum = group->m_shieldDataSet.m_size;
    int i;
    soCollisionShieldData* shield;
    u32 flags = group->m_flagsWord; // MATCH-ONLY: one word load, the bit fields of the header reload it per flag
    m_isFront = (flags >> 31) & 1;
    m_isHop = (flags >> 30) & 1;
    m_isTurn = (flags >> 29) & 1;
    m_isNoHop = (flags >> 28) & 1;
    shield = group->m_shieldDataSet.m_elements;
    for (i = 0; i < shieldNum; i++) {
        collision->allocateCollision(i, shield->m_shapeType, groupIndex);
        parts->at(partStart + i).setData(shield);
        shield++;
    }
    m_partStart = partStart;
    m_partSize = i;
    unk0 = groupIndex;
    return i;
}

int soCollisionShieldGroup::add(soCollision* collision, soArray<soCollisionShieldPart>* parts, soCollisionReflectorGroupData* data, u32 groupIndex, u32 partStart) {
    soCollisionReflectorData* reflector = reinterpret_cast<soCollisionReflectorData*>(data);
    float lifeMul, attackLimit, speedMul, attackMul;
    u32 noMBall = reflector->m_isNoMBall;
    attackMul = reflector->m_attackMul;
    speedMul = reflector->m_speedMul;
    attackLimit = reflector->m_attackLimit;
    lifeMul = reflector->m_lifeMul;
    int shieldNum;
    int i;
    soCollisionShieldData* shield;
    m_attackMul = attackMul;
    m_speedMul = speedMul;
    m_attackLimit = attackLimit;
    m_lifeMul = lifeMul;
    m_isNoMBall = noMBall;
    shieldNum = data->m_shieldDataSet.m_size;
    shield = data->m_shieldDataSet.m_elements;
    for (i = 0; i < shieldNum; i++) {
        collision->allocateCollision(i, shield->m_shapeType, groupIndex);
        parts->at(partStart + i).setData(shield);
        shield++;
    }
    m_partStart = partStart;
    m_partSize = i;
    unk0 = groupIndex;
    return i;
}

void soCollisionShieldGroup::set(soArray<soCollisionShieldPart>* parts, u32 index, soCollisionShieldData* data) {
    parts->at(m_partStart + index).setData(data);
}

void soCollisionShieldGroup::setReflectorData(const soCollisionReflectorData* data) {
    m_attackMul = data->m_attackMul;
    m_speedMul = data->m_speedMul;
    m_attackLimit = data->m_attackLimit;
    m_lifeMul = data->m_lifeMul;
    m_isNoMBall = data->m_isNoMBall;
}

// HYPOTHESIS: defined in so_collision.cpp; the front-only groups hand their facing to it.
void soCollisionSetGroupUnk50(soCollision* collision, float value, u32 groupIndex);

// TODO(nonmatching): one lfs/lwz swap away with float parameters (no frsp). The whole shield module family (activate / update of the
// interface, the null and the impl class) is declared with doubles and has to change together.
bool soCollisionShieldGroup::update(soCollision* collision, soArray<soCollisionShieldPart>* parts, soModelModule* model, double posX, double scale, double lr) {
    m_posX = posX;
    _94 = scale;
    m_Lr = lr;
    if (unk0 != -1) {
        soCollisionShieldPart* part;
        bool isUpdate = false;
        for (int i = 0; i < m_partSize; i++) {
            part = &parts->at(m_partStart + i);
            if (part->update(model, collision->getCollision(i, unk0), _94) == true) {
                isUpdate = true;
            }
        }
        collision->initLog(unk0);
        collision->updateGroup(m_posX, lr, unk0);
        if (m_isFront == true) {
            soCollisionSetGroupUnk50(collision, lr, unk0);
        }
        return isUpdate;
    }
    return false;
}

bool soCollisionShieldGroup::isShield(soArray<soCollisionShieldPart>* parts, u32 index) const {
    return parts->at(m_partStart + index).m_isActive != 0;
}

void soCollisionShieldGroup::setStatus(soArray<soCollisionShieldPart>* parts, u32 index, u32 status) {
    parts->at(m_partStart + index).m_isActive = status;
}

void soCollisionShieldGroup::clearAll(soArray<soCollisionShieldPart>* parts) {
    for (int i = 0; i < m_partSize; i++) {
        parts->at(m_partStart + i).m_isActive = 0;
    }
}

Vec3f soCollisionShieldGroup::getCenterPos(soCollision* collision, u32 index) {
    return collision->getCollision(index, unk0)->getCenterPos();
}

void soCollisionShieldGroup::setTargetProperty(soArray<soCollisionShieldPart>* parts, u32 property) {
    for (int i = 0; i < m_partSize; i++) {
        parts->at(m_partStart + i).setTargetProperty(property);
    }
}

void soCollisionShieldGroup::renderDebug(nw4r::math::_MTX34* view, soCollision* collision, soArray<soCollisionShieldPart>* parts) {
    if (unk0 != -1) {
        soCollisionShieldPart* part;
        int i = 0;
        for (; i < m_partSize; i++) {
            part = &parts->at(m_partStart + i);
            part->debugDisplay(view, collision->getCollision(i, unk0));
        }
    }
}

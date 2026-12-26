#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define GF_GAMEFRAME_COUNTER_INLINE_CTOR
#include <so/so_target_search_unit.h>
#include <so/area/so_area_module_impl.h>
#include <so/camera/so_camera_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/so_target_search_module_impl.h>
#include <types.h>

soTargetSearchUnit::soTargetSearchUnit() : unk4(NULL) {
    m_frameCounter.reset();
    m_frameCounter.start();
}

soTargetSearchUnit::~soTargetSearchUnit() {}

void soTargetSearchUnit::createTargetSearchUnit(soModuleAccesser* acc, UnkTargetSearchUnit* data) {
    // HYPOTHESIS: the original reads the area module's null state and drops the result.
    acc->getAreaModule().isNull();
    unk4 = data;
    m_frameCounter.reset();
    m_frameCounter.start();
}

void soTargetSearchUnit::initInterval(soModuleAccesser* acc) {
    unk14 = unk4->m_interval;
}

void soTargetSearchUnit::resetIntervalCount() {
    m_frameCounter.reset();
    m_frameCounter.start();
}

static inline soTargetSearchModule& getTargetSearchModule(soModuleAccesser* acc) {
    return *static_cast<soTargetSearchModule*>(acc->m_enumerationStart->m_targetSearchModule);
}

// The paired-single product, component by component (mt_vector.h has no such function).
static inline void Vec3fMul(register Vec3f* pOut, register const Vec3f* lhs, register const Vec3f* rhs) {
    register f32 lhsXY, lhsZ, rhsZ, rhsXY, productZ;

    // clang-format off
    asm {
        psq_l  lhsXY, Vec3f.m_x(lhs), 0, 0
        psq_l  lhsZ, Vec3f.m_z(lhs), 1, 0
        psq_l  rhsXY, Vec3f.m_x(rhs), 0, 0
        psq_l  rhsZ, Vec3f.m_z(rhs), 1, 0
        ps_mul rhsXY, lhsXY, rhsXY
        ps_mul productZ, lhsZ, rhsZ
        psq_st rhsXY, Vec3f.m_x(pOut), 0, 0
        psq_st productZ, Vec3f.m_z(pOut), 1, 0
    }
    // clang-format on
}

static inline bool isSamePosition(const Vec3f& a, const Vec3f& b) {
    return a.m_x == b.m_x && a.m_y == b.m_y && a.m_z == b.m_z;
}

// Tells whether the target is in one of the unit's four areas, in sight (with the ground ray check the parameters ask for)
// and inside the search angle.
bool soTargetSearchUnit::isSearchTargetSub(soModuleAccesser* acc, u32 target) {
    // Angles from -100 down are camera conditions: the target is found as soon as the owner is out of the picture.
    if (unk4->m_angle == -100.0f) {
        if (!acc->getCameraModule().isClipIn(true)) {
            return true;
        }
    } else if (unk4->m_angle == -101.0f) {
        if (acc->getCameraModule().isLocked() == true && !acc->getCameraModule().isClipIn(true)) {
            return true;
        }
    } else if (unk4->m_angle == -102.0f) {
        if (!acc->getCameraModule().isClipInAll(true)) {
            return true;
        }
    } else if (unk4->m_angle == -103.0f) {
        if (acc->getCameraModule().isLocked() == true && !acc->getCameraModule().isClipInAll(true)) {
            return true;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (unk4->m_areas[i] == -1 || !checkTargetInArea(acc, unk4->m_areas[i], target)) {
            continue;
        }
        s32 rayCheckKind = unk4->m_rayCheckKind;
        if (rayCheckKind == 0) {
            return true;
        }
        if (rayCheckKind == 1 || rayCheckKind == 2) {
            Vec3f selfPos = getSelfPos(acc);
            Vec3f targetPos = getTargetPos(acc, target);
            bool rayKind = true;
            if (unk4->m_rayCheckKind == 2) {
                rayKind = false;
            }
            Vec3f start = selfPos;
            Vec3f hitPos;
            Vec3f hitNormal;
            Vec3f ray;
            bool isHit = true;
            do {
                Vec3fSub(&ray, &targetPos, &start);
                if (getTargetSearchModule(acc).rayCheckCacheCheck(&start, &ray, &hitPos, &hitNormal, rayKind, true) == true) {
                    isHit = true;
                } else if (getTargetSearchModule(acc).rayCheckCacheCheck(&start, &ray, &hitPos, &hitNormal, rayKind, false) == true) {
                    isHit = false;
                } else {
                    bool isCached = isHit;
                    isHit = acc->getGroundModule().rayCheck(&start, &ray, &hitPos, &hitNormal, rayKind);
                    if (isCached == true) {
                        getTargetSearchModule(acc).rayCheckCacheSet(&start, &ray, &hitPos, &hitNormal, rayKind, isHit);
                    }
                }
                if (isHit != true) {
                    break;
                }
                if (isSamePosition(start, hitPos)) {
                    break;
                }
                if (!(unk4->m_angle >= 0.0f)) {
                    break;
                }
                // A slope the target could stand on does not hide it: go on from just above the hit.
                float angle = 57.29578f * Vec2f(hitNormal.m_x, hitNormal.m_y).angle(&Vec2f(-ray.m_x, -ray.m_y));
                if (angle > 90.0f || angle < 0.0f || !(90.0f - angle <= unk4->m_angle)) {
                    break;
                }
                isHit = false;
                start = hitPos;
                Vec3f step;
                Vec3f scale(0.0f, 3.0f, 0.0f);
                Vec3fMul(&step, &hitNormal, &scale);
                Vec3fAdd(&start, &start, &step);
            } while (true);
            if (!isHit) {
                return true;
            }
        }
    }
    return false;
}

bool soTargetSearchUnit::isFoundTarget(soModuleAccesser* acc, u32 target) {
    if (!checkTargetExist(acc, target)) {
        return false;
    }
    if (unk14 > 0 && m_frameCounter.getCounter() != 0) {
        return false;
    }
    return isSearchTargetSub(acc, target);
}

bool soTargetSearchUnit::isLostTarget(soModuleAccesser* acc, u32 target) {
    if (!checkTargetExist(acc, target)) {
        return true;
    }
    if (unk14 > 0 && m_frameCounter.getCounter() != 0) {
        return false;
    }
    return !isSearchTargetSub(acc, target);
}

void soTargetSearchUnit::update() {
    if (unk14 > 0 && m_frameCounter.getCounter() >= unk14) {
        m_frameCounter.reset();
        m_frameCounter.start();
    }
}

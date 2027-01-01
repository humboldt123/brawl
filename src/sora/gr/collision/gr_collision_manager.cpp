#define GR_COLL_PSMINMAX_IN_PLACE // BYTES: psMin and psMax select in the difference register (mt_ps_minmax.h)
#include <gr/collision/gr_collision_line.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_vector.h>
#include <mt/mt_common.h>
#include <nw4r/ut/ut_algorithm.h>
#include <OS/OSTime.h>
#include <gm/gm_global.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/collision/gr_collision_manager.h>
#include <gr/collision/gr_collision_status.h>
#include <nw4r/ut/ut_LinkList.h>
#include <types.h>
#include <mt/mt_ps_minmax.h>

extern "C" void setDisableForce__11grCollisionFv(grCollision* collision);
extern "C" void updateLineStatus__11grCollisionFv(grCollision* collision);

// HYPOTHESIS: g_grCollisionList links grCollision through m_next (0x30); g_grCollStatusList at 0x8049E594.
typedef nw4r::ut::LinkList<grCollision, 0x30> grCollisionNodeList;
typedef nw4r::ut::LinkList<grCollStatus, 0> grCollStatusNodeList;
extern grCollStatusNodeList lbl_8049E594;
extern grCollisionManager* lbl_805A0360;
extern bool lbl_805A0358;

grCollisionManager::grCollisionManager() :
    gfTask("GroundCollision", Category_GrCollision, 4, 13, true), unk41(0), m_nextIndex(0), unk44(0) {
    m_indexBits.initilize(0x100);
    lbl_805A0360 = this;
    for (int i = 0; i < 256; i++) {
        m_collisions[i] = NULL;
    }
    for (int i = 0; i < 8; i++) {
        m_cliffHangInfos[i].m_status = NULL;
        m_cliffHangInfos[i].m_lineId.m_value = 0xFFFF;
        m_cliffHangInfos[i].m_team = 0;
    }
    unk4F0 = 0;
    unk4F4 = 0;
}

grCollisionManager::~grCollisionManager() {
    lbl_805A0360 = NULL;
}

void grCollisionManager::collisionUpdate(bool dynamic) {
    grCollisionNodeList& list = (grCollisionNodeList&)g_grCollisionList;
    clAABBox2D range;
    if (m_flags.m_useClipRange) {
        // MATCH-ONLY: the bottom and top edges are read first, as the original loads them.
        float down = m_clipRange.m_down;
        range.m_unk1 = m_clipRange.m_left;
        range.m_unk2 = down;
        float up = m_clipRange.m_up;
        range.m_unk3 = m_clipRange.m_right;
        range.m_unk4 = up;
    }
    for (grCollisionNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); it++) {
        grCollision* collision = &*it;
        if (collision->m_isEnabled && dynamic == collision->m_isDynamic) {
            collision->update();
            if (m_flags.m_useClipRange) {
                collision->updateClippingRange(&range);
            }
            updateLineStatus__11grCollisionFv(collision);
        }
    }
    for (grCollisionNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); it++) {
        grCollision* collision = &*it;
        u8 flags = collision->_spacer[0];
        if (((flags >> 6) & 1) && dynamic == collision->m_isDynamic && ((flags >> 5) & 1)) {
            grCollisionNodeList::Iterator jt = it;
            for (jt++; jt != list.GetEndIter(); jt++) {
                grCollision* target = &*jt;
                if (target->m_isEnabled && dynamic == collision->m_isDynamic && (((u8)collision->_spacer[0] >> 6) & 1) &&
                    (((u8)target->_spacer[0] >> 5) & 1))
                {
                    collision->updateLinkVirtual1(target);
                }
            }
        }
    }
}

// MATCH-ONLY: getCollisionJoint only wraps grCollision::getJoint; the registers of calcFloorRange need its value one
// inline level below it. HYPOTHESIS: the name of the distance helper.
static inline grCollisionJoint* getCollisionJoint(grCollision* collision, u32 index) {
    grCollisionJoint* joint = collision->getJoint(index);
    return joint;
}

// The distance between two points.
static inline float getDistance(const Vec2f& a, const Vec2f& b) {
    return (a - b).length();
}

// Fits m_floorRange around the floor lines of the enabled static collisions (the lines that are longer than a minimum).
void grCollisionManager::calcFloorRange() {
    float minY = 0.0f;
    float maxY = 0.0f;
    float minX = 0.0f;
    float maxX = 0.0f;
    bool first = true;
    grCollisionNodeList& list = (grCollisionNodeList&)g_grCollisionList;
    for (grCollisionNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); it++) {
        grCollision* collision = &*it;
        if (collision->m_isEnabled && collision->m_isDynamic != 1 && collision->m_isEnabledLatch) {
            u32 jointLen = collision->m_jointLen;
            for (u32 i = 0; i < jointLen; i++) {
                grCollisionJoint* joint = getCollisionJoint(collision, i);
                if (joint->m_0x54_6) {
                    u32 lineLen = joint->m_lineLen;
                    for (u32 j = 0; j < lineLen; j++) {
                        grCollisionLine* line = joint->getLine(j);
                        if (line->m_isUnder) {
                            clSegment2D segment;
                            collision->getSegment(&segment, line);
                            float length = getDistance(segment.m_p1Pos, segment.m_p0Pos);
                            if (length > 0.01f) {
                                float lineMinY = psMin(segment.m_p0Pos.m_y, segment.m_p1Pos.m_y);
                                float lineMaxY = psMax(segment.m_p0Pos.m_y, segment.m_p1Pos.m_y);
                                float lineMinX = psMin(segment.m_p0Pos.m_x, segment.m_p1Pos.m_x);
                                float lineMaxX = psMax(segment.m_p0Pos.m_x, segment.m_p1Pos.m_x);
                                if (first) {
                                    minY = lineMinY;
                                    first = false;
                                    minX = lineMinX;
                                    maxY = lineMaxY;
                                    maxX = lineMaxX;
                                } else {
                                    float newMinY = psMin(minY, lineMinY);
                                    float newMinX = psMin(minX, lineMinX);
                                    float newMaxY = psMax(maxY, lineMaxY);
                                    float newMaxX = psMax(maxX, lineMaxX);
                                    minY = newMinY;
                                    minX = newMinX;
                                    maxY = newMaxY;
                                    maxX = newMaxX;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_floorRange.m_left = minX;
    m_floorRange.m_right = maxX;
    m_floorRange.m_down = minY;
    m_floorRange.m_up = maxY;
}

void grCollisionManager::processUpdate() {
    m_flags.m_isActive = true;
    m_flags.m_isGameFrame = false;
    if (g_GameGlobal->isPrevJustGameFrame()) {
        m_flags.m_isGameFrame = true;
    }
    if (m_flags.m_isActive) {
        lbl_805A0358 = isUnkB5();
        OSGetTime();
        collisionUpdate(false);
        calcFloorRange();
        OSGetTime();
    }
}

void grCollisionManager::processPreMapCorrection() {
    if (m_flags.m_isActive && unk41 == 0) {
        for (grCollStatusNodeList::Iterator it = lbl_8049E594.GetBeginIter(); it != lbl_8049E594.GetEndIter(); it++) {
            grCollStatus* status = &*it;
            if (status->m_enabled && status->m_unk124 == 0) {
                status->test();
                grCollision* collision = status->m_unk104;
                if (collision != NULL) {
                    collision->update();
                    updateLineStatus__11grCollisionFv(collision);
                }
            }
        }
    }
}

void grCollisionManager::processMapCorrection() {
    if (m_flags.m_isActive && unk41 == 0) {
        collisionUpdate(true);
        for (grCollStatusNodeList::Iterator it = lbl_8049E594.GetBeginIter(); it != lbl_8049E594.GetEndIter(); it++) {
            grCollStatus* status = &*it;
            if (status->m_enabled && status->m_unk124 == 1) {
                status->test();
            }
        }
    }
}

void grCollisionManager::processFixPosition() {
    if (m_flags.m_isGameFrame && unk41 == 0) {
        grCollisionNodeList& list = (grCollisionNodeList&)g_grCollisionList;
        for (grCollisionNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); it++) {
            if (it->m_disablePending) {
                setDisableForce__11grCollisionFv(&*it);
                it->m_disablePending = false;
            }
        }
    }
}

void grCollisionManager::processDebug() { }

void grCollisionManager::renderDebug() { }

void grCollisionManager::regist(grCollision* collision) {
    u8 next = m_nextIndex;
    u16 index = next;
    u32 mask = 1 << (index & 31);
    if (!(m_indexBits.m_bits[(int)index >> 5] & mask)) {
        m_indexBits.m_bits[next >> 5] |= mask;
        m_nextIndex++;
    } else {
        index = m_indexBits.getUnsetBit();
        m_indexBits.m_bits[index >> 5] |= 1 << (index & 31);
        m_nextIndex = index + 1;
    }
    collision->m_index = (u8)index;
    m_collisions[index] = collision;
}

void grCollisionManager::release(grCollision* collision) {
    u16 index = collision->m_index;
    m_collisions[index] = NULL;
    m_indexBits.m_bits[(int)index >> 5] &= ~(1 << (index & 31));
    collision->m_index = 0xFFFF;
}

grCollision* grCollisionManager::getCollision(int index) {
    return m_collisions[index];
}

bool grCollisionManager::checkCliffOverlap(grCollStatus* status, const u32& lineId) {
    CliffHangInfo* info = m_cliffHangInfos;
    u8 team = status->m_cliffTeam;
    bool result = false;
    for (int i = 0; i < 8; i++, info++) {
        if (info->m_status != NULL) {
            if (info->m_lineId == LineId(lineId)) {
                if (info->m_team == team) {
                    result = false;
                } else {
                    result = true;
                }
                break;
            }
        }
    }
    return result;
}

void grCollisionManager::addCliffHangInfo(grCollStatus* status, const u32& lineId) {
    CliffHangInfo* info = m_cliffHangInfos;
    u8 team = status->m_cliffTeam;
    for (int i = 0; i < 8; i++, info++) {
        if (info->m_status == NULL) {
            info->m_status = status;
            info->m_lineId = lineId;
            info->m_team = team;
            return;
        }
    }
}

void grCollisionManager::removeCliffHangInfo(grCollStatus* status) {
    for (int i = 0; i < 8; i++) {
        CliffHangInfo* info = &m_cliffHangInfos[i];
        if (info->m_status == status) {
            info->m_status = NULL;
            info->m_lineId.m_value = 0xFFFF;
            info->m_team = 0;
            return;
        }
    }
}

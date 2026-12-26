#include <types.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task_scheduler.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_manager.h>
#include <gr/collision/gr_collision_status.h>
#include <gr/collision/gr_collision_test_types.h>
#include <gr/ground.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_arithmetic.h>

// HYPOTHESIS: each vertex owns a 16-byte pair, current position first and previous position second
struct grCollVtxPair {
    Vec2f pos;
    Vec2f prev;
};

// HYPOTHESIS: the line id handed around as one word is the collision index followed by the line index
struct grCollLineIdParts {
    u16 m_collisionIndex;
    u16 m_lineIndex;
};

// HYPOTHESIS: raw view of one line record of the collision data (grCollData::LineData hides these words in its padding)
struct grCollLineDataRaw {
    u16 m_point0Index;
    u16 m_point1Index;
    short m_unk4;
    short m_unk6;
    char _8[4];
    u16 m_unkC; // becomes grCollisionLine::m_unkE (the attribute bits)
    u16 m_unkE; // becomes the halfword at +0x10 (the flag bits and the material)
};

// Unnamed helpers of grCollisionJoint and grCollStatus that this unit calls (owned by their units).
extern "C" {
void fn_80112EBC(grCollisionJoint* joint, grCollision* collision, grCollData::JointData* jointData); // grCollisionJoint::grCollisionJoint
void clearVLink__16grCollisionJointFv(grCollisionJoint* joint); // grCollisionJoint::clearVLink
void fn_801361F0(grCollStatus* status, grCollision* collision); // HYPOTHESIS: the status lets go of a collision that is being disabled
// nw4r::ut::detail::LinkListImpl::Erase(LinkListNode*) (private in the header)
void* Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(void*, void*);
}

// The lines of a collision are 18 bytes apart (grCollisionLine pads itself to 20).
static inline grCollisionLine* lineAt(grCollisionLine* lines, int index) {
    return (grCollisionLine*)((char*)lines + index * 18);
}

typedef nw4r::ut::LinkList<grCollStatus, 0> grCollStatusNodeList;
extern grCollStatusNodeList lbl_8049E594;
extern grCollisionManager* lbl_805A0360;

static inline bool hasTargetCategory(grCollisionLine* line) {
    bool result = false;
    if (line->m_isTargetFighter || line->m_isTargetItem || line->m_isTargetOther) {
        result = true;
    }
    return result;
}

grCollisionJoint* grCollision::createJoint(u16 count, grCollData::JointData* jointDatas) {
    grCollisionJoint* joints = (grCollisionJoint*)gfHeapManager::alloc(Heaps::StageInstance, count * sizeof(grCollisionJoint));
    grCollisionJoint* joint = joints;
    for (u32 i = 0; i < count; i++) {
        if (joint != NULL) {
            fn_80112EBC(joint, this, jointDatas);
        }
        joint++;
        jointDatas++;
    }
    return joints;
}

grCollisionLine* grCollision::createLine(u16 count, grCollData::LineData* lineDatas, bool unk) {
    grCollisionLine* lines = (grCollisionLine*)gfHeapManager::alloc(Heaps::StageInstance, count * 18);
    grCollisionLine* line = lines;
    grCollLineDataRaw* data = (grCollLineDataRaw*)lineDatas;
    for (u32 i = 0; i < count; i++) {
        if (line != NULL) {
            // MATCH-ONLY: the vertex indices are copied as unsigned halfwords
            *(u16*)&line->m_point0Index = data->m_point0Index;
            *(u16*)&line->m_point1Index = data->m_point1Index;
            line->m_unk4 = data->m_unk4;
            line->m_unk6 = data->m_unk6;
            line->m_unk8 = 0;
            line->m_unk9 = 0;
            line->m_unkA = -1;
            line->m_unkC = -1;
            line->m_unkE = data->m_unkC;
            *(u16*)((u8*)line + 0x10) = data->m_unkE;
            if (!unk) {
                line->m_isTargetFighter = true;
            }
            // lines that no category claims are fighter lines
            if (!hasTargetCategory(line)) {
                line->m_isTargetFighter = true;
            }
        }
        line = lineAt(line, 1);
        data++;
    }
    return lines;
}

grCollision::~grCollision() {
    m_isDestroying = true;
    setDisableForce();
    lbl_805A0360->release(this);
    Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(&g_grCollisionList, &m_next);
    gfHeapManager::free(m_vtxPositions);
    m_vtxPositions = NULL;
    gfHeapManager::free(m_lines);
    m_lines = NULL;
    gfHeapManager::free(m_joints);
    m_joints = NULL;
}

void grCollision::setEnable() {
    m_isEnabledLatch = true;
    m_isEnabled = m_isEnabledLatch;
    if (m_disablePending) {
        m_disablePending = false;
    }
}

void grCollision::setDisable() {
    if (m_isEnabled) {
        m_isEnabledLatch = false;
        bool inTaskPass = false;
        s32 phase = *(s32*)gfTaskScheduler::getInstance();
        if ((phase >> 24) == 1 && ((s32)((phase << 8) & 0xFF800000) >> 24) < 6) {
            inTaskPass = true;
        }
        if (inTaskPass) {
            m_disablePending = true;
        } else {
            setDisableForce();
        }
    }
}

void grCollision::setDisableForce() {
    bool wasEnabled = m_isEnabled;
    m_isEnabled = false;
    m_lineStatusDone = false;
    if (wasEnabled == true) {
        m_noUpdate = false;
        removeLink();
        // every collision status that still points at this collision lets go of it
        grCollStatusNodeList& list = lbl_8049E594;
        u32 size = list.GetSize();
        int index = 0;
        for (grCollStatusNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter();) {
            fn_801361F0(&*it, this);
            index++;
            u32 currentSize = list.GetSize();
            if (size > currentSize) {
                // the status removed itself from the list, so continue at the same position
                it = list.GetBeginIter();
                int target = index - 1;
                if (target < currentSize) {
                    index = 0;
                    for (int k = 0; k < target; k++) {
                        ++it;
                        index++;
                    }
                }
                size = currentSize;
            } else {
                it++;
            }
        }
    }
}

// HYPOTHESIS: inline accessors; setJointStatus and searchJoint reload these fields as calls through accessors would.
static inline bool isCollisionEnabled(const grCollision* collision) {
    return collision->m_isEnabled;
}

static inline grCollisionJoint* getJointAt(const grCollision* collision, u32 index) {
    return &collision->m_joints[index];
}

static inline bool isJointOn(const grCollisionJoint* joint) {
    return joint->m_0x54_6;
}

void grCollision::setJointStatus(bool enable, Ground* ground) {
    if (enable && !isCollisionEnabled(this)) {
        m_enablePending = true;
        m_disablePending = false;
    }
    for (u32 i = 0; i < m_jointLen; i++) {
        grCollisionJoint* joint = getJointAt(this, i);
        if (joint->m_0x56_7 != true && joint->m_ground == ground && enable != isJointOn(joint)) {
            if (enable) {
                joint->m_0x54_5 = true;
            } else {
                joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
            }
        }
    }
}

void grCollision::setJointAILowPriority(bool lowPriority) {
    for (u32 i = 0; i < m_jointLen; i++) {
        m_joints[i].m_0x55_3 = lowPriority;
    }
}

grCollisionJoint* grCollision::searchJoint(Ground* ground, u16 modelIndex, u16 nodeIndex) {
    for (u32 i = 0; i < m_jointLen; i++) {
        grCollisionJoint* joint = getJointAt(this, i);
        if (joint->m_ground == ground && joint->_0x4E == modelIndex && joint->m_nodeIndex == nodeIndex) {
            return joint;
        }
    }
    return NULL;
}

const char* grCollision::getJointNodeName(u32 nodeIndex) {
    if (m_collData == NULL) {
        return NULL;
    }
    return m_collData->getJointNodeName(nodeIndex);
}

void grCollision::update() {
    grCollisionJoint* joint;
    if (m_enablePending) {
        m_isEnabled = true;
        m_enablePending = false;
    }
    bool emptyBox = true;
    int activeCount = 0;
    m_isEnabledLatch = m_isEnabled;
    m_unk2D_5 = m_unk2C_3;
    if (m_isEnabled) {
        bool firstUpdate = !m_noUpdate;
        bool first = true;
        clAABBox2D* box = &m_aabBox;
        for (u32 i = 0; i < m_jointLen; i++) {
            joint = &m_joints[i];
            joint->updateStatus();
            if (joint->m_0x54_6) {
                joint->updatePos(firstUpdate);
                if (joint->m_0x55_6) {
                    clearVLink__16grCollisionJointFv(joint);
                }
                activeCount++;
                if (first) {
                    first = false;
                    __memcpy(box, &joint->m_aabBox, sizeof(clAABBox2D));
                } else {
                    clAABBox2D jointBox;
                    __memcpy(&jointBox, &joint->m_aabBox, sizeof(clAABBox2D));
                    box->logicalOR(jointBox, *box);
                }
            }
        }
        m_noUpdate = true;
        m_hasActiveJoint = activeCount != 0;
        if (activeCount != 0) {
            emptyBox = false;
        }
    }
    if (emptyBox) {
        // HYPOTHESIS: a collision without an active joint keeps a tiny box so that box tests stay valid
        Vec2f a(0.01f, 0.01f);
        Vec2f b(-0.01f, 0.01f);
        m_aabBox.m_unk1 = psMin(b.m_x, a.m_x);
        m_aabBox.m_unk2 = psMin(a.m_y, b.m_y);
        m_aabBox.m_unk3 = psMax(b.m_x, a.m_x);
        m_aabBox.m_unk4 = psMax(a.m_y, b.m_y);
    }
}

void grCollision::updateClippingRange(clAABBox2D* range) {
    if (m_aabBox.checkIntersect1(*range)) {
        grCollisionJoint* joint; u32 off; u32 i;
        for (i = 0, off = 0; i < m_jointLen; off += 0x60, i++) {
            joint = (grCollisionJoint*)((char*)m_joints + off);
            if (joint->m_0x54_6) {
                if (!range->checkIntersect1(joint->m_aabBox)) {
                    joint->m_0x55_7 = false;
                }
            }
        }
    } else {
        u32 off; u32 i; grCollisionJoint* joint;
        m_unk2D_5 = false;
        for (i = 0, off = 0; i < m_jointLen; i++, off += 0x60) {
            joint = (grCollisionJoint*)((char*)m_joints + off);
            joint->m_0x55_7 = false;
        }
    }
}

void grCollision::updateLineStatus() {
    if (m_isEnabled) {
        if (m_hasActiveJoint) {
            bool first = true;
            bool hasHangJoint = false;
            clAABBox2D box;
            for (u32 i = 0; i < m_jointLen; i++) {
                grCollisionJoint* joint = &m_joints[i];
                joint->m_0x55_1 = false;
                if (joint->m_0x54_6) {
                    u16 lineLen = joint->m_lineLen;
                    for (u32 j = 0; j < lineLen; j++) {
                        grCollisionLine* line = joint->getLine(j);
                        if (line->m_isRotating) {
                            setLineFlags(line);
                        }
                        if (line->m_isHangL | line->m_isHangR) {
                            joint->m_0x55_1 = true;
                        }
                    }
                    if (first) {
                        first = false;
                        __memcpy(&box, &joint->m_aabBox, sizeof(clAABBox2D));
                    } else {
                        clAABBox2D jointBox;
                        __memcpy(&jointBox, &joint->m_aabBox, sizeof(clAABBox2D));
                        box.logicalOR(jointBox, box);
                    }
                    if (joint->m_0x55_1) {
                        hasHangJoint = true;
                    }
                }
            }
            __memcpy(&m_aabBox, &box, sizeof(clAABBox2D));
            m_hasHangJoint = hasHangJoint;
            if (m_unk2C_3 == true) {
                updateLinkVirtual();
            }
            m_lineStatusDone = true;
        }
    }
}

void grCollision::updateLinkVirtual() {
    for (u32 i = 0; i < m_jointLen; i++) {
        grCollisionJoint* joint = &m_joints[i];
        if (joint->m_0x54_6 && joint->m_0x54_0) {
            clAABBox2D box;
            __memcpy(&box, &joint->m_aabBox, sizeof(clAABBox2D));
            for (u32 j = i + 1; j < m_jointLen; j++) {
                grCollisionJoint* other = &m_joints[j];
                if (other->m_0x54_6 && other->m_0x54_0 && box.checkIntersect1(other->m_aabBox)) {
                    updateLinkVirtual2(joint, other);
                }
            }
        }
    }
}

void grCollision::removeLink() {
    {
        u32 off; u32 i; grCollisionLine* line;
        for (i = 0, off = 0; i < m_lineLen; off += 18, i++) {
            line = (grCollisionLine*)((char*)m_lines + off);
            if (line->m_unkA != -1) { line->m_unkA = -1; line->m_unk8 = 0; }
            if (line->m_unkC != -1) { line->m_unkC = -1; line->m_unk9 = 0; }
        }
    }
    {
        u16 index = m_index; grCollisionLine* line; u32 i; u32 off;
    typedef nw4r::ut::LinkList<grCollision, 0x30> grCollisionNodeList;
    grCollisionNodeList& list = (grCollisionNodeList&)g_grCollisionList;
    for (grCollisionNodeList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); it++) {
        grCollision* other = &*it;
        for (i = 0, off = 0; i < other->m_lineLen; off += 18, i++) {
            line = (grCollisionLine*)((char*)other->m_lines + off);
            if (line->m_unk8 == index) { line->m_unkA = -1; line->m_unk8 = 0; }
            if (line->m_unk9 == index) { line->m_unkC = -1; line->m_unk9 = 0; }
        }
    }
    }
}

void grCollision::removeLinkTarget(grCollision* target) {
    u16 index = target->m_index;
    grCollisionLine* line;
    u32 i;
    u32 off;
    for (i = 0, off = 0; i < m_lineLen; off += 18, i++) {
        line = (grCollisionLine*)((char*)m_lines + off);
        if (line->m_unk8 == index) {
            line->m_unkA = -1;
            line->m_unk8 = 0;
        }
        if (line->m_unk9 == index) {
            line->m_unkC = -1;
            line->m_unk9 = 0;
        }
    }
}

void grCollision::updateLinkVirtual1(grCollision* target) {
    if (m_aabBox.checkIntersect1(target->m_aabBox)) {
        for (u32 i = 0; i < target->m_jointLen; i++) {
            grCollisionJoint* targetJoint = &target->m_joints[i];
            if (targetJoint->m_0x54_6 && targetJoint->m_0x54_0) {
                if (m_aabBox.checkIntersect1(targetJoint->m_aabBox)) {
                    for (u32 j = 0; j < m_jointLen; j++) {
                        grCollisionJoint* joint = &m_joints[j];
                        if (joint->m_0x54_6 && joint->m_0x54_0 && joint->m_aabBox.checkIntersect1(targetJoint->m_aabBox)) {
                            updateLinkVirtual2(joint, targetJoint);
                        }
                    }
                }
            }
        }
    }
}

int grCollision::updateLinkVirtual2(grCollisionJoint* jointA, grCollisionJoint* jointB) {
    Vec2f margin(1.0f, 1.0f);
    int linkCount = 0;
    short lineIdA = jointA->m_lineStart;
    u16 lenA = jointA->m_lineLen;
    short startB = jointB->m_lineStart;
    u16 lenB = jointB->m_lineLen;
    u32 collisionA = jointA->getCollisionId();
    u32 collisionB = jointB->getCollisionId();
    for (u16 i = 0; i < lenA; i++, lineIdA++) {
        grCollisionLine* lineA = jointA->getLine(i);
        grCollSegmentEx segmentExA;
        jointA->getSegment(i, &segmentExA);
        clSegment2D& segmentA = segmentExA.m_segment;
        // the box around segment A, grown by the link tolerance
        clAABBox2D boxA;
        boxA.m_unk1 = psMin(segmentA.m_p0Pos.m_x, segmentA.m_p1Pos.m_x) - margin.m_x;
        boxA.m_unk2 = psMin(segmentA.m_p0Pos.m_y, segmentA.m_p1Pos.m_y) - margin.m_y;
        boxA.m_unk3 = psMax(segmentA.m_p0Pos.m_x, segmentA.m_p1Pos.m_x) + margin.m_x;
        boxA.m_unk4 = psMax(segmentA.m_p0Pos.m_y, segmentA.m_p1Pos.m_y) + margin.m_y;
        if (boxA.checkIntersect1(jointB->m_aabBox)) {
            // bit 0: the p0 end of the line has no virtual link yet, bit 1: the p1 end has none
            u32 freeA = (lineA->m_unkA == -1) | ((lineA->m_unkC == -1) << 1);
            u16 attrA = lineA->m_unkE & 0x7F;
            short lineIdB = startB;
            for (u16 j = 0; j < lenB; j++, lineIdB++) {
                grCollisionLine* lineB = jointB->getLine(j);
                u16 shared = attrA & lineB->m_unkE;
                u32 freeB = ((lineB->m_unkA == -1) << 1) | (lineB->m_unkC == -1);
                if (shared & 0x70) {
                    u32 sameDir = (shared & 0xF) != 0 ? 3 : 0;
                    u32 maskA = sameDir | freeA;
                    u32 mask = maskA | freeB;
                    if (mask != 0) {
                        u32 maskB = freeB | sameDir;
                        grCollSegmentEx segmentExB;
                        jointB->getSegment(j, &segmentExB);
                        clSegment2D& segmentB = segmentExB.m_segment;
                        if (boxA.checkIntersect(segmentB)) {
                            if (mask & 1) {
                                Vec2f diff;
                                diff.m_x = segmentA.m_p0Pos.m_x - segmentB.m_p1Pos.m_x;
                                diff.m_y = segmentA.m_p0Pos.m_y - segmentB.m_p1Pos.m_y;
                                if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < 1.0f) {
                                    if (maskA & 1) {
                                        lineA->m_unk8 = collisionB;
                                        lineA->m_unkA = lineIdB;
                                    }
                                    if (maskB & 1) {
                                        lineB->m_unk9 = collisionA;
                                        lineB->m_unkC = lineIdA;
                                    }
                                    linkCount++;
                                }
                            }
                            if (mask & 2) {
                                Vec2f diff;
                                diff.m_x = segmentA.m_p1Pos.m_x - segmentB.m_p0Pos.m_x;
                                diff.m_y = segmentA.m_p1Pos.m_y - segmentB.m_p0Pos.m_y;
                                if (diff.m_x * diff.m_x + diff.m_y * diff.m_y < 1.0f) {
                                    if (maskA & 2) {
                                        lineA->m_unk9 = collisionB;
                                        lineA->m_unkC = lineIdB;
                                    }
                                    if (maskB & 2) {
                                        lineB->m_unk8 = collisionA;
                                        lineB->m_unkA = lineIdA;
                                    }
                                    linkCount++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (linkCount != 0) {
        jointA->m_0x55_0 = true;
        jointB->m_0x55_0 = true;
    }
    return linkCount;
}

void grCollision::setVLinkClearStatus(bool status) {
    for (u32 i = 0; i < m_jointLen; i++) {
        m_joints[i].m_0x55_6 = status;
    }
}

void grCollision::setVLinkUpdateStatus(bool status) {
    for (u32 i = 0; i < m_jointLen; i++) {
        m_joints[i].m_0x54_0 = status;
    }
}

void grCollision::setLineFlags(grCollisionLine* line) {
    grCollSegmentEx segment;
    getSegment(&segment, line, 0);
    // MATCH-ONLY: the direction flags are the low nibble of the byte at +0xF; they are rebuilt from the way the line points
    u8* flagsByte = (u8*)line + 0xF;
    u8 flags = *flagsByte & 0xF0;
    float dx = segment.m_segment.m_p1Pos.m_x - segment.m_segment.m_p0Pos.m_x;
    float dy = segment.m_segment.m_p1Pos.m_y - segment.m_segment.m_p0Pos.m_y;
    *flagsByte = flags;
    if ((float)__fabs(dy) < 0.00001f) {
        if ((float)__fabs(dx) < 0.00001f) {
            // a line without length
            *((u8*)line + 0xE) |= 0x80;
        } else if (dx > 0.0f) {
            *flagsByte = flags | 0x1; // m_isUnder
        } else {
            *flagsByte = flags | 0x2; // m_isUpper
        }
    } else if ((float)__fabs(dx) < 0.00001f) {
        if (dy > 0.0f) {
            *flagsByte = flags | 0x8; // m_isRight
        } else {
            *flagsByte = flags | 0x4; // m_isLeft
        }
    } else if ((float)__fabs(dx / dy) > 1.0f) {
        if (dx > 0.0f) {
            *flagsByte = flags | 0x1;
        } else {
            *flagsByte = flags | 0x2;
        }
    } else {
        if (dy > 0.0f) {
            *flagsByte = flags | 0x8;
        } else {
            *flagsByte = flags | 0x4;
        }
    }
}

grCollisionJoint* grCollision::getJoint(u32 nodeIndex) {
    return &m_joints[nodeIndex];
}

void grCollision::getSegment(grCollSegmentEx* outSegment, grCollisionLine* line, int unk) {
    grCollVtxPair* pairs = (grCollVtxPair*)m_vtxPositions;
    // NONMATCHING: the stack frame setup is scheduled one instruction later in the original
    Vec2f p0;
    p0 = pairs[(u16)line->m_point0Index].pos;
    Vec2f p1;
    p1 = pairs[(u16)line->m_point1Index].pos;
    outSegment->m_segment.m_p0Pos = p0;
    outSegment->m_segment.m_p1Pos = p1;
    outSegment->m_unk10 = unk;
}

void grCollision::getSegment(clSegment2D* outSegment, grCollisionLine* line) {
    // HYPOTHESIS: vertex positions are 16 bytes apart, so indices are doubled over Vec2f
    u16 index0 = line->m_point0Index;
    Vec2f* p0 = &m_vtxPositions[index0 * 2];
    u16 index1 = line->m_point1Index;
    Vec2f* p1 = &m_vtxPositions[index1 * 2];
    outSegment->m_p0Pos.m_x = p0->m_x;
    outSegment->m_p0Pos.m_y = p0->m_y;
    outSegment->m_p1Pos.m_x = p1->m_x;
    outSegment->m_p1Pos.m_y = p1->m_y;
}

void grCollision::getPreSegment(clSegment2D* outSegment, grCollisionLine* line) {
    grCollVtxPair* pairs = (grCollVtxPair*)m_vtxPositions;
    grCollVtxPair* pair0 = &pairs[(u16)line->m_point0Index];
    grCollVtxPair* pair1 = &pairs[(u16)line->m_point1Index];
    outSegment->m_p0Pos.m_x = pair0->prev.m_x;
    outSegment->m_p0Pos.m_y = pair0->prev.m_y;
    outSegment->m_p1Pos.m_x = pair1->prev.m_x;
    outSegment->m_p1Pos.m_y = pair1->prev.m_y;
}

void grCollision::getSegmentTrace(clSegment2D* outSegment, clSegment2D* outTrace, grCollisionLine* line) {
    u16 index0 = line->m_point0Index;
    Vec2f* p0 = &m_vtxPositions[index0 * 2];
    u16 index1 = line->m_point1Index;
    Vec2f* p1 = &m_vtxPositions[index1 * 2];
    outSegment->m_p0Pos.m_x = p0[0].m_x;
    outSegment->m_p0Pos.m_y = p0[0].m_y;
    outSegment->m_p1Pos.m_x = p1[0].m_x;
    outSegment->m_p1Pos.m_y = p1[0].m_y;
    outTrace->m_p0Pos.m_x = p0[1].m_x;
    outTrace->m_p0Pos.m_y = p0[1].m_y;
    outTrace->m_p1Pos.m_x = p1[1].m_x;
    outTrace->m_p1Pos.m_y = p1[1].m_y;
}

void grCollision::getSegmentTrace1(grCollSegmentEx* outSegment, clSegment2D* outTrace, grCollisionLine* line, int unk) {
    u16 index0 = line->m_point0Index;
    Vec2f* p0 = &m_vtxPositions[index0 * 2];
    u16 index1 = line->m_point1Index;
    Vec2f* p1 = &m_vtxPositions[index1 * 2];
    outSegment->m_segment.m_p0Pos.m_x = p0[0].m_x;
    outSegment->m_segment.m_p0Pos.m_y = p0[0].m_y;
    outSegment->m_segment.m_p1Pos.m_x = p1[0].m_x;
    outSegment->m_segment.m_p1Pos.m_y = p1[0].m_y;
    outTrace->m_p0Pos.m_x = p0[1].m_x;
    outTrace->m_p0Pos.m_y = p0[1].m_y;
    outTrace->m_p1Pos.m_x = p1[1].m_x;
    outTrace->m_p1Pos.m_y = p1[1].m_y;
    outSegment->m_unk10 = unk;
}

void grCollision::getPreSegment1(grCollSegmentEx* outSegment, grCollisionLine* line, int unk) {
    grCollVtxPair* pairs = (grCollVtxPair*)m_vtxPositions;
    // NONMATCHING: the stack frame setup is scheduled one instruction later in the original
    Vec2f p0;
    p0 = pairs[(u16)line->m_point0Index].prev;
    Vec2f p1;
    p1 = pairs[(u16)line->m_point1Index].prev;
    outSegment->m_segment.m_p0Pos = p0;
    outSegment->m_segment.m_p1Pos = p1;
    outSegment->m_unk10 = unk;
}

grCollisionLine* grCollision::getLine(u16 index) {
    return lineAt(m_lines, index);
}

grCollisionLine* grCollision::getLine1(u16 index) {
    return lineAt(m_lines, index);
}

grCollisionLine* grCollision::getRightLine(grCollisionLine* line) {
    short index = line->m_unk6;
    grCollisionLine* result = NULL;
    if (index >= 0) {
        result = lineAt(m_lines, index);
    }
    return result;
}

grCollisionLine* grCollision::getLeftLine(grCollisionLine* line) {
    short index = line->m_unk4;
    grCollisionLine* result = NULL;
    if (index >= 0) {
        result = lineAt(m_lines, index);
    }
    return result;
}

grCollData::VtxData* grCollision::getSrcVtx(grCollisionJoint* joint, int index) {
    return &m_vtxDatas[joint->m_vtxStart] + index;
}

Vec2f* grCollision::getDstVtx(grCollisionJoint* joint, int index) {
    return &m_vtxPositions[joint->m_vtxStart * 2] + index * 2;
}

grCollisionJoint* grCollision::getJointByLineId(u32 lineIndex) {
grCollisionJoint* joint; u32 off; u32 start; u32 i; bool inside; grCollisionJoint* found = NULL;
    for (i = 0, off = 0; i < m_jointLen; off += 0x60, i++) {
        joint = (grCollisionJoint*)((char*)m_joints + off);
        start = joint->m_lineStart;
        inside = false;
        if (start <= lineIndex && lineIndex < start + joint->m_lineLen) {
            inside = true;
        }
        if (inside) {
            found = joint;
            break;
        }
    }
    return found;
}

int grCollision::getLineIndex(grCollisionLine* line) {
    return (u32)((char*)line - (char*)m_lines) / 18;
}

u32 grCollision::getLineId(grCollisionLine* line) {
    union {
        u32 m_whole;
        grCollLineIdParts m_parts;
    } id;
    id.m_whole = 0xFFFF;
    id.m_parts.m_collisionIndex = m_index;
    id.m_parts.m_lineIndex = getLineIndex(line);
    return id.m_whole;
}

bool grCollision::getLineWork(u32* lineId, grCollisionLineWork* out) {
    bool found = false;
    grCollLineIdParts* id = (grCollLineIdParts*)lineId;
    int collisionIndex = id->m_collisionIndex;
    grCollision* collision = lbl_805A0360->getCollision(collisionIndex);
    if (collision != NULL && id->m_lineIndex < collision->m_lineLen) {
        grCollisionLine* line = collision->getLine(id->m_lineIndex);
        if (line != NULL) {
            grCollisionJoint* joint = collision->getJointByLineId((short)id->m_lineIndex);
            if (joint != NULL) {
                grCollisionLineWork work(line, joint, collision);
                *out = work;
                found = true;
            }
        }
    }
    if (!found) {
        out->m_collisionLine = NULL;
        out->m_collisionJoint = NULL;
        out->m_collision = NULL;
        out->m_unkC = 0;
    }
    return found;
}

void grCollision::calcLineVector(const u32& lineId, const Vec2f& pos, Vec2f* out) {
    grCollisionLineWork work;
    Vec2f tmp;
    u32 lineIdCopy = lineId;
    if (getLineWork(&lineIdCopy, &work)) {
        calcLineVector(&work, pos, &tmp, out);
        return;
    }
    out->m_x = 0.0f;
    out->m_y = 0.0f;
}

Ground* grCollision::getReferenceGround(grCollisionLineWork* work) {
    return work->m_collisionJoint->m_ground;
}

// HYPOTHESIS: the segment reads inlined here index the vertices unsigned (lhz).
struct grCollLineIndices {
    u16 m_point0Index;
    u16 m_point1Index;
};

static inline void grCollisionGetSegmentU(grCollision* coll, grCollSegmentEx* outSegment, grCollisionLine* line, int unk) {
    grCollVtxPair* pairs = (grCollVtxPair*)coll->m_vtxPositions;
    Vec2f p0;
    p0 = pairs[((grCollLineIndices*)line)->m_point0Index].pos;
    Vec2f p1;
    p1 = pairs[((grCollLineIndices*)line)->m_point1Index].pos;
    outSegment->m_segment.m_p0Pos = p0;
    outSegment->m_segment.m_p1Pos = p1;
    outSegment->m_unk10 = unk;
}

static inline void grCollisionGetPreSegmentU(grCollision* coll, grCollSegmentEx* outSegment, grCollisionLine* line, int unk) {
    grCollVtxPair* pairs = (grCollVtxPair*)coll->m_vtxPositions;
    Vec2f p0;
    p0 = pairs[((grCollLineIndices*)line)->m_point0Index].prev;
    Vec2f p1;
    p1 = pairs[((grCollLineIndices*)line)->m_point1Index].prev;
    outSegment->m_segment.m_p0Pos = p0;
    outSegment->m_segment.m_p1Pos = p1;
    outSegment->m_unk10 = unk;
}

void grCollision::calcLineVector(grCollisionLineWork* work, const Vec2f& pos, Vec2f* outPos, Vec2f* outVec) {
    if (work->m_collisionJoint->m_0x54_4) {
        grCollSegmentEx prev;
        grCollSegmentEx cur;
        grCollisionGetPreSegmentU(work->m_collision, &prev, work->m_collisionLine, 0);
        grCollisionGetSegmentU(work->m_collision, &cur, work->m_collisionLine, 0);
        Vec2f toPos = pos - prev.m_segment.m_p0Pos;
        Vec2f edge = prev.m_segment.m_p1Pos - prev.m_segment.m_p0Pos;
        float lengthSq = edge.m_x * edge.m_x + edge.m_y * edge.m_y;
        if (lengthSq > 0.0001f) {
            // how far along the line the point is, limited to the line itself
            float t = (edge.m_y * toPos.m_y + edge.m_x * toPos.m_x) / lengthSq;
            // HYPOTHESIS: clamped with two float selects
            float lo = 0.0f;
            float hi = 1.0f;
            t = nw4r::math::FSelect(t - lo, t, lo);
            t = nw4r::math::FSelect(t - hi, hi, t);
            // the movement of the line at that point since the previous frame
            *outVec = (cur.m_segment.m_p0Pos - prev.m_segment.m_p0Pos) * (1.0f - t) + (cur.m_segment.m_p1Pos - prev.m_segment.m_p1Pos) * t;
        } else {
            *outVec = ((cur.m_segment.m_p0Pos - prev.m_segment.m_p0Pos) + (cur.m_segment.m_p1Pos - prev.m_segment.m_p1Pos)) * 0.5f;
        }
        *outPos = pos + *outVec;
    } else {
        *outPos = pos;
        outVec->m_y = 0.0f;
        outVec->m_x = 0.0f;
    }
}

void grCollision::initWorkVtxPos(u16 index, Vec2f* pos) {
    float y; // MATCH-ONLY: y declared first and *pos read once, to reproduce the original load order.
    float x;
    x = pos->m_x;
    y = pos->m_y;
    grCollVtxPair* pair = &((grCollVtxPair*)m_vtxPositions)[index];
    pair->prev.m_x = x;
    pair->prev.m_y = y;
    pair = &((grCollVtxPair*)m_vtxPositions)[index];
    pair->pos.m_x = x;
    pair->pos.m_y = y;
}

void grCollision::setWorkVtxPos(u16 index, Vec2f* pos) {
    grCollVtxPair* pair = &((grCollVtxPair*)m_vtxPositions)[index];
    float y;
    float x = pos->m_x;
    y = pos->m_y;
    pair->pos.m_x = x;
    pair->pos.m_y = y;
}

void grCollision::copyVtxToPrev() {
    for (u16 i = 0; i < (u16)m_vtxLen; i++) {
        grCollVtxPair* pair = &((grCollVtxPair*)m_vtxPositions)[i];
        pair->prev.m_x = pair->pos.m_x;
        pair->prev.m_y = pair->pos.m_y;
    }
}

grCollisionList g_grCollisionList;

// TODO: clean up, give variables real names
namespace jj_80111C70 {
union C {
    u32 w;
    u16 h[2];
};

// TODO: clean up, give variables real names
extern "C" C fn_80111C70(const s32* arg0, s32 arg1) {
    C c;
    c.w = 0xFFFFu;
    c.h[0] = *(const u16*)arg0;
    c.h[1] = (u16)(((u32)arg1 - (u32)arg0[5]) / 18u);
    return c;
}
}

namespace jj_80110C78 {
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_80110C78(void* arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 count = *(u16*)((u8*)arg0 + 6);
    void* entry;
    s32 offset = 0;
    for (u32 i = 0; i < count; i++) {
        void* base = *(void**)((u8*)arg0 + 0x18);
        entry = (void*)((u8*)base + offset);
        if (*(u32*)((u8*)entry + 0x58) == arg1 &&
            *(u16*)((u8*)entry + 0x4E) == arg2 &&
            *(u16*)((u8*)entry + 0x50) == arg3) {
            return (void*)entry;
        }
        offset += 0x60;
    }
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_8011112C {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern float lbl_805A2910;

struct Vec2 {
    float x, y;

    Vec2() {
        x = lbl_805A2910;
        y = lbl_805A2910;
    }
};

struct Box {
    u32 a, b, c, d;
};

struct Item {
    u8 pad0[0x10];
    Box box;
    u8 pad20[0x34];
    u8 flags;
    u8 pad55[0xB];
};

struct Object {
    u8 pad0[6];
    u16 count;
    u8 pad8[0x10];
    Item* items;
};

extern "C" int checkIntersect1__10clAABBox2DCFRC10clAABBox2D(Box*, Box*);

// TODO: clean up, give variables real names
inline void run(Object* arg) {
    u32 i;
    int offset;
    Object* self;
    u32 j;
    int innerOffset;
    Item* b;
    Item* a;
    Vec2 unused;

    self = arg;
    i = 0;
    offset = 0;

    for (; i < self->count; offset += 0x60, ++i) {
        a = (Item*)((u8*)self->items + offset);
        if (((a->flags >> 6) & 1) && (a->flags & 1)) {
            Box box = a->box;
            j = i + 1;
            innerOffset = j * 0x60;

            for (; j < self->count; innerOffset += 0x60, ++j) {
                b = (Item*)((u8*)self->items + innerOffset);
                if (((b->flags >> 6) & 1) && (b->flags & 1) &&
                    checkIntersect1__10clAABBox2DCFRC10clAABBox2D(&box, &b->box)) {
                    ((grCollision*)self)->updateLinkVirtual2((grCollisionJoint*)a, (grCollisionJoint*)b);
                }
            }
        }
    }
}

// TODO: clean up, give variables real names
extern "C" void fn_8011112C(Object* self) {
    run(self);
}
}

namespace jj_8011135C {
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Box {
    u32 a, b, c, d;
};

struct Item {
    u8 pad0[0x10];
    Box box;
    u8 pad20[0x34];
    u8 flags;
    u8 pad55[0xB];
};

struct Object {
    u8 pad0[6];
    u16 count;
    u8 pad8[0x10];
    Item* items;
    Box box;
};

extern "C" int checkIntersect1__10clAABBox2DCFRC10clAABBox2D(Box*, Box*);

// TODO: clean up, give variables real names
extern "C" void fn_8011135C(void* arg0, void* arg1) {
    Object* self = (Object*)arg0;
    Object* other = (Object*)arg1;
    u32 j;
    Box* boxB;
    Item* b;
    Item* a;
    int innerOffset;

    if (checkIntersect1__10clAABBox2DCFRC10clAABBox2D(&self->box, &other->box)) {
        int offset;
        u16 count;
        u32 i;
        count = other->count;
        i = 0;
        offset = 0;
        while (i < count) {
            b = (Item*)((u8*)other->items + offset);
            if (((b->flags >> 6) & 1) && (b->flags & 1) &&
                checkIntersect1__10clAABBox2DCFRC10clAABBox2D(&self->box, &b->box)) {
                boxB = &b->box;
                j = 0;
                innerOffset = 0;
                while (j < self->count) {
                    a = (Item*)((u8*)self->items + innerOffset);
                    if (((a->flags >> 6) & 1) && (a->flags & 1) &&
                        checkIntersect1__10clAABBox2DCFRC10clAABBox2D(&a->box, boxB)) {
                        ((grCollision*)self)->updateLinkVirtual2((grCollisionJoint*)a, (grCollisionJoint*)b);
                    }
                    innerOffset += 0x60;
                    j++;
                }
            }
            offset += 0x60;
            i++;
        }
    }
}
}


#pragma once

// Local shadow of BrawlHeaders/gr/collision/gr_collision_status.h: declares more of the grCollStatus members.

#include <StaticAssert.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_shape_circle.h>
#include <gr/collision/gr_collision_shape_rhombus.h>
#include <types.h>

class grCollStatusEventReceiver;

// GR_COLL_STATUS_NATIVE_LAYOUT is an opt-in of the unit that owns the class: the constructor builds the line works as
// separate arrays and the shapes in place, and test() reads some fields signed or as vectors.
class grCollStatus {
public:

    enum TracerType {

    };

    enum Setting {
        Setting_None = 0x0,
        Setting_Ground = 0x1,
        Setting_Air = 0x2,
        Setting_Cliff = 0x3,
    };

    enum TouchId {
        Touch_Up = 0x0,
        Touch_Left = 0x1,
        Touch_Right = 0x2,
        Touch_Down = 0x3,
        Touch_Up_Left = 0x4,
        Touch_Up_Right = 0x5,
        Touch_Down_Left = 0x6,
        Touch_Down_Right = 0x7,
    };
    typedef u8 TouchMask;
    static const TouchMask TOUCH_MASK_NONE = 0x0;
    static const TouchMask TOUCH_MASK_UP = 1 << Touch_Up;
    static const TouchMask TOUCH_MASK_LEFT = 1 << Touch_Left;
    static const TouchMask TOUCH_MASK_RIGHT = 1 << Touch_Right;
    static const TouchMask TOUCH_MASK_DOWN = 1 << Touch_Down;
    static const TouchMask TOUCH_MASK_UP_LEFT = 1 << Touch_Up_Left;
    static const TouchMask TOUCH_MASK_UP_RIGHT = 1 << Touch_Up_Right;
    static const TouchMask TOUCH_MASK_DOWN_LEFT = 1 << Touch_Down_Left;
    static const TouchMask TOUCH_MASK_DOWN_RIGHT = 1 << Touch_Down_Right;
    static const TouchMask TOUCH_MASK_ALL = TOUCH_MASK_UP | TOUCH_MASK_LEFT | TOUCH_MASK_RIGHT | TOUCH_MASK_DOWN | TOUCH_MASK_UP_LEFT | TOUCH_MASK_UP_RIGHT | TOUCH_MASK_DOWN_LEFT | TOUCH_MASK_DOWN_RIGHT;

    // 0
    grCollStatus* m_next;
    // 4
    grCollStatus* m_prev;
    // 8
    Setting m_setting : 8;
    // HYPOTHESIS: a signed contact side (the block stages' heading messages accept only 2); read signed (extsb).
    int m_unk9 : 8;
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
    int m_unkA : 8; // read signed by test()
#else
    u32 m_unkA : 8;
#endif
    int m_unkB : 8;

    u32 m_unkC : 8;
    int m_cliffSide : 8; // signed field (grCollisionTest::stopEdgeCorrect compares it with 0 / 1) (cluster B); HYPOTHESIS: 0 = left, 1 = right, 2 = both (cliff check side picked by the shape operators)
    // 14
    union {
        struct {
            u16 : 7;
            u16 m_noPassableCheck : 1;
            u16 : 8;
        };
        u16 m_exclusiveLineAttr;
    };
    // 16
    int m_taskId;
    // 20
    Vec2f m_prevDownPos; // the down corner of the previous shape (measured when the shape is replaced)
    Vec2f m_unk1C; // role: reference point the cliff candidates are measured from (grCollisionTest::updateCliffInfo, testCliffCheck) (cluster C)
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
    Vec2f m_unk24; // role: test() keeps the previous m_unk1C here
    Vec2f m_unk2C; // role: the unit normal of the touched floor line, (0, 1) without one
#else
    char _spacer24[8];
    float m_unk2C; // HYPOTHESIS: reset to 0 with m_unk30 = 1 by resetStatus
    float m_unk30;
#endif
    // 52
    Vec2f m_cliffPos;
    Vec2f m_cliffRangeA; // setCliffRange: the first point
    Vec2f m_cliffRangeB; // setCliffRange: the second point
    float m_cliffRangeLen;
    float m_cliffRangeEndY;
    // 84
    int m_cliffDir : 8;
    // 85
    char m_cliffTeam;
    // 86
    char _spacer3a[2];
    int m_cliffCheckSides; // HYPOTHESIS: 0 = one side, 2 = both sides

    // 92
    grCollShape* m_prevCollShape;
    // 96
    grCollShape* m_currentCollShape;
    // 100
    grCollStatusEventReceiver* m_receiver;
    // 104
    grCollision* m_unk104; // HYPOTHESIS: collision updated before the status test (grCollisionManager::processPreMapCorrection)
    int m_unk6C : 8; // role: 1 = run the attached/air tests in grCollisionTest::test; testRightWallMain etc. skip when 1 (cluster C)
    u8 m_unk6D : 8; // (a byte bitfield: grCollisionTest::testAttached assigns it with lbz/rlwimi/stb) role: bit n set = touch id n is attached (the wall tests check bits 2, 1, 0) (cluster C)
    // 110
    char m_targetLineCategory;
    // 111
    u8 m_unk6F; // role: break-object event mask, bit 7 up / 6 down / 5 left / 4 right (grCollisionTest::testAir -> notifyEventBreakObject) (cluster B)
    // 112
    union {
        struct {
            bool m_attackPointBreak0 : 1;
            bool m_attackPointBreak1 : 1;
            bool m_attackPointBreak2 : 1;
            bool m_attackPointBreak3 : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
        };
        u8 m_attackPointBreakBits; // all of them at once (resetStatus clears the byte)
    };
    // 113
    bool m_enabled : 1;
    bool m_unk71_1 : 1; // cleared by the constructor
    bool m_isRegistered : 1; // linked into the global status list
    bool m_isPassableGround : 1;
    bool m_cliffCheckOn : 1;
    bool m_isCliffHang : 1; // a ledge grab was entered with the manager
    bool m_unk71_6 : 1; // cleared by the constructor
    bool m_isCalcLineMove : 1;
    // 114
    bool m_unk72_0 : 1; // cleared by resetStatus
    bool m_unk72_1 : 1; // cleared by resetStatus
    bool m_cliffStop : 1;
    bool m_unk72_3 : 1; // cleared by the constructor
    bool m_testCollStop : 1;
    bool m_missStepR : 1;
    bool m_missStepL : 1;
    bool m_isCloudThrough : 1;
    // 115
    bool m_isCloudThroughOut : 1;
    bool m_attackPointFlag : 1;
    bool m_isCorrectIgnoreSlope : 1;
    bool m_tracerType : 1;
    bool m_isEventToGround : 1;
    bool m_ledgeSomething : 1;
    bool m_testDynamicCollision : 1;
    bool : 1;

    // 116
    bool m_unk74_0 : 1; // cleared by resetStatus
    u8 : 7;

    // 117

    union {
        struct {
            bool m_touchDown : 1;
            bool m_touchUp : 1;
            bool m_touchLeft : 1;
            bool m_touchRight : 1;
            bool m_touchUpRight : 1;
            bool m_touchUpLeft : 1;
            bool m_touchDownRight : 1;
            bool m_touchDownLeft : 1;
        };
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
        u8 m_touchBits; // saved and restored as a plain byte
#else
        u8 m_touchBits : 8; // all eight touch flags at once (grCollisionTest::test clears them with one read-modify-write) (cluster A)
#endif
    };

    // 118
    char _spacer76[2];
    float m_unk78; // HYPOTHESIS: reset to 1 by resetStatus
    // 124
    u32 m_unk124 : 8; // HYPOTHESIS: update pass, 0 before and 1 during map correction (grCollisionManager)
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
    u8 m_unk7D; // role: the number of lines kept in m_unk174
    u8 : 8;
    u8 : 8;
#else
    u32 m_unk125 : 8;
    u32 : 16;
#endif
    // 128
    grCollision* m_collision;
    // 132
    Vec2f m_unk;
    // 140
    Vec2f m_touchLineSpeed;
    // 148
    Vec2f m_unk94; // role: the up shape corner (getTopPos) stored by grCollisionTest::testTopMain (cluster C)
    Vec2f m_unk9C; // role: the left shape corner (getLeftPos) stored by testLeftWallMain (cluster C)
    Vec2f m_unkA4; // role: the right shape corner (getRightPos) stored by testRightWallMain (cluster C)
    Vec2f m_unkAC; // role: the down shape corner (getDownPos) stored by testGround (cluster B, per layout notes)
    // 180
    Vec2f m_180[4]; // role: the normals of the corner touch edges (test() writes them for upLeft, upRight, downLeft, downRight); 0xCC..0xD3 were _spacer8 (cluster A)
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
    // 212
    grCollisionLineWork m_collLineWorkArray[8]; // the touched lines, by TouchId
    // 340
    grCollisionLineWork m_unk154; // role: the ledge line
    // 356
    grCollisionLineWork m_unk164; // role: the ignored line (setIgnoreLine)
    // 372
    grCollisionLineWork m_unk174[8]; // role: the remembered ignored lines, m_unk7D of them
    // 500
    grCollisionLineWork m_unk1F4; // role: the last floor line, restored by test() when the touch is lost
    // 516
    char m_unk204[0x78]; // role: storage of the current and previous shapes
#else
    // 212
    grCollisionLineWork m_collLineWorkArray[19];
    // 516
    grCollShape m_collShape;
    // 520
    char _spacer9[116];
#endif
    // TOTAL SIZE == 636
    // Local shadow additions (names from the symbol map; HYPOTHESIS signatures).
    static grCollStatus* create(int heap, Setting setting, int unk);
#ifdef GR_COLL_STATUS_NATIVE_LAYOUT
    grCollStatus(Setting setting, u32 unk);
#endif
    ~grCollStatus();
    void regist();
    void unRegist();
    void resetStatus();
    void setStGround();
    void setPassableCheck(bool passable);
    void clearIgnoreLine();
    void setAttackPoint(bool a, bool b, bool c, bool d);
    int getTouchLineMaterialType(TouchId touchId);
    void setTouchLineSpeed(Vec2f* speed);
    void getShape(clRhombus2D* out);
    void getPos(Vec2f*);
    u32 getTouchLineId(TouchId touchId);
    bool isOttotto(float dist, int dir) const;
    void getOttottoRecoveryPos(Vec3f* out, float dist) const;
    // The number of touched sides: a plain word counter (no narrowing before the return).
    u32 getTouchCount();
    bool getDownCorrectPos(Vec3f* a, Vec3f* b);
    void entryCliffHang();
    void leaveCliffHang();
    void setCliffRange(Vec2f* a, Vec2f* b, float f);
    void getShapePrev(clRhombus2D* out);
    int test(); // HYPOTHESIS: hands back the result of grCollisionTest::test
    bool isTouch(TouchId touchId);
    bool getTouchLineNormal(TouchId touchId, Vec2f* out);
    bool checkCliffEntryOverlap();
    void setStAir();
    void setStCliff();
    bool isCliffOver(int side) const;
    bool isCliffOverPos(Vec2f pos, int side) const;
    void drawDebug();
    void drawDebugCliff();
    void setIgnoreLine(u32* lineId);
    void clearTouchLine(TouchId touchId);
    void clearLineWorks();
    void setShapeKeepPrev(const clRhombus2D* rhombus);
    void setStGroundSimple();
    grCollisionLineWork* getTouchLineWork(TouchId touchId);
};
static_assert(sizeof(grCollStatus) == 636, "Class is wrong size!");

class grCollStatusEventReceiver {
public:
    virtual void receive(int, bool);
};
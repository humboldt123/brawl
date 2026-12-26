#pragma once
// Local BrawlHeaders shadow: the stActTriggerFrameExcelCB layout and destructor recovered from st_trigger_actor_common.o.

#include <StaticAssert.h>
#include <gf/gf_callback.h>
#include <gf/gf_task.h>
#include <st/st_trigger_observe.h>
#include <types.h>
#include <ut/ut_list.h>
#ifdef GR_UNIT_CLASS_FIRST
class Yakumono;
#else
#include <yk/yakumono.h>
#endif

class stTriggerCB;
struct stEarthBeltData;
struct grDefaultTrigger;
struct grAdventurePluralTriggerData;

class stTrigger : public utListNode {
#ifdef ST_TRIGGER_IMPL
public:
#endif

    Gimmick::AreaKind m_gimmickAreaKind;
    int m_id;
    union {
        struct {
#ifdef ST_TRIGGER_IMPL
            u8 m_keepKind;
#else
            stTriggerData::KeepKind m_keepKind : 8;
#endif
            char _spacer[7];
        };
        struct {
            char unk10[4];
            int unk14;
        };
    };
    stObsTriggerCB* m_obsTriggerCB;
    Yakumono* m_yakumono;
    union {
        char _spacer2[12];
        struct {
            // HYPOTHESIS: callback list heads at 0x20, 0x24, 0x28
            stTriggerCB* unk20;
            stTriggerCB* unk24;
            stTriggerCB* unk28;
        };
    };
    bool m_isValid;
#ifdef ST_TRIGGER_IMPL
    // HYPOTHESIS: 0x2D is set by eraseObsTrigger (removal pending), 0x2E by eraseActTrigger (callbacks pending
    // deletion), 0x2F pins m_isValid against the area/keep updates.
    bool m_isErase;
    bool m_isEraseCB;
    bool m_isLockValid;
#else
    char _spacer3[3];
#endif

public:
    friend class stActTriggerFrameExcelCB;
#ifdef ST_TRIGGER_IMPL
    stTrigger(Gimmick::AreaKind kind)
        : m_gimmickAreaKind(kind), m_id(-1), m_keepKind(stTriggerData::Keep_None), unk14(0), m_obsTriggerCB(nullptr),
          m_yakumono(nullptr), unk20(nullptr), unk24(nullptr), unk28(nullptr), m_isValid(false), m_isErase(false),
          m_isEraseCB(false), m_isLockValid(false) { }
#endif
    virtual ~stTrigger();

    void process();

    void setObserveYakumono(Yakumono* yakumono);
    void setValidCallback(gfCallBack* cb);
    void setValidEdgeCallback(gfCallBack* cb);
    void setUnValidEdgeCallback(gfCallBack* cb);
    stObsTriggerTriBeltConveyorCB* setBeltConveyorTrigger(stEarthBeltData* belt);
    stObsTriggerSquareBeltConveyorCB* setPressureAreaTrigger(grGimmickPressureAreaData* pressure);
    void setBeltConveyorParam(stEarthBeltData* belt);
    void setPressureParam(grGimmickPressureAreaData* pressure);
    stObsTriggerSquareBeltConveyorCB* setBeltConveyorTrigger(grGimmickBeltConveyorData* gimmickAreaData);
    stObsTriggerSquareHitPointEffectCB* setHitPointEffectTrigger(grGimmickHitPointEffectData* gimmickAreaData);
    stObsTriggerSquareWaterCB* setWaterTrigger(grGimmickWaterData* gimmickAreaData);
    stObsTriggerSquareWindCB* setWindTrigger(grGimmickWindData* gimmickAreaData);

    bool setAreaSleep(bool);
    void setKeyAreaTrigger(stGimmickAreaData* areaData, Vec2f pos);
    void setTruckAreaTrigger(stSimpleAreaData* areaData);
    void setObserveFlag(bool flag);
    void setFrameTrigger(float frame);
    void setWindParam(grGimmickWindData2nd* wnd, s32 p2);
    void setBeltConveyorParam(grGimmickBeltConveyorData* belt);
    //void setBeltConveyorParam(grGimmickTriBeltConveyorData* belt);
    void setWaterParam(grGimmickWaterData* water);
    // HYPOTHESIS: parameter types from the sora_adv_stage createGimmickFunc callers (map names setAreaTrigger,
    // setCameraTrigger, setPluralTrigger, setWindTrigger1); return values unused there.
    void setAreaTrigger(grDefaultTrigger* data);
    // HYPOTHESIS: an area trigger on the rectangle from min to max (map name setSquareTrigger).
#ifdef ST_ADVENTURE2_IMPL // MATCH-ONLY: st_adventure2 passes copies of both corners
    void setSquareTrigger(Vec2f min, Vec2f max, bool flag);
#else
    void setSquareTrigger(Vec2f* min, Vec2f* max, bool flag);
#endif
    void setCameraTrigger(grDefaultTrigger* data);
    void setPluralTrigger(grAdventurePluralTriggerData* data);
    void setWindTrigger(grGimmickWindData2nd* data);
#ifdef ST_ADVENTURE2_IMPL
    bool* getIsValidPtr() { return &m_isValid; }
#endif


};
static_assert(sizeof(stTrigger) == 52, "Class is wrong size!");

// BYTES: ST_TRIGGER_CB_OWN_WORD (opt-in): the RTTI of st_trigger_actor.o's callbacks lists only gfCallBack and stTriggerCB,
// so the word at 0x8 is stTriggerCB's own in that unit. The other units still take it from a second base class.
class stTriggerCB : public gfCallBack {
public:
#ifdef ST_TRIGGER_CB_OWN_WORD
    u32 unk8;

    stTriggerCB(u32 value = 0) : unk8(value) { }
#endif
    virtual ~stTriggerCB() {
        if (dynamic_cast<stTriggerCB*>(m_next)) {
            stTriggerCB* next = dynamic_cast<stTriggerCB*>(m_next);
            delete next;
        }
    }

#if defined(ST_ADVENTURE2_IMPL) || defined(ST_TRIGGER_IMPL) || defined(ST_TRIGGER_CB_VIRTUAL_UPDATES)
    virtual void updateBegin() { }
    virtual void updateFixPosition() { }
    virtual void updateEnd() { }
#else
    void updateBegin() { }
    void updateFixPosition() { }
    void updateEnd() { }
#endif
};

#ifdef ST_TRIGGER_CB_OWN_WORD
#define ST_TRIGGER_CB_ZERO_BASE
#else
#define ST_TRIGGER_CB_ZERO_BASE , public stActTriggerFrameCBZero

// HYPOTHESIS: unk8 is initialized by a non-virtual base, before the derived vtable store.
class stActTriggerFrameCBZero {
public:
    u32 unk8;

    stActTriggerFrameCBZero() : unk8(0) { }
};
#endif

class stActTriggerFrameExcelCB : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    float unkC;
    bool unk10;
    char _spacer11[3];
    grGimmickFrameTriggerData* m_data;
    stTrigger* m_trigger;

    stActTriggerFrameExcelCB(grGimmickFrameTriggerData* data);
    virtual ~stActTriggerFrameExcelCB();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerFrameExcelCB) == 0x1C, "Class is the wrong size!");

struct stTriggerEnemyCreator;
struct stTriggerItemCreator;
struct stTriggerGimmickInfo;
struct stTriggerEnemyCreateDesc;

class stTriggerMng : public gfTask {
// ST_TRIGGER_MNG_MEMBERS: opt-in for other units whose code reads the creator lists.
#if defined(ST_TRIGGER_IMPL) || defined(ST_TRIGGER_MNG_MEMBERS)
public: // the unit's inline helpers read the trigger list
    utList m_triggerList;
    // HYPOTHESIS: pointer arrays of 0x80 enemy creators and 0x40 item creators, registered by the stage.
    stTriggerEnemyCreator** m_enemyCreateList;
    u32 m_enemyCreateNum;
    stTriggerItemCreator** m_itemCreateList;
    u32 m_itemCreateNum;
    int unk5C;
    bool m_isActive;
    char _spacer61[3];
#elif defined(ST_ADVENTURE2_IMPL)
public: // stAdventure2::changeStep clears m_isActive
    utList m_triggerList;
    char _spacer4C[0x14];
    bool m_isActive;
    char _spacer61[3];
#else
    utList m_triggerList;
    char _spacer[24];
#endif

public:
    stTriggerMng(const char* taskName);
    virtual void processBegin();
    virtual void processFixPosition();
    virtual void processGameProc();
    virtual ~stTriggerMng();

    void createActTriggerPointerList();
    void addEnemyCreatePointerList(stTriggerEnemyCreator* creator);
    void addItemCreatePointerList(stTriggerItemCreator* creator);
    stTrigger* getAdvTriggerFromID(int triggerId, u8 keepKind);
    stTrigger* getAdvTriggerFromID(stTriggerData* triggerData);
    void eraseObsTrigger(stObsTriggerCB* obsTrigger);
    void eraseActTrigger(stTriggerCB* actTrigger);
    void checkGimmickInfofromAreaID(u32 areaId, stTriggerGimmickInfo* info);
    void changeGimmickKindfromAreaID(u32 areaId, int kind);
    void crearTrigger();
    void setAllAreaSleep(bool sleep);
    void saveKeepTriggerFlag(bool saveStage);
    void setKeepTriggerFlag();
    static void enemyMessageCallback(u32 createId, int message);
    static void notifyEnemyEventOnHit(u32 createId, u32 senderTaskId, u32 taskId, int senderCategory);
    void notifyEnemyEventCreateForLeftWnBossPackn(int taskId);
    void notifyEnemyEventCreateForRightWnBossPackn(int taskId);
    u32 getEnemyCreateNum(int kindId);
    bool isEnemyCreateBlank(int kindId, u32 index);
    int enemyCreateMessage(int kindId, void* desc, int index);
    stTriggerEnemyCreator* getEnemyGenerator(stTriggerData* key);
    void unValidItemCreate(int genId);
    bool advEventGetItem(u32 genId, void* result);
    u16 getEnemyKindIdForEmGenerator(u32 index);
    int getEntryEnemyCountForEmGen(u32 index, int p);

    stTrigger* createTrigger(Gimmick::AreaKind gimmickKind, int triggerId);
    stTrigger* createTrigger(Gimmick::AreaKind gimmickKind, stTriggerData* triggerData);
    void setTriggerFlag(stTriggerData* triggerData);
    bool getTriggerFlag(stTriggerData* triggerData, bool defaultFlag);
    void setValidfromAreaID(u32 areaId);
};
static_assert(sizeof(stTriggerMng) == 100, "Class is wrong size!");

extern stTriggerMng* g_stTriggerMng;

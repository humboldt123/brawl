#pragma once

// Local shadow of BrawlHeaders' it/it_manager.h: the original plus the two queries the fighter manager uses for Final Smash availability.

#include <StaticAssert.h>
#include <it/it_archive.h>
#include <ft/fighter.h> // (it_customizer.h uses ftKind, the damage observer and the item manage module)
#include <it/it_customizer.h>
#include <it/it_gen_archive.h>
#include <it/item.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <so/so_dispose_instance_manager.h>
#include <types.h>
#include <bitset>

// HYPOTHESIS: the startup archive description is seven words (set once by setStartupArchive).
struct itItemStartupArchive {
#if defined(SC_MELEE_FULL) || defined(IT_MANAGER_IMPL)
    gfArchive* m_archives[5];
    void* m_data;
    u32 m_size;
    itItemStartupArchive() { }
    itItemStartupArchive(gfArchive* archive0, gfArchive* archive1, gfArchive* archive2, gfArchive* archive3, gfArchive* archive4,
                         void* data, u32 size) {
        m_archives[0] = archive0;
        m_archives[1] = archive1;
        m_archives[2] = archive2;
        m_archives[3] = archive3;
        m_archives[4] = archive4;
        m_data = data;
        m_size = size;
    }
#else
    int words[7];
#endif
};
// HYPOTHESIS: sora_melee .bss 0x6A38, written by itManager::setStartupArchive.
extern itItemStartupArchive lbl_27_bss_6A38;

#ifdef IT_MANAGER_IMPL
extern u32 lbl_27_data_74198;
extern u32 lbl_27_data_7419C;
#endif

class itManager : public gfTask, public soDisposeInstanceEventObserver {
public:
    struct ItemSwitch {
        std::bitset<NUM_IT_KINDS> m_itemSwitch;

#ifdef IT_MANAGER_IMPL
        // BYTES: the manager's own copy clears the six words from two zero constants instead of calling __memfill.
        ItemSwitch() {
            u32* words = reinterpret_cast<u32*>(this);
            words[0] = lbl_27_data_74198;
            words[1] = lbl_27_data_74198;
            words[2] = lbl_27_data_74198;
            words[3] = lbl_27_data_74198;
            words[4] = lbl_27_data_74198;
            words[5] = lbl_27_data_74198;
            words[0] = lbl_27_data_7419C;
            words[1] = lbl_27_data_7419C;
            words[2] = lbl_27_data_7419C;
            words[3] = lbl_27_data_7419C;
            words[4] = lbl_27_data_7419C;
            words[5] = lbl_27_data_7419C;
        }
#else
        ItemSwitch() : m_itemSwitch(0) { }
#endif
        ItemSwitch(bool val) : m_itemSwitch(val) { }
    };

    struct ItemInfo {
        u16 m_variation;
        itKind m_kind : 16;
    };

    int unk4C; // HYPOTHESIS: the manager's state (3 and 4: being torn down, no more loading)
    int unk50;
    int unk54;
#ifdef IT_MANAGER_IMPL
    // HYPOTHESIS: the common item parameters, copied out of the common item archive.
    struct {
        float unk0[10];
        float unk28[3][2];
        int unk40[9];
    } unk58;
#else
    char _88[100];
#endif
    bool unkBC;
    bool unkBD;
    u32 m_frameCount;
    int m_numItems;
    soArrayList<itArchive*, 128> m_itArchiveArrayList;
    bool m_drawDone;
    char _1749[3];
    soArrayList<BaseItem*, 64> m_itemArrayList;
    soArrayList<BaseItem*, 64> m_itemArrayList2;
    soArrayList<BaseItem*, 64> m_itemArrayList3;
    int unkFF0;
    u8 unkFF4;
    u8 unkFF5;
    char _4086[2];
    char _4088[16];
    u8 m_unk1008; // HYPOTHESIS: cleared by stAdventure2's constructor on one step
    u8 m_itemNums[NUM_IT_KINDS];
    char _4283[1];
#ifdef IT_MANAGER_IMPL
    itKind m_nextAssistKind;
#else
    ItemInfo m_nextAssistInfo; // Note: Just uses itKind in vanilla
#endif
    int m_numAssists;
    int m_preloadAssistTimer;
    soArrayList<ItemInfo, 12> m_pokemonInfoArrayList; // Note: Just uses itKind in vanilla
    u32 m_nextPokemonIndex;
    int m_numPokemon;
    int m_numPokeballs;
    int m_preloadPokemonTimer;
    soArrayList<itGenArchive*, 3> m_genArchiveArrayList;
    ItemSwitch m_itemSwitch;
    float m_itemLotRates[NUM_IT_KINDS];
    int m_crateVariation;
    int m_smashBallDropTimer;
#ifdef IT_MANAGER_IMPL
    float unk1484; // HYPOTHESIS: how far the Smash Ball lottery has ramped up (0 to 1)
    u32 unk1488;
#else
    char _5252[8];
#endif
    int m_smashBallDropFrame1;
    int m_smashBallDropFrame2;
    union {
        char _5268[28];
#ifdef IT_MANAGER_IMPL
        struct {
            u32 unk1494;
            u32 unk1498;
            bool unk149C;
            bool _0x149D;
            bool unk149E;
            bool unk149F;
            bool unk14A0;
            bool unk14A1;
            bool unk14A2;
            bool unk14A3;
            int unk14A4;
            int unk14A8;
            bool unk14AC;
        };
#endif
        struct {
            char _5268_pad[9];
            bool m_0x149D; // HYPOTHESIS: 0x149D; set, the item archives skip the stage's own item packs
        };
    };
    itGenParam::Level m_genLevel;
    bool m_needsToProcess;
#ifdef IT_MANAGER_IMPL
    bool unk14B5;
    char _5302[2];
#else
    char _5301[3];
#endif
    void* m_figureManager;
    char _5308[4];

    // HYPOTHESIS: const element accessors. The read-only loops call the lists' const at() overload, which a
    // const member function selects; the names are ours.
    BaseItem* const& itemAt(int index) const { return m_itemArrayList.at(index); }
    itArchive* const& itArchiveAt(int index) const { return m_itArchiveArrayList.at(index); }
    itGenArchive* const& genArchiveAt(int index) const { return m_genArchiveArrayList.at(index); }
    const ItemInfo& pokemonInfoAt(int index) const { return m_pokemonInfoArrayList.at(index); }

    virtual void processDefault();
    virtual void processBegin();
    virtual void processUpdate();
    virtual void processFixPosition();
    virtual void processDebug();
    virtual void renderDebug();
    itManager();
    static void create();
    virtual ~itManager();

    virtual void notifyDisposeInstance(bool, int, int taskId);
    virtual void notifyDrawDone();

    bool isCompItemKindArchive(itKind kind, u32 variation, bool);
    bool isCompItemKindArchivePreloadAll();
    float getRandBasicItemValue(int kind, ItemSwitch* itemSwitch);
    int getRandBasicItemVariation(int kind);
    bool isRemovedItemArchive(int archiveType);
    bool removeItemOld(int kind, int variation, u32 createOwnerTaskId, u32 genId);
    void removeItemArchive(int archiveType);
    itGenArchive* preloadItemGenArchive(itGenSheetKind sheet, int unk);
    const char* getGenArchiveLoadPathFromStepID(itGenSheetKind sheet);
    itArchive* getItemKindArchive(int kind, int variation);
    bool preloadPokemon(int kind);
    int getItemKindArchiveRefBrresItKind(int kind, bool unk);
    int getItemKindArchiveGroup(int kind, int variation);
    void finish();
    void removeItemAfter(int kind, u32 variation, int lotKind, int lotCreateKind);
    int checkCreatableItem(int kind, u32 variation, bool force);
    void removeItemAllTempArchive();
    int removeRequestTrainingItem(int kind);
    // the item resource file that holds a common animation set (the mushroom size animations use it)
    nw4r::g3d::ResFile getResFileData(int set);
    static void setStartupArchive(itItemStartupArchive* archive);
    // HYPOTHESIS: name; the description setStartupArchive stored.
    itItemStartupArchive getStartupArchive() { return lbl_27_bss_6A38; }
    bool preloadItemKindArchiveFromGenArchive(itGenSheetKind sheet, int archiveType);
    void start(int mode);
    float getPerBase(itGenParam* param, ItemSwitch* itemSwitch);
    bool isCompItemGenArchive(itGenSheetKind sheet);
    bool isPassedProcessUpdate();
    bool isCompFigureTexPreloadAll();
    void startSuddenDeath();
    void initializeSmashBallFlags();
    void initializeDragoonFlags(int unk, bool isSuddenDeath);
    bool isExclusiveManaphy(bool checkPokemonList);
    BaseItem* getItemFromAreaId(int areaId);
    bool isCompItemKindArchiveFromGenArchive(itGenSheetKind sheet);
    itArchive* preloadItemKindArchive(itKind kind, u32 variation, itArchive::Type archiveType, bool);
    itGenSheetKind getRandBasicItemSheet() const;
    int lotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    bool isSmashPlate(u32 taskId);
    int lotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    int safeLotCreateItem(itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    int safeLotCreateItem(soArray<BaseItem*>* items, itGenSheetKind sheet, itGenId genId, Vec3f* safePos, Vec3f* pos, int createOwnerTaskId, int ownerTaskId, itKind kind);
    ItemKind getLotOneItemKind(itGenSheetKind sheetKind, itGenId genKind, ItemSwitch* itemSwitch = NULL, bool unk = false) const;
    BaseItem* createItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation = 0, int createOwnerTaskId = -1,
                         soResourceModule* resourceModule = NULL, u8 groupNo = 0, int brresId = 0xffff,
                         int texResIndex = 0, int texResId = 0xffff);
    BaseItem* createItem(Vec3f* pos, float lr, itKind kind, u32 variation = 0, int createOwnerTaskId = -1,
                         soResourceModule* resourceModule = NULL, u8 groupNo = 0, int brresId = 0xffff,
                         int texResIndex = 0, int texResId = 0xffff);
    BaseItem* createItem(itKind kind, u32 variation = 0, int createOwnerTaskId = -1, soResourceModule* resourceModule = NULL,
                         u8 groupNo = 0, int brresId = 0xffff, int texResIndex = 0, int texResId = 0xffff);
    BaseItem* createBaseItem(Vec3f* safePos, Vec3f* pos, float lr, itKind kind, u32 variation, int createOwnerTaskId, int ownerTaskId, soResourceModule*, u8 groupNo, int brresId, int texResIndex, int texResId, int teamNo);
    BaseItem* createItemInstance(itCreate* create);
    int createMoney(int createOwnerTaskId, Vec3f* pos, const Vec2f* speed, int amountToDrop, bool isPickable, bool isOnlyBill);
    u32 getItemNum(itKind kind);
    u32 getItemNum(itKind kind, int variation, int taskId, int);
    BaseItem* getItemFromInstanceId(int instanceId);
    bool isCreatableItem(itKind kind, int variation); // Added locally: sora_melee 0x2A5B84 (st_heal)
    void removeItem(BaseItem*);
    // Removes all items with this creation-owner task ID; -1 leaves them alone.
    void removeItem1(int createOwnerTaskId);
    bool preloadAssist(itKind kind);


    bool isExclusiveSpecialItem(int kind, bool unk);
    bool isItemSwitch(int itemKind); // is the item enabled in the item switch

    // Added locally (sora_melee 0x2A0D38 ... 0x2AB4D4): per-kind tables and small accessors.
    void setItemGenLevel(itGenParam::Level level);
    void preStartSettingSmashBallDropFrame(int frame1, int frame2);
    const char* getItemKindName(int kind);
    void setLotRate(int kind, float rate);
    float getLotRate(int kind);
    u8 isUseItemModel(int kind);
    int getItemGroup(int kind);
    int getItemVariationNum(int kind);
    BaseItem* getItemFromIndex(u32 index);
    bool isWeaponItem(int kind);

    BaseItem* getSafeItemFromIndex(u32 index);
    BaseItem* getItemFromKind(int kind);
    int getGenItemNum();
    int getItemShotNum();
    void removeItemAll();
    BaseItem* findLowPriorityItemInstance();

    int getItemKindArchiveId(int kind, u32 variation);
    void setExistDragoonParts(int part, int exist);
    int createManaphyHeart(Vec3f* pos, int createOwnerTaskId, int targetTaskId);

    int getPriorityItemInstance(BaseItem* item);

    void removeItemSub(BaseItem* item, int immediate, int returnToPool);

    float getLotValue(float base, int kind);

    ItemKind getLotKirbyNormalItemKind() const;
    ItemKind getLotKirbyTabemonoItemKind() const;

    itCustomizerInterface* getCustomizer(int kind);

    static itManager* getInstance();
};
static_assert(sizeof(itManager) == 0x14c0, "Class is wrong size!");

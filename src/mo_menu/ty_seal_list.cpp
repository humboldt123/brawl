#include <types.h>

#define MT_VEC3F_ADD_Z_FRESH
#define MT_VEC3F_ADD_Z_FRESH_RIGHT_Z_FIRST
#include <mu/mu_msg.h>
#include <mu/menu.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_file_io_handle.h>
#include <stdio.h>
#include <revolution/OS/OSError.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_application.h>
#include <gf/gf_keep_fb.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_object.h>
#define TY_SEAL_LIST_TASK_IMPL
#include <ty/ty_seal_listmng.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <gf/gf_model.h>
#include <mu/mu_menu_controller.h>
#include <string.h>

// The animations of the models of the sticker list.
MuAnimNameData lbl_2_data_13B0[2] = {
    {0.0f, 9.0f, 0, "MenSealSel_TopN__0", 3},
    {10.0f, 19.0f, 0, "MenSealSel_TopN__0", 3},
};
MuAnimNameData lbl_2_data_13F8[2] = {
    {0.0f, 30.0f, 0, "MenSealSelcursor_TopN__0", 0x10},
    {0.0f, 0.0f, 0, "MenSealSelcursor_TopN__0", 0x11},
};
MuAnimNameData lbl_2_data_1438[5] = {
    {0.0f, 19.0f, 0, "MenSealPanel_TopN__0", 1},
    {20.0f, 39.0f, 0, "MenSealPanel_TopN__0", 1},
    {1.0f, 5.0f, 0, "MenSealPanel_TopN__0", 0x10},
    {6.0f, 10.0f, 0, "MenSealPanel_TopN__0", 0x10},
    {0.0f, 0.0f, 0, "MenSealPanel_TopN__0", 0x17},
};
MuAnimNameData lbl_2_data_14D0[2] = {
    {0.0f, 9.0f, 0, "MenSealPage1_TopN__0", 1},
    {0.0f, 9.0f, 0, "MenSealPage2_TopN__0", 1},
};
MuAnimNameData lbl_2_data_1510[2] = {
    {0.0f, 30.0f, 0, "MenSealNew_TopN__0", 0x10},
    {0.0f, 0.0f, 0, "MenSealNew_TopN__0", 0x12},
};
MuAnimNameData lbl_2_data_154C = {0.0f, 30.0f, 1, "MenSealLine_TopN__0", 0x10};
MuAnimNameData lbl_2_data_1578 = {0.0f, 0.0f, 0, "InfStockface_TopN__0", 4};
MuAnimNameData lbl_2_data_15A0 = {0.0f, 0.0f, 0, "MenSealSeal_TopN__0", 0x10};
MuAnimNameData lbl_2_data_15C8 = {0.0f, 0.0f, 0, "MenSealRare_TopN__0", 2};
MuAnimNameData lbl_2_data_15F4 = {0.0f, 30.0f, 1, "MenSealCursor_TopN__0", 0x11};

extern const char* lbl_2_data_16C8[4];

// The outlines of the stickers that are already placed on the page: 100 points for each of the 32 stickers.
float* lbl_2_bss_40;

// TODO: clean up, give variables real names
namespace jj_EEBC {
inline void clearWords(int* p, int* e) { do { *p=0; ++p; } while (p<e); }
extern "C" {
void* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(void*, const char*, int, int, int, bool);
void fn_800B96E8(void*, int);
void __ct__14gfFileIOHandleFv(void*);
void __dt__14gfFileIOHandleFv(void*);
void __construct_array(void*, void (*)(void*), void (*)(void*), unsigned long, int);
void* create__16muObjProcessTaskFQ25Heaps8HeapType(int);
void* create__8MenuRootFPCciPCc(const char*, int, const char*);
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__21tySealListDataManagerFb(void*, int);
MuMsg* create__5MuMsgFUlQ25Heaps8HeapTypeUl(unsigned long, HeapType, unsigned long);
extern char lbl_2_data_18E8[];
void* __ct__14tySealListTaskFv(void* self) {
    const char** files;
    char* b=(char*)self;
    __ct__6gfTaskFPCcQ26gfTask8Categoryiib(self,"tySealListTask",0x12,0xe,6,true);
    *(int*)(b+0x44)=0; *(void**)(b+0x3c)=lbl_2_data_18E8;
    *(int*)(b+0x48)=0; *(int*)(b+0x58)=0; b[0x5c]=0;
    fn_800B96E8(b+0x60,0xff);
    b[0x5164]=0; *(int*)(b+0x52d4)=0; *(int*)(b+0x52d8)=0;
    clearWords((int*)(b+0x52d8),(int*)(b+0x5358));
    *(int*)(b+0x5358)=0;
    __construct_array(b+0x5364,__ct__14gfFileIOHandleFv,__dt__14gfFileIOHandleFv,4,4);
    __construct_array(b+0x5394,__ct__14gfFileIOHandleFv,__dt__14gfFileIOHandleFv,4,32);
    b[0x5414]=0; b[0x2c]&=~2; *(int*)(b+0x31f4)=0;
    char* q=b;
    for(int i=0;i<25;i++){
        *(int*)(q+0x4194)=0;
        *(int*)(q+0x4198)=0;
        *(int*)(q+0x419c)=0;
        *(int*)(q+0x41a0)=0;
        *(int*)(q+0x41a4)=0;
        *(int*)(q+0x41a8)=0;
        *(int*)(q+0x41ac)=0;
        *(int*)(q+0x41b0)=0;
        *(int*)(q+0x41b4)=0;
        *(int*)(q+0x41b8)=0;
        *(int*)(q+0x41bc)=0;
        *(int*)(q+0x41c0)=0;
        *(int*)(q+0x41c4)=0;
        *(int*)(q+0x41c8)=0;
        *(int*)(q+0x41cc)=0;
        *(int*)(q+0x41d0)=0;
        *(int*)(q+0x41d4)=0;
        *(int*)(q+0x41d8)=0;
        *(int*)(q+0x41dc)=0;
        *(int*)(q+0x41e0)=0;
        *(int*)(q+0x41e4)=0;
        *(int*)(q+0x41e8)=0;
        *(int*)(q+0x41ec)=0;
        *(int*)(q+0x41f0)=0;
        *(int*)(q+0x41f4)=0;
        *(int*)(q+0x41f8)=0;
        *(int*)(q+0x41fc)=0;
        *(int*)(q+0x4200)=0;
        *(int*)(q+0x4204)=0;
        *(int*)(q+0x4208)=0;
        *(int*)(q+0x420c)=0;
        *(int*)(q+0x4210)=0;
        *(int*)(q+0x4214)=0;
        *(int*)(q+0x4218)=0;
        *(int*)(q+0x421c)=0;
        *(int*)(q+0x4220)=0;
        *(int*)(q+0x4224)=0;
        *(int*)(q+0x4228)=0;
        *(int*)(q+0x422c)=0;
        *(int*)(q+0x4230)=0;
        q+=0xa0;
    }
    char* p=(char*)create__16muObjProcessTaskFQ25Heaps8HeapType(0x2a);
    *(void**)(b+0x52c4)=p; *(void**)(p+0x40)=b+0x5168; *(int*)(p+0x44)=0x55;
    *(void**)(b+0x40)=create__8MenuRootFPCciPCc("tySealListTask",0x55,"/menu/defaultcamera/FigureList.brres");
    void* obj=__nw__FUlQ25Heaps8HeapType(0x3eb4,0x2a);
    if(obj) obj=__ct__21tySealListDataManagerFb(obj,1);
    *(void**)(b+0x4c)=obj;
    {
        char* base=b; int count=0;
        while(count<80){
            *(int*)(base+0x5168)=0; count+=40;
            *(int*)(base+0x516c)=0;
            *(int*)(base+0x5170)=0;
            *(int*)(base+0x5174)=0;
            *(int*)(base+0x5178)=0;
            *(int*)(base+0x517c)=0;
            *(int*)(base+0x5180)=0;
            *(int*)(base+0x5184)=0;
            *(int*)(base+0x5188)=0;
            *(int*)(base+0x518c)=0;
            *(int*)(base+0x5190)=0;
            *(int*)(base+0x5194)=0;
            *(int*)(base+0x5198)=0;
            *(int*)(base+0x519c)=0;
            *(int*)(base+0x51a0)=0;
            *(int*)(base+0x51a4)=0;
            *(int*)(base+0x51a8)=0;
            *(int*)(base+0x51ac)=0;
            *(int*)(base+0x51b0)=0;
            *(int*)(base+0x51b4)=0;
            *(int*)(base+0x51b8)=0;
            *(int*)(base+0x51bc)=0;
            *(int*)(base+0x51c0)=0;
            *(int*)(base+0x51c4)=0;
            *(int*)(base+0x51c8)=0;
            *(int*)(base+0x51cc)=0;
            *(int*)(base+0x51d0)=0;
            *(int*)(base+0x51d4)=0;
            *(int*)(base+0x51d8)=0;
            *(int*)(base+0x51dc)=0;
            *(int*)(base+0x51e0)=0;
            *(int*)(base+0x51e4)=0;
            *(int*)(base+0x51e8)=0;
            *(int*)(base+0x51ec)=0;
            *(int*)(base+0x51f0)=0;
            *(int*)(base+0x51f4)=0;
            *(int*)(base+0x51f8)=0;
            *(int*)(base+0x51fc)=0;
            *(int*)(base+0x5200)=0;
            *(int*)(base+0x5204)=0;
            base+=0xa0;
        }
        int* tail=(int*)b+count;
        files=lbl_2_data_16C8;
        tail[0x145a]=0;
        tail[0x145b]=0;
        tail[0x145c]=0;
        tail[0x145d]=0;
        tail[0x145e]=0;
    }
    *(int*)(b+0x52bc)=0; *(int*)(b+0x52c0)=0; *(int*)(b+0x52d4)=0;
    *(int*)(b+0x5358)=0; *(int*)(b+0x52d8)=0;
    for(int i=0;i<31;i++) ((int*)(b+0x52dc))[i]=0;
    for(int i=0;i<32;i++) b[0x5374+i]=1;
    for(int i=0;i<6;i++) b[0x535c+i]=0;
    const char* names[4]={files[0],files[1],files[2],files[3]};
    unsigned int index=0; const char** name=names; int offset=0;
    do{
        ((gfFileIOHandle*)(b+0x5364+offset))->readRequest(*name,(HeapType)0x2b,0,0);
        ++name; ++index; offset+=4;
    }while(index<4);
    muMenu::loadMenuSound();
    MuMsg* msg=create__5MuMsgFUlQ25Heaps8HeapTypeUl(1,(HeapType)0x2a,0x2b);
    *(MuMsg**)(b+0x52c8)=msg; msg->allocMsgBuf(0x100,10);
    msg=create__5MuMsgFUlQ25Heaps8HeapTypeUl(2,(HeapType)0x2a,0x2b);
    *(MuMsg**)(b+0x52d0)=msg; msg->allocMsgBuf(0x80,3);
    fn_800B96E8(b+0x60,0xf0);
    CameraController::getInstance()->changeInput(CameraController::MenuFixed);
    lbl_2_bss_40=(float*)gfHeapManager::alloc((HeapType)0x2a,0x6400);
    return self;
}
}
}

// The files that the constructor loads.
const char* lbl_2_data_16C8[4] = {
    "/menu/collection/Seal.brres",
    "/menu/common/StockFaceTex.brres",
    "/toy/seal/ty_seal_name_list.msbin",
    "/toy/seal/ty_seal_ext_list.msbin",
};

// TODO: clean up, give variables real names
namespace jj_FB18 {
extern "C" {
void fn_800AEC70(void*);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void* getBuffer__14gfFileIOHandleCFv(void*);
void free__13gfHeapManagerFPv(void*);
void release__14gfFileIOHandleFv(void*);
void __dt__5MuMsgFv(void*, int);
void fn_800AD87C(void*, int);
void exit__6gfTaskFv(void*);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
extern char lbl_2_data_18E8[];
}

class gfPad5CProbe {
public:
    char pad[0x5C];
};

class gfVCallProbe : public gfPad5CProbe {
public:
    virtual void f(int);
};

extern "C" {

void* __dt__14tySealListTaskFv(void* self, int arg1) {
    char* s = (char*)self;

    if (self != 0) {
        unsigned int i;
        char* p;
        char* q;

        *(void**)(s + 0x3C) = lbl_2_data_18E8;
        fn_800AEC70(*(void**)(s + 0x4C));

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x52BC);
            if (o != 0) {
                Destroy__Q34nw4r3g3d6G3dObjFv(o);
                *(void**)(p + 0x52BC) = 0;
            }
            i++;
            p += 4;
        } while (i < 2);

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x5168);
            if (o != 0) {
                if (o != 0) {
                    ((gfVCallProbe*)o)->f(1);
                }
                *(void**)(p + 0x5168) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x55);

        q = s + 0x5364;
        i = 0;
        do {
            void* b = getBuffer__14gfFileIOHandleCFv(q);
            free__13gfHeapManagerFPv(b);
            release__14gfFileIOHandleFv(q);
            i++;
            q += 4;
        } while (i < 4);

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x52D8);
            if (o != 0) {
                free__13gfHeapManagerFPv(o);
                *(void**)(p + 0x52D8) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x20);

        if (lbl_2_bss_40 != 0) {
            free__13gfHeapManagerFPv(lbl_2_bss_40);
            lbl_2_bss_40 = 0;
        }

        __dt__5MuMsgFv(*(void**)(s + 0x52C8), 1);
        __dt__5MuMsgFv(*(void**)(s + 0x52D0), 1);
        fn_800AD87C(*(void**)(s + 0x4C), 1);
        exit__6gfTaskFv(*(void**)(s + 0x52C4));
        *(void**)(s + 0x52C4) = 0;
        exit__6gfTaskFv(*(void**)(s + 0x40));
        *(void**)(s + 0x40) = 0;

        __destroy_arr(s + 0x5394, __dt__14gfFileIOHandleFv, 4, 0x20);
        __destroy_arr(s + 0x5364, __dt__14gfFileIOHandleFv, 4, 4);

        __dt__6gfTaskFv(s, 0);
        if (arg1 > 0) {
            __dl__FPv(s);
        }
    }

    return self;
}

}
}

// HYPOTHESIS: expand the opaque task storage from ty/ty_seal_list.h locally.
// The page offsets and counts have 1000 entries each. Two pages share the 32 models.
// HYPOTHESIS: the name of the record. The manager keeps the same records (tySealListDataManager::unk0).
struct tySealData {
    u32 unk0;
    u32 unk4;
    const char* unk8; // 0x08 the file name of the picture
    u32 unkC;       // 0x0C the line of the sticker's name in the message data
    u8 unk10[0x18];
    u8 unk28;       // 0x28 HYPOTHESIS: 1 for a rare sticker
    u8 unk29[3];
    u32 unk2C;      // 0x2C the line of the sticker's effect in the message data
    float unk30;    // 0x30 the strength of the effect
    float unk34;    // 0x34
    u8 unk38[0x18];
    s16 unk50;      // 0x50 HYPOTHESIS: the center of the picture, in tenths
    s16 unk52;
    s16 unk54;      // 0x54 HYPOTHESIS: the size of the picture, in tenths
    s16 unk56;
    u8 unk58[4];
    u32 unk5C;      // 0x5C the number of points of the outline
    Vec2f* unk60;   // 0x60 the outline
};
static_assert(sizeof(tySealData) == 0x64, "Struct is the wrong size!");

class tySealListTask : public gfTask {
public:
    MenuRoot* unk40;
    s32 unk44;
    u32 unk48;
    tySealListDataManager* unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u8 unk5C;
    muMenuController unk60;
    s32 unk108;
    tySealData* unk10C[32];
    Vec3f unk18C[32];
    u32 unk30C;
    u8 unk310;
    Vec3f unk314[1000];
    u32 unk31F4[1000];
    u32 unk4194[1000];
    Rect2D unk5134;
    Rect2D unk5144;
    float unk5154;
    float unk5158;
    float unk515C;
    u32 unk5160;
    u8 unk5164;
    union {
        MuObject* unk5168_0[0x55]; // all the models of the screen
        struct {
            MuObject* unk5168;
            MuObject* unk516C;
            MuObject* unk5170[2];
            MuObject* unk5178;
            MuObject* unk517C[5];
            MuObject* unk5190;
            MuObject* unk5194;
            MuObject* unk5198;
            MuObject* unk519C[8];
            MuObject* unk51BC[32];
            MuObject* unk523C[32];
        };
    };
    nw4r::g3d::ScnMdlExpand* unk52BC[2];
    muObjProcessTask* unk52C4;
    MuMsg* unk52C8;
    u32 unk52CC;
    MuMsg* unk52D0;
    nw4r::g3d::ResFile unk52D4;
    nw4r::g3d::ResFile unk52D8[32];
    nw4r::g3d::ResFile unk5358;
    u8 unk535C[4];
    u8 unk5360;
    u8 unk5361;
    gfFileIOHandle unk5364[4];
    u8 unk5374[32];
    gfFileIOHandle unk5394[32];
    u8 unk5414;

    tySealListTask();
    virtual ~tySealListTask();
    virtual void processAnim();
    void calcSort();
    void calcSeal();
    bool selectSeal(int direction);
    void calcSetPage();
    void initMdlData();
    void drawSealData();
    int numberPrint(char* out, u32 value, int width);
    void ctrlSetup(gfPadStatus* output);
    u32 isSkipOff();
    void loadPage();
    void clearSealPage();
    void drawSealPage();
    void setLineMdl();
};
static_assert(sizeof(tySealListTask) == 0x5418, "Class is the wrong size!");

void tySealListTask::processAnim() {
    u32 i;
    struct {
        u32 i;
    } loop;
    switch (unk44) {
    case 0:
        if (!unk5360) {
            if (!unk40->m_isLoaded) {
                return;
            }
            CameraController::getInstance()->changeInput(CameraController::MenuFixed);
            unk5360 = true;
        }
        if (!unk5361) {
            if (!unk4C->isLoadFinish()) {
                return;
            }
            unk5361 = true;
        }
        for (i = 0; i < 4; i++) {
            if (!unk535C[i] && unk5364[i].m_request) {
                if (!unk5364[i].isReady()) {
                    return;
                }
                unk535C[i] = true;
            }
        }
        if (!muMenu::isLoadFinishMenuSound()) {
            return;
        }
        unk52D4 = nw4r::g3d::ResFile(unk5364[0].getBuffer());
        nw4r::g3d::ResFile::Init(&unk52D4);
        unk5358 = nw4r::g3d::ResFile(unk5364[1].getBuffer());
        nw4r::g3d::ResFile::Init(&unk5358);
        unk52D4.Bind(unk5358);
        unk52C8->setMsgData(unk5364[3].getBuffer());
        unk52D0->setMsgData(unk5364[2].getBuffer());
        unk44 = 1;
        initMdlData();
        g_gfApplication->unkD0.endKeepScreen();
        g_sndSystem->playBGM(0x270C, 0, true);
        lbl_805A01D8->m_category = 45;
        break;
    case 1:
        if (unk5190->m_modelAnim->getFrame() == 9.0f) {
            unk44 = 2;
            unk516C->getRect3D(&unk5134, "colL0", "colR0");
            unk516C->getRect3D(&unk5144, "colL1", "colR1");
            Vec3f pos;
            unk516C->getPos(&pos, "colL0");
            unk5154 = pos.m_z;
            unk5158 = unk5134.m_right - unk5134.m_left;
            unk515C = unk5134.m_up - unk5134.m_down;
        }
        break;
    case 2:
        calcSort();
        break;
    case 3:
        if (unk5190->m_modelAnim->getFrame() == 19.0f) {
            unk44 = 11;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    case 4:
        if (unk516C->m_modelAnim->getFrame() == 19.0f) {
            unk44 = 5;
        }
        break;
    case 5:
        for (i = 0; i < 32; i++) {
            if (!unk5374[i] && unk5394[i].m_request) {
                if (!unk5394[i].isReady()) {
                    return;
                }
                unk5374[i] = true;
                struct {
                    u32 index;
                } work;
                work.index = i;
                unk52D8[i] = nw4r::g3d::ResFile(unk5394[i].getBuffer());
                nw4r::g3d::ResFile::Init(&unk52D8[i]);
                unk5394[i].release();
                Vec3f scale(unk10C[i]->unk54 / 10.0f, unk10C[i]->unk56 / 10.0f, 1.0f);
                unk51BC[i]->setObjScale(&scale);
                if (!unk52D8[i].IsValid()) {
                    work.index = 0;
                } else {
                    unk51BC[i]->changeMaterialTex("lambert86", 0, &unk52D8[i]);
                    unk51BC[i]->changeMaterialTex("lambert163", 0, &unk52D8[i]);
                }
                unk5374[work.index] = true;
            }
        }
        unk44 = 6;
        drawSealData();
        drawSealPage();
        break;
    case 6: {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(unk5C, &pad);
        MuObject* object = unk516C;
        float frame;
        if (pad.m_error) {
            frame = -1.0f;
        } else {
            switch (pad.m_controllerType) {
            case gfPadType::GCC: frame = 0.0f; break;
            case gfPadType::WII_CLASSIC: frame = 1.0f; break;
            case gfPadType::WIIMOTE: frame = 2.0f; break;
            case gfPadType::NUNCHUK: frame = 3.0f; break;
            default: frame = 4.0f; break;
            }
        }
        if (frame >= 0.0f) {
            object->setFrameFlg(frame, 4);
        }
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        } else {
            calcSeal();
        }
        break;
    }
    case 7:
        if (unk516C->m_modelAnim->getFrame() == 30.0f) {
            unk5190->setAnimName(&lbl_2_data_13B0[0], false);
        } else if (unk516C->m_modelAnim->getFrame() == 39.0f) {
            unk44 = 2;
        }
        break;
    case 8:
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        }
        if (unk5170[0]->m_modelAnim->getFrame() == 9.0f) {
            if (unk5164) {
                unk44 = 6;
            } else {
                unk44 = 5;
            }
            OSReport("PageRight Skip[%d]\n", unk5164);
            unk40->scene->Remove(unk5170[0]->m_scnMdl);
        }
        break;
    case 9:
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        }
        if (unk5170[1]->m_modelAnim->getFrame() == 9.0f) {
            if (unk5164) {
                unk44 = 6;
            } else {
                unk44 = 5;
            }
            OSReport("PageLeft  Skip[%d]\n", unk5164);
            unk40->scene->Remove(unk5170[1]->m_scnMdl);
        }
        break;
    }
}

void tySealListTask::calcSort() {
    gfPadStatus pad;
    int modes[6] = {6, 1, 2, 7, 4, 5};
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad);
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) ||
        (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        if (modes[unk58] != 5) {
            unk5160 = unk4C->unk2EFC;
            unk4C->sortData(modes[unk58], 0);
        } else {
            unk5160 = unk4C->unk2F04;
            if (unk5160) {
                unk4C->sortNew();
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        }
        if (unk5160) {
            unk310 = false;
            unk108 = 0;
            unk30C = 0;
            unk54 = 0;
            for (u32 i = 0; i < 1000; i++) {
                unk4194[i] = 0;
            }
            calcSetPage();
            loadPage();
            if (unk310 && unk30C <= 2) {
                unk516C->setFrameVisible(0.0f);
            } else if (unk108 == 0) {
                unk516C->setFrameVisible(3.0f);
            } else if (unk310 && unk30C <= unk108 + 2) {
                unk516C->setFrameVisible(2.0f);
            } else {
                unk516C->setFrameVisible(1.0f);
            }
            unk5190->setAnimName(&lbl_2_data_13B0[1], false);
            unk516C->setAnimName(lbl_2_data_1438, false);
            unk44 = 4;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            for (u32 i = 0; i < 8; i++) {
                g_gfPadSystem->getSysPadStatus((u16)i, &pad);
                if ((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) ||
                    (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_START)) {
                    unk516C->setFrameTex(pad.m_controllerType);
                    unk5C = i;
                    break;
                }
            }
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        unk44 = 11;
        g_gfApplication->unkD0.startKeepScreen();
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (unk58) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk5194->setFrameNode(--unk58);
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        if (unk58 < 5) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk5194->setFrameNode(++unk58);
        }
    }
}

void tySealListTask::calcSeal() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    ctrlSetup(&pad);
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        unk516C->setAnimName(&lbl_2_data_1438[1], false);
        clearSealPage();
        unk44 = 7;
        return;
    }

    if ((pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_R) ||
        (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_X)) {
        if (!(unk310 && unk30C <= unk108 + 2) && !(unk310 && unk30C <= 2)) {
            clearSealPage();
            unk54 = 0;
            unk108 += 2;
            if (!unk310) {
                calcSetPage();
            }
            unk5164 = true;
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[0]->m_scnMdl);
            unk5170[0]->setAnimName(&lbl_2_data_14D0[0], false);
            unk44 = 8;
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
    } else if ((pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_L) ||
               (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_Y)) {
        if ((u32)unk108 >= 2) {
            clearSealPage();
            unk108 -= 2;
            struct {
                u32 i;
                u32 best;
            } search;
            search.best = search.i = 0;
            float right = unk314[unk31F4[unk108]].m_x;
            for (search.i = 1; search.i < unk4194[unk108] + unk4194[unk108 + 1]; search.i++) {
                if (right < unk314[unk31F4[unk108] + search.i].m_x) {
                    right = unk314[unk31F4[unk108] + search.i].m_x;
                    search.best = search.i;
                }
            }
            unk54 = search.best;
            unk5164 = true;
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[1]->m_scnMdl);
            unk5170[1]->setAnimName(&lbl_2_data_14D0[1], false);
            unk44 = 9;
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
    }

    if (!((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_L) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_Y) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_R) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_X))) {
        if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
            selectSeal(0);
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
            selectSeal(1);
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
            if (!selectSeal(2) && (u32)unk108 >= 2) {
                clearSealPage();
                unk108 -= 2;
                struct {
                    u32 i;
                    u32 best;
                } search;
                search.best = search.i = 0;
                float right = unk314[unk31F4[unk108]].m_x;
                for (search.i = 1; search.i < unk4194[unk108] + unk4194[unk108 + 1]; search.i++) {
                    if (right < unk314[unk31F4[unk108] + search.i].m_x) {
                        right = unk314[unk31F4[unk108] + search.i].m_x;
                        search.best = search.i;
                    }
                }
                unk54 = search.best;
                loadPage();
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[1]->m_scnMdl);
                unk5170[1]->setAnimName(&lbl_2_data_14D0[1], false);
                unk44 = 9;
                g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
            }
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
            if (!selectSeal(3) && !(unk310 && unk30C <= unk108 + 2) && !(unk310 && unk30C <= 2)) {
                clearSealPage();
                unk54 = 0;
                unk108 += 2;
                if (!unk310) {
                    calcSetPage();
                }
                loadPage();
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[0]->m_scnMdl);
                unk5170[0]->setAnimName(&lbl_2_data_14D0[0], false);
                unk44 = 8;
                g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
            }
        }
    }
}

bool tySealListTask::selectSeal(int direction) {
    MuObject* selected;
    Vec2f axis, delta, origin;
    u32 count = unk4194[unk108] + unk4194[unk108 + 1];
    u32 best = 0;
    bool first = true;
    float bestScore;
    origin.m_y = unk314[unk54 + unk31F4[unk108]].m_y;
    origin.m_x = unk314[unk54 + unk31F4[unk108]].m_x;
    for (u32 i = 0; i < count; i++) {
        if (i == unk54) {
            continue;
        }
        float y = unk314[i + unk31F4[unk108]].m_y;
        float x = unk314[i + unk31F4[unk108]].m_x;
        delta.m_x = x - origin.m_x;
        delta.m_y = y - origin.m_y;
        float distance = delta.length();
        distance *= 0.5f;
        delta.normalize();
        switch (direction) {
        case 0:
            axis.m_x = 0.0f;
            axis.m_y = 1.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 1:
            axis.m_x = 0.0f;
            axis.m_y = -1.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 2:
            axis.m_x = -1.0f;
            axis.m_y = 0.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 3:
            axis.m_x = 1.0f;
            axis.m_y = 0.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    best = i;
                    bestScore = score;
                }
            }
            break;
        }
    }
    if (!first) {
        selected = unk51BC[unk54];
        selected->m_scnMdl->SetPriorityDrawOpa(19);
        selected->m_scnMdl->SetPriorityDrawXlu(19);
        unk54 = best;
        drawSealData();
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        return true;
    }
    return false;
}

// muMenu helpers of main.dol whose symbols take three ints; the callers set only the first (as the matched units do)
extern "C" bool isCharUsable__6muMenuFiii(int muCharKind);
extern "C" int exchangeGmCharacterKindToMuCharKind__6muMenuFiii(int gmCharacterKind);
extern "C" const char* lbl_2_data_878[]; // the full-width digits, the slash (10) and the space (11) of ty_fig_table.cpp

void tySealListTask::drawSealData() {
    char text[0x100];
    char name[0x40];
    char total[0x20];
    char node[8];
    int length;
    numberPrint(text, unk54 + unk31F4[unk108] + 1, 4);
    numberPrint(total, unk5160, -1);
    sprintf(text, "%s%s%s", text, lbl_2_data_878[10], total);
    unk52D0->printf(0, text);
    unk52C8->printIndex(6, unk10C[unk54]->unkC, unk52D0->getBinary());
    if (unk10C[unk54]->unk34 == 0.0f) {
        unk52C8->printIndex(7, unk10C[unk54]->unk2C, NULL);
    } else {
        memset(text, 0, sizeof(text));
        const char* message = unk52C8->getMsgData(unk10C[unk54]->unk2C, &length);
        memcpy(text, message, length);
        int size = sprintf(text, "%s %d", text, (int)unk10C[unk54]->unk30);
        unk52C8->printData(7, text, size);
    }
    sprintf(text, "%d", unk4C->unk14[unk4C->unk7E4[unk54 + unk31F4[unk108]]]);
    unk52C8->printf(8, text);

    struct {
        MuObject* object;
    } work;
    int priority;
    u32 j;
    u32 count = unk4C->getPutCharaNum(unk10C[unk54]->unk0);
    if (count <= 5) {
        u32 i = 0;
        u32 shown = 0;
        for (; i < count; i++) {
            int kind = unk4C->getPutCharaNo(unk10C[unk54]->unk0, i);
            if (isCharUsable__6muMenuFiii(exchangeGmCharacterKindToMuCharKind__6muMenuFiii(kind))) {
                sprintf(node, "pos%02d", shown + 2);
                unk52BC[0]->PushBack(unk517C[shown]->m_scnMdl, node);
                work.object = unk517C[shown];
                priority = i + 19;
                work.object->m_scnMdl->SetPriorityDrawOpa(priority);
                work.object->m_scnMdl->SetPriorityDrawXlu(priority);
                u32 frame;
                if (kind == 0x1D) {
                    frame = 0x10F;
                } else {
                    float number = muMenu::exchangeGmCharacterKind2Something(muMenu::exchangeGmCharacterKind2MuStockchkind(kind)) * 10 + 1;
                    frame = number;
                }
                sprintf(name, "InfStc.%03d", frame);
                work.object = unk517C[shown];
                work.object->changeMaterialTex(work.object->m_resMdl.GetResMat("yesno_lambert87").ptr()->m_id, name, &unk5358);
                shown++;
            }
        }
        for (; shown < 5; shown++) {
            unk52BC[0]->Remove(unk517C[shown]->m_scnMdl);
        }
        unk52C8->printIndex(9, 0x62, NULL);
    } else {
        for (j = 0; j < 5; j++) {
            unk52BC[0]->Remove(unk517C[j]->m_scnMdl);
        }
        unk52C8->printf(9, "");
    }
    numberPrint(text, unk108 + 1, -1);
    unk52D0->printf(1, text);
    numberPrint(text, unk108 + 2, -1);
    unk52D0->printf(2, text);
    setLineMdl();
    unk4C->unk2724[unk4C->unk7E4[unk54 + unk31F4[unk108]]] = false;
    unk523C[unk54]->setFrameVisible(0.0f);
    if (unk10C[unk54]->unk28 == 1) {
        unk5178->setFrameVisible(1.0f);
    } else {
        unk5178->setFrameVisible(0.0f);
    }
}

int tySealListTask::numberPrint(char* out, u32 value, int width) {
    char buffer[128];
    int digits;
    u32 place;
    int result;
    u32 i;
    u32 count;
    result = 0;
    place = 1;

    sprintf(out, "");
    digits = 0;

loop:
    if (value >= place) {
        u32 next = place * 10;
        result = sprintf(buffer, "%s%s", lbl_2_data_878[(value % next) / place], out);
        sprintf(out, "%s", buffer);
        place = next;
        digits++;
        goto loop;
    }

    if (digits < width) {
        count = width - digits;
        for (i = 0; i < count; i++) {
            result = sprintf(buffer, "%s%s", lbl_2_data_878[11], out);
            sprintf(out, "%s", buffer);
        }
    }

    return result;
}

void tySealListTask::drawSealPage() {
    if (unk310 && unk30C <= 2) {
        unk516C->setFrameVisible(0.0f);
    } else if (unk108 == 0) {
        unk516C->setFrameVisible(3.0f);
    } else if (unk310 && unk30C <= unk108 + 2) {
        unk516C->setFrameVisible(2.0f);
    } else {
        unk516C->setFrameVisible(1.0f);
    }

    u32 page, j, index;
    page = 0;
    index = 0;
    for (; page < 2; page++) {
        for (j = 0; j < unk4194[unk108 + page]; j++) {
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk51BC[index]->m_scnMdl);
            unk51BC[index]->setTrans(&unk314[index + unk31F4[unk108]]);
            if (unk4C->unk2724[unk4C->unk7E4[index + unk31F4[unk108]]]) {
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk523C[index]->m_scnMdl);
                unk523C[index]->setFrameVisible(1.0f);
                Vec3f pos;
                pos = unk314[index + unk31F4[unk108]];
                pos.m_y += unk10C[index]->unk52 / 10.0f;
                unk523C[index]->setTrans(&pos);
            }
            index++;
        }
    }
    for (u32 i = 0; i < 8; i++) {
        unk40->scene->Insert(unk40->scene->sceneItemsCount, unk519C[i]->m_scnMdl);
        unk519C[i]->setAnimName(&lbl_2_data_154C, false);
    }
    unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5198->m_scnMdl);
    unk5198->setAnimName(&lbl_2_data_15F4, true);
}

void tySealListTask::setLineMdl() {
    float offsets[8][3] = {
        {0.0f, 0.4f, 0.0f}, {0.4f, 0.4f, 0.0f}, {0.4f, 0.0f, 0.0f}, {0.4f, -0.4f, 0.0f},
        {0.0f, -0.4f, 0.0f}, {-0.4f, -0.4f, 0.0f}, {-0.4f, 0.0f, 0.0f}, {-0.4f, 0.4f, 0.0f}
    };
    Vec3f pos;
    for (u32 i = 0; i < 8; i++) {
        unk519C[i]->changeMaterialTex("lambert164", 0, &unk52D8[unk54]);
        pos.set(unk10C[unk54]->unk54 / 10.0f, unk10C[unk54]->unk56 / 10.0f, 1.0f);
        unk519C[i]->setObjScale(&pos);
        pos.set(offsets[i][0], offsets[i][1], offsets[i][2]);
        Vec3fAdd(&pos, &pos, &unk314[unk54 + unk31F4[unk108]]);
        unk519C[i]->setTrans(&pos);
    }
    pos = unk314[unk54 + unk31F4[unk108]];
    pos.m_y += unk10C[unk54]->unk52 / 10.0f;
    unk5198->setTrans(&pos);
    MuObject* selected = unk51BC[unk54];
    selected->m_scnMdl->SetPriorityDrawOpa(21);
    selected->m_scnMdl->SetPriorityDrawXlu(21);
}

void tySealListTask::clearSealPage() {
    int i;
    for (i = 6; i < 10; i++) {
        unk52C8->printf(i, "");
    }
    unk52D0->printf(1, "");
    unk52D0->printf(2, "");
    for (i = 0; i < 5; i++) {
        unk52BC[0]->Remove(unk517C[i]->m_scnMdl);
    }
    for (i = 0; i < 32; i++) {
        unk40->scene->Remove(unk51BC[i]->m_scnMdl);
        if (unk52D8[i].IsValid()) {
            gfHeapManager::free(unk52D8[i].ptr());
            unk52D8[i] = nw4r::g3d::ResFile();
        }
        unk40->scene->Remove(unk523C[i]->m_scnMdl);
    }
    for (i = 0; i < 8; i++) {
        unk40->scene->Remove(unk519C[i]->m_scnMdl);
    }
    unk40->scene->Remove(unk5198->m_scnMdl);
    unk52D0->printf(0, "");
    unk5414 = false;
}

void tySealListTask::loadPage() {
    char path[64];
    if (unk5414) {
        OSReport("load skip\n");
        return;
    }
    unk4C->getSealList(32, unk31F4[unk108], (void**)unk10C);
    u32 n = 0;
    u32 j;
    u32 k = 0;
    for (; n < 2; n++) {
        for (j = 0; j < unk4194[unk108 + n]; j++) {
            sprintf(path, "/toy/seal/%s", unk10C[k]->unk8);
            unk5394[k].readRequest(path, Heaps::MenuResource, 0, 0);
            unk5374[k] = false;
            k++;
        }
    }
    unk5414 = true;
}

// Places the next stickers on two pages. Each sticker starts right of the one before, moves up and left until it touches
// another outline, and starts a new row when it does not fit.
// Places the next stickers on two pages. Each one starts to the right of the one before and moves up and left until it touches
// the outline of another one; when it does not fit, it starts a new row at the left edge.
// MATCH-ONLY: a loop counter inside an anonymous struct takes the registers that the counter of an inlined function gets.
void tySealListTask::calcSetPage() {
    u32 begin;
    u32 first;
    u32 start = unk31F4[unk30C];
    u32 total = start;
    unk4C->getSealList(32, start, (void**)unk10C);
    u32 index = 0;
    for (u32 page = 0; page < 2; page++) {
        first = index;
        begin = index;
        tySealData* record = unk10C[index];
        unk18C[index].set(record->unk50 / 10.0f, unk515C - record->unk52 / 10.0f, unk5154);
        float left = record->unk60[0].m_x;
        for (u32 i = 1; i < record->unk5C; i++) {
            if (left > record->unk60[i].m_x) {
                left = record->unk60[i].m_x;
            }
        }
        unk18C[index].m_x -= record->unk50 / 10.0f + left;
        float top = record->unk60[0].m_y;
        for (u32 i = 1; i < record->unk5C; i++) {
            if (top < record->unk60[i].m_y) {
                top = record->unk60[i].m_y;
            }
        }
        unk18C[index].m_y += record->unk52 / 10.0f - top;
        Vec3f pos;
        Vec3f cursor;
        cursor.set(record->unk50 / 10.0f + unk18C[index].m_x, unk515C, 0.0f);
        float right = record->unk50 / 10.0f + unk18C[index].m_x;
        float bottom = unk18C[index].m_y - record->unk52 / 10.0f;
        for (u32 i = 0; i < record->unk5C; i++) {
            lbl_2_bss_40[index * 200 + i * 2] = unk18C[index].m_x + record->unk60[i].m_x;
            lbl_2_bss_40[index * 200 + i * 2 + 1] = unk18C[index].m_y + record->unk60[i].m_y;
        }
        index++;
        total++;
        u32 count = 0;
        while (true) {
            count++;
            if (total >= unk5160) {
                break;
            }
            record = unk10C[index];
            pos.set(cursor.m_x + record->unk50 / 10.0f + 3.0f, cursor.m_y - record->unk52 / 10.0f - 3.0f, unk5154);
            {
                Vec3f next = pos;
                next.m_y += 3.5f;
                goto test1;
            move1:
                pos.m_y = next.m_y;
                next.m_y += 3.5f;
            test1:
                bool inside = next.m_y <= unk515C - record->unk52 / 10.0f;
                if (inside) {
                    Vec2f outline[100];
                    struct {
                        u32 i;
                    } loop;
                    for (loop.i = 0; loop.i < record->unk5C; loop.i++) {
                        outline[loop.i].m_x = next.m_x + record->unk60[loop.i].m_x;
                        outline[loop.i].m_y = next.m_y + record->unk60[loop.i].m_y;
                    }
                    bool isFree;
                    for (u32 i = begin; i < index; i++) {
                        if (isPuttingOn(outline, record->unk5C, (Vec2f*)&lbl_2_bss_40[i * 200], unk10C[i]->unk5C, true)) {
                            isFree = false;
                            goto checked1;
                        }
                    }
                    isFree = true;
                checked1:
                    if (isFree) {
                        goto move1;
                    }
                }
            }
            {
                Vec3f next = pos;
                next.m_x -= 3.5f;
                goto test2;
            move2:
                pos.m_x = next.m_x;
                next.m_x -= 3.5f;
            test2:
                bool inside = next.m_x >= record->unk50 / 10.0f;
                if (inside) {
                    Vec2f outline[100];
                    struct {
                        u32 i;
                    } loop;
                    for (loop.i = 0; loop.i < record->unk5C; loop.i++) {
                        outline[loop.i].m_x = next.m_x + record->unk60[loop.i].m_x;
                        outline[loop.i].m_y = next.m_y + record->unk60[loop.i].m_y;
                    }
                    bool isFree;
                    for (u32 i = begin; i < index; i++) {
                        if (isPuttingOn(outline, record->unk5C, (Vec2f*)&lbl_2_bss_40[i * 200], unk10C[i]->unk5C, true)) {
                            isFree = false;
                            goto checked2;
                        }
                    }
                    isFree = true;
                checked2:
                    if (isFree) {
                        goto move2;
                    }
                }
            }
            float edge = record->unk60[0].m_x;
            for (u32 i = 1; i < record->unk5C; i++) {
                if (edge < record->unk60[i].m_x) {
                    edge = record->unk60[i].m_x;
                }
            }
            if (pos.m_x + edge >= unk5158) {
                pos.set(record->unk50 / 10.0f, bottom - record->unk52 / 10.0f - 3.0f, unk5154);
                float left = record->unk60[0].m_x;
                for (u32 i = 1; i < record->unk5C; i++) {
                    if (left > record->unk60[i].m_x) {
                        left = record->unk60[i].m_x;
                    }
                }
                pos.m_x -= record->unk50 / 10.0f + left;
                float top = record->unk60[0].m_y;
                for (u32 i = 1; i < record->unk5C; i++) {
                    if (top < record->unk60[i].m_y) {
                        top = record->unk60[i].m_y;
                    }
                }
                pos.m_y += record->unk52 / 10.0f - top;
                float low = record->unk60[0].m_y;
                for (u32 i = 1; i < record->unk5C; i++) {
                    if (low > record->unk60[i].m_y) {
                        low = record->unk60[i].m_y;
                    }
                }
                if (pos.m_y + low <= 0.0f) {
                    bool found;
                    {
                        Vec3f next = pos;
                        next.m_x += 3.5f;
                        goto test3;
                    move3:
                        Vec2f outline[100];
                        struct {
                            u32 i;
                        } loop;
                        for (loop.i = 0; loop.i < record->unk5C; loop.i++) {
                            outline[loop.i].m_x = next.m_x + record->unk60[loop.i].m_x;
                            outline[loop.i].m_y = next.m_y + record->unk60[loop.i].m_y;
                        }
                        bool isFree;
                        for (u32 i = begin; i < index; i++) {
                            if (isPuttingOn(outline, record->unk5C, (Vec2f*)&lbl_2_bss_40[i * 200], unk10C[i]->unk5C, true)) {
                                isFree = false;
                                goto checked3;
                            }
                        }
                        isFree = true;
                    checked3:
                        if (isFree) {
                            float low = record->unk60[0].m_y;
                            for (u32 i = 1; i < record->unk5C; i++) {
                                if (low > record->unk60[i].m_y) {
                                    low = record->unk60[i].m_y;
                                }
                            }
                            if (!(next.m_y + low <= 0.0f)) {
                                found = true;
                                goto searched;
                            }
                        }
                        next.m_x += 3.5f;
                    test3:
                        float edge = record->unk60[0].m_x;
                        for (u32 i = 1; i < record->unk5C; i++) {
                            if (edge < record->unk60[i].m_x) {
                                edge = record->unk60[i].m_x;
                            }
                        }
                        if (!(next.m_x + edge >= unk5158)) {
                            goto move3;
                        }
                        found = false;
                    }
                searched:
                    if (!found) {
                        break;
                    }
                }
                {
                    Vec3f next = pos;
                    next.m_y += 3.5f;
                    goto test4;
                move4:
                    pos.m_y = next.m_y;
                    next.m_y += 3.5f;
                test4:
                    bool inside = next.m_y <= unk515C - record->unk52 / 10.0f;
                    if (inside) {
                        Vec2f outline[100];
                        struct {
                            u32 i;
                        } loop;
                        for (loop.i = 0; loop.i < record->unk5C; loop.i++) {
                            outline[loop.i].m_x = next.m_x + record->unk60[loop.i].m_x;
                            outline[loop.i].m_y = next.m_y + record->unk60[loop.i].m_y;
                        }
                        bool isFree;
                        for (u32 i = begin; i < index; i++) {
                            if (isPuttingOn(outline, record->unk5C, (Vec2f*)&lbl_2_bss_40[i * 200], unk10C[i]->unk5C, true)) {
                                isFree = false;
                                goto checked4;
                            }
                        }
                        isFree = true;
                    checked4:
                        if (isFree) {
                            goto move4;
                        }
                    }
                }
                cursor.m_y = bottom;
            } else {
                float low = record->unk60[0].m_y;
                for (u32 i = 1; i < record->unk5C; i++) {
                    if (low > record->unk60[i].m_y) {
                        low = record->unk60[i].m_y;
                    }
                }
                if (pos.m_y + low <= 0.0f) {
                    break;
                }
            }
            cursor.m_x = pos.m_x + record->unk50 / 10.0f;
            if (right < cursor.m_x) {
                right = cursor.m_x;
            }
            if (bottom > pos.m_y - record->unk52 / 10.0f) {
                bottom = pos.m_y - record->unk52 / 10.0f;
            }
            unk18C[index].set(pos.m_x, pos.m_y, pos.m_z);
            for (u32 i = 0; i < record->unk5C; i++) {
                lbl_2_bss_40[index * 200 + i * 2] = unk18C[index].m_x + record->unk60[i].m_x;
                lbl_2_bss_40[index * 200 + i * 2 + 1] = unk18C[index].m_y + record->unk60[i].m_y;
            }
            index++;
            total++;
        }
        unk4194[unk30C] = count;
        OSReport("PageNum[%d]\n", count);
        OSReport("\n");
        float marginX = 0.0f;
        float marginY = 0.0f;
        if (right < unk5158) {
            marginX = (unk5158 - right) / 2.0f;
        }
        if (bottom > 0.0f) {
            marginY = bottom;
            marginY *= 0.5f;
        }
        for (u32 i = 0; i < count; i++) {
            unk314[start + i] = unk18C[first + i];
            unk314[start + i].m_x += marginX + (&unk5134)[page].m_left;
            unk314[start + i].m_y += (&unk5134)[page].m_up - unk515C - marginY;
        }
        start += count;
        unk30C++;
        unk31F4[unk30C] = start;
        if (unk5160 <= total) {
            break;
        }
    }
    if (unk5160 <= unk31F4[unk30C]) {
        unk310 = true;
    } else {
        unk310 = false;
    }
}

void tySealListTask::initMdlData() {
    u32 i;
    unk5168 = MuObject::create(&unk52D4, "MenSealBg_TopN", 0x10, NULL, Heaps::MenuInstance);
    unk516C = MuObject::create(&unk52D4, "MenSealPanel_TopN", 0x11, NULL, Heaps::MenuInstance);
    unk5170[0] = MuObject::create(&unk52D4, "MenSealPage1_TopN", 0x12, NULL, Heaps::MenuInstance);
    unk5170[1] = MuObject::create(&unk52D4, "MenSealPage2_TopN", 0x12, NULL, Heaps::MenuInstance);
    unk5178 = MuObject::create(&unk52D4, "MenSealRare_TopN", 0x13, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < 5; i++) {
        unk517C[i] = MuObject::create(&unk52D4, "InfStockface_TopN", 0x13, &unk5358, Heaps::MenuInstance);
    }
    unk5190 = MuObject::create(&unk52D4, "MenSealSel_TopN", 0x18, NULL, Heaps::MenuInstance);
    unk5194 = MuObject::create(&unk52D4, "MenSealSelcursor_TopN", 0x19, NULL, Heaps::MenuInstance);
    unk5198 = MuObject::create(&unk52D4, "MenSealCursor_TopN", 0x17, NULL, Heaps::MenuInstance);
    for (u32 i = 0; i < 8; i++) {
        unk519C[i] = MuObject::create(&unk52D4, "MenSealLine_TopN", 0x14, NULL, Heaps::MenuInstance);
    }
    for (u32 i = 0; i < 32; i++) {
        unk51BC[i] = MuObject::create(&unk52D4, "MenSealSeal_TopN", 0x13, NULL, Heaps::MenuInstance);
        unk523C[i] = MuObject::create(&unk52D4, "MenSealNew_TopN", 0x16, NULL, Heaps::MenuInstance);
    }

    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    int capacities[2] = {12, 1};
    int parents[2] = {1, 10};
    u32 size;
    for (u32 i = 0; i < 2; i++) {
        unk52BC[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, &size, capacities[i], unk5168_0[parents[i]]->m_scnMdl);
    }
    unk52BC[1]->PushBack(unk5194->m_scnMdl, "pos00");
    unk52BC[0]->PushBack(unk5178->m_scnMdl, "pos20");
    unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5168->m_scnMdl);
    unk40->scene->Insert(unk40->scene->sceneItemsCount, unk52BC[0]);
    unk40->scene->Insert(unk40->scene->sceneItemsCount, unk52BC[1]);

    unk5190->setAnimName(&lbl_2_data_13B0[0], false);
    unk5194->setAnimName(&lbl_2_data_13F8[1], false);
    unk5194->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    unk5194->setAnimName(&lbl_2_data_13F8[0], false);
    unk516C->setAnimName(&lbl_2_data_1438[4], false);
    unk516C->setUpdateRateFlg(0.0f, 0x17);
    unk5178->setAnimName(&lbl_2_data_15C8, false);
    unk5178->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    for (i = 0; i < 32; i++) {
        unk51BC[i]->setAnimName(&lbl_2_data_15A0, false);
        unk51BC[i]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    }
    for (i = 0; i < 32; i++) {
        unk523C[i]->setAnimName(&lbl_2_data_1510[1], false);
        unk523C[i]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        unk523C[i]->setAnimName(&lbl_2_data_1510[0], false);
    }
    for (i = 0; i < 5; i++) {
        unk517C[i]->setAnimName(&lbl_2_data_1578, false);
    }

    for (i = 0; i <= 5; i++) {
        unk52C8->attachScnMdlSimple(i, unk5194->m_sceneModel, i, 0.0625f);
        unk52C8->setAlignMode(i, MuMsg::Align_Center);
        unk52C8->setFontColor(i, 0, 0, 0, 0xFF);
        unk52C8->setFontWidthModeAuto(i);
        unk52C8->printIndex(i, i + 0x5C, NULL);
    }
    unk52C8->attachScnMdlSimple(6, unk516C->m_sceneModel, 1, 1.0f / 14.0f);
    unk52C8->setAlignMode(6, MuMsg::Align_Left);
    unk52C8->setFontColor(6, 0x16, 0x5B, 0x16, 0xFF);
    unk52C8->setFontWidthModeAuto(6);
    unk52C8->attachScnMdlSimple(7, unk516C->m_sceneModel, 2, 0.0625f);
    unk52C8->setAlignMode(7, MuMsg::Align_Left);
    unk52C8->setFontColor(7, 0x16, 0x5B, 0x16, 0xFF);
    unk52C8->setFontWidthModeAuto(7);
    unk52C8->attachScnMdlSimple(8, unk516C->m_sceneModel, 5, 0.0625f);
    unk52C8->setAlignMode(8, MuMsg::Align_Right);
    unk52C8->setFontColor(8, 0, 0, 0, 0xFF);
    unk52C8->setFontWidthModeAuto(8);
    unk52C8->attachScnMdlSimple(9, unk516C->m_sceneModel, 6, 0.0625f);
    unk52C8->setAlignMode(9, MuMsg::Align_Center);
    unk52C8->setFontColor(9, 0x2D, 0x3D, 0x2E, 0xFF);
    unk52C8->setFontWidthModeAuto(9);
    unk52D0->attachScnMdlSimple(0, unk516C->m_sceneModel, 0, 0.0625f);
    unk52D0->setAlignMode(0, MuMsg::Align_Right);
    unk52D0->setFontColor(0, 0xBE, 0x78, 0x5C, 0xFF);
    unk52D0->setFontType(0, 1);
    unk52D0->setFontWidthModeAuto(0);
    for (i = 1; i < 3; i++) {
        unk52D0->attachScnMdlSimple(i, unk516C->m_sceneModel, i + 2, 1.0f / 14.0f);
        unk52D0->setAlignMode(i, MuMsg::Align_Center);
        unk52D0->setFontColor(i, 0x94, 0x94, 0x94, 0xFF);
        unk52D0->setFontType(i, 1);
        unk52D0->setFontWidthModeAuto(i);
    }
}

void tySealListTask::ctrlSetup(gfPadStatus* output) {
    fn_800B9984(&unk60);
    output->m_buttonsPressedThisFrame2.bits |= unk60.m_trigger;
    output->m_buttonsCurrentFrame2.bits |= unk60.m_held;

    for (int i = 0; i < 8; ++i) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error < 0)
            continue;

        switch (status.m_controllerType) {
        case gfPadType::WIIMOTE:
            if (status.m_buttonsCurrentFrame2.bits & 0x400000) {
                output->m_buttonsCurrentFrame2.bits = 0;
                output->m_buttonsPressedThisFrame2.bits = 0;

                if (status.m_buttonsPressedThisFrame.bits & 0x200)
                    output->m_buttonsPressedThisFrame.bits ^= 0x200;

                if ((status.m_buttonsPressedThisFrame2.bits & 0x10000) ||
                    (status.m_buttonsPressedThisFrame2.bits & 1)) {
                    output->m_buttonsPressedThisFrame2.bits |= 0x40;
                } else if ((status.m_buttonsPressedThisFrame2.bits & 0x20000) ||
                           (status.m_buttonsPressedThisFrame2.bits & 2)) {
                    output->m_buttonsPressedThisFrame2.bits |= 0x20;
                }

                if ((status.m_buttonsCurrentFrame2.bits & 0x10000) ||
                    (status.m_buttonsCurrentFrame2.bits & 1)) {
                    output->m_buttonsCurrentFrame2.bits |= 0x40;
                } else if ((status.m_buttonsCurrentFrame2.bits & 0x20000) ||
                           (status.m_buttonsCurrentFrame2.bits & 2)) {
                    output->m_buttonsCurrentFrame2.bits |= 0x20;
                }
            }
            break;

        case gfPadType::NUNCHUK:
            if (status.m_buttonsCurrentFrame2.bits & 0x40000)
                output->m_buttonsPressedThisFrame2.bits &= ~0x400;

            if ((status.m_buttonsPressedThisFrame2.bits & 0x10000) ||
                (status.m_buttonsPressedThisFrame2.bits & 0x80000)) {
                output->m_buttonsPressedThisFrame2.bits |= 0x40;
            } else if ((status.m_buttonsPressedThisFrame2.bits & 0x20000) ||
                       (status.m_buttonsPressedThisFrame2.bits & 0x1000)) {
                output->m_buttonsPressedThisFrame2.bits |= 0x20;
            }

            if ((status.m_buttonsCurrentFrame2.bits & 0x10000) ||
                (status.m_buttonsCurrentFrame2.bits & 0x80000)) {
                output->m_buttonsCurrentFrame2.bits |= 0x40;
            } else if ((status.m_buttonsCurrentFrame2.bits & 0x20000) ||
                       (status.m_buttonsCurrentFrame2.bits & 0x1000)) {
                output->m_buttonsCurrentFrame2.bits |= 0x20;
            }
            break;
        }
    }
}

u32 tySealListTask::isSkipOff() {
    gfPadStatus status;
    if (unk5164 == 0) {
        return 0;
    }
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup(&status);
    int v = unk108;
    if (v == 0) {
        goto ret1;
    }
    if (unk310 != 0 && unk30C <= (unsigned)(v + 2)) {
    ret1:
        return 1;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x20) {
        return 0;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x40) {
        return 0;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x400) {
        return 0;
    }
    return (status.m_buttonsCurrentFrame2.bits & 0x800) == 0;
}

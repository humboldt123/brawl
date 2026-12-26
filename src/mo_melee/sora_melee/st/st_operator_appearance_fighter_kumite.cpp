#include <gf/gf_camera.h>
#include <gm/gm_global.h>
#include <st/operator/st_operator_appearance_fighter_kumite.h>
#include <st/stage.h>
#include <types.h>

stOperatorAppearanceFighterKumite::stOperatorAppearanceFighterKumite(u8 arg) {
    unk1B6 = arg;
    unk1B8 = 0;
    unk1B5 = false;
}

stOperatorAppearanceFighterKumite::~stOperatorAppearanceFighterKumite() { }

// The kumite appearance: with the fighters entered, the camera takes a shot of the middle of their start positions.
// TODO(wave10): 92%. The original keeps camera/melee/stage pointers in r28/r27/r26 and copies each ps_sel result through fmr.
void stOperatorAppearanceFighterKumite::startAppearance() {
    m_state = 6;
    if (unk1B6 != 0) {
        unk1B8 = 2;
    }
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee->m_meleeInitData.m_stageKind != 0x3D) {
        gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
        float minY = 999999.0f;
        float maxY = -999999.0f;
        float minX = minY;
        float maxX = maxY;
        bool found = false;
        if (camera == NULL) {
            return;
        }
        if (g_Stage != NULL) {
            unk70 = g_Stage->m_cameraParam1->m_48;
            for (int i = 0; i < 4; i++) {
                if (isEntryFighter(i)) {
                    g_Stage->getFighterStartPos(&m_startPos[i], melee->m_playersInitData[i].m_startPointIdx);
                    found = true;
                    minY = psMinInPlace(m_startPos[i].m_y, minY);
                    maxY = psMaxInPlace(m_startPos[i].m_y, maxY);
                    minX = psMinInPlace(m_startPos[i].m_x, minX);
                    maxX = psMaxInPlace(m_startPos[i].m_x, maxX);
                }
            }
        }
        if (found == true) {
            unk17C.set(minX + (maxX - minX) / 2.0f, minY + (maxY - minY) / 2.0f, 0.0f);
        } else {
            unk17C.m_x = 0.0f;
            unk17C.m_y = 0.0f;
            unk17C.m_z = 0.0f;
        }
        unk158.set(unk17C.m_x, unk17C.m_y, 0.0f);
        unk164.set(unk17C.m_x, unk17C.m_y + unk50.m_y, unk50.m_z);
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_centerPos.m_x = unk164.m_x;
        camera->m_centerPos.m_y = unk164.m_y;
        camera->m_centerPos.m_z = unk164.m_z;
        camera->m_targetPos.m_x = unk158.m_x;
        camera->m_targetPos.m_y = unk158.m_y;
        camera->m_targetPos.m_z = unk158.m_z;
        u16 flags = camera->unkFA.m_mask;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask = flags | 0x42;
        camera->m_fovScale = 1.0f;
        camera->unkD0 = unk70;
        camera->calc();
    }
    u16 stageKind = g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind;
    if (stageKind == 5 || stageKind == 8 || stageKind == 0xE) {
        g_GameGlobal->m_stageData->m_motionRatio = 0.1f;
    }
}

bool stOperatorAppearanceFighterKumite::isEnd() {
    return unk1B5;
}

// TODO: clean up, give variables real names
namespace jj_244974 {
extern "C" {
    extern void* g_GameGlobal;
    extern void* g_gfApplication;
    extern void* g_cmAIController;
    extern const float lbl_27_rodata_3EF8;
    int isJustGameFrame__10GameGlobalCFv(void*);
    int isEntryFighter__27stOperatorAppearanceFighterFi(void*, int);
    int fn_27_23AC10(void*);
    void resetInternalCameraParam__14cmAIControllerFv(void*);
    void render__17gfKeepFrameBufferFv(void*);
}

struct EntityBase {
    unsigned char pad[0x3C];
};

class Entity : public EntityBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int v25();
    virtual unsigned int v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
};

struct State {
    unsigned char pad00[0x40];
    unsigned char state;
    unsigned char pad41;
    unsigned char pad42;
    unsigned char flag43;
    unsigned char pad44[0x30];
    Entity* entities[7];
    Entity* unk90;
    unsigned char pad94[0x121];
    unsigned char flag1B5;
    unsigned char flag1B6;
    unsigned char pad1B7;
    int unk1B8;
};

struct GameGlobal {
    unsigned char pad[0x44];
    void* unk44;
};

struct FloatHolder {
    unsigned char pad[4];
    float value;
};

extern "C" void fn_27_244974(State* self) {
    if (self->flag43 != 0) return;
    if (isJustGameFrame__10GameGlobalCFv(g_GameGlobal) == 0) return;
    if (self->state == 0) return;
    if (self->state == 7) return;
    if (self->flag1B5 == 1) return;

    if (self->unk1B8 > 0) {
        self->unk1B8 = self->unk1B8 - 1;
        return;
    }

    for (int i = 0; i < 7; i++) {
        if (isEntryFighter__27stOperatorAppearanceFighterFi(self, i) == 0) continue;
        if (self->entities[i]->v26() == 1) continue;
        if (self->entities[i]->v25() == 0) return;
    }

    for (int j = 6; j >= 0; j--) {
        if (isEntryFighter__27stOperatorAppearanceFighterFi(self, j) == 0) continue;
        if (self->entities[j]->v26() == 1) continue;
        if (fn_27_23AC10(self->entities[j]) != 0) continue;
        self->entities[j]->v23();
        if (self->flag1B6 != 0) {
            self->entities[j]->v34();
        }
    }

    render__17gfKeepFrameBufferFv((char*)g_gfApplication + 0xD0);
    resetInternalCameraParam__14cmAIControllerFv(g_cmAIController);
    ((FloatHolder*)((GameGlobal*)g_GameGlobal)->unk44)->value = lbl_27_rodata_3EF8;
    self->flag1B5 = 1;
    if (self->unk90 != 0) {
        self->unk90->v24();
    }
    self->state = 7;
}
}


#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <gf/gf_3d_scene.h>
#include <gm/gm_global.h>
#include <if/if_adv_radar.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>
#include <GX.h>
#include <ad/ad_static_data.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_scnobj.h>
#include <nw4r/math/math_types.h>
#include <st_mariopast/nw4r_scnproc.h>
#include <stdio.h>
#include <string.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
IfAdvRadar* lbl_805A0348[2] = { 0 };

// HYPOTHESIS: the files of the radar. They lead the .data of the unit and no function that is left reads them: the original
// names them in a function that the linker dropped.
char lbl_8045D470[0x20] = "mcs:/info/adventure/radar.bin";
char lbl_8045D490[0x1C] = "/info/adventure/radar.brres";

IfAdvRadarData::IfAdvRadarData(void* arg1, void* arg2, void* arg3, void* arg4) {
    unk0 = arg3;
    nw4r::g3d::ResFile::Init(this);
    unk4 = arg1;
}

extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);

IfAdvRadar::IfAdvRadar(IfAdvRadarData* data, int mode) : unk0(data), unk3D4(0) {
    unk400 = 0.0f;
    unk404 = 0.0f;
    unk408_7 = mode;
    unk408_6 = 0;
    unk4.reset(fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::InfoInstance), NULL, 0xF3));
    createModel();
}

IfAdvRadar* IfAdvRadar::create(IfAdvRadarData* data, int mode) {
    if ((g_GameGlobal->m_advData->m_itemGenKind & 0xFF000000) != 0x2A000000 && mode == 0) {
        return NULL;
    }
    return lbl_805A0348[0] = new (Heaps::InfoInstance) IfAdvRadar(data, mode);
}

inline IfAdvRadar::~IfAdvRadar() {
    lbl_805A0348[0] = NULL;
}

void IfAdvRadar::destroy() {
    delete lbl_805A0348[0];
    lbl_805A0348[0] = NULL;
}

// The name of an animation. HYPOTHESIS: the original has functions for the names and the animations of a marker (their texts
// and method pointers lead the .data); their names are unknown, so the code is written out where it is used.
struct Name {
    char text[65];
};

// Sets the tables of the radar file up and makes the markers.
void IfAdvRadar::createModel() {
    // HYPOTHESIS: a table in the file: its offset, the size of an entry and the number of entries.
    struct Table {
        u32 m_offset;
        u32 m_stride;
        u32 m_num;
    };
    u8* file = static_cast<u8*>(static_cast<IfAdvRadarData*>(unk0)->unk4);
    unk3D4 = reinterpret_cast<u32>(file);
    if (file != NULL) {
        u32* offsets = reinterpret_cast<u32*>(file + 0x20);
        u8* base = file + 0x20;
        unk3D8 = reinterpret_cast<IfAdvRadarScale*>(base + offsets[0]);
        Table* table = reinterpret_cast<Table*>(base + offsets[1]);
        unk3DC.m_data = base + table->m_offset;
        unk3DC.m_stride = table->m_stride;
        unk3DC.m_num = table->m_num;
        table = reinterpret_cast<Table*>(base + offsets[2]);
        unk3E8.m_data = base + table->m_offset;
        unk3E8.m_stride = table->m_stride;
        unk3E8.m_num = table->m_num;
        table = reinterpret_cast<Table*>(base + offsets[3]);
        unk3F4.m_data = base + table->m_offset;
        unk3F4.m_stride = table->m_stride;
        unk3F4.m_num = table->m_num;
    }
    if (unk3D4 == 0) {
        return;
    }
    u32 roomNum = unk3DC.m_num < 40 ? unk3DC.m_num : 40;
    u32 pointNum = unk3E8.m_num < 160 ? unk3E8.m_num : 160;
    nw4r::g3d::ResFile resFile = *static_cast<nw4r::g3d::ResFile*>(unk0);
    for (u32 i = 0; i < 40; i++) {
        char mdlName[0x40];
        // MATCH-ONLY: the reference keeps the address of the text in a register of its own.
        const char* const& format = "PauseAdvRvl%04d_TopN";
        sprintf(mdlName, format, i);
        MuObject* object;
        if (!resFile.GetResMdl(mdlName).IsValid()) {
            object = NULL;
        } else {
            object = MuObject::create(&resFile, mdlName, i == 0 ? 1 : 2, NULL, static_cast<Heaps::HeapType>(0x2A));
        }
        unkC[i].reset(object);
    }
    for (u32 i = 0; i < 2; i++) {
        {
            char mdlName[0x40];
            // MATCH-ONLY: the reference keeps the address of the text in a register of its own.
            const char* const& format = "PauseAdvRvl%04d_TopN";
            sprintf(mdlName, format, 100);
            MuObject* object;
            if (!resFile.GetResMdl(mdlName).IsValid()) {
                object = NULL;
            } else {
                object = MuObject::create(&resFile, mdlName, 6, NULL, static_cast<Heaps::HeapType>(0x2A));
            }
            unkAC[i].reset(object);
        }
        MuObject* object = unkAC[i].get();
        // The name of the animation: the name of the model, the separator and the number (each step works on a copy).
        Name name;
        {
            const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
            const char* str = data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
            Name mdlName;
            mdlName.text[0] = '\0';
            strcat(mdlName.text, str);
            Name separated = mdlName;
            strcat(separated.text, "__");
            Name numbered = separated;
            s32 number = 0;
            char* end = numbered.text + strlen(numbered.text);
            sprintf(end, "%d", number);
            name = numbered;
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeNodeAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getNodeAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            bool (MuObject::*change)(const char*) = &MuObject::changeVisAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getVisAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeTexPatAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getTexPatAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeTexSrtAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getTexSrtAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            bool (MuObject::*change)(const char*) = &MuObject::changeClrAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getClrAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
    }
    for (u32 i = 0; i < roomNum; i++) {
        {
            char mdlName[0x40];
            // MATCH-ONLY: the reference keeps the address of the text in a register of its own.
            const char* const& format = "PauseAdvRvl%04d_TopN";
            sprintf(mdlName, format, 102);
            MuObject* object;
            if (!resFile.GetResMdl(mdlName).IsValid()) {
                object = NULL;
            } else {
                object = MuObject::create(&resFile, mdlName, 5, NULL, static_cast<Heaps::HeapType>(0x2A));
            }
            unkB4[i].reset(object);
        }
        MuObject* object = unkB4[i].get();
        // The name of the animation: the name of the model, the separator and the number (each step works on a copy).
        Name name;
        {
            const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
            const char* str = data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
            Name mdlName;
            mdlName.text[0] = '\0';
            strcat(mdlName.text, str);
            Name separated = mdlName;
            strcat(separated.text, "__");
            Name numbered = separated;
            s32 number = 0;
            char* end = numbered.text + strlen(numbered.text);
            sprintf(end, "%d", number);
            name = numbered;
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeNodeAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getNodeAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            bool (MuObject::*change)(const char*) = &MuObject::changeVisAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getVisAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeTexPatAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getTexPatAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            void (MuObject::*change)(const char*) = &MuObject::changeTexSrtAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getTexSrtAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
        {
            Name animName = name;
            bool (MuObject::*change)(const char*) = &MuObject::changeClrAnimNIf;
            const char* (MuObject::*get)() = &MuObject::getClrAnimName;
            const char* current = (object->*get)();
            if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                (object->*change)(animName.text);
            }
        }
    }
    for (u32 i = 0; i < pointNum; i++) {
        IfAdvRadarPoint* point = unk3E8[i];
        if (point->m_id != 0xFFFF) {
            int no = 101;
            if (point->unk3 == 0) {
                no = 50;
            }
            char mdlName[0x40];
            // MATCH-ONLY: the reference keeps the address of the text in a register of its own.
            const char* const& format = "PauseAdvRvl%04d_TopN";
            sprintf(mdlName, format, no);
            MuObject* object;
            if (!resFile.GetResMdl(mdlName).IsValid()) {
                object = NULL;
            } else {
                object = MuObject::create(&resFile, mdlName, no == 101 ? 4 : 3, NULL, static_cast<Heaps::HeapType>(0x2A));
            }
            unk154[i].reset(object);
        }
    }
    nw4r::g3d::ScnProc* proc = nw4r::g3d::ScnProc::Construct(gfHeapManager::getMEMAllocator(Heaps::InfoInstance), NULL, drawProc, false, true);
    unk8.reset(proc);
    proc->SetUserData(this);
    unk4->Insert(unk4->sceneItemsCount, static_cast<nw4r::g3d::ScnObj*>(unk8.get()));
    refresh();
}

// Shows the markers of the areas, rooms and points that are open.
void IfAdvRadar::refresh() {
    u32 steps[49] = {
        0x2A000101, 0x2A000102, 0x2A000103, 0x2A000104, 0x2A000201, 0x2A000202, 0x2A000203, 0x2A000204, 0x2A000205, 0x2A000301,
        0x2A000501, 0x2A000502, 0x2A000503, 0x2A000701, 0x2A000702, 0x2A000703, 0x2A000901, 0x2A000902, 0x2A000903, 0x2A000B01,
        0x2A000D01, 0x2A000D02, 0x2A000F01, 0x2A001101, 0x2A001102, 0x2A001103, 0x2A001301, 0x2A001302, 0x2A001501, 0x2A001503,
        0x2A001504, 0x2A001505, 0x2A001701, 0x2A001702, 0x2A001703, 0x2A001901, 0x2A001902, 0x2A001903, 0x2A001B01, 0x2A001B02,
        0x2A001B03, 0x2A001D02, 0x2A001F01, 0x2A001F02, 0x2A001F03, 0x2A002101, 0x2A002102, 0x2A002301, 0x2A002501,
    };
    if (unk3D4 == 0) {
        return;
    }
    u32 step = g_GameGlobal->m_advData->m_itemGenKind;
    unk408_6 = 0;
    for (u32 i = 0; i < 49; i++) {
        if (step == steps[i]) {
            Vec2f* origin = unk3F4[i];
            unk400 = origin->m_x;
            unk404 = origin->m_y;
            unk408_6 = 1;
            break;
        }
    }
    for (u32 i = 0; i < 40; i++) {
        if (unkC[i].get() != NULL) {
            u32 areaStep = steps[i + 9];
            u32 index = adventureStaticData::getStepIndex(areaStep);
            int bits = g_GameGlobal->m_advData->m_stepClearBits[index >> 3];
            int mask = 1 << (index & 7);
            bool visible = (bits & mask) != 0 || areaStep == 0x2A000301;
            nw4r::g3d::ScnMdl* model = unkC[i]->m_sceneModel;
            if (visible != (model->m_parent == unk4)) {
                if (visible) {
                    unk4->Insert(unk4->sceneItemsCount, model);
                } else {
                    unk4->Remove(model);
                }
            }
            if (visible) {
                MuObject* object = unkC[i].get();
                // The name of the animation: the name of the model, the separator and the number (each step works on a copy).
                Name name;
                {
                    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
                    const char* str = data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
                    Name mdlName;
                    mdlName.text[0] = '\0';
                    strcat(mdlName.text, str);
                    Name separated = mdlName;
                    strcat(separated.text, "__");
                    Name numbered = separated;
                    s32 number = areaStep == step ? 1 : 0;
                    char* end = numbered.text + strlen(numbered.text);
                    sprintf(end, "%d", number);
                    name = numbered;
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeNodeAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getNodeAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeTexPatAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getTexPatAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeTexSrtAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getTexSrtAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    bool (MuObject::*change)(const char*) = &MuObject::changeClrAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getClrAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
            }
        }
    }
    u32 roomNum = unk3DC.m_num < 40 ? unk3DC.m_num : 40;
    u32 pointNum = unk3E8.m_num < 160 ? unk3E8.m_num : 160;
    float depth = unk3D8->m_depth;
    bool isRoomShown = (g_GameGlobal->m_advData->m_globalFlags[902 / 32] & (1 << (902 % 32))) != 0
        || (g_GameGlobal->m_advData->m_globalFlags[933 / 32] & (1 << (933 % 32))) != 0;
    for (u32 i = 0; i < roomNum; i++) {
        if (unkB4[i].get() != NULL) {
            IfAdvRadarRoom* room = unk3DC[i];
            bool visible = isRoomShown && !(g_GameGlobal->m_advData->m_globalFlags[static_cast<u32>(room->m_flag) / 32] & (1 << (static_cast<u32>(room->m_flag) % 32)));
            nw4r::g3d::ScnMdl* model = unkB4[i]->m_sceneModel;
            if (visible != (model->m_parent == unk4)) {
                if (visible) {
                    unk4->Insert(unk4->sceneItemsCount, model);
                } else {
                    unk4->Remove(model);
                }
            }
            Vec3f pos(room->m_pos.m_x, room->m_pos.m_y, depth);
            unkB4[i]->setTrans(&pos);
        }
    }
    for (int i = 0; i < pointNum; i++) {
        if (unk154[i].get() != NULL) {
            IfAdvRadarPoint* point = unk3E8[i];
            int index = adventureStaticData::getStepIndex(point->m_step);
            bool isCleared = false;
            if (index >= 0) {
                u32 bit = index;
                int bits = g_GameGlobal->m_advData->m_stepClearBits[bit >> 3];
                int mask = 1 << (bit & 7);
                if (bits & mask) {
                    isCleared = true;
                }
            }
            point->m_flag80 = isCleared;
            IfAdvRadarPoint* next = unk3E8[i / 2 * 2 + 1];
            bool isJoined = next->m_id != 0xFFFF;
            bool isOpen = false;
            if (isJoined) {
                u32 flag = point->m_id;
                if (g_GameGlobal->m_advData->m_globalFlags[flag / 32] & (1 << (flag % 32))) {
                    isOpen = true;
                }
            }
            point->m_flag40 = isOpen;
            if (!isJoined && (g_GameGlobal->m_advData->m_globalFlags[static_cast<u32>(point->m_id) / 32] & (1 << (static_cast<u32>(point->m_id) % 32)))) {
                point->m_flag80 = 0;
            }
            if (point->unk2 != 0) {
                point->m_flag80 = point->m_flag40;
            }
            bool visible = point->m_flag80;
            nw4r::g3d::ScnMdl* model = unk154[i]->m_sceneModel;
            if (visible != (model->m_parent == unk4)) {
                if (visible) {
                    unk4->Insert(unk4->sceneItemsCount, model);
                } else {
                    unk4->Remove(model);
                }
            }
            Vec3f pos(point->m_pos.m_x, point->m_pos.m_y, depth);
            unk154[i]->setTrans(&pos);
            if (point->unk3 != 0) {
                MuObject* object = unk154[i].get();
                int no = point->unk3 == 1 ? 2 : 0;
                // The name of the animation: the name of the model, the separator and the number (each step works on a copy).
                Name name;
                {
                    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
                    const char* str = data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL;
                    Name mdlName;
                    mdlName.text[0] = '\0';
                    strcat(mdlName.text, str);
                    Name separated = mdlName;
                    strcat(separated.text, "__");
                    Name numbered = separated;
                    s32 number = no;
                    char* end = numbered.text + strlen(numbered.text);
                    sprintf(end, "%d", number);
                    name = numbered;
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeNodeAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getNodeAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    bool (MuObject::*change)(const char*) = &MuObject::changeVisAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getVisAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeTexPatAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getTexPatAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    void (MuObject::*change)(const char*) = &MuObject::changeTexSrtAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getTexSrtAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
                {
                    Name animName = name;
                    bool (MuObject::*change)(const char*) = &MuObject::changeClrAnimNIf;
                    const char* (MuObject::*get)() = &MuObject::getClrAnimName;
                    const char* current = (object->*get)();
                    if (current == NULL || (strcmp(animName.text, current) != 0 ? true : false)) {
                        (object->*change)(animName.text);
                    }
                }
            }
        }
    }
}

void IfAdvRadar::setPlayerPos(int player, Vec3f* pos) {
    if ((u32)player < 2) {
        Vec3f origin(unk400, unk404, 0.0f);
        Vec3f trans = origin + *pos * unk3D8->m_scale;
        trans.m_z = unk3D8->m_depth;
        unkAC[player]->setTrans(&trans);
    }
}

void IfAdvRadar::setPlayerNum(int count) {
    for (int player = 0; (u32)player < 2; ++player) {
        bool visible = player < count && unk408_6;
        nw4r::g3d::ScnMdl* model = unkAC[player]->m_sceneModel;
        if (visible != (model->m_parent == unk4)) {
            if (visible) {
                unk4->Insert(unk4->sceneItemsCount, model);
            } else {
                unk4->Remove(model);
            }
        }
    }
}

int IfAdvRadar::getStepType() {
    switch (g_GameGlobal->m_advData->m_itemGenKind & ~0xFF) {
    case 0x2A000100: return 2;
    case 0x2A000200: return 1;
    default: return 0;
    }
}

bool IfAdvRadar::isWarpRoomOpened(u32 room) {
    u32 index = adventureStaticData::getStepIndex(room | 0x2A000100);
    int bits = g_GameGlobal->m_advData->m_stepClearBits[index >> 3];
    int mask = 1 << (index & 7);
    return (bits & mask) != 0;
}

void IfAdvRadar::show() {
    nw4r::g3d::ScnGroup* group = g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4;
    if (unk4->m_parent != group) {
        refresh();
        group->Insert(group->sceneItemsCount, unk4);
    }
}

void IfAdvRadar::hide() {
    nw4r::g3d::ScnGroup* group = g_gfSceneRoot->unk38C[gfSceneRoot::Layer_Info].unk4;
    if (unk4->m_parent == group) {
        group->Remove(unk4);
    }
}

// HYPOTHESIS: the SDK header lacks GXGetLineWidth (the offset is a GXTexOffset).
extern "C" void GXGetLineWidth(u8* width, u32* offset);

void IfAdvRadar::draw() {
    if (unk3D4 == 0) {
        return;
    }
    nw4r::math::MTX34 mtx;
    reinterpret_cast<nw4r::g3d::ScnObj*>(unk8.get())->GetMtx(nw4r::g3d::ScnObj::MTX_VIEW, &mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetNumTexGens(0);
    GXSetNumChans(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, (GXTevMode)4);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    struct {
        u8 m_width;
        u32 m_offset;
    } line; // BYTES: one object (its place on the stack)
    GXGetLineWidth(&line.m_width, &line.m_offset);
    GXSetLineWidth(unk3D8->m_lineWidth, 0);
    float depth = unk3D8->m_depth;
    GXBegin(GX_LINES, GX_VTXFMT0, (u16)unk3E8.m_num);
    for (u32 i = 0; i < unk3E8.m_num; i += 2) {
        IfAdvRadarPoint* from = unk3E8[i];
        IfAdvRadarPoint* next = unk3E8[i + 1];
        Vec2f* pos = &from->m_pos;
        Vec2f to = next->m_id == 0xFF ? *pos : next->m_pos;
        if (!(from->m_flag40 && from->m_flag80 && next->m_flag80)) {
            to = *pos;
        }
        u32 color = unk3D8->m_color;
        GXPosition3f32(pos->m_x, pos->m_y, depth);
        GXColor1u32(color);
        GXPosition3f32(to.m_x, to.m_y, depth);
        GXColor1u32(color);
    }
    GXSetLineWidth(line.m_width, line.m_offset);
}

void IfAdvRadar::drawProc(nw4r::g3d::ScnProc* proc, bool) {
    static_cast<IfAdvRadar*>(proc->GetUserData())->draw();
}

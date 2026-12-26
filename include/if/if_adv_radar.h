#pragma once

#include <types.h>
#include <mu/mu_vc_trial.h>
#include <std/auto_ptr.h>

#include <mt/mt_vector.h>

class MuObject;
namespace nw4r { namespace g3d { class ScnGroup; class ScnProc; } }

class IfAdvRadarData {
public:
    IfAdvRadarData(void* arg1, void* arg2, void* arg3, void* arg4);

    void* unk0;
    void* unk4;
};

// HYPOTHESIS: the scale the map positions get and the depth of the markers.
struct IfAdvRadarScale {
    u8 unk0[4];
    u32 m_color;
    u8 m_lineWidth;
    u8 unk9[3];
    float m_scale;
    float m_depth;
};

// HYPOTHESIS: a room of the radar map (IfAdvRadar::unk3DC): the global flag that shows its marker, and
// the position of the marker.
struct IfAdvRadarRoom {
    u16 m_flag;
    u8 unk2[2];
    Vec2f m_pos;         // 0x04
};

// HYPOTHESIS: one point of the radar map lines (IfAdvRadar::unk3E8): the id, the position and flags (draw joins points
// that have the flags).
struct IfAdvRadarPoint {
    u16 m_id;            // 0x00 the global flag that opens the point (0xFFFF: none)
    u8 unk2;             // 0x02
    u8 unk3;             // 0x03 HYPOTHESIS: the kind of the marker (0: PauseAdvRvl0050, else PauseAdvRvl0101)
    u32 m_step;          // 0x04 the step the point stands for
    Vec2f m_pos;         // 0x08
    u8 unk10[4];
    bool m_flag80 : 1;   // 0x14
    bool m_flag40 : 1;
    u8 m_flags : 6;
};

// HYPOTHESIS: a table of the radar file; the size of an entry is in the file.
template <class T>
struct IfAdvRadarTable {
    u8* m_data;
    u32 m_stride;
    u32 m_num;

    IfAdvRadarTable() : m_data(NULL), m_stride(0), m_num(0) { }
    T* operator[](u32 i) const { return reinterpret_cast<T*>(m_data + m_stride * i); }
};

class IfAdvRadar {
public:
    IfAdvRadar(IfAdvRadarData* data, int mode);
    ~IfAdvRadar();
    static IfAdvRadar* create(IfAdvRadarData* data, int mode);
    static void destroy();
    void createModel();
    void refresh();
    void setPlayerNum(int count);
    static int getStepType();
    static bool isWarpRoomOpened(u32 room);
    void show();
    void hide();
    void setPlayerPos(int player, Vec3f* pos);
    // HYPOTHESIS: the name is from the map (IfAdvRadar::draw); it draws the map lines with GX.
    void draw();
    static void drawProc(nw4r::g3d::ScnProc* proc, bool opa);

    // HYPOTHESIS: fields follow constructor stores and player-model accesses.
    void* unk0;
    muG3dObjHolder<nw4r::g3d::ScnGroup> unk4;
    muG3dObjHolder<nw4r::g3d::G3dObj> unk8;
    std::auto_ptr<MuObject> unkC[40];
    std::auto_ptr<MuObject> unkAC[2];
    std::auto_ptr<MuObject> unkB4[40];
    std::auto_ptr<MuObject> unk154[160];
    u32 unk3D4;
    IfAdvRadarScale* unk3D8;
    IfAdvRadarTable<IfAdvRadarRoom> unk3DC;
    IfAdvRadarTable<IfAdvRadarPoint> unk3E8;
    IfAdvRadarTable<Vec2f> unk3F4; // HYPOTHESIS: the origin of the map of each step
    float unk400;
    float unk404;
    u8 unk408_7 : 1;
    u8 unk408_6 : 1;
    u8 unk408_0 : 6;
};

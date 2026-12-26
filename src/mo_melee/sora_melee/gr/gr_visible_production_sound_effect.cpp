#include <gr/gr_visible_production_sound_effect.h>
#include <types.h>

// HYPOTHESIS: two settings of the unit that no function reads any more (the original keeps them at the start of its data pool);
// their meaning is not known.
bool g_grVisibleProductionSoundEffectFlag = true;
int g_grVisibleProductionSoundEffectValue = 1;

#include <mt/mt_vector.h>
#include <snd/snd_3d_generator.h>
#include <revolution/OS/OSError.h>
// TODO: clean up, give variables real names
namespace jj_271170 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void __ct__14snd3DGeneratorFv(void*);
extern "C" unsigned char __vt__19grVisibleProduction[];
extern "C" unsigned char __vt__30grVisibleProductionSoundEffect[];

struct Vec3 {
    float x, y, z;

    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}

    Vec3& operator=(const Vec3& other) {
        ((unsigned int*)this)[0] = ((const unsigned int*)&other)[0];
        ((unsigned int*)this)[1] = ((const unsigned int*)&other)[1];
        ((unsigned int*)this)[2] = ((const unsigned int*)&other)[2];
        return *this;
    }
};

struct Input {
    unsigned int word;
    unsigned short half;
};

struct Obj {
    virtual void slot0();
    virtual void slot1();
    virtual void init();

    unsigned int field4;
    float field8;
    unsigned char fieldC, fieldD;
    unsigned short padE;
    int field10;
    Input input;
    Vec3 position;
    float field28;
    unsigned char field2C;
    unsigned char pad2D[3];
    unsigned char generator[8];
    int field38;
};

// HYPOTHESIS: this is the unit's create. The class form (new with the header's constructor) drops the store of the base
// vtable that the original keeps, so the function stays spelled out here.
extern "C" Obj* create__30grVisibleProductionSoundEffectFP9grGimmickPCQ29grGimmick16SimpleEffectData(int arg0, const Input* arg1) {
    Obj* obj = (Obj*)__nw__FUlQ25Heaps8HeapType(0x3C, 15);
    if (obj) {
        *(void**)obj = __vt__19grVisibleProduction;
        obj->field4 = 0;
        obj->field8 = 0.0f;
        obj->fieldC = 1;
        obj->fieldD = 0;
        *(void**)obj = __vt__30grVisibleProductionSoundEffect;
        obj->field10 = arg0;
        obj->input = *arg1;
        obj->position = Vec3(
            0.0f,
            0.0f,
            0.0f
        );
        obj->field28 = 0.0f;
        obj->field2C = 0;
        __ct__14snd3DGeneratorFv(obj->generator);
        obj->field38 = -1;
        obj->init();
    }
    return obj;
}
}

void grVisibleProductionSoundEffect::initialize() { }

void grVisibleProductionSoundEffect::remove() { }

void grVisibleProductionSoundEffect::productFlowStandby() { }

void grVisibleProductionSoundEffect::productFlowStart() {
    m_frame = 0.0f;
    m_started = false;
    m_soundHandle = -1;
    setState(VisibleProduction_Executing);
}

// Asks for the sound at the start frame and lets it follow the "sound_effect_node" of the ground until it is over.
void grVisibleProductionSoundEffect::productFlowProducing(float deltaFrame) {
    if (!m_started) {
        if (m_frame >= m_startFrame) {
            m_soundHandle = m_generator.prepareSE(m_soundId, -1);
            if (m_soundHandle < 0) {
                // "The SE has an invalid ID assigned. ID = %d"
                OSReport("\x82\x72\x82\x64\x82\xc9\x96\xb3\x8c\xf8\x82\xcc\x82\x68\x82\x63\x82\xaa\x90\x55\x82\xe7\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81" "BID = %d\n", m_soundId);
                setState(VisibleProduction_Finished);
            }
            if (!m_ground->getNodePosition(&m_pos, 0, "sound_effect_node")) {
                m_ground->getNodePosition(&m_pos, 0, u32(0));
            }
            m_generator.setPos(&m_pos);
            if (m_soundHandle >= 0) {
                m_generator.startSE(m_soundHandle, 0);
            }
            m_visiblePermission = true;
            m_started = true;
        } else {
            m_frame += deltaFrame;
        }
    } else if (!m_generator.isPlay(m_soundHandle)) {
        setState(VisibleProduction_Finished);
    } else {
        if (!m_ground->getNodePosition(&m_pos, 0, "sound_effect_node")) {
            m_ground->getNodePosition(&m_pos, 0, u32(0));
        }
        m_generator.setPos(&m_pos);
    }
}

void grVisibleProductionSoundEffect::productFlowEnd() { }

void grVisibleProductionSoundEffect::setForcedEnding() { }

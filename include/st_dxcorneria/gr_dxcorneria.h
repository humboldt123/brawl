#pragma once

#include <StaticAssert.h>
#include <gr/gr_madein.h>
#include <types.h>

// One ground object of the Corneria stage. The first create() argument is the model index: 0 the terrain, 1 the
// Great Fox, 3 the Arwing, 4 the Wolfen, 5/6 the two motions an Arwing flies, 7 the mesh of an Arwing beam, 8 the mesh
// of a Great Fox shot, 9 a hit box, 0xA the base the Pokemon Trainer stands on (see stDxCorneria::createObj).
class grDxCorneria : public grMadein {
public:
    grDxCorneria(const char* taskName) : grMadein(taskName) { setupMelee(); }
    virtual ~grDxCorneria();

    static grDxCorneria* create(int mdlIndex, const char* tgtNodeName, const char* taskName);
};

// The hit box of a beam: it only counts as a hit for the team that last touched the beam.
class grDxCorneriaBeam : public grMadein {
public:
    float m_scale;      // 0x1A4
    float m_angle;      // 0x1A8
    bool m_reflected;   // 0x1AC: a fighter reflected the beam
    bool m_hit;         // 0x1AD
    bool m_reflectable; // 0x1AE
    char _1AF;

    grDxCorneriaBeam(const char* taskName) : grMadein(taskName) {
        setupMelee();
        m_scale = 1.0f;
        m_angle = 0.0f;
        m_reflected = false;
        m_hit = false;
        m_reflectable = true;
    }
    virtual ~grDxCorneriaBeam();

    virtual void onInflict(const soCollisionLog* collisionLog, u32 flags, float power);
    void resetBeam();

    static grDxCorneriaBeam* create(int mdlIndex, const char* tgtNodeName, const char* taskName);
};
static_assert(sizeof(grDxCorneriaBeam) == 0x1B0, "Class is wrong size!");

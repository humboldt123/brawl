#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>

#ifdef GF_APPLICATION_LAYOUT
class gfKeepFrameBuffer;
extern gfKeepFrameBuffer* lbl_805A0008;
#endif

class gfKeepFrameBuffer {
    bool m_isActive : 1;
    bool m_needsUpdate : 1;
public:
#ifdef GF_APPLICATION_LAYOUT
    gfKeepFrameBuffer() : m_isActive(false), m_needsUpdate(false) { lbl_805A0008 = this; }
#endif
    bool isActive() const { return m_isActive; }
    void endKeepScreen();
    void startKeepScreen();
    void render();
    void update();
};
static_assert(sizeof(gfKeepFrameBuffer) == 1, "Class is the wrong size!");

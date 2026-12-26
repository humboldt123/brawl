#include <st_mariopast/gr_mariopast.h>

grMarioPast::grMarioPast(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    unk154 = 0.0f;
    setupMelee();
}

grMarioPast::~grMarioPast() {
}

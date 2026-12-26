#define WN_BUILD_DATA_INLINE_QUERIES
#include <wn/pikmin/wn_pikmin_pikmin_module_accesser_build_data.h>
#include <types.h>

wnPikminPikminModuleAccesserBuildData::wnPikminPikminModuleAccesserBuildData(
    s32 kind, const void* data, Heaps::HeapType instHeap, Heaps::HeapType nwModelInstHeap,
    Heaps::HeapType nwMotionInstHeap, u8 resGroupNo, const void* animCmdData, s32 unk10, soParamAccesser* paramAccesser,
    s32 unk34, s32 unk38, s32 unk3C) :
    wnModuleAccesserBuildData(kind, data, instHeap, nwModelInstHeap, nwMotionInstHeap, resGroupNo, unk10, paramAccesser,
                              0, 0, 0, 0, unk34, unk38, unk3C),
    m_animCmdData(animCmdData) { }

void* wnPikminPikminModuleAccesserBuildData::getAnimCmdData(u32 eventThread, s32 p2) const {
    if (p2 == 1) {
        switch (eventThread) {
        case 0:
            return const_cast<void*>(m_animCmdData);
        }
    }
    return wnModuleAccesserBuildData::getAnimCmdData(eventThread, p2);
}

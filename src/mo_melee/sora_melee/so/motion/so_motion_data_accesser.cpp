#define SO_MOTION_MODULE_IMPL_UNIT
#include <so/motion/so_motion_data_accesser.h>
#include <so/so_array.h>
#include <so/so_common_data_accesser.h>

// The motion of index -1.
static const soMotionData g_nullMotionData = { 0, "NONE" };

soMotionDataAccesser::soMotionDataAccesser(soArrayFixed<const soMotionData>* data)
    : unk0(data), unk4(0) {
}

soMotionDataAccesser::~soMotionDataAccesser() {
}

void soMotionDataAccesser::setData(soSet<const soMotionData>* data) {
    soArrayContractibleTable<const soMotionData>& table =
        dynamic_cast<soArrayContractibleTable<const soMotionData>&>(*unk0);
    if (data == nullptr) {
        table.clear();
    } else {
        const soMotionData* elements = data->elements();
        s32 count = data->size();
        table = soArrayContractibleTable<const soMotionData>(elements, count);
    }
}

const soMotionData& soMotionDataAccesser::get(s32 index, bool useOffset) {
    if (index == -1) {
        return g_nullMotionData;
    }
    if (useOffset == true) {
        return unk0->at(index + unk4);
    }
    return unk0->at(index);
}

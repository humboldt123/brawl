#define SO_ITEM_SEARCH_IMPL_UNIT
#define SO_AREA_MODULE_IMPL_FULL
#include <so/area/so_area_module_impl.h>
#include <so/item/so_item_search_impl.h>
#include <so/so_module_accesser.h>
#include <types.h>

// The common item search of the item manage module: the closest item area touching the owner's item search area, of the
// sizes the mask allows. The result is the item's area id and its size (0 small, 1 large).
// HYPOTHESIS: area contact kinds 0x12 and 0x13 are the small and large item areas (mask bits 1 and 2).
bool soItemSearchImpl::search(int* result, u32 mask, soModuleAccesser* moduleAccesser) {
    int count = moduleAccesser->getAreaModule().getAreaContactCount(-1);
    if (count > 0) {
        float best = 3.4028235e38f;
        const soAreaContactLog* found = NULL;
        for (int i = 0; i < count; i++) {
            const soAreaContactLog* contact = moduleAccesser->getAreaModule().getAreaContactLog(-1, i);
            if (contact->m_category == soAreaData::Category_Item) {
                if (contact->unkD == 0x12 && (mask & 1)) {
                    float distance = contact->unk10 * contact->unk10 + contact->unk14 * contact->unk14;
                    if (distance < best) {
                        found = contact;
                        best = distance;
                    }
                } else if (contact->unkD == 0x13 && (mask & 2)) {
                    float distance = contact->unk10 * contact->unk10 + contact->unk14 * contact->unk14;
                    if (distance < best) {
                        found = contact;
                        best = distance;
                    }
                }
            }
        }
        if (found) {
            if (found->unkD == 0x12) {
                result[1] = 0;
            } else if (found->unkD == 0x13) {
                result[1] = 1;
            }
            result[0] = found->m_areaId;
            return true;
        }
    }
    return false;
}

soItemSearchImpl::~soItemSearchImpl() { }

// The search the item manage module of every fighter is built with (ft_module_builders.h).
soItemSearchImpl g_soItemManageNullA;

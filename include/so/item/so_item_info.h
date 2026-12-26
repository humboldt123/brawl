#pragma once

#include <StaticAssert.h>
#include <it/it_archive.h>
#include <types.h>

struct soItemInfo {
    itKind m_kind;
    BaseItem* m_item;
    itParam::TraitFlag m_trait;
    itParam::SizeKind m_size;
    bool m_isVisible : 1;
    bool m_isHoldAnim : 1;
#ifdef SO_ITEM_INFO_BYTE_ATTACH_GROUP
    // BYTES: written in one byte together with the two flags (an enum bit-field is accessed word-wise).
    u8 m_attachGroup : 6;
#else
    itParam::AttachGroup m_attachGroup : 6;
#endif
#ifndef SO_ITEM_INFO_NO_PADDING
    char _0x11[3];
#endif
};
static_assert(sizeof(soItemInfo) == 0x14, "Class is wrong size!");

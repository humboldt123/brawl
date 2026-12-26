#pragma once
// SHADOW of BrawlHeaders so/resource/so_resource_id_accesser.h (-I include comes first): the base destructor can be a
// weak copy of the unit (SO_BUILDER_HELPERS_WEAK); otherwise identical.

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soResourceIdAccesser : public soNullable {
public:
    soResourceIdAccesser(bool isNull) : soNullable(isNull) { }
#if defined(SO_BUILDER_HELPERS_WEAK) || defined(FT_LINK_ORDER)
    // BYTES: soResourceIdAccesserImpl's destructor calls this one, a weak copy of the Enemy unit (the fighter units
    // define it in their .cpp).
    virtual ~soResourceIdAccesser() __attribute__((never_inline)) { }
#elif defined(WN_SIMPLE_UNIT) || defined(IT_RESOURCE_ACCESSER_DTOR_INLINE)
    virtual ~soResourceIdAccesser() { }
#else
    virtual ~soResourceIdAccesser() = 0;
#endif
    virtual void setResIdPacked(u32 id) { }
    virtual void setAnmResId(u32 id) { }
    virtual void setMdlResId(u32 id) { }
    virtual void setTexResId(u32 id) { }
#ifdef SO_RESOURCE_ID_INDEX_ARG_U32
    // MATCH-ONLY (Weapon::attachInstance): the weapon passes its 32-bit index arguments on without narrowing them.
    virtual void setMdlResIndex(u32 idx) { }
    virtual void setTexResIndex(u32 idx) { }
#else
    virtual void setMdlResIndex(u16 idx) { }
    virtual void setTexResIndex(u16 idx) { }
#endif
    virtual u32 getTexResId() = 0;
    virtual u32 getTexResIndex() { return 0; }
    virtual u32 getMdlResId() const = 0;
    virtual u32 getMdlResIndex() { return 0; }
    virtual u32 getAnmResId() const = 0;
    virtual u32 getBinResId() const = 0;
    virtual u32 getArchiveId() const = 0;
    virtual u32 getEtcResId() const = 0;
    virtual u32 getMdlArchiveId() = 0;
    virtual u32 getTexArchiveId() = 0;
    virtual u32 getAnmArchiveId() const = 0;
    virtual u32 getEtcArchiveId() const = 0;
    virtual u32 getBinArchiveId() = 0;
};
static_assert(sizeof(soResourceIdAccesser) == 0x8, "Class is the wrong size!");

class soResourceIdAccesserImpl : public soResourceIdAccesser {
    u32 m_mdlResId;
    u32 m_texResId;
    u32 m_anmResId;
    u16 m_mdlResIndex;
    u16 m_texResIndex;
public:
    soResourceIdAccesserImpl(u32 mdlId, u32 texId, u32 anmId) :
        soResourceIdAccesser(false),
        m_mdlResId(mdlId),
        m_texResId(texId),
        m_anmResId(anmId),
        m_mdlResIndex(0),
        m_texResIndex(0) { }
    virtual ~soResourceIdAccesserImpl() { }
    virtual void setResIdPacked(u32 id) {
        m_anmResId = id;
        m_texResId = id;
        m_mdlResId = id;
    }
    virtual void setAnmResId(u32 id) { m_anmResId = id; }
    virtual void setMdlResId(u32 id) { m_mdlResId = id; }
    virtual void setTexResId(u32 id) { m_texResId = id; }
#ifdef SO_RESOURCE_ID_INDEX_ARG_U32
    virtual void setMdlResIndex(u32 idx) { m_mdlResIndex = idx; }
    virtual void setTexResIndex(u32 idx) { m_texResIndex = idx; }
#else
    virtual void setMdlResIndex(u16 idx) { m_mdlResIndex = idx; }
    virtual void setTexResIndex(u16 idx) { m_texResIndex = idx; }
#endif
    virtual u32 getTexResId() { return m_texResId; }
    virtual u32 getTexResIndex() { return m_texResIndex; }
    virtual u32 getMdlResId() const { return m_mdlResId; }
    virtual u32 getMdlResIndex() { return m_mdlResIndex; }
    virtual u32 getAnmResId() const { return m_anmResId; }
    virtual u32 getBinResId() const { return m_anmResId; }
    virtual u32 getEtcResId() const { return m_anmResId; }
    virtual u32 getMdlArchiveId() { return getArchiveId(); }
    virtual u32 getTexArchiveId() { return getArchiveId(); }
    virtual u32 getAnmArchiveId() const { return getArchiveId(); }
    virtual u32 getEtcArchiveId() const { return getArchiveId(); }
    virtual u32 getArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getBinArchiveId() { return getArchiveId(); }
};
static_assert(sizeof(soResourceIdAccesserImpl) == 0x18, "Class is the wrong size!");

class soResourceIdAccesserNull : public soResourceIdAccesser {
public:
    soResourceIdAccesserNull() : soResourceIdAccesser(true) { }
    virtual ~soResourceIdAccesserNull() { }
    virtual u32 getTexResId() { return 0xFFFF; }
    virtual u32 getMdlResId() const { return 0xFFFF; }
    virtual u32 getAnmResId() const { return 0xFFFF; }
    virtual u32 getBinResId() const { return 0xFFFF; }
    virtual u32 getEtcResId() const { return 0xFFFF; }
    virtual u32 getArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getMdlArchiveId() { return 0xFFFFFFFF; }
    virtual u32 getTexArchiveId() { return 0xFFFFFFFF; }
    virtual u32 getAnmArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getEtcArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getBinArchiveId() { return 0xFFFFFFFF; }
};
static_assert(sizeof(soResourceIdAccesserNull) == 0x8, "Class is the wrong size!");

extern soResourceIdAccesserNull g_soResourceIdAccesserNull;

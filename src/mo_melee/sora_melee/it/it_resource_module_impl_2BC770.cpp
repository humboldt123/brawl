#define IT_RESOURCE_MODULE_REF_BASE
#include <it/it_archive.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_resource_module_impl.h>
#include <types.h>

itResourceModuleImpl::~itResourceModuleImpl() { }

void itResourceModuleImpl::reset(itArchive* archive, u8 group) {
    setGroupNo(group, 0xff);
    soResourceModule* impl = &unkC;
    itResourceIdAccesserImpl& accesser = dynamic_cast<itResourceIdAccesserImpl&>(*impl->getResourceIdAccesser());
    unk2C = static_cast<itResourceModuleAllParam*>(archive->getAllParam(accesser.getItKind(), accesser.getArchiveId()));
    unk30 = unk2C->first;
    unk34 = NULL;
    int kind = accesser.getItKind();
    if (unk2C != NULL) {
        unk34 = static_cast<itResourceModuleParam34*>(unk2C->table[kind]);
    }
    if (unk34 != NULL) {
        unk38 = unk34->unkE8;
    }
}

void* soResourceModuleRef::getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex) {
    u32 prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    void* file = unk24->getFile(resId, nodeType, fileIndex);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

void* soResourceModuleRef::getBinFile(u32 binResId, u16 fileIndex, s32 archiveId) {
    u32 prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    if (binResId == 0xffff) {
        soResourceModule* impl = &unkC;
        binResId = impl->getResourceIdAccesser()->getBinResId();
    }
    void* file = unk24->getBinFile(binResId, fileIndex, archiveId);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

nw4r::g3d::ResFile soResourceModuleRef::getAnmFile(u16 fileIndex, u32 anmResId, u32 p3) {
    u32 const& prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    if (anmResId == 0xffff) {
        soResourceModule* impl = &unkC;
        anmResId = impl->getResourceIdAccesser()->getAnmResId();
    }
    if (unk24 != &unkC) {
        p3 = 1;
    }
    nw4r::g3d::ResFile file = unk24->getAnmFile(fileIndex, anmResId, p3);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

nw4r::g3d::ResFile soResourceModuleRef::getMdlFile(u16 fileIndex, u32 mdlResId) {
    u32 const& prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    if (mdlResId == 0xffff) {
        soResourceModule* impl = &unkC;
        mdlResId = impl->getResourceIdAccesser()->getMdlResId();
    }
    nw4r::g3d::ResFile file = unk24->getMdlFile(fileIndex, mdlResId);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

nw4r::g3d::ResFile soResourceModuleRef::getTexFile(u16 fileIndex, u32 texResId) {
    u32 const& prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    if (texResId == 0xffff) {
        soResourceModule* impl = &unkC;
        texResId = impl->getResourceIdAccesser()->getTexResId();
    }
    nw4r::g3d::ResFile file = unk24->getTexFile(fileIndex, texResId);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

#include <types.h>
#include <revolution/DWC/dwc_memfunc.h>

static DWCAlloc sDWCAlloc;
static DWCFree sDWCFree;

typedef struct DWCAllocationHeader {
    u32 magic;
    u32 size;
    u8 reserved[24];
} DWCAllocationHeader;

void DWCi_SetMemFunc(DWCAlloc alloc, DWCFree free) {
    sDWCAlloc = alloc;
    sDWCFree = free;
}

void* DWC_Alloc(int kind, u32 size) {
    void* result;
    DWCAllocationHeader* header = (DWCAllocationHeader*)sDWCAlloc(kind, size + 32, 32);
    if (header == NULL) {
        result = NULL;
    } else {
        header->magic = 0x4457434D;
        header->size = size;
        result = header + 1;
    }
    return result;
}

void* DWC_AllocEx(int kind, u32 size, int alignment) {
    DWCAllocationHeader* header = (DWCAllocationHeader*)sDWCAlloc(kind, size + 32, alignment);
    if (header == NULL) return NULL;
    header->magic = 0x4457434D;
    header->size = size;
    return header + 1;
}

void DWC_Free(int kind, void* allocation, int size) {
    if (allocation == NULL) return;
    sDWCFree(kind, (DWCAllocationHeader*)allocation - 1, size);
}

extern void DWCi_Np_CPUCopyFast(void* destination, const void* source, u32 size);

void* DWCi_GsMalloc(u32 size) { return DWC_Alloc(9, size); }

static inline void* DWC_Realloc(int kind, void* allocation, u32 size) {
    void* replacement = DWC_Alloc(kind, size);
    if (replacement == NULL) {
        return NULL;
    }
    if (allocation != NULL) {
        DWCAllocationHeader* header = (DWCAllocationHeader*)allocation - 1;
        u32 previousSize = header->size;
        DWCi_Np_CPUCopyFast(replacement, allocation, previousSize > size ? size : previousSize);
        DWC_Free(kind, allocation, previousSize);
    }
    return replacement;
}

void* DWCi_GsRealloc(void* allocation, u32 size) { return DWC_Realloc(9, allocation, size); }

void DWCi_GsFree(void* allocation) { DWC_Free(9, allocation, 0); }
void* DWCi_GsMemalign(int alignment, u32 size) { return DWC_AllocEx(9, size, alignment); }

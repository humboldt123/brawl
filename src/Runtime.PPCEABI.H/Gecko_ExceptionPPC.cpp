#include "NMWException.h"

#define MAXFRAGMENTS 1

#define EXACTION_ENDBIT 0x80
#define EXACTION_MASK 0x7F

typedef unsigned char exaction_type;

#define EXACTION_ENDOFLIST 0
#define EXACTION_BRANCH 1
#define EXACTION_DESTROYLOCAL 2
#define EXACTION_DESTROYLOCALCOND 3
#define EXACTION_DESTROYLOCALPOINTER 4
#define EXACTION_DESTROYLOCALARRAY 5
#define EXACTION_DESTROYBASE 6
#define EXACTION_DESTROYMEMBER 7
#define EXACTION_DESTROYMEMBERCOND 8
#define EXACTION_DESTROYMEMBERARRAY 9
#define EXACTION_DELETEPOINTER 10
#define EXACTION_DELETEPOINTERCOND 11
#define EXACTION_CATCHBLOCK 12
#define EXACTION_ACTIVECATCHBLOCK 13
#define EXACTION_TERMINATE 14
#define EXACTION_SPECIFICATION 15
#define EXACTION_CATCHBLOCK_32 16

typedef struct ex_branch {
    exaction_type action;
    unsigned char unused;
    unsigned short target;
} ex_branch;

typedef struct ex_destroylocal {
    exaction_type action;
    unsigned char unused;
    short local;
    void* dtor;
} ex_destroylocal;

typedef struct ex_destroylocalcond {
    exaction_type action;
    unsigned char regcond;
    short cond;
    short local;
    void* dtor;
} ex_destroylocalcond;

typedef struct ex_destroylocalpointer {
    exaction_type action;
    unsigned char regpointer;
    short pointer;
    void* dtor;
} ex_destroylocalpointer;

typedef struct ex_destroylocalarray {
    exaction_type action;
    unsigned char unused;
    short localarray;
    unsigned short elements;
    unsigned short element_size;
    void* dtor;
} ex_destroylocalarray;

typedef struct ex_destroymember {
    exaction_type action;
    unsigned char regpointer;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroymember;

typedef struct ex_destroymembercond {
    exaction_type action;
    unsigned char regcond;
    short cond;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroymembercond;

typedef struct ex_destroymemberarray {
    exaction_type action;
    unsigned char regpointer;
    short objectptr;
    long offset;
    long elements;
    long element_size;
    void* dtor;
} ex_destroymemberarray;

typedef struct ex_deletepointer {
    exaction_type action;
    unsigned char regpointer;
    short objectptr;
    void* deletefunc;
} ex_deletepointer;

typedef struct ex_deletepointercond {
    exaction_type action;
    unsigned char regcond;
    short cond;
    short objectptr;
    void* deletefunc;
} ex_deletepointercond;

typedef struct ex_catchblock {
    exaction_type action;
    unsigned char unused;
    char* catch_type;
    unsigned short catch_pcoffset;
    short cinfo_ref;
} ex_catchblock;

typedef struct ex_catchblock_32 {
    exaction_type action;
    unsigned char unused;
    char* catch_type;
    long catch_pcoffset;
    long cinfo_ref;
} ex_catchblock_32;

typedef struct ex_activecatchblock {
    exaction_type action;
    unsigned char unused;
    short cinfo_ref;
} ex_activecatchblock;

typedef struct ex_specification {
    exaction_type action;
    unsigned char unused;
    unsigned short specs;
    long pcoffset;
    long cinfo_ref;
    char* spec[];
} ex_specification;

#define EXL_GET_REGCOND(x) ((x) >> 7)
#define EXL_GET_REGPOINTER(x) (((x) >> 6) & 1)
#define EXL_GET_REGCOND_BIT(x) (((x) >> 7) & 1)

typedef struct ExceptionRangeSmall {
    unsigned short start;
    unsigned short end;
    unsigned short action;
} ExceptionRangeSmall;

typedef struct ExceptionTableSmall {
    unsigned short et_field;
    ExceptionRangeSmall ranges[0];
} ExceptionTableSmall;

typedef struct ExceptionRangeLarge {
    unsigned long start;
    unsigned short size;
    unsigned short action;
} ExceptionRangeLarge;

typedef struct ExceptionTableLarge {
    unsigned short et_field;
    unsigned short et_field2;
    ExceptionRangeLarge ranges[0];
} ExceptionTableLarge;

typedef struct ExceptionTableIndex {
    unsigned long functionoffset;
    unsigned long eti_field;
    unsigned long exceptionoffset;
} ExceptionTableIndex;

#define ETI_GetDirectStore(field) (((field) >> 31) & 1)
#define ETI_GetFunctionSize(field) ((field) & 0x7FFFFFFF)

#define ET_GetSavedGPRs(field) ((field) >> 11)
#define ET_GetSavedFPRs(field) (((field) >> 6) & 0x1F)
#define ET_HasFramePtr(field) (((field) >> 4) & 1)
#define ET_IsLargeTable(field) (((field) >> 3) & 1)
#define ET_HasFlushback(field) (((field) >> 1) & 1)

typedef struct ProcessInfo {
    __eti_init_info* exception_info;
    char* TOC;
    int active;
} ProcessInfo;

typedef struct FragmentInfo {
    ExceptionTableIndex* exception_start;
    ExceptionTableIndex* exception_end;
    char* code_start;
    char* code_end;
    char* data_start;
    char* data_end;
    char* TOC;
    int active;
} FragmentInfo;

typedef struct MWExceptionInfo {
    ExceptionTableSmall* current_exception_table;
    unsigned long current_function;
    char* action_pointer;
    char* code_section;
    char* data_section;
    char* TOC;
} MWExceptionInfo;

typedef struct ActionIterator {
    MWExceptionInfo info;
    char* current_SP;
    char* current_FP;
    long current_R31;
} ActionIterator;

typedef struct CatchInfo {
    void* location;
    void* typeinfo;
    void* dtor;
    void* sublocation;
    long pointercopy;
    void* stacktop;
} CatchInfo;

typedef struct MWEFPR {
    double d;
    float v[2];
} MWEFPR;

typedef struct ThrowContext {
    MWEFPR FPR[32];
    long GPR[32];
    long CR;
    char* SP;
    char* FP;
    char* throwSP;
    char* returnaddr;
    char* throwtype;
    void* location;
    void* dtor;
    CatchInfo* catchinfo;
} ThrowContext;

typedef void (*DeleteFunc)(void*);

namespace std {
void terminate();
}

extern "C" char __throw_catch_compare(const char* throwtype, const char* catchtype, long* offset_result);

static ProcessInfo fragmentinfo[MAXFRAGMENTS];

int __register_fragment(struct __eti_init_info* pInfo, char* pTOC) {
    ProcessInfo* info;
    int i;

    for (i = 0, info = fragmentinfo; i < MAXFRAGMENTS; ++i, ++info) {
        if (info->active == 0) {
            info->exception_info = pInfo;
            info->TOC = pTOC;
            info->active = 1;
            return i;
        }
    }

    return -1;
}

void __unregister_fragment(int id) {
    ProcessInfo* info;

    if (id >= 0 && id < MAXFRAGMENTS) {
        info = &fragmentinfo[id];
        info->exception_info = 0;
        info->TOC = 0;
        info->active = 0;
    }
}

static int ExPPC_FindExceptionFragment(char* returnaddr, FragmentInfo* frag) {
    ProcessInfo* f;
    int i;
    __eti_init_info* eti_info;

    for (i = 0, f = fragmentinfo; i < MAXFRAGMENTS; ++i, ++f) {
        if (f->active) {
            eti_info = f->exception_info;
            while (1) {
                if (eti_info->code_size == 0) {
                    break;
                }
                if (returnaddr >= (char*)eti_info->code_start &&
                    returnaddr < (char*)eti_info->code_start + eti_info->code_size) {
                    frag->exception_start = (ExceptionTableIndex*)eti_info->eti_start;
                    frag->exception_end = (ExceptionTableIndex*)eti_info->eti_end;
                    frag->code_start = 0;
                    frag->code_end = 0;
                    frag->data_start = 0;
                    frag->data_end = 0;
                    frag->TOC = f->TOC;
                    frag->active = f->active;
                    return 1;
                }
                eti_info++;
            }
        }
    }

    return 0;
}

static void ExPPC_FindExceptionRecord(char* returnaddr, MWExceptionInfo* info) {
    FragmentInfo fragment;
    ExceptionTableIndex* exceptionindex;
    ExceptionTableIndex* p;
    unsigned long returnoffset;
    long i, m, n;

    info->current_exception_table = 0;
    info->action_pointer = 0;

    if (!ExPPC_FindExceptionFragment(returnaddr, &fragment)) {
        return;
    }

    info->code_section = fragment.code_start;
    info->data_section = fragment.data_start;
    info->TOC = fragment.TOC;

    returnoffset = returnaddr - fragment.code_start;
    exceptionindex = fragment.exception_start;
    for (i = 0, n = fragment.exception_end - fragment.exception_start;;) {
        if (i > n) {
            return;
        }
        m = (i + n) / 2;
        p = &exceptionindex[m];
        if (returnoffset < p->functionoffset) {
            n = m - 1;
        } else if (returnoffset > p->functionoffset + ETI_GetFunctionSize(p->eti_field)) {
            i = m + 1;
        } else {
            break;
        }
    }

    info->current_function = (unsigned long)fragment.code_start + p->functionoffset;
    info->current_exception_table = ETI_GetDirectStore(p->eti_field)
        ? (ExceptionTableSmall*)&p->exceptionoffset
        : (ExceptionTableSmall*)(fragment.data_start + p->exceptionoffset);

    returnoffset -= p->functionoffset;

    if (ET_IsLargeTable(info->current_exception_table->et_field)) {
        ExceptionTableLarge* etl = (ExceptionTableLarge*)info->current_exception_table;
        ExceptionRangeLarge* erl;
        for (erl = etl->ranges; erl->start != 0; erl++) {
            unsigned long range_end = erl->start + (erl->size * 4);
            if (erl->start <= returnoffset && range_end >= returnoffset) {
                info->action_pointer = (char*)etl + erl->action;
                break;
            }
        }
    } else {
        ExceptionTableSmall* ets = info->current_exception_table;
        ExceptionRangeSmall* ers;
        for (ers = ets->ranges; ers->start != 0; ers++) {
            if (ers->start <= returnoffset && ers->end >= returnoffset) {
                info->action_pointer = (char*)ets + ers->action;
                break;
            }
        }
    }
}

static inline exaction_type ExPPC_CurrentAction(const ActionIterator* iter) {
    if (iter->info.action_pointer == 0) {
        return EXACTION_ENDOFLIST;
    }
    return *iter->info.action_pointer & EXACTION_MASK;
}

static exaction_type ExPPC_NextAction(ActionIterator* iter) {
    exaction_type action;

    for (;;) {
        if (iter->info.action_pointer == 0 || ((action = *(exaction_type*)iter->info.action_pointer) & EXACTION_ENDBIT)) {
            char* return_addr;
            char* next_sp;

            next_sp = *(char**)iter->current_SP;
            if (ET_GetSavedGPRs(iter->info.current_exception_table->et_field) != 0) {
                iter->current_R31 = *(long*)(next_sp - ET_GetSavedFPRs(iter->info.current_exception_table->et_field) * 8 - 4);
            }
            return_addr = *(char**)(next_sp + 4);
            ExPPC_FindExceptionRecord(return_addr, &iter->info);
            if (iter->info.current_exception_table == 0) {
                std::terminate();
            }
            iter->current_SP = next_sp;
            iter->current_FP = ET_HasFramePtr(iter->info.current_exception_table->et_field)
                ? (char*)iter->current_R31
                : iter->current_SP;
            if (iter->info.action_pointer == 0) {
                continue;
            }
        } else {
            switch (action) {
            case EXACTION_DESTROYLOCAL:
                iter->info.action_pointer += sizeof(ex_destroylocal);
                break;
            case EXACTION_DESTROYLOCALCOND:
                iter->info.action_pointer += sizeof(ex_destroylocalcond);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                iter->info.action_pointer += sizeof(ex_destroylocalpointer);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                iter->info.action_pointer += sizeof(ex_destroylocalarray);
                break;
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
                iter->info.action_pointer += sizeof(ex_destroymember);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                iter->info.action_pointer += sizeof(ex_destroymembercond);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                iter->info.action_pointer += sizeof(ex_destroymemberarray);
                break;
            case EXACTION_DELETEPOINTER:
                iter->info.action_pointer += sizeof(ex_deletepointer);
                break;
            case EXACTION_DELETEPOINTERCOND:
                iter->info.action_pointer += sizeof(ex_deletepointercond);
                break;
            case EXACTION_CATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_catchblock);
                break;
            case EXACTION_CATCHBLOCK_32:
                iter->info.action_pointer += sizeof(ex_catchblock_32);
                break;
            case EXACTION_ACTIVECATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_activecatchblock);
                break;
            case EXACTION_SPECIFICATION:
                iter->info.action_pointer += sizeof(ex_specification) +
                    ((ex_specification*)iter->info.action_pointer)->specs * sizeof(char*);
                break;
            default:
                std::terminate();
            }
        }

        action = *iter->info.action_pointer & EXACTION_MASK;
        if (action == EXACTION_BRANCH) {
            iter->info.action_pointer = (char*)iter->info.current_exception_table +
                ((ex_branch*)iter->info.action_pointer)->target;
            action = *iter->info.action_pointer & EXACTION_MASK;
        }
        return action;
    }
}

static char* ExPPC_PopStackFrame(ThrowContext* context, MWExceptionInfo* info) {
    int i, j;
    char* SP;
    char* fp;
    int saved_fprs;
    int saved_gprs;
    int has_ps;

    SP = *(char**)context->SP;
    saved_fprs = ET_GetSavedFPRs(info->current_exception_table->et_field);
    has_ps = ET_HasFlushback(info->current_exception_table->et_field);
    if (has_ps) {
        fp = SP - saved_fprs * sizeof(MWEFPR);
    } else {
        fp = SP - saved_fprs * sizeof(double);
    }
    if (has_ps) {
        for (i = 32 - saved_fprs, j = 0; i < 32; i++, j++) {
            context->FPR[i].v[0] = ((MWEFPR*)fp)[j].v[0];
            context->FPR[i].v[1] = ((MWEFPR*)fp)[j].v[1];
            context->FPR[i].d = ((MWEFPR*)fp)[j].d;
        }
    } else {
        for (i = 32 - saved_fprs, j = 0; i < 32; i++, j++) {
            context->FPR[i].d = ((double*)fp)[j];
        }
    }

    saved_gprs = ET_GetSavedGPRs(info->current_exception_table->et_field);
    fp -= saved_gprs * sizeof(long);
    for (i = 32 - saved_gprs, j = 0; i < 32; i++, j++) {
        context->GPR[i] = ((long*)fp)[j];
    }

    context->SP = SP;
    return *(char**)(SP + 4);
}

static inline void ExPPC_DestroyLocal(ThrowContext* context, const ex_destroylocal* ex) {
    ((void (*)(void*, short))ex->dtor)(context->FP + ex->local, -1);
}

static inline void ExPPC_DestroyLocalCond(ThrowContext* context, const ex_destroylocalcond* ex) {
    int cond = EXL_GET_REGCOND(ex->regcond)
        ? (char)context->GPR[ex->cond]
        : *(char*)(context->FP + ex->cond);
    if (cond) {
        ((void (*)(void*, short))ex->dtor)(context->FP + ex->local, -1);
    }
}

static inline void ExPPC_DestroyLocalPointer(ThrowContext* context, const ex_destroylocalpointer* ex) {
    void* pointer = EXL_GET_REGCOND(ex->regpointer)
        ? (void*)context->GPR[ex->pointer]
        : *(void**)(context->FP + ex->pointer);
    ((void (*)(void*, short))ex->dtor)(pointer, -1);
}

static inline void ExPPC_DestroyLocalArray(ThrowContext* context, const ex_destroylocalarray* ex) {
    char* ptr = context->FP + ex->localarray;
    long n = ex->elements;
    long size = ex->element_size;

    for (ptr += size * n; n > 0; n--) {
        ptr -= size;
        ((void (*)(void*, short))ex->dtor)(ptr, -1);
    }
}

static inline void ExPPC_DestroyMember(ThrowContext* context, const ex_destroymember* ex) {
    char* objectptr = EXL_GET_REGCOND(ex->regpointer)
        ? (char*)context->GPR[ex->objectptr]
        : *(char**)(context->FP + ex->objectptr);
    ((void (*)(void*, short))ex->dtor)(objectptr + ex->offset, -1);
}

static inline void ExPPC_DestroyBase(ThrowContext* context, const ex_destroymember* ex) {
    char* objectptr = EXL_GET_REGCOND(ex->regpointer)
        ? (char*)context->GPR[ex->objectptr]
        : *(char**)(context->FP + ex->objectptr);
    ((void (*)(void*, short))ex->dtor)(objectptr + ex->offset, 0);
}

static inline void ExPPC_DestroyMemberCond(ThrowContext* context, const ex_destroymembercond* ex) {
    char* objectptr = EXL_GET_REGPOINTER(ex->regcond)
        ? (char*)context->GPR[ex->objectptr]
        : *(char**)(context->FP + ex->objectptr);
    int cond = EXL_GET_REGCOND_BIT(ex->regcond)
        ? (short)context->GPR[ex->cond]
        : *(short*)(context->FP + ex->cond);
    if (cond) {
        ((void (*)(void*, short))ex->dtor)(objectptr + ex->offset, 0);
    }
}

static inline void ExPPC_DestroyMemberArray(ThrowContext* context, const ex_destroymemberarray* ex) {
    char* ptr = EXL_GET_REGCOND(ex->regpointer)
        ? (char*)context->GPR[ex->objectptr]
        : *(char**)(context->FP + ex->objectptr);
    long n = ex->elements;
    long size = ex->element_size;

    for (ptr += ex->offset + size * n; n > 0; n--) {
        ptr -= size;
        ((void (*)(void*, short))ex->dtor)(ptr, -1);
    }
}

static inline void ExPPC_DeletePointer(ThrowContext* context, const ex_deletepointer* ex) {
    void* objectptr = EXL_GET_REGCOND(ex->regpointer)
        ? (void*)context->GPR[ex->objectptr]
        : *(void**)(context->FP + ex->objectptr);
    ((DeleteFunc)ex->deletefunc)(objectptr);
}

static inline void ExPPC_DeletePointerCond(ThrowContext* context, const ex_deletepointercond* ex) {
    void* objectptr = EXL_GET_REGPOINTER(ex->regcond)
        ? (void*)context->GPR[ex->objectptr]
        : *(void**)(context->FP + ex->objectptr);
    int cond = EXL_GET_REGCOND_BIT(ex->regcond)
        ? (char)context->GPR[ex->cond]
        : *(char*)(context->FP + ex->cond);
    if (cond) {
        ((DeleteFunc)ex->deletefunc)(objectptr);
    }
}

static void ExPPC_UnwindStack(ThrowContext* context, MWExceptionInfo* info, void* catcher) {
    exaction_type action;

#pragma exception_terminate
    for (;;) {
        if (info->action_pointer == 0) {
            char* return_addr;

            return_addr = ExPPC_PopStackFrame(context, info);
            ExPPC_FindExceptionRecord(return_addr, info);
            if (info->current_exception_table == 0) {
                std::terminate();
            }
            context->FP = ET_HasFramePtr(info->current_exception_table->et_field)
                ? (char*)context->GPR[31]
                : context->SP;
        } else {
            action = *(exaction_type*)info->action_pointer;
            switch (action & EXACTION_MASK) {
            case EXACTION_BRANCH:
                info->action_pointer = (char*)info->current_exception_table +
                    ((ex_branch*)info->action_pointer)->target;
                break;
            case EXACTION_DESTROYLOCAL:
                ExPPC_DestroyLocal(context, (ex_destroylocal*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroylocal);
                break;
            case EXACTION_DESTROYLOCALCOND:
                ExPPC_DestroyLocalCond(context, (ex_destroylocalcond*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroylocalcond);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                ExPPC_DestroyLocalPointer(context, (ex_destroylocalpointer*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroylocalpointer);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                ExPPC_DestroyLocalArray(context, (ex_destroylocalarray*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroylocalarray);
                break;
            case EXACTION_DESTROYBASE:
                ExPPC_DestroyBase(context, (ex_destroymember*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroymember);
                break;
            case EXACTION_DESTROYMEMBER:
                ExPPC_DestroyMember(context, (ex_destroymember*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroymember);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                ExPPC_DestroyMemberCond(context, (ex_destroymembercond*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroymembercond);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                ExPPC_DestroyMemberArray(context, (ex_destroymemberarray*)info->action_pointer);
                info->action_pointer += sizeof(ex_destroymemberarray);
                break;
            case EXACTION_DELETEPOINTER:
                ExPPC_DeletePointer(context, (ex_deletepointer*)info->action_pointer);
                info->action_pointer += sizeof(ex_deletepointer);
                break;
            case EXACTION_DELETEPOINTERCOND:
                ExPPC_DeletePointerCond(context, (ex_deletepointercond*)info->action_pointer);
                info->action_pointer += sizeof(ex_deletepointercond);
                break;
            case EXACTION_CATCHBLOCK:
                if (catcher == (void*)info->action_pointer) {
                    return;
                }
                info->action_pointer += sizeof(ex_catchblock);
                break;
            case EXACTION_CATCHBLOCK_32:
                if (catcher == (void*)info->action_pointer) {
                    return;
                }
                info->action_pointer += sizeof(ex_catchblock_32);
                break;
            case EXACTION_ACTIVECATCHBLOCK: {
                CatchInfo* catchinfo = (CatchInfo*)(context->FP + ((ex_activecatchblock*)info->action_pointer)->cinfo_ref);
                if (catchinfo->dtor) {
                    if (context->location == catchinfo->location) {
                        context->dtor = catchinfo->dtor;
                    } else {
                        ((void (*)(void*, short))catchinfo->dtor)(catchinfo->location, -1);
                    }
                }
                info->action_pointer += sizeof(ex_activecatchblock);
                break;
            }
            case EXACTION_SPECIFICATION:
                if (catcher == (void*)info->action_pointer) {
                    return;
                }
                info->action_pointer += sizeof(ex_specification) +
                    ((ex_specification*)info->action_pointer)->specs * sizeof(char*);
                break;
            default:
                std::terminate();
            }
            if (action & EXACTION_ENDBIT) {
                info->action_pointer = 0;
            }
        }
    }
}

// Restores the registers saved in the context and jumps into the handler.
static asm void ExPPC_LongJump(register ThrowContext* context, register char* newRTOC, register char* newPC) {
    // clang-format off
    nofralloc
    mr r8, newPC
    mr r2, newRTOC
    lwz r0, context->CR
    mtcrf 255, r0
    lmw r13, context->GPR[13]
    addi r7, context, ThrowContext.FPR[14].v
    psq_lx f14, r0, r7, 0, 0
    lfd f14, context->FPR[14].d
    addi r7, context, ThrowContext.FPR[15].v
    psq_lx f15, r0, r7, 0, 0
    lfd f15, context->FPR[15].d
    addi r7, context, ThrowContext.FPR[16].v
    psq_lx f16, r0, r7, 0, 0
    lfd f16, context->FPR[16].d
    addi r7, context, ThrowContext.FPR[17].v
    psq_lx f17, r0, r7, 0, 0
    lfd f17, context->FPR[17].d
    addi r7, context, ThrowContext.FPR[18].v
    psq_lx f18, r0, r7, 0, 0
    lfd f18, context->FPR[18].d
    addi r7, context, ThrowContext.FPR[19].v
    psq_lx f19, r0, r7, 0, 0
    lfd f19, context->FPR[19].d
    addi r7, context, ThrowContext.FPR[20].v
    psq_lx f20, r0, r7, 0, 0
    lfd f20, context->FPR[20].d
    addi r7, context, ThrowContext.FPR[21].v
    psq_lx f21, r0, r7, 0, 0
    lfd f21, context->FPR[21].d
    addi r7, context, ThrowContext.FPR[22].v
    psq_lx f22, r0, r7, 0, 0
    lfd f22, context->FPR[22].d
    addi r7, context, ThrowContext.FPR[23].v
    psq_lx f23, r0, r7, 0, 0
    lfd f23, context->FPR[23].d
    addi r7, context, ThrowContext.FPR[24].v
    psq_lx f24, r0, r7, 0, 0
    lfd f24, context->FPR[24].d
    addi r7, context, ThrowContext.FPR[25].v
    psq_lx f25, r0, r7, 0, 0
    lfd f25, context->FPR[25].d
    addi r7, context, ThrowContext.FPR[26].v
    psq_lx f26, r0, r7, 0, 0
    lfd f26, context->FPR[26].d
    addi r7, context, ThrowContext.FPR[27].v
    psq_lx f27, r0, r7, 0, 0
    lfd f27, context->FPR[27].d
    addi r7, context, ThrowContext.FPR[28].v
    psq_lx f28, r0, r7, 0, 0
    lfd f28, context->FPR[28].d
    addi r7, context, ThrowContext.FPR[29].v
    psq_lx f29, r0, r7, 0, 0
    lfd f29, context->FPR[29].d
    addi r7, context, ThrowContext.FPR[30].v
    psq_lx f30, r0, r7, 0, 0
    lfd f30, context->FPR[30].d
    addi r7, context, ThrowContext.FPR[31].v
    psq_lx f31, r0, r7, 0, 0
    lfd f31, context->FPR[31].d
    mtlr r8
    lwz r1, context->throwSP
    lwz r3, context->SP
    lwz r3, 0(r3)
    stw r3, 0(r1)
    blr
    // clang-format on
}

static inline int ExPPC_IsInSpecification(char* extype, ex_specification* spec) {
    long i;
    long dummy;

    for (i = 0; i < spec->specs; i++) {
        if (__throw_catch_compare(extype, spec->spec[i], &dummy)) {
            return 1;
        }
    }
    return 0;
}

static inline void ExPPC_HandleUnexpected(ThrowContext* context, MWExceptionInfo* info, ex_specification* unexp) {
    CatchInfo* catchinfo;

    ExPPC_UnwindStack(context, info, unexp);

    catchinfo = (CatchInfo*)(context->FP + unexp->cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    catchinfo->stacktop = unexp;

    ExPPC_LongJump(context, info->TOC, (char*)info->current_function + unexp->pcoffset);
}

static void ExPPC_ThrowHandler(ThrowContext* context) {
    ActionIterator iter;
    MWExceptionInfo info;
    exaction_type action;
    CatchInfo* catchinfo;
    long offset;

    ExPPC_FindExceptionRecord(context->returnaddr, &info);
    if (info.current_exception_table == 0) {
        std::terminate();
    }
    context->FP = ET_HasFramePtr(info.current_exception_table->et_field)
        ? (char*)context->GPR[31]
        : context->SP;

    if (context->throwtype == 0) {
        iter.info = info;
        iter.current_SP = context->SP;
        iter.current_FP = context->FP;
        iter.current_R31 = context->GPR[31];
        for (action = ExPPC_CurrentAction(&iter);; action = ExPPC_NextAction(&iter)) {
            switch (action) {
            case EXACTION_ACTIVECATCHBLOCK:
                break;
            case EXACTION_ENDOFLIST:
            case EXACTION_DESTROYLOCAL:
            case EXACTION_DESTROYLOCALCOND:
            case EXACTION_DESTROYLOCALPOINTER:
            case EXACTION_DESTROYLOCALARRAY:
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
            case EXACTION_DESTROYMEMBERCOND:
            case EXACTION_DESTROYMEMBERARRAY:
            case EXACTION_DELETEPOINTER:
            case EXACTION_DELETEPOINTERCOND:
            case EXACTION_CATCHBLOCK:
            case EXACTION_CATCHBLOCK_32:
            case EXACTION_SPECIFICATION:
                continue;
            case EXACTION_TERMINATE:
            default:
                std::terminate();
            }
            break;
        }
        catchinfo = (CatchInfo*)(iter.current_FP + ((ex_activecatchblock*)iter.info.action_pointer)->cinfo_ref);
        context->throwtype = (char*)catchinfo->typeinfo;
        context->location = catchinfo->location;
        context->dtor = 0;
        context->catchinfo = catchinfo;
    } else {
        context->catchinfo = 0;
    }

    iter.info = info;
    iter.current_SP = context->SP;
    iter.current_FP = context->FP;
    iter.current_R31 = context->GPR[31];
    for (action = ExPPC_CurrentAction(&iter);; action = ExPPC_NextAction(&iter)) {
        switch (action) {
        case EXACTION_CATCHBLOCK_32:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock_32*)iter.info.action_pointer)->catch_type, &offset)) {
                break;
            }
            continue;
        case EXACTION_CATCHBLOCK:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock*)iter.info.action_pointer)->catch_type, &offset)) {
                break;
            }
            continue;
        case EXACTION_SPECIFICATION:
            if (!ExPPC_IsInSpecification(context->throwtype, (ex_specification*)iter.info.action_pointer)) {
                ExPPC_HandleUnexpected(context, &info, (ex_specification*)iter.info.action_pointer);
            }
            continue;
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
            continue;
        case EXACTION_TERMINATE:
        default:
            std::terminate();
        }
        break;
    }

    if (action == EXACTION_CATCHBLOCK_32) {
        ex_catchblock_32* catchblock = (ex_catchblock_32*)iter.info.action_pointer;

        ExPPC_UnwindStack(context, &info, catchblock);

        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }

        ExPPC_LongJump(context, info.TOC, (char*)info.current_function + catchblock->catch_pcoffset);
    } else {
        ex_catchblock* catchblock = (ex_catchblock*)iter.info.action_pointer;

        ExPPC_UnwindStack(context, &info, catchblock);

        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }

        ExPPC_LongJump(context, info.TOC, (char*)info.current_function + catchblock->catch_pcoffset);
    }
}

#define THROW_FRAME_SIZE 0x2C0
#define THROW_CONTEXT 0x18

// Entry point of a throw expression: saves the caller's registers in a ThrowContext on the stack and
// looks for a handler.
extern "C" asm void __throw(char* throwtype, void* location, void* dtor) {
    // clang-format off
    nofralloc
    stwu r1, -THROW_FRAME_SIZE(r1)
    mflr r0
    stw r0, THROW_FRAME_SIZE + 4(r1)
    stw r3, 0x8(r1)
    stw r4, 0xC(r1)
    stw r5, 0x10(r1)
    stmw r13, THROW_CONTEXT + ThrowContext.GPR[13](r1)
    stfd f14, THROW_CONTEXT + ThrowContext.FPR[14].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[14].v
    psq_stx f14, r0, r3, 0, 0
    stfd f15, THROW_CONTEXT + ThrowContext.FPR[15].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[15].v
    psq_stx f15, r0, r3, 0, 0
    stfd f16, THROW_CONTEXT + ThrowContext.FPR[16].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[16].v
    psq_stx f16, r0, r3, 0, 0
    stfd f17, THROW_CONTEXT + ThrowContext.FPR[17].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[17].v
    psq_stx f17, r0, r3, 0, 0
    stfd f18, THROW_CONTEXT + ThrowContext.FPR[18].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[18].v
    psq_stx f18, r0, r3, 0, 0
    stfd f19, THROW_CONTEXT + ThrowContext.FPR[19].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[19].v
    psq_stx f19, r0, r3, 0, 0
    stfd f20, THROW_CONTEXT + ThrowContext.FPR[20].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[20].v
    psq_stx f20, r0, r3, 0, 0
    stfd f21, THROW_CONTEXT + ThrowContext.FPR[21].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[21].v
    psq_stx f21, r0, r3, 0, 0
    stfd f22, THROW_CONTEXT + ThrowContext.FPR[22].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[22].v
    psq_stx f22, r0, r3, 0, 0
    stfd f23, THROW_CONTEXT + ThrowContext.FPR[23].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[23].v
    psq_stx f23, r0, r3, 0, 0
    stfd f24, THROW_CONTEXT + ThrowContext.FPR[24].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[24].v
    psq_stx f24, r0, r3, 0, 0
    stfd f25, THROW_CONTEXT + ThrowContext.FPR[25].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[25].v
    psq_stx f25, r0, r3, 0, 0
    stfd f26, THROW_CONTEXT + ThrowContext.FPR[26].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[26].v
    psq_stx f26, r0, r3, 0, 0
    stfd f27, THROW_CONTEXT + ThrowContext.FPR[27].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[27].v
    psq_stx f27, r0, r3, 0, 0
    stfd f28, THROW_CONTEXT + ThrowContext.FPR[28].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[28].v
    psq_stx f28, r0, r3, 0, 0
    stfd f29, THROW_CONTEXT + ThrowContext.FPR[29].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[29].v
    psq_stx f29, r0, r3, 0, 0
    stfd f30, THROW_CONTEXT + ThrowContext.FPR[30].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[30].v
    psq_stx f30, r0, r3, 0, 0
    stfd f31, THROW_CONTEXT + ThrowContext.FPR[31].d(r1)
    addi r3, r1, THROW_CONTEXT + ThrowContext.FPR[31].v
    psq_stx f31, r0, r3, 0, 0
    mfcr r3
    stw r3, THROW_CONTEXT + ThrowContext.CR(r1)
    lwz r3, 0(r1)
    lwz r4, 4(r3)
    stw r3, THROW_CONTEXT + ThrowContext.SP(r1)
    stw r3, THROW_CONTEXT + ThrowContext.throwSP(r1)
    stw r4, THROW_CONTEXT + ThrowContext.returnaddr(r1)
    lwz r3, 0x8(r1)
    stw r3, THROW_CONTEXT + ThrowContext.throwtype(r1)
    lwz r3, 0xC(r1)
    stw r3, THROW_CONTEXT + ThrowContext.location(r1)
    lwz r3, 0x10(r1)
    stw r3, THROW_CONTEXT + ThrowContext.dtor(r1)
    addi r3, r1, THROW_CONTEXT
    bl ExPPC_ThrowHandler
    nop
    lwz r0, THROW_FRAME_SIZE + 4(r1)
    mtlr r0
    addi r1, r1, THROW_FRAME_SIZE
    blr
    // clang-format on
}

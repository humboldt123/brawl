#pragma once

// Local shadow of BrawlHeaders: restore the photo-controller callback slots.
#include <StaticAssert.h>
#include <ut/ut_list.h>

class cmPhotoCallBack : public utListNode {
public:
    cmPhotoCallBack();
#if defined(FT_MARTH_PHOTO_CALLBACK_NOINLINE) && defined(FT_REL_LINK_EXTERN)
    virtual ~cmPhotoCallBack(); // BYTES: Marth calls the sora_melee destructor (out of line, no weak copy here).
#else
    virtual ~cmPhotoCallBack()
#ifdef FT_MARTH_PHOTO_CALLBACK_NOINLINE
        __attribute__((never_inline)) // BYTES: Marth tears down the photo base out of line.
#endif
    { }
#endif
#if defined(FT_MARTH_PHOTO_CALLBACK_NOINLINE) && defined(FT_REL_LINK_EXTERN)
    // MATCH-ONLY/HYPOTHESIS: pure in the REL (the weak soPhotoCallBack vtable has zero words in both slots).
    virtual void photoMoved() = 0;
    virtual void photoExit() = 0;
#else
    virtual void photoMoved();
#ifdef SO_PHOTO_CALL_BACK_EXIT_ARG
    // HYPOTHESIS: the controller passes a flag to photoExit (the item callback shows its item again only when it is
    // set); the fighters' overrides ignore it.
    // TODO: clean up: declare the argument for every user once the fighter overrides are renamed with it.
    virtual void photoExit(bool* show);
#else
    virtual void photoExit();
#endif
#endif
};

class soPhotoCallBack : public cmPhotoCallBack {
public:
#ifdef FT_LINK_ORDER
    // BYTES, link order: declared again ahead of the destructor, which puts the destructor's thunk before theirs.
    virtual void photoMoved() = 0;
    virtual void photoExit() = 0;
#endif
    virtual ~soPhotoCallBack() { }
    void addCallback();
    void removeCallBack();
};
static_assert(sizeof(soPhotoCallBack) == 0xc, "Class is the wrong size!");

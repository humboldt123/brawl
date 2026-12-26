#pragma once

#include <wn/mario/wn_mario_fireball.h>

// Luigi's fireball is the Mario fireball with its own vtable: no new members and no overrides besides the destructor.
class wnLuigiFireball : public wnMarioFireball {
public:
    wnLuigiFireball(s32 articleId, const wnArticleBuildInfo& info, const wnMarioFireballData* data);
    virtual ~wnLuigiFireball();
};
static_assert(sizeof(wnLuigiFireball) == 0x1F44, "Luigi fireball article reuses the Mario extent");

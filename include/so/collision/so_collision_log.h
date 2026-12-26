#pragma once

// SHADOW of BrawlHeaders so/collision/so_collision_log.h (-I include comes first): the task category is a plain byte,
// not BrawlHeaders' enum bit-field (which loads with lwz/extract and builds logs through a word on the stack).

#include <StaticAssert.h>
#include <types.h>
#include <gf/gf_task.h>
#include <mt/mt_vector.h>

#ifdef YK_YAKUMONO_PARTS
// MATCH-ONLY: the Yakumono copies the log with unsigned halves and no tail byte (word/half/byte layout of the stage RELs).
class soCollisionLog {
public:
    u32 unk0, unk4, unk8, unkc, unk10, unk14, unk18;
    u16 unk1c, unk1e;
    u8 unk20, unk21, unk22, unk23, unk24, unk25, unk26, unk27, unk28, unk29, unk2a;
};
#else
class soCollisionLog {
public:
#ifdef SO_COLLISION_MANAGER_IMPL
    ~soCollisionLog();
#endif
#ifdef SO_ATTACK_PLAIN_OFFSET
    // BYTES: the damage module copies a log memberwise: these three and the position as words, and no tail byte.
    int _0;
    int _4;
    int _8; // HYPOTHESIS: the id of the collision group (soCollision.cpp writes it)
#else
    char _spacer[12];
#endif
    int m_taskId;
#if defined(SO_COLLISION_MANAGER_IMPL) || defined(SO_ATTACK_PLAIN_OFFSET)
    // BYTES: the log pool has no per-element constructor. Vec3f's default constructor is nontrivial.
    float m_pos[3];
#else
    Vec3f m_pos;
#endif
#ifdef SO_ATTACK_PLAIN_OFFSET
    u16 m_life; // BYTES: copied with lhz
    u16 m_30;
#else
    short m_life;
    short m_30;
#endif
    s8 m_teamNo;
    // HYPOTHESIS: what the collision touched: 0 a hurtbox, 1 a target with its own reaction frame, 2 a shield, 3 a
    // reflector (every reader compares it unsigned).
    u8 m_kind;
    u8 m_taskCategory; // a gfTask::Category kept in a byte (every reader loads it with lbz)
    u8 _35; // HYPOTHESIS: nonzero for a valid collision part (ftUtil::isCounterShield)
    u8 m_collsionIndex;
    u8 m_damageIndex;
    char _38;
    bool m_isAbsolute;
    char _40;
    bool _41; // HYPOTHESIS: a flag (soSoundModuleImpl tests it against true)
    char _42;
#ifndef SO_ATTACK_PLAIN_OFFSET
    char _43[1];
#endif

}; // size 44
#endif
static_assert(sizeof(soCollisionLog) == 44, "Class is wrong size!"); // size 44

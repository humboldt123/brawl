#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>
#include <ut/ut_uncopyable.h>
#include <so/so_array.h>

class stEnemyIdManager : public utUnCopyable {
    soArrayList<u32, 32> m_enemyIdArrayList;
    u32 m_maxNumEnemmies;
    u32 m_numEnemies;
public:
    stEnemyIdManager() {
        m_maxNumEnemmies = 32;
        m_numEnemies = 0;
    }
    virtual ~stEnemyIdManager();

    inline bool addEnemyId(u32 createId) {
#ifdef ST_ENEMY_ID_FULL_SIGNED
        if (isFull()) {
            srReportLessRelease("stEnemyIdManager: Id list is full\n");
            return false;
        }
        m_enemyIdArrayList.push(createId);
        m_numEnemies++;
        return true;
#else
        if (!isFull()) {
            m_enemyIdArrayList.push(createId);
            m_numEnemies++;
            return true;
        }
        return false;
#endif
    }

    inline bool removeEnemyId(u32 createId) {
#ifdef ST_ENEMY_ID_FULL_SIGNED
        for (int i = 0; i < (s32)getNumEnemies(); i++) {
#else
        for (u32 i = 0; i < getNumEnemies(); i++) {
#endif
            if (createId == getEnemyId(i)) {
                m_enemyIdArrayList.erase(i);
                m_numEnemies--;
                return true;
            }
        }
#ifdef ST_ENEMY_ID_FULL_SIGNED
        srReportLessRelease("stEnemyIdManager: Can't erase enemy id(%d)\n", createId);
#endif
        return false;
    }

    inline void removeAll() {
        m_enemyIdArrayList.clear();
        m_numEnemies = 0;
    }

    inline u32 getEnemyId(u32 index) {
        return m_enemyIdArrayList.at(index);
    }

    inline u32 getNumEnemies() {
        return m_numEnemies;
    }

    inline bool isFull() {
        #ifdef ST_ENEMY_ID_FULL_SIGNED
        return (s32)getNumEnemies() >= (s32)m_maxNumEnemmies;
#else
        return getNumEnemies() >= m_maxNumEnemmies;
#endif
    }

    static void create();
    static void remove();
    int searchNearEnemy(Vec3f* pos, float, float range);

};
static_assert(sizeof(stEnemyIdManager) == 0x194, "Class is wrong size!");

extern stEnemyIdManager* g_stEnemyIdManager;

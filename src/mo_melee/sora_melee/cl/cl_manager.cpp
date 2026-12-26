// clManager: the pools of collision primitives.

#include <cl/cl_collision.h>
#include <sr/sr_common.h>

clManager::clManager() {
    m_pools[0] = NULL;
    m_poolSizes[0] = 0;
    m_pools[1] = NULL;
    m_poolSizes[1] = 0;
}

typedef newCollision* (*clCreateFunc)(nw4r::ut::List*, int);
static const clCreateFunc clCreateTable[2] = {
    clManager::createCollision<clSphere>,
    clManager::createCollision<clCapsule>,
};

void clManager::init(int* __restrict sizes) {
    for (int i = 0; i < 2; i++) {
        nw4r::ut::List_Init(&m_freeLists[i], offsetof(newCollision, m_link));
        newCollision* pool = clCreateTable[i](&m_freeLists[i], sizes[i]);
        int size = sizes[i];
        m_pools[i] = pool;
        m_poolSizes[i] = size;
    }
}

newCollision* clManager::allocateCollision(int type) {
    newCollision* collision = static_cast<newCollision*>(nw4r::ut::List_GetPrev(&m_freeLists[type], NULL));
    nw4r::ut::List_Remove(&m_freeLists[type], collision);
    return collision;
}

void clManager::freeCollision(int type, newCollision* collision) {
    nw4r::ut::List_Append(&m_freeLists[type], collision);
}

template <class T> newCollision* clManager::createCollision(nw4r::ut::List* list, int count) {
    T* array = new (Heaps::System) T[count];
    for (int i = 0; i < count; i++) {
        nw4r::ut::List_Append(list, &array[i]);
    }
    return array;
}

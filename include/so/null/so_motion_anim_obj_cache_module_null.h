#pragma once

#include <so/so_null.h>
#include <types.h>

// HYPOTHESIS: names and types of getCacheSize and destroyAnimChrAll (the map lists both; their slots are told apart by the
// bodies, one returns 0 and the other is empty).
class soMotionAnimObjCacheModule : public soNullableInterface {
public:
    // BYTES: not virtual (no slot in the table); the null class destructor is then an implicit one.
    ~soMotionAnimObjCacheModule() { }
    virtual int getCacheSize() = 0;
    virtual void* getCacheAnimChr(int) = 0;
    virtual bool setCacheAnimChr(int, void*, int) = 0;
    virtual void destroyAnimChrAll() = 0;
    virtual bool isContainAnimChr(int) = 0;
};

class soMotionAnimObjCacheModuleNull : public soMotionAnimObjCacheModule {
public:
    soMotionAnimObjCacheModuleNull() { }
    virtual int getCacheSize() { return 0; }
    virtual void* getCacheAnimChr(int) { return NULL; }
    virtual bool setCacheAnimChr(int, void*, int) { return false; }
    virtual bool isContainAnimChr(int) { return false; }
    virtual void destroyAnimChrAll() { }
    virtual bool isNull() const { return true; }
};

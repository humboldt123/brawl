#pragma once

#include <StaticAssert.h>
#include <types.h>

namespace nw4r {
    namespace g3d {
        struct ResBlockHeaderData {
            char kind[4];
            u32 size;
        };

        template <typename T>
        class ResCommon {
            T* m_dataPtr;

        public:
#ifdef NW4R_G3D_RES_COMMON_NO_INIT
            // Opt-in per unit: the empty constructor. MuObject::changeMaterialTex declares a ResTex before
            // the calls that precede its first assignment, and nothing is stored at the declaration.
            inline ResCommon() {}
#else
            inline ResCommon() { m_dataPtr = NULL; }
#endif
            inline ResCommon(void* data) : m_dataPtr(static_cast<T*>(data)) {}
            inline ResCommon(const void* data) : m_dataPtr(static_cast<T*>(data)) {}

            inline T& ref() const { return *m_dataPtr; }
            inline T* ptr() const { return m_dataPtr; }
            T& operator*() const { return *m_dataPtr; }
            T* operator->() const { return m_dataPtr; }
            inline bool IsValid() const { return m_dataPtr != NULL; }
        };

#ifdef SO_MOTION_MODULE_IMPL_UNIT
        struct ResNameData {
            u32 len;
            char str[4];
        };

        class ResName : public ResCommon<const ResNameData> {
        public:
            explicit ResName(const void* data) : ResCommon(data) {}
            bool operator==(const ResName rhs) const;
        };
#endif

    } // namespace g3d
} // namespace nw4r

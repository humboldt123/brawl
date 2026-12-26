#pragma once

#include <StaticAssert.h>
#include <MEM.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <types.h>

namespace nw4r {
    namespace math {
        struct VEC3;
    }
    namespace g3d {
        struct ResAnmChrData {
            u8 _spacer[0x14];
            u32 m_stringOffset;
            u8 _spacer2[0x4];
            u16 m_animLength;
            u16 _pad1E;
            s32 m_loopMode; // HYPOTHESIS: 1 = looping
        };
        class ChrAnmResult; // the per-bone result of an animation (include/nw4r/g3d/g3d_calcworld.h)
        class ResAnmChr : public ResCommon<ResAnmChrData> {
        public:
            inline ResAnmChr() : ResCommon() {}
            inline ResAnmChr(void* data) : ResCommon(data) {}
            void GetAnmResult(ChrAnmResult* pResult, u32 id, float frame) const;
#ifdef SO_MOTION_MODULE_IMPL_UNIT
            // The offset leads to the characters of the name; its length is the word before them.
            ResName GetResName() const {
                const ResAnmChrData& r = ref();
                if (static_cast<s32>(r.m_stringOffset) != 0) {
                    return ResName(static_cast<const u8*>(static_cast<const void*>(&r)) + r.m_stringOffset - sizeof(u32));
                }
                return ResName(NULL);
            }
#endif
        };
        static_assert(sizeof(ResAnmChr) == 4, "Class is wrong size!");

        class AnmObjChrRes : public G3dObj {
        public:
            virtual u32 IsDerivedFrom(int* unk1);
            virtual void G3dProc(int unk1, int unk2, int unk3);
            virtual ~AnmObjChrRes();
            virtual int* GetTypeObj();
            virtual int GetTypeName();
            virtual void SetFrame(float frame);
            virtual float GetFrame();
            virtual void UpdateFrame();
            virtual void SetUpdateRate(float updateRate);
            virtual float GetUpdateRate();
            virtual int Bind(ResMdl mdl);
            virtual void Release();
            virtual int* GetResult(int* unk1, int unk2);
            virtual int Attach(int unk1, int* unk2); // TODO
            virtual int* Detach(int unk1);           // TODO
            virtual void DetachAll();
            virtual void SetWeight(float unk1, int* unk2); // TODO
            virtual float GetWeight(int unk1);             // TODO
            virtual int Bind(int* unk1, u32 unk2, int unk3);
            virtual void Release(int* unk1, u32 unk2, int unk3);
            void DisableID(u32 id);

            static AnmObjChrRes* Construct(MEMAllocator* allocator, int* size, ResAnmChr anim, ResMdl mdl, bool hasCache);

            char _spacer[40];

            ResAnmChr m_anmChrFile;

            char _spacer2[4];
        };
    }
}

// Size: 52

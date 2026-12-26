#pragma once

// Local shadow of include/nw4r/include/nw4r/g3d/g3d_scnmdl.h: ScnMdl::CopiedMatAccess is 0x34 bytes, not 0x30.

#include <StaticAssert.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>

struct MEMAllocator;

namespace nw4r {
    namespace g3d {

        struct DrawResMdlReplacement;

#ifdef NW4R_G3D_RES_GEN_MODE
        // Opt-in per unit (mu_adv_game_over.cpp): the GEN_MODE block of a material (as in ogws' g3d_resmat.h).
        class ResGenMode : public ResCommon<GenModeData> {
        public:
            inline ResGenMode(void* data) : ResCommon(data) {}

            void GXSetCullMode(GXCullMode mode);
        };
#endif
        // TODO ScnMdlSimple and all subsequent classes
        class ScnMdl : public ScnMdlSimple {
        private:
            char _spacer[80];

        public:
            class CopiedMatAccess {
            private:
                ScnMdl* m_scnMdl;
                u32 m_MatID;
                // The resources of the copied material (nw4r keeps eleven of them, one word each), so the object is 0x34 bytes:
                // muProcMoviePlayer::telopProc puts two of them 0x34 bytes apart on its stack.
                char spacer[0x2C];

            public:
                CopiedMatAccess(ScnMdl* scnMdl, u32 matID);
                ResMatTevColor GetResMatTevColor(bool sync);
#ifdef SO_COLOR_BLEND_MODULE_IMPL_UNIT
                ResMatMisc GetResMatMisc(bool markDirty);
                ResGenMode GetResGenMode(bool markDirty);
#endif
                ResTexObj GetResTexObj(bool markDirty);
                ResTexObj GetResTexObjEx();
#ifdef NW4R_G3D_RES_TLUT_OBJ_DATA
                ResTlutObj GetResTlutObj(bool markDirty); // opt-in, see g3d_resmat.h
#endif
                // Added locally (ogws' CopiedMatAccess): the movie material setup.
                class ResGenMode GetResGenModeEx();
                class ResMatMisc GetResMatMiscEx();
                ResMatTevColor GetResMatTevColorEx();
                class ResMatTexCoordGen GetResMatTexCoordGenEx();
                class ResMatPix GetResMatPixEx();
                ResTexSrt GetResTexSrtEx();
                class ResTev GetResTevEx();
                void GetResMatIndMtxAndScaleEx();
            };

            class CopiedVisAccess {
            public:
                CopiedVisAccess(ScnMdl* pScnMdl, u32 id);

                bool IsVisible() const;
                bool SetVisibility(bool visible);

            private:
                ScnMdl* mpScnMdl; // at 0x0
                u32 mNodeID;      // at 0x4
                u8* mpVis;        // at 0x8
            };

            // TODO
            virtual u32 IsDerivedFrom(int* unk1);
            virtual void G3dProc(int unk1, int unk2, int unk3);
            virtual ~ScnMdl();

            static ScnMdl* Construct(void* memAllocator, int x, int y, void* scnModel);

            // Same as include/ogws/nw4r/g3d/g3d_scnmdl.h: this revision builds the model through a callback
            // (ScnMdl::NewScnMdl or a derived class's New function).
            typedef ScnMdl* (*NewFunc)(u8* pBuffer, MEMAllocator* pAllocator, ResMdl mdl, math::MTX34* pWorldMtxArray,
                                       u32* pWorldMtxAttribArray, math::MTX34* pViewPosMtxArray,
                                       math::MTX33* pViewNrmMtxArray, math::MTX34* pViewTexMtxArray, int numView,
                                       int numViewMtx, DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag,
                                       int unk);
            static ScnMdl* NewScnMdl(u8* pBuffer, MEMAllocator* pAllocator, ResMdl mdl, math::MTX34* pWorldMtxArray,
                                     u32* pWorldMtxAttribArray, math::MTX34* pViewPosMtxArray,
                                     math::MTX33* pViewNrmMtxArray, math::MTX34* pViewTexMtxArray, int numView,
                                     int numViewMtx, DrawResMdlReplacement* pReplacement, u32* pMatBufferDirtyFlag,
                                     int unk);
            static ScnMdl* Construct(MEMAllocator* pAllocator, u32* pSize, ResMdl mdl, u32 bufferOption, int numView,
                                     NewFunc pNew);
            static void Pushback(void* thing, void* thing2, const char* str); // PushBack/[nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3]/(g3d_scnmdlexpand.o)
        };
    }
}

// Size: 392

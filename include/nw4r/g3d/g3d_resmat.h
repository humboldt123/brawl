// Local shadow of the BrawlHeaders g3d_resmat.h: adds ResMatTevColor::DCStore (see the comment on the member).
#pragma once

#include <StaticAssert.h>
#include <GX.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_rescommon.h>
#include <nw4r/g3d/g3d_restex.h>
#include <types.h>

namespace nw4r {
    namespace math {
        struct MTX34; // Added locally: ResTexSrt::SetEffectMtx.
    }
}

namespace nw4r {
    namespace g3d {

// Forward declarations
class ResFile;

        struct ResTexSrtData {
            union {
                struct {
                    int _pad : 25;
                    bool m_flag6 : 1; // & 0x40
                    bool m_flag5 : 1; // & 0x20
                    bool m_flag4 : 1; // & 0x10
                    bool m_flag3 : 1; // & 8
                    bool m_flag2 : 1; // & 4
                    bool m_flag1 : 1; // & 2
                    bool m_flag0 : 1; // & 1
                };
                u32 m_flags;
            };
            char _4[4];
            Vec2f m_range;
            char _16[4];
            Vec2f m_pos;
            char _28[560];
        };

        class ResTexSrt : public ResCommon<ResTexSrtData> {
        public:
            inline ResTexSrt(void* data) : ResCommon(data) {}

            bool SetMapMode(u32, u32, int, int);
            bool SetEffectMtx(u32 id, const nw4r::math::MTX34* mtx); // Added locally: the movie material setup.
        };


        struct ResTexObjData {
            int _0;
            GXTexObj m_texObjs[8];
        };

#ifdef NW4R_G3D_RES_TLUT_OBJ_DATA
        // Opt-in per unit: st_croll reads its materials' TLUT object data with this.
        struct ResTlutObjData {
            u32 m_flags;
            GXTlutObj m_tlutObjs[8];
        };

        class ResTlutObj : public ResCommon<ResTlutObjData> {
        public:
            inline ResTlutObj(void* data) : ResCommon(data) {}

            GXTlutObj* GetTlut(GXTlut);
        };
#endif

        class ResTexObj : public ResCommon<ResTexObjData> {
        public:
            inline ResTexObj(void* data) : ResCommon(data) {}

            GXTexObj* GetTexObj(GXTexMapID);
            // Added locally: the movie material setup.
            void Invalidate(GXTexMapID id);
            void Validate(GXTexMapID id);
            bool IsValidTexObj(GXTexMapID) const;
        };

        struct GenModeData {
            u8 m_numTexGens;
            u8 m_numLightChans;
            u8 m_activeTevStages;
            u8 m_numIndTexStages;
        };
        struct MiscData {
            u8 m_depthTestBeforeTexture;
            s8 m_lightSet;
            s8 m_fogSet;
            u8 m_pad;
            u8 m_indirectMethod1;
            u8 m_indirectMethod2;
            u8 m_indirectMethod3;
            u8 m_indirectMethod4;
            s8 m_normMapRefLight1;
            s8 m_normMapRefLight2;
            s8 m_normMapRefLight3;
            s8 m_normMapRefLight4;
        };

        struct ResMatData {
            u32 m_size;
            s32 m_offToMdl;
            s32 m_name;
            u32 m_id;
            u32 m_flags;

            GenModeData m_genData;
#ifdef NW4R_G3D_RES_MAT_CULL_MODE
            // Opt-in per unit (sora_melee gr_gimmick.cpp): the cull mode word that belongs here (ogws' ResGenModeData).
            // Without it the fields below up to m_offToMatRefs sit 4 bytes early and m_offToFurData fills the gap.
            u32 m_cullMode;
#endif
            MiscData m_misc;

            s32 m_offToShaders;
            u32 m_numTextures;
            s32 m_offToMatRefs;

#ifndef NW4R_G3D_RES_MAT_CULL_MODE
            s32 m_offToFurData;
#endif
            s32 m_offToUserDataoffToUserData;
            s32 m_offToDisplayLists; // the display-list block (ogws' toResMatDLData): holds the TEV colours at +0x20

            ResTexObjData m_resTexObjData;

            char _320[100];

            ResTexSrtData m_resTexSrtData;


        };
        static_assert(sizeof(ResMatData) == 1008, "Class is wrong size!");
        // there may be more after this? Check the file format. This is just to verify that offsets are correct
        // Needs verification

        struct ResTevColorDL {
            union {
                struct
                {
                    u8 m_tevColor[3][20];
                    u8 _padding[4];
                    u8 m_tevKColor[4][10];
                    u8 _padding2[0x18];
                } dl;
                u8 data[0x80];
            };
        };

        class ResMatTevColor : public ResCommon<ResTevColorDL> {
        private:
        public:
            inline ResMatTevColor() : ResCommon() {}
            inline ResMatTevColor(void* data) : ResCommon(data) {}
            void GXSetTevColor(GXTevRegID id, GXColor color);
            // Added locally: the movie material setup.
            void GXSetTevColorS10(GXTevRegID id, GXColorS10 color);
            void GXSetTevKColor(GXTevKColorID id, GXColor color);
            bool GXGetTevColor(GXTevRegID id, GXColor* color) const; // Added locally: the stage code reads the base colour of the material.
            void DCStore(bool sync); // Added locally: the stage code flushes the colour display list after editing it.
        };

#ifdef SO_COLOR_BLEND_MODULE_IMPL_UNIT
        // Material accessors from ogws/nw4r/g3d/res/g3d_resmat.h and g3d_restev.h.
        class ResMatMisc : public ResCommon<MiscData> {
        public:
            void SetLightSetIdx(int index);
        };

        class ResGenMode : public ResCommon<GenModeData> {
        public:
            void GXSetNumTevStages(u8 num);
        };

        struct ResTevData {
            u32 size;
            s32 toResMdlData;
            u32 id;
            u8 nStages;
        };

        class ResTev : public ResCommon<ResTevData> {
        public:
            u8 GetNumTevStages() const { return ref().nStages; }
            bool GXGetTevColorIn(GXTevStageID stage, GXTevColorArg* a, GXTevColorArg* b,
                                 GXTevColorArg* c, GXTevColorArg* d) const;
            bool GXGetTevKColorSel(GXTevStageID stage, GXTevKColorSel* sel) const;
        };
#endif

        class ResMat : public ResCommon<ResMatData> {
        public:
            inline ResMat() : ResCommon() {}
            inline ResMat(void* data) : ResCommon(data) {}

            void Bind(const nw4r::g3d::ResFile file);
            void Release();
            void ForceBindTex(ResTex,const char*);
            void DCStore(bool sync);
            class ResTev GetResTev(); // Added locally.
            // Added locally (ogws' ResMat::GetResMatTevColor): the TEV colours sit 0x20 bytes into the material's display-list block.
            ResMatTevColor GetResMatTevColor() {
                u8* dl = NULL;
                if (ref().m_offToDisplayLists != 0) {
                    dl = (u8*)ptr() + ref().m_offToDisplayLists;
                }
                return ResMatTevColor(dl + 0x20);
            }
        };
    } // namespace g3d
} // namespace nw4r

// BYTES: set_pos subtracts the attach point with each paired-single value in its own register.
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define NW4R_G3D_RES_MAT_CULL_MODE // the material header with its cull mode word
#include <gr/collision/gr_collision.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <ec/ec_mgr.h>
#include <ef/ef_effect.h>
#include <ef/ef_particle.h>
#include <gf/gf_model.h>
#include <mt/mt_matrix.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>
#include <ut/ut_nw.h>
#include <gf/gf_archive.h>
#include <gf/gf_copyefb.h>

void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* mdl, u32 nodeId, const Matrix* mtx);
void gfMemFill(void* dst, u8 value, u32 size);

// Starts effect index of resource as handle: stores the transform and the model objects, then creates the
// particle set named by the effect row and copies the given transform into it.
void ecEffectWork::start(u32 handle, u32 mask, ecResource* resource, u32 index, const Vec3f* pos, const Vec3f* rot,
                         const Vec3f* scale, nw4r::g3d::ScnGroup* group, nw4r::g3d::ScnMdl* model,
                         gfModelAnimation* animation, ecScnObjCallback* callback, s32 delay, bool flat,
                         bool screen, bool noFog) {
    __typeof__(resource->unkC->unk10[0])* row = &resource->unkC->unk10[index];
    unk7C = handle;
    unk78 = mask;
    unk80 = 0;
    unk30 = resource;
    unk2C = index;
    unk24 = 0;
    unk28 = 0;
    unk34_ = NULL;
    unk38 = 0;
    unk40 = group;
    unk44 = model;
    unk48 = animation;
    unk4C = callback;
    unk3C = delay;
    unk58 = 0;
    unk59 = 0;
    unk5B = 1;
    unk5A = 1;
    if (pos != NULL) {
        m_pos = *pos;
    } else {
        m_pos = Vec3f(0.0f, 0.0f, 0.0f);
    }
    if (rot != NULL) {
        m_rot = *rot;
    } else {
        m_rot = Vec3f(0.0f, 0.0f, 0.0f);
    }
    if (scale != NULL) {
        m_scale = *scale;
    } else {
        m_scale = Vec3f(1.0f, 1.0f, 1.0f);
    }
    unk50 = NULL;
    int flags;
    if (flat) {
        flags = 0x100;
    } else {
        flags = screen ? 0x200 : 0;
    }
    unk56 = flags;
    if (noFog) {
        unk56 = (u16)flags | 0x400;
    }
    if (row->m_flags & 0x80) {
        unk56 |= 0x4000;
    }
    m_groundHandle = grCollisionHandle();
    unk64 = NULL;
    unk68 = NULL;
    unk70 = NULL;
    unk74 = NULL;
    if (unk44 != NULL) {
        Matrix mtx(true);
        mtx.setSRT(m_scale, m_rot, m_pos);
        ScnMdl_SetNodeMtx(unk44, 0, &mtx);
        unk44->SetScnObjOption(2, 0);
        unk44->G3dProc(1, 0, 0);
        nwSMSetVisibility(unk44, false);
        if (row->unk8 != 0) {
            u8* record = (u8*)unk30->unkC + row->unk8;
            unk38 += record[4];
        }
    }
    if (row->unk4 != 0) {
        unk38++;
    }
    if (unk38 != 0) {
        unk34_ = new (Heaps::Effect) efEffect*[unk38];
        if (unk34_ != NULL) {
            gfMemFill(unk34_, 0, unk38 * sizeof(efEffect*));
        }
    }
    if (row->unk4 != 0 && unk34_ != NULL) {
        u8 group = (unk56 & 0x100) ? 2 : ((unk56 >> 9) & 1) == 0;
        unk34_[unk38 - 1] = efParticle::create((const char*)unk30->unkC + row->unk4, group);
        if (unk34_[unk38 - 1] != NULL) {
            if (unk56 & 0x400) {
                unk34_[unk38 - 1]->unkD_b5 = true;
            }
            unk34_[unk38 - 1]->m_state = 3;
            if (pos != NULL) {
                unk34_[unk38 - 1]->m_trans = m_pos;
            }
            if (rot != NULL) {
                unk34_[unk38 - 1]->m_rot = m_rot;
            }
            if (scale != NULL) {
                unk34_[unk38 - 1]->m_scale = m_scale;
            }
        }
    }
}

void ecEffectWork::render() {
    if (unk24 == 2) {
        unk24 = 3;
    }
}

void ecEffectWork::release(bool p1) {
    if (unk44 != NULL) {
        if (unk40 != NULL) {
            unk40->Remove(unk44);
            unk40 = NULL;
        }
        if (unk4C != NULL) {
            if (unk4C != NULL) {
                delete unk4C;
                unk4C = NULL;
            }
        }
        if (unk48 != NULL) {
            gfModelAnimation::unbind(unk44);
            gfModelAnimation* anim = unk48;
            if (anim->m_anmObjChrRes != NULL) {
                anim->m_anmObjChrRes->Destroy();
            }
            if (anim->m_anmObjVisRes != NULL) {
                anim->m_anmObjVisRes->Destroy();
            }
            if (anim->m_anmObjTexPatRes != NULL) {
                anim->m_anmObjTexPatRes->Destroy();
            }
            if (anim->m_anmObjTexSrtRes != NULL) {
                anim->m_anmObjTexSrtRes->Destroy();
            }
            if (anim->m_anmObjMatClrRes != NULL) {
                anim->m_anmObjMatClrRes->Destroy();
            }
            if (anim->m_anmObjShpRes != NULL) {
                anim->m_anmObjShpRes->Destroy();
            }
            if (anim->m_resFile.ptr() != NULL) {
                if ((u8)anim->_spacer[0] != 0) {
                    gfHeapManager::free(anim->m_resFile.ptr());
                    anim->m_resFile = nw4r::g3d::ResFile((void*)NULL);
                }
            }
            anim->m_anmObjChrRes = NULL;
            anim->m_anmObjVisRes = NULL;
            anim->m_anmObjTexPatRes = NULL;
            anim->m_anmObjTexSrtRes = NULL;
            anim->m_anmObjMatClrRes = NULL;
            anim->m_anmObjShpRes = NULL;
            gfHeapManager::free(unk48);
            unk48 = NULL;
        }
        unk44->Destroy();
        unk44 = NULL;
    }
    if (p1 == true && unk34_ != NULL) {
        for (u32 i = 0; i < unk38; i++) {
            if (unk34_[i] != NULL) {
                unk34_[i]->endForce();
                unk34_[i] = NULL;
            }
        }
    }
    if (unk34_ != NULL) {
        delete[] unk34_;
        unk34_ = NULL;
    }
}

void ecEffectWork::pause() {
    if (!(unk58 & 8)) {
        unk58 = (unk58 & ~2) | 4;
    }
}

void ecEffectWork::play() {
    if (!(unk58 & 8)) {
        unk58 = (unk58 & ~4) | 2;
    }
}

void ecEffectWork::end(bool p1, bool p2) {
    if (!(unk58 & 0x10)) {
        if (p1) {
            if (unk34_ != NULL) {
                for (u32 i = 0; i < unk38; i++) {
                    if (unk34_[i] != NULL) {
                        unk34_[i]->endForce();
                        unk34_[i] = NULL;
                    }
                }
            }
        }
        if (p2 || unk3C < 0) {
            unk3C = 0;
        }
        unk58 = 8;
        if (p1 == true && p2 == true) {
            if (unk44 != NULL) {
                nwSMSetVisibility(unk44, false);
                if (unk4C != NULL) {
                    unk4C->SetCallbackCondition(false);
                }
                if (unk40 != NULL) {
                    unk40->Remove(unk44);
                    unk40 = NULL;
                }
            }
            unk58 = (unk58 | 0x10) & ~0x20;
        } else if (!p1) {
            unk58 |= 0x20;
        }
    }
}

void ecEffectWork::set_parent(nw4r::g3d::ScnMdl* p1, const char* p2, bool p3) {
    nw4r::g3d::ResMdl mdl = p1->m_resMdl;
    nw4r::g3d::ResNode node = mdl.GetResNode(p2);
    u32 idx = node.IsValid() ? (u16)node.GetID() : 0;
    set_parent(p1, idx, p3);
}

void ecEffectWork::set_parent(nw4r::g3d::ScnMdl* p1, u32 p2, bool p3) {
    unk50 = p1;
    if (p1 != NULL) {
        unk54 = p2;
        unk56 &= ~1;
        if (p3) {
            unk56 |= 1;
        }
        init_attach();
    }
}

// Attaches the effect to the floor line of lineWork (once): keeps a handle to its collision and the position of the
// effect along the line (0 at point 0, 1 at point 1), and makes m_pos relative to that point.
void ecEffectWork::set_ground_attach(grCollisionLineWork* lineWork) {
    if (unk64 == NULL) {
        const grCollisionLineWork* work = lineWork; // MATCH-ONLY: the const view keeps the second read of the line
        grCollisionLine* line;
        bool valid = false;
        if (work->m_collisionLine != NULL && work->m_collisionJoint != NULL && work->m_collision != NULL) {
            valid = true;
        }
        if (valid) {
            grCollision* collision = lineWork->m_collision;
            grCollisionJoint* joint = lineWork->m_collisionJoint;
            line = lineWork->m_collisionLine;
            unk68 = joint;
            unk64 = line;
            if (collision == NULL || joint == NULL || line == NULL) {
                unk64 = NULL;
            } else if (collision->m_vtxPositions == NULL) {
                unk64 = NULL;
            } else {
                m_groundHandle = grCollisionHandle((u16*)collision);
                Vec2f dir;
                Vec2f p0;
                p0 = collision->m_vtxPositions[(u16)unk64->m_point0Index * 2];
                Vec2f p1;
                p1 = collision->m_vtxPositions[(u16)unk64->m_point1Index * 2];
                dir = p1 - p0;
                float lenSq = dir.lengthSq();
                if (lenSq < 0.0001f) {
                    unk6C = 0.0f;
                } else {
                    Vec2f rel;
                    rel = Vec2f(m_pos.m_x - p0.m_x, m_pos.m_y - p0.m_y);
                    if (rel.lengthSq() < 0.0001f) {
                        unk6C = 0.0f;
                    } else {
                        unk6C = (dir.m_x * rel.m_x + dir.m_y * rel.m_y) / lenSq;
                    }
                }
                dir = dir * unk6C + p0;
                Vec3fSub(&m_pos, &m_pos, &Vec3f(dir.m_x, dir.m_y, 0.0f));
            }
        }
    }
}

void ecEffectWork::set_delay(int frames) {
    if (unk24 != 0) {
        return;
    }
    unk28 = -frames;
}

void ecEffectWork::set_visible(bool visible) {
    if (visible) {
        unk56 &= ~0x8000;
        if (unk28 < 0) {
            return;
        }
        if (unk44 != NULL && unk3C != 0) {
            nwSMSetVisibility(unk44, true);
        }
        if (unk34_ != NULL) {
            for (u32 i = 0; i < unk38; i++) {
                if (unk34_[i] != NULL) {
                    unk34_[i]->unkD_b6 = true;
                }
            }
        }
    } else {
        unk56 |= 0x8000;
        if (unk44 != NULL) {
            nwSMSetVisibility(unk44, false);
        }
        if (unk34_ != NULL) {
            for (u32 i = 0; i < unk38; i++) {
                if (unk34_[i] != NULL) {
                    unk34_[i]->unkD_b6 = false;
                }
            }
        }
    }
}

void ecEffectWork::set_rot(const Vec3f* rot) {
    m_rot = *rot;
    if (unk64 == 0 && unk50 == NULL && unk44 != NULL) {
        Matrix mtx(true);
        mtx.setSRT(m_scale, m_rot, m_pos);
        ScnMdl_SetNodeMtx(unk44, 0, &mtx);
    }
    if (unk30->unkC->unk10[unk2C].unk4 != 0 && unk34_ != NULL) {
        efEffect* effect = unk34_[unk38 - 1];
        if (effect != NULL) {
            effect->m_rot = m_rot;
        }
    }
}

void ecEffectWork::set_scl(const Vec3f* scale) {
    m_scale = *scale;
    if (unk64 == 0 && unk50 == NULL && unk44 != NULL) {
        Matrix mtx(true);
        mtx.setSRT(m_scale, m_rot, m_pos);
        ScnMdl_SetNodeMtx(unk44, 0, &mtx);
    }
    if (unk30->unkC->unk10[unk2C].unk4 != 0 && unk34_ != NULL) {
        efEffect* effect = unk34_[unk38 - 1];
        if (effect != NULL) {
            effect->m_scale = m_scale;
        }
    }
}

extern "C" void fn_800613B8(Matrix*, nw4r::g3d::ScnMdlSimple*, unsigned short, const Vec3f*, const Vec3f*, const Vec3f*);

void ecEffectWork::renew_attach() {
    __typeof__(unk30->unkC->unk10[0])* entry = &unk30->unkC->unk10[unk2C];
    if (unk50 != NULL) {
        Matrix mtx(true);
        if (!(unk56 & 1)) {
            if (unk3C != 0 && unk44 != NULL) {
                fn_800613B8(&mtx, unk50, unk54, &m_scale, &m_rot, &m_pos);
                ScnMdl_SetNodeMtx(unk44, 0, &mtx);
            }
        } else {
            fn_800613B8(&mtx, unk50, unk54, &m_scale, &m_rot, &m_pos);
            Vec3f pos = mtx.getTranslation();
            if (unk3C != 0 && unk44 != NULL) {
                mtx.setSRT(m_scale, m_rot, pos);
                ScnMdl_SetNodeMtx(unk44, 0, &mtx);
            }
            if (entry->unk4 != 0 && unk34_ != NULL) {
                efEffect* effect = unk34_[unk38 - 1];
                if (effect != NULL) {
                    effect->m_trans = pos;
                }
            }
        }
    } else if (unk64 != NULL && m_groundHandle.isValid()) {
        grCollision* collision = m_groundHandle.getCollision();
        if (collision->m_vtxPositions != NULL) {
            Vec3f world;
            Vec2f point;
            Vec2f p0;
            p0 = collision->m_vtxPositions[(u16)unk64->m_point0Index * 2];
            Vec2f p1;
            p1 = collision->m_vtxPositions[(u16)unk64->m_point1Index * 2];
            point = (p1 - p0) * unk6C + p0;
            world = Vec3f(m_pos.m_x + point.m_x, m_pos.m_y + point.m_y, m_pos.m_z);
            if (unk3C != 0 && unk44 != NULL) {
                Matrix mtx(true);
                mtx.setSRT(m_scale, m_rot, world);
                ScnMdl_SetNodeMtx(unk44, 0, &mtx);
            }
            if (entry->unk4 != 0 && unk34_ != NULL) {
                efEffect* effect = unk34_[unk38 - 1];
                if (effect != NULL) {
                    effect->m_trans = world;
                }
            }
        }
    }
}

void ecEffectWork::set_pos(const Vec3f* pos) {
    m_pos = *pos;
    if (unk64 != NULL) {
        if (!m_groundHandle.isValid()) {
            end(true, true);
        } else {
            grCollision* collision = m_groundHandle.getCollision();
            if (!collision->m_isEnabled || !unk68->m_0x54_4) {
                end(true, true);
            } else if (collision->m_vtxPositions == NULL) {
                end(true, true);
            } else {
                Vec2f point;
                Vec2f p0;
                p0 = collision->m_vtxPositions[(u16)unk64->m_point0Index * 2];
                Vec2f p1;
                p1 = collision->m_vtxPositions[(u16)unk64->m_point1Index * 2];
                point = (p1 - p0) * unk6C + p0;
                Vec3f offset(point, 0.0f);
                Vec3fSub(&m_pos, &m_pos, &offset);
            }
        }
    } else if (unk50 == NULL) {
        if (unk44 != NULL) {
            Matrix mtx(true);
            mtx.setSRT(m_scale, m_rot, m_pos);
            ScnMdl_SetNodeMtx(unk44, 0, &mtx);
        }
        if (unk30->unkC->unk10[unk2C].unk4 != 0 && unk34_ != NULL) {
            efEffect* effect = unk34_[unk38 - 1];
            if (effect != NULL) {
                effect->m_trans = m_pos;
            }
        }
    }
}

void ecEffectWork::set_mdl_texpat(u32 patIndex) {
    if (unk48 == NULL) {
        return;
    }
    if (unk48->m_anmObjTexPatRes == NULL) {
        return;
    }
    unk56 |= 8;
    unk48->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    unk48->m_anmObjTexPatRes->SetFrame((float)patIndex);
}

void ecEffectWork::set_mdl_frame(float frame, s8 flags) {
    if (unk48 == NULL) {
        return;
    }
    if ((u8)flags == 0xFF) {
        unk48->setFrame(frame);
    } else {
        if (flags & 1) {
            if (unk48->m_anmObjChrRes != NULL) {
                unk48->m_anmObjChrRes->SetFrame(frame);
            }
        }
        if (flags & 2) {
            if (unk48->m_anmObjVisRes != NULL) {
                unk48->m_anmObjVisRes->SetFrame(frame);
            }
        }
        if (flags & 4) {
            if (unk48->m_anmObjTexPatRes != NULL) {
                unk48->m_anmObjTexPatRes->SetFrame(frame);
            }
        }
        if (flags & 8) {
            if (unk48->m_anmObjTexSrtRes != NULL) {
                unk48->m_anmObjTexSrtRes->SetFrame(frame);
            }
        }
        if (flags & 0x10) {
            if (unk48->m_anmObjMatClrRes != NULL) {
                unk48->m_anmObjMatClrRes->SetFrame(frame);
            }
        }
        if (flags & 0x20) {
            if (unk48->m_anmObjShpRes != NULL) {
                unk48->m_anmObjShpRes->SetFrame(frame);
            }
        }
    }
    unk3C = -1;
}

void ecEffectWork::set_mdl_calc_mtx(void (*callback)(nw4r::g3d::ScnMdl*, void*), void* arg) {
    unk56 |= 0x80;
    if (callback == NULL) {
        return;
    }
    unk70 = callback;
    unk74 = arg;
}

void ecEffectWork::change_mdl_tex(const char* matName, const char* texName, nw4r::g3d::ResFile* resFile, int filter) {
    if (unk44 == NULL) {
        return;
    }
    unk30->change_tex(unk44, unk2C, matName, texName, resFile, filter);
}

void ecEffectWork::set_slow_rate(u32 rate) {
    unk5B = rate > 1 ? rate : 1;
}

void ScnObj_DisableCallbackExecOp(nw4r::g3d::ScnObj*, u32);
void ScnObj_DisableCallbackTiming(nw4r::g3d::ScnObj*, u32);

ecScnObjCallback::~ecScnObjCallback() {
    if (unk4 != NULL) {
        if (unk4 != NULL) {
            unk4->m_callback = NULL;
            ScnObj_DisableCallbackExecOp(unk4, 1);
            ScnObj_DisableCallbackExecOp(unk4, 4);
            ScnObj_DisableCallbackTiming(unk4, 4);
        }
        unk4 = NULL;
    }
}

void ecResource::set_file_img(void* image, int size, u32 id) {
    unk0 = new (static_cast<HeapType>(g_ecMgr->unk44)) gfArchive;
    if (unk0 == NULL) {
        release(false);
        return;
    }
    unk0->setFileImage(image, size, static_cast<HeapType>(g_ecMgr->unk44));
    unk14 = 2;
    regist(id);
}

void ecEffectWork::set_mdl_enable_update(bool enable, s8 flags) {
    if (unk48 == NULL) {
        return;
    }
    if ((u8)flags == 0xFF) {
        if (enable) {
            unk56 &= ~0x7E;
        } else {
            unk48->setUpdateRate(0.0f);
            unk56 |= 0x7E;
        }
    } else {
        if (flags & 1) {
            if (unk48->m_anmObjChrRes != NULL) {
                if (enable) {
                    unk56 &= ~2;
                } else {
                    unk48->m_anmObjChrRes->SetUpdateRate(0.0f);
                    unk56 |= 2;
                }
            }
        }
        if (flags & 2) {
            if (unk48->m_anmObjVisRes != NULL) {
                if (enable) {
                    unk56 &= ~4;
                } else {
                    unk48->m_anmObjVisRes->SetUpdateRate(0.0f);
                    unk56 |= 4;
                }
            }
        }
        if (flags & 4) {
            if (unk48->m_anmObjTexPatRes != NULL) {
                if (enable) {
                    unk56 &= ~8;
                } else {
                    unk48->m_anmObjTexPatRes->SetUpdateRate(0.0f);
                    unk56 |= 8;
                }
            }
        }
        if (flags & 8) {
            if (unk48->m_anmObjTexSrtRes != NULL) {
                if (enable) {
                    unk56 &= ~16;
                } else {
                    unk48->m_anmObjTexSrtRes->SetUpdateRate(0.0f);
                    unk56 |= 16;
                }
            }
        }
        if (flags & 16) {
            if (unk48->m_anmObjMatClrRes != NULL) {
                if (enable) {
                    unk56 &= ~32;
                } else {
                    unk48->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                    unk56 |= 32;
                }
            }
        }
        if (flags & 32) {
            if (unk48->m_anmObjShpRes != NULL) {
                if (enable) {
                    unk56 &= ~64;
                } else {
                    unk48->m_anmObjShpRes->SetUpdateRate(0.0f);
                    unk56 |= 64;
                }
            }
        }
    }
}

void ecEffectWork::update_odd(float frames) {
    if (unk5A > 1) {
        frames *= 1.0f / unk5A;
    }
    switch (unk24) {
    case 1:
        if (!(unk58 & 0x10)) {
            renew_attach();
            if (unk44 != NULL && unk3C != 0) {
                if (unk58 & 1) {
                    if (unk48 != NULL && !(unk56 & 0x7E)) {
                        unk48->setUpdateRate(0.0f);
                    }
                } else if (unk48 != NULL) {
                    if (!(unk56 & 0x7E)) {
                        unk48->setUpdateRate(frames);
                    } else {
                        if (!(unk56 & 2) && unk48->m_anmObjChrRes != NULL) {
                            unk48->m_anmObjChrRes->SetUpdateRate(frames);
                        }
                        if (!(unk56 & 4) && unk48->m_anmObjVisRes != NULL) {
                            unk48->m_anmObjVisRes->SetUpdateRate(frames);
                        }
                        if (!(unk56 & 8) && unk48->m_anmObjTexPatRes != NULL) {
                            unk48->m_anmObjTexPatRes->SetUpdateRate(frames);
                        }
                        if (!(unk56 & 0x10) && unk48->m_anmObjTexSrtRes != NULL) {
                            unk48->m_anmObjTexSrtRes->SetUpdateRate(frames);
                        }
                        if (!(unk56 & 0x20) && unk48->m_anmObjMatClrRes != NULL) {
                            unk48->m_anmObjMatClrRes->SetUpdateRate(frames);
                        }
                        if (!(unk56 & 0x40) && unk48->m_anmObjShpRes != NULL) {
                            unk48->m_anmObjShpRes->SetUpdateRate(frames);
                        }
                    }
                }
                unk44->UpdateFrame();
                unk44->SetScnObjOption(2, 0);
                unk44->G3dProc(1, 0, 0);
                unk44->SetScnObjOption(2, 1);
                if ((unk56 & 0x80) && unk70 != NULL) {
                    unk70(unk44, unk74);
                }
            }
        }
        break;
    }
}

// TODO: clean up, give variables real names
extern "C" void fn_8006544C(void) {}

extern "C" void fn_80065450(void) {}

extern "C" void fn_80065454(void) {}

extern "C" {
extern void* g_effectTable;
// gfEffectList::registResource (gf_draw.cpp stand-in)
void fn_8001ACC4(void* list, const char* name, void* ptcl, void* tex, bool isCommon);
int sprintf(char*, const char*, ...);
}

// Registers resource id: its particle and texture files with the effect list (as "id<id>"), then binds every model
// file named by the effect rows, once per model slot, to the resource's texture file.
void ecResource::regist(u32 id) {
    void* ptcl;
    void* tex;
    void* effectTable = g_effectTable;
    unk10 = id;
    unkC = (__typeof__(unkC))unk0->getData(Data_Type_Misc, 0, 0xFFFE);
    if (effectTable) {
        ptcl = unk0->getData(Data_Type_Misc, 1, 0xFFFE);
        tex = unk0->getData(Data_Type_Misc, 2, 0xFFFE);
        if (ptcl) {
            char name[16];
            sprintf(name, "id%d", unk10);
            fn_8001ACC4(effectTable, name, ptcl, tex, id == 0);
        }
    }
    void* texData = unk0->getData(Data_Type_Tex, 0, 0xFFFE);
    unk4 = NULL;
    unk8 = NULL;
    if (texData) {
        unk8 = new (static_cast<HeapType>(g_ecMgr->unk44)) nw4r::g3d::ResFile(texData);
        if (unk8) {
            nw4r::g3d::ResFile::Init(unk8);
            if (unkC->m_modelFileCount) {
                u8* bound = new (Heaps::Effect) u8[unkC->m_modelFileCount];
                if (bound) {
                    unk4 = new (static_cast<HeapType>(g_ecMgr->unk44)) nw4r::g3d::ResFile[unkC->m_modelFileCount];
                    if (unk4) {
                        int i;
                        __typeof__(unkC->unk10[0])* row = unkC->unk10;
                        gfMemFill(bound, 0, unkC->m_modelFileCount);
                        for (i = 0; i < unkC->m_rowCount; i++, row++) {
                            if (row->unk0 >= 0 && !bound[row->unk2]) {
                                bound[row->unk2] = 1;
                                nw4r::g3d::ResFile& dst = unk4[row->unk2];
                                nw4r::g3d::ResFile* texFile = unk8;
                                nw4r::g3d::ResFile file(unk0->getData(Data_Type_Model, row->unk0, 0xFFFE));
                                void* data = file.ptr();
                                if (data) {
                                    if (!texFile->ptr()) {
                                        nw4r::g3d::ResFile::Init(&file);
                                        file.Bind(file);
                                    } else {
                                        nw4r::g3d::ResFile::Init(&file);
                                        file.Bind(*texFile);
                                    }
                                    dst = nw4r::g3d::ResFile(data);
                                }
                            }
                        }
                    }
                }
                if (bound) {
                    delete bound;
                }
            }
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_80065300 {
struct Mtx34S { float m[3][4]; };

extern "C" {
extern Mtx34S lbl_80497810;
extern const float lbl_805A1980;
void PSMTXIdentity(Mtx34S*);
void PSMTXConcat(Mtx34S*, Mtx34S*, Mtx34S*);
}

// TODO: clean up, give variables real names
extern "C" void fn_80065300(void*, int kind, void*, void*, Mtx34S* m) {
    switch (kind) {
    case 1: {
        Mtx34S tmp;
        lbl_80497810 = *m;
        PSMTXIdentity(&tmp);
        float s = lbl_805A1980;
        tmp.m[0][2] *= s;
        tmp.m[1][2] *= s;
        tmp.m[2][2] *= s;
        PSMTXConcat(m, &tmp, m);
        break;
    }
    case 4:
        *m = lbl_80497810;
        break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_80063538 {

using namespace nw4r::g3d;

class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(float);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10(ResMdl);
};

struct Owner {
    char pad[0x3c];
    int current;
    char pad2[4];
    ScnMdl* model;
    gfModelAnimation* animation;
};

extern "C" {
void* GetResAnmChr__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
void* GetResAnmVis__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
void* GetResAnmTexPat__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
void* GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
void* GetResAnmClr__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
void* GetResAnmShp__Q34nw4r3g3d7ResFileCFUl(ResFile*, u32);
AnmObjShpRes* Construct__Q34nw4r3g3d12AnmObjShpResFP12MEMAllocatorPiQ34nw4r3g3d9ResAnmShpQ34nw4r3g3d6ResMdlb(MEMAllocator*, int*, ResAnmShp, ResMdl, bool);
extern float lbl_805A1958;
}

// TODO: clean up, give variables real names
inline void chrInner(u32 index, ResMdl model, gfModelAnimation* a) {
    int size;
    ResAnmChr anim(GetResAnmChr__Q34nw4r3g3d7ResFileCFUl(&a->m_resFile, index));
    MEMAllocator* alloc = gfHeapManager::getMEMAllocator((Heaps::HeapType)3);
    if (anim.IsValid()) {
        AnmObjChrRes* obj = AnmObjChrRes::Construct(alloc, &size, anim, model, false);
        if (obj) {
            obj->Bind(model);
            if (a->m_anmObjChrRes)
                a->m_anmObjChrRes->Destroy();
            a->m_anmObjChrRes = obj;
        }
    }
}

inline void chr(u32 index, ResMdl model, gfModelAnimation* a) {
    if (index < a->m_resFile.GetResAnmChrNumEntries())
        chrInner(index, model, a);
}

// TODO: clean up, give variables real names
inline void visInner(ResMdl model, u32 index, gfModelAnimation* a) {
    int size;
    AnmObjVisRes* obj;
    void* anim = GetResAnmVis__Q34nw4r3g3d7ResFileCFUl(&a->m_resFile, index);
    MEMAllocator* alloc = gfHeapManager::getMEMAllocator((Heaps::HeapType)3);
    if (anim) {
        obj = AnmObjVisRes::Construct(alloc, &size, ResAnmVis(anim), model);
        if (obj) {
            obj->Bind(model);
            if (a->m_anmObjVisRes)
                a->m_anmObjVisRes->Destroy();
            a->m_anmObjVisRes = obj;
        }
    }
}

inline void vis(gfModelAnimation* a, void* model, u32 index) {
    if (index < a->m_resFile.GetResAnmVisNumEntries())
        visInner(ResMdl(model), index, a);
}

#define HELPER(name, count, resource, resType, objType, member) \
inline void name##Inner(u32 index, ResMdl model, gfModelAnimation* a) { \
    int size; \
    resType anim(resource(&a->m_resFile, index)); \
    if (anim.IsValid()) { \
        MEMAllocator* alloc = gfHeapManager::getMEMAllocator((Heaps::HeapType)3); \
        objType* obj = objType::Construct(alloc, &size, anim, model, false); \
        if (obj) { \
            obj->Bind(model); \
            if (a->member) a->member->Destroy(); \
            a->member = obj; \
        } \
    } \
} \
inline void name(u32 index, void* model, gfModelAnimation* a) { \
    if (index < a->m_resFile.count()) \
        name##Inner(index, ResMdl(model), a); \
}

HELPER(pat, GetResAnmTexPatNumEntries, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFUl, ResAnmTexPat,
       AnmObjTexPatRes, m_anmObjTexPatRes)
// TODO: clean up, give variables real names
HELPER(srt, GetResAnmTexSrtNumEntries, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFUl, ResAnmTexSrt,
       AnmObjTexSrtRes, m_anmObjTexSrtRes)
HELPER(clr, GetResAnmClrNumEntries, GetResAnmClr__Q34nw4r3g3d7ResFileCFUl, ResAnmClr,
       AnmObjMatClrRes, m_anmObjMatClrRes)

inline void shpInner(u32& index, ResMdl model, gfModelAnimation* a) {
    int size;
    index = (u32)GetResAnmShp__Q34nw4r3g3d7ResFileCFUl(&a->m_resFile, index);
    if (index) {
        MEMAllocator* alloc = gfHeapManager::getMEMAllocator((Heaps::HeapType)3);
        AnmObjShpRes* obj = Construct__Q34nw4r3g3d12AnmObjShpResFP12MEMAllocatorPiQ34nw4r3g3d9ResAnmShpQ34nw4r3g3d6ResMdlb(alloc, &size, ResAnmShp((void*)index), model, false);
        if (obj) {
            obj->Bind(model);
            if (a->m_anmObjShpRes)
                obj->Destroy();
            a->m_anmObjShpRes = obj;
        }
    }
}

inline void shp(u32& index, void* model, gfModelAnimation* a) {
    if (index < a->m_resFile.GetResAnmShpNumEntries())
        shpInner(index, ResMdl(model), a);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
}

// Switches the effect model's animations (bit 0 chr, 1 vis, 2 texture pattern, 3 texture srt, 4 material color,
// 5 shape) to entry index of the animation file and restarts them.
void ecEffectWork::set_mdl_anm_idx(u32 index, int flags) {
    using namespace jj_80063538;
    void* visModel;
    if (unk48) {
        if (flags & 1) {
            u32 count = unk48->m_resFile.GetResAnmChrNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindNodeAnim(unk44);
                chr(index, *(ResMdl*)((char*)unk44 + 0xe8), unk48);
                unk48->bindNodeAnim(unk44);
                unk48->m_anmObjChrRes->SetFrame(lbl_805A1958);
            }
        }

        if (flags & 2) {
            u32 count = unk48->m_resFile.GetResAnmVisNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindVisibleAnim(unk44);
                visModel = *(void**)((char*)unk44 + 0xe8);
                vis(unk48, visModel, index);
                unk48->bindVisibleAnim(unk44);
                unk48->m_anmObjVisRes->SetFrame(lbl_805A1958);
            }
        }

        if (flags & 4) {
            u32 count = unk48->m_resFile.GetResAnmTexPatNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindTexAnim(unk44);
                visModel = *(void**)((char*)unk44 + 0xe8);
                pat(index, visModel, unk48);
                unk48->bindTexAnim(unk44);
                unk48->m_anmObjTexPatRes->SetFrame(lbl_805A1958);
            }
        }

        if (flags & 8) {
            u32 count = unk48->m_resFile.GetResAnmTexSrtNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindTexSrtAnim(unk44);
                visModel = *(void**)((char*)unk44 + 0xe8);
                srt(index, visModel, unk48);
                unk48->bindTexSrtAnim(unk44);
                unk48->m_anmObjTexSrtRes->SetFrame(lbl_805A1958);
            }
        }

        if (flags & 16) {
            u32 count = unk48->m_resFile.GetResAnmClrNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindMatColAnim(unk44);
                visModel = *(void**)((char*)unk44 + 0xe8);
                clr(index, visModel, unk48);
                unk48->bindMatColAnim(unk44);
                unk48->m_anmObjMatClrRes->SetFrame(lbl_805A1958);
            }
        }

        if (flags & 32) {
            u32 count = unk48->m_resFile.GetResAnmShpNumEntries();
            if ((count << __cntlzw(count ^ index)) >> 31) {
                unk48->unbindShapeAnim(unk44);
                visModel = *(void**)((char*)unk44 + 0xe8);
                shp(index, visModel, unk48);
                unk48->bindShapeAnim(unk44);
                unk48->m_anmObjShpRes->SetFrame(lbl_805A1958);
            }
        }

        unk3C = -1;
    }
}

namespace jj_80061944 {

class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void slot1(int, int, int);
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6(int, int);
    virtual void slot7();
    virtual void slot8(float);
};

struct Entry {
    char pad00[12];
    unsigned int state : 8;
    unsigned int other : 24;
    float value;
    char pad14[8];
    Object_vptr_0* model;
    char pad20[2];
    u16 node;
};

struct Resource {
    char pad00[12];
    char* data;
};

struct TableEntry {
    char pad00[20];
    u32 field14;
    u32 field18;
};

struct AnimResource {
    char pad00[4];
    u8 count;
    char pad05[11];
};

struct AnimEntry {
    u32 name;
    u32 field04;
    u16 frame;
    u16 field0a;
    u32 data;
};

struct FlagBits {
    u16 hi : 6;
    u16 b9 : 1;
    u16 b8 : 1;
    u16 lo : 8;
};

struct Record {
    char pad00[0x24];
    int state;
    int frame;
    int index;
    Resource* resource;
    Entry** entries;
    u32 count;
    int timer;
    int field40;
    Object_vptr_0* model;
    gfModelAnimation* anim;
    void* effect;
    char pad50[6];
    u16 flags;
    u8 mode;
    u8 delay;
    u8 frameCount;
    u8 frameMax;
    grCollisionHandle collision;
    int collisionEnabled;
    void* collisionData;
    char pad6c[4];
    void (*callback)(Object_vptr_0*, void*);
    void* callbackArg;
    char pad78[4];
    int result;
};

extern "C" {
void end__12ecEffectWorkFbb(Record*, int, int);
void pause__8efEffectFv(Entry*);
Entry* create__10efParticleFPCcUc(void*, u8);
int isAlive__10efParticleFv(Entry*);
void stopEmitter__10efParticleFv(Entry*);
void renew_attach__12ecEffectWorkFv(Record*);
void release__12ecEffectWorkFb(Record*, int);
void SetCallbackCondition__16ecScnObjCallbackFb(void*, int);
void UpdateFrame__Q34nw4r3g3d12ScnMdlSimpleFv(void*);
void nwSMSetVisibility__FPQ34nw4r3g3d12ScnMdlSimpleb(void*, bool);
void* GetResNode__Q34nw4r3g3d6ResMdlCFPCc(
    const nw4r::g3d::ResMdl*, const char*);
}

extern const float lbl_805A1958;
extern float lbl_805A195C;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80061944(Record* self, float rate) {
    TableEntry* table =
        (TableEntry*)(self->resource->data + self->index * 16);
    AnimResource* res;
    u32 offset;
    union {
        u32 off;
        Entry* entry;
    } work;
    int waiting = 0;

    if (self->collisionEnabled) {
        if (!self->collision.isValid()) {
            end__12ecEffectWorkFbb(self, 1, 1);
        } else {
            void* col = *(void**)((char*)self + 0x5c);
            if (!((*(u8*)((char*)col + 0x2c) >> 7) & 1) ||
                !((*(u8*)((char*)self->collisionData + 0x54) >> 4) & 1)) {
                end__12ecEffectWorkFbb(self, 1, 1);
            } else if (*(int*)((char*)col + 0x10) == 0) {
                end__12ecEffectWorkFbb(self, 1, 1);
            }
        }
    }

    if (self->mode & 1) {
        if (self->mode & 2) {
            self->mode = 0;
            for (u32 i = 0; i < self->count; ++i) {
                Entry* entry = self->entries[i];
                if (entry)
                    entry->state = 2;
            }
        }
    } else if (self->mode & 4) {
        self->mode = 1;
        for (u32 i = 0; i < self->count; ++i) {
            if (self->entries[i])
                pause__8efEffectFv(self->entries[i]);
        }
    }

    if (!(self->mode & 1)) {
        if (self->delay) {
            --self->delay;
            waiting = 1;
        } else {
            if (self->frameCount != self->frameMax) {
                self->frameCount = self->frameMax;
                if (self->frameMax > 1)
                    self->delay = self->frameMax - 1;
                for (u32 i = 0; i < self->count; ++i) {
                    if (self->entries[i])
                        *((u8*)self->entries[i] + 0x0f) = self->frameCount;
                }
            } else if (self->frameCount > 1) {
                self->delay = self->frameCount - 1;
            }

            if ((u32)self->state < 2 && (self->mode & 0x28) != 8 &&
                self->model && table->field18) {
                u32 i = 0;
                offset = 0;
                res = (AnimResource*)(self->resource->data + table->field18);
                AnimEntry* item = (AnimEntry*)((char*)res + 0x10);
                for (; i < res->count;
                     offset += 4, ++i, item = (AnimEntry*)((char*)item + 0x10)) {
                    if (item->frame == self->frame && item->data) {
                        *(Entry**)((char*)self->entries + offset) =
                            create__10efParticleFPCcUc((char*)res + item->data,
                                (self->flags & 0x100) ? 2
                                    : (((FlagBits*)&self->flags)->b9 ^ 1));
                        if (*(Entry**)((char*)self->entries + offset)) {
                            if (self->flags & 0x400)
                                *((u8*)*(Entry**)((char*)self->entries + offset) + 0x0d) |= 0x20;

                            const char* name = (const char*)res + item->name;
                            work.entry = *(Entry**)((char*)self->entries + offset);
                            Object_vptr_0* model = self->model;
                            work.entry->model = model;
                            void* resource = *(void**)((char*)model + 0xe8);
                            void* node = GetResNode__Q34nw4r3g3d6ResMdlCFPCc(
                                (nw4r::g3d::ResMdl*)&resource, name);
                            work.entry->node = node ? *(u32*)((char*)node + 0x0c) : 0;

                            if (self->flags & 0x8000)
                                *((u8*)*(Entry**)((char*)self->entries + offset) + 0x0d) &= ~0x40;
                            *((u8*)*(Entry**)((char*)self->entries + offset) + 0x0f) = self->frameCount;
                        }
                    }
                }
            }
        }
    }

    if (self->frameCount > 1)
        rate *= lbl_805A195C / (float)self->frameCount;

    switch (self->state) {
    case 0:
        if ((self->mode & 0x28) != 8) {
            if (!waiting && !(self->mode & 1) && self->frame >= 0) {
                if (self->model && !(self->flags & 0x8000)) {
                    nwSMSetVisibility__FPQ34nw4r3g3d12ScnMdlSimpleb(
                        self->model, true);
                    if (self->effect)
                        SetCallbackCondition__16ecScnObjCallbackFb(self->effect, 1);
                }
                if (table->field14 && self->entries) {
                    Entry* entry = self->entries[self->count - 1];
                    if (entry) {
                        entry->state = 1;
                        entry->value = lbl_805A1958;
                        if (self->flags & 0x8000)
                            *((u8*)self->entries[self->count - 1] + 0x0d) &= ~0x40;
                    }
                }
                renew_attach__12ecEffectWorkFv(self);
                self->state = 1;
            }
            break;
        }
        self->state = 1;
    case 1: {
        if (self->mode & 0x20) {
            if (self->entries) {
                for (u32 i = 0; i < self->count; ++i) {
                    if (self->entries[i])
                        stopEmitter__10efParticleFv(self->entries[i]);
                }
            }
            self->mode &= ~0x20;
        }

        int finished = 1;
        if (!(self->mode & 0x10)) {
            renew_attach__12ecEffectWorkFv(self);
            if (self->model) {
                if (self->timer) {
                    if (self->mode & 1) {
                        if (self->anim && !(self->flags & 0x7e))
                            self->anim->setUpdateRate(lbl_805A1958);
                    } else {
                        if (self->anim) {
                            if (!(self->flags & 0x7e)) {
                                self->anim->setUpdateRate(rate);
                            } else {
                                if (!(self->flags & 2) && self->anim->m_anmObjChrRes)
                                    self->anim->m_anmObjChrRes->SetUpdateRate(rate);
                                if (!(self->flags & 4) && self->anim->m_anmObjVisRes)
                                    self->anim->m_anmObjVisRes->SetUpdateRate(rate);
                                if (!(self->flags & 8) && self->anim->m_anmObjTexPatRes)
                                    self->anim->m_anmObjTexPatRes->SetUpdateRate(rate);
                                if (!(self->flags & 0x10) && self->anim->m_anmObjTexSrtRes)
                                    self->anim->m_anmObjTexSrtRes->SetUpdateRate(rate);
                                if (!(self->flags & 0x20) && self->anim->m_anmObjMatClrRes)
                                    self->anim->m_anmObjMatClrRes->SetUpdateRate(rate);
                                if (!(self->flags & 0x40) && self->anim->m_anmObjShpRes)
                                    self->anim->m_anmObjShpRes->SetUpdateRate(rate);
                            }
                        }
                        if (waiting) {
                            finished = 0;
                        } else if (self->timer > 0) {
                            if (--self->timer > 0)
                                finished = 0;
                        } else if (self->timer < 0) {
                            finished = 0;
                        }
                    }

                    UpdateFrame__Q34nw4r3g3d12ScnMdlSimpleFv(self->model);
                    self->model->slot6(2, 0);
                    self->model->slot1(1, 0, 0);
                    self->model->slot6(2, 1);
                    if ((self->flags & 0x80) && self->callback)
                        self->callback(self->model, self->callbackArg);
                }

                if (!self->timer) {
                    nwSMSetVisibility__FPQ34nw4r3g3d12ScnMdlSimpleb(
                        self->model, false);
                    if (self->effect)
                        SetCallbackCondition__16ecScnObjCallbackFb(self->effect, 0);
                }
            }
        }

        if (!(self->mode & 1)) {
            if (self->entries) {
                for (u32 i = 0; i < self->count; ++i) {
                    if (self->entries[i] && isAlive__10efParticleFv(self->entries[i])) {
                        finished = 0;
                        break;
                    }
                }
            }
            if (finished) {
                self->state = 2;
                self->mode |= 0x10;
            }
        }
        break;
    }
    case 3:
        release__12ecEffectWorkFb(self, 1);
        self->result = 0;
        return 1;
    default:
        break;
    }

    if (!waiting && !(self->mode & 1))
        ++self->frame;
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_80062B78 {

namespace nw4r { namespace g3d { class ScnMdlSimple; } }
struct Node {
    char pad[0x1c];
    nw4r::g3d::ScnMdlSimple* model;
    char pad20[2];
    unsigned short index;
    Vec3f position;
    void set(nw4r::g3d::ScnMdlSimple* m, unsigned short i) { model = m; index = i; }
};
struct Entry {
    char pad[4];
    void* value;
    char rest[8];
};
struct Table {
    char pad[0xc];
    Entry* entries;
};
struct Object {
    Vec3f position;
    Vec3f rotation;
    Vec3f scale;
    char pad24[8];
    int entryIndex;
    Table* table;
    Node** nodes;
    int nodeIndex;
    char pad3c[8];
    void* target;
    char pad48[8];
    nw4r::g3d::ScnMdlSimple* model;
    unsigned short index;
    unsigned short flags;
};
extern "C" void fn_800613B8(Matrix*, nw4r::g3d::ScnMdlSimple*, unsigned short, const Vec3f*, const Vec3f*, const Vec3f*);
extern "C" void ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(void*, int, Matrix*);
inline void setPosition(Vec3f& p, float z, float y, float x) { p.m_y = y; p.m_x = x; p.m_z = z; }
extern "C" void init_attach__12ecEffectWorkFv(Object* self) {
    Entry* entry = self->table->entries + self->entryIndex;
    if (!(self->flags & 1)) {
        if (self->target) {
            Matrix m(true);
            fn_800613B8(&m, self->model, self->index, &self->scale, &self->rotation, &self->position);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(self->target, 0, &m);
        }
        if (entry[1].value && self->nodes) {
            Node* node = *(Node**)((char*)(self->nodes + self->nodeIndex) - 4);
            if (node) {
                node->set(self->model, self->index);
            }
        }
    } else {
        Matrix m(true);
        fn_800613B8(&m, self->model, self->index, &self->scale, &self->rotation, &self->position);
        Vec3f pos;
        float z = m.m[2][3];
        float y = m.m[1][3];
        float x = m.m[0][3];
        setPosition(pos, z, y, x);
        if (self->target) {
            m.setSRT(self->scale, self->rotation, pos);
            ScnMdl_SetNodeMtx__FPQ34nw4r3g3d6ScnMdlUlPC6Matrix(self->target, 0, &m);
        }
        if (entry[1].value && self->nodes) {
            Node* node = *(Node**)((char*)(self->nodes + self->nodeIndex) - 4);
            if (node) {
                node->position = pos;
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_80064284 {

extern "C" {

void __dla__FPv(void*);
void __dl__FPv(void*);
void __dt__9gfArchiveFv(void*, int);
void fn_8001AE1C(void*, char*);
int sprintf(char*, const char*, ...);
extern void* g_effectTable;
extern char lbl_8059DAE8;

struct ArchiveData {
    void* f00;
    void* f04;
    void* f08;
    int f0C;
    int f10;
    unsigned char f14;
};

void release__10ecResourceFb(ArchiveData* self, int flag) {
    void* archive = self->f00;
    if (archive != 0) {
        void* heap = g_effectTable;
        if (heap != 0) {
            void* result = ((gfArchive*)archive)->getData(Data_Type_Misc, 1, 0xFFFE);
            ((gfArchive*)self->f00)->getData(Data_Type_Misc, 2, 0xFFFE);
            if (result != 0) {
                char buf[16];
                sprintf(buf, &lbl_8059DAE8, self->f10);
                fn_8001AE1C(heap, buf);
            }
        }
        if (flag != 0) {
            self->f14 = 0xFF;
        }
    }

    void* ptr4 = self->f04;
    if (ptr4 != 0) {
        if (ptr4 != 0) {
            if (ptr4 != 0) {
                __dla__FPv((char*)ptr4 - 0x10);
            }
            self->f04 = 0;
        }
    }

    void* ptr8 = self->f08;
    if (ptr8 != 0) {
        __dl__FPv(ptr8);
        self->f08 = 0;
    }

    void* ptr0 = self->f00;
    if (ptr0 != 0) {
        __dt__9gfArchiveFv(ptr0, 1);
        self->f00 = 0;
    }
}

}
}

// TODO: clean up, give variables real names
namespace jj_8006526C {
extern "C" void ScnObj_EnableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(void*, int);
extern "C" void ScnObj_DisableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(void*, int);
extern "C" void ScnObj_EnableCallbackTiming__FPQ34nw4r3g3d6ScnObjUl(void*, int);
extern "C" void ScnObj_DisableCallbackTiming__FPQ34nw4r3g3d6ScnObjUl(void*, int);

extern "C" void SetCallbackCondition__16ecScnObjCallbackFb(void* arg0, int arg1) {
    void* temp_r5 = *(void**)((char*)arg0 + 0x4);
    if (temp_r5 != 0) {
        if (arg1 != 0) {
            *(void**)((char*)temp_r5 + 0xD4) = arg0;
            ScnObj_EnableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 1);
            ScnObj_EnableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 4);
            ScnObj_EnableCallbackTiming__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 4);
            return;
        }
        *(void**)((char*)temp_r5 + 0xD4) = 0;
        ScnObj_DisableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 1);
        ScnObj_DisableCallbackExecOp__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 4);
        ScnObj_DisableCallbackTiming__FPQ34nw4r3g3d6ScnObjUl(*(void**)((char*)arg0 + 0x4), 4);
    }
}
}


// The palette header of a texture file entry (TEX0 palettes; same fields as st_croll's ResPlttData).
struct ecPlttData {
    char _0[0x10];
    s32 m_dataOffset; // 0x10 where the colors are, relative to the palette
    char _14[4];
    s32 m_format;     // 0x18
    u16 m_numEntries; // 0x1C
};

nw4r::g3d::ResTexObjData* CopiedMatAccess_GetResTexObj(nw4r::g3d::ScnMdl::CopiedMatAccess* access, bool sync);
extern "C" {
bool GetTexObjCIParam__Q34nw4r3g3d6ResTexCFPPvPUsPUsP11_GXCITexFmtPfPfPUc(nw4r::g3d::ResTex* tex, void** image, u16* w,
                                                                           u16* h, GXTexFmt* fmt, f32* minLod,
                                                                           f32* maxLod, GXBool* mipmap);
bool GetTexObjParam__Q34nw4r3g3d6ResTexCFPPvPUsPUsP9_GXTexFmtPfPfPUc(nw4r::g3d::ResTex* tex, void** image, u16* w,
                                                                       u16* h, GXTexFmt* fmt, f32* minLod, f32* maxLod,
                                                                       GXBool* mipmap);
void* GetResTlutObj__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(nw4r::g3d::ScnMdl::CopiedMatAccess* access, bool sync);
GXTlutObj* GetTlut__Q34nw4r3g3d10ResTlutObjF7_GXTlut(void** tlutObj, int id);
ecPlttData* GetResPltt__Q34nw4r3g3d7ResFileCFPCc(nw4r::g3d::ResFile* file, const char* name);
void GXInitTexObjData(GXTexObj* obj, void* image);
void GXInitTexObjFilter(GXTexObj* obj, int minFilter, int magFilter);
}

// Replaces the texture of material matName of the model of row with texName from resFile (or the resource's own
// texture file), palette included; filter forces near filtering.
void ecResource::change_tex(nw4r::g3d::ScnMdl* mdl, u32 row, const char* matName, const char* texName,
                            nw4r::g3d::ResFile* resFile, int filter) {
    if (unkC->unk10[row].unk0 < 0) {
        return;
    }
    nw4r::g3d::ResMdl resMdl = unk4[unkC->unk10[row].unk2].GetResMdl(0);
    nw4r::g3d::ScnMdl::CopiedMatAccess access(mdl, resMdl.GetResMat(matName)->m_id);
    nw4r::g3d::ResTexObj texObj(CopiedMatAccess_GetResTexObj(&access, false));
    GXTexObj* obj = texObj.GetTexObj(GX_TEXMAP0);
    nw4r::g3d::ResTex tex(NULL);
    if (resFile == NULL) {
        resFile = unk8;
    }
    tex = resFile->GetResTex(texName);
    if (tex->m_flags & 1) {
        ecPlttData* pltt = GetResPltt__Q34nw4r3g3d7ResFileCFPCc(resFile, texName);
        void* tlutObjPtr = GetResTlutObj__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
        GXTlutObj* tlut = GetTlut__Q34nw4r3g3d10ResTlutObjF7_GXTlut(&tlutObjPtr, 0);
        GXBool mipmap;
        f32 maxLod;
        f32 minLod;
        GXTexFmt fmt;
        u16 height;
        u16 width;
        void* image;
        GetTexObjCIParam__Q34nw4r3g3d6ResTexCFPPvPUsPUsP11_GXCITexFmtPfPfPUc(&tex, &image, &width, &height, &fmt,
                                                                             &minLod, &maxLod, &mipmap);
        // BYTES: the branchless offset-to-pointer form (null for a zero offset) the original compiles to, as in
        // MuObject::changeMaterialTex.
        s32 offset = pltt->m_dataOffset;
        s32 mask = (-offset | offset) >> 31;
        void* colors = (void*)((u32)((u8*)pltt + offset) & mask);
        GXInitTlutObj(tlut, colors, (GXTlutFmt)pltt->m_format, pltt->m_numEntries);
        GXLoadTlut(tlut, GX_TLUT0);
        GXInitTexObjCI(obj, image, width, height, fmt, GX_CLAMP, GX_CLAMP, mipmap, 0);
        GXLoadTexObj(obj, GX_TEXMAP0);
        if (filter) {
            GXInitTexObjFilter(obj, 0, 0);
        }
        GetResTlutObj__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, false);
        CopiedMatAccess_GetResTexObj(&access, false);
    } else {
        GXBool mipmap;
        f32 maxLod;
        f32 minLod;
        GXTexFmt fmt;
        u16 height;
        u16 width;
        void* image;
        GetTexObjParam__Q34nw4r3g3d6ResTexCFPPvPUsPUsP9_GXTexFmtPfPfPUc(&tex, &image, &width, &height, &fmt, &minLod,
                                                                          &maxLod, &mipmap);
        GXInitTexObjData(obj, image);
        if (filter) {
            GXInitTexObjFilter(obj, 0, 0);
        }
        CopiedMatAccess_GetResTexObj(&access, false);
    }
}

// One texture reference of a material (the material's texture list, 0x34 bytes each).
struct ecMatTexRef {
    s32 m_nameOffset; // texture name, relative to this entry
    u8 _4[0x30];
};

// The shape animation header (the shared nw4r header only describes the frame count).
struct ecAnmShpData {
    u8 _0[0x20];
    u16 m_animLength; // 0x20
    u16 _22;
    s32 m_loopMode; // 0x24
};

extern "C" {
// HYPOTHESIS: make_model (map name), creates the model and its animations for one effect model row.
void fn_80064920(nw4r::g3d::ScnMdl** mdl, gfModelAnimation** anim, ecScnObjCallback** callback,
                 nw4r::g3d::ResFile* file, u32 chr, u32 vis, u32 texPat, u32 texSrt, u32 clr, u32 shp,
                 nw4r::g3d::ScnGroup* group, int heap);
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const nw4r::g3d::ResMdl* mdl);
nw4r::g3d::ResMatData* GetResMat__Q34nw4r3g3d6ResMdlCFUl(const nw4r::g3d::ResMdl* mdl, u32 index);
nw4r::g3d::ResMatData* GetResMat__Q34nw4r3g3d6ResMdlCFi(const nw4r::g3d::ResMdl* mdl, int index);
ecAnmShpData* GetResAnmShp__Q34nw4r3g3d7ResFileCFUl(nw4r::g3d::ResFile* file, u32 index);
int strcmp(const char*, const char*);
// HYPOTHESIS: the type name ("nw4r::g3d::ScnMdl *") a material-access helper template compares its model type with.
extern const char* lbl_8059DAF0;
}

// HYPOTHESIS: the type-name comparison of a material-access helper (compiled as a materialised bool).
static inline bool ecIsSameTypeName(const char* a, const char* b) {
    return strcmp(a, b) == 0;
}

// HYPOTHESIS: parameter roles from the caller (ecMgr::setEffect) and make_model's use of them.
// Map name: ecResource::mk_model. Builds the model of row, points its "FB" textures at the copied EFB and returns
// the frame count of the first animation present (-1 when it loops).
extern "C" void fn_80064398(ecResource* self, nw4r::g3d::ScnMdl** mdl, gfModelAnimation** anim,
                            ecScnObjCallback** extra, int* frameCount, u32 row, nw4r::g3d::ScnGroup* arg, u32 chr, u32 vis, u32 texPat, u32 texSrt, u32 clr,
                            u32 shp) {
    if (self->unk4 == NULL) {
        return;
    }
    __typeof__(self->unkC->unk10[0])* entry = &self->unkC->unk10[row]; // the row record type is unnamed
    if (entry->unk0 < 0) {
        return;
    }
    fn_80064920(mdl, anim, extra, &self->unk4[entry->unk2], chr, vis, texPat, texSrt, clr, shp, arg,
                g_ecMgr->unk48);
    if (*mdl == NULL) {
        return;
    }
    if (self->unk8 != NULL) {
        if (self->unk8->GetResTex("FB").ptr() != NULL) {
            GXTexObj efbTex;
            u32 valid = gfCopyEFBMgr::getInstance()->isValid(1);
            if (valid == true) {
                efbTex = *gfCopyEFBMgr::getInstance()->getCopyEFBTex(1);
            }
            if (valid) {
                nw4r::g3d::ResMdl resMdl = (*mdl)->GetResMdl();
                const char* typeName;
                int m = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl) - 1;
                typeName = lbl_8059DAF0;
                for (; m >= 0; m--) {
                    nw4r::g3d::ResMatData* mat = GetResMat__Q34nw4r3g3d6ResMdlCFUl(&resMdl, m);
                    int t = mat->m_numTextures - 1;
                    if (t >= 0) {
                        for (; t >= 0; t--) {
                            ecMatTexRef* refs = mat->m_offToMatRefs != 0 ? (ecMatTexRef*)((u8*)mat + mat->m_offToMatRefs) : NULL;
                            ecMatTexRef* ref = &refs[static_cast<u32>(t)]; // MATCH-ONLY: the cast colours the offset last
                            const char* name = ref->m_nameOffset != 0 ? (const char*)ref + ref->m_nameOffset : NULL;
                            if (strcmp(name, "FB") != 0) {
                                continue;
                            }
                            u32 id = mat->m_id;
                            nw4r::g3d::ScnMdl::CopiedMatAccess unused(*mdl, id);
                            nw4r::g3d::ResTexObj texObj(NULL);
                            if (ecIsSameTypeName(typeName, typeName)) {
                                nw4r::g3d::ScnMdl::CopiedMatAccess access(*mdl, id);
                                texObj = access.GetResTexObjEx();
                            } else {
                                texObj = nw4r::g3d::ResTexObj(&GetResMat__Q34nw4r3g3d6ResMdlCFi(&resMdl, id)->m_resTexObjData);
                            }
                            if (texObj.ptr() != NULL) {
                                *texObj.GetTexObj((GXTexMapID)t) = efbTex;
                            }
                        }
                    }
                }
            }
        }
    }
    f32 frames;
    s32 loop; // HYPOTHESIS: left unset when the file has none of the animations (the original reads it anyway)
    if (self->unk4[entry->unk2].HasResAnmChr() && self->unk4[entry->unk2].GetResAnmChrNumEntries() > chr) {
        nw4r::g3d::ResAnmChr res = self->unk4[entry->unk2].GetResAnmChr(chr);
        frames = static_cast<s32>(res.ref().m_animLength);
        loop = res.ref().m_loopMode;
    } else if (self->unk4[entry->unk2].HasResAnmVis() && self->unk4[entry->unk2].GetResAnmVisNumEntries() > vis) {
        nw4r::g3d::ResAnmVis res = self->unk4[entry->unk2].GetResAnmVis(vis);
        frames = static_cast<s32>(res.ref().m_animLength);
        loop = res.ref().m_loopMode;
    } else if (self->unk4[entry->unk2].HasResAnmClr() && self->unk4[entry->unk2].GetResAnmClrNumEntries() > clr) {
        nw4r::g3d::ResAnmClr res = self->unk4[entry->unk2].GetResAnmClr(clr);
        frames = static_cast<s32>(res.ref().m_animLength);
        loop = res.ref().m_loopMode;
    } else if (self->unk4[entry->unk2].HasResAnmTexPat() && self->unk4[entry->unk2].GetResAnmTexPatNumEntries() > texPat) {
        nw4r::g3d::ResAnmTexPat res = self->unk4[entry->unk2].GetResAnmTexPat(texPat);
        frames = static_cast<s32>(res.ref().m_animLength);
        loop = res.ref().m_loopMode;
    } else if (self->unk4[entry->unk2].HasResAnmTexSrt() && self->unk4[entry->unk2].GetResAnmTexSrtNumEntries() > texSrt) {
        nw4r::g3d::ResAnmTexSrt res = self->unk4[entry->unk2].GetResAnmTexSrt(texSrt);
        frames = static_cast<s32>(res.ref().m_animLength);
        loop = res.ref().m_loopMode;
    } else if (self->unk4[entry->unk2].HasResAnmShp() && self->unk4[entry->unk2].GetResAnmShpNumEntries() > shp) {
        ecAnmShpData* res = GetResAnmShp__Q34nw4r3g3d7ResFileCFUl(&self->unk4[entry->unk2], shp);
        frames = static_cast<s32>(res->m_animLength);
        loop = res->m_loopMode;
    }
    // MATCH-ONLY: the conditional keeps the original's branch over the unchanged value.
    frames = loop == 0 ? frames : -1.0f;
    *frameCount = frames;
}

extern "C" {
nw4r::g3d::ScnMdl* fn_801B0A28(u8*, MEMAllocator*, nw4r::g3d::ResMdl, nw4r::math::MTX34*, u32*, nw4r::math::MTX34*,
                               nw4r::math::MTX33*, nw4r::math::MTX34*, int, int, nw4r::g3d::DrawResMdlReplacement*,
                               u32*, int);
}

inline ecScnObjCallback::ecScnObjCallback(nw4r::g3d::ScnObj* obj) : unk4(obj) {
    if (unk4 != NULL) {
        unk4->m_callback = NULL;
        ScnObj_DisableCallbackExecOp(unk4, 1);
        ScnObj_DisableCallbackExecOp(unk4, 4);
        ScnObj_DisableCallbackTiming(unk4, 4);
    }
}

// HYPOTHESIS: unsigned index test the compiled code keeps as a materialised bool.
static inline bool ecAnmIndexValid(u32 count, u32 index) {
    return (count << __cntlzw(count ^ index)) >> 31;
}

// Map name: make_model(nw4r::g3d::ScnMdl*&, gfModelAnimation*&, ...). Creates the effect model of file with the
// buffers its animations need, an optional callback holder and the animation set (chr, vis, texture pattern,
// texture srt, material colour, shape entries), binds them and inserts the model into group.
extern "C" void fn_80064920(nw4r::g3d::ScnMdl** mdl, gfModelAnimation** anim, ecScnObjCallback** callback,
                            nw4r::g3d::ResFile* file, u32 chr, u32 vis, u32 texPat, u32 texSrt, u32 clr, u32 shp,
                            nw4r::g3d::ScnGroup* group, int heap) {
    gfModelAnimation* a;
    *anim = NULL;
    u32 flags = 0;
    if (file->GetResAnmVisNumEntries() != 0) {
        flags |= 0x40;
    }
    if (file->GetResAnmClrNumEntries() != 0) {
        flags |= 0x108;
    }
    flags |= 3;
    if (file->GetResAnmTexSrtNumEntries() != 0) {
        flags |= 0x204;
    }
    if (file->GetResAnmShpNumEntries() != 0) {
        flags |= 0x7000;
    }
    nw4r::g3d::ResMdl resMdl = file->GetResMdl(0);
    u32 size;
    *mdl = nw4r::g3d::ScnMdl::Construct(gfHeapManager::getMEMAllocator((HeapType)heap), &size, resMdl, flags, 1,
                                        fn_801B0A28);
    if (*mdl == NULL) {
        return;
    }
    if (callback != NULL) {
        ecScnObjCallback* holder = new ((HeapType)heap) ecScnObjCallback(*mdl);
        *callback = holder;
        if (holder == NULL) {
            (*mdl)->Destroy();
            *mdl = NULL;
            return;
        }
    }
    gfModelAnimation* set = (gfModelAnimation*)operator new(0x20, (HeapType)heap);
    if (set != NULL) {
        set->m_resFile = *file;
        set->_spacer[0] = 1;
        set->m_anmObjVisRes = NULL;
        set->m_anmObjChrRes = NULL;
        set->m_anmObjTexPatRes = NULL;
        set->m_anmObjTexSrtRes = NULL;
        set->m_anmObjMatClrRes = NULL;
        set->m_anmObjShpRes = NULL;
    }
    *anim = set;
    if (set == NULL) {
        (*mdl)->Destroy();
        *mdl = NULL;
        if (callback != NULL && *callback != NULL) {
            delete *callback;
            *callback = NULL;
        }
        return;
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmChrNumEntries(), chr)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (chr < a->m_resFile.GetResAnmChrNumEntries()) {
            int objSize;
            nw4r::g3d::ResAnmChr res = a->m_resFile.GetResAnmChr(chr);
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
            if (res.IsValid()) {
                nw4r::g3d::AnmObjChrRes* obj = nw4r::g3d::AnmObjChrRes::Construct(allocator, &objSize, res, model, false);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjChrRes != NULL) {
                        a->m_anmObjChrRes->Destroy();
                    }
                    a->m_anmObjChrRes = obj;
                }
            }
        }
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmVisNumEntries(), vis)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (vis < a->m_resFile.GetResAnmVisNumEntries()) {
            int objSize;
            nw4r::g3d::ResAnmVis res = a->m_resFile.GetResAnmVis(vis);
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
            if (res.IsValid()) {
                nw4r::g3d::AnmObjVisRes* obj = nw4r::g3d::AnmObjVisRes::Construct(allocator, &objSize, res, model);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjVisRes != NULL) {
                        a->m_anmObjVisRes->Destroy();
                    }
                    a->m_anmObjVisRes = obj;
                }
            }
        }
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmTexPatNumEntries(), texPat)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (texPat < a->m_resFile.GetResAnmTexPatNumEntries()) {
            int objSize;
            nw4r::g3d::ResAnmTexPat res = a->m_resFile.GetResAnmTexPat(texPat);
            if (res.IsValid()) {
                MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
                nw4r::g3d::AnmObjTexPatRes* obj =
                    nw4r::g3d::AnmObjTexPatRes::Construct(allocator, &objSize, res, model, false);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjTexPatRes != NULL) {
                        a->m_anmObjTexPatRes->Destroy();
                    }
                    a->m_anmObjTexPatRes = obj;
                }
            }
        }
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmTexSrtNumEntries(), texSrt)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (texSrt < a->m_resFile.GetResAnmTexSrtNumEntries()) {
            int objSize;
            nw4r::g3d::ResAnmTexSrt res = a->m_resFile.GetResAnmTexSrt(texSrt);
            if (res.IsValid()) {
                MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
                nw4r::g3d::AnmObjTexSrtRes* obj =
                    nw4r::g3d::AnmObjTexSrtRes::Construct(allocator, &objSize, res, model, false);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjTexSrtRes != NULL) {
                        a->m_anmObjTexSrtRes->Destroy();
                    }
                    a->m_anmObjTexSrtRes = obj;
                }
            }
        }
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmClrNumEntries(), clr)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (clr < a->m_resFile.GetResAnmClrNumEntries()) {
            int objSize;
            nw4r::g3d::ResAnmClr res = a->m_resFile.GetResAnmClr(clr);
            if (res.IsValid()) {
                MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
                nw4r::g3d::AnmObjMatClrRes* obj =
                    nw4r::g3d::AnmObjMatClrRes::Construct(allocator, &objSize, res, model, false);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjMatClrRes != NULL) {
                        a->m_anmObjMatClrRes->Destroy();
                    }
                    a->m_anmObjMatClrRes = obj;
                }
            }
        }
    }
    if (ecAnmIndexValid((*anim)->m_resFile.GetResAnmShpNumEntries(), shp)) {
        nw4r::g3d::ResMdl model = file->GetResMdl(0);
        a = *anim;
        if (shp < a->m_resFile.GetResAnmShpNumEntries()) {
            nw4r::g3d::ResAnmShp res(GetResAnmShp__Q34nw4r3g3d7ResFileCFUl(&a->m_resFile, shp));
            if (res.IsValid()) {
                MEMAllocator* allocator = gfHeapManager::getMEMAllocator((HeapType)heap);
                int objSize;
                nw4r::g3d::AnmObjShpRes* obj =
                    jj_80063538::Construct__Q34nw4r3g3d12AnmObjShpResFP12MEMAllocatorPiQ34nw4r3g3d9ResAnmShpQ34nw4r3g3d6ResMdlb(
                        allocator, &objSize, res, model,
                        false);
                if (obj != NULL) {
                    obj->Bind(model);
                    if (a->m_anmObjShpRes != NULL) {
                        obj->Destroy(); // HYPOTHESIS: the original frees the new object here, not the old one
                    }
                    a->m_anmObjShpRes = obj;
                }
            }
        }
    }
    (*anim)->_spacer[0] = 0;
    gfModelAnimation::bind(*mdl, *anim);
    group->Insert(group->sceneItemsCount, *mdl);
}

// Brawl physics wrapper translation unit ph_2ndary_container.o (main.dol 0x80080B40-0x80081CE8).
// Functions in address order with their map names:
//   0x80080B40  4520  __ct
#define HK_STRING_INLINE_CTOR
#include <types.h>

#include <gf/gf_heap_manager.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkConvexShape.h>
#include <havok/hkRagdollConstraintData.h>
#include <havok/hkRigidBody.h>
#include <havok/hkString.h>
#include <ph/ph_2ndary_constraint.h>
#include <ph/ph_2ndary_controller.h>
#include <ph/ph_Interface.h>
#include <ph/ph_container.h>
#include <revolution/MTX.h>
#include <revolution/OS/OSError.h>

extern phInterface* lbl_8049DEC8[];
// phMath::getLength. HYPOTHESIS: the aligned scalar result; it keeps the bool conversions of hkBool in this function.
extern "C" hkSimdReal fn_8009BA40(const hkVector4& a, const hkVector4& b);

// Builds the lines of a controller from the Havok packfile of its owner model.
class ph2ndaryContainer {
public:
    ph2ndaryContainer(void* data, ph2ndaryController* controller);
};

inline ph2ndaryLine::ph2ndaryLine()
    : unk00(-1), unk04(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk10(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)),
      unk1C(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk28(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)),
      unk34(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk40(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)),
      unk70(nw4r::math::VEC3(1.0f, 1.0f, 1.0f)), unk7C(0.0f), unk80(0.0f), unk84(0.0f), unk88(0.0f),
      // MATCH-ONLY: the calls stand in the initialisers because the later members are initialised after them.
      unkB0((hkString::memSet(m_nodeName, 0, sizeof(m_nodeName)), 0.0f)), unkB4(0.0f), unkBC(0.0f),
      unkC0(hkVector4(0.0f, 0.0f, 0.0f, 0.0f)),
      m_id((PSMTXIdentity(unkDC), PSMTXIdentity(unk13C), PSMTXIdentity(unk16C), 0)), unk1A4(1.0f), unk1A8(0),
      unk1AC(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk1B8(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), m_winding(0),
      unk1C8(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk1D4(0.5f), unk1D8(nw4r::math::VEC3(0.0f, 0.0f, 0.0f)), unk1E4(0.4f),
      unk1E8(0.1f), unk1EC(0.0f), unk1F4(1), unk1F5(1), unk1F6(1), m_block(nullptr) {
}

ph2ndaryContainer::ph2ndaryContainer(void* data, ph2ndaryController* controller) {
    phContainer container;
    container.applyData(data);
    for (int i = 0; i < container.m_arrayB.m_size; i++) {
        hkRigidBody* body = ((hkRigidBody**)container.m_arrayB.m_data)[i];
        ph2ndaryLine* line = new (Heaps::Physics) ph2ndaryLine;
        hkRigidBodyCinfo cinfo;
        body->getCinfo(cinfo);
        line->unkB4 = cinfo.m_restitution;
        line->unkC0 = cinfo.m_centerOfMass;
        body->setCenterOfMassLocal(hkVector4(0.0f, 0.0f, 0.0f, 0.0f));
        hkMatrix3 inertia = cinfo.m_inertiaTensor;
        line->unkD0 = inertia.m_col0.x;
        line->unkD4 = inertia.m_col1.y;
        line->unkD8 = inertia.m_col2.z;
        line->unkB0 = body->getMotion()->getMass();
        hkString::memCpy(line->m_nodeName, body->m_name + 8, sizeof(line->m_nodeName));
        if (hkString::strCmp(line->m_nodeName, "SkirtF3N") == 0) {
            line->unk1F0 = 1;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtFR3N") == 0) {
            line->unk1F0 = 2;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtSR3N") == 0) {
            line->unk1F0 = 3;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtBR3N") == 0) {
            line->unk1F0 = 4;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtB3N") == 0) {
            line->unk1F0 = 5;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtBL3N") == 0) {
            line->unk1F0 = 6;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtSL3N") == 0) {
            line->unk1F0 = 7;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtFL3N") == 0) {
            line->unk1F0 = 8;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtFN3") == 0) {
            line->unk1F0 = 9;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtFRN3") == 0) {
            line->unk1F0 = 10;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtSRN3") == 0) {
            line->unk1F0 = 11;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtBRN3") == 0) {
            line->unk1F0 = 12;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtBN3") == 0) {
            line->unk1F0 = 13;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtBLN3") == 0) {
            line->unk1F0 = 14;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtSLN3") == 0) {
            line->unk1F0 = 15;
        } else if (hkString::strCmp(line->m_nodeName, "SkirtFLN3") == 0) {
            line->unk1F0 = 16;
        } else if (hkString::strCmp(line->m_nodeName, "jointN09") == 0) {
            line->unk1F0 = 0x65;
        } else if (hkString::strCmp(line->m_nodeName, "PlasmaWhip08H") == 0) {
            line->unk1F0 = 0x67;
        } else if (hkString::strCmp(line->m_nodeName, "PikminChain11N") == 0) {
            line->unk1F0 = 0x69;
        } else if (hkString::strCmp(line->m_nodeName, "IronWire09N") == 0) {
            line->unk1F0 = 0x6B;
        } else if (hkString::strCmp(line->m_nodeName, "HookShotTipN") == 0) {
            line->unk1F0 = 0x6D;
        } else {
            line->unk1F0 = 0;
        }
        hkString name(line->m_nodeName);
        if (name.beginsWith("CMant") || name.beginsWith("RMant") || name.beginsWith("LMant")) {
            line->unk1F4 = 0;
        }
        if (name.beginsWith("HairAN") || name.beginsWith("HairBN") || name.beginsWith("HairCN") ||
            name.beginsWith("HairDN")) {
            line->unk1F4 = 0;
        }
        if (name.beginsWith("RBndn") || name.beginsWith("LBndn")) {
            line->unk1F6 = 0;
        }
        line->unkB8 = cinfo.m_friction;
        hkConvexShape* shape = static_cast<hkConvexShape*>(cinfo.m_shape);
        line->unk7C = shape->m_radius;
        line->unk00 = 1;
        if (0.0f == line->unkB0) {
            hkVector4 vertex;
            shape->getFirstVertex(vertex);
            nw4r::math::VEC3 position;
            position.x = vertex.x;
            position.y = vertex.y;
            position.z = vertex.z;
            line->unk1AC = nw4r::math::VEC3(position.x, position.y, position.z);
        }
        controller->m_lines.pushBack(line);
    }
    for (int i = 0; i < container.m_arrayC.m_size; i++) {
        ph2ndaryLine* parent = nullptr;
        ph2ndaryLine* child = nullptr;
        hkConstraintInstance* constraint = ((hkConstraintInstance**)container.m_arrayC.m_data)[i];
        for (int j = 0; j < container.m_arrayB.m_size; j++) {
            if (constraint->getEntityA() == ((hkRigidBody**)container.m_arrayB.m_data)[j]) {
                child = controller->m_lines[j];
            }
            if (constraint->getEntityB() == ((hkRigidBody**)container.m_arrayB.m_data)[j]) {
                parent = controller->m_lines[j];
            }
            if (parent && child) {
                break;
            }
        }
        hkRigidBody* childBody = static_cast<hkRigidBody*>(constraint->getEntityA());
        hkRigidBody* parentBody = static_cast<hkRigidBody*>(constraint->getEntityB());
        hkRigidBodyCinfo childInfo;
        hkRigidBodyCinfo parentInfo;
        parentBody->getCinfo(parentInfo);
        childBody->getCinfo(childInfo);
        if (parentInfo.m_shape->getType() == HK_SHAPE_CAPSULE) {
            hkCapsuleShape* capsule = static_cast<hkCapsuleShape*>(parentInfo.m_shape);
            hkSimdReal length = fn_8009BA40(capsule->m_vertexA, capsule->m_vertexB);
            parent->unk34 = nw4r::math::VEC3(length, 0.0f, 0.0f);
            parent->unk00 = 0;
        }
        if (childInfo.m_shape->getType() == HK_SHAPE_CAPSULE) {
            hkCapsuleShape* capsule = static_cast<hkCapsuleShape*>(childInfo.m_shape);
            hkSimdReal length = fn_8009BA40(capsule->m_vertexA, capsule->m_vertexB);
            child->unk34 = nw4r::math::VEC3(length, 0.0f, 0.0f);
            child->unk00 = 0;
        }
        parent->unk04 = parent->unk34;
        parent->unk10 = parent->unk40;
        child->unk04 = child->unk34;
        child->unk10 = child->unk40;
        parent->unk1C = parent->unk34;
        parent->unk28 = parent->unk40;
        child->unk1C = child->unk34;
        child->unk28 = child->unk40;
        parent->unk4C = parent->unk34;
        parent->unk58 = parent->unk40;
        child->unk4C = child->unk34;
        child->unk58 = child->unk40;
        nw4r::math::VEC3 parentLength;
        nw4r::math::VEC3 childLength;
        VEC3Sub(&parentLength, &parent->unk34, &parent->unk40);
        VEC3Sub(&childLength, &child->unk34, &child->unk40);
        parent->unk80 = VEC3Len(&parentLength);
        child->unk80 = VEC3Len(&childLength);
        parent->unk88 = parent->unk80;
        child->unk88 = child->unk80;
        hkRagdollConstraintData* data = static_cast<hkRagdollConstraintData*>(constraint->getData());
        struct {
            nw4r::math::VEC3 unk00;
            f32 unk0C;
            nw4r::math::VEC3 unk10;
            nw4r::math::VEC3 unk1C;
            f32 unk28;
            f32 unk2C;
            f32 unk30;
            f32 unk34;
        } space;
        space.unk0C = 0.0f;
        space.unk10 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        space.unk1C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        space.unk28 = 0.0f;
        space.unk2C = 0.0f;
        hkMatrix3 frameA;
        hkMatrix3 frameB;
        data->getConstraintFrameA(&frameA);
        data->getConstraintFrameB(&frameB);
        space.unk00 = nw4r::math::VEC3(frameB.m_col0.x, frameB.m_col0.y, frameB.m_col0.z);
        space.unk0C = data->m_unk11C;
        space.unk10 = nw4r::math::VEC3(frameB.m_col1.x, frameB.m_col1.y, frameB.m_col1.z);
        space.unk1C = space.unk10 * -1.0f;
        space.unk28 = data->m_unk130;
        space.unk2C = data->m_unk12C;
        space.unk30 = 0.0f;
        space.unk34 = 0.0f;
        if (lbl_8049DEC8[0]->m_flags40[0] ? lbl_8049DEC8[0]->m_flags40[1] : 0) {
            hkVector4 twistA;
            hkVector4 planeA;
            hkVector4 crossA;
            hkVector4 twistB;
            hkVector4 planeB;
            hkVector4 crossB;
            twistA = frameA.m_col0;
            planeA = frameA.m_col1;
            crossA = frameA.m_col2;
            twistB = frameB.m_col0;
            planeB = frameB.m_col1;
            crossB = frameB.m_col2;
            OSReport("-- Constraint Space Info ----- \n");
            OSReport("RigidBodyA name=%s \n", constraint->getEntityA()->m_name);
            OSReport("RigidBodyB name=%s \n", constraint->getEntityB()->m_name);
            OSReport("TwistA: %f, %f, %f \n", twistA.x, twistA.y, twistA.z);
            OSReport("PlaneA: %f, %f, %f \n", planeA.x, planeA.y, planeA.z);
            OSReport("CrossA: %f, %f, %f \n", crossA.x, crossA.y, crossA.z);
            OSReport("TwistB: %f, %f, %f \n", twistB.x, twistB.y, twistB.z);
            OSReport("PlaneB: %f, %f, %f \n", planeB.x, planeB.y, planeB.z);
            OSReport("CrossB: %f, %f, %f \n", crossB.x, crossB.y, crossB.z);
        }
        phOwnedBlock* link = new (Heaps::Physics) phOwnedBlock(parent, child, space.unk00, space.unk0C, space.unk10, space.unk1C,
                                                              space.unk28, space.unk2C, space.unk30, space.unk34);
        parent->m_array.pushBack(link);
        child->m_block = link;
    }
    for (int i = 0; i < controller->m_lines.getSize(); i++) {
        ph2ndaryLine* line = controller->m_lines[i];
        if (0.0f == line->unkB0 && line->m_array.m_size == 0) {
            line->unk1A8 = 1;
        } else if (line->m_block) {
            ph2ndaryLine* parent = line->m_block->m_parent;
            hkString parentName(parent->m_nodeName);
            hkString name(line->m_nodeName);
        }
    }
    container.relAll();
}

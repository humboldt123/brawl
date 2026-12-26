// BYTES: register forms of the inline vector add and scale (see mt/mt_vector.h).
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS
#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <types.h>
#include <so/collision/so_collision_util.h>
#include <so/model/so_model_module_simple.h>
#include <cl/cl_collision.h>

void soCollisionUtil::updateCollision(soModelModule* model, newCollision* collision, int shape, u32 isFirst,
                                      u32 nodeId, const Vec3f* offset0, const Vec3f* offset1, u32 isTranslateOnly,
                                      bool isScaled, float radius, float scale) {
    Matrix matrix(true);
    Vec3f nodePos;
    Vec3f position0;
    Vec3f position1;
    if (offset0) {
        Vec3f offset = *offset0;
        if (isTranslateOnly == 1) {
            nodePos = model->getNodeGlobalPosition(nodeId, false);
            position0 = nodePos + offset;
        } else {
            position0 = model->getNodeGlobalPosition(nodeId, &offset, false, isScaled);
        }
    } else {
        position0 = model->getNodeGlobalPosition(nodeId, false);
    }
    switch (shape) {
    case 1:
        if (offset1) {
            Vec3f offset = *offset1;
            if (isTranslateOnly == 1) {
                position1 = nodePos + offset;
            } else {
                position1 = model->getNodeGlobalPosition(nodeId, &offset, false, isScaled);
            }
        } else {
            position1 = model->getNodeGlobalPosition(nodeId, false);
        }
        model->getNodeGlobalMtx(nodeId, &matrix, false);
        collision->update(radius, &position0, &position1, &matrix);
        break;
    case 0:
        if (isFirst == 1) {
            position1 = position0;
        } else {
            position1 = Vec3f(collision->m_pos);
        }
        collision->update(radius * scale, &position0, &position1, NULL);
        break;
    }
}

void soCollisionUtil::updateCollision(newCollision* collision, int shape, u32 isFirst, const Vec3f* startPos,
                                      const Vec3f* endPos, float radius) {
    Vec3f position0;
    Vec3f position1;
    position0 = *startPos;
    switch (shape) {
    case 1:
        position1 = *endPos;
        break;
    case 0:
        if (isFirst == 1) {
            position1 = position0;
        } else {
            position1 = Vec3f(collision->m_pos);
        }
        break;
    }
    collision->update(radius, &position0, &position1, NULL);
}

void soCollisionUtil::renewCollision(soModelModule* model, newCollision* collision,
                                    int shape, u32 nodeId, const Vec3f* offset0,
                                    const Vec3f* offset1) {
    Matrix matrix(true);
    Vec3f position0;
    Vec3f position1;
    if (offset0) {
        Vec3f offset = *offset0;
        position0 = model->getNodeGlobalPosition(nodeId, &offset, false, false);
    } else {
        position0 = model->getNodeGlobalPosition(nodeId, false);
    }
    switch (shape) {
    case 1:
        if (offset1) {
            Vec3f offset = *offset1;
            position1 = model->getNodeGlobalPosition(nodeId, &offset, false, false);
        } else {
            position1 = model->getNodeGlobalPosition(nodeId, false);
        }
        model->getNodeGlobalMtx(nodeId, &matrix, false);
        collision->renew(&position0, &position1, &matrix);
        break;
    case 0:
        position1.m_x = position1.m_y = position1.m_z = 0.0f;
        collision->renew(&position0, &position1, 0);
        break;
    }
}

void soCollisionUtil::initCollisionPos(soModelModule* model, newCollision* collision, u32 isFirst, int shape, u32 nodeId,
                                       const Vec3f* offset, float radius, float scale) {
    bool isUnitScale = 1.0f == scale;
    if (shape == 0 && !isUnitScale) {
        radius = radius; // MATCH-ONLY: the original tests this and does nothing visible.
    }
    Vec3f scaledOffset = *offset;
    if (!isUnitScale) {
        Vec3fScale(&scaledOffset, &scaledOffset, scale);
    }
    updateCollision(model, collision, shape, isFirst, nodeId, &scaledOffset, NULL, 0, true, radius, 1.0f);
}

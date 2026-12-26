#pragma once
// Local BrawlHeaders shadow: restore the evidenced constructor used by article builders and the fields soPostureModuleImpl reads.

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
template <class T> class soArray;
template <class T> class soInterpolation;
struct soEventObserverRegistrationDesc;

// MATCH-ONLY: soPostureModuleImpl reads the members before it writes the result (a const `this`), and its interpolate leaves the
// float return register free. Opt-in until the other users of these virtuals are checked.
#ifdef SO_POSTURE_MODULE_CONST_GETTERS
#define SO_POSTURE_MODULE_GETTER_CONST const
#else
#define SO_POSTURE_MODULE_GETTER_CONST
#endif
#ifdef SO_POSTURE_MODULE_INTERPOLATE_VOID
#define SO_POSTURE_MODULE_INTERPOLATE_RESULT void
#else
#define SO_POSTURE_MODULE_INTERPOLATE_RESULT float
#endif

class soPostureModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soPostureModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soPostureModule() { }
    virtual void init(Vec3f* pos, float lr);
#ifdef FT_FIGHTER_FIELDS
    virtual void initPos(const Vec3f* pos); // HYPOTHESIS: const, Fighter::changeSucceedCore passes a const block
#else
    virtual void initPos(Vec3f* pos);
#endif
    virtual Vec3f getPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setPos(Vec3f* pos);
    virtual Vec3f getPrevPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual Vec3f getPrevRoughPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setPrevRoughPos(Vec3f* roughPos);
    virtual float getLr();
    virtual void setLr(float lr);
    virtual void reverseLr();
    virtual void initRot();
    virtual void initRot(u32 index);
    virtual Vec3f getRot(u32 index);
    virtual void setRot(Vec3f* rot, u32 index);
    virtual void initRotYLr();
    virtual bool isRotYLrDifferentInnerLr();
    virtual float getRotYLr();
    virtual void updateRotYLr();
    virtual void reverseRotYLr();
    virtual float getBaseScale();
    virtual float getScale() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setScale(float scale);
    virtual void initScale();
    virtual float getOwnerScale();
    virtual void setOwnerScale(float ownerScale);
    virtual void begin();
    virtual void rewind();
    virtual void turnBack();
    virtual SO_POSTURE_MODULE_INTERPOLATE_RESULT interpolate(float);
    virtual bool setStickLR(float stickLR);
    virtual void setSyncConstraintNode(int);
    virtual void fixConstraintNodePosture(int, void*);
    virtual void fixRot();

    // The offset of a point flipped for the facing lr, turned by rot (radians) and scaled by scl (map name; the enemy
    // area module has the weak copy).
    static Vec2f adjustPosOffset(Vec2f offset, float lr, float scl, float rot);
};

class soPostureModuleSimple : public soPostureModule {
protected:
    soModuleAccesser* m_moduleAccesser;
    Vec3f m_pos;
    Vec3f m_prevPos;
    Vec3f _36;
    Vec3f _48;
    float m_baseScale;
    float m_lr;

public:
    soPostureModuleSimple(soModuleAccesser*, soArray<soInterpolation<Vec3f> >*, soEventObserverRegistrationDesc*);
    virtual ~soPostureModuleSimple();
    virtual void init(Vec3f* pos, float lr);
    virtual void initPos(Vec3f* pos);
    virtual Vec3f getPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setPos(Vec3f* pos);
    virtual Vec3f getPrevPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual Vec3f getPrevRoughPos() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setPrevRoughPos(Vec3f* roughPos);
    virtual float getLr();
    virtual void setLr(float lr);
    virtual void reverseLr();
    virtual void initRot();
    virtual void initRot(u32 index);
    virtual Vec3f getRot(u32 index);
    virtual void setRot(Vec3f* rot, u32 index);
    virtual void initRotYLr();
    virtual bool isRotYLrDifferentInnerLr();
    virtual float getRotYLr();
    virtual void updateRotYLr();
    virtual void reverseRotYLr();
    virtual float getBaseScale();
    virtual float getScale() SO_POSTURE_MODULE_GETTER_CONST;
    virtual void setScale(float scale);
    virtual void initScale();
    virtual float getOwnerScale();
    virtual void setOwnerScale(float ownerScale);
    virtual void begin();
    virtual void rewind();
    virtual void turnBack();
    virtual SO_POSTURE_MODULE_INTERPOLATE_RESULT interpolate(float);
    virtual bool setStickLR(float stickLR);
    virtual void setSyncConstraintNode(int);
    virtual void fixConstraintNodePosture(int, void*);
    virtual void fixRot();
};
static_assert(sizeof(soPostureModuleSimple) == 68, "Class is wrong size!");

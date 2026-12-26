#include <gr/gr_visible_production_effect.h>
#include <ec/ec_mgr.h>
#include <mt/mt_matrix.h>
#include <types.h>

void getScalingFactor(Matrix* matrix, Vec3f* scale);

// TODO: clean up, give variables real names
namespace jj_270EF4 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" unsigned char __vt__19grVisibleProduction[];
extern "C" unsigned char __vt__25grVisibleProductionEffect[];
struct Vec3 {
 float x,y,z;
 Vec3(float a,float b,float c):x(a),y(b),z(c){}
 Vec3& operator=(const Vec3& o) {
  ((unsigned int*)this)[0]=((const unsigned int*)&o)[0];
  ((unsigned int*)this)[1]=((const unsigned int*)&o)[1];
  ((unsigned int*)this)[2]=((const unsigned int*)&o)[2];
  return *this;
 }
};
struct Input { unsigned int word; unsigned short half; };
class Object_vptr_0 {
public:
 virtual void slot0();
 virtual void slot1();
 virtual void slot2();
 unsigned int field4;
 float field8;
 unsigned char fieldC, fieldD;
 unsigned short padE;
 int field10;
 Input input;
 Vec3 position;
 unsigned char pad28[0x18];
 float field40;
 unsigned char field44;
};
// HYPOTHESIS: this is the unit's create. The class form (new with the header's constructor) drops the store of the base
// vtable that the original keeps, so the function stays spelled out here.
extern "C" Object_vptr_0* create__25grVisibleProductionEffectFP9grGimmickPCQ29grGimmick16SimpleEffectData(int arg0, const Input* arg1) {
 Object_vptr_0* obj=(Object_vptr_0*)__nw__FUlQ25Heaps8HeapType(0x48,15);
 if(obj) {
  *(void**)obj=__vt__19grVisibleProduction;
  obj->field4=0;
  obj->field8=0.0f;
  obj->fieldC=1;
  obj->fieldD=0;
  *(void**)obj=__vt__25grVisibleProductionEffect;
  obj->field10=arg0;
  obj->input=*arg1;
  obj->position=Vec3(0.0f,0.0f,0.0f);
  obj->field40=0.0f;
  obj->field44=0;
  obj->slot2();
 }
 return obj;
}
}

void grVisibleProductionEffect::initialize() { }

void grVisibleProductionEffect::remove() { }

void grVisibleProductionEffect::productFlowStandby() { }

void grVisibleProductionEffect::productFlowStart() {
    m_started = false;
    m_frame = 0.0f;
    setState(VisibleProduction_Executing);
}

void grVisibleProductionEffect::productFlowProducing(float deltaFrame) {
    if (!m_started) {
        if (m_frame >= m_startFrame) {
            Matrix matrix(true);
            if (!m_ground->getNodeMatrix(&matrix, 0, "effect_locator")) {
                m_ground->getNodeMatrix(&matrix, 0, u32(0));
            }
            m_pos.set(matrix(0, 3), matrix(1, 3), matrix(2, 3));
            matrix.getRotate(&m_rot);
            getScalingFactor(&matrix, &m_scale);
            g_ecMgr->setEffect((EfID)m_effectId, &m_pos, &m_rot, &m_scale);
            m_visiblePermission = true;
            m_started = true;
        } else {
            m_frame += deltaFrame;
        }
    } else {
        setState(VisibleProduction_Finished);
    }
}

void grVisibleProductionEffect::productFlowEnd() { }

void grVisibleProductionEffect::setForcedEnding() { }

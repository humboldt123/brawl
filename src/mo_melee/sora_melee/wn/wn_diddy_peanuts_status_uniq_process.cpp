#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/work/so_work_manage_module_impl.h>
#include <ft/ft_status_uniq_process_tag.h>
#include <it/item.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <types.h>
#include <wn/diddy/wn_diddy_peanuts.h>

// The peanut of the Peanut Popgun: it spins while it flies (status 0). When it stops (status 1) it can leave a peanut
// item behind, up to a maximum per owner (the oldest one makes room).
class wnDiddyPeanutsStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnDiddyPeanutsStatusUniqProcess() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

static ftStatusUniqProcessTag g_wnDiddyPeanutsStatusUniqProcessTagA(0xff, 0);
static ftStatusUniqProcessTag g_wnDiddyPeanutsStatusUniqProcessTagB(0xff, 1);

wnDiddyPeanutsStatusUniqProcess g_wnDiddyPeanutsStatusUniqProcess;

void wnDiddyPeanutsStatusUniqProcess::initStatus(soModuleAccesser* moduleAccesser) {
    wnDiddyPeanuts& weapon = dynamic_cast<wnDiddyPeanuts&>(*moduleAccesser->m_stageObject);
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 1:
        if (randf() < weapon.getData()->m_param->m_itemRate) {
            int num = itManager::getInstance()->getItemNum(Item_Diddy_Peanuts_Seed, 0, moduleAccesser->getWorkManageModule().getInt(0x10000000), -1);
            bool isCreatable = true;
            if (num >= weapon.getData()->m_param->m_itemMax) {
                isCreatable = itManager::getInstance()->removeItemOld(Item_Diddy_Peanuts_Seed, 0, moduleAccesser->getWorkManageModule().getInt(0x10000000), -1);
            }
            if (isCreatable) {
                Vec3f pos = moduleAccesser->getPostureModule().getPos();
                Vec3f speed(0.0f, 0.0f, 0.0f);
                BaseItem* item = itManager::getInstance()->createItem(&pos, moduleAccesser->getPostureModule().getLr(), Item_Diddy_Peanuts_Seed, 0,
                                                                      moduleAccesser->getWorkManageModule().getInt(0x10000000));
                if (item != NULL) {
                    item->fall(&speed, moduleAccesser->getPostureModule().getLr());
                }
            }
        }
        break;
    }
}

void wnDiddyPeanutsStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    wnDiddyPeanuts& weapon = dynamic_cast<wnDiddyPeanuts&>(*moduleAccesser->m_stageObject);
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0: {
        Vec3f rotation = moduleAccesser->getModelModule().getNodeRotate(1);
        float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
        angle += weapon.getData()->m_param->m_rotSpeed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        rotation.m_x = angle;
        moduleAccesser->getModelModule().setNodeRotate(1, &rotation);
        moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000000);
        break;
    }
    }
}

void wnDiddyPeanutsStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0: {
        Vec3f rotation = moduleAccesser->getModelModule().getNodeRotate(1);
        rotation.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
        moduleAccesser->getModelModule().setNodeRotate(1, &rotation);
        break;
    }
    }
}

void wnDiddyPeanutsStatusUniqProcess::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
}

#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: register order of the inline paired-single subtraction (pos - target)
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>
#include <ft/ft_external_value_accesser.h>
#include <gf/gf_task.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <cm/cm_camera_controller.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/stageobject.h>

// Local view of the effect module. The header's soEffectModule is missing slots, so setWhole is placed by its
// vtable offset (0xC4): two leading words, then 47 unnamed slots.
class ftZeldaEffectModuleView {
public:
    virtual void unused00();
    virtual void unused01();
    virtual void unused02();
    virtual void unused03();
    virtual void unused04();
    virtual void unused05();
    virtual void unused06();
    virtual void unused07();
    virtual void unused08();
    virtual void unused09();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void unused43();
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void setWhole(bool);
};

// The cut-in pieces of sora_melee this status starts (declared as ft_zelda_cut_in_transactor_final.cpp does).
class soCutInTransactor {
public:
    virtual ~soCutInTransactor() { }
    virtual bool processUpdate(soModuleAccesser* moduleAccesser) = 0;
};

class soCutInManager {
public:
    void requestStart(soModuleAccesser* moduleAccesser, soCutInTransactor* transactor);
    void addTask(int taskId);
};
// HYPOTHESIS: the manager instance.
extern soCutInManager* g_soCutInManager;

class ftZeldaCutInTransactorFinal : public soCutInTransactor {
public:
    virtual ~ftZeldaCutInTransactorFinal();
    virtual bool processUpdate(soModuleAccesser* moduleAccesser);
};
extern ftZeldaCutInTransactorFinal g_ftZeldaCutInTransactorFinal;

class ftZeldaStatusUniqProcessFinal : public soStatusUniqProcess {
public:
    virtual ~ftZeldaStatusUniqProcessFinal() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

void ftZeldaStatusUniqProcessFinal::initStatus(soModuleAccesser* moduleAccesser) {
    reinterpret_cast<ftZeldaEffectModuleView*>(&moduleAccesser->getEffectModule())->setWhole(false);
}

// Once the Light Arrow has hit (flag 0x22000011), every target it hit gets its own attack slot: the power falls by the
// per-target rate (constant 4030 for Zelda, 4029 for Sheik) from the nearest target on, and the cut-in shows the hit
// fighters from the nearest out. The hit targets are kept in work ints 0x20000001 (task id), 0x20000009 (group) and
// 0x20000011 (number), with their count in 0x20000000.
void ftZeldaStatusUniqProcessFinal::execStatus(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soCollisionAttackModule& attack = moduleAccesser->getCollisionAttackModule();
    float powerRate = 0.0f;
    switch (moduleAccesser->getStageObject().soGetSubKind()) {
    case 13:
        powerRate = soValueAccesser::getConstantFloat(moduleAccesser, 4030, 0);
        break;
    case 14:
        powerRate = soValueAccesser::getConstantFloat(moduleAccesser, 4029, 0);
        break;
    }

    int i;
    int j;
    // Drop the targets whose task is gone and pack the rest to the front.
    int targetNum = work.getInt(0x20000000);
    work.setInt(0, 0x20000000);
    if (targetNum > 0) {
        int count = 0;
        for (i = 0; i < targetNum; i++) {
            int taskId = work.getInt(0x20000001 + i);
            if (taskId != -1 && gfTask::getTask(taskId) != NULL) {
                int group = work.getInt(0x20000009 + i);
                int no = work.getInt(0x20000011 + i);
                work.setInt(taskId, 0x20000001 + count);
                work.setInt(group, 0x20000009 + count);
                work.setInt(no, 0x20000011 + count);
                count++;
            }
        }
        targetNum = count;
    }

    if (work.isFlag(0x22000011) && targetNum > 0) {
        soCollisionAttackData* data = attack.getData(2, true);
        float power = data->m_power;
        soCollisionAttackAbsoluteData absolute;
        absolute.m_slipChance = 1.0f;
        absolute.m_hitStopFrame = 1.0f;
        absolute.m_hitStopDelay = 1.0f;
        // MATCH-ONLY: the original clears two adjacent flag fields here, m_region and the unnamed bit after it (two
        // clears load the flag word through r0, one clear loads it into r4). The shared header leaves that bit unnamed,
        // so the second clear goes through unk20_17, which covers both.
        absolute.m_region = 0;
        absolute.unk20_17 = 0;
        absolute.m_vector = data->m_vector;
        absolute.m_reactionEffect = data->m_reactionEffect;
        absolute.m_reactionFix = data->m_reactionFix;
        absolute.m_reactionAdd = data->m_reactionAdd;
        absolute.m_attribute = data->m_attribute;
        absolute.m_soundLevel = data->m_soundLevel;
        absolute.m_soundAttribute = data->m_soundAttribute;
        absolute.m_lrCheck = data->m_lrCheck;
        absolute.m_noHitStop = data->m_noHitStop;
        absolute.m_noEffect = data->m_noEffect;
        work.offFlag(0x22000011);

        Vec3f pos = posture.getPos();
        float distSq[8];
        for (i = 0; i < targetNum; i++) {
            StageObject* target = dynamic_cast<StageObject*>(gfTask::getTask(work.getInt(0x20000001 + i)));
            Vec3f targetPos = soExternalValueAccesser::getPos(target);
            Vec3f diff = pos - targetPos;
            distSq[i] = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            if (i > 0) {
                absolute.m_power = power;
                attack.setAbsolute(i + 2, 0, &absolute);
            }
            power *= powerRate;
        }

        // The rank of each target by distance (ties by index).
        int rank[8];
        for (i = 0; i < targetNum; i++) {
            rank[i] = 0;
            for (j = 0; j < targetNum; j++) {
                if (distSq[i] > distSq[j]) {
                    rank[i]++;
                } else if (distSq[i] == distSq[j] && i > j) {
                    rank[i]++;
                }
            }
        }

        for (i = 0; i < targetNum; i++) {
            int taskId = work.getInt(0x20000001 + i);
            int no = work.getInt(0x20000011 + i);
            int group = work.getInt(0x20000009 + i);
            gfTask* task = gfTask::getTask(taskId);
            if (task->m_taskCategory == gfTask::Category_Fighter) {
                no = ftExternalValueAccesser::getHitTarget(dynamic_cast<Fighter*>(task), 0);
            }
            attack.hitAbsolute(rank[i] + 2, 305, taskId, group, no);
        }

        for (i = 0; i < targetNum; i++) {
            for (j = 0; j < targetNum; j++) {
                if (i == rank[j]) {
                    int taskId = work.getInt(0x20000001 + j);
                    if (gfTask::getTask(taskId)->m_taskCategory == gfTask::Category_Fighter) {
                        g_soCutInManager->addTask(taskId);
                    }
                }
            }
        }
        g_soCutInManager->requestStart(moduleAccesser, &g_ftZeldaCutInTransactorFinal);
    }
}

void ftZeldaStatusUniqProcessFinal::execFixPosCounter(soModuleAccesser* moduleAccesser) {
    soCollisionSearchModule& search = moduleAccesser->getCollisionSearchModule();
    if (search.isSearch(0)) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
            search.clear(0);
            int articleId = 0;
            switch (moduleAccesser->getStageObject().soGetSubKind()) {
            case 13: articleId = 3; break;
            case 14: articleId = 5; break;
            }
            moduleAccesser->getGenerateArticleManageModule().remove(articleId, 0);
            moduleAccesser->getWorkManageModule().offFlag(0x22000012);
        } else {
            int nodeId = 0;
            switch (moduleAccesser->getStageObject().soGetSubKind()) {
            case 13: nodeId = 0x45; break;
            case 14: nodeId = 0x1e; break;
            }
            float lr = moduleAccesser->getPostureModule().getLr();
            Vec3f startPos = moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false);
            startPos.m_z = 0.0f;
            Vec3f endPos = startPos;
            CameraController* camera = CameraController::getInstance();
            endPos.m_x = lr == 1.0f ? camera->m_stageCameraBounds.m_right : camera->m_stageCameraBounds.m_left;
            search.setPos(0, &startPos, &endPos);
            moduleAccesser->getWorkManageModule().onFlag(0x22000012);
        }
    }
}

void ftZeldaStatusUniqProcessFinal::exitStatus(soModuleAccesser* moduleAccesser, int) {
    reinterpret_cast<ftZeldaEffectModuleView*>(&moduleAccesser->getEffectModule())->setWhole(true);
}

ftZeldaStatusUniqProcessFinal g_ftZeldaStatusUniqProcessFinal;

// Emits the inline Fighter virtuals (soGetKind, soGetSubKind, getFtKind) as weak functions in this unit.
#define FT_MODULE_BUILDER
#include <so/damage/so_damage_attacker_info.h>
#include <so/so_external_value_accesser.h>
#include <ft/fighter.h>
#include <ft/ft_manager.h>
#include <types.h>

void soDamageAttackerInfo::clear() {
    m_directTaskId = -1;
    m_directTaskCategory = gfTask::Category_None;
    m_directSoKind = (soKind)-1;
    m_directSoSubKind = -1;
    m_indirectTaskId = -1;
    m_indirectSoKind = (soKind)-1;
    m_indirectTaskCategory = gfTask::Category_None;
    m_indirectSoSubKind = -1;
    m_indirectEntryId = -1;
    m_clearFrame = -1;
}

// HYPOTHESIS: the attacker is recorded directly; a fighter is also its own indirect attacker, and an article or item that a
// fighter owns records that fighter as the indirect attacker.
// HYPOTHESIS: an inline setter takes the task id and category of the direct attacker (both are read before either is
// stored).
static inline void setDirectTask(soDamageAttackerInfo* info, u8 taskCategory, u32 taskId) {
    info->m_directTaskCategory = taskCategory;
    info->m_directTaskId = taskId;
}

static inline void setDirectInfo(soDamageAttackerInfo* info, StageObject* attacker) {
    setDirectTask(info, attacker->m_taskCategory, attacker->m_taskId);
    info->m_directSoKind = attacker->soGetKind();
    info->m_directSoSubKind = attacker->soGetSubKind();
}

static void setIndirectInfo(soDamageAttackerInfo* info, Fighter* fighter) {
    info->m_indirectTaskId = fighter->m_taskId;
    info->m_indirectTaskCategory = fighter->m_taskCategory;
    info->m_indirectSoKind = fighter->soGetKind();
    info->m_indirectSoSubKind = fighter->soGetSubKind();
    info->m_indirectEntryId = fighter->m_entryId;
}

void soDamageAttackerInfo::setIndirect(u32 defenderTaskId, StageObject* attacker, StageObject* indirectAttacker) {
    if (defenderTaskId == soExternalValueAccesser::getTeamOwnerId(attacker)) {
        return;
    }
    if (indirectAttacker->soGetKind() == StageObject_Fighter) {
        setDirectInfo(this, attacker);
        setIndirectInfo(this, &dynamic_cast<Fighter&>(*indirectAttacker));
    } else {
        u32 ownerId = soExternalValueAccesser::getTeamOwnerId(attacker);
        if (ownerId != attacker->m_taskId) {
            int entryId = g_ftManager->getEntryIdFromTaskId(ownerId, NULL);
            if (entryId != -1) {
                setDirectInfo(this, attacker);
                setIndirectInfo(this, g_ftManager->getFighter(entryId, -1));
            }
        }
    }
    if (m_indirectSoKind != -1) {
        m_clearFrame = -1;
    }
}

void soDamageAttackerInfo::set(u32 defenderTaskId, StageObject* attacker) {
    if (defenderTaskId == soExternalValueAccesser::getTeamOwnerId(attacker)) {
        return;
    }
    if (attacker->soGetKind() == StageObject_Fighter) {
        setDirectInfo(this, attacker);
        setIndirectInfo(this, &dynamic_cast<Fighter&>(*attacker));
    } else {
        u32 ownerId = soExternalValueAccesser::getTeamOwnerId(attacker);
        if (ownerId != attacker->m_taskId) {
            int entryId = g_ftManager->getEntryIdFromTaskId(ownerId, NULL);
            if (entryId != -1) {
                setDirectInfo(this, attacker);
                setIndirectInfo(this, g_ftManager->getFighter(entryId, -1));
            }
        }
    }
    if (m_indirectSoKind != -1) {
        m_clearFrame = -1;
    }
}

void soDamageAttackerInfo::update() {
    if (m_clearFrame > 0) {
        if (--m_clearFrame == 0) {
            clear();
        }
    }
}

// The source is const: the original reads every member before storing any of them.
void soDamageAttackerInfo::copy(const soDamageAttackerInfo* src) {
    m_directSoKind = src->m_directSoKind;
    m_directSoSubKind = src->m_directSoSubKind;
    m_directTaskCategory = src->m_directTaskCategory;
    m_directTaskId = src->m_directTaskId;
    m_indirectTaskId = src->m_indirectTaskId;
    m_indirectTaskCategory = src->m_indirectTaskCategory;
    m_indirectSoKind = src->m_indirectSoKind;
    m_indirectSoSubKind = src->m_indirectSoSubKind;
    m_indirectEntryId = src->m_indirectEntryId;
    m_clearFrame = src->m_clearFrame;
}

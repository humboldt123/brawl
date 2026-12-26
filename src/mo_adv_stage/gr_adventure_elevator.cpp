#define MT_VEC3F_CTOR_IN_UNIT
#include <sora_adv_stage/msl_vector.h>
#include <sora_adv_stage/gr_adventure_elevator.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <st/stage.h>
#include <gf/gf_memory_util.h>
#include <algorithm>
#include <math.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <string.h>
#include <sora_adv_stage/gr_adventure_background.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;


// Orders the floors by height.
struct vecYsoat {
    bool operator()(const Vec3f& a, const Vec3f& b) const { return a.m_y < b.m_y; }
};

// gfTask::addChild, inline in this unit
static inline void addChildTask(gfTask* parent, gfTask* child) {
    child->m_connectedTask = parent;
    if (parent->m_attachedTask == NULL) {
        parent->m_attachedTask = child;
        return;
    }
    gfTask* task = parent->m_attachedTask;
    while (task->m_nextTask != NULL) {
        task = task->m_nextTask;
    }
    task->m_nextTask = child;
}

grAdventureElevator* grAdventureElevator::create(s16 mdlIndex, const char* taskName) {
    grAdventureElevator* ground = new (Heaps::StageInstance) grAdventureElevator(taskName);
    ground->setMdlIndex(mdlIndex);
    return ground;
}

grAdventureElevator::~grAdventureElevator() {
    if (m_floors != NULL) {
        delete[] m_floors;
    }
}

// Registers one of the sound-effect works of the elevator when the record names a sound.
inline void grAdventureElevator::setSoundEffect(int index, int soundId, Vec2f offset) {
    if (soundId > 0) {
        m_soundEffects[index].m_id = soundId;
        m_soundEffects[index].m_repeatFrame = 0;
        m_soundEffects[index].m_nodeIndex = 0;
        m_soundEffects[index].m_endFrame = 0;
        m_soundEffects[index].m_offsetPos = offset;
    }
}

void grAdventureElevator::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grAdventureElevatorData*>(getGimmickData());
    s16 mdlIndex = m_data->unk32;
    unk154 = grAdventure2::create(mdlIndex, "");
    addChildTask(this, unk154);
    unk154->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(1);
    getFloorData();
    Vec3f startPos;
    lbl_40_bss_15C->getFighterStartPos(&startPos, 0);
    u32 nearest = 0;
    float nearestDistance = 3.4028235e38f;
    for (u32 i = 0; i < m_floorCount; i++) {
        float distance = fabs(startPos.m_y - m_floors[i].m_y);
        if (nearestDistance > distance) {
            nearest = i;
            nearestDistance = distance;
        }
    }
    Vec3f pos;
    pos = m_floors[nearest];
    setPos(&pos);
    m_floorIndex = nearest;
    m_targetFloorIndex = nearest;
    gfMemFill(&m_ykData, 0, sizeof(ykAreaData));
    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = gfArea::Stage_Group_Gimmick_Elevator;
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 1;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos.m_x = m_data->m_areaOffset.m_x;
    m_areaData.m_offsetPos.m_y = m_data->m_areaOffset.m_y;
    m_areaData.m_range.m_x = m_data->m_areaRange.m_x;
    m_areaData.m_range.m_y = m_data->m_areaRange.m_y;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, false);
    g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x35), -1)->setObserveYakumono(m_yakumono);
    createSoundWork(4, 1);
    setSoundEffect(0, m_data->unk34[0]);
    setSoundEffect(1, m_data->unk34[1]);
    setSoundEffect(2, m_data->unk34[2]);
    setSoundEffect(3, m_data->unk34[3]);
}

// Collects the "Floor" nodes of the stage model in ascending order.
void grAdventureElevator::getFloorData() {
    std::vector<Vec3f> floors;
    nw4r::g3d::ResMdl resMdl = unk154->m_sceneModels[0]->m_resMdl;
    floors.clear();
    u32 nodeNum = resMdl.GetResNodeNumEntries();
    for (u32 i = 0; i < nodeNum; i++) {
        nw4r::g3d::ResNode node = resMdl.GetResNode(i);
        if (strncmp(node.GetName(), "Floor", 5) == 0) {
            Vec3f pos;
            pos = node.ptr()->m_translation;
            floors.push_back(pos);
        }
    }
    unk188Value = (m_data->unk28 * m_data->unk28 / m_data->unk2C) / 2.0f;
    unk18C = m_data->unk28 / m_data->unk2C;
    std::sort(floors.begin(), floors.end(), vecYsoat());
    m_floorCount = floors.size();
    m_floors = new (Heaps::StageInstance) Vec3f[m_floorCount];
    for (u32 i = 0; i < m_floorCount; i++) {
        m_floors[i] = floors[i];
    }
}

void grAdventureElevator::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    switch (m_state) {
    case 1:
        moveFloor();
        break;
    case 2:
        if (m_timer > 60.0f) {
            m_state = 0;
        }
        break;
    }
    m_timer += deltaFrame;
    grGimmick::updateCallback(0);
}

void grAdventureElevator::processFixPosition() {
    if (m_state == 0) {
        Vec3f fighterPos;
        if (lbl_40_bss_15C->getFighterPos(0, &fighterPos)) {
            u32 nearest = 0;
            float nearestDistance = 3.4028235e38f;
            for (u32 i = 0; i < m_floorCount; i++) {
                float distance = fabs(fighterPos.m_y - m_floors[i].m_y);
                if (nearestDistance > distance) {
                    nearestDistance = distance;
                    nearest = i;
                }
            }
            m_targetFloorIndex = nearest;
            if (m_floorIndex != nearest) {
                setMoveParameter(&m_floors[nearest]);
            }
        }
    }
}

void grAdventureElevator::setMoveParameter(Vec3f* position) {
    unk170Value = 0.0f;
    unk174 = position->m_y - getPos().m_y;
    float distance = fabs(unk174);
    if (distance > 2.0f * unk188Value) {
        unk178 = unk188Value;
    } else {
        unk178 = unk174 / 2.0f;
    }
    unk17C = m_data->unk2C;
    if (unk174 < 0.0f) {
        unk178 = -unk178;
        unk17C = -unk17C;
    }
    m_state = 1;
    unk180 = 0.0f;
    m_timer = 0.0f;
    startGimmickSE(0);
    grYakumono::disableArea();
    getNextFloorTime();
}

void grAdventureElevator::getNextFloorTime() {
    unk184 = 0.0f;
    float distanceTraveled;
    float speed = unk180;
    float traveled = unk170Value;
    float remaining = unk174;
    while (true) {
        distanceTraveled = __fabs(traveled);
        float threshold = __fabs(unk178);
        float previousSpeed = speed;
        if (distanceTraveled < threshold) {
            speed += unk17C;
        } else {
            float distanceRemaining = __fabs(remaining);
            if (distanceRemaining < threshold) {
                speed -= unk17C;
            } else if (remaining > 0.0f) {
                speed = m_data->unk28;
            } else {
                speed = -m_data->unk28;
            }
        }
        traveled += speed;
        remaining -= speed;
        if (previousSpeed < 0.0f && speed >= 0.0f) {
            return;
        }
        if (previousSpeed > 0.0f && speed <= 0.0f) {
            return;
        }
        float absoluteSpeed = __fabs(speed);
        float distanceRemaining = __fabs(remaining);
        if (distanceRemaining < absoluteSpeed) {
            return;
        }
        float deltaFrame = g_stGameFrame.m_frameDelta;
        unk184 += deltaFrame;
    }
}

#include <gr/gr_yakumono.h>
#include <mt/mt_vector.h>
#include <math.h>
#include <nw4r/ut/ut_algorithm.h>
// TODO: clean up, give variables real names
namespace jj_354A0 {

extern "C" {
extern const float lbl_40_rodata_6A0;
extern const float lbl_40_rodata_6BC;
extern float g_stGameFrame;
}

struct MovementParams {
    char pad[0x28];
    float speed;
};

struct MovingGimmick : grYakumono {
    MovementParams* params;
    char pad154[4];
    u8 state;
    char pad159[3];
    float frame;
    Vec3f* positions;
    char pad164[4];
    u32 currentIndex;
    u32 targetIndex;
    float traveled;
    float remaining;
    float threshold;
    float acceleration;
    float speed;
    float duration;
};

static inline float magnitude(float value) {
    return (float)(double)nw4r::ut::Abs(value);
}

extern "C" void moveFloor__19grAdventureElevatorFv(MovingGimmick* self) {
    float oldSpeed = self->speed;
    double threshold = fabs(self->threshold);
    double traveled = fabs(self->traveled);
    if ((float)traveled < (float)threshold) {
        self->speed = oldSpeed + self->acceleration;
    } else {
        float remaining = fabs(self->remaining);
        if (remaining < (float)threshold) {
            self->speed = oldSpeed - self->acceleration;
        } else if (self->remaining > lbl_40_rodata_6A0) {
            self->speed = self->params->speed;
        } else {
            self->speed = -self->params->speed;
        }
    }

    Vec3f pos;
    pos = self->grGimmick::getPos();
    pos.m_y += self->speed;
    self->traveled += self->speed;
    self->remaining -= self->speed;

    if (self->duration - self->frame <= lbl_40_rodata_6BC) {
        float delta = g_stGameFrame;
        if (self->duration - self->frame > lbl_40_rodata_6BC - delta) {
            self->startGimmickSE(3);
        }
    }

    if ((oldSpeed < lbl_40_rodata_6A0 && self->speed >= lbl_40_rodata_6A0) ||
        (oldSpeed > lbl_40_rodata_6A0 && self->speed <= lbl_40_rodata_6A0)) {
        goto reached;
    }
    {
        double step = fabs(self->speed);
        double distance = fabs(self->remaining);
        if (!((float)distance < (float)step)) {
            goto finished;
        }
    }
reached:
    {
        pos.m_y = self->positions[self->targetIndex].m_y;
        self->state = 2;
        self->frame = lbl_40_rodata_6A0;
        self->currentIndex = self->targetIndex;
        self->stopGimmickSE(0);
        self->startGimmickSE(1);
        self->grYakumono::enableArea();
    }
finished:
    self->grGimmick::setPos(&pos);
}
}


void grAdventureElevator::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    if (kind <= 0x2A || kind >= 0x2E) {
        return;
    }
    if (m_state == 0) {
        if (kind == Gimmick::Elevator_Event_On) {
            soGimmickElevatorEventArgs_On* args = static_cast<soGimmickElevatorEventArgs_On*>(eventInfo);
            if (m_floorIndex + 1 < m_floorCount) {
                args->m_canGoUp = true;
            } else {
                args->m_canGoUp = false;
            }
            if (m_floorIndex != 0) {
                args->m_canGoDown = true;
            } else {
                args->m_canGoDown = false;
            }
        }
        if (kind == Gimmick::Elevator_Event_Up) {
            m_targetFloorIndex = m_floorIndex + 1;
            if (m_targetFloorIndex >= m_floorCount) {
                m_targetFloorIndex = m_floorIndex;
                startGimmickSE(2);
            } else {
                setMoveParameter(&m_floors[m_targetFloorIndex]);
            }
        }
        if (kind == Gimmick::Elevator_Event_Down) {
            m_targetFloorIndex = m_floorIndex - 1;
            if (m_targetFloorIndex >= m_floorCount) {
                m_targetFloorIndex = m_floorIndex;
                startGimmickSE(2);
            } else {
                setMoveParameter(&m_floors[m_targetFloorIndex]);
            }
        }
    }
}

// BYTES: defined after the functions that use it: they still inline it, but new Vec3f[n] passes the address of the weak copy.
inline Vec3f::Vec3f() { }
